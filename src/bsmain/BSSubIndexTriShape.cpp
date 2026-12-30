// Functions of bsmain/BSSubIndexTriShape in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSFixedString.h"
#include "MemoryManager.h"
#include <string.h>
#include <intrin.h>
#include <stdint.h>
#include "NiRefObject.h"
#include "BSTArray.h"
#include <new>
#include "NiPointer.h"
#include "fields/BSSubIndexTriShape.h"
#include "types/NiRTTI.h"
#include "types/BSSegmentDataStorage.h"

// @f4 0x141cd4c90  bsmain/BSSubIndexTriShape.cpp:177
uint64_t BSTriShape_CopyMembers();
uint64_t NiObject_Clone(uint64_t);
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface_4b {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

uint64_t BSSubIndexTriShape_CopyMembers(uint64_t self, uint64_t pkDest)
{
    BSTriShape_CopyMembers();
    const uint64_t value211 = *reinterpret_cast<const uint64_t*>(self + 0x170);
    const uint64_t callResult281 = NiObject_Clone(value211);
    const uint64_t value331 = *reinterpret_cast<const uint64_t*>(pkDest + 0x170);
    if (!(value331 == callResult281)) {
        if (!(callResult281 == 0)) {
            _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(callResult281)->value);
        }
        *reinterpret_cast<uint64_t*>(pkDest + 0x170) = callResult281;
        if (!(value331 == 0)) {
            const uint32_t atomicValue661 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value331)->value));
            if (!(atomicValue661 != 0)) {
                const uint64_t value721 = *reinterpret_cast<const uint64_t*>(value331);
                const uint64_t callResult751 = reinterpret_cast<DispatchInterface_4b*>(value331)->Invoke();
                return callResult751;
            } else {
                return callResult281;
            }
        } else {
            return callResult281;
        }
    } else {
        return callResult281;
    }
}

// @f4 0x141cd4cf0  bsmain/BSSubIndexTriShape.cpp:131
namespace ns_BSSubIndexTriShape_LoadBinary {
struct BSSubIndexTriShape;
struct Object2;
struct BSGeometrySegmentData;
struct NiStream;

struct BSSubIndexTriShape
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
    uint8_t pad11[0x15f];
    BSGeometrySegmentData* spSegmentData; // +0x170
};

struct Object2
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};

struct BSGeometrySegmentData
{
    virtual void vf0();
    virtual void* vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void* vf27(void*);
    int m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
};

struct NiStream
{
    uint8_t pad0[0x208];
    unsigned char m208; // +0x208
};


extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_Allocate(void*, int, int, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSGeometrySegmentSharedData_LoadSSF(void*, void*, void*);
Object2* BSGeometrySegmentData_ctor(void*);
void BSGeometrySegmentData_EnableAllSegments(void*);
void* BSTriShape_LoadBinary(void*, void*);

void BSSubIndexTriShape_LoadBinary(BSSubIndexTriShape* apArg1, NiStream& kStream)
{
    BSTriShape_LoadBinary(apArg1, &kStream);
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* result3 = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0 + 0x40, 0, 0);
    Object2* value5 = (Object2*)result3;
    if (result3 != 0)
    {
        Object2* result4 = BSGeometrySegmentData_ctor(result3);
        value5 = result4;
    }
    if (apArg1->spSegmentData != (void*)value5)
    {
        BSGeometrySegmentData* value7 = apArg1->spSegmentData;
        if (value5 != 0)
        {
            void* value6 = apArg1->spSegmentData;
            _InterlockedIncrement((long*)&value5->m8);
            value7 = (BSGeometrySegmentData*)value6;
        }
        apArg1->spSegmentData = (BSGeometrySegmentData*)value5;
        if (value7 != 0)
        {
            long count0 = _InterlockedDecrement((long*)&value7->m8);
            if (count0 == 0)
            {
                value7->vf1();
            }
        }
    }
    apArg1->spSegmentData->vf27(&kStream);
    if (apArg1->spSegmentData->m10 != 0)
    {
        BSGeometrySegmentSharedData_LoadSSF(apArg1->spSegmentData->m10, &apArg1->m10, &kStream.m208);
    }
    BSGeometrySegmentData_EnableAllSegments(apArg1->spSegmentData);
}
}   // namespace ns_BSSubIndexTriShape_LoadBinary

