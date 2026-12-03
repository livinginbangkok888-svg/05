// Disposición de la telemetría (igual que TELE en la web)
#pragma once
#include "Fx1.h"
namespace mg {
struct TeleL { int HEAD = 0, VO = 16, LFO = 16 + NV * 5, SRC = LFO + 12, BL = LFO + 20, BR = BL + 64, SPG = BL + 128, WT = BL + 256, OV1 = BL + 384, OV2 = BL + 640, SCL = BL + 896, SCR = BL + 1408, G1 = BL + 1920, G2 = G1 + 1 + NG * 3, SMH = G1 + 2 * (1 + NG * 3), NRM = SMH + NV, OTT = SMH + 2 * NV, G3 = OTT + 18, OTT3 = G3 + 258 + NG * 3, MTR = OTT3 + 6, LTB = MTR + 4, SQ = LTB + 256, BIN = SQ + 2 + 32 * 3, GG = BIN + 6;
  int ARP = GG + GGT, CH = ARP + 33, VX = CH + CHT, VS = VX + VXT, ARR = VS + 2, SC = ARR + 2, FW = SC + 5, IN = SC + 21, RX = SC + 22, SX = SC + 38, MR = SC + 46, DR = SC + 47, DSC = SC + 47 + 36, N = SC + 47 + 36 + 258; };
inline const TeleL& TELE() { static const TeleL t; return t; }
} // namespace mg
