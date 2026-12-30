// Functions of gamebryo/corelibs/nimain/BSDynamicTriShape in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSFixedString.h"
#include "NiPoint3.h"
#include <stddef.h>
#include <stdint.h>
#include "BSSpinLock.h"
#include <intrin.h>
#include <emmintrin.h>
#include <string.h>
#include <new>
#include "MemoryManager.h"
#include <xmmintrin.h>
#include "types/BSGeometrySegmentData.h"
#include "NiPointer.h"
#include "NiBound.h"
#include "shared/NiColorA.h"

// @f4 0x141bc2e90  gamebryo/corelibs/nimain/BSDynamicTriShape.cpp:276
namespace ns_BSDynamicTriShape_CreateClone {
extern __declspec(thread) int etMemContextS;

extern "C" char MemoryManager_Instance_cbuffer[];
extern "C" unsigned int MemoryManager_Instance_uiinitFence;
extern "C" void MemoryManager_UpdateInitState(char* buffer, unsigned int* fence);
extern "C" void* MemoryManager_Allocate(char* manager, unsigned __int64 size, unsigned int alignment, bool aligned);
extern "C" void* BSDynamicTriShape_ctor(void* address);
extern "C" void BSDynamicTriShape_CopyMembers(void* self, void* clone, void* proc);

struct NiObject;
struct NiCloningProcess;
struct BSDynamicTriShape
{
    NiObject* CreateClone(NiCloningProcess& kCloning);
};

// src: PC_PDB_2019 0x141bc2e90
NiObject* BSDynamicTriShape::CreateClone(NiCloningProcess& kCloning)
{

struct StateGuard
{
    int saved;
    StateGuard() : saved(etMemContextS) { etMemContextS = 0x3b; }
    ~StateGuard() { etMemContextS = saved; }
};
    StateGuard guard;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* memory = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x1b0, 0x10, true);
    NiObject* clone;
    if (memory)
        clone = (NiObject*)BSDynamicTriShape_ctor(memory);
    else
        clone = 0;
    BSDynamicTriShape_CopyMembers(this, clone, &kCloning);
    return clone;
}
}   // namespace ns_BSDynamicTriShape_CreateClone

// @f4 0x141bc2f60  gamebryo/corelibs/nimain/BSDynamicTriShape.cpp:279
namespace ns_BSDynamicTriShape_CopyMembers {
class NiCloningProcess;

class NiObject {
public:
    virtual void vf00();
    virtual void DeleteThis();
    long refCount_08;
    NiObject* Clone();
};

class BSGeometry {
public:
    void CopyMembers(BSGeometry* dst, NiCloningProcess& proc);
};

struct IRendererResourceManager {
    virtual void vf00();
    virtual void vf08();
    virtual void vf10();
    virtual void vf18();
    virtual void CreateTriShapeRendererData();
    virtual void CreateSubIndexTriShape();
    virtual void IncRefTriShape();
    virtual void DecRefTriShape();
    virtual void vf40();
    virtual void vf48();
    virtual void IncRefDynamicTriShape(void*);
    virtual void DecRefDynamicTriShape(void*);
};

extern "C" {
    void BSGeometry_SetRendererData(void* dst, void* u148);
    extern IRendererResourceManager* IRendererResourceManager_pInstance;
}

class BSDynamicTriShape : public BSGeometry {
public:
    uint64_t unk00[0x29];  // +0x00..0x147
    void* pRendererData;          // +0x148
    uint64_t unk150[2];    // +0x150..0x15f
    uint32_t TriangleCount;       // +0x160
    uint16_t VertexCount;       // +0x164
    uint16_t unk166;
    uint64_t unk168;
    uint32_t size_170;     // +0x170
    uint32_t uiFrameCount;
    BSSpinLock lock_178;   // +0x178
    void* data_180;        // +0x180
    NiObject* obj_188;     // +0x188
    void SetDynamicDataSize(uint32_t size);
    void CopyMembers(BSDynamicTriShape* dst, NiCloningProcess& proc);
};

void BSDynamicTriShape::CopyMembers(BSDynamicTriShape* pkDest, NiCloningProcess& kCloning) {
    BSGeometry::CopyMembers(pkDest, kCloning);
    if (pkDest->pRendererData != pRendererData) {
        if (pRendererData) {
            IRendererResourceManager_pInstance->IncRefDynamicTriShape(pRendererData);
        }
        if (pkDest->pRendererData) {
            IRendererResourceManager_pInstance->DecRefDynamicTriShape(pkDest->pRendererData);
        }
        BSGeometry_SetRendererData(pkDest, pRendererData);
    }
    pkDest->TriangleCount = TriangleCount;
    pkDest->VertexCount = VertexCount;
    pkDest->SetDynamicDataSize(size_170);
    lock_178.Lock(nullptr);
    memcpy_s(pkDest->data_180, size_170, data_180, size_170);
    lock_178.Unlock();
    NiObject* cloned = obj_188 ? obj_188->Clone() : nullptr;
    NiObject* cur = pkDest->obj_188;
    if (cur != cloned) {
        if (cloned) {
            _InterlockedIncrement(&cloned->refCount_08);
        }
        pkDest->obj_188 = cloned;
        if (cur) {
            long c = _InterlockedDecrement(&cur->refCount_08);
            if (c == 0) {
                cur->DeleteThis();
            }
        }
    }
}
}   // namespace ns_BSDynamicTriShape_CopyMembers

