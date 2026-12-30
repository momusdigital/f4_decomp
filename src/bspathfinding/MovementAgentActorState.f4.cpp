// Functions of bspathfinding/MovementAgentActorState in the original source (src: PDB 1.10.155).
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSReadWriteLock.h"
#include <intrin.h>
#include "NiPoint3.h"
#include "NiPoint3A.h"
#include <new>
#include "BSSpinLock.h"
#include "Setting.h"
#include "shared/BSTFactoryManager.h"
#include "shared/BSTScatterTable.h"
#include "shared/MovementPlannerUpdateDataSmallDelta.h"
#include "shared/IMovementControllerRegisterInterface.h"
#include "shared/IMovementSetState.h"
#include "shared/NoOpPreviousValueFunctor.h"
#include "types/MovementAgent.h"

// @f4 0x142502960  bspathfinding/MovementAgentActorState.cpp:151
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace ns_MovementAgentActorState_UpdateSmallDelta {
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS


// Holds a lock for reading for its scope.
class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;
};

// src: PC_PDB_2019 (BSTSmartPointerIntrusiveRefCount<T>: static Acquire/Release)
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static void Acquire(T* apPtr)
    {
        if (apPtr)
            apPtr->IncRef();
    }
    static void Release(T* apPtr)
    {
        if (apPtr && apPtr->DecRef() == 0)
            delete apPtr;
    }
};

template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    explicit BSTSmartPointer(T* apObject = 0) : pObject(apObject) { RefManager<T>::Acquire(pObject); }
    BSTSmartPointer(const BSTSmartPointer& arOther) : pObject(arOther.pObject) { RefManager<T>::Acquire(pObject); }
    template <class U>
    BSTSmartPointer(const BSTSmartPointer<U, RefManager>& arOther) : pObject(arOther.get()) { RefManager<T>::Acquire(pObject); }
    ~BSTSmartPointer() { RefManager<T>::Release(pObject); }

    // the kept copies (e.g. 0x14000d7d0) load the new pointer, then the old one, compare new with old and store the
    // new pointer without a reload after the Acquire
    const BSTSmartPointer& operator=(const BSTSmartPointer& arOther)
    {
        T* pNew = arOther.pObject;
        if (pNew != pObject) {
            T* pOld = pObject;
            RefManager<T>::Acquire(pNew);
            pObject = pNew;
            RefManager<T>::Release(pOld);
        }
        return *this;
    }

    T* get() const { return pObject; }
    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }

    T* pObject;
};

// src: RTTI (IMovementParameters: vftable, then the reference count at 08)
class IMovementParameters
{
public:
    unsigned int IncRef() { return _InterlockedIncrement(&uiRefCount); }
    unsigned int DecRef() { return _InterlockedDecrement(&uiRefCount); }
    virtual ~IMovementParameters();

    long uiRefCount;                                // 08
};

class MovementParameters : public IMovementParameters
{
public:
    virtual ~MovementParameters();
};

// src: PC_PDB_2019 IMovementState (bspathfinding/imovementstate.h; slots 4 and 24 are used here)
struct IMovementState
{
    virtual ~IMovementState();
    virtual unsigned int DoGetNumericID() const;
    virtual void DoGetPathingLocation(void* apLocation) const;
    virtual void DoGetLocation(NiPoint3& arLocation) const;
    virtual void DoGetEulerAngles(NiPoint3& arAngles) const;          // slot 4 (+0x20)
    virtual void unresolved_vfunc_5();
    virtual void unresolved_vfunc_6();
    virtual void unresolved_vfunc_7();
    virtual void unresolved_vfunc_8();
    virtual void unresolved_vfunc_9();
    virtual void unresolved_vfunc_10();
    virtual void unresolved_vfunc_11();
    virtual void unresolved_vfunc_12();
    virtual void unresolved_vfunc_13();
    virtual void unresolved_vfunc_14();
    virtual void unresolved_vfunc_15();
    virtual void unresolved_vfunc_16();
    virtual void unresolved_vfunc_17();
    virtual void unresolved_vfunc_18();
    virtual void unresolved_vfunc_19();
    virtual void unresolved_vfunc_20();
    virtual void unresolved_vfunc_21();
    virtual void unresolved_vfunc_22();
    virtual void unresolved_vfunc_23();
    virtual bool DoGetMovementEnabled() const;                        // slot 24 (+0xc0); src: reasoned name
};

