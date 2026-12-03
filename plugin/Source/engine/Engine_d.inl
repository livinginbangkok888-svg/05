// Engine: efecto DSP del pad y process() (un bloque) — traducción directa de la web.
#pragma once
namespace mg {
inline void Engine::effect (FxCh& s) { double x = s.inp; const double fold = efFold, xin = x;
  if (fold > 1) x = std::sin (x * fold * PI / 2);
  const double rect = S[I::rect]; if (rect > 0) x = x * (1 - rect) + std::abs (x) * rect;
  const int xr = toI32 (S[I::xor_]); if (xr > 0) x = (toI32 (std::floor ((x + 1) * 127)) ^ xr) / 127.0 - 1;
  const double dith = S[I::dith]; if (dith > 0) x += (nz.next() - 0.5) * dith;
  const double cr = S[I::crush]; if (cr < 16) { const double n = std::pow (2.0, cr); x = jround (x * n) / n; }
  const double reso = S[I::reso]; if (reso > 0) { const double f = 0.05 + reso * 0.4, q = 0.9 + reso * 0.09; s.f1 += f * (x - s.f1 + q * (s.f1 - s.f2)); s.f2 += f * (s.f1 - s.f2); x = s.f2; }
  const double soft = S[I::soft]; if (soft > 0) { s.smooth = x * (1 - soft) + s.smooth * soft; x = s.smooth; }
  const double mosh = S[I::mosh]; if (mosh > 0) { if (! s.active && nz.next() < mosh * 0.001) { s.active = 1; s.remain = std::floor (nz.next() * 4000) + 100; s.idx = 0; }
    if (s.active) { if (s.remain > 0) { if (s.remain > 3000) s.stutter[(size_t) s.idx] = (float) x; else x = s.stutter[(size_t) s.idx]; s.idx = (s.idx + 1) & 4095; s.remain--; } else s.active = 0; } }
  bool take; if (S[I::dech] > 0) { s.dph = s.dph + S[I::dech] / sr; if (s.dph >= 1) { s.dph -= std::floor (s.dph); take = true; } else take = false; } else take = std::fmod (mtime, (double) std::max (1, toI32 (S[I::decim]))) == 0;
  if (take) s.prev = x; x = s.prev;
  if (S[I::afint] > 0) { s.lp.tick (x); s.hp.tick (s.lp.y1); x = s.hp.y1; }
  x *= S[I::drv]; if (! (x > -1e9 && x < 1e9)) x = 0;
  const double dc = x - s.last + dcC * s.dc; s.last = x; s.dc = dc;
  if (S[I::dspag] < 0.5) { s.ag = 1; s.out = dc; return; }
  s.ei += (xin * xin - s.ei) * agK; s.eo += (dc * dc - s.eo) * agK; const double tg = s.eo > 1e-9 && s.eo > s.ei * 2.512 ? std::sqrt (s.ei * 2.512 / s.eo) : 1; s.ag += (tg - s.ag) * (tg < s.ag ? 0.05 : 0.0008); s.out = dc * s.ag; }
inline void Engine::process (float* L, float* R, int N) { const double dt = N / sr;
  if (hostTempo == 0) bpm = P[I::bpm];
  const double bpm_ = bpm, bt = beat;
  for (int k = 0; k < NP; k++) { const size_t kk = (size_t) k; if (KC[kk]) { const double d = P[kk] - B[kk]; B[kk] = std::abs (d) < 1e-6 ? P[kk] : B[kk] + d * 0.12; S[kk] = B[kk]; } else S[kk] = P[kk]; }
  for (int k = 0; k < NP; k++) if (plOn[(size_t) k]) { const size_t kk = (size_t) k; const int sy = plSync[kk]; if (sy < 8) plPh[kk] = (float) frac (bt / SYNCB[sy]); else plPh[kk] = (float) frac (plPh[kk] + dt * plHz[kk]);
    S[kk] = clamp (S[kk] + std::sin (TAU * plPh[kk]) * (PD[k].max - PD[k].min) * plDepth[kk] * 0.5, PD[k].min, PD[k].max); }
  for (int i = 0; i < 4; i++) { auto& l = lfo[i]; if (l.target < 0 || l.target >= NP) { l.val = 0; l.out = -1e9; continue; } double ph; if (l.sync >= 1) ph = l.sq != 0 && l.sqN > 0 ? lfoSqPh (l, bt) : frac (bt / (LBARS[toI32 (l.rate)] * 4)); else ph = frac (l.ph + dt * l.hz); if (l.rr != 0 && ph < l.pp) lfoReroll (l); l.pp = ph; l.ph = ph;
    const double x = ph * 64; const int i0 = toI32 (x); const auto& tb = l.tab; const double vv = l.glide >= 1 ? tb[i0 & 63] + ((double) tb[(i0 + 1) & 63] - tb[i0 & 63]) * (x - i0) : (double) tb[i0 & 63]; l.val = vv; l.out = -1e9;
    const int k = l.target; if (k < 0 || k >= NP || ! KC[(size_t) k] || l.depth == 0) continue; S[(size_t) k] = denorm (k, norm (k, S[(size_t) k]) + l.depth * vv); l.out = S[(size_t) k]; }
  { const int fn = std::min (16, toI32 (P[I::fw_n])); auto& E = fwE; auto& HD = fwH; auto& RP = rxPkT; auto& LV = lvPk; const auto& TBs = TB();
    for (int rr = 0; rr < fn; rr++) { const int b = TBs.FWI[rr]; const int srcI = (int) clamp (toI32 (P[(size_t) b]), 0, 27), d = toI32 (P[(size_t) b + 1]) - 1; const double a = S[(size_t) b + 2], lv = srcI < 16 ? RP[(size_t) srcI] * 2 : LV[(size_t) srcI - 16] * 3, x = lv * std::pow (10.0, S[(size_t) b + 3] / 20), ka = 1 - std::exp (-dt / (S[(size_t) b + 4] * 0.001)), kr = 1 - std::exp (-dt / (S[(size_t) b + 5] * 0.001));
      if (x > E[(size_t) rr]) { E[(size_t) rr] += ka * (x - E[(size_t) rr]); HD[(size_t) rr] = S[(size_t) TBs.FWHI[rr]] * 0.001; } else if (HD[(size_t) rr] > 0) HD[(size_t) rr] -= dt; else E[(size_t) rr] += kr * (x - E[(size_t) rr]);
      const double e = E[(size_t) rr] > 1 ? 1 : E[(size_t) rr]; if (d >= 0 && d < NP && KC[(size_t) d] && a != 0) S[(size_t) d] = denorm (d, norm (d, S[(size_t) d]) + a * e); }
    const int xn = std::min (8, toI32 (P[I::sx_n])); for (int rr = 0; rr < xn; rr++) { const int b = TBs.SXI[rr] + 17; const double u = sxUT[(size_t) rr]; for (int q = 0; q < 2; q++) { const int p = toI32 (P[(size_t) (b + q * 2)]) - 1; const double dd = S[(size_t) (b + q * 2 + 1)]; if (p >= 0 && p < NP && KC[(size_t) p] && dd > 0) S[(size_t) p] = denorm (p, norm (p, S[(size_t) p]) * (1 - dd * u)); } }
    fwOn = fn > 0; lvOn = fn > 0; if (lvOn) std::fill (LV.begin(), LV.end(), 0.0); }
  if (dmN) dmApply (N);
  { auto& as = asrc; const auto& am = amat; for (int q = 0; q < 8; q++) as[(size_t) q] = src[(size_t) q]; for (int q = 0; q < 4; q++) as[(size_t) (8 + q)] = (float) lfo[q].val; as[12] = (float) (fscan * 2 - 1);
    for (int d = 0; d < NAD; d++) { double vv = 0; for (int q = 0; q < NAS; q++) vv += (double) as[(size_t) q] * am[(size_t) (q * NAD + d)]; if (vv == 0) continue; const int k = ADI[d]; S[(size_t) k] = denorm (k, norm (k, S[(size_t) k]) + vv * 0.5); } }
  la += dt * P[I::lfo1]; if (la >= 1) la -= 1; lb += dt * P[I::lfo2]; if (lb >= 1) lb -= 1;
  src[0] = (float) std::sin (TAU * la); src[1] = (float) (1 - 4 * std::abs (lb - 0.5)); src[2] = (float) d1.step (dt * P[I::drift] * 2); src[3] = (float) d2.step (dt * P[I::drift] * 2);
  { const double h = std::min (0.02, dt * P[I::chaos] * 1.2); for (int q = 0; q < 2; q++) { const double dx = 10 * (ly - lx), dy = lx * (28 - lz) - ly, dz = lx * ly - 2.6667 * lz; lx += dx * h; ly += dy * h; lz += dz * h; } }
  src[4] = (float) clamp (lx / 18, -1, 1); src[5] = (float) clamp ((lz - 24) / 18, -1, 1);
  sht -= dt; if (sht <= 0) { sht = 240 / bpm_; shT = r.next() * 2 - 1; } shv += (shT - shv) * 0.02; src[6] = (float) shv; src[7] = (float) (std::min (1.0, pfol * 10) * 2 - 1);
  for (int d = 0; d < NDST; d++) { double s = 0; for (int q = 0; q < NSRC; q++) s += (double) src[(size_t) q] * mat[(size_t) (q * NDST + d)]; md[(size_t) d] = (float) clamp (s, -1, 1); }
  { const int au = toI32 (P[I::auto_]); if (au > 0 && toI32 (P[I::play]) != 1) { const double per = (1 << au) * 4.0, ix = std::floor (bt / per); if (autoIdx >= 0 && ix != autoIdx) { const int n = std::min (toI32 (P[I::autolen]), 8); cur = (cur + 1) % n; if (slotN[(size_t) cur] > 0) { double tmp[NV]; for (int q = 0; q < NV; q++) tmp[q] = slots[(size_t) (cur * NV + q)]; setChord (tmp, slotN[(size_t) cur]); } } autoIdx = (int) ix; } else autoIdx = -1; }
  buildStep (3); if (! sub && P[I::dr_on] >= 1) { dr.dblock (*this, N); drPre = 1; } if (! sub || ! dfx) dsBlock (N); megaBlock (N); haloBlock (L, R, N); if (! sub && P[I::dr_solo] >= 1) { std::fill (L, L + N, 0.f); std::fill (R, R + N, 0.f); } drumBlock (L, R, N);
  for (int n = 0; n < N; n++) { scL[(size_t) scW] = L[n]; scR[(size_t) scW] = R[n]; scW = (scW + 1) & 511; }
  beat += dt * bpm_ / 60; T += N; }
} // namespace mg
