// Functions of gamebryo/corelibs/nimain/NiParticlesData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiBound.h"
#include "NiPoint3.h"
#include "MemoryManager.h"
#include <math.h>
#include <cmath>

// @f4 0x141bd2420  gamebryo/corelibs/nimain/NiParticlesData.cpp:254
// NiParticlesData_LoadBinary: geometry data LoadBinary: reads the vertex count and flags, the vertex, normal,
// bound, colour, texture-coordinate and extra data arrays from the stream (older stream versions keep
// some arrays inline), then the consistency flags and the two radius values.

struct NiBinaryStream
{
    virtual void v00();
    virtual void v01();
    virtual void Seek();
    virtual void GetPosition();
    virtual void GetBufferInfo();
    virtual size_t DoRead(void* buffer, size_t bytes);
    size_t absolutePos;
};

struct NiStream
{
    char pad000[8];
    uint32_t version;
    char pad00c[0x38c];
    NiBinaryStream* istr;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* mm, int* state);

static inline void* HeapAlloc(size_t size) {
    if (MemoryManager_Instance_uiinitFence != 2) MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer.Allocate(size, 0, false);
}

struct NiColorA
{
    float r, g, b, a;
    static void* operator new[](size_t size) { return HeapAlloc(size); }
};

struct NiAdditionalGeometryData
{
    float u, v, w;
    static void* operator new[](size_t size) { return HeapAlloc(size); }
};


struct NiGeometryData
{
    char pad00[0x10];
    uint8_t keepFlags;
    uint8_t pad11;
    uint16_t vertexCount;
    uint16_t m_usDirtyFlags;
    uint8_t pad16[0xa];
    NiBound bound;
    NiColorA* colors;
    NiPoint3* vertices;
    NiColorA* normals;
    float* TextureA_Ptr;
    float* unk50;
    float* unk58;
    NiAdditionalGeometryData* texSets;
    NiColorA* extra;
    uint8_t* unk70;
    uint32_t extraCount;
    uint32_t unk7c;
    uint32_t unk80;
    float unk84;
    float unk88;
    uint16_t flags;
};

extern NiColorA NiQuaternion_IDENTITY;

void NiObject_LoadBinary(NiGeometryData* self, NiStream* stream);
void NiStream_GetGroupFromID(NiStream* stream, uint32_t id);
void* NiMalloc_uint64(size_t size);
void NiBound_LoadBinary(NiBound* bound, NiStream* stream);
void NiStream_ReadLinkID(NiStream* stream);
void NiQuaternion_LoadBinary(NiColorA* color, NiStream* stream);
void NiPoint3_LoadBinary(NiAdditionalGeometryData* set, NiStream* stream);
void NiColorA_LoadBinary(NiColorA* color, NiStream* stream);

static inline void StreamRead(NiStream* stream, void* value, size_t size)
{
    NiBinaryStream* s = stream->istr;
    s->absolutePos += s->DoRead(value, size);
}

template <class T>
static inline void StreamReadArray(NiStream* stream, T* data, uint32_t count)
{
    NiBinaryStream* s = stream->istr;
    s->absolutePos += s->DoRead(data, count * sizeof(T));
}

void NiParticlesData_LoadBinary(NiGeometryData* self, NiStream& stream)
{
    NiObject_LoadBinary(self, &stream);
    uint32_t uiID;
    StreamRead(&stream, &uiID, 4);
    NiStream_GetGroupFromID(&stream, uiID);
    StreamRead(&stream, &self->vertexCount, 2);
    uint8_t flagA;
    StreamRead(&stream, &flagA, 1);
    StreamRead(&stream, &flagA, 1);
    uint8_t flagB;
    StreamRead(&stream, &flagB, 1);
    self->vertices = (NiPoint3*)NiMalloc_uint64(self->vertexCount * sizeof(NiPoint3));
    memset(self->vertices, 0, self->vertexCount * sizeof(NiPoint3));
    uint16_t usunused;
    StreamRead(&stream, &usunused, 2);
    uint32_t uiunused;
    StreamRead(&stream, &uiunused, 4);
    StreamRead(&stream, &flagB, 1);
    NiBound_LoadBinary(&self->bound, &stream);
    uint8_t bHasColor;
    StreamRead(&stream, &bHasColor, 1);
    self->normals = (NiColorA*)NiMalloc_uint64(self->vertexCount * sizeof(NiColorA));
    StreamRead(&stream, &usunused, 2);
    NiStream_ReadLinkID(&stream);
    self->TextureA_Ptr = (float*)NiMalloc_uint64(self->vertexCount * sizeof(float));
    uint8_t bRadii;
    StreamRead(&stream, &bRadii, 1);
    if (bRadii && stream.version < 0x13) {
        StreamReadArray(&stream, self->TextureA_Ptr, self->vertexCount);
    } else {
        for (uint16_t i = 0; i < self->vertexCount; ++i) self->TextureA_Ptr[i] = 1.0f;
    }
    StreamRead(&stream, &self->m_usDirtyFlags, 2);
    uint8_t bSize;
    StreamRead(&stream, &bSize, 1);
    self->unk50 = (float*)NiMalloc_uint64(self->vertexCount * sizeof(float));
    for (uint16_t i = 0; i < self->vertexCount; ++i) self->unk50[i] = 1.0f;
    {
    if (self->keepFlags) {
        uint8_t flagD;
        StreamRead(&stream, &flagD, 1);
        self->colors = new NiColorA[self->vertexCount];
        if (flagD) {
            for (uint32_t i = 0; i < self->vertexCount; ++i) NiQuaternion_LoadBinary(&self->colors[i], &stream);
        } else {
            for (uint32_t i = 0; i < self->vertexCount; ++i) self->colors[i] = NiQuaternion_IDENTITY;
        }
    } else {
        uint8_t flagD;
        StreamRead(&stream, &flagD, 1);
        if (flagD) {
            self->colors = new NiColorA[self->vertexCount];
            if (stream.version < 0x13) {
                for (uint16_t i = 0; i < self->vertexCount; ++i) NiQuaternion_LoadBinary(&self->colors[i], &stream);
            }
        }
    }
    }
    {
    uint8_t hasUnk58;
    StreamRead(&stream, &hasUnk58, 1);
    if (hasUnk58) {
        self->unk58 = (float*)NiMalloc_uint64(self->vertexCount * sizeof(float));
        if (stream.version < 0x13) {
            for (uint16_t i = 0; i < self->vertexCount; ++i) StreamRead(&stream, &self->unk58[i], 4);
        }
    }
    }
    uint8_t bHasRotationAxes;
    StreamRead(&stream, &bHasRotationAxes, 1);
    if (bHasRotationAxes) {
        self->texSets = new NiAdditionalGeometryData[self->vertexCount];
        if (stream.version < 0x13) {
            for (uint16_t i = 0; i < self->vertexCount; ++i) NiPoint3_LoadBinary(&self->texSets[i], &stream);
        }
    }
    uint8_t bHasTextureIndices;
    StreamRead(&stream, &bHasTextureIndices, 1);
    if (bHasTextureIndices) {
        self->unk70 = (uint8_t*)NiMalloc_uint64(self->vertexCount);
        memset(self->unk70, 0, self->vertexCount);
    }
    StreamRead(&stream, &self->extraCount, 4);
    if (self->extraCount) {
        self->extra = (NiColorA*)NiMalloc_uint64(self->extraCount * sizeof(NiColorA));
        for (uint16_t i = 0; i < self->extraCount; ++i) NiColorA_LoadBinary(&self->extra[i], &stream);
    }
    StreamRead(&stream, &self->unk7c, 4);
    StreamRead(&stream, &self->flags, 2);
    StreamRead(&stream, &self->unk80, 4);
    StreamRead(&stream, &self->unk84, 4);
    StreamRead(&stream, &self->unk88, 4);
    if ((self->flags & 0x100) && self->unk84 == self->unk88) self->flags &= 0xfeff;
}

