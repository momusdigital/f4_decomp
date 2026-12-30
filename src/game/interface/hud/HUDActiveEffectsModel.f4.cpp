// Functions of game/interface/hud/HUDActiveEffectsModel in the original source (src: PDB 1.10.155).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "BSSpinLock.h"
#include "BSTSmartPointer_ActiveEffect_BSTSmartPointerIntrusiveRefCount.h"
#include <string.h>
#include <intrin.h>
#include "MemoryManager.h"
#include "BSTEventSink.h"
#include "TESForm.h"
#include <new>
#include "shared/BSTIteratorBase.h"
#include "BSIntrusiveRefCounted.h"
#include "shared/BSTArrayConstIterator.h"
#include "shared/BSTArrayIterator.h"
#include "shared/BSTSmallArrayHeapAllocatorCore.h"
#include "BSTEventSource.h"
#include "shared/ArrayEqualFunctor.h"
#include "types/PlayerActiveEffectData.h"
#include "types/ActiveEffect.h"
#include "TESObjectREFR.h"
#include "NiPointer.h"
#include "enums/BSContainer.h"
#include "enums/BSEventNotifyControl.h"

// @f4 0x140a0a030  game/interface/hud/HUDActiveEffectsModel.cpp:265
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_PlayerActiveEffectIcons_GetIconArray {
#define BSTARRAY_SPECIAL_MEMBERS

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    uint32_t Add(const T& arItem)
    {
        uint32_t uiIndex = AddUninitialized(BSTArrayAllocatorFunctor<Allocator>(this), Allocator::capacity, sizeof(T));
        if (uiIndex != 0xFFFFFFFF)
        {
            T* pItem = static_cast<T*>(Allocator::data) + uiIndex;
            if (pItem)
                *pItem = arItem;
        }
        return uiIndex;
    }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};

struct ActiveEffectIcon
{
    uint32_t uiIcon;     // the icon's bit index
    uint32_t eSource;    // which of the four icon sets holds it
};

class PlayerActiveEffectIcons
{
public:
    void GetIconArray(BSScrapArray<ActiveEffectIcon>& arIcons) const;

    uint64_t uiIconFlags[4];
};

