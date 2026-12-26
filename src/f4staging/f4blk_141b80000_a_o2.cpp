// src/f4staging/f4blk_141b80000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <string.h>
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "BSFixedString.h"

// @f4 0x141b8a210
namespace f4m_141b8a210 {
struct SubContainer_141b8a210 {
    uint64_t unk00;                      
    uint64_t unk08;                      
    uint32_t count;                      
};

struct ItemList_141b8a210 {
    uint64_t unk00;                      
    uint64_t unk08;                      
    SubContainer_141b8a210 items;        
};

uint32_t FUN_141b8a810(SubContainer_141b8a210* items, bool* changed, uint32_t start, uint32_t count);
void FUN_141b8a8d0(SubContainer_141b8a210* items, bool* changed, uint32_t index, uint32_t count);

void FUN_141b8a210(ItemList_141b8a210* list)
{
    uint32_t count = list->items.count;
    struct Flag_141b8a210 { bool v; };
    Flag_141b8a210 flag = Flag_141b8a210();
    bool& changed = flag.v;
    SubContainer_141b8a210* items = &list->items;
    if (count <= 1)
        return;
    uint32_t last = count - 1;
    if (last == 0)
        return;
    uint32_t index = FUN_141b8a810(items, &changed, 0, last);
    if (index != 0)
        FUN_141b8a8d0(items, &changed, 0, index - 1);
    uint32_t itemCount = items->count;
    if (index >= itemCount - 1)
        return;
    FUN_141b8a8d0(items, &changed, index + 1, last);
}
}   // namespace f4m_141b8a210

// @f4 0x141b8a2a0
namespace f4m_141b8a2a0 {
struct Out_141b8a2a0 { uint64_t value; };

class Stream_141b8a2a0
{
public:
    virtual void v0();
    virtual int Open();                                                     // 0x08
    virtual void Close();                                                   // 0x10
    virtual void v3(); virtual void v4(); virtual void v5();
    virtual void v6(); virtual void v7(); virtual void v8();
    virtual int Prepare(const char* name, uint32_t flags, Out_141b8a2a0* out);  // 0x48
    virtual int Finish();                                                   // 0x50

    char pad08[4];
    volatile long state;        // 0x0c
};

struct Holder_141b8a2a0
{
    int FUN_141b8a2a0(const char* name);

    Stream_141b8a2a0* stream;   // 0x00
};

int Holder_141b8a2a0::FUN_141b8a2a0(const char* name)
{
    Out_141b8a2a0 out;
    out.value = 0;
    Stream_141b8a2a0* s = stream;
    long old, desired;
    do {
        old = s->state;
        desired = old | 8;
    } while (_InterlockedCompareExchange(&s->state, desired, old) != old);
    int result = s->Open();
    if (result == 0) {
    result = stream->Prepare(name, 0, &out);
    if (result == 0) {
        result = stream->Finish();
        if (result == 0)
            result = stream->Prepare(0, 0, &out);
    }
    if (result != 0) {
        s = stream;
        do {
            old = s->state;
            desired = old & 0xfffffff1;
        } while (_InterlockedCompareExchange(&s->state, desired, old) != old);
        s->Close();
    }
    }
    return result;
}
}   // namespace f4m_141b8a2a0

// @f4 0x141b8a360
namespace f4m_141b8a360 {
// src: reasoned name unknown; kept as the placeholder (BSResource::CacheDrive::DoCreateStream).
// Asks each cached location in turn to create the stream until one succeeds (0); 2 without a path, 1 with no
// locations.

class Stream141b8a360;
class LocationTraverser141b8a360;

class Location141b8a360
{
public:
    virtual void v00();
    virtual void v08();
    virtual void v10();
    virtual uint32_t DoCreateStream(const char* apPath, Stream141b8a360*& arspResult, Location141b8a360*& arpLocation,
                                    bool abWritable, LocationTraverser141b8a360* apTraverser);

    uint8_t unk08[0x20 - 0x08];
};

class CacheDrive141b8a360
{
public:
    virtual uint32_t FUN_141b8a360(const char* apPath, Stream141b8a360*& arspResult, Location141b8a360*& arpLocation,
                                   bool abWritable, LocationTraverser141b8a360* apTraverser);

    uint8_t unk08[0x20 - 0x08];
    Location141b8a360* pLocations;
    uint32_t uiLocations;
};

uint32_t CacheDrive141b8a360::FUN_141b8a360(const char* apPath, Stream141b8a360*& arspResult,
                                            Location141b8a360*& arpLocation, bool abWritable,
                                            LocationTraverser141b8a360* apTraverser)
{
    uint32_t remaining = uiLocations;
    Location141b8a360* location = pLocations;
    uint32_t result = 1;
    while (remaining)
    {
        --remaining;
        if (result == 0)
            break;
        if (apPath)
            result = location->DoCreateStream(apPath, arspResult, arpLocation, abWritable, apTraverser);
        else
            result = 2;
        ++location;
    }
    return result;
}
}   // namespace f4m_141b8a360

// @f4 0x141b8a400
namespace f4m_141b8a400 {
class BatchedHandler
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual uint32_t Process(void* target, void* arg2, void* arg3, bool flag, void* arg5);

    char pad08[0x18];
};

struct BatchedHandlerList {
    char pad00[0x20];
    BatchedHandler* handlers;
    uint32_t count;

    uint32_t ProcessAll(void* target, void* arg2, void* arg3, bool flag, void* arg5);
};

// src: reasoned name (runs each handler in turn until one returns 0; 2 when there is no target)
uint32_t BatchedHandlerList::ProcessAll(void* target, void* arg2, void* arg3, bool flag, void* arg5)
{
    uint32_t remaining = count;
    BatchedHandler* handler = handlers;
    uint32_t result = 1;
    while (remaining) {
        --remaining;
        if (!result) {
            break;
        }
        if (target) {
            result = handler->Process(target, arg2, arg3, flag, arg5);
        } else {
            result = 2;
        }
        ++handler;
    }
    return result;
}
}   // namespace f4m_141b8a400

