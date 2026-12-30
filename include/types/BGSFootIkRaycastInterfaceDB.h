// BGSFootIkRaycastInterfaceDB: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "BSTSingletonSDM.h"
#include "types/BSIFootIkRaycastInterfaceDB.h"

class CachedRaycastData;
class TESObjectREFR;
class hkbCharacter;
class hkbSpatialQueryInterface;

class BGSFootIkRaycastInterfaceDB : public BSIFootIkRaycastInterfaceDB, public BSTSingletonSDM<BGSFootIkRaycastInterfaceDB,BSTSingletonSDMOpStaticBuffer>
{
public:
    virtual ~BGSFootIkRaycastInterfaceDB();
    static void InitSDM();
    void QueryFootIKGraphVar(TESObjectREFR &, bool &, bool &, bool &);
    void ResetFootIKCastResults();
    bool GetCastResults(TESObjectREFR &, bool &) const;
    virtual hkbSpatialQueryInterface *RequestImpl(const hkbCharacter *);

    __declspec(align(8)) uint8_t CharacterCastM[0x30];   // BSTHashMap<hkbCharacter const *,BSTTuple<BSPointerHandle<TESObjectREFR,BSUntypedPointerHan, 0x10
    BSTArray<CachedRaycastData,BSTArrayHeapAllocator> CachedRaycastA;   // 0x40

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void RegisterFootIKData(TESObjectREFR &);
    static void KillSDM();
    void ExtractFootIKGraphVar(TESObjectREFR &);
};   // 0x58
