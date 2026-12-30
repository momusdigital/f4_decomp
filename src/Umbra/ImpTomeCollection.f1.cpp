// Functions of Umbra/ImpTomeCollection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stddef.h>
#include <stdint.h>
namespace Umbra { class OutOfMemoryException {}; }

// @f4 0x1428f64d0
namespace ns_Umbra_ImpTomeCollection_deserialize {
namespace Umbra {
class Allocator {
public:
    virtual ~Allocator() {}
    virtual void *allocate(size_t, const char *) = 0;
    virtual void deallocate(void *) = 0;
};
class InputStream {
public:
    virtual ~InputStream();
    virtual unsigned read(void *, unsigned) = 0;
};
using ::Umbra::OutOfMemoryException;
class ImpTome;
class TomeCollection {
public:
    enum ErrorCode {
        Success = 0,
        OutOfMemory = 1,
        CorruptTome = 4,
        StreamError = 6,
        OlderVersion = 7,
        NewerVersion = 8,
        InvalidFile = 9,
        BadEndian = 11,
        InvalidTomes = 12
    };
};
struct CollectionData;
extern void Umbra_RuntimeTomeGenerator_Result_clear(CollectionData *, bool);
extern int Umbra_Tome_getStatus(const ImpTome *);
struct CollectionData {
    Allocator *allocator;
    void *data;
    unsigned indexOffset, objectOffset;
    int tomeCount;
};
class ImpTomeCollection : public Allocator {
public:
    Allocator *m_allocator;
    struct {
        void *owner;
        void *id;
        void *buffer;
        void *reserved;
    } m_context;
    bool ownsData;
    CollectionData collection;
    TomeCollection::ErrorCode deserialize(InputStream &, const ImpTome **, int, Allocator *);
    void clear() {
        Umbra_RuntimeTomeGenerator_Result_clear(&collection, ownsData);
        ownsData = false;
    }
    __forceinline void discard() {
        clear();
        unsigned char *p = static_cast<unsigned char *>(collection.data);
        if (p) {
            // The word before the aligned data holds the distance to the allocation.
            void *raw = p - reinterpret_cast<unsigned *>(p)[-1];
            deallocate(raw);
        }
    }
    void *allocAligned(unsigned size) {
        const size_t alignment = 16;
        size_t fullSize = size + alignment + sizeof(unsigned);
        void *p = allocate(fullSize, 0);
        if (!p)
            return 0;
        uintptr_t aligned = (reinterpret_cast<uintptr_t>(p) + sizeof(unsigned) + alignment - 1) & ~(alignment - 1);
        reinterpret_cast<unsigned *>(aligned)[-1] = static_cast<unsigned>(aligned - reinterpret_cast<uintptr_t>(p));
        return reinterpret_cast<void *>(aligned);
    }
};
struct CollectionHeader {
    union {
        unsigned version;
        struct {
            unsigned short revision, tag;
        };
    };
    unsigned checksum, size;
    enum Offset { Data, Index, Object };
    unsigned offsets[3];
    int tomeCount;
    unsigned reserved;
    CollectionHeader() {
        offsets[0] = 0;
        offsets[1] = 0;
        offsets[2] = 0;
    }
};
struct StreamPatcher {
    unsigned state;
};
extern void Umbra_PatchReader_ctor(StreamPatcher *);
extern bool Umbra_PatchReader_init_unsigned_char_void(StreamPatcher *, InputStream *, void *, const ImpTome *const *, int);
extern const void *const Umbra_UserCallbackAllocator_vftable[];
class __declspec(novtable) UserAllocator : public Allocator {
public:
    Allocator *m_user;
    UserAllocator(Allocator *user) {
        *reinterpret_cast<const void *const **>(this) = Umbra_UserCallbackAllocator_vftable;
        m_user = user;
    }
    void *allocate(size_t size, const char *info);
    void deallocate(void *ptr);
};
} // namespace Umbra
// src: Inferred from the stream header, tome checks and collection patching.
Umbra::TomeCollection::ErrorCode Umbra::ImpTomeCollection::deserialize(InputStream &stream, const ImpTome **tomes,
                                                                       int numTomes, Allocator *allocator) {
    clear();
    UserAllocator adapter(allocator);
    try {
        CollectionHeader header;

        if (stream.read(&header, sizeof(CollectionHeader)) != sizeof(CollectionHeader))
            return TomeCollection::StreamError;
        const unsigned &magic = header.version;
        if ((magic >> 16) != 0xe700) {
            unsigned swap = (((magic << 16) | (magic & 0xff00)) << 8) | (((magic >> 16) | (magic & 0xff0000)) >> 8);
            if ((swap >> 16) == 0xe700)
                return TomeCollection::BadEndian;
            return TomeCollection::InvalidFile;
        }
        unsigned version = header.revision;
        if (version < 1)
            return TomeCollection::OlderVersion;
        if (version > 1)
            return TomeCollection::NewerVersion;
        if ((header.tomeCount != 0 || numTomes != 1) && header.tomeCount != numTomes)
            return TomeCollection::InvalidTomes;
        for (int i = 0; i < numTomes; ++i) {
            if (!tomes[i])
                return TomeCollection::InvalidTomes;
            int status = Umbra_Tome_getStatus(tomes[i]);
            if (status == 2)
                return TomeCollection::CorruptTome;
            if (status != 0)
                return TomeCollection::InvalidTomes;
        }
        if (!header.tomeCount) {
            collection.data = const_cast<ImpTome *>(tomes[0]);
            ownsData = false;
            return TomeCollection::Success;
        }
        ownsData = true;
        collection.allocator = this;
        collection.data = allocAligned(header.size);
        collection.tomeCount = header.tomeCount;
        collection.objectOffset = header.offsets[CollectionHeader::Object];
        collection.indexOffset = header.offsets[CollectionHeader::Index];
        if (!collection.data) {
            clear();
            return TomeCollection::OutOfMemory;
        }
        for (unsigned offset = sizeof(CollectionHeader); offset < header.offsets[CollectionHeader::Data];
             offset += 4) {
            unsigned ignored;
            stream.read(&ignored, sizeof(ignored));
        }
        if (!stream.read(collection.data, header.size)) {
            discard();
            return TomeCollection::StreamError;
        }
        StreamPatcher patcher;
        Umbra_PatchReader_ctor(&patcher);
        if (!Umbra_PatchReader_init_unsigned_char_void(&patcher, &stream, collection.data, tomes, numTomes)) {
            discard();
            return TomeCollection::StreamError;
        }
        return TomeCollection::Success;
    } catch (OutOfMemoryException) {
        return TomeCollection::OutOfMemory;
    }
}
}   // namespace ns_Umbra_ImpTomeCollection_deserialize

