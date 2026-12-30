// Functions of game/script/eventhandlers/BGSGameScriptDistanceEventHandler in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "IKeywordFormBase.h"
#include "ActorValueOwner.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>
#include "BSFixedString.h"
#include "MemoryManager.h"
#include <new>
#include "TESForm.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "shared/BSTArrayIteratorBase.h"
#include "shared/BSTIteratorBase.h"
#include "shared/BSTArrayConstIterator.h"
#include "shared/BSTArrayIterator.h"
#include "shared/FixedLengthMemoryManagementPol.h"
#include "shared/BSStringT.h"
#include "shared/HandleManager.h"
#include "BSTEventSink.h"
#include "BSTEventSource.h"
#include "IAnimationGraphManagerHolder.h"
#include "NiPoint3A.h"
#include "TESObjectREFR.h"
#include "types/BSAnimationGraphEvent.h"
#include "types/ScrapHeap.h"
#include "types/LOADED_REF_DATA.h"
#include "BSTArray_inst.h"

// @f4 0x14147a4c0  game/script/eventhandlers/BGSGameScriptDistanceEventHandler.cpp:359
namespace ns_GameScript_DistanceEventHandler_Update {
extern __declspec(thread) uint32_t etMemContextS;

struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t a_context) : saved(etMemContextS) { etMemContextS = a_context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefManager> class BSTSmartPointer { public: T* ptr; };
namespace GameScript { namespace Internal { class DistanceEventData; } }

namespace GameScript { class DistanceEventHandler; }

struct UpdateDistanceEvent {
    void* handles;
    GameScript::DistanceEventHandler* const* handler;
};

template <class T, class Allocator>
class BSTArray {
public:
    template <class F>
    void ConditionalRemove(const F& a_functor, bool a_keepOrder);

    void* data;
    uint32_t capacity;
    uint32_t pad;
    uint32_t size;
};

class IVirtualMachine {
public:
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void Unk_07();
    virtual void Unk_08();
    virtual void Unk_09();
    virtual void Unk_0A();
    virtual void Unk_0B();
    virtual void Unk_0C();
    virtual void Unk_0D();
    virtual void Unk_0E();
    virtual void Unk_0F();
    virtual void Unk_10();
    virtual void Unk_11();
    virtual void Unk_12();
    virtual void Unk_13();
    virtual void Unk_14();
    virtual void Unk_15();
    virtual void Unk_16();
    virtual void Unk_17();
    virtual void Unk_18();
    virtual void Unk_19();
    virtual void Unk_1A();
    virtual void Unk_1B();
    virtual void Unk_1C();
    virtual void Unk_1D();
    virtual void Unk_1E();
    virtual void Unk_1F();
    virtual void Unk_20();
    virtual void Unk_21();
    virtual void Unk_22();
    virtual void Unk_23();
    virtual void Unk_24();
    virtual void Unk_25();
    virtual void Unk_26();
    virtual void Unk_27();
    virtual void Unk_28();
    virtual void Unk_29();
    virtual void Unk_2A();
    virtual void Unk_2B();
    virtual void Unk_2C();
    virtual void Unk_2D();
    virtual void Unk_2E();
    virtual void Unk_2F();
    virtual void Unk_30();
    virtual void Unk_31();
    virtual void Unk_32();
    virtual void* GetHandles();   // +0x198
};

namespace GameScript {
class DistanceEventHandler {
public:
    void Update(unsigned int& aruiEventCount);

    uint64_t unk00;
    uint64_t unk08;
    IVirtualMachine* source;     // +0x10
    BSSpinLock lock;                    // +0x18
    BSTArray<BSTSmartPointer<GameScript::Internal::DistanceEventData, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> events;   // +0x20
};
}

// src: PC_PDB_2019 0x14147a4c0
// Reports how many distance registrations there are and updates them (dropping the finished ones), under the lock.
void GameScript::DistanceEventHandler::Update(unsigned int& aruiEventCount)
{
    MemoryContextScope context(0x12);
    BSAutoLock<BSSpinLock> guard(lock);
    aruiEventCount = events.size;
    if (aruiEventCount) {
        DistanceEventHandler* sendEvent = this;
        UpdateDistanceEvent update = { source->GetHandles(), &sendEvent };
        events.ConditionalRemove(update, true);
    }
}
}   // namespace ns_GameScript_DistanceEventHandler_Update

// @f4 0x14147a690  game/script/eventhandlers/BGSGameScriptDistanceEventHandler.cpp:413
namespace ns_GameScript_DistanceEventHandler_SaveGame {
// GameScript::DistanceEventHandler::SaveGame (sibling of DistanceEventHandler::SaveGame 0x141330320): under the lock in the script memory context, saves the event count, then each
// event's SaveGame until one fails. No exception frame in the game: builds without /EHsc.
// BSTArray begin()/end() are single-return ternaries with the empty test first; BSStorage::SaveData keeps one
// eResult and copies the stream buffer pointer to a local before writing.

enum MEM_CONTEXT { kScriptContext = 0x12 };
extern __declspec(thread) MEM_CONTEXT etMemContextS;
// src: PC_PDB_2019 (AutoMemContext)
class AutoMemContext {
    MEM_CONTEXT previous;
public:
    AutoMemContext(MEM_CONTEXT value) {
        previous = etMemContextS;
        etMemContextS = value;
    }
    ~AutoMemContext() { etMemContextS = previous; }
};

struct BSTSmartPointerIntrusiveRefCount;
template<class T, class Policy = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer {
    T* ptr;
public:
    T* operator->() const { return ptr; }
};


template<class T, class Allocator = BSTArrayHeapAllocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    typedef BSTArrayConstIterator<T> const_iterator;
    bool empty() const { return size == 0; }
    const_iterator begin() const {
        return const_iterator(empty() ? 0 : static_cast<const T*>(this->data));
    }
    const_iterator end() const {
        return const_iterator(empty() ? 0 : static_cast<const T*>(this->data) + size);
    }
};

namespace BSScript {
class IVMSaveLoadInterface;
struct IHandleReaderWriter;
class IVirtualMachine;
}

namespace BSStorageDefs {
enum ErrorCode { kSuccess = 0 };
struct StreamBuffer {
    char* pBuffer;
    unsigned __int64 uiSize;
    char* pCurrent;
};
}

// src: PC_PDB_2019 (class BSStorage, 0x20: BSIntrusiveRefCounted base at +8, upStreamBuffer +0x10, UseStreamBuffer +0x18)
class BSStorage {
public:
    virtual ~BSStorage();
    virtual void GetSize();
    virtual void GetPosition();
    virtual void Seek();
    virtual void Read();
    virtual BSStorageDefs::ErrorCode Write(unsigned __int64 auiNumBytes, const char* apBytes) = 0;

    template <class T>
    BSStorageDefs::ErrorCode SaveData(const T& aData) {
        BSStorageDefs::ErrorCode eResult;
        if (UseStreamBuffer && pStreamBuffer) {
            eResult = PrepareStreamBuffer(sizeof(T));
            if (eResult == BSStorageDefs::kSuccess) {
                BSStorageDefs::StreamBuffer* pBuffer = pStreamBuffer;
                *reinterpret_cast<T*>(pBuffer->pCurrent) = aData;
                pBuffer->pCurrent += sizeof(T);
            }
        } else {
            eResult = Write(sizeof(T), reinterpret_cast<const char*>(&aData));
        }
        return eResult;
    }

    volatile unsigned int uiRefCount;
    BSStorageDefs::StreamBuffer* pStreamBuffer;
    bool UseStreamBuffer;
protected:
    BSStorageDefs::ErrorCode PrepareStreamBuffer(unsigned __int64 auiSize);
};

