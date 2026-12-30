// Functions of game/script/eventhandlers/BGSGameScriptTrackedStatsEventHandler in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSIntrusiveRefCounted.h"
#include <stdint.h>
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include <new>
#include <intrin.h>
#include "BSFixedString.h"
#include <string.h>
#include "shared/AlwaysMatch.h"

// @f4 0x141474b60  game/script/eventhandlers/BGSGameScriptTrackedStatsEventHandler.cpp:288
namespace ns_GameScript_TrackedStatsEventHandler_LoadGame {
struct BSStorage {
    virtual void vf00();
    virtual void GetSize();
    virtual void GetPosition();
    virtual void Seek();
    virtual int Read(size_t size, void* out);
};

struct TrackedStatsEventHandler {
    uint64_t unk00[3];
    BSSpinLock lock_18;
    uint64_t sub_20;
};

extern bool GameScript_LoadMap_StatsEventList(void* sub, BSStorage** pStorage, void* a2, void* a3, BSStorage* storage, void* a6);

struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) {
        target->Lock(nullptr);
    }
    ~LockGuard() {
        if (target) {
            target->Unlock();
        }
    }
    BSSpinLock* target;
};

bool __fastcall GameScript_TrackedStatsEventHandler_LoadGame(TrackedStatsEventHandler* self, void* aSaveLoadInterface, void* aHandleReaderWriter, uint16_t ver, BSStorage* aStorage, void* arDataValid) {
    LockGuard guard(&self->lock_18);
    if (ver <= 0xb) {
        uint32_t tmpCount;
        int err = aStorage->Read(4, &tmpCount);
        uint32_t count = (err == 0) ? tmpCount : 0;
        bool ok = (err == 0);
        for (uint32_t i = 0; i < count && ok; ++i) {
            uint64_t dummy;
            ok = aStorage->Read(8, &dummy) == 0;
        }
        return ok;
    }
    BSStorage* s = aStorage;
    return GameScript_LoadMap_StatsEventList(&self->sub_20, &s, aSaveLoadInterface, aHandleReaderWriter, aStorage, arDataValid);
}
}   // namespace ns_GameScript_TrackedStatsEventHandler_LoadGame

// @f4 0x1414752e0  game/script/eventhandlers/BGSGameScriptTrackedStatsEventHandler.cpp:79
namespace ns_GameScript_Internal_StatsEventList_Register {
// Sets the value stored for an object in a keyed list, adding a new entry when the object is not listed yet.

// A reference-counted object; the class is not identified yet.
class Unknown_Object;

void BSScript_Object_IncRef(Unknown_Object* object);
int BSScript_Object_DecRef(Unknown_Object* object);
void BSScript_Object_dtor(Unknown_Object* object);

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

// Holds a reference to an Unknown_Object.
class Unknown_Ref {
public:
    explicit Unknown_Ref(Unknown_Object* object) : object(object)
    {
        if (object) {
            BSScript_Object_IncRef(object);
        }
    }
    Unknown_Ref(Unknown_Ref&& other) : object(other.object)
    {
        other.object = 0;
    }
    ~Unknown_Ref()
    {
        Unknown_Object* held = object;
        if (held && !BSScript_Object_DecRef(held)) {
            BSScript_Object_dtor(held);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Instance_cbuffer.Deallocate(held, false);
        }
    }

    Unknown_Object* object;
};

struct Unknown_Entry
{
    Unknown_Entry(Unknown_Ref&& key, uint32_t value) : key(static_cast<Unknown_Ref&&>(key)), value(value) {}

    Unknown_Ref key;
    uint32_t value;
};

struct Unknown_EntryArray
{
    uint32_t Find(const Unknown_Ref& key) const
    {
        uint32_t count = base.size;
        uint32_t found = 0xFFFFFFFF;
        for (uint32_t i = 0; i < count && found == 0xFFFFFFFF; ++i) {
            if (static_cast<Unknown_Entry*>(allocator.data)[i].key.object == key.object) {
                found = i;
            }
        }
        return found;
    }

