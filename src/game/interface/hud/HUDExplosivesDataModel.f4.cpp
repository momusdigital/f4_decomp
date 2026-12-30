// Functions of game/interface/hud/HUDExplosivesDataModel in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "Setting.h"
#include <type_traits>
#include <intrin.h>
#include "BSHandleRefObject.h"
#include "NiRefObject.h"
#include "TESObjectREFR.h"
#include "TESForm.h"
#include <new>
#include <stdint.h>
#include "shared/ArrayEqualFunctor.h"
#include "BSTEventSink.h"
#include "shared/BSTValueRequestEvent.h"
#include "NiAVObject.h"
#include "NiPoint3.h"
#include "IAnimationGraphManagerHolder.h"
#include "IKeywordFormBase.h"
#include "ActorValueOwner.h"
#include "shared/HandleManager.h"
#include "shared/BSPointerHandleManagerInterface.h"
#include "BSReadWriteLock.h"
#include "shared/BSAutoLockReadLockPolicy.h"
#include "NiPointer.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "shared/BSTOptional.h"
#include "shared/BSTValueEvent.h"
#include "BSTEventSource.h"
#include "types/BSFixedStringCS.h"
#include "types/HUDExplosiveIndicatorData.h"
#include "types/ExplosiveIndicatorResultEvent.h"
#include "enums/BSContainer.h"

// @f4 0x140a30ae0  game/interface/hud/HUDExplosivesDataModel.cpp:47
namespace ns_HUDExplosivesDataModel_dtor {
class BSFixedString {const char* data;public:~BSFixedString();};
typedef BSFixedString HUDModeType;
extern void BSTArrayBase_dtor(BSTArrayBase*);
extern void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator*);
template<class T,class Allocator> class BSTArray {
 Allocator allocator;BSTArrayBase base;
public:~BSTArray() {
  T* p=static_cast<T*>(allocator.data);
  if(p) {unsigned int count=base.size;if(count) {size_t remaining=count;do {p->~T();++p;}while(--remaining);}allocator.Deallocate();base.size=0;}
  BSTArrayBase_dtor(&base);BSTArrayHeapAllocator_dtor(&allocator);
 }
};
class HUDModes {BSTArray<HUDModeType,BSTArrayHeapAllocator> ValidHUDModesA;int ePowerArmorHUDVisibilityRule;bool bCanBeVisible;};
struct HUDModeEvent;
template<class T> class BSTEventSink {public:virtual ~BSTEventSink(){};};
template<class T> class BSTEventSource {public:void UnregisterSink(BSTEventSink<T>*);};
namespace BSTGlobalEvent {template<class T> class EventSource {unsigned char base[16];public:BSTEventSource<T> source;};}
extern BSTGlobalEvent::EventSource<HUDModeEvent>* BSTSingletonSDMBase_pinstanceS_HUDModeEvent;
template<class T> class BSTValueEventSource {unsigned char storage[40];public:virtual ~BSTValueEventSource();};
class HUDExplosivesDataModel:public BSTEventSink<HUDModeEvent> {
 BSTValueEventSource<ExplosiveIndicatorResultEvent> CurrentExplosiveIndicators;
 HUDModes ValidHUDModes;
public:virtual ~HUDExplosivesDataModel();
};
// src: PC_PDB_2019 0x140a30ae0
HUDExplosivesDataModel::~HUDExplosivesDataModel() {
 if(BSTSingletonSDMBase_pinstanceS_HUDModeEvent) BSTSingletonSDMBase_pinstanceS_HUDModeEvent->source.UnregisterSink(this);
}

}   // namespace ns_HUDExplosivesDataModel_dtor

// @f4 0x140a30ba0  game/interface/hud/HUDExplosivesDataModel.cpp:58
namespace ns_HUDExplosivesDataModel_UpdateHUDModel {
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
extern void BSTArrayBase_ctor(BSTArrayBase* array);
extern void BSTArrayBase_dtor(BSTArrayBase* array);
extern void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

struct HUDExplosiveIndicatorData;  // src: PC_PDB_2019 0x140a318f0

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    class const_iterator {
    public:
        explicit const_iterator(const T* item) : item(item) {}
        const T& operator*() const { return *item; }
        bool operator!=(const T* rhs) const { return item != rhs; }
        const_iterator& operator++() {
            ++item;
            return *this;
        }

    private:
        const T* item;
    };

    const_iterator begin() const {
        const T* first = 0;
        if (size) {
            first = static_cast<const T*>(data);
        }
        return const_iterator(first);
    }

    const T* end() const {
        if (!size) {
            return 0;
        }
        return static_cast<const T*>(data) + size;
    }

    template <class U, class OtherAllocator>
    bool CopyTo(BSTArray<U, OtherAllocator>& destination) const;
};

typedef BSTArray<HUDExplosiveIndicatorData> IndicatorArray;
extern void BSTArray_HUDExplosiveIndicatorData_BSTArrayHeapAllocator_ctor_HUDExplosivesDataModel(void* value, const IndicatorArray& data);


template <class T, class Predicate, class Allocator, class OtherAllocator>
bool CompareArrays(const BSTArray<T, Allocator>& lhs, const BSTArray<T, OtherAllocator>& rhs,
                   const Predicate& equal);

struct HUDModeEvent;

class HUDModeType;
struct HUDModes {
    BSTArray<HUDModeType> modes;
    uint32_t allowedModeFlags;
    bool visible;
};

