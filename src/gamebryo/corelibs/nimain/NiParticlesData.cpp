// Functions of gamebryo/corelibs/nimain/NiParticlesData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include "NiPoint3.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include <stdint.h>
#include <xmmintrin.h>
#include "NiObject.h"
#include "NiPoint4.h"
#include "NiBound.h"
#include "shared/NiColorA.h"
#include "shared/NiQuaternion.h"

// @f4 0x141bd2b30  gamebryo/corelibs/nimain/NiParticlesData.cpp:473
extern void NiStream_GetObjectFromLinkID(void* value);

void NiParticlesData_LinkObject(void*, void* value)
{
    NiStream_GetObjectFromLinkID(value);
}

// @f4 0x141bd2b40  gamebryo/corelibs/nimain/NiParticlesData.cpp:480
void NiObject_RegisterStreamables();

void NiParticlesData_RegisterStreamables(void)
{
    NiObject_RegisterStreamables();
    return;
}

// @f4 0x141bd2b50  gamebryo/corelibs/nimain/NiParticlesData.cpp:485
namespace ns_NiParticlesData_SaveBinary {
struct NiBinaryStream {
    virtual ~NiBinaryStream();
    virtual operator bool() const = 0;
    virtual void Seek(ptrdiff_t offset) = 0;
    virtual size_t GetPosition() const;
    struct BufferInfo;
    virtual void GetBufferInfo(BufferInfo& info);
    virtual size_t DoRead(void* data, size_t size) = 0;
    virtual size_t DoWrite(const void* data, size_t size) = 0;
    size_t position;

    bool WriteBytes(const void* data, unsigned int size) {
        size_t written = DoWrite(data, size);
        position += written;
        return written == size;
    }

    template<class T>
    void Write(const T& value) {
        WriteBytes(&value, sizeof(value));
    }
};

struct NiStream {
    struct Methods {
        void* preceding[11];
        void (*saveLink)(NiStream*, const NiObject*);
    };
    const Methods* methods;
    uint8_t unknown08[0x398];
    NiBinaryStream* output;

    void SaveLink(const NiObject* object) { methods->saveLink(this, object); }
};


void NiObject_SaveBinary(NiObject*, NiStream&);
void NiBound_SaveBinary(const NiBound*, NiStream&);
void NiColorA_SaveBinary(const NiPoint4*, NiStream&);

class NiParticlesData : public NiObject {
public:
    uint8_t state10[2];
    uint16_t maxParticles, activeParticles;
    uint8_t state16[10];
    NiBound bound;
    struct NiQuaternion;
    NiQuaternion* rotations;
    uint8_t state38[8];
    NiColorA* colors;
    float* radii;
    float* sizes;
    float* rotationAngles;
    NiPoint3* rotationAxes;
    NiPoint4* subtextureOffsets;
    uint8_t* textureIndices;
    uint32_t numSubtextureOffsets;
    float aspectRatio, speedToAspect2, speed1, speed2;
    uint16_t aspectFlags;

