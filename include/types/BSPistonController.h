// BSPistonController: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/NiCollisionObject.h"

class NiAVObject;
class NiCloningProcess;
class NiObject;
class NiRTTI;
class NiUpdateData;

class BSPistonController : public NiCollisionObject
{
public:
    virtual ~BSPistonController();
    virtual const NiRTTI *GetRTTI() const;
    virtual NiObject *CreateClone(NiCloningProcess &);
    void CopyMembers(BSPistonController *, NiCloningProcess &);
    virtual void UpdateWorldData(NiUpdateData &);

    NiAVObject *pUpperMountTarget;   // 0x18
    void *pUpperMountPoint;   // const BSConnectPoint::Parent *, 0x20
    float fShaftLength;   // 0x28
    float fPistonLength;   // 0x2c
    bool bEnabled;   // 0x30

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    bool QEnabled() const;
    void SetEnabled(bool);
    float QShaftLength() const;
    float QPistonLength() const;
};   // 0x38
