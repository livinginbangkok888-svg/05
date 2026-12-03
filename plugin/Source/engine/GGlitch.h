// G-GLITCH (capa granular + glitch machine) y la CAJA DE RITMOS (misma clase en la web): traducción directa.
#pragma once
#include "Dsp2.h"
#include "Reese.h"
#include <functional>
namespace mg {
static inline double gdWave (int k, double p, int q) { p = p - std::floor (p); switch (k) { case 1: return 0.5 - 0.5 * std::cos (2 * M_PI * p); case 2: return 1 - std::abs (2 * p - 1); case 3: return p < 0.5 ? 1 : 0; case 4: return 1 - p; case 5: return p; case 6: return std::abs (2 * p - 1); case 7: return 1 - std::pow (p, 4); case 8: return std::pow (1 - p, 4); case 9: return 1 - p * p * (3 - 2 * p); case 10: return std::round (std::abs (2 * p - 1) * 5) / 5; case 11: { const double h = std::sin ((q + 1) * 12.9898) * 43758.5453; return h - std::floor (h); } case 12: return p < 0.9 ? 1 : 0.1; case 13: return std::pow (std::sin (M_PI * p), 3); default: return 1; } }
struct XtEv { double at, t, vel, pit, dm, fm, pan, gid, q0, cut; };
struct GGNode { double x, y, vx = 0, vy = 0, e = 0, size, fl = 0; };
struct GGVoice { int act = 0; double wait = 0, age = 0, len = 0, att = 0, env = 0, kA = 1, kD = 1, f = 0, r1 = 1, r2 = 1, fmD = 0, ph1 = 0, ph2 = 0, phm = 0; int wave = 0; double gL = 0, gR = 0, nz = 0, nh = 0, nph = 0, nstep = 0; uint32_t nx = 1; double gm = 1, gk = 0; };
struct GGSub { int ty = 0; double t0 = 0, d = 0, a = 0; int soft = 0; double att = 0, env = 0, kA = 1, kD = 1, f = 0, kS = 1, ph = 0, fmF = 0, fmD = 0, mph = 0, amF = 0, amph = 0; double bc[5] {}, z[4] {}; double hold = 0, nstep = 0, nh = 0, nph = 0; uint32_t nx = 1; double fold = 0, back = 0, sl = 1, rt = 0; int bi = 0; double sp0 = 0, pe = 0, penv = 0, pk = 1, hd = 0; };
struct GGPatch { int act = 0; double wait = 0, age = 0, life = 0; int n = 0; GGSub s[GGS]; double lev = 0, bc[5] {}, z[4] {}, steps = 1, drv = 1, gL = 0, gR = 0; int cOn = 0; double cD = 1, cFb = 0, cEnd = 0; std::vector<float> cL, cR; int cW = 0; double cap0 = 0; int trk = -1, ck = 0, st = 0; double fo = 1, vr = 0, dl = 0;
  double cut = 0, rcf = 0, gid = 0, q0 = 0, mf = 0, bS = 0, bh = 0, bo = 0, fm0 = 0; int ft = -1; };
struct SubBass { int act = 0; double wait = 0, age = 0, ph = 0, env = 0, e0 = 0, dkE = 0, dw = -1, lp = 0, bp = 0, vel = 1, nvel = 1, fb = 55, nfb = 55; int pend = 0; bool hasVt = false; double vt = 0; int dkA = 0; };

struct GGlitch {
  double sr; GRng R { 424243 }; double fN = -1; int rr = 0; double evt = 0, time = 0, cnt = 0, mph = 0, mEff = 0; int spos = -1; bool pre = true; double lk = 0; int fam = -1; double oL = 0, oR = 0, gL = 0, gR = 0, xL = 0, xR = 0; int nAct = 0, pAct = 0;
  std::vector<float> cap[2]; int capW = 0; double glF = 0, pg[2] {};
  std::vector<GGNode> nd; std::vector<GGVoice> v; std::vector<GGPatch> p, dp;
  std::vector<double> dk; std::vector<std::vector<float>> dpat; std::vector<int> dch { 0 }, dch1 { 0 }; uint8_t dpre[GDTR] {}; double dhit = 0; int dcur = -1, dvar = 0; GRng dR { 1 }; double pl = 0, pr = 0;
  double dvL = 0, dvR = 0, ddL = 0, ddR = 0, hT[160] {}; double* eRc = nullptr;
  std::vector<std::vector<uint8_t>> dgap; uint8_t docc[GDST] {}; double fxIn[8] {}; int fxOk = 0; double fxHold = 0, fxL = 0, fxR = 0, cEnv = 0, mPh = 0, mInc = 0; int mK = 0;
  std::vector<std::vector<float>> dsm; double dsr[GDTR] {}; double dgid = 0, cgid = 0, cq0 = 0; double rfA[8] {}; bool rfOn = false; int rfMk = -1, rfLs[4] { 4, 0, 0, 0 }, rfLn = 1, rfRn = 1; double rfRm[2] { 0, 0 }; struct DQ { int t, o; double vel, pit, dm, cut, fm; int sv; double so, th, gid, q0; }; std::vector<DQ> dq; int blkN = 0; double rqB = 0; int rcut = 0, acut = 0; double tB[GDTR * 2] {};
  void (*ins) (void*, double*) = nullptr; void* insCtx = nullptr; double insL = 0, insR = 0; int isDr = 0;
  int vAny = 0, pAny = 0, dAny = 0, dmode = 0, xtUse = 0;
  // bus de efectos de batería
  int dM = 0; std::vector<float> dBL, dBR; int dW = 0; double dT = 0, dTg = 0, dLpL = 0, dLpR = 0, dHpL = 0, dHpR = 0; int mM = 0; std::vector<float> mBL, mBR; int mW = 0; double mYL = 0, mYR = 0, mApL[4] {}, mApR[4] {}, mA = 0, mB = 0, mDL = 1, mDR = 1, mFL = 0, mFR = 0;
  int rM = 0; std::vector<float> rB[4]; int rW = 0; int32_t rLen[4] {}; double rLp[4] {}, rG = 0.7, rDmp = 0.5, rSz = -1; int rPM = 0; std::vector<float> rPB; int rPre = 0, rAM = 0; std::vector<float> rA1, rA2; int rAW = 0, rA1L = 0, rA2L = 0; double cAtk = 0, cRel = 0;
  double fxDrive = 0, fxComp = 0, fxDuck = 0, dFb = 0, dLpc = 0, dHpc = 0, dMix = 0, rMix = 0, mDep = 0, mFb = 0, mMix = 0; int mType = 0;
  // live / LFO de pista
  bool hasLv = false; double LV[GDTR * 6] {}; int lev = 1; double L2[GDTR * 5] {}; int lv2a = 0; bool hasPp = false; int8_t ppS[GDTR] {}; double lvh = 0, lvPan = 0;
  bool kmInit = false; double kmCut[GDTR], kmRes[GDTR], kmPit[GDTR], kmDec[GDTR], kmGL[GDTR], kmGR[GDTR], kmDrv[GDTR], klPh[4] {}, klC[4] {}, kmLv[GDTR], kmPn[GDTR]; int klAny = 0;
  // sub
  bool sbOn = false, sbFol = false; int sbTrk = 0; std::vector<double> sbQ; std::vector<float> sbS; int sbLen = 16; bool hasSbV = false; SubBass sbV; double sbY = 0, sbYL = 0, sbYR = 0;
  // sub · modo Reese (línea pintada en el piano roll, motor Reese)
  int sbMd = 0; std::unique_ptr<rz::Engine> rzE_; float rzL[16] {}, rzR[16] {}; int rzI = 16; struct RzQ { int o, on; double n, v; }; std::vector<RzQ> rzq; size_t rzqH = 0;
  double rzCur = -1; int rzCe = -1; double rzT = 0; int rzA = 0; std::vector<std::array<double, 4>> rzEv; bool hasRzEv = false; int rzLen = 16, rzOct = 0; double rzB[16] {}; int rzNb = 0;
  rz::Engine* rzE() { if (! rzE_) { rzE_ = std::make_unique<rz::Engine> (sr); rzq.reserve (64); rzI = 16; rzCur = -1; rzCe = -1; rzT = 0; rzA = 0; } return rzE_.get(); }
  void rzStop() { if (rzE_) { rzE_->allOff(); rzq.clear(); rzqH = 0; } rzCur = -1; rzCe = -1; }
  void rzSeq (const std::vector<std::array<double, 4>>& ev, int len, int oct) { rzEv = ev; hasRzEv = true; rzLen = std::max (1, std::min (64, len)); rzOct = std::max (-2, std::min (3, oct)); }
  // escalera del acorde que suena (como el Melody del Arp), bajada al registro de sub
  template <class E> double rzNote (E& e, double r) { int nb = rzNb; double* B = rzB;
    if (e.chordN >= 1) { double lo = 1e9; for (int q = 0; q < e.chordN; q++) if (e.chord[q] < lo) lo = e.chord[q]; nb = 0; for (int q = 0; q < e.chordN && nb < 16; q++) { const double x = lo + std::fmod (std::fmod (e.chord[q] - lo, 12.0) + 12, 12.0); bool dup = false; for (int j = 0; j < nb; j++) if (B[j] == x) dup = true; if (! dup) B[nb++] = x; }
      for (int q = 1; q < nb; q++) { const double x = B[q]; int j = q - 1; while (j >= 0 && B[j] > x) { B[j + 1] = B[j]; j--; } B[j + 1] = x; } rzNb = nb; }
    if (nb < 1) { B[0] = 33; nb = 1; } const double shf = 24 + std::fmod (std::fmod (B[0] - 24, 12.0) + 12, 12.0) - B[0]; const int ri = (int) r; return B[ri % nb] + shf + 12 * std::floor ((double) ri / nb) + 12 * rzOct; }
  template <class E> void rzStep (E& e, long long idx, int o) { rz::Engine* z = rzE(); z->bpm = e.bpm; const long long L = rzLen; const int q = (int) (((idx % L) + L) % L); int best = -1; long long bd = 1000000000;
    for (size_t k = 0; k < rzEv.size(); k++) { const auto& x = rzEv[k]; const long long d = ((((long long) q - (long long) x[0]) % L) + L) % L; if (d < std::min ((long long) x[1], L) && d < bd) { bd = d; best = (int) k; } }
    const double c = rzCur; if (best < 0) { if (c >= 0) rzq.push_back ({ o, 0, c, 0 }); rzCur = -1; rzCe = -1; return; }
    const auto& x = rzEv[(size_t) best]; const double n = rzNote (e, x[2]); const bool st = bd == 0 && ! (x[1] >= L && rzCe == best); rzA = 1;
    if (! st && rzCe == best && c >= 0) { if (n != c) { rzq.push_back ({ o, 2, n, x[3] }); rzCur = n; } return; }
    if (c == n) { rzq.push_back ({ o, 0, c, 0 }); rzq.push_back ({ o, 1, n, x[3] }); } else { rzq.push_back ({ o, 1, n, x[3] }); if (c >= 0) rzq.push_back ({ o, 0, c, 0 }); } rzCur = n; rzCe = best; }
  // Xenotron
  std::vector<XtEv> xtq; bool hasXtq = false; double xtT = 0; float** xtap = nullptr; int xi = 0; const double* sbGa = nullptr;
  double ints[NV] {}; bool hasInts = false;
  // índices
  int iGN[64], iGQ[64], iGV[64], iGC[64], iGP[64], iGT[64], iDL5[GDTR][5], iDL2[GDTR * 5], iKL[28];