    void SaveBinary(NiStream& stream);
};

// src: NiParticlesData RTTI, serializer slot and the NIF particle-data field order.
void NiParticlesData::SaveBinary(NiStream& stream)
{
    NiObject_SaveBinary(this, stream);
    uint32_t uiIgnoredGroupID = 0;
    stream.output->Write(uiIgnoredGroupID);
    stream.output->Write(maxParticles);
    uint8_t ucunused = 0;
    stream.output->Write(ucunused);
    stream.output->Write(ucunused);
    bool hasVertices = true;
    stream.output->Write(hasVertices);
    uint16_t usunused = 0;
    stream.output->Write(usunused);
    uint32_t uiunused = 0;
    stream.output->Write(uiunused);
    bool bHasNormal = false;
    stream.output->Write(bHasNormal);
    NiBound_SaveBinary(&bound, stream);
    bool bHasColor = colors != 0;
    stream.output->Write(bHasColor);
    stream.output->Write(usunused);
    stream.SaveLink(0);

    bool bRadii = radii != 0;
    stream.output->Write(bRadii);
    stream.output->Write(activeParticles);
    bool bSize = sizes != 0;
    stream.output->Write(bSize);
    bool bHasRotation = rotations != 0;
    stream.output->Write(bHasRotation);
    bool bHasRotationAngles = rotationAngles != 0;
    stream.output->Write(bHasRotationAngles);
    bool bHasRotationAxes = rotationAxes != 0;
    stream.output->Write(bHasRotationAxes);
    bool bHasTextureIndices = textureIndices != 0;
    stream.output->Write(bHasTextureIndices);
    stream.output->Write(numSubtextureOffsets);
    for (uint32_t i = 0; i < numSubtextureOffsets; ++i)
        NiColorA_SaveBinary(&subtextureOffsets[i], stream);
    stream.output->Write(aspectRatio);
    stream.output->Write(aspectFlags);
    stream.output->Write(speedToAspect2);
    stream.output->Write(speed1);
    stream.output->Write(speed2);
}
}   // namespace ns_NiParticlesData_SaveBinary

// @f4 0x141bd2ea0  gamebryo/corelibs/nimain/NiParticlesData.cpp:559
class NiParticlesData;

bool NiParticlesData_IsEqual(const NiParticlesData*)
{
    return false;
}

// @f4 0x141bd2eb0  gamebryo/corelibs/nimain/NiParticlesData.cpp:235
namespace ns_NiParticlesData_CreateObject {
struct HeapManager;
extern HeapManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern __declspec(thread) int etMemContextS;

void MemoryManager_UpdateInitState(HeapManager* manager, int* state);
void* MemoryManager_Allocate(HeapManager* manager, size_t size, uint32_t alignment, bool aligned);

// The thread's memory context, saved for restoring.
struct SavedContext {
    int context;
};

class NiParticlesData {
public:
    NiParticlesData* NiParticlesData_ctor();
    virtual ~NiParticlesData();
};

// Allocates and constructs a NiParticlesData under memory context 0x3b.
NiParticlesData* NiParticlesData_CreateObject()
{
    SavedContext saved = {etMemContextS};
    etMemContextS = 0x3b;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x90, 0, false);
    if (memory) {
        NiParticlesData* object = static_cast<NiParticlesData*>(memory)->NiParticlesData_ctor();
        etMemContextS = saved.context;
        return object;
    }
    etMemContextS = saved.context;
    return 0;
}
}   // namespace ns_NiParticlesData_CreateObject

// @f4 0x141bd2f40  gamebryo/corelibs/nimain/NiParticlesData.cpp:44
namespace ns_NiParticlesData_ctor_ushort {
struct NiPoint3 {
    float x;
    float y;
    float z;

    NiPoint3(const NiPoint3& other)
        : x(other.x)
        , y(other.y)
        , z(other.z)
    {
    }
};

extern "C" void* NiParticlesData_vftable;
extern "C" NiPoint3 NiPoint3_ZERO;
extern "C" void NiObject_ctor(void*);

struct NiObject {
    void* vftable;
    uint64_t refCount;

    NiObject()
    {
        NiObject_ctor(this);
    }
};

struct NiBound {
    NiPoint3 m_kCenter;
    float m_fRadius;

    NiBound()
        : m_kCenter(NiPoint3_ZERO)
        , m_fRadius(0.0f)
    {
    }
};

struct NiParticlesData : NiObject {
    bool m_bIsOldRotatingParticlesObject;
    uint16_t m_usVertices;
    uint16_t m_usActive;
    uint8_t pad16[10];
    NiBound m_kBound;
    NiQuaternion* m_pkRotations;
    NiPoint3* pPositions;
    NiColorA* pColors;
    float* m_pfRadii;
    float* m_pfSizes;
    float* m_pfRotationAngles;
    NiPoint3* m_pkRotationAxes;
    NiColorA* m_pkSubTextureOffsets;
    uint8_t* m_pucTextureIndices;
    uint32_t m_uiSubTextureOffsetCount;
    float fAspectRatio;
    float fSpeedToAspectAspect2;
    float fSpeedToAspectSpeed1;
    float fSpeedToAspectSpeed2;
    uint16_t usFlags;

