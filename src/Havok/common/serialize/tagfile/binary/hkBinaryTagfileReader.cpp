// Functions of Havok/common/serialize/tagfile/binary/hkBinaryTagfileReader in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <cstdint>
#include <stdint.h>
#include <new>
#include <windows.h>
#include "havok_base.h"
#include "BSTArray.h"
#include "shared/ByteBuffer.h"
#include "shared/StackAlloc.h"
#include "shared/ValueBuffer.h"
#include "shared/hkObj.h"
#include "types/hkDataClass_MemberInfo.h"
#include "types/hkDataArray_Value.h"
#include "types/hkDataObject_Value.h"
#include "types/hkDataArrayImpl.h"
#include "types/hkDataObjectImpl.h"

// @f4 0x1417e2b20  Havok/common/serialize/tagfile/binary/hkBinaryTagfileReader.cpp:962
namespace ns_hkBinaryTagfileReader_ctor {
struct hkBinaryTagfileReader;

struct hkBinaryTagfileReader
{
    void* m0; // +0x0
    unsigned int m_memSizeAndRefCount; // +0x8
};

extern unsigned char hkBinaryTagfileReader_vftable[];

hkBinaryTagfileReader* hkBinaryTagfileReader_ctor(hkBinaryTagfileReader* apArg1)
{
    apArg1->m_memSizeAndRefCount = 0xffff0001;
    apArg1->m0 = hkBinaryTagfileReader_vftable;
    return apArg1;
}
}   // namespace ns_hkBinaryTagfileReader_ctor

// @f4 0x1417e2b40  Havok/common/serialize/tagfile/binary/hkBinaryTagfileReader.cpp:966
namespace ns_hkBinaryTagfileReader_load {
struct WorkItem
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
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
};

void Reader_ctor_hkBinaryTagfileReader(WorkItem* item, void* a, void* b);
void Reader_readObjectTree(WorkItem* item, void* value);
void Reader_dtor_hkBinaryTagfileReader(WorkItem* item);

void* hkBinaryTagfileReader_load(void* unused, void* value, void* stream, void* cont)
{
    WorkItem reader;
    Reader_ctor_hkBinaryTagfileReader(&reader, stream, cont);
    Reader_readObjectTree(&reader, value);
    Reader_dtor_hkBinaryTagfileReader(&reader);
    return value;
}
}   // namespace ns_hkBinaryTagfileReader_load

// @f4 0x1417e2b90  Havok/common/serialize/tagfile/binary/hkBinaryTagfileReader.cpp:972
namespace ns_hkBinaryTagfileReader_readHeader {
extern void Reader_ctor_hkBinaryTagfileReader(uint64_t, uint64_t, uint64_t);
extern void Reader_dtor_hkBinaryTagfileReader(uint64_t);
extern void Reader_readHeader_hkBinaryTagfile(uint64_t, uint64_t, uint64_t);

uint64_t hkBinaryTagfileReader_readHeader(uint64_t argument1,uint64_t argument2,uint64_t stream,uint64_t out)
{
  uint8_t reader [128];

  Reader_ctor_hkBinaryTagfileReader((uint64_t)(reader), (uint64_t)(stream), (uint64_t)(0));
  Reader_readHeader_hkBinaryTagfile((uint64_t)(reader), (uint64_t)(argument2), (uint64_t)(out));
  Reader_dtor_hkBinaryTagfileReader((uint64_t)(reader));
  return argument2;
}
}   // namespace ns_hkBinaryTagfileReader_readHeader

// @f4 0x1417e2d20  Havok/common/base/memory/router/hkMemoryRouter.h:372
namespace ns_hkAllocateStack_hkDataObject_MemberHandle {
// src: PC_PDB_2019 0x14159bb20 (twin 0x1417e2d20)

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

extern "C" void* hkLifoAllocator_allocateFromNewSlab(StackAlloc* self, int size);

void* hkAllocateStack_hkDataObject_MemberHandle(int n, const char*) {
    StackAlloc* s = reinterpret_cast<StackAlloc*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int sz = (n * 8 + 0x7f) & ~0x7f;
    char* p = s->cur;
    char* next = p + sz;
    if (sz <= s->maxSize && next <= s->end) {
        s->cur = next;
        return p;
    }
    return hkLifoAllocator_allocateFromNewSlab(s, sz);
}
}   // namespace ns_hkAllocateStack_hkDataObject_MemberHandle

// @f4 0x1417e2d70  Havok/common/base/memory/router/hkMemoryRouter.h:372
namespace ns_hkAllocateStack_hkDataClass_MemberInfo {
// Havok's per-thread LIFO (stack) allocator, the first member of the memory router.  src: reasoned
struct hkLifoAllocator {
    void* vtable;      // src: reasoned
    void* m_impl;      // src: reasoned
    int m_slabSize;    // src: reasoned
    char* m_cur;       // src: reasoned
    char* m_end;       // src: reasoned

    void* hkLifoAllocator_allocateFromNewSlab(int numBytes);  // slowBlockAlloc  src: reasoned

    void* fastBlockAlloc(int numBytesIn) {
        int numBytes = (numBytesIn + 127) & ~127;
        void* result = m_cur;
        char* nextPtr = m_cur + numBytes;
        if (numBytes <= m_slabSize && nextPtr <= m_end) {
            m_cur = nextPtr;
            return result;
        }
        return hkLifoAllocator_allocateFromNewSlab(numBytes);
    }
};

extern DWORD hkMemoryRouter_s_memoryRouter;  // TLS slot of the memory router  src: reasoned

void* hkAllocateStack_hkDataClass_MemberInfo(int n)
{
    hkLifoAllocator* stack = (hkLifoAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    return stack->fastBlockAlloc(n * 32);
}
}   // namespace ns_hkAllocateStack_hkDataClass_MemberInfo

// @f4 0x1417e2dc0  Havok/common/base/memory/router/hkMemoryRouter.h:385
namespace ns_hkDeallocateStack_hkDataObject_MemberHandle {
// src: PC_PDB_2019 0x14159bc10 (twin 0x1417e2dc0)

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

struct StackAlloc {
    uint64_t f0[2];
    int maxSize;
    int f14;
    char* cur;
    char* end;
    void* base;
};

extern "C" void hkLifoAllocator_slowBlockFree(StackAlloc* self, void* ptr, int size);

void hkDeallocateStack_hkDataObject_MemberHandle(void* ptr, int n) {
    int sz = (n * 8 + 0x7f) & ~0x7f;
    StackAlloc* s = reinterpret_cast<StackAlloc*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int aligned = (sz + 0xf) & ~0xf;
    if (sz <= s->maxSize && (static_cast<char*>(ptr) + aligned) == s->cur && s->base != ptr) {
        s->cur = static_cast<char*>(ptr);
        return;
    }
    hkLifoAllocator_slowBlockFree(s, ptr, aligned);
}
}   // namespace ns_hkDeallocateStack_hkDataObject_MemberHandle

// @f4 0x1417e2e30  Havok/common/base/memory/router/hkMemoryRouter.h:385
namespace ns_hkDeallocateStack_hkDataClass_MemberInfo {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long hkMemoryRouter_s_memoryRouter;  // hkMemoryRouter::s_memoryRouter (the TLS slot)

void hkLifoAllocator_slowBlockFree(void* allocator, void* p, int numBytes);  // hkLifoAllocator::slowBlockFree



// src: PC_PDB_2019 0x1417e2e30 (hkDeallocateStack<hkDataClass_MemberInfo>)
// Frees a stack (LIFO) allocation of n elements: pops it when it is the top block, otherwise the slow path.
void hkDeallocateStack_hkDataClass_MemberInfo(hkDataClass_MemberInfo* ptr, int n)
{
    int numBytes = (n * (int)sizeof(hkDataClass_MemberInfo) + 127) & ~127;
    ((hkLifoAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter))->fastBlockFree(ptr, numBytes);
}
}   // namespace ns_hkDeallocateStack_hkDataClass_MemberInfo

// @f4 0x1417e2ea0  Havok/common/serialize/tagfile/binary/hkBinaryTagfileReader.cpp:240
namespace ns_Reader_readInt_int {
class hkStreamReader;

class hkIArchive
{
public:
    virtual ~hkIArchive();