// @f4 0x141bc3090  gamebryo/corelibs/nimain/BSDynamicTriShape.cpp:307
namespace ns_BSDynamicTriShape_LoadBinary {
// src: PC_PDB_2019 0x141bc3090

class NiBinaryStream
{
public:
    struct BufferInfo;
    virtual ~NiBinaryStream();
    virtual operator bool() const;
    virtual void Seek(ptrdiff_t offset);
    virtual size_t GetPosition() const;
    virtual void GetBufferInfo(BufferInfo& info);
    virtual size_t DoRead(void* buffer, size_t bytes);

    virtual size_t DoWrite(const void* buffer, size_t bytes);
    template<class T> void Read(T& value) { absoluteCurrentPos += DoRead(&value, sizeof(T)); }
    void ReadBytes(void* data, unsigned int size) { absoluteCurrentPos += DoRead(data, size); }
    size_t absoluteCurrentPos;
};

class NiStream
{
public:
    unsigned char prefix[8];
    struct { unsigned int version; } m_BSStreamHeader;
    unsigned char state[0x38c];
    NiBinaryStream* m_pkIstr;
    NiBinaryStream* m_pkOstr;
    unsigned char remaining[0x350];
};

class BSTriShape
{
public:
    virtual ~BSTriShape();
    virtual void LoadBinary(NiStream&);
    unsigned char state[360];
};
class BSDynamicTriShape : public BSTriShape
{
public:
    virtual void LoadBinary(NiStream& kStream);
    void SetDynamicDataSize(unsigned int);
    unsigned int uiDynamicDataSize;
    unsigned int uiFrameCount;
    BSSpinLock DynamicDataAccessSpinLock;
    void* pDynamicData;
    unsigned char remaining[40];
};
static_assert(sizeof(BSDynamicTriShape) == 432, "packet layout");

void BSDynamicTriShape::LoadBinary(NiStream& kStream)
{
    BSTriShape::LoadBinary(kStream);
    kStream.m_pkIstr->Read(uiDynamicDataSize);
    SetDynamicDataSize(uiDynamicDataSize);
    kStream.m_pkIstr->ReadBytes(pDynamicData, uiDynamicDataSize);
}
}   // namespace ns_BSDynamicTriShape_LoadBinary

// @f4 0x141bc3120  gamebryo/corelibs/nimain/BSDynamicTriShape.cpp:321
void BSTriShape_LinkObject();

void BSDynamicTriShape_LinkObject(void)
{
    BSTriShape_LinkObject();
    return;
}

// @f4 0x141bc3130  gamebryo/corelibs/nimain/BSDynamicTriShape.cpp:326
void BSTriShape_RegisterStreamables();

void BSDynamicTriShape_RegisterStreamables(void)
{
    BSTriShape_RegisterStreamables();
    return;
}

// @f4 0x141bc3140  gamebryo/corelibs/nimain/BSDynamicTriShape.cpp:331
// A byte stream.  src: reasoned name
struct Stream {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual uint64_t Read(void* buffer, uint32_t size) = 0;  // vtable +0x30
    uint64_t position;
};

// The file's stream sits at +0x3a0.  src: reasoned name
struct File {
    char unknown000[0x3a0];
    Stream* stream;
};

// A record with a 4-byte field at +0x170.  src: reasoned name
struct Record {
    char unknown000[0x170];
    uint32_t value;

    void BSDynamicTriShape_SaveBinary(File* file);
};

void BSTriShape_SaveBinary(Record* record, File* file);

// Reads the field from the file after the shared setup.
void Record::BSDynamicTriShape_SaveBinary(File* file)
{
    BSTriShape_SaveBinary(this, file);
    Stream* s = file->stream;
    s->position += s->Read(&value, 4);
}

// @f4 0x141bc3190  gamebryo/corelibs/nimain/BSDynamicTriShape.cpp:343
class BSDynamicTriShape;

bool BSDynamicTriShape_IsEqual(const BSDynamicTriShape*)
{
    return false;
}

// @f4 0x141bc3230  gamebryo/corelibs/nimain/BSDynamicTriShape.cpp:28
namespace ns_BSDynamicTriShape_ctor_uint64 {
// src: PC_PDB_2019 0x141bc3230
// BSDynamicTriShape::BSDynamicTriShape(unsigned __int64 auiVertexDesc, unsigned int auiVertexCount,
//     unsigned int auiTriangleCount, unsigned int auiDynamicBufferSize) (Gamebryo/CoreLibs/NiMain/BSDynamicTriShape.cpp):
// builds an empty tri shape, sets its vertex layout and counts, allocates the CPU-side dynamic vertex buffer and asks
// the renderer for the matching GPU buffer.

void* NiMalloc(unsigned __int64 auiSize) throw();

class BSGeometry;

// BSGeometry::SetVertexDesc (not bound in the symbol map yet).
void BSGeometry_SetVertexDesc(BSGeometry* apGeometry, unsigned __int64 auiVertexDesc) throw();

namespace BSGraphics
{
    // src: PC_PDB_2019 (BSGraphics::DynamicTriShapeData)
    class DynamicTriShapeData
    {
    public:
        DynamicTriShapeData() : pBuffer(0), uiSize(0) {}