// src: PC_PDB_2019 0x140a0a030
void PlayerActiveEffectIcons::GetIconArray(BSScrapArray<ActiveEffectIcon>& arOutArray) const
{
    uint64_t uiAll = 0;
    for (uint32_t i = 0; i < 4; ++i)
        uiAll |= uiIconFlags[i];
    ActiveEffectIcon newIcon;
    for (uint32_t i = 0; i < 64; ++i)
    {
        uint64_t uiBit = 1ull << i;
        if (uiAll & uiBit)
        {
            newIcon.uiIcon = i;
            for (uint32_t j = 0; j < 4; ++j)
            {
                if (uiIconFlags[j] & uiBit)
                    newIcon.eSource = j;
            }
            arOutArray.Add(newIcon);
        }
    }
}
}   // namespace ns_PlayerActiveEffectIcons_GetIconArray
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x140a0a2c0  game/interface/hud/HUDActiveEffectsModel.cpp:328
namespace ns_HUDActiveEffectsModel_UpdateHUDModel {
struct EffectArray;
struct EffectIterator
{
    PlayerActiveEffectData* current;
    EffectIterator(EffectArray& entries, size_t index);
    explicit EffectIterator(PlayerActiveEffectData* p) : current(p) {}
    EffectIterator(const EffectIterator& other) : current(other.current) {}
    ~EffectIterator() {}
    EffectIterator& operator=(const EffectIterator& other)
    {
        if (this != &other)
            current = other.current;
        return *this;
    }
    bool operator!=(const EffectIterator& other) const { return current != other.current; }
};
struct EffectArray
{
    unsigned storageFlags;
    union {
        PlayerActiveEffectData local[64];
        PlayerActiveEffectData* remote;
    };
    unsigned size;
    unsigned count() const { return size; }
    bool empty() const { return count() == 0; }
    EffectIterator begin() { return EffectIterator(empty() ? 0 : data()); }
    EffectIterator end() { return EffectIterator(*this, count()); }
    __forceinline PlayerActiveEffectData* data() { return storageFlags & 0x80000000u ? local : remote; }
};
inline EffectIterator::EffectIterator(EffectArray& entries, size_t index)
{
    current = entries.empty() ? 0 : entries.data() + index;
}
struct EffectsSummary
{
    unsigned long long masks[4];
    EffectsSummary() { memset(masks, 0, sizeof(masks)); }
};
struct PublishedEffects
{
    EffectsSummary value;
    bool present;
    __forceinline void operator=(const EffectsSummary& summary)
    {
        if (present)
        {
            if (&value != &summary)
                memcpy_s(&value, sizeof(summary), &summary, sizeof(summary));
        }
        else
        {
            memcpy_s(&value, sizeof(summary), &summary, sizeof(summary));
            present = true;
        }
    }
    __forceinline bool operator==(const EffectsSummary& other) const
    {
        return present && memcmp(&value, &other, sizeof(value)) == 0;
    }
};
extern void BSTValueEventSource_PlayerActiveEffectIconsEvent_BroadcastEvent(void* self);
struct EffectIconSource
{
    void* vtable;
    PublishedEffects snapshot;
    BSSpinLock DataLock;
    __forceinline void SetValue(const EffectsSummary& summary)
    {
        BSAutoLock<BSSpinLock> publish(DataLock);
        const bool changed = !(snapshot == summary);
        // Q14: The change test uses the low byte of the comparison result.
        if (changed & changed)
        {
            snapshot = summary;
            BSTValueEventSource_PlayerActiveEffectIconsEvent_BroadcastEvent(this);
        }
    }
};
struct HUDActiveEffectsModel
{
    void* changedEventSink;
    void* endLoadEventSink;
    EffectArray PlayerActiveEffectsA;
    BSSpinLock PlayerActiveEffectsLock;
    EffectIconSource CurrentActiveEffectIcons;
    void UpdateHUDModel();
};
struct EffectsVisitor
{
    EffectsSummary* result;
    HUDActiveEffectsModel** model;
    HUDActiveEffectsModel* owner;
};
extern unsigned HUDActiveEffectsModel_lambda_f09adf5e_operator_call(const EffectsVisitor* visitor, PlayerActiveEffectData* effect, bool* erase);
extern void BSTArray_RemoveFast_PlayerActiveEffectData(EffectArray* self, unsigned aiIndex, unsigned aiHowMany);
void HUDActiveEffectsModel::UpdateHUDModel()
{
    BSAutoLock<BSSpinLock> update(PlayerActiveEffectsLock);
    EffectsSummary nextIcons;
    HUDActiveEffectsModel* logPlayerActiveEffects = this;
    EffectsVisitor calculateIconIDAndRemoveInactive = {&nextIcons, &logPlayerActiveEffects, this};
    EffectIterator iter = PlayerActiveEffectsA.begin();
    unsigned action = 1;
    while (iter != PlayerActiveEffectsA.end() && action == 1)
    {
        bool erase = false;
        action = HUDActiveEffectsModel_lambda_f09adf5e_operator_call(&calculateIconIDAndRemoveInactive, iter.current, &erase);
        if (erase)
        {
            unsigned position = static_cast<unsigned>(iter.current - PlayerActiveEffectsA.data());
            BSTArray_RemoveFast_PlayerActiveEffectData(&PlayerActiveEffectsA, position, 1);
            iter = EffectIterator(PlayerActiveEffectsA, position);
        }
        else
        {
            ++iter.current;
        }
    }
    CurrentActiveEffectIcons.SetValue(nextIcons);
}
}   // namespace ns_HUDActiveEffectsModel_UpdateHUDModel

// @f4 0x140a0a740  game/interface/hud/HUDActiveEffectsModel.cpp:423
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_HUDActiveEffectsModel_PopulateActiveEffects {
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x140003110: the engine's global release over its memory manager.
inline void operator delete(void* apPtr)
{
    MemoryManager::Instance().Deallocate(apPtr, false);
}

// src: PC_PDB_2019 0x140a0a740 (function name and the local)
// src: PDB 1.10.155 (class, struct, member and layout of the stand-in types; untouched ranges are gaps named by their offset)

namespace BSContainer
{
    enum ForEachResult : int
    {
        Stop = 0,
        Continue = 1,
        SkipChildren = 2
    };
}


// src: PDB 1.10.155 (Acquire and Release with their parameters)
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static T* Acquire(T* apPtr)
    {
        if (apPtr) apPtr->IncRef();
        return apPtr;
    }

    static void Release(T* apPtr)
    {
        if (apPtr && !apPtr->DecRef()) delete apPtr;
    }
};

