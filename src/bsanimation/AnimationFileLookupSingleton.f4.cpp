// Functions of bsanimation/AnimationFileLookupSingleton in the original source (src: PDB 1.10.155).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include "BSTArray_inst.h"
#include "BSFixedString.h"
#include <intrin.h>
#include <stdlib.h>
#include <new>
#include <utility>
#include <stdint.h>
#include "shared/NoOpPreviousValueFunctor.h"
#include "shared/SubgraphIdentifier.h"
#include "shared/BSTHashMapTraits.h"
#include "BSTSingletonSDM.h"
#include "shared/BSStaticStringT.h"
#include "shared/BSTScatterTableHeapAllocator.h"

// @f4 0x1416e8920  bsanimation/AnimationFileLookupSingleton.cpp:103
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_AnimationFileLookupSingletonHelper_dtor {
#define BSTARRAY_SPECIAL_MEMBERS


struct AnimationDataSetupEvent {};
struct AnimationDataCleanupEvent {};


template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray()
    {
        T* pItems = static_cast<T*>(this->data);
        if (pItems)
        {
            for (uint32_t i = this->size; i; --i, ++pItems)
                pItems->~T();
            this->Allocator::Deallocate();
            this->size = 0;
        }
    }
    static void operator delete(void* pMemory) { MemoryManager::Instance().Deallocate(pMemory, false); }
};


template <class T>
class BSTEventSink
{
public:
    virtual ~BSTEventSink() {}
    virtual void ProcessEvent(const T& arEvent) = 0;
};

template <class T>
class BSTEventSource
{
public:
    void UnregisterSink(BSTEventSink<T>* apSink);
    BSSpinLock mLock;
    BSTArray<BSTEventSink<T>*> pSinksA, pPendingRegistersA, pPendingUnregistersA;
    unsigned char cNotifying;
};

// Stand-in for BSTGlobalEvent::EventSource<T> (name is a guess): the source itself sits 0x10 bytes in.
template <class T>
struct GlobalEventSource
{
    uint64_t uiUnknown00;      // meaning unknown (kill-event sink base)
    uint64_t uiUnknown08;      // meaning unknown
    BSTEventSource<T> source;
};

extern GlobalEventSource<AnimationDataSetupEvent>* BSTSingletonSDMBase_pinstanceS_AnimationDataSetupEvent;     // BSTGlobalEvent::EventSource<AnimationDataSetupEvent>::pinstanceS
extern GlobalEventSource<AnimationDataCleanupEvent>* BSTSingletonSDMBase_pinstanceS_AnimationDataCleanupEvent;   // BSTGlobalEvent::EventSource<AnimationDataCleanupEvent>::pinstanceS
extern void* BSTSingletonSDMBase_pinstanceS_AnimationFileLookupSingletonHelper;                                           // AnimationFileLookupSingletonHelper pinstanceS

template <class Key, class Value>
struct BSTScatterTableDefaultKVStorage
{
    Key key;
    Value value;
};

template <class Key, class Value, template <class, class> class Storage>
struct BSTScatterTableEntry : Storage<Key, Value>
{
    BSTScatterTableEntry* pNext;
};

template <class Key> struct BSTScatterTableDefaultHashPolicy {};

template <class Key, class Value, template <class, class> class Storage, class HashPolicy, class Allocator, unsigned N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value mapped_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy;
    typedef Allocator allocator_type;
};

template <class Traits>
struct BSTScatterTableKernel : Traits, Traits::hash_policy
{
    typedef typename Traits::entry_type Entry;
    unsigned uiSize;
    unsigned uiFree;
    unsigned uiLastFree;
    Entry* pTerminator;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::allocator_type
{
public:
    typedef typename Traits::key_type Key;
    typedef typename Traits::mapped_type Value;
    typedef typename Traits::entry_type Entry;
    Entry* pTable;

    // name and signature are guesses: empties every slot, handing each pair to the functor first
    void Clear(void (*apFunctor)(const Key&, const Value&))
    {
        Entry* pEntry = pTable;
        if (pEntry)
        {
            for (unsigned remaining = this->uiSize; remaining--; ++pEntry)
            {
                if (pEntry->pNext)
                {
                    apFunctor(pEntry->key, pEntry->value);
                    pEntry->pNext = 0;
                    pEntry->~Entry();
                }
            }
        }
        else
            this->uiSize = 0;
        this->uiLastFree = this->uiFree = this->uiSize;
    }
protected:
    ~BSTScatterTableBase();
};

template <class Key, class Value>
struct DefaultScatterTableTraits
{
    typedef BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<Key>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >, 8> Type;
};


template <class Key, class Value>
class BSTHashMap : public BSTHashMapTraits<Key, Value>,
                   public BSTScatterTableBase<typename DefaultScatterTableTraits<Key, Value>::Type>
{
};

template <class T, class Storage> struct BSTSDMTraits { typedef Storage Allocator; };
template <class Traits> struct BSTSingletonSDMBase : Traits, Traits::Allocator {};

template <class T, template <class> class Storage = BSTSingletonSDMOpStaticBuffer>
struct BSTSingletonSDM : BSTSingletonSDMBase<BSTSDMTraits<T, Storage<T> > >
{
    ~BSTSingletonSDM() { BSTSingletonSDMBase_pinstanceS_AnimationFileLookupSingletonHelper = 0; }
};

typedef const BSTArray<BSFixedString>* FileListPtr;

namespace
{
    template <class Key>
    void DeleteFileList(const Key&, const FileListPtr& apFileList)   // name is a guess
    {
        delete apFileList;
    }

