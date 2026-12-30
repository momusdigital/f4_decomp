// Functions of gamebryo/corelibs/nimain/BSDynamicLines in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include <wchar.h>
#include <math.h>
#include "BSSpinLock.h"
#include <intrin.h>
#include "NiPoint3.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include <new>
#include "shared/NiColorA.h"
#include "types/BSGeometry.h"
#include "types/NiCloningProcess.h"
#include "NiBound.h"
#include "shared/NiBinaryStream.h"
#include "types/NiStream.h"

// @f4 0x142976910  gamebryo/corelibs/nimain/BSDynamicLines.cpp:143
namespace ns_BSDynamicLines_CopyMembers {
class BSDynamicLines;
void * NiMalloc(unsigned __int64);
void NiFree(void *);
class BSDynamicLines {
public:
    void CopyMembers(BSDynamicLines * pkDest, NiCloningProcess & kCloning);
};

extern int64_t * IRendererResourceManager_pInstance;

uint8_t BSGeometry_SetRendererData(uint8_t *, uint64_t);

// src: PC_PDB_2019 0x142976910
void BSDynamicLines::CopyMembers(BSDynamicLines * pkDest, NiCloningProcess & kCloning)
{
    uint8_t *self = (uint8_t *)this;
    uint8_t * a1 = (uint8_t *)pkDest;
    uint8_t * a2 = (uint8_t *)&kCloning;
    uint32_t v1;
    uint8_t *v2;

    ((BSGeometry *)(self))->CopyMembers((BSGeometry *)(a1), *(NiCloningProcess *)(a2));
    if (*(int64_t *)(a1 + 0x148) != 0) {
        (*(void (**)(int64_t *, int64_t))(*IRendererResourceManager_pInstance + 0x58))(IRendererResourceManager_pInstance,*(int64_t *)(a1 + 0x148));
    }
    if (*(int64_t *)(self + 0x148) != 0) {
        (*(void (**)(int64_t *, int64_t))(*IRendererResourceManager_pInstance + 0x50))(IRendererResourceManager_pInstance,*(int64_t *)(self + 0x148));
    }
    BSGeometry_SetRendererData(a1,*(uint64_t *)(self + 0x148));
    *(uint16_t *)(a1 + 0x160) = *(uint16_t *)(self + 0x160);
    *(uint16_t *)(a1 + 0x162) = *(uint16_t *)(self + 0x162);
    v1 = *(uint32_t *)(self + 0x170);
    if (v1 != *(uint32_t *)(a1 + 0x170)) {
        NiFree((void *)(*(uint8_t **)(a1 + 0x180)));
        v2 = ((uint8_t *)(NiMalloc((uint64_t)v1)));
        *(uint8_t **)(a1 + 0x180) = v2;
    }
    *(uint32_t *)(a1 + 0x170) = v1;

    memcpy_s(*(uint8_t **)(a1 + 0x180),(uint64_t)*(uint32_t *)(self + 0x170),*(uint8_t **)(self + 0x180), (uint64_t)*(uint32_t *)(self + 0x170));
    return;
}
}   // namespace ns_BSDynamicLines_CopyMembers