class ExplosiveIndicatorResultEvent;

// src: PC_PDB_2019 0x140a34570
template <class T>
class BSTOptional {
public:
    bool HasValue() const { return hasValue; }

    bool SetValueIfDifferent(const T& source) {
        const bool hadValue = HasValue();
        const ArrayEqualFunctor<HUDExplosiveIndicatorData, HUDExplosiveIndicatorData> equal;
        const bool different = !Equals(source, hadValue, equal);
        if (different) {
            if (hadValue) {
                source.CopyTo(Value());
            } else {
                BSTArray_HUDExplosiveIndicatorData_BSTArrayHeapAllocator_ctor_HUDExplosivesDataModel(&valueStorage, source);
                hasValue = true;
            }
        }
        return different;
    }

private:
    bool Equals(const T& source, bool hadValue,
                const ArrayEqualFunctor<HUDExplosiveIndicatorData, HUDExplosiveIndicatorData>& equal) {
        return hadValue && CompareArrays(source, Value(), equal);
    }

    T& Value() { return *reinterpret_cast<T*>(&valueStorage); }

    typename std::aligned_storage<sizeof(T), __alignof(T)>::type valueStorage;
    bool hasValue;
};

template <class Event>
class BSTValueEventSource : public BSTEventSink<BSTValueRequestEvent<Event> > {
public:
    void BroadcastEvent();
    void ClearValue();

    bool HasValue() {
        BSSpinLock* lock = &valueLock;
        lock->Lock();
        bool hasValue = currentValue.HasValue();
        if (lock) {
            lock->Unlock();
        }
        return hasValue;
    }

    void SetValueIfDifferent(const IndicatorArray& value) {
        BSSpinLock* lock = &valueLock;
        lock->Lock();
        if (currentValue.SetValueIfDifferent(value)) {
            BroadcastEvent();
        }
        if (lock) {
            lock->Unlock();
        }
    }

private:
    BSTOptional<IndicatorArray> currentValue;
    BSSpinLock valueLock;
};

class HUDExplosivesDataModel : public BSTEventSink<HUDModeEvent> {
public:
    void UpdateHUDModel();

    BSTValueEventSource<ExplosiveIndicatorResultEvent> CurrentExplosiveIndicators;
    HUDModes ValidHUDModes;
};

class TESObjectCELL;
class TESBoundObject;
class ExtraDataList;
class BGSInventoryList;
class NiNode;

// src: reasoned from the reference interfaces and the aligned world position.
struct PlayerReference {
    void* formInterface;
    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    void* editorData;
    void* handleInterface;
    uint64_t handleRefCount;
    void* activeGraphSink;
    void* animationGraphSink;
    void* inventorySink;
    IAnimationGraphManagerHolder* graphHolder;
    IKeywordFormBase* keywordInterface;
    ActorValueOwner* actorValues;
    TESObjectCELL* parentCell;
    TESBoundObject* baseObject;
    ExtraDataList* extraData;
    BGSInventoryList* inventory;
    NiNode* root;
    NiAVObject* thirdPersonModel;
    NiAVObject* firstPersonModel;
    void* animationData;
    void* loadedData;
    void* movementData;
    void* currentProcess;
    NiAVObject* collisionRoot;
    float rotationX;
    float rotationY;
    float rotationZ;
    __m128 location;
};

extern PlayerReference* pPlayer_2;

template <class Interface>
class BSPointerHandleSmartPointer {
public:
    void* pointer;
};

class Projectile {
public:
    typedef BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile, HandleManager> >
        SmartPointer;

    struct Manager {
        static bool IsProjectileCellAttached(const SmartPointer& projectile);

        void* singletonInterface;
        BSTArray<SmartPointer> activeProjectiles;
        BSTArray<SmartPointer> pendingProjectiles;
        BSTArray<SmartPointer> inactiveProjectiles;
        BSSpinLock projectileLock;
    };
};

extern Projectile::Manager* BSTSingletonSDMBase_pinstanceS_Projectile;



struct LoadedReferenceEntry;
struct LoadedReferenceTable {
    unsigned int capacity;
    unsigned int freeEntries;
    unsigned int freeIndex;
    unsigned int entryCount;
    LoadedReferenceEntry* sentinel;
    LoadedReferenceEntry* entries;
    void* allocator;
};

struct LoadedReferenceMap {
    BSReadWriteLock lock;
    BSSpinLock updateLock;
    LoadedReferenceTable references;
};

// src: reasoned from the loaded reference maps indexed by form type.
struct BGSLoadedReferenceCollection {
    enum FormMapIndex { kExplosiveReferences = 12 };
    LoadedReferenceMap formMaps[kExplosiveReferences + 1];
};

extern BGSLoadedReferenceCollection* pLoadedReferenceCollection;
extern SettingT<GameSettingCollection> fExplosiveIndicatorRadiusBuffer;
extern SettingT<GameSettingCollection> fExplosiveIndicatorEvalRange;
extern SettingT<GameSettingCollection> fExplosiveIndicatorMinDamage;

// src: reasoned from the projectile and loaded-reference visitors.
struct ProjectileIndicatorVisitor {
    const __m128& playerLocation;
    const float& radiusBuffer;
    const float& playerTheta;
    IndicatorArray& data;
};

struct ReferenceIndicatorVisitor {
    const __m128& playerLocation;
    const float& evalRangeSquared;
    const float& radiusBuffer;
    const float& minDamage;
    const float& playerTheta;
    IndicatorArray& data;
};

