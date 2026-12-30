// Functions of Scaleform/render/Render_Rasterizer in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stddef.h>
#include <string.h>
#include <math.h>
#include <cstddef>
#include <new>

// @f4 0x142451fd0  Scaleform/render/Render_Rasterizer.cpp:48
namespace ns_Scaleform_Render_Rasterizer_ctor {
// src: PC_PDB_2019 0x142451fd0
// Scaleform rasterizer construction: initializes the linear heap, the cell
// arrays and the rasterizer bounds, then builds both gamma tables.

namespace Scaleform
{
class MemoryHeap;

namespace Render
{

struct LinearHeap
{
    LinearHeap(MemoryHeap* apHeap, unsigned long long auiPageSize)
        : pHeap(apHeap), uiPageSize(auiPageSize), pUnk10(0), pUnk18(0), pUnk20(0)
    {
    }

    MemoryHeap* pHeap;              // 0x00
    unsigned long long uiPageSize;  // 0x08
    void* pUnk10;                   // 0x10
    void* pUnk18;                   // 0x18
    void* pUnk20;                   // 0x20
};

struct ArrayPagedCell
{
    ArrayPagedCell(LinearHeap* apHeap)
        : pHeap(apHeap), pUnk08(0), pUnk10(0), pUnk18(0), pUnk20(0)
    {
    }

    void* pHeap;   // 0x00
    void* pUnk08;  // 0x08
    void* pUnk10;  // 0x10
    void* pUnk18;  // 0x18
    void* pUnk20;  // 0x20
};

struct ArrayUnsafe
{
    ArrayUnsafe(LinearHeap* apHeap) : pHeap(apHeap), pData(0), uiSize(0) {}

    void* pHeap;                // 0x00
    void* pData;                // 0x08
    unsigned long long uiSize;  // 0x10
};

struct Cell
{
    Cell() { memset(this, 0, sizeof(Cell)); }

    int iX;      // 0x00
    int iY;      // 0x04
    int iUnk8;   // 0x08
    int iUnkC;   // 0x0c
};

class Rasterizer
{
public:
    Rasterizer(MemoryHeap* heap);

private:
    void setGamma(int iIndex, float fValue);

    void* pVptr;                  // 0x000
    LinearHeap LHeap;             // 0x008
    int FillRule;                 // 0x030
    float Gamma1;                 // 0x034
    float Gamma2;                 // 0x038
    unsigned char GammaLut[512];  // 0x03c
    unsigned int ui23C;           // 0x23c
    ArrayPagedCell Cells;         // 0x240
    ArrayUnsafe SortedCells;      // 0x268
    ArrayUnsafe SortedYs;         // 0x280
    Cell CurrCell;                // 0x298
    int MinX;                     // 0x2a8
    int MinY;                     // 0x2ac
    int MaxX;                     // 0x2b0
    int MaxY;                     // 0x2b4
    int StartX;                   // 0x2b8
    int StartY;                   // 0x2bc
    int LastX;                    // 0x2c0
    int LastY;                    // 0x2c4
    float LastXf;                 // 0x2c8
    float LastYf;                 // 0x2cc
};

}  // namespace Render
}  // namespace Scaleform

extern char Scaleform_Render_Rasterizer_vftable;

Scaleform::Render::Rasterizer::Rasterizer(Scaleform::MemoryHeap* heap)
    : pVptr((void*)&Scaleform_Render_Rasterizer_vftable),
      LHeap(heap, 0x2000),
      FillRule(0),
      Cells(&LHeap),
      SortedCells(&LHeap),
      SortedYs(&LHeap),
      CurrCell()
{
    StartX = 0;
    StartY = 0;
    LastX = 0;
    LastY = 0;
    LastXf = 0.0f;
    LastYf = 0.0f;

    CurrCell.iUnkC = 0;

    MinX = 0x7fffffff;
    MinY = 0x7fffffff;
    MaxX = (int)0x80000001;
    MaxY = (int)0x80000001;

    CurrCell.iX = 0x7fffffff;
    CurrCell.iY = 0x7fffffff;
    CurrCell.iUnk8 = 0;

    setGamma(0, 1.0f);
    Gamma1 = 1.0f;
    setGamma(1, 1.0f);
    Gamma2 = 1.0f;
}
}   // namespace ns_Scaleform_Render_Rasterizer_ctor

// @f4 0x142452170
namespace ns_Scaleform_Render_Rasterizer_scalar_deleting_dtor {
extern "C" void Scaleform_Render_LinearHeap_ClearAndRelease(void* self);
extern "C" void operator_delete_BGSAIWorldLocation(void* ptr);
extern "C" void* Scaleform_Render_TessBase_vftable;

struct Rasterizer {
    void* vtable;
    uint64_t unk08;
};

extern "C" Rasterizer* Scaleform_Render_Rasterizer_scalar_deleting_dtor(Rasterizer* self, uint32_t flags)
{
    Scaleform_Render_LinearHeap_ClearAndRelease(reinterpret_cast<uint8_t*>(self) + 8);
    self->vtable = &Scaleform_Render_TessBase_vftable;
    if (flags & 1) {
        operator_delete_BGSAIWorldLocation(self);
    }
    return self;
}
}   // namespace ns_Scaleform_Render_Rasterizer_scalar_deleting_dtor

// @f4 0x1424521b0  Scaleform/render/Render_Rasterizer.h:91
void Scaleform_Render_Rasterizer_LineTo();

void Scaleform_Render_Rasterizer_AddVertex(void)
{
    Scaleform_Render_Rasterizer_LineTo();
    return;
}