    NiParticlesData(uint16_t usVertices);
};

NiParticlesData::NiParticlesData(uint16_t usVertices)
    : NiObject()
    , m_usVertices(usVertices)
    , m_usActive((vftable = &NiParticlesData_vftable, 0))
    , m_kBound()
    , m_pkRotations(0)
    , pPositions(0)
    , pColors(0)
    , m_pfRadii(0)
    , m_pfSizes(0)
    , m_pfRotationAngles(0)
    , m_pkRotationAxes(0)
    , m_pkSubTextureOffsets(0)
    , m_pucTextureIndices(0)
    , m_uiSubTextureOffsetCount(0)
    , fAspectRatio(1.0f)
    , fSpeedToAspectAspect2(1.0f)
    , fSpeedToAspectSpeed1(1.0f)
    , fSpeedToAspectSpeed2(1.0f)
    , usFlags(0)
{
    m_bIsOldRotatingParticlesObject = false;
}
}   // namespace ns_NiParticlesData_ctor_ushort

// @f4 0x141bd3000  gamebryo/corelibs/nimain/NiParticlesData.cpp:77
namespace ns_NiParticlesData_ctor {
struct Object2;

class NiQuaternion;
class NiPoint3;
class NiColorA;
struct NiParticlesData {
    void* vtable;
    uint64_t refCount;
    bool m_bIsOldRotatingParticlesObject;
    uint8_t pad11[0x1];
    uint16_t m_usVertices;
    int16_t m_usActive;
    uint8_t pad16[0xa];
    float boundX;
    float boundY;
    float boundZ;
    float boundRadius;
    NiQuaternion* m_pkRotations;
    NiPoint3* pPositions;
    NiColorA* pColors;
    float* m_pfRadii;
    float* m_pfSizes;
    float* m_pfRotationAngles;
    NiPoint3* m_pkRotationAxes;
    NiColorA* m_pkSubTextureOffsets;
    uint8_t* m_pucTextureIndices;
    uint32_t m_uiSubTextureOffsetCount;
    float fAspectRatio;
    float fSpeedToAspectAspect2;
    float fSpeedToAspectSpeed1;
    float fSpeedToAspectSpeed2;
    uint16_t usFlags;
};

extern float NiPoint3_ZERO;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;
extern int8_t NiParticlesData_vftable[];
void* NiObject_ctor(Object2*) throw();
NiParticlesData* NiParticlesData_ctor(NiParticlesData* self)
{
    auto t3 = (Object2*)self;
    NiObject_ctor((t3));
    auto t2 = (void**)self;
    (t2)[0] = NiParticlesData_vftable;
    auto t1 = (int8_t*)self;
    *(int32_t*)(0x12 + (t1)) = 0;
    self->boundX = NiPoint3_ZERO;
    self->boundY = NiPoint3_ZERO_y;
    self->boundZ = NiPoint3_ZERO_z;
    (&self->boundRadius)[0] = 0.0f;
    self->m_pkRotations = 0;
    self->pPositions = 0;
    self->pColors = 0;
    self->m_pfRadii = 0;
    self->m_pfSizes = 0;
    self->m_pfRotationAngles = 0;
    self->m_pkRotationAxes = 0;
    self->m_pkSubTextureOffsets = 0;
    self->m_pucTextureIndices = 0;
    (&self->m_uiSubTextureOffsetCount)[0] = 0;
    self->fAspectRatio = 1.0f;
    self->usFlags = 0;
    self->m_bIsOldRotatingParticlesObject = false;
    self->fSpeedToAspectAspect2 = 1.0f;
    self->fSpeedToAspectSpeed1 = 1.0f;
    self->fSpeedToAspectSpeed2 = 1.0f;
    return self;
}
}   // namespace ns_NiParticlesData_ctor