// src: PC_PDB_2019 BSPathingFaceTarget
struct BSPathingFaceTarget
{
    bool HasFaceTarget() const;                                                        // 0x1425346c0
    void ComputeTargetAngle(const IMovementState& arState, NiPoint3& arAngle) const;   // 0x1425346d0

    int eType;
    NiPoint3 Point;
    float fAngle;
    float fAngleToleranceCCW;
    float fAngleToleranceCW;
};

// src: PC_PDB_2019 WeightedModifier<T> (a weight and a value)
template <class T>
struct WeightedModifier
{
    template <class U>
    WeightedModifier(float afWeight, const U& arValue) : fWeight(afWeight), Value(arValue) {}

    float fWeight;
    T Value;
};

// src: reasoned layout (MovementVector: 0x20 bytes, 16-aligned, so its WeightedModifier is 0x30 bytes)
class __declspec(align(16)) MovementVector
{
public:
    NiPoint3A Direction;    // 00
    float fSpeed;           // 10
};


// src: PC_PDB_2019 MovementPlannerAgentReturnDataSmallDelta (the fields used here)
class MovementPlannerAgentReturnDataSmallDelta
{
public:
    WeightedModifier<MovementVector> Translation;                                      // 00
    WeightedModifier<NiPoint3> Angle;                                                  // 30
    WeightedModifier<BSTSmartPointer<IMovementParameters> > spParameters;               // 40
};

// src: PC_PDB_2019 MovementAgent (vftable, reference count, the movement state at 0x10)
class MovementAgent
{
public:
    virtual ~MovementAgent();

    unsigned int uiRefCount;            // 08
    IMovementState* pMovementState;     // 10
};

// src: PC_PDB_2019 IMovementPlannerAgent (UpdateSmallDelta is slot 2)
struct IMovementPlannerAgent
{
    virtual ~IMovementPlannerAgent();
    virtual void unresolved_vfunc_1();
    virtual void UpdateSmallDelta(const MovementPlannerUpdateDataSmallDelta&, MovementPlannerAgentReturnDataSmallDelta& arRetData) = 0;
};

class MovementPlannerAgent : public MovementAgent, public IMovementPlannerAgent
{
};


// src: PC_PDB_2019 IMovementQueryState (slot 2 is CanIgnoreFaceTarget, from MovementAgentActorState's table)
struct IMovementQueryState
{
    virtual ~IMovementQueryState();
    virtual void unresolved_vfunc_1();
    virtual bool CanIgnoreFaceTarget() const = 0;
};

// src: PC_PDB_2019 MovementAgentActorState (bases MovementPlannerAgent +0x0, IMovementSetState +0x20,
// IMovementQueryState +0x28)
class MovementAgentActorState : public MovementPlannerAgent, public IMovementSetState, public IMovementQueryState
{
public:
    enum STATE
    {
        STATE_MATCHING_FACE_TARGET = 0,
        STATE_FACE_TARGET_MATCHED = 1,
        STATE_FACE_TARGET_INACTIVE = 2
    };

    virtual void UpdateSmallDelta(const MovementPlannerUpdateDataSmallDelta&, MovementPlannerAgentReturnDataSmallDelta& arRetData);
    virtual bool CanIgnoreFaceTarget() const;   // 0x142502ca0

private:
    void ComputeOutputAngle(const NiPoint3A& arTargetAngle_WS, NiPoint3A& arOutputAngle_WS);   // 0x142502fa0

public:
    BSPathingFaceTarget CurrentFaceTarget;                       // 30
    unsigned int MyID;                                           // 4c
    IMovementControllerRegisterInterface* pRegisterInterface;    // 50
    STATE eState;                                                // 58
    BSTSmartPointer<MovementParameters> spParameters;            // 60
    BSReadWriteLock Lock;                                        // 68
    int ePriority;                                               // 70
};

