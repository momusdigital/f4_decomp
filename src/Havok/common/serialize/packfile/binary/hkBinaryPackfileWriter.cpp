// Functions of Havok/common/serialize/packfile/binary/hkBinaryPackfileWriter in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>
#include <cstdint>
#include <new>
#include <stdint.h>
#include <windows.h>
#include "shared/ByteBuffer.h"
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/HashSlot.h"
#include "shared/ThreadData.h"
#include "shared/hkObj.h"
#include "shared/hkStringMapOperations.h"
#include "types/hkClass.h"
#include "types/hkPackfileSectionHeader.h"
#include "types/hkPlatformObjectWriter.h"

// @f4 0x1417dfdc0  Havok/common/serialize/packfile/binary/hkBinaryPackfileWriter.cpp:128
namespace ns_hkBinaryPackfileWriter_ctor {
struct hkBinaryPackfileWriter;

struct hkBinaryPackfileWriter
{
    void* m0; // +0x0
};

extern unsigned char hkBinaryPackfileWriter_vftable[];
extern unsigned char hkClassMemberClass_2[];
extern unsigned char hkClassEnumItemClass[];
extern unsigned char hkClassEnumClass[];
extern unsigned char hkClassClass[];
extern void* hkPackfileWriter_SECTION_TAG_TYPES;
extern void* hkBinaryPackfileWriter_SECTION_TAG_CLASSNAMES;
void hkPackfileWriter_ctor(void*);
void hkPackfileWriter_addSection(void*, void*);
void hkPackfileWriter_setSectionForClass(void*, void*, void*);

void* hkBinaryPackfileWriter_ctor(hkBinaryPackfileWriter* apArg1)
{
    hkPackfileWriter_ctor(apArg1);
    apArg1->m0 = hkBinaryPackfileWriter_vftable;
    hkPackfileWriter_addSection(apArg1, hkBinaryPackfileWriter_SECTION_TAG_CLASSNAMES);
    hkPackfileWriter_setSectionForClass(apArg1, hkClassClass, hkPackfileWriter_SECTION_TAG_TYPES);
    hkPackfileWriter_setSectionForClass(apArg1, hkClassMemberClass_2, hkPackfileWriter_SECTION_TAG_TYPES);
    hkPackfileWriter_setSectionForClass(apArg1, hkClassEnumClass, hkPackfileWriter_SECTION_TAG_TYPES);
    hkPackfileWriter_setSectionForClass(apArg1, hkClassEnumItemClass, hkPackfileWriter_SECTION_TAG_TYPES);
    return apArg1;
}
}   // namespace ns_hkBinaryPackfileWriter_ctor

// @f4 0x1417dfe50  Havok/common/serialize/packfile/binary/hkBinaryPackfileWriter.cpp:138
namespace ns_hkBinaryPackfileWriter_dtor {
struct hkBinaryPackfileWriter;

struct hkBinaryPackfileWriter
{
    void* m0; // +0x0
};

extern unsigned char hkBinaryPackfileWriter_vftable[];
void hkPackfileWriter_dtor(hkBinaryPackfileWriter*);

void hkBinaryPackfileWriter_dtor(hkBinaryPackfileWriter* apArg1)
{
    apArg1->m0 = hkBinaryPackfileWriter_vftable;
    hkPackfileWriter_dtor(apArg1);
}
}   // namespace ns_hkBinaryPackfileWriter_dtor

// @f4 0x1417e0040  Havok/common/serialize/packfile/binary/hkBinaryPackfileWriter.cpp:184
namespace ns_hkBinaryPackfileWriter_writeClassName {

template <typename Ops, typename Alloc>
class hkCachedHashMap
{
public:
    void insert(uint64_t key, uint64_t value);
    char m_storage[0x18];
};

template <typename V, typename Alloc>
class hkStringMap : public hkCachedHashMap<hkStringMapOperations, Alloc>
{
};

namespace hkString
{
    int strLen(const char* s);
}



class hkBinaryPackfileWriter
{
public:
    struct SaveContext
    {
        char m_options[8];
        char m_sectionHeaders[0x10];
        char m_locations[0x10];
        hkStreamWriter* m_stream;                                           // 0x28
        char m_writer[0x50 - 0x30];
        hkStringMap<int, hkContainerHeapAllocator> m_usedClassNames;        // 0x50
        char m_relocsBySect[0x78 - 0x68];
        bool m_endianSwapRequired;                                          // 0x78
    };

    void writeClassName(SaveContext& context, const hkClass& k, int absoluteDataStart);
};

// src: PC_PDB_2019 0x1417e0040
void hkBinaryPackfileWriter::writeClassName(SaveContext& context, const hkClass& k, int absoluteDataStart)
{
    unsigned int sig = k.getSignature(0);
    if (context.m_endianSwapRequired)
    {
        union { unsigned int u; unsigned char s[4]; } u;
        u.u = sig;
        unsigned char t = u.s[0];
        u.s[0] = u.s[3];
        u.s[3] = t;
        t = u.s[1];
        u.s[1] = u.s[2];
        u.s[2] = t;
        sig = u.u;
    }
    struct { unsigned int sig; unsigned char tag; } buf;
    buf.tag = 9;
    buf.sig = sig;
    context.m_stream->write(&buf, 5);

    const char* name = k.getName();
    int offset = context.m_stream->tell() - absoluteDataStart;
    context.m_usedClassNames.insert((uint64_t)name, (uint64_t)offset);
    context.m_stream->write(name, hkString::strLen(name) + 1);
}
}   // namespace ns_hkBinaryPackfileWriter_writeClassName

// @f4 0x1417e1020  Havok/common/serialize/packfile/binary/hkBinaryPackfileWriter.cpp:113
// 0x1417e1020

extern char hkContainerHeapAllocator_s_alloc[];

extern "C" int padUp(hkStreamWriter* self, int alignment, uint8_t fillChar) {
    int written = 0;
    int pos = self->tell();

    hkMemoryAllocator& alloc = *reinterpret_cast<hkMemoryAllocator*>(hkContainerHeapAllocator_s_alloc);
    hkInplaceArray<char, 32> buf;
    buf._setSize(alloc, alignment, fillChar);

    int rem = pos & (alignment - 1);
    if (rem != 0) {
        written = alignment - rem;
        self->write(buf.begin(), written);
    }

    buf._clearAndDeallocate(alloc);
    return written;
}

// @f4 0x1417e1130  Havok/common/serialize/packfile/binary/hkBinaryPackfileWriter.cpp:154
namespace ns_saveFileHeader {
class hkStreamWriter;
// src: PC_PDB_2019 0x1417e1130

extern uint8_t hkPackfileHeaderClass;

struct hkStructureLayout
{
    uint8_t m_rules_m_bytesInPointer;
    uint8_t m_rules_m_littleEndian;
    uint8_t m_rules_m_reusePaddingOptimization;
    uint8_t m_rules_m_emptyBaseClassOptimization;
};

struct Options
{
    uint32_t m_userTag;
    hkStructureLayout m_layout;
    uint64_t unk08;
    void* m_contentsVersion;
    void* m_truePredicates_m_data;
    uint32_t m_truePredicates_m_size;
};

struct Descriptor
{
    uint32_t magic00;
    uint32_t magic04;
    uint32_t value08;
    uint32_t count0c;
    uint8_t data10[4];
    uint32_t arg14;
    uint8_t gap18[0x10];
    uint8_t bits28[0x10];
    uint32_t zero38;
    uint16_t unk3c;
    uint16_t unk3e;
};

struct Interval
{
    uint64_t unk00;
    uint32_t unk08;
    uint32_t unk0c;
};

struct RangeSet
{
    Interval entries[4];
    uint64_t tail;
};

struct hkOArchive
{
    uint8_t unk00[0x20];
};

struct hkPlatformObjectWriter
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void getClassType() = 0;
    virtual void deleteThisReferencedObject() = 0;
    virtual void process(uint32_t* result, void* target, Descriptor* descriptor,
                         uint8_t* global, RangeSet* ranges) = 0;
};

