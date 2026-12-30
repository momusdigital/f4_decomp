#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "BSScript_IVirtualMachine.h"
#include "BSScript_ICachedErrorMessage.h"
#include "BSTSingletonSDM.h"
#include "BSFixedString.h"
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include "BSTEventSink.h"
#include <new>

extern __declspec(thread) unsigned etMemContextS;   // thread memory context

struct MemoryContextScope {
    unsigned previous;
    MemoryContextScope(unsigned current) : previous(etMemContextS) { etMemContextS = current; }
    ~MemoryContextScope() { etMemContextS = previous; }
};

class BSStorage {
public:
    virtual ~BSStorage();
    virtual size_t GetSize() const = 0;
    virtual size_t GetPosition() const = 0;
    virtual int Seek(size_t, int) const = 0;
    virtual int Read(size_t, void *) const = 0;
    template <class T> int ReadValue(T &value) const {
        // Stream reads use eight-byte alignment for both counts and object IDs.
        typedef __declspec(align(8)) T StorageValue;
        StorageValue saved;
        int error = Read(sizeof(T), &saved);
        if (!error)
            value = saved;
        return error;
    }
};

namespace BSScript {
class Object {
public:
    unsigned DecRef();
    ~Object();
    static void operator delete(void *object) {
        MemoryManager::Instance().Deallocate(object, false);
    }
};
}

template <class T, template<class> class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T *pPtr;
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer() {
        T *object = pPtr;
        if (object && !object->DecRef())
            delete object;
    }
};

namespace BSScript {
typedef BSTSmartPointer<Object> ObjectPtr;

class IVMSaveLoadInterface {
public:
    struct Methods {
        void *preceding[11];
        bool (*ResolveObject)(const IVMSaveLoadInterface *, unsigned long long, ObjectPtr &);
    } *methods;
};

struct ErrorContext {
    const unsigned long long &objectID;
};
}

extern char BSScript_Internal_CachedErrorMessageImpl_lambda_ded7290a_vftable[];
namespace BSScript {
// The callback captures the object ID by reference and uses the event handler's message table.
class __declspec(novtable) CachedError : public ICachedErrorMessage {
public:
    const ErrorContext &Message;
    BSFixedString sCachedValue;
    static const ErrorContext &Bind(CachedError *error, const ErrorContext &message) {
        *reinterpret_cast<const void **>(error) = BSScript_Internal_CachedErrorMessageImpl_lambda_ded7290a_vftable;
        return message;
    }
    explicit CachedError(const ErrorContext &message) : Message(Bind(this, message)) {}
    virtual void GetErrorMsg(BSFixedString &) const;
};
}
extern void BSCRC32_GenerateCRC_uint64(unsigned &, unsigned __int64, unsigned);   // BSCRC32::GenerateCRC
extern unsigned BSTScatterTableKernel_deadbeef_uint_BSTSetKeyValuePolicy;
extern void BSTScatterTableBase_dtor_uint_BSTSetKeyValuePolicy(void *self);
class GameVM;
struct HolotapeChatterEvent;
struct HolotapePlayEvent;
struct TESContainerChangedEvent;
struct TESEquipEvent;

namespace GameScript {
class HandlePolicy;
namespace Internal {
struct FormIdSet {
    unsigned state, capacity, freeCount, lastFree;
    void *sentinel, *allocator, *entries;
    void Init() {
        capacity = 0;
        freeCount = 0;
        lastFree = 0;
        sentinel = &BSTScatterTableKernel_deadbeef_uint_BSTSetKeyValuePolicy;
        entries = 0;
    }
    ~FormIdSet() { BSTScatterTableBase_dtor_uint_BSTSetKeyValuePolicy(this); }
    unsigned size() const { return capacity - freeCount; }
    bool empty() const { return size() == 0; }
};

class InventoryFilter : public BSIntrusiveRefCounted {
public:
    struct FormIdFilters {
        void *context;
        FormIdSet set;
    } Filters;
    InventoryFilter() {
        uiRefCount = 0;
        Filters.set.Init();
    }
    bool Load(const BSStorage &aStorage, unsigned short ausLoadVersion);
    static void *operator new(size_t size) { return MemoryManager::Instance().Allocate(size, 0, false); }
    static void operator delete(void *p) { MemoryManager::Instance().Deallocate(p, false); }
};
}
typedef Internal::InventoryFilter Filter;
}

template <>
class BSTSmartPointer<GameScript::Filter, BSTSmartPointerIntrusiveRefCount> {
public:
    GameScript::Filter *pPtr;
    explicit BSTSmartPointer(GameScript::Filter *filter) : pPtr(filter) {
        if (filter)
            _InterlockedIncrement(reinterpret_cast<long *>(&filter->uiRefCount));
    }
    void Release(GameScript::Filter *filter) {
        if (filter && !_InterlockedDecrement(reinterpret_cast<long *>(&filter->uiRefCount)))
            delete filter;
    }
};

