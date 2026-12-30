// NiPSysMeshUpdateModifier: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiAVObject.h"
#include "NiPointer.h"
#include "shared/NiTObjectArray.h"
#include "types/NiPSysModifier.h"

class NiAVObject;
class NiCloningProcess;
class NiColorA;
class NiObject;
class NiPSysData;
class NiPoint3;
class NiRTTI;
class NiStream;

class NiPSysMeshUpdateModifier : public NiPSysModifier
{
public:
    virtual ~NiPSysMeshUpdateModifier();
    virtual const NiRTTI *GetRTTI() const;
    virtual NiObject *CreateClone(NiCloningProcess &);
    void CopyMembers(NiPSysMeshUpdateModifier *, NiCloningProcess &);
    virtual void SaveBinary(NiStream &);
    virtual bool IsEqual(NiObject *);
    static NiObject *CreateObject();
    virtual bool Update(float, NiPSysData *, NiPoint3 *, NiPoint3 *, NiColorA *);
    virtual void Initialize(NiPSysData *, unsigned short, NiPoint3 *);
    void SetMeshAt(unsigned int, NiAVObject *, NiPointer<NiAVObject> &);
    unsigned int GetMeshCount() const;

    NiTObjectArray<NiPointer<NiAVObject> > m_kMeshes;   // 0x30
};   // 0x48