void hkString_memSet(void* destination, int32_t value, uint32_t count);
void hkString_memCpy(void* destination, const void* source, uint32_t count);
void hkString_strNcpy(void* destination, const void* source, uint32_t count);
void hkPackfileWriter_getCurrentVersion(void* destination, uint32_t count);
void hkOArchive_ctor_hkStreamWriter(hkOArchive* output, void* target, bool flag);
void hkOArchive_writeArray16u(hkOArchive* output, void* data, uint32_t count);
void padUp(void* target, uint32_t count, uint32_t flags);
void hkOArchive_dtor(hkOArchive* output);
void hkRelocationInfo_dtor(RangeSet* ranges);

void saveFileHeader(hkPlatformObjectWriter& writer, hkStreamWriter* stream, Options* options, int numSections)
{
    Descriptor header;
    hkString_memSet(&header, -1, 0x40);

    header.magic00 = 0x57e0e057;
    header.magic04 = 0x10c0c010;
    header.bits28[0] = 0;
    header.zero38 = 0;
    header.value08 = options->m_userTag;
    header.count0c = 0xb;
    hkString_memCpy(header.data10, &options->m_layout, 4);
    header.arg14 = numSections;
    header.unk3c = 0x15;
    uint16_t raw = static_cast<uint16_t>(options->m_truePredicates_m_size);
    header.unk3e = static_cast<uint16_t>((raw + raw + 15) & 0xfff0);

    if (!options->m_contentsVersion)
        hkPackfileWriter_getCurrentVersion(header.bits28, 0x10);
    else
        hkString_strNcpy(header.bits28, options->m_contentsVersion, 0x10);

    RangeSet fixups = {
        { { 0, 0, 0x80000000 }, { 0, 0, 0x80000000 }, { 0, 0, 0x80000000 }, { 0, 0, 0x80000000 } },
        0
    };
    uint32_t result;

    writer.process(&result, stream, &header, &hkPackfileHeaderClass, &fixups);

    if (options->m_truePredicates_m_size != 0)
    {
        hkOArchive out;
        hkOArchive_ctor_hkStreamWriter(&out, stream, options->m_layout.m_rules_m_littleEndian != 1);
        hkOArchive_writeArray16u(&out, options->m_truePredicates_m_data, options->m_truePredicates_m_size);
        padUp(stream, 0x10, 0);
        hkOArchive_dtor(&out);
    }

    hkRelocationInfo_dtor(&fixups);
}
}   // namespace ns_saveFileHeader

// @f4 0x1417e1310  Havok/common/base/container/array/hkArrayUtil.inl:15
extern void hkString_memSet(uint64_t, uint64_t, uint64_t);

void hkArrayUtil_construct_hkPackfileSectionHeader(int64_t t,uint32_t n)
{
  uint64_t value1;

  if (0 < (int)n) {
    value1 = (uint64_t)n;
    do {
      if (t != 0) {
        hkString_memSet((uint64_t)(t), (uint64_t)(0), (uint64_t)(8));
      }
      t = t + 0x40;
      value1 = value1 - 1;
    } while (value1 != 0);
  }
  return;
}

// @f4 0x1417e13f0  Havok/common/base/container/array/hkArrayUtil.inl:66
namespace ns_hkArrayUtil_destruct_hkRelocationInfo {


template <class Value, class Allocator>
class hkStorageStringMap;

class hkRelocationInfo
{
public:
    ~hkRelocationInfo();

private:
    struct Local;
    struct Global;
    struct Finish;
    struct Import;

    hkArray<Local, hkContainerHeapAllocator> m_local;
    hkArray<Global, hkContainerHeapAllocator> m_global;
    hkArray<Finish, hkContainerHeapAllocator> m_finish;
    hkArray<Import, hkContainerHeapAllocator> m_imports;
    hkStorageStringMap<int, hkContainerHeapAllocator>* m_pool;
};

namespace hkTrait
{
template <bool Value>
struct TraitBool
{
};
}

class hkArrayUtil
{
public:
    template <class Element>
    static void destruct(Element* elements, int count, hkTrait::TraitBool<false>);
};

// src: PC_PDB_2019 0x1417e13f0
template <>
void hkArrayUtil::destruct<hkRelocationInfo>(
    hkRelocationInfo* elements, int count, hkTrait::TraitBool<false>)
{
    for (int index = count - 1; index >= 0; --index)
        elements[index].~hkRelocationInfo();
}
}   // namespace ns_hkArrayUtil_destruct_hkRelocationInfo

// @f4 0x1417e1430  Havok/common/serialize/packfile/binary/hkBinaryPackfileWriter.cpp:83
namespace ns_getArraySizeInBytes_hkPackfileSectionHeader {




namespace
{
    // Number of bytes the array's elements occupy.
    // src: PC_PDB_2019 0x1417e1430
    template <typename T>
    int getArraySizeInBytes(hkArray<T, hkContainerHeapAllocator> const& a)
    {
        return a.getSize() * sizeof(T);
    }
}

// Instantiation of getArraySizeInBytes for section headers (the anonymous-namespace name is not addressable).
int getArraySizeInBytes_hkPackfileSectionHeader(hkArray<hkPackfileSectionHeader, hkContainerHeapAllocator> const& a)
{
    return getArraySizeInBytes(a);
}
}   // namespace ns_getArraySizeInBytes_hkPackfileSectionHeader

// @f4 0x1417e1440  Havok/common/base/memory/util/hkMemUtil.inl:15
// src: PC_PDB_2019 0x1417e1440

extern "C" void hkMemUtil_memCpyOneAligned_32_8(void* dst, const void* src)
{
    char* d = (char*)dst;
    const char* s = (const char*)src;
    for (int n = 32; n > 0; n -= 8)
    {
        *(unsigned long long*)d = *(const unsigned long long*)s;
        d += 8;
        s += 8;
    }
}

// @f4 0x1417e1470  Havok/common/base/container/array/hkarray.h:308
namespace ns_hkArray_WriteLocation_hkContainerHeapAllocator_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    unsigned int mc; // +0xc
};


Object* hkArray_WriteLocation_hkContainerHeapAllocator_ctor(Object* apArg1)
{
    apArg1->mc = 0x80000000;
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    return apArg1;
}
}   // namespace ns_hkArray_WriteLocation_hkContainerHeapAllocator_ctor

// @f4 0x1417e1490  Havok/common/base/container/array/hkarray.h:308
namespace ns_hkArray_hkPackfileSectionHeader_hkContainerHeapAllocator_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    unsigned int mc; // +0xc
};


Object* hkArray_hkPackfileSectionHeader_hkContainerHeapAllocator_ctor(Object* apArg1)
{
    apArg1->mc = 0x80000000;
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    return apArg1;
}
}   // namespace ns_hkArray_hkPackfileSectionHeader_hkContainerHeapAllocator_ctor

// @f4 0x1417e14b0  Havok/common/base/container/array/hkarray.h:308
namespace ns_hkArray_hkRelocationInfo_hkContainerHeapAllocator_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    unsigned int mc; // +0xc
};


Object* hkArray_hkRelocationInfo_hkContainerHeapAllocator_ctor(Object* apArg1)
{
    apArg1->mc = 0x80000000;
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    return apArg1;
}
}   // namespace ns_hkArray_hkRelocationInfo_hkContainerHeapAllocator_ctor

// @f4 0x1417e14d0  Havok/common/base/container/array/hkarray.inl:114
namespace ns_hkArrayBase_WriteLocation_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    unsigned int mc; // +0xc
};


Object* hkArrayBase_WriteLocation_ctor(Object* apArg1)
{
    apArg1->mc = 0x80000000;
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    return apArg1;
}
}   // namespace ns_hkArrayBase_WriteLocation_ctor