// src: PDB 1.10.155 (member, the constructors, the destructor)
template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& arspOther) : pPtr(arspOther.pPtr) { RefCountPolicy<T>::Acquire(arspOther.pPtr); }
    ~BSTSmartPointer() { RefCountPolicy<T>::Release(pPtr); }

    T* operator->() const { return pPtr; }
    bool operator==(const BSTSmartPointer& arspOther) const { return pPtr == arspOther.pPtr; }
    bool operator!=(const T* apOther) const { return pPtr != apOther; }

private:
    T* pPtr;
};




// src: PDB 1.10.155 (the buffer union, QAllocSize and QBuffer)
template <int SIZE>
class BSTSmallArrayHeapAllocator
{
public:
    unsigned int QAllocSize() const { return ExtendedBuffer.Core.QAllocSize(); }
    const void* QBuffer() const { return ExtendedBuffer.Core.QBuffer(); }
    void* QBuffer() { return ExtendedBuffer.Core.QBuffer(); }

private:
    union
    {
        BSTSmallArrayHeapAllocatorCore Core;
        unsigned char BufferSpaceExtension[8 + SIZE];
    } ExtendedBuffer;
};


// src: PDB 1.10.155 (class template BSTArray over the kit's allocator and base: begin, end and the member template ForEach)
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(QBuffer())); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(QBuffer()) + size); }

    template <class TCallback>
    BSContainer::ForEachResult ForEach(TCallback& functor);
};


// src: PDB 1.10.155 (class ActiveEffectList: members and the member template ForEach)
class ActiveEffectList
{
public:
    template <class TCallback>
    void ForEach(TCallback& arFunctor)
    {
        ++ucIterating;
        DataA.ForEach(arFunctor);
        --ucIterating;
    }

private:
    BSTArray<BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> DataA;   // 0
    unsigned char ucIterating;                                                                               // 18
};


// src: PDB 1.10.155 (class MagicTarget: virtual slots and the member template ForEachActiveEffect)
class MagicTarget
{
public:
    struct AddTargetData;

    virtual ~MagicTarget();
    virtual bool AddTarget(AddTargetData& arData);
    virtual TESObjectREFR* GetTargetStatsObject();
    virtual bool MagicTargetIsActor();
    virtual bool IsInvulnerable() const;
    virtual void InvalidateCommandedActorEffect(ActiveEffect*);
    virtual bool CanAddActiveEffect() const = 0;
    virtual ActiveEffectList* GetActiveEffectList() = 0;

    template <class TCallback>
    void ForEachActiveEffect(TCallback& arFunc)
    {
        ActiveEffectList* pList = GetActiveEffectList();
        if (pList)
            pList->ForEach(arFunc);
    }

private:
    uint8_t unknown08[0x10];
};


// src: PDB 1.10.155 (bases)
class Actor : public TESObjectREFR, public MagicTarget
{
public:
    virtual ~Actor();
};

// src: PDB 1.10.155 (base)
class PlayerCharacter : public Actor
{
public:
    virtual ~PlayerCharacter();
};


// a .data global with no name in the shared map: the player (pPlayer, src: PDB 1.10.155)
extern NiPointer<PlayerCharacter> pPlayer_2;

namespace PlayerActiveEffectChanged
{
    struct Event;
}

struct EndLoadGameEvent;

namespace nsUIDebug
{
    // src: PDB 1.10.155 (class)
    class UIDebugLogger_NoOp
    {
    };
}

// src: PDB 1.10.155 (bases, the member function; the size, 0x460)
class HUDActiveEffectsModel : public BSTEventSink<PlayerActiveEffectChanged::Event>, public BSTEventSink<EndLoadGameEvent>, public nsUIDebug::UIDebugLogger_NoOp
{
public:
    virtual ~HUDActiveEffectsModel();

private:
    void PopulateActiveEffects();

    uint8_t unknown010[0x450];
};

// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// src: PDB 1.10.155 (the lambda of PopulateActiveEffects: its captured this)
struct AddActiveRadiationEffectsVisit
{
    HUDActiveEffectsModel* pThis;

    // <lambda_7136aa7daa797b028adedcd7ff014b98>::operator() (src: PDB 1.10.155): the shared map has no name at this address.
    BSContainer::ForEachResult HUDActiveEffectsModel_lambda_7136aa7d_operator_call(const BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount>& arspEffect) const;
};