// @f4 0x141b8a4a0
namespace f4m_141b8a4a0 {
struct Cls_141b8a4a0 {
    uint8_t unk00[0x20];
    void* items;
    uint32_t count;
};

extern "C" uint32_t FUN_141b8a4a0(Cls_141b8a4a0* self, void* a, void* b)
{
    uint32_t count = self->count;
    uint8_t* item = static_cast<uint8_t*>(self->items);
    if (count != 0) {
        do {
            void** vtable = *reinterpret_cast<void***>(item);
            typedef void (*Fn)(void*, void*, void*);
            Fn fn = reinterpret_cast<Fn>(vtable[5]);
            fn(item, a, b);
            item += 0x20;
            --count;
        } while (count != 0);
    }
    return 0;
}
}   // namespace f4m_141b8a4a0

// @f4 0x141b8a510
namespace f4m_141b8a510 {
// Element of the queue: a vtable pointer and 0x18 bytes of payload.  src: reasoned name
struct Element {
    void** vtable;      // +0
    char pad008[0x18];
};

// Virtual table of an element; the process slot is at +0x38.  src: reasoned name
struct ElementVtbl {
    void* pad000[7];
    int (*process)(Element* self, void* arg2, void* arg3, void* arg4);   // +0x38
};

// Queue of elements processed in order.  src: reasoned name
struct Queue {
    char pad000[0x20];
    Element* data;      // +0x20
    uint32_t count;     // +0x28
};

// Processes the elements until the callback returns false.  src: reasoned name
int FUN_141b8a510(Queue* self, void* arg2, void* arg3, void* arg4)
{
    uint32_t remaining = self->count;
    Element* element = self->data;
    int keepGoing = 1;

    if (remaining != 0) {
        do {
            --remaining;
            if (keepGoing == 0)
                break;
            keepGoing = ((ElementVtbl*)element->vtable)->process(element, arg2, arg3, arg4);
            element = (Element*)((char*)element + 0x20);
        } while (remaining != 0);
    }
    return keepGoing;
}
}   // namespace f4m_141b8a510

// @f4 0x141b8a590
namespace f4m_141b8a590 {
// BSResource::CacheDrive, virtual function slot 6.  src: RTTI (owner description).
// Walks the drive's record array and invokes the per-record virtual predicate
// (vtable +0x38).  The first record that rejects the query is written to *out,
// and the walk stops; the return value reports whether every record accepted.

struct CacheRecord;

struct CacheRecordVTable {
    void* fn00;
    void* fn08;
    void* fn10;
    void* fn18;
    void* fn20;
    void* fn28;
    void* fn30;
    int (*accepts)(CacheRecord* self, void* query, void* context, uint32_t zero);
};

struct CacheRecord {
    CacheRecordVTable* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

struct CacheDrive {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    CacheRecord* records;
    uint32_t count;
};

int FUN_141b8a590(CacheDrive* drive, void* query, void* context, CacheRecord** out)
{
    int allAccepted = 1;
    uint32_t remaining = drive->count;
    CacheRecord* record = drive->records;

    if (remaining != 0) {
        do {
            --remaining;
            if (!allAccepted)
                break;
            allAccepted = record->vtable->accepts(record, query, context, 0);
            if (!allAccepted)
                *out = record;
            ++record;
        } while (remaining != 0);
    }

    return allAccepted;
}
}   // namespace f4m_141b8a590

// @f4 0x141b8a610
namespace f4m_141b8a610 {
class Element
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual int unknown040(Element* element);
    uint8_t unknown008Data[0x18];
};

struct Container
{
    uint8_t unknown000[0x20];
    Element* element;
    uint32_t count;
};

void FUN_141b8a610(Container* object, Element* element)
{
    uint32_t count = object->count;
    Element* current = object->element;
    int keepGoing = 1;
    while (count != 0)
    {
        --count;
        if (keepGoing == 0)
            break;
        keepGoing = current->unknown040(element);
        ++current;
    }
}
}   // namespace f4m_141b8a610

// @f4 0x141b8a670
namespace f4m_141b8a670 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
};
int FUN_141b8a670(const UnknownRecord* record)
{
    return record->unk18;
}
}   // namespace f4m_141b8a670

// @f4 0x141b8a680
namespace f4m_141b8a680 {
struct Entry {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual int Visit(void* key, void* context, void** scratch, bool flag, void* extra);
    void* field_08;
    void* field_10;
    void* field_18;
};

struct EntryList {
    char field_00[0x20];
    Entry* entries;
    unsigned int count;
};

int FUN_141b8a680(EntryList* list, void* key, void* context, Entry** found) {
    Entry* entry = list->entries;
    unsigned int remaining = list->count;
    int result = 1;
    if (remaining != 0) {
        do {
            --remaining;
            if (result == 0)
                break;
            if (key) {
                void* scratch;
                result = entry->Visit(key, context, &scratch, false, 0);
                if (result == 0)
                    *found = entry;
            } else {
                result = 2;
            }
            ++entry;
        } while (remaining != 0);
    }
    return result;
}
}   // namespace f4m_141b8a680

// @f4 0x141b8a740
namespace f4m_141b8a740 {
namespace BSSystemFile {
    enum ErrorCode {};
}

class BSSystemDir {
public:
    static BSSystemFile::ErrorCode MakeDir(const char* apPath);
};

namespace BSResource {
    unsigned int QPathSeparator();
}

struct WriteCursor {
    char* p;
};

void FUN_141b8a740(const BSFixedString& arPrefix, BSFixedString& arPath) {
    char buffer[260];
    WriteCursor cursor = { buffer + arPrefix.QLength() };
    const char* pRead = arPath.QString();
    unsigned int uiSep = BSResource::QPathSeparator();
    strcpy_s(buffer, arPrefix.QString());
    int c = *pRead;
    while (c != 0) {
        ++pRead;
        if (c == '/' || c == '\\') {
            *cursor.p = '\0';
            BSSystemDir::MakeDir(buffer);
            *cursor.p = static_cast<char>(uiSep);
        } else {
            *cursor.p = static_cast<char>(c);
        }
        c = *pRead;
        ++cursor.p;
    }
}
}   // namespace f4m_141b8a740

// @f4 0x141b8a810
namespace f4m_141b8a810 {
struct BSTSmartPointerIntrusiveRefCount;

template<class T, class Policy>
class BSTSmartPointer {
public:
    T* ptr;

