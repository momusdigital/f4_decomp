// Functions of gamebryo/corelibs/nimain/NiParticleMeshesData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include <stdint.h>
#include "NiRefObject.h"
#include <emmintrin.h>
#include <new>
#include <string.h>
#include <xmmintrin.h>

// @f4 0x141bd3ac0  gamebryo/corelibs/nimain/NiParticleMeshesData.cpp:107
void NiStream_ReadLinkID(void*);
void NiParticlesData_LoadBinary(void*, void*);

void NiParticleMeshesData_LoadBinary(void* apArg1, void* apArg2)
{
    NiParticlesData_LoadBinary(apArg1, apArg2);
    NiStream_ReadLinkID(apArg2);
}

// @f4 0x141bd3af0  gamebryo/corelibs/nimain/NiParticleMeshesData.cpp:114
uint64_t NiParticlesData_LinkObject();
uint64_t NiStream_GetObjectFromLinkID(uint64_t);
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface_47 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

uint64_t NiParticleMeshesData_LinkObject(uint64_t self, uint64_t kStream)
{
    NiParticlesData_LinkObject();
    const uint64_t callResult241 = NiStream_GetObjectFromLinkID(kStream);
    const uint64_t value291 = *reinterpret_cast<const uint64_t*>(self + 0x90);
    if (value291 == callResult241) {
        return callResult241;
    } else {
        if (!(callResult241 == 0)) {
            _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(callResult241)->value);
        }
        *reinterpret_cast<uint64_t*>(self + 0x90) = callResult241;
        if (value291 == 0) {
            return callResult241;
        } else {
            const uint32_t atomicValue621 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value291)->value));
            if (atomicValue621 != 0) {
                return callResult241;
            } else {
                const uint64_t value681 = *reinterpret_cast<const uint64_t*>(value291);
                const uint64_t callResult711 = reinterpret_cast<DispatchInterface_47*>(value291)->Invoke();
                return callResult711;
            }
        }
    }
}

// @f4 0x141bd3b50  gamebryo/corelibs/nimain/NiParticleMeshesData.cpp:121
namespace ns_NiParticleMeshesData_RegisterStreamables {
struct NiParticleMeshesData;
class NiNode;

struct NiParticleMeshesData
{
	char pad00[0x90];
	NiNode* m_spParticleMeshes;
};

class NiNode
{

public:
	virtual void V0();
	virtual void DeleteThis();
	virtual void GetRTTI();
	virtual void V3();
	virtual void V4();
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
	virtual void RegisterStreamables(unsigned __int64);
};

unsigned char NiParticlesData_RegisterStreamables();

unsigned char NiParticleMeshesData_RegisterStreamables(NiParticleMeshesData* apThis, unsigned __int64 kStream)
{
	unsigned char registerStreamables = NiParticlesData_RegisterStreamables();
	if (!(unsigned char)registerStreamables)
	{
	return (unsigned char)registerStreamables;
	}
	apThis->m_spParticleMeshes->RegisterStreamables(kStream);
	return 1;
}
}   // namespace ns_NiParticleMeshesData_RegisterStreamables

// @f4 0x141bd3ba0  gamebryo/corelibs/nimain/NiParticleMeshesData.cpp:133
namespace ns_NiParticleMeshesData_SaveBinary {
class NiStream {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void RegisterFixedString();
    virtual void RegisterSaveObject();
    virtual void ChangeObject();
    virtual void GetLinkIDFromObject();
    virtual void WriteMeshesData(const void* data);
};

class NiNode;
struct NiParticleMeshesData {
    char base[0x90];
    const NiNode* m_spParticleMeshes;
};

extern void NiParticlesData_SaveBinary(NiParticleMeshesData* particles, NiStream* stream);

void NiParticleMeshesData_SaveBinary(NiParticleMeshesData* particles, NiStream& kStream)
{
    NiParticlesData_SaveBinary(particles, &kStream);
    kStream.WriteMeshesData(particles->m_spParticleMeshes);
}
}   // namespace ns_NiParticleMeshesData_SaveBinary

