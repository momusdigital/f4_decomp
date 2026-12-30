// Functions of game/misc/AppResourceCaching in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSIntrusiveRefCounted.h"
#include <string.h>
#include <new>
#include "MemoryManager.h"
#include <intrin.h>
#include <ctype.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <windows.h>
#include "shared/BSTScatterTableHeapAllocator.h"
#include "BSTArray_inst.h"
#include "BSTEventSink.h"
#include "BSTEventSource.h"

// @f4 0x140d0d310  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_AppResourceCaching_Internal_HPol_NoOpPreviousValueFunctor {
struct ScatterEntry {
    uint32_t key;
    uint32_t value;
    ScatterEntry* next;

    ScatterEntry(const uint32_t& newKey, const uint32_t& newValue, ScatterEntry* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable;
extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_AppResourceCaching_HPol(ScatterTable* table, ScatterEntry* entries);


struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;

    bool SetAt(ScatterEntry* entries, uint32_t hash, const uint32_t* key, const uint32_t* value);
};

// src: PC_PDB_2019 0x140d0d310
bool ScatterTable::SetAt(ScatterEntry* apTable, uint32_t auiHashValue, const uint32_t* aKey, const uint32_t* aValue) {
    bool result = false;
    if (apTable) {
        ScatterEntry* entry = &apTable[auiHashValue & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry(*aKey, *aValue, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry* cur = entry;
            do {
                if (cur->key == *aKey) {
                    cur->value = *aValue;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_AppResourceCaching_HPol(this, apTable);
                if (freeEntry) {
                    uint32_t existingHash = entry->key;
                    ScatterEntry* home = &apTable[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry(*aKey, *aValue, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
                        home->next = freeEntry;
                        new (entry) ScatterEntry(*aKey, *aValue, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_AppResourceCaching_Internal_HPol_NoOpPreviousValueFunctor

// @f4 0x140d0d470  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSResource_ID_AppResourceCaching {
struct ID {
    uint32_t file;
    uint32_t ext;
    uint32_t dir;

    bool operator==(const ID& o) const {
        uint64_t a = (static_cast<uint64_t>(ext) << 32) | file;
        uint64_t b = (static_cast<uint64_t>(o.ext) << 32) | o.file;
        return (a == b) & (dir == o.dir);
    }
};

struct ScatterEntry {
    ID key;
    uint32_t value;
    ScatterEntry* next;

    ScatterEntry(const ID& newKey, const uint32_t& newVal, ScatterEntry* nextEntry)
        : key(newKey), value(newVal), next(nextEntry) {}
};

struct ScatterTable;
extern "C" ScatterEntry* BSTScatterTableKernel_GetNewEntry_ID_AppResourceCaching(ScatterTable* table, ScatterEntry* entries);

struct ScatterTable {
    uint32_t unk00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;

    bool SetAt(ScatterEntry* entries, uint32_t hash, const ID* key, const uint32_t* val);
};

// src: PC_PDB_2019 0x140d0d470
bool ScatterTable::SetAt(ScatterEntry* apTable, uint32_t auiHashValue, const ID* aKey, const uint32_t* aValue) {
    bool result = false;
    if (apTable) {
        ScatterEntry* entry = &apTable[auiHashValue & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry(*aKey, *aValue, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry* cur = entry;
            do {
                if (cur->key == *aKey) {
                    cur->value = *aValue;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_ID_AppResourceCaching(this, apTable);
                if (freeEntry) {
                    ScatterEntry* home = &apTable[entry->key.file & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry(*aKey, *aValue, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
                        home->next = freeEntry;
                        new (entry) ScatterEntry(*aKey, *aValue, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSResource_ID_AppResourceCaching

// @f4 0x140d0ea10  game/misc/AppResourceCaching.cpp:223
namespace ns_AppResourceCaching_Manager_AddESMOp {
// src: PC_PDB_2019 0x140d0ea10

extern "C" char MemoryManager_Instance_cbuffer;
extern "C" unsigned int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(char* apBuffer, unsigned int* apInitFence);

__forceinline MemoryManager& GetMemoryManager() {
    if (MemoryManager_Instance_uiinitFence != 2) MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return *(MemoryManager*)&MemoryManager_Instance_cbuffer;
}

class BSFixedString {
public:
    BSFixedString(const char* apString);
    ~BSFixedString();

    void* pData;
};

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pObject(0) {}
    BSTSmartPointer(T* apObject) : pObject(apObject) {
        if (pObject) _InterlockedIncrement(&pObject->uiRefCount);
    }
    ~BSTSmartPointer() {
        T* pTemp = pObject;
        if (pTemp && !_InterlockedDecrement(&pTemp->uiRefCount)) delete pTemp;
    }
    BSTSmartPointer& operator=(T* apObject) {
        T* pOld = pObject;
        if (apObject != pOld) {
            if (apObject) _InterlockedIncrement(&apObject->uiRefCount);
            pObject = apObject;
            if (pOld && !_InterlockedDecrement(&pOld->uiRefCount)) delete pOld;
        }
        return *this;
    }
    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }

    T* pObject;
};

namespace BSResource {
    unsigned int QPathSeparator();

    class Location {
    public:
        void* pVTable;
        bool bMounted;
    };

    namespace CacheDrive {
        class Op {
        public:
            Op(const BSFixedString& arName, Location& arLocation);
            virtual ~Op();
            void* operator new(size_t auiSize) { return GetMemoryManager().Allocate(auiSize, 0, false); }

            long uiRefCount;
        };

        class Task {
        public:
            Task(const char* apName);
            virtual ~Task();
            void* operator new(size_t auiSize) { return GetMemoryManager().Allocate(auiSize, 0, false); }
            void AddOp(const BSTSmartPointer<Op>& arspOp, unsigned int auiPriority);

            long uiRefCount;
            char pad0C[0x34];
        };
    }
}

namespace AppResourceCaching {
namespace {
    class CacheESMOp : public BSResource::CacheDrive::Op {
    public:
        CacheESMOp(const BSFixedString& arName, BSResource::Location& arLocation) : Op(arName, arLocation) {}
        virtual ~CacheESMOp();

        char pad0C[0x38];
    };

    inline const char* ConvertPath(char* apPath, const char* apNameText) {
        char* pDest = apPath;
        bool bContinue = true;
        do {
            int c = *apNameText++;
            if (c != 0) {
                if (c == '/' || c == '\\') {
                    *pDest = (char)BSResource::QPathSeparator();
                    ++pDest;
                    continue;
                }
                if (c >= 'a' && c <= 'z') {
                    *pDest = (char)toupper(c);
                    ++pDest;
                    continue;
                }
            } else {
                bContinue = false;
            }
            *pDest = (char)c;
            ++pDest;
        } while (bContinue);
        return apPath;
    }

    class Manager {
    public:
        void AddESMOp(const char* apNameText, BSResource::Location& arLocation, unsigned int auiPriority);

        char pad00[0x110];
        BSTSmartPointer<BSResource::CacheDrive::Task> spTask;   // 0x110
    };

    void Manager::AddESMOp(const char* apNameText, BSResource::Location& arLocation, unsigned int auiPriority) {
        if (!spTask) spTask = new BSResource::CacheDrive::Task(0);
        char path[260];
        spTask->AddOp(BSTSmartPointer<BSResource::CacheDrive::Op>(new CacheESMOp(BSFixedString(ConvertPath(path, apNameText)), arLocation)), auiPriority);
    }
}
}
}   // namespace ns_AppResourceCaching_Manager_AddESMOp

// @f4 0x140d0ec50  game/misc/AppResourceCaching.cpp:209
namespace ns_AppResourceCaching_Manager_AddOp {
// src: PC_PDB_2019 0x140d0ec50

struct TESDataHandlerPostBuildFileListEvent;

namespace BSStringPool {
    class Entry;
}

class BSFixedString {
public:
    BSFixedString(const char* apString);
    ~BSFixedString();

    BSStringPool::Entry* pData;
};



struct BSTSmartPointerIntrusiveRefCount {
    static void Acquire(BSIntrusiveRefCounted* apObj) {
        _InterlockedIncrement(&apObj->uiRefCount);
    }
    static bool Release(BSIntrusiveRefCounted* apObj) {
        return _InterlockedDecrement(&apObj->uiRefCount) == 0;
    }
};

template <class T, class TRefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pObject(0) {}
    BSTSmartPointer(T* apObj) : pObject(apObj) {
        if (pObject) {
            TRefCount::Acquire(pObject);
        }
    }
    ~BSTSmartPointer() {
        T* p = pObject;
        if (p) {
            if (TRefCount::Release(p)) {
                delete p;
            }
        }
    }

    BSTSmartPointer& operator=(T* apObj) {
        if (apObj != pObject) {
            T* pOld = pObject;
            if (apObj) {
                TRefCount::Acquire(apObj);
            }
            pObject = apObj;
            if (pOld) {
                if (TRefCount::Release(pOld)) {
                    delete pOld;
                }
            }
        }
        return *this;
    }

    operator bool() const { return pObject != 0; }
    T* operator->() const { return pObject; }

    T* pObject;
};


template <class T>
struct BSTSingletonSDM {
    unsigned char ucTag;
};

namespace BSResource {
    struct NameFoundEvent;
    struct ArchiveRegisteredEvent;
    class AsyncStream;
    class Stream;
    class LooseFileLocation;

    unsigned int QPathSeparator();

    class Location {
    public:
        virtual ~Location();
        bool bMounted;
    };

    class ICacheDriveOp : public BSIntrusiveRefCounted {
    public:
        virtual ~ICacheDriveOp();
    };

    namespace CacheDrive {
        class Op : public ICacheDriveOp {
        public:
            Op(const BSFixedString& arPath, Location& arLocation);
            virtual ~Op();

            static void* operator new(size_t auiSize) {
                return MemoryManager::Instance().Allocate(auiSize, 0, false);
            }
            static void operator delete(void* apMem) {
                MemoryManager::Instance().Deallocate(apMem, false);
            }

            unsigned __int64 uiFileSize;
            BSFixedString Path;
            BSTSmartPointer<AsyncStream, BSTSmartPointerIntrusiveRefCount> spAsyncSource;
            BSTSmartPointer<Stream, BSTSmartPointerIntrusiveRefCount> spSource;
            Location* pSourceLocation;
            LooseFileLocation* pDestLocation;
            unsigned int uiPriority;
        };

        class Task : public BSIntrusiveRefCounted {
        public:
            virtual ~Task();
            Task(const char* apCleanFilesList);

            static void* operator new(size_t auiSize) {
                return MemoryManager::Instance().Allocate(auiSize, 0, false);
            }
            static void operator delete(void* apMem) {
                MemoryManager::Instance().Deallocate(apMem, false);
            }

            void AddOp(
                const BSTSmartPointer<Op, BSTSmartPointerIntrusiveRefCount>& arOp,
                unsigned int auiPriority);

            BSTArray<BSTSmartPointer<Op, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> Ops;
            const char* pCleanFilesList;
            unsigned int uiMaximumPacketAlign;
            unsigned int uiMaximumBufferSize;
            bool bCancel;
            bool bInitialCachingCompleted;
        };
    }
}

struct BSTScatterTableEmptyTraits {};
struct BSTScatterTableEmptyHashPolicy {};
struct BSTScatterTableEmptyAllocator {};

struct BSTScatterTableKernelStorage
    : public BSTScatterTableEmptyTraits
    , public BSTScatterTableEmptyHashPolicy {
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    void* pTerminator;
};

struct BSTScatterTableStorage
    : public BSTScatterTableKernelStorage
    , public BSTScatterTableEmptyAllocator {
    void* pTable;
};

struct BSTSmallArrayLocationStorage {
    unsigned int uiCapacity;
    union {
        void* pHeap;
        struct {
            BSStringPool::Entry* pPathEntry;
            BSResource::LooseFileLocation* pLocation;
        } aLocal[4];
    } ExtendedBuffer;
    BSTArrayBase Base;
};

namespace AppResourceCaching {
    namespace {
        inline const char* NormalizePath(const char* apNameText, char* apBuffer) {
            bool bContinue = true;
            char* pOut = apBuffer;
            while (bContinue) {
                int c = *apNameText++;
                if (c != '\0') {
                    if (c != '/' && c != '\\') {
                        if (c >= 'a' && c <= 'z') {
                            *pOut++ = static_cast<char>(toupper(c));
                            continue;
                        }
                    } else {
                        *pOut++ = static_cast<char>(BSResource::QPathSeparator());
                        continue;
                    }
                } else {
                    bContinue = false;
                }
                *pOut++ = static_cast<char>(c);
            }
            return apBuffer;
        }

        class Manager
            : public BSTEventSink<BSResource::NameFoundEvent>
            , public BSTEventSink<BSResource::ArchiveRegisteredEvent>
            , public BSTEventSink<TESDataHandlerPostBuildFileListEvent>
            , public BSTSingletonSDM<Manager> {
        private:
            void AddOp(const char* apNameText, BSResource::Location& arLocation, unsigned int auiPriority);

            BSSpinLock TableLock;
            BSTScatterTableStorage DirPriorityMap;
            BSSpinLock DirMapLock;
            BSTScatterTableStorage FilePriorityMap;
            BSSpinLock FileMapLock;
            BSTScatterTableStorage CachedFilesSet;
            BSTSmallArrayLocationStorage LooseLocations;
            BSResource::Location* pDefaultLocation;
            unsigned int uiCacheState;
            BSTSmartPointer<BSResource::CacheDrive::Task, BSTSmartPointerIntrusiveRefCount> spTask;
        };

        // src: PC_PDB_2019 0x140d0ec50
        void Manager::AddOp(const char* apNameText, BSResource::Location& arLocation, unsigned int auiPriority) {
            if (!spTask) {
                spTask = new BSResource::CacheDrive::Task(0);
            }
            char path[260];
            spTask->AddOp(
                BSTSmartPointer<BSResource::CacheDrive::Op, BSTSmartPointerIntrusiveRefCount>(
                    new BSResource::CacheDrive::Op(BSFixedString(NormalizePath(apNameText, path)), arLocation)),
                auiPriority);
        }
    }
}
}   // namespace ns_AppResourceCaching_Manager_AddOp

// @f4 0x140d0fb10  game/misc/AppResourceCaching.cpp:380
namespace ns_AppResourceCaching_Manager_ProcessEvent_ArchiveRegisteredEvent {
enum BSEventNotifyControl
{
    BSEVENT_CONTINUE = 0,
    BSEVENT_STOP = 1
};


template <class T>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
    virtual BSEventNotifyControl ProcessEvent(const T& arEvent, BSTEventSource<T>* apSource) = 0;
};

struct BSTSmartPointerIntrusiveRefCount;


template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(T* apObject) : pPtr(apObject)
    {
        if (pPtr)
            _InterlockedIncrement(&pPtr->uiRefCount);
    }
    ~BSTSmartPointer()
    {
        T* pObject = pPtr;
        if (pObject && _InterlockedDecrement(&pObject->uiRefCount) == 0)
            delete pObject;
    }
    const BSTSmartPointer& operator=(T* apObject);
    T* operator->() const { return pPtr; }

    T* pPtr;
};

namespace BSCRC32
{
    void GenerateCRC(unsigned int& arCRC, const void* __restrict apData, unsigned int auiSize, unsigned int auiSeed);
}

namespace BSResource
{
    enum ErrorCode
    {
        kNone = 0
    };

    struct FileID
    {
        // Both halves as one 64-bit value (name is a guess).
        unsigned __int64 QKey() const { return (unsigned __int64)uiExt << 32 | uiFile; }
        bool operator==(const FileID& aOther) const { return QKey() == aOther.QKey(); }

        unsigned int uiFile;
        unsigned int uiExt;
    };

    struct ID : FileID
    {
        ID(const char* apPath);
        // Both tests are evaluated (non-short-circuit), as the game code does.
        bool operator==(const ID& aOther) const { return FileID::operator==(aOther) & (uiDir == aOther.uiDir); }

        unsigned int uiDir;
    };

    const char* SkipPrefix(const char* apPath, const char* apPrefix);
    unsigned int QPathSeparator();

    class ICacheDriveOp : public BSIntrusiveRefCounted
    {
    public:
        virtual ~ICacheDriveOp();
    };

    namespace CacheDrive
    {
        // Bases from the RTTI of CacheDrive::Op.
        class Op : public ICacheDriveOp
        {
        };

        class Task : public BSIntrusiveRefCounted
        {
        public:
            Task(const char* apName);
            virtual ~Task();
            void AddOp(const BSTSmartPointer<Op, BSTSmartPointerIntrusiveRefCount>& aspOp, unsigned int auiValue);

            // Fields as the constructor sets them; meanings unknown.
            uint64_t uiUnknown10;   // meaning unknown (the constructor builds an array allocator here)
            uint64_t uiUnknown18;   // meaning unknown
            uint64_t uiUnknown20;   // meaning unknown (array base)
            const char* pName;      // the constructor argument; name is a guess
            uint64_t uiUnknown30;   // meaning unknown
            uint16_t usUnknown38;   // meaning unknown
        };
    }

    class Stream : public BSIntrusiveRefCounted
    {
    public:
        virtual ~Stream();
        virtual void UnknownVirtual08() = 0;   // placeholders: slots 0x08-0x88 are not used here
        virtual void UnknownVirtual10() = 0;
        virtual void UnknownVirtual18();
        virtual void UnknownVirtual20();
        virtual void UnknownVirtual28() = 0;
        virtual void UnknownVirtual30() = 0;
        virtual void UnknownVirtual38();
        virtual void UnknownVirtual40() = 0;
        virtual void UnknownVirtual48() = 0;
        virtual void UnknownVirtual50();
        virtual void UnknownVirtual58();
        virtual void UnknownVirtual60();
        virtual void UnknownVirtual68();
        virtual void UnknownVirtual70();
        virtual void UnknownVirtual78();
        virtual void UnknownVirtual80();
        virtual void UnknownVirtual88();
        // Makes a cache-drive op for the named file; the base version returns error 8.
        virtual ErrorCode UnknownVirtual90(BSTSmartPointer<ICacheDriveOp, BSTSmartPointerIntrusiveRefCount>& arspOp,
                                           const char* apPath);
    };

    struct ArchiveRegisteredEvent
    {
        const BSTSmartPointer<Stream, BSTSmartPointerIntrusiveRefCount> spSource;
        const char* pNameText;
    };

    struct NameFoundEvent;
}

struct TESDataHandlerPostBuildFileListEvent;

// Scatter table templates: names from the symbol map; layouts from this function's offsets.
template <class Key, class Value>
struct BSTScatterTableDefaultKVStorage
{
    Key key;
    Value value;
};

template <class Key, class Value>
struct BSTSetKeyValuePolicy
{
    Key key;
};

template <class Key, class Value, template <class, class> class Storage>
struct BSTScatterTableEntry : Storage<Key, Value>
{
    BSTScatterTableEntry* pNext;
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& aKey) const
    {
        unsigned int uiCRC;
        BSCRC32::GenerateCRC(uiCRC, &aKey, sizeof(Key), 0);
        return uiCRC;
    }
};

template <class Key, class Value, template <class, class> class Storage, class HashPolicy, class Allocator,
          unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy_type;
    typedef Allocator allocator_type;
};

template <class Traits>
class BSTScatterTableKernel : public Traits, public Traits::hash_policy_type
{
public:
    typedef typename Traits::entry_type entry_type;
    typedef typename Traits::key_type key_type;

    struct NoOpPreviousValueFunctor
    {
    };

    const entry_type* GetAt(const entry_type* apTable, unsigned int auiHash, const key_type& aKey) const
    {
        const entry_type* pFound = 0;
        if (apTable)
        {
            const entry_type* pEntry = &apTable[auiHash & (uiSize - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->key == aKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pTerminator);
            }
        }
        return pFound;
    }

    template <class PreviousValueFunctor>
    bool SetAt(entry_type* apTable, unsigned int auiHashValue, const typename Traits::key_type& aKey,
               const typename Traits::value_type& aValue, PreviousValueFunctor& arPreviousValueHandler);

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    entry_type* pTerminator;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::allocator_type
{
public:
    typedef BSTScatterTableKernel<Traits> kernel_type;

    bool Contains(const typename Traits::key_type& aKey) const
    {
        return kernel_type::GetAt(pTable, (*this)(aKey), aKey) != 0;
    }

    bool GetAtImpl(const typename Traits::key_type& aKey, typename Traits::value_type& arValue) const
    {
        const typename Traits::entry_type* pEntry = kernel_type::GetAt(pTable, (*this)(aKey), aKey);
        bool bFound = pEntry != 0;
        if (bFound)
            arValue = pEntry->value;
        return bFound;
    }

    bool SetAtImpl(const typename Traits::key_type& aKey, const typename Traits::value_type& aValue)
    {
        const unsigned int uiHash = (*this)(aKey);
        typename kernel_type::NoOpPreviousValueFunctor kPrevious;
        while (!kernel_type::SetAt(pTable, uiHash, aKey, aValue, kPrevious))
            Rehash();
        return true;
    }

    typename Traits::entry_type* pTable;

private:
    void Rehash();
};

namespace AppResourceCaching
{
    namespace Internal
    {
        // Hash policy of the Manager's maps: the file hash itself (body from this function).
        template <class Key>
        struct HPol;

        template <>
        struct HPol<BSResource::ID>
        {
            unsigned int operator()(const BSResource::ID& aKey) const { return aKey.uiFile; }
        };

        template <>
        struct HPol<unsigned int>
        {
            unsigned int operator()(unsigned int aKey) const { return aKey; }
        };
    }
}

template <class Key, class Value, class Table>
struct BSTHashMapTraits
{
};

template <class Key, class Value, class Table>
class BSTHashMap : public BSTHashMapTraits<Key, Value, Table>, public Table
{
public:
    bool GetAt(const Key& aKey, Value& arValue) const { return this->GetAtImpl(aKey, arValue); }
};

template <class Key, class Table>
struct BSTSetTraits
{
};

template <class Key, class Table>
class BSTSet : public BSTSetTraits<Key, Table>, public Table
{
public:
    bool Insert(const Key& aKey) { return this->SetAtImpl(aKey, aKey); }
};

typedef BSTScatterTableBase<BSTScatterTableTraits<unsigned int, unsigned int, BSTScatterTableDefaultKVStorage,
    AppResourceCaching::Internal::HPol<unsigned int>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, BSTScatterTableDefaultKVStorage> >, 8> >
    DirTable;
typedef BSTScatterTableBase<BSTScatterTableTraits<BSResource::ID, unsigned int, BSTScatterTableDefaultKVStorage,
    AppResourceCaching::Internal::HPol<BSResource::ID>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSResource::ID, unsigned int, BSTScatterTableDefaultKVStorage> >, 8> >
    FileTable;
typedef BSTScatterTableBase<BSTScatterTableTraits<BSResource::ID, BSResource::ID, BSTSetKeyValuePolicy,
    BSTScatterTableDefaultHashPolicy<BSResource::ID>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSResource::ID, BSResource::ID, BSTSetKeyValuePolicy> >, 8> >
    FileSetTable;

template <class T>
struct BSTSingletonSDM
{
};

namespace AppResourceCaching
{
    namespace
    {
        // Bases from the Manager vtable symbols (one vtable per event sink) and its RTTI.
        class Manager : public BSTSingletonSDM<Manager>,
                        public BSTEventSink<BSResource::NameFoundEvent>,
                        public BSTEventSink<BSResource::ArchiveRegisteredEvent>,
                        public BSTEventSink<TESDataHandlerPostBuildFileListEvent>
        {
        public:
            virtual BSEventNotifyControl ProcessEvent(const BSResource::ArchiveRegisteredEvent& arEvent,
                                                      BSTEventSource<BSResource::ArchiveRegisteredEvent>*);

            uint64_t uiUnknown18;   // meaning unknown
            BSTHashMap<unsigned int, unsigned int, DirTable> kDirMap;   // name is a guess
            BSTHashMap<BSResource::ID, unsigned int, FileTable> kFileMap;   // name is a guess
            BSTSet<BSResource::ID, FileSetTable> kFileSet;   // name is a guess
            uint64_t uiUnknownB0;   // meaning unknown
            uint64_t uiUnknownB8;   // meaning unknown
            uint64_t uiUnknownC0;   // meaning unknown
            uint64_t uiUnknownC8;   // meaning unknown
            uint64_t uiUnknownD0;   // meaning unknown
            uint64_t uiUnknownD8;   // meaning unknown
            uint64_t uiUnknownE0;   // meaning unknown
            uint64_t uiUnknownE8;   // meaning unknown
            uint64_t uiUnknownF0;   // meaning unknown
            uint64_t uiUnknownF8;   // meaning unknown
            uint64_t uiUnknown100;  // meaning unknown
            uint64_t uiUnknown108;  // meaning unknown
            BSTSmartPointer<BSResource::CacheDrive::Task, BSTSmartPointerIntrusiveRefCount> spTask;   // name is a guess
        };
    }
}

// Upper-cases a path and turns slashes into the path separator (name UpcasePath is a guess; not bound in
// the symbol map); returns apDest. The data\ branch below has an inlined copy of the same loop.
char* AppResourceCaching_Manager_UpcasePath(AppResourceCaching::Manager* apManager, char* apDest, const char* apSource);

namespace AppResourceCaching
{
    namespace
    {
        // src: PC_PDB_2019 0x140d0fb10
        BSEventNotifyControl Manager::ProcessEvent(const BSResource::ArchiveRegisteredEvent& arEvent,
                                                   BSTEventSource<BSResource::ArchiveRegisteredEvent>*)
        {
            BSResource::ID id(BSResource::SkipPrefix(arEvent.pNameText, "data\\"));
            if (kFileSet.Contains(id))
                return BSEVENT_CONTINUE;
            unsigned int uiValue;
            if (kFileMap.GetAt(id, uiValue))
            {
                char path[MAX_PATH];   // real fixed path buffer (pdb local "path")
                if (_strnicmp(arEvent.pNameText, "data\\", 5) != 0)
                {
                    strcpy_s(path, MAX_PATH, "DATA");
                    path[4] = (char)BSResource::QPathSeparator();
                    AppResourceCaching_Manager_UpcasePath(this, path + 5, arEvent.pNameText);
                }
                else
                {
                    const char* pSrc = arEvent.pNameText;
                    char* pDst = path;
                    bool bMore = true;
                    do
                    {
                        int c = *pSrc++;
                        if (c != 0 && (c == '/' || c == '\\'))
                            *pDst = (char)BSResource::QPathSeparator();
                        else if (c != 0 && c >= 'a' && c <= 'z')
                            *pDst = (char)toupper(c);
                        else
                        {
                            if (c == 0)
                                bMore = false;
                            *pDst = (char)c;
                        }
                        ++pDst;
                    } while (bMore);
                }
                BSTSmartPointer<BSResource::ICacheDriveOp, BSTSmartPointerIntrusiveRefCount> spop;
                if (arEvent.spSource->UnknownVirtual90(spop, path) == BSResource::kNone)
                {
                    if (!spTask.pPtr)
                        spTask = new BSResource::CacheDrive::Task(0);
                    spTask->AddOp(static_cast<BSResource::CacheDrive::Op*>(spop.pPtr), uiValue);
                }
            }
            kFileSet.Insert(id);
            return BSEVENT_CONTINUE;
        }
    }
}
}   // namespace ns_AppResourceCaching_Manager_ProcessEvent_ArchiveRegisteredEvent