namespace GameScript {
namespace Internal {
class DistanceEventData {
public:
    bool Save(BSStorage& arStorage, const BSScript::IVMSaveLoadInterface& aSaveLoadInterface, const BSScript::IHandleReaderWriter& aHandleReaderWriter) const;
};
}

class DistanceEventHandler {
public:
    virtual ~DistanceEventHandler();
    bool SaveGame(const BSScript::IVMSaveLoadInterface& aSaveLoadInterface, const BSScript::IHandleReaderWriter& aHandleReaderWriter, BSStorage& arStorage) const;
private:
    uint64_t singleton;
    BSTSmartPointer<BSScript::IVirtualMachine> pVM;
    mutable BSSpinLock DistanceLock;
    BSTArray<BSTSmartPointer<Internal::DistanceEventData> > DistanceEventA;
    uint32_t uiNextDistanceEventToCheck;
};
}

// src: PC_PDB_2019 0x14147a690
bool GameScript::DistanceEventHandler::SaveGame(const BSScript::IVMSaveLoadInterface& aSaveLoadInterface, const BSScript::IHandleReaderWriter& aHandleReaderWriter, BSStorage& arStorage) const {
    AutoMemContext kContext(kScriptContext);
    BSAutoLock<BSSpinLock> kLocker(DistanceLock);
    uint32_t uiCount = DistanceEventA.size;
    bool bResult = arStorage.SaveData(uiCount) == BSStorageDefs::kSuccess;
    if (bResult) {
        for (auto& spEvent : DistanceEventA) {
            bResult = spEvent->Save(arStorage, aSaveLoadInterface, aHandleReaderWriter);
            if (!bResult)
                break;
        }
    }
    return bResult;
}
}   // namespace ns_GameScript_DistanceEventHandler_SaveGame

// @f4 0x14147a800  game/script/eventhandlers/BGSGameScriptDistanceEventHandler.cpp:441
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_GameScript_DistanceEventHandler_LoadGame {
#define BSTARRAY_SPECIAL_MEMBERS

enum MEM_CONTEXT { kScriptContext = 0x12 };
extern __declspec(thread) MEM_CONTEXT etMemContextS;
// src: PC_PDB_2019 (AutoMemContext)
class AutoMemContext {
    MEM_CONTEXT previous;
public:
    AutoMemContext(MEM_CONTEXT value) {
        previous = etMemContextS;
        etMemContextS = value;
    }
    ~AutoMemContext() { etMemContextS = previous; }
};

struct BSTSmartPointerIntrusiveRefCount;
// src: PC_PDB_2019 (BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>)
template<class T, class RefManager = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer {
public:
    BSTSmartPointer() : pObject(0) {}
    BSTSmartPointer(const BSTSmartPointer& arOther) : pObject(arOther.pObject) {
        if (pObject)
            _InterlockedIncrement((long*)&pObject->uiRefCount);
    }
    ~BSTSmartPointer() {
        if (pObject && _InterlockedDecrement((long*)&pObject->uiRefCount) == 0)
            delete pObject;
    }
    T* operator->() const { return pObject; }
    T& operator*() const { return *pObject; }
    operator T*() const { return pObject; }
    T* pObject;
};

template<class T, class Allocator = BSTArrayHeapAllocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* QData() { return static_cast<T*>(this->data); }
    unsigned int AddUninitializedItem() {
        unsigned int uiCapacity = this->capacity;
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        return AddUninitialized(functor, uiCapacity, sizeof(T));
    }
    unsigned int Add(const T& arItem) {
        unsigned int uiIndex = AddUninitializedItem();
        if (uiIndex != (unsigned int)-1)
            new (QData() + uiIndex) T(arItem);
        return uiIndex;
    }
};

namespace BSStorageDefs {
enum ErrorCode { kSuccess = 0 };
struct StreamBuffer;
}

// src: PC_PDB_2019 (class BSStorage, 0x20: BSIntrusiveRefCounted base at +8, upStreamBuffer +0x10, UseStreamBuffer +0x18)
class BSStorage {
public:
    virtual ~BSStorage();
    virtual void GetSize();
    virtual void GetPosition();
    virtual void Seek();
    virtual BSStorageDefs::ErrorCode Read(unsigned __int64 auiNumBytes, char* apBytes) const = 0;

    template <class T>
    BSStorageDefs::ErrorCode LoadData(T& arData) const {
        T kData;
        BSStorageDefs::ErrorCode eResult = Read(sizeof(T), reinterpret_cast<char*>(&kData));
        if (eResult == BSStorageDefs::kSuccess)
            arData = kData;
        return eResult;
    }

    unsigned int uiRefCount;
    BSStorageDefs::StreamBuffer* pStreamBuffer;
    bool UseStreamBuffer;
};

namespace BSScript {
class IVMSaveLoadInterface;
struct IHandleReaderWriter;
class IVirtualMachine;
// src: map names (BSScript::Object: DecRef 0x1426ed210 and ~Object 0x1426ebfa0 are out of line; freed through the memory manager, as the kept 0x14147e820 shows)
class Object {
public:
    ~Object();
    unsigned int DecRef();
    static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }
};
}

// The script object's smart pointer: the count is dropped out of line, the object is deleted when it reaches zero.
template <>
class BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> {
public:
    BSTSmartPointer() : pObject(0) {}
    ~BSTSmartPointer() {
        BSScript::Object* pObj = pObject;
        if (pObj && pObj->DecRef() == 0)
            delete pObj;
    }
    BSScript::Object* pObject;
};

namespace GameScript {
namespace Internal {
// src: map names (GameScript::Internal::DistanceEventData: the count at +0, the script object at +8; its destructor
// is inline and its scalar deleting destructor 0x14147e820 is not virtual)
class DistanceEventData {
public:
    static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }
    // Q14: noalias on LoadAndCreate keeps spdata in a register through the array add (no reload, no null test), as in the verified sibling LOSEventHandler::LoadGame 0x141330490.
    __declspec(noalias) static bool LoadAndCreate(const BSStorage& aStorage, const BSScript::IVMSaveLoadInterface& aSaveLoadInterface, const BSScript::IHandleReaderWriter& aHandleReaderWriter, BSScript::IVirtualMachine& arVM, BSTSmartPointer<DistanceEventData>& arspData);
    unsigned int uiRefCount;     // 0x00
    BSTSmartPointer<BSScript::Object> spObject;   // 0x08
};
}

// src: PC_PDB_2019 (GameScript::DistanceEventHandler, 56 bytes)
class DistanceEventHandler {
public:
    virtual ~DistanceEventHandler();
    bool LoadGame(const BSScript::IVMSaveLoadInterface& aSaveLoadInterface, const BSScript::IHandleReaderWriter& aHandleReaderWriter, const BSStorage& aStorage, bool& arDataValid);
private:
    uint64_t singleton;
    BSTSmartPointer<BSScript::IVirtualMachine> pVM;
    mutable BSSpinLock DistanceLock;
    BSTArray<BSTSmartPointer<Internal::DistanceEventData> > DistanceEventA;
};
}

// src: PC_PDB_2019 0x14147a800
bool GameScript::DistanceEventHandler::LoadGame(const BSScript::IVMSaveLoadInterface& aSaveLoadInterface, const BSScript::IHandleReaderWriter& aHandleReaderWriter, const BSStorage& aStorage, bool& arDataValid) {
    AutoMemContext kContext(kScriptContext);
    BSAutoLock<BSSpinLock> kLocker(DistanceLock);
    uint32_t uiNumEvents = 0;
    bool bResult = aStorage.LoadData(uiNumEvents) == BSStorageDefs::kSuccess;
    for (uint32_t i = 0; i < uiNumEvents && bResult; ++i) {
        BSTSmartPointer<Internal::DistanceEventData> spdata;
        bResult = Internal::DistanceEventData::LoadAndCreate(aStorage, aSaveLoadInterface, aHandleReaderWriter, *pVM, spdata);
        if (spdata)
            DistanceEventA.Add(spdata);
        else
            arDataValid = false;
    }
    return bResult;
}
}   // namespace ns_GameScript_DistanceEventHandler_LoadGame
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x14147aac0  game/script/eventhandlers/BGSGameScriptDistanceEventHandler.cpp:484
namespace ns_GameScript_DistanceEventHandler_RegisterForDistanceGreaterThanEvent {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context

struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext() throw() { etMemContextS = saved; }

