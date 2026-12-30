// REFR_LOCK: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class TESKey;
class TESObjectREFR;

struct REFR_LOCK
{
public:
    int GetLockLevel(TESObjectREFR *) const;
    int GetLevel(TESObjectREFR *) const;
    bool IsLocked() const;
    void SetLocked(bool);
    bool IsBroken() const;
    static int NumericValueToEnum(int);

    unsigned char cBaseLevel;   // 0x0
    TESKey *pKey;   // 0x8
    char cFlags;   // 0x10
    unsigned int uiNumTries;   // 0x14

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static bool IsInaccessible(int);
    bool QLeveled() const;
    static unsigned char EnumToNumericValue(int);
};   // 0x18
