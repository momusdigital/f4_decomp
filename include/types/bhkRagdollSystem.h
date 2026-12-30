// bhkRagdollSystem: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/bhkPhysicsSystem.h"

class NiCloningProcess;
class NiObject;
class NiRTTI;
class NiStream;
class hkaPose;
class hkaSkeleton;
class hkbnpRagdollInterface;

class bhkRagdollSystem : public bhkPhysicsSystem
{
public:
    virtual ~bhkRagdollSystem();
    virtual const NiRTTI *GetRTTI() const;
    virtual void LoadBinary(NiStream &);
    virtual NiObject *CreateClone(NiCloningProcess &);
    void CopyMembers(bhkRagdollSystem *, NiCloningProcess &);
    hkbnpRagdollInterface *CreateRagdollInterface() const;
    const hkaSkeleton *GetSkeleton() const;
    bool GetPoseWorldSpace(hkaPose &) const;

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static NiObject *CreateObject();
};   // 0x28
