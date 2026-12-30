// Functions of game/magic/MagicTarget in the original source (src: PDB 1.10.155).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BaseFormComponent.h"
#include "BSSoundHandle.h"
#include "hkPlanarPrelude.h"
#include "NiPoint3.h"
#include <intrin.h>
#include "BSTArray.h"
#include "MemoryManager.h"
#include <stdint.h>
#include "BSIntrusiveRefCounted.h"
#include "BSTArray_inst.h"
#include "MagicTarget.h"
#include "TESForm.h"
#include "BSScrapArray.h"
#include "BSSimpleList.h"
#include <new>
#include "BSSpinLock.h"
#include <atomic>
#include "Setting.h"
#include <string.h>
#include "shared/ArrayCount.h"
#include "shared/EntryManager.h"
#include "shared/MagicItemTraversalFunctor.h"
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "shared/RefObject.h"
#include "shared/ReferenceEffectController.h"
#include "shared/SavedContext.h"
#include "shared/TESEnchantableForm.h"
#include "Actor.h"
#include "BSPointerHandle.h"
#include "shared/EffectSetting.h"
#include "shared/BSTArrayConstIterator.h"
#include "shared/BSTArrayIterator.h"
#include "shared/Output.h"
#include "NiAVObject.h"
#include "BSTSingletonImplicit.h"
#include "TESObjectREFR.h"
#include "shared/Filter.h"
#include "NiPointer.h"
#include "shared/HandleManager.h"
#include "types/ActiveEffect.h"
#include "types/EffectItem.h"
#include "types/TESFullName.h"
#include "types/TESObject.h"
#include "types/BGSPreviewTransform.h"
#include "types/BGSSoundTagComponent.h"
#include "types/NiNode.h"
#include "types/ScrapHeap.h"
#include "types/TESConditionItem.h"
#include "types/ReferenceEffect.h"
#include "types/BGSKeyword.h"
#include "types/BGSLoadFormBuffer.h"
#include "types/TBO_InstanceData.h"
#include "types/ExtraDataList.h"
#include "types/BGSKeywordForm.h"
#include "enums/BSContainer.h"

// @f4 0x140c6ab60  bsmain/BSQueuedResourceCollection.h:216
namespace ns_MagicTarget_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool MagicTarget_lambda_3917b636_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_MagicTarget_lambda_3917b636_operator_call

// @f4 0x140c6abb0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_MagicTarget_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool MagicTarget_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_MagicTarget_lambda_4b841932_operator_call

// @f4 0x140c6ac00  game/magic/MagicTarget.cpp:127
namespace ns_ActiveEffectFactory_CheckTargetOverride {
class EffectSetting
{
public:
    int GetArchetype() const
    {
        return *reinterpret_cast<const int*>(reinterpret_cast<const char*>(this) + 0xD0);
    }
};

class EffectItem
{
public:
    float magnitude;
    int area;
    int duration;
    EffectSetting* baseEffect;
};

namespace ActiveEffectFactory
{
struct CheckTargetArgs
{
    unsigned int& FailureReason()
    {
        return *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 0x2C);
    }
};
typedef bool (*CheckTargetFunction)(CheckTargetArgs&);
extern "C" CheckTargetFunction CheckTargetFunctionsA[];

// src: PC_PDB_2019 0x140c6ac00
bool CheckTargetOverride(EffectItem* apEffectItem, CheckTargetArgs& arArgs)
{
    const bool allowed = apEffectItem && (!CheckTargetFunctionsA[apEffectItem->baseEffect->GetArchetype()] ||
                                    CheckTargetFunctionsA[apEffectItem->baseEffect->GetArchetype()](arArgs));
    if (!allowed && !arArgs.FailureReason())
        arArgs.FailureReason() = 1;
    return allowed;
}
}
}   // namespace ns_ActiveEffectFactory_CheckTargetOverride

// @f4 0x140c6ad80  game/magic/MagicTarget.cpp:1894
namespace ns_ActiveEffectList_Remove {
struct ActiveEffectList
{
    void** DataA_pBuffer;
    uint32_t DataA_iAllocSize;
    uint32_t unk0C;
    uint32_t DataA_iSize;
    void Remove(void* value);
};

void BSTArray_Remove_ActiveEffect(ActiveEffectList* array, uint32_t index, int mode);

void ActiveEffectList::Remove(void* arEffect)
{
    uint32_t size = DataA_iSize;
    uint32_t found = UINT32_MAX;
    uint32_t index = 0;
    if (size != 0)
    {
        do
        {
            if (found != UINT32_MAX)
                break;
            if (DataA_pBuffer[index] == arEffect)
                found = index;
            ++index;
        } while (index < size);
    }
    if (found != UINT32_MAX)
        BSTArray_Remove_ActiveEffect(this, found, 1);
}
}   // namespace ns_ActiveEffectList_Remove

// @f4 0x140c6add0  game/magic/MagicTarget.cpp:1901
namespace ns_ActiveEffectList_Save {
class ActiveEffect;
class BGSSaveGameBuffer;

// BSTArray<BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>
// src: PDB 1.10.155
struct ActiveEffectArray : BSTArrayHeapAllocator, BSTArrayBase
{
};

// Active effect array plus the iteration guard.  src: PDB 1.10.155
struct __declspec(align(8)) ActiveEffectList
{
    ActiveEffectArray DataA;
    unsigned __int8 ucIterating;

    void Save(BGSSaveGameBuffer* apSaveGameBuffer);
};

extern "C" void ActiveEffect_SaveActiveEffect(ActiveEffect* apEffect, BGSSaveGameBuffer* apSaveGameBuffer);
extern "C" void BGSSaveGameBuffer_SaveVariableSizedValue(BGSSaveGameBuffer* apSaveGameBuffer, uint32_t auiValue);

// ActiveEffectList::Save  // src: PDB 1.10.155
void ActiveEffectList::Save(BGSSaveGameBuffer* apSaveGameBuffer)
{
    uint32_t count;
    if (this != nullptr)
        count = DataA.size;
    else
        count = 0;

    BGSSaveGameBuffer_SaveVariableSizedValue(apSaveGameBuffer, count);

    for (uint32_t i = 0; i < count; ++i)
        ActiveEffect_SaveActiveEffect(static_cast<ActiveEffect**>(DataA.data)[i], apSaveGameBuffer);
}
}   // namespace ns_ActiveEffectList_Save

// @f4 0x140c6ae50  game/magic/MagicTarget.cpp:1909
namespace ns_ActiveEffectList_Load {
struct ActiveEffect
{
    virtual void Destroy(uint32_t flags);
    volatile long refCount;     // 0x08
};

struct Src;

struct ActiveEffectList
{
    ActiveEffect** DataA_pBuffer;
    void Load(Src* src);
};

void ActiveEffectList_Revert(ActiveEffectList* self);
uint32_t BGSLoadGameBuffer_LoadVariableSizedValue(Src* src);
void BSTArray_SetSize_ActiveEffect(ActiveEffectList* self, uint32_t n);
ActiveEffect* ActiveEffect_LoadActiveEffect(Src* src);

void ActiveEffectList::Load(Src* apLoadGameBuffer)
{
    ActiveEffectList_Revert(this);
    uint32_t count = BGSLoadGameBuffer_LoadVariableSizedValue(apLoadGameBuffer);
    BSTArray_SetSize_ActiveEffect(this, count);
    for (uint32_t i = 0; i < count; ++i)
    {
        ActiveEffect** slot = &DataA_pBuffer[i];
        ActiveEffect* newObj = ActiveEffect_LoadActiveEffect(apLoadGameBuffer);
        ActiveEffect* old = *slot;
        if (newObj != old)
        {
            if (newObj)
                _InterlockedIncrement(&newObj->refCount);
            *slot = newObj;
            if (old && _InterlockedDecrement(&old->refCount) == 0)
                old->Destroy(1);
        }
    }
}
}   // namespace ns_ActiveEffectList_Load

// @f4 0x140c6aef0  game/magic/MagicTarget.cpp:1922
namespace ns_ActiveEffectList_FinishLoad {
struct BGSLoadFormBuffer;

struct ActiveEffect
{
    void* vtable;
    void FinishLoad(BGSLoadFormBuffer* apLoadGameBuffer);
};

class BSTPointerArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
};

struct ActiveEffectList
{
    BSTPointerArray DataA;
    uint8_t ucIterating;
    void FinishLoad(BGSLoadFormBuffer* apLoadGameBuffer);
};

struct Flag
{
    volatile uint32_t value;
};

extern "C" int BSTArray_Remove_ActiveEffect(BSTPointerArray* a, uint32_t index, uint32_t count);

void ActiveEffect::FinishLoad(BGSLoadFormBuffer* apLoadGameBuffer)
{
}

void ActiveEffectList::FinishLoad(BGSLoadFormBuffer* apLoadGameBuffer)
{
    uint32_t iterating = 0;
    Flag flag;
    flag.value = iterating;

    void** iter = DataA.size == 0 ? 0 : (void**)DataA.data;

    while (1)
    {
        uint32_t count = DataA.size;
        iterating |= 1;
        void** end = count == 0 ? 0 : (void**)((uint8_t*)DataA.data + (uint64_t)count * 8);
        {
            bool more = iter != end;
            if ((iterating & 1) != 0)
                iterating &= ~1u;
            if (!more)
                return;
        }
        ActiveEffect* effect = (ActiveEffect*)*iter;
        if (effect != 0)
        {
            ((void (__fastcall *)(ActiveEffect*, BGSLoadFormBuffer*))(*(void***)effect)[13])(effect, apLoadGameBuffer);
            iter = (void**)((uint8_t*)iter + 8);
        }
        else
        {
            uint64_t index = ((uint8_t*)iter - (uint8_t*)DataA.data) >> 3;
            BSTArray_Remove_ActiveEffect(&DataA, (uint32_t)index, 1);
            iter = (&DataA.size)[0] == 0 ? 0 : (void**)((uint8_t*)DataA.data + (uint64_t)(uint32_t)index * 8);
        }
    }
}
}   // namespace ns_ActiveEffectList_FinishLoad

// @f4 0x140c6afb0  game/magic/MagicTarget.cpp:1939
namespace ns_ActiveEffectList_Revert {
extern "C" void TaskQueueInterface_QueueDeleteActiveEffect(void* self, void* item);
extern "C" void* TaskQueueInterface_pInstance;

struct ActiveEffectList {
    void** DataA_pBuffer;
    uint8_t unk08[8];
    uint32_t DataA_iSize;
};

struct RefCounted {
    volatile long refCount;
};

extern "C" void ActiveEffectList_Revert(ActiveEffectList* self, BGSLoadFormBuffer* apLoadGameBuffer)
{
    if (self->DataA_iSize == 0) {
        return;
    }
    do {
        uint32_t idx = self->DataA_iSize - 1;
        void* item = self->DataA_pBuffer[idx];
        if (item != nullptr && apLoadGameBuffer != nullptr) {
            void** vtbl = *reinterpret_cast<void***>(item);
            reinterpret_cast<ActiveEffect*>(item)->Revert(apLoadGameBuffer);
        }
        TaskQueueInterface_QueueDeleteActiveEffect(TaskQueueInterface_pInstance, item);

        uint32_t idx2 = self->DataA_iSize - 1;
        void** slot = &self->DataA_pBuffer[idx2];
        void* p = *slot;
        if (p != nullptr) {
            *slot = nullptr;
            RefCounted* rc = reinterpret_cast<RefCounted*>(reinterpret_cast<uint8_t*>(p) + 8);
            if (_InterlockedDecrement(&rc->refCount) == 0) {
                void** vtbl = *reinterpret_cast<void***>(p);
                delete reinterpret_cast<ActiveEffect*>(p);
            }
        }

        uint32_t idx3 = self->DataA_iSize - 1;
        void* q = self->DataA_pBuffer[idx3];
        if (q != nullptr) {
            RefCounted* rc = reinterpret_cast<RefCounted*>(reinterpret_cast<uint8_t*>(q) + 8);
            if (_InterlockedDecrement(&rc->refCount) == 0) {
                void** vtbl = *reinterpret_cast<void***>(q);
                delete reinterpret_cast<ActiveEffect*>(q);
            }
        }
    } while (--self->DataA_iSize != 0);
}
}   // namespace ns_ActiveEffectList_Revert

// @f4 0x140c6b080  game/magic/MagicTarget.cpp:83
namespace ns_ActiveEffectFactory_AutoAERegistrar_ctor {
class ActiveEffect;
class Actor;
class MagicItem;

namespace EffectArchetypes {
// src: modding community (Buffout 4 PDB)
enum ArchetypeID {
};
}

typedef void* ActiveEffectFunction;

// The functions registered for each effect archetype.  src: reasoned (.data)
extern ActiveEffectFunction InstantiateFunctionsA[];
extern ActiveEffectFunction CheckCastFunctionsA[];
extern ActiveEffectFunction CheckTargetFunctionsA[];

namespace ActiveEffectFactory {
// Registers one archetype's create and load functions at start-up.  src: modding community (Buffout 4 PDB)
struct AutoAERegistrar {
    AutoAERegistrar(EffectArchetypes::ArchetypeID archetype, ActiveEffectFunction create, ActiveEffectFunction load,
        ActiveEffectFunction check);
};

// src: modding community (Buffout 4 PDB, name); body src: reasoned
AutoAERegistrar::AutoAERegistrar(EffectArchetypes::ArchetypeID aeArchetypeID, ActiveEffectFunction apInstantiateFunction,
    ActiveEffectFunction apCheckCastFunction, ActiveEffectFunction apCheckTargetFunction)
{
    CheckTargetFunctionsA[aeArchetypeID] = apCheckTargetFunction;
    InstantiateFunctionsA[aeArchetypeID] = apInstantiateFunction;
    CheckCastFunctionsA[aeArchetypeID] = apCheckCastFunction;
}
}
}   // namespace ns_ActiveEffectFactory_AutoAERegistrar_ctor

// @f4 0x140c6b0c0  game/magic/MagicTarget.cpp:120
namespace ns_ActiveEffectFactory_CheckCast {
class EffectSetting
{
public:
    int GetArchetype() const
    {
        return *reinterpret_cast<const int*>(reinterpret_cast<const char*>(this) + 0xD0);
    }
};

class EffectItem
{
public:
    float magnitude;
    int area;
    int duration;
    EffectSetting* baseEffect;
};

class MagicCaster;
class MagicItem;

namespace ActiveEffectFactory
{
typedef bool (*CheckCastFunction)(MagicCaster*, MagicItem*, EffectItem*, unsigned int&);
extern "C" CheckCastFunction CheckCastFunctionsA[];

// src: PC_PDB_2019 0x140c6b0c0
bool CheckCast(MagicCaster* apCaster, MagicItem* apSpell, EffectItem* apEffectItem, unsigned int& auiReason)
{
    return apEffectItem && (!CheckCastFunctionsA[apEffectItem->baseEffect->GetArchetype()] ||
                      CheckCastFunctionsA[apEffectItem->baseEffect->GetArchetype()](apCaster, apSpell, apEffectItem, auiReason));
}
}
}   // namespace ns_ActiveEffectFactory_CheckCast

// @f4 0x140c6b110  game/magic/MagicTarget.cpp:89
namespace ns_ActiveEffectFactory_Activate {
// src: PC_PDB_2019 0x140c6b110

class MagicItem;
class EffectItem;
class TESBoundObject;
class EffectSetting;

namespace MagicSystem { enum CastingSource { kCastingSourceNone = 0 }; }

// The target mangling is ?Activate@ActiveEffectFactory@@YA... -> 'YA' is a
// namespace-scope free function, not a static member ('SA').
namespace ActiveEffectFactory {
    ActiveEffect* Activate(Actor*, MagicSystem::CastingSource, MagicItem*, EffectItem*, TESBoundObject*, bool);
}

class EffectSetting {
public:
    char pad0[0xd0];
    int index;
};

class EffectItem {
public:
    char pad0[0x10];
    EffectSetting* pEffectSetting;
    char pad1[0x18];
};


class MemoryManager {
    friend ActiveEffect* ActiveEffectFactory::Activate(Actor*, MagicSystem::CastingSource, MagicItem*, EffectItem*, TESBoundObject*, bool);
protected:
    static void UpdateInitState(char*, unsigned int*);
public:
    void* Allocate(unsigned __int64, unsigned int, bool);
};

__declspec(thread) char AAApad[0x9c0];
extern "C" __declspec(thread) unsigned int etMemContextS;

extern "C" {
    extern void* InstantiateFunctionsA[];
    extern unsigned int MemoryManager_Instance_uiinitFence;
    extern MemoryManager MemoryManager_Instance_cbuffer;

    typedef ActiveEffect* (*InstantiateFn)(Actor*, MagicItem*, EffectItem*);
    ActiveEffect* ActiveEffect_ctor(ActiveEffect*, Actor*, MagicItem*, EffectItem*);
    void ActiveEffect_SetEnchantmentSource(ActiveEffect*, TESBoundObject*, bool);
}

ActiveEffect* ActiveEffectFactory::Activate(Actor* apCaster, MagicSystem::CastingSource aeCastingSource, MagicItem* apSpell, EffectItem* apEffectItem, TESBoundObject* apSource, bool abWornEnchantment)
{
    union { unsigned int u; unsigned char b[4]; } saved; saved.u = etMemContextS;
    etMemContextS = 0x5c;

    EffectSetting* setting = apEffectItem ? apEffectItem->pEffectSetting : 0;
    ActiveEffect* result = 0;
    if (setting) {
        InstantiateFn fn = (InstantiateFn)InstantiateFunctionsA[setting->index];
        if (fn) {
            result = fn(apCaster, apSpell, apEffectItem);
        } else {
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager::UpdateInitState((char*)&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            void* mem = MemoryManager_Instance_cbuffer.Allocate(0x98, 0, false);
            if (mem)
                result = ActiveEffect_ctor((ActiveEffect*)mem, apCaster, apSpell, apEffectItem);
        }
        if (result) {
            result->eCastingSource = aeCastingSource;
            ActiveEffect_SetEnchantmentSource(result, apSource, abWornEnchantment);
        }
    }
    etMemContextS = saved.u;
    return result;
}
}   // namespace ns_ActiveEffectFactory_Activate

// @f4 0x140c6b230  game/magic/MagicTarget.cpp:257
namespace ns_MagicTarget_dtor {
// src: RTTI (MagicTarget vtable; its scalar deleting destructor 0x140c72a30 calls this). Frees the target's list of
// post-creation modifications: each node releases its modification reference and goes back to the MemoryManager.

extern int MemoryManager_Instance_uiinitFence;               // MemoryManager singleton init state
extern MemoryManager MemoryManager_Instance_cbuffer;     // MemoryManager singleton
void MemoryManager_UpdateInitState(MemoryManager* singleton, int* state);

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

class MagicTarget
{
public:
    // src: RTTI (MagicTarget::IPostCreationModification)
    class IPostCreationModification
    {
    public:
        virtual ~IPostCreationModification();

        volatile long refCount;   // 08
    };

    struct ModificationNode
    {
        ~ModificationNode() throw()
        {
            IPostCreationModification* object = modification;
            if (object && _InterlockedDecrement(&object->refCount) == 0)
                delete object;
        }
        static void operator delete(void* block) { GetMemoryManager().Deallocate(block, false); }

        void* unk00;
        void* unk08;
        IPostCreationModification* modification;   // 10
        ModificationNode* next;                     // 18
    };

    virtual ~MagicTarget() throw();

    ModificationNode* postCreationModifications;   // 08
};

MagicTarget::~MagicTarget() throw()
{
    while (postCreationModifications) {
        ModificationNode* node = postCreationModifications;
        postCreationModifications = postCreationModifications->next;
        delete node;
    }
}
}   // namespace ns_MagicTarget_dtor

// @f4 0x140c6b2c0  game/magic/MagicTarget.cpp:1275
namespace ns_MagicTarget_Dispel_TESBoundObject_bool {
// src: PC_PDB_2019 0x140c6b2c0
// Dispels active effects whose bound-object source matches, unless flag bit 18 is set.

class TESBoundObject;
class ActiveEffect;
class MagicTarget;

class ActiveEffect {
public:
	virtual void Unk_00();
	void Dispel(bool abNow);

	static bool TestFlag(const unsigned int& auiFlags, unsigned int auiBit)
	{
		return ((auiFlags >> auiBit) & 1) != 0;
	}

	char _pad08[0x60 - 8];
	TESBoundObject* pSource;
	char _pad68[0x84 - 0x68];
	unsigned int uiFlags;
};

class ActiveEffectList {
public:
	bool empty() const { return uiSize == 0; }
	ActiveEffect** begin() const
	{
		return empty() ? 0 : static_cast<ActiveEffect**>(pData);
	}
	ActiveEffect** end() const
	{
		return empty() ? 0 : static_cast<ActiveEffect**>(pData) + uiSize;
	}

	void* pData;
	unsigned int uiCapacity;
	unsigned int uiPad0;
	unsigned int uiSize;
	unsigned int uiPad1;
	unsigned char ucIterating;
};

class MagicTarget {
public:
	virtual void Unk_00();
	virtual void AddTarget();
	virtual void GetTargetStatsObject();
	virtual void MagicTargetIsActor();
	virtual void IsInvulnerable();
	virtual void InvalidateCommandedActorEffect();
	virtual void CanAddActiveEffect();
	virtual ActiveEffectList* GetActiveEffectList();

	void Dispel(TESBoundObject* apEnchantmentSource, bool abNow);

	void* pPostUpdateDispelList;
	unsigned char ucFlags;
};

static_assert(offsetof(ActiveEffect, pSource) == 0x60, "pSource");
static_assert(offsetof(ActiveEffect, uiFlags) == 0x84, "uiFlags");
static_assert(offsetof(ActiveEffectList, uiSize) == 0x10, "uiSize");
static_assert(offsetof(ActiveEffectList, ucIterating) == 0x18, "ucIterating");
static_assert(offsetof(MagicTarget, pPostUpdateDispelList) == 0x8, "pPostUpdateDispelList");
static_assert(offsetof(MagicTarget, ucFlags) == 0x10, "ucFlags");

void MagicTarget::Dispel(TESBoundObject* apEnchantmentSource, bool abNow)
{
	if (!apEnchantmentSource) {
		return;
	}

	ActiveEffectList* pList = GetActiveEffectList();
	if (!pList) {
		return;
	}

	++pList->ucIterating;

	ActiveEffect** pBegin = pList->begin();
	ActiveEffect** pEnd = pList->end();
	for (; pBegin != pEnd; ++pBegin) {
		ActiveEffect* pEffect = *pBegin;
		if (!pEffect) {
			continue;
		}
		if (ActiveEffect::TestFlag(pEffect->uiFlags, 18)) {
			continue;
		}
		if (pEffect->pSource != apEnchantmentSource) {
			continue;
		}
		pEffect->Dispel(abNow);
	}

	--pList->ucIterating;
}
}   // namespace ns_MagicTarget_Dispel_TESBoundObject_bool

// @f4 0x140c6b370  game/magic/MagicTarget.cpp:1108
namespace ns_MagicTarget_Dispel_CastingSource {
class ActiveEffect;
struct EffectSlot {
  ActiveEffect *operator->() const { return ptr; }
  ActiveEffect *ptr;
  operator ActiveEffect *() const { return ptr; }
};

struct EffectIterator {
  EffectSlot *current;
  EffectIterator(EffectSlot *p) : current(p) {}
  EffectIterator(const EffectIterator &rhs) : current(rhs.current) {}
  EffectIterator &operator++() {
    ++current;
    return *this;
  }
  bool operator!=(const EffectIterator &rhs) const {
    return current != rhs.current;
  }
  EffectSlot &operator*() const { return *current; }
};
namespace BSContainer {
enum ForEachResult { Stop, Continue };
}
struct EffectArray : BSTArrayHeapAllocator, BSTArrayBase {
  EffectIterator begin() const {
    EffectSlot *p;
    if (!size)
      p = 0;
    else
      p = static_cast<EffectSlot *>(data);
    return EffectIterator(p);
  }
  EffectIterator end() const {
    EffectSlot *p;
    if (!size)
      p = 0;
    else
      p = static_cast<EffectSlot *>(data) + size;
    return EffectIterator(p);
  }
  template <class F> BSContainer::ForEachResult ForEach(F &visitor) {
    EffectIterator it = begin();
    const EffectIterator last = end();
    for (; it != last; ++it) {
      BSContainer::ForEachResult result = visitor(*it);
      if (result != BSContainer::Continue)
        return result;
    }
    return BSContainer::Continue;
  }
};
struct ActiveEffectList {
  EffectArray DataA;
  unsigned char ucIterating;
  template <class F> void ForEach(F &visitor) {
    ++ucIterating;
    DataA.ForEach(visitor);
    --ucIterating;
  }
};
class MagicItem;
class TESBoundObject;
namespace MagicSystem {
enum CastingSource { kAny = 4 };
}
template <unsigned I, unsigned A> class BSUntypedPointerHandle {
public:
  unsigned value;
};
template <class T, class H> class BSPointerHandle {
public:
  bool operator==(const BSPointerHandle &other) const {
    return handle.value == other.handle.value;
  }
  H handle;
  BSPointerHandle() { handle.value = 0; }
  BSPointerHandle(const BSPointerHandle &h) : handle(h.handle) {}
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
class MagicTarget {
public:
  virtual void Slot0();
  virtual void AddTarget();
  virtual void GetTargetStatsObject();
  virtual void MagicTargetIsActor();
  virtual void IsInvulnerable();
  virtual void InvalidateCommandedActorEffect();
  virtual void CanAddActiveEffect();
  virtual ActiveEffectList *GetActiveEffectList();
  template <class Visitor> void ForEachActiveEffect(Visitor &visit) {
    ActiveEffectList *list = GetActiveEffectList();
    if (list) {
      list->ForEach(visit);
    }
  }
  void QueueSpellDispel(const MagicItem *, ActorHandle, const EffectSlot &);
  struct DispelFromBoundObject;
  struct SpellDispelData;
  SpellDispelData *pPostUpdateDispelList;
  unsigned char ucFlags;
  bool IsUpdating() const { return (ucFlags & 1) != 0; }
  void Dispel(const MagicItem *, ActorHandle, const TESBoundObject *,
              const EffectItem *, MagicSystem::CastingSource);
};

class ActiveEffect {
public:
  void Dispel(bool);
  char controller[0x38];
  ActorHandle hCaster;
  char effectState[12];
  const MagicItem *pSpell;
  const EffectItem *pEffect;
  MagicTarget *pTarget;
  const TESBoundObject *pSource;
  char elapsedState[0x1c];
  unsigned uiFlags;
  char conditionState[8];
  MagicSystem::CastingSource eCastingSource;
  bool hasFlag(unsigned bit) const { return (uiFlags >> bit) & 1; }
};
extern ActorHandle BSUntypedPointerHandle_21_5_hNull;

struct MagicTarget::DispelFromBoundObject {
  const MagicItem *pSpell;
  ActorHandle hCaster;
  const TESBoundObject *pObject;
  const EffectItem *pEffectItem;
  MagicTarget *pTarget;
  MagicSystem::CastingSource eOnlyThisSource;
  BSContainer::ForEachResult operator()(const EffectSlot &entry) {

    if (entry && !entry->hasFlag(18) && entry->pSpell == pSpell &&
        (hCaster == BSUntypedPointerHandle_21_5_hNull || entry->hCaster == hCaster) &&
        (!pObject || pObject == entry->pSource) &&
        (!pEffectItem || !pEffectItem->Compare(entry->pEffect)) &&
        (eOnlyThisSource == MagicSystem::kAny ||
         entry->eCastingSource == eOnlyThisSource)) {
      if (pTarget->IsUpdating()) {
        pTarget->QueueSpellDispel(pSpell, hCaster, entry);
      } else
        entry->Dispel(true);
    }
    return BSContainer::Continue;
  }
};

// src: PC_PDB_2019 0x140c6b370
void MagicTarget::Dispel(const MagicItem *apSpell, ActorHandle ahCaster,
                         const TESBoundObject *apSourceObject,
                         const EffectItem *apSourceEffect,
                         MagicSystem::CastingSource aeSource) {
  DispelFromBoundObject visit;
  visit.pSpell = apSpell;
  visit.hCaster = ahCaster;
  visit.pObject = apSourceObject;
  visit.pEffectItem = apSourceEffect;
  visit.pTarget = this;
  visit.eOnlyThisSource = aeSource;

  ForEachActiveEffect(visit);
}
}   // namespace ns_MagicTarget_Dispel_CastingSource

// @f4 0x140c6b4c0  game/magic/MagicTarget.cpp:1120
namespace ns_MagicTarget_Dispel_ActiveEffect {
// src: PC_PDB_2019 0x140c6b4c0
// Walks active effects with a match functor; returns whether any effect was dispelled.

class MagicItem;
class ActiveEffect;
class MagicTarget;
class ActiveEffectList;

template <unsigned int FREE_BITS, unsigned int AGE_BITS>
class BSUntypedPointerHandle {
public:
	BSUntypedPointerHandle() : m_bits(0) {}
	BSUntypedPointerHandle(const BSUntypedPointerHandle& other) : m_bits(other.m_bits) {}
	unsigned int m_bits;
};


typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

struct DispelMatchFunctor {
	const MagicItem** ppSpell;
	ActorHandle* pCaster;
	ActiveEffect** ppActiveEffect;
	unsigned char* pContinue;
	MagicTarget* pTarget;
	bool* pResult;
};

int MagicTarget_lambda_05ee6a9e_operator_call(DispelMatchFunctor* apFunctor, ActiveEffect** apEntry);

class ActiveEffectList {
public:
	bool empty() const { return uiSize == 0; }
	ActiveEffect** begin() const
	{
		return empty() ? 0 : static_cast<ActiveEffect**>(pData);
	}
	ActiveEffect** end() const
	{
		return empty() ? 0 : static_cast<ActiveEffect**>(pData) + uiSize;
	}

	void* pData;
	unsigned int uiCapacity;
	unsigned int uiPad0;
	unsigned int uiSize;
	unsigned int uiPad1;
	unsigned char ucIterating;
};

class MagicTarget {
public:
	virtual void Unk_00();
	virtual void AddTarget();
	virtual void GetTargetStatsObject();
	virtual void MagicTargetIsActor();
	virtual void IsInvulnerable();
	virtual void InvalidateCommandedActorEffect();
	virtual void CanAddActiveEffect();
	virtual ActiveEffectList* GetActiveEffectList();

	bool Dispel(const MagicItem* apSpell, ActorHandle ahCaster, ActiveEffect* apActiveEffect);

	void* pPostUpdateDispelList;
	unsigned char ucFlags;
};

static_assert(offsetof(ActiveEffectList, uiSize) == 0x10, "uiSize");
static_assert(offsetof(ActiveEffectList, ucIterating) == 0x18, "ucIterating");
static_assert(sizeof(DispelMatchFunctor) == 0x30, "functor");

bool MagicTarget::Dispel(const MagicItem* apSpell, ActorHandle ahCaster, ActiveEffect* apActiveEffect)
{
	bool bdispelled = false;
	unsigned char bcontinue = 1;

	DispelMatchFunctor functor;
	functor.ppSpell = &apSpell;
	functor.pCaster = &ahCaster;
	functor.ppActiveEffect = &apActiveEffect;
	functor.pContinue = &bcontinue;
	functor.pTarget = this;
	functor.pResult = &bdispelled;

	ActiveEffectList* pList = GetActiveEffectList();
	if (pList) {
		++pList->ucIterating;

		ActiveEffect** pBegin = pList->begin();
		ActiveEffect** pEnd = pList->end();
		for (; pBegin != pEnd; ++pBegin) {
			if (MagicTarget_lambda_05ee6a9e_operator_call(&functor, pBegin) != 1) {
				break;
			}
		}

		--pList->ucIterating;
	}

	return bdispelled;
}
}   // namespace ns_MagicTarget_Dispel_ActiveEffect

// @f4 0x140c6b580  game/magic/MagicTarget.cpp:1167
namespace ns_MagicTarget_Dispel_EffectItem_bool {
class Actor;
class EffectItem;
class MagicItem;
struct ArgumentRefs {
    void** second;
    void** third;
    void** first;
    void** fourth;
};

struct ScopedTarget {
    uint8_t unk00[0x18];
    uint8_t depth;
};

void BSTArray_ForEach_lambda_592734d0(ScopedTarget* target, ArgumentRefs* arguments);

class MagicTarget {
public:
    virtual void Unk00();
    virtual void AddTarget();
    virtual void GetTargetStatsObject();
    virtual void MagicTargetIsActor();
    virtual void IsInvulnerable();
    virtual void InvalidateCommandedActorEffect();
    virtual void CanAddActiveEffect();
    virtual ScopedTarget* GetTarget();

    void MagicTarget_Dispel_EffectItem(void* first, void* second, void* third, void* fourth);
};

// Forwards the four arguments by reference to the current target.
void MagicTarget::MagicTarget_Dispel_EffectItem(void* apEffect, void* apSpell, void* apCaster, void* abFirstOnly) {
    ArgumentRefs arguments;
    arguments.second = &apSpell;
    arguments.third = &apCaster;
    arguments.first = &apEffect;
    arguments.fourth = &abFirstOnly;
    ScopedTarget* target = GetTarget();
    if (target) {
        ++target->depth;
        BSTArray_ForEach_lambda_592734d0(target, &arguments);
        --target->depth;
    }
}
}   // namespace ns_MagicTarget_Dispel_EffectItem_bool

// @f4 0x140c6b5f0  game/magic/MagicTarget.cpp:1190
namespace ns_MagicTarget_Dispel_SpellType {
// MagicTarget::Dispel: dispels every active effect whose spell is of the given type; with the poison type, alchemy
// items flagged as poison count too.

namespace MagicSystem
{
    enum SpellType
    {
        kSpell = 0,
        kDisease = 1,
        kPower = 2,
        kLesserPower = 3,
        kAbility = 4,
        kPoison = 5,
        kEnchantment = 6,
        kAlchemy = 7
    };
}

class MagicItem
{
public:
    virtual void unresolved_vfunc_0();
    virtual void unresolved_vfunc_1();
    virtual void unresolved_vfunc_2();
    virtual void unresolved_vfunc_3();
    virtual void unresolved_vfunc_4();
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
    virtual void unresolved_vfunc_24();
    virtual void unresolved_vfunc_25();
    virtual void unresolved_vfunc_26();
    virtual void unresolved_vfunc_27();
    virtual void unresolved_vfunc_28();
    virtual void unresolved_vfunc_29();
    virtual void unresolved_vfunc_30();
    virtual void unresolved_vfunc_31();
    virtual void unresolved_vfunc_32();
    virtual void unresolved_vfunc_33();
    virtual void unresolved_vfunc_34();
    virtual void unresolved_vfunc_35();
    virtual void unresolved_vfunc_36();
    virtual void unresolved_vfunc_37();
    virtual void unresolved_vfunc_38();
    virtual void unresolved_vfunc_39();
    virtual void unresolved_vfunc_40();
    virtual void unresolved_vfunc_41();
    virtual void unresolved_vfunc_42();
    virtual void unresolved_vfunc_43();
    virtual void unresolved_vfunc_44();
    virtual void unresolved_vfunc_45();
    virtual void unresolved_vfunc_46();
    virtual void unresolved_vfunc_47();
    virtual void unresolved_vfunc_48();
    virtual void unresolved_vfunc_49();
    virtual void unresolved_vfunc_50();
    virtual void unresolved_vfunc_51();
    virtual void unresolved_vfunc_52();
    virtual void unresolved_vfunc_53();
    virtual void unresolved_vfunc_54();
    virtual void unresolved_vfunc_55();
    virtual void unresolved_vfunc_56();
    virtual void unresolved_vfunc_57();
    virtual void unresolved_vfunc_58();
    virtual void unresolved_vfunc_59();
    virtual void unresolved_vfunc_60();
    virtual void unresolved_vfunc_61();
    virtual void unresolved_vfunc_62();
    virtual void unresolved_vfunc_63();
    virtual void unresolved_vfunc_64();
    virtual void unresolved_vfunc_65();
    virtual void unresolved_vfunc_66();
    virtual void unresolved_vfunc_67();
    virtual void unresolved_vfunc_68();
    virtual void unresolved_vfunc_69();
    virtual void unresolved_vfunc_70();
    virtual void unresolved_vfunc_71();
    virtual void unresolved_vfunc_72();
    virtual void unresolved_vfunc_73();
    virtual void unresolved_vfunc_74();
    virtual void unresolved_vfunc_75();
    virtual void unresolved_vfunc_76();
    virtual void unresolved_vfunc_77();
    virtual void unresolved_vfunc_78();
    virtual void unresolved_vfunc_79();
    virtual void unresolved_vfunc_80();
    virtual void unresolved_vfunc_81();
    virtual void unresolved_vfunc_82();
    virtual void unresolved_vfunc_83();
    virtual void unresolved_vfunc_84();
    virtual void unresolved_vfunc_85();
    virtual void unresolved_vfunc_86();
    virtual void unresolved_vfunc_87();
    virtual void unresolved_vfunc_88();
    virtual void unresolved_vfunc_89();
    virtual void unresolved_vfunc_90();
    virtual void unresolved_vfunc_91();
    virtual void unresolved_vfunc_92();
    virtual void unresolved_vfunc_93();
    virtual void unresolved_vfunc_94();
    virtual void unresolved_vfunc_95();
    virtual void unresolved_vfunc_96();
    virtual void unresolved_vfunc_97();
    virtual void unresolved_vfunc_98();
    virtual void unresolved_vfunc_99();
    virtual void unresolved_vfunc_100();
    virtual void unresolved_vfunc_101();
    virtual void unresolved_vfunc_102();
    virtual MagicSystem::SpellType GetSpellType() const;   // slot 103 (+0x338)
    virtual void unresolved_vfunc_104();
    virtual void unresolved_vfunc_105();
    virtual void unresolved_vfunc_106();
    virtual void unresolved_vfunc_107();
    virtual void unresolved_vfunc_108();
    virtual void unresolved_vfunc_109();
    virtual void unresolved_vfunc_110();
    virtual void unresolved_vfunc_111();
    virtual void unresolved_vfunc_112();
    virtual void unresolved_vfunc_113();
    virtual void unresolved_vfunc_114();
    virtual void unresolved_vfunc_115();
    virtual void unresolved_vfunc_116();
    virtual bool IsPoison() const;                          // slot 117 (+0x3a8)
};

class AlchemyItem : public MagicItem
{
};


class ActiveEffect
{
public:
    bool IsCaster(const Actor* apCaster) const;
    void Dispel(bool abForce);

    MagicItem* QSpell() const { return *reinterpret_cast<MagicItem* const*>(reinterpret_cast<const char*>(this) + 0x48); }
    EffectItem* QEffect() const { return *reinterpret_cast<EffectItem* const*>(reinterpret_cast<const char*>(this) + 0x50); }
    float& QElapsedSeconds() { return *reinterpret_cast<float*>(reinterpret_cast<char*>(this) + 0x78); }
    unsigned int QFlags() const { return *reinterpret_cast<const unsigned int*>(reinterpret_cast<const char*>(this) + 0x84); }
    bool QDispelled() const { return ((QFlags() >> 18) & 1) != 0; }
};

template <class T>
class BSTSmartPointer
{
public:
    T* get() const { return pPtr; }
    T* pPtr;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T* begin() { return size == 0 ? 0 : static_cast<T*>(data); }
    T* end() { return size == 0 ? 0 : static_cast<T*>(data) + size; }
    struct iterator
    {
        T* p;
        iterator(T* ap) : p(ap) {}
        T& operator*() const { return *p; }
        T* operator->() const { return p; }
        iterator& operator++() { ++p; return *this; }
        bool operator!=(const iterator& r) const { return p != r.p; }
    };
    iterator ibegin() { return iterator(begin()); }
    iterator iend() { return iterator(end()); }
};

class ActiveEffectList
{
public:
    BSTArray<BSTSmartPointer<ActiveEffect>, BSTArrayHeapAllocator> DataA;   // 00
    unsigned char ucIterating;                                               // 18
};

class MagicTarget
{
public:
    virtual ~MagicTarget();
    virtual void unresolved_vfunc_1();
    virtual void unresolved_vfunc_2();
    virtual void unresolved_vfunc_3();
    virtual void unresolved_vfunc_4();
    virtual void unresolved_vfunc_5();
    virtual void unresolved_vfunc_6();
    virtual ActiveEffectList* GetActiveEffectList();   // slot 7 (+0x38)

    void Dispel(MagicSystem::SpellType aeSpellType);
};

// src: PC_PDB_2019 0x140c6b5f0
void MagicTarget::Dispel(MagicSystem::SpellType aeSpellType)
{
    ActiveEffectList* pList = GetActiveEffectList();
    if (pList)
    {
        ++pList->ucIterating;
        typedef BSTArray<BSTSmartPointer<ActiveEffect>, BSTArrayHeapAllocator>::iterator It;
        for (It it = pList->DataA.ibegin(), itEnd = pList->DataA.iend(); it != itEnd; ++it)
        {
            ActiveEffect* pEffect = it->get();
            if (pEffect && !pEffect->QDispelled())
            {
                MagicItem* pSpell = pEffect->QSpell();
                AlchemyItem* pAlchemy = pSpell->GetSpellType() == MagicSystem::kAlchemy ? static_cast<AlchemyItem*>(pEffect->QSpell()) : 0;
                bool bPoison = pAlchemy ? pAlchemy->IsPoison() : false;
                if (pEffect->QSpell()->GetSpellType() == aeSpellType || (bPoison && aeSpellType == MagicSystem::kPoison))
                    pEffect->Dispel(true);
            }
        }
        --pList->ucIterating;
    }
}
}   // namespace ns_MagicTarget_Dispel_SpellType

// @f4 0x140c6b6f0  game/magic/MagicTarget.cpp:1218
namespace ns_MagicTarget_Dispel_EffectSetting_Actor {
class MagicTarget;
struct Localm28;
struct Result0;

class MagicTarget
{

public:
	virtual void V0();
	virtual void AddTarget();
	virtual void GetTargetStatsObject();
	virtual void MagicTargetIsActor();
	virtual void IsInvulnerable();
	virtual void InvalidateCommandedActorEffect();
	virtual void CanAddActiveEffect();
	virtual Result0* GetActiveEffectList();
public:
    unsigned __int64 Dispel(unsigned __int64 auiArg1, unsigned __int64 auiArg2);
};

struct Localm28
{
	void* p0;
	void* p8;
	MagicTarget* p10;
	char pad18[0x8];
};

struct Result0
{
	char pad00[0x18];
	unsigned char u18;
};

unsigned __int64 BSTArray_ForEach_lambda_aeb720c5(Result0*, void*);

unsigned __int64 MagicTarget::Dispel(unsigned __int64 apSetting, unsigned __int64 apCaster)
{
	Localm28 kLocalm28;
	kLocalm28.p10 = this;
	kLocalm28.p0 = &apCaster;
	kLocalm28.p8 = &apSetting;
	Result0* r0 = GetActiveEffectList();
	unsigned __int64 v0;
	v0 = (unsigned __int64)r0;
	if (r0)
	{
	++r0->u18;
	unsigned __int64 aeb720c = BSTArray_ForEach_lambda_aeb720c5(r0, &kLocalm28);
	--r0->u18;
	v0 = aeb720c;
	}
	return v0;
}
}   // namespace ns_MagicTarget_Dispel_EffectSetting_Actor

// @f4 0x140c6b750  game/magic/MagicTarget.cpp:1237
namespace ns_MagicTarget_Dispel_EffectSetting_MagicItem {
class ActiveEffect;
class MagicItem;

class ActiveEffectList : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    uint32_t unknown14;
    uint8_t traversalCount;

    class iterator
    {
    public:
        iterator(ActiveEffect** apEntry) : entry(apEntry) {}
        ActiveEffect*& operator*() const { return *entry; }
        iterator& operator++() { ++entry; return *this; }
        bool operator!=(const iterator& arOther) const { return entry != arOther.entry; }

    private:
        ActiveEffect** entry;
    };

    iterator begin() const
    {
        return iterator(!size ? nullptr : static_cast<ActiveEffect**>(data));
    }

    iterator end() const
    {
        return iterator(!size ? nullptr : static_cast<ActiveEffect**>(data) + size);
    }
};

class MagicTarget
{
public:
    virtual ~MagicTarget();
    virtual void AddTarget();
    virtual void GetTargetStatsObject();
    virtual void MagicTargetIsActor();
    virtual void IsInvulnerable();
    virtual void InvalidateCommandedActorEffect();
    virtual void CanAddActiveEffect();
    virtual ActiveEffectList* GetActiveEffectList();

    void Dispel(const EffectSetting* apSetting, MagicItem* apSpellException);

private:
    void QueueRemoveEffect(ActiveEffect& arEffect);
};

class ActiveEffect
{
public:
    virtual ~ActiveEffect();

    EffectSetting* QEffectSetting() const;
    void Dispel(bool abForce);

    bool IsInactive() const
    {
        return ((uiFlags >> 18) & 1) != 0;
    }

    uint64_t unknown08, unknown10, unknown18, unknown20, unknown28;
    uint64_t unknown30, unknown38, unknown40;
    MagicItem* pSpell;
    uint64_t unknown50, unknown58, unknown60, unknown68, unknown70;
    uint64_t unknown78;
    uint32_t fMagnitude;
    uint32_t uiFlags;
};

// src: PC_PDB_2019 0x140c6b750
void MagicTarget::Dispel(const EffectSetting* apSetting, MagicItem* apSpellException)
{
    ActiveEffectList* effects = GetActiveEffectList();
    if (effects) {
        ++effects->traversalCount;
        for (ActiveEffect* effect : *effects) {
            if (effect && !effect->IsInactive() && effect->QEffectSetting() == apSetting &&
                effect->pSpell != apSpellException) {
                effect->Dispel(true);
                QueueRemoveEffect(*effect);
            }
        }
        --effects->traversalCount;
    }
}
}   // namespace ns_MagicTarget_Dispel_EffectSetting_MagicItem

// @f4 0x140c6b820  game/magic/MagicTarget.cpp:1255
namespace ns_MagicTarget_Dispel_EffectArchetypes {
class MagicTarget;
struct Localm28;
struct Result0;

class MagicTarget
{

public:
	virtual void V0();
	virtual void AddTarget();
	virtual void GetTargetStatsObject();
	virtual void MagicTargetIsActor();
	virtual void IsInvulnerable();
	virtual void InvalidateCommandedActorEffect();
	virtual void CanAddActiveEffect();
	virtual Result0* GetActiveEffectList();
public:
    unsigned __int64 Dispel(unsigned int auiArg1, unsigned __int64 auiArg2);
};

struct Localm28
{
	void* p0;
	void* p8;
	MagicTarget* p10;
	char pad18[0x8];
};

struct Result0
{
	char pad00[0x18];
	unsigned char u18;
};

unsigned __int64 BSTArray_ForEach_lambda_f184e560(Result0*, void*);

unsigned __int64 MagicTarget::Dispel(unsigned int aeID, unsigned __int64 apCaster)
{
	Localm28 kLocalm28;
	kLocalm28.p10 = this;
	kLocalm28.p0 = &apCaster;
	kLocalm28.p8 = &aeID;
	Result0* r0 = GetActiveEffectList();
	unsigned __int64 v0;
	v0 = (unsigned __int64)r0;
	if (r0)
	{
	++r0->u18;
	unsigned __int64 f184e = BSTArray_ForEach_lambda_f184e560(r0, &kLocalm28);
	--r0->u18;
	v0 = f184e;
	}
	return v0;
}
}   // namespace ns_MagicTarget_Dispel_EffectArchetypes

// @f4 0x140c6b880  game/magic/MagicTarget.cpp:1295
namespace ns_MagicTarget_Dispel_bool {
// src: PC_PDB_2019 0x140c6b880
// Dispels every active effect; when deleting, also sets flag bit 31 first.

class ActiveEffect;
class MagicTarget;

class ActiveEffect {
public:
	virtual void Unk_00();
	void Dispel(bool abNow);

	char _pad08[0x84 - 8];
	unsigned int uiFlags;
};

class ActiveEffectList {
public:
	bool empty() const { return uiSize == 0; }
	ActiveEffect** begin() const
	{
		return empty() ? 0 : static_cast<ActiveEffect**>(pData);
	}
	ActiveEffect** end() const
	{
		return empty() ? 0 : static_cast<ActiveEffect**>(pData) + uiSize;
	}

	void* pData;
	unsigned int uiCapacity;
	unsigned int uiPad0;
	unsigned int uiSize;
	unsigned int uiPad1;
	unsigned char ucIterating;
};

class MagicTarget {
public:
	virtual void Unk_00();
	virtual void AddTarget();
	virtual void GetTargetStatsObject();
	virtual void MagicTargetIsActor();
	virtual void IsInvulnerable();
	virtual void InvalidateCommandedActorEffect();
	virtual void CanAddActiveEffect();
	virtual ActiveEffectList* GetActiveEffectList();

	void Dispel(bool abDeleting);

	void* pPostUpdateDispelList;
	unsigned char ucFlags;
};

static_assert(offsetof(ActiveEffect, uiFlags) == 0x84, "uiFlags");
static_assert(offsetof(ActiveEffectList, uiSize) == 0x10, "uiSize");
static_assert(offsetof(ActiveEffectList, ucIterating) == 0x18, "ucIterating");

void MagicTarget::Dispel(bool abDeleting)
{
	ActiveEffectList* pList = GetActiveEffectList();
	if (!pList) {
		return;
	}

	++pList->ucIterating;

	ActiveEffect** pBegin = pList->begin();
	ActiveEffect** pEnd = pList->end();
	for (; pBegin != pEnd; ++pBegin) {
		ActiveEffect* pEffect = *pBegin;
		if (!pEffect) {
			continue;
		}
		if (abDeleting) {
			pEffect->uiFlags |= 0x80000000u;
		}
		pEffect->Dispel(true);
	}

	--pList->ucIterating;
}
}   // namespace ns_MagicTarget_Dispel_bool

// @f4 0x140c6b910  game/magic/MagicTarget.cpp:1373
namespace ns_MagicTarget_DispelAllSpells {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// src: modding community (BSTArray over the shared allocator and base)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(const T* apItem) : pItem(apItem) {}
        bool operator!=(const const_iterator& arRhs) const { return pItem != arRhs.pItem; }
        const_iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        const T& operator*() const { return *pItem; }

        const T* pItem;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }

    // Visits the elements until the functor stops.
    template <class F>
    BSContainer::ForEachResult ForEach(const F& functor) const
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it)
        {
            eResult = functor(*it);
            if (eResult != BSContainer::Continue)
                break;
        }
        return eResult;
    }
};

class MagicItem;

// src: PC_PDB_2019 (BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>, 8 bytes)
template <class T>
class BSTSmartPointer
{
public:
    T* get() const { return pPtr; }
    T* operator->() const { return pPtr; }

    T* pPtr;
};

// src: PC_PDB_2019 (ActiveEffect: its spell at 0x48)
class ActiveEffect
{
public:
    void Dispel(bool abForce);
    MagicItem* GetSpell() const { return pSpell; }

    char cActiveEffect[0x48];
    MagicItem* pSpell;
};

// The active effects of a magic target; the counter keeps the list from changing while it is walked.
// src: layout from the offsets this function reads (the effects, then the counter at 0x18)
class ActiveEffectList
{
public:
    template <class F>
    void ForEachActiveEffect(const F& arFunctor)
    {
        ++ucIterating;
        kEffects.ForEach(arFunctor);
        --ucIterating;
    }

    BSTArray<BSTSmartPointer<ActiveEffect> > kEffects;
    unsigned char ucIterating;
};

bool GetEffectsDispel(MagicItem* apSpell);   // `anonymous namespace'::GetEffectsDispel

// src: PC_PDB_2019 (MagicTarget, 24 bytes)
class MagicTarget
{
public:
    virtual ~MagicTarget();
    virtual void unresolved_vfunc_1();
    virtual void unresolved_vfunc_2();
    virtual void unresolved_vfunc_3();
    virtual void unresolved_vfunc_4();
    virtual void unresolved_vfunc_5();
    virtual void unresolved_vfunc_6();
    virtual ActiveEffectList* GetActiveEffectList();   // slot 7 (+0x38)

    void DispelAllSpells(bool abNow);

    void* pPostUpdateDispelList;
    unsigned char ucFlags;
};

// The lambda in MagicTarget.cpp: dispels an effect whose spell can be dispelled.
class DispelEffectFunctor
{
public:
    BSContainer::ForEachResult operator()(const BSTSmartPointer<ActiveEffect>& aspEffect) const
    {
        MagicItem* pSpell = aspEffect.get() ? aspEffect->GetSpell() : 0;
        if (pSpell && GetEffectsDispel(pSpell))
            aspEffect->Dispel(rbNow);
        return BSContainer::Continue;
    }

    const bool& rbNow;
};

// Dispels every active effect whose spell can be dispelled.
// src: PC_PDB_2019 0x140c6b910
void MagicTarget::DispelAllSpells(bool abNow)
{
    ActiveEffectList* pList = GetActiveEffectList();
    if (pList)
    {
        const DispelEffectFunctor func = { abNow };
        pList->ForEachActiveEffect(func);
    }
}
}   // namespace ns_MagicTarget_DispelAllSpells

// @f4 0x140c6b9b0  game/magic/MagicTarget.cpp:294
namespace ns_MagicTarget_IsSpellTarget {
// src: PC_PDB_2019 0x140c6b9b0
// True when an active effect's spell matches and its effect item is not a usage-monitor setting.

class MagicItem;
class EffectItem;
class ActiveEffect;
class MagicTarget;

class Effect {
public:
	bool MatchesReferenceEffectSetting() const;
};

class EffectItem : public Effect {
};

class ActiveEffect {
public:
	virtual void Unk_00();

	char _pad08[0x48 - 8];
	MagicItem* pSpell;
	EffectItem* pEffect;
};

class ActiveEffectList {
public:
	bool empty() const { return uiSize == 0; }
	ActiveEffect** begin() const
	{
		return empty() ? 0 : static_cast<ActiveEffect**>(pData);
	}
	ActiveEffect** end() const
	{
		return empty() ? 0 : static_cast<ActiveEffect**>(pData) + uiSize;
	}

	void* pData;
	unsigned int uiCapacity;
	unsigned int uiPad0;
	unsigned int uiSize;
	unsigned int uiPad1;
	unsigned char ucIterating;
};

class MagicTarget {
public:
	virtual void Unk_00();
	virtual void AddTarget();
	virtual void GetTargetStatsObject();
	virtual void MagicTargetIsActor();
	virtual void IsInvulnerable();
	virtual void InvalidateCommandedActorEffect();
	virtual void CanAddActiveEffect();
	virtual ActiveEffectList* GetActiveEffectList();

	bool IsSpellTarget(MagicItem* apSpell);

	void* pPostUpdateDispelList;
	unsigned char ucFlags;
};

static_assert(offsetof(ActiveEffect, pSpell) == 0x48, "pSpell");
static_assert(offsetof(ActiveEffect, pEffect) == 0x50, "pEffect");
static_assert(offsetof(ActiveEffectList, uiSize) == 0x10, "uiSize");
static_assert(offsetof(ActiveEffectList, ucIterating) == 0x18, "ucIterating");

bool MagicTarget::IsSpellTarget(MagicItem* apSpell)
{
	bool bFound = false;
	ActiveEffectList* pList = GetActiveEffectList();
	if (pList) {
		++pList->ucIterating;

		ActiveEffect** pBegin = pList->begin();
		ActiveEffect** pEnd = pList->end();
		for (; pBegin != pEnd; ++pBegin) {
			bFound = false;
			ActiveEffect* pEffect = *pBegin;
			if (pEffect) {
				if (pEffect->pSpell == apSpell) {
					if (!pEffect->pEffect->MatchesReferenceEffectSetting()) {
						bFound = true;
						break;
					}
				}
			}
		}

		--pList->ucIterating;
	}
	return bFound;
}
}   // namespace ns_MagicTarget_IsSpellTarget

// @f4 0x140c6ba60  game/magic/MagicTarget.cpp:321
namespace ns_MagicTarget_IsSpellTypeTarget {
class MagicTarget {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual uint64_t GetActiveEffectList() = 0;
};
uint64_t BSTArray_ForEach_IsSpellTypeTargetFunctor(uint64_t, uint64_t);

uint64_t MagicTarget_IsSpellTypeTarget(uint64_t self, uint64_t aeSpellType)
{
    struct LocalHelperState1 {
        uint32_t value1;
        uint8_t value2;
    };
    LocalHelperState1 localState1;
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(self);
    localState1.value1 = static_cast<uint32_t>(aeSpellType);
    localState1.value2 = 0;
    const uint64_t callResult1 = reinterpret_cast<MagicTarget*>(self)->GetActiveEffectList();
    if (!(callResult1 == 0)) {
        *reinterpret_cast<uint8_t*>(callResult1 + 0x18) = (*reinterpret_cast<const uint8_t*>(callResult1 + 0x18) + 1);
        BSTArray_ForEach_IsSpellTypeTargetFunctor(callResult1, reinterpret_cast<uintptr_t>(&localState1));
        *reinterpret_cast<uint8_t*>(callResult1 + 0x18) = (*reinterpret_cast<const uint8_t*>(callResult1 + 0x18) - 1);
        const uint8_t value22 = localState1.value2;
        return static_cast<uint64_t>(static_cast<uint32_t>(value22));
    }
    return callResult1;
}
}   // namespace ns_MagicTarget_IsSpellTypeTarget

// @f4 0x140c6bab0  game/magic/MagicTarget.cpp:334
namespace ns_MagicTarget_IsLastEffect {
class MagicItem;

// The entry that carries the effect.  src: reasoned name
struct ActiveEffect
{
    uint8_t m_auGap00[0x50];  // 0x00
    EffectItem* pEffect;        // 0x50
};

// A reference-counted hit-manager object returned by the context.  src: reasoned name
struct RefObject
{
    uint8_t m_auGap00[0x18];  // 0x00
    uint8_t m_uRefCount;      // 0x18
};

// The per-object visitor state passed to the hit manager.  src: reasoned name
struct MagicTarget
{
    virtual void Slot0();
    virtual void AddTarget();
    virtual void GetTargetStatsObject();
    virtual void MagicTargetIsActor();
    virtual void IsInvulnerable();
    virtual void InvalidateCommandedActorEffect();
    virtual void CanAddActiveEffect();
    virtual RefObject* GetHitManager();

    uint8_t m_auGap08[0x20];  // 0x08
    bool IsLastEffect(void* target, ActiveEffect* entry);
};

// The filter state the hit manager walks with.  src: reasoned name
struct HitFilter
{
    void** m_ppTarget;      // 0x00
    ActiveEffect** m_ppEntry; // 0x08
    bool* m_pResult;        // 0x10
};

extern "C" bool EffectItem_IsUsageMonitorEffect(EffectItem* effect);
extern "C" void BSTArray_ForEach_lambda_fcde67ea(RefObject* hitManager, void** filter);

// Applies the entry's effect through the hit manager unless its settings match.
// src: reasoned name
bool MagicTarget::IsLastEffect(void* apSpell, ActiveEffect* apLastEffect)
{
    bool bislast = false;

    if (EffectItem_IsUsageMonitorEffect(apLastEffect->pEffect))
        return bislast;

    bislast = true;

    HitFilter filter;
    filter.m_ppTarget = &apSpell;
    filter.m_ppEntry = &apLastEffect;
    filter.m_pResult = &bislast;

    RefObject* hitManager = GetHitManager();

    if (hitManager != NULL)
    {
        ++hitManager->m_uRefCount;
        BSTArray_ForEach_lambda_fcde67ea(hitManager, (void**)&filter);
        --hitManager->m_uRefCount;
    }

    return bislast;
}
}   // namespace ns_MagicTarget_IsLastEffect

// @f4 0x140c6bb30  game/magic/MagicTarget.cpp:378
namespace ns_MagicTarget_IsEnchantmentTarget {
class EnchantmentItem;
class NiNode;

// src: RTTI and the TESForm base of the enchantable object
class TESBoundObject : public TESForm {};

// src: RTTI and the base relationship used by enchantment effects
class MagicItem : public TESBoundObject {};
class EnchantmentItem : public MagicItem {};

// src: PC_PDB_2019 GetFormEnchanting and RTTI
class TESEnchantableForm : public BaseFormComponent
{
public:
    EnchantmentItem* pFormEnchanting;
};


// src: reasoned from the empty-array sentinel and the shared array layout
template <class Item>
class EffectArray : public BSTArray<Item*, BSTArrayHeapAllocator>
{
public:
    BSTArrayConstIterator<Item*> begin() const { return this->size == 0 ? nullptr : static_cast<Item**>(this->data); }
    BSTArrayConstIterator<Item*> end() const { return this->size == 0 ? nullptr : static_cast<Item**>(this->data) + this->size; }

    template <class Visitor>
    void ForEach(const Visitor& visit)
    {
        auto item = begin();
        auto last = end();
        for (; item != last; ++item)
        {
            if (visit(*item))
                break;
        }
    }
};

// src: RTTI and the instance enchantment array returned by the virtual accessor
class TBO_InstanceData
{
public:
    virtual ~TBO_InstanceData();
    virtual void* GetKeywordData();
    virtual void DeleteKeywordData();
    virtual void CreateKeywordData();
    virtual void* GetBlockBashData();
    virtual void DeleteBlockBashData();
    virtual void CreateBlockBashData();
    virtual EffectArray<EnchantmentItem>* GetEnchantmentArray() const;
};

// src: PC_PDB_2019 GetInstanceData and GetEnchantment
class ExtraDataList
{
public:
    TBO_InstanceData* GetInstanceData() const;
    EnchantmentItem* GetEnchantment() const;
};


class ActiveEffectReferenceEffectController
{
public:
    virtual ~ActiveEffectReferenceEffectController();
    ActiveEffect* activeEffect;
    NiPoint3 explosionLocation;
    bool useExplosionLocation;
};

class ActiveEffect : public BSIntrusiveRefCounted
{
public:
    virtual ~ActiveEffect();
    ActiveEffectReferenceEffectController hitEffectController;
    BSSoundHandle persistentSound;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > caster;
    NiNode* sourceNode;
    MagicItem* pSpell;
    EffectItem* pEffect;
    MagicTarget* pTarget;
    TESBoundObject* pSource;
};

// src: PC_PDB_2019 ActiveEffectList and the iteration counter used during traversal
class ActiveEffectList
{
public:
    EffectArray<ActiveEffect> effects;
    unsigned char iterationDepth;
};

// src: MagicTarget virtual layout and the active-effect traversal
class MagicTarget
{
public:
    virtual ~MagicTarget();
    virtual void AddTarget();
    virtual void GetTargetStatsObject();
    virtual void MagicTargetIsActor();
    virtual void IsInvulnerable();
    virtual void InvalidateCommandedActorEffect();
    virtual void BeforeEffectTraversal();
    virtual ActiveEffectList* GetActiveEffectList();
};

// src: reasoned from the enchantment callback's captures
struct EnchantmentVisitor
{
    MagicTarget* target;
    bool* found;
    TESBoundObject** source;
};

void MagicTarget_lambda_8cf0d581_operator_call(const EnchantmentVisitor* visitor, EnchantmentItem* enchantment);

// src: PC_PDB_2019 0x140c6bb30
bool MagicTarget_IsEnchantmentTarget(MagicTarget* target, TESBoundObject* apEnchantmentSource, ExtraDataList* apExtra)
{
    bool bfound = false;
    if (apEnchantmentSource != nullptr)
    {
        TBO_InstanceData* instanceData;
        if (apExtra != nullptr)
            instanceData = apExtra->GetInstanceData();
        else
            instanceData = nullptr;

        const EnchantmentVisitor visitor = { target, &bfound, &apEnchantmentSource };
        auto isEnchantmentActive = [target, &bfound, &apEnchantmentSource](EnchantmentItem* enchantment) {
            if (enchantment != nullptr)
            {
                ActiveEffectList* effectList = reinterpret_cast<MagicTarget*>(target)->GetActiveEffectList();
                if (effectList != nullptr)
                {
                    ++effectList->iterationDepth;
                    auto effect = effectList->effects.begin();
                    auto last = effectList->effects.end();
                    for (; effect != last; ++effect)
                    {
                        ActiveEffect* activeEffect = *effect;
                        bfound = activeEffect != nullptr && activeEffect->pSpell == enchantment &&
                                 (*effect)->pSource == apEnchantmentSource;
                        if (bfound)
                            break;
                    }
                    --effectList->iterationDepth;
                }
            }
            return bfound;
        };

        TESEnchantableForm* form = dynamic_cast<TESEnchantableForm*>(apEnchantmentSource);
        if (form != nullptr)
        {
            if (instanceData != nullptr || (apExtra != nullptr && (instanceData = apExtra->GetInstanceData()) != nullptr))
            {
                EffectArray<EnchantmentItem>* enchantments = instanceData->GetEnchantmentArray();
                if (enchantments != nullptr)
                    enchantments->ForEach(isEnchantmentActive);
            }

            EnchantmentItem* enchantment = form->pFormEnchanting;
            if (enchantment == nullptr && apExtra != nullptr)
                enchantment = apExtra->GetEnchantment();
            MagicTarget_lambda_8cf0d581_operator_call(&visitor, enchantment);
        }
    }
    return bfound;
}
}   // namespace ns_MagicTarget_IsEnchantmentTarget

// @f4 0x140c6bd20  game/magic/MagicTarget.cpp:407
namespace ns_MagicTarget_HasEffect {

class ActiveEffectList : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    uint32_t unknown14;
    uint8_t traversalCount;

    ActiveEffect** begin() const
    {
        return !size ? nullptr : static_cast<ActiveEffect**>(data);
    }

    ActiveEffect** end() const
    {
        return !size ? nullptr : static_cast<ActiveEffect**>(data) + size;
    }
};

class MagicTarget
{
public:
    virtual ~MagicTarget();
    virtual void AddTarget();
    virtual void GetTargetStatsObject();
    virtual void MagicTargetIsActor();
    virtual void IsInvulnerable();
    virtual void InvalidateCommandedActorEffect();
    virtual void CanAddActiveEffect();
    virtual ActiveEffectList* GetActiveEffectList();

    bool HasEffect(const EffectSetting* apSetting);
};


// src: PC_PDB_2019 0x140c6bd20
bool MagicTarget::HasEffect(const EffectSetting* apSetting)
{
    bool found = false;
    ActiveEffectList* effects = GetActiveEffectList();
    if (effects) {
        ++effects->traversalCount;
        enum VisitResult { Continue, Stop };
        auto visit = [&found, apSetting](ActiveEffect* effect) {
            found = effect && effect->QEffectSetting() == apSetting;
            return found ? Stop : Continue;
        };
        for (ActiveEffect* effect : *effects) {
            if (visit(effect) == Stop)
                break;
        }
        --effects->traversalCount;
    }
    return found;
}
}   // namespace ns_MagicTarget_HasEffect

// @f4 0x140c6be60  game/magic/MagicTarget.cpp:487
namespace ns_MagicTarget_HasHostileEffect {
struct CapturedQueryArgument {
  bool *result;
  void **argument;
};
extern void BSTArray_ForEach_lambda_777eb10d(void *processor,
                          const CapturedQueryArgument *capture);
// src: reasoned — runs a captured query while tracking the processor's
// recursion depth.
bool RunCapturedProcessorQuery(void *owner, void *apCaster) {
  bool result = false;
  CapturedQueryArgument capture = {&result, &apCaster};
  typedef void *(*GetProcessor)(void *);
  GetProcessor *methods = *static_cast<GetProcessor **>(owner);
  void *processor = methods[7](owner);
  if (processor) {
    uint8_t *depth = static_cast<uint8_t *>(processor) + 0x18;
    ++*depth;
    BSTArray_ForEach_lambda_777eb10d(processor, &capture);
    --*depth;
  }
  return result;
}
}   // namespace ns_MagicTarget_HasHostileEffect

// @f4 0x140c6bec0  game/magic/MagicTarget.cpp:1731
namespace ns_MagicTarget_IsTakingHealthDamageFromActiveEffect {
class ActiveEffect;

class ActiveEffectList : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    uint32_t unknown14;
    uint8_t traversalCount;

    ActiveEffect** begin() const
    {
        return !size ? nullptr : static_cast<ActiveEffect**>(data);
    }

    ActiveEffect** end() const
    {
        return !size ? nullptr : static_cast<ActiveEffect**>(data) + size;
    }
};

class MagicTarget
{
public:
    virtual ~MagicTarget();
    virtual void AddTarget();
    virtual void GetTargetStatsObject();
    virtual void MagicTargetIsActor();
    virtual void IsInvulnerable();
    virtual void InvalidateCommandedActorEffect();
    virtual void CanAddActiveEffect();
    virtual ActiveEffectList* GetActiveEffectList();

    bool IsTakingHealthDamageFromActiveEffect();
};

class ActiveEffect
{
public:
    virtual ~ActiveEffect();
    virtual void AdjustForPerks();
    virtual void OnAdd();
    virtual void OnRemove();
    virtual void GetVisualsTarget();
    virtual void Update();
    virtual void EvaluateConditions();
    virtual void EvaluateActiveStatus();
    virtual bool IsTakingHealthDamage();

    uint64_t unknown08, unknown10, unknown18, unknown20, unknown28;
    uint64_t unknown30, unknown38, unknown40, unknown48, unknown50;
    uint64_t unknown58, unknown60, unknown68, unknown70, unknown78;
    uint32_t fMagnitude;
    uint32_t flags;

    bool IsActive() const
    {
        return static_cast<uint8_t>(~(flags >> 15)) & 1;
    }
};

// src: PC_PDB_2019 0x140c6bec0
bool MagicTarget::IsTakingHealthDamageFromActiveEffect()
{
    bool takingHealthDamage = false;
    ActiveEffectList* effects = GetActiveEffectList();
    if (effects) {
        ++effects->traversalCount;
        enum VisitResult { Continue, Stop };
        auto visit = [&takingHealthDamage](ActiveEffect* effect) {
            takingHealthDamage = effect && effect->IsActive() && effect->IsTakingHealthDamage();
            return takingHealthDamage ? Stop : Continue;
        };
        for (ActiveEffect* effect : *effects) {
            if (visit(effect) == Stop)
                break;
        }
        --effects->traversalCount;
    }
    return takingHealthDamage;
}
}   // namespace ns_MagicTarget_IsTakingHealthDamageFromActiveEffect

// @f4 0x140c6bf70  game/magic/MagicTarget.cpp:1743
namespace ns_MagicTarget_IsTakingRadDamageFromActiveEffect {
class ActiveEffect;

class ActiveEffectList : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    uint32_t unknown14;
    uint8_t traversalCount;

    ActiveEffect** begin() const
    {
        return !size ? nullptr : static_cast<ActiveEffect**>(data);
    }

    ActiveEffect** end() const
    {
        return !size ? nullptr : static_cast<ActiveEffect**>(data) + size;
    }
};

class MagicTarget
{
public:
    virtual ~MagicTarget();
    virtual void AddTarget();
    virtual void GetTargetStatsObject();
    virtual void MagicTargetIsActor();
    virtual void IsInvulnerable();
    virtual void InvalidateCommandedActorEffect();
    virtual void CanAddActiveEffect();
    virtual ActiveEffectList* GetActiveEffectList();

    bool IsTakingRadDamageFromActiveEffect();
};

class ActiveEffect
{
public:
    virtual ~ActiveEffect();
    virtual void AdjustForPerks();
    virtual void OnAdd();
    virtual void OnRemove();
    virtual void GetVisualsTarget();
    virtual void Update();
    virtual void EvaluateConditions();
    virtual void EvaluateActiveStatus();
    virtual void IsCausingHealthDamage();
    virtual bool IsTakingRadDamage();

    uint64_t unknown08, unknown10, unknown18, unknown20, unknown28;
    uint64_t unknown30, unknown38, unknown40, unknown48, unknown50;
    uint64_t unknown58, unknown60, unknown68, unknown70, unknown78;
    uint32_t fMagnitude;
    uint32_t flags;

    bool IsActive() const
    {
        return static_cast<uint8_t>(~(flags >> 15)) & 1;
    }
};

// src: PC_PDB_2019 0x140c6bf70
bool MagicTarget::IsTakingRadDamageFromActiveEffect()
{
    bool takingRadDamage = false;
    ActiveEffectList* effects = GetActiveEffectList();
    if (effects) {
        ++effects->traversalCount;
        enum VisitResult { Continue, Stop };
        auto visit = [&takingRadDamage](ActiveEffect* effect) {
            takingRadDamage = effect && effect->IsActive() && effect->IsTakingRadDamage();
            return takingRadDamage ? Stop : Continue;
        };
        for (ActiveEffect* effect : *effects) {
            if (visit(effect) == Stop)
                break;
        }
        --effects->traversalCount;
    }
    return takingRadDamage;
}
}   // namespace ns_MagicTarget_IsTakingRadDamageFromActiveEffect

// @f4 0x140c6c020  game/magic/MagicTarget.cpp:505
namespace ns_MagicTarget_GetEffectMagnitude {


template <class T>
struct BSTSmartPointer
{
    T* pObject;
    T* get() const { return pObject; }
    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }
};

template <class T>
struct BSTArray : BSTArrayHeapAllocator, BSTArrayBase
{
    T* begin() { return size == 0 ? 0 : (T*)data; }
    T* end() { return size == 0 ? 0 : (T*)data + size; }
};

class ActiveEffectList
{
public:
    BSTArray<BSTSmartPointer<ActiveEffect> > DataA;
    unsigned char ucIterating;
};

class MagicTarget
{
public:
    virtual void Slot00();
    virtual void AddTarget();
    virtual void GetTargetStatsObject();
    virtual void MagicTargetIsActor();
    virtual void IsInvulnerable();
    virtual void InvalidateCommandedActorEffect();
    virtual void CanAddActiveEffect();
    virtual ActiveEffectList* GetActiveEffectList();

    float GetEffectMagnitude(const EffectSetting* apSetting);
};

// src: PC_PDB_2019 0x140c6c020
float MagicTarget::GetEffectMagnitude(const EffectSetting* apSetting)
{
    float fMagnitude = 0.0f;
    ActiveEffectList* list = GetActiveEffectList();
    if (list)
    {
        ++list->ucIterating;
        BSTSmartPointer<ActiveEffect>* it = list->DataA.begin();
        BSTSmartPointer<ActiveEffect>* last = list->DataA.end();
        for (; it != last; ++it)
        {
            if (it->get() && it->get()->QEffectSetting() == apSetting)
            {
                fMagnitude = it->get()->GetMagnitude();
                break;
            }
        }
        --list->ucIterating;
    }
    return fMagnitude;
}
}   // namespace ns_MagicTarget_GetEffectMagnitude

// @f4 0x140c6c0c0  game/magic/MagicTarget.cpp:526
namespace ns_MagicTarget_GetUsageMonitorEffectMagnitude {
// addr: 0x140c6c0c0
// src: reasoned; PC_PDB_2019 0x140c6c0c0 (MagicTarget GetUsageMonitorEffectMagnitude, param apSpell)

class MagicItem;

void* MagicItem_GetUsageMonitorEffect(void* apSpell);

class EffectItem;
class ActiveEffect {
public:
    float ActiveEffect_GetMagnitude() const;
    uint8_t pad00[0x50];
    EffectItem* pSource;
};

template <class T>
class EffectArray {
public:
    T* pData;
    uint32_t uiCapacity;
    uint32_t pad0c;
    uint32_t uiSize;
};

class ActiveEffectList {
public:
    EffectArray<ActiveEffect*> effects;
    uint8_t cIterating;
};

class MagicTarget {
public:
    virtual void V00();
    virtual void AddTarget();
    virtual void GetTargetStatsObject();
    virtual void MagicTargetIsActor();
    virtual void IsInvulnerable();
    virtual void InvalidateCommandedActorEffect();
    virtual void CanAddActiveEffect();
    virtual ActiveEffectList* GetActiveEffectList();
    bool MagicTarget_IsSpellTarget(MagicItem* apSpell);
    float MagicTarget_GetUsageMonitorEffectMagnitude(MagicItem* apSpell);
};

float MagicTarget::MagicTarget_GetUsageMonitorEffectMagnitude(MagicItem* apSpell)
{
    float fMagnitude = 0.0f;
    if (apSpell) {
        void* pIdentity = MagicItem_GetUsageMonitorEffect(apSpell);
        if (pIdentity && MagicTarget_IsSpellTarget(apSpell)) {
            ActiveEffectList* pList = GetActiveEffectList();
            if (pList) {
                ++pList->cIterating;
                ActiveEffect** pIt = pList->effects.uiSize == 0 ? 0 : pList->effects.pData;
                ActiveEffect** pEnd = pList->effects.uiSize == 0 ? 0 : pList->effects.pData + pList->effects.uiSize;
                for (; pIt != pEnd; ++pIt) {
                    ActiveEffect* pEffect = *pIt;
                    if (pEffect && pEffect->pSource == pIdentity) {
                        fMagnitude += pEffect->ActiveEffect_GetMagnitude();
                    }
                }
                --pList->cIterating;
            }
        }
    }
    return fMagnitude;
}
}   // namespace ns_MagicTarget_GetUsageMonitorEffectMagnitude

// @f4 0x140c6c1a0  game/magic/MagicTarget.cpp:1814
namespace ns_MagicTarget_HandleAddActiveEffect {
// addr: 0x140c6c1a0
// src: public name MagicTarget::HandleAddActiveEffect, PC_PDB_2019 0x140c6c1a0

struct MagicTarget;

struct ActiveEffect {
    virtual void V00();
    virtual void AdjustForPerks();
    virtual void SetTarget(MagicTarget* apTarget);
};

struct LocalActiveEffectList {
    ActiveEffect** pData;
    unsigned int uiCapacity;
    unsigned int uiPad;
    unsigned int uiSize;
};

struct ActiveEffectPtr {
    ActiveEffect* p;
};

struct MagicTarget {
    virtual void V00();
    virtual void AddTarget();
    virtual void GetTargetStatsObject();
    virtual void MagicTargetIsActor();
    virtual void IsInvulnerable();
    virtual void InvalidateCommandedActorEffect();
    virtual void CanAddActiveEffect();
    virtual LocalActiveEffectList* GetActiveEffectList();
    virtual void CheckResistance();
    virtual void OnEffectAdded(ActiveEffect* apEffect);
    void HandleAddActiveEffect(ActiveEffectPtr& arspEffect);
};

// ActiveEffectList::Insert
extern void ActiveEffectList_Insert(LocalActiveEffectList* apList, ActiveEffect& arEffect);

void MagicTarget::HandleAddActiveEffect(ActiveEffectPtr& arspEffect) {
    if (arspEffect.p) {
        arspEffect.p->SetTarget(this);
        LocalActiveEffectList* pList = GetActiveEffectList();
        if (pList) {
            ActiveEffect* pEffect = arspEffect.p;
            unsigned int uiIndex = 0xFFFFFFFF;
            for (unsigned int i = 0; i < pList->uiSize && uiIndex == 0xFFFFFFFF; ++i) {
                if (pList->pData[i] == pEffect) {
                    uiIndex = i;
                }
            }
            if (!(uiIndex < pList->uiSize)) {
                ActiveEffectList_Insert(pList, *pEffect);
            }
        }
        OnEffectAdded(arspEffect.p);
    }
}
}   // namespace ns_MagicTarget_HandleAddActiveEffect

// @f4 0x140c6c230  game/magic/MagicTarget.cpp:1837
namespace ns_MagicTarget_HandleRemoveActiveEffect {
struct ActiveEffectList;
class MagicTarget;

// Active effect: virtual slots through OnRemove (slot 3).  src: PDB 1.10.155
class ActiveEffect
{
public:
    virtual ~ActiveEffect() = 0;
    virtual void AdjustForPerks(void* apTarget, MagicTarget* apMagicTarget) = 0;
    virtual void OnAdd(MagicTarget* apTarget) = 0;
    virtual void OnRemove() = 0;
};

// Magic target interface; virtual slots through EffectRemoved (slot 10).  src: PDB 1.10.155
class MagicTarget
{
public:
    struct AddTargetData;

    virtual ~MagicTarget() = 0;
    virtual bool AddTarget(AddTargetData* apData) = 0;
    virtual void* GetTargetStatsObject() = 0;
    virtual bool MagicTargetIsActor() = 0;
    virtual bool IsInvulnerable() = 0;
    virtual void InvalidateCommandedActorEffect(ActiveEffect* apEffect) = 0;
    virtual bool CanAddActiveEffect() = 0;
    virtual ActiveEffectList* GetActiveEffectList() = 0;
    virtual float CheckResistance(const void* apSpell, void* apEffect, void* apSource) = 0;
    virtual void EffectAdded(ActiveEffect* apEffect) = 0;
    virtual void EffectRemoved(ActiveEffect* apEffect) = 0;
};

// Intrusive smart pointer holding the raw effect pointer.  src: PDB 1.10.155
struct ActiveEffectSmartPointer
{
    ActiveEffect* pPtr;
};

// ActiveEffectList::Remove
void ActiveEffectList_Remove(ActiveEffectList* apList, ActiveEffect* apEffect);

// MagicTarget::HandleRemoveActiveEffect  src: PDB 1.10.155
void MagicTarget_HandleRemoveActiveEffect(MagicTarget* apTarget, const ActiveEffectSmartPointer* arspEffect)
{
    ActiveEffect* pEffect = arspEffect->pPtr;
    if (pEffect != nullptr)
    {
        ActiveEffectList* pEffectList = apTarget->GetActiveEffectList();
        if (pEffectList != nullptr)
        {
            apTarget->EffectRemoved(pEffect);
            pEffect->OnRemove();
            ActiveEffectList_Remove(pEffectList, pEffect);
        }
    }
}
}   // namespace ns_MagicTarget_HandleRemoveActiveEffect

// @f4 0x140c6c290  game/magic/MagicTarget.cpp:1847
namespace ns_MagicTarget_HandleTransferEffect {
extern "C" void ActiveEffectList_Insert(void* self, void* arg);
extern "C" void ActiveEffectList_Remove(void* self, void* arg);

struct MagicTarget {
    void* vtable;
};

struct Cls_b {
    void* vtable;
};

struct Cls_c {
    uint8_t unk00[0x58];
    void* unk58;
    uint8_t unk60[0x24];
    uint32_t unk84;
};

extern "C" void MagicTarget_HandleTransferEffect(MagicTarget* self, Cls_b** arspEffect, Cls_b* arNewTarget)
{
    void** vtbl = *reinterpret_cast<void***>(self);
    void* rsi = reinterpret_cast<void*(*)(MagicTarget*)>(vtbl[7])(self);
    void** vtbl2 = *reinterpret_cast<void***>(arNewTarget);
    void* rax = reinterpret_cast<void*(*)(Cls_b*)>(vtbl2[7])(arNewTarget);
    Cls_c* rbx = *reinterpret_cast<Cls_c**>(arspEffect);
    if (rsi != nullptr && rax != nullptr && rbx != nullptr) {
        rbx->unk84 &= 0xbfffffffU;
        ActiveEffectList_Insert(rax, rbx);
        ActiveEffectList_Remove(rsi, rbx);
        rbx->unk58 = arNewTarget;
    }
}
}   // namespace ns_MagicTarget_HandleTransferEffect

// @f4 0x140c6c310  game/magic/MagicTarget.cpp:545
namespace ns_MagicTarget_IPostCreationModification_dtor {
// The destructor of MagicTarget::IPostCreationModification: an empty body, so it only sets the class's own vtable.  src: RTTI (the vtable it stores)

namespace MagicTarget {
// src: RTTI
class IPostCreationModification {
public:
    virtual ~IPostCreationModification();
};
}

MagicTarget::IPostCreationModification::~IPostCreationModification()
{
}
}   // namespace ns_MagicTarget_IPostCreationModification_dtor

// @f4 0x140c6c330  game/magic/MagicTarget.cpp:173
namespace ns_MagicTarget_ResultsCollector_ReportResults {
// src: PC_PDB_2019 0x140c6c330
class Actor;
class MagicItem;
class MagicTarget;

class TESObjectREFR {
public:
    char pad[0xe0];
    TESForm* baseForm;                 // +0xe0
    char const* GetBaseFullName() const;  // ?GetBaseFullName@TESObjectREFR@@QEBAPEBDXZ
};

class Actor : public TESObjectREFR {
};

class TESFullName {
public:
    static unsigned int GetFullNameLength(TESForm* form);  // ?GetFullNameLength@TESFullName@@SAIPEAVTESForm@@@Z
};

namespace SendHUDMessage {
    void ShowHUDMessage(char const* a1, char const* a2, bool a3, bool a4);  // ?ShowHUDMessage@SendHUDMessage@@YAXPEBD0_N1@Z
}
using SendHUDMessage::ShowHUDMessage;

int FormatTextBuffer(char* buffer, unsigned __int64 size, char const* format, ...);  // ?FormatTextBuffer@@YAHPEAD_KPEBDZZ

extern "C" {
    extern Actor* TESObjectREFR_pPlayerRefr;
    extern char const* sMagicEffectNotApplied_uValue_str;
}

class SpellExt {
public:
    virtual void unused0();
    virtual void unused1();
    virtual void unused2();
    virtual void unused3();
    virtual void unused4();
    virtual void unused5();
    virtual void unused6();
    virtual int Check();
    virtual char const* GetName();
};

class MagicItem {
public:
    virtual void unused000();
    virtual void unused001();
    virtual void unused002();
    virtual void unused003();
    virtual void unused004();
    virtual void unused005();
    virtual void unused006();
    virtual void unused007();
    virtual void unused008();
    virtual void unused009();
    virtual void unused010();
    virtual void unused011();
    virtual void unused012();
    virtual void unused013();
    virtual void unused014();
    virtual void unused015();
    virtual void unused016();
    virtual void unused017();
    virtual void unused018();
    virtual void unused019();
    virtual void unused020();
    virtual void unused021();
    virtual void unused022();
    virtual void unused023();
    virtual void unused024();
    virtual void unused025();
    virtual void unused026();
    virtual void unused027();
    virtual void unused028();
    virtual void unused029();
    virtual void unused030();
    virtual void unused031();
    virtual void unused032();
    virtual void unused033();
    virtual void unused034();
    virtual void unused035();
    virtual void unused036();
    virtual void unused037();
    virtual void unused038();
    virtual void unused039();
    virtual void unused040();
    virtual void unused041();
    virtual void unused042();
    virtual void unused043();
    virtual void unused044();
    virtual void unused045();
    virtual void unused046();
    virtual void unused047();
    virtual void unused048();
    virtual void unused049();
    virtual void unused050();
    virtual void unused051();
    virtual void unused052();
    virtual void unused053();
    virtual void unused054();
    virtual void unused055();
    virtual void unused056();
    virtual void unused057();
    virtual void unused058();
    virtual void unused059();
    virtual void unused060();
    virtual void unused061();
    virtual void unused062();
    virtual void unused063();
    virtual void unused064();
    virtual void unused065();
    virtual void unused066();
    virtual void unused067();
    virtual void unused068();
    virtual void unused069();
    virtual void unused070();
    virtual void unused071();
    virtual void unused072();
    virtual void unused073();
    virtual void unused074();
    virtual void unused075();
    virtual void unused076();
    virtual void unused077();
    virtual void unused078();
    virtual void unused079();
    virtual void unused080();
    virtual void unused081();
    virtual void unused082();
    virtual void unused083();
    virtual void unused084();
    virtual void unused085();
    virtual void unused086();
    virtual void unused087();
    virtual void unused088();
    virtual void unused089();
    virtual void unused090();
    virtual void unused091();
    virtual void unused092();
    virtual void unused093();
    virtual void unused094();
    virtual void unused095();
    virtual void unused096();
    virtual void unused097();
    virtual void unused098();
    virtual void unused099();
    virtual void unused100();
    virtual void unused101();
    virtual void unused102();
    virtual int NeedCheck();
    virtual void unused104();
    virtual void unused105();
    virtual void unused106();
    virtual int GetStatus();
    char pad[0x60];                    // +8 .. +0x67
    SpellExt ext;                      // +0x68
};

class MagicTarget {
public:
    Actor* GetTargetAsActor();         // ?GetTargetAsActor@MagicTarget@@QEAAPEAVActor@@XZ

    class ResultsCollector {
    public:
        MagicTarget* pTarget;          // +0
        Actor* pCaster;                // +8
        MagicItem* pSpell;             // +0x10
        unsigned short usImmunities;   // +0x18
        unsigned short usNonTrivials;  // +0x1a

        void ReportResults();
    };
};

void MagicTarget::ResultsCollector::ReportResults()
{
    if (!pCaster) return;
    if (!pTarget) return;
    if (!pSpell) return;
    if (pCaster != TESObjectREFR_pPlayerRefr) return;

    if (!pSpell->ext.Check()) return;
    if (pSpell->NeedCheck() == 0) {
        if (pSpell->GetStatus() == 1) return;
    }

    if (usImmunities == 0) return;
    if (usImmunities != usNonTrivials) return;

    Actor* actor = pTarget->GetTargetAsActor();
    if (!actor) return;
    if (TESFullName::GetFullNameLength(actor->baseForm) == 0) return;

    char msg[0x400];
    msg[0] = 0;
    MagicItem* spell = pSpell;
    SpellExt* ext = &spell->ext;
    char const* format = sMagicEffectNotApplied_uValue_str;
    char const* spellName = ext->GetName();
    char const* name = actor->GetBaseFullName();
    FormatTextBuffer(msg, 0x400, format, name, spellName);
    if (msg[0] == 0) return;
    ShowHUDMessage(msg, 0, true, true);
}
}   // namespace ns_MagicTarget_ResultsCollector_ReportResults

// @f4 0x140c6c470  game/magic/MagicTarget.cpp:672
namespace ns_MagicTarget_AddTargetData_CheckAddEffect {
// src: PDB 1.10.155

class ActorValueInfo;
class TESObjectREFR;
class EffectItem;
class EffectSetting;

class EffectSetting
{
public:
    bool CheckConditions(TESObjectREFR* caster, TESObjectREFR* target);
    const ActorValueInfo* GetResistanceVariable() const;

    unsigned char unk_000[0x1A8];
    TESConditionItem* Conditions_pHead;
};

class TESObjectREFR
{
public:
    unsigned char unk_000[0x43C];
    unsigned int flags;
};

class EffectItem
{
public:
    virtual void unk_00();
    virtual void AddTarget();
    virtual TESObjectREFR* GetCaster();
    virtual void MagicTargetIsActor();
    virtual bool IsHostile();
};

class Effect : public EffectItem
{
public:
    unsigned int GetHostileFlag() const;

    unsigned char unk_008[0x8];
    EffectSetting* effectSetting;
};

namespace ActiveEffectFactory
{
struct CheckTargetArgs
{
    EffectItem* item;
    TESObjectREFR* target;
    unsigned char unk_010[0x18];
    unsigned char unk_028;
};

bool CheckTargetOverride(EffectItem* item, CheckTargetArgs& args);
}  // namespace ActiveEffectFactory

float GetAdjustedNonnegativeAmount(const void* effect, void* target);

extern TESObjectREFR* TESObjectREFR_pPlayerRefr;  // PlayerCharacter::Singleton

struct AddTargetCounter
{
    unsigned char unk_000[0x18];
    unsigned short unk_018;
    unsigned short unk_01A;
};

class MagicTarget
{
public:
    struct AddTargetData
    {
        unsigned char unk_000[0x10];
        Effect* effect;
        unsigned char unk_018[0x10];
        AddTargetCounter* counter;

        bool CheckAddEffect(ActiveEffectFactory::CheckTargetArgs& args, float magnitude);
    };
};

bool MagicTarget::AddTargetData::CheckAddEffect(ActiveEffectFactory::CheckTargetArgs& arArgs, float afResistance)
{
    TESObjectREFR* caster = arArgs.item->GetCaster();
    bool magnitudePositive = afResistance > 0.0f;

    if (arArgs.target)
    {
        if (arArgs.unk_028)
            arArgs.target->flags |= 0x40000000;
        else
            arArgs.target->flags &= 0xBFFFFFFF;
    }

    bool conditionsMet = !this->effect->effectSetting->Conditions_pHead
        || this->effect->effectSetting->CheckConditions(caster, arArgs.target);

    if (arArgs.target)
        arArgs.target->flags &= 0xBFFFFFFF;

    if (this->counter)
    {
        if (GetAdjustedNonnegativeAmount(this->effect, arArgs.target) > 0.0f)
        {
            if (!conditionsMet && caster != TESObjectREFR_pPlayerRefr)
            {
                ++this->counter->unk_018;
            }
            else if (!magnitudePositive)
            {
                Effect* effect = this->effect;
                EffectSetting* setting = effect->effectSetting;

                if (setting->GetResistanceVariable())
                    ++this->counter->unk_018;
            }

            ++this->counter->unk_01A;
        }
    }

    if (magnitudePositive)
    {
        if (!arArgs.item->IsHostile() || !(unsigned char)this->effect->GetHostileFlag())
        {
            if (conditionsMet && ActiveEffectFactory::CheckTargetOverride(this->effect, arArgs))
                return true;
        }
    }

    return false;
}
}   // namespace ns_MagicTarget_AddTargetData_CheckAddEffect

// @f4 0x140c6c5e0  game/magic/MagicTarget.cpp:552
namespace ns_MagicTarget_AddTarget {
extern unsigned BSUntypedPointerHandle_21_5_hNull;
template <int Bits, int Age> class BSUntypedPointerHandle {
public:
  unsigned uiHandle;
  BSUntypedPointerHandle() : uiHandle(BSUntypedPointerHandle_21_5_hNull) {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &other)
      : uiHandle(other.uiHandle) {}
};
template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H {
public:
  BSPointerHandle() {}
  BSPointerHandle(const H &aHandle) : H(aHandle) {}
};

class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long uiRefCount;
  void IncRefCount() throw() { _InterlockedIncrement(&uiRefCount); }
  void DecRefCount() throw() {
    if (!(_InterlockedDecrement(&uiRefCount) & 0x3ff))
      DeleteThis();
  }
};
template <class T> class NiPointer {
public:
  T *pObject;
  NiPointer() : pObject(0) {}
  ~NiPointer() throw() {
    if (pObject)
      pObject->DecRefCount();
  }
  NiPointer &operator=(T *apObject) throw() {
    T *pold = pObject;
    if (pold != apObject) {
      if (apObject)
        apObject->IncRefCount();
      pObject = apObject;
      if (pold)
        pold->DecRefCount();
    }
    return *this;
  }
  operator T *() const { return pObject; }
  T *operator->() const { return pObject; }
};

template <class Handle> class BSPointerHandleManager {
public:
  struct Entry {
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
  };
};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry
    BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(const BSPointerHandle<T> &aHandle,
                              NiPointer<T> &spSmartPointerOut) throw();
};
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    const BSPointerHandle<T> &aHandle,
    NiPointer<T> &spSmartPointerOut) throw() {
  const unsigned int iBits = aHandle.uiHandle;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry &rEntry =
        BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) ||
        (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (static_cast<unsigned int>(spSmartPointerOut.pObject->uiRefCount) >>
         11) != iIndex) {
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.pObject != 0;
}

template <class T> class BSPointerHandleSmartPointer : public NiPointer<T> {
public:
  BSPointerHandleSmartPointer(BSPointerHandle<T> aHandle) throw() {
    BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(aHandle,
                                                                       *this);
  }
};

class TESFileArray;
class TESForm {
public:
  virtual ~TESForm();
  TESFileArray* sourceFiles;
  unsigned formFlags;
  unsigned formID;
  char formState[8];
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  BSPointerHandle<TESObjectREFR> GetHandle() throw();
};
class ActorValueInfo;
class MagicItem;
class EffectItem;
class Actor : public TESObjectREFR {
public:
  virtual void UnkA001();
  virtual void UnkA002();
  virtual void UnkA003();
  virtual void UnkA004();
  virtual void UnkA005();
  virtual void UnkA006();
  virtual void UnkA007();
  virtual void UnkA008();
  virtual void UnkA009();
  virtual void UnkA00a();
  virtual void UnkA00b();
  virtual void UnkA00c();
  virtual void UnkA00d();
  virtual void UnkA00e();
  virtual void UnkA00f();
  virtual void UnkA010();
  virtual void UnkA011();
  virtual void UnkA012();
  virtual void UnkA013();
  virtual void UnkA014();
  virtual void UnkA015();
  virtual void UnkA016();
  virtual void UnkA017();
  virtual void UnkA018();
  virtual void UnkA019();
  virtual void UnkA01a();
  virtual void UnkA01b();
  virtual void UnkA01c();
  virtual void UnkA01d();
  virtual void UnkA01e();
  virtual void UnkA01f();
  virtual void UnkA020();
  virtual void UnkA021();
  virtual void UnkA022();
  virtual void UnkA023();
  virtual void UnkA024();
  virtual void UnkA025();
  virtual void UnkA026();
  virtual void UnkA027();
  virtual void UnkA028();
  virtual void UnkA029();
  virtual void UnkA02a();
  virtual void UnkA02b();
  virtual void UnkA02c();
  virtual void UnkA02d();
  virtual void UnkA02e();
  virtual void UnkA02f();
  virtual void UnkA030();
  virtual void UnkA031();
  virtual void UnkA032();
  virtual void UnkA033();
  virtual void UnkA034();
  virtual void UnkA035();
  virtual void UnkA036();
  virtual void UnkA037();
  virtual void UnkA038();
  virtual void UnkA039();
  virtual void UnkA03a();
  virtual void UnkA03b();
  virtual void UnkA03c();
  virtual void UnkA03d();
  virtual void UnkA03e();
  virtual void UnkA03f();
  virtual void UnkA040();
  virtual void UnkA041();
  virtual void UnkA042();
  virtual void UnkA043();
  virtual void UnkA044();
  virtual void UnkA045();
  virtual void UnkA046();
  virtual void UnkA047();
  virtual void UnkA048();
  virtual void UnkA049();
  virtual void UnkA04a();
  virtual void UnkA04b();
  virtual void UnkA04c();
  virtual void UnkA04d();
  virtual void UnkA04e();
  virtual void UnkA04f();
  virtual void UnkA050();
  virtual void UnkA051();
  virtual void UnkA052();
  virtual void UnkA053();
  virtual void UnkA054();
  virtual void UnkA055();
  virtual void UnkA056();
  virtual void UnkA057();
  virtual void UnkA058();
  virtual void UnkA059();
  virtual void UnkA05a();
  virtual void UnkA05b();
  virtual void UnkA05c();
  virtual void UnkA05d();
  virtual void UnkA05e();
  virtual void UnkA05f();
  virtual void UnkA060();
  virtual void UnkA061();
  virtual void UnkA062();
  virtual void UnkA063();
  virtual void UnkA064();
  virtual void UnkA065();
  virtual void UnkA066();
  virtual void UnkA067();
  virtual void UnkA068();
  virtual void UnkA069();
  virtual void UnkA06a();
  virtual void UnkA06b();
  virtual void UnkA06c();
  virtual void UnkA06d();
  virtual void UnkA06e();
  virtual void UnkA06f();
  virtual void UnkA070();
  virtual void UnkA071();
  virtual void UnkA072();
  virtual void UnkA073();
  virtual void UnkA074();
  virtual void UnkA075();
  virtual void UnkA076();
  virtual void UnkA077();
  virtual void UnkA078();
  virtual void UnkA079();
  virtual void UnkA07a();
  virtual void UnkA07b();
  virtual void UnkA07c();
  virtual void UnkA07d();
  virtual void UnkA07e();
  virtual void UnkA07f();
  virtual void UnkA080();
  virtual void UnkA081();
  virtual void UnkA082();
  virtual void UnkA083();
  virtual void UnkA084();
  virtual void UnkA085();
  virtual void UnkA086();
  virtual void UnkA087();
  virtual void UnkA088();
  virtual void UnkA089();
  virtual void UnkA08a();
  virtual void UnkA08b();
  virtual void UnkA08c();
  virtual void UnkA08d();
  virtual void UnkA08e();
  virtual void UnkA08f();
  virtual void UnkA090();
  virtual void UnkA091();
  virtual void UnkA092();
  virtual void UnkA093();
  virtual void UnkA094();
  virtual void UnkA095();
  virtual void UnkA096();
  virtual void UnkA097();
  virtual void UnkA098();
  virtual void UnkA099();
  virtual void UnkA09a();
  virtual void UnkA09b();
  virtual void UnkA09c();
  virtual void UnkA09d();
  virtual void UnkA09e();
  virtual void UnkA09f();
  virtual void UnkA0a0();
  virtual void UnkA0a1();
  virtual void UnkA0a2();
  virtual void UnkA0a3();
  virtual void UnkA0a4();
  virtual void UnkA0a5();
  virtual void UnkA0a6();
  virtual void UnkA0a7();
  virtual void UnkA0a8();
  virtual void UnkA0a9();
  virtual void UnkA0aa();
  virtual void UnkA0ab();
  virtual void UnkA0ac();
  virtual void UnkA0ad();
  virtual void UnkA0ae();
  virtual void UnkA0af();
  virtual void UnkA0b0();
  virtual void UnkA0b1();
  virtual void UnkA0b2();
  virtual void UnkA0b3();
  virtual void UnkA0b4();
  virtual void UnkA0b5();
  virtual void UnkA0b6();
  virtual void UnkA0b7();
  virtual void UnkA0b8();
  virtual void UnkA0b9();
  virtual void UnkA0ba();
  virtual void UnkA0bb();
  virtual void UnkA0bc();
  virtual void UnkA0bd();
  virtual void UnkA0be();
  virtual void UnkA0bf();
  virtual void UnkA0c0();
  virtual void UnkA0c1();
  virtual void UnkA0c2();
  virtual void UnkA0c3();
  virtual void UnkA0c4();
  virtual void UnkA0c5();
  virtual void UnkA0c6();
  virtual void UnkA0c7();
  virtual void UnkA0c8();
  virtual void UnkA0c9();
  virtual void UnkA0ca();
  virtual void UnkA0cb();
  virtual void UnkA0cc();
  virtual void UnkA0cd();
  virtual void UnkA0ce();
  virtual void UnkA0cf();
  virtual void UnkA0d0();
  virtual void UnkA0d1();
  virtual void UnkA0d2();
  virtual void UnkA0d3();
  virtual void UnkA0d4();
  virtual void UnkA0d5();
  virtual void UnkA0d6();
  virtual void UnkA0d7();
  virtual void UnkA0d8();
  virtual void UnkA0d9();
  virtual void UnkA0da();
  virtual void UnkA0db();
  virtual void UnkA0dc();
  virtual void UnkA0dd();
  virtual void UnkA0de();
  virtual void UnkA0df();
  virtual void UnkA0e0();
  virtual void UnkA0e1();
  virtual void UnkA0e2();
  virtual void UnkA0e3();
  virtual void UnkA0e4();
  virtual void UnkA0e5();
  virtual void UnkA0e6();
  virtual void UnkA0e7();
  virtual void UnkA0e8();
  virtual void UnkA0e9();
  virtual void UnkA0ea();
  virtual void UnkA0eb();
  virtual void UnkA0ec();
  virtual void UnkA0ed();
  virtual void UnkA0ee();
  virtual void UnkA0ef();
  virtual void UnkA0f0();
  virtual void UnkA0f1();
  virtual void UnkA0f2();
  virtual void UnkA0f3();
  virtual void UnkA0f4();
  virtual void UnkA0f5();
  virtual void UnkA0f6();
  virtual void UnkA0f7();
  virtual void UnkA0f8();
  virtual void UnkA0f9();
  virtual void UnkA0fa();
  virtual void UnkA0fb();
  virtual void UnkA0fc();
  virtual void UnkA0fd();
  virtual void UnkA0fe();
  virtual void UnkA0ff();
  virtual void UnkA100();
  virtual void UnkA101();
  virtual void UnkA102();
  virtual void UnkA103();
  virtual void UnkA104();
  virtual void UnkA105();
  virtual void UnkA106();
  virtual void UnkA107();
  virtual void UseSkill(ActorValueInfo *apSkill, float afAmount, TESForm *apSource);
};
namespace MagicSystem {
enum CastingType { kConstantEffect, kFireAndForget, kConcentration };
enum Delivery { kSelf };
}
class EffectSetting : public TESForm {
public:
  char settingData[0xf4 - sizeof(TESForm)];
  MagicSystem::Delivery eDelivery;
};
class EffectItem {
public:
  char itemData[0x10];
  EffectSetting *pEffectSetting;
};
class MagicItem : public TESForm {
public:
  struct SkillUsageData {
    EffectItem *pEffect;
    ActorValueInfo *pSkill;
    float fMagnitude;
    bool bCustom;
  };
  virtual void GetFormComponentType();
  virtual void InitializeDataComponent();
  virtual void ClearDataComponent();
  virtual void InitComponent();
  virtual void Unk005();
  virtual void Unk006();
  virtual void InitializeData();
  virtual void ClearData();
  virtual void Load();
  virtual void LoadPartial();
  virtual void LoadEdit();
  virtual void CreateDuplicateForm();
  virtual void AddChange();
  virtual void RemoveChange();
  virtual void FindInFileFast();
  virtual void CheckSaveGame();
  virtual void SaveGame();
  virtual void LoadGame();
  virtual void InitLoadGame();
  virtual void FinishLoadGame();
  virtual void Revert();
  virtual void InitItemImpl();
  virtual void GetRevertFile();
  virtual void GetDescriptionOwnerFile();
  virtual void GetSavedFormType();
  virtual void GetFormDetailedString();
  virtual void GetKnown();
  virtual void GetRandomAnim();
  virtual void GetPlayable();
  virtual void IsHeadingMarker();
  virtual void IsHeadtrackMarker();
  virtual void GetDangerous();
  virtual void QHasCurrents();
  virtual void GetObstacle();
  virtual void QIsLODLandObject();
  virtual void GetOnLocalMap();
  virtual void GetMustUpdate();
  virtual void SetOnLocalMap();
  virtual void GetIgnoredBySandbox();
  virtual void SetDelete();
  virtual void SetAltered();
  virtual void SaveObjectBound();
  virtual void LoadObjectBound();
  virtual void SavePreviewTransform();
  virtual void LoadPreviewTransform();
  virtual void IsBoundObject();
  virtual void IsObject();
  virtual void IsMagicItem();
  virtual void IsWater();
  virtual void Unk032();
  virtual void Unk033();
  virtual void GetRefCount();
  virtual void GetTextForParsedSubTag();
  virtual void Copy();
  virtual void BelongsInGroup();
  virtual void CreateGroupData();
  virtual void GetFormEditorIDLength();
  virtual void GetFormEditorID();
  virtual void SetFormEditorID();
  virtual void IsParentForm();
  virtual void IsParentFormTree();
  virtual void IsFormTypeChild();
  virtual void LoopingActivate();
  virtual void Activate();
  virtual void SetFormID();
  virtual void GetObjectTypeName();
  virtual void QAvailableInGame();
  virtual void GetObjectTemplate();
  virtual void GetPreviewTransform();
  virtual void GetSoundTagComponent();
  virtual void GetFilledSlots();
  virtual void GetFilledSlotsImpl();
  virtual void GetDesirability();
  virtual void IsBoundAnimObject();
  virtual void GetWaterType();
  virtual void IsAutoCalc();
  virtual void SetAutoCalc();
  virtual void Unk04e();
  virtual void UnClone3D();
  virtual void IsMarker();
  virtual void IsOcclusionMarker();
  virtual void Unk052();
  virtual void IncRef();
  virtual void DecRef();
  virtual void LoadGraphics();
  virtual void CreateInstanceData();
  virtual void GetBaseInstanceData();
  virtual void GetAttachedMarkersVisible();
  virtual void SetAttachedMarkersVisible();
  virtual void QSupportsCountPerInstance();
  virtual void SetObjectVoiceType();
  virtual void GetObjectVoiceType();
  virtual void GetSoundForTag();
  virtual void Unk05e();
  virtual void Unk05f();
  virtual void GetActivateText();
  virtual void CalculateDoFavor();
  virtual void HandleRemoveItemFromContainer();
  virtual void OnRemove3D();
  virtual void OnCheckModels();
  virtual void OnCopyReference();
  virtual void OnFinishScale();
  virtual void GetSpellType();
  virtual void SetCastingType();
  virtual MagicSystem::CastingType GetCastingType() const;
  virtual void SetDelivery();
  virtual void GetDelivery();
  virtual void IsValidDelivery();
  virtual void GetFixedCastDuration();
  virtual void GetRange();
  virtual bool IgnoreResistance() const;
  virtual void IgnoreLOS();
  virtual void IsFood();
  virtual bool GetNoAbsorb() const;
  virtual void GetNoDualCastModifications();
  virtual bool GetSkillUsageData(SkillUsageData &arData) const;
};
namespace TESObjectREFR_Events {
void SendMagicEffectApply(const NiPointer<TESObjectREFR> &ahTarget,
                          const NiPointer<TESObjectREFR> &ahCaster,
                          unsigned int auiMagicEffectFormID) throw();
}

class MagicTarget {
public:
  struct AddTargetData {
    Actor *pCaster;
    MagicItem *pMagicItem;
    EffectItem *pEffect;
  };
  struct SpellDispelData;
  virtual ~MagicTarget();
  virtual bool AddTarget(AddTargetData &arData);
  virtual TESObjectREFR *GetTargetStatsObject();
  virtual bool MagicTargetIsActor();
  virtual bool IsInvulnerable() const;
  virtual void InvalidateCommandedActorEffect(void *apEffect);
  virtual bool CanAddActiveEffect() const = 0;
  virtual void *GetActiveEffectList() = 0;
  virtual float CheckResistance(MagicItem *, EffectItem *, void *) const;
  virtual void EffectAdded(void *);
  virtual void EffectRemoved(void *);
  virtual void EffectActiveStatusChanged(void *);
  virtual bool CheckAbsorb(Actor *apCaster, MagicItem *apSpell,
                           const EffectItem *apEffectItem);
  SpellDispelData *pPostUpdateDispelList;
  unsigned char ucFlags;

private:
  bool CheckAddEffect(const AddTargetData &arData) throw();
};

// src: PC_PDB_2019 0x140c6c5e0
bool MagicTarget::AddTarget(AddTargetData &arData) {
  EffectSetting *setting = arData.pEffect->pEffectSetting;
  if ((!setting || setting->eDelivery != MagicSystem::kSelf) &&
      !arData.pMagicItem->IgnoreResistance() &&
      !arData.pMagicItem->GetNoAbsorb() &&
      CheckAbsorb(arData.pCaster, arData.pMagicItem, arData.pEffect))
    return false;
  TESObjectREFR *target = GetTargetStatsObject();
  if (target) {
    EffectSetting *effectSetting = arData.pEffect->pEffectSetting;
    BSPointerHandleSmartPointer<TESObjectREFR> htarget(target->GetHandle());
    BSPointerHandleSmartPointer<TESObjectREFR> hcaster(
        arData.pCaster ? arData.pCaster->GetHandle()
                       : BSUntypedPointerHandle<21, 5>());
    TESObjectREFR_Events::SendMagicEffectApply(
        htarget, hcaster, effectSetting ? effectSetting->formID : 0);
  }
  bool result = CheckAddEffect(arData);
  if (result && arData.pCaster &&
      arData.pMagicItem->GetCastingType() == MagicSystem::kFireAndForget) {
    MagicItem::SkillUsageData skillData;
    skillData.pEffect = arData.pEffect;
    skillData.pSkill = 0;
    skillData.fMagnitude = 0.0f;
    skillData.bCustom = false;
    if (arData.pMagicItem->GetSkillUsageData(skillData) && !skillData.bCustom)
      arData.pCaster->UseSkill(skillData.pSkill, skillData.fMagnitude,
                               arData.pMagicItem);
  }
  return result;
}
}   // namespace ns_MagicTarget_AddTarget

// @f4 0x140c6cc60  game/magic/MagicTarget.cpp:269
class DispatchInterface_c {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual uint64_t Invoke() = 0;
};

uint64_t MagicTarget_GetTargetAsActor(uint64_t self)
{
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface_c*>(self)->Invoke();
    if (!(static_cast<uint8_t>(callResult1) == 0)) {
        return self - 0x110;
    }
    return static_cast<uint64_t>(0);
}

// @f4 0x140c6cc90  game/magic/MagicTarget.cpp:1588
namespace ns_MagicTarget_EvaluateSpellConditions {
// One entry in a notification list. The class interface is only known up to the
// slot that this unit calls.
class ActiveEffect {
public:
    virtual void Entry00();
    virtual void Entry01();
    virtual void Entry02();
    virtual void Entry03();
    virtual void Entry04();
    virtual void Entry05();
    virtual void Entry06();
    virtual void EvaluateActiveStatus(float value, bool visible);
};

// The list that owns the entries, together with its reentrancy counter.
struct EntryList {
    ActiveEffect** data;
    uint32_t capacity;
    uint32_t unused0C;
    uint32_t size;
    uint32_t unused14;
    uint8_t updating;

    ActiveEffect** begin() { return size == 0 ? 0 : data; }
    ActiveEffect** end() { return size == 0 ? 0 : data + size; }
};

// The object that hands out the list through a virtual slot.
class MagicTarget {
public:
    virtual void Entry00();
    virtual void Entry01();
    virtual void Entry02();
    virtual void Entry03();
    virtual void Entry04();
    virtual void Entry05();
    virtual void Entry06();
    virtual EntryList* GetActiveEffectList();
public:
    void EvaluateSpellConditions();
};

// Calls a virtual slot with 0.0f and true on every entry of the provider's list while marking the list as updating.
void MagicTarget::EvaluateSpellConditions()
{
    EntryList* list = GetActiveEffectList();
    if (!list)
        return;

    ++list->updating;

    ActiveEffect** it = list->begin();
    ActiveEffect** last = list->end();
    for (; it != last; ++it)
    {
        ActiveEffect* entry = *it;
        if (entry)
            entry->EvaluateActiveStatus(0.0f, true);
    }

    --list->updating;
}
}   // namespace ns_MagicTarget_EvaluateSpellConditions

// @f4 0x140c6cff0  game/magic/MagicTarget.cpp:1407
namespace ns_MagicTarget_SetDisplacementSpell {
class MagicItem;

class ActiveEffect
{
public:
    virtual ~ActiveEffect();
    virtual void AdjustForPerks();
    virtual void OnAdd();
    virtual void OnRemove();
    virtual void GetVisualsTarget();
    virtual void Update();
    virtual void EvaluateConditions();
    virtual void SetElapsedTime(float afTime, bool abForce);

    char pad08[0x48 - 0x08];
    MagicItem* pSpell;
    char pad50[0x70 - 0x50];
    MagicItem* pDisplacementSpell;
};

template <class T>
struct EffectIter
{
    T* p;
    bool operator!=(T* o) const { return p != o; }
    void operator++() { ++p; }
    T& operator*() const { return *p; }
};

struct ActiveEffectList
{
    ActiveEffect** pData;
    unsigned int uiCapacity;
    unsigned int pad0c;
    unsigned int uiSize;
    unsigned int pad14;
    char cIterating;

    EffectIter<ActiveEffect*> begin() { EffectIter<ActiveEffect*> it; it.p = !uiSize ? 0 : pData; return it; }
    ActiveEffect** end() { return !uiSize ? 0 : pData + uiSize; }
};

class MagicTarget
{
public:
    virtual ~MagicTarget();
    virtual void AddTarget();
    virtual void GetTargetStatsObject();
    virtual void MagicTargetIsActor();
    virtual void IsInvulnerable();
    virtual void InvalidateCommandedActorEffect();
    virtual void CanAddActiveEffect();
    virtual ActiveEffectList* GetActiveEffectList();

    void SetDisplacementSpell(MagicItem* apDisplacementSpell, MagicItem* apDisplacedSpell);
};

// src: PC_PDB_2019 0x140c6cff0
void MagicTarget::SetDisplacementSpell(MagicItem* apDisplacementSpell, MagicItem* apDisplacedSpell)
{
    ActiveEffectList* pList = GetActiveEffectList();
    if (pList)
    {
        ++pList->cIterating;
        EffectIter<ActiveEffect*> it = pList->begin();
        ActiveEffect** const e = pList->end();
        for (; it != e; ++it)
        {
            ActiveEffect* pEffect = *it;
            if (pEffect && pEffect->pSpell == apDisplacedSpell)
            {
                pEffect->pDisplacementSpell = apDisplacementSpell;
                pEffect->SetElapsedTime(0.0f, true);
            }
        }
        --pList->cIterating;
    }
}
}   // namespace ns_MagicTarget_SetDisplacementSpell

// @f4 0x140c6d090  game/magic/MagicTarget.cpp:1601
namespace ns_MagicTarget_IsAddicted {
class ActiveEffect;
class MagicItem;

class ActiveEffectList : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    uint32_t unknown14;
    uint8_t traversalCount;

    class iterator
    {
    public:
        iterator(ActiveEffect** apEntry) : entry(apEntry) {}
        ActiveEffect*& operator*() const { return *entry; }
        iterator& operator++() { ++entry; return *this; }
        bool operator!=(const iterator& arOther) const { return entry != arOther.entry; }

    private:
        ActiveEffect** entry;
    };

    iterator begin() const
    {
        return iterator(!size ? nullptr : static_cast<ActiveEffect**>(data));
    }

    iterator end() const
    {
        return iterator(!size ? nullptr : static_cast<ActiveEffect**>(data) + size);
    }
};

class AlchemyItem
{
public:
    struct Data
    {
        int32_t iCostOverride;
        uint32_t uiFlags;
        MagicItem* pAddictionItem;
    };

    uint8_t baseClasses[0x1a8];
    Data data;
};
class MagicTarget
{
public:
    virtual ~MagicTarget();
    virtual void AddTarget();
    virtual void GetTargetStatsObject();
    virtual void MagicTargetIsActor();
    virtual void IsInvulnerable();
    virtual void InvalidateCommandedActorEffect();
    virtual void CanAddActiveEffect();
    virtual ActiveEffectList* GetActiveEffectList();

    bool IsAddicted(AlchemyItem* apAddictedToPotion);
};

class ActiveEffect
{
public:
    virtual ~ActiveEffect();

    uint64_t unknown08, unknown10, unknown18, unknown20, unknown28;
    uint64_t unknown30, unknown38, unknown40;
    MagicItem* pSpell;
};

enum VisitResult { Stop, Continue };

// src: PC_PDB_2019 0x140c6d090
bool MagicTarget::IsAddicted(AlchemyItem* apAddictedToPotion)
{
    VisitResult result = Continue;
    if (apAddictedToPotion) {
        MagicItem* addiction = apAddictedToPotion->data.pAddictionItem;
        if (addiction) {
            ActiveEffectList* effects = GetActiveEffectList();
            if (effects) {
                ++effects->traversalCount;
                for (ActiveEffect* effect : *effects) {
                    if (effect && effect->pSpell == addiction) {
                        result = Stop;
                        break;
                    }
                }
                --effects->traversalCount;
            }
        }
    }
    return result == Stop;
}
}   // namespace ns_MagicTarget_IsAddicted

// @f4 0x140c6d130  game/magic/MagicTarget.cpp:1622
// Reasoned: runs the operation only with both arguments present.
struct MagicTarget_TransferEffect_Owner
{
    void MagicTarget_QueueTransferEffect(void* a, void* b);
    void MagicTarget_TransferEffect(void* a, void* b);
};

void MagicTarget_TransferEffect_Owner::MagicTarget_TransferEffect(void* a, void* b)
{
    if (a && b)
        MagicTarget_QueueTransferEffect(a, b);
}

// @f4 0x140c6d150  game/magic/MagicTarget.cpp:469
namespace ns_MagicTarget_FindEffect_MagicItem {
class ActiveEffect;
class MagicItem;

class ActiveEffectList : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    uint32_t unknown14;
    uint8_t traversalCount;

    class iterator
    {
    public:
        iterator(ActiveEffect** apEntry) : entry(apEntry) {}
        ActiveEffect*& operator*() const { return *entry; }
        iterator& operator++() { ++entry; return *this; }
        bool operator!=(const iterator& arOther) const { return entry != arOther.entry; }

    private:
        ActiveEffect** entry;
    };

    iterator begin() const
    {
        return iterator(!size ? nullptr : static_cast<ActiveEffect**>(data));
    }

    iterator end() const
    {
        return iterator(!size ? nullptr : static_cast<ActiveEffect**>(data) + size);
    }};

class MagicTarget
{
public:
    virtual ~MagicTarget();
    virtual void AddTarget();
    virtual void GetTargetStatsObject();
    virtual void MagicTargetIsActor();
    virtual void IsInvulnerable();
    virtual void InvalidateCommandedActorEffect();
    virtual void CanAddActiveEffect();
    virtual ActiveEffectList* GetActiveEffectList();

    ActiveEffect* FindEffect(MagicItem* apSpell, EffectItem* apEffectItem);
};

class ActiveEffect
{
public:
    virtual ~ActiveEffect();

    uint64_t unknown08, unknown10, unknown18, unknown20, unknown28;
    uint64_t unknown30, unknown38, unknown40;
    MagicItem* pSpell;
    EffectItem* pEffect;
};

// src: PC_PDB_2019 0x140c6d150
ActiveEffect* MagicTarget::FindEffect(MagicItem* apSpell, EffectItem* apEffectItem)
{
    ActiveEffect* found = nullptr;
    ActiveEffectList* effects = GetActiveEffectList();
    if (effects) {
        ++effects->traversalCount;
        for (ActiveEffect* effect : *effects) {
            if (effect && effect->pSpell == apSpell && effect->pEffect == apEffectItem) {
                found = effect;
                break;
            }
        }
        --effects->traversalCount;
    }
    return found;
}
}   // namespace ns_MagicTarget_FindEffect_MagicItem

// @f4 0x140c6d1f0  game/magic/MagicTarget.cpp:362
namespace ns_MagicTarget_FindEffect_EffectArchetypes {
struct Local8;
struct Localm28;
class MagicTarget;
struct Result0;

struct Local8
{
	unsigned __int64 u0;
};

struct Localm28
{
	void* p0;
	void* p8;
	void* p10;
};

class MagicTarget
{

public:
	virtual void V0();
	virtual void AddTarget();
	virtual void GetTargetStatsObject();
	virtual void MagicTargetIsActor();
	virtual void IsInvulnerable();
	virtual void InvalidateCommandedActorEffect();
	virtual void CanAddActiveEffect();
	virtual Result0* GetActiveEffectList();
public:
    unsigned __int64 FindEffect(unsigned int auiArg1, bool auiArg2);
};

struct Result0
{
	char pad00[0x18];
	unsigned char u18;
};

void BSTArray_ForEach_lambda_02bc31ec(Result0*, void*);

unsigned __int64 MagicTarget::FindEffect(unsigned int aeID, bool abIncludeInactiveSpells)
{
	Localm28 kLocalm28;
	Local8 pfound;
	pfound.u0 = 0;
	kLocalm28.p0 = &aeID;
	kLocalm28.p8 = &abIncludeInactiveSpells;
	kLocalm28.p10 = &pfound;
	Result0* r0 = GetActiveEffectList();
	if (r0)
	{
	++r0->u18;
	BSTArray_ForEach_lambda_02bc31ec(r0, &kLocalm28);
	--r0->u18;
	}
	return pfound.u0;
}
}   // namespace ns_MagicTarget_FindEffect_EffectArchetypes

// @f4 0x140c6d260  game/magic/MagicTarget.cpp:1557
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t MagicTarget_GetMagicTargetFormID(char* self)
{
    char* value1 = *reinterpret_cast<char**>(self);
    uint8_t result2 = (*reinterpret_cast<uint8_t (***)(char*)>(self))[3](self);
    if (result2 != 0) {
        uint32_t value6 = *reinterpret_cast<uint32_t*>((self - 0xFC));
        return value6;
    }
    char* value3 = *reinterpret_cast<char**>(self);
    char* result4 = (*reinterpret_cast<char* (***)(char*)>(self))[2](self);
    uint32_t value5 = *reinterpret_cast<uint32_t*>((result4 + 0x14));
    return value5;
}

// @f4 0x140c6d2a0  game/magic/MagicTarget.cpp:1574
namespace ns_MagicTarget_GetMagicTargetByNumericID {
typedef uint64_t (*StoredCallback1)(uint64_t);
typedef uint64_t (*StoredCallback2)(uint64_t);
uint64_t TESForm_GetFormByNumericID();

uint64_t MagicTarget_GetMagicTargetByNumericID(void)

{

  int64_t *value1;

  uint64_t value2;

  value1 = (int64_t *)TESForm_GetFormByNumericID();

  if (value1 != (int64_t *)0x0) {

    value1 = (int64_t *)(*reinterpret_cast<const StoredCallback1*>((*value1 + 0x198)))((uint64_t)(value1));

    if (value1 != (int64_t *)0x0) {

      value2 = (*reinterpret_cast<const StoredCallback2*>((*value1 + 1000)))((uint64_t)(value1));

      return value2;

    }

  }

  return 0;

}
}   // namespace ns_MagicTarget_GetMagicTargetByNumericID

// @f4 0x140c6d2e0  game/magic/MagicTarget.cpp:1712
namespace ns_MagicTarget_InvalidateCommandedActorEffect {
class MagicTarget;

// src: RTTI (slot 5 of MagicTarget's vtable, shared with 1 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void MagicTarget_InvalidateCommandedActorEffect(MagicTarget* object)
{
}
}   // namespace ns_MagicTarget_InvalidateCommandedActorEffect

// @f4 0x140c6d370  game/magic/MagicTarget.cpp:1638
extern float real_3f800000;

float MagicTarget_CheckResistance()
{
    return real_3f800000;
}

// @f4 0x140c6d380  game/magic/MagicTarget.cpp:1868
namespace ns_MagicTarget_AdjustResistedEffects {
void BSTArray_ForEach_lambda_4204faf8(char*, uint64_t*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void MagicTarget_AdjustResistedEffects(char* self, uint64_t arAffectedAV)
{
    uint64_t out1;
    char* value1 = *reinterpret_cast<char**>(self);
    out1 = arAffectedAV;
    char* result2 = (*reinterpret_cast<char* (***)(char*)>(self))[7](self);
    if (result2 != 0) {
        *((result2 + 0x18)) += 1;
        BSTArray_ForEach_lambda_4204faf8(result2, &out1);
        *((result2 + 0x18)) -= 1;
    }
}
}   // namespace ns_MagicTarget_AdjustResistedEffects

// @f4 0x140c6d3c0  game/magic/MagicTarget.cpp:1647
namespace ns_MagicTarget_EffectAdded {
class MagicTarget;

// src: RTTI (slot 9 of MagicTarget's vtable, shared with 1 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void MagicTarget_EffectAdded(MagicTarget* object)
{
}
}   // namespace ns_MagicTarget_EffectAdded

// @f4 0x140c6d3d0  game/magic/MagicTarget.cpp:1653
class MagicTarget;

// src: RTTI (slot 10 of MagicTarget's vtable, shared with 1 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void MagicTarget_EffectRemoved(MagicTarget* object)
{
}

// @f4 0x140c6d3e0  game/magic/MagicTarget.cpp:1661
namespace ns_MagicTarget_EffectActiveStatusChanged {
class MagicTarget;

// src: RTTI (slot 11 of MagicTarget's vtable, shared with 2 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void MagicTarget_EffectActiveStatusChanged(MagicTarget* object)
{
}
}   // namespace ns_MagicTarget_EffectActiveStatusChanged

// @f4 0x140c6d3f0  game/magic/MagicTarget.cpp:1670
namespace ns_MagicTarget_CheckAbsorb {
class MagicTarget;

bool MagicTarget_CheckAbsorb(const MagicTarget*)
{
    return false;
}
}   // namespace ns_MagicTarget_CheckAbsorb

// @f4 0x140c6d400  game/magic/MagicTarget.cpp:1384
namespace ns_MagicTarget_ResetEffectElapsedTime {
// MagicTarget::ResetEffectElapsedTime: restarts the first active effect of the spell (optionally from that caster and
// for that effect item); returns whether one was found.

class MagicItem;


class ActiveEffect
{
public:
    bool IsCaster(const Actor* apCaster) const;

    MagicItem* QSpell() const { return *reinterpret_cast<MagicItem* const*>(reinterpret_cast<const char*>(this) + 0x48); }
    EffectItem* QEffect() const { return *reinterpret_cast<EffectItem* const*>(reinterpret_cast<const char*>(this) + 0x50); }
    float& QElapsedSeconds() { return *reinterpret_cast<float*>(reinterpret_cast<char*>(this) + 0x78); }
    unsigned int QFlags() const { return *reinterpret_cast<const unsigned int*>(reinterpret_cast<const char*>(this) + 0x84); }
    bool QDispelled() const { return ((QFlags() >> 18) & 1) != 0; }
};

template <class T>
class BSTSmartPointer
{
public:
    T* get() const { return pPtr; }
    T* pPtr;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T* begin() { return size == 0 ? 0 : static_cast<T*>(data); }
    T* end() { return size == 0 ? 0 : static_cast<T*>(data) + size; }
    struct iterator
    {
        T* p;
        iterator(T* ap) : p(ap) {}
        T& operator*() const { return *p; }
        T* operator->() const { return p; }
        iterator& operator++() { ++p; return *this; }
        bool operator!=(const iterator& r) const { return p != r.p; }
    };
    iterator ibegin() { return iterator(begin()); }
    iterator iend() { return iterator(end()); }
};

class ActiveEffectList
{
public:
    BSTArray<BSTSmartPointer<ActiveEffect>, BSTArrayHeapAllocator> DataA;   // 00
    unsigned char ucIterating;                                               // 18
};

class MagicTarget
{
public:
    virtual ~MagicTarget();
    virtual void unresolved_vfunc_1();
    virtual void unresolved_vfunc_2();
    virtual void unresolved_vfunc_3();
    virtual void unresolved_vfunc_4();
    virtual void unresolved_vfunc_5();
    virtual void unresolved_vfunc_6();
    virtual ActiveEffectList* GetActiveEffectList();   // slot 7 (+0x38)

    bool ResetEffectElapsedTime(MagicItem* apSpell, Actor* apCaster, ActiveEffect* apActiveEffect);
};

// src: PC_PDB_2019 0x140c6d400
bool MagicTarget::ResetEffectElapsedTime(MagicItem* apSpell, Actor* apCaster, ActiveEffect* apActiveEffect)
{
    bool bResult = false;
    ActiveEffectList* pList = GetActiveEffectList();
    if (pList)
    {
        ++pList->ucIterating;
        typedef BSTArray<BSTSmartPointer<ActiveEffect>, BSTArrayHeapAllocator>::iterator It;
        for (It it = pList->DataA.ibegin(), itEnd = pList->DataA.iend(); it != itEnd; ++it)
        {
            ActiveEffect* pEffect = it->get();
            if (pEffect && !pEffect->QDispelled() && pEffect->QSpell() == apSpell
                && (!apCaster || pEffect->IsCaster(apCaster))
                && (!apActiveEffect || !pEffect->QEffect()->Compare(apActiveEffect->QEffect())))
            {
                pEffect->QElapsedSeconds() = 0.0f;
                bResult = true;
                break;
            }
        }
        --pList->ucIterating;
    }
    return bResult;
}
}   // namespace ns_MagicTarget_ResetEffectElapsedTime

// @f4 0x140c6da30  game/magic/MagicTarget.cpp:1774
namespace ns_MagicTarget_QueueAddEffect {
extern "C" void* TaskQueueInterface_pInstance;
extern "C" void* TESObjectREFR_GetHandle(void* self, void* out);
extern "C" void TaskQueueInterface_QueueAddActiveEffect(void* a, void* b, void* c);

struct MagicTarget {
    void** vtable;
};

extern "C" void MagicTarget_QueueAddEffect(MagicTarget* self, void* arEffect)
{
    void* result = nullptr;
    bool ok = reinterpret_cast<bool(*)(MagicTarget*)>(self->vtable[3])(self);
    if (ok) {
        uint8_t* p = reinterpret_cast<uint8_t*>(self) - 0x110;
        if (p != nullptr) {
            result = p;
        }
    }
    if (result == nullptr) {
        result = reinterpret_cast<void*(*)(MagicTarget*)>(self->vtable[2])(self);
        if (result == nullptr) {
            return;
        }
    }
    uint8_t buf[8];
    void* global = TaskQueueInterface_pInstance;
    void* out = TESObjectREFR_GetHandle(result, buf);
    TaskQueueInterface_QueueAddActiveEffect(global, out, arEffect);
}
}   // namespace ns_MagicTarget_QueueAddEffect

// @f4 0x140c6daa0  game/magic/MagicTarget.cpp:1787
namespace ns_MagicTarget_QueueRemoveEffect {
extern "C" void* TaskQueueInterface_pInstance;
extern "C" void* TESObjectREFR_GetHandle(void* self, void* out);
extern "C" void TaskQueueInterface_QueueRemoveActiveEffect(void* a, void* b, void* c);

struct MagicTarget {
    void** vtable;
};

extern "C" void MagicTarget_QueueRemoveEffect(MagicTarget* self, void* arEffect)
{
    void* result = nullptr;
    bool ok = reinterpret_cast<bool(*)(MagicTarget*)>(self->vtable[3])(self);
    if (ok) {
        uint8_t* p = reinterpret_cast<uint8_t*>(self) - 0x110;
        if (p != nullptr) {
            result = p;
        }
    }
    if (result == nullptr) {
        result = reinterpret_cast<void*(*)(MagicTarget*)>(self->vtable[2])(self);
        if (result == nullptr) {
            return;
        }
    }
    uint8_t buf[8];
    void* global = TaskQueueInterface_pInstance;
    void* out = TESObjectREFR_GetHandle(result, buf);
    TaskQueueInterface_QueueRemoveActiveEffect(global, out, arEffect);
}
}   // namespace ns_MagicTarget_QueueRemoveEffect

// @f4 0x140c6db10  game/magic/MagicTarget.cpp:1801
namespace ns_MagicTarget_QueueTransferEffect {
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
	unsigned int iHandle;
};

template <class T, class HANDLE = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
	BSPointerHandle() {}
	BSPointerHandle(const BSPointerHandle& arHandle) : Handle(arHandle.Handle) {}

	HANDLE Handle;
};

class TESObjectREFR
{
public:
	virtual ~TESObjectREFR();

	BSPointerHandle<TESObjectREFR> GetHandle();

	unsigned char pad08[0x110 - 8];
};

class Actor;

class MagicTarget
{
public:
	virtual ~MagicTarget();
	virtual bool AddTarget();
	virtual TESObjectREFR* GetTargetStatsObject();
	virtual bool MagicTargetIsActor() const;

	void QueueTransferEffect(ActiveEffect& arEffect, MagicTarget& arNewTarget);

	void* pPostUpdateDispelList;
	unsigned char ucFlags;
};

class Actor : public TESObjectREFR, public MagicTarget
{
};

class TaskQueueInterface
{
public:
	void QueueTransferActiveEffect(BSPointerHandle<TESObjectREFR> ahOldTarget, BSPointerHandle<TESObjectREFR> ahNewTarget, ActiveEffect& arEffect);
};

// The task queue singleton (no symbol yet).
extern TaskQueueInterface* TaskQueueInterface_pInstance_global;

// The reference a magic target belongs to: the actor itself, or the target's stats object.
inline TESObjectREFR* GetTargetReference(MagicTarget& arTarget)
{
	TESObjectREFR* ref = 0;
	if (arTarget.MagicTargetIsActor())
	{
		ref = static_cast<Actor*>(&arTarget);
	}
	if (!ref)
	{
		ref = arTarget.GetTargetStatsObject();
	}
	return ref;
}

// src: PC_PDB_2019 0x140c6db10
void MagicTarget::QueueTransferEffect(ActiveEffect& arEffect, MagicTarget& arNewTarget)
{
	TESObjectREFR* oldRef = GetTargetReference(*this);
	TESObjectREFR* newRef = GetTargetReference(arNewTarget);
	if (oldRef && newRef)
	{
		TaskQueueInterface* taskQueue = TaskQueueInterface_pInstance_global;
		taskQueue->QueueTransferActiveEffect(oldRef->GetHandle(), newRef->GetHandle(), arEffect);
	}
}
}   // namespace ns_MagicTarget_QueueTransferEffect

// @f4 0x140c6dbc0  game/magic/MagicTarget.cpp:1519
namespace ns_MagicTarget_RemoveEffect {
struct MagicTarget
{
    virtual void unk00();
    virtual void AddTarget();
    virtual void GetTargetStatsObject();
    virtual void MagicTargetIsActor();
    virtual void IsInvulnerable();
    virtual void InvalidateCommandedActorEffect();
    virtual void CanAddActiveEffect();
    virtual void* GetActiveEffectList();
    virtual void CheckResistance();
    virtual void EffectAdded();
    virtual void EffectRemoved(void* arg);
};

struct Source
{
    virtual void unk00();
    virtual void AdjustForPerks();
    virtual void OnAdd();
    virtual void OnRemove();
};

struct ActiveEffect
{
    uint8_t unk00[0x84];
    uint32_t uiFlags;
};

void ActiveEffectList_Remove(void* a, void* b);

void MagicTarget_RemoveEffect(MagicTarget* target, ActiveEffect* apEffect, bool abImmediate)
{
    if (apEffect == 0)
        return;

    if (abImmediate)
    {
        void* result = target->GetActiveEffectList();
        if (result != 0)
        {
            target->EffectRemoved(apEffect);
            ((Source*)apEffect)->OnRemove();
            ActiveEffectList_Remove(result, apEffect);
        }
    }
    else
    {
        apEffect->uiFlags |= 0x80000000;
    }
}
}   // namespace ns_MagicTarget_RemoveEffect

// @f4 0x140c6dc70  game/magic/MagicTarget.cpp:1089
namespace ns_MagicTarget_DispelFromBoundObject_operator_call {
uint32_t MagicTarget_DispelFromBoundObject_operator_call(uint8_t *self, uint8_t *a1);

extern int BSUntypedPointerHandle_21_5_hNull;

void MagicTarget_QueueSpellDispel(uint8_t *, uint8_t *, uint8_t, uint8_t *);
inline bool bit_18(uint32_t f) { return (f >> 18) & 1; }

uint32_t MagicTarget_DispelFromBoundObject_operator_call(uint8_t *self, uint8_t *a1)
{
    int64_t v1;
    bool v2;
    uint32_t home_10;

    v1 = *(int64_t *)a1;
    if (((((v1 != 0) && (!bit_18(*(uint32_t *)(v1 + 0x84)))) && (*(int64_t *)(v1 + 0x48) == *(int64_t *)self)) && ((*(int *)(self + 8) == BSUntypedPointerHandle_21_5_hNull || (*(int *)(v1 + 0x38) == *(int *)(self + 8))))) && ((*(int64_t *)(self + 0x10) == 0 || (*(int64_t *)(self + 0x10) == *(int64_t *)(v1 + 0x60))))) {
        if ((*(uint8_t **)(self + 0x18) != (uint8_t *)0x0) && (v2 = ((EffectItem *)(*(uint8_t **)(self + 0x18)))->Compare((EffectItem const *)(*(uint8_t **)(v1 + 0x50))), v2)) {
            return BSContainer::Continue;
        }
        if ((*(int *)(self + 0x28) == 4) || (*(int *)(*(int64_t *)a1 + 0x90) == *(int *)(self + 0x28))) {
            if (((uint8_t)(*(uint8_t **)(self + 0x20))[0x10] & 1) != 0) {
                home_10 = *(uint32_t *)(self + 8);
                MagicTarget_QueueSpellDispel(*(uint8_t **)(self + 0x20),(uint8_t *)(*(uint64_t *)self),(uint8_t)(&home_10),a1);
                return BSContainer::Continue;
            }
            ((ActiveEffect *)(*(uint8_t **)a1))->Dispel(true);
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_MagicTarget_DispelFromBoundObject_operator_call

// @f4 0x140c6dd50  game/magic/MagicTarget.cpp:1053
namespace ns_MagicTarget_QueueSpellDispel {
class MagicItem;
extern __declspec(thread) uint32_t etMemContextS;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

struct NiRefObject {
    virtual ~NiRefObject();

    long refCount;
};

struct RefPointer {
    NiRefObject* object;

    RefPointer& operator=(const RefPointer& other)
    {
        NiRefObject* incoming = other.object;
        NiRefObject* old = object;
        if (incoming != old) {
            if (incoming)
                _InterlockedIncrement(&incoming->refCount);
            object = incoming;
            if (old && _InterlockedDecrement(&old->refCount) == 0)
                delete old;
        }
        return *this;
    }
};

struct SpellDispelData {
    void* key;
    uint32_t value;
    RefPointer object;
    SpellDispelData* next;
};

struct MagicTarget {
    void* unk00;
    SpellDispelData* pPostUpdateDispelList;

    void MagicTarget_QueueSpellDispel(void* key, const uint32_t& value, const RefPointer& object);
};

void MagicTarget::MagicTarget_QueueSpellDispel(void* apSpell, const uint32_t& ahCaster, const RefPointer& arspEffect)
{
    SavedContext saved = { etMemContextS };
    etMemContextS = 0x5c;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* memory = MemoryManager_Instance_cbuffer.Allocate(sizeof(SpellDispelData), 0, false);
    SpellDispelData* entry;
    if (memory) {
        entry = static_cast<SpellDispelData*>(memory);
        entry->key = 0;
        entry->value = 0;
        entry->object.object = 0;
        entry->next = 0;
    } else {
        entry = 0;
    }
    entry->key = apSpell;
    entry->value = ahCaster;
    entry->object = arspEffect;
    SpellDispelData* previous = pPostUpdateDispelList;
    pPostUpdateDispelList = entry;
    entry->next = previous;
    etMemContextS = saved.value;
}
}   // namespace ns_MagicTarget_QueueSpellDispel

// @f4 0x140c6de60  game/magic/MagicTarget.cpp:1070
namespace ns_MagicTarget_DispelQueuedSpells {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

class MemoryManager
{
public:
    void Deallocate(void* p, bool aligned);
    static __forceinline MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState((char*)&MemoryManager_Instance_cbuffer, (unsigned*)&MemoryManager_Instance_uiinitFence);
        return *(MemoryManager*)&MemoryManager_Instance_cbuffer;
    }
protected:
    static void MemoryManager_UpdateInitState(char* a, unsigned* b);
};

template <int A, int B>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& r) : uiHandle(r.uiHandle) {}
    unsigned int uiHandle;
};


template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H
{
public:
    BSPointerHandle(const BSPointerHandle& r) : H(r) {}
};

class MagicItem;

class ActiveEffect
{
public:
    virtual void DeleteThis(unsigned);
    volatile long refCount;
};

struct ActiveEffectPtr
{
    ActiveEffect* p;
    ~ActiveEffectPtr() { ActiveEffect* q = p; if (q && _InterlockedDecrement(&q->refCount) == 0) q->DeleteThis(1); }
};

class MagicTarget
{
public:
    struct SpellDispelData
    {
        const MagicItem* pSpell;
        BSPointerHandle<Actor> hCaster;
        ActiveEffectPtr spEffect;
        SpellDispelData* pNext;
        static __forceinline void operator delete(void* p) { MemoryManager::GetSingleton().Deallocate(p, false); }
    };
    virtual ~MagicTarget();
    bool Dispel(const MagicItem* apSpell, BSPointerHandle<Actor> ahCaster, ActiveEffect* apEffect);
    void DispelQueuedSpells();

    SpellDispelData* pPostUpdateDispelList;
    unsigned char ucFlags;
};

// src: PC_PDB_2019 0x140c6de60
void MagicTarget::DispelQueuedSpells()
{
    while (pPostUpdateDispelList)
    {
        SpellDispelData* pData = pPostUpdateDispelList;
        pPostUpdateDispelList = pPostUpdateDispelList->pNext;
        if (pData)
        {
            Dispel(pData->pSpell, pData->hCaster, pData->spEffect.p);
            delete pData;
        }
    }
}
}   // namespace ns_MagicTarget_DispelQueuedSpells

// @f4 0x140c6df40  game/magic/MagicTarget.cpp:140
namespace ns_ActiveEffectFactory_ReportAddTargetFailure {


class MagicTarget
{
public:
    struct AddTargetData;
    virtual ~MagicTarget();
    virtual bool AddTarget(AddTargetData& data);
    virtual TESObjectREFR* GetTargetStatsObject();
};


class TESBoundObject : public TESObject
{
    int16_t bounds[6];
    struct TemplateItems : BaseFormComponent, BSTArrayHeapAllocator, BSTArrayBase {} templateItems;
    BGSPreviewTransform previewTransform;
    BGSSoundTagComponent soundTag;
};

class MagicItem : public TESBoundObject, public TESFullName {};

static_assert(sizeof(TESBoundObject) == 0x68, "TESBoundObject layout");

namespace ActiveEffectFactory {

struct CheckTargetArgs
{
    enum FailReason { kNoFailure, kRejected, kTargetTooPowerful };

    MagicTarget* pTarget;
    Actor* pCaster;
    float fMagnitude;
    EffectSetting* pEffectSetting;
    MagicItem* pSpell;
    bool bDualCast;
    FailReason eFailReason;
};

void ReportAddTargetFailure(const CheckTargetArgs& arArgs);
}

extern Actor* TESObjectREFR_pPlayerRefr;
extern const char* sMagicEffectResisted_uValue_str;
int FormatTextBuffer(char* buffer, size_t capacity, const char* format, ...);

namespace SendHUDMessage {
void ShowHUDMessage(const char* text, const char* sound, bool showImmediately, bool allowDuplicate);
}

// src: PC_PDB_2019 0x140c6df40
void ActiveEffectFactory::ReportAddTargetFailure(const CheckTargetArgs& arArgs)
{
    if (arArgs.pCaster && arArgs.pCaster == TESObjectREFR_pPlayerRefr) {
        char msg[1024];
        msg[0] = '\0';
        if (arArgs.eFailReason != CheckTargetArgs::kTargetTooPowerful || !arArgs.pTarget)
            return;

        TESObjectREFR* target = arArgs.pTarget->GetTargetStatsObject();
        if (target && arArgs.pSpell && arArgs.pSpell->GetFullNameLength()) {
            const char* format = sMagicEffectResisted_uValue_str;
            const char* spell = arArgs.pSpell->GetFullName();
            const char* name = target->GetBaseFullName();
            FormatTextBuffer(msg, sizeof(msg), format, name, spell);
        }
        if (msg[0])
            SendHUDMessage::ShowHUDMessage(msg, nullptr, true, true);
    }
}
}   // namespace ns_ActiveEffectFactory_ReportAddTargetFailure

// @f4 0x140c6e050  game/magic/MagicTarget.cpp:343
namespace ns_MagicTarget_lambda_fcde67ea_operator_call {
uint64_t EffectItem_IsUsageMonitorEffect(uint64_t, uint64_t, uint64_t);

uint64_t MagicTarget_lambda_fcde67ea_operator_call(uint64_t self, uint64_t arspActiveEffect)
{
    const uint64_t value131 = *reinterpret_cast<const uint64_t*>(arspActiveEffect);
    if (!(value131 == 0)) {
        const uint64_t value241 = *reinterpret_cast<const uint64_t*>(self);
        const uint64_t value271 = *reinterpret_cast<const uint64_t*>(value241);
        const uint64_t value301 = *reinterpret_cast<const uint64_t*>(value131 + 0x48);
        if (!(value301 != value271)) {
            const uint32_t value361 = *reinterpret_cast<const uint32_t*>(value131 + 0x84);
            if (!((static_cast<uint8_t>(((static_cast<uint64_t>((value361 >> 15)) & 0xffffffffffffff00ULL) | (~static_cast<uint8_t>((value361 >> 15))))) & 1) == 0)) {
                const uint64_t value511 = *reinterpret_cast<const uint64_t*>(value131 + 0x50);
                const uint64_t callResult551 = EffectItem_IsUsageMonitorEffect(value511, arspActiveEffect, value271);
                if (!(static_cast<uint8_t>(callResult551) != 0)) {
                    const uint64_t value641 = *reinterpret_cast<const uint64_t*>(self + 0x8);
                    const uint64_t value681 = *reinterpret_cast<const uint64_t*>(value641);
                    const uint64_t value711 = *reinterpret_cast<const uint64_t*>(arspActiveEffect);
                    if (!(value711 == value681)) {
                        const uint64_t value761 = *reinterpret_cast<const uint64_t*>(self + 0x10);
                        *reinterpret_cast<uint8_t*>(value761) = 0;
                    }
                }
            }
        }
    }
    const uint64_t value831 = *reinterpret_cast<const uint64_t*>(self + 0x10);
    const uint8_t value941 = *reinterpret_cast<const uint8_t*>(value831);
    return static_cast<uint8_t>(value941 != static_cast<uint8_t>(0));
}
}   // namespace ns_MagicTarget_lambda_fcde67ea_operator_call

// @f4 0x140c6e0e0  game/magic/MagicTarget.cpp:365
namespace ns_MagicTarget_lambda_02bc31ec_operator_call {
extern "C" void* ActiveEffect_QEffectSetting(void* ptr);

struct Cls {
    void* unk00;
    uint8_t* unk08;
    void** unk10;
};

extern "C" bool MagicTarget_lambda_02bc31ec_operator_call(Cls* self, void** arspActiveEffect)
{
    void* rcx = *arspActiveEffect;
    if (rcx != nullptr) {
        void* rax = ActiveEffect_QEffectSetting(rcx);
        void* r8 = self->unk00;
        int r9d = *static_cast<int*>(r8);
        if (*reinterpret_cast<int*>(static_cast<uint8_t*>(rax) + 0xd0) == r9d) {
            uint8_t* rax2 = self->unk08;
            if (*rax2 != 0) {
                goto store;
            }
            void* rax3 = *arspActiveEffect;
            uint32_t ecx = *reinterpret_cast<uint32_t*>(static_cast<uint8_t*>(rax3) + 0x84);
            ecx >>= 0xf;
            uint8_t cl = static_cast<uint8_t>(~ecx);
            if ((cl & 1) == 0) {
                goto done;
            }
        store:
            void** rcx2 = self->unk10;
            void* rax4 = *arspActiveEffect;
            *rcx2 = rax4;
        }
    }
done:
    void** rcx3 = self->unk10;
    return *rcx3 == nullptr;
}
}   // namespace ns_MagicTarget_lambda_02bc31ec_operator_call

// @f4 0x140c6e170  game/magic/MagicTarget.cpp:384
namespace ns_MagicTarget_lambda_8cf0d581_operator_call {
class MagicItem;
class TESBoundObject;

struct ActiveEffect
{
    uint64_t unknown00, unknown08, unknown10, unknown18, unknown20, unknown28;
    uint64_t unknown30, unknown38, unknown40;
    MagicItem* pSpell;
    EffectItem* pEffect;
    MagicTarget* pTarget;
    TESBoundObject* pSource;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class iterator
    {
    public:
        iterator(T* apEntry) : entry(apEntry) {}
        T& operator*() const { return *entry; }
        iterator& operator++() { ++entry; return *this; }
        bool operator!=(const iterator& arOther) const { return entry != arOther.entry; }

    private:
        T* entry;
    };

    iterator begin() const
    {
        return iterator(!size ? nullptr : static_cast<T*>(data));
    }

    iterator end() const
    {
        return iterator(!size ? nullptr : static_cast<T*>(data) + size);
    }
};

class ActiveEffectList
{
public:
    BSTArray<ActiveEffect*> effects;
    uint8_t traversalCount;
};

class MagicTarget
{
public:
    virtual ~MagicTarget();
    virtual void AddTarget();
    virtual void GetTargetStatsObject();
    virtual void MagicTargetIsActor();
    virtual void IsInvulnerable();
    virtual void InvalidateCommandedActorEffect();
    virtual void CanAddActiveEffect();
    virtual ActiveEffectList* GetActiveEffectList();
};

struct ActiveEffectSearch
{
    MagicTarget* target;
    bool* found;
    TESBoundObject* const* source;
};

int MagicTarget_lambda_8cf0d581_operator_call(const ActiveEffectSearch* search, MagicItem* apEnch)
{
    if (apEnch)
    {
        bool* found = search->found;
        TESBoundObject* const* source = search->source;
        ActiveEffectList* list = search->target->GetActiveEffectList();
        if (list)
        {
            ++list->traversalCount;
            for (ActiveEffect* effect : list->effects)
            {
                *found = effect && effect->pSpell == apEnch && effect->pSource == *source;
                if (*found)
                    break;
            }
            --list->traversalCount;
        }
    }
    return *search->found ? 0 : 1;
}
}   // namespace ns_MagicTarget_lambda_8cf0d581_operator_call

// @f4 0x140c6e2d0  game/magic/MagicTarget.cpp:410
namespace ns_MagicTarget_lambda_1b8a4bc1_operator_call {
void* ActiveEffect_QEffectSetting(void* item);

// A visitor: records whether the item resolves to the target; stops on the first match.
struct Visitor
{
    int MagicTarget_lambda_1b8a4bc1_operator_call(void* const* item);

    bool*  found;  // 0x00
    void** target; // 0x08
};

int Visitor::MagicTarget_lambda_1b8a4bc1_operator_call(void* const* arspActiveEffect)
{
    *found = *arspActiveEffect && ActiveEffect_QEffectSetting(*arspActiveEffect) == *target;
    return *found == false;
}
}   // namespace ns_MagicTarget_lambda_1b8a4bc1_operator_call

// @f4 0x140c6e3a0  game/magic/MagicTarget.cpp:490
namespace ns_MagicTarget_lambda_777eb10d_operator_call {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)


class EffectItem
{
public:
    unsigned int GetHostileFlag(void) const;
};

class ActiveEffect
{
public:
    bool IsCaster(class Actor const* actor) const;

    unsigned char unknown000[0x50];
    EffectItem* effect;
};

struct Item
{
    ActiveEffect* active;
};

struct Output
{
    bool* flag;
    Actor** actor;
};

int MagicTarget_lambda_777eb10d_operator_call(Output* object, Item* arspActiveEffect)
{
    *object->flag = arspActiveEffect->active
        && (uint8_t)arspActiveEffect->active->effect->GetHostileFlag()
        && arspActiveEffect->active->IsCaster(*object->actor);
    return *object->flag == false;
}
}   // namespace ns_MagicTarget_lambda_777eb10d_operator_call

// @f4 0x140c6e430  game/magic/MagicTarget.cpp:508
namespace ns_MagicTarget_lambda_46f3ff28_operator_call {
extern "C" void* ActiveEffect_QEffectSetting(void* self);
extern "C" float ActiveEffect_GetMagnitude(void* self);

struct Cls {
    void** unk00;
    float* unk08;
};

extern "C" int MagicTarget_lambda_46f3ff28_operator_call(Cls* self, void** arspActiveEffect)
{
    void* p = *arspActiveEffect;
    if (p != nullptr) {
        void* r = ActiveEffect_QEffectSetting(p);
        void** table = self->unk00;
        if (r == *table) {
            float v = ActiveEffect_GetMagnitude(*arspActiveEffect);
            *self->unk08 = v;
            return BSContainer::Stop;
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_MagicTarget_lambda_46f3ff28_operator_call

// @f4 0x140c6e4b0  game/magic/MagicTarget.cpp:533
namespace ns_MagicTarget_lambda_0269be6f_operator_call {
float ActiveEffect_GetMagnitude(uint64_t, uint64_t);

uint32_t MagicTarget_lambda_0269be6f_operator_call(uint64_t self, uint64_t arspActiveEffect)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arspActiveEffect);
    if (value1 == 0) {
        return BSContainer::Continue;
    }
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(self);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(value2);
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(value1 + 0x50);
    if (value4 != value3) {
        return BSContainer::Continue;
    }
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(self + 0x8);
    const float callResult1 = ActiveEffect_GetMagnitude(value1, value3);
    const float value7 = *reinterpret_cast<const float*>(value5);
    *reinterpret_cast<float*>(value5) = (callResult1 + value7);
    return BSContainer::Continue;
}
}   // namespace ns_MagicTarget_lambda_0269be6f_operator_call

// @f4 0x140c6e4f0  game/magic/MagicTarget.cpp:614
namespace ns_CalcEffectiveMagnitude {
// The effect state the scalars are taken from.  src: reasoned name
struct EffectState {
    uint8_t m_pad00[0x70];      // 0x00
    uint32_t m_uFlags70;        // 0x70
    uint8_t m_pad74[0x2c];      // 0x74
    float m_fPitch;             // 0xa0
    uint8_t m_padA4[0x20];      // 0xa4
    float m_fRangeMax;          // 0xc4
    float m_fRangeMin;          // 0xc8
};

// The object that owns the effect state.  src: reasoned name
struct EffectOwner {
    uint8_t m_pad00[0x10];      // 0x00
    EffectState* m_pState;      // 0x10
};

// Returns the number of live instances of the effect.  src: traced callee
extern "C" int32_t EffectItem_GetDuration(void* self);

// Applies the effect parameters.  src: traced callee
extern "C" void MagicFormulas_CalcActiveEffectMagnitude(float first, float second, float third,
                              float fourth, float fifth);

// Re-applies the effect with the state's current parameters.  src: reasoned name
float CalcEffectiveMagnitude(EffectOwner* apEffectItem)
{
    // Each parameter is read from the state as it is muted, so the muted flag
    // word is consulted again for every value.
    EffectState* state1 = apEffectItem->m_pState;
    float rangeMax = (state1->m_uFlags70 & 0x600) == 0 ? state1->m_fRangeMax : 0.0f;

    EffectState* state2 = apEffectItem->m_pState;
    float pitch = (state2->m_uFlags70 & 0x600) == 0 ? state2->m_fPitch : 0.0f;

    EffectState* state3 = apEffectItem->m_pState;
    float rangeMin = (state3->m_uFlags70 & 0x600) == 0 ? state3->m_fRangeMin : 0.0f;

    EffectState* state4 = apEffectItem->m_pState;
    float offset = (state4->m_uFlags70 & 0x600) == 0 ? state4->m_fRangeMin : 0.0f;

    int32_t count = EffectItem_GetDuration(apEffectItem);
    MagicFormulas_CalcActiveEffectMagnitude(0.0f, (float)count + offset, rangeMin, pitch, rangeMax);

    return 0.0f;
}
}   // namespace ns_CalcEffectiveMagnitude

// @f4 0x140c6e5e0  game/magic/MagicTarget.cpp:909
namespace ns_MagicTarget_lambda_52cab948_operator_call {

// An image space modifier (a form)
class TESImageSpaceModifier : public TESForm
{
};

class ImageSpaceModifierInstanceForm
{
public:
    static ImageSpaceModifierInstanceForm* TriggerIfNotActive(TESImageSpaceModifier* apModifier, float afStrength, NiAVObject* apObject);
};


// Manager of the default objects
class TESFileArray;
class BGSDefaultObjectManager : public BSTSingletonImplicit<BGSDefaultObjectManager>
{
public:
    void* unk00;   // 0x00
    TESFileArray* SourceFiles_pArray;   // 0x08
    void* unk10;   // 0x10
    void* unk18;   // 0x18
    void* unk20;   // 0x20
    void* unk28;   // 0x28
    void* unk30;   // 0x30
    void* unk38;   // 0x38
    void* unk40;   // 0x40
    void* unk48;   // 0x48
    void* unk50;   // 0x50
    void* unk58;   // 0x58
    void* unk60;   // 0x60
    void* unk68;   // 0x68
    void* unk70;   // 0x70
    void* unk78;   // 0x78
    void* unk80;   // 0x80
    void* unk88;   // 0x88
    void* unk90;   // 0x90
    void* unk98;   // 0x98
    void* unkA0;   // 0xa0
    void* unkA8;   // 0xa8
    void* unkB0;   // 0xb0
    void* unkB8;   // 0xb8
    TESForm* unkC0;   // 0xc0: an image space modifier
};

// An item (spell, ingredient or potion) whose effect has an archetype; only that virtual slot is used here
class MagicItem
{
public:
    virtual void unresolved_vfunc_000();
    virtual void unresolved_vfunc_001();
    virtual void unresolved_vfunc_002();
    virtual void unresolved_vfunc_003();
    virtual void unresolved_vfunc_004();
    virtual void unresolved_vfunc_005();
    virtual void unresolved_vfunc_006();
    virtual void unresolved_vfunc_007();
    virtual void unresolved_vfunc_008();
    virtual void unresolved_vfunc_009();
    virtual void unresolved_vfunc_010();
    virtual void unresolved_vfunc_011();
    virtual void unresolved_vfunc_012();
    virtual void unresolved_vfunc_013();
    virtual void unresolved_vfunc_014();
    virtual void unresolved_vfunc_015();
    virtual void unresolved_vfunc_016();
    virtual void unresolved_vfunc_017();
    virtual void unresolved_vfunc_018();
    virtual void unresolved_vfunc_019();
    virtual void unresolved_vfunc_020();
    virtual void unresolved_vfunc_021();
    virtual void unresolved_vfunc_022();
    virtual void unresolved_vfunc_023();
    virtual void unresolved_vfunc_024();
    virtual void unresolved_vfunc_025();
    virtual void unresolved_vfunc_026();
    virtual void unresolved_vfunc_027();
    virtual void unresolved_vfunc_028();
    virtual void unresolved_vfunc_029();
    virtual void unresolved_vfunc_030();
    virtual void unresolved_vfunc_031();
    virtual void unresolved_vfunc_032();
    virtual void unresolved_vfunc_033();
    virtual void unresolved_vfunc_034();
    virtual void unresolved_vfunc_035();
    virtual void unresolved_vfunc_036();
    virtual void unresolved_vfunc_037();
    virtual void unresolved_vfunc_038();
    virtual void unresolved_vfunc_039();
    virtual void unresolved_vfunc_040();
    virtual void unresolved_vfunc_041();
    virtual void unresolved_vfunc_042();
    virtual void unresolved_vfunc_043();
    virtual void unresolved_vfunc_044();
    virtual void unresolved_vfunc_045();
    virtual void unresolved_vfunc_046();
    virtual void unresolved_vfunc_047();
    virtual void unresolved_vfunc_048();
    virtual void unresolved_vfunc_049();
    virtual void unresolved_vfunc_050();
    virtual void unresolved_vfunc_051();
    virtual void unresolved_vfunc_052();
    virtual void unresolved_vfunc_053();
    virtual void unresolved_vfunc_054();
    virtual void unresolved_vfunc_055();
    virtual void unresolved_vfunc_056();
    virtual void unresolved_vfunc_057();
    virtual void unresolved_vfunc_058();
    virtual void unresolved_vfunc_059();
    virtual void unresolved_vfunc_060();
    virtual void unresolved_vfunc_061();
    virtual void unresolved_vfunc_062();
    virtual void unresolved_vfunc_063();
    virtual void unresolved_vfunc_064();
    virtual void unresolved_vfunc_065();
    virtual void unresolved_vfunc_066();
    virtual void unresolved_vfunc_067();
    virtual void unresolved_vfunc_068();
    virtual void unresolved_vfunc_069();
    virtual void unresolved_vfunc_070();
    virtual void unresolved_vfunc_071();
    virtual void unresolved_vfunc_072();
    virtual void unresolved_vfunc_073();
    virtual void unresolved_vfunc_074();
    virtual void unresolved_vfunc_075();
    virtual void unresolved_vfunc_076();
    virtual void unresolved_vfunc_077();
    virtual void unresolved_vfunc_078();
    virtual void unresolved_vfunc_079();
    virtual void unresolved_vfunc_080();
    virtual void unresolved_vfunc_081();
    virtual void unresolved_vfunc_082();
    virtual void unresolved_vfunc_083();
    virtual void unresolved_vfunc_084();
    virtual void unresolved_vfunc_085();
    virtual void unresolved_vfunc_086();
    virtual void unresolved_vfunc_087();
    virtual void unresolved_vfunc_088();
    virtual void unresolved_vfunc_089();
    virtual void unresolved_vfunc_090();
    virtual void unresolved_vfunc_091();
    virtual void unresolved_vfunc_092();
    virtual void unresolved_vfunc_093();
    virtual void unresolved_vfunc_094();
    virtual void unresolved_vfunc_095();
    virtual void unresolved_vfunc_096();
    virtual void unresolved_vfunc_097();
    virtual void unresolved_vfunc_098();
    virtual void unresolved_vfunc_099();
    virtual void unresolved_vfunc_100();
    virtual void unresolved_vfunc_101();
    virtual void unresolved_vfunc_102();
    virtual int unresolved_vfunc_103();   // +0x338: the archetype of the effect
    virtual void unresolved_vfunc_104();
    virtual void unresolved_vfunc_105();
    virtual void unresolved_vfunc_106();
    virtual void unresolved_vfunc_107();
    virtual void unresolved_vfunc_108();
    virtual void unresolved_vfunc_109();
    virtual void unresolved_vfunc_110();
    virtual void unresolved_vfunc_111();
    virtual void unresolved_vfunc_112();
    virtual void unresolved_vfunc_113();
    virtual void unresolved_vfunc_114();
    virtual void unresolved_vfunc_115();
    virtual void unresolved_vfunc_116();
    virtual void unresolved_vfunc_117();
};

class BGSTransform;
class EffectSetting;
class QueuedFile;
class BGSMaterialSwap;
class BGSEquipSlot;
class DestructibleObjectData;
class BGSSoundDescriptorForm;
class SpellItem;
class AlchemyItem : public MagicItem
{
public:
    TESFileArray* SourceFiles_pArray;   // 0x08
    void* unk10;   // 0x10
    void* unk18;   // 0x18
    void* unk20;   // 0x20
    void* unk28;   // 0x28
    void* unk30;   // 0x30
    void* ObjectTemplate_ItemA_pBuffer;   // 0x38
    void* unk40;   // 0x40
    void* unk48;   // 0x48
    void* unk50;   // 0x50
    BGSTransform* PreviewTransform_pTransform;   // 0x58
    void* SoundTagComponent;   // 0x60
    void* unk68;   // 0x68
    void* strFullName_StringData_pData;   // 0x70
    void* unk78;   // 0x78
    void* unk80;   // 0x80
    void* pKeywordsA;   // 0x88
    void* unk90;   // 0x90
    void* listOfEffects_pBuffer;   // 0x98
    void* unkA0;   // 0xa0
    void* unkA8;   // 0xa8
    void* unkB0;   // 0xb0
    EffectSetting* pAVEffectSetting;   // 0xb8
    void* unkC0;   // 0xc0
    QueuedFile* spPreloadedItem_pPtr;   // 0xc8
    void* unkD0;   // 0xd0
    void* cModel_pData;   // 0xd8
    void* pTexturesA;   // 0xe0
    void* pMaterialsA;   // 0xe8
    void* pAddonsA;   // 0xf0
    void* unkF8;   // 0xf8
    BGSMaterialSwap* pSwapForm;   // 0x100
    void* unk108;   // 0x108
    void* unk110;   // 0x110
    void* TextureName_pData;   // 0x118
    void* unk120;   // 0x120
    void* unk128;   // 0x128
    void* Icon_TextureName_pData;   // 0x130
    void* unk138;   // 0x138
    void* unk140;   // 0x140
    void* unk148;   // 0x148
    BGSEquipSlot* pEquipSlot;   // 0x150
    void* unk158;   // 0x158
    DestructibleObjectData* pData;   // 0x160
    void* unk168;   // 0x168
    BGSSoundDescriptorForm* pPickupSound;   // 0x170
    BGSSoundDescriptorForm* pPutdownSound;   // 0x178
    void* unk180;   // 0x180
    BGSSoundDescriptorForm* pCraftingUseSound;   // 0x188
    void* unk190;   // 0x190
    void* unk198;   // 0x198
    void* unk1A0;   // 0x1a0
    void* unk1A8;   // 0x1a8
    SpellItem* data_pAddictionItem;   // 0x1b0
};

class ActiveEffect;
class MagicTarget
{
public:
    bool IsLastEffect(MagicItem* apItem, ActiveEffect* apEffect);
    bool IsAddicted(AlchemyItem* apItem);
};

class Visitor;

// The dynamic array on a heap block: the block (with the buffer and its capacity) first, then the number of items
template <class T, class Allocator = BSScrapArrayAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    uint32_t Add(const T& arItem)
    {
        uint32_t uiIndex = AddUninitialized();
        if (uiIndex != -1)
        {
            T* pItem = (T*)data + uiIndex;
            if (pItem)
                *pItem = arItem;
        }
        return uiIndex;
    }

private:
    uint32_t AddUninitialized()
    {
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        return BSTArrayBase::AddUninitialized(functor, capacity, sizeof(T));
    }
};

template <class T>
class BSTSmartPointer
{
public:
    T* get() const { return _ptr; }

    T* _ptr;   // 0x00
};

// Result of a for-each visitor
enum ForEachResult
{
    VisitStop = 0,
    VisitContinue = 1
};

// An active effect on a target
class NiNode;
class EffectItem;
class TESBoundObject;
class ActiveEffect
{
public:
    bool ShouldUpdate() const;

    void* unk00;   // 0x00
    void* unk08;   // 0x08
    void* unk10;   // 0x10
    ActiveEffect* HitEffectController_pEffect;   // 0x18
    void* unk20;   // 0x20
    void* unk28;   // 0x28
    void* unk30;   // 0x30
    void* unk38;   // 0x38
    NiNode* spSourceNode_m_pObject;   // 0x40
    MagicItem* pSpell;   // 0x48: the item the effect comes from
    EffectItem* pEffect;   // 0x50
    MagicTarget* pTarget;   // 0x58: the target of the effect
    TESBoundObject* pSource;   // 0x60
    void* pHitEffects;   // 0x68
    MagicItem* pDisplacementSpell;   // 0x70
    void* unk78;   // 0x78
    unsigned int fMagnitude;   // 0x80
    unsigned int uiFlags;   // 0x84: flags

protected:
    void UpdateEffect(float afDeltaTime);

public:
    friend ForEachResult MagicTarget_lambda_52cab948_operator_call(Visitor* apVisitor, const BSTSmartPointer<ActiveEffect>* apEffect);
};


class PlayerCharacter : public TESObjectREFR, public MagicTarget
{
};

extern PlayerCharacter* pPlayer_2;

// A visitor of a for-each over the active effects: the time passed since the last update and the list that
// receives the effects found with flag 31 set and flag 30 clear
class Visitor
{
public:
    float* unk00;   // 0x00
    BSTArray<ActiveEffect*>* visited;   // 0x08
};

// The visitor of a for-each over the active effects: updates every effect that should be updated; when flag 31
// of an effect was clear before and flag 18 is set, sets flag 31 and, if the target of the effect is the player
// and its item is the last one of that kind and not one the player is addicted to, starts an image space
// modifier; puts every effect with flag 31 set and flag 30 clear into the visitor's list
ForEachResult MagicTarget_lambda_52cab948_operator_call(Visitor* apVisitor, const BSTSmartPointer<ActiveEffect>* arspActiveEffect)
{
    ActiveEffect* pEffect = arspActiveEffect->get();
    if (pEffect)
    {
        const bool bFlag31 = (bool)((pEffect->uiFlags >> 0x1f) & 1);
        if (pEffect->ShouldUpdate())
        {
            pEffect->UpdateEffect(*apVisitor->unk00);
        }
        if (!bFlag31 && (bool)((pEffect->uiFlags >> 0x12) & 1))
        {
            AlchemyItem* pDrug = (AlchemyItem*)pEffect->pSpell;
            MagicTarget* pTarget = pEffect->pTarget;
            pEffect->uiFlags |= 0x80000000;
            if (pTarget == pPlayer_2 && pDrug->unresolved_vfunc_103() == 7 && pTarget->IsLastEffect(pDrug, pEffect))
            {
                if (!(pDrug->unresolved_vfunc_103() == 7 && pTarget->IsAddicted(pDrug)))
                {
                    if (pDrug->data_pAddictionItem)
                    {
                        TESImageSpaceModifier* pModifier = dynamic_cast<TESImageSpaceModifier*>(BGSDefaultObjectManager::QInstance().unkC0);
                        if (pModifier)
                        {
                            ImageSpaceModifierInstanceForm::TriggerIfNotActive(pModifier, 1.0f, 0);
                        }
                    }
                }
            }
        }
        if ((bool)((pEffect->uiFlags >> 0x1f) & 1) && !(bool)((pEffect->uiFlags >> 0x1e) & 1))
        {
            apVisitor->visited->Add(pEffect);
        }
    }
    return VisitContinue;
}
}   // namespace ns_MagicTarget_lambda_52cab948_operator_call

// @f4 0x140c6e7e0  game/magic/MagicTarget.cpp:1126
namespace ns_MagicTarget_lambda_05ee6a9e_operator_call {
extern uint32_t BSUntypedPointerHandle_21_5_hNull;

class MagicItem;


template <int Bits, int Gen>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : m_uiHandle(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arOther) : m_uiHandle(arOther.m_uiHandle) {}
    uint32_t m_uiHandle;
};


class TESBoundObject;
class ActiveEffect {
public:
    void Dispel(bool abForce);

    bool IsFlagSet(uint32_t auiBit) const {
        return (static_cast<uint8_t>(uiFlags >> auiBit) & 1) != 0;
    }

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hCaster;
    uint32_t unk3C;
    uint64_t spSourceNode_m_pObject;
    MagicItem* pSpell;
    EffectItem* pEffect;
    uint64_t pTarget;
    TESBoundObject* pSource;
    uint64_t unk68, unk70, unk78;
    uint32_t fMagnitude;
    uint32_t uiFlags;
};

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class TPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* pPtr;
};

struct DispelEffectFunctor;

class MagicTarget {
public:
    uint64_t unk00, unk08;
    uint8_t ucFlags;

private:
    friend struct DispelEffectFunctor;
    void QueueSpellDispel(
        const MagicItem* apSpell,
        BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahCaster,
        const BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount>& arspActiveEffect);
};

struct DispelEffectFunctor {
    MagicItem* const* ppSpell;
    const BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >* phCaster;
    ActiveEffect* const* ppMatchEffect;
    bool* pbStop;
    MagicTarget* pTarget;
    bool* pbDispelled;

    unsigned int operator()(const BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount>& arspActiveEffect) const;
};

// src: PC_PDB_2019 0x140c6e7e0
unsigned int DispelEffectFunctor::operator()(
    const BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount>& arspActiveEffect) const {
    ActiveEffect* pEffect = arspActiveEffect.pPtr;
    unsigned int uiResult = 0;
    if (pEffect && !pEffect->IsFlagSet(18)) {
        if (pEffect->pSpell == *ppSpell) {
            uint32_t uiCaster = phCaster->m_uiHandle;
            if (uiCaster == BSUntypedPointerHandle_21_5_hNull || pEffect->hCaster.m_uiHandle == uiCaster) {
                int bMatches = 1;
                if (*ppMatchEffect) {
                    bMatches = ((*ppMatchEffect)->pSource == pEffect->pSource);
                }
                if (bMatches) {
                    bool bDispel = true;
                    if (*ppMatchEffect) {
                        bDispel = !pEffect->pEffect->Compare((*ppMatchEffect)->pEffect);
                        *pbStop = !bDispel;
                    }
                    if (bDispel) {
                        if (pTarget->ucFlags & 1) {
                            pTarget->QueueSpellDispel(*ppSpell, *phCaster, arspActiveEffect);
                        } else {
                            pEffect->Dispel(true);
                        }
                        *pbDispelled = true;
                    }
                }
            }
        }
    }
    return *pbStop ? 1 : 0;
}
}   // namespace ns_MagicTarget_lambda_05ee6a9e_operator_call

// @f4 0x140c6e910  game/magic/MagicTarget.cpp:1169
namespace ns_MagicTarget_lambda_592734d0_operator_call {
struct Entry {
    char pad[0x48];
    void* ownerKey;
    void* categoryKey;
    char pad2[0x84 - 0x58];
    uint32_t flags;

    bool IsHidden() const { return ((flags >> 18) & 1) != 0; }
};

struct Filter {
    void** ownerKey;
    void** requiredTag;
    void** categoryKey;
    bool* keepGoing;
};

bool ActiveEffect_IsCaster(Entry* entry, void* tag);
void ActiveEffect_Dispel(Entry* entry, bool value);

int MagicTarget_lambda_592734d0_operator_call(Filter* filter, Entry** arspActiveEffect)
{
    Entry* entry = *arspActiveEffect;
    if (entry && !entry->IsHidden() && entry->ownerKey == *filter->ownerKey) {
        void* tag = *filter->requiredTag;
        if (!tag || ActiveEffect_IsCaster(entry, tag)) {
            if (entry->categoryKey == *filter->categoryKey) {
                ActiveEffect_Dispel(entry, true);
                if (*filter->keepGoing) {
                    return BSContainer::Stop;
                }
            }
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_MagicTarget_lambda_592734d0_operator_call

// @f4 0x140c6e9b0  game/magic/MagicTarget.cpp:1193
namespace ns_MagicTarget_lambda_603a3462_operator_call {
// A magic effect (the definition of an effect); only two of its virtual slots are used here
class MagicItem
{
public:
    virtual void unresolved_vfunc_000();
    virtual void unresolved_vfunc_001();
    virtual void unresolved_vfunc_002();
    virtual void unresolved_vfunc_003();
    virtual void unresolved_vfunc_004();
    virtual void unresolved_vfunc_005();
    virtual void unresolved_vfunc_006();
    virtual void unresolved_vfunc_007();
    virtual void unresolved_vfunc_008();
    virtual void unresolved_vfunc_009();
    virtual void unresolved_vfunc_010();
    virtual void unresolved_vfunc_011();
    virtual void unresolved_vfunc_012();
    virtual void unresolved_vfunc_013();
    virtual void unresolved_vfunc_014();
    virtual void unresolved_vfunc_015();
    virtual void unresolved_vfunc_016();
    virtual void unresolved_vfunc_017();
    virtual void unresolved_vfunc_018();
    virtual void unresolved_vfunc_019();
    virtual void unresolved_vfunc_020();
    virtual void unresolved_vfunc_021();
    virtual void unresolved_vfunc_022();
    virtual void unresolved_vfunc_023();
    virtual void unresolved_vfunc_024();
    virtual void unresolved_vfunc_025();
    virtual void unresolved_vfunc_026();
    virtual void unresolved_vfunc_027();
    virtual void unresolved_vfunc_028();
    virtual void unresolved_vfunc_029();
    virtual void unresolved_vfunc_030();
    virtual void unresolved_vfunc_031();
    virtual void unresolved_vfunc_032();
    virtual void unresolved_vfunc_033();
    virtual void unresolved_vfunc_034();
    virtual void unresolved_vfunc_035();
    virtual void unresolved_vfunc_036();
    virtual void unresolved_vfunc_037();
    virtual void unresolved_vfunc_038();
    virtual void unresolved_vfunc_039();
    virtual void unresolved_vfunc_040();
    virtual void unresolved_vfunc_041();
    virtual void unresolved_vfunc_042();
    virtual void unresolved_vfunc_043();
    virtual void unresolved_vfunc_044();
    virtual void unresolved_vfunc_045();
    virtual void unresolved_vfunc_046();
    virtual void unresolved_vfunc_047();
    virtual void unresolved_vfunc_048();
    virtual void unresolved_vfunc_049();
    virtual void unresolved_vfunc_050();
    virtual void unresolved_vfunc_051();
    virtual void unresolved_vfunc_052();
    virtual void unresolved_vfunc_053();
    virtual void unresolved_vfunc_054();
    virtual void unresolved_vfunc_055();
    virtual void unresolved_vfunc_056();
    virtual void unresolved_vfunc_057();
    virtual void unresolved_vfunc_058();
    virtual void unresolved_vfunc_059();
    virtual void unresolved_vfunc_060();
    virtual void unresolved_vfunc_061();
    virtual void unresolved_vfunc_062();
    virtual void unresolved_vfunc_063();
    virtual void unresolved_vfunc_064();
    virtual void unresolved_vfunc_065();
    virtual void unresolved_vfunc_066();
    virtual void unresolved_vfunc_067();
    virtual void unresolved_vfunc_068();
    virtual void unresolved_vfunc_069();
    virtual void unresolved_vfunc_070();
    virtual void unresolved_vfunc_071();
    virtual void unresolved_vfunc_072();
    virtual void unresolved_vfunc_073();
    virtual void unresolved_vfunc_074();
    virtual void unresolved_vfunc_075();
    virtual void unresolved_vfunc_076();
    virtual void unresolved_vfunc_077();
    virtual void unresolved_vfunc_078();
    virtual void unresolved_vfunc_079();
    virtual void unresolved_vfunc_080();
    virtual void unresolved_vfunc_081();
    virtual void unresolved_vfunc_082();
    virtual void unresolved_vfunc_083();
    virtual void unresolved_vfunc_084();
    virtual void unresolved_vfunc_085();
    virtual void unresolved_vfunc_086();
    virtual void unresolved_vfunc_087();
    virtual void unresolved_vfunc_088();
    virtual void unresolved_vfunc_089();
    virtual void unresolved_vfunc_090();
    virtual void unresolved_vfunc_091();
    virtual void unresolved_vfunc_092();
    virtual void unresolved_vfunc_093();
    virtual void unresolved_vfunc_094();
    virtual void unresolved_vfunc_095();
    virtual void unresolved_vfunc_096();
    virtual void unresolved_vfunc_097();
    virtual void unresolved_vfunc_098();
    virtual void unresolved_vfunc_099();
    virtual void unresolved_vfunc_100();
    virtual void unresolved_vfunc_101();
    virtual void unresolved_vfunc_102();
    virtual int unresolved_vfunc_103();   // +0x338: the archetype of the effect
    virtual void unresolved_vfunc_104();
    virtual void unresolved_vfunc_105();
    virtual void unresolved_vfunc_106();
    virtual void unresolved_vfunc_107();
    virtual void unresolved_vfunc_108();
    virtual void unresolved_vfunc_109();
    virtual void unresolved_vfunc_110();
    virtual void unresolved_vfunc_111();
    virtual void unresolved_vfunc_112();
    virtual void unresolved_vfunc_113();
    virtual void unresolved_vfunc_114();
    virtual void unresolved_vfunc_115();
    virtual void unresolved_vfunc_116();
    virtual bool unresolved_vfunc_117();   // +0x3a8
};

class MagicTarget;
class TESBoundObject;
class MagicItem;
class ActiveEffect
{
public:
    void Dispel(bool abForce);

    MagicItem* GetMagicEffect() const { return pSpell; }

    void* unk00;   // 0x00
    void* unk08;   // 0x08
    void* unk10;   // 0x10
    ActiveEffect* HitEffectController_pEffect;   // 0x18
    void* unk20;   // 0x20
    void* unk28;   // 0x28
    void* unk30;   // 0x30
    void* unk38;   // 0x38
    NiNode* spSourceNode_m_pObject;   // 0x40
    MagicItem* pSpell;   // 0x48: the magic effect this active effect was made from
    EffectItem* pEffect;   // 0x50
    MagicTarget* pTarget;   // 0x58
    TESBoundObject* pSource;   // 0x60
    void* pHitEffects;   // 0x68
    MagicItem* pDisplacementSpell;   // 0x70
    void* unk78;   // 0x78
    unsigned int fMagnitude;   // 0x80
    unsigned int uiFlags;   // 0x84: flags, bit 0x12 keeps an effect from being dispelled
};

template <class T>
class BSTSmartPointer
{
public:
    T* get() const { return _ptr; }

    T* _ptr;   // 0x00
};

// Result of a for-each visitor
enum ForEachResult
{
    VisitStop = 0,
    VisitContinue = 1
};

// A visitor that dispels effects of one archetype; its first field points to that archetype's value
class Visitor
{
public:
    int* unk00;   // 0x00
};

// The visitor of a for-each over the active effects: dispels every effect that may be dispelled and whose
// archetype is the visitor's value, or is of archetype 7 with the effect's flag set when the value is 5
ForEachResult MagicTarget_lambda_603a3462_operator_call(Visitor* apVisitor, const BSTSmartPointer<ActiveEffect>* arspActiveEffect)
{
    ActiveEffect* pEffect = arspActiveEffect->get();
    if (pEffect && !((bool)((pEffect->uiFlags >> 0x12) & 1)))
    {
        MagicItem* pArchetype = pEffect->GetMagicEffect();
        MagicItem* pMatch = (pArchetype->unresolved_vfunc_103() == 7) ? pEffect->GetMagicEffect() : 0;
        const bool bFlag = pMatch ? pMatch->unresolved_vfunc_117() : false;
        const int iValue = *apVisitor->unk00;
        if (pEffect->GetMagicEffect()->unresolved_vfunc_103() == iValue || (bFlag && iValue == 5))
        {
            pEffect->Dispel(true);
        }
    }
    return VisitContinue;
}
}   // namespace ns_MagicTarget_lambda_603a3462_operator_call

// @f4 0x140c6ea80  game/magic/MagicTarget.cpp:1220
namespace ns_MagicTarget_lambda_aeb720c5_operator_call {
struct Owner;

struct Item
{
    uint8_t unk00[0x84];
    uint32_t flags;

    bool IsFlag18() const { return (flags >> 18) & 1; }
    bool ActiveEffect_IsCaster(Filter* filter);
    Owner* ActiveEffect_QEffectSetting();
    void ActiveEffect_Dispel(bool enable);
};

struct ItemList
{
    void MagicTarget_QueueRemoveEffect(Item* item);
};

// Visitor: items of the captured owner that pass the optional filter are enabled and collected.
struct CollectMatchingItems
{
    Filter** filter;
    Owner** owner;
    ItemList* results;

    int MagicTarget_lambda_aeb720c5_operator_call(Item* const& entry);
};

int CollectMatchingItems::MagicTarget_lambda_aeb720c5_operator_call(Item* const& arspActiveEffect)
{
    Item* item = arspActiveEffect;
    bool matches = !*filter || item->ActiveEffect_IsCaster(*filter);
    if (item && !item->IsFlag18() && item->ActiveEffect_QEffectSetting() == *owner && matches)
    {
        item->ActiveEffect_Dispel(true);
        results->MagicTarget_QueueRemoveEffect(item);
    }
    return BSContainer::Continue;
}
}   // namespace ns_MagicTarget_lambda_aeb720c5_operator_call

// @f4 0x140c6eb30  game/magic/MagicTarget.cpp:1239
namespace ns_MagicTarget_lambda_cadb6cdd_operator_call {
uint64_t ActiveEffect_QEffectSetting(uint64_t);
uint64_t ActiveEffect_Dispel(uint64_t, uint8_t);
uint64_t MagicTarget_QueueRemoveEffect(uint64_t, uint64_t);

uint32_t MagicTarget_lambda_cadb6cdd_operator_call(uint64_t self, uint64_t arspActiveEffect)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arspActiveEffect);
    if (value1 == 0) {
        return BSContainer::Continue;
    }
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(value1 + 0x84);
    if ((static_cast<uint8_t>((value2 >> 0x12)) & 1) != 0) {
        return BSContainer::Continue;
    }
    const uint64_t callResult1 = ActiveEffect_QEffectSetting(value1);
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(self);
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(value4);
    if (callResult1 != value5) {
        return BSContainer::Continue;
    }
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(self + 0x8);
    const uint64_t value7 = *reinterpret_cast<const uint64_t*>(value6);
    const uint64_t value8 = *reinterpret_cast<const uint64_t*>(value1 + 0x48);
    if (value8 == value7) {
        return BSContainer::Continue;
    }
    ActiveEffect_Dispel(value1, 1);
    const uint64_t value10 = *reinterpret_cast<const uint64_t*>(self + 0x10);
    MagicTarget_QueueRemoveEffect(value10, value1);
    return BSContainer::Continue;
}
}   // namespace ns_MagicTarget_lambda_cadb6cdd_operator_call

// @f4 0x140c6ebc0  game/magic/MagicTarget.cpp:1257
namespace ns_MagicTarget_lambda_f184e560_operator_call {
struct EffectSetting;

extern "C" {
bool ActiveEffect_IsCaster(ActiveEffect* pEffect, const Actor* pActor);
EffectSetting* ActiveEffect_QEffectSetting(ActiveEffect* pEffect);
void ActiveEffect_Dispel(ActiveEffect* pEffect, bool bDispel);
void MagicTarget_QueueRemoveEffect(MagicTarget* pTarget, ActiveEffect& effect);
}


struct EffectSetting
{
    unsigned char pad[0xd0];           // +0x00
    int eArchetype;                    // +0xd0
};


// Captured smart pointers of the lambda: the effect to test, the archetype
// object and the target that owns the effect list.
struct DispelContext
{
    ActiveEffect* pEffectToCheck;      // +0x00
    void* pArchetypeCheck;             // +0x08
    MagicTarget* pTarget;              // +0x10
};

// src: reasoned - dispels an active effect whose archetype matches the captured effect.
int MagicTarget_lambda_f184e560_operator_call(DispelContext* ctx, ActiveEffect** arspActiveEffect)
{
    ActiveEffect* pCheckEffect = ctx->pEffectToCheck;
    ActiveEffect* pEffect = *arspActiveEffect;
    void* pVtable = *(void**)pCheckEffect;

    bool bCaster = pVtable == nullptr || ActiveEffect_IsCaster(pEffect, (const Actor*)pVtable);

    if (pEffect != nullptr && ((unsigned char)((unsigned int)pEffect->uiFlags >> 0x12) & 1) == 0)
    {
        EffectSetting* pSetting = ActiveEffect_QEffectSetting(pEffect);
        if (pSetting->eArchetype == *(const int*)ctx->pArchetypeCheck && bCaster)
        {
            ActiveEffect_Dispel(pEffect, true);
            MagicTarget_QueueRemoveEffect(ctx->pTarget, *pEffect);
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_MagicTarget_lambda_f184e560_operator_call

// @f4 0x140c6ec80  game/magic/MagicTarget.cpp:1279
namespace ns_MagicTarget_lambda_3cfa351a_operator_call {
uint64_t ActiveEffect_Dispel(uint64_t, uint32_t, uint64_t);

uint32_t MagicTarget_lambda_3cfa351a_operator_call(uint64_t self, uint64_t arspActiveEffect)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arspActiveEffect);
    if (!(value1 == 0)) {
        const uint32_t value2 = *reinterpret_cast<const uint32_t*>(value1 + 0x84);
        if (!((static_cast<uint8_t>((value2 >> 0x12)) & 1) != 0)) {
            const uint64_t value3 = *reinterpret_cast<const uint64_t*>(self);
            const uint64_t value4 = *reinterpret_cast<const uint64_t*>(value3);
            const uint64_t value5 = *reinterpret_cast<const uint64_t*>(value1 + 0x60);
            if (!(value5 != value4)) {
                const uint64_t value6 = *reinterpret_cast<const uint64_t*>(self + 0x8);
                const uint8_t value7 = *reinterpret_cast<const uint8_t*>(value6);
                ActiveEffect_Dispel(value1, static_cast<uint32_t>(value7), self);
                return BSContainer::Continue;
            }
            return BSContainer::Continue;
        }
        return BSContainer::Continue;
    }
    return BSContainer::Continue;
}
}   // namespace ns_MagicTarget_lambda_3cfa351a_operator_call

// @f4 0x140c6ece0  game/magic/MagicTarget.cpp:1297
namespace ns_MagicTarget_lambda_eaaee81e_operator_call {
extern "C" void ActiveEffect_Dispel(void* self, uint8_t flag);

extern "C" int MagicTarget_lambda_eaaee81e_operator_call(void** self, void** arspActiveEffect)
{
    void* obj = *arspActiveEffect;
    if (obj != nullptr) {
        uint8_t* flag = reinterpret_cast<uint8_t*>(*self);
        if (*flag != 0) {
            *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 0x84) |= 0x80000000U;
        }
        ActiveEffect_Dispel(obj, 1);
    }
    return BSContainer::Continue;
}
}   // namespace ns_MagicTarget_lambda_eaaee81e_operator_call

// @f4 0x140c6ed20  game/magic/MagicTarget.cpp:1319
namespace ns_GetEffectsDispel {
// src: REASONED - anonymous-namespace GetEffectsDispel: a spell that is not permanent still
// dispels its effects unless the effect type says otherwise; the dispel effect type asks the
// spell for its own answer.

class MagicItem
{
public:
    bool IsPermanent() const;
    virtual void V0();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void V5();
    virtual void V6();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange();
    virtual void RemoveChange();
    virtual void FindInFileFast();
    virtual void CheckSaveGame();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void InitItemImpl();
    virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType();
    virtual void GetFormDetailedString();
    virtual void GetKnown();
    virtual void GetRandomAnim();
    virtual void GetPlayable();
    virtual void IsHeadingMarker();
    virtual void IsHeadtrackMarker();
    virtual void GetDangerous();
    virtual void QHasCurrents();
    virtual void GetObstacle();
    virtual void QIsLODLandObject();
    virtual void GetOnLocalMap();
    virtual void GetMustUpdate();
    virtual void SetOnLocalMap();
    virtual void GetIgnoredBySandbox();
    virtual void SetDelete();
    virtual void SetAltered();
    virtual void SaveObjectBound();
    virtual void LoadObjectBound();
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform();
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void V50();
    virtual void V51();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual void GetFormEditorID();
    virtual void SetFormEditorID();
    virtual void IsParentForm();
    virtual void IsParentFormTree();
    virtual void IsFormTypeChild();
    virtual void LoopingActivate();
    virtual void Activate();
    virtual void SetFormID();
    virtual void GetObjectTypeName();
    virtual void QAvailableInGame();
    virtual void GetObjectTemplate();
    virtual void GetPreviewTransform();
    virtual void GetSoundTagComponent();
    virtual void GetFilledSlots();
    virtual void GetFilledSlotsImpl();
    virtual void GetDesirability();
    virtual void IsBoundAnimObject();
    virtual void GetWaterType();
    virtual void IsAutoCalc();
    virtual void SetAutoCalc();
    virtual void V78();
    virtual void UnClone3D();
    virtual void IsMarker();
    virtual void IsOcclusionMarker();
    virtual void V82();
    virtual void IncRef();
    virtual void DecRef();
    virtual void LoadGraphics();
    virtual void CreateInstanceData();
    virtual void GetBaseInstanceData();
    virtual void GetAttachedMarkersVisible();
    virtual void SetAttachedMarkersVisible();
    virtual void QSupportsCountPerInstance();
    virtual void SetObjectVoiceType();
    virtual void GetObjectVoiceType();
    virtual void GetSoundForTag();
    virtual void V94();
    virtual void V95();
    virtual void GetActivateText();
    virtual void CalculateDoFavor();
    virtual void HandleRemoveItemFromContainer();
    virtual void OnRemove3D();
    virtual void OnCheckModels();
    virtual void OnCopyReference();
    virtual void OnFinishScale();
    virtual int GetEffectType() const;
    virtual void SetCastingType();
    virtual int GetDispelFlag() const;
};

bool GetEffectsDispel(MagicItem const& arSpell)
{
    bool bDispel = !arSpell.IsPermanent();
    if (bDispel)
    {
        switch (arSpell.GetEffectType())
        {
        case 0:
        case 2:
        case 3:
        case 7:
        case 8:
        case 11:
        case 13:
            bDispel = true;
            break;
        case 6:
            bDispel = arSpell.GetDispelFlag() != 0;
            break;
        default:
            break;
        }
    }
    return bDispel;
}
}   // namespace ns_GetEffectsDispel

// @f4 0x140c6edf0  game/magic/MagicTarget.cpp:1387
namespace ns_MagicTarget_lambda_871b7014_operator_call {
struct Item {
    char pad0[0x48];
    void* owner;            // 0x48
    void* key;              // 0x50
    char pad58[0x20];
    uint32_t state;         // 0x78
    char pad7c[8];
    uint32_t flags;         // 0x84
    bool IsFlagged() const { return (flags >> 18) & 1; }
};

struct Ref {
    char pad0[0x50];
    void* key;              // 0x50
};

bool ActiveEffect_IsCaster(Item* item, Ref* ref);
bool EffectItem_Compare(void* a, void* b);

struct Closure {
    void** owner;               // 0x00
    Ref** first;      // 0x08
    Ref** second;     // 0x10
    bool* found;                // 0x18

    int MagicTarget_lambda_871b7014_operator_call(Item** item);
};

int Closure::MagicTarget_lambda_871b7014_operator_call(Item** arspActiveEffect)
{
    Item* it = *arspActiveEffect;
    if (it && !it->IsFlagged() && it->owner == *owner) {
        Ref* a = *first;
        if (!a || ActiveEffect_IsCaster(it, a)) {
            Ref* b = *second;
            int differs = 1;
            if (b)
                differs = EffectItem_Compare(it->key, b->key) == 0;
            if (differs) {
                it->state = 0;
                *found = true;
            }
        }
    }
    return !*found;
}
}   // namespace ns_MagicTarget_lambda_871b7014_operator_call

// @f4 0x140c6eeb0  game/magic/MagicTarget.cpp:1409
namespace ns_MagicTarget_lambda_d76a7a8e_operator_call {
struct ActiveEffect
{
    virtual void unk00();
    virtual void AdjustForPerks();
    virtual void OnAdd();
    virtual void OnRemove();
    virtual void GetVisualsTarget();
    virtual void unk05();
    virtual void EvaluateConditions();
    virtual void Update(float delay, bool now); // slot 7

    uint8_t unk08[0x40];
    void*   pSpell; // 0x48
    uint8_t unk50[0x20];
    void*   pDisplacementSpell; // 0x70
};

// A visitor: sets the value on targets owned by *owner.
struct Visitor
{
    int MagicTarget_lambda_d76a7a8e_operator_call(ActiveEffect** target);

    void** owner; // 0x00
    void** value; // 0x08
};

int Visitor::MagicTarget_lambda_d76a7a8e_operator_call(ActiveEffect** arspActiveEffect)
{
    ActiveEffect* t = *arspActiveEffect;
    if (t && t->pSpell == *owner)
    {
        t->pDisplacementSpell = *value;
        t->Update(0.0f, true);
    }
    return BSContainer::Continue;
}
}   // namespace ns_MagicTarget_lambda_d76a7a8e_operator_call

// @f4 0x140c6ef00  game/magic/MagicTarget.cpp:1590
namespace ns_MagicTarget_lambda_7d23c849_operator_call {
class ActiveEffect
{
public:
    virtual void v00(); virtual void AdjustForPerks(); virtual void OnAdd(); virtual void OnRemove();
    virtual void GetVisualsTarget(); virtual void Update(); virtual void EvaluateConditions();
    virtual void EvaluateActiveStatus(float value, bool flag);
};

struct Handle
{
    ActiveEffect* target;
};

class Owner
{
public:
    int MagicTarget_lambda_7d23c849_operator_call(Handle* handle);
};

int Owner::MagicTarget_lambda_7d23c849_operator_call(Handle* arspActiveEffect)
{
    ActiveEffect* target = arspActiveEffect->target;
    if (target)
        target->EvaluateActiveStatus(0.0f, true);
    return BSContainer::Continue;
}
}   // namespace ns_MagicTarget_lambda_7d23c849_operator_call

// @f4 0x140c6ef30  game/magic/MagicTarget.cpp:1594
namespace ns_MagicTarget_lambda_7d23c849_helper_func_cdecl {
struct Object;

struct Object
{
	ActiveEffect* p0;
};


unsigned int MagicTarget_lambda_7d23c849_helper_func_cdecl(Object* arspActiveEffect)
{
	ActiveEffect* v0 = arspActiveEffect->p0;
	if (v0)
	{
	v0->EvaluateActiveStatus(0.0f, 1);
	}
	return BSContainer::Continue;
}
}   // namespace ns_MagicTarget_lambda_7d23c849_helper_func_cdecl

// @f4 0x140c6efc0  game/magic/MagicTarget.cpp:1692
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t FindActiveEffectByIDFunctor_operator_call(char* arg0, char* arg1)
{
    char* value1 = *reinterpret_cast<char**>(arg1);
    if (value1 != 0) {
        uint16_t value2 = *reinterpret_cast<uint16_t*>(arg0);
        uint16_t value3 = *reinterpret_cast<uint16_t*>((value1 + 0x8C));
        if (value3 == value2) {
            char* value4 = *reinterpret_cast<char**>((arg0 + 0x8));
            if (value1 != value4) {
                long interlockedIncrement = _InterlockedIncrement(reinterpret_cast<long*>((value1 + 0x8)));
                *reinterpret_cast<char**>((arg0 + 0x8)) = value1;
                if (value4 != 0) {
                    long interlockedDecrement = _InterlockedDecrement(reinterpret_cast<long*>((value4 + 0x8)));
                    if (interlockedDecrement == 0) {
                        char* value7 = *reinterpret_cast<char**>(value4);
                        (*reinterpret_cast<void (***)(char*, uint32_t, char*, char*)>(value4))[0](value4, 1, value1, arg0);
                    }
                }
            }
            return 0;
        }
        return 1;
    }
    return 1;
}

// @f4 0x140c6f030  game/magic/MagicTarget.cpp:1733
namespace ns_MagicTarget_lambda_b810f9f5_operator_call {
struct ActiveEffect
{
    virtual void v00();
    virtual void AdjustForPerks();
    virtual void OnAdd();
    virtual void OnRemove();
    virtual void GetVisualsTarget();
    virtual void Update();
    virtual void EvaluateConditions();
    virtual void EvaluateActiveStatus();
    virtual bool Query();       // +0x40

    char pad08[0x84 - 8];
    uint32_t uiFlags;             // 0x84

    bool IsActive() const { return (~(uiFlags >> 15)) & 1; }
};

struct Result
{
    uint8_t value;
};

struct Collector
{
    Result* result;

    int MagicTarget_lambda_b810f9f5_operator_call(ActiveEffect** pobj);
};

int Collector::MagicTarget_lambda_b810f9f5_operator_call(ActiveEffect** arspEffect)
{
    ActiveEffect* obj = *arspEffect;
    int found = (obj && obj->IsActive() && obj->Query()) ? 1 : 0;
    result->value = (uint8_t)found;
    return result->value == 0;
}
}   // namespace ns_MagicTarget_lambda_b810f9f5_operator_call

// @f4 0x140c6f0a0  game/magic/MagicTarget.cpp:1745
struct TargetObject
{
    virtual ~TargetObject();
    virtual void vf08(); virtual void vf10(); virtual void vf18();
    virtual void vf20(); virtual void vf28(); virtual void vf30();
    virtual void vf38(); virtual void vf40();
    virtual bool Check();

    uint8_t pad08[0x7C];
    uint32_t flags;
};

struct ResultHolder
{
    bool* found;
};

uint32_t MagicTarget_lambda_f674adc1_operator_call(ResultHolder* holder, TargetObject** objPtr)
{
    TargetObject* obj = *objPtr;
    *holder->found = (obj && (static_cast<uint8_t>(~static_cast<uint8_t>(obj->flags >> 15)) & 1) != 0 && obj->Check());
    return *holder->found ? 0 : 1;
}

// @f4 0x140c6f100  game/magic/MagicTarget.cpp:1760
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void GetTargetObjectReference(char* arMagicTarget)
{
    char* value1 = *reinterpret_cast<char**>(arMagicTarget);
    uint8_t result2 = (*reinterpret_cast<uint8_t (***)(char*)>(arMagicTarget))[3](arMagicTarget);
    if (result2 != 0) {
        if ((arMagicTarget - 0x110) == 0) {
            char* value3 = *reinterpret_cast<char**>(arMagicTarget);
            (*reinterpret_cast<void (***)(char*)>(arMagicTarget))[2](arMagicTarget);
        }
        return;
    }
    char* value4 = *reinterpret_cast<char**>(arMagicTarget);
    (*reinterpret_cast<void (***)(char*)>(arMagicTarget))[2](arMagicTarget);
}

// @f4 0x140c6f150  game/magic/MagicTarget.cpp:1870
namespace ns_MagicTarget_lambda_4204faf8_operator_call {
class MagicTarget {
public:
    virtual void Unk00();
    virtual void AddTarget();
    virtual void GetTargetStatsObject();
    virtual void MagicTargetIsActor();
    virtual void IsInvulnerable();
    virtual void InvalidateCommandedActorEffect();
    virtual void CanAddActiveEffect();
    virtual void GetActiveEffectList();
    virtual float Evaluate(void* a, void* b, void* c);
};

class MagicItem;
class EffectItem;
class TESBoundObject;
struct ActiveEffect {
    uint8_t unk00[0x48];
    MagicItem* a;
    EffectItem* b;
    MagicTarget* source;
    TESBoundObject* c;
};

struct EffectOwner;
EffectOwner* ActiveEffect_QEffectSetting(ActiveEffect* effect);
void* EffectSetting_GetResistanceVariable(EffectOwner* owner);
void ActiveEffect_ResetMagnitude_MagicTarget_IPostCreationModification(ActiveEffect* effect, float magnitude, void* unused1, void* unused2);

struct EffectRefresher {
    uint32_t MagicTarget_lambda_4204faf8_operator_call(ActiveEffect** effect);

    void* target;
};

// Re-evaluates the effect when it belongs to the target; always continues.
uint32_t EffectRefresher::MagicTarget_lambda_4204faf8_operator_call(ActiveEffect** arspEffect) {
    if (*arspEffect && ActiveEffect_QEffectSetting(*arspEffect) && EffectSetting_GetResistanceVariable(ActiveEffect_QEffectSetting(*arspEffect)) == target) {
        ActiveEffect* active = *arspEffect;
        MagicTarget* source = active->source;
        if (source) {
            ActiveEffect_ResetMagnitude_MagicTarget_IPostCreationModification(active, source->Evaluate(active->a, active->b, active->c), 0, 0);
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_MagicTarget_lambda_4204faf8_operator_call

// @f4 0x140c6f230  game/magic/MagicTarget.cpp:1926
class DispatchInterface_24 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual uint64_t Invoke(uint64_t, uint64_t, uint64_t) = 0;
};

uint32_t MagicTarget_lambda_028c0d67_operator_call(uint64_t self, uint64_t arspEffect, uint64_t arbShouldDelete)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arspEffect);
    if (!(value1 != 0)) {
        *reinterpret_cast<uint8_t*>(arbShouldDelete) = 1;
        return static_cast<uint32_t>(value1 + 0x1);
    }
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(self);
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(value2);
    reinterpret_cast<DispatchInterface_24*>(value1)->Invoke(value4, arbShouldDelete, self);
    return 1;
}

// @f4 0x140c6f280  bsmain/BSQueuedResourceCollection.h:216
namespace ns_MagicTarget_lambda_644f30d0_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool MagicTarget_lambda_644f30d0_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_MagicTarget_lambda_644f30d0_operator_call

// @f4 0x140c6f300  bsmain/BSQueuedResourceCollection.h:216
namespace ns_MagicTarget_lambda_c056861c_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool MagicTarget_lambda_c056861c_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_MagicTarget_lambda_c056861c_operator_call

// @f4 0x140c6f380  bsmain/BSQueuedResourceCollection.h:216
namespace ns_MagicTarget_lambda_c5b8e372_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool MagicTarget_lambda_c5b8e372_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_MagicTarget_lambda_c5b8e372_operator_call

// @f4 0x140c6f410  bsmain/BSQueuedResourceCollection.h:251
namespace ns_MagicTarget_lambda_eaa23241_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool MagicTarget_lambda_eaa23241_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_MagicTarget_lambda_eaa23241_operator_call

// @f4 0x140c6f460  bsmain/BSQueuedResourceCollection.h:251
namespace ns_MagicTarget_lambda_eaa23241_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool MagicTarget_lambda_eaa23241_helper_func_cdecl(ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_MagicTarget_lambda_eaa23241_helper_func_cdecl

// @f4 0x140c6f4e0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_MagicTarget_lambda_001df3ca_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool MagicTarget_lambda_001df3ca_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_MagicTarget_lambda_001df3ca_operator_call

// @f4 0x140c6f500  bsmain/BSQueuedResourceCollection.h:251
// Singleton instance pointer for BSResource::EntryDB<BSStaticTriShapeDB::DBTraits>.
extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

// BSResource::EntryDB<BSStaticTriShapeDB::DBTraits>::Force // src: PDB 1.10.155
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(unsigned __int64 aInstance, unsigned __int64 aHandle);

// <lambda_001df3ca2d1029c40a70fdf50835d5a4>::<helper_func_cdecl> // src: PDB 1.10.155
char MagicTarget_lambda_001df3ca_helper_func_cdecl(unsigned __int64 aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return 1;
}

// @f4 0x140c6f570  bsmain/BSQueuedResourceCollection.h:251
namespace ns_MagicTarget_lambda_6fa0dd5e_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BSModelDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool MagicTarget_lambda_6fa0dd5e_operator_call(void* context, Entry** aHandle)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    Entry* entry = *aHandle;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace ns_MagicTarget_lambda_6fa0dd5e_operator_call

// @f4 0x140c6f5c0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_MagicTarget_lambda_6fa0dd5e_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool MagicTarget_lambda_6fa0dd5e_helper_func_cdecl(ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_MagicTarget_lambda_6fa0dd5e_helper_func_cdecl

// @f4 0x140c6f630  bscore/BSTArray.h:614
namespace ns_BSTArray_ConditionalRemove_ActiveEffect {
// src: RTTI
class ActiveEffect {
public:
    virtual ~ActiveEffect();
    virtual void UnidentifiedSlot01();
    virtual void UnidentifiedSlot02();
    virtual void UnidentifiedSlot03();
    virtual void UnidentifiedSlot04();
    virtual void UnidentifiedSlot05();
    virtual void UnidentifiedSlot06();
    virtual void UnidentifiedSlot07();
    virtual void UnidentifiedSlot08();
    virtual void UnidentifiedSlot09();
    virtual void UnidentifiedSlot10();
    virtual void UnidentifiedSlot11();
    virtual void UnidentifiedSlot12();
    virtual void LoadGame(void* buffer); // src: reasoned from the effect callback and its captured buffer

    long refCount; // src: reasoned from intrusive reference release
};

// src: PC_PDB_2019 0x140c73040
struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    static void Release(T* object)
    {
        if (object && _InterlockedDecrement(&object->refCount) == 0)
            delete object;
    }
};

template <class T, class RefCountPolicy>
class BSTSmartPointer {
public:
    ~BSTSmartPointer()
    {
        RefCountPolicy::Release(object);
    }

    T* get() const { return object; } // src: reasoned from pointee access

private:
    T* object;
};

// src: PC_PDB_2019
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* position = nullptr) : position(position) {}
    BSTArrayIterator(const BSTArrayIterator& other) : position(other.position) {}
    BSTArrayIterator& operator=(const BSTArrayIterator& other)
    {
        if (this != &other)
            position = other.position;
        return *this;
    }

    bool operator!=(T* other) const { return position != other; }
    bool CanCompare() const { return true; }
    T& operator*() const { return *position; }
    BSTArrayIterator& operator++()
    {
        ++position;
        return *this;
    }

    ptrdiff_t operator-(const BSTArrayIterator& other) const { return position - other.position; }
    T* get() const { return position; } // src: reasoned from iterator address

protected:
    void Reset() { position = nullptr; }

private:
    T* position;
};

// src: PC_PDB_2019
template <class T>
class BSTArrayConstIterator : public BSTArrayIterator<T> {
public:
    explicit BSTArrayConstIterator(const BSTArrayIterator<T>& other)
    {
        BSTArrayIterator<T>::operator=(other);
    }
    ~BSTArrayConstIterator() { this->Reset(); }
};

// src: PC_PDB_2019 0x140c6f630
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    typedef BSTArrayIterator<T> Iterator;

    __forceinline Iterator begin() { return GetIterator(0); }
    __forceinline T* EndPosition() throw()
    {
        if (!size)
            return nullptr;
        return Items() + size;
    }
    void Remove(uint32_t index, uint32_t count); // src: PC_PDB_2019 0x140c73040

    T* Items() { return static_cast<T*>(this->data); } // src: reasoned from allocator storage
    __forceinline Iterator GetIterator(uint32_t index)
    {
        if (!size)
            return Iterator();
        return Iterator(Items() + index);
    }

    __forceinline Iterator RemoveFast(Iterator curr)
    {
        uint32_t index = static_cast<uint32_t>(curr.get() - Items());
        uint32_t tailCount = size - index - 1;
        uint32_t moveCount = tailCount < 1u ? tailCount : 1u;
        Items()[index].~T();
        MoveItems(Items(), index, size - moveCount, moveCount, sizeof(T));
        --size;
        return GetIterator(index);
    }

    __forceinline Iterator RemoveAt(Iterator curr)
    {
        uint32_t index = static_cast<uint32_t>(curr.get() - Items());
        Remove(index, 1);
        return GetIterator(index);
    }
};

typedef BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount> ActiveEffectPtr;
typedef BSTArray<ActiveEffectPtr, BSTArrayHeapAllocator> ActiveEffectArray;

// src: reasoned from the captured argument and removal of empty entries
struct LoadEffectPredicate {
    void*& buffer;

    bool operator()(const ActiveEffectPtr& effect) const
    {
        if (effect.get()) {
            effect.get()->LoadGame(buffer);
            return false;
        }
        return true;
    }
};

// src: PC_PDB_2019 0x140c6f630
void BSTArray_ConditionalRemove_ActiveEffect(ActiveEffectArray* effects, const LoadEffectPredicate& aFunctor, bool abRemoveFast)
{
    ActiveEffectArray::Iterator curr = effects->begin();
    while (curr.CanCompare() && BSTArrayConstIterator<ActiveEffectPtr>(curr) != effects->EndPosition()) {
        if (!aFunctor(*curr))
            ++curr;
        else if (abRemoveFast)
            curr = effects->RemoveFast(curr);
        else
            curr = effects->RemoveAt(curr);
    }
}
}   // namespace ns_BSTArray_ConditionalRemove_ActiveEffect

// @f4 0x140c6f810  bscore/bstarrayalg.h:197
namespace ns_Find_BSTSmartPointer_ActiveEffect_BSTSmartPointerIntrusiveRefCount_ArrayEqualFunctor {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_BSTSmartPointer_ActiveEffect_BSTSmartPointerIntrusiveRefCount_ArrayEqualFunctor(BSTPointerArray* arArray, void* const* arValue, uint32_t aiStartIndex) {
    int32_t index = -1;
    for (uint32_t i = aiStartIndex; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTSmartPointer_ActiveEffect_BSTSmartPointerIntrusiveRefCount_ArrayEqualFunctor

// @f4 0x140c6f860  bscore/bstarrayalg.h:220
namespace ns_Find_BSTSmartPointer_ActiveEffect_BSTSmartPointerIntrusiveRefCount_BSTArray {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_BSTSmartPointer_ActiveEffect_BSTSmartPointerIntrusiveRefCount_BSTArray(PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (arArray->elements[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTSmartPointer_ActiveEffect_BSTSmartPointerIntrusiveRefCount_BSTArray

// @f4 0x140c6f950  bscore/bstarrayalg.inl:210
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace ns_FindFirstGreaterEqualSorted_BSTSmartPointer_ActiveEffect_BSTSmartPointerIntrusiveRefCount_lambda_8e0b4dd0_bool {
#define BSTARRAYHEAP_SPECIAL_MEMBERS

class ActiveEffectBase {
public:
    virtual void VFunc00() = 0;
    virtual void VFunc01() = 0;
    virtual void VFunc02() = 0;
    virtual void VFunc03() = 0;
    virtual void VFunc04() = 0;
    virtual void VFunc05() = 0;
    virtual void VFunc06() = 0;
    virtual void VFunc07() = 0;
    virtual void VFunc08() = 0;
    virtual void VFunc09() = 0;
    virtual void VFunc10() = 0;
    virtual void VFunc11() = 0;
    virtual void VFunc12() = 0;
    virtual void VFunc13() = 0;
    virtual void VFunc14() = 0;
};


template <class T>
struct BSTSmartPointerIntrusiveRefCount {};

template <class T, template <class> class RM = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* pPtr;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T& operator[](uint32_t auiIndex) const {
        return static_cast<const T*>(QBuffer())[auiIndex];
    }
    uint32_t QSize() const { return size; }
};

struct ActiveEffectComparer {
    int operator()(const BSTSmartPointer<ActiveEffect>& arLhs, const BSTSmartPointer<ActiveEffect>& arRhs) const {
        if (arLhs.pPtr && arRhs.pPtr)
            return arLhs.pPtr->Compare(arRhs.pPtr);
        return 0;
    }
};
static inline void Help_1(bool& arbFoundExact)
{
    arbFoundExact = true;
}

static __forceinline bool Cond_1(int iLow, int32_t iHigh)
{
    return iLow <= iHigh;
}

static inline bool Cond_2(uint32_t uiSize)
{
    return uiSize == 0;
}

// src: PC_PDB_2019 0x140c6f950
uint32_t FindFirstGreaterEqualSorted(
    const BSTArray<BSTSmartPointer<ActiveEffect> >& arArray,
    const BSTSmartPointer<ActiveEffect>& arValue,
    const ActiveEffectComparer& arFunctor,
    bool& arbFoundExact)
{
    uint32_t ret_p2;
    arbFoundExact = false;
    int32_t iFound = -1;
    uint32_t uiSize = arArray.QSize();
    int32_t iLow = 0;
    if (Cond_2(uiSize))
        { ret_p2 = static_cast<uint32_t>(iLow); goto exit_p2; }
    int32_t iHigh = static_cast<int32_t>(uiSize) - 1;
    if (Cond_1(iLow, iHigh))
    {
        do
        {
                if (iFound != -1)
                    { ret_p2 = static_cast<uint32_t>(iFound); goto exit_p2; }
        int32_t iMid = iLow + ((iHigh - iLow) >> 1);
        int iCmp = arFunctor(arValue, arArray[static_cast<uint32_t>(iMid)]);
        if (iCmp > 0)
            iLow = iMid + 1;
        else if (iCmp < 0)
            iHigh = iMid - 1;
        else
        {
            struct Guard_1 { bool& arbFoundExact; ~Guard_1() { Help_1(arbFoundExact);
        }
    }
    guard_1 = { arbFoundExact
}
                    ;
                    iFound = iMid;
                }
            } while (Cond_1(iLow, iHigh));
    }
    if (iFound != -1)
        { ret_p2 = static_cast<uint32_t>(iFound); goto exit_p2; }
    ret_p2 = static_cast<int32_t>(iLow);
    exit_p2:
    return ret_p2;
}
}   // namespace ns_FindFirstGreaterEqualSorted_BSTSmartPointer_ActiveEffect_BSTSmartPointerIntrusiveRefCount_lambda_8e0b4dd0_bool
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")

// @f4 0x140c6fa00  bscore/BSTArray.h:676
namespace ns_BSTArray_ForEach_MagicTarget {
struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void** begin() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data); }
    void** end() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data) + base.size; }
};

int MagicTarget_DispelFromBoundObject_operator_call(void* context, void** element);

// Applies a check to every element of a list; stops at the first result that is not 1.
int BSTArray_ForEach_MagicTarget(ElementList* list, void* functor)
{
    int result = 1;
    for (void*& element : *list) {
        result = MagicTarget_DispelFromBoundObject_operator_call(functor, &element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_MagicTarget

// @f4 0x140c6fa70  game/magic/MagicTarget.h:62
namespace ns_ActiveEffectList_ForEach_MagicTarget_DispelFromBoundObject {
class TESObjectREFR;

void BSTArray_ForEach_MagicTarget(TESObjectREFR* refr);

class TESObjectREFR {
public:
    void ActiveEffectList_ForEach_MagicTarget_DispelFromBoundObject();

    uint8_t pad0[0x18];
    uint8_t unk18;
};

void TESObjectREFR::ActiveEffectList_ForEach_MagicTarget_DispelFromBoundObject()
{
    unk18++;
    BSTArray_ForEach_MagicTarget(this);
    unk18--;
}
}   // namespace ns_ActiveEffectList_ForEach_MagicTarget_DispelFromBoundObject

// @f4 0x140c6fa90  bscore/BSTArray.h:676
namespace ns_BSTArray_ForEach_HasSameUsageEffect {
namespace BSContainer
{
    enum ForEachResult { kStop = 0, kContinue = 1 };
}

class ActiveEffect
{
public:
    virtual ~ActiveEffect();
    volatile long lRefCount;           // +0x08
    char pad0c[0x50 - 0x0c];
    class EffectSetting* pUsage;       // +0x50
};

struct BSTSmartPointerIntrusiveRefCount
{
    template <class T>
    static void Acquire(T* apObject) { _InterlockedIncrement(&apObject->lRefCount); }
    template <class T>
    static void Release(T* apObject)
    {
        if (!_InterlockedDecrement(&apObject->lRefCount))
            delete apObject;
    }
};

template <class T, class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer& operator=(const BSTSmartPointer& arOther)
    {
        T* pNew = arOther.pObject;
        T* pOld = pObject;
        if (pNew != pOld) {
            if (pNew)
                RefCountPolicy::Acquire(pNew);
            pObject = pNew;
            if (pOld)
                RefCountPolicy::Release(pOld);
        }
        return *this;
    }
    T* get() const { return pObject; }
    T* operator->() const { return pObject; }
    operator bool() const { return pObject != 0; }

    T* pObject;
};

namespace
{
    struct HasSameUsageEffect
    {
        BSContainer::ForEachResult operator()(const BSTSmartPointer<ActiveEffect>& arspEffect)
        {
            BSContainer::ForEachResult eResult = BSContainer::kContinue;
            if (arspEffect && arspEffect->pUsage == pUsage) {
                spFoundEffect = arspEffect;
                eResult = BSContainer::kStop;
            }
            return eResult;
        }

        EffectSetting* pUsage;                         // +0x00
        BSTSmartPointer<ActiveEffect> spFoundEffect;   // +0x08
    };
}


template <class F, class I>
struct CallFunctorT
{
    __forceinline CallFunctorT(F& arFunctor, I& arIter) : rFunctor(arFunctor), rIter(arIter) {}
    __forceinline BSContainer::ForEachResult operator()() const { return rFunctor(*rIter); }
    F& rFunctor;
    I& rIter;
};

template <class T, class A>
class BSTArray : public A, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;
    iterator begin() { return iterator(!size ? 0 : static_cast<T*>(A::data)); }
    iterator end() { return iterator(!size ? 0 : static_cast<T*>(A::data) + size); }

    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);

};

template <class T, class A>
template <class F>
BSContainer::ForEachResult BSTArray<T, A>::ForEach(F& functor)
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    for (iterator kIter = begin(), kEnd = end(); kIter != kEnd; ++kIter)
    {
        CallFunctorT<F, iterator> kCall(functor, kIter);
        eResult = kCall();
        if (eResult != BSContainer::kContinue)
            break;
    }
    return eResult;
}

// src: PC_PDB_2019 0x140c6fa90
template BSContainer::ForEachResult BSTArray<BSTSmartPointer<ActiveEffect>, BSTArrayHeapAllocator>::ForEach<HasSameUsageEffect>(HasSameUsageEffect&);
}   // namespace ns_BSTArray_ForEach_HasSameUsageEffect

// @f4 0x140c6fb50  game/magic/MagicTarget.h:62
namespace ns_ActiveEffectList_ForEach_HasSameUsageEffect {
class TESObjectREFR;

void BSTArray_ForEach_HasSameUsageEffect(TESObjectREFR* refr);

class TESObjectREFR {
public:
    void ActiveEffectList_ForEach_HasSameUsageEffect();

    uint8_t pad0[0x18];
    uint8_t unk18;
};

void TESObjectREFR::ActiveEffectList_ForEach_HasSameUsageEffect()
{
    unk18++;
    BSTArray_ForEach_HasSameUsageEffect(this);
    unk18--;
}
}   // namespace ns_ActiveEffectList_ForEach_HasSameUsageEffect

// @f4 0x140c6fb70  bscore/BSTArray.h:676
namespace ns_BSTArray_ForEach_ResetElapsedTimeMatchingEffects {
struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void** begin() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data); }
    void** end() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data) + base.size; }
};

int ResetElapsedTimeMatchingEffects_operator_call(void* context, void** element);

// Applies a check to every element of a list; stops at the first result that is not 1.
int BSTArray_ForEach_ResetElapsedTimeMatchingEffects(ElementList* list, void* functor)
{
    int result = 1;
    for (void*& element : *list) {
        result = ResetElapsedTimeMatchingEffects_operator_call(functor, &element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_ResetElapsedTimeMatchingEffects

// @f4 0x140c6fbe0  game/magic/MagicTarget.h:62
namespace ns_ActiveEffectList_ForEach_ResetElapsedTimeMatchingEffects {
class TESObjectREFR;

void BSTArray_ForEach_ResetElapsedTimeMatchingEffects(TESObjectREFR* refr);

class TESObjectREFR {
public:
    void ActiveEffectList_ForEach_ResetElapsedTimeMatchingEffects();

    uint8_t pad0[0x18];
    uint8_t unk18;
};

void TESObjectREFR::ActiveEffectList_ForEach_ResetElapsedTimeMatchingEffects()
{
    unk18++;
    BSTArray_ForEach_ResetElapsedTimeMatchingEffects(this);
    unk18--;
}
}   // namespace ns_ActiveEffectList_ForEach_ResetElapsedTimeMatchingEffects

// @f4 0x140c6fc00  bscore/BSTArray.h:700
namespace ns_BSTArray_ForEach_lambda_0269be6f {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}


struct BSTSmartPointerIntrusiveRefCount;

// src: PC_PDB_2019 (BSTSmartPointer with the intrusive reference count)
template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* operator->() const { return pObject; }
    operator T*() const { return pObject; }

    T* pObject;
};

// src: modding community (BSTArray over the shared allocator and base)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class iterator
    {
    public:
        explicit iterator(T* apItem) : pItem(apItem) {}
        bool operator!=(const iterator& arRhs) const { return pItem != arRhs.pItem; }
        iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        T& operator*() const { return *pItem; }

        T* pItem;
    };

    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(Allocator::data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(Allocator::data) + size); }

    template <class F>
    BSContainer::ForEachResult ForEach(const F& functor);
};


// The lambda in MagicTarget.cpp that adds up the magnitude of the active effects of an effect item.
class lambda_0269be6f67ce099fbe8f98ee00c9f5a0
{
public:
    BSContainer::ForEachResult operator()(BSTSmartPointer<ActiveEffect>& arspEffect) const
    {
        ActiveEffect* pEffect = arspEffect;
        if (pEffect && pEffect->pEffect == rpEffectItem)
        {
            float& rfTotal = rfMagnitude;
            rfTotal += pEffect->GetMagnitude();
        }
        return BSContainer::Continue;
    }

    EffectItem* const& rpEffectItem;
    float& rfMagnitude;
};

// Visits the elements until the functor stops.
// src: PC_PDB_2019 0x140c6fc00
template <class T, class Allocator>
template <class F>
BSContainer::ForEachResult BSTArray<T, Allocator>::ForEach(const F& functor)
{
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    for (iterator it = begin(), itEnd = end(); it != itEnd; ++it)
    {
        eResult = functor(*it);
        if (eResult != BSContainer::Continue)
            break;
    }
    return eResult;
}

template BSContainer::ForEachResult BSTArray<BSTSmartPointer<ActiveEffect> >::ForEach<lambda_0269be6f67ce099fbe8f98ee00c9f5a0>(const lambda_0269be6f67ce099fbe8f98ee00c9f5a0& functor);
}   // namespace ns_BSTArray_ForEach_lambda_0269be6f

// @f4 0x140c6fc80  game/magic/MagicTarget.h:69
namespace ns_ActiveEffectList_ForEach_lambda_0269be6f {
class TESObjectREFR;

void BSTArray_ForEach_lambda_0269be6f(TESObjectREFR* refr);

class TESObjectREFR {
public:
    void ActiveEffectList_ForEach_lambda_0269be6f();

    uint8_t pad0[0x18];
    uint8_t unk18;
};

void TESObjectREFR::ActiveEffectList_ForEach_lambda_0269be6f()
{
    unk18++;
    BSTArray_ForEach_lambda_0269be6f(this);
    unk18--;
}
}   // namespace ns_ActiveEffectList_ForEach_lambda_0269be6f

// @f4 0x140c6fca0  bscore/BSTArray.h:700
namespace ns_BSTArray_ForEach_lambda_02bc31ec {
namespace BSContainer {enum ForEachResult {Stop,Continue};}
namespace EffectArchetypes {enum ArchetypeID {};}
class EffectSetting {
public:EffectArchetypes::ArchetypeID Archetype()const{return *reinterpret_cast<const EffectArchetypes::ArchetypeID*>(reinterpret_cast<const char*>(this)+208);}
};
class ActiveEffect {
public:
 EffectSetting* QEffectSetting()const;
 bool TestFlagClear(unsigned int bit)const {
  unsigned int flags=*reinterpret_cast<const unsigned int*>(reinterpret_cast<const char*>(this)+132);
  unsigned char clearBits=static_cast<unsigned char>(~(flags>>bit));return (clearBits&1)!=0;
 }
};struct BSTSmartPointerIntrusiveRefCount;
template<class T,class P=BSTSmartPointerIntrusiveRefCount>class BSTSmartPointer {T* pPtr;public:T* get()const{return pPtr;}};
template<class T>class BSTArrayConstIterator {
 const T* item;
public:BSTArrayConstIterator():item(0){}explicit BSTArrayConstIterator(const T* p):item(p){}
 const T& operator*()const{return *item;}bool operator!=(const T* end)const{return item!=end;}
 BSTArrayConstIterator& operator++(){++item;return *this;}
};
template<class T,class A=BSTArrayHeapAllocator>class BSTArray:public A,public BSTArrayBase {
public:BSTArrayConstIterator<T> begin()const{if(size==0)return BSTArrayConstIterator<T>();return BSTArrayConstIterator<T>(static_cast<const T*>(this->data));}
 const T* end()const{if(size==0)return 0;return static_cast<const T*>(this->data)+size;}
 template<class F>BSContainer::ForEachResult ForEach(const F&);
};
struct FindArchetypeEffectVisitor {
 const EffectArchetypes::ArchetypeID& archetype;const bool& includeFlagged;ActiveEffect*& found;
 BSContainer::ForEachResult operator()(const BSTSmartPointer<ActiveEffect>& entry)const {
  if(entry.get()&&entry.get()->QEffectSetting()->Archetype()==archetype&&(includeFlagged||entry.get()->TestFlagClear(15)))found=entry.get();
  return static_cast<BSContainer::ForEachResult>(found==0);
 }
};
// src: PC_PDB_2019 0x140c6fca0
// src: reasoned name for the archetype-selection visitor captures
template<>
template<>
BSContainer::ForEachResult BSTArray<BSTSmartPointer<ActiveEffect>,BSTArrayHeapAllocator>::ForEach<FindArchetypeEffectVisitor>(const FindArchetypeEffectVisitor& functor) {
 BSTArrayConstIterator<BSTSmartPointer<ActiveEffect> > current=begin();const BSTSmartPointer<ActiveEffect>* finish=end();
 BSContainer::ForEachResult result=BSContainer::Continue;
 for(;current!=finish;++current){result=functor(*current);if(result!=BSContainer::Continue)break;}
 return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_02bc31ec

// @f4 0x140c6fd60  game/magic/MagicTarget.h:69
namespace ns_ActiveEffectList_ForEach_lambda_02bc31ec {
class TESObjectREFR;

void BSTArray_ForEach_lambda_02bc31ec(TESObjectREFR* refr);

class TESObjectREFR {
public:
    void ActiveEffectList_ForEach_lambda_02bc31ec();

    uint8_t pad0[0x18];
    uint8_t unk18;
};

void TESObjectREFR::ActiveEffectList_ForEach_lambda_02bc31ec()
{
    unk18++;
    BSTArray_ForEach_lambda_02bc31ec(this);
    unk18--;
}
}   // namespace ns_ActiveEffectList_ForEach_lambda_02bc31ec

// @f4 0x140c6fd80  bscore/BSTArray.h:700
namespace ns_BSTArray_ForEach_lambda_05ee6a9e {
struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void** begin() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data); }
    void** end() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data) + base.size; }
};

int MagicTarget_lambda_05ee6a9e_operator_call(void* context, void** element);

// Applies a check to every element of a list; stops at the first result that is not 1.
int BSTArray_ForEach_lambda_05ee6a9e(ElementList* list, void* functor)
{
    int result = 1;
    for (void*& element : *list) {
        result = MagicTarget_lambda_05ee6a9e_operator_call(functor, &element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_05ee6a9e

// @f4 0x140c6fdf0  game/magic/MagicTarget.h:69
namespace ns_ActiveEffectList_ForEach_lambda_05ee6a9e {
class TESObjectREFR;

void BSTArray_ForEach_lambda_05ee6a9e(TESObjectREFR* refr);

class TESObjectREFR {
public:
    void ActiveEffectList_ForEach_lambda_05ee6a9e();

    uint8_t pad0[0x18];
    uint8_t unk18;
};

void TESObjectREFR::ActiveEffectList_ForEach_lambda_05ee6a9e()
{
    unk18++;
    BSTArray_ForEach_lambda_05ee6a9e(this);
    unk18--;
}
}   // namespace ns_ActiveEffectList_ForEach_lambda_05ee6a9e

// @f4 0x140c6fe10  bscore/BSTArray.h:700
namespace ns_BSTArray_ForEach_lambda_1b8a4bc1 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    void* m0;
    uint8_t pad8[0x8];
    int m10;
};

struct Object2
{
    void* m0;
};

struct Object3
{
    Object5* m0;
    Object4* m8;
};

struct Object4
{
    void* m0;
};

struct Object5
{
    unsigned char m0;
};

extern "C" void* ActiveEffect_QEffectSetting(void* obj);

int BSTArray_ForEach_lambda_1b8a4bc1(Object* apArg1, Object3* functor)
{
    void* value;
    if (apArg1->m10 == 0)
    {
        value = 0;
    }
    else
    {
        value = apArg1->m0;
    }
    void* value2;
    if (apArg1->m10 == 0)
    {
        value2 = 0;
    }
    else
    {
        value2 = (uint8_t*)apArg1->m0 + ((unsigned __int64)(unsigned int)apArg1->m10) * 8;
    }
    int result = 1;
    if (value != value2)
    {
        Object2* cur = (Object2*)value;
        do
        {
            int value5;
            if (cur->m0 != 0 && ActiveEffect_QEffectSetting(cur->m0) == functor->m8->m0)
            {
                value5 = 1;
            }
            else
            {
                value5 = 0;
            }
            functor->m0->m0 = (unsigned char)value5;
            result = (functor->m0->m0 == 0);
            if (result != 1)
            {
                break;
            }
            cur = (Object2*)((uint8_t*)cur + 0x8);
        } while (((void*)(cur)) != value2);
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_1b8a4bc1

// @f4 0x140c6feb0  game/magic/MagicTarget.h:69
namespace ns_ActiveEffectList_ForEach_lambda_1b8a4bc1 {
class TESObjectREFR;

void BSTArray_ForEach_lambda_1b8a4bc1(TESObjectREFR* refr);

class TESObjectREFR {
public:
    void ActiveEffectList_ForEach_lambda_1b8a4bc1();

    uint8_t pad0[0x18];
    uint8_t unk18;
};

void TESObjectREFR::ActiveEffectList_ForEach_lambda_1b8a4bc1()
{
    unk18++;
    BSTArray_ForEach_lambda_1b8a4bc1(this);
    unk18--;
}
}   // namespace ns_ActiveEffectList_ForEach_lambda_1b8a4bc1

// @f4 0x140c6fed0  bscore/BSTArray.h:700
namespace ns_BSTArray_ForEach_lambda_31314e80 {
class ActiveEffect;
class MagicItem;

class ActiveEffect
{
public:
    virtual ~ActiveEffect();

    uint64_t unknown08, unknown10, unknown18, unknown20, unknown28;
    uint64_t unknown30, unknown38, unknown40;
    MagicItem* pSpell;
    EffectItem* pEffect;
};

enum ForEachResult { kStop, kContinue };

struct FindEffectFunctor
{
    MagicItem*& spell;
    EffectItem*& effectItem;
    ActiveEffect*& found;

    ForEachResult operator()(ActiveEffect* apEffect) const
    {
        if (apEffect && apEffect->pSpell == spell && apEffect->pEffect == effectItem)
            found = apEffect;
        return found ? kStop : kContinue;
    }
};

class ActiveEffectList : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    class iterator
    {
    public:
        iterator(ActiveEffect** apEntry) : entry(apEntry) {}
        ActiveEffect*& operator*() const { return *entry; }
        iterator& operator++() { ++entry; return *this; }
        bool operator!=(const iterator& arOther) const { return entry != arOther.entry; }

    private:
        ActiveEffect** entry;
    };

    iterator begin() const
    {
        return iterator(!size ? nullptr : static_cast<ActiveEffect**>(data));
    }

    iterator end() const
    {
        return iterator(!size ? nullptr : static_cast<ActiveEffect**>(data) + size);
    }

    ForEachResult BSTArray_ForEach_lambda_31314e80(const FindEffectFunctor& arFunctor) const;
};

// src: PC_PDB_2019 0x140c6fed0 (BSTArray<BSTSmartPointer<ActiveEffect>>::ForEach<lambda>; a template over a lambda, so placeholder name)
ForEachResult ActiveEffectList::BSTArray_ForEach_lambda_31314e80(const FindEffectFunctor& functor) const
{
    ForEachResult result = kContinue;
    for (iterator it = begin(), last = end(); it != last; ++it) {
        result = functor(*it);
        if (result != kContinue)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_31314e80

// @f4 0x140c6ff50  game/magic/MagicTarget.h:69
namespace ns_ActiveEffectList_ForEach_lambda_31314e80 {
class TESObjectREFR;

void BSTArray_ForEach_lambda_31314e80(TESObjectREFR* refr);

class TESObjectREFR {
public:
    void ActiveEffectList_ForEach_lambda_31314e80();

    uint8_t pad0[0x18];
    uint8_t unk18;
};

void TESObjectREFR::ActiveEffectList_ForEach_lambda_31314e80()
{
    unk18++;
    BSTArray_ForEach_lambda_31314e80(this);
    unk18--;
}
}   // namespace ns_ActiveEffectList_ForEach_lambda_31314e80

// @f4 0x140c6ff70  bscore/BSTArray.h:700
namespace ns_BSTArray_ForEach_lambda_3cfa351a {
struct EffectSetting;
struct ActiveEffect
{
    uint8_t effectState[0x60];
    const EffectSetting* setting;
    uint8_t timingState[0x1c];
    uint32_t flags;

    bool IsDispelled() const { return (flags & (1u << 18)) ? true : false; }
    void Dispel(bool force);
};

struct DispelVisitor
{
    const EffectSetting* const* setting;
    const bool* force;

    void Visit(ActiveEffect* effect) const
    {
        if (effect && !effect->IsDispelled() && effect->setting == *setting)
            effect->Dispel(*force);
    }
};

struct ActiveEffects
{
    ActiveEffect** entries;
    uint32_t capacity;
    uint32_t allocationFlags;
    uint32_t size;

    ActiveEffect* const* GetIterator(uint32_t index) const
    {
        ActiveEffect* const* iterator = 0;
        if (size != 0)
            iterator = entries + index;
        return iterator;
    }
};

enum VisitResult { Continue = 1 };

VisitResult BSTArray_ForEach_lambda_3cfa351a(const ActiveEffects* effects, const DispelVisitor* functor)
{
    ActiveEffect* const* begin = effects->GetIterator(0);
    ActiveEffect* const* end = effects->GetIterator(effects->size);
    for (ActiveEffect* const* entry = begin; entry != end; ++entry)
        functor->Visit(*entry);
    return Continue;
}
}   // namespace ns_BSTArray_ForEach_lambda_3cfa351a

// @f4 0x140c6fff0  game/magic/MagicTarget.h:69
namespace ns_ActiveEffectList_ForEach_lambda_3cfa351a {
class TESObjectREFR;

void BSTArray_ForEach_lambda_3cfa351a(TESObjectREFR* refr);

class TESObjectREFR {
public:
    void ActiveEffectList_ForEach_lambda_3cfa351a();

    uint8_t pad0[0x18];
    uint8_t unk18;
};

void TESObjectREFR::ActiveEffectList_ForEach_lambda_3cfa351a()
{
    unk18++;
    BSTArray_ForEach_lambda_3cfa351a(this);
    unk18--;
}
}   // namespace ns_ActiveEffectList_ForEach_lambda_3cfa351a

// @f4 0x140c70010  bscore/BSTArray.h:700
namespace ns_BSTArray_ForEach_lambda_4204faf8 {
namespace BSContainer {enum ForEachResult {Stop,Continue};}
// Traversal/API precedent: submitted sub_6bafddc8f1d44a628ccb,
// sol-3/clm_cc464684ba994ff0ab28/candidate.cpp. Own target semantics below.
// Layouts: PC_PDB_2019 Mathisto edec9b8; lane2 600-active174 Library evidence.
class MagicItem;
class TESBoundObject;
class ActorValueInfo;
class ActiveEffect;
class EffectSetting { public: const ActorValueInfo* GetResistanceVariable() const; };
class MagicTarget {
public:
    struct IPostCreationModification;
    // Minimal ABI view until the shared header supplies the virtual interface.
    // The native MagicTarget vtable slot8 resolves to CheckResistance, verified
    // locally and by PC_PDB_2019 function 0x140c6d370.
    float CheckResistance(const MagicItem* spell, EffectItem* effect, TESBoundObject* source) const {
        typedef float (*Check)(const MagicTarget*, const MagicItem*, EffectItem*, TESBoundObject*);
        return reinterpret_cast<Check>((*reinterpret_cast<void* const* const*>(this))[8])(this, spell, effect, source);
    }
};
template<int I,int A> class BSUntypedPointerHandle { public: unsigned int iBits; };
class ActiveEffectReferenceEffectController : public ReferenceEffectController {
public: ActiveEffect* pEffect; NiPoint3 WindPoint; BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> > hTarget;
};
class ActiveEffect : public BSIntrusiveRefCounted {
public:
    virtual ~ActiveEffect();
    ActiveEffectReferenceEffectController HitEffectController;
    BSSoundHandle PersistentSound;
    BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> > hCaster;
    NiPointer<NiNode> spSourceNode;
    MagicItem* pSpell;
    EffectItem* pEffect;
    MagicTarget* pTarget;
    TESBoundObject* pSource;
    EffectSetting* QEffectSetting() const;
    template<class Modification> void ResetMagnitude(float,Actor*,Modification*);
};
struct BSTSmartPointerIntrusiveRefCount;
template<class T,class P=BSTSmartPointerIntrusiveRefCount>class BSTSmartPointer {T* pPtr;public:T* get()const{return pPtr;}};
template<class T>class BSTArrayConstIterator {
 const T* item;
public:BSTArrayConstIterator():item(0){}explicit BSTArrayConstIterator(const T* p):item(p){}
 const T& operator*()const{return *item;}bool operator!=(const T* end)const{return item!=end;}
 BSTArrayConstIterator& operator++(){++item;return *this;}
};
template<class T,class A=BSTArrayHeapAllocator>class BSTArray:public A,public BSTArrayBase {
public:BSTArrayConstIterator<T> begin()const{if(size==0)return BSTArrayConstIterator<T>();return BSTArrayConstIterator<T>(static_cast<const T*>(this->data));}
 const T* end()const{if(size==0)return 0;return static_cast<const T*>(this->data)+size;}
 template<class F>BSContainer::ForEachResult ForEach(const F&);
};
struct RecalculateResistanceEffectsVisitor {
    const ActorValueInfo* resistance;
    BSContainer::ForEachResult operator()(const BSTSmartPointer<ActiveEffect>& entry) const {
        if (entry.get() && entry.get()->QEffectSetting() && entry.get()->QEffectSetting()->GetResistanceVariable() == resistance) {
            ActiveEffect* effect = entry.get();
            if (effect->pTarget) {
                float value = effect->pTarget->CheckResistance(effect->pSpell,effect->pEffect,effect->pSource);
                effect->ResetMagnitude<MagicTarget::IPostCreationModification>(value,0,0);
            }
        }
        return BSContainer::Continue;
    }
};
// src: PC_PDB_2019 0x140c70010
// src: reasoned name for resistance recalculation callback
template<>
template<>
BSContainer::ForEachResult BSTArray<BSTSmartPointer<ActiveEffect>,BSTArrayHeapAllocator>::ForEach<RecalculateResistanceEffectsVisitor>(const RecalculateResistanceEffectsVisitor& functor) {
 BSTArrayConstIterator<BSTSmartPointer<ActiveEffect> > current=begin();const BSTSmartPointer<ActiveEffect>* finish=end();
 BSContainer::ForEachResult result=BSContainer::Continue;
 for(;current!=finish;++current){result=functor(*current);if(result!=BSContainer::Continue)break;}
 return result;
}

static_assert(offsetof(ActiveEffect,pSpell)==72,"Spell layout");
static_assert(offsetof(ActiveEffect,pTarget)==88,"Target layout");
}   // namespace ns_BSTArray_ForEach_lambda_4204faf8

// @f4 0x140c700c0  game/magic/MagicTarget.h:69
namespace ns_ActiveEffectList_ForEach_lambda_4204faf8 {
class TESObjectREFR;

void BSTArray_ForEach_lambda_4204faf8(TESObjectREFR* refr);

class TESObjectREFR {
public:
    void ActiveEffectList_ForEach_lambda_4204faf8();

    uint8_t pad0[0x18];
    uint8_t unk18;
};

void TESObjectREFR::ActiveEffectList_ForEach_lambda_4204faf8()
{
    unk18++;
    BSTArray_ForEach_lambda_4204faf8(this);
    unk18--;
}
}   // namespace ns_ActiveEffectList_ForEach_lambda_4204faf8

// @f4 0x140c700e0  bscore/BSTArray.h:700
namespace ns_BSTArray_ForEach_lambda_46f3ff28 {
struct Object;

uint64_t ActiveEffect_QEffectSetting(Object* object);
float ActiveEffect_GetMagnitude(Object* object);

struct ItemList
{
    Object** data;    // 0x00
    uint32_t capacity;          // 0x08
    uint32_t pad0c;
    uint32_t size;              // 0x10

    Object** begin() { return size == 0 ? 0 : data; }
    Object** end() { return size == 0 ? 0 : data + size; }

    int BSTArray_ForEach_lambda_46f3ff28(struct Query* query);
};

struct Query
{
    const uint64_t* key;        // 0x00
    float* out;                 // 0x08
};

// Finds the first object whose key matches and writes its value out; returns false when found.
int ItemList::BSTArray_ForEach_lambda_46f3ff28(Query* functor)
{
    Object** it = begin();
    Object** last = end();
    int result = 1;
    for (; it != last; ++it)
    {
        if (*it)
        {
            uint64_t k = ActiveEffect_QEffectSetting(*it);
            if (k == *functor->key)
            {
                *functor->out = ActiveEffect_GetMagnitude(*it);
                result = 0;
                break;
            }
        }
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_46f3ff28

// @f4 0x140c70170  game/magic/MagicTarget.h:69
namespace ns_ActiveEffectList_ForEach_lambda_46f3ff28 {
class TESObjectREFR;

void BSTArray_ForEach_lambda_46f3ff28(TESObjectREFR* refr);

class TESObjectREFR {
public:
    void ActiveEffectList_ForEach_lambda_46f3ff28();

    uint8_t pad0[0x18];
    uint8_t unk18;
};

void TESObjectREFR::ActiveEffectList_ForEach_lambda_46f3ff28()
{
    unk18++;
    BSTArray_ForEach_lambda_46f3ff28(this);
    unk18--;
}
}   // namespace ns_ActiveEffectList_ForEach_lambda_46f3ff28

// @f4 0x140c70190  bscore/BSTArray.h:700
namespace ns_BSTArray_ForEach_lambda_52cab948 {
struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void** begin() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data); }
    void** end() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data) + base.size; }
};

int MagicTarget_lambda_52cab948_operator_call(void* context, void** element);

// Applies a check to every element of a list; stops at the first result that is not 1.
int BSTArray_ForEach_lambda_52cab948(ElementList* list, void* functor)
{
    int result = 1;
    for (void*& element : *list) {
        result = MagicTarget_lambda_52cab948_operator_call(functor, &element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_52cab948

// @f4 0x140c70200  game/magic/MagicTarget.h:69
namespace ns_ActiveEffectList_ForEach_lambda_52cab948 {
class TESObjectREFR;

void BSTArray_ForEach_lambda_52cab948(TESObjectREFR* refr);

class TESObjectREFR {
public:
    void ActiveEffectList_ForEach_lambda_52cab948();

    uint8_t pad0[0x18];
    uint8_t unk18;
};

void TESObjectREFR::ActiveEffectList_ForEach_lambda_52cab948()
{
    unk18++;
    BSTArray_ForEach_lambda_52cab948(this);
    unk18--;
}
}   // namespace ns_ActiveEffectList_ForEach_lambda_52cab948

// @f4 0x140c70220  bscore/BSTArray.h:700
namespace ns_BSTArray_ForEach_lambda_592734d0 {
namespace BSContainer {enum ForEachResult {Stop,Continue};}
class MagicItem;class ActiveEffect {
public:
 bool IsCaster(const Actor*)const;void Dispel(bool);
 MagicItem* Spell()const{return *reinterpret_cast<MagicItem*const*>(reinterpret_cast<const char*>(this)+72);}
 EffectItem* Effect()const{return *reinterpret_cast<EffectItem*const*>(reinterpret_cast<const char*>(this)+80);}
 bool TestFlag(unsigned int bit)const{unsigned int flags=*reinterpret_cast<const unsigned int*>(reinterpret_cast<const char*>(this)+132);unsigned char shifted=static_cast<unsigned char>(flags>>bit);return (shifted&1)!=0;}
};
struct BSTSmartPointerIntrusiveRefCount;
template<class T,class P=BSTSmartPointerIntrusiveRefCount>class BSTSmartPointer {T* pPtr;public:T* get()const{return pPtr;}};
template<class T>class BSTArrayConstIterator {
 const T* item;
public:BSTArrayConstIterator():item(0){}explicit BSTArrayConstIterator(const T* p):item(p){}
 const T& operator*()const{return *item;}bool operator!=(const T* end)const{return item!=end;}
 BSTArrayConstIterator& operator++(){++item;return *this;}
};
template<class T,class A=BSTArrayHeapAllocator>class BSTArray:public A,public BSTArrayBase {
public:BSTArrayConstIterator<T> begin()const{if(size==0)return BSTArrayConstIterator<T>();return BSTArrayConstIterator<T>(static_cast<const T*>(this->data));}
 const T* end()const{if(size==0)return 0;return static_cast<const T*>(this->data)+size;}
 template<class F>BSContainer::ForEachResult ForEach(const F&);
};
struct DispelMatchingEffectsVisitor {
 MagicItem* const& spell;Actor* const& caster;EffectItem* const& effectRecord;const bool& stopAfterOne;
 BSContainer::ForEachResult operator()(const BSTSmartPointer<ActiveEffect>& entry)const {
  ActiveEffect* effect=entry.get();
  if(effect&&!effect->TestFlag(18)&&effect->Spell()==spell&&(!caster||effect->IsCaster(caster))&&effect->Effect()==effectRecord){
   effect->Dispel(true);
   if(stopAfterOne)return BSContainer::Stop;
  }
  return BSContainer::Continue;
 }
};
// src: PC_PDB_2019 0x140c70220
// src: reasoned name for matching-effect visitor captures
template<>
template<>
BSContainer::ForEachResult BSTArray<BSTSmartPointer<ActiveEffect>,BSTArrayHeapAllocator>::ForEach<DispelMatchingEffectsVisitor>(const DispelMatchingEffectsVisitor& functor) {
 BSTArrayConstIterator<BSTSmartPointer<ActiveEffect> > current=begin();const BSTSmartPointer<ActiveEffect>* finish=end();
 BSContainer::ForEachResult result=BSContainer::Continue;
 for(;current!=finish;++current){result=functor(*current);if(result!=BSContainer::Continue)break;}
 return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_592734d0

// @f4 0x140c70300  game/magic/MagicTarget.h:69
namespace ns_ActiveEffectList_ForEach_lambda_592734d0 {
class TESObjectREFR;

void BSTArray_ForEach_lambda_592734d0(TESObjectREFR* refr);

class TESObjectREFR {
public:
    void ActiveEffectList_ForEach_lambda_592734d0();

    uint8_t pad0[0x18];
    uint8_t unk18;
};

void TESObjectREFR::ActiveEffectList_ForEach_lambda_592734d0()
{
    unk18++;
    BSTArray_ForEach_lambda_592734d0(this);
    unk18--;
}
}   // namespace ns_ActiveEffectList_ForEach_lambda_592734d0

// @f4 0x140c70320  bscore/BSTArray.h:700
namespace ns_BSTArray_ForEach_lambda_603a3462 {
struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void** begin() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data); }
    void** end() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data) + base.size; }
};

int MagicTarget_lambda_603a3462_operator_call(void* context, void** element);

// Applies a check to every element of a list; stops at the first result that is not 1.
int BSTArray_ForEach_lambda_603a3462(ElementList* list, void* functor)
{
    int result = 1;
    for (void*& element : *list) {
        result = MagicTarget_lambda_603a3462_operator_call(functor, &element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_603a3462

// @f4 0x140c70390  game/magic/MagicTarget.h:69
namespace ns_ActiveEffectList_ForEach_lambda_603a3462 {
class TESObjectREFR;

void BSTArray_ForEach_lambda_603a3462(TESObjectREFR* refr);

class TESObjectREFR {
public:
    void ActiveEffectList_ForEach_lambda_603a3462();

    uint8_t pad0[0x18];
    uint8_t unk18;
};

void TESObjectREFR::ActiveEffectList_ForEach_lambda_603a3462()
{
    unk18++;
    BSTArray_ForEach_lambda_603a3462(this);
    unk18--;
}
}   // namespace ns_ActiveEffectList_ForEach_lambda_603a3462

// @f4 0x140c703b0  bscore/BSTArray.h:700
namespace ns_BSTArray_ForEach_lambda_777eb10d {
// BSTArray<BSTSmartPointer<ActiveEffect>,BSTArrayHeapAllocator>::ForEach<<lambda_777eb10d8304d61b253faf882e59cba2> >
// src: PC_PDB_2019 0x140c703b0
namespace BSContainer { enum ForEachResult { kStop = 0, kContinue = 1 }; }


template <class T> class BSTSmartPointer
{
public:
    T* pPtr;
    T* operator->() const { return pPtr; }
    operator T*() const { return pPtr; }
};

struct Lambda
{
    bool* pbResult;
    Actor** ppCaster;
    BSContainer::ForEachResult operator()(const BSTSmartPointer<ActiveEffect>& arEffect) const
    {
        *pbResult = arEffect && arEffect->pEffect->IsHostile() && arEffect->IsCaster(*ppCaster);
        return (BSContainer::ForEachResult)(*pbResult == false);
    }
};

template <class T> class Array : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    T* begin() { return size == 0 ? NULL : (T*)data; }
    T* end() { return size == 0 ? NULL : (T*)data + size; }
    template <class F> BSContainer::ForEachResult ForEach(const F& functor)
    {
        BSContainer::ForEachResult result = BSContainer::kContinue;
        for (T* it = begin(), *last = end(); it != last; ++it)
        {
            result = functor(*it);
            if (result != BSContainer::kContinue)
                break;
        }
        return result;
    }
};

template BSContainer::ForEachResult Array<BSTSmartPointer<ActiveEffect> >::ForEach<Lambda>(const Lambda&);
}   // namespace ns_BSTArray_ForEach_lambda_777eb10d

// @f4 0x140c70460  game/magic/MagicTarget.h:69
namespace ns_ActiveEffectList_ForEach_lambda_777eb10d {
class TESObjectREFR;

void BSTArray_ForEach_lambda_777eb10d(TESObjectREFR* refr);

class TESObjectREFR {
public:
    void ActiveEffectList_ForEach_lambda_777eb10d();

    uint8_t pad0[0x18];
    uint8_t unk18;
};

void TESObjectREFR::ActiveEffectList_ForEach_lambda_777eb10d()
{
    unk18++;
    BSTArray_ForEach_lambda_777eb10d(this);
    unk18--;
}
}   // namespace ns_ActiveEffectList_ForEach_lambda_777eb10d

// @f4 0x140c70480  bscore/BSTArray.h:700
class Element
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038(float value, bool flag);
};

class ElementArray
{
public:
    uint32_t BSTArray_ForEach_lambda_7d23c849();

    Element** items;
    uint8_t unknown008[0x8];
    uint32_t count;
};

uint32_t ElementArray::BSTArray_ForEach_lambda_7d23c849()
{
    Element** begin = count == 0 ? 0 : items;
    Element** end = count == 0 ? 0 : items + count;
    for (Element** element = begin; element != end; ++element)
    {
        Element* item = *element;
        if (item)
            item->unknown038(0.0f, true);
    }
    return 1;
}

// @f4 0x140c704e0  game/magic/MagicTarget.h:69
namespace ns_ActiveEffectList_ForEach_lambda_7d23c849 {
class ActiveEffect
{
public:
    virtual void v0();
    virtual void AdjustForPerks();
    virtual void OnAdd();
    virtual void OnRemove();
    virtual void GetVisualsTarget();
    virtual void v5();
    virtual void EvaluateConditions();
    virtual void Update(float afDelta, bool abFlag);
};

template <class T>
struct BSTSmartPointer
{
    T* pObject;
    T* get() const { return pObject; }
    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }
};

template <class T>
struct BSTArray : BSTArrayHeapAllocator, BSTArrayBase
{
    T* begin() { return size == 0 ? 0 : (T*)data; }
    T* end() { return size == 0 ? 0 : (T*)data + size; }
};

struct Lambda
{
    void operator()(const BSTSmartPointer<ActiveEffect>& spEffect) const
    {
        if (spEffect)
            spEffect->Update(0.0f, true);
    }
};

class ActiveEffectList
{
public:
    BSTArray<BSTSmartPointer<ActiveEffect> > DataA;
    unsigned char ucIterating;
public:
    void ForEach(const Lambda& arFunctor);
};
// src: PC_PDB_2019 0x140c704e0
void ActiveEffectList::ForEach(const Lambda& arFunctor)
{
    ++ucIterating;
    BSTSmartPointer<ActiveEffect>* it = DataA.begin();
    BSTSmartPointer<ActiveEffect>* last = DataA.end();
    for (; it != last; ++it)
        arFunctor(*it);
    --ucIterating;
}
}   // namespace ns_ActiveEffectList_ForEach_lambda_7d23c849

// @f4 0x140c70550  bscore/BSTArray.h:700
namespace ns_BSTArray_ForEach_lambda_871b7014 {
struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void** begin() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data); }
    void** end() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data) + base.size; }
};

int MagicTarget_lambda_871b7014_operator_call(void* context, void** element);

// Applies a check to every element of a list; stops at the first result that is not 1.
int BSTArray_ForEach_lambda_871b7014(ElementList* list, void* functor)
{
    int result = 1;
    for (void*& element : *list) {
        result = MagicTarget_lambda_871b7014_operator_call(functor, &element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_871b7014

// @f4 0x140c705c0  game/magic/MagicTarget.h:69
namespace ns_ActiveEffectList_ForEach_lambda_871b7014 {
class TESObjectREFR;

void BSTArray_ForEach_lambda_871b7014(TESObjectREFR* refr);

class TESObjectREFR {
public:
    void ActiveEffectList_ForEach_lambda_871b7014();

    uint8_t pad0[0x18];
    uint8_t unk18;
};

void TESObjectREFR::ActiveEffectList_ForEach_lambda_871b7014()
{
    unk18++;
    BSTArray_ForEach_lambda_871b7014(this);
    unk18--;
}
}   // namespace ns_ActiveEffectList_ForEach_lambda_871b7014

// @f4 0x140c706b0  bscore/BSTArray.h:712
namespace ns_BSTArray_EnchantmentItem_BSTArrayHeapAllocator_ForEach_lambda_8cf0d581 {
struct Item;
struct Visitor;

uint32_t MagicTarget_lambda_8cf0d581_operator_call(Visitor* visitor, Item* item);

struct Array : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t BSTArray_EnchantmentItem_BSTArrayHeapAllocator_ForEach_lambda_8cf0d581(Visitor* visitor);
};

// Visits each item until one returns something other than 1, and returns that; 1 when all were visited.
uint32_t Array::BSTArray_EnchantmentItem_BSTArrayHeapAllocator_ForEach_lambda_8cf0d581(Visitor* functor)
{
    Item** it = size == 0 ? NULL : static_cast<Item**>(data);
    Item** end = size == 0 ? NULL : static_cast<Item**>(data) + size;
    uint32_t result = 1;
    for (; it != end; ++it)
    {
        result = MagicTarget_lambda_8cf0d581_operator_call(functor, *it);
        if (result != 1)
        {
            break;
        }
    }
    return result;
}
}   // namespace ns_BSTArray_EnchantmentItem_BSTArrayHeapAllocator_ForEach_lambda_8cf0d581

// @f4 0x140c70720  bscore/BSTArray.h:700
namespace ns_BSTArray_ForEach_lambda_aeb720c5 {
namespace BSContainer {enum ForEachResult {Stop,Continue};}
class ActiveEffect {
public:
 bool IsCaster(const Actor*)const;void Dispel(bool);EffectSetting* QEffectSetting()const;
 bool TestFlag(unsigned int bit)const{unsigned int flags=*reinterpret_cast<const unsigned int*>(reinterpret_cast<const char*>(this)+132);unsigned char shifted=static_cast<unsigned char>(flags>>bit);return (shifted&1)!=0;}
};
struct BSTSmartPointerIntrusiveRefCount;
template<class T,class P=BSTSmartPointerIntrusiveRefCount>class BSTSmartPointer {T* pPtr;public:T* get()const{return pPtr;}};
template<class T>class BSTArrayConstIterator {
 const T* item;
public:BSTArrayConstIterator():item(0){}explicit BSTArrayConstIterator(const T* p):item(p){}
 const T& operator*()const{return *item;}bool operator!=(const T* end)const{return item!=end;}
 BSTArrayConstIterator& operator++(){++item;return *this;}
};
template<class T,class A=BSTArrayHeapAllocator>class BSTArray:public A,public BSTArrayBase {
public:BSTArrayConstIterator<T> begin()const{if(size==0)return BSTArrayConstIterator<T>();return BSTArrayConstIterator<T>(static_cast<const T*>(this->data));}
 const T* end()const{if(size==0)return 0;return static_cast<const T*>(this->data)+size;}
 template<class F>BSContainer::ForEachResult ForEach(const F&);
};
struct DispelSettingVisitor;
class MagicTarget {
 friend struct DispelSettingVisitor;
 void QueueRemoveEffect(ActiveEffect&);
};
struct DispelSettingVisitor {
 Actor* const& caster;EffectSetting* const& setting;MagicTarget* target;
 BSContainer::ForEachResult operator()(const BSTSmartPointer<ActiveEffect>& entry)const {
  ActiveEffect* effect=entry.get();
  bool casterMatches=!caster||effect->IsCaster(caster);
  if(effect&&!effect->TestFlag(18)&&effect->QEffectSetting()==setting&&casterMatches){
   effect->Dispel(true);target->QueueRemoveEffect(*effect);
  }
  return BSContainer::Continue;
 }
};// src: PC_PDB_2019 0x140c70720
// src: reasoned name for matching-effect visitor captures
template<>
template<>
BSContainer::ForEachResult BSTArray<BSTSmartPointer<ActiveEffect>,BSTArrayHeapAllocator>::ForEach<DispelSettingVisitor>(const DispelSettingVisitor& functor) {
 BSTArrayConstIterator<BSTSmartPointer<ActiveEffect> > current=begin();const BSTSmartPointer<ActiveEffect>* finish=end();
 BSContainer::ForEachResult result=BSContainer::Continue;
 for(;current!=finish;++current){result=functor(*current);if(result!=BSContainer::Continue)break;}
 return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_aeb720c5

// @f4 0x140c707f0  game/magic/MagicTarget.h:69
namespace ns_ActiveEffectList_ForEach_lambda_aeb720c5 {
class TESObjectREFR;

void BSTArray_ForEach_lambda_aeb720c5(TESObjectREFR* refr);

class TESObjectREFR {
public:
    void ActiveEffectList_ForEach_lambda_aeb720c5();

    uint8_t pad0[0x18];
    uint8_t unk18;
};

void TESObjectREFR::ActiveEffectList_ForEach_lambda_aeb720c5()
{
    unk18++;
    BSTArray_ForEach_lambda_aeb720c5(this);
    unk18--;
}
}   // namespace ns_ActiveEffectList_ForEach_lambda_aeb720c5

// @f4 0x140c70810  bscore/BSTArray.h:700
namespace ns_BSTArray_ForEach_lambda_b6c43b3c {
class MagicItem;
class TESBoundObject;

class MagicTarget;
class ActiveEffect
{
public:
    virtual ~ActiveEffect();

    uint64_t unknown08, unknown10, unknown18, unknown20, unknown28;
    uint64_t unknown30, unknown38, unknown40;
    MagicItem* pSpell;
    EffectItem* pEffect;
    MagicTarget* pTarget;
    TESBoundObject* pSource;
};

enum ForEachResult { kStop, kContinue };

struct FindEnchantmentEffectFunctor
{
    bool& found;
    MagicItem* const& spell;
    TESBoundObject* const& source;

    ForEachResult operator()(ActiveEffect* const& apEffect) const
    {
        found = apEffect && apEffect->pSpell == spell && apEffect->pSource == source;
        return found ? kStop : kContinue;
    }
};

class ActiveEffectList : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    class iterator
    {
    public:
        iterator(ActiveEffect** apEntry) : entry(apEntry) {}
        ActiveEffect*& operator*() const { return *entry; }
        iterator& operator++() { ++entry; return *this; }
        bool operator!=(const iterator& arOther) const { return entry != arOther.entry; }

    private:
        ActiveEffect** entry;
    };

    iterator begin() const
    {
        return iterator(!size ? nullptr : static_cast<ActiveEffect**>(data));
    }

    iterator end() const
    {
        return iterator(!size ? nullptr : static_cast<ActiveEffect**>(data) + size);
    }

    ForEachResult BSTArray_ForEach_lambda_b6c43b3c(const FindEnchantmentEffectFunctor& functor) const;
};

// src: PC_PDB_2019 0x140c70810 (BSTArray<BSTSmartPointer<ActiveEffect>>::ForEach<lambda>; placeholder name)
ForEachResult ActiveEffectList::BSTArray_ForEach_lambda_b6c43b3c(const FindEnchantmentEffectFunctor& functor) const
{
    ForEachResult result = kContinue;
    for (iterator it = begin(), last = end(); it != last; ++it) {
        result = functor(*it);
        if (result != kContinue)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_b6c43b3c

// @f4 0x140c70890  game/magic/MagicTarget.h:69
namespace ns_ActiveEffectList_ForEach_lambda_b6c43b3c {
class TESObjectREFR;

void BSTArray_ForEach_lambda_b6c43b3c(TESObjectREFR* refr);

class TESObjectREFR {
public:
    void ActiveEffectList_ForEach_lambda_b6c43b3c();

    uint8_t pad0[0x18];
    uint8_t unk18;
};

void TESObjectREFR::ActiveEffectList_ForEach_lambda_b6c43b3c()
{
    unk18++;
    BSTArray_ForEach_lambda_b6c43b3c(this);
    unk18--;
}
}   // namespace ns_ActiveEffectList_ForEach_lambda_b6c43b3c

// @f4 0x140c708b0  bscore/BSTArray.h:700
namespace ns_BSTArray_ForEach_lambda_b810f9f5 {
// addr: 0x140c708b0
// src: reasoned; PC_PDB_2019 0x140c708b0

struct ActiveEffect {
    virtual void v00();
    virtual void AdjustForPerks();
    virtual void OnAdd();
    virtual void OnRemove();
    virtual void GetVisualsTarget();
    virtual void Update();
    virtual void EvaluateConditions();
    virtual void EvaluateActiveStatus();
    virtual bool IsCausingHealthDamage();
    uint8_t pad[0x7c];
    uint32_t flags;
};

struct Lambda {
    bool* pResult;
};

struct Array {
    ActiveEffect** data;
    uint32_t cap;
    uint32_t pad;
    uint32_t size;
};

int BSTArray_ForEach_lambda_b810f9f5(Array* arr, const Lambda* functor)
{
    ActiveEffect** it = arr->size == 0 ? 0 : arr->data;
    ActiveEffect** e = arr->size == 0 ? 0 : arr->data + arr->size;
    int r = 1;
    for (; it != e; ++it) {
        ActiveEffect* fx = *it;
        *functor->pResult = fx && ((uint8_t)~(uint8_t)(fx->flags >> 15) & 1 ? fx->IsCausingHealthDamage() : false);
        r = *functor->pResult == false;
        if (r != 1) break;
    }
    return r;
}
}   // namespace ns_BSTArray_ForEach_lambda_b810f9f5

// @f4 0x140c70960  game/magic/MagicTarget.h:69
namespace ns_ActiveEffectList_ForEach_lambda_b810f9f5 {
class TESObjectREFR;

void BSTArray_ForEach_lambda_b810f9f5(TESObjectREFR* refr);

class TESObjectREFR {
public:
    void ActiveEffectList_ForEach_lambda_b810f9f5();

    uint8_t pad0[0x18];
    uint8_t unk18;
};

void TESObjectREFR::ActiveEffectList_ForEach_lambda_b810f9f5()
{
    unk18++;
    BSTArray_ForEach_lambda_b810f9f5(this);
    unk18--;
}
}   // namespace ns_ActiveEffectList_ForEach_lambda_b810f9f5

// @f4 0x140c70980  bscore/BSTArray.h:700
namespace ns_BSTArray_ForEach_lambda_cadb6cdd {
namespace BSContainer {enum ForEachResult {Stop,Continue};}
class MagicItem;class MagicTarget;class TESBoundObject;class ActiveEffect {
public:
 unsigned char priorEffectState[72];MagicItem* pSpell;EffectItem* pEffect;MagicTarget* pTarget;TESBoundObject* pSource;BSSimpleList<ReferenceEffect*>* pHitEffects;MagicItem* pDisplacementSpell;
 float fElapsedSeconds,fDuration,fMagnitude;unsigned int uiFlags;
 void Dispel(bool);EffectSetting* QEffectSetting()const;
 bool TestFlag(unsigned int bit)const{unsigned char shifted=static_cast<unsigned char>(uiFlags>>bit);return (shifted&1)!=0;}
};struct BSTSmartPointerIntrusiveRefCount;
template<class T,class P=BSTSmartPointerIntrusiveRefCount>class BSTSmartPointer {T* pPtr;public:T* get()const{return pPtr;}};
template<class T>class BSTArrayConstIterator {
 const T* item;
public:BSTArrayConstIterator():item(0){}explicit BSTArrayConstIterator(const T* p):item(p){}
 const T& operator*()const{return *item;}bool operator!=(const T* end)const{return item!=end;}
 BSTArrayConstIterator& operator++(){++item;return *this;}
};
template<class T,class A=BSTArrayHeapAllocator>class BSTArray:public A,public BSTArrayBase {
public:BSTArrayConstIterator<T> begin()const{if(size==0)return BSTArrayConstIterator<T>();return BSTArrayConstIterator<T>(static_cast<const T*>(this->data));}
 const T* end()const{if(size==0)return 0;return static_cast<const T*>(this->data)+size;}
 template<class F>BSContainer::ForEachResult ForEach(const F&);
};
struct DispelOtherSpellSettingVisitor;
class MagicTarget {
 friend struct DispelOtherSpellSettingVisitor;
 void QueueRemoveEffect(ActiveEffect&);
};
struct DispelOtherSpellSettingVisitor {
 EffectSetting* const& setting;MagicItem* const& excludedSpell;MagicTarget* target;
 BSContainer::ForEachResult operator()(const BSTSmartPointer<ActiveEffect>& entry)const {
  ActiveEffect* effect=entry.get();
  if(effect&&!effect->TestFlag(18)&&effect->QEffectSetting()==setting&&effect->pSpell!=excludedSpell){
   effect->Dispel(true);target->QueueRemoveEffect(*effect);
  }
  return BSContainer::Continue;
 }
};
// src: PC_PDB_2019 0x140c70980
// src: reasoned names for captures selecting matching effects from a different spell
 template<>template<>
BSContainer::ForEachResult BSTArray<BSTSmartPointer<ActiveEffect>,BSTArrayHeapAllocator>::ForEach<DispelOtherSpellSettingVisitor>(const DispelOtherSpellSettingVisitor& functor) {
 BSTArrayConstIterator<BSTSmartPointer<ActiveEffect> > current=begin();const BSTSmartPointer<ActiveEffect>* finish=end();
 BSContainer::ForEachResult result=BSContainer::Continue;
 for(;current!=finish;++current){result=functor(*current);if(result!=BSContainer::Continue)break;}
 return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_cadb6cdd

// @f4 0x140c70a20  game/magic/MagicTarget.h:69
namespace ns_ActiveEffectList_ForEach_lambda_cadb6cdd {
class TESObjectREFR;

void BSTArray_ForEach_lambda_cadb6cdd(TESObjectREFR* refr);

class TESObjectREFR {
public:
    void ActiveEffectList_ForEach_lambda_cadb6cdd();

    uint8_t pad0[0x18];
    uint8_t unk18;
};

void TESObjectREFR::ActiveEffectList_ForEach_lambda_cadb6cdd()
{
    unk18++;
    BSTArray_ForEach_lambda_cadb6cdd(this);
    unk18--;
}
}   // namespace ns_ActiveEffectList_ForEach_lambda_cadb6cdd

// @f4 0x140c70a40  bscore/BSTArray.h:700
namespace ns_BSTArray_ForEach_lambda_d76a7a8e {
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

class MagicItem;
class ActiveEffect
{
public:
    void** vtable;
    char pad0[0x40];
    MagicItem* pSpell;
    char pad1[0x20];
    void* pDisplacementSpell;
};

template <class T, class RefCountPolicy>
class BSTSmartPointer
{
public:
    T* ptr;

    operator T*() const { return ptr; }
};

class BSTSmartPointerIntrusiveRefCount
{
};

typedef void (*ActiveEffectVFunc)(ActiveEffect*, float, bool);

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class iterator
    {
    public:
        iterator(T* ptr) : current(ptr) {}
        T& operator*() const { return *current; }
        iterator& operator++()
        {
            ++current;
            return *this;
        }
        bool operator!=(const iterator& other) const { return current != other.current; }

        T* current;
    };

    iterator begin() { return iterator(size == 0 ? 0 : (T*)data); }
    iterator end() { return iterator(size == 0 ? 0 : (T*)data + size); }

    template <class Functor>
    BSContainer::ForEachResult ForEach(const Functor& functor);
};

struct ApplyActiveEffectFunctor
{
    void** match;
    void** value;

    BSContainer::ForEachResult operator()(BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount>& item) const
    {
        ActiveEffect* effect = item.ptr;
        if (effect)
        {
            if (effect->pSpell != *match)
                return BSContainer::kContinue;

            void* value = *this->value;
            effect->pDisplacementSpell = value;
            ActiveEffectVFunc* vtable = *reinterpret_cast<ActiveEffectVFunc**>(effect);
            vtable[0x38 / 8](effect, 0.0f, true);
        }
        return BSContainer::kContinue;
    }
};

// src: PC_PDB_2019 0x140c70a40
template <>
template <>
BSContainer::ForEachResult BSTArray<BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::ForEach<ApplyActiveEffectFunctor>(const ApplyActiveEffectFunctor& functor)
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    for (iterator it = begin(), itEnd = end(); it != itEnd; ++it)
    {
        eResult = functor(*it);
        if (eResult != BSContainer::kContinue)
            break;
    }
    return eResult;
}
}   // namespace ns_BSTArray_ForEach_lambda_d76a7a8e

// @f4 0x140c70ac0  game/magic/MagicTarget.h:69
namespace ns_ActiveEffectList_ForEach_lambda_d76a7a8e {
class TESObjectREFR;

void BSTArray_ForEach_lambda_d76a7a8e(TESObjectREFR* refr);

class TESObjectREFR {
public:
    void ActiveEffectList_ForEach_lambda_d76a7a8e();

    uint8_t pad0[0x18];
    uint8_t unk18;
};

void TESObjectREFR::ActiveEffectList_ForEach_lambda_d76a7a8e()
{
    unk18++;
    BSTArray_ForEach_lambda_d76a7a8e(this);
    unk18--;
}
}   // namespace ns_ActiveEffectList_ForEach_lambda_d76a7a8e

// @f4 0x140c70ae0  bscore/BSTArray.h:700
namespace ns_BSTArray_ForEach_lambda_eaaee81e {
struct Node
{
    char pad00[0x84];
    uint32_t flags;             // 0x84
};

void ActiveEffect_Dispel(Node* node, uint8_t flag);

struct NodeList
{
    Node** data;      // 0x00
    uint32_t capacity;          // 0x08
    uint32_t pad0c;
    uint32_t size;              // 0x10

    Node** begin() { return size == 0 ? 0 : data; }
    Node** end() { return size == 0 ? 0 : data + size; }
};

int BSTArray_ForEach_lambda_eaaee81e(NodeList* list, const char** functor)
{
    Node** it = list->begin();
    Node** last = list->end();
    for (; it != last; ++it)
    {
        Node* node = *it;
        if (node)
        {
            if (**functor)
                node->flags |= 0x80000000;
            ActiveEffect_Dispel(node, 1);
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSTArray_ForEach_lambda_eaaee81e

// @f4 0x140c70b50  game/magic/MagicTarget.h:69
namespace ns_ActiveEffectList_ForEach_lambda_eaaee81e {
class TESObjectREFR;

void BSTArray_ForEach_lambda_eaaee81e(TESObjectREFR* refr);

class TESObjectREFR {
public:
    void ActiveEffectList_ForEach_lambda_eaaee81e();

    uint8_t pad0[0x18];
    uint8_t unk18;
};

void TESObjectREFR::ActiveEffectList_ForEach_lambda_eaaee81e()
{
    unk18++;
    BSTArray_ForEach_lambda_eaaee81e(this);
    unk18--;
}
}   // namespace ns_ActiveEffectList_ForEach_lambda_eaaee81e

// @f4 0x140c70b70  bscore/BSTArray.h:700
namespace ns_BSTArray_ForEach_lambda_f184e560 {
namespace BSContainer {enum ForEachResult {Stop,Continue};}
namespace EffectArchetypes {enum ArchetypeID:int;}
class EffectSetting {
public:struct EffectSettingData {unsigned char otherData[96];EffectArchetypes::ArchetypeID eArchetype;};
 unsigned char settingState[112];EffectSettingData data;
};
class ActiveEffect {
public:
 bool IsCaster(const Actor*)const;void Dispel(bool);EffectSetting* QEffectSetting()const;
 bool TestFlag(unsigned int bit)const{unsigned int flags=*reinterpret_cast<const unsigned int*>(reinterpret_cast<const char*>(this)+132);unsigned char shifted=static_cast<unsigned char>(flags>>bit);return (shifted&1)!=0;}
};
struct BSTSmartPointerIntrusiveRefCount;
template<class T,class P=BSTSmartPointerIntrusiveRefCount>class BSTSmartPointer {T* pPtr;public:T* get()const{return pPtr;}};
template<class T>class BSTArrayConstIterator {
 const T* item;
public:BSTArrayConstIterator():item(0){}explicit BSTArrayConstIterator(const T* p):item(p){}
 const T& operator*()const{return *item;}bool operator!=(const T* end)const{return item!=end;}
 BSTArrayConstIterator& operator++(){++item;return *this;}
};
template<class T,class A=BSTArrayHeapAllocator>class BSTArray:public A,public BSTArrayBase {
public:BSTArrayConstIterator<T> begin()const{if(size==0)return BSTArrayConstIterator<T>();return BSTArrayConstIterator<T>(static_cast<const T*>(this->data));}
 const T* end()const{if(size==0)return 0;return static_cast<const T*>(this->data)+size;}
 template<class F>BSContainer::ForEachResult ForEach(const F&);
};
struct DispelArchetypeVisitor;
class MagicTarget {
 friend struct DispelArchetypeVisitor;
 void QueueRemoveEffect(ActiveEffect&);
};
struct DispelArchetypeVisitor {
 Actor* const& caster;const EffectArchetypes::ArchetypeID& archetype;MagicTarget* target;
 BSContainer::ForEachResult operator()(const BSTSmartPointer<ActiveEffect>& entry)const {
  ActiveEffect* effect=entry.get();
  bool casterMatches=!caster||effect->IsCaster(caster);
  if(effect&&!effect->TestFlag(18)&&effect->QEffectSetting()->data.eArchetype==archetype&&casterMatches){
   effect->Dispel(true);target->QueueRemoveEffect(*effect);
  }
  return BSContainer::Continue;
 }
};// src: PC_PDB_2019 0x140c70b70
// src: reasoned name for matching-effect visitor captures
template<>
template<>
BSContainer::ForEachResult BSTArray<BSTSmartPointer<ActiveEffect>,BSTArrayHeapAllocator>::ForEach<DispelArchetypeVisitor>(const DispelArchetypeVisitor& functor) {
 BSTArrayConstIterator<BSTSmartPointer<ActiveEffect> > current=begin();const BSTSmartPointer<ActiveEffect>* finish=end();
 BSContainer::ForEachResult result=BSContainer::Continue;
 for(;current!=finish;++current){result=functor(*current);if(result!=BSContainer::Continue)break;}
 return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_f184e560

// @f4 0x140c70c40  game/magic/MagicTarget.h:69
namespace ns_ActiveEffectList_ForEach_lambda_f184e560 {
class TESObjectREFR;

void BSTArray_ForEach_lambda_f184e560(TESObjectREFR* refr);

class TESObjectREFR {
public:
    void ActiveEffectList_ForEach_lambda_f184e560();

    uint8_t pad0[0x18];
    uint8_t unk18;
};

void TESObjectREFR::ActiveEffectList_ForEach_lambda_f184e560()
{
    unk18++;
    BSTArray_ForEach_lambda_f184e560(this);
    unk18--;
}
}   // namespace ns_ActiveEffectList_ForEach_lambda_f184e560

// @f4 0x140c70c60  bscore/BSTArray.h:700
namespace ns_BSTArray_ForEach_lambda_f674adc1 {
// addr: 0x140c70c60
// src: Fallout4 PC_PDB_2019 0x140c70c60 BSTArray ForEach over ActiveEffect smart pointers

struct ActiveEffect {
    virtual void V00();
    virtual void AdjustForPerks();
    virtual void OnAdd();
    virtual void OnRemove();
    virtual void GetVisualsTarget();
    virtual void Update();
    virtual void EvaluateConditions();
    virtual void EvaluateActiveStatus();
    virtual void IsCausingHealthDamage();
    virtual bool IsCausingRadDamage();

    char pad08[0x7C];
    unsigned int uiFlags;
};

struct EffectPtr {
    ActiveEffect* pEffect;
};

struct EffectFunctor {
    bool* pbResult;
};

struct EffectArray {
    EffectPtr* pData;
    unsigned int uiCapacity;
    unsigned int uiPad;
    unsigned int uiSize;
};

int BSTArray_ForEach_lambda_f674adc1(EffectArray* self, const EffectFunctor& functor) {
    EffectPtr* pIter = self->uiSize == 0 ? 0 : self->pData;
    EffectPtr* pEnd = self->uiSize == 0 ? 0 : self->pData + self->uiSize;
    int iResult = 1;
    for (; pIter != pEnd; ++pIter) {
        ActiveEffect* pEffect = pIter->pEffect;
        *functor.pbResult = pEffect && ((unsigned char)~(pEffect->uiFlags >> 15) & 1) && pEffect->IsCausingRadDamage();
        iResult = *functor.pbResult ? 0 : 1;
        if (iResult != 1)
            break;
    }
    return iResult;
}
}   // namespace ns_BSTArray_ForEach_lambda_f674adc1

// @f4 0x140c70d10  game/magic/MagicTarget.h:69
namespace ns_ActiveEffectList_ForEach_lambda_f674adc1 {
class TESObjectREFR;

void BSTArray_ForEach_lambda_f674adc1(TESObjectREFR* refr);

class TESObjectREFR {
public:
    void ActiveEffectList_ForEach_lambda_f674adc1();

    uint8_t pad0[0x18];
    uint8_t unk18;
};

void TESObjectREFR::ActiveEffectList_ForEach_lambda_f674adc1()
{
    unk18++;
    BSTArray_ForEach_lambda_f674adc1(this);
    unk18--;
}
}   // namespace ns_ActiveEffectList_ForEach_lambda_f674adc1

// @f4 0x140c70d30  bscore/BSTArray.h:700
namespace ns_BSTArray_ForEach_lambda_fcde67ea {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;

struct Object
{
    void* data;
    uint8_t pad8[0x8];
    uint32_t count;
};

struct Object2
{
    void* ptr;
};

struct Object3
{
    Object6* m0;
    Object4* m8;
    Object5* m10;
};

struct Object4
{
    void* m0;
};

struct Object5
{
    uint8_t flag;
};

struct Object6
{
    void* m0;
};

struct Object7
{
    uint8_t pad0[0x48];
    void* m48;
    void* m50;
    uint8_t pad58[0x2c];
    uint32_t m84;
};

extern "C" bool EffectItem_IsUsageMonitorEffect(void* obj);

int BSTArray_ForEach_lambda_fcde67ea(Object* arr, Object3* functor)
{

    Object2* it;
    Object2* end;
    Object* array = arr;
    if (!(((uint32_t)(arr->count)) != 0)) {
        it = nullptr;
    } else {
        it = (Object2*)array->data;
    }
    if (!(((uint32_t)(arr->count)) != 0)) {
        end = nullptr;
    }
    else
    {
        end = (Object2*)((uint8_t*)array->data + (uint64_t)((uint32_t)(arr->count)) * 8);
    }
    int result = 1;
    if (it != end)
    {
        do
        {
            Object7* effect = (Object7*)it->ptr;
            if (effect != nullptr)
            {
                if (effect->m48 == functor->m0->m0)
                {
                    uint8_t bit = (uint8_t)(effect->m84 >> 15);
                    bit = ~bit;
                    if ((bit & 1) != 0)
                    {
                        void* hoist0 = effect->m50;
                        if (!EffectItem_IsUsageMonitorEffect(hoist0))
                        {
                            if (it->ptr != functor->m8->m0)
                            {
                                functor->m10->flag = 0;
                            }
                        }
                    }
                }
            }
            result = functor->m10->flag != 0;
            if (result != 1)
                break;
            it = (Object2*)((uint8_t*)it + 8);
        } while (it != end);
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_fcde67ea

// @f4 0x140c70df0  game/magic/MagicTarget.h:69
namespace ns_ActiveEffectList_ForEach_lambda_fcde67ea {
class TESObjectREFR;

void BSTArray_ForEach_lambda_fcde67ea(TESObjectREFR* refr);

class TESObjectREFR {
public:
    void ActiveEffectList_ForEach_lambda_fcde67ea();

    uint8_t pad0[0x18];
    uint8_t unk18;
};

void TESObjectREFR::ActiveEffectList_ForEach_lambda_fcde67ea()
{
    unk18++;
    BSTArray_ForEach_lambda_fcde67ea(this);
    unk18--;
}
}   // namespace ns_ActiveEffectList_ForEach_lambda_fcde67ea

// @f4 0x140c70e10  bscore/BSTArray.h:676
namespace ns_BSTArray_ForEach_DispelEffectFunctor {
// src: PDB 1.10.155
struct MagicItem;

// src: PDB 1.10.155
struct ActiveEffect {
    void* pad[9];
    MagicItem* pSpell;

    MagicItem* GetSpell() const { return pSpell; }
};

// src: PDB 1.10.155
struct DispelEffectFunctor {
    bool remove;
};

// src: BSTArray.h (shared allocator and count types)
struct EffectArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

bool GetEffectsDispel(MagicItem* item);
void ActiveEffect_Dispel(ActiveEffect* effect, bool remove);

// src: PC_PDB_2019 0x140c70e10
int BSTArray_ForEach_DispelEffectFunctor(EffectArray* array, DispelEffectFunctor& functor)
{
    EffectArray* self = array;
    uint32_t count = self->base.size;
    ActiveEffect** first = !count ? 0 : (ActiveEffect**)self->allocator.data;
    ActiveEffect** last = !array->base.size ? 0 : (ActiveEffect**)self->allocator.data + count;

    for (ActiveEffect** it = first; it != last; ++it) {
        ActiveEffect* effect = *it;
        MagicItem* spell = effect ? effect->GetSpell() : 0;
        if (spell && GetEffectsDispel(spell))
            ActiveEffect_Dispel(*it, functor.remove);
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSTArray_ForEach_DispelEffectFunctor

// @f4 0x140c70e90  game/magic/MagicTarget.h:62
namespace ns_ActiveEffectList_ForEach_DispelEffectFunctor {
class TESObjectREFR;

void BSTArray_ForEach_DispelEffectFunctor(TESObjectREFR* refr);

class TESObjectREFR {
public:
    void ActiveEffectList_ForEach_DispelEffectFunctor();

    uint8_t pad0[0x18];
    uint8_t unk18;
};

void TESObjectREFR::ActiveEffectList_ForEach_DispelEffectFunctor()
{
    unk18++;
    BSTArray_ForEach_DispelEffectFunctor(this);
    unk18--;
}
}   // namespace ns_ActiveEffectList_ForEach_DispelEffectFunctor

// @f4 0x140c70eb0  bscore/BSTArray.h:676
namespace ns_BSTArray_ForEach_DoneEffectGatherFunctor {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// ActiveEffectReferenceEffectController: the hit effects of an active effect.  src: PC_PDB_2019 (32 bytes)
struct ActiveEffectReferenceEffectController {
    void* vtable;
    ActiveEffect* pEffect;
    void* unk10;
    void* unk18;
};

// A magic effect active on a target.  src: PC_PDB_2019 (class ActiveEffect: BSIntrusiveRefCounted at 0x08, uiFlags at 0x84)
class NiNode;
class MagicItem;
class EffectItem;
class MagicTarget;
class TESBoundObject;
class ActiveEffect {
public:
    virtual ~ActiveEffect();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    bool IsDone() const { return ((uiFlags >> 18) & 1) != 0; }

    uint32_t uiRefCount;
    ActiveEffectReferenceEffectController HitEffectController;
    void* PersistentSound;
    uint32_t hCaster;
    NiNode* spSourceNode;
    MagicItem* pSpell;
    EffectItem* pEffect;
    MagicTarget* pTarget;
    TESBoundObject* pSource;
    void* pHitEffects;
    MagicItem* pDisplacementSpell;
    float fElapsedSeconds;
    float fDuration;
    float fMagnitude;
    uint32_t uiFlags;
};

// BSTSmartPointer<ActiveEffect,BSTSmartPointerIntrusiveRefCount>.  src: PC_PDB_2019 0x140c70eb0
class Unknown_EffectPtr {
public:
    Unknown_EffectPtr(const Unknown_EffectPtr& aRhs) : pObject(aRhs.pObject)
    {
        if (aRhs.pObject) {
            aRhs.pObject->IncRefCount();
        }
    }

    ActiveEffect* operator->() const { return pObject; }

    ActiveEffect* pObject;
};

// A position in the array.
class Unknown_Iterator {
public:
    explicit Unknown_Iterator(Unknown_EffectPtr* item) : item(item) {}
    Unknown_EffectPtr*& Get() { return item; }
    Unknown_EffectPtr& operator*() const { return *item; }
    Unknown_Iterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const Unknown_Iterator& other) const { return item != other.item; }

    Unknown_EffectPtr* item;
};

// BSContainer::ForEachResult
enum Unknown_Result {
    kStop = 0,
    kContinue = 1
};

// BSTArray<BSTSmartPointer<ActiveEffect,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>.
// src: PC_PDB_2019 0x140c70eb0
class Unknown_Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    Unknown_Iterator begin()
    {
        Unknown_EffectPtr* first = nullptr;
        if (size) {
            first = static_cast<Unknown_EffectPtr*>(data);
        }
        return Unknown_Iterator(first);
    }
    Unknown_Iterator end()
    {
        Unknown_EffectPtr* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<Unknown_EffectPtr*>(data) + size;
        }
        return Unknown_Iterator(last);
    }

    void Add(const Unknown_EffectPtr& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(Unknown_EffectPtr));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            new (static_cast<Unknown_EffectPtr*>(data) + index) Unknown_EffectPtr(item);
        }
    }

    Unknown_Result BSTArray_ForEach_DoneEffectGatherFunctor(class DoneEffectGatherFunctor& functor);
};

// Gathers the effects that are done.  src: PC_PDB_2019 (StartSpellHelpers::DoneEffectGatherFunctor, 24 bytes)
class DoneEffectGatherFunctor {
public:
    Unknown_Array ResultsA;
};

// BSTArray<BSTSmartPointer<ActiveEffect>>::ForEach<StartSpellHelpers::DoneEffectGatherFunctor>  src: PC_PDB_2019 0x140c70eb0
// Adds every effect that is done to the functor's array.
Unknown_Result Unknown_Array::BSTArray_ForEach_DoneEffectGatherFunctor(DoneEffectGatherFunctor& functor)
{
    for (auto& effect : *this) {
        if (effect.pObject && effect->IsDone()) {
            Unknown_Functor allocatorFunctor;
            allocatorFunctor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
            allocatorFunctor.allocator = &functor.ResultsA;
            uint32_t index = functor.ResultsA.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(allocatorFunctor), functor.ResultsA.capacity, sizeof(Unknown_EffectPtr));
            allocatorFunctor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
            if (index != (uint32_t)-1) {
                new (static_cast<Unknown_EffectPtr*>(functor.ResultsA.data) + index) Unknown_EffectPtr(effect);
            }
        }
    }
    return kContinue;
}
}   // namespace ns_BSTArray_ForEach_DoneEffectGatherFunctor

// @f4 0x140c70f90  game/magic/MagicTarget.h:62
namespace ns_ActiveEffectList_ForEach_StartSpellHelpers_DoneEffectGatherFunctor {
class TESObjectREFR;

void BSTArray_ForEach_DoneEffectGatherFunctor(TESObjectREFR* refr);

class TESObjectREFR {
public:
    void ActiveEffectList_ForEach_StartSpellHelpers_DoneEffectGatherFunctor();

    uint8_t pad0[0x18];
    uint8_t unk18;
};

void TESObjectREFR::ActiveEffectList_ForEach_StartSpellHelpers_DoneEffectGatherFunctor()
{
    unk18++;
    BSTArray_ForEach_DoneEffectGatherFunctor(this);
    unk18--;
}
}   // namespace ns_ActiveEffectList_ForEach_StartSpellHelpers_DoneEffectGatherFunctor

// @f4 0x140c70fb0  bscore/BSTArray.h:676
namespace ns_BSTArray_ForEach_FindActiveEffectByIDFunctor {
// src: PC_PDB_2019 0x140c70fb0

namespace BSContainer
{
    enum ForEachResult { kStop = 0, kContinue = 1 };
}

class ActiveEffect
{
public:
    virtual ~ActiveEffect();
    volatile long lRefCount;           // +0x08
    char pad0c[0x8c - 0x0c];
    unsigned short usUniqueID;         // +0x8c
};

struct BSTSmartPointerIntrusiveRefCount
{
    template <class T>
    static void Acquire(T* apObject) { _InterlockedIncrement(&apObject->lRefCount); }
    template <class T>
    static void Release(T* apObject)
    {
        if (!_InterlockedDecrement(&apObject->lRefCount))
            delete apObject;
    }
};

template <class T, class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer& operator=(const BSTSmartPointer& arOther)
    {
        T* pNew = arOther.pObject;
        T* pOld = pObject;
        if (pNew != pOld) {
            if (pNew)
                RefCountPolicy::Acquire(pNew);
            pObject = pNew;
            if (pOld)
                RefCountPolicy::Release(pOld);
        }
        return *this;
    }
    T* get() const { return pObject; }
    T* operator->() const { return pObject; }
    operator bool() const { return pObject != 0; }

    T* pObject;
};

class FindActiveEffectByIDFunctor
{
public:
    BSContainer::ForEachResult operator()(const BSTSmartPointer<ActiveEffect>& arspEffect)
    {
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        if (arspEffect && arspEffect->usUniqueID == usID) {
            spFoundEffect = arspEffect;
            eResult = BSContainer::kStop;
        }
        return eResult;
    }

    unsigned short usID;                           // +0x00
    BSTSmartPointer<ActiveEffect> spFoundEffect;   // +0x08
};


template <class F, class I>
struct CallFunctorT
{
    __forceinline CallFunctorT(F& arFunctor, I& arIter) : rFunctor(arFunctor), rIter(arIter) {}
    __forceinline BSContainer::ForEachResult operator()() const { return rFunctor(*rIter); }
    F& rFunctor;
    I& rIter;
};

template <class T, class A>
class BSTArray : public A, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;
    iterator begin() { return iterator(!size ? 0 : static_cast<T*>(A::data)); }
    iterator end() { return iterator(!size ? 0 : static_cast<T*>(A::data) + size); }

    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);

};

template <class T, class A>
template <class F>
BSContainer::ForEachResult BSTArray<T, A>::ForEach(F& functor)
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    for (iterator kIter = begin(), kEnd = end(); kIter != kEnd; ++kIter)
    {
        CallFunctorT<F, iterator> kCall(functor, kIter);
        eResult = kCall();
        if (eResult != BSContainer::kContinue)
            break;
    }
    return eResult;
}

template BSContainer::ForEachResult BSTArray<BSTSmartPointer<ActiveEffect>, BSTArrayHeapAllocator>::ForEach<FindActiveEffectByIDFunctor>(FindActiveEffectByIDFunctor&);
}   // namespace ns_BSTArray_ForEach_FindActiveEffectByIDFunctor

// @f4 0x140c71070  game/magic/MagicTarget.h:62
namespace ns_ActiveEffectList_ForEach_FindActiveEffectByIDFunctor {
class TESObjectREFR;

void BSTArray_ForEach_FindActiveEffectByIDFunctor(TESObjectREFR* refr);

class TESObjectREFR {
public:
    void ActiveEffectList_ForEach_FindActiveEffectByIDFunctor();

    uint8_t pad0[0x18];
    uint8_t unk18;
};

void TESObjectREFR::ActiveEffectList_ForEach_FindActiveEffectByIDFunctor()
{
    unk18++;
    BSTArray_ForEach_FindActiveEffectByIDFunctor(this);
    unk18--;
}
}   // namespace ns_ActiveEffectList_ForEach_FindActiveEffectByIDFunctor

// @f4 0x140c71090  bscore/BSTArray.h:676
namespace ns_BSTArray_ForEach_FindEffectKeywordOnTargetFunctor {
namespace BSContainer {
    enum ForEachResult {
        Stop,
        Continue
    };
}


// src: PC_PDB_2019 (class and member names)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data)); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data) + size); }

    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// src: PC_PDB_2019 (class names)
struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager>
class BSTSmartPointer {
public:
    T* get() const { return pPtr; }
    T* operator->() const { return pPtr; }
    operator bool() const { return pPtr != nullptr; }

    T* pPtr;
};
class MagicItem;

// src: PC_PDB_2019 (class name).  Reasoned fields: the spell and the effect item.
class ActiveEffect {
public:
    uint8_t unk00[0x48];
    MagicItem* pSpell;
    EffectItem* pEffect;
};

// Counts effect items until one matches.  Reasoned class: the base the keyword search derives from.
class EffectItemMatchFunctor {
public:
    virtual ~EffectItemMatchFunctor();
    virtual void Reset();
    virtual bool Match(EffectItem* apEffect);

    BSContainer::ForEachResult operator()(EffectItem* apEffect)
    {
        BSContainer::ForEachResult result = BSContainer::Continue;
        if (Match(apEffect)) {
            iFoundIndex = iIndex;
            result = BSContainer::Stop;
        } else {
            ++iIndex;
        }
        return result;
    }

    int iFoundIndex;
    unsigned int uiUnk0C;
    int iIndex;
    void* pUnk18;
};

// src: PC_PDB_2019 (class and field names)
class FindEffectKeywordOnTargetFunctor : public EffectItemMatchFunctor {
public:
    BSContainer::ForEachResult operator()(BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount>& arspEffect)
    {
        BSContainer::ForEachResult result = BSContainer::Continue;
        if (arspEffect) {
            result = EffectItemMatchFunctor::operator()(arspEffect->pEffect);
            if (result == BSContainer::Stop) {
                pSpell = arspEffect->pSpell;
            }
        }
        return result;
    }

    MagicItem* pSpell;
};

// src: PC_PDB_2019 0x140c71090
template <class T, class Allocator>
template <class F>
BSContainer::ForEachResult BSTArray<T, Allocator>::ForEach(F& functor)
{
    auto current = begin();
    const auto last = end();
    BSContainer::ForEachResult result = BSContainer::Continue;
    for (; current != last; ++current) {
        result = functor(*current);
        if (result != BSContainer::Continue) {
            break;
        }
    }
    return result;
}

template BSContainer::ForEachResult BSTArray<BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::ForEach(FindEffectKeywordOnTargetFunctor&);
}   // namespace ns_BSTArray_ForEach_FindEffectKeywordOnTargetFunctor

// @f4 0x140c71150  game/magic/MagicTarget.h:62
namespace ns_ActiveEffectList_ForEach_FindEffectKeywordOnTargetFunctor {
class TESObjectREFR;

void BSTArray_ForEach_FindEffectKeywordOnTargetFunctor(TESObjectREFR* refr);

class TESObjectREFR {
public:
    void ActiveEffectList_ForEach_FindEffectKeywordOnTargetFunctor();

    uint8_t pad0[0x18];
    uint8_t unk18;
};

void TESObjectREFR::ActiveEffectList_ForEach_FindEffectKeywordOnTargetFunctor()
{
    unk18++;
    BSTArray_ForEach_FindEffectKeywordOnTargetFunctor(this);
    unk18--;
}
}   // namespace ns_ActiveEffectList_ForEach_FindEffectKeywordOnTargetFunctor

// @f4 0x140c71170  bscore/BSTArray.h:676
namespace ns_BSTArray_ForEach_IsSpellTargetFunctor {
class MagicItem;
class Effect
{
public:
    bool MatchesReferenceEffectSetting() const;
};

class ActiveEffect
{
public:
    char pad00[0x48];
    MagicItem* pSpell;          // 0x48
    EffectItem* pEffect;        // 0x50
};

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class Policy>
class BSTSmartPointer
{
public:
    T* pPtr;
};

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

class IsSpellTargetFunctor
{
public:
    BSContainer::ForEachResult operator()(BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount>& aEffect)
    {
        ActiveEffect* effect = aEffect.pPtr;
        bFound = effect && effect->pSpell == pCheckSpell && !effect->pEffect->IsUsageMonitorEffect();
        return bFound ? BSContainer::kStop : BSContainer::kContinue;
    }

    MagicItem* pCheckSpell;
    bool bFound;
};

template <class T, class Allocator>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);

    T* begin() { return size == 0 ? 0 : static_cast<T*>(data); }
    T* end() { return size == 0 ? 0 : static_cast<T*>(data) + size; }
};

typedef BSTArray<BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> ActiveEffectArray;

// src: PC_PDB_2019 0x140c71170
template <>
template <>
BSContainer::ForEachResult ActiveEffectArray::ForEach<IsSpellTargetFunctor>(IsSpellTargetFunctor& functor)
{
    BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount>* it = begin();
    BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount>* last = end();
    BSContainer::ForEachResult result = BSContainer::kContinue;
    while (it != last)
    {
        result = functor(*it);
        if (result != BSContainer::kContinue)
            break;
        ++it;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_IsSpellTargetFunctor

// @f4 0x140c71210  game/magic/MagicTarget.h:62
namespace ns_ActiveEffectList_ForEach_IsSpellTargetFunctor {
class TESObjectREFR;

void BSTArray_ForEach_IsSpellTargetFunctor(TESObjectREFR* refr);

class TESObjectREFR {
public:
    void ActiveEffectList_ForEach_IsSpellTargetFunctor();

    uint8_t pad0[0x18];
    uint8_t unk18;
};

void TESObjectREFR::ActiveEffectList_ForEach_IsSpellTargetFunctor()
{
    unk18++;
    BSTArray_ForEach_IsSpellTargetFunctor(this);
    unk18--;
}
}   // namespace ns_ActiveEffectList_ForEach_IsSpellTargetFunctor

// @f4 0x140c71230  bscore/BSTArray.h:676
namespace ns_BSTArray_ForEach_IsSpellTypeTargetFunctor {
namespace BSContainer {
    enum ForEachResult {
        Stop,
        Continue
    };
}


// src: PC_PDB_2019 (class and member names)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data)); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data) + size); }

    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// src: PC_PDB_2019 (class names)
struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager>
class BSTSmartPointer {
public:
    T* get() const { return pPtr; }
    T* operator->() const { return pPtr; }
    operator bool() const { return pPtr != nullptr; }

    T* pPtr;
};
namespace MagicSystem {
    enum SpellType {
        kSpellType_Spell = 0
    };
}

// src: PC_PDB_2019 (class and member names).  GetSpellType is the 104th virtual function.
class MagicItem {
public:
    virtual ~MagicItem();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void V005();
    virtual void V006();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange();
    virtual void RemoveChange();
    virtual void FindInFileFast();
    virtual void CheckSaveGame();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void InitItemImpl();
    virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType();
    virtual void GetFormDetailedString();
    virtual void GetKnown();
    virtual void GetRandomAnim();
    virtual void GetPlayable();
    virtual void IsHeadingMarker();
    virtual void IsHeadtrackMarker();
    virtual void GetDangerous();
    virtual void QHasCurrents();
    virtual void GetObstacle();
    virtual void QIsLODLandObject();
    virtual void GetOnLocalMap();
    virtual void GetMustUpdate();
    virtual void SetOnLocalMap();
    virtual void GetIgnoredBySandbox();
    virtual void SetDelete();
    virtual void SetAltered();
    virtual void SaveObjectBound();
    virtual void LoadObjectBound();
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform();
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void V050();
    virtual void V051();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual void GetFormEditorID();
    virtual void SetFormEditorID();
    virtual void IsParentForm();
    virtual void IsParentFormTree();
    virtual void IsFormTypeChild();
    virtual void LoopingActivate();
    virtual void Activate();
    virtual void SetFormID();
    virtual void GetObjectTypeName();
    virtual void QAvailableInGame();
    virtual void GetObjectTemplate();
    virtual void GetPreviewTransform();
    virtual void GetSoundTagComponent();
    virtual void GetFilledSlots();
    virtual void GetFilledSlotsImpl();
    virtual void GetDesirability();
    virtual void IsBoundAnimObject();
    virtual void GetWaterType();
    virtual void IsAutoCalc();
    virtual void SetAutoCalc();
    virtual void V078();
    virtual void UnClone3D();
    virtual void IsMarker();
    virtual void IsOcclusionMarker();
    virtual void V082();
    virtual void IncRef();
    virtual void DecRef();
    virtual void LoadGraphics();
    virtual void CreateInstanceData();
    virtual void GetBaseInstanceData();
    virtual void GetAttachedMarkersVisible();
    virtual void SetAttachedMarkersVisible();
    virtual void QSupportsCountPerInstance();
    virtual void SetObjectVoiceType();
    virtual void GetObjectVoiceType();
    virtual void GetSoundForTag();
    virtual void V094();
    virtual void V095();
    virtual void GetActivateText();
    virtual void CalculateDoFavor();
    virtual void HandleRemoveItemFromContainer();
    virtual void OnRemove3D();
    virtual void OnCheckModels();
    virtual void OnCopyReference();
    virtual void OnFinishScale();
    virtual MagicSystem::SpellType GetSpellType() const;
};

// src: PC_PDB_2019 (class name).  Reasoned fields: the spell, and the inactive flag.
class ActiveEffect {
public:
    bool IsInactive() const { return ((uiFlags >> 18) & 1) != 0; }

    uint8_t unk00[0x48];
    MagicItem* pSpell;
    uint8_t unk50[0x84 - 0x50];
    unsigned int uiFlags;
};

// src: PC_PDB_2019 (class and field names)
class IsSpellTypeTargetFunctor {
public:
    BSContainer::ForEachResult operator()(BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount>& arspEffect)
    {
        bFound = arspEffect && arspEffect->pSpell && arspEffect->pSpell->GetSpellType() == eSpellType &&
                 !arspEffect->IsInactive();
        return bFound ? BSContainer::Stop : BSContainer::Continue;
    }

    MagicSystem::SpellType eSpellType;
    bool bFound;
};

// src: PC_PDB_2019 0x140c71230
template <class T, class Allocator>
template <class F>
BSContainer::ForEachResult BSTArray<T, Allocator>::ForEach(F& functor)
{
    auto current = begin();
    const auto last = end();
    BSContainer::ForEachResult result = BSContainer::Continue;
    for (; current != last; ++current) {
        result = functor(*current);
        if (result != BSContainer::Continue) {
            break;
        }
    }
    return result;
}

template BSContainer::ForEachResult BSTArray<BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::ForEach(IsSpellTypeTargetFunctor&);
}   // namespace ns_BSTArray_ForEach_IsSpellTypeTargetFunctor

// @f4 0x140c712e0  game/magic/MagicTarget.h:62
namespace ns_ActiveEffectList_ForEach_IsSpellTypeTargetFunctor {
class TESObjectREFR;

void BSTArray_ForEach_IsSpellTypeTargetFunctor(TESObjectREFR* refr);

class TESObjectREFR {
public:
    void ActiveEffectList_ForEach_IsSpellTypeTargetFunctor();

    uint8_t pad0[0x18];
    uint8_t unk18;
};

void TESObjectREFR::ActiveEffectList_ForEach_IsSpellTypeTargetFunctor()
{
    unk18++;
    BSTArray_ForEach_IsSpellTypeTargetFunctor(this);
    unk18--;
}
}   // namespace ns_ActiveEffectList_ForEach_IsSpellTypeTargetFunctor

// @f4 0x140c71300  bscore/BSTArray.h:676
namespace ns_BSTArray_ForEach_KeywordDispelFunctor {
namespace BSContainer {
    enum ForEachResult {
        Stop,
        Continue
    };
}


// src: PC_PDB_2019 (class and member names)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data)); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data) + size); }

    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// src: PC_PDB_2019 (class names)
struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager>
class BSTSmartPointer {
public:
    T* get() const { return pPtr; }
    T* operator->() const { return pPtr; }
    operator bool() const { return pPtr != nullptr; }

    T* pPtr;
};

// src: PC_PDB_2019 (class and member names)
class BGSKeywordForm {
public:
    virtual ~BGSKeywordForm();
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apData) const;
};

// src: PC_PDB_2019 (class name).  Reasoned layout: the keyword form follows the form data.
class EffectSettingBase {
public:
    virtual ~EffectSettingBase();

    uint8_t unk08[0x48 - 0x08];
};

class EffectSetting : public EffectSettingBase, public BGSKeywordForm {};

// src: PC_PDB_2019 (class and member names).  Reasoned field: the item that cast the effect.
class MagicItem;
class ActiveEffect {
public:
    EffectSetting* QEffectSetting() const;
    void Dispel(bool abForce);

    uint8_t unk00[0x48];
    MagicItem* pSource;
};

// Dispels every other effect whose base effect has the current keyword.  src: PC_PDB_2019 (class and field names)
class KeywordDispelFunctor {
public:
    BSContainer::ForEachResult operator()(BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount>& arspEffect)
    {
        if (arspEffect && arspEffect->pSource != spThisEffect->pSource && arspEffect->QEffectSetting() &&
            arspEffect->QEffectSetting()->HasKeyword(pCurrentKeyword, nullptr)) {
            arspEffect->Dispel(true);
        }
        return BSContainer::Continue;
    }

    BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount> spThisEffect;
    BGSKeyword* pCurrentKeyword;
};

// src: PC_PDB_2019 0x140c71300
template <class T, class Allocator>
template <class F>
BSContainer::ForEachResult BSTArray<T, Allocator>::ForEach(F& functor)
{
    auto current = begin();
    const auto last = end();
    BSContainer::ForEachResult result = BSContainer::Continue;
    for (; current != last; ++current) {
        result = functor(*current);
        if (result != BSContainer::Continue) {
            break;
        }
    }
    return result;
}

template BSContainer::ForEachResult BSTArray<BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::ForEach(KeywordDispelFunctor&);
}   // namespace ns_BSTArray_ForEach_KeywordDispelFunctor

// @f4 0x140c713a0  game/magic/MagicTarget.h:62
namespace ns_ActiveEffectList_ForEach_KeywordDispelFunctor {
class TESObjectREFR;

void BSTArray_ForEach_KeywordDispelFunctor(TESObjectREFR* refr);

class TESObjectREFR {
public:
    void ActiveEffectList_ForEach_KeywordDispelFunctor();

    uint8_t pad0[0x18];
    uint8_t unk18;
};

void TESObjectREFR::ActiveEffectList_ForEach_KeywordDispelFunctor()
{
    unk18++;
    BSTArray_ForEach_KeywordDispelFunctor(this);
    unk18--;
}
}   // namespace ns_ActiveEffectList_ForEach_KeywordDispelFunctor

// @f4 0x140c713c0  bscore/BSTArray.h:676
namespace ns_BSTArray_ForEach_SpellEffectGatherFunctor {
struct ScanEntry
{
    uint8_t unk00[0x48];
    void* owner;         // 48
    uint8_t unk50[0x36];
    uint8_t flags;       // 86
};

struct SpellEffectGatherFunctor
{
    uint8_t unk00[0x18];
    void* owner;  // 18

    void BSTArray_Add_ActiveEffect(ScanEntry** entry);
};

struct ScanEntryArray : BSTArrayHeapAllocator, BSTArrayBase
{
    ScanEntry** begin()
    {
        ScanEntry** first = 0;
        if (size)
            first = static_cast<ScanEntry**>(data);
        return first;
    }
    ScanEntry** end()
    {
        ScanEntry** last = 0;
        if (size)
            last = static_cast<ScanEntry**>(data) + size;
        return last;
    }
};

// Hands every entry owned by the context's owner and not yet flagged to the context.
int BSTArray_ForEach_SpellEffectGatherFunctor(ScanEntryArray* entries, SpellEffectGatherFunctor* functor)
{
    for (ScanEntry*& entry : *entries)
    {
        if (entry && entry->owner == functor->owner && !(entry->flags & 1))
            functor->BSTArray_Add_ActiveEffect(&entry);
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSTArray_ForEach_SpellEffectGatherFunctor

// @f4 0x140c71440  game/magic/MagicTarget.h:62
namespace ns_ActiveEffectList_ForEach_StartSpellHelpers_SpellEffectGatherFunctor {
class TESObjectREFR;

void BSTArray_ForEach_SpellEffectGatherFunctor(TESObjectREFR* refr);

class TESObjectREFR {
public:
    void ActiveEffectList_ForEach_StartSpellHelpers_SpellEffectGatherFunctor();

    uint8_t pad0[0x18];
    uint8_t unk18;
};

void TESObjectREFR::ActiveEffectList_ForEach_StartSpellHelpers_SpellEffectGatherFunctor()
{
    unk18++;
    BSTArray_ForEach_SpellEffectGatherFunctor(this);
    unk18--;
}
}   // namespace ns_ActiveEffectList_ForEach_StartSpellHelpers_SpellEffectGatherFunctor

// @f4 0x140c71460  game/magic/MagicTarget.h:258
namespace ns_MagicTarget_ForEachActiveEffect_MagicTarget_DispelFromBoundObject {
// A node with a nesting counter at +0x18.  src: reasoned name
struct Node {
    char unknown000[0x18];
    uint8_t busy;
};

struct Arg;
// Hands out its current node.  src: reasoned name
struct MagicTarget {
    virtual void Unknown00();
    virtual void AddTarget();
    virtual void GetTargetStatsObject();
    virtual void MagicTargetIsActor();
    virtual void IsInvulnerable();
    virtual void InvalidateCommandedActorEffect();
    virtual void CanAddActiveEffect();
    virtual Node* Get() = 0;  // vtable +0x38
    void ForEachActiveEffect(Arg* arg);
};

void BSTArray_ForEach_MagicTarget(Node* node, Arg* arg);

// Visits the current node with its busy counter raised.
void MagicTarget::ForEachActiveEffect(Arg* arFunc)
{
    if (Node* node = Get()) {
        ++node->busy;
        BSTArray_ForEach_MagicTarget(node, arFunc);
        --node->busy;
    }
}
}   // namespace ns_MagicTarget_ForEachActiveEffect_MagicTarget_DispelFromBoundObject

// @f4 0x140c714a0  game/magic/MagicTarget.h:258
namespace ns_MagicTarget_ForEachActiveEffect_HasSameUsageEffect {
// A node with a nesting counter at +0x18.  src: reasoned name
struct Node {
    char unknown000[0x18];
    uint8_t busy;
};

struct Arg;
// Hands out its current node.  src: reasoned name
struct MagicTarget {
    virtual void Unknown00();
    virtual void AddTarget();
    virtual void GetTargetStatsObject();
    virtual void MagicTargetIsActor();
    virtual void IsInvulnerable();
    virtual void InvalidateCommandedActorEffect();
    virtual void CanAddActiveEffect();
    virtual Node* Get() = 0;  // vtable +0x38
    void ForEachActiveEffect(Arg* arg);
};

void BSTArray_ForEach_HasSameUsageEffect(Node* node, Arg* arg);

// Visits the current node with its busy counter raised.
void MagicTarget::ForEachActiveEffect(Arg* arFunc)
{
    if (Node* node = Get()) {
        ++node->busy;
        BSTArray_ForEach_HasSameUsageEffect(node, arFunc);
        --node->busy;
    }
}
}   // namespace ns_MagicTarget_ForEachActiveEffect_HasSameUsageEffect

// @f4 0x140c714e0  game/magic/MagicTarget.h:258
namespace ns_MagicTarget_ForEachActiveEffect_ResetElapsedTimeMatchingEffects {
// A node with a nesting counter at +0x18.  src: reasoned name
struct Node {
    char unknown000[0x18];
    uint8_t busy;
};

struct Arg;
// Hands out its current node.  src: reasoned name
struct MagicTarget {
    virtual void Unknown00();
    virtual void AddTarget();
    virtual void GetTargetStatsObject();
    virtual void MagicTargetIsActor();
    virtual void IsInvulnerable();
    virtual void InvalidateCommandedActorEffect();
    virtual void CanAddActiveEffect();
    virtual Node* Get() = 0;  // vtable +0x38
    void ForEachActiveEffect(Arg* arg);
};

void BSTArray_ForEach_ResetElapsedTimeMatchingEffects(Node* node, Arg* arg);

// Visits the current node with its busy counter raised.
void MagicTarget::ForEachActiveEffect(Arg* arFunc)
{
    if (Node* node = Get()) {
        ++node->busy;
        BSTArray_ForEach_ResetElapsedTimeMatchingEffects(node, arFunc);
        --node->busy;
    }
}
}   // namespace ns_MagicTarget_ForEachActiveEffect_ResetElapsedTimeMatchingEffects

// @f4 0x140c71520  game/magic/MagicTarget.h:260
namespace ns_MagicTarget_ForEachActiveEffect_lambda_0269be6f {
// A node with a nesting counter at +0x18.  src: reasoned name
struct Node {
    char unknown000[0x18];
    uint8_t busy;
};

struct Arg;
// Hands out its current node.  src: reasoned name
struct MagicTarget {
    virtual void Unknown00();
    virtual void AddTarget();
    virtual void GetTargetStatsObject();
    virtual void MagicTargetIsActor();
    virtual void IsInvulnerable();
    virtual void InvalidateCommandedActorEffect();
    virtual void CanAddActiveEffect();
    virtual Node* Get() = 0;  // vtable +0x38
    void ForEachActiveEffect(Arg* arg);
};

void BSTArray_ForEach_lambda_0269be6f(Node* node, Arg* arg);

// Visits the current node with its busy counter raised.
void MagicTarget::ForEachActiveEffect(Arg* arFunc)
{
    if (Node* node = Get()) {
        ++node->busy;
        BSTArray_ForEach_lambda_0269be6f(node, arFunc);
        --node->busy;
    }
}
}   // namespace ns_MagicTarget_ForEachActiveEffect_lambda_0269be6f

// @f4 0x140c71560  game/magic/MagicTarget.h:260
namespace ns_MagicTarget_ForEachActiveEffect_lambda_02bc31ec {
// A node with a nesting counter at +0x18.  src: reasoned name
struct Node {
    char unknown000[0x18];
    uint8_t busy;
};

struct Arg;
// Hands out its current node.  src: reasoned name
struct MagicTarget {
    virtual void Unknown00();
    virtual void AddTarget();
    virtual void GetTargetStatsObject();
    virtual void MagicTargetIsActor();
    virtual void IsInvulnerable();
    virtual void InvalidateCommandedActorEffect();
    virtual void CanAddActiveEffect();
    virtual Node* Get() = 0;  // vtable +0x38
    void ForEachActiveEffect(Arg* arg);
};

void BSTArray_ForEach_lambda_02bc31ec(Node* node, Arg* arg);

// Visits the current node with its busy counter raised.
void MagicTarget::ForEachActiveEffect(Arg* arFunc)
{
    if (Node* node = Get()) {
        ++node->busy;
        BSTArray_ForEach_lambda_02bc31ec(node, arFunc);
        --node->busy;
    }
}
}   // namespace ns_MagicTarget_ForEachActiveEffect_lambda_02bc31ec

// @f4 0x140c715a0  game/magic/MagicTarget.h:260
namespace ns_MagicTarget_ForEachActiveEffect_lambda_05ee6a9e {
// A node with a nesting counter at +0x18.  src: reasoned name
struct Node {
    char unknown000[0x18];
    uint8_t busy;
};

struct Arg;
// Hands out its current node.  src: reasoned name
struct MagicTarget {
    virtual void Unknown00();
    virtual void AddTarget();
    virtual void GetTargetStatsObject();
    virtual void MagicTargetIsActor();
    virtual void IsInvulnerable();
    virtual void InvalidateCommandedActorEffect();
    virtual void CanAddActiveEffect();
    virtual Node* Get() = 0;  // vtable +0x38
    void ForEachActiveEffect(Arg* arg);
};

void BSTArray_ForEach_lambda_05ee6a9e(Node* node, Arg* arg);

// Visits the current node with its busy counter raised.
void MagicTarget::ForEachActiveEffect(Arg* arFunc)
{
    if (Node* node = Get()) {
        ++node->busy;
        BSTArray_ForEach_lambda_05ee6a9e(node, arFunc);
        --node->busy;
    }
}
}   // namespace ns_MagicTarget_ForEachActiveEffect_lambda_05ee6a9e

// @f4 0x140c715e0  game/magic/MagicTarget.h:260
namespace ns_MagicTarget_ForEachActiveEffect_lambda_1b8a4bc1 {
// A node with a nesting counter at +0x18.  src: reasoned name
struct Node {
    char unknown000[0x18];
    uint8_t busy;
};

struct Arg;
// Hands out its current node.  src: reasoned name
struct MagicTarget {
    virtual void Unknown00();
    virtual void AddTarget();
    virtual void GetTargetStatsObject();
    virtual void MagicTargetIsActor();
    virtual void IsInvulnerable();
    virtual void InvalidateCommandedActorEffect();
    virtual void CanAddActiveEffect();
    virtual Node* Get() = 0;  // vtable +0x38
    void ForEachActiveEffect(Arg* arg);
};

void BSTArray_ForEach_lambda_1b8a4bc1(Node* node, Arg* arg);

// Visits the current node with its busy counter raised.
void MagicTarget::ForEachActiveEffect(Arg* arFunc)
{
    if (Node* node = Get()) {
        ++node->busy;
        BSTArray_ForEach_lambda_1b8a4bc1(node, arFunc);
        --node->busy;
    }
}
}   // namespace ns_MagicTarget_ForEachActiveEffect_lambda_1b8a4bc1

// @f4 0x140c71620  game/magic/MagicTarget.h:260
namespace ns_MagicTarget_ForEachActiveEffect_lambda_31314e80 {
// A node with a nesting counter at +0x18.  src: reasoned name
struct Node {
    char unknown000[0x18];
    uint8_t busy;
};

struct Arg;
// Hands out its current node.  src: reasoned name
struct MagicTarget {
    virtual void Unknown00();
    virtual void AddTarget();
    virtual void GetTargetStatsObject();
    virtual void MagicTargetIsActor();
    virtual void IsInvulnerable();
    virtual void InvalidateCommandedActorEffect();
    virtual void CanAddActiveEffect();
    virtual Node* Get() = 0;  // vtable +0x38
    void ForEachActiveEffect(Arg* arg);
};

void BSTArray_ForEach_lambda_31314e80(Node* node, Arg* arg);

// Visits the current node with its busy counter raised.
void MagicTarget::ForEachActiveEffect(Arg* arFunc)
{
    if (Node* node = Get()) {
        ++node->busy;
        BSTArray_ForEach_lambda_31314e80(node, arFunc);
        --node->busy;
    }
}
}   // namespace ns_MagicTarget_ForEachActiveEffect_lambda_31314e80

// @f4 0x140c71660  game/magic/MagicTarget.h:260
namespace ns_MagicTarget_ForEachActiveEffect_lambda_3cfa351a {
// A node with a nesting counter at +0x18.  src: reasoned name
struct Node {
    char unknown000[0x18];
    uint8_t busy;
};

struct Arg;
// Hands out its current node.  src: reasoned name
struct MagicTarget {
    virtual void Unknown00();
    virtual void AddTarget();
    virtual void GetTargetStatsObject();
    virtual void MagicTargetIsActor();
    virtual void IsInvulnerable();
    virtual void InvalidateCommandedActorEffect();
    virtual void CanAddActiveEffect();
    virtual Node* Get() = 0;  // vtable +0x38
    void ForEachActiveEffect(Arg* arg);
};

void BSTArray_ForEach_lambda_3cfa351a(Node* node, Arg* arg);

// Visits the current node with its busy counter raised.
void MagicTarget::ForEachActiveEffect(Arg* arFunc)
{
    if (Node* node = Get()) {
        ++node->busy;
        BSTArray_ForEach_lambda_3cfa351a(node, arFunc);
        --node->busy;
    }
}
}   // namespace ns_MagicTarget_ForEachActiveEffect_lambda_3cfa351a

// @f4 0x140c716a0  game/magic/MagicTarget.h:260
namespace ns_MagicTarget_ForEachActiveEffect_lambda_4204faf8 {
// A node with a nesting counter at +0x18.  src: reasoned name
struct Node {
    char unknown000[0x18];
    uint8_t busy;
};

struct Arg;
// Hands out its current node.  src: reasoned name
struct MagicTarget {
    virtual void Unknown00();
    virtual void AddTarget();
    virtual void GetTargetStatsObject();
    virtual void MagicTargetIsActor();
    virtual void IsInvulnerable();
    virtual void InvalidateCommandedActorEffect();
    virtual void CanAddActiveEffect();
    virtual Node* Get() = 0;  // vtable +0x38
    void ForEachActiveEffect(Arg* arg);
};

void BSTArray_ForEach_lambda_4204faf8(Node* node, Arg* arg);

// Visits the current node with its busy counter raised.
void MagicTarget::ForEachActiveEffect(Arg* arFunc)
{
    if (Node* node = Get()) {
        ++node->busy;
        BSTArray_ForEach_lambda_4204faf8(node, arFunc);
        --node->busy;
    }
}
}   // namespace ns_MagicTarget_ForEachActiveEffect_lambda_4204faf8

// @f4 0x140c716e0  game/magic/MagicTarget.h:260
namespace ns_MagicTarget_ForEachActiveEffect_lambda_46f3ff28 {
struct Target
{
    char pad00[0x18];
    uint8_t depth;              // 0x18
};

class MagicTarget
{
public:
    virtual void Unknown00();
    virtual void AddTarget();
    virtual void GetTargetStatsObject();
    virtual void MagicTargetIsActor();
    virtual void IsInvulnerable();
    virtual void InvalidateCommandedActorEffect();
    virtual void CanAddActiveEffect();
    virtual Target* GetTarget();   // 0x38
public:
    void ForEachActiveEffect(void* argument);
};

void BSTArray_ForEach_lambda_46f3ff28(Target* target, void* argument);

// Runs BSTArray_ForEach_lambda_46f3ff28 on the source's target with its nesting depth raised for the duration of the call.
void MagicTarget::ForEachActiveEffect(void* arFunc)
{
    Target* target = GetTarget();
    if (target)
    {
        ++target->depth;
        BSTArray_ForEach_lambda_46f3ff28(target, arFunc);
        --target->depth;
    }
}
}   // namespace ns_MagicTarget_ForEachActiveEffect_lambda_46f3ff28

// @f4 0x140c71720  game/magic/MagicTarget.h:260
namespace ns_MagicTarget_ForEachActiveEffect_lambda_52cab948 {
// The object returned by the virtual lookup: a pointer-bearing record with a
// one-byte use count at offset 0x18.  src: disassembly / vtable layout
struct GuardRecord {
    void* entries;
    void* end;
    void* storage;
    uint8_t useCount;   // +0x18
};

void BSTArray_ForEach_lambda_52cab948(GuardRecord* record, void* arg);

// An interface whose 8th virtual method (slot at vtable +0x38) performs the
// lookup.  src: vtable slot from the indirect call
struct MagicTarget {
    virtual void* slot0() = 0;
    virtual void* AddTarget() = 0;
    virtual void* GetTargetStatsObject() = 0;
    virtual void* MagicTargetIsActor() = 0;
    virtual void* IsInvulnerable() = 0;
    virtual void* InvalidateCommandedActorEffect() = 0;
    virtual void* CanAddActiveEffect() = 0;
    virtual GuardRecord* findRecord(void* arg) = 0;  // +0x38
    void ForEachActiveEffect(void* arg);
};

void MagicTarget::ForEachActiveEffect(void* arFunc)
{
    GuardRecord* record = findRecord(arFunc);
    if (record) {
        ++record->useCount;
        BSTArray_ForEach_lambda_52cab948(record, arFunc);
        --record->useCount;
    }
}
}   // namespace ns_MagicTarget_ForEachActiveEffect_lambda_52cab948

// @f4 0x140c71760  game/magic/MagicTarget.h:260
namespace ns_MagicTarget_ForEachActiveEffect_lambda_592734d0 {
// A node with a nesting counter at +0x18.  src: reasoned name
struct Node {
    char unknown000[0x18];
    uint8_t busy;
};

struct Arg;
// Hands out its current node.  src: reasoned name
struct MagicTarget {
    virtual void Unknown00();
    virtual void AddTarget();
    virtual void GetTargetStatsObject();
    virtual void MagicTargetIsActor();
    virtual void IsInvulnerable();
    virtual void InvalidateCommandedActorEffect();
    virtual void CanAddActiveEffect();
    virtual Node* Get() = 0;  // vtable +0x38
    void ForEachActiveEffect(Arg* arg);
};

void BSTArray_ForEach_lambda_592734d0(Node* node, Arg* arg);

// Visits the current node with its busy counter raised.
void MagicTarget::ForEachActiveEffect(Arg* arFunc)
{
    if (Node* node = Get()) {
        ++node->busy;
        BSTArray_ForEach_lambda_592734d0(node, arFunc);
        --node->busy;
    }
}
}   // namespace ns_MagicTarget_ForEachActiveEffect_lambda_592734d0

// @f4 0x140c717a0  game/magic/MagicTarget.h:260
namespace ns_MagicTarget_ForEachActiveEffect_lambda_603a3462 {
// The object a query returns: a byte-nesting counter at +0x18.
// src: reasoned name (call site; byte at +0x18)
struct ScriptTarget {
    uint8_t pad00[0x18];  // 0x00
    uint8_t nesting;      // 0x18
};

// The querying object's vtable; the query entry is at +0x38.
// src: reasoned name (call site)
struct ScriptQueryVtbl {
    uint8_t pad00[0x38];                                              // 0x00
    ScriptTarget* (__fastcall* query)(void* self, void* argument);     // 0x38
};

struct ScriptQuery {
    ScriptQueryVtbl* vtbl;  // 0x00
};

extern "C" void BSTArray_ForEach_lambda_603a3462(ScriptTarget* target, void* argument);

// Runs the query and, when it returns a target, brackets the follow-up call
// with the target's nesting counter.  src: reasoned name (call site; see
// BSTArray_ForEach_lambda_603a3462)
void ScriptQuery_Invoke(ScriptQuery* self, void* arFunc)
{
    ScriptTarget* target = self->vtbl->query(self, arFunc);
    if (target) {
        ++target->nesting;
        BSTArray_ForEach_lambda_603a3462(target, arFunc);
        --target->nesting;
    }
}
}   // namespace ns_MagicTarget_ForEachActiveEffect_lambda_603a3462

// @f4 0x140c717e0  game/magic/MagicTarget.h:260
namespace ns_MagicTarget_ForEachActiveEffect_lambda_777eb10d {
// A node with a nesting counter at +0x18.  src: reasoned name
struct Node {
    char unknown000[0x18];
    uint8_t busy;
};

struct Arg;
// Hands out its current node.  src: reasoned name
struct MagicTarget {
    virtual void Unknown00();
    virtual void AddTarget();
    virtual void GetTargetStatsObject();
    virtual void MagicTargetIsActor();
    virtual void IsInvulnerable();
    virtual void InvalidateCommandedActorEffect();
    virtual void CanAddActiveEffect();
    virtual Node* Get() = 0;  // vtable +0x38
    void ForEachActiveEffect(Arg* arg);
};

void BSTArray_ForEach_lambda_777eb10d(Node* node, Arg* arg);

// Visits the current node with its busy counter raised.
void MagicTarget::ForEachActiveEffect(Arg* arFunc)
{
    if (Node* node = Get()) {
        ++node->busy;
        BSTArray_ForEach_lambda_777eb10d(node, arFunc);
        --node->busy;
    }
}
}   // namespace ns_MagicTarget_ForEachActiveEffect_lambda_777eb10d

// @f4 0x140c71820  game/magic/MagicTarget.h:260
namespace ns_MagicTarget_ForEachActiveEffect_lambda_7d23c849 {
// One entry in a notification list. The class interface is only known up to the
// slot that this unit calls.
class ActiveEffect {
public:
    virtual void Entry00();
    virtual void Entry01();
    virtual void Entry02();
    virtual void Entry03();
    virtual void Entry04();
    virtual void Entry05();
    virtual void Entry06();
    virtual void Apply(float value, bool visible);
};

// The list that owns the entries, together with its reentrancy counter.
struct EntryList {
    ActiveEffect** data;
    uint32_t capacity;
    uint32_t unused0C;
    uint32_t size;
    uint32_t unused14;
    uint8_t updating;

    ActiveEffect** begin() { return size == 0 ? 0 : data; }
    ActiveEffect** end() { return size == 0 ? 0 : data + size; }
};

// The object that hands out the list through a virtual accessor.
class MagicTarget {
public:
    virtual void Entry00();
    virtual void Entry01();
    virtual void Entry02();
    virtual void Entry03();
    virtual void Entry04();
    virtual void Entry05();
    virtual void Entry06();
    virtual EntryList* List();
public:
    void ForEachActiveEffect();
};

// Applies a zero value, visible, to every entry of the provider's list while marking the list as updating.
void MagicTarget::ForEachActiveEffect()
{
    EntryList* list = List();
    if (!list)
        return;

    ++list->updating;

    ActiveEffect** it = list->begin();
    ActiveEffect** last = list->end();
    for (; it != last; ++it)
    {
        ActiveEffect* entry = *it;
        if (entry)
            entry->Apply(0.0f, true);
    }

    --list->updating;
}
}   // namespace ns_MagicTarget_ForEachActiveEffect_lambda_7d23c849

// @f4 0x140c71890  game/magic/MagicTarget.h:260
namespace ns_MagicTarget_ForEachActiveEffect_lambda_871b7014 {
// A node with a nesting counter at +0x18.  src: reasoned name
struct Node {
    char unknown000[0x18];
    uint8_t busy;
};

struct Arg;
// Hands out its current node.  src: reasoned name
struct MagicTarget {
    virtual void Unknown00();
    virtual void AddTarget();
    virtual void GetTargetStatsObject();
    virtual void MagicTargetIsActor();
    virtual void IsInvulnerable();
    virtual void InvalidateCommandedActorEffect();
    virtual void CanAddActiveEffect();
    virtual Node* Get() = 0;  // vtable +0x38
    void ForEachActiveEffect(Arg* arg);
};

void BSTArray_ForEach_lambda_871b7014(Node* node, Arg* arg);

// Visits the current node with its busy counter raised.
void MagicTarget::ForEachActiveEffect(Arg* arFunc)
{
    if (Node* node = Get()) {
        ++node->busy;
        BSTArray_ForEach_lambda_871b7014(node, arFunc);
        --node->busy;
    }
}
}   // namespace ns_MagicTarget_ForEachActiveEffect_lambda_871b7014

// @f4 0x140c718d0  game/magic/MagicTarget.h:260
namespace ns_MagicTarget_ForEachActiveEffect_lambda_88b924a5 {
struct ResolvedTarget;

struct MagicTarget
{
    virtual void Slot00();
    virtual void AddTarget();
    virtual void GetTargetStatsObject();
    virtual void MagicTargetIsActor();
    virtual void IsInvulnerable();
    virtual void InvalidateCommandedActorEffect();
    virtual void CanAddActiveEffect();
    virtual ResolvedTarget* GetTarget();
    void ForEachActiveEffect(void* arg);
};

void ActiveEffectList_ForEach_lambda_88b924a5(ResolvedTarget* target, void* arg);

// Forwards the argument to the source's target, if it has one.
void MagicTarget::ForEachActiveEffect(void* arFunc)
{
    ResolvedTarget* target = GetTarget();
    if (target)
        ActiveEffectList_ForEach_lambda_88b924a5(target, arFunc);
}
}   // namespace ns_MagicTarget_ForEachActiveEffect_lambda_88b924a5

// @f4 0x140c71900  game/magic/MagicTarget.h:260
namespace ns_MagicTarget_ForEachActiveEffect_lambda_aeb720c5 {
// A node with a nesting counter at +0x18.  src: reasoned name
struct Node {
    char unknown000[0x18];
    uint8_t busy;
};

struct Arg;
// Hands out its current node.  src: reasoned name
struct MagicTarget {
    virtual void Unknown00();
    virtual void AddTarget();
    virtual void GetTargetStatsObject();
    virtual void MagicTargetIsActor();
    virtual void IsInvulnerable();
    virtual void InvalidateCommandedActorEffect();
    virtual void CanAddActiveEffect();
    virtual Node* Get() = 0;  // vtable +0x38
    void ForEachActiveEffect(Arg* arg);
};

void BSTArray_ForEach_lambda_aeb720c5(Node* node, Arg* arg);

// Visits the current node with its busy counter raised.
void MagicTarget::ForEachActiveEffect(Arg* arFunc)
{
    if (Node* node = Get()) {
        ++node->busy;
        BSTArray_ForEach_lambda_aeb720c5(node, arFunc);
        --node->busy;
    }
}
}   // namespace ns_MagicTarget_ForEachActiveEffect_lambda_aeb720c5

// @f4 0x140c71940  game/magic/MagicTarget.h:260
namespace ns_MagicTarget_ForEachActiveEffect_lambda_b6c43b3c {
// A node with a nesting counter at +0x18.  src: reasoned name
struct Node {
    char unknown000[0x18];
    uint8_t busy;
};

struct Arg;
// Hands out its current node.  src: reasoned name
struct MagicTarget {
    virtual void Unknown00();
    virtual void AddTarget();
    virtual void GetTargetStatsObject();
    virtual void MagicTargetIsActor();
    virtual void IsInvulnerable();
    virtual void InvalidateCommandedActorEffect();
    virtual void CanAddActiveEffect();
    virtual Node* Get() = 0;  // vtable +0x38
    void ForEachActiveEffect(Arg* arg);
};

void BSTArray_ForEach_lambda_b6c43b3c(Node* node, Arg* arg);

// Visits the current node with its busy counter raised.
void MagicTarget::ForEachActiveEffect(Arg* arFunc)
{
    if (Node* node = Get()) {
        ++node->busy;
        BSTArray_ForEach_lambda_b6c43b3c(node, arFunc);
        --node->busy;
    }
}
}   // namespace ns_MagicTarget_ForEachActiveEffect_lambda_b6c43b3c

// @f4 0x140c71980  game/magic/MagicTarget.h:260
namespace ns_MagicTarget_ForEachActiveEffect_lambda_b810f9f5 {
// A node with a nesting counter at +0x18.  src: reasoned name
struct Node {
    char unknown000[0x18];
    uint8_t busy;
};

struct Arg;
// Hands out its current node.  src: reasoned name
struct MagicTarget {
    virtual void Unknown00();
    virtual void AddTarget();
    virtual void GetTargetStatsObject();
    virtual void MagicTargetIsActor();
    virtual void IsInvulnerable();
    virtual void InvalidateCommandedActorEffect();
    virtual void CanAddActiveEffect();
    virtual Node* Get() = 0;  // vtable +0x38
    void ForEachActiveEffect(Arg* arg);
};

void BSTArray_ForEach_lambda_b810f9f5(Node* node, Arg* arg);

// Visits the current node with its busy counter raised.
void MagicTarget::ForEachActiveEffect(Arg* arFunc)
{
    if (Node* node = Get()) {
        ++node->busy;
        BSTArray_ForEach_lambda_b810f9f5(node, arFunc);
        --node->busy;
    }
}
}   // namespace ns_MagicTarget_ForEachActiveEffect_lambda_b810f9f5

// @f4 0x140c719c0  game/magic/MagicTarget.h:260
namespace ns_MagicTarget_ForEachActiveEffect_lambda_cadb6cdd {
// A node with a nesting counter at +0x18.  src: reasoned name
struct Node {
    char unknown000[0x18];
    uint8_t busy;
};

struct Arg;
// Hands out its current node.  src: reasoned name
struct MagicTarget {
    virtual void Unknown00();
    virtual void AddTarget();
    virtual void GetTargetStatsObject();
    virtual void MagicTargetIsActor();
    virtual void IsInvulnerable();
    virtual void InvalidateCommandedActorEffect();
    virtual void CanAddActiveEffect();
    virtual Node* Get() = 0;  // vtable +0x38
    void ForEachActiveEffect(Arg* arg);
};

void BSTArray_ForEach_lambda_cadb6cdd(Node* node, Arg* arg);

// Visits the current node with its busy counter raised.
void MagicTarget::ForEachActiveEffect(Arg* arFunc)
{
    if (Node* node = Get()) {
        ++node->busy;
        BSTArray_ForEach_lambda_cadb6cdd(node, arFunc);
        --node->busy;
    }
}
}   // namespace ns_MagicTarget_ForEachActiveEffect_lambda_cadb6cdd

// @f4 0x140c71a00  game/magic/MagicTarget.h:260
namespace ns_MagicTarget_ForEachActiveEffect_lambda_d76a7a8e {
// A node with a nesting counter at +0x18.  src: reasoned name
struct Node {
    char unknown000[0x18];
    uint8_t busy;
};

struct Arg;
// Hands out its current node.  src: reasoned name
struct MagicTarget {
    virtual void Unknown00();
    virtual void AddTarget();
    virtual void GetTargetStatsObject();
    virtual void MagicTargetIsActor();
    virtual void IsInvulnerable();
    virtual void InvalidateCommandedActorEffect();
    virtual void CanAddActiveEffect();
    virtual Node* Get() = 0;  // vtable +0x38
    void ForEachActiveEffect(Arg* arg);
};

void BSTArray_ForEach_lambda_d76a7a8e(Node* node, Arg* arg);

// Visits the current node with its busy counter raised.
void MagicTarget::ForEachActiveEffect(Arg* arFunc)
{
    if (Node* node = Get()) {
        ++node->busy;
        BSTArray_ForEach_lambda_d76a7a8e(node, arFunc);
        --node->busy;
    }
}
}   // namespace ns_MagicTarget_ForEachActiveEffect_lambda_d76a7a8e

// @f4 0x140c71a40  game/magic/MagicTarget.h:260
namespace ns_MagicTarget_ForEachActiveEffect_lambda_eaaee81e {
// A node with a nesting counter at +0x18.  src: reasoned name
struct Node {
    char unknown000[0x18];
    uint8_t busy;
};

struct Arg;
// Hands out its current node.  src: reasoned name
struct MagicTarget {
    virtual void Unknown00();
    virtual void AddTarget();
    virtual void GetTargetStatsObject();
    virtual void MagicTargetIsActor();
    virtual void IsInvulnerable();
    virtual void InvalidateCommandedActorEffect();
    virtual void CanAddActiveEffect();
    virtual Node* Get() = 0;  // vtable +0x38
    void ForEachActiveEffect(Arg* arg);
};

void BSTArray_ForEach_lambda_eaaee81e(Node* node, Arg* arg);

// Visits the current node with its busy counter raised.
void MagicTarget::ForEachActiveEffect(Arg* arFunc)
{
    if (Node* node = Get()) {
        ++node->busy;
        BSTArray_ForEach_lambda_eaaee81e(node, arFunc);
        --node->busy;
    }
}
}   // namespace ns_MagicTarget_ForEachActiveEffect_lambda_eaaee81e

// @f4 0x140c71a80  game/magic/MagicTarget.h:260
namespace ns_MagicTarget_ForEachActiveEffect_lambda_f184e560 {
// A node with a nesting counter at +0x18.  src: reasoned name
struct Node {
    char unknown000[0x18];
    uint8_t busy;
};

struct Arg;
// Hands out its current node.  src: reasoned name
struct MagicTarget {
    virtual void Unknown00();
    virtual void AddTarget();
    virtual void GetTargetStatsObject();
    virtual void MagicTargetIsActor();
    virtual void IsInvulnerable();
    virtual void InvalidateCommandedActorEffect();
    virtual void CanAddActiveEffect();
    virtual Node* Get() = 0;  // vtable +0x38
    void ForEachActiveEffect(Arg* arg);
};

void BSTArray_ForEach_lambda_f184e560(Node* node, Arg* arg);

// Visits the current node with its busy counter raised.
void MagicTarget::ForEachActiveEffect(Arg* arFunc)
{
    if (Node* node = Get()) {
        ++node->busy;
        BSTArray_ForEach_lambda_f184e560(node, arFunc);
        --node->busy;
    }
}
}   // namespace ns_MagicTarget_ForEachActiveEffect_lambda_f184e560

// @f4 0x140c71ac0  game/magic/MagicTarget.h:260
namespace ns_MagicTarget_ForEachActiveEffect_lambda_f674adc1 {
// A node with a nesting counter at +0x18.  src: reasoned name
struct Node {
    char unknown000[0x18];
    uint8_t busy;
};

struct Arg;
// Hands out its current node.  src: reasoned name
struct MagicTarget {
    virtual void Unknown00();
    virtual void AddTarget();
    virtual void GetTargetStatsObject();
    virtual void MagicTargetIsActor();
    virtual void IsInvulnerable();
    virtual void InvalidateCommandedActorEffect();
    virtual void CanAddActiveEffect();
    virtual Node* Get() = 0;  // vtable +0x38
    void ForEachActiveEffect(Arg* arg);
};

void BSTArray_ForEach_lambda_f674adc1(Node* node, Arg* arg);

// Visits the current node with its busy counter raised.
void MagicTarget::ForEachActiveEffect(Arg* arFunc)
{
    if (Node* node = Get()) {
        ++node->busy;
        BSTArray_ForEach_lambda_f674adc1(node, arFunc);
        --node->busy;
    }
}
}   // namespace ns_MagicTarget_ForEachActiveEffect_lambda_f674adc1

// @f4 0x140c71b00  game/magic/MagicTarget.h:260
namespace ns_MagicTarget_ForEachActiveEffect_lambda_fcde67ea {
// A node with a nesting counter at +0x18.  src: reasoned name
struct Node {
    char unknown000[0x18];
    uint8_t busy;
};

struct Arg;
// Hands out its current node.  src: reasoned name
struct MagicTarget {
    virtual void Unknown00();
    virtual void AddTarget();
    virtual void GetTargetStatsObject();
    virtual void MagicTargetIsActor();
    virtual void IsInvulnerable();
    virtual void InvalidateCommandedActorEffect();
    virtual void CanAddActiveEffect();
    virtual Node* Get() = 0;  // vtable +0x38
    void ForEachActiveEffect(Arg* arg);
};

void BSTArray_ForEach_lambda_fcde67ea(Node* node, Arg* arg);

// Visits the current node with its busy counter raised.
void MagicTarget::ForEachActiveEffect(Arg* arFunc)
{
    if (Node* node = Get()) {
        ++node->busy;
        BSTArray_ForEach_lambda_fcde67ea(node, arFunc);
        --node->busy;
    }
}
}   // namespace ns_MagicTarget_ForEachActiveEffect_lambda_fcde67ea

// @f4 0x140c71b40  game/magic/MagicTarget.h:258
namespace ns_MagicTarget_ForEachActiveEffect_DispelEffectFunctor {
// A node with a nesting counter at +0x18.  src: reasoned name
struct Node {
    char unknown000[0x18];
    uint8_t busy;
};

struct Arg;
// Hands out its current node.  src: reasoned name
struct MagicTarget {
    virtual void Unknown00();
    virtual void AddTarget();
    virtual void GetTargetStatsObject();
    virtual void MagicTargetIsActor();
    virtual void IsInvulnerable();
    virtual void InvalidateCommandedActorEffect();
    virtual void CanAddActiveEffect();
    virtual Node* Get() = 0;  // vtable +0x38
    void ForEachActiveEffect(Arg* arg);
};

void BSTArray_ForEach_DispelEffectFunctor(Node* node, Arg* arg);

// Visits the current node with its busy counter raised.
void MagicTarget::ForEachActiveEffect(Arg* arFunc)
{
    if (Node* node = Get()) {
        ++node->busy;
        BSTArray_ForEach_DispelEffectFunctor(node, arFunc);
        --node->busy;
    }
}
}   // namespace ns_MagicTarget_ForEachActiveEffect_DispelEffectFunctor

// @f4 0x140c71b80  game/magic/MagicTarget.h:258
namespace ns_MagicTarget_ForEachActiveEffect_DoneEffectGatherFunctor {
// A node with a nesting counter at +0x18.  src: reasoned name
struct Node {
    char unknown000[0x18];
    uint8_t busy;
};

struct Arg;
// Hands out its current node.  src: reasoned name
struct MagicTarget {
    virtual void Unknown00();
    virtual void AddTarget();
    virtual void GetTargetStatsObject();
    virtual void MagicTargetIsActor();
    virtual void IsInvulnerable();
    virtual void InvalidateCommandedActorEffect();
    virtual void CanAddActiveEffect();
    virtual Node* Get() = 0;  // vtable +0x38
    void ForEachActiveEffect(Arg* arg);
};

void BSTArray_ForEach_DoneEffectGatherFunctor(Node* node, Arg* arg);

// Visits the current node with its busy counter raised.
void MagicTarget::ForEachActiveEffect(Arg* arFunc)
{
    if (Node* node = Get()) {
        ++node->busy;
        BSTArray_ForEach_DoneEffectGatherFunctor(node, arFunc);
        --node->busy;
    }
}
}   // namespace ns_MagicTarget_ForEachActiveEffect_DoneEffectGatherFunctor

// @f4 0x140c71bc0  game/magic/MagicTarget.h:258
namespace ns_MagicTarget_ForEachActiveEffect_FindActiveEffectByIDFunctor {
// A node with a nesting counter at +0x18.  src: reasoned name
struct Node {
    char unknown000[0x18];
    uint8_t busy;
};

struct Arg;
// Hands out its current node.  src: reasoned name
struct MagicTarget {
    virtual void Unknown00();
    virtual void AddTarget();
    virtual void GetTargetStatsObject();
    virtual void MagicTargetIsActor();
    virtual void IsInvulnerable();
    virtual void InvalidateCommandedActorEffect();
    virtual void CanAddActiveEffect();
    virtual Node* Get() = 0;  // vtable +0x38
    void ForEachActiveEffect(Arg* arg);
};

void BSTArray_ForEach_FindActiveEffectByIDFunctor(Node* node, Arg* arg);

// Visits the current node with its busy counter raised.
void MagicTarget::ForEachActiveEffect(Arg* arFunc)
{
    if (Node* node = Get()) {
        ++node->busy;
        BSTArray_ForEach_FindActiveEffectByIDFunctor(node, arFunc);
        --node->busy;
    }
}
}   // namespace ns_MagicTarget_ForEachActiveEffect_FindActiveEffectByIDFunctor

// @f4 0x140c71c00  game/magic/MagicTarget.h:258
namespace ns_MagicTarget_ForEachActiveEffect_FindEffectKeywordOnTargetFunctor {
// A node with a nesting counter at +0x18.  src: reasoned name
struct Node {
    char unknown000[0x18];
    uint8_t busy;
};

struct Arg;
// Hands out its current node.  src: reasoned name
struct MagicTarget {
    virtual void Unknown00();
    virtual void AddTarget();
    virtual void GetTargetStatsObject();
    virtual void MagicTargetIsActor();
    virtual void IsInvulnerable();
    virtual void InvalidateCommandedActorEffect();
    virtual void CanAddActiveEffect();
    virtual Node* Get() = 0;  // vtable +0x38
    void ForEachActiveEffect(Arg* arg);
};

void BSTArray_ForEach_FindEffectKeywordOnTargetFunctor(Node* node, Arg* arg);

// Visits the current node with its busy counter raised.
void MagicTarget::ForEachActiveEffect(Arg* arFunc)
{
    if (Node* node = Get()) {
        ++node->busy;
        BSTArray_ForEach_FindEffectKeywordOnTargetFunctor(node, arFunc);
        --node->busy;
    }
}
}   // namespace ns_MagicTarget_ForEachActiveEffect_FindEffectKeywordOnTargetFunctor

// @f4 0x140c71c40  game/magic/MagicTarget.h:258
namespace ns_MagicTarget_ForEachActiveEffect_IsSpellTargetFunctor {
struct IsSpellTargetFunctor;

// BSTArray<...>::ForEach<IsSpellTargetFunctor>: walks the effect array.
void BSTArray_ForEach_IsSpellTargetFunctor(__int64 aiArray, __int64 aiFunc);

// The effect array: heap block, then the element count.  src: PDB 1.10.155
struct __declspec(align(8)) ActiveEffectsArray : BSTArrayHeapAllocator, BSTArrayBase
{
};

// Active effect array plus the iteration guard.  src: PDB 1.10.155
struct __declspec(align(8)) ActiveEffectList
{
    ActiveEffectsArray activeEffects;
    unsigned __int8 ucIterating;
};

// Magic target interface: only GetActiveEffectList (slot 7) is used here.  src: PDB 1.10.155
class MagicTarget
{
public:
    virtual ~MagicTarget() = 0;
    virtual bool AddTarget(void* apData) = 0;
    virtual void* GetTargetStatsObject() = 0;
    virtual bool MagicTargetIsActor() = 0;
    virtual bool IsInvulnerable() const = 0;
    virtual void InvalidateCommandedActorEffect(void* apEffect) = 0;
    virtual bool CanAddActiveEffect() const = 0;
    virtual ActiveEffectList* GetActiveEffectList() = 0;
public:
    void ForEachActiveEffect(IsSpellTargetFunctor& arFunc);
};

// MagicTarget::ForEachActiveEffect<IsSpellTargetFunctor>  src: PDB 1.10.155
void MagicTarget::ForEachActiveEffect(IsSpellTargetFunctor& arFunc)
{
    ActiveEffectList* pEffectList = GetActiveEffectList();
    if (pEffectList != nullptr)
    {
        ++pEffectList->ucIterating;
        BSTArray_ForEach_IsSpellTargetFunctor(reinterpret_cast<__int64>(pEffectList), reinterpret_cast<__int64>(&arFunc));
        --pEffectList->ucIterating;
    }
}
}   // namespace ns_MagicTarget_ForEachActiveEffect_IsSpellTargetFunctor

// @f4 0x140c71c80  game/magic/MagicTarget.h:258
namespace ns_MagicTarget_ForEachActiveEffect_IsSpellTypeTargetFunctor {
// A node with a nesting counter at +0x18.  src: reasoned name
struct Node {
    char unknown000[0x18];
    uint8_t busy;
};

struct Arg;
// Hands out its current node.  src: reasoned name
struct MagicTarget {
    virtual void Unknown00();
    virtual void AddTarget();
    virtual void GetTargetStatsObject();
    virtual void MagicTargetIsActor();
    virtual void IsInvulnerable();
    virtual void InvalidateCommandedActorEffect();
    virtual void CanAddActiveEffect();
    virtual Node* Get() = 0;  // vtable +0x38
    void ForEachActiveEffect(Arg* arg);
};

void BSTArray_ForEach_IsSpellTypeTargetFunctor(Node* node, Arg* arg);

// Visits the current node with its busy counter raised.
void MagicTarget::ForEachActiveEffect(Arg* arFunc)
{
    if (Node* node = Get()) {
        ++node->busy;
        BSTArray_ForEach_IsSpellTypeTargetFunctor(node, arFunc);
        --node->busy;
    }
}
}   // namespace ns_MagicTarget_ForEachActiveEffect_IsSpellTypeTargetFunctor

// @f4 0x140c71cc0  game/magic/MagicTarget.h:258
namespace ns_MagicTarget_ForEachActiveEffect_KeywordDispelFunctor {
// A node with a nesting counter at +0x18.  src: reasoned name
struct Node {
    char unknown000[0x18];
    uint8_t busy;
};

struct Arg;
// Hands out its current node.  src: reasoned name
struct MagicTarget {
    virtual void Unknown00();
    virtual void AddTarget();
    virtual void GetTargetStatsObject();
    virtual void MagicTargetIsActor();
    virtual void IsInvulnerable();
    virtual void InvalidateCommandedActorEffect();
    virtual void CanAddActiveEffect();
    virtual Node* Get() = 0;  // vtable +0x38
    void ForEachActiveEffect(Arg* arg);
};

void BSTArray_ForEach_KeywordDispelFunctor(Node* node, Arg* arg);

// Visits the current node with its busy counter raised.
void MagicTarget::ForEachActiveEffect(Arg* arFunc)
{
    if (Node* node = Get()) {
        ++node->busy;
        BSTArray_ForEach_KeywordDispelFunctor(node, arFunc);
        --node->busy;
    }
}
}   // namespace ns_MagicTarget_ForEachActiveEffect_KeywordDispelFunctor

// @f4 0x140c71d00  game/magic/MagicTarget.h:258
namespace ns_MagicTarget_ForEachActiveEffect_SpellEffectGatherFunctor {
// A node with a nesting counter at +0x18.  src: reasoned name
struct Node {
    char unknown000[0x18];
    uint8_t busy;
};

struct Arg;
// Hands out its current node.  src: reasoned name
struct MagicTarget {
    virtual void Unknown00();
    virtual void AddTarget();
    virtual void GetTargetStatsObject();
    virtual void MagicTargetIsActor();
    virtual void IsInvulnerable();
    virtual void InvalidateCommandedActorEffect();
    virtual void CanAddActiveEffect();
    virtual Node* Get() = 0;  // vtable +0x38
    void ForEachActiveEffect(Arg* arg);
};

void BSTArray_ForEach_SpellEffectGatherFunctor(Node* node, Arg* arg);

// Visits the current node with its busy counter raised.
void MagicTarget::ForEachActiveEffect(Arg* arFunc)
{
    if (Node* node = Get()) {
        ++node->busy;
        BSTArray_ForEach_SpellEffectGatherFunctor(node, arFunc);
        --node->busy;
    }
}
}   // namespace ns_MagicTarget_ForEachActiveEffect_SpellEffectGatherFunctor

// @f4 0x140c71d40  shared/formcomponents/TESEnchantableForm.h:84
namespace ns_TESEnchantableForm_ForEachEnchantingOnForm_lambda_8cf0d581 {
struct TBO_InstanceData {
    virtual void* slot_00();
    virtual void* GetKeywordData();
    virtual void* DeleteKeywordData();
    virtual void* CreateKeywordData();
    virtual void* GetBlockBashData();
    virtual void* DeleteBlockBashData();
    virtual void* CreateBlockBashData();
    virtual void* GetTarget();
};


TBO_InstanceData* ExtraDataList_GetInstanceData(ExtraDataList* owner);
void* ExtraDataList_GetEnchantment(ExtraDataList* owner);
void BSTArray_EnchantmentItem_BSTArrayHeapAllocator_ForEach_lambda_8cf0d581(void* target, Output* output);
void MagicTarget_lambda_8cf0d581_operator_call(Output* output, void* value);

// Casts the form, passes a target and a value to the output.
void TESEnchantableForm_ForEachEnchantingOnForm_lambda_8cf0d581(TESForm* apForm, ExtraDataList* apExtra, TBO_InstanceData* apData, Output* arFunc)
{
    TESEnchantableForm* enchantable = dynamic_cast<TESEnchantableForm*>(apForm);
    if (enchantable) {
        if (!apData && apExtra) {
            apData = ExtraDataList_GetInstanceData(apExtra);
        }
        if (apData) {
            void* target = apData->GetTarget();
            if (target) {
                BSTArray_EnchantmentItem_BSTArrayHeapAllocator_ForEach_lambda_8cf0d581(target, arFunc);
            }
        }
        void* value = enchantable->field_08;
        if (!value && apExtra) {
            value = ExtraDataList_GetEnchantment(apExtra);
        }
        MagicTarget_lambda_8cf0d581_operator_call(arFunc, value);
    }
}
}   // namespace ns_TESEnchantableForm_ForEachEnchantingOnForm_lambda_8cf0d581

// @f4 0x140c71df0  shared/formcomponents/BGSKeywordForm.h:64
namespace ns_BGSKeywordForm_ForEachKeyword_KeywordDispelFunctor {
extern "C" bool BGSKeyword_IsType(void* self, uint32_t type);
extern "C" void BSTArray_ForEach_KeywordDispelFunctor(void* self, void* arg);


class BGSKeyword;
struct KeywordDispelFunctor {
    ActiveEffect* spThisEffect;
    void* pCurrentKeyword;
};

extern "C" void BGSKeywordForm_ForEachKeyword_KeywordDispelFunctor(BGSKeywordForm* self, KeywordDispelFunctor* arFunc)
{
    uint32_t i = 0;
    if (self->uiNumKeywords > 0) {
        do {
            void* item = self->pKeywordsA[i];
            if (item != nullptr && BGSKeyword_IsType(item, ::BGSKeyword::DispelEffect)) {
                void* p = arFunc->spThisEffect;
                if (*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(p) + 0x58) != nullptr) {
                    arFunc->pCurrentKeyword = item;
                    void* q = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(p) + 0x58);
                    void** vtbl = *reinterpret_cast<void***>(q);
                    void* r = reinterpret_cast<void*(*)(void*)>(vtbl[7])(q);
                    if (r != nullptr) {
                        ++*(reinterpret_cast<uint8_t*>(r) + 0x18);
                        BSTArray_ForEach_KeywordDispelFunctor(r, arFunc);
                        --*(reinterpret_cast<uint8_t*>(r) + 0x18);
                    }
                }
            }
            ++i;
        } while (i < self->uiNumKeywords);
    }

    void** vtbl = *reinterpret_cast<void***>(self);
    void* r = reinterpret_cast<void*(*)(void*)>(vtbl[7])(self);
    if (r != nullptr && BGSKeyword_IsType(r, ::BGSKeyword::DispelEffect)) {
        void* p = arFunc->spThisEffect;
        if (*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(p) + 0x58) != nullptr) {
            arFunc->pCurrentKeyword = r;
            void* q = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(p) + 0x58);
            void** vtbl2 = *reinterpret_cast<void***>(q);
            void* r2 = reinterpret_cast<void*(*)(void*)>(vtbl2[7])(q);
            if (r2 != nullptr) {
                ++*(reinterpret_cast<uint8_t*>(r2) + 0x18);
                BSTArray_ForEach_KeywordDispelFunctor(r2, arFunc);
                --*(reinterpret_cast<uint8_t*>(r2) + 0x18);
            }
        }
    }
}
}   // namespace ns_BGSKeywordForm_ForEachKeyword_KeywordDispelFunctor

// @f4 0x140c71ee0  bscore/bstarrayalg.h:409
namespace ns_RemoveFirstEqual_BSTSmartPointer_ActiveEffect_BSTSmartPointerIntrusiveRefCount_ArrayEqualFunctor {
// Removes the first element equal to *item from a BSTArray of pointers; returns whether one was found.

struct PointerArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

void BSTArray_Remove_ActiveEffect(PointerArray* array, uint32_t index, uint32_t count);

bool RemoveFirstEqual_BSTSmartPointer_ActiveEffect_BSTSmartPointerIntrusiveRefCount_ArrayEqualFunctor(PointerArray* arArray, void* const* arValue)
{
    uint32_t found = 0xFFFFFFFF;
    uint32_t count = arArray->base.size;
    for (uint32_t i = 0; i < count && found == 0xFFFFFFFF; ++i) {
        if (static_cast<void**>(arArray->heap.data)[i] == *arValue) {
            found = i;
        }
    }
    if (found != 0xFFFFFFFF) {
        BSTArray_Remove_ActiveEffect(arArray, found, 1);
    }
    return found != 0xFFFFFFFF;
}
}   // namespace ns_RemoveFirstEqual_BSTSmartPointer_ActiveEffect_BSTSmartPointerIntrusiveRefCount_ArrayEqualFunctor

// @f4 0x140c71f50  bscore/bstarrayalg.h:417
namespace ns_RemoveFirstEqual_BSTSmartPointer_ActiveEffect {
// Removes the first element equal to *item from a BSTArray of pointers; returns whether one was found.

struct PointerArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

void BSTArray_Remove_ActiveEffect(PointerArray* array, uint32_t index, uint32_t count);

bool RemoveFirstEqual_BSTSmartPointer_ActiveEffect(PointerArray* arArray, void* const* arValue)
{
    uint32_t found = 0xFFFFFFFF;
    uint32_t count = arArray->base.size;
    for (uint32_t i = 0; i < count && found == 0xFFFFFFFF; ++i) {
        if (static_cast<void**>(arArray->heap.data)[i] == *arValue) {
            found = i;
        }
    }
    if (found != 0xFFFFFFFF) {
        BSTArray_Remove_ActiveEffect(arArray, found, 1);
    }
    return found != 0xFFFFFFFF;
}
}   // namespace ns_RemoveFirstEqual_BSTSmartPointer_ActiveEffect

// @f4 0x140c71fc0  bscore/bstarrayalg.inl:336
namespace ns_SortedInsert_BSTSmartPointer {
class SortedArray;
class SortedObject;

extern int32_t FindFirstGreaterEqualSorted_BSTSmartPointer(const SortedArray* entries, SortedObject* const& entry);
extern void BSTArray_Insert_ActiveEffect(SortedArray* entries, uint32_t index, SortedObject* const& entry);

int32_t SortedInsert_BSTSmartPointer(SortedArray* arArray, SortedObject* const& arValue)
{
    const int32_t index = FindFirstGreaterEqualSorted_BSTSmartPointer(arArray, arValue);
    if (index != -1)
        BSTArray_Insert_ActiveEffect(arArray, index, arValue);
    return index;
}
}   // namespace ns_SortedInsert_BSTSmartPointer

// @f4 0x140c72000  bscore/BSScrapArray.inl:35
namespace ns_BSScrapArray_ActiveEffect_ctor {
// A scratch-memory allocator: a block pointer, a second pointer and a capacity.
class BSScrapArrayAllocator {
public:
    ScrapHeap* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
};

struct ScrapArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t itemSize);

// Constructs an empty scratch array and reserves room for the requested number of eight byte items.
ScrapArray* BSScrapArray_ActiveEffect_ctor(ScrapArray* array, uint32_t auiReserveSize)
{
    array->allocator.pScrapHeap = 0;
    array->allocator.pBuffer = 0;
    array->allocator.uiAllocSize = 0;
    BSTArrayBase_ctor(&array->base);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&array->allocator);
    BSTArrayBase_InitialReserve(&array->base, functor, auiReserveSize, 8);
    return array;
}
}   // namespace ns_BSScrapArray_ActiveEffect_ctor

// @f4 0x140c72070  bscore/BSTArray.inl:56
namespace ns_BSTArray_ActiveEffect_BSScrapArrayAllocator_ctor {
class ActiveEffect;
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSTArray<ActiveEffect*, BSScrapArrayAllocator>
class ActiveEffectPtrScrapBSTArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSTArray::BSTArray(uint)  // src: modding community (Buffout 4 PDB)
    ActiveEffectPtrScrapBSTArray* BSTArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
ActiveEffectPtrScrapBSTArray* ActiveEffectPtrScrapBSTArray::BSTArray(uint32_t aiReserveSize)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, aiReserveSize, sizeof(ActiveEffect*));
    return this;
}
}   // namespace ns_BSTArray_ActiveEffect_BSScrapArrayAllocator_ctor

// @f4 0x140c720e0  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_ActiveEffect {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_ActiveEffect(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_ActiveEffect

// @f4 0x140c72190  game/magic/MagicTarget.cpp:998
namespace ns_StartSpellHelpers_DoneEffectGatherFunctor_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct DoneEffectGatherFunctor { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
DoneEffectGatherFunctor* StartSpellHelpers_DoneEffectGatherFunctor_ctor(DoneEffectGatherFunctor* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_StartSpellHelpers_DoneEffectGatherFunctor_ctor

// @f4 0x140c721b0  game/magic/MagicTarget.cpp:975
namespace ns_StartSpellHelpers_EffectGatherFunctor_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct EffectGatherFunctor { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
EffectGatherFunctor* StartSpellHelpers_EffectGatherFunctor_ctor(EffectGatherFunctor* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_StartSpellHelpers_EffectGatherFunctor_ctor

// @f4 0x140c72290  game/magic/MagicTarget.cpp:983
namespace ns_StartSpellHelpers_SpellEffectGatherFunctor_ctor {
class MagicItem;
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct SpellEffectGatherFunctor {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
    uint8_t unknown14[4];
    void* pSpell;
};
// Constructs the array and stores the associated pointer.
SpellEffectGatherFunctor* StartSpellHelpers_SpellEffectGatherFunctor_ctor(SpellEffectGatherFunctor* self, MagicItem* apSpell)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    self->pSpell = apSpell;
    return self;
}
}   // namespace ns_StartSpellHelpers_SpellEffectGatherFunctor_ctor

// @f4 0x140c722c0
namespace ns_BSScrapArray_ActiveEffect_dtor {
struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSScrapArray_ActiveEffect_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSScrapArray_ActiveEffect_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSScrapArray_ActiveEffect_dtor

// @f4 0x140c722f0  bscore/BSTArray.inl:155
namespace ns_BSTArray_ActiveEffect_BSScrapArrayAllocator_dtor {
struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_ActiveEffect_BSScrapArrayAllocator_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_ActiveEffect_BSScrapArrayAllocator_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_ActiveEffect_BSScrapArrayAllocator_dtor

// @f4 0x140c72320  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_ActiveEffect {
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// An object kept alive by an intrusive reference count.
struct ActiveEffect {
    virtual ~ActiveEffect();

    long uiRefCount;  // 08
};

// A BSTArray of reference-counted pointers.
struct RefCountedItemArray {
    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase base;                // 10
};

void BSTArray_dtor_ActiveEffect(RefCountedItemArray* array)
{
    ActiveEffect** items = static_cast<ActiveEffect**>(array->allocator.data);
    if (items) {
        uint32_t count = array->base.size;
        if (count) {
            for (uint64_t i = count; i != 0; --i) {
                ActiveEffect* item = *items;
                if (item && _InterlockedDecrement(&item->uiRefCount) == 0) {
                    delete item;
                }
                ++items;
            }
        }
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}
}   // namespace ns_BSTArray_dtor_ActiveEffect

// @f4 0x140c72490  bssystem/BSTSmartPointer.h:194
namespace ns_BSTSmartPointer_operator_assign_ActiveEffect_BSTSmartPointerIntrusiveRefCount_MagicTarget {
// A reference-counted object; slot 0 is its deleting destructor.
struct ActiveEffect {
    virtual void DeleteThis(uint32_t flags);
    long uiRefCount;  // 08
};

// NiPointer / BSTSmartPointer.
struct SmartPointer {
    ActiveEffect* object;

    SmartPointer* BSTSmartPointer_operator_assign_ActiveEffect_BSTSmartPointerIntrusiveRefCount_MagicTarget(const SmartPointer& other);
};

// operator=: take a reference to the other pointer's object and release the old one.
SmartPointer* SmartPointer::BSTSmartPointer_operator_assign_ActiveEffect_BSTSmartPointerIntrusiveRefCount_MagicTarget(const SmartPointer& aRhs)
{
    ActiveEffect* newObject = aRhs.object;
    ActiveEffect* oldObject = object;
    if (newObject != oldObject)
    {
        if (newObject != NULL)
        {
            _InterlockedIncrement(&newObject->uiRefCount);
        }
        object = newObject;
        if (oldObject != NULL && _InterlockedDecrement(&oldObject->uiRefCount) == 0)
        {
            oldObject->DeleteThis(1);
        }
    }
    return this;
}
}   // namespace ns_BSTSmartPointer_operator_assign_ActiveEffect_BSTSmartPointerIntrusiveRefCount_MagicTarget

// @f4 0x140c724d0  bssystem/BSTSmartPointer.h:175
// A counted pointer.  src: modding community (BSTSmartPointer)
struct RefPtr {
    RefObject* object;

    RefPtr* BSTSmartPointer_operator_assign_ActiveEffect_BSTSmartPointerIntrusiveRefCount_MagicTarget_2(RefObject* other);
};

// Takes a reference to the new object and releases the old one.
RefPtr* RefPtr::BSTSmartPointer_operator_assign_ActiveEffect_BSTSmartPointerIntrusiveRefCount_MagicTarget_2(RefObject* other)
{
    RefObject* old = object;
    if (other != old) {
        if (other)
            _InterlockedIncrement(&other->refCount);
        object = other;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            delete old;
    }
    return this;
}

// @f4 0x140c72580  game/magic/MagicTarget.cpp:1359
namespace ns_DispelEffectFunctor_operator_call {
struct Object;
struct Object2;
struct DispelEffectFunctor;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0x48];
    void* m48; // +0x48

    void* QEffectSetting() const { return m48; }
};

struct DispelEffectFunctor
{
    unsigned char bDispelImmediately; // +0x0
};

void ActiveEffect_Dispel(void*, int);
unsigned char GetEffectsDispel(void*, Object*);

int DispelEffectFunctor_operator_call(DispelEffectFunctor* apThis, Object* arspEffect)
{
    void* value = arspEffect->m0 ? arspEffect->m0->QEffectSetting() : 0;
    if (value != 0 && (GetEffectsDispel(value, arspEffect)) != 0)
    {
        ActiveEffect_Dispel(arspEffect->m0, apThis->bDispelImmediately);
    }
    return BSContainer::Continue;
}
}   // namespace ns_DispelEffectFunctor_operator_call

// @f4 0x140c725d0  game/magic/MagicTarget.cpp:1000
namespace ns_StartSpellHelpers_DoneEffectGatherFunctor_operator_call {
uint64_t BSTArray_Add_ActiveEffect();

uint32_t StartSpellHelpers_DoneEffectGatherFunctor_operator_call(uint64_t arg1, uint64_t arspEffect)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arspEffect);
    if (value1 == 0) {
        return BSContainer::Continue;
    }
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(value1 + 0x84);
    if ((static_cast<uint8_t>((value2 >> 0x12)) & 1) == 0) {
        return BSContainer::Continue;
    }
    BSTArray_Add_ActiveEffect();
    return BSContainer::Continue;
}
}   // namespace ns_StartSpellHelpers_DoneEffectGatherFunctor_operator_call

// @f4 0x140c72600  game/magic/MagicTarget.cpp:430
namespace ns_FindEffectKeywordOnTargetFunctor_operator_call {
// addr: 0x140c72600
// src: reasoned; PC_PDB_2019 0x140c72600 (FindEffectKeywordOnTargetFunctor::operator())

struct EffectSetting;
struct MagicItem;

struct ActiveEffect {
    uint8_t pad00[0x48];
    MagicItem* spell;
    EffectSetting* effect;
};

struct ActiveEffectPtr {
    ActiveEffect* ptr;
};

enum ForEachResult {
    kStop = 0,
    kContinue = 1
};

struct FindEffectFunctor {
    virtual ~FindEffectFunctor();
    virtual void Unk01();
    virtual bool Match(EffectSetting* apEffect);

    uint32_t foundIndex;
    uint32_t pad0C;
    uint32_t index;
    uint32_t pad14;
    uint64_t pad18;

    ForEachResult Visit(EffectSetting* apEffect)
    {
        ForEachResult result = kContinue;
        if (Match(apEffect)) {
            foundIndex = index;
            result = kStop;
        } else {
            ++index;
        }
        return result;
    }
};

struct LocalFindEffectKeywordOnTargetFunctor : FindEffectFunctor {
    MagicItem* pSpell;
    ForEachResult FindEffectKeywordOnTargetFunctor_operator_call(ActiveEffectPtr& arspEffect);
};

ForEachResult LocalFindEffectKeywordOnTargetFunctor::FindEffectKeywordOnTargetFunctor_operator_call(ActiveEffectPtr& arspEffect)
{
    ForEachResult result = kContinue;
    if (arspEffect.ptr) {
        result = Visit(arspEffect.ptr->effect);
        if (result == kStop) {
            pSpell = arspEffect.ptr->spell;
        }
    }
    return result;
}
}   // namespace ns_FindEffectKeywordOnTargetFunctor_operator_call

// @f4 0x140c72670  game/magic/MagicTarget.cpp:600
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t HasSameUsageEffect_operator_call(char* arg0, char* arg1)
{
    char* value1 = *reinterpret_cast<char**>(arg1);
    if (value1 != 0) {
        char* value2 = *reinterpret_cast<char**>(arg0);
        char* value3 = *reinterpret_cast<char**>((value1 + 0x50));
        if (value3 == value2) {
            char* value4 = *reinterpret_cast<char**>((arg0 + 0x8));
            if (value1 != value4) {
                long interlockedIncrement = _InterlockedIncrement(reinterpret_cast<long*>((value1 + 0x8)));
                *reinterpret_cast<char**>((arg0 + 0x8)) = value1;
                if (value4 != 0) {
                    long interlockedDecrement = _InterlockedDecrement(reinterpret_cast<long*>((value4 + 0x8)));
                    if (interlockedDecrement == 0) {
                        char* value7 = *reinterpret_cast<char**>(value4);
                        (*reinterpret_cast<void (***)(char*, uint32_t, char*, char*)>(value4))[0](value4, 1, value1, arg0);
                    }
                }
            }
            return 0;
        }
        return 1;
    }
    return 1;
}

// @f4 0x140c726c0  game/magic/MagicTarget.cpp:279
namespace ns_IsSpellTargetFunctor_operator_call {
namespace BSContainer {
enum ForEachResult { kStop, kContinue };
}

class MagicItem;
struct EffectItem {
    bool MatchesReferenceEffectSetting() const;
};

class ActiveEffect {
public:
    const MagicItem* GetMagicItem() const { return magicItem; }
    const EffectItem* GetEffect() const { return effect; }

private:
    unsigned char precedingState[0x48];
    MagicItem* magicItem;
    EffectItem* effect;
};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy> class BSTSmartPointer {
public:
    T* get() const { return pointer; }

private:
    T* pointer;
};

class IsSpellTargetFunctor {
public:
    BSContainer::ForEachResult operator()(const BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount>& activeEffect);

private:
    const MagicItem* spell;
    bool found;
};

// src: PC_PDB_2019 0x140c726c0
BSContainer::ForEachResult IsSpellTargetFunctor::operator()(
    const BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount>& activeEffect)
{
    const ActiveEffect* effect = activeEffect.get();
    found = effect && effect->GetMagicItem() == spell && !effect->GetEffect()->MatchesReferenceEffectSetting();
    return found ? BSContainer::kStop : BSContainer::kContinue;
}
}   // namespace ns_IsSpellTargetFunctor_operator_call

// @f4 0x140c72710  game/magic/MagicTarget.cpp:306
namespace ns_IsSpellTypeTargetFunctor_operator_call {
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

namespace MagicSystem
{
    enum SpellType
    {
    };
}

class MagicItem
{
public:
    virtual ~MagicItem();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange();
    virtual void RemoveChange();
    virtual void FindInFileFast();
    virtual void CheckSaveGame();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void InitItemImpl();
    virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType();
    virtual void GetFormDetailedString();
    virtual void GetKnown();
    virtual void GetRandomAnim();
    virtual void GetPlayable();
    virtual void IsHeadingMarker();
    virtual void IsHeadtrackMarker();
    virtual void GetDangerous();
    virtual void QHasCurrents();
    virtual void GetObstacle();
    virtual void QIsLODLandObject();
    virtual void GetOnLocalMap();
    virtual void GetMustUpdate();
    virtual void SetOnLocalMap();
    virtual void GetIgnoredBySandbox();
    virtual void SetDelete();
    virtual void SetAltered();
    virtual void SaveObjectBound();
    virtual void LoadObjectBound();
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform();
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void Unk_32();
    virtual void Unk_33();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual void GetFormEditorID();
    virtual void SetFormEditorID();
    virtual void IsParentForm();
    virtual void IsParentFormTree();
    virtual void IsFormTypeChild();
    virtual void LoopingActivate();
    virtual void Activate();
    virtual void SetFormID();
    virtual void GetObjectTypeName();
    virtual void QAvailableInGame();
    virtual void GetObjectTemplate();
    virtual void GetPreviewTransform();
    virtual void GetSoundTagComponent();
    virtual void GetFilledSlots();
    virtual void GetFilledSlotsImpl();
    virtual void GetDesirability();
    virtual void IsBoundAnimObject();
    virtual void GetWaterType();
    virtual void IsAutoCalc();
    virtual void SetAutoCalc();
    virtual void Unk_4E();
    virtual void UnClone3D();
    virtual void IsMarker();
    virtual void IsOcclusionMarker();
    virtual void Unk_52();
    virtual void IncRef();
    virtual void DecRef();
    virtual void LoadGraphics();
    virtual void CreateInstanceData();
    virtual void GetBaseInstanceData();
    virtual void GetAttachedMarkersVisible();
    virtual void SetAttachedMarkersVisible();
    virtual void QSupportsCountPerInstance();
    virtual void SetObjectVoiceType();
    virtual void GetObjectVoiceType();
    virtual void GetSoundForTag();
    virtual void Unk_5E();
    virtual void Unk_5F();
    virtual void GetActivateText();
    virtual void CalculateDoFavor();
    virtual void HandleRemoveItemFromContainer();
    virtual void OnRemove3D();
    virtual void OnCheckModels();
    virtual void OnCopyReference();
    virtual void OnFinishScale();
    // vtable slot 103 (+0x338)
    virtual MagicSystem::SpellType GetSpellType() const;
};

class ActiveEffect
{
public:
    char unk00[0x48];
    MagicItem* pSpell;          // 48
    char unk50[0x84 - 0x50];
    unsigned int uiFlags;       // 84

    // src: modding community (ActiveEffect flag kDispelled = 1 << 18)
    bool IsDispelled() const { return (uiFlags >> 18) & 1; }
};

template <class T, class RefCount>
class BSTSmartPointer
{
public:
    T* pPtr;
};

struct BSTSmartPointerIntrusiveRefCount;

class IsSpellTypeTargetFunctor
{
public:
    BSContainer::ForEachResult operator()(const BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount>& arspEffect);

    MagicSystem::SpellType eSpellType;  // 00
    bool bFound;                        // 04
};

// src: PC_PDB_2019 0x140c72710
BSContainer::ForEachResult IsSpellTypeTargetFunctor::operator()(const BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount>& arspEffect)
{
    bFound = arspEffect.pPtr && arspEffect.pPtr->pSpell && arspEffect.pPtr->pSpell->GetSpellType() == eSpellType
        && !arspEffect.pPtr->IsDispelled();
    return bFound ? BSContainer::kStop : BSContainer::kContinue;
}
}   // namespace ns_IsSpellTypeTargetFunctor_operator_call

// @f4 0x140c72780  game/magic/MagicTarget.cpp:219
namespace ns_KeywordDispelFunctor_operator_call_BSTSmartPointer {
extern "C" void* ActiveEffect_QEffectSetting(void* self);
extern "C" void ActiveEffect_Dispel(void* self, bool flag);

struct Cls {
    void* unk00;
    void* unk08;
};

extern "C" int KeywordDispelFunctor_operator_call_BSTSmartPointer(Cls* self, void** arspActiveEffect)
{
    void* rcx = *arspActiveEffect;
    if (rcx != nullptr) {
        void* rax = self->unk00;
        void* r8 = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rax) + 0x48);
        if (*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rcx) + 0x48) != r8) {
            void* rax2 = ActiveEffect_QEffectSetting(rcx);
            if (rax2 != nullptr) {
                void* rcx2 = *arspActiveEffect;
                void* rax3 = ActiveEffect_QEffectSetting(rcx2);
                void* rdx = self->unk08;
                void* rax4 = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rax3) + 0x48);
                bool al = reinterpret_cast<bool(*)(void*, void*, int)>(*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rax4) + 8))(reinterpret_cast<uint8_t*>(rax3) + 0x48, rdx, 0);
                if (al) {
                    void* rcx3 = *arspActiveEffect;
                    ActiveEffect_Dispel(rcx3, true);
                }
            }
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_KeywordDispelFunctor_operator_call_BSTSmartPointer

// @f4 0x140c727f0  game/magic/MagicTarget.cpp:239
namespace ns_KeywordDispelFunctor_operator_call_BGSKeyword {
uint8_t BGSKeyword_IsType(char*, uint32_t);
void BSTArray_ForEach_KeywordDispelFunctor(char*, char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t KeywordDispelFunctor_operator_call_BGSKeyword(char* arg0, char* apKeyword)
{
    if (apKeyword != 0) {
        uint8_t result1 = BGSKeyword_IsType(apKeyword, BGSKeyword::DispelEffect);
        if (result1 != 0) {
            char* value2 = *reinterpret_cast<char**>(arg0);
            char* value3 = *reinterpret_cast<char**>((value2 + 0x58));
            if (value3 != 0) {
                *reinterpret_cast<char**>((arg0 + 0x8)) = apKeyword;
                char* value4 = *reinterpret_cast<char**>((value2 + 0x58));
                char* value5 = *reinterpret_cast<char**>(value4);
                char* result6 = (*reinterpret_cast<char* (***)(char*)>(value4))[7](value4);
                if (result6 != 0) {
                    *((result6 + 0x18)) += 1;
                    BSTArray_ForEach_KeywordDispelFunctor(result6, arg0);
                    *((result6 + 0x18)) -= 1;
                }
            }
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_KeywordDispelFunctor_operator_call_BGSKeyword

// @f4 0x140c72860  game/magic/MagicTarget.cpp:631
namespace ns_ResetElapsedTimeMatchingEffects_operator_call {
class EffectSetting
{
public:
    bool IsFlagSet5() const { return (flags >> 5) & 1; }
    char pad00[0x70];
    uint32_t flags;                     // 0x70
};


struct MagicTarget
{
    struct IPostCreationModification;
};

class ActiveEffect
{
public:
    virtual void Slot0(); virtual void AdjustForPerks(); virtual void OnAdd(); virtual void OnRemove();
    virtual void GetVisualsTarget(); virtual void Update(); virtual void EvaluateConditions(); virtual void EvaluateActiveStatus();
    virtual void IsCausingHealthDamage(); virtual void IsCausingRadDamage(); virtual void SetLocation(); virtual void SaveGame();
    virtual void LoadGame(); virtual void FinishLoadGame(); virtual void Revert(); virtual void Compare();
    virtual void HandleEvent(); virtual void SwitchAttachedRoot(); virtual void HandleQueuedStart(); virtual void ShouldDispelOnDeath();
    virtual bool CheckSlot20();         // 0xa0

    bool IsCaster(const Actor* caster) const;
    EffectSetting* QEffectSetting() const;
    void Restart();
    template <class T>
    void ResetMagnitude(float afMagnitude, Actor* apActor, T* apMod);

    uint64_t GetSpell() const { return pSpell; }
    EffectItem* GetEffect() const { return pItem; }
    bool IsFlag18() const { return (flags >> 18) & 1; }

    char pad08[0x40];
    uint64_t pSpell;                   // 0x48
    EffectItem* pItem;                  // 0x50
    char pad58[8];
    uint64_t pSource;                   // 0x60
    char pad68[0x84 - 0x68];
    uint32_t flags;                     // 0x84
    char pad88[8];
    uint32_t eCastingSource;                   // 0x90
};

struct ResetContext
{
    Actor* pCaster;                     // 0x00
    uint64_t field08;                   // 0x08
    EffectItem* pItem;                  // 0x10
    uint64_t field18;                   // 0x18
    MagicTarget::IPostCreationModification* pMod;   // 0x20
    char pad28[0x18];
    uint32_t field40;                   // 0x40
};

template <class T>
class BSTSmartPointer
{
public:
    T* operator->() const { return pPtr; }
    T* get() const { return pPtr; }
    operator T*() const { return pPtr; }
    T* pPtr;
};

struct ResetElapsedTimeMatchingEffects
{
    int ResetElapsedTimeMatchingEffects_operator_call(const BSTSmartPointer<ActiveEffect>& arspEffect);

    ResetContext* pContext;             // 0x00
    float fElapsed;                     // 0x08
    bool bReset;                        // 0x0c
};

// src: PC_PDB_2019 0x140c72860
int ResetElapsedTimeMatchingEffects::ResetElapsedTimeMatchingEffects_operator_call(const BSTSmartPointer<ActiveEffect>& arspEffect)
{
    ActiveEffect* effect = arspEffect.get();
    if (effect && !effect->IsFlag18() && effect->pSpell == pContext->field08)
    {
        if (arspEffect->CheckSlot20())
        {
            if (pContext->field40 != arspEffect->eCastingSource || pContext->field18 != arspEffect->pSource)
                return BSContainer::Continue;
        }
        if (pContext->pCaster && !arspEffect->IsCaster(pContext->pCaster))
            return BSContainer::Continue;
        if (!pContext->pItem->Compare(arspEffect->GetEffect()))
        {
            arspEffect->Restart();
            bReset = true;
            if (arspEffect->QEffectSetting()->IsFlagSet5())
                arspEffect->ResetMagnitude(fElapsed, pContext->pCaster, pContext->pMod);
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_ResetElapsedTimeMatchingEffects_operator_call

// @f4 0x140c72940  game/magic/MagicTarget.cpp:985
namespace ns_StartSpellHelpers_SpellEffectGatherFunctor_operator_call {
void BSTArray_Add_ActiveEffect(char*, char*, char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t StartSpellHelpers_SpellEffectGatherFunctor_operator_call(char* arg0, char* arspEffect)
{
    char* value1 = *reinterpret_cast<char**>(arspEffect);
    if (value1 != 0) {
        char* value2 = *reinterpret_cast<char**>((arg0 + 0x18));
        char* value3 = *reinterpret_cast<char**>((value1 + 0x48));
        if (value3 == value2) {
            uint8_t value4 = *((value1 + 0x86));
            if ((value4 & 1) == 0) {
                BSTArray_Add_ActiveEffect(arg0, arspEffect, value1);
            }
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_StartSpellHelpers_SpellEffectGatherFunctor_operator_call

// @f4 0x140c72970
namespace ns_BSTSmartPointer_scalar_deleting_dtor_ActiveEffect {
extern "C" {
void MemoryManager_UpdateInitState(void* a, void* b);
void MemoryManager_Deallocate(void* a, void* b, void* c);
}

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];

struct ActiveEffect {
    void** vtable;
    volatile long refCount;
};

struct Holder {
    ActiveEffect* object;
};

extern "C" Holder* BSTSmartPointer_scalar_deleting_dtor_ActiveEffect(Holder* self, int flag) {
    ActiveEffect* obj = self->object;
    if (obj) {
        if (_InterlockedDecrement(&obj->refCount) == 0) {
            void** vt = obj->vtable;
            ((void(__fastcall*)(ActiveEffect*, int))vt[0])(obj, 1);
        }
    }
    if (flag & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, 0);
    }
    return self;
}
}   // namespace ns_BSTSmartPointer_scalar_deleting_dtor_ActiveEffect

// @f4 0x140c729e0
namespace ns_FindEffectKeywordOnTargetFunctor_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

// src: RTTI (.?AVMagicItemFindFunctor@@)
class MagicItemFindFunctor : public MagicItemTraversalFunctor {
public:
    virtual ~MagicItemFindFunctor() {}
};

// src: RTTI (.?AVMagicItemFindKeywordFunctor@@)
class MagicItemFindKeywordFunctor : public MagicItemFindFunctor {
public:
    virtual ~MagicItemFindKeywordFunctor() {}
};

// src: RTTI (.?AVFindEffectKeywordOnTargetFunctor@@)
class FindEffectKeywordOnTargetFunctor : public MagicItemFindKeywordFunctor {
public:
    virtual ~FindEffectKeywordOnTargetFunctor() {}
};

// src: RTTI (slot 0 of FindEffectKeywordOnTargetFunctor's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(FindEffectKeywordOnTargetFunctor* object, unsigned int flags)
{
    object->FindEffectKeywordOnTargetFunctor::~FindEffectKeywordOnTargetFunctor();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_FindEffectKeywordOnTargetFunctor_scalar_deleting_dtor

// @f4 0x140c72a30
namespace ns_MagicTarget_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class MagicTarget;

void MagicTarget_dtor(MagicTarget* object);  // MagicTarget's destructor

// src: RTTI (slot 0 of MagicTarget's vtable, .?AVMagicTarget@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(MagicTarget* object, unsigned int flags)
{
    MagicTarget_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_MagicTarget_scalar_deleting_dtor

// @f4 0x140c72a90
namespace ns_MagicTarget_SpellDispelData_scalar_deleting_dtor {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;

struct ActiveEffect {
    void** vtable;
    volatile long refCount;
};

struct SpellDispelData {
    uint8_t unk00[0x10];
    ActiveEffect* spActiveEffect;
};

extern "C" SpellDispelData* MagicTarget_SpellDispelData_scalar_deleting_dtor(SpellDispelData* self, uint32_t flags)
{
    ActiveEffect* ref = self->spActiveEffect;
    if (ref != nullptr) {
        if (_InterlockedDecrement(&ref->refCount) == 0) {
            ref->vtable[0];
            reinterpret_cast<void(*)(ActiveEffect*, int)>(ref->vtable[0])(ref, 1);
        }
    }
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2U) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, false);
    }
    return self;
}
}   // namespace ns_MagicTarget_SpellDispelData_scalar_deleting_dtor

// @f4 0x140c72b00  bscore/BSTArray.inl:584
namespace ns_BSTArray_ActiveEffect_BSScrapArrayAllocator_Add {
// BSScrapArrayAllocator: the heap block of a scrap array.  src: RTTI (class key)
class BSScrapArrayAllocator
{
public:
    ScrapHeap* heap;
    void** elements;
    uint32_t capacity;
};

typedef BSTArrayAllocatorFunctor<BSScrapArrayAllocator> ScrapAllocatorFunctor;

// BSTArray<void*, BSScrapArrayAllocator>
struct ScrapPointerArray : BSScrapArrayAllocator, BSTArrayBase
{
};

// Appends one element and hands back its index, or -1 when the array could not grow.
uint32_t BSTArray_ActiveEffect_BSScrapArrayAllocator_Add(ScrapPointerArray* array, void* const& aValue)
{
    const uint32_t available = array->capacity;
    ScrapAllocatorFunctor allocator(array);
    const uint32_t index = array->AddUninitialized(allocator, available, sizeof(aValue));
    if (index != uint32_t(-1))
    {
        new (array->elements + index) void*(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_ActiveEffect_BSScrapArrayAllocator_Add

// @f4 0x140c72b60  bscore/BSTArray.inl:584
namespace ns_BSTArray_Add_ActiveEffect {
struct Counted {
    uint64_t field_00;
    uint32_t refCount;
};

struct CountedArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

uint32_t BSTArray_Add_ActiveEffect(CountedArray* array, Counted** aValue) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        Counted** slot = &static_cast<Counted**>(array->allocator.data)[index];
        if (slot) {
            *slot = *aValue;
            if (*aValue) {
                _InterlockedIncrement(reinterpret_cast<long*>(&(*aValue)->refCount));
            }
        }
    }
    return index;
}
}   // namespace ns_BSTArray_Add_ActiveEffect

// @f4 0x140c72bf0  bscore/BSTArray.inl:731
namespace ns_BSTArray_ActiveEffect_BSScrapArrayAllocator_AddUninitialized {
struct ActiveEffect;  // ActiveEffect
class ScrapHeap;

// BSTArray<ActiveEffect*, BSScrapArrayAllocator>
struct ActiveEffectPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t ActiveEffectPtrArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(ActiveEffect*));
}
}   // namespace ns_BSTArray_ActiveEffect_BSScrapArrayAllocator_AddUninitialized

// @f4 0x140c72c30  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_ActiveEffect {
struct BSTSmartPointerActiveEffectBSTSmartPointerIntrusiveRefCount;  // BSTSmartPointer<ActiveEffect,BSTSmartPointerIntrusiveRefCount>

// BSTArray<BSTSmartPointer<ActiveEffect,BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>
struct BSTSmartPointerActiveEffectBSTSmartPointerIntrusiveRefCountArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTSmartPointerActiveEffectBSTSmartPointerIntrusiveRefCountArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(BSTSmartPointer<ActiveEffect,BSTSmartPointerIntrusiveRefCount>) */);
}
}   // namespace ns_BSTArray_AddUninitialized_ActiveEffect

// @f4 0x140c72c70  bscore/BSTArray.inl:1188
namespace ns_BSTArray_ActiveEffect_BSScrapArrayAllocator_Clear {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_ActiveEffect_BSScrapArrayAllocator_Clear(bool enable);
};

void NiCamera::BSTArray_ActiveEffect_BSScrapArrayAllocator_Clear(bool abFreeMemory)
{
    if (unk08) {
        if (abFreeMemory) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace ns_BSTArray_ActiveEffect_BSScrapArrayAllocator_Clear

// @f4 0x140c72ca0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_ActiveEffect {
// Intrusively reference-counted object (count at +8, scalar deleting destructor in slot 0).
class ActiveEffect
{
public:
    virtual void* DeleteScalar(uint32_t flags);


    uint32_t uiRefCount;              // 0x08
};

template <class T>
class SmartPointer
{
public:
    ~SmartPointer()
    {
        T* object = pointer;
        if (object && _InterlockedDecrement((long*)&object->uiRefCount) == 0)
            object->DeleteScalar(1);
    }

    T* pointer;
};

typedef SmartPointer<ActiveEffect> Pointer;

class PointerArray : public BSTArrayHeapAllocator
{
public:
    void BSTArray_Clear_ActiveEffect(bool freeMemory);

    BSTArrayBase base;      // 0x10
};

// Releases every element, optionally frees the block, and empties the array.
void PointerArray::BSTArray_Clear_ActiveEffect(bool abFreeMemory)
{
    Pointer* element = (Pointer*)data;
    if (element)
    {
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count; ++i)
            element[i].~Pointer();
        if (abFreeMemory)
            Deallocate();
        base.size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_ActiveEffect

// @f4 0x140c72d60  bscore/BSTArray.inl:1452
namespace ns_BSTArray_DestructItems_ActiveEffect {
// Reference-counted engine object (NiRefObject layout).
class NiRefObject
{
public:
    virtual ~NiRefObject();

    volatile long refCount;  // 0x08
};

// Counted pointer (NiPointer): releasing the last reference deletes the object.
struct RefPointer
{
    NiRefObject* object;

    ~RefPointer()
    {
        NiRefObject* held = object;
        if (held && _InterlockedDecrement(&held->refCount) == 0)
            delete held;
    }
};

// BSTArray<RefPointer>: the shared heap block followed by the element count.
struct RefPointerArray : BSTArrayHeapAllocator, BSTArrayBase
{
    RefPointer* items() const { return static_cast<RefPointer*>(data); }

    void BSTArray_DestructItems_ActiveEffect(uint32_t first, uint32_t count);
};

// Destroys count elements starting at index first.
void RefPointerArray::BSTArray_DestructItems_ActiveEffect(uint32_t aiStartIndex, uint32_t aiCount)
{
    RefPointer* elements = &items()[aiStartIndex];
    for (uint32_t index = 0; index < aiCount; ++index)
        elements[index].~RefPointer();
}
}   // namespace ns_BSTArray_DestructItems_ActiveEffect

// @f4 0x140c72dc0  game/magic/MagicTarget.h:232
class MagicTarget;

int MagicTarget_GetTargetStatsObject(const MagicTarget*)
{
    return 0;
}

// @f4 0x140c72dd0  shared/magic/EffectSetting.h:463
namespace ns_EffectSetting_HasConditions {
struct EffectSetting {
    char m_pad_0x0[0x1a8];
    TESConditionItem* Conditions;
    bool HasConditions();
};

bool EffectSetting::HasConditions() { return Conditions != 0; }
}   // namespace ns_EffectSetting_HasConditions

// @f4 0x140c72de0  bscore/BSTArray.inl:1486
namespace ns_BSTArray_ActiveEffect_BSScrapArrayAllocator_InitialReserve {
// Reserve the first block through the allocator functor.
bool BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// A BSScrapArray of pointers: the allocator, then the element count.
struct ScrapPointerArray {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18

    bool BSTArray_ActiveEffect_BSScrapArrayAllocator_InitialReserve(uint32_t capacity);
};

// Reserve room for `capacity` pointers.
bool ScrapPointerArray::BSTArray_ActiveEffect_BSScrapArrayAllocator_InitialReserve(uint32_t aiReserveSize)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    return BSTArrayBase_InitialReserve(&base, functor, aiReserveSize, sizeof(void*));
}
}   // namespace ns_BSTArray_ActiveEffect_BSScrapArrayAllocator_InitialReserve

// @f4 0x140c72e20  bscore/BSTArray.inl:745
namespace ns_BSTArray_Insert_ActiveEffect {
// addr: 0x140c72e20
// src: PC_PDB_2019 0x140c72e20
// src: public symbol name BSTArray<BSTSmartPointer<ActiveEffect> >::Insert


// BSTArrayBase::InsertUninitialized
bool BSTArrayBase_InsertUninitialized(BSTArrayBase* self, const BSTArrayBase::IAllocatorFunctor& allocator, void* items, uint32_t capacity, uint32_t index, uint32_t itemSize);

struct ActiveEffect
{
    void* vtable;
    long uiRefCount;
};

struct ActiveEffectPtr
{
    ActiveEffectPtr(const ActiveEffectPtr& rhs)
    {
        ptr = rhs.ptr;
        ActiveEffect* p = rhs.ptr;
        if (p)
            _InterlockedIncrement(&p->uiRefCount);
    }

    ActiveEffect* ptr;
};

struct ActiveEffectArray
{
    bool BSTArray_Insert_ActiveEffect(uint32_t aiIndex, const ActiveEffectPtr& aValue);

    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
};

bool ActiveEffectArray::BSTArray_Insert_ActiveEffect(uint32_t aiIndex, const ActiveEffectPtr& aValue)
{
    bool inserted = BSTArrayBase_InsertUninitialized(&base, BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&alloc), alloc.data, alloc.capacity, aiIndex, sizeof(ActiveEffectPtr));
    if (inserted)
        new (&((ActiveEffectPtr*)alloc.data)[aiIndex]) ActiveEffectPtr(aValue);
    return inserted;
}
}   // namespace ns_BSTArray_Insert_ActiveEffect

// @f4 0x140c72ea0  bscore/BSTArray.inl:1024
namespace ns_BSTArray_InsertUninitialized_ActiveEffect {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_InsertUninitialized_ActiveEffect(uint32_t count);
};

void BSTArrayBase_InsertUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, void* data, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Changes the array to the count, growing through the allocator.
void Array::BSTArray_InsertUninitialized_ActiveEffect(uint32_t aiIndex)
{
    uint32_t oldCapacity = capacity;
    void* oldData = data;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_InsertUninitialized(this, functor, oldData, oldCapacity, aiIndex, 8);
}
}   // namespace ns_BSTArray_InsertUninitialized_ActiveEffect

// @f4 0x140c72ee0  shared/magic/EnchantmentItem.h:66
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t EnchantmentItem_IsExtendDuration(char* self)
{
    struct Bits2 {
        uint8_t below : 2;
        uint8_t flag : 1;
    };
    char* value1 = *reinterpret_cast<char**>(self);
    char* result2 = (*reinterpret_cast<char* (***)(char*)>(self))[128](self);
    uint8_t value3 = *((result2 + 0x4));
    uint32_t value4 = reinterpret_cast<const Bits2*>((result2 + 0x4))->flag & 1;
    return value4;
}

// @f4 0x140c72f00  game/magic/MagicTarget.h:79
struct ActiveEffectList_IsInList_Struct {
    uint64_t* data;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t count;
};

extern "C" bool ActiveEffectList_IsInList(ActiveEffectList_IsInList_Struct* self, uint64_t value)
{
    uint32_t count = self->count;
    uint32_t index = 0xFFFFFFFF;
    for (uint32_t i = 0; i < count && index == 0xFFFFFFFF; ++i) {
        if (self->data[i] == value) {
            index = i;
        }
    }
    return index < count;
}

// @f4 0x140c72f50  game/magic/MagicTarget.h:245
namespace ns_MagicTarget_IsInvulnerable {
class MagicTarget;

bool MagicTarget_IsInvulnerable(const MagicTarget*)
{
    return false;
}
}   // namespace ns_MagicTarget_IsInvulnerable

// @f4 0x140c72f60  game/magic/MagicTarget.h:233


bool MagicTarget::MagicTargetIsActor()
{
    return false;
}


// @f4 0x140c72f70  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_ActiveEffect {
struct BSTSmartPointerActiveEffectBSTSmartPointerIntrusiveRefCount;  // BSTSmartPointer<ActiveEffect,BSTSmartPointerIntrusiveRefCount>

// BSTArray<BSTSmartPointer<ActiveEffect,BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>
struct BSTSmartPointerActiveEffectBSTSmartPointerIntrusiveRefCountArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTSmartPointerActiveEffectBSTSmartPointerIntrusiveRefCountArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, 8  /* sizeof(BSTSmartPointer<ActiveEffect,BSTSmartPointerIntrusiveRefCount>) */);
}
}   // namespace ns_BSTArray_MoveItems_ActiveEffect

// @f4 0x140c73040  bscore/BSTArray.inl:1040
namespace ns_BSTArray_Remove_ActiveEffect {
struct ActiveEffect {
    virtual void* Destroy(uint32_t flags) = 0;
    uint32_t uiRefCount;
};

struct RefArray {
    ActiveEffect** data;
    uint32_t capacity;
    uint32_t pad_0c;
    BSTArrayBase base;
};

static inline void Release(ActiveEffect* object)
{
    if (object && _InterlockedDecrement(reinterpret_cast<long*>(&object->uiRefCount)) == 0)
        object->Destroy(1);
}

// Removes a run of reference-counted elements from an array, releasing them.
void BSTArray_Remove_ActiveEffect(RefArray* array, uint32_t aiIndex, uint32_t aiHowMany)
{
    if (aiHowMany == array->base.size) {
        ActiveEffect** item = array->data;
        if (item) {
            if (array->base.size != 0) {
                for (uint64_t remaining = array->base.size; remaining != 0; ++item, --remaining)
                    Release(*item);
            }
            array->base.size = 0;
        }
    } else {
        ActiveEffect** item = array->data + aiIndex;
        if (aiHowMany != 0) {
            for (uint64_t remaining = aiHowMany; remaining != 0; ++item, --remaining)
                Release(*item);
        }
        array->base.MoveItems(array->data, aiIndex, aiIndex + aiHowMany, array->base.size - aiIndex - aiHowMany, 8);
        array->base.size -= aiHowMany;
    }
}
}   // namespace ns_BSTArray_Remove_ActiveEffect

// @f4 0x140c73130  bscore/BSTArray.inl:1076
namespace ns_BSTArray_RemoveAt_ActiveEffect {
class ActiveEffect;

struct BSTSmartPointerIntrusiveRefCount;

// A counted reference to an object.  src: PC_PDB_2019 (class name)
template <class T, class RefCount>
class BSTSmartPointer
{
public:
    T* object;
};

// Points at one element of a BSTArray.  src: PC_PDB_2019 (class name)
template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* item) : ptr(item) {}
    BSTArrayIterator(const BSTArrayIterator& other) : ptr(other.ptr) {}
    ~BSTArrayIterator() {}

    T* ptr;
};

// The engine's dynamic array.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    // src: PC_PDB_2019
    void Remove(uint32_t index, uint32_t count);

    uint32_t IndexOf(BSTArrayIterator<T> it) { return static_cast<uint32_t>(it.ptr - static_cast<T*>(this->data)); }

    BSTArrayIterator<T> RemoveAt(BSTArrayIterator<T> it);
};

// Removes the element the iterator points at; returns an iterator to the element now at that index.
// src: PC_PDB_2019 0x140c73130
template <class T, class Allocator>
BSTArrayIterator<T> BSTArray<T, Allocator>::RemoveAt(BSTArrayIterator<T> aWhere)
{
    uint32_t index = IndexOf(aWhere);
    Remove(index, 1);
    return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data) + index);
}

template BSTArrayIterator<BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount> > BSTArray<BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::RemoveAt(BSTArrayIterator<BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount> >);
}   // namespace ns_BSTArray_RemoveAt_ActiveEffect

// @f4 0x140c731a0  bscore/BSTArray.inl:1121
namespace ns_BSTArray_RemoveFast_BSTSmartPointer_ActiveEffect_BSTSmartPointerIntrusiveRefCount_BSTArrayIterator {
// addr: 0x140fdee10
// src: reasoned from PC_PDB_2019 0x140fdee10 (BSTArray<BSPointerHandleSmartPointer<Projectile handle>,BSTArrayHeapAllocator>::RemoveFast)

struct Item
{
    uint64_t ptr;
};

class Iterator
{
public:
    Iterator() : pItem(0) {}
    Iterator(Item* apItem) : pItem(apItem) {}
    Iterator(const Iterator& arOther) : pItem(arOther.pItem) {}

    Item* pItem;
};

class Array
{
public:
    bool empty() const { return uiSize == 0; }

    unsigned int IndexOf(Iterator aWhere)
    {
        return static_cast<unsigned int>(aWhere.pItem - pData);
    }

    Iterator At(unsigned int auiIndex)
    {
        if (empty())
            return Iterator();
        return Iterator(pData + auiIndex);
    }

    void BSTArray_RemoveFast_BSTSmartPointer_ActiveEffect(unsigned int auiIndex, unsigned int auiHowMany);
    Iterator BSTArray_RemoveFast_ActiveEffect_BSTArrayIterator(Iterator aWhere);

    Item* pData;   // 00
    uint32_t uiCapacity;     // 08
    uint32_t uiPad;          // 0c
    uint32_t uiSize;         // 10
};

Iterator Array::BSTArray_RemoveFast_ActiveEffect_BSTArrayIterator(Iterator aWhere)
{
    unsigned int uiIndex = IndexOf(aWhere);
    BSTArray_RemoveFast_BSTSmartPointer_ActiveEffect(uiIndex, 1);
    return At(uiIndex);
}
}   // namespace ns_BSTArray_RemoveFast_BSTSmartPointer_ActiveEffect_BSTSmartPointerIntrusiveRefCount_BSTArrayIterator

// @f4 0x140c73210  bscore/BSTArray.inl:1146
namespace ns_BSTArray_RemoveFast_BSTSmartPointer_ActiveEffect_BSTSmartPointerIntrusiveRefCount_uint {
struct Ref {
    void* vtbl;
    volatile long refCount;
    void Delete(int d) {
        typedef void (__fastcall *Fn)(void*, int);
        (*(Fn**)this)[0](this, d);
    }
};

struct Ptr {
    Ref* p;
    ~Ptr() {
        Ref* r = p;
        if (r && _InterlockedDecrement(&r->refCount) == 0) {
            r->Delete(1);
        }
    }
};

struct Arr {
    Ptr* data;
    uint32_t pad08;
    uint32_t cap;
    uint32_t size;

    // src: reasoned name
    void __fastcall RemoveRange(uint32_t idx, uint32_t count);
};

void __fastcall Arr::RemoveRange(uint32_t aiIndex, uint32_t aiHowMany) {
    uint32_t tail = size - aiIndex - aiHowMany;
    uint32_t moveCnt = aiHowMany;
    if (tail < aiHowMany) {
        moveCnt = tail;
    }
    Ptr* p = &data[aiIndex];
    if (aiHowMany) {
        uint64_t i = aiHowMany;
        do {
            p->~Ptr();
            ++p;
            --i;
        } while (i);
    }
    ((BSTArrayBase*)&size)->MoveItems(data, aiIndex, size - moveCnt, moveCnt, 8);
    size -= aiHowMany;
}
}   // namespace ns_BSTArray_RemoveFast_BSTSmartPointer_ActiveEffect_BSTSmartPointerIntrusiveRefCount_uint

// @f4 0x140c732d0  bscore/BSTArray.inl:1173
class DispatchInterface_28 {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};

void BSTArray_RemoveLast_ActiveEffect(uint64_t self)
{
    const uint32_t value61 = *reinterpret_cast<const uint32_t*>(self + 0x10);
    const uint64_t value91 = *reinterpret_cast<const uint64_t*>(self);
    const uint64_t value171 = *reinterpret_cast<const uint64_t*>(value91 + (static_cast<uint64_t>((value61 - 1)) * 8));
    if (!(value171 == 0)) {
        const uint32_t atomicValue261 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>(value171 + 0x8)->fetch_sub(1) - 1);
        if (!(atomicValue261 != 0)) {
            const uint64_t value321 = *reinterpret_cast<const uint64_t*>(value171);
            reinterpret_cast<DispatchInterface_28*>(value171)->Invoke(1);
        }
    }
    *reinterpret_cast<uint32_t*>(self + 0x10) = (*reinterpret_cast<const uint32_t*>(self + 0x10) - 1);
}

// @f4 0x140c733a0  bscore/BSTArray.inl:380
namespace ns_BSTArray_SetSize_ActiveEffect {
// The reference-count policy of BSTSmartPointer: the object carries its own count.  src: RTTI
struct BSTSmartPointerIntrusiveRefCount
{
};

// A magic effect: the array holds smart pointers to one.  src: RTTI
class ActiveEffect
{
public:
	virtual ~ActiveEffect();   // 0x00: the vtable's first entry is the deleting destructor
	long m_lRefCount;          // 0x08
};

// A pointer that keeps its object alive while it is held.  src: RTTI
template <class T, class RefPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
	T* m_pObject;   // 0x00
};

typedef BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount> ActiveEffectPtr;

// The heap allocator's two operations.  Their real names are BSTArrayHeapAllocator::Allocate and
// BSTArrayHeapAllocator::Reallocate (src: PC_PDB_2019 0x141b10ff0 and 0x141b11070); the shared header declares neither.
bool BSTArrayHeapAllocator_Allocate(void* apAllocator, uint32_t aiCount, uint32_t aiItemSize);
bool BSTArrayHeapAllocator_Reallocate(void* apAllocator, uint32_t aiNewSize, uint32_t aiOldSize, uint32_t aiShiftCount, uint32_t aiBackCount,
                   uint32_t aiItemSize);

// The engine's dynamic array over a heap block: data at 0 and capacity at 8 (BSTArrayHeapAllocator), size at 0x10
// (BSTArrayBase).
template <class T, class Allocator>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
private:
	// Releases the items [aiStart, aiStart + aiCount).  src: PC_PDB_2019 0x140c72d60 (defined elsewhere)
	void DestructItems(uint32_t aiStart, uint32_t aiCount);

	// Installs an empty item in each of the aiCount slots that follow item aiStart.
	void ConstructItems(uint32_t aiStart, uint32_t aiCount)
	{
		T* pItem = (T*)data + aiStart;
		for (uint32_t i = 0; i < aiCount; ++i)
		{
			if (pItem)
				pItem->m_pObject = 0;
			++pItem;
		}
	}

public:
	bool SetSize(uint32_t aiNewSize);
};

// Makes the array hold aiNewSize items: the items it already has keep their objects, the ones it gains are empty
// pointers, and the ones it loses drop their reference (the last one deletes the object).
// src: PC_PDB_2019 0x140c733a0
template <>
bool BSTArray<ActiveEffectPtr, BSTArrayHeapAllocator>::SetSize(uint32_t aiNewSize)
{
	bool bResult = true;
	if (!aiNewSize)
	{
		// Empty it: every item drops its reference, the block itself stays.
		if (data)
		{
			ActiveEffectPtr* pItem = (ActiveEffectPtr*)data;
			uint32_t uiCount = size;
			for (uint32_t i = 0; i < uiCount; ++i)
			{
				ActiveEffect* pEffect = pItem->m_pObject;
				if (pEffect && _InterlockedDecrement(&pEffect->m_lRefCount) == 0)
					delete pEffect;
				++pItem;
			}
			size = 0;
		}
	}
	else if (aiNewSize == size)
	{
		bResult = true;
	}
	else if (aiNewSize > capacity)
	{
		// Grow the block, then fill the items past the old count.
		if (!capacity)
			bResult = BSTArrayHeapAllocator_Allocate(this, aiNewSize, sizeof(ActiveEffectPtr));
		else
			bResult = BSTArrayHeapAllocator_Reallocate(this, aiNewSize, size, 0, 0, sizeof(ActiveEffectPtr));
		if (!bResult)
			goto done;
		ConstructItems(size, aiNewSize - size);
	}
	else if (aiNewSize < size)
	{
		// The block is big enough: release the items that fall off the end.
		DestructItems(aiNewSize, size - aiNewSize);
	}
	else
	{
		// The block is big enough: fill the items the new count adds.
		ConstructItems(size, aiNewSize - size);
	}
	size = aiNewSize;
done:
	return bResult;
}
}   // namespace ns_BSTArray_SetSize_ActiveEffect

// @f4 0x142a96d60  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_MagicTarget {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_MagicTarget();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_MagicTarget() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_MagicTarget);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_MagicTarget

// @f4 0x142a96d90  bsmain/bspointerhandlemanager.h:614
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_MagicTarget()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142a96da0  bscore/bstsingleton.h:138
extern float Scaleform_Render_Matrix3x4_float_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Scaleform_Render_Matrix3x4_float_Identity[row][col] = 0.0f;
    Scaleform_Render_Matrix3x4_float_Identity[0][0] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity[1][1] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity[2][2] = 1.0f;
}

// @f4 0x142a96df0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_MagicTarget {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_MagicTarget();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_MagicTarget()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_MagicTarget);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_MagicTarget

// @f4 0x142a96e00  bsresource/bsresourcestreamer.h:162
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_MagicTarget();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_MagicTarget()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_MagicTarget);
}

// @f4 0x142a96e10  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_MagicTarget {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_MagicTarget();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_MagicTarget()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_MagicTarget);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_MagicTarget

// @f4 0x142a96e20  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_MagicTarget {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_MagicTarget();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_MagicTarget()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_MagicTarget);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_MagicTarget

// @f4 0x142a96e30  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_MagicTarget {
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_MagicTarget();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_MagicTarget()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_MagicTarget);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_MagicTarget

// @f4 0x142a96e40  bscore/bscoremath.h:47
namespace ns_init_DEG_15_MagicTarget {
extern float DEG_1_MagicTarget;
extern float real_41700000;
extern float DEG_15_MagicTarget;

void init_DEG_15_MagicTarget()
{
	DEG_15_MagicTarget = real_41700000 * DEG_1_MagicTarget;
}
}   // namespace ns_init_DEG_15_MagicTarget

// @f4 0x142a96e60  bscore/bscoremath.h:44
namespace ns_init_DEG_1_MagicTarget {
extern float DEG_TO_RAD_MagicTarget;
extern float DEG_1_MagicTarget;

void init_DEG_1_MagicTarget()
{
    DEG_1_MagicTarget = DEG_TO_RAD_MagicTarget;
}
}   // namespace ns_init_DEG_1_MagicTarget

// @f4 0x142a96e80  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_MagicTarget[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_MagicTarget()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_MagicTarget, 0);
}

// @f4 0x142a96e90  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_MagicTarget {
extern float fHk2BSScaleSC_MagicTarget;
extern float fBS2HkScaleSC_MagicTarget;

float init_bhkConvert_fBS2HkScaleSC_MagicTarget()
{
    fBS2HkScaleSC_MagicTarget = 1.0f / fHk2BSScaleSC_MagicTarget;
    return 1.0f / fHk2BSScaleSC_MagicTarget;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_MagicTarget

// @f4 0x142a96eb0  bspathfinding/MovementDefines.h:247
extern float DEG_15_MagicTarget;
extern float fMaxAngleToConsiderForwardC_MagicTarget;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_MagicTarget()
{
    fMaxAngleToConsiderForwardC_MagicTarget = DEG_15_MagicTarget;
}

// @f4 0x142a96ed0  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_MagicTarget {
extern float DEG_1_MagicTarget;
extern float fSmallAngleS_MagicTarget;

void init_Movement_Constants_fSmallAngleS_MagicTarget()
{
    fSmallAngleS_MagicTarget = DEG_1_MagicTarget;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_MagicTarget

// @f4 0x142a96ef0  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_MagicTarget {
extern float DEG_1_MagicTarget;
extern float fSmallAngleSpeedS_MagicTarget;

void init_Movement_Constants_fSmallAngleSpeedS_MagicTarget()
{
    fSmallAngleSpeedS_MagicTarget = DEG_1_MagicTarget;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_MagicTarget

// @f4 0x142a96f10  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_MagicTarget {
extern float fBS2HkScaleSC_MagicTarget;
extern float vBS2HkScaleSC_MagicTarget;
extern float vBS2HkScaleSC_m128_f32_1_MagicTarget;
extern float vBS2HkScaleSC_m128_f32_2_MagicTarget;

void init_bhkConvert_vBS2HkScaleSC_MagicTarget()
{
	vBS2HkScaleSC_MagicTarget = fBS2HkScaleSC_MagicTarget;
	vBS2HkScaleSC_m128_f32_1_MagicTarget = fBS2HkScaleSC_MagicTarget;
	vBS2HkScaleSC_m128_f32_2_MagicTarget = fBS2HkScaleSC_MagicTarget;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_MagicTarget

// @f4 0x142a96f40  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_MagicTarget {
extern float fHk2BSScaleSC_MagicTarget;
extern float vHk2BSScaleSC_MagicTarget;
extern float vHk2BSScaleSC_m128_f32_1_MagicTarget;
extern float vHk2BSScaleSC_m128_f32_2_MagicTarget;

void init_bhkConvert_vHk2BSScaleSC_MagicTarget()
{
	vHk2BSScaleSC_MagicTarget = fHk2BSScaleSC_MagicTarget;
	vHk2BSScaleSC_m128_f32_1_MagicTarget = fHk2BSScaleSC_MagicTarget;
	vHk2BSScaleSC_m128_f32_2_MagicTarget = fHk2BSScaleSC_MagicTarget;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_MagicTarget

// @f4 0x142bd5680
extern "C" extern NiPtrElem BSTSingletonSDMBase_pinstanceS_Pathing[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray() {
    int i = 0x1fffff;
    NiPtrElem* p = BSTSingletonSDMBase_pinstanceS_Pathing;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}

// @f4 0x142bd56e0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_MagicTarget {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_MagicTarget()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_MagicTarget

// @f4 0x142bd56f0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_MagicTarget {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_MagicTarget()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_MagicTarget

// @f4 0x142bd5700
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_MagicTarget()
{
}

// @f4 0x142bd5710
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_MagicTarget {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_MagicTarget()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_MagicTarget

// @f4 0x142bd5720
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_MagicTarget {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_MagicTarget()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_MagicTarget
