// Functions of game/ai/movement/MovementPlannerAgentDirectControl in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSReadWriteLock.h"
#include "NiPoint3.h"
#include <float.h>
#include <xmmintrin.h>
#include "BSSpinLock.h"
#include <new>
#include "shared/BSTFactoryManager.h"
#include "shared/BSTScatterTable.h"
#include "shared/IMovementPlannerAgent.h"
#include "shared/MovementPlannerUpdateDataSmallDelta.h"
#include "shared/IMovementQueryState.h"
#include "shared/IMovementControllerRegisterInterface.h"
#include "shared/BSAutoLockReadLockPolicy.h"
#include "IMovementState.h"
#include "shared/NoOpPreviousValueFunctor.h"
#include "types/BSPathingFaceTarget.h"
#include "types/MovementAgent.h"

// @f4 0x140f3bd50  game/ai/movement/MovementPlannerAgentDirectControl.cpp:37
namespace ns_MovementPlannerAgentDirectControl_ctor {
class BSReadWriteLock {
public:
    BSReadWriteLock();

    volatile uint32_t uiWriterThread;
    volatile uint32_t uiLock;
};


class MovementPlannerAgent : public MovementAgent, public IMovementPlannerAgent {
public:
    MovementPlannerAgent();
};



extern NiPoint3 NiPoint3_ZERO;
extern NiPoint3 NiPoint3_INFINITY_POINT3;

struct __declspec(align(16)) MovementVector {
    MovementVector() : eType(0)
    {
        Vector.x = NiPoint3_ZERO.x;
        Vector.y = NiPoint3_ZERO.y;
        Vector.z = NiPoint3_ZERO.z;
    }

    NiPoint3 Vector;
    float unk0C;
    uint32_t eType;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1C;
};

struct BSPathingFaceTarget {
    BSPathingFaceTarget() : eType(0)
    {
        // Q14: the reference stands in for NiPoint3's copy constructor, which the shared header does not declare yet.
        NiPoint3& point = Point;
        point.x = NiPoint3_INFINITY_POINT3.x;
        point.y = NiPoint3_INFINITY_POINT3.y;
        point.z = NiPoint3_INFINITY_POINT3.z;
        fAngle = 0.0f;
        fAngleToleranceCCW = FLT_MAX;
        fAngleToleranceCW = FLT_MAX;
    }

    uint32_t eType;
    NiPoint3 Point;
    float fAngle;
    float fAngleToleranceCCW;
    float fAngleToleranceCW;
    uint32_t unk1C;
};

class MovementPlannerAgentDirectControl : public MovementPlannerAgent, public IMovementQueryState {
public:
    MovementPlannerAgentDirectControl();
    virtual ~MovementPlannerAgentDirectControl();
    virtual bool CanIgnoreFaceTarget() const;

    IMovementControllerRegisterInterface* pRegisterInterface;
    BSReadWriteLock Lock;
    MovementVector TargetVector;
    BSPathingFaceTarget Target;
};

// src: PC_PDB_2019 0x140f3bd50
MovementPlannerAgentDirectControl::MovementPlannerAgentDirectControl()
    : pRegisterInterface(0)
{
}
}   // namespace ns_MovementPlannerAgentDirectControl_ctor