    void Add(Unknown_Entry&& entry)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
        uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(Unknown_Entry));
        new (static_cast<Unknown_Entry*>(allocator.data) + index) Unknown_Entry(static_cast<Unknown_Ref&&>(entry.key), entry.value);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

class Unknown_List
{
public:
    void SetValue(const Unknown_Ref& key, uint32_t value);

    uint64_t unk00;
    Unknown_EntryArray entries;
};

void Unknown_List::SetValue(const Unknown_Ref& aspObject, uint32_t aThreshold)
{
    uint32_t index = entries.Find(aspObject);
    if (index != 0xFFFFFFFF) {
        static_cast<Unknown_Entry*>(entries.allocator.data)[index].value = aThreshold;
    } else {
        entries.Add(Unknown_Entry(Unknown_Ref(aspObject.object), aThreshold));
    }
}
}   // namespace ns_GameScript_Internal_StatsEventList_Register

// @f4 0x1414755d0  game/script/eventhandlers/BGSGameScriptTrackedStatsEventHandler.cpp:161
namespace ns_GameScript_Internal_StatsEventList_Load {
extern const void* const BSTArrayBase_IAllocatorFunctor_vftable[];
extern const void* const BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* const BSScript_Internal_CachedErrorMessageImpl_lambda_256019cf_vftable[];

extern char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(char* apBuffer, uint32_t* apFence);

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
}

class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();

    const char* pData;
};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer;

namespace BSScript
{
    class Object
    {
    public:
        ~Object();
        void IncRef();
        uint32_t DecRef();

        static void operator delete(void* apMemory) { GetMemoryManager().Deallocate(apMemory, false); }
    };

    class ICachedErrorMessage
    {
    public:
        ICachedErrorMessage() { BSScript_ICachedErrorMessage_ctor(); }
        ~ICachedErrorMessage() { BSScript_ICachedErrorMessage_dtor(); }

        void BSScript_ICachedErrorMessage_ctor();
        void BSScript_ICachedErrorMessage_dtor();

        const void* const* pVTable;
    };

    namespace Internal
    {
        struct CachedErrorMessageBase : ICachedErrorMessage
        {
            CachedErrorMessageBase(const void* const* apVTable) { pVTable = apVTable; }
        };

        template <class F>
        struct CachedErrorMessageImpl : CachedErrorMessageBase
        {
            CachedErrorMessageImpl(const void* const* apVTable, const F& arFunctor) : CachedErrorMessageBase(apVTable), rFunctor(arFunctor) {}

            const F& rFunctor;
            BSFixedString sMessage;
        };
    }

    namespace ErrorLogger
    {
        enum Severity { kInfo = 0, kWarning = 1, kError = 2, kFatal = 3 };
    }

    class IVirtualMachine
    {
    public:
        virtual void DeleteThis(uint32_t auiFlags);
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
        virtual void TraceStack(const ICachedErrorMessage& arMessage, ErrorLogger::Severity aeSeverity);

        void IncRef() { _InterlockedIncrement((long*)&uiRefCount); }
        void DecRef()
        {
            if (_InterlockedDecrement((long*)&uiRefCount) == 0)
                DeleteThis(1);
        }

        volatile uint32_t uiRefCount;
    };

    class IVMSaveLoadInterface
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
        virtual bool GetObjectFromHandle(uint64_t auiHandle, BSTSmartPointer<Object>& arspObject) const;
    };

    struct IHandleReaderWriter;
}