// @f4 0x141cd4dc0  bsmain/BSSubIndexTriShape.cpp:145
namespace ns_BSSubIndexTriShape_LinkObject {
struct BSSubIndexTriShape;

struct BSSubIndexTriShape
{
	char pad00[0x160];
	unsigned int TriangleCount;
	char pad164[0xc];
	unsigned __int64 spSegmentData;
};

void BSTriShape_LinkObject();
void BSGeometrySegmentData_ClampTotalNumPrimitives(unsigned __int64, unsigned int);

void BSSubIndexTriShape_LinkObject(BSSubIndexTriShape* apThis)
{
	BSTriShape_LinkObject();
	BSGeometrySegmentData_ClampTotalNumPrimitives(apThis->spSegmentData, apThis->TriangleCount);
}
}   // namespace ns_BSSubIndexTriShape_LinkObject

// @f4 0x141cd4df0  bsmain/BSSubIndexTriShape.cpp:156
void BSTriShape_RegisterStreamables();

void BSSubIndexTriShape_RegisterStreamables(void)
{
    BSTriShape_RegisterStreamables();
    return;
}

// @f4 0x141cd4e00  bsmain/BSSubIndexTriShape.cpp:162
namespace ns_BSSubIndexTriShape_SaveBinary {
struct BSSubIndexTriShape;
class BSGeometrySegmentData;

struct BSSubIndexTriShape
{
	char pad00[0x170];
	BSGeometrySegmentData* spSegmentData;
};

class BSGeometrySegmentData
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30(unsigned __int64);
};

void BSTriShape_SaveBinary();

void BSSubIndexTriShape_SaveBinary(BSSubIndexTriShape* apThis, unsigned __int64 kStream)
{
	BSTriShape_SaveBinary();
	apThis->spSegmentData->V30(kStream);
}
}   // namespace ns_BSSubIndexTriShape_SaveBinary

// @f4 0x141cd4e40  bsmain/BSSubIndexTriShape.cpp:169
void BSTriShape_IsEqual();

void BSSubIndexTriShape_IsEqual(void)
{
    BSTriShape_IsEqual();
    return;
}

// @f4 0x141cd4e50  bsmain/BSSubIndexTriShape.cpp:128
namespace ns_BSSubIndexTriShape_CreateObject {
extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

class MemoryManager
{
public:
    static MemoryManager& Instance()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    __declspec(nothrow) void* Allocate(size_t size, unsigned int alignment, bool aligned);
    void Deallocate(void* memory, bool aligned);

protected:
    static __declspec(nothrow) void UpdateInitState(char* buffer, unsigned int* fence);
};

enum MEM_CONTEXT : int
{
    kParticles = 0x3b
};

extern __declspec(thread) MEM_CONTEXT etMemContextS;

class AutoMemContext
{
public:
    explicit AutoMemContext(MEM_CONTEXT context) : previousContext(etMemContextS)
    {
        etMemContextS = context;
    }

    ~AutoMemContext()
    {
        etMemContextS = previousContext;
    }

private:
    MEM_CONTEXT previousContext;
};

class NiObject : public NiRefObject
{
public:
    static void* operator new(size_t size) throw()
    {
        return MemoryManager::Instance().Allocate(size, 0x10, true);
    }

    static void operator delete(void* memory)
    {
        MemoryManager::Instance().Deallocate(memory, false);
    }
};

class BSGeometry : public NiObject
{
public:
    unsigned char m_pad[0xf8];
    unsigned __int64 m_flags;
    unsigned char m_pad2[0x48];
    volatile unsigned char m_flagByte;
    unsigned char m_pad3[7];
};

class BSTriShape : public BSGeometry
{
public:
    __declspec(nothrow) BSTriShape();

private:
    unsigned char triState[16];
};

static_assert(sizeof(BSTriShape) == 368, "layout");

class BSGeometrySegmentData;
class BSGraphicsIndexBuffer;

class BSSubIndexTriShape : public BSTriShape
{
public:
    static NiObject* CreateObject();

private:
    __forceinline BSSubIndexTriShape() : BSTriShape()
    {
        spSegmentData = nullptr;
        pCustomIndexBuffer = nullptr;
        uiNumCustomIndices = 0;
        m_flagByte = 8;
    }