// @f4 0x1429769f0  gamebryo/corelibs/nimain/BSDynamicLines.cpp:166
namespace ns_BSDynamicLines_LoadBinary {
class NiStream;

class NiBinaryStream
{
public:
    void* vtable;
    uint64_t position; // src: PDB 1.10.155 -- m_uiAbsoluteCurrentPos at +8
};

class NiStream
{
public:
    uint8_t pad0[0x398];
    NiBinaryStream* inputStream; // src: PDB 1.10.155 -- m_pkIstr
};

class BSGeometry
{
public:
    virtual void LoadBinary(NiStream& kStream);
    uint64_t GetVertexDesc() const;
    void SetRendererData(void* data);
};

class BSDynamicLines : public BSGeometry
{
public:
    virtual void LoadBinary(NiStream& kStream); // src: PC_PDB_2019 0x1429769f0
    uint8_t pad8[0x158];
    uint16_t usVertexCount; // src: PDB 1.10.155
    uint16_t usLineCount; // src: PDB 1.10.155
    uint8_t pad164[0xc];
    union
    {
        volatile uint32_t uiDynamicDataSize; // src: PDB 1.10.155
        uint32_t uiDynamicDataSizeCurrent;
    };
    uint8_t pad174[0xc];
    void* pDynamicData; // src: PDB 1.10.155
};

struct IRendererResourceManager
{
    void** vtable;
};

extern unsigned __int64 IRendererResourceManager_pInstance;

void* NiMalloc(uint64_t size); // src: PDB 1.10.155 -- _NiMalloc
void NiFree(void* ptr); // src: PDB 1.10.155 -- _NiAlignedFree
void BSGeometry_SetRendererData(BSDynamicLines* obj, void* data); // BSGeometry::SetRendererData

typedef void* (__fastcall* CreateLineShapeFn)(IRendererResourceManager*, NiStream&, uint64_t, uint32_t, uint32_t);
typedef uint64_t (__fastcall* ReadFn)(NiBinaryStream*, void*, uint64_t);

// src: PC_PDB_2019 0x1429769f0
void BSDynamicLines::LoadBinary(NiStream& kStream)
{
    BSGeometry::LoadBinary(kStream);

    NiBinaryStream* stream = kStream.inputStream;
    uint64_t read = ((ReadFn)((void**)stream->vtable)[5])(stream, (void*)&uiDynamicDataSize, 4);
    stream->position += read;

    uint32_t size = uiDynamicDataSize;
    if (size != uiDynamicDataSizeCurrent)
    {
        NiFree(pDynamicData);
        pDynamicData = NiMalloc(size);
    }

    void* data = pDynamicData;
    uiDynamicDataSize = size;

    stream = kStream.inputStream;
    read = ((ReadFn)((void**)stream->vtable)[5])(stream, data, size);
    stream->position += read;

    IRendererResourceManager* manager = (IRendererResourceManager*)IRendererResourceManager_pInstance;
    void** vtable = manager->vtable;
    uint32_t vertexCount = usVertexCount * 2;
    uint32_t lineCount = usLineCount;
    uint64_t desc = BSGeometry::GetVertexDesc();
    void* result = ((CreateLineShapeFn)vtable[20])((IRendererResourceManager*)IRendererResourceManager_pInstance, kStream, desc, lineCount, vertexCount);
    BSGeometry_SetRendererData(this, result);
}
}   // namespace ns_BSDynamicLines_LoadBinary

// @f4 0x142976af0  gamebryo/corelibs/nimain/BSDynamicLines.cpp:180
void BSGeometry_LinkObject();

void BSDynamicLines_LinkObject(void)
{
    BSGeometry_LinkObject();
    return;
}

// @f4 0x142976b00  gamebryo/corelibs/nimain/BSDynamicLines.cpp:185
void BSGeometry_RegisterStreamables();

void BSDynamicLines_RegisterStreamables(void)
{
    BSGeometry_RegisterStreamables();
    return;
}

// @f4 0x142976b10  gamebryo/corelibs/nimain/BSDynamicLines.cpp:190
namespace ns_BSDynamicLines_SaveBinary {


// Dynamic line geometry (BSDynamicLines, RTTI).
struct BSDynamicLines
{
    uint8_t unk000[0x170];
    uint32_t lineCount;  // 0x170

    void BSDynamicLines_SaveBinary(NiStream& stream);
};

void BSGeometry_SaveBinary(BSDynamicLines* object, NiStream* stream);

// Saves the base geometry, then the line count.
void BSDynamicLines::BSDynamicLines_SaveBinary(NiStream& kStream)
{
    BSGeometry_SaveBinary(this, &kStream);
    kStream.m_pkOstr->Write(&lineCount, 4);
}
}   // namespace ns_BSDynamicLines_SaveBinary

