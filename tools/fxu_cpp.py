p='/home/claude/vst/N00000-V59/plugin/Source/engine/Engine_h.inl'; s=open(p).read()
o="inline void Engine::fxOrd() { bool ok = P[I::fxord_on] >= 1;"
assert s.count(o)==1
s=s.replace(o,"inline void Engine::fxOrd() { if (P[I::fxord_on] >= 2) { int seen = 0; bool ok2 = true; for (int q = 0; q < 19; q++) { const double v = jround (P[(size_t) (I::fxu1 + q)]); if (! (v >= 0 && v < 19) || ((seen >> (int) v) & 1)) { ok2 = false; break; } seen |= 1 << (int) v; } if (ok2) { for (int q = 0; q < 19; q++) fxU[q] = (int) jround (P[(size_t) (I::fxu1 + q)]); ordOn = 1; return; } } bool ok = P[I::fxord_on] >= 1;")
open(p,'w').write(s); print('ok')
