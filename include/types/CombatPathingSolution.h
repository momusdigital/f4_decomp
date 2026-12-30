// CombatPathingSolution: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class BGSLoadGameBuffer;

class BGSSaveGameBuffer;
class NiPoint3A;
class CombatPathingSolution
{
public:
    void Clear();
    void LoadGame(BGSLoadGameBuffer *);

    __declspec(align(8)) uint8_t spPath[0x8];   // BSTSmartPointer<BSPathingSolution,BSTSmartPointerIntrusiveRefCount>, 0x0
    float fPosition;   // 0x8

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    bool CalculateLocation(float, NiPoint3A &) const;
    void SaveGame(BGSSaveGameBuffer *) const;
};   // 0x10
