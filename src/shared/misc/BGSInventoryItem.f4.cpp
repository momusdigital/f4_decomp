// Functions of shared/misc/BGSInventoryItem in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSExtraData.h"
#include "BSReadWriteLock.h"
#include "TESForm.h"
#include <intrin.h>
#include <new>
#include <stdint.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <utility>
#include <cstdint>
#include "shared/HandleManager.h"
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"
#include "BaseFormComponent.h"
#include "BSScrapArray.h"
#include "types/BGSLoadFormBuffer.h"
#include "types/TBO_InstanceData.h"
#include "types/BaseExtraList.h"
#include "types/TESObjectCELL.h"
#include "types/LOADED_REF_DATA.h"
#include "types/ExtraDataList.h"
#include "types/BGSEquipSlot.h"
#include "enums/BSContainer.h"

// @f4 0x1401a5bb0  shared/misc/BGSInventoryItem.cpp:828
namespace ns_BGSInventoryItem_Stack_InitLoadGame {
class TESBoundObject;
struct BSTSmartPointerIntrusiveRefCount;

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    // An empty handle; with a constructor of its own the handle is returned through memory, as the game does.
    BSPointerHandle() {}

    bool operator!=(const BSPointerHandle& arHandle) const { return m_handle.m_handle != arHandle.m_handle.m_handle; }

    Handle m_handle;
};

class TESObjectREFR;

// src: reasoned name (the handle that stands for no reference, kept by the game as a data object of its own)
extern BSPointerHandle<TESObjectREFR> BSUntypedPointerHandle_21_5_hNull;


// src: reasoned name (holds a read lock on a BSReadWriteLock for its scope)
class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;     // 00
};


// src: PC_PDB_2019 (ExtraInstanceData; extra data type 0xba)
// src: modding-community layout (the base object, then the instance data)
class ExtraInstanceData : public BSExtraData
{
public:
    const TESBoundObject* pBaseObject;  // 18
    TBO_InstanceData* spInstanceData;   // 20
};


// src: PC_PDB_2019 (ExtraDataList)
// src: modding-community layout (reference count at 00, the list at 08, its lock at 20)
class ExtraDataList
{
public:
    // src: PC_PDB_2019 0x14008b620
    BSPointerHandle<TESObjectREFR> GetOriginalReferenceHandle() const;
    // src: PC_PDB_2019 0x14008a4c0
    void SetInstanceData(TBO_InstanceData* apInstanceData, const TESBoundObject* apObject);
    // src: PC_PDB_2019 0x1400a1000
    void InitLoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

    // src: reasoned name (finds extra data of one type while holding the list's read lock)
    BSExtraData* GetExtraDataLocked(uint8_t aeType)
    {
        BSAutoReadLock lock(&kExtraRWLock);
        return kExtraData.GetExtraData(aeType);
    }

    uint32_t uiRefCount;            // 00
    BaseExtraList kExtraData;       // 08
    BSReadWriteLock kExtraRWLock;   // 20
};

// src: PC_PDB_2019 (BSTSmartPointer<ExtraDataList,BSTSmartPointerIntrusiveRefCount>)
template <class T, class RefCount>
class BSTSmartPointer
{
public:
    // src: PC_PDB_2019 0x1401251b0
    const BSTSmartPointer& operator=(T* apObject);

    T* operator->() const { return pObject; }

    T* pObject;     // 00
};


// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20, then the base sub-objects listed below)
class BGSInventoryList;
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    // src: RTTI (further base sub-objects, each one virtual table pointer)
    void* activeGraphIfInactiveEventSink;   // 30  BSTEventSink<BSActiveGraphIfInactiveEvent>
    void* animationGraphEventSink;          // 38  BSTEventSink<BSAnimationGraphEvent>
    void* inventoryListEventSink;           // 40  BSTEventSink<BGSInventoryListEvent::Event>
    void* animationGraphManagerHolder;      // 48  IAnimationGraphManagerHolder
    void* keywordFormBase;                  // 50  IKeywordFormBase
    void* actorValueOwner;                  // 58  ActorValueOwner
    // src: RTTI (BSTEventSource<ActorValueEvents::ActorValueChangedEvent> base sub-object, 60 to b8)
    uint64_t unk60;                         // 60
    uint64_t pSinksA_pBuffer;                         // 68
    uint64_t unk70;                         // 70
    uint64_t unk78;                         // 78
    uint64_t pPendingRegistersA_pBuffer;                         // 80
    uint64_t unk88;                         // 88
    uint64_t unk90;                         // 90
    uint64_t pPendingUnregistersA_pBuffer;                         // 98
    uint64_t unka0;                         // a0
    uint64_t unka8;                         // a8
    uint64_t unkb0;                         // b0
    // src: PC_PDB_2019 (TESObjectREFR tail: parent cell, rotation, position, base object, loaded data,
    // inventory, extra data; 0x110 bytes)
    TESObjectCELL* parentCell;                       // b8
    uint64_t unkc0;                         // c0
    uint64_t unkc8;                         // c8
    uint64_t unkd0;                         // d0
    uint64_t unkd8;                         // d8
    TESForm* data_objectReference;          // e0
    uint64_t unke8;                         // e8
    LOADED_REF_DATA* pLoadedData;                      // f0
    BGSInventoryList* pInventoryList;                   // f8
    ExtraDataList* spExtraList;             // 100
};

// src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
// Holds the pointer only: the reference it stands for is dropped by BSScopedHandleRef below.
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x14000ab60
    static bool GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

// src: reasoned name (takes over the reference a handle lookup added and drops it when it goes out of scope)
template <class T>
class BSScopedHandleRef : public NiPointer<T>
{
public:
    explicit BSScopedHandleRef(const NiPointer<T>& arPointer) : NiPointer<T>(arPointer) {}
    ~BSScopedHandleRef()
    {
        if (this->m_pObject)
            this->m_pObject->DecRefCount();
    }

private:
    BSScopedHandleRef(const BSScopedHandleRef&);
    BSScopedHandleRef& operator=(const BSScopedHandleRef&);
};

// src: reasoned name (looks a reference up by its handle; the pointer comes back holding one reference)
inline NiPointer<TESObjectREFR> LookupRefByHandle(BSPointerHandle<TESObjectREFR>& handle)
{
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(handle, spref);
    return spref;
}

// src: PC_PDB_2019 (BGSInventoryItem)
class BGSInventoryItem
{
public:
    // src: PC_PDB_2019 (BGSInventoryItem::Stack; 0x28 bytes, BSIntrusiveRefCounted base at 08)
    class Stack
    {
    public:
        virtual ~Stack();

        void InitLoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

        uint32_t uiRefCount;                                                        // 08
        Stack* spNextStack;                                                         // 10
        BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> spExtra;   // 18
        uint32_t uiCount;                                                           // 20
        uint16_t usFlags;                                                           // 24
    };
};

