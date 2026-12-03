d='/home/claude/vst/N00000-V59/plugin/Source/'
def ed(f,pairs):
    s=open(d+f).read()
    for o,n in pairs:
        assert s.count(o)==1,(f,s.count(o),o[:80]); s=s.replace(o,n)
    open(d+f,'w').write(s)
ed('engine/Engine_decl.inc',[("void dsHit (int t, int o, double vel);","void dsHit (int t, int o, double vel); double dsLg[96] {}; int dsLgN = 0;")])
ed('engine/Engine_j.inl',[("inline void Engine::dsHit (int t, int o, double vel) { if (t < 0 || t > 7) return;",
 "inline void Engine::dsHit (int t, int o, double vel) { if (t < 0 || t > 7) return; if (! sub && dsLgN < 96) { dsLg[dsLgN++] = t; dsLg[dsLgN++] = o; dsLg[dsLgN++] = vel; }")])
ed('PluginProcessor.h',[("mtrAudio = std::vector<float> (24, 0.f), mtrShared = std::vector<float> (24, 0.f);","mtrAudio = std::vector<float> (46, 0.f), mtrShared = std::vector<float> (46, 0.f); double mL[3] {};")])
ed('PluginProcessor.cpp',[
 ("    for (int k = 1; k < nl && k < 3; ++k) { if (E[k] == nullptr) continue; E[k]->process (tl.data(), tR2.data(), n); if (E0.P[mg::I::dr_solo] >= 1) continue; for (int j = 0; j < n; ++j) { L[j] += tl[(size_t) j]; R[j] += tR2[(size_t) j]; } }",
  "    for (int k = 1; k < nl && k < 3; ++k) { if (E[k] == nullptr) continue; auto& Ek = *E[k]; Ek.process (tl.data(), tR2.data(), n);\n"
  "        for (int j = 0; j < n; ++j) mL[k] = jmax (mL[k], (double) std::abs (tl[(size_t) j]), (double) std::abs (tR2[(size_t) j]));\n"
  "        for (int i = 0; i + 2 < E0.dsLgN; i += 3) Ek.dsHit ((int) E0.dsLg[i], (int) E0.dsLg[i + 1] - n, E0.dsLg[i + 2]);   // los golpes de batería también agachan las líneas 2 y 3\n"
  "        if (E0.dsSig && Ek.dsSig) { std::copy (E0.dsEnvB.begin(), E0.dsEnvB.end(), Ek.dsEnvB.begin()); Ek.dsEz = 0; }\n"
  "        if (E0.P[mg::I::dr_solo] >= 1) continue; for (int j = 0; j < n; ++j) { L[j] += tl[(size_t) j]; R[j] += tR2[(size_t) j]; } }\n"
  "    E0.dsLgN = 0;"),
 ("z[19] = (float) mD; z[22] = (float) E[0]->mtrSb;",
  "for (int k = 1; k < 3; ++k) { const int b = 24 + (k - 1) * 11; if (E[k] != nullptr && k < nl) { const double g2 = E[k]->mtrG != 0 ? E[k]->mtrG : 1; for (int i = 0; i < 10; ++i) z[(size_t) (b + i)] = (float) (E[k]->mtr[(size_t) i] * g2); std::fill (E[k]->mtr.begin(), E[k]->mtr.end(), 0.0); z[(size_t) (b + 10)] = (float) mL[k]; } mL[k] = 0; }\n            z[19] = (float) mD; z[22] = (float) E[0]->mtrSb;")])
print('ok')
ed('engine/Engine_d.inl',[("if (! sub) dsBlock (N); megaBlock (N);","if (! sub || ! dfx) dsBlock (N); megaBlock (N);")])
print('ok2')
