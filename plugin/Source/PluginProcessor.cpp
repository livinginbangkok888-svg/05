#include "PluginProcessor.h"
#include "PluginEditor.h"
using namespace juce;

struct BusHelper : AudioProcessor
{
    static BusesProperties make()
    {
        auto b = BusesProperties().withOutput ("Main", AudioChannelSet::stereo(), true);
        for (int k = 0; k < N0Processor::NAUX; ++k) b = b.withOutput ("Out " + String (k + 2), AudioChannelSet::stereo(), false);
        return b;
    }
};
static AudioProcessor::BusesProperties makeBuses() { return BusHelper::make(); }

N0Processor::N0Processor() : AudioProcessor (makeBuses())
{
    formats.registerBasicFormats();
    for (int k = 0; k < mg::NP; ++k)
    {
        const auto& d = mg::PD[k];
        const float lo = (float) d.min, hi = (float) d.max;
        NormalisableRange<float> range;
        if (d.kind == 'e')
            range = NormalisableRange<float> (lo, hi,
                [] (float a, float b, float n) { return a * std::pow (b / a, n); },
                [] (float a, float b, float v) { return std::log (v / a) / std::log (b / a); },
                [] (float a, float b, float v) { return jlimit (a, b, v); });
        else range = NormalisableRange<float> (lo, hi, (d.kind == 'i' || d.kind == 'c') ? 1.0f : 0.0f);
        AudioParameterFloatAttributes attr; attr = attr.withLabel (d.unit);
        if (d.kind == 'c' && d.choices != nullptr)
        {
            StringArray choices; choices.addTokens (d.choices, "|", "");
            attr = attr.withStringFromValueFunction ([choices] (float v, int) { return choices[jlimit (0, choices.size() - 1, roundToInt (v))]; })
                       .withValueFromStringFunction ([choices] (const String& s) { const int i = choices.indexOf (s, true); return i >= 0 ? (float) i : s.getFloatValue(); });
        }
        params[k] = new AudioParameterFloat (ParameterID { d.id, 1 }, String (d.group) + " " + d.label, range, (float) d.def, attr);
        addParameter (params[k]);
    }
    for (int ln = 0; ln < 3; ++ln) for (int k = 0; k < mg::NP; ++k) lineP[ln][k] = mg::PD[k].def;
    teleAudio.assign ((size_t) mg::TELE().N + 8, 0.0f); teleShared = teleAudio;
    pending.reserve (512); work.reserve (512); done.reserve (512);
    for (auto& x : X16) x.assign (2048, 0.f); tl.assign (2048, 0.f); tR2.assign (2048, 0.f);
    startTimerHz (10);
}
N0Processor::~N0Processor() { stopTimer(); }

bool N0Processor::isBusesLayoutSupported (const BusesLayout& l) const
{
    if (l.getMainOutputChannelSet() != AudioChannelSet::stereo()) return false;
    for (int i = 1; i < l.outputBuses.size(); ++i) { const auto& s = l.outputBuses.getReference (i); if (! s.isDisabled() && s != AudioChannelSet::stereo()) return false; }
    return true;
}

// Cola de control hacia el hilo de audio (las funciones se destruyen en el hilo de mensajes).
void N0Processor::push (Fn f) { const SpinLock::ScopedLockType l (queueLock); pending.push_back (std::move (f)); }
void N0Processor::timerCallback() { std::vector<Fn> trash; { const SpinLock::ScopedLockType l (queueLock); trash.swap (done); } }

mg::Engine* N0Processor::line (int i)
{
    i = jlimit (0, 3, i);
    if (i == 3) e3Used = true;   // la línea de FX de batería se activa la primera vez que la interfaz le habla (como en la web)
    return E[i].get();
}