    // src: PC_PDB_2019 0x1419413e0
    void readArrayGeneric(void* buf, int elemSize, int numElems);

    unsigned char read8u()
    {
        unsigned char value;
        readArrayGeneric(&value, 1, 1);
        return value;
    }

    uint32_t memSizeAndFlags;
    hkStreamReader* streamReader;
    bool byteSwap;
};

// src: reasoned name
class Reader
{
public:
    int Reader_readInt_int();

    void* unk00;
    hkIArchive stream;
};

// Reads a variable-length signed integer: bit 0 of the first byte is the sign,
// the top bit of each byte says another byte follows.
int Reader::Reader_readInt_int()
{
    unsigned char b = stream.read8u();
    int negative = b & 1;
    int value = (unsigned int)(b & ~0x80) >> 1;
    int shift = 6;
    while (b & 0x80)
    {
        b = stream.read8u();
        value |= (b & ~0x80) << shift;
        shift += 7;
    }
    if (negative)
    {
        value = -value;
    }
    return value;
}
}   // namespace ns_Reader_readInt_int

// @f4 0x1417e2f40  Havok/common/serialize/tagfile/binary/hkBinaryTagfileReader.cpp:240
namespace ns_Reader_readInt_hkBinaryTagfile_TagType {
// src: PC_PDB_2019 0x1419413e0
class hkIArchive
{
public:
    void readArrayGeneric(void* buf, int elemSize, int numElems);

    uint64_t unk00;  // src: reasoned name
};

// Reader that owns an archive and decodes zig-zag style variable-length integers.
// src: reasoned name
struct UnkVarIntReader
{
    uint64_t   unk00;    // src: reasoned name
    hkIArchive archive;  // src: reasoned name

    int ReadVarInt();
};

// Reads a signed variable-length integer: bit 0 of the first byte is the sign, bit 7 of each
// byte says another byte follows, and the remaining bits hold the magnitude (6 bits, then 7 per byte).
// src: reasoned name
int UnkVarIntReader::ReadVarInt()
{
    uint8_t byte;
    archive.readArrayGeneric(&byte, 1, 1);
    uint32_t value = (byte & ~0x80u) >> 1;
    int negative = byte & 1;
    int shift = 6;
    while (byte & 0x80)
    {
        archive.readArrayGeneric(&byte, 1, 1);
        value |= (byte & ~0x80u) << shift;
        shift += 7;
    }
    return negative ? -(int)value : (int)value;
}
}   // namespace ns_Reader_readInt_hkBinaryTagfile_TagType

// @f4 0x1417e2fe0  Havok/common/serialize/tagfile/binary/hkBinaryTagfileReader.cpp:240
namespace ns_Reader_readInt_hkLegacyType_Type {
// `anonymous namespace'::Reader::readInt<hkLegacyType::Type>
// src: PC_PDB_2019 0x1417e2fe0
namespace hkLegacyType { enum Type { TYPE_VOID = 0 }; }

class hkIArchive
{
public:
    void readArrayGeneric(void* buf, int elemSize, int arraySize);
};

struct Reader
{
    void* m_pad;
    hkIArchive m_archive; // +0x08

    template <class T> T Reader_readInt_hkLegacyType_Type();
};

template <class T> T Reader::Reader_readInt_hkLegacyType_Type()
{
    unsigned char b;
    m_archive.readArrayGeneric(&b, 1, 1);
    int neg = b & 1;
    unsigned int value = (b >> 1) & ~0x40u;
    int shift = 6;
    while (b & 0x80)
    {
        m_archive.readArrayGeneric(&b, 1, 1);
        value |= (b & ~0x80) << shift;
        shift += 7;
    }
    return (T)(neg ? 0 - value : value);
}

template hkLegacyType::Type Reader::Reader_readInt_hkLegacyType_Type<hkLegacyType::Type>();
}   // namespace ns_Reader_readInt_hkLegacyType_Type

// @f4 0x1417e3080  Havok/common/serialize/tagfile/binary/hkBinaryTagfileReader.cpp:639
namespace ns_Reader_readObjectIntoValue_hkDataArray_Value {
class hkDataObjectImpl {
public:
    virtual ~hkDataObjectImpl();
    unsigned short m_externalCount, m_memSize;
    int m_count;
    void addExternalReference() { ++m_externalCount; ++m_count; }
    void removeExternalReference() {
        --m_externalCount;
        if (!--m_count) delete this;
    }
};
class hkDataObject {
public:
    hkDataObjectImpl* m_impl;
    hkDataObject(const hkDataObject& rhs) : m_impl(rhs.m_impl) { if (m_impl) m_impl->addExternalReference(); }
    ~hkDataObject() throw() { if (m_impl) m_impl->removeExternalReference(); }
};
class hkDataArrayImpl;
struct ArrayMethods {
    void* accessors[22];
    void (*setObject)(hkDataArrayImpl*, int, hkDataObjectImpl*);
};
class hkDataArrayImpl { public: const ArrayMethods* methods; };
class hkDataArray_Value {
public:
    hkDataArrayImpl* m_impl;
    int m_index;
    void operator=(const hkDataObject& obj) const {
        m_impl->methods->setObject(m_impl, m_index, obj.m_impl);
    }
};
class hkDataObject_Value { public: hkDataObjectImpl* m_impl; const void* m_handle; };
class hkDataClassImpl;
class hkIArchive {
public:
    void readArrayGeneric(void*, int, int);
    unsigned char read8() {
        unsigned char byte;
        readArrayGeneric(&byte, 1, 1);
        return byte;
    }
    void* m_stream;
    char archiveState[0x10];
};
namespace {
struct PendingReferences {
    hkArray<hkDataArray_Value> m_arrayValues;
    hkArray<hkDataObject_Value> m_objectValues;
    void add(hkDataArray_Value value) { m_arrayValues.pushBack(value); }
    static void* operator new(size_t size) {
        return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(size));
    }
};
class Reader {
public:
    int m_version;
    hkIArchive m_archive;
    char stringAndClassTables[0x60 - 0x20];
    hkArray<hkDataObject> m_rememberedObjects;
    hkPointerMap<int,PendingReferences*> m_pending;
    hkDataObject readObjectTopLevel(int, const hkDataClassImpl*) throw();
    __forceinline int readInt() {
        unsigned byte = m_archive.read8();
        int negative = byte & 1;
        unsigned magnitude = (byte & ~128u) >> 1;
        int shift = 6;
        while (byte & 128) {
            byte = m_archive.read8();
            magnitude |= (byte & ~128u) << shift;
            shift += 7;
        }
        return negative ? -static_cast<int>(magnitude) : static_cast<int>(magnitude);
    }
    template<class Value> void readObjectIntoValue(Value value) throw();
};
// src: PC_PDB_2019 0x1417e3080
template<> void Reader::readObjectIntoValue<hkDataArray_Value>(hkDataArray_Value value) throw() {
    if (m_version >= 2) {
        int id = readInt();
        if (id < m_rememberedObjects.getSize()) {
            hkDataObject found = m_rememberedObjects[id];
            value = found;
        } else {
            hkPointerMap<int, PendingReferences*>::Iterator where = m_pending.findOrInsertKey(id, 0);
            PendingReferences* pending = m_pending.getValue(where);
            if (!pending) {
                pending = new PendingReferences;
                m_pending.setValue(where, pending);
            }
            pending->add(value);
        }
    } else {
        hkDataObject obj = readObjectTopLevel(0, 0);
        value = obj;
    }
}
}
}   // namespace ns_Reader_readObjectIntoValue_hkDataArray_Value

// @f4 0x1417e3560  Havok/common/base/container/array/hkarray.inl:540
namespace ns_hkArray_float_hkContainerTempAllocator_ctor {
// The heap every buffer's block comes from.
class Allocator;

extern uint32_t hkContainerTempAllocator_s_alloc;

// The heap's interface as this function uses it: a virtual buffer request that
// takes the wanted byte count and writes back the byte count it handed out.
class hkMemoryAllocator {
public:
    virtual void unk00();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void* bufAlloc(int& byteCount);
};

// A block of 32-bit items with its item count and its capacity, whose top bit
// says the block is not the array's to free.
struct ItemArray {
    enum { kNotOwned = 0x80000000 };