// src: PC_PDB_2019 0x142502960
void MovementAgentActorState::UpdateSmallDelta(const MovementPlannerUpdateDataSmallDelta&, MovementPlannerAgentReturnDataSmallDelta& arRetData)
{
    BSAutoReadLock kLock(&Lock);
    if (!pMovementState->DoGetMovementEnabled())
    {
        NiPoint3 lastFrameOrientation_WS = NiPoint3::ZERO;
        pMovementState->DoGetEulerAngles(lastFrameOrientation_WS);
        arRetData.Angle = WeightedModifier<NiPoint3>(1.0f, lastFrameOrientation_WS);
    }
    else if (eState != STATE_FACE_TARGET_INACTIVE)
    {
        if (CurrentFaceTarget.HasFaceTarget())
        {
            __declspec(align(16)) NiPoint3A targetAngle;
            CurrentFaceTarget.ComputeTargetAngle(*pMovementState, targetAngle);
            __declspec(align(16)) NiPoint3A outputAngle = NiPoint3::ZERO;
            ComputeOutputAngle(targetAngle, outputAngle);
            float fWeight = 1.0f;
            if (CanIgnoreFaceTarget())
                fWeight = 0.1f;
            // Q14: the parameters are read through a reference bound before the angle is written; the game loads the
            // pointer ahead of the angle stores (a direct member read is scheduled after them)
            const BSTSmartPointer<MovementParameters>& rspParameters = spParameters;
            arRetData.Angle = WeightedModifier<NiPoint3>(fWeight, outputAngle);
            arRetData.spParameters = WeightedModifier<BSTSmartPointer<IMovementParameters> >(0.1f, rspParameters);
        }
    }
}
}   // namespace ns_MovementAgentActorState_UpdateSmallDelta
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")

// @f4 0x142502b90  bspathfinding/MovementAgentActorState.cpp:204
namespace ns_MovementAgentActorState_SetFaceTarget_float {

template <class LockType> struct BSAutoLockWritePolicy {
    static void Lock(LockType& lock) { lock.LockForWrite(); }
    static void Unlock(LockType& lock) { lock.UnlockWrite(); }
};

struct BSPathingFaceTarget {
    bool HasFaceTarget() const;

    BSPathingFaceTarget& operator=(const BSPathingFaceTarget& target)
    {
        type = target.type;
        angle = target.angle;
        position = target.position;
        angleTolerance = target.angleTolerance;
        distanceTolerance = target.distanceTolerance;
        return *this;
    }

    unsigned int type;
    NiPoint3 position;
    float angle;
    float angleTolerance;
    float distanceTolerance;
};

struct MovementActorStateData {
    unsigned char beforeRotationSpeed[0x10];
    NiPoint3 rotationSpeed;
    unsigned char beforeRotationTolerance[0xc];
    float rotationTolerance;
};

class MovementAgentActorState {
public:
    virtual void SetFaceTarget(const BSPathingFaceTarget& target, float speed, float tolerance);

private:
    enum FaceTargetState { kClearTarget = 1, kIgnoreClearTarget = 2 };
    unsigned char beforeFaceTarget[0x8];
    BSPathingFaceTarget faceTarget;
    unsigned char beforeFaceTargetState[0xc];
    FaceTargetState faceTargetState;
    MovementActorStateData* stateData;
    BSReadWriteLock stateLock;
};

// src: PC_PDB_2019 0x142502b90
void MovementAgentActorState::SetFaceTarget(const BSPathingFaceTarget& arNewFaceTargetC, float afMaxRotationSpeedMultC, float afNormalizedRotationAccelerationC)
{
    BSAutoLock<BSReadWriteLock, BSAutoLockWritePolicy> guard(stateLock);
    faceTarget = arNewFaceTargetC;
    stateData->rotationSpeed.x = afMaxRotationSpeedMultC;
    stateData->rotationSpeed.y = afMaxRotationSpeedMultC;
    stateData->rotationSpeed.z = afMaxRotationSpeedMultC;
    stateData->rotationTolerance = afNormalizedRotationAccelerationC;
    if (faceTargetState != kIgnoreClearTarget && !faceTarget.HasFaceTarget())
        faceTargetState = kClearTarget;
}
}   // namespace ns_MovementAgentActorState_SetFaceTarget_float

