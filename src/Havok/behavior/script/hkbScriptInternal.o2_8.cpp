// Functions of Havok/behavior/script/hkbScriptInternal in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <emmintrin.h>

// @f4 0x141a1d050  Havok/script/vm/virtualmachine/kstable/table.cpp:1360
extern void hkbInternal_hks_MemoryManager_release(uint64_t, uint64_t, uint64_t, uint64_t);
extern uint64_t hkbInternal_hks_getMemoryNoHeader(uint64_t, uint64_t, uint64_t);

void hkbInternal_hks_HashTable_growArray(int64_t self,int64_t s,uint32_t arraySize)
{
  uint32_t value1;
  uint64_t value2;
  uint64_t memoryNoHeader;
  int64_t value4;

  value1 = *(uint32_t *)(self + 0x30);
  value2 = *(uint64_t *)(self + 0x28);
  memoryNoHeader = hkbInternal_hks_getMemoryNoHeader((uint64_t)(s), (uint64_t)((uint64_t)arraySize << 4), (uint64_t)(2));
  *(uint64_t *)(self + 0x28) = memoryNoHeader;
  *(uint32_t *)(self + 0x30) = arraySize;
  memset((void *)(memoryNoHeader), (int)(0), (size_t)((uint64_t)arraySize << 4));
  value4 = (uint64_t)value1 << 4;
  memcpy((void *)(*(uint64_t *)(self + 0x28)), (const void *)(value2), (size_t)(value4));
  if (value1 != 0) {
    hkbInternal_hks_MemoryManager_release((uint64_t)(*(uint64_t *)(s + 0x10)), (uint64_t)(value2), (uint64_t)(value4), (uint64_t)(2));
  }
  return;
}

// @f4 0x141a1d100  Havok/script/vm/virtualmachine/kstable/table.cpp:943
namespace ns_hkbInternal_hks_HashTable_getNextArray {
namespace hkbInternal {

union HksValue {
    void* ptr;
    float number;
    uint64_t raw;
};

struct HksObject {
    unsigned int t;
    HksValue v;
};

namespace hks {

struct Metatable;
struct Node;

struct HashTable {
    uint8_t pad00[16];
    Metatable* m_meta;
    unsigned int m_version;
    unsigned int m_mask;
    Node* m_hashPart;
    HksObject* m_arrayPart;
    unsigned int m_arraySize;
    uint8_t pad34[4];
    Node* m_freeNode;
    Node* m_lastNode;

    HksObject hkbInternal_hks_HashTable_searchTableForNext(Node* node, HksObject* key) const;
    HksObject hkbInternal_hks_HashTable_getNextArray(HksObject* key) const;
};

}
}

// src: PC_PDB_2019 0x141a1d100
hkbInternal::HksObject hkbInternal::hks::HashTable::hkbInternal_hks_HashTable_getNextArray(hkbInternal::HksObject* key) const
{
    unsigned int index;
    if ((key->t & 0xF) == 0)
        index = 0;
    else
        index = (unsigned int)(int)key->v.number;

    unsigned int size = m_arraySize;
    unsigned __int64 wideIndex = index;
    if (wideIndex == index && index < size)
    {
        const HksObject* p = m_arrayPart + wideIndex;
        do
        {
            __m128 entry = _mm_loadu_ps((const float*)p);
            if ((_mm_cvtsi128_si32(_mm_castps_si128(entry)) & 0xf) != 0)
                break;
            ++index;
            ++p;
        } while (index < size);
    }

    if (index == size)
        return hkbInternal_hks_HashTable_searchTableForNext(m_lastNode, key);

    key->t = 3;
    key->v.number = (float)(int64_t)(index + 1);
    return m_arrayPart[index];
}
}   // namespace ns_hkbInternal_hks_HashTable_getNextArray

// @f4 0x141a1d1b0  Havok/script/vm/virtualmachine/kstable/table.cpp:880
namespace ns_hkbInternal_hks_HashTable_getNextHash {
extern uint64_t hkbInternal_hks_NilValue;
extern uint64_t hkbInternal_hks_NilValue_v_cClosure;

struct Node {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

struct HashTable {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t unk18;
    uint32_t count;
    Node* nodes;
};

struct Result {
    uint64_t value0;
    uint64_t value1;
};

Node* hkbInternal_hks_HashTable_findKeyPosition(HashTable* container, void* key);
void hkbInternal_hks_HashTable_searchTableForNext(HashTable* container, Result* result, void* item, void* key);

Result* hkbInternal_hks_HashTable_getNextHash(HashTable* container, Result* result, void* key)
{
    Node* found = hkbInternal_hks_HashTable_findKeyPosition(container, key);
    if (found)
    {
        uint32_t count = container->count;
        Node* nodes = container->nodes;
        int64_t index = found - nodes;
        uint32_t nextCount = count + 1;
        int64_t total = index + nextCount;
        void** slot = (void**)((char*)nodes - total * 8);
        void* item = slot[-1];
        hkbInternal_hks_HashTable_searchTableForNext(container, result, item, key);
    }
    else
    {
        result->value0 = hkbInternal_hks_NilValue;
        result->value1 = hkbInternal_hks_NilValue_v_cClosure;
    }
    return result;
}
}   // namespace ns_hkbInternal_hks_HashTable_getNextHash

// @f4 0x141a1d250  Havok/script/vm/virtualmachine/kstable/table.cpp:900
namespace ns_hkbInternal_hks_HashTable_searchTableForNext {
// src: PC_PDB_2019 0x141a1d250
// Real name: hkbInternal::hks::HashTable::searchTableForNext

namespace hkbInternal {
    struct HksObject {
        union {
            struct {
                int m_type;
                int m_subtype;
                float m_number;
            };
            uint64_t m_raw[2];
        };
    };

