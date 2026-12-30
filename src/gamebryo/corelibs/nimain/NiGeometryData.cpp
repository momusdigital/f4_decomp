// Functions of gamebryo/corelibs/nimain/NiGeometryData in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include <stddef.h>
#include <stdint.h>
#include "MemoryManager.h"
#include <string.h>
#include <intrin.h>
#include "NiRefObject.h"
#include <xmmintrin.h>
#include "NiBound.h"
#include "shared/NiColorA.h"
#include "NiPoint2.h"
#include "NiObject.h"
#include "types/NiStream.h"
#include "types/NiAdditionalGeometryData.h"

// @f4 0x141bae260  gamebryo/corelibs/nimain/NiGeometryData.cpp:535
namespace ns_NiGeometryData_LoadBinary {

struct NiBinaryStream
{
    virtual void f0();
    virtual void f1();
    virtual void Seek();
    virtual void GetPosition();
    virtual void GetBufferInfo();
    virtual uint64_t Read(void*, uint64_t);

    uint64_t m_uiRead;
};


class NiGeometryData
{
public:
    template <class T> class TConstPtrAllocation
    {
    public:
        TConstPtrAllocation() : Ptr(0) {}
        TConstPtrAllocation(T* apPtr) : Ptr(apPtr) {}
        operator T*() const { return Ptr; }
        T* Ptr;
    };
    template <class T> class TPtrAllocation : public TConstPtrAllocation<T>
    {
    public:
        TPtrAllocation() {}
        TPtrAllocation(T* apPtr) : TConstPtrAllocation<T>(apPtr) {}
    };
    static TPtrAllocation<NiPoint3> AllocateVertices(unsigned int auiCount, unsigned int auiAlign, bool abClear)
    {
        unsigned int uiSize = auiCount * sizeof(NiPoint3);
        TPtrAllocation<NiPoint3> kAlloc((NiPoint3*)MemoryManager::Instance().Allocate(uiSize, auiAlign, true));
        if (abClear && kAlloc.Ptr && uiSize)
            memset(kAlloc.Ptr, 0, uiSize);
        return kAlloc;
    }
    TPtrAllocation<NiPoint3> AllocateVertices(unsigned int auiCount) const { return AllocateVertices(auiCount, 16, false); }
    void* m_vtable;
    uint64_t m_base;
    uint16_t m_usVertices;
    uint16_t m_usID;
    uint16_t m_usDirtyFlags;
    uint16_t m_usDataFlags;
    uint64_t m_unknown18;
    NiBound m_kBound;
    TPtrAllocation<NiPoint3> VertexA;
    void* NormalA;
    void* ColorA;
    void* TextureA;
    uint64_t VBLock;
    uint32_t m_uiMaterialCRC;
    void* m_spAdditionalGeomData;
    uint8_t m_ucKeepFlags;
    uint8_t m_ucCompressFlags;
    bool m_bSaveVertexData;
    bool m_bIgnoreKeepFlags;

    unsigned short GetTextureSets() const { return m_usDataFlags & 1; }
    void LoadBinary(NiStream& kStream);
};

void NiObject_LoadBinary(void*, void*);
void NiStream_GetGroupFromID(NiStream*, uint32_t);
void NiBound_LoadBinary(void*, NiStream*);
void NiColorA_LoadBinary_uint(NiStream*, void*, uint32_t);
void NiStream_ReadLinkID(void*);


void NiGeometryData::LoadBinary(NiStream& kStream)
{
    unsigned int uiID;
    unsigned char bHasVertex;
    unsigned char bHasNormal;
    unsigned char bHasColor;

    NiObject_LoadBinary(this, &kStream);

    NiBinaryStream* stream = *(NiBinaryStream**)((uint8_t*)&kStream + 0x398);
    uint64_t read = stream->Read(&uiID, 4);
    stream->m_uiRead += read;
    NiStream_GetGroupFromID(&kStream, uiID);

    stream = *(NiBinaryStream**)((uint8_t*)&kStream + 0x398);
    read = stream->Read((uint8_t*)this + 0x10, 2);
    stream->m_uiRead += read;

    stream = *(NiBinaryStream**)((uint8_t*)&kStream + 0x398);
    read = stream->Read((uint8_t*)this + 0x68, 1);
    stream->m_uiRead += read;

    stream = *(NiBinaryStream**)((uint8_t*)&kStream + 0x398);
    read = stream->Read((uint8_t*)this + 0x69, 1);
    stream->m_uiRead += read;

    stream = *(NiBinaryStream**)((uint8_t*)&kStream + 0x398);
    read = stream->Read(&bHasVertex, 1);
    stream->m_uiRead += read;

    if (bHasVertex != 0)
    {
        this->VertexA = AllocateVertices(this->m_usVertices);

        if (this->m_bSaveVertexData)
        {
            stream = *(NiBinaryStream**)((uint8_t*)&kStream + 0x398);
            read = stream->Read(this->VertexA, ((uint64_t)((unsigned int)this->m_usVertices * 3)) << 2);
            stream->m_uiRead += read;
        }
        else
        {
            memset(this->VertexA, 0, sizeof(NiPoint3) * this->m_usVertices);
        }
    }

    stream = *(NiBinaryStream**)((uint8_t*)&kStream + 0x398);
    unsigned int vertexCount = this->m_usVertices;
    read = stream->Read((uint8_t*)this + 0x16, 2);
    stream->m_uiRead += read;

    if ((this->m_usDataFlags & 0xf000) != 0)
        vertexCount *= 3;

    stream = *(NiBinaryStream**)((uint8_t*)&kStream + 0x398);
    read = stream->Read((uint8_t*)this + 0x58, 4);
    stream->m_uiRead += read;

    stream = *(NiBinaryStream**)((uint8_t*)&kStream + 0x398);
    read = stream->Read(&bHasNormal, 1);
    stream->m_uiRead += read;

    if (bHasNormal != 0)
    {
        unsigned int normalSize = vertexCount * 3;
        normalSize <<= 2;
        this->NormalA = MemoryManager::Instance().Allocate(normalSize, 4, true);

        if (this->m_bSaveVertexData)
        {
            stream = *(NiBinaryStream**)((uint8_t*)&kStream + 0x398);
            read = stream->Read(this->NormalA, ((uint64_t)(vertexCount * 3)) << 2);
            stream->m_uiRead += read;
        }
    }

    NiBound_LoadBinary(&this->m_kBound, &kStream);

    stream = *(NiBinaryStream**)((uint8_t*)&kStream + 0x398);
    read = stream->Read(&bHasColor, 1);
    stream->m_uiRead += read;

    if (bHasColor != 0)
    {
        unsigned int colorSize = (unsigned int)this->m_usVertices << 4;
        void* color = MemoryManager::Instance().Allocate(colorSize, 4, true);
        if (color != 0 && colorSize != 0)
            memset(color, 0, colorSize);
        this->ColorA = color;

        if (this->m_bSaveVertexData)
            NiColorA_LoadBinary_uint(&kStream, color, this->m_usVertices);
    }

    if (GetTextureSets() > 0)
    {
        unsigned int textureSize = (unsigned int)this->m_usVertices << 3;
        this->TextureA = MemoryManager::Instance().Allocate(textureSize, 4, true);

        if (this->m_bSaveVertexData)
        {
            stream = *(NiBinaryStream**)((uint8_t*)&kStream + 0x398);
            read = stream->Read(this->TextureA, ((uint64_t)((unsigned int)this->m_usVertices * 2)) << 2);
            stream->m_uiRead += read;
        }
    }

    stream = *(NiBinaryStream**)((uint8_t*)&kStream + 0x398);
    read = stream->Read((uint8_t*)this + 0x14, 2);
    stream->m_uiRead += read;
    NiStream_ReadLinkID(&kStream);
}
}   // namespace ns_NiGeometryData_LoadBinary

// @f4 0x141bae5f0  gamebryo/corelibs/nimain/NiGeometryData.cpp:694
uint64_t NiObject_LinkObject();
uint64_t NiStream_GetObjectFromLinkID(uint64_t);
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface_41 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

uint64_t NiGeometryData_LinkObject(uint64_t self, uint64_t kStream)
{
    NiObject_LinkObject();
    const uint64_t callResult241 = NiStream_GetObjectFromLinkID(kStream);
    const uint64_t value291 = *reinterpret_cast<const uint64_t*>(self + 0x60);
    if (value291 == callResult241) {
        return callResult241;
    } else {
        if (!(callResult241 == 0)) {
            _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(callResult241)->value);
        }
        *reinterpret_cast<uint64_t*>(self + 0x60) = callResult241;
        if (value291 == 0) {
            return callResult241;
        } else {
            const uint32_t atomicValue561 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value291)->value));
            if (atomicValue561 != 0) {
                return callResult241;
            } else {
                const uint64_t value621 = *reinterpret_cast<const uint64_t*>(value291);
                const uint64_t callResult651 = reinterpret_cast<DispatchInterface_41*>(value291)->Invoke();
                return callResult651;
            }
        }
    }
}