void N0Processor::prepareToPlay (double sampleRate, int)
{
    const bool rebuild = E[0] == nullptr || std::abs (currentSR - sampleRate) > 0.5;
    currentSR = sampleRate;
    if (! rebuild) return;
    for (auto& e : E) e.reset();
    for (int k = 0; k < 4; ++k) { E[k] = std::make_unique<mg::Engine> (sampleRate); if (k > 0) E[k]->sub = 1; if (k == 3) E[3]->dfx = 1; }   // todas las líneas se crean aquí: nunca se reserva memoria en el hilo de audio
    e3Used = false; dh = 0;
    { const SpinLock::ScopedLockType l (queueLock); pending.clear(); work.clear(); }
    replayExtras();
    for (int ln = 0; ln < 4; ++ln) for (int s = 0; s < 7; ++s)
    { std::shared_ptr<MGSample> old; { const ScopedLock sl (stateLock); old = samples[ln][s]; } if (old != nullptr && old->path.isNotEmpty()) loadSample (s, File (old->path), ln); }
}

void N0Processor::renderChunk (float* L, float* R, int off, int n, AudioBuffer<float>& buf)
{
    mg::Engine& E0 = *E[0];
    mg::Engine* E3 = e3Used ? E[3].get() : nullptr;
    // salidas separadas activas: OUT 2..8 para las fuentes del sinte (out_*), OUT 2..16 para las pistas de batería
    int auxOn[NAUX] {}; int nAux = 0;
    for (int k = 0; k < NAUX; ++k) { auto* b = getBus (false, k + 1); auxOn[k] = b != nullptr && b->isEnabled() && b->getNumberOfChannels() >= 2 ? 1 : 0; }
    for (int k = 0; k < 7; ++k) { if (auxOn[k]) nAux = k + 1; else break; }
    E0.auxN = nAux;
    bool drOut = false; for (int t = 0; t < 8; ++t) if (dout[t] > 0 && dout[t] <= NAUX && auxOn[dout[t] - 1]) drOut = true;
    const bool capture = E3 != nullptr || drOut;
    E0.hasExtOut = capture; for (int k = 0; k < 16; ++k) E0.extOut[k] = capture ? X16[k].data() : nullptr;
    const double b0 = E0.beat;
    E0.process (L, R, n);
    for (int j = 0; j < n; ++j) mS = jmax (mS, (double) std::abs (L[j]), (double) std::abs (R[j]));
    auto busPtr = [&] (int k, int ch) -> float* { return buf.getWritePointer (getChannelIndexInProcessBlockBuffer (false, k + 1, ch)) + off; };
    for (int k = 0; k < nAux; ++k) { float* a = busPtr (k, 0); float* b = busPtr (k, 1); for (int j = 0; j < n; ++j) { a[j] += E0.auxL[k][(size_t) j]; b[j] += E0.auxR[k][(size_t) j]; } }
    if (capture)
    {   // pistas de batería con salida propia: salen ya con su nivel y no pasan por la línea de FX
        for (int t = 0; t < 8; ++t) { const int o = dout[t]; if (o <= 0 || o > NAUX || ! auxOn[o - 1]) continue; float* a = busPtr (o - 1, 0); float* b = busPtr (o - 1, 1);
            const float fg = (float) E0.mxFG[t]; for (int j = 0; j < n; ++j) { a[j] += X16[(size_t) (2 * t)][(size_t) j] * fg; b[j] += X16[(size_t) (2 * t + 1)][(size_t) j] * fg; X16[(size_t) (2 * t)][(size_t) j] = 0; X16[(size_t) (2 * t + 1)][(size_t) j] = 0; } }
        if (E3 == nullptr)
        {   // sin línea de FX: el resto de pistas vuelve a la salida principal
            const double gB = 2.5 / 3.0 * E0.S[(size_t) mg::I::mx_db]; for (int t = 0; t < 8; ++t) { const double g = gB * E0.mxFG[t]; for (int j = 0; j < n; ++j) { L[j] += (float) (X16[(size_t) (2 * t)][(size_t) j] * g); R[j] += (float) (X16[(size_t) (2 * t + 1)][(size_t) j] * g); } }
        }
        else
        {
            if (E0.drLive) dh = currentSR * 12;
            if (dh > 0)
            {
                dh -= n; E3->hasExt = true; for (int k = 0; k < 16; ++k) E3->ext[k] = X16[k].data(); E3->beat = b0; E3->dsAge = E0.dsAge; E3->dsVel = E0.dsVel; E3->dsCnt = E0.dsCnt; E3->rcF = E0.rcF; E3->P[mg::I::bpm] = E0.hostTempo != 0 ? E0.bpm : E0.P[mg::I::bpm]; E3->ekRoot = E0.drKeyOn ? E0.drRoot : 9;
                { static const int MXT[8] = { mg::I::mx_pad, mg::I::mx_g1, mg::I::mx_g2, mg::I::mx_g3, mg::I::mx_gg, mg::I::mx_ar, mg::I::mx_ch, mg::I::mx_vx }; static const int MXD[8] = { mg::I::mx_d1, mg::I::mx_d2, mg::I::mx_d3, mg::I::mx_d4, mg::I::mx_d5, mg::I::mx_d6, mg::I::mx_d7, mg::I::mx_d8 }; for (int t = 0; t < 8; ++t) E3->P[(size_t) MXT[t]] = E0.P[(size_t) MXD[t]]; }
                E3->process (tl.data(), tR2.data(), n); E3->ekOut (tl.data(), tR2.data(), n);
                { const float gB = (float) E0.S[(size_t) mg::I::mx_db]; if (gB != 1.0f) for (int j = 0; j < n; ++j) { tl[(size_t) j] *= gB; tR2[(size_t) j] *= gB; } } // fader del bus de batería (post)
                for (int j = 0; j < n; ++j) { mD = jmax (mD, (double) std::abs (tl[(size_t) j]), (double) std::abs (tR2[(size_t) j])); L[j] += tl[(size_t) j]; R[j] += tR2[(size_t) j]; }
            }
        }
    }
    for (int k = 1; k < nl && k < 3; ++k) { if (E[k] == nullptr) continue; auto& Ek = *E[k]; Ek.process (tl.data(), tR2.data(), n);
        for (int j = 0; j < n; ++j) mL[k] = jmax (mL[k], (double) std::abs (tl[(size_t) j]), (double) std::abs (tR2[(size_t) j]));
        for (int i = 0; i + 2 < E0.dsLgN; i += 3) Ek.dsHit ((int) E0.dsLg[i], (int) E0.dsLg[i + 1] - n, E0.dsLg[i + 2]);   // los golpes de batería también agachan las líneas 2 y 3
        if (E0.dsSig && Ek.dsSig) { std::copy (E0.dsEnvB.begin(), E0.dsEnvB.end(), Ek.dsEnvB.begin()); Ek.dsEz = 0; }
        if (E0.P[mg::I::dr_solo] >= 1) continue; for (int j = 0; j < n; ++j) { L[j] += tl[(size_t) j]; R[j] += tR2[(size_t) j]; } }
    E0.dsLgN = 0;
    E0.masterOut (L, R, n);
    for (int j = 0; j < n; ++j) { const double a = std::abs (L[j]), b = std::abs (R[j]); pk[0] = jmax (pk[0], a); pk[1] = jmax (pk[1], b); sq[0] += a * a; sq[1] += b * b; }
    mn += n;
}