// src: PC_PDB_2019 0x1401a5bb0
// Loads the stack's extra data. A stack that stands for a reference takes over that reference's extra data,
// carrying the stack's instance data over to it.
void BGSInventoryItem::Stack::InitLoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    BSPointerHandle<TESObjectREFR> href = spExtra->GetOriginalReferenceHandle();
    if (href != BSUntypedPointerHandle_21_5_hNull)
    {
        // Look the original reference up by its handle.
        // Q14: the lookup goes through an inline helper whose result is copied into the owning holder; a holder
        // handed straight to GetSmartPointer reloads the pointer from the stack and tests it before the release.
        BSScopedHandleRef<TESObjectREFR> spref(LookupRefByHandle(href));

        // Give the reference the stack's instance data, if the stack has any.
        // Q14: the locked search is an inline member of the list; written out here under a scoped lock, the
        // list pointer is fetched again for the search.
        ExtraInstanceData* pInstance = static_cast<ExtraInstanceData*>(spExtra->GetExtraDataLocked(0xba));
        if (pInstance)
            spref->spExtraList->SetInstanceData(pInstance->spInstanceData, pInstance->pBaseObject);

        // The stack now shares the reference's extra data.
        spExtra = spref->spExtraList;
    }
    else
    {
        spExtra->InitLoadGame(apLoadGameBuffer);
    }
}
}   // namespace ns_BGSInventoryItem_Stack_InitLoadGame

// @f4 0x1401a5db0  shared/misc/BGSInventoryItem.cpp:51
namespace ns_BGSInventoryItem_ctor_ExtraDataList {
// The game's heap.  src: PC_PDB_2019 (class name)
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
        }
        return MemoryManager_Instance_cbuffer;
    }
    // src: PC_PDB_2019 (bound name)
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
    // src: PC_PDB_2019 (bound name)
    void Deallocate(void* block, bool aligned);
protected:
    // src: PC_PDB_2019 (bound name)
    static void UpdateInitState(char* instance, unsigned int* state);
    // The singleton and its init state (2 when ready).  src: reasoned
    static MemoryManager MemoryManager_Instance_cbuffer;
    static unsigned int MemoryManager_Instance_uiinitFence;
};

// A reference count kept in the object.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4)
class BSIntrusiveRefCounted {
public:
    BSIntrusiveRefCounted() : refCount(0) {}
    long refCount;
};
// A counted pointer to an object with its own count.  src: PC_PDB_2019 (class name)
template <class T>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pointer(0) {}
    BSTSmartPointer(T* object) : pointer(object)
    {
        if (object)
            _InterlockedIncrement(&object->refCount);
    }
    ~BSTSmartPointer();
    BSTSmartPointer& operator=(T* object)
    {
        T* old = pointer;
        if (object != old) {
            if (object)
                _InterlockedIncrement(&object->refCount);
            pointer = object;
            if (old && _InterlockedDecrement(&old->refCount) == 0)
                delete old;
        }
        return *this;
    }
    T* pointer;
};

class TESBoundObject;
// The extra data of a reference or an item.  src: PC_PDB_2019 (class name); layout src: reasoned
class ExtraDataList : public BSIntrusiveRefCounted {
};

// One item in an inventory: its object and its stacks.  src: PC_PDB_2019 (class name, field names)
class BGSInventoryItem {
public:
    // A count of the item with the same extra data.  src: PC_PDB_2019 (class name); layout src: reasoned
    class Stack : public BSIntrusiveRefCounted {
    public:
        Stack(ExtraDataList* apExtra, unsigned int auiCount) : spExtra(apExtra), iCount(auiCount), usFlags(0) {}
        virtual ~Stack();
        static void* operator new(size_t size) { return MemoryManager::GetSingleton().Allocate(size, 0, false); }
        static void operator delete(void* block) { MemoryManager::GetSingleton().Deallocate(block, false); }
        BSTSmartPointer<Stack> spNextStack;
        BSTSmartPointer<ExtraDataList> spExtra;
        unsigned int iCount;
        uint16_t usFlags;
    };
    // src: PC_PDB_2019 (bound name)
    BGSInventoryItem(TESBoundObject* apObject, ExtraDataList* apExtra, unsigned int auiCount);
    TESBoundObject* pObject;
    BSTSmartPointer<Stack> spStackData;
};

BGSInventoryItem::BGSInventoryItem(TESBoundObject* apObject, ExtraDataList* apExtra, unsigned int auiCount) : pObject(apObject)
{
    spStackData = new Stack(apExtra, auiCount);
}
}   // namespace ns_BGSInventoryItem_ctor_ExtraDataList

// @f4 0x1401a5f80  shared/misc/BGSInventoryItem.cpp:87
namespace ns_BGSInventoryItem_GetScratchItem {
// The engine heap.  src: PC_PDB_2019 (MemoryManager)
class MemoryManager {
public:
    static MemoryManager& Instance();

    // src: PC_PDB_2019 0x141b0efd0
    void* Allocate(size_t size, uint32_t alignment, bool aligned);

protected:
    // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(char* manager, uint32_t* state);
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& MemoryManager::Instance()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

class TESBoundObject;

// src: PC_PDB_2019 (class name)
class ExtraDataList {
public:
    // src: PC_PDB_2019 0x140080750
    ExtraDataList();

    uint64_t unk00;
    uint64_t ExtraData_pHead;
    uint64_t ExtraData_ppTail;
    uint64_t ExtraData_pFlags;
    uint64_t unk20;
};

// src: PC_PDB_2019 (class name)
class BGSInventoryItem {
public:
    // src: PC_PDB_2019 0x1401a5db0
    BGSInventoryItem(TESBoundObject* object, ExtraDataList* extraList, uint32_t count);

    static BGSInventoryItem& GetScratchItem();

    TESBoundObject* object;
    void* stacks;
};

// Per-thread scratch inventory item.  src: reasoned name
extern __declspec(thread) BGSInventoryItem* pitem;

// src: PC_PDB_2019 0x1401a5f80
BGSInventoryItem& BGSInventoryItem::GetScratchItem()
{
    if (!pitem) {
        pitem = new (MemoryManager::Instance().Allocate(sizeof(BGSInventoryItem), 0, false)) BGSInventoryItem(
            0, new (MemoryManager::Instance().Allocate(sizeof(ExtraDataList), 0, false)) ExtraDataList(), 1);
    }
    return *pitem;
}
}   // namespace ns_BGSInventoryItem_GetScratchItem

// @f4 0x1401a6dc0  shared/misc/BGSInventoryItem.cpp:905
namespace ns_BGSInventoryItem_HasExtra_uint {
enum EXTRA_DATA_TYPE
{
};

class TESBoundObject;


// src: modding community (BSAutoReadLock)
class BSAutoReadLock
{
public:
    BSAutoReadLock(BSReadWriteLock* lock) : lock(lock) { lock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (lock)
            lock->UnlockRead();
    }

    BSReadWriteLock* lock;
};

// src: modding community (BaseExtraList)

// src: modding community (ExtraDataList)
class ExtraDataList
{
public:
    bool HasType(EXTRA_DATA_TYPE type) const
    {
        BSAutoReadLock locker(&extraRWLock);
        return baseExtras.HasExtra((uint8_t)type);
    }