    // Requests room for count items; count comes back as the room really given.
    static uint32_t* Allocate(hkMemoryAllocator& heap, int& count)
    {
        int byteCount = count * static_cast<int>(sizeof(uint32_t));
        uint32_t* block = static_cast<uint32_t*>(heap.bufAlloc(byteCount));
        count = byteCount / static_cast<int>(sizeof(uint32_t));
        return block;
    }

    uint32_t* data;
    int size;
    int capacityAndFlags;
};

// Builds an array of count items in a block from the heap and returns it.
ItemArray* hkArray_float_hkContainerTempAllocator_ctor(ItemArray* array, int n)
{
    array->data = 0;
    array->size = 0;
    array->capacityAndFlags = static_cast<int>(ItemArray::kNotOwned);
    int size = n;
    uint32_t* block = n != 0
        ? ItemArray::Allocate(*reinterpret_cast<hkMemoryAllocator*>(reinterpret_cast<Allocator*>(&hkContainerTempAllocator_s_alloc)), n)
        : 0;
    array->size = size;
    array->data = block;
    array->capacityAndFlags = n != 0 ? n : static_cast<int>(ItemArray::kNotOwned);
    return array;
}
}   // namespace ns_hkArray_float_hkContainerTempAllocator_ctor

// @f4 0x1417e37b0  Havok/common/base/container/localarray/hklocalarray.h:35
namespace ns_hkLocalArray_hkDataClass_MemberInfo_ctor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern unsigned long hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)
class hkLifoAllocator {
public:
    void* fastBlockAlloc(int numBytesIn) {
        int numBytes = (numBytesIn + 127) & ~127;
        void* object = m_cur;
        void* nextObject = static_cast<char*>(object) + numBytes;
        if (numBytes <= m_slabSize && nextObject <= m_end) {
            m_cur = nextObject;
            return object;
        }
        return allocateFromNewSlab(numBytes);
    }
protected:
    void* allocateFromNewSlab(int numBytes);
public:
    uint64_t unk00;
    uint64_t m_impl;
    int m_slabSize;   // 10
    int unk14;
    void* m_cur;      // 18
    void* m_end;      // 20
};
class hkMemoryRouter {
public:
    static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter)); }
    hkLifoAllocator& stack() { return m_stack; }
    hkLifoAllocator m_stack;   // 00
};
template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T> {
};
template <typename T>
class hkLocalArray : public hkArray<T, hkContainerHeapAllocator> {
public:
    hkLocalArray(int capacity);
    T* m_localMemory;          // 10
    int m_initialCapacity;     // 18
};

// src: PC_PDB_2019 0x1417e37b0
template <>
hkLocalArray<hkDataClass_MemberInfo>::hkLocalArray(int capacity) : m_initialCapacity(capacity) {
    hkDataClass_MemberInfo* p = capacity ? static_cast<hkDataClass_MemberInfo*>(hkMemoryRouter::getInstance().stack().fastBlockAlloc(capacity * sizeof(hkDataClass_MemberInfo))) : 0;
    this->m_data = p;
    m_localMemory = p;
    this->m_capacityAndFlags = capacity | hkArrayBase<hkDataClass_MemberInfo>::DONT_DEALLOCATE_FLAG;
}
}   // namespace ns_hkLocalArray_hkDataClass_MemberInfo_ctor

// @f4 0x1417e3a50  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_unsigned_char_hkContainerTempAllocator_dtor {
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

extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;

void hkArray_unsigned_char_hkContainerTempAllocator_dtor(ByteBuffer* buffer)
{
    int32_t count = buffer->count;
    buffer->field08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff);
        hkMemoryAllocator* allocator = &hkContainerTempAllocator_s_alloc;
        allocator->bufFree(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkArray_unsigned_char_hkContainerTempAllocator_dtor

// @f4 0x1417e3ab0  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_float_hkContainerTempAllocator_dtor {
// The heap every buffer's block comes from: an object with a virtual free entry.
class hkMemoryAllocator {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;

// Frees the buffer's block and marks the buffer empty.
void hkArray_float_hkContainerTempAllocator_dtor(ValueBuffer* buffer)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 4;
        hkMemoryAllocator* allocator = &hkContainerTempAllocator_s_alloc;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkArray_float_hkContainerTempAllocator_dtor

// @f4 0x1417e3b10  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hkDataClassImpl_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x1417e3b10)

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
}   // namespace ns_hkArray_hkDataClassImpl_hkContainerHeapAllocator_dtor

// @f4 0x1417e3b70  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hkDataObjectImpl_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x1417e3b70

class hkDataObjectImpl;

// Havok's memory interface. The shared headers do not describe it, so only the
// part that the array destructor reaches is declared here.
struct hkMemoryAllocator
{
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& numBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

// The heap allocator the engine's containers are released through.
struct hkContainerHeapAllocator : hkMemoryAllocator
{
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& numBytesInOut);
    virtual void bufFree(void* p, int numBytes);

    static void deallocate(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

inline void hkContainerHeapAllocator::deallocate(void* p, int numBytes)
{
    hkMemoryAllocator& memory = hkContainerHeapAllocator_s_alloc;
    memory.bufFree(p, numBytes);
}

template <typename T, typename Allocator>
class hkArray
{
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    int getCapacity() const
    {
        return m_capacityAndFlags & 0x3fffffff;
    }

    ~hkArray();
};

template <typename T, typename Allocator>
hkArray<T, Allocator>::~hkArray()
{
    m_size = 0;
    if (m_capacityAndFlags >= 0)
    {
        Allocator::deallocate(m_data, getCapacity() * sizeof(T));
    }
    m_data = 0;
    m_capacityAndFlags = (int)0x80000000;
}

template class hkArray<hkDataObjectImpl*, hkContainerHeapAllocator>;
}   // namespace ns_hkArray_hkDataObjectImpl_hkContainerHeapAllocator_dtor

// @f4 0x1417e3bd0  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hkDataObject_MemberHandle_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x1417e3bd0)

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
}   // namespace ns_hkArray_hkDataObject_MemberHandle_hkContainerHeapAllocator_dtor

// @f4 0x1417e3c30  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hkDataClass_MemberInfo_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x1417e3c30)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void blockFree() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[4];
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
}   // namespace ns_hkArray_hkDataClass_MemberInfo_hkContainerHeapAllocator_dtor

// @f4 0x1417e3c90  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hkDataArray_Value_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x1417e3c90)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void blockFree() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[2];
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
}   // namespace ns_hkArray_hkDataArray_Value_hkContainerHeapAllocator_dtor

// @f4 0x1417e3cf0  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hkDataObject_Value_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x1417e3cf0)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void blockFree() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[2];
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
}   // namespace ns_hkArray_hkDataObject_Value_hkContainerHeapAllocator_dtor

// @f4 0x1417e3e40  Havok/common/base/container/localarray/hklocalarray.h:54
namespace ns_hkLocalArray_hkDataClass_MemberInfo_dtor {
template <typename T> class hkLocalArray;

class hkLifoAllocator
{
protected:
    void slowBlockFree(void* block, int numBytes);
    template <typename T> friend class hkLocalArray;
public:
    char pad[0x10];
    int slabSize;               // 0x10
    int pad14;
    char* current;              // 0x18
    char* end;                  // 0x20
    char* firstNonLifoEnd;      // 0x28
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);   // 0x20
};


template <typename T>
class hkLocalArray
{
public:
    ~hkLocalArray();

    T* m_data;                  // 0x00
    int m_size;                 // 0x08
    int m_capacityAndFlags;     // 0x0c
    T* m_localMemory;           // 0x10
    int m_initialCapacity;      // 0x18
};

extern uint32_t hkMemoryRouter_s_memoryRouter;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t index);

