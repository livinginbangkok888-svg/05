  void uniSetup (int o, int U, double det, double blend, double stw, double pan, double lvl, double rng = 1, int um = 0, int stk = 0, double mov = 0, double mrt = 0.3, int N = 128);
  static double uniOff (int U, int u, int um);
  double umD[2][16] {}, umT[2][16] {}, umC[2] { 0, 0 }; double umK = 0;
  void fsec (double x, int o, double a, double b, double c, double k);
  void mvSetup (double dirV, double sepV, double sm);
  void mvOut (int i, MVoice& v, int n, double oL, double oR, double eg, float* vl, float* vr);
  void ncRun (MVoice& v, const VF& c, double x0, double x1, double sm);
  void nrvSetup (int N, double beat); void nrvRun (int i, double inL, double inR); void nrvTail (int N);
  double smRd (const VF& b, double p, double st) const; double rtPer (double mn, double mx);
  VD& bnMix (double l, double r, double l1, double r1, double l2, double r2);
  void setSq (const std::vector<double>& a, int n); int sqAlloc() const;
  void sqFire (int k, double y, double flag, int off, int cnt, double stepB);
  void ioSet (const std::vector<double>& a); void ioBq (int o, int ty, double f, double Q); void ioRender (int N);
  VF ioL, ioR; int ioN = 0; bool ioOn = false; double ioD[8 * 88] {}, ioS[8 * 4] {}, ioC[8 * 20] {}, ioZ[8 * 16] {}, ioG[8 * 8] {}, ioPg[16] {}; void sqRender (int N); void smpRender (int N, bool indep);
  void wtsRender (int N, bool indep, double dirV, double sepV, double sm);
  void setParam (int k, double val); void setPlfo (int k, bool on, int sync, double hz, double depth);
  void setLfo (int i, int target, double sync, double rate, double hz, double depth, double glide, double rr, double steps);
  void setLfoLock (int i, const VD* k, const VD* val, double lo, double hi); void setLfoSeq (int i, double on, double n, const VD* rr, const VD* val, double seed);
  double lfoSqPh (const HLfo& l, double bt) const; void setLfoTab (int i, const VD& tab); void lfoReroll (HLfo& l);
  void setMat (const VD& a); void setAmat (const VD& a); void setVoice (int i, const VD& cfg); void setMap (int which, const std::vector<uint8_t>& bytes);
  void setSample (int slot, VF l, VF r, int n); void clearMem (int slot); void setSlot (int i, const VD& notes, int n); void setCur (int i) { cur = i; }
  void restart(); void flush() { if (duck == 0) duck = 1; } void killTails() { duck = 1; killPend = 1; } void killAll(); void clearExtra(); void spReset() { spSw = 0; }
  void transport (double bpm_, double ppq, bool playing);
  void setChordRaw (const double* notes, int n) { chordN = std::min (NV, n); for (int q = 0; q < chordN; q++) chord[(size_t) q] = (float) notes[q]; }
  void setChord (const double* notes, int n); int anyGate() const { for (int i = 0; i < NV; i++) if (v[(size_t) i].gate != 0) return 1; return 0; }
  void applyChord (double shift, double vel); void releaseAll() { for (int i = 0; i < NV; i++) v[(size_t) i].gate = 0; } void playChanged();
  void noteOn (double n, double vel); void noteOff (double n); void panic();
  int killPend = 0; bool hostPlaying = false;
  double norm (int k, double x) const { const double a = PD[k].min, b = PD[k].max; return PD[k].kind == 'e' ? std::log (x / a) / std::log (b / a) : (x - a) / (b - a); }
  double denorm (int k, double n) const { const double a = PD[k].min, b = PD[k].max; n = clamp (n, 0, 1); return PD[k].kind == 'e' ? a * std::pow (b / a, n) : a + (b - a) * n; }
  double wave (int w, double p) const { return w == 0 ? SIN[(size_t) (toI32 (p * SINN) & SINM)] : w == 1 ? 2 * p - 1 : w == 3 ? (p < 0.5 ? 1 : -1) : std::abs (4 * p - 2) - 1; }
  double waveAt (const VF& t, double ph) const { const double x = (ph - std::floor (ph)) * 512; const int i = toI32 (x); const double f = x - i; return t[(size_t) (i & 511)] + ((double) t[(size_t) ((i + 1) & 511)] - t[(size_t) (i & 511)]) * f; }
  double maskAt (double x) const { x = clamp (x, 0, 511); const int i = toI32 (x), j = std::min (511, i + 1); const double f = x - i; return clamp ((wt[(size_t) i] * (1 - f) + wt[(size_t) j] * f + 0.8) / 1.6, 0, 1); }
  double pixel (double x, double y) const { if (gated != 0) return 0; const int Nn = MAPN; const auto& m = mapA; const double th = P[I::thr]; const double px = clamp (x * (Nn - 1), 0, Nn - 1), py = clamp (y * (Nn - 1), 0, Nn - 1); const int a = toI32 (px), b = toI32 (py); const double fx = px - a, fy = py - b; const int a1 = std::min (a + 1, Nn - 1), b1 = std::min (b + 1, Nn - 1);
    const double p00 = m[(size_t) (b * Nn + a)] > th ? 1 : 0, p10 = m[(size_t) (b * Nn + a1)] > th ? 1 : 0, p01 = m[(size_t) (b1 * Nn + a)] > th ? 1 : 0, p11 = m[(size_t) (b1 * Nn + a1)] > th ? 1 : 0; return (p00 * (1 - fx) + p10 * fx) * (1 - fy) + (p01 * (1 - fx) + p11 * fx) * fy; }
  double sampleAt (const VF& buf, double pos, double end) const { const int i = toI32 (pos); const double f = pos - i, a = i < smN ? buf[(size_t) i] : 0; const int j = (int) std::min (end - 1, (double) i + 1); const double b = j < smN ? buf[(size_t) j] : 0; return a + (b - a) * f; }
  void effect (FxCh& s); void process (float* L, float* R, int N);
  void megaBlock (int N);
  void spawn (Gran& g, int dly, bool useS, double gsize, double gdens, double gpos, double gpit, int set, double jit, double rev, double spray, double width, bool ps_);
  void granBlock (Gran& g, int N, bool run, bool useS, double gsize, double gdens, double gpos, double gpit, int set, double jit, double rev, double spray, double width, double shape, int sync, bool ps_);
  void d2Clear(); void d2Setup (double stepBase, int mode); double d2rd (int i, double tc); void d2Mb (double inL, double inR, double tc, double pp, double dT); void d2Ch (double bpIn, int n, double tc, double dT, double vIn);
  void slSetup (int k); void setSlTab (int k, const VD& a, bool gl); void slStep (SlState& s); void clearWet (int m);
  int fxCalc (const VD& P_, const VD& S_, FxFrame& f, const double* qE_, double ottLo, double ottHi);
  void lvA (int i, double l, double r_) { const double a = (l < 0 ? -l : l) + (r_ < 0 ? -r_ : r_); if (a > lvPk[(size_t) i]) lvPk[(size_t) i] = a; }
  struct XM { const float* scIL = nullptr; const float* scIR = nullptr; double b0sc = 0, dBsc = 0, scKA = 0, scR0 = 0, scR1 = 0, scR2 = 0; int scBd[3] {}; double scGt[3] {}, scRt[3] {}, scHH = 0, scDiv = 1, scRelS = 0, scLA = 0, scHA = 0, scLS = 0; bool scIn = false;
    bool rgOn = false, rgTun = false; int rgWv = 0, rgSrc = 0; double rgKa = 0, rgKr = 0, rgInc = 0, rgDn = 0, rgDrv = 0, rgFq = 0, rgFk = 0, rgDk = 0, rgEv = 0; int xsN = 0; bool xOn = false, rxAny = false, dsOn = false, soOn = false; double soK = 0; bool fxOn = false; double rxKA = 0, rxKR = 0; bool scOn = false; int N = 0; } xm;
  void xMake (int N); void xStep (int n); void xEnd();
  // EK (cadena por pista + bus máster) y entradas del motor de FX de batería
  float* ext[16] {}; int ekI[8][24] {}; bool ekInit = false; std::vector<std::unique_ptr<EkTrk>> ekT; VD ekV = VD (24); VF ekSE[2], ekSR[2]; std::unique_ptr<EkBus> ekB; int ekRoot = 9; VF hsdAv = VF (2048); float* hsdA = nullptr; int hsN = 0; double hsSt = 0; int dxI[56] {}; int tfI[48] {};
  void ekTrk (int N); void ekOut (float* L, float* R, int N); void fxPrep (int N, const double* qE_, double ottLo, double ottHi); void fxSlots (int N); void arrBlock (int N);
  int rtpIdx[17] {};
  double mxG[12] {}, mxFG[8] { 1, 1, 1, 1, 1, 1, 1, 1 }; int mxFGa = 0; void mxPrep();
  std::unique_ptr<DsHy> dhPad; double dhPK[24] {};
  int fxU[19] { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18 }; int ordOn = 0; void fxOrd();
  VD mtr = VD (16); double mtrG = 0;
  void haloBlock (float* L, float* R, int N);
  // SENDS / MOD / FX por pista de la batería
  VD mtrD = VD (8);
  struct DrFx { int k = 0, m = 0, on = 0; VD v; }; std::vector<DrFx> drFx; bool drRInit = false; std::vector<std::unique_ptr<FxRack>> drR; std::vector<VD> drV; FxFrame drF[GDTR]; bool drFS[GDTR] {}; std::vector<VD> drQ, drC; VI drM = VI (GDTR); VD drVp = VD (GDTR), drDef;
  float* extOut[16] {}; bool hasExtOut = false; double extG = 0;
  void setDs (const Json& m); void setTeq (const Json& a); void setDm (const Json& m); void dsHit (int t, int o, double vel); double dsLg[96] {}; int dsLgN = 0; void dsBlock (int N); void dmApply (int N);
  void setDrFx (const Json& a); int drIns (int N); void drumBlock (float* L, float* R, int N);
  static void drInsCb (void* ctx, double* tB); static void extCb (void* ctx, double* tB);
  // Xenotron dentro de la batería (motor XT): ver Engine_k.inl
  struct XtLayer { int on = 0; double hp = 20, lp = 20000, lvl = 1, duck = 0; int solo = 0; bool hasK = false; double k[2][5] {}; double z[8] {}; double e = 0; };
  struct XtHolder; std::unique_ptr<XtHolder> xth; bool xtReady() const; void xtInit(); void xtMsg (const Json& m); int xtOn(); void lyMix (int N); void xtRun (int N); float** xtTap();
  std::vector<std::string> xtPendS; int lyAny = 0; int xtKl = 0;
  double moG = NAN, mlG = 0; void masterOut (float* L, float* R, int N);
  void teleDr (float* o); int tele (float* o);
  void applyMsg (const Json& m);
  void xtRootOv();
