// Functions of bsmenu/BSScaleformFileOpener in the original source (src: PDB 1.10.155).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSFixedString.h"
#include <intrin.h>
#include <new>
#include <utility>
#include "Setting.h"
#include "shared/BSIntToType.h"
#include "NiPointer.h"

// @f4 0x142114720  bsmenu/BSScaleformFileOpener.cpp:168
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
namespace ns_BSScaleformFileOpener_OpenFileEx {
#define BSFIXEDSTRING_SPECIAL_MEMBERS

extern __declspec(thread) unsigned etMemContextS;
struct ScopedMemoryContext {
    unsigned saved;
    ScopedMemoryContext(unsigned context) : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext() { etMemContextS = saved; }
};

namespace BSResource {
struct ID {
    unsigned uiFile, uiExt, uiDir;
    explicit ID(const char*);
};
class Stream;
} // namespace BSResource
template <class T> struct BSTSmartPointerIntrusiveRefCount;
template <class T, template <class> class Policy> class BSTSmartPointer;
namespace BSResource {
typedef BSTSmartPointer<Stream, BSTSmartPointerIntrusiveRefCount> StreamHandle;
class Stream {
  public:
    // Only destruction and the stream name are dispatched here.
    struct Dispatch {
        void (*destroy)(Stream*, unsigned);
        void* operations[14];
        bool (*DoGetName)(const Stream*, BSFixedString&);
    }* vtable;
    bool DoGetName(BSFixedString& name) const { return vtable->DoGetName(this, name); }
    unsigned uiTotalSize;
    volatile long uiFlags;
};
} // namespace BSResource
template <> class BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> {
  public:
    typedef BSResource::Stream Stream;
    Stream* pPtr;
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer() {
        Stream* stream = pPtr;
        if (stream) {
            long previous, next, observed = stream->uiFlags;
            do {
                previous = observed;
                next = previous - 0x1000;
                observed = _InterlockedCompareExchange(&stream->uiFlags, next, previous);
            } while (observed != previous);
            if (!(next & 0xfffff000))
                stream->vtable->destroy(stream, 1);
        }
    }
};
namespace BSResource {
class Location;
enum ErrorCode { Success, NotFound };
struct EntryBase {
    ID NameID;
    unsigned Ctrl;
    Stream* pStream;
};
class EntryDBBaseUtil {
  public:
    enum RequestAction { None, Create };
    ErrorCode DemandEntryAction(const char*, EntryBase*, StreamHandle&, RequestAction&, bool) const;
    static void PostDemandEntryAction(EntryBase*);
    static bool ReleaseEntryAction(EntryBase*);
    Location* pRootLocation;
    unsigned ResourcePriorityBase;
    bool bAllowDeadLoadSkipping;
};
ErrorCode RescanFor(const char*, Location*, bool);
} // namespace BSResource

namespace ScaleformFile {
struct FileData {
    int size;
    BSFixedString name;
    unsigned char bytes[1];
    unsigned char* GetData() { return size ? bytes : 0; }
};
struct FileEntry : BSResource::EntryBase {
    FileEntry* next;
    FileData* Data;
};
struct EntryQueue {
    uint64_t lock;
    FileEntry* head;
    FileEntry** tail;
};
} // namespace ScaleformFile
using ScaleformFile::FileEntry;
// The cache passes a file entry by reference to its default callback.
extern void BSResource_REntryCache_NoOpFunctor_ScaleformFile(const FileEntry&);
// The cache and queue operate on the file specialization of the resource entry.
extern FileEntry* BSResource_REntryCache_Acquire_ScaleformFile_FileData(void*, const BSResource::ID&, void (&)(const FileEntry&));
extern void BSResource_EntryQueue_Push_ScaleformFile(ScaleformFile::EntryQueue*, FileEntry*);
// The factory receives the name argument at the address of its fixed string.
extern void ScaleformFile_DBTraits_Create(BSResource::StreamHandle&, const char*, const BSFixedString&,
                          ScaleformFile::FileData*&);

struct FileHandle;
struct FileDatabaseBase : BSResource::EntryDBBaseUtil {
    char streamingState[0x70];
    char cache[0x800];
    // This path always searches with a null name and resolves it from the stream.
    BSResource::ErrorCode DemandEntry(FileEntry*, FileHandle&, const BSFixedString&);
    // The lookup supplies the file ID and the only argument is its fixed string.
    BSResource::ErrorCode Demand(FileHandle&, const BSResource::ID&, const BSFixedString&);
};
struct FileDB {
    char header[0x100];
    FileDatabaseBase base;
    struct ReleaseQueueSet {
        ScaleformFile::EntryQueue Buckets[2];
        volatile unsigned uiStep;
        void Push(FileEntry* entry, unsigned delay) {
            delay += uiStep;
            delay &= 1;
            BSResource_EntryQueue_Push_ScaleformFile(&Buckets[delay], entry);
        }
    } ReleaseQueueData;
};
extern FileDB* BSTSingletonSDMBase_pinstanceS_ScaleformFile;

struct FileHandle {
    FileEntry* entry;
    FileHandle() : entry(0) {}
    FileHandle(FileHandle&& other) {
        entry = 0;
        std::swap(other.entry, entry);
    }
    __forceinline FileHandle& operator=(FileEntry* requested) {
        if (requested != entry) {
            FileEntry* old = entry;
            entry = requested;
            if (old) {
                FileDB* db = BSTSingletonSDMBase_pinstanceS_ScaleformFile;
                if (BSResource::EntryDBBaseUtil::ReleaseEntryAction(old))
                    db->ReleaseQueueData.Push(old, 1);
            }
        }
        return *this;
    }
    ~FileHandle() {
        if (entry) {
            FileDB* db = BSTSingletonSDMBase_pinstanceS_ScaleformFile;
            if (BSResource::EntryDBBaseUtil::ReleaseEntryAction(entry))
                db->ReleaseQueueData.Push(entry, 1);
        }
    }
};


// This factory overload writes the payload without a separate user flags word.
static __forceinline void CallFactoryCreate(BSResource::StreamHandle& stream, const char* path,
                                            const BSFixedString& args, FileEntry* entry, BSIntToType<0>) {
    ScaleformFile_DBTraits_Create(stream, path, args, entry->Data);
}

__forceinline BSResource::ErrorCode FileDatabaseBase::DemandEntry(FileEntry* entry, FileHandle& handle,
                                                                  const BSFixedString& args) {
    if (handle.entry == entry)
        handle = 0;
    BSResource::StreamHandle stream;
    BSResource::EntryDBBaseUtil::RequestAction action = BSResource::EntryDBBaseUtil::None;
    BSResource::ErrorCode error = DemandEntryAction(0, entry, stream, action, true);
    handle = entry;
    if (action == BSResource::EntryDBBaseUtil::Create) {
        const char* path = 0;
        BSFixedString name;
        if (stream.pPtr->DoGetName(name))
            path = name.QString();
        CallFactoryCreate(stream, path, args, entry, BSIntToType<0>());
        BSResource::EntryDBBaseUtil::PostDemandEntryAction(entry);
    }
    return error;
}

__forceinline BSResource::ErrorCode FileDatabaseBase::Demand(FileHandle& handle, const BSResource::ID& id,
                                                             const BSFixedString& args) {
    FileEntry* entry = BSResource_REntryCache_Acquire_ScaleformFile_FileData(cache, id, BSResource_REntryCache_NoOpFunctor_ScaleformFile);
    if (!entry)
        return BSResource::NotFound;
    return DemandEntry(entry, handle, args);
}

namespace Scaleform {
class Log {
  public:
    void LogError(const char* fmt, ...);
};
class String {
    size_t data;

