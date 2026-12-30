// Functions of Umbra/Base in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <emmintrin.h>
#include <string.h>
#include <new>
#include <float.h>
#include <stddef.h>

// @f4 0x1428e4a70
// src: reasoned name. Array-new helper for 48-byte bounds records: writes the element count in front of the block,
// constructs each record (empty box: min = +FLT_MAX, max = -FLT_MAX; id -1; mask 0x3f; links cleared) and returns
// the first element.

struct Vector3f
{
    Vector3f(float v) : x(v), y(v), z(v) {}
    float x, y, z;
};

struct BoundsRecord
{
    BoundsRecord() : mn(3.402823466e+38f), mx(-3.402823466e+38f), id(-1), mask(0x3f), first(0), second(0) {}

    Vector3f mn;              // 00
    Vector3f mx;              // 0c
    int32_t id;               // 18
    uint32_t mask;            // 1c
    void* first;              // 20
    void* second;             // 28
};

struct ArrayHeader
{
    int32_t count;
    char pad04[0x10 - 0x04];
};

BoundsRecord* ConstructBoundsRecords(void* allocator, void* memory, int32_t count)
{
    ArrayHeader* header = (ArrayHeader*)memory;
    header->count = count;
    BoundsRecord* records = (BoundsRecord*)(header + 1);
    for (int32_t i = 0; i < count; ++i)
        ::new ((void*)&records[i]) BoundsRecord();
    return records;
}

// @f4 0x1428e4ae0
namespace ns_Umbra_Base_newArray_Umbra_Hash_int_int_Entry {
// Stores the given value into the object and returns the field at +0x10.
// src: reasoned name

class StoreReturnTail
{
public:
    virtual void slot00();
    virtual void slot01();
    virtual void slot02();
    virtual void* Apply(void* target, int value);
};

void* StoreReturnTail::Apply(void* target, int value)
{
    char* base = static_cast<char*>(target);
    *reinterpret_cast<int*>(base) = value;
    return base + 16;
}
}   // namespace ns_Umbra_Base_newArray_Umbra_Hash_int_int_Entry

// @f4 0x1428e4af0
namespace ns_Umbra_Base_newArray_Umbra_Hash_unsigned_int_int_Entry {
// Stores the given value into the object and returns the field at +0x10.
// src: reasoned name

class StoreReturnTail
{
public:
    virtual void slot00();
    virtual void slot01();
    virtual void slot02();
    virtual void* Apply(void* target, int value);
};

void* StoreReturnTail::Apply(void* target, int value)
{
    char* base = static_cast<char*>(target);
    *reinterpret_cast<int*>(base) = value;
    return base + 16;
}
}   // namespace ns_Umbra_Base_newArray_Umbra_Hash_unsigned_int_int_Entry

// @f4 0x1428e4b00
// A bounding range whose constructor sets it empty: minimum at the largest int, maximum at the smallest.
struct IntBounds
{
	int unk00;
	int unk04;
	int minX;
	int minY;
	int maxX;
	int maxY;
	int unk18;

	IntBounds() : minX(0x7fffffff), minY(0x7fffffff), maxX(-0x7fffffff), maxY(-0x7fffffff) {}
};

// A counted block: the count, then the elements from +0x10.
struct BoundsBlock
{
	int count;
	int unk04;
	void* unk08;
	IntBounds elements[1];
};

struct BoundsBuilder
{
	void* unk00;

	IntBounds* Umbra_Base_newArray_Umbra_RuntimeTomeGenerator_ExternalPortal(BoundsBlock* a_block, int a_count);
};

// Sets the block's count, constructs each element in place and returns the first.
IntBounds* BoundsBuilder::Umbra_Base_newArray_Umbra_RuntimeTomeGenerator_ExternalPortal(BoundsBlock* a_block, int a_count)
{
	a_block->count = a_count;
	IntBounds* elements = a_block->elements;
	for (int i = 0; i < a_count; ++i)
		new (&elements[i]) IntBounds();
	return elements;
}

// @f4 0x1428e4b50
namespace ns_Umbra_Base_newArray_FifoEntry {
inline void* operator new(size_t, void* where) throw() { return where; }
struct Bound
{
    Bound() throw()
    {
        float* m = max;
        min[0] = FLT_MAX; min[1] = FLT_MAX; min[2] = FLT_MAX;
        m[0] = -FLT_MAX; m[1] = -FLT_MAX; m[2] = -FLT_MAX;
    }
    uint32_t id;
    float min[3];
    float max[3];
};

struct Block
{
    int count;                  // 0x00
    char pad04[0xc];
    Bound bounds[1];  // 0x10
};

Bound* Umbra_Base_newArray(void* unused, Block* block, int count)
{
    block->count = count;
    Bound* bounds = block->bounds;
    for (int i = 0; i < count; ++i)
        new (&bounds[i]) Bound();
    return bounds;
}
}   // namespace ns_Umbra_Base_newArray_FifoEntry

// @f4 0x1428e4bb0
namespace ns_Umbra_Base_newArray_Umbra_RuntimeTomeGenerator_GeneratorTile {
namespace Umbra
{
class RuntimeTomeGenerator
{
 public:
    struct GeneratorTile
    {
        GeneratorTile() : tome(0), x(0), y(0), index(-1), minLevel(63), maxLevel(63), result(0), extra(0) {}