    BSGeometrySegmentData* spSegmentData;
    BSGraphicsIndexBuffer* pCustomIndexBuffer;
    unsigned int uiNumCustomIndices;
    unsigned char tail[12];
};

static_assert(sizeof(BSSubIndexTriShape) == 400, "layout");

// src: PC_PDB_2019 0x141cd4e50
NiObject* BSSubIndexTriShape::CreateObject()
{
    AutoMemContext context(kParticles);
    return new BSSubIndexTriShape;
}
}   // namespace ns_BSSubIndexTriShape_CreateObject

// @f4 0x141cd4fd0  bsmain/BSSubIndexTriShape.cpp:44
namespace ns_BSSubIndexTriShape_ctor_uint {
struct MemoryManager;
struct GeometryBuffers;
struct VertexDescription;
struct GeometryVTable;
struct SegmentReferenceVTable;
struct SegmentRange;

struct GeometrySegmentData
{
    const SegmentReferenceVTable* vtable;
    long referenceCount;
};

struct SubIndexShapeSegments
{
    GeometrySegmentData* data;
    SegmentRange* ranges;
    uint32_t rangeCount;
};

struct BSSubIndexTriShape
{
    const GeometryVTable* vtable;

    uint8_t& GeometryType()
    {
        return *(reinterpret_cast<uint8_t*>(this) + 0x158);
    }

    SubIndexShapeSegments& Segments()
    {
        return *reinterpret_cast<SubIndexShapeSegments*>(reinterpret_cast<uint8_t*>(this) + 0x170);
    }
};

extern const GeometryVTable BSSubIndexTriShape_vftable;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

BSSubIndexTriShape* BSTriShape_ctor_uint64(BSSubIndexTriShape* shape, GeometryBuffers* buffers,
    VertexDescription* description, uint32_t vertexCount, uint32_t triangleCount);
GeometrySegmentData* BSGeometrySegmentData_ctor_uint(void* storage, uint32_t segmentCount, uint32_t triangleCount);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

inline void* AllocateSegments()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x40, 0, false);
}

BSSubIndexTriShape* BSSubIndexTriShape_ctor_uint(BSSubIndexTriShape* shape, uint32_t auiTriangleCount,
    uint32_t auiSegmentCount, uint32_t auiVertexCount)
{
    BSTriShape_ctor_uint64(shape, 0, 0, auiVertexCount, auiTriangleCount);
    shape->vtable = &BSSubIndexTriShape_vftable;

    void* storage = AllocateSegments();
    GeometrySegmentData* data = storage ? BSGeometrySegmentData_ctor_uint(storage, auiSegmentCount, auiTriangleCount) : 0;
    shape->Segments().data = data;
    if (data)
        _InterlockedIncrement(&data->referenceCount);
    shape->Segments().ranges = 0;
    shape->Segments().rangeCount = 0;
    shape->GeometryType() = 8;
    return shape;
}
}   // namespace ns_BSSubIndexTriShape_ctor_uint

// @f4 0x141cd5100  bsmain/BSSubIndexTriShape.cpp:89
namespace ns_BSSubIndexTriShape_KillCustomIndexBuffer {
extern "C" void BSGraphics_Renderer_DecRef_IndexBuffer(void* self, void* ptr);
extern "C" void* BSGraphics_gRenderer;

struct BSSubIndexTriShape {
    uint8_t unk00[0x178];
    void* pCustomIndexBuffer;
    uint32_t uiNumCustomIndices;
};

extern "C" void BSSubIndexTriShape_KillCustomIndexBuffer(BSSubIndexTriShape* self)
{
    void* ptr = self->pCustomIndexBuffer;
    if (ptr != nullptr) {
        BSGraphics_Renderer_DecRef_IndexBuffer(&BSGraphics_gRenderer, ptr);
        self->pCustomIndexBuffer = nullptr;
        self->uiNumCustomIndices = 0;
    }
}
}   // namespace ns_BSSubIndexTriShape_KillCustomIndexBuffer

