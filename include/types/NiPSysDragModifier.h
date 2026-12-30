// NiPSysDragModifier: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPoint3.h"
#include "types/NiPSysModifier.h"

class NiAVObject;
class NiColorA;
class NiObject;
class NiPSysData;
class NiPoint3;
class NiRTTI;

class NiCloningProcess;
class NiPSysDragModifier : public NiPSysModifier
{
public:
    virtual ~NiPSysDragModifier();
    virtual const NiRTTI *GetRTTI() const;
    static NiObject *CreateObject();
    virtual bool Update(float, NiPSysData *, NiPoint3 *, NiPoint3 *, NiColorA *);

    NiAVObject *m_pkDragObj;   // 0x30
    NiPoint3 m_kDragAxis;   // 0x38
    float m_fPercentage;   // 0x44
    float m_fRange;   // 0x48
    float m_fFalloff;   // 0x4c

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void CopyMembers(NiPSysDragModifier *, NiCloningProcess &);
};   // 0x50
