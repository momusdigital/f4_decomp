// Functions of bshavok/bhkCharRigidBodyController in the original source (src: PDB 1.10.155).
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_bhkCharRigidBodyController
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "NiPoint3.h"
#include "BSTEventSource.h"
#include "NiPointer.h"
#include "stddef.h"
#include "types/bhkNPCollisionObject.h"
#include "types/hknpCharacterRigidBodyListener.h"
extern "C" __declspec(align(16)) const int hkVector4fComparison_maskToComparison_bhkCharRigidBodyController[16 * 4];

// @f4 0x141dca1a0  bshavok/bhkCharRigidBodyController.cpp:671
#pragma push_macro("HK_MASKTOCMP_F")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_bhkCharRigidBodyController
   // the float comparison mask table

extern unsigned long hkMonitorStream_m_instance;   // hkMonitorStream's thread-local slot
extern const char str_Et[];    // the timer end command
extern int bhkWorld_uiNumPhysicsStepsS;
extern const float fHk2BSScaleSC_bhkCharRigidBodyController;       // fHk2BSScaleSC

// src: hk2014 monitor stream layout (as in other matched units)
class hkMonitorStream
{
public:
    struct TimerCommand
    {
        const char* m_commandAndMonitor;
        hkUint32 m_time0;
        hkUint32 m_time1;
    };
    char* m_start;
    char* m_end;
    char* m_capacity;
    char* m_capacityMinus16;
    hkBool m_isBufferAllocatedOnTheHeap;
};

// An array whose first elements live in a stack buffer, the rest on the heap.  // src: reasoned (hk2014 hkLocalArray)
template <typename T>
class hkLocalArray : public hkArray<T>
{
public:
    __forceinline hkLocalArray(int capacity)
        : m_initialCapacity(capacity)
    {
        this->m_data = hkAllocateStack<T>(capacity);
        this->m_capacityAndFlags = capacity | hkArray<T>::DONT_DEALLOCATE_FLAG;
        m_localMemory = this->m_data;
    }

    __forceinline ~hkLocalArray()
    {
        if (!wasReallocated())
            this->clear();
        hkDeallocateStack<T>(m_localMemory, m_initialCapacity);
    }

    bool wasReallocated() const { return m_localMemory != this->m_data; }

    T* m_localMemory;
    int m_initialCapacity;
};

class hknpSolverData;

// src: reasoned (64-byte contact record)
class hknpCharacterRigidBody
{
public:
    struct ContactPointInfo
    {
        hkVector4f m_position;           // 00
        hkVector4f m_normal;             // 10
        hkVector4f m_velocity;           // 20
        hkVector4f m_bodyInfo;           // 30
    };

    hkUint8 m_unk00[0x98];
    int m_numContacts;                   // 98  src: reasoned
};

class bhkCharacterRigidBody
{
public:
    void* m_vtable;                                       // 00
    void* m_owner;                                        // 08
    hknpCharacterRigidBody* m_characterRigidBody;         // 10  src: reasoned
};

// src: reasoned (the event carries the controller's position in game units)
class bhkCharacterMoveFinishEvent
{
public:
    NiPoint3 kPosition;
};

template <>
class BSTEventSource<bhkCharacterMoveFinishEvent>
{
public:
    void Notify(const bhkCharacterMoveFinishEvent& arEvent);

    BSSpinLock mLock;
    BSTArray<BSTEventSink<bhkCharacterMoveFinishEvent>*, BSTArrayHeapAllocator> pSinksA;
    BSTArray<BSTEventSink<bhkCharacterMoveFinishEvent>*, BSTArrayHeapAllocator> pPendingRegistersA;
    BSTArray<BSTEventSink<bhkCharacterMoveFinishEvent>*, BSTArrayHeapAllocator> pPendingUnregistersA;
    unsigned char cNotifying;
};

class bhkCharacterController
{
public:
    virtual void v00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void v03();
    virtual void v04();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual void IsParticleSystem();
    virtual void IsLinesGeom();
    virtual void IsLight();
    virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject();
    virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint();
    virtual void IsbhkNPCollisionObject();
    virtual void CreateClone();
    virtual void LoadBinary();
    virtual void LinkObject();
    virtual void RegisterStreamables();
    virtual void SaveBinary();
    virtual void IsEqual();
    virtual void ProcessClone();
    virtual void PostLinkObject();
    virtual void StreamCanSkip();
    virtual void GetStreamableRTTI();
    virtual void GetBlockAllocationSize();
    virtual void GetGroup();
    virtual void SetGroup();
    virtual void IsNiControllerManager();
    virtual void SetSceneGraphObject();
    virtual void UpdateWorldData();
    virtual void Initialize();
    virtual void Convert();
    virtual void LockMotionImpl();
    virtual void CreateInstance();
    virtual void AddToWorld();
    virtual void RemoveFromWorld();
    virtual void SetCollisionFilterInfo();
    virtual void GetKeepDistanceImpl();
    virtual void InitPhysicsSystemImpl();
    virtual void v51();
    virtual void SetPositionImpl();
    virtual void GetPositionImpl(hkVector4f& arPos, bool abApplyCenterOffset) const;   // 1a8

