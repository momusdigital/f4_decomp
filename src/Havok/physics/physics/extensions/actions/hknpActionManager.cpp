// Functions of Havok/physics/physics/extensions/actions/hknpActionManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <stdint.h>
#include <xmmintrin.h>
#include <algorithm>
#include <intrin.h>
#include <type_traits>
#include <windows.h>
#include <new>
#include "shared/hkPtrAndInt.h"
#include "shared/hkSlot.h"
#include "shared/hkSignal.h"
#include "hknpCollisionTypes.h"
#include "shared/hkBitFieldStorage.h"
#include "shared/hkBitFieldBase.h"
#include "shared/hkSignal2.h"
#include "hkAabb16.h"
#include "shared/hknpBroadPhase.h"
#include "shared/hknpCollisionQueryContext.h"
#include "shared/hknpConstraintIdDiscriminant.h"
#include "shared/hknpDeactivationState.h"
#include "shared/hknpQueryFilterData.h"
#include "shared/hknpShapeQueryInfo.h"
#include "shared/hknpSimulation.h"
#include "hknpSolverInfo.h"
#include "shared/hknpStepInput.h"
#include "shared/hknpThreadSafetyCheck.h"
#include "shared/hkbEventBase.h"
#include "shared/hkbEventProperty.h"
#include "types/hknpAction.h"
#include "types/hkbEventPayload.h"
#include "types/hkBlockStreamAllocator.h"
#include "types/hkBlockStreamCommandWriter.h"
#include "types/hkCommand.h"
#include "types/hkLocalFrame.h"
#include "types/hkPrimaryCommandDispatcher.h"
#include "types/hkRefCountedProperties.h"
#include "types/hkSecondaryCommandDispatcher.h"
#include "types/hkSignal0.h"
#include "types/hkTask.h"
#include "types/hkTaskGraph.h"
#include "types/hkThreadLocalBlockStreamAllocator.h"
#include "types/hknpBodyIdBaseDiscriminant.h"
#include "types/hknpBodyIdPair.h"
#include "types/hknpBodyQualityIdBaseDiscriminant.h"
#include "types/hknpBroadPhaseConfig.h"
#include "types/hknpClosestPointsQuery.h"
#include "types/hknpCollisionCacheManager.h"
#include "types/hknpCollisionDetector.h"
#include "types/hknpCollisionDispatcher.h"
#include "types/hknpCollisionQueryDispatcherBase.h"
#include "types/hknpConstraint.h"
#include "types/hknpConstraintAtomSolver.h"
#include "types/hknpConstraintCinfo.h"
#include "types/hknpConstraintSolver.h"
#include "types/hknpContactConstraintSolver.h"
#include "types/hknpDeactivationManager.h"
#include "types/hknpDeactivationStepInfo.h"
#include "types/hknpEventDispatcher.h"
#include "types/hknpIdxRange.h"
#include "types/hknpImmediateConstraintIdDiscriminant.h"
#include "types/hknpInternalCommandProcessor.h"
#include "types/hknpIslandIdDiscriminant.h"
#include "types/hknpMaterialIdBaseDiscriminant.h"
#include "types/hknpMaterialLibrary.h"
#include "types/hknpMotionIdBaseDiscriminant.h"
#include "types/hknpMotionPropertiesIdBaseDiscriminant.h"
#include "types/hknpMotionPropertiesLibrary.h"
#include "types/hknpNullShapeTagCodec.h"
#include "types/hknpPostCollideTask.h"
#include "types/hknpPostSolveTask.h"
#include "types/hknpShapeCastQuery.h"
#include "types/hknpShapeSignals.h"
#include "types/hknpShapeTagCodec.h"
#include "types/hknpSimulationContext.h"
#include "types/hknpSolverIdDiscriminant.h"
#include "types/hknpSpaceSplitter.h"
#include "types/hknpSpaceSplitterData.h"
#include "types/hknpSurfaceVelocity.h"
#include "types/hknpWorldSignals.h"
#include "types/hkpConstraintAtom.h"
#include "types/hkpConstraintData.h"
#include "types/hknpActionManager.h"

// @f4 0x1414d4e00  Havok/physics/physics/extensions/actions/hknpActionManager.cpp:38
namespace ns_hknpActionManager_ctor {
// src: RTTI
class ActionManagerBase {
public:
    virtual ~ActionManagerBase();

protected:
    ActionManagerBase() : memSizeAndRefCount(0xffff0001u) {}

private:
    uint32_t memSizeAndRefCount; // src: reasoned from the packed reference-count initializer
};

// src: modding community
template <class T>
struct ActionArray {
    ActionArray() : data(0), size(0), capacityAndFlags(0x80000000u) {}

    T* data;
    int size;
    uint32_t capacityAndFlags;
};

// src: reasoned from the word array and bit count
struct hkBitField {
    hkBitField() : numBits(0) {}

    ActionArray<uint32_t> words;
    int numBits;

    void hkBitFieldBase_setSizeAndFill(int start, int size, int fillValue) throw();
};

class hknpActionManager;
class hknpAction; // src: RTTI
struct hknpStepInput; // src: RTTI
class hkVector4f; // src: RTTI
struct hknpBodyId; // src: RTTI

// src: RTTI and the signal slot names
namespace hkSignal2_subscribe_hknpStepInput_hknpActionManagerEx { struct Signal { void* slots;
    template <class C> void subscribe(hknpActionManager*, C, const char*) throw(); }; }
namespace hkSignal2_subscribe_hknpBodyId_hknpActionManagerEx { struct Signal { void* slots;
    template <class C> void subscribe(hknpActionManager*, C, const char*) throw(); }; }
namespace hkSignal1_subscribe_hknpActionManagerEx { struct Signal { void* slots;
    template <class C> void subscribe(hknpActionManager*, C, const char*) throw(); }; }
namespace hkSignal2_subscribe_hkVector4f { struct Signal { void* slots;
    template <class C> void subscribe(hknpActionManager*, C, const char*) throw(); }; }

// src: reasoned from the world access and signal subscriptions
class hknpWorld {
public:
    struct Signal {
        void* slots;
        template <class Callback>
        void subscribe(hknpActionManager* listener, Callback callback, const char* name) throw();
    };

    struct BodyAccessLock {
        uintptr_t state;

        void hknpThreadSafetyCheck_acquireReadAccess() throw();
        void hknpThreadSafetyCheck_releaseReadAccess() throw();
    };

    std::aligned_storage<0x20, 8>::type worldBase;
    ActionArray<void> bodies;
    std::aligned_storage<0x480, 8>::type bodyAndSimulationState;
    struct Signals {
        hkSignal1_subscribe_hknpActionManagerEx::Signal worldSignal;
        hkSignal2_subscribe_hkVector4f::Signal vectorSignal;
        std::aligned_storage<0x28, 8>::type signalState;
        hkSignal2_subscribe_hknpBodyId_hknpActionManagerEx::Signal bodySignal;
        std::aligned_storage<0x88, 8>::type eventSignals;
        hkSignal2_subscribe_hknpStepInput_hknpActionManagerEx::Signal stepSignal;
    };

    Signals signals;
    std::aligned_storage<0x110, 8>::type simulationState;
    BodyAccessLock bodyAccessLock;
};

// src: RTTI and the ActionManager signal slot name
class hknpActionManager : public ActionManagerBase {
public:
    explicit hknpActionManager(hknpWorld* world);
    virtual ~hknpActionManager();

    void hknpActionManagerEx_onPreCollide(hknpWorld*, const hknpStepInput&);
    void hknpActionManagerEx_onBodyDestroyed(hknpWorld*, hknpBodyId);
    void hknpActionManagerEx_onWorldDestroyed(hknpWorld*);
    void hknpActionManagerEx_onWorldShifted(hknpWorld*, const hkVector4f&);

private:
    hknpWorld* world;
    ActionArray<hknpAction*> actions;
    hkBitField bodyFlags;
    struct ExecutionState {
        ExecutionState() : actionState(0), stepState(0) {}
        void* actionState;
        void* stepState;
    };

    ExecutionState executionState;
};

struct ScopedReadAccess {
    hknpWorld::BodyAccessLock* lock;
    ScopedReadAccess(hknpWorld::BodyAccessLock* l) : lock(l) { lock->hknpThreadSafetyCheck_acquireReadAccess(); }
    ~ScopedReadAccess() { lock->hknpThreadSafetyCheck_releaseReadAccess(); }
};

hknpActionManager::hknpActionManager(hknpWorld* world)
    : world(world)
{
    hknpWorld* bodyWorld = this->world;
    int bodyCapacity;
    {
        ScopedReadAccess guard(&bodyWorld->bodyAccessLock);
        bodyCapacity = static_cast<int>(bodyWorld->bodies.capacityAndFlags & 0x3fffffffu);
    }
    bodyFlags.hkBitFieldBase_setSizeAndFill(0, bodyCapacity, 0);
    hknpWorld::Signals& signals = this->world->signals;
    signals.stepSignal.subscribe(this, &hknpActionManager::hknpActionManagerEx_onPreCollide, "ActionManager");
    signals.bodySignal.subscribe(this, &hknpActionManager::hknpActionManagerEx_onBodyDestroyed, "ActionManager");
    signals.worldSignal.subscribe(this, &hknpActionManager::hknpActionManagerEx_onWorldDestroyed, "ActionManager");
    signals.vectorSignal.subscribe(this, &hknpActionManager::hknpActionManagerEx_onWorldShifted, "ActionManager");
}
}   // namespace ns_hknpActionManager_ctor