void N0Processor::processBlock (AudioBuffer<float>& buffer, MidiBuffer& midi)
{
    ScopedNoDenormals noDenormals;
    const int total = buffer.getNumSamples();
    for (int ch = 0; ch < buffer.getNumChannels(); ++ch) buffer.clear (ch, 0, total);
    if (E[0] == nullptr || buffer.getNumChannels() < 2) return;
    {   const SpinLock::ScopedTryLockType l (queueLock); if (l.isLocked() && work.empty() && ! pending.empty()) work.swap (pending); }
    for (auto& f : work) f();
    if (! work.empty()) { const SpinLock::ScopedTryLockType l (queueLock); if (l.isLocked() && done.empty()) done.swap (work); }
    if (! work.empty()) for (auto& f : work) f = [] {};
    mg::Engine& e = *E[0];
    for (int k = 0; k < mg::NP; ++k) { const double v = (double) params[k]->get(); if (v != e.P[(size_t) k]) e.setParam (k, v); }
    static const int SHARED[] = { mg::I::bpm, mg::I::play, mg::I::latch, mg::I::chcut, mg::I::auto_, mg::I::autolen };
    for (int ln = 1; ln < 3; ++ln) if (E[ln] != nullptr && ln < nl) { auto& x = *E[ln]; for (int k = 0; k < mg::NP; ++k) if (x.P[(size_t) k] != lineP[ln][k]) x.setParam (k, lineP[ln][k]); for (int k : SHARED) x.setParam (k, (double) params[k]->get()); }
    if (auto* ph = getPlayHead())
        if (auto pos = ph->getPosition())
        {
            const auto tempo = pos->getBpm(); const auto ppq = pos->getPpqPosition();
            for (int ln = 0; ln < 3; ++ln) if (E[ln] != nullptr) E[ln]->transport (tempo ? *tempo : e.P[mg::I::bpm], ppq ? *ppq : E[ln]->beat, pos->getIsPlaying() && ppq.hasValue());
        }
    float* L = buffer.getWritePointer (0); float* R = buffer.getWritePointer (1);
    auto it = midi.cbegin(); int pos = 0;
    while (pos < total)
    {
        while (it != midi.cend() && (*it).samplePosition <= pos)
        {
            const auto m = (*it).getMessage();
            for (int ln = 0; ln < 4; ++ln) if (E[ln] != nullptr && (ln == 0 || (ln < 3 && ln < nl) || (ln == 3 && e3Used)))   // las notas llegan a todas las líneas (como en la web)
            {
                auto& x = *E[ln];
                if (m.isNoteOn()) x.noteOn (m.getNoteNumber(), m.getFloatVelocity());
                else if (m.isNoteOff()) x.noteOff (m.getNoteNumber());
                else if (m.isAllNotesOff() || m.isAllSoundOff()) x.panic();
            }
            ++it;
        }
        int n = jmin (128, total - pos);
        if (it != midi.cend()) n = jlimit (1, n, (*it).samplePosition - pos);
        renderChunk (L + pos, R + pos, pos, n, buffer);
        pos += n;
    }
    midi.clear();
    tcount += total;
    if (tcount >= trN)
    {
        const SpinLock::ScopedTryLockType l (teleLock);
        if (l.isLocked())
        {
            tcount = 0; const auto& TL = mg::TELE();
            mg::Engine* src = sel == 3 && e3Used ? E[3].get() : E[(size_t) jlimit (0, jmax (0, nl - 1), sel)].get();
            src->tele (teleAudio.data()); if (sel > 0) E[0]->teleDr (teleAudio.data());
            const double q = (double) jmax (1LL, mn); float* o = teleAudio.data() + TL.MTR;
            o[0] = (float) pk[0]; o[1] = (float) pk[1]; o[2] = (float) std::sqrt (sq[0] / q); o[3] = (float) std::sqrt (sq[1] / q);
            auto& z = mtrAudio; std::fill (z.begin(), z.end(), 0.f); const double g = E[0]->mtrG != 0 ? E[0]->mtrG : 1;
            for (int k = 0; k < 10; ++k) z[(size_t) k] = (float) (E[0]->mtr[(size_t) k] * g); std::fill (E[0]->mtr.begin(), E[0]->mtr.end(), 0.0);
            z[10] = (float) mS; for (int k = 0; k < 8; ++k) z[(size_t) (11 + k)] = (float) E[0]->mtrD[(size_t) k]; std::fill (E[0]->mtrD.begin(), E[0]->mtrD.end(), 0.0);
            for (int k = 1; k < 3; ++k) { const int b = 24 + (k - 1) * 11; if (E[k] != nullptr && k < nl) { const double g2 = E[k]->mtrG != 0 ? E[k]->mtrG : 1; for (int i = 0; i < 10; ++i) z[(size_t) (b + i)] = (float) (E[k]->mtr[(size_t) i] * g2); std::fill (E[k]->mtr.begin(), E[k]->mtr.end(), 0.0); z[(size_t) (b + 10)] = (float) mL[k]; } mL[k] = 0; }
            z[19] = (float) mD; z[22] = (float) E[0]->mtrSb; E[0]->mtrSb = 0; z[20] = (float) pk[0]; z[21] = (float) pk[1]; mS = 0; mD = 0;
            pk[0] = pk[1] = sq[0] = sq[1] = 0; mn = 0;
            teleShared.swap (teleAudio); mtrShared.swap (mtrAudio); teleFresh = true;
        }
    }
}

