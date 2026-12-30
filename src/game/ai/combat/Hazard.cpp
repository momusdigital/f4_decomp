// Functions of game/ai/combat/Hazard in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "TESObjectREFR.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include "NiRefObject.h"
#include "Setting.h"
#include "TESForm.h"
#include <intrin.h>
#include <stdint.h>
#include <stddef.h>
#include "BSSpinLock.h"
#include "hkPlanarPrelude.h"
#include "NiPoint3.h"
#include "BSHandleRefObject.h"
#include <new>
#include "shared/EntryManager.h"
#include "shared/HandleEntry.h"
#include "shared/HandleRefObject.h"
#include "shared/ManagedObject.h"
#include "shared/HandleManager.h"
#include "BSPointerHandle.h"
#include "Actor.h"
#include "NiAVObject.h"
#include "BSTArray_inst.h"
#include "fields/Hazard.h"
#include "types/Hazard.h"
#include "types/TESObjectCELL.h"
#include "types/SpawnData.h"
#include "BSSoundHandle.h"
#include "types/ActorCause.h"
#include "enums/BSContainer.h"

// @f4 0x140fba9c0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_Hazard_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool Hazard_lambda_3917b636_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_Hazard_lambda_3917b636_operator_call

// @f4 0x140fbaa10  bsmain/BSQueuedResourceCollection.h:251
namespace ns_Hazard_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool Hazard_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_Hazard_lambda_4b841932_operator_call

// @f4 0x140fbaa60  game/ai/combat/Hazard.cpp:60

class MagicItem;
struct Info {
    uint8_t unk00[0x14];
    uint32_t flags;
};

class BGSHazard;

struct EffectSetting {
    uint8_t unk00[0x70];
    uint32_t data_iFlags;
};

Info* BGSHazard_GetData(void* entry);
int MagicItem_GetLongestDuration(void* arg);
int MagicItem_GetLargestArea(void* arg);

void SpawnData::InheritAndScale(MagicItem* arg, EffectSetting* mod, bool flag, float multiplier)
{
    if (pHazard != 0 && arg != 0)
    {
        void* entry = pHazard;
        Info* info = BGSHazard_GetData(entry);
        if (((uint8_t)(info->flags >> 1) & 1) != 0)
            fDuration = (float)MagicItem_GetLongestDuration(arg);

        info = BGSHazard_GetData(pHazard);
        if (((uint8_t)(info->flags >> 3) & 1) != 0)
            fRadius = (float)MagicItem_GetLargestArea(arg);

        if (flag && mod != 0)
        {
            if (((uint8_t)(mod->data_iFlags >> 0x16) & 1) != 0)
                fDuration = multiplier * fDuration;
            if (((uint8_t)(mod->data_iFlags >> 0x15) & 1) != 0)
                fMagnitude = multiplier * fMagnitude;
        }
    }
}


// @f4 0x140fbab40  game/ai/combat/Hazard.cpp:91
namespace ns_Hazard_Manager_Add {
// addr: 0x140fbab40
// src: PC_PDB_2019 0x140fbab40 (Hazard::Manager::Add)

// The engine's per-thread memory context, at offset 0x9c0 of the thread-local block.
// src: reasoned name
extern "C" __declspec(thread) unsigned int etMemContextS;

// The value a pointer handle holds when it names nothing.
extern const unsigned int BSUntypedPointerHandle_21_5_hNull;

// A handle to one hazard: only the number the handle manager gave it.
// src: PC_PDB_2019 (BSPointerHandle<Hazard>)
class HazardHandle
{
public:
    HazardHandle();

    unsigned int handle;
};

// The engine's dynamic array of hazard handles over the heap allocator:
// the allocator's block comes first, then the count.
class HazardHandleArray
{
public:
    unsigned int Find(const HazardHandle& arItem) const
    {
        unsigned int uiIndex = static_cast<unsigned int>(-1);
        for (unsigned int i = 0; i < base.size && uiIndex == static_cast<unsigned int>(-1); ++i)
        {
            if (static_cast<HazardHandle*>(allocator.data)[i].handle == arItem.handle)
                uiIndex = i;
        }
        return uiIndex;
    }

    void Push(const HazardHandle& arItem)
    {
        unsigned int uiAdded = base.AddUninitialized(
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&allocator), allocator.capacity,
            sizeof(HazardHandle));
        if (uiAdded != static_cast<unsigned int>(-1))
        {
            HazardHandle* pItem =
                &static_cast<HazardHandle*>(allocator.data)[uiAdded];
            if (pItem)
                pItem->handle = arItem.handle;
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};


// The hazard manager.
// src: PC_PDB_2019 (Hazard::Manager)
class Manager
{
public:
    void Hazard_Manager_Add(Hazard* apHazard);

    void* pUnk00;                                // 0x00
    HazardHandleArray listData;        // 0x08
};

// Creates a handle for a hazard through its handle manager.
// src: PC_PDB_2019 (BSPointerHandleManagerInterface<Hazard>::CreateHandle)
HazardHandle BSPointerHandleManagerInterface_Hazard_HandleManager_CreateHandle(Hazard* apHazard);

// Sets the thread's memory context until it is put back.
// src: reasoned name
class ThreadMemoryContextScope
{
public:
    explicit ThreadMemoryContextScope(unsigned int aContext)
        : m_savedContext(etMemContextS) { etMemContextS = aContext; }
    void Leave() { etMemContextS = m_savedContext; }

private:
    unsigned int m_savedContext;
};

// Registers a hazard with the manager: it takes a handle for the hazard and puts it in the list, once.
// src: PC_PDB_2019 0x140fbab40
void Manager::Hazard_Manager_Add(Hazard* apHazard)
{
    ThreadMemoryContextScope contextScope(0x5B);
    if (apHazard && (apHazard->m_uiRefCount & 0x3FF) != 0)
    {
        HazardHandle hHandle = BSPointerHandleManagerInterface_Hazard_HandleManager_CreateHandle(apHazard);
        const HazardHandle hCopy = hHandle;
        if (hCopy.handle != BSUntypedPointerHandle_21_5_hNull &&
            listData.Find(hCopy) == static_cast<unsigned int>(-1))
            listData.Push(hCopy);
    }
    contextScope.Leave();
}
}   // namespace ns_Hazard_Manager_Add

// @f4 0x140fbac50  game/ai/combat/Hazard.cpp:116
namespace ns_Hazard_Manager_Remove {
// src: RTTI and modding community
class BSHandleRefObject : public NiRefObject
{
public:
    uint32_t GetRefCount() const { return NiRefObject::GetRefCount() & 0x3FF; }
};

// src: PC_PDB_2019 base of Hazard
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

// src: PC_PDB_2019 0x140fbac50
class Hazard : public TESObjectREFR
{
public:
    class Manager;
};

// src: PC_PDB_2019 0x140c5ee30
template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t value; // src: reasoned name for the encoded handle
};

// src: PC_PDB_2019 0x140c5ee30
template <class T, class UntypedHandle>
class BSPointerHandle
{
public:
    explicit BSPointerHandle(uint32_t value) { handle.value = value; }
    bool operator==(const BSPointerHandle& other) const
    {
        return handle.value == other.handle.value;
    }

private:
    UntypedHandle handle; // src: reasoned name for handle storage
};

class HandleManager; // src: PC_PDB_2019 0x140c5ee30

// src: PC_PDB_2019 0x140c5ee30
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > CreateHandle(T* object) throw(); // Q14: The scoped memory context has no exception cleanup.
};

extern const uint32_t BSUntypedPointerHandle_21_5_hNull;

// src: PC_PDB_2019 0x140fbac50
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    const T& operator[](size_t index) const { return static_cast<const T*>(this->data)[index]; }
};

// src: PC_PDB_2019 0x140fbac50
struct BSTSingletonSDMOpStaticBuffer;

template <class T, class Policy>
struct BSTSingletonSDM
{
    bool singletonInitialized; // src: reasoned name for singleton state
};

// src: PC_PDB_2019 0x140fbac50
class Hazard::Manager : public BSTSingletonSDM<Manager, BSTSingletonSDMOpStaticBuffer>
{
public:
    void Remove(Hazard* apHazard);

private:
    // src: reasoned name for the bounds-checked array removal
    void RemoveAt(uint32_t index)
    {
        if (index < listData.size)
            RemoveAtChecked(index);
    }

    // src: PC_PDB_2019 0x140fbb120
    void RemoveAtChecked(uint32_t index) throw(); // Q14: The scoped memory context has no exception cleanup.
    BSTArray<BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5> >, BSTArrayHeapAllocator> listData;
};

// src: PC_PDB_2019 0x1400078e0
class AutoMemContext
{
public:
    explicit AutoMemContext(uint32_t context) : previousContext(etMemContextS)
    {
        etMemContextS = context;
    }

    ~AutoMemContext()
    {
        etMemContextS = previousContext;
    }

private:
    uint32_t previousContext;
};

// src: reasoned name for the handle lookup with a null-handle fallback
template <class T>
inline BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > GetPointerHandle(T* object)
{
    if (object->BSHandleRefObject::GetRefCount() == 0)
        return BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >(BSUntypedPointerHandle_21_5_hNull);
    return BSPointerHandleManagerInterface<T, HandleManager>::CreateHandle(object);
}

// src: PC_PDB_2019 0x140fbcce0
template <class Element, class Key>
struct ArrayEqualFunctor
{
    bool operator()(const Element& element, const Key& key) const
    {
        const Element listedHandle = element;
        const Element& keyHandle = GetPointerHandle(key);
        return keyHandle == listedHandle;
    }
};

// src: PC_PDB_2019 0x140fbcce0
template <class Element, class Equal, class Allocator, class Key>
inline uint32_t Find(const BSTArray<Element, Allocator>& array, const Key& key,
                     uint32_t start, const Equal& equal)
{
    const uint32_t count = array.size;
    uint32_t foundIndex = UINT32_MAX;
    for (uint32_t index = start; index < count && foundIndex == UINT32_MAX; ++index)
    {
        if (equal(array[index], key))
            foundIndex = index;
    }
    return foundIndex;
}

// src: PC_PDB_2019 0x140fbac50
void Hazard::Manager::Remove(Hazard* apHazard)
{
    AutoMemContext memoryContext(0x5B);
    if (apHazard)
    {
        typedef BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5> > HazardHandle;
        RemoveAt(Find(listData, apHazard, 0, ArrayEqualFunctor<HazardHandle, Hazard*>()));
    }
}
}   // namespace ns_Hazard_Manager_Remove

// @f4 0x140fbadc0  game/ai/combat/Hazard.cpp:157
extern float appTimer_fDelta;
void Hazard_Manager_Update_float(void*, float);

void Hazard_Manager_Update(void* apArg1)
{
    Hazard_Manager_Update_float(apArg1, appTimer_fDelta);
}

// @f4 0x140fbb120  game/ai/combat/Hazard.cpp:146
namespace ns_Hazard_Manager_RemoveAtChecked {
// The thread-local allocation tag at .tls offset 0x9c0.  src: reasoned name
extern "C" __declspec(thread) int32_t etMemContextS;

// Releases the sound handle held by one element.  src: traced callee
extern "C" void BSPointerHandleManagerInterface_Hazard_HandleManager_Destroy(uint32_t* pHandle);

// One 4-byte array element.  src: reasoned name
struct Element {
    uint32_t m_uHandle;   // +0x00
};

// The array: data at +0x08, capacity at +0x10, size at +0x18.
// src: reasoned name
struct Manager {
    uint8_t m_pad00[0x08];
    BSTArrayHeapAllocator m_kAllocator;   // +0x08
    BSTArrayBase m_kBase;                 // +0x18
    void RemoveAtChecked(uint32_t index);
};

// Saves the thread's allocation tag for the duration of the call.
// src: reasoned name
struct TagScope {
    int32_t savedTag;
};

// Erases the element at the given index, compacting the tail.
// src: reasoned name
void Manager::RemoveAtChecked(uint32_t auiIndex)
{
    TagScope scope;
    scope.savedTag = etMemContextS;
    etMemContextS = 0x5b;

    BSPointerHandleManagerInterface_Hazard_HandleManager_Destroy(&((Element*)m_kAllocator.data)[auiIndex].m_uHandle);

    uint32_t size = m_kBase.size;
    uint32_t count = 1;
    uint32_t remaining = size - auiIndex - 1;
    if (remaining < count)
        count = remaining;

    m_kBase.MoveItems(m_kAllocator.data, auiIndex, size - count, count,
                            sizeof(Element));
    --m_kBase.size;

    etMemContextS = scope.savedTag;
}
}   // namespace ns_Hazard_Manager_RemoveAtChecked

// @f4 0x140fbb1d0  game/ai/combat/Hazard.cpp:301
namespace ns_operator_eq_Hazard {

// Null bit pattern shared by untyped pointer handles.
extern unsigned BSUntypedPointerHandle_21_5_hNull;

// Builds a pointer handle for a live object.
// src: PDB 1.10.155 (BSPointerHandleManagerInterface<Hazard,HandleManager>::CreateHandle)
void BSPointerHandleManagerInterface_Hazard_HandleManager_CreateHandle(unsigned int* outHandle, Hazard* hazard);

// Compares a stored handle against a hazard object.
// src: PDB 1.10.155 (operator==)
bool operator_eq_Hazard(unsigned int* aHandle, Hazard* apHazard)
{
    unsigned int iBits;

    if (apHazard != nullptr) {
        if ((apHazard->m_uiRefCount & 0x3FF) == 0)
            iBits = BSUntypedPointerHandle_21_5_hNull;
        else
            BSPointerHandleManagerInterface_Hazard_HandleManager_CreateHandle(&iBits, apHazard);
        if (iBits == *aHandle)
            goto equal;
    } else if (*aHandle == BSUntypedPointerHandle_21_5_hNull) {
        goto equal;
    }
    return false;

equal:
    return true;
}
}   // namespace ns_operator_eq_Hazard