// src: PC_PDB_2019 0x1417e3e40
template <>
hkLocalArray<hkDataClass_MemberInfo>::~hkLocalArray()
{
    hkDataClass_MemberInfo* local = m_localMemory;
    if (local == m_data)
        m_size = 0;
    int bytes = (m_initialCapacity * (int)sizeof(hkDataClass_MemberInfo) + 127) & 0xffffff80;
    hkLifoAllocator* allocator = (hkLifoAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int aligned = (bytes + 15) & 0xfffffff0;
    if (bytes > allocator->slabSize || (char*)local + aligned != allocator->current || allocator->firstNonLifoEnd == (char*)local)
        allocator->slowBlockFree(local, aligned);
    else
        allocator->current = (char*)local;
    int flags = m_capacityAndFlags;
    m_size = 0;
    if (flags >= 0)
    {
        hkMemoryAllocator& container = hkContainerHeapAllocator_s_alloc;
        container.bufFree(m_data, (flags & 0x3fffffff) * (int)sizeof(hkDataClass_MemberInfo));
    }
    m_data = 0;
    m_capacityAndFlags = 0x80000000;
}
}   // namespace ns_hkLocalArray_hkDataClass_MemberInfo_dtor

// @f4 0x1417e3f00  Havok/common/base/container/pointermap/hkpointermap.h:123
namespace ns_hkPointerMap_int_Reader_ForwardReferences_hkContainerHeapAllocator_dtor {
extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkMapBase_dtor_uint64(void*);
void hkMapBase_clearAndDeallocate_uint64(void*, void*);

void hkPointerMap_int_Reader_ForwardReferences_hkContainerHeapAllocator_dtor(void* apArg1)
{
    hkMapBase_clearAndDeallocate_uint64(apArg1, hkContainerHeapAllocator_s_alloc);
    hkMapBase_dtor_uint64(apArg1);
}
}   // namespace ns_hkPointerMap_int_Reader_ForwardReferences_hkContainerHeapAllocator_dtor

// @f4 0x1417e3f30
namespace ns_Reader_ForwardReferences_dtor {
extern unsigned char hkContainerHeapAllocator_s_alloc[];


struct ForwardReferenceEntry
{
    uint8_t data[0x10];
};

template <typename T>
struct hkInplaceArray
{
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate()
    {
        int capacityAndFlags = m_capacityAndFlags;
        m_size = 0;
        if (capacityAndFlags >= 0)
        {
            reinterpret_cast<hkMemoryAllocator*>(hkContainerHeapAllocator_s_alloc)->bufFree(m_data, (capacityAndFlags & 0x3fffffff) * sizeof(T));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

struct ForwardReferences
{
    hkInplaceArray<ForwardReferenceEntry> m0;
    hkInplaceArray<ForwardReferenceEntry> m10;

    ~ForwardReferences();
};

// src: PC_PDB_2019 0x1417e3f30
ForwardReferences::~ForwardReferences()
{
    m10.clearAndDeallocate();
    m0.clearAndDeallocate();
}
}   // namespace ns_Reader_ForwardReferences_dtor

// @f4 0x1417e3fc0
namespace ns_IntReader_dtor {
extern unsigned __int64 hkContainerTempAllocator_s_alloc;

// hkArray<unsigned char, hkContainerTempAllocator>: buffer pointer, element
// count, and a capacity/flags word.  // src: PDB 1.10.155
struct HkArrayBuffer
{
    unsigned char* m_data;    // 0x0
    int m_size;               // 0x8
    int m_capacityAndFlags;   // 0xc
};

struct HkContainerTempAllocatorVtable
{
    void* reserved[4];        // 0x00 .. 0x1f
    void (*bufFree)(void* allocator, void* data, unsigned int byteCount); // 0x20
};

struct hkIArchive;

// IntReader reads tagged integers from an hkIArchive; m_buffer holds the bytes
// it has read ahead.  // src: PDB 1.10.155
namespace {
struct IntReader
{
    int m_remaining;                    // 0x0
    hkIArchive* m_archive;              // 0x8
    const unsigned __int8* m_cur;       // 0x10
    const unsigned __int8* m_end;       // 0x18
    HkArrayBuffer m_buffer;             // 0x20
    ~IntReader();
};
}

// `anonymous namespace'::IntReader::~IntReader  // src: PC_PDB_2019 0x1417e3fc0
IntReader::~IntReader()
{
    int capacityAndFlags = m_buffer.m_capacityAndFlags;
    m_buffer.m_size = 0;
    if (capacityAndFlags >= 0)
    {
        ((HkContainerTempAllocatorVtable*)hkContainerTempAllocator_s_alloc)->bufFree(
            &hkContainerTempAllocator_s_alloc, m_buffer.m_data, capacityAndFlags & 0x3fffffff);
        m_buffer.m_data = nullptr;
        m_buffer.m_capacityAndFlags = 0x80000000;
    }
    else
    {
        m_buffer.m_data = nullptr;
        m_buffer.m_capacityAndFlags = 0x80000000;
    }
}
}   // namespace ns_IntReader_dtor

// @f4 0x1417e4160  Havok/common/serialize/tagfile/binary/hkBinaryTagfileReader.cpp:931
namespace ns_Reader_ForwardReferences_operator_new {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void Reader_ForwardReferences_operator_new(void)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
                     ((Callback2V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x20));
  return;
}
}   // namespace ns_Reader_ForwardReferences_operator_new

// @f4 0x1417e4190  Havok/common/serialize/tagfile/binary/hkBinaryTagfileReader.cpp:931
namespace ns_Reader_ForwardReferences_operator_delete {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void Reader_ForwardReferences_operator_delete(int64_t p)
{
  int64_t value1;

  if (p != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(p), (uint64_t)(0x20));
  }
  return;
}
}   // namespace ns_Reader_ForwardReferences_operator_delete

// @f4 0x1417e41d0  Havok/common/serialize/tagfile/binary/hkBinaryTagfileReader.h:18
namespace ns_hkBinaryTagfileReader_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern unsigned long hkMemoryRouter_s_memoryRouter;


struct hkMemoryRouter {
    uint8_t pad00[0x58];
    hkMemoryAllocator* m_heap;
};

struct hkReferencedObject {
    uint8_t pad00[0x0a];
    uint16_t m_memSizeAndFlags;
};

class hkBinaryTagfileReader {
public:
    static void operator delete(void* p, unsigned __int64 nbytes);
};

// src: PC_PDB_2019 0x1417e41d0
void hkBinaryTagfileReader::operator delete(void* p, unsigned __int64 nbytes) {
    hkReferencedObject* obj = static_cast<hkReferencedObject*>(p);
    if (obj->m_memSizeAndFlags != 0xffff) {
        nbytes = obj->m_memSizeAndFlags;
    }
    hkMemoryRouter* router = static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    router->m_heap->blockFree(p, static_cast<int>(nbytes));
}
}   // namespace ns_hkBinaryTagfileReader_operator_delete

// @f4 0x1417e43a0
namespace ns_Reader_ForwardReferences_scalar_deleting_dtor {
extern uint32_t hkMemoryRouter_s_memoryRouter;

void Reader_ForwardReferences_dtor(void* object);

struct hkMemoryAllocator
{
    virtual void unk00();
    virtual void blockAlloc();
    virtual void blockFree(void* object, uint32_t size);
};

struct TlsBlock
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    hkMemoryAllocator* context;
};

void* Reader_ForwardReferences_scalar_deleting_dtor(void* object, uint32_t flags)
{
    Reader_ForwardReferences_dtor(object);

    if ((flags & 1) != 0 && object != 0)
    {
        TlsBlock* tls = (TlsBlock*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        tls->context->blockFree(object, 0x20);
    }

    return object;
}
}   // namespace ns_Reader_ForwardReferences_scalar_deleting_dtor

