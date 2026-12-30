// Functions of shared/animation/DynamicIdleDataSingleton in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include <stdint.h>
#include <new>
#include <intrin.h>
#include "BSTArray.h"
#include "BSReadWriteLock.h"
#include "MemoryManager.h"
#include "shared/BSTObjectArenaScrapAllocBase.h"
#include "shared/FixedLengthMemoryManagementPol.h"
#include "BSTSingletonSDM.h"
#include "BSTEventSink.h"

// @f4 0x1400382a0  bscore/BSTArray.inl:1352
namespace ns_BSTArray_ConstructItems_DynamicIdleDataSingletonHelper {
// BSTArray_ConstructItems_DynamicIdleDataSingletonHelper: fills a run of slots of an array of string pairs with copies of one pair, building each copy in
// place. BSFixedString's copy constructor is bound by name; the pair and the array are private stand-ins in own
// words.

class BSFixedString  // src: symbol map
{
public:
    BSFixedString(const BSFixedString& other);

    const char* data;
};

struct FileInfo
{
    BSFixedString first;
    BSFixedString second;
};

struct StringPairArray
{
    void BSTArray_ConstructItems_DynamicIdleDataSingletonHelper(uint32_t start, uint32_t count, const FileInfo& value);

    FileInfo* entries;
};

void StringPairArray::BSTArray_ConstructItems_DynamicIdleDataSingletonHelper(uint32_t aiStartIndex, uint32_t aiCount, const FileInfo& aP0)
{
    FileInfo* slot = entries + aiStartIndex;
    for (uint32_t i = 0; i < aiCount; ++i)
        new (&slot[i]) FileInfo(aP0);
}
}   // namespace ns_BSTArray_ConstructItems_DynamicIdleDataSingletonHelper

// @f4 0x140038300  bsresource/BSResourceEntryDB.h:1029
namespace ns_BSResource_EntryDBBase_DirectoryForEachStream_lambda_b2734f83 {
// src: PC_PDB_2019 0x140038300
// BSResource::EntryDBBase<EntryDBTraits<BShkbHkxDB::DBTraits,EntryDB<BShkbHkxDB::DBTraits>>>::DirectoryForEachStream,
// instantiated with the DynamicIdleDataSingleton.cpp lambda that loads every animation-data file of a directory
// except one and adds its names to the lookup (the functor below stands in for that lambda).

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer;

namespace BSResource
{
    enum ErrorCode
    {
        EC_NONE = 0,
        EC_NOT_EXIST = 1
    };

    class FileID
    {
    public:
        FileID() : uiFile(0), uiExt(0) {}
        FileID(unsigned int auiFile, unsigned int auiExt);

        unsigned int uiFile;
        unsigned int uiExt;
    };

    struct ID : public FileID
    {
        ID() : uiDir(0) {}
        ID(unsigned int auiFile, unsigned int auiExt, unsigned int auiDir) : FileID(auiFile, auiExt), uiDir(auiDir) {}

        unsigned int uiDir;
    };

    class Stream
    {
    public:
        virtual ~Stream();

        unsigned int uiPad08;
        unsigned int uiFlags;  // reference count lives in the bits above 0xFFF
    };

    namespace SDirectory2
    {
        class Cursor;
        struct ReaderHandlePolicy;
    }
}

void BSResource_SDirectory2_HandlePolicy_ReleaseReader(BSResource::SDirectory2::Cursor* apCursor);  // SDirectory2 reader policy release

template <>
class BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount>
{
public:
    BSTSmartPointer() : pObject(0) {}
    ~BSTSmartPointer()
    {
        BSResource::Stream* pStream = pObject;
        if (pStream)
        {
            unsigned int uiCur = pStream->uiFlags;
            unsigned int uiExpected;
            unsigned int uiNew;
            do
            {
                uiExpected = uiCur;
                uiNew = uiCur - 0x1000;
                uiCur = (unsigned int)_InterlockedCompareExchange((long*)&pStream->uiFlags, (long)uiNew, (long)uiExpected);
            } while (uiCur != uiExpected);
            if (!(uiNew & 0xFFFFF000))
                delete pStream;
        }
    }