// @f4 0x140fbb230  game/ai/combat/Hazard.cpp:310
namespace ns_Hazard_ctor {
// src: RTTI (??_7Hazard@@6B... secondary vftables at 0x142d56e50..0x142d56fb8) —
// default constructor of the Hazard reference object.

extern "C" void TESObjectREFR_ctor(void* self);

extern "C" char Hazard_vftable_TESForm[];  // ??_7Hazard@@6B@
extern "C" char Hazard_vftable_BSHandleRefObject[];  // ??_7Hazard@@6BBSHandleRefObject@@@
extern "C" char Hazard_vftable_BSActiveGraphIfInactiveEvent[];  // ??_7Hazard@@6B?$BSTEventSink@UBSActiveGraphIfInactiveEvent@@@@@
extern "C" char Hazard_vftable_BSAnimationGraphEvent[];  // ??_7Hazard@@6B?$BSTEventSink@UBSAnimationGraphEvent@@@@@
extern "C" char Hazard_vftable_BGSInventoryListEvent[];  // ??_7Hazard@@6B?$BSTEventSink@UEvent@BGSInventoryListEvent@@@@@
extern "C" char Hazard_vftable_IAnimationGraphManagerHolder[];  // ??_7Hazard@@6BIAnimationGraphManagerHolder@@@
extern "C" char Hazard_vftable_IKeywordFormBase[];  // ??_7Hazard@@6BIKeywordFormBase@@@
extern "C" char Hazard_vftable_ActorValueOwner[];  // ??_7Hazard@@6BActorValueOwner@@@

class BGSHazard;
class NiLight;
struct Hazard
{
    void* m_pVtable;              // 0x00 primary vftable
    uint8_t m_auPad08[0x12];      // 0x08
    uint8_t m_uFormSubtype;       // 0x1a
    uint8_t m_auPad1b[0x05];      // 0x1b
    void* m_pVtableHandleRef;     // 0x20 BSHandleRefObject
    uint8_t m_auPad28[0x08];      // 0x28
    void* m_pVtableSinkActive;    // 0x30 BSTEventSink<BSActiveGraphIfInactiveEvent>
    void* m_pVtableSinkAnim;      // 0x38 BSTEventSink<BSAnimationGraphEvent>
    void* m_pVtableSinkInventory; // 0x40 BSTEventSink<BGSInventoryListEvent::Event>
    void* m_pVtableAnimHolder;    // 0x48 IAnimationGraphManagerHolder
    void* m_pVtableKeywordForm;   // 0x50 IKeywordFormBase
    void* m_pVtableActorValue;    // 0x58 ActorValueOwner
    uint8_t m_auPad60[0x110 - 0x60];
    void* m_p110;                 // 0x110
    void* m_p118;                 // 0x118
    void* m_p120;                 // 0x120
    void* m_p128;                 // 0x128
    BGSHazard* m_p130;                 // 0x130
    NiLight* m_p138;                 // 0x138
    int32_t m_i140;               // 0x140
    uint8_t m_u144;               // 0x144
    uint8_t m_u145;               // 0x145
    uint8_t m_auPad146[2];        // 0x146
    int32_t m_i148;               // 0x148
    uint8_t m_auTail[4];          // 0x14c

    Hazard();
};

Hazard::Hazard()
{
    TESObjectREFR_ctor(this);

    m_pVtable = Hazard_vftable_TESForm;
    m_pVtableHandleRef = Hazard_vftable_BSHandleRefObject;
    m_pVtableSinkActive = Hazard_vftable_BSActiveGraphIfInactiveEvent;
    m_pVtableSinkAnim = Hazard_vftable_BSAnimationGraphEvent;
    m_pVtableSinkInventory = Hazard_vftable_BGSInventoryListEvent;
    m_pVtableAnimHolder = Hazard_vftable_IAnimationGraphManagerHolder;
    m_pVtableKeywordForm = Hazard_vftable_IKeywordFormBase;
    m_pVtableActorValue = Hazard_vftable_ActorValueOwner;

    m_p110 = 0;
    m_p118 = 0;
    m_p120 = 0;
    m_p128 = 0;
    m_p130 = 0;
    m_p138 = 0;
    m_u144 = 0;
    m_u145 = 0;
    {
        int32_t& none = m_i140;
        none = -1;
    }
    m_i148 = 0;
    m_uFormSubtype = 0x49;
}
}   // namespace ns_Hazard_ctor

// @f4 0x140fbb430  game/ai/combat/Hazard.cpp:352
namespace ns_Hazard_dtor {
// addr: 0x140fbb430
// src: PC_PDB_2019 0x140fbb430
// src: public symbol name, PC_PDB_2019 0x140fbb430 (Hazard destructor)

extern void* Hazard_vftable_TESForm[];   // Hazard vftable for TESForm
extern void* Hazard_vftable_BSHandleRefObject[];   // Hazard vftable for BSHandleRefObject
extern void* Hazard_vftable_BSActiveGraphIfInactiveEvent[];   // Hazard vftable for BSTEventSink of BSActiveGraphIfInactiveEvent
extern void* Hazard_vftable_BSAnimationGraphEvent[];   // Hazard vftable for BSTEventSink of BSAnimationGraphEvent
extern void* Hazard_vftable_BGSInventoryListEvent[];   // Hazard vftable for BSTEventSink of BGSInventoryListEvent
extern void* Hazard_vftable_IAnimationGraphManagerHolder[];   // Hazard vftable for IAnimationGraphManagerHolder
extern void* Hazard_vftable_IKeywordFormBase[];   // Hazard vftable for IKeywordFormBase
extern void* Hazard_vftable_ActorValueOwner[];   // Hazard vftable for ActorValueOwner

// BSResource::EntryBase
struct LocalEntryBase;

// BSResource::EntryDBBaseUtil::ReleaseEntryAction
bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(LocalEntryBase* apEntry) throw();

// BSResource::EntryQueue
struct LocalEntryQueue
{
    LocalEntryBase* pHead;
    LocalEntryBase* pTail;
    uint32_t uiCount;
    uint32_t uiPad;

    // Push
    void BSResource_EntryQueue_Push_NiNode(LocalEntryBase* apEntry) throw();
};

// BSResource::EntryDB for models
struct LocalEntryDB
{
    uint8_t pad00000[0x88700];
    LocalEntryQueue queues[512];
    uint32_t uiQueueIndex;
};

extern LocalEntryDB* BSTSingletonSDMBase_pinstanceS_BSModelDB;

// BSResource::RHandleType
struct RHandle
{
    LocalEntryBase* pEntry;

    ~RHandle()
    {
        LocalEntryBase* pOld = pEntry;
        if (pOld)
        {
            LocalEntryDB* pDB = BSTSingletonSDMBase_pinstanceS_BSModelDB;
            if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(pOld))
            {
                uint32_t uiPrev = pDB->uiQueueIndex + 511;
                uint64_t uiSlot = uiPrev ^ (uiPrev & ~511u);
                ((LocalEntryQueue*)&((void**)pDB->queues)[uiSlot + uiSlot * 2])->BSResource_EntryQueue_Push_NiNode(pOld);
            }
        }
    }
};

// NiRefObject
struct NiLight
{
    virtual void V00() throw();
    virtual void DeleteThis() throw();
    volatile long m_uiRefCount;
};

// NiPointer
struct LocalNiPointer
{
    NiLight* m_pObject;

    ~LocalNiPointer()
    {
        NiLight* pObject = m_pObject;
        if (pObject != 0)
        {
            long lNewCount = _InterlockedDecrement(&pObject->m_uiRefCount);
            if (lNewCount == 0)
                pObject->DeleteThis();
        }
    }
};

// TESObjectREFR
struct LocalTESObjectREFR
{
    void* vftable;          // 0x00
    char pad08[0x18];
    void* vftable20;        // 0x20
    char pad28[0x8];
    void* vftable30;        // 0x30
    void* vftable38;        // 0x38
    void* vftable40;        // 0x40
    void* vftable48;        // 0x48
    void* vftable50;        // 0x50
    void* vftable58;        // 0x58
    char pad60[0x110 - 0x60];

    // destructor
    void TESObjectREFR_dtor() throw();
};

// Hazard
class BGSHazard;
struct Hazard : LocalTESObjectREFR
{
    RHandle hHazardDBHandle;            // 0x110
    uint32_t hOwnerActor;                    // 0x118
    float fAge;                         // 0x11c
    float fLifetime;                    // 0x120
    float fTargetTimer;                 // 0x124
    float fRadius;                      // 0x128
    float fMagnitude;                   // 0x12c
    BGSHazard* pHazard;                      // 0x130
    LocalNiPointer spLight;        // 0x138

    void Hazard_dtor();
};

void Hazard::Hazard_dtor()
{
    vftable = Hazard_vftable_TESForm;
    vftable20 = Hazard_vftable_BSHandleRefObject;
    vftable30 = Hazard_vftable_BSActiveGraphIfInactiveEvent;
    vftable38 = Hazard_vftable_BSAnimationGraphEvent;
    vftable40 = Hazard_vftable_BGSInventoryListEvent;
    vftable48 = Hazard_vftable_IAnimationGraphManagerHolder;
    vftable50 = Hazard_vftable_IKeywordFormBase;
    vftable58 = Hazard_vftable_ActorValueOwner;
    spLight.~LocalNiPointer();
    hHazardDBHandle.~RHandle();
    TESObjectREFR_dtor();
}
}   // namespace ns_Hazard_dtor

// @f4 0x140fbb810  game/ai/combat/Hazard.cpp:387
uint64_t TaskQueueInterface_QueueKillHazard(uint64_t, uint64_t);

extern uint64_t TaskQueueInterface_pInstance;

void Hazard_Kill(uint64_t self)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(self + 0x148);
    if ((static_cast<uint8_t>((value1 >> 3)) & 1) != 0) {
        return;
    }
    *reinterpret_cast<uint32_t*>(self + 0x148) = (value1 | 8);
    const uint64_t value3 = TaskQueueInterface_pInstance;
    TaskQueueInterface_QueueKillHazard(value3, self);
    return;
}

// @f4 0x140fbb8d0  game/ai/combat/Hazard.cpp:669
namespace ns_Hazard_Release3DRelatedData {
class ProcessLists;
class HazardCell;

// src: reasoned layout from this function: the hazard's 3D node (slot 4 gives its controller)
class NiAVObject {
public:
    virtual void v00(); virtual void DeleteThis(); virtual void GetRTTI(); virtual void v03();
    virtual void* v04();
};

// src: RTTI (.?AVHazard@@, a TESObjectREFR); fields from this function; slot 140 gives its 3D node
class TESObjectCELL;
class Hazard {
public:
    virtual void v000();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void v005();
    virtual void v006();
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
    virtual void v050();
    virtual void v051();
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
    virtual void Predestroy();
    virtual void PreModelLoaderQueueing();
    virtual void v076();
    virtual void v077();
    virtual void IsTalking();
    virtual void ForceEditorLocation();
    virtual void Update3DPosition();
    virtual void UpdateSoundCallBack();
    virtual void SetDialoguewithPlayer();
    virtual void AddDynamicIdleCRC();
    virtual void GetPreviousDynamicIdleCRCS();
    virtual void GetFullLODRef();
    virtual void SetFullLODRef();
    virtual void GetSequencer();
    virtual void QCanUpdateSync();
    virtual void GetAllowPromoteToPersistent();
    virtual void DoesFloat();
    virtual void CheckForCurrentAliasPackage();
    virtual void GetCurrentScene();
    virtual void SetCurrentScene();
    virtual void UpdateInDialogue();
    virtual void GetExclusiveBranch();
    virtual void SetExclusiveBranch();
    virtual void StopCurrentDialogue();
    virtual void FadeCurrentDialogue();
    virtual void PauseCurrentDialogue();
    virtual void ResumeCurrentDialogue();
    virtual void SetActorCause();
    virtual void GetActorCause();
    virtual void GetActorWidthOrRefDiameter();
    virtual void GetActorHeightOrRefBound();
    virtual void GetStartingAngle();
    virtual void GetStartingLocation();
    virtual void SetStartingPosition();
    virtual void UpdateRefLight();
    virtual void RemoveItem();
    virtual void AddWornOutfitImpl();
    virtual void AddWornItem();
    virtual void v112();
    virtual void v113();
    virtual void SetEquipStateLocked();
    virtual void SendContainerChangedEvent();
    virtual void UnequipArmorFromSlot();
    virtual void RemoveAllObjectsWorn();
    virtual void PostRemoveWornObject();
    virtual void Set3DUpdateFlag();
    virtual void ClearAll3DUpdateFlags();
    virtual void AdjustItemWeight();
    virtual void AddObjecttoContainer();
    virtual void GetLookingAtLocation();
    virtual void GetMagicCaster();
    virtual void GetMagicTarget();
    virtual void IsChild();
    virtual void GetTemplateActorBase();
    virtual void SetTemplateActorBase();
    virtual void GetFaceNodeSkinned();
    virtual void GetFaceNode();
    virtual void ClampToGround();
    virtual void DetachHavok();
    virtual void InitHavok();
    virtual void Load3D();
    virtual void Release3DRelatedData();
    virtual void Set3D();
    virtual void ShouldBackgroundClone();
    virtual void IsReadyForAttach();
    virtual void v139();
    virtual NiAVObject* v140();

