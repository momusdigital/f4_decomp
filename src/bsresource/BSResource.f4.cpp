// Functions of bsresource/BSResource in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <windows.h>
#include <utility>
#include "MemoryManager.h"
#include <intrin.h>
#include <stdint.h>
#include <new>
#include <string.h>
#include "BSFixedString.h"
#include "BSReadWriteLock.h"
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/BSTScatterTableEntry.h"

// @f4 0x141b7d350  bsresource/BSResource.cpp:1225
namespace ns_BSResource_RegisterDBForExtension {

namespace BSResource {
class IEntryDB;
namespace Hash {
template <class T> struct HPol;
}
}

template <class Key, class Value, class Storage, class Hash, class Allocator, unsigned int Capacity>
struct BSTScatterTableTraits {
    typedef Key KeyType;
    typedef Value ValueType;
};

template <class Traits> struct BSTScatterTableKernel {
    struct NoOpPreviousValueFunctor {};
};

template <class Traits> class BSTScatterTableBase {
protected:
    template <class PreviousValue>
    bool SetAtImpl(const typename Traits::KeyType& key, const typename Traits::ValueType& value,
                   PreviousValue& previousValue);
};

template <class Key, class Value, unsigned int Capacity, template <class> class Hash>
struct BSTStaticHashMapBase {
    template <class Entry> struct Allocator;
};

template <class Traits, class Key, class Value> class ExtensionMap : private BSTScatterTableBase<Traits> {
public:
    void SetAt(const Key& key, const Value& value)
    {
        typename BSTScatterTableKernel<Traits>::NoOpPreviousValueFunctor previousValue;
        this->SetAtImpl(key, value, previousValue);
    }
};

namespace BSResource {
typedef BSTScatterTableDefaultKVStorage ExtensionStorage;
typedef BSTScatterTableEntry<unsigned int, IEntryDB*, ExtensionStorage> ExtensionEntry;
typedef BSTStaticHashMapBase<unsigned int, IEntryDB*, 128, Hash::HPol> ExtensionMapBase;
typedef BSTScatterTableTraits<unsigned int, IEntryDB*, ExtensionStorage, Hash::HPol<unsigned int>,
                              ExtensionMapBase::Allocator<ExtensionEntry>, 128> ExtensionTraits;

struct ResourceRegistry {
    unsigned int state;
    BSReadWriteLock extensionLock;
    unsigned char precedingState[12];
    ExtensionMap<ExtensionTraits, unsigned int, IEntryDB*> extensions;

    void RegisterDBForExtension(unsigned int extension, IEntryDB* database);
};

template <class LockType> struct BSAutoLockWriteLockPolicy {
    static void Lock(LockType& lock) { lock.LockForWrite(); }
    static void Unlock(LockType& lock) { lock.UnlockWrite(); }
};

inline void ResourceRegistry::RegisterDBForExtension(unsigned int extension, IEntryDB* database)
{
    BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> lock(extensionLock);
    extensions.SetAt(extension, database);
}

void RegisterDBForExtension(unsigned int extension, IEntryDB* database);
}

extern "C" BSResource::ResourceRegistry* BSTSingletonSDMBase_pinstanceS_ExtensionToDB;

// src: PC_PDB_2019 0x141b7d350
void BSResource::RegisterDBForExtension(unsigned int extension, IEntryDB* database)
{
    BSTSingletonSDMBase_pinstanceS_ExtensionToDB->RegisterDBForExtension(extension, database);
}
}   // namespace ns_BSResource_RegisterDBForExtension

// @f4 0x141b7d3f0  bsresource/BSResource.cpp:1299
struct Service;
void BSResource_SDirectory2_HandlePolicy_ReleaseReader(Service* service);

// Holds the service for as long as it lives and gives it back afterwards.
struct ServiceHandle {
    ~ServiceHandle() { BSResource_SDirectory2_HandlePolicy_ReleaseReader(service); }

    Service* service;
};

ServiceHandle BSResource_SDirectory2_GetReader();

struct Request;
struct Reply;
bool BSResource_SDirectory2_Retrieve_ID_Stream(Service* service, Request* request, Reply* reply);

// Runs the request through the service; returns 1 when the service did not handle it, 0 when it did.
uint32_t BSResource_GetStream(Request* request, Reply* reply)
{
    return !BSResource_SDirectory2_Retrieve_ID_Stream(BSResource_SDirectory2_GetReader().service, request, reply);
}

// @f4 0x141b7d4b0  bsresource/BSResource.cpp:1348
namespace ns_BSResource_GetInfoAndLocation {
// src: RTTI (BSResource::Location; BSResource::(anonymous)::LocationTree, whose anonymous-namespace vtable can only be
// referenced as data here). Runs one request through a stack LocationTree rooted at the given location and the
// global root (BSTSingletonSDMBase_pinstanceS_GlobalPaths), using its slot-6 handler, then lets the Location part unmount if it was mounted.

struct LocationData;
extern LocationData* BSTSingletonSDMBase_pinstanceS_GlobalPaths;   // global root location

typedef uint32_t (*LocationTreeHandler)(void* tree, void* a, void* b, void* c);
typedef void (*LocationUnmount)(void* location);

extern const void* const BSResource_LocationTree_vftable[];   // ??_7LocationTree@?A0xf274e698@BSResource@@6B@
extern const void* const BSResource_Location_vftable[];   // ??_7Location@BSResource@@6B@

struct LocalLocationTree
{
    LocalLocationTree(LocationData* parent)
        : vtable(BSResource_LocationTree_vftable), mounted(false), parent(parent), root(BSTSingletonSDMBase_pinstanceS_GlobalPaths) {}
    ~LocalLocationTree() throw()
    {
        vtable = BSResource_Location_vftable;
        if (mounted)
            Unmount();
    }

    void Unmount() throw() { ((LocationUnmount)BSResource_Location_vftable[2])(this); }
    uint32_t Handle(void* a, void* b, void* c) throw() { return ((LocationTreeHandler)BSResource_LocationTree_vftable[6])(this, a, b, c); }

    const void* const* vtable;       // 00
    bool mounted;                    // 08
    LocationData* parent;   // 10
    LocationData* root;     // 18
};

uint32_t BSResource_GetInfoAndLocation(void* apNameText, void* arResult, void* arpLocation, LocationData* apOptionalStart)
{
    LocalLocationTree locs(apOptionalStart);
    return locs.Handle(apNameText, arResult, arpLocation);
}
}   // namespace ns_BSResource_GetInfoAndLocation

// @f4 0x141b7d520  bsresource/BSResource.cpp:1359
namespace ns_BSResource_RescanFor {

template<class T> struct BSTSmartPointerIntrusiveRefCount;
template<class T, template<class> class Policy>
class BSTSmartPointer {
public:
    T* pPtr;
    T& operator*() const { return *pPtr; }
    ~BSTSmartPointer() { Policy<T>::ReleaseReader(pPtr); }
};

namespace BSResource {
    // Field names of the resource ID and the file metadata are inferred.
    enum ErrorCode { kNone = 0 };
    struct ID {
        explicit ID(const char*);
        uint32_t uiFile, uiExtension, uiDirectory;
    };
    struct Timestamp {
        uint32_t low;
        uint32_t high;
    };
    struct Info {
        Timestamp creationTime;
        Timestamp modificationTime;
        uint64_t fileSize;
        Info() : creationTime(), modificationTime() {}
    };
    namespace SDirectory2 {
        class Cursor;
        struct HandlePolicy {
            static void ReleaseReader(Cursor*);
        };
        template<class T> struct ReaderHandlePolicy : HandlePolicy {};
        BSTSmartPointer<Cursor, ReaderHandlePolicy> GetReader();
        bool Exists(Cursor&, const ID&);
    }