  public:
    String(const char*);
};
struct MemoryHeap {
    struct Dispatch {
        void* operations[10];
        void* (*Alloc)(MemoryHeap*, size_t, const void*);
    }* vtable;
};
class RefCountImplCore {
    volatile long refCount;

  public:
    RefCountImplCore() : refCount(1) {}
    virtual ~RefCountImplCore();
};
// There is no intermediate file vtable write between the two base constructors.
class __declspec(novtable) File : public RefCountImplCore {};
class MemoryFile : public File {
    String path;
    unsigned char* data;
    int size, position;
    bool valid;

  public:
    __forceinline MemoryFile(int length, const char* name, unsigned char* bytes)
        : path(name), data(bytes), size(length), position(0) {
        valid = name && bytes && length > 0 ? true : false;
    }
    virtual ~MemoryFile();
};
} // namespace Scaleform
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;
extern const char str_Error_BSScaleformFileOpener_failed_to_op[];

namespace ScaleformFile {
class MemoryFile : public Scaleform::MemoryFile {
    FileHandle file;

  public:
    static void* operator new(size_t size) { return Scaleform_Memory_pGlobalHeap->vtable->Alloc(Scaleform_Memory_pGlobalHeap, size, 0); }
    __forceinline MemoryFile(FileHandle& handle)
        : Scaleform::MemoryFile(handle.entry->Data->size, handle.entry->Data->name.QString(),
                                handle.entry->Data->GetData()),
          file(std::move(handle)) {}
    virtual ~MemoryFile();
};
} // namespace ScaleformFile

class BSScaleformFileOpener {
  public:
    virtual Scaleform::File* OpenFileEx(const char*, Scaleform::Log*, int, int);
};

// src: PC_PDB_2019 0x142114720
Scaleform::File* BSScaleformFileOpener::OpenFileEx(const char* purl, Scaleform::Log* plog, int, int) {
    ScopedMemoryContext context(0x43);
    BSResource::ID urlID(purl);
    FileHandle handle;
    BSFixedString args(purl);
    Scaleform::File* result = 0;
    do {
        if (BSTSingletonSDMBase_pinstanceS_ScaleformFile->base.Demand(handle, urlID, args) == BSResource::Success) {
            result = new ScaleformFile::MemoryFile(handle);
            break;
        }
        if (BSResource::RescanFor(purl, 0, true) != BSResource::Success) {
            if (plog)
                plog->LogError(str_Error_BSScaleformFileOpener_failed_to_op, purl);
            break;
        }
    } while (true);
    return result;
}
}   // namespace ns_BSScaleformFileOpener_OpenFileEx
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")

// @f4 0x142116450  Scaleform/src/kernel/SF_File.h:522
namespace ns_Scaleform_MemoryFile_ctor_char {
// Scaleform_MemoryFile_ctor_char: 132 bytes.
// Real name (PC_PDB_2019): Scaleform::MemoryFile::MemoryFile
// Declaration: Scaleform::MemoryFile::MemoryFile(char const* pfileName, unsigned char const* pBuffer, int buffSize)
// Decorated: ??0MemoryFile@Scaleform@@QEAA@PEBDPEBEH@Z
// Original source file: BSMenu/BSScaleformFileOpener.cpp
// Tag it: // src: PC_PDB_2019 0x142116450   (pack.json "pdb" has the layouts of the classes involved)
// Read it with `python3 f4check.py --disasm 0x142116450` (from your own executable),
// write it below, then check with `python3 f4check.py starter.cpp --pack .`


namespace Scaleform
{
    // src: Scaleform (String, reduced)
    class String
    {
    public:
        String(const char* pdata);

        void* pData;
    };

    // src: Scaleform (RefCountImplCore)
    class RefCountImplCore
    {
    public:
        RefCountImplCore() : RefCount(1) {}
        virtual ~RefCountImplCore();

        volatile int RefCount;  // 08
    };

    // src: Scaleform (RefCountImpl)
    class __declspec(novtable) RefCountImpl : public RefCountImplCore
    {
    };

    // src: Scaleform (File)
    class __declspec(novtable) File : public RefCountImpl
    {
    };

    // src: PC_PDB_2019 0x142116450
    class MemoryFile : public File
    {
    public:
        MemoryFile(const char* pfileName, const unsigned char* pBuffer, int buffSize);
        virtual ~MemoryFile();

        String FilePath;                  // 10
        const unsigned char* pFileData;   // 18
        int FileSize;                     // 20
        int FileIndex;                    // 24
        bool Valid;                       // 28
    };

    MemoryFile::MemoryFile(const char* pfileName, const unsigned char* pBuffer, int buffSize)
        : FilePath(pfileName)
    {
        pFileData = pBuffer;
        FileSize = buffSize;
        FileIndex = 0;
        Valid = (pfileName && pBuffer && buffSize > 0) ? true : false;
    }
}
}   // namespace ns_Scaleform_MemoryFile_ctor_char