struct ReferenceVisitorAdapter {
    ReferenceIndicatorVisitor& visitor;
};

// src: reasoned from the distance comparator passed to the sort routines.
struct IndicatorDistanceLess {
    unsigned char closureStorage;
};

extern unsigned int HUDExplosivesDataModel_lambda_e0dea8c4_operator_call(const ProjectileIndicatorVisitor* visitor,
                                  const Projectile::SmartPointer& projectile);
struct ProjectileCursor {
    const BSTArray<Projectile::SmartPointer>::const_iterator& cursor;

    const Projectile::SmartPointer& Get() const { return *cursor; }
};

extern void BSTScatterTableBase_ForEachImpl_lambda_261214bc(const LoadedReferenceTable* references, ReferenceVisitorAdapter& visitor);
extern unsigned int ArrayPartitionRecursive_HUDExplosiveIndicatorData(IndicatorArray& data, const IndicatorDistanceLess& less,
                                  unsigned int first, unsigned int last);
extern void ArrayQuickSortRecursive_HUDExplosiveIndicatorData(IndicatorArray& data, const IndicatorDistanceLess& less,
                         unsigned int first, unsigned int last);

// src: PC_PDB_2019 0x140a30ba0
void HUDExplosivesDataModel::UpdateHUDModel() {
    if (ValidHUDModes.visible) {
        IndicatorArray data;
        BSTArrayHeapAllocator_ctor(&data);
        BSTArrayBase_ctor(&data);
        float playerTheta = pPlayer_2->rotationZ;
        __m128 playerLocation = pPlayer_2->location;
        float radiusBuffer = fExplosiveIndicatorRadiusBuffer.uValue.f;
        float minDamage = fExplosiveIndicatorMinDamage.uValue.f;
        {
            ProjectileIndicatorVisitor visitor = {playerLocation, radiusBuffer, playerTheta, data};
            Projectile::Manager* manager = BSTSingletonSDMBase_pinstanceS_Projectile;
            const BSTArray<Projectile::SmartPointer>& projectiles = manager->activeProjectiles;
            BSAutoLock<BSSpinLock> lock(manager->projectileLock);
            auto cursor = projectiles.begin();
            const ProjectileCursor current = {cursor};
            const auto end = projectiles.end();
            while (cursor != end) {
                if (Projectile::Manager::IsProjectileCellAttached(current.Get()) &&
                    HUDExplosivesDataModel_lambda_e0dea8c4_operator_call(&visitor, current.Get()) != 1) {
                    break;
                }
                ++cursor;
            }
        }
        float evalRangeSquared = fExplosiveIndicatorEvalRange.uValue.f * fExplosiveIndicatorEvalRange.uValue.f;
        {
            ReferenceIndicatorVisitor visitor = {playerLocation, evalRangeSquared, radiusBuffer,
                                                 minDamage, playerTheta, data};
            LoadedReferenceMap& explosives = pLoadedReferenceCollection->formMaps[BGSLoadedReferenceCollection::kExplosiveReferences];
            BSReadWriteLock* lock = &explosives.lock;
            lock->LockForRead();
            ReferenceVisitorAdapter adapter = {visitor};
            BSTScatterTableBase_ForEachImpl_lambda_261214bc(&explosives.references, adapter);
            if (lock) {
                lock->UnlockRead();
            }
        }

        const IndicatorDistanceLess less = {};
        if (data.size > 1) {
            const unsigned int last = data.size - 1;
            if (last != 0) {
                const unsigned int pivot = ArrayPartitionRecursive_HUDExplosiveIndicatorData(data, less, 0, last);
                if (pivot > 0) {
                    ArrayQuickSortRecursive_HUDExplosiveIndicatorData(data, less, 0, pivot - 1);
                }
                if (pivot < data.size - 1) {
                    ArrayQuickSortRecursive_HUDExplosiveIndicatorData(data, less, pivot + 1, last);
                }
            }
        }

        CurrentExplosiveIndicators.SetValueIfDifferent(data);
        if (data.data) {
            data.Deallocate();
            data.size = 0;
        }
        BSTArrayBase_dtor(&data);
        BSTArrayHeapAllocator_dtor(&data);
    } else if (CurrentExplosiveIndicators.HasValue()) {
        CurrentExplosiveIndicators.ClearValue();
    }
}
}   // namespace ns_HUDExplosivesDataModel_UpdateHUDModel

// @f4 0x140a315c0  shared/tesforms/world/BGSLoadedReferenceCollection.h:59
namespace ns_HUDExplosivesDataModel_lambda_261214bc_operator_call {
// addr: 0x14070dfe0
// src: reasoned; PC_PDB_2019 0x14070dfe0 (lambda operator() in BGSProcedureUseMagic, params __formal, ahRef, local spref)

struct NiRefObject {
    virtual void V00();
    virtual void DeleteThis();
    long m_uiRefCount;
};

struct LocalTESObjectREFR {
    char pad00[0x20];
    NiRefObject handleRef;
};

template <class T>
struct NiPointer {
    T* m_pObject;