    uint8_t unk008[0xb0];
    TESObjectCELL* pParentCell;          // B8 (its cell data)
    uint8_t unk0C0[0x80];
    uint8_t sound[8];     // 140 (a BSSoundHandle)
};

extern ProcessLists* TaskQueueInterface_pInstance;                          // the process lists (modding-community name)
void TESObjectREFR_Release3DRelatedData(Hazard* hazard);                      // the base reference's step
bool TESObjectREFR_HasAddonFlags(void* controller);                        // whether the controller is active
void TESObjectREFR_RemoveMasterParticleAddonNodes(void* controller);                        // stops the controller
void TaskQueueInterface_QueueDetachHazardLight(ProcessLists* lists, Hazard* hazard); // removes the hazard from the lists
void BSSoundHandle_Stop(void* sound);                             // releases the sound handle (declared as in this unit)
HazardCell* TESObjectCELL_GetPortalGraph(void* data);                       // the hazard's cell
void BSPortalGraph_DetachAlwaysRenderChild(HazardCell* cell, NiAVObject* node);      // detaches the node from the cell

// src: RTTI (slot 135 of Hazard's vtable); the function's name is not known. Runs the base step; with a 3D node,
// stops its active controller, removes the hazard from the process lists, releases its sound and detaches the node
// from its cell.
void Hazard_Release3DRelatedData(Hazard* hazard)
{
    TESObjectREFR_Release3DRelatedData(hazard);
    NiAVObject* node = hazard->v140();
    if (node) {
        void* controller = node->v04();
        if (controller && TESObjectREFR_HasAddonFlags(controller)) {
            TESObjectREFR_RemoveMasterParticleAddonNodes(controller);
        }
        TaskQueueInterface_QueueDetachHazardLight(TaskQueueInterface_pInstance, hazard);
        BSSoundHandle_Stop(hazard->sound);
        if (hazard->pParentCell) {
            HazardCell* cell = TESObjectCELL_GetPortalGraph(hazard->pParentCell);
            if (cell) {
                BSPortalGraph_DetachAlwaysRenderChild(cell, node);
            }
        }
    }
}
}   // namespace ns_Hazard_Release3DRelatedData

// @f4 0x140fbb980  game/ai/combat/Hazard.cpp:702
namespace ns_Hazard_Update {
extern "C" bool Hazard_CheckInit3D(void* self);
extern "C" void TaskQueueInterface_QueueUpdateHazardLight(void* queue, void* hazard, float delta);
extern "C" void Hazard_Kill(void* self);
extern "C" void Hazard_FindTargets(void* self);
extern "C" void* TaskQueueInterface_pInstance;

union HazardFlags {
    uint32_t raw;
    struct {
        uint32_t bit0 : 1;
        uint32_t bit1 : 1;
        uint32_t rest : 30;
    } bits;
};

class TESObjectCELL;
class BGSHazard;
struct Hazard {
    char pad0[0x10];
    uint32_t flags10;
    char pad1[0xa4];
    TESObjectCELL* pParentCell;
    char pad2[0x5c];
    float fAge;
    float fLifetime;
    float fTargetTimer;
    char pad3[8];
    BGSHazard* pHazard;
    char pad4[0x10];
    HazardFlags flags;

    inline bool IsBit1() const { return (flags.raw >> 1) & 1; }
    inline bool IsFlag20() const { return (flags10 >> 5) & 1; }
    void Update(float afDelta);
};

struct VTable {
    char gap[0x140];
    void (*Virtual)(void* self, bool arg);
};

// src: PC_PDB_2019 0x140fbb980
void Hazard::Update(float afDelta)
{
    if (!Hazard_CheckInit3D(this))
        return;

    if (IsBit1()) {
        if (IsFlag20())
            return;
        VTable* vt = *(VTable**)this;
        vt->Virtual(this, true);
        return;
    }

    TaskQueueInterface_QueueUpdateHazardLight(TaskQueueInterface_pInstance, this, afDelta);

    if ((bool)(flags.raw & 1)) {
        fAge += afDelta;
        if (fAge > fLifetime)
            flags.bits.bit1 = 1;
        return;
    }

    if (fLifetime > 0.0f && !(fLifetime >= fAge))
        Hazard_Kill(this);

    float delta = afDelta;
    fAge = delta + fAge;
    fTargetTimer = delta + fTargetTimer;

    if (!(fTargetTimer >= *(float*)((char*)pHazard + 0xd0)))
        return;

    void* cell = pParentCell;
    if (!cell)
        return;
    if (*(uint8_t*)((char*)cell + 0x44) != 8)
        return;
    fTargetTimer = 0.0f;
    Hazard_FindTargets(this);
}
}   // namespace ns_Hazard_Update

// @f4 0x140fbbab0  game/ai/combat/Hazard.cpp:755
namespace ns_Hazard_GetAllowPromoteToPersistent {
class Hazard;

bool Hazard_GetAllowPromoteToPersistent(const Hazard*)
{
    return false;
}
}   // namespace ns_Hazard_GetAllowPromoteToPersistent

// @f4 0x140fbbac0  game/ai/combat/Hazard.cpp:317
namespace ns_Hazard_InitItemImpl {
uint64_t TESObjectREFR_InitItemImpl();
uint64_t RTDynamicCast(uint64_t, uint32_t, uint64_t, uint64_t, uint32_t);
uint64_t Hazard_Manager_Add(uint64_t, uint64_t);

extern unsigned char BGSHazard_RTTI_Type_Descriptor[];
extern unsigned char TESBoundObject_RTTI_Type_Descriptor[];
extern uint64_t BSTSingletonSDMBase_pinstanceS_Hazard;

uint64_t Hazard_InitItemImpl(uint64_t self)
{
    TESObjectREFR_InitItemImpl();
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(self + 0xe0);
    const uint64_t callResult2 = RTDynamicCast(value2, 0, reinterpret_cast<uintptr_t>(TESBoundObject_RTTI_Type_Descriptor), reinterpret_cast<uintptr_t>(BGSHazard_RTTI_Type_Descriptor), 0);
    *reinterpret_cast<uint32_t*>(self + 0x120) = 0xbf800000u;
    *reinterpret_cast<uint64_t*>(self + 0x130) = callResult2;
    const uint32_t value6 = *reinterpret_cast<const uint32_t*>(callResult2 + 0xc4);
    *reinterpret_cast<uint32_t*>(self + 0x128) = value6;
    const uint64_t value8 = BSTSingletonSDMBase_pinstanceS_Hazard;
    return Hazard_Manager_Add(value8, self);
}
}   // namespace ns_Hazard_InitItemImpl

// @f4 0x140fbbb30  game/ai/combat/Hazard.cpp:939
namespace ns_Hazard_SaveGame {
extern "C" unsigned char DAT_f4d_fold[];

class TESForm;
struct Actor;
struct BGSSaveGameBuffer;
struct BGSSaveFormBuffer;
struct BGSSaveLoadFormHeader;
struct TESObjectREFR;
struct Hazard;

extern "C" void TESObjectREFR_SaveGame(void* self, void* buffer);              // TESObjectREFR::SaveGame
extern "C" void BGSSaveGameBuffer_ExpandBuffer(void* buffer, unsigned int size);       // ExpandBuffer
extern "C" __declspec(noalias) bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(void* handle, void* pointer);           // GetSmartPointer

struct BSIntrusiveRefCounted {
    virtual void Destroy();
    virtual void ReleaseRef();
    volatile long refCount;
    void DecRefCount() {
        const uint32_t previous = static_cast<uint32_t>(_InterlockedExchangeAdd(&refCount, -1)) - 1;
        if ((previous & 0x3ffu) == 0) {
            ReleaseRef();
        }
    }
};

class TESForm {
public:
    uint8_t padding[0x20];
    BSIntrusiveRefCounted refObj;
};

struct Actor : TESForm {};

struct BSPointerHandleValue {
    uint32_t value;
};

struct NiPointerActor {
    Actor* ptr;
    NiPointerActor() : ptr(0) {}
};

struct BGSSaveGameBuffer {
    void* vftable;
    void* Buffer;
    unsigned int iBufferSize;
    unsigned int iBufferPosition;

    void SaveFormID(const TESForm* form, unsigned int flags);

    void WriteFloat(float value) {
        const unsigned int end = iBufferPosition + 4;
        if (end > iBufferSize) {
            BGSSaveGameBuffer_ExpandBuffer(this, end);
        }
        *(float*)((char*)Buffer + iBufferPosition) = value;
        iBufferPosition = end;
    }

    void WriteUInt(unsigned int value) {
        const unsigned int end = iBufferPosition + 4;
        if (end > iBufferSize) {
            BGSSaveGameBuffer_ExpandBuffer(this, end);
        }
        *(unsigned int*)((char*)Buffer + iBufferPosition) = value;
        iBufferPosition = end;
    }
};

struct BGSSaveFormBuffer : BGSSaveGameBuffer {
    BGSSaveLoadFormHeader* Header;
    TESForm* pForm;
};

struct BGSSaveLoadFormHeader {
    uint8_t data[16];
};

struct TESObjectREFR {
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);
    uint8_t padding[0x108];
};

struct Hazard : TESObjectREFR {
    uint64_t hHazardDBHandle;
    BSPointerHandleValue hOwnerActor;
    float fAge;
    float fLifetime;
    float fTargetTimer;
    float fRadius;
    float fMagnitude;
    TESForm* pHazard;
    uint8_t padding2[0x10];
    unsigned int uiFlags;
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer); // src: PC_PDB_2019 0x140fbbb30
};

void Hazard::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) // src: PC_PDB_2019 0x140fbbb30
{
    BGSSaveGameBuffer* buffer = 0;
    if (&DAT_f4d_fold) { buffer = apSaveGameBuffer; }
    TESObjectREFR_SaveGame(this, apSaveGameBuffer);
    buffer->WriteFloat(fAge);
    buffer->WriteFloat(fLifetime);
    buffer->WriteFloat(fTargetTimer);
    buffer->WriteFloat(fRadius);
    buffer->WriteFloat(fMagnitude);
    buffer->WriteUInt(uiFlags);
    buffer->SaveFormID(pHazard, 0);

    BSPointerHandleValue handle = hOwnerActor;
    NiPointerActor pointer;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(&handle, &pointer);
    Actor* owner = pointer.ptr;
    buffer->SaveFormID(owner, 0);
    if (owner) {
        owner->refObj.DecRefCount();
    }
}
}   // namespace ns_Hazard_SaveGame

// @f4 0x140fbbcc0  game/ai/combat/Hazard.cpp:955
namespace ns_Hazard_LoadGame {
class BGSHazard : public TESForm
{
};

struct LoadSource;

void BGSLoadGameBuffer_LoadDataEndian(LoadSource* a_source, void* a_buffer, unsigned int a_size, unsigned int a_elementSize);
bool BGSLoadGameBuffer_LoadFormID(LoadSource* a_source, unsigned int* a_formID);
TESForm* TESForm_GetFormByNumericID(unsigned int a_formID);
void BGSLoadGameBuffer_LoadFormID_Actor_BSUntypedPointerHandle_21_5(LoadSource* a_source, void* a_data);

// Reads a form ID and looks the form up as the wanted type.
template <class T>
inline void LoadFormPointer(LoadSource* a_source, T** a_form)
{
	unsigned int formID = 0;
	BGSLoadGameBuffer_LoadFormID(a_source, &formID);
	*a_form = dynamic_cast<T*>(TESForm_GetFormByNumericID(formID));
}

struct Hazard;

void TESObjectREFR_LoadGame(Hazard* a_record, LoadSource* a_source);

// The base part (loaded by TESObjectREFR_LoadGame) to +0x118, then a part loaded last, six values and the hazard form.
struct Hazard
{
	uint64_t   unk000, unk008, unk010, unk018, unk020, unk028, unk030, unk038;  // 000-03F
	uint64_t   unk040, unk048, unk050, unk058, unk060, unk068, unk070, unk078;  // 040-07F
	uint64_t   unk080, unk088, unk090, unk098, unk0A0, unk0A8, unk0B0, unk0B8;  // 080-0BF
	uint64_t   unk0C0, unk0C8, unk0D0, unk0D8, unk0E0, unk0E8, unk0F0, unk0F8;  // 0C0-0FF
	uint64_t   unk100, unk108, unk110;                                          // 100-117
	uint32_t   hOwnerActor;   // 118
	uint32_t   fAge;  // 11C
	uint32_t   fLifetime;  // 120
	uint32_t   fTargetTimer;  // 124
	uint32_t   fRadius;  // 128
	uint32_t   fMagnitude;  // 12C
	BGSHazard* pHazard;    // 130
	uint64_t   spLight;      // 138
	uint64_t   hSound;      // 140
	uint32_t   uiFlags;  // 148

	void Hazard_LoadGame(LoadSource* a_source);
};

void Hazard::Hazard_LoadGame(LoadSource* apLoadGameBuffer)
{
	TESObjectREFR_LoadGame(this, apLoadGameBuffer);
	BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &fAge, 4, 4);
	BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &fLifetime, 4, 4);
	BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &fTargetTimer, 4, 4);
	BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &fRadius, 4, 4);
	BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &fMagnitude, 4, 4);
	BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &uiFlags, 4, 4);
	LoadFormPointer(apLoadGameBuffer, &pHazard);
	BGSLoadGameBuffer_LoadFormID_Actor_BSUntypedPointerHandle_21_5(apLoadGameBuffer, &hOwnerActor);
}
}   // namespace ns_Hazard_LoadGame