// @f4 0x1428f68a0
namespace ns_Umbra_ImpTomeCollection_serialize {
namespace Umbra
{
class OutputStream
{
public:
    virtual ~OutputStream();
    virtual unsigned int write(const void* data, unsigned int size);
};

class PatchWriter;
}

void Umbra_PatchWriter_dtor(Umbra::PatchWriter* self);
void Umbra_PatchWriter_init(Umbra::PatchWriter* self, Umbra::OutputStream& stream, unsigned char* data);
bool Umbra_PatchWriter_patch(Umbra::PatchWriter* self, const void* target, int index, const void* obj, const void* ptr);
bool Umbra_PatchWriter_finish(Umbra::PatchWriter* self);

namespace Umbra
{
class PatchWriter
{
public:
    PatchWriter();
    ~PatchWriter() { Umbra_PatchWriter_dtor(this); }
    static uint64_t computeSize(int count);
    bool patch(const void* target, const void* ptr);

    uint64_t f0;
    uint64_t f8;
    uint64_t f10;
};
}

struct PatchHeader
{
    uint32_t magic;
    uint32_t totalSize;
    uint32_t dataSize;
    uint32_t headerSize;
    uint32_t offset1;
    uint32_t offset2;
    uint32_t count;
    uint32_t reserved;
};

struct DataBlock
{
    uint64_t unk00;
    uint32_t size;
    uint32_t unk0c;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint32_t unk28;
    uint32_t flags;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint32_t ptrOffset;
};

struct Entry32
{
    void* ptr;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

struct SubObj
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint32_t unk28;
    uint8_t flags;
};

struct TargetObj
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint8_t hasPatches;
    uint8_t unk31;
    uint16_t unk32;
    uint32_t unk34;
    uint64_t unk38;
    DataBlock* block;
    uint32_t offset1;
    uint32_t offset2;
    int count;