    ~NiPointer() throw() {
        if (m_pObject) {
            NiRefObject* ref = &m_pObject->handleRef;
            if ((_InterlockedDecrement(&ref->m_uiRefCount) & 0x3ff) == 0) {
                ref->DeleteThis();
            }
        }
    }
};

struct Closure {
    void* pOwner;
};

bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(const uint32_t& ahRef, LocalTESObjectREFR*& aspOut);
int HUDExplosivesDataModel_lambda_28899d4a_operator_call(void* apOwner, LocalTESObjectREFR* apRef);

int HUDExplosivesDataModel_lambda_261214bc_operator_call(Closure* apThis, int, const uint32_t& ahRef) {
    LocalTESObjectREFR* raw = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(ahRef, raw);
    NiPointer<LocalTESObjectREFR> spref;
    spref.m_pObject = raw;
    if (spref.m_pObject) {
        return HUDExplosivesDataModel_lambda_28899d4a_operator_call(apThis->pOwner, spref.m_pObject);
    }
    return BSContainer::Continue;
}
}   // namespace ns_HUDExplosivesDataModel_lambda_261214bc_operator_call

// @f4 0x140a31ee0  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_261214bc {
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    enum
    {
        INDEX_MASK = (1u << IndexBits) - 1,
        AGE_MASK = ((1u << AgeBits) - 1) << IndexBits,
        IN_USE_BIT = 1u << (IndexBits + AgeBits)
    };

    BSUntypedPointerHandle() : uiHandle(0) {}
    uint32_t uiHandle;  // name is a guess
};

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H {};


// Struct name is a guess: one slot of the handle table.
struct HandleEntry
{
    uint32_t uiBits;             // +0x00 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;  // +0x08
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];  // the handle table of HandleManager

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Inline in the engine header; the game keeps an out-of-line copy of it per type.
    static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& aspObject)
    {
        typedef BSUntypedPointerHandle<21, 5> Handle;
        uint32_t uiHandle = ahHandle.uiHandle;
        if (uiHandle)
        {
            uint32_t uiIndex = uiHandle & Handle::INDEX_MASK;
            uint32_t uiAge = uiHandle & Handle::AGE_MASK;
            HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            aspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.uiBits & Handle::IN_USE_BIT) || (rEntry.uiBits & Handle::AGE_MASK) != uiAge
                || (static_cast<uint32_t>(aspObject->m_uiRefCount) >> 11) != uiIndex)
            {
                ahHandle.uiHandle = 0;
                aspObject = 0;
            }
        }
        else
        {
            aspObject = 0;
        }
        return aspObject != 0;
    }
};

namespace BSContainer
{
    enum ForEachResult { kStop, kContinue };
}

// Name is a guess: the inner lambda's closure type; HUDExplosivesDataModel_lambda_28899d4a_operator_call is its operator().
class ExplosiveVisitor;
BSContainer::ForEachResult HUDExplosivesDataModel_lambda_28899d4a_operator_call(const ExplosiveVisitor&, TESObjectREFR*);

// Name is ours: the original is the anonymous <lambda_261214bc07aec0dd83c3c702702184c0>.
struct VisitExplosiveHandle
{
    const ExplosiveVisitor& visitor;
    BSContainer::ForEachResult operator()(unsigned int, BSPointerHandle<TESObjectREFR> handle) const
    {
        NiPointer<TESObjectREFR> ref;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(handle, ref);
        return ref ? HUDExplosivesDataModel_lambda_28899d4a_operator_call(visitor, ref) : BSContainer::kContinue;
    }
};

template <class K, class V> struct BSTScatterTableDefaultKVStorage
{
    K key;
    V value;
};
template <class K, class V, template <class, class> class S>
struct BSTScatterTableEntry : S<K,V> { BSTScatterTableEntry* pNext; };
template <class K> struct BSTScatterTableDefaultHashPolicy {};
template <class K, class V, template <class, class> class S, class Hash, class Alloc, unsigned N>
struct BSTScatterTableTraits
{
    typedef BSTScatterTableEntry<K,V,S> entry_type;
    typedef Hash hash_policy_type;
    typedef Alloc allocator_type;
};
template <class Traits>
class BSTScatterTableKernel : public Traits, public Traits::hash_policy_type
{
public:
    unsigned uiSize;
    unsigned uiFree;
    unsigned uiLastFree;
    typename Traits::entry_type* pTerminator;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::allocator_type
{
public:
    typedef typename Traits::entry_type Entry;
    Entry* pTable;

    struct Iterator
    {
        const Entry* current;
        const Entry* limit;

        bool IsFree() const
        {
            return current < limit ? current->pNext == 0 : false;
        }

        void operator++()
        {
            do { ++current; } while (IsFree());
        }

        Iterator(const BSTScatterTableBase& table) : current(0), limit(0)
        {
            if (table.pTable)
            {
                limit = table.pTable + table.uiSize;
                current = table.pTable;
                while (IsFree())
                    ++current;
            }
        }
    };

    // src: PC_PDB_2019 0x140a31ee0
    template <class F> void ForEachImpl(const F& aFunctor) const
    {
        Iterator it(*this);
        const Entry* end = pTable ? pTable + this->uiSize : 0;
        BSContainer::ForEachResult result = BSContainer::kContinue;
        for (; it.current != end && result == BSContainer::kContinue; ++it)
            result = aFunctor(it.current->key, it.current->value);
    }

};

typedef BSPointerHandle<TESObjectREFR> RefHandle;
typedef BSTScatterTableEntry<unsigned, RefHandle, BSTScatterTableDefaultKVStorage> RefEntry;
typedef BSTScatterTableTraits<unsigned, RefHandle, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<unsigned>, BSTScatterTableHeapAllocator<RefEntry>, 8> RefTraits;

template void BSTScatterTableBase<RefTraits>::ForEachImpl(const VisitExplosiveHandle&) const;
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_261214bc

// @f4 0x140a32980  bscore/BSTGlobalEvent.h:112
namespace ns_BSTGlobalEvent_EventSource_ctor_ExplosiveIndicatorResultEvent {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(void* manager, void* source);

namespace BSTGlobalEvent {
    struct KillSDMEvent;
    template <class T> class EventSource;
}
class ExplosiveIndicatorResultEvent;


struct EventSourceSingleton {
    EventSourceSingleton();