    uint32_t saved;
};

namespace BSScript { class Object; }

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class Policy>
class BSTSmartPointer
{
public:
    T* pPtr;
};

namespace GameScript
{
    class DistanceEventHandler
    {
    public:
        void RegisterForDistanceGreaterThanEvent(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>& apObject, unsigned __int64 ahObj1, unsigned __int64 ahObj2, float afDistance);

    private:
        void RegisterForDistanceEventImpl(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>& apObject, unsigned __int64 ahObj1, unsigned __int64 ahObj2, unsigned char aeType, float afDistance);

        void* vtable;                   // 0x00
        char pad08[0x10];
        BSSpinLock DistanceLock;        // 0x18
    };
}

// src: PC_PDB_2019 0x14147aac0
void GameScript::DistanceEventHandler::RegisterForDistanceGreaterThanEvent(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>& apObject, unsigned __int64 ahObj1, unsigned __int64 ahObj2, float afDistance)
{
    ScopedMemoryContext memoryContext(0x12);
    BSAutoLock<BSSpinLock> guard(DistanceLock);
    RegisterForDistanceEventImpl(apObject, ahObj1, ahObj2, 1, afDistance);
}
}   // namespace ns_GameScript_DistanceEventHandler_RegisterForDistanceGreaterThanEvent

// @f4 0x14147ad70  game/script/eventhandlers/BGSGameScriptDistanceEventHandler.cpp:537
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_GameScript_DistanceEventHandler_ForceReleaseObject {
// DistanceEventHandler::ForceReleaseObject: drops every distance event that involves the object (an inlined ConditionalRemove with a lambda).
#define BSTARRAY_SPECIAL_MEMBERS

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* operator->() const { return pPtr; }
    operator bool() const { return pPtr != 0; }

    T* pPtr;
};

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
    // The iterator to an index (null in an empty array).
    template <class Array>
    BSTArrayIterator(Array& arArray, uint32_t auiIndex)
    {
        if (!arArray.size)
            pEntry = 0;
        else
            pEntry = static_cast<T*>(arArray.data) + auiIndex;
    }
    T& operator*() const { return *pEntry; }
    BSTArrayIterator& operator++()
    {
        ++pEntry;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& arOther) const { return pEntry != arOther.pEntry; }

    T* pEntry;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;

    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(this->data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(this->data) + size); }

    void Remove(uint32_t auiIndex, uint32_t auiCount);   // out of line for this element type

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

    void RemoveFast(uint32_t auiIndex, uint32_t auiCount);   // out of line for this element type
    iterator RemoveFast(iterator aIter)
    {
        const uint32_t uiIndex = static_cast<uint32_t>(aIter.pEntry - static_cast<T*>(this->data));
        RemoveFast(uiIndex, 1);
        return iterator(*this, uiIndex);
    }

    // Removes the item at the iterator, keeping the order; gives the iterator to the item now at its place.
    iterator RemoveAt(iterator aIter)
    {
        const uint32_t uiIndex = static_cast<uint32_t>(aIter.pEntry - static_cast<T*>(this->data));
        Remove(uiIndex, 1);
        return iterator(*this, uiIndex);
    }
};

namespace BSScript
{
    class IVirtualMachine;
}

namespace GameScript
{
    namespace Internal
    {
        class DistanceEventData
        {
        public:
            uint64_t uiUnk00;
            uint64_t uiUnk08;
            uint64_t uiObjectA;     // 10
            uint64_t uiObjectB;     // 18
        };
    }

    // The closure of the release lambda (captures the object by value).
    struct ReleaseObjectFunctor
    {
        uint64_t uiObject;

        BSContainer::ForEachResult operator()(BSTSmartPointer<Internal::DistanceEventData>& aspData, bool& abShouldDelete) const
        {
            if (aspData && (aspData->uiObjectA == uiObject || aspData->uiObjectB == uiObject))
                abShouldDelete = true;
            return BSContainer::kContinue;
        }
    };

    // src: PC_PDB_2019 (class GameScript::DistanceEventHandler, 0x38 bytes)
    class DistanceEventHandler
    {
    public:
        virtual ~DistanceEventHandler();

        void ForceReleaseObject(uint64_t aObject);

        char cSingletonBase;                                                        // 08 BSTSingletonSDM
        BSTSmartPointer<BSScript::IVirtualMachine> pVM;                             // 10
        BSSpinLock DistanceLock;                                                    // 18
        BSTArray<BSTSmartPointer<Internal::DistanceEventData>, BSTArrayHeapAllocator> DistanceEventA;   // 20
    };

    // src: PC_PDB_2019 0x14147ad70
    void DistanceEventHandler::ForceReleaseObject(uint64_t aObject)
    {
        BSAutoLock<BSSpinLock> kLock(DistanceLock);
        ReleaseObjectFunctor kFunctor = { aObject };
        DistanceEventA.ConditionalRemove(kFunctor, false);
    }
}
}   // namespace ns_GameScript_DistanceEventHandler_ForceReleaseObject
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x14147ae90  game/script/eventhandlers/BGSGameScriptDistanceEventHandler.cpp:550
namespace ns_GameScript_DistanceEventHandler_HandleChanged {

template <class T>
struct PtrArray {
    BSTArrayIterator<T> begin()
    {
        T* first = 0;
        if (size) {
            first = data;
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (!size) {
            last = 0;
        } else {
            last = data + size;
        }
        return BSTArrayIterator<T>(last);
    }

    T* data;
    uint32_t capacity;
    uint32_t pad;
    uint32_t size;
};

struct Registration {
    uint8_t unk00[0x10];
    uint64_t first;     // +0x10
    uint64_t second;    // +0x18
};

namespace GameScript {
class DistanceEventHandler {
public:
    void HandleChanged(uint64_t aOldHandle, uint64_t aNewHandle);

    uint8_t unk00[0x18];
    BSSpinLock lock;                                    // +0x18
    PtrArray<Registration*> registrations;   // +0x20
};
}

// src: PC_PDB_2019 0x14147ae90
// Swaps every use of the old handle for the new one in the distance registrations, under the lock.
void GameScript::DistanceEventHandler::HandleChanged(uint64_t aOldHandle, uint64_t aNewHandle)
{
    BSAutoLock<BSSpinLock> guard(lock);
    for (Registration* registration : registrations) {
        if (registration) {
            if (registration->first == aOldHandle) {
                registration->first = aNewHandle;
            }
            if (registration->second == aOldHandle) {
                registration->second = aNewHandle;
            }
        }
    }
}
}   // namespace ns_GameScript_DistanceEventHandler_HandleChanged

// @f4 0x14147af60  game/script/eventhandlers/BGSGameScriptDistanceEventHandler.cpp:563
namespace ns_GameScript_DistanceEventHandler_DumpDistanceInfoToLog {
// BSScript::ICachedErrorMessage built by hand: the lambda functor vtables are data.
struct CachedErrorMessage {
  const void *vftable;
  const void *Functor;
  BSFixedString sCachedValue;
};

extern void BSScript_ICachedErrorMessage_ctor(CachedErrorMessage *apThis); // ICachedErrorMessage ctor
extern void BSScript_ICachedErrorMessage_dtor(CachedErrorMessage *apThis); // ICachedErrorMessage dtor
extern void BSFixedString_ctor(BSFixedString *apThis);      // BSFixedString ctor
extern void BSFixedString_dtor(BSFixedString *apThis);      // BSFixedString dtor

// CachedErrorMessageImpl<const char*> vtable
extern const void *BSScript_Internal_CachedErrorMessageImpl_char_vftable;
// CachedErrorMessageImpl<lambda> vtable (one registration)
extern const void *BSScript_Internal_CachedErrorMessageImpl_lambda_403c2f17_vftable;

struct IVirtualMachine {
  void **__vftable;
};

namespace GameScript {
namespace Internal {
struct DistanceEventData;
}

struct DistanceEventPtr {
  Internal::DistanceEventData *pData;
};

struct DistanceEventArray : BSTArrayHeapAllocator, BSTArrayBase {
  struct const_iterator {
    const DistanceEventPtr *current;
    const_iterator(const DistanceEventPtr *p) : current(p) {}
    const DistanceEventPtr &operator*() const { return *current; }
    const_iterator &operator++() { ++current; return *this; }
    bool operator!=(const const_iterator &other) const { return current != other.current; }
  };
  const_iterator begin() const { return !size ? 0 : static_cast<DistanceEventPtr *>(data); }
  const_iterator end() const { return !size ? 0 : static_cast<DistanceEventPtr *>(data) + size; }
};

class DistanceEventHandler {
public:
  virtual ~DistanceEventHandler();
  void *singleton;
  IVirtualMachine *pVM;
  mutable BSSpinLock DistanceLock;
  DistanceEventArray DistanceEventA;