// @f4 0x142117910  bsresource/bsresourcestreamer.h:380
namespace ns_BSResource_Streamer_ConsumeToSchedule_ScaleformFile {
extern "C" {
__declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
}

namespace BSResource {

struct Entry {
    uint32_t pad00[3];
    uint32_t uiState;
};

struct StreamRequest {
    uint8_t pad00[0x18];
    StreamRequest* pNextDead;
    uint8_t pad20[0x10];
    StreamRequest** ppSlot;
    Entry* pEntry;
};

struct LightLock {
    volatile long lock;
    void Lock() {
        struct { uint32_t n; } spins = { 0 };
        while (_InterlockedCompareExchange(&lock, 1, 0) != 0) {
            if (spins.n < 10000) {
                ++spins.n;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        _mm_mfence();
    }
    void Unlock() {
        _mm_mfence();
        _InterlockedExchange(&lock, 0);
    }
};

struct AutoLightLock {
    LightLock* pLock;
    explicit AutoLightLock(LightLock& rLock) : pLock(&rLock) {
        pLock->Lock();
    }
    ~AutoLightLock() {
        if (pLock) {
            pLock->Unlock();
        }
    }
};

} // namespace BSResource

extern BSResource::StreamRequest* BSTLocklessQueue_PtrMultiProdCons_Next_ScaleformFile(void* queue);
extern void BSResource_Streamer_ScheduleRequest_ScaleformFile(void* streamer, BSResource::StreamRequest* req);

namespace BSResource {

struct Streamer {
    StreamRequest* aTable[0x4];
    uint8_t padTable[0xe0];
    uint8_t kQueue[0x580];
    LightLock kLock;
    uint8_t padLock[0x94];
    StreamRequest* pSentinel;
    uint32_t uiActiveCount;

    bool ConsumeToSchedule(StreamRequest** appDeadHead);
};

// Drains pending stream requests from the lockless queue and schedules active entries.
// src: PC_PDB_2019 0x142117910
bool Streamer::ConsumeToSchedule(StreamRequest** appDeadHead) {
    AutoLightLock guard(kLock);
    bool bScheduled = false;

    for (StreamRequest* pReq = BSTLocklessQueue_PtrMultiProdCons_Next_ScaleformFile(kQueue); pReq != 0; pReq = BSTLocklessQueue_PtrMultiProdCons_Next_ScaleformFile(kQueue)) {
        _mm_mfence();
        Entry* pEntry = pReq->pEntry;
        if (pEntry) {
            uint32_t state = pEntry->uiState & 0x70000000;
            if (state != 0x30000000 && state != 0x40000000 && state != 0x50000000) {
                BSResource_Streamer_ScheduleRequest_ScaleformFile(this, pReq);
                uint32_t idx = (uint32_t)(((uintptr_t)pReq->pEntry >> 4) & 0x3);
                uint32_t slot = 0x4;
                uint32_t probes = 0x4;
                do {
                    if (probes == 0) {
                        break;
                    }
                    StreamRequest* cur = aTable[idx];
                    if (!cur || cur == pSentinel) {
                        slot = idx;
                    }
                    idx = (idx * 5 + 1) & 0x3;
                    --probes;
                } while (slot == 0x4);
                bScheduled = true;
                StreamRequest** ppSlot = &aTable[slot];
                pReq->ppSlot = ppSlot;
                *ppSlot = pReq;
                ++uiActiveCount;
                continue;
            }
        }
        pReq->pNextDead = *appDeadHead;
        *appDeadHead = pReq;
    }

    return bScheduled;
}

} // namespace BSResource
}   // namespace ns_BSResource_Streamer_ConsumeToSchedule_ScaleformFile

// @f4 0x142117b10  bsmenu/BSScaleformFileOpener.cpp:84
namespace ns_ScaleformFile_DBTraits_Create {

extern char MemoryManager_Instance_cbuffer[];        // MemoryManager singleton storage
extern unsigned int MemoryManager_Instance_uiinitFence;  // its init fence

class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    void* Allocate(size_t auiSize, unsigned int auiAlignment, bool abAligned);

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apFence);
};

// The memory contexts the game files allocations under; their names are not known here.
enum MEM_CONTEXT
{
};

// Files the thread's allocations under one memory context while it lives.  src: PC_PDB_2019 0x1400078e0 (constructor)
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT eContext, bool bUnknown, const char* pFile, int iLine)
        : eOldContext(static_cast<MEM_CONTEXT>(etMemContextS))
    {
        etMemContextS = eContext;
    }
    ~AutoMemContext() { etMemContextS = eOldContext; }

    MEM_CONTEXT eOldContext;
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* operator->() const { return pPtr; }

    T* pPtr;
};

namespace BSResource
{
    class Info;

    enum ErrorCode
    {
        kErrorNone = 0
    };

    class StreamBase
    {
    public:
        virtual ~StreamBase();
        virtual ErrorCode DoOpen() = 0;
        virtual void DoClose() = 0;
        virtual void UnknownVirtual18();   // slot not used here
        virtual ErrorCode DoGetInfo(Info& arInfo);

        ErrorCode Open()
        {
            long iOld;
            do {
                iOld = iFlags;
            } while (_InterlockedCompareExchange(&iFlags, iOld | 8, iOld) != iOld);
            return DoOpen();
        }

        void Close()
        {
            long iOld;
            do {
                iOld = iFlags;
            } while (_InterlockedCompareExchange(&iFlags, iOld & ~14L, iOld) != iOld);
            DoClose();
        }

        unsigned int uiTotalSize;   // reasoned name: stream size in bytes
        long iFlags;                // reasoned name: state flags
    };

    class Stream : public StreamBase
    {
    public:
        virtual void DoClone(BSTSmartPointer<Stream, BSTSmartPointerIntrusiveRefCount>& arspClone) const = 0;
        virtual ErrorCode DoRead(void* apBuffer, uint64_t auiBytes, uint64_t& aruiRead) const = 0;

        // Reasoned form: a stream with flag bit 1 set is not read.
        ErrorCode Read(void* apBuffer, uint64_t auiBytes, uint64_t& aruiRead) const
        {
            if (iFlags & 1)
                return kErrorNone;
            return DoRead(apBuffer, auiBytes, aruiRead);
        }
    };
}

namespace ScaleformFile
{
    struct FileData
    {
        FileData(unsigned int auiFileSize, const BSFixedString& arTextName)
            : uiFileSize(auiFileSize), TextName(arTextName) {}