// @f4 0x1417e14f0  Havok/common/base/container/array/hkarray.inl:114
namespace ns_hkArrayBase_hkPackfileSectionHeader_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    unsigned int mc; // +0xc
};


Object* hkArrayBase_hkPackfileSectionHeader_ctor(Object* apArg1)
{
    apArg1->mc = 0x80000000;
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    return apArg1;
}
}   // namespace ns_hkArrayBase_hkPackfileSectionHeader_ctor

// @f4 0x1417e1510  Havok/common/base/container/array/hkarray.inl:114
namespace ns_hkArrayBase_hkRelocationInfo_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    unsigned int mc; // +0xc
};


Object* hkArrayBase_hkRelocationInfo_ctor(Object* apArg1)
{
    apArg1->mc = 0x80000000;
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    return apArg1;
}
}   // namespace ns_hkArrayBase_hkRelocationInfo_ctor

// @f4 0x1417e1530  Havok/common/base/container/array/hkarray.inl:612
namespace ns_hkInplaceArray_char_32_hkContainerHeapAllocator_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    unsigned int mc; // +0xc
    unsigned char m10; // +0x10
};


Object* hkInplaceArray_char_32_hkContainerHeapAllocator_ctor(Object* apArg1, int size)
{
    apArg1->m8 = size;
    apArg1->mc = 0x80000020;
    apArg1->m0 = &apArg1->m10;
    return apArg1;
}
}   // namespace ns_hkInplaceArray_char_32_hkContainerHeapAllocator_ctor

// @f4 0x1417e1550  Havok/common/serialize/serialize/hkRelocationInfo.h:42
namespace ns_hkRelocationInfo_Local_ctor {
struct Local;

struct Local
{
    int m0; // +0x0
    int m4; // +0x4
};


Local* hkRelocationInfo_Local_ctor(Local* apArg1, int f, int t)
{
    apArg1->m0 = f;
    apArg1->m4 = t;
    return apArg1;
}
}   // namespace ns_hkRelocationInfo_Local_ctor

// @f4 0x1417e15f0  Havok/common/serialize/packfile/binary/hkPackfileSectionHeader.h:34
namespace ns_hkPackfileSectionHeader_ctor {
void hkString_memSet(void* dst, int value, unsigned int count);

struct hkPackfileSectionHeader // src: PC_PDB_2019 0x1417e15f0
{
    char m_sectionTag[19];
    char m_nullByte;
    int m_absoluteDataStart;
    int m_localFixupsOffset;
    int m_globalFixupsOffset;
    int m_virtualFixupsOffset;
    int m_exportsOffset;
    int m_importsOffset;
    int m_endOffset;
    int m_pad[4];

    hkPackfileSectionHeader(); // src: PC_PDB_2019 0x1417e15f0
};

hkPackfileSectionHeader::hkPackfileSectionHeader()
{
    hkString_memSet(this, 0, 8);
}
}   // namespace ns_hkPackfileSectionHeader_ctor

// @f4 0x1417e1610  Havok/common/base/system/io/writer/substream/hkSubStreamWriter.h:25
struct StreamWriter {
    void* vtable;
    uint32_t status;
    uint32_t unk0c;
    void* stream;
    uint32_t result;
    uint32_t unk1c;
};

extern void* hkSubStreamWriter_vftable;

StreamWriter* hkSubStreamWriter_ctor(StreamWriter* writer, void* stream)
{
    writer->status = 0xffff0001;
    writer->stream = stream;
    writer->vtable = &hkSubStreamWriter_vftable;
    void** vtable = *(void***)stream;
    writer->result = ((uint32_t(__fastcall*)(void*))vtable[9])(stream);
    return writer;
}

// @f4 0x1417e1650  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_WriteLocation_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x1417e1650)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void blockFree() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f;
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_WriteLocation_hkContainerHeapAllocator_dtor

// @f4 0x1417e16b0  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hkRelocationInfo_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x1417e16b0

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;


class hkRelocationInfo
{
public:
    ~hkRelocationInfo();

private:
    void* m_a[2];
    void* m_b[2];
    void* m_c[2];
    void* m_d[2];
    void* m_map;
};

template <typename T>
inline void destructElements(T* p, int n)
{
    for (int i = n - 1; i >= 0; --i)
        p[i].~T();
}

template <typename T, typename Allocator>
class hkArray
{
public:
    ~hkArray();

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <typename T, typename Allocator>
hkArray<T, Allocator>::~hkArray()
{
    destructElements(m_data, m_size);

    m_size = 0;
    if (m_capacityAndFlags >= 0)
    {
        hkMemoryAllocator& allocator = hkContainerHeapAllocator_s_alloc;
        allocator.bufFree(m_data, (m_capacityAndFlags & 0x3fffffff) * sizeof(T));
    }
    m_data = 0;
    m_capacityAndFlags = 0x80000000;
}

template class hkArray<hkRelocationInfo, hkContainerHeapAllocator>;
}   // namespace ns_hkArray_hkRelocationInfo_hkContainerHeapAllocator_dtor

// @f4 0x1417e1750  Havok/common/base/container/array/hkarray.h:389
namespace ns_hkInplaceArray_char_32_hkContainerHeapAllocator_dtor {
// addr: 0x1416dd8e0
// src: reasoned from disassembly

class hkMemoryAllocator {
public:
    virtual void unk00();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void bufFree(void* block, uint32_t bytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

void hkInplaceArray_char_32_hkContainerHeapAllocator_dtor(ByteBuffer* buffer)
{
    int32_t count = buffer->count;
    buffer->field08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff);
        hkMemoryAllocator* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->bufFree(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkInplaceArray_char_32_hkContainerHeapAllocator_dtor

// @f4 0x1417e17b0
namespace ns_hkBinaryPackfileWriter_SaveContext_dtor {
// src: PC_PDB_2019 0x1417e17b0

struct hkPackfileWriterOptions {
    int m_flags;
};


struct WriteLocation {
    unsigned char m_data[8];
};

struct hkRelocationInfo {
    ~hkRelocationInfo() throw();
    unsigned char m_data[72];
};



template <class OPS, class ALLOC>
struct hkCachedHashMap {
    ~hkCachedHashMap() throw();
    unsigned char m_data[24];
};


struct AllocatorVtbl {
    void* m_reserved[4];
    void (*m_deallocate)(void* allocator, void* block, uint32_t size);
};

struct AllocatorObject {
    AllocatorVtbl* m_vtable;
};

extern AllocatorObject hkContainerHeapAllocator_s_alloc;

template <class T>
struct Array {
    __forceinline ~Array() throw() {
        T* data = m_data;
        for (int i = m_count - 1; i >= 0; --i) {
            data[i].~T();
        }
        int capacity = m_capacity;
        m_count = 0;
        if (capacity >= 0) {
            AllocatorObject* allocator = &hkContainerHeapAllocator_s_alloc;
            allocator->m_vtable->m_deallocate(allocator, m_data,
                                             static_cast<uint32_t>(capacity & 0x3fffffff) *
                                                 static_cast<uint32_t>(sizeof(T)));
        }
        m_data = 0;
        m_capacity = 0x80000000;
    }
    T* m_data;
    int m_count;
    int m_capacity;
};

namespace hkBinaryPackfileWriter {

struct SaveContext {
    ~SaveContext() throw();
    const hkPackfileWriterOptions& m_options;
    Array<hkPackfileSectionHeader> m_sectionHeaders;
    Array<WriteLocation> m_locations;
    void* m_stream;
    hkPlatformObjectWriter m_writer;
    hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator> m_usedClassNames;
    Array<hkRelocationInfo> m_relocsBySect;
    int m_endianSwapRequired;
};

hkBinaryPackfileWriter::SaveContext::~SaveContext() throw() {}

}  // namespace hkBinaryPackfileWriter
}   // namespace ns_hkBinaryPackfileWriter_SaveContext_dtor

// @f4 0x1417e18d0  Havok/common/serialize/packfile/binary/hkBinaryPackfileWriter.h:22
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkBinaryPackfileWriter_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x1417e1920  Havok/common/serialize/serialize/hkRelocationInfo.h:19
namespace ns_hkRelocationInfo_operator_delete {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkRelocationInfo_operator_delete(int64_t p)
{
  int64_t value1;

  if (p != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(p), (uint64_t)(0x48));
  }
  return;
}
}   // namespace ns_hkRelocationInfo_operator_delete

// @f4 0x1417e1960  Havok/common/base/system/io/writer/substream/hkSubStreamWriter.h:21
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkSubStreamWriter_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x1417e1a10
namespace ns_hkBinaryPackfileWriter_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkBinaryPackfileWriter_dtor(void* self);

struct hkMemoryAllocator {
    virtual void v0();
    virtual void blockAlloc();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    hkMemoryAllocator* alloc58;
};

hkObj* target(hkObj* self, uint32_t flags) {
    hkBinaryPackfileWriter_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x140 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkBinaryPackfileWriter_scalar_deleting_dtor

// @f4 0x1417e1a70
namespace ns_hkRelocationInfo_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkRelocationInfo_dtor(void* self);

struct hkMemoryAllocator {
    virtual void v0();
    virtual void blockAlloc();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    hkMemoryAllocator* alloc58;
};

void* target(void* self, uint32_t flags) {
    hkRelocationInfo_dtor(self);
    if ((flags & 1) && self) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, 0x48);
    }
    return self;
}
}   // namespace ns_hkRelocationInfo_scalar_deleting_dtor

// @f4 0x1417e1ac0
namespace ns_hkSubStreamWriter_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* hkBaseObject_vftable;

struct hkMemoryAllocator {
    virtual void v0();
    virtual void blockAlloc();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    hkMemoryAllocator* alloc58;
};

hkObj* target(hkObj* self, uint32_t flags) {
    self->vtbl = &hkBaseObject_vftable;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x20 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkSubStreamWriter_scalar_deleting_dtor

// @f4 0x1417e1b30  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_WriteLocation_clearAndDeallocate {
// Havok's memory allocator interface.
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);