// @f4 0x1417e43f0
namespace ns_hkBinaryTagfileReader_scalar_deleting_dtor {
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
        uint32_t allocSize = (sz == 0xffff) ? 0x10 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkBinaryTagfileReader_scalar_deleting_dtor

// @f4 0x1417e4470  Havok/common/base/container/array/hkarray.inl:406
namespace ns_hkArrayBase_char_append_hkBinaryTagfileReader {
// src: PDB 1.10.155
typedef char* CharPtr;




template <class T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    __forceinline int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }
    __forceinline void _reserve(hkMemoryAllocator& alloc, int n) {
        int cap = getCapacity();
        if (cap < n) {
            int cap2 = 2 * cap;
            int req = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, req, sizeof(T));
        }
    }
    void append(hkMemoryAllocator& alloc, const T* t, int numtoinsert);
};

template <>
void hkArrayBase<CharPtr>::append(hkMemoryAllocator& alloc, const CharPtr* a, int numtoinsert) {
    int newSize = m_size + numtoinsert;
    if (newSize > getCapacity()) {
        _reserve(alloc, newSize);
    }
    CharPtr* dst = m_data + m_size;
    for (int i = 0; i < numtoinsert; ++i) {
        dst[i] = a[i];
    }
    m_size = newSize;
}
}   // namespace ns_hkArrayBase_char_append_hkBinaryTagfileReader

// @f4 0x1417e4510  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkDataObject_MemberHandle_clearAndDeallocate {
// addr: 0x141505ed0
// src: reasoned name

class hkMemoryAllocator {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

void hkArrayBase_hkDataObject_MemberHandle_clearAndDeallocate(ValueBuffer* buffer, hkMemoryAllocator* alloc)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 8;
        alloc->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkArrayBase_hkDataObject_MemberHandle_clearAndDeallocate

// @f4 0x1417e4570  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkDataArray_Value_clearAndDeallocate {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x1417e4570)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void blockFree() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem {
    uint64_t f[2];
};

template <typename T>
struct hkArrayBase {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator& alloc) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            alloc.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase<Elem>;
}   // namespace ns_hkArrayBase_hkDataArray_Value_clearAndDeallocate

// @f4 0x1417e45d0  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkDataObject_Value_clearAndDeallocate {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x1417e45d0)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void blockFree() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem {
    uint64_t f[2];
};

template <typename T>
struct hkArrayBase {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator& alloc) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            alloc.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase<Elem>;
}   // namespace ns_hkArrayBase_hkDataObject_Value_clearAndDeallocate

// @f4 0x1417e4630  Havok/common/serialize/tagfile/binary/hkBinaryTagfileReader.cpp:63
namespace ns_IntReader_fillBuffer {
struct IntReader {
    int32_t count;
    uint32_t unk04;
    void* source;
    uint8_t* cursor;
    uint8_t* end;
    uint8_t* base;
    int32_t storedCount;
};
void hkIArchive_readArrayGeneric(void*,float*,int,int);

uint8_t IntReader_fillBuffer(IntReader* reader)
{
    int32_t count = reader->count;
    reader->storedCount = count;
    hkIArchive_readArrayGeneric(reader->source, (float*)reader->base, 1, count);
    uint8_t* base = reader->base;
    (&reader->cursor)[0] = base;
    reader->end = base + reader->storedCount;
    uint8_t result = *base;
    reader->cursor = base + 1;
    return result;
}
}   // namespace ns_IntReader_fillBuffer

// @f4 0x1417e4680  Havok/common/base/container/array/hkarray.inl:274
namespace ns_hkArrayBase_hkDataArray_Value_pushBack {
// addr: 0x1417e4680
// src: reasoned


struct TwoQwordEntryArray
{
    hkDataArray_Value* data;
    int32_t size;
    uint32_t capacityBits;
};

void hkArrayUtil_reserveMore(void* lock, void* owner, int size);

void hkArrayBase_hkDataArray_Value_pushBack(TwoQwordEntryArray* array, void* alloc, const hkDataArray_Value* t)
{
    if (array->size == (int32_t)(array->capacityBits & 0x3fffffff))
        hkArrayUtil_reserveMore(alloc, array, 0x10);

    hkDataArray_Value* slot = array->data + array->size;
    if (slot != 0)
        *slot = *t;

    array->size++;
}
}   // namespace ns_hkArrayBase_hkDataArray_Value_pushBack

// @f4 0x1417e46e0  Havok/common/base/container/array/hkarray.inl:274
namespace ns_hkArrayBase_hkDataObject_Value_pushBack {
// addr: 0x1417e46e0
// src: reasoned from disassembly


struct TwoQwordEntryArray
{
    hkDataObject_Value* data;
    int32_t size;
    uint32_t capacityBits;
};

void hkArrayUtil_reserveMore(void* lock, void* owner, int size);

void hkArrayBase_hkDataObject_Value_pushBack(TwoQwordEntryArray* array, void* alloc, const hkDataObject_Value* t)
{
    if (array->size == (int32_t)(array->capacityBits & 0x3fffffff))
        hkArrayUtil_reserveMore(alloc, array, 0x10);

    hkDataObject_Value* slot = array->data + array->size;
    if (slot != 0)
        *slot = *t;

    array->size++;
}
}   // namespace ns_hkArrayBase_hkDataObject_Value_pushBack

// @f4 0x1417e5490  Havok/common/base/container/array/hkarray.inl:310
namespace ns_hkArrayBase_hkDataClass_Cinfo_Member_setSize {
struct Elem {
    uint8_t unk00[24];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    void _setSize(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x1417e5490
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
}   // namespace ns_hkArrayBase_hkDataClass_Cinfo_Member_setSize

// @f4 0x1417e5510  Havok/common/serialize/data/hkDataObject.inl:412
namespace ns_hkDataArray_Value_asArray {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);

int64_t * hkDataArray_Value_asArray(uint64_t *argument1,int64_t *argument2)
{
  int64_t value1;

  value1 = ((Callback2R)(*(uint64_t *)(*(int64_t *)*argument1 + 0xb8)))((uint64_t)((int64_t *)*argument1), (uint64_t)(*(uint32_t *)(argument1 + 1)));
  *argument2 = value1;
  if (value1 != 0) {
    *(short *)(value1 + 8) = *(short *)(value1 + 8) + 1;
    *(int *)(value1 + 0xc) = *(int *)(value1 + 0xc) + 1;
  }
  return argument2;
}
}   // namespace ns_hkDataArray_Value_asArray

// @f4 0x1417e5540  Havok/common/serialize/data/hkDataObject.inl:491
namespace ns_hkDataArray_asStridedBasicArray {
struct hkDataArray;
struct hkDataArrayImpl;

struct hkDataArray
{
    hkDataArrayImpl* m_impl; // +0x0
    void* asStridedBasicArray(void* apArg2);
};

struct hkDataArrayImpl
{
    virtual void vf0();
    virtual void getType();
    virtual void clear();
    virtual void reserve();
    virtual void setSize();
    virtual void getSize();
    virtual void getClass();
    virtual void getWorld();
    virtual void asStridedBasicArray(void*);
};


void* hkDataArray::asStridedBasicArray(void* apArg2)
{
    m_impl->asStridedBasicArray(apArg2);
    return apArg2;
}
}   // namespace ns_hkDataArray_asStridedBasicArray

// @f4 0x1417e5560  Havok/common/serialize/tagfile/binary/hkBinaryTagfileReader.cpp:941
namespace ns_Reader_ForwardReferences_assign {

struct hkDataObject_Value {
    hkDataObjectImpl* m_impl;
    void* m_handle;
};

struct Vtable {
    void* slot00;
    void* slot08;
    void* slot10;
    void* slot18;
    void* slot20;
    void* slot28;
    void* slot30;
    void* slot38;
    void* slot40;
    void* slot48;
    void* slot50;
    void* slot58;
    void* slot60;
    void* slot68;
    void* slot70;
    void* slot78;
    void* slot80;
    void* slot88;
    void* slot90;
    void* slot98;
    void* slotA0;
    void* slotA8;
    void (*unkb0)(void* self, uint32_t value, void* arg);
    void (*unkb8)(void* self, void* data, void* arg);
};

struct Object {
    Vtable* vtable;
};

struct ForwardReferences {
    hkDataArray_Value* m_arrayRefs_m_data;
    uint32_t m_arrayRefs_m_size;
    uint32_t m_arrayRefs_m_capacityAndFlags;
    hkDataObject_Value* m_objectRefs_m_data;
    uint32_t m_objectRefs_m_size;
    uint32_t m_objectRefs_m_capacityAndFlags;
    void assign(void** arg);
};

void ForwardReferences::assign(void** o)
{
    for (int i = 0; i < (int)m_arrayRefs_m_size; ++i) {
        hkDataArray_Value* entry = &m_arrayRefs_m_data[i];
        Object* object = (Object*)entry->m_impl;
        object->vtable->unkb0(object, entry->m_index, *o);
    }

    for (int i = 0; i < (int)m_objectRefs_m_size; ++i) {
        hkDataObject_Value* entry = &m_objectRefs_m_data[i];
        Object* object = (Object*)entry->m_impl;
        object->vtable->unkb8(object, entry->m_handle, *o);
    }
}
}   // namespace ns_Reader_ForwardReferences_assign

// @f4 0x1417e5630  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_unsigned_char_hkContainerTempAllocator_clearAndDeallocate {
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

extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;

void hkArray_unsigned_char_hkContainerTempAllocator_clearAndDeallocate(ByteBuffer* buffer)
{
    int32_t count = buffer->count;
    buffer->field08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff);
        hkMemoryAllocator* allocator = &hkContainerTempAllocator_s_alloc;
        allocator->bufFree(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkArray_unsigned_char_hkContainerTempAllocator_clearAndDeallocate

// @f4 0x1417e5690  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_float_hkContainerTempAllocator_clearAndDeallocate {
// src: PC_PDB_2019 0x140060630 (twin 0x1417e5690)


extern "C" void* hkContainerTempAllocator_s_alloc;

struct Elem {
    uint32_t f;
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerTempAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_float_hkContainerTempAllocator_clearAndDeallocate

// @f4 0x1417e56f0  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_hkDataClassImpl_hkContainerHeapAllocator_clearAndDeallocate {
// src: PC_PDB_2019 0x140060630 (twin 0x1417e56f0)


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
}   // namespace ns_hkArray_hkDataClassImpl_hkContainerHeapAllocator_clearAndDeallocate

// @f4 0x1417e5750  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_hkDataObjectImpl_hkContainerHeapAllocator_clearAndDeallocate {
// src: PC_PDB_2019 0x140060630 (twin 0x1417e5750)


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
}   // namespace ns_hkArray_hkDataObjectImpl_hkContainerHeapAllocator_clearAndDeallocate

// @f4 0x1417e57b0  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hkDataObject_MemberHandle {
// src: PC_PDB_2019 0x140060630 (twin 0x1417e57b0)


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
}   // namespace ns_hkArray_clearAndDeallocate_hkDataObject_MemberHandle

