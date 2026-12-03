#!/bin/bash
# base (antes de esta ronda) -> orden FX (motor) -> estilo secciones -> módulos FX -> pulido
set -e
for t in web plug; do
  python3 /home/claude/ord/ord_js.py /tmp/${t}_before_ord.html /tmp/${t}_a.html >/dev/null
  python3 /home/claude/r9/wt_js.py /tmp/${t}_a.html /tmp/${t}_a2.html >/dev/null; mv /tmp/${t}_a2.html /tmp/${t}_a.html
  python3 /home/claude/r6/fxu_js.py /tmp/${t}_a.html /tmp/${t}_a2.html >/dev/null; mv /tmp/${t}_a2.html /tmp/${t}_a.html
  python3 /home/claude/r10/io_js.py /tmp/${t}_a.html /tmp/${t}_a2.html >/dev/null; mv /tmp/${t}_a2.html /tmp/${t}_a.html
  python3 /home/claude/r13/gs_js.py /tmp/${t}_a.html /tmp/${t}_a2.html >/dev/null; mv /tmp/${t}_a2.html /tmp/${t}_a.html
  python3 /home/claude/r13/ln_js.py /tmp/${t}_a.html /tmp/${t}_a2.html >/dev/null; mv /tmp/${t}_a2.html /tmp/${t}_a.html
  python3 /home/claude/r3/solo_js.py /tmp/${t}_a.html /tmp/${t}_a2.html >/dev/null; mv /tmp/${t}_a2.html /tmp/${t}_a.html
  python3 /home/claude/r3/cslen_js.py /tmp/${t}_a.html /tmp/${t}_a2.html >/dev/null; mv /tmp/${t}_a2.html /tmp/${t}_a.html
  python3 /home/claude/r4/roll_js.py /tmp/${t}_a.html /tmp/${t}_a2.html >/dev/null; mv /tmp/${t}_a2.html /tmp/${t}_a.html
  python3 /home/claude/r7/vf_js.py /tmp/${t}_a.html /tmp/${t}_a2.html >/dev/null; mv /tmp/${t}_a2.html /tmp/${t}_a.html
  python3 /home/claude/r5/live_js.py /tmp/${t}_a.html /tmp/${t}_a2.html >/dev/null; mv /tmp/${t}_a2.html /tmp/${t}_a.html
  python3 /home/claude/r5/dq_js.py /tmp/${t}_a.html /tmp/${t}_a2.html >/dev/null; mv /tmp/${t}_a2.html /tmp/${t}_a.html
  python3 /home/claude/r8/refill_js.py /tmp/${t}_a.html /tmp/${t}_a2.html >/dev/null; mv /tmp/${t}_a2.html /tmp/${t}_a.html
  python3 /home/claude/r3/lfo_js.py /tmp/${t}_a.html /tmp/${t}_a2.html >/dev/null; mv /tmp/${t}_a2.html /tmp/${t}_a.html
  python3 /home/claude/ui/ui_style.py /tmp/${t}_a.html /tmp/${t}_b.html >/dev/null
  python3 /home/claude/ord/ord_ui2.py /tmp/${t}_b.html /tmp/${t}_c.html >/dev/null
  if [ -f /home/claude/ui/ui_polish.py ]; then python3 /home/claude/ui/ui_polish.py /tmp/${t}_c.html /tmp/${t}_out.html >/dev/null; else cp /tmp/${t}_c.html /tmp/${t}_out.html; fi
  python3 /home/claude/r4/roll_ui.py /tmp/${t}_out.html /tmp/${t}_r4.html >/dev/null; cp /tmp/${t}_r4.html /tmp/${t}_out.html
  python3 /home/claude/r5/fxon_ui.py /tmp/${t}_out.html /tmp/${t}_fx.html >/dev/null; cp /tmp/${t}_fx.html /tmp/${t}_out.html
  python3 /home/claude/r9/wt_ui.py /tmp/${t}_out.html /tmp/${t}_wt.html >/dev/null; cp /tmp/${t}_wt.html /tmp/${t}_out.html
  python3 /home/claude/r9/wtview_ui.py /tmp/${t}_out.html /tmp/${t}_wv.html >/dev/null; cp /tmp/${t}_wv.html /tmp/${t}_out.html
  python3 /home/claude/r10/io_ui.py /tmp/${t}_out.html /tmp/${t}_io.html >/dev/null; cp /tmp/${t}_io.html /tmp/${t}_out.html
  python3 /home/claude/r13/gs_ui.py /tmp/${t}_out.html /tmp/${t}_gsu.html >/dev/null; cp /tmp/${t}_gsu.html /tmp/${t}_out.html
  python3 /home/claude/r8/refill_ui.py /tmp/${t}_out.html /tmp/${t}_rf.html >/dev/null; cp /tmp/${t}_rf.html /tmp/${t}_out.html
  python3 /home/claude/r7/drone_ui.py /tmp/${t}_out.html /tmp/${t}_dr.html >/dev/null; cp /tmp/${t}_dr.html /tmp/${t}_out.html
  python3 /home/claude/ui/ui_redesign.py /tmp/${t}_out.html /tmp/${t}_rd.html >/dev/null; cp /tmp/${t}_rd.html /tmp/${t}_out.html
  python3 /home/claude/r12/hdr_ui.py /tmp/${t}_out.html /tmp/${t}_hd.html >/dev/null; cp /tmp/${t}_hd.html /tmp/${t}_out.html
  python3 /home/claude/r13/off_ui.py /tmp/${t}_out.html /tmp/${t}_of.html >/dev/null; cp /tmp/${t}_of.html /tmp/${t}_out.html
  python3 /home/claude/r13/mx2_ui.py /tmp/${t}_out.html /tmp/${t}_mx.html >/dev/null; cp /tmp/${t}_mx.html /tmp/${t}_out.html
  python3 /home/claude/r13/sc2_ui.py /tmp/${t}_out.html /tmp/${t}_sc.html >/dev/null; cp /tmp/${t}_sc.html /tmp/${t}_out.html
done
echo built