// @f4 0x141bd30b0  gamebryo/corelibs/nimain/NiParticlesData.cpp:91
namespace ns_NiParticlesData_dtor {
extern "C" void NiFree_NiMemoryDefines(void* ptr);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void* NiParticlesData_vftable;
extern "C" void* NiRefObject_vftable;
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer;
extern "C" volatile long NiRefObject_ms_uiObjects;

class NiQuaternion;
class NiPoint3;
class NiColorA;
struct NiParticlesData {
    void* vtable;
    uint8_t unk08[0x28];
    NiQuaternion* m_pkRotations;
    NiPoint3* pPositions;
    NiColorA* pColors;
    void* m_pfRadii;
    void* m_pfSizes;
    void* m_pfRotationAngles;
    NiPoint3* m_pkRotationAxes;
    NiColorA* m_pkSubTextureOffsets;
    void* m_pucTextureIndices;
};

extern "C" void NiParticlesData_dtor(NiParticlesData* self)
{
    self->vtable = &NiParticlesData_vftable;
    NiFree_NiMemoryDefines(self->pPositions);
    NiFree_NiMemoryDefines(self->pColors);
    NiFree_NiMemoryDefines(self->m_pfRadii);
    NiFree_NiMemoryDefines(self->m_pfSizes);
    NiFree_NiMemoryDefines(self->m_pfRotationAngles);

    void* p30 = self->m_pkRotations;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p30, false);

    void* p60 = self->m_pkRotationAxes;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p60, false);

    if (self->m_pucTextureIndices != nullptr) {
        NiFree_NiMemoryDefines(self->m_pucTextureIndices);
    }
    if (self->m_pkSubTextureOffsets != nullptr) {
        NiFree_NiMemoryDefines(self->m_pkSubTextureOffsets);
    }

    self->vtable = &NiRefObject_vftable;
    _InterlockedDecrement(&NiRefObject_ms_uiObjects);
}
}   // namespace ns_NiParticlesData_dtor

// @f4 0x141bd31a0  gamebryo/corelibs/nimain/NiParticlesData.cpp:613
namespace ns_NiParticlesData_SortData_ctor {
extern "C" void BSTArrayBase_ctor(void* self);
extern "C" void BSTArrayBase_InitialReserve(void* self, void* functor, uint32_t count, uint32_t itemSize);
extern "C" uint8_t BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];

struct SortData {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint8_t unk0c[4];
    uint8_t unk10[0x20];
    uint8_t unk30[0x20];
};

struct FunctorHolder {
    void* vtbl;
    void* allocator;
};

extern "C" SortData* NiParticlesData_SortData_ctor(SortData* self, uint32_t auiVerts, const uint32_t* arDir)
{
    self->unk00 = arDir[0];
    self->unk04 = arDir[1];
    self->unk08 = arDir[2];

    uint8_t* a = self->unk10;
    *reinterpret_cast<void**>(a) = nullptr;
    *reinterpret_cast<void**>(a + 8) = nullptr;
    *reinterpret_cast<uint32_t*>(a + 0x10) = 0;
    BSTArrayBase_ctor(a + 0x18);

    void* vtbl = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
    FunctorHolder f1;
    f1.vtbl = vtbl;
    f1.allocator = a;
    BSTArrayBase_InitialReserve(a + 0x18, &f1, auiVerts, 2);

    uint8_t* b = self->unk30;
    *reinterpret_cast<void**>(b) = nullptr;
    *reinterpret_cast<void**>(b + 8) = nullptr;
    *reinterpret_cast<uint32_t*>(b + 0x10) = 0;
    BSTArrayBase_ctor(b + 0x18);

    f1.vtbl = vtbl;
    f1.allocator = b;
    BSTArrayBase_InitialReserve(b + 0x18, &f1, auiVerts, 4);

    return self;
}
}   // namespace ns_NiParticlesData_SortData_ctor