// @f4 0x1417e5810  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hkDataClass_MemberInfo_hkContainerHeapAllocator {
// src: PC_PDB_2019 0x140060630 (twin 0x1417e5810)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void blockFree() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[4];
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
}   // namespace ns_hkArray_clearAndDeallocate_hkDataClass_MemberInfo_hkContainerHeapAllocator

// @f4 0x1417e5870  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_hkDataArray_Value_hkContainerHeapAllocator_clearAndDeallocate {
// src: PC_PDB_2019 0x140060630 (twin 0x1417e5870)


extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[2];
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
}   // namespace ns_hkArray_hkDataArray_Value_hkContainerHeapAllocator_clearAndDeallocate

// @f4 0x1417e58d0  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_hkDataObject_Value_hkContainerHeapAllocator_clearAndDeallocate {
// src: PC_PDB_2019 0x140060630 (twin 0x1417e58d0)


extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[2];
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
}   // namespace ns_hkArray_hkDataObject_Value_hkContainerHeapAllocator_clearAndDeallocate

// @f4 0x1417e59c0  Havok/common/serialize/data/hkDataObject.inl:377
namespace ns_hkDataArray_getClass {
struct Object;
struct hkDataArrayImpl;
struct Object3;

struct Object
{
    hkDataArrayImpl* m0; // +0x0
};

struct hkDataArrayImpl
{
    virtual void vf0();
    virtual void getType();
    virtual void clear();
    virtual void reserve();
    virtual void setSize();
    virtual void getSize();
    virtual void* getClass(void*);
};

struct Object3
{
    void* m0; // +0x0
};


void* hkDataArray_getClass(Object* apArg1, Object3* apArg2)
{
    apArg2->m0 = apArg1->m0->getClass(apArg2);
    return apArg2;
}
}   // namespace ns_hkDataArray_getClass

// @f4 0x1417e5a80  Havok/common/base/container/array/hkarray.h:345
namespace ns_hkArray_hkDataClassImpl_hkContainerHeapAllocator_pushBack {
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
}   // namespace ns_hkArray_hkDataClassImpl_hkContainerHeapAllocator_pushBack

// @f4 0x1417e5ae0  Havok/common/base/container/array/hkarray.h:345
namespace ns_hkArray_hkDataObjectImpl_hkContainerHeapAllocator_pushBack {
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
}   // namespace ns_hkArray_hkDataObjectImpl_hkContainerHeapAllocator_pushBack

// @f4 0x1417e5b40  Havok/common/base/container/array/hkarray.h:345
namespace ns_hkArray_hkDataArray_Value_hkContainerHeapAllocator_pushBack {
struct hkDataArray_Value
{
    uint64_t m_impl;
    uint64_t unknown008;
};

struct Array
{
    hkDataArray_Value* entries;
    int32_t count;
    int32_t capacityAndFlags;
};

extern unsigned char hkContainerHeapAllocator_s_alloc[];

void hkArrayUtil_reserveMore(unsigned char* allocator, Array* array, int entrySize);

void hkArray_hkDataArray_Value_hkContainerHeapAllocator_pushBack(Array* array, const hkDataArray_Value* e)
{
    if (array->count == (array->capacityAndFlags & 0x3fffffff))
        hkArrayUtil_reserveMore(hkContainerHeapAllocator_s_alloc, array, sizeof(hkDataArray_Value));
    hkDataArray_Value* entry = array->entries + array->count;
    if (entry != nullptr)
    {
        entry->m_impl = e->m_impl;
        entry->unknown008 = e->unknown008;
    }
    array->count++;
}
}   // namespace ns_hkArray_hkDataArray_Value_hkContainerHeapAllocator_pushBack

// @f4 0x1417e5ba0  Havok/common/base/container/array/hkarray.h:345
namespace ns_hkArray_hkDataObject_Value_hkContainerHeapAllocator_pushBack {

struct Array
{
    hkDataObject_Value* entries;
    int32_t count;
    int32_t capacityAndFlags;
};

extern unsigned char hkContainerHeapAllocator_s_alloc[];

void hkArrayUtil_reserveMore(unsigned char* allocator, Array* array, int entrySize);

void hkArray_hkDataObject_Value_hkContainerHeapAllocator_pushBack(Array* array, const hkDataObject_Value* e)
{
    if (array->count == (array->capacityAndFlags & 0x3fffffff))
        hkArrayUtil_reserveMore(hkContainerHeapAllocator_s_alloc, array, sizeof(hkDataObject_Value));
    hkDataObject_Value* entry = array->entries + array->count;
    if (entry != nullptr)
    {
        entry->m_impl = e->m_impl;
        entry->m_handle = e->m_handle;
    }
    array->count++;
}
}   // namespace ns_hkArray_hkDataObject_Value_hkContainerHeapAllocator_pushBack

// @f4 0x1417e5c00  Havok/common/base/system/io/iarchive/hkIArchive.inl:27
namespace ns_hkIArchive_read16u {
// Havok archive types. The shared headers do not declare them.
// src: PC_PDB_2019 0x1417e5c00

class hkIArchive
{
public:
    unsigned short read16u();
    void readArrayGeneric(void* array, int elemSize, int arraySize);
};

unsigned short hkIArchive::read16u()
{
    unsigned short t;
    readArrayGeneric(&t, 2, 1);
    return t;
}
}   // namespace ns_hkIArchive_read16u