    void swap(BSTSmartPointer& other) {
        T* saved = ptr;
        ptr = other.ptr;
        other.ptr = saved;
    }
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](unsigned index) { return static_cast<T*>(this->data)[index]; }
};
namespace BSResource {
class AsyncStream;
class Stream;
class Location;
class LooseFileLocation;
class ICacheDriveOp {
public:
    virtual ~ICacheDriveOp();
    unsigned refCount;
};
class CacheDrive {
public:
    class Op : public ICacheDriveOp {
    public:
        unsigned __int64 uiFileSize;
        BSFixedString Path;
        BSTSmartPointer<AsyncStream, BSTSmartPointerIntrusiveRefCount> spAsyncSource;
        BSTSmartPointer<Stream, BSTSmartPointerIntrusiveRefCount> spSource;
        Location* pSourceLocation;
        LooseFileLocation* pDestLocation;
        unsigned uiPriority;
    };
    class Task {
    public:
        struct OpSortFunctor {
            typedef BSTSmartPointer<Op, BSTSmartPointerIntrusiveRefCount> OpPtr;
            bool operator()(const OpPtr& value, const OpPtr& pivot) const {
                return value.ptr->uiPriority > pivot.ptr->uiPriority;
            }
        };
    };
};
}
typedef BSResource::CacheDrive::Task::OpSortFunctor OpOrder;
typedef OpOrder::OpPtr OpPtr;
typedef BSTArray<OpPtr, BSTArrayHeapAllocator> OpArray;

template<class T, class F, class A>
unsigned ArrayPartitionRecursive(BSTArray<T, A>&, const F&, unsigned, unsigned);

template<>
// src: PC_PDB_2019 0x141b8a810
unsigned ArrayPartitionRecursive(OpArray& arArray, const OpOrder& arFunctor,
                                 unsigned aiLowIndex, unsigned aiHighIndex)
{
    unsigned left = aiLowIndex;
    const OpPtr& pivot = arArray[aiLowIndex];
    unsigned last = aiHighIndex;
    while (left < last) {
        while (left < last && arFunctor(arArray[last], pivot))
            --last;
        while (left < last && !arFunctor(arArray[left], pivot))
            ++left;
        if (left < last)
            arArray[left].swap(arArray[last]);
    }
    OpPtr& first = arArray[aiLowIndex];
    OpPtr& end = arArray[last];
    first.swap(end);
    return last;
}
}   // namespace f4m_141b8a810

// @f4 0x141b8a8d0
namespace f4m_141b8a8d0 {
struct SortedRange {
    char pad[0x10];
    unsigned int count;
};

unsigned int FUN_141b8a810(SortedRange* range, void* items, unsigned int low, unsigned int high);

void FUN_141b8a8d0(SortedRange* range, void* items, unsigned int low, unsigned int high)
{
    while (low < high) {
        unsigned int split = FUN_141b8a810(range, items, low, high);
        if (split != 0) {
            FUN_141b8a8d0(range, items, low, split - 1);
        }
        if (split >= range->count - 1) {
            break;
        }
        low = split + 1;
    }
}
}   // namespace f4m_141b8a8d0

// @f4 0x141b8a9a0
namespace f4m_141b8a9a0 {
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObject(void* apHandle, unsigned long auiMilliseconds);
extern "C" __declspec(dllimport) int __stdcall ReleaseMutex(void* apHandle);

// a .rdata format string with no name in the shared map: the copy-error message of CopyStream
extern const char DAT_142e13ef8[];
// a .rdata format string with no name in the shared map: the completion message of CopyStream
extern const char DAT_142e13f48[];

// src: PDB 1.10.155 (enumeration, the enumerators)
namespace BSResource
{
    enum ErrorCode
    {
        EC_NONE = 0,
        EC_NOT_EXIST = 1,
        EC_INVALID_PATH = 2,
        EC_FILE_ERROR = 3,
        EC_INVALID_TYPE = 4,
        EC_MEMORY_ERROR = 5,
        EC_BUSY = 6,
        EC_INVALID_PARAM = 7,
        EC_UNSUPPORTED = 8
    };
}

class ScrapHeap;

namespace BSStringPool
{
    class Entry;
}

// src: PDB 1.10.155 (the reference-count policy of the smart pointer)
template <class T> struct BSTSmartPointerIntrusiveRefCount;

// src: PDB 1.10.155 (class template, member, the dereference and the pointer read; template parameter names are ours)
template <class T, template <class> class TRefCountPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer();
    BSTSmartPointer(T*);
    BSTSmartPointer(const BSTSmartPointer&);
    ~BSTSmartPointer();
    const BSTSmartPointer& operator=(const BSTSmartPointer&);
    const BSTSmartPointer& operator=(T*);
    T& operator*() const;
    T* operator->() const { return pPtr; }
    T* GetPtr() const { return pPtr; }
    void SetPtr(T*);

    T* pPtr;
};

// src: PDB 1.10.155 (the size, 0x4)
struct BSIntrusiveRefCounted
{
    BSIntrusiveRefCounted();
    BSIntrusiveRefCounted(const BSIntrusiveRefCounted&);
    ~BSIntrusiveRefCounted();
    BSIntrusiveRefCounted& operator=(const BSIntrusiveRefCounted&);
    unsigned int IncRef();
    unsigned int DecRef();
    unsigned int QRefCount() const;

    unsigned int uiRefCount;
};

namespace BSResource
{
    struct Info;
    class LocationTraverser;
    class LooseFileLocation;

    // src: PDB 1.10.155 (class, QFlags, QWritable, OrUserFlags and AndUserFlags with their CAS loops, Open and Close
    // with their bodies, the virtual slots, members at their offsets, the size, 0x10)
    class StreamBase
    {
    public:
        StreamBase();
        StreamBase(const StreamBase&);
        StreamBase(unsigned int auiTotalSize, bool abWritable);
        const StreamBase& operator=(const StreamBase&);

        unsigned int QTotalSize() const { return uiTotalSize; }
        unsigned int IncRef();
        unsigned int DecRef();
        unsigned int QFlags() const { return uiFlags; }
        unsigned int QWritable() const { return uiFlags & 1; }

        void OrUserFlags(unsigned int auiFlags)
        {
            unsigned int uiOldFlags;
            do
            {
                uiOldFlags = uiFlags;
            }
            while (_InterlockedCompareExchange((long*)&uiFlags, static_cast<long>(uiOldFlags | auiFlags), static_cast<long>(uiOldFlags)) != static_cast<long>(uiOldFlags));
        }