    class Location;
    class Stream;
    class AsyncStream;
    class LocationTraverser {
    public:
        virtual ~LocationTraverser() {}
        virtual void ProcessName(const char*, Location&) = 0;
    };
    class Location {
    public:
        bool bMounted;
        Location() : bMounted(false) {}
        virtual ~Location() { Unmount(); }
        void Unmount() { if (bMounted) DoUnmount(); }
        ErrorCode GetInfo(const char* path, Info& info, LocationTraverser* scan) {
            return DoGetInfo(path, info, scan);
        }
        virtual ErrorCode DoMount();
        virtual void DoUnmount();
        virtual ErrorCode DoCreateStream(const char*, BSTSmartPointer<Stream, BSTSmartPointerIntrusiveRefCount>&, Location*&, bool, LocationTraverser*);
        virtual ErrorCode DoCreateAsyncStream(const char*, BSTSmartPointer<AsyncStream, BSTSmartPointerIntrusiveRefCount>&, Location*&, bool, LocationTraverser*);
        virtual ErrorCode DoTraversePrefix(const char*, LocationTraverser&);
        virtual ErrorCode DoGetInfo(const char*, Info&, LocationTraverser*);
        virtual ErrorCode DoGetInfo(const char*, Info&, Location*&);
    };
    namespace {
        class LocationTree : public Location {
        public:
            Location* start;
            Location* root; // inferred from the resource singleton
            explicit LocationTree(Location* aRoot) : root(aRoot) {}
            virtual ErrorCode DoGetInfo(const char*, Info&, LocationTraverser*);
        };
        class RegisterFoundStreamTraverser : public LocationTraverser {
        public:
            const ID& key;
            RegisterFoundStreamTraverser(const ID& aKey) : key(aKey) {}
            virtual void ProcessName(const char*, Location&);
        };
    }
}
extern BSResource::Location* BSTSingletonSDMBase_pinstanceS_GlobalPaths;
namespace BSResource {
    // src: PC_PDB_2019 0x141b7d520
    ErrorCode RescanFor(const char* apNameText, Location* apOptionalStart, bool abForceLooseScan)
    {
        ID id(apNameText);
        if (abForceLooseScan || !SDirectory2::Exists(*SDirectory2::GetReader(), id)) {
            Info scratch;
            LocationTree locs(BSTSingletonSDMBase_pinstanceS_GlobalPaths);
            scratch.fileSize = 0; // Q14: split the scratch and tree initializations, preserving store order.
            locs.start = apOptionalStart;
            RegisterFoundStreamTraverser traverser(id);
            return locs.GetInfo(apNameText, scratch, &traverser);
        }
        return kNone;
    }
}
}   // namespace ns_BSResource_RescanFor

// @f4 0x141b7d750  bsresource/BSResource.cpp:1379
namespace ns_BSResource_ReplicateAt {
struct BSTSmartPointerIntrusiveRefCount;
template<class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer(BSTSmartPointer&& rhs) : pPtr(rhs.pPtr) { rhs.pPtr = nullptr; }
    ~BSTSmartPointer() { Policy::Release(pPtr); }
    T& operator*() const { return *pPtr; }
private:
    T* pPtr;
};

namespace BSResource {
enum ErrorCode { kNone, kNotFound }; // Names inferred from results.
struct FileID {
    unsigned int fileHash, extension; // Names inferred from path hashing.
};
struct ID : FileID {
    explicit ID(const char*);
    unsigned int uiDir;
};
struct Info {
    Info() : ModifyTime(), CreateTime(), uiFileSize(0) {}
    FILETIME ModifyTime, CreateTime;
    uint64_t uiFileSize;
};
class Location;
class LocationTraverser {
public:
    virtual ~LocationTraverser() {}
    virtual void Visit(const char*, Location&) = 0; // Name inferred from callback use.
};
class Stream;
class AsyncStream;
class Location {
public:
    Location() : bMounted(false) {}
    virtual ~Location() { if (bMounted) Unmount(); }
    void Unmount() { DoUnmount(); }
    ErrorCode GetInfo(const char* path, Info& info, LocationTraverser* traverser) {
        return DoGetInfo(path, info, traverser);
    }
    virtual ErrorCode DoMount();
    virtual void DoUnmount();
    virtual ErrorCode DoCreateStream(const char*, BSTSmartPointer<Stream>&, Location*&, bool, LocationTraverser*);
    virtual ErrorCode DoCreateAsyncStream(const char*, BSTSmartPointer<AsyncStream>&, Location*&, bool, LocationTraverser*);
    virtual ErrorCode DoTraversePrefix(const char*, LocationTraverser&);
    virtual ErrorCode DoGetInfo(const char*, Info&, LocationTraverser*);
    virtual ErrorCode DoGetInfo(const char*, Info&, Location*&);
    bool bMounted;
};

namespace SDirectory2 {
class Cursor;
class HandlePolicy {
public:
    static void ReleaseWriter(Cursor*);
};
struct WriterHandlePolicy {
    static void Release(Cursor* cursor) { HandlePolicy::ReleaseWriter(cursor); }
};
typedef BSTSmartPointer<Cursor, WriterHandlePolicy> Writer;
Writer GetWriter();
bool Exists(Cursor&, const ID&);
void ReplicateTo(const Writer&, const ID&);
void Register(const Writer&, const ID&, const char*, Location*);
}

extern Location* BSTSingletonSDMBase_pinstanceS_GlobalPaths; // pinstanceS
}
extern "C" const void* const BSResource_LocationTree_vftable[];
namespace BSResource {
struct LocationTree : Location {
    LocationTree(Location* start) : pStart(start) { *reinterpret_cast<const void* const**>(this) = BSResource_LocationTree_vftable; pFallback = BSTSingletonSDMBase_pinstanceS_GlobalPaths; }

    Location* pStart;
    Location* pFallback;
};


// src: PC_PDB_2019 0x141b7d750
ErrorCode ReplicateAt(const BSFixedString& aSourceNameText, const ID& aTargetNameID,
                      bool abRescanIfMissing, Location* apOptionalStart)
{
    ID id(aSourceNameText.QString());
    SDirectory2::Writer hw = SDirectory2::GetWriter();
    ErrorCode result = kNotFound;
    if (SDirectory2::Exists(*hw, id)) {
        SDirectory2::ReplicateTo(hw, aTargetNameID);
        result = kNone;
    } else if (abRescanIfMissing) {
        Info scratch;
        LocationTree locs(apOptionalStart);
        struct ReplicateFoundFunctor : LocationTraverser {
            ReplicateFoundFunctor(const ID& source, const ID& target, SDirectory2::Writer& hw)
                : source(source), target(target), writer(std::move(hw)) {}
            virtual void Visit(const char* path, Location& location) {
                SDirectory2::Register(writer, source, path, &location);
                SDirectory2::ReplicateTo(writer, target);
            }
            const ID& source;
            const ID& target;
            SDirectory2::Writer writer;
        } functor(id, aTargetNameID, hw);
        result = locs.GetInfo(aSourceNameText.QString(), scratch, &functor);
    }
    return result;
}
}
}   // namespace ns_BSResource_ReplicateAt

