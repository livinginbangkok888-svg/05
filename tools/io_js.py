# Modo IOTA: bucles sobre el espectrograma (rectángulos tiempo×frecuencia) y trazos dibujados que recorren el espectrograma
import sys
s=open(sys.argv[1],encoding='utf-8').read()
def rep(o,n):
    global s
    assert s.count(o)==1,(s.count(o),o[:80]); s=s.replace(o,n)
rep("['mode', 'ENGINE', 0, 5, 3, ['RAW WAVE', 'SAMPLE DRONE', 'SYNTH PAD', 'WAVETABLE', 'SAMPLER', 'SCAN'], '', 'PLAY'],",
    "['mode', 'ENGINE', 0, 6, 3, ['RAW WAVE', 'SAMPLE DRONE', 'SYNTH PAD', 'WAVETABLE', 'SAMPLER', 'SCAN', 'IOTA'], '', 'PLAY'],")
rep("PD.push(['fxex', 'FX EXCLUDED', 0, 524287, 0, 'i', '', 'FX ORDER']);",
    "PD.push(['fxex', 'FX EXCLUDED', 0, 524287, 0, 'i', '', 'FX ORDER']); PD.push(['io_lvl', 'IOTA LEVEL', 0, 2, 1, 'l', '', 'IOTA'], ['io_anim', 'IOTA ANIMATE', 0, 1, 0, 'l', '', 'IOTA'], ['io_arate', 'IOTA ANIM RATE', 0.05, 4, 0.5, 'e', '', 'IOTA'], ['io_bw', 'IOTA DRAW WIDTH', 0.1, 3, 0.6, 'e', 'oct', 'IOTA'], ['io_gs', 'IOTA DRAW GRAIN', 20, 400, 90, 'e', 'ms', 'IOTA']);")