// @f4 0x141bae650  gamebryo/corelibs/nimain/NiGeometryData.cpp:701
namespace ns_NiGeometryData_RegisterStreamables {

struct NiAdditionalGeometryData {
    virtual void Slot0();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void Slot3();
    virtual void Slot4();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual void IsParticleSystem();
    virtual void IsLinesGeom();
    virtual void IsLight();
    virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject();
    virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint();
    virtual void IsbhkNPCollisionObject();
    virtual void CreateClone();
    virtual void LoadBinary();
    virtual void LinkObject();
    virtual bool RegisterStreamables(NiStream* stream);
};

struct NiGeometryData {
    char unknown[0x60];
    NiAdditionalGeometryData* attachment;

    bool RegisterStreamables(NiStream* stream);
};

bool NiObject_RegisterStreamables(NiGeometryData* geometry, NiStream* stream);

bool NiGeometryData::RegisterStreamables(NiStream* kStream)
{
    if (!NiObject_RegisterStreamables(this, kStream)) {
        return false;
    }
    if (attachment && !attachment->RegisterStreamables(kStream)) {
        return false;
    }
    return true;
}
}   // namespace ns_NiGeometryData_RegisterStreamables

// @f4 0x141bae6b0  gamebryo/corelibs/nimain/NiGeometryData.cpp:713
namespace ns_NiGeometryData_SaveBinary {
class NiColorA;
class NiGeometryData;
class NiObject;
class NiColorA {
public:
    static void SaveBinary(NiStream &, NiColorA *, unsigned int);
};
class NiGeometryData {
public:
    virtual void SaveBinary(NiStream & kStream);
};
class NiObject {
public:
    virtual void SaveBinary(NiStream &);
};

// src: PC_PDB_2019 0x141bae6b0
void NiGeometryData::SaveBinary(NiStream & kStream)
{
    uint8_t *self = (uint8_t *)this;
    uint8_t * a1 = (uint8_t *)&kStream;
    int64_t *v1;
    int64_t v2;
    int64_t v3;
    uint32_t v4;
    char bHasVertex;
    char bHasNormal;
    char bHasColor;
    uint16_t home_20;
    uint32_t  uiIgnoredGroupID;

    ((NiObject *)(self))->NiObject::SaveBinary(*(NiStream *)(a1));
    v1 = *(int64_t **)(a1 + 0x3a0);
    uiIgnoredGroupID = 0;
    v2 = (*(int64_t (**)(int64_t *, uint32_t *, uint64_t))(*v1 + 0x30))(v1,&uiIgnoredGroupID,4);
    v1[1] = v1[1] + v2;
    v1 = *(int64_t **)(a1 + 0x3a0);
    v2 = (*(int64_t (**)(int64_t *, uint8_t *, uint64_t))(*v1 + 0x30))(v1,self + 0x10,2);
    v1[1] = v1[1] + v2;
    v1 = *(int64_t **)(a1 + 0x3a0);
    v2 = (*(int64_t (**)(int64_t *, uint8_t *, uint64_t))(*v1 + 0x30))(v1,self + 0x68,1);
    v1[1] = v1[1] + v2;
    v1 = *(int64_t **)(a1 + 0x3a0);
    v2 = (*(int64_t (**)(int64_t *, uint8_t *, uint64_t))(*v1 + 0x30))(v1,self + 0x69,1);
    v1[1] = v1[1] + v2;
    v1 = *(int64_t **)(a1 + 0x3a0);
    bHasVertex = *(int64_t *)(self + 0x30) != 0;
    v2 = (*(int64_t (**)(int64_t *, char *, uint64_t))(*v1 + 0x30))(v1,&bHasVertex,1);
    v1[1] = v1[1] + v2;
    if ((bHasVertex != '\0') && (self[0x6a] != (uint8_t)0x0)) {
        v1 = *(int64_t **)(a1 + 0x3a0);
        v2 = (*(int64_t (**)(int64_t *, uint64_t, uint32_t))(*v1 + 0x30))(v1,*(uint64_t *)(self + 0x30), ((uint32_t)*(uint16_t *)(self + 0x10) + (uint32_t)*(uint16_t *)(self + 0x10) * 2) * 4);
        v1[1] = v1[1] + v2;
    }
    if (*(int64_t *)(self + 0x48) == 0) {
        *(uint16_t *)(self + 0x16) = *(uint16_t *)(self + 0x16) & 0xfffe;
    }
    v1 = *(int64_t **)(a1 + 0x3a0);
    v2 = (*(int64_t (**)(int64_t *, uint8_t *, uint64_t))(*v1 + 0x30))(v1,self + 0x16,2);
    v1[1] = v1[1] + v2;
    v4 = (uint32_t)*(uint16_t *)(self + 0x10);
    if ((*(uint16_t *)(self + 0x16) & 0xf000) != 0) {
        v4 = v4 * 3;
    }
    v1 = *(int64_t **)(a1 + 0x3a0);
    v2 = (*(int64_t (**)(int64_t *, uint8_t *, uint64_t))(*v1 + 0x30))(v1,self + 0x58,4);
    v1[1] = v1[1] + v2;
    v1 = *(int64_t **)(a1 + 0x3a0);
    bHasNormal = *(int64_t *)(self + 0x38) != 0;
    v2 = (*(int64_t (**)(int64_t *, char *, uint64_t))(*v1 + 0x30))(v1,&bHasNormal,1);
    v1[1] = v1[1] + v2;
    if ((bHasNormal != '\0') && (self[0x6a] != (uint8_t)0x0)) {
        v1 = *(int64_t **)(a1 + 0x3a0);
        v1[1] += (*(uint64_t (**)(int64_t *, uint64_t, uint64_t))(*v1 + 0x30))(v1, *(uint64_t *)(self + 0x38), (uint64_t)(uint32_t)(v4 * 12));
    }
    ((NiBound *)((uint8_t *)(self + 0x20)))->SaveBinary(*(NiStream *)(a1));
    v1 = *(int64_t **)(a1 + 0x3a0);
    bHasColor = *(int64_t *)(self + 0x40) != 0;
    v2 = (*(int64_t (**)(int64_t *, char *, uint64_t))(*v1 + 0x30))(v1,&bHasColor,1);
    v1[1] = v1[1] + v2;
    if ((bHasColor != '\0') && (self[0x6a] != (uint8_t)0x0)) {
        NiColorA::SaveBinary(*(NiStream *)(a1), (NiColorA *)(*(uint8_t **)(self + 0x40)), (uint32_t)*(uint16_t *)(self + 0x10));
    }
    v3 = (*(uint16_t *)(self + 0x16) & 1) * (uint32_t)*(uint16_t *)(self + 0x10);
    if (((v3 != 0) && (*(int64_t *)(self + 0x48) != 0)) && (self[0x6a] != (uint8_t)0x0)) {
        v1 = *(int64_t **)(a1 + 0x3a0);
        v1[1] += (*(uint64_t (**)(int64_t *, uint64_t, uint64_t))(*v1 + 0x30))(v1, *(uint64_t *)(self + 0x48), (uint64_t)(uint32_t)(v3 * 8));
    }
    v1 = *(int64_t **)(a1 + 0x3a0);
    home_20 = *(uint16_t *)(self + 0x14) & 0x7000;
    v2 = (*(int64_t (**)(int64_t *, uint16_t *, uint64_t))(*v1 + 0x30))(v1,&home_20,2);
    v1[1] = v1[1] + v2;
    (*(void (**)(uint8_t *, uint64_t))(*(int64_t *)a1 + 0x58))(a1,*(uint64_t *)(self + 0x60));
    return;
}
}   // namespace ns_NiGeometryData_SaveBinary

// @f4 0x141baec60  gamebryo/corelibs/nimain/NiGeometryData.cpp:103
namespace ns_NiGeometryData_dtor {
struct NiGeometryData;
struct NiAdditionalGeometryData;

struct NiGeometryData
{
    void* m0; // +0x0
    uint8_t pad8[0x28];
    NiPoint3* VertexA; // +0x30
    NiPoint3* NormalA; // +0x38
    NiColorA* ColorA; // +0x40
    NiPoint2* TextureA; // +0x48
    uint8_t pad50[0x10];
    NiAdditionalGeometryData* m_spAdditionalGeomData; // +0x60
};

struct NiAdditionalGeometryData
{
    virtual void vf0();
    virtual void* DeleteThis();
    int m_uiRefCount; // +0x8
};


extern int MemoryManager_Instance_uiinitFence;
extern int NiRefObject_ms_uiObjects;
extern unsigned char NiRefObject_vftable[];
extern unsigned char NiGeometryData_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_Deallocate(void*, void*, unsigned char);
void* MemoryManager_UpdateInitState(void*, void*);

void* NiGeometryData_dtor(NiGeometryData* apArg1)
{
    apArg1->m0 = NiGeometryData_vftable;
    if (apArg1->m_spAdditionalGeomData != 0)
    {
        NiAdditionalGeometryData* value = apArg1->m_spAdditionalGeomData;
        apArg1->m_spAdditionalGeomData = 0;
        long count0 = _InterlockedDecrement((long*)&value->m_uiRefCount);
        if (count0 == 0)
        {
            value->DeleteThis();
        }
    }
    void* value5 = apArg1->VertexA;
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        void* value3 = apArg1->VertexA;
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        value5 = value3;
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, value5, 1);
    apArg1->VertexA = 0;
    void* value9 = (&apArg1->NormalA)[0];
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        void* value7 = (&apArg1->NormalA)[0];
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        value9 = value7;
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, value9, 1);
    (&apArg1->NormalA)[0] = 0;
    void* value13 = apArg1->ColorA;
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        void* value11 = apArg1->ColorA;
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        value13 = value11;
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, value13, 1);
    apArg1->ColorA = 0;
    void* value17 = (&apArg1->TextureA)[0];
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        void* value15 = (&apArg1->TextureA)[0];
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        value17 = value15;
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, value17, 1);
    (&apArg1->TextureA)[0] = 0;
    if (apArg1->m_spAdditionalGeomData != 0)
    {
        NiAdditionalGeometryData* value19 = apArg1->m_spAdditionalGeomData;
        if (_InterlockedDecrement((long*)&apArg1->m_spAdditionalGeomData->m_uiRefCount) == 0)
        {
            value19->DeleteThis();
        }
    }
    apArg1->m0 = NiRefObject_vftable;
    _InterlockedDecrement((long*)&NiRefObject_ms_uiObjects);
    return NiRefObject_vftable;
}
}   // namespace ns_NiGeometryData_dtor