// @f4 0x142976b60  gamebryo/corelibs/nimain/BSDynamicLines.cpp:202
namespace ns_BSDynamicLines_IsEqual {
class BSDynamicLines;

bool BSDynamicLines_IsEqual(const BSDynamicLines*)
{
    return false;
}
}   // namespace ns_BSDynamicLines_IsEqual

// @f4 0x142976c50  gamebryo/corelibs/nimain/BSDynamicLines.cpp:27
namespace ns_BSDynamicLines_ctor_uint64 {
// src: PC_PDB_2019 0x142976c50
// BSDynamicLines::BSDynamicLines (Gamebryo/CoreLibs/NiMain/BSDynamicLines.cpp): line geometry whose vertex data is
// rewritten each frame from a CPU-side buffer guarded by a spin lock.

void* NiMalloc(size_t stSize) throw();

// Spin lock that is zeroed by its constructor.
struct ConstructedSpinLock : BSSpinLock
{
    ConstructedSpinLock() { owningThread = 0; lockCount = 0; }
};

void BSGeometry_SetVertexDesc(BSGeometry* apGeometry, uint64_t auiVertexDesc) throw();   // BSGeometry::SetVertexDesc


class BSLines : public BSGeometry
{
public:
    BSLines();

    uint16_t usLineCount;           // 160
    uint16_t usVertexCount;         // 162
    char pad164[0x170 - 0x164];
};

class BSDynamicLines : public BSLines
{
public:
    BSDynamicLines(unsigned __int64 auiVertexDesc, unsigned int auiVertexCount, unsigned int auiLineCount, unsigned int auiDynamicBufferSize);

    unsigned int uiDynamicDataSize;                     // 170
    ConstructedSpinLock DynamicDataAccessSpinLock;      // 174
    void* pDynamicData;                                 // 180
};

BSDynamicLines::BSDynamicLines(unsigned __int64 auiVertexDesc, unsigned int auiVertexCount, unsigned int auiLineCount, unsigned int auiDynamicBufferSize)
{
    ucType = 13;
    BSGeometry_SetVertexDesc(this, auiVertexDesc);
    usVertexCount = static_cast<uint16_t>(auiVertexCount);
    usLineCount = static_cast<uint16_t>(auiLineCount);
    uiDynamicDataSize = auiDynamicBufferSize;
    pDynamicData = NiMalloc(auiDynamicBufferSize);
}
}   // namespace ns_BSDynamicLines_ctor_uint64

// @f4 0x142976d00  gamebryo/corelibs/nimain/BSDynamicLines.cpp:47
namespace ns_BSDynamicLines_ctor {
// Stand-in for the BSLines base; only the fields this constructor touches are modelled.
struct BSLines {
    BSLines();
    virtual void bslines_vtable_key();

    char pad0[0x158 - sizeof(void*)];
    unsigned char lineType;
    char pad1[0x160 - 0x159];
    uint32_t field160;
    char pad2[0x170 - 0x164];
};

struct BSDynamicLines : BSLines {
    BSDynamicLines();
    virtual void bsdynamiclines_vtable_key();

    uint32_t uiDynamicDataSize;
    BSSpinLock DynamicDataAccessSpinLock;
    void* pDynamicData;
};

// src: PC_PDB_2019 0x142976d00
BSDynamicLines::BSDynamicLines()
{
    uiDynamicDataSize = 0;
    DynamicDataAccessSpinLock.owningThread = 0;
    DynamicDataAccessSpinLock.lockCount = 0;
    DynamicDataAccessSpinLock;
    pDynamicData = nullptr;
    lineType = 13;
}
}   // namespace ns_BSDynamicLines_ctor

// @f4 0x142976db0  gamebryo/corelibs/nimain/BSDynamicLines.cpp:68
struct Object_142976db0 {
    char pad00[0x174];
    char lock[0xc];   // 174
    void* value;      // 180
};
void BSSpinLock_Lock(void* lock, uint32_t value);

// Runs BSSpinLock_Lock on the member at +0x174 and returns the pointer at +0x180.
void* BSDynamicLines_LockDynamicData(Object_142976db0* object)
{
    BSSpinLock_Lock(object->lock, 0);
    return object->value;
}