        void* GetBuffer() { return uiFileSize ? this + 1 : nullptr; }

        static FileData* QEmptyFileData();

        unsigned int uiFileSize;
        const BSFixedString TextName;
    };

    struct DBTraits
    {
        struct ArgsType
        {
            BSFixedString RealPath;
        };

        static void Create(BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount>& arspStream, char const*, const ArgsType& aArgs, FileData*& arspResult);
    };

    // src: PC_PDB_2019 0x142117b10
    void DBTraits::Create(BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount>& arspStream, char const*, const ArgsType& aArgs, FileData*& arspResult)
    {
        AutoMemContext kMemContext(static_cast<MEM_CONTEXT>(0x43), false, 0, 0);
        FileData* pResult = FileData::QEmptyFileData();
        if (arspStream->Open() == BSResource::kErrorNone)
        {
            uint64_t ulread = 0;
            unsigned int uiSize = arspStream->uiTotalSize;
            void* pMemory = MemoryManager::GetSingleton().Allocate(uiSize + sizeof(FileData), 0, false);
            pResult = new (pMemory) FileData(uiSize, aArgs.RealPath);
            arspStream->Read(pResult->GetBuffer(), uiSize, ulread);
            arspStream->Close();
            pResult->uiFileSize = (unsigned int)ulread;
        }
        arspResult = pResult;
    }
}
}   // namespace ns_ScaleformFile_DBTraits_Create

// @f4 0x142117fc0  bsresource/BSResourceEntryDB.h:976
namespace ns_BSResource_EntryDBBase_EmptyLoadQueue_ScaleformFile {
// src: PDB 1.10.155


namespace ScaleformFile { struct FileData; struct DBTraits {}; }

namespace BSResource {
struct EntryBase {};

template <class DBTraitsT>
class EntryDB {};

template <class DBTraitsT, class EntryDBT>
struct EntryDBTraits {
    struct CArgs {
        BSFixedString name1;
        BSFixedString name2;
    };
};

template <class DataT, class ArgsT>
class Entry : public EntryBase {};

template <class EntryT, class EntryDBT>
class RHandleType {};

template <class HandleT, unsigned int N>
class Streamer {
public:
    typedef Entry<ScaleformFile::FileData*, EntryDBTraits<ScaleformFile::DBTraits, EntryDB<ScaleformFile::DBTraits>>::CArgs> EntryT;
    typedef EntryDBTraits<ScaleformFile::DBTraits, EntryDB<ScaleformFile::DBTraits>>::CArgs ArgsT;
    EntryT* PopBestRequest(ArgsT& args);
};

template <class EntryT>
class EntryQueue {
public:
    uint8_t unk00[0x18];
    void Push(EntryT* pEntry);
};

class EntryDBBaseUtil {
public:
    enum TryFailAction {
        kAction0 = 0,
        kAction1 = 1
    };
    static TryFailAction TryFailEntryAction(EntryBase* pEntry);
};

template <class EntryT, unsigned int N>
struct EntryBucketQueue {
    EntryQueue<EntryT> buckets[N];
    volatile uint32_t uiStep;
    __forceinline void Push(EntryT* pEntry) {
        uint32_t s = uiStep + (N - 1U);
        buckets[static_cast<size_t>(s) & (N - 1U)].Push(pEntry);
    }
};

template <class TraitsT>
class EntryDBBase {
public:
    typedef Entry<ScaleformFile::FileData*, typename TraitsT::CArgs> EntryT;
    uint8_t unk00[0x100];
    Streamer<RHandleType<EntryT, EntryDB<ScaleformFile::DBTraits>>, 2> streamer;
    uint8_t unk101[2176 - 0x101];
    EntryBucketQueue<EntryT, 2> loadQueue;

    void EmptyLoadQueue();
};
}

template <>
void BSResource::EntryDBBase<BSResource::EntryDBTraits<ScaleformFile::DBTraits, BSResource::EntryDB<ScaleformFile::DBTraits>>>::EmptyLoadQueue() {
    typedef EntryDBTraits<ScaleformFile::DBTraits, EntryDB<ScaleformFile::DBTraits>>::CArgs ArgsT;
    ArgsT cargs;
    while (EntryT* entry = streamer.PopBestRequest(cargs)) {
        if (EntryDBBaseUtil::TryFailEntryAction(entry) == EntryDBBaseUtil::kAction1) {
            loadQueue.Push(entry);
        }
    }
}
}   // namespace ns_BSResource_EntryDBBase_EmptyLoadQueue_ScaleformFile

// @f4 0x142118580  bsresource/BSResourceEntryDB.h:653
namespace ns_BSResource_EntryDBBase_LoadEntryFromQueue_ScaleformFile {


struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    static void Release(T* apPtr) {
        if (apPtr->DecRef() == 0) {
            delete apPtr;
        }
    }
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : _p(0) {}
    ~BSTSmartPointer() {
        if (_p) {
            RefManager::Release(_p);
        }
    }
    T* operator->() const { return _p; }
    T* _p;
};

namespace BSResource {

class StreamBase {
public:
    virtual ~StreamBase();
    virtual void vslot01();
    virtual void vslot02();
    virtual void vslot03();
    virtual void vslot04();
    virtual void vslot05();
    virtual void vslot06();
    virtual void vslot07();
    virtual void vslot08();
    virtual void vslot09();
    virtual void vslot10();
    virtual void vslot11();
    virtual void vslot12();
    virtual void vslot13();
    virtual void vslot14();
    virtual bool DoGetName(BSFixedString& arOut) const;

    uint32_t DecRef() {
        uint32_t cur = uiFlags;
        uint32_t prev;
        uint32_t next;
        do {
            prev = cur;
            next = cur - 0x1000;
            cur = static_cast<uint32_t>(_InterlockedCompareExchange(
                &uiFlags,
                static_cast<long>(next),
                static_cast<long>(prev)));
        } while (cur != prev);
        return next & 0xFFFFF000U;
    }

    uint32_t uiTotalSize;
    volatile long uiFlags;
};

class Stream : public StreamBase {};

struct ID {
    uint32_t uiFile;
    uint32_t uiExt;
    uint32_t uiDir;
};

struct EntryBase {
    ID NameID;
    volatile uint32_t Ctrl;
    BSTSmartPointer<Stream> pStream;
};

template <class DataT, class CArgsT>
class Entry : public EntryBase {
public:
    Entry* pNext;
    DataT Data;
    uint32_t UserFlags;
};

template <class EntryT>
struct EntryQueue {
    void Push(EntryT* apEntry);