    bool CalculatePitchAndRoll();

    hkUint8 m_unk08[0x28];
    BSTEventSource<bhkCharacterMoveFinishEvent> kMoveFinishEventSource;   // 30  src: reasoned
    hkUint8 m_unk88[0x108];
    hkVector4f kVelocityMod;                                             // 190 src: reasoned
    hkUint8 m_unk1a0[0x160];
    hkUint32 uiFlags;                                                    // 300 src: reasoned
    hkUint8 m_unk304[0x14c];
};


bool bhkNPCollisionObject_IsPendingAddToWorld(bhkCharacterController* apController);   // bhkNPCollisionObject::IsPendingAddToWorld (folded body)

class bhkCharRigidBodyController : public bhkCharacterController, public hknpCharacterRigidBodyListener
{
public:
    void AfterWholePhysicsUpdate(BSTArray<NiPointer<bhkNPCollisionObject>, BSTArrayHeapAllocator>* apDeferredReleaseColObjs);

private:
    void PostCollide(hknpCharacterRigidBody* apCharRigidBody, hknpSolverData* apSolverData,
                     hkArray<hknpCharacterRigidBody::ContactPointInfo, hkContainerHeapAllocator>& arContacts,
                     BSTArray<NiPointer<bhkNPCollisionObject>, BSTArrayHeapAllocator>* apDeferredReleaseColObjs);
    void CheckStickyCollisions();

public:
    bhkCharacterRigidBody CharRigidBody;   // 460
};

static_assert(offsetof(bhkCharacterController, kMoveFinishEventSource) == 0x30, "movement lock");
static_assert(offsetof(bhkCharacterController, kVelocityMod) == 0x190, "velocity");
static_assert(offsetof(bhkCharacterController, uiFlags) == 0x300, "flags");
static_assert(offsetof(bhkCharRigidBodyController, CharRigidBody) == 0x460, "rigid body");

// src: PC_PDB_2019 0x141dca1a0
void bhkCharRigidBodyController::AfterWholePhysicsUpdate(BSTArray<NiPointer<bhkNPCollisionObject>, BSTArrayHeapAllocator>* apDeferredReleaseColObjs)
{
    hkMonitorStream& stream = *static_cast<hkMonitorStream*>(TlsGetValue(hkMonitorStream_m_instance));
    if (stream.m_end < stream.m_capacityMinus16)
    {
        hkMonitorStream::TimerCommand* h = reinterpret_cast<hkMonitorStream::TimerCommand*>(stream.m_end);
        h->m_commandAndMonitor = "TtRB-FinishPhysicsStep";
        h->m_time0 = hkUint32(__rdtsc());
        stream.m_end = reinterpret_cast<char*>(h + 1);
    }

    if (bhkWorld_uiNumPhysicsStepsS == 0 && !bhkNPCollisionObject_IsPendingAddToWorld(this))
    {
        hkLocalArray<hknpCharacterRigidBody::ContactPointInfo> tempContactA(10);
        PostCollide(CharRigidBody.m_characterRigidBody, 0, tempContactA, apDeferredReleaseColObjs);
    }

    hkVector4f posHK;
    GetPositionImpl(posHK, true);
    const bool bSkipMoveFinishEvent = (uiFlags >> 17) & 1;
    NiPoint3 kPosition;
    kPosition.x = posHK.getComponent(0).getReal() * fHk2BSScaleSC_bhkCharRigidBodyController;
    kPosition.y = posHK.getComponent(1).getReal() * fHk2BSScaleSC_bhkCharRigidBodyController;
    kPosition.z = posHK.getComponent(2).getReal() * fHk2BSScaleSC_bhkCharRigidBodyController;
    if (!bSkipMoveFinishEvent)
    {
        bhkCharacterMoveFinishEvent kEvent;
        kEvent.kPosition = kPosition;
        kMoveFinishEventSource.Notify(kEvent);
    }

    CheckStickyCollisions();
    kVelocityMod.setZero();
    if (CharRigidBody.m_characterRigidBody)
        CharRigidBody.m_characterRigidBody->m_numContacts = 0;
    const bool bSkipPitchAndRoll = (uiFlags >> 22) & 1;
    if (!bSkipPitchAndRoll)
        CalculatePitchAndRoll();

    if (stream.m_end < stream.m_capacityMinus16)
    {
        hkMonitorStream::TimerCommand* h = reinterpret_cast<hkMonitorStream::TimerCommand*>(stream.m_end);
        h->m_commandAndMonitor = str_Et;
        h->m_time0 = hkUint32(__rdtsc());
        stream.m_end = reinterpret_cast<char*>(h + 1);
    }
}
#pragma pop_macro("HK_MASKTOCMP_F")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