    template <typename T>
    void _bufFree(void* p, int numElem)
    {
        bufFree(p, numElem * int(sizeof(T)));
    }
};

namespace
{
    // 8 bytes (the array frees capacity * 8); fields unknown.
    struct WriteLocation
    {
        void* unk00;
    };
}

template <typename T>
class hkArrayBase {
public:
    enum {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = (int)0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    void clear() { m_size = 0; }

    void _clearAndDeallocate(hkMemoryAllocator& alloc);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// Empties the array and frees its buffer unless the buffer is not the array's to free.  src: function signature from the pack (0x1417e1b30)
template <typename T>
void hkArrayBase<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        alloc._bufFree<T>(m_data, getCapacity());
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}

template void hkArrayBase<WriteLocation>::_clearAndDeallocate(hkMemoryAllocator& alloc);
}   // namespace ns_hkArrayBase_WriteLocation_clearAndDeallocate

// @f4 0x1417e1b90  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkRelocationInfo_clearAndDeallocate {
// Havok's array base: storage, size and capacity with a "do not deallocate" flag; the allocator is passed
// to every operation that allocates or frees.


namespace hkArrayUtil
{
// Destroys n elements, last first.
template <class T>
__forceinline void destruct(T* ptr, int numElements)
{
    for (int i = numElements - 1; i >= 0; --i)
        ptr[i].~T();
}
}

template <class T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void _clearAndDeallocate(hkMemoryAllocator& alloc);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T>
__forceinline void hkArrayBase<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        alloc._bufFree<T>(m_data, getCapacity());
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}

class hkRelocationInfo
{
public:
    ~hkRelocationInfo();

    void* m_local_m_data;
    void* unk08;
    void* m_global_m_data;
    void* unk18;
    void* m_finish_m_data;
    void* unk28;
    void* m_imports_m_data;
    void* unk38;
    void* m_pool;
};

// src: PC_PDB_2019 0x1417e1b90
template <>
void hkArrayBase<hkRelocationInfo>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        alloc._bufFree<hkRelocationInfo>(m_data, getCapacity());
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace ns_hkArrayBase_hkRelocationInfo_clearAndDeallocate

// @f4 0x1417e1c20  Havok/common/base/container/array/hkarray.inl:361
namespace ns_hkArrayBase_hkRelocationInfo_Import_expandOne {
// addr: 0x1414f8f70
// src: reasoned name -- Havok array expand-by-one for a 16-byte element type


// Grows the array storage when it is full.
void hkArrayUtil_reserveMore(hkMemoryAllocator& allocator, void* array, int elementSize);


struct hkArrayBase {
    hkVector4f* m_data;
    int m_size;
    int m_capacityAndFlags;
};

hkVector4f& hkArrayBase_hkRelocationInfo_Import_expandOne(hkArrayBase* array, hkMemoryAllocator& alloc)
{
    if (array->m_size == (array->m_capacityAndFlags & 0x3fffffff)) {
        hkArrayUtil_reserveMore(alloc, array, sizeof(hkVector4f));
    }
    return array->m_data[array->m_size++];
}
}   // namespace ns_hkArrayBase_hkRelocationInfo_Import_expandOne

// @f4 0x1417e1c70  Havok/common/base/container/array/hkarray.inl:274
namespace ns_hkArrayBase_hkRelocationInfo_Local_pushBack {
// Havok's array base: storage, size and capacity with a "do not deallocate" flag; the allocator is passed
// to every operation that allocates or frees.


struct hkArrayUtil
{
    // Destroys n elements, last first.
    template <class T>
    static __forceinline void destruct(T* ptr, int numElements)
    {
        for (int i = numElements - 1; i >= 0; --i)
            ptr[i].~T();
    }

    // Copy-constructs n plain-data elements from one value.
    template <class T>
    static __forceinline void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }

    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};

template <class T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void _clearAndDeallocate(hkMemoryAllocator& alloc);
    void _pushBack(hkMemoryAllocator& alloc, const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T>
__forceinline void hkArrayBase<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        alloc._bufFree<T>(m_data, getCapacity());
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}

template <class T>
__forceinline void hkArrayBase<T>::_pushBack(hkMemoryAllocator& alloc, const T& t)
{
    if (m_size == getCapacity())
        hkArrayUtil::_reserveMore(alloc, this, int(sizeof(T)));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
    m_size++;
}

class hkRelocationInfo
{
public:
    struct Local
    {
    public:
        void* unk00;
    };
};

// src: PC_PDB_2019 0x1417e1c70
template <>
void hkArrayBase<hkRelocationInfo::Local>::_pushBack(hkMemoryAllocator& alloc, hkRelocationInfo::Local const& t)
{
    if (m_size == getCapacity())
        hkArrayUtil::_reserveMore(alloc, this, int(sizeof(hkRelocationInfo::Local)));
    hkArrayUtil::constructWithCopy<hkRelocationInfo::Local>(m_data + m_size, 1, t);
    m_size++;
}
}   // namespace ns_hkArrayBase_hkRelocationInfo_Local_pushBack

// @f4 0x1417e1cc0  Havok/common/base/container/array/hkarray.inl:76
namespace ns_hkArrayBase_hkRelocationInfo_Global_reserve {
struct HashTable
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};

void hkArrayUtil_reserve(HashSlot* slot, void* key, HashTable* table, int capacity, int mode);