// @f4 0x141baedc0  gamebryo/corelibs/nimain/NiGeometryData.cpp:144
namespace ns_NiGeometryData_CreateVertices {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void* MemoryManager_Allocate(void* self, uint64_t size, uint32_t align, bool flag);
extern "C" void* memset_2(void* dst, int val, uint64_t size);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;

class NiPoint3;
struct NiGeometryData {
    uint8_t unk00[0x10];
    uint16_t m_usVertices;
    uint8_t unk12[0x1e];
    void* VertexA;
};

extern "C" void NiGeometryData_CreateVertices(NiGeometryData* self, bool bInitialize)
{
    if (self->VertexA == nullptr) {
        uint32_t size = static_cast<uint32_t>(self->m_usVertices) * 12;
        if (MemoryManager_Instance_uiinitFence != 2U) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        self->VertexA = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0x10, true);
    }
    if (bInitialize != 0) {
        uint64_t size = static_cast<uint64_t>(self->m_usVertices) * 12;
        memset_2(self->VertexA, 0, size);
    }
}
}   // namespace ns_NiGeometryData_CreateVertices

// @f4 0x141baee60  gamebryo/corelibs/nimain/NiGeometryData.cpp:161
namespace ns_NiGeometryData_CreateNormals {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void* MemoryManager_Allocate(void* self, uint64_t size, uint32_t a, bool b);
extern "C" void* memset_2(void* dst, int value, uint64_t size);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;

class NiPoint3;
struct NiGeometryData {
    uint8_t unk00[0x10];
    uint16_t m_usVertices;
    uint8_t unk12[4];
    uint16_t m_usDataFlags;
    uint8_t unk18[0x20];
    void* NormalA;
};

extern "C" void NiGeometryData_CreateNormals(NiGeometryData* self, bool bInitialize)
{
    uint32_t stride = 1;
    if ((self->m_usDataFlags & 0xf000U) != 0) {
        stride = 3;
    }
    if (self->NormalA == nullptr) {
        uint32_t count = self->m_usVertices;
        uint32_t size = count * stride;
        size = size * 3;
        size = size << 2;
        if (MemoryManager_Instance_uiinitFence != 2U) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        self->NormalA = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 4, true);
    }
    if (bInitialize != 0) {
        uint64_t count = self->m_usVertices;
        uint64_t size = count * stride;
        size = size * 3;
        size = size << 2;
        memset_2(self->NormalA, 0, size);
    }
}
}   // namespace ns_NiGeometryData_CreateNormals

// @f4 0x141baef20  gamebryo/corelibs/nimain/NiGeometryData.cpp:180
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace ns_NiGeometryData_StoreNormalBinormalTangent {
#define NIPOINT3COPY_SPECIAL_MEMBERS

// src: PC_PDB_2019 layout (NiGeometryData, size 0x70); Gamebryo 2.6 source NiGeometryData.h
class NiGeometryData
{
public:
    enum DataFlags
    {
        NBT_METHOD_NONE = 0x0000,
        NBT_METHOD_MASK = 0xF000
    };

    template <class T>
    class TPtrAllocation
    {
    public:
        operator bool() const { return m_pData != 0; }
        T& operator[](int iIndex) const { return m_pData[iIndex]; }

        T* m_pData;
    };

    DataFlags GetNormalBinormalTangentMethod() const
    {
        return static_cast<DataFlags>(m_usDataFlags & NBT_METHOD_MASK);
    }

    void SetNormalBinormalTangentMethod(DataFlags eNBTMethod)
    {
        m_usDataFlags = static_cast<unsigned short>((m_usDataFlags & ~NBT_METHOD_MASK) | eNBTMethod);
    }

    void StoreNormalBinormalTangent(DataFlags eNBTMethod);

    void* m_vtable;                     // 0x0
    char m_pad08[8];                    // 0x8
    unsigned short m_usVertices;        // 0x10
    unsigned short m_usID;              // 0x12
    unsigned short m_usDirtyFlags;      // 0x14
    unsigned short m_usDataFlags;       // 0x16
    char m_pad18[0x20];                 // 0x18
    TPtrAllocation<NiPoint3> NormalA;   // 0x38
};

// src: PC_PDB_2019 0x141baef20; Gamebryo 2.6 source NiGeometryData.cpp:122 (StoreNormalBinormalTangent)
void NiGeometryData::StoreNormalBinormalTangent(DataFlags eNBTMethod)
{
    if (GetNormalBinormalTangentMethod() == eNBTMethod)
        return;

    SetNormalBinormalTangentMethod(eNBTMethod);

    if (!NormalA)
        return;

    unsigned int uiFactor = 1;
    if (eNBTMethod != NBT_METHOD_NONE)
        uiFactor = 3;

    unsigned int uiSize = m_usVertices * uiFactor * sizeof(NiPoint3);
    TPtrAllocation<NiPoint3> pkNormal;
    pkNormal.m_pData = static_cast<NiPoint3*>(MemoryManager::Instance().Allocate(uiSize, 4, true));
    TPtrAllocation<NiPoint3> pkSource = NormalA;
    for (unsigned int uiIndex = 0; uiIndex < m_usVertices; uiIndex++)
        pkNormal[uiIndex] = pkSource[uiIndex];

    if (eNBTMethod != NBT_METHOD_NONE)
        memset(&pkNormal[m_usVertices], 0, sizeof(NiPoint3) * m_usVertices * 2);

    NiPoint3* pkOld = NormalA.m_pData;
    MemoryManager::Instance().Deallocate(pkOld, true);
    NormalA = pkNormal;
}
}   // namespace ns_NiGeometryData_StoreNormalBinormalTangent
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")

// @f4 0x141baf060  gamebryo/corelibs/nimain/NiGeometryData.cpp:934
namespace ns_NiGeometryData_ClearNormals {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;

class NiPoint3;
struct NiGeometryData {
    uint8_t unk00[0x38];
    NiPoint3* NormalA;
};

extern "C" void NiGeometryData_ClearNormals(NiGeometryData* self)
{
    void* p = self->NormalA;
    if (MemoryManager_Instance_uiinitFence != 2U) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, true);
    self->NormalA = nullptr;
}
}   // namespace ns_NiGeometryData_ClearNormals

// @f4 0x141baf0c0  gamebryo/corelibs/nimain/NiGeometryData.cpp:940
namespace ns_NiGeometryData_ClearColors {
struct NiGeometryData;

struct NiGeometryData
{
	char pad00[0x40];
	unsigned __int64 ColorA;
    void ClearColors();
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void*, void*);

void NiGeometryData::ClearColors()
{
	unsigned __int64 u402 = ColorA;
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	MemoryManager_Instance_cbuffer.Deallocate((void*)u402, true);
	ColorA = 0;
}
}   // namespace ns_NiGeometryData_ClearColors

// @f4 0x141baf120  gamebryo/corelibs/nimain/NiGeometryData.cpp:210
namespace ns_NiGeometryData_CreateColors {

extern "C" const NiColorA NiColorA_BLACK;

class NiGeometryData {
public:
    template <class T> struct TPtrAllocation {
        T* ptr;
    };
    char niObjectStorage[16];
    unsigned short m_usVertices, m_usID, m_usDirtyFlags, m_usDataFlags;
    char boundAndArrays[40];
    TPtrAllocation<NiColorA> ColorA;

    void CreateColors(bool bInitialize);
};

// src: PC_PDB_2019 0x141baf120
void NiGeometryData::CreateColors(bool bInitialize)
{
    if (!ColorA.ptr) {
        const unsigned int bytes = m_usVertices * sizeof(NiColorA);
        NiColorA* colors = static_cast<NiColorA*>(
            MemoryManager::Instance().Allocate(bytes, __alignof(NiColorA), true));
        if (colors && bytes)
            memset(colors, 0, bytes);
        ColorA.ptr = colors;
    }
    if (bInitialize) {
        const TPtrAllocation<NiColorA> allocation = ColorA;
        for (unsigned short i = 0; i < m_usVertices; ++i) {
            allocation.ptr[i] = NiColorA_BLACK;
        }
    }
}
}   // namespace ns_NiGeometryData_CreateColors