  void DumpDistanceInfoToLog() const;
};

struct DumpClosure {
  const DistanceEventPtr *pEvent;
  void *pPolicy;
};

typedef void *(*GetPolicyFn)(IVirtualMachine *);
typedef void (*TraceFn)(IVirtualMachine *, const CachedErrorMessage *, int);

// src: PC_PDB_2019 0x14147af60
void DistanceEventHandler::DumpDistanceInfoToLog() const {
  void *pPolicy = ((GetPolicyFn)pVM->__vftable[51])(pVM);
  BSAutoLock<BSSpinLock> locker(DistanceLock);
  {
    IVirtualMachine *vm = pVM;
    CachedErrorMessage msg;
    BSScript_ICachedErrorMessage_ctor(&msg);
    msg.vftable = &BSScript_Internal_CachedErrorMessageImpl_char_vftable;
    msg.Functor = "Distance registrations:";
    BSFixedString_ctor(&msg.sCachedValue);
    ((TraceFn)vm->__vftable[61])(vm, &msg, 0);
    BSFixedString_dtor(&msg.sCachedValue);
    BSScript_ICachedErrorMessage_dtor(&msg);
  }
  for (DistanceEventArray::const_iterator it = DistanceEventA.begin(), end = DistanceEventA.end(); it != end; ++it) {
    if ((*it).pData) {
      IVirtualMachine *vm = pVM;
      DumpClosure closure;
      closure.pEvent = &*it;
      closure.pPolicy = pPolicy;
      CachedErrorMessage msg;
      BSScript_ICachedErrorMessage_ctor(&msg);
      msg.vftable = &BSScript_Internal_CachedErrorMessageImpl_lambda_403c2f17_vftable;
      msg.Functor = &closure;
      BSFixedString_ctor(&msg.sCachedValue);
      ((TraceFn)vm->__vftable[61])(vm, &msg, 0);
      BSFixedString_dtor(&msg.sCachedValue);
      BSScript_ICachedErrorMessage_dtor(&msg);
    }
  }
}
} // namespace GameScript
}   // namespace ns_GameScript_DistanceEventHandler_DumpDistanceInfoToLog

// @f4 0x14147b100  game/script/eventhandlers/BGSGameScriptDistanceEventHandler.cpp:585
#pragma push_macro("VSLOT")
namespace ns_GameScript_DistanceEventHandler_DumpEventInformationToLog {
// GameScript::DistanceEventHandler::DumpEventInformationToLog: builds the indented line prefix ("%s\t"), logs the
// handler line through a cached error message (severity kInfo), then under DistanceLock asks every distance event to
// dump itself if it matches the object/script, passing the VM.
// No exception frame in the game: builds without /EHsc. Port of the matched LOSEventHandler twin 0x141330eb0.
// Q14: CachedErrorMessageImpl<lambda_6706071d475a9d1117345e8a9240351a>'s vtable cannot bind by name (VC2012 lambda
// hashes depend on the source path), so a novtable stand-in installs extern BSScript_Internal_CachedErrorMessageImpl_lambda_6706071d_vftable as the vptr (user OK 2026-12-03).

namespace BSStringPool {
class Entry;
}

class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();

    BSStringPool::Entry* pData;
};



struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
    T* ptr;
public:
    T* operator->() const { return ptr; }
    T& operator*() const { return *ptr; }
    operator bool() const { return ptr != 0; }
};


template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    typedef BSTArrayConstIterator<T> const_iterator;
    bool empty() const { return size == 0; }
    const_iterator begin() const {
        return const_iterator(empty() ? 0 : static_cast<const T*>(this->data));
    }
    const_iterator end() const {
        return const_iterator(empty() ? 0 : static_cast<const T*>(this->data) + size);
    }
};

namespace BSScript {
class ICachedErrorMessage {
public:
    ICachedErrorMessage();
    virtual ~ICachedErrorMessage();
    virtual void GetErrorMessage(BSFixedString& arMessage) const = 0;
};

namespace Internal {
template <class T>
class __declspec(novtable) CachedErrorMessageVtable : public ICachedErrorMessage {
protected:
    // Q14: stand-in vptr store for the lambda-named vtable (see file header)
    CachedErrorMessageVtable() { *reinterpret_cast<const void* const**>(this) = T::Vtable(); }
};

template <class T>
class __declspec(novtable) CachedErrorMessageImpl : public CachedErrorMessageVtable<T> {
public:
    CachedErrorMessageImpl(const T& arFunctor) : rFunctor(arFunctor) {}
    virtual void GetErrorMessage(BSFixedString& arMessage) const;

    const T& rFunctor;                     // 08
    mutable BSFixedString sCachedMessage;  // 10
};
}

class ErrorLogger {
public:
    enum Severity { kInfo = 0, kWarning, kError, kFatal };

    template <class T>
    void PostError(const T& arFunctor, Severity aeSeverity) {
        PostCachedError(Internal::CachedErrorMessageImpl<T>(arFunctor), aeSeverity);
    }

private:
    void PostCachedError(const ICachedErrorMessage& arError, Severity aeSeverity);
};

class IObjectHandlePolicy;

class IVirtualMachine {
public:
#define VSLOT(n) virtual void VirtualSlot##n();
    VSLOT(0) VSLOT(1) VSLOT(2) VSLOT(3) VSLOT(4) VSLOT(5) VSLOT(6) VSLOT(7) VSLOT(8) VSLOT(9)
    VSLOT(10) VSLOT(11) VSLOT(12) VSLOT(13) VSLOT(14) VSLOT(15) VSLOT(16) VSLOT(17) VSLOT(18) VSLOT(19)
    VSLOT(20) VSLOT(21) VSLOT(22) VSLOT(23) VSLOT(24) VSLOT(25) VSLOT(26) VSLOT(27) VSLOT(28) VSLOT(29)
    VSLOT(30) VSLOT(31) VSLOT(32) VSLOT(33) VSLOT(34) VSLOT(35) VSLOT(36) VSLOT(37) VSLOT(38) VSLOT(39)
    VSLOT(40) VSLOT(41) VSLOT(42) VSLOT(43) VSLOT(44) VSLOT(45) VSLOT(46) VSLOT(47) VSLOT(48) VSLOT(49)
    VSLOT(50)
#undef VSLOT
    virtual IObjectHandlePolicy& GetObjectHandlePolicy() const = 0;   // +0x198
};
}

extern const void* const BSScript_Internal_CachedErrorMessageImpl_lambda_6706071d_vftable[];   // vtable of CachedErrorMessageImpl<lambda_6706071d475a9d1117345e8a9240351a>