// @f4 0x141cd5140  bsmain/BSSubIndexTriShape.cpp:107
namespace ns_BSSubIndexTriShape_AdjustSegmentData {
struct BSSubIndexTriShape;
struct NiRefObject;
struct BSGeometrySegmentData;

struct BSSubIndexTriShape
{
    uint8_t pad0[0x170];
    BSGeometrySegmentData* spSegmentData;
    void AdjustSegmentData(unsigned int apArg2, unsigned int apArg3, unsigned int apArg4, bool apArg5);
};

struct NiRefObject
{
    virtual void vf0();
    virtual void* DeleteThis();
    int m_uiRefCount;
};

struct BSGeometrySegmentData
{
    virtual void vf0();
    virtual void* vf1();
    int m8;
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned char BSSegmentDataStorage_TagS[];
NiRefObject* MemoryManager_Allocate(void*, int, int, int);
void* MemoryManager_UpdateInitState(void*, void*, int, int);
NiRefObject* BSGeometrySegmentData_ctor(NiRefObject*);
void* BSGeometrySegmentData_CopyFrom(NiRefObject*, void*);
void* BSGeometrySegmentData_AdjustSegmentData(NiRefObject*, int, int, int, unsigned char);
void* NiObjectNET_GetOrCreateExtraData_lambda_015c1785(BSSubIndexTriShape*, void*, void*);

void BSSubIndexTriShape::AdjustSegmentData(unsigned int auiSegmentIndex, unsigned int auiSubSegmentIndex, unsigned int auiNumPrimitives, bool abDisableAllOtherSegments)
{
    NiRefObject* value7;
    if (spSegmentData != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence, auiSubSegmentIndex, auiNumPrimitives);
        }
        NiRefObject* result2 = (NiRefObject*)(MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0 + 0x40, 0, 0));
        if (result2 != 0)
        {
            value7 = BSGeometrySegmentData_ctor(result2);
            if (value7 != 0)
            {
                _InterlockedIncrement((long*)&value7->m_uiRefCount);
            }
        }
        else
        {
            value7 = 0;
        }
        BSGeometrySegmentData_CopyFrom(value7, spSegmentData);
        BSGeometrySegmentData_AdjustSegmentData(value7, auiSegmentIndex, auiSubSegmentIndex, auiNumPrimitives, abDisableAllOtherSegments);
        void* tmp = this;
        NiObjectNET_GetOrCreateExtraData_lambda_015c1785(this, BSSegmentDataStorage_TagS, &tmp);
        if ((void*)spSegmentData != value7)
        {
            BSGeometrySegmentData* value12 = spSegmentData;
            if (value7 != 0)
            {
                void* value11 = spSegmentData;
                _InterlockedIncrement((long*)&value7->m_uiRefCount);
                value12 = (BSGeometrySegmentData*)value11;
            }
            spSegmentData = (BSGeometrySegmentData*)value7;
            if (value12 != 0)
            {
                long count0 = _InterlockedDecrement((long*)&value12->m8);
                if (count0 == 0)
                {
                    value12->vf1();
                }
            }
        }
        if (value7 != 0)
        {
            if (_InterlockedDecrement((long*)&value7->m_uiRefCount) == 0)
            {
                value7->DeleteThis();
            }
        }
    }
}
}   // namespace ns_BSSubIndexTriShape_AdjustSegmentData

// @f4 0x141cd5260  bsmain/BSSubIndexTriShape.cpp:62
namespace ns_BSSubIndexTriShape_CreateCustomIndexBuffer {
// Global allocator/registry object used by both helpers below.
extern char BSGraphics_gRenderer;

// Releases the reference held on a previously installed block.
extern "C" void BSGraphics_Renderer_DecRef_IndexBuffer(void* allocator, void* block);
// Installs a block described by a count and a payload pointer; returns the block.
extern "C" void* BSGraphics_Renderer_CreateIndexBuffer(void* allocator, uint32_t count, void* payload);

struct BSSubIndexTriShape {
    uint64_t unk000, unk008, unk010, unk018, unk020, unk028, unk030, unk038;
    uint64_t unk040, unk048, unk050, unk058, unk060, unk068, unk070, unk078;
    uint64_t unk080, unk088, unk090, unk098, unk0a0, unk0a8, unk0b0, unk0b8;
    uint64_t unk0c0, unk0c8, unk0d0, unk0d8, unk0e0, unk0e8, unk0f0, unk0f8;
    uint64_t unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158, unk160, unk168, unk170;
    void* pCustomIndexBuffer;
    uint32_t uiNumCustomIndices;
};

struct Source {
    uint64_t unk00;
    void* payload;
    uint64_t unk10;
    uint32_t count;
};

void BSSubIndexTriShape_CreateCustomIndexBuffer(BSSubIndexTriShape* target, Source* arBuffer) {
    if (target->pCustomIndexBuffer) {
        BSGraphics_Renderer_DecRef_IndexBuffer(&BSGraphics_gRenderer, target->pCustomIndexBuffer);
        target->pCustomIndexBuffer = 0;
        target->uiNumCustomIndices = 0;
    }
    target->pCustomIndexBuffer = BSGraphics_Renderer_CreateIndexBuffer(&BSGraphics_gRenderer, arBuffer->count, arBuffer->payload);
    target->uiNumCustomIndices = arBuffer->count;
}
}   // namespace ns_BSSubIndexTriShape_CreateCustomIndexBuffer