// @f4 0x1417e5c30  Havok/common/base/system/io/iarchive/hkIArchive.inl:32
namespace ns_hkIArchive_read32 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

class hkIArchive
{
public:
    uint8_t unknown000[0x18];
    uint8_t m_byteSwap;

    void readArrayGeneric(void* data, int count, int elementSize);
public:
    int read32();
};

int hkIArchive::read32()
{
    int t;
    readArrayGeneric(&t, 4, 1);
    return t;
}
}   // namespace ns_hkIArchive_read32

// @f4 0x1417e5c60  Havok/common/base/system/io/iarchive/hkIArchive.inl:17
void hkIArchive_readArrayGeneric(void*, void*, int, int);

int hkIArchive_read8u(void* apArg1)
{
    unsigned char tmp;
    hkIArchive_readArrayGeneric(apArg1, &tmp, 1, 1);
    return tmp;
}

// @f4 0x1417e63b0  Havok/common/serialize/tagfile/binary/hkBinaryTagfileReader.cpp:290
struct HkArrU8 {
    uint8_t* data;
    int32_t size;
    uint32_t capAndFlags;
};

struct HkResult_17E63B0 {
    int32_t e;
};

struct BitStream_17E63B0 {
    uint8_t unk0[8];
    uint8_t reader8;
};

extern "C" {
    extern uint8_t hkContainerHeapAllocator_s_alloc;
    void hkArrayUtil_reserve(HkResult_17E63B0* res, void* alloc, HkArrU8* arr, int32_t newCap, int32_t elemSize);
    void hkIArchive_readArrayGeneric(void* reader, uint8_t* buf, int32_t elemSize, int32_t count);
}

// src: PC_PDB_2019 0x1417e63b0
void ReadBits17E63B0(BitStream_17E63B0* bs, int32_t numBits, HkArrU8* out) {
    int32_t aligned = (numBits + 7) & ~7;
    int32_t numBytes = aligned / 8;
    int32_t cap = (int32_t)(out->capAndFlags & 0x3fffffffU);
    if (cap < aligned) {
        int32_t doubled = cap * 2;
        int32_t req = (aligned < doubled) ? doubled : aligned;
        HkResult_17E63B0 res;
        hkArrayUtil_reserve(&res, &hkContainerHeapAllocator_s_alloc, out, req, 1);
    }
    uint8_t buf[64];
    out->size = aligned;
    hkIArchive_readArrayGeneric(&bs->reader8, buf, 1, numBytes);
    for (int64_t i = 0; i < numBytes; ++i) {
        uint32_t b = buf[i];
        out->data[i * 8 + 0] = b & 1;
        b >>= 1;
        out->data[i * 8 + 1] = b & 1;
        b >>= 1;
        out->data[i * 8 + 2] = b & 1;
        b >>= 1;
        out->data[i * 8 + 3] = b & 1;
        b >>= 1;
        out->data[i * 8 + 4] = b & 1;
        b >>= 1;
        out->data[i * 8 + 5] = b & 1;
        b >>= 1;
        out->data[i * 8 + 6] = b & 1;
        b >>= 1;
        out->data[i * 8 + 7] = b & 1;
    }
    int32_t cap2 = (int32_t)(out->capAndFlags & 0x3fffffffU);
    if (cap2 < numBits) {
        int32_t doubled2 = cap2 * 2;
        int32_t req2 = (numBits < doubled2) ? doubled2 : numBits;
        HkResult_17E63B0 res2;
        hkArrayUtil_reserve(&res2, &hkContainerHeapAllocator_s_alloc, out, req2, 1);
    }
    out->size = numBits;
}

// @f4 0x1417e6930  Havok/common/base/system/io/iarchive/hkIArchive.inl:52
namespace ns_hkIArchive_readFloat32 {
class hkIArchive;
void hkIArchive_readArrayGeneric(void* owner, float* out, int count, int flags);

float hkIArchive_readFloat32(hkIArchive* owner)
{
    float t;
    hkIArchive_readArrayGeneric(owner, &t, 4, 1);
    return t;
}
}   // namespace ns_hkIArchive_readFloat32

// @f4 0x1417e6960  Havok/common/serialize/tagfile/binary/hkBinaryTagfileReader.cpp:285
namespace ns_Reader_readFloat {
void hkIArchive_readArrayGeneric(void* owner, float* out, int count, int stride);

float Reader_readFloat(void* owner)
{
    float value;
    hkIArchive_readArrayGeneric((char*)owner + 8, &value, 4, 1);
    return value;
}
}   // namespace ns_Reader_readFloat

// @f4 0x1417e6df0  Havok/common/serialize/tagfile/binary/hkBinaryTagfileReader.cpp:220
namespace ns_Reader_readInt64 {
class hkIArchive {
public:
    void readArrayGeneric(void* buf, int elemsize, int nelem);
    void* m_streamReader;
};

namespace {
class Reader {
public:
    uint8_t read8u() {
        uint8_t b;
        m_archive.readArrayGeneric(&b, 1, 1);
        return b;
    }
    uint64_t readInt64();
    void* m_unk00;
    hkIArchive m_archive;   // 08
};

// src: PC_PDB_2019 0x1417e6df0
uint64_t Reader::readInt64() {
    uint8_t b = read8u();
    uint64_t value = (static_cast<uint64_t>(b) & ~0x80ull) >> 1;
    int negative = b & 1;
    int shift = 6;
    while (b & 0x80) {
        b = read8u();
        value |= (static_cast<uint64_t>(b) & ~0x80ull) << shift;
        shift += 7;
    }
    if (negative)
        value = 0 - value;
    return value;
}
}

uint64_t (Reader::*ForceEmit)() = &Reader::readInt64;
}   // namespace ns_Reader_readInt64

// @f4 0x1417e6ea0  Havok/common/serialize/tagfile/binary/hkBinaryTagfileReader.cpp:77
namespace ns_IntReader_readInt {
// src: PC_PDB_2019 0x1417e6ea0
// int `anonymous namespace'::IntReader::readInt() (Havok/Common/Serialize/Tagfile/Binary/hkBinaryTagfileReader.cpp):
// reads one variable-length integer (sign in bit 0, 6 bits in the first byte, 7 per continuation byte) from a
// buffered archive.

typedef unsigned char hkUint8;
typedef unsigned int hkUint32;


// src: PC_PDB_2019 (hkIArchive, reduced)
class hkIArchive
{
public:
    void readArrayGeneric(void* buf, int elemsize, int nelem);
};

namespace
{
    // src: PC_PDB_2019
    struct IntReader
    {
        int readInt();

        hkUint8 readByte()
        {
            if (m_cur < m_end)
                return *m_cur++;
            m_buffer.setSizeUnchecked(m_numLeft);
            m_archive->readArrayGeneric(m_buffer.begin(), 1, m_numLeft);
            m_cur = m_buffer.begin();
            m_end = m_buffer.end();
            return *m_cur++;
        }

        int m_numLeft;              // 00: integers still to read; each takes at least one byte
        hkIArchive* m_archive;      // 08
        hkUint8* m_cur;             // 10
        hkUint8* m_end;             // 18
        hkArray<hkUint8> m_buffer;  // 20
    };

    int IntReader::readInt()
    {
        hkUint32 b = readByte();
        int neg = b & 1;
        hkUint32 u = (b & ~0x80) >> 1;
        int shift = 6;
        while (b & 0x80) {
            b = readByte();
            u |= (b & ~0x80) << shift;
            shift += 7;
        }
        m_numLeft -= 1;
        return neg ? -int(u) : int(u);
    }
}
}   // namespace ns_IntReader_readInt

// @f4 0x1417e7c80  Havok/common/serialize/tagfile/binary/hkBinaryTagfileReader.cpp:268
namespace ns_Reader_readString {
class hkIArchive {
public:
    char pad[0x40];
    void readArrayGeneric(void* array, int elemSize, int count);
    int readRaw(void* buf, int nbytes);
};

struct Reader {
    char pad[8];
    hkIArchive m_ar;
    hkArray<char*> m_strings;