// src: PDB 1.10.155 (BSTArray::ForEach, the instance for this function's lambda; the game inlines it)
template <>
template <>
inline BSContainer::ForEachResult BSTArray<BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::ForEach<AddActiveRadiationEffectsVisit>(
    AddActiveRadiationEffectsVisit& functor)
{
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    for (BSTArrayIterator<BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount>> iter = begin(), iterEnd = end(); iter != iterEnd; ++iter)
    {
        eResult = functor.HUDActiveEffectsModel_lambda_7136aa7d_operator_call(*iter);
        if (eResult != BSContainer::Continue)
            break;
    }
    return eResult;
}

void HUDActiveEffectsModel::PopulateActiveEffects()
{
    if (pPlayer_2)
    {
        AddActiveRadiationEffectsVisit addActiveRadiationEffectsFunc = { this };
        pPlayer_2->ForEachActiveEffect(addActiveRadiationEffectsFunc);
    }
}
}   // namespace ns_HUDActiveEffectsModel_PopulateActiveEffects
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x140a0a8a0  game/interface/hud/HUDActiveEffectsModel.cpp:459
namespace ns_HUDActiveEffectsModel_RemoveActiveEffect {
// src: PC_PDB_2019 (class name)
enum BSEventNotifyControl {
    BSEventNotifyControl_Continue = 0,
    BSEventNotifyControl_Stop = 1
};



// src: RTTI
struct PlayerActiveEffectChanged {
    struct Event;
};

// src: RTTI
struct EndLoadGameEvent;

namespace nsUIDebug {
    // src: RTTI
    class UIDebugLogger_NoOp {
    };
}

// src: PC_PDB_2019 (class name)
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    const void* QBuffer() const { return (capacity & 0x80000000) ? localBuffer : heapBuffer; }

    uint32_t capacity;   // bit 31: the local buffer is in use
    union {
        void* heapBuffer;
        char localBuffer[N];
    };
};

// src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T& operator[](uint32_t index) const { return static_cast<const T*>(this->QBuffer())[index]; }

    void RemoveFast(uint32_t index, uint32_t count);
};


// Returns the index of the first element at or after aiStartIndex that the functor matches with arValue, or
// 0xFFFFFFFF.  src: PC_PDB_2019 0x140a0b360
template <class T, class Functor, class Allocator, class Value>
uint32_t Find(const BSTArray<T, Allocator>& arArray, const Value& arValue, uint32_t aiStartIndex, const Functor& arFunctor)
{
    uint32_t result = 0xFFFFFFFF;
    for (uint32_t i = aiStartIndex; i < arArray.size && result == 0xFFFFFFFF; ++i) {
        if (arFunctor(arArray[i], arValue)) {
            result = i;
        }
    }
    return result;
}

// src: PC_PDB_2019 (struct name)
struct PlayerActiveEffectData {
    bool operator==(const PlayerActiveEffectData& other) const { return effect == other.effect; }

    ActiveEffect* effect;
    uint64_t unk08;
};

// src: RTTI
class HUDActiveEffectsModel : public BSTEventSink<PlayerActiveEffectChanged::Event>,
                              public BSTEventSink<EndLoadGameEvent>,
                              public nsUIDebug::UIDebugLogger_NoOp {
public:
    void RemoveActiveEffect(const PlayerActiveEffectData& arEffectData);

    BSTArray<PlayerActiveEffectData, BSTSmallArrayHeapAllocator<0x400> > ActiveEffects;
    BSSpinLock ActiveEffectsLock;
};

// Removes an effect from the HUD's list of active effects.
// src: PC_PDB_2019 0x140a0a8a0
void HUDActiveEffectsModel::RemoveActiveEffect(const PlayerActiveEffectData& arEffectData)
{
    BSAutoLock<BSSpinLock> locker(ActiveEffectsLock);
    uint32_t index = Find(ActiveEffects, arEffectData, 0, ArrayEqualFunctor<PlayerActiveEffectData, PlayerActiveEffectData>());
    if (index != 0xFFFFFFFF) {
        ActiveEffects.RemoveFast(index, 1);
    }
}
}   // namespace ns_HUDActiveEffectsModel_RemoveActiveEffect

// @f4 0x140a0ac00  game/interface/hud/HUDActiveEffectsModel.cpp:428
namespace ns_HUDActiveEffectsModel_lambda_7136aa7d_operator_call {
class ActiveEffect
{
public:
	virtual void DeletingDestructor(uint32_t a_flags);  // 00

	void IncRef() { _InterlockedIncrement(&uiRefCount); }
	void DecRef()
	{
		if (_InterlockedDecrement(&uiRefCount) == 0)
			DeletingDestructor(1);
	}

