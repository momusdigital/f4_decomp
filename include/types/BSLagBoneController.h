// BSLagBoneController: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPoint3.h"
#include "shared/NiQuaternion.h"
#include "types/NiTimeController.h"

class NiCloningProcess;
class NiObject;
class NiStream;
class NiUpdateData;

class NiPoint3;
class NiQuaternion;
class BSLagBoneController : public NiTimeController
{
public:
    virtual ~BSLagBoneController();
    virtual NiObject *CreateClone(NiCloningProcess &);
    void CopyMembers(BSLagBoneController *, NiCloningProcess &);
    virtual void LoadBinary(NiStream &);
    virtual bool IsEqual(NiObject *);
    static NiObject *CreateObject();
    virtual void Update(NiUpdateData &);
    void SetTargetLocalData();

    NiQuaternion LocalRotation;   // 0x48
    NiPoint3 LocalPosition;   // 0x58
    float fLinVelocity;   // 0x64
    float fRotVelocity;   // 0x68
    float fMaxDistance;   // 0x6c

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void SetLinVelocity(float);
    void SetMaxDistance(float);
    float QLinVelocity() const;
    float QRotVelocity() const;
    const NiPoint3 &QLocalPosition() const;
    const NiQuaternion &QLocalRotation() const;
    float QMaxDistance() const;
};   // 0x70