// @f4 0x141b7ee80  bsresource/BSResource.cpp:237
namespace ns_BSResource_GlobalLocations_Traverse_AsyncStream {
// Holds the spin lock for its scope.
struct BSAutoLock
{
    explicit BSAutoLock(BSSpinLock* l) throw() : lock(l) { lock->Lock(); }
    ~BSAutoLock() throw()
    {
        if (lock)
            lock->Unlock();
    }

    BSSpinLock* lock;
};

class Location
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual int DoCreateStream(const char* path, void* a, void* b, bool flag, uint64_t c);

    int CreateStream(const char* path, void* a, void* b, bool flag, uint64_t c)
    {
        if (path)
            return DoCreateStream(path, a, b, flag, c);
        return 2;
    }
};

// TCreateStreamFunctor<...>
struct Functor
{
    int operator()(Location* location, const char* path)
    {
        return location->CreateStream(path, a, b, flag, c);
    }

    void* a;            // 0x00
    void* b;            // 0x08
    uint64_t c;         // 0x10
    bool flag;          // 0x18
};

struct Entry
{
    Entry* next;           // 0x00
    Location* location;   // 0x08
};

struct GlobalLocations
{
    uint8_t pad00[0x14];
    BSSpinLock lock;            // 0x14
    Entry* head;       // 0x20

    int BSResource_GlobalLocations_Traverse_AsyncStream(const char* apPath, Functor& arFunctor);
};

// src: PC_PDB_2019 0x141b7ee80 (GlobalLocations::Traverse<TCreateStreamFunctor<...>>)
int GlobalLocations::BSResource_GlobalLocations_Traverse_AsyncStream(const char* apPath, Functor& arFunctor)
{
    BSAutoLock guard(&lock);
    int result = 1;
    for (Entry* node = head; node && result; node = node->next)
        result = arFunctor(node->location, apPath);
    return result;
}
}   // namespace ns_BSResource_GlobalLocations_Traverse_AsyncStream

// @f4 0x141b7f0f0  bsresource/BSResource.cpp:237
namespace ns_BSResource_GlobalLocations_Traverse_Stream {
struct BSTSmartPointerIntrusiveRefCount {
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* pPtr;
};

namespace BSResource {
enum ErrorCode {
    kErrorNone = 0,
    kErrorNotExist = 1,
    kErrorInvalidPath = 2
};

class Stream;
class LocationTraverser;

class Location {
public:
    virtual ~Location();
    virtual void Unknown08();  // slots +0x08 and +0x10 are not used here
    virtual void Unknown10();
    // Rejects a null path before asking the location.
    ErrorCode CreateStream(const char* apPath, BSTSmartPointer<Stream>& aspStream, Location*& aprLocation, bool abWritable, LocationTraverser* apTraverser)
    {
        return apPath ? DoCreateStream(apPath, aspStream, aprLocation, abWritable, apTraverser) : kErrorInvalidPath;
    }

    virtual ErrorCode DoCreateStream(const char* apPath, BSTSmartPointer<Stream>& aspStream, Location*& aprLocation, bool abWritable, LocationTraverser* apTraverser);  // +0x18
};

namespace {
// Opens a stream from the first location that has the path.
template <class T>
class TCreateStreamFunctor {
public:
    ErrorCode operator()(Location* apLocation, const char* apPath)
    {
        return apLocation->CreateStream(apPath, rspStream, rpLocation, bWritable, pTraverser);
    }

    T& rspStream;              // +0x00
    Location*& rpLocation;     // +0x08
    LocationTraverser* pTraverser;  // +0x10
    bool bWritable;            // +0x18
};

class GlobalLocations {
public:
    struct Node {
        Node* pNext;
        Location* pLocation;
    };

    template <class F>
    ErrorCode Traverse(const char* apPath, F& arFunctor);

    uint8_t auiData00[0x14];
    BSSpinLock kLock;  // +0x14
    uint32_t uiData1C;
    Node* pHead;       // +0x20
};
}

// src: PC_PDB_2019 0x141b7f0f0
template <>
ErrorCode GlobalLocations::Traverse<TCreateStreamFunctor<BSTSmartPointer<Stream> > >(const char* apPath, TCreateStreamFunctor<BSTSmartPointer<Stream> >& arFunctor)
{
    BSAutoLock<BSSpinLock> kAutoLock(kLock);
    ErrorCode eResult = kErrorNotExist;
    for (Node* pNode = pHead; pNode && eResult != kErrorNone; pNode = pNode->pNext)
        eResult = arFunctor(pNode->pLocation, apPath);
    return eResult;
}
}
}   // namespace ns_BSResource_GlobalLocations_Traverse_Stream

// @f4 0x141b7f4f0  bsresource/BSResource.cpp:237
namespace ns_BSResource_GlobalLocations_Traverse_BSResource_GetInfoFunctor {
struct GetInfoFunctor
{
    uint64_t m_o0;
    uint64_t m_o8;
};

struct Location
{
    virtual ~Location() {}
    virtual void VFunc1() {}
    virtual void VFunc2() {}
    virtual void VFunc3() {}
    virtual void VFunc4() {}
    virtual void VFunc5() {}
    virtual void VFunc6() {}
    virtual uint32_t VFunc7(void*, uint64_t, uint64_t) { return 0; }
};

struct Entry
{
    Entry* m_o0;
    Location* m_o8;
};

struct S_LockGuard
{
    BSSpinLock* target;

    S_LockGuard(BSSpinLock* lock) : target(lock)
    {
        target->Lock(nullptr);
    }

    ~S_LockGuard()
    {
        if (target)
            target->Unlock();
    }
};

struct GlobalLocations
{
    uint64_t m_o0;
    uint64_t m_o8;
    uint32_t m_o10;
    BSSpinLock m_o14;
    uint32_t m_o1c;
    Entry* m_o20;
    uint32_t Traverse(void* apPath, GetInfoFunctor* arFunctor);
};

uint32_t GlobalLocations::Traverse(void* apPath, GetInfoFunctor* arFunctor)
{
    S_LockGuard guard(&m_o14);
    uint32_t result = 1;
    for (Entry* node = m_o20; node && result; node = node->m_o0)
    {
        result = node->m_o8->VFunc7(apPath, arFunctor->m_o0, arFunctor->m_o8);
    }
    return result;
}
}   // namespace ns_BSResource_GlobalLocations_Traverse_BSResource_GetInfoFunctor