// @f4 0x141cd52d0  bsmain/BSSubIndexTriShape.cpp:75
namespace ns_BSSubIndexTriShape_SetCustomIndexBuffer {
struct BSSubIndexTriShape;

struct BSSubIndexTriShape
{
	char pad00[0x178];
	unsigned __int64 pCustomIndexBuffer;
	unsigned int uiNumCustomIndices;
    void SetCustomIndexBuffer(unsigned int auiArg1, unsigned __int64 auiArg2);
};

extern char BSGraphics_gRenderer[];
void BSGraphics_Renderer_DecRef_IndexBuffer(void*, unsigned __int64);
unsigned __int64 BSGraphics_Renderer_IncRef_IndexBuffer(void*, unsigned __int64);

void BSSubIndexTriShape::SetCustomIndexBuffer(unsigned int aNewNumCustomIndices, unsigned __int64 arNewCustomIndexBuffer)
{
	unsigned __int64 u1782 = pCustomIndexBuffer;
	if (u1782)
	{
	BSGraphics_Renderer_DecRef_IndexBuffer(BSGraphics_gRenderer, u1782);
	pCustomIndexBuffer = 0;
	uiNumCustomIndices = 0;
	}
	pCustomIndexBuffer = arNewCustomIndexBuffer;
	unsigned __int64 indexBuffer = BSGraphics_Renderer_IncRef_IndexBuffer(BSGraphics_gRenderer, arNewCustomIndexBuffer);
	unsigned __int64 v1 = indexBuffer;
	uiNumCustomIndices = (unsigned int)aNewNumCustomIndices;
}
}   // namespace ns_BSSubIndexTriShape_SetCustomIndexBuffer

// @f4 0x141cd5340  bsmain/BSSubIndexTriShape.cpp:34
extern uint8_t BSSubIndexTriShape_vftable[];
void BSTriShape_ctor();

uint64_t * BSSubIndexTriShape_ctor(uint64_t *self)

{
  BSTriShape_ctor();
  *self = (uint64_t)BSSubIndexTriShape_vftable;
  self[0x2e] = 0;
  self[0x2f] = 0;
  *(uint32_t *)(self + 0x30) = 0;
  *(uint8_t *)(self + 0x2b) = 8;
  return self;
}

// @f4 0x141cd5440  bsmain/BSSubIndexTriShape.cpp:128
// Same code as 0x14019c020 (matched). Original name unknown.
void BSSubIndexTriShape_CreateObject();

void CreateNS_BSSubIndexTriShape_Create(void)
{
    BSSubIndexTriShape_CreateObject();
    return;
}

// @f4 0x141cd54e0  gamebryo/corelibs/nimain/NiObjectNET.h:107
namespace ns_NiObjectNET_GetOrCreateExtraData_lambda_015c1785 {
struct SubMap {
    uint64_t unk00[3];
    uint64_t lock;
};

extern "C" uint8_t MemoryManager_Instance_cbuffer;
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
extern "C" void* MemoryManager_Allocate(void* mgr, size_t size, uint32_t align, bool zero);
extern "C" void MemoryManager_Deallocate(void* mgr, void* ptr, bool zero);
extern "C" SubMap* NiExtraDataContainer_ctor(void* ptr, uint32_t arg);
extern "C" void BSTArray_NiPointer_NiExtraData_BSTArrayHeapAllocator_dtor(SubMap* sub);
extern "C" void BSReadWriteLock_LockForWrite(void* lock);
extern "C" void BSReadWriteLock_UnlockWrite(void* lock);
extern "C" void NiExtraDataContainer_GetOrCreate_lambda_015c1785(SubMap* sub, void* a2, void* a3);
extern "C" __declspec(thread) uint32_t etMemContextS;

static inline void* GetMemMgr() {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return &MemoryManager_Instance_cbuffer;
}

struct AutoWriteLock {
    void* lock;
    AutoWriteLock(void* l) : lock(l) {
        BSReadWriteLock_LockForWrite(l);
    }
    ~AutoWriteLock() {
        if (lock) {
            BSReadWriteLock_UnlockWrite(lock);
        }
    }
};

struct AutoTag {
    uint32_t prev;
    AutoTag(uint32_t v) {
        prev = etMemContextS;
        etMemContextS = v;
    }
    ~AutoTag() {
        etMemContextS = prev;
    }
};

struct Handler {
    uint64_t unk00[4];
    SubMap* subMap;