    BSResource::Stream* pObject;
};

template <>
class BSTSmartPointer<BSResource::SDirectory2::Cursor, BSResource::SDirectory2::ReaderHandlePolicy>
{
public:
    ~BSTSmartPointer() { BSResource_SDirectory2_HandlePolicy_ReleaseReader(pObject); }

    BSResource::SDirectory2::Cursor* pObject;
};

namespace BSResource
{
    namespace SDirectory2
    {
        BSTSmartPointer<Cursor, ReaderHandlePolicy> GetReader();
        bool Goto(Cursor& arCursor, const ID& arID);
        bool Next(Cursor& arCursor, ID& arID, BSTSmartPointer<Stream>& arStream);
    }
}

class BSFixedString;
struct BSTObjectArenaScrapAlloc;

template <class T, class Allocator, unsigned int N>
class BSTObjectArena;

template <>
class BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32> : public BSTObjectArenaScrapAllocBase
{
public:
    struct Page;

    BSTObjectArena() :
        pHead(0), ppTail(&pHead), pFreePages(0), pBegin(0), pEnd(0), pCurrentPage(0), uiSize(0)
    {
    }
    ~BSTObjectArena();

    Page* pHead;
    Page** ppTail;
    Page* pFreePages;
    BSFixedString* pBegin;
    BSFixedString* pEnd;
    Page* pCurrentPage;
    unsigned int uiSize;
};

typedef BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32> FixedStringArena;

class DynamicIdleDataSingletonHelper
{
public:
    void AddFilesToLookup(const FixedStringArena& arFiles);
};

// `anonymous namespace'::LoadDataFromFile
bool LoadDataFromFile(BSTSmartPointer<BSResource::Stream>& arStream, FixedStringArena& arFiles);

struct AddIdleFilesFunctor
{
    void operator()(const BSResource::ID& arID, BSTSmartPointer<BSResource::Stream>& arStream) const
    {
        if (((unsigned long long)arID.uiExt << 32 | arID.uiFile) !=
            ((unsigned long long)pSkipFile->uiExt << 32 | pSkipFile->uiFile))
        {
            FixedStringArena files;
            LoadDataFromFile(arStream, files);
            pHelper->AddFilesToLookup(files);
        }
    }

    const BSResource::FileID* pSkipFile;
    DynamicIdleDataSingletonHelper* pHelper;
};

class HkxEntryDBBase
{
public:
    BSResource::ErrorCode BSResource_EntryDBBase_DirectoryForEachStream_lambda_b2734f83(unsigned int auiDirectoryID, const AddIdleFilesFunctor& arFunctor);
};

BSResource::ErrorCode HkxEntryDBBase::BSResource_EntryDBBase_DirectoryForEachStream_lambda_b2734f83(unsigned int auiDirectoryID, const AddIdleFilesFunctor& arFunctor)
{
    BSResource::ID id;
    BSTSmartPointer<BSResource::Stream> spstream;
    BSTSmartPointer<BSResource::SDirectory2::Cursor, BSResource::SDirectory2::ReaderHandlePolicy> reader = BSResource::SDirectory2::GetReader();
    BSResource::ErrorCode hr = BSResource::EC_NOT_EXIST;
    BSResource::ID dir(0, 0, auiDirectoryID);
    BSResource::SDirectory2::Goto(*reader.pObject, dir);
    while (BSResource::SDirectory2::Next(*reader.pObject, id, spstream) && id.uiDir == auiDirectoryID)
    {
        arFunctor(id, spstream);
        hr = BSResource::EC_NONE;
    }
    return hr;
}
}   // namespace ns_BSResource_EntryDBBase_DirectoryForEachStream_lambda_b2734f83