        void AndUserFlags(unsigned int auiFlags)
        {
            unsigned int uiOldFlags;
            do
            {
                uiOldFlags = uiFlags;
            }
            while (_InterlockedCompareExchange((long*)&uiFlags, static_cast<long>(uiOldFlags & ~auiFlags), static_cast<long>(uiOldFlags)) != static_cast<long>(uiOldFlags));
        }

        ErrorCode Open(bool abBuffered, bool abFullReadHint);
        void Close();
        ErrorCode GetInfo(Info&);
        unsigned __int64 GetKey() const;
        void SetTotalSize(unsigned int);

        virtual ~StreamBase();
        virtual ErrorCode DoOpen() = 0;
        virtual void DoClose() = 0;
        virtual unsigned __int64 DoGetKey() const;
        virtual ErrorCode DoGetInfo(Info&);

        unsigned int uiTotalSize;
        unsigned int uiFlags;
    };

    inline ErrorCode StreamBase::Open(bool abBuffered, bool abFullReadHint)
    {
        unsigned int uiOpenFlags = abBuffered ? 0xa : 8;
        if (abFullReadHint) uiOpenFlags |= 6;
        OrUserFlags(uiOpenFlags);
        return DoOpen();
    }

    inline void StreamBase::Close()
    {
        AndUserFlags(0xe);
        DoClose();
    }

    class Stream;
    class AsyncStream;

    // src: PDB 1.10.155 (class, the virtual slots, members; the size, 0x10)
    class Location
    {
    public:
        Location();
        Location(const Location&);
        Location& operator=(const Location&);
        void SetMounted(bool);

        virtual ~Location();
        virtual ErrorCode DoMount();
        virtual void DoUnmount();
        virtual ErrorCode DoCreateStream(const char*, BSTSmartPointer<Stream, BSTSmartPointerIntrusiveRefCount>&, Location*&, bool, LocationTraverser*) = 0;
        virtual ErrorCode DoCreateAsyncStream(const char*, BSTSmartPointer<AsyncStream, BSTSmartPointerIntrusiveRefCount>&, Location*&, bool, LocationTraverser*);
        virtual ErrorCode DoTraversePrefix(const char*, LocationTraverser&) = 0;
        virtual ErrorCode DoGetInfo(const char*, Info&, LocationTraverser*);
        virtual ErrorCode DoGetInfo(const char*, Info&, Location*&);
        virtual ErrorCode DoDelete(const char*);
        virtual const char* DoGetName() const;
        virtual unsigned int DoQBufferHint() const;
        virtual unsigned int DoGetMinimumAsyncPacketSize() const;

        ErrorCode Mount();
        void Unmount();
        unsigned int QBufferHint() const;
        unsigned int GetMinimumAsyncPacketSize() const;

        static const unsigned int uiDefaultBufferHint;

        bool bMounted;
    };

    // src: PDB 1.10.155 (class CacheDrive with its nested types, the virtual slots, members at their offsets, the static
    // members and VMessage; the size, 0x30)
    class CacheDrive : public Location
    {
    public:
        class Impl;
        class Op;
        class Task;
        struct CacheContext;

        CacheDrive(const CacheDrive&);
        CacheDrive(unsigned int, bool, bool);
        CacheDrive(bool);
        CacheDrive& operator=(const CacheDrive&);

        virtual ~CacheDrive();
        virtual ErrorCode DoCreateStream(const char*, BSTSmartPointer<Stream, BSTSmartPointerIntrusiveRefCount>&, Location*&, bool, LocationTraverser*);
        virtual ErrorCode DoCreateAsyncStream(const char*, BSTSmartPointer<AsyncStream, BSTSmartPointerIntrusiveRefCount>&, Location*&, bool, LocationTraverser*);
        virtual ErrorCode DoTraversePrefix(const char*, LocationTraverser&);
        virtual ErrorCode DoGetInfo(const char*, Info&, LocationTraverser*);
        virtual ErrorCode DoGetInfo(const char*, Info&, Location*&);
        virtual ErrorCode DoDelete(const char*);
        virtual unsigned int DoGetMinimumAsyncPacketSize() const;

        static void Message(const char*);
        static void VMessage(const char* apLogMessage, ...);
        bool RegisterTask(const BSTSmartPointer<CacheDrive::Task, BSTSmartPointerIntrusiveRefCount>&, unsigned int);
        void Pause(bool);
        void Resume();
        void Exit();
        void FlushCache();
        bool QAvailable() const;
        unsigned int GetPartitionInfo(LooseFileLocation**, unsigned int);
        unsigned int QNumPartitions() const;
        LooseFileLocation* QPartition(unsigned int) const;
        bool GetIsLocationCacheDrivePartition(const Location*) const;
        ErrorCode CreateStreamInternal(const char*, BSTSmartPointer<Stream, BSTSmartPointerIntrusiveRefCount>&, LooseFileLocation*&);
        static bool SetupDrive(bool);
        bool GetShouldValidate(unsigned __int64);
        void PostValidate(unsigned __int64);

        static const unsigned int PRIORITY_LOWEST;

        BSTSmartPointer<CacheDrive::Impl, BSTSmartPointerIntrusiveRefCount> spImpl;
        unsigned int uiMinimumAsyncPacketSize;
        LooseFileLocation* pPartitions;
        unsigned int uiNumPartitions;
        bool bAsyncSupported;
        bool bAvailable;
    };

    // src: PDB 1.10.155 (class CachePauseEvent, member, Wait with its body)
    class CachePauseEvent
    {
    public:
        CachePauseEvent();
        ~CachePauseEvent();
        void Signal() const;
        void Wait() const { WaitForSingleObject(MyEvent, 0xffffffff); }

        void* MyEvent;
    };

    // src: PDB 1.10.155 (class PauseBlockMutex, member, Release and Wait with their bodies)
    class PauseBlockMutex
    {
    public:
        PauseBlockMutex();
        ~PauseBlockMutex();
        void Release() { ReleaseMutex(MyMutex); }
        void Wait() { WaitForSingleObject(MyMutex, 0xffffffff); }

        void* MyMutex;
    };