    void Dispatch(void* a2, void* a3);
};

// Lazily initializes the sub-map under a TLS memory tag and dispatches to it.
// src: reasoned name
void Handler::Dispatch(void* arKey, void* arFunc) {
    AutoTag tag(0x3c);
    if (!subMap) {
        void* mem = MemoryManager_Allocate(GetMemMgr(), sizeof(SubMap), 0, false);
        SubMap* created = mem ? NiExtraDataContainer_ctor(mem, 1) : NULL;
        if (_InterlockedCompareExchange64(reinterpret_cast<long long*>(&subMap), reinterpret_cast<long long>(created), 0) != 0 && created) {
            {
                AutoWriteLock guard(&created->lock);
            }
            BSTArray_NiPointer_NiExtraData_BSTArrayHeapAllocator_dtor(created);
            MemoryManager_Deallocate(GetMemMgr(), created, false);
        }
    }
    NiExtraDataContainer_GetOrCreate_lambda_015c1785(subMap, arKey, arFunc);
}
}   // namespace ns_NiObjectNET_GetOrCreateExtraData_lambda_015c1785

// @f4 0x141cd5620  bsmain/BSSegmentDataStorage.h:55
namespace ns_BSSegmentDataStorage_ctor {


class NiExtraData;
void NiExtraData_ctor_BSFixedString(NiExtraData* data, const BSFixedString* name);

// The name segment data is stored under.
extern const BSFixedString BSSegmentDataStorage_TagS;

// Named data attached to a scene object.  src: Gamebryo naming
// Its own constructor is out of line in the game; here it is the one call.
class __declspec(novtable) NiExtraData {
public:
    NiExtraData(const BSFixedString& name) { NiExtraData_ctor_BSFixedString(this, &name); }
    virtual ~NiExtraData();

    uint64_t unk08;
    uint64_t m_kName_pData;
};

// Extra data that keeps a mesh's segment data alive.  src: RTTI
class BSSegmentDataStorage : public NiExtraData {
public:
    BSSegmentDataStorage(NiRefObject* data);
    virtual ~BSSegmentDataStorage();

    NiPointer<NiRefObject> segmentData;
};

// Takes a reference on the segment data and stores it under the fixed name.
BSSegmentDataStorage::BSSegmentDataStorage(NiRefObject* apData) : NiExtraData(BSSegmentDataStorage_TagS), segmentData(apData)
{
}
}   // namespace ns_BSSegmentDataStorage_ctor

// @f4 0x141cd5670  bsmain/BSSegmentDataStorage.h:56
namespace ns_BSSegmentDataStorage_dtor {
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();
	volatile long m_uiRefCount;
};
struct BSSegmentDataStorage
{
	void** pVtable;
	char pad08[0x10];
	NiRefObject* spSegmentData;
};
extern void* BSSegmentDataStorage_vftable[];
void NiExtraData_dtor(BSSegmentDataStorage* apThis);

void BSSegmentDataStorage_dtor(BSSegmentDataStorage* apThis)
{
	apThis->pVtable = BSSegmentDataStorage_vftable;
	if (NiRefObject* p18 = apThis->spSegmentData)
	{
		if (_InterlockedDecrement(&p18->m_uiRefCount) == 0)
			p18->DeleteThis();
	}
	NiExtraData_dtor(apThis);
}
}   // namespace ns_BSSegmentDataStorage_dtor

// @f4 0x141cd56b0
namespace ns_BSSegmentDataStorage_scalar_deleting_dtor {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();
	volatile long m_uiRefCount;
};

struct BSSegmentDataStorage
{
	void** pVtable;
	char pad08[0x10];
	NiRefObject* spSegmentData;
};
extern void* BSSegmentDataStorage_vftable[];
void NiExtraData_dtor(BSSegmentDataStorage* apThis);