// @f4 0x141baf220  gamebryo/corelibs/nimain/NiGeometryData.cpp:225
namespace ns_NiGeometryData_CreateTextures {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

inline MemoryManager& GetMemoryManager() {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

struct NiGeometryData {
    uint64_t unk00;
    uint64_t unk08;
    uint16_t m_usVertices;
    uint16_t m_usID;
    uint16_t m_usDirtyFlags;
    uint16_t m_usDataFlags;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t VertexA;
    uint64_t NormalA;
    uint64_t ColorA;
    void** TextureA;
    void CreateTextures(bool clear);
};

// Allocates the slot table on first use (marking it owned) and optionally clears it.
void NiGeometryData::CreateTextures(bool bInitialize) {
    if (!TextureA) {
        uint32_t size = m_usVertices * 8;
        TextureA = static_cast<void**>(GetMemoryManager().Allocate(size, 4, true));
        m_usDataFlags |= 1;
    }
    if (bInitialize) {
        memset(TextureA, 0, m_usVertices * sizeof(void*));
    }
}
}   // namespace ns_NiGeometryData_CreateTextures

// @f4 0x141baf2c0  gamebryo/corelibs/nimain/NiGeometryData.cpp:244
namespace ns_NiGeometryData_AppendTextureSet {
struct NiPoint2 {
    float x;
    float y;
};

struct NiGeometryData {
    uint8_t pad00[0x10];
    uint16_t m_usVertices;
    uint16_t m_usID;
    uint16_t m_usDirtyFlags;
    uint16_t m_usDataFlags;
    uint8_t pad18[0x30];
    NiPoint2* TextureA;
    uint8_t pad50[0x20];

    void AppendTextureSet(NiPoint2* pkSet);
};

extern "C" {
    extern int MemoryManager_Instance_uiinitFence;
    extern void* MemoryManager_Instance_cbuffer;
    extern void MemoryManager_UpdateInitState(void* initState, int* state);
    extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool clear);
}

extern "C" __declspec(dllimport) int __stdcall memcpy_s(void* dest, uint64_t destSize, const void* src, uint64_t count);

// src: PC_PDB_2019 0x141baf2c0
void NiGeometryData::AppendTextureSet(NiPoint2* pkSet)
{
    if (TextureA == nullptr) {
        uint32_t byteCount = (uint32_t)m_usVertices << 3;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        NiPoint2* textureSet = (NiPoint2*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, byteCount, 4, true);
        uint64_t copySize = (uint64_t)m_usVertices << 3;
        m_usDataFlags |= 1;
        TextureA = textureSet;
        memcpy_s(textureSet, copySize, pkSet, copySize);
    }
}
}   // namespace ns_NiGeometryData_AppendTextureSet

// @f4 0x141baf350  gamebryo/corelibs/nimain/NiGeometryData.cpp:267
namespace ns_NiGeometryData_Replace {


extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned int MemoryManager_Instance_uiinitFence;


inline void NiFree(void* allocation)
{
    MemoryManager::Instance().Deallocate(allocation, true);
}

class NiObject {
public:
    virtual void Slot00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void Slot03();
    virtual void Slot04();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual void IsParticleSystem();
    virtual void IsLinesGeom();
    virtual void IsLight();
    virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject();
    virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint();
    virtual void IsbhkNPCollisionObject();
    virtual void CreateClone();
    virtual void LoadBinary();
    virtual void LinkObject();
    virtual void RegisterStreamables();
    virtual void SaveBinary();
    virtual void IsEqual();
    virtual void ProcessClone();
    virtual void PostLinkObject();
    virtual void StreamCanSkip();
    virtual void GetStreamableRTTI();
    virtual void GetBlockAllocationSize();
    virtual void GetGroup();
    virtual void SetGroup();
    virtual void IsNiControllerManager();
    virtual void Slot40();

private:
    unsigned int refCount;
};

class NiGeometryData : public NiObject {
public:
    enum DataFlags { TextureSetMask = 1, PreservedDataFlags = 0xffe };

    template <class T>
    class TPtrAllocation {
    public:
        T* data;
    };

    virtual unsigned short GetVertexCount() const;

    void Replace(unsigned short count, TPtrAllocation<NiPoint3> vertices,
        TPtrAllocation<NiPoint3> normals, TPtrAllocation<NiColorA> colors,
        TPtrAllocation<NiPoint2> texCoords, unsigned short textureSets, DataFlags flags);

private:
    template <class T>
    static void DeallocateArray(TPtrAllocation<T>& allocation)
    {
        NiFree(allocation.data);
        allocation.data = 0;
    }

    unsigned short vertexCount;
    unsigned short streamState[2];
    unsigned short dataFlags;
    unsigned char geometryState[8];
    NiBound bound;
    TPtrAllocation<NiPoint3> vertexAllocation;
    TPtrAllocation<NiPoint3> normalAllocation;
    TPtrAllocation<NiColorA> colorAllocation;
    TPtrAllocation<NiPoint2> textureAllocation;
};

// src: PC_PDB_2019 0x141baf350
void NiGeometryData::Replace(unsigned short usVertices, TPtrAllocation<NiPoint3> pkVertex,
    TPtrAllocation<NiPoint3> pkNormal, TPtrAllocation<NiColorA> pkColor,
    TPtrAllocation<NiPoint2> pkTexture, unsigned short usNumTextureSets, DataFlags eNBTMethod)
{
    if (pkVertex.data != vertexAllocation.data) {
        DeallocateArray(vertexAllocation);
        vertexAllocation = pkVertex;
    }
    if (pkNormal.data != normalAllocation.data) {
        DeallocateArray(normalAllocation);
        normalAllocation = pkNormal;
    }
    if (pkColor.data != colorAllocation.data) {
        DeallocateArray(colorAllocation);
        colorAllocation = pkColor;
    }
    if (pkTexture.data != textureAllocation.data) {
        DeallocateArray(textureAllocation);
        textureAllocation = pkTexture;
    }

    vertexCount = usVertices;
    dataFlags &= PreservedDataFlags;
    dataFlags |= static_cast<unsigned short>((usNumTextureSets & TextureSetMask) | eNBTMethod);

    const unsigned short boundCount = GetVertexCount();
    if (boundCount != 0 && vertexAllocation.data)
        bound.ComputeFromData(boundCount, vertexAllocation.data);
}
}   // namespace ns_NiGeometryData_Replace

// @f4 0x141baf4f0  gamebryo/corelibs/nimain/NiGeometryData.cpp:116
namespace ns_NiGeometryData_SetConsistency {

struct NiGeometryData {
    char unk00[0x14];
    unsigned short m_usDirtyFlags;      // 14
    char unk16[0x4a];
    NiAdditionalGeometryData* m_spAdditionalGeomData;  // 60
    void SetConsistency(unsigned short bits);
};

// src: reasoned; replaces bits 12-14 of the flags unless the linked record is locked. Name unknown.
void NiGeometryData::SetConsistency(unsigned short eConsistency)
{
    NiAdditionalGeometryData* record = m_spAdditionalGeomData;
    if (!record || !record->bIsBSPackedAGD) {
        m_usDirtyFlags &= 0x8fff;
        m_usDirtyFlags |= eConsistency;
    }
}
}   // namespace ns_NiGeometryData_SetConsistency

// @f4 0x141baf520  gamebryo/corelibs/nimain/NiGeometryData.cpp:129
// Shared state; a non-zero byte at 0x17 locks the dirty flags.
struct SharedState
{
    uint8_t unknown00[0x17];
    bool locked;  // 0x17
};

struct DirtyTracked
{
    uint8_t unknown00[0x14];
    uint16_t dirtyFlags;  // 0x14
    uint8_t unknown16[0x4a];
    SharedState* shared;  // 0x60

    void NiGeometryData_MarkAsChanged(uint16_t flags);
};

// Marks the given flags (low twelve bits) dirty unless the shared state is locked.
void DirtyTracked::NiGeometryData_MarkAsChanged(uint16_t flags)
{
    if (!shared || !shared->locked)
        dirtyFlags |= flags & 0xFFF;
}

// @f4 0x141baf550  gamebryo/corelibs/nimain/NiGeometryData.cpp:336
namespace ns_NiGeometryData_SetAdditionalGeometryData {
// A reference-counted object that frees itself.  src: reasoned name
struct NiAdditionalGeometryData {
    virtual void Unknown00();
    virtual void DeleteThis() = 0;  // vtable +0x8
    volatile long refCount;
};

// An object holding a counted pointer at +0x60.  src: reasoned name
struct NiGeometryData {
    char unknown000[0x60];
    NiAdditionalGeometryData* m_spAdditionalGeomData;

    void NiGeometryData_SetAdditionalGeometryData(NiAdditionalGeometryData* other);
};

// Takes a reference to the new object and releases the old one.
void NiGeometryData::NiGeometryData_SetAdditionalGeometryData(NiAdditionalGeometryData* pkAddData)
{
    NiAdditionalGeometryData* old = m_spAdditionalGeomData;
    if (old != pkAddData) {
        if (pkAddData)
            _InterlockedIncrement(&pkAddData->refCount);
        m_spAdditionalGeomData = pkAddData;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            old->DeleteThis();
    }
}
}   // namespace ns_NiGeometryData_SetAdditionalGeometryData