    const char* Reader_readString();
};

const char* Reader::Reader_readString() {
    hkUint8 b;
    m_ar.readArrayGeneric(&b, 1, 1);
    int neg = b & 1;
    hkUint32 uval = ((hkUint32)b & ~0x80u) >> 1;
    int shift = 6;
    if (b & 0x80) {
        hkUint8 b2;
        do {
            m_ar.readArrayGeneric(&b2, 1, 1);
            uval |= ((hkUint32)b2 & ~0x80u) << shift;
            shift += 7;
        } while (b2 & 0x80);
    }
    int val = neg ? -(int)uval : (int)uval;
    if (val > 0) {
        char* s = (char*)hkMemoryRouter::easyAlloc(hkMemoryRouter::getInstance().heap(), val + 1);
        m_ar.readRaw(s, val);
        s[val] = 0;
        m_strings.pushBack(s);
        return s;
    } else {
        return m_strings[-val];
    }
}
}   // namespace ns_Reader_readString

// @f4 0x1417e7da0  Havok/common/serialize/tagfile/binary/hkBinaryTagfileReader.cpp:73
namespace ns_IntReader_readUint8 {
class hkIArchive {
public:
    void readArrayGeneric(void* buffer, int count, int size);
};

struct hkByteArray {
    uint8_t* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;

    uint8_t* begin() {
        return m_data;
    }

    uint8_t* end() {
        return m_data + m_size;
    }

    void setSizeUnchecked(int32_t size) {
        m_size = size;
    }
};

struct IntReader {
    int32_t blockSize;
    hkIArchive* archive;
    uint8_t* current;
    uint8_t* end;
    hkByteArray buf;

    uint8_t readUint8();
};

uint8_t IntReader::readUint8() {
    if (current < end) {
        return *current++;
    }
    buf.setSizeUnchecked(blockSize);
    archive->readArrayGeneric(buf.begin(), 1, blockSize);
    current = buf.begin();
    end = buf.end();
    return *current++;
}
}   // namespace ns_IntReader_readUint8

// @f4 0x1417e7e10  Havok/common/serialize/tagfile/binary/hkBinaryTagfileReader.cpp:937
namespace ns_Reader_ForwardReferences_remember_hkDataArray_Value {
struct hkDataArray_Value
{
    uint64_t m_impl;
    uint64_t unknown008;
};

struct ForwardReferences
{
    hkDataArray_Value* m_arrayRefs_m_data;
    int32_t m_arrayRefs_m_size;
    int32_t m_arrayRefs_m_capacityAndFlags;
    void remember(const hkDataArray_Value* source);
};

extern unsigned char hkContainerHeapAllocator_s_alloc[];

void hkArrayUtil_reserveMore(unsigned char* allocator, ForwardReferences* array, int entrySize);

void ForwardReferences::remember(const hkDataArray_Value* value)
{
    if (m_arrayRefs_m_size == (m_arrayRefs_m_capacityAndFlags & 0x3fffffff))
        hkArrayUtil_reserveMore(hkContainerHeapAllocator_s_alloc, this, sizeof(hkDataArray_Value));
    hkDataArray_Value* entry = m_arrayRefs_m_data + m_arrayRefs_m_size;
    if (entry != nullptr)
    {
        entry->m_impl = value->m_impl;
        entry->unknown008 = value->unknown008;
    }
    m_arrayRefs_m_size++;
}
}   // namespace ns_Reader_ForwardReferences_remember_hkDataArray_Value

// @f4 0x1417e7e70  Havok/common/serialize/tagfile/binary/hkBinaryTagfileReader.cpp:933
namespace ns_Reader_ForwardReferences_remember_hkDataObject_Value {
struct QwordArray;

struct hkDataObject_Value
{
    uint64_t m_impl;
    uint64_t m_handle;
};

struct PairArray
{
    hkDataObject_Value* data;
    int32_t size;
    uint32_t capacityBits;
};

struct ForwardReferences
{
    uint64_t m_arrayRefs_m_data;
    uint64_t unk08;
    PairArray m_objectRefs;
    void remember(const hkDataObject_Value* entry);
};

extern char hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserveMore(void*,QwordArray*,uint32_t);

void ForwardReferences::remember(const hkDataObject_Value* value)
{
    PairArray* array = &m_objectRefs;

    if (array->size == (int32_t)(array->capacityBits & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, (QwordArray*)array, 0x10);

    hkDataObject_Value* slot = array->data + array->size;
    if (slot != 0)
        *slot = *value;

    array->size++;
}
}   // namespace ns_Reader_ForwardReferences_remember_hkDataObject_Value

// @f4 0x1417e7ee0  Havok/common/base/container/array/hkarray.h:346
namespace ns_hkArray_unsigned_char_hkContainerTempAllocator_reserve {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator hkContainerTempAllocator_s_alloc;
struct LocalAlloc {
    static hkMemoryAllocator& get() { return hkContainerTempAllocator_s_alloc; }
};
struct Elem {
    uint8_t unk00[1];
};
template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    hkResult reserve(int n);
};

// src: PC_PDB_2019 0x1417e7ee0
template <>
hkResult hkArray<Elem, LocalAlloc>::reserve(int size) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < size) {
        int cap2 = 2 * cap;
        int newCap = (size < cap2) ? cap2 : size;
        return hkArrayUtil::_reserve(LocalAlloc::get(), this, newCap, static_cast<int>(sizeof(Elem)));
    }
    return hkResult(0);
}
}   // namespace ns_hkArray_unsigned_char_hkContainerTempAllocator_reserve

// @f4 0x1417e7f70  Havok/common/base/container/array/hkarray.h:348
namespace ns_hkArray_unsigned_char_hkContainerTempAllocator_setSize_hkBinaryTagfileReader {
class hkMemoryAllocator {};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator hkContainerTempAllocator_s_alloc;
struct LocalAlloc {
    static hkMemoryAllocator& get() { return hkContainerTempAllocator_s_alloc; }
};
struct Elem {
    uint8_t unk00[1];
};
template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    void setSize(int n);
};

// src: PC_PDB_2019 0x1417e7f70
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
}   // namespace ns_hkArray_unsigned_char_hkContainerTempAllocator_setSize_hkBinaryTagfileReader

// @f4 0x1417e7fd0  Havok/common/base/container/array/hkarray.h:348
namespace ns_hkArray_float_hkContainerTempAllocator_setSize {
class hkMemoryAllocator {};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator hkContainerTempAllocator_s_alloc;
struct LocalAlloc {
    static hkMemoryAllocator& get() { return hkContainerTempAllocator_s_alloc; }
};
struct Elem {
    uint8_t unk00[4];
};
template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    void setSize(int n);
};

// src: PC_PDB_2019 0x1417e7fd0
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
}   // namespace ns_hkArray_float_hkContainerTempAllocator_setSize

// @f4 0x1417e8030  Havok/common/base/container/array/hkarray.h:348
namespace ns_hkArray_hkDataClass_Cinfo_Member_hkContainerHeapAllocator_setSize {
class hkMemoryAllocator {};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
struct LocalAlloc {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};
struct Elem {
    uint8_t unk00[24];
};
template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    void setSize(int n);
};

// src: PC_PDB_2019 0x1417e8030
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
}   // namespace ns_hkArray_hkDataClass_Cinfo_Member_hkContainerHeapAllocator_setSize

// @f4 0x1417e8160  Havok/common/serialize/data/hkDataObject.inl:486
namespace ns_hkDataArray_swizzleObjectMember {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);

int64_t * hkDataArray_swizzleObjectMember(uint64_t *argument1,int64_t *argument2,uint64_t name)
{
  int64_t value1;

  value1 = ((Callback2R)(*(uint64_t *)(*(int64_t *)*argument1 + 0x50)))((uint64_t)((int64_t *)*argument1), (uint64_t)(name));
  *argument2 = value1;
  if (value1 != 0) {
    *(short *)(value1 + 8) = *(short *)(value1 + 8) + 1;
    *(int *)(value1 + 0xc) = *(int *)(value1 + 0xc) + 1;
  }
  return argument2;
}
}   // namespace ns_hkDataArray_swizzleObjectMember