template <class T, class RefManager>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pObject(0) {}
    BSTSmartPointer(T* apObject) : pObject(0) { if (apObject) { pObject = apObject; apObject->IncRef(); } }
    BSTSmartPointer(const BSTSmartPointer& arPointer) : pObject(arPointer.pObject)
    {
        if (pObject)
            pObject->IncRef();
    }
    BSTSmartPointer(BSTSmartPointer&& arPointer) : pObject(arPointer.pObject) { arPointer.pObject = 0; }
    ~BSTSmartPointer()
    {
        if (pObject)
            pObject->DecRef();
    }
    T* operator->() const { return pObject; }

    T* pObject;
};

template <>
inline BSTSmartPointer<BSScript::Object>::~BSTSmartPointer()
{
    BSScript::Object* p = pObject;
    if (p && p->DecRef() == 0)
        delete p;
}

template <class A, class B>
struct BSTTuple
{
    BSTTuple(const A& arFirst, const B& arSecond) : first(arFirst), second(arSecond) {}
    BSTTuple(BSTTuple&& arOther) : first(static_cast<A&&>(arOther.first)), second(arOther.second) {}

    A first;
    B second;
};

struct HeapAllocatorFunctorBase
{
    HeapAllocatorFunctorBase(BSTArrayHeapAllocator* apAllocator) : pVTable(BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable), allocator(apAllocator) {}

    operator BSTArrayBase::IAllocatorFunctor&() { return *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(this); }

    const void* pVTable;
    BSTArrayHeapAllocator* allocator;
};

struct HeapAllocatorFunctor : HeapAllocatorFunctorBase
{
    HeapAllocatorFunctor(BSTArrayHeapAllocator* apAllocator) : HeapAllocatorFunctorBase(apAllocator) {}
    ~HeapAllocatorFunctor() { pVTable = BSTArrayBase_IAllocatorFunctor_vftable; }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    void push_back(T&& arItem)
    {
        uint32_t uiIndex;
        {
            HeapAllocatorFunctor functor(this);
            uiIndex = BSTArrayBase::AddUninitialized(functor, capacity, sizeof(T));
        }
        new (&static_cast<T*>(data)[uiIndex]) T(static_cast<T&&>(arItem));
    }
};

class BSStorage
{
public:
    virtual ~BSStorage();
    virtual void GetSize();
    virtual void GetPosition();
    virtual void Seek();
    virtual int Read(uint64_t auiNumBytes, uint8_t* apBuffer) const;

    template <class T>
    int Read(T& arValue) const
    {
        T value;
        int error = Read(sizeof(T), (uint8_t*)&value);
        if (error == 0)
            arValue = value;
        return error;
    }

    uint64_t unk08;
    void* upStreamBuffer;
    bool UseStreamBuffer;
};

class GameVM
{
public:
    uint8_t unk00[0xb0];
    BSTSmartPointer<BSScript::IVirtualMachine> spVM;
};

extern GameVM* BSTSingletonSDMBase_pinstanceS_GameVM;


namespace GameScript
{
    namespace Internal
    {
        struct ObjectHandleArgs
        {
            const uint64_t& robjectHandle;
        };

        class StatsEventList : public BSIntrusiveRefCounted
        {
        public:
            bool Load(const BSScript::IVMSaveLoadInterface& aSaveLoadInterface, const BSScript::IHandleReaderWriter&, const BSStorage& aStorage, bool& arDataValid);

            BSTArray<BSTTuple<BSTSmartPointer<BSScript::Object>, int>, BSTArrayHeapAllocator> Objects;
        };