        void* pBuffer;          // 00
        unsigned int uiSize;    // 08
    };

    // src: PC_PDB_2019 (BSGraphics::DynamicTriShapeDrawData)
    class DynamicTriShapeDrawData
    {
    public:
        DynamicTriShapeDrawData() : pData(0), uiOffset(0) {}

        void* pData;              // 00
        unsigned int uiOffset;    // 08
    };

    // src: PC_PDB_2019 (BSGraphics::Renderer)
    class Renderer
    {
    public:
        void BuildDynamicTriShapeData(DynamicTriShapeData& arData, unsigned int auiSize) throw();
    };
}

// The renderer singleton.  src: PC_PDB_2019 (BSGraphics::Renderer)
extern BSGraphics::Renderer BSGraphics_gRenderer;


// src: PC_PDB_2019 (BSGeometry), the fields this constructor sets
class BSGeometry
{
public:
    virtual ~BSGeometry();

    void SetVertexDesc(unsigned __int64 auiVertexDesc) { BSGeometry_SetVertexDesc(this, auiVertexDesc); }

    char pad08[0x158 - 0x8];
    unsigned char ucType;              // 158
};

// src: PC_PDB_2019 (BSTriShape)
class BSTriShape : public BSGeometry
{
public:
    BSTriShape() throw();
    virtual ~BSTriShape();

    unsigned int uiTriangleCount;      // 160
    unsigned short usVertexCount;      // 164
    char pad166[0x170 - 0x166];
};

struct ConstructedSpinLock : public BSSpinLock
{
    ConstructedSpinLock()
    {
        owningThread = 0;
        lockCount = 0;
    }
};

// src: PC_PDB_2019 (BSDynamicTriShape)
class BSDynamicTriShape : public BSTriShape
{
public:
    BSDynamicTriShape(unsigned __int64 auiVertexDesc, unsigned int auiVertexCount, unsigned int auiTriangleCount,
        unsigned int auiDynamicBufferSize);
    virtual ~BSDynamicTriShape();

    unsigned int uiDynamicDataSize;                            // 170
    unsigned int uiFrameCount;                                 // 174
    ConstructedSpinLock DynamicDataAccessSpinLock;             // 178
    void* pDynamicData;                                        // 180
    NiPointer<BSGeometrySegmentData> spSegments;               // 188
    BSGraphics::DynamicTriShapeData DynamicData;               // 190
    BSGraphics::DynamicTriShapeDrawData DynamicDrawData;       // 1a0
};

// Geometry type of a dynamic tri shape.  src: reasoned (BSGeometry type byte this constructor sets)
enum { GEOMETRY_TYPE_DYNAMIC_TRISHAPE = 4 };

BSDynamicTriShape::BSDynamicTriShape(unsigned __int64 auiVertexDesc, unsigned int auiVertexCount,
    unsigned int auiTriangleCount, unsigned int auiDynamicBufferSize)
    : uiFrameCount(0)
{
    ucType = GEOMETRY_TYPE_DYNAMIC_TRISHAPE;
    SetVertexDesc(auiVertexDesc);
    usVertexCount = (unsigned short)auiVertexCount;
    uiTriangleCount = auiTriangleCount;
    uiDynamicDataSize = auiDynamicBufferSize;
    pDynamicData = NiMalloc(uiDynamicDataSize);
    BSGraphics_gRenderer.BuildDynamicTriShapeData(DynamicData, uiDynamicDataSize);
}
}   // namespace ns_BSDynamicTriShape_ctor_uint64

// @f4 0x141bc3320  gamebryo/corelibs/nimain/BSDynamicTriShape.cpp:51
namespace ns_BSDynamicTriShape_ctor {
class BSTriShape
{
public:
    BSTriShape() throw();
    virtual ~BSTriShape() throw();
    char pad08[0x158 - 8];
    uint8_t ucType;                 // 0x158
    char pad159[0x170 - 0x159];
};

struct DynamicDataAccessLock : BSSpinLock
{
    DynamicDataAccessLock() throw() { owningThread = 0; lockCount = 0; }
};


struct DynamicTriShapeData
{
    DynamicTriShapeData() throw() : pBuffer(0), uiSize(0) {}
    void* pBuffer;
    uint32_t uiSize;
};

// src: RTTI (class name)
class BSDynamicTriShape : public BSTriShape
{
public:
    BSDynamicTriShape() throw();
    virtual ~BSDynamicTriShape() throw();

    uint32_t uiDynamicDataSize;                 // 0x170
    uint32_t uiFrameCount;                      // 0x174
    DynamicDataAccessLock DynamicDataAccessSpinLock;   // 0x178
    void* pDynamicData;                         // 0x180
    BSGeometrySegmentData* spSegments;          // 0x188
    DynamicTriShapeData DynamicData;            // 0x190
    DynamicTriShapeData DynamicDrawData;        // 0x1a0
};

// src: PC_PDB_2019 0x141bc3320
BSDynamicTriShape::BSDynamicTriShape() throw()
    : BSTriShape(), uiDynamicDataSize(0), uiFrameCount(0), pDynamicData(0), spSegments(0)
{
    ucType = 4;
}
}   // namespace ns_BSDynamicTriShape_ctor