    namespace hks {
        struct ChunkHeader { char pad0[16]; };
        class Metatable;

        class HashTable : public ChunkHeader {
        public:
            Metatable* m_meta;
            unsigned int m_version;
            unsigned int m_mask;
            class Node;
            Node* m_hashPart;
            HksObject* m_arrayPart;
            unsigned int m_arraySize;
            Node* m_freeNode;
            Node* m_lastNode;

            class Node {
            public:
                HksObject m_key;
                HksObject m_value;
            };

        protected:
            HksObject searchTableForNext(Node* startNode, HksObject* key) const;
        };
    }
}

extern "C" hkbInternal::HksObject hkbInternal_hks_NilValue;

namespace hkbInternal {
    namespace hks {

        HksObject HashTable::searchTableForNext(Node* startNode, HksObject* key) const
        {
            Node* hashPart = m_hashPart;
            if (!hashPart || !startNode) return hkbInternal_hks_NilValue;
            Node* node = startNode;
            while (node) {
                __m128i vx; memcpy(&vx, &node->m_value, 16);
                unsigned int ty = (unsigned int)_mm_cvtsi128_si32(vx);
                if ((ty & 0xf) != 0) {
                    _mm_storeu_ps((float*)key, _mm_loadu_ps((float const*)&node->m_key));
                    return node->m_value;
                }
                ptrdiff_t index = node - hashPart;
                unsigned int maskPlusOne = m_mask + 1;
                node = *(Node**)((char*)hashPart - (index + maskPlusOne) * sizeof(Node*) - sizeof(Node*));
            }
            return hkbInternal_hks_NilValue;
        }
    }
}
}   // namespace ns_hkbInternal_hks_HashTable_searchTableForNext

// @f4 0x141a1d2d0  Havok/script/vm/virtualmachine/kstable/table.cpp:79
struct Header {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t unk18;
    uint32_t count;
};

void* hkbInternal_hks_HashTable_hashPartAllocationToNodes(const Header* header, char* base)
{
    uint32_t index = header->count + 1;
    return base + (uint64_t)(index * 3) * 8;
}

// @f4 0x141a1d2f0  Havok/script/vm/virtualmachine/kstable/table.cpp:93
namespace ns_hkbInternal_hks_HashTable_hashNodesToAllocation {
// src: PC_PDB_2019 0x141a1d2f0

namespace hkbInternal
{
namespace hks
{

// One entry of the hash part: 24 bytes of key and value that the count steps
// over when the table is converted to its allocation block.
class Node
{
public:
    unsigned char m_keyValue[24];
};

class HashTable
{
public:
    static void* hashNodesToAllocation(Node* nodes, unsigned int nodesSize);
};

void* HashTable::hashNodesToAllocation(Node* nodes, unsigned int nodesSize)
{
    return (uintptr_t*)nodes - nodesSize * 3;
}

} // namespace hks
} // namespace hkbInternal
}   // namespace ns_hkbInternal_hks_HashTable_hashNodesToAllocation

// @f4 0x141a1d3c0  Havok/script/vm/virtualmachine/kstable/table.cpp:1671
namespace ns_hkbInternal_hks_HashTable_insertValueIntoArrayPart {
// src: PC_PDB_2019 0x141a1d3c0
namespace hkbInternal {
struct lua_State;
struct HksObject { unsigned int t; unsigned long long v; };
namespace hks {
class ChunkHeader { public: char pad[0x10]; };
class GenericChunkHeader { public: char pad[0x10]; };
struct GarbageCollector {
  char pad[0x60]; int m_state;
  void writeBarrier(const GenericChunkHeader* h, const HksObject* v);
};
struct HksGlobal { char pad[0x58]; GarbageCollector m_gc; };
}
struct lua_State : public hks::ChunkHeader { hks::HksGlobal* m_global; };
namespace hks {
class HashTable : public ChunkHeader { public:
  char pad2[0x18]; HksObject* m_arrayPart;
  void setArraySize(lua_State* s, unsigned int n);
  void insertValueIntoArrayPart(lua_State* s, int luaArrayIndex, const HksObject* value);
};
void HashTable::insertValueIntoArrayPart(lua_State* s, int luaArrayIndex, const HksObject* value)
{
  unsigned int n = luaArrayIndex;
  setArraySize(s, n);
  HksObject* slot = &m_arrayPart[n - 1];
  *slot = *value;
  GarbageCollector* gc = &s->m_global->m_gc;
  if (gc->m_state == 1)
    gc->writeBarrier((const GenericChunkHeader*)this, value);
}
}
}
}   // namespace ns_hkbInternal_hks_HashTable_insertValueIntoArrayPart

// @f4 0x141a1d440  Havok/script/vm/virtualmachine/kstable/table.cpp:1682
namespace ns_hkbInternal_hks_HashTable_getValueFromArrayPart {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace hkbInternal {
namespace hks {

struct HksObject
{
    uint32_t unknown000;
    uint8_t unknown004[4];
    uint64_t unknown008;
};

struct HashTable
{
    uint8_t unknown000[0x28];
    HksObject* array;
    uint32_t count;
    HksObject getValueFromArrayPart(int index);
};

}
}

hkbInternal::hks::HksObject hkbInternal::hks::HashTable::getValueFromArrayPart(int luaArrayIndex)
{
    uint32_t slot = (uint32_t)--luaArrayIndex;
    if (slot < count)
    {
        return array[slot];
    }
    else
    {
        HksObject nilObject;
        nilObject.unknown000 = 0;
        return nilObject;
    }
}
}   // namespace ns_hkbInternal_hks_HashTable_getValueFromArrayPart

// @f4 0x141a1d4a0  Havok/script/vm/virtualmachine/compiler/BytecodeWriter.cpp:140
namespace ns_hkbInternal_hks_BytecodeWriter_ctor {
namespace hkbInternal
{
namespace hks
{
struct lua_State;
struct HashTable;
struct HksGlobal_a1d4a0
{
    char pad[0x5a0];
    int swapMode;
};
struct LuaStateData
{
    char pad[0x10];
    HksGlobal_a1d4a0* m_global;
};
}

enum HksBytecodeStrippingLevel
{
    HKS_BYTECODE_STRIPPING_NONE = 0
};

namespace hks
{
extern "C" HashTable* hkbInternal_hks_HashTable_Create(lua_State* state, unsigned int a, unsigned int b);

class BytecodeWriter
{
 public:
    BytecodeWriter(lua_State* state, int (*writer)(lua_State*, void const*, unsigned __int64, void*), void* writerData, HksBytecodeStrippingLevel strippingLevel, BytecodeWriter* gcPrevious);