// @f4 0x141baf590  gamebryo/corelibs/nimain/NiGeometryData.cpp:306
namespace ns_NiGeometryData_SetData {



// src: PDB 1.10.155
template <typename T>
struct TPtrAllocation {
    T *Ptr;
};

// src: PDB 1.10.155
struct NiAdditionalGeometryData;


// src: PDB 1.10.155
class NiGeometryData : public NiObject {
public:
    unsigned short m_usVertices;            // 0x10
    unsigned short m_usID;                  // 0x12
    unsigned short m_usDirtyFlags;          // 0x14
    unsigned short m_usDataFlags;           // 0x16
    char _pad18[0x8];                       // 0x18
    NiBound m_kBound;                       // 0x20
    TPtrAllocation<NiPoint3> VertexA;      // 0x30
    TPtrAllocation<NiPoint3> NormalA;       // 0x38
    TPtrAllocation<NiColorA> ColorA;        // 0x40
    TPtrAllocation<NiPoint2> TextureA;      // 0x48
    char _pad50[0x18];                      // 0x50 - BSReadWriteLock etc., not used here

    typedef unsigned short DataFlags;
public:
    void SetData(unsigned short usVertices, TPtrAllocation<NiPoint3> pkVertex, TPtrAllocation<NiPoint3> pkNormal, TPtrAllocation<NiColorA> pkColor, TPtrAllocation<NiPoint2> pkTexture, unsigned short usNumTextureSets, NiGeometryData::DataFlags eNBTMethod);
};

void NiBound_ComputeFromData(NiBound *bound, unsigned short count, NiPoint3 *vertices);

// src: PDB 1.10.155 NiGeometryData::SetData
void NiGeometryData::SetData(

    unsigned short usVertices,
    TPtrAllocation<NiPoint3> pkVertex,
    TPtrAllocation<NiPoint3> pkNormal,
    TPtrAllocation<NiColorA> pkColor,
    TPtrAllocation<NiPoint2> pkTexture,
    unsigned short usNumTextureSets,
    NiGeometryData::DataFlags eNBTMethod)
{
    unsigned short v9;
    NiPoint3 *Ptr;

    m_usVertices = usVertices;
    ColorA = pkColor;
    VertexA = pkVertex;
    TextureA = pkTexture;
    NormalA = pkNormal;
    m_usDataFlags &= 0xFFEu;
    m_usDataFlags |= (unsigned short)eNBTMethod | (usNumTextureSets & 1);
    v9 = ((unsigned short (__fastcall *)(NiGeometryData *))(*(void ***)this)[0x148 / 8])(this);
    if (v9 != 0) {
        Ptr = VertexA.Ptr;
        if (Ptr != 0) {
            NiBound_ComputeFromData(&m_kBound, v9, Ptr);
        }
    }
}
}   // namespace ns_NiGeometryData_SetData

// @f4 0x141baf650  gamebryo/corelibs/nimain/NiGeometryData.cpp:345
namespace ns_NiGeometryData_IndexSort {
extern "C" void* NiMalloc_uint64(uint64_t size);
extern "C" void NiGeometryData_IndexQSort(void* self, void* a, uint32_t b, uint32_t c, uint64_t d, uint64_t e, uint64_t f, uint64_t g);

struct NiGeometryData {
    uint8_t unk00[0x10];
    uint16_t m_usVertices;
    uint8_t unk12[0x1e];
    uint64_t VertexA;
    uint64_t NormalA;
    uint64_t ColorA;
    uint64_t TextureA;
};

extern "C" void NiGeometryData_IndexSort(NiGeometryData* self, void** pusIndex0, void** pusIndex1, uint8_t mask)
{
    uint32_t count = self->m_usVertices;
    uint64_t size = static_cast<uint64_t>(count) * 2;
    void* p1 = NiMalloc_uint64(size);
    *pusIndex0 = p1;
    void* p2 = NiMalloc_uint64(size);
    *pusIndex1 = p2;

    uint16_t i = 0;
    if (static_cast<int32_t>(count) > 0) {
        do {
            uint16_t* arr = static_cast<uint16_t*>(*pusIndex0);
            arr[i] = i;
            ++i;
        } while (static_cast<int32_t>(i) < static_cast<int32_t>(count));
    }

    uint64_t a = 0;
    uint64_t b = 0;
    uint64_t c = 0;
    uint64_t d = 0;
    if (mask & 1) {
        a = self->VertexA;
    }
    if (mask & 2) {
        b = self->NormalA;
    }
    if (mask & 4) {
        c = self->ColorA;
    }
    if (mask & 8) {
        d = self->TextureA;
    }

    NiGeometryData_IndexQSort(self, *pusIndex0, 0, count - 1, a, b, c, d);

    uint16_t j = 0;
    if (static_cast<int32_t>(count) > 0) {
        do {
            uint16_t* arr1 = static_cast<uint16_t*>(*pusIndex0);
            uint16_t v = arr1[j];
            uint16_t* arr2 = static_cast<uint16_t*>(*pusIndex1);
            arr2[v] = j;
            ++j;
        } while (static_cast<int32_t>(j) < static_cast<int32_t>(count));
    }
}
}   // namespace ns_NiGeometryData_IndexSort

// @f4 0x141baf750  gamebryo/corelibs/nimain/NiGeometryData.cpp:492
namespace ns_NiGeometryData_VertexCompare {
class NiGeometryData;

// src: PC_PDB_2019 0x141baf750
int NiGeometryData_VertexCompare(const NiGeometryData* self, uint16_t v0, uint16_t v1,
                  const NiPoint3* apVertices, const NiPoint3* apNormals,
                  const NiColorA* apColors, const NiPoint2* apTextures)
{
    if (apVertices) {
        const float* p1 = &apVertices[v1].x;
        const float* p0 = &apVertices[v0].x;
        for (uint32_t i = 0; i < 3; ++i, ++p0, ++p1) {
            float aa = *p0;
            float bb = *p1;
            if (!(aa >= bb)) return -1;
            if (aa > bb) return 1;
        }
    }
    if (apNormals) {
        const float* p1 = &apNormals[v1].x;
        const float* p0 = &apNormals[v0].x;
        for (uint32_t i = 0; i < 3; ++i, ++p0, ++p1) {
            float aa = *p0;
            float bb = *p1;
            if (!(aa >= bb)) return -1;
            if (aa > bb) return 1;
        }
    }
    if (apColors) {
        const float* p1 = &apColors[v1].r;
        const float* p0 = &apColors[v0].r;
        for (uint32_t i = 0; i < 4; ++i, ++p0, ++p1) {
            float aa = *p0;
            float bb = *p1;
            if (!(aa >= bb)) return -1;
            if (aa > bb) return 1;
        }
    }
    if (apTextures) {
        const float* p1 = &apTextures[v1].x;
        const float* p0 = &apTextures[v0].x;
        for (uint32_t i = 0; i < 2; ++i, ++p0, ++p1) {
            float aa = *p0;
            float bb = *p1;
            if (!(aa >= bb)) return -1;
            if (aa > bb) return 1;
        }
    }
    return 0;
}
}   // namespace ns_NiGeometryData_VertexCompare

// @f4 0x141baf8c0  gamebryo/corelibs/nimain/NiGeometryData.cpp:1021
namespace ns_NiGeometryData_AllocateVertices_bool {
// src: PDB 1.10.155
struct NiGeometryData
{
  template <class T>
  struct TPtrAllocation
  {
    T* Ptr;
  };

  static TPtrAllocation<NiPoint3>* AllocateVertices(TPtrAllocation<NiPoint3>* result, unsigned int auiCount, unsigned int auiAlign, bool __formal);
};

extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(unsigned char* cbuffer, unsigned* uiinitFence);
void* MemoryManager_Allocate(unsigned char* cbuffer, unsigned __int64 uiBytes, unsigned int uiAlign, bool abClear);

// src: PDB 1.10.155
NiGeometryData::TPtrAllocation<NiPoint3>* NiGeometryData::AllocateVertices(
        TPtrAllocation<NiPoint3>* result,
        unsigned int auiCount,
        unsigned int auiAlign,
        bool __formal)
{
  unsigned int uiBytes = sizeof(NiPoint3) * auiCount;

  if (MemoryManager_Instance_uiinitFence != 2)
    MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

  result->Ptr = (NiPoint3*)MemoryManager_Allocate(MemoryManager_Instance_cbuffer, uiBytes, auiAlign, true);
  return result;
}
}   // namespace ns_NiGeometryData_AllocateVertices_bool

// @f4 0x141baf930  gamebryo/corelibs/nimain/NiGeometryData.cpp:1028
namespace ns_NiGeometryData_AllocateNormals_bool {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void* MemoryManager_Allocate(void* self, uint64_t size, uint32_t align, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;

struct Cls {
    void* data;
};

extern "C" Cls* NiGeometryData_AllocateNormals_bool(Cls* self, uint32_t auiCount, uint32_t auiAlign)
{
    uint32_t size = auiCount * 3 * 4;
    if (MemoryManager_Instance_uiinitFence != 2U) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    self->data = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, auiAlign, true);
    return self;
}
}   // namespace ns_NiGeometryData_AllocateNormals_bool