HashSlot* hkArrayBase_hkRelocationInfo_Global_reserve(HashTable* table, HashSlot* slot, void* alloc, int n)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < n)
    {
        const int doubled = count * 2;
        if (n < doubled)
            n = doubled;
        hkArrayUtil_reserve(slot, alloc, table, n, 0x20);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace ns_hkArrayBase_hkRelocationInfo_Global_reserve

// @f4 0x1417e1d10  Havok/common/base/container/array/hkarray.inl:76
namespace ns_hkArrayBase_WriteLocation_reserve {
struct HashSlot;
struct HashTable;

struct LocalHashSlot
{
    uint32_t value;
};

struct LocalHashTable
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void hkArrayUtil_reserve(HashSlot*,void*,HashTable*,int,int);

LocalHashSlot* hkArrayBase_WriteLocation_reserve(LocalHashTable* table, LocalHashSlot* slot, void* alloc, int n)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < n)
    {
        const int doubled = count * 2;
        if (n < doubled)
            n = doubled;
        hkArrayUtil_reserve((HashSlot*)slot, alloc, (HashTable*)table, n, 8);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace ns_hkArrayBase_WriteLocation_reserve

// @f4 0x1417e1d60  Havok/common/base/container/array/hkarray.inl:76
namespace ns_hkArrayBase_hkPackfileSectionHeader_reserve {
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem {
    uint8_t unk00[64];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    hkResult _reserve(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x1417e1d60
template <>
hkResult hkArrayBase<Elem>::_reserve(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        return hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem)));
    }
    return hkResult(0);
}
}   // namespace ns_hkArrayBase_hkPackfileSectionHeader_reserve

// @f4 0x1417e1db0  Havok/common/base/container/array/hkarray.inl:76
namespace ns_hkArrayBase_hkRelocationInfo_reserve {
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem {
    uint8_t unk00[72];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    hkResult _reserve(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x1417e1db0
template <>
hkResult hkArrayBase<Elem>::_reserve(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        return hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem)));
    }
    return hkResult(0);
}
}   // namespace ns_hkArrayBase_hkRelocationInfo_reserve

// @f4 0x1417e1e00  Havok/common/base/container/array/hkarray.inl:319
namespace ns_hkArrayBase_char_setSize_hkBinaryPackfileWriter {
// Havok's array base: storage, size and capacity with a "do not deallocate" flag; the allocator is passed
// to every operation that allocates or frees.

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);

    template <class T>
    void _bufFree(T* p, int numElements) { bufFree(p, numElements * int(sizeof(T))); }

    // Allocates room for at least numInOut elements and returns how many fit.
    template <class T>
    T* _bufAlloc(int& numInOut)
    {
        int numBytes = numInOut * int(sizeof(T));
        T* p = bufAlloc(numBytes);
        numInOut = numBytes / int(sizeof(T));
        return p;
    }
};

namespace hkTrait
{
template <bool B>
struct TraitBool
{
    enum
    {
        result = B
    };
};
}


struct hkArrayUtil
{
    // Destroys n elements, last first.
    template <class T>
    static __forceinline void destruct(T* ptr, int numElements)
    {
        for (int i = numElements - 1; i >= 0; --i)
            ptr[i].~T();
    }

    // Copy-constructs n plain-data elements from one value.
    template <class T>
    static __forceinline void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }

    // Copies n plain-data elements.
    template <class T>
    static __forceinline void copy(T* dst, const T* src, int n)
    {
        for (int i = 0; i < n; ++i)
            dst[i] = src[i];
    }

    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
};

template <class T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void _clearAndDeallocate(hkMemoryAllocator& alloc);
    void _pushBack(hkMemoryAllocator& alloc, const T& t);
    void _setSize(hkMemoryAllocator& alloc, int n, const T& fill);

protected:
    hkArrayBase& copyFromArray(hkMemoryAllocator& alloc, const hkArrayBase& a, hkTrait::TraitBool<true>);

public:

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T>
__forceinline void hkArrayBase<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        alloc._bufFree<T>(m_data, getCapacity());
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}

template <class T>
__forceinline void hkArrayBase<T>::_pushBack(hkMemoryAllocator& alloc, const T& t)
{
    if (m_size == getCapacity())
        hkArrayUtil::_reserveMore(alloc, this, int(sizeof(T)));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
    m_size++;
}

template <class T>
__forceinline void hkArrayBase<T>::_setSize(hkMemoryAllocator& alloc, int n, const T& fill)
{
    const int cap = getCapacity();
    if (cap < n)
    {
        int cap2 = 2 * cap;
        int newSize = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newSize, int(sizeof(T)));
    }
    hkArrayUtil::destruct<T>(m_data + n, m_size - n);
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, n - m_size, fill);
    m_size = n;
}

// The container heap allocator's shared instance.
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;


template <class T, class Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    void pushBack(const T& t);
    void clearAndDeallocate();
    T* expandBy(int n);
};

template <class T, class Allocator>
__forceinline void hkArray<T, Allocator>::pushBack(const T& t)
{
    this->_pushBack(Allocator::get(), t);
}

template <class T, class Allocator>
__forceinline void hkArray<T, Allocator>::clearAndDeallocate()
{
    this->_clearAndDeallocate(Allocator::get());
}

template <class T, class Allocator>
__forceinline T* hkArray<T, Allocator>::expandBy(int n)
{
    const int oldSize = this->m_size;
    const int newSize = oldSize + n;
    const int cap = this->getCapacity();
    if (cap < newSize)
    {
        int cap2 = 2 * cap;
        hkArrayUtil::_reserve(Allocator::get(), this, (newSize < cap2) ? cap2 : newSize, int(sizeof(T)));
    }
    this->m_size += n;
    return this->m_data + oldSize;
}

// src: PC_PDB_2019 0x1417e1e00
template <>
void hkArrayBase<char>::_setSize(hkMemoryAllocator& alloc, int n, char const& fill)
{
    const int cap = getCapacity();
    if (cap < n)
    {
        int cap2 = 2 * cap;
        int newSize = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newSize, int(sizeof(char)));
    }
    hkArrayUtil::destruct<char>(m_data + n, m_size - n);
    hkArrayUtil::constructWithCopy<char>(m_data + m_size, n - m_size, fill);
    m_size = n;
}
}   // namespace ns_hkArrayBase_char_setSize_hkBinaryPackfileWriter

// @f4 0x1417e1e90  Havok/common/base/container/array/hkarray.inl:310
namespace ns_hkArrayBase_hkRelocationInfo_Global_setSize {
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem {
    uint8_t unk00[32];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    void _setSize(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x1417e1e90
template <>
void hkArrayBase<Elem>::_setSize(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem)));
    }
    m_size = n;
}
}   // namespace ns_hkArrayBase_hkRelocationInfo_Global_setSize

// @f4 0x1417e1ef0  Havok/common/base/container/array/hkarray.inl:310
namespace ns_hkArrayBase_WriteLocation_setSize {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem {
    uint8_t unk00[8];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    void _setSize(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x1417e1ef0
template <>
void hkArrayBase<Elem>::_setSize(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem)));
    }
    m_size = n;
}
}   // namespace ns_hkArrayBase_WriteLocation_setSize

// @f4 0x1417e1ff0  Havok/common/base/container/array/hkarray.inl:310
namespace ns_hkArrayBase_hkRelocationInfo_setSize {


class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElem, int sizeElem);

    // (Havok declares these HK_FORCE_INLINE.)
    template<typename T>
    static __forceinline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
        {
            t[i].~T();
        }
    }

    template<typename T>
    static __forceinline void construct(T* t, int n)
    {
        for (int i = 0; i < n; ++i)
        {
            new (t + i) T();
        }
    }
};