namespace GameScript {
namespace Internal {
class DistanceEventData {
public:
    void DumpToLogIfMatches(const char* apLinePrefix, unsigned __int64 aObject, const BSFixedString& aScriptName,
                            const BSScript::IVirtualMachine& arVM) const;
};
}

class DistanceEventHandler {
public:
    virtual ~DistanceEventHandler();
    void DumpEventInformationToLog(const char* apLinePrefix, unsigned __int64 aObject, const BSFixedString& aScriptName, BSScript::ErrorLogger& arLogger) const;
private:
    uint64_t singleton;
    BSTSmartPointer<BSScript::IVirtualMachine> pVM;
    mutable BSSpinLock DistanceLock;
    BSTArray<BSTSmartPointer<Internal::DistanceEventData> > DistanceEventA;
};

// the log lambda's closure: [apLinePrefix]
struct DumpEventInformationClosure {
    const char* apLinePrefix;
    static const void* const* Vtable() { return BSScript_Internal_CachedErrorMessageImpl_lambda_6706071d_vftable; }
};
}

// src: PC_PDB_2019 0x14147b100
void GameScript::DistanceEventHandler::DumpEventInformationToLog(const char* apLinePrefix, unsigned __int64 aObject, const BSFixedString& aScriptName, BSScript::ErrorLogger& arLogger) const {
    BSStringT<char, 64, FixedLengthMemoryManagementPol> indentedPrefix;
    indentedPrefix.SPrintF("%s\t", apLinePrefix);
    DumpEventInformationClosure kFunctor = { apLinePrefix };
    arLogger.PostError(kFunctor, BSScript::ErrorLogger::kInfo);
    BSAutoLock<BSSpinLock> kLocker(DistanceLock);
    for (auto& spEvent : DistanceEventA) {
        if (spEvent)
            spEvent->DumpToLogIfMatches(indentedPrefix.c_str(), aObject, aScriptName, *pVM);
    }
}
}   // namespace ns_GameScript_DistanceEventHandler_DumpEventInformationToLog
#pragma pop_macro("VSLOT")

// @f4 0x14147b260  game/script/eventhandlers/BGSGameScriptDistanceEventHandler.cpp:614
namespace ns_GameScript_DistanceEventHandler_RegisterForDistanceEventImpl {
extern char MemoryManager_Instance_cbuffer[];          // cbuffer
extern unsigned int MemoryManager_Instance_uiinitFence;    // uiinitFence

class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    void* Allocate(size_t uiSize, unsigned int uiAlignment, bool bAligned);
    void Deallocate(void* pMemory, bool bAligned);

protected:
    static void UpdateInitState(char* pBuffer, unsigned int* pFence);
};

template <class T>
class BSTArrayIterator {
public:
    BSTArrayIterator(T* apEntry) : pEntry(apEntry) {}
    BSTArrayIterator& operator=(const BSTArrayIterator& aRhs)
    {
        if (this != &aRhs)
            pEntry = aRhs.pEntry;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& aRhs) const { return pEntry != aRhs.pEntry; }
    BSTArrayIterator& operator++() { ++pEntry; return *this; }
    T* operator->() const { return pEntry; }

    T* pEntry;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    typedef BSTArrayIterator<T> iterator;
    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(this->data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(this->data) + size); }

    uint32_t Add(const T& aItem)
    {
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        uint32_t uiIndex = AddUninitialized(functor, this->capacity, sizeof(T));
        if (uiIndex != 0xFFFFFFFF)
            new (static_cast<T*>(this->data) + uiIndex) T(aItem);
        return uiIndex;
    }
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount {
    static void Acquire(T* apPtr) { apPtr->IncRef(); }
    static void Release(T* apPtr)
    {
        if (apPtr->DecRef() == 0)
            delete apPtr;
    }
};

template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer(T* apPtr) : pPtr(apPtr)
    {
        if (pPtr)
            RefManager<T>::Acquire(pPtr);
    }
    BSTSmartPointer(const BSTSmartPointer& aOther) : pPtr(aOther.pPtr)
    {
        if (aOther.pPtr)
            RefManager<T>::Acquire(aOther.pPtr);
    }
    ~BSTSmartPointer()
    {
        T* pObject = pPtr;
        if (pObject)
            RefManager<T>::Release(pObject);
    }
    T* pPtr;
};

namespace BSScript {
class IVirtualMachine;

class Object {
public:
    ~Object();

    static void operator delete(void* pMemory) { MemoryManager::GetSingleton().Deallocate(pMemory, false); }

    void IncRef();
    uint32_t DecRef();
};
}

namespace GameScript {
namespace Internal {

class DistanceEventData {
public:
    enum EventType {};

    DistanceEventData(const BSTSmartPointer<BSScript::Object>& apObject, uint64_t ahObj1, uint64_t ahObj2, EventType aeType, float afDistance)
        : uiRefCount(0), spObject(apObject), hObj1(ahObj1), hObj2(ahObj2), fDistanceSquared(afDistance * afDistance), eType(aeType)
    {
    }
    static void* operator new(size_t uiSize) { return MemoryManager::GetSingleton().Allocate(uiSize, 0, false); }
    static void operator delete(void* pMemory) { MemoryManager::GetSingleton().Deallocate(pMemory, false); }

    void IncRef() { _InterlockedIncrement(&uiRefCount); }
    uint32_t DecRef() { return _InterlockedDecrement(&uiRefCount); }

    long uiRefCount;                              // guess
    BSTSmartPointer<BSScript::Object> spObject;   // guess
    uint64_t hObj1;                               // guess
    uint64_t hObj2;                               // guess
    float fDistanceSquared;                       // guess
    EventType eType;                              // guess
};

}

template <class T>
struct BSTSingletonSDMOpStaticBuffer;

template <class T, template <class> class Policy>
struct BSTSingletonSDM {
    uint8_t cUnknown;   // meaning unknown
};

class DistanceEventHandler : public BSTSingletonSDM<DistanceEventHandler, BSTSingletonSDMOpStaticBuffer> {
public:
    virtual ~DistanceEventHandler();

private:
    void RegisterForDistanceEventImpl(const BSTSmartPointer<BSScript::Object>& apObject, uint64_t ahObj1, uint64_t ahObj2, uint8_t aeType, float afDistance);

    BSTSmartPointer<BSScript::IVirtualMachine> pVM;
    BSSpinLock DistanceLock;
    BSTArray<BSTSmartPointer<Internal::DistanceEventData>, BSTArrayHeapAllocator> DistanceEventA;
};

// src: PC_PDB_2019 0x14147b260
void DistanceEventHandler::RegisterForDistanceEventImpl(const BSTSmartPointer<BSScript::Object>& apObject, uint64_t ahObj1, uint64_t ahObj2, uint8_t aeType, float afDistance)
{
    if (aeType < 2) {
        Internal::DistanceEventData::EventType eType = static_cast<Internal::DistanceEventData::EventType>(aeType);
        BSTArray<BSTSmartPointer<Internal::DistanceEventData>, BSTArrayHeapAllocator>& rEvents = DistanceEventA;
        BSTArray<BSTSmartPointer<Internal::DistanceEventData>, BSTArrayHeapAllocator>::iterator it(0);
        it = rEvents.begin();
        BSTArray<BSTSmartPointer<Internal::DistanceEventData>, BSTArrayHeapAllocator>::iterator itEnd = rEvents.end();
        for (; it != itEnd; ++it) {
            Internal::DistanceEventData* pData = it->pPtr;
            if (pData && pData->spObject.pPtr == apObject.pPtr
                && ((ahObj1 == pData->hObj1 && ahObj2 == pData->hObj2) || (ahObj1 == pData->hObj2 && ahObj2 == pData->hObj1))
                && pData->eType == eType) {
                pData->fDistanceSquared = afDistance * afDistance;
                return;
            }
        }
        BSTSmartPointer<Internal::DistanceEventData> spData(new Internal::DistanceEventData(apObject, ahObj1, ahObj2, eType, afDistance));
        DistanceEventA.Add(spData);
    }
}

}
}   // namespace ns_GameScript_DistanceEventHandler_RegisterForDistanceEventImpl