// @f4 0x140038db0  shared/animation/DynamicIdleDataSingleton.cpp:74
namespace ns_DynamicIdleDataSingletonHelper_ctor {
class DynamicIdleDataSingletonHelper;
extern DynamicIdleDataSingletonHelper* BSTSingletonSDMBase_pinstanceS_DynamicIdleDataSingletonHelper;
template<class T, class Op> struct BSTSDMTraits {typedef T Object;typedef Op Allocator;};
template<class Traits> struct BSTSingletonSDMBase : public Traits, public Traits::Allocator { BSTSingletonSDMBase() { BSTSingletonSDMBase_pinstanceS_DynamicIdleDataSingletonHelper=static_cast<typename Traits::Object*>(this); } };
template<class T,template<class> class Operation> struct BSTSingletonSDM : public BSTSingletonSDMBase<BSTSDMTraits<T,Operation<T> > > {};
struct AnimationDataSetupEvent; struct AnimationDataCleanupEvent;
template<class T> class BSTEventSource {public: void RegisterSink(BSTEventSink<T>*);};
namespace BSTGlobalEvent {
template<class T> struct EventSource {unsigned char lifetimeState[16];BSTEventSource<T> Source;};
}
extern BSTGlobalEvent::EventSource<AnimationDataSetupEvent>* BSTSingletonSDMBase_pinstanceS_AnimationDataSetupEvent;
extern BSTGlobalEvent::EventSource<AnimationDataCleanupEvent>* BSTSingletonSDMBase_pinstanceS_AnimationDataCleanupEvent;
extern char* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_AnimationDataSetupEvent,BSTSingletonSDMOpStaticBuffer_cBuffer_AnimationDataCleanupEvent;
BSTGlobalEvent::EventSource<AnimationDataSetupEvent>* BSTGlobalEvent_EventSource_AnimationDataSetupEvent_ctor(void*,void*);
BSTGlobalEvent::EventSource<AnimationDataCleanupEvent>* BSTGlobalEvent_EventSource_AnimationDataCleanupEvent_ctor(void*,void*);
extern char BSTScatterTableKernel_deadbeef_DynamicIdleDataSingletonHelper[];
class IdleDirectoryMap {
public:
    IdleDirectoryMap():uiSize(0),uiFree(0),uiLastFree(0),pTerminator(BSTScatterTableKernel_deadbeef_DynamicIdleDataSingletonHelper),pTable(0){}
    unsigned char traits[12];
    unsigned int uiSize,uiFree,uiLastFree;
    const void* pTerminator;
    void* allocator;
    void* pTable;
};
class BSReadWriteLock {public: BSReadWriteLock(); unsigned int uiWriterThread;volatile unsigned int uiLock;};
class DynamicIdleDataSingletonHelper : public BSTSingletonSDM<DynamicIdleDataSingletonHelper,BSTSingletonSDMOpStaticBuffer>,public BSTEventSink<AnimationDataSetupEvent>,public BSTEventSink<AnimationDataCleanupEvent> {
public:
    DynamicIdleDataSingletonHelper();
    virtual ~DynamicIdleDataSingletonHelper();
    IdleDirectoryMap DirectoryToFileLookup;
    BSReadWriteLock DataLock;
};
// src: PC_PDB_2019 0x140038db0
DynamicIdleDataSingletonHelper::DynamicIdleDataSingletonHelper():DataLock() {
    if(!BSTSingletonSDMBase_pinstanceS_AnimationDataSetupEvent) BSTSingletonSDMBase_pinstanceS_AnimationDataSetupEvent=BSTGlobalEvent_EventSource_AnimationDataSetupEvent_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_AnimationDataSetupEvent,BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer+16);
    BSTSingletonSDMBase_pinstanceS_AnimationDataSetupEvent->Source.RegisterSink(this);
    if(!BSTSingletonSDMBase_pinstanceS_AnimationDataCleanupEvent) BSTSingletonSDMBase_pinstanceS_AnimationDataCleanupEvent=BSTGlobalEvent_EventSource_AnimationDataCleanupEvent_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_AnimationDataCleanupEvent,BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer+16);
    BSTSingletonSDMBase_pinstanceS_AnimationDataCleanupEvent->Source.RegisterSink(this);
}


}   // namespace ns_DynamicIdleDataSingletonHelper_ctor

