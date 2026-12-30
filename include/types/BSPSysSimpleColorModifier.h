// BSPSysSimpleColorModifier: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/NiColorA.h"
#include "types/NiPSysModifier.h"

class NiCloningProcess;
class NiObject;
class NiParticleSystem;
class NiStream;

class BSPSysSimpleColorModifier : public NiPSysModifier
{
public:
    virtual ~BSPSysSimpleColorModifier();
    virtual NiObject *CreateClone(NiCloningProcess &);
    void CopyMembers(BSPSysSimpleColorModifier *, NiCloningProcess &);
    virtual void SaveBinary(NiStream &);
    virtual bool IsEqual(NiObject *);
    static NiObject *CreateObject();
    virtual void SetSystemPointer(NiParticleSystem *);
    void EnsureUniqueMaterials();

    NiColorA kColor1;   // 0x30
    NiColorA kColor2;   // 0x40
    NiColorA kColor3;   // 0x50
    float fFadeInPct;   // 0x60
    float fFadeOutPct;   // 0x64
    float fColor1EndPct;   // 0x68
    float fColor2StartPct;   // 0x6c
    float fColor2EndPct;   // 0x70
    float fColor3StartPct;   // 0x74
    bool bSetupSystem;   // 0x78
};   // 0x80