// @f4 0x141b7f870  bsresource/BSResource.cpp:237
namespace ns_BSResource_GlobalLocations_Traverse_BSResource_TraversePrefixFunctor {
struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) {
        target->Lock();
    }
    ~LockGuard() {
        if (target) {
            target->Unlock();
        }
    }
    BSSpinLock* target;
};

struct Location {
    virtual void vf0();
    virtual void DoMount();
    virtual void DoUnmount();
    virtual void DoCreateStream();
    virtual void DoCreateAsyncStream();
    virtual uint32_t DoTraversePrefix(void* a, void* b);
};

struct Entry {
    Entry* pNext;
    Location* pLocation;
};

struct GlobalLocations {
    uint8_t unk00[0x14];
    BSSpinLock lock;
    uint8_t unk1c[4];
    Entry* pHead;
    uint32_t Traverse(void* apPath, void** arFunctor);
};

uint32_t GlobalLocations::Traverse(void* apPath, void** arFunctor) {
    LockGuard guard(&lock);
    uint32_t ok = 1;
    for (Entry* n = pHead; n && ok; n = n->pNext) {
        ok = n->pLocation->DoTraversePrefix(apPath, *arFunctor);
    }
    return ok;
}
}   // namespace ns_BSResource_GlobalLocations_Traverse_BSResource_TraversePrefixFunctor

// @f4 0x141b7fa20  bsresource/bsresourceutil.h:156
extern "C" {
extern uint8_t BSResource_LocationTree_vftable[];
extern uint8_t BSResource_RegisterPrefix_Traverser_vftable[];
extern uint8_t BSResource_LocationTraverser_vftable[];
extern uint8_t BSResource_Location_vftable[];
extern void* BSTSingletonSDMBase_pinstanceS_GlobalPaths;
extern void (__cdecl *lambda_b53adc36_operator_call_data)(void*);
void BSResource_RegisterPrefix(const char* prefix, void* a, void* b);
void BSResource_SDirectory2_GetWriter(void* outWriter);
void* BSTSingletonImplicit_BSResource_RemapTable_QInstance();
void BSResource_SDirectory2_HandlePolicy_ReleaseWriter(void* writer);
}

struct PrefixStream {
    void* vftable;
    uint8_t opened;
    uint8_t pad[7];
    void* context;
    void* allocator;

    PrefixStream(void* ctx)
        : vftable(BSResource_LocationTree_vftable), opened(0), context(ctx), allocator(BSTSingletonSDMBase_pinstanceS_GlobalPaths) {}

    ~PrefixStream() {
        vftable = BSResource_Location_vftable;
        if (opened) {
            lambda_b53adc36_operator_call_data(this);
        }
    }

    void Process(const char* prefix, void* visitor) {
        typedef void (*ProcessFn)(PrefixStream*, const char*, void*);
        ProcessFn* vt = reinterpret_cast<ProcessFn*>(vftable);
        vt[5](this, prefix, visitor);
    }
};

struct DirectoryVisitor {
    void* vftable;
    void* writer;
    void* target;
    void* remapTable;

    DirectoryVisitor(void* targetPtr) : vftable(BSResource_RegisterPrefix_Traverser_vftable) {
        BSResource_SDirectory2_GetWriter(&writer);
        target = targetPtr;
        remapTable = BSTSingletonImplicit_BSResource_RemapTable_QInstance();
    }

    ~DirectoryVisitor() {
        vftable = BSResource_RegisterPrefix_Traverser_vftable;
        BSResource_SDirectory2_HandlePolicy_ReleaseWriter(writer);
        vftable = BSResource_LocationTraverser_vftable;
    }
};

struct RegisterPrefixCtx {
    void* target;
    void* streamArg;
};

static __forceinline void ProcessFinalPrefix(const char* prefix, RegisterPrefixCtx* ctx) {
    void* target = ctx->target;
    PrefixStream stream(ctx->streamArg);
    DirectoryVisitor visitor(target);
    stream.Process(prefix, &visitor);
}

// Parses a comma-separated resource prefix list, registering intermediate prefixes and processing the final prefix.
// src: PC_PDB_2019 0x141b7fa20
void RegisterResourcePrefixes(const char* str, RegisterPrefixCtx* ctx) {
    char buf[260];
    char* out = nullptr;
    int ch = 0;
    int state = 0;
    while (state != 2) {
        switch (state) {
        case 0:
            ch = *str++;
            if (ch == 0) {
                state = 2;
            } else if (ch != '\t' && ch != ' ') {
                state = 1;
                out = buf;
            }
            break;
        case 1:
            switch (ch) {
            case 0:
                *out = 0;
                ProcessFinalPrefix(buf, ctx);
                state = 2;
                break;
            case ',':
                *out = 0;
                BSResource_RegisterPrefix(buf, ctx->target, ctx->streamArg);
                state = 0;
                break;
            default:
                *out++ = static_cast<char>(ch);
                ch = *str++;
                break;
            }
            break;
        }
    }
}

// @f4 0x141b7fb70  bsresource/bsresourceutil.h:156
namespace ns_BSResource_TraverseNameTextList_lambda_b53adc36 {
// src: PC_PDB_2019 0x140003110: the engine's global release over its memory manager.
inline void operator delete(void* apPtr)
{
    MemoryManager::Instance().Deallocate(apPtr, false);
}

// src: PDB 1.10.155 (function name, parameter and locals)
// src: PDB 1.10.155 (class, struct, member, method, parameter and enumeration names, bases, layouts, virtual slots
// and template arguments of the stand-in types; template parameter names (T0, I0, ...) are ours; bytes with no
// member names are gaps named by their offset)

template <class T0, template <class> class T1> class BSTSmartPointer;
template <class T0> struct BSTSmartPointerIntrusiveRefCount;

namespace BSResource
{
    enum ErrorCode;
    class Location;
    class LocationTraverser;
    struct Info;
    class Stream;
    class AsyncStream;
    class ArchiveFoundStreamCB;

    namespace Archive2
    {
        // src: PC_PDB_2019 0x141b6f6c0
        void Register(const char* apNameText, Location* apStart, ArchiveFoundStreamCB* apCB);
    }
}

// a .data pointer with no name in the shared map: a Location* the game's LocationTree construction reads (src: PDB 1.10.155)
extern BSResource::Location* BSTSingletonSDMBase_pinstanceS_GlobalPaths;

namespace BSResource
{
    // src: PDB 1.10.155 (the destructor, the constructors, virtual slots 1 to 11 (overload groups in descending slot order), methods operator= and Unmount, static members, the size, 0x10, the member bMounted at its offset)
    class Location
    {
    public:
        Location(const BSResource::Location&);
        Location() : bMounted(false) {}
        void Unmount()
        {
            if (bMounted)
                DoUnmount();
        }
        BSResource::Location& operator=(const BSResource::Location&);