bool N0Processor::readTelemetry (std::vector<float>& dest, std::vector<float>& meters)
{
    const SpinLock::ScopedLockType l (teleLock);
    if (! teleFresh) return false;
    dest = teleShared; meters = mtrShared; teleFresh = false; return true;
}

void N0Processor::setParamFromUI (int index, double value)
{
    if (index < 0 || index >= mg::NP) return;
    auto* p = params[index];
    p->beginChangeGesture(); p->setValueNotifyingHost (p->convertTo0to1 ((float) value)); p->endChangeGesture();
}

static std::vector<float> b64floats (const String& s) { MemoryOutputStream out; if (! Base64::convertFromBase64 (out, s)) return {}; std::vector<float> f (out.getDataSize() / 4); std::memcpy (f.data(), out.getData(), f.size() * 4); return f; }
static std::vector<uint8_t> b64bytes (const String& s) { MemoryOutputStream out; if (! Base64::convertFromBase64 (out, s)) return {}; std::vector<uint8_t> b (out.getDataSize()); std::memcpy (b.data(), out.getData(), b.size()); return b; }

void N0Processor::applyMsg (const String& json) { const std::string s = json.toStdString(); applyParsed (mg::Json::parse (s)); }

// Traduce un mensaje de la interfaz (mismo formato que la web) a una llamada al motor de la línea indicada.
void N0Processor::applyParsed (const mg::Json& m)
{
    const std::string t = m["t"].str;
    if (t == "batch") { const auto& a = m["a"]; for (size_t i = 0; i < a.size(); ++i) applyParsed (a[i]); return; }
    if (t == "tr") { trN = jmax (1024, m["n"].i()); return; }
    if (t == "lines") { const int n = jlimit (1, 3, m["n"].i (1)); push ([this, n] { nl = n; }); return; }
    if (t == "sel") { const int i = m["i"].i(); push ([this, i] { sel = i; }); return; }
    if (t == "dout") { std::vector<int> d; const auto& a = m["a"]; for (int k = 0; k < 8; ++k) d.push_back (jlimit (0, NAUX, a[(size_t) k].i())); push ([this, d] { for (int k = 0; k < 8; ++k) dout[k] = d[(size_t) k]; }); return; }
    const int ln = jlimit (0, 3, m["ln"].i());
    if (t == "p" && ln > 0 && ln < 3) { const int k = m["k"].i(); if (k >= 0 && k < mg::NP) lineP[ln][k] = jlimit (mg::PD[k].min, mg::PD[k].max, m["v"].d()); return; }
    if (t == "p" && ln == 0) { setParamFromUI (m["k"].i(), m["v"].d()); return; }
    if (t == "pall" && ln == 0) { const auto a = m["a"].nums(); for (int k = 0; k < mg::NP && k < (int) a.size(); ++k) setParamFromUI (k, a[(size_t) k]); return; }
    if (t == "pall" && ln > 0 && ln < 3) { const auto a = m["a"].nums(); for (int k = 0; k < mg::NP && k < (int) a.size(); ++k) lineP[ln][k] = jlimit (mg::PD[k].min, mg::PD[k].max, a[(size_t) k]); return; }
    if (t == "wt" && m["h"].isStr()) { auto h = b64floats (m["h"].str); const int s = m["s"].i(), nf = m["nf"].i (1); if (h.size() < (size_t) nf * mg::HN * 2) return; push ([this, ln, h, s, nf] { line (ln)->setTable (s, h, nf); }); return; }
    if (t == "map" && m["b"].isStr()) { auto b = b64bytes (m["b"].str); const int w = m["w"].i(); if (b.size() < (size_t) (mg::MAPN * mg::MAPN)) return; push ([this, ln, b, w] { line (ln)->setMap (w, b); }); return; }
    if (t == "sample" && ! m["l"].isArr()) { unloadSample (m["s"].i(), ln); return; }
    /* SUB modo Reese: las wavetables se construyen aquí (hilo de mensajes) para que el audio no tenga que hacerlo */
    if (t == "rzs") { const auto& v = m["v"]; rz::prewarm (0); for (int w = 0; w < 3; ++w) rz::prewarm (v[(size_t) (rz::a_wt + w * 25)].d()); }
    if (t == "rzp") { const int i = m["i"].i(); if (i == rz::a_wt || i == rz::b_wt || i == rz::c_wt) rz::prewarm (m["v"].d()); }
    auto mp = std::make_shared<mg::Json> (m);
    push ([this, ln, mp] { line (ln)->applyMsg (*mp); });
}