    class AnimationFileLookupSingletonHelper : public BSTSingletonSDM<AnimationFileLookupSingletonHelper>,
                                               public BSTEventSink<AnimationDataSetupEvent>,
                                               public BSTEventSink<AnimationDataCleanupEvent>
    {
    public:
        virtual ~AnimationFileLookupSingletonHelper();
        virtual void ProcessEvent(const AnimationDataSetupEvent&);
        virtual void ProcessEvent(const AnimationDataCleanupEvent&);

        BSTHashMap<BSFixedString, FileListPtr> kFilesByName;          // name is a guess
        BSTHashMap<SubgraphIdentifier, FileListPtr> kFilesBySubgraph; // name is a guess
    };

    // src: PC_PDB_2019 0x1416e8920
    AnimationFileLookupSingletonHelper::~AnimationFileLookupSingletonHelper()
    {
        if (BSTSingletonSDMBase_pinstanceS_AnimationDataSetupEvent)
            BSTSingletonSDMBase_pinstanceS_AnimationDataSetupEvent->source.UnregisterSink(static_cast<BSTEventSink<AnimationDataSetupEvent>*>(this));
        if (BSTSingletonSDMBase_pinstanceS_AnimationDataCleanupEvent)
            BSTSingletonSDMBase_pinstanceS_AnimationDataCleanupEvent->source.UnregisterSink(static_cast<BSTEventSink<AnimationDataCleanupEvent>*>(this));

        kFilesByName.Clear(DeleteFileList<BSFixedString>);
        kFilesBySubgraph.Clear(DeleteFileList<SubgraphIdentifier>);
    }
}
}   // namespace ns_AnimationFileLookupSingletonHelper_dtor
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1416e8fd0  bsanimation/AnimationFileLookupSingleton.cpp:116
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_AnimationFileLookupSingleton_lambda_4e87f40f_operator_call {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSFIXEDSTRING_SPECIAL_MEMBERS

namespace BSResource {
    struct FileID {
        unsigned int uiFile, uiExt;
        uint64_t Key() const { return (uint64_t(uiExt) << 32) | uiFile; }
        bool operator!=(const FileID& id) const { return Key() != id.Key(); }
    };

    class Stream {
    public:
        struct Methods {
            void* beforeClose[2];
            void (*DoClose)(Stream*);
            void* beforeGetName[12];
            bool (*DoGetName)(const Stream*, BSFixedString&);
        };
        const Methods* methods;
        unsigned int uiTotalSize;
        // Stream state is shared with other users of the same handle.
        volatile long uiFlags;

        void Close() {
            long flags;
            do {
                flags = uiFlags;
            } while (_InterlockedCompareExchange(&uiFlags, flags & ~14L, flags) != flags);
            methods->DoClose(this);
        }
    };
}

template<class T, template<class> class Policy> class BSTSmartPointer;
template<class T> struct BSTSmartPointerIntrusiveRefCount;
template<> class BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> {
public:
    BSResource::Stream* pPtr;
};
typedef BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> StreamPtr;

class BSResourceNiBinaryStream {
public:
    BSResourceNiBinaryStream(const StreamPtr&, bool, bool);
    virtual ~BSResourceNiBinaryStream();
    uint64_t position;
    StreamPtr stream;
    void* buffer;
    uint64_t streamPos;
    unsigned int lastError;
};


typedef BSTArray<BSFixedString, BSTArrayHeapAllocator> FileList;
struct SubgraphIdentifier {
    explicit SubgraphIdentifier(uint64_t);
    uint64_t id;
};
// Only the backing entries are accessed here. Rehash can replace them.
struct AnimationFileTable {
    unsigned int state, capacity, freeCount, freeIndex;
    void* sentinel;
    void* allocator;
    void* entries;
    uint64_t reserved;
};
struct AnimationFileLookupSingleton {
    char lookupState[0x20];
    AnimationFileTable projects;
    AnimationFileTable subgraphs;
};
struct AnimationFileVisitor {
    const BSResource::FileID& excluded;
    AnimationFileLookupSingleton* lookup;
    unsigned int operator()(const BSResource::FileID& arFileID, const StreamPtr& arspStream) const;
};

extern bool ReadAnimiationFileData(BSResourceNiBinaryStream& arGeneratorDataFile, unsigned int& arVersion,
                          FileList& arFilesInProjectA, bool& arbForSubgraph, char* aReadFilename);
namespace BSStringUtilities { char* Rstrip(char* apString); }
namespace FilePathUtilities {
    bool SplitPath(const char* apFilePath, BSStaticStringT<260>& arsDirName, BSStaticStringT<260>& arsFileName);
    bool SplitExt(const char* apFilePath, BSStaticStringT<260>& arsRootName, BSStaticStringT<260>& arsExtension);
}
namespace BSCRC32 { void GenerateCRC(unsigned int& aiCRC, uint64_t auiData, unsigned int aInitialValue); }
// Both insertions pass the table, its current entries and the value by address.
extern bool BSTScatterTableKernel_SetAt_SubgraphIdentifier_BSTArray_BSFixedString_NoOpPreviousValueFunctor(AnimationFileTable*, void*, unsigned int, const SubgraphIdentifier&,
                          const FileList* const&, NoOpPreviousValueFunctor&);
// Rebuilding the subgraph table takes only its receiver.
extern void BSTScatterTableBase_Rehash_SubgraphIdentifier_BSTArray(AnimationFileTable*);
// The project table uses a string key and the same previous-value policy.
extern bool BSTScatterTableKernel_SetAt_BSFixedString_BSTArray_NoOpPreviousValueFunctor(AnimationFileTable*, void*, unsigned int, const BSFixedString&,
                          const FileList* const&, NoOpPreviousValueFunctor&);
// Rebuilding the project table takes only its receiver.
extern void BSTScatterTableBase_Rehash_BSFixedString_BSTArray(AnimationFileTable*);

struct AnimationFileData {
    unsigned int version;
    FileList filenameA;

    bool Read(BSResourceNiBinaryStream& stream, bool& forSubgraph, char* name) {
        version = 0;
        return ReadAnimiationFileData(stream, version, filenameA, forSubgraph, name);
    }
};

// The callback reads the excluded ID and the lookup from its two captures.
// Both paths return the same 32-bit enumeration result.
// src: PC_PDB_2019 0x1416e8fd0
unsigned int AnimationFileVisitor::operator()(const BSResource::FileID& arFileID,
                                              const StreamPtr& arspStream) const
{
    if (arFileID != excluded) {
        BSResourceNiBinaryStream generatorDataFile(arspStream, true, true);
        bool bforSubgraph = false;
        AnimationFileData files;
        FileList& filenameA = files.filenameA;
        char readFilename[1024];
        readFilename[0] = 0;
        if (files.Read(generatorDataFile, bforSubgraph, readFilename)) {
            BSFixedString streamName(BSStringUtilities::Rstrip(readFilename));
            if (files.version < 3) {
                arspStream.pPtr->methods->DoGetName(arspStream.pPtr, streamName);
                BSStaticStringT<260> filenameNoExt, unused;
                FilePathUtilities::SplitPath(streamName.QString(), unused, filenameNoExt);
                FilePathUtilities::SplitExt(filenameNoExt.c_str(), filenameNoExt, unused);
                streamName = filenameNoExt.c_str();
            }
            FileList* created = new (MemoryManager::Instance().Allocate(sizeof(FileList), 0, false)) FileList;
            const unsigned int newSize = created->size;
            const unsigned int oldSize = filenameA.size;
            const FileList* parray = created;
            filenameA.size = newSize;
            created->size = oldSize;
            std::swap(filenameA.capacity, created->capacity);
            std::swap(filenameA.data, created->data);

            if (bforSubgraph) {
                SubgraphIdentifier subgraphID(_strtoui64(streamName.QString(), 0, 10));
                AnimationFileTable& table = lookup->subgraphs;
                unsigned int crc;
                BSCRC32::GenerateCRC(crc, subgraphID.id, 0);
                const unsigned int hash = crc;
                NoOpPreviousValueFunctor handler;
                while (!BSTScatterTableKernel_SetAt_SubgraphIdentifier_BSTArray_BSFixedString_NoOpPreviousValueFunctor(&table, table.entries, hash, subgraphID, parray, handler))
                    BSTScatterTableBase_Rehash_SubgraphIdentifier_BSTArray(&table);
            } else {
                AnimationFileTable& table = lookup->projects;
                unsigned int crc;
                BSCRC32::GenerateCRC(crc, reinterpret_cast<uint64_t>(streamName.pData), 0);
                const unsigned int hash = crc;
                NoOpPreviousValueFunctor handler;
                while (!BSTScatterTableKernel_SetAt_BSFixedString_BSTArray_NoOpPreviousValueFunctor(&table, table.entries, hash, streamName, parray, handler))
                    BSTScatterTableBase_Rehash_BSFixedString_BSTArray(&table);
            }
        }
        arspStream.pPtr->Close();
        BSFixedString* names = static_cast<BSFixedString*>(filenameA.data);
        if (names) {
            if (filenameA.size) {
                size_t count = filenameA.size;
                do {
                    names->~BSFixedString();
                    ++names;
                } while (--count);
            }
            filenameA.Deallocate();
            filenameA.size = 0;
        }
    }
    return 1;
}
}   // namespace ns_AnimationFileLookupSingleton_lambda_4e87f40f_operator_call
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1416e9600  bscore/BSTArray.inl:1352

