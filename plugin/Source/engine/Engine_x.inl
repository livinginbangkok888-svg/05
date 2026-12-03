// Engine: Xenotron dentro de la batería (máquina 46). Pendiente de portar el motor XT: de momento la pista con máquina 46 queda en silencio.
#pragma once
namespace mg {
struct Engine::XtHolder { int dummy = 0; };
inline bool Engine::xtReady() const { return false; }
inline void Engine::xtInit() {}
inline void Engine::xtMsg (const Json&) {}
inline int Engine::xtOn() { return 0; }
inline void Engine::lyMix (int) {}
inline void Engine::xtRun (int) {}
inline float** Engine::xtTap() { return nullptr; }
inline void Engine::xtRootOv() {}
} // namespace mg