// @f4 0x140fbbdd0  game/ai/combat/Hazard.cpp:971
namespace ns_Hazard_FinishLoadGame {
class Hazard;

class Hazard
{

public:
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
	virtual void Predestroy();
	virtual void PreModelLoaderQueueing();
	virtual void V76();
	virtual void V77();
	virtual void IsTalking();
	virtual void ForceEditorLocation();
	virtual void Update3DPosition();
	virtual void UpdateSoundCallBack();
	virtual void SetDialoguewithPlayer();
	virtual void AddDynamicIdleCRC();
	virtual void GetPreviousDynamicIdleCRCS();
	virtual void GetFullLODRef();
	virtual void SetFullLODRef();
	virtual void GetSequencer();
	virtual void QCanUpdateSync();
	virtual void GetAllowPromoteToPersistent();
	virtual void DoesFloat();
	virtual void CheckForCurrentAliasPackage();
	virtual void GetCurrentScene();
	virtual void SetCurrentScene();
	virtual void UpdateInDialogue();
	virtual void GetExclusiveBranch();
	virtual void SetExclusiveBranch();
	virtual void StopCurrentDialogue();
	virtual void FadeCurrentDialogue();
	virtual void PauseCurrentDialogue();
	virtual void ResumeCurrentDialogue();
	virtual void SetActorCause();
	virtual void GetActorCause();
	virtual void GetActorWidthOrRefDiameter();
	virtual void GetActorHeightOrRefBound();
	virtual void GetStartingAngle();
	virtual void GetStartingLocation();
	virtual void SetStartingPosition();
	virtual void UpdateRefLight();
	virtual void RemoveItem();
	virtual void AddWornOutfitImpl();
	virtual void AddWornItem();
	virtual void V112();
	virtual void V113();
	virtual void SetEquipStateLocked();
	virtual void SendContainerChangedEvent();
	virtual void UnequipArmorFromSlot();
	virtual void RemoveAllObjectsWorn();
	virtual void PostRemoveWornObject();
	virtual void Set3DUpdateFlag();
	virtual void ClearAll3DUpdateFlags();
	virtual void AdjustItemWeight();
	virtual void AddObjecttoContainer();
	virtual void GetLookingAtLocation();
	virtual void GetMagicCaster();
	virtual void GetMagicTarget();
	virtual void IsChild();
	virtual void GetTemplateActorBase();
	virtual void SetTemplateActorBase();
	virtual void GetFaceNodeSkinned();
	virtual void GetFaceNode();
	virtual void ClampToGround();
	virtual void DetachHavok();
	virtual void InitHavok();
	virtual void Load3D();
	virtual void Release3DRelatedData();
	char pad08[0x8];
	unsigned int iFormFlags;
};

extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_Hazard;
extern unsigned __int64 TaskQueueInterface_pInstance;
void Hazard_Manager_Add(unsigned __int64, Hazard*);
void TaskQueueInterface_QueueAttachHazardLight(unsigned __int64, Hazard*);
void Hazard_StartSounds(Hazard*);

void Hazard_FinishLoadGame(Hazard* apThis)
{
	Hazard_Manager_Add(BSTSingletonSDMBase_pinstanceS_Hazard, apThis);
	unsigned int u102 = apThis->iFormFlags;
	if (!((unsigned char)(u102 >> 0xb) & 1))
	{
	if (!((unsigned char)(u102 >> 5) & 1))
	{
	TaskQueueInterface_QueueAttachHazardLight(TaskQueueInterface_pInstance, apThis);
	Hazard_StartSounds(apThis);
	return;
	}
	}
	apThis->Release3DRelatedData();
}
}   // namespace ns_Hazard_FinishLoadGame

// @f4 0x140fbbe30  game/ai/combat/Hazard.cpp:991
namespace ns_Hazard_Revert {
extern int BSUntypedPointerHandle_21_5_hNull;  // a global value each hazard starts from (read once per reset)

// src: modding community (Gamebryo NiRefObject: reference count at +8, DeleteThis is vtable slot 1)
class NiLight {
public:
    virtual ~NiLight();
    virtual void DeleteThis();

    volatile long refCount;  // 08
};

// src: modding community (Gamebryo NiPointer: assignment releases the old object)
struct HazardRefPointer {
    NiLight* object;

    HazardRefPointer& operator=(NiLight* other)
    {
        if (object != other) {
            if (other) {
                _InterlockedIncrement(&other->refCount);
            }
            NiLight* old = object;
            object = other;
            if (old && _InterlockedDecrement(&old->refCount) == 0) {
                old->DeleteThis();
            }
        }
        return *this;
    }
};

// src: RTTI (.?AVHazard@@, a TESObjectREFR); fields from this function
struct Hazard {
    uint8_t unk000[0x118];
    int hOwnerActor;                  // 118
    uint32_t unk11C[4];          // 11C
    uint32_t fMagnitude;             // 12C
    uint8_t unk130[8];
    HazardRefPointer spLight;     // 138 (a reference-counted pointer)
    uint8_t unk140[8];           // 140
    uint32_t uiFlags;             // 148
};

void TESObjectREFR_Revert(Hazard* hazard);  // the same slot of the base reference class
void BSSoundHandle_Stop(void* field);         // resets the member at +0x140

// src: RTTI (slot 21 of Hazard's vtable); the function's name is not known. It runs the base reference's version,
// then clears the hazard's own state: the value at +0x118 from a global, the block at +0x11C, the counter at +0x148,
// the reference-counted pointer at +0x138, and the member at +0x140.
void Hazard_Revert(Hazard* hazard)
{
    TESObjectREFR_Revert(hazard);
    hazard->hOwnerActor = BSUntypedPointerHandle_21_5_hNull;
    hazard->unk11C[0] = 0;
    hazard->unk11C[1] = 0;
    hazard->unk11C[2] = 0;
    hazard->unk11C[3] = 0;
    hazard->fMagnitude = 0;
    hazard->uiFlags = 0;
    hazard->spLight = 0;
    BSSoundHandle_Stop(hazard->unk140);
}
}   // namespace ns_Hazard_Revert

// @f4 0x140fbbea0  game/ai/combat/Hazard.cpp:1011
extern void* FixedStrings_strEndAnim; // the watched object

struct Hazard_ProcessEvent_Event
{
    uint64_t unk00;
    void*    source; // 0x08
};

// Reasoned: an event sink: flags this object when the event comes from the watched object; continues.
struct Hazard_ProcessEvent_Sink
{
    int32_t Hazard_ProcessEvent(const Hazard_ProcessEvent_Event* event);

    uint8_t  unk000[0x110];
    uint32_t flags; // 0x110
};

int32_t Hazard_ProcessEvent_Sink::Hazard_ProcessEvent(const Hazard_ProcessEvent_Event* event)
{
    if (event->source == FixedStrings_strEndAnim)
        flags |= 2;
    return 0;
}

// @f4 0x140fbbec0  game/ai/combat/Hazard.cpp:358
namespace ns_Hazard_SetActorCause {
// Sets the hazard's actor cause: its owner becomes the cause's actor (the null handle without a cause), then the cause is set as on any reference.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// Handles after CommonLibF4 BSPointerHandle.h.

class BSUntypedPointerHandle
{
public:
    uint32_t _handle;
};

template <class T>
class BSPointerHandle
{
public:
    BSPointerHandle& operator=(BSPointerHandle other)
    {
        _handle = other._handle;
        return *this;
    }

    BSUntypedPointerHandle _handle;
};

typedef BSPointerHandle<Actor> ActorHandle;

extern ActorHandle BSUntypedPointerHandle_21_5_hNull;   // the null handle

// src: RTTI (ActorCause); the actor field is named in our own words
class ActorCause
{
public:
    ActorHandle actor;   // 000
};

// src: RTTI (TESObjectREFR)
class TESObjectREFR
{
public:
    virtual ~TESObjectREFR();
    void SetActorCause(ActorCause* cause);   // TESObjectREFR's SetActorCause (src: CommonLibF4 TESObjectREFRs.h, slot 65)
};

// src: RTTI (Hazard); ownerActor after CommonLibF4 TESObjectREFRs.h
class Hazard : public TESObjectREFR
{
public:
    void SetActorCause(ActorCause* cause);

    unsigned char unknown008[0x110];
    ActorHandle ownerActor;   // 118
};

void Hazard::SetActorCause(ActorCause* apActorCause)
{
    if (apActorCause)
        ownerActor = apActorCause->actor;
    else
        ownerActor = BSUntypedPointerHandle_21_5_hNull;
    TESObjectREFR::SetActorCause(apActorCause);
}
}   // namespace ns_Hazard_SetActorCause

// @f4 0x140fbbef0  game/ai/combat/Hazard.cpp:884
namespace ns_Hazard_AttachLight {
// src: PC_PDB_2019 0x140fbbef0

class NiAVObject {
public:
    virtual void Unk0();
    virtual void DeleteThis();
    volatile long refCount;
    uint8_t pad[8];
};
extern "C" NiAVObject* TESObjectLIGH_GenDynamic(void* self, void* refr, void* parent, bool a, bool b, bool c, void* light, float f, bool d);

class BGSHazard;
class Hazard {
public:
    virtual void v0();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void v5();
    virtual void v6();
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
    virtual void v50();
    virtual void v51();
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
    virtual void Predestroy();
    virtual void PreModelLoaderQueueing();
    virtual void v76();
    virtual void v77();
    virtual void IsTalking();
    virtual void ForceEditorLocation();
    virtual void Update3DPosition();
    virtual void UpdateSoundCallBack();
    virtual void SetDialoguewithPlayer();
    virtual void AddDynamicIdleCRC();
    virtual void GetPreviousDynamicIdleCRCS();
    virtual void GetFullLODRef();
    virtual void SetFullLODRef();
    virtual void GetSequencer();
    virtual void QCanUpdateSync();
    virtual void GetAllowPromoteToPersistent();
    virtual void DoesFloat();
    virtual void CheckForCurrentAliasPackage();
    virtual void GetCurrentScene();
    virtual void SetCurrentScene();
    virtual void UpdateInDialogue();
    virtual void GetExclusiveBranch();
    virtual void SetExclusiveBranch();
    virtual void StopCurrentDialogue();
    virtual void FadeCurrentDialogue();
    virtual void PauseCurrentDialogue();
    virtual void ResumeCurrentDialogue();
    virtual void SetActorCause();
    virtual void GetActorCause();
    virtual void GetActorWidthOrRefDiameter();
    virtual void GetActorHeightOrRefBound();
    virtual void GetStartingAngle();
    virtual void GetStartingLocation();
    virtual void SetStartingPosition();
    virtual void UpdateRefLight();
    virtual void RemoveItem();
    virtual void AddWornOutfitImpl();
    virtual void AddWornItem();
    virtual void v112();
    virtual void v113();
    virtual void SetEquipStateLocked();
    virtual void SendContainerChangedEvent();
    virtual void UnequipArmorFromSlot();
    virtual void RemoveAllObjectsWorn();
    virtual void PostRemoveWornObject();
    virtual void Set3DUpdateFlag();
    virtual void ClearAll3DUpdateFlags();
    virtual void AdjustItemWeight();
    virtual void AddObjecttoContainer();
    virtual void GetLookingAtLocation();
    virtual void GetMagicCaster();
    virtual void GetMagicTarget();
    virtual void IsChild();
    virtual void GetTemplateActorBase();
    virtual void SetTemplateActorBase();
    virtual void GetFaceNodeSkinned();
    virtual void GetFaceNode();
    virtual void ClampToGround();
    virtual void DetachHavok();
    virtual void InitHavok();
    virtual void Load3D();
    virtual void Release3DRelatedData();
    virtual void Set3D();
    virtual void ShouldBackgroundClone();
    virtual void IsReadyForAttach();
    virtual void v139();
    virtual NiAVObject* GetLight();
    uint8_t pad[0x128];
    BGSHazard* pHazard;
    NiAVObject* spLight_m_pObject;
    void AttachLight();
};

void Hazard::AttachLight()
{
    NiAVObject* obj = GetLight();
    if (obj == nullptr) return;
    void* lightdata = *(void**)((uint8_t*)pHazard + 0xe0);
    if (lightdata == nullptr) return;
    NiAVObject* result = TESObjectLIGH_GenDynamic(lightdata, this, obj, true, true, false, nullptr, 0.0f, false);
    NiAVObject* old = spLight_m_pObject;
    if (old != result) {
        if (result) _InterlockedIncrement(&result->refCount);
        spLight_m_pObject = result;
        if (old) {
            if (_InterlockedDecrement(&old->refCount) == 0) {
                void* ovt = *(void**)old;
                ((void (*)(NiAVObject*))((void**)ovt)[1])(old);
            }
        }
    }
}
}   // namespace ns_Hazard_AttachLight

// @f4 0x140fbbf90  game/ai/combat/Hazard.cpp:908
namespace ns_Hazard_UpdateLight {
struct ControllerOwner;
struct TimedTarget;
struct Hazard;

void TESObjectLIGH_Update_NiPointer(void* handler, TimedTarget** target, Hazard* controller, float delta);
void TaskQueueInterface_QueueDetachHazardLight(void* manager, Hazard* controller);

extern void* TaskQueueInterface_pInstance;

// Owner object: only the handler pointer at +0xE0 is used here.
struct ControllerOwner {
    void* Handler() const { return *(void* const*)(this + 0xE0); }
};

// Target object: only the countdown at +0x144 is used here.
struct TimedTarget {
    float& Remaining() { return *(float*)(this + 0x144); }
};

// Controller: owner at +0x130, target at +0x138, flags at +0x148.
struct Hazard {
    ControllerOwner* Owner() const { return *(ControllerOwner* const*)(this + 0x130); }
    TimedTarget** TargetSlot() { return (TimedTarget**)(this + 0x138); }
    uint8_t Flags() const { return *((const uint8_t*)this + 0x148); }

    void Hazard_UpdateLight(float delta);
};

// Counts the target's timer down while bit 0 is set and notifies the manager when it runs out; otherwise hands
// the target to the owner's handler.
void Hazard::Hazard_UpdateLight(float afDelta)
{
    TimedTarget** slot = TargetSlot();
    TimedTarget* target = *slot;
    if (target) {
        if (Flags() & 1) {
            float remaining = target->Remaining() - afDelta;
            if (!(remaining > 0.0f))
                TaskQueueInterface_QueueDetachHazardLight(TaskQueueInterface_pInstance, this);
            else
                target->Remaining() = remaining;
            return;
        }
        void* handler = Owner()->Handler();
        if (handler)
            TESObjectLIGH_Update_NiPointer(handler, slot, this, afDelta);
    }
}
}   // namespace ns_Hazard_UpdateLight

// @f4 0x140fbc000  game/ai/combat/Hazard.cpp:896
extern "C" void* BSShaderManager_St;
extern "C" void ShadowSceneNode_RemoveLight_NiLight(void* a, void* b);

struct Cls {
    uint8_t unk00[0x138];
    void* ptr138;
};

struct Vtable {
    void* slot0;
    void (*dtor)(void*);
};

struct RefCounted {
    Vtable* vtable;
    volatile long refCount;
};

extern "C" void Hazard_DetachLight(Cls* self)
{
    void* p = self->ptr138;
    if (p != nullptr) {
        ShadowSceneNode_RemoveLight_NiLight(BSShaderManager_St, p);
        RefCounted* q = static_cast<RefCounted*>(self->ptr138);
        if (q != nullptr) {
            self->ptr138 = nullptr;
            if (_InterlockedDecrement(&q->refCount) == 0) {
                q->vtable->dtor(q);
            }
        }
    }
}

// @f4 0x140fbc060  game/ai/combat/Hazard.cpp:1035


extern uint64_t BSTSingletonSDMBase_pinstanceS_TESDataHandler;