        void* tome;
        int x;
        int y;
        int index;
        int minLevel;
        int maxLevel;
        void* result;
        void* extra;
    };
};

class Base
{
 protected:
    template <class T> T* newArray(void* memory, int count);
};

template <class T> T* Base::newArray(void* memory, int count)
{
    *(int*)memory = count;
    T* data = (T*)((char*)memory + 16);
    for (int i = 0; i < count; i++)
        new (&data[i]) T();
    return data;
}

// src: PDB 1.10.155 0x1428e4bb0 (Umbra::Base::newArray<Umbra::RuntimeTomeGenerator::GeneratorTile>)
template RuntimeTomeGenerator::GeneratorTile* Base::newArray<RuntimeTomeGenerator::GeneratorTile>(void* memory, int count);
}
}   // namespace ns_Umbra_Base_newArray_Umbra_RuntimeTomeGenerator_GeneratorTile

// @f4 0x1428e4c00
namespace ns_Umbra_Base_newArray_Umbra_RuntimeStructBuilder_HeapBlock {
// Stores the given value into the object and returns the field at +0x10.
// src: reasoned name

class StoreReturnTail
{
public:
    virtual void slot00();
    virtual void slot01();
    virtual void slot02();
    virtual void* Apply(void* target, int value);
};

void* StoreReturnTail::Apply(void* target, int value)
{
    char* base = static_cast<char*>(target);
    *reinterpret_cast<int*>(base) = value;
    return base + 16;
}
}   // namespace ns_Umbra_Base_newArray_Umbra_RuntimeStructBuilder_HeapBlock

// @f4 0x1428e4c10
namespace ns_Umbra_Base_newArray_KDSplit {
// Stores the given value into the object and returns the field at +0x10.
// src: reasoned name

class StoreReturnTail
{
public:
    virtual void slot00();
    virtual void slot01();
    virtual void slot02();
    virtual void* Apply(void* target, int value);
};

void* StoreReturnTail::Apply(void* target, int value)
{
    char* base = static_cast<char*>(target);
    *reinterpret_cast<int*>(base) = value;
    return base + 16;
}
}   // namespace ns_Umbra_Base_newArray_KDSplit

// @f4 0x1428e4c20
namespace ns_Umbra_Base_newArray_Umbra_RuntimeSpatialSubdivision_Umbra_Allocator_Node {
// Stores the given value into the object and returns the field at +0x10.
// src: reasoned name

class StoreReturnTail
{
public:
    virtual void slot00();
    virtual void slot01();
    virtual void slot02();
    virtual void* Apply(void* target, int value);
};

void* StoreReturnTail::Apply(void* target, int value)
{
    char* base = static_cast<char*>(target);
    *reinterpret_cast<int*>(base) = value;
    return base + 16;
}
}   // namespace ns_Umbra_Base_newArray_Umbra_RuntimeSpatialSubdivision_Umbra_Allocator_Node

// @f4 0x1428e4c30
struct Object
{
    int32_t value;
    uint8_t unknown004[0xC];
    uint32_t elements[1];
};

uint32_t* Umbra_Base_newArray_Umbra_DataPtr(void* context, Object* object, int32_t count)
{
    object->value = count;
    uint32_t* elements = object->elements;
    int64_t remaining = count;
    if (count > 0)
    {
        uint32_t* current = elements;
        do
        {
            if (current)
                *current = 0;
            ++current;
        } while (--remaining != 0);
    }
    return elements;
}

// @f4 0x1428e4c60
namespace ns_Umbra_Base_newArray_Umbra_Portal {
namespace Umbra
{
class Portal
{
 public:
    Portal() : a(0), b(0), c(0), d(0) {}

    int a;
    int b;
    int c;
    int d;
};

class Base
{
 protected:
    Portal* newArray(void* memory, int count);
};

// src: no PDB name for this address; same shape as Umbra::Base::newArray<T> (0x1428e4bb0) for a 16-byte zeroed cell
Portal* Base::newArray(void* memory, int count)
{
    *(int*)memory = count;
    Portal* data = (Portal*)((char*)memory + 16);
    for (int i = 0; i < count; i++)
        new (&data[i]) Portal();
    return data;
}
}
}   // namespace ns_Umbra_Base_newArray_Umbra_Portal

// @f4 0x1428e5230
namespace ns_Umbra_Base_ctor {
struct Holder {
    void* value;
};
void* Umbra_getAllocator();

// Holds the value, or Umbra_getAllocator's default when it is null.
Holder* Umbra_Base_ctor(Holder* holder, void* value)
{
    holder->value = value;
    if (!value) {
        holder->value = Umbra_getAllocator();
    }
    return holder;
}
}   // namespace ns_Umbra_Base_ctor

// @f4 0x1428f4a10
namespace ns_Umbra_Base_setAllocator {
struct Holder {
    void* value;
};
void* Umbra_getAllocator();

// Stores the value, or Umbra_getAllocator's default when it is null.
void Umbra_Base_setAllocator(Holder* holder, void* value)
{
    holder->value = value;
    if (!value) {
        holder->value = Umbra_getAllocator();
    }
}
}   // namespace ns_Umbra_Base_setAllocator