// @f4 0x141baf9a0  gamebryo/corelibs/nimain/NiGeometryData.cpp:1035
namespace ns_NiGeometryData_AllocateColors_bool {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void* MemoryManager_Allocate(void* self, uint64_t size, uint32_t a, bool b);
extern "C" void* memset_2(void* dst, int val, uint64_t size);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;

struct Cls {
    void* data;
};

extern "C" Cls* NiGeometryData_AllocateColors_bool(Cls* self, uint32_t auiCount, uint32_t auiAlign)
{
    uint32_t size = auiCount << 4;
    if (MemoryManager_Instance_uiinitFence != 2U) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* mem = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, auiAlign, true);
    void* result = mem;
    if (mem != nullptr && size != 0) {
        memset_2(mem, 0, size);
        self->data = result;
    } else {
        self->data = result;
    }
    return self;
}
}   // namespace ns_NiGeometryData_AllocateColors_bool

// @f4 0x141bafa30  gamebryo/corelibs/nimain/NiGeometryData.cpp:1043
namespace ns_NiGeometryData_AllocateTextures_bool {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void* MemoryManager_Allocate(void* self, uint64_t size, uint32_t align, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" char MemoryManager_Instance_cbuffer;

struct Cls {
    void* data;
};

extern "C" Cls* NiGeometryData_AllocateTextures_bool(Cls* self, uint32_t auiCount, uint32_t auiAlign)
{
    uint32_t size = auiCount * 8;
    if (MemoryManager_Instance_uiinitFence != 2U) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    self->data = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, auiAlign, true);
    return self;
}
}   // namespace ns_NiGeometryData_AllocateTextures_bool

// @f4 0x141bafaa0  gamebryo/corelibs/nimain/NiGeometryData.cpp:1050
namespace ns_NiGeometryData_DeallocateVertices {
struct Cache;
extern int MemoryManager_Instance_uiinitFence;
extern Cache MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(Cache* cache, int* state);
void MemoryManager_Deallocate(Cache* cache, void* entry, bool flag);
struct Obj { void* p0; };
// Returns the held pointer to the cache and clears the slot.
void NiGeometryData_DeallocateVertices(Obj* arData)
{
    void* p0 = arData->p0;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p0, true);
    arData->p0 = 0;
}
}   // namespace ns_NiGeometryData_DeallocateVertices

// @f4 0x141bafb00  gamebryo/corelibs/nimain/NiGeometryData.cpp:1057
namespace ns_NiGeometryData_DeallocateNormals {
struct Cache;
extern int MemoryManager_Instance_uiinitFence;
extern Cache MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(Cache* cache, int* state);
void MemoryManager_Deallocate(Cache* cache, void* entry, bool flag);
struct Obj { void* p0; };
// Returns the held pointer to the cache and clears the slot.
void NiGeometryData_DeallocateNormals(Obj* arData)
{
    void* p0 = arData->p0;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p0, true);
    arData->p0 = 0;
}
}   // namespace ns_NiGeometryData_DeallocateNormals

// @f4 0x141bafb60  gamebryo/corelibs/nimain/NiGeometryData.cpp:1064
namespace ns_NiGeometryData_DeallocateColors {
struct Cache;
extern int MemoryManager_Instance_uiinitFence;
extern Cache MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(Cache* cache, int* state);
void MemoryManager_Deallocate(Cache* cache, void* entry, bool flag);
struct Obj { void* p0; };
// Returns the held pointer to the cache and clears the slot.
void NiGeometryData_DeallocateColors(Obj* arData)
{
    void* p0 = arData->p0;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p0, true);
    arData->p0 = 0;
}
}   // namespace ns_NiGeometryData_DeallocateColors

// @f4 0x141bafbc0  gamebryo/corelibs/nimain/NiGeometryData.cpp:1071
namespace ns_NiGeometryData_DeallocateTextures {
struct Cache;
extern int MemoryManager_Instance_uiinitFence;
extern Cache MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(Cache* cache, int* state);
void MemoryManager_Deallocate(Cache* cache, void* entry, bool flag);
struct Obj { void* p0; };
// Returns the held pointer to the cache and clears the slot.
void NiGeometryData_DeallocateTextures(Obj* arData)
{
    void* p0 = arData->p0;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p0, true);
    arData->p0 = 0;
}
}   // namespace ns_NiGeometryData_DeallocateTextures

// @f4 0x141bafde0  gamebryo/corelibs/nimain/NiGeometryData.cpp:386
namespace ns_NiGeometryData_IndexQSort {
class NiGeometryData;
int NiGeometryData_VertexCompare(void* owner, uint16_t first, uint16_t second, const float* positions, const float* normals, const float* tangents, const float* coords);
int NiGeometryData_ChoosePivot(void* owner, uint16_t* items, int left, int right, const float* positions, const float* normals, const float* tangents, const float* coords);

// Sorts the 16-bit indices in items[left..right] with a quicksort whose ordering compares float
// attribute arrays (positions, normals, tangents, texture coordinates).
void NiGeometryData_IndexQSort(void* owner, uint16_t* pusIndex, int l, int r, const float* apVertices, const float* apNormals, const float* apColors, const float* apTextures)
{
    if (r > l) {
        int low = l - 1;
        int high = r + 1;
        int pivot = NiGeometryData_ChoosePivot(owner, pusIndex, l, r, apVertices, apNormals, apColors, apTextures);
        for (;;) {
            do {
                --high;
            } while (NiGeometryData_VertexCompare(owner, pivot, pusIndex[high], apVertices, apNormals, apColors, apTextures) < 0);
            do {
                ++low;
            } while (NiGeometryData_VertexCompare(owner, pusIndex[low], pivot, apVertices, apNormals, apColors, apTextures) < 0);
            if (low >= high) {
                break;
            }
            uint16_t temp = pusIndex[low];
            pusIndex[low] = pusIndex[high];
            pusIndex[high] = temp;
        }
        if (high == r) {
            NiGeometryData_IndexQSort(owner, pusIndex, l, high - 1, apVertices, apNormals, apColors, apTextures);
        }
        NiGeometryData_IndexQSort(owner, pusIndex, l, high, apVertices, apNormals, apColors, apTextures);
        NiGeometryData_IndexQSort(owner, pusIndex, high + 1, r, apVertices, apNormals, apColors, apTextures);
    }
}
}   // namespace ns_NiGeometryData_IndexQSort

// @f4 0x141bb0040  gamebryo/corelibs/nimain/NiGeometryData.cpp:435
namespace ns_NiGeometryData_ChoosePivot {
class NiColorA;
class NiPoint2;

// src: PC_PDB_2019 0x141bb0040
class NiGeometryData
{
public:
    // src: PC_PDB_2019 0x141baf750
    int VertexCompare(unsigned short first, unsigned short second, const NiPoint3* apVertices,
        const NiPoint3* apNormals, const NiColorA* apColors, const NiPoint2* apTextures) const;

protected:
    int ChoosePivot(unsigned short* pusIndex, int l, int r, const NiPoint3* apVertices,
        const NiPoint3* apNormals, const NiColorA* apColors, const NiPoint2* apTextures) const;
};

// src: PC_PDB_2019 0x141bb0040
int NiGeometryData::ChoosePivot(unsigned short* pusIndex, int l, int r, const NiPoint3* apVertices,
    const NiPoint3* apNormals, const NiColorA* apColors, const NiPoint2* apTextures) const
{
    const size_t middlePosition = (l + r) >> 1;
    const unsigned short middle = pusIndex[middlePosition];
    const unsigned short left = pusIndex[l];

    if (VertexCompare(left, middle, apVertices, apNormals, apColors, apTextures) < 0)
    {
        const unsigned short right = pusIndex[r];
        if (VertexCompare(middle, right, apVertices, apNormals, apColors, apTextures) < 0)
            return middle;
        if (VertexCompare(left, right, apVertices, apNormals, apColors, apTextures) < 0)
            return right;
        return left;
    }

    const unsigned short right = pusIndex[r];
    if (VertexCompare(left, right, apVertices, apNormals, apColors, apTextures) < 0)
        return left;
    if (VertexCompare(middle, right, apVertices, apNormals, apColors, apTextures) < 0)
        return right;
    return middle;
}
}   // namespace ns_NiGeometryData_ChoosePivot

// @f4 0x141bb02e0  gamebryo/corelibs/nimain/nismartpointer.h:155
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
RefCell42a* NiPointer_NiAdditionalGeometryData_operator_assign(RefCell42a* self, RefCounted42a* next)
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

// @f4 0x141bb0430  gamebryo/corelibs/nimain/nismartpointer.h:125
__int64 NiPointer_operator_cast_NiAdditionalGeometryData(const __int64* value)
{
    return *value;
}

// @f4 0x141bb0440  gamebryo/corelibs/nimain/NiGeometryData.h:183
__int64 NiGeometryData_TConstPtrAccessor_NiColorA_operator_cast_NiColorA(const __int64* value)
{
    return *value;
}

// @f4 0x141bb0450  gamebryo/corelibs/nimain/NiGeometryData.h:183
__int64 NiGeometryData_TConstPtrAccessor_NiPoint2_operator_cast_NiPoint2(const __int64* value)
{
    return *value;
}

// @f4 0x141bb0460  gamebryo/corelibs/nimain/NiGeometryData.h:183
__int64 NiGeometryData_TConstPtrAccessor_NiPoint3_operator_cast_NiPoint3(const __int64* value)
{
    return *value;
}