    uint8_t unk08;
};

extern BSTGlobalEvent::EventSource<BSTValueRequestEvent<ExplosiveIndicatorResultEvent> >* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ExplosiveIndicatorResultEvent;

struct EventSinkArray {
    EventSinkArray() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct EventSourceLock {
    EventSourceLock() {
        lock.owningThread = 0;
        lock.lockCount = 0;
    }

    volatile BSSpinLock lock;
};

template <class Event>
struct BSTEventSource {
    BSTEventSource() : notifying(false) {}

    EventSourceLock lock;
    EventSinkArray sinks;
    EventSinkArray pendingRegisters;
    EventSinkArray pendingUnregisters;
    bool notifying;
};

namespace BSTGlobalEvent {
    template <>
    class EventSource<BSTValueRequestEvent<ExplosiveIndicatorResultEvent> > : public EventSourceSingleton, public BSTEventSink<KillSDMEvent>, public BSTEventSource<BSTValueRequestEvent<ExplosiveIndicatorResultEvent> > {
    public:
        EventSource(void* manager);
        virtual ~EventSource();
    };
}

inline EventSourceSingleton::EventSourceSingleton() {
    BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ExplosiveIndicatorResultEvent = static_cast<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ExplosiveIndicatorResultEvent> >*>(this);
}

// src: RTTI (vtable)
BSTGlobalEvent::EventSource<BSTValueRequestEvent<ExplosiveIndicatorResultEvent> >::EventSource(void* manager) {
    BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(manager, this);
}
}   // namespace ns_BSTGlobalEvent_EventSource_ctor_ExplosiveIndicatorResultEvent

// @f4 0x140a32a30  bscore/BSTGlobalEvent.h:112
namespace ns_BSTGlobalEvent_EventSource_ExplosiveIndicatorResultEvent_ctor {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(void* manager, void* source);

namespace BSTGlobalEvent {
    struct KillSDMEvent;
    template <class T> class EventSource;
}
class ExplosiveIndicatorResultEvent;


struct EventSourceSingleton {
    EventSourceSingleton();

    uint8_t unk08;
};

extern BSTGlobalEvent::EventSource<ExplosiveIndicatorResultEvent>* BSTSingletonSDMBase_pinstanceS_EventSource_ExplosiveIndicatorResultEvent;

struct EventSinkArray {
    EventSinkArray() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct EventSourceLock {
    EventSourceLock() {
        lock.owningThread = 0;
        lock.lockCount = 0;
    }

    volatile BSSpinLock lock;
};

template <class Event>
struct BSTEventSource {
    BSTEventSource() : notifying(false) {}

    EventSourceLock lock;
    EventSinkArray sinks;
    EventSinkArray pendingRegisters;
    EventSinkArray pendingUnregisters;
    bool notifying;
};

namespace BSTGlobalEvent {
    template <>
    class EventSource<ExplosiveIndicatorResultEvent> : public EventSourceSingleton, public BSTEventSink<KillSDMEvent>, public BSTEventSource<ExplosiveIndicatorResultEvent> {
    public:
        EventSource(void* manager);
        virtual ~EventSource();
    };
}

inline EventSourceSingleton::EventSourceSingleton() {
    BSTSingletonSDMBase_pinstanceS_EventSource_ExplosiveIndicatorResultEvent = static_cast<BSTGlobalEvent::EventSource<ExplosiveIndicatorResultEvent>*>(this);
}

// src: RTTI (vtable)
BSTGlobalEvent::EventSource<ExplosiveIndicatorResultEvent>::EventSource(void* manager) {
    BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(manager, this);
}
}   // namespace ns_BSTGlobalEvent_EventSource_ExplosiveIndicatorResultEvent_ctor

// @f4 0x140a32eb0  bscore/BSTValueEvent.h:343
namespace ns_BSTValueEventSource_ExplosiveIndicatorResultEvent_dtor {
// BSSpinLock::Lock  // src: modding community (Buffout 4 PDB)
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);



// src: modding community (Buffout 4 PDB)
class ExplosiveIndicatorResultEvent;

// The value type an event carries.  src: modding community (Buffout 4 PDB)
template <class Event>
struct BSTValueEventValue;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// The indicators to show: an array of plain items.  src: modding community (Buffout 4 PDB, name); layout src:
// reasoned (a BSTArray whose items need no destructor)
struct HUDExplosiveIndicatorDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    ~HUDExplosiveIndicatorDataArray()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
        BSTArrayHeapAllocator_dtor(this);
    }
};

template <>
struct BSTValueEventValue<ExplosiveIndicatorResultEvent> {
    typedef HUDExplosiveIndicatorDataArray Type;
};


// What a sink tells the source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    kContinue = 0,
    kStop = 1
};

template <class Event>
class BSTEventSink;

template <class Event>
class BSTEventSource {
public:
    // BSTEventSource<BSTValueRequestEvent<ExplosiveIndicatorResultEvent>>::UnregisterSink  // src: modding community (Buffout 4 PDB)
    void UnregisterSink(BSTEventSink<Event>* sink);
};