    void* vtable;                           // 00
    BaseExtraList baseExtras;               // 08
    mutable BSReadWriteLock extraRWLock;    // 20
};

template <class T>
class BSTSmartPointer
{
public:
    T* get() const { return ptr; }
    T* operator->() const { return ptr; }

    T* ptr;
};

class BGSInventoryItem
{
public:
    // src: PDB (BGSInventoryItem::Stack)
    class Stack
    {
    public:
        void* vtable;                             // 00
        uint32_t refCount;                        // 08
        BSTSmartPointer<Stack> spNextStack;       // 10
        BSTSmartPointer<ExtraDataList> spExtra;   // 18
    };

    bool HasExtra(unsigned int auiStackID, EXTRA_DATA_TYPE aeExtra) const;

    TESBoundObject* pObject;               // 00
    BSTSmartPointer<Stack> spStackData;    // 08
};

// src: PC_PDB_2019 0x1401a6dc0
bool BGSInventoryItem::HasExtra(unsigned int auiStackID, EXTRA_DATA_TYPE aeExtra) const
{
    Stack* stack = spStackData.get();
    while (stack && auiStackID-- != 0)
        stack = stack->spNextStack.get();
    if (stack && stack->spExtra->HasType(aeExtra))
        return true;
    return false;
}
}   // namespace ns_BGSInventoryItem_HasExtra_uint

// @f4 0x1401a6fd0  shared/misc/BGSInventoryItem.cpp:944
namespace ns_BGSInventoryItem_SetEquipState {
void* AllocateDefaultAlignedBytes(size_t size);

// A reference count kept inside the object.  src: modding community (BSIntrusiveRefCounted)
struct BSIntrusiveRefCounted {
    BSIntrusiveRefCounted() : refCount(0) {}

    uint32_t IncRef() { return _InterlockedIncrement(reinterpret_cast<long*>(&refCount)); }
    uint32_t DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&refCount)); }

    uint32_t refCount;
};

// A counted reference to an intrusively counted object.  src: modding community (BSTSmartPointer)
template <class T>
struct BSTSmartPointer {
    BSTSmartPointer() : pointer(0) {}
    explicit BSTSmartPointer(T* object) : pointer(object)
    {
        if (pointer) {
            pointer->IncRef();
        }
    }

    BSTSmartPointer& operator=(T* object)
    {
        T* old = pointer;
        if (object != old) {
            if (object) {
                object->IncRef();
            }
            pointer = object;
            if (old && old->DecRef() == 0) {
                delete old;
            }
        }
        return *this;
    }

    T* pointer;
};

// The extra data of one stack.  src: RTTI (ExtraDataList)
struct ExtraDataList : BSIntrusiveRefCounted {
};

// Instance data shared by items.  src: RTTI (TBO_InstanceData)
struct TBO_InstanceData {
    virtual ~TBO_InstanceData();

    BSIntrusiveRefCounted counter;
};

struct TESBoundObject;

// An object with its instance data; only released here.  src: modding community (BGSObjectInstance)
struct BGSObjectInstance {
    ~BGSObjectInstance()
    {
        TBO_InstanceData* data = instanceData;
        if (data && data->counter.DecRef() == 0) {
            delete data;
        }
    }

    TESBoundObject* object;
    TBO_InstanceData* instanceData;
};

BGSObjectInstance* BGSObjectInstance_ctor_TESForm(BGSObjectInstance* instance, TESBoundObject* object, TBO_InstanceData* data);
TBO_InstanceData* ExtraDataList_GetInstanceData(ExtraDataList* extra);
uint32_t BGSEquipType_GetEquipSlotIndex(BGSObjectInstance* instance, void* actor);
bool ExtraDataList_CompareListForContainer(ExtraDataList* extra, ExtraDataList* other);

// An item in an inventory.  src: RTTI (BGSInventoryItem)
struct BGSInventoryItem {
    // A run of identical items sharing extra data.  src: RTTI (BGSInventoryItem::Stack)
    struct Stack : BSIntrusiveRefCounted {
        static void* operator new(size_t size) { return AllocateDefaultAlignedBytes(size); }

        Stack(ExtraDataList* extraList, uint32_t stackCount, uint16_t stackFlags) :
            extra(extraList),
            count(stackCount),
            flags(stackFlags)
        {
        }
        virtual ~Stack();

        bool GetFlag(uint32_t bit) const { return (flags >> bit) & 1; }

        BSTSmartPointer<Stack> next;
        BSTSmartPointer<ExtraDataList> extra;
        uint32_t count;
        uint16_t flags;
    };

    Stack* FindStack(ExtraDataList* extra) const
    {
        Stack* stack = stacks;
        while (extra && stack && ExtraDataList_CompareListForContainer(extra, stack->extra.pointer)) {
            stack = stack->next.pointer;
        }
        return stack;
    }

    void SetEquipState(bool set, ExtraDataList* extra, void* actor, uint32_t count, bool marked, bool force);

    TESBoundObject* object;
    Stack* stacks;
};

void BGSInventoryItem_MergeStacks(BGSInventoryItem* item);

// Sets or clears the slot bit on the stack that holds extra; when setting it on part of a stack, splits off the rest.
void BGSInventoryItem::SetEquipState(bool abEquip, ExtraDataList* apExtra, void* apEquipSlot, uint32_t auiNumber, bool abLockState, bool abForceEquip)
{
    Stack* stack = FindStack(apExtra);
    if (!stack) {
        return;
    }
    if (!abForceEquip && stack->GetFlag(3)) {
        return;
    }
    uint16_t oldFlags = stack->flags;
    uint32_t slot;
    {
        BGSObjectInstance instance;
        slot = BGSEquipType_GetEquipSlotIndex(BGSObjectInstance_ctor_TESForm(&instance, object, ExtraDataList_GetInstanceData(stack->extra.pointer)), apEquipSlot);
    }
    if (slot >= 3) {
        slot = 0;
    }
    uint16_t bit = static_cast<uint16_t>(1 << slot);
    if (abEquip) {
        stack->flags |= bit;
    } else {
        stack->flags &= ~bit;
    }
    if (abLockState) {
        stack->flags |= 8;
    } else {
        stack->flags &= ~8;
    }
    if (abEquip) {
        uint32_t total = stack->count;
        if (auiNumber < total) {
            uint32_t rest = total - auiNumber;
            stack->count = auiNumber;
            while (stack->next.pointer) {
                stack = stack->next.pointer;
            }
            stack->next = new Stack(apExtra, rest, oldFlags);
        }
    }
    BGSInventoryItem_MergeStacks(this);
}
}   // namespace ns_BGSInventoryItem_SetEquipState