// @f4 0x1414d5440  Havok/physics/physics/extensions/actions/hknpActionManager.cpp:115
namespace ns_hknpActionManager_removeAction {
class hknpWorld;
class hknpActionManager;


class hknpAction : public hkReferencedObject
{
public:
    enum Result
    {
        RESULT_OK
    };

    virtual Result applyAction(hknpWorld* world, float deltaTime) = 0;   // 20
    virtual void removeBody(hknpBodyId bodyId);                          // 28
    virtual void Unk30() = 0;                                            // 30: pure, name not known
    virtual void onActionAdded(hknpActionManager* manager);              // 38
    virtual void onActionRemoved(hknpActionManager* manager);            // 40
};


template <typename P0>
class hkSignal1 : public hkSignal
{
public:
    void fire(P0 p0);
};

class hknpActionManager : public hkReferencedObject
{
public:
    struct Signals
    {
        hkSignal1<hknpAction*> m_actionAdded;     // 40  src: reasoned name
        hkSignal1<hknpAction*> m_actionRemoved;   // 48  src: reasoned name
    };

    hkResult removeAction(hknpAction* action);

    hknpWorld* m_world;                                               // 10
    hkArray<hkRefPtr<hknpAction>, hkContainerHeapAllocator> m_actions;   // 18
    hkUint64 unk28;                                                   // 28: m_bodies (hkBitField), not used here
    hkUint64 unk30;                                                   // 30
    hkUint64 unk38;                                                   // 38
    Signals m_signals;                                                // 40
};

// src: PC_PDB_2019 0x1414d5440
hkResult hknpActionManager::removeAction(hknpAction* action)
{
    // indexOf compares against a temporary hkRefPtr, which takes and drops a reference around the search.
    int index = m_actions.indexOf(action);
    if (index != -1)
    {
        m_signals.m_actionRemoved.fire(action);
        m_actions[index]->onActionRemoved(this);
        m_actions.removeAt(index);
        return HK_SUCCESS;
    }
    return HK_FAILURE;
}
}   // namespace ns_hknpActionManager_removeAction

// @f4 0x1414d55c0  Havok/physics/physics/extensions/actions/hknpActionManager.cpp:128
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpActionManager_isActionAdded {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// target: ?isActionAdded@hknpActionManager@@QEBA_NPEAVhknpAction@@@Z
// unit:   -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuPhysics/Physics/hknpPhysics.h -Gd -TP
// source: Havok/Physics/Physics/Extensions/Actions/hknpActionManager.cpp (submit form: comments, line map and layout checks left out; full header: hklayout.h)
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif
template<class T0> struct hkSignal1;
template<class T0> class hkBlockStream;
template<class T0, class T1, int V2, class T3> struct hkFreeListArray;
template<class T0> struct hkFreeListArrayElement;
template<class T0, class T1, class T2> struct hkSignal3;
template<class T0> class hknpGrid;
struct _LIST_ENTRY;
struct _RTL_CRITICAL_SECTION;
struct _RTL_CRITICAL_SECTION_DEBUG;
class hkBitField;
namespace hkBlockStreamBase {
	struct Block;
}
namespace hkBlockStreamBase {
	class LinkedRange;
}
namespace hkBlockStreamBase {
	class Range;
}
namespace hkBlockStreamBase {
	class Stream;
}
namespace hkBlockStreamBase {
	class Writer;
}
class hkCriticalSection;
class hkIntSpaceUtil;
struct hkSlot;
class hknpActionManager;
struct hknpBodyCinfo;
class hknpBodyManager;
class hknpBodyQualityLibrary;
class hknpCollisionCacheRange;
class hknpCollisionCacheStream;
class hknpCollisionFilter;
class hknpCollisionQueryCollector;
class hknpCommandGrid;
class hknpConstraintManager;
class hknpCsAtomJacGrid;
class hknpCsAtomJacRange;
class hknpCsContactJacGrid;
struct hknpCsContactJacInjector;
class hknpCsContactJacRange;
class hknpCsContactJacWriter;
class hknpCsJacAndTempsRange;
class hknpCsJacRange;
class hknpDeactivatedIsland;
struct hknpDeactivationThreadData;
struct hknpMotionCinfo;
class hknpMotionManager;
class hknpShapeManager;
class hknpSolverData;
class hknpSolverStepInfo;
class hknpSolverSumVelocity;
class hknpSolverVelocity;
class hknpWorld;
struct hknpWorldCinfo;
struct hkpConstraintRuntime;
template<> struct hkBitFieldStorage<hkArray<unsigned int,hkContainerHeapAllocator> >
{
	hkArray<unsigned int,hkContainerHeapAllocator> m_words;
	int m_numBits;
};
template<> class hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int,hkContainerHeapAllocator> > >
{
public:
	hkBitFieldStorage<hkArray<unsigned int,hkContainerHeapAllocator> > m_storage;
};
class hkBitField : public hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int,hkContainerHeapAllocator> > >
{
public:
};
template<> class hkPtrAndInt<hkSlot,unsigned int,3>
{
public:
	unsigned __int64 m_ptrAndInt;
};
struct hkSlot
{
	virtual ~hkSlot();
	hkPtrAndInt<hkSlot,unsigned int,3> m_next;
	void* m_object;
};
template<> struct hkSignal1<hknpAction *> : public hkSignal
{
};
class hknpActionManager : public hkReferencedObject
{
public:
	struct ActionAddedSignal;
	struct ActionRemovedSignal;
	struct Signals;
	struct ActionAddedSignal : public hkSignal1<hknpAction *>
	{
	};
	struct ActionRemovedSignal : public hkSignal1<hknpAction *>
	{
	};
	struct Signals
	{
		hknpActionManager::ActionAddedSignal m_actionAdded;
		hknpActionManager::ActionRemovedSignal m_actionRemoved;
	};
	bool isActionAdded(hknpAction * action) const;
	hknpWorld* m_world;
	hkArray<hkRefPtr<hknpAction>,hkContainerHeapAllocator> m_actions;
	hkBitField m_bodies;
	hknpActionManager::Signals m_signals;
};
bool hknpActionManager::isActionAdded(hknpAction* action) const
{
    return m_actions.indexOf(action) != -1;
}
}   // namespace ns_hknpActionManager_isActionAdded
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1414d5680  Havok/physics/physics/extensions/actions/hknpActionManager.cpp:133
namespace ns_hknpActionManager_applyActions {
extern unsigned long hkMonitorStream_m_instance;

class hkMonitorStream
{
public:
    struct TimerCommand
    {
        const char* tag;
        hkUint32 time;
    };

    // Field names inferred from buffer allocation and timer writes.
    char* start;
    char* current;
    char* end;
    char* limit;

    void recordTimer(const char* tag)
    {
        if (current < limit)
        {
            TimerCommand* entry = reinterpret_cast<TimerCommand*>(current);
            entry->tag = tag;
            entry->time = static_cast<hkUint32>(__rdtsc());
            current = reinterpret_cast<char*>(entry + 1);
        }
    }
};

class hknpActionManager;
class hknpWorld;

class hknpAction : public hkReferencedObject
{
public:
    enum Result { Remove = 1 }; // enumerator name inferred
    virtual void getBodies(const hknpBodyId*&, int&) const = 0;
    virtual void removeBody(hknpBodyId);
    virtual Result applyAction(hknpWorld*, float) = 0;
    virtual void onActionAdded(hknpActionManager*);
    virtual void onActionRemoved(hknpActionManager*);
};

template<class T>
class hkSignal1
{
    hkUlong taggedHead; // inferred from signal traversal
public:
    void fire(T);
};

class hkBitField
{
    hkArray<hkUint32> words;
    int bitCount; // inferred: count after the word array
};

class hknpActionManager : public hkReferencedObject
{
public:
    void applyActions(float deltaTime);

private:
    struct Signals
    {
        hkSignal1<hknpAction*> actionAdded;
        hkSignal1<hknpAction*> actionRemoved;
    };

    hknpWorld* m_world;
    hkArray<hkRefPtr<hknpAction> > m_actions;
    hkBitField m_bodies;
    Signals m_signals;
};

// src: PC_PDB_2019 0x1414d5680
void hknpActionManager::applyActions(float deltaTime)
{
    hkMonitorStream* stream = static_cast<hkMonitorStream*>(TlsGetValue(hkMonitorStream_m_instance));
    stream->recordTimer("TtApplyActions");
    if (m_world)
    {
        for (int i = 0; i < m_actions.getSize(); ++i)
        {
            if (m_actions[i]->applyAction(m_world, deltaTime) == hknpAction::Remove)
            {
                m_signals.actionRemoved.fire(m_actions[i]);
                m_actions[i]->onActionRemoved(this);
                m_actions.removeAtAndCopy(i);
                --i;
            }
        }
    }
    stream->recordTimer("Et");
}
}   // namespace ns_hknpActionManager_applyActions