        virtual ~Location();
        virtual BSResource::ErrorCode DoMount();
        virtual void DoUnmount();
        virtual BSResource::ErrorCode DoCreateStream(const char*, BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount>&, BSResource::Location*&, bool, BSResource::LocationTraverser*) = 0;
        virtual BSResource::ErrorCode DoCreateAsyncStream(const char*, BSTSmartPointer<BSResource::AsyncStream, BSTSmartPointerIntrusiveRefCount>&, BSResource::Location*&, bool, BSResource::LocationTraverser*);
        virtual BSResource::ErrorCode DoTraversePrefix(const char*, BSResource::LocationTraverser&) = 0;
        virtual BSResource::ErrorCode DoGetInfo(const char*, BSResource::Info&, BSResource::LocationTraverser*);
        virtual BSResource::ErrorCode DoGetInfo(const char*, BSResource::Info&, BSResource::Location*&);
        virtual BSResource::ErrorCode DoDelete(const char*);
        virtual const char* DoGetName() const;
        virtual unsigned int DoQBufferHint() const;
        virtual unsigned int DoGetMinimumAsyncPacketSize() const;

        static const unsigned int uiDefaultBufferHint;

        bool bMounted;
        uint8_t unknown009[0x7];
    };

    namespace
    {
        // src: PDB 1.10.155 (base, the constructor with its parameters apLhs and apRhs, the destructor, members at their offsets, the size, 0x20; virtual slots 0 to 11)
        struct LocationTree : public BSResource::Location
        {
            LocationTree(BSResource::Location* apLhs, BSResource::Location* apRhs) : pLhs(apLhs), pRhs(apRhs) {}
            virtual ~LocationTree() {}

            virtual BSResource::ErrorCode DoCreateStream(const char*, BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount>&, BSResource::Location*&, bool, BSResource::LocationTraverser*);
            virtual BSResource::ErrorCode DoCreateAsyncStream(const char*, BSTSmartPointer<BSResource::AsyncStream, BSTSmartPointerIntrusiveRefCount>&, BSResource::Location*&, bool, BSResource::LocationTraverser*);
            virtual BSResource::ErrorCode DoTraversePrefix(const char*, BSResource::LocationTraverser&);
            virtual BSResource::ErrorCode DoGetInfo(const char*, BSResource::Info&, BSResource::LocationTraverser*);
            virtual BSResource::ErrorCode DoGetInfo(const char*, BSResource::Info&, BSResource::Location*&);
            virtual BSResource::ErrorCode DoDelete(const char*);

            BSResource::Location* pLhs;
            BSResource::Location* pRhs;
        };
    }

    // src: PDB 1.10.155
    // @f4-second-body 0x140195650
    Location::~Location()
    {
        Unmount();
    }

    // The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
    // The function is BSResource::RegisterArchive2List.
    // src: PDB 1.10.155 (the lambda type and its captures)
    class lambda_b53adc3627b1b03517965ef1a2189f62
    {
    public:
        void operator()(const char* apPath) const
        {
            LocationTree locs(apOptionalStart, BSTSingletonSDMBase_pinstanceS_GlobalPaths);
            Archive2::Register(apPath, &locs, apCB);
        }

        BSResource::Location* apOptionalStart;
        BSResource::ArchiveFoundStreamCB* apCB;
    };
}

// BSResource::TraverseNameTextList<lambda_b53adc3627b1b03517965ef1a2189f62> (src: PDB 1.10.155): a function-template instance over a lambda type, written under its address placeholder.
void BSResource_TraverseNameTextList_lambda_b53adc36(const char* apNameTextList, const BSResource::lambda_b53adc3627b1b03517965ef1a2189f62& arFunctor)
{
    char name[260];
    char* pNamePtr = 0;
    int cCurrent = 0;
    const char* pPtr = apNameTextList;
    enum
    {
        EATWHITE = 0,
        PARSENAME = 1,
        DONE = 2
    } eState = EATWHITE;

    while (eState != DONE)
    {
        switch (eState)
        {
        case PARSENAME:
            if (cCurrent && cCurrent != ',')
            {
                *pNamePtr++ = (char)cCurrent;
                cCurrent = *pPtr++;
                break;
            }
            if (!cCurrent)
            {
                *pNamePtr = '\0';
                arFunctor(name);
                eState = DONE;
                break;
            }
            *pNamePtr = '\0';
            arFunctor(name);
            eState = EATWHITE;
            break;
        case EATWHITE:
            cCurrent = *pPtr++;
            if (!cCurrent)
            {
                eState = DONE;
                break;
            }
            if (cCurrent == '\t' || cCurrent == ' ')
                break;
            eState = PARSENAME;
            pNamePtr = name;
            break;
        case DONE:
            break;
        }
    }
}
}   // namespace ns_BSResource_TraverseNameTextList_lambda_b53adc36

// @f4 0x141b7fcc0  bsresource/bsresourceutil.h:156
namespace ns_BSResource_TraverseNameTextList_lambda_b84b2d7c {
// src: PC_PDB_2019 0x140003110: the engine's global release over its memory manager.
inline void operator delete(void* apPtr)
{
    MemoryManager::Instance().Deallocate(apPtr, false);
}

// src: PDB 1.10.155 (function name, parameter and locals)
// src: PDB 1.10.155 (class, struct, member, method, parameter and enumeration names, bases, layouts, virtual slots
// and template arguments of the stand-in types; template parameter names (T0, I0, ...) are ours; bytes with no
// member names are gaps named by their offset)

template <class T0, template <class> class T1> class BSTSmartPointer;
template <class T0> struct BSTSmartPointerIntrusiveRefCount;

namespace BSResource
{
    enum ErrorCode;
    class Location;
    class LocationTraverser;
    struct Info;
    class Stream;
    class AsyncStream;
    class ArchiveFoundStreamCB;

    namespace Archive2
    {
        // src: PC_PDB_2019 0x141b6f6c0
        void Register(const char* apNameText, Location* apStart, ArchiveFoundStreamCB* apCB);
    }
}

// a .data pointer with no name in the shared map: a Location* the game's LocationTree construction reads (src: PDB 1.10.155)
extern BSResource::Location* BSTSingletonSDMBase_pinstanceS_GlobalPaths;

namespace BSResource
{
    // src: PDB 1.10.155 (the destructor, the constructors, virtual slots 1 to 11 (overload groups in descending slot order), methods operator= and Unmount, static members, the size, 0x10, the member bMounted at its offset)
    class Location
    {
    public:
        Location(const BSResource::Location&);
        Location() : bMounted(false) {}
        void Unmount()
        {
            if (bMounted)
                DoUnmount();
        }
        BSResource::Location& operator=(const BSResource::Location&);

        virtual ~Location();
        virtual BSResource::ErrorCode DoMount();
        virtual void DoUnmount();
        virtual BSResource::ErrorCode DoCreateStream(const char*, BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount>&, BSResource::Location*&, bool, BSResource::LocationTraverser*) = 0;
        virtual BSResource::ErrorCode DoCreateAsyncStream(const char*, BSTSmartPointer<BSResource::AsyncStream, BSTSmartPointerIntrusiveRefCount>&, BSResource::Location*&, bool, BSResource::LocationTraverser*);
        virtual BSResource::ErrorCode DoTraversePrefix(const char*, BSResource::LocationTraverser&) = 0;
        virtual BSResource::ErrorCode DoGetInfo(const char*, BSResource::Info&, BSResource::LocationTraverser*);
        virtual BSResource::ErrorCode DoGetInfo(const char*, BSResource::Info&, BSResource::Location*&);
        virtual BSResource::ErrorCode DoDelete(const char*);
        virtual const char* DoGetName() const;
        virtual unsigned int DoQBufferHint() const;
        virtual unsigned int DoGetMinimumAsyncPacketSize() const;