rep("else if (mode === 5) this.sqRender(N);","else if (mode === 5) this.sqRender(N); else if (mode === 6) this.ioRender(N);")
rep("setSample(slot, l, r, n) { if (slot === 5) {","setSample(slot, l, r, n) { if (slot === 6) { this.ioL = l; this.ioR = r || l; this.ioN = l ? n : 0; return; } if (slot === 5) {")
rep("case 'sq': e.setSq(m.a, m.a.length / 3); break;","case 'sq': e.setSq(m.a, m.a.length / 3); break; case 'io': e.ioSet(m.a); break;")
JS=r"""  ioSet(a) { const LR = 88, n = Math.min(8, Math.floor((a ? a.length : 0) / LR)); if (!this.ioD) { this.ioD = new Float64Array(8 * LR); this.ioS = new Float64Array(8 * 4); this.ioC = new Float64Array(8 * 20); this.ioZ = new Float64Array(8 * 16); this.ioG = new Float64Array(8 * 8); for (let q = 0; q < 32; q++) this.ioG[q * 2 + 1] = 1e9; } for (let q = 0; q < 8 * LR; q++) this.ioD[q] = q < n * LR ? (+a[q] || 0) : 0; }
  ioBq(o, ty, f, Q) { const C = this.ioC, w = TAU * Math.min(f, this.sr * 0.45) / this.sr, cs = Math.cos(w), sn = Math.sin(w), al = sn / (2 * Q), a0 = 1 + al; let b0, b1, b2;
    if (ty === 3) { C[o] = 1; C[o + 1] = 0; C[o + 2] = 0; C[o + 3] = 0; C[o + 4] = 0; return; } if (ty === 0) { b0 = (1 - cs) / 2; b1 = 1 - cs; b2 = b0; } else if (ty === 1) { b0 = (1 + cs) / 2; b1 = -(1 + cs); b2 = b0; } else { b0 = al; b1 = 0; b2 = -al; }
    C[o] = b0 / a0; C[o + 1] = b1 / a0; C[o + 2] = b2 / a0; C[o + 3] = -2 * cs / a0; C[o + 4] = (1 - al) / a0; }
  ioRender(N) { const vl = this.wvl, vr = this.wvr; for (let n = 0; n < N; n++) { vl[n] = 0; vr[n] = 0; } const L = this.ioL, R = this.ioR, NB = this.ioN | 0; if (!L || NB < 1024 || !this.ioD) return;
    const S = this.S, sr = this.sr, D = this.ioD, ST = this.ioS, C = this.ioC, Z = this.ioZ, G = this.ioG, PG = this.ioPg || (this.ioPg = new Float64Array(16)), lvl = S[I.io_lvl], am = S[I.io_anim], ph0 = this.beat * S[I.io_arate] * 0.25, bpm = this.bpm, gN = Math.max(64, Math.round(S[I.io_gs] * sr / 1000)), hop = gN >> 1, Qp = 1 / (2 * Math.sinh(Math.LN2 / 2 * S[I.io_bw]));
    const rd = (B, x) => { if (x < 0) x = 0; else if (x > NB - 2) x = NB - 2; const i = x | 0, f = x - i; return B[i] + (B[i + 1] - B[i]) * f; };
    for (let k = 0; k < 8; k++) { const o = k * 88, kind = D[o] | 0; if (!kind || D[o + 11] >= 1) continue;
      const amk = D[o + 83], fsh = D[o + 84], pmd = D[o + 80] | 0, prt = Math.max(0.0625, D[o + 81] || 1), pam = D[o + 82];
      const panAt = (cyc, xp) => { let p = D[o + 8]; if (pmd === 1) p += ((cyc & 1) ? -1 : 1) * pam; else if (pmd === 2) p += pam * Math.sin(TAU * this.beat / prt); else if (pmd === 3) p += pam * (gg01(cyc * 7919 + k * 131 + 17) * 2 - 1); else if (pmd === 4) p += pam * (xp * 2 - 1); return clamp(p, -1, 1); };
      let dt = 0, df = 0; if (am > 0 && amk > 0) { dt = amk * am * 0.12 * (Math.sin(TAU * (ph0 + k * 0.37)) * 0.6 + Math.sin(TAU * (ph0 * 1.618 + k * 0.71)) * 0.4); df = amk * am * 1.2 * (Math.sin(TAU * (ph0 * 0.77 + k * 0.53)) * 0.6 + Math.sin(TAU * (ph0 * 1.31 + k * 0.29)) * 0.4); }
      const rt = Math.pow(2, D[o + 5] / 12), gain = D[o + 7] * lvl, s0 = k * 4, c0 = k * 20, z0 = k * 16; let gl = 0, gr = 0, pdl = 0, pdr = 0; const setPan = p => { const pa = (p + 1) * Math.PI / 4, tl = gain * Math.cos(pa) * Math.SQRT2, tr = gain * Math.sin(pa) * Math.SQRT2; gl = PG[k * 2]; gr = PG[k * 2 + 1]; pdl = (tl - gl) / N; pdr = (tr - gr) / N; PG[k * 2] = tl; PG[k * 2 + 1] = tr; };
      if (kind === 1) { const w = Math.max(0.0005, D[o + 2] - D[o + 1]), t0 = clamp(D[o + 1] + dt, 0, Math.max(0, 1 - w)), a = Math.floor(t0 * NB), len = Math.max(64, Math.floor(w * NB)), fm = Math.pow(2, df + fsh), f0 = clamp(D[o + 3] * fm, 10, 22000), f1 = clamp(D[o + 4] * fm, 10, 22000), fl = Math.max(32, D[o + 9] * len), dir = D[o + 6] | 0, hp = f0 > 25, lp = f1 < 19000;
        this.ioBq(c0, hp ? 1 : 3, f0, 0.5412); this.ioBq(c0 + 5, hp ? 1 : 3, f0, 1.3066); this.ioBq(c0 + 10, lp ? 0 : 3, f1, 0.5412); this.ioBq(c0 + 15, lp ? 0 : 3, f1, 1.3066);
        let ph = ST[s0], dr = ST[s0 + 1] < 0 ? -1 : 1, cyc = ST[s0 + 3]; if (!(ph >= 0 && ph < len)) ph = dir === 1 ? len - 1 : 0; setPan(panAt(cyc, t0 + ph / NB));
        for (let n = 0; n < N; n++) { const env = Math.min(1, ph / fl, (len - ph) / fl), x = a + ph; let l = rd(L, x) * env, r = rd(R, x) * env;
          for (let q = 0; q < 4; q++) { const c = c0 + q * 5, z = z0 + q * 4; let y = C[c] * l + Z[z]; Z[z] = C[c + 1] * l - C[c + 3] * y + Z[z + 1]; Z[z + 1] = C[c + 2] * l - C[c + 4] * y; l = y; y = C[c] * r + Z[z + 2]; Z[z + 2] = C[c + 1] * r - C[c + 3] * y + Z[z + 3]; Z[z + 3] = C[c + 2] * r - C[c + 4] * y; r = y; }
          gl += pdl; gr += pdr; vl[n] += l * gl; vr[n] += r * gr;
          if (dir === 1) { ph -= rt; if (ph < 0) { ph += len; cyc++; } } else if (dir === 2) { ph += rt * dr; if (ph >= len) { ph = Math.max(0, 2 * len - ph - 1); dr = -1; cyc++; } else if (ph < 0) { ph = Math.min(len - 1, -ph); dr = 1; cyc++; } } else { ph += rt; if (ph >= len) { ph -= len; cyc++; } } }
        ST[s0] = ph; ST[s0 + 1] = dr; ST[s0 + 3] = cyc % 1048576; }
      else { const per = Math.max(0.0625, D[o + 10]), du = bpm / 60 / sr / per; let u = ((this.beat / per) % 1 + 1) % 1, gc = ST[s0 + 2];
        const pt = (uu, wantY) => { const f = uu * 31, i0 = Math.min(30, Math.floor(f)), i1 = i0 + 1, fr = f - i0, b = o + 16; return wantY ? D[b + i0 * 2 + 1] + (D[b + i1 * 2 + 1] - D[b + i0 * 2 + 1]) * fr : D[b + i0 * 2] + (D[b + i1 * 2] - D[b + i0 * 2]) * fr; };
        const yy = clamp(pt(u, 1) + (df + fsh) / 8.966, 0, 1), fc = 40 * Math.pow(500, yy); setPan(panAt(Math.floor(this.beat / per), pt(u, 0))); this.ioBq(c0, 2, fc, Qp); this.ioBq(c0 + 5, 2, fc, Qp); this.ioBq(c0 + 10, 3, 0, 1); this.ioBq(c0 + 15, 3, 0, 1);
        for (let n = 0; n < N; n++) { u += du; if (u >= 1) u -= 1; gc -= 1; if (gc <= 0) { gc += hop; let g = 0, ba = -1; for (let q = 0; q < 4; q++) { const ag = G[(k * 4 + q) * 2 + 1]; if (ag > ba) { ba = ag; g = q; } } const gi = (k * 4 + g) * 2; G[gi] = clamp(pt(u, 0) + dt, 0, 1) * NB; G[gi + 1] = 0; }
          let l = 0, r = 0; for (let q = 0; q < 4; q++) { const gi = (k * 4 + q) * 2, ag = G[gi + 1]; if (ag < gN) { const wv = 0.5 - 0.5 * Math.cos(TAU * ag / gN), x = G[gi] + ag * rt; l += rd(L, x) * wv; r += rd(R, x) * wv; G[gi + 1] = ag + 1; } }
          for (let q = 0; q < 2; q++) { const c = c0 + q * 5, z = z0 + q * 4; let y = C[c] * l + Z[z]; Z[z] = C[c + 1] * l - C[c + 3] * y + Z[z + 1]; Z[z + 1] = C[c + 2] * l - C[c + 4] * y; l = y; y = C[c] * r + Z[z + 2]; Z[z + 2] = C[c + 1] * r - C[c + 3] * y + Z[z + 3]; Z[z + 3] = C[c + 2] * r - C[c + 4] * y; r = y; }
          gl += pdl; gr += pdr; vl[n] += l * gl; vr[n] += r * gr; }
        ST[s0 + 2] = gc; } } }
"""
rep("  sqRender(N) {", JS + "  sqRender(N) {")
open(sys.argv[2],'w',encoding='utf-8').write(s); print('ok')