namespace GameScript {
typedef BSTSmartPointer<Filter> FilterPtr;

template <class Key, class Value> struct FilterEntry {
    Key key;
    Value value;
    FilterEntry *next;
};

struct FilterTable;
typedef FilterEntry<BSScript::ObjectPtr, FilterPtr> FilterEntryType;
struct NoOpPreviousValueFunctor {};
// The calls share the same kernel. SetAt takes entry storage and addresses of both smart pointers.
extern void BSTScatterTableBase_ReserveImpl_InventoryFilter(FilterTable *self, unsigned auiSize);   // BSTScatterTableBase::ReserveImpl
extern void BSTScatterTableBase_Rehash_InventoryFilter(FilterTable *self);                      // BSTScatterTableBase::Rehash
extern bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_BSScript_BGSGameScriptInventoryEventHandler(FilterTable *self, FilterEntryType *apTable, unsigned auiHashValue, const BSScript::ObjectPtr &aKey, const FilterPtr &aValue, NoOpPreviousValueFunctor &arPreviousValueHandler);   // BSTScatterTableKernel::SetAt<NoOpPreviousValueFunctor>

// The scatter table of BSTHashMap<ObjectPtr, FilterPtr>.
struct FilterTable {
    typedef FilterEntryType Entry;
    unsigned traits, capacity, freeCount, lastFree;
    Entry *sentinel;
    void *allocator;
    Entry *entries;

    static unsigned Hash(const BSScript::ObjectPtr &key) {
        unsigned hash;
        BSCRC32_GenerateCRC_uint64(hash, reinterpret_cast<unsigned __int64>(key.pPtr), 0);
        return hash;
    }
    __forceinline void set(const BSScript::ObjectPtr &key, const FilterPtr &value) {
        unsigned hash = Hash(key);
        NoOpPreviousValueFunctor previous;
        while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_BSScript_BGSGameScriptInventoryEventHandler(this, entries, hash, key, value, previous))
            BSTScatterTableBase_Rehash_InventoryFilter(this);
    }
};

class InventoryEventHandler :
    public BSTEventSink<HolotapeChatterEvent>, public BSTEventSink<HolotapePlayEvent>,
    public BSTEventSink<TESContainerChangedEvent>, public BSTEventSink<TESEquipEvent>,
    public BSTSingletonSDM<InventoryEventHandler, BSTSingletonSDMOpStaticBuffer> {
public:
    GameVM &rGameVM;
    HandlePolicy &rHandlePolicy;
    BSTSmartPointer<BSScript::IVirtualMachine> pVM;
    BSSpinLock InventoryFilterLock;
    struct {
        void *allocator;
        FilterTable kernel;
    } InventoryFilters;
    bool LoadGame(const BSScript::IVMSaveLoadInterface &aSaveLoadInterface, const BSStorage &aStorage, unsigned short aLoadVersion, bool &arDataValid);
};

// src: PC_PDB_2019 0x141326e10
bool InventoryEventHandler::LoadGame(const BSScript::IVMSaveLoadInterface &aSaveLoadInterface, const BSStorage &aStorage, unsigned short aLoadVersion, bool &arDataValid)
{
    MemoryContextScope kContext(0x12);
    BSAutoLock<BSSpinLock> kLock(InventoryFilterLock);
    unsigned uiCount = 0;
    bool bResult = !aStorage.ReadValue(uiCount);
    BSTScatterTableBase_ReserveImpl_InventoryFilter(&InventoryFilters.kernel, uiCount);
    unsigned long long objectID = 0;
    BSScript::ObjectPtr spobject;
    for (unsigned i = 0; bResult && i < uiCount; ++i) {
        bResult = !aStorage.ReadValue(objectID);
        if (bResult) {
            Filter *filter = new Filter;
            FilterPtr spnewFilter(filter);
            bResult = filter->Load(aStorage, aLoadVersion);
            if (bResult && !filter->Filters.set.empty()) {
                if (aSaveLoadInterface.methods->ResolveObject(&aSaveLoadInterface, objectID, spobject)) {
                    InventoryFilters.kernel.set(spobject, spnewFilter);
                } else {
                    arDataValid = false;
                    BSScript::ErrorContext message = { objectID };
                    BSScript::IVirtualMachine *vm = pVM.pPtr;
                    BSScript::CachedError error(message);
                    vm->PostCachedErrorToLogger(error, BSScript::ErrorLogger::ERR_ERROR);
                }
            }
            spnewFilter.Release(filter);
        }
    }
    return bResult;
}
}