namespace BSTGlobalEvent {
// A global event source: an event source that goes away with the data model.  src: modding community (Buffout 4 PDB)
template <class Event>
class EventSource {
public:
    uint8_t pad00[0x10];
    BSTEventSource<Event> source;  // src: reasoned (+0x10)
};
}

// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(const Event& event, BSTEventSource<Event>* source) = 0;
};


// Keeps the latest value of an event and sends it to whoever asks.  src: RTTI
template <class Event>
class BSTValueEventSource : public BSTEventSink<BSTValueRequestEvent<Event> > {
public:
    typedef typename BSTValueEventValue<Event>::Type ValueType;

    BSEventNotifyControl ProcessEvent(const BSTValueRequestEvent<Event>& event, BSTEventSource<BSTValueRequestEvent<Event> >* source);
    ~BSTValueEventSource();
    // BSTValueEventSource<ExplosiveIndicatorResultEvent>::ClearValue  // src: modding community (Buffout 4 PDB)
    void ClearValue();
    // BSTValueEventSource<ExplosiveIndicatorResultEvent>::BroadcastEvent  // src: modding community (Buffout 4 PDB)
    void BSTValueEventSource_ExplosiveIndicatorResultEvent_BroadcastEvent();

    BSTOptional<ValueType> optionalValue;
    BSSpinLock dataLock;
};

// The global source of value requests for ExplosiveIndicatorResultEvent, when it exists.  src: reasoned
extern BSTGlobalEvent::EventSource<BSTValueRequestEvent<ExplosiveIndicatorResultEvent> >* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ExplosiveIndicatorResultEvent;

// Stops answering requests and announces that the value is gone.  src: modding community (Buffout 4 PDB)
template <>
BSTValueEventSource<ExplosiveIndicatorResultEvent>::~BSTValueEventSource()
{
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ExplosiveIndicatorResultEvent) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ExplosiveIndicatorResultEvent->source.UnregisterSink(this);
    }
    ClearValue();
}
}   // namespace ns_BSTValueEventSource_ExplosiveIndicatorResultEvent_dtor

// @f4 0x140a33860  bscore/BSTValueEvent.h:392
namespace ns_BSTValueEventSource_ExplosiveIndicatorResultEvent_ClearValue {
// BSSpinLock::Lock  // src: modding community (Buffout 4 PDB)
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// Holds a spin lock for its lifetime.  src: modding community (CommonLibF4)
struct BSAutoLock {
    explicit BSAutoLock(BSSpinLock& spinLock) : lock(&spinLock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoLock()
    {
        if (lock) {
            lock->Unlock();
        }
    }

    BSSpinLock* lock;
};

// A value that may be absent.  src: modding community (Buffout 4 PDB)
template <class T>
struct BSTOptional {
    BSTOptional() : hasValue(false) {}
    ~BSTOptional()
    {
        if (hasValue) {
            GetValue().~T();
        }
    }

    bool operator==(const T& other) const { return HasValue() && GetValue() == other; }
    bool HasValue() const { return hasValue; }

    BSTOptional& operator=(T& other)
    {
        if (HasValue()) {
            GetValue() = other;
        } else {
            new (storage) T(other);
            hasValue = true;
        }
        return *this;
    }

    // Destroys the value, if any.  src: modding community (CommonLibF4)
    void Reset()
    {
        if (hasValue) {
            GetValue().~T();
            hasValue = false;
        }
    }

    T& GetValue() { return *reinterpret_cast<T*>(storage); }
    const T& GetValue() const { return *storage; }

    // The value's storage (a T only while hasValue is set).  src: reasoned
    union {
        uint8_t storage[sizeof(T)];
        void* alignment;
    };
    bool hasValue;
};

// src: modding community (Buffout 4 PDB)
class ExplosiveIndicatorResultEvent;

// The value type an event carries.  src: modding community (Buffout 4 PDB)
template <class Event>
struct BSTValueEventValue;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// The indicators to show: an array of plain items.  src: modding community (Buffout 4 PDB, name); layout src:
// reasoned (a BSTArray whose items need no destructor)
struct HUDExplosiveIndicatorDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    ~HUDExplosiveIndicatorDataArray()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
        BSTArrayHeapAllocator_dtor(this);
    }
};

template <>
struct BSTValueEventValue<ExplosiveIndicatorResultEvent> {
    typedef HUDExplosiveIndicatorDataArray Type;
};


// What a sink tells the source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    kContinue = 0,
    kStop = 1
};




// Keeps the latest value of an event and sends it to whoever asks.  src: RTTI
template <class Event>
class BSTValueEventSource : public BSTEventSink<BSTValueRequestEvent<Event> > {
public:
    typedef typename BSTValueEventValue<Event>::Type ValueType;

    BSEventNotifyControl ProcessEvent(const BSTValueRequestEvent<Event>& event, BSTEventSource<BSTValueRequestEvent<Event> >* source);
    void ClearValue();
    // BSTValueEventSource<ExplosiveIndicatorResultEvent>::BroadcastEvent  // src: modding community (Buffout 4 PDB)
    void BroadcastEvent();

    BSTOptional<ValueType> optionalValue;
    BSSpinLock dataLock;
};

