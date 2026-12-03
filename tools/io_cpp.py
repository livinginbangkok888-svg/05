d='/home/claude/vst/N00000-V59/plugin/Source/engine/'
def ed(f,pairs):
    s=open(d+f).read()
    for o,n in pairs:
        assert s.count(o)==1,(f,s.count(o),o[:80]); s=s.replace(o,n)
    open(d+f,'w').write(s)
ed('Engine_decl.inc',[("  void sqFire (int k, double y, double flag, int off, int cnt, double stepB);",
 "  void sqFire (int k, double y, double flag, int off, int cnt, double stepB);\n  void ioSet (const std::vector<double>& a); void ioBq (int o, int ty, double f, double Q); void ioRender (int N);\n  VF ioL, ioR; int ioN = 0; bool ioOn = false; double ioD[8 * 88] {}, ioS[8 * 4] {}, ioC[8 * 20] {}, ioZ[8 * 16] {}, ioG[8 * 8] {}, ioPg[16] {};")])
ed('Engine_e.inl',[("else if (mode == 5) sqRender (N);","else if (mode == 5) sqRender (N); else if (mode == 6) ioRender (N);")])
ed('Engine_c.inl',[("inline void Engine::setSample (int slot, VF l, VF rr, int n) { if (slot == 5) {","inline void Engine::setSample (int slot, VF l, VF rr, int n) { if (slot == 6) { ioL = std::move (l); ioR = rr.empty() ? ioL : std::move (rr); ioN = ioL.empty() ? 0 : n; return; } if (slot == 5) {")])
ed('Engine_k.inl',[('  else if (t == "sq") { const auto a = nums ("a"); setSq (a, (int) (a.size() / 3)); }','  else if (t == "sq") { const auto a = nums ("a"); setSq (a, (int) (a.size() / 3)); }\n  else if (t == "io") { const auto a = nums ("a"); ioSet (a); }')])
CPP=r'''inline void Engine::ioSet (const std::vector<double>& a) { const int LR = 88, n = std::min (8, (int) (a.size() / LR)); if (! ioOn) { ioOn = true; for (int q = 0; q < 32; q++) ioG[q * 2 + 1] = 1e9; } for (int q = 0; q < 8 * LR; q++) ioD[q] = q < n * LR ? (std::isfinite (a[(size_t) q]) ? a[(size_t) q] : 0.0) : 0.0; }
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
'''
s=open(d+'Engine_b.inl').read(); i=s.index('inline void Engine::sqRender (int N)'); s=s[:i]+CPP+s[i:]; open(d+'Engine_b.inl','w').write(s)
print('ok')