        static const unsigned int uiDefaultBufferHint;

        bool bMounted;
        uint8_t unknown009[0x7];
    };

    namespace
    {
        // src: PDB 1.10.155 (base, the constructor with its parameters apLhs and apRhs, the destructor, members at their offsets, the size, 0x20; virtual slots 0 to 11)
        struct LocationTree : public BSResource::Location
        {
            LocationTree(BSResource::Location* apLhs, BSResource::Location* apRhs) : pLhs(apLhs), pRhs(apRhs) {}
            virtual ~LocationTree() {}

            virtual BSResource::ErrorCode DoCreateStream(const char*, BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount>&, BSResource::Location*&, bool, BSResource::LocationTraverser*);
            virtual BSResource::ErrorCode DoCreateAsyncStream(const char*, BSTSmartPointer<BSResource::AsyncStream, BSTSmartPointerIntrusiveRefCount>&, BSResource::Location*&, bool, BSResource::LocationTraverser*);
            virtual BSResource::ErrorCode DoTraversePrefix(const char*, BSResource::LocationTraverser&);
            virtual BSResource::ErrorCode DoGetInfo(const char*, BSResource::Info&, BSResource::LocationTraverser*);
            virtual BSResource::ErrorCode DoGetInfo(const char*, BSResource::Info&, BSResource::Location*&);
            virtual BSResource::ErrorCode DoDelete(const char*);

            BSResource::Location* pLhs;
            BSResource::Location* pRhs;
        };
    }

    // src: PDB 1.10.155
    // @f4-second-body 0x140195650
    Location::~Location()
    {
        Unmount();
    }

    // The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
    // It registers each non-empty archive name over a tree of the optional start location and the default one.
    // src: PDB 1.10.155 (the lambda type and its captures)
    class lambda_b84b2d7c5718d0dd3dbbd6fa14dd7d62
    {
    public:
        void operator()(const char* apPath) const
        {
            // Q14: local aggregate copy keeps load schedule before terminator
            lambda_b84b2d7c5718d0dd3dbbd6fa14dd7d62 a = { apOptionalStart, apCB };
            if (*apPath)
            {
                LocationTree locs(a.apOptionalStart, BSTSingletonSDMBase_pinstanceS_GlobalPaths);
                Archive2::Register(apPath, &locs, a.apCB);
            }
        }

        BSResource::Location* apOptionalStart;
        BSResource::ArchiveFoundStreamCB* apCB;
    };
}

namespace BSResource
{
    template <class Fn>
    void TraverseNameTextList(const char* apNameTextList, const Fn& arFunctor);
}

// src: PC_PDB_2019 0x141b7fcc0
template <>
void BSResource::TraverseNameTextList<BSResource::lambda_b84b2d7c5718d0dd3dbbd6fa14dd7d62>(const char* apNameTextList, const BSResource::lambda_b84b2d7c5718d0dd3dbbd6fa14dd7d62& arFunctor)
{
    char name[260];
    char* pNamePtr = 0;
    int cCurrent = 0;
    const char* pPtr = apNameTextList;
    enum State { EATWHITE = 0, PARSENAME = 1, DONE = 2 };
    State eState = EATWHITE;

    while (eState != DONE)
    {
        switch (eState)
        {
        case PARSENAME:
            if (cCurrent && cCurrent != ',')
            {
                *pNamePtr++ = (char)cCurrent;
                cCurrent = *pPtr++;
                break;
            }
            if (!cCurrent)
            {
                *pNamePtr = '\0';
                arFunctor(name);
                eState = DONE;
                break;
            }
            *pNamePtr = '\0';
            arFunctor(name);
            eState = EATWHITE;
            break;
        case EATWHITE:
            cCurrent = *pPtr++;
            if (!cCurrent)
            {
                eState = DONE;
                break;
            }
            if (cCurrent == '\t' || cCurrent == ' ')
                break;
            eState = PARSENAME;
            pNamePtr = name;
            break;
        case DONE:
            break;
        }
    }
}
}   // namespace ns_BSResource_TraverseNameTextList_lambda_b84b2d7c

// @f4 0x141b80980  bsresource/BSResource.cpp:984
namespace ns_BSResource_DevNull_dtor {
// src: PC_PDB_2019 0x141b80980
// BSResource::`anonymous namespace'::DevNull::~DevNull() (BSResource/BSResource.cpp): releases the two null streams,
// clears the singleton instance and unmounts the base location.

extern void* BSTSingletonSDMBase_pinstanceS_DevNull;   // DevNull's singleton instance pointer (src: PC_PDB_2019 data name)
extern const void* const BSResource_DevNull_vftable[];   // DevNull's vtable (anonymous-namespace name, not reproducible)

namespace BSResource
{
    struct Info;

    // src: PC_PDB_2019 (BSResource::StreamBase)
    class StreamBase
    {
    public:
        virtual ~StreamBase() throw();

        uint32_t DecRef()
        {
            uint32_t uiFlags = uiStreamFlags;
            uint32_t uiOld;
            uint32_t uiNew;
            do {
                uiOld = uiFlags;
                uiNew = uiOld - 0x1000;
                uiFlags = _InterlockedCompareExchange((long*)&uiStreamFlags, uiNew, uiOld);
            } while (uiFlags != uiOld);
            return uiNew & 0xFFFFF000;
        }

        uint32_t uiTotalSize;     // +08
        uint32_t uiStreamFlags;   // +0C
    };

    // src: PC_PDB_2019 (BSTSmartPointer<T>)
    template <class T>
    class BSTSmartPointer
    {
    public:
        ~BSTSmartPointer()
        {
            T* pObj = pObject;
            if (pObj && pObj->DecRef() == 0) {
                delete pObj;
            }
        }

        T* pObject;
    };

    // src: PC_PDB_2019 (BSResource::Location)
    class Location
    {
    public:
        virtual ~Location()
        {
            if (bMounted)
                Unmount();
        }
        void Unmount() { DoUnmount(); }
        virtual int DoMount();
        virtual void DoUnmount() throw();

        bool bMounted;  // 08
    };

    namespace
    {
        // src: PC_PDB_2019 (BSTSingletonSDM traits and static buffer policies, empty)
        struct DevNullTraits
        {
        };

        struct DevNullBuffer
        {
        };

        // src: PC_PDB_2019 (BSTSingletonSDM<DevNull>, reduced to the instance it clears)
        struct DevNullSingleton : public DevNullTraits, public DevNullBuffer
        {
            ~DevNullSingleton() { BSTSingletonSDMBase_pinstanceS_DevNull = 0; }
        };

        // src: PC_PDB_2019 (BSResource::`anonymous namespace'::DevNull)
        class __declspec(novtable) DevNull : public Location, public DevNullSingleton
        {
        public:
            virtual ~DevNull();

            BSTSmartPointer<StreamBase> spStream;        // 18
            BSTSmartPointer<StreamBase> spAsyncStream;   // 20
        };

