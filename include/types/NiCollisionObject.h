// NiCollisionObject: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiObject.h"

class NiAVObject;
class NiCloningProcess;
class NiObject;
class NiRTTI;
class NiStream;
class NiUpdateData;

class NiCollisionObject : public NiObject
{
public:
    virtual ~NiCollisionObject();
    virtual void SetSceneGraphObject(NiAVObject *);
    virtual void UpdateWorldData(NiUpdateData &);
    virtual void Initialize(void *);
    virtual void Convert(unsigned int, void *);
    virtual const NiRTTI *GetRTTI() const;
    void CopyMembers(NiCollisionObject *, NiCloningProcess &);
    virtual void LoadBinary(NiStream &);
    virtual void LinkObject(NiStream &);
    virtual bool RegisterStreamables(NiStream &);
    virtual void SaveBinary(NiStream &);
    virtual bool IsEqual(NiObject *);
    static NiObject *CreateObject();
    NiAVObject *GetSceneGraphObject() const;

    NiAVObject *m_pkSceneObject;   // 0x10
};   // 0x18