// @f4 0x142976de0  gamebryo/corelibs/nimain/BSDynamicLines.cpp:81
// The object whose spin lock is released.  src: reasoned name
struct LockOwner
{
    char pad0[0x174];
    BSSpinLock m_lock;  // +0x174
};

// Releases the lock, taking the owning-thread field with the last count.
// src: reasoned name
void BSDynamicLines_UnlockDynamicData(LockOwner* self)
{
    BSSpinLock* lock = &self->m_lock;
    uint32_t oldCount = lock->lockCount;
    uint32_t newCount = oldCount - 1;
    if (newCount == 0) {
        lock->owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lock->lockCount, newCount, oldCount);
    } else {
        _InterlockedDecrement((long*)&lock->lockCount);
    }
}

// @f4 0x142976e10  gamebryo/corelibs/nimain/BSDynamicLines.cpp:86
namespace ns_BSDynamicLines_SetDynamicDataSize {
struct BSDynamicLines;

struct BSDynamicLines
{
    void SetDynamicDataSize(uint32_t);

    uint8_t unknown000[0x170];
    uint32_t uiDynamicDataSize;
    uint8_t unknown174[0xc];
    void* pDynamicData;
};

void* NiMalloc_uint64(uint64_t);  // _NiMalloc (src: PDB 1.10.155)
void NiFree_NiMemoryDefines(void*);  // NiFree (src: f4decomp symbol map)

// src: PDB 1.10.155 (function name, parameter names, class names, member names)
void BSDynamicLines::SetDynamicDataSize(uint32_t auiDynamicDataSize)
{
    void* object;

    if (auiDynamicDataSize != this->uiDynamicDataSize)
    {
        NiFree_NiMemoryDefines(this->pDynamicData);
        object = NiMalloc_uint64((uint64_t)auiDynamicDataSize);
        this->uiDynamicDataSize = auiDynamicDataSize;
        this->pDynamicData = object;
        return;
    }
    this->uiDynamicDataSize = auiDynamicDataSize;
}
}   // namespace ns_BSDynamicLines_SetDynamicDataSize

// @f4 0x142976e70  gamebryo/corelibs/nimain/BSDynamicLines.cpp:102
namespace ns_BSDynamicLines_UpdateDynamicPositions {
namespace DirectX
{
    namespace PackedVector
    {
        typedef uint16_t HALF;

        HALF* XMConvertFloatToHalfStream(HALF* pOutputStream, size_t OutputStride, const float* pInputStream,
                                         size_t InputStride, size_t FloatCount);
    }
}


// src: PC_PDB_2019 (BSDynamicLines, fields of BSGeometry / BSTriShape it uses)
class BSDynamicLines
{
public:
    void UpdateDynamicPositions(NiPoint3* apPositions, bool abComputeBound);

    unsigned int GetDynamicVertexSize() const { return (unsigned int)(vertexDesc >> 2) & 0x3c; }

    char unk000[0x120];
    NiBound kModelBound;            // +120
    char unk130[0x20];
    uint64_t vertexDesc;            // +150
    char unk158[0xa];
    uint16_t usVertexCount;         // +162
    char unk164[0x1c];
    void* pDynamicData;             // +180
};

// src: PC_PDB_2019 0x142976e70
void BSDynamicLines::UpdateDynamicPositions(NiPoint3* apPositions, bool abComputeBound)
{
    using namespace DirectX::PackedVector;

    HALF* pData = (HALF*)pDynamicData;
    unsigned int uiStride = GetDynamicVertexSize();
    XMConvertFloatToHalfStream(pData, uiStride, &apPositions->x, sizeof(NiPoint3), usVertexCount);
    XMConvertFloatToHalfStream(pData + 1, uiStride, &apPositions->y, sizeof(NiPoint3), usVertexCount);
    XMConvertFloatToHalfStream(pData + 2, uiStride, &apPositions->z, sizeof(NiPoint3), usVertexCount);
    if (abComputeBound)
        kModelBound.ComputeFromData(usVertexCount, apPositions);
}
}   // namespace ns_BSDynamicLines_UpdateDynamicPositions