template<typename T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }

    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void _clearAndDeallocate(hkMemoryAllocator& alloc)
    {
        clear();
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        {
            alloc.bufFree(m_data, getCapacity() * static_cast<int>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    // Resizes to n elements, destroying removed ones and default-constructing new ones.
    // src: PC_PDB_2019 0x1417e1ff0
    void _setSize(hkMemoryAllocator& alloc, int n)
    {
        _reserve(alloc, n);
        hkArrayUtil::destruct(m_data + n, m_size - n);
        hkArrayUtil::construct(m_data + m_size, n - m_size);
        m_size = n;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct hkContainerHeapAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*);
};

// hkContainerHeapAllocator::s_alloc
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

inline hkMemoryAllocator& hkContainerHeapAllocator::get(const void*)
{
    return hkContainerHeapAllocator_s_alloc;
}

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    hkArray()
    {
        this->m_data = 0;
        this->m_size = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }

    ~hkArray()
    {
        this->_clearAndDeallocate(Allocator::get(this));
    }
};

template<typename V>
class hkStringMap;

class hkRelocationInfo
{
public:
    struct Local
    {
        unsigned int m_fromOffset;
        unsigned int m_toOffset;
    };

    struct Global
    {
        unsigned int m_fromOffset;
        void*        m_toAddress;
    };

    struct Finish
    {
        unsigned int m_fromOffset;
        const char*  m_className;
    };

    struct Import
    {
        unsigned int m_fromOffset;
        const char*  m_identifier;
    };

    hkRelocationInfo() : m_pool(0) {}
    ~hkRelocationInfo();

    hkArray<Local, hkContainerHeapAllocator>  m_local;
    hkArray<Global, hkContainerHeapAllocator> m_global;
    hkArray<Finish, hkContainerHeapAllocator> m_finish;
    hkArray<Import, hkContainerHeapAllocator> m_imports;
    hkStringMap<int>*                         m_pool;
};

template void hkArrayBase<hkRelocationInfo>::_setSize(hkMemoryAllocator& alloc, int n);
}   // namespace ns_hkArrayBase_hkRelocationInfo_setSize

// @f4 0x1417e20f0  Havok/common/serialize/serialize/hkRelocationInfo.h:108
namespace ns_hkRelocationInfo_addLocal {
template <typename T, typename Allocator>
class hkStorageStringMap;

extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

class hkRelocationInfo
{
public:
    void addLocal(int fromOffset, int toOffset);

private:
    struct Local
    {
        int m_fromOffset;
        int m_toOffset;

        hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
    };
    struct Global;
    struct Finish;
    struct Import;

    hkArray<Local> m_local;
    hkArray<Global> m_global;
    hkArray<Finish> m_finish;
    hkArray<Import> m_imports;
    hkStorageStringMap<int, hkContainerHeapAllocator>* m_pool;
};

// src: PC_PDB_2019 0x1417e20f0
void hkRelocationInfo::addLocal(int fromOffset, int toOffset)
{
    const Local relocation = { fromOffset, toOffset };
    m_local._pushBack(hkContainerHeapAllocator_s_alloc, relocation);
}
}   // namespace ns_hkRelocationInfo_addLocal

// @f4 0x1417e2170  Havok/common/base/container/array/hkarray.inl:90
namespace ns_hkArrayBase_hkRelocationInfo_clear {

namespace hkArrayUtil
{
    template<typename T>
    inline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
        {
            t[i].~T();
        }
    }
}

template<typename T>
class hkArrayBase
{
public:
    // src: PC_PDB_2019 0x1417e2170
    void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkRelocationInfo
{
public:
    ~hkRelocationInfo();

    uint64_t m_local_m_data;
    uint64_t unk08;
    uint64_t m_global_m_data;
    uint64_t unk18;
    uint64_t m_finish_m_data;
    uint64_t unk28;
    uint64_t m_imports_m_data;
    uint64_t unk38;
    uint64_t m_pool;
};


template void hkArrayBase<hkRelocationInfo>::clear();
}   // namespace ns_hkArrayBase_hkRelocationInfo_clear

// @f4 0x1417e21c0  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_WriteLocation_hkContainerHeapAllocator_clearAndDeallocate {
// src: PC_PDB_2019 0x140060630 (twin 0x1417e21c0)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void blockFree() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f;
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_WriteLocation_hkContainerHeapAllocator_clearAndDeallocate

// @f4 0x1417e2220  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_hkRelocationInfo_hkContainerHeapAllocator_clearAndDeallocate {
// src: PC_PDB_2019 0x1417e2220


class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqSize);
    virtual void bufFree(void* buf, int numBytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

class hkRelocationInfo
{
public:
    ~hkRelocationInfo();

private:
    struct RelocArray
    {
        void* m_data;
        int m_size;
        int m_capacityAndFlags;
    };

    RelocArray m_imports;
    RelocArray m_locals;
    RelocArray m_globals;
    RelocArray m_finishes;
    void* m_nameMap;
};


template <typename T, typename A>
class hkArray : public hkArrayBase<T>
{
public:
    void clearAndDeallocate();
};

template <typename T, typename A>
void hkArray<T, A>::clearAndDeallocate()
{
    T* p = this->m_data;
    for (int i = this->m_size - 1; i >= 0; --i)
        p[i].~T();
    int capacityAndFlags = this->m_capacityAndFlags;
    this->m_size = 0;
    if (capacityAndFlags >= 0)
    {
        hkMemoryAllocator& allocator = hkContainerHeapAllocator_s_alloc;
        allocator.bufFree(this->m_data, (capacityAndFlags & 0x3FFFFFFF) * (int)sizeof(T));
    }
    this->m_data = 0;
    this->m_capacityAndFlags = (int)0x80000000u;
}

template class hkArray<hkRelocationInfo, hkContainerHeapAllocator>;
}   // namespace ns_hkArray_hkRelocationInfo_hkContainerHeapAllocator_clearAndDeallocate

// @f4 0x1417e22a0  Havok/common/base/container/array/hkarray.h:351
namespace ns_hkArray_hkRelocationInfo_Import_hkContainerHeapAllocator_expandOne {
class hkRelocationInfo
{
public:
    struct Import
    {
        int m_fromOffset;
        const char* m_identifier;
    };
};

class hkMemoryAllocator;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;


class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& allocator, void* array, int elementSize);
};


template <class Element, class Allocator>
class hkArray : public hkArrayBase<Element>
{
public:
    Element& expandOne();
};

// src: PC_PDB_2019 0x1417e22a0
template <>
hkRelocationInfo::Import& hkArray<hkRelocationInfo::Import, hkContainerHeapAllocator>::expandOne()
{
    if (m_size == (m_capacityAndFlags & 0x3fffffff))
        hkArrayUtil::_reserveMore(hkContainerHeapAllocator_s_alloc, this, sizeof(hkRelocationInfo::Import));
    return m_data[m_size++];
}
}   // namespace ns_hkArray_hkRelocationInfo_Import_hkContainerHeapAllocator_expandOne

// @f4 0x1417e22f0  Havok/common/base/system/io/writer/substream/hkSubStreamWriter.h:48
namespace ns_hkSubStreamWriter_flush {
struct hkSubStreamWriter;
struct hkStreamWriter;

struct hkSubStreamWriter
{
    uint8_t pad0[0x10];
    hkStreamWriter* m10; // +0x10
};

struct hkStreamWriter
{
    virtual void vf0();
    virtual void vf1();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void isOk();
    virtual void write();
    virtual void flush();
};


void hkSubStreamWriter_flush(hkSubStreamWriter* apArg1)
{
    apArg1->m10->flush();
}
}   // namespace ns_hkSubStreamWriter_flush

// @f4 0x1417e2300  Havok/common/base/container/pointermap/hkpointermap.h:191
namespace ns_hkPointerMap_void_int_hkContainerHeapAllocator_get {
typedef unsigned __int64 hkUlong;







template<typename K, typename V, typename Allocator>
class hkPointerMap
{
public:
    // Looks key up; on success stores its value in out.
    // src: PC_PDB_2019 0x1417e2300
    hkResult get(K key, V* out) const
    {
        hkUlong tmp;
        if (m_map.get(hkUlong(key), &tmp) == HK_SUCCESS)
        {
            *out = V(tmp);
            return HK_SUCCESS;
        }
        return HK_FAILURE;
    }