// @f4 0x141bd3270  gamebryo/corelibs/nimain/NiParticlesData.cpp:624
namespace ns_NiParticlesData_SortData_Sort {
// Builds the render order for a particle system: the vertices are first given the
// identity order 0..auiActive-1, then a depth per vertex is produced by projecting
// the vertex position onto the sort direction, and the order is sorted by that depth
// so the list can be drawn back to front. Depth sorting only makes sense with more
// than one vertex, and sorting zero or one vertex would be wasted work.


class UshortArrayScrap : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    bool SetSize(unsigned int count);
    void clear() { if (data) size=0; }
    unsigned short& operator[](unsigned int index) { return static_cast<unsigned short*>(data)[index]; }
};
class FloatArrayScrap : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    bool SetSize(unsigned int count);
    void clear() { if (data) size=0; }
    float& operator[](unsigned int index) { return static_cast<float*>(data)[index]; }
};
class NiParticlesData {
public:
    class SortData {
    public:
        NiPoint3 SortDir;              // direction the depths are measured along
        UshortArrayScrap usRenderOrderA;   // vertex indices, back to front
        FloatArrayScrap fDepthA;           // depth of each vertex
        void Sort(unsigned int auiActive, const NiPoint3* apVerts);
    protected:
        void QuickSort(int left, int right);
    };
};

// src: PC_PDB_2019 0x141bd3270
void NiParticlesData::SortData::Sort(unsigned int auiActive, const NiPoint3* apVerts) {
    // Start from the identity order, so a failed or skipped sort still draws every vertex.
    usRenderOrderA.clear();
    usRenderOrderA.SetSize(auiActive);
    for (unsigned int index=0; index<auiActive; ++index)
        usRenderOrderA[index]=static_cast<unsigned short>(index);

    if (auiActive>1) {
        // One depth per vertex: how far along the sort direction it sits.
        fDepthA.clear();
        fDepthA.SetSize(auiActive);
        for (unsigned int index=0, count=auiActive; index<count; ++index)
            fDepthA[index]=SortDir*apVerts[index];

        // Order the indices by those depths, farthest first.
        QuickSort(0,auiActive-1);
    }
}
}   // namespace ns_NiParticlesData_SortData_Sort

// @f4 0x141bd3580  gamebryo/corelibs/nimain/NiParticlesData.cpp:126
namespace ns_NiParticlesData_ReplaceRadii {
void NiFree_NiMemoryDefines(void* memory);  // NiFree

struct NiParticlesData {
    char unk00[0x48];
    void* m_pfRadii;  // 48
    void ReplaceRadii(void* buffer);
};

// src: reasoned; frees the old +0x48 buffer (NiFree) and takes the new one. Name unknown.
void NiParticlesData::ReplaceRadii(void* pfRadii)
{
    NiFree_NiMemoryDefines(m_pfRadii);
    m_pfRadii = pfRadii;
}
}   // namespace ns_NiParticlesData_ReplaceRadii

// @f4 0x141bd35b0  gamebryo/corelibs/nimain/NiParticlesData.cpp:136
namespace ns_NiParticlesData_ReplaceSizes {
void NiFree_NiMemoryDefines(void* memory);  // NiFree

struct NiParticlesData {
    char unk00[0x50];
    void* m_pfSizes;  // 50
    void ReplaceSizes(void* buffer);
};

// src: reasoned; frees the old +0x50 buffer (NiFree) and takes the new one. Name unknown.
void NiParticlesData::ReplaceSizes(void* pfSizes)
{
    NiFree_NiMemoryDefines(m_pfSizes);
    m_pfSizes = pfSizes;
}
}   // namespace ns_NiParticlesData_ReplaceSizes