// @f4 0x142976f50  gamebryo/corelibs/nimain/BSDynamicLines.cpp:118
namespace ns_BSDynamicLines_UpdateDynamicColors {

struct BSDynamicLines {
    uint8_t pad0[0x150];
    uint64_t uiVertexDesc;
    uint8_t pad158[0xa];
    uint16_t usVertexCount;
    uint8_t pad164[0x1c];
    void* pDynamicData;

    void BSDynamicLines_UpdateDynamicColors(NiColorA* apColors) const;
};

void BSGraphics_Utility_ConvertFloatToUByteStream(uint8_t*, uint32_t, float*, uint32_t, uint32_t, float, float, uint16_t*);

void BSDynamicLines::BSDynamicLines_UpdateDynamicColors(NiColorA* apColors) const
{
    uint32_t stride = (uint32_t)(uiVertexDesc >> 2) & 0x3c;
    uint32_t offset = (uint32_t)(uiVertexDesc >> 0x16) & 0x3c;
    uint8_t* data = (uint8_t*)pDynamicData;
    BSGraphics_Utility_ConvertFloatToUByteStream(data + offset, stride, &apColors->r, 0x10, usVertexCount, 0.0f, 1.0f, 0);
    BSGraphics_Utility_ConvertFloatToUByteStream(data + offset + 1, stride, &apColors->g, 0x10, usVertexCount, 0.0f, 1.0f, 0);
    BSGraphics_Utility_ConvertFloatToUByteStream(data + offset + 2, stride, &apColors->b, 0x10, usVertexCount, 0.0f, 1.0f, 0);
    BSGraphics_Utility_ConvertFloatToUByteStream(data + offset + 3, stride, &apColors->a, 0x10, usVertexCount, 0.0f, 1.0f, 0);
}
}   // namespace ns_BSDynamicLines_UpdateDynamicColors

// @f4 0x1429770a0
namespace ns_BSDynamicLines_scalar_deleting_dtor {
// Reference: saved FNV niconsoledirect3dtexture.cpp owned-resource deleting teardown; own target RTTI, two resource paths and allocator mode independently resolved.
struct IRendererResourceManager {
virtual void slot0();
virtual void slot1();
virtual void slot2();
virtual void slot3();
virtual void CreateTriShapeRendererData();
virtual void CreateSubIndexTriShape();
virtual void IncRefTriShape();
virtual void DecRefTriShape();
virtual void slot8();
virtual void slot9();
virtual void IncRefDynamicTriShape();
virtual void DecRefDynamicTriShape();
virtual void ConvertBSTriShapeToBSDynamicTriShape();
virtual void ApplyMaterials();
virtual void SetTriShapeStreamDynamicFlags();
virtual void CreateParticleShape();
virtual void IncRefParticleShape();
virtual void DecRefParticleShape();
virtual void CreateLineShape();
virtual void slot19();
virtual void slot20();
virtual void slot21();
virtual void IncRefLines();
virtual void DecRefLines();
virtual void IncRefDynamicLines();
virtual void Release(void*);};extern IRendererResourceManager* IRendererResourceManager_pInstance;extern void NiFree(void*);
struct MemoryManager {void MemoryManager_UpdateInitState(int*);void Deallocate(void*,bool);};extern MemoryManager MemoryManager_Instance_cbuffer;extern int MemoryManager_Instance_uiinitFence;extern const unsigned char BSDynamicLines_vftable[];
// src: RTTI BSDynamicLines. Explicit ABI storage view; component headers remain unknown.
class NiTimeController;
class NiExtraDataContainer;
class NiNode;
class NiCollisionObject;
struct BSDynamicLines {const void* vtable;
void* field8;
void* m_kName_pData;
NiTimeController* m_spControllers_m_pObject;
NiExtraDataContainer* pExtra;
NiNode* m_pkParent;
void* field30;
void* field38;
void* field40;
void* field48;
void* field50;
void* field58;
void* field60;
void* field68;
void* field70;
void* field78;
void* field80;
void* field88;
void* field90;
void* field98;
void* fielda0;
void* fielda8;
void* fieldb0;
void* fieldb8;
void* fieldc0;
void* fieldc8;
void* fieldd0;
void* fieldd8;
void* fielde0;
void* fielde8;
void* fieldf0;
void* fieldf8;
NiCollisionObject* m_spCollisionObject_m_pObject;
void* m_uFlags_Flags;
void* uiUserData;
void* field118;
void* field120;
void* field128;
void* field130;
void* field138;
void* spSkinInstance_m_pObject;
void* resource;
void* uiVertexDesc;
void* field158;
void* field160;
void* field168;
void* field170;
void* field178;
void* buffer;void BSGeometry_SetRendererData(void*);void BSLines_dtor();BSDynamicLines* BSDynamicLines_scalar_deleting_dtor(unsigned);};
BSDynamicLines* BSDynamicLines::BSDynamicLines_scalar_deleting_dtor(unsigned flags){vtable=BSDynamicLines_vftable;if(buffer)NiFree(buffer);if(resource){IRendererResourceManager_pInstance->Release(resource);BSGeometry_SetRendererData(0);}BSLines_dtor();if(flags&1){if(MemoryManager_Instance_uiinitFence!=2)MemoryManager_Instance_cbuffer.MemoryManager_UpdateInitState(&MemoryManager_Instance_uiinitFence);MemoryManager_Instance_cbuffer.Deallocate(this,true);}return this;}
}   // namespace ns_BSDynamicLines_scalar_deleting_dtor