// @f4 0x1401a78d0  shared/misc/BGSInventoryItem.cpp:616
namespace ns_BGSInventoryItem_RemoveStack {
class TESBoundObject;

// src: PC_PDB_2019 (BSIntrusiveRefCounted: the reference count at 0)
struct BSIntrusiveRefCounted
{
    long uiRefCount;   // 0x0
};

// src: PC_PDB_2019 (BSTSmartPointerIntrusiveRefCount<T>: static Acquire/Release, as in the verified 0x14000d7d0 family)
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static void Acquire(T* apPtr)
    {
        if (apPtr)
            _InterlockedIncrement(&apPtr->uiRefCount);
    }
    static void Release(T* apPtr)
    {
        if (apPtr && _InterlockedDecrement(&apPtr->uiRefCount) == 0)
            delete apPtr;
    }
};

// src: PC_PDB_2019 (BSTSmartPointer<T, RefManager>: one pointer)
template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(T* apPtr) : pPtr(apPtr)
    {
        if (pPtr)
            RefManager<T>::Acquire(pPtr);
    }
    BSTSmartPointer(const BSTSmartPointer& arRHS) : pPtr(arRHS.pPtr)
    {
        if (pPtr)
            RefManager<T>::Acquire(pPtr);
    }
    ~BSTSmartPointer()
    {
        if (pPtr)
            RefManager<T>::Release(pPtr);
    }
    const BSTSmartPointer& operator=(const BSTSmartPointer& arRHS)   // kept copy 0x14000d7d0 (BSPathingSolution)
    {
        if (arRHS.pPtr != pPtr)
        {
            T* pOld = pPtr;
            T* pNew = arRHS.pPtr;
            if (pNew)
                RefManager<T>::Acquire(pNew);
            pPtr = pNew;
            if (pOld)
                RefManager<T>::Release(pOld);
        }
        return *this;
    }
    const BSTSmartPointer& operator=(T* apRHS)
    {
        if (apRHS != pPtr)
        {
            T* pOld = pPtr;
            if (apRHS)
                RefManager<T>::Acquire(apRHS);
            pPtr = apRHS;
            if (pOld)
                RefManager<T>::Release(pOld);
        }
        return *this;
    }
    T* operator->() const { return pPtr; }

    T* pPtr;   // 0x0
};

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>; hNull is the map's static null handle)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arRHS) : iBits(arRHS.iBits) {}
    bool operator!=(const BSUntypedPointerHandle& arRHS) const { return iBits != arRHS.iBits; }

    static const BSUntypedPointerHandle hNull;

    unsigned int iBits;   // 0x0
};

// src: PC_PDB_2019 (BSPointerHandle<T, Handle>)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
public:
    // src: reasoned (a default handle is the null handle)
    BSPointerHandle() : Handle(Handle::hNull) {}
    BSPointerHandle(const BSPointerHandle& arRHS) : Handle(arRHS) {}
};


// src: PC_PDB_2019 (TaskQueueInterface; only the member this code calls)
class TaskQueueInterface
{
public:
    void QueueInventoryItemStackUpdated(BSPointerHandle<TESObjectREFR>& arRef, TESBoundObject* apObject);   // 0x140d60120
};

// The task queue singleton (no name in the symbol map).
extern TaskQueueInterface* TaskQueueInterface_pInstance;

// src: PC_PDB_2019 (BGSInventoryItem, 0x10 bytes)
class BGSInventoryItem
{
public:
    // src: PC_PDB_2019 (BGSInventoryItem::Stack, 0x28 bytes: vtable, BSIntrusiveRefCounted at 8)
    class Stack : public BSIntrusiveRefCounted
    {
    public:
        virtual ~Stack();   // 0x1401a56d0

        BSTSmartPointer<Stack> spNextStack;           // 0x10
        BSTSmartPointer<ExtraDataList> spExtra;       // 0x18
        unsigned int uiCount;                         // 0x20
        unsigned short usFlags;                       // 0x24
    };

    // src: PC_PDB_2019 (BGSInventoryItem::StackDataCompareFunctor)
    class StackDataCompareFunctor
    {
    public:
        virtual bool operator()(const Stack& arStack) const = 0;
    };

    // src: PC_PDB_2019 (BGSInventoryItem::IsUIEquivalentStackFunctor)
    class IsUIEquivalentStackFunctor : public StackDataCompareFunctor
    {
    public:
        // src: reasoned (holds a reference to the stack it compares against)
        explicit IsUIEquivalentStackFunctor(Stack* apStack) : spStack(apStack) {}
        virtual bool operator()(const Stack& arStack) const;   // 0x1401a8060

        BSTSmartPointer<Stack> spStack;   // 0x08
    };

    // src: PC_PDB_2019 (BGSInventoryItem::StackDataWriteFunctor)
    class StackDataWriteFunctor
    {
    public:
        // src: reasoned names and defaults for the two flags (split the matching stacks; keep equipped data on the split)
        StackDataWriteFunctor() : bShouldSplitStacks(true), bTransferEquippedToSplitStack(false) {}
        void WriteData(TESBoundObject& arObject, Stack& arStack);   // 0x1401a80b0

    protected:
        virtual void WriteDataImpl(TESBoundObject& arObject, Stack& arStack) = 0;

    public:
        bool bShouldSplitStacks;              // 0x08
        bool bTransferEquippedToSplitStack;   // 0x09
    };

    bool RemoveStack(Stack* apStackToRemove);
    void MergeStacks();   // 0x1401a7ca0
    void MassWriteStackData(StackDataCompareFunctor& arCompareFunc, StackDataWriteFunctor& arWriteFunc, bool abManualMerge,
                            BSPointerHandle<TESObjectREFR> ahOwner);

protected:
    void WriteStackData(BSTSmartPointer<Stack> aspStack, StackDataWriteFunctor& arWriteFunc);   // 0x1401a8630

public:
    TESBoundObject* pObject;               // 0x00
    BSTSmartPointer<Stack> spStackData;    // 0x08
};

// src: PC_PDB_2019 (MatchEquippedAndFavoriteDataFunctor)
class MatchEquippedAndFavoriteDataFunctor : public BGSInventoryItem::StackDataWriteFunctor
{
public:
    // src: reasoned (holds a reference to the stack whose equipped and favorite data it copies)
    explicit MatchEquippedAndFavoriteDataFunctor(BGSInventoryItem::Stack* apStack) : spStack(apStack) {}

protected:
    virtual void WriteDataImpl(TESBoundObject& arObject, BGSInventoryItem::Stack& arStack);   // 0x1401aae60

public:
    BSTSmartPointer<BGSInventoryItem::Stack> spStack;   // 0x10
};

// src: PC_PDB_2019 0x1401a8580
// @f4-second-body 0x1401a8580
void BGSInventoryItem::MassWriteStackData(StackDataCompareFunctor& arCompareFunc, StackDataWriteFunctor& arWriteFunc,
                                          bool abManualMerge, BSPointerHandle<TESObjectREFR> ahOwner)
{
    if (!arWriteFunc.bShouldSplitStacks)
    {
        for (Stack* pStack = spStackData.pPtr; pStack; pStack = pStack->spNextStack.pPtr)
        {
            if (arCompareFunc(*pStack))
                WriteStackData(BSTSmartPointer<Stack>(pStack), arWriteFunc);
        }
        if (!abManualMerge)
        {
            MergeStacks();
            if (ahOwner != BSUntypedPointerHandle<21, 5>::hNull)
                TaskQueueInterface_pInstance->QueueInventoryItemStackUpdated(ahOwner, pObject);
        }
    }
}