// @f4 0x141bd3be0  gamebryo/corelibs/nimain/NiParticleMeshesData.cpp:141
namespace ns_NiParticleMeshesData_IsEqual {
// Sub-object reached through the mesh pointer; only its vtable is needed here.
struct NiAVObject;

typedef bool (*IsEqualFn)(const NiAVObject* object, const NiAVObject* other);

// The vtable slot the comparison calls: entry 31 at offset 0xf8.
struct NiAVObjectVtbl
{
    void* reserved[31];
    IsEqualFn IsEqual;
};

struct NiAVObject
{
    NiAVObjectVtbl* vtable;
};

// The compared particle data; the mesh pointer sits at offset 0x90.
struct NiParticleMeshesData
{
    char reserved[0x90];
    NiAVObject* mesh;
};

bool NiParticlesData_IsEqual(const NiParticleMeshesData* object, const NiParticleMeshesData* other);

bool NiParticleMeshesData_IsEqual(NiParticleMeshesData* object, const NiParticleMeshesData* pkObject)
{
    if (!NiParticlesData_IsEqual(object, pkObject))
        return false;

    return object->mesh->vtable->IsEqual(object->mesh, pkObject->mesh) != 0;
}
}   // namespace ns_NiParticleMeshesData_IsEqual

// @f4 0x141bd3c40  gamebryo/corelibs/nimain/NiParticleMeshesData.cpp:89
namespace ns_NiParticleMeshesData_CreateObject {
// src: PC_PDB_2019 0x141bd3c40

class NiObject;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* mgr, unsigned int* fence);
NiObject* NiParticleMeshesData_ctor(void* mem);

class NiParticleMeshesData {
public:
    static NiObject* CreateObject();
};

NiObject* NiParticleMeshesData::CreateObject()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    NiObject* obj = (NiObject*)MemoryManager_Instance_cbuffer.Allocate(160, 0, false);
    NiObject* res = obj ? NiParticleMeshesData_ctor(obj) : obj;
    reinterpret_cast<unsigned char*>(res)[0x10] = 1;
    return res;
}
}   // namespace ns_NiParticleMeshesData_CreateObject

// @f4 0x141bd3ca0  gamebryo/corelibs/nimain/NiParticleMeshesData.cpp:23
namespace ns_NiParticleMeshesData_ctor {
struct NiParticleMeshesData;
struct Object2;
struct NiNode;

struct NiParticleMeshesData
{
    void* m0; // +0x0
    uint8_t pad8[0x88];
    NiNode* m_spParticleMeshes; // +0x90
};

struct Object2
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};

struct NiNode
{
    virtual void vf0();
    virtual void DeleteThis();
    int m_uiRefCount; // +0x8
};


extern int MemoryManager_Instance_uiinitFence;
extern unsigned char NiParticleMeshesData_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_Allocate(void*, int, int, unsigned char);
void MemoryManager_UpdateInitState(void*, void*);
Object2* NiNode_ctor(void*, int);
void NiParticlesData_ctor(void*);

void* NiParticleMeshesData_ctor(NiParticleMeshesData* apArg1)
{
    NiParticlesData_ctor(apArg1);
    apArg1->m0 = NiParticleMeshesData_vftable;
    (&apArg1->m_spParticleMeshes)[0] = 0;
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* result3 = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x140, 0x10, 1);
    Object2* value5 = 0;
    if (result3 != 0)
    {
        Object2* result4 = (Object2*)(NiNode_ctor(result3, 0));
        value5 = result4;
    }
    if (apArg1->m_spParticleMeshes != (void*)value5)
    {
        NiNode* value7 = apArg1->m_spParticleMeshes;
        if (value5 != 0)
        {
            void* value6 = apArg1->m_spParticleMeshes;
            _InterlockedIncrement((long*)&value5->m8);
            value7 = (NiNode*)value6;
        }
        apArg1->m_spParticleMeshes = (NiNode*)value5;
        if (value7 != 0)
        {
            long count0 = _InterlockedDecrement((long*)&value7->m_uiRefCount);
            if (count0 == 0)
            {
                value7->DeleteThis();
            }
        }
    }
    return apArg1;
}
}   // namespace ns_NiParticleMeshesData_ctor

// @f4 0x141bd3d50  gamebryo/corelibs/nimain/NiParticleMeshesData.cpp:28
namespace ns_NiParticleMeshesData_dtor {
// Atomic decrement that keeps the new count in a named local (as the engine's DecRefCount does).
inline long AtomicDecrement(volatile long* value)
{
    long count = _InterlockedDecrement(value);
    return count;
}


class NiRefObject
{
public:
    virtual void v0();
    virtual void DeleteThis();
    volatile long m_uiRefCount;
};

class Base_NiParticlesData_dtor
{
public:
    virtual ~Base_NiParticlesData_dtor() throw();
    char data[0x90 - 8];
};

template <class T>
class NiPointer
{
public:
    ~NiPointer() throw()
    {
        T* o = p;
        if (o && AtomicDecrement(&o->m_uiRefCount) == 0)
            o->DeleteThis();
    }
    void Reset() throw()
    {
        if (p)
        {
            T* o = p;
            p = 0;
            if (AtomicDecrement(&o->m_uiRefCount) == 0)
                o->DeleteThis();
        }
    }
    T* p;
};

class NiParticleMeshesData : public Base_NiParticlesData_dtor
{
public:
    virtual ~NiParticleMeshesData() throw();
    NiPointer<NiRefObject> meshes;      // 0x90
};

NiParticleMeshesData::~NiParticleMeshesData() throw()
{
    meshes.Reset();
}
}   // namespace ns_NiParticleMeshesData_dtor