// @f4 0x141bd35e0  gamebryo/corelibs/nimain/NiParticlesData.cpp:146
namespace ns_NiParticlesData_ReplaceRotations {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;

class NiQuaternion;
struct NiParticlesData {
    uint8_t unk00[0x30];
    void* m_pkRotations;
};

extern "C" void NiParticlesData_ReplaceRotations(NiParticlesData* self, NiQuaternion* pkRotations)
{
    void* old = self->m_pkRotations;
    if (MemoryManager_Instance_uiinitFence != 2U) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, old, false);
    self->m_pkRotations = pkRotations;
}
}   // namespace ns_NiParticlesData_ReplaceRotations

// @f4 0x141bd3650  gamebryo/corelibs/nimain/NiParticlesData.cpp:152
namespace ns_NiParticlesData_ReplaceRotationAngles {
void NiFree_NiMemoryDefines(void* memory);  // NiFree

struct NiParticlesData {
    char unk00[0x58];
    void* m_pfRotationAngles;  // 58
    void ReplaceRotationAngles(void* buffer);
};

// src: reasoned; frees the old +0x58 buffer (NiFree) and takes the new one. Name unknown.
void NiParticlesData::ReplaceRotationAngles(void* pfRotationAngles)
{
    NiFree_NiMemoryDefines(m_pfRotationAngles);
    m_pfRotationAngles = pfRotationAngles;
}
}   // namespace ns_NiParticlesData_ReplaceRotationAngles

// @f4 0x141bd3680  gamebryo/corelibs/nimain/NiParticlesData.cpp:162
namespace ns_NiParticlesData_ReplaceRotationAxes {
struct NiParticlesData;

struct NiParticlesData
{
	char pad00[0x60];
	unsigned __int64 m_pkRotationAxes;
    void ReplaceRotationAxes(unsigned __int64 auiArg1);
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void*, void*);

void NiParticlesData::ReplaceRotationAxes(unsigned __int64 pkRotationAxes)
{
	unsigned __int64 u602 = m_pkRotationAxes;
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	MemoryManager_Instance_cbuffer.Deallocate((void*)u602, false);
	m_pkRotationAxes = pkRotationAxes;
}
}   // namespace ns_NiParticlesData_ReplaceRotationAxes

// @f4 0x141bd36f0  gamebryo/corelibs/nimain/NiParticlesData.cpp:169
namespace ns_NiParticlesData_ReplaceTextureIndices {
void NiFree_NiMemoryDefines(void* memory);  // NiFree

struct NiParticlesData {
    char unk00[0x70];
    void* m_pucTextureIndices;  // 70
    void ReplaceTextureIndices(void* buffer);
};

// src: reasoned; frees the old +0x70 buffer (NiFree) and takes the new one. Name unknown.
void NiParticlesData::ReplaceTextureIndices(void* pucTextureIndices)
{
    NiFree_NiMemoryDefines(m_pucTextureIndices);
    m_pucTextureIndices = pucTextureIndices;
}
}   // namespace ns_NiParticlesData_ReplaceTextureIndices

// @f4 0x141bd3720  gamebryo/corelibs/nimain/NiParticlesData.cpp:179
namespace ns_NiParticlesData_ReplaceSubTextureOffsets {
void NiFree(void* pointer);

class NiColorA;
struct NiParticlesData
{
    uint8_t unknown000[0x68];
    void* m_pkSubTextureOffsets;
    uint8_t unknown070[0x8];
    uint32_t m_uiSubTextureOffsetCount;
    void ReplaceSubTextureOffsets(NiColorA* replacement, uint32_t count);
};

void NiParticlesData::ReplaceSubTextureOffsets(NiColorA* pkSubTextureOffsets, uint32_t auiSubTextureOffsetCount)
{
    NiFree(m_pkSubTextureOffsets);
    m_pkSubTextureOffsets = pkSubTextureOffsets;
    m_uiSubTextureOffsetCount = auiSubTextureOffsetCount < 0x100 ? auiSubTextureOffsetCount : 0x100;
}
}   // namespace ns_NiParticlesData_ReplaceSubTextureOffsets

