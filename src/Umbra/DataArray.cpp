// Functions of Umbra/DataArray in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <string.h>
#include <new>
#include "NiExtraData.h"
#include "NiPoint3.h"
#include <stdint.h>
#include <stdlib.h>

// @f4 0x1428a2c20
struct TargetObject {
    void* vtable;
    uint32_t unk08;
};

void Umbra_DataArray_getElem_Umbra_AlignedPtr_Umbra_ImpTile(TargetObject* self, void* out_ptr, int32_t index) {
    uint32_t base_val = self->unk08;
    void* vtable_ptr = self->vtable;
    void* target_array = (void*)((uintptr_t)base_val + ((uintptr_t)index * 8));
    void* final_ptr = *(void**)((uint8_t*)target_array + (uintptr_t)vtable_ptr);
    *(void**)out_ptr = final_ptr;
}

// @f4 0x1428a2c40
namespace ns_Umbra_DataArray_getElem_Umbra_LeafTileMatchData {
struct Record {
    uint32_t a;
    uint32_t b;
    uint32_t c;
    uint32_t d;
};
struct Object {
    char* base;       // 00
    uint32_t offset;  // 08
};

// Copies record index of the table at base+offset.
void Umbra_DataArray_getElem_Umbra_LeafTileMatchData(Object* object, Record* out, int index)
{
    const Record* records = reinterpret_cast<const Record*>(object->base + object->offset);
    out->a = records[index].a;
    out->b = records[index].b;
    out->c = records[index].c;
    out->d = records[index].d;
}
}   // namespace ns_Umbra_DataArray_getElem_Umbra_LeafTileMatchData

// @f4 0x1428a2c70
namespace ns_Umbra_DataArray_getElem_Umbra_ObjectBounds {
struct Record {
    uint32_t a;
    uint32_t b;
    uint32_t c;
    uint32_t d;
    uint32_t e;
    uint32_t f;
};
struct Object {
    char* base;       // 00
    uint32_t offset;  // 08
};

// Copies the 24-byte record index of the table at base+offset.
void Umbra_DataArray_getElem_Umbra_ObjectBounds(Object* object, Record* out, int index)
{
    const Record* records = reinterpret_cast<const Record*>(object->base + object->offset);
    out->a = records[index].a;
    out->b = records[index].b;
    out->c = records[index].c;
    out->d = records[index].d;
    out->e = records[index].e;
    out->f = records[index].f;
}
}   // namespace ns_Umbra_DataArray_getElem_Umbra_ObjectBounds

// @f4 0x1428a2cb0
namespace ns_Umbra_DataArray_getElem_Umbra_SerializedTreeData {
struct Element
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
};

struct Container
{
    Element* data;
    uint32_t unk08;
};

void Umbra_DataArray_getElem_Umbra_SerializedTreeData(Container* container, Element* out, int index)
{
    Element* base = (Element*)((uint8_t*)container->data + container->unk08);
    *out = base[index];
}
}   // namespace ns_Umbra_DataArray_getElem_Umbra_SerializedTreeData

// @f4 0x1428a2cf0
namespace ns_Umbra_DataArray_getElem_Umbra_ClusterNode {
struct Element
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
};

struct Container
{
    Element* data;
    uint32_t unk08;
};

void Umbra_DataArray_getElem_Umbra_ClusterNode(Container* container, Element* out, int index)
{
    Element* base = (Element*)((uint8_t*)container->data + container->unk08);
    *out = base[index];
}
}   // namespace ns_Umbra_DataArray_getElem_Umbra_ClusterNode

// @f4 0x1428a2d30
// Reasoned: a buffer of 32-bit values starting at an offset (0x08) into the data (0x00); reads value i.
struct Umbra_DataArray_getElem_Umbra_DataPtr_Buffer
{
    void Umbra_DataArray_getElem_Umbra_DataPtr(uint32_t* out, int32_t index) const;

    uint8_t* data;   // 0x00
    uint32_t offset; // 0x08
};

void Umbra_DataArray_getElem_Umbra_DataPtr_Buffer::Umbra_DataArray_getElem_Umbra_DataPtr(uint32_t* out, int32_t index) const
{
    *out = *reinterpret_cast<const uint32_t*>(data + (offset + (int64_t)index * 4));
}

// @f4 0x1428a2ea0
// Layout of the record written by this function: a 64-bit key at offset 0 and three 32-bit values after it.
struct Record20 {
    uint64_t key;
    uint32_t first;
    uint32_t second;
    uint32_t third;
};

// Fills the record and returns it.
Record20* Umbra_DataArray_ctor(Record20* out, uint64_t key, uint32_t first, uint32_t second, uint32_t third) {
    out->key = key;
    out->first = first;
    out->third = third;
    out->second = second;
    return out;
}

// @f4 0x1428a3240
namespace ns_Umbra_DataArray_operator_not {
struct Object
{
    bool Umbra_DataArray_operator_not() const;

    uint8_t unk00[0x8];
    uint32_t value; // 0x08
};

// Compares the field with zero.
bool Object::Umbra_DataArray_operator_not() const
{
    return value == 0;
}
}   // namespace ns_Umbra_DataArray_operator_not

// @f4 0x1428a4850
// A grid: a flag that it holds anything, then its width and height.
struct Grid
{
	void* m_00;               // 00
	unsigned int m_used;      // 08
	unsigned int m_height;    // 0C
	unsigned int m_width;     // 10

	unsigned int Umbra_DataArray_getSizeInBytes() const;
};

// The number of cells: width times height, or 0 while unused.
unsigned int Grid::Umbra_DataArray_getSizeInBytes() const
{
	return m_used ? m_width * m_height : 0;
}