    uint32_t Lock;
    EntryT* pHead;
    EntryT** ppTail;
};

template <class EntryT, uint32_t BUCKETS>
struct EntryBucketQueue {
    EntryQueue<EntryT> Buckets[BUCKETS];
    volatile uint32_t uiStep;

    void Push(EntryT* apEntry) {
        uint32_t s = uiStep + (BUCKETS - 1U);
        Buckets[static_cast<size_t>(s) & (BUCKETS - 1U)].Push(apEntry);
    }
};

struct EntryDBBaseUtil {
    enum LoadFromQueueAction : int32_t {
        kNone = 0,
        kRequeue = 1,
        kLoad = 2
    };

    LoadFromQueueAction LoadEntryFromQueueAction(
        const char* apName,
        EntryBase* apEntry,
        BSTSmartPointer<Stream>& aspStream,
        bool abAllowCancel);
    static LoadFromQueueAction PostLoadEntryFromQueueAction(EntryBase* apEntry);

    void* pRootLocation;
    uint32_t ResourcePriorityBase;
    bool bAllowDeadLoadSkipping;
};

template <class Traits>
class EntryDB;

template <class UTraits, class DB>
struct EntryDBTraits {
    typedef UTraits UDBTraits;
    typedef typename UTraits::DataType DataType;

    struct CArgs {
        typename UTraits::ArgsType UserArgs;
        BSFixedString NameText;
    };
};

}  // namespace BSResource

namespace ScaleformFile {
struct FileData;
struct DBTraits {
    typedef FileData* DataType;
    struct ArgsType {
        BSFixedString RealPath;
    };
    static void Create(
        BSTSmartPointer<BSResource::Stream>& aspStream,
        const char* apName,
        const ArgsType& arArgs,
        DataType& arData);
};
}  // namespace ScaleformFile

namespace BSResource {
template <class Traits>
struct EntryDBBase : public EntryDBBaseUtil, public Traits::UDBTraits {
    typedef Entry<typename Traits::DataType, typename Traits::CArgs> EntryType;

    __declspec(align(128)) uint64_t ECache[16];
    uint64_t EStreamer[240];
    EntryBucketQueue<EntryType, 2> LoadQueue;

private:
    bool LoadEntryFromQueue(EntryType* apEntry, const typename Traits::CArgs& arArgs, bool abSkipIfBusy);
};
}  // namespace BSResource

// src: PC_PDB_2019 0x142118580
template <>
bool BSResource::EntryDBBase<
    BSResource::EntryDBTraits<ScaleformFile::DBTraits, BSResource::EntryDB<ScaleformFile::DBTraits> > >::LoadEntryFromQueue(
    EntryType* apEntry,
    const BSResource::EntryDBTraits<ScaleformFile::DBTraits, BSResource::EntryDB<ScaleformFile::DBTraits> >::CArgs& arArgs,
    bool abSkipIfBusy) {
    BSTSmartPointer<Stream> pcurr;
    const char* pName = arArgs.NameText.QString();
    bool bLoaded = false;
    LoadFromQueueAction eAction = LoadEntryFromQueueAction(pName, apEntry, pcurr, abSkipIfBusy);
    if (eAction == kRequeue) {
        LoadQueue.Push(apEntry);
    } else if (eAction == kLoad) {
        BSFixedString streamName;
        if (!pName && pcurr->DoGetName(streamName)) {
            pName = streamName.QString();
        }
        ScaleformFile::DBTraits::Create(pcurr, pName, arArgs.UserArgs, apEntry->Data);
        if (PostLoadEntryFromQueueAction(apEntry) == kRequeue) {
            LoadQueue.Push(apEntry);
        }
        bLoaded = true;
    }
    return bLoaded;
}
}   // namespace ns_BSResource_EntryDBBase_LoadEntryFromQueue_ScaleformFile

// @f4 0x1421188a0  bsresource/bsresourcestreamer.h:598
namespace ns_BSResource_Streamer_PopBestRequest_ScaleformFile {
extern "C" {
__declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
}

namespace BSResource {

struct Entry {
    uint32_t pad00[3];
    uint32_t uiState;
};

struct StreamRequest {
    uint64_t uiKey;
    uint64_t pad08;
    StreamRequest* pLeft;
    StreamRequest* pRight;
    uint64_t pad20;
    uintptr_t uParent;
    StreamRequest** ppSlot;
    Entry* pEntry;
};

struct LightLock {
    volatile long lock;
    void Lock() {
        struct { uint32_t n; } spins = { 0 };
        while (_InterlockedCompareExchange(&lock, 1, 0) != 0) {
            if (spins.n < 10000) {
                ++spins.n;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        _mm_mfence();
    }
    void Unlock() {
        _mm_mfence();
        _InterlockedExchange(&lock, 0);
    }
};

struct AutoLightLock {
    LightLock* pLock;
    explicit AutoLightLock(LightLock& rLock) : pLock(&rLock) {
        pLock->Lock();
    }
    ~AutoLightLock() {
        if (pLock) {
            pLock->Unlock();
        }
    }
};

struct BSFixedString {
    const char* pData;
    BSFixedString& operator=(const BSFixedString& rhs);
};

struct CArgs {
    BSFixedString str0;
    BSFixedString str1;
};

} // namespace BSResource

extern bool BSResource_Streamer_ConsumeToSchedule_ScaleformFile(void* streamer, BSResource::StreamRequest** appDeadHead);
extern BSResource::StreamRequest* BSResource_Streamer_PruneHeadProcessed_ScaleformFile(void* streamer, BSResource::StreamRequest** appDeadHead);
extern void* BSFixedString_operator_assign(void* dst, const void* src);
extern void BSTIntrusiveRBTree_Remove_ScaleformFile(BSResource::StreamRequest* pReq);
extern void BSResource_Streamer_ReleaseRequestList_ScaleformFile(void* streamer, BSResource::StreamRequest*& arpDeadHead);

inline BSResource::BSFixedString& BSResource::BSFixedString::operator=(const BSResource::BSFixedString& rhs) {
    BSFixedString_operator_assign(this, &rhs);
    return *this;
}

namespace BSResource {

struct Streamer {
    uint8_t pad00[0x80];
    StreamRequest aRequests[1];
    uint8_t padMid[0x540];
    CArgs aArgs[8];
    LightLock kLock;
    uint8_t padLock[0x8c];
    StreamRequest* pBestNode;
    StreamRequest* volatile pSentinel;
    uint32_t uiActiveCount;