        // src: PC_PDB_2019 0x1414755d0
        bool StatsEventList::Load(const BSScript::IVMSaveLoadInterface& aSaveLoadInterface, const BSScript::IHandleReaderWriter&, const BSStorage& aStorage, bool& arDataValid)
        {
            uint32_t uiCount = 0;
            bool bResult = aStorage.Read(uiCount) == 0;
            for (uint32_t i = 0; bResult && i < uiCount; ++i) {
                uint64_t objectHandle = 0;
                int iValue;
                bResult = aStorage.Read(objectHandle) == 0 && aStorage.Read(iValue) == 0;
                if (bResult) {
                    BSTSmartPointer<BSScript::Object> spobject;
                    if (aSaveLoadInterface.GetObjectFromHandle(objectHandle, spobject)) {
                        Objects.push_back(BSTTuple<BSTSmartPointer<BSScript::Object>, int>(spobject, iValue));
                    } else {
                        arDataValid = false;
                        BSTSmartPointer<BSScript::IVirtualMachine> spVM(BSTSingletonSDMBase_pinstanceS_GameVM->spVM.pObject);
                        const ObjectHandleArgs args = { objectHandle };
                        spVM->TraceStack(BSScript::Internal::CachedErrorMessageImpl<ObjectHandleArgs>(BSScript_Internal_CachedErrorMessageImpl_lambda_256019cf_vftable, args), BSScript::ErrorLogger::kError);
                    }
                }
            }
            return bResult;
        }
    }
}
}   // namespace ns_GameScript_Internal_StatsEventList_Load

// @f4 0x1414766e0  game/script/BGSGameScriptUtils.h:319
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_GameScript_AddToMapAndCall_StatsEventList {
#define BSTARRAY_SPECIAL_MEMBERS

namespace BSCRC32
{
    void GenerateCRC(unsigned int& aruiCRC, unsigned __int64 auiData, unsigned int auiSeed);
}

namespace GameScript
{
    namespace Internal
    {
        class StatsEventList;
    }
}

void BSTSmartPointerIntrusiveRefCount_Release_StatsEventList(GameScript::Internal::StatsEventList* apPtr);
void GameScript_Internal_StatsEventList_Register(GameScript::Internal::StatsEventList* apList, const void* apArg1, unsigned int auiArg2);

// Q14: stand-in for BSIntrusiveRefCounted
class BSIntrusiveRefCounted
{
public:
    BSIntrusiveRefCounted() : uiRefCount(0) {}
    void IncRef() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }

    unsigned int uiRefCount;
};

// Q14: stand-in for BSTSmartPointerIntrusiveRefCount
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static void Acquire(T* apPtr) { apPtr->IncRef(); }
    static void Release(T* apPtr) { BSTSmartPointerIntrusiveRefCount_Release_StatsEventList(apPtr); }
};

// Q14: stand-in for BSTSmartPointer
template <class T, template <class> class RefPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& arOther) : pPtr(arOther.pPtr)
    {
        if (arOther.pPtr)
            RefPolicy<T>::Acquire(arOther.pPtr);
    }
    ~BSTSmartPointer()
    {
        RefPolicy<T>::Release(pPtr);
    }

    BSTSmartPointer& operator=(T* apRHS)
    {
        if (pPtr != apRHS)
        {
            T* pOld = pPtr;
            if (apRHS)
                RefPolicy<T>::Acquire(apRHS);
            pPtr = apRHS;
            RefPolicy<T>::Release(pOld);
        }
        return *this;
    }

    const BSTSmartPointer& operator=(const BSTSmartPointer& arRHS)
    {
        if (arRHS.pPtr != pPtr)
        {
            T* pOld = pPtr;
            T* pNew = arRHS.pPtr;
            if (pNew)
                RefPolicy<T>::Acquire(pNew);
            pPtr = pNew;
            RefPolicy<T>::Release(pOld);
        }
        return *this;
    }

    T* operator->() const { return pPtr; }
    T& operator*() const { return *pPtr; }
    bool operator!() const { return pPtr == 0; }

    T* pPtr;
};

namespace GameScript
{
    namespace Internal
    {
        // Q14: stand-in for BSTArray<StatsEventRegistration>
        class StatsEventEntryArray : public BSTArrayHeapAllocator, public BSTArrayBase
        {
        };

        // Q14: stand-in for GameScript::Internal::StatsEventList
        class StatsEventList : public BSIntrusiveRefCounted
        {
        public:
            StatsEventList() {}

            static void* operator new(size_t auiSize)
            {
                return MemoryManager::Instance().Allocate(auiSize, 0, false);
            }