// @f4 0x141bc33a0  gamebryo/corelibs/nimain/BSDynamicTriShape.cpp:56
namespace ns_BSDynamicTriShape_dtor {
struct RenderGeometry;
struct RenderDevice;
struct RenderContext;
struct BSGeometrySegmentData;
struct RenderRegistration;

struct RenderDevice {
    typedef void (*GeometryOperation)(RenderDevice*, RenderGeometry*);
    const GeometryOperation* dispatch;

    void ReleaseGeometry(RenderGeometry* geometry)
    {
        dispatch[11](this, geometry);
    }
};

struct BSGeometrySegmentData {
    virtual ~BSGeometrySegmentData();
    virtual void DeleteThis();

    volatile long references;

    void Release()
    {
        if (_InterlockedDecrement(&references) == 0)
            DeleteThis();
    }
};

struct BSDynamicTriShape {
    const void* dispatch;
    uint8_t shapeData[0x140];
    RenderGeometry* pRendererData;
    uint8_t geometryData[0x30];
    void* pDynamicData;
    BSGeometrySegmentData* spSegments;
    uint64_t DynamicData_pVB;
};

extern const void* const BSDynamicTriShape_vftable[];
extern RenderDevice* IRendererResourceManager_pInstance;
extern RenderContext BSGraphics_gRenderer;

void NiFree_NiMemoryDefines(void*);
void BSGeometry_SetRendererData(BSDynamicTriShape*, RenderGeometry*);
void BSGraphics_Renderer_CleanupDynamicTriShapeData(RenderContext*, uint64_t*);
void BSTriShape_dtor(BSDynamicTriShape*);

void BSDynamicTriShape_dtor(BSDynamicTriShape* shape)
{
    shape->dispatch = BSDynamicTriShape_vftable;
    if (shape->pDynamicData)
        NiFree_NiMemoryDefines(shape->pDynamicData);
    if (shape->pRendererData) {
        IRendererResourceManager_pInstance->ReleaseGeometry(shape->pRendererData);
        BSGeometry_SetRendererData(shape, 0);
    }
    BSGraphics_Renderer_CleanupDynamicTriShapeData(&BSGraphics_gRenderer, &shape->DynamicData_pVB);
    if (shape->spSegments)
        shape->spSegments->Release();
    return BSTriShape_dtor(shape);
}
}   // namespace ns_BSDynamicTriShape_dtor

// @f4 0x141bc3430  gamebryo/corelibs/nimain/BSDynamicTriShape.cpp:75
namespace ns_BSDynamicTriShape_LockDynamicData {
struct BSDynamicTriShape;


struct BSDynamicTriShape
{
	char pad00[0x178];
	BSSpinLock DynamicDataAccessSpinLock;
	unsigned __int64 pDynamicData;
    unsigned __int64 LockDynamicData();
};

void BSSpinLock_Lock(void*, unsigned int);

unsigned __int64 BSDynamicTriShape::LockDynamicData()
{
	BSSpinLock_Lock(&DynamicDataAccessSpinLock, 0);
	return pDynamicData;
}
}   // namespace ns_BSDynamicTriShape_LockDynamicData

// @f4 0x141bc3460  gamebryo/corelibs/nimain/BSDynamicTriShape.cpp:80
namespace ns_BSDynamicTriShape_LockDynamicDataForRead {
// Acquires the engine lock stored at the given address.  src: reasoned name
extern "C" void BSSpinLock_Lock(void* lock, bool wait);

// The object owning the lock at 0x178 and the value at 0x180.  src: reasoned name
struct BSDynamicTriShape {
    uint8_t pad000[0x178];
    uint32_t DynamicDataAccessSpinLock_OwningThread;       // 0x178
    uint32_t DynamicDataAccessSpinLock_uiLockCount;     // 0x17c
    void* pDynamicData;         // 0x180
    void* LockDynamicDataForRead();
};

// Takes the object's lock and reads its value.  src: reasoned name
void* BSDynamicTriShape::LockDynamicDataForRead()
{
    BSSpinLock_Lock(&DynamicDataAccessSpinLock_OwningThread, false);
    return pDynamicData;
}
}   // namespace ns_BSDynamicTriShape_LockDynamicDataForRead

// @f4 0x141bc3490  gamebryo/corelibs/nimain/BSDynamicTriShape.cpp:93
struct RefCounted
{
    uint8_t unknown000[0x178];
    long flag;
    long refCount;
};

void BSDynamicTriShape_UnlockDynamicData(RefCounted* object)
{
    long count = object->refCount;
    long remaining = count - 1;
    if (remaining == 0)
    {
        object->flag = remaining;
        _mm_mfence();
        _InterlockedCompareExchange(&object->refCount, remaining, count);
    }
    else
    {
        _InterlockedDecrement(&object->refCount);
    }
}