// @f4 0x1414d5830  Havok/physics/physics/extensions/actions/hknpActionManager.cpp:65
namespace ns_hknpActionManagerEx_unsubscribeFromWorld {
// src: PC_PDB_2019 0x1414d5830


struct WorldDestroyedSignal : hkSignal {};
struct hkSignal2 : hkSignal {};

struct hknpWorldSignals {
    WorldDestroyedSignal m_worldDestroyed;   // +0x00
    hkSignal2 m_worldShifted;     // +0x08
    char pad_010[0x38 - 0x10];
    hkSignal2 m_bodyDestroyed;    // +0x38
    char pad_040[0xc8 - 0x40];
    hkSignal2 m_preCollide;       // +0xc8
};

struct hknpWorld {
    char pad_000[0x4b0];
    hknpWorldSignals m_signals;   // +0x4b0
};


struct hknpActionManager : hkReferencedObject {
    hknpWorld* m_world;  // +0x10
};

namespace {

class hknpActionManagerEx : public hknpActionManager {
public:
    void unsubscribeFromWorld();  // src: PC_PDB_2019 0x1414d5830
};

void hknpActionManagerEx::unsubscribeFromWorld() {
    hknpWorld* world = m_world;
    if (world) {
        hknpWorldSignals* signals = &world->m_signals;
        signals->m_preCollide.unsubscribeAll(this);
        signals->m_bodyDestroyed.unsubscribeAll(this);
        signals->m_worldDestroyed.unsubscribeAll(this);
        signals->m_worldShifted.unsubscribeAll(this);
        m_world = nullptr;
    }
}

}  // namespace
}   // namespace ns_hknpActionManagerEx_unsubscribeFromWorld

// @f4 0x1414d58a0  Havok/physics/physics/extensions/actions/hknpActionManager.cpp:152
namespace ns_hknpActionManagerEx_onPreCollide {

void hknpActionManagerEx_onPreCollide(hknpActionManager* manager, void*, const float* stepInput)
{
    manager->applyActions(*stepInput);
}
}   // namespace ns_hknpActionManagerEx_onPreCollide

// @f4 0x1414d58b0  Havok/physics/physics/extensions/actions/hknpActionManager.cpp:158
namespace ns_hknpActionManagerEx_onBodyDestroyed {
struct hknpWorld
{
};


struct hknpAction
{
    void* m_vtable;
};

struct hknpActionManagerEx
{
    char pad00[0x18];
    hknpAction** m_actions;
    int m_actionCount;
    char pad24[4];
    uint32_t* m_bits;
    char pad30[8];
    uint32_t m_capacity;

    void onBodyDestroyed(hknpWorld* world, hknpBodyId bodyId);
};


// src: PC_PDB_2019 0x1414d58b0
void hknpActionManagerEx::onBodyDestroyed(hknpWorld* world, hknpBodyId bodyId)
{
    if (bodyId.m_value >= m_capacity)
        return;

    uint32_t* wordPtr = m_bits + (static_cast<int>(bodyId.m_value) >> 5);
    uint32_t bitIndex = bodyId.m_value & 0x1f;
    if (((*wordPtr >> bitIndex) & 0xff & 1) == 0)
        return;

    for (int index = 0; index < m_actionCount; index++)
    {
        hknpAction* action = m_actions[index];
        void** vtbl = (void**)action->m_vtable;
        ((void (*)(hknpAction*, uint32_t))vtbl[5])(action, bodyId.m_value);
    }

    uint32_t* clearPtr = m_bits + (static_cast<int>(bodyId.m_value) >> 5);
    uint32_t clearBit = bodyId.m_value & 0x1f;
    *clearPtr &= ~(1u << clearBit);
}
}   // namespace ns_hknpActionManagerEx_onBodyDestroyed

// @f4 0x1414d5950  Havok/physics/physics/extensions/actions/hknpActionManager.cpp:172
// Same code as 0x14019c020 (matched). Original name unknown.
void hknpActionManagerEx_unsubscribeFromWorld();

void hknpActionManagerEx_onWorldDestroyed(void)
{
    hknpActionManagerEx_unsubscribeFromWorld();
    return;
}

// @f4 0x1414d5960  Havok/physics/physics/extensions/actions/hknpActionManager.cpp:178
namespace ns_hknpActionManagerEx_onWorldShifted {
struct hknpAction {
    virtual void unk00();
    virtual void unk08();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void getBodies();
    virtual void removeBody();
    virtual void applyAction();
    virtual void onActionAdded();
    virtual void onActionRemoved();
    virtual void onWorldShifted(void* arg);
};

struct hknpActionManagerEx {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t m_world;
    hknpAction** m_actions_m_data;
    int m_actions_m_size;
    void onWorldShifted(uint64_t unused, void* arg);
};

struct ChildOwner {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    hknpActionManagerEx* node;
};

void hknpActionManagerEx::onWorldShifted(uint64_t world, void* offset)
{
    for (int i = 0; i < m_actions_m_size; ++i) {
        hknpAction* child = m_actions_m_data[i];
        child->onWorldShifted(offset);
    }
}
}   // namespace ns_hknpActionManagerEx_onWorldShifted

// @f4 0x1414d5b30  Havok/common/base/container/array/hkArrayUtil.inl:66
namespace ns_hkArrayUtil_destruct_hkRefPtr_hknpAction {
// hkArrayUtil_destruct_hkRefPtr_hknpAction: destroys a run of reference-counted object pointers from the last to the first, releasing each
// reference (the out-of-line copy of the SDK's hkArrayUtil::destruct for hkRefPtr elements).
// Written after the Havok 2014.1.0 SDK headers (hkArrayUtil, hkRefPtr, hkReferencedObject, hkBaseObject), whose
// HK_FORCE_INLINE is __forceinline on this compiler; private stand-ins of those classes until include/ has them.


// src: Havok 2014.1.0 SDK, Common/Base/Object/hkReferencedObject.h and .inl
class hkClass;


// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the class-type overload)
struct hkArrayUtil
{
    template <class T>
    static void hkArrayUtil_destruct_hkRefPtr_hknpAction(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
            t[i].~T();
    }
};

template void hkArrayUtil::hkArrayUtil_destruct_hkRefPtr_hknpAction<hkRefPtr<hkReferencedObject> >(hkRefPtr<hkReferencedObject>* t, int n);
}   // namespace ns_hkArrayUtil_destruct_hkRefPtr_hknpAction

// @f4 0x1414d5c30  Havok/common/base/algorithm/sort/hkSort.inl:143
// src: reasoned; a one-byte functor passed by value (like an STL predicate)
struct Predicate {
    bool flag;
};

void hkAlgorithm_quickSortRecursive_uint_less(void* items, int low, int high, Predicate predicate);

// src: reasoned; runs hkAlgorithm_quickSortRecursive_uint_less over [0, count - 1] when there are at least two items (a sort entry point). Name unknown.
void hkAlgorithm_quickSort_unsigned_int_hkAlgorithm_less_unsigned_int(void* items, int count, Predicate predicate)
{
    if (count > 1) {
        hkAlgorithm_quickSortRecursive_uint_less(items, 0, count - 1, predicate);
    }
}

// @f4 0x1414d5c50  Havok/common/base/algorithm/sort/hkSort.inl:92
namespace hkAlgorithm
{
    template<typename T>
    inline void swap(T& x, T& y)
    {
        T t(x);
        x = y;
        y = t;
    }

    template<typename T>
    class less
    {
    public:
        bool operator()(const T& a, const T& b) { return a < b; }
    };

    // Sorts pArr[d..h] (inclusive): partition around the middle element, recurse left, loop right.
    // src: PC_PDB_2019 0x1414d5c50
    template<typename T, typename L>
    void quickSortRecursive(T* pArr, int d, int h, L cmpLess)
    {
        int i;
        int j;
        T str;
    begin:
        i = d;
        j = h;
        str = pArr[(d + h) >> 1];
        do
        {
            while (cmpLess(pArr[i], str))
            {
                i++;
            }
            while (cmpLess(str, pArr[j]))
            {
                j--;
            }
            if (j >= i)
            {
                if (j != i)
                {
                    swap(pArr[j], pArr[i]);
                }
                j--;
                i++;
            }
        } while (i <= j);

        if (d < j)
        {
            quickSortRecursive(pArr, d, j, cmpLess);
        }
        if (i < h)
        {
            d = i;
            goto begin;
        }
    }

    template void quickSortRecursive<unsigned int, less<unsigned int> >(unsigned int* pArr, int d, int h, less<unsigned int> cmpLess);
}

