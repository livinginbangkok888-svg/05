D='/home/claude/vst/N00000-V59/plugin/Source/engine/'
def ed(fn,o,n):
    p=D+fn; s=open(p).read(); assert s.count(o)==1,(fn,o[:80]); open(p,'w').write(s.replace(o,n))
ed('Engine_g.inl',"const int so_ = (int) clamp (toI32 (P[I::solo]), 0, 8);","const int so_ = toI32 (P[I::solo]) > 8 ? 5 : (int) clamp (toI32 (P[I::solo]), 0, 8);")
ed('Engine_i.inl',"ggGm = S[I::gg_gmix], ggXm = S[I::gg_xmix],","ggGm = S[I::gg_gmix] * (toI32 (P[I::solo]) == 10 ? 0 : 1), ggXm = S[I::gg_xmix] * (toI32 (P[I::solo]) == 9 ? 0 : 1),")
print('ok')
