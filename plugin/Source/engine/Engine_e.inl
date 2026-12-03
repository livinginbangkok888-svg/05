// Engine: megaBlock (fuente Mega: raw/sample/osc/wavetable/sampler/scan + imagen + DSP + phaser/flanger) y granulador — traducción directa de la web.
#pragma once
namespace mg {
inline void Engine::megaBlock (int N) { auto& nsl = bnSL; auto& nsr = bnSR; const double dt = N / sr, bt = beat, bpm_ = bpm;
  const int mode = toI32 (P[I::mode]), play = toI32 (P[I::play]); const bool indep = P[I::indep] >= 1 && (mode == 2 || mode == 3 || mode == 4); const int wsel = toI32 (P[I::wave]);
  fxOrd(); const int ordP = ordOn ? 0 : 1, eqP = toI32 (P[I::rt_eq]) & ordP; const double fl = S[I::eqfl], fm_ = S[I::eqfm], fh = S[I::eqfh], gl_ = eqP ? S[I::eql] : 0, gm = eqP ? S[I::eqm] : 0, gh = eqP ? S[I::eqh] : 0;
  eqRL.update (fl, fm_, fh, gl_, gm, gh, sr); eqRR.update (fl, fm_, fh, gl_, gm, gh, sr); eqSm.update (fl, fm_, fh, gl_, gm, gh, sr); eqSy.update (fl, fm_, fh, gl_, gm, gh, sr);
  const int ss = toI32 (P[I::ssync]);
  if (ss < 8) { const double c = bt / SYNCB[ss], ci = std::floor (c); if (ci != scanCyc) { scanCyc = ci; scanHold = r.next() * 2 - 1; } scanPh = c - ci; }
  else { scanPh += S[I::srate] * dt; if (scanPh >= 1) { scanPh = frac (scanPh); scanHold = r.next() * 2 - 1; } }
  const int slo = toI32 (P[I::slfo]); const double lv = slo == 1 ? std::sin (TAU * scanPh) : slo == 2 ? scanHold : 0;
  const double fsc = clamp (S[I::scan] + lv * S[I::sdepth] * 0.5 + md[1] * 0.3, 0, 1); fscan = fsc;
  const int gsy = toI32 (P[I::gatesync]); int gtd = 0;
  if (gsy < 8) { gatePh = frac (bt / SYNCB[gsy]); gtd = gatePh < S[I::gwid] ? 1 : 0; }
  else if (S[I::grate] > 0) { gatePh += S[I::grate] * dt; if (gatePh > 1) gatePh -= 1; gtd = gatePh < S[I::gwid] ? 1 : 0; }
  gated = gtd; const int dirV = toI32 (P[I::dir]);
  scanClock += N;
  if (scanClock >= sr / 60) { scanClock = 0; const auto& map = mapA; const double th = P[I::thr]; const int pos = std::min (MAPN - 1, (int) std::floor (fsc * MAPN));
    if (gtd) std::fill (nt.begin(), nt.end(), -0.8f); else for (int i = 0; i < 512; i++) { const int q = i >> 1; nt[(size_t) i] = map[(size_t) (dirV ? q * MAPN + pos : pos * MAPN + q)] > th ? 0.8f : -0.8f; }
    for (int i = 0; i < 512; i++) old[(size_t) i] = (float) (old[(size_t) i] + (wt[(size_t) i] - old[(size_t) i]) * tableFade); std::swap (wt, nt); tableFade = 0; }
  if (hasExt) { nrOn = 0; ncOn = 0; d2Cap = 0; return; }
  const double cSepW = clamp (S[I::sep], 0, 1);
  { const int on = indep && P[I::nrv] >= 1 ? 1 : 0; if (on && ! nrOn) { std::fill (nrB.begin(), nrB.end(), 0.f); std::fill (nrE.begin(), nrE.end(), 0.f); std::fill (nrLp.begin(), nrLp.end(), 0.f); std::fill (nrW.begin(), nrW.end(), 0); } nrOn = on; if (on) nrvSetup (N, bt); } ncOn = indep && P[I::ncr] >= 1 ? 1 : 0;
  d2Cap = indep && (mode == 2 || mode == 3 || mode == 4) && ! d2B.empty() && toI32 (P[I::d2mode]) == 1 && (P[I::d2on] >= 1 || d2G > 0.001) ? 1 : 0; if (d2Cap != 0) std::fill (d2V.begin(), d2V.begin() + NV * 128, 0.f);
  if (mode == 3 || mode == 4) mvSetup (dirV, cSepW * 0.09, sc15);
  if (mode == 3) wtsRender (N, indep, dirV, cSepW * 0.09, sc15); else if (mode == 4) smpRender (N, indep); else if (mode == 5) sqRender (N); else if (mode == 6) ioRender (N);
  if (bnNote != 0 && (mode == 3 || mode == 4)) { for (int n = 0; n < N; n++) { const auto& o = bnMix (wvl[(size_t) n], wvr[(size_t) n], nsL[0][(size_t) n], nsR[0][(size_t) n], nsL[1][(size_t) n], nsR[1][(size_t) n]); wvl[(size_t) n] = (float) o[0]; wvr[(size_t) n] = (float) o[1]; } for (int k = 0; k < 2; k++) { std::fill (nsL[k].begin(), nsL[k].end(), 0.f); std::fill (nsR[k].begin(), nsR[k].end(), 0.f); } }
  const double imgT = S[I::imgmix];
  const double det = std::max (0.0, S[I::det] + md[2] * 0.01), fmA = std::max (0.0, S[I::fm] + md[3]), nzA = S[I::noise];
  int cnt = 0;
  for (int i = 0; i < NV; i++) { auto& vv = v[(size_t) i]; const auto& c = vc[(size_t) i]; if (vv.note < 0) continue; vv.freq = mtof (vv.note); vv.bin = clamp (std::log (vv.freq / 20) / std::log (1000.0), 0, 1); if (vv.gate != 0 || vv.env > 1e-3) cnt++;
    if (indep) { vv.eq.update (fl, fm_, fh, gl_, gm, gh, sr); if (c[1] < 8) vv.lfo = frac (bt / SYNCB[toI32 (c[1])] + i / 6.0); if (c[6] < 8) vv.panPh = frac (bt / SYNCB[toI32 (c[6])]); } }
  const double normT = 1.0 / std::max (1, cnt), ca = 1 - std::exp (-1 / (S[I::atk] * sr)), crl = 1 - std::exp (-1 / (S[I::rel] * sr)), velA = S[I::vel];
  const bool kt = P[I::keytrk] >= 1 && lastNote >= 0 && play != 0; const double rawF = kt ? mtof (lastNote) : S[I::rawhz], smRate = S[I::smspeed] * (kt ? std::pow (2.0, (lastNote - 60) / 12) : 1);
  const double gT = play == 0 ? 1 : (anyGate() ? 1 : 0), gVel = play == 0 ? 1 : 1 - velA + velA * lastVel;
  const double bandSlew = std::min (std::max (0.0, S[I::glide]), sc);
  const double tAF = S[I::afint]; sAF += (tAF - sAF) * 0.01 * N / 128;
  const double tLP = std::min (sr * 0.49, 20000 * std::pow (std::max (20.0, S[I::aflo]) / 20000, sAF)), tHP = 20 * std::pow (std::max (20.0, S[I::afhi]) / 20, sAF);
  const double cSep = clamp (S[I::sep], 0, 1), cWidth = (toI32 (P[I::rt_wid]) & ordP) ? clamp (S[I::mwidth], 0, 2) : 1, fold = std::max (1.0, S[I::fold] * std::pow (2.0, md[11] * 1.5)), dspT = P[I::dspon] >= 1 && (toI32 (P[I::rt_dsp]) & ordP) ? 1 : 0;
  for (int b = 0; b < NB; b++) { const double idx = b * 511.0 / 63; tgL[(size_t) b] = (float) maskAt (idx - cSep * 72); tgR[(size_t) b] = (float) maskAt (idx + cSep * 72); }
  const double injR = S[I::injraw], injS = S[I::injsm], vol = S[I::mvol], sepV = cSep * 0.09, sm_ = sc15, k25 = sc25;
  const bool phOn = P[I::phon] >= 1 && (toI32 (P[I::rt_ph]) & ordP) != 0, flOn = P[I::flon] >= 1 && (toI32 (P[I::rt_fl]) & ordP) != 0; const int phsy = toI32 (P[I::phsync]), flsy = toI32 (P[I::flsync]);
  if (phsy < 8) phP = frac (bt / SYNCB[phsy]); if (flsy < 8) phF = frac (bt / SYNCB[flsy]);
  const double phR = phsy < 8 ? bpm_ / 60 / SYNCB[phsy] : S[I::phhz], flR = flsy < 8 ? bpm_ / 60 / SYNCB[flsy] : S[I::flhz];
  const bool fxAct = phOn || flOn || mixP > 1e-4 || mixF > 1e-4;
  const double mrev = S[I::mrev]; if (mrev > 0.001) mrOn = (int) (sr * 8); const bool mrAct = mrOn > 0; if (mrAct) mrOn -= N;
  FxCh& f0 = fx[0]; FxCh& f1 = fx[1];
  const bool hasS = smN > 1 && ! smL.empty();
  double sStart = 0, sEnd = 1, sLen = 1, sFade = 0;
  if (hasS) { sStart = std::floor (clamp (S[I::trima], 0, 0.99) * smN); sEnd = std::max (sStart + 1, std::floor (clamp (S[I::trimb], 0.01, 1) * smN)); sLen = sEnd - sStart; sFade = std::min (std::floor (sLen / 3), std::max (1.0, jround (sr * 0.012 * smRate))); }
  for (int n = 0; n < N; n++) {
    sSep += (cSep - sSep) * sc; sWidth += (cWidth - sWidth) * sc; sVol += (vol - sVol) * sc; normS += (normT - normS) * sc;
    genv += (gT * gVel - genv) * (gT * gVel > genv ? ca : crl);
    lpF += (tLP - lpF) * 0.005; hpF += (tHP - hpF) * 0.005;
    if ((n & 7) == 0) { f0.lp.lowpass (lpF, sr, 0.5); f0.hp.highpass (hpF, sr, 0.5); f1.lp.lowpass (lpF, sr, 0.5); f1.hp.highpass (hpF, sr, 0.5); }
    const double off = sSep * 0.12, pL = rawPhase - off, pR = rawPhase + off; tableFade = std::min (1.0, tableFade + 1 / (sr * 0.012));
    const double oL = waveAt (old, pL), oR = waveAt (old, pR), rawL = oL + (waveAt (wt, pL) - oL) * tableFade, rawR = oR + (waveAt (wt, pR) - oR) * tableFade;
    rawPhase = frac (rawPhase + rawF / sr);
    double l, rr;
    if (mode == 0) { eqRL.run (rawL); eqRR.run (rawR); l = eqRL.y * genv; rr = eqRR.y * genv; }
    else if (mode >= 3) {
      const double wl = wvl[(size_t) n], wr = wvr[(size_t) n]; imgA += (imgT - imgA) * 0.002;
      if (! indep && imgA > 0.002) { const double source = (wl + wr) * 0.5; double sumL = 0, sumR = 0;
        for (int b = 0; b < NB; b++) { const size_t bb = (size_t) b; bandL[bb] = (float) (bandL[bb] + (tgL[bb] - bandL[bb]) * bandSlew); bandR[bb] = (float) (bandR[bb] + (tgR[bb] - bandR[bb]) * bandSlew); const double y = bb0[bb] * source - bb0[bb] * bx2[bb] - ba1[bb] * by1[bb] - ba2[bb] * by2[bb]; bx2[bb] = bx1[bb]; bx1[bb] = source; by2[bb] = by1[bb]; by1[bb] = y; sumL += y * bandL[bb]; sumR += y * bandR[bb]; }
        const double im = imgA; l = wl * (1 - im) + sumL * 0.125 * IMK * im; rr = wr * (1 - im) + sumR * 0.125 * IMK * im; }
      else { l = wl; rr = wr; } }
    else {
      double sample = 0;
      if (hasS) { if (playhead < sStart || playhead >= sEnd) playhead = sStart; sample = sampleAt (smL, playhead, sEnd);
        if (sFade > 0 && playhead >= sEnd - sFade) { const double f = (playhead - (sEnd - sFade)) / sFade; sample += (sampleAt (smL, sStart + playhead - (sEnd - sFade), sEnd) - sample) * f; }
        playhead += smRate; if (playhead >= sEnd) playhead = sStart + sFade + std::fmod (playhead - sEnd, std::max (1.0, sLen - sFade)); }
      double source = 0, vl = 0, vr = 0;
      if (mode == 1) { eqSm.run (sample); source = eqSm.y * genv; }
      else {
        double osc = 0;
        for (int i = 0; i < NV; i++) { auto& vv = v[(size_t) i]; if (vv.note < 0) continue; const double tg = vv.gate != 0 ? 1 - velA + velA * vv.vel : 0; vv.env += (tg - vv.env) * (tg > vv.env ? ca : crl); if (vv.env < 1e-5 && vv.gate == 0) { vv.env = 0; continue; }
          vv.ph = frac (vv.ph + vv.freq / sr); vv.fmph = frac (vv.fmph + vv.freq * 0.5 / sr); const double p = frac (vv.ph + SIN[(size_t) (toI32 (vv.fmph * SINN) & SINM)] * fmA); double o = wave (wsel, p);
          if (det > 0) { vv.dph = frac (vv.dph + vv.freq * (1 + det) / sr); o = (o + wave (wsel, vv.dph)) * 0.5; }
          if (! indep) { osc += o * vv.env; continue; }
          const auto& c = vc[(size_t) i]; if (c[1] >= 8) vv.lfo = frac (vv.lfo + std::max (0.001, (double) c[2]) / sr); else vv.lfo = frac (vv.lfo + bpm_ / 60 / SYNCB[toI32 (c[1])] / sr);
          const double mod = c[0] >= 1 ? SIN[(size_t) (toI32 (vv.lfo * SINN) & SINM)] : 0; vv.mod = mod;
          if ((toI32 (mtime + i * 7) & 63) == 0) { const double pos = clamp (fsc + mod * c[3] / 200, 0, 1), posL = clamp (pos - sepV, 0, 1), posR = clamp (pos + sepV, 0, 1);
            vv.tL = dirV ? pixel (posL, vv.bin) : pixel (vv.bin, posL); vv.tR = dirV ? pixel (posR, vv.bin) : pixel (vv.bin, posR); vPL[(size_t) i] = (float) posL; vPR[(size_t) i] = (float) posR; vBand[(size_t) i] = (float) vv.bin; }
          vv.gl += (vv.tL - vv.gl) * sm_; vv.gr += (vv.tR - vv.gr) * sm_;
          vv.eq.run (o * (1 - nzA) + (nz.next() * 2 - 1) * nzA); double x = vv.eq.y * vv.env;
          const double tD = clamp ((c[10] + mod * c[11]) / 100, 0, 1); vv.mixD += (tD - vv.mixD) * sm_; vv.downPh += clamp (c[9], 500, sr) / sr; if (vv.downPh >= 1) { vv.downPh -= 1; vv.held = x; } x = x * (1 - vv.mixD) + vv.held * vv.mixD; if (ncOn) { ncRun (vv, c, x, x, sm_); x = cO0; }
          if (c[6] >= 8) vv.panPh = frac (vv.panPh + std::max (0.001, (double) c[7]) / sr); else vv.panPh = frac (vv.panPh + bpm_ / 60 / SYNCB[toI32 (c[6])] / sr);
          const double pt = clamp (c[4] / 100.0 + (c[5] >= 1 ? SIN[(size_t) (toI32 (frac (vv.panPh + i * S[I::pcasc]) * SINN) & SINM)] * c[8] / 100.0 : 0), -1, 1); vv.panS += (pt - vv.panS) * sm_; const double pg = (vv.panS + 1) * PI / 4;
          const double aL = x * vv.gl * std::cos (pg) * std::sqrt (2.0), aR = x * vv.gr * std::sin (pg) * std::sqrt (2.0);
          if (nrOn) { nrvRun (i, aL, aR); nrBL[(size_t) n] = (float) (nrBL[(size_t) n] + nrO0); nrBR[(size_t) n] = (float) (nrBR[(size_t) n] + nrO1); nrN[(size_t) i] = n; }
          if (d2Cap != 0) d2V[(size_t) (i * 128 + n)] = (float) (d2V[(size_t) (i * 128 + n)] + (aL + aR) * 0.5);
          const int sp = bnVS[(size_t) i]; if (sp) { nsl[(size_t) sp - 1] += aL; nsr[(size_t) sp - 1] += aR; } else { vl += aL; vr += aR; } }
        if (nrOn) for (int i = 0; i < NV; i++) if (nrN[(size_t) i] != n && nrE[(size_t) i] > 1e-7 && nrG[(size_t) i] > 0) { nrvRun (i, 0, 0); nrBL[(size_t) n] = (float) (nrBL[(size_t) n] + nrO0); nrBR[(size_t) n] = (float) (nrBR[(size_t) n] + nrO1); }
        eqSy.run (osc * normS * (1 - nzA) + (nz.next() * 2 - 1) * nzA * std::min (1.0, genv * 4 + (play == 0 ? 1 : 0))); source = eqSy.y;
      }
      if (indep) { if (bnNote != 0) { const auto& o = bnMix (vl, vr, nsl[0], nsr[0], nsl[1], nsr[1]); vl = o[0]; vr = o[1]; nsl[0] = nsr[0] = nsl[1] = nsr[1] = 0; } l = vl * normS; rr = vr * normS; }
      else { double sumL = 0, sumR = 0;
        for (int b = 0; b < NB; b++) { const size_t bb = (size_t) b; bandL[bb] = (float) (bandL[bb] + (tgL[bb] - bandL[bb]) * bandSlew); bandR[bb] = (float) (bandR[bb] + (tgR[bb] - bandR[bb]) * bandSlew); const double y = bb0[bb] * source - bb0[bb] * bx2[bb] - ba1[bb] * by1[bb] - ba2[bb] * by2[bb]; bx2[bb] = bx1[bb]; bx1[bb] = source; by2[bb] = by1[bb]; by1[bb] = y; sumL += y * bandL[bb]; sumR += y * bandR[bb]; }
        l = sumL * 0.125 + (rawL * injR * 0.25 + sample * injS * 0.25) * genv; rr = sumR * 0.125 + (rawR * injR * 0.25 + sample * injS * 0.25) * genv; } }
    dspG += (dspT - dspG) * 0.002; if (dspG > 0.0005) { efFold = fold; f0.inp = l; f1.inp = rr; effect (f0); effect (f1); const double efl = f0.out, efr = f1.out; l += (efl - l) * dspG; rr += (efr - rr) * dspG; }
    if (fxAct) {
      mixP += ((phOn ? S[I::phmix] : 0) - mixP) * k25; mixF += ((flOn ? S[I::flmix] : 0) - mixF) * k25; depP += (S[I::phdep] - depP) * k25; depF += (S[I::fldep] - depF) * k25; fbP += (S[I::phfb] * 0.65 - fbP) * k25; fbF += (S[I::flfb] * 0.72 - fbF) * k25;
      phP = frac (phP + phR / sr); phF = frac (phF + flR / sr);
      for (int j = 0; j < 2; j++) { FxCh& c = j ? f1 : f0; const double input = j ? rr : l;
        if ((toI32 (fxt) & 31) == 0) { const double sweep = std::sin ((phP + (j ? 0.25 : 0)) * TAU), f = 850 * std::pow (2.0, sweep * 1.7 * depP), tn_ = std::tan (PI * std::min (sr * 0.45, f) / sr); c.ap = (tn_ - 1) / (tn_ + 1); }
        double x = input + c.lastP * fbP, w = x; for (int q = 0; q < 6; q++) { const double y = c.ap * w + c.px[q] - c.ap * c.py[q]; c.px[q] = w; c.py[q] = y; w = y; } c.lastP = w; w *= 1 - fbP * 0.55; x = input * (1 - mixP * 0.5) + w * mixP * 0.5;
        const double sw = 0.5 + 0.5 * std::sin ((phF + (j ? 0.25 : 0)) * TAU), dl = (0.0006 + 0.005 * depF * sw) * sr, rd = c.fw - dl + 4096; const int ri = toI32 (rd); const double fr_ = rd - ri, echo = c.fdl[(size_t) (ri & 4095)] * (1 - fr_) + c.fdl[(size_t) ((ri + 1) & 4095)] * fr_;
        c.fdl[(size_t) c.fw] = (float) (x + echo * fbF); c.fw = (c.fw + 1) & 4095; const double res = x * (1 - mixF * 0.5) + echo * mixF * 0.5; if (j) rr = res; else l = res; }
      fxt++; }
    const double mid = (l + rr) * 0.5, side = (l - rr) * 0.5 * sWidth, nrm = std::max (1.0, sWidth); l = (mid + side) / nrm * sVol; rr = (mid - side) / nrm * sVol;
    lim = 1;
    if (trRem > 0) { const double mx = 1 - trRem / trLen; l = fromL + (l - fromL) * mx; rr = fromR + (rr - fromR) * mx; trRem--; }
    if (! (l > -1e6 && l < 1e6)) l = 0; if (! (rr > -1e6 && rr < 1e6)) rr = 0; lastL = l; lastR = rr; mtime++;
    if (mrAct) { double wl = 0, wr = 0; for (int q = 0; q < 8; q++) { auto& b = mr[(size_t) q]; const int ix = mrI[(size_t) q]; const double y = b[(size_t) ix]; mrLp[(size_t) q] = (float) (mrLp[(size_t) q] + 0.45 * (y - mrLp[(size_t) q])); b[(size_t) ix] = (float) ((q < 4 ? l : rr) * 0.3 + mrLp[(size_t) q] * 0.86); mrI[(size_t) q] = ix + 1 >= mrLen[(size_t) q] ? 0 : ix + 1; if (q < 4) wl += y; else wr += y; }
      l = l * (1 - mrev * 0.5) + wl * mrev * 0.5; rr = rr * (1 - mrev * 0.5) + wr * mrev * 0.5; }
    padL[(size_t) n] = (float) l; padR[(size_t) n] = (float) rr; }
  d2VG = (mode >= 3 ? wnorm : normS) * sVol;
  if (indep && (toI32 (mtime) & 255) < N) { std::fill (vTL.begin(), vTL.end(), 0.f); std::fill (vTR.begin(), vTR.end(), 0.f); for (int i = 0; i < NV; i++) { const auto& vv = v[(size_t) i]; if (vv.note < 0 || vv.env < 1e-4) continue; const int k = (int) clamp (jround (vv.bin * 63), 0, 63); vTL[(size_t) k] = (float) vv.gl; vTR[(size_t) k] = (float) vv.gr; } } }
inline void Engine::spawn (Gran& g, int dly, bool useS, double gsize, double gdens, double gpos, double gpit, int set, double jit, double rev, double spray, double width, bool ps_) {
  int j = -1; for (int i = 0; i < NG; i++) if (! g.act[i]) { j = i; break; } if (j < 0) return;
  const auto& st = GSETS[set]; double semi = 0; { const double q = r.next(); if (q < gpit) semi = st[(size_t) toI32 (r.next() * (double) st.size())]; } semi += (r.next() * 2 - 1) * jit / 100;
  double rate = std::pow (2.0, semi / 12); const double lrr = r.next(), len = std::max (64.0, jround (gsize * (ps_ ? 1 : 0.6 + lrr * 0.8) * sr)); bool rv = r.next() < rev; if (ps_) { rate = 1; rv = false; } double pos;
  if (useS) { pos = frac (frac (gpos + spray * (r.next() - 0.5) * (ps_ ? 0.05 : 0.4)) + 1) * g.usN; if (rv) rate = -rate; }
  else { const double off = (0.03 + gpos * 8 + spray * r.next() * (ps_ ? 0.4 : 2.5)) * sr; pos = rv ? g.w - off : g.w - off - len * rate - 64; if (rv) rate = -rate; pos = pos - std::floor (pos / RING) * RING; }
  const double pp = &g == &g1 ? S[I::gpp] : &g == &g2 ? S[I::g2pp] : S[I::g3pp]; g.side ^= 1; const double pan = (0.5 + (r.next() - 0.5) * width) * (1 - pp) + (g.side ? 1 : 0) * pp, a = ps_ ? 0.7 : 0.55 / std::sqrt (std::max (1.0, gdens * gsize * 0.5));
  g.act[j] = 1; g.pos[j] = pos; g.rate[j] = (float) rate; g.age[j] = 0; g.len[j] = (int32_t) len; g.aL[j] = (float) (a * std::cos (pan * 1.5708)); g.aR[j] = (float) (a * std::sin (pan * 1.5708)); g.src[j] = useS ? 1 : 0; g.pan[j] = (float) pan; g.dly[j] = dly; }
inline void Engine::granBlock (Gran& g, int N, bool run, bool useS, double gsize, double gdens, double gpos, double gpit, int set, double jit, double rev, double spray, double width, double shape, int sync, bool ps_) {
  if (ps_) { gsize = std::max (gsize, 0.3); shape = 0; }
  const double dt = N / sr; float* L = g.L; float* R = g.R; for (int n = 0; n < N; n++) { L[n] = 0; R[n] = 0; }
  if (run) { g.clock += ps_ ? 2 * dt / gsize : gdens * dt;
    if (ps_) { while (g.clock >= 1) { g.clock -= 1; spawn (g, 0, useS, gsize, gdens, gpos, gpit, set, jit, rev, spray, width, true); } }
    else if (sync == 0) { while (g.clock >= 1) { g.clock -= 0.6 + r.next() * 0.8; spawn (g, 0, useS, gsize, gdens, gpos, gpit, set, jit, rev, spray, width, false); } }
    else { g.clock = 0; const double tb = GSYNC[sync] / 4, dB = dt * bpm / 60, c = gdens * tb * 60 / bpm; double nb = std::ceil (beat / tb - 1e-9) * tb;
      while (nb < beat + dB) { const int k = (int) std::floor (c) + (r.next() < c - std::floor (c) ? 1 : 0), o = (int) clamp (jround ((nb - beat) / dB * N), 0, N - 1); for (int q = 0; q < k; q++) spawn (g, o, useS, gsize, gdens, gpos, gpit, set, jit, rev, spray, width, false); nb += tb; } } }
  else g.clock = 0;
  for (int j = 0; j < NG; j++) { if (! g.act[j]) continue; double pos = g.pos[j]; int32_t age = g.age[j]; const double rate = g.rate[j]; const int32_t len = g.len[j]; const double aL = g.aL[j], aR = g.aR[j], wi = (double) WN / len; const bool us = g.src[j] == 1;
    const VF& bl = us ? g.usL : g.rbL; const VF& br = us ? g.usR : g.rbR; const int bn = us ? g.usN : RING; int n = g.dly[j];
    if (bl.empty() || bn < 2) { g.act[j] = 0; continue; } if (n >= N) { g.dly[j] -= N; continue; } g.dly[j] = 0; if (pos >= bn) pos = 0;
    for (; n < N && age < len; n++, age++) { const int wx = toI32 (age * wi); const double wv = WH[(size_t) wx] + ((double) WP[(size_t) wx] - WH[(size_t) wx]) * shape; int i0 = toI32 (pos); const double fr_ = pos - i0; if (i0 >= bn) i0 -= bn; int i1 = i0 + 1; if (i1 >= bn) i1 = 0;
      L[n] = (float) (L[n] + (bl[(size_t) i0] + ((double) bl[(size_t) i1] - bl[(size_t) i0]) * fr_) * wv * aL); R[n] = (float) (R[n] + (br[(size_t) i0] + ((double) br[(size_t) i1] - br[(size_t) i0]) * fr_) * wv * aR); pos += rate; if (pos >= bn) pos -= bn; else if (pos < 0) pos += bn; }
    g.pos[j] = pos; g.age[j] = age; if (age >= len) g.act[j] = 0; } }
} // namespace mg