// @f4 0x14147b6c0  game/script/eventhandlers/BGSGameScriptDistanceEventHandler.cpp:199
namespace ns_GameScript_Internal_DistanceEventData_LoadAndCreate {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(char *, unsigned *);
extern void *MemoryManager_Allocate(MemoryManager *, size_t, unsigned, bool);
extern void *GameScript_Internal_DistanceEventData_scalar_deleting_dtor(void *, unsigned);
class BSFixedString {
  void *entry;

public:
  BSFixedString();
  ~BSFixedString();
};
class BSStorage {
public:
  virtual ~BSStorage();
  virtual size_t GetSize() const;
  virtual size_t GetPosition() const;
  virtual unsigned Seek(size_t, unsigned) const;
  virtual unsigned Read(size_t, void *) const;
  template <class T> bool read(T &value) const {
    T local;
    if (Read(sizeof(T), &local))
      return false;
    value = local;
    return true;
  }
};
struct BSTSmartPointerIntrusiveRefCount {};
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
  T *ptr;
  BSTSmartPointer(T *p) : ptr(p) {
    if (p)
      _InterlockedIncrement(&p->count);
  }
  ~BSTSmartPointer() {
    if (ptr)
      ptr->Release();
  }
  void operator=(T *rhs) {
    if (rhs != ptr) {
      T *old = ptr;
      if (rhs)
        _InterlockedIncrement(&rhs->count);
      ptr = rhs;
      if (old)
        old->Release();
    }
  }
  T *operator->() const { return ptr; }
};
namespace BSScript {
struct IHandleReaderWriter {
  struct Methods {
    void *previous[3];
    bool (*read)(const IHandleReaderWriter *, const BSStorage &,
                 unsigned __int64 &);
  } *methods;
};
class IVMSaveLoadInterface {
public:
  struct Methods {
    void *previous[11];
    bool (*resolve)(const IVMSaveLoadInterface *, unsigned __int64, void *);
  } *methods;
};
class IVirtualMachine {
public:
  struct Methods {
    void *previous[61];
    void (*post)(IVirtualMachine *, const void *, unsigned);
  } *methods;
};
} // namespace BSScript
extern const char str_Distance_event_has_negative_squared_dist[];
extern char BSScript_Internal_CachedErrorMessageImpl_char_vftable[], BSScript_Internal_CachedErrorMessageImpl_lambda_7bc3597f_vftable[];
extern void BSScript_ICachedErrorMessage_ctor(void *);
extern void BSScript_ICachedErrorMessage_dtor(void *);
struct CachedError {
  struct Header {
    void *table;
    const void *payload;
    Header(void *vt, const void *data) {
      BSScript_ICachedErrorMessage_ctor(this);
      table = vt;
      payload = data;
    }
    ~Header() { BSScript_ICachedErrorMessage_dtor(this); }
  } header;
  BSFixedString text;
  CachedError(void *vt, const void *data) : header(vt, data) {}
};
namespace GameScript {
namespace Internal {
class DistanceEventData {
public:
  volatile long count;
  void *pObject;
  unsigned __int64 hObj1, hObj2;
  float fDistanceSq;
  unsigned eEventType;
  DistanceEventData()
      : count(0), pObject(0), hObj1(0), hObj2(0), fDistanceSq(0),
        eEventType(0) {}
  static void *operator new(size_t size) throw() {
    if (MemoryManager_Instance_uiinitFence != 2)
      MemoryManager_UpdateInitState(reinterpret_cast<char *>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
  }
  void Release() {
    if (!_InterlockedDecrement(&count))
      GameScript_Internal_DistanceEventData_scalar_deleting_dtor(this, 1);
  }
  static bool LoadAndCreate(const BSStorage &,
                            const BSScript::IVMSaveLoadInterface &,
                            const BSScript::IHandleReaderWriter &,
                            BSScript::IVirtualMachine &,
                            BSTSmartPointer<DistanceEventData> &);
};
// src: PC_PDB_2019 0x14147b6c0
bool DistanceEventData::LoadAndCreate(
    const BSStorage &aStorage,
    const BSScript::IVMSaveLoadInterface &aSaveLoadInterface,
    const BSScript::IHandleReaderWriter &aHandleReaderWriter,
    BSScript::IVirtualMachine &arVM,
    BSTSmartPointer<DistanceEventData> &arNewData) {
  BSTSmartPointer<DistanceEventData> data(new DistanceEventData);
  unsigned __int64 uiobjectID = 0;
  struct StoredEventType {
    unsigned char value;
  } storedEventType;
  bool loaded =
      aStorage.read(uiobjectID) &&
      aHandleReaderWriter.methods->read(&aHandleReaderWriter, aStorage,
                                        data->hObj1) &&
      aHandleReaderWriter.methods->read(&aHandleReaderWriter, aStorage,
                                        data->hObj2) &&
      (aStorage.Read(sizeof(storedEventType), &storedEventType) == 0) &&
      storedEventType.value < 2;
  if (loaded) {
    data->eEventType = storedEventType.value;
    loaded = aStorage.read(data->fDistanceSq);
  }
  if (data->fDistanceSq < 0) {
    {
      CachedError message(BSScript_Internal_CachedErrorMessageImpl_char_vftable, str_Distance_event_has_negative_squared_dist);
      arVM.methods->post(&arVM, &message, 1);
    }
    data->fDistanceSq = -data->fDistanceSq;
  }
  if (loaded) {
    if (aSaveLoadInterface.methods->resolve(&aSaveLoadInterface, uiobjectID,
                                            &data->pObject))
      arNewData = data.ptr;
    else {
      arNewData = 0;
      const unsigned __int64 *id = &uiobjectID;
      CachedError message(BSScript_Internal_CachedErrorMessageImpl_lambda_7bc3597f_vftable, &id);
      arVM.methods->post(&arVM, &message, 2);
    }
  } else
    arNewData = 0;
  return loaded;
}
} // namespace Internal
} // namespace GameScript
}   // namespace ns_GameScript_Internal_DistanceEventData_LoadAndCreate

