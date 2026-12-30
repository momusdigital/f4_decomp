// Functions of Scaleform/render/Render_GlyphFitter in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <string.h>
#include <new>

// @f4 0x1424764d0  Scaleform/render/Render_GlyphFitter.cpp:34
namespace ns_Scaleform_Render_GlyphFitter_ctor {
struct GlyphFitter;
struct Object2;

struct GlyphFitter
{
    void* m0; // +0x0
    int m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
    __int64 m18; // +0x18
    uint8_t pad20[0x18];
    void* m38; // +0x38
    void* m40; // +0x40
    void* m48; // +0x48
    void* m50; // +0x50
    void* m58; // +0x58
    void* m60; // +0x60
    void* m68; // +0x68
    void* m70; // +0x70
    void* m78; // +0x78
    void* m80; // +0x80
    void* m88; // +0x88
    void* m90; // +0x90
    void* m98; // +0x98
    void* ma0; // +0xa0
    void* ma8; // +0xa8
    void* mb0; // +0xb0
    void* mb8; // +0xb8
    void* mc0; // +0xc0
    void* mc8; // +0xc8
    void* md0; // +0xd0
    void* md8; // +0xd8
    void* me0; // +0xe0
    void* me8; // +0xe8
    void* mf0; // +0xf0
    uint8_t padf8[0x18];
    void* m110; // +0x110
    void* m118; // +0x118
};

struct Object2
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
    void* m18; // +0x18
    void* m20; // +0x20
};

extern unsigned char Scaleform_Render_GlyphFitter_vftable[];

GlyphFitter* Scaleform_Render_GlyphFitter_ctor(GlyphFitter* apArg1, void* heap, int nominalFontHeight)
{
    apArg1->m8 = nominalFontHeight;
    apArg1->m0 = Scaleform_Render_GlyphFitter_vftable;
    (&apArg1->m10)[0] = heap;
    (&apArg1->m18)[0] = 0x2000;
    Object2* sub = (Object2*)&apArg1->m10;
    sub->m10 = 0;
    sub->m18 = 0;
    sub->m20 = 0;
    apArg1->m38 = sub;
    apArg1->m40 = 0;
    apArg1->m48 = 0;
    apArg1->m50 = 0;
    apArg1->m58 = 0;
    (&apArg1->m60)[0] = sub;
    apArg1->m68 = 0;
    apArg1->m70 = 0;
    apArg1->m78 = 0;
    apArg1->m80 = 0;
    (&apArg1->m88)[0] = sub;
    apArg1->m90 = 0;
    apArg1->m98 = 0;
    (&apArg1->ma0)[0] = sub;
    apArg1->ma8 = 0;
    apArg1->mb0 = 0;
    apArg1->mb8 = 0;
    apArg1->mc0 = 0;
    (&apArg1->mc8)[0] = sub;
    apArg1->md0 = 0;
    apArg1->md8 = 0;
    (&apArg1->me0)[0] = sub;
    apArg1->me8 = 0;
    apArg1->mf0 = 0;
    apArg1->m110 = 0;
    apArg1->m118 = 0;
    return apArg1;
}
}   // namespace ns_Scaleform_Render_GlyphFitter_ctor

// @f4 0x1424765a0  Scaleform/render/render_containers.h:230
// Eight-byte queue element.
struct QueueSlot
{
    uint64_t value;
};

// Queue stored in blocks of four slots; the block table sits at 0x20.
struct BlockedQueue
{
    uint8_t headerData[0x20];
    QueueSlot** blocks;  // 0x20
};

// Address of the slot at index.
QueueSlot* Scaleform_Render_ArrayPaged_operator_index_ContourType(BlockedQueue* queue, size_t index)
{
    return &queue->blocks[index >> 2][index & 3];
}

// @f4 0x1424765c0  Scaleform/render/render_containers.h:230
uint64_t Scaleform_Render_ArrayPaged_operator_index_GlyphFitter_VertexType(uint64_t self, uint64_t i)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(self + 0x20);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(value1 + ((i >> 4) * 8));
    return value2 + (static_cast<uint64_t>((static_cast<uint32_t>(i) & 15)) * 4);
}

// @f4 0x1424765e0  Scaleform/render/render_containers.h:536
// A small record whose third field holds a base value callers offset into.
struct UnkRecord {
    void* unk00;
    void* unk08;
    uint64_t unk10;
};

// Returns the record's base value plus the caller's offset.
uint64_t Scaleform_Render_ArrayUnsafe_unsigned_char_operator_index(UnkRecord* record, uint64_t offset) {
    return record->unk10 + offset;
}

// @f4 0x1424765f0
extern uint8_t Scaleform_Render_TessBase_vftable[];
void Scaleform_Render_LinearHeap_ClearAndRelease(uint64_t);
void operator_delete_BGSAIWorldLocation(uint64_t);

uint64_t * Scaleform_Render_GlyphFitter_scalar_deleting_dtor(uint64_t *argument1,uint32_t argument2)

{
  Scaleform_Render_LinearHeap_ClearAndRelease((uint64_t)(argument1 + 2));
  *argument1 = (uint64_t)Scaleform_Render_TessBase_vftable;
  if ((argument2 & 1) != 0) {
    operator_delete_BGSAIWorldLocation((uint64_t)(argument1));
  }
  return argument1;
}

// @f4 0x142476630  Scaleform/render/Render_GlyphFitter.h:65
void Scaleform_Render_GlyphFitter_LineTo();

void Scaleform_Render_GlyphFitter_AddVertex(void)
{
    Scaleform_Render_GlyphFitter_LineTo();
    return;
}

// @f4 0x142476640  Scaleform/render/render_containers.h:240
namespace ns_Scaleform_Render_ArrayPaged_Back_ContourType {
struct Object
{
    uint8_t unknown000[8];
    uint64_t count008;
    uint8_t unknown010[0x10];
    uint64_t** unknown020;
};

uint64_t* Scaleform_Render_ArrayPaged_Back_ContourType(Object* object)
{
    uint64_t index = object->count008 - 1;
    uint64_t bucket = index >> 2;
    uint64_t slot = index & 3;
    return object->unknown020[bucket] + slot;
}
}   // namespace ns_Scaleform_Render_ArrayPaged_Back_ContourType