            StatsEventEntryArray kRegistrations;
        };
    }
}

typedef BSTSmartPointer<GameScript::Internal::StatsEventList> StatsEventListPtr;

// Q14: stand-in for BSTScatterTableBase::NoOpPreviousValueFunctor
struct NoOpPreviousValueFunctor
{
    void operator()(const StatsEventListPtr&) {}
};

// Q14: stand-in for BSTScatterTable<BSFixedString, BSTSmartPointer<GameScript::Internal::StatsEventList>>
struct StatsEventMapTable
{
    struct Entry
    {
        Entry(const BSFixedString& arKey, const StatsEventListPtr& arValue, Entry* apNext)
            : key(arKey), value(arValue), pNext(apNext) {}
        BSFixedString key;
        StatsEventListPtr value;
        Entry* pNext;
    };

    inline bool GetAt(const BSFixedString& arKey, StatsEventListPtr& arValue) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, *reinterpret_cast<const unsigned __int64*>(&arKey), 0);
        const Entry* pFound = 0;
        if (pEntries)
        {
            const Entry* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->key.pData == arKey.pData)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        bool bFound = pFound != 0;
        if (bFound)
            arValue = pFound->value;
        return bFound;
    }

    Entry* GetFreeEntry(Entry* apEntries);

    bool BSTScatterTableKernel_SetAt_BGSGameScriptTrackedStatsEventHandler(Entry* apEntries, unsigned int auiHash, const BSFixedString& arKey,
                       const StatsEventListPtr& arValue, NoOpPreviousValueFunctor& arFunctor)
    {
        if (!apEntries)
            return false;
        Entry* pEntry = &apEntries[auiHash & (uiCapacity - 1)];
        if (!pEntry->pNext)
        {
            new (pEntry) Entry(arKey, arValue, const_cast<Entry*>(pSentinel));
            --uiFree;
            return true;
        }
        Entry* pCurrent = pEntry;
        do
        {
            if (pCurrent->key.pData == arKey.pData)
            {
                arFunctor(pCurrent->value);
                pCurrent->value = arValue;
                return true;
            }
            pCurrent = pCurrent->pNext;
        } while (pCurrent != pSentinel);

        Entry* pNew = GetFreeEntry(apEntries);
        if (!pNew)
            return false;
        unsigned int uiExistingHash;
        BSCRC32::GenerateCRC(uiExistingHash, *reinterpret_cast<const unsigned __int64*>(&pEntry->key), 0);
        Entry* pHome = &apEntries[uiExistingHash & (uiCapacity - 1)];
        if (pEntry == pHome)
        {
            new (pNew) Entry(arKey, arValue, pEntry->pNext);
            pEntry->pNext = pNew;
        }
        else
        {
            Entry* pPrev = pHome;
            while (pPrev->pNext != pEntry)
                pPrev = pPrev->pNext;
            memcpy_s(pNew, sizeof(Entry), pEntry, sizeof(Entry));
            pPrev->pNext = pNew;
            new (pEntry) Entry(arKey, arValue, const_cast<Entry*>(pSentinel));
        }
        return true;
    }

    void BSTScatterTableBase_Rehash_StatsEventList();

    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    const Entry* pSentinel;
    void* pAllocator;
    Entry* pEntries;
};

// Q14: stand-in for BSTHashMap<BSFixedString, BSTSmartPointer<GameScript::Internal::StatsEventList>>
struct StatsEventMap
{
    void* pPolicy;
    StatsEventMapTable kTable;
};

// Q14: stand-in for GameScript::Internal::StatsEventList registration closure
struct RegisterStatsFunctor
{
    const void* pReceiver;
    unsigned int uiFlags;

    void operator()(GameScript::Internal::StatsEventList& arList) const
    {
        GameScript_Internal_StatsEventList_Register(&arList, pReceiver, uiFlags);
    }
};