// @f4 0x14147bbd0  game/script/eventhandlers/BGSGameScriptDistanceEventHandler.cpp:321
namespace ns_GameScript_Internal_DistanceEventData_GetObjectA {
class TESBoundObject;
class TESObjectCELL;
class BGSInventoryList;
class BSActiveGraphIfInactiveEvent;

namespace ActorValueEvents {
    class ActorValueChangedEvent;
}

namespace BGSInventoryListEvent {
    class Event;
}

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle {
public:
    uint32_t m_handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle {
public:
    Handle m_handle;
};

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void DecRefCount() {
        if ((_InterlockedExchangeAdd(&m_uiRefCount, -1) - 1 & 0x3ff) == 0) {
            DeleteThis();
        }
    }

    long m_uiRefCount;
};








struct OBJ_REFR {
    NiPoint3A Angle;
    NiPoint3A Location;
    TESBoundObject* pObjectReference;
};

class TESObjectREFR :
    public TESForm,
    public BSHandleRefObject,
    public BSTEventSink<BSActiveGraphIfInactiveEvent>,
    public BSTEventSink<BSAnimationGraphEvent>,
    public BSTEventSink<BGSInventoryListEvent::Event>,
    public IAnimationGraphManagerHolder,
    public IKeywordFormBase,
    public ActorValueOwner,
    public BSTEventSource<ActorValueEvents::ActorValueChangedEvent> {
public:
    TESObjectCELL* pParentCell;
    OBJ_REFR data;
    LOADED_REF_DATA* pLoadedData;
    BGSInventoryList* pInventoryList;
    BGSInventoryList* spExtraList;
    uint16_t usRefScale;
    uint8_t eModelState;
    bool bPredestroyed;
};

template <class T>
class NiPointer {
public:
    NiPointer(T* apObj = 0) : m_pObject(apObj) {}
    NiPointer(const NiPointer& arOther) : m_pObject(arOther.m_pObject) {}
    ~NiPointer() {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

class TESQuest {
public:
    BSPointerHandle<TESObjectREFR> GetAliasedRef(unsigned int auiAliasID) const;
};

class BGSBaseAlias {
public:
    virtual ~BGSBaseAlias();

    TESQuest* GetOwningQuest() const { return pOwningQuest; }

    void* aliasName;
    TESQuest* pOwningQuest;
    uint32_t aliasID;
};

class BGSRefAlias : public BGSBaseAlias {
};

namespace BSScript {
struct IObjectHandlePolicy {
    virtual ~IObjectHandlePolicy();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v0a();
    virtual void v0b();
    virtual void* GetObjectForHandle(unsigned int auiType, unsigned __int64 ahObj) const;
};
}

inline NiPointer<TESObjectREFR> LookupRefByHandle(const BSPointerHandle<TESObjectREFR>& arHandle) {
    NiPointer<TESObjectREFR> spRef;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(arHandle, spRef);
    return spRef;
}

namespace GameScript {
namespace Internal {
class DistanceEventData {
    static bool GetObjectA(unsigned __int64 ahObj, const BSScript::IObjectHandlePolicy& aHandlePolicy, TESObjectREFR*& arpReference);
};

// src: PC_PDB_2019 0x14147bbd0
bool DistanceEventData::GetObjectA(unsigned __int64 ahObj, const BSScript::IObjectHandlePolicy& aHandlePolicy, TESObjectREFR*& arpReference)
{
    arpReference = static_cast<TESObjectREFR*>(aHandlePolicy.GetObjectForHandle(0x40, ahObj));
    if (!arpReference) {
        BGSRefAlias* paliasedObj = static_cast<BGSRefAlias*>(aHandlePolicy.GetObjectForHandle(0xa1, ahObj));
        TESQuest* pQuest = paliasedObj ? paliasedObj->GetOwningQuest() : 0;
        if (pQuest) {
            NiPointer<TESObjectREFR> spRef = LookupRefByHandle(pQuest->GetAliasedRef(paliasedObj->aliasID));
            arpReference = spRef;
            return arpReference != 0;
        }
    }
    return true;
}
}
}
}   // namespace ns_GameScript_Internal_DistanceEventData_GetObjectA

// @f4 0x14147bf20  game/script/eventhandlers/BGSGameScriptDistanceEventHandler.cpp:370
namespace ns_BGSGameScriptDistanceEventHandler_lambda_80a2a17f_operator_call {
// BGSGameScriptDistanceEventHandler_lambda_80a2a17f_operator_call (Game/Script/EventHandlers/BGSGameScriptDistanceEventHandler.cpp): the DistanceEventHandler lambda
// that sends a script its OnDistanceLessThan / OnDistanceGreaterThan event, with a functor that fills in the two
// references and the distance as the event's arguments.


// src: PC_PDB_2019 (MemoryManager, only what the scrap allocator uses)
class MemoryManager
{
public:
    ScrapHeap* GetThreadScrapHeap();

protected:
    static void UpdateInitState(char* apManager, unsigned int* apState);

    template <class T> friend struct BSTThreadScrapSTLAllocator;
};

extern unsigned int MemoryManager_Instance_uiinitFence;   // MemoryManager singleton init state
extern MemoryManager MemoryManager_Instance_cbuffer;  // MemoryManager singleton

// src: RTTI (BSTThreadScrapSTLAllocator<T>: STL allocator over the thread's scrap heap)
template <class T>
struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    template <class Other>
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator<Other>&) : state(0) {}
    ~BSTThreadScrapSTLAllocator() {}
    T* allocate(size_t count)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager::UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
        return static_cast<T*>(MemoryManager_Instance_cbuffer.GetThreadScrapHeap()->Allocate(count * sizeof(T), 8));
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct BSTSmartPointerIntrusiveRefCount;

namespace BSScript
{
    class Variable;
    class Object;

    // src: PC_PDB_2019 (reference counted callback; the count is at +8)
    class IStackCallbackFunctor
    {
    public:
        virtual ~IStackCallbackFunctor();

        volatile long uiRefCount;   // 08
    };
}

template <class T> class BSScrapArray;

// src: PC_PDB_2019 (BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer()
    {
        T* p = pPtr;
        if (p && _InterlockedDecrement(&p->uiRefCount) == 0)
            delete p;
    }
    T* operator->() const { return pPtr; }

    T* pPtr;
};

// The functor that fills in the event's arguments: it captures the references, the handler lambda and the distance.
// src: RTTI (lambda_a3690e09...)
struct DistanceArgumentsFunctor
{
    TESObjectREFR** ppObj1;
    const void* pOwner;
    TESObjectREFR** ppObj2;
    float* pfDistance;
};

extern const void* std_Func_impl_vftable_lambda_a3690e09;   // the _Func_impl vtable of that lambda

// std::_Callable_base / _Callable_obj: hold the stored functor.
struct CallableBase
{
    template <class T> CallableBase(T&& aVal) : object(aVal) {}
    DistanceArgumentsFunctor object;
};
struct Callable : CallableBase
{
    template <class T> Callable(T&& aVal) : CallableBase(aVal) {}
};

// std::_Func_base: the implementation's vtable.
struct FuncImplBase
{
    FuncImplBase(const void* apVtable) : vftable(apVtable) {}

    const void* vftable;
};

// std::_Func_impl<_Callable_obj<lambda>, BSTThreadScrapSTLAllocator<void>, bool, BSScrapArray<Variable>&>
struct DistanceArgumentsFuncImpl : FuncImplBase
{
    DistanceArgumentsFuncImpl(const DistanceArgumentsFunctor& func,
        const BSTThreadScrapSTLAllocator<DistanceArgumentsFuncImpl>& al = BSTThreadScrapSTLAllocator<DistanceArgumentsFuncImpl>())
        : FuncImplBase(&std_Func_impl_vftable_lambda_a3690e09), callee(func), allocator(al)
    {
    }

    Callable callee;
    BSTThreadScrapSTLAllocator<DistanceArgumentsFuncImpl> allocator;
};

// std::function over the thread scrap heap.  src: PC_PDB_2019
template <class Sig>
class BSTThreadScrapFunction
{
public:
    struct Impl
    {
        virtual void* Copy(void* apWhere) const = 0;
        virtual void* Move(void* apWhere) = 0;
        virtual bool Do_call(BSScrapArray<BSScript::Variable>& arArgs) = 0;
        virtual const void* Target_type() const = 0;
        virtual void Delete_this(bool abDeallocate) = 0;
    };

    BSTThreadScrapFunction(const DistanceArgumentsFunctor& func)
    {
        BSTThreadScrapSTLAllocator<DistanceArgumentsFuncImpl> al;
        void* pWhere = al.allocate(1);
        DistanceArgumentsFuncImpl* ptr = ::new (pWhere) DistanceArgumentsFuncImpl(func);
        pImpl = reinterpret_cast<Impl*>(ptr);
    }
    ~BSTThreadScrapFunction()
    {
        if (pImpl)
            pImpl->Delete_this(pImpl != reinterpret_cast<Impl*>(this));
    }

    void* space[3];   // small-object storage
    Impl* pImpl;      // 18
};

namespace BSScript
{
    // src: PC_PDB_2019 (IVirtualMachine, reduced: slots 1-44 only keep the slot numbers)
    class IVirtualMachine
    {
    public:
        virtual ~IVirtualMachine();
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
        virtual void SendEvent(const BSTSmartPointer<Object>& arspObject, const BSFixedString& arEventName,
            const BSTThreadScrapFunction<bool(BSScrapArray<Variable>&)>& arArgs,
            const BSTSmartPointer<IStackCallbackFunctor>& arspCallback);   // 168
    };
}

namespace GameScript
{
    namespace Internal
    {
        namespace DistanceEventData
        {
            // src: PC_PDB_2019
            enum EventType
            {
                kLessThan = 0,
                kGreaterThan = 1
            };
        }
    }