    // src: PDB 1.10.155 (class CacheContext with its members at their offsets, TestProgress with its body; the size, 0x50)
    struct CacheDrive::CacheContext
    {
        CacheContext();
        CacheContext(const CacheContext&);
        CacheContext(CacheDrive&, volatile unsigned int&, const BSTSmartPointer<CacheDrive::Task, BSTSmartPointerIntrusiveRefCount>&, unsigned int, unsigned int&);
        ~CacheContext();
        const CacheContext& operator=(const CacheContext&);
        void SetCurrentPriority(unsigned int);
        void TestProgress()
        {
            if (ruiPauseFlags & 1)
            {
                {
                    long* pPauseFlags = (long*)&ruiPauseFlags;
                    long lOldFlags;
                    do
                    {
                        lOldFlags = *pPauseFlags;
                    }
                    while (_InterlockedCompareExchange(pPauseFlags, lOldFlags | 2, lOldFlags) != lOldFlags);
                }
                BlockingMutex.Release();
                do { PauseEvent.Wait(); } while (ruiPauseFlags & 1);
                BlockingMutex.Wait();
                {
                    long* pPauseFlags = (long*)&ruiPauseFlags;
                    long lOldFlags;
                    do
                    {
                        lOldFlags = *pPauseFlags;
                    }
                    while (_InterlockedCompareExchange(pPauseFlags, lOldFlags & ~2, lOldFlags) != lOldFlags);
                }
            }
        }

        CacheDrive& rCacheDrive;
        ScrapHeap* pScrapHeap;
        void* pBuffer;
        unsigned int uiBufferSize;
        BSTSmartPointer<CacheDrive::Task, BSTSmartPointerIntrusiveRefCount> spTask;
        unsigned int uiInitialTargetPriority;
        unsigned int& ruiCurrentPriority;
        CachePauseEvent PauseEvent;
        PauseBlockMutex BlockingMutex;
        volatile unsigned int& ruiPauseFlags;
    };

    // src: PDB 1.10.155 (class ICacheDriveOp, the virtual slots)
    class ICacheDriveOp : public BSIntrusiveRefCounted
    {
    public:
        virtual ~ICacheDriveOp();
        virtual void OnValid(CacheDrive&) = 0;
        virtual void OnInit(CacheDrive&) = 0;
        virtual void OnPacketWrite(CacheDrive&, unsigned __int64) = 0;
        virtual void OnComplete(CacheDrive&) = 0;
        virtual void OnError(CacheDrive&) = 0;
    };

    // src: PDB 1.10.155 (class Op with its members at their offsets and the virtual slots; the size, 0x48)
    class CacheDrive::Op : public ICacheDriveOp
    {
    public:
        Op();
        Op(const Op&);
        virtual ~Op();
        const Op& operator=(const Op&);
        const BSFixedString& QPath() const;
        LooseFileLocation* QDestination() const;

        virtual void OnValid(CacheDrive&);
        virtual void OnInit(CacheDrive&);
        virtual void OnPacketWrite(CacheDrive&, unsigned __int64);
        virtual void OnComplete(CacheDrive&);
        virtual void OnError(CacheDrive&);

        unsigned __int64 uiFileSize;
        BSFixedString Path;
        BSTSmartPointer<AsyncStream, BSTSmartPointerIntrusiveRefCount> spAsyncSource;
        BSTSmartPointer<Stream, BSTSmartPointerIntrusiveRefCount> spSource;
        Location* pSourceLocation;
        LooseFileLocation* pDestLocation;
        unsigned int uiPriority;
    };

    class AsyncFunctor;

    // src: PDB 1.10.155 (class Task with its members at their offsets and the virtual slots, the member template
    // CopyStream; the size, 0x40)
    class CacheDrive::Task : public BSIntrusiveRefCounted
    {
    public:
        Task(const char* apCleanFilesList);
        virtual ~Task();
        virtual void OnBeginInitial(unsigned int, volatile unsigned int*);
        virtual void OnAccumulateTotalsComplete();
        virtual void OnValidateFilesComplete(unsigned __int64);
        virtual void OnValidateSpaceComplete();
        virtual void OnUpdateTotalProcessed(unsigned __int64);
        virtual void OnBeginCaching();
        virtual void OnInitialCachingComplete();

        template <class TFunctor>
        ErrorCode CopyStream(CacheContext& arCtx, const BSTSmartPointer<Stream, BSTSmartPointerIntrusiveRefCount>& arspDest,
            const TFunctor& arFunctor, const BSTSmartPointer<CacheDrive::Op, BSTSmartPointerIntrusiveRefCount>& arspOp);

        BSTArray<BSTSmartPointer<CacheDrive::Op, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> Ops;
        const char* pCleanFilesList;
        unsigned int uiMaximumPacketAlign;
        unsigned int uiMaximumBufferSize;
        bool bCancel;
        bool bInitialCachingCompleted;
    };
}

namespace BSResource
{
    // src: PDB 1.10.155 (class StreamBase's derived stream: the virtual slots, Write with its body, the other wrappers
    // declared only; the size, 0x10)
    class Stream : public StreamBase
    {
    public:
        Stream();
        Stream(const Stream&);
        Stream(unsigned int, bool);
        const Stream& operator=(const Stream&);

        virtual ~Stream();
        virtual void DoClone(BSTSmartPointer<Stream, BSTSmartPointerIntrusiveRefCount>&) const = 0;
        virtual ErrorCode DoRead(void*, unsigned __int64, unsigned __int64&) const = 0;
        virtual ErrorCode DoReadAt(void*, unsigned __int64, unsigned __int64, unsigned __int64&) const;
        virtual ErrorCode DoWrite(const void*, unsigned __int64, unsigned __int64&) const = 0;
        virtual ErrorCode DoSeek(__int64, unsigned int, unsigned __int64&) const = 0;
        virtual ErrorCode DoSetEndOfStream();
        virtual ErrorCode DoPrefetchAt(unsigned __int64, unsigned __int64, unsigned int) const;
        virtual ErrorCode DoStartTaggedPrioritizedRead(void*, unsigned __int64, unsigned __int64, unsigned int, volatile unsigned int*, unsigned int&, void*) const;
        virtual ErrorCode DoWaitTags(volatile unsigned int*, unsigned int, void*) const;
        virtual ErrorCode DoPrefetchAll(unsigned int) const;
        virtual bool DoGetName(BSFixedString&) const;
        virtual ErrorCode DoCreateAsync(BSTSmartPointer<AsyncStream, BSTSmartPointerIntrusiveRefCount>&) const;
        virtual bool DoQTaggedPrioritizedReadSupported(void) const;
        virtual ErrorCode DoCreateOp(BSTSmartPointer<ICacheDriveOp, BSTSmartPointerIntrusiveRefCount>&, const char*) const;
        virtual bool DoGetIsFromArchive(void) const;

