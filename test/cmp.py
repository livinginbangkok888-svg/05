import numpy as np, json, sys
S=json.load(open('scen.json'))
for s in S:
    a=np.fromfile(f"out/{s['name']}.js.f32",dtype=np.float32); b=np.fromfile(f"out/{s['name']}.cpp.f32",dtype=np.float32)
    n=min(len(a),len(b)); d=np.abs(a[:n]-b[:n]); i=int(np.argmax(d))
    print(f"{s['name']:12} max diff {d.max():.2e}  first>1e-4 at {np.argmax(d>1e-4)/2/48000 if (d>1e-4).any() else '-':}  peak js {np.abs(a).max():.4f} cpp {np.abs(b).max():.4f}")