// src: PC_PDB_2019 0x1401a78d0
bool BGSInventoryItem::RemoveStack(Stack* apStackToRemove)
{
    bool bResult = false;
    if (apStackToRemove)
    {
        if ((apStackToRemove->usFlags & 7) || apStackToRemove->spExtra->IsFavorite())
        {
            IsUIEquivalentStackFunctor comparitor(apStackToRemove);
            MatchEquippedAndFavoriteDataFunctor writeControl(apStackToRemove);
            writeControl.bShouldSplitStacks = false;
            MassWriteStackData(comparitor, writeControl, true, BSPointerHandle<TESObjectREFR>());
        }
        Stack* pCurrent = spStackData.pPtr;
        if (pCurrent == apStackToRemove)
        {
            if (pCurrent->spNextStack.pPtr)
            {
                BSTSmartPointer<Stack> spNext(spStackData->spNextStack);
                spStackData->spNextStack = 0;
                spStackData = spNext;
                bResult = true;
            }
        }
        else
        {
            while (!bResult && pCurrent)
            {
                if (pCurrent->spNextStack.pPtr == apStackToRemove)
                {
                    pCurrent->spNextStack = pCurrent->spNextStack->spNextStack;
                    bResult = true;
                }
                else
                {
                    pCurrent = pCurrent->spNextStack.pPtr;
                }
            }
        }
    }
    return bResult;
}
}   // namespace ns_BGSInventoryItem_RemoveStack

// @f4 0x1401a81b0  shared/misc/BGSInventoryItem.cpp:1416
namespace ns_BGSInventoryItem_WriteTextExtra_WriteDataImpl {

extern void BSReadWriteLock_LockForWrite(BSReadWriteLock* lock);
extern void BSReadWriteLock_UnlockWrite(BSReadWriteLock* lock);

struct ScopedWriteLock {
    BSReadWriteLock* lock;
    ScopedWriteLock(BSReadWriteLock* l) : lock(l) { BSReadWriteLock_LockForWrite(lock); }
    ~ScopedWriteLock() { if (lock) BSReadWriteLock_UnlockWrite(lock); }
};

struct Entry1a81b0 {
    uint8_t unk00[0x10];
    uint16_t flags10;
    uint8_t unk12[0xe];
    uint64_t q20;
    uint64_t q28;
};

struct ExtraDataList {
    uint8_t unk00[8];
    uint8_t sub8[0x18];
    BSReadWriteLock lock20;
};

struct Arg1a81b0 {
    uint8_t unk00[0x18];
    ExtraDataList* p18;
};

struct Obj1a81b0 {
    uint8_t unk00[0x10];
    void* p10;
};

extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern void MemoryManager_UpdateInitState(void* mm, uint32_t* pId);
extern void* MemoryManager_Allocate(void* mm, size_t sz, uint32_t align, uint8_t flag);
extern Entry1a81b0* ExtraDataList_GetTextData(ExtraDataList* sub);
extern Entry1a81b0* ExtraTextDisplayData_ctor_ExtraDataList(void* mem);
extern void BaseExtraList_AddExtra(void* sub, Entry1a81b0* e);
extern void ExtraTextDisplayData_SetCustomName_char(Entry1a81b0* e, void* p10);

// src: PC_PDB_2019 0x1401a81b0
void LocalFn(Obj1a81b0* self, void* arg2, Arg1a81b0* arStack) {
    ExtraDataList* sub = arStack->p18;
    Entry1a81b0* e = ExtraDataList_GetTextData(sub);
    if (!e) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        void* mem = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x48, 0, 0);
        e = mem ? ExtraTextDisplayData_ctor_ExtraDataList(mem) : 0;
        {
            ScopedWriteLock guard(&sub->lock20);
            BaseExtraList_AddExtra(sub->sub8, e);
        }
    }
    if (!e->q20 && !e->q28) {
        e->flags10 |= 1;
        ExtraTextDisplayData_SetCustomName_char(e, self->p10);
    }
}
}   // namespace ns_BGSInventoryItem_WriteTextExtra_WriteDataImpl

// @f4 0x1401a8280  shared/misc/BGSInventoryItem.cpp:1437
namespace ns_BGSInventoryItem_ModifyModDataFunctor_WriteDataImpl {
// src: PC_PDB_2019 0x1401a8280

class MemoryManager {
public:
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
protected:
    static void UpdateInitState(char* buffer, uint32_t* fence);
public:
    static MemoryManager& GetSingleton();
};

extern char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
}


// Holds a read lock for its scope.
class BSAutoReadLock {
public:
    BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;
};

// Holds a write lock for its scope.
class BSAutoWriteLock {
public:
    BSAutoWriteLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForWrite(); }
    ~BSAutoWriteLock()
    {
        if (pLock)
            pLock->UnlockWrite();
    }

    BSReadWriteLock* pLock;
};

enum EXTRA_DATA_TYPE {
    EXTRA_INSTANCE_DATA = 0x35,
    EXTRA_MOD_RANK_DATA = 0xba
};

class BSExtraData {
public:
    BSExtraData(uint8_t aucType) : pNext(0), usFlags(0), ucType(aucType) {}
    virtual ~BSExtraData();

    BSExtraData* pNext;
    uint16_t usFlags;
    uint8_t ucType;
};

class TESBoundObject;
class BGSAttachParentArray;

namespace BGSMod {
namespace Attachment {
class Mod;
}
}

class BGSObjectInstanceExtra : public BSExtraData {
public:
    BGSObjectInstanceExtra() : BSExtraData(EXTRA_INSTANCE_DATA), pValues(0) {}
    virtual ~BGSObjectInstanceExtra();

    uint32_t GetNumMods(bool abIncludeInherited) const;
    void AddMod(const BGSMod::Attachment::Mod& arMod, uint8_t aucSlot, uint8_t aucRank, bool abRemoveInvalid);
    bool HasMod(const BGSMod::Attachment::Mod& arMod);
    uint32_t RemoveMod(const BGSMod::Attachment::Mod* apMod, uint8_t aucSlot);
    uint32_t RemoveInvalidMods(const BGSAttachParentArray* apParents);

    void* pValues;
    void* pUnk20;
};

class BaseExtraList {
public:
    BSExtraData* GetExtraData(uint8_t aucType) const;
    BSExtraData* AddExtra(BSExtraData* apExtra);
    bool RemoveExtra(uint8_t aucType);

    BSExtraData* pHead;
    void* pTail;
    void* pFlags;
};