// @f4 0x142b3ab10  bspathfinding/MovementAgentActorState.cpp:45
class BSFixedString {
public:
    const char* data;
    BSFixedString(const char* str);
};

namespace BSCRC32 {
void GenerateCRC(uint32_t& outCrc, uint64_t value, uint32_t seed);
}



extern "C" {
extern uint32_t S4_MovementAgentActorState;
extern BSFixedString typeString_MovementAgentActorState;
extern void* autoRegisterMovementAgentActorState;
extern const void* AutoRegisterFactory_vftable_MovementAgentActorState;
extern const void* AutoRegisterMovementAgentCreator_MovementAgentActorState_vftable;
void atexit_MovementAgentActorState_QClassAgentType_typeString();
void atexit_autoRegisterMovementAgentActorState();
int atexit(void (*func)(void));
BSTFactoryManager& BSTSingletonImplicit_QInstance_MovementAgent();
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_MovementHandlerAgentAnimationDrive(BSTScatterTable* table, void* entries, uint32_t hash, const BSFixedString& key, void* const& value, NoOpPreviousValueFunctor& functor);
void BSTScatterTableBase_Rehash_MovementAgent(BSTScatterTable* table);
}

static inline uint32_t HashFixedString(const BSFixedString& str) {
    uint32_t crc;
    BSCRC32::GenerateCRC(crc, reinterpret_cast<uint64_t>(str.data), 0);
    return crc;
}

static inline void InsertEntry(BSTScatterTable* table, const BSFixedString& key, void* const& value) {
    uint32_t hash = HashFixedString(key);
    NoOpPreviousValueFunctor functor;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_MovementHandlerAgentAnimationDrive(table, table->entries, hash, key, value, functor)) {
        BSTScatterTableBase_Rehash_MovementAgent(table);
    }
}

// Dynamic initializer for AutoRegisterMovementAgentCreator<MovementAgentActorState>.
// src: PC_PDB_2019 0x142b3ab10
int InitMovementAgentActorStateCreator() {
    {
        if ((S4_MovementAgentActorState & 1) == 0) {
            S4_MovementAgentActorState |= 1;
            new (&typeString_MovementAgentActorState) BSFixedString("Actor State");
            atexit(atexit_MovementAgentActorState_QClassAgentType_typeString);
        }
        autoRegisterMovementAgentActorState = const_cast<void*>(static_cast<const void*>(&AutoRegisterFactory_vftable_MovementAgentActorState));
        void* creator = &autoRegisterMovementAgentActorState;
        BSTFactoryManager& mgr = BSTSingletonImplicit_QInstance_MovementAgent();
        InsertEntry(&mgr.table, typeString_MovementAgentActorState, creator);
        autoRegisterMovementAgentActorState = const_cast<void*>(static_cast<const void*>(&AutoRegisterMovementAgentCreator_MovementAgentActorState_vftable));
        MovementAgent::RegisterSaveType(10, typeString_MovementAgentActorState);
    }
    return atexit(atexit_autoRegisterMovementAgentActorState);
}

// @f4 0x142c027d0
// src: PC_PDB_2019 0x142b3ac30: fBackPedalAngle. One definition, two functions: its dynamic initializer 0x142b3ac30 and its atexit
// destructor 0x142c027d0.
SettingT<INISettingCollection> fBackPedalAngle("fBackPedalAngle:Pathfinding", 160.0f);