BSSegmentDataStorage* BSSegmentDataStorage_scalar_deleting_dtor(BSSegmentDataStorage* apThis, unsigned int auiFlags)
{
	apThis->pVtable = BSSegmentDataStorage_vftable;
	if (NiRefObject* p18 = apThis->spSegmentData)
	{
		if (_InterlockedDecrement(&p18->m_uiRefCount) == 0)
			p18->DeleteThis();
	}
	NiExtraData_dtor(apThis);
	if (auiFlags & 1)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Instance_cbuffer.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace ns_BSSegmentDataStorage_scalar_deleting_dtor

// @f4 0x141cd5730
namespace ns_BSSubIndexTriShape_scalar_deleting_dtor {
struct BSGeometrySegmentData {
    virtual void Unknown00();
    virtual void Destroy();
    volatile long refCount;
};

struct BSSubIndexTriShape {
    void** vtable;
    uint8_t base[0x168];
    BSGeometrySegmentData* spSegmentData;
    void* pCustomIndexBuffer;
    uint32_t uiNumCustomIndices;
};

void BSGraphics_Renderer_DecRef_IndexBuffer(void* pool, void* segments);
void BSTriShape_dtor(BSSubIndexTriShape* object);
void MemoryManager_UpdateInitState(void* pool, void* flag);
void MemoryManager_Deallocate(void* pool, void* block, bool aligned);

extern void* BSSubIndexTriShape_vftable[];
extern char BSGraphics_gRenderer;
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

// Scalar deleting destructor of the sub-index shape: frees its segment data and shared reference, then the base shape.
BSSubIndexTriShape* BSSubIndexTriShape_scalar_deleting_dtor(BSSubIndexTriShape* object, uint32_t flags)
{
    object->vtable = BSSubIndexTriShape_vftable;
    if (object->pCustomIndexBuffer) {
        BSGraphics_Renderer_DecRef_IndexBuffer(&BSGraphics_gRenderer, object->pCustomIndexBuffer);
        object->pCustomIndexBuffer = 0;
        object->uiNumCustomIndices = 0;
    }
    BSGeometrySegmentData* shared = object->spSegmentData;
    if (shared && _InterlockedDecrement(&shared->refCount) == 0) {
        shared->Destroy();
    }
    BSTriShape_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, true);
    }
    return object;
}
}   // namespace ns_BSSubIndexTriShape_scalar_deleting_dtor

// @f4 0x141cd57e0  gamebryo/corelibs/nimain/BSGeometrySegmentData.h:255
// src: PC_PDB_2019 0x141cd57e0 (BSMain/BSSubIndexTriShape.cpp)

template <class T>
inline T NiMin(T a, T b)
{
    return a < b ? a : b;
}

// src: PC_PDB_2019 (BSGeometrySegmentData, reduced)
class BSGeometrySegmentData
{
public:
    struct Segment
    {
        unsigned int uiStartIndex;       // 00
        unsigned int uiNumPrimitives;    // 04
        unsigned int uiParentArrayIndex; // 08
        unsigned int uiNumSubSegments;   // 0c
        unsigned int uiFirstSubSegment;  // 10
    };

    bool ClampTotalNumPrimitives(unsigned int auiTriShapePrimitives);

    char pad00[0x18];
    Segment* pSegments;                  // 18
    void* pSegmentDrawData;              // 20
    unsigned int uiNumDraws;             // 28
    unsigned int uiNumSegments;          // 2c
    unsigned int uiTotalNumSegments;     // 30
    unsigned int uiTotalNumPrimitives;   // 34
};

bool BSGeometrySegmentData::ClampTotalNumPrimitives(unsigned int auiTriShapePrimitives)
{
    bool bClamped = false;
    if (uiTotalNumPrimitives > auiTriShapePrimitives)
    {
        bClamped = true;
        uiTotalNumPrimitives = NiMin(uiTotalNumPrimitives, auiTriShapePrimitives);
    }
    for (unsigned int i = 0; i < uiTotalNumSegments; ++i)
    {
        Segment& kSegment = pSegments[i];
        unsigned int uiEnd = kSegment.uiStartIndex + kSegment.uiNumPrimitives * 3;
        unsigned int uiMaxIndex = auiTriShapePrimitives * 3;
        if (uiEnd > uiMaxIndex)
        {
            bClamped = true;
            kSegment.uiNumPrimitives -= (uiEnd - uiMaxIndex) / 3;
        }
    }
    return bClamped;
}

