// MOTOR PRINCIPAL (Engine de la web): estado completo en el mismo orden que el constructor JS. Métodos en Engine_*.inl.
#pragma once
#include "EkTrk.h"
#include "Tele.h"
#include "../Json.h"
#include <array>
namespace mg {
using VF = std::vector<float>; using VD = std::vector<double>; using VI = std::vector<int32_t>; using VU = std::vector<uint8_t>;
struct SlState { double ph = 0, sh = 1, g = 1, gd = 1; float tab[64]; int gl = 0; bool on = false, dry = false; int shp = 0; double wd = 0, dep = 0, k = 0, inc = 0; };
struct MvX { double dirV = 0, sepV = 0, sm = 0, imT = 0, bpm = 120, fscan = 0, mt0 = 0, casc = 0; };
struct Engine {
  double sr; double sub = 0; int dfx = 0; double efFold = 1.5;
  // SENDS / MOD de batería
  int dsN = 0; VI dsCt = VI (96), dsCk = VI (96); VD dsLen = VD (96), dsMix = VD (96), dsIL = VD (96); VF dsL = VF (96 * 256); VU dsU = VU (13); VD sbG = VD (2048, 1.0); double mtrSb = 0; int dsOn = 0; const double* xgA = nullptr; int dsScK = -1; double dsScT = 0, dsScLen = 1, dsScIL = 0; int dsScB = -1; double dsScF = 0; VF dsScope = VF (256); VD dsQ = VD (128); VF dsEnvB = VF (8192); VD dsEf = VD (8); double dsSig = 0, dsEz = 1; VU dsSg = VU (96); VD dsSmK = VD (96), dsSe = VD (96), dsSt = VD (96); VI dsQn = VI (8); VD dsBo = VD (64), dsBv = VD (64); VI dsBn = VI (8), dsBi = VI (8); VD dsT = VD (8, 1e9), dsS = VD (8), dsV = VD (8), dsE = VD (8), dsAge = VD (8, 1e9), dsVel = VD (8), dsCnt = VD (8); int drPre = 0;
  int dmN = 0; VI dmK = VI (32), dmSrc = VI (32); VD dmP = VD (256), dmY = VD (32), dmSt = VD (32), dmLc = VD (32), dmU = VD (32), dmOut = VD (32);
  bool hasExt = false; int drLive = 0; bool fwOn = false, lvOn = false; double otP[4] {}; VI pRtA = VI (17); VD scWa = VD (36), scDa = VD (9); VU scUa = VU (9); VD scSg = VD (3), rgDa = VD (12), rgKa = VD (12), sxCur = VD (8), sxA = VD (8), sxH = VD (8), sxR = VD (8), sxE = VD (8); VI sxS = VI (8); VD sxD = VD (96); VU xgU = VU (13); VD soG = VD (8, 1), soT = VD (8), fxG = VD (4), oAcc = VD (2);
  std::unique_ptr<SendFx> sfx; VD bsM[3] = { VD(), VD (9), VD (9) };
  Rng r { 1234567 }, nz { 987654321 }, lr { 424242 };
  VF SIN = VF (SINN), WH = VF (WN + 1), WP = VF (WN + 1);
  VD P = VD (NP), B = VD (NP), S = VD (NP); VU KC = VU (NP); VU plOn = VU (NP), plSync = VU (NP); VF plHz = VF (NP), plDepth = VF (NP), plPh = VF (NP);
  double beat = 0, bpm = 120, hostTempo = 0, T = 0;
  VU mapA = VU (MAPN * MAPN), mapB = VU (MAPN * MAPN); VF wt = VF (512), old = VF (512), nt = VF (512); double tableFade = 1, scanClock = 1e9, scanPh = 0, scanCyc = -1, scanHold = 0, gatePh = 0, gated = 0, fscan = 0.5;
  std::vector<MVoice> v; std::vector<VF> vc;
  VF nrB = VF (NV * NRL), nrBL = VF (128), nrBR = VF (128); VI nrW = VI (NV); VF nrLp = VF (NV * 4), nrE = VF (NV); VI nrN = VI (NV, -1); VD nrG = VD (NV * 4); double nrD0, nrO0 = 0, nrO1 = 0; int nrOn = 0, ncOn = 0; double cO0 = 0, cO1 = 0; VF nrMx = VF (NV);
  VF held = VF (16), heldV = VF (16); int heldN = 0, latchFresh = 0; double lastNote = -1, lastVel = 1, genv = 0, vclock = 0;
  VF chord = VF (NV); int chordN = 0; VF slots = VF (8 * NV); VU slotN = VU (8); int cur = 0, autoIdx = -1;
  EQ3 eqRL, eqRR, eqSm, eqSy; FxCh fx[2]; Ott ott; PStretch ps, ps2; double dspG = 0; Ott ottG; double mP = 1, m1 = 1, m2 = 1, e1 = 0, e2 = 0, rawPhase = 0;
  VF bandL = VF (NB), bandR = VF (NB), tgL = VF (NB), tgR = VF (NB); VD bb0 = VD (NB), ba1 = VD (NB), ba2 = VD (NB), bx1 = VD (NB), bx2 = VD (NB), by1 = VD (NB), by2 = VD (NB);
  VF smL, smR; int smN = 0; double playhead = 0;
  double sVol = 0, sSep = 0.4, sWidth = 1, sAF = 0, lpF, hpF = 20, mtime = 0, lim = 1, lastL = 0, lastR = 0, trRem = 0, trLen, fromL = 0, fromR = 0, sc, sc15, sc25, limRel, dcC;
  double normS = 1, phP = 0, phF = 0, mixP = 0, mixF = 0, depP = 0, depF = 0, fbP = 0, fbF = 0, fxt = 0;
  VF vPL = VF (NV), vPR = VF (NV), vBand = VF (NV), vTL = VF (NB), vTR = VF (NB);
  std::vector<VF> mr; VI mrLen = VI (8), mrI = VI (8); VF mrLp = VF (8); int mrOn = 0;
  HLfo lfo[4]; double duck = 0, wet = 1, gG = 1, dG = 1, vG = 1, lcL = 0, lcR = 0, hn = 0, hold = 1, hL = 0, hR = 0;
  VF padL = VF (128), padR = VF (128); RFilter padF, padFN, grF, grF2; Ott ottH; VD qE = VD (10), qG = VD (10), qH = VD (10); Gran g1, g2, g3; RFilter grF3; Ott ottJ; PStretch ps3; VD qJ = VD (10); double m3 = 1;
  VF chL = VF (4096), chR = VF (4096); int cw = 0; double cp = 0;
  VF dbL = VF (DLN), dbR = VF (DLN); int dw = 0; double dcur, dlpL = 0, dlpR = 0, dhpL = 0, dhpR = 0, ilL = 0, ilR = 0, ihL = 0, ihR = 0, erp = 0, dClr = 0, vClr = 0;
  VF d2B; int d2w = 0; VD d2c, d2t, d2lp = VD (NV), d2hp = VD (NV), d2fbk = VD (NV), d2lv = VD (NV), d2pL = VD (NV), d2pR = VD (NV), d2nt = VD (NV, -1), d2bc = VD (NV * 3), d2bs = VD (NV * 2), d2xs = VD (8); VF d2V = VF (NV * 128); double d2Cap = 0, d2VG = 1, d2G = 0, d2Clr = 1, d2oL = 0, d2oR = 0; VI d2rk = VI (NV); VD d2tmp = VD (6); double d2kq = 0.2, d2aL = 0.03, d2aH = 0.3, d2mP = -1; VD d2sd = VD (NV, 1); double d2hc = 0.005;
  std::unique_ptr<GGlitch> ggp, drp; GGlitch& gg; GGlitch& dr; int drDirty = 1; double drPk = 0; Chops chop; std::vector<std::unique_ptr<FxRack>> rk; int drx = 0; VD dxA = VD (48, 1), dvA = VD (8, 1), teqD = VD (328); double teqV = 0; VD rcF = VD (8, 1); bool hasTfI = false; int drRoot = 9, drKeyOn = 0; double drKeyOff = 0, hsdT = 1, hEnv = 0; bool hasDxI = false;
  VI fxM = VI (8); FxFrame fp; FxFrame* fR[9] {}; FxFrame fv[8]; VD vP[8], vS[8], vC[8], vq[8]; double otX[3] {}, vwX[3] {}; int8_t slS[15] {}; std::unique_ptr<SpecSlot> sps[2]; VD scZ = VD (16), scT = VD (4), scV = VD (4); double rgPh = 0, rgE = 0, rgF = 50, rgPp = 1, rgV = 0, rgEn = 0, rgOp = 0, scInPk = -1;
  std::vector<float>* rxL[16] {}; std::vector<float>* rxR[16] {}; VD rxE = VD (16), rxX = VD (16), rxPk = VD (16), rxPkT = VD (16), sxT = VD (8, 1e9); VU sxArm = VU (8, 1); VD sxU = VD (8), sxUT = VD (8), xg = VD (13, 1), fwH = VD (16), lvPk = VD (12), fwPk = VD (13), fwE = VD (16);
  int auxN = 0; VF auxL[7], auxR[7]; const float* scInL = nullptr; const float* scInR = nullptr; double scE = 0, scEnv = 0; VD arrG = VD (5, 1), arrT = VD (5); double arrSec = -1; int arrM = 0; bool arrAny = false; VF spLX1 = VF (128), spLX2 = VF (128), spLY1 = VF (128), spLY2 = VF (128);
  Vox vox; VStr vst; PShift psd; double vsFL = 0, vsFR = 0; Arp arp; SlState sl[2]; Rng slR { 31337 }; double agK;
  VF pdL = VF (16384), pdR = VF (16384); int pw = 0; std::vector<VF> apB; VI apI = VI (8); std::vector<VF> fb; std::vector<VF> fap; VI fapI = VI (16); VD fh = VD (16); VF wcL = VF (128), wcR = VF (128); int wcI = 0; double wcP = 0; VD vwZ = VD (12), vwC = VD (18); double vwP = 0;
  int fw = 0; VF flen = VF (16), flp = VF (16), fhp = VF (16), fph = VF (16), fs = VF (16), fg = VF (16), l0 = VF (16), l1 = VF (16), lm = VF (16); int lmInit = 0;
  double m1L = 0, m1R = 0, m2L = 0, m2R = 0, mhL = 0, mhR = 0, mPkL = 0, mPkR = 0, mSqL = 0, mSqR = 0, mSqN = 0;
  VF src = VF (NSRC), mat = VF (NSRC * NDST), md = VF (NDST), amat = VF (NAS * NAD), asrc = VF (NAS);
  double la = 0, lb = 0.3; SRnd d1, d2; double lx = 0.1, ly = 0, lz = 20, shv = 0, sht = 0, shT = 0, pfol = 0, peak = 0;
  VF spB0 = VF (NB), spA1 = VF (NB), spA2 = VF (NB); double spQ = -1; VF spX1 = VF (128), spX2 = VF (128), spY1 = VF (128), spY2 = VF (128), spInc = VF (NB), spPh = VF (128), spW = VF (NB), spGt = VF (128, 1.f), spGs = VF (128), spGd = VF (128); double spA = 0, spT = 0, spSw = 0, spPos0 = 0.5, spPos1 = 0.5;
  VD w1 = VD (2), w2 = VD (2); VF blB[2] = { VF (8192), VF (8192) }; VI blI = VI (2); VF blLp = VF (2); std::vector<VF> blA; VI blAI = VI (8); double gH0 = 0, gH1 = 0, gHc = 0; VF scL = VF (512), scR = VF (512); int scW = 0;
  VD FC = VD (TN / 2), FS = VD (TN / 2), fr = VD (TN), fi = VD (TN); VF tc[3], tn[3]; int tnf[3] = { 1, 1, 1 }; struct Job { bool on = false; std::vector<float> h; int nf = 0, f = 0, m = 0; double norm = 1; } job[3]; VF wvl = VF (128), wvr = VF (128);
  VF sqL, sqR; int sqN = 0; VD sqO = VD (SQMAXO * 3); int sqNo = 0; VD sqPos = VD (SQMAXO * 2), sqFl = VD (SQMAXO), sqDp = VD (SQMAXO * 2); double sqLast = -1, sqU = 0; Rng sqRng { 777 }; VD sqNotes = VD (NV), sqTmp = VD (NV), sqZ = VD (4); double sqC = 18000; VD sqVZ = VD (SQV * 4), sqVc = VD (SQV), sqVr = VD (SQV); Rng sqFR { 4242 }; VD sqCnt = VD (SQMAXO), sqJ = VD (SQMAXO * 2); double sqMd = -1; Rng sqMr { 999 };
  VD sqA = VD (SQV), sqB = VD (SQV), sqP = VD (SQV), sqI = VD (SQV), sqE = VD (SQV); VI sqSt = VI (SQV); VD sqAc = VD (SQV), sqDc = VD (SQV), sqH = VD (SQV), sqG = VD (SQV), sqPl = VD (SQV), sqPr = VD (SQV); VI sqOff = VI (SQV); VD sqAge = VD (SQV);
  std::vector<std::unique_ptr<Bin>> bin; VI bnVS = VI (NV); VF nsL[2] = { VF (128), VF (128) }, nsR[2] = { VF (128), VF (128) }; double bnNote = 0, bnMV = 0; VD bnO = VD (2), bnSL = VD (2), bnSR = VD (2); VF spGX1 = VF (128), spGX2 = VF (128), spGY1 = VF (128), spGY2 = VF (128);
  VD wph = VD (NV * 2 * UMAX), sph = VD (NV); VU wst = VU (NV), e2st = VU (NV); VD wenv = VD (NV), we2 = VD (NV), wvel = VD (NV), wfs = VD (NV * 8), wnt = VD (NV); VU wpg = VU (NV); VD wnz = VD (NV * 4), wfc = VD (NV * 4), so = VD (4);
  VD ur[2] = { VD (UMAX), VD (UMAX) }, ugl[2] = { VD (UMAX), VD (UMAX) }, ugr[2] = { VD (UMAX), VD (UMAX) }, ugm[2] = { VD (UMAX), VD (UMAX) }; VD ugx = VD (UMAX);
  double dispA = 0, dispB = 0, imgA = 0, wnorm = 1; MvX mvx;
  VD smPos = VD (NV), smDir = VD (NV), smEnv = VD (NV), smVel = VD (NV), smAge = VD (NV), smNext = VD (NV, -1), smMg = VD (NV, 1), smRpT = VD (NV), smRpS = VD (NV), rpOff = VD (NV), rpWv = VD (NV), smCap = VD (NV, -1), smCapD = VD (NV), smXo = VD (NV), smXd = VD (NV), smXc = VD (NV); VU smSt = VU (NV), smPg = VU (NV); VF smHd = VF (NV, -1.f);
  // ---- métodos (Engine_*.inl)
  explicit Engine (double s);
  std::vector<float> analyze (const std::vector<float>& frames, int nf);
  void fft (VD& re, VD& im, bool inv); void setTable (int s, const std::vector<float>& h, int nf); void buildStep (int n); int mipFor (double f) const; double warpP (double p, int mode, double amt) const;
  inline double rdT (const VF& tb, int o0, int o1, double ff, double p) const;
  #include "Engine_decl.inc"
};
} // namespace mg