// @f4 0x141bd3460  gamebryo/corelibs/nimain/NiParticlesData.cpp:659
// Two arrays that belong to the same object: an array of 16-bit indexes, which this reorders, and
// the array of values the indexes point at, which this only ever reads.  The indexes are the only
// thing that moves.
struct SortData
{
    char pad0000[0x18];           // 0x00
    unsigned short* usRenderOrderA_pBuffer;      // 0x18
    char pad0020[0x18];           // 0x20
    float* fDepthA_pBuffer;                // 0x38
    void QuickSort(int begin, int end);
};

// One partition of [begin, end] around the value of the first index, then the same again on the
// nearer half; the further half is left to this function's own loop, so only the smaller side is
// ever short of a stack frame.
void SortData::QuickSort(int aiLeft, int aiRight)
{
    int left = aiLeft;
    int right = aiRight;

    for (;;)
    {
        int lo = left;
        int hi = right;
        unsigned short pivot = usRenderOrderA_pBuffer[(unsigned int)left];
        float pivotValue = fDepthA_pBuffer[pivot];

        while (left < right)
        {
            // Everything from here to the end of the step works through the index array as one
            // value: the scan that finds the element to move, and the placement it makes.
            while (pivotValue >= fDepthA_pBuffer[usRenderOrderA_pBuffer[(unsigned int)right]] &&
                   left < right)
            {
                --right;
            }

            if (left != right)
            {
                unsigned short* slots = usRenderOrderA_pBuffer;
                slots[(unsigned int)left] = slots[(unsigned int)right];
                ++left;
            }

            unsigned short* slots = usRenderOrderA_pBuffer;

            while (pivotValue <= fDepthA_pBuffer[slots[(unsigned int)left]] && left < right)
            {
                ++left;
            }

            if (left != right)
            {
                slots[(unsigned int)right] = slots[(unsigned int)left];
                --right;
            }
        }

        right = hi;
        usRenderOrderA_pBuffer[(unsigned int)left] = pivot;

        if (lo < left)
        {
            QuickSort(lo, left - 1);
        }

        if (hi <= left)
        {
            return;
        }

        ++left;
    }
}

// @f4 0x142aeff90  gamebryo/corelibs/nimain/NiQuaternion.inl:220
extern "C" float real_3f758559;
extern "C" float real_3f800a31;
extern "C" float ISQRT_ADDITIVE_CONSTANT_NiParticlesData;

void init_ISQRT_ADDITIVE_CONSTANT_NiParticlesData()
{
    float val1 = real_3f758559;
    float val2 = real_3f800a31;

    float sqrt_val = std::sqrt(val1);
    float result = val2 / sqrt_val;

    ISQRT_ADDITIVE_CONSTANT_NiParticlesData = result;
}

// @f4 0x142aeffb0  gamebryo/corelibs/nimain/NiQuaternion.inl:222
extern "C" float real_3f758559;
extern "C" float real_bf000000;
extern "C" float real_3f800a31;
extern "C" float ISQRT_FACTOR_NiParticlesData;

void init_ISQRT_FACTOR_NiParticlesData()
{
    float val1 = real_3f758559;
    float val2 = real_bf000000;
    float val3 = real_3f800a31;

    float sqrt_val = std::sqrt(val1);
    float product = sqrt_val * val1;
    float result = (val2 / product) * val3;

    ISQRT_FACTOR_NiParticlesData = result;
}
