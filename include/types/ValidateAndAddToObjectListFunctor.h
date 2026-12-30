// ValidateAndAddToObjectListFunctor: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class TESBoundObject;
class TESObjectREFR;

class ValidateAndAddToObjectListFunctor
{
public:
    bool ValidateAndAddToObjectList(TESBoundObject *, bool);

    __declspec(align(8)) uint8_t rActor[0x8];   // const Actor &, 0x0
    TESObjectREFR *pCandidateRef;   // 0x8
    __declspec(align(8)) uint8_t rPackTarget[0x8];   // PackageTarget &, 0x10
    __declspec(align(8)) uint8_t rObjectList[0x8];   // BGSPackageDataObjectList &, 0x18
    bool bStopAfterFirstFind;   // 0x20

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void SetStopAfterFirstFind(bool);
};   // 0x28