class ExtraDataList {
public:
    BSExtraData* GetByType(EXTRA_DATA_TYPE aeType) const
    {
        BSAutoReadLock locker(&extraRWLock);
        return baseExtras.GetExtraData(static_cast<uint8_t>(aeType));
    }
    BSExtraData* AddExtra(BSExtraData* apExtra)
    {
        BSAutoWriteLock locker(&extraRWLock);
        return baseExtras.AddExtra(apExtra);
    }
    bool RemoveByType(EXTRA_DATA_TYPE aeType)
    {
        BSAutoWriteLock locker(&extraRWLock);
        return baseExtras.RemoveExtra(static_cast<uint8_t>(aeType));
    }
    TBO_InstanceData* CreateInstanceData(TESBoundObject* apObject, bool abForce);

    void* vtable;
    BaseExtraList baseExtras;
    mutable BSReadWriteLock extraRWLock;
};


class TESForm {
public:
    BaseFormComponent* GetFormComponent(uint32_t auiType) const;   // GetFormComponent
};

class TESBoundObject : public TESForm {
};

template <class T>
class BSTSmartPointer {
public:
    T* get() const { return pPtr; }
    T* operator->() const { return pPtr; }

    T* pPtr;
};

class BGSInventoryItem {
public:
    class Stack {
    public:
        bool IsEquipLocked() const { return (usFlags >> 3) & 1; }

        void* vtable;
        uint32_t uiRefCount;
        BSTSmartPointer<Stack> spNextStack;
        BSTSmartPointer<ExtraDataList> spExtra;
        uint32_t uiCount;
        uint16_t usFlags;
    };

    class StackDataWriteFunctor {
    public:
        virtual ~StackDataWriteFunctor();
        virtual void WriteDataImpl(TESBoundObject& arBaseObj, Stack& arStack) = 0;

        bool bShouldSplitStacks;
    };

    class ModifyModDataFunctor : public StackDataWriteFunctor {
    protected:
        virtual void WriteDataImpl(TESBoundObject& arBaseObj, Stack& arStack);

    public:
        BGSMod::Attachment::Mod* pMod;
        TESBoundObject* pFoundObj;
        bool* pSuccess;
        const uint8_t ucSlotIndex;
        const bool bAttach;
        bool bEquipLocked;
    };
};

void BGSInventoryItem::ModifyModDataFunctor::WriteDataImpl(TESBoundObject& arBaseObj, Stack& arStack)
{
    ExtraDataList* pExtra = arStack.spExtra.get();
    bool bLocked = arStack.IsEquipLocked();
    pFoundObj = &arBaseObj;
    bEquipLocked = bLocked;
    BGSObjectInstanceExtra* pInstanceExtra = static_cast<BGSObjectInstanceExtra*>(pExtra->GetByType(EXTRA_INSTANCE_DATA));
    if (!pInstanceExtra) {
        if (!bAttach)
            return;
        pInstanceExtra = new (MemoryManager::GetSingleton().Allocate(sizeof(BGSObjectInstanceExtra), 0, false)) BGSObjectInstanceExtra();
        pExtra->AddExtra(pInstanceExtra);
        if (!pInstanceExtra)
            return;
    }
    uint32_t uiNumMods = static_cast<uint32_t>(-1);
    if (pMod) {
        if (bAttach) {
            pInstanceExtra->AddMod(*pMod, ucSlotIndex, 1, true);
            if (pSuccess) {
                pInstanceExtra->RemoveInvalidMods(reinterpret_cast<const BGSAttachParentArray*>(arBaseObj.GetFormComponent('APPA')));
                *pSuccess &= pInstanceExtra->HasMod(*pMod);
            }
        } else {
            uint32_t uiOldNumMods = pSuccess ? pInstanceExtra->GetNumMods(false) : static_cast<uint32_t>(-1);
            uiNumMods = pInstanceExtra->RemoveMod(pMod, ucSlotIndex);
            if (pSuccess)
                *pSuccess &= uiOldNumMods > uiNumMods;
        }
    }
    pExtra->RemoveByType(EXTRA_MOD_RANK_DATA);
    if (!pMod && !bAttach) {
        if (pSuccess)
            *pSuccess = true;
    } else if (uiNumMods != 0) {
        pExtra->CreateInstanceData(&arBaseObj, true);
        return;
    }
    pExtra->RemoveByType(EXTRA_INSTANCE_DATA);
}
}   // namespace ns_BGSInventoryItem_ModifyModDataFunctor_WriteDataImpl

// @f4 0x1401a9550  shared/misc/BGSInventoryItem.h:265
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BGSInventoryItem_ForEachStack_lambda_5cf4822e {
// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// The lambdas are the one BGSInventoryItem::GetEquippedSlots passes to this ForEachStack instance and the one inside it.
// The shared header's own switch: it declares the allocator functor's virtual destructor and const members, which
// the game's code uses (the functor's vtable reset after each addition).
#define BSTARRAY_SPECIAL_MEMBERS

// src: PDB 1.10.155 (function name; class, base, member, method, parameter, local and enumerator names, the closures'
// members, layouts)

// src: PDB 1.10.155 (enumerators)
namespace BSContainer
{
enum ForEachResult
{
    Stop = 0,
    Continue = 1,
    SkipChildren = 2
};
}

class ScrapHeap;


// src: PDB 1.10.155 (the array over the shared BSTArray.h base types: QAllocSize, Add, AddUninitialized and their
// parameter); the inline members with their bodies as the template defines them, after the game's own copies of this
// instance's Add and AddUninitialized (0x1401aa390, 0x1401aa430)
template <class T, class BlockAllocator>
class BSTArray : protected BlockAllocator, public BSTArrayBase
{
public:
    unsigned int QAllocSize() const { return BlockAllocator::QAllocSize(); }

    unsigned int Add(T&& amValue)
    {
        unsigned int index = AddUninitialized();
        new (static_cast<T*>(this->QBuffer()) + index) T(std::move(amValue));
        return index;
    }

private:
    unsigned int AddUninitialized()
    {
        return BSTArrayBase::AddUninitialized(BSTArrayAllocatorFunctor<BlockAllocator>(this), QAllocSize(), sizeof(T));
    }
};

// src: PDB 1.10.155 (base)
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};

// src: PDB 1.10.155 (member, IncRef and DecRef)
struct BSIntrusiveRefCounted
{
    unsigned int IncRef() { return _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    unsigned int DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }

    unsigned int uiRefCount;
};

// src: PDB 1.10.155 (Release and its parameter, with the body of the game's own copy 0x1400124b0)
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static void Release(T* apPtr)
    {
        if (apPtr && apPtr->DecRef() == 0)
            delete apPtr;
    }
};

// src: PDB 1.10.155 (member, the destructor, GetPtr and the dereference); the destructor with the body of the game's
// own copy 0x140010c50
template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer
{
public:
    ~BSTSmartPointer() { RefCountPolicy<T>::Release(pPtr); }

    T* GetPtr() const { return pPtr; }
    T& operator*() const { return *pPtr; }

private:
    T* pPtr;
};

// src: PDB 1.10.155 (base, the virtual destructor in slot 0; the size, 0x10); a private stand-in until include/ has it
class TBO_InstanceData : public BSIntrusiveRefCounted
{
public:
    virtual ~TBO_InstanceData();
};