// @f4 0x141bd3de0  gamebryo/corelibs/nimain/NiParticleMeshesData.cpp:41
namespace ns_NiParticleMeshesData_SetActiveVertexCount {
class NiNode {
public:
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
    virtual void UpdateControllers();
    virtual void PerformOp();
    virtual void AttachProperty();
    virtual void SetMaterialNeedsUpdate();
    virtual void SetDefaultMaterialNeedsUpdateFlag();
    virtual void SetAppCulled();
    virtual void GetObjectByName();
    virtual void SetSelectiveUpdateFlags();
    virtual void UpdateDownwardPass();
    virtual void UpdateSelectedDownwardPass();
    virtual void UpdateRigidDownwardPass();
    virtual void UpdateWorldBound();
    virtual void UpdateWorldData();
    virtual void UpdateTransformAndBounds();
    virtual void UpdateTransforms();
    virtual void PreAttachUpdate();
    virtual void PostAttachUpdate();
    virtual void OnVisible();
    virtual void AttachChild();
    virtual void InsertChildAt();
    virtual void Slot60();
    virtual void Slot61();
    virtual void Slot62();
    virtual void RemoveMesh(uint16_t index);
};

struct NiParticleMeshesData {
    char base[0x12];
    uint16_t m_usVertices;
    uint16_t m_usActive;
    char reserved[0x7a];
    NiNode* m_spParticleMeshes;
};

void NiParticleMeshesData_SetActiveVertexCount(NiParticleMeshesData* data, uint16_t usActive)
{
    for (uint16_t index = usActive; index < data->m_usActive; ++index)
        data->m_spParticleMeshes->RemoveMesh(index);

    const uint16_t capacity = data->m_usVertices;
    data->m_usActive = usActive <= capacity ? usActive : capacity;
}
}   // namespace ns_NiParticleMeshesData_SetActiveVertexCount

// @f4 0x141bd3e50  gamebryo/corelibs/nimain/NiParticleMeshesData.cpp:51
namespace ns_NiParticleMeshesData_RemoveParticle {
struct NiNode
{
    virtual void unk00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void unk18();
    virtual void unk20();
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
    virtual void UpdateControllers();
    virtual void PerformOp();
    virtual void AttachProperty();
    virtual void SetMaterialNeedsUpdate();
    virtual void SetDefaultMaterialNeedsUpdateFlag();
    virtual void SetAppCulled();
    virtual void GetObjectByName();
    virtual void SetSelectiveUpdateFlags();
    virtual void UpdateDownwardPass();
    virtual void UpdateSelectedDownwardPass();
    virtual void UpdateRigidDownwardPass();
    virtual void UpdateWorldBound();
    virtual void UpdateWorldData();
    virtual void UpdateTransformAndBounds();
    virtual void UpdateTransforms();
    virtual void PreAttachUpdate();
    virtual void PostAttachUpdate();
    virtual void OnVisible();
    virtual void AttachChild();
    virtual void InsertChildAt();
    virtual void unk1e0();
    virtual void unk1e8();
    virtual void unk1f0(uint32_t index, NiNode** out);
    virtual void unk1f8(uint32_t index);
    virtual void unk200();
    virtual void unk208(uint32_t index, NiNode* mesh);

    long m_uiRefCount;
};

struct NiParticleMeshesData
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t m_uiRefCount;
    uint32_t unk0c;
    uint32_t unk10;
    uint16_t m_usActive;
    uint16_t unk16;
    uint32_t unk18;
    uint32_t unk1c;
    uint32_t m_kBound_m_kCenter_x;
    uint32_t m_kBound_m_kCenter_y;
    uint32_t m_kBound_m_kCenter_z;
    uint32_t m_kBound_m_fRadius;
    uint32_t unk30;
    uint32_t unk34;
    uint32_t unk38;
    uint32_t unk3c;
    uint32_t unk40;
    uint32_t unk44;
    uint32_t unk48;
    uint32_t unk4c;
    uint32_t unk50;
    uint32_t unk54;
    uint32_t unk58;
    uint32_t unk5c;
    uint32_t unk60;
    uint32_t unk64;
    uint32_t unk68;
    uint32_t unk6c;
    uint32_t unk70;
    uint32_t unk74;
    uint32_t m_uiSubTextureOffsetCount;
    uint32_t fAspectRatio;
    uint32_t fSpeedToAspectAspect2;
    uint32_t fSpeedToAspectSpeed1;
    uint32_t fSpeedToAspectSpeed2;
    uint32_t unk8c;
    NiNode* m_spParticleMeshes;
};

