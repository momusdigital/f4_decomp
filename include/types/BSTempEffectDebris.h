// BSTempEffectDebris: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiAVObject.h"
#include "NiPointer.h"
#include "types/BSTempEffect.h"

class NiAVObject;
class NiRTTI;
class TESObjectREFR;

class BSTempEffectDebris : public BSTempEffect
{
public:
    virtual ~BSTempEffectDebris();
    virtual const NiRTTI *GetRTTI() const;
    void InitHavok(TESObjectREFR *);
    virtual int GetType() const;
    virtual NiAVObject *Get3D() const;
    static void AddtoDebrisCounter(BSTempEffectDebris *);
    static void RemoveFromDebrisCounter(BSTempEffectDebris *);
    static void LimitDebrisObjects();

    NiPointer<NiAVObject> sp3D;   // 0x30
    const char *pFilename;   // 0x38
    bool bUseDebrisCounter;   // 0x40
    bool bForceDelete;   // 0x41
    bool b1stPerson;   // 0x42
};   // 0x48
