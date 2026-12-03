// Engine: constructor, tablas de ondas y utilidades de voz — traducción directa de la web.
#pragma once
namespace mg {
inline Engine::Engine (double s) : sr (s), ott (s), ottG (s), padF (s), padFN (s), grF (s), grF2 (s), ottH (s), grF3 (s), ottJ (s), ggp (new GGlitch (s)), drp (new GGlitch (s)), gg (*ggp), dr (*drp), chop (s), vox (s), vst (s), arp (s) {
  dr.isDr = 1; sfx = nullptr;
  for (int i = 0; i < SINN; i++) SIN[(size_t) i] = (float) std::sin (TAU * i / SINN);
  for (int i = 0; i <= WN; i++) { const double w = (double) i / WN; WH[(size_t) i] = (float) (0.5 - 0.5 * std::cos (TAU * w)); WP[(size_t) i] = (float) (w < 0.02 ? w / 0.02 : std::exp (-7 * (w - 0.02)) * (w > 0.9 ? (1 - w) * 10 : 1)); }
  for (int k = 0; k < NP; k++) { P[(size_t) k] = B[(size_t) k] = S[(size_t) k] = PD[k].def; KC[(size_t) k] = isCont (k) ? 1 : 0; }
  for (int y = 0; y < MAPN; y++) for (int x = 0; x < MAPN; x++) { const double u = x / 255.0, vv = y / 255.0; double a = 0.5 + 0.28 * std::sin (u * 17 + vv * 6) + 0.22 * std::sin (u * 41 - vv * 11 + 1.3) + 0.2 * std::sin (vv * 23 + u * 3); a = clamp ((a - 0.35) * 2.2, 0, 1); mapA[(size_t) (y * MAPN + x)] = mapB[(size_t) (y * MAPN + x)] = (uint8_t) jround (a * 255); }
  for (int i = 0; i < NV; i++) { v.emplace_back (i); vc.emplace_back (VDEF, VDEF + 35); }
  nrD0 = jround (0.043 * sr);
  { const double c0[5] = { 40, 52, 55, 59, 62 }; setChordRaw (c0, 5); }
  lpF = std::min (20000.0, sr * 0.49); trLen = std::max (1.0, jround (sr * 0.012));
  sc = 1 - std::exp (-1 / (sr * 0.012)); sc15 = 1 - std::exp (-1 / (sr * 0.015)); sc25 = 1 - std::exp (-1 / (sr * 0.025)); limRel = 1 - std::exp (-1 / (sr * 0.05)); dcC = std::exp (-TAU * 10 / sr);
  for (int b = 0; b < NB; b++) { const double f = std::min (sr * 0.49, 20 * std::pow (1000.0, b / 63.0)), w = TAU * f / sr, a = std::sin (w) / 8, a0 = 1 + a; bb0[(size_t) b] = a / a0; ba1[(size_t) b] = -2 * std::cos (w) / a0; ba2[(size_t) b] = (1 - a) / a0; }
  for (int i = 0; i < 8; i++) { mrLen[(size_t) i] = (int32_t) jround (MRL[i] * sr / 48000); mr.emplace_back ((size_t) mrLen[(size_t) i], 0.f); }
  dcur = sr * 0.3; d2c.assign (NV, sr * 0.25); d2t.assign (NV, sr * 0.25);
  for (int k = 0; k < 9; k++) { rk.emplace_back (new FxRack (sr, 777 + k * 131)); rk.back()->ix = k == 8 ? 4 : k; }
  for (int k = 0; k < 8; k++) { vP[k].assign (NP, 0.0); vS[k].assign (NP, 0.0); vC[k].assign (18, 0.0); vq[k].assign (10, 0.0); }
  sps[0].reset (new SpecSlot (sr, 1)); sps[1].reset (new SpecSlot (sr, 2));
  for (int k = 0; k < 7; k++) { auxL[k].assign (128, 0.f); auxR[k].assign (128, 0.f); }
  for (int k = 0; k < 2; k++) for (int q = 0; q < 64; q++) sl[k].tab[q] = q < 32 ? 1.f : 0.f;
  agK = 1 - std::exp (-1 / (0.005 * sr));
  for (int c = 0; c < 2; c++) for (int i = 0; i < 4; i++) apB.emplace_back ((size_t) jround (APL[c][i] * sr / 48000) + 1, 0.f);
  for (int i = 0; i < 16; i++) fb.emplace_back ((size_t) FDN, 0.f); for (int i = 0; i < 16; i++) fap.emplace_back ((size_t) jround (FAPL[i] * sr / 48000), 0.f);
  for (int i = 0; i < 16; i++) { flen[(size_t) i] = (float) (FLINES[i] * sr / 48000); fph[(size_t) i] = (float) r.next(); }
  d1 = SRnd (r, 1); d2 = SRnd (r, 0.37);
  for (int b = 0; b < NB; b++) spW[(size_t) b] = (float) std::pow (std::max (40.0, 20 * std::pow (1000.0, b / 63.0)) / 200, -0.35);
  for (int c = 0; c < 2; c++) for (int k = 0; k < 4; k++) blA.emplace_back ((size_t) BLL[c][k], 0.f);
  for (int i = 0; i < TN / 2; i++) { FC[(size_t) i] = std::cos (TAU * i / TN); FS[(size_t) i] = std::sin (TAU * i / TN); }
  for (int s2 = 0; s2 < 3; s2++) { tc[s2].assign ((size_t) NF * NM * TN, 0.f); tn[s2].assign ((size_t) NF * NM * TN, 0.f); }
  { VF frm (TN); for (int i = 0; i < TN; i++) frm[(size_t) i] = (float) (2.0 * i / TN - 1); const VF h = analyze (frm, 1); for (int s2 = 0; s2 < 3; s2++) { setTable (s2, h, 1); while (job[s2].on) buildStep (64); } }
  for (int k = 0; k < SQMAXO * 2; k++) sqDp[(size_t) k] = std::fmod (k * 0.618034, 1.0);
  for (int k = 0; k < 4; k++) bin.emplace_back (new Bin (sr));
  for (int k = 0; k < 17; k++) rtpIdx[k] = pidx (RTP[k].id);
}
inline void Engine::fft (VD& re, VD& im, bool) { const int n = TN;
  for (int i = 1, j = 0; i < n; i++) { int b = n >> 1; for (; j & b; b >>= 1) j ^= b; j ^= b; if (i < j) { std::swap (re[(size_t) i], re[(size_t) j]); std::swap (im[(size_t) i], im[(size_t) j]); } }
  for (int len = 2; len <= n; len <<= 1) { const int half = len >> 1, step = n / len; for (int i = 0; i < n; i += len) for (int k = 0; k < half; k++) { const double wr = FC[(size_t) (k * step)], wi = -FS[(size_t) (k * step)]; const int a = i + k, b = a + half; const double tr = re[(size_t) b] * wr - im[(size_t) b] * wi, ti = re[(size_t) b] * wi + im[(size_t) b] * wr; re[(size_t) b] = re[(size_t) a] - tr; im[(size_t) b] = im[(size_t) a] - ti; re[(size_t) a] += tr; im[(size_t) a] += ti; } } }
inline VF Engine::analyze (const VF& frames, int nf) { VF out ((size_t) nf * HN * 2); for (int f = 0; f < nf; f++) { for (int i = 0; i < TN; i++) { fr[(size_t) i] = frames[(size_t) (f * TN + i)]; fi[(size_t) i] = 0; } fft (fr, fi, false); for (int h = 1; h <= HN; h++) { out[(size_t) ((f * HN + h - 1) * 2)] = (float) (2 * fr[(size_t) h] / TN); out[(size_t) ((f * HN + h - 1) * 2 + 1)] = (float) (2 * fi[(size_t) h] / TN); } } return out; }
inline void Engine::setTable (int s, const VF& h, int nf) { if (s < 0 || s > 2) return; nf = (int) clamp (nf, 1, NF); job[s].on = true; job[s].h = h; job[s].nf = nf; job[s].f = 0; job[s].m = 0; }
inline void Engine::buildStep (int steps) { for (int st = 0; st < steps; st++) for (int s = 0; s < 3; s++) { auto& j = job[s]; if (! j.on) continue; std::fill (fr.begin(), fr.end(), 0.0); std::fill (fi.begin(), fi.end(), 0.0);
    const int hm = HN >> j.m, base = j.f * HN * 2; for (int h = 1; h <= hm; h++) { const double a = j.h[(size_t) (base + (h - 1) * 2)] * 0.5, b = j.h[(size_t) (base + (h - 1) * 2 + 1)] * 0.5; fr[(size_t) h] = a; fi[(size_t) h] = -b; fr[(size_t) (TN - h)] = a; fi[(size_t) (TN - h)] = b; }
    fft (fr, fi, false); const int o = (j.f * NM + j.m) * TN; auto& dst = tn[s]; for (int i = 0; i < TN; i++) dst[(size_t) (o + i)] = (float) fr[(size_t) i];
    if (++j.m >= NM) { j.m = 0; if (++j.f >= j.nf) { std::swap (tc[s], tn[s]); tnf[s] = j.nf; j.on = false; j.h.clear(); } } } }
inline int Engine::mipFor (double f) const { const double lim = sr * 0.5 / std::max (1.0, f); int m = 0; while (m < 8 && (HN >> m) > lim) m++; return m; }
inline double Engine::warpP (double p, int wp, double wa) const { switch (wp) { case 1: return std::pow (p, 1 + wa * 3); case 2: return 1 - std::pow (1 - p, 1 + wa * 3); case 3: { const double q = p * (1 + wa * 7); return q - std::floor (q); }
    case 4: { const double w = 0.5 - 0.46 * wa; return p < w ? 0.5 * p / w : 0.5 + 0.5 * (p - w) / (1 - w); } case 5: return p + wa * ((p < 0.5 ? 2 * p : 2 - 2 * p) - p); default: return p; } }
inline double Engine::rdT (const VF& t, int o0, int o1, double ff, double p) const { const double x = p * TN; const int i0 = toI32 (x); const double fr_ = x - i0; const int i1 = (i0 + 1) & TM; double a = t[(size_t) (o0 + i0)] + ((double) t[(size_t) (o0 + i1)] - t[(size_t) (o0 + i0)]) * fr_; if (ff > 0) { const double b = t[(size_t) (o1 + i0)] + ((double) t[(size_t) (o1 + i1)] - t[(size_t) (o1 + i0)]) * fr_; a += (b - a) * ff; } return a; }
inline double Engine::uniOff (int U, int u, int um) { double dd = U > 1 ? (double) u / (U - 1) * 2 - 1 : 0; if (U > 1) { const double sg = dd > 0 ? 1.0 : dd < 0 ? -1.0 : 0.0; if (um == 1) dd = sg * std::pow (std::abs (dd), 1.5); else if (um == 2) dd = dd * std::abs (dd); else if (um == 3) dd = sg * std::sqrt (std::abs (dd)); else if (um == 4) { const double x = std::sin (u * 12.9898 + 78.233) * 43758.5453; dd = (x - std::floor (x)) * 2 - 1; } } return dd; }
inline void Engine::uniSetup (int o, int U, double det, double blend, double stw, double pan, double lvl, double rng, int um, int stk, double mov, double mrt, int N) { auto& R = ur[o]; auto& GL = ugl[o]; auto& GR = ugr[o]; auto& GM = ugm[o]; auto& gx = ugx; const double maxc = 100 * det * det * rng; double sum = 0; const double* MD = nullptr;
  if (mov > 0 && U > 1) { umC[o] -= N; if (umC[o] <= 0) { umC[o] = sr / (std::max (0.03, mrt) * 4); umK += 1; for (int u = 0; u < 16; u++) umT[o][u] = gg01 (umK * 7919 + u * 131 + o * 977) * 2 - 1; } const double c = 1 - std::exp (-N / sr * mrt * 2.5); for (int u = 0; u < 16; u++) umD[o][u] += (umT[o][u] - umD[o][u]) * c; MD = umD[o]; }
  for (int u = 0; u < U; u++) { const double offs = uniOff (U, u, um); double rr = std::pow (2.0, offs * maxc / 1200); if (stk && U > 1 && u % 2 == 1) { const int k = (u >> 1) & 1; rr *= stk == 1 ? 2 : stk == 2 ? 0.5 : stk == 3 ? (k ? 0.5 : 2) : stk == 4 ? 1.4983 : (k ? 2.9966 : 2); } if (MD) rr *= std::pow (2.0, MD[u] * mov * 14 / 1200); R[(size_t) u] = rr; gx[(size_t) u] = 1 - (1 - blend) * 0.85 * std::abs (offs); sum += gx[(size_t) u] * gx[(size_t) u]; }
  const double nrm = 1 / std::sqrt (sum);
  for (int u = 0; u < U; u++) { const double offs = uniOff (U, u, um), g = gx[(size_t) u] * nrm, pp = clamp (pan + stw * offs, -1, 1), a = (pp + 1) * PI / 4; GM[(size_t) u] = g; GL[(size_t) u] = g * lvl * std::cos (a) * std::sqrt (2.0); GR[(size_t) u] = g * lvl * std::sin (a) * std::sqrt (2.0); } }
inline void Engine::fsec (double x, int o, double a, double b, double c, double k) { auto& st = wfs; const double s0 = st[(size_t) o], s1 = st[(size_t) o + 1], v3 = x - s1, v1 = a * s0 + b * v3, v2 = s1 + b * s0 + c * v3; st[(size_t) o] = 2 * v1 - s0; st[(size_t) o + 1] = 2 * v2 - s1; const double hp = x - k * v1 - v2; so[0] = v2; so[1] = hp; so[2] = k * v1; so[3] = hp + v2; }
inline void Engine::mvSetup (double dirV, double sepV, double sm_) { auto& m = mvx; m.dirV = dirV; m.sepV = sepV; m.sm = sm_; m.imT = S[I::imgmix]; m.bpm = bpm; m.fscan = fscan; m.mt0 = mtime; m.casc = S[I::pcasc]; }
inline void Engine::mvOut (int i, MVoice& vv, int n, double oL, double oR, double eg, float* vl, float* vr) { const auto& m = mvx; const auto& c = vc[(size_t) i]; const double sm_ = m.sm;
  if (c[1] >= 8) vv.lfo = frac (vv.lfo + std::max (0.001, (double) c[1 + 1]) / sr); else vv.lfo = frac (vv.lfo + m.bpm / 60 / SYNCB[toI32 (c[1])] / sr);
  const double mod = c[0] >= 1 ? SIN[(size_t) (toI32 (vv.lfo * SINN) & SINM)] : 0; vv.mod = mod;
  if ((toI32 (m.mt0 + n + i * 7) & 63) == 0) { const double pos = clamp (m.fscan + mod * c[3] / 200, 0, 1), posL = clamp (pos - m.sepV, 0, 1), posR = clamp (pos + m.sepV, 0, 1);
    vv.tL = m.dirV != 0 ? pixel (posL, vv.bin) : pixel (vv.bin, posL); vv.tR = m.dirV != 0 ? pixel (posR, vv.bin) : pixel (vv.bin, posR); vPL[(size_t) i] = (float) posL; vPR[(size_t) i] = (float) posR; vBand[(size_t) i] = (float) vv.bin; }
  vv.gl += (vv.tL - vv.gl) * sm_; vv.gr += (vv.tR - vv.gr) * sm_;
  const double tD = clamp ((c[10] + mod * c[11]) / 100, 0, 1); vv.mixD += (tD - vv.mixD) * sm_; vv.downPh += clamp (c[9], 500, sr) / sr;
  if (vv.downPh >= 1) { vv.downPh -= 1; vv.held = oL; vv.heldR = oR; } oL = oL * (1 - vv.mixD) + vv.held * vv.mixD; oR = oR * (1 - vv.mixD) + vv.heldR * vv.mixD;
  if (ncOn) { ncRun (vv, c, oL, oR, sm_); oL = cO0; oR = cO1; }
  if (c[6] >= 8) vv.panPh = frac (vv.panPh + std::max (0.001, (double) c[7]) / sr); else vv.panPh = frac (vv.panPh + m.bpm / 60 / SYNCB[toI32 (c[6])] / sr);
  double pt = clamp (c[4] / 100.0 + (c[5] >= 1 ? SIN[(size_t) (toI32 (frac (vv.panPh + i * m.casc) * SINN) & SINM)] * c[8] / 100.0 : 0), -1, 1); { const double rw = rpWv[(size_t) i]; if (rw > 1e-6) pt += (rpOff[(size_t) i] - pt) * rw; } vv.panS += (pt - vv.panS) * sm_; const double pg = (vv.panS + 1) * PI / 4;
  const double gL_ = 1 - m.imT + m.imT * vv.gl, gR_ = 1 - m.imT + m.imT * vv.gr;
  const double aL = oL * eg * gL_ * std::cos (pg) * std::sqrt (2.0), aR = oR * eg * gR_ * std::sin (pg) * std::sqrt (2.0);
  if (nrOn) { nrvRun (i, aL, aR); nrBL[(size_t) n] = (float) (nrBL[(size_t) n] + nrO0); nrBR[(size_t) n] = (float) (nrBR[(size_t) n] + nrO1); nrN[(size_t) i] = n; }
  if (d2Cap != 0) d2V[(size_t) (i * 128 + n)] = (float) (d2V[(size_t) (i * 128 + n)] + (aL + aR) * 0.5);
  const int sp = bnVS[(size_t) i]; if (sp) { nsL[sp - 1][(size_t) n] = (float) (nsL[sp - 1][(size_t) n] + aL); nsR[sp - 1][(size_t) n] = (float) (nsR[sp - 1][(size_t) n] + aR); } else { vl[n] = (float) (vl[n] + aL); vr[n] = (float) (vr[n] + aR); } }
inline void Engine::ncRun (MVoice& vv, const VF& c, double x0, double x1, double sm_) { if (vv.note != vv.crN) { vv.crN = vv.note; vv.crF = mtof (vv.note); }
  vv.crM += (clamp (c[26] / 100.0, 0, 1) - vv.crM) * sm_; vv.crPh += std::min (1.0, (c[28] >= 1 ? vv.crF * (1 << (int) clamp (toI32 (c[27]), 0, 8)) : clamp (c[29], 100, 20000)) / sr);
  if (vv.crPh >= 1) { vv.crPh -= 1; vv.crL = x0; vv.crR = x1; }
  cO0 = x0 + (vv.crL - x0) * vv.crM; cO1 = x1 + (vv.crR - x1) * vv.crM; }
inline void Engine::nrvSetup (int, double bt) { std::fill (nrN.begin(), nrN.end(), -1); std::fill (nrBL.begin(), nrBL.end(), 0.f); std::fill (nrBR.begin(), nrBR.end(), 0.f);
  for (int i = 0; i < NV; i++) { const auto& c = vc[(size_t) i]; nrG[(size_t) i] = 0; auto& vv = v[(size_t) i]; if (c[21] < 8) vv.rvPh = frac (bt / SYNCB[toI32 (c[21])] + i * 0.11); } }
inline void Engine::nrvRun (int i, double inL, double inR) { const auto& c = vc[(size_t) i]; auto& vv = v[(size_t) i]; const int base = i * NRL, w = nrW[(size_t) i];
  if (c[21] >= 8) vv.rvPh = frac (vv.rvPh + std::max (0.001, (double) c[22]) / sr); else vv.rvPh = frac (vv.rvPh + bpm / 60 / SYNCB[toI32 (c[21])] / sr);
  const double mix = clamp (c[18] / 100.0, 0, 1) * (1 - c[20] / 100.0 + c[20] / 100.0 * (0.5 + 0.5 * SIN[(size_t) (toI32 (vv.rvPh * SINN) & SINM)])), sL = inL * mix, sR = inR * mix, fbk = nrG[(size_t) i];
  double reg = 0; if (fbk > 0) { nrLp[(size_t) i] = (float) (nrLp[(size_t) i] + 0.5 * (nrB[(size_t) (base + ((w - (int) nrD0) & NRM))] - nrLp[(size_t) i])); reg = nrLp[(size_t) i] * fbk; } nrB[(size_t) (base + w)] = (float) (fbk > 0 ? (sL + sR) * 0.5 + reg : 0); nrW[(size_t) i] = (w + 1) & NRM;
  const double e = std::abs (reg) + std::abs (sL) + std::abs (sR); nrE[(size_t) i] = (float) (e > nrE[(size_t) i] ? e : nrE[(size_t) i] * 0.9999);
  nrMx[(size_t) i] = (float) mix; nrO0 = sL + reg; nrO1 = sR + reg; }
inline void Engine::nrvTail (int N) { for (int i = 0; i < NV; i++) { if (nrE[(size_t) i] < 1e-7 || nrG[(size_t) i] <= 0) continue; for (int n = nrN[(size_t) i] + 1; n < N; n++) { nrvRun (i, 0, 0); nrBL[(size_t) n] = (float) (nrBL[(size_t) n] + nrO0); nrBR[(size_t) n] = (float) (nrBR[(size_t) n] + nrO1); } } }
inline double Engine::smRd (const VF& b, double p, double st) const { if (p < 0) p = 0; const int n = smN, i = toI32 (p); const double f = p - i; const auto& Tt = SNT(); const double sp = st * SNL; double acc = 0;
  { double x = f * sp; int k = i; for (; x < SNE && k >= 0; x += sp, k--) { if (k >= n) continue; const int q = toI32 (x); acc += b[(size_t) k] * (Tt[(size_t) q] + (Tt[(size_t) q + 1] - Tt[(size_t) q]) * (x - q)); } }
  { double x = (1 - f) * sp; int k = i + 1; for (; x < SNE && k < n; x += sp, k++) { const int q = toI32 (x); acc += b[(size_t) k] * (Tt[(size_t) q] + (Tt[(size_t) q + 1] - Tt[(size_t) q]) * (x - q)); } }
  return acc * st; }
inline double Engine::rtPer (double mn, double mx) { if (mx < 1) mx = mn; const double lo = std::min (mn, mx), hi = std::max (mn, mx); const double k = hi > lo ? lo + std::floor (r.next() * (hi - lo + 1)) : lo; return RTB[(int) (std::min (9.0, std::max (1.0, k)) - 1)]; }
inline VD& Engine::bnMix (double l, double r_, double l1, double r1, double l2, double r2) { auto& BN = bin; auto& o = bnO;
  if (bnMV != 0) { BN[3]->iL = l; BN[3]->iR = r_; if (BN[3]->step()) { l += (BN[3]->OL - l) * BN[3]->M; r_ += (BN[3]->OR - r_) * BN[3]->M; } }
  if (toI32 (bnNote) & 1) { BN[1]->iL = l1; BN[1]->iR = r1; if (BN[1]->step()) { l1 += (BN[1]->OL - l1) * BN[1]->M; r1 += (BN[1]->OR - r1) * BN[1]->M; } }
  if (toI32 (bnNote) & 2) { BN[2]->iL = l2; BN[2]->iR = r2; if (BN[2]->step()) { l2 += (BN[2]->OL - l2) * BN[2]->M; r2 += (BN[2]->OR - r2) * BN[2]->M; } }
  o[0] = l + l1 + l2; o[1] = r_ + r1 + r2; return o; }
inline void Engine::setSq (const std::vector<double>& a, int n) { n = std::min (SQMAXO, n); for (int k = 0; k < n * 3 && k < (int) a.size(); k++) sqO[(size_t) k] = a[(size_t) k]; sqNo = n; }
inline int Engine::sqAlloc() const { int best = 0; double bv = 1e9; for (int i = 0; i < SQV; i++) { if (! sqSt[(size_t) i]) return i; const double vv = sqE[(size_t) i] * sqG[(size_t) i] - sqAge[(size_t) i] * 1e-9; if (vv < bv) { bv = vv; best = i; } } return best; }
} // namespace mg
