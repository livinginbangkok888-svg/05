// Engine: SENDS / MOD de la batería, FX por pista de la batería y drumBlock — traducción directa de la web.
#pragma once
namespace mg {
inline double jsNum (const Json& x, double def) { const double v = x.d (NAN); return (v != 0 && ! std::isnan (v)) ? v : def; } // (+x || def)
inline void Engine::setDs (const Json& m) { const Json& C = m["c"]; int n = 0; std::fill (dsU.begin(), dsU.end(), (uint8_t) 0);
  for (size_t ci = 0; ci < C.size() && ci < 96; ci++) { const Json& x = C[ci]; const int t = toI32 (x["t"].d (0)), k = toI32 (x["k"].d (0)); if (t < 0 || t > 7 || k < 0 || k > 12) continue; const Json& Lt = x["lut"]; const size_t nn = (size_t) n;
    dsCt[nn] = t; dsCk[nn] = k; dsLen[nn] = clamp (jsNum (x["len"], 1), 0.0625, 16); dsMix[nn] = clamp (x.has ("mix") ? x["mix"].d (NAN) : 1, 0, 1); dsSg[nn] = x["sig"].truthy() ? 1 : 0; dsSmK[nn] = 1 - std::exp (-1 / (clamp (jsNum (x["sm"], 80), 1, 3000) * 0.001 * sr)); dsSe[nn] = clamp (jsNum (x["sens"], 4), 0.1, 40); dsSt[nn] = 0;
    for (int j = 0; j < 256; j++) { const double vv = Lt[(size_t) j].d (NAN); dsL[nn * 256 + (size_t) j] = (float) (vv >= 0 && vv <= 1 ? vv : 1); } dsU[(size_t) k] = 1; n++; }
  dsN = n; dsOn = n > 0 ? 1 : 0; { int g = 0; for (int c = 0; c < n; c++) if (dsSg[(size_t) c]) g = 1; dsSig = g; }
  const Json& sc_ = m["sc"]; const int sk = toI32 (sc_["k"].d (0)), st = toI32 (sc_["t"].d (0)); if (sc_.type == Json::Obj && sk >= 0 && sk < 12 && st >= 0 && st < 8) { if (dsScK != sk || dsScT != st) std::fill (dsScope.begin(), dsScope.end(), 0.f); dsScK = sk; dsScT = st; dsScLen = clamp (jsNum (sc_["len"], 1), 0.0625, 16); } else dsScK = -1; }
inline void Engine::setTeq (const Json& a) { for (int i = 0; i < 328; i++) { const double vv = a[(size_t) i].d (NAN); teqD[(size_t) i] = (vv != 0 && ! std::isnan (vv)) ? vv : 0; } teqV++; }
inline void Engine::setDm (const Json& m) { const Json& Rw = m["rows"]; int n = 0;
  for (size_t ri = 0; ri < Rw.size() && ri < 32; ri++) { const Json& x = Rw[ri]; const int k = toI32 (x["k"].d (0)), t = toI32 (x["t"].d (0)); if (k < 0 || k >= NP || ! KC[(size_t) k] || t < 0 || t > 7) continue; const size_t o = (size_t) n * 8; dmK[(size_t) n] = k; dmSrc[(size_t) n] = t;
    auto num0 = [&] (const char* key) { const double vv = x[key].d (NAN); return (vv != 0 && ! std::isnan (vv)) ? vv : 0.0; };
    dmP[o] = clamp (num0 ("a"), 0, 1); dmP[o + 1] = clamp (num0 ("b"), 0, 1); dmP[o + 2] = clamp (num0 ("at"), 0.1, 2000); dmP[o + 3] = clamp (num0 ("h"), 0, 4000); dmP[o + 4] = clamp (num0 ("r"), 5, 10000); dmP[o + 5] = clamp (num0 ("c"), -1, 1); dmP[o + 6] = clamp (num0 ("sm"), 0, 2000); dmP[o + 7] = clamp (x.has ("v") ? x["v"].d (NAN) : 1, 0, 1); n++; }
  for (int r_ = n; r_ < 32; r_++) { dmY[(size_t) r_] = 0; dmU[(size_t) r_] = 0; dmSt[(size_t) r_] = 0; } dmN = n; }
inline void Engine::dsHit (int t, int o, double vel) { if (t < 0 || t > 7) return; if (! sub && dsLgN < 96) { dsLg[dsLgN++] = t; dsLg[dsLgN++] = o; dsLg[dsLgN++] = vel; } const int n = dsQn[(size_t) t]; if (n >= 8) return; dsQ[(size_t) ((t * 8 + n) * 2)] = T + (o > 0 ? o : 0); dsQ[(size_t) ((t * 8 + n) * 2 + 1)] = vel > 0 ? vel : 0; dsQn[(size_t) t] = n + 1; }
inline void Engine::dsBlock (int N) { const double T0 = T; auto& Q = dsQ; auto& BO = dsBo; auto& BV = dsBv;
  for (int t = 0; t < 8; t++) { const int n = dsQn[(size_t) t]; int w = 0, c = 0; double last = -1, lv = 0; dsBi[(size_t) t] = 0;
    for (int k = 0; k < n; k++) { const double at = Q[(size_t) ((t * 8 + k) * 2)], vv = Q[(size_t) ((t * 8 + k) * 2 + 1)];
      if (at < T0 + N) { const double o = at > T0 ? at - T0 : 0; if (c < 8) { int j = c++; while (j > 0 && BO[(size_t) (t * 8 + j - 1)] > o) { BO[(size_t) (t * 8 + j)] = BO[(size_t) (t * 8 + j - 1)]; BV[(size_t) (t * 8 + j)] = BV[(size_t) (t * 8 + j - 1)]; j--; } BO[(size_t) (t * 8 + j)] = o; BV[(size_t) (t * 8 + j)] = vv; } if (o >= last) { last = o; lv = vv; } }
      else { Q[(size_t) ((t * 8 + w) * 2)] = at; Q[(size_t) ((t * 8 + w) * 2 + 1)] = vv; w++; } }
    dsQn[(size_t) t] = w; dsBn[(size_t) t] = c; if (last >= 0) { dsAge[(size_t) t] = N - last; dsVel[(size_t) t] = lv; dsCnt[(size_t) t]++; } else dsAge[(size_t) t] += N; } }
inline void Engine::dmApply (int N) { const auto& P8 = dmP;
  for (int r_ = 0; r_ < dmN; r_++) { const size_t rr = (size_t) r_; const int k = dmK[rr], t = dmSrc[rr]; const size_t o = rr * 8; const double A = std::max (1.0, P8[o + 2] * 0.001 * sr), H = P8[o + 3] * 0.001 * sr, R_ = std::max (1.0, P8[o + 4] * 0.001 * sr), C = std::pow (4.0, P8[o + 5]);
    const double vs = P8[o + 7], vel = 1 - vs + vs * std::min (1.0, dsVel[(size_t) t]);
    if (dsCnt[(size_t) t] != dmLc[rr]) { dmLc[rr] = dsCnt[(size_t) t]; dmSt[rr] = dmU[rr]; }
    const double tt = dsAge[(size_t) t], st = dmSt[rr]; double u; if (tt < A) { const double qq = tt / A; u = st + (vel - st) * (1 - (1 - qq) * (1 - qq)); } else if (tt < A + H) u = vel; else { const double p = (tt - A - H) / R_; u = p < 1 ? vel * std::pow (1 - p, C) : 0; }
    dmU[rr] = u; const double smv = P8[o + 6]; if (smv > 0.05) dmY[rr] += (u - dmY[rr]) * (1 - std::exp (-N / (smv * 0.001 * sr))); else dmY[rr] = u;
    const double y = dmY[rr]; dmOut[rr] = y; S[(size_t) k] = denorm (k, P8[o] + (P8[o + 1] - P8[o]) * y); } }
inline void Engine::setDrFx (const Json& a) { drFx.clear(); for (size_t i = 0; i < a.size() && i < 48; i++) { const Json& x = a[i]; DrFx f; f.k = (int) clamp (toI32 (x["k"].d (0)), 0, 14); f.m = toI32 (x["m"].d (0)); f.on = x["on"].truthy() ? 1 : 0; f.v = x["v"].nums(); drFx.push_back (f); } drDirty = 1; }
inline void Engine::drInsCb (void* ctx, double* tB) { Engine& e = *(Engine*) ctx; double l = 0, r_ = 0; for (int t = 0; t < GDTR; t++) { double a = tB[t * 2], b = tB[t * 2 + 1]; const int m = e.drM[(size_t) t]; if (m || (e.drFS[t] && e.drR[(size_t) t]->busy())) { FxRack& rq = *e.drR[(size_t) t]; rq.iL = a * 3; rq.iR = b * 3; rq.run (e, m, e.drF[t]); a = rq.oL * 0.3333; b = rq.oR * 0.3333; if (! (a > -1e6 && a < 1e6)) a = 0; if (! (b > -1e6 && b < 1e6)) b = 0; } const double fg_ = e.mxFG[t]; l += a * fg_; r_ += b * fg_; } e.dr.insL = l; e.dr.insR = r_; }
inline void Engine::extCb (void* ctx, double* tB) { Engine& e = *(Engine*) ctx; GGlitch& DR = e.dr; const int n = DR.xi; const double g = e.extG; if (DR.klAny) { for (int t = 0; t < 8; t++) { e.extOut[2 * t][n] = (float) (tB[2 * t] * g * DR.kmGL[t]); e.extOut[2 * t + 1][n] = (float) (tB[2 * t + 1] * g * DR.kmGR[t]); } } else for (int k = 0; k < 16; k++) e.extOut[k][n] = (float) (tB[k] * g); DR.insL = 0; DR.insR = 0; }
inline int Engine::drIns (int N) { if (drFx.empty() && ! drRInit && ! mxFGa) return 0;
  if (! drRInit) { drRInit = true; drDef.assign (NP, 0.0); for (int k = 0; k < NP; k++) drDef[(size_t) k] = PD[k].def; for (int t = 0; t < GDTR; t++) { drR.emplace_back (new FxRack (sr, 991 + t * 37)); drV.emplace_back (NP, 0.0); drQ.emplace_back (10, 0.0); drC.emplace_back (18, 0.0); } }
  if (drDirty) { drDirty = 0; const auto& TBs = TB(); for (int t = 0; t < GDTR; t++) { auto& vp = drV[(size_t) t]; vp = drDef; int m = 0, used = 0;
      for (const auto& x : drFx) { if (! x.on || ! ((x.m >> t) & 1) || (used & (1 << x.k))) continue; used |= 1 << x.k; m |= RTP[x.k].bits; const auto& ids = TBs.SLX[0][(size_t) x.k]; for (size_t i = 0; i < ids.size() && i < x.v.size(); i++) vp[(size_t) ids[i]] = x.v[i]; }
      if (used & (1 << 1)) vp[I::dspon] = 1; if (used & (1 << 2)) vp[I::phon] = 1; if (used & (1 << 3)) vp[I::flon] = 1; if (used & (1 << 13)) vp[I::ottpow] = 1;
      if (! m) { drM[(size_t) t] = 0; continue; } auto& qq = drQ[(size_t) t]; qq[0] = vp[I::ottmix] * (vp[I::ottpow] >= 1 ? 1 : 0); qq[1] = vp[I::ottdepth]; qq[2] = vp[I::ottime]; qq[3] = std::pow (10.0, vp[I::ottin] / 20); qq[4] = std::pow (10.0, vp[I::ottout] / 20); qq[5] = std::pow (10.0, vp[I::ottgl] / 20); qq[6] = std::pow (10.0, vp[I::ottgm] / 20); qq[7] = std::pow (10.0, vp[I::ottgh] / 20); qq[8] = vp[I::ottup] >= 1 ? 1 : 0; qq[9] = vp[I::ottdn] >= 1 ? 1 : 0;
      FxFrame& f = drF[t]; const int act = fxCalc (vp, vp, f, qq.data(), vp[I::ottlo], vp[I::otthi]); f.S = vp.data(); drFS[t] = true; for (int z = 0; z < 18; z++) f.vwC[z] = drC[(size_t) t][(size_t) z]; drM[(size_t) t] = m & act; } }
  int any = 0; for (int t = 0; t < GDTR; t++) { const int m = drM[(size_t) t]; if (m || (drFS[t] && drR[(size_t) t]->busy())) { any = 1; auto& vp = drV[(size_t) t]; if (m & FXB::VOW) { drVp[(size_t) t] = frac (drVp[(size_t) t] + vp[I::vowr] * N / sr); vowCoef (vp, drVp[(size_t) t], drC[(size_t) t], sr); for (int z = 0; z < 18; z++) drF[t].vwC[z] = drC[(size_t) t][(size_t) z]; } drR[(size_t) t]->block (*this, drF[t]); } }
  return any || mxFGa; }
inline void Engine::drumBlock (float* L, float* R, int N) { if (sub) return; GGlitch& DR = dr; const bool on = P[I::dr_on] >= 1;
  if (on) { if (! drPre) DR.dblock (*this, N); drPre = 0; DR.dAny = 1; } else { const double fl = std::exp (-9.0 * N / sr); for (int i = 0; i < GDTR; i++) DR.nd[(size_t) i].fl *= fl; DR.dcur = -1; if (DR.rzCur >= 0) DR.rzStop(); }
  DR.sbGa = sbG.data(); DR.scan(); DR.vAny = 0; DR.pAny = 0; const bool XO = hasExtOut; int ins = 0;
  if (XO) { for (int k = 0; k < 16; k++) std::fill (extOut[k], extOut[k] + N, 0.f); extG = S[I::dr_lvl] * 3; DR.ins = &Engine::extCb; DR.insCtx = this; ins = 1; } else { ins = drIns (N); DR.ins = ins ? &Engine::drInsCb : nullptr; DR.insCtx = this; }
  const int xu = DR.xtUse; int xa = 0; if (xu || xtReady()) { if (xu && ! xtReady()) xtInit(); if (xtReady()) { if (! DR.xtq.empty() || xtOn()) xa = 1; } } DR.xtap = xa ? xtTap() : nullptr;
  const int sbA = (DR.hasSbV && DR.sbV.act) || DR.rzA || DR.rzqH < DR.rzq.size() ? 1 : 0; drLive = DR.dAny || xa || sbA ? 1 : 0; if (! (DR.dAny || (DR.fxHold > 0 && ! XO) || (ins && ! XO) || xa || sbA)) { if (dsSig != 0 && dsEz == 0) { std::fill (dsEnvB.begin(), dsEnvB.end(), 0.f); std::fill (dsEf.begin(), dsEf.end(), 0.0); dsEz = 1; } DR.xtT = T + N; return; }
  if (xa) xtRun (N);
  const double lv = XO ? 0 : S[I::dr_lvl] * 2.5 * S[I::mx_db], sbg_ = 4 * S[I::mx_sb]; double pk = drPk;
  for (int n = 0; n < N; n++) { DR.xi = n; DR.step (L[n], R[n]); if (DR.sbY != 0) { const double a_ = std::abs (DR.sbY) * (XO ? 0.8 : 4.0) * S[I::mx_sb]; if (a_ > mtrSb) mtrSb = a_; }
    if (XO) { for (int k = 0; k < 16; k += 2) { const double a = std::abs (extOut[k][n]), b2_ = std::abs (extOut[k + 1][n]), m_ = a > b2_ ? a : b2_; if (a > pk) pk = a; const double mf_ = m_ * mxFG[k >> 1]; if (mf_ > mtrD[(size_t) (k >> 1)]) mtrD[(size_t) (k >> 1)] = mf_; }
      if (dsSig != 0) { for (int t = 0; t < 8; t++) { const double a0 = extOut[2 * t][n], a1 = extOut[2 * t + 1][n], a = std::max (a0 < 0 ? -a0 : a0, a1 < 0 ? -a1 : a1); dsEf[(size_t) t] = a > dsEf[(size_t) t] ? a : dsEf[(size_t) t] * 0.9993; dsEnvB[(size_t) (t * 1024 + n)] = (float) dsEf[(size_t) t]; } dsEz = 0; }
      if (DR.sbY != 0) { const double g_ = 0.8 * S[I::mx_sb]; L[n] = (float) (L[n] + DR.sbYL * g_); R[n] = (float) (R[n] + DR.sbYR * g_); } continue; }
    const double l = DR.xL * lv, r_ = DR.xR * lv, al = l < 0 ? -l : l, ar = r_ < 0 ? -r_ : r_; if (al > pk) pk = al; if (ar > pk) pk = ar;
    L[n] = (float) (L[n] + (l + DR.sbYL * sbg_)); R[n] = (float) (R[n] + (r_ + DR.sbYR * sbg_)); } /* el SUB va aparte del bus */
  drPk = pk; DR.xtT = T + N; }
} // namespace mg