// @f4 0x142476660  Scaleform/render/render_containers.h:240
struct SegmentedStack
{
    void* allocator;
    size_t size;
    size_t capacity;
    size_t blockCapacity;
    uint32_t** blocks;
};

uint32_t* Scaleform_Render_ArrayPaged_Back_VertexType(SegmentedStack* stack)
{
    const size_t index = stack->size - 1;
    return &stack->blocks[index / 16][index % 16];
}

// @f4 0x142476680  Scaleform/render/render_containers.h:194
void Scaleform_Render_ArrayPaged_Clear(void* rcx)
{
    *(uintptr_t*)((uintptr_t)rcx + 8) = 0;
}

// @f4 0x142476690  Scaleform/render/Render_GlyphFitter.cpp:39
namespace ns_Scaleform_Render_GlyphFitter_Clear {
struct Block
{
    char pad00[0x30];
    uint64_t f30, f38, f40, f48;
    uint64_t f50;
    uint64_t f58, f60, f68, f70;
    uint64_t f78;
    uint64_t f80, f88;
    uint64_t f90;
    uint64_t f98, fa0, fa8, fb0;
    uint64_t fb8;
    uint64_t fc0, fc8;
    uint64_t fd0;
    uint64_t fd8, fe0;
};

void Scaleform_Render_LinearHeap_ClearAndRelease(Block* block);

struct GlyphFitter { char pad[0x10]; Block block; };
void Scaleform_Render_GlyphFitter_Clear(GlyphFitter* self)
{

    self->block.f40 = 0;
    self->block.f38 = 0;
    self->block.f30 = 0;
    self->block.f48 = 0;
    self->block.f68 = 0;
    self->block.f60 = 0;
    self->block.f58 = 0;
    self->block.f70 = 0;
    self->block.f80 = 0;
    self->block.f88 = 0;
    self->block.fa8 = 0;
    self->block.fa0 = 0;
    self->block.f98 = 0;
    self->block.fb0 = 0;
    self->block.fc0 = 0;
    self->block.fc8 = 0;
    self->block.fd8 = 0;
    self->block.fe0 = 0;
    Scaleform_Render_LinearHeap_ClearAndRelease(&self->block);
}
}   // namespace ns_Scaleform_Render_GlyphFitter_Clear

// @f4 0x142476710  Scaleform/render/render_containers.h:199
namespace ns_Scaleform_Render_ArrayPaged_ClearAndRelease_ContourType {
class StandInClass {
public:
    void Scaleform_Render_ArrayPaged_ClearAndRelease_ContourType();
};

void StandInClass::Scaleform_Render_ArrayPaged_ClearAndRelease_ContourType()
{
    *(uintptr_t*)(this + 0x18) = 0;
    *(uintptr_t*)(this + 0x10) = 0;
    *(uintptr_t*)(this + 8) = 0;
    *(uintptr_t*)(this + 0x20) = 0;
}
}   // namespace ns_Scaleform_Render_ArrayPaged_ClearAndRelease_ContourType

// @f4 0x142476730  Scaleform/render/render_containers.h:199
namespace ns_Scaleform_Render_ArrayPaged_ClearAndRelease_GlyphFitter_VertexType {
class StandInClass {
public:
    void Scaleform_Render_ArrayPaged_ClearAndRelease_GlyphFitter_VertexType();
};

void StandInClass::Scaleform_Render_ArrayPaged_ClearAndRelease_GlyphFitter_VertexType()
{
    *(uintptr_t*)(this + 0x18) = 0;
    *(uintptr_t*)(this + 0x10) = 0;
    *(uintptr_t*)(this + 8) = 0;
    *(uintptr_t*)(this + 0x20) = 0;
}
}   // namespace ns_Scaleform_Render_ArrayPaged_ClearAndRelease_GlyphFitter_VertexType

// @f4 0x142476750  Scaleform/render/render_containers.h:503
namespace ns_Scaleform_Render_ArrayUnsafe_unsigned_char_ClearAndRelease {
struct Object
{
	char pad00[0x8];
	unsigned __int64 u8;
	unsigned __int64 u10;
};


void Scaleform_Render_ArrayUnsafe_unsigned_char_ClearAndRelease(Object* apThis)
{
	apThis->u8 = 0;
	apThis->u10 = 0;
}
}   // namespace ns_Scaleform_Render_ArrayUnsafe_unsigned_char_ClearAndRelease

// @f4 0x142476760  Scaleform/render/render_containers.h:503
// Scaleform_Render_ArrayUnsafe_short_ClearAndRelease: clears the two pointers at +8 and +0x10.

struct PointerPairHolder
{
    void Scaleform_Render_ArrayUnsafe_short_ClearAndRelease();

    void* unk00;
    void* first;
    void* second;
};

void PointerPairHolder::Scaleform_Render_ArrayUnsafe_short_ClearAndRelease()
{
    first = 0;
    second = 0;
}

// @f4 0x142476770  Scaleform/render/Render_GlyphFitter.cpp:84
struct Sizer {
    char pad[0x110]; float x, y, lastX, lastY;
    void Scaleform_Render_GlyphFitter_LineTo(float, float);
    void Scaleform_Render_GlyphFitter_ClosePath();
};
void Sizer::Scaleform_Render_GlyphFitter_ClosePath() {
    if (lastX != x || lastY != y) Scaleform_Render_GlyphFitter_LineTo(x, y);
}

// @f4 0x1424767b0  Scaleform/render/Render_GlyphFitter.h:72
// Does nothing (an empty override or callback).
void Scaleform_Render_GlyphFitter_FinalizePath()
{
}

// @f4 0x142476920  Scaleform/render/Render_GlyphFitter.h:66
namespace ns_Scaleform_Render_GlyphFitter_GetLastX {
// Scaleform::Render::GlyphFitter // src: PDB 1.10.155
struct GlyphFitter {
    char pad[0x118];
    float LastXf; // src: PDB 1.10.155
};

float Scaleform_Render_GlyphFitter_GetLastX(GlyphFitter* pGlyphFitter) // src: PDB 1.10.155
{
    return pGlyphFitter->LastXf;
}
}   // namespace ns_Scaleform_Render_GlyphFitter_GetLastX