// @f4 0x140039320  shared/animation/DynamicIdleDataSingleton.cpp:80
namespace ns_DynamicIdleDataSingletonHelper_dtor {
extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *(MemoryManager*)MemoryManager_Instance_cbuffer;
    }

    void Deallocate(void* pMemory, bool bAligned);

protected:
    static void UpdateInitState(char* pBuffer, unsigned int* pFence);
};

struct ArrayStorage;
void DestroyArrayStorage(ArrayStorage* apStorage);

struct AnimationDataSetupEvent;
struct AnimationDataCleanupEvent;

template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink() {}
};

template <class Event>
class BSTEventSource
{
public:
    void UnregisterSink(BSTEventSink<Event>* apSink);
};

class AnimationDataSetupEventSource
{
public:
    char pad00[0x10];
    BSTEventSource<AnimationDataSetupEvent> Source;
};

class AnimationDataCleanupEventSource
{
public:
    char pad00[0x10];
    BSTEventSource<AnimationDataCleanupEvent> Source;
};

extern AnimationDataSetupEventSource* BSTSingletonSDMBase_pinstanceS_AnimationDataSetupEvent;
extern AnimationDataCleanupEventSource* BSTSingletonSDMBase_pinstanceS_AnimationDataCleanupEvent;
extern void* BSTSingletonSDMBase_pinstanceS_DynamicIdleDataSingletonHelper;

template <class T>
struct BSTSingletonSDMBase
{
};

template <class T>
struct BSTSingletonSDMOpStaticBuffer
{
    ~BSTSingletonSDMOpStaticBuffer() { BSTSingletonSDMBase_pinstanceS_DynamicIdleDataSingletonHelper = 0; }
};

template <class T, class Op>
struct BSTSingletonSDM : public BSTSingletonSDMBase<T>, public Op
{
};

struct BSTScatterTableBaseStub;
void BSTScatterTableBase_dtor_DynamicIdleDataSingletonHelper(BSTScatterTableBaseStub* apTable);

template <class Entry>
class BSTScatterTableBase
{
public:
    ~BSTScatterTableBase() { BSTScatterTableBase_dtor_DynamicIdleDataSingletonHelper((BSTScatterTableBaseStub*)this); }

    __forceinline void ClearAndDelete()
    {
        Entry* pEntry = pEntries;
        if (pEntry)
        {
            unsigned int uiCount = uiCapacity;
            if (uiCount)
            {
                do
                {
                    --uiCount;
                    if (pEntry->pNext)
                    {
                        delete pEntry->value;
                        pEntry->pNext = 0;
                    }
                    ++pEntry;
                } while (uiCount);
            }
        }
        else
        {
            uiCapacity = 0;
        }
        uiFree = uiCapacity;
        uiGood = uiCapacity;
    }

    unsigned int uiPad00;
    unsigned int uiCapacity;  // 04
    unsigned int uiFree;      // 08
    unsigned int uiGood;      // 0c
    Entry* pSentinel;         // 10
    void* pAllocator;         // 18
    Entry* pEntries;          // 20
};

template <class Key, class Value>
class BSTHashMap
{
public:
    struct Entry
    {
        Key key;
        Value value;
        Entry* pNext;
    };

    __forceinline void ClearAndDelete() { kTable.ClearAndDelete(); }