// @f4 0x1414d5d20  Havok/common/base/types/hkSignalSlots.hxx:97
namespace ns_hkSignal1_subscribe_hknpActionManagerEx {
// weak twin of 0x1414c7710 (L0207): only the derived MemberSlot vftable differs. The thread-local memory-
// router heap allocates a 0x20-byte slot object; on success the object is
// built in place (base-class vft, fields from the owner slot and the two
// arguments, the owner keeps its low-bit tag) and gets its derived vft.
// Guard is written positive with per-branch returns (L350), the object
// pointer flows straight into every store (L320/L300), no integer re-copy.
// The member word is a volatile member so the two field stores keep their
// source order (a volatile member is a property of the type, R1510/L520).
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsSlot);
extern unsigned int hkMemoryRouter_s_memoryRouter;    // hkMemoryRouter::s_memoryRouter TLS index
extern unsigned char hkSlot_vftable[]; // hkSlot base-class vftable
extern unsigned char hkSignal1_MemberSlot_vftable_hknpActionManagerEx[]; // MemberSlot derived vftable (hknpWorldEx, signal 1)

typedef unsigned long long hkUptr;
typedef unsigned int hkUint32;


struct hkMemberSlotStub {
    void** m_vft;               // +0x00
    hkUptr m_objRef;            // +0x08
    hkUptr volatile m_member;   // +0x10
    hkUptr m_event;             // +0x18
};

void* hkSignal1_subscribe_hknpActionManagerEx(void* owner, hkUptr object, hkUptr method)
{
    hkMemoryAllocator* heap = *reinterpret_cast<hkMemoryAllocator**>(
        static_cast<char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter)) + 0x58);     // router.m_heap
    hkMemberSlotStub* p = static_cast<hkMemberSlotStub*>(heap->blockAlloc(0x20));
    hkUptr* tag = static_cast<hkUptr*>(owner);
    if (p != 0) {
        p->m_vft = reinterpret_cast<void**>(hkSlot_vftable);             // base ctor vft
        hkUptr objRef = *tag & ~static_cast<hkUptr>(3);                 // masked copy in own reg
        p->m_objRef = objRef;
        p->m_member = object;
        *tag = (static_cast<hkUint32>(*tag) & 3u) | reinterpret_cast<hkUptr>(p);
        p->m_event = method;
        p->m_vft = reinterpret_cast<void**>(hkSignal1_MemberSlot_vftable_hknpActionManagerEx);             // derived vft
        return p;
    }
    return 0;
}
}   // namespace ns_hkSignal1_subscribe_hknpActionManagerEx

// @f4 0x1414d5db0  Havok/common/base/types/hkSignalSlots.hxx:97
namespace ns_hkSignal2_subscribe_hknpStepInput_hknpActionManagerEx {
// src: PDB 1.10.155 - hkSignal2<hknpWorld *,hknpStepInput const &>::subscribe<`anonymous namespace'::hknpActionManagerEx, void (__cdecl hknpActionManagerEx::*)(hknpWorld *,hknpStepInput const &)>
// Registers: rcx = signal, rdx = observer, r8 = method, r9 = debug name (unused).

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsIndex);

extern const unsigned char hkSlot_vftable[]; // hkSlot::`vftable'
extern const unsigned char hkSignal2_MemberSlot_vftable_hknpStepInput_hknpActionManagerEx[]; // member slot `vftable'
extern unsigned hkMemoryRouter_s_memoryRouter;              // hkMemoryRouter::s_memoryRouter.m_slotID

struct AllocatorVtable
{
    void* reserved;
    void* (__fastcall* allocate)(void* allocator, unsigned __int64 size);
};

struct Allocator
{
    AllocatorVtable* vtable;
};

struct SignalSlot
{
    const unsigned char* vftable;
    unsigned __int64 next;
    void* observer;
    const void* method;
};

struct Signal
{
    unsigned __int64 slots;
};

void* hkSignal2_subscribe_hknpStepInput_hknpActionManagerEx(Signal* signal, void* object, const void* method, const char* name)
{
    (void)name;
    void** router = (void**)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Allocator* allocator = (Allocator*)router[11];
    void* memory = allocator->vtable->allocate(allocator, 32);
    SignalSlot* slot = (SignalSlot*)memory;
    if (slot != nullptr)
    {
        slot->vftable = hkSlot_vftable;
        slot->next = signal->slots & 0xFFFFFFFFFFFFFFFCull;
        slot->observer = object;
        SignalSlot*& slotRef = slot;
        unsigned int flags = (unsigned int)signal->slots & 3;
        signal->slots = flags | (unsigned __int64)slotRef;
        slot->method = method;
        slot->vftable = hkSignal2_MemberSlot_vftable_hknpStepInput_hknpActionManagerEx;
        return slot;
    }
    return nullptr;
}
}   // namespace ns_hkSignal2_subscribe_hknpStepInput_hknpActionManagerEx

// @f4 0x1414d5e40  Havok/common/base/types/hkSignalSlots.hxx:97
namespace ns_hkSignal2_subscribe_hkVector4f {
// G002 (havok): allocate-and-construct, 138 B. The thread-local memory-
// router heap allocates a 0x20-byte slot object; on success the object is
// built in place (base-class vft, fields from the owner slot and the two
// arguments, the owner keeps its low-bit tag) and gets its derived vft.
// Guard is written positive with per-branch returns (L350), the object
// pointer flows straight into every store (L320/L300), no integer re-copy.
// The member word is a volatile member so the two field stores keep their
// source order (a volatile member is a property of the type, R1510/L520).
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsSlot);
extern unsigned int hkMemoryRouter_s_memoryRouter;    // hkMemoryRouter::s_memoryRouter TLS index
extern unsigned char hkSlot_vftable[]; // hkSlot base-class vftable
extern unsigned char hkSignal2_MemberSlot_vftable_hkVector4f[]; // MemberSlot derived vftable (hknpWorldEx, signal 1)

typedef unsigned long long hkUptr;
typedef unsigned int hkUint32;


struct hkMemberSlotStub {
    void** m_vft;               // +0x00
    hkUptr m_objRef;            // +0x08
    hkUptr volatile m_member;   // +0x10
    hkUptr m_event;             // +0x18
};

void* hkSignal2_subscribe_hkVector4f(void* owner, hkUptr object, hkUptr method)
{
    hkMemoryAllocator* heap = *reinterpret_cast<hkMemoryAllocator**>(
        static_cast<char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter)) + 0x58);     // router.m_heap
    hkMemberSlotStub* p = static_cast<hkMemberSlotStub*>(heap->blockAlloc(0x20));
    hkUptr* tag = static_cast<hkUptr*>(owner);
    if (p != 0) {
        p->m_vft = reinterpret_cast<void**>(hkSlot_vftable);             // base ctor vft
        hkUptr objRef = *tag & ~static_cast<hkUptr>(3);                 // masked copy in own reg
        p->m_objRef = objRef;
        p->m_member = object;
        *tag = (static_cast<hkUint32>(*tag) & 3u) | reinterpret_cast<hkUptr>(p);
        p->m_event = method;
        p->m_vft = reinterpret_cast<void**>(hkSignal2_MemberSlot_vftable_hkVector4f);             // derived vft
        return p;
    }
    return 0;
}
}   // namespace ns_hkSignal2_subscribe_hkVector4f

// @f4 0x1414d5ed0  Havok/common/base/types/hkSignalSlots.hxx:97
namespace ns_hkSignal2_subscribe_hknpBodyId_hknpActionManagerEx {
// src: PC_PDB_2019 0x1414d5ed0
// hkSignal2<hknpWorld * __ptr64,hknpBodyId>::subscribe<`anonymous namespace'::hknpActionManagerEx,void (__cdecl A0xf0a6284e::hknpActionManagerEx::*)(hknpWorld * __ptr64,hknpBodyId) __ptr64>
// Registers: rcx = signal, rdx = observer, r8 = method, r9 = debug name (unused).

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsIndex);

extern const unsigned char hkSlot_vftable[]; // hkSlot::`vftable'
extern const unsigned char hkSignal2_MemberSlot_vftable_hknpBodyId_hknpActionManagerEx[]; // member slot `vftable'
extern unsigned hkMemoryRouter_s_memoryRouter;              // hkMemoryRouter::s_memoryRouter.m_slotID

struct AllocatorVtable
{
    void* reserved;
    void* (__fastcall* allocate)(void* allocator, unsigned __int64 size);
};

struct Allocator
{
    AllocatorVtable* vtable;
};

struct SignalSlot
{
    const unsigned char* vftable;
    unsigned __int64 next;
    void* observer;
    const void* method;
};

struct Signal
{
    unsigned __int64 slots;
};