 private:
    lua_State* m_state;
    int (*m_writer)(lua_State*, void const*, unsigned __int64, void*);
    void* m_writerData;
    int m_stripLevel;
    int m_swapEndian;
    int m_status;
    char pad28[4];
    HashTable* m_prototypesTable;
    int m_seenPrototypes;
    char pad34[4];
    BytecodeWriter* m_gcPrev;
    unsigned __int64 m_offset;
};

// src: PC_PDB_2019 0x141a1d4a0
BytecodeWriter::BytecodeWriter(lua_State* state, int (*writer)(lua_State*, void const*, unsigned __int64, void*), void* writerData, HksBytecodeStrippingLevel strippingLevel, BytecodeWriter* gcPrevious)
{
    m_state = state;
    m_writer = writer;
    m_stripLevel = strippingLevel;
    m_writerData = writerData;
    m_swapEndian = 0;
    m_status = 0;
    m_seenPrototypes = 0;
    m_gcPrev = gcPrevious;
    m_offset = 0;
    m_prototypesTable = hkbInternal_hks_HashTable_Create(state, 0, 0);
    if (reinterpret_cast<LuaStateData*>(m_state)->m_global->swapMode == 1)
        m_swapEndian = 1;
}
}
}
}   // namespace ns_hkbInternal_hks_BytecodeWriter_ctor

// @f4 0x141a1d510  Havok/script/vm/virtualmachine/compiler/BytecodeWriter.cpp:462
namespace ns_hkbInternal_hks_BytecodeWriter_dumpFunction {
struct BytecodeWriter;
struct Method;

struct BytecodeWriter
{
    void* m0; // +0x0
    uint8_t pad8[0x18];
    int m20; // +0x20
    uint8_t pad24[0x4];
    void* m28; // +0x28
    int m30; // +0x30
    int dumpFunction(Method* apArg2);
};

struct Method
{
    uint8_t pad0[0x10];
    unsigned short m10; // +0x10
};

void hkbInternal_hks_StructProto_dumpPrototypes(void*, void*, void*, int);
void hkbInternal_hksi_luaL_error(void*, const char*);
void hkbInternal_hks_BytecodeWriter_dumpHeader(void*, void*);
void hkbInternal_hks_BytecodeWriter_dumpMethod(void*, void*, int);

int BytecodeWriter::dumpFunction(Method* fun)
{
    hkbInternal_hks_BytecodeWriter_dumpHeader(this, fun);
    hkbInternal_hks_BytecodeWriter_dumpMethod(this, fun, 0);
    if (m30 != 0)
    {
        if (fun->m10 > 0)
        {
            hkbInternal_hksi_luaL_error(m0, "Attempt to dump a function that uses structures, and references upvalues outside its scope is not supported.");
        }
    }
    hkbInternal_hks_StructProto_dumpPrototypes(m0, m28, this, m30);
    return m20;
}
}   // namespace ns_hkbInternal_hks_BytecodeWriter_dumpFunction

// @f4 0x141a1d580  Havok/script/vm/virtualmachine/compiler/BytecodeWriter.cpp:493
// An object whose 8-byte field at offset 0x28 is read and returned.
struct Word28Holder
{
    uint64_t unk00; // 000
    uint64_t unk08; // 008
    uint64_t unk10; // 010
    uint64_t unk18; // 018
    uint64_t unk20; // 020
    uint64_t unk28; // 028
};

uint64_t hkbInternal_hks_BytecodeWriter_getGcTable(Word28Holder* object)
{
    return object->unk28;
}

// @f4 0x141a1d590  Havok/script/vm/virtualmachine/compiler/BytecodeWriter.cpp:499
struct Obj
{
    char pad[56];
    void* f;
    void* hkbInternal_hks_BytecodeWriter_getGcPrev();
};

void* Obj::hkbInternal_hks_BytecodeWriter_getGcPrev()
{
    return f;
}

// @f4 0x141a1d5a0  Havok/script/vm/virtualmachine/compiler/BytecodeWriter.cpp:160
extern void hkbInternal_hks_BytecodeWriter_dumpBlock(uint64_t, uint64_t, uint64_t);

void hkbInternal_hks_BytecodeWriter_dumpChar(uint64_t self,uint8_t x)
{

  hkbInternal_hks_BytecodeWriter_dumpBlock((uint64_t)(self), (uint64_t)(&x), (uint64_t)(1));
  return;
}

// @f4 0x141a1d5d0  Havok/script/vm/virtualmachine/compiler/BytecodeWriter.cpp:164
namespace ns_hkbInternal_hks_BytecodeWriter_dumpInt {
struct Object;
namespace hkbInternal { namespace hks {

static void endianSwap(Object* o, void* p)
{
    unsigned char* b = (unsigned char*)o;
    unsigned __int64 n = (unsigned __int64)p;
    if (n <= 1) {
        return;
    }
    unsigned char* lo = b;
    unsigned char* hi = b + n - 1;
    if (b[0] == 1) {
        while (lo < hi) { unsigned char t = *lo; *lo++ = *hi; *hi-- = t; }
    } else if (b[0] == 2) {
        while (lo < hi) { unsigned char t = *lo; *lo++ = *hi; *hi-- = t; }
    } else if (b[0] == 3) {
        while (lo < hi) { unsigned char t = *lo; *lo++ = *hi; *hi-- = t; }
    } else if (b[0] == 4) {
        while (lo < hi) { unsigned char t = *lo; *lo++ = *hi; *hi-- = t; }
    } else if (b[0] == 5) {
        while (lo < hi) { unsigned char t = *lo; *lo++ = *hi; *hi-- = t; }
    } else if (b[0] == 6) {
        while (lo < hi) { unsigned char t = *lo; *lo++ = *hi; *hi-- = t; }
    } else if (b[0] == 7) {
        while (lo < hi) { unsigned char t = *lo; *lo++ = *hi; *hi-- = t; }
    } else if (b[0] == 8) {
        while (lo < hi) { unsigned char t = *lo; *lo++ = *hi; *hi-- = t; }
    } else {
        while (lo < hi) { unsigned char t = *lo; *lo++ = *hi; *hi-- = t; }
    }
}

template <typename T>
inline T swapEndian(T v)
{
    endianSwap((Object*)&v, (void*)sizeof(T));
    return v;
}

class BytecodeWriter {
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t unk18;
    int m_swapEndian;
protected:
    void dumpInt(int x);
    void dumpBlock(const void* data, unsigned __int64 size);
    template <typename T>
    inline void dumpValue(T val)
    {
        dumpBlock(&val, sizeof(T));
    }
};

// src: PC_PDB_2019 0x141a1d5d0
void BytecodeWriter::dumpInt(int x)
{
    dumpValue(m_swapEndian ? swapEndian(x) : x);
}
}}
}   // namespace ns_hkbInternal_hks_BytecodeWriter_dumpInt

// @f4 0x141a1d620  Havok/script/vm/virtualmachine/compiler/BytecodeWriter.cpp:169
namespace ns_hkbInternal_hks_BytecodeWriter_dumpUint64 {
struct Object;
namespace hkbInternal { namespace hks {

static void endianSwap(Object* o, void* p)
{
    unsigned char* b = (unsigned char*)o;
    unsigned __int64 n = (unsigned __int64)p;
    if (n <= 1) {
        return;
    }
    unsigned char* lo = b;
    unsigned char* hi = b + n - 1;
    if (b[0] == 1) {
        while (lo < hi) { unsigned char t = *lo; *lo++ = *hi; *hi-- = t; }
    } else if (b[0] == 2) {
        while (lo < hi) { unsigned char t = *lo; *lo++ = *hi; *hi-- = t; }
    } else if (b[0] == 3) {
        while (lo < hi) { unsigned char t = *lo; *lo++ = *hi; *hi-- = t; }
    } else if (b[0] == 4) {
        while (lo < hi) { unsigned char t = *lo; *lo++ = *hi; *hi-- = t; }
    } else if (b[0] == 5) {
        while (lo < hi) { unsigned char t = *lo; *lo++ = *hi; *hi-- = t; }
    } else if (b[0] == 6) {
        while (lo < hi) { unsigned char t = *lo; *lo++ = *hi; *hi-- = t; }
    } else if (b[0] == 7) {
        while (lo < hi) { unsigned char t = *lo; *lo++ = *hi; *hi-- = t; }
    } else if (b[0] == 8) {
        while (lo < hi) { unsigned char t = *lo; *lo++ = *hi; *hi-- = t; }
    } else {
        while (lo < hi) { unsigned char t = *lo; *lo++ = *hi; *hi-- = t; }
    }
}

template <typename T>
inline T swapEndian(T v)
{
    endianSwap((Object*)&v, (void*)sizeof(T));
    return v;
}

class BytecodeWriter {
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t unk18;
    int m_swapEndian;
protected:
    void dumpUint64(unsigned __int64 x);
    void dumpBlock(const void* data, unsigned __int64 size);
    template <typename T>
    inline void dumpValue(T val)
    {
        dumpBlock(&val, sizeof(T));
    }
};

// src: PC_PDB_2019 0x141a1d620
void BytecodeWriter::dumpUint64(unsigned __int64 x)
{
    dumpValue(m_swapEndian ? swapEndian(x) : x);
}
}}
}   // namespace ns_hkbInternal_hks_BytecodeWriter_dumpUint64

// @f4 0x141a1d670  Havok/script/vm/virtualmachine/compiler/BytecodeWriter.cpp:174
namespace ns_hkbInternal_hks_BytecodeWriter_dumpNumber {
struct Object;
namespace hkbInternal { namespace hks {

static void endianSwap(Object* o, void* p)
{
    unsigned char* b = (unsigned char*)o;
    unsigned __int64 n = (unsigned __int64)p;
    if (n <= 1) {
        return;
    }
    unsigned char* lo = b;
    unsigned char* hi = b + n - 1;
    if (b[0] == 1) {
        while (lo < hi) { unsigned char t = *lo; *lo++ = *hi; *hi-- = t; }
    } else if (b[0] == 2) {
        while (lo < hi) { unsigned char t = *lo; *lo++ = *hi; *hi-- = t; }
    } else if (b[0] == 3) {
        while (lo < hi) { unsigned char t = *lo; *lo++ = *hi; *hi-- = t; }
    } else if (b[0] == 4) {
        while (lo < hi) { unsigned char t = *lo; *lo++ = *hi; *hi-- = t; }
    } else if (b[0] == 5) {
        while (lo < hi) { unsigned char t = *lo; *lo++ = *hi; *hi-- = t; }
    } else if (b[0] == 6) {
        while (lo < hi) { unsigned char t = *lo; *lo++ = *hi; *hi-- = t; }
    } else if (b[0] == 7) {
        while (lo < hi) { unsigned char t = *lo; *lo++ = *hi; *hi-- = t; }
    } else if (b[0] == 8) {
        while (lo < hi) { unsigned char t = *lo; *lo++ = *hi; *hi-- = t; }
    } else {
        while (lo < hi) { unsigned char t = *lo; *lo++ = *hi; *hi-- = t; }
    }
}

template <typename T>
inline T swapEndian(T v)
{
    endianSwap((Object*)&v, (void*)sizeof(T));
    return v;
}

class BytecodeWriter {
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t unk18;
    int m_swapEndian;
protected:
    void dumpNumber(float x);
    void dumpBlock(const void* data, unsigned __int64 size);
    template <typename T>
    inline void dumpValue(T val)
    {
        dumpBlock(&val, sizeof(T));
    }
};

// src: PC_PDB_2019 0x141a1d670
void BytecodeWriter::dumpNumber(float x)
{
    dumpValue(m_swapEndian ? swapEndian(x) : x);
}
}}
}   // namespace ns_hkbInternal_hks_BytecodeWriter_dumpNumber

// @f4 0x141a1d6c0  Havok/script/vm/virtualmachine/compiler/BytecodeWriter.cpp:179
namespace ns_hkbInternal_hks_BytecodeWriter_dumpSize {
struct Object;
namespace hkbInternal { namespace hks {

static void endianSwap(Object* o, void* p)
{
    unsigned char* b = (unsigned char*)o;
    unsigned __int64 n = (unsigned __int64)p;
    if (n <= 1) {
        return;
    }
    unsigned char* lo = b;
    unsigned char* hi = b + n - 1;
    if (b[0] == 1) {
        while (lo < hi) { unsigned char t = *lo; *lo++ = *hi; *hi-- = t; }
    } else if (b[0] == 2) {
        while (lo < hi) { unsigned char t = *lo; *lo++ = *hi; *hi-- = t; }
    } else if (b[0] == 3) {
        while (lo < hi) { unsigned char t = *lo; *lo++ = *hi; *hi-- = t; }
    } else if (b[0] == 4) {
        while (lo < hi) { unsigned char t = *lo; *lo++ = *hi; *hi-- = t; }
    } else if (b[0] == 5) {
        while (lo < hi) { unsigned char t = *lo; *lo++ = *hi; *hi-- = t; }
    } else if (b[0] == 6) {
        while (lo < hi) { unsigned char t = *lo; *lo++ = *hi; *hi-- = t; }
    } else if (b[0] == 7) {
        while (lo < hi) { unsigned char t = *lo; *lo++ = *hi; *hi-- = t; }
    } else if (b[0] == 8) {
        while (lo < hi) { unsigned char t = *lo; *lo++ = *hi; *hi-- = t; }
    } else {
        while (lo < hi) { unsigned char t = *lo; *lo++ = *hi; *hi-- = t; }
    }
}

template <typename T>
inline T swapEndian(T v)
{
    endianSwap((Object*)&v, (void*)sizeof(T));
    return v;
}

class BytecodeWriter {
public:
    char m_pad[0x1c];
    int m_swapEndian;
    void hkbInternal_hks_BytecodeWriter_dumpSize(unsigned __int64 x);
protected:
    void dumpBlock(const void* data, unsigned __int64 size);
    template <typename T>
    inline void dumpValue(T val)
    {
        dumpBlock(&val, sizeof(T));
    }
};

void BytecodeWriter::hkbInternal_hks_BytecodeWriter_dumpSize(unsigned __int64 x)
{
    dumpValue(m_swapEndian ? swapEndian(x) : x);
}
}}
}   // namespace ns_hkbInternal_hks_BytecodeWriter_dumpSize

// @f4 0x141a1d710  Havok/script/vm/virtualmachine/compiler/BytecodeWriter.cpp:216
namespace ns_hkbInternal_hks_BytecodeWriter_dumpString {
// src: PC_PDB_2019 0x141a1d710
struct InternString { char hdr[8]; unsigned long long m_lengthbits; unsigned int m_hash; char m_data[30];
  unsigned long long GetLength() const { return m_lengthbits & 0x3fffffffffffffffULL; } };
    struct BytecodeWriter { char pad[72];
    void dumpString(InternString* s);
};
void hkbInternal_hks_BytecodeWriter_dumpSize(BytecodeWriter* w, unsigned long long size);
void hkbInternal_hks_BytecodeWriter_dumpBlock(BytecodeWriter* w, const void* data, unsigned long long size);
void BytecodeWriter::dumpString(InternString* s)
{
  const char* data = s ? s->m_data : 0;
  if (!data) {
    hkbInternal_hks_BytecodeWriter_dumpSize(this, 0);
    return;
  }
  unsigned long long size = s->GetLength() + 1;
  hkbInternal_hks_BytecodeWriter_dumpSize(this, size);
  hkbInternal_hks_BytecodeWriter_dumpBlock(this, data, size);
}
}   // namespace ns_hkbInternal_hks_BytecodeWriter_dumpString

// @f4 0x141a1d780  Havok/script/vm/virtualmachine/compiler/BytecodeWriter.cpp:231
extern void hkbInternal_hks_BytecodeWriter_dumpSize(uint64_t, uint64_t);
extern void hkbInternal_hks_BytecodeWriter_dumpVector_hkbInternal_hksInstruction(uint64_t, uint64_t, uint64_t, uint64_t);

void hkbInternal_hks_BytecodeWriter_dumpInstructions(int64_t *self,int64_t fun)
{
  if (*(int *)(*(int64_t *)(*self + 0x10) + 0x1c0) == 0) {
    hkbInternal_hks_BytecodeWriter_dumpVector_hkbInternal_hksInstruction((uint64_t)(self), (uint64_t)(*(uint64_t *)(fun + 0x20)), (uint64_t)(*(uint32_t *)(fun + 0x18)), (uint64_t)(1));
    return;
  }
  hkbInternal_hks_BytecodeWriter_dumpSize((uint64_t)(self), (uint64_t)(*(uint32_t *)(fun + 0x18)));
  hkbInternal_hks_BytecodeWriter_dumpSize((uint64_t)(self), (uint64_t)(*(uint64_t *)(fun + 0x20)));
  return;
}

// @f4 0x141a1d7f0  Havok/script/vm/virtualmachine/compiler/BytecodeWriter.cpp:247
namespace ns_hkbInternal_hks_BytecodeWriter_dumpConstants {
namespace hkbInternal
{
namespace hks
{

class InternString;
class lua_State;
class Method;

// One constant of a script method: a four-byte type tag followed by the value.
struct HksConstant
{
    uint32_t m_type;
    uint32_t m_pad04;
    union
    {
        unsigned __int64 m_size;
        double m_double;
        InternString* m_pString;
        unsigned char uchByte;
        float flNumber;
        int iNumber;
    } m_value;
};

class Method
{
public:
    struct ConstantArray
    {
        uint32_t uiSize;
        uint32_t uiCapacity;
        HksConstant* pData;
    };