bool TESDataHandler_IsFormIDCreated(void* registry, int index);

bool Hazard::IsEditorCreated()
{
    return !TESDataHandler_IsFormIDCreated((void*)BSTSingletonSDMBase_pinstanceS_TESDataHandler, *(int *)&(this)->iFormID);
}


// @f4 0x140fbc090  game/ai/combat/Hazard.cpp:370
extern uint64_t BSTSingletonSDMBase_pinstanceS_TESDataHandler;

bool TESDataHandler_IsFormIDCreated(void* registry, int index);

bool Hazard_IsPermanent(void* object)
{
    return !TESDataHandler_IsFormIDCreated((void*)BSTSingletonSDMBase_pinstanceS_TESDataHandler, *(int *)&((fields::Hazard *)object)->iFormID);
}

// @f4 0x140fbc120  game/ai/combat/Hazard.cpp:603
namespace ns_Hazard_HandleInitializeHazard3D {

struct Hazard;
struct BGSHazard;
struct Object3;
struct Object5;

struct Hazard
{
    void* m0; // +0x0
    uint8_t pad8[0xb0];
    Hazard* pParentCell; // +0xb8
    uint8_t padc0[0x10];
    float data_Location_x; // +0xd0
    float data_Location_y; // +0xd4
    float data_Location_z; // +0xd8
    uint8_t paddc[0x54];
    BGSHazard* pHazard; // +0x130
    uint8_t pad138[0x10];
    unsigned int uiFlags; // +0x148
    void HandleInitializeHazard3D();
};

struct BGSHazard
{
    uint8_t pad0[0x14];
    unsigned int iFormID; // +0x14
};

struct Object3
{
    uint8_t pad0[0x60];
    float m60; // +0x60
    float m64; // +0x64
    float m68; // +0x68
};

struct Object5
{
    uint8_t pad0[0x360];
    unsigned int m360; // +0x360
};

struct Point
{
    float x; // +0x0
    float y; // +0x4
    float z; // +0x8
};

struct UpdateData
{
    float m0; // +0x0
    uint8_t pad4[0x4];
    void* m8; // +0x8
    void* m10; // +0x10
    int m18; // +0x18
};

struct PickData
{
    uint8_t pad0[0xc0];
    hkReferencedObject* mc0; // +0xc0
    uint64_t mc8; // +0xc8
    uint8_t pad[0x10];
};

extern Object5* pSaveLoadGame;
extern __m128 hkVector4fComparison_maskToComparison_4_Hazard;
extern __m128 hkVector4fComparison_maskToComparison_8_Hazard;
extern __m128 hkVector4fComparison_maskToComparison_16_Hazard;
extern float fHazardDropMaxDistance_uValue_str;
extern float fHk2BSScaleSC_Hazard;
extern void* tes_2;
extern void* TaskQueueInterface_pInstance;

void* TES_AttachModel(void*, Hazard*, Hazard*, int, bool, void*);
void* TES_Pick(void*, void*);
void* bhkPickData_ctor_NiPoint3(void*, int, void*, void*);
BGSHazard* BGSHazard_GetData(void*);
void* TESObjectREFR_SetLocationOnReference(void*, void*);
void* TaskQueueInterface_QueueAttachHazardLight(void*, Hazard*);
void Hazard_StartSounds(Hazard*);
void* NiAVObject_Update(void*, void*);
bool bhkPickData_HasHit(void*);

static inline float Reduce(__m128 v, __m128 mask)
{
    __m128 a = _mm_and_ps(v, mask);
    a = _mm_or_ps(_mm_shuffle_ps(a, a, 0x4e), a);
    a = _mm_or_ps(_mm_shuffle_ps(a, a, 0xb1), a);
    return _mm_cvtss_f32(a);
}

static inline void ReleaseRef(hkReferencedObject* obj)
{
    if (obj->getMemorySizeAndFlags() != 0)
    {
        hkUint32* addr = (hkUint32*)((uint8_t*)obj + 8);
        hkUint32 oldVal, newVal;
        do
        {
            oldVal = *addr;
            newVal = (oldVal & 0xFFFF0000) | (((oldVal & 0xFFFF) - 1) & 0xFFFF);
        } while (!hkAtomic::compareAndSwap<hkUint32>(addr, oldVal, newVal));
        if ((newVal & 0xFFFF) == 0)
        {
            void** vt = *(void***)obj;
            ((void (*)(hkReferencedObject*))vt[3])(obj);
        }
    }
}

typedef Object3* (*Get3DFn)(Hazard*);

void Hazard::HandleInitializeHazard3D()
{
    uiFlags |= 4;
    Hazard* cell = pParentCell;
    Object3* p3D = ((Get3DFn)(*(void***)this)[0x8c])(this);
    if (cell == 0 || p3D == 0)
    {
        return;
    }
    BGSHazard* pData = BGSHazard_GetData(pHazard);
    if (((uint8_t)(pData->iFormID >> 4) & 1) != 0)
    {
        Point location;
        location.x = data_Location_x;
        location.y = data_Location_y;
        location.z = data_Location_z;
        Point from;
        from.x = location.x;
        from.y = location.y;
        from.z = location.z + 32.0f;
        Point to;
        to.x = location.x;
        to.y = location.y;
        to.z = location.z - fHazardDropMaxDistance_uValue_str;
        PickData pd;
        bhkPickData_ctor_NiPoint3(&pd, 0x60000, &from, &to);
        pd.mc8 = 0x22802;
        TES_Pick(tes_2, &pd);
        if (bhkPickData_HasHit(&pd))
        {
            __m128 hit = *(const __m128*)((const uint8_t*)&pd + 0x60);
            location.x = Reduce(hit, hkVector4fComparison_maskToComparison_4_Hazard) * fHk2BSScaleSC_Hazard;
            location.y = Reduce(hit, hkVector4fComparison_maskToComparison_8_Hazard) * fHk2BSScaleSC_Hazard;
            location.z = Reduce(hit, hkVector4fComparison_maskToComparison_16_Hazard) * fHk2BSScaleSC_Hazard;
            TESObjectREFR_SetLocationOnReference(this, &location);
            p3D->m60 = location.x;
            p3D->m64 = location.y;
            (&p3D->m68)[0] = location.z;
            UpdateData update;
            update.m0 = 0.0f;
            update.m8 = 0;
            update.m10 = 0;
            update.m18 = 0;
            NiAVObject_Update(p3D, &update);
        }
        if (pd.mc0 != 0)
        {
            ReleaseRef(pd.mc0);
        }
    }
    TES_AttachModel(tes_2, this, cell, 0, false, 0);
    TaskQueueInterface_QueueAttachHazardLight(TaskQueueInterface_pInstance, this);
    if (((uint8_t)(pSaveLoadGame->m360 >> 1) & 1) == 0)
    {
        Hazard_StartSounds(this);
    }
}
}   // namespace ns_Hazard_HandleInitializeHazard3D

// @f4 0x140fbc430  game/ai/combat/Hazard.cpp:1023
namespace ns_Hazard_OnAddCellPerformQueueReference {
class Hazard;

bool Hazard_OnAddCellPerformQueueReference(const Hazard*)
{
    return false;
}
}   // namespace ns_Hazard_OnAddCellPerformQueueReference

// @f4 0x140fbc440  game/ai/combat/Hazard.cpp:843
namespace ns_Hazard_StartSounds {

struct BGSSoundDescriptorForm {
    uint8_t unk00[0x20];
    void* unk20;
};

struct NiAVObject {
    uint8_t unk00[0xa0];
    void* unkA0;
};

struct BGSHazard {
    uint8_t unk00[0xf0];
    BGSSoundDescriptorForm* Data_pSound;
};

struct Hazard {
    uint8_t unk00[0x130];
    BGSHazard* pHazard;
    uint8_t unk138[8];
    BSSoundHandle hSound;
    void StartSounds();
};
void BSSoundHandle_Stop(void**);
NiAVObject* TESObjectREFR_Get3D(Hazard* context);
void* BSAudioManager_QInstance();
float BSAudioManager_GetListenerDistance(void* context, void* value);
void BSAudioManager_GetSoundHandle(void* context, BSSoundHandle* buffer, void* field, float value, int count, uint64_t flags);
void BSSoundHandle_SetObjectToFollow(BSSoundHandle* buffer, NiAVObject* result);
void BSSoundHandle_Play(BSSoundHandle* buffer);

void Hazard::StartSounds()
{
    BSSoundHandle_Stop((void**)&hSound);

    BGSHazard* source = pHazard;
    if (!source)
        return;

    BGSSoundDescriptorForm* sub = source->Data_pSound;
    if (!sub)
        return;

    NiAVObject* result = TESObjectREFR_Get3D(this);

    float value;
    if (result) {
        value = BSAudioManager_GetListenerDistance(BSAudioManager_QInstance(), &result->unkA0);
    } else {
        value = 0.0f;
    }

    BSAudioManager_GetSoundHandle(BSAudioManager_QInstance(), &hSound, &sub->unk20, value, 0x10, 0);

    if (result)
        BSSoundHandle_SetObjectToFollow(&hSound, result);

    BSSoundHandle_Play(&hSound);
}
}   // namespace ns_Hazard_StartSounds

// @f4 0x140fbc540  game/ai/combat/Hazard.cpp:828
namespace ns_Hazard_FindTargets {
struct NiRefObject
{
    virtual ~NiRefObject();
    virtual void DeleteThis();

    volatile long packedCount;

    void Release()
    {
        if ((_InterlockedDecrement(&packedCount) & 0x3ff) == 0)
            DeleteThis();
    }
};

struct Reference
{
    uint8_t formHeader[0x20];
    NiRefObject count;
};

struct QueryTemplate;
struct QueryManager;
struct QuerySink;

struct QueryFlags
{
    uint8_t formHeader[0x14];
    uint8_t flags;
};

struct Hazard
{
    uint8_t objectHeader[0x118];
    uint32_t hOwnerActor;
    uint8_t referenceState[0xc];
    float fRadius;
    QueryTemplate* pHazard;
    void FindTargets();
};

extern float fBSUnitsPerFoot_uValue_str;
extern QueryManager* BSTSingletonSDMBase_pinstanceS_ProcessLists;
extern QuerySink hPlayer_2;

bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(const uint32_t& handle, Reference** reference) throw();
QueryFlags* BGSHazard_GetData(QueryTemplate* queryTemplate);

struct ResolvedReference
{
    Reference* pointer;

    ResolvedReference() : pointer(0) {}
    ~ResolvedReference()
    {
        if (pointer)
            pointer->count.Release();
    }
};

struct SearchQuery
{
    Reference* reference;
    Hazard* origin;
    float radius;
    float radiusSquared;

    explicit SearchQuery(Hazard* source) : reference(0), origin(source), radiusSquared(0.0f)
    {
        if (source)
        {
            radius = fBSUnitsPerFoot_uValue_str * source->fRadius;
            radiusSquared = radius * radius;

            uint32_t handle = source->hOwnerActor;
            ResolvedReference resolved;
            BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(handle, &resolved.pointer);
            reference = resolved.pointer;
        }
    }
};

void ProcessLists_ForHighProcessArray_FindTargetsHighProcessVisitor(QueryManager* manager, SearchQuery& query);
void FindTargetsHighProcessVisitor_operator_call(SearchQuery& query, QuerySink* sink);

void Hazard::FindTargets()
{
    SearchQuery visitor(this);
    if ((BGSHazard_GetData(pHazard)->flags & 1) == 0)
        ProcessLists_ForHighProcessArray_FindTargetsHighProcessVisitor(BSTSingletonSDMBase_pinstanceS_ProcessLists, visitor);
    FindTargetsHighProcessVisitor_operator_call(visitor, &hPlayer_2);
}
}   // namespace ns_Hazard_FindTargets