static inline void releaseRef(NiNode* object)
{
    if (object != 0)
    {
        long count = _InterlockedDecrement(&object->m_uiRefCount);
        if (count == 0)
            object->DeleteThis();
    }
}

void NiParticlesData_RemoveParticle(NiParticleMeshesData* self, uint16_t usParticle);

// src: PC_PDB_2019 0x141bd3e50
void NiParticleMeshesData_RemoveParticle(NiParticleMeshesData* self, uint16_t usParticle)
{
    uint16_t last = (uint16_t)(self->m_usActive - 1);

    if (usParticle == last)
    {
        self->m_spParticleMeshes->unk1f8(last);
    }
    else
    {
        NiNode* spLastMesh = 0;
        self->m_spParticleMeshes->unk1f0(last, &spLastMesh);
        uint32_t index = usParticle;
        self->m_spParticleMeshes->unk1f8(index);
        self->m_spParticleMeshes->unk208(index, spLastMesh);

        if (spLastMesh != 0)
        {
            NiNode* oldMesh = spLastMesh;
            spLastMesh = 0;
            releaseRef(oldMesh);
        }
        releaseRef(spLastMesh);
    }

    return NiParticlesData_RemoveParticle(self, usParticle);
}
}   // namespace ns_NiParticleMeshesData_RemoveParticle

// @f4 0x141bd3ff0
namespace ns_NiParticleMeshesData_scalar_deleting_dtor {
struct MemoryManager;

extern const void* const NiParticleMeshesData_vftable[];
extern int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;

struct NiNode
{
    virtual void unk00();
    virtual void DeleteThis();

    long m_uiRefCount;
};

struct NiParticleMeshesData
{
    const void* const* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t m_pkRotations;
    uint64_t pPositions;
    uint64_t pColors;
    uint64_t m_pfRadii;
    uint64_t m_pfSizes;
    uint64_t m_pfRotationAngles;
    uint64_t m_pkRotationAxes;
    uint64_t m_pkSubTextureOffsets;
    uint64_t m_pucTextureIndices;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    NiNode* m_spParticleMeshes;
};

void NiParticlesData_dtor(NiParticleMeshesData* object);
void MemoryManager_UpdateInitState(MemoryManager*,int*);
void MemoryManager_Deallocate(uint64_t* heap, NiParticleMeshesData* object, int mode);

void* NiParticleMeshesData_scalar_deleting_dtor(NiParticleMeshesData* object, uint32_t flags)
{
    object->vtable = NiParticleMeshesData_vftable;

    NiNode* handle = object->m_spParticleMeshes;
    if (handle) {
        object->m_spParticleMeshes = 0;
        long count0 = _InterlockedDecrement(&handle->m_uiRefCount);
        if (count0 == 0)
            handle->DeleteThis();
    }

    handle = object->m_spParticleMeshes;
    if (handle) {
        if (_InterlockedDecrement(&handle->m_uiRefCount) == 0)
            handle->DeleteThis();
    }

    NiParticlesData_dtor(object);

    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState((MemoryManager*)(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(reinterpret_cast<uint64_t*>(&MemoryManager_Instance_cbuffer), object, 0);
    }

    return object;
}
}   // namespace ns_NiParticleMeshesData_scalar_deleting_dtor

// @f4 0x141bd40a0  gamebryo/corelibs/nimain/NiParticleMeshesData.h:30
namespace ns_NiParticleMeshesData_GetRTTI {
struct NiRTTI;
extern const NiRTTI NiParticleMeshesData_ms_RTTI;

class NiParticleMeshesData {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiParticleMeshesData::GetRTTI() const
{
    return &NiParticleMeshesData_ms_RTTI;
}
}   // namespace ns_NiParticleMeshesData_GetRTTI

// @f4 0x142aeffe0  gamebryo/corelibs/nimain/NiParticleMeshesData.cpp:19
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiParticleMeshesData_ms_RTTI;
extern TypeInfo NiParticlesData_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiParticleMeshesData type by name.  src: STRING "NiParticleMeshesData"
void init_NiParticleMeshesData_ms_RTTI()
{
    NiRTTI_ctor(&NiParticleMeshesData_ms_RTTI, "NiParticleMeshesData", &NiParticlesData_ms_RTTI);
}