    unsigned char m_header[16];
    unsigned short num_upvals;
    unsigned short m_numRegisters;
    unsigned char num_params;
    unsigned char m_flags;
    unsigned char m_pad1[2];
    unsigned char m_instructions[16];
    ConstantArray constants;

    uint32_t GetNumConstants() const { return constants.uiSize; }
};

class BytecodeWriter
{
protected:
    void dumpChar(char c);
    void dumpInt(int i);
    void dumpNumber(float f);
    void dumpSize(unsigned __int64 n);
    void dumpString(InternString* pString);

public:
    void dumpConstants(Method const* fun);

    hkbInternal::hks::lua_State* m_state;
    void* m_writer;
    void* m_writerData;
    const int m_stripLevel;
    int m_swapEndian;
    int m_status;
    void* m_reserved;
    void* m_prototypesTable;
    int m_seenPrototypes;
    BytecodeWriter* m_gcPrev;
    unsigned __int64 m_offset;
};

// src: PC_PDB_2019 0x141a1d7f0
void BytecodeWriter::dumpConstants(Method const* fun)
{
    uint32_t size = fun->constants.uiSize;
    HksConstant const* constant = fun->constants.pData;
    dumpInt((int)size);
    for (uint32_t i = 0; i < size; ++i, ++constant) {
        int type = constant->m_type & 0xf;
        switch (type) {
        case 0:
            dumpChar(0);
            break;
        case 1:
            dumpChar(1);
            dumpChar(constant->m_value.uchByte);
            break;
        case 2:
            dumpChar(2);
            dumpSize(constant->m_value.m_size);
            break;
        case 3:
            dumpChar(3);
            dumpNumber(constant->m_value.flNumber);
            break;
        case 4:
            dumpChar(4);
            dumpString(constant->m_value.m_pString);
            break;
        default:
            dumpChar(0);
            break;
        }
    }
}

}
}
}   // namespace ns_hkbInternal_hks_BytecodeWriter_dumpConstants

// @f4 0x141a1d8c0  Havok/script/vm/virtualmachine/compiler/BytecodeWriter.cpp:296
namespace ns_hkbInternal_hks_BytecodeWriter_dumpChildren {
struct Method {
    uint8_t unk00[0x38];
    uint32_t count;
    uint32_t unk3c;
    void** items;
};

void hkbInternal_hks_BytecodeWriter_dumpInt(void* self, uint32_t count);
void hkbInternal_hks_BytecodeWriter_dumpMethod(void* self, void* item, void* arg);

void hkbInternal_hks_BytecodeWriter_dumpChildren(void* self, Method* fun, void* sourceName)
{
    hkbInternal_hks_BytecodeWriter_dumpInt(self, fun->count);
    for (uint32_t i = 0; i < fun->count; ++i)
        hkbInternal_hks_BytecodeWriter_dumpMethod(self, fun->items[i], sourceName);
}
}   // namespace ns_hkbInternal_hks_BytecodeWriter_dumpChildren

// @f4 0x141a1d930  Havok/script/vm/virtualmachine/compiler/BytecodeWriter.cpp:305
namespace ns_hkbInternal_hks_BytecodeWriter_dumpDebug {
// src: PC_PDB_2019 0x141a1d930 hkbInternal::hks::BytecodeWriter::dumpDebug (Havok/Behavior/ScriptRelease/hkbScriptInternal.cpp)
struct InternString { char hdr[8]; unsigned long long m_lengthbits; unsigned int m_hash; char m_data[30]; };
struct BytecodeWriter {
  void* m_state;
  void* m_writer;
  void* m_writerData;
  const int m_stripLevel;
  int m_swapEndian;
  int m_status;
  void* m_prototypesTable;
  int m_seenPrototypes;
  BytecodeWriter* m_gcPrev;
  unsigned long long m_offset;
};
struct LocVar {  // src: reasoned
  InternString* name;
  int startpc;
  int endpc;
};
struct DebugInfo {  // src: reasoned
  int lineDefined;
  int lastLineDefined;
  unsigned int sizeLineInfo;
  int* lineInfo;
  unsigned int sizeUpvals;
  InternString** upvals;
  InternString* source;
  InternString* name;
  unsigned int sizeLocVars;
  LocVar* locVars;
};
struct Method {
  char hdr[16];
  unsigned short num_upvals;
  unsigned short m_numRegisters;
  unsigned char num_params;
  unsigned char m_flags;
  char instructions[16];
  char constants[16];
  char children[16];
  DebugInfo* m_debug;
};
void hkbInternal_hks_BytecodeWriter_dumpInt(BytecodeWriter* self, int v);
void hkbInternal_hks_BytecodeWriter_dumpString(BytecodeWriter* self, InternString* s);

void hkbInternal_hks_BytecodeWriter_dumpDebug(BytecodeWriter* self, const Method* fun, const InternString* sourceName)
{
  if (!fun->m_debug || self->m_stripLevel == 2) {
    hkbInternal_hks_BytecodeWriter_dumpInt(self, 0);
    return;
  }
  if (self->m_stripLevel == 1) {
    hkbInternal_hks_BytecodeWriter_dumpInt(self, 1);
    hkbInternal_hks_BytecodeWriter_dumpInt(self, 0);
    hkbInternal_hks_BytecodeWriter_dumpInt(self, 0);
    hkbInternal_hks_BytecodeWriter_dumpInt(self, 0);
    hkbInternal_hks_BytecodeWriter_dumpInt(self, fun->m_debug->lineDefined);
    hkbInternal_hks_BytecodeWriter_dumpInt(self, fun->m_debug->lastLineDefined);
    hkbInternal_hks_BytecodeWriter_dumpString(self, sourceName ? 0 : fun->m_debug->source);
    hkbInternal_hks_BytecodeWriter_dumpString(self, fun->m_debug->name);
  } else {
    hkbInternal_hks_BytecodeWriter_dumpInt(self, 1);
    unsigned int sizeLineInfo = fun->m_debug->sizeLineInfo;
    hkbInternal_hks_BytecodeWriter_dumpInt(self, sizeLineInfo);
    unsigned int sizeLocVars = fun->m_debug->sizeLocVars;
    hkbInternal_hks_BytecodeWriter_dumpInt(self, sizeLocVars);
    unsigned int sizeUpvals = fun->m_debug->sizeUpvals;
    hkbInternal_hks_BytecodeWriter_dumpInt(self, sizeUpvals);
    hkbInternal_hks_BytecodeWriter_dumpInt(self, fun->m_debug->lineDefined);
    hkbInternal_hks_BytecodeWriter_dumpInt(self, fun->m_debug->lastLineDefined);
    hkbInternal_hks_BytecodeWriter_dumpString(self, sourceName ? 0 : fun->m_debug->source);
    hkbInternal_hks_BytecodeWriter_dumpString(self, fun->m_debug->name);
    for (unsigned int i = 0; i < sizeLineInfo; i++)
      hkbInternal_hks_BytecodeWriter_dumpInt(self, fun->m_debug->lineInfo[i]);
    for (unsigned int i = 0; i < sizeLocVars; i++) {
      hkbInternal_hks_BytecodeWriter_dumpString(self, fun->m_debug->locVars[i].name);
      hkbInternal_hks_BytecodeWriter_dumpInt(self, fun->m_debug->locVars[i].startpc);
      hkbInternal_hks_BytecodeWriter_dumpInt(self, fun->m_debug->locVars[i].endpc);
    }
    for (unsigned int i = 0; i < sizeUpvals; i++)
      hkbInternal_hks_BytecodeWriter_dumpString(self, fun->m_debug->upvals[i]);
  }
}
}   // namespace ns_hkbInternal_hks_BytecodeWriter_dumpDebug

// @f4 0x141a1db60  Havok/script/vm/virtualmachine/compiler/BytecodeWriter.cpp:372
namespace ns_hkbInternal_hks_BytecodeWriter_dumpBlock {
// addr: 0x141a1db60
// src: reasoned layout

struct BytecodeWriter {
    void* unk00;
    void* callback;
    void* unk10;
    uint8_t pad18[0x08];
    uint32_t status;
    uint8_t pad24[0x1C];
    uint64_t total;
    void dumpBlock(void* block, unsigned __int64 size);
};

void BytecodeWriter::dumpBlock(void* block, unsigned __int64 size)
{
    if (status == 0)
    {
        int64_t result = ((int64_t (*)(void*, void*, int64_t, void*))callback)(unk00, block, size, unk10);
        total += size;
        status = (uint32_t)result;
    }
}
}   // namespace ns_hkbInternal_hks_BytecodeWriter_dumpBlock

// @f4 0x141a1de80  Havok/script/vm/virtualmachine/compiler/BytecodeWriter.cpp:445
namespace ns_hkbInternal_hks_BytecodeWriter_dumpMethod {
namespace hkbInternal
{
namespace hks
{
struct Method;
struct InternString;
struct DebugInfo;

class BytecodeWriter
{
public:
    void dumpMethod(Method const* fun, InternString const* sourceName);
};
}
}

namespace hkbInternal
{
namespace hks
{
struct Method
{
    uint8_t pad0[0x10];
    uint16_t num_upvals;
    uint16_t m_numRegisters;
    uint8_t num_params;
    uint8_t m_flags;
    uint8_t pad16[6];
    uint8_t pad24[0x28];
    DebugInfo* m_debug;
};

struct InternString;
}
}

void hkbInternal_hks_BytecodeWriter_updateReferencedPrototypes(hkbInternal::hks::BytecodeWriter* writer, hkbInternal::hks::Method const* fun);
void hkbInternal_hks_BytecodeWriter_dumpInt(hkbInternal::hks::BytecodeWriter* writer, uint16_t value);
void hkbInternal_hks_BytecodeWriter_dumpChar(hkbInternal::hks::BytecodeWriter* writer, unsigned char value);
void hkbInternal_hks_BytecodeWriter_dumpInstructions(hkbInternal::hks::BytecodeWriter* writer, hkbInternal::hks::Method const* fun);
void hkbInternal_hks_BytecodeWriter_dumpConstants(hkbInternal::hks::BytecodeWriter* writer, hkbInternal::hks::Method const* fun);
void hkbInternal_hks_BytecodeWriter_dumpDebug(hkbInternal::hks::BytecodeWriter* writer, hkbInternal::hks::Method const* fun, hkbInternal::hks::InternString const* sourceName);
void hkbInternal_hks_BytecodeWriter_dumpChildren(hkbInternal::hks::BytecodeWriter* writer, hkbInternal::hks::Method const* fun, hkbInternal::hks::InternString const* sourceName);

// src: PC_PDB_2019 0x141a1de80
void hkbInternal::hks::BytecodeWriter::dumpMethod(hkbInternal::hks::Method const* fun, hkbInternal::hks::InternString const* sourceName)
{
    hkbInternal_hks_BytecodeWriter_updateReferencedPrototypes(this, fun);
    hkbInternal_hks_BytecodeWriter_dumpInt(this, fun->num_upvals);
    hkbInternal_hks_BytecodeWriter_dumpInt(this, fun->num_params);
    hkbInternal_hks_BytecodeWriter_dumpChar(this, (unsigned char)(fun->m_flags & 0xe7));
    hkbInternal_hks_BytecodeWriter_dumpInt(this, fun->m_numRegisters);
    hkbInternal_hks_BytecodeWriter_dumpInstructions(this, fun);
    hkbInternal_hks_BytecodeWriter_dumpConstants(this, fun);
    hkbInternal_hks_BytecodeWriter_dumpDebug(this, fun, sourceName);
    InternString const* childName = (InternString const*)fun->m_debug;
    if (childName != 0)
        childName = *(InternString const**)((uint8_t*)childName + 0x28);
    hkbInternal_hks_BytecodeWriter_dumpChildren(this, fun, childName);
}
}   // namespace ns_hkbInternal_hks_BytecodeWriter_dumpMethod

// @f4 0x141a1df30  Havok/script/vm/virtualmachine/compiler/BytecodeWriter.cpp:185
extern void hkbInternal_hks_BytecodeWriter_dumpBlock(uint64_t, uint64_t, uint64_t);

void hkbInternal_hks_BytecodeWriter_writeAlignmentBytes(int64_t self)
{
  hkbInternal_hks_BytecodeWriter_dumpBlock((uint64_t)(self), (uint64_t)("_______"), (uint64_t)((*(int64_t *)(self + 0x40) + 3U & 0xfffffffffffffffc) -
                *(int64_t *)(self + 0x40)));
  return;
}

// @f4 0x141a1df60  Havok/script/vm/virtualmachine/compiler/BytecodeWriter.cpp:80
namespace ns_hkbInternal_hks_BytecodeWriter_updateReferencedPrototypes {
namespace hkbInternal
{
	struct lua_State;