// @f4 0x140fbc610  game/ai/combat/Hazard.cpp:556
namespace ns_Hazard_GetHazardArtReady {
// addr: 0x140fbc610
// src: public PC_PDB_2019 0x140fbc610

struct HazardArtEntry {
    char pad00[0xc];
    uint32_t uiFlags;
};

struct Hazard {
    virtual void vf000(); virtual void GetFormComponentType(); virtual void InitializeDataComponent(); virtual void ClearDataComponent();
    virtual void InitComponent(); virtual void vf005(); virtual void vf006(); virtual void InitializeData();
    virtual void ClearData(); virtual void Load(); virtual void LoadPartial(); virtual void LoadEdit();
    virtual void CreateDuplicateForm(); virtual void AddChange(); virtual void RemoveChange(); virtual void FindInFileFast();
    virtual void CheckSaveGame(); virtual void SaveGame(); virtual void LoadGame(); virtual void InitLoadGame();
    virtual void FinishLoadGame(); virtual void Revert(); virtual void InitItemImpl(); virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile(); virtual void GetSavedFormType(); virtual void GetFormDetailedString(); virtual void GetKnown();
    virtual void GetRandomAnim(); virtual void GetPlayable(); virtual void IsHeadingMarker(); virtual void IsHeadtrackMarker();
    virtual void GetDangerous(); virtual void QHasCurrents(); virtual void GetObstacle(); virtual void QIsLODLandObject();
    virtual void GetOnLocalMap(); virtual void GetMustUpdate(); virtual void SetOnLocalMap(); virtual void GetIgnoredBySandbox();
    virtual void SetDelete(); virtual void SetAltered(); virtual void SaveObjectBound(); virtual void LoadObjectBound();
    virtual void SavePreviewTransform(); virtual void LoadPreviewTransform(); virtual void IsBoundObject(); virtual void IsObject();
    virtual void IsMagicItem(); virtual void IsWater(); virtual void vf050(); virtual void vf051();
    virtual void GetRefCount(); virtual void GetTextForParsedSubTag(); virtual void Copy(); virtual void BelongsInGroup();
    virtual void CreateGroupData(); virtual void GetFormEditorIDLength(); virtual void GetFormEditorID(); virtual void SetFormEditorID();
    virtual void IsParentForm(); virtual void IsParentFormTree(); virtual void IsFormTypeChild(); virtual void LoopingActivate();
    virtual void Activate(); virtual void SetFormID(); virtual void GetObjectTypeName(); virtual void QAvailableInGame();
    virtual void GetObjectTemplate(); virtual void GetPreviewTransform(); virtual void GetSoundTagComponent(); virtual void GetFilledSlots();
    virtual void GetFilledSlotsImpl(); virtual void GetDesirability(); virtual void Predestroy(); virtual void PreModelLoaderQueueing();
    virtual void vf076(); virtual void vf077(); virtual void IsTalking(); virtual void ForceEditorLocation();
    virtual void Update3DPosition(); virtual void UpdateSoundCallBack(); virtual void SetDialoguewithPlayer(); virtual void AddDynamicIdleCRC();
    virtual void GetPreviousDynamicIdleCRCS(); virtual void GetFullLODRef(); virtual void SetFullLODRef(); virtual void GetSequencer();
    virtual void QCanUpdateSync(); virtual void GetAllowPromoteToPersistent(); virtual void DoesFloat(); virtual void CheckForCurrentAliasPackage();
    virtual void GetCurrentScene(); virtual void SetCurrentScene(); virtual void UpdateInDialogue(); virtual void GetExclusiveBranch();
    virtual void SetExclusiveBranch(); virtual void StopCurrentDialogue(); virtual void FadeCurrentDialogue(); virtual void PauseCurrentDialogue();
    virtual void ResumeCurrentDialogue(); virtual void SetActorCause(); virtual void GetActorCause(); virtual void GetActorWidthOrRefDiameter();
    virtual void GetActorHeightOrRefBound(); virtual void GetStartingAngle(); virtual void GetStartingLocation(); virtual void SetStartingPosition();
    virtual void UpdateRefLight(); virtual void RemoveItem(); virtual void AddWornOutfitImpl(); virtual void AddWornItem();
    virtual void vf112(); virtual void vf113(); virtual void SetEquipStateLocked(); virtual void SendContainerChangedEvent();
    virtual void UnequipArmorFromSlot(); virtual void RemoveAllObjectsWorn(); virtual void PostRemoveWornObject(); virtual void Set3DUpdateFlag();
    virtual void ClearAll3DUpdateFlags(); virtual void AdjustItemWeight(); virtual void AddObjecttoContainer(); virtual void GetLookingAtLocation();
    virtual void GetMagicCaster(); virtual void GetMagicTarget(); virtual void IsChild(); virtual void GetTemplateActorBase();
    virtual void SetTemplateActorBase(); virtual void GetFaceNodeSkinned(); virtual void GetFaceNode(); virtual void ClampToGround();
    virtual void DetachHavok(); virtual void InitHavok();
    virtual void Load3D(bool bBackgroundLoading);
    virtual void Release3DRelatedData(); virtual void Set3D(); virtual void ShouldBackgroundClone(); virtual void IsReadyForAttach();
    virtual void vf139();
    virtual void* Get3D();

    char pad008[0x110 - 0x8];
    HazardArtEntry* spArt;

    bool IsArtLoaded()
    {
        HazardArtEntry* pEntry = spArt;
        if (pEntry) {
            uint32_t state = pEntry->uiFlags & 0x70000000u;
            return state == 0x30000000u || state == 0x40000000u;
        }
        return false;
    }

    bool GetHazardArtReady();
};

bool Hazard::GetHazardArtReady()
{
    if (spArt && !Get3D()) {
        if (!IsArtLoaded()) {
            return false;
        }
        Load3D(false);
    }
    return true;
}

extern "C" bool Hazard_GetHazardArtReady(Hazard* self) { return self->GetHazardArtReady(); }
}   // namespace ns_Hazard_GetHazardArtReady

// @f4 0x140fbc680  game/ai/combat/Hazard.cpp:399
namespace ns_Hazard_KillNow {
extern char FixedStrings_strStopEffect;
extern float fHazardMaxWaitTime_uValue_str;

struct IAnimationGraphManagerHolder {
	virtual void Dummy0();
	virtual bool Query(const void* key);
};

struct BSSoundHandle {
	void BSSoundHandle_Stop();
};

struct Hazard {
	char pad0[0x48];
	IAnimationGraphManagerHolder provider;
	char pad1[0x11c - 0x50];
	float fAge;
	float fLifetime;
	char pad2[0x140 - 0x124];
	BSSoundHandle sub;
	char pad3[0x148 - 0x141];
	uint32_t uiFlags;

	bool IsFirst() const { return (uiFlags & 1) != 0; }
	bool IsSecond() const { return (uiFlags >> 1) & 1; }
	void Hazard_KillNow();
};

void Hazard::Hazard_KillNow()
{
	if (!IsFirst() && !IsSecond()) {
		sub.BSSoundHandle_Stop();
		if (provider.Query(&FixedStrings_strStopEffect)) {
			uiFlags |= 1;
			float value = fHazardMaxWaitTime_uValue_str;
			fAge = 0.0f;
			fLifetime = value;
		} else {
			uiFlags |= 2;
		}
	}
}
}   // namespace ns_Hazard_KillNow

// @f4 0x140fbc700  game/ai/combat/Hazard.cpp:579
namespace ns_Hazard_CheckInit3D {
// src: PC_PDB_2019 0x140fbc700 (Hazard::CheckInit3D, Game/AI/Combat/Hazard.cpp)

class TESObjectCELL;
class Hazard;

class TES
{
public:
    bool IsCellLoaded(TESObjectCELL* pCell, bool bIgnoreBuffered);
};

class TaskQueueInterface
{
public:
    void QueueInitializeHazard3D(Hazard* pHazard);
};

extern TES* tes_2;
extern TaskQueueInterface* TaskQueueInterface_pInstance;

namespace BSModelDB
{
    struct Entry
    {
        unsigned char pad[0xc];
        unsigned int uiCtrl;

        bool IsLoaded() const
        {
            unsigned int uiState = uiCtrl & 0x70000000;
            return uiState == 0x30000000 || uiState == 0x40000000;
        }
    };
}

class TESObjectREFR
{
public:
    virtual void VirtualSlot00();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();
    virtual void VirtualSlot45();
    virtual void VirtualSlot46();
    virtual void VirtualSlot47();
    virtual void VirtualSlot48();
    virtual void VirtualSlot49();
    virtual void VirtualSlot50();
    virtual void VirtualSlot51();
    virtual void VirtualSlot52();
    virtual void VirtualSlot53();
    virtual void VirtualSlot54();
    virtual void VirtualSlot55();
    virtual void VirtualSlot56();
    virtual void VirtualSlot57();
    virtual void VirtualSlot58();
    virtual void VirtualSlot59();
    virtual void VirtualSlot60();
    virtual void VirtualSlot61();
    virtual void VirtualSlot62();
    virtual void VirtualSlot63();
    virtual void VirtualSlot64();
    virtual void VirtualSlot65();
    virtual void VirtualSlot66();
    virtual void VirtualSlot67();
    virtual void VirtualSlot68();
    virtual void VirtualSlot69();
    virtual void VirtualSlot70();
    virtual void VirtualSlot71();
    virtual void VirtualSlot72();
    virtual void VirtualSlot73();
    virtual void VirtualSlot74();
    virtual void VirtualSlot75();
    virtual void VirtualSlot76();
    virtual void VirtualSlot77();
    virtual void VirtualSlot78();
    virtual void VirtualSlot79();
    virtual void VirtualSlot80();
    virtual void VirtualSlot81();
    virtual void VirtualSlot82();
    virtual void VirtualSlot83();
    virtual void VirtualSlot84();
    virtual void VirtualSlot85();
    virtual void VirtualSlot86();
    virtual void VirtualSlot87();
    virtual void VirtualSlot88();
    virtual void VirtualSlot89();
    virtual void VirtualSlot90();
    virtual void VirtualSlot91();
    virtual void VirtualSlot92();
    virtual void VirtualSlot93();
    virtual void VirtualSlot94();
    virtual void VirtualSlot95();
    virtual void VirtualSlot96();
    virtual void VirtualSlot97();
    virtual void VirtualSlot98();
    virtual void VirtualSlot99();
    virtual void VirtualSlot100();
    virtual void VirtualSlot101();
    virtual void VirtualSlot102();
    virtual void VirtualSlot103();
    virtual void VirtualSlot104();
    virtual void VirtualSlot105();
    virtual void VirtualSlot106();
    virtual void VirtualSlot107();
    virtual void VirtualSlot108();
    virtual void VirtualSlot109();
    virtual void VirtualSlot110();
    virtual void VirtualSlot111();
    virtual void VirtualSlot112();
    virtual void VirtualSlot113();
    virtual void VirtualSlot114();
    virtual void VirtualSlot115();
    virtual void VirtualSlot116();
    virtual void VirtualSlot117();
    virtual void VirtualSlot118();
    virtual void VirtualSlot119();
    virtual void VirtualSlot120();
    virtual void VirtualSlot121();
    virtual void VirtualSlot122();
    virtual void VirtualSlot123();
    virtual void VirtualSlot124();
    virtual void VirtualSlot125();
    virtual void VirtualSlot126();
    virtual void VirtualSlot127();
    virtual void VirtualSlot128();
    virtual void VirtualSlot129();
    virtual void VirtualSlot130();
    virtual void VirtualSlot131();
    virtual void VirtualSlot132();
    virtual void VirtualSlot133();
    virtual NiAVObject* Load3D(bool bBackgroundLoading);
    virtual void VirtualSlot135();
    virtual void VirtualSlot136();
    virtual void VirtualSlot137();
    virtual void VirtualSlot138();
    virtual void VirtualSlot139();
    virtual NiAVObject* Get3D() const;

    unsigned char unk08[0xb8 - 0x8];
    TESObjectCELL* parentCell;
};

class Hazard : public TESObjectREFR
{
public:
    bool CheckInit3D();
    bool IsFlagSet(unsigned int uiBit) const { return (uiFlags >> uiBit) & 1; }

    unsigned char unkC0[0x110 - 0xc0];
    BSModelDB::Entry* hHazardDBHandle;
    unsigned char unk118[0x148 - 0x118];
    unsigned int uiFlags;
};

bool Hazard::CheckInit3D()
{
    TESObjectCELL* pCell = parentCell;
    if (hHazardDBHandle && !Get3D())
    {
        if (!hHazardDBHandle || !hHazardDBHandle->IsLoaded())
            return false;
        Load3D(false);
    }
    if (!pCell || !tes_2->IsCellLoaded(pCell, false))
        return false;

    bool bInited = IsFlagSet(2);
    NiAVObject* p3D = Get3D();
    if (!bInited && p3D && !IsFlagSet(4))
    {
        TaskQueueInterface_pInstance->QueueInitializeHazard3D(this);
        uiFlags |= 0x10;
    }
    return bInited;
}
}   // namespace ns_Hazard_CheckInit3D

// @f4 0x140fbc7e0  game/ai/combat/Hazard.cpp:433
namespace ns_GetTimeSinceLastSpawn {
extern "C" {
    float ProcessLists_GetSystemTimeClock(void* param);
}

extern "C" void* BSTSingletonSDMBase_pinstanceS_ProcessLists;
extern "C" float fLastSpawnTime;

float GetTimeSinceLastSpawn()
{
    float res = ProcessLists_GetSystemTimeClock(BSTSingletonSDMBase_pinstanceS_ProcessLists);
    res -= fLastSpawnTime;
    return res;
}
}   // namespace ns_GetTimeSinceLastSpawn

// @f4 0x140fbc810  game/ai/combat/Hazard.cpp:440
namespace ns_SetLastSpawnTime {
float ProcessLists_GetSystemTimeClock(uint64_t, uint64_t, uint64_t, uint64_t);

extern uint64_t BSTSingletonSDMBase_pinstanceS_ProcessLists;
extern float fLastSpawnTime;

float SetLastSpawnTime(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    const uint64_t value1 = BSTSingletonSDMBase_pinstanceS_ProcessLists;
    const float systemTimeClock = ProcessLists_GetSystemTimeClock(value1, arg2, arg3, arg4);
    fLastSpawnTime = systemTimeClock;
    return systemTimeClock;
}
}   // namespace ns_SetLastSpawnTime

// @f4 0x140fbc840  game/ai/combat/Hazard.cpp:449
namespace ns_PerformRadiusCheck {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>, BSPointerHandle)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : uiBits(arHandle.uiBits) {}

    unsigned int uiBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle kHandle;
};

// src: modding community (BSTArray over the shared allocator and base)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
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

    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(data) + size); }

    template <class F>
    BSContainer::ForEachResult ForEach(F& arFunctor)
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        for (iterator it = begin(), itEnd = end(); it != itEnd; ++it)
        {
            eResult = arFunctor(*it);
            if (eResult != BSContainer::Continue)
                break;
        }
        return eResult;
    }
};

class BGSHazard;

// src: PC_PDB_2019 (Hazard::Manager by name; its layout here is only what this function reads: the handles of the
// placed hazards at 0x08)
class Hazard
{
public:
    class Manager
    {
    public:
        void* unknown_0000;
        BSTArray<BSPointerHandle<Hazard> > Hazards;   // 0x08
    };
};

// Hazard::Manager's instance pointer (pinstanceS).
// Q14: __restrict lets the array's size load move above the store of the visitor's result, as in the game
extern Hazard::Manager* __restrict BSTSingletonSDMBase_pinstanceS_Hazard;


namespace
{
    // src: PC_PDB_2019 (RadiusCheckVisitor: notes whether a placed hazard of the same kind is within its radius)
    class RadiusCheckVisitor
    {
    public:
        RadiusCheckVisitor(const SpawnData& arSpawnData) : rSpawnData(arSpawnData), bFound(false) {}
        BSContainer::ForEachResult operator()(BSPointerHandle<Hazard> aHazard);

        const SpawnData& rSpawnData;   // 0x00
        bool bFound;                   // 0x08
    };

    // src: PC_PDB_2019 0x140fbc840
    bool PerformRadiusCheck(const SpawnData& arSpawnData)
    {
        if (arSpawnData.pActorCause && !arSpawnData.bIgnoreRadiusCheck)
        {
            RadiusCheckVisitor visitor(arSpawnData);
            BSTSingletonSDMBase_pinstanceS_Hazard->Hazards.ForEach(visitor);
            return visitor.bFound;
        }
        return false;
    }
}
}   // namespace ns_PerformRadiusCheck