// src: PDB 1.10.155 (base); a private stand-in until include/ has it
class TESObject : public TESForm
{
};

// src: PDB 1.10.155 (base); a private stand-in until include/ has it
class TESBoundObject : public TESObject
{
};

// src: PDB 1.10.155 (members, the constructor from an object and its instance data; the destructor is the compiler's);
// a private stand-in until include/ has it
class BGSObjectInstance
{
public:
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData);

    TESForm* pObject;
    BSTSmartPointer<TBO_InstanceData, BSTSmartPointerIntrusiveRefCount> spInstanceData;
};


// src: PDB 1.10.155 (GetEquipSlot with an object and a slot index); a private stand-in until include/ has it
class BGSEquipType
{
public:
    static const BGSEquipSlot* GetEquipSlot(const BGSObjectInstance& arObject, unsigned int auiSlotIndex);
};

class TBO_InstanceData;

// src: PDB 1.10.155 (GetInstanceData); a private stand-in until include/ has it
class ExtraDataList
{
public:
    TBO_InstanceData* GetInstanceData() const;
};

// src: PDB 1.10.155 (member, the constructor, QIndex and the static MAX; MAX's value, three slots, is inferred from the
// game's code)
class BGSInventoryEquipSlotIndex
{
public:
    static const unsigned int MAX = 3;

    BGSInventoryEquipSlotIndex(unsigned int auiSlotIndex) : uiSlotIndex(auiSlotIndex) {}

    unsigned int QIndex() const { return uiSlotIndex; }

private:
    unsigned int uiSlotIndex;
};

// src: PDB 1.10.155 (member, the constructor, QSlot and ForEachEquipSlotIndex with their parameters); QSlot with the
// body of the game's own copy 0x1401aa9c0
class BGSInventoryEquipSlots
{
public:
    BGSInventoryEquipSlots(unsigned int auiSlots) : uiSlots(auiSlots) {}

    bool QSlot(unsigned int auiIndex) const { return (uiSlots & (1 << auiIndex)) != 0; }

    // Each slot index the set holds is passed to the functor; the walk stops early when the functor asks it to.
    template <class SlotFunctor>
    BSContainer::ForEachResult ForEachEquipSlotIndex(const SlotFunctor& arFunctor) const
    {
        for (unsigned int i = 0; i < BGSInventoryEquipSlotIndex::MAX; ++i)
        {
            if (QSlot(i) && arFunctor(BGSInventoryEquipSlotIndex(i)) == BSContainer::Stop)
                return BSContainer::Stop;
        }
        return BSContainer::Continue;
    }

private:
    unsigned int uiSlots;
};

// src: PDB 1.10.155 (members, the nested stack with its virtual destructor, members, flag enumerators, QExtra, QNext,
// GetEquipSlots and IsEquipped, ForEachStack and its parameter); a private stand-in until include/ has it
class BGSInventoryItem
{
public:
    class Stack
    {
    public:
        enum Flag
        {
            INV_SLOT_MASK = 7
        };

        virtual ~Stack();

        const ExtraDataList& QExtra() const { return *spExtra; }
        const Stack* QNext() const { return spNextStack.GetPtr(); }

        // the equip slots are the stack's low flag bits, as the game's own copies read them (0x1401a4f10, 0x1401aa5b0)
        BGSInventoryEquipSlots GetEquipSlots() const { return BGSInventoryEquipSlots(usFlags & INV_SLOT_MASK); }
        bool IsEquipped() const { return (usFlags & INV_SLOT_MASK) != 0; }

    private:
        uint8_t unknown008[0x8];
        BSTSmartPointer<Stack, BSTSmartPointerIntrusiveRefCount> spNextStack;
        BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> spExtra;
        uint8_t unknown020[0x4];
        unsigned short usFlags;
        uint8_t unknown026[0x2];
    };

    TESBoundObject* QObject() const { return pObject; }

    template <class StackFunctor>
    BSContainer::ForEachResult ForEachStack(const StackFunctor& arFunctor) const;

    TESBoundObject* pObject;
    BSTSmartPointer<Stack, BSTSmartPointerIntrusiveRefCount> spStackData;
};

// src: PDB 1.10.155 (the closure's members in its order and kind, its constructor, its call operator with its
// parameter; the closure's name is ours): the inner lambda of GetEquippedSlots' lambda, which adds the object's equip
// slot for each slot index
struct EquipSlotAdder
{
    EquipSlotAdder(BSScrapArray<const BGSEquipSlot*>& arEquipSlotArray, BGSObjectInstance& object)
        : arEquipSlotArray(arEquipSlotArray), object(object)
    {
    }

    BSContainer::ForEachResult operator()(BGSInventoryEquipSlotIndex aSlotIndex) const
    {
        arEquipSlotArray.Add(BGSEquipType::GetEquipSlot(object, aSlotIndex.QIndex()));
        return BSContainer::Continue;
    }

    BSScrapArray<const BGSEquipSlot*>& arEquipSlotArray;
    BGSObjectInstance& object;
};

// src: PDB 1.10.155 (the closure's members in its order and kind, its constructor, its call operator with its parameter
// and local; the closure's name and the captured item's name are ours): GetEquippedSlots' lambda, which gathers the
// equip slots of every equipped stack
struct EquippedSlotGatherer
{
    EquippedSlotGatherer(const BGSInventoryItem* item, BSScrapArray<const BGSEquipSlot*>& arEquipSlotArray)
        : item(item), arEquipSlotArray(arEquipSlotArray)
    {
    }

    BSContainer::ForEachResult operator()(const BGSInventoryItem::Stack& arStack) const
    {
        if (arStack.IsEquipped())
        {
            BGSObjectInstance object(item->QObject(), arStack.QExtra().GetInstanceData());
            arStack.GetEquipSlots().ForEachEquipSlotIndex(EquipSlotAdder(arEquipSlotArray, object));
        }
        return BSContainer::Continue;
    }

    const BGSInventoryItem* item;
    BSScrapArray<const BGSEquipSlot*>& arEquipSlotArray;
};

// The instance is written as its explicit specialization; the body is the template's. Each stack of the item is
// passed to the functor while it answers Continue, and its last answer is returned.
template <>
BSContainer::ForEachResult BGSInventoryItem::ForEachStack<EquippedSlotGatherer>(
    const EquippedSlotGatherer& arFunctor) const
{
    BSContainer::ForEachResult result = BSContainer::Continue;
    for (const Stack* stack = spStackData.GetPtr(); result == BSContainer::Continue && stack; stack = stack->QNext())
        result = arFunctor(*stack);
    return result;
}
}   // namespace ns_BGSInventoryItem_ForEachStack_lambda_5cf4822e
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1401a96e0  shared/misc/BGSInventoryItem.h:256
namespace ns_BGSInventoryItem_ForEachStack_BGSInventoryItem_GetEquippedStackFunctor {
namespace BSContainer {
    enum ForEachResult {
        kAbort = 0,
        kContinue = 1
    };
}


class TESBoundObject : public TESForm {
};

class BGSEquipSlot;

class TBO_InstanceData {
public:
    virtual ~TBO_InstanceData();
    volatile long uiRefCount;
};

class ExtraDataList {
public:
    TBO_InstanceData* GetInstanceData() const;
};

class BGSObjectInstance {
public:
    TESForm* pObject;
    TBO_InstanceData* pInstanceData;

    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData);
    ~BGSObjectInstance() {
        TBO_InstanceData* p = pInstanceData;
        if (p && _InterlockedDecrement(&p->uiRefCount) == 0) {
            delete p;
        }
    }
};