// @f4 0x140f3bfe0  game/ai/movement/MovementPlannerAgentDirectControl.cpp:113
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace ns_MovementPlannerAgentDirectControl_UpdateSmallDelta {
#define NIPOINT3COPY_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x140f3bfe0
// MovementPlannerAgentDirectControl::UpdateSmallDelta
// (Game/AI/Movement/MovementPlannerAgentDirectControl.cpp)
//
// Under the read lock, hands the planner the directly controlled movement vector
// at full weight, and a half-weight target angle: the angle towards the face
// target, or the fixed default when the face target can be ignored.

class __declspec(align(16)) NiPoint3A : public NiPoint3
{
public:
    NiPoint3A() {}
    NiPoint3A(const NiPoint3A& arPoint) { _mm_store_ps(&x, _mm_load_ps(&arPoint.x)); }
    const NiPoint3A& operator=(const NiPoint3A& arPoint) { _mm_store_ps(&x, _mm_load_ps(&arPoint.x)); return *this; }

    float fPad;
};





// A direction and the speed to move along it.
struct MovementVector
{
    MovementVector() {}
    MovementVector(const NiPoint3A& arDirection, float afSpeed) : kDirection(arDirection), fSpeed(afSpeed) {}

    NiPoint3A kDirection;   // 0x00
    float     fSpeed;       // 0x10
};

// A value and how strongly it applies.
template <class T>
struct WeightedModifier
{
    WeightedModifier(const T& arValue, float afWeight) : fWeight(afWeight), Value(arValue) {}

    float fWeight;   // 0x00
    T     Value;
};

class MovementPlannerAgentReturnDataSmallDelta
{
public:
    void SetTranslation(const MovementVector& arVector) { Translation = WeightedModifier<MovementVector>(arVector, 1.0f); }
    void SetAngle(NiPoint3 aAngle) { Angle.fWeight = 0.5f; Angle.Value = aAngle; }

    WeightedModifier<MovementVector> Translation;   // 0x00
    WeightedModifier<NiPoint3>       Angle;         // 0x30
};

class MovementAgent
{
public:
    virtual ~MovementAgent();

    void*           pUnknown08;   // 0x08
    IMovementState* pState;       // 0x10
};

struct IMovementPlannerAgent
{
    virtual void UpdateSmallDelta(const MovementPlannerUpdateDataSmallDelta& arData, MovementPlannerAgentReturnDataSmallDelta& aRetData) = 0;
};

class MovementPlannerAgent : public MovementAgent, public IMovementPlannerAgent
{
};

struct IMovementQueryState
{
    virtual void Unk00() = 0;
    virtual void QFaceTarget() = 0;
    virtual bool CanIgnoreFaceTarget() const = 0;
};

extern NiPoint3 NiPoint3_ZERO;
extern NiPoint3 NiPoint3_INFINITY_POINT3;

class MovementPlannerAgentDirectControl : public MovementPlannerAgent, public IMovementQueryState
{
public:
    virtual void UpdateSmallDelta(const MovementPlannerUpdateDataSmallDelta& arData, MovementPlannerAgentReturnDataSmallDelta& aRetData);
    virtual void Unk00();
    virtual void GetAgentType();
    virtual bool CanIgnoreFaceTarget() const;

    IMovementControllerRegisterInterface* pRegisterInterface;   // 0x28
    BSReadWriteLock                       Lock;                 // 0x30
    MovementVector                        TargetVector;         // 0x40
    BSPathingFaceTarget                   Target;               // 0x60
};

void MovementPlannerAgentDirectControl::UpdateSmallDelta(const MovementPlannerUpdateDataSmallDelta&, MovementPlannerAgentReturnDataSmallDelta& aRetData)
{
    BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> kLocker(Lock);
    aRetData.SetTranslation(TargetVector);
    if (!CanIgnoreFaceTarget())
    {
        NiPoint3 targetAngle = NiPoint3_ZERO;
        Target.ComputeTargetAngle(*pState, targetAngle);
        aRetData.SetAngle(targetAngle);
    }
    else
    {
        aRetData.SetAngle(NiPoint3_INFINITY_POINT3);
    }
}
}   // namespace ns_MovementPlannerAgentDirectControl_UpdateSmallDelta
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")

// @f4 0x142aaf700  game/ai/movement/MovementPlannerAgentDirectControl.cpp:29
class BSFixedString {
public:
    const char* data;
    BSFixedString(const char* str);
};

namespace BSCRC32 {
void GenerateCRC(uint32_t& outCrc, uint64_t value, uint32_t seed);
}



extern "C" {
extern uint32_t S2_MovementPlannerAgentDirectControl;
extern BSFixedString typeString_MovementPlannerAgentDirectControl;
extern void* autoRegisterMovementPlannerAgentDirectControl;
extern const void* AutoRegisterFactory_vftable_MovementPlannerAgentDirectControl;
extern const void* AutoRegisterMovementAgentCreator_vftable_MovementPlannerAgentDirectControl;
void atexit_MovementPlannerAgentDirectControl_QClassAgentType_typeString();
void atexit_autoRegisterMovementPlannerAgentDirectControl();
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

// Dynamic initializer for AutoRegisterMovementAgentCreator<MovementPlannerAgentDirectControl>.
// src: PC_PDB_2019 0x142aaf700
int InitMovementPlannerAgentDirectControlCreator() {
    {
        if ((S2_MovementPlannerAgentDirectControl & 1) == 0) {
            S2_MovementPlannerAgentDirectControl |= 1;
            new (&typeString_MovementPlannerAgentDirectControl) BSFixedString("Planner Direct Control");
            atexit(atexit_MovementPlannerAgentDirectControl_QClassAgentType_typeString);
        }
        autoRegisterMovementPlannerAgentDirectControl = const_cast<void*>(static_cast<const void*>(&AutoRegisterFactory_vftable_MovementPlannerAgentDirectControl));
        void* creator = &autoRegisterMovementPlannerAgentDirectControl;
        BSTFactoryManager& mgr = BSTSingletonImplicit_QInstance_MovementAgent();
        InsertEntry(&mgr.table, typeString_MovementPlannerAgentDirectControl, creator);
        autoRegisterMovementPlannerAgentDirectControl = const_cast<void*>(static_cast<const void*>(&AutoRegisterMovementAgentCreator_vftable_MovementPlannerAgentDirectControl));
        MovementAgent::RegisterSaveType(136, typeString_MovementPlannerAgentDirectControl);
    }
    return atexit(atexit_autoRegisterMovementPlannerAgentDirectControl);
}
