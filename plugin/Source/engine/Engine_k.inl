// Engine: salida máster (MASTER OUT + clip opcional), telemetría y mensajes de control — traducción directa de la web.
#pragma once
namespace mg {
inline void Engine::masterOut (float* L, float* R, int N) { const double mo = P[I::mout]; const bool two = R != L;
  { const double g0 = std::isnan (moG) ? mo : moG; if (g0 != 1 || mo != 1) { const double st = (mo - g0) / N; double g = g0; for (int n = 0; n < N; n++) { g += st; L[n] = (float) (L[n] * g); if (two) R[n] = (float) (R[n] * g); } } moG = mo; }
  const int m = toI32 (P[I::mclip]); if (m == 0) return;
  if (m == 1) { auto scf = [] (double x) { return x > 0.95 ? 0.95 + 0.05 * std::tanh ((x - 0.95) * 20) : x < -0.95 ? -0.95 + 0.05 * std::tanh ((x + 0.95) * 20) : x; }; for (int n = 0; n < N; n++) { L[n] = (float) scf (L[n]); if (two) R[n] = (float) scf (R[n]); } return; }
  const double c = 0.977, rel = 1 - std::exp (-1 / (sr * 0.08)); double g = mlG > 0 ? mlG : 1;
  for (int n = 0; n < N; n++) { const double a = std::max ((double) std::abs (L[n]), two ? (double) std::abs (R[n]) : 0.0), w = a > c ? c / a : 1; if (w < g) g = w; else g += (1 - g) * rel; L[n] = (float) (L[n] * g); if (two) R[n] = (float) (R[n] * g); } mlG = g; }
inline void Engine::teleDr (float* o) { const auto& TL = TELE(); { const int q = TL.DSC; for (int i = 0; i < 256; i++) o[q + i] = dsScope[(size_t) i]; const double p = dsScK >= 0 ? (dsT[(size_t) dsScT] - 1) * dsScIL : 2; o[q + 256] = (float) p; o[q + 257] = dsScK >= 0 && dsOn ? 1.f : 0.f; }
  const GGlitch& D = dr; const int b = TL.DR; o[b] = (float) (P[I::dr_on] >= 1 ? D.dcur : -1); o[b + 1] = (float) D.dvar; for (int i = 0; i < GDTR; i++) o[b + 2 + i] = (float) D.nd[(size_t) i].fl; o[b + 10] = (float) drPk; drPk = 0; o[b + 11] = (float) toI32 (P[I::gd_bar]);
  for (int t = 0; t < GDTR; t++) for (int k = 0; k < 3; k++) o[b + 12 + t * 3 + k] = (float) (drRInit ? drR[(size_t) t]->ott.gd[k] : 0); }
inline int Engine::tele (float* o) { int k = 0; const Gran& G1 = g1; const Gran& G2 = g2; const bool indep = P[I::indep] >= 1 && toI32 (P[I::mode]) >= 2;
  auto W = [&] (double x) { o[k++] = (float) x; };
  W (peak); peak = 0; W (fscan); W (beat); W (bpm); W (cur); W (gated); W (indep ? 1 : 0); W (spPos0); W (spPos1);
  W ((G1.w >> 11) & 255); W ((G2.w >> 11) & 255); W (P[I::gsrc] == 1 && G1.usN > 1 ? 1 : 0); W (genv); W (heldN); W (dispA); W (dispB);
  for (int i = 0; i < NV; i++) { const auto& vv = v[(size_t) i]; W (vv.note); W (vv.env); W (vPL[(size_t) i]); W (vPR[(size_t) i]); W (vBand[(size_t) i]); }
  for (int i = 0; i < 4; i++) { const auto& l = lfo[i]; W (l.ph); W (l.val); W (l.out); }
  for (int i = 0; i < 8; i++) W (src[(size_t) i]);
  for (int b = 0; b < NB; b++) W (indep ? vTL[(size_t) b] : bandL[(size_t) b]); for (int b = 0; b < NB; b++) W (indep ? vTR[(size_t) b] : bandR[(size_t) b]);
  for (int b = 0; b < 128; b++) W (spGs[(size_t) b]);
  for (int i = 0; i < 128; i++) W (wt[(size_t) (i * 4)]);
  for (int i = 0; i < 256; i++) W (G1.ov[(size_t) i]); for (int i = 0; i < 256; i++) W (G2.ov[(size_t) i]);
  for (int i = 0; i < 512; i++) W (scL[(size_t) ((scW + i) & 511)]); for (int i = 0; i < 512; i++) W (scR[(size_t) ((scW + i) & 511)]);
  auto grains = [&] (const Gran& qg) { int c = 0; const int at = k++; for (int j = 0; j < NG; j++) if (qg.act[j]) { W (qg.src[j] ? qg.pos[j] / std::max (1, qg.usN) : (double) ((qg.w - toI32 (qg.pos[j]) + RING) & RM) / RING); W (qg.pan[j]); W ((double) qg.age[j] / qg.len[j]); c++; } o[at] = (float) c; k += (NG - c) * 3; };
  grains (G1); grains (G2);
  for (int i = 0; i < NV; i++) W (smHd[(size_t) i]);
  for (int i = 0; i < NV; i++) W (nrOn ? nrMx[(size_t) i] : -1);
  for (const Ott* t : { &ott, &ottG, &ottH }) for (int b = 0; b < 3; b++) { W (t->lv[b]); W (t->gd[b]); }
  { W ((g3.w >> 11) & 255); for (int i = 0; i < 256; i++) W (g3.ov[(size_t) i]); grains (g3); }
  for (int b = 0; b < 3; b++) { W (ottJ.lv[b]); W (ottJ.gd[b]); }
  { const double n = std::max (1.0, mSqN); W (mPkL); W (mPkR); W (std::sqrt (mSqL / n)); W (std::sqrt (mSqR / n)); mPkL = 0; mPkR = 0; mSqL = 0; mSqR = 0; mSqN = 0; }
  for (int i = 0; i < 4; i++) for (int q = 0; q < 64; q++) W (lfo[i].tab[q]);
  W (sqU); W (sqNo); for (int q = 0; q < SQMAXO; q++) { W (sqPos[(size_t) q * 2]); W (sqPos[(size_t) q * 2 + 1]); W (sqFl[(size_t) q]); } for (int b = 0; b < 3; b++) { W (bin[(size_t) b]->OX); W (bin[(size_t) b]->OY); }
  k = gg.tele (o, k, (int) clamp (toI32 (P[I::gg_pop]), 1, GGN));
  W (arp.cur); for (int q = 0; q < 32; q++) W (arp.flash[q]);
  k = chop.tele (o, k); k = vox.tele (o, k); W (vst.frz); W (clamp ((vst.wA - vst.rh) / (3 * sr), 0, 1)); W (arrSec); W (arrM); for (int t = 0; t < 4; t++) W (scV[(size_t) t]); W (rgV); for (int r_ = 0; r_ < 16; r_++) W (fwE[(size_t) r_] > 1 ? 1 : fwE[(size_t) r_]); W (scInPk); for (int j = 0; j < 16; j++) W (rxL[j] ? rxPkT[(size_t) j] : -1); for (int r_ = 0; r_ < 8; r_++) W (sxUT[(size_t) r_]); W (arp.mRow);
  teleDr (o); return k; }
inline void Engine::applyMsg (const Json& m) { const std::string& t = m["t"].str; auto nums = [&] (const char* key) { return m[key].nums(); };
  if (t == "p") setParam (m["k"].i(), m["v"].d());
  else if (t == "pall") { const auto a = nums ("a"); for (int k = 0; k < NP && k < (int) a.size(); k++) setParam (k, a[(size_t) k]); }
  else if (t == "mat") setMat (nums ("a")); else if (t == "amat") setAmat (nums ("a"));
  else if (t == "lfo") { const Json& c = m["c"]; setLfo (m["i"].i(), toI32 (c[0].d()), c[1].d(), c[2].d(), c[3].d(), c[4].d(), c[5].d(), c[6].d(), c[7].d()); }
  else if (t == "lfotab") setLfoTab (m["i"].i(), nums ("a"));
  else if (t == "lfoseq") { const VD rr = nums ("r"), vv = nums ("v"); setLfoSeq (m["i"].i(), m["on"].d(), m["n"].d(), m["r"].isArr() ? &rr : nullptr, m["v"].isArr() ? &vv : nullptr, m["seed"].d()); }
  else if (t == "lfolock") { const VD kk = nums ("k"), vv = nums ("v"); setLfoLock (m["i"].i(), m["k"].isArr() ? &kk : nullptr, m["v"].isArr() ? &vv : nullptr, m["lo"].d (NAN), m["hi"].d (NAN)); }
  else if (t == "plfo") { const Json& c = m["c"]; setPlfo (m["k"].i(), c[0].truthy(), toI32 (c[1].d()), c[2].d(), c[3].d()); }
  else if (t == "voice") setVoice (m["i"].i(), nums ("c")); else if (t == "sltab") setSlTab (m["k"].i(), nums ("a"), m["g"].truthy());
  else if (t == "chord") { const auto a = nums ("a"); setChord (a.data(), (int) a.size()); } else if (t == "slot") { const auto a = nums ("a"); setSlot (m["i"].i(), a, (int) a.size()); } else if (t == "cur") setCur (m["i"].i());
  else if (t == "map") { const auto a = nums ("b"); std::vector<uint8_t> b (a.size()); for (size_t i = 0; i < a.size(); i++) b[i] = (uint8_t) toI32 (a[i]); setMap (m["w"].i(), b); }
  else if (t == "on") noteOn (m["n"].d(), m["v"].d()); else if (t == "off") noteOff (m["n"].d()); else if (t == "panic") panic();
  else if (t == "restart") restart(); else if (t == "flush") flush(); else if (t == "kill") killAll(); else if (t == "spreset") spReset(); else if (t == "clear") clearMem (m["s"].i());
  else if (t == "wt") setTable (m["s"].i(), m["h"].floats(), m["nf"].i());
  else if (t == "sample") { VF l = m["l"].floats(), rr = m["r"].floats(); const int n = (int) l.size(); if (rr.empty()) rr = l; setSample (m["s"].i(), std::move (l), std::move (rr), n); }
  else if (t == "sq") { const auto a = nums ("a"); setSq (a, (int) (a.size() / 3)); }
  else if (t == "io") { const auto a = nums ("a"); ioSet (a); }
  else if (t == "gsub") { const auto a = nums ("a"); const VD s_ = nums ("s"); dr.sbSet (a, m["s"].isArr() ? &s_ : nullptr, toI32 (m["len"].d()), m["md"].d() == 1 ? 1 : 0); }
  else if (t == "rzs") { rz::Engine* z = dr.rzE(); const VD v = nums ("v"); std::vector<std::array<double, 3>> M; const Json& mm = m["mat"]; for (size_t k = 0; k < mm.size(); k++) { const Json& x = mm[k]; if (! x.isArr()) continue; M.push_back ({ (double) toI32 (x[0].d()), (double) toI32 (x[1].d()), x[2].d() == x[2].d() ? x[2].d() : 0 }); }
    std::vector<std::vector<double>> LS; const Json& ls = m["ls"]; for (int k = 0; k < 4; k++) { std::vector<double> a; const Json& x = ls[k]; if (x.isArr()) for (size_t j = 0; j < x.size(); j++) { const double q = x[j].d(); a.push_back (q == q ? q : 0); } LS.push_back (a); }
    std::vector<int> F; const Json& fo = m["fxo"]; for (size_t k = 0; k < fo.size(); k++) F.push_back (toI32 (fo[k].d())); z->setState (v, M, LS, F); }
  else if (t == "rzp") { rz::Engine* z = dr.rzE(); const int i = toI32 (m["i"].d()); if (i >= 0 && i < rz::NP) { double v = m["v"].d(); if (! (v == v)) v = 0; z->setParam (i, rz::clampd (v, rz::PT[i].min, rz::PT[i].max)); } }
  else if (t == "rzn") { std::vector<std::array<double, 4>> ev; const Json& E_ = m["ev"]; for (size_t k = 0; k < E_.size() && ev.size() < 256; k++) { const Json& x = E_[k]; if (! x.isArr()) continue; const double vv = x[3].isNull() ? 0.9 : (x[3].d() == x[3].d() ? x[3].d() : 0);
      ev.push_back ({ (double) clamp (toI32 (x[0].d()), 0, 63), (double) clamp (toI32 (x[1].d()), 1, 64), (double) clamp (toI32 (x[2].d()), 0, 31), clamp (vv, 0.0, 1.0) }); } dr.rzSeq (ev, toI32 (m["len"].d()), toI32 (m["oct"].d())); }
  else if (t == "gdh") { dr.cq0 = 0; dr.cgid = 0; const double vv = m["v"].d (NAN), pp = m["p"].d (NAN); dr.dfire (*this, (int) clamp (toI32 (m["i"].d()), 0, GDTR - 1), 0, (vv != 0 && ! std::isnan (vv)) ? vv : 0.8, (pp != 0 && ! std::isnan (pp)) ? pp : 0); dr.dAny = 1; }
  else if (t == "gdk") dr.setDKit (nums ("a")); else if (t == "gdp") dr.setDPat (m["i"].i(), nums ("a")); else if (t == "gdc") dr.setDChain (nums ("a"));
  else if (t == "gds") dr.setDSmp (m["i"].i(), m["a"].floats(), m["r"].d());
  else if (t == "gxt" || t == "gxc" || t == "gxs" || t == "gxl" || t == "gxp") { if (! sub) xtMsg (m); }
  else if (t == "drfx") setDrFx (m["a"]); else if (t == "dsend") setDs (m); else if (t == "dmod") setDm (m); else if (t == "teq") setTeq (m["a"]);
  else if (t == "gkey") { drRoot = (int) clamp (toI32 (m["r"].d()), 0, 11); drKeyOn = m["on"].truthy() ? 1 : 0; drKeyOff = drKeyOn ? (drRoot >= 5 ? drRoot : drRoot + 12) - 9 : 0; xtRootOv(); } }
} // namespace mg