class BGSEquipType {
public:
    static unsigned int GetEquipSlotIndex(const BGSObjectInstance& arInstance, const BGSEquipSlot* apSlot);
};

class BGSInventoryItem {
public:
    class Stack {
    public:
        void* pVtbl;
        uint32_t uiRefCount;
        Stack* pNextStack;
        ExtraDataList* pExtra;
        uint32_t uiCount;
        uint16_t usFlags;
    };

    class GetEquippedStackFunctor {
    public:
        const Stack* pFoundStack;
        uint16_t usFoundStackID;
        TESBoundObject* pObject;
        const BGSEquipSlot* pEquipSlot;

        BSContainer::ForEachResult operator()(const Stack& arStack) {
            if (arStack.usFlags & 7) {
                uint32_t uiSlotIndex = pEquipSlot
                    ? BGSEquipType::GetEquipSlotIndex(BGSObjectInstance(pObject, arStack.pExtra->GetInstanceData()), pEquipSlot)
                    : 0;
                if (arStack.usFlags & (1u << uiSlotIndex)) {
                    pFoundStack = &arStack;
                } else {
                    ++usFoundStackID;
                }
            } else {
                ++usFoundStackID;
            }
            return pFoundStack ? BSContainer::kAbort : BSContainer::kContinue;
        }
    };

    TESBoundObject* pObject;
    Stack* spStackData;

    template <class T>
    BSContainer::ForEachResult ForEachStack(T& arFunctor) const;
};

// src: PC_PDB_2019 0x1401a96e0
template <>
BSContainer::ForEachResult BGSInventoryItem::ForEachStack<BGSInventoryItem::GetEquippedStackFunctor>(BGSInventoryItem::GetEquippedStackFunctor& arFunctor) const {
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    const Stack* pStack = spStackData;
    while (eResult == BSContainer::kContinue && pStack) {
        eResult = arFunctor(*pStack);
        pStack = pStack->pNextStack;
    }
    return eResult;
}
}   // namespace ns_BGSInventoryItem_ForEachStack_BGSInventoryItem_GetEquippedStackFunctor

// @f4 0x1401aa030  shared/misc/BGSInventoryItem.cpp:874
namespace ns_FindExtraFunctor_operator_call {

extern void BSReadWriteLock_LockForRead(BSReadWriteLock* lock);
extern void BSReadWriteLock_UnlockRead(BSReadWriteLock* lock);

struct ScopedReadLock {
    BSReadWriteLock* m_lock;
    explicit ScopedReadLock(BSReadWriteLock* lock) : m_lock(lock) {
        BSReadWriteLock_LockForRead(m_lock);
    }
    ~ScopedReadLock() {
        if (m_lock) {
            BSReadWriteLock_UnlockRead(m_lock);
        }
    }
};

struct Arg1 {
    uint8_t key0;
    uint8_t flag1;
};

struct Arg2 {
    uint8_t unk00[8];
    uint8_t sub8[0x18];
    BSReadWriteLock lock20;
};

extern bool BaseExtraList_HasExtra(void* sub, uint8_t key);

// src: PC_PDB_2019 0x1401aa030
uint32_t LocalFn(Arg1* a1, Arg2* arExtra) {
    uint8_t k = a1->key0;
    bool ok;
    {
        ScopedReadLock guard(&arExtra->lock20);
        ok = BaseExtraList_HasExtra(arExtra->sub8, k);
    }
    if (ok) {
        a1->flag1 = 1;
        return BSContainer::Stop;
    }
    return BSContainer::Continue;
}
}   // namespace ns_FindExtraFunctor_operator_call

// @f4 0x1401aa0b0  shared/misc/BGSInventoryItem.h:545
namespace ns_BGSInventoryItem_GetEquippedStackFunctor_operator_call {
class TESBoundObject : public TESForm
{
};

class TBO_InstanceData;
class ExtraDataList;

namespace BSContainer
{
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}

class BSIntrusiveRefCounted
{
public:
    virtual ~BSIntrusiveRefCounted();

    volatile long m_refCount;
};

class TBO_InstanceData : public BSIntrusiveRefCounted
{
public:
    virtual ~TBO_InstanceData();
};

template <class T>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : p(0) {}
    ~BSTSmartPointer()
    {
        T* pObject = p;
        if (pObject && _InterlockedDecrement(&pObject->m_refCount) == 0)
            delete pObject;
    }

    T* operator->() const { return p; }

private:
    T* p;
};

class ExtraDataList
{
public:
    TBO_InstanceData* GetInstanceData() const;
};

class BGSObjectInstance
{
public:
    BGSObjectInstance(TESForm* apForm, TBO_InstanceData* apInstanceData);

    TESForm* pForm;
    BSTSmartPointer<TBO_InstanceData> spInstanceData;
};

class BGSEquipType
{
public:
    static uint32_t GetEquipSlotIndex(const BGSObjectInstance& arInstance, const BGSEquipSlot* apSlot);
};

class BGSInventoryItem
{
public:
    class Stack
    {
    public:
        virtual ~Stack();

        volatile long m_refCount;
        BSTSmartPointer<Stack> spNextStack;
        BSTSmartPointer<ExtraDataList> spExtra;
        uint32_t uiCount;
        uint16_t usFlags;
    };

    class GetEquippedStackFunctor
    {
    public:
        BSContainer::ForEachResult operator()(const Stack& arStack);

        const Stack* pFoundStack;
        uint16_t usFoundStackID;
        TESBoundObject* pObject;
        const BGSEquipSlot* pEquipSlot;
    };
};

// src: PC_PDB_2019 0x1401aa0b0
BSContainer::ForEachResult BGSInventoryItem::GetEquippedStackFunctor::operator()(const Stack& arStack)
{
    if (arStack.usFlags & 7)
    {
        uint32_t uiSlotIndex = pEquipSlot
            ? BGSEquipType::GetEquipSlotIndex(BGSObjectInstance(pObject, arStack.spExtra->GetInstanceData()), pEquipSlot)
            : 0;

        if (arStack.usFlags & (1 << uiSlotIndex))
            pFoundStack = &arStack;
        else
            ++usFoundStackID;
    }
    else
    {
        ++usFoundStackID;
    }

    return pFoundStack ? BSContainer::kStop : BSContainer::kContinue;
}
}   // namespace ns_BGSInventoryItem_GetEquippedStackFunctor_operator_call