void* hkSignal2_subscribe_hknpBodyId_hknpActionManagerEx(Signal* signal, void* object, const void* method, const char* name)
{
    (void)name;
    void** router = (void**)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Allocator* allocator = (Allocator*)router[11];
    void* memory = allocator->vtable->allocate(allocator, 32);
    SignalSlot* slot = (SignalSlot*)memory;
    if (slot != nullptr)
    {
        slot->vftable = hkSlot_vftable;
        slot->next = signal->slots & 0xFFFFFFFFFFFFFFFCull;
        slot->observer = object;
        SignalSlot*& slotRef = slot;
        unsigned int flags = (unsigned int)signal->slots & 3;
        signal->slots = flags | (unsigned __int64)slotRef;
        slot->method = method;
        slot->vftable = hkSignal2_MemberSlot_vftable_hknpBodyId_hknpActionManagerEx;
        return slot;
    }
    return nullptr;
}
}   // namespace ns_hkSignal2_subscribe_hknpBodyId_hknpActionManagerEx

// @f4 0x1414d61b0  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hkRefPtr_hknpAction_hkContainerHeapAllocator_dtor {
// An object whose reference count lives in the low half of the word at +8.
struct hkReferencedObject {
    virtual void Unk00();
    virtual void Unk08();
    virtual void getClassType();
    virtual void DeleteThis();

    uint16_t refCount;
    uint16_t unk0A;
};

// The allocator that owns the array's block.
struct hkMemoryAllocator {
    virtual void Unk00();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void Deallocate(void* block, uint32_t size);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

// An array of reference-counted pointers with a capacity whose top bit marks a block it does not own.
struct PointerArray {
    hkReferencedObject** data;
    int32_t size;
    int32_t capacity;
};

void hkArray_hkRefPtr_hknpAction_hkContainerHeapAllocator_dtor(PointerArray* array)
{
    hkReferencedObject** items = array->data;
    for (int i = array->size - 1; i >= 0; --i) {
        hkReferencedObject*& slot = items[i];
        hkReferencedObject* object = slot;
        if (object && object->unk0A != 0) {
            long* word = (long*)&object->refCount;
            long oldValue;
            long newValue;
            do {
                oldValue = *word;
                newValue = (((oldValue - 1) ^ oldValue) & 0xFFFF) ^ oldValue;
            } while (_InterlockedCompareExchange(word, newValue, oldValue) != oldValue);
            if ((uint16_t)newValue == 0) {
                object->DeleteThis();
            }
        }
        slot = 0;
    }
    array->size = 0;
    if (array->capacity >= 0) {
        hkMemoryAllocator* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->Deallocate(array->data, (array->capacity & 0x3FFFFFFF) * 8);
    }
    array->data = 0;
    array->capacity = (int32_t)0x80000000;
}
}   // namespace ns_hkArray_hkRefPtr_hknpAction_hkContainerHeapAllocator_dtor

// @f4 0x1414d6290  Havok/common/base/types/hkrefptr.inl:61
namespace ns_hkRefPtr_hknpAction_dtor {
class hkClass;

class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void ReservedVirtual();
    virtual const hkClass* GetClassType() const;
    virtual void DeleteThisReferencedObject();

    struct ReferenceFields {
        uint16_t referenceCount;
        uint16_t memorySizeAndFlags;
    };

    union ReferenceState {
        ReferenceFields fields;
        volatile long packed;
    } reference;
};

// src: reasoned name from decrementing the packed Havok reference count and clearing the slot.
void ResetHavokReferenceSlot(hkReferencedObject*& slot)
{
    const uint32_t referenceCountMask = 0xffff;
    hkReferencedObject* object = slot;
    if (object && object->reference.fields.memorySizeAndFlags != 0) {
        long previous;
        long next;
        do {
            previous = object->reference.packed;
            const uint32_t bits = static_cast<uint32_t>(previous);
            next = static_cast<long>(bits ^ ((bits ^ (bits - 1)) & referenceCountMask));
        } while (_InterlockedCompareExchange(&object->reference.packed, next, previous) != previous);
        if ((next & referenceCountMask) == 0) {
            object->DeleteThisReferencedObject();
        }
    }
    slot = nullptr;
}
}   // namespace ns_hkRefPtr_hknpAction_dtor

// @f4 0x1414d6320
namespace ns_hknpActionManager_Signals_dtor {
struct Signals {
    uint8_t pad0[0x8];
    uintptr_t vtable;
};

void hkSignal_destroy(Signals* obj);

void hknpActionManager_Signals_dtor(Signals* obj)
{
    hkSignal_destroy(reinterpret_cast<Signals*>(reinterpret_cast<uintptr_t>(obj) + 8));
    hkSignal_destroy(obj);
}
}   // namespace ns_hknpActionManager_Signals_dtor

// @f4 0x1414d6370  Havok/common/base/types/hkSignalSlots.hxx:51
namespace ns_hkSignal1_MemberSlot_operator_new_hknpActionManagerEx {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);


extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)


// operator new of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void* hkSignal1_MemberSlot_operator_new_hknpActionManagerEx()
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(0x20);
}
}   // namespace ns_hkSignal1_MemberSlot_operator_new_hknpActionManagerEx

// @f4 0x1414d63a0  Havok/common/base/types/hkSignalSlots.hxx:51
namespace ns_hkSignal2_MemberSlot_operator_new_hknpStepInput_hknpActionManagerEx {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);


extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)


// operator new of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void* hkSignal2_MemberSlot_operator_new_hknpStepInput_hknpActionManagerEx()
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(0x20);
}
}   // namespace ns_hkSignal2_MemberSlot_operator_new_hknpStepInput_hknpActionManagerEx

// @f4 0x1414d63d0  Havok/common/base/types/hkSignalSlots.hxx:51
namespace ns_hkSignal2_MemberSlot_operator_new_hkVector4f {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);


extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)


// operator new of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void* hkSignal2_MemberSlot_operator_new_hkVector4f()
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(0x20);
}
}   // namespace ns_hkSignal2_MemberSlot_operator_new_hkVector4f

// @f4 0x1414d6400  Havok/common/base/types/hkSignalSlots.hxx:51
namespace ns_hkSignal2_MemberSlot_operator_new_hknpBodyId_hknpActionManagerEx {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);


extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)


// operator new of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void* hkSignal2_MemberSlot_operator_new_hknpBodyId_hknpActionManagerEx()
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(0x20);
}
}   // namespace ns_hkSignal2_MemberSlot_operator_new_hknpBodyId_hknpActionManagerEx

// @f4 0x1414d6430  Havok/common/base/types/hkSignalSlots.hxx:51
namespace ns_hkSignal1_MemberSlot_operator_delete_hknpActionManagerEx {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);


extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)


// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hkSignal1_MemberSlot_operator_delete_hknpActionManagerEx(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x20);
    }
}
}   // namespace ns_hkSignal1_MemberSlot_operator_delete_hknpActionManagerEx

// @f4 0x1414d6470  Havok/common/base/types/hkSignalSlots.hxx:51
namespace ns_hkSignal2_MemberSlot_operator_delete_hknpStepInput_hknpActionManagerEx {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);


extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)


// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hkSignal2_MemberSlot_operator_delete_hknpStepInput_hknpActionManagerEx(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x20);
    }
}
}   // namespace ns_hkSignal2_MemberSlot_operator_delete_hknpStepInput_hknpActionManagerEx

// @f4 0x1414d64b0  Havok/common/base/types/hkSignalSlots.hxx:51
namespace ns_hkSignal2_MemberSlot_operator_delete_hkVector4f {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);


extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)


// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hkSignal2_MemberSlot_operator_delete_hkVector4f(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x20);
    }
}
}   // namespace ns_hkSignal2_MemberSlot_operator_delete_hkVector4f

// @f4 0x1414d64f0  Havok/common/base/types/hkSignalSlots.hxx:51
namespace ns_hkSignal2_MemberSlot_operator_delete_hknpBodyId_hknpActionManagerEx {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);


extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)


// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hkSignal2_MemberSlot_operator_delete_hknpBodyId_hknpActionManagerEx(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x20);
    }
}
}   // namespace ns_hkSignal2_MemberSlot_operator_delete_hknpBodyId_hknpActionManagerEx

// @f4 0x1414d6540  Havok/common/base/types/hkSignalSlots.hxx:19
namespace ns_hkSignal1_Slot_operator_delete_hknpWorld {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);


extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)


// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hkSignal1_Slot_operator_delete_hknpWorld(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x18);
    }
}
}   // namespace ns_hkSignal1_Slot_operator_delete_hknpWorld

// @f4 0x1414d6580  Havok/common/base/types/hkSignalSlots.hxx:19
namespace ns_hkSignal2_Slot_operator_delete_hknpStepInput {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);


extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)


// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hkSignal2_Slot_operator_delete_hknpStepInput(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x18);
    }
}
}   // namespace ns_hkSignal2_Slot_operator_delete_hknpStepInput

// @f4 0x1414d65c0  Havok/common/base/types/hkSignalSlots.hxx:19
namespace ns_hkSignal2_Slot_operator_delete_hkVector4f {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);


extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)


// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hkSignal2_Slot_operator_delete_hkVector4f(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x18);
    }
}
}   // namespace ns_hkSignal2_Slot_operator_delete_hkVector4f

