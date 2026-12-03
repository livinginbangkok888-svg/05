// Engine: wavetable (2 osc + sub + ruido + filtro) y control (parámetros, LFO, notas) — traducción directa de la web.
#pragma once
namespace mg {
inline void Engine::wtsRender (int N, bool indep, double dirV, double sepV, double sm_) { (void) dirV; (void) sepV; (void) sm_;
  auto& vl = wvl; auto& vr = wvr; for (int n = 0; n < N; n++) { vl[(size_t) n] = 0; vr[(size_t) n] = 0; }
  const double velA = S[I::vel], ca = 1 - std::exp (-3 / (std::max (0.0005, S[I::atk]) * sr)), cd = 1 - std::exp (-1 / (S[I::adec] * sr)), cr = 1 - std::exp (-1 / (S[I::rel] * sr)), sus = S[I::asus];
  const double ea = 1 - std::exp (-3 / (S[I::e2atk] * sr)), ed = 1 - std::exp (-1 / (S[I::e2dec] * sr)), er = 1 - std::exp (-1 / (S[I::e2rel] * sr)), es = S[I::e2sus];
  const double glide = S[I::vglide], gl = glide > 0.001 ? 1 - std::exp (-N / (glide * sr)) : 1;
  const double e2cut = S[I::e2cut], e2wa = S[I::e2wa], e2wb = S[I::e2wb], e2pit = S[I::e2pit], e2fm = S[I::e2fm], fmab = S[I::fmab], ring = S[I::ringab];
  const bool aOn = P[I::aon] >= 1, bOn = P[I::bon] >= 1, sOn = P[I::son] >= 1, nOn = P[I::nzon] >= 1; const int aU = toI32 (P[I::auni]), bU = toI32 (P[I::buni]);
  const int aWp = toI32 (P[I::awp]), bWp = toI32 (P[I::bwp]); const double aWa = S[I::awa], bWa = S[I::bwa]; const bool aW = aWp > 0 && aWa > 0.003, bW = bWp > 0 && bWa > 0.003, aQ = aWp == 6 && aWa > 0.01, bQ = bWp == 6 && bWa > 0.01;
  const double aQz = std::pow (2.0, 7 - 6 * aWa), bQz = std::pow (2.0, 7 - 6 * bWa);
  const double aRat = std::pow (2.0, toI32 (P[I::aoct]) + toI32 (P[I::asemi]) / 12.0 + S[I::afine] / 1200 + S[I::acrs] / 12), bRat = std::pow (2.0, toI32 (P[I::boct]) + toI32 (P[I::bsemi]) / 12.0 + S[I::bfine] / 1200 + S[I::bcrs] / 12);
  uniSetup (0, aU, S[I::adet], S[I::ablend], S[I::astw], S[I::apan], aOn ? S[I::alvl] : 0, S[I::arng], toI32 (P[I::aum]), toI32 (P[I::astk]), S[I::amov], S[I::amrt], N); uniSetup (1, bU, S[I::bdet], S[I::bblend], S[I::bstw], S[I::bpan], bOn ? S[I::blvl] : 0, S[I::brng], toI32 (P[I::bum]), toI32 (P[I::bstk]), S[I::bmov], S[I::bmrt], N);
  const auto& aR = ur[0]; const auto& aGL = ugl[0]; const auto& aGR = ugr[0]; const auto& bR = ur[1]; const auto& bGL = ugl[1]; const auto& bGR = ugr[1]; const auto& bGM = ugm[1];
  const auto& tA = tc[0]; const auto& tB = tc[1]; const int nfA = tnf[0], nfB = tnf[1]; const double aPos = S[I::apos], bPos = S[I::bpos];
  const double sLvl = S[I::slvl]; const int sWv = toI32 (P[I::swv]); const double sOct = std::pow (2.0, toI32 (P[I::soct])), sPg = (S[I::span] + 1) * PI / 4, sGl = std::cos (sPg) * std::sqrt (2.0) * sLvl, sGr = std::sin (sPg) * std::sqrt (2.0) * sLvl;
  const int nzT = toI32 (P[I::nzt]); const double nzLvl = S[I::nzlvl] * 0.5, nzPg = (S[I::nzpan] + 1) * PI / 4, nGl = std::cos (nzPg) * std::sqrt (2.0) * nzLvl, nGr = std::sin (nzPg) * std::sqrt (2.0) * nzLvl;
  const bool fOn = P[I::vfon] >= 1; const int fT = toI32 (P[I::vft]); const double fCut = S[I::vfcut], fRes = clamp (S[I::vfres], 0, 0.95), fDrv = S[I::vfdrv], fMix = S[I::vfmix], fKey = S[I::vfkey], fk = 2 - 1.8 * fRes, fdg = 1 + fDrv * 6, fdn = 1 / std::tanh (fdg);
  int cnt = 0; double dA = aPos, dB = bPos;
  for (int i = 0; i < NV; i++) { auto& vv = v[(size_t) i]; const size_t ii = (size_t) i; if (vv.note < 0) continue; const int g = vv.gate != 0 ? 1 : 0;
    if (g && (! wpg[ii] || wst[ii] == 0 || wst[ii] == 4)) { if (wst[ii] == 0) { for (int o = 0; o < 2; o++) for (int u = 0; u < UMAX; u++) { const double ph0 = o ? S[I::bph] : S[I::aph], rp = o ? S[I::brph] : S[I::arph]; wph[(size_t) ((i * 2 + o) * UMAX + u)] = frac (ph0 + rp * r.next()); }
        sph[ii] = r.next(); for (int q = 0; q < 8; q++) wfs[ii * 8 + (size_t) q] = 0; for (int q = 0; q < 4; q++) wnz[ii * 4 + (size_t) q] = 0; wnt[ii] = vv.note; wenv[ii] = 0; we2[ii] = 0; }
      wst[ii] = 1; e2st[ii] = 1; wvel[ii] = 1 - velA + velA * vv.vel; }
    else if (! g && wpg[ii] && wst[ii] != 0) { wst[ii] = 4; e2st[ii] = 4; }
    wpg[ii] = (uint8_t) g; if (wst[ii] == 0) { vv.env = 0; continue; } cnt++;
    wnt[ii] += (vv.note - wnt[ii]) * gl; vv.bin = clamp (std::log (mtof (vv.note) / 20) / std::log (1000.0), 0, 1); const double note = wnt[ii], f0 = mtof (note); const bool pitFix = std::abs (e2pit) < 1e-4; const double pmx = std::pow (2.0, std::max (0.0, e2pit) / 12) * (1 + 2 * std::abs (fmab));
    const int mA = mipFor (f0 * aRat * aR[(size_t) aU - 1] * pmx), mB = mipFor (f0 * bRat * bR[(size_t) bU - 1] * pmx);
    double env = wenv[ii], e2_ = we2[ii]; int st = wst[ii], st2 = e2st[ii]; double sp = sph[ii]; const double velG = wvel[ii]; double fa = 0, fb_ = 0, fc = 0; const int o0 = (i * 2) * UMAX, o1 = o0 + UMAX;
    for (int n = 0; n < N; n++) {
      if (st == 1) { env += (1.05 - env) * ca; if (env >= 1) { env = 1; st = 2; } } else if (st == 2) env += (sus - env) * cd; else if (st == 4) { env += (0 - env) * cr; if (env < 1e-5) { env = 0; st = 0; break; } }
      if (st2 == 1) { e2_ += (1.05 - e2_) * ea; if (e2_ >= 1) { e2_ = 1; st2 = 2; } } else if (st2 == 2) e2_ += (es - e2_) * ed; else if (st2 == 4) e2_ += (0 - e2_) * er;
      const double f = pitFix ? f0 : f0 * std::pow (2.0, e2_ * e2pit / 12);
      double bM = 0, bLs = 0, bRs = 0;
      if (bOn || fmab > 0 || e2fm != 0) { const double fp = clamp (bPos + e2_ * e2wb, 0, 1) * (nfB - 1); const int fi_ = std::min (nfB - 2, toI32 (fp)); const double ff = nfB > 1 ? fp - std::max (0, fi_) : 0; const int fi0 = std::max (0, fi_), ob0 = (fi0 * NM + mB) * TN, ob1 = ((nfB > 1 ? fi0 + 1 : fi0) * NM + mB) * TN; const double inc = f * bRat / sr; dB = fp / std::max (1, nfB - 1);
        for (int u = 0; u < bU; u++) { double p = wph[(size_t) (o1 + u)] + inc * bR[(size_t) u]; p -= std::floor (p); wph[(size_t) (o1 + u)] = p; const double q = bW ? warpP (p, bWp, bWa) : p; double y = rdT (tB, ob0, ob1, ff, q); if (bQ) y = jround (y * bQz) / bQz; bM += y * bGM[(size_t) u]; bLs += y * bGL[(size_t) u]; bRs += y * bGR[(size_t) u]; } }
      double aLs = 0, aRs = 0;
      if (aOn) { const double fp = clamp (aPos + e2_ * e2wa, 0, 1) * (nfA - 1); const int fi0 = std::max (0, std::min (nfA - 2, toI32 (fp))); const double ff = nfA > 1 ? fp - fi0 : 0; const int oa0 = (fi0 * NM + mA) * TN, oa1 = ((nfA > 1 ? fi0 + 1 : fi0) * NM + mA) * TN; const double inc = f * aRat / sr, pm = (fmab + e2_ * e2fm) * bM * 1.2; dA = fp / std::max (1, nfA - 1);
        for (int u = 0; u < aU; u++) { double p = wph[(size_t) (o0 + u)] + inc * aR[(size_t) u]; p -= std::floor (p); wph[(size_t) (o0 + u)] = p; double q = pm != 0 ? p + pm : p; q -= std::floor (q); if (aW) q = warpP (q, aWp, aWa); double y = rdT (tA, oa0, oa1, ff, q); if (aQ) y = jround (y * aQz) / aQz; if (ring > 0) y += (y * bM * 1.5 - y) * ring; aLs += y * aGL[(size_t) u]; aRs += y * aGR[(size_t) u]; } }
      double oL = aLs + bLs, oR = aRs + bRs;
      if (sOn) { sp += f * sOct / sr; sp -= std::floor (sp); const double y = sWv == 0 ? SIN[(size_t) (toI32 (sp * SINN) & SINM)] : sWv == 1 ? std::abs (4 * sp - 2) - 1 : sWv == 2 ? 2 * sp - 1 : (sp < 0.5 ? 1 : -1); oL += y * sGl; oR += y * sGr; }
      if (nOn) { const double w = nz.next() * 2 - 1; const size_t zi = ii * 4; auto& W = wnz; double y; if (nzT == 0) y = w; else if (nzT == 1) { W[zi] = 0.99765 * W[zi] + w * 0.099046; W[zi + 1] = 0.963 * W[zi + 1] + w * 0.2965164; W[zi + 2] = 0.57 * W[zi + 2] + w * 1.0526913; y = (W[zi] + W[zi + 1] + W[zi + 2] + w * 0.1848) * 0.25; } else if (nzT == 2) { W[zi + 3] = (W[zi + 3] + 0.02 * w) / 1.02; y = W[zi + 3] * 3.5; } else { const double q1 = nz.next(); if (q1 < 0.004) y = (nz.next() * 2 - 1) * 1.5; else y = 0; } oL += y * nGl; oR += y * nGr; }
      if (fOn) { if ((n & 7) == 0) { const double cut = clamp (fCut * std::pow (2.0, e2_ * e2cut * 5 + fKey * (note - 60) / 12), 20, sr * 0.45), gg_ = std::tan (PI * cut / sr); fa = 1 / (1 + gg_ * (gg_ + fk)); fb_ = gg_ * fa; fc = gg_ * fb_; }
        for (int ch = 0; ch < 2; ch++) { const double dry = ch ? oR : oL; double x = dry; if (fDrv > 1e-6) { const double sat = std::tanh (x * fdg) * fdn; x += (sat - x) * fDrv; } const int so_ = i * 8 + ch * 4; double y;
          fsec (x, so_, fa, fb_, fc, fk); if (fT == 0) y = so[0]; else if (fT == 2) y = so[1]; else if (fT == 4) y = so[2]; else if (fT == 5) y = so[3]; else if (fT == 6) y = so[0] - so[1]; else { y = fT == 1 ? so[0] : so[1]; fsec (y, so_ + 2, fa, fb_, fc, fk); y = fT == 1 ? so[0] : so[1]; }
          const double w = dry + (y - dry) * fMix; if (ch) oR = w; else oL = w; } }
      const double eg = env * velG;
      if (indep) mvOut (i, vv, n, oL, oR, eg, vl.data(), vr.data());
      else { vl[(size_t) n] = (float) (vl[(size_t) n] + oL * eg); vr[(size_t) n] = (float) (vr[(size_t) n] + oR * eg); } }
    wenv[ii] = env; we2[ii] = e2_; wst[ii] = (uint8_t) st; e2st[ii] = (uint8_t) st2; sph[ii] = sp; vv.env = env * velG; }
  if (nrOn) nrvTail (N);
  const double wn = 1 / std::sqrt ((double) std::max (1, cnt)); wnorm += (wn - wnorm) * 0.3; for (int n = 0; n < N; n++) { vl[(size_t) n] = (float) (vl[(size_t) n] * wnorm); vr[(size_t) n] = (float) (vr[(size_t) n] * wnorm); } dispA = dA; dispB = dB; }
inline void Engine::setParam (int k, double val) { if (k < 0 || k >= NP) return; val = clamp (val, PD[k].min, PD[k].max); if (! KC[(size_t) k]) val = jround (val); if (k == I::g2src && P[(size_t) k] != val) std::fill (std::begin (g2.act), std::end (g2.act), (uint8_t) 0); if (k == I::g3src && P[(size_t) k] != val) std::fill (std::begin (g3.act), std::end (g3.act), (uint8_t) 0);
  const double oldv = P[(size_t) k]; P[(size_t) k] = val; if (k == I::play && oldv != val) playChanged(); if (k == I::latch && val < 1 && oldv >= 1 && heldN == 0) releaseAll(); }
inline void Engine::setPlfo (int k, bool on, int sync, double hz, double depth) { if (k < 0 || k >= NP) return; plOn[(size_t) k] = on && KC[(size_t) k] ? 1 : 0; plSync[(size_t) k] = (uint8_t) sync; plHz[(size_t) k] = (float) hz; plDepth[(size_t) k] = (float) depth; }
inline void Engine::setLfo (int i, int target, double sync, double rate, double hz, double depth, double glide, double rr, double steps) { auto& l = lfo[i]; l.target = target; l.sync = sync; l.rate = rate; l.hz = hz; l.depth = depth; l.glide = glide; l.rr = rr >= 1 ? 1 : 0; const int st = toI32 (steps); l.steps = (st == 4 || st == 8 || st == 16 || st == 32 || st == 64) ? st : 16; }
inline void Engine::setLfoLock (int i, const VD* k, const VD* val, double lo, double hi) { if (i < 0 || i > 3) return; auto& l = lfo[i]; for (int q = 0; q < 64; q++) { l.lk[q] = k && (size_t) q < k->size() && (*k)[(size_t) q] >= 1 ? 1 : 0; l.lv[q] = val && (size_t) q < val->size() && std::isfinite ((*val)[(size_t) q]) ? (float) (*val)[(size_t) q] : 0.f; } l.lo = clamp (lo, -1, 1); l.hi = clamp (hi, -1, 1); if (l.hi < l.lo) std::swap (l.lo, l.hi); }
inline void Engine::setLfoSeq (int i, double on, double n, const VD* rr, const VD* val, double seed) { if (i < 0 || i > 3) return; auto& l = lfo[i]; l.sq = on >= 1 ? 1 : 0; l.sqN = clamp (toI32 (n), 0, 64); for (int q = 0; q < 64; q++) { l.sqR[q] = (int32_t) clamp (rr && (size_t) q < rr->size() ? toI32 ((*rr)[(size_t) q]) : 0, 0, 9); l.sqV[q] = val && (size_t) q < val->size() && (*val)[(size_t) q] >= 1 ? 1 : 0; } l.sqSeed = toI32 (seed); }
inline double Engine::lfoSqPh (const HLfo& l, double bt) const { const int n = (int) l.sqN; if (n <= 0) return 0; double Sm = 0; for (int k = 0; k < n; k++) Sm += LBARS[l.sqR[k]] * 4; const double Tt = std::max (1.0, std::ceil (Sm / 4 - 1e-9)) * 4;
  const double lp = std::floor (bt / Tt), t = bt - lp * Tt; double a = 0; int k = 0; for (; k < n - 1; k++) { const double c = LBARS[l.sqR[k]] * 4; if (t < a + c) break; a += c; }
  int rr = l.sqR[k]; if (l.sqV[k]) rr = LSQV[(int) std::floor (gg01 (l.sqSeed * 1000003 + lp * 7919 + k * 104729 + 61) * 4)]; return frac ((t - a) / (LBARS[rr] * 4)); }
inline void Engine::setLfoTab (int i, const VD& tab) { for (int q = 0; q < 64; q++) lfo[i].tab[q] = (float) ((size_t) q < tab.size() ? tab[(size_t) q] : NAN); lfo[i].n0ok = 0; }
inline void Engine::lfoReroll (HLfo& l) { const int n = (int) l.steps; const double w = 64.0 / n; const bool smt = l.glide >= 1; double nv[64]; auto& tb = l.tab; if (smt && ! l.n0ok) { l.n0 = tb[std::min (63, ((int) w - 1) >> 1)]; l.n0ok = 1; }
  for (int s = 0; s < n; s++) nv[s] = l.lk[s] ? (double) l.lv[s] : (smt && s == 0) ? l.n0 : l.lo + lr.next() * (l.hi - l.lo); if (smt) l.n0 = nv[0];
  if (! smt) { for (int q = 0; q < 64; q++) tb[q] = (float) nv[toI32 (q / w)]; return; }
  for (int q = 0; q < 64; q++) { const double x = (q - (w - 1) / 2) / w, f = std::floor (x); const int a = (int) (((long long) f % n + n) % n), b = (a + 1) % n; tb[q] = (float) (nv[a] + (nv[b] - nv[a]) * (x - f)); } }
inline void Engine::setMat (const VD& a) { for (int q = 0; q < NSRC * NDST; q++) mat[(size_t) q] = (float) ((size_t) q < a.size() ? a[(size_t) q] : NAN); }
inline void Engine::setAmat (const VD& a) { const int od = (int) a.size() == NAS * NAD ? NAD : (int) jround ((double) a.size() / NAS); std::fill (amat.begin(), amat.end(), 0.f); for (int s = 0; s < NAS; s++) for (int d = 0; d < std::min (od, NAD); d++) { const size_t q = (size_t) (s * od + d); amat[(size_t) (s * NAD + d)] = (float) (q < a.size() && a[q] != 0 && ! std::isnan (a[q]) ? a[q] : 0); } }
inline void Engine::setVoice (int i, const VD& cfg) { if (i < 0 || i >= NV) return; for (int q = 0; q < 35; q++) vc[(size_t) i][(size_t) q] = (float) ((size_t) q < cfg.size() ? cfg[(size_t) q] : VDEF[q]); }
inline void Engine::setMap (int which, const std::vector<uint8_t>& bytes) { auto& m = which ? mapB : mapA; for (int q = 0; q < MAPN * MAPN && (size_t) q < bytes.size(); q++) m[(size_t) q] = bytes[(size_t) q]; if (! which) scanClock = 1e9; }
inline void Engine::setSample (int slot, VF l, VF rr, int n) { if (slot == 6) { ioL = std::move (l); ioR = rr.empty() ? ioL : std::move (rr); ioN = ioL.empty() ? 0 : n; return; } if (slot == 5) { chop.setSample (std::move (l), std::move (rr), n); return; } if (slot == 4) { sqL = std::move (l); sqR = std::move (rr); sqN = n; std::fill (sqSt.begin(), sqSt.end(), 0); return; }
  if (slot == 0) { smL = std::move (l); smR = std::move (rr); smN = n; playhead = 0; killTails(); } else { Gran& g = slot == 1 ? g1 : slot == 2 ? g2 : g3; std::fill (std::begin (g.act), std::end (g.act), (uint8_t) 0); g.usL = std::move (l); g.usR = std::move (rr); g.usN = n; } }
inline void Engine::clearMem (int slot) { Gran& g = slot == 1 ? g1 : slot == 2 ? g2 : g3; g.fill = 0; std::fill (g.rbL.begin(), g.rbL.end(), 0.f); std::fill (g.rbR.begin(), g.rbR.end(), 0.f); std::fill (g.ov.begin(), g.ov.end(), 0.f); if (slot >= 2) { std::fill (std::begin (g.act), std::end (g.act), (uint8_t) 0); g.w = 0; } }
inline void Engine::setSlot (int i, const VD& notes, int n) { if (i < 0 || i > 7) return; slotN[(size_t) i] = (uint8_t) std::min (NV, n); for (int q = 0; q < slotN[(size_t) i] && (size_t) q < notes.size(); q++) slots[(size_t) (i * NV + q)] = (float) notes[(size_t) q]; }
inline void Engine::restart() { beat = 0; scanCyc = -1; scanPh = 0; gatePh = 0; phP = 0; phF = 0; autoIdx = -1; for (int i = 0; i < NV; i++) { v[(size_t) i].lfo = i / 6.0; v[(size_t) i].panPh = 0; } std::fill (plPh.begin(), plPh.end(), 0.f); for (int i = 0; i < 4; i++) lfo[i].ph = 0;
  sqLast = -1; sqU = 0; std::fill (sqCnt.begin(), sqCnt.end(), 0.0); sqMd = -1; std::fill (sqSt.begin(), sqSt.end(), 0); std::fill (sqFl.begin(), sqFl.end(), 0.0); for (int k = 0; k < SQMAXO * 2; k++) sqDp[(size_t) k] = std::fmod (k * 0.618034, 1.0); for (auto& b : bin) { b->PX = 0; b->PY = 0.25; } wcP = 0; vwP = 0; std::fill (vwZ.begin(), vwZ.end(), 0.0); if (toI32 (P[I::play]) == 0) applyChord (0, 1); }
inline void Engine::killAll() { heldN = 0; latchFresh = 0; releaseAll(); for (int i = 0; i < NV; i++) { v[(size_t) i].env = 0; v[(size_t) i].gate = 0; } std::fill (smSt.begin(), smSt.end(), (uint8_t) 0); std::fill (smEnv.begin(), smEnv.end(), 0.0); std::fill (wst.begin(), wst.end(), (uint8_t) 0); std::fill (wenv.begin(), wenv.end(), 0.0); std::fill (we2.begin(), we2.end(), 0.0); std::fill (e2st.begin(), e2st.end(), (uint8_t) 0); killTails(); }
inline void Engine::clearExtra() { if (sfx) sfx->reset(); for (auto& q : rk) q->clear(); for (auto& q : sps) q->clear(); scE = 0; std::fill (scT.begin(), scT.end(), 0.0); std::fill (scZ.begin(), scZ.end(), 0.0); gg.clear(); arp.clear(); std::fill (spLX1.begin(), spLX1.end(), 0.f); std::fill (spLX2.begin(), spLX2.end(), 0.f); std::fill (spLY1.begin(), spLY1.end(), 0.f); std::fill (spLY2.begin(), spLY2.end(), 0.f);
  for (int c = 0; c < 2; c++) { std::fill (psd.b[c].begin(), psd.b[c].end(), 0.f); std::fill (psd.ap[c].begin(), psd.ap[c].end(), 0.f); } std::fill (vst.bL.begin(), vst.bL.end(), 0.f); std::fill (vst.bR.begin(), vst.bR.end(), 0.f); for (auto& q : vst.g) q.act = 0; vsFL = 0; vsFR = 0; for (auto& q : chop.v) q.act = 0;
  for (Gran* g : { &g2, &g3 }) { std::fill (g->rbL.begin(), g->rbL.end(), 0.f); std::fill (g->rbR.begin(), g->rbR.end(), 0.f); std::fill (g->ov.begin(), g->ov.end(), 0.f); std::fill (std::begin (g->act), std::end (g->act), (uint8_t) 0); }
  for (auto& b : mr) std::fill (b.begin(), b.end(), 0.f); std::fill (mrLp.begin(), mrLp.end(), 0.f); std::fill (nrB.begin(), nrB.end(), 0.f); std::fill (nrE.begin(), nrE.end(), 0.f); std::fill (nrLp.begin(), nrLp.end(), 0.f); std::fill (nrW.begin(), nrW.end(), 0); ps.clear(); ps2.clear(); ps3.clear(); d2Clear(); ottJ.clear(); ott.clear(); ottG.clear(); ottH.clear(); killPend = 0; }
inline void Engine::transport (double bpm_, double ppq, bool playing) { if (hostTempo != 0 && hostPlaying && ! playing) killTails(); hostPlaying = playing; hostTempo = 1; bpm = clamp (bpm_, 20, 999); if (playing) beat = ppq; }
inline void Engine::setChord (const double* notes, int n) { setChordRaw (notes, n); const int play = toI32 (P[I::play]); if (play == 0) applyChord (0, 1); else if (play == 2 && (heldN > 0 || anyGate())) applyChord (lastNote - 60, lastVel); }
inline void Engine::applyChord (double shift, double vel) { for (int i = 0; i < NV; i++) { auto& vv = v[(size_t) i]; if (i < chordN) { vv.note = chord[(size_t) i] + shift; vv.gate = 1; vv.vel = vel; vv.age = ++vclock; } else vv.gate = 0; }
  fromL = lastL; fromR = lastR; trRem = trLen; if (P[I::chcut] >= 1) flush(); }
inline void Engine::playChanged() { heldN = 0; latchFresh = 0; if (toI32 (P[I::play]) == 0) applyChord (0, 1); else releaseAll(); }
inline void Engine::noteOn (double n, double vel) { const int play = toI32 (P[I::play]); vel = clamp (vel, 0, 1);
  if (heldN == 0 && latchFresh) { latchFresh = 0; if (play == 1) releaseAll(); }
  int k = -1; for (int q = 0; q < heldN; q++) if (held[(size_t) q] == (float) n) k = q; if (k < 0 && heldN < 16) k = heldN++; if (k >= 0) { held[(size_t) k] = (float) n; heldV[(size_t) k] = (float) vel; }
  lastNote = n; lastVel = vel;
  if (play == 2) { applyChord (n - 60, vel); return; }
  if (play == 0) { chordN = std::min (NV, heldN); for (int q = 0; q < chordN; q++) chord[(size_t) q] = held[(size_t) q]; for (int a = 1; a < chordN; a++) { const float x = chord[(size_t) a]; int b = a - 1; while (b >= 0 && chord[(size_t) b] > x) { chord[(size_t) b + 1] = chord[(size_t) b]; b--; } chord[(size_t) b + 1] = x; } applyChord (0, 1); return; }
  int j = -1; for (int i = 0; i < NV; i++) if (v[(size_t) i].note == n && (v[(size_t) i].gate != 0 || v[(size_t) i].env > 1e-4)) j = i;
  if (j < 0) { double best = 1e30; for (int i = 0; i < NV; i++) { const auto& vv = v[(size_t) i]; if (vv.gate == 0 && vv.env < best) { best = vv.env; j = i; } } }
  if (j < 0) { double oldv = 1e30; for (int i = 0; i < NV; i++) if (v[(size_t) i].age < oldv) { oldv = v[(size_t) i].age; j = i; } }
  auto& vv = v[(size_t) j]; vv.note = n; vv.gate = 1; vv.vel = vel; vv.age = ++vclock; }
inline void Engine::noteOff (double n) { const int play = toI32 (P[I::play]); int k = -1; for (int q = 0; q < heldN; q++) if (held[(size_t) q] == (float) n) k = q; if (k < 0) return;
  for (int q = k; q < heldN - 1; q++) { held[(size_t) q] = held[(size_t) q + 1]; heldV[(size_t) q] = heldV[(size_t) q + 1]; } heldN--;
  const bool latch = P[I::latch] >= 1; if (heldN == 0 && latch) { latchFresh = 1; return; } if (latch || play == 0) return;
  if (play == 1) { for (int i = 0; i < NV; i++) if (v[(size_t) i].note == n) v[(size_t) i].gate = 0; }
  else if (heldN == 0) releaseAll(); else { lastNote = held[(size_t) heldN - 1]; lastVel = heldV[(size_t) heldN - 1]; applyChord (lastNote - 60, lastVel); } }
inline void Engine::panic() { heldN = 0; latchFresh = 0; if (toI32 (P[I::play]) != 0) releaseAll(); flush(); }
} // namespace mg