    Entry* PopBestRequest(CArgs* apArgs);
};

// Pops the highest-priority stream request from the streamer queue.
// src: PC_PDB_2019 0x1421188a0
Entry* Streamer::PopBestRequest(CArgs* arArgsResult) {
    Entry* pResult = 0;
    StreamRequest* pdead = 0;

    BSResource_Streamer_ConsumeToSchedule_ScaleformFile(this, &pdead);
    do {
        {
            AutoLightLock guard(kLock);
            StreamRequest* pReq = BSResource_Streamer_PruneHeadProcessed_ScaleformFile(this, &pdead);
            if (pReq) {
                pResult = pReq->pEntry;
                *arArgsResult = aArgs[(uint32_t)(pReq - aRequests)];
                pReq->pEntry = 0;
                if (pReq == pBestNode) {
                    StreamRequest* right = pReq->pRight;
                    StreamRequest* cur = pReq;
                    StreamRequest* next = 0;
                    if (right) {
                        next = right;
                        while (next->pLeft) {
                            next = next->pLeft;
                        }
                    } else {
                        StreamRequest* parent = (StreamRequest*)(cur->uParent & ~uintptr_t(1));
                        while (parent && !next) {
                            if (parent->pLeft == cur) {
                                next = parent;
                            } else {
                                cur = parent;
                                parent = (StreamRequest*)(parent->uParent & ~uintptr_t(1));
                            }
                        }
                    }
                    pBestNode = next;
                }
                BSTIntrusiveRBTree_Remove_ScaleformFile(pReq);
                StreamRequest** ppSlot = pReq->ppSlot;
                *ppSlot = pSentinel;
                StreamRequest* oldHead = pdead;
                pReq->ppSlot = 0;
                --uiActiveCount;
                pdead = pReq;
                pReq->pRight = oldHead;
            }
        }
    } while (!pResult && BSResource_Streamer_ConsumeToSchedule_ScaleformFile(this, &pdead));

    BSResource_Streamer_ReleaseRequestList_ScaleformFile(this, pdead);
    return pResult;
}

} // namespace BSResource
}   // namespace ns_BSResource_Streamer_PopBestRequest_ScaleformFile

// @f4 0x142118a60  bsresource/BSResourceEntryDB.h:947
namespace ns_BSResource_EntryDBBase_PopIfSameOrBetter_ScaleformFile {
// src: PC_PDB_2019 0x142118a60
// Pops queued Scaleform file requests at or above the given priority and loads them, stopping at the first one
// that is not loaded yet (or when the queue runs dry); returns whether anything was popped.


namespace ScaleformFile
{
struct FileData;

struct DBTraits
{
};
}

namespace BSResource
{
template <class Traits>
class EntryDB;

template <class Traits, class DB>
struct EntryDBTraits
{
    struct CArgs
    {
        BSFixedString Name;
        BSFixedString Path;
    };
};

template <class T, class Args>
class Entry
{
public:
    typedef Args ArgsType;
};

template <class E, class DB>
class RHandleType
{
public:
    typedef E EntryType;
};

template <class H, int N>
class Streamer
{
public:
    typename H::EntryType* PopRequestIfSameOrBetter(unsigned int aPriority,
                                                    typename H::EntryType::ArgsType& arArgs);
};

typedef EntryDBTraits<ScaleformFile::DBTraits, EntryDB<ScaleformFile::DBTraits> > ScaleformDBTraits;
typedef Entry<ScaleformFile::FileData*, ScaleformDBTraits::CArgs> ScaleformEntry;
typedef Streamer<RHandleType<ScaleformEntry, EntryDB<ScaleformFile::DBTraits> >, 2> ScaleformStreamer;

template <class Traits>
struct EntryDBBase
{
protected:
    bool PopIfSameOrBetter(unsigned int aPriority, bool abSkipIfBusy);

private:
    bool LoadEntryFromQueue(ScaleformEntry* apEntry, const ScaleformDBTraits::CArgs& arArgs, bool abSkipIfBusy);

    uint8_t unk000[0x100];
    ScaleformStreamer EStreamer;
};

template <>
bool EntryDBBase<ScaleformDBTraits>::PopIfSameOrBetter(unsigned int aPriority, bool abSkipIfBusy)
{
    ScaleformDBTraits::CArgs cargs;
    ScaleformEntry* pEntry = EStreamer.PopRequestIfSameOrBetter(aPriority, cargs);
    bool bResult = pEntry != 0;
    if (bResult && !LoadEntryFromQueue(pEntry, cargs, abSkipIfBusy))
    {
        for (pEntry = EStreamer.PopRequestIfSameOrBetter(aPriority, cargs); pEntry;
             pEntry = EStreamer.PopRequestIfSameOrBetter(aPriority, cargs))
        {
            if (LoadEntryFromQueue(pEntry, cargs, abSkipIfBusy))
                break;
        }
    }
    return bResult;
}
}
}   // namespace ns_BSResource_EntryDBBase_PopIfSameOrBetter_ScaleformFile

// @f4 0x142118b60  bsresource/bsresourcestreamer.h:626
namespace ns_BSResource_Streamer_PopRequestIfSameOrBetter_ScaleformFile {
extern "C" {
__declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
}

namespace BSResource {

struct Entry {
    uint32_t pad00[3];
    uint32_t uiState;
};

struct StreamRequest {
    uint64_t uiKey;
    uint64_t pad08;
    StreamRequest* pLeft;
    StreamRequest* pRight;
    uint64_t pad20;
    uintptr_t uParent;
    StreamRequest** ppSlot;
    Entry* pEntry;
};

struct LightLock {
    volatile long lock;
    void Lock() {
        struct { uint32_t n; } spins = { 0 };
        while (_InterlockedCompareExchange(&lock, 1, 0) != 0) {
            if (spins.n < 10000) {
                ++spins.n;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        _mm_mfence();
    }
    void Unlock() {
        _mm_mfence();
        _InterlockedExchange(&lock, 0);
    }
};

struct AutoLightLock {
    LightLock* pLock;
    explicit AutoLightLock(LightLock& rLock) : pLock(&rLock) {
        pLock->Lock();
    }
    ~AutoLightLock() {
        if (pLock) {
            pLock->Unlock();
        }
    }
};

struct BSFixedString {
    const char* pData;
    BSFixedString& operator=(const BSFixedString& rhs);
};

struct CArgs {
    BSFixedString str0;
    BSFixedString str1;
};

} // namespace BSResource

extern bool BSResource_Streamer_ConsumeToSchedule_ScaleformFile(void* streamer, BSResource::StreamRequest** appDeadHead);
extern BSResource::StreamRequest* BSResource_Streamer_PruneHeadProcessed_ScaleformFile(void* streamer, BSResource::StreamRequest** appDeadHead);
extern void* BSFixedString_operator_assign(void* dst, const void* src);
extern void BSTIntrusiveRBTree_Remove_ScaleformFile(BSResource::StreamRequest* pReq);
extern void BSResource_Streamer_ReleaseRequestList_ScaleformFile(void* streamer, BSResource::StreamRequest*& arpDeadHead);

inline BSResource::BSFixedString& BSResource::BSFixedString::operator=(const BSResource::BSFixedString& rhs) {
    BSFixedString_operator_assign(this, &rhs);
    return *this;
}

namespace BSResource {

struct Streamer {
    uint8_t pad00[0x80];
    StreamRequest aRequests[1];
    uint8_t padMid[0x540];
    CArgs aArgs[8];
    LightLock kLock;
    uint8_t padLock[0x8c];
    StreamRequest* pBestNode;
    StreamRequest* volatile pSentinel;
    uint32_t uiActiveCount;