// @f4 0x1414d6600  Havok/physics/physics/extensions/actions/hknpActionManager.h:33
namespace ns_hknpActionManager_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t index);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

// The per-thread data block, reached through the thread's slot.  src: reasoned name
struct ThreadBlock {
    char pad00[0x58];
    class Dispatcher* dispatcher;  // 0x58
};

// The interface the thread dispatcher implements.  src: reasoned name
class Dispatcher {
public:
    virtual void unknown00();
    virtual void blockAlloc();
    virtual void blockFree(void* owner, uint32_t value);  // 0x10
};

// One request with an optional explicit value.  src: reasoned name
struct Request {
    char pad00[0x0a];
    uint16_t value;  // 0x0a
};

// Sends the request to the thread's dispatcher, using the request's value unless it carries the empty marker.
// src: reasoned name
void Request_Submit(Request* p, uint64_t nbytes)
{
    uint16_t own = p->value;
    uint64_t effective = own == 0xffff ? nbytes : own;
    ThreadBlock* block = (ThreadBlock*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    block->dispatcher->blockFree(p, (uint32_t)effective);
}
}   // namespace ns_hknpActionManager_operator_delete

// @f4 0x1414d6690
namespace ns_hkSignal1_MemberSlot_scalar_deleting_dtor_hknpActionManagerEx {
extern const void* const hkSlot_vftable[];
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI MemberSlotOfhknpActionManagerEx; REASONED destroys the object and conditionally releases its storage.
void* DeleteMemberSlotOfhknpActionManagerEx(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = hkSlot_vftable;
    if (flags & 1) {
        const uint32_t size = 32;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace ns_hkSignal1_MemberSlot_scalar_deleting_dtor_hknpActionManagerEx

// @f4 0x1414d66d0
namespace ns_hkSignal2_MemberSlot_scalar_deleting_dtor_hknpStepInput_hknpActionManagerEx {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);


extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)


// a Havok base class with an inline virtual destructor (only its vtable matters here)
class hkSlot
{
public:
    virtual ~hkSlot() {}
};

// scalar deleting destructor of a class derived from hkSlot, with a fixed-size Havok class allocator
void* hkSignal2_MemberSlot_scalar_deleting_dtor_hknpStepInput_hknpActionManagerEx(hkSlot* self, unsigned int flags)
{
    self->hkSlot::~hkSlot();
    if (flags & 1)
    {
        hkMemoryRouter::getInstance().heap().blockFree(self, 0x20);
    }
    return self;
}
}   // namespace ns_hkSignal2_MemberSlot_scalar_deleting_dtor_hknpStepInput_hknpActionManagerEx

// @f4 0x1414d6710
namespace ns_hkSignal2_MemberSlot_scalar_deleting_dtor_hkVector4f {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);


extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)


// a Havok base class with an inline virtual destructor (only its vtable matters here)
class hkSlot
{
public:
    virtual ~hkSlot() {}
};

// scalar deleting destructor of a class derived from hkSlot, with a fixed-size Havok class allocator
void* hkSignal2_MemberSlot_scalar_deleting_dtor_hkVector4f(hkSlot* self, unsigned int flags)
{
    self->hkSlot::~hkSlot();
    if (flags & 1)
    {
        hkMemoryRouter::getInstance().heap().blockFree(self, 0x20);
    }
    return self;
}
}   // namespace ns_hkSignal2_MemberSlot_scalar_deleting_dtor_hkVector4f

// @f4 0x1414d6750
namespace ns_hkSignal2_MemberSlot_scalar_deleting_dtor_hknpBodyId_hknpActionManagerEx {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);


extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)


// a Havok base class with an inline virtual destructor (only its vtable matters here)
class hkSlot
{
public:
    virtual ~hkSlot() {}
};

// scalar deleting destructor of a class derived from hkSlot, with a fixed-size Havok class allocator
void* hkSignal2_MemberSlot_scalar_deleting_dtor_hknpBodyId_hknpActionManagerEx(hkSlot* self, unsigned int flags)
{
    self->hkSlot::~hkSlot();
    if (flags & 1)
    {
        hkMemoryRouter::getInstance().heap().blockFree(self, 0x20);
    }
    return self;
}
}   // namespace ns_hkSignal2_MemberSlot_scalar_deleting_dtor_hknpBodyId_hknpActionManagerEx

// @f4 0x1414d6790

// An hkRefPtr<T> (one reference-counted Havok object pointer).  src: reasoned
struct LocalHkRefPtr {
    LocalHkRefPtr& Clear();

    hkReferencedObject* object;
};

// src: reasoned name (drops the reference and clears the pointer)
LocalHkRefPtr& LocalHkRefPtr::Clear()
{
    if (object)
        object->removeReference();
    object = 0;
    return *this;
}

// @f4 0x1414d6800
namespace ns_hkSignal1_Slot_scalar_deleting_dtor_hknpWorld {
extern const void* hkSlot_vftable[];
extern unsigned long hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
// src: RTTI hkSlot identifies the deleting destructor.
void* DeleteHavokSlot(void* slot, unsigned int flags)
{
    *static_cast<const void**>(slot) = hkSlot_vftable;
    if (flags & 1) {
        void* router = TlsGetValue(hkMemoryRouter_s_memoryRouter);
        void* allocator = *reinterpret_cast<void**>(static_cast<char*>(router) + 0x58);
        typedef void (*FreeSized)(void*, void*, unsigned int);
        reinterpret_cast<hkMemoryAllocator*>(allocator)->blockFree(slot, 24);
    }
    return slot;
}
}   // namespace ns_hkSignal1_Slot_scalar_deleting_dtor_hknpWorld