// @f4 0x141bd3770  gamebryo/corelibs/nimain/NiParticlesData.cpp:189
namespace ns_NiParticlesData_RemoveParticle {


extern float NiPoint3_ZERO;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;

// NiParticlesData  // src: PDB 1.10.155
struct NiParticlesData
{
    char base[0x14];
    unsigned short m_usActive;      // 0x14
    char pad0[0x1a];                // 0x16 - 0x2f
    NiQuaternion *m_pkRotations;    // 0x30
    NiPoint3 *pPositions;           // 0x38
    NiColorA *pColors;              // 0x40
    float *m_pfRadii;               // 0x48
    float *m_pfSizes;               // 0x50
    float *m_pfRotationAngles;      // 0x58
    NiPoint3 *m_pkRotationAxes;     // 0x60
    char pad1[8];                   // 0x68 - 0x6f (m_pkSubTextureOffsets)
    unsigned char *m_pucTextureIndices; // 0x70
};

// NiParticlesData::RemoveParticle  // src: PDB 1.10.155
void NiParticlesData_RemoveParticle(NiParticlesData *thisPtr, unsigned short usParticle)
{
    unsigned short active = thisPtr->m_usActive;
    if (active != 0)
    {
        unsigned short last = active - 1;
        if (usParticle != last)
        {
            thisPtr->pPositions[usParticle] = thisPtr->pPositions[last];
            NiPoint3 *positions = thisPtr->pPositions;
            positions[last].x = NiPoint3_ZERO;
            positions[last].y = NiPoint3_ZERO_y;
            positions[last].z = NiPoint3_ZERO_z;

            NiColorA *pColors = thisPtr->pColors;
            if (pColors != nullptr)
            {
                pColors[usParticle] = pColors[last];
            }
            float *m_pfRadii = thisPtr->m_pfRadii;
            if (m_pfRadii != nullptr)
            {
                m_pfRadii[usParticle] = m_pfRadii[last];
            }
            float *m_pfSizes = thisPtr->m_pfSizes;
            if (m_pfSizes != nullptr)
            {
                m_pfSizes[usParticle] = m_pfSizes[last];
            }
            NiQuaternion *m_pkRotations = thisPtr->m_pkRotations;
            if (m_pkRotations != nullptr)
            {
                m_pkRotations[usParticle] = m_pkRotations[last];
            }
            float *m_pfRotationAngles = thisPtr->m_pfRotationAngles;
            if (m_pfRotationAngles != nullptr)
            {
                m_pfRotationAngles[usParticle] = m_pfRotationAngles[last];
            }
            NiPoint3 *m_pkRotationAxes = thisPtr->m_pkRotationAxes;
            if (m_pkRotationAxes != nullptr)
            {
                m_pkRotationAxes[usParticle] = m_pkRotationAxes[last];
            }
            if (thisPtr->m_pucTextureIndices != nullptr)
            {
                thisPtr->m_pucTextureIndices[usParticle] = thisPtr->m_pucTextureIndices[last];
            }
        }
        --thisPtr->m_usActive;
    }
}
}   // namespace ns_NiParticlesData_RemoveParticle

// @f4 0x141bd38f0  gamebryo/corelibs/nimain/NiParticlesData.cpp:245
namespace ns_NiParticlesData_CreateOldRotatingParticlesObject {
extern char MemoryManager_Instance_cbuffer;      // the memory manager
extern int MemoryManager_Instance_uiinitFence;       // its initialization state (2 = ready)

void MemoryManager_UpdateInitState(void* manager, int* state);

struct Object
{
    char pad00[0x10];
    uint8_t flag;                       // 0x10
    char pad11[0x90 - 0x11];
};

Object* NiParticlesData_ctor(void* memory) throw();

static inline Object* Create()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    Object* object = (Object*)((MemoryManager*)&MemoryManager_Instance_cbuffer)->Allocate(0x90, 0, false);
    if (object)
        return NiParticlesData_ctor(object);
    return object;
}

Object* NiParticlesData_CreateOldRotatingParticlesObject()
{
    Object* object = Create();
    object->flag = 1;
    return object;
}
}   // namespace ns_NiParticlesData_CreateOldRotatingParticlesObject