    hkMap<hkUlong, hkUlong, hkMapOperations<hkUlong>, Allocator> m_map;
};

typedef const void* ConstVoidPtr;

template hkResult hkPointerMap<ConstVoidPtr, int, hkContainerHeapAllocator>::get(ConstVoidPtr key, int* out) const;
}   // namespace ns_hkPointerMap_void_int_hkContainerHeapAllocator_get

// @f4 0x1417e2470  Havok/common/base/container/stringmap/hkstringmap.h:75
extern uint64_t hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_findKey(uint64_t, uint64_t);
extern void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_isValid(uint64_t, uint64_t, uint64_t);

uint64_t hkStringMap_unsigned_int_hkContainerHeapAllocator_hasKey(uint64_t argument1,uint64_t argument2,uint64_t argument3)
{
  uint64_t findKey;

  findKey = hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_findKey((uint64_t)(argument1), (uint64_t)(argument3));
  hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_isValid((uint64_t)(argument1), (uint64_t)(argument2), (uint64_t)(findKey));
  return argument2;
}

// @f4 0x1417e24b0  Havok/common/base/system/io/writer/substream/hkSubStreamWriter.h:38
namespace ns_hkSubStreamWriter_isOk {
struct Object;
struct hkStreamWriter;

struct Object
{
    uint8_t pad0[0x10];
    hkStreamWriter* m10; // +0x10
};

struct hkStreamWriter
{
    virtual void vf0();
    virtual void vf1();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void isOk(void*);
};


void* hkSubStreamWriter_isOk(Object* apArg1, void* apArg2)
{
    apArg1->m10->isOk(apArg2);
    return apArg2;
}
}   // namespace ns_hkSubStreamWriter_isOk

// @f4 0x1417e24e0  Havok/common/base/container/array/hkarray.h:345
namespace ns_hkArray_hkRelocationInfo_Local_hkContainerHeapAllocator_pushBack {
// pushBack: appends an 8-byte element to an array, growing the buffer through the container allocator first
// when it is full. Written after the Havok 2014.1.0 SDK headers (hkArray, hkArrayUtil, hkMemoryAllocator); private
// stand-ins until include/ has them.

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Allocator/hkMemoryAllocator.h
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // the allocator of container buffers

inline hkMemoryAllocator& ContainerAllocator()
{
    return hkContainerHeapAllocator_s_alloc;
}

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the plain-data overload)
struct hkArrayUtil
{
    template <class T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and .inl
template <class T>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void pushBack(const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void hkArrayUtil_reserveMore(hkMemoryAllocator& a, void* array, int sizeElem);   // hkArrayUtil::_reserveMore

template <class T>
void hkArray<T>::pushBack(const T& e)
{
    if (m_size == getCapacity())
        hkArrayUtil_reserveMore(ContainerAllocator(), this, sizeof(T));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, e);
    m_size++;
}

template void hkArray<uint64_t>::pushBack(const uint64_t& t);
}   // namespace ns_hkArray_hkRelocationInfo_Local_hkContainerHeapAllocator_pushBack

// @f4 0x1417e2590  Havok/common/base/system/io/writer/substream/hkSubStreamWriter.h:58
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);

uint64_t hkSubStreamWriter_seek(int64_t argument1,uint64_t argument2,uint64_t argument3,int argument4)
{
  if (argument4 == 0) {
    argument3 = (uint64_t)(uint32_t)((int)argument3 + *(int *)(argument1 + 0x18));
  }
  ((Callback3V)(*(uint64_t *)(**(int64_t **)(argument1 + 0x10) + 0x40)))((uint64_t)(*(int64_t **)(argument1 + 0x10)), (uint64_t)(argument2), (uint64_t)(argument3));
  return argument2;
}

// @f4 0x1417e25c0  Havok/common/base/system/io/writer/substream/hkSubStreamWriter.h:53
namespace ns_hkSubStreamWriter_seekTellSupported {
// src: PC_PDB_2019 0x1417e25c0

// The Havok stream writer classes are not part of the shared headers, so the part of them this
// override needs is declared here.



// A writer that writes into another writer, used while building a sub-stream.
class hkSubStreamWriter : public hkStreamWriter
{
public:
    virtual hkBool seekTellSupported() const;

    hkStreamWriter* m_pWriter;    // 0x10
};

// The wrapped writer decides whether seeking is possible.
hkBool hkSubStreamWriter::seekTellSupported() const
{
    return m_pWriter->seekTellSupported();
}
}   // namespace ns_hkSubStreamWriter_seekTellSupported

// @f4 0x1417e25e0  Havok/common/base/container/array/hkarray.h:349
namespace ns_hkArray_char_hkContainerHeapAllocator_setSize_hkBinaryPackfileWriter {


class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElem, int sizeElem);

    // Copies tcopy into n elements (the POD path assigns).
    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
        }
    }
};

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }

    // Resizes to n elements, filling new ones with a copy of fill.
    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void _setSize(hkMemoryAllocator& alloc, int n, const T& fill)
    {
        _reserve(alloc, n);
        const int numToAdd = n - m_size;
        hkArrayUtil::constructWithCopy<T>(m_data + m_size, numToAdd, fill);
        m_size = n;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};


struct hkContainerHeapAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*);
};

// hkContainerHeapAllocator::s_alloc
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

inline hkMemoryAllocator& hkContainerHeapAllocator::get(const void*)
{
    return hkContainerHeapAllocator_s_alloc;
}

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    // src: PC_PDB_2019 0x1417e25e0
    void setSize(int size, const T& fill)
    {
        this->_setSize(Allocator::get(this), size, fill);
    }
};

template void hkArray<char, hkContainerHeapAllocator>::setSize(int n, char const& fill);
}   // namespace ns_hkArray_char_hkContainerHeapAllocator_setSize_hkBinaryPackfileWriter

// @f4 0x1417e2670  Havok/common/base/container/array/hkarray.h:348
namespace ns_hkArray_hkRelocationInfo_Global_hkContainerHeapAllocator_setSize {
class hkMemoryAllocator {};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
struct LocalAlloc {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};
struct Elem {
    uint8_t unk00[32];
};
template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    void setSize(int n);
};

// src: PC_PDB_2019 0x1417e2670
template <>
void hkArray<Elem, LocalAlloc>::setSize(int size) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < size) {
        int cap2 = 2 * cap;
        int newCap = (size < cap2) ? cap2 : size;
        hkArrayUtil::_reserve(LocalAlloc::get(), this, newCap, static_cast<int>(sizeof(Elem)));
    }
    m_size = size;
}
}   // namespace ns_hkArray_hkRelocationInfo_Global_hkContainerHeapAllocator_setSize

// @f4 0x1417e26d0  Havok/common/base/container/array/hkarray.h:348
namespace ns_hkArray_WriteLocation_hkContainerHeapAllocator_setSize {
class hkMemoryAllocator {};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
struct LocalAlloc {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};
struct Elem {
    uint8_t unk00[8];
};
template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    void setSize(int n);
};

// src: PC_PDB_2019 0x1417e26d0
template <>
void hkArray<Elem, LocalAlloc>::setSize(int size) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < size) {
        int cap2 = 2 * cap;
        int newCap = (size < cap2) ? cap2 : size;
        hkArrayUtil::_reserve(LocalAlloc::get(), this, newCap, static_cast<int>(sizeof(Elem)));
    }
    m_size = size;
}
}   // namespace ns_hkArray_WriteLocation_hkContainerHeapAllocator_setSize

// @f4 0x1417e2730  Havok/common/base/container/array/hkarray.h:348
namespace ns_hkArray_hkPackfileSectionHeader_hkContainerHeapAllocator_setSize {
class hkMemoryAllocator;
struct hkArrayUtil
{
    static hkResult _reserve(hkMemoryAllocator& alloc, void* arr, int n, int elemSize);