        unsigned int QBuffered() const;
        unsigned int QFullReadHint() const;
        void Clone(BSTSmartPointer<Stream, BSTSmartPointerIntrusiveRefCount>&) const;
        ErrorCode CreateAsync(BSTSmartPointer<AsyncStream, BSTSmartPointerIntrusiveRefCount>&) const;
        ErrorCode Read(void*, unsigned __int64, unsigned __int64&) const;
        ErrorCode ReadAt(void*, unsigned __int64, unsigned __int64, unsigned __int64&) const;
        ErrorCode Seek(__int64, unsigned int, unsigned __int64&) const;
        ErrorCode SetEndOfStream();
        ErrorCode Write(const void* apBuffer, unsigned __int64 auiBytes, unsigned __int64& auiWrite) const
        {
            if (QWritable()) return DoWrite(apBuffer, auiBytes, auiWrite);
            return EC_UNSUPPORTED;
        }
        ErrorCode PrefetchAt(unsigned __int64, unsigned __int64, unsigned int) const;
        ErrorCode PrefetchAll(unsigned int) const;
        ErrorCode StartTaggedPrioritizedRead(void*, unsigned __int64, unsigned __int64, unsigned int, volatile unsigned int*, unsigned int&, void*) const;
        ErrorCode WaitTags(volatile unsigned int*, unsigned int, void*) const;
        bool GetName(BSFixedString&) const;
        bool QTaggedPrioritizedReadSupported() const;
        ErrorCode CreateOp(BSTSmartPointer<ICacheDriveOp, BSTSmartPointerIntrusiveRefCount>&, const char*) const;
        bool GetIsFromArchive() const;
    };

    // src: PDB 1.10.155 (class AsyncStream: the virtual slots, Open, StartRead and Wait with their bodies, the other
    // wrappers declared only, member at its offset; the size, 0x18)
    class AsyncStream : public StreamBase
    {
    public:
        class PacketAlignedBuffer;

        AsyncStream();
        AsyncStream(const AsyncStream&);
        AsyncStream(unsigned int, bool, unsigned int);
        AsyncStream(unsigned int, bool, Location*);
        AsyncStream(Location*);
        const AsyncStream& operator=(const AsyncStream&);

        virtual ~AsyncStream();
        virtual void DoClone(BSTSmartPointer<AsyncStream, BSTSmartPointerIntrusiveRefCount>&) const = 0;
        virtual ErrorCode DoStartRead(void* apBuffer, unsigned __int64 auiBytes, unsigned __int64 auiOffset) const = 0;
        virtual ErrorCode DoStartPacketAlignedBufferedRead(PacketAlignedBuffer*, unsigned __int64, unsigned __int64) const = 0;
        virtual ErrorCode DoStartWrite(const void*, unsigned __int64, unsigned __int64) const = 0;
        virtual ErrorCode DoTruncate(unsigned __int64) const = 0;
        virtual ErrorCode DoPrefetchAt(unsigned __int64, unsigned __int64, unsigned int) const;
        virtual ErrorCode DoWait(unsigned __int64&, bool) = 0;

        void Clone(BSTSmartPointer<AsyncStream, BSTSmartPointerIntrusiveRefCount>&) const;
        ErrorCode Open() { return StreamBase::Open(false, false); }
        ErrorCode StartRead(void* apBuffer, unsigned __int64 auiBytes, unsigned __int64 auiOffset) const
        {
            if (QWritable()) return EC_UNSUPPORTED;
            return DoStartRead(apBuffer, auiBytes, auiOffset);
        }
        ErrorCode StartPacketAlignedBufferedRead(PacketAlignedBuffer*, unsigned __int64, unsigned __int64) const;
        ErrorCode StartWrite(const void*, unsigned __int64, unsigned __int64) const;
        ErrorCode PrefetchAt(unsigned __int64, unsigned __int64, unsigned int) const;
        ErrorCode Truncate(unsigned __int64) const;
        ErrorCode Wait(unsigned __int64& auiTransferred, bool abBlock) { return DoWait(auiTransferred, abBlock); }
        unsigned int QMinPacketSize() const;

        unsigned int uiMinPacketSize;
    };

    // src: PDB 1.10.155 (the anonymous-namespace class template FunctorBase: members, QSize, Open and Close with their
    // bodies, QSource declared only)
    namespace
    {
        template <class TSmartPointer>
        class FunctorBase
        {
        public:
            FunctorBase(const FunctorBase&);
            FunctorBase(const TSmartPointer&, unsigned __int64);
            ~FunctorBase();
            const FunctorBase& operator=(const FunctorBase&);

            unsigned __int64 QSize() const { return uiStreamSize; }
            ErrorCode Open() const { return spSource->Open(); }
            void Close() const { spSource->Close(); }
            const TSmartPointer& QSource() const;

            TSmartPointer spSource;
            unsigned __int64 uiStreamSize;
        };
    }

    // src: PDB 1.10.155 (class AsyncFunctor with its base, member, StartRead, Wait and Read with their bodies; the size, 0x18)
    class AsyncFunctor : public FunctorBase<BSTSmartPointer<AsyncStream, BSTSmartPointerIntrusiveRefCount> >
    {
    public:
        AsyncFunctor(const AsyncFunctor&);
        AsyncFunctor(const BSTSmartPointer<AsyncStream, BSTSmartPointerIntrusiveRefCount>&, unsigned __int64);
        ~AsyncFunctor();
        const AsyncFunctor& operator=(const AsyncFunctor&);

        ErrorCode StartRead(void* apBuffer, unsigned __int64 auiBytes) const
        {
            return spSource->StartRead(apBuffer, auiBytes, uiStreamPos);
        }

        ErrorCode Wait(unsigned __int64& auiRead, bool abBlocking) const
        {
            ErrorCode eResult = spSource->Wait(auiRead, abBlocking);
            if (eResult == EC_NONE)
                uiStreamPos += auiRead;
            else
                auiRead = 0;
            return eResult;
        }

        ErrorCode Read(void* apBuffer, unsigned __int64 auiBytes, unsigned __int64& auiRead) const
        {
            ErrorCode eResult = StartRead(apBuffer, auiBytes);
            auiRead = 0;
            if (eResult == EC_NONE)
            {
                eResult = Wait(auiRead, true);
            }
            return eResult;
        }

        mutable unsigned __int64 uiStreamPos;
    };
}