// @f4 0x141bc34c0  gamebryo/corelibs/nimain/BSDynamicTriShape.cpp:98
namespace ns_BSDynamicTriShape_SetDynamicDataSize {
extern "C" void NiFree_NiMemoryDefines(void* ptr);
extern "C" void* NiMalloc_uint64(uint32_t size);
extern "C" void BSGraphics_Renderer_CleanupDynamicTriShapeData(void* a, void* b);
extern "C" void BSGraphics_Renderer_BuildDynamicTriShapeData(void* a, void* b, uint32_t c);
extern "C" char BSGraphics_gRenderer;

struct BSDynamicTriShape {
    uint8_t unk00[0x170];
    uint32_t uiDynamicDataSize;
    uint8_t unk174[0xc];
    void* pDynamicData;
    uint8_t unk188[8];
    uint8_t unk190;
};

extern "C" void BSDynamicTriShape_SetDynamicDataSize(BSDynamicTriShape* self, uint32_t auiDynamicDataSize)
{
    if (auiDynamicDataSize == self->uiDynamicDataSize) {
        return;
    }
    NiFree_NiMemoryDefines(self->pDynamicData);
    void* mem = NiMalloc_uint64(auiDynamicDataSize);
    self->pDynamicData = mem;
    self->uiDynamicDataSize = auiDynamicDataSize;
    BSGraphics_Renderer_CleanupDynamicTriShapeData(&BSGraphics_gRenderer, &self->unk190);
    BSGraphics_Renderer_BuildDynamicTriShapeData(&BSGraphics_gRenderer, &self->unk190, self->uiDynamicDataSize);
}
}   // namespace ns_BSDynamicTriShape_SetDynamicDataSize

// @f4 0x141bc3540  gamebryo/corelibs/nimain/BSDynamicTriShape.cpp:118
namespace ns_BSDynamicTriShape_UpdateDynamicPositions {

namespace DirectX
{
    namespace PackedVector
    {
        unsigned short* XMConvertFloatToHalfStream(unsigned short* pOutputStream, size_t OutputStride, const float* pInputStream, size_t InputStride, size_t VectorCount);
    }
}

class BSTriShape
{
public:
    char pad00[0x120];
    NiBound kModelBound;            // 0x120
    char pad130[0x150 - 0x130];
    uint64_t uiVertexDesc;          // 0x150
    char pad158[0x164 - 0x158];
    uint16_t usNumVertices;         // 0x164
    char pad166[0x170 - 0x166];
};


// src: RTTI (class name)
class BSDynamicTriShape : public BSTriShape
{
public:
    void UpdateDynamicPositions(NiPoint3* apPositions, bool abComputeBound);

    uint32_t uiDynamicDataSize;                 // 0x170
    uint32_t uiFrameCount;                      // 0x174
    BSSpinLock DynamicDataAccessSpinLock;       // 0x178
    unsigned short* pDynamicData;               // 0x180
};

// src: PC_PDB_2019 0x141bc3540
void BSDynamicTriShape::UpdateDynamicPositions(NiPoint3* apPositions, bool abComputeBound)
{
    DynamicDataAccessSpinLock.Lock();
    unsigned short* pData = pDynamicData;
    uint32_t uiVertexSize = (uint32_t)((uiVertexDesc >> 2) & 0x3c);
    const float* pPositions = (const float*)apPositions;
    DirectX::PackedVector::XMConvertFloatToHalfStream(pData, uiVertexSize, pPositions, 12, usNumVertices);
    DirectX::PackedVector::XMConvertFloatToHalfStream(pData + 1, uiVertexSize, pPositions + 1, 12, usNumVertices);
    DirectX::PackedVector::XMConvertFloatToHalfStream(pData + 2, uiVertexSize, pPositions + 2, 12, usNumVertices);
    if (abComputeBound)
        kModelBound.ComputeFromData(usNumVertices, apPositions);
    DynamicDataAccessSpinLock.Unlock();
}
}   // namespace ns_BSDynamicTriShape_UpdateDynamicPositions

// @f4 0x141bc3650  gamebryo/corelibs/nimain/BSDynamicTriShape.cpp:137
namespace ns_BSDynamicTriShape_UpdateDynamicPositionsEyeData {
namespace DirectX {
namespace PackedVector {
uint16_t* __cdecl XMConvertFloatToHalfStream(uint16_t* pOutputStream, size_t OutputStride, const float* pInputStream, size_t InputStride, size_t FloatCount);
}
}


struct Pad64 { uint64_t q0, q1, q2, q3, q4, q5, q6, q7; };
struct Pad256 { Pad64 b0, b1, b2, b3; };

class BSGeometry {
public:
    uint64_t GetVertexDesc() const;