struct FixedStringArray
{
    BSFixedString* data;
    uint32_t capacity;
    uint32_t unk0C;
    uint32_t size;

    void BSTArray_BSFixedString_BSTArrayHeapAllocator_ConstructItems_char(uint32_t index, uint32_t count, const char* value);
};

void FixedStringArray::BSTArray_BSFixedString_BSTArrayHeapAllocator_ConstructItems_char(uint32_t index, uint32_t count, const char* value)
{
    BSFixedString* item = data + index;
    for (uint32_t i = 0; i < count; ++i)
    {
        new (item) BSFixedString(value);
        ++item;
    }
}

// @f4 0x1416e9650  bsresource/BSResourceEntryDB.h:1029

struct RefCountedEntry
{
    virtual void DeleteThis(uint32_t flags);

    uint32_t unk08;
    long refCount;  // upper 20 bits count references

    void DecRef()
    {
        long oldValue = refCount;
        long expected;
        long newValue;
        do {
            expected = oldValue;
            newValue = expected - 0x1000;
            oldValue = _InterlockedCompareExchange(&refCount, newValue, expected);
        } while (oldValue != expected);
        if ((newValue & 0xFFFFF000) == 0) {
            DeleteThis(1);
        }
    }
};

struct EntryPtr
{
    RefCountedEntry* ptr;

