// src/f4staging/f4blk_1401a0000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSExtraData.h"
#include "TESForm.h"
#include <intrin.h>
#include <new>

// @f4 0x1401a5bb0
namespace f4m_1401a5bb0 {
class HandleManager;
class BGSLoadFormBuffer;
class TBO_InstanceData;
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
extern BSPointerHandle<TESObjectREFR> DAT_1438cce04;

// src: PC_PDB_2019 (BSReadWriteLock; 8 bytes)
// src: modding-community layout (the writing thread, then the lock count)
class BSReadWriteLock
{
public:
    void LockForRead();   // src: PC_PDB_2019 0x141b10930
    void UnlockRead();    // src: PC_PDB_2019 0x141b10bf0

    uint32_t uiWriterThread;    // 00
    uint32_t uiLock;            // 04
};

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

// src: PC_PDB_2019 (BaseExtraList)
// src: modding-community layout (head of the list, tail link, presence flags)
class BaseExtraList
{
public:
    BSExtraData* GetExtraData(uint8_t aeType) const;    // src: PC_PDB_2019 0x140080680

    BSExtraData* pHead;         // 00
    BSExtraData** ppTail;       // 08
    uint8_t* pFlags;            // 10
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

// src: RTTI (BSHandleRefObject; its NiRefObject base, which owns the virtual functions and the count, is folded in)
// src: modding-community layout (DeleteThis in virtual slot 1, the count at 08)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    // src: reasoned name (drops one reference; the low 10 bits of the count hold the references)
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long m_uiRefCount;          // 08
};

// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20, then the base sub-objects listed below)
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
    uint64_t unk68;                         // 68
    uint64_t unk70;                         // 70
    uint64_t unk78;                         // 78
    uint64_t unk80;                         // 80
    uint64_t unk88;                         // 88
    uint64_t unk90;                         // 90
    uint64_t unk98;                         // 98
    uint64_t unka0;                         // a0
    uint64_t unka8;                         // a8
    uint64_t unkb0;                         // b0
    // src: PC_PDB_2019 (TESObjectREFR tail: parent cell, rotation, position, base object, loaded data,
    // inventory, extra data; 0x110 bytes)
    void* parentCell;                       // b8
    uint64_t unkc0;                         // c0
    uint64_t unkc8;                         // c8
    uint64_t unkd0;                         // d0
    uint64_t unkd8;                         // d8
    TESForm* data_objectReference;          // e0
    uint64_t unke8;                         // e8
    void* pLoadedData;                      // f0
    void* pInventoryList;                   // f8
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
    if (href != DAT_1438cce04)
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
}   // namespace f4m_1401a5bb0

// @f4 0x1401a5db0
namespace f4m_1401a5db0 {
// The game's heap.  src: PC_PDB_2019 (class name)
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
        }
        return DAT_1438cc980;
    }
    // src: PC_PDB_2019 (bound name)
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
    // src: PC_PDB_2019 (bound name)
    void Deallocate(void* block, bool aligned);
protected:
    // src: PC_PDB_2019 (bound name)
    static void UpdateInitState(char* instance, unsigned int* state);
    // The singleton and its init state (2 when ready).  src: reasoned
    static MemoryManager DAT_1438cc980;
    static unsigned int DAT_1438cce00;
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
}   // namespace f4m_1401a5db0

// @f4 0x1401a5f80
namespace f4m_1401a5f80 {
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

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

inline MemoryManager& MemoryManager::Instance()
{
    if (DAT_1438cce00 != 2) {
        UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

class TESBoundObject;

// src: PC_PDB_2019 (class name)
class ExtraDataList {
public:
    // src: PC_PDB_2019 0x140080750
    ExtraDataList();

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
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
extern __declspec(thread) BGSInventoryItem* DAT_146a8c700;

// src: PC_PDB_2019 0x1401a5f80
BGSInventoryItem& BGSInventoryItem::GetScratchItem()
{
    if (!DAT_146a8c700) {
        DAT_146a8c700 = new (MemoryManager::Instance().Allocate(sizeof(BGSInventoryItem), 0, false)) BGSInventoryItem(
            0, new (MemoryManager::Instance().Allocate(sizeof(ExtraDataList), 0, false)) ExtraDataList(), 1);
    }
    return *DAT_146a8c700;
}
}   // namespace f4m_1401a5f80
