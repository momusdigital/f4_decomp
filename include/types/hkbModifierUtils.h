// hkbModifierUtils: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class hkbContext;
class hkbEvent;
class hkbGeneratorOutput;
class hkbModifier;
struct hkbSyncVariableSetup;

class hkbModifierUtils
{
public:
    static void modify(const hkbContext &, hkbModifier &, hkbGeneratorOutput &, float);
    static void handleEvent(const hkbContext &, hkbModifier &, const hkbEvent);
    static void update(const hkbContext &, hkbModifier &, float, hkbSyncVariableSetup &);
    static void enableModifier(const hkbContext &, hkbModifier &);
    static bool disableModifier(const hkbContext &, hkbModifier &);
};   // 0x1
