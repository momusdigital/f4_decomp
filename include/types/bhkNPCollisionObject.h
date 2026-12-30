// bhkNPCollisionObject: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPointer.h"
#include "types/bhkNPCollisionObjectBase.h"

class CFilter;
class NiAVObject;
class NiCloningProcess;
class NiObject;
class NiRTTI;
class NiStream;
class NiUpdateData;
class bhkPhysicsSystem;
class bhkWorld;
class hkAabb;
class hkTransformf;
class hkVector4f;
class hknpBSWorld;
class hknpBody;
struct hknpBodyId;
class hknpShape;

class bhkNPCollisionObject : public bhkNPCollisionObjectBase
{
public:
    virtual ~bhkNPCollisionObject();
    virtual void CreateInstance(bhkWorld &);
    virtual void AddToWorld(bhkWorld &);
    virtual void RemoveFromWorld();
    virtual bool SetCollisionFilterInfo(CFilter);
    virtual const NiRTTI *GetRTTI() const;
    virtual NiObject *CreateClone(NiCloningProcess &);
    void CopyMembers(bhkNPCollisionObject *, NiCloningProcess &);
    virtual void LoadBinary(NiStream &);
    virtual void LinkObject(NiStream &);
    virtual bool RegisterStreamables(NiStream &);
    virtual void SaveBinary(NiStream &);
    void SetMotionType(int) const;
    void ForceNoSync();
    virtual bhkNPCollisionObject *IsbhkNPCollisionObject();
    static bhkNPCollisionObject *Getbhk(const bhkWorld *, const hknpBodyId &);
    static bhkNPCollisionObject *Getbhk(const hknpBSWorld *, const hknpBodyId &);
    static bhkNPCollisionObject *Getbhk(const hknpBody &);
    static bhkNPCollisionObject *GetbhkNPCollisionObject(NiAVObject *);
    unsigned int QSystemBodyIdx() const;
    const hknpBody *GetBody() const;
    hknpBody *AccessBody();
    hknpBodyId GetBodyId() const;
    const hknpShape *GetShape() const;
    const hknpBSWorld *GetWorld() const;
    hknpBSWorld *AccessWorld() const;
    bool GetLinearVelocity(hkVector4f &) const;
    bool SetLinearVelocity(const hkVector4f &);
    bool GetAngularVelocity(hkVector4f &) const;
    bool SetAngularVelocity(const hkVector4f &);
    bool GetVelocity(hkVector4f &, hkVector4f &) const;
    bool SetVelocity(const hkVector4f &, const hkVector4f &);
    bool GetPreviousLinearVelocity(hkVector4f &) const;
    bool GetPreviousAngularVelocity(hkVector4f &) const;
    bool ApplyLinearImpulse(const hkVector4f &);
    bool ApplyAngularImpulse(const hkVector4f &);
    bool ApplyPointImpulseAt(const hkVector4f &, const hkVector4f &);
    bool ApplyHardKeyframe(const hkTransformf &, float);
    bool GetTransform(hkTransformf &) const;
    bool SetTransform(const hkTransformf &);
    float GetMass() const;
    bool SetMass(float);
    float GetMassFromSystemData() const;
    CFilter GetCollisionFilterInfo() const;
    bool GetCenterOfMassInWorld(hkVector4f &) const;
    bool IsTrigger() const;
    bool IsBodyConstrainedToWorld() const;
    bool IsBodyConstrained() const;
    bool IsCompoundBody() const;
    bool IsBodyFirstAttachedToMotion() const;
    bool IsBodyStaticOrKeyframed() const;
    bool IsBodyStatic() const;
    bool IsBodyKeyframed() const;
    bool IsActive() const;
    bool IsAddedToWorld() const;
    bool IsPendingAddToWorld() const;
    bool HasInstance() const;
    bool GetAabb(hkAabb &) const;
    static void ResetSim(NiAVObject *, bool);
    virtual void UpdateWorldData(NiUpdateData &);
    void ForceNewDynamicMotion(float);
    void ReleaseSystemInstance();
    virtual void LockMotionImpl();

    NiPointer<bhkPhysicsSystem> spSystem;   // 0x20
    unsigned int uiSystemBodyIdx;   // 0x28

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static NiObject *CreateObject();
    void hktoNiTransform();
    void NitohkTransform();
    void ClearVelocities();
    bhkPhysicsSystem *QPhysicsSystem() const;
    bool RemoveProperty(unsigned short) const;
};   // 0x30