    Pad256 m000;
    uint64_t m100[4];
    NiBound bound;
    uint64_t m130[4];
    uint64_t vertexDesc;
    uint32_t m158[3];
    uint16_t numVertices;
    uint16_t m166;
    uint32_t m168[4];
    BSSpinLock lock;
    uint8_t* dynamicData;
};

static inline int GetEyeDataFlag(uint64_t desc) {
    if (desc & 0x10000000000000ULL) return 0;
    return (desc & 0x4000000000000000ULL) ? 1 : -1;
}

void BSDynamicTriShape_UpdateDynamicPositionsEyeData(BSGeometry* self, const float* apPositions, const float* apEyeData, bool abComputeBound) {
    self->lock.Lock();
    uint32_t stride = (uint32_t)(self->vertexDesc >> 2) & 0x3c;
    uint8_t* dst = self->dynamicData;
    bool hasEye = (GetEyeDataFlag(self->GetVertexDesc()) == 1);
    if (apPositions) {
        DirectX::PackedVector::XMConvertFloatToHalfStream((uint16_t*)dst, stride, apPositions, 12, self->numVertices);
        DirectX::PackedVector::XMConvertFloatToHalfStream((uint16_t*)(dst + 2), stride, apPositions + 1, 12, self->numVertices);
        DirectX::PackedVector::XMConvertFloatToHalfStream((uint16_t*)(dst + 4), stride, apPositions + 2, 12, self->numVertices);
    }
    if (apEyeData && hasEye) {
        uint8_t* eyeDst = dst + ((uint32_t)(self->vertexDesc >> 34) & 0x3c);
        for (uint32_t i = 0; i < self->numVertices; ++i) {
            memcpy_s(eyeDst, 4, apEyeData, 4);
            eyeDst += stride;
            apEyeData += 1;
        }
    }
    if (abComputeBound) {
        self->bound.ComputeFromData(self->numVertices, (const NiPoint3*)apPositions);
    }
    self->lock.Unlock();
}
}   // namespace ns_BSDynamicTriShape_UpdateDynamicPositionsEyeData

// @f4 0x141bc3820  gamebryo/corelibs/nimain/BSDynamicTriShape.cpp:174
namespace ns_BSDynamicTriShape_UpdateDynamicLandPositionsNormalsColors {

struct BSDynamicTriShape {
    char pad0[0x120];
    char bound[0x30];
    unsigned __int64 uiVertexDesc;
    char pad1[0x164 - 0x158];
    unsigned short VertexCount;
    char pad2[0x178 - 0x166];
    BSSpinLock lock;
    unsigned char* pDynamicData;
    void UpdateDynamicLandPositionsNormalsColors(NiPoint3* apPositions, NiPoint3* apNormals, NiPoint3* apBinormals, NiPoint3* apTangents, NiColorA* apColors, bool abComputeBound);
};

extern float real_3f800000;
extern float real_bf800000;

unsigned short* DirectX_PackedVector_XMConvertFloatToHalfStream(unsigned short*, unsigned __int64, const float*, unsigned __int64, unsigned __int64);
void BSGraphics_Utility_ConvertFloatToHalfStream(unsigned short*, unsigned int, float*, unsigned int, unsigned int, unsigned short*);
void BSGraphics_Utility_ConvertFloatToUByteStream(unsigned char*, unsigned int, float*, unsigned int, unsigned int, float, float, unsigned short*);
void NiBound_ComputeFromData(void*, int, const NiPoint3*);

static inline unsigned int AttrOffset(unsigned __int64 desc, unsigned int attr)
{
    return (unsigned int)(desc >> (4 * attr + 2)) & 0x3c;
}

// src: PC_PDB_2019 0x141bc3820
void BSDynamicTriShape::UpdateDynamicLandPositionsNormalsColors(NiPoint3* apPositions, NiPoint3* apNormals,
                   NiPoint3* apBinormals, NiPoint3* apTangents, NiColorA* apColors,
                   bool abComputeBound)
{
    lock.Lock();
    unsigned char* data = pDynamicData;
    unsigned int posOff = (unsigned int)(uiVertexDesc >> 2) & 0x3c;

    if (apPositions) {
        DirectX_PackedVector_XMConvertFloatToHalfStream((unsigned short*)data, posOff, (const float*)apPositions, 12, VertexCount);
        DirectX_PackedVector_XMConvertFloatToHalfStream((unsigned short*)(data + 2), posOff, (const float*)apPositions + 1, 12, VertexCount);
        DirectX_PackedVector_XMConvertFloatToHalfStream((unsigned short*)(data + 4), posOff, (const float*)apPositions + 2, 12, VertexCount);
    }
    float hi = real_3f800000;
    float lo = real_bf800000;
    if (apNormals) {
        unsigned int off = AttrOffset(uiVertexDesc, 3);
        float* in = (float*)apNormals;
        BSGraphics_Utility_ConvertFloatToUByteStream(data + off, posOff, in, 12, VertexCount, lo, hi, 0);
        BSGraphics_Utility_ConvertFloatToUByteStream(data + off + 1, posOff, in + 1, 12, VertexCount, lo, hi, 0);
        BSGraphics_Utility_ConvertFloatToUByteStream(data + off + 2, posOff, in + 2, 12, VertexCount, lo, hi, 0);
    }
    if (apBinormals) {
        unsigned int off = AttrOffset(uiVertexDesc, 4);
        float* in = (float*)apBinormals;
        BSGraphics_Utility_ConvertFloatToUByteStream(data + off, posOff, in, 12, VertexCount, lo, hi, 0);
        BSGraphics_Utility_ConvertFloatToUByteStream(data + off + 1, posOff, in + 1, 12, VertexCount, lo, hi, 0);
        BSGraphics_Utility_ConvertFloatToUByteStream(data + off + 2, posOff, in + 2, 12, VertexCount, lo, hi, 0);
    }
    if (apTangents) {
        unsigned int nOff = (unsigned int)(uiVertexDesc >> 0xe) & 0x3c;
        unsigned int bOff = (unsigned int)(uiVertexDesc >> 0x12) & 0x3c;
        float* in = (float*)apTangents;
        BSGraphics_Utility_ConvertFloatToHalfStream((unsigned short*)(data + 6), posOff, in, 12, VertexCount, 0);
        BSGraphics_Utility_ConvertFloatToUByteStream(data + 3 + nOff, posOff, in + 1, 12, VertexCount, lo, hi, 0);
        BSGraphics_Utility_ConvertFloatToUByteStream(data + 3 + bOff, posOff, in + 2, 12, VertexCount, lo, hi, 0);
    }
    if (apColors) {
        unsigned int off = AttrOffset(uiVertexDesc, 5);
        float* in = (float*)apColors;
        BSGraphics_Utility_ConvertFloatToUByteStream(data + off, posOff, in, 16, VertexCount, 0.0f, hi, 0);
        BSGraphics_Utility_ConvertFloatToUByteStream(data + off + 1, posOff, in + 1, 16, VertexCount, 0.0f, hi, 0);
        BSGraphics_Utility_ConvertFloatToUByteStream(data + off + 2, posOff, in + 2, 16, VertexCount, 0.0f, hi, 0);
        BSGraphics_Utility_ConvertFloatToUByteStream(data + off + 3, posOff, in + 3, 16, VertexCount, 0.0f, hi, 0);
    }
    if (apPositions && abComputeBound)
        NiBound_ComputeFromData(bound, VertexCount, apPositions);
    lock.Unlock();
}
}   // namespace ns_BSDynamicTriShape_UpdateDynamicLandPositionsNormalsColors