void N0Processor::storeExtras (const String& json) { const ScopedLock sl (stateLock); extras = json; }
void N0Processor::replayExtras()
{
    String x; { const ScopedLock sl (stateLock); x = extras; }
    if (x.isEmpty()) return;
    const mg::Json j = mg::Json::parse (x.toStdString()); const auto& a = j["eng"];
    for (size_t i = 0; i < a.size(); ++i) applyParsed (a[i]);
}

var N0Processor::loadSample (int slot, const File& file, int ln)
{
    ln = jlimit (0, 3, ln);
    if (slot < 0 || slot > 6 || ! file.existsAsFile()) return {};
    std::unique_ptr<AudioFormatReader> reader (formats.createReaderFor (file));
    if (reader == nullptr || reader->lengthInSamples < 2 || reader->sampleRate <= 0) return {};
    const int srcN = (int) jmin<int64> (reader->lengthInSamples, (int64) (reader->sampleRate * (slot == 4 || slot == 6 ? 10.0 : 90.0)));
    AudioBuffer<float> in ((int) jmax (2u, reader->numChannels), srcN);
    reader->read (&in, 0, srcN, 0, true, true);
    if (reader->numChannels < 2) in.copyFrom (1, 0, in, 0, 0, srcN);
    auto smp = std::make_shared<MGSample>();
    smp->name = file.getFileName(); smp->path = file.getFullPathName();
    if (file.getParentDirectory().getFileName() == "Samples" && smp->name.containsChar ('_') && smp->name.upToFirstOccurrenceOf ("_", false, false).containsOnly ("0123456789abcdef"))
        smp->name = smp->name.fromFirstOccurrenceOf ("_", false, false);
    const double ratio = reader->sampleRate / currentSR;
    const int outN = jmax (2, (int) std::floor (srcN / ratio));
    smp->l.resize ((size_t) outN); smp->r.resize ((size_t) outN);
    for (int ch = 0; ch < 2; ++ch)
    {
        const float* s = in.getReadPointer (ch); float* d = ch ? smp->r.data() : smp->l.data();
        if (std::abs (ratio - 1.0) < 1.0e-9) { for (int i = 0; i < outN; ++i) d[i] = s[i]; continue; }
        const double st = ratio > 1 ? 1 / ratio : 1, sp = st * mg::SNL; const double* T = mg::SNT();
        for (int i = 0; i < outN; ++i)
        {
            const double p = i * ratio; const int a = (int) p; const double f = p - a; double acc = 0;
            { double x = f * sp; for (int k = a; x < mg::SNE && k >= 0; x += sp, k--) { if (k >= srcN) continue; const int q = (int) x; acc += s[k] * (T[q] + (T[q + 1] - T[q]) * (x - q)); } }
            { double x = (1 - f) * sp; for (int k = a + 1; x < mg::SNE && k < srcN; x += sp, k++) { const int q = (int) x; acc += s[k] * (T[q] + (T[q + 1] - T[q]) * (x - q)); } }
            d[i] = (float) (acc * st);
        }
    }
    for (int j = 0; j < 256; ++j)
    {
        const int a = (int) ((int64) j * outN / 256), b = (int) ((int64) (j + 1) * outN / 256), st = jmax (1, (b - a) / 300); float mx = 0;
        for (int k = a; k < b; k += st) mx = jmax (mx, std::abs (smp->l[(size_t) k]), std::abs (smp->r[(size_t) k]));
        smp->overview.add (mx);
    }
    std::shared_ptr<MGSample> old;
    { const ScopedLock sl (stateLock); old = samples[ln][slot]; samples[ln][slot] = smp; }
    auto lc = std::make_shared<std::vector<float>> (smp->l), rc = std::make_shared<std::vector<float>> (smp->r);   // copias hechas aquí: en el hilo de audio solo se mueven
    push ([this, lc, rc, old, slot, ln] { const int n = (int) lc->size(); line (ln)->setSample (slot, std::move (*lc), std::move (*rc), n); });
    auto* o = new DynamicObject();
    o->setProperty ("s", slot); o->setProperty ("ln", ln); o->setProperty ("name", smp->name); o->setProperty ("ov", smp->overview); o->setProperty ("dur", outN / currentSR);
    return var (o);
}