// @f4 0x142476930  Scaleform/render/Render_GlyphFitter.h:67
namespace ns_Scaleform_Render_GlyphFitter_GetLastY {
// Scaleform_Render_GlyphFitter_GetLastY: returns the float at +0x11C.
// src: reasoned (name unknown)
struct GlyphFitter {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint32_t unk118;  // 118
    float    value;  // 11C

    float Scaleform_Render_GlyphFitter_GetLastY();
};

float GlyphFitter::Scaleform_Render_GlyphFitter_GetLastY()
{
    return value;
}
}   // namespace ns_Scaleform_Render_GlyphFitter_GetLastY

// @f4 0x142476940  Scaleform/render/Render_GlyphFitter.h:79
// Does nothing (an empty override or callback).
void Scaleform_Render_GlyphFitter_GetMesh()
{
}

// @f4 0x142476950  Scaleform/render/Render_GlyphFitter.h:76
// Returns a null value for this interface slot.
int Scaleform_Render_GlyphFitter_GetMeshCount()
{
    return 0;
}

// @f4 0x142476960  Scaleform/render/Render_GlyphFitter.h:78
// Scaleform_Render_GlyphFitter_GetMeshTriangleCount: returns zero; no arguments, no calls.
int Scaleform_Render_GlyphFitter_GetMeshTriangleCount()
{
    return 0;
}

// @f4 0x142476970  Scaleform/render/Render_GlyphFitter.h:77
int Scaleform_Render_GlyphFitter_GetMeshVertexCount()
{
    return 0;
}