// @f4 0x141bc3ca0  gamebryo/corelibs/nimain/BSDynamicTriShape.cpp:241
namespace ns_BSDynamicTriShape_UpdateDynamicLandTextureWeights {
struct BSDynamicTriShape {
  char geometry[0x150];
  unsigned __int64 uiVertexDesc;
  char skinData[12];
  unsigned short VertexCount;
  char geometryData[18];
  BSSpinLock lock;
  unsigned char *pDynamicData;
};
struct NiColorA { float red, green, blue, alpha; };
extern void BSSpinLock_Lock(BSSpinLock *, const char *);
extern void BSGraphics_Utility_ConvertFloatToUByteStream(unsigned char *, unsigned, const float *, unsigned,
                         unsigned, float, float, const unsigned short *);
inline void UnlockVertices(BSSpinLock &spinLock) {
  long count = spinLock.lockCount;
  long *depth = (long*)&spinLock.lockCount;
  if (count - 1 == 0) {
    spinLock.owningThread = 0;
    _mm_mfence();
    _InterlockedCompareExchange(depth, 0, count);
  } else
    _InterlockedDecrement(depth);
}

void BSDynamicTriShape_UpdateDynamicLandTextureWeights(BSDynamicTriShape *mesh, NiColorA* apTexWeights1, NiColorA* apTexWeights2) {
  BSSpinLock_Lock(&mesh->lock, 0);
  unsigned char *data = mesh->pDynamicData;
  unsigned stride = static_cast<unsigned>((mesh->uiVertexDesc >> 2) & 60);
  unsigned offset = static_cast<unsigned>((mesh->uiVertexDesc >> 30) & 60);
  if (apTexWeights1) {
    unsigned char *dest = data + offset;
    BSGraphics_Utility_ConvertFloatToUByteStream(dest + 0, stride, &apTexWeights1->red, sizeof(NiColorA), mesh->VertexCount, 0.0f, 1.0f, 0);
    BSGraphics_Utility_ConvertFloatToUByteStream(dest + 1, stride, &apTexWeights1->green, sizeof(NiColorA), mesh->VertexCount, 0.0f, 1.0f, 0);
    BSGraphics_Utility_ConvertFloatToUByteStream(dest + 2, stride, &apTexWeights1->blue, sizeof(NiColorA), mesh->VertexCount, 0.0f, 1.0f, 0);
    BSGraphics_Utility_ConvertFloatToUByteStream(dest + 3, stride, &apTexWeights1->alpha, sizeof(NiColorA), mesh->VertexCount, 0.0f, 1.0f, 0);
  }
  if (apTexWeights2) {
    BSGraphics_Utility_ConvertFloatToUByteStream(data + 4 + offset, stride, &apTexWeights2->red, sizeof(NiColorA), mesh->VertexCount, 0.0f, 1.0f, 0);
    BSGraphics_Utility_ConvertFloatToUByteStream(data + 5 + offset, stride, &apTexWeights2->green, sizeof(NiColorA), mesh->VertexCount, 0.0f, 1.0f, 0);
    BSGraphics_Utility_ConvertFloatToUByteStream(data + 6 + offset, stride, &apTexWeights2->blue, sizeof(NiColorA), mesh->VertexCount, 0.0f, 1.0f, 0);
    BSGraphics_Utility_ConvertFloatToUByteStream(data + 7 + offset, stride, &apTexWeights2->alpha, sizeof(NiColorA), mesh->VertexCount, 0.0f, 1.0f, 0);
  }
  UnlockVertices(mesh->lock);
}
}   // namespace ns_BSDynamicTriShape_UpdateDynamicLandTextureWeights