// @f4 0x141bd3980
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class NiParticlesData;

void NiParticlesData_dtor(NiParticlesData* object);  // NiParticlesData's destructor

// src: RTTI (slot 0 of NiParticlesData's vtable, .?AVNiParticlesData@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(NiParticlesData* object, unsigned int flags)
{
    NiParticlesData_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}

// @f4 0x141bd39e0  gamebryo/corelibs/nimain/NiParticlesData.inl:106
class NiParticlesData;

void NiParticlesData_CalculateNormals(NiParticlesData*)
{
}

// @f4 0x141bd39f0  bscore/BSTArray.inl:1313
// Does nothing (an empty override or callback).
void BSTArray_unsigned_short_BSScrapArrayAllocator_ConstructDefaultItems()
{
}

// @f4 0x141bd3a00  gamebryo/corelibs/nimain/NiParticlesData.inl:101
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint16_t unk14;
};

unsigned int NiParticlesData_GetActiveVertexCount(UnkObject* self) {
    return self->unk14;
}

// @f4 0x141bd3a10  gamebryo/corelibs/nimain/NiParticlesData.h:38
namespace ns_NiParticlesData_GetRTTI {
struct NiRTTI;
extern const NiRTTI NiParticlesData_ms_RTTI;

class NiParticlesData {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiParticlesData::GetRTTI() const
{
    return &NiParticlesData_ms_RTTI;
}
}   // namespace ns_NiParticlesData_GetRTTI

// @f4 0x141bd3a20  gamebryo/corelibs/nimain/NiParticlesData.inl:93
namespace ns_NiParticlesData_SetActiveVertexCount {
struct NiParticlesData {
    char unk00[0x12];
    unsigned short m_usVertices;    // 12
    unsigned short m_usActive;  // 14
};

// src: reasoned; sets the current value, capped at the limit. Name unknown.
void NiParticlesData_SetActiveVertexCount(NiParticlesData* object, unsigned short usActive)
{
    object->m_usActive = usActive <= object->m_usVertices ? usActive : object->m_usVertices;
}
}   // namespace ns_NiParticlesData_SetActiveVertexCount

// @f4 0x141bd3a30  bscore/BSTArray.inl:380
namespace ns_BSTArray_unsigned_short_BSScrapArrayAllocator_SetSize {
struct Ushort;  // ushort
class ScrapHeap;

// BSScrapArrayAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool BSScrapArrayAllocator_Allocate(BSScrapArrayAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSScrapArrayAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool BSScrapArrayAllocator_Reallocate(BSScrapArrayAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<ushort, BSScrapArrayAllocator>
struct UshortArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
};

// Sets the item count, growing the block when needed (the items need no constructor or destructor); false when
// the block could not grow.
bool UshortArrayScrap::SetSize(uint32_t aiNewSize)
{
    bool result = true;
    if (aiNewSize == 0) {
        if (data) {
            size = 0;
        }
    } else if (aiNewSize == size) {
        result = true;
    } else if (aiNewSize > capacity) {
        if (capacity == 0) {
            result = BSScrapArrayAllocator_Allocate(this, aiNewSize, 2  /* sizeof(ushort) */);
        } else {
            result = BSScrapArrayAllocator_Reallocate(this, aiNewSize, size, 0, 0, 2  /* sizeof(ushort) */);
        }
    }
    if (result) {
        size = aiNewSize;
    }
    return result;
}
}   // namespace ns_BSTArray_unsigned_short_BSScrapArrayAllocator_SetSize

// @f4 0x142aeff70  gamebryo/corelibs/nimain/NiParticlesData.cpp:21
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiParticlesData_ms_RTTI;
extern TypeInfo NiObject_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiParticlesData type by name.  src: STRING "NiParticlesData"
void init_NiParticlesData_ms_RTTI()
{
    NiRTTI_ctor(&NiParticlesData_ms_RTTI, "NiParticlesData", &NiObject_ms_RTTI);
}