// @f4 0x141bb0470  gamebryo/corelibs/nimain/NiGeometryData.h:136
namespace ns_NiGeometryData_TConstPtrAllocation_NiColorA_operator_cast_bool {
class NiObject {
public:
    bool NiGeometryData_TConstPtrAllocation_NiColorA_operator_cast_bool();

    void* vtable;
};

bool NiObject::NiGeometryData_TConstPtrAllocation_NiColorA_operator_cast_bool()
{
    return vtable != 0;
}
}   // namespace ns_NiGeometryData_TConstPtrAllocation_NiColorA_operator_cast_bool

// @f4 0x141bb0480  gamebryo/corelibs/nimain/NiGeometryData.h:136
namespace ns_NiGeometryData_TConstPtrAllocation_NiPoint2_operator_cast_bool {
class NiObject {
public:
    bool NiGeometryData_TConstPtrAllocation_NiPoint2_operator_cast_bool();

    void* vtable;
};

bool NiObject::NiGeometryData_TConstPtrAllocation_NiPoint2_operator_cast_bool()
{
    return vtable != 0;
}
}   // namespace ns_NiGeometryData_TConstPtrAllocation_NiPoint2_operator_cast_bool

// @f4 0x141bb0490  gamebryo/corelibs/nimain/NiGeometryData.h:136
namespace ns_NiGeometryData_TConstPtrAllocation_NiPoint3_operator_cast_bool {
class NiObject {
public:
    bool NiGeometryData_TConstPtrAllocation_NiPoint3_operator_cast_bool();

    void* vtable;
};

bool NiObject::NiGeometryData_TConstPtrAllocation_NiPoint3_operator_cast_bool()
{
    return vtable != 0;
}
}   // namespace ns_NiGeometryData_TConstPtrAllocation_NiPoint3_operator_cast_bool

// @f4 0x141bb04a0  gamebryo/corelibs/nimain/nismartpointer.h:137
__int64 NiPointer_NiAdditionalGeometryData_operator_arrow(const __int64* value)
{
    return *value;
}

// @f4 0x141bb04b0
namespace ns_NiGeometryData_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class NiGeometryData;

void NiGeometryData_dtor(NiGeometryData* object);  // NiGeometryData's destructor

// src: RTTI (slot 0 of NiGeometryData's vtable, .?AVNiGeometryData@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(NiGeometryData* object, unsigned int flags)
{
    NiGeometryData_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_NiGeometryData_scalar_deleting_dtor

// @f4 0x141bb0520  gamebryo/corelibs/nimain/NiGeometryData.h:441
void NiGeometryData_AllocateColors_bool(void*, int, int, unsigned char);

void* NiGeometryData_AllocateColors(void* apArg1, void* apArg2, int apArg3)
{
    NiGeometryData_AllocateColors_bool(apArg2, apArg3, 4, 1);
    return apArg2;
}

// @f4 0x141bb0550  gamebryo/corelibs/nimain/NiGeometryData.h:436
namespace ns_NiGeometryData_AllocateNormals {
class HeapManager;

void* MemoryManager_Allocate(HeapManager* heap, size_t size, uint32_t alignment, bool aligned);
void MemoryManager_UpdateInitState(HeapManager* heap, int* state);

extern HeapManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

struct Element
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
};

class ElementBuffer
{
public:
    ElementBuffer(Element* elements) : data(elements) {}

    Element* data;
};

struct NiGeometryData
{
    ElementBuffer NiGeometryData_AllocateNormals(uint32_t count);
};

// Allocates a 4-byte-aligned block from the game heap for the given number of 12-byte elements.
ElementBuffer NiGeometryData::NiGeometryData_AllocateNormals(uint32_t auiCount)
{
    uint32_t size = auiCount * sizeof(Element);
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return ElementBuffer(static_cast<Element*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 4, true)));
}
}   // namespace ns_NiGeometryData_AllocateNormals

// @f4 0x141bb05b0  gamebryo/corelibs/nimain/NiGeometryData.h:446
namespace ns_NiGeometryData_AllocateTextures {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void* MemoryManager_Allocate(void* self, uint64_t size, uint32_t alignment, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" char MemoryManager_Instance_cbuffer;

extern "C" void* NiGeometryData_AllocateTextures(void* self, void** out, uint32_t auiCount)
{
    uint32_t size = auiCount * 8;
    if (MemoryManager_Instance_uiinitFence != 2U) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* mem = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 4, true);
    *out = mem;
    return out;
}
}   // namespace ns_NiGeometryData_AllocateTextures

// @f4 0x141bb0610  gamebryo/corelibs/nimain/NiGeometryData.h:431
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void* MemoryManager_Allocate(void* self, uint64_t size, uint32_t alignment, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;

extern "C" void* NiGeometryData_AllocateVertices(void* self, void** out, uint32_t count)
{
    uint32_t size = count * 3 * 4;
    if (MemoryManager_Instance_uiinitFence != 2U) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* mem = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0x10, true);
    *out = mem;
    return out;
}

// @f4 0x141bb0670  gamebryo/corelibs/nimain/NiGeometryData.inl:112
namespace ns_NiGeometryData_GetActiveVertexCount {
struct NiGeometryData {
    uint64_t unk00;
    uint64_t unk08;
    uint16_t m_usVertices;
};

unsigned int NiGeometryData_GetActiveVertexCount(const NiGeometryData* self) {
    return self->m_usVertices;
}
}   // namespace ns_NiGeometryData_GetActiveVertexCount

// @f4 0x141bb0680  gamebryo/corelibs/nimain/NiGeometryData.inl:117
namespace ns_NiGeometryData_GetAdditionalGeometryData {
class NiAdditionalGeometryData;
struct NiGeometryData {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t VertexA;
    uint64_t NormalA;
    uint64_t ColorA;
    uint64_t TextureA;
    uint64_t VBLock;
    uint64_t unk58;
    NiAdditionalGeometryData* m_spAdditionalGeomData;
    NiAdditionalGeometryData* GetAdditionalGeometryData();
};

NiAdditionalGeometryData* NiGeometryData::GetAdditionalGeometryData() {
    return m_spAdditionalGeomData;
}
}   // namespace ns_NiGeometryData_GetAdditionalGeometryData

// @f4 0x141bb0690  gamebryo/corelibs/nimain/NiGeometryData.inl:87
namespace ns_NiGeometryData_GetCompressFlags {
struct NiGeometryData {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t VertexA;
    uint64_t NormalA;
    uint64_t ColorA;
    uint64_t TextureA;
    uint64_t VBLock;
    uint64_t unk58;
    uint64_t m_spAdditionalGeomData;
    uint8_t m_ucKeepFlags;
    uint8_t m_ucCompressFlags;
    unsigned int GetCompressFlags();
};

unsigned int NiGeometryData::GetCompressFlags() {
    return m_ucCompressFlags;
}
}   // namespace ns_NiGeometryData_GetCompressFlags

// @f4 0x141bb06a0  gamebryo/corelibs/nimain/NiGeometryData.h:418
// Fixed result: always reports four.
int NiGeometryData_GetDataAlignment()
{
    return 4;
}

// @f4 0x141bb06b0  gamebryo/corelibs/nimain/NiGeometryData.inl:77
namespace ns_NiGeometryData_GetKeepFlags {
struct NiGeometryData {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t VertexA;
    uint64_t NormalA;
    uint64_t ColorA;
    uint64_t TextureA;
    uint64_t VBLock;
    uint64_t unk58;
    uint64_t m_spAdditionalGeomData;
    uint8_t m_ucKeepFlags;
    unsigned int GetKeepFlags();
};

unsigned int NiGeometryData::GetKeepFlags() {
    return m_ucKeepFlags;
}
}   // namespace ns_NiGeometryData_GetKeepFlags

// @f4 0x141bb06c0  gamebryo/corelibs/nimain/NiGeometryData.inl:24
namespace ns_NiGeometryData_GetNormalBinormalTangentMethod {
struct NiGeometryData;

struct NiGeometryData
{
	char pad00[0x16];
	unsigned short m_usDataFlags;
    unsigned int GetNormalBinormalTangentMethod();
};

unsigned int NiGeometryData::GetNormalBinormalTangentMethod()
{

	return m_usDataFlags & 0xf000;
}
}   // namespace ns_NiGeometryData_GetNormalBinormalTangentMethod

