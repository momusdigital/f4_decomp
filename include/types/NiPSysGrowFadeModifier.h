// NiPSysGrowFadeModifier: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/NiPSysModifier.h"

class NiCloningProcess;
class NiObject;
class NiRTTI;

class NiPSysGrowFadeModifier : public NiPSysModifier
{
public:
    virtual ~NiPSysGrowFadeModifier();
    virtual const NiRTTI *GetRTTI() const;
    virtual NiObject *CreateClone(NiCloningProcess &);
    void CopyMembers(NiPSysGrowFadeModifier *, NiCloningProcess &);
    static NiObject *CreateObject();

    float m_fGrowTime;   // 0x30
    unsigned short m_usGrowGeneration;   // 0x34
    float m_fFadeTime;   // 0x38
    unsigned short m_usFadeGeneration;   // 0x3c
    float m_fBaseScale;   // 0x40
};   // 0x48
