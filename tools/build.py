#!/usr/bin/env python3
"""Une web/*.{css,js,html} en un solo N00000-V02.html (navegador) y lo copia a plugin/Resources (interfaz del VST3)."""
import os, shutil, json
R = os.path.join(os.path.dirname(os.path.abspath(__file__)), '..')
rd = lambda n: open(os.path.join(R, n), encoding='utf-8').read()
legacy = json.dumps(json.load(open(os.path.join(R, 'legacy_presets.json'), encoding='utf-8')), ensure_ascii=False, separators=(',', ':')).replace('</', '<\\/')
refp = json.dumps(json.load(open(os.path.join(R, 'ref_presets.json'), encoding='utf-8')), ensure_ascii=False, separators=(',', ':')).replace('</', '<\\/')
html = ('<!doctype html>\n<html lang="es" data-theme="light"><head><meta charset="utf-8"><meta name="viewport" content="width=device-width,initial-scale=1">'
        '<title>N™00000 V.02</title><style>\n' + rd('web/ui.css') + '</style></head>\n<body>\n' + rd('web/body.html') +
        '<script>\n' + rd('web/engine.js').replace('</script', '<\\/script') + '</script>\n<script>\n' + rd('web/wavetables.js') + '</script>\n<script>\nconst EXAMPLE_SVG="' + rd('web/example.txt').strip() +
        '";\nconst HTML_PRESETS=' + legacy + ';\nconst REF_PRESETS=' + refp + ';\n' + rd('web/ui.js') + '</script>\n</body></html>\n')
out = os.path.join(R, 'N00000-V02.html'); open(out, 'w', encoding='utf-8').write(html)
os.makedirs(os.path.join(R, 'plugin', 'Resources'), exist_ok=True); shutil.copy(out, os.path.join(R, 'plugin', 'Resources', 'index.html'))
print('ok', len(html), 'bytes')