    Entry* PopRequestIfSameOrBetter(uint32_t auiPriority, CArgs* apArgs);
};

// Pops the highest-priority stream request if its priority is at least as urgent as auiPriority.
// src: PC_PDB_2019 0x142118b60
Entry* Streamer::PopRequestIfSameOrBetter(uint32_t aPriority, CArgs* arArgsResult) {
    Entry* pResult = 0;
    StreamRequest* pdead = 0;

    BSResource_Streamer_ConsumeToSchedule_ScaleformFile(this, &pdead);
    do {
        {
            AutoLightLock guard(kLock);
            StreamRequest* pReq = BSResource_Streamer_PruneHeadProcessed_ScaleformFile(this, &pdead);
            if (pReq && (uint32_t)(pReq->uiKey >> 32) <= aPriority) {
                pResult = pReq->pEntry;
                *arArgsResult = aArgs[(uint32_t)(pReq - aRequests)];
                pReq->pEntry = 0;
                if (pReq == pBestNode) {
                    StreamRequest* right = pReq->pRight;
                    StreamRequest* cur = pReq;
                    StreamRequest* next = 0;
                    if (right) {
                        next = right;
                        while (next->pLeft) {
                            next = next->pLeft;
                        }
                    } else {
                        StreamRequest* parent = (StreamRequest*)(cur->uParent & ~uintptr_t(1));
                        while (parent && !next) {
                            if (parent->pLeft == cur) {
                                next = parent;
                            } else {
                                cur = parent;
                                parent = (StreamRequest*)(parent->uParent & ~uintptr_t(1));
                            }
                        }
                    }
                    pBestNode = next;
                }
                BSTIntrusiveRBTree_Remove_ScaleformFile(pReq);
                StreamRequest** ppSlot = pReq->ppSlot;
                *ppSlot = pSentinel;
                StreamRequest* oldHead = pdead;
                pReq->ppSlot = 0;
                --uiActiveCount;
                pdead = pReq;
                pReq->pRight = oldHead;
            }
        }
    } while (!pResult && BSResource_Streamer_ConsumeToSchedule_ScaleformFile(this, &pdead));

    BSResource_Streamer_ReleaseRequestList_ScaleformFile(this, pdead);
    return pResult;
}

} // namespace BSResource
}   // namespace ns_BSResource_Streamer_PopRequestIfSameOrBetter_ScaleformFile

// @f4 0x142119480  bsresource/bsresourcestreamer.h:289
namespace ns_BSResource_Streamer_ReleaseRequest_ScaleformFile {

namespace ScaleformFile { struct DBTraits {}; struct FileData; }

namespace BSResource {
struct EntryBase { uint64_t unk00; };
struct EntryDBBaseUtil { static bool ReleaseEntryAction(EntryBase* apEntry); };
template <class T, class ArgsT> class Entry : public EntryBase { public: T data; };
template <class TraitsT> class EntryDB;
template <class TraitsT, class DBT> struct EntryDBTraits { struct CArgs {}; };
template <class EntryT> class EntryQueue { public: uint64_t unk00[3]; void Push(EntryT* apEntry); };
template <class EntryT, uint32_t BUCKETS>
struct EntryBucketQueue {
    EntryQueue<EntryT> Buckets[BUCKETS];
    volatile uint32_t uiStep;
    void Push(EntryT* apEntry) {
        uint32_t s = uiStep + (BUCKETS - 1U);
        Buckets[static_cast<size_t>(s) & (BUCKETS - 1U)].Push(apEntry);
    }
};
template <class EntryT, class DBT>
class RHandleType {
public:
    EntryT* pEntry;
    __forceinline ~RHandleType();
};
template <class HandleT, uint32_t M>
struct StreamerTraits {
    struct StreamRequest {
        uint8_t unk00[0x18];
        StreamRequest* pNext;
        uint8_t unk20[0x18];
        HandleT hEntry;
    };
};
typedef Entry<ScaleformFile::FileData*, EntryDBTraits<ScaleformFile::DBTraits, EntryDB<ScaleformFile::DBTraits> >::CArgs> TargetEntry;
typedef RHandleType<TargetEntry, EntryDB<ScaleformFile::DBTraits> > TargetHandle;
template <>
class EntryDB<ScaleformFile::DBTraits> {
public:
    uint8_t unk00[0x980];
    EntryBucketQueue<TargetEntry, 2> ReleaseQueue;
};
}

namespace BSTLocklessQueue {
template <class T, uint32_t M, uint32_t Z>
class PtrMultiProdCons {
public:
    uint8_t unk00[0x280];
    void Add(T* apItem);
};
}

extern "C" BSResource::EntryDB<ScaleformFile::DBTraits>* BSTSingletonSDMBase_pinstanceS_ScaleformFile;

namespace BSResource {
template <class EntryT, class DBT>
__forceinline RHandleType<EntryT, DBT>::~RHandleType() {
    EntryT* p = pEntry;
    if (p) {
        DBT* db = BSTSingletonSDMBase_pinstanceS_ScaleformFile;
        if (EntryDBBaseUtil::ReleaseEntryAction(p)) {
            db->ReleaseQueue.Push(p);
        }
    }
}

template <class HandleT, uint32_t M>
class Streamer {
public:
    typedef typename StreamerTraits<HandleT, M>::StreamRequest ReqT;
    struct RequestArgs {
        BSFixedString kArgsStr;
        BSFixedString NameText;
    };
    uint8_t unk00[0x80];
    ReqT aRequests[M];
    uint8_t unkGap1[0x280];
    BSTLocklessQueue::PtrMultiProdCons<ReqT, M * 2, 0> kFreeQueue;
    RequestArgs aArgs[M];