	long uiRefCount;  // 08
};

struct ValueBase
{
	uint8_t  unk00[0x70];
	uint32_t flags;  // 70
	uint8_t  unk74[0x54];
	float    value;  // C8
};

struct ValueHolder
{
	int32_t EffectItem_GetDuration();

	uint8_t    unk00[0x10];
	ValueBase* base;  // 10
};

class Entity : public ActiveEffect
{
public:
	uint8_t      unk10[0x40];
	ValueHolder* holder;  // 50
};

template <class T>
class BSTSmartPointer
{
public:
	BSTSmartPointer(const BSTSmartPointer& a_rhs) : ptr(a_rhs.ptr)
	{
		if (ptr)
			ptr->IncRef();
	}
	~BSTSmartPointer()
	{
		if (ptr)
			ptr->DecRef();
	}

	T* ptr;
};

struct EntityRecord
{
	explicit EntityRecord(const BSTSmartPointer<Entity>& a_entity) : entity(a_entity) {}

	uint32_t nsPipboyStatsData_GetEffectIconID();
	bool nsPipboyStatsData_ShouldStoreEffectData_PipboyInventoryData(uint32_t a_value);
	bool nsPipboyStatsData_ShouldDisplayEffect(float a_value);

	BSTSmartPointer<Entity> entity;  // 00
	uint32_t                first;   // 08
	uint32_t                second;  // 0C
};

uint32_t nsHUDActiveEffects_CalculateIconColor(const BSTSmartPointer<Entity>& a_entity);

struct RecordSink
{
	void HUDActiveEffectsModel_AddActiveEffect(EntityRecord& a_record);
};

struct RecordVisitor
{
	uint32_t HUDActiveEffectsModel_lambda_7136aa7d_operator_call(const BSTSmartPointer<Entity>& a_entity);

	RecordSink* sink;  // 00
};

uint32_t RecordVisitor::HUDActiveEffectsModel_lambda_7136aa7d_operator_call(const BSTSmartPointer<Entity>& arspEffect)
{
	EntityRecord effectData(arspEffect);
	effectData.first = effectData.nsPipboyStatsData_GetEffectIconID();
	effectData.second = nsHUDActiveEffects_CalculateIconColor(arspEffect);
	if (effectData.nsPipboyStatsData_ShouldStoreEffectData_PipboyInventoryData(effectData.first)) {
		float total = 0.0f;
		if (effectData.entity.ptr && effectData.entity.ptr->holder) {
			ValueHolder* holder = effectData.entity.ptr->holder;
			float base = (holder->base->flags & 0x600) == 0 ? holder->base->value : 0.0f;
			total = static_cast<float>(holder->EffectItem_GetDuration()) + base;
		}
		if (effectData.nsPipboyStatsData_ShouldDisplayEffect(total))
			sink->HUDActiveEffectsModel_AddActiveEffect(effectData);
	}
	return BSContainer::Continue;
}
}   // namespace ns_HUDActiveEffectsModel_lambda_7136aa7d_operator_call

// @f4 0x140a0b090  bscore/BSTArray.h:648
namespace ns_BSTArray_ConditionalRemove_PlayerActiveEffectData {
namespace BSContainer
{
// src: PC_PDB_2019 (BSContainer::ForEachResult)
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}

template <class T>
class BSTArrayIterator : public BSTIteratorBase
{
public:
    explicit BSTArrayIterator(T* apEntry) : pEntry(apEntry) {}
    T& operator*() const { return *pEntry; }
    BSTArrayIterator& operator++()
    {
        ++pEntry;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& arOther) const { return pEntry != arOther.pEntry; }

    T* pEntry;
};

// A heap allocator with a local buffer of N bytes, used until the array outgrows it.  src: PC_PDB_2019 (size N + 8)
template <int N>
class BSTSmallArrayHeapAllocator
{
public:
    void* QBuffer() { return uiLocal ? cLocalBuffer : pHeapBuffer; }