    // src: PC_PDB_2019 (DistanceEventHandler, reduced)
    class DistanceEventHandler
    {
    public:
        virtual ~DistanceEventHandler();

        void* pSingletonBase;                    // 08
        BSTSmartPointer<BSScript::IVirtualMachine> spVM;   // 10
    };
}

extern BSFixedString sOnDistanceLessThanEvent;   // "OnDistanceLessThan"
extern BSFixedString sOnDistanceGreaterThanEvent;   // "OnDistanceGreaterThan"

// The handler's lambda: captures the handler.
struct DistanceEventSender
{
    void BGSGameScriptDistanceEventHandler_lambda_80a2a17f_operator_call(const BSTSmartPointer<BSScript::Object>& arspObject, TESObjectREFR* apObj1, TESObjectREFR* apObj2,
        float afDistance, GameScript::Internal::DistanceEventData::EventType aeType) const;

    GameScript::DistanceEventHandler* pHandler;
};

void DistanceEventSender::BGSGameScriptDistanceEventHandler_lambda_80a2a17f_operator_call(const BSTSmartPointer<BSScript::Object>& apObject, TESObjectREFR* apObj1,
    TESObjectREFR* apObj2, float afDistance, GameScript::Internal::DistanceEventData::EventType aeEventType) const
{
    DistanceArgumentsFunctor functor = { &apObj1, this, &apObj2, &afDistance };
    BSTThreadScrapFunction<bool(BSScrapArray<BSScript::Variable>&)> argFunctor(functor);
    pHandler->spVM->SendEvent(apObject,
        aeEventType == GameScript::Internal::DistanceEventData::kLessThan ? sOnDistanceLessThanEvent : sOnDistanceGreaterThanEvent, argFunctor,
        BSTSmartPointer<BSScript::IStackCallbackFunctor>());
}
}   // namespace ns_BGSGameScriptDistanceEventHandler_lambda_80a2a17f_operator_call

// @f4 0x14147cd00  bscore/BSTArray.h:614
namespace ns_BSTArray_ConditionalRemove_lambda_0364a2bf {
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager *, int *);
extern void MemoryManager_Deallocate(MemoryManager *, void *, bool);
static inline void freeStorage(void *object) {
  if (MemoryManager_Instance_uiinitFence != 2)
    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
  MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, false);
}
namespace BSScript {
class Object {
public:
  unsigned DecRef();
  void BSScript_Object_dtor();
};
} // namespace BSScript
namespace GameScript {
namespace Internal {
class DistanceEventData {
public:
  long references;
  BSScript::Object *pObject;
  unsigned __int64 hObj1, hObj2;
  float fDistanceSq;
  unsigned eEventType;
};
} // namespace Internal
} // namespace GameScript
using GameScript::Internal::DistanceEventData;
template <class T, class Policy> class BSTSmartPointer {
public:
  T *ptr;
};
struct BSTSmartPointerIntrusiveRefCount;
typedef BSTSmartPointer<DistanceEventData, BSTSmartPointerIntrusiveRefCount>
    DistancePointer;
template <class T, class Allocator> class BSTArray;
typedef BSTArray<DistancePointer, BSTArrayHeapAllocator> EventList;
struct EventIterator {
  DistancePointer *entry;
  EventIterator(EventList &list, unsigned index);
  EventIterator(const EventIterator &other) : entry(other.entry) {}
  ~EventIterator() {}
  EventIterator &operator=(const EventIterator &rhs) {
    if (this != &rhs)
      entry = rhs.entry;
    return *this;
  }
  bool operator!=(const EventIterator &other) const {
    return entry != other.entry;
  }
};
template <>
class BSTArray<DistancePointer, BSTArrayHeapAllocator>
    : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
  DistancePointer *values() { return static_cast<DistancePointer *>(data); }
  template <class F>
  void ConditionalRemove(const F &aFunctor, bool abRemoveFast);
  void Remove(unsigned index, unsigned number);
};
inline EventIterator::EventIterator(EventList &list, unsigned index) {
  entry = !list.size ? 0 : list.values() + index;
}

enum VisitAction { Stop, Continue };
template <class T> struct BSTThreadScrapSTLAllocator {
  ~BSTThreadScrapSTLAllocator() {}
};
typedef BSTThreadScrapSTLAllocator<void> Allocator;
struct Dispatch;
struct SendMethods {
  void *operations[4];
  void (*dispose)(Dispatch *, bool);
};
extern const SendMethods std_Func_impl_vftable_DistanceEventData;
struct Callback {
  void *captured;
  explicit Callback(void *value) : captured(value) {}
};
struct Dispatch {
  const SendMethods *methods;
  void *captured;
  typedef BSTThreadScrapSTLAllocator<Dispatch> LocalAllocator;
  LocalAllocator allocator;
  explicit Dispatch(const Callback &fn,
                    const LocalAllocator &alloc = LocalAllocator())
      : methods(&std_Func_impl_vftable_DistanceEventData), captured(fn.captured), allocator(alloc) {}
};
struct SendEvent {
  void *storage[3];
  Dispatch *current;
  void construct(const Callback &fn, Allocator alloc) {
    Dispatch *impl = ::new (storage) Dispatch(fn);
    current = impl;
  }
  void reset(const Callback &fn, Allocator alloc) { construct(fn, alloc); }
  SendEvent(const Callback &fn) { reset(fn, Allocator()); }
  ~SendEvent() {
    if (current)
      current->methods->dispose(current, current != (void *)storage);
  }
};
struct ObjectHandlePolicy;
bool GameScript_Internal_DistanceEventData_Update(DistanceEventData *, const ObjectHandlePolicy *,
                   const SendEvent &);
struct UpdateDistanceEvent {
  const ObjectHandlePolicy *policy;
  void *const *receiver;
  VisitAction operator()(const DistancePointer &entry, bool &remove) const {
    remove = !entry.ptr;
    if (!remove)
      remove = GameScript_Internal_DistanceEventData_Update(entry.ptr, policy, SendEvent(Callback(*receiver)));
    return Continue;
  }
};
// src: PC_PDB_2019 0x14147cd00
template <>
void EventList::ConditionalRemove<UpdateDistanceEvent>(
    const UpdateDistanceEvent &aFunctor, bool abRemoveFast) {
  EventList &list = *this;
  EventIterator curr(list, 0u);
  VisitAction action = Continue;
  while (curr != EventIterator(list, list.size) && action == Continue) {
    bool remove;
    action = aFunctor(*curr.entry, remove);
    if (remove) {
      if (abRemoveFast) {
        DistancePointer *entries = list.values();
        unsigned index = static_cast<unsigned>(curr.entry - entries);
        unsigned remaining = list.size - index - 1;
        unsigned moved = 1u;
        if (remaining < moved)
          moved = remaining;
        DistanceEventData *event = entries[index].ptr;
        if (event) {
          if (!_InterlockedDecrement(&event->references)) {
            BSScript::Object *object = event->pObject;
            if (object && !object->DecRef()) {
              object->BSScript_Object_dtor();
              freeStorage(object);
            }
            freeStorage(event);
          }
        }
        unsigned source = list.size - moved;
        list.MoveItems(list.values(), index, source, moved, sizeof(event));
        --list.size;
        curr = EventIterator(list, index);
      } else {
        unsigned index = static_cast<unsigned>(curr.entry - list.values());
        list.Remove(index, 1);
        curr = EventIterator(list, index);
      }
    } else {
      ++curr.entry;
    }
  }
}
}   // namespace ns_BSTArray_ConditionalRemove_lambda_0364a2bf