// @f4 0x140fbc8f0  bsmain/BSQueuedResourceCollection.h:216
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool Hazard_lambda_775c0392_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *appObject, *apValue);
	return false;
}

// @f4 0x140fbc970  bsmain/BSQueuedResourceCollection.h:216
namespace ns_Hazard_lambda_d5b7ebda_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool Hazard_lambda_d5b7ebda_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_Hazard_lambda_d5b7ebda_operator_call

// @f4 0x140fbc9f0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_Hazard_lambda_eaf2eac6_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool Hazard_lambda_eaf2eac6_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_Hazard_lambda_eaf2eac6_operator_call

// @f4 0x140fbca80  bsmain/BSQueuedResourceCollection.h:251
namespace ns_Hazard_lambda_cf73f06b_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool Hazard_lambda_cf73f06b_operator_call(void* context, Entry** aHandle)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    Entry* entry = *aHandle;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace ns_Hazard_lambda_cf73f06b_operator_call

// @f4 0x140fbcad0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_Hazard_lambda_cf73f06b_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool Hazard_lambda_cf73f06b_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_Hazard_lambda_cf73f06b_helper_func_cdecl

// @f4 0x140fbcb50  bsmain/BSQueuedResourceCollection.h:251
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool Hazard_lambda_c159825e_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, handle);
    return true;
}

// @f4 0x140fbcb70  bsmain/BSQueuedResourceCollection.h:251
namespace ns_Hazard_lambda_c159825e_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* owner, void* entry);

bool Hazard_lambda_c159825e_helper_func_cdecl(void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_Hazard_lambda_c159825e_helper_func_cdecl

// @f4 0x140fbcbc0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_Hazard_lambda_f83d6735_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool Hazard_lambda_f83d6735_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_Hazard_lambda_f83d6735_operator_call

// @f4 0x140fbcc10  bsmain/BSQueuedResourceCollection.h:251
namespace ns_Hazard_lambda_f83d6735_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool Hazard_lambda_f83d6735_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_Hazard_lambda_f83d6735_helper_func_cdecl

// @f4 0x140fbcce0  bscore/bstarrayalg.h:197
namespace ns_Find_BSPointerHandle_Hazard_BSUntypedPointerHandle_Hazard {
class Hazard : public TESObjectREFR {};
template<unsigned IndexBits, unsigned AgeBits>
struct BSUntypedPointerHandle {
    unsigned value;
};
template<class T, class Handle>
struct BSPointerHandle : Handle {
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& other) { value = other.value; }
};
typedef BSPointerHandle<Hazard, BSUntypedPointerHandle<21,5> > HazardHandle;
extern HazardHandle BSUntypedPointerHandle_21_5_hNull;
extern HazardHandle BSPointerHandleManagerInterface_Hazard_HandleManager_CreateHandle(Hazard* apPtr);

static inline HazardHandle GetHandle(Hazard* ptr) {
    if (!(ptr->m_uiRefCount & 0x3ff))
        return BSUntypedPointerHandle_21_5_hNull;
    return BSPointerHandleManagerInterface_Hazard_HandleManager_CreateHandle(ptr);
}
template<class T, class U> struct ArrayEqualFunctor {
    bool operator()(T handle, U ptr) const {
        return (ptr && GetHandle(ptr).value == handle.value) ||
               (!ptr && handle.value == BSUntypedPointerHandle_21_5_hNull.value);
    }
};
template<class T, class F, class A, class U>
unsigned Find(const BSTArray<T,A>&, const U&, unsigned, const F&);
typedef ArrayEqualFunctor<HazardHandle, Hazard*> HazardEqual;
template<>
// src: PC_PDB_2019 0x140fbcce0
unsigned Find<HazardHandle, HazardEqual, BSTArrayHeapAllocator, Hazard*>(
    const BSTArray<HazardHandle,BSTArrayHeapAllocator>& arArray, Hazard* const& arValue,
    unsigned aiStartIndex, const HazardEqual& arFunctor)
{
    unsigned found = -1;
    unsigned size = arArray.size;
    for (unsigned i = aiStartIndex; i < size && found == -1; ++i)
        if (arFunctor(static_cast<const HazardHandle*>(arArray.data)[i], arValue))
            found = i;
    return found;
}
}   // namespace ns_Find_BSPointerHandle_Hazard_BSUntypedPointerHandle_Hazard

// @f4 0x140fbcda0  bscore/bstarrayalg.h:197
namespace ns_Find_BSPointerHandle_Hazard_BSUntypedPointerHandle_Hazard_2 {
// Linear search of a dynamic array for a 32-bit key, returning its index or -1.
// src: reasoned name (shape found on 530 template instantiations)

struct Arr : BSTArrayHeapAllocator, BSTArrayBase {};

int Find_Hazard(const Arr* arArray, const uint32_t* arValue, uint32_t aiStartIndex)
{
    int index = -1;
    for (uint32_t i = aiStartIndex; i < arArray->size && index == -1; ++i) {
        if (((const uint32_t*)arArray->data)[i] == *arValue)
            index = i;
    }
    return index;
}
}   // namespace ns_Find_BSPointerHandle_Hazard_BSUntypedPointerHandle_Hazard_2

// @f4 0x140fbce00  bscore/BSTArray.h:676
namespace ns_BSTArray_ForEach_CheckHazardLimitVisitor {
class CheckHazardLimitVisitor
{
public:
    uint32_t CheckHazardLimitVisitor_operator_call(uint32_t* value);
};

class ValueArray
{
public:
    uint32_t BSTArray_ForEach_CheckHazardLimitVisitor(CheckHazardLimitVisitor* visitor);

    uint32_t* data;
    uint8_t unknown008[0x8];
    uint32_t count;
};

uint32_t ValueArray::BSTArray_ForEach_CheckHazardLimitVisitor(CheckHazardLimitVisitor* functor)
{
    uint32_t result = 1;
    uint32_t* begin = count == 0 ? 0 : data;
    uint32_t* end = count == 0 ? 0 : data + count;
    for (uint32_t* element = begin; element != end; ++element)
    {
        uint32_t value = *element;
        result = functor->CheckHazardLimitVisitor_operator_call(&value);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_CheckHazardLimitVisitor

// @f4 0x140fbce90  bscore/BSTArray.h:676
namespace ns_BSTArray_ForEach_RadiusCheckVisitor {
class RadiusCheckVisitor
{
public:
    uint32_t RadiusCheckVisitor_operator_call(uint32_t* value);
};

class ValueArray
{
public:
    uint32_t BSTArray_ForEach_RadiusCheckVisitor(RadiusCheckVisitor* visitor);

    uint32_t* data;
    uint8_t unknown008[0x8];
    uint32_t count;
};

uint32_t ValueArray::BSTArray_ForEach_RadiusCheckVisitor(RadiusCheckVisitor* functor)
{
    uint32_t result = 1;
    uint32_t* begin = count == 0 ? 0 : data;
    uint32_t* end = count == 0 ? 0 : data + count;
    for (uint32_t* element = begin; element != end; ++element)
    {
        uint32_t value = *element;
        result = functor->RadiusCheckVisitor_operator_call(&value);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_RadiusCheckVisitor

// @f4 0x140fbd1c0  bscore/bstarrayalg.h:305
// IsInArray_Hazard: reports whether an array of 32-bit values contains a_item.

struct UIntArray
{
    bool IsInArray_Hazard(const uint32_t& a_item) const;

    uint32_t* data;
    unsigned int capacity;
    unsigned int pad0c;
    unsigned int size;
};

bool UIntArray::IsInArray_Hazard(const uint32_t& a_item) const
{
    unsigned int count = size;
    int found = -1;
    for (unsigned int i = 0; i < count && found == -1; ++i) {
        if (data[i] == a_item) {
            found = i;
        }
    }
    return found != -1;
}

// @f4 0x140fbd220  bscore/bstarrayalg.h:310
// src: REASONED reports whether an entry has a matching key.
bool ContainsDwordKeyAt0Stride4(const BSTArrayHeapAllocator* entries, const uint32_t* key) {
    const auto* base = reinterpret_cast<const BSTArrayBase*>(entries + 1);
    uint32_t result = UINT32_MAX;
    for (uint32_t i = 0; i < base->size && result == UINT32_MAX; ++i) {
        const uint32_t* data = static_cast<const uint32_t*>(entries->data);
        if (data[static_cast<size_t>(i) * 1 + 0] == *key) {
            result = i;
        }
    }
    return result != UINT32_MAX;
}

// @f4 0x140fbd280  game/savegame/buffers/BGSLoadGameBuffer.h:123
namespace ns_BGSLoadGameBuffer_LoadFormID_BGSHazard {
// src: RTTI
class BGSHazard : public TESForm {
};

struct Reader;
bool BGSLoadGameBuffer_LoadFormID(Reader* reader, uint32_t* formID);
TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// Reads a form id and resolves it to a BGSHazard; returns whether the read worked.
bool BGSLoadGameBuffer_LoadFormID_BGSHazard(Reader* reader, BGSHazard** out)
{
    uint32_t formID = 0;
    bool result = BGSLoadGameBuffer_LoadFormID(reader, &formID);
    *out = dynamic_cast<BGSHazard*>(TESForm_GetFormByNumericID(formID));
    return result;
}
}   // namespace ns_BGSLoadGameBuffer_LoadFormID_BGSHazard

// @f4 0x140fbd400  bscore/bstarrayalg.h:184
namespace ns_ArrayEqualFunctor_operator_call_Hazard {
// The part of a handle-bearing object this comparison inspects.  src: reasoned
// name (BSHandleRefObject and its handle word)
struct HandleRefObject {
    unsigned char pad00[0x28];
    uint32_t handleBits;             // 0x28
};

// The handle value that means "no object".  src: modded community
extern "C" uint32_t BSUntypedPointerHandle_21_5_hNull;

// Gets the object's handle, creating one when it does not have it yet.
// src: reasoned name (handle get-or-create)
extern "C" void BSPointerHandleManagerInterface_Hazard_HandleManager_CreateHandle(uint32_t* apHandle, HandleRefObject* apObject);

// Compares a stored handle with the handle of the given object.  src: reasoned
// name (handle equality test)
bool ArrayEqualFunctor_operator_call_Hazard(void* unused, const uint32_t* value, HandleRefObject** arTwo)
{
    (void)unused;

    uint32_t stored = *value;
    HandleRefObject* object = *arTwo;

    if (object) {
        uint32_t handle;
        if ((object->handleBits & 0x3ff) == 0)
            handle = BSUntypedPointerHandle_21_5_hNull;
        else
            BSPointerHandleManagerInterface_Hazard_HandleManager_CreateHandle(&handle, object);

        if (handle == stored)
            goto pass;
    } else if (stored == BSUntypedPointerHandle_21_5_hNull) {
        // A null object only matches the "no object" handle.
        goto pass;
    }

    return false;

pass:
    return true;
}
}   // namespace ns_ArrayEqualFunctor_operator_call_Hazard

// @f4 0x140fbd460  game/ai/combat/Hazard.cpp:208
namespace ns_CheckHazardLimitVisitor_operator_call {
// src: PC_PDB_2019 0x140fbd460

class Hazard;

template <int N, int M>
class BSUntypedPointerHandle {};


struct RefObj {
    void** m_vtable;             // +0x00
    volatile long m_refCount;    // +0x08
};

class BGSHazard;
class Hazard {
public:
    uint8_t pad0[0x20];
    RefObj m_refObj;             // +0x20
    uint8_t pad1[0x118 - 0x30];
    int hOwnerActor_iBits;                   // +0x118
    float fAge;                 // +0x11c
    uint8_t pad2[0x130 - 0x120];
    BGSHazard* pHazard;                 // +0x130
    uint8_t pad3[0x148 - 0x138];
    unsigned int uiFlags;          // +0x148
};

template <class T>
class NiPointer {
public:
    T* m_pObject;
    NiPointer() throw() : m_pObject(0) {}
    ~NiPointer() throw() {}
    operator T*() const throw() { return m_pObject; }
};

static inline void releaseHazard(Hazard* p) throw() {
    RefObj* rc = (RefObj*)((char*)p + 0x20);
    long prev = _InterlockedExchangeAdd(&rc->m_refCount, -1);
    if (((prev - 1) & 0x3ff) == 0) {
        typedef void (*ReleaseFn)(RefObj*) throw();
        ((ReleaseFn)rc->m_vtable[1])(rc);
    }
}

template <class T, class M>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle,
                                NiPointer<T>& aOut) throw();
};

struct HolderTarget {
    int m_0;                     // +0x00
};

struct Holder {
    void* m_0;                   // +0x00
    uint8_t pad0[0x38 - 0x08];
    HolderTarget* m_38;          // +0x38
};

class CheckHazardLimitVisitor {
public:
    Holder* m_holder;            // +0x00
    Hazard* m_bestHazard;        // +0x08
    int m_count;                 // +0x10
};

int CheckHazardLimitVisitor_operator_call(CheckHazardLimitVisitor* self,
                  BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5> >& ahHazard)
{
    NiPointer<Hazard> sphazard;
    BSPointerHandleManagerInterface<Hazard, HandleManager>::GetSmartPointer(ahHazard, sphazard);

    Hazard* hazard = sphazard.m_pObject;
    if (hazard) {
        Holder* holder = self->m_holder;
        HolderTarget* target = holder->m_38;
        if (target &&
            target->m_0 == hazard->hOwnerActor_iBits &&
            hazard->pHazard == holder->m_0) {
            bool bit = ((hazard->uiFlags >> 3) & 1) != 0;
            if (!bit) {
                Hazard* best = self->m_bestHazard;
                ++self->m_count;
                if (!best || hazard->fAge > best->fAge)
                    self->m_bestHazard = hazard;
            }
        }
        releaseHazard(hazard);
    }
    return BSContainer::Continue;
}
}   // namespace ns_CheckHazardLimitVisitor_operator_call

// @f4 0x140fbd760  game/ai/combat/Hazard.cpp:244
namespace ns_RadiusCheckVisitor_operator_call {
struct NiRefObject
{
    void* __vftable;             // +0x00
    volatile long m_uiRefCount;  // +0x08
};

struct BGSHazard;
struct Hazard;

struct BSPointerHandle_Hazard
{
    unsigned int iBits;
};

struct BSPointerHandleSmartPointer_Hazard
{
    Hazard* m_pObject;
};

struct BSPointerHandle_Actor
{
    unsigned int iBits;
};

struct ActorCause
{
    BSPointerHandle_Actor hActor;  // +0x00
};

struct SpawnData
{
    BGSHazard* pHazard;      // +0x00
    TESObjectCELL* pCell;             // +0x08
    NiPoint3 Location;       // +0x10
    NiPoint3 ImpactNormal;   // +0x1c
    NiPoint3 ForwardVector;  // +0x28
    char pad_34[4];          // +0x34
    ActorCause* pActorCause; // +0x38
};

struct Hazard
{
    char pad_00[0x20];                  // +0x00
    NiRefObject BSHandleRefObject;      // +0x20
    char pad_30[0xA0];                  // +0x30
    NiPoint3 data_Location;             // +0xd0
    char pad_dc[0x3C];                  // +0xdc
    BSPointerHandle_Actor hOwnerActor;  // +0x118
    char pad_11c[0xC];                  // +0x11c
    float fRadius;                      // +0x128
    char pad_12c[4];                    // +0x12c
    BGSHazard* pHazard;                 // +0x130
};

struct RadiusCheckVisitor
{
    const SpawnData* pSpawnData;  // +0x00
    bool bResult;                 // +0x08
};

extern float fBSUnitsPerFoot_uValue_str;
extern float fHazardSpacingMult_uValue_str;

// BSPointerHandleManagerInterface<Hazard,HandleManager>::GetSmartPointer  // src: PDB 1.10.155
extern "C" void BSPointerHandleManagerInterface_Hazard_HandleManager_GetSmartPointer(const BSPointerHandle_Hazard* handle, BSPointerHandleSmartPointer_Hazard* spRef);

int RadiusCheckVisitor_operator_call(RadiusCheckVisitor* visitor, const BSPointerHandle_Hazard* ahHazard)
{
    BSPointerHandleSmartPointer_Hazard sphazard;
    int result = 1;

    sphazard.m_pObject = nullptr;
    BSPointerHandleManagerInterface_Hazard_HandleManager_GetSmartPointer(ahHazard, &sphazard);
    Hazard* hazard = sphazard.m_pObject;
    if (hazard != nullptr)
    {
        const SpawnData* spawn = visitor->pSpawnData;
        ActorCause* cause = spawn->pActorCause;
        if (cause != nullptr
            && hazard->hOwnerActor.iBits == cause->hActor.iBits
            && hazard->pHazard == spawn->pHazard)
        {
            float dx = spawn->Location.x - hazard->data_Location.x;
            float threshold =
                (fBSUnitsPerFoot_uValue_str * hazard->fRadius) * (fBSUnitsPerFoot_uValue_str * hazard->fRadius) * fHazardSpacingMult_uValue_str;
            float dy = spawn->Location.y - hazard->data_Location.y;
            float dz = spawn->Location.z - hazard->data_Location.z;
            float distSquared = (dy * dy + dx * dx) + dz * dz;
            if (!(distSquared >= threshold))
            {
                visitor->bResult = true;
                result = 0;
            }
        }

        NiRefObject* refObj = &hazard->BSHandleRefObject;
        if ((_InterlockedDecrement(&refObj->m_uiRefCount) & 0x3FF) == 0)
        {
            void** vtable = (void**)refObj->__vftable;
            ((void(__fastcall*)(void*))vtable[1])(refObj);
        }
    }
    return result;
}
}   // namespace ns_RadiusCheckVisitor_operator_call

// @f4 0x140fbd8a0
namespace ns_Hazard_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Hazard;

void Hazard_dtor(Hazard* object);  // Hazard's destructor

// src: RTTI (slot 0 of Hazard's vtable, .?AVHazard@@: its scalar deleting destructor, written out). Destroys the object and
// returns its (aligned) memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(Hazard* object, unsigned int flags)
{
    Hazard_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, true);
    }
    return object;
}
}   // namespace ns_Hazard_scalar_deleting_dtor

// @f4 0x140fbd900  bscore/BSTArray.inl:584
struct UInt32Array
{
	BSTArrayHeapAllocator allocator;
	BSTArrayBase base;