    template <typename T>
    static void construct(T* t, int n)
    {
        for (int i = 0; i < n; ++i)
            new (t + i) T;
    }
};
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

void hkString_memSet(void* dest, int value, int count) throw();     // hkString::memSet

struct hkPackfileSectionHeader
{
    hkPackfileSectionHeader() throw() { hkString_memSet(m_sectionTag, 0, 8); }

    char m_sectionTag[0x40];
};

template <typename T>
struct hkArray
{
    void reserve(int n)
    {
        int capacity = m_capacityAndFlags & 0x3fffffff;
        if (capacity < n)
        {
            int grown = capacity * 2;
            if (n < grown)
                n = grown;
            hkArrayUtil::_reserve(hkContainerHeapAllocator_s_alloc, this, n, sizeof(T));
        }
    }

    void setSize(int size);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// src: PC_PDB_2019 0x1417e2730
template <>
void hkArray<hkPackfileSectionHeader>::setSize(int size)
{
    reserve(size);
    hkArrayUtil::construct(m_data + m_size, size - m_size);
    m_size = size;
}
}   // namespace ns_hkArray_hkPackfileSectionHeader_hkContainerHeapAllocator_setSize

// @f4 0x1417e27d0  Havok/common/base/container/array/hkarray.h:348
namespace ns_hkArray_hkRelocationInfo_hkContainerHeapAllocator_setSize {


class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElem, int sizeElem);

    // (Havok declares these HK_FORCE_INLINE.)
    template<typename T>
    static __forceinline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
        {
            t[i].~T();
        }
    }

    template<typename T>
    static __forceinline void construct(T* t, int n)
    {
        for (int i = 0; i < n; ++i)
        {
            new (t + i) T();
        }
    }
};

template<typename T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }

    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void _clearAndDeallocate(hkMemoryAllocator& alloc)
    {
        clear();
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        {
            alloc.bufFree(m_data, getCapacity() * static_cast<int>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    // Resizes to n elements, destroying removed ones and default-constructing new ones.
    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void _setSize(hkMemoryAllocator& alloc, int n)
    {
        _reserve(alloc, n);
        hkArrayUtil::destruct(m_data + n, m_size - n);
        hkArrayUtil::construct(m_data + m_size, n - m_size);
        m_size = n;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct hkContainerHeapAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*);
};

// hkContainerHeapAllocator::s_alloc
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

inline hkMemoryAllocator& hkContainerHeapAllocator::get(const void*)
{
    return hkContainerHeapAllocator_s_alloc;
}

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    // src: PC_PDB_2019 0x1417e27d0
    void setSize(int size)
    {
        this->_setSize(Allocator::get(this), size);
    }

    hkArray()
    {
        this->m_data = 0;
        this->m_size = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }

    ~hkArray()
    {
        this->_clearAndDeallocate(Allocator::get(this));
    }
};

template<typename V>
class hkStringMap;

class hkRelocationInfo
{
public:
    struct Local
    {
        unsigned int m_fromOffset;
        unsigned int m_toOffset;
    };

    struct Global
    {
        unsigned int m_fromOffset;
        void*        m_toAddress;
    };

    struct Finish
    {
        unsigned int m_fromOffset;
        const char*  m_className;
    };

    struct Import
    {
        unsigned int m_fromOffset;
        const char*  m_identifier;
    };

    hkRelocationInfo() : m_pool(0) {}
    ~hkRelocationInfo();

    hkArray<Local, hkContainerHeapAllocator>  m_local;
    hkArray<Global, hkContainerHeapAllocator> m_global;
    hkArray<Finish, hkContainerHeapAllocator> m_finish;
    hkArray<Import, hkContainerHeapAllocator> m_imports;
    hkStringMap<int>*                         m_pool;
};

template void hkArray<hkRelocationInfo, hkContainerHeapAllocator>::setSize(int n);
}   // namespace ns_hkArray_hkRelocationInfo_hkContainerHeapAllocator_setSize

// @f4 0x1417e28e0  Havok/common/base/container/array/hkarray.inl:590
void hkArray_hkRelocationInfo_Finish_hkContainerHeapAllocator_swap(uint64_t *self,uint64_t *a)
{
  uint32_t value1;
  uint64_t value2;

  value2 = *self;
  *self = *a;
  *a = value2;
  value1 = *(uint32_t *)(self + 1);
  *(uint32_t *)(self + 1) = *(uint32_t *)(a + 1);
  *(uint32_t *)(a + 1) = value1;
  value1 = *(uint32_t *)((int64_t)self + 0xc);
  *(uint32_t *)((int64_t)self + 0xc) = *(uint32_t *)((int64_t)a + 0xc);
  *(uint32_t *)((int64_t)a + 0xc) = value1;
  return;
}

// @f4 0x1417e2910  Havok/common/base/container/array/hkarray.inl:590
void hkArray_hkRelocationInfo_Global_hkContainerHeapAllocator_swap(uint64_t *self,uint64_t *a)
{
  uint32_t value1;
  uint64_t value2;

  value2 = *self;
  *self = *a;
  *a = value2;
  value1 = *(uint32_t *)(self + 1);
  *(uint32_t *)(self + 1) = *(uint32_t *)(a + 1);
  *(uint32_t *)(a + 1) = value1;
  value1 = *(uint32_t *)((int64_t)self + 0xc);
  *(uint32_t *)((int64_t)self + 0xc) = *(uint32_t *)((int64_t)a + 0xc);
  *(uint32_t *)((int64_t)a + 0xc) = value1;
  return;
}

// @f4 0x1417e2940  Havok/common/base/container/array/hkarray.inl:590
void hkArray_hkRelocationInfo_Import_hkContainerHeapAllocator_swap(uint64_t *self,uint64_t *a)
{
  uint32_t value1;
  uint64_t value2;

  value2 = *self;
  *self = *a;
  *a = value2;
  value1 = *(uint32_t *)(self + 1);
  *(uint32_t *)(self + 1) = *(uint32_t *)(a + 1);
  *(uint32_t *)(a + 1) = value1;
  value1 = *(uint32_t *)((int64_t)self + 0xc);
  *(uint32_t *)((int64_t)self + 0xc) = *(uint32_t *)((int64_t)a + 0xc);
  *(uint32_t *)((int64_t)a + 0xc) = value1;
  return;
}

// @f4 0x1417e2970  Havok/common/base/system/io/writer/substream/hkSubStreamWriter.h:67
// src: PC_PDB_2019 0x1417e2970

// The Havok stream writer classes are not part of the shared headers, so the part of them this
// override needs is declared here.


// A writer that writes into another writer, used while building a sub-stream: the position it
// reports is relative to where the sub-stream started.
class hkSubStreamWriter : public hkStreamWriter
{
public:
    virtual int tell() const;

    hkStreamWriter* m_pWriter;    // 0x10
    int m_startOffset;            // 0x18
};

// The wrapped writer's position, shifted back to the start of the sub-stream.
int hkSubStreamWriter::tell() const
{
    return m_pWriter->tell() - m_startOffset;
}

// @f4 0x1417e2990  Havok/common/base/system/io/writer/substream/hkSubStreamWriter.h:43
namespace ns_hkSubStreamWriter_write {
struct hkSubStreamWriter;
struct hkStreamWriter;

struct hkSubStreamWriter
{
    uint8_t pad0[0x10];
    hkStreamWriter* m_childStream; // +0x10
};

struct hkStreamWriter
{
    virtual void vf0();
    virtual void vf1();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void isOk();
    virtual void write();
};


void hkSubStreamWriter_write(hkSubStreamWriter* apArg1)
{
    apArg1->m_childStream->write();
}
}   // namespace ns_hkSubStreamWriter_write
