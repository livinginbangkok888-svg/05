// Engine: Scan (orbes) y sampler — traducción directa de la web.
#pragma once
namespace mg {
inline void Engine::sqFire (int k, double y, double flag, int off, int cnt, double stepB) { Rng& rr = sqRng; const int md_ = toI32 (P[I::sqmode]); const bool gp = P[I::sqgp] >= 1; auto& cn = sqNotes; auto& Tt = sqTmp; const int nS = sqN;
  double a = clamp (S[I::sqst], 0, 0.99) * nS, b = clamp (S[I::sqen], 0.01, 1) * nS; if (b < a) std::swap (a, b); a = std::max (2.0, a); b = std::min ((double) nS - 3, b); if (b - a < 256) { b = std::min ((double) nS - 3, a + 256); a = std::max (2.0, b - 256); }
  const double yy = clamp (0.5 + (y - 0.5) * S[I::sqsens], 0, 0.9999), dev = S[I::sqdev]; const bool chordAll = P[I::sqchord] >= 1; int nn = 0; double start = a; sqFl[(size_t) k] = 1;
  if (md_ == 2) { double semi = (yy - 0.5) * 24; if (gp) semi = jround (semi); Tt[(size_t) nn++] = 72 + semi; }
  else { if (cnt == 0) return;
    if (md_ == 1) { if (chordAll) { const double o = std::floor (yy * 3) - 1; for (int i = 0; i < cnt; i++) Tt[(size_t) nn++] = cn[(size_t) i] + 12 * o; } else { const int idx = (int) std::floor (yy * cnt * 3); Tt[(size_t) nn++] = cn[(size_t) (idx % cnt)] + 12 * (std::floor ((double) idx / cnt) - 1); } }
    else { const double sl_ = gp ? std::floor (yy * 16) / 16 : yy; start = a + (b - a) * sl_; if (chordAll) for (int i = 0; i < cnt; i++) Tt[(size_t) nn++] = cn[(size_t) i]; else Tt[(size_t) nn++] = cn[(size_t) (k % cnt)]; } }
  { const double oc = 12 * toI32 (P[I::sqoct]); for (int q = 0; q < nn; q++) Tt[(size_t) q] += oc; }
  { const double cy = S[I::sqcycs]; if (cy > 0.001 && md_ != 0) { start = a + frac (k * 0.618034 + sqCnt[(size_t) k] * 0.211325) * cy * (b - a - 256); sqCnt[(size_t) k] += 1; } }
  const bool rev = flag >= 1; const double atk = std::max (0.001, S[I::sqatk]), dec = std::max (0.02, S[I::sqdec]), sp = S[I::sqspread], hold_ = P[I::sqgate] >= 1 ? stepB * 60 / bpm * sr : 0, gn = 1 / std::sqrt ((double) nn);
  for (int q = 0; q < nn; q++) { const int i = sqAlloc(); const double cents = dev * (rr.next() - 0.5) * 60; const double so_ = dev * rr.next() * 0.04 * (b - a); const double pn = clamp ((rr.next() * 2 - 1) * sp, -1, 1), pg = (pn + 1) * PI / 4; const size_t ii = (size_t) i;
    sqI[ii] = std::pow (2.0, (Tt[(size_t) q] - 72 + cents / 100) / 12) * (rev ? -1 : 1); sqA[ii] = a; sqB[ii] = b; sqP[ii] = rev ? b - 1 - so_ : std::min (b - 2, start + so_);
    sqE[ii] = 0; sqSt[ii] = 1; sqAc[ii] = 1 / (atk * sr); sqDc[ii] = std::exp (-6.9 / (dec * sr)); sqH[ii] = hold_; sqG[ii] = gn * (1 - dev * 0.5 * rr.next());
    sqVc[ii] = sqFR.next() * 2 - 1; sqVr[ii] = sqFR.next() * 2 - 1; for (int z = 0; z < 4; z++) sqVZ[ii * 4 + (size_t) z] = 0; sqPl[ii] = std::cos (pg) * std::sqrt (2.0); sqPr[ii] = std::sin (pg) * std::sqrt (2.0); sqOff[ii] = off; sqAge[ii] = T; } }
inline void Engine::ioSet (const std::vector<double>& a) { const int LR = 88, n = std::min (8, (int) (a.size() / LR)); if (! ioOn) { ioOn = true; for (int q = 0; q < 32; q++) ioG[q * 2 + 1] = 1e9; } for (int q = 0; q < 8 * LR; q++) ioD[q] = q < n * LR ? (std::isfinite (a[(size_t) q]) ? a[(size_t) q] : 0.0) : 0.0; }
inline void Engine::ioBq (int o, int ty, double f, double Q) { double* C = ioC; const double w = TAU * std::min (f, sr * 0.45) / sr, cs = std::cos (w), sn = std::sin (w), al = sn / (2 * Q), a0 = 1 + al; double b0, b1, b2;
  if (ty == 3) { C[o] = 1; C[o + 1] = 0; C[o + 2] = 0; C[o + 3] = 0; C[o + 4] = 0; return; } if (ty == 0) { b0 = (1 - cs) / 2; b1 = 1 - cs; b2 = b0; } else if (ty == 1) { b0 = (1 + cs) / 2; b1 = -(1 + cs); b2 = b0; } else { b0 = al; b1 = 0; b2 = -al; }
  C[o] = b0 / a0; C[o + 1] = b1 / a0; C[o + 2] = b2 / a0; C[o + 3] = -2 * cs / a0; C[o + 4] = (1 - al) / a0; }
inline void Engine::ioRender (int N) { auto& vl = wvl; auto& vr = wvr; for (int n = 0; n < N; n++) { vl[(size_t) n] = 0; vr[(size_t) n] = 0; } const int NB = ioN; if (ioL.empty() || NB < 1024 || ! ioOn) return;
  const float* L = ioL.data(); const float* R = ioR.empty() ? L : ioR.data(); double* D = ioD; double* ST = ioS; double* C = ioC; double* Z = ioZ; double* G = ioG; double* PG = ioPg;
  const double lvl = S[I::io_lvl], am = S[I::io_anim], ph0 = beat * S[I::io_arate] * 0.25; const int gN = std::max (64, (int) jround (S[I::io_gs] * sr / 1000)), hop = gN >> 1; const double Qp = 1 / (2 * std::sinh (std::log (2.0) / 2 * S[I::io_bw]));
  auto rd = [&] (const float* B, double x) { if (x < 0) x = 0; else if (x > NB - 2) x = NB - 2; const int i = (int) x; const double f = x - i; return (double) B[i] + ((double) B[i + 1] - (double) B[i]) * f; };
  for (int k = 0; k < 8; k++) { const int o = k * 88, kind = (int) D[o]; if (! kind || D[o + 11] >= 1) continue;
    const double amk = D[o + 83], fsh = D[o + 84], prt = std::max (0.0625, D[o + 81] != 0 ? D[o + 81] : 1.0), pam = D[o + 82]; const int pmd = (int) D[o + 80];
    auto panAt = [&] (double cyc, double xp) { double p = D[o + 8]; if (pmd == 1) p += (((long long) cyc & 1) ? -1 : 1) * pam; else if (pmd == 2) p += pam * std::sin (TAU * beat / prt); else if (pmd == 3) p += pam * (gg01 (cyc * 7919 + k * 131 + 17) * 2 - 1); else if (pmd == 4) p += pam * (xp * 2 - 1); return clamp (p, -1.0, 1.0); };
    double dt = 0, df = 0; if (am > 0 && amk > 0) { dt = amk * am * 0.12 * (std::sin (TAU * (ph0 + k * 0.37)) * 0.6 + std::sin (TAU * (ph0 * 1.618 + k * 0.71)) * 0.4); df = amk * am * 1.2 * (std::sin (TAU * (ph0 * 0.77 + k * 0.53)) * 0.6 + std::sin (TAU * (ph0 * 1.31 + k * 0.29)) * 0.4); }
    const double rt = std::pow (2.0, D[o + 5] / 12), gain = D[o + 7] * lvl; const int s0 = k * 4, c0 = k * 20, z0 = k * 16; double gl = 0, gr = 0, pdl = 0, pdr = 0; auto setPan = [&] (double p) { const double pa = (p + 1) * PI / 4, tl = gain * std::cos (pa) * std::sqrt (2.0), tr = gain * std::sin (pa) * std::sqrt (2.0); gl = PG[k * 2]; gr = PG[k * 2 + 1]; pdl = (tl - gl) / N; pdr = (tr - gr) / N; PG[k * 2] = tl; PG[k * 2 + 1] = tr; };
    if (kind == 1) { const double w = std::max (0.0005, D[o + 2] - D[o + 1]), t0 = clamp (D[o + 1] + dt, 0.0, std::max (0.0, 1 - w)); const int a = (int) std::floor (t0 * NB), len = std::max (64, (int) std::floor (w * NB)); const double fm = std::pow (2.0, df + fsh), f0 = clamp (D[o + 3] * fm, 10.0, 22000.0), f1 = clamp (D[o + 4] * fm, 10.0, 22000.0), fl = std::max (32.0, D[o + 9] * len); const int dir = (int) D[o + 6]; const bool hp = f0 > 25, lp = f1 < 19000;
      ioBq (c0, hp ? 1 : 3, f0, 0.5412); ioBq (c0 + 5, hp ? 1 : 3, f0, 1.3066); ioBq (c0 + 10, lp ? 0 : 3, f1, 0.5412); ioBq (c0 + 15, lp ? 0 : 3, f1, 1.3066);
      double ph = ST[s0]; double dr = ST[s0 + 1] < 0 ? -1 : 1; double cyc = ST[s0 + 3]; if (! (ph >= 0 && ph < len)) ph = dir == 1 ? len - 1 : 0; setPan (panAt (cyc, t0 + ph / NB));
      for (int n = 0; n < N; n++) { const double env = std::min (1.0, std::min (ph / fl, (len - ph) / fl)), x = a + ph; double l = rd (L, x) * env, r = rd (R, x) * env;
        for (int q = 0; q < 4; q++) { const int c = c0 + q * 5, z = z0 + q * 4; double y = C[c] * l + Z[z]; Z[z] = C[c + 1] * l - C[c + 3] * y + Z[z + 1]; Z[z + 1] = C[c + 2] * l - C[c + 4] * y; l = y; y = C[c] * r + Z[z + 2]; Z[z + 2] = C[c + 1] * r - C[c + 3] * y + Z[z + 3]; Z[z + 3] = C[c + 2] * r - C[c + 4] * y; r = y; }
        gl += pdl; gr += pdr; vl[(size_t) n] += l * gl; vr[(size_t) n] += r * gr;
        if (dir == 1) { ph -= rt; if (ph < 0) { ph += len; cyc++; } } else if (dir == 2) { ph += rt * dr; if (ph >= len) { ph = std::max (0.0, 2.0 * len - ph - 1); dr = -1; cyc++; } else if (ph < 0) { ph = std::min ((double) len - 1, -ph); dr = 1; cyc++; } } else { ph += rt; if (ph >= len) { ph -= len; cyc++; } } }
      ST[s0] = ph; ST[s0 + 1] = dr; ST[s0 + 3] = std::fmod (cyc, 1048576.0); }
    else { const double per = std::max (0.0625, D[o + 10]), du = bpm / 60 / sr / per; double u = std::fmod (std::fmod (beat / per, 1.0) + 1.0, 1.0), gc = ST[s0 + 2];
      auto pt = [&] (double uu, bool wantY) { const double f = uu * 31; const int i0 = std::min (30, (int) std::floor (f)), i1 = i0 + 1; const double fr = f - i0; const int b = o + 16; return wantY ? D[b + i0 * 2 + 1] + (D[b + i1 * 2 + 1] - D[b + i0 * 2 + 1]) * fr : D[b + i0 * 2] + (D[b + i1 * 2] - D[b + i0 * 2]) * fr; };
      const double yy = clamp (pt (u, true) + (df + fsh) / 8.966, 0.0, 1.0), fc = 40 * std::pow (500.0, yy); setPan (panAt (std::floor (beat / per), pt (u, false))); ioBq (c0, 2, fc, Qp); ioBq (c0 + 5, 2, fc, Qp); ioBq (c0 + 10, 3, 0, 1); ioBq (c0 + 15, 3, 0, 1);
      for (int n = 0; n < N; n++) { u += du; if (u >= 1) u -= 1; gc -= 1; if (gc <= 0) { gc += hop; int g = 0; double ba = -1; for (int q = 0; q < 4; q++) { const double ag = G[(k * 4 + q) * 2 + 1]; if (ag > ba) { ba = ag; g = q; } } const int gi = (k * 4 + g) * 2; G[gi] = clamp (pt (u, false) + dt, 0.0, 1.0) * NB; G[gi + 1] = 0; }
        double l = 0, r = 0; for (int q = 0; q < 4; q++) { const int gi = (k * 4 + q) * 2; const double ag = G[gi + 1]; if (ag < gN) { const double wv = 0.5 - 0.5 * std::cos (TAU * ag / gN), x = G[gi] + ag * rt; l += rd (L, x) * wv; r += rd (R, x) * wv; G[gi + 1] = ag + 1; } }
        for (int q = 0; q < 2; q++) { const int c = c0 + q * 5, z = z0 + q * 4; double y = C[c] * l + Z[z]; Z[z] = C[c + 1] * l - C[c + 3] * y + Z[z + 1]; Z[z + 1] = C[c + 2] * l - C[c + 4] * y; l = y; y = C[c] * r + Z[z + 2]; Z[z + 2] = C[c + 1] * r - C[c + 3] * y + Z[z + 3]; Z[z + 3] = C[c + 2] * r - C[c + 4] * y; r = y; }
        gl += pdl; gr += pdr; vl[(size_t) n] += l * gl; vr[(size_t) n] += r * gr; }
      ST[s0 + 2] = gc; } } }
inline void Engine::sqRender (int N) { auto& vl = wvl; auto& vr = wvr; for (int n = 0; n < N; n++) { vl[(size_t) n] = 0; vr[(size_t) n] = 0; }
  const int nS = sqN; const double b0 = beat, b1 = b0 + N * bpm / 60 / sr;
  const double cyc = SQCYC[(int) clamp (toI32 (P[I::sqcyc]), 0, 4)], stepB = SQDIV[(int) clamp (toI32 (P[I::sqdiv]), 0, 5)], steps = std::max (1.0, jround (cyc / stepB)), ph = S[I::sqphase], u0 = b0 / cyc + ph, u1 = b1 / cyc + ph;
  const bool jump = sqLast < 0 || std::abs (b0 - sqLast) > 0.05; sqLast = b1; sqU = frac (u1);
  auto& cn = sqNotes; int cnt = 0; for (int i = 0; i < NV; i++) { auto& vv = v[(size_t) i]; if (vv.note >= 0 && vv.gate != 0) { int j = cnt++; while (j > 0 && cn[(size_t) j - 1] > vv.note) { cn[(size_t) j] = cn[(size_t) j - 1]; j--; } cn[(size_t) j] = vv.note; } else if (vv.note >= 0 && vv.gate == 0) { vv.env = 0; vv.note = -1; } }
  const double mv = S[I::sqmove]; const int no = sqNo; auto& dP = sqDp; auto& pos = sqPos; auto& O = sqO; const double dts = N / sr;
  const int mvs = toI32 (P[I::sqmvs]); if (mvs > 0) { static const double DBV[6] = { 8, 4, 2, 1, 0.5, 0.25 }; const double db = DBV[mvs - 1], di = std::floor (b0 / db); if (di != sqMd) { sqMd = di; for (int k = 0; k < SQMAXO * 2; k++) sqJ[(size_t) k] = sqMr.next() * 2 - 1; } } else sqMd = -1;
  if (mvs > 0) for (int k = 0; k < no; k++) { pos[(size_t) k * 2] = frac (O[(size_t) k * 3] + mv * 0.08 * sqJ[(size_t) k * 2] + 1); pos[(size_t) k * 2 + 1] = clamp (O[(size_t) k * 3 + 1] + mv * 0.12 * sqJ[(size_t) k * 2 + 1], 0, 1); sqFl[(size_t) k] *= 0.93; }
  else for (int k = 0; k < no; k++) { dP[(size_t) k * 2] = frac (dP[(size_t) k * 2] + dts * (0.031 + 0.017 * ((k * 7) % 5))); dP[(size_t) k * 2 + 1] = frac (dP[(size_t) k * 2 + 1] + dts * (0.023 + 0.013 * ((k * 3) % 7)));
    pos[(size_t) k * 2] = frac (O[(size_t) k * 3] + mv * 0.08 * SIN[(size_t) (toI32 (dP[(size_t) k * 2] * SINN) & SINM)] + 1); pos[(size_t) k * 2 + 1] = clamp (O[(size_t) k * 3 + 1] + mv * 0.12 * SIN[(size_t) (toI32 (dP[(size_t) k * 2 + 1] * SINN) & SINM)], 0, 1); sqFl[(size_t) k] *= 0.93; }
  if (! jump && ! sqL.empty() && nS > 300 && u1 > u0) { const int rpt = (int) clamp (toI32 (P[I::sqrpt]), 1, 4); const bool gs = P[I::sqgs] >= 1; const double sh = S[I::sqshuf];
    for (int k = 0; k < no; k++) { double x = pos[(size_t) k * 2]; if (gs) { const long long st = (long long) jround (x * steps) % (long long) steps; x = (st + ((st & 1) ? sh * 0.5 : 0)) / steps; }
      for (int j = 0; j < rpt; j++) { const double xx = x + j * stepB / rpt / cyc; for (double t = std::ceil (u0 - xx) + xx; t < u1; t += 1) sqFire (k, pos[(size_t) k * 2 + 1], O[(size_t) k * 3 + 2], (int) clamp (std::floor ((t - u0) / (u1 - u0) * N), 0, N - 1), cnt, stepB); } } }
  const int ft = toI32 (P[I::sqft]); const double res = S[I::sqres], wd = S[I::sqwidth], lvl = S[I::sqlvl], rc = S[I::sqrc] * 3, rrr = S[I::sqrr] * 0.6; auto& VZ = sqVZ; sqC += (S[I::sqcut] - sqC) * 0.3;
  if (! sqL.empty()) for (int i = 0; i < SQV; i++) { const size_t ii = (size_t) i; if (! sqSt[ii]) continue; const double fc = std::min (sr * 0.45, std::max (20.0, sqC * std::pow (2.0, sqVc[ii] * rc))), fq = std::tan (PI * fc / sr), kk = 2 - 2 * clamp (res + sqVr[ii] * rrr, 0, 0.95), a1 = 1 / (1 + fq * (fq + kk)), a2 = fq * a1, a3 = fq * a2; const size_t zo = ii * 4;
    double p = sqP[ii], e = sqE[ii]; int st = sqSt[ii]; const double inc = sqI[ii], a = sqA[ii], b = sqB[ii], ac = sqAc[ii], dc = sqDc[ii], g = sqG[ii], pl = sqPl[ii], pr = sqPr[ii]; double h = sqH[ii];
    for (int n = sqOff[ii]; n < N; n++) { if (st == 1) { e += ac; if (e >= 1) { e = 1; st = h > 0 ? 3 : 2; } } else if (st == 3) { if (--h <= 0) st = 2; } else { e *= dc; if (e < 1e-4) { st = 0; break; } }
      if (p < a || p >= b) { st = 0; break; } const double rem = inc > 0 ? (b - p) / inc : (p - a) / -inc, ggn = e * g * (rem < 128 ? rem / 128 : 1);
      double xl = sqHerm (sqL, p) * ggn * pl, xr = sqHerm (sqR, p) * ggn * pr; p += inc;
      { const double v3 = xl - VZ[zo + 1], v1 = a1 * VZ[zo] + a2 * v3, v2 = VZ[zo + 1] + a2 * VZ[zo] + a3 * v3; VZ[zo] = 2 * v1 - VZ[zo]; VZ[zo + 1] = 2 * v2 - VZ[zo + 1]; xl = ft == 0 ? v2 : ft == 1 ? v1 : xl - kk * v1 - v2; }
      { const double v3 = xr - VZ[zo + 3], v1 = a1 * VZ[zo + 2] + a2 * v3, v2 = VZ[zo + 3] + a2 * VZ[zo + 2] + a3 * v3; VZ[zo + 2] = 2 * v1 - VZ[zo + 2]; VZ[zo + 3] = 2 * v2 - VZ[zo + 3]; xr = ft == 0 ? v2 : ft == 1 ? v1 : xr - kk * v1 - v2; }
      vl[(size_t) n] = (float) (vl[(size_t) n] + xl); vr[(size_t) n] = (float) (vr[(size_t) n] + xr); }
    sqP[ii] = p; sqE[ii] = e; sqSt[ii] = st; sqH[ii] = h; sqOff[ii] = 0; }
  for (int n = 0; n < N; n++) { const double M = ((double) vl[(size_t) n] + vr[(size_t) n]) * 0.5, Sd = ((double) vl[(size_t) n] - vr[(size_t) n]) * 0.5 * wd; vl[(size_t) n] = (float) ((M + Sd) * lvl); vr[(size_t) n] = (float) ((M - Sd) * lvl); } }
inline void Engine::smpRender (int N, bool indep) { auto& vl = wvl; auto& vr = wvr; const int nS = smN; auto& hd = smHd; for (int n = 0; n < N; n++) { vl[(size_t) n] = 0; vr[(size_t) n] = 0; }
  if (smL.empty() || nS < 2) { std::fill (hd.begin(), hd.end(), -1.f); return; }
  const double velA = S[I::vel], ca = 1 - std::exp (-3 / (std::max (0.0005, S[I::atk]) * sr)), cd = 1 - std::exp (-1 / (S[I::adec] * sr)), cr = 1 - std::exp (-1 / (S[I::rel] * sr)), sus = S[I::asus];
  const bool loopOn = P[I::smloop] >= 1; const int dm = toI32 (P[I::smdir]); const double xfr = clamp (S[I::smxf], 0, 0.5), fiS = std::max (1.0, S[I::smfi] * 0.001 * sr), foS = std::max (1.0, S[I::smfo] * 0.001 * sr);
  const double root = P[I::smroot]; const bool key = P[I::smkey] >= 1; const double trs = S[I::smtr] + S[I::smfine] / 100, spd = S[I::smspd]; const bool lp = P[I::smlp] >= 1; const double gA = clamp (S[I::trima], 0, 0.99) * nS, gB = clamp (S[I::trimb], 0.01, 1) * nS;
  const double HP = PI / 2; int cnt = 0; int anySolo = 0; for (int j = 0; j < NV; j++) if (vc[(size_t) j][24] >= 1) anySolo = 1;
  for (int i = 0; i < NV; i++) { auto& vv = v[(size_t) i]; const size_t ii = (size_t) i; if (vv.note < 0) { hd[ii] = -1; continue; } vv.bin = clamp (std::log (mtof (vv.note) / 20) / std::log (1000.0), 0, 1); const int g = vv.gate != 0 ? 1 : 0; const auto& c = vc[ii];
    double a, b, mult; if (lp) { a = clamp (c[12], 0, 1) * nS; b = clamp (c[13], 0, 1) * nS; mult = c[14]; } else { a = gA; b = gB; mult = 1; }
    if (b < a) std::swap (a, b); if (b - a < 64) { b = std::min ((double) nS, a + 64); if (b - a < 64) a = std::max (0.0, b - 64); }
    const double sgnM = mult < 0 ? -1 : 1, dir0 = ((dm == 0 || dm == 2) ? 1 : -1) * sgnM;
    if (g && ! smPg[ii]) { if (smSt[ii] == 0) smEnv[ii] = 0; smSt[ii] = 1; smVel[ii] = 1 - velA + velA * vv.vel; smAge[ii] = 0; smPos[ii] = dir0 > 0 ? a : b; smDir[ii] = dir0; smNext[ii] = -1; smCap[ii] = -1; smXc[ii] = 0; smRpT[ii] = 0; }
    else if (! g && smPg[ii] && smSt[ii] != 0) smSt[ii] = 4;
    const double rtMin = toI32 (c[15]), rtMax = toI32 (c[16]), rtPr = c[17] / 100.0, bpb = bpm / 60 / sr, beat0 = beat;
    if (smSt[ii] == 0 && g && smPg[ii] && rtMin > 0) { const double bt = beat0 + (N - 1) * bpb; if (smNext[ii] < 0) { const double pd = rtPer (rtMin, rtMax); smNext[ii] = (std::floor (bt / pd) + 1) * pd; }
      else if (bt >= smNext[ii]) { if (rtPr >= 1 || r.next() < rtPr) { smSt[ii] = 1; smEnv[ii] = 0; smAge[ii] = 0; smPos[ii] = dir0 > 0 ? a : b; smDir[ii] = dir0; smXc[ii] = 0; smCap[ii] = -1; smRpT[ii] = 0; } const double pd = rtPer (rtMin, rtMax); smNext[ii] = (std::floor (bt / pd) + 1) * pd; } }
    smPg[ii] = (uint8_t) g; if (smSt[ii] == 0) { vv.env = 0; hd[ii] = -1; continue; } cnt++;
    const double len = b - a, xs = std::min (xfr * len, len * 0.5), rate = std::pow (2.0, ((key ? vv.note - root : 0) + trs) / 12) * spd * std::abs (mult), velG = smVel[ii], ks = rate > 1 ? 1 / std::min (rate * 1.1, SNMAX) : 1;
    double env = smEnv[ii]; int st = smSt[ii]; double pos = smPos[ii], d = smDir[ii], age = smAge[ii], rpT = smRpT[ii], rpS = smRpS[ii], rpW = rpWv[ii], cap = smCap[ii], capd = smCapD[ii], xo = smXo[ii], xd = smXd[ii], xc = smXc[ii]; const double XN = std::max (8.0, jround (0.005 * sr)), tgMg = (c[23] >= 1 || (anySolo && c[24] < 1)) ? 0 : 1; double mg_ = smMg[ii];
    for (int n = 0; n < N; n++) {
      if (st == 1) { env += (1.05 - env) * ca; if (env >= 1) { env = 1; st = 2; } } else if (st == 2) env += (sus - env) * cd; else if (st == 4) { env += (0 - env) * cr; if (env < 1e-5) { env = 0; st = 0; break; } }
      if (rtMin > 0 && st != 4) { const double bt = beat0 + n * bpb;
        if (smNext[ii] < 0) { const double pd = rtPer (rtMin, rtMax); smNext[ii] = (std::floor (bt / pd) + 1) * pd; }
        else if (bt >= smNext[ii]) { if (rtPr >= 1 || r.next() < rtPr) { if (cap < 0) { cap = pos; capd = d; if (c[25] >= 1) { static const double RP[3] = { 0.25, 0.5, 0.75 }; const double r1 = r.next(); const double r2 = r.next(); rpT = RP[(int) std::floor (r1 * 3)] * (r2 < 0.5 ? -1 : 1); } } else { xo = pos; xd = dm < 2 ? dir0 : d; xc = XN; pos = clamp (cap, a, b); d = capd; } } else { cap = -1; rpT = 0; } const double pd = rtPer (rtMin, rtMax); smNext[ii] = (std::floor (bt / pd) + 1) * pd; } }
      const double dd = dm < 2 ? dir0 : d; double sL = smRd (smL, pos, ks), sR = smRd (smR, pos, ks);
      if (loopOn && xs > 1 && dm < 2) {
        if (dd > 0 && pos >= b - xs) { const double t = (pos - (b - xs)) / xs, w1_ = std::cos (t * HP), w2_ = std::sin (t * HP), p2 = pos - len + xs; sL = sL * w1_ + smRd (smL, p2, ks) * w2_; sR = sR * w1_ + smRd (smR, p2, ks) * w2_; }
        else if (dd < 0 && pos <= a + xs) { const double t = (a + xs - pos) / xs, w1_ = std::cos (t * HP), w2_ = std::sin (t * HP), p2 = pos + len - xs; sL = sL * w1_ + smRd (smL, p2, ks) * w2_; sR = sR * w1_ + smRd (smR, p2, ks) * w2_; } }
      if (xc > 0) { const double t = 1 - xc / XN, wn = std::sin (t * HP), wo = std::cos (t * HP); sL = sL * wn + smRd (smL, xo, ks) * wo; sR = sR * wn + smRd (smR, xo, ks) * wo; xo = clamp (xo + xd * rate, a, b); xc--; }
      double f = age < fiS ? age / fiS : 1;
      if (! loopOn && dm < 2) { const double dist = dd > 0 ? b - pos : pos - a; if (dist < foS) f *= std::max (0.0, dist / foS); }
      mg_ += (tgMg - mg_) * 0.004; if (rpT != 0) rpS += (rpT - rpS) * 0.003; rpW += ((rpT != 0 ? 1 : 0) - rpW) * 0.003; const double eg = env * velG * f * mg_; age++; rpOff[ii] = rpS; rpWv[ii] = rpW;
      if (indep) mvOut (i, vv, n, sL, sR, eg, vl.data(), vr.data()); else if (rpW > 1e-6) { const double pg = (rpS * rpW + 1) * PI / 4; vl[(size_t) n] = (float) (vl[(size_t) n] + sL * eg * std::cos (pg) * std::sqrt (2.0)); vr[(size_t) n] = (float) (vr[(size_t) n] + sR * eg * std::sin (pg) * std::sqrt (2.0)); } else { vl[(size_t) n] = (float) (vl[(size_t) n] + sL * eg); vr[(size_t) n] = (float) (vr[(size_t) n] + sR * eg); }
      pos += dd * rate;
      if (dm < 2) { if (loopOn) { if (dd > 0 && pos >= b) pos -= len - xs; else if (dd < 0 && pos <= a) pos += len - xs; if (pos < a) pos = a; else if (pos > b) pos = b; }
        else if ((dd > 0 && pos >= b) || (dd < 0 && pos <= a)) { env = 0; st = 0; break; } }
      else { if (pos >= b) { pos = 2 * b - pos; d = -1; } else if (pos <= a) { pos = 2 * a - pos; d = 1; } if (pos < a) pos = a; else if (pos > b) pos = b; } }
    smEnv[ii] = env; smSt[ii] = (uint8_t) st; smPos[ii] = pos; smDir[ii] = d; smAge[ii] = age; smMg[ii] = mg_; smRpT[ii] = rpT; smRpS[ii] = rpS; smCap[ii] = cap; smCapD[ii] = capd; smXo[ii] = xo; smXd[ii] = xd; smXc[ii] = xc; vv.env = env * velG; hd[ii] = (float) (st == 0 ? -1 : (st == 4 ? 2 : 0) + pos / nS); }
  if (nrOn) nrvTail (N);
  const double wn = 1 / std::sqrt ((double) std::max (1, cnt)); wnorm += (wn - wnorm) * 0.3; for (int n = 0; n < N; n++) { vl[(size_t) n] = (float) (vl[(size_t) n] * wnorm); vr[(size_t) n] = (float) (vr[(size_t) n] * wnorm); } }
} // namespace mg