    unsigned __int64 uiPad00;
    BSTScatterTableBase<Entry> kTable;  // 08
};

class DynamicIdleDataSingletonHelper : public BSTSingletonSDM<DynamicIdleDataSingletonHelper, BSTSingletonSDMOpStaticBuffer<DynamicIdleDataSingletonHelper> >,
                                       public BSTEventSink<AnimationDataSetupEvent>,
                                       public BSTEventSink<AnimationDataCleanupEvent>
{
public:
    virtual ~DynamicIdleDataSingletonHelper();

    struct FileInfo
    {
        char pad00[0x10];
    };

    struct FileInfoArray
    {
        ~FileInfoArray() { DestroyArrayStorage((ArrayStorage*)this); }

        void operator delete(void* apMemory)
        {
            MemoryManager::GetSingleton().Deallocate(apMemory, false);
        }

        char pad00[0x18];
    };

    BSTHashMap<unsigned int, FileInfoArray*> DirectoryToFileLookup;  // 18
    unsigned int DataLock[2];                                       // 48
};

// src: PC_PDB_2019 0x140039320
DynamicIdleDataSingletonHelper::~DynamicIdleDataSingletonHelper()
{
    if (BSTSingletonSDMBase_pinstanceS_AnimationDataSetupEvent)
    {
        BSTSingletonSDMBase_pinstanceS_AnimationDataSetupEvent->Source.UnregisterSink(this);
    }
    if (BSTSingletonSDMBase_pinstanceS_AnimationDataCleanupEvent)
    {
        BSTSingletonSDMBase_pinstanceS_AnimationDataCleanupEvent->Source.UnregisterSink(this);
    }
    DirectoryToFileLookup.ClearAndDelete();
}
}   // namespace ns_DynamicIdleDataSingletonHelper_dtor

// @f4 0x140039a00  shared/animation/DynamicIdleDataSingleton.cpp:185
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_DynamicIdleDataSingletonHelper_AddFileToLookup {
#define BSTARRAY_SPECIAL_MEMBERS

namespace BSStringPool {
    class Entry;
}

class BSFixedString {
public:
    BSFixedString() : pData(0) {}
    BSFixedString(const char* apText);
    BSFixedString(const BSFixedString& arOther);
    ~BSFixedString();
    const char* QString() const;
    bool operator==(const BSFixedString& arOther) const { return pData == arOther.pData; }

    BSStringPool::Entry* pData;
};

template <class T, unsigned int N, class Policy>
class BSStringT {
public:
    BSStringT() : pString(0), sLen(0), sMaxLen(0) {}
    BSStringT& operator+=(const char* apText);
    const char* c_str() const { return pString ? pString : pEmpty; }

    static const char* pEmpty;

    char cData[N];
    char* pString;
    uint16_t sLen;
    uint16_t sMaxLen;
};

template <unsigned int N>
class __declspec(align(16)) BSStaticStringT : public BSStringT<char, N, FixedLengthMemoryManagementPol> {
};

extern const char str_empty[];
extern const char str_empty_3[];

namespace FilePathUtilities {
    bool SplitPath(const char* apPath, BSStaticStringT<260>& arDir, BSStaticStringT<260>& arFilename);
}

namespace BSResource {
    struct FileID {
        unsigned int uiFile;
        unsigned int uiExt;
    };
    struct ID : FileID {
        ID(const char* apPath);
        unsigned int uiDir;
    };
}

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
}

template <class T0, class T1, template <class, class> class T2>
class BSTHashMap;
template <class T0, class T1>
struct BSTDefaultScatterTable;

struct BSTScatterTableDefaultKVStorage {
    template <class E>
    static auto GetKey(const E& entry) -> decltype((entry.first)) { return entry.first; }
    template <class E>
    static auto GetValue(E& entry) -> decltype((entry.second)) { return entry.second; }
    template <class E, class K, class V>
    static void Construct(E& entry, const K& key, const V& value)
    {
        entry.first = key;
        entry.second = value;
    }
};