// @f4 0x1424521c0  Scaleform/render/Render_Rasterizer.cpp:59
namespace ns_Scaleform_Render_Rasterizer_Clear {
struct Rasterizer;

struct LinearHeap
{
	char data[0x240];
};

#pragma pack(push, 1)
struct Rasterizer
{
	char pad00[0x8];
	LinearHeap k8;
	unsigned __int64 u248;
	unsigned __int64 u250;
	unsigned __int64 u258;
	unsigned __int64 u260;
	char pad268[0x8];
	unsigned __int64 u270;
	unsigned __int64 u278;
	char pad280[0x8];
	unsigned __int64 u288;
	unsigned __int64 u290;
	unsigned int u298;
	unsigned __int64 u29c;
	unsigned int u2a4;
	unsigned int u2a8;
	unsigned int u2ac;
	unsigned int u2b0;
	unsigned int u2b4;
	unsigned __int64 u2b8;
	unsigned __int64 u2c0;
	unsigned __int64 u2c8;
};
#pragma pack(pop)

unsigned __int64 Scaleform_Render_LinearHeap_ClearAndRelease(void*);

void Scaleform_Render_Rasterizer_Clear(Rasterizer* apThis)
{
	apThis->u258 = 0;
	apThis->u250 = 0;
	apThis->u248 = 0;
	apThis->u260 = 0;
	apThis->u270 = 0;
	apThis->u278 = 0;
	apThis->u288 = 0;
	apThis->u290 = 0;
	unsigned __int64 r0 = Scaleform_Render_LinearHeap_ClearAndRelease(&apThis->k8);
	unsigned __int64 v0 = r0;
	apThis->u298 = 0x7fffffff;
	apThis->u29c = 0x7fffffff;
	apThis->u2a4 = 0;
	apThis->u2a8 = 0x7fffffff;
	apThis->u2ac = 0x7fffffff;
	apThis->u2b0 = 0x80000001;
	apThis->u2b4 = 0x80000001;
	apThis->u2b8 = 0;
	apThis->u2c0 = 0;
	apThis->u2c8 = 0;
}
}   // namespace ns_Scaleform_Render_Rasterizer_Clear

// @f4 0x1424522c0  Scaleform/render/Render_Rasterizer.cpp:127
namespace ns_Scaleform_Render_Rasterizer_ClosePath {
extern "C" void Scaleform_Render_Rasterizer_line(void* self, uint32_t a, uint32_t b, uint32_t c, uint32_t d);

struct Rasterizer {
    uint8_t unk00[0x2b8];
    uint32_t f2b8;
    uint32_t f2bc;
    uint32_t f2c0;
    uint32_t f2c4;
};

extern "C" void Scaleform_Render_Rasterizer_ClosePath(Rasterizer* self)
{
    uint32_t edx = self->f2c0;
    uint32_t r9d = self->f2b8;
    if (edx != r9d || self->f2c4 != self->f2bc) {
        uint32_t eax = self->f2bc;
        uint32_t r8d = self->f2c4;
        Scaleform_Render_Rasterizer_line(self, edx, r8d, r9d, eax);
        self->f2c0 = self->f2b8;
        self->f2c4 = self->f2bc;
    }
}
}   // namespace ns_Scaleform_Render_Rasterizer_ClosePath

// @f4 0x142452320  Scaleform/render/Render_Rasterizer.h:98
// Does nothing (an empty override or callback).
void Scaleform_Render_Rasterizer_FinalizePath()
{
}

// @f4 0x142452330  Scaleform/render/Render_Rasterizer.h:92
namespace ns_Scaleform_Render_Rasterizer_GetLastX {
// Returns the float at +0x2C8.

struct Rasterizer
{
	float Scaleform_Render_Rasterizer_GetLastX() const;

	uint64_t unk000;  // 000
	uint64_t unk008;  // 008
	uint64_t unk010;  // 010
	uint64_t unk018;  // 018
	uint64_t unk020;  // 020
	uint64_t unk028;  // 028
	uint64_t unk030;  // 030
	uint64_t unk038;  // 038
	uint64_t unk040;  // 040
	uint64_t unk048;  // 048
	uint64_t unk050;  // 050
	uint64_t unk058;  // 058
	uint64_t unk060;  // 060
	uint64_t unk068;  // 068
	uint64_t unk070;  // 070
	uint64_t unk078;  // 078
	uint64_t unk080;  // 080
	uint64_t unk088;  // 088
	uint64_t unk090;  // 090
	uint64_t unk098;  // 098
	uint64_t unk0A0;  // 0A0
	uint64_t unk0A8;  // 0A8
	uint64_t unk0B0;  // 0B0
	uint64_t unk0B8;  // 0B8
	uint64_t unk0C0;  // 0C0
	uint64_t unk0C8;  // 0C8
	uint64_t unk0D0;  // 0D0
	uint64_t unk0D8;  // 0D8
	uint64_t unk0E0;  // 0E0
	uint64_t unk0E8;  // 0E8
	uint64_t unk0F0;  // 0F0
	uint64_t unk0F8;  // 0F8
	uint64_t unk100;  // 100
	uint64_t unk108;  // 108
	uint64_t unk110;  // 110
	uint64_t unk118;  // 118
	uint64_t unk120;  // 120
	uint64_t unk128;  // 128
	uint64_t unk130;  // 130
	uint64_t unk138;  // 138
	uint64_t unk140;  // 140
	uint64_t unk148;  // 148
	uint64_t unk150;  // 150
	uint64_t unk158;  // 158
	uint64_t unk160;  // 160
	uint64_t unk168;  // 168
	uint64_t unk170;  // 170
	uint64_t unk178;  // 178
	uint64_t unk180;  // 180
	uint64_t unk188;  // 188
	uint64_t unk190;  // 190
	uint64_t unk198;  // 198
	uint64_t unk1A0;  // 1A0
	uint64_t unk1A8;  // 1A8
	uint64_t unk1B0;  // 1B0
	uint64_t unk1B8;  // 1B8
	uint64_t unk1C0;  // 1C0
	uint64_t unk1C8;  // 1C8
	uint64_t unk1D0;  // 1D0
	uint64_t unk1D8;  // 1D8
	uint64_t unk1E0;  // 1E0
	uint64_t unk1E8;  // 1E8
	uint64_t unk1F0;  // 1F0
	uint64_t unk1F8;  // 1F8
	uint64_t unk200;  // 200
	uint64_t unk208;  // 208
	uint64_t unk210;  // 210
	uint64_t unk218;  // 218
	uint64_t unk220;  // 220
	uint64_t unk228;  // 228
	uint64_t unk230;  // 230
	uint64_t unk238;  // 238
	uint64_t unk240;  // 240
	uint64_t unk248;  // 248
	uint64_t unk250;  // 250
	uint64_t unk258;  // 258
	uint64_t unk260;  // 260
	uint64_t unk268;  // 268
	uint64_t unk270;  // 270
	uint64_t unk278;  // 278
	uint64_t unk280;  // 280
	uint64_t unk288;  // 288
	uint64_t unk290;  // 290
	uint64_t unk298;  // 298
	uint64_t unk2A0;  // 2A0
	uint64_t unk2A8;  // 2A8
	uint64_t unk2B0;  // 2B0
	uint64_t unk2B8;  // 2B8
	uint64_t unk2C0;  // 2C0
	float unk2C8;  // 2C8
};

float Rasterizer::Scaleform_Render_Rasterizer_GetLastX() const
{
	return unk2C8;
}
}   // namespace ns_Scaleform_Render_Rasterizer_GetLastX

