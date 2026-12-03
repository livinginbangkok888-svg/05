// Engine: haloBlock — granuladores, efectos del pad, capas (G-Glitch, Arp, Chops, Vocoder), delays, reverb FDN, binaural, salidas separadas y medidores. Traducción directa de la web.
#pragma once
namespace mg {
struct HaloIdx { int ot[4][11]; int bs[3][11]; };
inline const HaloIdx& haloIdx() { static const HaloIdx h = [] { HaloIdx x {}; const char* NM_[4] = { "ott", "otg", "ot2", "ot3" }; const char* K[11] = { "pow", "mix", "depth", "time", "in", "out", "gl", "gm", "gh", "up", "dn" };
    for (int j = 0; j < 4; j++) for (int k = 0; k < 11; k++) x.ot[j][k] = (j == 0 && k == 3) ? I::ottime : pidx (std::string (NM_[j]) + K[k]);
    const char* B[11] = { "on", "mix", "x", "y", "auto", "xr", "xa", "yr", "ya", "tg", "m" }; for (int j = 1; j <= 2; j++) for (int k = 0; k < 11; k++) x.bs[j][k] = pidx ("bs" + std::to_string (j) + B[k]); return x; }(); return h; }
// MIXER: faders POST (después de inserts, sends y sidechains); no cambian lo que detectan los sidechains
inline void Engine::mxPrep() { static const int MXI[11] = { I::mx_pad, I::mx_g1, I::mx_g2, I::mx_g3, I::mx_gg, I::mx_ar, I::mx_ch, I::mx_vx, I::mx_dly, I::mx_vrb, I::mx_pdl };
  static const int MXD[8] = { I::mx_d1, I::mx_d2, I::mx_d3, I::mx_d4, I::mx_d5, I::mx_d6, I::mx_d7, I::mx_d8 }; int a = 0; for (int k = 0; k < 11; k++) { mxG[k] = S[(size_t) MXI[k]]; if (mxG[k] != 1) a = 1; } mxG[11] = a; a = 0; for (int t = 0; t < 8; t++) { mxFG[t] = S[(size_t) MXD[t]]; if (mxFG[t] != 1) a = 1; } mxFGa = a; }
inline void Engine::haloBlock (float* L, float* R, int N) { mxPrep(); float** EX = hasExt ? ext : nullptr; const auto& HI = haloIdx();
  const double dt = N / sr; Gran& gr1 = g1; Gran& q = g2;
  if (P[I::spon] >= 1) { spT += dt; spSw += S[I::spspeed] * dt; const double base = pingpong (S[I::spscan] + spSw + S[I::splfo] * std::sin (TAU * S[I::splfor] * spT)); spPos0 = base; spPos1 = pingpong (base + S[I::spoff]);
    const int sd = toI32 (P[I::spdir]), smd = toI32 (P[I::spmode]); const bool inv = P[I::spinv] >= 1; const double flo = S[I::spfloor], th = S[I::spthr]; const auto& mb = mapB;
    for (int c = 0; c < 2; c++) { const int p = (int) std::min (255.0, jround ((c ? spPos1 : spPos0) * 255)); for (int b = 0; b < NB; b++) { const int qq = (int) std::min (255.0, jround (b / 63.0 * 255)), x = sd ? p : qq, y = sd ? qq : p; double g = mb[(size_t) (y * MAPN + x)] / 255.0; if (smd == 1 || smd == 2) g = g > th ? 1 : 0; if (inv) g = 1 - g; spGt[(size_t) (c * NB + b)] = (float) (flo + (1 - flo) * g); } } }
  const bool useS = P[I::gsrc] == 1 && gr1.usN > 1;
  const double gsize = clamp (S[I::gsize] * 0.001 * std::pow (2.0, md[5] * 2), 0.006, 2), gdens = std::min (120.0, S[I::gdens] * std::pow (2.0, md[6] * 2.5)), gpos = clamp (S[I::gpos] + md[4] * 0.4, 0, 1), gpit = clamp (S[I::gpitch] + md[7] * 0.5, 0, 1);
  granBlock (gr1, N, true, useS, gsize, gdens, gpos, gpit, toI32 (P[I::gset]), S[I::gjit], S[I::grev], S[I::gspray], S[I::gwidth], S[I::gshape], toI32 (P[I::gsync]), P[I::gps] >= 1);
  const int src2 = toI32 (P[I::g2src]); const bool smp2 = src2 == 2 && q.usN > 1, ready2 = src2 == 1 || src2 == 3 || smp2, run2 = P[I::g2on] >= 1 && ready2;
  Gran& g3o = g3; const int src3 = toI32 (P[I::g3src]); const bool smp3 = src3 == 2 && g3o.usN > 1, ready3 = src3 == 1 || src3 == 3 || smp3, run3 = P[I::g3on] >= 1 && ready3;
  granBlock (g3o, N, run3, smp3, clamp (S[I::g3size] * 0.001, 0.006, 2), std::min (120.0, S[I::g3dens]), clamp (S[I::g3pos], 0, 1), clamp (S[I::g3pitch], 0, 1), toI32 (P[I::g3set]), S[I::g3jit], S[I::g3rev], S[I::g3spray], S[I::g3width], S[I::g3shape], toI32 (P[I::g3sync]), P[I::g3ps] >= 1);
  granBlock (q, N, run2, smp2, clamp (S[I::g2size] * 0.001, 0.006, 2), std::min (120.0, S[I::g2dens]), clamp (S[I::g2pos], 0, 1), clamp (S[I::g2pitch], 0, 1), toI32 (P[I::g2set]), S[I::g2jit], S[I::g2rev], S[I::g2spray], S[I::g2width], S[I::g2shape], toI32 (P[I::g2sync]), P[I::g2ps] >= 1);
  const float* grL = gr1.L; const float* grR = gr1.R; const float* gr2L = q.L; const float* gr2R = q.R; const float* gr3L = g3o.L; const float* gr3R = g3o.R; auto& rbL = gr1.rbL; auto& rbR = gr1.rbR;
  const bool crush2 = (S[I::g2lfsr] < 47000 || S[I::g2lfbit] < 15.9) && S[I::g2lfmix] > 0.001; const double rate2 = std::min (1.0, S[I::g2lfsr] / sr), quant2 = std::pow (2.0, S[I::g2lfbit] - 1), g2fb = S[I::g2fb], g2mix = S[I::g2lfmix], g2lev = S[I::g2level]; const bool g2frz = P[I::g2freeze] >= 1;
  const bool crush3 = (S[I::g3lfsr] < 47000 || S[I::g3lfbit] < 15.9) && S[I::g3lfmix] > 0.001; const double rate3 = std::min (1.0, S[I::g3lfsr] / sr), quant3 = std::pow (2.0, S[I::g3lfbit] - 1), g3fb = S[I::g3fb], g3mix = S[I::g3lfmix], g3lev = S[I::g3level]; const bool g3frz = P[I::g3freeze] >= 1;
  const double stepBase = sr * 60 / bpm / 4; double pk = 0;
  if (! dhPad) dhPad = std::make_unique<DsHy> (sr, 3); DsHy& dhP = *dhPad; double* dhK = dhPK; const int dhM = dhCoef (S.data(), sr, dhK); const double dAm = dhM & 1, hAm = (dhM & 2) && P[(size_t) I::fon_hyp] >= 1 ? 1 : 0, chM = S[I::chorus], chD = 0.004 * sr * S[I::chorus];
  const double vwM = S[I::vow]; if (vwM > 0.0005) { vwP += S[I::vowr] * N / sr; if (vwP >= 1) vwP -= 1; vowCoef (S, vwP, vwC, sr); }
  const double dTarget = std::min ((double) DLN - 2048, DLYDIV[toI32 (P[I::dlydiv])] * stepBase), dfb = clamp (S[I::dlyfb] + md[8] * 0.3, 0, 1.08), dmx = S[I::dlymix], dpp = S[I::dlypp], dtone = 1 - std::exp (-TAU * std::min (12000.0, S[I::dlytone] * std::pow (2.0, md[9] * 1.5)) / sr);
  const double vsize = clamp (S[I::vsize] * std::pow (2.0, md[10] * 0.25), 0.3, 2.6); const bool frz = P[I::vfreeze] >= 1; const double vdamp = frz ? 1 : 1 - std::exp (-TAU * S[I::vdamp] / sr); const int pre = (int) std::min (16000.0, jround (S[I::predelay] * 0.001 * sr)); const double vmod = S[I::vmod] * 14;
  const double vlo = S[I::vlo], vhi = S[I::vhi]; const bool hpOn = vlo > 21, lpOn = vhi < 19900; const double ihc = 1 - std::exp (-TAU * vhi / sr), ilc = 1 - std::exp (-TAU * vlo / sr), vlc = 1 - std::exp (-TAU * S[I::vlow] / sr), vdc = S[I::vdiff], erl = S[I::erlvl], ersh = 0.5 + 1.5 * S[I::ershape], ersp = S[I::erspin], vstv = S[I::vstereo], vtl = S[I::vtail], erS = sr / 48000;
  const int nrOnB = nrOn; const double ottLo = S[I::ottlo], ottHi = S[I::otthi], otgLo = S[I::otglo], otgHi = S[I::otghi];
  const bool st1 = P[I::gsrc] == 2, st2 = src2 == 3; const double stA1 = S[I::gstr], stA2 = S[I::g2str]; const bool st3 = src3 == 3; const double stA3 = S[I::g3str]; if (st3) ps3.setN (4096 << toI32 (P[I::g3stw])); if (st1) ps.setN (4096 << toI32 (P[I::gstw])); if (st2) ps2.setN (4096 << toI32 (P[I::g2stw]));
  auto fq = [&] (VD& qv, int j, int k) { const int* X = HI.ot[j]; otP[k] += ((P[(size_t) X[0]] >= 1 ? 1 : 0) - otP[k]) * 0.004; if (otP[k] < 0.001) otP[k] = 0; qv[0] = S[(size_t) X[1]] * otP[k]; qv[1] = S[(size_t) X[2]]; qv[2] = S[(size_t) X[3]]; qv[3] = std::pow (10.0, S[(size_t) X[4]] / 20); qv[4] = std::pow (10.0, S[(size_t) X[5]] / 20); qv[5] = std::pow (10.0, S[(size_t) X[6]] / 20); qv[6] = std::pow (10.0, S[(size_t) X[7]] / 20); qv[7] = std::pow (10.0, S[(size_t) X[8]] / 20); qv[8] = P[(size_t) X[9]] >= 1 ? 1 : 0; qv[9] = P[(size_t) X[10]] >= 1 ? 1 : 0; };
  fq (qE, 0, 0); fq (qG, 1, 1); fq (qH, 2, 2); fq (qJ, 3, 3);
  auto& pRt = pRtA; for (int k = 0; k < 17; k++) pRt[(size_t) k] = EX || ordOn ? 0 : toI32 (P[(size_t) rtpIdx[k]]) & 1;
  fxPrep (N, qE.data(), ottLo, ottHi); SpecSlot& SP1 = *sps[0]; SpecSlot& SP2 = *sps[1]; SP1.block (*this, N); SP2.block (*this, N);
  xMake (N); const bool scOn = xm.scOn; const auto& scU = scUa; const auto& scD = scDa; const bool fxOn = xm.fxOn;
  int oSel[9]; { const double ov[9] = { P[I::out_p], P[I::out_g1], P[I::out_g2], P[I::out_g3], P[I::out_gg], P[I::out_ar], P[I::out_ch], P[I::out_vx], P[I::out_fx] }; for (int k = 0; k < 9; k++) { const int vv = toI32 (ov[k]); oSel[k] = vv > 0 && vv <= auxN ? vv : 0; } }
  bool routed = false; for (int k = 0; k < 9; k++) if (oSel[k] > 0) routed = true;
  for (int k = 0; k < auxN; k++) { std::fill (auxL[k].begin(), auxL[k].begin() + N, 0.f); std::fill (auxR[k].begin(), auxR[k].begin() + N, 0.f); }
  auto put = [&] (int o, double x, double y, int n) { if (o) { auxL[o - 1][(size_t) n] = (float) (auxL[o - 1][(size_t) n] + x); auxR[o - 1][(size_t) n] = (float) (auxR[o - 1][(size_t) n] + y); } else { oAcc[0] += x; oAcc[1] += y; } };
  static const int TGO[18] = { 0, 1, 2, 3, 8, -1, -1, -1, -1, -1, -1, -1, -1, -1, 4, 5, 6, 7 };
  const bool sol1 = P[I::gsolo] >= 1, sol2 = P[I::g2solo] >= 1, sol3 = P[I::g3solo] >= 1, anyS = sol1 || sol2 || sol3; const double t3 = anyS && ! sol3 ? 0 : 1, sG3D = S[I::s_g3d], sG3V = S[I::s_g3v], tP = anyS ? 0 : 1, t1 = anyS && ! sol1 ? 0 : 1, t2 = anyS && ! sol2 ? 0 : 1, sG2D = S[I::s_g2d], sG2V = S[I::s_g2v];
  for (int i = 0; i < 16; i++) { const size_t ii = (size_t) i; const double tgt = std::min ((double) FDN - 8, FLINES[i] * sr / 48000 * vsize); flen[ii] = (float) (flen[ii] + (tgt - flen[ii]) * 0.04); const double lmv = flen[ii]; l1[ii] = (float) ((lmv - (lmInit ? (double) lm[ii] : lmv)) / N); lm[ii] = (float) lmv; l0[ii] = (float) (lmv - (double) l1[ii] * N); fg[ii] = (float) (frz ? 1 : std::pow (10.0, -3 * ((double) flen[ii] + fap[ii].size()) / (S[I::vdecay] * sr))); }
  wcP += dt * 0.27; if (wcP >= 1) wcP -= 1; const double wcD = vmod * 0.9, wcA = 3 + wcD * (1 + SIN[(size_t) (toI32 (wcP * SINN) & SINM)]), wcB = 3 + wcD * (1 + SIN[(size_t) (toI32 ((wcP + 0.31) * SINN) & SINM)]);
  lmInit = 1;
  auto& BN = bin; BN[0]->target (P[I::bnon] >= 1, S[I::bnmix], S[I::bnx], S[I::bny], P[I::bnauto] >= 1, S[I::bnxr], S[I::bnxa], S[I::bnyr], S[I::bnya], N);
  for (int k = 1; k <= 2; k++) { const int* X = HI.bs[k]; BN[(size_t) k]->target (P[(size_t) X[0]] >= 1, S[(size_t) X[1]], S[(size_t) X[2]], S[(size_t) X[3]], P[(size_t) X[4]] >= 1, S[(size_t) X[5]], S[(size_t) X[6]], S[(size_t) X[7]], S[(size_t) X[8]], N); }
  std::fill (bnVS.begin(), bnVS.end(), 0); { int bnN = 0; for (int k = 1; k <= 2; k++) { const int* X = HI.bs[k]; const int tg = toI32 (P[(size_t) X[9]]); if (tg >= 5 && tg <= 13 && ! toI32 (P[(size_t) X[10]]) && (P[(size_t) X[0]] >= 1 || BN[(size_t) k]->M > 1e-4)) { bnVS[(size_t) (tg - 5)] = k; bnN |= k; } } bnNote = bnN; }
  bnMV = bnNote != 0 && P[I::bnr_p] >= 1 ? 1 : 0; BN[3]->target (bnMV != 0 && P[I::bnon] >= 1, S[I::bnmix], S[I::bnx], S[I::bny], false, 0, 0, 0, 0, N); if (bnMV != 0) { BN[3]->TX = BN[0]->TX; BN[3]->TY = BN[0]->TY; }
  const double FILLMIN = jround (sr * 1.5), dkc = 1 - std::exp (-TAU * S[I::dark] / sr), vol = S[I::master], gfb = S[I::gfb]; const bool gfr = P[I::gfreeze] >= 1;
  const double sPD = S[I::s_pd], sPV = nrOn ? 0 : S[I::s_pv], sGD = S[I::s_gd], sGV = S[I::s_gv], sDV = S[I::s_dv], lP = S[I::l_pad], lG = S[I::l_gr], lD = S[I::l_dly], lV = S[I::l_verb];
  slSetup (0); slSetup (1); SlState& sl1 = sl[0]; SlState& sl2 = sl[1];
  const int d2T = P[I::d2on] >= 1 ? 1 : 0; if (d2T && d2B.empty()) d2B.assign ((size_t) NV * D2N, 0.f); const int d2mode = toI32 (P[I::d2mode]); if (! d2B.empty() && d2mode != d2mP) { d2Clear(); d2mP = d2mode; }
  const bool d2Run = ! d2B.empty() && (d2T == 1 || d2G > 0.001); const double d2tc = 1 - std::exp (-TAU * std::min (std::min (16000.0, S[I::d2tone]), sr * 0.45) / sr), d2pp = S[I::d2pp], sPD2 = S[I::s_pd2], sGD2 = S[I::s_gd2], sG2D2 = S[I::s_g2d2], sG3D2 = S[I::s_g3d2], sD2V = S[I::s_d2v], lD2 = S[I::l_dly2]; const int d2cap = (int) d2Cap; const double d2vIn = d2cap ? d2VG * lP * mP * sPD2 : 0; double d2Gl = d2G;
  if (d2Run) d2Setup (stepBase, d2mode);
  if (! sfx) sfx.reset (new SendFx (sr)); SendFx& SX = *sfx; SX.prep (*this, stepBase);
  Arp& AR = arp; AR.block (*this, N); bool arAct = P[I::ar_on] >= 1; for (auto& vv : AR.v) if (vv.act) arAct = true; const double sARD = S[I::s_ard], sARD2 = S[I::s_ard2], sARV = S[I::s_arv];
  PShift& PSd = psd; const bool psOn = toI32 (P[I::dlypit]) != 0 || S[I::dlysm] > 0, psCas = toI32 (P[I::dlypm]) == 0; if (psOn) PSd.setup (toI32 (P[I::dlypit]), S[I::dlysm], sr, S[I::dlygs]);
  Chops& CH = chop; CH.block (*this, N); const bool chAct = (P[I::ch_on] >= 1 && CH.n > 0) || CH.any(); const double chLv = S[I::ch_lvl], sCHD = S[I::s_chd], sCHD2 = S[I::s_chd2], sCHV = S[I::s_chv];
  Vox& VX = vox; const bool vxOn = P[I::vx_on] >= 1; if (vxOn) VX.block (*this, N); const int vxSrc = toI32 (P[I::vx_src]); const bool vxKill = vxOn && P[I::vx_kill] >= 1; const double vxLv = S[I::vx_lvl], sVXD = S[I::s_vxd], sVXD2 = S[I::s_vxd2], sVXV = S[I::s_vxv];
  arrBlock (N); const auto& aG = arrG; const bool arrOn = arrAny;
  const int spLg = P[I::spr_gg] >= 1 ? 1 : 0, spLa = P[I::spr_ar] >= 1 ? 1 : 0, spLc = P[I::spr_ch] >= 1 ? 1 : 0, spLv = P[I::spr_vx] >= 1 ? 1 : 0, spLn = spLg + spLa + spLc + spLv; auto& LX1 = spLX1; auto& LX2 = spLX2; auto& LY1 = spLY1; auto& LY2 = spLY2;
  VStr& VS = vst; const bool vsOn = P[I::vs_on] >= 1; if (vsOn) VS.block (P, S); else { vsFL = 0; vsFR = 0; } const int vsSrc = toI32 (P[I::vs_src]); const double vsMix = S[I::vs_mix], vsFb = S[I::vs_fb];
  GGlitch& GG = gg; GG.block (*this, N); GG.scan(); const bool ggAct = P[I::gg_on] >= 1 || GG.nAct + GG.pAct > 0; const double ggGo = S[I::gg_out] * GGMK, ggGm = S[I::gg_gmix] * (toI32 (P[I::solo]) == 10 ? 0 : 1), ggXm = S[I::gg_xmix] * (toI32 (P[I::solo]) == 9 ? 0 : 1), sGGD = S[I::s_ggd], sGGD2 = S[I::s_ggd2], sGGV = S[I::s_ggv], sGXV = S[I::s_gxv];
  const bool gcr = (S[I::glfsr] < 47000 || S[I::glfbit] < 15.9) && S[I::glfmix] > 0.001; const double gsrr = std::min (1.0, S[I::glfsr] / sr), gqz = std::pow (2.0, S[I::glfbit] - 1), gmix = S[I::glfmix];
  const double blurV = S[I::blur], blurM = std::min (1.0, blurV * 1.25), blFb = 0.45 + 0.53 * blurV, blIn = std::sqrt (1 - blFb * blFb), blDamp = 1 - std::exp (-TAU * (9000 - 5500 * blurV) / sr), lfmix = S[I::lfmix];
  const double lcA = 1 - std::exp (-TAU * S[I::lowcut] / sr), hiss = S[I::hiss] * 0.12; const bool crush = S[I::lfsr] < 47000 || S[I::lfbit] < 15.9; const double srr = std::min (1.0, S[I::lfsr] / sr), qz = std::pow (2.0, S[I::lfbit] - 1);
  const double gT = P[I::gron] >= 1 ? 1 : 0, dT = P[I::dlyon] >= 1 ? 1 : 0, vT = P[I::vrbon] >= 1 ? 1 : 0, dkS = 1 / (0.012 * sr), upS = 1 / (0.04 * sr); double duckL = duck, wetL = wet, gGl = gG, dGl = dG, vGl = vG; const bool vRun = vT == 1 || vGl > 1e-30 || vClr == 0;
  int cwL = cw; double cpL = cp; int w = gr1.w, dwL = dw; double dcurL = dcur; int pwL = pw, fwL = fw; double pf = pfol; const double cinc = 0.31 / sr;
  const double spK = (0.4 + S[I::spdrv]) / 1.4, spK1 = 0.4 + S[I::spdrv], spQn = std::max (0.7, S[I::spq]); const int spOn = P[I::spon] >= 1 ? 1 : 0; const double spMix = S[I::spmix], spGain = S[I::spgain]; const int spMode = toI32 (P[I::spmode]); const double spGl = 1 - std::exp (-dt / (spMode == 2 ? 0.012 : std::max (0.005, S[I::spglide])));
  if (spQn != spQ) { spQ = spQn; for (int b = 0; b < NB; b++) { const double f = std::min (sr * 0.45, 20 * std::pow (1000.0, b / 63.0)), w0 = TAU * f / sr, al = std::sin (w0) / (2 * spQn), a0 = 1 + al; spB0[(size_t) b] = (float) (al / a0); spA1[(size_t) b] = (float) (-2 * std::cos (w0) / a0); spA2[(size_t) b] = (float) ((1 - al) / a0); } }
  auto& spGc = spGs; bool spMv = false; for (int b = 0; b < 128; b++) { const float d_ = (float) (((double) spGt[(size_t) b] - spGc[(size_t) b]) * spGl / N); spGd[(size_t) b] = d_; if (d_ != 0) spMv = true; }
  double spN0 = 1, spN1 = 1; if (spMode == 3) { double e0 = 0.25, e1 = 0.25; for (int b = 0; b < NB; b++) { spInc[(size_t) b] = (float) std::min (0.45, 20 * std::pow (1000.0, b / 63.0) / sr); const double w0 = (double) spGc[(size_t) b] * spW[(size_t) b], w1_ = (double) spGc[(size_t) (NB + b)] * spW[(size_t) b]; e0 += w0 * w0 * 0.5; e1 += w1_ * w1_ * 0.5; } spN0 = 1 / std::sqrt (e0); spN1 = 1 / std::sqrt (e1); }
  const double spOnA = spOn ? 0.0015 : 0.004; auto& X1 = spX1; auto& X2 = spX2; auto& Y1 = spY1; auto& Y2 = spY2;
  const bool spRP = P[I::spr_p] >= 1; const int spR1 = P[I::spr_g1] >= 1 ? 1 : 0, spR2 = P[I::spr_g2] >= 1 ? 1 : 0, spR3 = P[I::spr_g3] >= 1 ? 1 : 0, spRn = spR1 + spR2 + spR3; auto& GX1 = spGX1; auto& GX2 = spGX2; auto& GY1 = spGY1; auto& GY2 = spGY2;
  const int bR[9] = { P[I::bnr_p] >= 1 ? 1 : 0, P[I::bnr_g1] >= 1 ? 1 : 0, P[I::bnr_g2] >= 1 ? 1 : 0, P[I::bnr_g3] >= 1 ? 1 : 0, P[I::bnr_fx] >= 1 ? 1 : 0, P[I::bnr_gg] >= 1 ? 1 : 0, P[I::bnr_ar] >= 1 ? 1 : 0, P[I::bnr_ch] >= 1 ? 1 : 0, P[I::bnr_vx] >= 1 ? 1 : 0 };
  int bRm[9]; for (int k = 0; k < 9; k++) bRm[k] = bR[k]; const int bsMk[3] = { 0, toI32 (P[I::bs1m]) & 511, toI32 (P[I::bs2m]) & 511 };
  { static const int BO[9] = { 0, 1, 2, 3, 8, 4, 5, 6, 7 }; if (routed) for (int k = 0; k < 9; k++) if (oSel[BO[k]]) bRm[k] = 0; for (int j = 1; j <= 2; j++) for (int k = 0; k < 9; k++) bsM[j][(size_t) k] = ((bsMk[j] >> k) & 1) && ! (routed && oSel[BO[k]]) ? 1 : 0; }
  padF.configure (P[I::pfOn], P[I::pfType], P[I::pfSlope], S[I::pfCut] * std::pow (2.0, md[0] * 2), S[I::pfRes], S[I::pfDrive], S[I::pfMix]); padFN.configure (P[I::pfOn], P[I::pfType], P[I::pfSlope], S[I::pfCut] * std::pow (2.0, md[0] * 2), S[I::pfRes], S[I::pfDrive], S[I::pfMix]);
  grF.configure (P[I::gfOn], P[I::gfType], P[I::gfSlope], S[I::gfCut], S[I::gfRes], S[I::gfDrive], S[I::gfMix]); grF2.configure (P[I::gfOn], P[I::gfType], P[I::gfSlope], S[I::gfCut], S[I::gfRes], S[I::gfDrive], S[I::gfMix]); grF3.configure (P[I::gfOn], P[I::gfType], P[I::gfSlope], S[I::gfCut], S[I::gfRes], S[I::gfDrive], S[I::gfMix]);
  const double wLo = S[I::swlo], wMid = S[I::swmid], wHi = S[I::swhi], wPh = S[I::swph], wAL = 1 - std::exp (-TAU * 160 / sr), wAH = 1 - std::exp (-TAU * 2400 / sr); const bool wOn = std::abs (wLo - 1) + std::abs (wMid - 1) + std::abs (wHi - 1) + std::abs (wPh) > 0.001;
  const bool g2live = src2 == 1 || src2 == 3; const double g2T = run2 ? 1 : 0; const bool g3live = src3 == 1 || src3 == 3; const double g3T = run3 ? 1 : 0;
  double pkR = 0, sqL_ = 0, sqR_ = 0; const int scKk = dsOn ? dsScK : -1; const double* XGA = xgA;
  auto& RK = rk; const auto& FR = fR;
  auto rkRun = [&] (int k, double& a, double& b, int fk) { FxRack& rq = *RK[(size_t) k]; rq.iL = a; rq.iR = b; rq.run (*this, fxM[(size_t) fk], *FR[k]); a = rq.oL; b = rq.oR; };
  for (int n = 0; n < N; n++) {
    xStep (n); sbG[(size_t) n] = xg[12];
    double pl = EX ? EX[0][n] : padL[(size_t) n], pr = EX ? EX[1][n] : padR[(size_t) n]; if (dAm > 0 && pRt[5]) { dhP.tick (dhK, pl, pr, 1); pl = dhP.oL; pr = dhP.oR; } if (hAm > 0 && pRt[14]) { dhP.tickH (dhK, pl, pr, 1); pl = dhP.oL; pr = dhP.oR; }
    chL[(size_t) cwL] = (float) pl; chR[(size_t) cwL] = (float) pr; cpL += cinc; if (cpL >= 1) cpL -= 1;
    if (chM > 0.0005 && pRt[6]) { const double da = 0.011 * sr + chD * SIN[(size_t) (toI32 (cpL * SINN) & SINM)], db = 0.013 * sr + chD * SIN[(size_t) (toI32 (frac (cpL + 0.27) * SINN) & SINM)], ra = cwL - da + 4096, rb = cwL - db + 4096; const int ia = toI32 (ra), ib = toI32 (rb);
      const double ca = chL[(size_t) (ia & 4095)] + ((double) chL[(size_t) ((ia + 1) & 4095)] - chL[(size_t) (ia & 4095)]) * (ra - ia), cb = chR[(size_t) (ib & 4095)] + ((double) chR[(size_t) ((ib + 1) & 4095)] - chR[(size_t) (ib & 4095)]) * (rb - ib); pl += (cb - pl * 0.3) * chM * 0.7; pr += (ca - pr * 0.3) * chM * 0.7; }
    if (vwM > 0.0005 && pRt[7]) { const auto& C = vwC; auto& Z = vwZ; const double kn = 1.1 / std::sqrt (S[I::vowq]); double yl = 0, yr = 0;
      for (int b = 0; b < 3; b++) for (int c = 0; c < 2; c++) { const size_t o = (size_t) (c * 9 + b * 3), z = (size_t) (c * 6 + b * 2); const double x = c ? pr : pl, v3 = x - Z[z + 1], v1 = C[o] * Z[z] + C[o + 1] * v3, v2 = Z[z + 1] + C[o + 1] * Z[z] + C[o + 2] * v3; Z[z] = 2 * v1 - Z[z]; Z[z + 1] = 2 * v2 - Z[z + 1]; if (c) yr += v1 * VOWG[b]; else yl += v1 * VOWG[b]; }
      pl += (yl * kn - pl) * vwM; pr += (yr * kn - pr) * vwM; }
    cwL = (cwL + 1) & 4095;
    spA += (spOn - spA) * spOnA; int spFz = 0;
    if (spA > 0.0005 && spRP) { const double am = spA * spMix;
      if (spMode == 3) { for (int c = 0; c < 2; c++) { double sum = 0; const int o = c * NB; for (int b = 0; b < NB; b++) { const size_t i_ = (size_t) (o + b); double ph = (double) spPh[i_] + spInc[(size_t) b]; if (ph >= 1) ph -= 1; spPh[i_] = (float) ph; sum += SIN[(size_t) (toI32 (ph * SINN) & SINM)] * (double) spGc[i_] * spW[(size_t) b]; }
          const double wt_ = std::tanh (sum * (c ? spN1 : spN0) * 0.07 * spGain * spK) * am; if (c) pr = pr * (1 - am) + wt_; else pl = pl * (1 - am) + wt_; } }
      else for (int c = 0; c < 2; c++) { const double xin = c ? pr : pl; const int o = c * NB; double sum = 0;
        const double x2_ = X2[(size_t) o], d_ = xin - x2_; if (spMv) { for (int b = 0; b < NB; b++) { const size_t i_ = (size_t) (o + b); const double y1 = Y1[i_], y = spB0[(size_t) b] * d_ - spA1[(size_t) b] * y1 - spA2[(size_t) b] * Y2[i_]; Y2[i_] = (float) y1; Y1[i_] = (float) y; const float g_ = spGc[i_]; sum += y * g_; spGc[i_] = g_ + spGd[i_]; } spFz = 1; } else for (int b = 0; b < NB; b++) { const size_t i_ = (size_t) (o + b); const double y1 = Y1[i_], y = spB0[(size_t) b] * d_ - spA1[(size_t) b] * y1 - spA2[(size_t) b] * Y2[i_]; Y2[i_] = (float) y1; Y1[i_] = (float) y; sum += y * spGc[i_]; } X2[(size_t) o] = X1[(size_t) o]; X1[(size_t) o] = (float) xin;
        const double wt_ = std::tanh (sum * spGain * spK1) * am; if (c) pr = pr * (1 - am) + wt_; else pl = pl * (1 - am) + wt_; } }
    if (spMv && ! spFz) for (int b = 0; b < 128; b++) spGc[(size_t) b] += spGd[(size_t) b]; spFz = 0;
    if (wOn && pRt[4]) { const double m = (pl + pr) * 0.5, sd = (pl - pr) * 0.5; w1[0] += wAL * (m - w1[0]); w1[1] += wAL * (sd - w1[1]); w2[0] += wAH * (m - w2[0]); w2[1] += wAH * (sd - w2[1]);
      const double mL = w1[0], sL = w1[1], mH = m - w2[0], sH = sd - w2[1], mM = m - mL - mH, sM = sd - sL - sH; pl = mL + sL * wLo + mM + sM * wMid + mH + sH * wHi; const double rm = mM - sM * wMid; pr = mL - sL * wLo + rm * (1 - 2 * wPh) + mH - sH * wHi; }
    if (blurM > 0.002 && pRt[8]) { for (int c = 0; c < 2; c++) { auto& buf = blB[c]; const double x0 = c ? pr : pl; const int bi = blI[(size_t) c]; const double yd = buf[(size_t) ((bi - (c ? 4211 : 4093)) & 8191)]; blLp[(size_t) c] = (float) (blLp[(size_t) c] + blDamp * (yd - blLp[(size_t) c])); double y = x0 * blIn + blFb * blLp[(size_t) c];
        for (int k = 0; k < 4; k++) { auto& a = blA[(size_t) (c * 4 + k)]; const int ai = blAI[(size_t) (c * 4 + k)]; const double d = a[(size_t) ai], yy = d - 0.62 * y; a[(size_t) ai] = (float) (y + 0.62 * yy); blAI[(size_t) (c * 4 + k)] = ai + 1 >= (int) a.size() ? 0 : ai + 1; y = yy; }
        buf[(size_t) bi] = (float) y; blI[(size_t) c] = (bi + 1) & 8191; const double o = x0 * (1 - blurM) + y * blurM * 1.1; if (c) pr = o; else pl = o; } }
    if (pRt[9]) { lcL += lcA * (pl - lcL); lcR += lcA * (pr - lcR); pl -= lcL; pr -= lcR; }
    if (hiss > 0 && pRt[10]) { hn += 0.3 * ((nz.next() * 2 - 1) - hn); pl += hn * hiss; pr += hn * hiss * 0.9; }
    if (crush && pRt[11]) { hold += srr; if (hold >= 1) { hold -= 1; hL = jround (pl * qz) / qz; hR = jround (pr * qz) / qz; } pl = pl + (hL - pl) * lfmix; pr = pr + (hR - pr) * lfmix; }
    const double feedL = pl, feedR = pr;
    double ggl = 0, ggr = 0, ggxl = 0, ggxr = 0, gdvl = 0, gdvr = 0, gddl = 0, gddr = 0; if (ggAct) { GG.step (feedL, feedR); const double go = ggGo * wetL; ggl = GG.gL * ggGm * go; ggr = GG.gR * ggGm * go; ggxl = GG.xL * ggXm * go; ggxr = GG.xR * ggXm * go; gdvl = GG.dvL * ggXm * go; gdvr = GG.dvR * ggXm * go; gddl = GG.ddL * ggXm * go; gddr = GG.ddR * ggXm * go; }
    double arl = 0, arr = 0; if (arAct) { AR.step (*this); arl = AR.oL * wetL; arr = AR.oR * wetL; }
    double chl = 0, chr = 0; if (chAct) { CH.step(); chl = CH.oL * chLv * wetL; chr = CH.oR * chLv * wetL; }
    if (EX) { ggl = EX[8][n]; ggr = EX[9][n]; ggxl = 0; ggxr = 0; arl = EX[10][n]; arr = EX[11][n]; chl = EX[12][n]; chr = EX[13][n]; }
    if (fxM[4] || RK[4]->busy()) { rkRun (4, ggl, ggr, 4); rkRun (8, ggxl, ggxr, 4); }
    if (fxM[5] || RK[5]->busy()) rkRun (5, arl, arr, 5);
    if (fxM[6] || RK[6]->busy()) rkRun (6, chl, chr, 6);
    if (arrOn) { const double ga1 = aG[1], ga2 = aG[2], ga3 = aG[3]; ggl *= ga1; ggr *= ga1; ggxl *= ga1; ggxr *= ga1; arl *= ga2; arr *= ga2; chl *= ga3; chr *= ga3; }
    if (scOn) { if (scU[4]) { const double k = scD[4]; ggl *= k; ggr *= k; ggxl *= k; ggxr *= k; } if (scU[5]) { const double k = scD[5]; arl *= k; arr *= k; } if (scU[6]) { const double k = scD[6]; chl *= k; chr *= k; } }
    double vxl = 0, vxr = 0; if (vxOn) { const double m = vxSrc == 0 ? (feedL + feedR) * 0.5 : vxSrc == 1 ? (chl + chr) * 0.5 : vxSrc == 2 ? (arl + arr) * 0.5 : vxSrc == 3 ? (ggl + ggxl + ggr + ggxr) * 0.5 : (feedL + feedR + chl + chr + arl + arr + ggl + ggxl + ggr + ggxr) * 0.5;
      VX.step (m); vxl = VX.oL * vxLv * wetL; vxr = VX.oR * vxLv * wetL; if (vxKill) { if (vxSrc == 0) { pl = 0; pr = 0; } else if (vxSrc == 1) { chl = 0; chr = 0; } else if (vxSrc == 2) { arl = 0; arr = 0; } else if (vxSrc == 3) { ggl = 0; ggr = 0; ggxl = 0; ggxr = 0; } } if (arrOn) { vxl *= aG[4]; vxr *= aG[4]; } }
    if (EX) { vxl = EX[14][n]; vxr = EX[15][n]; }
    if (fxM[7] || RK[7]->busy()) rkRun (7, vxl, vxr, 7); if (scOn && scU[7]) { const double k = scD[7]; vxl *= k; vxr *= k; }
    if (spLn && spA > 0.0005 && spMode != 3) { const double am = spA * spMix, sh = 1.0 / spLn;
      for (int c = 0; c < 2; c++) { const double xin = c ? (ggr + ggxr) * spLg + arr * spLa + chr * spLc + vxr * spLv : (ggl + ggxl) * spLg + arl * spLa + chl * spLc + vxl * spLv; const int o = c * NB; double sum = 0;
        for (int b = 0; b < NB; b++) { const size_t i_ = (size_t) (o + b); const double y = spB0[(size_t) b] * (xin - LX2[i_]) - spA1[(size_t) b] * LY1[i_] - spA2[(size_t) b] * LY2[i_]; LX2[i_] = LX1[i_]; LX1[i_] = (float) xin; LY2[i_] = LY1[i_]; LY1[i_] = (float) y; sum += y * spGc[i_]; }
        const double wt_ = std::tanh (sum * spGain * spK1) * am * sh, im = 1 - am;
        if (c) { if (spLg) { ggr = ggr * im + wt_; ggxr *= im; } if (spLa) arr = arr * im + wt_; if (spLc) chr = chr * im + wt_; if (spLv) vxr = vxr * im + wt_; }
        else { if (spLg) { ggl = ggl * im + wt_; ggxl *= im; } if (spLa) arl = arl * im + wt_; if (spLc) chl = chl * im + wt_; if (spLv) vxl = vxl * im + wt_; } } }
    if (! EX) { mP += (tP - mP) * 0.004; padF.run (pl, pr); pl = padF.oL * lP * mP; pr = padF.oR * lP * mP; }
    if (qE[0] > 0.001 && pRt[13]) { if ((n & 31) == 0) ott.setF (ottLo, ottHi); ott.process (pl, pr, qE); pl = ott.oL; pr = ott.oR; }
    if (fxM[0] || RK[0]->busy()) rkRun (0, pl, pr, 0); if (scOn && scU[0]) { const double k = scD[0]; pl *= k; pr *= k; }
    if (duckL == 1) { wetL -= dkS; if (wetL <= 0) { wetL = 0; clearWet (15); if (killPend) clearExtra(); duckL = 2; } } else if (duckL == 2) { wetL += upS; if (wetL >= 1) { wetL = 1; duckL = 0; } }
    gGl += (gT - gGl) * 0.004; dGl += (dT - dGl) * 0.004; vGl += (vT - vGl) * 0.004;
    const double gl0 = grL[n] * gGl * wetL, gr0 = grR[n] * gGl * wetL; double gl = gl0, gr = gr0;
    q.gain += (g2T - q.gain) * 0.004; double g2l = gr2L[n] * q.gain * wetL, g2r = gr2R[n] * q.gain * wetL;
    if (g2live && (! g2frz || toI32 (q.fill) < FILLMIN)) { double i2L = feedL, i2R = feedR; if (st2) { ps2.step (feedL, feedR, stA2, g2frz); i2L = ps2.oL * 2; i2R = ps2.oR * 2; } q.rbL[(size_t) q.w] = (float) (i2L + g2fb * g2l); q.rbR[(size_t) q.w] = (float) (i2R + g2fb * g2r); q.w = (q.w + 1) & RM; q.fill = toI32 (q.fill) + 1; }
    g3o.gain += (g3T - g3o.gain) * 0.004; double g3l = gr3L[n] * g3o.gain * wetL, g3r = gr3R[n] * g3o.gain * wetL;
    if (g3live && (! g3frz || toI32 (g3o.fill) < FILLMIN)) { double i3L = feedL, i3R = feedR; if (st3) { ps3.step (feedL, feedR, stA3, g3frz); i3L = ps3.oL * 2; i3R = ps3.oR * 2; } g3o.rbL[(size_t) g3o.w] = (float) (i3L + g3fb * g3l); g3o.rbR[(size_t) g3o.w] = (float) (i3R + g3fb * g3r); g3o.w = (g3o.w + 1) & RM; g3o.fill = toI32 (g3o.fill) + 1; }
    if (crush3) { g3o.hold += rate3; if (g3o.hold >= 1) { g3o.hold -= 1; g3o.hL = jround (g3l * quant3) / quant3; g3o.hR = jround (g3r * quant3) / quant3; } g3l += (g3o.hL - g3l) * g3mix; g3r += (g3o.hR - g3r) * g3mix; }
    if (crush2) { q.hold += rate2; if (q.hold >= 1) { q.hold -= 1; q.hL = jround (g2l * quant2) / quant2; q.hR = jround (g2r * quant2) / quant2; } g2l += (q.hL - g2l) * g2mix; g2r += (q.hR - g2r) * g2mix; }
    if (! gfr || toI32 (gr1.fill) < FILLMIN) { double i1L = feedL, i1R = feedR; if (st1) { ps.step (feedL, feedR, stA1, gfr); i1L = ps.oL * 2; i1R = ps.oR * 2; } rbL[(size_t) w] = (float) (i1L + gfb * gl0); rbR[(size_t) w] = (float) (i1R + gfb * gr0); w = (w + 1) & RM; gr1.fill = toI32 (gr1.fill) + 1; }
    if (gcr) { gHc += gsrr; if (gHc >= 1) { gHc -= 1; gH0 = jround (gl0 * gqz) / gqz; gH1 = jround (gr0 * gqz) / gqz; } gl = gl0 + (gH0 - gl0) * gmix; gr = gr0 + (gH1 - gr0) * gmix; }
    m1 += (t1 - m1) * 0.004; m2 += (t2 - m2) * 0.004; m3 += (t3 - m3) * 0.004; double a3 = g3l * g3lev * m3, b3 = g3r * g3lev * m3; double a1 = gl * lG * m1, b1 = gr * lG * m1, a2 = g2l * g2lev * m2, b2 = g2r * g2lev * m2;
    grF.run (a1, b1); a1 = grF.oL; b1 = grF.oR; grF2.run (a2, b2); a2 = grF2.oL; b2 = grF2.oR; grF3.run (a3, b3); a3 = grF3.oL; b3 = grF3.oR;
    if (qG[0] > 0.001) { if ((n & 31) == 0) ottG.setF (otgLo, otgHi); ottG.process (a1, b1, qG); a1 = ottG.oL; b1 = ottG.oR; }
    if (qH[0] > 0.001) { if ((n & 31) == 0) ottH.setF (88, 2500); ottH.process (a2, b2, qH); a2 = ottH.oL; b2 = ottH.oR; }
    if (qJ[0] > 0.001) { if ((n & 31) == 0) ottJ.setF (88, 2500); ottJ.process (a3, b3, qJ); a3 = ottJ.oL; b3 = ottJ.oR; }
    if (arrOn && aG[0] != 1) { const double g0 = aG[0]; a1 *= g0; b1 *= g0; a2 *= g0; b2 *= g0; a3 *= g0; b3 *= g0; }
    if (EX) { a1 = EX[2][n]; b1 = EX[3][n]; a2 = EX[4][n]; b2 = EX[5][n]; a3 = EX[6][n]; b3 = EX[7][n]; }
    if (fxM[1] || RK[1]->busy()) rkRun (1, a1, b1, 1); if (fxM[2] || RK[2]->busy()) rkRun (2, a2, b2, 2); if (fxM[3] || RK[3]->busy()) rkRun (3, a3, b3, 3);
    if (scOn) { if (scU[1]) { const double k = scD[1]; a1 *= k; b1 *= k; } if (scU[2]) { const double k = scD[2]; a2 *= k; b2 *= k; } if (scU[3]) { const double k = scD[3]; a3 *= k; b3 *= k; } }
    if (spRn && spA > 0.0005 && spMode != 3) { const double am = spA * spMix, sh = 1.0 / spRn;
      for (int c = 0; c < 2; c++) { const double xin = c ? b1 * spR1 + b2 * spR2 + b3 * spR3 : a1 * spR1 + a2 * spR2 + a3 * spR3; const int o = c * NB; double sum = 0;
        for (int b = 0; b < NB; b++) { const size_t i_ = (size_t) (o + b); const double y = spB0[(size_t) b] * (xin - GX2[i_]) - spA1[(size_t) b] * GY1[i_] - spA2[(size_t) b] * GY2[i_]; GX2[i_] = GX1[i_]; GX1[i_] = (float) xin; GY2[i_] = GY1[i_]; GY1[i_] = (float) y; sum += y * spGc[i_]; }
        const double wt_ = std::tanh (sum * spGain * spK1) * am * sh; if (c) { if (spR1) b1 = b1 * (1 - am) + wt_; if (spR2) b2 = b2 * (1 - am) + wt_; if (spR3) b3 = b3 * (1 - am) + wt_; } else { if (spR1) a1 = a1 * (1 - am) + wt_; if (spR2) a2 = a2 * (1 - am) + wt_; if (spR3) a3 = a3 * (1 - am) + wt_; } } }
    for (int q_ = 0; q_ < 2; q_++) { SpecSlot& SPq = q_ ? SP2 : SP1; if (! SPq.act) continue; const int mk = SPq.m;
      const double xL = ((mk & 1) ? pl : 0) + ((mk & 2) ? a1 : 0) + ((mk & 4) ? a2 : 0) + ((mk & 8) ? a3 : 0) + ((mk & 16) ? ggl + ggxl : 0) + ((mk & 32) ? arl : 0) + ((mk & 64) ? chl : 0) + ((mk & 128) ? vxl : 0), xR = ((mk & 1) ? pr : 0) + ((mk & 2) ? b1 : 0) + ((mk & 4) ? b2 : 0) + ((mk & 8) ? b3 : 0) + ((mk & 16) ? ggr + ggxr : 0) + ((mk & 32) ? arr : 0) + ((mk & 64) ? chr : 0) + ((mk & 128) ? vxr : 0);
      if (SPq.run (xL, xR)) { const double im = SPq.im, wl = SPq.wL, wr = SPq.wR; if (mk & 1) { pl = pl * im + wl; pr = pr * im + wr; } if (mk & 2) { a1 = a1 * im + wl; b1 = b1 * im + wr; } if (mk & 4) { a2 = a2 * im + wl; b2 = b2 * im + wr; } if (mk & 8) { a3 = a3 * im + wl; b3 = b3 * im + wr; }
        if (mk & 16) { ggl = ggl * im + wl; ggr = ggr * im + wr; ggxl *= im; ggxr *= im; } if (mk & 32) { arl = arl * im + wl; arr = arr * im + wr; } if (mk & 64) { chl = chl * im + wl; chr = chr * im + wr; } if (mk & 128) { vxl = vxl * im + wl; vxr = vxr * im + wr; } } }
    gl = a1 + a2 + a3; gr = b1 + b2 + b3;
    const double ap_ = gl < 0 ? -gl : gl; pf = ap_ > pf ? ap_ : pf * 0.9997;
    dcurL += (dTarget - dcurL) * 0.00004;
    const double rp = dwL - dcurL + DLN; const int ri = toI32 (rp); const double rf = rp - ri;
    double dl = dbL[(size_t) (ri & DLM)] + ((double) dbL[(size_t) ((ri + 1) & DLM)] - dbL[(size_t) (ri & DLM)]) * rf, dr = dbR[(size_t) (ri & DLM)] + ((double) dbR[(size_t) ((ri + 1) & DLM)] - dbR[(size_t) (ri & DLM)]) * rf;
    dlpL += dtone * (dl - dlpL); dlpR += dtone * (dr - dlpR); dhpL += 0.012 * (dlpL - dhpL); dhpR += 0.012 * (dlpR - dhpR);
    dl = (dlpL - dhpL) * dGl * wetL; dr = (dlpR - dhpR) * dGl * wetL; double dlF = dl, drF = dr; if (psOn) { PSd.run (dl, dr); dl = PSd.oL; dr = PSd.oR; if (psCas) { dlF = dl; drF = dr; } } dl *= dmx; dr *= dmx;
    { slStep (sl1); const double sg1 = sl1.g, inL = (pl * sPD + a1 * sGD + a2 * sG2D + a3 * sG3D + (ggl + ggxl) * sGGD + gddl + arl * sARD + chl * sCHD + vxl * sVXD) * sg1, inR = (pr * sPD + b1 * sGD + b2 * sG2D + b3 * sG3D + (ggr + ggxr) * sGGD + gddr + arr * sARD + chr * sCHD + vxr * sVXD) * sg1, mi = (inL + inR) * 0.5; dbL[(size_t) dwL] = (float) ((inL * (1 - dpp) + mi * dpp + std::tanh (drF * dfb)) * dT); dbR[(size_t) dwL] = (float) ((inR * (1 - dpp) + std::tanh (dlF * dfb)) * dT); } dwL = (dwL + 1) & DLM;
    double d2l = 0, d2r = 0; { slStep (sl2); const double sg2 = sl2.g; if (d2Run) { d2Gl += (d2T - d2Gl) * 0.004; const double ps_ = d2cap ? 0 : sPD2, inL = (pl * ps_ + a1 * sGD2 + a2 * sG2D2 + a3 * sG3D2 + (ggl + ggxl) * sGGD2 + arl * sARD2 + chl * sCHD2 + vxl * sVXD2) * sg2, inR = (pr * ps_ + b1 * sGD2 + b2 * sG2D2 + b3 * sG3D2 + (ggr + ggxr) * sGGD2 + arr * sARD2 + chr * sCHD2 + vxr * sVXD2) * sg2;
        if (d2mode == 0) d2Mb (inL, inR, d2tc, d2pp, d2T); else d2Ch ((inL + inR) * 0.5, n, d2tc, d2T, d2vIn * sg2);
        d2l = d2oL * d2Gl * wetL; d2r = d2oR * d2Gl * wetL; } }
    { double* z = SX.lay; z[0] = pl; z[1] = pr; z[2] = a1; z[3] = b1; z[4] = a2; z[5] = b2; z[6] = a3; z[7] = b3; z[8] = ggl + ggxl; z[9] = ggr + ggxr; z[10] = arl; z[11] = arr; z[12] = chl; z[13] = chr; z[14] = vxl; z[15] = vxr; SX.step(); }
    { double nL = 0, nR = 0; if (nrOnB) { padFN.run (nrBL[(size_t) n], nrBR[(size_t) n]); nL = padFN.oL * mP; nR = padFN.oR * mP; }
      double iL = pl * sPV + a1 * sGV + a2 * sG2V + a3 * sG3V + dl * sDV + d2l * sD2V + ggl * sGGV + ggxl * sGXV + gdvl + SX.vL + arl * sARV + chl * sCHV + vxl * sVXV + vsFL + nL, iR = pr * sPV + b1 * sGV + b2 * sG2V + b3 * sG3V + dr * sDV + d2r * sD2V + ggr * sGGV + ggxr * sGXV + gdvr + SX.vR + arr * sARV + chr * sCHV + vxr * sVXV + vsFR + nR;
      if (lpOn) { ilL += ihc * (iL - ilL); ilR += ihc * (iR - ilR); iL = ilL; iR = ilR; }
      if (hpOn) { ihL += ilc * (iL - ihL); ihR += ilc * (iR - ihR); iL -= ihL; iR -= ihR; }
      pdL[(size_t) pwL] = (float) iL; pdR[(size_t) pwL] = (float) iR; }
    double xl = frz ? 0 : (double) pdL[(size_t) ((pwL - pre) & 16383)], xr = frz ? 0 : (double) pdR[(size_t) ((pwL - pre) & 16383)]; pwL = (pwL + 1) & 16383;
    const double vw = vGl * wetL; double vl = 0, vr = 0; if (vRun) {
      for (int i = 0; i < 4; i++) { { auto& a = apB[(size_t) i]; const int ai = apI[(size_t) i]; const double d = a[(size_t) ai], y = d - vdc * xl; a[(size_t) ai] = (float) (xl + vdc * y); apI[(size_t) i] = ai + 1 >= (int) a.size() ? 0 : ai + 1; xl = y; } { auto& a = apB[(size_t) (4 + i)]; const int ai = apI[(size_t) (4 + i)]; const double d = a[(size_t) ai], y = d - vdc * xr; a[(size_t) ai] = (float) (xr + vdc * y); apI[(size_t) (4 + i)] = ai + 1 >= (int) a.size() ? 0 : ai + 1; xr = y; } }
      for (int i = 0; i < 16; i++) { const size_t ii = (size_t) i; const double rp2 = fwL - ((double) l0[ii] + (double) l1[ii] * n) + FDN; const int i0 = toI32 (rp2); const auto& b = fb[ii]; const double s0 = b[(size_t) (i0 & FDM)] + ((double) b[(size_t) ((i0 + 1) & FDM)] - b[(size_t) (i0 & FDM)]) * (rp2 - i0); auto& A = fap[ii]; const int ai = fapI[ii]; const double ad = A[(size_t) ai], s = ad - 0.5 * s0; A[(size_t) ai] = (float) (s0 + 0.5 * s); fapI[ii] = ai + 1 >= (int) A.size() ? 0 : ai + 1; flp[ii] = (float) (flp[ii] + vdamp * (s - flp[ii])); if (! frz) fhp[ii] = (float) (fhp[ii] + vlc * ((double) flp[ii] - fhp[ii])); fs[ii] = (float) ((double) flp[ii] - (frz ? 0 : (double) fhp[ii])); }
      vl = ((double) fs[0] - fs[2] + fs[4] - fs[6] + fs[8] - fs[10] + fs[12] - fs[14]) * 0.26 * vw; vr = ((double) fs[1] - fs[3] + fs[5] - fs[7] + fs[9] - fs[11] + fs[13] - fs[15]) * 0.26 * vw; if (vT == 0) { xl = 0; xr = 0; }
      { const int wi = wcI; wcL[(size_t) wi] = (float) vl; wcR[(size_t) wi] = (float) vr; double qq = wi - wcA + 128; int q0 = toI32 (qq); double f = qq - q0; vl = wcL[(size_t) (q0 & 127)] + ((double) wcL[(size_t) ((q0 + 1) & 127)] - wcL[(size_t) (q0 & 127)]) * f; qq = wi - wcB + 128; q0 = toI32 (qq); f = qq - q0; vr = wcR[(size_t) (q0 & 127)] + ((double) wcR[(size_t) ((q0 + 1) & 127)] - wcR[(size_t) (q0 & 127)]) * f; wcI = (wi + 1) & 127; }
      { const double M = (vl + vr) * 0.5, Sd = (vl - vr) * 0.5 * vstv; vl = (M + Sd) * vtl; vr = (M - Sd) * vtl;
        if (erl > 0.001 && ! frz) { erp += 0.4 / sr; if (erp >= 1) erp -= 1; double eL = 0, eR = 0;
          for (int k = 0; k < 6; k++) { const double m = 1 + ersp * 0.06 * SIN[(size_t) (toI32 (frac (erp + k * 0.17) * SINN) & SINM)], g = ERG[k], tL = ERT0[k] * erS * ersh * m, tR = ERT1[k] * erS * ersh * m;
            double rp3 = pwL - tL, q0 = std::floor (rp3), f0 = rp3 - q0; int qi = (int) q0; eL += g * (pdL[(size_t) (qi & 16383)] + ((double) pdL[(size_t) ((qi + 1) & 16383)] - pdL[(size_t) (qi & 16383)]) * f0);
            rp3 = pwL - tR; q0 = std::floor (rp3); f0 = rp3 - q0; qi = (int) q0; eR += g * (pdR[(size_t) (qi & 16383)] + ((double) pdR[(size_t) ((qi + 1) & 16383)] - pdR[(size_t) (qi & 16383)]) * f0); }
          vl += eL * erl * 0.35 * vw; vr += eR * erl * 0.35 * vw; } }
      { auto& H = fh; for (int i = 0; i < 16; i++) H[(size_t) i] = fs[(size_t) i]; for (int ln = 1; ln < 16; ln <<= 1) for (int i = 0; i < 16; i += ln << 1) for (int j = i; j < i + ln; j++) { const double a = H[(size_t) j], b = H[(size_t) (j + ln)]; H[(size_t) j] = a + b; H[(size_t) (j + ln)] = a - b; }
        const double k = 0.25 * vT; for (int i = 0; i < 16; i++) fb[(size_t) i][(size_t) fwL] = (float) (((i & 1) ? xr : xl) + H[(size_t) i] * k * fg[(size_t) i]); }
    }
    fwL = (fwL + 1) & FDM;
    { const double dg = sl1.gd * sl2.gd; if (dg < 0.99999) { pl *= dg; pr *= dg; a1 *= dg; b1 *= dg; a2 *= dg; b2 *= dg; a3 *= dg; b3 *= dg; gl *= dg; gr *= dg; } }
    if (fxOn) { dl *= fxG[0]; dr *= fxG[0]; d2l *= fxG[1]; d2r *= fxG[1]; vl *= fxG[2]; vr *= fxG[2]; }
    double vsl = SX.oL, vsr = SX.oR; if (vsOn) { const double xL = vsSrc == 0 ? vl : vsSrc == 1 ? dl + d2l : vsSrc == 2 ? vl + dl + d2l : pl, xR = vsSrc == 0 ? vr : vsSrc == 1 ? dr + d2r : vsSrc == 2 ? vr + dr + d2r : pr; VS.step (xL, xR); vsl += VS.oL * vsMix; vsr += VS.oR * vsMix; vsFL = VS.oL * vsFb; vsFR = VS.oR * vsFb; if (fxOn) { vsl *= fxG[3]; vsr *= fxG[3]; } }
    if (scKk >= 0 && XGA) { double x_ = scKk == 0 ? pl + pr : scKk == 1 ? a1 + b1 : scKk == 2 ? a2 + b2 : scKk == 3 ? a3 + b3 : scKk == 4 ? ggl + ggxl + ggr + ggxr : scKk == 5 ? arl + arr : scKk == 6 ? chl + chr : scKk == 7 ? vxl + vxr : scKk == 8 ? dl + dr : scKk == 9 ? d2l + d2r : scKk == 10 ? vl + vr : vsl + vsr; x_ = (x_ < 0 ? -x_ : x_) * 0.5; const double g_ = XGA[scKk], pos_ = (dsT[(size_t) dsScT] - 1) * dsScIL;
      if (pos_ >= 0 && pos_ < 1) { const int b_ = toI32 (pos_ * 256); auto& SB = dsScope; if (b_ != dsScB) { dsScB = b_; dsScF = 1; } if (g_ > 1e-6) { const double v_ = x_ / g_; if (dsScF != 0) { SB[(size_t) b_] = (float) v_; dsScF = 0; } else if (v_ > SB[(size_t) b_]) SB[(size_t) b_] = (float) v_; } } }
    const double rm_ = clamp (S[I::verbMix], 0, 1), dryM = std::cos (rm_ * PI / 2), wetM = std::sin (rm_ * PI / 2), kfx = scOn && scU[8] ? scD[8] : 1; double oL, oR;
    if (mxG[11] != 0) { const double g0 = mxG[0], g1 = mxG[1], g2 = mxG[2], g3 = mxG[3], g4 = mxG[4]; pl *= g0; pr *= g0; a1 *= g1; b1 *= g1; a2 *= g2; b2 *= g2; a3 *= g3; b3 *= g3; gl = a1 + a2 + a3; gr = b1 + b2 + b3; ggl *= g4; ggr *= g4; ggxl *= g4; ggxr *= g4; arl *= mxG[5]; arr *= mxG[5]; chl *= mxG[6]; chr *= mxG[6]; vxl *= mxG[7]; vxr *= mxG[7]; dl *= mxG[8]; dr *= mxG[8]; d2l *= mxG[10]; d2r *= mxG[10]; vl *= mxG[9]; vr *= mxG[9]; vsl *= mxG[9]; vsr *= mxG[9]; } /* MIXER: faders post */
    { auto pkm = [&] (int k, double a, double b, double g) { const double z = std::max (std::abs (a), std::abs (b)) * g; if (z > mtr[(size_t) k]) mtr[(size_t) k] = z; };
      pkm (0, pl, pr, dryM); pkm (1, a1, b1, dryM); pkm (2, a2, b2, dryM); pkm (3, a3, b3, dryM); pkm (4, ggl + ggxl, ggr + ggxr, dryM); pkm (5, arl, arr, dryM); pkm (6, chl, chr, dryM); pkm (7, vxl, vxr, dryM); pkm (8, dl * lD + d2l * lD2, dr * lD + d2r * lD2, dryM); pkm (9, vl * lV, vr * lV, wetM); mtrG = vol * 1.44; }
    if (! routed && kfx == 1) { oL = (pl + gl + dl * lD + d2l * lD2 + ggl + ggxl + arl + chl + vxl + vsl) * dryM + vl * lV * wetM; oR = (pr + gr + dr * lD + d2r * lD2 + ggr + ggxr + arr + chr + vxr + vsr) * dryM + vr * lV * wetM; }
    else { oAcc[0] = 0; oAcc[1] = 0; put (oSel[0], pl * dryM, pr * dryM, n); put (oSel[1], a1 * dryM, b1 * dryM, n); put (oSel[2], a2 * dryM, b2 * dryM, n); put (oSel[3], a3 * dryM, b3 * dryM, n); put (oSel[4], (ggl + ggxl) * dryM, (ggr + ggxr) * dryM, n);
      put (oSel[5], arl * dryM, arr * dryM, n); put (oSel[6], chl * dryM, chr * dryM, n); put (oSel[7], vxl * dryM, vxr * dryM, n); put (oSel[8], ((dl * lD + d2l * lD2 + vsl) * dryM + vl * lV * wetM) * kfx, ((dr * lD + d2r * lD2 + vsr) * dryM + vr * lV * wetM) * kfx, n); oL = oAcc[0]; oR = oAcc[1]; }
    const int* bRx = routed ? bRm : bR;
    { const double fxL = ((dl * lD + d2l * lD2 + vsl) * dryM + vl * lV * wetM) * kfx, fxR = ((dr * lD + d2r * lD2 + vsr) * dryM + vr * lV * wetM) * kfx, bp = bnMV != 0 ? 0 : bRx[0];
      if (lvOn) { lvA (0, pl, pr); lvA (1, a1, b1); lvA (2, a2, b2); lvA (3, a3, b3); lvA (4, ggl + ggxl, ggr + ggxr); lvA (5, arl, arr); lvA (6, chl, chr); lvA (7, vxl, vxr); lvA (8, dl, dr); lvA (9, d2l, d2r); lvA (10, vl, vr); lvA (11, vsl, vsr); }
      const double iL = (pl * bp + a1 * bRx[1] + a2 * bRx[2] + a3 * bRx[3] + (ggl + ggxl) * bRx[5] + arl * bRx[6] + chl * bRx[7] + vxl * bRx[8]) * dryM + fxL * bRx[4], iR = (pr * bp + b1 * bRx[1] + b2 * bRx[2] + b3 * bRx[3] + (ggr + ggxr) * bRx[5] + arr * bRx[6] + chr * bRx[7] + vxr * bRx[8]) * dryM + fxR * bRx[4]; Bin& B0 = *BN[0]; B0.iL = iL; B0.iR = iR; if (B0.step()) { oL += (B0.OL - iL) * B0.M; oR += (B0.OR - iR) * B0.M; }
      for (int k = 1; k <= 2; k++) { const int tg = toI32 (P[(size_t) HI.bs[k][9]]); Bin& Bk = *BN[(size_t) k]; if (! bsMk[k] && tg == 18) continue; if (bsMk[k]) { const auto& m = bsM[k]; const double xL = (pl * m[0] + a1 * m[1] + a2 * m[2] + a3 * m[3] + (ggl + ggxl) * m[5] + arl * m[6] + chl * m[7] + vxl * m[8]) * dryM + fxL * m[4], xR = (pr * m[0] + b1 * m[1] + b2 * m[2] + b3 * m[3] + (ggr + ggxr) * m[5] + arr * m[6] + chr * m[7] + vxr * m[8]) * dryM + fxR * m[4]; Bk.iL = xL; Bk.iR = xR; if (Bk.step()) { oL += (Bk.OL - xL) * Bk.M; oR += (Bk.OR - xR) * Bk.M; } continue; }
        if (tg >= 5 && tg <= 13) continue; if (routed && tg >= 0 && tg < 18 && TGO[tg] >= 0 && oSel[TGO[tg]]) continue; const double xL = tg == 0 ? pl * dryM : tg == 1 ? a1 * dryM : tg == 2 ? a2 * dryM : tg == 3 ? a3 * dryM : tg == 14 ? (ggl + ggxl) * dryM : tg == 15 ? arl * dryM : tg == 16 ? chl * dryM : tg == 17 ? vxl * dryM : fxL, xR = tg == 0 ? pr * dryM : tg == 1 ? b1 * dryM : tg == 2 ? b2 * dryM : tg == 3 ? b3 * dryM : tg == 14 ? (ggr + ggxr) * dryM : tg == 15 ? arr * dryM : tg == 16 ? chr * dryM : tg == 17 ? vxr * dryM : fxR; Bk.iL = xL; Bk.iR = xR; if (Bk.step()) { oL += (Bk.OL - xL) * Bk.M; oR += (Bk.OR - xR) * Bk.M; } } }
    m1L += dkc * (oL - m1L); m2L += dkc * (m1L - m2L); m1R += dkc * (oR - m1R); m2R += dkc * (m1R - m2R);
    mhL += 0.0035 * (m2L - mhL); mhR += 0.0035 * (m2R - mhR);
    oL = (m2L - mhL) * vol * 1.44; oR = (m2R - mhR) * vol * 1.44;
    L[n] = (float) oL; R[n] = (float) oR; const double ao = oL < 0 ? -oL : oL, aR_ = oR < 0 ? -oR : oR; if (ao > pk) pk = ao; if (aR_ > pkR) pkR = aR_; sqL_ += oL * oL; sqR_ += oR * oR; }
  if (std::abs (dlpL) < 1e-20) { dlpL = 0; dlpR = 0; dhpL = 0; dhpR = 0; }
  xEnd(); if (auxN) { const double g = vol * 1.44; for (int k = 0; k < auxN; k++) for (int n = 0; n < N; n++) { auxL[k][(size_t) n] = (float) (auxL[k][(size_t) n] * g); auxR[k][(size_t) n] = (float) (auxR[k][(size_t) n] * g); } }
  duck = duckL; wet = wetL; gG = gGl; dG = dGl; vG = vGl; d2G = d2Gl;
  if (! d2B.empty()) { if (! d2T && d2Gl <= 0.001) { if (d2Clr == 0) { d2Clear(); d2Clr = 1; } } else d2Clr = 0; }
  if (! dT) { if (dGl < 0.001 && dClr == 0) { clearWet (2); dClr = 1; } } else dClr = 0;
  if (! vT) { if (vGl < 0.001 && vClr == 0) { clearWet (4); vClr = 1; } } else vClr = 0;
  if (! gT && gGl < 0.001) std::fill (std::begin (gr1.act), std::end (gr1.act), (uint8_t) 0);
  cw = cwL; cp = cpL; dw = dwL; dcur = dcurL; pw = pwL; fw = fwL; pfol = pf;
  if (! run2 && q.gain < 0.001) std::fill (std::begin (q.act), std::end (q.act), (uint8_t) 0);
  if (! run3 && g3o.gain < 0.001) std::fill (std::begin (g3o.act), std::end (g3o.act), (uint8_t) 0);
  { const int bn_ = (g3o.w >> 11) & 255; double m = 0; for (int n = 0; n < N; n += 8) m = std::max ({ m, (double) std::abs (padL[(size_t) n]), std::abs (gr3L[n]) * g3fb }); g3o.ov[(size_t) bn_] = (float) std::max ((double) g3o.ov[(size_t) bn_] * 0.99, m); }
  { const int bn_ = (q.w >> 11) & 255; double m = 0; for (int n = 0; n < N; n += 8) m = std::max ({ m, (double) std::abs (padL[(size_t) n]), std::abs (gr2L[n]) * g2fb }); q.ov[(size_t) bn_] = (float) std::max ((double) q.ov[(size_t) bn_] * 0.99, m); }
  { const int bn_ = (w >> 11) & 255, pb = (gr1.w >> 11) & 255; if (bn_ != pb) gr1.ov[(size_t) bn_] = 0; double m = 0; for (int n = 0; n < N; n += 8) { const double a = std::abs (padL[(size_t) n]) + std::abs (grL[n]) * gfb; if (a > m) m = a; } if (m > gr1.ov[(size_t) bn_]) gr1.ov[(size_t) bn_] = (float) m; }
  gr1.w = w; if (pk > peak) peak = pk; if (pk > mPkL) mPkL = pk; if (pkR > mPkR) mPkR = pkR; mSqL += sqL_; mSqR += sqR_; mSqN += N; }
} // namespace mg