namespace GameScript
{
    // src: PC_PDB_2019 0x1414766e0
    void AddToMapAndCall(StatsEventMap& arMap, const BSFixedString& arKeyToAdd, const RegisterStatsFunctor& aFunctor)
    {
        StatsEventMapTable& kTable = arMap.kTable;
        StatsEventListPtr pvalue;
        if (!kTable.GetAt(arKeyToAdd, pvalue) || !pvalue)
        {
            pvalue = new GameScript::Internal::StatsEventList();
            unsigned int uiHash;
            BSCRC32::GenerateCRC(uiHash, *reinterpret_cast<const unsigned __int64*>(&arKeyToAdd), 0);
            unsigned int uiSavedHash = uiHash;
            NoOpPreviousValueFunctor kFunctor;
            while (!kTable.BSTScatterTableKernel_SetAt_BGSGameScriptTrackedStatsEventHandler(kTable.pEntries, uiSavedHash, arKeyToAdd, pvalue, kFunctor))
                kTable.BSTScatterTableBase_Rehash_StatsEventList();
        }
        aFunctor(*pvalue);
    }
}
}   // namespace ns_GameScript_AddToMapAndCall_StatsEventList
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x141476880  bscore/BSTArray.h:614
namespace ns_BSTArray_ConditionalRemove_lambda_1c5c8b85 {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// src: PC_PDB_2019 (BSTArrayIterator<T>: a pointer to the element)
template <class T>
class BSTArrayIterator
{
public:
    explicit BSTArrayIterator(T* apItem) : pItem(apItem) {}
    ~BSTArrayIterator() {}
    bool operator!=(const BSTArrayIterator& arRhs) const { return pItem != arRhs.pItem; }
    BSTArrayIterator& operator++()
    {
        ++pItem;
        return *this;
    }
    T& operator*() const { return *pItem; }

    T* pItem;
};

// src: modding community (BSTArray over the shared allocator and base)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data)); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + size); }

    void Remove(uint32_t auiIndex, uint32_t auiCount);

    // The iterator forms: remove the element and return an iterator to the element now in its place.
    BSTArrayIterator<T> RemoveAt(const BSTArrayIterator<T>& arIter)
    {
        const uint32_t uiIndex = (uint32_t)(arIter.pItem - static_cast<T*>(Allocator::data));
        Remove(uiIndex, 1);
        return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + uiIndex);
    }
    BSTArrayIterator<T> RemoveFastAt(const BSTArrayIterator<T>& arIter)
    {
        const uint32_t uiIndex = (uint32_t)(arIter.pItem - static_cast<T*>(Allocator::data));
        const uint32_t uiTail = size - uiIndex - 1;
        const uint32_t uiMove = uiTail < 1 ? uiTail : 1;
        static_cast<T*>(Allocator::data)[uiIndex].~T();
        MoveItems(Allocator::data, uiIndex, size - uiMove, uiMove, sizeof(T));
        --size;
        return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + uiIndex);
    }

    template <class F>
    void ConditionalRemove(const F& aFunctor, bool abRemoveFast);
};

// src: PC_PDB_2019 (BSTTuple)
template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

namespace BSScript
{
    // src: PC_PDB_2019 (BSScript::Object: intrusively counted, freed through the memory manager)
    class Object
    {
    public:
        ~Object();
        unsigned int DecRef();

        static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }
    };
}

struct BSTSmartPointerIntrusiveRefCount
{
    template <class T>
    static void Release(T* apObject)
    {
        if (apObject->DecRef() == 0)
            delete apObject;
    }
};

// src: PC_PDB_2019 (BSTSmartPointer)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    ~BSTSmartPointer()
    {
        T* pObject = pPtr;
        if (pObject)
            RefManager::Release(pObject);
    }

    T* pPtr;
};

typedef BSTTuple<BSTSmartPointer<BSScript::Object>, int> TrackedStatTarget;   // a script object and the stat value it waits for