// @f4 0x1414d6840
namespace ns_hkSignal2_Slot_scalar_deleting_dtor_hknpStepInput {
extern const void* const hkSlot_vftable[];
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI HkSignal2HknpWorldHknpStepInputConstSlot; REASONED destroys the object and conditionally releases its storage.
void* DeleteHkSignal2HknpWorldHknpStepInputConstSlot(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = hkSlot_vftable;
    if (flags & 1) {
        const uint32_t size = 24;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace ns_hkSignal2_Slot_scalar_deleting_dtor_hknpStepInput

// @f4 0x1414d6880
namespace ns_hkSignal2_Slot_scalar_deleting_dtor_hkVector4f {
extern const void* const hkSlot_vftable[];
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI HkSignal2HknpWorldHkVector4fConstSlot; REASONED destroys the object and conditionally releases its storage.
void* DeleteHkSignal2HknpWorldHkVector4fConstSlot(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = hkSlot_vftable;
    if (flags & 1) {
        const uint32_t size = 24;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace ns_hkSignal2_Slot_scalar_deleting_dtor_hkVector4f

// @f4 0x1414d68c0
namespace ns_hknpActionManager_scalar_deleting_dtor {
extern DWORD hkMemoryRouter_s_memoryRouter;

struct TlsContext
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    void* unk58;
};

struct hkMemoryAllocator
{
    virtual void unk00();
    virtual void blockAlloc();
    virtual void blockFree(void* object, uint32_t value);
};

struct hknpActionManager
{
    uint64_t unk00;
    uint16_t unk08;
    uint16_t unk0a;
};

void hknpActionManager_dtor(hknpActionManager* object);

hknpActionManager* hknpActionManager_scalar_deleting_dtor(hknpActionManager* object, int flag)
{
    hknpActionManager_dtor(object);

    if (flag & 1)
    {
        uint32_t value = 0x50;
        uint16_t field = object->unk0a;
        if (field != 0xffff)
            value = field;

        TlsContext* ctx = (TlsContext*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        hkMemoryAllocator* manager = *(hkMemoryAllocator**)&ctx->unk58;
        manager->blockFree(object, value);
    }

    return object;
}
}   // namespace ns_hknpActionManager_scalar_deleting_dtor

// @f4 0x1414d6920  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkRefPtr_hknpAction_clearAndDeallocate {


// Type traits Havok's array code selects on.  src: modding community (Buffout 4 PDB)
namespace hkTrait {
template <int VALUE>
struct TraitBool {
};
}


// The storage of Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };

    void clear();
    void _clearAndDeallocate(hkMemoryAllocator& allocator);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// Destroys every item and frees the heap block (unless the array does not own it).  src: modding community (Buffout 4 PDB)
template <>
void hkArrayBase<hkRefPtr<hknpAction>>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
    hkRefPtr<hknpAction>* elements = m_data;
    for (int i = m_size - 1; i >= 0; i--) {
        elements[i].~hkRefPtr<hknpAction>();
    }
    m_size = 0;
    if (m_capacityAndFlags >= 0) {
        alloc.bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * static_cast<int>(sizeof(hkRefPtr<hknpAction>)));
    }
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace ns_hkArrayBase_hkRefPtr_hknpAction_clearAndDeallocate

// @f4 0x1414d69f0  Havok/common/base/types/hkSignalSlots.hxx:124
namespace ns_hkSignal1_hknpAction_fire_hknpActionManager {
// hkSignal1_hknpAction_fire_hknpActionManager: calls every node of a singly linked list (its virtual at +0x10, with the given argument) while the list
// is marked busy. The low two bits of each link are flags: a node whose flags are set, before or after its call, is
// deleted and unlinked (the link keeps its own flags). The list's flags are cleared at the end. The list and its
// nodes are private stand-ins in own words.

class ListNode
{
public:
    virtual ~ListNode();
    virtual void matchMethod();
    virtual void call(void* argument);

    union
    {
        uintptr_t next;   // the next node, flags in the low two bits
        uint8_t flags;    // the low byte of the link
    };
};

struct NodeList
{
    void hkSignal1_hknpAction_fire_hknpActionManager(void* argument);

    uintptr_t head;   // the first node, flags in the low two bits
};

void NodeList::hkSignal1_hknpAction_fire_hknpActionManager(void* p0)
{
    head &= ~static_cast<uintptr_t>(2);
    head |= 1;
    uintptr_t* link = &head;
    ListNode* node = reinterpret_cast<ListNode*>(head & ~static_cast<uintptr_t>(3));
    while (node)
    {
        ListNode* next = reinterpret_cast<ListNode*>(node->next & ~static_cast<uintptr_t>(3));
        if (node->flags & 3)
        {
            delete node;
            *link = (*link & 3) | reinterpret_cast<uintptr_t>(next);
        }
        else
        {
            node->call(p0);
            if (node->flags & 3)
            {
                delete node;
                *link = (*link & 3) | reinterpret_cast<uintptr_t>(next);
            }
            else
            {
                link = &node->next;
            }
        }
        node = next;
    }
    head &= ~static_cast<uintptr_t>(3);
}
}   // namespace ns_hkSignal1_hknpAction_fire_hknpActionManager

// @f4 0x1414d6ac0  Havok/common/base/container/array/hkarray.inl:274
namespace ns_hkArrayBase_hkRefPtr_hknpAction_pushBack {


template <typename T>
class hkRefPtr
{
public:
	T* m_pntr;

	hkRefPtr& operator=(const hkRefPtr& rhs)
	{
		if (rhs.m_pntr)
			rhs.m_pntr->addReference();
		m_pntr = rhs.m_pntr;
		return *this;
	}
};


template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void _pushBack(hkMemoryAllocator& alloc, const T& t);
};

template <typename T>
void hkArrayBase<T>::_pushBack(hkMemoryAllocator& alloc, const T& t)
{
	if (m_size == (m_capacityAndFlags & 0x3FFFFFFF))
		hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
	T* p = &m_data[m_size];
	if (p)
		*p = t;
	++m_size;
}

template class hkArrayBase<hkRefPtr<hknpAction>>;
}   // namespace ns_hkArrayBase_hkRefPtr_hknpAction_pushBack

// @f4 0x1414d6b50  Havok/common/base/types/hkSignalSlots.hxx:58
namespace ns_hkSignal1_MemberSlot_call_hknpActionManagerEx {
struct Object
{
    void hkSignal1_MemberSlot_call_hknpActionManagerEx();

    uint8_t unk00[0x10];
    void* context; // 0x10
    void (*callback)(void* context); // 0x18
};

// Calls the callback with the context.
void Object::hkSignal1_MemberSlot_call_hknpActionManagerEx()
{
    callback(context);
}
}   // namespace ns_hkSignal1_MemberSlot_call_hknpActionManagerEx

// @f4 0x1414d6b60  Havok/common/base/types/hkSignalSlots.hxx:58
namespace ns_hkSignal2_MemberSlot_call_hknpStepInput_hknpActionManagerEx {
struct Object
{
    void hkSignal2_MemberSlot_call_hknpStepInput_hknpActionManagerEx();

    uint8_t unk00[0x10];
    void* context; // 0x10
    void (*callback)(void* context); // 0x18
};

// Calls the callback with the context.
void Object::hkSignal2_MemberSlot_call_hknpStepInput_hknpActionManagerEx()
{
    callback(context);
}
}   // namespace ns_hkSignal2_MemberSlot_call_hknpStepInput_hknpActionManagerEx

// @f4 0x1414d6b70  Havok/common/base/types/hkSignalSlots.hxx:58
namespace ns_hkSignal2_MemberSlot_call_hkVector4f {
struct Object
{
    void hkSignal2_MemberSlot_call_hkVector4f();

    uint8_t unk00[0x10];
    void* context; // 0x10
    void (*callback)(void* context); // 0x18
};

// Calls the callback with the context.
void Object::hkSignal2_MemberSlot_call_hkVector4f()
{
    callback(context);
}
}   // namespace ns_hkSignal2_MemberSlot_call_hkVector4f

// @f4 0x1414d6b80  Havok/common/base/types/hkSignalSlots.hxx:58
namespace ns_hkSignal2_MemberSlot_call_hknpBodyId_hknpActionManagerEx {
// call: a Havok signal's member slot passes the fired arguments on to its subscriber: it calls the subscribed
// method on the subscribed object (the slot's call, vtable slot 2, named by its placeholder here).
// Written after the Havok 2014.1.0 SDK headers (hkSignalSlots.h and .hxx, hkPtrAndInt.h); private stand-ins of
// those classes until include/ has them. The signal, slot, subscriber and argument types are named by the RTTI of
// this slot's vtable.


// src: Havok 2014.1.0 SDK, Common/Base/Types/hkSignalSlots.hxx (the two-argument signal)
template <typename P0, typename P1>
struct hkSignal2 : hkSignal
{
    struct Slot : hkSlot
    {
        virtual ~Slot() {}
    };

    template <typename TYPE, typename METHOD>
    struct MemberSlot : Slot
    {
        // call: calls the subscribed method on the subscribed object.
        void call(P0 p0, P1 p1) { (reinterpret_cast<TYPE*>(Slot::m_object)->*m_method)(p0, p1); }

        METHOD m_method;
    };
};

// src: RTTI (type names, from the slot vtable of this signal)
class hknpWorld;  // src: RTTI


namespace
{
class __single_inheritance hknpActionManagerEx;  // src: RTTI (a class in an anonymous namespace)
}

template void hkSignal2<hknpWorld*, hknpBodyId>::MemberSlot<hknpActionManagerEx, void (hknpActionManagerEx::*)(hknpWorld*, hknpBodyId)>::call(hknpWorld* p0, hknpBodyId p1);
}   // namespace ns_hkSignal2_MemberSlot_call_hknpBodyId_hknpActionManagerEx

// @f4 0x1414d6ba0  Havok/common/base/container/array/hkarray.inl:90
namespace ns_hkArrayBase_hkRefPtr_hknpAction_clear {


// Type traits Havok's array code selects on.  src: modding community (Buffout 4 PDB)
namespace hkTrait {
template <int VALUE>
struct TraitBool {
};
}


// The storage of Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };

    void clear();
    void _clearAndDeallocate(hkMemoryAllocator& allocator);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// Destroys every item; keeps the block.  src: modding community (Buffout 4 PDB)
template <>
void hkArrayBase<hkRefPtr<hknpAction>>::clear()
{
    hkRefPtr<hknpAction>* elements = m_data;
    for (int i = m_size - 1; i >= 0; i--) {
        elements[i].~hkRefPtr<hknpAction>();
    }
    m_size = 0;
}
}   // namespace ns_hkArrayBase_hkRefPtr_hknpAction_clear

// @f4 0x1414d6c80  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_hkRefPtr_hknpAction_hkContainerHeapAllocator_clearAndDeallocate {
// Reference-counted object: 16-bit count next to a 16-bit size word (zero means not heap-counted).
class hknpAction
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void getClassType();
    virtual void DeleteThis();  // slot 3

    uint16_t refCount;  // 0x08
    uint16_t memSize;   // 0x0a

    void Release()
    {
        long* word = reinterpret_cast<long*>(&refCount);
        long oldValue;
        long newValue;
        do
        {
            oldValue = *word;
            newValue = (oldValue & 0xffff0000) | ((oldValue - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newValue, oldValue) != oldValue);
        if ((newValue & 0xffff) == 0)
            DeleteThis();
    }
};

// Memory allocator interface.
class hkMemoryAllocator
{
public:
    virtual void Slot00();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void BufFree(void* memory, int size);
};

// Heap allocator for container storage.
class ContainerAllocator : public hkMemoryAllocator
{
};

extern ContainerAllocator hkContainerHeapAllocator_s_alloc;

// The allocator container storage comes from.
inline hkMemoryAllocator& ContainerHeap()
{
    return hkContainerHeapAllocator_s_alloc;
}

// Counted pointer; dropping it releases the object.
struct CountedPointer
{
    hknpAction* object;

    void Reset()
    {
        if (object && object->memSize)
            object->Release();
        object = 0;
    }
};

// Array of counted pointers: data, size, then capacity with the do-not-free flag in bit 31.
struct CountedPointerArray
{
    CountedPointer* data;
    int size;              // 0x08
    int capacityAndFlags;  // 0x0c

    void hkArray_hkRefPtr_hknpAction_hkContainerHeapAllocator_clearAndDeallocate();
};

// Releases every element from the back, then frees the storage unless it is borrowed.
void CountedPointerArray::hkArray_hkRefPtr_hknpAction_hkContainerHeapAllocator_clearAndDeallocate()
{
    CountedPointer* items = data;
    for (int i = size - 1; i >= 0; --i)
        items[i].Reset();
    size = 0;
    if (capacityAndFlags >= 0)
        ContainerHeap().BufFree(data, (capacityAndFlags & 0x3fffffff) * 8);
    data = 0;
    capacityAndFlags = 0x80000000;
}
}   // namespace ns_hkArray_hkRefPtr_hknpAction_hkContainerHeapAllocator_clearAndDeallocate

// @f4 0x1414d6d50  Havok/common/base/types/hkSignalSlots.hxx:120
namespace ns_hkSignal1_hknpAction_fire_hknpActionManager_2 {
// hkSignal1_hknpAction_fire_hknpActionManager_2: calls every node of a singly linked list (its virtual at +0x10, with the given argument) while the list
// is marked busy. The low two bits of each link are flags: a node whose flags are set, before or after its call, is
// deleted and unlinked (the link keeps its own flags). The list's flags are cleared at the end. The list and its
// nodes are private stand-ins in own words.

class ListNode
{
public:
    virtual ~ListNode();
    virtual void matchMethod();
    virtual void call(void* argument);

    union
    {
        uintptr_t next;   // the next node, flags in the low two bits
        uint8_t flags;    // the low byte of the link
    };
};

struct NodeList
{
    void hkSignal1_hknpAction_fire_hknpActionManager_2(void* argument);

    uintptr_t head;   // the first node, flags in the low two bits
};

void NodeList::hkSignal1_hknpAction_fire_hknpActionManager_2(void* p0)
{
    head &= ~static_cast<uintptr_t>(2);
    head |= 1;
    uintptr_t* link = &head;
    ListNode* node = reinterpret_cast<ListNode*>(head & ~static_cast<uintptr_t>(3));
    while (node)
    {
        ListNode* next = reinterpret_cast<ListNode*>(node->next & ~static_cast<uintptr_t>(3));
        if (node->flags & 3)
        {
            delete node;
            *link = (*link & 3) | reinterpret_cast<uintptr_t>(next);
        }
        else
        {
            node->call(p0);
            if (node->flags & 3)
            {
                delete node;
                *link = (*link & 3) | reinterpret_cast<uintptr_t>(next);
            }
            else
            {
                link = &node->next;
            }
        }
        node = next;
    }
    head &= ~static_cast<uintptr_t>(3);
}
}   // namespace ns_hkSignal1_hknpAction_fire_hknpActionManager_2

// @f4 0x1414d6e20  Havok/physics/physics/dynamics/world/hknpWorld.inl:64
namespace ns_hknpWorld_getBodyCapacity {
// Prepares the sub-object.  src: reasoned name
extern "C" void hknpThreadSafetyCheck_acquireReadAccess(void* aSub);

// Finishes the sub-object.  src: reasoned name
extern "C" void hknpThreadSafetyCheck_releaseReadAccess(void* aSub);

// The owner.  src: reasoned name
struct hknpWorld
{
    char pad000[0x2c];
    unsigned int m_bodyManager_m_bodies_m_capacityAndFlags;   // 0x2c
    char pad030[0x660];
    char m_sub690[0x08];  // 0x690
    unsigned int getBodyCapacity();
};

// Rebuilds the sub-object and returns the masked flags.
// src: reasoned name
unsigned int hknpWorld::getBodyCapacity()
{
    struct SubHandle { void* m_pSub; };
    SubHandle handle;
    handle.m_pSub = (char*)this + 0x690;
    hknpThreadSafetyCheck_acquireReadAccess(handle.m_pSub);
    unsigned int flags = m_bodyManager_m_bodies_m_capacityAndFlags & 0x3fffffff;
    hknpThreadSafetyCheck_releaseReadAccess(handle.m_pSub);
    return flags;
}
}   // namespace ns_hknpWorld_getBodyCapacity

// @f4 0x1414d6ec0  Havok/common/base/types/hkSignalSlots.hxx:61
int hkSignal1_MemberSlot_matchMethod_hknpActionManagerEx(void* a, void* b, int c)
{
    if (c == 8)
    {
        void* value = *(void**)((uint8_t*)a + 0x18);
        if (*(void**)b == value)
        {
            return 1;
        }
    }
    return 0;
}

// @f4 0x1414d6ee0  Havok/common/base/types/hkSignalSlots.hxx:61
int hkSignal2_MemberSlot_matchMethod_hknpStepInput_hknpActionManagerEx(void* a, void* b, int c)
{
    if (c == 8)
    {
        void* value = *(void**)((uint8_t*)a + 0x18);
        if (*(void**)b == value)
        {
            return 1;
        }
    }
    return 0;
}

// @f4 0x1414d6f00  Havok/common/base/types/hkSignalSlots.hxx:61
int hkSignal2_MemberSlot_matchMethod_hkVector4f(void* a, void* b, int c)
{
    if (c == 8)
    {
        void* value = *(void**)((uint8_t*)a + 0x18);
        if (*(void**)b == value)
        {
            return 1;
        }
    }
    return 0;
}

// @f4 0x1414d6f20  Havok/common/base/types/hkSignalSlots.hxx:61
int hkSignal2_MemberSlot_matchMethod_hknpBodyId_hknpActionManagerEx(void* a, void* b, int c)
{
    if (c == 8)
    {
        void* value = *(void**)((uint8_t*)a + 0x18);
        if (*(void**)b == value)
        {
            return 1;
        }
    }
    return 0;
}

// @f4 0x1414d6f40  Havok/common/base/container/array/hkarray.h:345
namespace ns_hkArray_hkRefPtr_hknpAction_hkContainerHeapAllocator_pushBack {

class hkMemoryAllocator
{
public:
	virtual void Unknown00();
};

class hkContainerHeapAllocator : public hkMemoryAllocator
{
};


extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;


template <typename T>
class hkRefPtr
{
public:
	T* m_pntr;

	hkRefPtr& operator=(const hkRefPtr& rhs)
	{
		if (rhs.m_pntr != 0)
			rhs.m_pntr->addReference();
		m_pntr = rhs.m_pntr;
		return *this;
	}
};

class hkArrayUtil
{
public:
	static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void pushBack(const T& t);
};

// src: PC_PDB_2019 0x1414d6f40
template <typename T, typename A>
void hkArray<T, A>::pushBack(const T& e)
{
	if (m_size == (m_capacityAndFlags & 0x3FFFFFFF))
		hkArrayUtil::_reserveMore(hkContainerHeapAllocator_s_alloc, this, sizeof(T));
	T* p = &m_data[m_size];
	if (p)
		*p = e;
	++m_size;
}

template class hkArray<hkRefPtr<hknpAction>, hkContainerHeapAllocator>;
}   // namespace ns_hkArray_hkRefPtr_hknpAction_hkContainerHeapAllocator_pushBack

// @f4 0x1414d6fd0  Havok/common/base/container/array/hkarray.inl:202
namespace ns_hkArrayBase_hkRefPtr_hknpAction_removeAt {
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;


class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElem, int sizeElem);

    // (Havok declares these HK_FORCE_INLINE.)
    template<typename T>
    static __forceinline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
        {
            t[i].~T();
        }
    }

    template<typename T>
    static __forceinline void construct(T* t, int n)
    {
        for (int i = 0; i < n; ++i)
        {
            new (t + i) T();
        }
    }
};

namespace hkMemUtil
{
    // Copies one SIZE-byte object as 64-bit words.
    template<int SIZE, int ALIGN>
    inline void memCpyOneAligned(void* dst, const void* src)
    {
        for (int i = 0; i < SIZE / 8; ++i)
        {
            static_cast<unsigned __int64*>(dst)[i] = static_cast<const unsigned __int64*>(src)[i];
        }
    }
}

template<typename T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }

    // Destroys element index and moves the last element into its place.
    // src: PC_PDB_2019 0x1414d6fd0
    void removeAt(int index)
    {
        hkArrayUtil::destruct(m_data + index, 1);
        m_size--;
        if (m_size != index)
        {
            hkMemUtil::memCpyOneAligned<sizeof(T), 8>(m_data + index, m_data + m_size);
        }
    }

    void _setSize(hkMemoryAllocator& alloc, int n)
    {
        _reserve(alloc, n);
        hkArrayUtil::destruct(m_data + n, m_size - n);
        hkArrayUtil::construct(m_data + m_size, n - m_size);
        m_size = n;
    }

    // Destroys the elements and frees the buffer (unless it is not owned).
    void _clearAndDeallocate(hkMemoryAllocator& alloc)
    {
        clear();
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        {
            alloc.bufFree(m_data, getCapacity() * static_cast<int>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};


template void hkArrayBase<hkRefPtr<hknpAction> >::removeAt(int index);
}   // namespace ns_hkArrayBase_hkRefPtr_hknpAction_removeAt