var N0Processor::sampleData (int slot, int ln)
{
    ln = jlimit (0, 3, ln); if (slot < 0 || slot > 6) return {};
    String name, path;
    { const ScopedLock sl (stateLock); if (samples[ln][slot] == nullptr) return {}; name = samples[ln][slot]->name; path = samples[ln][slot]->path; }
    const File f (path); if (! f.existsAsFile() || f.getSize() > (int64) 64 * 1024 * 1024) return {};
    MemoryBlock mb; if (! f.loadFileAsData (mb)) return {};
    auto* o = new DynamicObject(); o->setProperty ("name", name); o->setProperty ("b64", Base64::toBase64 (mb.getData(), mb.getSize())); return var (o);
}

var N0Processor::loadSampleData (int slot, const String& name, const String& b64, int ln)
{
    ln = jlimit (0, 3, ln); if (slot < 0 || slot > 6 || b64.isEmpty()) return {};
    MemoryOutputStream mo; if (! Base64::convertFromBase64 (mo, b64) || mo.getDataSize() < 16) return {};
    const File dir = File::getSpecialLocation (File::userDocumentsDirectory).getChildFile ("N00000 V.59").getChildFile ("Samples"); dir.createDirectory();
    String legal = File::createLegalFileName (name); if (legal.isEmpty()) legal = "sample.wav";
    const File f = dir.getChildFile (String::toHexString (b64.hashCode64()) + "_" + legal);
    if (! (f.existsAsFile() && f.getSize() == (int64) mo.getDataSize())) if (! f.replaceWithData (mo.getData(), mo.getDataSize())) return {};
    var r = loadSample (slot, f, ln);
    if (auto* o = r.getDynamicObject()) o->setProperty ("name", name);
    { const ScopedLock sl (stateLock); if (samples[ln][slot] != nullptr) samples[ln][slot]->name = name; }
    return r;
}