// @f4 0x142452340  Scaleform/render/Render_Rasterizer.h:93
float Scaleform_Render_Rasterizer_GetLastY(const void* self)
{
    return *reinterpret_cast<const float*>(static_cast<const unsigned char*>(self) + 0x2cc);
}

// @f4 0x142452350  Scaleform/render/Render_Rasterizer.h:105
// Does nothing (an empty override or callback).
void Scaleform_Render_Rasterizer_GetMesh()
{
}

// @f4 0x142452360  Scaleform/render/Render_Rasterizer.h:102
// Returns a null value for this interface slot.
int Scaleform_Render_Rasterizer_GetMeshCount()
{
    return 0;
}

// @f4 0x142452370  Scaleform/render/Render_Rasterizer.h:104
// Returns a null value for this interface slot.
int Scaleform_Render_Rasterizer_GetMeshTriangleCount()
{
    return 0;
}

// @f4 0x142452380  Scaleform/render/Render_Rasterizer.h:103
// Returns a null value for this interface slot.
int Scaleform_Render_Rasterizer_GetMeshVertexCount()
{
    return 0;
}

// @f4 0x142452390  Scaleform/kernel/sf_alg.h:689
namespace ns_Scaleform_Alg_ArrayAdaptor_Scaleform_Render_Rasterizer_Cell_GetSize {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* Scaleform_Alg_ArrayAdaptor_Scaleform_Render_Rasterizer_Cell_GetSize(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_Scaleform_Alg_ArrayAdaptor_Scaleform_Render_Rasterizer_Cell_GetSize

// @f4 0x1424523a0  Scaleform/render/render_containers.h:220
namespace ns_Scaleform_Render_ArrayPaged_GetSize_Rasterizer {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* Scaleform_Render_ArrayPaged_GetSize_Rasterizer(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_Scaleform_Render_ArrayPaged_GetSize_Rasterizer

// @f4 0x1424523b0  Scaleform/render/Render_Rasterizer.h:107
// Does nothing (an empty override or callback).
void Scaleform_Render_Rasterizer_GetTrianglesI16()
{
}

// @f4 0x1424523c0  Scaleform/render/Render_Rasterizer.h:101
// Returns a null value for this interface slot.
int Scaleform_Render_Rasterizer_GetVertexCount()
{
    return 0;
}

// @f4 0x1424523d0  Scaleform/render/Render_Rasterizer.h:106
// Stub that always returns zero.
int Scaleform_Render_Rasterizer_GetVertices()
{
    return 0;
}

// @f4 0x1424523e0  Scaleform/render/Render_Rasterizer.cpp:115
namespace ns_Scaleform_Render_Rasterizer_LineTo {
// The position block of the owning object: fixed-point (1/256 units) and floating-point copies.
struct FixedPosition
{
    int32_t fixedX;
    int32_t fixedY;
    float x;
    float y;
};

class Rasterizer;
void Scaleform_Render_Rasterizer_line(Rasterizer* object, int32_t oldX, int32_t oldY, int32_t newX, int32_t newY);

class Rasterizer
{
public:
    void Scaleform_Render_Rasterizer_LineTo(float x, float y);
};

// Sets the position, converts it to 1/256 fixed point and moves the object from the old fixed position to the new one.
void Rasterizer::Scaleform_Render_Rasterizer_LineTo(float x, float y)
{
    FixedPosition* position = (FixedPosition*)(this + 0x2c0);
    position->x = x;
    position->y = y;
    int32_t newX = (int32_t)(x * 256.0f);
    int32_t newY = (int32_t)(y * 256.0f);
    Scaleform_Render_Rasterizer_line(this, position->fixedX, position->fixedY, newX, newY);
    position->fixedY = newY;
    position->fixedX = newX;
}
}   // namespace ns_Scaleform_Render_Rasterizer_LineTo

// @f4 0x142452450  Scaleform/render/Render_Rasterizer.cpp:106
extern "C" float real_43800000;

struct Scaleform_Render_Rasterizer_MoveTo_Struct
{
    uint8_t unk000[0x2b8];
    int32_t unk2b8;
    int32_t unk2bc;
    int32_t unk2c0;
    int32_t unk2c4;
    float unk2c8;
    float unk2cc;
};

extern "C" void Scaleform_Render_Rasterizer_MoveTo(Scaleform_Render_Rasterizer_MoveTo_Struct* self, float x, float y)
{
    self->unk2c8 = x;
    x *= real_43800000;
    self->unk2cc = y;
    y *= real_43800000;
    int32_t ix = static_cast<int32_t>(x);
    self->unk2c0 = ix;
    self->unk2b8 = ix;
    int32_t iy = static_cast<int32_t>(y);
    self->unk2c4 = iy;
    self->unk2bc = iy;
}

// @f4 0x1424524a0  Scaleform/render/render_containers.h:204
namespace ns_Scaleform_Render_ArrayPaged_PushBack_Rasterizer {
struct Cell
{
    uint32_t fields[4];
};

struct Object
{
    uint8_t unknown000[0x8];
    uint64_t count;
    uint64_t capacity;
    uint8_t unknown018[0x8];
    Cell** blocks;
};

void Scaleform_Render_ArrayPaged_allocPage_Rasterizer(Object* object, uint64_t blockIndex);

void Scaleform_Render_ArrayPaged_PushBack_Rasterizer(Object* object, const Cell* val)
{
    uint64_t blockIndex = object->count >> 4;
    if (blockIndex >= object->capacity)
    {
        Scaleform_Render_ArrayPaged_allocPage_Rasterizer(object, blockIndex);
    }
    uint32_t slot = (uint32_t)object->count & 0xf;
    Cell* block = object->blocks[blockIndex];
    block[slot] = *val;
    ++object->count;
}
}   // namespace ns_Scaleform_Render_ArrayPaged_PushBack_Rasterizer

// @f4 0x142452510  Scaleform/render/render_containers.h:511
namespace ns_Scaleform_Render_ArrayUnsafe_Scaleform_Render_Rasterizer_Cell_Resize {
struct Arena;
struct Entry;

void* Scaleform_Render_LinearHeap_Alloc(Arena* arena, size_t bytes);
void* memset_2(void* destination, int value, size_t bytes);
void* memcpy_2(void* destination, const void* source, size_t bytes);

struct ArenaArray
{
    Arena* arena;
    size_t size;
    Entry** entries;

    void Scaleform_Render_ArrayUnsafe_Scaleform_Render_Rasterizer_Cell_Resize(size_t newSize);
};

void ArenaArray::Scaleform_Render_ArrayUnsafe_Scaleform_Render_Rasterizer_Cell_Resize(size_t newSize)
{
    if (newSize > size)
    {
        const size_t bytes = newSize * sizeof(*entries);
        Entry** resized = static_cast<Entry**>(Scaleform_Render_LinearHeap_Alloc(arena, bytes));
        memset_2(resized, 0, bytes);
        if (entries && size)
            memcpy_2(resized, entries, size * sizeof(*entries));
        entries = resized;
        size = newSize;
        return;
    }
    size = newSize;
}
}   // namespace ns_Scaleform_Render_ArrayUnsafe_Scaleform_Render_Rasterizer_Cell_Resize

// @f4 0x1424525b0  Scaleform/render/render_containers.h:511
// Scaleform_Render_ArrayUnsafe_Scaleform_Render_Rasterizer_SortedY_Resize: sets the length of an array of pointers. Growing takes a new block from the array's heap
// (Scaleform_Render_LinearHeap_Alloc), clears it, copies the old pointers into it and keeps it (the old block is left as it is); shrinking
// only changes the length. The array and its heap are private stand-ins in own words.

class ArrayHeap
{
public:
    void* Scaleform_Render_LinearHeap_Alloc(size_t size);
};

class PointerArray
{
public:
    void Scaleform_Render_ArrayUnsafe_Scaleform_Render_Rasterizer_SortedY_Resize(size_t length);

    ArrayHeap* heap;
    size_t count;
    void** items;
};

void PointerArray::Scaleform_Render_ArrayUnsafe_Scaleform_Render_Rasterizer_SortedY_Resize(size_t length)
{
    if (length > count)
    {
        size_t size = length * sizeof(void*);
        void** grown = static_cast<void**>(heap->Scaleform_Render_LinearHeap_Alloc(size));
        memset(grown, 0, size);
        if (items && count)
            memcpy(grown, items, count * sizeof(void*));
        items = grown;
    }
    count = length;
}

// @f4 0x142452650  Scaleform/render/Render_Rasterizer.cpp:92
namespace ns_Scaleform_Render_Rasterizer_SetGamma1 {
struct Rasterizer;

struct Rasterizer
{
	char pad00[0x34];
	float f34;
    void SetGamma1(float afArg1);
};

unsigned __int64 Scaleform_Render_Rasterizer_setGamma(Rasterizer*, unsigned int, float);

void Rasterizer::SetGamma1(float g)
{
	unsigned __int64 setGamma = Scaleform_Render_Rasterizer_setGamma(this, 0, g);
	unsigned __int64 v0 = setGamma;
	f34 = g;
}
}   // namespace ns_Scaleform_Render_Rasterizer_SetGamma1

// @f4 0x142452680  Scaleform/render/Render_Rasterizer.cpp:99
namespace ns_Scaleform_Render_Rasterizer_SetGamma2 {
struct Rasterizer;

struct Rasterizer
{
	char pad00[0x38];
	float f38;
    void SetGamma2(float afArg1);
};

unsigned __int64 Scaleform_Render_Rasterizer_setGamma(Rasterizer*, unsigned int, float);

void Rasterizer::SetGamma2(float g)
{
	unsigned __int64 setGamma = Scaleform_Render_Rasterizer_setGamma(this, 1, g);
	unsigned __int64 v0 = setGamma;
	f38 = g;
}
}   // namespace ns_Scaleform_Render_Rasterizer_SetGamma2

// @f4 0x1424526b0  Scaleform/render/Render_Rasterizer.cpp:369
namespace ns_Scaleform_Render_Rasterizer_SortCells {
// src: Scaleform GFx 4.3.28, Src/Render/Render_Rasterizer.cpp, Rasterizer::SortCells
// src: Scaleform GFx 4.3.28, Src/Render/Render_Containers.h (ArrayPaged, ArrayUnsafe), Src/Kernel/SF_Alg.h (ArrayAdaptor)
// src: PC_PDB_2019 0x1424526b0

extern "C" void* memset(void*, int, size_t);

namespace Scaleform {

typedef size_t UPInt;

namespace Render {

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

    typedef T ValueType;

    void PushBack(const T& val);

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
    typedef T ValueType;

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

class Rasterizer;

} // Render

namespace Alg {

template<class T> class ArrayAdaptor
{
public:
    typedef T ValueType;
    ArrayAdaptor() : Data(0), Size(0) {}
    ArrayAdaptor(T* ptr, UPInt size) : Data(ptr), Size(size) {}
    UPInt GetSize() const { return Size; }
    const T& operator [] (UPInt i) const { return Data[i]; }
          T& operator [] (UPInt i)       { return Data[i]; }
private:
    T*    Data;
    UPInt Size;
};

template<class Array, class Less>
void QuickSortSliced(Array& arr, UPInt start, UPInt end, Less less);

template<class Array, class Less>
void QuickSort(Array& arr, Less less)
{
    QuickSortSliced(arr, 0, arr.GetSize(), less);
}

} // Alg

namespace Render {

class Rasterizer
{
public:
    struct Cell
    {
        int x, y, Cover, Area;
    };

    struct SortedY
    {
        unsigned Start, Count;
    };

    bool SortCells();

    static bool Scaleform_Render_Rasterizer_cellXLess(const Cell* a, const Cell* b);

    char    pad0[576];
    ArrayPaged<Cell, 4, 16>  Cells;
    ArrayUnsafe<Cell*>       SortedCells;
    ArrayUnsafe<SortedY>     SortedYs;
    Cell    CurrCell;
    int     MinX;
    int     MinY;
    int     MaxX;
    int     MaxY;
};

bool Rasterizer::SortCells()
{
    if(CurrCell.Area | CurrCell.Cover)
    {
        Cells.PushBack(CurrCell);
    }
    CurrCell.x     = 0x7FFFFFFF;
    CurrCell.y     = 0x7FFFFFFF;
    CurrCell.Cover = 0;
    CurrCell.Area  = 0;

    if(Cells.GetSize() == 0)
        return false;
    if(SortedYs.GetSize())
        return true;

    SortedCells.Resize(Cells.GetSize());

    SortedYs.Resize(MaxY - MinY + 1);
    SortedYs.Zero();

    unsigned i;

    for(i = 0; i < Cells.GetSize(); i++)
    {
        SortedYs[Cells[i].y - MinY].Start++;
    }

    unsigned start = 0;
    for(i = 0; i < SortedYs.GetSize(); i++)
    {
        unsigned v = SortedYs[i].Start;
        SortedYs[i].Start = start;
        start += v;
    }

    for(i = 0; i < Cells.GetSize(); i++)
    {
        Cell*       pcell = &Cells[i];
        SortedY&    currY = SortedYs[pcell->y - MinY];
        SortedCells[currY.Start + currY.Count] = pcell;
        ++currY.Count;
    }

    for(i = 0; i < SortedYs.GetSize(); i++)
    {
        const SortedY& currY = SortedYs[i];
        if(currY.Count)
        {
            Alg::ArrayAdaptor<Cell*> sortedCells(&SortedCells[currY.Start], currY.Count);
            Alg::QuickSort(sortedCells, Scaleform_Render_Rasterizer_cellXLess);
        }
    }
    return true;
}

}}
}   // namespace ns_Scaleform_Render_Rasterizer_SortCells

// @f4 0x1424528c0  Scaleform/render/Render_Rasterizer.h:100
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

Arg1* Scaleform_Render_Rasterizer_StretchTo(void*, Arg1* apArg1)
{
	apArg1->u0 = 0x3f800000;
	apArg1->u14 = 0x3f800000;
	apArg1->u8 = 0;
	apArg1->u10 = 0;
	apArg1->u1c = 0;
	return apArg1;
}

// @f4 0x1424528e0  Scaleform/render/Render_Rasterizer.cpp:435
namespace ns_Scaleform_Render_Rasterizer_SweepScanline {
// src: PC_PDB_2019 0x1424528e0

namespace Scaleform {

class MemoryHeap;

namespace Render {

struct LinearHeap {
	MemoryHeap* pHeap;
	unsigned __int64 Granularity;
	void* pPagePool;
	void* pLastPage;
	unsigned __int64 MaxPages;
};

struct TessBase {
	void* unk00;
};

template<class T>
struct ArrayUnsafe {
	LinearHeap* pHeap;
	unsigned __int64 Size;
	T* Array;
};

template<class T>
struct ArrayPaged {
	LinearHeap* pHeap;
	unsigned __int64 Size;
	unsigned __int64 NumPages;
	unsigned __int64 MaxPages;
	T** Pages;
};

class Rasterizer : public TessBase {
public:
	struct Cell {
		int x;
		int y;
		int Cover;
		int Area;
	};

	struct SortedY {
		unsigned int Start;
		unsigned int Count;
	};

	enum FillRuleType {
		FillNonZero,
		FillEvenOdd
	};

	void SweepScanline(unsigned int scanline, unsigned char* pRaster, unsigned int numChannels, int gammaIdx) const;

	unsigned int CalcAlpha(int area, int gammaIdx) const
	{
		int cover = area >> 9;
		if (cover < 0)
			cover = -cover;
		if (FillRule == FillEvenOdd) {
			cover &= 0x1ff;
			if (cover > 0x100)
				cover = 0x200 - cover;
		}
		if (cover > 255)
			cover = 255;
		return GammaLut[gammaIdx][cover];
	}

	LinearHeap LHeap;
	FillRuleType FillRule;
	float Gamma1;
	float Gamma2;
	unsigned char GammaLut[2][256];
	ArrayPaged<Cell> Cells;
	ArrayUnsafe<Cell*> SortedCells;
	ArrayUnsafe<SortedY> SortedYs;
	Cell CurrCell;
	int MinX;
	int MinY;
	int MaxX;
	int MaxY;
	int StartX;
	int StartY;
	int LastX;
	int LastY;
	float LastXf;
	float LastYf;
};

void Rasterizer::SweepScanline(unsigned int scanline, unsigned char* pRaster, unsigned int numChannels, int gammaIdx) const
{
	if (scanline >= SortedYs.Size)
		return;

	unsigned int numCells = SortedYs.Array[scanline].Count;
	Cell* const* cells = &SortedCells.Array[SortedYs.Array[scanline].Start];
	int cover = 0;

	while (numCells) {
		const Cell* cell = *cells;
		int x = cell->x;
		int area = cell->Area;
		cover += cell->Cover;

		while (--numCells) {
			cell = *++cells;
			if (cell->x != x)
				break;
			area += cell->Area;
			cover += cell->Cover;
		}

		if (area) {
			unsigned int a = CalcAlpha((cover << 9) - area, gammaIdx);
			unsigned char* p = pRaster + (x - MinX) * numChannels;
			for (unsigned int i = 0; i < numChannels; ++i)
				p[i] = a;
			++x;
		}

		if (numCells) {
			if (cell->x > x) {
				unsigned int a = CalcAlpha(cover << 9, gammaIdx);
				if (a)
					memset(pRaster + (x - MinX) * numChannels, a, (cell->x - x) * numChannels);
			}
		}
	}
}

}
}
}   // namespace ns_Scaleform_Render_Rasterizer_SweepScanline

// @f4 0x142452a90  Scaleform/render/Render_Rasterizer.cpp:487
namespace ns_Scaleform_Render_Rasterizer_SweepScanlineThreshold {
// src: PC_PDB_2019 0x142452a90

namespace Scaleform {

class MemoryHeap;

namespace Render {

struct LinearHeap {
	MemoryHeap* pHeap;
	unsigned __int64 Granularity;
	void* pPagePool;
	void* pLastPage;
	unsigned __int64 MaxPages;
};

struct TessBase {
	void* unk00;
};

template<class T>
struct ArrayUnsafe {
	LinearHeap* pHeap;
	unsigned __int64 Size;
	T* Array;
};

template<class T>
struct ArrayPaged {
	LinearHeap* pHeap;
	unsigned __int64 Size;
	unsigned __int64 NumPages;
	unsigned __int64 MaxPages;
	T** Pages;
};

class Rasterizer : public TessBase {
public:
	struct Cell {
		int x;
		int y;
		int Cover;
		int Area;
	};

	struct SortedY {
		unsigned int Start;
		unsigned int Count;
	};

	enum FillRuleType {
		FillNonZero,
		FillEvenOdd
	};

	void SweepScanlineThreshold(unsigned int scanline, unsigned char* pRaster, unsigned int numChannels, unsigned int threshold) const;

	int CalcAlpha(int area) const
	{
		int cover = area >> 9;
		if (cover < 0)
			cover = -cover;
		if (FillRule == FillEvenOdd) {
			cover &= 0x1ff;
			if (cover > 0x100)
				cover = 0x200 - cover;
		}
		return cover;
	}

	LinearHeap LHeap;
	FillRuleType FillRule;
	float Gamma1;
	float Gamma2;
	unsigned char GammaLut[512];
	ArrayPaged<Cell> Cells;
	ArrayUnsafe<Cell*> SortedCells;
	ArrayUnsafe<SortedY> SortedYs;
	Cell CurrCell;
	int MinX;
	int MinY;
	int MaxX;
	int MaxY;
	int StartX;
	int StartY;
	int LastX;
	int LastY;
	float LastXf;
	float LastYf;
};

void Rasterizer::SweepScanlineThreshold(unsigned int scanline, unsigned char* pRaster, unsigned int numChannels, unsigned int threshold) const
{
	if (scanline >= SortedYs.Size)
		return;

	unsigned int numCells = SortedYs.Array[scanline].Count;
	Cell* const* cells = &SortedCells.Array[SortedYs.Array[scanline].Start];
	int cover = 0;

	while (numCells) {
		const Cell* cell = *cells;
		int x = cell->x;
		int area = cell->Area;
		cover += cell->Cover;

		while (--numCells) {
			cell = *++cells;
			if (cell->x != x)
				break;
			area += cell->Area;
			cover += cell->Cover;
		}

		if (area) {
			int alpha = CalcAlpha((cover << 9) - area);
			int a = alpha <= (int)threshold ? 0 : 255;
			if (a) {
				unsigned char* p = pRaster + (x - MinX) * numChannels;
				for (unsigned int i = 0; i < numChannels; ++i)
					p[i] = (unsigned char)a;
			}
			++x;
		}

		if (numCells) {
			if (cell->x > x) {
				int alpha = CalcAlpha(cover << 9);
				int a = alpha <= (int)threshold ? 0 : 255;
				if (a)
					memset(pRaster + (x - MinX) * numChannels, a, (cell->x - x) * numChannels);
			}
		}
	}
}

}
}
}   // namespace ns_Scaleform_Render_Rasterizer_SweepScanlineThreshold

// @f4 0x142452c30  Scaleform/render/Render_Rasterizer.h:99
// Does nothing (an empty override or callback).
void Scaleform_Render_Rasterizer_Transform()
{
}

// @f4 0x142452c40  Scaleform/render/render_containers.h:526
extern "C" {
    struct TargetObject {
        uint64_t unk00;
        uint64_t unk08;
        uint64_t unk10;
    };

    extern void memset_2(void* dest, void* src, size_t count);
}

void Scaleform_Render_ArrayUnsafe_Scaleform_Render_Rasterizer_SortedY_Zero(TargetObject* rcx) {
    void* r8 = (void*)rcx->unk08;
    void* rcx_val = (void*)rcx->unk10;
    size_t edx = 0;
    size_t count = (size_t)r8 << 3;

    memset_2(rcx_val, (void*)edx, count);
}

// @f4 0x142452c60  Scaleform/render/render_containers.h:250
extern void* Scaleform_Render_LinearHeap_Alloc(void*, size_t);

// src: REASONED allocates or grows the arena-backed pointer table and installs the allocated block at the requested index.
void InsertArenaPointerTableBlockOfSize100(uintptr_t* fields, size_t index) {
    if (index >= fields[3]) {
        if (fields[4]) {
            void* table = Scaleform_Render_LinearHeap_Alloc(reinterpret_cast<void*>(fields[0]), 16 * fields[3]);
            memcpy(table, reinterpret_cast<const void*>(fields[4]), 8 * fields[2]);
            fields[4] = reinterpret_cast<uintptr_t>(table);
            fields[3] *= 2;
        } else {
            fields[3] = 0x10;
            fields[4] = reinterpret_cast<uintptr_t>(Scaleform_Render_LinearHeap_Alloc(reinterpret_cast<void*>(fields[0]), 0x80));
        }
    }
    void* entry = Scaleform_Render_LinearHeap_Alloc(reinterpret_cast<void*>(fields[0]), 0x100);
    reinterpret_cast<void**>(fields[4])[index] = entry;
    ++fields[2];
}

// @f4 0x142452d90  Scaleform/render/Render_Rasterizer.h:175
bool Scaleform_Render_Rasterizer_cellXLess(const int* left, const int* right)
{
    return *left < *right;
}

// @f4 0x142452da0  Scaleform/render/render_containers.h:271
namespace ns_Scaleform_Render_ArrayPaged_dataPtr_Rasterizer {
struct Cell
{
    uint8_t unknown000[0x10];
};

struct Object
{
    uint8_t unknown000[0x8];
    uint64_t count;
    uint64_t blockCount;
    uint8_t unknown018[0x8];
    Cell** blocks;
};

void Scaleform_Render_ArrayPaged_allocPage_Rasterizer(Object* object, uint64_t blockIndex);

Cell* Scaleform_Render_ArrayPaged_dataPtr_Rasterizer(Object* object)
{
    uint64_t blockIndex = object->count >> 4;
    if (blockIndex >= object->blockCount)
    {
        Scaleform_Render_ArrayPaged_allocPage_Rasterizer(object, blockIndex);
    }
    uint32_t slot = (uint32_t)object->count & 0xf;
    Cell* block = object->blocks[blockIndex];
    return &block[slot];
}
}   // namespace ns_Scaleform_Render_ArrayPaged_dataPtr_Rasterizer

// @f4 0x142452de0  Scaleform/render/Render_Rasterizer.cpp:138
namespace ns_Scaleform_Render_Rasterizer_horLine {
struct RasterizerCell
{
    int x;
    int y;
    int Cover;
    int Area;
};

void Scaleform_Render_ArrayPaged_PushBack_Rasterizer(void* cells, RasterizerCell* cell);

struct Rasterizer
{
    char pad0[0x240];
    char Cells[0x58];
    RasterizerCell CurrCell;

    __forceinline void setCurrCell(int cellX, int cellY)
    {
        if ((CurrCell.x - cellX) | (CurrCell.y - cellY))
        {
            if (CurrCell.Area | CurrCell.Cover)
            {
                Scaleform_Render_ArrayPaged_PushBack_Rasterizer(Cells, &CurrCell);
            }
            CurrCell.x = cellX;
            CurrCell.y = cellY;
            CurrCell.Cover = 0;
            CurrCell.Area = 0;
        }
    }
    void horLine(int ey, int x1, int y1, int x2, int y2);
};

// Scaleform::Render::Rasterizer::horLine  // src: PDB 1.10.155
void Rasterizer::horLine(int ey, int x1, int y1, int x2, int y2)
{
    int ex1 = x1 >> 8;
    int ex2 = x2 >> 8;
    int fx1 = x1 & 0xff;
    int fx2 = x2 & 0xff;

    int delta, p, first, dx;
    int incr, lift, mod, rem;

    // Trivial case. Happens often.
    if (y1 == y2)
    {
        setCurrCell(ex2, ey);
        return;
    }

    // Everything is located in a single cell.
    if (ex1 == ex2)
    {
        delta = y2 - y1;
        CurrCell.Cover += delta;
        CurrCell.Area += (fx1 + fx2) * delta;
        return;
    }

    // A run of adjacent cells on the same horizontal line.
    p = (256 - fx1) * (y2 - y1);
    first = 256;
    incr = 1;
    dx = x2 - x1;
    if (dx < 0)
    {
        p = fx1 * (y2 - y1);
        first = 0;
        incr = -1;
        dx = -dx;
    }

    delta = p / dx;
    mod = p % dx;
    if (mod < 0)
    {
        delta--;
        mod += dx;
    }

    CurrCell.Cover += delta;
    CurrCell.Area += (fx1 + first) * delta;

    ex1 += incr;
    setCurrCell(ex1, ey);
    y1 += delta;

    if (ex1 != ex2)
    {
        p = 256 * (y2 - y1 + delta);
        lift = p / dx;
        rem = p % dx;
        if (rem < 0)
        {
            lift--;
            rem += dx;
        }
        mod -= dx;

        while (ex1 != ex2)
        {
            delta = lift;
            mod += rem;
            if (mod >= 0)
            {
                mod -= dx;
                delta++;
            }
            CurrCell.Cover += delta;
            CurrCell.Area += 256 * delta;
            y1 += delta;
            ex1 += incr;
            setCurrCell(ex1, ey);
        }
    }

    delta = y2 - y1;
    CurrCell.Cover += delta;
    CurrCell.Area += (fx2 - first + 256) * delta;
}
}   // namespace ns_Scaleform_Render_Rasterizer_horLine

// @f4 0x1424530b0  Scaleform/render/Render_Rasterizer.cpp:234
namespace ns_Scaleform_Render_Rasterizer_line {
// Adds one line of a shape outline to the anti-aliased cell rasterizer: walks
// the scanlines the line crosses and accumulates cover and area per cell.
// The algorithm is the cell rasterizer line() of Anti-Grain Geometry 2.x
// (Copyright (C) 2002-2005 Maxim Shemanarev, permissive licence: "Permission
// to copy, use, modify, sell and distribute this software is granted provided
// this copyright notice appears in all copies"); 24.8 fixed point coordinates.

struct Cell
{
    int32_t x;                   // +0x00
    int32_t y;                   // +0x04
    int32_t Cover;               // +0x08
    int32_t Area;                // +0x0c
};

struct CellStorage
{
    uint8_t unk00[0x58];
};

void Scaleform_Render_ArrayPaged_PushBack_Rasterizer(CellStorage* storage, Cell* cell);

class Rasterizer
{
public:
    void Scaleform_Render_Rasterizer_line(int32_t x1, int32_t y1, int32_t x2, int32_t y2);
    void Scaleform_Render_Rasterizer_horLine(int32_t ey, int32_t x1, int32_t y1, int32_t x2, int32_t y2);

    uint8_t     unk000[0x240];
    CellStorage storage;         // +0x240
    Cell  current;         // +0x298
    int32_t     minX;            // +0x2a8
    int32_t     minY;            // +0x2ac
    int32_t     maxX;            // +0x2b0
    int32_t     maxY;            // +0x2b4
};

void Rasterizer::Scaleform_Render_Rasterizer_line(int32_t x1, int32_t y1, int32_t x2, int32_t y2)
{
    int32_t dx = x2 - x1;
    int32_t dy = y2 - y1;
    int32_t ex1 = x1 >> 8;
    int32_t ey1 = y1 >> 8;
    int32_t ex2 = x2 >> 8;
    int32_t ey2 = y2 >> 8;
    int32_t fy1 = y1 & 0xff;
    int32_t fy2 = y2 & 0xff;
    int32_t x_to;
    int32_t p, rem, mod, lift, delta, first, incr;

    if (ex1 < minX) minX = ex1;
    if (ex1 > maxX) maxX = ex1;
    if (ey1 < minY) minY = ey1;
    if (ey1 > maxY) maxY = ey1;
    if (ex2 < minX) minX = ex2;
    if (ex2 > maxX) maxX = ex2;
    if (ey2 < minY) minY = ey2;
    if (ey2 > maxY) maxY = ey2;

    if ((current.x - (ex1)) | (current.y - ey1)) {

        if (current.Cover | current.Area)

            Scaleform_Render_ArrayPaged_PushBack_Rasterizer(&storage, &current);

        current.x = ex1;

        current.y = ey1;

        current.Cover = 0;

        current.Area = 0;

    }

    if (ey1 == ey2) {
        Scaleform_Render_Rasterizer_horLine(ey1, x1, fy1, x2, fy2);
        return;
    }

    incr = 1;
    if (dx == 0) {
        int32_t ex = x1 >> 8;
        int32_t two_fx = (x1 - (ex << 8)) << 1;
        int32_t area;

        first = 0x100;
        if (dy < 0) {
            first = 0;
            incr = -1;
        }

        delta = first - fy1;
        current.Cover += delta;
        current.Area += two_fx * delta;

        ey1 += incr;
        if ((current.x - (ex)) | (current.y - ey1)) {
            if (current.Cover | current.Area)
                Scaleform_Render_ArrayPaged_PushBack_Rasterizer(&storage, &current);
            current.x = ex;
            current.y = ey1;
            current.Cover = 0;
            current.Area = 0;
        }

        delta = first + first - 0x100;
        area = two_fx * delta;
        while (ey1 != ey2) {
            current.Cover = delta;
            current.Area = area;
            ey1 += incr;
            if ((current.x - (ex)) | (current.y - ey1)) {
                if (current.Cover | current.Area)
                    Scaleform_Render_ArrayPaged_PushBack_Rasterizer(&storage, &current);
                current.x = ex;
                current.y = ey1;
                current.Cover = 0;
                current.Area = 0;
            }
        }
        delta = fy2 - 0x100 + first;
        current.Cover += delta;
        current.Area += two_fx * delta;
        return;
    }

    p = (0x100 - fy1) * dx;
    first = 0x100;

    if (dy < 0) {
        p = fy1 * dx;
        first = 0;
        incr = -1;
        dy = -dy;
    }

    delta = p / dy;
    mod = p % dy;

    if (mod < 0) {
        delta--;
        mod += dy;
    }

    int32_t x_from = x1 + delta;
    Scaleform_Render_Rasterizer_horLine(ey1, x1, fy1, x_from, first);

    ey1 += incr;
    if ((current.x - (x_from >> 8)) | (current.y - ey1)) {
        if (current.Cover | current.Area)
            Scaleform_Render_ArrayPaged_PushBack_Rasterizer(&storage, &current);
        current.x = x_from >> 8;
        current.y = ey1;
        current.Cover = 0;
        current.Area = 0;
    }

    if (ey1 != ey2) {
        p = 0x100 * dx;
        lift = p / dy;
        rem = p % dy;

        if (rem < 0) {
            lift--;
            rem += dy;
        }
        mod -= dy;

        while (ey1 != ey2) {
            delta = lift;
            mod += rem;
            if (mod >= 0) {
                mod -= dy;
                delta++;
            }

            x_to = x_from + delta;
            Scaleform_Render_Rasterizer_horLine(ey1, x_from, 0x100 - first, x_to, first);
            x_from = x_to;

            ey1 += incr;
            if ((current.x - (x_from >> 8)) | (current.y - ey1)) {
                if (current.Cover | current.Area)
                    Scaleform_Render_ArrayPaged_PushBack_Rasterizer(&storage, &current);
                current.x = x_from >> 8;
                current.y = ey1;
                current.Cover = 0;
                current.Area = 0;
            }
        }
    }
    Scaleform_Render_Rasterizer_horLine(ey1, x_from, 0x100 - first, x2, fy2);
}
}   // namespace ns_Scaleform_Render_Rasterizer_line

// @f4 0x142453580  Scaleform/render/Render_Rasterizer.h:160
namespace ns_Scaleform_Render_Rasterizer_setCurrCell {
struct Sub { char pad[1]; };

struct Rasterizer
{
    char pad0[0x240];
    Sub sub;      // 0x240
    char pad1[0x298 - 0x241];
    uint32_t a;             // 0x298
    uint32_t b;             // 0x29c
    uint32_t c0;            // 0x2a0
    uint32_t c1;            // 0x2a4

    void Scaleform_Render_Rasterizer_setCurrCell(int newA, int newB);
};

void Scaleform_Render_ArrayPaged_PushBack_Rasterizer(Sub* sub, uint32_t* key);

void Rasterizer::Scaleform_Render_Rasterizer_setCurrCell(int x, int y)
{
    if ((a - x) | (b - y))
    {
        if (c0 | c1)
            Scaleform_Render_ArrayPaged_PushBack_Rasterizer(&sub, &a);
        a = x;
        b = y;
        c0 = 0;
        c1 = 0;
    }
}
}   // namespace ns_Scaleform_Render_Rasterizer_setCurrCell

// @f4 0x142453600  Scaleform/render/Render_Rasterizer.cpp:82
namespace ns_Scaleform_Render_Rasterizer_setGamma {
// src: PC_PDB_2019 0x142453600

namespace Scaleform
{
namespace Render
{

class Rasterizer
{
public:
    unsigned char m_unk00[0x3c];      // 0x00

private:
    void setGamma(int idx, float g);

public:
    unsigned char GammaLut[2][256];   // 0x3c
};

void Rasterizer::setGamma(int idx, float g)
{
    for (int i = 0; i < 256; ++i)
        GammaLut[idx][i] = (unsigned char)(powf(i / 255.0f, g) * 255.0f + 0.5f);
}

}
}
}   // namespace ns_Scaleform_Render_Rasterizer_setGamma