        DevNull::~DevNull()
        {
            *reinterpret_cast<const void* const**>(this) = BSResource_DevNull_vftable;
        }
    }
}
}   // namespace ns_BSResource_DevNull_dtor

// @f4 0x141b81950  bsresource/BSResource.cpp:404
namespace ns_BSResource_GlobalLocations_DoDelete {
struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) {
        target->Lock();
    }
    ~LockGuard() {
        if (target) {
            target->Unlock();
        }
    }
    BSSpinLock* target;
};

struct Location {
    virtual void vf0();
    virtual void vf8();
    virtual void vf10();
    virtual void vf18();
    virtual void vf20();
    virtual void vf28();
    virtual void vf30();
    virtual void vf38();
    virtual uint32_t vf40(void* a);
};

struct Entry {
    Entry* pNext;
    Location* elem;
};

struct GlobalLocations {
    uint8_t unk00[0x14];
    BSSpinLock lock;
    uint8_t unk1c[4];
    Entry* head;
    uint32_t DoDelete(void* apPath);
};

uint32_t GlobalLocations::DoDelete(void* apPath) {
    LockGuard guard(&lock);
    uint32_t ok = 1;
    for (Entry* n = head; n && ok; n = n->pNext) {
        ok = n->elem->vf40(apPath);
    }
    return ok;
}
}   // namespace ns_BSResource_GlobalLocations_DoDelete

// @f4 0x141b81ae0  bsresource/BSResource.cpp:374
namespace ns_BSResource_GlobalLocations_DoGetInfo_Location {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseCount);

inline void UnlockSpinLock(BSSpinLock* lock) {
    uint32_t count = lock->lockCount;
    uint32_t newCount = count - 1;
    if (newCount == 0) {
        lock->owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lock->lockCount, newCount, count);
    } else {
        _InterlockedDecrement((long*)&lock->lockCount);
    }
}


struct LockGuard {
    __forceinline explicit LockGuard(BSSpinLock* lock) : lock(lock) {
        BSSpinLock_Lock(lock, 0);
    }
    __forceinline ~LockGuard() {
        if (lock) {
            UnlockSpinLock(lock);
        }
    }

    BSSpinLock* lock;
};

class Location {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual uint32_t ProcessEvent(void* event, void* source, void* extra);
};

struct Entry {
    Entry* pNext;
    Location* sink;
};

struct GlobalLocations {
    uint32_t BSResource_GlobalLocations_DoGetInfo_Location(void* event, void* source, void* extra);

    uint8_t unk00[0x14];
    BSSpinLock lock;
    uint32_t unk1c;
    Entry* sinks;
};

// Dispatches the event to every sink until one stops it.
uint32_t GlobalLocations::BSResource_GlobalLocations_DoGetInfo_Location(void* apPath, void* arResult, void* arpLocation) {
    LockGuard guard(&lock);
    uint32_t result = 1;
    for (Entry* node = sinks; node && result; node = node->pNext) {
        result = node->sink->ProcessEvent(apPath, arResult, arpLocation);
    }
    return result;
}
}   // namespace ns_BSResource_GlobalLocations_DoGetInfo_Location

// @f4 0x141b81b90  bsresource/BSResource.cpp:360
namespace ns_BSResource_GlobalLocations_DoGetInfo_LocationTraverser {
struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) {
        target->Lock();
    }
    ~LockGuard() {
        if (target) {
            target->Unlock();
        }
    }
    BSSpinLock* target;
};

struct Location {
    virtual void vf0();
    virtual void vf8();
    virtual void vf10();
    virtual void vf18();
    virtual void vf20();
    virtual void vf28();
    virtual void vf30();
    virtual uint32_t vf38(void* a, void* b, void* c);
};

struct Entry {
    Entry* pNext;
    Location* pLocation;
};

struct GlobalLocations {
    uint8_t unk00[0x14];
    BSSpinLock lock;
    uint8_t unk1c[4];
    Entry* head;
    uint32_t DoGetInfo(void* apPath, void* arResult, void* apTraverser);
};

uint32_t GlobalLocations::DoGetInfo(void* apPath, void* arResult, void* apTraverser) {
    LockGuard guard(&lock);
    uint32_t ok = 1;
    for (Entry* n = head; n && ok; n = n->pNext) {
        ok = n->pLocation->vf38(apPath, arResult, apTraverser);
    }
    return ok;
}
}   // namespace ns_BSResource_GlobalLocations_DoGetInfo_LocationTraverser

// @f4 0x141b81d70  bsresource/BSResource.cpp:272
namespace ns_BSResource_GlobalLocations_DoMount {
// src: PC_PDB_2019 0x141b81d70

// A location that is mounted on demand: Mount() (virtual slot 1) returns non-zero while it cannot be mounted yet.
struct Location
{
	virtual void vf00();
	virtual int Mount();
	bool mounted;  // 08
};

struct LocationNode
{
	LocationNode* next;    // 00
	Location* item;    // 08
};

// The global locations set: pending nodes under a spin lock; nodes that fail to mount move to a second list.
struct GlobalLocations
{
	virtual void vf00();
	virtual int BSResource_GlobalLocations_DoMount();
	unsigned __int64 unk08;
	unsigned int unk10;
	BSSpinLock lock;                      // 14
	unsigned int unk1c;
	LocationNode* pending;      // 20
	unsigned __int64 unk28;
	LocationNode* retry;        // 30
};

int GlobalLocations::BSResource_GlobalLocations_DoMount()
{
	LocationNode** link = &pending;
	int result = 3;
	BSAutoLock<BSSpinLock> guard(lock);
	for (LocationNode* node = pending; node; node = *link) {
		Location* item = node->item;
		if (!item->mounted) {
			if (item->Mount() == 0) {
				item->mounted = true;
			} else {
				*link = node->next;
				node->next = retry;
				retry = node;
				continue;
			}
		}
		link = &node->next;
	}
	if (pending)
		result = 0;
	return result;
}
}   // namespace ns_BSResource_GlobalLocations_DoMount

// @f4 0x141b81e90  bsresource/BSResource.cpp:385
namespace ns_BSResource_GlobalLocations_DoTraversePrefix {
struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) {
        target->Lock();
    }
    ~LockGuard() {
        if (target) {
            target->Unlock();
        }
    }
    BSSpinLock* target;
};

struct Location {
    virtual void vf0();
    virtual void vf8();
    virtual void vf10();
    virtual void vf18();
    virtual void vf20();
    virtual uint32_t vf28(void* a, void* b);
};

struct Entry {
    Entry* next;
    Location* elem;
};

struct GlobalLocations {
    uint8_t unk00[0x14];
    BSSpinLock lock;
    uint8_t unk1c[4];
    Entry* pHead;
    uint32_t DoTraversePrefix(void* apPrefix, void* arTraverser);
};

uint32_t GlobalLocations::DoTraversePrefix(void* apPrefix, void* arTraverser) {
    LockGuard guard(&lock);
    uint32_t ok = 1;
    for (Entry* n = pHead; n && ok; n = n->next) {
        ok = n->elem->vf28(apPrefix, arTraverser);
    }
    return ok;
}
}   // namespace ns_BSResource_GlobalLocations_DoTraversePrefix

