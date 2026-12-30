// bhkWorld: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSReadWriteLock.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "NiObject.h"
#include "types/bhkCharProxyManager.h"
#include "types/bhkCharRigidBodyManager.h"
#include "types/hkVector4f.h"

class NiAVObject;
class NiPoint3;
class NiRTTI;
struct WindUpdateData;
class bhkCharacterController;
struct bhkIAddToWorld;
class bhkIWorldStepListener;
class bhkPickData;
class bhkTrapListener;
class hkTransformf;
class hkVector4f;
class hknpBSWorld;
struct hknpBodyId;
class hknpPhysicsSystem;
class hknpRagdoll;
class hknpRagdollData;
struct hknpWorldCinfo;

class hclBSClothParameterizedWindAction;
class hknpPhysicsSystemData;
class hknpWorld;
class bhkWorld : public NiObject
{
public:
    virtual ~bhkWorld();
    virtual bool Update(unsigned int);
    virtual void Init(const hknpWorldCinfo &);
    virtual const NiRTTI *GetRTTI() const;
    void SetOrigin(const NiPoint3 &);
    void GetOrigin(NiPoint3 &) const;
    void SethkOrigin(const hkVector4f &);
    const hkVector4f &GetGravity() const;
    void AddTrapListener(bhkTrapListener *);
    static void SetDeltaTime(float, bool, bool);
    void InitializeClothJobs(unsigned int);
    void BuildClothJobsForStep(void *, void *);
    bool IsBodyAdded(hknpBodyId) const;
    static void InitSystem();
    static void QuitSystem();
    static void GarbageCollectHavokThreadMemory();
    static void GarbageCollectHavokMemory();
    bool PickObject(bhkPickData &);
    bool AddObjects(NiAVObject *, bool, bool, unsigned int, bool, const bhkIAddToWorld *);
    bool AddObjectsAndMoveController(NiAVObject *, NiAVObject *);
    static bool RemoveObjects(NiAVObject *, bool, bool);
    static bool SetCollisionGroup(NiAVObject *, unsigned int, bool, bool);
    static bool SetMotion(NiAVObject *, int, bool, bool, bool);
    static bool UpdatePosition(NiAVObject *, bool, bool);
    static bool Enable(NiAVObject *, bool, bool, bool);
    static bool SetDismemberedLimb(NiAVObject *, bool, bool);
    static bool KillHavok(NiAVObject *, bool);
    static bool Activate(NiAVObject *, bool, bool, bool);
    static bool IsActive(NiAVObject *, bool, bool);
    static bool EnableCollision(NiAVObject *, bool, bool, bool);
    static void SetPickCountOverride(bool);
    void AddPhysicsStepListener(bhkIWorldStepListener &);
    bool RemovePhysicsStepListener(bhkIWorldStepListener &);
    hknpBSWorld *AccessNPWorld() const;
    bool RegisterCharacterForNextUpdate(bhkCharacterController &);
    bool UnregisterCharacterForNextUpdate(bhkCharacterController &);
    bool IsCharacterRegisteredForNextUpdate(bhkCharacterController &);
    void AddPhysicsSystem(hknpPhysicsSystem &, bool);
    void RemovePhysicsSystem(hknpPhysicsSystem &);
    hknpRagdoll *CreateRagdollInstance(hknpRagdollData &, const hkTransformf &);
    void UpdateGlobalWindValues(const WindUpdateData &);
    void SetGlobalWindActivated(bool);
    void ScaleSolverInfo();
    void ResizeClothBuffer(unsigned int);

    __declspec(align(8)) uint8_t spTaskQueue[0x8];   // hkRefPtr<hkTaskQueue>, 0x10
    BSTArray<bhkIWorldStepListener *,BSTArrayHeapAllocator> StepListenerA;   // 0x18
    __declspec(align(8)) uint8_t spBehaviorInterface[0x8];   // hkRefPtr<hkbnpPhysicsInterface>, 0x30
    BSReadWriteLock CharProxyManagerLock;   // 0x38
    BSReadWriteLock CharRigidBodyManagerLock;   // 0x40
    BSReadWriteLock StepListenerALock;   // 0x48
    hkVector4f Origin;   // 0x50
    __declspec(align(8)) uint8_t spWorldNP[0x8];   // hkRefPtr<hknpBSWorld>, 0x60
    bhkCharProxyManager CharProxyManager;   // 0x68
    bhkCharRigidBodyManager CharRigidBodyManager;   // 0xd8
    __declspec(align(8)) uint8_t spClothWorld[0x8];   // hkRefPtr<hclBSWorld>, 0x148
    char *pClothStepBuffer;   // 0x150
    int iClothStepBufferSize;   // 0x158
    int eAdditionMode;   // 0x15c
    bhkTrapListener *pTrapListener;   // 0x160
    float fOriginalTau;   // 0x168
    float fOriginalDamping;   // 0x16c
    bool bGlobalWindActivated;   // 0x170
    bool bAdded;   // 0x171
    bool bEnabled;   // 0x172

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    const hkVector4f &GethkOrigin() const;
    void FinishClothStep();
    static bhkWorld *Getbhk(const hknpWorld *);
    static bhkWorld *Getbhk(const hknpBSWorld *);
    static void SetRecFunction(int, void *);
    static void *GetRecFunction(int);
    bool SaveSnapshot(const char *);
    static void SetMaxPickTimeNormal(float);
    static void SetMaxPickTimeVATS(float);
    hknpPhysicsSystem *CreatePhysicsSystemInstance(hknpPhysicsSystemData &, const hkTransformf &);
    static unsigned int QNumClothUpdateSteps();
    static float QStepTime();
    static hclBSClothParameterizedWindAction *GetRandomWindActionFromPool();
};   // 0x180