// src: PC_PDB_2019 0x141b8a9a0
template <>
BSResource::ErrorCode BSResource::CacheDrive::Task::CopyStream<BSResource::AsyncFunctor>(
    BSResource::CacheDrive::CacheContext& arCtx,
    const BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount>& arspDest,
    const BSResource::AsyncFunctor& arFunctor,
    const BSTSmartPointer<BSResource::CacheDrive::Op, BSTSmartPointerIntrusiveRefCount>& arspOp)
{
    BSResource::ErrorCode eResult = arFunctor.Open(); // holds the copy result across the loop (the PDB lists no such local)
    if (eResult == BSResource::EC_NONE)
    {
        unsigned __int64 uiRemaining = arFunctor.QSize(); // bytes still to copy, decremented per packet (the PDB lists no such local)
        unsigned int uiBufferSize = arCtx.uiBufferSize; // Q14: the buffer size read once before the loop, kept for the bytes (644 B with it, 644 B without but 32 instruction rows differ; the PDB lists no such local)
        unsigned __int64 uiread = 0;
        unsigned __int64 uiwrite = 0;
        arspOp->OnInit(arCtx.rCacheDrive);
        while (uiRemaining != 0 && eResult == BSResource::EC_NONE && !bCancel)
        {
            if (arFunctor.Read(arCtx.pBuffer, uiBufferSize, uiread) == BSResource::EC_NONE
                && arspDest->Write(arCtx.pBuffer, uiread, uiwrite) == BSResource::EC_NONE && uiwrite == uiread)
            {
                arspOp->OnPacketWrite(arCtx.rCacheDrive, uiread);
                uiRemaining -= uiread;
                if (!bInitialCachingCompleted) OnUpdateTotalProcessed(uiread);
            }
            else
            {
                BSResource::CacheDrive::VMessage(DAT_142e13ef8, arspOp->Path.QString());
                arspOp->OnError(arCtx.rCacheDrive);
                eResult = BSResource::EC_FILE_ERROR;
                if (!bInitialCachingCompleted) OnUpdateTotalProcessed(uiRemaining);
            }
            arCtx.TestProgress();
        }
        if (eResult == BSResource::EC_NONE && !bCancel)
        {
            BSResource::CacheDrive::VMessage(DAT_142e13f48, arspOp->Path.QString());
            arCtx.rCacheDrive.FlushCache();
            arspOp->OnComplete(arCtx.rCacheDrive);
        }
        arspDest->Close();
        arFunctor.Close();
    }
    return eResult;
}
}   // namespace f4m_141b8a9a0

// @f4 0x141b8ac30
namespace f4m_141b8ac30 {
typedef unsigned __int64 ByteCount;
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
  T *p;

public:
  T *operator->() const { return p; }
};

extern const char DAT_142e13ef8[], DAT_142e13f48[];
extern const char *FUN_141b41fe0(const BSFixedString *);
extern "C" __declspec(dllimport) int __stdcall ReleaseMutex(void *);
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObject(void *, unsigned long);
namespace BSResource {
enum ErrorCode { Success, CopyFailed = 3, Unsupported = 8 };
class Stream {
public:
  virtual ~Stream();
  virtual ErrorCode DoOpen() = 0;
  virtual void DoClose() = 0;
  virtual ByteCount DoGetKey() const = 0;
  virtual ErrorCode DoGetInfo(void *) = 0;
  virtual void DoClone(BSTSmartPointer<Stream> &) const = 0;
  virtual ErrorCode DoRead(void *, ByteCount, ByteCount &) = 0;
  virtual ErrorCode DoReadAt(void *, ByteCount, ByteCount, ByteCount &) = 0;
  virtual ErrorCode DoWrite(const void *, ByteCount, ByteCount &) = 0;
  unsigned totalSize;
  long flags;
  ErrorCode Open() {
    long prior;
    do {
      prior = flags;
    } while (_InterlockedCompareExchange(&flags, prior | 8, prior) != prior);
    return DoOpen();
  }
  void Close() {
    long prior;
    do {
      prior = flags;
    } while (_InterlockedCompareExchange(&flags, prior & ~14L, prior) != prior);
    DoClose();
  }
};
namespace {
class StandardFunctor {
public:
  BSTSmartPointer<Stream> spStream;
  ByteCount uiFileSize;
};
}
class CacheDrive {
public:
  void FlushCache();
  static void VMessage(const char *, ...);
  struct CacheContext {
    CacheDrive &rCacheDrive;
    void *pScrapHeap;
    char *pBuffer;
    unsigned uiBufferSize;
    void *spTask;
    unsigned uiInitialTargetPriority;
    unsigned &ruiCurrentPriority;
    void *PauseEvent, *BlockingMutex;
    volatile long &ruiPauseFlags;
    __forceinline void TestProgress() {
      if (ruiPauseFlags & 1) {
        {
          auto &flags = ruiPauseFlags;
          long prior;
          do {
            prior = flags;
          } while (_InterlockedCompareExchange(&flags, prior | 2, prior) != prior);
        }
        ReleaseMutex(BlockingMutex);
        do { WaitForSingleObject(PauseEvent, ~0u); } while (ruiPauseFlags & 1);
        WaitForSingleObject(BlockingMutex, ~0u);
        {
          auto &flags = ruiPauseFlags;
          long prior;
          do {
            prior = flags;
          } while (_InterlockedCompareExchange(&flags, prior & ~2L, prior) != prior);
        }
      }
    }
  };
  class Op {
  public:
    virtual ~Op();
    virtual void Cancel() = 0;
    virtual void OnStart(CacheDrive &) = 0;
    virtual void OnProgress(CacheDrive &, ByteCount) = 0;
    virtual void OnComplete(CacheDrive &) = 0;
    virtual void OnError(CacheDrive &) = 0;
    unsigned refCount;
    ByteCount uiFileSize;
    BSFixedString Path;
  };
  class Task {
    virtual ~Task();
    virtual void Start() = 0;
    virtual void Cancel() = 0;
    virtual void Pause() = 0;
    virtual void Resume() = 0;
    virtual void ReportProgress(ByteCount) = 0;
    unsigned refCount;
    struct OpArray : BSTArrayHeapAllocator, BSTArrayBase {
    } Ops;
    const char *pCleanFilesList;
    unsigned uiMaximumPacketAlign, uiMaximumBufferSize;
    bool bCancel, bInitialCachingCompleted;
    template<class Functor> ErrorCode CopyStream(CacheContext &, const BSTSmartPointer<Stream> &, const Functor &, const BSTSmartPointer<Op> &);
  };
};

// src: PC_PDB_2019 0x141b8ac30
template<> ErrorCode CacheDrive::Task::CopyStream<StandardFunctor>(CacheContext &arCtx, const BSTSmartPointer<Stream> &arspDest,
    const StandardFunctor &arFunctor, const BSTSmartPointer<Op> &arspOp) {
  ErrorCode result = arFunctor.spStream->Open();
  if (result == Success) {
    ByteCount remaining = arFunctor.uiFileSize;
    ByteCount bufferSize = arCtx.uiBufferSize;
    ByteCount uiread = 0, uiwrite = 0;
    arspOp->OnStart(arCtx.rCacheDrive);
    while (remaining && result == Success && !bCancel) {
      if (!(arFunctor.spStream->flags & 1) &&
          arFunctor.spStream->DoRead(arCtx.pBuffer, bufferSize, uiread) == Success &&
          (arspDest->flags & 1) &&
          arspDest->DoWrite(arCtx.pBuffer, uiread, uiwrite) == Success && uiwrite == uiread) {
        arspOp->OnProgress(arCtx.rCacheDrive, uiread);
        remaining -= uiread;
        if (!bInitialCachingCompleted) ReportProgress(uiread);
      } else {
        VMessage(DAT_142e13ef8, FUN_141b41fe0(&arspOp->Path));
        arspOp->OnError(arCtx.rCacheDrive);
        result = CopyFailed;
        if (!bInitialCachingCompleted) ReportProgress(remaining);
      }
      arCtx.TestProgress();
    }
    if (result == Success && !bCancel) {
      VMessage(DAT_142e13f48, FUN_141b41fe0(&arspOp->Path));
      arCtx.rCacheDrive.FlushCache();
      arspOp->OnComplete(arCtx.rCacheDrive);
    }
    arspDest->Close();
    arFunctor.spStream->Close();
  }
  return result;
}
}
}   // namespace f4m_141b8ac30