// Drops the held value and announces that there is none.  src: modding community (Buffout 4 PDB)
template <>
void BSTValueEventSource<ExplosiveIndicatorResultEvent>::ClearValue()
{
    BSAutoLock locker(dataLock);
    optionalValue.Reset();
    BroadcastEvent();
}
}   // namespace ns_BSTValueEventSource_ExplosiveIndicatorResultEvent_ClearValue

// @f4 0x140a33ea0  bscore/BSTValueEvent.h:437
namespace ns_BSTValueEventSource_ExplosiveIndicatorResultEvent_ProcessEvent {
// src: PC_PDB_2019 0x140a33ea0

class ExplosiveIndicatorResultEvent;


// The array base and its allocator are in the shared header; the template itself is not,
// so its destructor is written here. The constructors and the base's destructor are out of line.
void BSTArrayBase_dtor(void* arrayBase);
void BSTArrayHeapAllocator_dtor(void* arrayAllocator);

template <class T, class Alloc>
class BSTArray : public Alloc, public BSTArrayBase
{
public:
    ~BSTArray()
    {
        if (data)
        {
            T* pItem = static_cast<T*>(data);
            uint32_t count = size;
            for (uint32_t i = 0; i < count; ++i)
                pItem[i].~T();
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(static_cast<BSTArrayBase*>(this));
        BSTArrayHeapAllocator_dtor(static_cast<Alloc*>(this));
    }
};

// The indicator data a value source caches: one heap array of explosive entries. The PDB does
// not name this class, and its copy constructor is out of line at 0x140a32570.
class Unknown
{
public:
    Unknown() {}
    Unknown(const Unknown& arOther);      // 0x140a32570

    BSTArray<HUDExplosiveIndicatorData, BSTArrayHeapAllocator> ActiveExplosivesA;    // 0x00
};

// A value that is built in place and destroyed only while it is present.
template <class T>
class BSTOptional
{
public:
    BSTOptional() : hasValue(false) {}
    ~BSTOptional()
    {
        if (hasValue)
        {
            GetValue().~T();
            hasValue = false;
        }
    }

    const T& GetValue() const { return *reinterpret_cast<const T*>(Storage); }

    __declspec(align(8)) unsigned char Storage[sizeof(T)];    // 0x00
    bool hasValue;                                            // sizeof(T)
};

// The value a sink receives: built in place, destroyed only while it is valid.
template <class T>
class BSTValueEvent
{
public:
    BSTValueEvent() : bIsValueValid(false) {}

    explicit BSTValueEvent(const T& arValue) : bIsValueValid(false)
    {
        new (Storage) T(arValue);
        bIsValueValid = true;
    }

    ~BSTValueEvent()
    {
        if (bIsValueValid)
            reinterpret_cast<T*>(Storage)->~T();
    }

    __declspec(align(8)) unsigned char Storage[sizeof(T)];    // 0x00
    bool bIsValueValid;                                      // sizeof(T)
};

enum BSEventNotifyControl { kContinue = 0, kStop = 1 };



// The sink a value is handed to.
template <class T>
class BSTValueEventSink : public BSTEventSink<T>
{
public:
    virtual BSEventNotifyControl ProcessEvent(const BSTValueEvent<T>& arEvent, BSTEventSource<BSTValueEvent<T>>* apSource);
};

// The request a sink makes of a value source: which sink wants the cached value.
template <class T>
class BSTValueRequestEvent
{
public:
    BSTValueEventSink<Unknown>& rValueEventSink;   // 0x00
};

// The source half of a value broadcast: caches the last value and hands it to the requester.
template <class T>
class BSTValueEventSource : public BSTEventSink<BSTValueRequestEvent<T>>
{
private:
    virtual BSEventNotifyControl ProcessEvent(const BSTValueRequestEvent<T>& arEvent, BSTEventSource<BSTValueRequestEvent<T>>* apSource);

public:
    BSTOptional<Unknown> OptionalValue;    // 0x08
    BSSpinLock                    DataLock;         // 0x28
};

BSEventNotifyControl BSTValueEventSource<ExplosiveIndicatorResultEvent>::ProcessEvent(
    const BSTValueRequestEvent<ExplosiveIndicatorResultEvent>& arEvent,
    BSTEventSource<BSTValueRequestEvent<ExplosiveIndicatorResultEvent>>* apSource)
{
    BSAutoLock<BSSpinLock> lock(DataLock);
    BSTValueEventSink<Unknown>& sink = arEvent.rValueEventSink;

    if (OptionalValue.hasValue)
    {
        BSTValueEvent<Unknown> value(OptionalValue.GetValue());
        sink.ProcessEvent(value, 0);
    }
    else
    {
        BSTValueEvent<Unknown> value;
        sink.ProcessEvent(value, 0);
    }

    return kContinue;
}

// The one instantiation this unit needs.
template class BSTValueEventSource<ExplosiveIndicatorResultEvent>;
}   // namespace ns_BSTValueEventSource_ExplosiveIndicatorResultEvent_ProcessEvent

// @f4 0x140a34570  bscore/BSTOptional.h:275
namespace ns_BSTOptional_HUDExplosiveIndicatorDataArray_SetValueIfDifferent {
// HUDExplosivesDataModel.cpp: BSTOptional<T>::SetValueIfDifferent for the HUD's explosive-indicator array.

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    BSTArray(const BSTArray& arRhs);

    const T& operator[](uint32_t i) const { return static_cast<const T*>(this->data)[i]; }

    BSTArray& operator=(const BSTArray& arRhs)
    {
        arRhs.CopyTo(*this);
        return *this;
    }