	__forceinline uint32_t PushBack(const uint32_t& item)
	{
		BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
		uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(uint32_t));
		if (index != 0xFFFFFFFF)
			new (&static_cast<uint32_t*>(allocator.data)[index]) uint32_t(item);
		return index;
	}
};

// Appends one value to the array, growing it through the heap allocator when needed; returns the new index.
uint32_t BSTArray_Add_Hazard(UInt32Array* array, const uint32_t* value)
{
	return array->PushBack(*value);
}

// @f4 0x140fbd960  bsmain/bspointerhandlemanager.h:383
namespace ns_BSPointerHandleManagerInterface_Hazard_HandleManager_Destroy {
extern "C" void BSReadWriteLock_LockForWrite(void* lock);
extern "C" void BSReadWriteLock_UnlockWrite(void* lock);

struct NiRefObject {
    union {
        volatile long refCountRaw;
        struct {
            uint32_t refCount : 10;
            uint32_t flags : 22;
        };
    };
    virtual ~NiRefObject();
    virtual void Destroy();
};

struct PoolEntry {
    uint32_t next : 21;
    uint32_t gen : 5;
    uint32_t valid : 1;
    uint32_t pad : 5;
    NiRefObject* obj;
};

struct Handle {
    uint32_t value;
    void Release();
};

extern "C" uint32_t BSPointerHandleManager_BSUntypedPointerHandle_21_5_iFreeListHead;
extern "C" volatile uint32_t BSPointerHandleManager_BSUntypedPointerHandle_21_5_iFreeListTail;
extern "C" uint64_t BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;
extern "C" PoolEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// Releases a pooled handle and pushes its slot onto the free list under the pool write lock.
// src: reasoned name
void Handle::Release() {
    if (value != 0) {
        BSReadWriteLock_LockForWrite(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
        uint32_t h = value;
        uint32_t idx = h & 0x1fffff;
        PoolEntry* entry = &BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[idx];
        if (entry->valid && ((entry->gen ^ (h >> 21)) & 0x1f) == 0) {
            entry->obj->flags = 0;
            NiRefObject* obj = entry->obj;
            if (obj) {
                entry->obj = NULL;
                if ((_InterlockedDecrement(&obj->refCountRaw) & 0x3ff) == 0) {
                    obj->Destroy();
                }
            }
            entry->valid = 0;
            if (BSPointerHandleManager_BSUntypedPointerHandle_21_5_iFreeListTail == 0xffffffffu) {
                BSPointerHandleManager_BSUntypedPointerHandle_21_5_iFreeListHead = idx;
            } else {
                BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[BSPointerHandleManager_BSUntypedPointerHandle_21_5_iFreeListTail].next = idx;
            }
            entry->next = idx;
            BSPointerHandleManager_BSUntypedPointerHandle_21_5_iFreeListTail = idx;
        }
        value = 0;
        BSReadWriteLock_UnlockWrite(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
    }
}
}   // namespace ns_BSPointerHandleManagerInterface_Hazard_HandleManager_Destroy

// @f4 0x140fbda60  shared/tesforms/objects/BGSHazard.h:179
struct BGSHazard_IsFlagSet_Data
{
    uint8_t  unk00[0x14];
    uint32_t flags; // 0x14
};

// Reasoned: whether any of the mask's flags are set in this object's data.
struct BGSHazard_IsFlagSet_Object
{
    BGSHazard_IsFlagSet_Data* BGSHazard_GetData();
    bool BGSHazard_IsFlagSet(uint32_t mask);
};

bool BGSHazard_IsFlagSet_Object::BGSHazard_IsFlagSet(uint32_t mask)
{
    return (BGSHazard_GetData()->flags & mask) != 0;
}

// @f4 0x140fbda90  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_Hazard {
struct BSPointerHandleHazardBSUntypedPointerHandle215;  // BSPointerHandle<Hazard,BSUntypedPointerHandle<21,5>>

// BSTArray<BSPointerHandle<Hazard,BSUntypedPointerHandle<21,5>>, BSTArrayHeapAllocator>
struct BSPointerHandleHazardBSUntypedPointerHandle215Array : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSPointerHandleHazardBSUntypedPointerHandle215Array::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, 4  /* sizeof(BSPointerHandle<Hazard,BSUntypedPointerHandle<21,5>>) */);
}
}   // namespace ns_BSTArray_MoveItems_Hazard

// @f4 0x140fbdc00  bscore/BSTArray.inl:1146
void BSTArray_RemoveFast_Hazard(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 4);
    array->elements.size -= count;
}

// @f4 0x142ab5380  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_Hazard {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_Hazard();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_Hazard() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_Hazard);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_Hazard

// @f4 0x142ab53b0  bsmain/bspointerhandlemanager.h:614
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_Hazard()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142ab53c0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_Hazard {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_Hazard();

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_Hazard()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_Hazard);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_Hazard

// @f4 0x142ab53d0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_Hazard {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_Hazard();

void init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_Hazard()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_Hazard);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_Hazard

// @f4 0x142ab53e0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_Hazard {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_Hazard();

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_Hazard()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_Hazard);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_Hazard

// @f4 0x142ab53f0  bsresource/bsresourcestreamer.h:162
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_Hazard();

void init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_Hazard()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_Hazard);
}

// @f4 0x142ab5400  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_Hazard {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_Hazard();

void init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_Hazard()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_Hazard);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_Hazard

// @f4 0x142ab5410  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_Hazard {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_Hazard();

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_Hazard()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_Hazard);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_Hazard

// @f4 0x142ab5420  bscore/bscoremath.h:47
namespace ns_init_DEG_15_Hazard {
extern float DEG_1_Hazard;
extern float DEG_15_Hazard;

// Derives one global setting from another at startup.
void init_DEG_15_Hazard()
{
    DEG_15_Hazard = DEG_1_Hazard * 15.0f;
}
}   // namespace ns_init_DEG_15_Hazard

// @f4 0x142ab5440  bscore/bscoremath.h:44
extern float DEG_TO_RAD_Hazard;
extern float DEG_1_Hazard;

void init_DEG_1_Hazard()
{
    DEG_1_Hazard = DEG_TO_RAD_Hazard;
}

// @f4 0x142ab5460  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_Hazard[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_Hazard()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_Hazard, 0);
}

// @f4 0x142ab54d0  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_Hazard {
extern float fHk2BSScaleSC_Hazard;
extern float fBS2HkScaleSC_Hazard;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_Hazard()
{
    fBS2HkScaleSC_Hazard = 1.0f / fHk2BSScaleSC_Hazard;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_Hazard

// @f4 0x142ab54f0  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_Hazard {
extern float DEG_15_Hazard;
extern float fMaxAngleToConsiderForwardC_Hazard;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_Hazard()
{
    fMaxAngleToConsiderForwardC_Hazard = DEG_15_Hazard;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_Hazard

// @f4 0x142ab5510  bspathfinding/MovementDefines.h:205
extern float DEG_1_Hazard;
extern float fSmallAngleS_Hazard;

void init_Movement_Constants_fSmallAngleS_Hazard()
{
    fSmallAngleS_Hazard = DEG_1_Hazard;
}

// @f4 0x142ab5530  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_Hazard {
extern float DEG_1_Hazard;
extern float fSmallAngleSpeedS_Hazard;

void init_Movement_Constants_fSmallAngleSpeedS_Hazard()
{
    fSmallAngleSpeedS_Hazard = DEG_1_Hazard;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_Hazard

// @f4 0x142ab5550  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_Hazard {
extern float fBS2HkScaleSC_Hazard;
extern float vBS2HkScaleSC_Hazard;
extern float vBS2HkScaleSC_m128_f32_1_Hazard;
extern float vBS2HkScaleSC_m128_f32_2_Hazard;

// Fills three global settings from one at startup.
void init_bhkConvert_vBS2HkScaleSC_Hazard()
{
    vBS2HkScaleSC_Hazard = fBS2HkScaleSC_Hazard;
    vBS2HkScaleSC_m128_f32_1_Hazard = fBS2HkScaleSC_Hazard;
    vBS2HkScaleSC_m128_f32_2_Hazard = fBS2HkScaleSC_Hazard;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_Hazard

// @f4 0x142ab5580  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_Hazard {
extern float fHk2BSScaleSC_Hazard;
extern float vHk2BSScaleSC_Hazard;
extern float vHk2BSScaleSC_m128_f32_1_Hazard;
extern float vHk2BSScaleSC_m128_f32_2_Hazard;

// Fills three global settings from one at startup.
void init_bhkConvert_vHk2BSScaleSC_Hazard()
{
    vHk2BSScaleSC_Hazard = fHk2BSScaleSC_Hazard;
    vHk2BSScaleSC_m128_f32_1_Hazard = fHk2BSScaleSC_Hazard;
    vHk2BSScaleSC_m128_f32_2_Hazard = fHk2BSScaleSC_Hazard;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_Hazard

// @f4 0x142be8890
// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[0x200000];

// At exit: release every entry of the handle table, last to first.
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_Hazard()
{
    int32_t i = 0x200000 - 1;
    HandleEntry* entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject + 0x200000;
    for (; i >= 0; --i)
    {
        --entry;
        HandleRefObject* object = entry->object;
        if (object != NULL && (_InterlockedDecrement(&object->refCount) & 0x3ff) == 0)
        {
            object->DeleteThis();
        }
    }
}

// @f4 0x142be88f0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_Hazard {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_Hazard()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_Hazard

// @f4 0x142be8900
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_Hazard {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_Hazard()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_Hazard

// @f4 0x142be8910
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_Hazard {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_Hazard()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_Hazard

// @f4 0x142be8920
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_Hazard()
{
}

// @f4 0x142be8930
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_Hazard {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_Hazard()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_Hazard

// @f4 0x142be8940
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_Hazard {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_Hazard()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_Hazard