template <class K, class V, class Storage>
struct BSTScatterTableEntry {
    bool IsEmpty() const { return !next; }
    const K& GetKey() const { return Storage::GetKey(*this); }
    V& GetValue() { return Storage::GetValue(*this); }
    BSTScatterTableEntry* GetNext() const { return next; }
    void SetNext(BSTScatterTableEntry* entry) { next = entry; }
    void Construct(const K& key, const V& value, BSTScatterTableEntry* nextEntry)
    {
        Storage::Construct(*this, key, value);
        next = nextEntry;
    }
    void Relocate(const BSTScatterTableEntry& other) { memcpy_s(this, sizeof(BSTScatterTableEntry), &other, sizeof(other)); }

    K first;
    V second;
    BSTScatterTableEntry* next;
};

template <class K>
struct BSTScatterTableDefaultHashPolicy {
    static bool Equal(const K& left, const K& right) { return left == right; }
    static unsigned int Hash(const K& key)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, key, 0);
        return hash;
    }
};

template <class E>
struct BSTScatterTableHeapAllocator {
    uint64_t unk00;
    E* entries;
};

template <class K, class V, class Storage, class HashPolicy, class Allocator, unsigned int MinSize>
struct BSTScatterTableTraits {
    typedef K Key;
    typedef V Value;
    typedef Allocator AllocatorType;
    typedef HashPolicy Hasher;
    typedef BSTScatterTableEntry<K, V, Storage> Entry;
};

template <class Traits>
class BSTScatterTableKernel {
public:
    typedef typename Traits::Key Key;
    typedef typename Traits::Value Value;
    typedef typename Traits::Entry Entry;

    struct NoOpPreviousValueFunctor {
        void operator()(const Value&) const {}
    };

    Entry* GetEntry(Entry* table, unsigned int hash) const { return table + (hash & (size - 1)); }

    Entry* GetAt(Entry* table, unsigned int hash, const Key& key) const
    {
        Entry* found = 0;
        if (table) {
            Entry* entry = GetEntry(table, hash);
            if (entry && entry->next) {
                do {
                    if (entry->first == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return found;
    }

    template <class T>
    bool GetAt(Entry* table, unsigned int hash, const Key& key, T& value) const
    {
        Entry* entry = GetAt(table, hash, key);
        bool found = entry != 0;
        if (found)
            value = entry->second;
        return found;
    }

    Entry* GetNewEntry(Entry* table);

    template <class F>
    bool SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor);

    uint32_t unk00;
    uint32_t size;
    uint32_t freeCount;
    uint32_t lastFree;
    Entry* sentinel;
};

// @f4-second-body 0x140038800
template <class Traits>
template <class F>
bool BSTScatterTableKernel<Traits>::SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor)
{
    if (table) {
        Entry* entry = GetEntry(table, hash);
        if (entry->IsEmpty()) {
            entry->Construct(key, value, sentinel);
            --freeCount;
            return true;
        }

        Entry* current = entry;
        do {
            if (Traits::Hasher::Equal(current->GetKey(), key)) {
                functor(current->GetValue());
                current->GetValue() = value;
                return true;
            }
            current = current->GetNext();
        } while (current != sentinel);

        Entry* fresh = GetNewEntry(table);
        if (fresh) {
            Entry* home = GetEntry(table, Traits::Hasher::Hash(entry->GetKey()));
            if (entry == home) {
                fresh->Construct(key, value, entry->GetNext());
                entry->SetNext(fresh);
            } else {
                while (home->GetNext() != entry)
                    home = home->GetNext();
                fresh->Relocate(*entry);
                home->SetNext(fresh);
                entry->Construct(key, value, sentinel);
            }
            return true;
        }
        return false;
    }
    return false;
}

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::AllocatorType {
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    bool GetAtImpl(typename Kernel::Key key, typename Kernel::Value& value) const
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        return Kernel::GetAt(this->entries, hash, key, value);
    }

    __forceinline void SetAt(typename Kernel::Key key, const typename Kernel::Value& value)
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->entries, hash, key, value, functor))
            Rehash();
    }

