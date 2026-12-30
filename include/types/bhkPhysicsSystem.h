// bhkPhysicsSystem: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiObject.h"

class NiCloningProcess;
class NiObject;
class NiRTTI;
class NiStream;
class bhkWorld;
class hkTransformf;
class hknpBSWorld;
struct hknpBodyCinfo;
struct hknpBodyId;
class hknpConstraintCinfo;
struct hknpMotionCinfo;
class hknpPhysicsSystem;
class hknpPhysicsSystemData;

class hknpMaterial;
class bhkPhysicsSystem : public NiObject
{
public:
    virtual ~bhkPhysicsSystem();
    virtual void CreateUniqueSystem();
    virtual void RemoveSubSystemFromWorld();
    virtual hknpPhysicsSystem *CreateInstanceImpl(bhkWorld &, const hkTransformf &);
    virtual const NiRTTI *GetRTTI() const;
    virtual void LoadBinary(NiStream &);
    virtual NiObject *CreateClone(NiCloningProcess &);
    void CopyMembers(bhkPhysicsSystem *, NiCloningProcess &);
    bool CreateInstance(bhkWorld &, const hkTransformf &);
    bool ReleaseInstance();
    bool HasInstance() const;
    bool IsSameInstance(hknpPhysicsSystem *) const;
    hknpBodyId GetBodyId(unsigned int) const;
    bool ContainsBodyId(hknpBodyId) const;
    hknpBSWorld *accessWorld();
    bhkWorld *accessBhkWorld();
    const hknpBSWorld *getWorld() const;
    const bhkWorld *getBhkWorld() const;
    bool AddToWorld();
    bool RemoveFromWorld();
    bool ChangeWorld(bhkWorld &, const hkTransformf &);
    const hknpBodyCinfo &GetBodyCinfo(unsigned int) const;
    const hknpMotionCinfo &GetMotionCinfo(unsigned int) const;
    const hknpConstraintCinfo &GetConstraintCinfo(unsigned int) const;
    unsigned int GetNumConstraintCinfo() const;
    unsigned int GetNumMotionCinfo() const;
    hknpPhysicsSystemData *AccessSystemData();

    __declspec(align(8)) uint8_t spSystemData[0x8];   // hkRefPtr<hknpPhysicsSystemData>, 0x10
    __declspec(align(8)) uint8_t spSystemInstance[0x8];   // hkRefPtr<hknpPhysicsSystem>, 0x18
    bool ActivateOnAdd;   // 0x20

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static NiObject *CreateObject();
    bool HasInstanceInWorld(bhkWorld &) const;
    void SetActivateOnAdd(bool);
    const hknpMaterial &GetMaterialCinfo(unsigned int) const;
    unsigned int GetNumBodies() const;
};   // 0x28