// `anonymous namespace'::DispatchTrackedStatsEvent
void DispatchTrackedStatsEvent(const TrackedStatTarget& arTarget, void* apStatData, int aiStatValue, void* apDispatchData);

// The lambda in BGSGameScriptTrackedStatsEventHandler.cpp that sends the event to the targets the stat value has
// reached and drops them (names of the captures assumed).
class lambda_1c5c8b85905ee524e7d7e4692efa3706
{
public:
    BSContainer::ForEachResult operator()(const TrackedStatTarget& arTarget, bool& rbRemove) const
    {
        rbRemove = iStatValue >= arTarget.second;
        if (rbRemove)
            DispatchTrackedStatsEvent(arTarget, pStatData, iStatValue, pDispatchData);
        return BSContainer::Continue;
    }

    void* pStatData;
    int iStatValue;
    void* pDispatchData;
};

// Removes the elements the functor marks, until the functor stops.
// src: PC_PDB_2019 0x141476880
template <class T, class Allocator>
template <class F>
void BSTArray<T, Allocator>::ConditionalRemove(const F& aFunctor, bool abRemoveFast)
{
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    BSTArrayIterator<T> it = begin();
    while (it != end() && eResult == BSContainer::Continue)
    {
        bool bRemove = false;
        eResult = aFunctor(*it, bRemove);
        if (bRemove)
        {
            if (abRemoveFast)
                it = RemoveFastAt(it);
            else
                it = RemoveAt(it);
        }
        else
            ++it;
    }
}

template void BSTArray<TrackedStatTarget>::ConditionalRemove<lambda_1c5c8b85905ee524e7d7e4692efa3706>(const lambda_1c5c8b85905ee524e7d7e4692efa3706& aFunctor, bool abRemoveFast);
}   // namespace ns_BSTArray_ConditionalRemove_lambda_1c5c8b85

// @f4 0x141476c20  bscore/BSTScatterTable.h:606
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_StatsEventList {
extern void BSTSmartPointerIntrusiveRefCount_Release_StatsEventList(void* ptr);
extern void BSFixedString_dtor(void* str);

struct BSFixedString {
    uint64_t pData;
    __forceinline ~BSFixedString() {
        BSFixedString_dtor(this);
    }
};

struct SmartPtr {
    void* ptr;
    __forceinline ~SmartPtr() {
        BSTSmartPointerIntrusiveRefCount_Release_StatsEventList(ptr);
    }
};

struct ScatterEntry {
    BSFixedString key;
    SmartPtr value;
    ScatterEntry* next;

    __forceinline ~ScatterEntry() {
        next = 0;
    }
};

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;

    bool ConditionalRemoveAt(ScatterEntry* entries, uint32_t hash, const BSFixedString* key, AlwaysMatch* pred);
};

// src: PC_PDB_2019 0x141476c20
bool ScatterTable::ConditionalRemoveAt(ScatterEntry* apTable, uint32_t auiHashValue, const BSFixedString* arKey, AlwaysMatch* arFunctor) {
    bool removed = false;
    if (apTable) {
        ScatterEntry* cur = &apTable[auiHashValue & (capacity - 1)];
        if (cur->next) {
            ScatterEntry* prev = 0;
            do {
                if (cur->key.pData == arKey->pData) {
                    ScatterEntry* next = cur->next;
                    removed = true;
                    if (next == sentinel) {
                        if (prev) {
                            prev->next = sentinel;
                        }
                        cur->~ScatterEntry();
                    } else {
                        cur->~ScatterEntry();
                        memcpy_s(cur, sizeof(ScatterEntry), next, sizeof(ScatterEntry));
                        next->next = 0;
                    }
                    ++freeCount;
                } else {
                    prev = cur;
                    cur = cur->next;
                }
            } while (!removed && cur != sentinel);
        }
    }
    return removed;
}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_StatsEventList