    unsigned int uiAllocSize : 31;
    unsigned int uiLocal : 1;
    union
    {
        void* pHeapBuffer;
        char cLocalBuffer[N];
    };
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;

    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(this->QBuffer())); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(this->QBuffer()) + size); }

    void Remove(unsigned int auiIndex, unsigned int auiCount);
    void RemoveFast(unsigned int auiIndex, unsigned int auiCount);

    // Removes the item at the iterator, keeping the order; gives the iterator to the item now at its place.
    iterator RemoveAt(iterator aIter)
    {
        const unsigned int uiIndex = static_cast<unsigned int>(aIter.pEntry - static_cast<T*>(this->QBuffer()));
        Remove(uiIndex, 1);
        return iterator(size == 0 ? 0 : static_cast<T*>(this->QBuffer()) + uiIndex);
    }

    // Removes the item at the iterator by moving the last item into its place.
    iterator RemoveFast(iterator aIter)
    {
        const unsigned int uiIndex = static_cast<unsigned int>(aIter.pEntry - static_cast<T*>(this->QBuffer()));
        RemoveFast(uiIndex, 1);
        return iterator(size == 0 ? 0 : static_cast<T*>(this->QBuffer()) + uiIndex);
    }

    // Removes every item the functor marks, until it says stop.
    template <class F>
    void ConditionalRemove(F& aFunctor, bool abRemoveFast)
    {
        iterator it = begin();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        while (it != end() && eResult == BSContainer::kContinue)
        {
            bool bshouldDelete = false;
            eResult = aFunctor(*it, bshouldDelete);
            if (bshouldDelete)
            {
                if (abRemoveFast)
                    it = RemoveFast(it);
                else
                    it = RemoveAt(it);
            }
            else
            {
                ++it;
            }
        }
    }
};


// The lambda HUDActiveEffectsModel.cpp hands to ConditionalRemove (the map names its type
// lambda_f09adf5ee9c8e1133c65616dc07da57a; its operator() has no decorated name there, so it is declared under its
// address).
struct lambda_f09adf5ee9c8e1133c65616dc07da57a
{
    BSContainer::ForEachResult HUDActiveEffectsModel_lambda_f09adf5e_operator_call(PlayerActiveEffectData& arData, bool& arbShouldDelete);
    BSContainer::ForEachResult operator()(PlayerActiveEffectData& arData, bool& arbShouldDelete)
    {
        return HUDActiveEffectsModel_lambda_f09adf5e_operator_call(arData, arbShouldDelete);
    }
};

// src: PC_PDB_2019 0x140a0b090
template void BSTArray<PlayerActiveEffectData, BSTSmallArrayHeapAllocator<1024> >::ConditionalRemove<lambda_f09adf5ee9c8e1133c65616dc07da57a>(
    lambda_f09adf5ee9c8e1133c65616dc07da57a& aFunctor, bool abRemoveFast);
}   // namespace ns_BSTArray_ConditionalRemove_PlayerActiveEffectData

// @f4 0x140a0cb60  bscore/BSTValueEvent.h:437
namespace ns_BSTValueEventSource_PlayerActiveEffectIconsEvent_ProcessEvent {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name) throw();     // BSSpinLock::Lock

// Holds the spin lock for its scope.
struct BSAutoLock
{
    explicit BSAutoLock(BSSpinLock* lock) throw() : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoLock() throw()
    {
        if (lock)
        {
            uint32_t expected = lock->lockCount;
            uint32_t count = expected - 1;
            if (count == 0)
            {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, count, expected);
            }
            else
            {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

// Event payload copy with a presence flag.
struct OptionalEvent
{
    uint64_t storage[4];
    bool hasValue;

    OptionalEvent() throw() : hasValue(false) {}
    OptionalEvent(const OptionalEvent& o) throw()
    {
        hasValue = false;
        memcpy_s(storage, sizeof(storage), o.storage, sizeof(storage));
        hasValue = true;
    }
};

class EventSink
{
public:
    virtual void Dummy0();
    virtual void Receive(const OptionalEvent& ev, void* source);
};

// src: RTTI (BSTValueEventSource<PlayerActiveEffectIconsEvent>, virtual slot 1)
class ValueEventSource
{
public:
    virtual void Dummy0();
    virtual int BSTValueEventSource_PlayerActiveEffectIconsEvent_ProcessEvent(EventSink** sink);

    OptionalEvent value;
    BSSpinLock lock;
};

int ValueEventSource::BSTValueEventSource_PlayerActiveEffectIconsEvent_ProcessEvent(EventSink** arEvent)
{
    BSAutoLock guard(&lock);
    EventSink* sink = *arEvent;
    sink->Receive(value.hasValue ? OptionalEvent(value) : OptionalEvent(), 0);
    return Continue;
}
}   // namespace ns_BSTValueEventSource_PlayerActiveEffectIconsEvent_ProcessEvent