	struct HksObject
	{
		unsigned int t;
		union
		{
			void* ptr;
			int boolean;
			__int64 i64;
		} v;
	};

	struct hksInstruction
	{
		union
		{
			unsigned int code;
			struct
			{
				unsigned int args : 25;
				unsigned int op : 7;
			};
		};
	};

	namespace hks
	{
		struct HashTable
		{
			void tableInsert(lua_State* s, const HksObject* key, const HksObject* value);
		};

		template <class T>
		struct Array
		{
			unsigned int size;
			T* data;
		};

		struct Method
		{
			char header[0x18];
			Array<hksInstruction> code;
		};

		class BytecodeWriter
		{
		public:
			void updateReferencedPrototypes(const Method* fun);

			lua_State* m_state;
			void* m_writer;
			void* m_writerData;
			int m_stripLevel;
			int m_swapEndian;
			int m_status;
			HashTable* m_prototypesTable;
			int m_seenPrototypes;
		};

		inline int getReferencedPrototype(const hksInstruction* pc)
		{
			unsigned int i = pc->code;
			size_t op = static_cast<unsigned char>(pc->code >> 25) & 0x7f;
			if (op == 0x4b)
				i = pc[1].code;
			else if (op == 0x50)
				i = pc[1].code;
			else if (op == 0x51)
			{
				if ((i & 0x1e00000) != 0x1800000)
					return -1;
				i = pc[1].code;
			}
			else if (op != 0x53 && op != 0x59)
				return -1;
			return (i >> 8) & 0x1ffff;
		}

		// src: PC_PDB_2019 0x141a1df60
		void BytecodeWriter::updateReferencedPrototypes(const Method* fun)
		{
			for (const hksInstruction* pc = fun->code.data; pc < fun->code.data + fun->code.size; ++pc)
			{
				int iProto = getReferencedPrototype(pc);
				if (iProto != -1)
				{
					HksObject key;
					key.t = 2;
					key.v.i64 = iProto;
					HksObject value;
					value.v.boolean = 1;
					value.t = 1;
					m_prototypesTable->tableInsert(m_state, &key, &value);
					m_seenPrototypes = 1;
				}
			}
		}
	}
}
}   // namespace ns_hkbInternal_hks_BytecodeWriter_updateReferencedPrototypes