// @f4 0x142977140  gamebryo/corelibs/nimain/BSDynamicLines.h:30
class NiRTTI;
class BSDynamicLines;
extern const NiRTTI BSDynamicLines_ms_RTTI;

// src: RTTI identifies the receiver of BSDynamicLines_GetRTTI_2. The modding community identifies slot 2 as GetRTTI.
const NiRTTI* BSDynamicLines_GetRTTI(const BSDynamicLines*)
{
    return &BSDynamicLines_ms_RTTI;
}

// @f4 0x142b514e0  gamebryo/corelibs/nimain/BSDynamicLines.cpp:24
namespace ns_init_BSDynamicLines_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSDynamicLines_ms_RTTI;
extern TypeInfo BSLines_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSDynamicLines type by name.  src: STRING "BSDynamicLines"
void init_BSDynamicLines_ms_RTTI()
{
    NiRTTI_ctor(&BSDynamicLines_ms_RTTI, "BSDynamicLines", &BSLines_ms_RTTI);
}
}   // namespace ns_init_BSDynamicLines_ms_RTTI

// @f4 0x142976d50  gamebryo/corelibs/nimain/BSDynamicLines.cpp:52
namespace ns_BSDynamicLines_dtor {
extern "C" void* BSDynamicLines_vftable;
extern "C" void* IRendererResourceManager_pInstance;
extern "C" void NiFree_NiMemoryDefines(void* p);
extern "C" void BSGeometry_SetRendererData(void* self, void* p);
extern "C" void BSLines_dtor(void* self);

struct BSDynamicLines {
    void* vtable;
    uint8_t unk08[0x140];
    void* pRendererData;
    uint8_t unk150[0x30];
    void* pDynamicData;
};

extern "C" void BSDynamicLines_dtor(BSDynamicLines* self)
{
    self->vtable = &BSDynamicLines_vftable;
    if (self->pDynamicData != nullptr) {
        NiFree_NiMemoryDefines(self->pDynamicData);
    }
    if (self->pRendererData != nullptr) {
        void* obj = IRendererResourceManager_pInstance;
        void** vtbl = *reinterpret_cast<void***>(obj);
        typedef void (*Fn)(void*, void*);
        Fn fn = reinterpret_cast<Fn>(vtbl[0x19]);
        fn(obj, self->pRendererData);
        BSGeometry_SetRendererData(self, nullptr);
    }
    BSLines_dtor(self);
}
}   // namespace ns_BSDynamicLines_dtor