    template <class T2, class Allocator2>
    bool CopyTo(BSTArray<T2, Allocator2>& arDest) const;
};


// The header template's body (out of line in the game, 0x140a318f0). Its body being visible in the unit is what gives
// SetValueIfDifferent the game's register choice (this in rdi, the result in bl).
template <class T, class Functor, class Allocator1, class Allocator2>
bool CompareArrays(const BSTArray<T, Allocator1>& arLeft, const BSTArray<T, Allocator2>& arRight, const Functor& arFunctor)
{
    uint32_t uiSize = arLeft.size;
    if (arRight.size != uiSize)
        return false;
    bool bEqual = true;
    for (uint32_t i = 0; i < uiSize && bEqual; ++i)
        bEqual = arFunctor(arLeft[i], arRight[i]);
    return bEqual;
}

enum ExplosiveIndicatorType
{
};

struct HUDExplosiveIndicatorData
{
    bool operator==(const HUDExplosiveIndicatorData& arRhs) const
    {
        return eType == arRhs.eType && fX == arRhs.fX && fY == arRhs.fY;
    }

    ExplosiveIndicatorType eType;   // 00
    float                  fX;      // 04
    float                  fY;      // 08
};

class HUDExplosiveIndicatorDataArray
{
public:
    bool operator==(const HUDExplosiveIndicatorDataArray& arRhs) const
    {
        return CompareArrays(ActiveExplosivesA, arRhs.ActiveExplosivesA, ArrayEqualFunctor<HUDExplosiveIndicatorData, HUDExplosiveIndicatorData>());
    }

    BSTArray<HUDExplosiveIndicatorData, BSTArrayHeapAllocator> ActiveExplosivesA;   // 00
};

template <class T>
class BSTOptional
{
public:
    bool HasValue() const { return hasValue; }
    T& QValue() { return *reinterpret_cast<T*>(&AlignedBuffer); }
    const T& QValue() const { return *reinterpret_cast<const T*>(&AlignedBuffer); }

    void SetValue(const T& arValue)
    {
        if (hasValue)
        {
            QValue() = arValue;
        }
        else
        {
            new (&AlignedBuffer) T(arValue);
            hasValue = true;
        }
    }

    bool operator==(const T& arValue) const { return hasValue && arValue == QValue(); }

    bool SetValueIfDifferent(const T& arValue);

    std::_Align_type<double, sizeof(T)> AlignedBuffer;   // 00
    bool                                 hasValue;        // 18
};

// src: PC_PDB_2019 0x140a34570
template <>
bool BSTOptional<HUDExplosiveIndicatorDataArray>::SetValueIfDifferent(const HUDExplosiveIndicatorDataArray& arValue)
{
    bool bDifferent = !(*this == arValue);
    if (bDifferent)
        SetValue(arValue);
    return bDifferent;
}
}   // namespace ns_BSTOptional_HUDExplosiveIndicatorDataArray_SetValueIfDifferent

// @f4 0x142a7a0a0  game/interface/hud/HUDExplosivesDataModel.cpp:35
namespace ns_init_fExplosiveIndicatorEvalRange {
// src: PC_PDB_2019 0x142a7a0a0: fExplosiveIndicatorEvalRange. One definition, two functions: its dynamic initializer 0x142a7a0a0 and its atexit
// destructor 0x142bc8b50.
SettingT<GameSettingCollection> fExplosiveIndicatorEvalRange("fExplosiveIndicatorEvalRange", 1024.0f);
}   // namespace ns_init_fExplosiveIndicatorEvalRange

// @f4 0x142bc8b50
// src: PC_PDB_2019 0x142a7a0a0: fExplosiveIndicatorEvalRange. One definition, two functions: its dynamic initializer 0x142a7a0a0 and its atexit
// destructor 0x142bc8b50.
SettingT<GameSettingCollection> fExplosiveIndicatorEvalRange("fExplosiveIndicatorEvalRange", 1024.0f);

// @f4 0x142bc8b90
namespace ns_atexit_fExplosiveIndicatorMinDamage {
// src: PC_PDB_2019 0x142a7a110: fExplosiveIndicatorMinDamage. One definition, two functions: its dynamic initializer 0x142a7a110 and its atexit
// destructor 0x142bc8b90.
SettingT<GameSettingCollection> fExplosiveIndicatorMinDamage("fExplosiveIndicatorMinDamage", 0.0001f);
}   // namespace ns_atexit_fExplosiveIndicatorMinDamage

// @f4 0x142bc8bd0
// src: PC_PDB_2019 0x142a7a180: fExplosiveIndicatorMinTime. One definition, two functions: its dynamic initializer 0x142a7a180 and its atexit
// destructor 0x142bc8bd0.
SettingT<GameSettingCollection> fExplosiveIndicatorMinTime("fExplosiveIndicatorMinTime", 3.0f);

// @f4 0x142bc8c10
namespace ns_atexit_fExplosiveIndicatorRadiusBuffer {
// src: PC_PDB_2019 0x142a7a1f0: fExplosiveIndicatorRadiusBuffer. One definition, two functions: its dynamic initializer 0x142a7a1f0 and its atexit
// destructor 0x142bc8c10.
SettingT<GameSettingCollection> fExplosiveIndicatorRadiusBuffer("fExplosiveIndicatorRadiusBuffer", 512.0f);
}   // namespace ns_atexit_fExplosiveIndicatorRadiusBuffer