// @f4 0x142476980  Scaleform/render/render_containers.h:220
namespace ns_Scaleform_Render_ArrayPaged_GetSize_GlyphFitter_VertexType {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* Scaleform_Render_ArrayPaged_GetSize_GlyphFitter_VertexType(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_Scaleform_Render_ArrayPaged_GetSize_GlyphFitter_VertexType

// @f4 0x142476990  Scaleform/render/render_containers.h:531
namespace ns_Scaleform_Render_ArrayUnsafe_unsigned_char_GetSize {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* Scaleform_Render_ArrayUnsafe_unsigned_char_GetSize(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_Scaleform_Render_ArrayUnsafe_unsigned_char_GetSize

// @f4 0x1424769a0  Scaleform/render/Render_GlyphFitter.h:81
// Does nothing (an empty override or callback).
void Scaleform_Render_GlyphFitter_GetTrianglesI16()
{
}

// @f4 0x1424769b0  Scaleform/render/Render_GlyphFitter.h:75
// Name unknown: trivial zero-returning leaf.
int Scaleform_Render_GlyphFitter_GetVertexCount() { return 0; }

// @f4 0x1424769c0  Scaleform/render/Render_GlyphFitter.h:80
// Returns zero.
int Scaleform_Render_GlyphFitter_GetVertices() { return 0; }

// @f4 0x1424769d0  Scaleform/render/Render_GlyphFitter.cpp:68
namespace ns_Scaleform_Render_GlyphFitter_LineTo {
namespace Scaleform {
namespace Render {

struct GlyphVertex
{
    int16_t x;
    int16_t y;
};

struct ContourRecord
{
    char pad00[4];
    uint32_t numVertices;
};

struct ContourArray
{
    char pad00[8];
    uint64_t size;               // 0x08
    uint64_t numPages;           // 0x10
    char pad18[0x20 - 0x18];
    ContourRecord** pages;       // 0x20
};

struct VertexArray
{
    char pad00[8];
    uint64_t size;               // 0x08
    uint64_t numPages;           // 0x10
    char pad18[0x20 - 0x18];
    GlyphVertex** pages;         // 0x20
};

void Scaleform_Render_ArrayPaged_allocPage_GlyphFitter_VertexType(void* vertices, uint64_t block);

class GlyphFitter
{
public:
    void LineTo(float x, float y);

private:
    char pad00[0x38];
    ContourArray contours;       // 0x38
    VertexArray vertices;        // 0x60
    char pad88[0x118 - 0x88];
    float lastXf;                // 0x118
    float lastYf;                // 0x11c
};

// src: PC_PDB_2019 0x1424769d0
void GlyphFitter::LineTo(float x, float y)
{
    VertexArray* pVertices = &vertices;
    uint64_t size = pVertices->size;
    GlyphVertex* last = &pVertices->pages[(size - 1) >> 4][(size - 1) & 0xf];

    GlyphVertex tv;
    tv.x = (int16_t)x;
    tv.y = (int16_t)y;
    if (tv.x != last->x || tv.y != last->y)
    {
        uint64_t block = size >> 4;
        if (block >= pVertices->numPages)
            Scaleform_Render_ArrayPaged_allocPage_GlyphFitter_VertexType(pVertices, block);
        pVertices->pages[block][pVertices->size & 0xf] = tv;
        ++pVertices->size;

        ContourArray* pContours = &contours;
        uint64_t contourIndex = pContours->size - 1;
        ++pContours->pages[contourIndex >> 2][contourIndex & 3].numVertices;
    }

    lastXf = x;
    lastYf = y;
}

} // namespace Render
} // namespace Scaleform
}   // namespace ns_Scaleform_Render_GlyphFitter_LineTo

// @f4 0x142476ab0  Scaleform/render/Render_GlyphFitter.cpp:51
namespace ns_Scaleform_Render_GlyphFitter_MoveTo {
struct ContourType
{
	uint32_t index;  // 00
	uint32_t type;   // 04
};

struct VertexType
{
	int16_t x;  // 00
	int16_t y;  // 02
};

struct HashTbl
{
	void PushBack(const ContourType& a_value);

	uint64_t      unk00;     // 00
	size_t        size;      // 08
	size_t        numPages;  // 10
	uint64_t      unk18;     // 18
	ContourType** pages;     // 20
};

struct LocalHashTbl
{
	void PushBack(const VertexType& a_value);

	uint64_t     unk00;     // 00
	size_t       size;      // 08
	size_t       numPages;  // 10
	uint64_t     unk18;     // 18
	VertexType** pages;     // 20
};

void* ReserveSlot(HashTbl* a_table, size_t a_page);
void* LocalReserveSlot(LocalHashTbl* a_table, size_t a_page);

inline void HashTbl::PushBack(const ContourType& a_value)
{
	size_t page = size >> 2;
	if (page >= numPages)
		ReserveSlot(this, page);
	pages[page][size & 3] = a_value;
	++size;
}

inline void LocalHashTbl::PushBack(const VertexType& a_value)
{
	size_t page = size >> 4;
	if (page >= numPages)
		LocalReserveSlot(this, page);
	pages[page][size & 0xF] = a_value;
	++size;
}

class GlyphFitter
{
public:
	void Scaleform_Render_GlyphFitter_MoveTo(float a_x, float a_y);

	uint8_t           unk000[0x38];
	HashTbl commands;  // 38
	LocalHashTbl vertices;  // 60
	uint8_t           unk088[0x88];
	float             lastX;     // 110
	float             lastY;     // 114
	float             startX;    // 118
	float             startY;    // 11C
};

void GlyphFitter::Scaleform_Render_GlyphFitter_MoveTo(float a_x, float a_y)
{
	ContourType c;
	c.index = static_cast<uint32_t>(vertices.size);
	c.type = 1;
	VertexType vertex;
	vertex.x = static_cast<int16_t>(a_x);
	vertex.y = static_cast<int16_t>(a_y);
	commands.PushBack(c);
	vertices.PushBack(vertex);
	lastX = a_x;
	lastY = a_y;
	startX = a_x;
	startY = a_y;
}
}   // namespace ns_Scaleform_Render_GlyphFitter_MoveTo

// @f4 0x142476bc0  Scaleform/render/render_containers.h:204
namespace ns_Scaleform_Render_ArrayPaged_PushBack_ContourType {
struct Object
{
    uint8_t unknown000[0x8];
    uint64_t count;
    uint64_t capacity;
    uint8_t unknown018[0x8];
    uint64_t** blocks;
};

void Scaleform_Render_ArrayPaged_allocPage_ContourType(Object* object, uint64_t blockIndex);

void Scaleform_Render_ArrayPaged_PushBack_ContourType(Object* object, uint64_t* val)
{
    uint64_t blockIndex = object->count >> 2;
    if (blockIndex >= object->capacity)
        Scaleform_Render_ArrayPaged_allocPage_ContourType(object, blockIndex);
    uint32_t slot = (uint32_t)object->count & 3;
    object->blocks[blockIndex][slot] = *val;
    ++object->count;
}
}   // namespace ns_Scaleform_Render_ArrayPaged_PushBack_ContourType

// @f4 0x142476c20  Scaleform/render/render_containers.h:204
uint64_t Scaleform_Render_ArrayPaged_allocPage_GlyphFitter_VertexType(uint64_t, uint64_t);

uint32_t Scaleform_Render_ArrayPaged_PushBack_GlyphFitter_VertexType(uint64_t self, uint64_t val)
{
    const uint64_t value151 = *reinterpret_cast<const uint64_t*>(self + 0x8);
    const uint64_t value291 = *reinterpret_cast<const uint64_t*>(self + 0x10);
    if (!((value151 >> 4) < value291)) {
        Scaleform_Render_ArrayPaged_allocPage_GlyphFitter_VertexType(self, (value151 >> 4));
    }
    const uint32_t value431 = *reinterpret_cast<const uint32_t*>(self + 0x8);
    const uint64_t value461 = *reinterpret_cast<const uint64_t*>(self + 0x20);
    const uint32_t value501 = *reinterpret_cast<const uint32_t*>(val);
    const uint64_t value521 = *reinterpret_cast<const uint64_t*>(value461 + ((value151 >> 4) * 8));
    *reinterpret_cast<uint32_t*>(value521 + (static_cast<uint64_t>((value431 & 15)) * 4)) = value501;
    *reinterpret_cast<uint64_t*>(self + 0x8) = (*reinterpret_cast<const uint64_t*>(self + 0x8) + 1);
    return value501;
}

// @f4 0x142476c80  Scaleform/render/render_containers.h:511
namespace ns_Scaleform_Render_ArrayUnsafe_unsigned_char_Resize {
struct Heap;
void* Scaleform_Render_LinearHeap_Alloc(Heap* heap, size_t size);

// A zero-filled byte buffer that only grows; its storage comes from a heap that is released as a whole.
struct GrowBuffer {
    void Scaleform_Render_ArrayUnsafe_unsigned_char_Resize(size_t newSize);

    Heap* heap;
    size_t size;
    void* data;
};

// Sets the buffer's size. Growing allocates a new zeroed block and copies the old contents into it.
void GrowBuffer::Scaleform_Render_ArrayUnsafe_unsigned_char_Resize(size_t newSize)
{
    if (newSize > size) {
        void* newData = Scaleform_Render_LinearHeap_Alloc(heap, newSize);
        memset(newData, 0, newSize);
        if (data && size) {
            memcpy(newData, data, size);
        }
        data = newData;
        size = newSize;
    } else {
        size = newSize;
    }
}
}   // namespace ns_Scaleform_Render_ArrayUnsafe_unsigned_char_Resize

// @f4 0x142476d00  Scaleform/render/render_containers.h:511
namespace ns_Scaleform_Render_ArrayUnsafe_short_Resize {
// Scaleform::Render::LinearHeap::Alloc  // src: PDB 1.10.155
extern "C" void* Scaleform_Render_LinearHeap_Alloc(void* pHeap, __int64 size);

// memset_0  // src: PDB 1.10.155
extern "C" void* memset_2(void* dest, int c, __int64 count);

// memcpy_0  // src: PDB 1.10.155
extern "C" void* memcpy_2(void* dest, const void* src, __int64 count);

// Scaleform::Render::ArrayUnsafe<short>  // src: PDB 1.10.155
struct ArrayUnsafe_short {
    void* pHeap;        // +0x00
    unsigned __int64 Size;       // +0x08
    short* Array;       // +0x10
};

// Scaleform::Render::ArrayUnsafe<short>::Resize  // src: PDB 1.10.155
void Scaleform_Render_ArrayUnsafe_short_Resize(ArrayUnsafe_short* thisPtr, unsigned __int64 size) {
    if (size > thisPtr->Size) {
        unsigned __int64 byteSize = size * 2;
        void* pNew = Scaleform_Render_LinearHeap_Alloc(thisPtr->pHeap, byteSize);
        memset_2(pNew, 0, byteSize);
        short* pOld = thisPtr->Array;
        if (pOld != nullptr) {
            unsigned __int64 oldSize = thisPtr->Size;
            if (oldSize != 0) {
                memcpy_2(pNew, pOld, oldSize * 2);
            }
        }
        thisPtr->Array = (short*)pNew;
        thisPtr->Size = size;
    } else {
        thisPtr->Size = size;
    }
}
}   // namespace ns_Scaleform_Render_ArrayUnsafe_short_Resize

// @f4 0x142476d90  Scaleform/render/Render_GlyphFitter.h:74
struct Arg1;

#pragma pack(push, 1)
struct Arg1
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned int u10;
	unsigned __int64 u14;
	unsigned int u1c;
};
#pragma pack(pop)

Arg1* Scaleform_Render_GlyphFitter_StretchTo(void*, Arg1* apArg1)
{
	apArg1->u0 = 0x3f800000;
	apArg1->u14 = 0x3f800000;
	apArg1->u8 = 0;
	apArg1->u10 = 0;
	apArg1->u1c = 0;
	return apArg1;
}

// @f4 0x142476db0  Scaleform/render/Render_GlyphFitter.h:73
// Does nothing (an empty override or callback).
void Scaleform_Render_GlyphFitter_Transform()
{
}

// @f4 0x142476dc0  Scaleform/render/render_containers.h:526
// A byte buffer with its length.  src: reasoned name
struct ByteBuffer
{
    char m_auGap00[8];  // +0x00
    size_t m_uLength;   // +0x08
    void* m_pData;      // +0x10
};

// Clears the buffer's payload.  src: reasoned name
void Scaleform_Render_ArrayUnsafe_unsigned_char_Zero(ByteBuffer* self)
{
    memset(self->m_pData, 0, self->m_uLength);
}

// @f4 0x142476dd0  Scaleform/render/render_containers.h:250
namespace ns_Scaleform_Render_ArrayPaged_allocPage_ContourType {
// Bucket directory table: entry count at +0x10, capacity at +0x18, slot array at +0x20.
struct HashTbl {
    void* allocator;
    unsigned char pad08[8];
    unsigned long long count;
    unsigned long long capacity;
    void** slots;
};

extern "C" void* Scaleform_Render_LinearHeap_Alloc(void* allocator, unsigned long long size);
extern "C" void* memcpy_2(void* dst, const void* src, unsigned long long size);

// src: reasoned name
void* ReserveSlot(HashTbl* table, unsigned long long nb)
{
    if (nb >= table->capacity) {
        if (table->slots != 0) {
            void** grown = (void**)Scaleform_Render_LinearHeap_Alloc(table->allocator, table->capacity * 16);
            memcpy_2(grown, table->slots, table->count * 8);
            table->slots = grown;
            table->capacity = table->capacity + table->capacity;
        } else {
            table->capacity = 0x4;
            table->slots = (void**)Scaleform_Render_LinearHeap_Alloc(table->allocator, 0x20);
        }
    }
    void* slot = Scaleform_Render_LinearHeap_Alloc(table->allocator, 0x20);
    table->slots[nb] = slot;
    table->count = table->count + 1;
    return slot;
}
}   // namespace ns_Scaleform_Render_ArrayPaged_allocPage_ContourType

// @f4 0x142476e70  Scaleform/render/render_containers.h:250
namespace ns_Scaleform_Render_ArrayPaged_allocPage_GlyphFitter_VertexType {
// Bucket directory table: entry count at +0x10, capacity at +0x18, slot array at +0x20.
struct LocalHashTbl {
    void* allocator;
    unsigned char pad08[8];
    unsigned long long count;
    unsigned long long capacity;
    void** slots;
};

extern "C" void* Scaleform_Render_LinearHeap_Alloc(void* allocator, unsigned long long size);
extern "C" void* memcpy_2(void* dst, const void* src, unsigned long long size);

// src: reasoned name
void* LocalReserveSlot(LocalHashTbl* table, unsigned long long nb)
{
    if (nb >= table->capacity) {
        if (table->slots != 0) {
            void** grown = (void**)Scaleform_Render_LinearHeap_Alloc(table->allocator, table->capacity * 16);
            memcpy_2(grown, table->slots, table->count * 8);
            table->slots = grown;
            table->capacity = table->capacity + table->capacity;
        } else {
            table->capacity = 0x10;
            table->slots = (void**)Scaleform_Render_LinearHeap_Alloc(table->allocator, 0x80);
        }
    }
    void* slot = Scaleform_Render_LinearHeap_Alloc(table->allocator, 0x40);
    table->slots[nb] = slot;
    table->count = table->count + 1;
    return slot;
}
}   // namespace ns_Scaleform_Render_ArrayPaged_allocPage_GlyphFitter_VertexType

// @f4 0x142476f10  Scaleform/render/Render_GlyphFitter.cpp:111
namespace ns_Scaleform_Render_GlyphFitter_computeBounds {
// src: PC_PDB_2019 0x142476f10
// Scaleform/Render/Render_GlyphFitter.cpp

namespace Scaleform
{
typedef unsigned __int64 UPInt;
typedef short SInt16;
typedef unsigned char UByte;

namespace Render
{
class MemoryHeap;

class LinearHeap
{
public:
    struct PageType;

    MemoryHeap* pHeap;
    PageType* pPagePool;
    PageType* pLastPage;
    UPInt MaxPages;
    UPInt Granularity;
};

template <class T, int PageSh, int PtrPoolInc>
class ArrayPaged
{
public:
    enum { PageSize = 1 << PageSh, PageMask = PageSize - 1 };

    UPInt GetSize() const { return Size; }
    const T& operator[](UPInt i) const { return Pages[i >> PageSh][i & PageMask]; }

private:
    LinearHeap* pHeap;
    UPInt Size;
    UPInt NumPages;
    UPInt MaxPages;
    T** Pages;
};

template <class T>
class ArrayUnsafe
{
public:
    LinearHeap* pHeap;
    UPInt Size;
    T* Data;
};

class TessBase
{
public:
    virtual ~TessBase() {}
};

class GlyphFitter : public TessBase
{
public:
    enum DirType
    {
        DirCW = 1,
        DirCCW = 2
    };

    struct ContourType
    {
        unsigned StartVertex;
        unsigned NumVertices;
    };

    struct VertexType
    {
        SInt16 x, y;
    };

    void computeBounds();

    int NominalFontHeight;
    LinearHeap LHeap;
    ArrayPaged<ContourType, 2, 4> Contours;
    ArrayPaged<VertexType, 4, 16> Vertices;
    ArrayUnsafe<UByte> Events;
    ArrayPaged<VertexType, 4, 16> LerpPairs;
    ArrayUnsafe<SInt16> LerpRampX;
    ArrayUnsafe<SInt16> LerpRampY;
    SInt16 MinX;
    SInt16 MinY;
    SInt16 MaxX;
    SInt16 MaxY;
    DirType Direction;
    int UnitsPerPixelX;
    int UnitsPerPixelY;
    int SnappedHeight;
    float StartX;
    float StartY;
    float LastXf;
    float LastYf;
};

void GlyphFitter::computeBounds()
{
    MinX = 32767;
    MinY = 32767;
    MaxX = -32767;
    MaxY = -32767;

    SInt16 minX = MinX;
    SInt16 minY = MinY;
    SInt16 maxX = MaxX;
    SInt16 maxY = MaxY;

    for (UPInt i = 0; i < Contours.GetSize(); ++i)
    {
        const ContourType& c = Contours[i];
        if (c.NumVertices > 2)
        {
            int sum = 0;
            VertexType v1 = Vertices[c.StartVertex + c.NumVertices - 1];
            for (UPInt j = 0; j < c.NumVertices; ++j)
            {
                const VertexType& v2 = Vertices[c.StartVertex + j];
                if (v2.x < minX) minX = v2.x;
                if (v2.y < minY) minY = v2.y;
                if (v2.x > maxX) maxX = v2.x;
                if (v2.y > maxY) maxY = v2.y;
                sum += v1.x * v2.y - v1.y * v2.x;
                v1 = v2;
            }
            if (minX < MinX || minY < MinY || maxX > MaxX || maxY > MaxY)
            {
                MinX = minX;
                MinY = minY;
                MaxX = maxX;
                MaxY = maxY;
                Direction = (sum > 0) ? DirCCW : DirCW;
            }
        }
    }
}
}
}
}   // namespace ns_Scaleform_Render_GlyphFitter_computeBounds

// @f4 0x1424770c0  Scaleform/render/Render_GlyphFitter.cpp:230
namespace ns_Scaleform_Render_GlyphFitter_computeLerpRamp {
// src: Scaleform GFx 4.3.28, Src/Render/Render_GlyphFitter.cpp, GlyphFitter::computeLerpRamp
// src: Scaleform GFx 4.3.28, Src/Render/Render_Containers.h (ArrayUnsafe), Src/Kernel/SF_ArrayPaged.h
// src: PC_PDB_2019 0x1424770c0

namespace Scaleform { namespace Render {

typedef size_t UPInt;
typedef short SInt16;
typedef unsigned char UByte;

class LinearHeap { public: void* Alloc(UPInt size); };

template<class T> class ArrayUnsafe
{
public:
    void Resize(UPInt size)
    {
        if(size > Size)
        {
            T* newArray = (T*)pHeap->Alloc(size * sizeof(T));
            memset(newArray, 0, size * sizeof(T));
            if (Array && Size)
                memcpy(newArray, Array, Size * sizeof(T));
            Array = newArray;
        }
        Size = size;
    }
    UPInt GetSize() const { return Size; }
    const T& operator [] (UPInt i) const { return Array[i]; }
          T& operator [] (UPInt i)       { return Array[i]; }
    LinearHeap* pHeap;
    UPInt       Size;
    T*          Array;
};

struct VertexType { SInt16 x, y; };

template<class T, int PageShift, int PtrPoolInc> class ArrayPaged
{
public:
    enum { PageSize = 1 << PageShift, PageMask = PageSize - 1 };
    void Scaleform_Render_ArrayPaged_allocPage_GlyphFitter_VertexType(UPInt nb);
    inline T* acquireDataPtr()
    {
        UPInt np = Size >> PageShift;
        if(np >= NumPages)
            Scaleform_Render_ArrayPaged_allocPage_GlyphFitter_VertexType(np);
        return Pages[np] + (Size & PageMask);
    }
    void Clear() { Size = 0; }
    void PushBack(const T& val) { *acquireDataPtr() = val; ++Size; }
    void PopBack() { if(Size) { --Size; } }
    UPInt GetSize() const { return Size; }
    T& operator [] (UPInt i) { return Pages[i >> PageShift][i & PageMask]; }
    T& At(UPInt i) { return Pages[i >> PageShift][i & PageMask]; }
    T& Back() { return At(Size - 1); }
    void* pHeap;
    UPInt Size;
    UPInt NumPages;
    UPInt MaxPages;
    T**   Pages;
};

class GlyphFitter
{
public:
    enum FitDir { FitX = 1, FitY = 2 };
    enum DirType { DirCW = 1, DirCCW = 2 };
    void computeLerpRamp(FitDir dir, int unitsPerPixel, int middle, int lowerCaseTop, int upperCaseTop);
    int snapToPixel(int x, int unitsPerPixel)
    {
        return (x + SnappedHeight) / unitsPerPixel * unitsPerPixel - SnappedHeight;
    }

    char pad0[8];
    int NominalFontHeight;
    char LHeapPad[40];
    char ContoursPad[40];
    char VerticesPad[40];
    ArrayUnsafe<UByte> Events;
    ArrayPaged<VertexType, 4, 16> LerpPairs;
    ArrayUnsafe<SInt16> LerpRampX;
    ArrayUnsafe<SInt16> LerpRampY;
    short MinX, MinY, MaxX, MaxY;
    int Direction;
    int UnitsPerPixelX;
    int UnitsPerPixelY;
    int SnappedHeight;
};

void GlyphFitter::computeLerpRamp(FitDir dir, int unitsPerPixel, int middle,
                                  int lowerCaseTop, int upperCaseTop)
{
    LerpPairs.Clear();
    VertexType lerpPair;

    lerpPair.x = SInt16(-SnappedHeight * 4);
    lerpPair.y = SInt16(-SnappedHeight * 4);
    LerpPairs.PushBack(lerpPair);

    int prev  = -32767;
    int top1  = lowerCaseTop;
    int top2  = upperCaseTop;
    int top1s = snapToPixel(top1 + unitsPerPixel, unitsPerPixel);
    int top2s = snapToPixel(top2 + unitsPerPixel, unitsPerPixel);
    int y, snapped;
    int minCoord = (dir == FitX) ? MinX : MinY;
    int minDist = unitsPerPixel + 1;
    UByte event;

    unsigned i;

    for(i = 0; i < Events.GetSize(); ++i)
    {
        y = int(i) + minCoord;
        event = Events[i];

        if(y <= middle || dir == FitX)
        {
            if(event & DirCW)
            {
                if(y > prev + minDist)
                {
                    snapped = snapToPixel(y + unitsPerPixel / 2 + 1, unitsPerPixel);
                    if(LerpPairs.Back().y != snapped)
                    {
                        lerpPair.x = (SInt16)y;
                        lerpPair.y = (SInt16)snapped;
                        LerpPairs.PushBack(lerpPair);
                    }
                    prev = y;
                }
            }
        }
        else
        {
            if(event & DirCCW)
            {
                bool done = false;
                if(top2)
                {
                    if(y >= top2 && y < top2 + minDist)
                    {
                        if(y <= prev + minDist ||
                           LerpPairs.Back().y + unitsPerPixel >= top2s)
                        {
                            LerpPairs.PopBack();
                        }
                        lerpPair.x = (SInt16)y;
                        lerpPair.y = (SInt16)top2s;
                        LerpPairs.PushBack(lerpPair);
                        prev = y;
                        done = true;
                    }
                    else
                    if(y >= top1 && y < top1 + minDist)
                    {
                        if(y <= prev + minDist ||
                           LerpPairs.Back().y + unitsPerPixel >= top1s)
                        {
                            LerpPairs.PopBack();
                        }
                        lerpPair.x = (SInt16)y;
                        lerpPair.y = (SInt16)top1s;
                        LerpPairs.PushBack(lerpPair);
                        prev = y;
                        done = true;
                    }
                }
                if(!done)
                {
                    snapped = snapToPixel(y + unitsPerPixel, unitsPerPixel);
                    if(y <= prev + minDist ||
                       LerpPairs.Back().y + unitsPerPixel >= snapped)
                    {
                        LerpPairs.PopBack();
                    }
                    lerpPair.x = (SInt16)y;
                    lerpPair.y = (SInt16)snapped;
                    LerpPairs.PushBack(lerpPair);
                    prev = y;
                }
            }
        }
    }

    lerpPair.x = SInt16(SnappedHeight * 4);
    lerpPair.y = SInt16(SnappedHeight * 4);
    LerpPairs.PushBack(lerpPair);

    ArrayUnsafe<SInt16>& ramp = (dir == FitX) ? LerpRampX : LerpRampY;
    ramp.Resize(Events.GetSize());

    VertexType v1 = LerpPairs[0];
    VertexType v2 = LerpPairs[1];
    unsigned topIdx = 2;
    for(i = 0; i < Events.GetSize(); ++i)
    {
        y = int(i) + minCoord;
        if(y >= v2.x && topIdx < LerpPairs.GetSize())
        {
            v1 = v2;
            v2 = LerpPairs[topIdx++];
        }
        ramp[i] = SInt16(v1.y + (y - v1.x) * (v2.y - v1.y) / (v2.x - v1.x) - minCoord);
    }
}

}}
}   // namespace ns_Scaleform_Render_GlyphFitter_computeLerpRamp

// @f4 0x142477540  Scaleform/render/render_containers.h:271
namespace ns_Scaleform_Render_ArrayPaged_dataPtr_ContourType {
struct ContourType
{
    uint64_t unknown000;
};

struct Object
{
    uint8_t unknown000[0x8];
    uint64_t count;
    uint64_t capacity;
    uint8_t unknown018[0x8];
    ContourType** blocks;
};

void Scaleform_Render_ArrayPaged_allocPage_ContourType(Object* object, uint64_t blockIndex);

ContourType* Scaleform_Render_ArrayPaged_dataPtr_ContourType(Object* object)
{
    uint64_t blockIndex = object->count >> 2;
    if (blockIndex >= object->capacity)
    {
        Scaleform_Render_ArrayPaged_allocPage_ContourType(object, blockIndex);
    }
    uint32_t slot = (uint32_t)object->count & 3;
    ContourType* block = object->blocks[blockIndex];
    return &block[slot];
}
}   // namespace ns_Scaleform_Render_ArrayPaged_dataPtr_ContourType

// @f4 0x142477580  Scaleform/render/render_containers.h:271
namespace ns_Scaleform_Render_ArrayPaged_dataPtr_GlyphFitter_VertexType {
struct VertexType
{
    uint32_t unknown000;
};

struct Object
{
    uint8_t unknown000[0x8];
    uint64_t count;
    uint64_t capacity;
    uint8_t unknown018[0x8];
    VertexType** blocks;
};

void Scaleform_Render_ArrayPaged_allocPage_GlyphFitter_VertexType(Object* object, uint64_t blockIndex);

VertexType* Scaleform_Render_ArrayPaged_dataPtr_GlyphFitter_VertexType(Object* object)
{
    uint64_t blockIndex = object->count >> 4;
    if (blockIndex >= object->capacity)
    {
        Scaleform_Render_ArrayPaged_allocPage_GlyphFitter_VertexType(object, blockIndex);
    }
    uint32_t slot = (uint32_t)object->count & 0xf;
    VertexType* block = object->blocks[blockIndex];
    return &block[slot];
}
}   // namespace ns_Scaleform_Render_ArrayPaged_dataPtr_GlyphFitter_VertexType

// @f4 0x1424775c0  Scaleform/render/Render_GlyphFitter.cpp:156
namespace ns_Scaleform_Render_GlyphFitter_detectEvents {
// src: Scaleform GFx 4.3.28, Src/Render/Render_GlyphFitter.cpp, GlyphFitter::detectEvents
// src: PC_PDB_2019 0x1424775c0

extern "C" void* memset(void*, int, size_t);

namespace Scaleform { namespace Render {

typedef size_t UPInt;
typedef unsigned char UByte;
typedef short SInt16;

class LinearHeap;

template<class T, unsigned PageSh, unsigned PtrPoolInc> class ArrayPaged
{
public:
    enum PageScale_e
    {
        PageShift = PageSh,
        PageSize  = 1 << PageShift,
        PageMask  = PageSize - 1
    };

    UPInt GetSize() const
    {
        return Size;
    }

    const T& operator [] (UPInt i) const
    {
        return Pages[i >> PageShift][i & PageMask];
    }

    T& operator [] (UPInt i)
    {
        return Pages[i >> PageShift][i & PageMask];
    }

private:
    LinearHeap* pHeap;
    UPInt       Size;
    UPInt       NumPages;
    UPInt       MaxPages;
    T**         Pages;
};

template<class T> class ArrayUnsafe
{
public:
    void Resize(UPInt size);

    void Zero()
    {
        memset(Array, 0, sizeof(T) * Size);
    }

    UPInt GetSize() const
    {
        return Size;
    }

    const T& operator [] (UPInt i) const { return Array[i]; }
          T& operator [] (UPInt i)       { return Array[i]; }
private:
    LinearHeap* pHeap;
    UPInt       Size;
    T*          Array;
};

class TessBase
{
    char padBase[8];
};

class GlyphFitter : public TessBase
{
public:
    enum DirType
    {
        DirCW  = 1,
        DirCCW = 2
    };

    enum FitDir
    {
        FitX = 1,
        FitY = 2
    };

    struct VertexType
    {
        SInt16 x,y;
    };

    struct ContourType
    {
        unsigned StartVertex;
        unsigned NumVertices;
    };

    void detectEvents(FitDir dir);

private:
    char                            pad0[48];
    ArrayPaged<ContourType, 2, 4>   Contours;
    ArrayPaged<VertexType, 4, 16>   Vertices;
    ArrayUnsafe<UByte>              Events;
    char                            pad1[88];
    SInt16                          MinX, MinY, MaxX, MaxY;
    DirType                         Direction;
};

void GlyphFitter::detectEvents(FitDir dir)
{
    unsigned i, j;
    int idx;
    int minCoord = (dir == FitX) ? MinX : MinY;

    Events.Resize((dir == FitX) ? MaxX - MinX + 1 : MaxY - MinY + 1);
    Events.Zero();

    for(i = 0; i < (unsigned)Contours.GetSize(); ++i)
    {
        const ContourType& c = Contours[i];
        if(c.NumVertices > 2)
        {
            Events[0] = DirCW | DirCCW;

            for(j = 0; j < c.NumVertices; ++j)
            {
                unsigned i1 = j;
                unsigned i2 = (j + 1) % c.NumVertices;
                unsigned i3 = (j + 2) % c.NumVertices;
                VertexType v1 = Vertices[c.StartVertex + i1];
                VertexType v2 = Vertices[c.StartVertex + i2];
                VertexType v3 = Vertices[c.StartVertex + i3];

                if(dir == FitX)
                {
                    SInt16 t;
                    t = v1.x; v1.x = -v1.y; v1.y = t;
                    t = v2.x; v1.x = -v2.y; v2.y = t;
                    t = v3.x; v1.x = -v3.y; v3.y = t;
                }

                bool done = false;
                if((v1.y >= v2.y && v3.y >= v2.y) ||
                   (v1.y <= v2.y && v3.y <= v2.y))
                {
                    idx = v2.y - minCoord;
                    if(v1.x <= v2.x && v2.x <= v3.x)
                    {
                        Events[idx] |= (Direction == DirCW)? DirCCW: DirCW;
                        done = true;
                    }
                    if(v1.x >= v2.x && v2.x >= v3.x)
                    {
                        Events[idx] |= (Direction == DirCW)? DirCW: DirCCW;
                        done = true;
                    }
                }

                if(!done)
                {
                    if(v1.y == v2.y)
                    {
                        idx = v2.y - minCoord;
                        if(v1.x < v2.x)
                            Events[idx] |= (Direction == DirCW)? DirCCW: DirCW;

                        if(v1.x > v2.x)
                            Events[idx] |= (Direction == DirCW)? DirCW: DirCCW;
                    }
                }
            }
        }
    }
}

}}
}   // namespace ns_Scaleform_Render_GlyphFitter_detectEvents

// @f4 0x142477830  Scaleform/render/Render_GlyphFitter.cpp:92
namespace ns_Scaleform_Render_GlyphFitter_removeDuplicateClosures {
// src: PC_PDB_2019 0x142477830
// Drops the closing vertex of a contour whose first and last vertex coincide.

typedef unsigned __int64 UPInt;

namespace Scaleform
{
namespace Render
{
    class TessBase
    {
    public:
        virtual ~TessBase();
    };

    class LinearHeap
    {
    private:
        char m_data[0x28];
    };

    struct ContourType
    {
        unsigned int StartVertex;
        unsigned int NumVertices;
    };

    struct VertexType
    {
        short X;
        short Y;
    };

    class ContourArray
    {
    public:
        ContourType& operator[](UPInt i) const
        {
            return *(ContourType*)((char*)m_ppPages[i >> 2] + (i & 3) * sizeof(ContourType));
        }
        UPInt GetSize() const { return m_uiSize; }
    private:
        char m_pad0[8];
        UPInt m_uiSize;
        char m_pad1[0x10];
        void** m_ppPages;
    };

    class VertexArray
    {
    public:
        VertexType& operator[](UPInt i) const
        {
            return *(VertexType*)((char*)m_ppPages[i >> 4] + (i & 15) * sizeof(VertexType));
        }
    private:
        char m_pad0[8];
        UPInt m_uiSize;
        char m_pad1[0x10];
        void** m_ppPages;
    };

    class GlyphFitter : public TessBase
    {
    public:
        void removeDuplicateClosures(void);
    private:
        int NominalFontHeight;
        LinearHeap LHeap;
        ContourArray Contours;
        VertexArray Vertices;
    };

    void GlyphFitter::removeDuplicateClosures(void)
    {
        for (unsigned int i = 0; i < Contours.GetSize(); ++i)
        {
            ContourType& kContour = Contours[i];
            if (kContour.NumVertices > 2)
            {
                VertexType& kFirst = Vertices[kContour.StartVertex];
                VertexType& kLast = Vertices[kContour.StartVertex + kContour.NumVertices - 1];
                if (kFirst.X == kLast.X && kFirst.Y == kLast.Y)
                    --kContour.NumVertices;
            }
        }
    }
}
}
}   // namespace ns_Scaleform_Render_GlyphFitter_removeDuplicateClosures