// @f4 0x141b81fc0  bsresource/BSResource.cpp:391
namespace ns_BSResource_GlobalLocations_DoUnmount {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name) throw();     // BSSpinLock::Lock

struct BSAutoLock
{
    explicit BSAutoLock(BSSpinLock* lock) throw() : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoLock() throw()
    {
        if (lock)
        {
            uint32_t expected = lock->lockCount;
            uint32_t count = expected - 1;
            if (count == 0)
            {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, count, expected);
            }
            else
            {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

class Location
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Update();
    char state;
};

struct LocationEntry
{
    LocationEntry* next;
    Location* location;
};

class GlobalLocations
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void BSResource_GlobalLocations_DoUnmount();

    char pad[0x14 - 8];
    BSSpinLock lock;
    LocationEntry* head;
};

void GlobalLocations::BSResource_GlobalLocations_DoUnmount()
{
    BSAutoLock guard(&lock);
    for (LocationEntry* e = head; e; e = e->next)
    {
        Location* loc = e->location;
        if (loc->state)
            loc->Update();
    }
}
}   // namespace ns_BSResource_GlobalLocations_DoUnmount

// @f4 0x141b82040  bsresource/BSResource.cpp:491
namespace ns_BSResource_GlobalLocations_FlushPendingMounts {
struct Entry {
    Entry* m_o00;
    void* m_o08;
    uint32_t m_o10;
};

struct GlobalLocations {
    uint64_t m_o00;
    uint64_t m_o08;
    uint32_t m_o10;
    BSSpinLock m_o14;
    uint32_t m_o1c;
    uint64_t m_o20;
    Entry* m_o28;
    Entry* m_o30;
    void FlushPendingMounts();
};

struct LockGuard {
    BSSpinLock* m_target;
    LockGuard(BSSpinLock* target) : m_target(target) {
        m_target->Lock(nullptr);
    }
    ~LockGuard() {
        if (m_target) {
            m_target->Unlock();
        }
    }
};

extern void BSResource_GlobalLocations_Insert(GlobalLocations* a1, void* a2, uint32_t a3);

void GlobalLocations::FlushPendingMounts() {
    if (!m_o28) {
        return;
    }
    LockGuard guard(&m_o14);
    Entry* node = m_o28;
    m_o28 = nullptr;
    while (node) {
        Entry* next = node->m_o00;
        node->m_o00 = m_o30;
        m_o30 = node;
        BSResource_GlobalLocations_Insert(this, node->m_o08, node->m_o10);
        node = next;
    }
}
}   // namespace ns_BSResource_GlobalLocations_FlushPendingMounts

// @f4 0x141b826c0  bsresource/BSResource.cpp:412
namespace ns_BSResource_GlobalLocations_Insert {
struct Location {
    virtual void V0();
    virtual int32_t V8();
    uint8_t m08;
};

struct Entry {
    Entry() : next(0), val(0), prio((uint32_t)-1) {}
    Entry* next;
    Location* val;
    uint32_t prio;
};

struct GlobalLocations {
    uint64_t m00[2];
    uint32_t m10;
    BSSpinLock lock;
    uint32_t m1C;
    Entry* head;
    Entry* tail;
    Entry* freeList;
    void Insert(Location* val, uint32_t prio);
};

extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer;
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" Entry* MemoryManager_Allocate(void* a, uint32_t sz, uint32_t align, uint32_t f);

void GlobalLocations::Insert(Location* apLocation, uint32_t auiPriority) {
    BSAutoLock<BSSpinLock> g(lock);
    Entry** prev = &head;
    Entry* found = 0;
    Entry* cur = head;
    while (cur && cur->prio < auiPriority) {
        if (cur->val == apLocation) {
            found = cur;
            *prev = cur->next;
        } else {
            prev = &cur->next;
        }
        cur = *prev;
    }
    Entry** insertPos = prev;
    if (!found) {
        while (!found) {
            cur = *prev;
            if (!cur) {
                break;
            }
            if (cur->val == apLocation) {
                found = cur;
                *prev = cur->next;
            } else {
                prev = &cur->next;
            }
        }
        if (!found) {
            found = freeList;
            if (found) {
                freeList = found->next;
            } else {
                if (MemoryManager_Instance_uiinitFence != 2) {
                    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                }
                Entry* mem = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x18, 0, 0);
                found = mem ? new (mem) Entry() : 0;
            }
            if (!found) {
                return;
            }
        }
    }
    if (!apLocation->m08) {
        if (!apLocation->V8()) {
            apLocation->m08 = 1;
        } else {
            insertPos = &tail;
        }
    }
    found->val = apLocation;
    found->prio = auiPriority;
    found->next = *insertPos;
    *insertPos = found;
}
}   // namespace ns_BSResource_GlobalLocations_Insert

// @f4 0x141b83860  bsresource/BSResource.cpp:532
namespace ns_BSResource_GlobalLocations_Unregister {
namespace BSResource
{
// src: PC_PDB_2019 (BSResource::Location, 0x10 bytes: vtable, bMounted); slots 1 and 2 named from the GlobalLocations
// vtable 0x142e13858 (DoMount 0x141b81d70, DoUnmount 0x141b81fc0)
class Location
{
public:
    virtual ~Location();
    virtual int DoMount();      // slot 1 (+0x08)
    virtual void DoUnmount();   // slot 2 (+0x10)

    bool bMounted;              // 0x08
};

namespace
{
// src: PC_PDB_2019 (GlobalLocations; the list node type is GlobalLocations::Entry, from ClearList 0x141b81540);
// only the members used here are named
class GlobalLocations : public Location
{
public:
    // src: reasoned layout (a registered location and the next entry)
    struct Entry
    {
        Entry* pNext;           // 0x00
        Location* pLocation;    // 0x08
    };

    void Unregister(Location* apLocation);

    unsigned char pad_0010[0x4];
    BSSpinLock kLock;           // 0x14
    unsigned char pad_001c[0x4];
    Entry* pEntries;            // 0x20 (reasoned name: the registered list)
    Entry* pPending;            // 0x28 (reasoned name)
    Entry* pFreeEntries;        // 0x30 (reasoned name: removed entries are kept for reuse)
};

// Removes a location from the registered list, keeps its entry on the free list and unmounts it when it is mounted.
// src: PC_PDB_2019 0x141b83860
void GlobalLocations::Unregister(Location* apLocation)
{
    BSAutoLock<BSSpinLock> kAutoLock(kLock);
    // Q14: the done flag is tested first in the loop condition (keeps the game's top-tested walk)
    bool bDone = false;
    Entry** ppLink = &pEntries;
    while (!bDone && *ppLink)
    {
        Entry* pEntry = *ppLink;
        if (pEntry->pLocation == apLocation)
        {
            *ppLink = pEntry->pNext;
            pEntry->pNext = pFreeEntries;
            pFreeEntries = pEntry;
            if (pEntry->pLocation->bMounted)
                pEntry->pLocation->DoUnmount();
            bDone = true;
        }
        else
        {
            ppLink = &pEntry->pNext;
        }
    }
}
}
}
}   // namespace ns_BSResource_GlobalLocations_Unregister