// @f4 0x141bc3f70  gamebryo/corelibs/nimain/nismartpointer.h:155
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* NiPointer_BSGeometrySegmentData_operator_assign_BSDynamicTriShape(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}

// @f4 0x141bc3fb0
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, unsigned char);
void MemoryManager_UpdateInitState(void*, void*);
void BSDynamicTriShape_dtor(void*, int);

void* BSDynamicTriShape_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSDynamicTriShape_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 1);
    }
    return apArg1;
}

// @f4 0x141bc4050  gamebryo/corelibs/nimain/BSDynamicTriShape.h:36
namespace ns_BSDynamicTriShape_GetRTTI {
struct NiRTTI;
extern const NiRTTI BSDynamicTriShape_ms_RTTI;

class BSDynamicTriShape {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSDynamicTriShape::GetRTTI() const
{
    return &BSDynamicTriShape_ms_RTTI;
}
}   // namespace ns_BSDynamicTriShape_GetRTTI

// @f4 0x141bc4060  gamebryo/corelibs/nimain/BSDynamicTriShape.h:61
struct Obj {
    char m_pad_0x0[0x188];
    void* m_value;
};

void* BSDynamicTriShape_GetSegmentData(Obj* self) { return self->m_value; }

// @f4 0x141bc4070  gamebryo/corelibs/nimain/BSDynamicTriShape.h:60
class BSDynamicTriShape;

BSDynamicTriShape* BSDynamicTriShape_IsDynamicTriShape(BSDynamicTriShape* self)
{
    return self;
}

// @f4 0x141bc4080  gamebryo/corelibs/nimain/BSDynamicTriShape.h:62
// A reference-counted object that frees itself.  src: reasoned name
struct RefObject {
    virtual void Unknown00();
    virtual void DeleteThis() = 0;  // vtable +0x8
    volatile long refCount;
};

// An object holding a counted pointer at +0x188.  src: reasoned name
struct Holder {
    char unknown000[0x188];
    RefObject* object;

    void BSDynamicTriShape_SetSegmentData(RefObject* other);
};

// Takes a reference to the new object and releases the old one.
void Holder::BSDynamicTriShape_SetSegmentData(RefObject* other)
{
    RefObject* old = object;
    if (old != other) {
        if (other)
            _InterlockedIncrement(&other->refCount);
        object = other;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            old->DeleteThis();
    }
}

// @f4 0x141bc40c0  WindowsKits/8.0/include/um/directxpackedvector.inl:148
namespace ns_DirectX_PackedVector_XMConvertFloatToHalfStream {
namespace DirectX {
namespace PackedVector {

static inline uint16_t XMConvertFloatToHalf(float Value) {
    uint32_t Result;
    uint32_t IValue = reinterpret_cast<const uint32_t*>(&Value)[0];
    uint32_t Sign = (IValue & 0x80000000U) >> 16U;
    IValue = IValue & 0x7FFFFFFFU;

    if (IValue > 0x47FFEFFFU) {
        Result = 0x7FFFU;
    } else {
        if (IValue < 0x38800000U) {
            uint32_t Shift = 113U - (IValue >> 23U);
            IValue = (0x800000U | (IValue & 0x7FFFFFU)) >> Shift;
        } else {
            IValue += 0xC8000000U;
        }

        Result = ((IValue + 0x0FFFU + ((IValue >> 13U) & 1U)) >> 13U) & 0x7FFFU;
    }
    return static_cast<uint16_t>(Result | Sign);
}

// src: PC_PDB_2019 0x141bc40c0
uint16_t* XMConvertFloatToHalfStream(uint16_t* pOutputStream, size_t OutputStride, const float* pInputStream, size_t InputStride, size_t FloatCount) {
    const uint8_t* pInputVector = reinterpret_cast<const uint8_t*>(pInputStream);
    uint8_t* pOutputVector = reinterpret_cast<uint8_t*>(pOutputStream);

    for (size_t i = 0; i < FloatCount; ++i) {
        *reinterpret_cast<uint16_t*>(pOutputVector) = XMConvertFloatToHalf(*reinterpret_cast<const float*>(pInputVector));
        pInputVector += InputStride;
        pOutputVector += OutputStride;
    }

    return pOutputStream;
}

} // namespace PackedVector
} // namespace DirectX
}   // namespace ns_DirectX_PackedVector_XMConvertFloatToHalfStream

// @f4 0x142aef580  gamebryo/corelibs/nimain/BSDynamicTriShape.cpp:24
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSDynamicTriShape_ms_RTTI;
extern TypeInfo BSTriShape_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSDynamicTriShape type by name.  src: STRING "BSDynamicTriShape"
void init_BSDynamicTriShape_ms_RTTI()
{
    NiRTTI_ctor(&BSDynamicTriShape_ms_RTTI, "BSDynamicTriShape", &BSTriShape_ms_RTTI);
}