  explicit GGlitch (double s) : sr (s) {
    cap[0].assign (GGCAP, 0.f); cap[1].assign (GGCAP, 0.f);
    for (int i = 0; i < GGN; i++) { GGNode n; n.x = gg01 (i * 7 + 1); n.y = gg01 (i * 13 + 2); n.size = 0.2 + 0.8 * gg01 (i * 31 + 3); nd.push_back (n); }
    v.resize (GGV); p.resize (GGP); for (auto& q : p) { q.cL.assign (GGCB, 0.f); q.cR.assign (GGCB, 0.f); } dp.resize (GDP);
    dk.assign (GDTR * GDKN, 0); for (int t = 0; t < GDTR; t++) for (int k = 0; k < GDKN; k++) dk[(size_t) (t * GDKN + k)] = GDKP[k].def;
    for (int q = 0; q < 4; q++) { std::vector<float> a ((size_t) GDPL, 0.f); a[0] = 16; dpat.push_back (a); dgap.push_back (std::vector<uint8_t> (GDST, 0)); }
    dsm.resize (GDTR);
    for (int k = 0; k < 64; k++) { iGN[k] = IJ ("gn", k); iGQ[k] = IJ ("gq", k); iGV[k] = IJ ("gv", k); iGC[k] = IJ ("gc", k); iGP[k] = IJ ("gp", k); iGT[k] = IJ ("gt", k); }
    const char* K5[5] = { "_add", "_chaos", "_ghost", "_roll", "_hum" }, *K2[5] = { "pp", "rpan", "rcut", "rpit", "rdec" };
    for (int t = 0; t < GDTR; t++) { for (int k = 0; k < 5; k++) { iDL5[t][k] = pidx ("dl" + std::to_string (t + 1) + K5[k]); iDL2[t * 5 + k] = pidx ("dl" + std::to_string (t + 1) + "_" + K2[k]); } }
    { const char* KL[7] = { "on", "trk", "dst", "shp", "syn", "hz", "dep" }; int q = 0; for (int i = 1; i <= 4; i++) for (auto k : KL) iKL[q++] = pidx ("dr_l" + std::to_string (i) + k); }
  }
  static int p2 (double n) { int m = 1; while (m < n) m <<= 1; return m; }
  void fxInit() { dM = p2 (std::ceil (sr * 1.1)) - 1; dBL.assign ((size_t) dM + 1, 0.f); dBR.assign ((size_t) dM + 1, 0.f); dW = 0; dT = sr * 0.3; dTg = dT;
    dLpL = dLpR = dHpL = dHpR = 0; mM = p2 (std::ceil (sr * 0.024)) - 1; mBL.assign ((size_t) mM + 1, 0.f); mBR.assign ((size_t) mM + 1, 0.f); mW = 0; mYL = mYR = 0; for (int k = 0; k < 4; k++) mApL[k] = mApR[k] = 0; mA = mB = 0; mDL = mDR = 1; mFL = mFR = 0;
    rM = p2 (std::ceil (2399 * 1.65 * sr / 48000) + 8) - 1; for (int k = 0; k < 4; k++) rB[k].assign ((size_t) rM + 1, 0.f); rW = 0; for (int k = 0; k < 4; k++) { rLen[k] = 0; rLp[k] = 0; } rG = 0.7; rDmp = 0.5; rSz = -1;
    rPM = p2 (std::ceil (sr * 0.09)) - 1; rPB.assign ((size_t) rPM + 1, 0.f); rPre = 0; rAM = p2 (std::ceil (400 * sr / 48000) + 4) - 1; rA1.assign ((size_t) rAM + 1, 0.f); rA2.assign ((size_t) rAM + 1, 0.f); rAW = 0; rA1L = (int) jround (142 * sr / 48000); rA2L = (int) jround (379 * sr / 48000);
    cAtk = 1 - std::exp (-1 / (0.002 * sr)); cRel = 1 - std::exp (-1 / (0.12 * sr)); fxOk = 1; }
  template <class E> void fxPrep (E& e) { if (! fxOk) fxInit(); const auto& S = e.S; const auto& P = e.P; const double spb = 60 / std::max (20.0, e.bpm) * sr;
    fxDrive = S[I::gd_drive]; fxComp = S[I::gd_comp]; fxDuck = S[I::gd_duck]; dTg = std::min ((double) dM - 8, std::max (16.0, GDDT[(int) clamp (toI32 (P[I::gd_dtime]), 0, 6)] * spb)); dFb = S[I::gd_dfb]; const double tn = S[I::gd_dtone];
    dLpc = 1 - std::exp (-TAU * (900 + tn * tn * 11000) / sr); dHpc = 1 - std::exp (-TAU * (60 + (1 - tn) * 420) / sr); dMix = S[I::gd_dmix];
    const double sz = S[I::gd_rsize]; if (std::abs (sz - rSz) > 0.004) { rSz = sz; const double sc = (0.35 + sz * 1.3) * sr / 48000; double la = 0; for (int i = 0; i < 4; i++) { rLen[i] = (int32_t) std::min ((double) rM - 2, jround (GDVB[i] * sc)); la += rLen[i]; } la /= 4; rG = std::pow (10.0, -3 * la / ((0.25 + sz * 3.6) * sr)); }
    rDmp = 1 - std::exp (-TAU * (1500 + (1 - S[I::gd_rdamp]) * 12000) / sr); rPre = (int) std::min ((double) rPM - 2, jround (S[I::gd_rpre] * 0.001 * sr)); rMix = S[I::gd_rmix];
    mType = (int) clamp (toI32 (P[I::gd_mtype]), 0, 2); mDep = S[I::gd_mdepth]; mFb = S[I::gd_mfb]; mMix = S[I::gd_mmix]; const int cyc = GDMR[(int) clamp (toI32 (P[I::gd_mrate]), 0, 6)];
    if (cyc > 0) { const double ph = e.beat / cyc; mPh = ph - std::floor (ph); mInc = e.bpm / 60 / sr / cyc; } else mInc = 0.3 / sr; }
  void dfx() { const double* F = fxIn; double dL = F[0], dR = F[1]; const double dv = fxDrive; if (dv > 0.002) { const double g = 1 + dv * 5, n = 1 / (1 + dv * 1.6); dL = std::tanh (dL * g) * n; dR = std::tanh (dR * g) * n; }
    const double a = std::max (std::abs (dL), std::abs (dR)); double ce = cEnv; ce += (a > ce ? cAtk : cRel) * (a - ce); cEnv = ce;
    const double cm = fxComp; if (cm > 0.002 && ce > 0.2) { const double gr = (0.2 + (ce - 0.2) * 0.25) / ce, g = 1 - cm * (1 - gr); dL *= g; dR *= g; } if (cm > 0.002) { const double mk = 1 + cm * 0.6; dL *= mk; dR *= mk; }
    double oL_ = dL, oR_ = dR; if (fxHold <= 0) { dlim (oL_, oR_); return; } fxHold--;
    const double mL = F[6], mR = F[7]; if (mL != 0 || mR != 0 || mYL > 1e-6 || mYL < -1e-6) { if ((mK++ & 7) == 0) { mPh += mInc * 8; mPh -= std::floor (mPh); const double lL = 0.5 - 0.5 * std::cos (TAU * mPh), lR = 0.5 - 0.5 * std::cos (TAU * (mPh + 0.25)), dpp = mDep;
        if (mType == 1) { const double fL = 160 * std::pow (2.0, lL * dpp * 5), fR = 160 * std::pow (2.0, lR * dpp * 5), tL = std::tan (PI * std::min (0.45 * sr, fL) / sr), tR = std::tan (PI * std::min (0.45 * sr, fR) / sr); mA = (tL - 1) / (tL + 1); mB = (tR - 1) / (tR + 1); }
        else if (mType == 0) { mDL = (0.00025 + dpp * 0.0055 * lL) * sr + 1; mDR = (0.00025 + dpp * 0.0055 * lR) * sr + 1; } else { mDL = (0.007 + dpp * 0.008 * lL) * sr; mDR = (0.007 + dpp * 0.008 * lR) * sr; } }
      double yL, yR; const double wM = mMix;
      if (mType == 1) { double xL_ = mL + mFL * mFb, xR_ = mR + mFR * mFb; for (int k = 0; k < 4; k++) { const double y1 = mA * xL_ + mApL[k]; mApL[k] = xL_ - mA * y1; xL_ = y1; const double y2 = mB * xR_ + mApR[k]; mApR[k] = xR_ - mB * y2; xR_ = y2; } mFL = std::tanh (xL_); mFR = std::tanh (xR_); yL = (mL + xL_) * 0.7; yR = (mR + xR_) * 0.7; }
      else { const int M = mM, w = mW; const double rl = w - mDL, rrr = w - mDR; const int il = (int) std::floor (rl), ir = (int) std::floor (rrr); const double fl = rl - il, fr = rrr - ir;
        const double dl = mBL[(size_t) (il & M)] + (mBL[(size_t) ((il + 1) & M)] - mBL[(size_t) (il & M)]) * fl, dr = mBR[(size_t) (ir & M)] + (mBR[(size_t) ((ir + 1) & M)] - mBR[(size_t) (ir & M)]) * fr, fb = mType == 0 ? mFb : mFb * 0.25;
        mBL[(size_t) w] = (float) (mL + std::tanh (dl * fb)); mBR[(size_t) w] = (float) (mR + std::tanh (dr * fb)); mW = (w + 1) & M; yL = (mL + dl) * 0.7; yR = (mR + dr) * 0.7; }
      mYL = yL; oL_ += mL * (1 - wM) + yL * wM; oR_ += mR * (1 - wM) + yR * wM; }
    const double dkk = 1 - fxDuck * std::min (1.0, ce * 4);
    const int M = dM, w = dW; dT += (dTg - dT) * 0.0006; const double rp = w - dT; const int i0 = (int) std::floor (rp); const double fr = rp - i0;
    const double yL = dBL[(size_t) (i0 & M)] + (dBL[(size_t) ((i0 + 1) & M)] - dBL[(size_t) (i0 & M)]) * fr, yR = dBR[(size_t) (i0 & M)] + (dBR[(size_t) ((i0 + 1) & M)] - dBR[(size_t) (i0 & M)]) * fr, fb = dFb;
    dLpL += (yR * fb - dLpL) * dLpc; dLpR += (yL * fb - dLpR) * dLpc; dHpL += (dLpL - dHpL) * dHpc; dHpR += (dLpR - dHpR) * dHpc;
    dBL[(size_t) w] = (float) ((F[4] + F[5]) * 0.7 + std::tanh (dLpL - dHpL)); dBR[(size_t) w] = (float) std::tanh (dLpR - dHpR); dW = (w + 1) & M;
    const int PM = rPM, pw = rAW; rPB[(size_t) (pw & PM)] = (float) ((F[2] + F[3]) * 0.5 + (yL + yR) * 0.12); double x = rPB[(size_t) ((pw - rPre) & PM)];
    { const int AM = rAM; const double d1 = rA1[(size_t) ((pw - rA1L) & AM)], v1 = x + d1 * 0.6; rA1[(size_t) (pw & AM)] = (float) v1; x = d1 - v1 * 0.6; const double d2 = rA2[(size_t) ((pw - rA2L) & AM)], v2 = x + d2 * 0.6; rA2[(size_t) (pw & AM)] = (float) v2; x = d2 - v2 * 0.6; } rAW = pw + 1;
    const int RM_ = rM, rw = rW; const double dm = rDmp, g = rG;
    const double y0 = rB[0][(size_t) ((rw - rLen[0]) & RM_)], y1 = rB[1][(size_t) ((rw - rLen[1]) & RM_)], y2 = rB[2][(size_t) ((rw - rLen[2]) & RM_)], y3 = rB[3][(size_t) ((rw - rLen[3]) & RM_)];
    rLp[0] += (y0 - rLp[0]) * dm; rLp[1] += (y1 - rLp[1]) * dm; rLp[2] += (y2 - rLp[2]) * dm; rLp[3] += (y3 - rLp[3]) * dm; const double hs = (rLp[0] + rLp[1] + rLp[2] + rLp[3]) * 0.5;
    rB[0][(size_t) (rw & RM_)] = (float) (x + (rLp[0] - hs) * g); rB[1][(size_t) (rw & RM_)] = (float) (-x + (rLp[1] - hs) * g); rB[2][(size_t) (rw & RM_)] = (float) (x * 0.7 + (rLp[2] - hs) * g); rB[3][(size_t) (rw & RM_)] = (float) (-x * 0.7 + (rLp[3] - hs) * g); rW = rw + 1;
    const double vL = (y0 + y2 * 0.6 - y3 * 0.3) * 0.9, vR = (y1 + y3 * 0.6 - y2 * 0.3) * 0.9;
    oL_ += (yL * dMix + vL * rMix) * dkk; oR_ += (yR * dMix + vR * rMix) * dkk; dlim (oL_, oR_); }
  void dlim (double l, double r) { fxL = l; fxR = r; }
  void scan() { int a = 0; for (auto& q : v) if (q.act) { a = 1; break; } vAny = a; a = 0; for (auto& q : p) if (q.act) { a = 1; break; } pAny = a; a = 0; for (auto& q : dp) if (q.act) { a = 1; break; } dAny = a; }
  void setDKit (const std::vector<double>& a) { for (size_t k = 0; k < (size_t) (GDTR * GDKN) && k < a.size(); k++) dk[k] = std::isfinite (a[k]) ? a[k] : 0; int u = 0; for (int t = 0; t < GDTR; t++) if (toI32 (dk[(size_t) (t * GDKN)]) == 46) u |= 1 << t; xtUse = u; }
  void setDPat (int vi, const std::vector<double>& a) { vi = (int) clamp (vi, 0, 3); auto& d = dpat[(size_t) vi]; std::fill (d.begin(), d.end(), 0.f); for (size_t k = 0; k < (size_t) GDPL && k < a.size(); k++) d[k] = (float) (std::isfinite (a[k]) ? a[k] : 0); if (! (d[0] >= 1)) d[0] = 16; dGaps (vi); }
  void dGaps (int vi) { const auto& d = dpat[(size_t) vi]; const int L = dlen (vi); auto& gp = dgap[(size_t) vi];
    for (int s = 0; s < L; s++) { int o = 0; for (int t = 0; t < GDTR && ! o; t++) { const int b = GDH + (t * GDST + s) * GDSF; if (d[(size_t) b] > 0 || d[(size_t) (b + 5)] >= 1) o = 1; } docc[s] = (uint8_t) o; }
    for (int s = 0; s < L; s++) { int g = 0; for (int k = 1; k < L; k++) { if (docc[(s + k) % L]) break; g++; } gp[(size_t) s] = (uint8_t) std::min (255, g); } }
  void setDSmp (int t, const std::vector<float>& a, double r) { t = (int) clamp (t, 0, GDTR - 1); dsm[(size_t) t] = a; dsr[t] = r > 0 ? r : 44100; }
  void setDChain (const std::vector<double>& a) { std::vector<int> c; for (double x : a) if (c.size() < 64) c.push_back ((int) clamp (toI32 (x), 0, 3)); dch = c.empty() ? std::vector<int> { 0 } : c; }
  int dlen (int vi) const { return (int) clamp (toI32 (dpat[(size_t) vi][0]), 1, GDST); }
  void clear() { for (auto& q : v) q.act = 0; for (auto& q : p) { q.act = 0; std::fill (q.cL.begin(), q.cL.end(), 0.f); std::fill (q.cR.begin(), q.cR.end(), 0.f); } for (auto& q : dp) { q.act = 0; if (! q.cL.empty()) { std::fill (q.cL.begin(), q.cL.end(), 0.f); std::fill (q.cR.begin(), q.cR.end(), 0.f); } } std::fill (cap[0].begin(), cap[0].end(), 0.f); std::fill (cap[1].begin(), cap[1].end(), 0.f); }
  double hm (double h, int mode, const double* in, int ni) const { if (mode == 1 && ni > 0) { const double k = h - 1, q = std::floor (k / ni); return std::pow (2.0, (in[(int) (k - q * ni)] + 12 * q) / 12); } if (mode == 2) return std::pow (2.0, std::fmod (h - 1, 7.0)); if (mode == 3) return std::pow (h, 1.37); return h; }
  // ---- reloj y nodos (una vez por bloque) ----
  template <class E> void block (E& e, int N) { const auto& P = e.P; const auto& S = e.S; const double dt = N / sr; const int pop = (int) clamp (toI32 (P[I::gg_pop]), 1, GGN); const double mo = S[I::gg_motion], fl = std::exp (-6 * dt); time += dt;
    if (P[I::gg_on] < 1 && ! nAct && ! pAct) { cnt = 0; return; }
    for (int i = 0; i < pop; i++) { auto& n = nd[(size_t) i]; n.fl *= fl; if (mo > 0) { n.vx += (R.next() - 0.5) * mo * 4 * dt; n.vy += (R.next() - 0.5) * mo * 4 * dt; const double dm = 1 - std::min (1.0, 1.5 * dt); n.vx *= dm; n.vy *= dm; n.x += n.vx * dt; n.y += n.vy * dt;
        if (n.x < 0) { n.x = -n.x; n.vx = -n.vx; } else if (n.x > 1) { n.x = 2 - n.x; n.vx = -n.vx; } if (n.y < 0) { n.y = -n.y; n.vy = -n.vy; } else if (n.y > 1) { n.y = 2 - n.y; n.vy = -n.vy; } }
      n.e = std::min (1.0, std::hypot (n.vx, n.vy) / 0.35); }
    { const int sy = toI32 (P[I::gg_msync]); if (sy < 8) mph = frac (e.beat / SYNCB[sy]); else mph = frac (mph + dt * S[I::gg_mhz]); mEff = clamp (S[I::gg_morph] + S[I::gg_mdep] * 0.5 * std::sin (TAU * mph), 0, 1); }
    if (P[I::gg_on] < 1) { cnt = 0; return; }
    dmode = 0;
    if (P[I::gg_fol] >= 1 && P[I::ar_on] >= 1) return;
    const double prob = S[I::gg_prob];
    if (toI32 (P[I::gg_trig]) == 0) { double pos = cnt; const double rate = std::max (0.05, S[I::gg_rate]); while (pos < N) { const int o = (int) std::floor (pos); if (R.next() < prob) fire (e, o); pos += sr / rate * (0.72 + R.next() * 0.64); } cnt = pos - N; return; }
    const double step = GGDIV[(int) clamp (toI32 (P[I::gg_div]), 0, 9)], dB = N * e.bpm / 60 / sr, b0 = e.beat, sw = S[I::gg_swing], ratp = S[I::gg_ratp]; const int rat = toI32 (P[I::gg_ratch]);
    if (P[I::gg_seq] >= 1) { const int len = (int) clamp (toI32 (P[I::gg_slen]), 1, 64); const bool per = P[I::gg_snode] >= 1;
      const int sd = toI32 (P[I::gg_sdir]); const double rtp = S[I::gg_rtp]; const int rtn = (int) clamp (toI32 (P[I::gg_rtn]), 2, 8); const double rtv = S[I::gg_rtv], skp = S[I::gg_skp]; const bool fill = P[I::gg_fill] >= 1; const int sevo = toI32 (P[I::gg_sevo]);
      for (long long idx = (long long) std::floor (b0 / step) - 2; (idx - 1) * step < b0 + dB; idx++) { const long long cyc = (long long) std::floor ((double) idx / len); const int raw = (int) (((idx % len) + len) % len); const double ss = toI32 (P[I::gg_sseed]) + (sevo > 0 ? std::floor (idx * step / (4 * sevo)) * 7919 : 0);
        int pos = raw; if (sd == 1) pos = len - 1 - raw; else if (sd == 2 && len > 1) { const long long m = 2 * len - 2, t = ((idx % m) + m) % m; pos = (int) (t < len ? t : m - t); } else if (sd == 3) pos = (int) std::floor (gqH (ss, (double) idx, 1) * len);
        const double tb = idx * step + ((idx & 1) ? sw * step * 0.5 : 0) + toI32 (P[iGN[pos]]) / 100.0 * step; if (tb < b0 || tb >= b0 + dB) continue; int val = toI32 (P[iGQ[pos]]);
        if (P[iGV[pos]] >= 1) { const double r = gqH (toI32 (P[I::gg_sseed]) + (double) cyc * 131, pos, 7); val = r < 0.45 ? 0 : r < 0.68 ? 1 : r < 0.8 ? 2 : r < 0.9 ? 3 : r < 0.97 ? 4 : 5; } spos = pos; if (! val) continue;
        const int c = toI32 (P[iGC[pos]]); bool ok = true; if (c >= 1 && c <= 9) { const int* AB = GQAB[c - 1]; ok = ((cyc % AB[1]) + AB[1]) % AB[1] == AB[0] - 1; } else if (c == 10) ok = fill; else if (c == 11) ok = ! fill; else if (c == 12) ok = pre; else if (c == 13) ok = ! pre; else if (c == 14) ok = cyc == 0; else if (c == 15) ok = cyc != 0;
        const int prc = toI32 (P[iGP[pos]]); if (ok && prc < 100) ok = gqH (ss, (double) idx, 2) * 100 < prc; if (ok && skp > 0 && gqH (ss, (double) idx, 3) < skp) ok = false; if ((c >= 1 && c <= 11) || prc < 100) pre = ok; if (! ok) continue;
        const int o = (int) clamp (jround ((tb - b0) / dB * N), 0, N - 1); int k = val >= 3 ? val - 1 : 1; if (k == 1 && rtp > 0 && gqH (ss, (double) idx, 4) < rtp) k = 2 + (int) std::floor (gqH (ss, (double) idx, 5) * (rtn - 1));
        lk = toI32 (P[iGT[pos]]); for (int j = 0; j < k; j++) { const double g = k > 1 && rtv != 0 ? std::max (0.08, 1 - std::abs (rtv) * (rtv > 0 ? (double) j / (k - 1) : 1 - (double) j / (k - 1))) : 1; fire (e, o + (int) jround (j * step / k / dB * N), (val == 2 ? 1.8 : 1) * g, per ? pos : -1); } lk = 0; } return; }
    for (long long idx = (long long) std::floor (b0 / step) - 1; idx * step < b0 + dB; idx++) { const double tb = idx * step + ((idx & 1) ? sw * step * 0.5 : 0); if (tb < b0 || tb >= b0 + dB) continue;
      const int o = (int) clamp (jround ((tb - b0) / dB * N), 0, N - 1); if (R.next() >= prob) continue;
      int k = 1; if (rat > 1 && R.next() < ratp) k = 2 + (int) std::floor (R.next() * (rat - 1)); for (int j = 0; j < k; j++) fire (e, o + (int) jround (j * step / k / dB * N)); } }
  template <class E> void fire (E& e, int o, double acc = 1, int fn = -1) { const auto& P = e.P; const auto& S = e.S; const int pop = (int) clamp (toI32 (P[I::gg_pop]), 1, GGN), ni = fn >= 0 ? fn % pop : rr % pop; auto& n = nd[(size_t) ni]; const int id = ni + 1; if (fn < 0) rr = (rr + 1) % 1000003; n.fl = 1;
    double lo = 1e9; for (int q = 0; q < e.chordN; q++) if (e.chord[q] < lo) lo = e.chord[q];
    const double rootN = ((toI32 (P[I::gg_rsrc]) == 1 || lo > 1e8) ? P[I::gg_rnote] : lo) + 12 * toI32 (P[I::gg_roct]) + lk, rootHz = mtof (rootN);
    const double area = n.size, me = n.e, amp = acc * (0.018 + area * 0.035 + me * S[I::gg_motion] * 0.045) / std::sqrt (std::max (1.0, std::min ((double) pop, 24.0) / 8)), pan = clamp (n.x * 2 - 1, -0.95, 0.95);
    if (P[I::gg_gr] >= 1) grain (e, id, ni, n, amp, pan, rootN, o);
    if (P[I::gg_gl] >= 1) patch (e, id, rootHz, rootN, pan, amp, std::max (me, area * 0.5), o);
    evt++; }
  template <class E> void grain (E& e, int id, int ni, GGNode& n, double amp, double pan, double rootN, int o) { const auto& P = e.P; const auto& S = e.S; GGVoice* vp = nullptr; for (auto& q : v) if (! q.act) { vp = &q; break; } if (! vp) return; auto& vv = *vp;
    const double dur = std::max (0.035, S[I::gg_dur] / 1000 * (0.75 + gg01 (id + ni) * 0.5)); const int nn = e.chordN > 0 ? e.chordN : 1; const double note = fN >= 0 ? fN : (e.chordN > 0 ? e.chord[id % nn] + lk : rootN), oct = fN >= 0 ? 0 : jround (((1 - n.y) - 0.5) * 2 * toI32 (P[I::gg_oct])) * 12, f = mtof (note + oct);
    vv.act = 1; vv.wait = o; vv.age = 0; vv.len = std::max (2.0, jround (dur * sr)); vv.att = std::max (1.0, jround (std::min (S[I::gg_atk] / 1000, dur * 0.22) * sr)); const double a = std::max (0.001, amp);
    vv.env = 1e-4; vv.kA = std::pow (a / 1e-4, 1 / vv.att); vv.kD = std::pow (1e-4 / a, 1 / std::max (1.0, vv.len - vv.att)); vv.f = f; vv.gm = 1; vv.gk = 0;
    { const double gt = S[I::gg_glide]; if (gt > 0.5 && glF > 0 && gg01 (id * 977 + evt * 131 + 29) < S[I::gg_glp]) { vv.gm = glF / f; vv.gk = std::exp (-4 / (gt * 0.001 * sr)); } glF = f; }
    vv.r1 = std::pow (2.0, (gg01 (id * 3) - 0.5) * 10 / 1200); vv.r2 = std::pow (2.0, S[I::gg_det]); vv.fmD = f * S[I::gg_fm] * 0.075;
    vv.ph1 = 0; vv.ph2 = 0; vv.phm = 0; vv.wave = toI32 (P[I::gg_wave]); ggPan (pan, pg, 0); vv.gL = pg[0]; vv.gR = pg[1]; vv.nz = amp * S[I::gg_nz] * 1.6; vv.nh = 0; vv.nph = 0; vv.nstep = 2 / std::pow (2.0, std::max (2, toI32 (P[I::gg_crush]))); { const uint32_t h = ggHash (id * 977 + evt); vv.nx = h ? h : 1; } }
  GGSub* sub (GGPatch& q, int ty, double f, double t, double d, double a, bool soft, double sweep, double atk = 0) { if (q.n >= GGS) return nullptr; GGSub& s = q.s[q.n++]; const double bS = q.bS ? q.bS : 1; if (bS > 1 && d < 0.06) d *= bS; if (q.bo != 0 && d >= 0.06 && ty != 2 && ty != 3 && ty != 7) f *= std::pow (2.0, q.bo);
    s.ty = ty; s.t0 = std::max (0.0, jround (t * sr)); s.d = std::max (1.0, jround (d * sr)); s.a = a; s.soft = soft ? 1 : 0;
    s.f = std::min (sr * 0.42, std::max (10.0, f)); s.kS = sweep != 0 ? std::pow (std::min (sr * 0.42, std::max (10.0, f * sweep)) / s.f, 1 / s.d) : 1; s.ph = 0; s.fmF = 0; s.fmD = 0; s.mph = 0; s.amF = 0; s.amph = 0; s.pe = 0; s.penv = 0; s.pk = 1; for (auto& z : s.z) z = 0; s.fold = 0; s.back = 0; s.sl = 1; s.nh = 0; s.nph = 0;
    if (soft) { s.att = std::max (1.0, jround (std::min ((atk != 0 ? atk : 0.004) * sr, s.d * 0.25))); const double aa = std::max (2e-4, a); s.env = 1e-4; s.kA = std::pow (aa / 1e-4, 1 / s.att); s.kD = std::pow (1e-4 / aa, 1 / std::max (1.0, s.d - s.att)); s.hd = jround (q.bh * sr); s.d += s.hd; } else { s.att = 0; s.env = a; s.hd = 0; }
    const double end = s.t0 + s.d; if (end > q.life) q.life = end; return &s; }
  template <class E> void patch (E& e, int id, double rootHz, double rootN, double basePan, double amp, double energy, int o) { const auto& P = e.P; const auto& S = e.S; GGPatch* pp = nullptr; for (auto& q : p) if (! q.act) { pp = &q; break; } if (! pp) return; GGPatch& q = *pp;
    const int mode = toI32 (P[I::gg_gmode]); const double mut = S[I::gg_mut], div = S[I::gg_divr], cx = S[I::gg_cx]; const int pal = toI32 (P[I::gg_pal]); const uint32_t base = ggHash (id);
    uint32_t code = base; if (mode == 1) code = ggHash (base + std::floor (evt * mut * 7) * 7919); else if (mode == 2) code = ggHash (base + std::floor (energy * 31) * 3571); else if (mode == 3) code = ggHash (base + std::floor (time * 2) * 1013); else if (mode == 4) code = ggHash (base + evt * 31337);
    int family = pal == 2 ? (int) (12 + code % 8) : (int) (code % (uint32_t) (pal == 1 ? 20 : 12)); GRng Rr (code + std::floor (div * 10000)); const int sA = toI32 (P[I::gg_styA]), sB = toI32 (P[I::gg_styB]);
    if (sA || sB) { const int fa = sA ? sA - 1 : family, fb = sB ? sB - 1 : family; family = Rr.next() < mEff ? fb : fa; }
    if (Rr.next() > S[I::gg_gprob]) return;
    const double hMax = std::max (2.0, jround (S[I::gg_harm])), harm = 1 + std::floor (Rr.next() * hMax), harm2 = 1 + std::floor (Rr.next() * hMax), dur = std::max (0.002, S[I::gg_mdur] / 1000) * (0.35 + Rr.next() * (0.8 + div));
    const double burst = std::max (1.0, jround (1 + (toI32 (P[I::gg_burst]) - 1) * (family == 8 || family == 0 || mode == 4 ? 1 : Rr.next() * cx))), level = std::max (0.0003, amp * S[I::gg_glev] * 2.4), st = S[I::gg_st];
    const double panV = clamp (basePan * st + (Rr.next() - 0.5) * st * 0.7, -1, 1), col = S[I::gg_col]; const int hmode = toI32 (P[I::gg_hmode]);
    int ni = 0; for (int k = 0; k < e.chordN; k++) ints[ni++] = e.chord[k] - (rootN - 12 * toI32 (P[I::gg_roct])); for (int k = 1; k < ni; k++) { const double x = ints[k]; int j = k - 1; while (j >= 0 && ints[j] > x) { ints[j + 1] = ints[j]; j--; } ints[j + 1] = x; }
    auto H = [&] (double h) { return hm (h, hmode, ints, ni); }; const double f1 = rootHz * H (harm), f2 = rootHz * H (harm2); const bool soft = cx > 0.6; const double crush = jround (S[I::gg_crush]);
    q.act = 1; q.wait = o; q.age = 0; q.life = 0; q.n = 0; q.cap0 = -1; q.lev = level; for (auto& z : q.z) z = 0; fam = family;
    ggBiq (q.bc, 0, col < 0.33 ? 0 : col > 0.67 ? 1 : 2, std::min (sr * 0.43, std::max (30.0, rootHz * (2 + col * hMax))), 1 + cx * 18, sr); q.steps = std::pow (2.0, crush - 1); q.drv = 1 + cx * 5; ggPan (panV, pg, 0); q.gL = pg[0]; q.gR = pg[1]; q.cOn = 0; std::fill (q.cL.begin(), q.cL.end(), 0.f); std::fill (q.cR.begin(), q.cR.end(), 0.f); q.cW = 0;
    auto at = [&] (double i) { return i * (dur / burst) * (0.4 + Rr.next() * 0.8); };
    auto osc = [&] (int ty, double f, double t, double d, double a, double sw) { return sub (q, ty, f, t, d, a, soft, sw); };
    auto noise = [&] (double f, double t, double d, double a, double qq) { GGSub* s = sub (q, 3, f, t, d, a, false, 0); if (s) { ggBiq (s->bc, 0, 2, std::min (sr * 0.42, s->f), qq, sr); s->hold = 0.05 + col * 0.9; s->nstep = 2 / std::pow (2.0, std::max (2.0, crush)); const uint32_t h = ggHash (code + q.n * 131); s->nx = h ? h : 1; } return s; };
    auto click = [&] (double t, double a) { return sub (q, 2, 100, t, 0.0015, a, false, 0); };
    if (family == 0) { for (int i = 0; i < burst; i++) { const double t = at (i); click (t, 1 - i / burst * 0.55); } }
    else if (family == 1) { for (int i = 0; i < burst; i++) { const double t = at (i); osc (0, f1, t, dur / burst, 0.8, 0); } }
    else if (family == 2) { for (int i = 0; i < burst; i++) { const double t = at (i); osc (1, f1, t, std::min (0.008, dur / burst), 0.55, 0); } }
    else if (family == 3) { for (int i = 0; i < burst; i++) { const double t = at (i); noise (f1, t, std::min (0.014, dur / burst), 0.8, 8 + cx * 35); } }
    else if (family == 4 || family == 10) { GGSub* s = osc (0, f1, 0, dur, 0.65, 0); if (s) { s->fmF = f2; s->fmD = f1 * (family == 4 ? 0.15 + cx * 1.6 : 0.4 + cx * 2); } }
    else if (family == 5) { GGSub* s = osc (0, f1, 0, dur, 0.7, 0); const double r = Rr.next(); if (s) s->amF = rootHz * (1 + std::floor (r * 8)); }
    else if (family == 6) { const double r1 = Rr.next(), r2 = Rr.next(); osc (r1 > 0.5 ? 0 : 1, f1, 0, dur, 0.7, r2 > 0.5 ? std::max (0.125, harm2 / harm) : std::min (8.0, harm2 / harm)); }
    else if (family == 7) { osc (0, f1, 0, dur, 0.5, 0); const double r = Rr.next(); osc (0, f1 * (1 + (r - 0.5) * 0.018 * div), 0, dur, 0.5, 0); }
    else if (family == 8) { for (int i = 0; i < burst; i++) { const double t = at (i); osc (i % 2 ? 1 : 0, rootHz * H (1 + std::fmod (i, hMax)), t, std::min (0.006, dur / burst), 0.6, 0); } }
    else if (family == 9) { noise (f1, 0, dur, 0.55, 3 + cx * 12); osc (0, rootHz, 0, dur, 0.55, 0); }
    else if (family == 11) { osc (0, rootHz * 0.5, 0, dur, 0.7, 0); osc (0, std::min (sr * 0.42, rootHz * H (hMax)), 0, std::min (0.008, dur), 0.4, 0); }
    else if (family == 12) { for (int i = 0; i < burst; i++) { const double r = Rr.next(), t = at (i), a = 0.3 + Rr.next() * 0.6; osc (1, rootHz * H (1 + std::floor (r * hMax)), t, std::min (0.004, dur / burst), a, 0); } }
    else if (family == 13) { osc (4, f1, 0, dur * 2, 0.6, 0.125); osc (0, f1 * 0.5, 0, dur * 2, 0.4, 0.125); }
    else if (family == 14) { click (0, 1); noise (f1 * 2, 0, 0.003, 0.7, 2); q.cOn = 1; q.cD = clamp (jround (sr / (rootHz * H (harm))), 16, GGCB - 8); q.cFb = 0.93 - (1 - cx) * 0.1; q.cEnd = jround ((dur * 6 + 0.2) * sr); }
    else if (family == 15) { const int vi = (int) std::floor (Rr.next() * 5); noise (GG_FORM[vi][0], 0, dur, 0.7, 12); noise (GG_FORM[vi][1], 0, dur, 0.5, 14); osc (0, f1, 0, dur, 0.25, 0); }
    else if (family == 16) { GGSub* s = sub (q, 5, f1, 0, dur, 0.6, true, 0); if (s) s->fold = 1.5 + cx * 6; }
    else if (family == 17) { const double sl = std::max (0.008, dur / burst), back = 0.05 + Rr.next() * 0.4; for (int i = 0; i < burst; i++) { GGSub* s = sub (q, 6, 100, i * sl, sl, 0.9, false, 0); if (s) { s->back = jround (back * sr); s->sl = std::max (8.0, jround (sl * sr)); } } }
    else if (family == 18) { const double nb = std::min ((double) GGS - 4, burst * 2); for (int i = 0; i < nb; i++) { const double r = Rr.next(), t = at (i) * 0.5; sub (q, 0, rootHz * H (1 + std::floor (r * hMax)), t, std::max (0.01, dur / burst * 1.5), 0.35, true, 0); } }
    else { osc (1, std::min (sr * 0.42, rootHz * H (hMax) * 2), 0, dur, 0.5, 0.02); osc (0, rootHz, 0, dur, 0.3, 0.5); }
    if (cx > 0.35 && family != 3) { if (Rr.next() < cx) { const double r = Rr.next(); noise (rootHz * H (1 + std::floor (r * hMax)), dur * 0.18, dur * 0.45, 0.25 + cx * 0.3, 4 + cx * 22); } }
    if (cx > 0.72 && family != 14) { const double r = Rr.next(); q.cOn = 1; q.cD = std::max (1.0, jround ((0.002 + r * 0.025) * sr)); q.cFb = 0.06 + cx * 0.18; q.cEnd = jround (0.22 * sr); }
    q.life = std::max (q.life, q.cOn ? q.cEnd : 0.0) + jround (0.05 * sr); }
  // ===== DRUMS: secuenciador =====
  template <class E> void dblock (E& e, int N) { if (dq.capacity() < 512) dq.reserve (512); if (! dq.empty()) { if (std::abs (e.beat - rqB) > 1e-6) dq.clear(); else { const int pn = blkN; const double g0 = cgid, c0 = cq0; blkN = N; size_t w = 0; for (size_t i = 0; i < dq.size(); i++) { DQ a = dq[i]; a.o -= pn; if (a.o < N) { cgid = a.gid; cq0 = a.q0; dfire (e, a.t, std::max (0, a.o), a.vel, a.pit, a.dm, a.cut, a.fm, a.sv, a.so, a.th); } else dq[w++] = a; } dq.resize (w); cgid = g0; cq0 = c0; } } blkN = N; rqB = e.beat + N * e.bpm / 60 / sr; { const double fl = std::exp (-9.0 * N / sr); for (int i = 0; i < GDTR; i++) nd[(size_t) i].fl *= fl; } const auto& P = e.P; const auto& S = e.S;
    const double step = GDDIV[(int) clamp (toI32 (P[I::gd_div]), 0, 5)], dB = N * e.bpm / 60 / sr, b0 = e.beat, sw = S[I::gd_swing]; const bool fill = P[I::gd_fill] >= 1; const int seed = toI32 (P[I::gd_seed]); const double vam = S[I::gd_vary];
    const int play = toI32 (P[I::gd_play]); std::vector<int>* chp = &dch; if (play < 4) { dch1.assign (1, play); chp = &dch1; } const auto& ch = *chp; long long T = 0; for (int x : ch) T += dlen (x);
    const int bar = play < 4 ? (int) clamp (toI32 (P[I::gd_bar]), 0, 4) : 0; const int bOff = bar > 0 ? std::min ((bar - 1) * 16, std::max (0, dlen (play) - 1)) : 0; if (bar > 0) T = std::max (1, std::min (16, dlen (play) - bOff));
    acut = P[I::gd_acut] >= 1 ? 1 : 0; rcut = (P[I::gd_rcut] >= 1 || acut) ? 1 : 0;
    { const double g[5] = { S[I::dl_add], S[I::dl_chaos], S[I::dl_ghost], S[I::dl_roll], S[I::dl_hum] }; for (int t = 0; t < GDTR; t++) { int a = 0; for (int k = 0; k < 5; k++) { const double x = clamp (g[k] + S[iDL5[t][k]], -1, 1); LV[t * 6 + k] = x; if (x != 0) a = 1; } LV[t * 6 + 5] = a; } hasLv = true; static const int EV[5] = { 1, 2, 4, 8, -1 }; lev = EV[(int) clamp (toI32 (P[I::dl_evo]), 0, 4)]; }
    { const double g2[5] = { S[I::dl_pp], S[I::dl_rpan], S[I::dl_rcut], S[I::dl_rpit], S[I::dl_rdec] }; int any = 0; for (int t = 0; t < GDTR; t++) for (int k = 0; k < 5; k++) { const double x = clamp (g2[k] + S[iDL2[t * 5 + k]], 0, 1); L2[t * 5 + k] = x; if (x > 0) any = 1; } lv2a = any; if (! hasPp) { hasPp = true; std::fill (ppS, ppS + GDTR, (int8_t) 0); lvh = 0; lvPan = 0; } }
    { bool any = false; for (int t = 0; t < GDTR; t++) { const double v = clamp (S[I::dl_rfl] + S[(size_t) (I::dl1_rfl + t)], 0.0, 1.0); rfA[t] = v; if (v > 0) any = true; } rfOn = any; const int m = toI32 (S[I::dl_rfll]), r = toI32 (S[I::dl_rflr]), mk = m * 4 + r; if (mk != rfMk) { rfMk = mk; static const int LL[4] = { 2, 4, 8, 16 }; rfLn = 0; for (int i = 0; i < 4; i++) if ((m >> i) & 1) rfLs[rfLn++] = LL[i]; if (! rfLn) { rfLs[0] = 4; rfLn = 1; } rfRn = 0; if (r & 1) rfRm[rfRn++] = 0.9; if (r & 2) rfRm[rfRn++] = -0.9; if (! rfRn) { rfRm[0] = 0; rfRn = 1; } } }
    klBlock (e, N);
    const double sps = step / dB * N, thA = S[I::gd_throw]; const auto& K = dk; fxPrep (e);
    for (long long idx = (long long) std::floor (b0 / step) - 2; (idx - 1) * step < b0 + dB; idx++) { const long long cyc = (long long) std::floor ((double) idx / (double) T), r = idx - cyc * T; size_t j = 0; long long acc = 0; while (j < ch.size() - 1 && r >= acc + dlen (ch[j])) { acc += dlen (ch[j]); j++; }
      const int vi = ch[j]; const int s = (int) (r - acc) + bOff; const auto& A = dpat[(size_t) vi]; const int L = dlen (vi); const double swo = (idx & 1) ? sw * step * 0.5 : 0, tb0 = idx * step + swo;
      if (tb0 >= b0 && tb0 < b0 + dB) { dcur = s; dvar = vi; spos = s; }
      if (sbOn && sbMd == 1 && hasRzEv && tb0 >= b0 && tb0 < b0 + dB) rzStep (e, idx, (int) clamp (jround ((tb0 - b0) / dB * N), 0, N - 1)); if (sbOn && sbMd != 1 && ! sbFol && ! sbS.empty()) { const long long sl = sbLen, q = ((idx % sl) + sl) % sl; const double vv = sbS[(size_t) q]; if (vv > 0 && tb0 >= b0 && tb0 < b0 + dB) { const int o = (int) clamp (jround ((tb0 - b0) / dB * N), 0, N - 1); sbFire (e, o, vv); } }
      for (int t = 0; t < GDTR; t++) { if (K[(size_t) (t * GDKN + 22)] >= 1) continue; const int tl = toI32 (A[(size_t) (1 + t)]); long long ss = s, tc = cyc; if (tl > 0 && tl != L && ! bar) { if (ch.size() == 1) { ss = ((idx % tl) + tl) % tl; tc = (long long) std::floor ((double) idx / tl); } else ss = s % tl; }
        const int o0 = GDH + (t * GDST + (int) ss) * GDSF; const double tb = tb0 + A[(size_t) (o0 + 2)] / 100.0 * step; if (tb < b0 || tb >= b0 + dB) continue;
        double vel = A[(size_t) o0], pr = A[(size_t) (o0 + 1)], pit = A[(size_t) (o0 + 3)]; int rk = std::max (1, toI32 (A[(size_t) (o0 + 6)])); double rs = std::max (0.25, (A[(size_t) (o0 + 7)] != 0 && ! std::isnan (A[(size_t) (o0 + 7)])) ? (double) A[(size_t) (o0 + 7)] : 1.0);
        double rv = A[(size_t) (o0 + 8)], rp = A[(size_t) (o0 + 9)], ra = A[(size_t) (o0 + 10)]; int r2 = toI32 (A[(size_t) (o0 + 11)]); double vc = A[(size_t) (o0 + 12)], gt = A[(size_t) (o0 + 13)], dr = A[(size_t) (o0 + 14)]; int ao = toI32 (A[(size_t) (o0 + 15)]); const double fr = A[(size_t) (o0 + 17)];
        const int ax = toI32 (A[(size_t) (o0 + 16)]) - 1; int cnd = toI32 (A[(size_t) (o0 + 4)]); int sv = toI32 (A[(size_t) (o0 + 18)]); const double so = A[(size_t) (o0 + 19)];
        if (A[(size_t) (o0 + 5)] >= 1) { const double ph = (tc & 3) == 3 ? 1.5 : 0.75, h = gqH (seed + (double) tc * 131, (double) (t * 64 + ss), 7);
          if (h < vam * ph * 0.7) { const int kv = (int) std::floor (gqH (seed + (double) tc * 131, (double) (t * 64 + ss), 8) * 6);
            if (! (vel != 0)) { vel = 0.3; pr = 100; if (kv >= 4) { rk = 2; rv = 0.5; } } if (kv & 1) sv += 1 + (kv >> 1);
            else if (kv == 0) vel = 0; else if (kv == 2) { rk = 12; r2 = 2; rs = 2; rv = -0.85; vc = -0.4; } else if (kv == 4) vel *= 0.4; } }
        if (LV[t * 6 + 5] != 0) { const double la = LV[t * 6], lc = LV[t * 6 + 1], lg = LV[t * 6 + 2], lr = LV[t * 6 + 3], lh = LV[t * 6 + 4]; const double lt = lev > 0 ? std::floor ((double) tc / lev) : lev < 0 ? 0 : (double) tc;
          auto hs = [&] (int k) { return gqH (seed + lt * 977 + 31, (double) (t * 64 + ss), 40 + k); }; const int kk = (int) (ss & 15); const double w = kk == 0 ? 1 : kk == 8 ? 0.9 : kk % 4 == 0 ? 0.78 : kk % 2 == 0 ? 0.55 : 0.35;
          if (! (vel > 0)) { const long long TLn = tl > 0 && ! bar ? tl : L; auto on = [&] (long long q) { return A[(size_t) (GDH + (t * GDST + (int) (((q % TLn) + TLn) % TLn)) * GDSF)] > 0; };
            if (la > 0 && hs (0) < la * la * 0.6 * (0.25 + w)) { vel = 0.4 + 0.5 * w * hs (1) + 0.1; pr = 100; cnd = 0; }
            else if (lg > 0 && (on (ss + 1) || on (ss - 1)) && hs (2) < lg * 0.8) { vel = 0.12 + 0.2 * hs (3); pr = 100; cnd = 0; }
            else if (lc > 0 && hs (4) < lc * 0.14) { vel = 0.3 + 0.5 * hs (5); pr = 100; cnd = 0; } }
          else { if (la < 0 && hs (6) < -la * (1.15 - w)) vel = 0; if (lg < 0 && vel < 0.5 && hs (16) < -lg) vel = 0;
            if (vel > 0 && lc > 0 && hs (7) < lc * 0.5) { const int kc = (int) std::floor (hs (8) * 6); if (kc == 0) vel = 0; else if (kc == 1) rk = std::max (rk, 2 + (int) std::floor (hs (9) * 3)); else if (kc == 2) pit += hs (10) < 0.5 ? 12 : -7; else if (kc == 3) vel *= 0.45; else if (kc == 4) sv += 1 + (int) std::floor (hs (11) * 4); else { rk = std::max (rk, 3); r2 = 12; rs = std::max (rs, 1.0); } } }
          if (vel > 0) { if (lr > 0 && rk <= 1 && r2 == 0 && hs (12) < lr * 0.35) { static const int RR[3] = { 2, 3, 4 }; rk = RR[(int) std::floor (hs (13) * 3)]; rv = -0.3; } else if (lr < 0 && (rk > 1 || r2 > 0) && hs (14) < -lr) { rk = 1; r2 = 0; rs = 1; }
            if (lh > 0) vel = clamp (vel * (1 + (hs (15) - 0.5) * lh * 0.9), 0.05, 1.3); } }
        if (rfOn && rfA[t] > 0) { const long long TL = tl > 0 && ! bar ? tl : L; const long long bl = std::min ((long long) 16, TL), qs = (long long) std::floor ((double) bl * 3 / 4), kk = ss % bl, b0s = ss - kk; if (bl >= 4 && kk >= qs) { bool no = false; for (long long q = 0; q < TL && ! no; q++) { const int b = GDH + (t * GDST + (int) q) * GDSF; const double rsq = A[(size_t) (b + 7)]; if (A[(size_t) b] > 0 && ((rsq != 0 ? rsq : 1.0) > 1.001 || toI32 (A[(size_t) (b + 25)]) > 0)) no = true; } if (! no) { const double am = rfA[t]; auto hz = [&] (long long j, int k) { return gqH (seed + (double) tc * 613 + 71, (double) (t * 64 + b0s + j), 60 + k); }; auto on = [&] (long long j) { return A[(size_t) (GDH + (t * GDST + (int) (b0s + j)) * GDSF)] > 0; }; bool cov = false; for (long long j = qs; j < kk && ! cov; j++) if (on (j) && hz (j, 0) < am && hz (j, 1) < 0.5) cov = true; if (cov) vel = 0; else if (vel > 0 && hz (kk, 0) < am) { rk = rfLs[std::min (rfLn - 1, (int) std::floor (hz (kk, 3) * rfLn))]; r2 = 0; rs = hz (kk, 1) < 0.5 ? (double) (bl - kk) : 1.0; rv = rfRm[std::min (rfRn - 1, (int) std::floor (hz (kk, 2) * rfRn))]; ra = 0; vc = 0; pr = 100; cnd = 0; } } } }
        if (! (vel > 0)) continue;
        if (vel < 0.85 && gqH (vi * 131 + t, (double) ss, 12) > S[I::gd_dens] * 1.02) continue;
        if ((rk > 1 || r2 > 0) && gqH (vi * 131 + t, (double) ss, 11) > S[I::gd_rolls] * 1.02) { rk = 1; r2 = 0; rs = 1; }
        bool ok = true; if (cnd >= 1 && cnd <= 9) { const int* AB = GQAB[cnd - 1]; ok = ((tc % AB[1]) + AB[1]) % AB[1] == AB[0] - 1; } else if (cnd == 10) ok = fill; else if (cnd == 11) ok = ! fill; else if (cnd == 12) ok = dpre[t] != 0; else if (cnd == 13) ok = ! dpre[t]; else if (cnd == 14) ok = tc == 0; else if (cnd == 15) ok = tc != 0;
        if (ok && pr < 100) ok = gqH (seed + 977, (double) (idx * 8 + t), 2) * 100 < pr; if ((cnd >= 1 && cnd <= 11) || pr < 100) dpre[t] = ok ? 1 : 0; if (! ok) continue;
        const int o = (int) clamp (jround ((tb - b0) / dB * N), 0, N - 1); cgid = ++dgid;
        double* Hh = hT; int Q = 0;
        if (r2 > 0 && (rk != r2 || rs > 1)) { const double a = std::max (1, rk), z = std::max (1, r2);
          if (rs >= 3) { const int n = (int) jround (rs); for (int jj = 0; jj < n && Q < 150; jj++) { const double u = n > 1 ? (double) jj / (n - 1) : 1, rt0 = a * std::pow (z / a, u); int rt = GDRATE[0]; for (int c : GDRATE) if (std::abs (std::log (c / rt0)) < std::abs (std::log (rt / rt0))) rt = c; for (int h = 0; h < rt && Q < 150; h++) Hh[Q++] = jj + (double) h / rt; } }
          else { double x = 0; while (x < rs - 1e-6 && Q < 150) { Hh[Q++] = x; x += 1 / (a * std::pow (z / a, x / rs)); } } }
        else for (int q = 0; q < rk; q++) { const double x = (double) q / rk; double u = x; if (ra > 0) u = 1 - std::pow (1 - x, 1 + ra * 2); else if (ra < 0) u = std::pow (x, 1 - ra * 2); Hh[Q++] = u * rs; }
        { const int bm = toI32 (A[(size_t) (o0 + 25)]); if (bm > 0) { const int nb = (int) clamp ((double) toI32 (A[(size_t) (o0 + 26)]), 2, 64); const double R = 0.8, hh = (nb - 1) / 2.0; double Dw[64]; double tot = 0; for (int k = 0; k < nb; k++) { const double w = bm == 1 ? std::pow (R, (double) k) : bm == 2 ? std::pow (R, (double) (nb - 1 - k)) : std::pow (R, hh - std::abs (k - hh)); Dw[k] = w; tot += w; } Q = 0; double xb = 0; for (int k = 0; k < nb && Q < 150; k++) { Hh[Q++] = xb; xb += Dw[k] / tot * rs; } } }
        static const int GDVWL[8] = { 0, -2, -3, -4, 4, 2, 8, 16 };
        const double pc = A[(size_t) (o0 + 21)]; const int vt = toI32 (A[(size_t) (o0 + 27)]), vi = toI32 (A[(size_t) (o0 + 28)]); const int vw = toI32 (A[(size_t) (o0 + 22)]); const double vwl = GDVWL[(int) clamp ((double) toI32 (A[(size_t) (o0 + 23)]), 0, 7)], vwd = A[(size_t) (o0 + 24)];
        const double v0 = rv > 0 ? 1 - rv : 1, v1 = rv < 0 ? 1 + rv : 1, th = A[(size_t) (o0 + 20)] + thA * clamp ((dgap[(size_t) vi][(size_t) ss] - 1) / 4.0, 0, 1);
        for (int q = 0; q < Q; q++) { const double u = Q > 1 ? (double) q / (Q - 1) : 1, uu = vc >= 0 ? std::pow (u, 1 + vc * 3) : 1 - std::pow (1 - u, 1 - vc * 3), g = std::max (0.04, (v0 + (v1 - v0) * uu) * (vw > 0 && vwd > 0 ? 1 - vwd * (1 - gdWave (vw, vwl > 0 ? Hh[q] / vwl : vwl < 0 ? Hh[q] / std::max (rs, 1e-9) * -vwl : Hh[q] / std::max (rs, 1e-9), q)) : 1));
          const double sp = (q < Q - 1 ? Hh[q + 1] - Hh[q] : (Q > 1 ? Hh[q] - Hh[q - 1] : rs)) * sps; const int odd = q & 1, tt = ax >= 0 && ax < GDTR && odd ? ax : t; cq0 = q == 0 ? 1 : 0;
          const double cutv = gt > 0 ? std::max (48.0, jround (sp * gt)) : (acut && P[I::gd_ctail] >= 1 && Q > 1 && q == Q - 1 ? std::max (48.0, jround (sp)) : 0);
          dfire (e, tt, o + (int) jround (Hh[q] * sps), vel * (vt == 1 ? 1.0 : g), pit + (pc != 0 && Q > 1 ? rp * (Q - 1) * (pc >= 0 ? std::pow (u, 1 + pc * 3) : 1 - std::pow (1 - u, 1 - pc * 3)) : rp * q) + (ao && odd ? 12 * jsign (ao) : 0), std::pow (2.0, -dr * 2 * u), cutv, (fr != 0 ? std::pow (2.0, -fr * 4 * u) : 1.0) * (vt != 0 ? std::pow (2.0, (vi != 0 ? -std::min (1.0, g) : std::min (1.0, g) - 1) * 6) : 1.0), sv, so, q == Q - 1 ? th : 0); } } } }
  template <class E> void klBlock (E& e, int N) { const auto& P = e.P; const auto& S = e.S; if (! kmInit) { kmInit = true; for (int t = 0; t < GDTR; t++) { kmCut[t] = 1; kmRes[t] = 0; kmPit[t] = 0; kmDec[t] = 1; kmGL[t] = 1; kmGR[t] = 1; kmDrv[t] = 0; } for (int i = 0; i < 4; i++) { klPh[i] = 0; klC[i] = 0; } klAny = 0; }
    const int* J = iKL; const int was = klAny; int any = 0;
    for (int t = 0; t < GDTR; t++) { kmCut[t] = 1; kmRes[t] = 0; kmPit[t] = 0; kmDec[t] = 1; kmDrv[t] = 0; kmLv[t] = 1; kmPn[t] = 0; }
    static const double BT[9] = { 0, 0.25, 0.5, 1, 2, 4, 8, 16, 32 }; for (int i = 0; i < 4; i++) { const int o = i * 7; if (P[J[o]] < 1) continue; const double dep = S[J[o + 6]]; if (dep == 0) continue; any = 1; const int sy = toI32 (P[J[o + 4]]); double ph;
      if (sy > 0) ph = frac (e.beat / BT[sy]); else { const double np = klPh[i] + S[J[o + 5]] * N / sr; if (np >= 1) klC[i]++; klPh[i] = frac (np); ph = klPh[i]; } const int sh = toI32 (P[J[o + 3]]); const double cyc = sy > 0 ? std::floor (e.beat / BT[sy]) : klC[i];
      double vv = sh == 0 ? std::sin (ph * TAU) : sh == 1 ? 1 - 4 * std::abs (ph - 0.5) : sh == 2 ? ph * 2 - 1 : sh == 3 ? 1 - ph * 2 : sh == 4 ? (ph < 0.5 ? 1 : -1) : (gg01 (cyc * 7919 + i * 131) * 2 - 1); vv *= dep;
      const int tr = toI32 (P[J[o + 1]]), ds = toI32 (P[J[o + 2]]); for (int t = 0; t < GDTR; t++) { if (tr > 0 && t != tr - 1) continue;
        if (ds == 0) kmCut[t] *= std::pow (2.0, vv * 4); else if (ds == 1) kmRes[t] += vv * 0.5; else if (ds == 2) kmPit[t] += vv * 12; else if (ds == 3) kmDec[t] *= std::pow (2.0, vv * 1.6); else if (ds == 4) kmLv[t] *= std::max (0.0, 1 + vv); else if (ds == 5) kmPn[t] += vv; else kmDrv[t] += vv * 0.6; } }
    for (int t = 0; t < GDTR; t++) { const double pp = clamp (kmPn[t], -1, 1); kmGL[t] = kmLv[t] * (pp > 0 ? 1 - pp : 1); kmGR[t] = kmLv[t] * (pp < 0 ? 1 + pp : 1); }
    klAny = any; if (! any && ! was) return; const auto& K = dk;
    for (auto& q : dp) { if (! q.act || q.ft < 0) continue; const int t = q.trk, b = t * GDKN, ft = q.ft; const double fm = (q.fm0 != 0 ? q.fm0 : 1) * kmCut[t], rs = clamp (K[(size_t) (b + 12)] + kmRes[t], 0, 1);
      if (ft == 3) { if (fm >= 1) { q.bc[0] = 1; q.bc[1] = 0; q.bc[2] = 0; q.bc[3] = 0; q.bc[4] = 0; } else ggBiq (q.bc, 0, 0, std::min (sr * 0.45, std::max (60.0, 16000 * fm)), 3, sr); } else ggBiq (q.bc, 0, ft, std::min (sr * 0.45, std::max (30.0, K[(size_t) (b + 11)] * fm)), ft == 2 ? 0.6 + rs * 16 : -3 + rs * 24, sr);
      q.drv = 1 + clamp (K[(size_t) (b + 13)] + kmDrv[t], 0, 1) * 9; } }
  void sbSet (const std::vector<double>& a, const std::vector<double>* s, int len, int md = 0) { sbOn = a.size() > 0 && a[0] >= 1; sbFol = a.size() > 1 && a[1] >= 1; sbTrk = a.size() > 2 ? toI32 (a[2]) : 0; sbQ.assign (a.size() > 3 ? a.begin() + 3 : a.end(), a.end()); if (sbQ.size() < 16) sbQ.resize (16, 0.0);
    if (s) { sbS.assign (s->begin(), s->end()); sbLen = std::max (1, len); } if (! sbOn && hasSbV) sbV.act = 0; sbMd = md == 1 ? 1 : 0; if (! (sbOn && sbMd == 1)) rzStop(); }
  template <class E> void sbFire (E& e, int o, double vel) { if (sbQ.empty()) return; if (! hasSbV) { hasSbV = true; sbV = SubBass(); } auto& vv = sbV; const auto& Q = sbQ;
    vv.wait = o; vv.pend = 1; vv.nvel = std::min (1.3, vel); vv.nfb = 55 * std::pow (2.0, (e.drKeyOff + Q[0] * 12 + Q[1]) / 12); if (! vv.act) { vv.age = 0; vv.env = 0; vv.fb = vv.nfb; } vv.act = 1; }
  // ===== un golpe de la pista t =====
  template <class E> void dfire (E& e, int t, int o, double vel, double pit, double dm = 1, double cut = 0, double fm = 1, int sv = 0, double so = 0, double th = 0) { if (blkN > 0 && o >= blkN) { if (dq.size() < 512) dq.push_back (DQ { t, o, vel, pit, dm, cut, fm, sv, so, th, cgid, cq0 }); return; }
    if (sbOn && sbMd != 1 && t == sbTrk && cq0 != 0) { if (sbFol) sbFire (e, o, vel); if (hasSbV && sbV.act) sbV.dw = o; }
    if (e.drKeyOff != 0 && t < GDTR) { const int mm = toI32 (dk[(size_t) (t * GDKN)]); if (mm != 46) { pit += e.drKeyOff; fm *= std::pow (2.0, e.drKeyOff / 12); } }
    lvPan = 0; eRc = e.rcF.data(); double rcv = t < 8 ? 1 : 0; if (klAny && t < GDTR) { pit += kmPit[t]; dm *= kmDec[t]; fm *= kmCut[t]; }
    if (lv2a && t < GDTR) { const int o5 = t * 5; const double hb = ++lvh; auto h = [&] (int k) { return gg01 (hb * 7919 + t * 131 + k * 977 + 3); }; const double pp = L2[o5], rp = L2[o5 + 1], rc = L2[o5 + 2], ri = L2[o5 + 3], rd = L2[o5 + 4];
      if (t < 8) rcv = rc > 0 ? std::pow (2.0, -h (1) * rc * 7.5) : 1; if (ri > 0) pit += jround ((h (2) - 0.5) * 2 * ri * 12); if (rd > 0) dm *= std::pow (2.0, (h (3) - 0.5) * 2 * rd * 1.6);
      double pn = 0; if (pp > 0) { ppS[t] = ppS[t] > 0 ? -1 : 1; pn += ppS[t] * pp; } if (rp > 0) pn += (h (4) - 0.5) * 2 * rp; lvPan = pn; }
    e.dsHit (t, o, vel);
    if (toI32 (dk[(size_t) (t * GDKN)]) == 46) { if (rcv > 0) e.rcF[(size_t) t] = rcv; hasXtq = true; if (xtq.size() < 512) xtq.push_back (XtEv { xtT + std::max (0, o), (double) t, vel, pit, dm, fm, lvPan, cgid, cq0, cut }); if (t < GGN) nd[(size_t) t].fl = 1; evt++; return; }
    const auto& K = dk; const int b = t * GDKN; GGPatch* pp_ = nullptr; for (auto& q : dp) if (! q.act) { pp_ = &q; break; }
    if (! pp_) { double ba = -1; for (auto& q : dp) if (q.wait <= 0 && q.age > ba) { ba = q.age; pp_ = &q; } if (! pp_) return; } GGPatch& p_ = *pp_;
    const int m = (int) clamp (toI32 (K[(size_t) b]), 0, GD_MACHN - 1); const double rnd = K[(size_t) (b + 16)], hv = rnd > 0 && gg01 (dhit * 7919 + t * 131 + 17) < rnd ? 1 + std::fmod (dhit, 9973) : 0; dhit++;
    const uint32_t code = ggHash ((double) toI32 (K[(size_t) (b + 15)]) * 7919 + t * 104729 + 12345 + hv * 31337 + sv * 7777.0); GRng& R = dR; R.x = code ? code : 1;
    const bool key = e.P[I::gd_key] >= 1; double nn = m == 45 ? K[(size_t) (b + 1)] + pit : jround (K[(size_t) (b + 1)] + pit);
    if (key && ! e.drKeyOn && e.chordN > 0 && m != 45) { double best = 99, bn = nn; for (int q = 0; q < e.chordN; q++) { const double pc = std::fmod (std::fmod (jround (e.chord[q]), 12) + 12, 12); for (double d : { -12.0, 0.0, 12.0 }) { const double c = nn - std::fmod (std::fmod (nn, 12) + 12, 12) + pc + d, dd = std::abs (c - nn); if (dd < best || (dd == best && c < bn)) { best = dd; bn = c; } } } nn = bn; }
    auto HQ = [&] (double h) { if (! key) return h; double bq = 1; for (int c : GDHQ) if (std::abs (c - h) < std::abs (bq - h)) bq = c; return bq; };
    const double rootHz0 = mtof (clamp (nn, 0, 127)), dur0 = std::max (0.003, K[(size_t) (b + 2)] / 1000 * dm), burst0 = std::max (1, toI32 (K[(size_t) (b + 3)])), harm = HQ (std::max (1, toI32 (K[(size_t) (b + 4)]))), harm2 = HQ (std::max (1, toI32 (K[(size_t) (b + 5)]))), hMax = std::max (2.0, std::max (harm, harm2));
    const double cx = K[(size_t) (b + 6)], col = K[(size_t) (b + 7)], div = col; const bool soft = K[(size_t) (b + 9)] >= 1; const int crush = toI32 (K[(size_t) (b + 14)]);
    GGPatch& p = p_;
    p.act = 1; p.gid = cgid; p.q0 = cq0; p.wait = std::max (0, o); p.age = 0; p.life = 0; p.n = 0; p.cap0 = -1; for (auto& z : p.z) z = 0; p.cOn = 0; p.cW = 0; p.trk = t; p.ck = toI32 (K[(size_t) (b + 21)]); p.st = 0; p.fo = 1; p.cut = cut; p.rcf = rcv;
    p.vr = std::min (1.5, K[(size_t) (b + 19)] + th * 0.9); p.dl = std::min (1.5, K[(size_t) (b + 20)] + th * 1.1); p.mf = clamp (K[(size_t) (b + 27)], 0, 1); p.bS = std::pow (2.0, clamp (K[(size_t) (b + 28)], 0, 1) * 2.3); p.bh = clamp (K[(size_t) (b + 29)], 0, 0.4); p.bo = jround (clamp (K[(size_t) (b + 30)], -3, 3));
    p.lev = std::pow (clamp (vel, 0, 1.5), 1.3) * K[(size_t) (b + 17)]; const int ft = toI32 (K[(size_t) (b + 10)]); p.ft = ft; p.fm0 = klAny && t < GDTR ? fm / kmCut[t] : fm;
    if (ft == 3 && fm >= 1) { p.bc[0] = 1; p.bc[1] = 0; p.bc[2] = 0; p.bc[3] = 0; p.bc[4] = 0; } else if (ft == 3) ggBiq (p.bc, 0, 0, std::min (sr * 0.45, std::max (60.0, 16000 * fm)), 3, sr); else ggBiq (p.bc, 0, ft, std::min (sr * 0.45, std::max (30.0, K[(size_t) (b + 11)] * fm)), ft == 2 ? 0.6 + K[(size_t) (b + 12)] * 16 : -3 + K[(size_t) (b + 12)] * 24, sr);
    p.steps = std::pow (2.0, clamp (crush, 2, 16) - 1); p.drv = 1 + clamp (K[(size_t) (b + 13)] + (klAny && t < GDTR ? kmDrv[t] : 0), 0, 1) * 9; ggPan (K[(size_t) (b + 18)] + lvPan, pg, 0); p.gL = pg[0]; p.gR = pg[1];
    auto build = [&] (int family, double dur, double burst, double lg, double rootHz) { const int n0 = p.n; const double f1 = rootHz * harm, f2 = rootHz * harm2;
      auto at = [&] (double i) { return i * (dur / burst) * (0.4 + R.next() * 0.8); };
      auto osc = [&] (int ty, double f, double tt, double d, double a, double sw) { return sub (p, ty, f, tt, d, a, soft, sw, 0.0006); };
      auto nz = [&] (double f, double tt, double d, double a, double q, bool sf) { GGSub* s = sub (p, 3, f, tt, d, a, sf, 0, 0.0004); if (s) { ggBiq (s->bc, 0, 2, std::min (sr * 0.42, s->f), q, sr); s->hold = 0.05 + col * 0.95; s->nstep = 2 / std::pow (2.0, std::max (2, crush)); const uint32_t hh = ggHash ((double) code + p.n * 131); s->nx = hh ? hh : 1; } return s; };
      auto noise = [&] (double f, double tt, double d, double a, double q) { return nz (f, tt, d, a, q, soft); };
      auto click = [&] (double tt, double a) { return sub (p, 2, 100, tt, 0.0015, a, false, 0); };
      auto H = HQ;
      if (family == 45) { const auto& SB = dsm[(size_t) t]; if (SB.size() > 1) { const double nb = std::max (1.0, burst), rt0 = dsr[t] / sr * std::pow (2.0, (nn - 60) / 12), st0 = clamp (cx, 0, 0.95) * SB.size();
          for (int i = 0; i < nb; i++) { GGSub* s = sub (p, 7, 1000, nb > 1 ? i * dur / nb : 0, nb > 1 ? std::max (0.004, dur / nb * 1.02) : dur, 0.9 * (1 - i / nb * 0.3), soft, 0, 0.0006); if (s) { s->rt = rt0; s->bi = t; s->ph = st0; s->sp0 = st0; } } } }
      else if (family == 0) { for (int i = 0; i < burst; i++) { const double tt = at (i); click (tt, 1 - i / burst * 0.55); } }
      else if (family == 1) { for (int i = 0; i < burst; i++) { const double tt = at (i); osc (0, f1, tt, dur / burst, 0.8, 0); } }
      else if (family == 2) { for (int i = 0; i < burst; i++) { const double tt = at (i); osc (1, f1, tt, std::max (0.004, std::min (dur, dur / burst)), 0.55, 0); } }
      else if (family == 3) { for (int i = 0; i < burst; i++) { const double tt = at (i); noise (f1 * 4, tt, std::max (0.006, dur / burst), 0.8, 2 + cx * 35); } }
      else if (family == 4 || family == 10) { GGSub* s = osc (0, f1, 0, dur, 0.65, 0); if (s) { s->fmF = f2; s->fmD = f1 * (family == 4 ? 0.15 + cx * 1.6 : 0.4 + cx * 2); } }
      else if (family == 5) { GGSub* s = osc (0, f1, 0, dur, 0.7, 0); if (s) s->amF = rootHz * (1 + std::floor (R.next() * 8)); }
      else if (family == 6) { const double r1 = R.next(), r2 = R.next(); osc (r1 > 0.5 ? 0 : 1, f1, 0, dur, 0.7, r2 > 0.5 ? std::max (0.125, harm2 / harm) : std::min (8.0, harm2 / harm)); }
      else if (family == 7) { osc (0, f1, 0, dur, 0.5, 0); const double r = R.next(); osc (0, f1 * (1 + (r - 0.5) * 0.04 * (0.2 + div)), 0, dur, 0.5, 0); }
      else if (family == 8) { for (int i = 0; i < burst; i++) { const double tt = at (i); osc (i % 2 ? 1 : 0, rootHz * H (1 + std::fmod (i, hMax)), tt, std::max (0.004, std::min (dur, dur / burst)), 0.6, 0); } }
      else if (family == 9) { noise (f1 * 3, 0, dur, 0.55, 1 + cx * 12); osc (0, rootHz, 0, dur, 0.55, 0); }
      else if (family == 11) { osc (0, rootHz * 0.5, 0, dur, 0.7, 0); osc (0, std::min (sr * 0.42, rootHz * H (hMax) * 8), 0, std::min (0.008, dur), 0.4, 0); }
      else if (family == 12) { for (int i = 0; i < burst; i++) { const double r = R.next(), tt = at (i), a = 0.3 + R.next() * 0.6; osc (1, rootHz * H (1 + std::floor (r * hMax)) * 4, tt, std::min (0.004, dur / burst), a, 0); } }
      else if (family == 13) { osc (4, f1, 0, dur * 2, 0.6, 0.125); osc (0, f1 * 0.5, 0, dur * 2, 0.4, 0.125); }
      else if (family == 14) { click (0, 1); noise (f1 * 2, 0, 0.003, 0.7, 2); p.cOn = 1; p.cD = clamp (jround (sr / (rootHz * H (harm))), 16, GGCB - 8); p.cFb = 0.93 - (1 - cx) * 0.1; p.cEnd = jround ((dur * 2.5 + 0.005) * sr); }
      else if (family == 15) { const int vq = (int) std::floor (R.next() * 5); noise (GG_FORM[vq][0], 0, dur, 0.7, 12); noise (GG_FORM[vq][1], 0, dur, 0.5, 14); osc (0, f1, 0, dur, 0.25, 0); }
      else if (family == 16) { GGSub* s = sub (p, 5, f1, 0, dur, 0.6, true, 0, 0.0006); if (s) s->fold = 1.5 + cx * 6; }
      else if (family == 17) { const double sl = std::max (0.008, dur / burst), back = 0.05 + R.next() * 0.4; for (int i = 0; i < burst; i++) { GGSub* s = sub (p, 6, 100, i * sl, sl, 0.9, false, 0); if (s) { s->back = jround (back * sr); s->sl = std::max (8.0, jround (sl * sr)); } } }
      else if (family == 18) { const double nb = std::min ((double) GGS - 4, burst * 2); for (int i = 0; i < nb; i++) { const double r = R.next(); const double tt = at (i) * 0.5; sub (p, 0, rootHz * H (1 + std::floor (r * hMax)) * 2, tt, std::max (0.01, dur / burst * 1.5), 0.35, true, 0); } }
      else if (family == 19) { osc (1, std::min (sr * 0.42, rootHz * H (hMax) * 8), 0, dur, 0.5, 0.02); osc (0, rootHz * 2, 0, dur, 0.3, 0.5); }
      else if (family == 20) { click (0, 0.25 + 0.6 * (1 - col)); const double k0 = 3 + cx * 9; sub (p, 0, rootHz * k0, 0, 0.012 + 0.05 * col, 0.9, true, 1 / k0, 0.0002); sub (p, 0, rootHz, 0, dur, 1, true, 0, 0.0008); }
      else if (family == 21) { sub (p, 0, rootHz * 2, 0, std::min (dur, 0.09) + 0.02, 0.6, true, 0.75, 0.0004); nz (1500 + col * 6500, 0, dur, 0.95, 0.7 + cx * 4, true); if (cx > 0.5) click (0, 0.5); }
      else if (family == 22) { nz (6500 + col * 8000, 0, dur, 0.9, 1.2 + cx * 6, true); GGSub* s = sub (p, 1, rootHz * harm * 4, 0, dur, 0.15 + 0.3 * cx, true, 0, 0.0002); if (s) { s->fmF = rootHz * harm2 * 5.31; s->fmD = s->f * (0.5 + cx * 2); } }
      else if (family == 23) { for (int i = 0; i < 3; i++) nz (1100 + col * 2200, i * (0.007 + cx * 0.006), 0.009, 0.9, 1.8, false); nz (1200 + col * 2400, 0.024, dur, 0.7, 1.4, true); }
      else if (family == 24) { sub (p, 0, rootHz * 0.5, 0, dur, 1, true, 0.5, 0.001); sub (p, 4, rootHz, 0, std::max (0.01, dur * 0.25), 0.15 + 0.3 * cx, true, 0.5, 0.0005); }
      else if (family >= 26) { auto PE = [&] (GGSub* s, double ratio, double ms) { if (s) { s->pe = ratio - 1; s->penv = 1; s->pk = std::exp (-1 / (std::max (0.3, ms) * 0.001 * sr)); } return s; };
        auto SB = [&] (int ty, double f, double tt, double d, double a, double atk) { return sub (p, ty, f, tt, d, a, true, 0, atk != 0 ? atk : 0.0003); };
        if (family == 26) { click (0, 0.2 + 0.5 * (1 - col)); PE (SB (0, rootHz, 0, dur, 1, 0.0004), 4 + cx * 8, 6 + col * 20); if (cx > 0.5) PE (SB (0, rootHz * 2, 0, dur * 0.2, 0.2, 0), 3, 4); }
        else if (family == 27) { PE (SB (0, rootHz, 0, dur, 1, 0.0003), 3 + cx * 4, 3 + col * 6); nz (3500 + col * 4000, 0, 0.004, 0.45, 1, true); }
        else if (family == 28) { PE (SB (0, rootHz, 0, dur, 1, 0.0003), 6 + cx * 6, 5); PE (sub (p, 1, rootHz * 2, 0, std::max (0.004, dur * 0.18), 0.25 + 0.3 * cx, true, 0, 0.0002), 3, 3); click (0, 0.6); }
        else if (family == 29) { GGSub* s = PE (sub (p, 5, rootHz, 0, dur, 0.9, true, 0, 0.0006), 2 + cx * 2, 10); if (s) s->fold = 1.2 + cx * 2.5; }
        else if (family == 30) { PE (SB (0, rootHz * 2, 0, dur * 0.35, 0.7, 0), 1.6 + cx, 8); nz (1800 + col * 5000, 0, dur, 0.95, 0.8 + cx * 2, true); }
        else if (family == 31) { PE (SB (0, rootHz * 8, 0, std::min (dur, 0.04), 0.8, 0), 1.3, 2); nz (2500 + col * 3000, 0, std::min (dur, 0.008), 0.6, 3, true); }
        else if (family == 32) { nz (1200 + col * 6000, 0, dur, 0.9, 0.6 + cx * 2, true); PE (sub (p, 1, rootHz * 2, 0, dur * 0.3, 0.35, true, 0, 0.0003), 2, 6); for (int i = 1; i < std::min (4.0, burst + 1); i++) nz (3000, i * dur * 0.15, 0.003, 0.5, 2, false); }
        else if (family == 33) { nz (1100 + col * 2500, 0, dur, 1, 2.5, true); click (0, 0.5); }
        else if (family == 34) { click (0, 1); SB (0, std::min (sr * 0.4, rootHz * 16), 0, std::min (dur, 0.003), 0.5, 0.0001); }
        else if (family == 35) nz (7000 + col * 6000, 0, dur, 1, 1.5, true);
        else if (family == 36) PE (SB (0, std::min (sr * 0.4, rootHz * 8), 0, dur, 0.8, 0.0002), 1.5, 2);
        else if (family == 37) PE (SB (0, std::min (sr * 0.4, rootHz * 16), 0, dur, 0.8, 0.0001), 4, 2.5);
        else if (family == 38) sub (p, 1, rootHz * 4, 0, dur, 0.8, false, 0);
        else if (family == 39) nz (3000 + col * 8000, 0, dur, 1, 0.7, true);
        else if (family == 40) { GGSub* s = SB (0, std::min (sr * 0.4, rootHz * 8), 0, dur, 0.7, 0.0001); if (s) { s->fmF = s->f * 1.414; s->fmD = s->f * (1 + cx * 3); } }
        else if (family == 41) { PE (SB (0, rootHz * 4, 0, dur, 0.9, 0.0002), 1.5, 2); click (0, 0.3); }
        else if (family == 42) { if (sub (p, 3, 6000 + col * 5000, 0, dur, 0.8, true, 0, std::min (0.012, dur * 0.4))) { GGSub& s = p.s[p.n - 1]; ggBiq (s.bc, 0, 2, std::min (sr * 0.42, s.f), 1.2, sr); s.hold = 0.6 + col * 0.4; s.nstep = 2 / std::pow (2.0, std::max (2, crush)); const uint32_t hh = ggHash ((double) code + 77); s.nx = hh ? hh : 1; } }
        else if (family == 43) { for (int i = 0; i < std::max (2.0, burst); i++) sub (p, 1, rootHz * 4 * (i % 2 ? 2 : 1), i * 0.004, 0.003, 0.7, false, 0); }
        else { nz (8000 + col * 6000, 0, dur, 1, 1.2, true); GGSub* s = SB (1, std::min (sr * 0.4, rootHz * 16), 0, dur * 0.5, 0.12, 0.0001); if (s) { s->fmF = s->f * 1.47; s->fmD = s->f * 2; } } }
      else { sub (p, 0, rootHz * harm * 8, 0, dur, 0.6, true, 0, 0.0002); sub (p, 0, rootHz * harm2 * 12.1, 0, dur * 0.6, 0.4, true, 0, 0.0002); click (0, 0.35 + 0.4 * cx); }
      if (family < 20) { if (cx > 0.35 && family != 3) { if (R.next() < cx) { const double r = R.next(); noise (rootHz * H (1 + std::floor (r * hMax)) * 2, dur * 0.18, dur * 0.45, 0.25 + cx * 0.3, 4 + cx * 22); } }
        if (cx > 0.72 && family != 14 && lg >= 1) { p.cOn = 1; p.cD = std::max (1.0, jround ((0.002 + R.next() * 0.025) * sr)); p.cFb = 0.06 + cx * 0.18; p.cEnd = jround (std::min (0.22, dur * 2 + 0.03) * sr); } }
      if (lg != 1) for (int j = n0; j < p.n; j++) { GGSub& s = p.s[j]; s.env *= lg; s.a *= lg; } };
    build (m, dur0, burst0, 1, rootHz0); if (p.bS > 1) for (int j = 0; j < p.n; j++) { GGSub& q = p.s[j]; if (q.pe != 0) q.pk = std::pow (q.pk, 1 / p.bS); }
    { const int L = toI32 (K[(size_t) (b + 23)]) - 1; if (L >= 0 && L < 20 && K[(size_t) (b + 24)] > 0) { const double cd = std::max (0.002, K[(size_t) (b + 25)] / 1000), cr = std::min (sr * 0.2, rootHz0 * std::pow (2.0, toI32 (K[(size_t) (b + 26)]) - 2)); const int cp = p.cOn; const double cdd = p.cD, cf = p.cFb, ce = p.cEnd; build (L, cd, 3, K[(size_t) (b + 24)], cr); if (cp) { p.cOn = cp; p.cD = cdd; p.cFb = cf; p.cEnd = ce; } } }
    if (so > 0) { const double off = jround (so * dur0 * sr); for (int j = 0; j < p.n; j++) { GGSub& s = p.s[j]; if (off <= s.t0) { s.t0 -= off; continue; } const double k = off - s.t0; s.t0 = 0; if (k >= s.d) { s.d = 0; continue; } s.d -= k;
        if (s.soft) { if (k < s.att) { s.env *= std::pow (s.kA, k); s.att -= k; } else { s.env = std::max (1e-4, s.a) * std::pow (s.kD, k - s.att); s.att = 0; } } if (s.kS != 1) s.f *= std::pow (s.kS, k); if (s.ty == 7) s.ph += k * s.rt; if (s.pe != 0) s.penv *= std::pow (s.pk, k); } }
    { const double sw = K[(size_t) (b + 8)]; if (sw != 0) for (int j = 0; j < p.n; j++) { GGSub& s = p.s[j]; if (s.ty == 0 || s.ty == 1 || s.ty == 4 || s.ty == 5 || s.ty == 7) { const double rr_ = std::pow (2.0, sw * 5), fe = std::min (sr * 0.42, std::max (10.0, s.f * rr_)); s.kS *= std::pow (fe / s.f, 1 / s.d); } } }
    if (p.cOn) { if (p.cL.empty()) { p.cL.assign (GGCB, 0.f); p.cR.assign (GGCB, 0.f); } else { std::fill (p.cL.begin(), p.cL.end(), 0.f); std::fill (p.cR.begin(), p.cR.end(), 0.f); } }
    p.life = std::max (p.life, p.cOn ? p.cEnd : 0.0) + jround (0.01 * sr); if (so > 0) p.life = std::max (64.0, p.life - jround (so * dur0 * sr)); if (t < GGN) nd[(size_t) t].fl = 1; evt++; fam = m; }
  // ===== una muestra de un patch =====
  void pRun (GGPatch& p) { if (p.cap0 < 0) p.cap0 = capW; const double n = p.age; double x = 0;
    for (int j = 0; j < p.n; j++) { GGSub& s = p.s[j]; if (n < s.t0) continue; const double k = n - s.t0; if (k >= s.d) continue; double g = s.env, y = 0;
      if (s.soft) s.env *= k < s.att ? s.kA : k < s.att + s.hd ? 1 : s.kD;
      if (s.ty == 2) { y = k == 0 ? 1 : k == 1 ? -1 : k == 2 ? 0.5 : k == 3 ? -0.3 : 0; }
      else if (s.ty == 3) { s.nph += s.hold; if (s.nph >= 1) { s.nph -= 1; uint32_t q = s.nx; q ^= q << 13; q ^= q >> 17; q ^= q << 5; s.nx = q; s.nh = clamp (jround ((s.nx / 4294967296.0 * 2 - 1) / s.nstep) * s.nstep, -1, 1); }
        const double* c = s.bc; double* z = s.z; const double xi = s.nh; y = c[0] * xi + c[1] * z[0] + c[2] * z[1] - c[3] * z[2] - c[4] * z[3]; z[1] = z[0]; z[0] = xi; z[3] = z[2]; z[2] = y; }
      else if (s.ty == 7) { const auto& Bf = dsm[(size_t) s.bi]; if (! Bf.empty()) { const double ps = s.ph; const int i0 = toI32 (ps); if (i0 < (int) Bf.size() - 1) { y = Bf[(size_t) i0] + ((double) Bf[(size_t) i0 + 1] - Bf[(size_t) i0]) * (ps - i0); const double rem = s.d - k; if (rem < 96) y *= rem / 96; } s.ph = ps + s.rt * s.f / 1000; if (s.kS != 1) s.f *= s.kS; } }
      else if (s.ty == 6) { const auto& L = cap[0]; const auto& Rr = cap[1]; const double kk = std::fmod (k, s.sl); const int rp = toI32 (p.cap0 - s.back + kk) & GGCM; const double fe = std::min (1.0, std::min (kk, s.sl - kk) / 96); y = ((double) L[(size_t) rp] + Rr[(size_t) rp]) * 0.5 * fe; }
      else { double fi = s.f; if (s.pe != 0) { fi *= 1 + s.pe * s.penv; s.penv *= s.pk; } if (s.fmD != 0) { fi += s.fmD * std::sin (TAU * s.mph); s.mph += s.fmF / sr; s.mph -= std::floor (s.mph); }
        const double dt = std::min (0.5, std::abs (fi) / sr); y = s.ty == 0 ? std::sin (TAU * s.ph) : s.ty == 1 ? ggOsc (3, s.ph, dt) : s.ty == 4 ? ggOsc (1, s.ph, dt) : std::sin (s.fold * std::sin (TAU * s.ph));
        s.ph += fi / sr; s.ph -= std::floor (s.ph); if (s.kS != 1) s.f *= s.kS;
        if (s.amF != 0) { g += 0.5 * (s.amph < 0.5 ? 1 : -1); s.amph += s.amF / sr; s.amph -= std::floor (s.amph); } }
      x += y * g; }
    x *= p.lev; { const double* c = p.bc; double* z = p.z; const double y = c[0] * x + c[1] * z[0] + c[2] * z[1] - c[3] * z[2] - c[4] * z[3]; z[1] = z[0]; z[0] = x; z[3] = z[2]; z[2] = y; x = y; }
    x = jround (std::tanh (clamp (x, -1, 1) * p.drv) * p.steps) / p.steps;
    double oL_ = x * p.gL, oR_ = x * p.gR;
    if (p.cOn && n < p.cEnd) { const int w = p.cW, r = (w - (int) p.cD) & GGCBM; const double dl = p.cL[(size_t) r], dr = p.cR[(size_t) r]; p.cL[(size_t) w] = (float) (oL_ + dl * p.cFb); p.cR[(size_t) w] = (float) (oR_ + dr * p.cFb); p.cW = (w + 1) & GGCBM; oL_ += dl; oR_ += dr; }
    pl = oL_; pr = oR_; if (++p.age >= p.life) p.act = 0; }
  // ===== una muestra: graba la entrada, suena granos, patches y batería =====
  void step (double inL, double inR) { cap[0][(size_t) capW] = (float) inL; cap[1][(size_t) capW] = (float) inR; capW = (capW + 1) & GGCM;
    double gL_ = 0, gR_ = 0, xL_ = 0, xR_ = 0; int nA = 0, pA = 0;
    if (vAny != 0) for (int i = 0; i < GGV; i++) { GGVoice& vv = v[(size_t) i]; if (! vv.act) continue; nA++; if (vv.wait > 0) { vv.wait--; continue; }
      if (vv.gk > 0) { vv.gm = 1 + (vv.gm - 1) * vv.gk; if (std::abs (vv.gm - 1) < 1e-5) { vv.gm = 1; vv.gk = 0; } } const double vf = vv.f * vv.gm;
      const double m = std::sin (TAU * vv.phm); vv.phm += vf * 0.5 / sr; if (vv.phm >= 1) vv.phm -= std::floor (vv.phm);
      const double fi = vf + vv.fmD * m, d1 = std::min (0.5, std::abs (fi * vv.r1) / sr), d2 = std::min (0.5, std::abs (fi * vv.r2) / sr);
      double s = ggOsc (vv.wave, vv.ph1, d1) + ggOsc (vv.wave, vv.ph2, d2); vv.ph1 += fi * vv.r1 / sr; vv.ph1 -= std::floor (vv.ph1); vv.ph2 += fi * vv.r2 / sr; vv.ph2 -= std::floor (vv.ph2);
      if (vv.nz > 0) { vv.nph += 0.97; if (vv.nph >= 1) { vv.nph -= 1; uint32_t q = vv.nx; q ^= q << 13; q ^= q >> 17; q ^= q << 5; vv.nx = q; vv.nh = clamp (jround ((vv.nx / 4294967296.0 * 2 - 1) / vv.nstep) * vv.nstep, -1, 1); } s += vv.nh * vv.nz; }
      const double y = s * vv.env; gL_ += y * vv.gL; gR_ += y * vv.gR; vv.env *= vv.age < vv.att ? vv.kA : vv.kD; if (++vv.age >= vv.len) vv.act = 0; }
    if (pAny != 0) for (int i = 0; i < GGP; i++) { GGPatch& q = p[(size_t) i]; if (! q.act) continue; pA++; if (q.wait > 0) { q.wait--; continue; } pRun (q); xL_ += pl; xR_ += pr; }
    double dvL_ = 0, dvR_ = 0, ddL_ = 0, ddR_ = 0, bL = 0, bR = 0, mL = 0, mR = 0;
    if (dAny != 0) for (int i = 0; i < GDP; i++) { GGPatch& q = dp[(size_t) i]; if (! q.act) continue; pA++; if (q.wait > 0) { q.wait--; continue; }
      if (! q.st) { q.st = 1; if (q.rcf > 0 && eRc != nullptr) eRc[q.trk] = q.rcf; if (rcut && q.q0 != 0) for (int j = 0; j < GDP; j++) { GGPatch& u = dp[(size_t) j]; if (&u != &q && u.act && ! u.st && u.trk == q.trk && u.gid < q.gid) u.act = 0; }
        for (int j = 0; j < GDP; j++) { GGPatch& u = dp[(size_t) j]; if (&u != &q && u.act && u.st && u.fo >= 1 && (u.trk == q.trk || (q.ck > 0 && u.ck == q.ck))) u.fo = 0.999; } }
      if (q.cut > 0 && q.age >= q.cut && q.fo >= 1) q.fo = 0.999;
      double f = 1; if (q.fo < 1) { q.fo -= 0.012; if (q.fo <= 0) { q.act = 0; continue; } f = q.fo; }
      pRun (q); const double oL2 = pl * GDO * f, oR2 = pr * GDO * f, mf = q.mf; if (ins) { const int ti = q.trk * 2; tB[ti] += oL2 * (1 - mf); tB[ti + 1] += oR2 * (1 - mf); } else { bL += oL2 * (1 - mf); bR += oR2 * (1 - mf); } mL += oL2 * mf; mR += oR2 * mf; dvL_ += oL2 * q.vr; dvR_ += oR2 * q.vr; ddL_ += oL2 * q.dl; ddR_ += oR2 * q.dl; }
    if (xtap) { const auto& K = dk; for (int t = 0; t < GDTR; t++) { if (! ((xtUse >> t) & 1)) continue; double l = xtap[t * 2][xi], r = xtap[t * 2 + 1][xi]; if (l == 0 && r == 0) continue; const int b = t * GDKN; const double g = K[(size_t) (b + 17)] * GDO * 1.4, mf = clamp (K[(size_t) (b + 27)], 0, 1); l *= g; r *= g; pA++;
        if (ins) { tB[t * 2] += l * (1 - mf); tB[t * 2 + 1] += r * (1 - mf); } else { bL += l * (1 - mf); bR += r * (1 - mf); } mL += l * mf; mR += r * mf; dvL_ += l * K[(size_t) (b + 19)]; dvR_ += r * K[(size_t) (b + 19)]; ddL_ += l * K[(size_t) (b + 20)]; ddR_ += r * K[(size_t) (b + 20)]; } }
    { sbY = 0; sbYL = 0; sbYR = 0; if (sbMd != 1 && hasSbV && sbV.act) { SubBass& sv = sbV; const auto& Q = sbQ;
      if (sv.dw >= 0) { if (sv.dw-- == 0) sv.dkA = 1; } if (sv.wait > 0) sv.wait--; else if (sv.pend) { sv.pend = 0; sv.e0 = sv.env; sv.age = 0; sv.fb = sv.nfb; sv.vt = sv.nvel; sv.hasVt = true; }
      if (! sv.pend || sv.age > 0) { const double a = sv.age, at = std::max (1.0, Q[2] * sr / 1000), ho = Q[3] * sr / 1000; double g; if (a < at) g = sv.e0 + (1 - sv.e0) * a / at; else if (a < at + ho) g = 1; else g = std::exp (-(a - at - ho) / (std::max (5.0, Q[4]) * sr / 1000));
        sv.env = g; sv.age++; const double f = sv.fb * std::pow (2.0, Q[5] * std::exp (-a / (std::max (1.0, Q[6]) * sr / 1000)) / 12); sv.ph += f / sr; if (sv.ph >= 1) sv.ph -= 1;
        double x = std::sin (TAU * sv.ph) + Q[8] * 0.4 * std::sin (2 * TAU * sv.ph) + Q[8] * 0.18 * std::sin (3 * TAU * sv.ph); if (Q[7] > 0) { const double drv = 1 + Q[7] * 5; x = std::tanh (x * drv) / std::tanh (drv); }
        const double fc = std::min (sr / 7, std::max (20.0, Q[9])), f1 = 2 * std::sin (PI * fc / sr), qd = 1.6 - Q[10] * 1.45; sv.lp += f1 * sv.bp; const double hp = x - sv.lp - qd * sv.bp; sv.bp += f1 * hp;
        const double k2 = 1 - std::exp (-1 / (0.002 * sr)); if (sv.hasVt) sv.vel += (sv.vt - sv.vel) * k2; if (sv.dkA) { sv.dkE += (1 - sv.dkE) * k2; if (sv.dkE > 0.995) sv.dkA = 0; } double y = sv.lp * g * sv.vel * Q[11] * 0.8; if (sv.dkE > 1e-4) { y *= 1 - Q[12] * sv.dkE; if (! sv.dkA) sv.dkE *= std::exp (-1 / (std::max (5.0, Q[13]) * sr / 1000)); }
        if (sbGa) y *= sbGa[xi]; sbY = y; sbYL = y; sbYR = y; pA++; if (a > at + ho && g < 1e-5 && ! sv.pend && sv.dw < 0) sv.act = 0; } }
      if (sbMd == 1 && rzE_) { rz::Engine& z = *rzE_; while (rzqH < rzq.size() && rzq[rzqH].o <= xi) { const RzQ& x = rzq[rzqH++]; if (x.on == 1) z.noteOn (x.n, x.v); else if (x.on == 2) z.tie (x.n); else z.noteOff (x.n); } if (rzqH >= rzq.size()) { rzq.clear(); rzqH = 0; }
        if (rzI >= 16) { rzI = 0; if (z.v0->act) rzT = sr; if (rzT > 0) { rzT -= 16; z.process (rzL, rzR, 16); rzA = 1; } else { if (rzA) { std::fill (rzL, rzL + 16, 0.f); std::fill (rzR, rzR + 16, 0.f); } rzA = 0; } }
        if (rzA) { const double k = (sbQ.size() > 11 ? sbQ[11] : 0.8) * (sbGa ? sbGa[xi] : 1), yl = rzL[rzI] * k, yr = rzR[rzI] * k; sbYL = yl; sbYR = yr; sbY = std::abs (yl) > std::abs (yr) ? yl : yr; pA++; } rzI++; } }
    if (ins) { ins (insCtx, tB); bL += insL; bR += insR; std::fill (tB, tB + GDTR * 2, 0.0); }
    if (isDr) { xL_ += bL + mL; xR_ += bR + mR; fxHold = 0; }
    else if (fxOk && (bL != 0 || bR != 0 || mL != 0 || mR != 0 || fxHold > 0)) { double* FI = fxIn; FI[0] = bL; FI[1] = bR; FI[2] = dvL_; FI[3] = dvR_; FI[4] = ddL_; FI[5] = ddR_; FI[6] = mL; FI[7] = mR;
      if (dvL_ != 0 || dvR_ != 0 || ddL_ != 0 || ddR_ != 0 || mL != 0 || mR != 0) fxHold = sr * 10; dfx(); xL_ += fxL; xR_ += fxR; } else { xL_ += bL + mL; xR_ += bR + mR; }
    dvL = 0; dvR = 0; ddL = 0; ddR = 0; gL = gL_; gR = gR_; xL = xL_; xR = xR_; nAct = nA; pAct = pA; }
  int tele (float* o, int k, int pop) { const int dm = dmode; o[k++] = (float) (pop + 1000 * ((dm ? dcur : spos) + 1)); o[k++] = (float) (dm ? 100 + dvar : fam); o[k++] = (float) evt; o[k++] = (float) nAct; o[k++] = (float) pAct; o[k++] = (float) mEff; for (int i = 0; i < GGN; i++) { const auto& n = nd[(size_t) i]; o[k++] = (float) n.x; o[k++] = (float) n.y; o[k++] = (float) n.fl; } return k; }
};
} // namespace mg