// @f4 0x141bb06d0  gamebryo/corelibs/nimain/NiGeometryData.h:65
namespace ns_NiGeometryData_GetRTTI {
struct NiRTTI;
extern const NiRTTI NiGeometryData_ms_RTTI;

class NiGeometryData {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiGeometryData::GetRTTI() const
{
    return &NiGeometryData_ms_RTTI;
}
}   // namespace ns_NiGeometryData_GetRTTI

// @f4 0x141bb06e0  gamebryo/corelibs/nimain/NiGeometryData.inl:52
// src: unknown (stand-in type; address 0x141bb06e0)

struct UnkClass_141bb06e0 {
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    uint16_t unk14;
    uint16_t unk16;
    int NiGeometryData_GetTextureSets();
};

int UnkClass_141bb06e0::NiGeometryData_GetTextureSets() {
    return unk16 & 1;
}

// @f4 0x141bb06f0  gamebryo/corelibs/nimain/NiAdditionalGeometryData.h:111
namespace ns_NiAdditionalGeometryData_GetVBReady {
struct NiAdditionalGeometryData {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t m_uiRevID;
    uint16_t m_usVertexCount;
    uint8_t m_uiDataStreamCount;
    uint8_t bIsBSPackedAGD;
    unsigned int GetVBReady();
};

unsigned int NiAdditionalGeometryData::GetVBReady() {
    return bIsBSPackedAGD;
}
}   // namespace ns_NiAdditionalGeometryData_GetVBReady

// @f4 0x141bb0700  gamebryo/corelibs/nimain/NiGeometryData.inl:18
namespace ns_NiGeometryData_GetVertexCount {
struct NiGeometryData {
    uint64_t unk00;
    uint64_t unk08;
    uint16_t m_usVertices;
    unsigned int GetVertexCount();
};

unsigned int NiGeometryData::GetVertexCount() {
    return m_usVertices;
}
}   // namespace ns_NiGeometryData_GetVertexCount

// @f4 0x141bb0710  gamebryo/corelibs/nimain/NiGeometryData.h:261
// NiGeometryData_HasColors: whether the pointer at +0x40 is set.
// src: reasoned (name unknown)
struct Object_141bb0710 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    void*    value;  // 40

    bool NiGeometryData_HasColors();
};

bool Object_141bb0710::NiGeometryData_HasColors()
{
    return value != 0;
}

// @f4 0x141bb0720  gamebryo/corelibs/nimain/NiGeometryData.h:229
// NiGeometryData_HasNormals: whether the pointer at +0x38 is set.
// src: reasoned (name unknown)
struct Object_141bb0720 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    void*    value;  // 38

    bool NiGeometryData_HasNormals();
};

bool Object_141bb0720::NiGeometryData_HasNormals()
{
    return value != 0;
}

// @f4 0x141bb0730  gamebryo/corelibs/nimain/NiGeometryData.h:268
// NiGeometryData_HasTextures: whether the pointer at +0x48 is set.
// src: reasoned (name unknown)
struct Object_141bb0730 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    void*    value;  // 48

    bool NiGeometryData_HasTextures();
};

bool Object_141bb0730::NiGeometryData_HasTextures()
{
    return value != 0;
}

// @f4 0x141bb0740  gamebryo/corelibs/nimain/NiGeometryData.h:221
// NiGeometryData_HasVertices: whether the pointer at +0x30 is set.
// src: reasoned (name unknown)
struct Object_141bb0740 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    void*    value;  // 30

    bool NiGeometryData_HasVertices();
};

bool Object_141bb0740::NiGeometryData_HasVertices()
{
    return value != 0;
}

// @f4 0x141bb0750  gamebryo/corelibs/nimain/NiGeometryData.h:280
class NiGeometryData;

int NiGeometryData_IsTriShapeData(const NiGeometryData*)
{
    return 0;
}

// @f4 0x141bb0760  gamebryo/corelibs/nimain/NiGeometryData.h:279
namespace ns_NiGeometryData_IsTriStripsData {
class NiGeometryData;

int NiGeometryData_IsTriStripsData(const NiGeometryData*)
{
    return 0;
}
}   // namespace ns_NiGeometryData_IsTriStripsData

// @f4 0x141bb0770  gamebryo/corelibs/nimain/NiPoint2.inl:174
namespace ns_NiPoint2_LoadBinary_uint {
// A separately allocated target owned by the holder; its first virtual slot is
// an allocation-style call that returns the number of bytes it consumed.
struct NiBinaryStream
{
    void**   m_pVtable;     // +0x00
    uint64_t m_uiAbsoluteCurrentPos;    // +0x08
};

// An engine object that owns the target at +0x398.
struct NiStream
{
    uint8_t     m_auGap000[0x398];
    NiBinaryStream* m_pkIstr;  // +0x398
};

// Enqueues a run of count double-word records.  src: reasoned name
void NiPoint2_LoadBinary_uint(NiStream& stream, uint32_t pkValues, uint32_t uiNumValues)
{
    NiBinaryStream* pTarget = stream.m_pkIstr;
    uint64_t uiBytes = (uint64_t)(uiNumValues * 2) * sizeof(uint32_t);
    uint64_t uiWritten =
        ((uint64_t (__fastcall*)(NiBinaryStream*, uint32_t, uint64_t))pTarget->m_pVtable[5])(
            pTarget, pkValues, uiBytes);
    pTarget->m_uiAbsoluteCurrentPos += uiWritten;
}
}   // namespace ns_NiPoint2_LoadBinary_uint

// @f4 0x141bb07a0  gamebryo/corelibs/nimain/NiPoint3.h:696
namespace ns_NiPoint3_LoadBinary_uint {
struct NiBinaryStream
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void Seek();
    virtual void GetPosition();
    virtual void GetBufferInfo();
    virtual uint64_t DoRead(uint64_t context, uint64_t byteCount);

    uint64_t m_uiAbsoluteCurrentPos;
};

struct NiStream
{
    uint8_t unknown000[0x398];
    NiBinaryStream* m_pkIstr;
};

void NiPoint3_LoadBinary_uint(NiStream& stream, uint64_t pkValues, uint32_t uiNumValues)
{
    NiBinaryStream* child = stream.m_pkIstr;
    child->m_uiAbsoluteCurrentPos += child->DoRead(pkValues, (uint64_t)(uiNumValues * 3) * 4);
}
}   // namespace ns_NiPoint3_LoadBinary_uint

// @f4 0x141bb07f0  gamebryo/corelibs/nimain/NiPoint2.inl:180
namespace ns_NiPoint2_SaveBinary_uint {
class NiBinaryStream {
public:
    virtual void fn0() = 0;
    virtual void fn1() = 0;
    virtual void Seek() = 0;
    virtual void GetPosition() = 0;
    virtual void GetBufferInfo() = 0;
    virtual void DoRead() = 0;
    virtual uint64_t Write(uint64_t, uint64_t) = 0;
    uint64_t bytesWritten;
};

void NiPoint2_SaveBinary_uint(int64_t argument1, uint64_t pkValues, uint32_t uiNumValues)
{
    NiBinaryStream* stream = *(NiBinaryStream**)(argument1 + 0x3a0);
    uint64_t written = stream->Write(pkValues, (uint64_t)(uiNumValues * 8));
    stream->bytesWritten = stream->bytesWritten + written;
}
}   // namespace ns_NiPoint2_SaveBinary_uint

// @f4 0x141bb0820  gamebryo/corelibs/nimain/NiPoint3.h:702
namespace ns_NiPoint3_SaveBinary_uint {
typedef uint64_t (*Callback3R)(uint64_t, uint64_t, uint64_t);

void NiPoint3_SaveBinary_uint(int64_t stream,uint64_t pkValues,uint32_t uiNumValues)
{
  int64_t *value1;
  uint64_t value2;

  value1 = *(int64_t **)(stream + 0x3a0);
  value2 = ((Callback3R)(*(uint64_t *)(*value1 + 0x30)))((uint64_t)(value1), (uint64_t)(pkValues), (uint64_t)(uiNumValues * 0xc));
  value1[1] = value1[1] + value2;
  return;
}
}   // namespace ns_NiPoint3_SaveBinary_uint

// @f4 0x141bb0850  gamebryo/corelibs/nimain/NiGeometryData.inl:107
class NiGeometryData;

void NiGeometryData_SetActiveVertexCount(NiGeometryData*)
{
}

// @f4 0x141bb0860  gamebryo/corelibs/nimain/NiGeometryData.inl:30
namespace ns_NiGeometryData_SetNormalBinormalTangentMethod {
struct NiGeometryData;

struct NiGeometryData
{
	char pad00[0x16];
	unsigned short m_usDataFlags;
    void SetNormalBinormalTangentMethod(unsigned short auiArg1);
};

void NiGeometryData::SetNormalBinormalTangentMethod(unsigned short eNBTMethod)
{
	m_usDataFlags = m_usDataFlags & 0xfff;
	m_usDataFlags = m_usDataFlags | (unsigned short)eNBTMethod;
}
}   // namespace ns_NiGeometryData_SetNormalBinormalTangentMethod

// @f4 0x141bb0870  gamebryo/corelibs/nimain/NiGeometryData.inl:98
// Reasoned: sets bit 0 of the 16-bit flags at 0x16 from the argument's bit 0.
struct NiGeometryData_SetNumTextureSets_Object
{
    void NiGeometryData_SetNumTextureSets(uint16_t value);

    uint8_t  unk00[0x16];
    uint16_t flags; // 0x16
};

void NiGeometryData_SetNumTextureSets_Object::NiGeometryData_SetNumTextureSets(uint16_t value)
{
    flags = (flags & 0xFFFE) | (value & 1);
}

// @f4 0x142aef0b0  gamebryo/corelibs/nimain/NiGeometryData.cpp:31
namespace ns_init_NiGeometryData_ms_RTTI {
struct TypeInfo;

extern TypeInfo NiObject_ms_RTTI;
extern TypeInfo NiGeometryData_ms_RTTI;

void NiRTTI_ctor(TypeInfo* type, const char* name, const TypeInfo* parent);

void init_NiGeometryData_ms_RTTI()
{
    NiRTTI_ctor(&NiGeometryData_ms_RTTI, "NiGeometryData", &NiObject_ms_RTTI);
}
}   // namespace ns_init_NiGeometryData_ms_RTTI
