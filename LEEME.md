# N00000 V.59 — VST3 (JUCE + C++)

Motor escrito **desde cero en C++**, traducido línea a línea del motor de la web N00000 V59 y comprobado contra él
(misma salida, diferencias de 0.00000003: precisión de coma flotante).

## Compilar en GitHub
1. Sube esta carpeta a un repositorio de GitHub (con la carpeta `.github`).
2. Pestaña **Actions** → "Compilar N00000 V.59 VST3 (Windows)" se ejecuta sola en cada push (o pulsa *Run workflow*).
3. Cuando termine, descarga el artefacto **N00000-V59-VST3-Windows** → dentro está `N00000 V.59.vst3`.
4. Cópialo a `C:\Program Files\Common Files\VST3` (o usa `instalar_vst3.bat` como administrador).

## Qué incluye
- Sinte completo (Mega: raw / sample / osc / wavetable / sampler / scan, imagen, granuladores 1-3, G-Glitch, Arp, Chops, Vocoder,
  Stretch verb, delays, reverb, binaural, espectral A/B/C, sidechain, externals, rack de inserción por fuente, arrange…).
- Drums (G-Glitch drums: 45 máquinas, samples, secuenciador, variaciones live, sub, SENDS/MOD, FX por pista, EK, línea de FX de batería).
- Mixer con medidores; MASTER OUT; sin limitador ni soft-clip salvo que actives "Master clip".
- MIDI del DAW y tempo/posición del DAW.
- **Salidas separadas**: Main + OUT 2…16.
  - Fuentes del sinte (Pad, Grains, G-Glitch, Arp, Chops, Vocoder, FX) → selector OUT debajo de cada canal del Mixer (OUT 2-8).
  - Cada pista de batería → selector OUT debajo de su canal en el Mixer (OUT 2-16).
  - En FL Studio: botón derecho en el plugin → *Outputs* / en Ableton: activa las salidas en el selector de entrada de cada pista ("N00000 V.59 · Out 3"…).

## Pendiente
- Máquina **Xenotron** (máquina 46 dentro de una pista de batería): en esta versión esa pista suena en silencio. Se añade en la siguiente entrega.

## Pruebas
`test/` contiene las comparaciones web ↔ C++ (node + g++).
