// hkbUtils: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class hkClass;
class hkClassMember;
class hkQuaternionf;
class hkVector4f;
class hkbEventQueue;

class hkbSymbolIdMap;
class hkbUtils
{
public:
    static void alignLocalAxis(const hkQuaternionf &, const hkQuaternionf &, const hkVector4f &, const hkVector4f &, hkQuaternionf &, float, float);
    static void *findMemberByPath(void *, const char *, int &, const hkClass *&, const hkClassMember *&, void *&);
    static void removeDuplicateEvents(hkbEventQueue &);
    static float calcTimeDeltaAdjustedGain(float, float, float);

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static int convertInternalIdToInternalId(const hkbSymbolIdMap *, const hkbSymbolIdMap *, const int);
};   // 0x1