private:
    void Rehash();
};

template <class K, class V, template <class, class> class Table>
class BSTHashMap {
public:
    __forceinline void SetAt(K key, const V& value) { table.SetAt(key, value); }
    __forceinline bool GetAt(K key, V& value) const { return table.GetAtImpl(key, value); }

    uint64_t unk00;
    BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > table;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArray() {}
    static void* operator new(size_t size) { return MemoryManager::Instance().Allocate(size, 0, false); }

    uint32_t Find(const T& item) const
    {
        uint32_t result = 0xffffffff;
        for (uint32_t i = 0; i < size && result == 0xffffffff; ++i) {
            if (static_cast<const T*>(data)[i] == item)
                result = i;
        }
        return result;
    }

    uint32_t Add(const T& item)
    {
        uint32_t index = AddUninitialized(BSTArrayAllocatorFunctor<Allocator>(this), this->capacity, sizeof(T));
        if (index != 0xffffffff) {
            T* p = static_cast<T*>(this->data) + index;
            if (p)
                new (p) T(item);
        }
        return index;
    }
};

class DynamicIdleDataSingletonHelper {
public:
    struct FileInfo {
        FileInfo(const BSFixedString& arPath, const char* apName) : FilePath(arPath), Filename(apName) {}
        bool operator==(const FileInfo& arOther) const { return FilePath == arOther.FilePath; }
        BSFixedString FilePath;
        BSFixedString Filename;
    };

    void AddFileToLookup(const BSFixedString& arFileToAdd);

    uint64_t unk00[3];
    BSTHashMap<unsigned int, BSTArray<FileInfo, BSTArrayHeapAllocator>*, BSTDefaultScatterTable> DirectoryToFileLookup;
    BSReadWriteLock DataLock;
};

// src: PC_PDB_2019 0x140039a00
void DynamicIdleDataSingletonHelper::AddFileToLookup(const BSFixedString& arFileToAdd)
{
    BSStaticStringT<260> dir;
    BSStaticStringT<260> filename;
    FilePathUtilities::SplitPath(arFileToAdd.QString(), dir, filename);
    dir += str_empty_3;
    BSResource::ID idToGetDirCRC(dir.pString ? dir.pString : str_empty);
    BSTArray<FileInfo, BSTArrayHeapAllocator>* pfileA = 0;
    if (!DirectoryToFileLookup.GetAt(idToGetDirCRC.uiDir, pfileA)) {
        pfileA = new BSTArray<FileInfo, BSTArrayHeapAllocator>();
        DirectoryToFileLookup.SetAt(idToGetDirCRC.uiDir, pfileA);
    }
    {
        FileInfo info(arFileToAdd, filename.pString ? filename.pString : str_empty);
        if (pfileA->Find(info) == 0xffffffff)
            pfileA->Add(info);
    }
}
}   // namespace ns_DynamicIdleDataSingletonHelper_AddFileToLookup
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x14003a230  bscore/BSTArray.inl:1452
namespace ns_BSTArray_DestructItems_DynamicIdleDataSingletonHelper {
struct BSFixedString { ~BSFixedString(); void* data; };
struct StringPair { BSFixedString key; BSFixedString value; };
struct StringPairArray { StringPair* data; void DestroyRange(uint32_t index, uint32_t count); };
void StringPairArray::DestroyRange(uint32_t aiStartIndex, uint32_t aiCount) { StringPair* p = data + aiStartIndex; for (uint32_t i = 0; i < aiCount; i++) p[i].~StringPair(); }
}   // namespace ns_BSTArray_DestructItems_DynamicIdleDataSingletonHelper