    __forceinline void ReleaseRequestImpl(ReqT* apReq) {
        BSResource::TargetHandle hTmp;
        hTmp.pEntry = apReq->hEntry.pEntry;
        apReq->hEntry.pEntry = 0;
        uint32_t uiIdx = static_cast<uint32_t>(apReq - aRequests);
        aArgs[uiIdx].~RequestArgs();
        kFreeQueue.Add(apReq);
    }

    void ReleaseRequest(ReqT* apReq);
};
}

// src: PC_PDB_2019 0x142119480
template <>
void BSResource::Streamer<BSResource::TargetHandle, 2>::ReleaseRequest(
    BSResource::StreamerTraits<BSResource::TargetHandle, 2>::StreamRequest* apReq)
{
    ReleaseRequestImpl(apReq);
}
}   // namespace ns_BSResource_Streamer_ReleaseRequest_ScaleformFile

// @f4 0x142119530  bsresource/bsresourcestreamer.h:298
namespace ns_BSResource_Streamer_ReleaseRequestList_ScaleformFile {

namespace ScaleformFile { struct DBTraits {}; struct FileData; }

namespace BSResource {
struct EntryBase { uint64_t unk00; };
struct EntryDBBaseUtil { static bool ReleaseEntryAction(EntryBase* apEntry); };
template <class T, class ArgsT> class Entry : public EntryBase { public: T data; };
template <class TraitsT> class EntryDB;
template <class TraitsT, class DBT> struct EntryDBTraits { struct CArgs {}; };
template <class EntryT> class EntryQueue { public: uint64_t unk00[3]; void Push(EntryT* apEntry); };
template <class EntryT, uint32_t BUCKETS>
struct EntryBucketQueue {
    EntryQueue<EntryT> Buckets[BUCKETS];
    volatile uint32_t uiStep;
    void Push(EntryT* apEntry) {
        uint32_t s = uiStep + (BUCKETS - 1U);
        Buckets[static_cast<size_t>(s) & (BUCKETS - 1U)].Push(apEntry);
    }
};
template <class EntryT, class DBT>
class RHandleType {
public:
    EntryT* pEntry;
    __forceinline ~RHandleType();
};
template <class HandleT, uint32_t M>
struct StreamerTraits {
    struct StreamRequest {
        uint8_t unk00[0x18];
        StreamRequest* pNext;
        uint8_t unk20[0x18];
        HandleT hEntry;
    };
};
typedef Entry<ScaleformFile::FileData*, EntryDBTraits<ScaleformFile::DBTraits, EntryDB<ScaleformFile::DBTraits> >::CArgs> TargetEntry;
typedef RHandleType<TargetEntry, EntryDB<ScaleformFile::DBTraits> > TargetHandle;
template <>
class EntryDB<ScaleformFile::DBTraits> {
public:
    uint8_t unk00[0x980];
    EntryBucketQueue<TargetEntry, 2> ReleaseQueue;
};
}

namespace BSTLocklessQueue {
template <class T, uint32_t M, uint32_t Z>
class PtrMultiProdCons {
public:
    uint8_t unk00[0x280];
    void Add(T* apItem);
};
}

extern "C" BSResource::EntryDB<ScaleformFile::DBTraits>* BSTSingletonSDMBase_pinstanceS_ScaleformFile;

namespace BSResource {
template <class EntryT, class DBT>
__forceinline RHandleType<EntryT, DBT>::~RHandleType() {
    EntryT* p = pEntry;
    if (p) {
        DBT* db = BSTSingletonSDMBase_pinstanceS_ScaleformFile;
        if (EntryDBBaseUtil::ReleaseEntryAction(p)) {
            db->ReleaseQueue.Push(p);
        }
    }
}

template <class HandleT, uint32_t M>
class Streamer {
public:
    typedef typename StreamerTraits<HandleT, M>::StreamRequest ReqT;
    struct RequestArgs {
        BSFixedString kArgsStr;
        BSFixedString NameText;
    };
    uint8_t unk00[0x80];
    ReqT aRequests[M];
    uint8_t unkGap1[0x280];
    BSTLocklessQueue::PtrMultiProdCons<ReqT, M * 2, 0> kFreeQueue;
    RequestArgs aArgs[M];

    __forceinline void ReleaseRequestImpl(ReqT* apReq) {
        BSResource::TargetHandle hTmp;
        hTmp.pEntry = apReq->hEntry.pEntry;
        apReq->hEntry.pEntry = 0;
        uint32_t uiIdx = static_cast<uint32_t>(apReq - aRequests);
        aArgs[uiIdx].~RequestArgs();
        kFreeQueue.Add(apReq);
    }

    void ReleaseRequestList(ReqT*& apHead);
};
}

// src: PC_PDB_2019 0x142119530
template <>
void BSResource::Streamer<BSResource::TargetHandle, 2>::ReleaseRequestList(
    BSResource::StreamerTraits<BSResource::TargetHandle, 2>::StreamRequest*& apHead)
{
    typedef BSResource::StreamerTraits<BSResource::TargetHandle, 2>::StreamRequest ReqT;
    ReqT* pCur = apHead;
    while (pCur) {
        ReqT* pNext = pCur->pNext;
        ReleaseRequestImpl(pCur);
        pCur = pNext;
    }
    apHead = 0;
}
}   // namespace ns_BSResource_Streamer_ReleaseRequestList_ScaleformFile