// @f4 0x141cd5860  bsmain/BSSubIndexTriShape.h:57
namespace ns_BSSubIndexTriShape_GetCustomIndexBuffer {
struct BSSubIndexTriShape {
    char m_pad_0x0[0x178];
    void* pCustomIndexBuffer;
};

void* BSSubIndexTriShape_GetCustomIndexBuffer(const BSSubIndexTriShape* self) { return self->pCustomIndexBuffer; }
}   // namespace ns_BSSubIndexTriShape_GetCustomIndexBuffer

// @f4 0x141cd5870  bsmain/BSSegmentDataStorage.h:50
extern const NiRTTI BSSegmentDataStorage_ms_RTTI;


// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSSegmentDataStorage::GetRTTI() const
{
    return &BSSegmentDataStorage_ms_RTTI;
}

// @f4 0x141cd5880  bsmain/BSSubIndexTriShape.h:44
namespace ns_BSSubIndexTriShape_GetRTTI {
struct NiRTTI;
extern const NiRTTI BSSubIndexTriShape_ms_RTTI;

class BSSubIndexTriShape {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSSubIndexTriShape::GetRTTI() const
{
    return &BSSubIndexTriShape_ms_RTTI;
}
}   // namespace ns_BSSubIndexTriShape_GetRTTI

// @f4 0x141cd5890  bsmain/BSSubIndexTriShape.h:61
namespace ns_BSSubIndexTriShape_GetSegmentData {
class BSGeometrySegmentData;
struct BSSubIndexTriShape {
    char m_pad_0x0[0x170];
    BSGeometrySegmentData* spSegmentData;
};

BSGeometrySegmentData* BSSubIndexTriShape_GetSegmentData(const BSSubIndexTriShape* self) { return self->spSegmentData; }
}   // namespace ns_BSSubIndexTriShape_GetSegmentData

// @f4 0x141cd58a0  bsmain/BSSubIndexTriShape.h:62
class BSSubIndexTriShape;

BSSubIndexTriShape* BSSubIndexTriShape_IsSubIndexTriShape(BSSubIndexTriShape* self)
{
    return self;
}

// @f4 0x141cd58b0  gamebryo/corelibs/nimain/BSGeometrySegmentData.h:318
// lea rax, [rcx + 0x10]. // src: reasoned name

void* BSGeometrySegmentData_QSharedData(void* self)
{
    return (char*)self + 0x10;
}

// @f4 0x141cd58c0  bsmain/BSSubIndexTriShape.h:63
struct RefCountedObject
{
    void* vtable;
    volatile long refCount;
    uint32_t unk0C;

    void* unk168;
    void* next;
};


extern "C" void BSSubIndexTriShape_SetSegmentData(RefCountedObject* self, RefCountedObject* target)
{
    RefCountedObject* rax = self;
    RefCountedObject* current = *(RefCountedObject* *)&((fields::BSSubIndexTriShape *)self)->spSegmentData_m_pObject;

    if (current != target)
    {
        if (target != nullptr)
        {
            _InterlockedIncrement(&target->refCount);
        }

        *(RefCountedObject**)((uint8_t*)rax + 0x170) = target;

        if (current != nullptr)
        {
            if (_InterlockedDecrement(&current->refCount) == 0)
            {
                void** vtable_ptr = (void**)current->vtable;
                void* destructor_ptr = vtable_ptr[1];
                ((void (*)(RefCountedObject*))destructor_ptr)(current);
            }
        }
    }
}

// @f4 0x141cd5900  bsmain/BSSegmentDataStorage.h:66
namespace ns_BSSegmentDataStorage_Tag {
extern char BSSegmentDataStorage_TagS;

class BGSProcedureRangeExecState
{
public:
    const void* BSSegmentDataStorage_Tag() const;
};

const void* BGSProcedureRangeExecState::BSSegmentDataStorage_Tag() const
{
    return &BSSegmentDataStorage_TagS;
}
}   // namespace ns_BSSegmentDataStorage_Tag

// @f4 0x142af4d00  bsmain/BSSubIndexTriShape.cpp:17
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSSubIndexTriShape_ms_RTTI;
extern TypeInfo BSTriShape_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSSubIndexTriShape type by name.  src: STRING "BSSubIndexTriShape"
void init_BSSubIndexTriShape_ms_RTTI()
{
    NiRTTI_ctor(&BSSubIndexTriShape_ms_RTTI, "BSSubIndexTriShape", &BSTriShape_ms_RTTI);
}
