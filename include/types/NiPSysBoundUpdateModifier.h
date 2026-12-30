// NiPSysBoundUpdateModifier: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/NiPSysModifier.h"

class BSStripPSysData;
class NiBound;
class NiColorA;
class NiMeshPSysData;
class NiObject;
class NiPSysData;
class NiParticleSystem;
class NiPoint3;
class NiRTTI;
class NiStream;

class NiCloningProcess;
class NiPSysBoundUpdateModifier : public NiPSysModifier
{
public:
    virtual ~NiPSysBoundUpdateModifier();
    virtual const NiRTTI *GetRTTI() const;
    virtual bool RegisterStreamables(NiStream &);
    static NiObject *CreateObject();
    virtual bool Update(float, NiPSysData *, NiPoint3 *, NiPoint3 *, NiColorA *);
    void SetUpdateSkip(short);
    virtual void SetSystemPointer(NiParticleSystem *);
    void UpdateMeshBounds(float, NiMeshPSysData *);
    void UpdateStripBounds(float, BSStripPSysData *, NiPoint3 *);

    short m_sUpdateSkip;   // 0x30
    unsigned short m_usUpdateCount;   // 0x32
    NiBound *m_pkSkipBounds;   // 0x38

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void CopyMembers(NiPSysBoundUpdateModifier *, NiCloningProcess &);
};   // 0x40