    inline Entry32* getEntry(int idx) const
    {
        uint32_t baseOffset = offset2;
        uint32_t elemOffset = static_cast<uint32_t>(idx * 32);
        return reinterpret_cast<Entry32*>(reinterpret_cast<uint8_t*>(block) + (baseOffset + elemOffset));
    }
};

int Umbra_ImpTomeCollection_serialize(TargetObj* obj, Umbra::OutputStream* stream)
{
    DataBlock* block = obj->block;
    if (!block)
        return 10;

    PatchHeader header;
    header.headerSize = 0;
    header.offset1 = 0;
    header.offset2 = 0;
    header.magic = 0xe7000001;
    header.dataSize = block->size;

    if (!obj->hasPatches)
    {
        header.totalSize = sizeof(PatchHeader);
        header.headerSize = 0;
        header.offset1 = 0;
        header.offset2 = 0;
        header.count = 0;
        if (stream->write(&header, sizeof(PatchHeader)) != sizeof(PatchHeader))
            return 6;
        return 0;
    }

    header.totalSize = header.dataSize + sizeof(PatchHeader) + static_cast<uint32_t>(Umbra::PatchWriter::computeSize(obj->count + (block->flags >> 5)));
    header.headerSize = sizeof(PatchHeader);
    header.count = obj->count;
    header.offset2 = obj->offset2;
    header.offset1 = obj->offset1;

    if (stream->write(&header, sizeof(PatchHeader)) != sizeof(PatchHeader))
        return 6;
    if (stream->write(block, header.dataSize) != header.dataSize)
        return 6;

    Umbra::PatchWriter writer;
    Umbra_PatchWriter_init(&writer, *stream, reinterpret_cast<unsigned char*>(block));

    for (int i = 0; i < obj->count; ++i)
    {
        Entry32* entry = obj->getEntry(i);
        void* entryVal = entry->ptr;
        if (!Umbra_PatchWriter_patch(&writer, entryVal, i, entryVal, entry))
            return 6;
    }

    void** ptrTable = (block->ptrOffset == 0) ? 0 : reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(block) + block->ptrOffset);

    for (int i = 0; i < static_cast<int>(block->flags >> 5); ++i)
    {
        SubObj* sub = reinterpret_cast<SubObj*>(ptrTable[i]);
        int* idxPtr = (obj->offset1 == 0) ? 0 : reinterpret_cast<int*>(reinterpret_cast<uint8_t*>(obj->block) + (obj->offset1 + i * 32));
        if (sub)
        {
            if (sub->flags & 2)
            {
                if (!writer.patch(sub, &ptrTable[i]))
                    return 6;
            }
            else if (*idxPtr != -1)
            {
                int idx = *idxPtr;
                void* target = obj->getEntry(idx)->ptr;
                if (!Umbra_PatchWriter_patch(&writer, target, idx, sub, &ptrTable[i]))
                    return 6;
            }
        }
    }

    if (!Umbra_PatchWriter_finish(&writer))
        return 6;
    return 0;
}
}   // namespace ns_Umbra_ImpTomeCollection_serialize