// @f4 0x141b8ae90
namespace f4m_141b8ae90 {
// Counted-range helper pair: find an entry in [0, count - 1], then visit the spans on either side.
struct CountedList {
    void* field_00;
    void* field_08;
    uint32_t count;
};

uint32_t FUN_141b8a810(CountedList* list, void* key, uint32_t first, uint32_t last);
void FUN_141b8a8d0(CountedList* list, void* key, uint32_t first, uint32_t last);

void FUN_141b8ae90(CountedList* list, void* key) {
    uint32_t count = list->count;
    if (count > 1) {
        uint32_t last = count - 1;
        if (last != 0) {
            uint32_t found = FUN_141b8a810(list, key, 0, last);
            if (found != 0) {
                FUN_141b8a8d0(list, key, 0, found - 1);
            }
            if (found < list->count - 1) {
                FUN_141b8a8d0(list, key, found + 1, last);
            }
        }
    }
}
}   // namespace f4m_141b8ae90

// @f4 0x141b8af10
namespace f4m_141b8af10 {
namespace BSResource {
    enum ErrorCode {
        kErrorCode_None = 0
    };

    class Location {
    public:
        virtual ~Location();
        virtual ErrorCode DoMount();
        virtual void DoUnmount();
        virtual ErrorCode DoCreateStream();
        virtual ErrorCode DoCreateAsyncStream();
        virtual ErrorCode DoTraversePrefix();
        virtual ErrorCode DoGetInfo1();
        virtual ErrorCode DoGetInfo2();
        virtual ErrorCode DoDelete(const char* apName);

        bool bMounted;
        uint8_t pad_0009[0x7];
    };

    class LooseFileLocation : public Location {
    public:
        uint8_t pad_0010[0x10];
    };

    class CacheDrive : public Location {
    public:
        class Impl;

        Impl* spImpl;
        unsigned int uiMinimumAsyncPacketSize;
        uint8_t pad_001c[0x4];
        LooseFileLocation* pPartitions;
        unsigned int uiNumPartitions;
        bool bAsyncSupported;
        bool bAvailable;
        uint8_t pad_002e[0x2];
    };

    struct CleanFilesFunctor {
        CacheDrive& rCacheDrive;

    private:
        CleanFilesFunctor& operator=(const CleanFilesFunctor&);
    };
}

enum NameListState {
    kNameListState_SkipBlanks,
    kNameListState_CopyName,
    kNameListState_Finished
};

// src: PC_PDB_2019 0x141b8af10
void FUN_141b8af10(const char* apNameTextList, const BSResource::CleanFilesFunctor& arFunctor)
{
    char name[260];
    char* pCurr = 0;
    int c = 0;
    int state = kNameListState_SkipBlanks;

    while (state != kNameListState_Finished) {
        switch (state) {
        case kNameListState_SkipBlanks:
            c = *apNameTextList++;
            if (c == 0) {
                state = kNameListState_Finished;
                break;
            }
            if (c == '\t' || c == ' ')
                break;
            state = kNameListState_CopyName;
            pCurr = name;
            break;
        case kNameListState_CopyName:
            if (c == 0) {
                *pCurr = 0;
                unsigned int uiCount = arFunctor.rCacheDrive.uiNumPartitions;
                for (unsigned int i = 0; i < uiCount; ++i) {
                    BSResource::Location* pPartition =
                        (i < arFunctor.rCacheDrive.uiNumPartitions)
                            ? &arFunctor.rCacheDrive.pPartitions[i]
                            : 0;
                    pPartition->DoDelete(name);
                }
                state = kNameListState_Finished;
                break;
            }
            if (c != ',') {
                *pCurr++ = static_cast<char>(c);
                c = *apNameTextList++;
                break;
            }
            {
                *pCurr = 0;
                unsigned int uiCount = arFunctor.rCacheDrive.uiNumPartitions;
                for (unsigned int i = 0; i < uiCount; ++i) {
                    BSResource::Location* pPartition =
                        (i < arFunctor.rCacheDrive.uiNumPartitions)
                            ? &arFunctor.rCacheDrive.pPartitions[i]
                            : 0;
                    pPartition->DoDelete(name);
                }
                state = kNameListState_SkipBlanks;
            }
            break;
        }
    }
}
}   // namespace f4m_141b8af10