void N0Processor::unloadSample (int slot, int ln)
{
    ln = jlimit (0, 3, ln); if (slot < 0 || slot > 6) return;
    std::shared_ptr<MGSample> old; { const ScopedLock sl (stateLock); old = samples[ln][slot]; samples[ln][slot].reset(); }
    push ([this, old, slot, ln] { line (ln)->setSample (slot, {}, {}, 0); });
}

var N0Processor::busInfo()
{
    Array<var> a; for (int k = 0; k < NAUX; ++k) { auto* b = getBus (false, k + 1); a.add (b != nullptr && b->isEnabled() ? 1 : 0); } return var (a);
}

var N0Processor::stateForUI()
{
    auto* o = new DynamicObject();
    Array<var> p; for (int k = 0; k < mg::NP; ++k) p.add ((double) params[k]->get());
    o->setProperty ("p", p); o->setProperty ("sr", currentSR); o->setProperty ("bus", busInfo());
    Array<var> files; const ScopedLock sl (stateLock);
    o->setProperty ("x", extras);
    for (int ln = 0; ln < 4; ++ln) for (int s = 0; s < 7; ++s) if (samples[ln][s] != nullptr) { auto* f = new DynamicObject(); f->setProperty ("s", s); f->setProperty ("ln", ln); f->setProperty ("name", samples[ln][s]->name); f->setProperty ("ov", samples[ln][s]->overview); files.add (var (f)); }
    o->setProperty ("files", files);
    return var (o);
}