    EntryPtr() : ptr(0) {}
    ~EntryPtr()
    {
        if (ptr) {
            ptr->DecRef();
        }
    }
};

struct QueryRange
{
    uint32_t begin;
    uint32_t end;
};

QueryRange* BSResource_FileID_ctor_uint(QueryRange* range, uint32_t begin, uint32_t end);

struct QueryKey
{
    QueryRange range;
    uint32_t type;

    QueryKey()
    {
        range.begin = 0;
        range.end = 0;
        type = 0;
    }

    explicit QueryKey(uint32_t a_type)
    {
        BSResource_FileID_ctor_uint(&range, 0, 0);
        type = a_type;
    }
};

struct QueryData;

struct Query;
Query* BSResource_SDirectory2_GetReader(Query* query);
void BSResource_SDirectory2_HandlePolicy_ReleaseReader(QueryData* data);

struct Query
{
    QueryData* data;

    Query() { BSResource_SDirectory2_GetReader(this); }
    ~Query() { BSResource_SDirectory2_HandlePolicy_ReleaseReader(data); }
};


void BSResource_SDirectory2_Goto(QueryData* data, QueryKey* filter);
bool BSResource_SDirectory2_Next_BSTSmartPointer(QueryData* data, QueryKey* key, EntryPtr* entry);
void AnimationFileLookupSingleton_lambda_4e87f40f_operator_call(void* target, QueryKey* key, EntryPtr* entry);

uint32_t BSResource_EntryDBBase_DirectoryForEachStream_lambda_4e87f40f(void* self, uint32_t type, void* target)
{
    QueryKey key;
    EntryPtr entry;
    Query query;
    uint32_t none = 1;
    QueryKey filter(type);
    BSResource_SDirectory2_Goto(query.data, &filter);

    while (BSResource_SDirectory2_Next_BSTSmartPointer(query.data, &key, &entry) && key.type == type) {
        AnimationFileLookupSingleton_lambda_4e87f40f_operator_call(target, &key, &entry);
        none = 0;
    }
    return none;
}

