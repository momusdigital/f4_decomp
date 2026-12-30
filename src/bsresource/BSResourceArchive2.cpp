// Functions of bsresource/BSResourceArchive2 in the original source (src: PDB 1.10.155).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include <stdint.h>
#include "BSFixedString.h"
#include <string.h>
#include <cstdint>
#include "MemoryManager.h"
#include <new>
#include <type_traits>
#include <stddef.h>
#include <atomic>
#include "BSSpinLock.h"
#include <emmintrin.h>
#include "NiPoint3.h"
#include <ctype.h>
#include <wctype.h>
#include "shared/BSFixedString_dtor_.h"
#include "shared/BSTArrayIterator.h"
#include "shared/Member8_Object.h"
#include "shared/PointerEntry.h"
#include "shared/ResourceId.h"
#include "BSReadWriteLock.h"
#include "shared/FixedString.h"
#include "BSTEventSink.h"
#include "shared/RefPtr.h"
#include "BSTEventSource.h"
#include "shared/BSIntToType.h"
#include "shared/Cursor.h"
#include "BSNonReentrantSpinLock.h"
#include "shared/PathPoint.h"
#include "types/ScrapHeap.h"
#include "shared/BSTSmallIndexScatterTableUtil.h"
#include "shared/BSEventFlag.h"
#include "types/z_stream_s.h"
#include "types/internal_state.h"
#include "enums/BSContainer.h"
#include "enums/BSResource.h"
#include "enums/BSThreadEvent.h"
#include "enums/NV_COOLER_ACTIVITY_LEVEL.h"

// @f4 0x141b6f3f0  bsresource/BSResourceArchive2.cpp:2401
namespace ns_BSResource_UnregisterArchiveRegisteredEventSink {
extern char* BSTSingletonSDMBase_pinstanceS_Archive2;

void* BSTEventSource_BSResource_ArchiveRegisteredEvent_UnregisterSink(void* part, void* value);

// src: reasoned; BSTEventSource_BSResource_ArchiveRegisteredEvent_UnregisterSink on the +0x1cc0 part of the global manager with the value. Name unknown.
void* BSResource_UnregisterArchiveRegisteredEventSink(void* apSink)
{
    return BSTEventSource_BSResource_ArchiveRegisteredEvent_UnregisterSink(BSTSingletonSDMBase_pinstanceS_Archive2 + 0x1cc0, apSink);
}
}   // namespace ns_BSResource_UnregisterArchiveRegisteredEventSink

// @f4 0x141b6f410  bsresource/BSResourceArchive2.cpp:2388
namespace ns_BSResource_RegisterArchiveMemoryCacheList {
void BSResource_TraverseNameTextList_lambda_427b6610(__int64, __int64);

void BSResource_RegisterArchiveMemoryCacheList(__int64 apNameTextList)
{
    __int64 v1001;
    {
      __int64 v_lh1;
      v1001 = (__int64)((__int64)&v_lh1);
    }
    BSResource_TraverseNameTextList_lambda_427b6610((__int64)((__int64)(apNameTextList)), (__int64)(v1001));
    return;
}
}   // namespace ns_BSResource_RegisterArchiveMemoryCacheList

// @f4 0x141b6f420  bsresource/BSResourceArchive2.cpp:2379
namespace ns_BSResource_RegisterArchive2MemoryCacheList {
void BSResource_TraverseNameTextList_lambda_427b6610(__int64, __int64);

void BSResource_RegisterArchive2MemoryCacheList(__int64 apNameTextList)
{
    __int64 v1001;
    {
      __int64 v_lh1;
      v1001 = (__int64)((__int64)&v_lh1);
    }
    BSResource_TraverseNameTextList_lambda_427b6610((__int64)((__int64)(apNameTextList)), (__int64)(v1001));
    return;
}
}   // namespace ns_BSResource_RegisterArchive2MemoryCacheList

// @f4 0x141b6f430  bsresource/BSResourceArchive2.cpp:2419
namespace ns_BSResource_RegisterArchiveRetainFileNameList {
void BSResource_TraverseNameTextList_lambda_31941621(__int64, __int64);

void BSResource_RegisterArchiveRetainFileNameList(__int64 apNameTextList)
{
    __int64 v1001;
    {
      __int64 v_lh1;
      v1001 = (__int64)((__int64)&v_lh1);
    }
    BSResource_TraverseNameTextList_lambda_31941621((__int64)((__int64)(apNameTextList)), (__int64)(v1001));
    return;
}
}   // namespace ns_BSResource_RegisterArchiveRetainFileNameList

// @f4 0x141b6f440  bsresource/BSResourceArchive2.cpp:1917
namespace ns_BSResource_Archive2_StreamOpenedEvent_ctor {
// src: PC_PDB_2019 0x141b6f440
class BSFixedString {
public:
    BSFixedString(BSFixedString&& arString);
    void* pData;
};

namespace BSResource {
namespace Archive2 {

// src: PC_PDB_2019 0x141b6f440
class StreamOpenedEvent {
public:
    StreamOpenedEvent(BSFixedString&& amStreamName, BSFixedString&& amSourceName, unsigned __int64 aStartOffset,
                      unsigned int aSizeInArchive);

    const BSFixedString StreamName;
    const BSFixedString SourceName;
    const unsigned __int64 StartOffset;
    const unsigned int SizeInArchive;
};

StreamOpenedEvent::StreamOpenedEvent(BSFixedString&& amStreamName, BSFixedString&& amSourceName,
                                     unsigned __int64 aStartOffset, unsigned int aSizeInArchive)
    : StreamName(static_cast<BSFixedString&&>(amStreamName)),
      SourceName(static_cast<BSFixedString&&>(amSourceName)),
      StartOffset(aStartOffset),
      SizeInArchive(aSizeInArchive)
{
}

}
}
}   // namespace ns_BSResource_Archive2_StreamOpenedEvent_ctor

// @f4 0x141b6f490  bsresource/BSResourceArchive2.cpp:1920
namespace ns_BSResource_Archive2_StreamOpenedEvent_dtor {
struct StreamOpenedEvent {
    uint8_t pad0[0x8];
    uintptr_t vtable;
};

void BSFixedString_dtor(StreamOpenedEvent* obj);

void BSResource_Archive2_StreamOpenedEvent_dtor(StreamOpenedEvent* obj)
{
    BSFixedString_dtor(reinterpret_cast<StreamOpenedEvent*>(reinterpret_cast<uintptr_t>(obj) + 8));
    BSFixedString_dtor(obj);
}
}   // namespace ns_BSResource_Archive2_StreamOpenedEvent_dtor

// @f4 0x141b6f5f0  bsresource/BSResourceArchive2.cpp:409
namespace ns_BSResource_Archive2_DataReader_Reset {
struct BSTSmartPointerIntrusiveRefCount;

template <class T, class Policy>
class BSTSmartPointer {
public:
    T* ptr;
};

namespace BSResource {

enum ErrorCode {
    kErrorSuccess = 0,
    kErrorGeneric = 1,
};

class Stream;

namespace Archive2 {

class DataReader {
public:
    struct DataLoader {
        unsigned char reserved[0x10];
        const void* readBegin;
        const void* readPos;
        const void* writeEnd;
        const void* bufferEnd;
    };

    struct StringLoader {
        unsigned char reserved0[0x10];
        const void* readBegin;
        const void* readPos;
        const void* writeEnd;
        const void* bufferEnd;
        unsigned char reserved1[0x108];
        uint32_t stringCount;
        uint16_t stringFlags;

        ErrorCode NextString(const BSTSmartPointer<Stream, BSTSmartPointerIntrusiveRefCount>& stream);
    };

    BSTSmartPointer<Stream, BSTSmartPointerIntrusiveRefCount> spStream;
    DataLoader* pDataLoader;
    StringLoader* pStringLoader;
    uint32_t TotalFiles;

    // src: PC_PDB_2019 0x141b6f5f0
    ErrorCode Reset() const;
};

// src: PC_PDB_2019 0x141b6f5f0
ErrorCode DataReader::Reset() const
{
    DataLoader* loader = pDataLoader;
    loader->writeEnd = loader->bufferEnd;
    loader->readPos = loader->readBegin;
    StringLoader* strings = pStringLoader;
    if (strings) {
        strings->writeEnd = strings->bufferEnd;
        strings->readPos = strings->readBegin;
        strings->stringCount = 0;
        strings->stringFlags = 0;
        return strings->NextString(spStream);
    }
    return kErrorSuccess;
}

} // namespace Archive2
} // namespace BSResource
}   // namespace ns_BSResource_Archive2_DataReader_Reset

// @f4 0x141b6f640  bsresource/BSResourceArchive2.cpp:386
namespace ns_BSResource_Archive2_DataReader_GetData {
void* BSResource_Archive2_DataReader_DataLoader_GetData(void* owner, void* object, void* a, void* b);

struct DataReader {
    void* spStream;   // 00
    void* owner;   // 08
    void* GetData(void* a, void* b);
};

// src: reasoned; BSResource_Archive2_DataReader_DataLoader_GetData on the owner with this object and the two values. Name unknown.
void* DataReader::GetData(void* apBuffer, void* aSize)
{
    return BSResource_Archive2_DataReader_DataLoader_GetData(owner, this, apBuffer, aSize);
}
}   // namespace ns_BSResource_Archive2_DataReader_GetData

// @f4 0x141b6f660  bsresource/BSResourceArchive2.cpp:393
namespace ns_BSResource_Archive2_DataReader_NextString {
int BSResource_Archive2_DataReader_StringLoader_NextString(void* resource, void* object);

struct DataReader {
    void* unk00;      // 00
    void* unk08;      // 08
    void* resource;   // 10
    int NextString();
};

// src: reasoned; BSResource_Archive2_DataReader_StringLoader_NextString on the resource with this object, or 8 without a resource. Name unknown.
int DataReader::NextString()
{
    void* resource = this->resource;
    if (resource) {
        return BSResource_Archive2_DataReader_StringLoader_NextString(resource, this);
    }
    return BSResource::EC_UNSUPPORTED;
}
}   // namespace ns_BSResource_Archive2_DataReader_NextString

// @f4 0x141b6f680  bsresource/BSResourceArchive2.cpp:399
namespace ns_BSResource_Archive2_DataReader_QCurrentString {
// src: reasoned name
struct Member {
    char unknown000[1];
};

// The part's member at +0x30.  src: reasoned name
struct StringLoader {
    char unknown000[0x30];
    Member member;
};

// An object with an optional part at +0x10.  src: reasoned name
struct DataReader {
    char unknown000[0x10];
    StringLoader* part;

    Member* BSResource_Archive2_DataReader_QCurrentString() const;
};

// The part's member, or the default when there is no part.
Member* DataReader::BSResource_Archive2_DataReader_QCurrentString() const
{
    return part ? &part->member : 0;
}
}   // namespace ns_BSResource_Archive2_DataReader_QCurrentString

// @f4 0x141b6f6a0  bsresource/BSResourceArchive2.cpp:404
namespace ns_BSResource_Archive2_DataReader_QCurrentStringLength {
// src: reasoned; the resource keeps a 16-bit value at +0x13c
struct StringLoader {
    char unk000[0x13c];
    unsigned short value;  // 13c
};

struct DataReader {
    void* unk00;                   // 00
    void* unk08;                   // 08
    StringLoader* resource;  // 10
    unsigned int QCurrentStringLength() const;
};

// src: reasoned; the resource 16-bit value, or 0 without a resource. Name unknown.
unsigned int DataReader::QCurrentStringLength() const
{
    StringLoader* resource = this->resource;
    return resource ? resource->value : 0;
}
}   // namespace ns_BSResource_Archive2_DataReader_QCurrentStringLength

// @f4 0x141b702e0  bsresource/BSResourceArchive2.cpp:424
namespace ns_BSResource_Archive2_RegisteredEvent_ctor {
// Constructs a record by taking over `data` (an owned pointer and a three-field buffer; the source is left empty),
// initialising the part at +0x20 from `owner` (BSResource_ID_ctor_char_BSResourceID), and storing `owner` and the two values. Real names
// unknown.

struct OwnedPointer
{
    OwnedPointer(OwnedPointer&& other) : pointer(other.pointer) { other.pointer = 0; }

    void* pointer;
};

struct Buffer
{
    Buffer(Buffer&& other) : data(other.data), end(other.end), count(other.count)
    {
        other.data = 0;
        other.end = 0;
        other.count = 0;
    }

    void* data;       // 00
    void* end;        // 08
    uint32_t count;   // 10
};

struct Data
{
    Data(Data&& other) : owned(static_cast<OwnedPointer&&>(other.owned)),
                                           buffer(static_cast<Buffer&&>(other.buffer))
    {
    }

    OwnedPointer owned;   // 00
    Buffer buffer;        // 08
};

struct Owner;

struct Link
{
    void BSResource_ID_ctor_char_BSResourceID(Owner* owner);

    void* unk00;   // 00
    void* unk08;   // 08
};

struct Record
{
    Record(Data&& source, Owner* owner, int32_t first, int32_t second);

    Data data;        // 00
    Link link;        // 20
    Owner* owner;     // 30
    int32_t first;             // 38
    int32_t second;            // 3c
};

Record::Record(Data&& amReader, Owner* apNameText, int32_t aContentsFormat, int32_t aFileCount)
    : data(static_cast<Data&&>(amReader))
{
    link.BSResource_ID_ctor_char_BSResourceID(apNameText);
    this->owner = apNameText;
    this->first = aContentsFormat;
    this->second = aFileCount;
}
}   // namespace ns_BSResource_Archive2_RegisteredEvent_ctor

// @f4 0x141b70360  bsresource/BSResourceArchive2.cpp:1071
namespace ns_BSResource_Archive2_InitSDM {
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_Archive2[];
extern void* BSTSingletonSDMBase_pinstanceS_Archive2;
void* BSResource_Archive2_Manager_ctor(void*);

void BSResource_Archive2_InitSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_Archive2 == 0)
    {
        BSTSingletonSDMBase_pinstanceS_Archive2 = BSResource_Archive2_Manager_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_Archive2);
    }
}
}   // namespace ns_BSResource_Archive2_InitSDM

// @f4 0x141b70390  bsresource/BSResourceArchive2.cpp:1076
namespace ns_BSResource_Archive2_KillSDM {
// src: RTTI - the callee references MemoryCacheLocation@Manager@Archive2@BSResource, and the
// neighbouring singletons in this module use the "Kill..." naming (BSResource::SDirectory2).
extern "C" {
    extern void* BSTSingletonSDMBase_pinstanceS_Archive2;
    void BSResource_Archive2_Manager_dtor(void* manager);
}

// Destroys the Archive2 resource manager singleton, if it is live, and clears its slot.
void KillArchive2ResourceManager()
{
    void* manager = BSTSingletonSDMBase_pinstanceS_Archive2;
    if (manager)
    {
        BSResource_Archive2_Manager_dtor(manager);
        BSTSingletonSDMBase_pinstanceS_Archive2 = nullptr;
    }
}
}   // namespace ns_BSResource_Archive2_KillSDM

// @f4 0x141b70490  bsresource/BSResourceArchive2.cpp:1458
namespace ns_BSResource_Archive2_ReaderStream_dtor {
extern "C" void BSFixedString_dtor(void* self);
extern "C" void* BSResource_Archive2_ReaderStream_vftable;
extern "C" void* BSResource_StreamBase_vftable;

struct ReaderStream {
    void* vtable;
    uint8_t unk08[8];
    void* unk10;
    uint8_t unk18[0x10];
    void* unk28;
};

struct RefCounted {
    void* vtable;
    uint8_t unk08[4];
    volatile long refCount;
};

extern "C" void BSResource_Archive2_ReaderStream_dtor(ReaderStream* self)
{
    self->vtable = &BSResource_Archive2_ReaderStream_vftable;
    BSFixedString_dtor(&self->unk28);
    RefCounted* rc = static_cast<RefCounted*>(self->unk10);
    if (rc != nullptr) {
        long eax = rc->refCount;
        long edx;
        long r8d;
        do {
            edx = eax;
            r8d = eax - 0x1000;
            eax = _InterlockedCompareExchange(&rc->refCount, r8d, eax);
        } while (eax != edx);
        if ((r8d & 0xfffff000) == 0) {
            void** vtbl = *reinterpret_cast<void***>(rc);
            reinterpret_cast<void(*)(void*, int)>(vtbl[0])(rc, 1);
        }
    }
    self->vtable = &BSResource_StreamBase_vftable;
}
}   // namespace ns_BSResource_Archive2_ReaderStream_dtor

// @f4 0x141b70500  bsresource/BSResourceArchive2.cpp:1454
namespace ns_BSResource_Archive2_ReaderStream_ctor_BSResourceArchive2 {
extern const void* BSResource_StreamBase_vftable[];
extern const void* BSResource_Archive2_ReaderStream_vftable[];

struct ArchiveRecord
{
    const void* dispatch;
    uint32_t recordIndex;
    long referenceFlags;

    void AddReference()
    {
        long observed = referenceFlags;
        long expected;
        do
        {
            expected = observed;
            observed = _InterlockedCompareExchange(&referenceFlags, expected + 0x1000, expected);
        } while (observed != expected);
    }
};

struct SharedName;
struct StreamBase
{
    const void* dispatch;
    uint32_t length;
    uint32_t flags;

    void CopyFrom(const StreamBase& source)
    {
        dispatch = BSResource_StreamBase_vftable;
        length = source.length;
        flags = source.flags & 1;
    }
};

struct ReaderStream : StreamBase
{
    ArchiveRecord* record;
    void* readBuffer;
    uint64_t fileOffset;
    SharedName* name;
    uint32_t position;
    uint32_t packedSize;
    uint32_t unpackedSize;
    uint32_t formatFlags;
};

void BSFixedString_ctor_2(SharedName** name, SharedName* const* source);

ReaderStream* BSResource_Archive2_ReaderStream_ctor(ReaderStream* stream, const ReaderStream& arRhs)
{
    stream->CopyFrom(arRhs);
    stream->dispatch = BSResource_Archive2_ReaderStream_vftable;
    stream->record = arRhs.record;
    ArchiveRecord* record = arRhs.record;
    if (record)
        record->AddReference();
    stream->readBuffer = 0;
    stream->fileOffset = arRhs.fileOffset;
    BSFixedString_ctor_2(&stream->name, &arRhs.name);
    stream->position = 0;
    stream->packedSize = arRhs.packedSize;
    stream->unpackedSize = arRhs.unpackedSize;
    stream->formatFlags = arRhs.formatFlags & 0x23ff;
    return stream;
}
}   // namespace ns_BSResource_Archive2_ReaderStream_ctor_BSResourceArchive2

// @f4 0x141b705c0  bsresource/BSResourceArchive2.cpp:1466
namespace ns_BSResource_Archive2_ReaderStream_DoClone {
// BSResource::Archive2::ReaderStream::DoClone  // src: PDB 1.10.155

extern "C" unsigned char MemoryManager_Instance_cbuffer[];
extern "C" unsigned int MemoryManager_Instance_uiinitFence;

void* MemoryManager_Allocate(void* cbuffer, uint32_t size, uint32_t alignment, bool alignmentRequired);
void MemoryManager_UpdateInitState(void* cbuffer, void* initFence);
void* BSResource_Archive2_ReaderStream_ctor(void* dst, void* src);
void BSTSmartPointer_operator_assign_BGSLocalizedString(void* result, void* stream);

void BSResource_Archive2_ReaderStream_DoClone(void* self, void* arspResult)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* clone = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x40, 0, false);
    if (clone != nullptr)
        clone = BSResource_Archive2_ReaderStream_ctor(clone, self);
    BSTSmartPointer_operator_assign_BGSLocalizedString(arspResult, clone);
}
}   // namespace ns_BSResource_Archive2_ReaderStream_DoClone

// @f4 0x141b70630  bsresource/BSResourceArchive2.cpp:1577
namespace ns_BSResource_Archive2_ReaderStream_DoOpen {
// src: PC_PDB_2019 0x141b70630

namespace BSResource {
enum ErrorCode {
    kNone = 0,
    kUnsupported = 8
};

class Stream {
public:
    virtual ~Stream();
    virtual ErrorCode DoClone(Stream** apOut);
    virtual ErrorCode DoStat(void* apInfo);
    virtual ErrorCode DoGetName(void* apName);
    virtual ErrorCode DoSeek(uint64_t aOffset);
    virtual ErrorCode DoTell(uint64_t* apOffset);
    virtual ErrorCode DoFlush();
    virtual ErrorCode DoRead(void* apBuffer, uint64_t aSize, uint64_t aOffset, uint64_t* apRead);

    uint32_t uiSize;
    uint32_t uiFlags;
};

namespace Archive2 {
class ReaderStream : public Stream {
public:
    virtual ErrorCode DoOpen();

    Stream* spSource;
    void* pContext;
    uint64_t StartOffset;
    void* Name;
    uint32_t CurrentRelativeOffset;
    uint32_t CompressedSize;
    uint32_t UncompressedSize;
    uint32_t Flags;

private:
    __forceinline ErrorCode ReadSource(void* apBuffer, uint64_t aSize, uint64_t aOffset, uint64_t* apRead)
    {
        ErrorCode eResult = kUnsupported;
        if (!(spSource->uiFlags & 1))
            eResult = spSource->DoRead(apBuffer, aSize, aOffset, apRead);
        return eResult;
    }
    __forceinline ErrorCode ReadU32(Stream* apSource, uint32_t* apOut, uint64_t aOffset, uint64_t* apRead)
    {
        ErrorCode eResult = kUnsupported;
        if (!(apSource->uiFlags & 1))
            eResult = apSource->DoRead(apOut, 4, aOffset, apRead);
        return eResult;
    }
    ErrorCode CreateStandardContext();
    ErrorCode CreatePlatformContext();
};
}
}

BSResource::ErrorCode BSResource::Archive2::ReaderStream::DoOpen()
{
    ErrorCode eErr = kNone;
    CurrentRelativeOffset = 0;
    if (Flags & 0x2000) {
        char cLength = 0;
        uint64_t uiRead = 0;
        Stream* pSource = spSource;
        if (pSource->uiFlags & 1)
            eErr = kUnsupported;
        else
            eErr = pSource->DoRead(&cLength, 1, StartOffset, &uiRead);
        CurrentRelativeOffset += cLength + 1;
        if (eErr)
            return eErr;
    }
    ErrorCode eRead = kUnsupported;
    uint32_t uiFlags2 = Flags;
    if (uiFlags2 & 0x100) {
        if (UncompressedSize == 0) {
            Stream* pSource = spSource;
            uint64_t uiOffset = CurrentRelativeOffset;
            uiOffset += StartOffset;
            uint64_t uiRead = 0;
            eRead = ReadU32(pSource, &UncompressedSize, uiOffset, &uiRead);
            CurrentRelativeOffset += 4;
            CompressedSize -= CurrentRelativeOffset;
            uiSize = UncompressedSize;
            if (eRead)
                return eRead;
        }
        return CreateStandardContext();
    } else if (uiFlags2 & 0x200) {
        if (UncompressedSize == 0) {
            Stream* pSource = spSource;
            uint64_t uiOffset = CurrentRelativeOffset;
            uiOffset += StartOffset;
            uint64_t uiRead = 0;
            eRead = ReadU32(pSource, &UncompressedSize, uiOffset, &uiRead);
            CurrentRelativeOffset += 4;
            CompressedSize -= CurrentRelativeOffset;
            uiSize = UncompressedSize;
            if (eRead)
                return eRead;
        }
        eErr = CreatePlatformContext();
        if (eErr != kNone) {
            Flags &= ~0x200u;
            Flags |= 0x100;
            return CreateStandardContext();
        }
    }
    return eErr;
}
}   // namespace ns_BSResource_Archive2_ReaderStream_DoOpen

// @f4 0x141b707a0  bsresource/BSResourceArchive2.cpp:1737
namespace ns_BSResource_Archive2_ReaderStream_DoRead {
namespace BSResource {

// A stream that can be read at a given offset.
class AsyncStream {
public:
    virtual void Unknown0();
    virtual void Unknown1();
    virtual void Unknown2();
    virtual void Unknown3();
    virtual void Unknown4();
    virtual void Unknown5();
    virtual void Unknown6();
    virtual uint32_t ReadAt(void* buffer, uint64_t bytes, uint64_t offset, uint64_t& read);

    uint32_t unk08;
    uint8_t flags;
};

namespace Archive2 {

// Reads one file out of an archive.  src: RTTI (the class owning this virtual function)
class ReaderStream {
public:
    uint32_t DoRead(void* buffer, uint64_t bytes, uint64_t& read);
    uint32_t StandardRead(void* buffer, uint64_t bytes, uint64_t& read);
    uint32_t PlatformRead(void* buffer, uint64_t bytes, uint64_t& read);

    uint64_t unk00;
    uint64_t unk08;
    AsyncStream* source;
    uint64_t unk18;
    uint64_t startOffset;
    uint64_t unk28;
    uint32_t position;
    uint32_t unk34;
    uint32_t size;
    uint32_t flags;
};

// Reads from the file. Files stored in the two special forms (flag bits 8 and 9) go through their own readers;
// plain files are read straight from the archive at the file's offset. At the end of the file nothing is read and
// the result is 0; an unusable source gives 8.
uint32_t ReaderStream::DoRead(void* apBuffer, uint64_t aBytes, uint64_t& arRead)
{
    if (flags & 0x100) {
        return StandardRead(apBuffer, aBytes, arRead);
    }
    if (flags & 0x200) {
        return PlatformRead(apBuffer, aBytes, arRead);
    }
    if (position < size) {
        AsyncStream* stream = source;
        uint64_t offset = position + startOffset;
        uint32_t result;
        if (stream->flags & 1) {
            result = 8;
        } else {
            result = stream->ReadAt(apBuffer, aBytes, offset, arRead);
        }
        position += static_cast<uint32_t>(arRead);
        return result;
    }
    arRead = 0;
    return ::BSResource::EC_NONE;
}

}
}
}   // namespace ns_BSResource_Archive2_ReaderStream_DoRead

// @f4 0x141b708e0  bsresource/BSResourceArchive2.cpp:1764
namespace ns_BSResource_Archive2_ReaderStream_DoWrite {
// src: REASONED clears the output field and returns the constant result.
uint32_t ClearQwordOutputAt0AndReturn8(const void*, const void*, const void*, uint64_t* arWrite) {
    arWrite[0] = 0;
    return BSResource::EC_UNSUPPORTED;
}
}   // namespace ns_BSResource_Archive2_ReaderStream_DoWrite

// @f4 0x141b70900  bsresource/BSResourceArchive2.cpp:1850
namespace ns_BSResource_Archive2_ReaderStream_DoPrefetchAll {
// The result of a stream operation.  src: modding community (CommonLibF4 BSResource::ErrorCode)
enum ErrorCode {
    kNone = 0,
    kUnsupported = 8
};

// A resource stream: flags at 0xc (bit 0: unusable), slot 11 prefetches a range.  src: modding community (CommonLibF4 BSResource::StreamBase)
class Stream {
public:
    virtual ~Stream();
    virtual ErrorCode DoOpen();
    virtual void DoClose();
    virtual uint64_t DoGetKey() const;
    virtual ErrorCode DoGetInfo(void* info);
    virtual void DoClone(void* result) const;
    virtual ErrorCode DoRead(void* buffer, uint64_t bytes, uint64_t& read) const;
    virtual ErrorCode DoReadAt(void* buffer, uint64_t bytes, uint64_t offset, uint64_t& read) const;
    virtual ErrorCode DoWrite(const void* buffer, uint64_t bytes, uint64_t& written) const;
    virtual ErrorCode DoSeek(int64_t offset, uint32_t whence, uint64_t& position) const;
    virtual ErrorCode DoSetEndOfStream();
    virtual ErrorCode DoPrefetchAt(uint64_t bytes, uint64_t offset, uint32_t priority) const;

    uint32_t totalSize;
    uint32_t flags;
};

// A stream over a file inside an archive: its stream at 0x10, start offset at 0x20, sizes at 0x34/0x38, flags at 0x3c (0x300: compressed).  src: modding community (CommonLibF4 BSResource::Archive2::ReaderStream)
class ReaderStream : public Stream {
public:
    ErrorCode DoPrefetchAll(uint32_t priority) const;

    Stream* source;
    uint64_t unk18;
    uint64_t startOffset;
    uint64_t name;
    uint32_t currentRelativeOffset;
    uint32_t compressedSize;
    uint32_t uncompressedSize;
    uint32_t fileFlags;
};

// Prefetches the whole file from the archive: its stored (compressed or plain) bytes.  src: modding community (CommonLibF4 + Address Library)
ErrorCode ReaderStream::DoPrefetchAll(uint32_t aPriority) const
{
    uint32_t bytes = (fileFlags & 0x300) ? compressedSize : uncompressedSize;
    Stream* stream = source;
    if (stream->flags & 1) {
        return kUnsupported;
    }
    return stream->DoPrefetchAt(bytes, startOffset, aPriority);
}
}   // namespace ns_BSResource_Archive2_ReaderStream_DoPrefetchAll

// @f4 0x141b70940  bsresource/BSResourceArchive2.cpp:1636
namespace ns_BSResource_Archive2_ReaderStream_DoClose {
class ReaderStream;

void BSResource_Archive2_ReaderStream_DestroyStandardContext(ReaderStream* stream);
void BSResource_Archive2_ReaderStream_DestroyPlatformContext(ReaderStream* stream);

// A stream over a file inside an archive: its flags at 0x3c (0x100: zlib-compressed, 0x200: the other compression).  src: modding community (CommonLibF4 BSResource::Archive2::ReaderStream)
class ReaderStream {
public:
    void DoClose();

    char unk00[0x3c];
    uint32_t flags;
};

// Closes the archived file: frees the decompressor it used and clears the compression bits.  src: modding community (CommonLibF4 + Address Library)
void ReaderStream::DoClose()
{
    if (flags & 0x100) {
        BSResource_Archive2_ReaderStream_DestroyStandardContext(this);
    } else if (flags & 0x200) {
        BSResource_Archive2_ReaderStream_DestroyPlatformContext(this);
    }
    flags &= ~0x300;
}
}   // namespace ns_BSResource_Archive2_ReaderStream_DoClose

// @f4 0x141b70990  bsresource/BSResourceArchive2.cpp:1857
namespace ns_BSResource_Archive2_ReaderStream_DoGetName {
uint64_t BSFixedString_operator_assign(uint64_t, uint64_t);
uint64_t BSFixedString_QLength(uint64_t);

bool BSResource_Archive2_ReaderStream_DoGetName(uint64_t self, uint64_t arResult)
{
    BSFixedString_operator_assign(arResult, self + 0x28);
    const uint64_t callResult2 = BSFixedString_QLength(self + 0x28);
    return static_cast<uint32_t>(callResult2) != 0;
}
}   // namespace ns_BSResource_Archive2_ReaderStream_DoGetName

// @f4 0x141b70c80  bsresource/BSResourceArchive2.cpp:1869
namespace ns_BSResource_Archive2_ReaderStream_DoGetKey {
// A resource stream: slot 3 gives its key.  src: modding community (CommonLibF4 BSResource::StreamBase)
class StreamBase {
public:
    virtual ~StreamBase();
    virtual uint32_t DoOpen();
    virtual void DoClose();
    virtual uint64_t DoGetKey() const;

    uint32_t uiTotalSize;
    uint32_t uiFlags;
};

// A stream over a file inside an archive: the archive's stream at 0x10, the file's start offset at 0x20.  src: modding community (CommonLibF4 BSResource::Archive2::ReaderStream)
class ReaderStream : public StreamBase {
public:
    uint64_t DoGetKey() const;

    StreamBase* source;
    uint64_t unk18;
    uint64_t startOffset;
};

// The key of a file in an archive: the archive's key combined with the file's offset.  src: modding community (CommonLibF4 + Address Library)
uint64_t ReaderStream::DoGetKey() const
{
    return source->DoGetKey() | startOffset;
}
}   // namespace ns_BSResource_Archive2_ReaderStream_DoGetKey

// @f4 0x141b70cb0  bsresource/BSResourceArchive2.cpp:1907
namespace ns_BSResource_Archive2_ReaderStream_DoGetIsFromArchive {
namespace BSResource {
    namespace Archive2 {
        class ReaderStream;
    }
}

// src: RTTI (slot 19 of BSResource::Archive2::ReaderStream's vtable); the function's name is not known. It returns true.
bool BSResource_Archive2_ReaderStream_DoGetIsFromArchive(BSResource::Archive2::ReaderStream* object)
{
    return true;
}
}   // namespace ns_BSResource_Archive2_ReaderStream_DoGetIsFromArchive

// @f4 0x141b70ed0  bsresource/BSResourceArchive2.cpp:1655
namespace ns_BSResource_Archive2_ReaderStream_StandardRead {
struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefCount> class BSTSmartPointer
{
public:
    T* ptr;
};

namespace BSResource {

enum ErrorCode { kNone = 0, kUnknown = 1, kFailed = 3 };

class Stream
{
public:
    virtual ~Stream();
    unsigned int uiRefCount;
};

namespace Archive2 {

class ReaderStream : public Stream
{
public:
    class StandardContext
    {
    public:
        ErrorCode UpdateInput(const BSTSmartPointer<Stream, BSTSmartPointerIntrusiveRefCount>& arSource, unsigned __int64 aStartOffset, unsigned int& arOffset, unsigned int aFlags) throw();

        uint8_t* pNextIn;
        unsigned int uiAvailIn;
        unsigned int uiTotalIn;
        uint8_t* pNextOut;
        unsigned int uiAvailOut;
        unsigned int uiTotalOut;
        uint8_t unk020[0x68 - 0x20];
        uint8_t* pBuffer;
        uint8_t* pReadPos;
        uint8_t unk078[0x94 - 0x78];
        unsigned int uiBufferSize;
        unsigned int uiBuffered;
    };

    ErrorCode StandardRead(void* apBuffer, unsigned __int64 aBytes, unsigned __int64& arRead) const throw();

    BSTSmartPointer<Stream, BSTSmartPointerIntrusiveRefCount> spSource;
    StandardContext* pStandardCtx;
    const unsigned __int64 StartOffset;
    void* Name;
    unsigned int CurrentRelativeOffset;
    unsigned int CompressedSize;
    unsigned int UncompressedSize;
    unsigned int Flags;
};

}
}

extern "C" int inflate(BSResource::Archive2::ReaderStream::StandardContext* apStream, int aiFlush) throw();
extern "C" int inflateEnd(BSResource::Archive2::ReaderStream::StandardContext* apStream) throw();

// src: PC_PDB_2019 0x141b70ed0
BSResource::ErrorCode BSResource::Archive2::ReaderStream::StandardRead(void* apBuffer, unsigned __int64 aBytes, unsigned __int64& arRead) const throw()
{
    unsigned __int64 uiTotal = 0;
    ErrorCode eResult = kNone;
    unsigned char* pDest = static_cast<unsigned char*>(apBuffer);

    if (aBytes) {
    do {
        StandardContext* pCtx = pStandardCtx;
        if (pCtx->uiBuffered == 0) {
            eResult = pCtx->UpdateInput(spSource, StartOffset, const_cast<unsigned int&>(CurrentRelativeOffset), Flags & 0x1000);
            pCtx = pStandardCtx;
            if (pCtx->uiAvailIn != 0) {
                const unsigned int uiPrevOut = pCtx->uiTotalOut;
                pCtx->uiAvailOut = pCtx->uiBufferSize;
                pStandardCtx->pNextOut = pStandardCtx->pBuffer;
                pStandardCtx->pReadPos = pStandardCtx->pBuffer;
                const int iResult = inflate(pStandardCtx, 2);
                if (iResult == 0) {
                    pStandardCtx->uiBuffered = pStandardCtx->uiTotalOut - uiPrevOut;
                } else if (iResult == 1) {
                    pStandardCtx->uiBuffered = pStandardCtx->uiTotalOut - uiPrevOut;
                    inflateEnd(pStandardCtx);
                } else {
                    eResult = kFailed;
                }
            }
        }
        pCtx = pStandardCtx;
        const unsigned int uiBuffered = pCtx->uiBuffered;
        if (!uiBuffered)
            break;
        unsigned __int64 uiCount = uiBuffered;
        if (aBytes < uiCount)
            uiCount = aBytes;
        if (pDest) {
            memcpy_s(pDest, uiCount, pCtx->pReadPos, uiCount);
            pDest += uiCount;
        }
        pStandardCtx->pReadPos += uiCount;
        pStandardCtx->uiBuffered -= static_cast<unsigned int>(uiCount);
        uiTotal += static_cast<unsigned int>(uiCount);
        aBytes -= uiCount;
    } while (aBytes && eResult == kNone);
    arRead = uiTotal;
    } else {
    arRead = 0;
    }
    return eResult;
}
}   // namespace ns_BSResource_Archive2_ReaderStream_StandardRead

// @f4 0x141b71040  bsresource/BSResourceArchive2.cpp:1724
extern uint32_t BSResource_Archive2_ReaderStream_StandardRead(void *stream, uint32_t origin, uint64_t distance,
                              uint64_t *transferred);

// src: reasoned stream advance with a cumulative position output.
uint32_t AdvanceCountedStream(void *stream, uint64_t distance,
                              uint64_t *position) {
  uint64_t transferred = 0;
  uint32_t result = BSResource_Archive2_ReaderStream_StandardRead(stream, 0, distance, &transferred);
  uint8_t **context = reinterpret_cast<uint8_t **>(
      static_cast<uint8_t *>(stream) + 0x18);
  *reinterpret_cast<uint32_t *>(*context + 0xAC) +=
      static_cast<uint32_t>(transferred);
  *position = *reinterpret_cast<uint32_t *>(*context + 0xAC);
  return result;
}

// @f4 0x141b710a0  bsresource/BSResourceArchive2.cpp:1550
namespace ns_BSResource_Archive2_ReaderStream_DestroyStandardContext {
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
void inflateEnd_2(uint64_t);
void BSResource_ReadBuffer_Deallocate(uint64_t);
void MemoryManager_UpdateInitState(uint64_t, uint64_t);
uint64_t MemoryManager_GetThreadScrapHeap(uint64_t);
void ScrapHeap_Deallocate(uint64_t, uint64_t);
void MemoryManager_Deallocate(uint64_t, uint64_t, uint64_t);

void BSResource_Archive2_ReaderStream_DestroyStandardContext(int64_t self)

{
  uint64_t value1;

  inflateEnd_2((uint64_t)(*(uint64_t *)(self + 0x18)));
  if ((*(uint32_t *)(self + 0x3c) >> 10 & 1) != 0) {
    BSResource_ReadBuffer_Deallocate((uint64_t)(*(uint64_t *)(self + 0x18)));
    *(uint64_t *)(self + 0x18) = 0;
    return;
  }
  if ((*(uint32_t *)(self + 0x3c) >> 0xb & 1) != 0) {
    if (MemoryManager_Instance_uiinitFence != 2) {
      MemoryManager_UpdateInitState((uint64_t)(reinterpret_cast<uintptr_t>(MemoryManager_Instance_cbuffer)),(uint64_t)(reinterpret_cast<uintptr_t>(&MemoryManager_Instance_uiinitFence)));
    }
    value1 = MemoryManager_GetThreadScrapHeap((uint64_t)(reinterpret_cast<uintptr_t>(MemoryManager_Instance_cbuffer)));
    ScrapHeap_Deallocate((uint64_t)(value1),(uint64_t)(*(uint64_t *)(self + 0x18)));
    *(uint64_t *)(self + 0x18) = 0;
    return;
  }
  value1 = *(uint64_t *)(self + 0x18);
  if (MemoryManager_Instance_uiinitFence != 2) {
    MemoryManager_UpdateInitState((uint64_t)(reinterpret_cast<uintptr_t>(MemoryManager_Instance_cbuffer)),(uint64_t)(reinterpret_cast<uintptr_t>(&MemoryManager_Instance_uiinitFence)));
  }
  MemoryManager_Deallocate((uint64_t)(reinterpret_cast<uintptr_t>(MemoryManager_Instance_cbuffer)),(uint64_t)(value1),(uint64_t)(0));
  *(uint64_t *)(self + 0x18) = 0;
  return;
}
}   // namespace ns_BSResource_Archive2_ReaderStream_DestroyStandardContext

// @f4 0x141b714c0  bsresource/BSResourceArchive2.cpp:2366
namespace ns_BSResource_RegisterArchive2RegisteredEvent {
extern char* BSTSingletonSDMBase_pinstanceS_Archive2;

void* BSTEventSource_BSResource_Archive2_RegisteredEvent_RegisterSink(void* part, void* value);

// src: reasoned; BSTEventSource_BSResource_Archive2_RegisteredEvent_RegisterSink on the +0x1c68 part of the global manager with the value. Name unknown.
void* BSResource_RegisterArchive2RegisteredEvent(void* apSink)
{
    return BSTEventSource_BSResource_Archive2_RegisteredEvent_RegisterSink(BSTSingletonSDMBase_pinstanceS_Archive2 + 0x1c68, apSink);
}
}   // namespace ns_BSResource_RegisterArchive2RegisteredEvent

// @f4 0x141b714e0  bsresource/BSResourceArchive2.cpp:2372
namespace ns_BSResource_UnregisterArchive2RegisteredEvent {
extern char* BSTSingletonSDMBase_pinstanceS_Archive2;

void* BSTEventSource_BSResource_Archive2_RegisteredEvent_UnregisterSink(void* part, void* value);

// src: reasoned; BSTEventSource_BSResource_Archive2_RegisteredEvent_UnregisterSink on the +0x1c68 part of the global manager with the value. Name unknown.
void* BSResource_UnregisterArchive2RegisteredEvent(void* apSink)
{
    return BSTEventSource_BSResource_Archive2_RegisteredEvent_UnregisterSink(BSTSingletonSDMBase_pinstanceS_Archive2 + 0x1c68, apSink);
}
}   // namespace ns_BSResource_UnregisterArchive2RegisteredEvent

// @f4 0x141b71500  bsresource/BSResourceArchive2.cpp:2407
extern "C" {
    extern uint64_t BSTSingletonSDMBase_pinstanceS_Archive2;
    extern void BSTEventSource_BSResource_Archive2_StreamOpenedEvent_RegisterSink(uint64_t rcx, uint64_t rdx);
}

void BSResource_RegisterArchiveStreamOpenedEventSink(uint64_t rcx, uint64_t rdx) {
    uint64_t baseAddress = BSTSingletonSDMBase_pinstanceS_Archive2;
    uint64_t targetAddress = baseAddress + 0x1d18;

    BSTEventSource_BSResource_Archive2_StreamOpenedEvent_RegisterSink(targetAddress, rcx);
}

// @f4 0x141b71520  bsresource/BSResourceArchive2.cpp:2413
namespace ns_BSResource_UnregisterArchiveStreamOpenedEventSink {
extern "C" {
    extern uint64_t BSTSingletonSDMBase_pinstanceS_Archive2;
    extern void BSTEventSource_BSResource_Archive2_StreamOpenedEvent_UnregisterSink(uint64_t rcx, uint64_t rdx);
}

void BSResource_UnregisterArchiveStreamOpenedEventSink(uint64_t apSink, uint64_t rdx) {
    uint64_t baseAddress = BSTSingletonSDMBase_pinstanceS_Archive2;
    uint64_t targetAddress = baseAddress + 0x1d18;

    BSTEventSource_BSResource_Archive2_StreamOpenedEvent_UnregisterSink(targetAddress, apSink);
}
}   // namespace ns_BSResource_UnregisterArchiveStreamOpenedEventSink

// @f4 0x141b71540  bsresource/BSResourceArchive2.cpp:2426
// Does nothing (an empty override or callback).
void BSResource_NotifyExternalStreamOpened()
{
}

// @f4 0x141b71550  bsresource/BSResourceArchive2.cpp:2436
namespace ns_BSResource_RegisterClearArchiveRegistryEventSink {
extern char* BSTSingletonSDMBase_pinstanceS_Archive2;

void* BSTEventSource_BSResource_Archive2_ClearRegistryEvent_RegisterSink(void* part, void* value);

// src: reasoned; BSTEventSource_BSResource_Archive2_ClearRegistryEvent_RegisterSink on the +0x1d70 part of the global manager with the value. Name unknown.
void* BSResource_RegisterClearArchiveRegistryEventSink(void* apSink)
{
    return BSTEventSource_BSResource_Archive2_ClearRegistryEvent_RegisterSink(BSTSingletonSDMBase_pinstanceS_Archive2 + 0x1d70, apSink);
}
}   // namespace ns_BSResource_RegisterClearArchiveRegistryEventSink

// @f4 0x141b71570  bsresource/BSResourceArchive2.cpp:2442
namespace ns_BSResource_UnregisterClearArchiveRegistryEventSink {
extern "C" {
    extern uint64_t BSTSingletonSDMBase_pinstanceS_Archive2;
    extern void BSTEventSource_BSResource_Archive2_ClearRegistryEvent_UnregisterSink(void* rcx, void* rdx);
}

void BSResource_UnregisterClearArchiveRegistryEventSink(void* apSink, void* rdx) {
    uint64_t baseAddress = BSTSingletonSDMBase_pinstanceS_Archive2;
    void* targetRcx = (void*)(baseAddress + 0x1d70);
    void* targetRdx = apSink;

    BSTEventSource_BSResource_Archive2_ClearRegistryEvent_UnregisterSink(targetRcx, targetRdx);
}
}   // namespace ns_BSResource_UnregisterClearArchiveRegistryEventSink

// @f4 0x141b71590  bsresource/BSResourceArchive2.cpp:2448
extern "C" {
    extern uint64_t BSTSingletonSDMBase_pinstanceS_Archive2;
    extern void BSTEventSource_BSResource_Archive2_ClearRegistryEvent_Notify(void* rcx, void* rdx);
}

void BSResource_NotifyClearArchiveRegistry(void* rcx, void* rdx) {
    uint64_t baseAddress = BSTSingletonSDMBase_pinstanceS_Archive2;
    void* targetRcx = (void*)(baseAddress + 0x1d70);
    void* targetRdx = rcx;

    BSTEventSource_BSResource_Archive2_ClearRegistryEvent_Notify(targetRcx, targetRdx);
}

// @f4 0x141b715b0  bsresource/BSResourceArchive2.cpp:2453
namespace ns_UnitTestBSResourceArchive {
// Does nothing (an empty override or callback).
void UnitTestBSResourceArchive()
{
}
}   // namespace ns_UnitTestBSResourceArchive

// @f4 0x141b715c0  bsresource/BSResourceArchive2.cpp:1989
// src: reasoned; takes the held pointer out, leaving null (a release). Name unknown.
void* BSResource_SDirectory2_HandlePolicy_Acquire(void** slot)
{
    void* value = *slot;
    *slot = 0;
    return value;
}

// @f4 0x141b715e0  bsresource/BSResourceArchive2.cpp:1997
namespace ns_BSResource_SDirectory2_HandlePolicy_ReleaseReader {
// One 16-byte slot of the first table; only its first pointer is cleared.
// src: reasoned name
struct Slot {
    void* m_pValue;  // +0x00
    uint64_t m_pad08;
};

// The object whose two parallel tables are cleared.  src: reasoned name
struct TableOwner {
    uint8_t m_pad000[0x08];
    Slot m_slots[15];        // +0x008 .. +0x0f8
    uint8_t m_pad0f8[0x08];
    uint32_t m_flags[16];    // +0x100 .. +0x140
    uint32_t m_count140;     // +0x140
    uint8_t m_pad144[0x2c];
    void* m_field170;        // +0x170
};

// Releases the owner's bookkeeping state.  src: reasoned name
extern "C" void BSReadWriteLock_UnlockRead(void* object);

// Clears every used slot and flag, then releases the owner's state.
// src: reasoned name
void ClearTables(TableOwner* apPtr)
{
    if (apPtr == NULL)
        return;

    uint32_t count = apPtr->m_count140;
    if (count != 0) {
        uint32_t i = count - 1;
        do {
            apPtr->m_slots[i].m_pValue = NULL;
            apPtr->m_flags[i] = 0;
        } while (i-- != 0);
        apPtr->m_count140 = 0;
    }

    BSReadWriteLock_UnlockRead((char*)apPtr->m_field170 + 0x1c58);
}
}   // namespace ns_BSResource_SDirectory2_HandlePolicy_ReleaseReader

// @f4 0x141b71640  bsresource/BSResourceArchive2.cpp:2007
namespace ns_BSResource_SDirectory2_HandlePolicy_ReleaseWriter {
extern "C" void BSReadWriteLock_UnlockWrite(void* self);

struct Cursor {
    uint8_t unk00[0x100];
    uint32_t unk100[0x10];
    uint32_t count140;
    uint8_t unk144[0x2c];
    void* ptr170;
};

extern "C" void BSResource_SDirectory2_HandlePolicy_ReleaseWriter(Cursor* apPtr)
{
    if (apPtr == nullptr) {
        return;
    }
    uint32_t count = apPtr->count140;
    if (count != 0) {
        uint32_t i = count - 1;
        do {
            uint64_t idx = static_cast<uint64_t>(i) * 2;
            *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(apPtr) + idx * 8 + 8) = 0;
            apPtr->unk100[i] = 0;
            uint32_t prev = i;
            --i;
            if (prev == 0) {
                break;
            }
        } while (true);
        apPtr->count140 = 0;
    }
    BSReadWriteLock_UnlockWrite(reinterpret_cast<uint8_t*>(apPtr->ptr170) + 0x1c58);
}
}   // namespace ns_BSResource_SDirectory2_HandlePolicy_ReleaseWriter

// @f4 0x141b716a0  bsresource/BSResourceArchive2.cpp:2081
namespace ns_BSResource_SDirectory2_InitSDM {
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_SDirectory2[];
extern void* BSTSingletonSDMBase_pinstanceS_SDirectory2;
void* BSResource_SDirectory2_ThreadCursor_ctor(void*);

void BSResource_SDirectory2_InitSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_SDirectory2 == 0)
    {
        BSTSingletonSDMBase_pinstanceS_SDirectory2 = BSResource_SDirectory2_ThreadCursor_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_SDirectory2);
    }
}
}   // namespace ns_BSResource_SDirectory2_InitSDM

// @f4 0x141b716d0  bsresource/BSResourceArchive2.cpp:2086
namespace ns_BSResource_SDirectory2_KillSDM {
class ThreadCursor {
public:
    virtual void Destroy(bool releaseStorage);
};
extern ThreadCursor* BSTSingletonSDMBase_pinstanceS_SDirectory2;

// src: REASONED; Runs the virtual destructor and clears the static pointer.
void BSResource_SDirectory2_KillSDM() {
    if (BSTSingletonSDMBase_pinstanceS_SDirectory2) {
        BSTSingletonSDMBase_pinstanceS_SDirectory2->Destroy(false);
        BSTSingletonSDMBase_pinstanceS_SDirectory2 = nullptr;
    }
}
}   // namespace ns_BSResource_SDirectory2_KillSDM

// @f4 0x141b71700  bsresource/BSResourceArchive2.cpp:2091
namespace ns_BSResource_SDirectory2_GetReader {
extern "C" void* BSTSingletonSDMBase_pinstanceS_SDirectory2;
extern "C" void* BSResource_SDirectory2_ThreadCursor_GetCursor(void* self);
extern "C" void BSReadWriteLock_LockForRead(void* self);

extern "C" void* BSResource_SDirectory2_GetReader(void* result)
{
    void* obj = BSResource_SDirectory2_ThreadCursor_GetCursor(BSTSingletonSDMBase_pinstanceS_SDirectory2);
    void* inner = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(obj) + 0x170);
    BSReadWriteLock_LockForRead(reinterpret_cast<uint8_t*>(inner) + 0x1C58);
    *reinterpret_cast<void**>(result) = obj;
    return result;
}
}   // namespace ns_BSResource_SDirectory2_GetReader

// @f4 0x141b71750  bsresource/BSResourceArchive2.cpp:2098
namespace ns_BSResource_SDirectory2_GetWriter {
// Global owner of the physics world.  src: reasoned name
extern "C" void* BSTSingletonSDMBase_pinstanceS_SDirectory2;

// Returns the world object of the given owner.  src: reasoned name
void* BSResource_SDirectory2_ThreadCursor_GetCursor(void* owner);

// Marks a region of the world's collision data.  src: reasoned name
void BSReadWriteLock_LockForWrite(void* region);

// World object.  src: reasoned name
struct World {
    char pad000[0x170];
    void* collision;    // +0x170
};

// Stores the world object in the caller's slot and returns it.  src: reasoned name
World** BSResource_SDirectory2_GetWriter(World** out)
{
    World* world = (World*)BSResource_SDirectory2_ThreadCursor_GetCursor(BSTSingletonSDMBase_pinstanceS_SDirectory2);
    BSReadWriteLock_LockForWrite((char*)world->collision + 0x1c58);
    *out = world;
    return out;
}
}   // namespace ns_BSResource_SDirectory2_GetWriter

// @f4 0x141b71d90  bsresource/BSResourceArchive2.cpp:2178
namespace ns_BSResource_SDirectory2_Retrieve_Cursor_ID_Stream {
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer;

namespace BSResource {
class Stream;
struct ID {
    uint32_t file;
    uint32_t ext;
    uint32_t dir;
};
}

namespace BSBTreeFile {
template <class Entry, class Key, unsigned PageSize> struct PGFSEDL {
    typedef Entry EntryType;
    typedef Key KeyType;

    struct LeafNode {
        const Entry* Entries() const { return reinterpret_cast<const Entry*>(this); }

        uint32_t Count() const {
            return *reinterpret_cast<const uint32_t*>(reinterpret_cast<const uint8_t*>(this) + PageSize - sizeof(uint32_t)) &
                   0x7fffffffu;
        }
    };

    static bool GetAt(const LeafNode* leaf, uint32_t index, const Entry*& entry) {
        const bool inRange = index < leaf->Count();
        if (inRange)
            entry = leaf->Entries() + index;
        return inRange;
    }
};

template <class Pager, class Format, unsigned MaxDepth> class BPTree {
public:
    struct PageHandle {
        void* page;
        uintptr_t id;
    };

    struct Cursor {
        PageHandle path[MaxDepth];
        uint32_t indices[MaxDepth];
        uint32_t depth;
    };

    bool CursorGoto(Cursor& cursor, const typename Format::KeyType& key) const;

    bool CursorGetAt(const Cursor& cursor, typename Format::EntryType& entry) const {
        if (cursor.depth != depth)
            return false;
        const uint32_t level = depth - 1;
        const typename Format::LeafNode* leaf = static_cast<const typename Format::LeafNode*>(cursor.path[level].page);
        const typename Format::EntryType* found;
        if (Format::GetAt(leaf, cursor.indices[level], found)) {
            entry = *found;
            return true;
        }
        return false;
    }

private:
    Pager* pager;
    PageHandle root;
    uint32_t entryCount;
    uint32_t depth;
};
}

namespace BSResource {
namespace Archive2 {
class Index {
public:
    class Pager;
    class Entry {
        ID id;
        uint8_t dataFileIndex;
        uint8_t dataFlags;
        uint16_t archiveType;
        union {
            struct {
                uint64_t location;
                const char* name;
            } loose;
            struct {
                uint64_t offset;
                uint32_t compressedSize;
                uint32_t uncompressedSize;
            } packed;
        } data;
        BSFixedString name;

    public:
        const Entry& operator=(const Entry& other);
    };

    typedef BSBTreeFile::PGFSEDL<Entry, ID, 4096> PageFormat;
    typedef BSBTreeFile::BPTree<Pager, PageFormat, 16> Tree;

    const Tree& GetTree() const {
        return *reinterpret_cast<const Tree*>(reinterpret_cast<const uint8_t*>(this) + 0x1c38);
    }
};
static_assert(sizeof(Index::Entry) == 0x28, "archive index leaf entry stride");
}

namespace SDirectory2 {
class Cursor {
public:
    Archive2::Index::Tree::Cursor& TreeCursor() { return cursor; }
    Archive2::Index::Entry& CurrentEntry() { return entry; }
    const Archive2::Index& GetIndex() const { return *index; }

private:
    Archive2::Index::Tree::Cursor cursor;
    Archive2::Index::Entry entry;
    Archive2::Index* index;
};

bool Retrieve(Cursor& cursor, BSTSmartPointer<Stream>& stream);

// src: PC_PDB_2019 0x141b71d90
bool Retrieve(Cursor& arCursor, const ID& arID, BSTSmartPointer<Stream>& arspStream)
{
    bool found = arCursor.GetIndex().GetTree().CursorGoto(arCursor.TreeCursor(), arID);
    if (found) {
        arCursor.GetIndex().GetTree().CursorGetAt(arCursor.TreeCursor(), arCursor.CurrentEntry());
        found = Retrieve(arCursor, arspStream);
    }
    return found;
}
}
}
}   // namespace ns_BSResource_SDirectory2_Retrieve_Cursor_ID_Stream

// @f4 0x141b71e30  bsresource/BSResourceArchive2.cpp:2234
namespace ns_BSResource_SDirectory2_Retrieve_ID_AsyncStream {
// BSResource::SDirectory2::Retrieve  // src: PDB 1.10.155

namespace BSResource {

struct ID;
class AsyncStream;
template <class T> class StreamPtr;

namespace Archive2 {

namespace Index {

class Entry {
public:
    const Entry& operator=(const Entry& other);
    void* m_handle;
    unsigned char m_data[32];
};

class Pager;

} // namespace Index
} // namespace Archive2
} // namespace BSResource

namespace BSBTreeFile {

template <class TValue, class TKey, int TSize>
struct PGFSEDL;

template <class TPager, class TPage, int TMaxDepth>
struct BPTree {
    struct Cursor {};
    unsigned char m_pad[0x1c];
    unsigned int m_index;
    bool CursorGoto(Cursor& cursor, const BSResource::ID& key) const;
};

} // namespace BSBTreeFile

namespace BSResource { namespace Archive2 {

class BSBTreeFileHolder {
public:
    unsigned char m_pad[0x1c38];
    BSBTreeFile::BPTree<Index::Pager, BSBTreeFile::PGFSEDL<Index::Entry, ID, 4096>, 16> m_tree;
};

class ReaderStream : public BSBTreeFile::BPTree<Index::Pager, BSBTreeFile::PGFSEDL<Index::Entry, ID, 4096>, 16>::Cursor {
public:
    bool OpenAsyncReader(StreamPtr<AsyncStream>& stream);
};

}} // namespace BSResource::Archive2

namespace {

struct Page {
    BSResource::Archive2::Index::Entry m_entries[102];
    unsigned char m_gap[0xc];
    unsigned int m_flags;
};

struct PageRef {
    Page* m_page;
    unsigned int m_count;
    unsigned int m_pad;
};

struct Directory : BSResource::Archive2::ReaderStream {
    PageRef m_refs[16];
    unsigned int m_counts[16];
    unsigned int m_index;
    BSResource::Archive2::Index::Entry m_entry;
    BSResource::Archive2::BSBTreeFileHolder* m_file;

    bool BSResource_SDirectory2_Retrieve_AsyncStream(const BSResource::ID& key,
                       BSResource::StreamPtr<BSResource::AsyncStream>& stream);
};

bool Directory::BSResource_SDirectory2_Retrieve_AsyncStream(const BSResource::ID& arID,
                             BSResource::StreamPtr<BSResource::AsyncStream>& arspStream)
{
    bool result = m_file->m_tree.CursorGoto(*this, arID);
    if (result) {
        unsigned int count = m_file->m_tree.m_index;
        Page* page = 0;
        unsigned int number = 0;
        bool valid = false;
        if (m_index == count) {
            unsigned int idx = count - 1;
            page = m_refs[idx].m_page;
            number = m_counts[idx];
            valid = number < (page->m_flags & ~(1u << 31));
        }
        if (valid)
            m_entry = page->m_entries[number];
        result = OpenAsyncReader(arspStream);
    }
    return result;
}

} // namespace
}   // namespace ns_BSResource_SDirectory2_Retrieve_ID_AsyncStream

// @f4 0x141b71ed0  bsresource/BSResourceArchive2.cpp:2254
namespace ns_BSResource_SDirectory2_Goto {
void* BSBTreeFile_BPTree_CursorGoto_Archive2(void* part, void* object, void* value);

struct Cursor {
    char unk000[0x170];
    char* manager;  // 170
};

// src: reasoned; BSBTreeFile_BPTree_CursorGoto_Archive2 on the manager +0x1c38 part with this object and the value. Name unknown.
void* BSResource_SDirectory2_Goto(Cursor* arCursor, void* arID)
{
    return BSBTreeFile_BPTree_CursorGoto_Archive2(arCursor->manager + 0x1c38, arCursor, arID);
}
}   // namespace ns_BSResource_SDirectory2_Goto

// @f4 0x141b71f00  bsresource/BSResourceArchive2.cpp:2262
namespace ns_BSResource_SDirectory2_Next_BSResourceArchive2 {
// src: PC_PDB_2019 0x141b71f00
// Next-entry step of a directory cursor: advance the B-tree cursor, then copy the found key into arID.

struct ID {
    uint32_t lo;
    uint32_t hi;
    uint32_t uiDir;
};

struct Cursor {
    uint8_t pad0[0x148];
    ID entry;                                  // 0x148
    uint8_t pad1[0x170 - 0x148 - sizeof(ID)];
    uint8_t* pIndex;                                // 0x170
};

bool BSBTreeFile_BPTree_CursorNext_BSResource(uint8_t* pager, Cursor& arCursor, ID* pEntry);

bool BSResource_SDirectory2_Next_BSResourceArchive2(Cursor& arCursor, ID& arID)
{
    uint8_t* pager = arCursor.pIndex + 0x1c38;
    ID* pEntry = &arCursor.entry;
    bool found = BSBTreeFile_BPTree_CursorNext_BSResource(pager, arCursor, pEntry);
    if (found) {
        arID.uiDir = pEntry->uiDir;
        uint64_t key = (static_cast<uint64_t>(pEntry->hi) << 32) | pEntry->lo;
        arID.lo = static_cast<uint32_t>(key);
        arID.hi = static_cast<uint32_t>(key >> 32);
    }
    return found;
}
}   // namespace ns_BSResource_SDirectory2_Next_BSResourceArchive2

// @f4 0x141b71f60  bsresource/BSResourceArchive2.cpp:2276
namespace ns_BSResource_SDirectory2_Next_BSTSmartPointer {
// src: PC_PDB_2019 0x141b71f60
// Advances an Archive2 SDirectory2 cursor, copies the resulting BSResource::ID, and retrieves its stream.

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class P>
class BSTSmartPointer
{
public:
    T* pPtr;
};

namespace BSBTreeFile
{
    template <class EntryT, class KeyT, int PageSize>
    struct PGFSEDL
    {
        typedef EntryT EntryType;
    };

    template <class PagerT, class PageT, int Depth>
    class BPTree
    {
    public:
        struct Cursor
        {
            uint8_t pad00[0x148];
        };

        bool CursorNext(Cursor& arCursor, typename PageT::EntryType& arEntry) const;
    };
}

namespace BSResource
{
    class Stream;

    struct FileID
    {
        uint32_t uiFile;
        uint32_t uiExt;

        FileID& operator=(const FileID& other)
        {
            uint64_t packed = (static_cast<uint64_t>(other.uiExt) << 32) | other.uiFile;
            uiFile = static_cast<uint32_t>(packed);
            uiExt = static_cast<uint32_t>(packed >> 32);
            return *this;
        }
    };

    struct ID : FileID
    {
        uint32_t uiDir;

        ID& operator=(const ID& other)
        {
            uiDir = other.uiDir;
            FileID::operator=(other);
            return *this;
        }
    };

    namespace Archive2
    {
        class Index
        {
        public:
            class Pager;

            class Entry
            {
            public:
                ID kName;
                uint8_t pad0c[0x1c];
            };

            typedef BSBTreeFile::PGFSEDL<Entry, ID, 4096> PageType;
            typedef BSBTreeFile::BPTree<Pager, PageType, 16> TreeType;

            class CursorWithEntry : public TreeType::Cursor
            {
            public:
                Entry kEntry;
            };

            uint8_t pad00[0x1c38];
            TreeType kTree;

            bool CursorNext(CursorWithEntry& arCursor) const
            {
                return kTree.CursorNext(arCursor, arCursor.kEntry);
            }
        };
    }

    namespace SDirectory2
    {
        class Cursor : public Archive2::Index::CursorWithEntry
        {
        public:
            Archive2::Index* pIndex;
        };

        bool Retrieve(Cursor& arCursor, BSTSmartPointer<Stream, BSTSmartPointerIntrusiveRefCount>& arspStream);
        bool Next(Cursor& arCursor, ID& arID, BSTSmartPointer<Stream, BSTSmartPointerIntrusiveRefCount>& arspStream);
    }
}

namespace BSResource
{
    namespace SDirectory2
    {
        bool Next(Cursor& arCursor, ID& arID, BSTSmartPointer<Stream, BSTSmartPointerIntrusiveRefCount>& arspStream)
        {
            bool ok = arCursor.pIndex->CursorNext(arCursor);
            if (ok)
            {
                arID = arCursor.kEntry.kName;
                Retrieve(arCursor, arspStream);
            }
            return ok;
        }
    }
}
}   // namespace ns_BSResource_SDirectory2_Next_BSTSmartPointer

// @f4 0x141b72000  bsresource/BSResourceArchive2.cpp:2327
namespace ns_BSResource_SDirectory2_Exists {
struct TreeEntry
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
};

struct TreeNode
{
    TreeEntry entries[102];
    uint32_t unkFF0;
    uint32_t unkFF4;
    uint32_t unkFF8;
    uint32_t countAndFlag;

    uint32_t Count() const { return countAndFlag & 0x7FFFFFFF; }
};

struct TreeLevel
{
    TreeNode* node;
    uint64_t unk08;
};

struct TreeRoot
{
    uint64_t pChange;
    uint64_t RefCount;
    uint64_t pNative;
    uint32_t unk18;
    uint32_t depth;
};

struct Index;

struct Cursor
{
    TreeLevel levels[16];
    uint32_t indices[16];
    uint32_t depth;
    uint32_t unk144;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    Index* owner;

    bool GetEntry(uint32_t level, TreeEntry*& entry) const
    {
        TreeNode* node = levels[level].node;
        uint32_t index = indices[level];
        bool valid = index < node->Count();
        if (valid)
            entry = &node->entries[index];
        return valid;
    }
};

bool BSBTreeFile_BPTree_CursorGoto_Archive2(void* tree, Cursor* cursor, void* key);
void BSResource_Archive2_Index_Entry_operator_assign(void* out, TreeEntry* entry);

struct Index
{
    uint8_t* GetTree() { return reinterpret_cast<uint8_t*>(this) + 0x1C38; }
};

bool BSResource_SDirectory2_Exists(Cursor* arCursor, void* arID)
{
    bool found = BSBTreeFile_BPTree_CursorGoto_Archive2(arCursor->owner->GetTree(), arCursor, arID);
    if (found)
    {
        uint32_t treeDepth = reinterpret_cast<TreeRoot*>(arCursor->owner->GetTree())->depth;
        if (arCursor->depth == treeDepth)
        {
            uint32_t level = treeDepth - 1;
            TreeEntry* entry;
            if (arCursor->GetEntry(level, entry))
                BSResource_Archive2_Index_Entry_operator_assign(&arCursor->unk148, entry);
        }
    }
    return found;
}
}   // namespace ns_BSResource_SDirectory2_Exists

// @f4 0x141b720d0  bsresource/BSResourceArchive2.cpp:2303
namespace ns_BSResource_SDirectory2_QSize {

class BSFixedString
{
public:
    const char* QString() const;
    uint32_t uiData;
};

namespace BSResource
{
enum ErrorCode { RC_OK = 0 };

struct Info
{
    Info() { uiFileSize = 0; memset(&uiModifyTime, 0, sizeof(uiModifyTime)); memset(&uiCreateTime, 0, sizeof(uiCreateTime)); }
    uint64_t uiModifyTime;
    uint64_t uiCreateTime;
    uint64_t uiFileSize;
};

class Location
{
public:
    virtual ~Location();
    virtual void VFunc1();
    virtual void VFunc2();
    virtual void VFunc3();
    virtual void VFunc4();
    virtual void VFunc5();
    virtual void VFunc6();
    virtual ErrorCode DoGetInfo(const char* apName, Info& arInfo, Location* apLocation);
};

namespace Archive2
{
class Index
{
public:
    class Entry
    {
    public:
        const Entry& operator=(const Entry& arOther);
        uint8_t unk00[0xe];
        uint16_t usDataFileIndex;
        Location* pLocation;
        BSFixedString Name;
        uint32_t uiSize;
        uint64_t unk20;
    };

    struct NameBlock
    {
        Entry Entries[102];
        uint8_t unkFF0[0xc];
        uint32_t uiCount;
        uint32_t QCount() const { return uiCount & 0x7FFFFFFF; }
        bool IsValidIndex(uint32_t auiPos) const { if (auiPos >= QCount()) return false; return true; }
    };

    struct BlockRef
    {
        NameBlock* pBlock;
        uint64_t unk08;
    };

    class CursorWithEntry
    {
    public:
        BlockRef Blocks[16];
        uint32_t uiPos[16];
        uint32_t uiDepth;
        Entry CurrentEntry;
    };

    uint8_t unk0000[0x1c54];
    uint32_t uiDepth;
};
}

namespace SDirectory2
{
class Cursor : public Archive2::Index::CursorWithEntry
{
public:
    Archive2::Index* pIndex;
};

unsigned int QSize(Cursor& arCursor);
}
}

// src: PC_PDB_2019 0x141b720d0
unsigned int BSResource::SDirectory2::QSize(Cursor& arCursor)
{
    bool bValid = false;
    uint32_t uiDepth = arCursor.pIndex->uiDepth;
    uint32_t uiLevel;
    Archive2::Index::NameBlock* pBlock;
    if (arCursor.uiDepth == uiDepth)
    {
        uiLevel = uiDepth - 1;
        pBlock = arCursor.Blocks[uiLevel].pBlock;
        bValid = arCursor.uiPos[uiLevel] < pBlock->QCount();
    }
    if (bValid)
    {
        arCursor.CurrentEntry = pBlock->Entries[arCursor.uiPos[uiLevel]];
        if (arCursor.CurrentEntry.usDataFileIndex == 0)
        {
            Info info;
            const char* pName = arCursor.CurrentEntry.Name.QString();
            if (arCursor.CurrentEntry.pLocation->DoGetInfo(pName, info, 0) == RC_OK)
                return (uint32_t)info.uiFileSize;
        }
        else
        {
            return arCursor.CurrentEntry.uiSize;
        }
    }
    return 0;
}
}   // namespace ns_BSResource_SDirectory2_QSize

// @f4 0x141b72590  bsresource/BSResourceArchive2.cpp:1296
namespace ns_BSResource_Archive2_scrapAlloc {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;

void* MemoryManager_GetThreadScrapHeap(void*);
void MemoryManager_UpdateInitState(void*, void*);
void ScrapHeap_Allocate(void*, uint32_t, uint32_t);

void BSResource_Archive2_scrapAlloc(void*, uint32_t aItemCount, uint32_t aItemSize)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), aItemCount * aItemSize, 8);
}
}   // namespace ns_BSResource_Archive2_scrapAlloc

// @f4 0x141b725f0  bsresource/BSResourceArchive2.cpp:1302
namespace ns_BSResource_Archive2_scrapFree {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSResource_Archive2_scrapFree(ScrapAllocator*, void* apPtr)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, apPtr);
}
}   // namespace ns_BSResource_Archive2_scrapFree

// @f4 0x141b72650  bsresource/BSResourceArchive2.cpp:1584
namespace ns_BSResourceArchive2_lambda_09e90382_operator_call {
struct Stream {
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual void unk28() = 0;
    virtual void unk30() = 0;
    virtual int unk38(int8_t* success, int count, uint64_t value, uint64_t* outValue) = 0;
    uint32_t unk08Data;
    uint8_t state;
};

struct Object {
    uint64_t unk00;
    uint64_t unk08;
    Stream* inner;
    uint64_t unk18;
    uint64_t data;
    uint64_t unk28;
    uint32_t index;
};

struct Context {
    Object* object;
};

int BSResourceArchive2_lambda_09e90382_operator_call(Context* context)
{
    Object* object = context->object;
    uint64_t nread = 0;
    int8_t success = 0;
    uint64_t value = object->index + object->data;
    Stream* inner = object->inner;
    int result;
    if (inner->state & 1)
        result = 8;
    else
        result = inner->unk38(&success, 1, value, &nread);
    context->object->index += success + 1;
    return result;
}
}   // namespace ns_BSResourceArchive2_lambda_09e90382_operator_call

// @f4 0x141b726e0  bsresource/BSResourceArchive2.cpp:1593
namespace ns_BSResourceArchive2_lambda_3026cdb7_operator_call {
struct Stream
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual void unk28() = 0;
    virtual void unk30() = 0;
    virtual uint32_t unk38(uint32_t* value, int count, uint64_t offset, uint64_t* resultCount) = 0;
    uint32_t unk08Value;
    uint8_t flags;
};

struct Object
{
    uint64_t unk00;
    uint32_t field08;
    uint32_t unk0c;
    Stream* sub;
    uint64_t unk18;
    uint64_t base;
    uint64_t unk28;
    uint32_t position;
    uint32_t remaining;
    uint32_t field38;
};

struct Context
{
    Object* object;
};

uint32_t BSResourceArchive2_lambda_3026cdb7_operator_call(Context* context)
{
    uint64_t resultCount = 0;
    uint32_t result;
    Stream* sub = context->object->sub;
    uint64_t offset = (uint64_t)context->object->position + context->object->base;
    uint32_t* value = &context->object->field38;

    if (sub->flags & 1)
        result = 8;
    else
        result = sub->unk38(value, 4, offset, &resultCount);

    context->object->position += 4;
    context->object->remaining -= context->object->position;
    context->object->field08 = context->object->field38;
    return result;
}
}   // namespace ns_BSResourceArchive2_lambda_3026cdb7_operator_call

// @f4 0x141b72750  bsresource/BSResourceArchive2.cpp:2192
namespace ns_BSResource_SDirectory2_Retrieve_ID {

extern void BSReadWriteLock_LockForRead(BSReadWriteLock* lock);
extern void BSReadWriteLock_UnlockRead(BSReadWriteLock* lock);

struct Index {
    uint8_t unk00[0x1c58];
    BSReadWriteLock lock1c58;
};

struct Entry10 {
    void* ptr00;
    void* ptr08;
};

struct Cursor {
    uint8_t unk00[8];
    Entry10 entries[15];
    uint8_t unkF8[8];
    uint32_t arr100[16];
    uint32_t count140;
    uint8_t unk144[0x2c];
    Index* sub170;
};

extern void* BSTSingletonSDMBase_pinstanceS_SDirectory2;
extern Cursor* BSResource_SDirectory2_ThreadCursor_GetCursor(void* mgr);
extern bool BSResource_SDirectory2_Retrieve_ID_Stream(Cursor* s, void* a1, void* a2);

// src: PC_PDB_2019 0x141b72750
bool LocalFn(void* arID, void* arspStream) {
    Cursor* s = BSResource_SDirectory2_ThreadCursor_GetCursor(BSTSingletonSDMBase_pinstanceS_SDirectory2);
    BSReadWriteLock_LockForRead(&s->sub170->lock1c58);
    bool ok = BSResource_SDirectory2_Retrieve_ID_Stream(s, arID, arspStream);
    uint32_t n = s->count140;
    if (n != 0) {
        uint32_t i = n - 1;
        do {
            s->entries[i].ptr00 = nullptr;
            s->arr100[i] = 0;
        } while (i-- != 0);
        s->count140 = 0;
    }
    BSReadWriteLock_UnlockRead(&s->sub170->lock1c58);
    return ok;
}
}   // namespace ns_BSResource_SDirectory2_Retrieve_ID

// @f4 0x141b72800  bsresource/BSResourceArchive2.cpp:2200
namespace ns_BSResource_SDirectory2_Retrieve_Cursor_AsyncStream {
// src: RTTI
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other) throw();

private:
    const char* data;
};

const char* BSFixedString_QString(const char* const* name);

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

namespace BSResource {

// src: RTTI
class StreamBase {
public:
    StreamBase(uint32_t size) : totalSize(size), flags(0) {}
    virtual ~StreamBase() throw();

    void IncRef()
    {
        long observed = flags;
        long previous;
        do {
            previous = observed;
            observed = _InterlockedCompareExchange(&flags, previous + 0x1000, previous);
        } while (observed != previous);
    }

    void DecRef()
    {
        long observed = flags;
        long previous;
        long updated;
        do {
            previous = observed;
            updated = previous - 0x1000;
            observed = _InterlockedCompareExchange(&flags, updated, previous);
        } while (observed != previous);

        if ((updated & 0xFFFFF000) == 0) {
            delete this;
        }
    }

    uint32_t totalSize;
    long flags;
};

// src: modding community
template <class T>
class StreamPtr {
public:
    StreamPtr(T* stream = nullptr) : stream(stream)
    {
        if (stream) {
            stream->IncRef();
        }
    }

    StreamPtr(const StreamPtr& other) : stream(other.stream)
    {
        if (other.stream) {
            other.stream->IncRef();
        }
    }

    void Attach(const StreamPtr& source)
    {
        if (source.stream) {
            stream = source.stream;
            stream->IncRef();
        }
    }

    T* stream;
};

// src: RTTI
class AsyncStream : public StreamBase {
public:
    AsyncStream(uint32_t size, uint32_t minPacketSize) : StreamBase(size), minPacketSize(minPacketSize) {}

    uint32_t minPacketSize;
};

// src: RTTI
class Stream : public StreamBase {
public:
    virtual void Open();
    virtual void Close();
    virtual void GetKey();
    virtual void GetInfo();
    virtual void CreateAsync(StreamPtr<AsyncStream>& result);
};

// src: reasoned names for the status values returned by stream creation
enum ErrorCode {
    kSuccess = 0,
    kNotFound = 2,
};

// src: RTTI
class Location {
public:
    virtual ~Location();
    virtual void Open();
    virtual void Close();
    virtual void CreateStream();
    virtual ErrorCode CreateAsyncStream(const char* name, StreamPtr<AsyncStream>& result, const void*& info,
                                        bool readOnly, const void* attributes);
};

namespace Archive2 {

// src: RTTI
class AsyncReaderStream : public AsyncStream {
public:
    AsyncReaderStream(const StreamPtr<AsyncStream>& archive, Location* location, uint32_t size, const BSFixedString& name)
        : AsyncStream(size, archive.stream->minPacketSize), archive(archive), location(location), position(0),
          name(name)
    {
    }

    void* operator new(size_t size)
    {
        MemoryManager* manager = &MemoryManager_Instance_cbuffer;
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(manager, &MemoryManager_Instance_uiinitFence);
        }
        return manager->Allocate(size, 0, false);
    }

    ~AsyncReaderStream() throw();

private:
    StreamPtr<AsyncStream> archive;
    Location* location;
    uint64_t position;
    BSFixedString name;
};

// src: reasoned name for the archive table and its active entry count
class ArchiveTable {
public:
    struct ArchiveList {
        StreamPtr<Stream> GetArchive(uint32_t index)
        {
            StreamPtr<Stream> archive;
            if (index < count) {
                archive.Attach(entries[index]);
            }
            return archive;
        }

        StreamPtr<Stream> entries[640];
        uint32_t count;
    };

    uint32_t ArchiveCount() const
    {
        return archives.count;
    }

    std::aligned_storage<0x830, 8>::type tablePrefix;
    ArchiveList archives;
};

// src: RTTI
class ReaderStream {
public:
    bool OpenAsyncReader(StreamPtr<AsyncStream>& result);

private:
    std::aligned_storage<0x154, 4>::type streamPrefix;
    uint8_t archiveIndex;
    uint16_t archiveEntryKind;
    Location* location;
    union {
        const char* looseFileName;
        struct {
            uint32_t dataOffset;
            uint32_t dataSize;
        } entry;
    };
    BSFixedString name;
    ArchiveTable* archiveTable;
};

} // namespace Archive2
} // namespace BSResource

void BSTSmartPointer_operator_assign_BSXAudio2DataSrc(BSResource::StreamPtr<BSResource::AsyncStream>* result, BSResource::AsyncStream* stream);

// src: reasoned name for opening a loose or archived resource as an async stream
bool BSResource::Archive2::ReaderStream::OpenAsyncReader(StreamPtr<AsyncStream>& arspStream)
{
    bool opened = false;
    if (archiveEntryKind == 0) {
        const char* fileName = BSFixedString_QString(&looseFileName);
        Location* source = location;
        const void* info = nullptr;
        opened = (fileName ? source->CreateAsyncStream(fileName, arspStream, info, false, nullptr) : kNotFound) == kSuccess;
    } else {
        ArchiveTable* table = archiveTable;
        uint32_t index = archiveIndex;
        if (index < table->ArchiveCount()) {
            StreamPtr<AsyncStream> asyncArchive;
            StreamPtr<Stream> archive = table->archives.GetArchive(index);
            archive.stream->CreateAsync(asyncArchive);
            if (asyncArchive.stream) {
                AsyncReaderStream* reader = new AsyncReaderStream(asyncArchive, location, entry.dataSize, name);
                BSTSmartPointer_operator_assign_BSXAudio2DataSrc(&arspStream, reader);
                opened = true;
            }
            archive.stream->DecRef();
            if (asyncArchive.stream) {
                asyncArchive.stream->DecRef();
            }
        }
    }
    return opened;
}
}   // namespace ns_BSResource_SDirectory2_Retrieve_Cursor_AsyncStream

// @f4 0x141b72a90  bsresource/BSResourceArchive2.cpp:2381
namespace ns_BSResourceArchive2_lambda_427b6610_helper_func_cdecl {
BSFixedString_dtor_* BSFixedString_ctor_char(BSFixedString_dtor_* self, const char* string) throw();

struct Registry
{
    void BSTScatterTableBase_SetAtImpl_BSFixedString_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator(const BSFixedString_dtor_* a, const BSFixedString_dtor_* b) throw();
};

struct Globals
{
    char pad000[0x1dd0];
    Registry registry;    // 0x1dd0
};

extern Globals* BSTSingletonSDMBase_pinstanceS_Archive2;

void BSResourceArchive2_lambda_427b6610_helper_func_cdecl(const char* apPath)
{
    Globals* globals = BSTSingletonSDMBase_pinstanceS_Archive2;
    BSFixedString_dtor_ temporary;
    const BSFixedString_dtor_* string = BSFixedString_ctor_char(&temporary, apPath);
    globals->registry.BSTScatterTableBase_SetAtImpl_BSFixedString_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator(string, string);
}
}   // namespace ns_BSResourceArchive2_lambda_427b6610_helper_func_cdecl

// @f4 0x141b72c40  bssystem/BSTBTreeFile.h:2070
namespace ns_BSBTreeFile_PGFSEDL_ClearEach_Archive2 {

struct TableEntry
{
    void* object;
    uint32_t identifier;
    uint16_t kind;
    uint16_t nameFlags;
    void* metadata;
    FixedString optionalName;
    FixedString name;
};

struct InlineEntryTable
{
    TableEntry entries[102];
    uint32_t lookupState;
    uint32_t firstFreeIndex;
    uint32_t generation;
    uint32_t countAndFlags;
};

void BSFixedString_dtor(FixedString* text);

void BSBTreeFile_PGFSEDL_ClearEach(InlineEntryTable* apNode)
{
    const uint32_t emptyInlineTable = 0x80000000u;
    const uint32_t count = apNode->countAndFlags & ~emptyInlineTable;
    if (count > 0)
    {
        size_t remaining = count;
        const size_t optionalNameOffset = offsetof(TableEntry, optionalName) - offsetof(TableEntry, nameFlags);
        const size_t nameOffset = offsetof(TableEntry, name) - offsetof(TableEntry, nameFlags);
        uintptr_t flagCursor = reinterpret_cast<uintptr_t>(&apNode->entries[0].nameFlags);
        do
        {
            if (*reinterpret_cast<uint16_t*>(flagCursor) == 0)
                BSFixedString_dtor(reinterpret_cast<FixedString*>(flagCursor + optionalNameOffset));
            BSFixedString_dtor(reinterpret_cast<FixedString*>(flagCursor + nameOffset));
            flagCursor += sizeof(TableEntry);
        }
        while (--remaining);
    }
    apNode->countAndFlags = emptyInlineTable;
}
}   // namespace ns_BSBTreeFile_PGFSEDL_ClearEach_Archive2

// @f4 0x141b72db0  bssystem/BSTBTreeFile.h:1129
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
namespace ns_BSBTreeFile_BPTree_CursorClearEach_Archive2 {
#define BSFIXEDSTRING_SPECIAL_MEMBERS

namespace BSBTreeFile
{
class MemoryPager
{
public:
    void DeallocatePage(void* apPage);
};

template <class Key, unsigned int PageSize>
struct PageBasics
{
    struct InteriorNode
    {
        Key KeyA[204];
        unsigned __int64 uiPageIndexA[205];
        unsigned int uiPad;
        unsigned int uiCount;
    };
};

template <class Value, class Key, unsigned int PageSize>
struct PGFSEDL : public PageBasics<Key, PageSize>
{
    struct LeafNode
    {
        Value EntryA[102];
        unsigned char aPad[12];
        unsigned int uiCount;
    };

    template <class F>
    static void ClearEach(LeafNode* apLeaf, F& arFunctor);
};
}

namespace BSResource
{
struct ID
{
    unsigned int uiFile;
    unsigned int uiExt;
    unsigned int uiDir;
};

namespace Archive2
{
namespace Index
{
class Pager : public BSBTreeFile::MemoryPager
{
};

struct EntryHeader
{
    ID NameID;
    unsigned char DataFileIndex;
    unsigned char ChunkCount;
    unsigned short ChunkOffsetOrType;
};

class Entry : public EntryHeader
{
public:
    unsigned __int64 uiData;
    BSFixedString looseNameText;
    BSFixedString stringName;
};
}
}
}

namespace BSBTreeFile
{
template <class PagerType, class Leaf, unsigned int Fanout>
class BPTree : public Leaf
{
public:
    struct PagePtr
    {
        union
        {
            typename Leaf::InteriorNode* pIN;
            typename Leaf::LeafNode* pLN;
            void* pV;
        };
    };

    struct Cursor
    {
        struct PageEntry
        {
            PagePtr pPage;
            unsigned __int64 uiPageIndex;
        };

        PageEntry PageA[Fanout];
        unsigned int uiPosA[Fanout];
        unsigned int uiDepth;
    };

    struct NOOPFunctor
    {
    };


    template <class F>
    void CursorClearEach(Cursor& arCursor, F& arFunctor);

    PagerType* pFPol;
    PagePtr pRoot;
    unsigned __int64 uiRootPageIndex;
    unsigned int uiActive;
    unsigned int uiDepth;
};

}

typedef BSBTreeFile::PGFSEDL<BSResource::Archive2::Index::Entry, BSResource::ID, 4096> Archive2Leaf;
typedef BSBTreeFile::BPTree<BSResource::Archive2::Index::Pager, Archive2Leaf, 16> Archive2Tree;

// src: reasoned, the leaf clear the game inlines (Entry's destructor releases its two strings)
inline void ClearLeaf(Archive2Leaf::LeafNode* apLeaf)
{
    const unsigned int uiCount = apLeaf->uiCount & 0x7fffffff;
    for (unsigned int uiIndex = 0; uiIndex < uiCount; ++uiIndex)
    {
        BSResource::Archive2::Index::Entry& rEntryData = apLeaf->EntryA[uiIndex];
        unsigned short usType = rEntryData.ChunkOffsetOrType;
        BSFixedString& rLoose = rEntryData.looseNameText;
        if (usType == 0)
            rLoose.~BSFixedString();
        rEntryData.stringName.~BSFixedString();
    }
    apLeaf->uiCount = 0x80000000;
}

inline Archive2Leaf::InteriorNode* AsInterior(Archive2Leaf::InteriorNode* apNode)
{
    return (apNode->uiCount & 0x80000000) != 0 ? 0 : apNode;
}

// src: PC_PDB_2019 0x141b72db0
template <>
template <>
void Archive2Tree::CursorClearEach<Archive2Tree::NOOPFunctor>(Cursor& arCursor, NOOPFunctor& arFunctor)
{
    static_assert(offsetof(Cursor,uiPosA)==0x100,"positions");
    static_assert(offsetof(Cursor,uiDepth)==0x140,"depth");
    static_assert(sizeof(Cursor::PageEntry)==16,"page entry");
    static_assert(offsetof(Cursor::PageEntry,uiPageIndex)==8,"index");
    static_assert(offsetof(Archive2Leaf::InteriorNode,uiPageIndexA)==0x990,"children");
    static_assert(offsetof(Archive2Leaf::InteriorNode,uiCount)==0xffc,"count");
    static_assert(sizeof(Archive2Leaf::InteriorNode)==4096,"page");
    if (uiDepth > 1)
    {
        unsigned int uiLevel = 0;
        if (arCursor.PageA[0].pPage.pIN != pRoot.pIN)
        {
            arCursor.PageA[0].pPage.pIN = pRoot.pIN;
            arCursor.PageA[0].uiPageIndex = uiRootPageIndex;
        }

        do
        {
            Archive2Leaf::InteriorNode* pNode = AsInterior(arCursor.PageA[uiLevel].pPage.pIN);
            if (pNode)
            {
                arCursor.uiPosA[uiLevel] = 0;
                ++uiLevel;
                if (arCursor.PageA[uiLevel].uiPageIndex != pNode->uiPageIndexA[0])
                {
                    arCursor.PageA[uiLevel].pPage.pIN = (Archive2Leaf::InteriorNode*)pNode->uiPageIndexA[0];
                    arCursor.PageA[uiLevel].uiPageIndex = pNode->uiPageIndexA[0];
                }
            }
            else
            {
                arCursor.uiPosA[uiLevel] = 0;
                ++uiLevel;
            }
        } while (uiLevel < uiDepth);
        --uiLevel;

        bool bFinished = false;
        while (!bFinished)
        {
            ClearLeaf(arCursor.PageA[uiLevel].pPage.pLN);
            pFPol->DeallocatePage(arCursor.PageA[uiLevel].pPage.pV);
            arCursor.PageA[uiLevel].uiPageIndex = 0;
            arCursor.PageA[uiLevel].pPage.pIN = 0;

            bool bDescended = false;
            --uiLevel;
            do
            {
                unsigned int uiPos = arCursor.uiPosA[uiLevel] + 1;
                Archive2Leaf::InteriorNode* pPage = arCursor.PageA[uiLevel].pPage.pIN;
                if (uiPos <= pPage->uiCount)
                {
                    Archive2Leaf::InteriorNode* pNode = AsInterior(pPage);
                    unsigned int uiDepthAt = uiLevel;
                    do
                    {
                        arCursor.uiPosA[uiDepthAt] = uiPos;
                        ++uiDepthAt;
                        arCursor.PageA[uiDepthAt].pPage.pIN = (Archive2Leaf::InteriorNode*)pNode->uiPageIndexA[uiPos];
                        arCursor.PageA[uiDepthAt].uiPageIndex = pNode->uiPageIndexA[uiPos];
                        pNode = AsInterior(arCursor.PageA[uiDepthAt].pPage.pIN);
                        uiPos = 0;
                    } while (pNode);
                    uiLevel = uiDepthAt;
                    bDescended = true;
                }
                else
                {
                    if (uiLevel == 0)
                    {
                        bFinished = true;
                        break;
                    }
                    Cursor::PageEntry& rParent = arCursor.PageA[uiLevel];
                    pPage->uiCount = 0;
                    pFPol->DeallocatePage(rParent.pPage.pV);
                    rParent.uiPageIndex = 0;
                    rParent.pPage.pIN = 0;
                    --uiLevel;
                }
            } while (!bDescended);
        }

        unsigned int uiIndex = 1;
        do
        {
            arCursor.PageA[uiIndex].uiPageIndex = 0;
            arCursor.uiPosA[uiIndex] = 0;
        } while (++uiIndex < uiDepth);
    }
    else
    {
        ClearEach(pRoot.pLN, arFunctor);
    }
    pRoot.pIN->uiCount = 0x80000000;
    arCursor.uiDepth = 1;
    uiDepth = 1;
    uiActive = 0;
}
}   // namespace ns_BSBTreeFile_BPTree_CursorClearEach_Archive2
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")

// @f4 0x141b72fe0  bscore/bstarrayalg.h:197
namespace ns_Find_BSResource_ArchiveRegisteredEvent_ArrayEqualFunctor {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_ArchiveRegisteredEvent(BSTPointerArray* arArray, void* const* arValue, uint32_t aiStartIndex) {
    int32_t index = -1;
    for (uint32_t i = aiStartIndex; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSResource_ArchiveRegisteredEvent_ArrayEqualFunctor

// @f4 0x141b73030  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_BSResource_ArchiveRegisteredEvent {
class BSTPointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    int32_t GetItemIndex(void* const& item) const;
};

int32_t BSTPointerArray::GetItemIndex(void* const& arValue) const
{
    int32_t index = -1;
    for (uint32_t i = 0; i < size && index == -1; ++i) {
        if (static_cast<void**>(data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_BSResource_ArchiveRegisteredEvent

// @f4 0x141b73080  bscore/bstarrayalg.h:197
namespace ns_Find_BSResource_Archive2_ClearRegistryEvent_ArrayEqualFunctor {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_ClearRegistryEvent(BSTPointerArray* arArray, void* const* arValue, uint32_t aiStartIndex) {
    int32_t index = -1;
    for (uint32_t i = aiStartIndex; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSResource_Archive2_ClearRegistryEvent_ArrayEqualFunctor

// @f4 0x141b730d0  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_BSResource_Archive2_ClearRegistryEvent {
struct BSTEventSinkBSResource_Archive2_ClearRegistryEvent;  // BSTEventSink<BSResource::Archive2::ClearRegistryEvent>

// BSTArray<BSTEventSink<BSResource::Archive2::ClearRegistryEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSResource_Archive2_ClearRegistryEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find(BSTEventSinkBSResource_Archive2_ClearRegistryEventPtrArray& arArray, BSTEventSinkBSResource_Archive2_ClearRegistryEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBSResource_Archive2_ClearRegistryEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_BSResource_Archive2_ClearRegistryEvent

// @f4 0x141b73120  bscore/bstarrayalg.h:197
namespace ns_Find_BSResource_Archive2_RegisteredEvent_ArrayEqualFunctor {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_RegisteredEvent(BSTPointerArray* arArray, void* const* arValue, uint32_t aiStartIndex) {
    int32_t index = -1;
    for (uint32_t i = aiStartIndex; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSResource_Archive2_RegisteredEvent_ArrayEqualFunctor

// @f4 0x141b73170  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_BSResource_Archive2_RegisteredEvent {
struct BSTEventSinkBSResource_Archive2_RegisteredEvent;  // BSTEventSink<BSResource::Archive2::RegisteredEvent>

// BSTArray<BSTEventSink<BSResource::Archive2::RegisteredEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSResource_Archive2_RegisteredEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find(BSTEventSinkBSResource_Archive2_RegisteredEventPtrArray& arArray, BSTEventSinkBSResource_Archive2_RegisteredEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBSResource_Archive2_RegisteredEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_BSResource_Archive2_RegisteredEvent

// @f4 0x141b731c0  bscore/bstarrayalg.h:197
namespace ns_Find_BSResource_Archive2_StreamOpenedEvent_ArrayEqualFunctor {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_StreamOpenedEvent(BSTPointerArray* arArray, void* const* arValue, uint32_t aiStartIndex) {
    int32_t index = -1;
    for (uint32_t i = aiStartIndex; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSResource_Archive2_StreamOpenedEvent_ArrayEqualFunctor

// @f4 0x141b73210  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_BSResource_Archive2_StreamOpenedEvent {
struct BSTEventSinkBSResource_Archive2_StreamOpenedEvent;  // BSTEventSink<BSResource::Archive2::StreamOpenedEvent>

// BSTArray<BSTEventSink<BSResource::Archive2::StreamOpenedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSResource_Archive2_StreamOpenedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find(BSTEventSinkBSResource_Archive2_StreamOpenedEventPtrArray& arArray, BSTEventSinkBSResource_Archive2_StreamOpenedEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBSResource_Archive2_StreamOpenedEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_BSResource_Archive2_StreamOpenedEvent

// @f4 0x141b73260  bscore/bstarrayalg.h:197
namespace ns_Find_BSResource_SDirectory2_Cursor_ArrayEqualFunctor {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_SDirectory2(BSTPointerArray* arArray, void* const* arValue, uint32_t aiStartIndex) {
    int32_t index = -1;
    for (uint32_t i = aiStartIndex; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSResource_SDirectory2_Cursor_ArrayEqualFunctor

// @f4 0x141b732b0  bscore/bstarrayalg.h:220
namespace ns_Find_BSResource_SDirectory2_Cursor_BSTArray {
struct BSResource_SDirectory2_Cursor;  // BSResource::SDirectory2::Cursor

// BSTArray<BSResource::SDirectory2::Cursor*, BSTArrayHeapAllocator>
struct BSResource_SDirectory2_CursorPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find(BSResource_SDirectory2_CursorPtrArray& arArray, BSResource_SDirectory2_Cursor*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSResource_SDirectory2_Cursor**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSResource_SDirectory2_Cursor_BSTArray

// @f4 0x141b733b0  bscore/bstarrayalg.h:305
namespace ns_IsInArray_BSResource_ArchiveRegisteredEvent_ArrayEqualFunctor {
struct BSTEventSinkBSResource_ArchiveRegisteredEvent;  // BSTEventSink<BSResource::ArchiveRegisteredEvent>

// BSTArray<BSTEventSink<BSResource::ArchiveRegisteredEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSResource_ArchiveRegisteredEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BSResource::ArchiveRegisteredEvent>*, BSTEventSink<BSResource::ArchiveRegisteredEvent>*>: tells whether two items are the same.
struct BSTEventSinkBSResource_ArchiveRegisteredEventEqualFunctor {
    bool operator()(const BSTEventSinkBSResource_ArchiveRegisteredEvent* a, const BSTEventSinkBSResource_ArchiveRegisteredEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkBSResource_ArchiveRegisteredEventPtrArray& arArray, BSTEventSinkBSResource_ArchiveRegisteredEvent*& arValue, BSTEventSinkBSResource_ArchiveRegisteredEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkBSResource_ArchiveRegisteredEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSResource_ArchiveRegisteredEvent_ArrayEqualFunctor

// @f4 0x141b73410  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_BSResource_ArchiveRegisteredEvent {
namespace BSResource
{
// An archive that has just been registered with the resource manager.
struct ArchiveRegisteredEvent
{
};
}


typedef BSTEventSink<BSResource::ArchiveRegisteredEvent> ArchiveSink;

// Heap-backed array of archive event sinks; the shared base supplies the element count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
};

// IsInArray<BSTEventSink<BSResource::ArchiveRegisteredEvent> *>  // src: PDB 1.10.155
bool IsInArray_ArchiveRegisteredEvent(const SinkArray* arArray, ArchiveSink* const* arValue)
{
    uint32_t iSize = arArray->size;
    int foundIndex = -1;
    uint32_t index = 0;

    if (iSize == 0)
        goto done;
    size_t byteOffset = 0;
scan:
    if (foundIndex != -1)
        goto done;
    if (*(ArchiveSink**)((char*)arArray->data + byteOffset) == *arValue)
        foundIndex = (int)index;
    ++index;
    byteOffset += sizeof(ArchiveSink*);
    if (index < iSize)
        goto scan;
done:
    return foundIndex != -1;
}
}   // namespace ns_IsInArray_BSTEventSink_BSResource_ArchiveRegisteredEvent

// @f4 0x141b73470  bscore/bstarrayalg.h:305
namespace ns_IsInArray_BSResource_Archive2_ClearRegistryEvent_ArrayEqualFunctor {
struct BSTEventSinkBSResource_Archive2_ClearRegistryEvent;  // BSTEventSink<BSResource::Archive2::ClearRegistryEvent>

// BSTArray<BSTEventSink<BSResource::Archive2::ClearRegistryEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSResource_Archive2_ClearRegistryEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BSResource::Archive2::ClearRegistryEvent>*, BSTEventSink<BSResource::Archive2::ClearRegistryEvent>*>: tells whether two items are the same.
struct BSTEventSinkBSResource_Archive2_ClearRegistryEventEqualFunctor {
    bool operator()(const BSTEventSinkBSResource_Archive2_ClearRegistryEvent* a, const BSTEventSinkBSResource_Archive2_ClearRegistryEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkBSResource_Archive2_ClearRegistryEventPtrArray& arArray, BSTEventSinkBSResource_Archive2_ClearRegistryEvent*& arValue, BSTEventSinkBSResource_Archive2_ClearRegistryEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkBSResource_Archive2_ClearRegistryEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSResource_Archive2_ClearRegistryEvent_ArrayEqualFunctor

// @f4 0x141b734d0  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_BSResource_Archive2_ClearRegistryEvent {
struct BSTEventSinkBSResource_Archive2_ClearRegistryEvent;  // BSTEventSink<BSResource::Archive2::ClearRegistryEvent>

// BSTArray<BSTEventSink<BSResource::Archive2::ClearRegistryEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSResource_Archive2_ClearRegistryEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkBSResource_Archive2_ClearRegistryEventPtrArray& arArray, BSTEventSinkBSResource_Archive2_ClearRegistryEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBSResource_Archive2_ClearRegistryEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_BSResource_Archive2_ClearRegistryEvent

// @f4 0x141b73530  bscore/bstarrayalg.h:305
namespace ns_IsInArray_BSResource_Archive2_RegisteredEvent_ArrayEqualFunctor {
struct Entry;
struct EntryArray
{
    Entry** entries;
    uint32_t capacity;
    uint32_t allocatorFlags;
    uint32_t count;

    bool IsInArray_Archive2(Entry* const& entry) const;
};

bool EntryArray::IsInArray_Archive2(Entry* const& arValue) const
{
    uint32_t position = uint32_t(-1);
    for (uint32_t index = 0; index < count && position == uint32_t(-1); ++index)
    {
        if (entries[index] == arValue)
            position = index;
    }
    return position != uint32_t(-1);
}
}   // namespace ns_IsInArray_BSResource_Archive2_RegisteredEvent_ArrayEqualFunctor

// @f4 0x141b73590  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_BSResource_Archive2_RegisteredEvent {
struct BSTEventSinkBSResource_Archive2_RegisteredEvent;  // BSTEventSink<BSResource::Archive2::RegisteredEvent>

// BSTArray<BSTEventSink<BSResource::Archive2::RegisteredEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSResource_Archive2_RegisteredEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkBSResource_Archive2_RegisteredEventPtrArray& arArray, BSTEventSinkBSResource_Archive2_RegisteredEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBSResource_Archive2_RegisteredEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_BSResource_Archive2_RegisteredEvent

// @f4 0x141b735f0  bscore/bstarrayalg.h:305
namespace ns_IsInArray_BSResource_Archive2_StreamOpenedEvent_ArrayEqualFunctor {
struct BSTEventSinkBSResource_Archive2_StreamOpenedEvent;  // BSTEventSink<BSResource::Archive2::StreamOpenedEvent>

// BSTArray<BSTEventSink<BSResource::Archive2::StreamOpenedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSResource_Archive2_StreamOpenedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BSResource::Archive2::StreamOpenedEvent>*, BSTEventSink<BSResource::Archive2::StreamOpenedEvent>*>: tells whether two items are the same.
struct BSTEventSinkBSResource_Archive2_StreamOpenedEventEqualFunctor {
    bool operator()(const BSTEventSinkBSResource_Archive2_StreamOpenedEvent* a, const BSTEventSinkBSResource_Archive2_StreamOpenedEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkBSResource_Archive2_StreamOpenedEventPtrArray& arArray, BSTEventSinkBSResource_Archive2_StreamOpenedEvent*& arValue, BSTEventSinkBSResource_Archive2_StreamOpenedEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkBSResource_Archive2_StreamOpenedEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSResource_Archive2_StreamOpenedEvent_ArrayEqualFunctor

// @f4 0x141b73650  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_BSResource_Archive2_StreamOpenedEvent {
struct BSTEventSinkBSResource_Archive2_StreamOpenedEvent;  // BSTEventSink<BSResource::Archive2::StreamOpenedEvent>

// BSTArray<BSTEventSink<BSResource::Archive2::StreamOpenedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSResource_Archive2_StreamOpenedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkBSResource_Archive2_StreamOpenedEventPtrArray& arArray, BSTEventSinkBSResource_Archive2_StreamOpenedEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBSResource_Archive2_StreamOpenedEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_BSResource_Archive2_StreamOpenedEvent

// @f4 0x141b73980  bssystem/BSTBTreeFile.h:784
namespace ns_BSBTreeFile_BPTree_ctor_Archive2 {
// src: reasoned name
struct Owner;

// A 0x1000-byte block whose last dword holds flags.  src: reasoned name
struct Block {
    char unknown000[0xffc];
    uint32_t flags;
};

bool BSBTreeFile_MemoryPager_AcquireRoot(Owner* owner, Block** block, void** cursor, uint32_t* isNew);

// The walk position.  src: reasoned name
struct WalkState {
    Block* block;
    void* cursor;
    WalkState() : block(0) {}
};

// Walks an owner's blocks.  src: reasoned name
struct BlockWalker {
    Owner* owner;
    WalkState state;
    uint32_t index;
    uint32_t count;

    BlockWalker(Owner* owner);
};

BlockWalker::BlockWalker(Owner* owner)
    : owner(owner), index(0), count(0)
{
    state.cursor = 0;
    Block* first = 0;
    uint32_t uifresh = 0;
    bool found = BSBTreeFile_MemoryPager_AcquireRoot(this->owner, &first, &state.cursor, &uifresh);
    state.block = first;
    if (uifresh)
        first->flags = 0x80000000;
    count += found;
}
}   // namespace ns_BSBTreeFile_BPTree_ctor_Archive2

// @f4 0x141b739f0  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_ArchiveRegisteredEvent {
// The allocator and the count are built by their own constructors, which the
// shared headers do not declare yet: they are called by placeholder.
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* self);
void BSTArrayBase_ctor(BSTArrayBase* self);

// A record's dynamic array: the heap allocator first, its count at 0x10.
struct RecordArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase count;
};

// Builds the allocator and the count of the array inside a record.
RecordArray* BSTArray_ctor_ArchiveRegisteredEvent(RecordArray* self)
{
    BSTArrayHeapAllocator_ctor(&self->allocator);
    BSTArrayBase_ctor(&self->count);
    return self;
}
}   // namespace ns_BSTArray_ctor_ArchiveRegisteredEvent

// @f4 0x141b73a10  bscore/BSTArray.inl:43
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_ClearRegistryEvent: construct the array allocator and base, then return it.
void* BSTArray_ctor_ClearRegistryEvent(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}

// @f4 0x141b73a30  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_RegisteredEvent {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_RegisteredEvent: construct the array allocator and base, then return it.
void* BSTArray_ctor_RegisteredEvent(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace ns_BSTArray_ctor_RegisteredEvent

// @f4 0x141b73a50  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_StreamOpenedEvent {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_StreamOpenedEvent: construct the array allocator and base, then return it.
void* BSTArray_ctor_StreamOpenedEvent(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace ns_BSTArray_ctor_StreamOpenedEvent

// @f4 0x141b73a70  bscore/BSTArray.inl:56
namespace ns_BSTArray_BSResource_SDirectory2_Cursor_BSTArrayHeapAllocator_ctor {
// BSTArray<PointerEntry, BSTArrayHeapAllocator>
struct PointerEntryArray : BSTArrayHeapAllocator
{
    BSTArrayBase count;
};

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* count);
bool BSTArrayBase_InitialReserve(BSTArrayBase* count, BSTArrayBase::IAllocatorFunctor* reserve,
                   uint32_t capacity, uint32_t elementSize);

// Builds an empty array of pointers with room for capacity elements.
PointerEntryArray* BSTArray_BSResource_SDirectory2_Cursor_BSTArrayHeapAllocator_ctor(PointerEntryArray* array, uint32_t aiReserveSize)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor(&array->count);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> reserve(array);
    BSTArrayBase_InitialReserve(&array->count, &reserve, aiReserveSize, sizeof(PointerEntry));
    return array;
}
}   // namespace ns_BSTArray_BSResource_SDirectory2_Cursor_BSTArrayHeapAllocator_ctor

// @f4 0x141b73b60  bscore/bstevent.h:126
namespace ns_BSTEventSource_BSResource_ArchiveRegisteredEvent_ctor {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists141B73B60 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists141B73B60();
};

// Starts unlocked with empty lists.
LockedLists141B73B60::LockedLists141B73B60() : flag(false)
{
}
}   // namespace ns_BSTEventSource_BSResource_ArchiveRegisteredEvent_ctor

// @f4 0x141b73bd0  bscore/bstevent.h:126
namespace ns_BSTEventSource_BSResource_Archive2_ClearRegistryEvent_ctor {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists141B73BD0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists141B73BD0();
};

// Starts unlocked with empty lists.
LockedLists141B73BD0::LockedLists141B73BD0() : flag(false)
{
}
}   // namespace ns_BSTEventSource_BSResource_Archive2_ClearRegistryEvent_ctor

// @f4 0x141b73c40  bscore/bstevent.h:126
namespace ns_BSTEventSource_BSResource_Archive2_RegisteredEvent_ctor {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists141B73C40 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists141B73C40();
};

// Starts unlocked with empty lists.
LockedLists141B73C40::LockedLists141B73C40() : flag(false)
{
}
}   // namespace ns_BSTEventSource_BSResource_Archive2_RegisteredEvent_ctor

// @f4 0x141b73cb0  bscore/bstevent.h:126
namespace ns_BSTEventSource_BSResource_Archive2_StreamOpenedEvent_ctor {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists141B73CB0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists141B73CB0();
};

// Starts unlocked with empty lists.
LockedLists141B73CB0::LockedLists141B73CB0() : flag(false)
{
}
}   // namespace ns_BSTEventSource_BSResource_Archive2_StreamOpenedEvent_ctor

// @f4 0x141b73d20  bscore/BSTObjectArena.h:145
namespace ns_BSTObjectArena_ctor_Archive2 {
void BSTObjectArenaScrapAllocBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* BSTObjectArena_ctor_Archive2(void* apArg1)
{
    BSTObjectArenaScrapAllocBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace ns_BSTObjectArena_ctor_Archive2

// @f4 0x141b73e00  bscore/BSTSmallIndexScatterTable.h:207
namespace ns_BSTSmallIndexScatterTable_ctor {
extern char MemoryManager_Instance_cbuffer;      // the memory manager
extern int MemoryManager_Instance_uiinitFence;       // its initialization state (2 = ready)
extern char BSTSmallIndexScatterTableUtil_uiInvalidTableA;      // shared empty bucket storage

void MemoryManager_UpdateInitState(void* manager, int* state);
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned);
void BSTSmallIndexScatterTableUtil_InitializeToUnoccupied(void* data, uint32_t count);
uint32_t RoundUpToPowerOfTwo(uint32_t v);

inline void* Allocate(size_t size)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
}

inline uint32_t Capacity(uint32_t n)
{
    return n > 2 ? RoundUpToPowerOfTwo(n) : 2;
}

struct Table
{
    uint64_t pad0;
    void* data;         // 0x08
    uint32_t capacity;  // 0x10
    uint32_t mask;      // 0x14
    uint32_t capacity2; // 0x18
    uint32_t mask2;     // 0x1c
};

Table* BSTSmallIndexScatterTable_ctor(Table* self, uint16_t ausInitalSize)
{
    void* storage;
    if (ausInitalSize != 0) {
        uint32_t n = Capacity(ausInitalSize);
        storage = Allocate((uint64_t)n * 4);
    } else {
        storage = &BSTSmallIndexScatterTableUtil_uiInvalidTableA;
    }
    self->data = storage;
    uint32_t cap = Capacity(ausInitalSize);
    self->capacity = cap;
    self->mask = cap - 1;
    self->capacity2 = cap;
    self->mask2 = cap - 1;
    if (self->data != &BSTSmallIndexScatterTableUtil_uiInvalidTableA)
        BSTSmallIndexScatterTableUtil_InitializeToUnoccupied(self->data, cap);
    return self;
}
}   // namespace ns_BSTSmallIndexScatterTable_ctor

// @f4 0x141b73f60  bsresource/BSResourceArchive2.cpp:1225
namespace ns_BSResource_Archive2_AsyncReaderStream_ctor_BSResourceArchive2 {
void BSFixedString_ctor(BSFixedString* string) throw();


namespace BSResource {

// A file that can hand out another reference to itself through its sixth virtual function.
class OpenFile {
public:
    virtual ~OpenFile() throw();
    virtual void Unk01() throw();
    virtual void Unk02() throw();
    virtual void Unk03() throw();
    virtual void Unk04() throw();
    virtual void Duplicate(OpenFile** result) throw();
};

class StreamBase {
public:
    StreamBase(const StreamBase& other) throw() : size(other.size), flags(other.flags & 1) {}
    virtual ~StreamBase() throw();

    uint32_t size;
    uint32_t flags;
};

class AsyncStream : public StreamBase {
public:
    AsyncStream(const AsyncStream& other) throw() : StreamBase(other), priority(other.priority) {}
    virtual ~AsyncStream() throw();

    uint32_t priority;
};

namespace Archive2 {

class AsyncReaderStream : public AsyncStream {
public:
    AsyncReaderStream(const AsyncReaderStream& other) throw();
    virtual ~AsyncReaderStream() throw();

    OpenFile* file;
    uint64_t offset;
    uint64_t unk28;
    BSFixedString name;
};

// Copies the stream, asking the open file for its own reference to the same data.
AsyncReaderStream::AsyncReaderStream(const AsyncReaderStream& arRhs) throw()
    : AsyncStream(arRhs), file(0), offset(arRhs.offset), unk28(0), name()
{
    arRhs.file->Duplicate(&file);
}

} // namespace Archive2

} // namespace BSResource
}   // namespace ns_BSResource_Archive2_AsyncReaderStream_ctor_BSResourceArchive2

// @f4 0x141b740c0  bsresource/BSResourceArchive2.cpp:238
namespace ns_BSResource_Archive2_BSALoader_ctor {
struct ArchiveStream;
struct ArchiveStreamMethods {
  void *lifetimeAndOpen[6];
  unsigned (*read)(ArchiveStream *, void *, size_t, size_t *);
  void *writeAndPosition[2];
  unsigned (*seek)(ArchiveStream *, size_t, unsigned, size_t *);
};
struct ArchiveStream {
  ArchiveStreamMethods *methods;
  unsigned size, flags;
  unsigned read(void *buffer, size_t length, size_t &actual) {
    return flags & 1 ? 8 : methods->read(this, buffer, length, &actual);
  }
};
struct AutoScrapBuffer {
  char *data;
  void MemoryManager_AutoScrapBuffer_ctor();
  void MemoryManager_AutoScrapBuffer_ctor_uint64(size_t, unsigned);
  void MemoryManager_AutoScrapBuffer_dtor();
  void swap(AutoScrapBuffer &other) {
    char *old = data;
    data = other.data;
    other.data = old;
  }
};
struct DirectoryEntryTranslate {
  unsigned __int64 hash;
  unsigned fileCount, offset;
};
struct BSALoader {
  unsigned signature, version, offset, flags, folderCount, fileCount;
  unsigned folderNameSize, fileNameSize;
  unsigned short archiveType, reserved;
  unsigned GetFileNamesLength() const { return fileNameSize; }
  void *pDirectories;
  AutoScrapBuffer folders, names;
  DirectoryEntryTranslate *pDirA;
  char *folderNames, *fileNames, *pFileEntryA;
  unsigned eLastError;
  BSALoader *BSResource_Archive2_BSALoader_ctor(ArchiveStream **, bool);
  void BSArchiveHeader_ctor();
};
BSALoader *BSALoader::BSResource_Archive2_BSALoader_ctor(ArchiveStream **input,
                                                  bool abStringsOnly) {
  BSALoader *directory = this;
  directory->BSArchiveHeader_ctor();
  directory->pDirectories = 0;
  directory->folders.MemoryManager_AutoScrapBuffer_ctor();
  directory->names.MemoryManager_AutoScrapBuffer_ctor();
  directory->pDirA = 0;
  directory->folderNames = 0;
  directory->fileNames = 0;
  directory->pFileEntryA = 0;
  size_t actual = 0;
  (*input)->methods->seek(*input, 0, 0, &actual);
  unsigned result = (*input)->read(directory, 36, actual);
  if (!result) {
    AutoScrapBuffer entryBuffer;
    entryBuffer.MemoryManager_AutoScrapBuffer_ctor_uint64(sizeof(DirectoryEntryTranslate) * directory->folderCount, 8);
    result = (*input)->flags & 1
                 ? 8
                 : (*input)->methods->read(
                       *input, entryBuffer.data,
                       sizeof(DirectoryEntryTranslate) * directory->folderCount, &actual);
    if (!result) {
      directory->pDirA = reinterpret_cast<DirectoryEntryTranslate *>(entryBuffer.data);
      size_t bytes =
          directory->folderNameSize + directory->GetFileNamesLength();
      if (!abStringsOnly)
        for (unsigned i = 0; i < directory->folderCount; ++i)
          bytes += 20ull * directory->pDirA[i].fileCount;
      AutoScrapBuffer dataBuffer;
      dataBuffer.MemoryManager_AutoScrapBuffer_ctor_uint64(bytes, 8);
      char *folder = dataBuffer.data;
      char *fileNames = folder + directory->folderNameSize;
      char *files = 0;
      directory->folderNames = folder;
      directory->fileNames = fileNames;
      if (!abStringsOnly)
        files = directory->pFileEntryA =
            directory->fileNames + directory->GetFileNamesLength();
      for (unsigned i = 0; i < directory->folderCount && !result; ++i) {
        unsigned char clength = 0;
        result = (*input)->read(&clength, sizeof(clength), actual);
        if (!result) {
          result = (*input)->read(folder, clength, actual);
          if (!result) {
            folder += clength;
            ArchiveStream *stream = *input;
            if (abStringsOnly) {
              size_t span = 16ull * directory->pDirA[i].fileCount;
              result = stream->methods->seek(stream, span, 1, &actual);
            } else {
              result = stream->read(
                  files, 16ull * directory->pDirA[i].fileCount, actual);
              files += 16ull * directory->pDirA[i].fileCount;
            }
          }
        }
      }
      if (!result) {
        result = (*input)->flags & 1
                     ? 8
                     : (*input)->methods->read(*input, directory->fileNames,
                                               directory->GetFileNamesLength(),
                                               &actual);
        if (!result) {
          dataBuffer.swap(directory->names);
          entryBuffer.swap(directory->folders);
        }
      }
      dataBuffer.MemoryManager_AutoScrapBuffer_dtor();
    }
    entryBuffer.MemoryManager_AutoScrapBuffer_dtor();
  }
  directory->eLastError = result;
  return directory;
}
}   // namespace ns_BSResource_Archive2_BSALoader_ctor

// @f4 0x141b743b0  bssystem/BSTBTreeFile.h:1244
struct Pair10 {
    uint64_t a;
    uint64_t b;
    Pair10() : a(0), b(0) {}
};

struct Cursor16 {
    Pair10 slots[16];
    uint64_t vals[8];
    uint32_t depth140;
    Cursor16();
};

// src: PC_PDB_2019 0x141b743b0
Cursor16::Cursor16() : depth140(0) {
    memset(vals, 0, sizeof(vals));
}

// @f4 0x141b74420  bsresource/BSResourceArchive2.cpp:1098
namespace ns_BSResource_SDirectory2_Cursor_ctor {
extern "C" void BSBTreeFile_BPTree_Cursor_ctor_Archive2(void* self);

// The base part of the object.  src: reasoned name
struct BaseObject {
    unsigned char unknown000[0x148];  // 0x000

    BaseObject();
};

// The counter block at 0x148.  src: reasoned name
struct Counters {
    uint64_t first;   // 0x00
    uint32_t second;  // 0x08
    uint32_t flags;   // 0x0c
};

// The small object constructed at 0x168 into the owning object.  src: reasoned name
struct Member168 {
    void* unknown00;  // 0x00
};

extern "C" void BSFixedString_ctor(Member168* member);

inline BaseObject::BaseObject()
{
    BSBTreeFile_BPTree_Cursor_ctor_Archive2(this);
}

// Clears the running counters of the block.  src: reasoned name
inline void ClearCounters(Counters& counters)
{
    counters.first = 0;
    counters.second = 0;
}

// The object being built.  src: reasoned name
struct BuilderObject : BaseObject {
    Counters counters;               // 0x148
    unsigned char unknown158[0x10];  // 0x158
    Member168 member168;             // 0x168
    void* arg170;                    // 0x170

    BuilderObject(void* arg);
};

// Builds the object: clears the counters, sets the default flags, builds the member
// and stores the argument.  src: reasoned name
BuilderObject::BuilderObject(void* apIndex)
{
    ClearCounters(counters);
    counters.flags = 0x100000;
    BSFixedString_ctor(&member168);
    arg170 = apIndex;
}
}   // namespace ns_BSResource_SDirectory2_Cursor_ctor

// @f4 0x141b74470  bsresource/BSResourceArchive2.cpp:711
namespace ns_BSResource_Archive2_Index_CursorWithEntry_ctor {

struct CursorWithEntry
{
	char pad00[0x148];
	volatile unsigned __int64 u148;
	volatile unsigned int u150;
	volatile unsigned int u154;
	char pad158[0x10];
	BSFixedString k168;
};
void BSBTreeFile_BPTree_Cursor_ctor_Archive2(CursorWithEntry* apThis);
void BSFixedString_ctor(void* apThis);

CursorWithEntry* BSResource_Archive2_Index_CursorWithEntry_ctor(CursorWithEntry* apThis)
{
	BSBTreeFile_BPTree_Cursor_ctor_Archive2(apThis);
	apThis->u148 = 0;
	apThis->u150 = 0;
	apThis->u154 = 0x100000;
	BSFixedString_ctor(&apThis->k168);
	return apThis;
}
}   // namespace ns_BSResource_Archive2_Index_CursorWithEntry_ctor

// @f4 0x141b744b0  bsresource/BSResourceArchive2.cpp:79
namespace ns_BSResource_Archive2_DataReader_DataLoader_ctor {
extern "C" void MemoryManager_AutoScrapBuffer_ctor_uint64(void* self, uint32_t size, uint32_t align);

struct DataLoader {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

extern "C" DataLoader* BSResource_Archive2_DataReader_DataLoader_ctor(DataLoader* self, uint64_t aInitialPosition)
{
    MemoryManager_AutoScrapBuffer_ctor_uint64(self, 0x100000, 8);
    self->unk08 = 0;
    self->unk10 = aInitialPosition;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    self->unk18 = aInitialPosition;
    self->unk20 = 0;
    self->unk28 = 0;
    return self;
}
}   // namespace ns_BSResource_Archive2_DataReader_DataLoader_ctor

// @f4 0x141b74590  bsresource/BSResourceArchive2.cpp:549
namespace ns_BSResource_Archive2_Index_Entry_ctor_BSResourceArchive2 {
extern "C" void BSFixedString_ctor_2(void* self, const void* other);

struct Entry {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint8_t unk0c;
    uint8_t unk0d;
    uint16_t unk0e;
    uint8_t unk10[0x10];
    uint8_t unk20[0x10];
};

extern "C" Entry* BSResource_Archive2_Index_Entry_ctor_BSResourceArchive2(Entry* self, const Entry* arRhs)
{
    self->unk00 = arRhs->unk00;
    self->unk04 = arRhs->unk04;
    self->unk08 = arRhs->unk08;
    self->unk0c = arRhs->unk0c;
    self->unk0d = arRhs->unk0d;
    self->unk0e = arRhs->unk0e;
    BSFixedString_ctor_2(&self->unk20, &arRhs->unk20);
    if (arRhs->unk0e != 0) {
        uint8_t* dst = self->unk10;
        if (dst != nullptr) {
            *reinterpret_cast<uint64_t*>(dst) = *reinterpret_cast<const uint64_t*>(arRhs->unk10);
            *reinterpret_cast<uint64_t*>(dst + 8) = *reinterpret_cast<const uint64_t*>(arRhs->unk10 + 8);
        }
    } else {
        uint8_t* dst = self->unk10;
        if (dst != nullptr) {
            *reinterpret_cast<uint64_t*>(dst) = *reinterpret_cast<const uint64_t*>(arRhs->unk10);
            BSFixedString_ctor_2(dst + 8, arRhs->unk10 + 8);
        }
    }
    return self;
}
}   // namespace ns_BSResource_Archive2_Index_Entry_ctor_BSResourceArchive2

// @f4 0x141b74630  bsresource/BSResourceArchive2.cpp:531
namespace ns_BSResource_Archive2_Index_Entry_ctor_BSResourceArchive2_2 {
extern "C" void BSFixedString_ctor(void* self);

struct Entry {
    void* unk00;
    uint32_t unk08;
    uint32_t unk0c;
};

extern "C" Entry* BSResource_Archive2_Index_Entry_ctor_BSResourceArchive2_2(Entry* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self) + 0x20;
    *reinterpret_cast<void**>(p - 0x20) = nullptr;
    *reinterpret_cast<uint32_t*>(p - 0x18) = 0;
    *reinterpret_cast<uint32_t*>(p - 0x14) = 0x100000;
    BSFixedString_ctor(p);
    return self;
}
}   // namespace ns_BSResource_Archive2_Index_Entry_ctor_BSResourceArchive2_2

// @f4 0x141b746e0  bsresource/BSResourceArchive2.cpp:722
namespace ns_BSResource_Archive2_Index_ctor {
extern "C" const uint8_t BSResource_Archive2_Index_vftable_RegisteredEvent[];
extern "C" const uint8_t BSResource_Archive2_Index_vftable_ClearRegistryEvent[];

class BSReadWriteLock {
public:
    BSReadWriteLock() throw();
    volatile uint32_t uiThread;
    volatile uint32_t uiLockCount;
};

class BSBTreeFile {
public:
    class MemoryPager {
    public:
        bool AcquireRoot(void*& arpRoot, uint64_t& aruiOffset, uint32_t& aruiCreated) throw();
    };
};

enum EventResult { kContinue = 0, kStop = 1 };

template <class Traits>
class BSTSmallIndexScatterTable {
public:
    BSTSmallIndexScatterTable(unsigned short ausSize) throw();
    uint8_t data[0x20];
};

template <class T, class Policy>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pObject(0) {}
    T* pObject;
};
struct BSTSmartPointerIntrusiveRefCount {};

template <class A, class B>
struct BSTSmallIndexScatterTableTraits {};

namespace BSResource {

struct Stream;
class AsyncStream;

struct ID {
public:
    ID() : file(0), ext(0), dir(0) {}
    uint32_t file;
    uint32_t ext;
    uint32_t dir;
};

namespace Archive2 {

class RegisteredEvent {};
struct ClearRegistryEvent {};

struct IndexVtblBase {
    void* Vtbl[2];
    IndexVtblBase() throw()
    {
        Vtbl[0] = (void*)BSResource_Archive2_Index_vftable_RegisteredEvent;
        Vtbl[1] = (void*)BSResource_Archive2_Index_vftable_ClearRegistryEvent;
    }
};

class Index : public IndexVtblBase {
public:
    class Pager : public BSBTreeFile::MemoryPager {
    public:
        uint32_t unk;
    };

    struct NameIDAccess {};

    struct Tree {
        Pager* pPager;
        void* pRoot;
        uint64_t uiRootOffset;
        uint32_t uiUnk;
        uint32_t uiHeight;

        Tree(Pager* apPager)
        {
            pPager = apPager;
            (&pRoot)[0] = 0;
            uiRootOffset = 0;
            uiUnk = 0;
            uiHeight = 0;
            void* root = 0;
            uint32_t created = 0;
            bool acquired = pPager->AcquireRoot(root, uiRootOffset, created);
            pRoot = root;
            if (created) {
                *(uint32_t*)((char*)root + 0xFFC) = 0x80000000;
            }
            uiHeight += acquired;
        }
    };

    Index(Pager* apPager);

    BSTSmallIndexScatterTable<BSTSmallIndexScatterTableTraits<ID*, NameIDAccess> > NameTable;
    BSTSmartPointer<Stream, BSTSmartPointerIntrusiveRefCount> DataFileA[256];
    BSTSmartPointer<AsyncStream, BSTSmartPointerIntrusiveRefCount> AsyncDataFileA[256];
    ID DataFileNameIDA[256];
    uint32_t DataFileCount;
    Tree Tr;
    BSReadWriteLock Lock;
};

// src: PC_PDB_2019 0x141b746e0
Index::Index(Pager* apPager)
    : NameTable(512)
    , DataFileCount(0)
    , Tr(apPager)
    , Lock()
{
    (void)*(uint64_t*)&Lock;
}

}
}
}   // namespace ns_BSResource_Archive2_Index_ctor

// @f4 0x141b74860  bsresource/BSResourceArchive2.cpp:487
namespace ns_BSResource_Archive2_Index_Loose_ctor_BSResourceArchive2 {
struct Arg1;
struct Loose;


struct Arg1
{
	unsigned __int64 u0;
	BSFixedString k8;
};

struct Loose
{
	unsigned __int64 pLocation;
	Member8_Object k8;
};

void BSFixedString_ctor_3(void*, void*);

Loose* BSResource_Archive2_Index_Loose_ctor_BSResourceArchive2(Loose* apThis, Arg1* amRhs)
{
	apThis->pLocation = amRhs->u0;
	BSFixedString_ctor_3(&apThis->k8, &amRhs->k8);
	amRhs->u0 = 0;
	return apThis;
}
}   // namespace ns_BSResource_Archive2_Index_Loose_ctor_BSResourceArchive2

// @f4 0x141b748a0  bsresource/BSResourceArchive2.cpp:483
namespace ns_BSResource_Archive2_Index_Loose_ctor_BSResourceArchive2_2 {

// Assigns the reference-counted pointer member at offset 8 from another object.
void BSFixedString_ctor_2(RefPtr* self, const RefPtr* rhs);

struct Loose {
    int64_t pLocation;
    RefPtr unk08;
};

// Copy assignment: copies the first member and assigns the counted pointer.
Loose* BSResource_Archive2_Index_Loose_ctor_BSResourceArchive2_2(Loose* self, const Loose* arRhs)
{
    self->pLocation = arRhs->pLocation;
    BSFixedString_ctor_2(&self->unk08, &arRhs->unk08);
    return self;
}
}   // namespace ns_BSResource_Archive2_Index_Loose_ctor_BSResourceArchive2_2

// @f4 0x141b748d0  bsresource/BSResourceArchive2.cpp:479
namespace ns_BSResource_Archive2_Index_Loose_ctor_Location {
void BSFixedString_ctor_2(void*, void*);

void* BSResource_Archive2_Index_Loose_ctor_Location(void* apArg1, void* apLocation, void* arNameText)
{
    *reinterpret_cast<void**>(apArg1) = apLocation;
    void* temp = apArg1;
    apArg1 = reinterpret_cast<uint8_t*>(apArg1) + 8;
    apLocation = arNameText;
    BSFixedString_ctor_2(apArg1, apLocation);
    return temp;
}
}   // namespace ns_BSResource_Archive2_Index_Loose_ctor_Location

// @f4 0x141b74900  bsresource/BSResourceArchive2.cpp:976
namespace ns_BSResource_Archive2_Manager_ctor {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator*) throw();
void BSTArrayBase_ctor(BSTArrayBase*) throw();

struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase entries;
    void Initialize() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&entries);
    }
};

struct IndexSet {
    union { volatile BSSpinLock lock; volatile uint64_t lockState; };

    ArrayStorage readers;
    ArrayStorage requests;
    ArrayStorage entries;
    bool active;

    IndexSet() {
        lock.owningThread = 0;
        lock.lockCount = 0;
        (void)lockState;
        readers.Initialize();
        requests.Initialize();
        entries.Initialize();
        active = false;
    }
};

struct CacheInterface {
    void* state;
};

struct ArchiveContext {
    void* state;
    CacheInterface cache;
    unsigned char data[0x1c50];
};

void BSBTreeFile_MemoryPager_ctor(uint32_t*, uint32_t, uint32_t);
void BSResource_Archive2_Index_ctor(ArchiveContext*, uint32_t*);
void BSTEventSource_BSResource_Archive2_RegisteredEvent_RegisterSink(IndexSet*, ArchiveContext*);
void BSTEventSource_BSResource_Archive2_ClearRegistryEvent_RegisterSink(IndexSet*, CacheInterface*);
extern const char BSTScatterTableKernel_deadbeef_BSFixedString_BSTSetKeyValuePolicy[], str_MemoryCacheLocation[];

namespace BSResource {
namespace Archive2 {
class Manager;
}
}

extern BSResource::Archive2::Manager* BSTSingletonSDMBase_pinstanceS_Archive2;

class __declspec(novtable) CacheLocationBase_BSResource_MemoryFileLocation_ctor {
public:
    CacheLocationBase_BSResource_MemoryFileLocation_ctor(const char*) throw();
    virtual void Open() = 0;
};

namespace BSResource {
namespace Archive2 {
struct ArchivePrefix {
    ArchivePrefix(Manager* owner) {
        BSTSingletonSDMBase_pinstanceS_Archive2 = owner;
        BSBTreeFile_MemoryPager_ctor(&limit, 0, 4096);
        BSResource_Archive2_Index_ctor(&context, &limit);
    }

    unsigned char state[4];
    uint32_t limit;
    ArchiveContext context;
};

struct CacheData {
    CacheData() {
        cachePath = BSTScatterTableKernel_deadbeef_BSFixedString_BSTSetKeyValuePolicy;
        cacheOffsets[0] = cacheOffsets[1] = 0;
        cacheOffsets[2] = 0;
        cacheOwner = 0;
        cacheEntries.Initialize();
    }

    unsigned char cacheState[0xc];
    uint32_t cacheOffsets[3];
    const char* cachePath;
    unsigned char locationState[8];
    void* cacheOwner;
    ArrayStorage cacheEntries;
};

class Manager : private ArchivePrefix { // src: nested MemoryCacheLocation vtable
public:
    Manager();

private:
    class MemoryCacheLocation : public CacheLocationBase_BSResource_MemoryFileLocation_ctor {
    public:
        MemoryCacheLocation(const char* name) throw() : CacheLocationBase_BSResource_MemoryFileLocation_ctor(name) {}
        virtual void Open();
    };

    IndexSet primary;
    IndexSet secondary;
    IndexSet deferred;
    IndexSet cached;
    CacheData cacheData;
    MemoryCacheLocation cacheLocation;
};

Manager::Manager() : ArchivePrefix(this), cacheLocation(str_MemoryCacheLocation) {
    BSTEventSource_BSResource_Archive2_RegisteredEvent_RegisterSink(&primary, &context);
    ArchiveContext* archive = &context;
    BSTEventSource_BSResource_Archive2_ClearRegistryEvent_RegisterSink(&cached, archive ? &context.cache : 0);
}
}
}
}   // namespace ns_BSResource_Archive2_Manager_ctor

// @f4 0x141b74b40  bsresource/BSResourceArchive2.cpp:967
namespace ns_BSResource_Archive2_Manager_MemoryCacheLocation_ctor {
struct MemoryCacheLocation;

struct MemoryCacheLocation
{
	void** pVtable;
};

extern char str_MemoryCacheLocation[];
extern void* BSResource_Archive2_Manager_MemoryCacheLocation_vftable[];
void BSResource_MemoryFileLocation_ctor(MemoryCacheLocation*, void*);

MemoryCacheLocation* BSResource_Archive2_Manager_MemoryCacheLocation_ctor(MemoryCacheLocation* apThis)
{
	BSResource_MemoryFileLocation_ctor(apThis, str_MemoryCacheLocation);
	apThis->pVtable = BSResource_Archive2_Manager_MemoryCacheLocation_vftable;
	return apThis;
}
}   // namespace ns_BSResource_Archive2_Manager_MemoryCacheLocation_ctor

// @f4 0x141b74bc0  bsresource/BSResourceArchive2.cpp:696
namespace ns_BSResource_Archive2_Index_Pager_ctor {
void BSBTreeFile_MemoryPager_ctor(void*, void*, int);

void* BSResource_Archive2_Index_Pager_ctor(void* apArg1, void* aPageCount)
{
    BSBTreeFile_MemoryPager_ctor(apArg1, aPageCount, 0x1000);
    return apArg1;
}
}   // namespace ns_BSResource_Archive2_Index_Pager_ctor

// @f4 0x141b74be0  bsresource/BSResourceArchive2.cpp:1326
namespace ns_BSResource_Archive2_ReaderStream_StandardContext_ctor {
extern "C" void* BSSystemFileStreamer_GetThreadEventFlag(void* self);
extern "C" void* memset_2(void* dst, int val, size_t size);

struct StandardContext {
    uint8_t unk00[0x58];
    void* unk58;
    void* unk60;
    void* unk68;
    uint8_t unk70[8];
    void* unk78;
    void* unk80;
    void* unk88;
    uint32_t unk90;
    uint32_t unk94;
    uint32_t unk98;
    uint32_t unk9c;
    uint32_t unka0;
    uint32_t unka4;
    uint32_t unka8;
    uint32_t unkac;
};

extern "C" StandardContext* BSResource_Archive2_ReaderStream_StandardContext_ctor(StandardContext* self, void* apBufferBase, uint32_t aInputBufferSize, uint32_t aInputBufferCount, uint32_t aOutputBufferSize, uint32_t aCompressedSize)
{
    uint32_t r10d = aInputBufferSize * aInputBufferCount;
    self->unk68 = static_cast<uint8_t*>(apBufferBase) + r10d;
    self->unk78 = BSSystemFileStreamer_GetThreadEventFlag(self);
    self->unk90 = aInputBufferSize;
    self->unk94 = aOutputBufferSize;
    self->unk98 = 0;
    self->unk9c = aCompressedSize;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    self->unka0 = aCompressedSize;
    self->unka4 = 0;
    self->unka8 = 0;
    self->unkac = 0;
    self->unk58 = apBufferBase;
    void* rax = nullptr;
    if (aInputBufferCount != 1) {
        rax = static_cast<uint8_t*>(apBufferBase) + aInputBufferSize;
    }
    self->unk80 = nullptr;
    self->unk88 = nullptr;
    self->unk60 = rax;
    memset_2(self, 0, 0x58);
    return self;
}
}   // namespace ns_BSResource_Archive2_ReaderStream_StandardContext_ctor

// @f4 0x141b74d30  bsresource/BSResourceArchive2.cpp:153
namespace ns_BSResource_Archive2_DataReader_StringLoader_ctor {
// BSResource::Archive2::DataReader::StringLoader constructor.
// src: PDB 1.10.155 (StringLoader::StringLoader)

namespace MemoryManager {
class AutoScrapBuffer {
public:
    AutoScrapBuffer(unsigned __int64 size, unsigned __int64 alignment);
    void* buffer;
};
}

namespace BSResource {

class Stream;

enum ErrorCode {
    kErrorCode_None = 0,
};

}

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pointer(0) {}
    T* pointer;
};

namespace BSResource {
namespace Archive2 {
namespace DataReader {

class StringLoader {
public:
    StringLoader(const BSTSmartPointer<Stream>& stream, void* data, unsigned int size);
    ErrorCode NextString(const BSTSmartPointer<Stream>& stream);

    MemoryManager::AutoScrapBuffer buffer;  // 0x0000
    BSTSmartPointer<Stream> streamData;     // 0x0008
    void* begin;                            // 0x0010
    void* cursor;                           // 0x0018
    unsigned __int64 unknown20;             // 0x0020
    unsigned __int64 unknown28;             // 0x0028
    unsigned char unknown30[0x104];         // 0x0030
    unsigned int size;                      // 0x0134
    unsigned int unknown138;                // 0x0138
};

}
}
}

BSResource::Archive2::DataReader::StringLoader::StringLoader(
    const BSTSmartPointer<BSResource::Stream>& arspStream, void* aStringTableOffset, unsigned int aTotalStrings)
    : buffer(0x100000, 8)
{
    begin = aStringTableOffset;
    cursor = aStringTableOffset;
    unknown20 = 0;
    unknown28 = 0;
    size = aTotalStrings;
    unknown138 = 0;
    NextString(arspStream);
}
}   // namespace ns_BSResource_Archive2_DataReader_StringLoader_ctor

// @f4 0x141b74e70  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_ArchiveRegisteredEvent {
struct BSTEventSinkBSResource_ArchiveRegisteredEvent;  // BSTEventSink<BSResource::ArchiveRegisteredEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BSResource::ArchiveRegisteredEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSResource_ArchiveRegisteredEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_ArchiveRegisteredEvent();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBSResource_ArchiveRegisteredEventPtrArray::BSTArray_dtor_ArchiveRegisteredEvent()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_ArchiveRegisteredEvent

// @f4 0x141b74eb0  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_ClearRegistryEvent {
struct BSTEventSinkBSResource_Archive2_ClearRegistryEvent;  // BSTEventSink<BSResource::Archive2::ClearRegistryEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BSResource::Archive2::ClearRegistryEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSResource_Archive2_ClearRegistryEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_ClearRegistryEvent();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBSResource_Archive2_ClearRegistryEventPtrArray::BSTArray_dtor_ClearRegistryEvent()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_ClearRegistryEvent

// @f4 0x141b74ef0  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_RegisteredEvent {
struct BSTEventSinkBSResource_Archive2_RegisteredEvent;  // BSTEventSink<BSResource::Archive2::RegisteredEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BSResource::Archive2::RegisteredEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSResource_Archive2_RegisteredEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_RegisteredEvent();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBSResource_Archive2_RegisteredEventPtrArray::BSTArray_dtor_RegisteredEvent()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_RegisteredEvent

// @f4 0x141b74f30  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_StreamOpenedEvent {
struct BSTEventSinkBSResource_Archive2_StreamOpenedEvent;  // BSTEventSink<BSResource::Archive2::StreamOpenedEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BSResource::Archive2::StreamOpenedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSResource_Archive2_StreamOpenedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_StreamOpenedEvent();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBSResource_Archive2_StreamOpenedEventPtrArray::BSTArray_dtor_StreamOpenedEvent()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_StreamOpenedEvent

// @f4 0x141b74f70  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSResource_SDirectory2_Cursor_BSTArrayHeapAllocator_dtor {
struct BSResource_SDirectory2_Cursor;  // BSResource::SDirectory2::Cursor
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSResource::SDirectory2::Cursor*, BSTArrayHeapAllocator>
struct BSResource_SDirectory2_CursorPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSResource_SDirectory2_Cursor_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSResource_SDirectory2_CursorPtrArray::BSTArray_BSResource_SDirectory2_Cursor_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSResource_SDirectory2_Cursor_BSTArrayHeapAllocator_dtor

// @f4 0x141b75040
namespace ns_BSTEventSource_BSResource_ArchiveRegisteredEvent_dtor {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_BSResource_ArchiveRegisteredEvent_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace ns_BSTEventSource_BSResource_ArchiveRegisteredEvent_dtor

// @f4 0x141b750e0
namespace ns_BSTEventSource_BSResource_Archive2_ClearRegistryEvent_dtor {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_BSResource_Archive2_ClearRegistryEvent_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace ns_BSTEventSource_BSResource_Archive2_ClearRegistryEvent_dtor

// @f4 0x141b75180
namespace ns_BSTEventSource_BSResource_Archive2_RegisteredEvent_dtor {
void BSTArrayBase_dtor(BSTArrayBase *base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator *allocator);

struct ArrayEntry {
  BSTArrayHeapAllocator allocator;
  BSTArrayBase base;

  ~ArrayEntry() throw() {
    if (allocator.data) {
      allocator.Deallocate();
      base.size = 0;
    }
    BSTArrayBase_dtor(&base);
    BSTArrayHeapAllocator_dtor(&allocator);
  }
};

// src: reasoned name: object owning three engine arrays.
struct ArrayOwner {
  void *vtable;
  ArrayEntry first;
  ArrayEntry second;
  ArrayEntry third;

  ~ArrayOwner() throw();
};

ArrayOwner::~ArrayOwner() throw() {}
}   // namespace ns_BSTEventSource_BSResource_Archive2_RegisteredEvent_dtor

// @f4 0x141b75220
namespace ns_BSTEventSource_BSResource_Archive2_StreamOpenedEvent_dtor {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_BSResource_Archive2_StreamOpenedEvent_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace ns_BSTEventSource_BSResource_Archive2_StreamOpenedEvent_dtor

// @f4 0x141b752c0  bscore/BSTObjectArena.h:149
namespace ns_BSTObjectArena_dtor_Archive2 {
extern "C" void BSFixedString_dtor(void* str);
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);
extern "C" void BSTObjectArenaScrapAllocBase_dtor(void* q);

struct Item {
    uint8_t pad00[0x0e];
    uint16_t flag0e;
    uint64_t pad10;
    void* s1;
    void* s2;
    ~Item() {
        if (flag0e == 0) {
            BSFixedString_dtor(&s1);
        }
        BSFixedString_dtor(&s2);
    }
};
struct Page { Item items[32]; Page* next; };
struct ChunkQueue {
    uint64_t unk00; Page* head; Page** tailNext; Page* tail;
    Page* freeList; Item* headPtr; Item* curItem; uint32_t count;
    void PopFrontPage(Page* cur, Page* next) {
        if (cur == tail) { headPtr = NULL; curItem = NULL; tailNext = &head; tail = NULL; }
        else { curItem = next->items; }
        BSTObjectArenaScrapAlloc_Deallocate(this, cur); head = next;
    }
    ~ChunkQueue();
};

// Destroys remaining items and releases active and free-list pages.
// src: reasoned name
ChunkQueue::~ChunkQueue() {
    while (count != 0) { curItem->~Item(); Page* cur = head; ++curItem; if (curItem >= &cur->items[32]) PopFrontPage(cur, cur->next); --count; }
    while (head != NULL) { PopFrontPage(head, head->next); }
    tail = NULL; headPtr = NULL; curItem = NULL; tailNext = &head;
    while (freeList != NULL) { Page* next = freeList->next; BSTObjectArenaScrapAlloc_Deallocate(this, freeList); freeList = next; }
    BSTObjectArenaScrapAllocBase_dtor(this);
}
}   // namespace ns_BSTObjectArena_dtor_Archive2

// @f4 0x141b75460  bsresource/BSResourceArchive2.cpp:1216
namespace ns_BSResource_Archive2_AsyncReaderStream_dtor {

struct AsyncStream
{
    virtual void Destroy(uint32_t flags) throw();
    char pad08[4];
    volatile long refs;     // 0x0c
};

// Smart pointer to a reference-counted stream (count in the upper 20 bits of refs).
struct StreamPtr
{
    ~StreamPtr() throw()
    {
        AsyncStream* s = stream;
        if (s)
        {
            long old = s->refs;
            long expected, desired;
            do
            {
                expected = old;
                desired = expected - 0x1000;
                old = _InterlockedCompareExchange(&s->refs, desired, expected);
            } while (old != expected);
            if ((desired & 0xfffff000) == 0)
                s->Destroy(1);
        }
    }

    AsyncStream* stream;
};

namespace BSResource
{
    // src: RTTI (class name)
    class StreamBase
    {
    public:
        virtual ~StreamBase() throw() {}

        uint32_t size;          // 0x08
        uint32_t pad0c;
        uint64_t pad10;
    };

    namespace Archive2
    {
        // src: RTTI (class name)
        class AsyncReaderStream : public StreamBase
        {
        public:
            virtual ~AsyncReaderStream() throw();

            StreamPtr stream;     // 0x18
            char pad20[0x30 - 0x20];
            BSFixedString name;             // 0x30
        };
    }
}

BSResource::Archive2::AsyncReaderStream::~AsyncReaderStream() throw()
{
}
}   // namespace ns_BSResource_Archive2_AsyncReaderStream_dtor

// @f4 0x141b754e0  bsresource/BSResourceArchive2.cpp:324
namespace ns_BSResource_Archive2_BSALoader_dtor {
// src: reasoned name
struct AutoScrapBuffer {
    char unknown000[1];
};

struct Second {
    char unknown000[1];
};

// An object with members at +0x30 and +0x38.  src: reasoned name
struct BSALoader {
    char unknown000[0x30];
    AutoScrapBuffer EntryBuffer;
    char unknown031[0x7];
    Second DataBuffer;

    void BSResource_Archive2_BSALoader_dtor();
};

void MemoryManager_AutoScrapBuffer_dtor(Second* second);
void MemoryManager_AutoScrapBuffer_dtor(AutoScrapBuffer* first);

// Tears the members down, last first.
void BSALoader::BSResource_Archive2_BSALoader_dtor()
{
    MemoryManager_AutoScrapBuffer_dtor(&DataBuffer);
    MemoryManager_AutoScrapBuffer_dtor(&EntryBuffer);
}
}   // namespace ns_BSResource_Archive2_BSALoader_dtor

// @f4 0x141b75510
namespace ns_BSResource_SDirectory2_Cursor_dtor {
extern "C" {
    void BSFixedString_dtor(void* self);
}

struct Cursor {
    uint8_t unk00[0x156];
    uint16_t flag_156;
    uint8_t unk158[0x8];
};

extern "C" void BSResource_SDirectory2_Cursor_dtor(Cursor* self)
{
    if (self->flag_156 == 0) {
        BSFixedString_dtor((uint8_t*)self + 0x160);
    }
    BSFixedString_dtor((uint8_t*)self + 0x168);
}
}   // namespace ns_BSResource_SDirectory2_Cursor_dtor

// @f4 0x141b75540  bsresource/BSResourceArchive2.cpp:713
namespace ns_BSResource_Archive2_Index_CursorWithEntry_dtor {
extern "C" {
    void BSFixedString_dtor(void* self);
}

struct CursorWithEntry {
    uint8_t unk00[0x156];
    uint16_t flag_156;
    uint8_t unk158[0x8];
};

extern "C" void BSResource_Archive2_Index_CursorWithEntry_dtor(CursorWithEntry* self)
{
    if (self->flag_156 == 0) {
        BSFixedString_dtor((uint8_t*)self + 0x160);
    }
    BSFixedString_dtor((uint8_t*)self + 0x168);
}
}   // namespace ns_BSResource_Archive2_Index_CursorWithEntry_dtor

// @f4 0x141b75570  bsresource/BSResourceArchive2.cpp:81
namespace ns_BSResource_Archive2_DataReader_DataLoader_dtor {
class Stream
{
public:
	virtual void DeletingDestructor(uint32_t a_flags);  // 00

	void Release()
	{
		long current = state;
		long expected;
		long newValue;
		do {
			expected = current;
			newValue = expected - 0x1000;
			current = _InterlockedCompareExchange(&state, newValue, expected);
		} while (current != expected);
		if ((newValue & 0xFFFFF000) == 0)
			DeletingDestructor(1);
	}

	uint32_t unk08;  // 08
	long     state;  // 0C
};

class DataLoader
{
public:
	void MemoryManager_AutoScrapBuffer_dtor();  // base cleanup
	void BSResource_Archive2_DataReader_DataLoader_dtor();

	uint64_t        unk00;     // 00
	Stream* resource;  // 08
};

void DataLoader::BSResource_Archive2_DataReader_DataLoader_dtor()
{
	if (resource)
		resource->Release();
	MemoryManager_AutoScrapBuffer_dtor();
}
}   // namespace ns_BSResource_Archive2_DataReader_DataLoader_dtor

// @f4 0x141b755d0  bsresource/BSResourceArchive2.cpp:579
namespace ns_BSResource_Archive2_Index_Entry_dtor {
void BSFixedString_dtor(void* object);

struct Entry {
    char unk00[0xe];
    unsigned short shared;  // 0e
    char unk10[8];
    char first[8];          // 18
    char second[8];         // 20
};

// src: reasoned; destroys the +0x18 member unless shared, then the +0x20 member. Name unknown.
void BSResource_Archive2_Index_Entry_dtor(Entry* object)
{
    if (object->shared == 0) {
        BSFixedString_dtor(object->first);
    }
    BSFixedString_dtor(object->second);
}
}   // namespace ns_BSResource_Archive2_Index_Entry_dtor

// @f4 0x141b75600
namespace ns_BSResource_Archive2_Index_dtor {
struct RefObject
{
    virtual ~RefObject();

    uint32_t unk08;
    long refCountAndFlags;

    void DecRef()
    {
        long current = refCountAndFlags;
        long expected;
        long released;
        do {
            expected = current;
            released = expected - 0x1000;
            current = _InterlockedCompareExchange(&refCountAndFlags, released, expected);
        } while (current != expected);
        if ((released & 0xFFFFF000) == 0) {
            delete this;
        }
    }
};

struct Index
{
    void* registeredSinkVtable;
    void* clearSinkVtable;
    uint64_t unk10;
    void* unk18;
    uint64_t unk20;
    uint64_t unk28;
    RefObject* entries30[256];
    RefObject* entries830[256];
};

void BSTSmallIndexScatterTableUtil_DeleteTable(void* arg);

extern void* BSTEventSink_BSResource_Archive2_ClearRegistryEvent_vftable;
extern void* BSTEventSink_BSResource_Archive2_RegisteredEvent_vftable;

void BSResource_Archive2_Index_dtor(Index* object)
{
    uint32_t count = 0xff;
    RefObject** current = &object->entries830[256];
    int remaining = (int)count;
    do {
        current -= 1;
        RefObject* entry = *current;
        if (entry) {
            entry->DecRef();
        }
    } while (--remaining >= 0);

    remaining = (int)count;
    current = &object->entries30[256];
    do {
        current -= 1;
        RefObject* entry = *current;
        if (entry) {
            entry->DecRef();
        }
    } while (--remaining >= 0);

    BSTSmallIndexScatterTableUtil_DeleteTable(object->unk18);
    object->clearSinkVtable = &BSTEventSink_BSResource_Archive2_ClearRegistryEvent_vftable;
    object->registeredSinkVtable = &BSTEventSink_BSResource_Archive2_RegisteredEvent_vftable;
}
}   // namespace ns_BSResource_Archive2_Index_dtor

// @f4 0x141b756f0  bsresource/BSResourceArchive2.cpp:982
namespace ns_BSResource_Archive2_Manager_dtor {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct Manager;
struct Object2;
struct Object3;

struct Manager
{
    ~Manager();
    uint8_t pad0[0x4];
    unsigned char m4; // +0x4
    uint8_t pad5[0x3];
    unsigned char m8; // +0x8
    uint8_t pad9[0x7];
    unsigned char m10; // +0x10
    uint8_t pad11[0x1c57];
    unsigned char m1c68; // +0x1c68
    uint8_t pad1c69[0x57];
    unsigned char m1cc0; // +0x1cc0
    uint8_t pad1cc1[0x57];
    unsigned char m1d18; // +0x1d18
    uint8_t pad1d19[0x57];
    unsigned char m1d70; // +0x1d70
    uint8_t pad1d71[0x5f];
    unsigned char m1dd0; // +0x1dd0
    uint8_t pad1dd1[0x27];
    unsigned char m1df8; // +0x1df8
    uint8_t pad1df9[0x17];
    unsigned char m1e10; // +0x1e10
};

struct Object2
{
    void* m0; // +0x0
};

struct Object3
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    int m10; // +0x10
};

extern unsigned char BSResource_Archive2_Manager_MemoryCacheLocation_vftable[];
extern void* BSTSingletonSDMBase_pinstanceS_Archive2;
void* BSTScatterTableBase_dtor_BSFixedString_BSTSetKeyValuePolicy(void*);
void* BSTArrayBase_dtor(void*);
void* BSTArrayHeapAllocator_Deallocate(Object3*);
void* BSTArrayHeapAllocator_dtor(Object3*);
void* BSFixedString_dtor(void*);
void* BSBTreeFile_MemoryPager_dtor(void*);
void* BSTEventSource_BSResource_ArchiveRegisteredEvent_dtor(void*);
void* BSTEventSource_BSResource_Archive2_ClearRegistryEvent_dtor(void*);
void* BSTEventSource_BSResource_Archive2_RegisteredEvent_dtor(void*);
void* BSTEventSource_BSResource_Archive2_StreamOpenedEvent_dtor(void*);
void* BSResource_Archive2_Index_dtor(void*);
void* BSTEventSource_BSResource_Archive2_ClearRegistryEvent_UnregisterSink(void*, void*);
void* BSTEventSource_BSResource_Archive2_RegisteredEvent_UnregisterSink(void*, void*);
void* BSResource_MemoryFileLocation_dtor(Object2*);

// src: PC_PDB_2019 0x141b756f0
Manager::~Manager()
{
    void* value;
    if (&this->m8 != 0)
    {
        value = &this->m10;
    }
    else
    {
        value = 0;
    }
    BSTEventSource_BSResource_Archive2_ClearRegistryEvent_UnregisterSink(&this->m1d70, value);
    BSTEventSource_BSResource_Archive2_RegisteredEvent_UnregisterSink(&this->m1c68, &this->m8);
    Object2* sub = (Object2*)&this->m1e10;
    sub->m0 = BSResource_Archive2_Manager_MemoryCacheLocation_vftable;
    BSResource_MemoryFileLocation_dtor(sub);
    Object3* sub2 = (Object3*)&this->m1df8;
    void* value14 = sub2->m0;
    if (sub2->m0 != 0)
    {
        void* value12 = sub2->m0;
        if (sub2->m10 != 0)
        {
            int value7 = sub2->m10;
            void* value8 = sub2->m0;
            void* cur = value8;
            unsigned __int64 cur2 = (unsigned int)value7;
            do
            {
                BSFixedString_dtor(cur);
                cur = (uint8_t*)cur + 0x8;
                cur2 = cur2 - 1;
            } while ((cur2) != 0);
            value12 = cur;
        }
        BSTArrayHeapAllocator_Deallocate(sub2);
        sub2->m10 = 0;
        value14 = value12;
    }
    BSTArrayBase_dtor(&sub2->m10);
    BSTArrayHeapAllocator_dtor(sub2);
    BSTScatterTableBase_dtor_BSFixedString_BSTSetKeyValuePolicy(&this->m1dd0);
    BSTEventSource_BSResource_Archive2_ClearRegistryEvent_dtor(&this->m1d70);
    BSTEventSource_BSResource_Archive2_StreamOpenedEvent_dtor(&this->m1d18);
    BSTEventSource_BSResource_ArchiveRegisteredEvent_dtor(&this->m1cc0);
    BSTEventSource_BSResource_Archive2_RegisteredEvent_dtor(&this->m1c68);
    BSResource_Archive2_Index_dtor(&this->m8);
    BSBTreeFile_MemoryPager_dtor(&this->m4);
    BSTSingletonSDMBase_pinstanceS_Archive2 = 0;
}
}   // namespace ns_BSResource_Archive2_Manager_dtor

// @f4 0x141b75890  bsresource/BSResourceArchive2.cpp:158
namespace ns_BSResource_Archive2_DataReader_StringLoader_dtor {
// A reference-counted object whose count lives in the high bits.
struct Stream
{
    void** vtable;            // 0x00
    uint32_t field08;
    long count;               // 0x0c
};

// The owner.
struct StringLoader
{
    unsigned char pad08[8];
    Stream* object;        // 0x08
};

extern "C" void MemoryManager_AutoScrapBuffer_dtor(StringLoader* self);

// Releases one reference and destroys the object when the last one goes.
extern "C" void BSResource_Archive2_DataReader_StringLoader_dtor(StringLoader* self)
{
    Stream* object = self->object;
    if (object != 0)
    {
        long old = object->count;
        long expected;
        long next;
        do
        {
            expected = old;
            next = old - 0x1000;
        }
        while ((old = _InterlockedCompareExchange((long*)&object->count, next, old)) != expected);

        if ((next & 0xfffff000) == 0)
            ((void (*)(Stream*, int))object->vtable[0])(object, 1);
    }

    MemoryManager_AutoScrapBuffer_dtor(self);
}
}   // namespace ns_BSResource_Archive2_DataReader_StringLoader_dtor

// @f4 0x141b758f0  bsresource/BSResourceArchive2.cpp:2029
namespace ns_BSResource_SDirectory2_ThreadCursor_dtor {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

// Free the element storage of a cursor array.  src: PDB 1.10.155
void ClearArray_BSResource_SDirectory2_Cursor_BSTArrayHeapAllocator(void* array, bool clearAll);
// Remove the thread cursor from the thread event source.  src: PDB 1.10.155
void BSThreadEvent_UnregisterSink(void* self);
// BSTArrayBase::~BSTArrayBase  src: PDB 1.10.155
void BSTArrayBase_dtor(BSTArrayBase* base);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  src: PDB 1.10.155
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// vftable of BSResource::SDirectory2::ThreadCursor  src: RTTI
extern const unsigned char BSResource_SDirectory2_ThreadCursor_vftable[];
// vftable of BSTEventSink<BSThreadEvent::ThreadEvent>  src: RTTI
extern const unsigned char BSTEventSink_BSThreadEvent_ThreadEvent_vftable[];
// Singleton instance pointer of ThreadCursor  src: PDB 1.10.155
extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_SDirectory2;

// BSResource::SDirectory2::ThreadCursor  src: PDB 1.10.155
struct ThreadCursor {
    const unsigned char* vftable;              // 0x00
    unsigned char singletonGap[4];             // 0x08
    long lock;                                 // 0x0c  BSNonReentrantSpinLock::uiLock
    BSTArrayHeapAllocator cursorAllocator;     // 0x10 : data, capacity
    BSTArrayBase cursorSize;                   // 0x20 : size
    unsigned int tlsSlot;                      // 0x30
};

// BSResource::SDirectory2::ThreadCursor::~ThreadCursor  src: PDB 1.10.155
void BSResource_SDirectory2_ThreadCursor_dtor(ThreadCursor* self)
{
    self->vftable = BSResource_SDirectory2_ThreadCursor_vftable;
    BSThreadEvent_UnregisterSink(self);

    unsigned int spin = 0;
    long* lock = &self->lock;
    while (_InterlockedCompareExchange(lock, 1, 0) != 0)
    {
        if (spin < 10000)
        {
            ++spin;
            Sleep(0);
        }
        else
        {
            Sleep(1);
        }
    }
    _mm_mfence();

    ClearArray_BSResource_SDirectory2_Cursor_BSTArrayHeapAllocator(&self->cursorAllocator, true);

    if (lock != nullptr)
    {
        _mm_mfence();
        _InterlockedExchange(lock, 0);
    }

    if (self->cursorAllocator.data != nullptr)
    {
        self->cursorAllocator.Deallocate();
        self->cursorSize.size = 0;
    }
    BSTArrayBase_dtor(&self->cursorSize);
    BSTArrayHeapAllocator_dtor(&self->cursorAllocator);

    BSTSingletonSDMBase_pinstanceS_SDirectory2 = 0;
    self->vftable = BSTEventSink_BSThreadEvent_ThreadEvent_vftable;
}
}   // namespace ns_BSResource_SDirectory2_ThreadCursor_dtor

// @f4 0x141b759c0  bssystem/BSTSmartPointer.h:194
namespace ns_BSTSmartPointer_operator_assign_BSResourceArchive2 {
struct AsyncStream {
    virtual void Release(int flag);
    uint8_t unk08[4];
    volatile long refCount;
};

extern "C" AsyncStream** BSTSmartPointer_operator_assign_BSResourceArchive2(AsyncStream** self, AsyncStream** aRhs)
{
    AsyncStream* r9 = *aRhs;
    AsyncStream* r8 = *self;
    if (r9 != r8) {
        if (r9 != nullptr) {
            long eax = r9->refCount;
            long edx;
            do {
                edx = eax;
                long ecx = eax + 0x1000;
                eax = _InterlockedCompareExchange(&r9->refCount, ecx, eax);
            } while (eax != edx);
        }
        *self = r9;
        if (r8 != nullptr) {
            long eax = r8->refCount;
            long edx;
            long ecx;
            do {
                edx = eax;
                ecx = eax - 0x1000;
                eax = _InterlockedCompareExchange(&r8->refCount, ecx, eax);
            } while (eax != edx);
            if ((ecx & 0xfffff000) == 0) {
                r8->Release(1);
            }
        }
    }
    return self;
}
}   // namespace ns_BSTSmartPointer_operator_assign_BSResourceArchive2

// @f4 0x141b75a30  bssystem/BSTSmartPointer.h:175
namespace ns_BSTSmartPointer_operator_assign_SDirectory2 {
void BSReadWriteLock_UnlockRead(void* lock);

// Owner of the lock guarding a context.
struct ContextOwner
{
    uint8_t pad0000[0x1c58];
    uint8_t lock[8];  // 0x1c58
};

// One bound slot.
struct BoundSlot
{
    uint64_t key;
    void* object;  // 0x08
};

// Context whose slots are bound while it is held.
struct BindContext
{
    BoundSlot slots[16];       // 0x000
    uint32_t values[16];       // 0x100
    uint32_t count;            // 0x140
    uint8_t pad144[0x170 - 0x144];
    ContextOwner* owner;       // 0x170

    // Unbinds every slot.
    void Clear()
    {
        if (count)
        {
            uint32_t i = count - 1;
            do
            {
                slots[i].object = 0;
                values[i] = 0;
            } while (i--);
            count = 0;
        }
    }
};

// Holds a context and releases its owner's lock when the context is replaced.
struct BindContextHolder
{
    BindContext* context;

    BindContextHolder& BSTSmartPointer_operator_assign_SDirectory2(BindContext* other);
};

// Switches to another context; the previous one is cleared and its lock released.
BindContextHolder& BindContextHolder::BSTSmartPointer_operator_assign_SDirectory2(BindContext* apRhs)
{
    BindContext* old = context;
    if (apRhs != old)
    {
        context = apRhs;
        if (old)
        {
            old->Clear();
            BSReadWriteLock_UnlockRead(old->owner->lock);
        }
    }
    return *this;
}
}   // namespace ns_BSTSmartPointer_operator_assign_SDirectory2

// @f4 0x141b75bf0  bsresource/BSResourceArchive2.cpp:489
namespace ns_BSResource_Archive2_Index_Loose_operator_assign {
void BSFixedString_operator_assign(void* destination, void* source);

struct Object
{
    uint64_t value;
};

Object* BSResource_Archive2_Index_Loose_operator_assign(Object* object, Object* arRhs)
{
    object->value = arRhs->value;
    BSFixedString_operator_assign(&object->value + 1, &arRhs->value + 1);
    return object;
}
}   // namespace ns_BSResource_Archive2_Index_Loose_operator_assign

// @f4 0x141b75f40  bscore/bstarrayalg.h:114
namespace ns_BSContainer_ArrayElementDeleter_operator_call_BSResource {
struct Arg1;


struct Arg1
{
	char pad00[0x156];
	unsigned short u156;
	char pad158[0x8];
	BSFixedString k160;
	BSFixedString k168;
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void*, void*);

unsigned int BSContainer_ArrayElementDeleter_operator_call_BSResource(void*, Arg1* apThing)
{
	if (apThing)
	{
	if (!apThing->u156)
	{
	apThing->k160.~BSFixedString();
	}
	apThing->k168.~BSFixedString();
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	MemoryManager_Instance_cbuffer.Deallocate(apThing, false);
	}
	return BSContainer::Continue;
}
}   // namespace ns_BSContainer_ArrayElementDeleter_operator_call_BSResource

// @f4 0x141b76010
namespace ns_BSTEventSink_BSThreadEvent_ThreadEvent_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

namespace BSThreadEvent {
    struct ThreadEvent;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UThreadEvent@BSThreadEvent@@@@)
template <>
class BSTEventSink<BSThreadEvent::ThreadEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<BSThreadEvent::ThreadEvent>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<BSThreadEvent::ThreadEvent>* object, unsigned int flags)
{
    object->BSTEventSink<BSThreadEvent::ThreadEvent>::~BSTEventSink();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTEventSink_BSThreadEvent_ThreadEvent_scalar_deleting_dtor

// @f4 0x141b76060
namespace ns_BSResource_Archive2_AsyncReaderStream_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

namespace BSResource {
    namespace Archive2 {
        class AsyncReaderStream;
    }
}

void BSResource_Archive2_AsyncReaderStream_dtor(BSResource::Archive2::AsyncReaderStream* object);  // BSResource::Archive2::AsyncReaderStream's destructor

// src: RTTI (slot 0 of BSResource::Archive2::AsyncReaderStream's vtable, .?AVAsyncReaderStream@Archive2@BSResource@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSResource::Archive2::AsyncReaderStream* object, unsigned int flags)
{
    BSResource_Archive2_AsyncReaderStream_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSResource_Archive2_AsyncReaderStream_scalar_deleting_dtor

// @f4 0x141b760c0
namespace ns_BSResource_AsyncStream_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

// src: RTTI (.?AVStreamBase@BSResource@@)
namespace BSResource {
    class StreamBase {
    public:
        virtual ~StreamBase() {}
    };
}

// src: RTTI (.?AVAsyncStream@BSResource@@)
namespace BSResource {
    class AsyncStream : public BSResource::StreamBase {
    public:
        virtual ~AsyncStream() {}
    };
}

// src: RTTI (slot 0 of BSResource::AsyncStream's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSResource::AsyncStream* object, unsigned int flags)
{
    object->BSResource::AsyncStream::~AsyncStream();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSResource_AsyncStream_scalar_deleting_dtor

// @f4 0x141b76110
namespace ns_BSResource_SDirectory2_Cursor_scalar_deleting_dtor {
struct Cursor;

struct Cursor
{
    uint8_t pad0[0x156];
    unsigned short m156; // +0x156
    uint8_t pad158[0x8];
    unsigned char m160; // +0x160
    uint8_t pad161[0x7];
    unsigned char m168; // +0x168
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_Deallocate(void*, Cursor*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSFixedString_dtor(void*);

Cursor* BSResource_SDirectory2_Cursor_scalar_deleting_dtor(Cursor* apArg1, int apArg2)
{
    if (apArg1->m156 == 0)
    {
        BSFixedString_dtor(&apArg1->m160);
    }
    BSFixedString_dtor(&apArg1->m168);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSResource_SDirectory2_Cursor_scalar_deleting_dtor

// @f4 0x141b76190
namespace ns_BSResource_Archive2_Index_Entry_scalar_deleting_dtor {
struct Entry;

struct Entry
{
    uint8_t pad0[0xe];
    unsigned short me; // +0xe
    uint8_t pad10[0x8];
    unsigned char m18; // +0x18
    uint8_t pad19[0x7];
    unsigned char m20; // +0x20
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_Deallocate(void*, Entry*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSFixedString_dtor(void*);

Entry* BSResource_Archive2_Index_Entry_scalar_deleting_dtor(Entry* apArg1, int apArg2)
{
    if (apArg1->me == 0)
    {
        BSFixedString_dtor(&apArg1->m18);
    }
    BSFixedString_dtor(&apArg1->m20);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSResource_Archive2_Index_Entry_scalar_deleting_dtor

// @f4 0x141b76200
namespace ns_BSResource_Archive2_Index_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

namespace BSResource {
    namespace Archive2 {
        class Index;
    }
}

void BSResource_Archive2_Index_dtor(BSResource::Archive2::Index* object);  // BSResource::Archive2::Index's destructor

// src: RTTI (slot 0 of BSResource::Archive2::Index's vtable, .?AVIndex@Archive2@BSResource@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSResource::Archive2::Index* object, unsigned int flags)
{
    BSResource_Archive2_Index_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSResource_Archive2_Index_scalar_deleting_dtor

// @f4 0x141b76260
namespace ns_BSResource_Archive2_Index_Loose_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedString_dtor(void*, int);

void* BSResource_Archive2_Index_Loose_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSFixedString_dtor((char*)apArg1 + 8, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSResource_Archive2_Index_Loose_scalar_deleting_dtor

// @f4 0x141b762c0
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSResource_Archive2_Manager_dtor(void*, int);

void* BSResource_Archive2_Manager_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSResource_Archive2_Manager_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}

// @f4 0x141b76320
namespace ns_BSResource_Archive2_Manager_MemoryCacheLocation_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void BSResource_MemoryFileLocation_dtor(void* object);

namespace BSResource
{
	namespace Archive2
	{
		namespace Manager
		{
// src: RTTI (BSResource::Archive2::Manager::MemoryCacheLocation, vtable slot 0 is its scalar deleting destructor)
			class MemoryCacheLocation
			{
			public:
				virtual ~MemoryCacheLocation() { BSResource_MemoryFileLocation_dtor(this); }

				void* BSResource_Archive2_Manager_MemoryCacheLocation_scalar_deleting_dtor(unsigned int flags);
			};

			void* MemoryCacheLocation::BSResource_Archive2_Manager_MemoryCacheLocation_scalar_deleting_dtor(unsigned int flags)
			{
				this->MemoryCacheLocation::~MemoryCacheLocation();
				if (flags & 1) {
					if (MemoryManager_Instance_uiinitFence != 2)
						MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
					MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
				}
				return this;
			}
		}
	}
}
}   // namespace ns_BSResource_Archive2_Manager_MemoryCacheLocation_scalar_deleting_dtor

// @f4 0x141b76380
namespace ns_BSResource_Archive2_ReaderStream_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

namespace BSResource {
    namespace Archive2 {
        class ReaderStream;
    }
}

void BSResource_Archive2_ReaderStream_dtor(BSResource::Archive2::ReaderStream* object);  // BSResource::Archive2::ReaderStream's destructor

// src: RTTI (slot 0 of BSResource::Archive2::ReaderStream's vtable, .?AVReaderStream@Archive2@BSResource@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSResource::Archive2::ReaderStream* object, unsigned int flags)
{
    BSResource_Archive2_ReaderStream_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSResource_Archive2_ReaderStream_scalar_deleting_dtor

// @f4 0x141b763e0
namespace ns_BSResource_Archive2_ReaderStream_StandardContext_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void inflateEnd_2(void*, int);

void* BSResource_Archive2_ReaderStream_StandardContext_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    inflateEnd_2(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSResource_Archive2_ReaderStream_StandardContext_scalar_deleting_dtor

// @f4 0x141b76440
namespace ns_BSResource_Stream_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

// src: RTTI (.?AVStreamBase@BSResource@@)
namespace BSResource {
    class StreamBase {
    public:
        virtual ~StreamBase() {}
    };
}

// src: RTTI (.?AVStream@BSResource@@)
namespace BSResource {
    class Stream : public BSResource::StreamBase {
    public:
        virtual ~Stream() {}
    };
}

// src: RTTI (slot 0 of BSResource::Stream's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSResource::Stream* object, unsigned int flags)
{
    object->BSResource::Stream::~Stream();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSResource_Stream_scalar_deleting_dtor

// @f4 0x141b76490
namespace ns_BSResource_StreamBase_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

// src: RTTI (.?AVStreamBase@BSResource@@)
namespace BSResource {
    class StreamBase {
    public:
        virtual ~StreamBase() {}
    };
}

// src: RTTI (slot 0 of BSResource::StreamBase's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSResource::StreamBase* object, unsigned int flags)
{
    object->BSResource::StreamBase::~StreamBase();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSResource_StreamBase_scalar_deleting_dtor

// @f4 0x141b764e0
namespace ns_BSResource_SDirectory2_ThreadCursor_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

namespace BSResource {
    namespace SDirectory2 {
        class ThreadCursor;
    }
}

void BSResource_SDirectory2_ThreadCursor_dtor(BSResource::SDirectory2::ThreadCursor* object);  // BSResource::SDirectory2::ThreadCursor's destructor

// src: RTTI (slot 0 of BSResource::SDirectory2::ThreadCursor's vtable, .?AVThreadCursor@SDirectory2@BSResource@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSResource::SDirectory2::ThreadCursor* object, unsigned int flags)
{
    BSResource_SDirectory2_ThreadCursor_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSResource_SDirectory2_ThreadCursor_scalar_deleting_dtor

// @f4 0x141b76560  bscore/BSTArray.inl:584
namespace ns_BSTArray_Add_ArchiveRegisteredEvent {
struct BSTEventSinkBSResource_ArchiveRegisteredEvent;  // BSTEventSink<BSResource::ArchiveRegisteredEvent>

// BSTArray<BSTEventSink<BSResource::ArchiveRegisteredEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSResource_ArchiveRegisteredEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(BSTEventSinkBSResource_ArchiveRegisteredEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkBSResource_ArchiveRegisteredEventPtrArray::Add(BSTEventSinkBSResource_ArchiveRegisteredEvent* const& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkBSResource_ArchiveRegisteredEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkBSResource_ArchiveRegisteredEvent**>(data)[index]) BSTEventSinkBSResource_ArchiveRegisteredEvent*(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_Add_ArchiveRegisteredEvent

// @f4 0x141b765c0  bscore/BSTArray.inl:584
namespace ns_BSTArray_Add_ClearRegistryEvent {
struct BSTEventSinkBSResource_Archive2_ClearRegistryEvent;  // BSTEventSink<BSResource::Archive2::ClearRegistryEvent>

// BSTArray<BSTEventSink<BSResource::Archive2::ClearRegistryEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSResource_Archive2_ClearRegistryEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(BSTEventSinkBSResource_Archive2_ClearRegistryEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkBSResource_Archive2_ClearRegistryEventPtrArray::Add(BSTEventSinkBSResource_Archive2_ClearRegistryEvent* const& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkBSResource_Archive2_ClearRegistryEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkBSResource_Archive2_ClearRegistryEvent**>(data)[index]) BSTEventSinkBSResource_Archive2_ClearRegistryEvent*(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_Add_ClearRegistryEvent

// @f4 0x141b76620  bscore/BSTArray.inl:584
namespace ns_BSTArray_Add_RegisteredEvent {
struct BSTEventSinkBSResource_Archive2_RegisteredEvent;  // BSTEventSink<BSResource::Archive2::RegisteredEvent>

// BSTArray<BSTEventSink<BSResource::Archive2::RegisteredEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSResource_Archive2_RegisteredEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(BSTEventSinkBSResource_Archive2_RegisteredEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkBSResource_Archive2_RegisteredEventPtrArray::Add(BSTEventSinkBSResource_Archive2_RegisteredEvent* const& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkBSResource_Archive2_RegisteredEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkBSResource_Archive2_RegisteredEvent**>(data)[index]) BSTEventSinkBSResource_Archive2_RegisteredEvent*(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_Add_RegisteredEvent

// @f4 0x141b76680  bscore/BSTArray.inl:584
namespace ns_BSTArray_Add_StreamOpenedEvent {
struct BSTEventSinkBSResource_Archive2_StreamOpenedEvent;  // BSTEventSink<BSResource::Archive2::StreamOpenedEvent>

// BSTArray<BSTEventSink<BSResource::Archive2::StreamOpenedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSResource_Archive2_StreamOpenedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(BSTEventSinkBSResource_Archive2_StreamOpenedEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkBSResource_Archive2_StreamOpenedEventPtrArray::Add(BSTEventSinkBSResource_Archive2_StreamOpenedEvent* const& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkBSResource_Archive2_StreamOpenedEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkBSResource_Archive2_StreamOpenedEvent**>(data)[index]) BSTEventSinkBSResource_Archive2_StreamOpenedEvent*(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_Add_StreamOpenedEvent

// @f4 0x141b766e0  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSResource_SDirectory2_Cursor_BSTArrayHeapAllocator_Add {
struct BSResource_SDirectory2_Cursor;  // BSResource::SDirectory2::Cursor

// BSTArray<BSResource::SDirectory2::Cursor*, BSTArrayHeapAllocator>
struct BSResource_SDirectory2_CursorPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(BSResource_SDirectory2_Cursor* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSResource_SDirectory2_CursorPtrArray::Add(BSResource_SDirectory2_Cursor* const& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSResource_SDirectory2_Cursor*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSResource_SDirectory2_Cursor**>(data)[index]) BSResource_SDirectory2_Cursor*(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_BSResource_SDirectory2_Cursor_BSTArrayHeapAllocator_Add

// @f4 0x141b76740  bscore/BSTObjectArena.h:176
namespace ns_BSTObjectArena_Add_Archive2 {
// src: PDB 1.10.155
struct BSStringPoolEntry;


struct ResourceID {
    unsigned int uiFile;
    unsigned int uiExt;
    unsigned int uiDir;
};

struct EntryHeader {
    ResourceID NameID;
    unsigned char DataFileIndex;
    unsigned char ChunkCount;
    unsigned short ChunkOffsetOrType;
};

struct Entry {
    EntryHeader Header;
    char Buffer[16];
    BSFixedString StringName;
};

struct ObjectArena {
    ScrapHeap* pScrapHeap;
    void* pHead;
    void* ppTail;
    void* pCurr;
    void* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned int Size;
};

extern "C" Entry* BSTObjectArena_Reserve_Archive2(ObjectArena* arena);
extern "C" void BSFixedString_ctor_2(BSFixedString* dst, const BSFixedString* src);

// BSTObjectArena<BSResource::Archive2::Index::Entry,BSTObjectArenaScrapAlloc,32>::Add  // src: PDB 1.10.155
unsigned int BSTObjectArena_Add_Archive2(ObjectArena* arena, const Entry* arElem)
{
    Entry* p = BSTObjectArena_Reserve_Archive2(arena);
    if (p != nullptr) {
        p->Header.NameID.uiFile = arElem->Header.NameID.uiFile;
        p->Header.NameID.uiExt = arElem->Header.NameID.uiExt;
        p->Header.NameID.uiDir = arElem->Header.NameID.uiDir;
        p->Header.DataFileIndex = arElem->Header.DataFileIndex;
        p->Header.ChunkCount = arElem->Header.ChunkCount;
        p->Header.ChunkOffsetOrType = arElem->Header.ChunkOffsetOrType;
        BSFixedString_ctor_2(&p->StringName, &arElem->StringName);
        if (arElem->Header.ChunkOffsetOrType != 0) {
            char* outBuffer = p->Buffer;
            if (outBuffer != nullptr) {
                *(BSStringPoolEntry**)outBuffer = *(BSStringPoolEntry**)&arElem->Buffer[0];
                *(BSStringPoolEntry**)&outBuffer[8] = *(BSStringPoolEntry**)&arElem->Buffer[8];
            }
        } else {
            char* outBuffer = p->Buffer;
            if (outBuffer != nullptr) {
                *(BSStringPoolEntry**)outBuffer = *(BSStringPoolEntry**)&arElem->Buffer[0];
                BSFixedString_ctor_2((BSFixedString*)&outBuffer[8], (const BSFixedString*)&arElem->Buffer[8]);
            }
        }
    }
    return arena->Size - 1;
}
}   // namespace ns_BSTObjectArena_Add_Archive2

// @f4 0x141b767f0  bsresource/BSResourceArchive2.cpp:830
namespace ns_BSResource_Archive2_Index_AddDataFile {
// src: PC_PDB_2019 0x141b767f0

namespace BSResource
{
    struct ID;

    class Stream;
    class AsyncStream;
}

// The refcount policy of the engine's smart pointer.  src: RTTI (template argument)
struct BSTSmartPointerIntrusiveRefCount
{
};

// A pointer that keeps its target alive while it holds it.  src: PC_PDB_2019
template <class T, class TRefCountPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer const& operator=(BSTSmartPointer const& arspOther);
    T* operator->() const { return pPtr; }

    T* pPtr;                             // 0x00
};

namespace BSResource
{
    // The file part of an ID: the 64-bit name hash, as the archive stores it.
    struct FileID
    {
        unsigned int uiFile0;            // 0x00  low half of the name hash
        unsigned int uiFile1;            // 0x04  high half of the name hash

        unsigned __int64 GetFile() const { return ((unsigned __int64)uiFile1 << 32) | uiFile0; }
        void SetFile(unsigned __int64 auiFile)
        {
            uiFile0 = (unsigned int)auiFile;
            uiFile1 = (unsigned int)(auiFile >> 32);
        }
    };

    // A resource name: the hash plus the directory the name lives in.
    struct ID : FileID
    {
        unsigned int uiDir;              // 0x08
    };
}

// The empty-table sentinel a fresh scatter table points at.
extern uint32_t BSTSmallIndexScatterTableUtil_uiInvalidTableA[];

// The table's key accessor, taken straight from the traits argument.
template <class T, class TAccess>
struct BSTSmallIndexScatterTableTraits
{
    typedef T Type;
};


// An open-addressed table of indices, keyed by the name IDs of its owner.
template <class Traits>
class BSTSmallIndexScatterTable
{
public:
    typedef typename Traits::Type ItemType;

    // Inserts one index, resizing the table when it is full.
    void Insert(unsigned int aIndex, ItemType const& arItem)
    {
        if (pData == BSTSmallIndexScatterTableUtil_uiInvalidTableA)
        {
            pData = BSTSmallIndexScatterTableUtil::NewTable(2);
            uiFreeCount = 2;
        }
        else if (BaseInsert(aIndex, arItem))
        {
            return;
        }
        else
        {
            Resize(arItem);
        }

        BaseInsert(aIndex, arItem);
    }

private:
    bool BaseInsert(unsigned int aIndex, ItemType const& arItem);
    void Resize(ItemType const& arItem);

public:
    uint8_t pad00[8];                    // 0x00
    unsigned int* pData;                 // 0x08
    unsigned int uiMask;                 // 0x10  (unused here: the table builds it)
    unsigned int uiCapacity;             // 0x14
    unsigned int uiFreeCount;            // 0x18
    unsigned int uiCursor;               // 0x1c
};

namespace BSResource
{
    // The base stream the archive index keeps open for each data file.
    class Stream
    {
    public:
        virtual void Unused00();
        virtual void Unused01();
        virtual void Unused02();
        virtual void Unused03();
        virtual void Unused04();
        virtual void Unused05();
        virtual void Unused06();
        virtual void Unused07();
        virtual void Unused08();
        virtual void Unused09();
        virtual void Unused10();
        virtual void Unused11();
        virtual void Unused12();
        virtual void Unused13();
        virtual void Unused14();
        virtual void Unused15();
        virtual void DoCreateAsync(BSTSmartPointer<AsyncStream, BSTSmartPointerIntrusiveRefCount>& arspAsync);
    };

    class AsyncStream;
}

namespace BSResource
{
    namespace Archive2
    {
        // One archive's file index: the open data files, their names and the
        // index scatter table that maps a name ID to its data file.
        class Index
        {
        public:
            // Pulls the name hash out of an element of the ID array.
            struct NameIDAccess
            {
            };

            void AddDataFile(BSTSmartPointer<Stream, BSTSmartPointerIntrusiveRefCount> const& arspStream,
                             ID const& aNameID,
                             unsigned int aDataFileIndex);

            uint8_t pad00[0x10];             // 0x00  the two event-sink bases
            BSTSmallIndexScatterTable<BSTSmallIndexScatterTableTraits<ID*, NameIDAccess> > NameTable;  // 0x10
            BSTSmartPointer<Stream, BSTSmartPointerIntrusiveRefCount> DataFileA[256];                   // 0x30
            BSTSmartPointer<AsyncStream, BSTSmartPointerIntrusiveRefCount> AsyncDataFileA[256];         // 0x830
            ID DataFileNameIDA[256];                                                                  // 0x1030
            unsigned int DataFileCount;                                                               // 0x1c30
        };

        void Index::AddDataFile(BSTSmartPointer<Stream, BSTSmartPointerIntrusiveRefCount> const& arspStream,
                                ID const& aNameID,
                                unsigned int aDataFileIndex)
        {
            DataFileA[aDataFileIndex] = arspStream;
            arspStream->DoCreateAsync(AsyncDataFileA[aDataFileIndex]);

            if (aDataFileIndex == DataFileCount)
            {
                ID* pNameID = &DataFileNameIDA[aDataFileIndex];
                pNameID->uiDir = aNameID.uiDir;
                pNameID->SetFile(aNameID.GetFile());
                NameTable.Insert(aDataFileIndex, DataFileNameIDA);
                ++DataFileCount;
            }
        }
    }
}
}   // namespace ns_BSResource_Archive2_Index_AddDataFile

// @f4 0x141b76d90  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_ArchiveRegisteredEvent {
struct BSTEventSinkBSResource_ArchiveRegisteredEvent;  // BSTEventSink<BSResource::ArchiveRegisteredEvent>

// BSTArray<BSTEventSink<BSResource::ArchiveRegisteredEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSResource_ArchiveRegisteredEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkBSResource_ArchiveRegisteredEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkBSResource_ArchiveRegisteredEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_ArchiveRegisteredEvent

// @f4 0x141b76dd0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_ClearRegistryEvent {
struct BSTEventSinkBSResource_Archive2_ClearRegistryEvent;  // BSTEventSink<BSResource::Archive2::ClearRegistryEvent>

// BSTArray<BSTEventSink<BSResource::Archive2::ClearRegistryEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSResource_Archive2_ClearRegistryEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkBSResource_Archive2_ClearRegistryEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkBSResource_Archive2_ClearRegistryEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_ClearRegistryEvent

// @f4 0x141b76e10  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_RegisteredEvent {
struct BSTEventSinkBSResource_Archive2_RegisteredEvent;  // BSTEventSink<BSResource::Archive2::RegisteredEvent>

// BSTArray<BSTEventSink<BSResource::Archive2::RegisteredEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSResource_Archive2_RegisteredEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkBSResource_Archive2_RegisteredEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkBSResource_Archive2_RegisteredEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_RegisteredEvent

// @f4 0x141b76e50  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_StreamOpenedEvent {
struct BSTEventSinkBSResource_Archive2_StreamOpenedEvent;  // BSTEventSink<BSResource::Archive2::StreamOpenedEvent>

// BSTArray<BSTEventSink<BSResource::Archive2::StreamOpenedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSResource_Archive2_StreamOpenedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkBSResource_Archive2_StreamOpenedEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkBSResource_Archive2_StreamOpenedEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_StreamOpenedEvent

// @f4 0x141b76e90  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_SDirectory2 {
struct BSResource_SDirectory2_Cursor;  // BSResource::SDirectory2::Cursor

// BSTArray<BSResource::SDirectory2::Cursor*, BSTArrayHeapAllocator>
struct BSResource_SDirectory2_CursorPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSResource_SDirectory2_CursorPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSResource_SDirectory2_Cursor*));
}
}   // namespace ns_BSTArray_AddUninitialized_SDirectory2

// @f4 0x141b772f0  bscore/BSTSmallIndexScatterTable.h:115
namespace ns_BSTSmallIndexScatterTable_BaseInsert_BSResource {
// Inserts an index into a small scatter table: each slot holds (index << 16) | next, 0xFFFFFFFF marks a free slot.

namespace BSResource
{
    struct ID
    {
        uint32_t unk00;
        uint32_t unk04;
        uint32_t unk08;
    };

    namespace Archive2
    {
        class Index
        {
        public:
            struct NameIDAccess
            {
                // src: reasoned name
                static uint32_t GetHash(ID* const& ids, unsigned int index) { return ids[index].unk00; }
            };
        };
    }
}

template <class Container, class Access>
struct BSTSmallIndexScatterTableTraits
{
    typedef Container ContainerType;
    typedef Access AccessType;
};

template <class Traits>
class BSTSmallIndexScatterTable
{
public:
    typedef typename Traits::ContainerType Container;
    typedef typename Traits::AccessType Access;

    enum
    {
        kEmpty = 0xFFFFFFFF,
        kEndOfChain = 0xFFFF
    };

private:
    bool BaseInsert(unsigned int index, const Container& container);

    uint64_t unk00;
    uint32_t* table;
    uint32_t size;
    uint32_t mask;
    uint32_t freeCount;
    uint32_t freeCursor;
};

// src: PC_PDB_2019 0x141b772f0
template <class Traits>
bool BSTSmallIndexScatterTable<Traits>::BaseInsert(unsigned int auiIndex, const Container& arContainer)
{
    uint32_t hash = Access::GetHash(arContainer, auiIndex) & mask;
    uint32_t& home = table[hash];
    if (home == kEmpty)
    {
        home = (auiIndex << 16) | kEndOfChain;
        --freeCount;
        return true;
    }

    if (freeCount != 0)
    {
        do
        {
            freeCursor = (freeCursor - 1) & mask;
        } while (table[freeCursor] != kEmpty);

        uint32_t slot = freeCursor;

        uint32_t occupant = home;
        uint32_t occupantHash = Access::GetHash(arContainer, occupant >> 16) & mask;
        if (occupantHash == hash)
        {
            table[slot] = (auiIndex << 16) | (occupant & 0xFFFF);
            table[hash] = (table[hash] & 0xFFFF0000) | slot;
        }
        else
        {
            uint32_t prev = occupantHash;
            for (uint32_t next = static_cast<uint16_t>(table[prev]); next != hash; next = static_cast<uint16_t>(table[prev]))
                prev = next;
            table[slot] = occupant;
            table[prev] = (table[prev] & 0xFFFF0000) | slot;
            table[hash] = (auiIndex << 16) | kEndOfChain;
        }
        --freeCount;
        return true;
    }
    return false;
}
typedef BSTSmallIndexScatterTable<BSTSmallIndexScatterTableTraits<BSResource::ID*, BSResource::Archive2::Index::NameIDAccess> > IDScatterTable;

template bool IDScatterTable::BaseInsert(unsigned int, BSResource::ID* const&);
}   // namespace ns_BSTSmallIndexScatterTable_BaseInsert_BSResource

// @f4 0x141b77460  bscore/BSTObjectArena.h:554
namespace ns_BSTObjectArena_Begin_Archive2 {
// src: REASONED constructs the iterator state, following a next chunk at the end of the current one.
uint64_t* BuildChunkIteratorAtBoundary500(const uintptr_t* fields, uint64_t* result) {
    const uintptr_t end = fields[6];
    uintptr_t current = fields[5];
    uint64_t empty[2];
    uint64_t occupied[2];
    const uint64_t* selected;
    if (end == current) {
        const uintptr_t chunk = fields[3];
        if (chunk && current >= chunk + 0x500) {
            const uintptr_t next = *reinterpret_cast<const uintptr_t*>(chunk + 0x500);
            current = next ? next : current;
        }
        empty[0] = current;
        empty[1] = 0;
        selected = empty;
    } else {
        occupied[1] = fields[1];
        occupied[0] = occupied[1] ? end : 0;
        selected = occupied;
    }
    result[0] = selected[0];
    result[1] = selected[1];
    return result;
}
}   // namespace ns_BSTObjectArena_Begin_Archive2

// @f4 0x141b774d0  bsresource/BSResourceArchive2.cpp:1341
namespace ns_BSResource_Archive2_ReaderStream_StandardContext_BeginMultiplexed {
struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* pPtr;
};



namespace BSResource {

enum ErrorCode {
    kNone = 0,
    kUnsupported = 8
};

class Stream {
public:
    virtual ~Stream();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual ErrorCode DoStartRead(void* apBuffer, uint64_t aBytes, uint64_t aOffset, uint32_t aPriority, uint32_t& arTag, uint32_t& arTagVal, BSEventFlag* apEventFlag);

    ErrorCode StartRead(void* apBuffer, uint64_t aBytes, uint64_t aOffset, uint32_t aPriority, uint32_t& arTag, uint32_t& arTagVal, BSEventFlag* apEventFlag) {
        if ((flags & 1) != 0) {
            return kUnsupported;
        }
        return DoStartRead(apBuffer, aBytes, aOffset, aPriority, arTag, arTagVal, apEventFlag);
    }

    uint32_t totalSize;
    uint32_t flags;
};

namespace Archive2 {

class ReaderStream {
public:
    struct StandardContext {
        ErrorCode BeginMultiplexed(const BSTSmartPointer<Stream, BSTSmartPointerIntrusiveRefCount>& arspSource, uint64_t aStartOffset, uint32_t& arPos);

        z_stream_s ZStream;
        void* pInputBufferA[2];
        char* pOutputBuffer;
        char* pCurrentOut;
        BSEventFlag* pEventFlag;
        uint32_t Tags[2];
        uint32_t TagVals[2];
        const uint32_t InputSize;
        const uint32_t OutputSize;
        uint32_t OutputAvail;
        uint32_t RemainIn;
        uint32_t RemainFetch;
        uint32_t WhichFetch;
        uint32_t WhichWait;
        uint32_t OffsetInDecompressed;
    };
};

}
}

// src: PC_PDB_2019 0x141b774d0
BSResource::ErrorCode BSResource::Archive2::ReaderStream::StandardContext::BeginMultiplexed(
    const BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount>& arspSource,
    uint64_t aStartOffset,
    uint32_t& arPos) {
    uint32_t toRead = RemainFetch < InputSize ? RemainFetch : InputSize;
    BSResource::Stream* stream = arspSource.pPtr;
    ErrorCode err = stream->StartRead(
        pInputBufferA[WhichFetch],
        toRead,
        aStartOffset + arPos,
        0,
        Tags[WhichFetch],
        TagVals[WhichFetch],
        pEventFlag);
    RemainFetch -= toRead;
    arPos += toRead;
    return err;
}
}   // namespace ns_BSResource_Archive2_ReaderStream_StandardContext_BeginMultiplexed

// @f4 0x141b77580  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_ArchiveRegisteredEvent {
struct BSTEventSinkBSResource_ArchiveRegisteredEvent;  // BSTEventSink<BSResource::ArchiveRegisteredEvent>

// BSTArray<BSTEventSink<BSResource::ArchiveRegisteredEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSResource_ArchiveRegisteredEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBSResource_ArchiveRegisteredEventPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_ArchiveRegisteredEvent

// @f4 0x141b775b0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_ClearRegistryEvent {
struct BSTEventSinkBSResource_Archive2_ClearRegistryEvent;  // BSTEventSink<BSResource::Archive2::ClearRegistryEvent>

// BSTArray<BSTEventSink<BSResource::Archive2::ClearRegistryEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSResource_Archive2_ClearRegistryEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBSResource_Archive2_ClearRegistryEventPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_ClearRegistryEvent

// @f4 0x141b775e0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_RegisteredEvent {
struct BSTEventSinkBSResource_Archive2_RegisteredEvent;  // BSTEventSink<BSResource::Archive2::RegisteredEvent>

// BSTArray<BSTEventSink<BSResource::Archive2::RegisteredEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSResource_Archive2_RegisteredEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBSResource_Archive2_RegisteredEventPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_RegisteredEvent

// @f4 0x141b77610  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_StreamOpenedEvent {
struct BSTEventSinkBSResource_Archive2_StreamOpenedEvent;  // BSTEventSink<BSResource::Archive2::StreamOpenedEvent>

// BSTArray<BSTEventSink<BSResource::Archive2::StreamOpenedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSResource_Archive2_StreamOpenedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBSResource_Archive2_StreamOpenedEventPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_StreamOpenedEvent

// @f4 0x141b77640  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSResource_SDirectory2_Cursor_BSTArrayHeapAllocator_Clear {
struct BSResource_SDirectory2_Cursor;  // BSResource::SDirectory2::Cursor

// BSTArray<BSResource::SDirectory2::Cursor*, BSTArrayHeapAllocator>
struct BSResource_SDirectory2_CursorPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSResource_SDirectory2_CursorPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSResource_SDirectory2_Cursor_BSTArrayHeapAllocator_Clear

// @f4 0x141b77670  bscore/BSTObjectArena.h:367
namespace ns_BSTObjectArena_Clear_Archive2 {
extern "C" void BSFixedString_dtor(void* str);
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);

struct Item {
    uint8_t pad00[0x0e];
    uint16_t flag;
    uint8_t pad10[0x08];
    uint64_t str18;
    uint64_t str20;

    ~Item() {
        if (flag == 0) {
            BSFixedString_dtor(&str18);
        }
        BSFixedString_dtor(&str20);
    }
};

struct Page {
    Item items[32];
    Page* next;
};

struct ChunkQueue {
    uint64_t unk00;
    Page* head;
    Page** tailNext;
    Page* tail;
    Page* freeList;
    Item* headPtr;
    Item* curItem;
    uint32_t count;

    void PopFrontPage(Page* cur, Page* next, bool freePages) {
        if (cur == tail) {
            headPtr = NULL;
            curItem = NULL;
            tailNext = &head;
            tail = NULL;
        } else {
            curItem = next->items;
        }
        if (freePages) {
            BSTObjectArenaScrapAlloc_Deallocate(this, cur);
        } else {
            cur->next = freeList;
            freeList = head;
        }
        head = next;
    }

    void Clear(bool freePages);
};

// Destroys conditional queued strings and optionally frees active and free-list pages.
// src: reasoned name
void ChunkQueue::Clear(bool abFreeMemory) {
    while (count != 0) {
        curItem->~Item();
        Page* cur = head;
        ++curItem;
        if (curItem >= &cur->items[32]) {
            PopFrontPage(cur, cur->next, abFreeMemory);
        }
        --count;
    }
    while (head != NULL) {
        PopFrontPage(head, head->next, abFreeMemory);
    }
    tail = NULL;
    headPtr = NULL;
    curItem = NULL;
    tailNext = &head;
    if (abFreeMemory) {
        while (freeList != NULL) {
            Page* next = freeList->next;
            BSTObjectArenaScrapAlloc_Deallocate(this, freeList);
            freeList = next;
        }
    }
}
}   // namespace ns_BSTObjectArena_Clear_Archive2

// @f4 0x141b777d0  bscore/BSTSmallIndexScatterTable.h:226
namespace ns_BSTSmallIndexScatterTable_Clear_Archive2 {
extern unsigned char BSTSmallIndexScatterTableUtil_uiInvalidTableA[];

void BSTSmallIndexScatterTableUtil_DeleteTable(unsigned char* pointer);
void BSTSmallIndexScatterTableUtil_InitializeToUnoccupied(unsigned char* pointer, int32_t count);

struct Object
{
    uint8_t unknown000[0x8];
    unsigned char* unknown008;
    int32_t unknown010;
    int32_t unknown014;
    int32_t unknown018;
    int32_t unknown01c;
};

void BSTSmallIndexScatterTable_Clear_Archive2(Object* object, bool abFreeMemory)
{
    unsigned char* pointer = object->unknown008;
    if (pointer == BSTSmallIndexScatterTableUtil_uiInvalidTableA)
        return;

    if (abFreeMemory)
    {
        BSTSmallIndexScatterTableUtil_DeleteTable(pointer);
        object->unknown008 = BSTSmallIndexScatterTableUtil_uiInvalidTableA;
        object->unknown014 = 1;
        object->unknown010 = 2;
        object->unknown018 = 0;
        object->unknown01c = 1;
        return;
    }

    BSTSmallIndexScatterTableUtil_InitializeToUnoccupied(pointer, object->unknown010);
    int32_t value = object->unknown010;
    object->unknown018 = value;
    object->unknown01c = value - 1;
}
}   // namespace ns_BSTSmallIndexScatterTable_Clear_Archive2

// @f4 0x141b77850  bscore/BSTObjectArena.h:346
namespace ns_BSTObjectArena_ClearFront_Archive2 {
uint64_t BSFixedString_dtor(uint64_t);
uint64_t BSTObjectArena_RemoveHeadPage_Archive2(uint64_t, uint32_t);

void BSTObjectArena_ClearFront_Archive2(uint64_t self, uint8_t abFreeMemory)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(self + 0x30);
    const uint16_t value2 = *reinterpret_cast<const uint16_t*>(value1 + 0xe);
    if (!(value2 != 0)) {
        const uint64_t callResult1 = BSFixedString_dtor(value1 + 0x18);
        const uint64_t callResult2 = BSFixedString_dtor(value1 + 0x20);
        const uint64_t value5 = *reinterpret_cast<const uint64_t*>(self + 0x8);
        *reinterpret_cast<uint64_t*>(self + 0x30) = (*reinterpret_cast<const uint64_t*>(self + 0x30) + 0x28);
        const uint64_t value7 = *reinterpret_cast<const uint64_t*>(self + 0x30);
        if (!(value7 < (value5 + 0x500))) {
            BSTObjectArena_RemoveHeadPage_Archive2(self, static_cast<uint32_t>(static_cast<uint8_t>(static_cast<uint32_t>(abFreeMemory))));
            *reinterpret_cast<uint32_t*>(self + 0x38) = (*reinterpret_cast<const uint32_t*>(self + 0x38) - 1);
            return;
        }
        *reinterpret_cast<uint32_t*>(self + 0x38) = (*reinterpret_cast<const uint32_t*>(self + 0x38) - 1);
        return;
    }
    const uint64_t callResult1 = BSFixedString_dtor(value1 + 0x20);
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(self + 0x8);
    *reinterpret_cast<uint64_t*>(self + 0x30) = (*reinterpret_cast<const uint64_t*>(self + 0x30) + 0x28);
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(self + 0x30);
    if (!(value6 < (value4 + 0x500))) {
        const uint64_t callResult2 = BSTObjectArena_RemoveHeadPage_Archive2(self, static_cast<uint32_t>(static_cast<uint8_t>(static_cast<uint32_t>(abFreeMemory))));
        *reinterpret_cast<uint32_t*>(self + 0x38) = (*reinterpret_cast<const uint32_t*>(self + 0x38) - 1);
        return;
    }
    *reinterpret_cast<uint32_t*>(self + 0x38) = (*reinterpret_cast<const uint32_t*>(self + 0x38) - 1);
    return;
}
}   // namespace ns_BSTObjectArena_ClearFront_Archive2

// @f4 0x141b778f0  bsresource/bsresourcelocation.h:246
namespace ns_BSResource_Location_CreateAsyncStream {
class Location {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual uint64_t DoCreateAsyncStream(uint64_t, uint64_t, uint64_t, uint8_t, uint64_t) = 0;
};

uint64_t BSResource_Location_CreateAsyncStream(uint64_t self, uint64_t apPath, uint64_t arpResult, uint64_t abWritable, uint64_t apTraverser)
{
    uint64_t pdummy;
    pdummy = 0;
    if (!(apPath == 0)) {
        const uint64_t value2 = *reinterpret_cast<const uint64_t*>(self);
        const uint64_t callResult1 = reinterpret_cast<Location*>(self)->DoCreateAsyncStream(apPath, arpResult, reinterpret_cast<uintptr_t>(&pdummy), static_cast<uint8_t>(abWritable), apTraverser);
        return callResult1;
    }
    return static_cast<uint64_t>(2);
}
}   // namespace ns_BSResource_Location_CreateAsyncStream

// @f4 0x141b77930  bssystem/BSTBTreeFile.h:1271
bool BSBTreeFile_BPTree_CursorTrySiblingOverflow_Archive2(uint64_t object, uint64_t source, uint64_t value, uint64_t context, uint32_t count, uint32_t flags);
void BSBTreeFile_BPTree_CursorInsertSplitNonRoot_Archive2(uint64_t object, uint64_t source, uint64_t value, uint64_t context, uint32_t count, uint32_t flags);

void BSBTreeFile_BPTree_CursorBalancedInsert_Archive2(uint64_t object, uint64_t source, uint64_t value, uint64_t context, uint32_t count, uint32_t flags)
{
    if (!BSBTreeFile_BPTree_CursorTrySiblingOverflow_Archive2(object, source, value, context, count, flags))
        BSBTreeFile_BPTree_CursorInsertSplitNonRoot_Archive2(object, source, value, context, count, flags);
}

// @f4 0x141b779c0  bssystem/BSTBTreeFile.h:859
namespace ns_BSBTreeFile_BPTree_CursorGetAt_Archive2 {
namespace BSResource { namespace Archive2 { namespace Index {
class Entry
{
public:
    const Entry& operator=(const Entry& other);
    char data[40];
};
} } }
typedef BSResource::Archive2::Index::Entry LocalEntry;

struct Page
{
    LocalEntry entries[102];           // 0x000
    char pad[0xffc - 102 * 40];
    uint32_t pageInfo;                      // 0xffc

    uint32_t Count() const { return pageInfo & 0x7fffffff; }
    bool GetAt(uint32_t index, LocalEntry& out) const
    {
        bool result = index < Count();
        if (result)
        {
            const LocalEntry& src = entries[index];
            out = src;
        }
        return result;
    }
};

struct PageEntry
{
    Page* pPage;
    uint64_t uiPageIndex;
};

struct Cursor
{
    PageEntry PageA[16];          // 0x000
    uint32_t uiPosA[16];                    // 0x100
    uint32_t uiDepth;                       // 0x140
};

struct Tree
{
    char pad[0x1c];
    uint32_t uiDepth;                       // 0x1c

    bool BSBTreeFile_BPTree_CursorGetAt_Archive2(const Cursor& arCursor, LocalEntry& arEntry) const;
};

bool Tree::BSBTreeFile_BPTree_CursorGetAt_Archive2(const Cursor& arCursor, LocalEntry& arEntry) const
{
    if (arCursor.uiDepth == uiDepth)
    {
        uint32_t last = uiDepth - 1;
        Page* page = arCursor.PageA[last].pPage;
        uint32_t index = arCursor.uiPosA[last];
        if (page->GetAt(index, arEntry))
            return true;
    }
    return false;
}
}   // namespace ns_BSBTreeFile_BPTree_CursorGetAt_Archive2

// @f4 0x141b77a20  bsresource/BSResourceArchive2.cpp:733
namespace ns_BSResource_Archive2_Index_CursorGetAt {
namespace BSResource {
class Stream;
struct ID {
    uint32_t file;
    uint32_t ext;
    uint32_t dir;
};
namespace Archive2 {
class RegisteredEvent;
struct ClearRegistryEvent;
}
}

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
    T* pointer;
};

enum BSEventNotifyControl : int;

namespace BSBTreeFile {
template <class Entry, class Key, unsigned PageSize> struct PGFSEDL {
    typedef Entry EntryType;
    struct LeafNode {
        Entry entries[(PageSize - sizeof(uint32_t)) / sizeof(Entry)];
        uint8_t unused[(PageSize - sizeof(uint32_t)) % sizeof(Entry)];
        uint32_t countAndLeafFlag;
    };

    static bool GetAt(const LeafNode* leaf, uint32_t index, Entry& entry) {
        const bool inRange = index < (leaf->countAndLeafFlag & 0x7fffffffu);
        if (inRange) {
            entry = leaf->entries[index];
            return true;
        }
        return inRange;
    }
};

template <class Pager, class Format, unsigned MaxDepth> class BPTree {
public:
    struct PageHandle {
        void* page;
        uintptr_t id;
    };
    struct Cursor {
        PageHandle path[MaxDepth];
        uint32_t indices[MaxDepth];
        uint32_t depth;
    };

private:
    Pager* pager;
    PageHandle root;
    uint32_t entryCount;
    uint32_t depth;

public:
    bool CursorGetAt(const Cursor& cursor, typename Format::EntryType& entry) const {
        if (cursor.depth != depth)
            return false;
        const uint32_t level = depth - 1;
        const typename Format::LeafNode* leaf = static_cast<const typename Format::LeafNode*>(cursor.path[level].page);
        return Format::GetAt(leaf, cursor.indices[level], entry);
    }
};
}

namespace BSResource {
namespace Archive2 {
class Index : public BSTEventSink<RegisteredEvent>, public BSTEventSink<ClearRegistryEvent> {
    class Pager;
    class Entry {
        ID id;
        uint8_t dataFileIndex;
        uint8_t dataFlags;
        uint16_t archiveType;
        union {
            struct {
                uint64_t location;
                const char* name;
            } loose;
            struct {
                uint64_t offset;
                uint32_t compressedSize;
                uint32_t uncompressedSize;
            } packed;
        } data;
        BSFixedString name;
    public:
        const Entry& operator=(const Entry& other);
    };
    typedef BSBTreeFile::PGFSEDL<Entry, ID, 4096> PageFormat;
    typedef BSBTreeFile::BPTree<Pager, PageFormat, 16> Tree;

    struct DataFileLookup {
        uint8_t allocatorStorage;
        uint32_t* buckets;
        uint32_t capacity;
        uint32_t mask;
        uint32_t freeCount;
        uint32_t lastFree;
    } dataFileLookup;
    BSTSmartPointer<Stream> dataFiles[256];
    uint64_t dataFileSizes[256];
    ID dataFileIDs[256];
    uint32_t dataFileCount;
    Tree tree;

public:
    class CursorWithEntry {
        friend class Index;
        Tree::Cursor cursor;
        Entry entry;
    };
    bool CursorGetAt(CursorWithEntry& cursor) const;
};

// src: PC_PDB_2019 0x141b77a20
bool Index::CursorGetAt(CursorWithEntry& cursor) const {
    return tree.CursorGetAt(cursor.cursor, cursor.entry);
}
}
}
}   // namespace ns_BSResource_Archive2_Index_CursorGetAt

// @f4 0x141b77a90  bssystem/BSTBTreeFile.h:809
namespace ns_BSBTreeFile_BPTree_CursorGoto_Archive2 {
struct ResourceNode
{
    ResourceNode* const& Child(uint32_t index) const
    {
        const size_t childrenOffset = 0x990;
        const char* bytes = reinterpret_cast<const char*>(this);
        return reinterpret_cast<ResourceNode* const*>(bytes + childrenOffset)[index];
    }

    ResourceNode* Branch()
    {
        const size_t flagsOffset = 0xffc;
        const uint32_t leafFlag = 0x80000000;
        const char* bytes = reinterpret_cast<const char*>(this);
        return (*reinterpret_cast<const uint32_t*>(bytes + flagsOffset) & leafFlag) ? 0 : this;
    }
};

uint32_t BSBTreeFile_PageBasics_BSResource_ID_4096_QPosForKey(ResourceNode* node, const ResourceId& id);
bool BSBTreeFile_PGFSEDL_Search_Archive2(ResourceNode* node, const ResourceId& id, uint32_t* index);

struct NodeCursor
{
    ResourceNode* node;
    ResourceNode* cached;
};

struct ResourcePath
{
    NodeCursor levels[16];
    uint32_t indices[16];
    uint32_t depth;
};

struct ResourceTree
{
    void* storage;
    NodeCursor root;
    uint32_t entryCount;
    uint32_t height;

    bool BSBTreeFile_BPTree_CursorGoto_Archive2(ResourcePath& path, const ResourceId& id);
};

bool ResourceTree::BSBTreeFile_BPTree_CursorGoto_Archive2(ResourcePath& arCursor, const ResourceId& arKey)
{
    bool found = false;
    uint32_t depth = 0;
    if (arCursor.levels[0].node != root.node)
    {
        arCursor.levels[0].node = root.node;
        arCursor.levels[0].cached = root.cached;
    }

    do
    {
        const uint32_t level = depth;
        ResourceNode* node = arCursor.levels[level].node;
        ResourceNode* branch = node->Branch();
        if (branch)
        {
            const uint32_t index = BSBTreeFile_PageBasics_BSResource_ID_4096_QPosForKey(branch, arKey);
            ++depth;
            arCursor.indices[level] = index;
            ResourceNode* const& child = branch->Child(index);
            if (arCursor.levels[depth].cached != child)
            {
                arCursor.levels[depth].node = child;
                arCursor.levels[depth].cached = child;
            }
        }
        else
        {
            found = BSBTreeFile_PGFSEDL_Search_Archive2(node, arKey, &arCursor.indices[level]);
            ++depth;
        }
    } while (depth < height);

    arCursor.depth = depth;
    return found;
}
}   // namespace ns_BSBTreeFile_BPTree_CursorGoto_Archive2

// @f4 0x141b77b90  bsresource/BSResourceArchive2.cpp:751
namespace ns_BSResource_Archive2_Index_CursorInsert {
extern "C" bool BSBTreeFile_BPTree_CursorGoto_Archive2(void* self);
extern "C" void BSBTreeFile_BPTree_CursorInsertAt_Archive2(void* self, void* a, void* b, void* c, bool flag);

extern "C" void BSResource_Archive2_Index_CursorInsert(void* self, void* arCursor, void* arEntry)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    void* rbx = p + 0x1C38;
    bool flag = BSBTreeFile_BPTree_CursorGoto_Archive2(rbx);
    BSBTreeFile_BPTree_CursorInsertAt_Archive2(rbx, arCursor, arEntry, reinterpret_cast<uint8_t*>(arCursor) + 0x148, flag);
}
}   // namespace ns_BSResource_Archive2_Index_CursorInsert

// @f4 0x141b77be0  bssystem/BSTBTreeFile.h:1012
namespace ns_BSBTreeFile_BPTree_CursorInsertAt_Archive2 {

namespace BSBTreeFile {
class MemoryPager {
public:
    bool AllocatePage(void*& page, unsigned __int64& index);
    unsigned int uiPageSize;
};
}

namespace BSResource {
struct FileID {
    unsigned int uiFile;
    unsigned int uiExt;
};
struct ID : FileID {
    unsigned int uiDir;
};
namespace Archive2 {
namespace Index {
struct EntryHeader {
    ID NameID;
    unsigned char DataFileIndex;
    unsigned char ChunkCount;
    unsigned short ChunkOffsetOrType;
};
class Entry : public EntryHeader {
public:
    char Buffer[16];
    BSFixedString StringName;
    const Entry& operator=(const Entry&);
};
class Pager : public BSBTreeFile::MemoryPager {};
}
}
}

namespace BSBTreeFile {
template<class Entry, class Key, int PageSize>
struct PGFSEDL {
    typedef Entry EntryType;
    typedef Key KeyType;
    struct LeafNode {
        Entry EntryA[PageSize / sizeof(Entry)];
    };
    static bool TryReplaceAt(LeafNode* apNode, const Entry& arEntry,
                             unsigned int auiPos, Entry& arPrevious) {
        arPrevious = apNode->EntryA[auiPos];
        apNode->EntryA[auiPos] = arEntry;
        return true;
    }
    static bool TryInsertAt(LeafNode*, const Entry&, unsigned int);
    static void InsertSplit(LeafNode* __restrict, LeafNode* __restrict,
                            const Entry&, unsigned int, Key&);
};

template<class Pager, class Policy, int MaxDepth>
class BPTree : public Policy {
    typedef typename Policy::LeafNode LeafNode;
    typedef typename Policy::EntryType Entry;
    typedef typename Policy::KeyType Key;
    class PagePtr {
    public:
        LeafNode* pLN;
        PagePtr() : pLN(0) {}
        PagePtr(const PagePtr& rhs) : pLN(rhs.pLN) {}
        operator LeafNode*() const { return pLN; }
    };
public:
    struct Cursor {
        struct PageEntry {
            PagePtr pPage;
            unsigned __int64 uiPageIndex;
        };
        PageEntry PageA[MaxDepth];
        unsigned int uiPosA[MaxDepth];
        unsigned int uiDepth;
    };
    bool CursorInsertAt(Cursor&, const Entry&, Entry&, bool);
private:
    bool CursorBalancedInsert(Cursor&, LeafNode*, const Entry&, unsigned int,
                              unsigned int, BSIntToType<1>);
    bool NewPage(PagePtr& arResult, unsigned __int64& aruiPageIndex) const {
        void* presult = 0;
        bool success = pFPol->AllocatePage(presult, aruiPageIndex);
        arResult.pLN = static_cast<LeafNode*>(presult);
        return success;
    }
    void NewRoot(const Key&, unsigned __int64);
    Pager* pFPol;
    PagePtr pRoot;
    unsigned __int64 uiRootPageIndex;
    unsigned int uiActive;
    unsigned int uiDepth;
};

typedef BSResource::Archive2::Index::Entry ArchiveEntry;
typedef PGFSEDL<ArchiveEntry, BSResource::ID, 4096> ArchivePolicy;
typedef BPTree<BSResource::Archive2::Index::Pager, ArchivePolicy, 16> ArchiveTree;

// src: PC_PDB_2019 0x141b77be0
template<> bool ArchiveTree::CursorInsertAt(Cursor& arCursor, const ArchiveEntry& arEntry,
                                            ArchiveEntry& arPrevious, bool abKeyFound)
{
    bool inserted = false;
    if (arCursor.uiDepth == uiDepth) {
        const unsigned int level = arCursor.uiDepth - 1;
        const unsigned int index = arCursor.uiPosA[level];
        PagePtr leaf = arCursor.PageA[level].pPage;
        if (abKeyFound) {
            inserted = TryReplaceAt(leaf, arEntry, index, arPrevious);
        } else {
            inserted = TryInsertAt(leaf, arEntry, index);
            if (!inserted) {
                if (level != 0) {
                    inserted = CursorBalancedInsert(arCursor, leaf, arEntry, index, level - 1, BSIntToType<1>());
                } else {
                    Key keysplit;
                    keysplit.uiFile = 0;
                    keysplit.uiExt = 0;
                    keysplit.uiDir = 0;
                    unsigned __int64 uinewPage = 0;
                    PagePtr page;
                    if (NewPage(page, uinewPage)) {
                        InsertSplit(page, leaf, arEntry, index, keysplit);
                        NewRoot(keysplit, uinewPage);
                        inserted = true;
                    }
                }
            }
            if (inserted)
                ++uiActive;
        }
    }
    return inserted;
}
}
}   // namespace ns_BSBTreeFile_BPTree_CursorInsertAt_Archive2

// @f4 0x141b77d60  bsresource/BSResourceArchive2.cpp:745
namespace ns_BSResource_Archive2_Index_CursorInsertAt {
struct CursorWithEntry;

struct Entry
{
	char data[0x8];
};

struct CursorWithEntry
{
	char pad00[0x148];
	Entry E;
};

void BSBTreeFile_BPTree_CursorInsertAt_Archive2(unsigned __int64, CursorWithEntry*, unsigned __int64, void*, unsigned char);

void BSResource_Archive2_Index_CursorInsertAt(unsigned __int64 auiArg0, CursorWithEntry* arCursor, unsigned __int64 arEntry, bool abKeyFound)
{
	BSBTreeFile_BPTree_CursorInsertAt_Archive2(auiArg0 + 0x1c38, arCursor, arEntry, &arCursor->E, (unsigned char)((unsigned char)abKeyFound));
}
}   // namespace ns_BSResource_Archive2_Index_CursorInsertAt

// @f4 0x141b77d90  bssystem/BSTBTreeFile.h:1339
namespace ns_BSBTreeFile_BPTree_CursorInsertSplitNonRoot_Archive2 {
namespace BSBTreeFile
{
    // src: PC_PDB_2019 0x141b59dd0
    class MemoryPager
    {
    public:
        bool AllocatePage(void*& page, unsigned __int64& pageIndex);
    };
}

namespace BSResource
{
    // src: reasoned from the three components of an archive resource key.
    struct ID
    {
        unsigned int uiFile;
        unsigned int uiExt;
        unsigned int uiDir;

        ID() : uiFile(0), uiExt(0), uiDir(0) {}
        ID(const ID& rhs) { *this = rhs; }
    };

    namespace Archive2
    {
        namespace Index
        {
            // src: reasoned from the inherited page allocator.
            class Pager : public BSBTreeFile::MemoryPager
            {
            };

            class Entry;

        }
    }
}

namespace BSBTreeFile
{
    // src: reasoned from the order of keys and child pages in an interior node.
    template <class Key, unsigned int PageSize>
    struct PageBasics
    {
        enum { KeyCapacity = (PageSize - 2 * sizeof(unsigned int) - sizeof(unsigned __int64)) /
                             (sizeof(Key) + sizeof(unsigned __int64)) };

        struct InteriorNode
        {
            Key KeyA[KeyCapacity];
            unsigned __int64 ChildPageA[KeyCapacity + 1];
            unsigned int uiPageFlags;
            unsigned int uiCount;
        };

        // src: PC_PDB_2019 0x141b7ba90
        static void ShiftRight(InteriorNode* node, unsigned int pos, unsigned int end)
        {
            unsigned int moveCount = end - pos;
            if (moveCount)
            {
                unsigned int keyBytes = moveCount * sizeof(Key);
                unsigned int childBytes = moveCount * sizeof(unsigned __int64);
                memmove_s(node->KeyA + pos + 1, keyBytes, node->KeyA + pos, keyBytes);
                memmove_s(node->ChildPageA + pos + 2, childBytes, node->ChildPageA + pos + 1,
                          childBytes);
            }
        }

        // src: helper slot wrapper preserving key pointer placement semantics.
        struct KeySlot
        {
            Key* ptr;
        };

        // src: helper child index wrapper preserving root page assignment order.
        struct ChildHandle
        {
            unsigned __int64 v;
        };

        // src: reasoned from the capacity check before insertion.
        static bool TryInsert(InteriorNode* node, const Key& key, unsigned __int64 childPage,
                              unsigned int pos)
        {
            unsigned int count = node->uiCount;
            bool hasRoom = count < KeyCapacity;
            if (hasRoom)
            {
                ShiftRight(node, pos, count);
                KeySlot destination = { node->KeyA + pos };
                if (destination.ptr)
                    new (destination.ptr) Key(key);
                node->ChildPageA[pos + 1] = childPage;
                node->uiCount = count + 1;
            }
            return hasRoom;
        }

        static void InsertSplit(InteriorNode* __restrict newNode, InteriorNode* __restrict node,
                                Key& splitKey, unsigned __int64 childPage, unsigned int pos);
        static bool TryOverflowRight(InteriorNode* __restrict right, InteriorNode* __restrict node,
                                     const Key& key, unsigned __int64 childPage, unsigned int pos,
                                     InteriorNode* __restrict parent, unsigned int parentPos);
        static bool TryOverflowLeft(InteriorNode* __restrict left, InteriorNode* __restrict node,
                                    const Key& key, unsigned __int64 childPage, unsigned int pos,
                                    InteriorNode* __restrict parent, unsigned int parentPos);
    };

    // src: PC_PDB_2019 0x141b78e80
    template <class Entry, class Key, unsigned int PageSize>
    struct PGFSEDL : PageBasics<Key, PageSize>
    {
        typedef Key KeyType;

        enum { PageBytes = PageSize };
        struct LeafNode;

        static void InsertSplit(LeafNode* __restrict newLeaf, LeafNode* __restrict leaf,
                                const Entry& entry, unsigned int pos, Key& splitKey);
    };

    // src: PC_PDB_2019 0x141b77d90
    template <class Pager, class LeafPolicy, unsigned int MaxDepth>
    class BPTree : public LeafPolicy
    {
        typedef PageBasics<typename LeafPolicy::KeyType, LeafPolicy::PageBytes> InteriorPolicy;
        typedef typename InteriorPolicy::InteriorNode InteriorNode;
        typedef typename LeafPolicy::LeafNode LeafNode;
        typedef typename LeafPolicy::KeyType Key;

    public:
        struct PagePtr
        {
            void* pPage;

            InteriorNode* GetInterior() const { return static_cast<InteriorNode*>(pPage); }
        };

        struct Cursor
        {
            struct PageEntry
            {
                PagePtr pPage;
                unsigned __int64 uiPageIndex;
            };

            PageEntry PageA[MaxDepth];
            unsigned int uiPosA[MaxDepth];
            unsigned int uiDepth;
        };

    private:
        Pager* pFPol;
        PagePtr pRoot;
        unsigned __int64 uiRootPageIndex;
        unsigned int uiActive;
        unsigned int uiDepth;

        // src: PC_PDB_2019 0x141b79650
        void NewRoot(const Key& key, unsigned __int64 splitPage)
        {
            unsigned __int64 oldRootPage = 0;
            void* newChild = 0;
            if (pFPol->AllocatePage(newChild, oldRootPage))
            {
                memcpy_s(newChild, sizeof(InteriorNode), pRoot.pPage, sizeof(InteriorNode));
                PagePtr root = pRoot;
                typename InteriorPolicy::ChildHandle leftChild = { oldRootPage };
                new (root.GetInterior()->KeyA) Key(key);
                root.GetInterior()->ChildPageA[0] = leftChild.v;
                root.GetInterior()->ChildPageA[1] = splitPage;
                root.GetInterior()->uiCount = 1;
                ++uiDepth;
            }
        }

        bool CursorInsertSplitNonRoot(Cursor& arCursor, LeafNode* apLeaf,
                                      const BSResource::Archive2::Index::Entry& arEntry,
                                      unsigned int auiLeafPos, unsigned int auiParentIndex);
    };

    typedef PGFSEDL<BSResource::Archive2::Index::Entry, BSResource::ID, 4096> ArchiveLeafPolicy;

    // src: PC_PDB_2019 0x141b77d90
    template <>
    bool BPTree<BSResource::Archive2::Index::Pager, ArchiveLeafPolicy, 16>::CursorInsertSplitNonRoot(
        Cursor& arCursor, LeafNode* apLeaf, const BSResource::Archive2::Index::Entry& arEntry,
        unsigned int auiLeafPos, unsigned int auiParentIndex)
    {
        unsigned __int64 uinewPage = 0;
        void* newLeaf = 0;
        bool success = pFPol->AllocatePage(newLeaf, uinewPage);
        if (success)
        {
            Key keysplit;
            unsigned int splitPending = 1;
            unsigned int levelsRemaining = auiParentIndex + 1;
            unsigned __int64 splitPage = uinewPage;
            ArchiveLeafPolicy::InsertSplit(static_cast<LeafNode*>(newLeaf), apLeaf, arEntry, auiLeafPos, keysplit);
            do
            {
                InteriorNode* parent = arCursor.PageA[auiParentIndex].pPage.GetInterior();
                unsigned int parentPos = arCursor.uiPosA[auiParentIndex];
                if (InteriorPolicy::TryInsert(parent, keysplit, splitPage, parentPos))
                    splitPending = false;
                else
                {
                    if (auiParentIndex)
                    {
                        unsigned int grandparentIndex = auiParentIndex - 1;
                        InteriorNode* grandparent = arCursor.PageA[grandparentIndex].pPage.GetInterior();
                        unsigned int grandparentPos = arCursor.uiPosA[grandparentIndex];
                        if (grandparentPos + 1 <= grandparent->uiCount &&
                            InteriorPolicy::TryOverflowRight(
                                reinterpret_cast<InteriorNode*>(grandparent->ChildPageA[grandparentPos + 1]),
                                parent, keysplit, splitPage, parentPos, grandparent, grandparentPos))
                            splitPending = false;
                        if (splitPending && grandparentPos &&
                            InteriorPolicy::TryOverflowLeft(
                                reinterpret_cast<InteriorNode*>(grandparent->ChildPageA[grandparentPos - 1]),
                                parent, keysplit, splitPage, parentPos, grandparent, grandparentPos))
                            splitPending = false;
                    }

                    if (splitPending)
                    {
                        void* newInterior = 0;
                        if (pFPol->AllocatePage(newInterior, uinewPage))
                        {
                            InteriorPolicy::InsertSplit(static_cast<InteriorNode*>(newInterior), parent, keysplit,
                                                        splitPage, parentPos);
                            splitPage = uinewPage;
                            levelsRemaining = auiParentIndex--;
                        }
                    }
                }

                if (!levelsRemaining)
                {
                    if (splitPending)
                        NewRoot(keysplit, splitPage);
                    return true;
                }
            } while (splitPending);
            return true;
        }
        return false;
    }
}
}   // namespace ns_BSBTreeFile_BPTree_CursorInsertSplitNonRoot_Archive2

// @f4 0x141b780c0  bssystem/BSTBTreeFile.h:871
namespace ns_BSBTreeFile_BPTree_CursorNext_BSResource {
namespace BSResource {
struct FileID {
    unsigned uiFile;
    unsigned uiExt;
};
struct ID : FileID {
    unsigned uiDir;
};
namespace Archive2 {
class Index {
public:
    class Pager;
    struct EntryHeader {
        ID NameID;
        unsigned char DataFileIndex;
        unsigned char ChunkCount;
        unsigned short ChunkOffsetOrType;
    };
    class Entry : public EntryHeader {
    public:
        char Buffer[16];
        BSFixedString StringName;
        const Entry& operator=(const Entry&);
    };
};
}
}

namespace BSBTreeFile {
template<class Key, int PageSize> struct PageBasics {
    struct InteriorNode {
        enum { keyCapacity = (PageSize - sizeof(unsigned) - sizeof(uint64_t)) / (sizeof(Key) + sizeof(uint64_t)) };
        Key KeyA[keyCapacity];
        uint64_t uiPageIndexA[keyCapacity + 1];
    };

    static const unsigned* QFlagsAddr(const void* apPage)
    {
        return static_cast<const unsigned*>(apPage) + PageSize / sizeof(unsigned) - 1;
    }

    static unsigned QActiveCount(const InteriorNode* apNode)
    {
        return *QFlagsAddr(apNode);
    }

    static const InteriorNode* QInteriorNode(const void* apPage)
    {
        return *QFlagsAddr(apPage) & 0x80000000u ? 0 : static_cast<const InteriorNode*>(apPage);
    }
};

template<class Entry, class Key, int PageSize>
struct PGFSEDL : PageBasics<Key, PageSize> {
    struct LeafNode {
        Entry EntryA[(PageSize - sizeof(unsigned)) / sizeof(Entry)];
    };

    static unsigned QActiveCount(const LeafNode* apNode)
    {
        return *PageBasics<Key, PageSize>::QFlagsAddr(apNode) & 0x7fffffffu;
    }

    static bool GetAt(LeafNode* apNode, unsigned auiPos, Entry& arEntry)
    {
        bool found = auiPos < QActiveCount(apNode);
        if (found)
            arEntry = apNode->EntryA[auiPos];
        return found;
    }
};

template<class Pager, class Policy, int MaxDepth>
class BPTree : public Policy {
public:
    class PagePtr {
    public:
        union {
            typename Policy::InteriorNode* pIN;
            typename Policy::LeafNode* pLN;
            void* pV;
        };
        operator typename Policy::LeafNode*() const { return pLN; }
        operator typename Policy::InteriorNode*() const { return pIN; }
    };
    struct Cursor {
        struct PageEntry {
            PagePtr pPage;
            uint64_t uiPageIndex;
        };
        PageEntry PageA[MaxDepth];
        unsigned uiPosA[MaxDepth];
        unsigned uiDepth;
    };
    Pager* pFPol;
    PagePtr pRoot;
    uint64_t uiRootPageIndex;
    unsigned uiActive;
    unsigned uiDepth;

    bool GetPage(PagePtr& arResult, uint64_t auiPageIndex) const
    {
        arResult.pV = reinterpret_cast<void*>(auiPageIndex);
        return true;
    }

    bool CursorGetAt(const Cursor& arCursor, BSResource::Archive2::Index::Entry& arEntry) const
    {
        return arCursor.uiDepth == uiDepth && GetAt(arCursor.PageA[uiDepth - 1].pPage, arCursor.uiPosA[uiDepth - 1], arEntry);
    }

    bool CursorNext(Cursor& arCursor, BSResource::Archive2::Index::Entry& arEntry) const;
};

typedef BSResource::Archive2::Index Index;
typedef PGFSEDL<Index::Entry, BSResource::ID, 4096> ArchivePage;

template<>
// src: PC_PDB_2019 0x141b780c0
bool BPTree<Index::Pager, ArchivePage, 16>::CursorNext(Cursor& arCursor, Index::Entry& arEntry) const
{
    bool found = GetAt(arCursor.PageA[uiDepth - 1].pPage, arCursor.uiPosA[uiDepth - 1], arEntry);
    if (found) {
        ++arCursor.uiPosA[arCursor.uiDepth - 1];
    } else if (uiDepth > 1) {
        unsigned level = arCursor.uiDepth - 2;
        bool atRootEnd = false;
        do {
            unsigned pos = arCursor.uiPosA[level] + 1;
            const PagePtr& page = arCursor.PageA[level].pPage;
            if (pos <= PageBasics<BSResource::ID, 4096>::QActiveCount(page)) {
                const InteriorNode* node = QInteriorNode(page.pV);
                do {
                    arCursor.uiPosA[level] = pos;
                    const uint64_t& child = node->uiPageIndexA[pos];
                    ++level;
                    PagePtr childPage;
                    GetPage(childPage, child);
                    arCursor.PageA[level].pPage = childPage;
                    arCursor.PageA[level].uiPageIndex = child;
                    node = QInteriorNode(childPage.pV);
                    pos = 0;
                } while (node);
                arCursor.uiPosA[level] = 0;
                found = CursorGetAt(arCursor, arEntry);
                ++arCursor.uiPosA[level];
            } else if (level) {
                --level;
            } else {
                atRootEnd = true;
            }
        } while (!found && !atRootEnd);
    }
    return found;
}
}
}   // namespace ns_BSBTreeFile_BPTree_CursorNext_BSResource

// @f4 0x141b78310  bssystem/BSTBTreeFile.h:1296
namespace ns_BSBTreeFile_BPTree_CursorTrySiblingOverflow_Archive2 {
namespace BSResource
{
    struct ID
    {
        uint32_t uiFile;
        uint32_t uiExt;
        uint32_t uiDir;
    };

    namespace Archive2
    {
        namespace Index
        {
            class Pager;
            class Entry;
        }
    }
}

namespace BSBTreeFile
{
    template <class TKey, unsigned int PAGE_SIZE>
    struct PageBasics
    {
        struct InteriorNode
        {
            TKey KeyA[204];
            void* ChildA[205];
            uint32_t uiReserved;
            uint32_t uiKeyCount;
        };
    };

    template <class TEntry, class TKey, unsigned int PAGE_SIZE>
    struct PGFSEDL
    {
        typedef typename PageBasics<TKey, PAGE_SIZE>::InteriorNode InteriorNode;

        struct LeafNode;

        static bool BalancedInsert(
            LeafNode* __restrict apLeft,
            LeafNode* __restrict apRight,
            LeafNode* __restrict apLeaf,
            const TEntry& arEntry,
            unsigned int auiLeafPos,
            InteriorNode* __restrict apParent,
            unsigned int auiParentPos,
            unsigned int& aruiDirtyMask);
    };

    template <class TPager, class TPageLayout, unsigned int MAX_DEPTH>
    class BPTree : public TPageLayout
    {
    public:
        typedef typename TPageLayout::LeafNode LeafNode;
        typedef typename TPageLayout::InteriorNode InteriorNode;

        struct PagePtr
        {
            PagePtr() : pPage(0) {}
            PagePtr(void* apPage) : pPage(apPage) {}
            void* pPage;
        };

        struct Cursor
        {
            struct PageEntry
            {
                InteriorNode* pPage;
                uint64_t uiPageIndex;
            };

            PageEntry PageA[MAX_DEPTH];
            unsigned int uiPosA[MAX_DEPTH];
            unsigned int uiDepth;
        };

    private:
        bool CursorTrySiblingOverflow(
            const Cursor& arCursor,
            LeafNode* apLeaf,
            const BSResource::Archive2::Index::Entry& arEntry,
            unsigned int auiLeafPos,
            unsigned int auiParentIndex) const;

        TPager* pFPol;
        PagePtr pRoot;
        uint64_t uiRootPageIndex;
        unsigned int uiActive;
        unsigned int uiDepth;
    };
}

// src: PC_PDB_2019 0x141b78310
template <>
bool BSBTreeFile::BPTree<
    BSResource::Archive2::Index::Pager,
    BSBTreeFile::PGFSEDL<BSResource::Archive2::Index::Entry, BSResource::ID, 4096>,
    16>::CursorTrySiblingOverflow(
    const Cursor& arCursor,
    LeafNode* apLeaf,
    const BSResource::Archive2::Index::Entry& arEntry,
    unsigned int auiLeafPos,
    unsigned int auiParentIndex) const
{
    InteriorNode* pParent = arCursor.PageA[auiParentIndex].pPage;
    PagePtr kLeft;
    PagePtr kRight;
    unsigned int uiParentPos = arCursor.uiPosA[auiParentIndex];

    unsigned int uiSiblings = (uiParentPos != 0)
        ? (kLeft.pPage = pParent->ChildA[uiParentPos - 1], true)
        : false;
    uiSiblings += (uiParentPos + 1 <= pParent->uiKeyCount)
        ? (kRight.pPage = pParent->ChildA[uiParentPos + 1], true)
        : false;
    if (uiSiblings != 0)
    {
        unsigned int uidirtyMask;
        return BalancedInsert(
            static_cast<LeafNode*>(kLeft.pPage),
            static_cast<LeafNode*>(kRight.pPage),
            apLeaf,
            arEntry,
            auiLeafPos,
            pParent,
            uiParentPos,
            uidirtyMask);
    }

    return false;
}
}   // namespace ns_BSBTreeFile_BPTree_CursorTrySiblingOverflow_Archive2

// @f4 0x141b78430  bsresource/BSResourceArchive2.cpp:1235
namespace ns_BSResource_Archive2_AsyncReaderStream_DoClone {
// The node the new object is built against.  src: reasoned name
struct AsyncReaderStream {
    char pad00[0x10];
};

// The object the new instance is attached to.  src: reasoned name
struct Target {
    char pad00[0x08];
};

// A stored copy of the per-thread allocation context word.  src: reasoned name
struct ContextWord {
    int32_t value;
};

extern "C" char MemoryManager_Instance_cbuffer[];
extern "C" int32_t MemoryManager_Instance_uiinitFence;

// Per-thread allocation context word at .tls 0x146a8c000 + 0x9c0.  src: reasoned name
extern "C" __declspec(thread) int32_t etMemContextS;

extern "C" void MemoryManager_UpdateInitState(void* memoryManager, int32_t* state);
extern "C" void* BSResource_Archive2_AsyncReaderStream_ctor_BSResourceArchive2(void* memory, AsyncReaderStream* self);
extern "C" void BSTSmartPointer_operator_assign_BSXAudio2DataSrc(Target* target, void* object);

// Allocates a 0x38-byte object for the node and attaches it to the target,
// bracketing the allocation with the per-thread allocation context word.
// src: reasoned name
void BSResource_Archive2_AsyncReaderStream_DoClone(AsyncReaderStream* self, Target* arspResult)
{
    ContextWord saved;
    saved.value = etMemContextS;
    etMemContextS = 9;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    void* object = ((MemoryManager*)MemoryManager_Instance_cbuffer)->Allocate(0x38, 0, false);
    if (object != NULL)
        object = BSResource_Archive2_AsyncReaderStream_ctor_BSResourceArchive2(object, self);

    BSTSmartPointer_operator_assign_BSXAudio2DataSrc(arspResult, object);

    etMemContextS = saved.value;
}
}   // namespace ns_BSResource_Archive2_AsyncReaderStream_DoClone

// @f4 0x141b784e0  bsresource/BSResourceArchive2.cpp:1285
namespace ns_BSResource_Archive2_AsyncReaderStream_DoClose {
// An asynchronous resource stream: flags at 0xc (updated atomically), slot 1 opens, slot 2 closes.  src: modding community (CommonLibF4 BSResource::AsyncStream)
class StreamBase {
public:
    virtual ~StreamBase();
    virtual uint32_t DoOpen();
    virtual void DoClose();

    uint32_t uiTotalSize;
    volatile long flags;
};

// An asynchronous stream over a file inside an archive: the archive's stream at 0x18.  src: modding community (CommonLibF4 BSResource::Archive2::AsyncReaderStream)
class AsyncReaderStream : public StreamBase {
public:
    uint32_t DoOpen();
    void DoClose();

    uint64_t unk10;
    StreamBase* source;
};

// Closes the archive's stream: clears its state bits 1-3, then closes it.  src: modding community (CommonLibF4 + Address Library)
void AsyncReaderStream::DoClose()
{
    StreamBase* stream = source;
    long old;
    do {
        old = stream->flags;
    } while (_InterlockedCompareExchange(&stream->flags, old & ~0xE, old) != old);
    stream->DoClose();
}
}   // namespace ns_BSResource_Archive2_AsyncReaderStream_DoClose

// @f4 0x141b78510  bsresource/bsresourcestream.h:160
namespace ns_BSResource_Stream_DoCreateAsync {
template <class T> class BSTSmartPointerIntrusiveRefCount;
template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer;

namespace BSResource {
enum class ErrorCode : uint32_t { kNotExist = 1, kUnsupported = 8 };
class Stream;
class AsyncStream;

// DoCreateAsync is unsupported for this stream or location.
ErrorCode BSResource_Stream_DoCreateAsync(const Stream*, BSTSmartPointer<AsyncStream>&)
{
    return ErrorCode::kUnsupported;
}
}
}   // namespace ns_BSResource_Stream_DoCreateAsync

// @f4 0x141b78520  bsresource/bsresourcestream.h:164
namespace ns_BSResource_Stream_DoCreateOp {
template <class T> class BSTSmartPointerIntrusiveRefCount;
template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer;

namespace BSResource {
enum class ErrorCode : uint32_t { kNotExist = 1, kUnsupported = 8 };
class Stream;
class ICacheDriveOp;

// DoCreateOp is unsupported for this stream or location.
ErrorCode BSResource_Stream_DoCreateOp(const Stream*, BSTSmartPointer<ICacheDriveOp>&, const char*)
{
    return ErrorCode::kUnsupported;
}
}
}   // namespace ns_BSResource_Stream_DoCreateOp

// @f4 0x141b78530  bsresource/bsresourcestreambase.h:157
namespace ns_BSResource_StreamBase_DoGetInfo {
namespace BSResource {
enum class ErrorCode : uint32_t { kNotExist = 1, kUnsupported = 8 };
class Info;
class StreamBase;

// src: RTTI and the modding community resource stream interface.
ErrorCode DoGetInfo(StreamBase*, Info&)
{
    return ErrorCode::kUnsupported;
}
}
}   // namespace ns_BSResource_StreamBase_DoGetInfo

// @f4 0x141b78540  bsresource/bsresourcestream.h:166
namespace ns_BSResource_Stream_DoGetIsFromArchive {
namespace BSResource {
    class Stream;
}

// src: RTTI (slot 19 of BSResource::Stream's vtable, shared with 4 other vtables); the function's name is not known. It returns false.
bool BSResource_Stream_DoGetIsFromArchive(BSResource::Stream* object)
{
    return false;
}
}   // namespace ns_BSResource_Stream_DoGetIsFromArchive

// @f4 0x141b78550  bsresource/bsresourcestreambase.h:156
// Returns the constant.
uint64_t BSResource_StreamBase_DoGetKey()
{
    return 0xffffffff00000000ULL;
}

// @f4 0x141b78560  bsresource/bsresourcestream.h:157
namespace ns_BSResource_Stream_DoGetName {
extern "C" void* BSFixedString_ctor_char(void* self, uint32_t value);
extern "C" void BSFixedString_operator_assign_2(void* self, void* ptr);
extern "C" void BSFixedString_dtor(void* self);

extern "C" bool BSResource_Stream_DoGetName(void* self, void* arResult)
{
    void* local;
    void* result = BSFixedString_ctor_char(&local, 0);
    BSFixedString_operator_assign_2(arResult, result);
    BSFixedString_dtor(&local);
    return false;
}
}   // namespace ns_BSResource_Stream_DoGetName

// @f4 0x141b785a0  bsresource/BSResourceArchive2.cpp:1231
namespace ns_BSResource_Archive2_AsyncReaderStream_DoOpen {
// An asynchronous resource stream: flags at 0xc (updated atomically), slot 1 opens, slot 2 closes.  src: modding community (CommonLibF4 BSResource::AsyncStream)
class StreamBase {
public:
    virtual ~StreamBase();
    virtual uint32_t DoOpen();
    virtual void DoClose();

    uint32_t uiTotalSize;
    volatile long flags;
};

// An asynchronous stream over a file inside an archive: the archive's stream at 0x18.  src: modding community (CommonLibF4 BSResource::Archive2::AsyncReaderStream)
class AsyncReaderStream : public StreamBase {
public:
    uint32_t DoOpen();
    void DoClose();

    uint64_t unk10;
    StreamBase* source;
};

// Opens the archive's stream: sets its state bit 3, then opens it.  src: modding community (CommonLibF4 + Address Library)
uint32_t AsyncReaderStream::DoOpen()
{
    StreamBase* stream = source;
    long old;
    do {
        old = stream->flags;
    } while (_InterlockedCompareExchange(&stream->flags, old | 8, old) != old);
    return stream->DoOpen();
}
}   // namespace ns_BSResource_Archive2_AsyncReaderStream_DoOpen

// @f4 0x141b785d0  bsresource/bsresourcestream.h:154
namespace ns_BSResource_Stream_DoPrefetchAll {
namespace BSResource {
enum class ErrorCode : uint32_t { kNotExist = 1, kUnsupported = 8 };
class Stream;

// src: RTTI and the modding community resource stream interface.
ErrorCode DoPrefetchAll(const Stream*, uint32_t)
{
    return ErrorCode::kUnsupported;
}
}
}   // namespace ns_BSResource_Stream_DoPrefetchAll

// @f4 0x141b785e0  bsresource/bsresourceasyncstream.h:204
namespace ns_BSResource_AsyncStream_DoPrefetchAt {
namespace BSResource {
enum class ErrorCode : uint32_t { kNotExist = 1, kUnsupported = 8 };
class AsyncStream;

// src: RTTI and the modding community resource stream interface.
ErrorCode DoPrefetchAt(const AsyncStream*, uint64_t, uint64_t, uint32_t)
{
    return ErrorCode::kUnsupported;
}
}
}   // namespace ns_BSResource_AsyncStream_DoPrefetchAt

// @f4 0x141b785f0  bsresource/bsresourcestream.h:148
namespace ns_BSResource_Stream_DoPrefetchAt {
namespace BSResource {
enum class ErrorCode : uint32_t { kNotExist = 1, kUnsupported = 8 };
class Stream;

// src: RTTI and the modding community resource stream interface.
ErrorCode DoPrefetchAt(const Stream*, uint64_t, uint64_t, uint32_t)
{
    return ErrorCode::kUnsupported;
}
}
}   // namespace ns_BSResource_Stream_DoPrefetchAt

// @f4 0x141b78600  bsresource/bsresourcestream.h:162
namespace ns_BSResource_Stream_DoQTaggedPrioritizedReadSupported {
namespace BSResource {
    class Stream;
}

// src: RTTI (slot 17 of BSResource::Stream's vtable, shared with 4 other vtables); the function's name is not known. It returns false.
bool BSResource_Stream_DoQTaggedPrioritizedReadSupported(BSResource::Stream* object)
{
    return false;
}
}   // namespace ns_BSResource_Stream_DoQTaggedPrioritizedReadSupported

// @f4 0x141b78610  bsresource/bsresourcestream.h:142
namespace ns_BSResource_Stream_DoReadAt {
namespace BSResource {
enum class ErrorCode : uint32_t { kNotExist = 1, kUnsupported = 8 };
class Stream;

// src: RTTI and the modding community resource stream interface.
ErrorCode DoReadAt(const Stream*, void*, uint64_t, uint64_t, uint64_t&)
{
    return ErrorCode::kUnsupported;
}
}
}   // namespace ns_BSResource_Stream_DoReadAt

// @f4 0x141b78620  bsresource/bsresourcestream.h:146
namespace ns_BSResource_Stream_DoSetEndOfStream {
namespace BSResource {
enum class ErrorCode : uint32_t { kNotExist = 1, kUnsupported = 8 };
class Stream;

// src: RTTI and the modding community resource stream interface.
ErrorCode DoSetEndOfStream(Stream*)
{
    return ErrorCode::kUnsupported;
}
}
}   // namespace ns_BSResource_Stream_DoSetEndOfStream

// @f4 0x141b78630  bsresource/BSResourceArchive2.cpp:1251
namespace ns_BSResource_Archive2_AsyncReaderStream_DoStartPacketAlignedBufferedRead {
// The result of a stream operation.  src: modding community (CommonLibF4 BSResource::ErrorCode)
enum ErrorCode {
    kNone = 0,
    kUnsupported = 8
};

// A buffer for packet-aligned reads.  src: modding community (CommonLibF4 BSResource::AsyncStream::PacketAlignedBuffer)
struct PacketAlignedBuffer {
    uint64_t resultOffset;
};

// An asynchronous resource stream: flags at 0xc (bit 0: unusable), slot 7 starts a packet-aligned read.  src: modding community (CommonLibF4 BSResource::AsyncStream)
class AsyncStream {
public:
    virtual ~AsyncStream();
    virtual ErrorCode DoOpen();
    virtual void DoClose();
    virtual uint64_t DoGetKey() const;
    virtual ErrorCode DoGetInfo(void* info);
    virtual void DoClone(void* result) const;
    virtual ErrorCode DoStartRead(void* buffer, uint64_t bytes, uint64_t offset) const;
    virtual ErrorCode DoStartPacketAlignedBufferedRead(PacketAlignedBuffer* buffer, uint64_t bytes, uint64_t offset);

    uint32_t totalSize;
    uint32_t flags;
};

// An asynchronous stream over a file inside an archive: its stream at 0x18, start offset at 0x20, pending buffer at 0x28.  src: modding community (CommonLibF4 BSResource::Archive2::AsyncReaderStream)
class AsyncReaderStream : public AsyncStream {
public:
    ErrorCode DoStartPacketAlignedBufferedRead(PacketAlignedBuffer* buffer, uint64_t bytes, uint64_t offset);

    uint64_t unk10;
    AsyncStream* source;
    uint64_t startOffset;
    PacketAlignedBuffer* currentBuffer;
};

// Starts a packet-aligned read within the archived file and remembers the buffer until the wait.  src: modding community (CommonLibF4 + Address Library)
ErrorCode AsyncReaderStream::DoStartPacketAlignedBufferedRead(PacketAlignedBuffer* apBuffer, uint64_t aBytes, uint64_t aOffset)
{
    AsyncStream* stream = source;
    aOffset += startOffset;
    if (stream->flags & 1) {
        return kUnsupported;
    }
    ErrorCode result = stream->DoStartPacketAlignedBufferedRead(apBuffer, aBytes, aOffset);
    if (result == kNone) {
        currentBuffer = apBuffer;
    }
    return result;
}
}   // namespace ns_BSResource_Archive2_AsyncReaderStream_DoStartPacketAlignedBufferedRead

// @f4 0x141b78680  bsresource/BSResourceArchive2.cpp:1245
namespace ns_BSResource_Archive2_AsyncReaderStream_DoStartRead {
// The result of a stream operation.  src: modding community (CommonLibF4 BSResource::ErrorCode)
enum ErrorCode {
    kNone = 0,
    kNotExist = 1,
    kInvalidPath = 2,
    kFileError = 3,
    kInvalidType = 4,
    kMemoryError = 5,
    kBusy = 6,
    kInvalidParam = 7,
    kUnsupported = 8
};

// An asynchronous resource stream: flags at 0xc (bit 0: closed), slot 6 starts a read.  src: modding community (CommonLibF4 BSResource::AsyncStream)
class AsyncStream {
public:
    virtual ~AsyncStream();
    virtual ErrorCode DoOpen();
    virtual void DoClose();
    virtual uint64_t DoGetKey() const;
    virtual ErrorCode DoGetInfo(void* info);
    virtual void DoClone(void* result) const;
    virtual ErrorCode DoStartRead(void* buffer, uint64_t bytes, uint64_t offset) const;

    uint32_t totalSize;
    uint32_t flags;
};

// An asynchronous stream over a file inside an archive: the archive's stream at 0x18, the file's start offset at 0x20.  src: modding community (CommonLibF4 BSResource::Archive2::AsyncReaderStream)
class AsyncReaderStream : public AsyncStream {
public:
    ErrorCode DoStartRead(void* buffer, uint64_t bytes, uint64_t offset) const;

    uint64_t unk10;
    AsyncStream* source;
    uint64_t startOffset;
};

// Starts a read at an offset within the archived file, unless the archive's stream is unusable.  src: modding community (CommonLibF4 + Address Library)
ErrorCode AsyncReaderStream::DoStartRead(void* apBuffer, uint64_t aBytes, uint64_t aOffset) const
{
    AsyncStream* stream = source;
    aOffset += startOffset;
    if (stream->flags & 1) {
        return kUnsupported;
    }
    return stream->DoStartRead(apBuffer, aBytes, aOffset);
}
}   // namespace ns_BSResource_Archive2_AsyncReaderStream_DoStartRead

// @f4 0x141b786a0  bsresource/bsresourcestream.h:150
namespace ns_BSResource_Stream_DoStartTaggedPrioritizedRead {
class BSEventFlag;

namespace BSResource {
enum class ErrorCode : uint32_t { kNotExist = 1, kUnsupported = 8 };
class Stream;

// DoStartTaggedPrioritizedRead is unsupported for this stream or location.
ErrorCode BSResource_Stream_DoStartTaggedPrioritizedRead(const Stream*, void*, uint64_t, uint64_t, uint32_t, volatile uint32_t*, uint32_t&, BSEventFlag*)
{
    return ErrorCode::kUnsupported;
}
}
}   // namespace ns_BSResource_Stream_DoStartTaggedPrioritizedRead

// @f4 0x141b786b0  bsresource/BSResourceArchive2.cpp:1263
namespace ns_BSResource_Archive2_AsyncReaderStream_DoStartWrite {
namespace BSResource {
enum class ErrorCode : uint32_t { kNotExist = 1, kUnsupported = 8 };
namespace Archive2 {
class AsyncReaderStream;

// src: RTTI and the modding community resource stream interface.
ErrorCode DoStartWrite(const AsyncReaderStream*, const void*, uint64_t, uint64_t)
{
    return ErrorCode::kUnsupported;
}
}
}
}   // namespace ns_BSResource_Archive2_AsyncReaderStream_DoStartWrite

// @f4 0x141b786c0  bsresource/BSResourceArchive2.cpp:1267
namespace ns_BSResource_Archive2_AsyncReaderStream_DoTruncate {
namespace BSResource {
enum class ErrorCode : uint32_t { kNotExist = 1, kUnsupported = 8 };
namespace Archive2 {
class AsyncReaderStream;

// src: RTTI and the modding community resource stream interface.
ErrorCode DoTruncate(const AsyncReaderStream*, uint64_t)
{
    return ErrorCode::kUnsupported;
}
}
}
}   // namespace ns_BSResource_Archive2_AsyncReaderStream_DoTruncate

// @f4 0x141b786d0  bsresource/BSResourceArchive2.cpp:1274
namespace ns_BSResource_Archive2_AsyncReaderStream_DoWait {
// The result of a stream operation.  src: modding community (CommonLibF4 BSResource::ErrorCode)
enum ErrorCode {
    kNone = 0
};

// A buffer for packet-aligned reads: where the result starts, first.  src: modding community (CommonLibF4 BSResource::AsyncStream::PacketAlignedBuffer)
struct PacketAlignedBuffer {
    uint64_t resultOffset;
};

// An asynchronous resource stream: slot 11 waits for the pending operation.  src: modding community (CommonLibF4 BSResource::AsyncStream)
class AsyncStream {
public:
    virtual ~AsyncStream();
    virtual ErrorCode DoOpen();
    virtual void DoClose();
    virtual uint64_t DoGetKey() const;
    virtual ErrorCode DoGetInfo(void* info);
    virtual void DoClone(void* result) const;
    virtual ErrorCode DoStartRead(void* buffer, uint64_t bytes, uint64_t offset) const;
    virtual ErrorCode DoStartPacketAlignedBufferedRead(PacketAlignedBuffer* buffer, uint64_t bytes, uint64_t offset) const;
    virtual ErrorCode DoStartWrite(const void* buffer, uint64_t bytes, uint64_t offset) const;
    virtual ErrorCode DoTruncate(uint64_t bytes) const;
    virtual ErrorCode DoPrefetchAt(uint64_t bytes, uint64_t offset, uint32_t priority) const;
    virtual ErrorCode DoWait(uint64_t& transferred, bool block);

    uint32_t totalSize;
    uint32_t flags;
};

// An asynchronous stream over a file inside an archive: its stream at 0x18, start offset at 0x20, pending buffer at 0x28.  src: modding community (CommonLibF4 BSResource::Archive2::AsyncReaderStream)
class AsyncReaderStream : public AsyncStream {
public:
    ErrorCode DoWait(uint64_t& transferred, bool block);

    uint64_t unk10;
    AsyncStream* source;
    uint64_t startOffset;
    PacketAlignedBuffer* currentBuffer;
};

// Waits for the archive's stream; a finished packet read gets its result offset made relative to the file.  src: modding community (CommonLibF4 + Address Library)
ErrorCode AsyncReaderStream::DoWait(uint64_t& arTransferred, bool abBlock)
{
    ErrorCode result = source->DoWait(arTransferred, abBlock);
    if (result == kNone && currentBuffer) {
        currentBuffer->resultOffset -= startOffset;
    }
    currentBuffer = 0;
    return result;
}
}   // namespace ns_BSResource_Archive2_AsyncReaderStream_DoWait

// @f4 0x141b78710  bsresource/bsresourcestream.h:152
namespace ns_BSResource_Stream_DoWaitTags {
class BSEventFlag;

namespace BSResource {
enum class ErrorCode : uint32_t { kNotExist = 1, kUnsupported = 8 };
class Stream;

// DoWaitTags is unsupported for this stream or location.
ErrorCode BSResource_Stream_DoWaitTags(const Stream*, volatile uint32_t*, uint32_t, BSEventFlag*)
{
    return ErrorCode::kUnsupported;
}
}
}   // namespace ns_BSResource_Stream_DoWaitTags

// @f4 0x141b78720  bscore/BSTObjectArena.h:535
namespace ns_BSTObjectArena_End_Archive2 {
// src: REASONED builds the current iterator state, following the next chunk when needed.
uintptr_t* GetCurrentChunkIteratorAtBoundary500(const uintptr_t* fields, uintptr_t* result) {
    const uintptr_t chunk = fields[3];
    uintptr_t current = fields[5];
    if (chunk && current >= chunk + 0x500) {
        const uintptr_t next = *reinterpret_cast<const uintptr_t*>(chunk + 0x500);
        current = next ? next : current;
    }
    result[0] = current;
    result[1] = 0;
    return result;
}
}   // namespace ns_BSTObjectArena_End_Archive2

// @f4 0x141b78760  bsresource/BSResourceArchive2.cpp:95
namespace ns_BSResource_Archive2_DataReader_DataLoader_FillIOBuffer {
namespace BSResource {

enum ErrorCode { RC_OK = 0, RC_INVALID = 8 };

class Stream
{
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06();
    virtual ErrorCode DoRead(void* apBuffer, uint64_t auiBytes, uint64_t auiOffset, uint64_t& auiRead) const;

    char pad8[4];
    uint32_t uiFlags;
};

struct StreamSmartPtr { Stream* p; };

namespace Archive2 {
class DataReader
{
public:
    class DataLoader
    {
    public:
        ErrorCode FillIOBuffer(StreamSmartPtr& arspStream);

        void* pBuffer;
        char pad8[0x18 - 8];
        uint64_t uiOffset;
        uint64_t uiBufferPos;
        uint64_t uiBufferSize;
    };
};

// src: PC_PDB_2019 0x141b78760
ErrorCode DataReader::DataLoader::FillIOBuffer(StreamSmartPtr& arspStream)
{
    uint64_t end = 0;
    ErrorCode eResult;
    Stream* pStream = arspStream.p;
    if (pStream->uiFlags & 1)
        eResult = RC_INVALID;
    else
        eResult = pStream->DoRead(pBuffer, 0x100000, uiOffset, end);
    uiOffset += end;
    uiBufferSize = end;
    uiBufferPos = 0;
    return eResult;
}
}}
}   // namespace ns_BSResource_Archive2_DataReader_DataLoader_FillIOBuffer

// @f4 0x141b787c0  bssystem/BSTBTreeFile.h:1798
namespace ns_BSBTreeFile_PGFSEDL_GetAt_Archive2 {
// A 0x28-byte slot.
struct Slot
{
    uint8_t unk00[0x28];
};

struct Target;

void BSResource_Archive2_Index_Entry_operator_assign(Target* target, Slot* slot);

struct Table
{
    bool BSBTreeFile_PGFSEDL_GetAt_Archive2(uint32_t index, Target* target);

    Slot slots[0x66];   // 0x000
    uint8_t        unkFF0[0xC];
    uint32_t       countAndFlag;  // 0xFFC, top bit is a flag
};

// Hands the slot to the target when the index is in range; returns whether it was.
bool Table::BSBTreeFile_PGFSEDL_GetAt_Archive2(uint32_t auiPos, Target* arEntry)
{
    bool valid = auiPos < (countAndFlag & 0x7FFFFFFF);
    if (valid)
    {
        BSResource_Archive2_Index_Entry_operator_assign(arEntry, &slots[auiPos]);
    }
    return valid;
}
}   // namespace ns_BSBTreeFile_PGFSEDL_GetAt_Archive2

// @f4 0x141b78970  bsresource/BSResourceArchive2.cpp:110
namespace ns_BSResource_Archive2_DataReader_DataLoader_GetData {
struct BSTSmartPointerIntrusiveRefCount;
template<class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* operator->() const { return pPtr; }
    T* pPtr;
};

namespace BSResource {
enum ErrorCode { kNone = 0, kUnsupported = 8 };
class Info;
class StreamBase {
public:
    virtual ~StreamBase();
    virtual ErrorCode DoOpen() = 0;
    virtual void DoClose() = 0;
    virtual uint64_t DoGetKey() const;
    virtual ErrorCode DoGetInfo(Info&);
    uint32_t totalSize;
    uint32_t flags;
};
class Stream : public StreamBase {
public:
    ErrorCode ReadAt(void* dest, uint64_t size, uint64_t position, uint64_t& bytesRead) const
    {
        return (flags & 1) ? kUnsupported : DoReadAt(dest, size, position, bytesRead);
    }

    virtual void DoClone(BSTSmartPointer<Stream>&) const = 0;
    virtual ErrorCode DoRead(void*, uint64_t, uint64_t&) const = 0;
    virtual ErrorCode DoReadAt(void*, uint64_t, uint64_t, uint64_t&) const;
};

namespace Archive2 {
namespace DataReader {
class DataLoader {
public:
    // src: PC_PDB_2019 0x141b78760
    ErrorCode FillIOBuffer(const BSTSmartPointer<Stream>& arspStream)
    {
        uint64_t bytesRead = 0;
        ErrorCode result = arspStream->ReadAt(Buffer.pPtr, 0x100000, Position, bytesRead);
        Position += bytesRead;
        IOBufferPos = 0;
        IOBufferEnd = bytesRead;
        return result;
    }

    ErrorCode GetData(const BSTSmartPointer<Stream>& arspStream, void* apData, uint64_t aSize);

    MemoryManager::AutoScrapBuffer Buffer;
    BSTSmartPointer<Stream> spStream;
    uint64_t InitialPosition;
    uint64_t Position;
    uint64_t IOBufferPos;
    uint64_t IOBufferEnd;
};

}
}
}

// src: PC_PDB_2019 0x141b78970
BSResource::ErrorCode BSResource::Archive2::DataReader::DataLoader::GetData(const BSTSmartPointer<Stream>& arspStream, void* apData, uint64_t aSize)
{
    unsigned char* output = static_cast<unsigned char*>(apData);
    ErrorCode result = kNone;
    while (aSize && result == kNone) {
        if (IOBufferPos == IOBufferEnd) {
            result = FillIOBuffer(arspStream);
        } else {
            uint64_t count = IOBufferEnd - IOBufferPos;
            if (aSize < count)
                count = aSize;
            const unsigned char* src = static_cast<unsigned char*>(Buffer.pPtr) + IOBufferPos;
            memcpy_s(output, aSize, src, count);
            IOBufferPos += count;
            aSize -= count;
            output += count;
        }
    }
    return result;
}
}   // namespace ns_BSResource_Archive2_DataReader_DataLoader_GetData

// @f4 0x141b78a70  bsresource/BSResourceArchive2.cpp:785
namespace ns_BSResource_Archive2_Index_GetDataFileAt_AsyncStream {
extern "C" void BSTSmartPointer_operator_assign_BSResourceArchive2(void* self, void* entry);

struct Index {
    uint8_t unk00[0x830];
    uint8_t entries[0x1400];
    uint32_t count;
};

extern "C" bool BSResource_Archive2_Index_GetDataFileAt_AsyncStream(Index* self, void* arspStream, uint32_t aIndex)
{
    bool valid = aIndex < self->count;
    if (valid) {
        BSTSmartPointer_operator_assign_BSResourceArchive2(arspStream, self->entries + static_cast<uint64_t>(aIndex) * 8);
    }
    return valid;
}
}   // namespace ns_BSResource_Archive2_Index_GetDataFileAt_AsyncStream

// @f4 0x141b78ab0  bsresource/BSResourceArchive2.cpp:772
namespace ns_BSResource_Archive2_Index_GetDataFileAt_Stream {
extern "C" void BSTSmartPointer_operator_assign_BSResource_TESDataHandler(void* self, void* param);

extern "C" bool BSResource_Archive2_Index_GetDataFileAt_Stream(uint8_t* self, void* arspStream, uint32_t aIndex)
{
    bool result = aIndex < *reinterpret_cast<uint32_t*>(self + 0x1C30);
    if (result) {
        uint8_t* base = self + 0x30;
        BSTSmartPointer_operator_assign_BSResource_TESDataHandler(arspStream, base + static_cast<uint64_t>(aIndex) * 8);
    }
    return result;
}
}   // namespace ns_BSResource_Archive2_Index_GetDataFileAt_Stream

// @f4 0x141b78af0  bsresource/BSResourceArchive2.cpp:799
namespace ns_BSResource_Archive2_Index_GetDataFileIndex {
namespace BSResource
{
    // src: PC_PDB_2019 (BSResource::ID, 12 bytes: a file, extension and directory hash; uiDir at 8, the other names assumed)
    struct ID
    {
        unsigned __int64 QFileAndExt() const { return (static_cast<unsigned __int64>(uiExt) << 32) | uiFile; }
        bool operator==(const ID& arOther) const { return (QFileAndExt() == arOther.QFileAndExt()) & (uiDir == arOther.uiDir); }

        unsigned int uiFile;   // 0x00
        unsigned int uiExt;    // 0x04
        unsigned int uiDir;    // 0x08
    };

    namespace Archive2
    {
        // src: PC_PDB_2019 (BSTSmallIndexScatterTable<...BSResource::ID*, Index::NameIDAccess...> over the data file IDs,
        // 32 bytes: a slot per ID hash, each holding the file's index in its high half and the next slot of the chain in
        // its low half, 0xffff ending either; field names assumed)
        struct DataFileScatterTable
        {
            unsigned int QFirstSlot(unsigned int auiHash) const { return pSlots[auiHash & uiMask]; }
            unsigned int QNextSlot(unsigned int auiSlot) const { return pSlots[auiSlot & 0xffff]; }

            void* pArray;           // 0x00
            unsigned int* pSlots;   // 0x08
            unsigned int uiSize;    // 0x10
            unsigned int uiMask;    // 0x14
            char cData18[0x20 - 0x18];
        };

        // src: PC_PDB_2019 (BSResource::Archive2::Index, 7264 bytes: NameTable at 0x10, DataFileNameIDA at 0x1030,
        // DataFileCount at 0x1c30)
        class Index
        {
        public:
            unsigned int GetDataFileIndex(const ID& aID);

            char cData00[0x10];
            DataFileScatterTable NameTable;   // 0x10
            char cData30[0x1030 - 0x30];
            ID DataFileNameIDA[256];          // 0x1030
            unsigned int DataFileCount;       // 0x1c30
        };

        // The index of the data file with this ID, or the data file count when there is none.
        // src: PC_PDB_2019 0x141b78af0
        unsigned int Index::GetDataFileIndex(const ID& aID)
        {
            unsigned int uiSlot = NameTable.QFirstSlot(aID.uiFile);
            unsigned int uiIndex = DataFileCount;
            if ((uiSlot & 0xffff0000) != 0xffff0000)
            {
                const unsigned int uiFirst = uiSlot >> 16;
                if (DataFileNameIDA[uiFirst] == aID)
                    uiIndex = uiFirst;
                else
                {
                    const unsigned int uiNotFound = DataFileCount;
                    const DataFileScatterTable& rTable = NameTable;
                    while (uiIndex == uiNotFound && (uiSlot & 0xffff) != 0xffff)
                    {
                        uiSlot = rTable.QNextSlot(uiSlot);
                        const unsigned int uiFile = uiSlot >> 16;
                        if (DataFileNameIDA[uiFile] == aID)
                            uiIndex = uiFile;
                    }
                }
            }
            return uiIndex;
        }
    }
}
}   // namespace ns_BSResource_Archive2_Index_GetDataFileIndex

// @f4 0x141b78ce0  bscore/bstsingleton.h:184
namespace ns_BSTSingletonSDM_InitSDM_Archive2 {
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_Archive2[];
extern void* BSTSingletonSDMBase_pinstanceS_Archive2;
void* BSResource_Archive2_Manager_ctor(void*);

void BSTSingletonSDM_InitSDM_Archive2()
{
    if (BSTSingletonSDMBase_pinstanceS_Archive2 == 0)
    {
        BSTSingletonSDMBase_pinstanceS_Archive2 = BSResource_Archive2_Manager_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_Archive2);
    }
}
}   // namespace ns_BSTSingletonSDM_InitSDM_Archive2

// @f4 0x141b78d10  bscore/bstsingleton.h:184
namespace ns_BSTSingletonSDM_InitSDM_SDirectory2 {
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_SDirectory2[];
extern void* BSTSingletonSDMBase_pinstanceS_SDirectory2;
void* BSResource_SDirectory2_ThreadCursor_ctor(void*);

void BSTSingletonSDM_InitSDM_SDirectory2()
{
    if (BSTSingletonSDMBase_pinstanceS_SDirectory2 == 0)
    {
        BSTSingletonSDMBase_pinstanceS_SDirectory2 = BSResource_SDirectory2_ThreadCursor_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_SDirectory2);
    }
}
}   // namespace ns_BSTSingletonSDM_InitSDM_SDirectory2

// @f4 0x141b78d40  bscore/bstsingleton.h:101
namespace ns_BSTSingletonSDMBase_InitSDM_Archive2 {
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_Archive2[];
extern void* BSTSingletonSDMBase_pinstanceS_Archive2;
void* BSResource_Archive2_Manager_ctor(void*);

void BSTSingletonSDMBase_InitSDM_Archive2()
{
    if (BSTSingletonSDMBase_pinstanceS_Archive2 == 0)
    {
        BSTSingletonSDMBase_pinstanceS_Archive2 = BSResource_Archive2_Manager_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_Archive2);
    }
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_Archive2

// @f4 0x141b78d70  bscore/bstsingleton.h:101
namespace ns_BSTSingletonSDMBase_InitSDM_SDirectory2 {
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_SDirectory2[];
extern void* BSTSingletonSDMBase_pinstanceS_SDirectory2;
void* BSResource_SDirectory2_ThreadCursor_ctor(void*);

void BSTSingletonSDMBase_InitSDM_SDirectory2()
{
    if (BSTSingletonSDMBase_pinstanceS_SDirectory2 == 0)
    {
        BSTSingletonSDMBase_pinstanceS_SDirectory2 = BSResource_SDirectory2_ThreadCursor_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_SDirectory2);
    }
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_SDirectory2

// @f4 0x141b78da0  bscore/BSTArray.inl:1486
namespace ns_BSTArray_InitialReserve_SDirectory2 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void BSTArray_InitialReserve_SDirectory2(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_InitialReserve_SDirectory2(uint32_t aiReserveSize)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, aiReserveSize, 8);
}
}   // namespace ns_BSTArray_InitialReserve_SDirectory2

// @f4 0x141b78e10  bscore/BSTSmallIndexScatterTable.h:250
namespace ns_BSTSmallIndexScatterTable_Insert_BSResource {
class IndexedHashEntries;

struct IndexHashTable {
    void* unknown00;
    int32_t* buckets;
    uint32_t size;
    uint32_t mask;
    uint32_t capacity;
};

extern int32_t BSTSmallIndexScatterTableUtil_uiInvalidTableA[];

int32_t* BSTSmallIndexScatterTableUtil_NewTable(uint32_t capacity);
bool BSTSmallIndexScatterTable_BaseInsert_BSResource(IndexHashTable* table, uint32_t index, const IndexedHashEntries* entries);
void BSTSmallIndexScatterTable_Resize_BSResource(IndexHashTable* table, const IndexedHashEntries* entries);

// src: reasoned name from initializing empty buckets and retrying insertion after a grow.
bool InsertHashIndexWithGrowth(IndexHashTable* table, uint32_t auiIndex, const IndexedHashEntries* arContainer)
{
    if (table->buckets == BSTSmallIndexScatterTableUtil_uiInvalidTableA) {
        int32_t* buckets = BSTSmallIndexScatterTableUtil_NewTable(2);
        table->capacity = 2;
        table->buckets = buckets;
    } else {
        const bool inserted = BSTSmallIndexScatterTable_BaseInsert_BSResource(table, auiIndex, arContainer);
        if (inserted) {
            return inserted;
        }
        BSTSmallIndexScatterTable_Resize_BSResource(table, arContainer);
    }

    return BSTSmallIndexScatterTable_BaseInsert_BSResource(table, auiIndex, arContainer);
}
}   // namespace ns_BSTSmallIndexScatterTable_Insert_BSResource

// @f4 0x141b78ff0  bssystem/BSTBTreeFile.h:422
namespace ns_BSBTreeFile_PageBasics_BSResource_ID_4096_InsertSplit {
extern "C" __declspec(dllimport) errno_t __cdecl memcpy_s(void*, size_t, const void*, size_t);
namespace BSResource {
struct FileID { unsigned int uiFile, uiExt;
    FileID() {}
    FileID(const FileID& other) : uiFile(other.uiFile), uiExt(other.uiExt) {}
    FileID& operator=(const FileID& other) { unsigned __int64 value = ((unsigned __int64)other.uiExt << 32) | other.uiFile; uiFile = (unsigned int)value; uiExt = (unsigned int)(value >> 32); return *this; }
};
struct ID : FileID { unsigned int uiDir;
    ID(const ID& other) : FileID(other), uiDir(other.uiDir) {}
    ID& operator=(const ID& other) { uiDir = other.uiDir; FileID::operator=(other); return *this; }
};
}
namespace BSBTreeFile {
template<class Key, unsigned int Size> struct PageBasics {
    struct InteriorNode { Key KeyA[204]; unsigned __int64 uiPageIndexA[205]; unsigned int uiReserved; unsigned int uiCount; };
    static void InsertSplit(InteriorNode* __restrict apDest, InteriorNode* __restrict apSrc, Key& arKeySplit, unsigned __int64 auiPageIndex, unsigned int auiPos);
};
}
typedef BSBTreeFile::PageBasics<BSResource::ID,4096>::InteriorNode Node;
void BSBTreeFile_PageBasics_BSResource_ID_4096_ShiftRight(Node*, unsigned int, unsigned int);
void BSBTreeFile_PageBasics_BSResource_ID_4096_MoveToNode(Node* __restrict, unsigned int, Node* __restrict, unsigned int, unsigned int);
// src: PC_PDB_2019 0x141b78ff0
template<> void BSBTreeFile::PageBasics<BSResource::ID,4096>::InsertSplit(Node* __restrict apDest, Node* __restrict apSrc, BSResource::ID& arKeySplit, unsigned __int64 auiPageIndex, unsigned int auiPos)
{
    unsigned __int64 firstChild = auiPageIndex;
    if (auiPos < 102) {
        BSResource::ID savedKey(arKeySplit);
        firstChild = apSrc->uiPageIndexA[102];
        arKeySplit = apSrc->KeyA[101];
        memcpy_s(apDest, 1224, &apSrc->KeyA[102], 1224);
        memcpy_s(&apDest->uiPageIndexA[1], 816, &apSrc->uiPageIndexA[103], 816);
        BSBTreeFile_PageBasics_BSResource_ID_4096_ShiftRight(apSrc, auiPos, 101);
        new (&apSrc->KeyA[auiPos]) BSResource::ID(savedKey);
        apSrc->uiPageIndexA[auiPos + 1] = auiPageIndex;
    } else {
        unsigned int destIndex = 0;
        auiPos -= 102;
        if (!auiPos) goto copyRemaining;
        {
            BSResource::ID savedKey(arKeySplit);
            firstChild = apSrc->uiPageIndexA[103];
            arKeySplit = apSrc->KeyA[102];
            unsigned int index = auiPos - 1;
            BSBTreeFile_PageBasics_BSResource_ID_4096_MoveToNode(apDest, 0, apSrc, 103, index);
            new (&apDest->KeyA[index]) BSResource::ID(savedKey);
            apDest->uiPageIndexA[index + 1] = auiPageIndex;
            destIndex = auiPos;
        }
        if (auiPos >= 102) goto finish;
copyRemaining:
        BSBTreeFile_PageBasics_BSResource_ID_4096_MoveToNode(apDest, destIndex, apSrc, destIndex + 102, 102 - destIndex);
    }
finish:
    apDest->uiCount = 102;
    apDest->uiPageIndexA[0] = firstChild;
    apSrc->uiCount = 102;
}
}   // namespace ns_BSBTreeFile_PageBasics_BSResource_ID_4096_InsertSplit

// @f4 0x141b791c0  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_Archive2 {
extern void* BSTSingletonSDMBase_pinstanceS_Archive2;
void BSResource_Archive2_Manager_dtor(void*);

void BSTSingletonSDM_KillSDM_Archive2()
{
    if (BSTSingletonSDMBase_pinstanceS_Archive2 != 0)
    {
        BSResource_Archive2_Manager_dtor(BSTSingletonSDMBase_pinstanceS_Archive2);
        BSTSingletonSDMBase_pinstanceS_Archive2 = 0;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_Archive2

// @f4 0x141b791f0  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_SDirectory2 {
// BSResource::SDirectory2::ThreadCursor: the singleton object (destroyed through its virtual destructor).
class ThreadCursor {
public:
    virtual ~ThreadCursor();
};

extern ThreadCursor* BSTSingletonSDMBase_pinstanceS_SDirectory2;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSResource::SDirectory2::ThreadCursor,BSTSingletonSDMOpStaticBuffer>
struct BSResource_SDirectory2_ThreadCursorSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSResource_SDirectory2_ThreadCursorSDM::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_SDirectory2) {
        BSTSingletonSDMBase_pinstanceS_SDirectory2->~ThreadCursor();
        BSTSingletonSDMBase_pinstanceS_SDirectory2 = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_SDirectory2

// @f4 0x141b79220  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_Archive2 {
extern void* BSTSingletonSDMBase_pinstanceS_Archive2;
void BSResource_Archive2_Manager_dtor(void*);

void BSTSingletonSDMBase_KillSDM_Archive2()
{
    if (BSTSingletonSDMBase_pinstanceS_Archive2 != 0)
    {
        BSResource_Archive2_Manager_dtor(BSTSingletonSDMBase_pinstanceS_Archive2);
        BSTSingletonSDMBase_pinstanceS_Archive2 = 0;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_Archive2

// @f4 0x141b79250  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_SDirectory2 {
// BSResource::SDirectory2::ThreadCursor: the singleton object (destroyed through its virtual destructor).
class ThreadCursor {
public:
    virtual ~ThreadCursor();
};

extern ThreadCursor* BSTSingletonSDMBase_pinstanceS_SDirectory2;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSResource::SDirectory2::ThreadCursor,BSTSingletonSDMOpStaticBuffer<BSResource::SDirectory2::ThreadCursor>>>
struct BSResource_SDirectory2_ThreadCursorSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSResource_SDirectory2_ThreadCursorSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_SDirectory2) {
        BSTSingletonSDMBase_pinstanceS_SDirectory2->~ThreadCursor();
        BSTSingletonSDMBase_pinstanceS_SDirectory2 = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_SDirectory2

// @f4 0x141b792b0  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_ArchiveRegisteredEvent {
struct BSTEventSinkBSResource_ArchiveRegisteredEvent;  // BSTEventSink<BSResource::ArchiveRegisteredEvent>

// BSTArray<BSTEventSink<BSResource::ArchiveRegisteredEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSResource_ArchiveRegisteredEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkBSResource_ArchiveRegisteredEventPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTEventSinkBSResource_ArchiveRegisteredEvent*));
}
}   // namespace ns_BSTArray_MoveItems_ArchiveRegisteredEvent

// @f4 0x141b792e0  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_ClearRegistryEvent {
struct BSTEventSinkBSResource_Archive2_ClearRegistryEvent;  // BSTEventSink<BSResource::Archive2::ClearRegistryEvent>

// BSTArray<BSTEventSink<BSResource::Archive2::ClearRegistryEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSResource_Archive2_ClearRegistryEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkBSResource_Archive2_ClearRegistryEventPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTEventSinkBSResource_Archive2_ClearRegistryEvent*));
}
}   // namespace ns_BSTArray_MoveItems_ClearRegistryEvent

// @f4 0x141b79310  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_RegisteredEvent {
struct BSTEventSinkBSResource_Archive2_RegisteredEvent;  // BSTEventSink<BSResource::Archive2::RegisteredEvent>

// BSTArray<BSTEventSink<BSResource::Archive2::RegisteredEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSResource_Archive2_RegisteredEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkBSResource_Archive2_RegisteredEventPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTEventSinkBSResource_Archive2_RegisteredEvent*));
}
}   // namespace ns_BSTArray_MoveItems_RegisteredEvent

// @f4 0x141b79340  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_StreamOpenedEvent {
struct BSTEventSinkBSResource_Archive2_StreamOpenedEvent;  // BSTEventSink<BSResource::Archive2::StreamOpenedEvent>

// BSTArray<BSTEventSink<BSResource::Archive2::StreamOpenedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSResource_Archive2_StreamOpenedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkBSResource_Archive2_StreamOpenedEventPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTEventSinkBSResource_Archive2_StreamOpenedEvent*));
}
}   // namespace ns_BSTArray_MoveItems_StreamOpenedEvent

// @f4 0x141b79370  bscore/BSTArray.inl:1478
namespace ns_BSTArray_BSResource_SDirectory2_Cursor_BSTArrayHeapAllocator_MoveItems {
struct BSResource_SDirectory2_Cursor;  // BSResource::SDirectory2::Cursor

// BSTArray<BSResource::SDirectory2::Cursor*, BSTArrayHeapAllocator>
struct BSResource_SDirectory2_CursorPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSResource_SDirectory2_CursorPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSResource_SDirectory2_Cursor*));
}
}   // namespace ns_BSTArray_BSResource_SDirectory2_Cursor_BSTArrayHeapAllocator_MoveItems

// @f4 0x141b793e0  bssystem/BSTBTreeFile.h:324
namespace ns_BSBTreeFile_PageBasics_BSResource_ID_4096_MoveLeft {
struct Vec3 { float x, y, z; };

void BSBTreeFile_PageBasics_BSResource_ID_4096_MoveLeft(Vec3* apNode, uint32_t auiDest, uint32_t auiStart, uint32_t auiCount)
{
    if (auiStart == auiDest)
        return;
    if (auiCount == 0)
        return;
    uint32_t bytes12 = auiCount * sizeof(Vec3);
    uint32_t bytes8 = auiCount * sizeof(uint64_t);
    memmove_s(apNode + auiDest, bytes12, apNode + auiStart, bytes12);
    uint64_t* second = (uint64_t*)apNode;
    memmove_s(second + ((uint64_t)auiDest + 0x133), bytes8, second + ((uint64_t)auiStart + 0x133), bytes8);
}
}   // namespace ns_BSBTreeFile_PageBasics_BSResource_ID_4096_MoveLeft

// @f4 0x141b794b0  bssystem/BSTBTreeFile.h:345
namespace ns_BSBTreeFile_PageBasics_BSResource_ID_4096_MoveRight {
extern "C" {
extern void* imp_memmove_s;
}

namespace BSResource {
struct ID {
    uint8_t data[12];
};
}

namespace BSBTreeFile {

template <typename T, unsigned int N>
struct PageBasics {
    struct InteriorNode {
        BSResource::ID KeyA[204];
        uint64_t uiPageIndexA[205];
    };

    static void MoveRight(InteriorNode* apNode, unsigned int auiStart, unsigned int auiDest, unsigned int auiCount);
};

}

// src: PC_PDB_2019 0x141b794b0
void BSBTreeFile::PageBasics<BSResource::ID, 4096>::MoveRight(InteriorNode* apNode, unsigned int auiStart, unsigned int auiDest, unsigned int auiCount)
{
    if (auiDest == auiStart)
        return;
    if (!auiCount)
        return;

    unsigned int start = auiStart;
    unsigned int dest = auiDest;
    unsigned int keyBytes = auiCount * sizeof(BSResource::ID);
    unsigned int indexBytes = auiCount * sizeof(uint64_t);

    ((void* (__cdecl*)(void*, size_t, const void*, size_t))imp_memmove_s)(apNode->KeyA + dest, keyBytes, apNode->KeyA + start, keyBytes);
    ((void* (__cdecl*)(void*, size_t, const void*, size_t))imp_memmove_s)((uint8_t*)apNode + 2456 + dest * sizeof(uint64_t), indexBytes, (uint8_t*)apNode + 2456 + start * sizeof(uint64_t), indexBytes);
}
}   // namespace ns_BSBTreeFile_PageBasics_BSResource_ID_4096_MoveRight

// @f4 0x141b79580  bssystem/BSTBTreeFile.h:304
namespace ns_BSBTreeFile_PageBasics_BSResource_ID_4096_MoveToNode {
// src: PC_PDB_2019 0x141b79580

namespace BSResource {

struct FileID {
    uint32_t uiFile;
    uint32_t uiExt;

    __forceinline uint64_t GetValue64() const {
        return (static_cast<uint64_t>(uiExt) << 32) | uiFile;
    }
    __forceinline void SetValue64(uint64_t aVal) {
        uiFile = static_cast<uint32_t>(aVal);
        uiExt = static_cast<uint32_t>(aVal >> 32);
    }
    __forceinline FileID& operator=(const FileID& arOther) {
        SetValue64(arOther.GetValue64());
        return *this;
    }
    __forceinline bool operator==(const FileID& arOther) const {
        return GetValue64() == arOther.GetValue64();
    }
    __forceinline bool operator<(const FileID& arOther) const {
        return GetValue64() < arOther.GetValue64();
    }
    __forceinline bool operator>(const FileID& arOther) const {
        return GetValue64() > arOther.GetValue64();
    }
};

struct ID : FileID {
    uint32_t uiDir;

    __forceinline ID& operator=(const ID& arOther) {
        uiDir = arOther.uiDir;
        FileID::operator=(arOther);
        return *this;
    }
    __forceinline bool operator==(const ID& arOther) const {
        return (uiDir == arOther.uiDir) & FileID::operator==(arOther);
    }
    __forceinline bool operator<(const ID& arOther) const {
        return (uiDir < arOther.uiDir) | ((uiDir == arOther.uiDir) & FileID::operator<(arOther));
    }
    __forceinline bool operator>(const ID& arOther) const {
        return (uiDir > arOther.uiDir) | ((uiDir == arOther.uiDir) & FileID::operator>(arOther));
    }
};

class Stream {
public:
    virtual ~Stream();
    uint32_t pad08;
    long uiRefCount;

    __forceinline void DecRef() {
        long expected = uiRefCount;
        long oldVal;
        long newVal;
        do {
            oldVal = expected;
            newVal = oldVal - 0x1000;
            expected = _InterlockedCompareExchange(&uiRefCount, newVal, oldVal);
        } while (expected != oldVal);
        if ((newVal & 0xfffff000) == 0) {
            delete this;
        }
    }
};

namespace Archive2 {
namespace Index {
class Pager;
struct EntryHeader {
    BSResource::ID NameID;
    uint8_t DataFileIndex;
    uint8_t ChunkCount;
    uint16_t ChunkOffsetOrType;
};
class Entry : public EntryHeader {
public:
    char Buffer[16];
    void* StringName;

    Entry(const Entry& arOther);
    ~Entry();
    Entry& operator=(const Entry& arOther);
    __forceinline const BSResource::ID& GetKey() const { return NameID; }
};
}
}

} // namespace BSResource

namespace BGSCombinedCellGeometryDB {
class CDXInfoKey {
public:
    uint64_t HighBits;
    uint64_t LowBits;

    __forceinline const CDXInfoKey& GetKey() const { return *this; }
    __forceinline bool operator==(const CDXInfoKey& o) const {
        return HighBits == o.HighBits && LowBits == o.LowBits;
    }
    __forceinline bool operator<(const CDXInfoKey& o) const {
        return HighBits < o.HighBits || (HighBits == o.HighBits && LowBits < o.LowBits);
    }
    __forceinline bool operator>(const CDXInfoKey& o) const {
        return HighBits > o.HighBits || (HighBits == o.HighBits && LowBits > o.LowBits);
    }
};
namespace CDX { class Pager; }
} // namespace BGSCombinedCellGeometryDB

namespace BSTextureArray {
class PagerType;
class MasterTexture;

struct Info {
    uint32_t uiWidth;
    uint32_t uiHeight;
    uint32_t uiFormat;
    uint32_t uiUserKey;

    __forceinline uint64_t Low64() const {
        return (static_cast<uint64_t>(uiHeight) << 32) | uiWidth;
    }
    __forceinline uint64_t High64() const {
        return (static_cast<uint64_t>(uiUserKey) << 32) | uiFormat;
    }
    __forceinline bool operator==(const Info& o) const {
        return Low64() == o.Low64() && High64() == o.High64();
    }
    __forceinline bool operator<(const Info& o) const {
        return Low64() <= o.Low64() && (Low64() != o.Low64() || High64() < o.High64());
    }
    __forceinline bool operator>(const Info& o) const {
        return o < *this;
    }
};

namespace MasterTextureDB {
struct Entry {
    Info Key;
    MasterTexture* pValue;

    __forceinline const Info& GetKey() const { return Key; }
};
}

class MasterTexture {
public:
    struct IDToVirtualEntry {
        BSResource::ID ID;
        uint32_t uiVirtualIndex;

        __forceinline const BSResource::ID& GetKey() const { return ID; }
    };
};

} // namespace BSTextureArray

namespace BSGraphics {
struct TextureHeader {
    uint64_t ui64;
};
}

namespace BSTextureStreamer {
class Pager;
struct TextureDescHeader {
    BSResource::ID ID;
    uint8_t ucDataFileIndex;
    uint8_t ucChunkCount;
    uint16_t usChunkOffset;
};
struct ChunkDesc {
    uint64_t uiDataFileOffset;
    uint32_t uiSize;
    uint32_t uiUncompressedSize;
    uint16_t usMipFirst;
    uint16_t usMipLast;
    uint32_t uiPadding;
};
template <class Hdr>
struct NativeDesc : TextureDescHeader {
    Hdr Info;
    ChunkDesc ChunkA[4];
    BSFixedString StreamName;

    NativeDesc(const NativeDesc& arOther);
    const NativeDesc& operator=(const NativeDesc& arOther);

    __forceinline const BSResource::ID& GetKey() const { return ID; }
};
}

namespace BSStaticTriShapeDB {
namespace Index {
class Pager;
struct Entry {
    BSResource::ID NameID;
    uint32_t BaseOffset;
    BSResource::Stream* Stream;
    uint64_t VertexDesc;
    uint32_t VertexCount;
    uint32_t IndexCount;

    Entry(const Entry& arOther);
    __forceinline ~Entry() {
        if (Stream) {
            Stream->DecRef();
        }
    }
    __forceinline const BSResource::ID& GetKey() const { return NameID; }
};
}
}

namespace BSBTreeFile {

template <class Pager, class NodePolicy, uint32_t MAX_DEPTH>
class BPTree {
public:
    struct NOOPFunctor {
        template <class T>
        __forceinline void operator()(T&) {}
    };
};

template <class Key, uint32_t PAGE_SIZE>
struct PageBasics {
    static const uint32_t FooterOffset = PAGE_SIZE - sizeof(uint32_t);
    static const uint32_t MaxInteriorKeys = ((PAGE_SIZE - 12U) / (sizeof(Key) + sizeof(uint64_t))) & ~1U;
    static const uint32_t HalfInteriorKeys = MaxInteriorKeys / 2;

    struct InteriorNode {
        Key KeyA[MaxInteriorKeys];
        uint64_t uiPageIndexA[MaxInteriorKeys + 1];
    };

    static __forceinline uint32_t GetInteriorCount(const InteriorNode* apNode) {
        return *reinterpret_cast<const uint32_t*>(reinterpret_cast<const char*>(apNode) + FooterOffset);
    }
    static __forceinline void SetInteriorCount(InteriorNode* apNode, uint32_t auiCount) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<char*>(apNode) + FooterOffset) = auiCount;
    }
    static __forceinline uint32_t GetLeafCount(const void* apPage) {
        return *reinterpret_cast<const uint32_t*>(static_cast<const char*>(apPage) + FooterOffset) & 0x7fffffffU;
    }
    static __forceinline void SetLeafCount(void* apPage, uint32_t auiCount) {
        *reinterpret_cast<uint32_t*>(static_cast<char*>(apPage) + FooterOffset) = auiCount | 0x80000000U;
    }

    static void MoveToNode(InteriorNode* __restrict apDest, uint32_t auiDestPos, InteriorNode* __restrict apSrc, uint32_t auiSourcePos, uint32_t auiCount);
    static void ShiftRight(InteriorNode* apNode, uint32_t auiStart, uint32_t auiEnd);
    static void ShiftLeft(InteriorNode* apNode, uint32_t auiStart, uint32_t auiEnd);
    static void MoveLeft(InteriorNode* apNode, uint32_t auiDest, uint32_t auiStart, uint32_t auiCount);
    static void MoveRight(InteriorNode* apNode, uint32_t auiStart, uint32_t auiDest, uint32_t auiCount);
    static bool TryInsertAt(InteriorNode* apNode, const Key& arKey, uint64_t auiPageIndex, uint32_t auiPos);
    static uint32_t QPosForKey(const InteriorNode* apNode, const Key& arKey);
    static void InsertSplit(InteriorNode* __restrict apDest, InteriorNode* __restrict apSrc, Key& arKeySplit, uint64_t auiPageIndex, uint32_t auiPos);
};

template <class Entry, class Key, uint32_t PAGE_SIZE>
struct PGFSEDL : PageBasics<Key, PAGE_SIZE> {
    static const uint32_t MaxLeafEntries = ((PAGE_SIZE - sizeof(uint32_t)) / sizeof(Entry)) & ~1U;
    static const uint32_t HalfEntries = MaxLeafEntries / 2;

    struct LeafNode {
        Entry EntryA[MaxLeafEntries];
    };

private:
    static inline void MoveToNode(LeafNode* __restrict apDest, uint32_t auiDestPos, LeafNode* __restrict apSrc, uint32_t auiSrcPos, uint32_t auiCount) {
        if (auiCount != 0) {
            Entry* pDest = apDest->EntryA + auiDestPos;
            Entry* pSrc = apSrc->EntryA + auiSrcPos;
            size_t bytes = uint32_t(auiCount * uint32_t(sizeof(Entry)));
            memcpy_s(pDest, bytes, pSrc, bytes);
        }
    }
    static __forceinline void ShiftRight(LeafNode* apNode, uint32_t auiStart, uint32_t auiEnd) {
        auiEnd -= auiStart;
        if (auiEnd != 0) {
            Entry* p = apNode->EntryA + auiStart;
            size_t bytes = uint32_t(auiEnd * uint32_t(sizeof(Entry)));
            memmove_s(p + 1, bytes, p, bytes);
        }
    }
    static __forceinline void ShiftLeft(LeafNode* apNode, uint32_t auiStart, uint32_t auiEnd) {
        auiEnd -= auiStart;
        if (auiEnd != 0) {
            Entry* p = apNode->EntryA + auiStart;
            size_t bytes = uint32_t(auiEnd * uint32_t(sizeof(Entry)));
            memmove_s(p, bytes, p + 1, bytes);
        }
    }

public:
    template <class Functor>
    static void ClearEach(LeafNode* apNode, Functor& arFunctor);
    static bool TryRemoveAt(LeafNode* __restrict apNode, Entry& arPrev, uint32_t auiPos, uint32_t& aruiUnderflow);
    static bool Search(const LeafNode* apNode, const Key& arKey, uint32_t& aruiPos);
};

} // namespace BSBTreeFile

namespace BSBTreeFile {
template <>
void PageBasics<BSResource::ID, 4096>::MoveToNode(InteriorNode* __restrict apDest, uint32_t auiDestPos, InteriorNode* __restrict apSrc, uint32_t auiSourcePos, uint32_t auiCount) {
    if (auiCount != 0) {
        uint32_t keyBytes = auiCount * uint32_t(sizeof(BSResource::ID));
        uint32_t idxBytes = auiCount * uint32_t(sizeof(uint64_t));
        memcpy_s(apDest->KeyA + auiDestPos, keyBytes, apSrc->KeyA + auiSourcePos, keyBytes);
        memcpy_s(&apDest->uiPageIndexA[1] + auiDestPos, idxBytes, &apSrc->uiPageIndexA[1] + auiSourcePos, idxBytes);
    }
}
}
}   // namespace ns_BSBTreeFile_PageBasics_BSResource_ID_4096_MoveToNode

// @f4 0x141b79620  bssystem/BSTBTreeFile.h:1619
uint64_t BSBTreeFile_MemoryPager_AllocatePage(uint64_t, uint64_t);

uint64_t BSBTreeFile_BPTree_NewPage_Archive2(uint64_t self, uint64_t arResult)
{
    uint64_t outputValue1;
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(self);
    outputValue1 = 0;
    const uint64_t callResult1 = BSBTreeFile_MemoryPager_AllocatePage(value1, reinterpret_cast<uintptr_t>(&outputValue1));
    const uint64_t value4 = outputValue1;
    *reinterpret_cast<uint64_t*>(arResult) = value4;
    return callResult1;
}

// @f4 0x141b79650  bssystem/BSTBTreeFile.h:1633
namespace ns_BSBTreeFile_BPTree_NewRoot_Archive2 {
struct BlockAllocator;

// One 4 KiB state block.
struct StateBlock
{
    NiPoint3 position;              // 0x000
    uint8_t pad00c[0x990 - 0x00c];
    void* handle;                   // 0x990
    void* context;                  // 0x998
    uint8_t pad9a0[0xffc - 0x9a0];
    uint32_t active;                // 0xffc
};

bool BSBTreeFile_MemoryPager_AllocatePage(BlockAllocator* allocator, StateBlock** block, void** handle);

// Stack of saved state blocks over the current one.
struct StateStack
{
    BlockAllocator* allocator;  // 0x00
    StateBlock* current;        // 0x08
    uint8_t pad10[0x0c];
    uint32_t depth;             // 0x1c

    void BSBTreeFile_BPTree_NewRoot_Archive2(const NiPoint3& position, void* context);
};

// Saves the current block into a newly allocated one and restarts the current block at position.
void StateStack::BSBTreeFile_BPTree_NewRoot_Archive2(const NiPoint3& arKey, void* auiRight)
{
    void* uinewPage = 0;
    StateBlock* saved = 0;
    if (BSBTreeFile_MemoryPager_AllocatePage(allocator, &saved, &uinewPage))
    {
        memcpy_s(saved, sizeof(StateBlock), current, sizeof(StateBlock));
        StateBlock* block = current;
        void* blockHandle = uinewPage;
        new (&block->position) NiPoint3(arKey);
        block->handle = blockHandle;
        block->context = auiRight;
        block->active = NVAPI_ACTIVE;
        ++depth;
    }
}
}   // namespace ns_BSBTreeFile_BPTree_NewRoot_Archive2

// @f4 0x141b796f0  bsresource/BSResourceArchive2.cpp:166
namespace ns_BSResource_Archive2_DataReader_StringLoader_NextString {
namespace BSResource {
enum ErrorCode {
    kErrorNone = 0
};

class Stream;

template <class T, class R>
class BSTSmartPointerIntrusiveRefCount;

template <class T, class R>
class BSTSmartPointer {
public:
    T* pPtr;
};

namespace Archive2 {
namespace DataReader {

class DataLoader {
public:
    char pad30[0x30];
    char CurrentString[260];
    uint32_t TotalStrings;
    uint32_t NextStringIndex;
    uint16_t CurrentStringLength;

    ErrorCode GetData_GetData(const BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount<BSResource::Stream, void> >& arspStream, void* pData, uint64_t uiSize);
};

class StringLoader : public DataLoader {
public:
    ErrorCode NextString(const BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount<BSResource::Stream, void> >& arspStream);
};

}
}
}

extern "C" BSResource::ErrorCode BSResource_Archive2_DataReader_DataLoader_GetData(void* self, const void* stream, void* data, uint64_t size);

// src: PC_PDB_2019 0x141b796f0
BSResource::ErrorCode BSResource::Archive2::DataReader::StringLoader::NextString(const BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount<BSResource::Stream, void> >& arspStream)
{
    BSResource::ErrorCode result = (BSResource::ErrorCode)0;
    uint16_t zero = 0;

    if (NextStringIndex < TotalStrings) {
        result = BSResource_Archive2_DataReader_DataLoader_GetData(this, &arspStream, &CurrentStringLength, 2);
        if (result == BSResource::kErrorNone) {
            result = BSResource_Archive2_DataReader_DataLoader_GetData(this, &arspStream, CurrentString, CurrentStringLength);
            if (result != BSResource::kErrorNone)
                CurrentStringLength = zero;
        } else {
            CurrentStringLength = zero;
        }
        ++NextStringIndex;
    } else {
        CurrentStringLength = zero;
    }

    CurrentString[CurrentStringLength] = (char)zero;
    return result;
}
}   // namespace ns_BSResource_Archive2_DataReader_StringLoader_NextString

// @f4 0x141b79780  bscore/bstevent.h:207
namespace ns_BSTEventSource_BSResource_ArchiveRegisteredEvent_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent;
class Unknown;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const UnknownEvent* event, Unknown* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink*> sinks;
    BSTArray<UnknownSink*> pendingRegisters;
    BSTArray<UnknownSink*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_BSResource_ArchiveRegisteredEvent_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_BSResource_ArchiveRegisteredEvent_Notify(const UnknownEvent* arEvent)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(arEvent, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace ns_BSTEventSource_BSResource_ArchiveRegisteredEvent_Notify

// @f4 0x141b79a80  bscore/bstevent.h:207
namespace ns_BSTEventSource_BSResource_Archive2_ClearRegistryEvent_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent;
class Unknown;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const UnknownEvent* event, Unknown* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink*> sinks;
    BSTArray<UnknownSink*> pendingRegisters;
    BSTArray<UnknownSink*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_BSResource_Archive2_ClearRegistryEvent_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_BSResource_Archive2_ClearRegistryEvent_Notify(const UnknownEvent* arEvent)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(arEvent, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace ns_BSTEventSource_BSResource_Archive2_ClearRegistryEvent_Notify

// @f4 0x141b79d80  bscore/bstevent.h:207
namespace ns_BSTEventSource_BSResource_Archive2_RegisteredEvent_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent;
class Unknown;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const UnknownEvent* event, Unknown* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink*> sinks;
    BSTArray<UnknownSink*> pendingRegisters;
    BSTArray<UnknownSink*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_BSResource_Archive2_RegisteredEvent_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_BSResource_Archive2_RegisteredEvent_Notify(const UnknownEvent* arEvent)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(arEvent, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace ns_BSTEventSource_BSResource_Archive2_RegisteredEvent_Notify

// @f4 0x141b7a3d0  bsresource/BSResourceArchive2.cpp:2038
namespace ns_BSResource_SDirectory2_ThreadCursor_ProcessEvent {


extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long slot);
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned int milliseconds);

void BSTArray_BSResource_SDirectory2_Cursor_BSTArrayHeapAllocator_Remove(void* array, unsigned int index, unsigned int count);
void BSResource_SDirectory2_Cursor_scalar_deleting_dtor(Cursor* cursor, int flags);

struct ThreadEvent {
    void* pThread;
    unsigned int eInstance;
};

struct CursorArray {
    Cursor** pBuffer;
    unsigned int capacity;
    unsigned int reserved0;
    unsigned int size;
    unsigned int reserved1;
};


struct ThreadCursor {
    virtual void* ProcessEvent(const ThreadEvent& arEvent, void* formal);

    char base[4];
    BSNonReentrantSpinLock Lock;
    CursorArray CursorA;
    unsigned int TlsSlot;
};

// src: PC_PDB_2019 0x141b7a3d0
void* ThreadCursor::ProcessEvent(const ThreadEvent& arEvent, void* )
{
    if (arEvent.eInstance == BSThreadEvent::BSTE_ON_SHUTDOWN)
    {

    unsigned long tlsSlot = TlsSlot;
    void* raw = TlsGetValue(tlsSlot);
    Cursor* cursor = (Cursor*)raw;
    if (cursor != nullptr)
    {

    BSNonReentrantSpinLock* pLock = &Lock;
    unsigned int spins = 0;
    while (_InterlockedCompareExchange((long*)&pLock->uiLock, 1, 0) != 0)
    {
        if (spins < 0x2710)
        {
            ++spins;
            Sleep(0);
        }
        else
            Sleep(1);
    }
    _mm_mfence();

    CursorArray& pArray = CursorA;
    unsigned int found = 0xFFFFFFFFu;
    for (unsigned int index = 0; index < pArray.size && found == 0xFFFFFFFFu; ++index)
    {
        if (pArray.pBuffer[index] == cursor)
            found = index;
    }
    if (found != 0xFFFFFFFFu)
        BSTArray_BSResource_SDirectory2_Cursor_BSTArrayHeapAllocator_Remove(&pArray, found, 1);
    if (pLock != nullptr)
    {
        _mm_mfence();
        _InterlockedExchange((long*)&pLock->uiLock, 0);
    }
    if (found != 0xFFFFFFFF)
        BSResource_SDirectory2_Cursor_scalar_deleting_dtor(cursor, 1);
    }
    }
    return nullptr;
}
}   // namespace ns_BSResource_SDirectory2_ThreadCursor_ProcessEvent

// @f4 0x141b7a6a0  bssystem/BSTBTreeFile.h:362
namespace ns_BSBTreeFile_PageBasics_BSResource_ID_4096_QPosForKey {
namespace BSResource
{
    struct FileID
    {
        uint32_t uiFile;
        uint32_t uiExt;
        uint64_t Key() const { return ((uint64_t)uiExt << 32) | uiFile; }
    };

    struct ID : FileID
    {
        uint32_t uiDir;
        bool operator==(const ID& r) const { return (uiDir == r.uiDir) & (Key() == r.Key()); }
        bool operator<(const ID& r) const { return ((Key() < r.Key()) & (uiDir == r.uiDir)) | (uiDir < r.uiDir); }
    };
}

namespace BSBTreeFile
{
    template <class Key, unsigned int PAGE_SIZE>
    struct PageBasics
    {
        struct InteriorNode
        {
            Key KeyA[204];
            uint64_t uiPageIndexA[205];
        };

        struct InteriorPage
        {
            InteriorNode Node;
            uint32_t uiPad;
            uint32_t uiCount;
        };

        static unsigned int QPosForKey(const InteriorNode* apNode, const Key& arKey);
    };

    template <class Key, unsigned int PAGE_SIZE>
    unsigned int PageBasics<Key, PAGE_SIZE>::QPosForKey(const InteriorNode* apNode, const Key& arKey)
    {
        const InteriorPage* pPage = (const InteriorPage*)apNode;
        unsigned int uiLow = 0;
        unsigned int uiHigh = pPage->uiCount;
        while (uiLow < uiHigh)
        {
            unsigned int uiMid = (uiLow + uiHigh) >> 1;
            const Key& rKey = apNode->KeyA[uiMid];
            if (arKey == rKey)
            {
                uiHigh = uiMid;
                break;
            }
            if (arKey < rKey)
                uiHigh = uiMid;
            else
                uiLow = uiMid + 1;
        }
        return uiHigh;
    }
}

// src: PC_PDB_2019 0x141b7a6a0
template unsigned int BSBTreeFile::PageBasics<BSResource::ID, 4096>::QPosForKey(const BSBTreeFile::PageBasics<BSResource::ID, 4096>::InteriorNode* apNode, const BSResource::ID& arKey);
}   // namespace ns_BSBTreeFile_PageBasics_BSResource_ID_4096_QPosForKey

// @f4 0x141b7ad40  bscore/bstevent.h:131
namespace ns_BSTEventSource_BSResource_ArchiveRegisteredEvent_RegisterSink {
struct PointerArray
{
	BSTArrayHeapAllocator allocator;
	BSTArrayBase base;

	__forceinline uint32_t Find(void* item) const
	{
		uint32_t index = 0xFFFFFFFF;
		for (uint32_t i = 0; i < base.size && index == 0xFFFFFFFF; ++i)
		{
			if (static_cast<void**>(allocator.data)[i] == item)
				index = i;
		}
		return index;
	}

	__forceinline void PushBack(void* item)
	{
		BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
		uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(void*));
		if (index != 0xFFFFFFFF)
			new (&static_cast<void**>(allocator.data)[index]) void*(item);
	}

	__forceinline void AddUnique(void* item)
	{
		if (Find(item) == 0xFFFFFFFF)
			PushBack(item);
	}

	__forceinline void RemoveAt(uint32_t index)
	{
		uint32_t size = base.size;
		uint32_t after = size - index - 1;
		uint32_t count = after < 1 ? after : 1;
		base.MoveItems(allocator.data, index, size - count, count, sizeof(void*));
		--base.size;
	}
};

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseCount);

struct RegistrationLists
{
	BSSpinLock lock;
	PointerArray inactive;
	PointerArray active;
	PointerArray pending;
	uint8_t useActive;
};

// Registers item in the active or inactive list (once) and drops it from the pending list.
void BSTEventSource_BSResource_ArchiveRegisteredEvent_RegisterSink(RegistrationLists* lists, void* pSink)
{
	if (!pSink)
		return;
	BSSpinLock_Lock(&lists->lock, 0);
	if (lists->useActive > 0)
		lists->active.AddUnique(pSink);
	else
		lists->inactive.AddUnique(pSink);
	uint32_t index = lists->pending.Find(pSink);
	if (index != 0xFFFFFFFF)
		lists->pending.RemoveAt(index);
	lists->lock.Unlock();
}
}   // namespace ns_BSTEventSource_BSResource_ArchiveRegisteredEvent_RegisterSink

// @f4 0x141b7aef0  bscore/bstevent.h:131
namespace ns_BSTEventSource_BSResource_Archive2_ClearRegistryEvent_RegisterSink {
struct PointerArray
{
	BSTArrayHeapAllocator allocator;
	BSTArrayBase base;

	__forceinline uint32_t Find(void* item) const
	{
		uint32_t index = 0xFFFFFFFF;
		for (uint32_t i = 0; i < base.size && index == 0xFFFFFFFF; ++i)
		{
			if (static_cast<void**>(allocator.data)[i] == item)
				index = i;
		}
		return index;
	}

	__forceinline void PushBack(void* item)
	{
		BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
		uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(void*));
		if (index != 0xFFFFFFFF)
			new (&static_cast<void**>(allocator.data)[index]) void*(item);
	}

	__forceinline void AddUnique(void* item)
	{
		if (Find(item) == 0xFFFFFFFF)
			PushBack(item);
	}

	__forceinline void RemoveAt(uint32_t index)
	{
		uint32_t size = base.size;
		uint32_t after = size - index - 1;
		uint32_t count = after < 1 ? after : 1;
		base.MoveItems(allocator.data, index, size - count, count, sizeof(void*));
		--base.size;
	}
};

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseCount);

struct RegistrationLists
{
	BSSpinLock lock;
	PointerArray inactive;
	PointerArray active;
	PointerArray pending;
	uint8_t useActive;
};

// Registers item in the active or inactive list (once) and drops it from the pending list.
void BSTEventSource_BSResource_Archive2_ClearRegistryEvent_RegisterSink(RegistrationLists* lists, void* pSink)
{
	if (!pSink)
		return;
	BSSpinLock_Lock(&lists->lock, 0);
	if (lists->useActive > 0)
		lists->active.AddUnique(pSink);
	else
		lists->inactive.AddUnique(pSink);
	uint32_t index = lists->pending.Find(pSink);
	if (index != 0xFFFFFFFF)
		lists->pending.RemoveAt(index);
	lists->lock.Unlock();
}
}   // namespace ns_BSTEventSource_BSResource_Archive2_ClearRegistryEvent_RegisterSink

// @f4 0x141b7b0a0  bscore/bstevent.h:131
namespace ns_BSTEventSource_BSResource_Archive2_RegisteredEvent_RegisterSink {
struct PointerArray
{
	BSTArrayHeapAllocator allocator;
	BSTArrayBase base;

	__forceinline uint32_t Find(void* item) const
	{
		uint32_t index = 0xFFFFFFFF;
		for (uint32_t i = 0; i < base.size && index == 0xFFFFFFFF; ++i)
		{
			if (static_cast<void**>(allocator.data)[i] == item)
				index = i;
		}
		return index;
	}

	__forceinline void PushBack(void* item)
	{
		BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
		uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(void*));
		if (index != 0xFFFFFFFF)
			new (&static_cast<void**>(allocator.data)[index]) void*(item);
	}

	__forceinline void AddUnique(void* item)
	{
		if (Find(item) == 0xFFFFFFFF)
			PushBack(item);
	}

	__forceinline void RemoveAt(uint32_t index)
	{
		uint32_t size = base.size;
		uint32_t after = size - index - 1;
		uint32_t count = after < 1 ? after : 1;
		base.MoveItems(allocator.data, index, size - count, count, sizeof(void*));
		--base.size;
	}
};

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseCount);

struct RegistrationLists
{
	BSSpinLock lock;
	PointerArray inactive;
	PointerArray active;
	PointerArray pending;
	uint8_t useActive;
};

// Registers item in the active or inactive list (once) and drops it from the pending list.
void BSTEventSource_BSResource_Archive2_RegisteredEvent_RegisterSink(RegistrationLists* lists, void* pSink)
{
	if (!pSink)
		return;
	BSSpinLock_Lock(&lists->lock, 0);
	if (lists->useActive > 0)
		lists->active.AddUnique(pSink);
	else
		lists->inactive.AddUnique(pSink);
	uint32_t index = lists->pending.Find(pSink);
	if (index != 0xFFFFFFFF)
		lists->pending.RemoveAt(index);
	lists->lock.Unlock();
}
}   // namespace ns_BSTEventSource_BSResource_Archive2_RegisteredEvent_RegisterSink

// @f4 0x141b7b250  bscore/bstevent.h:131
namespace ns_BSTEventSource_BSResource_Archive2_StreamOpenedEvent_RegisterSink {
extern "C" void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = (tailCount < removeCount) ? tailCount : removeCount;
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

    // BSTEventSource<T>::RegisterSink instantiation; exact owner unverified
    void RegisterSink(BSTEventSink* sink);
};

void BSTEventSource::RegisterSink(BSTEventSink* pSink) {
    if (!pSink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingRegisters.Find(pSink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingRegisters.Push(pSink);
        }
    } else {
        if (sinks.Find(pSink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            sinks.Push(pSink);
        }
    }

    uint32_t unregIdx = pendingUnregisters.Find(pSink);
    if (unregIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingUnregisters.RemoveFast(unregIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace ns_BSTEventSource_BSResource_Archive2_StreamOpenedEvent_RegisterSink

// @f4 0x141b7b400  bscore/BSTArray.inl:1040
namespace ns_BSTArray_BSResource_SDirectory2_Cursor_BSTArrayHeapAllocator_Remove {
void BSTArray_BSResource_SDirectory2_Cursor_BSTArrayHeapAllocator_Remove(void* storage, uint32_t aiIndex, uint32_t aiHowMany)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);

    if (aiHowMany == array->elements.size) {
        if (array->allocator.data)
            array->elements.size = 0;
    } else {
        array->elements.MoveItems(array->allocator.data, aiIndex, aiIndex + aiHowMany,
                                  array->elements.size - aiIndex - aiHowMany, 8);
        array->elements.size -= aiHowMany;
    }
}
}   // namespace ns_BSTArray_BSResource_SDirectory2_Cursor_BSTArrayHeapAllocator_Remove

// @f4 0x141b7b460  bscore/BSTArray.inl:1146
namespace ns_BSTArray_RemoveFast_ArchiveRegisteredEvent {
void BSTArray_RemoveFast_ArchiveRegisteredEvent(void* storage, uint32_t aiIndex, uint32_t aiHowMany)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - aiIndex - aiHowMany;
    const uint32_t moved = remaining < aiHowMany ? remaining : aiHowMany;
    array->elements.MoveItems(array->allocator.data, aiIndex, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= aiHowMany;
}
}   // namespace ns_BSTArray_RemoveFast_ArchiveRegisteredEvent

// @f4 0x141b7b4c0  bscore/BSTArray.inl:1146
namespace ns_BSTArray_RemoveFast_ClearRegistryEvent {
void BSTArray_RemoveFast_ClearRegistryEvent(void* storage, uint32_t aiIndex, uint32_t aiHowMany)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - aiIndex - aiHowMany;
    const uint32_t moved = remaining < aiHowMany ? remaining : aiHowMany;
    array->elements.MoveItems(array->allocator.data, aiIndex, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= aiHowMany;
}
}   // namespace ns_BSTArray_RemoveFast_ClearRegistryEvent

// @f4 0x141b7b520  bscore/BSTArray.inl:1146
namespace ns_BSTArray_RemoveFast_RegisteredEvent {
void BSTArray_RemoveFast_RegisteredEvent(void* storage, uint32_t aiIndex, uint32_t aiHowMany)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - aiIndex - aiHowMany;
    const uint32_t moved = remaining < aiHowMany ? remaining : aiHowMany;
    array->elements.MoveItems(array->allocator.data, aiIndex, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= aiHowMany;
}
}   // namespace ns_BSTArray_RemoveFast_RegisteredEvent

// @f4 0x141b7b580  bscore/BSTArray.inl:1146
namespace ns_BSTArray_RemoveFast_StreamOpenedEvent {
void BSTArray_RemoveFast_StreamOpenedEvent(void* storage, uint32_t aiIndex, uint32_t aiHowMany)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - aiIndex - aiHowMany;
    const uint32_t moved = remaining < aiHowMany ? remaining : aiHowMany;
    array->elements.MoveItems(array->allocator.data, aiIndex, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= aiHowMany;
}
}   // namespace ns_BSTArray_RemoveFast_StreamOpenedEvent

// @f4 0x141b7b5e0  bscore/BSTObjectArena.h:105
namespace ns_BSTObjectArena_RemoveHeadPage_Archive2 {
struct Block {
    uint64_t raw[0x500 / 8];
    Block* next;
};

struct BlockQueue {
    uint64_t unk00;
    Block* head;
    Block** tailPtr;
    Block* tail;
    Block* freeList;
    uint64_t unk28;
    Block* cur;

    void BSTObjectArenaScrapAlloc_Deallocate(Block* blk);
    void BSTObjectArena_RemoveHeadPage_Archive2(bool freeBlock);
};

// src: reasoned name (pop head block from queue and free or recycle)
void BlockQueue::BSTObjectArena_RemoveHeadPage_Archive2(bool abFreeMemory) {
    Block* blk = head;
    Block* next = blk->next;
    if (blk == tail) {
        tailPtr = &head;
        unk28 = 0;
        cur = 0;
        tail = 0;
    } else {
        cur = next;
    }
    if (abFreeMemory) {
        BSTObjectArenaScrapAlloc_Deallocate(blk);
        head = next;
        return;
    }
    blk->next = freeList;
    freeList = head;
    head = next;
}
}   // namespace ns_BSTObjectArena_RemoveHeadPage_Archive2

// @f4 0x141b7b660  bscore/BSTObjectArena.h:72
namespace ns_BSTObjectArena_Reserve_Archive2 {
extern "C" void* BSTObjectArenaScrapAlloc_Allocate(void*, uint32_t sz);
struct Block {
    char data[0x500];
    Block* next;
};
struct Queue {
    uint64_t u0;
    Block* head;
    Block** tailLink;
    Block* tail;
    Block* freeList;
    char* cur;
    char* first;
    uint32_t count;
};
void* BSTObjectArena_Reserve_Archive2(Queue* q) {
    Block* t = q->tail;
    if (!t || q->cur == (char*)t + 0x500) {
        Block* blk = q->freeList;
        if (blk) {
            q->freeList = blk->next;
        } else {
            blk = (Block*)BSTObjectArenaScrapAlloc_Allocate(q, 0x508);
        }
        if (blk) {
            blk->next = 0;
            *q->tailLink = blk;
            q->tailLink = &blk->next;
        }
        q->tail = blk;
        q->cur = (char*)blk;
        if (!q->first) {
            q->first = (char*)blk;
        }
    }
    void* slot = q->cur;
    q->count++;
    q->cur += 0x28;
    return slot;
}
}   // namespace ns_BSTObjectArena_Reserve_Archive2

// @f4 0x141b7b740  bscore/BSTSmallIndexScatterTable.h:164
namespace ns_BSTSmallIndexScatterTable_Resize_BSResource {
namespace BSResource {
struct FileID {
    unsigned uiFile;
    unsigned uiExt;
};

struct ID : FileID {
    unsigned uiDir;
};

namespace Archive2 {
class Index {
public:
    struct NameIDAccess;
};
}
}

template<class Container, class Access>
struct BSTSmallIndexScatterTableTraits {
    typedef Container ContainerType;
};

class BSTSmallIndexScatterTableUtil {
public:
    static unsigned* NewTable(unsigned capacity);
    static void DeleteTable(unsigned* table);
};

template<class Traits>
class BSTSmallIndexScatterTable {
    Traits traits;
    unsigned* table;
    unsigned capacity;
    unsigned mask;
    unsigned freeCount;
    unsigned freeIndex;

    void Resize(const typename Traits::ContainerType& arContainer);
};

typedef BSTSmallIndexScatterTableTraits<BSResource::ID*, BSResource::Archive2::Index::NameIDAccess> NameTraits;

// src: PC_PDB_2019 0x141b7b740
template<>
void BSTSmallIndexScatterTable<NameTraits>::Resize(BSResource::ID* const& arContainer)
{
    const unsigned oldCapacity = capacity;
    const unsigned doubled = oldCapacity * 2;
    const unsigned newCapacity = doubled > 2 ? doubled : 2;
    unsigned* oldTable = table;
    table = BSTSmallIndexScatterTableUtil::NewTable(newCapacity);
    capacity = freeCount = newCapacity;
    freeIndex = mask = newCapacity - 1;

    for (unsigned i = 0; i < oldCapacity; ++i) {
        const unsigned index = oldTable[i] >> 16;
        if (index == 0xffff)
            continue;

        const unsigned home = arContainer[index].uiFile & mask;
        if (table[home] == ~0u) {
            table[home] = (index << 16) | 0xffff;
            --freeCount;
            continue;
        }
        if (!freeCount)
            continue;
        do {
            freeIndex = (freeIndex - 1) & mask;
        } while (table[freeIndex] != ~0u);
        const unsigned vacant = freeIndex;
        const unsigned occupant = table[home];
        unsigned parent = arContainer[occupant >> 16].uiFile & mask;
        if (parent == home) {
            table[vacant] = (index << 16) | (occupant & 0xffff);
            table[home] = (table[home] & 0xffff0000) | vacant;
        } else {
            for (;;) {
                const unsigned next = table[parent] & 0xffff;
                if (next == home)
                    break;
                parent = next;
            }
            table[vacant] = occupant;
            table[parent] = (table[parent] & 0xffff0000) | vacant;
            table[home] = (index << 16) | 0xffff;
        }
        --freeCount;
    }
    BSTSmallIndexScatterTableUtil::DeleteTable(oldTable);
}
}   // namespace ns_BSTSmallIndexScatterTable_Resize_BSResource

// @f4 0x141b7b8d0  bssystem/BSTBTreeFile.h:1770
namespace ns_BSBTreeFile_PGFSEDL_Search_Archive2 {
struct ID {
    __forceinline uint64_t Id() const {
        return (static_cast<uint64_t>(high) << 32) | low;
    }

    uint32_t low;
    uint32_t high;
    uint32_t type;
};

__forceinline bool KeyGreater(const ID& left, const ID& right) {
    return (left.Id() > right.Id()) & (left.type == right.type) | (left.type > right.type);
}

__forceinline bool KeyEqual(const ID& left, const ID& right) {
    return (left.Id() == right.Id()) & (left.type == right.type);
}

struct KeyedEntry {
    ID key;
    uint8_t unk0c[0x1c];
};

struct KeyedTable {
    bool BSBTreeFile_PGFSEDL_Search_Archive2(const ID& key, uint32_t* index);

    KeyedEntry entries[0x66];
    uint8_t unkff0[0xc];
    uint32_t count;
};

// Binary-searches the table; stores the insertion index and returns whether key exists.
bool KeyedTable::BSBTreeFile_PGFSEDL_Search_Archive2(const ID& arKey, uint32_t* aruiPos) {
    uint32_t total = count & 0x7fffffff;
    uint32_t low = 0;
    uint32_t high = total;
    while (low < high) {
        uint32_t middle = (high + low) >> 1;
        if (!KeyGreater(arKey, entries[middle].key)) {
            high = middle;
        } else {
            low = middle + 1;
        }
    }
    *aruiPos = high;
    return high < total && KeyEqual(entries[high].key, arKey);
}
}   // namespace ns_BSBTreeFile_PGFSEDL_Search_Archive2

// @f4 0x141b7b9f0  bssystem/BSTBTreeFile.h:393
namespace ns_BSBTreeFile_PageBasics_BSResource_ID_4096_SetAt {
struct ID
{
    uint32_t unknown000;
    uint32_t unknown004;
    uint32_t unknown008;
};

struct Object
{
    ID unknown000[204];
    void* unknown990[1];
};

void BSBTreeFile_PageBasics_BSResource_ID_4096_SetAt(Object* apNode, const ID* arKey, void* auiPageIndex, uint32_t auiPos)
{
    ID* destination = &apNode->unknown000[auiPos];
    if (destination != nullptr)
    {
        destination->unknown000 = arKey->unknown000;
        destination->unknown004 = arKey->unknown004;
        destination->unknown008 = arKey->unknown008;
    }
    apNode->unknown990[auiPos + 1] = auiPageIndex;
}
}   // namespace ns_BSBTreeFile_PageBasics_BSResource_ID_4096_SetAt

// @f4 0x141b7ba90  bssystem/BSTBTreeFile.h:269
namespace ns_BSBTreeFile_PageBasics_BSResource_ID_4096_ShiftRight {
struct ID
{
    uint32_t id;
    uint32_t type;
    uint32_t flags;
};

struct InteriorNode
{
    ID KeyA[204];
    uint8_t pad0990[8];
    uint64_t uiPageIndexA[205];
};

extern "C" void* imp_memmove_s;

// src: PC_PDB_2019 0x141b7ba90
void BSBTreeFile_PageBasics_BSResource_ID_4096_ShiftRight(InteriorNode* apNode, unsigned int auiStart, unsigned int auiEnd)
{
    unsigned int count = auiEnd - auiStart;
    if (count)
    {
        unsigned int keyBytes = count * sizeof(ID);
        unsigned int indexBytes = count * sizeof(uint64_t);
        ((errno_t (*)(void*, size_t, const void*, size_t))imp_memmove_s)(apNode->KeyA + auiStart + 1, keyBytes, apNode->KeyA + auiStart, keyBytes);
        ((errno_t (*)(void*, size_t, const void*, size_t))imp_memmove_s)(apNode->uiPageIndexA + auiStart + 1, indexBytes, apNode->uiPageIndexA + auiStart, indexBytes);
    }
}
}   // namespace ns_BSBTreeFile_PageBasics_BSResource_ID_4096_ShiftRight

// @f4 0x141b7bb50  bssystem/BSTBTreeFile.h:1837
#pragma push_macro("memmove_s")
namespace ns_BSBTreeFile_PGFSEDL_TryInsertAt_Archive2 {
extern int (__cdecl *imp_memmove_s)(void*, size_t, const void*, size_t);
#define memmove_s imp_memmove_s

struct Entry
{
    char data[0x28];
};

Entry* BSResource_Archive2_Index_Entry_ctor_BSResourceArchive2(Entry* self, const Entry* source) throw();

struct SmallArray
{
    Entry items[0x66];
    uint32_t pad[3];
    uint32_t countAndFlag;      // 0xffc

    bool BSBTreeFile_PGFSEDL_TryInsertAt_Archive2(const Entry* element, uint32_t index);
};

bool SmallArray::BSBTreeFile_PGFSEDL_TryInsertAt_Archive2(const Entry* arEntry, uint32_t auiPos)
{
    uint32_t count = countAndFlag & 0x7fffffff;
    if (count < 0x66)
    {
        uint32_t move = count - auiPos;
        if (move != 0)
        {
            uint32_t bytes = move * sizeof(Entry);
            memmove_s(&items[(uint64_t)auiPos + 1], bytes, &items[auiPos], bytes);
        }
        Entry* slot = &items[auiPos];
        if (slot)
            BSResource_Archive2_Index_Entry_ctor_BSResourceArchive2(slot, arEntry);
        uint32_t newCount = count + 1;
        countAndFlag = newCount | 0x80000000;
        return true;
    }
    return false;
}
}   // namespace ns_BSBTreeFile_PGFSEDL_TryInsertAt_Archive2
#pragma pop_macro("memmove_s")

// @f4 0x141b7bbe0  bssystem/BSTBTreeFile.h:403
namespace ns_BSBTreeFile_PageBasics_BSResource_ID_4096_TryInsertAt {

struct PathBuffer {
    bool BSBTreeFile_PageBasics_BSResource_ID_4096_TryInsertAt(const PathPoint* point, void* data, uint32_t index);

    PathPoint points[0xcc];
    void* data[0xcd];
    uint32_t unkff8;
    uint32_t count;
};

void BSBTreeFile_PageBasics_BSResource_ID_4096_ShiftRight(PathBuffer* buffer, uint32_t index, uint32_t count);

// Inserts a point (and its data) at index when there is room.
bool PathBuffer::BSBTreeFile_PageBasics_BSResource_ID_4096_TryInsertAt(const PathPoint* arKey, void* auiPageIndex, uint32_t auiPos) {
    uint32_t current = count;
    bool hasRoom = current < 0xcc;
    if (hasRoom) {
        BSBTreeFile_PageBasics_BSResource_ID_4096_ShiftRight(this, auiPos, current);
        new (&points[auiPos]) PathPoint(*arKey);
        data[auiPos + 1] = auiPageIndex;
        count = current + 1;
    }
    return hasRoom;
}
}   // namespace ns_BSBTreeFile_PageBasics_BSResource_ID_4096_TryInsertAt

// @f4 0x141b7bc80  bssystem/BSTBTreeFile.h:470
namespace ns_BSBTreeFile_PageBasics_BSResource_ID_4096_TryOverflowLeft {
namespace BSResource
{
    // src: PC_PDB_2019 (BSResource::FileID, 8 bytes; field names reasoned: the file and extension name hashes)
    struct FileID
    {
        // Q14: member-wise copy (the game copies an ID as three 4-byte moves)
        FileID(const FileID& arID) : uiFile(arID.uiFile), uiExt(arID.uiExt) {}

        unsigned int uiFile;   // 00
        unsigned int uiExt;    // 04
    };

    // src: PC_PDB_2019 (BSResource::ID : FileID, 12 bytes, uiDir at 8)
    struct ID : public FileID
    {
        // Q14: member-wise copy (the game copies an ID as three 4-byte moves)
        ID(const ID& arID) : FileID(arID), uiDir(arID.uiDir) {}

        unsigned int uiDir;    // 08
    };
}

namespace BSBTreeFile
{
    template <class Key, unsigned int PageSize>
    struct PageBasics
    {
        // src: reasoned (204 keys and 205 page indices fill the PDB's 4088-byte InteriorNode of a 4096-byte page)
        enum
        {
            kMaxKeys = (PageSize - 2 * sizeof(unsigned __int64)) / (sizeof(Key) + sizeof(unsigned __int64))
        };

        // src: PC_PDB_2019 (BSBTreeFile::PageBasics<BSResource::ID,4096>::InteriorNode, 4088 bytes)
        struct InteriorNode
        {
            Key KeyA[kMaxKeys];                                // 000
            unsigned __int64 uiPageIndexA[kMaxKeys + 1];       // 990
        };

        // src: reasoned (the entry count is the last word of each page, after the node)
        static unsigned int& Count(InteriorNode* apNode)
        {
            return *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(apNode) + PageSize - sizeof(unsigned int));
        }

        // The keys are moved as raw memory.
        static void CopyKey(Key& arDest, const Key& arSource) { memcpy_s(&arDest, sizeof(Key), &arSource, sizeof(Key)); }

        static void MoveLeft(InteriorNode* apNode, unsigned int auiDest, unsigned int auiSource, unsigned int auiCount);
        static void MoveToNode(InteriorNode* __restrict apDest, unsigned int auiDest, InteriorNode* __restrict apSource,
                               unsigned int auiSource, unsigned int auiCount);
        static bool TryOverflowLeft(InteriorNode* __restrict apLeft, InteriorNode* __restrict apNode, const Key& arKey,
                                    unsigned __int64 auiPageIndex, unsigned int auiPos, InteriorNode* __restrict apParent,
                                    unsigned int auiParentPos);
    };

    // Moves keys from the full node apNode into its left sibling apLeft (through the separator in apParent) to make
    // room for arKey and its page index at auiPos. Fails when the left sibling is full too.
    // src: PC_PDB_2019 0x141b7bc80
    template <class Key, unsigned int PageSize>
    bool PageBasics<Key, PageSize>::TryOverflowLeft(InteriorNode* __restrict apLeft, InteriorNode* __restrict apNode,
                                                    const Key& arKey, unsigned __int64 auiPageIndex, unsigned int auiPos,
                                                    InteriorNode* __restrict apParent, unsigned int auiParentPos)
    {
        bool bRoom = Count(apLeft) < kMaxKeys;
        if (bRoom)
        {
            unsigned int uiLeftCount = Count(apLeft);
            unsigned int uiMid = (uiLeftCount + kMaxKeys) / 2;
            unsigned int uiShift = kMaxKeys - uiMid;
            unsigned int uiMoved = uiShift - 1;
            Key* pSeparator = (apParent->KeyA + auiParentPos) - 1;
            CopyKey(apLeft->KeyA[uiLeftCount], *pSeparator);
            unsigned int uiDest = uiLeftCount + 1;
            apLeft->uiPageIndexA[uiDest] = apNode->uiPageIndexA[0];
            if (uiMoved < auiPos)
            {
                MoveToNode(apLeft, uiDest, apNode, 0, uiMoved);
                CopyKey(*pSeparator, apNode->KeyA[uiMoved]);
                apNode->uiPageIndexA[0] = apNode->uiPageIndexA[uiMoved + 1];
                // Q14: the new key's slot is written as auiPos - uiShift at each use (a named local gives other registers)
                MoveLeft(apNode, 0, uiShift, auiPos - uiShift);
                new (apNode->KeyA + (auiPos - uiShift)) Key(arKey);
                apNode->uiPageIndexA[auiPos - uiShift + 1] = auiPageIndex;
                MoveLeft(apNode, auiPos - uiShift + 1, auiPos, kMaxKeys - auiPos);
                Count(apNode) = uiMid + 1;
                Count(apLeft) = uiLeftCount + uiShift;
            }
            else if (uiMoved == auiPos)
            {
                new (pSeparator) Key(arKey);
                apNode->uiPageIndexA[0] = auiPageIndex;
                MoveToNode(apLeft, uiDest, apNode, 0, uiMoved);
                MoveLeft(apNode, 0, uiMoved, kMaxKeys - uiMoved);
                Count(apNode) = uiMid + 1;
                Count(apLeft) = uiLeftCount + uiShift;
            }
            else
            {
                CopyKey(*pSeparator, apNode->KeyA[uiMoved]);
                apNode->uiPageIndexA[0] = apNode->uiPageIndexA[uiMoved + 1];
                MoveToNode(apLeft, uiDest, apNode, 0, auiPos);
                uiDest += auiPos;
                new (apLeft->KeyA + uiDest) Key(arKey);
                apLeft->uiPageIndexA[uiDest + 1] = auiPageIndex;
                MoveToNode(apLeft, uiDest + 1, apNode, auiPos, uiMoved - auiPos);
                MoveLeft(apNode, 0, uiShift, uiMid);
                Count(apNode) = uiMid;
                Count(apLeft) = uiLeftCount + uiShift + 1;
            }
        }
        return bRoom;
    }

    template bool PageBasics<BSResource::ID, 4096>::TryOverflowLeft(InteriorNode* __restrict, InteriorNode* __restrict,
                                                                    const BSResource::ID&, unsigned __int64, unsigned int,
                                                                    InteriorNode* __restrict, unsigned int);
}
}   // namespace ns_BSBTreeFile_PageBasics_BSResource_ID_4096_TryOverflowLeft

// @f4 0x141b7bf60  bssystem/BSTBTreeFile.h:551
namespace ns_BSBTreeFile_PageBasics_BSResource_ID_4096_TryOverflowRight {
struct ID {
  unsigned file;
  unsigned extension;
  unsigned directory;
  ID(const ID &key)
      : file(key.file), extension(key.extension), directory(key.directory) {}
  void copyFrom(const ID &source) {
    memcpy_s(this, sizeof(*this), &source, sizeof(source));
  }
};

struct ArchiveTreePage {
  ID keys[204];
  ArchiveTreePage *children[205];
  unsigned char reserved[4];
  unsigned count;
};
typedef ArchiveTreePage TreePage;

extern void BSBTreeFile_PageBasics_BSResource_ID_4096_MoveToNode(TreePage *, unsigned dest, const TreePage *,
                          unsigned first, unsigned count);
extern void BSBTreeFile_PageBasics_BSResource_ID_4096_MoveRight(TreePage *, unsigned first, unsigned dest,
                          unsigned count);
extern void BSBTreeFile_PageBasics_BSResource_ID_4096_ShiftRight(TreePage *, unsigned first, unsigned last);


bool BSBTreeFile_PageBasics_BSResource_ID_4096_TryOverflowRight(TreePage * __restrict apRight, TreePage *apNode, const ID &arKey,
                   TreePage *auiPageIndex, unsigned auiPos, TreePage *apParent,
                   unsigned auiParentPos) {
  const unsigned capacity = 204;
  unsigned oldCount = apRight->count;
  bool room = oldCount < capacity;
  if (room) {
    unsigned middle = (oldCount + capacity) / 2;
    unsigned transfer = capacity - middle;
    unsigned retained = middle + 1;
    BSBTreeFile_PageBasics_BSResource_ID_4096_MoveRight(apRight, 0, transfer, oldCount);
    apRight->children[transfer] = apRight->children[0];
    (apRight->keys + transfer)[-1].copyFrom(apParent->keys[auiParentPos]);
    if (auiPos < retained) {
      BSBTreeFile_PageBasics_BSResource_ID_4096_MoveToNode(apRight, 0, apNode, retained, transfer - 1);
      apRight->children[0] = apNode->children[retained];
      (apParent->keys + auiParentPos)->copyFrom(apNode->keys[middle]);
      BSBTreeFile_PageBasics_BSResource_ID_4096_ShiftRight(apNode, auiPos, middle);
      new (apNode->keys + auiPos) ID(arKey);
      apNode->children[auiPos + 1] = auiPageIndex;
    } else if (retained == auiPos) {
      new (apParent->keys + auiParentPos) ID(arKey);
      BSBTreeFile_PageBasics_BSResource_ID_4096_MoveToNode(apRight, 0, apNode, retained, transfer - 1);
      apRight->children[0] = auiPageIndex;
    } else {
      unsigned slot = auiPos - retained - 1;
      (apParent->keys + auiParentPos)->copyFrom(apNode->keys[retained]);
      apRight->children[0] = apNode->children[retained + 1];
      BSBTreeFile_PageBasics_BSResource_ID_4096_MoveToNode(apRight, 0, apNode, retained + 1, slot);
      new (apRight->keys + slot) ID(arKey);
      apRight->children[slot + 1] = auiPageIndex;
      BSBTreeFile_PageBasics_BSResource_ID_4096_MoveToNode(apRight, slot + 1, apNode, auiPos, capacity - auiPos);
    }
    apNode->count = retained;
    apRight->count = oldCount + transfer;
  }
  return room;
}
}   // namespace ns_BSBTreeFile_PageBasics_BSResource_ID_4096_TryOverflowRight

// @f4 0x141b7c1f0  bssystem/BSTBTreeFile.h:1823
namespace ns_BSBTreeFile_PGFSEDL_TryReplaceAt_Archive2 {
extern "C" void BSResource_Archive2_Index_Entry_operator_assign(void* dst, void* src);

extern "C" bool BSBTreeFile_PGFSEDL_TryReplaceAt_Archive2(void* apNode, void* arEntry, uint32_t auiPos, void* arPrevious)
{
    uint64_t offset = static_cast<uint64_t>(auiPos) * 0x28;
    void* dst = static_cast<uint8_t*>(apNode) + offset;
    BSResource_Archive2_Index_Entry_operator_assign(arPrevious, dst);
    BSResource_Archive2_Index_Entry_operator_assign(dst, arEntry);
    return true;
}
}   // namespace ns_BSBTreeFile_PGFSEDL_TryReplaceAt_Archive2

// @f4 0x141b7c250  bscore/bstevent.h:166
namespace ns_BSTEventSource_BSResource_ArchiveRegisteredEvent_UnregisterSink {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

void BSTArray_RemoveFast_ArchiveRegisteredEvent(SinkArray* list, uint32_t index, uint32_t count);

// Removes a sink (or queues the removal while an event is being sent) and drops it from the pending additions.
void BSTEventSource_BSResource_ArchiveRegisteredEvent_UnregisterSink(EventSinkLists* source, void* pSink)
{
    if (!pSink)
        return;
    BSSpinLock_Lock(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingUnregisters;
        if (source->pendingUnregisters.Find(pSink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = pSink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        uint32_t found = list->Find(pSink);
        if (found != 0xFFFFFFFF)
            BSTArray_RemoveFast_ArchiveRegisteredEvent(list, found, 1);
    }
    uint32_t index = source->pendingRegisters.Find(pSink);
    if (index != 0xFFFFFFFF)
        source->pendingRegisters.RemoveAt(index);
    source->lock.Unlock();
}
}   // namespace ns_BSTEventSource_BSResource_ArchiveRegisteredEvent_UnregisterSink

// @f4 0x141b7c3f0  bscore/bstevent.h:166
namespace ns_BSTEventSource_BSResource_Archive2_ClearRegistryEvent_UnregisterSink {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

void BSTArray_RemoveFast_ClearRegistryEvent(SinkArray* list, uint32_t index, uint32_t count);

// Removes a sink (or queues the removal while an event is being sent) and drops it from the pending additions.
void BSTEventSource_BSResource_Archive2_ClearRegistryEvent_UnregisterSink(EventSinkLists* source, void* pSink)
{
    if (!pSink)
        return;
    BSSpinLock_Lock(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingUnregisters;
        if (source->pendingUnregisters.Find(pSink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = pSink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        uint32_t found = list->Find(pSink);
        if (found != 0xFFFFFFFF)
            BSTArray_RemoveFast_ClearRegistryEvent(list, found, 1);
    }
    uint32_t index = source->pendingRegisters.Find(pSink);
    if (index != 0xFFFFFFFF)
        source->pendingRegisters.RemoveAt(index);
    source->lock.Unlock();
}
}   // namespace ns_BSTEventSource_BSResource_Archive2_ClearRegistryEvent_UnregisterSink

// @f4 0x141b7c590  bscore/bstevent.h:166
namespace ns_BSTEventSource_BSResource_Archive2_RegisteredEvent_UnregisterSink {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

void BSTArray_RemoveFast_RegisteredEvent(SinkArray* list, uint32_t index, uint32_t count);

// Removes a sink (or queues the removal while an event is being sent) and drops it from the pending additions.
void BSTEventSource_BSResource_Archive2_RegisteredEvent_UnregisterSink(EventSinkLists* source, void* pSink)
{
    if (!pSink)
        return;
    BSSpinLock_Lock(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingUnregisters;
        if (source->pendingUnregisters.Find(pSink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = pSink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        uint32_t found = list->Find(pSink);
        if (found != 0xFFFFFFFF)
            BSTArray_RemoveFast_RegisteredEvent(list, found, 1);
    }
    uint32_t index = source->pendingRegisters.Find(pSink);
    if (index != 0xFFFFFFFF)
        source->pendingRegisters.RemoveAt(index);
    source->lock.Unlock();
}
}   // namespace ns_BSTEventSource_BSResource_Archive2_RegisteredEvent_UnregisterSink

// @f4 0x141b7c730  bscore/bstevent.h:166
namespace ns_BSTEventSource_BSResource_Archive2_StreamOpenedEvent_UnregisterSink {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

void BSTArray_RemoveFast_StreamOpenedEvent(SinkArray* list, uint32_t index, uint32_t count);

// Removes a sink (or queues the removal while an event is being sent) and drops it from the pending additions.
void BSTEventSource_BSResource_Archive2_StreamOpenedEvent_UnregisterSink(EventSinkLists* source, void* pSink)
{
    if (!pSink)
        return;
    BSSpinLock_Lock(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingUnregisters;
        if (source->pendingUnregisters.Find(pSink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = pSink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        uint32_t found = list->Find(pSink);
        if (found != 0xFFFFFFFF)
            BSTArray_RemoveFast_StreamOpenedEvent(list, found, 1);
    }
    uint32_t index = source->pendingRegisters.Find(pSink);
    if (index != 0xFFFFFFFF)
        source->pendingRegisters.RemoveAt(index);
    source->lock.Unlock();
}
}   // namespace ns_BSTEventSource_BSResource_Archive2_StreamOpenedEvent_UnregisterSink

// @f4 0x141b7c8d0  bsresource/BSResourceArchive2.cpp:1355
namespace ns_BSResource_Archive2_ReaderStream_StandardContext_UpdateInput {
// src: PC_PDB_2019 0x141b7c8d0
// BSResource::ErrorCode BSResource::Archive2::ReaderStream::StandardContext::UpdateInput(
//     const BSTSmartPointer<BSResource::Stream>& arspSource, unsigned __int64 aStartOffset, unsigned int& arPos,
//     unsigned int aMultiplexedFlag)  (BSResource/BSResourceArchive2.cpp)
// Refills the inflate input of an archive reader: when zlib has used up its input, either starts the next tagged read
// into the other buffer and hands zlib the buffer that finished (multiplexed), or reads the next block directly.




namespace BSResource {

    // src: PC_PDB_2019 (enum), values from the modding community
    enum ErrorCode {
        kNone = 0,
        kUnsupported = 8
    };

    // src: modding community (BSResource::StreamBase / Stream virtual table)
    class Stream {
    public:
        enum {
            kWritable = 1
        };

        virtual ~Stream();                                                                     // 00
        virtual ErrorCode DoOpen() = 0;                                                        // 01
        virtual void DoClose() = 0;                                                            // 02
        virtual unsigned __int64 DoGetKey() const;                                             // 03
        virtual ErrorCode DoGetInfo(void* arInfo);                                             // 04
        virtual void DoClone(void* arspOut) const = 0;                                         // 05
        virtual ErrorCode DoRead(void* apBuffer, unsigned __int64 aBytes, unsigned __int64& arRead) const = 0;  // 06
        virtual ErrorCode DoReadAt(void* apBuffer, unsigned __int64 aBytes, unsigned __int64 aPos,
                                   unsigned __int64& arRead) const;                            // 07
        virtual ErrorCode DoWrite(const void* apBuffer, unsigned __int64 aBytes,
                                  unsigned __int64& arWritten) const = 0;                      // 08
        virtual ErrorCode DoSeek(__int64 aOffset, int aMode, unsigned __int64& arPos) const = 0;  // 09
        virtual ErrorCode DoSetEndOfStream();                                                  // 0A
        virtual bool DoGetName(BSFixedString& arName) const;                                   // 0B
        virtual ErrorCode DoStartTaggedPrioritizedRead(void* apBuffer, unsigned __int64 aBytes, unsigned __int64 aPos,
                                                       unsigned int aPriority, volatile unsigned int* apCompletionTag,
                                                       unsigned int& arCompletionTagWaitValue,
                                                       BSEventFlag* apEventFlag) const;        // 0C
        virtual ErrorCode DoWaitTags(volatile unsigned int* apCompletionTag, unsigned int aCompletionTagWaitValue,
                                     BSEventFlag* apEventFlag) const;                          // 0D

        ErrorCode ReadAt(void* apBuffer, unsigned __int64 aBytes, unsigned __int64 aPos, unsigned __int64& arRead) const
        {
            if (uiFlags & kWritable)
                return kUnsupported;
            return DoReadAt(apBuffer, aBytes, aPos, arRead);
        }

        ErrorCode StartTaggedPrioritizedRead(void* apBuffer, unsigned __int64 aBytes, unsigned __int64 aPos,
                                             unsigned int aPriority, volatile unsigned int* apCompletionTag,
                                             unsigned int& arCompletionTagWaitValue, BSEventFlag* apEventFlag) const
        {
            if (uiFlags & kWritable)
                return kUnsupported;
            return DoStartTaggedPrioritizedRead(apBuffer, aBytes, aPos, aPriority, apCompletionTag,
                                                arCompletionTagWaitValue, apEventFlag);
        }

        ErrorCode WaitTags(volatile unsigned int* apCompletionTag, unsigned int aCompletionTagWaitValue,
                           BSEventFlag* apEventFlag) const
        {
            return DoWaitTags(apCompletionTag, aCompletionTagWaitValue, apEventFlag);
        }

        unsigned int uiTotalSize;   // 08
        unsigned int uiFlags;       // 0C
    };

}

struct BSTSmartPointerIntrusiveRefCount;

// src: PC_PDB_2019
template <class T, class RefCountPolicy>
class BSTSmartPointer {
public:
    T* operator->() const { return pPtr; }

    T* pPtr;   // 00
};

namespace BSResource {
    namespace Archive2 {
        class ReaderStream {
        public:
            // src: PC_PDB_2019 (layout)
            struct StandardContext {
                ErrorCode UpdateInput(const BSTSmartPointer<Stream, BSTSmartPointerIntrusiveRefCount>& arspSource,
                                      unsigned __int64 aStartOffset, unsigned int& arPos,
                                      unsigned int aMultiplexedFlag);

                z_stream_s ZStream;                // 00
                void* pInputBufferA[2];            // 58
                char* pOutputBuffer;               // 68
                char* pCurrentOut;                 // 70
                BSEventFlag* pEventFlag;           // 78
                unsigned int Tags[2];              // 80
                unsigned int TagVals[2];           // 88
                const unsigned int InputSize;      // 90
                const unsigned int OutputSize;     // 94
                unsigned int OutputAvail;          // 98
                unsigned int RemainIn;             // 9c
                unsigned int RemainFetch;          // a0
                unsigned int WhichFetch;           // a4
                unsigned int WhichWait;            // a8
                unsigned int OffsetInDecompressed; // ac
            };
        };
    }
}

namespace BSResource {
namespace Archive2 {

ErrorCode ReaderStream::StandardContext::UpdateInput(
    const BSTSmartPointer<Stream, BSTSmartPointerIntrusiveRefCount>& arspSource, unsigned __int64 aStartOffset,
    unsigned int& arPos, unsigned int aMultiplexedFlag)
{
    ErrorCode eResult = kNone;
    if (ZStream.avail_in == 0) {
        if (aMultiplexedFlag) {
            if (RemainFetch) {
                unsigned int uiFetch = RemainFetch < InputSize ? RemainFetch : InputSize;
                WhichFetch ^= 1;
                TagVals[WhichFetch] = 0;
                Tags[WhichFetch] = 0;
                eResult = arspSource->StartTaggedPrioritizedRead(pInputBufferA[WhichFetch], uiFetch, aStartOffset + arPos,
                                                                 0, &Tags[WhichFetch], TagVals[WhichFetch], pEventFlag);
                RemainFetch -= uiFetch;
                arPos += uiFetch;
            }
            if (RemainIn) {
                eResult = arspSource->WaitTags(&Tags[WhichWait], TagVals[WhichWait], pEventFlag);
                TagVals[WhichWait] = 0;
                Tags[WhichWait] = 0;
                unsigned int uiRemain = RemainIn;
                unsigned int uiIn = uiRemain < InputSize ? uiRemain : InputSize;
                RemainIn = uiRemain - uiIn;
                ZStream.avail_in = uiIn;
                ZStream.next_in = (unsigned char*)pInputBufferA[WhichWait];
                WhichWait ^= 1;
            }
        } else if (RemainFetch) {
            unsigned int uiFetch = RemainFetch < InputSize ? RemainFetch : InputSize;
            unsigned __int64 fetched = 0;
            eResult = arspSource->ReadAt(pInputBufferA[0], uiFetch, aStartOffset + arPos, fetched);
            if (eResult == kNone) {
                ZStream.avail_in = uiFetch;
                ZStream.next_in = (unsigned char*)pInputBufferA[0];
                RemainFetch -= uiFetch;
                arPos += uiFetch;
            }
        }
    }
    return eResult;
}

}
}
}   // namespace ns_BSResource_Archive2_ReaderStream_StandardContext_UpdateInput

// @f4 0x141b7cb40  bscore/BSTObjectArena.h:555
namespace ns_BSTObjectArena_begin_BSResource {
// src: REASONED constructs the iterator state, following a next chunk at the end of the current one.
uint64_t* BuildChunkIteratorAtBoundary500(const uintptr_t* fields, uint64_t* result) {
    const uintptr_t end = fields[6];
    uintptr_t current = fields[5];
    uint64_t empty[2];
    uint64_t occupied[2];
    const uint64_t* selected;
    if (end == current) {
        const uintptr_t chunk = fields[3];
        if (chunk && current >= chunk + 0x500) {
            const uintptr_t next = *reinterpret_cast<const uintptr_t*>(chunk + 0x500);
            current = next ? next : current;
        }
        empty[0] = current;
        empty[1] = 0;
        selected = empty;
    } else {
        occupied[1] = fields[1];
        occupied[0] = occupied[1] ? end : 0;
        selected = occupied;
    }
    result[0] = selected[0];
    result[1] = selected[1];
    return result;
}
}   // namespace ns_BSTObjectArena_begin_BSResource

// @f4 0x141b7ccb0  bscore/newoverloads.h:169
namespace ns_simpleFree {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void simpleFree(void*, void* apPtr)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apPtr, false);
}
}   // namespace ns_simpleFree

// @f4 0x141b7ccf0  bscore/newoverloads.h:159
namespace ns_simpleMalloc {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_Allocate(void*, uint32_t, int, int);
void MemoryManager_UpdateInitState(void*, void*);

void simpleMalloc(void*, uint32_t auiNumItems, uint32_t auiSize)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Allocate(MemoryManager_Instance_cbuffer, auiNumItems * auiSize, 0, 0);
}
}   // namespace ns_simpleMalloc