void N0Processor::getStateInformation (MemoryBlock& destData)
{
    auto* o = new DynamicObject();
    o->setProperty ("format", "n00000-v59-vst3"); o->setProperty ("version", 1);
    auto* p = new DynamicObject(); for (int k = 0; k < mg::NP; ++k) p->setProperty (mg::PD[k].id, (double) params[k]->get()); o->setProperty ("p", var (p));
    { const ScopedLock sl (stateLock); o->setProperty ("x", extras);
      auto* f = new DynamicObject(); for (int ln = 0; ln < 4; ++ln) for (int s = 0; s < 7; ++s) if (samples[ln][s] != nullptr) f->setProperty ((ln ? "l" + String (ln) : String()) + "s" + String (s), samples[ln][s]->path); o->setProperty ("files", var (f)); }
    Array<var> d; for (int k = 0; k < 8; ++k) d.add (dout[k]); o->setProperty ("dout", d);
    const String json = JSON::toString (var (o), true);
    destData.append (json.toRawUTF8(), json.getNumBytesAsUTF8());
}

void N0Processor::setStateInformation (const void* data, int sizeInBytes)
{
    const var j = JSON::parse (String::fromUTF8 ((const char*) data, sizeInBytes));
    if (j["format"].toString() != "n00000-v59-vst3") return;
    for (int k = 0; k < mg::NP; ++k) { const var v = j["p"][mg::PD[k].id]; if (v.isInt() || v.isInt64() || v.isDouble()) params[k]->setValueNotifyingHost (params[k]->convertTo0to1 ((float) (double) v)); }
    if (auto* d = j["dout"].getArray()) { std::vector<int> dd; for (int k = 0; k < 8; ++k) dd.push_back (k < d->size() ? (int) (*d)[k] : 0); push ([this, dd] { for (int k = 0; k < 8; ++k) dout[k] = dd[(size_t) k]; }); }
    storeExtras (j["x"].toString());
    replayExtras();
    if (auto* files = j["files"].getDynamicObject())
        for (auto& kv : files->getProperties())
        { const String key = kv.name.toString(); const int s = key.getTrailingIntValue(), ln = key.startsWithChar ('l') ? key.substring (1).getIntValue() : 0; const File f (kv.value.toString()); if (f.existsAsFile()) loadSample (s, f, ln); else unloadSample (s, ln); }
    if (auto* ed = dynamic_cast<N0Editor*> (getActiveEditor())) ed->reloadPage();
}

AudioProcessorEditor* N0Processor::createEditor() { return new N0Editor (*this); }
AudioProcessor* JUCE_CALLTYPE createPluginFilter() { return new N0Processor(); }
