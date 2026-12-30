// Functions of gamebryo/corelibs/niparticle/NiMeshParticleSystem in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <new>
#include "NiObject.h"
#include "types/NiCloningProcess.h"
#include "types/NiCamera.h"
#include "types/NiRTTI.h"

// @f4 0x141c61230  gamebryo/corelibs/niparticle/NiMeshParticleSystem.cpp:207
extern char MemoryManager_Instance_cbuffer;      // the memory manager
extern int MemoryManager_Instance_uiinitFence;       // its initialization state (2 = ready)
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context

void MemoryManager_UpdateInitState(void* manager, int* state) throw();

class MemoryManager
{
public:
    void* Allocate(size_t size, uint32_t alignment, bool aligned) throw();
};

struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext() throw() { etMemContextS = saved; }

    uint32_t saved;
};


// neutral stand-in: NiParticleSystem (ctor 0x141c57f20)
class __declspec(align(16)) NiParticleSystem_ctor_
{
public:
    NiParticleSystem_ctor_() throw();

    static void* operator new(size_t size) throw()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Allocate(size, 0x10, true);
    }

    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25();
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);

    void NiParticleSystem_CopyMembers(NiParticleSystem_ctor_* clone, NiCloningProcess& cloning) throw();   // CopyMembers

    char data[0x1a0 - 8];
};

class NiMeshParticleSystem : public NiParticleSystem_ctor_
{
public:
    NiMeshParticleSystem() throw() : m_fTime(0.0f), m_bUpdateControllers(true) {}
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);

    float m_fTime;                  // 0x1a0
    bool m_bUpdateControllers;      // 0x1a4
};

// src: PC_PDB_2019 0x141c61230
NiObject* NiMeshParticleSystem::CreateClone(NiCloningProcess& kCloning)
{
    ScopedMemoryContext context(0x3e);
    NiMeshParticleSystem* pClone = new NiMeshParticleSystem;
    NiParticleSystem_CopyMembers(pClone, kCloning);
    pClone->m_fTime = m_fTime;
    pClone->m_bUpdateControllers = m_bUpdateControllers;
    return (NiObject*)pClone;
}

// @f4 0x141c61330  gamebryo/corelibs/niparticle/NiMeshParticleSystem.cpp:211
namespace ns_NiMeshParticleSystem_CopyMembers {
struct NiMeshParticleSystem;
struct Arg1;

struct NiMeshParticleSystem
{
	char pad00[0x1a0];
	unsigned int u1a0;
	unsigned char m_bUpdateControllers;
    void CopyMembers(Arg1* apArg1);
};

struct Arg1
{
	char pad00[0x1a0];
	unsigned int u1a0;
	unsigned char u1a4;
};

void NiParticleSystem_CopyMembers();

void NiMeshParticleSystem::CopyMembers(Arg1* pkDest)
{
	NiParticleSystem_CopyMembers();
	pkDest->u1a0 = u1a0;
	unsigned char u1a42 = m_bUpdateControllers;
	pkDest->u1a4 = (unsigned char)u1a42;
}
}   // namespace ns_NiMeshParticleSystem_CopyMembers

// @f4 0x141c61370  gamebryo/corelibs/niparticle/NiMeshParticleSystem.cpp:225
void NiParticleSystem_LoadBinary();

void NiMeshParticleSystem_LoadBinary(void)
{
    NiParticleSystem_LoadBinary();
    return;
}

// @f4 0x141c61380  gamebryo/corelibs/niparticle/NiMeshParticleSystem.cpp:230
void NiParticleSystem_LinkObject();

void NiMeshParticleSystem_LinkObject(void)
{
    NiParticleSystem_LinkObject();
    return;
}

// @f4 0x141c61390  gamebryo/corelibs/niparticle/NiMeshParticleSystem.cpp:235
void NiParticleSystem_RegisterStreamables();

void NiMeshParticleSystem_RegisterStreamables(void)
{
    NiParticleSystem_RegisterStreamables();
    return;
}

// @f4 0x141c613a0  gamebryo/corelibs/niparticle/NiMeshParticleSystem.cpp:240
void NiParticleSystem_SaveBinary();

void NiMeshParticleSystem_SaveBinary(void)
{
    NiParticleSystem_SaveBinary();
    return;
}

// @f4 0x141c613b0  gamebryo/corelibs/niparticle/NiMeshParticleSystem.cpp:245
void NiParticleSystem_IsEqual();

void NiMeshParticleSystem_IsEqual(void)
{
    NiParticleSystem_IsEqual();
    return;
}

// @f4 0x141c61480  gamebryo/corelibs/niparticle/NiMeshParticleSystem.cpp:37
namespace ns_NiMeshParticleSystem_ctor_ushort {
struct NiMeshParticleSystem_ctor_ushort_Data;

struct NiMeshParticleSystem {
    void** vtable;
    uint8_t base[0x198];
    uint32_t m_fTime;
    uint8_t m_bUpdateControllers;
};

void* MemoryManager_Allocate(void* pool, size_t size, size_t alignment, int flags);
void MemoryManager_UpdateInitState(void* pool, void* flag);
NiMeshParticleSystem_ctor_ushort_Data* NiMeshPSysData_ctor_ushort(void* memory, uint16_t first, uint8_t second, uint8_t third, uint32_t fourth, uint32_t fifth, uint8_t sixth);
void NiParticleSystem_ctor_NiPSysData(NiMeshParticleSystem* system, NiMeshParticleSystem_ctor_ushort_Data* data, uint8_t flag);

extern void* NiMeshParticleSystem_vftable[];
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

// Constructor: builds the particle data block from the arguments, attaches it and installs the mesh particle system vtable.
NiMeshParticleSystem* NiMeshParticleSystem_ctor_ushort(NiMeshParticleSystem* system, uint16_t usMaxNumParticles, bool bHasColors, bool bHasRotations, bool bWorldSpace, uint32_t uiPoolSize, uint32_t uiNumGenerations, bool bFillPoolsOnLoad)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0xe0, 0, 0);
    NiMeshParticleSystem_ctor_ushort_Data* data = memory ? NiMeshPSysData_ctor_ushort(memory, usMaxNumParticles, bHasColors, bHasRotations, uiPoolSize, uiNumGenerations, bFillPoolsOnLoad) : 0;
    NiParticleSystem_ctor_NiPSysData(system, data, bWorldSpace);
    system->m_fTime = 0;
    system->m_bUpdateControllers = 1;
    system->vtable = NiMeshParticleSystem_vftable;
    return system;
}
}   // namespace ns_NiMeshParticleSystem_ctor_ushort

// @f4 0x141c61560  gamebryo/corelibs/niparticle/NiMeshParticleSystem.cpp:47
namespace ns_NiMeshParticleSystem_UpdateDownwardPass {
struct NiRTTI
{
    const char* m_name;
    const NiRTTI* m_base;
};
extern const NiRTTI NiPSysUpdateCtlr_ms_RTTI;

class NiUpdateData
{
public:
    float m_time;
    NiCamera* m_updateContext;
    union {
        unsigned int m_flags;
        struct {
            unsigned int m_updateControllers : 1;
            unsigned int m_skipParticleUpdate : 1;
            unsigned int m_otherFlags : 14;
            unsigned int m_particleUpdateDeferred : 1;
        };
    };
};

class NiTimeController
{
    struct Virtuals
    {
        void* beforeGetRTTI[2];
        const NiRTTI* (*GetRTTI)(const NiTimeController*);
        void* beforeUpdate[39];
        void (*Update)(NiTimeController*, NiUpdateData&);
    };
    const Virtuals* m_virtuals;
    unsigned char controllerState[0x38];

public:
    NiTimeController* m_next;
    const NiRTTI* GetRTTI() const { return m_virtuals->GetRTTI(this); }
    void Update(NiUpdateData& data) { m_virtuals->Update(this, data); }
};

class NiProperty
{
    struct Virtuals
    {
        void* beforeUpdateControllers[41];
        void (*UpdateControllers)(NiProperty*, NiUpdateData&);
    };
    const Virtuals* m_virtuals;
    unsigned char namedObjectState[0x10];

public:
    NiTimeController* m_controllers;
    void UpdateControllers(NiUpdateData& data) { m_virtuals->UpdateControllers(this, data); }
};

class NiMeshParticleSystem
{
    struct Virtuals
    {
        void* beforeUpdateWorldBound[51];
        void (*UpdateWorldBound)(NiMeshParticleSystem*);
        void (*UpdateWorldData)(NiMeshParticleSystem*, NiUpdateData*);
    };

    const Virtuals& GetVirtuals() const { return **reinterpret_cast<const Virtuals* const*>(this); }
    void UpdateWorldBound() { GetVirtuals().UpdateWorldBound(this); }
    void UpdateWorldData(NiUpdateData* data) { GetVirtuals().UpdateWorldData(this, data); }

    unsigned char namedObjectState[0x10];
    NiTimeController* m_controllers;
    unsigned char geometryState[0x110];
    NiProperty* m_alphaProperty;
    NiProperty* m_shaderProperty;
    unsigned char particleSystemState[0x60];
    float m_lastUpdateTime;
    bool m_lastUpdateControllers;

public:
    virtual void UpdateDownwardPass(NiUpdateData& data, unsigned int flags);
};

// src: PC_PDB_2019 0x141c61560
void NiMeshParticleSystem::UpdateDownwardPass(NiUpdateData& UpdateData, unsigned int)
{
    const unsigned int flags = UpdateData.m_flags;
    if (static_cast<unsigned char>(flags >> 1) & 1) {
        UpdateData.m_flags = flags | (1u << 16);
        return;
    }

    NiTimeController* deferred = nullptr;
    if ((*reinterpret_cast<const unsigned char*>(&UpdateData.m_flags) & 1) != 0) {
        if (m_shaderProperty && m_shaderProperty->m_controllers)
            m_shaderProperty->UpdateControllers(UpdateData);
        if (m_alphaProperty && m_alphaProperty->m_controllers)
            m_alphaProperty->UpdateControllers(UpdateData);

        for (NiTimeController* controller = m_controllers; controller; controller = controller->m_next) {
            const NiRTTI* type = controller->GetRTTI();
            if (type) {
                do {
                    if (type == &NiPSysUpdateCtlr_ms_RTTI) {
                        deferred = controller;
                        break;
                    }
                    type = type->m_base;
                } while (type);
                if (type)
                    continue;
            }
            controller->Update(UpdateData);
        }

        UpdateWorldData(&UpdateData);
        if (deferred)
            deferred->Update(UpdateData);
    } else {
        UpdateWorldData(&UpdateData);
    }

    UpdateWorldBound();
    m_lastUpdateTime = UpdateData.m_time;
    m_lastUpdateControllers = UpdateData.m_updateControllers;
}
}   // namespace ns_NiMeshParticleSystem_UpdateDownwardPass

// @f4 0x141c616a0  gamebryo/corelibs/niparticle/NiMeshParticleSystem.cpp:114
uint64_t NiParticleSystem_UpdateSelectedDownwardPass(uint64_t, uint64_t, uint64_t, uint32_t);

uint32_t NiMeshParticleSystem_UpdateSelectedDownwardPass(uint64_t self, uint64_t UpdateData, uint64_t uFlags)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(UpdateData + 0x10);
    if (!((static_cast<uint8_t>((value1 >> 1)) & 1) == 0)) {
        *reinterpret_cast<uint32_t*>(UpdateData + 0x10) = (value1 | (1u << 16));
        return (value1 >> 1);
    }
    NiParticleSystem_UpdateSelectedDownwardPass(self, UpdateData, uFlags, value1);
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(UpdateData);
    *reinterpret_cast<uint32_t*>(self + 0x1a0) = value3;
    return value3;
}

// @f4 0x141c616f0  gamebryo/corelibs/niparticle/NiMeshParticleSystem.cpp:128
struct ParticleOperation {
    uint32_t count;
    char base[0xc];
    uint32_t flags;

    bool UsesExistingMesh() const { return (flags >> 1) & 1; }
};

struct MeshParticleSystem {
    char base[0x1a0];
    uint32_t meshCount;
};

extern void NiParticleSystem_UpdateRigidDownwardPass(MeshParticleSystem*, ParticleOperation*, void*);

void NiMeshParticleSystem_UpdateRigidDownwardPass(MeshParticleSystem* system, ParticleOperation* operation, void* context)
{
    if (operation->UsesExistingMesh()) {
        operation->flags |= 1u << 16;
        return;
    }

    NiParticleSystem_UpdateRigidDownwardPass(system, operation, context);
    system->meshCount = operation->count;
}

// @f4 0x141c61740  gamebryo/corelibs/niparticle/NiMeshParticleSystem.cpp:143
namespace ns_NiMeshParticleSystem_OnVisible {
struct NiMeshParticleSystem;
struct Type1_160;
class NiNode;

struct NiMeshParticleSystem
{
	char pad00[0x160];
	Type1_160* m_spModelData;
};

struct Type1_160
{
	char pad00[0xb0];
	NiNode* pb0;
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
};

void NiMeshParticleSystem_OnVisible(NiMeshParticleSystem* apThis)
{
	apThis->m_spModelData->pb0->OnVisible();
}
}   // namespace ns_NiMeshParticleSystem_OnVisible

// @f4 0x141c61760  gamebryo/corelibs/niparticle/NiMeshParticleSystem.cpp:153
namespace ns_NiMeshParticleSystem_SetSelectiveUpdateFlags {
uint64_t NiParticleSystem_SetSelectiveUpdateFlags(uint64_t, uint64_t, uint8_t);
typedef uint64_t (*MemberCallback_3a)(uint64_t, uint64_t, uint8_t, uint64_t);

uint64_t NiMeshParticleSystem_SetSelectiveUpdateFlags(uint64_t self, uint64_t bSelectiveUpdate, uint64_t arg3, uint64_t bRigid)
{
    NiParticleSystem_SetSelectiveUpdateFlags(self, bSelectiveUpdate, 1);
    const uint64_t value321 = *reinterpret_cast<const uint64_t*>(self + 0x160);
    const uint64_t value391 = *reinterpret_cast<const uint64_t*>(value321 + 0xb0);
    const uint64_t value521 = *reinterpret_cast<const uint64_t*>(value391);
    (*reinterpret_cast<const MemberCallback_3a*>(value521 + 0x178))(value391, bSelectiveUpdate, 1, bRigid);
    *reinterpret_cast<uint8_t*>(bRigid) = 0;
    const uint64_t value671 = *reinterpret_cast<const uint64_t*>(value321 + 0xb0);
    *reinterpret_cast<uint64_t*>(value671 + 0x108) = (*reinterpret_cast<const uint64_t*>(value671 + 0x108) & 0xffffffffffffffefULL);
    return value671;
}
}   // namespace ns_NiMeshParticleSystem_SetSelectiveUpdateFlags

// @f4 0x141c617d0  gamebryo/corelibs/niparticle/NiMeshParticleSystem.cpp:43
namespace ns_NiMeshParticleSystem_ctor {
struct NiMeshParticleSystem
{
	void** pVtable;
	char pad08[0x198];
	unsigned int m_fTime;
	unsigned char m_bUpdateControllers;
};
extern void* NiMeshParticleSystem_vftable[];
void NiParticleSystem_ctor(NiMeshParticleSystem* apThis);

NiMeshParticleSystem* NiMeshParticleSystem_ctor(NiMeshParticleSystem* apThis)
{
	NiParticleSystem_ctor(apThis);
	apThis->pVtable = NiMeshParticleSystem_vftable;
	apThis->m_fTime = 0;
	apThis->m_bUpdateControllers = 1;
	return apThis;
}
}   // namespace ns_NiMeshParticleSystem_ctor

// @f4 0x141c61810  gamebryo/corelibs/niparticle/NiMeshParticleSystem.cpp:169
namespace ns_NiMeshParticleSystem_UpdateWorldData {
class NiUpdateData;

struct Float3
{
    float x, y, z;
};

class NiParticleSystem
{
public:
    virtual void UpdateWorldData(NiUpdateData* apData);

private:
    char padHead[0x68];
public:
    int    m_n0;
    Float3 m_v1;
    int    m_n1;
    Float3 m_v2;
    int    m_n2;
    Float3 m_v3;
    int    m_n3;
    int    m_n4;
    int    m_n5;
    float  m_kWorld_m_fScale;
private:
    char padTail[0xb0];
};

class NiAVObject
{
public:
    virtual void slot00(); virtual void DeleteThis(); virtual void GetRTTI(); virtual void slot03();
    virtual void slot04(); virtual void IsSwitchNode(); virtual void IsFadeNode(); virtual void IsMultiBoundNode();
    virtual void IsGeometry(); virtual void IsTriStrips(); virtual void IsTriShape(); virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape(); virtual void IsSubIndexTriShape(); virtual void IsNiGeometry(); virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape(); virtual void IsParticlesGeom(); virtual void IsParticleSystem(); virtual void IsLinesGeom();
    virtual void IsLight(); virtual void IsBhkNiCollisionObject(); virtual void IsBhkBlendCollisionObject(); virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint(); virtual void IsbhkNPCollisionObject(); virtual void CreateClone(); virtual void LoadBinary();
    virtual void LinkObject(); virtual void RegisterStreamables(); virtual void SaveBinary(); virtual void IsEqual();
    virtual void ProcessClone(); virtual void PostLinkObject(); virtual void StreamCanSkip(); virtual void GetStreamableRTTI();
    virtual void GetBlockAllocationSize(); virtual void GetGroup(); virtual void SetGroup(); virtual void IsNiControllerManager();
    virtual void UpdateControllers(); virtual void PerformOp(); virtual void AttachProperty(); virtual void SetMaterialNeedsUpdate();
    virtual void SetDefaultMaterialNeedsUpdateFlag(); virtual void SetAppCulled(); virtual void GetObjectByName(); virtual void SetSelectiveUpdateFlags();
    virtual void UpdateDownwardPass(); virtual void UpdateSelectedDownwardPass(); virtual void UpdateRigidDownwardPass(); virtual void UpdateWorldBound();
    virtual void UpdateWorldData(NiUpdateData* apData);

private:
    char padHead[0x28];
public:
    int    m_n0;
    Float3 m_v1;
    int    m_n1;
    Float3 m_v2;
    int    m_n2;
    Float3 m_v3;
    int    m_kLocal_m_Translate_x;
    int    m_kLocal_m_Translate_y;
    int    m_kLocal_m_Translate_z;
    float  m_kLocal_m_fScale;
};

class MeshHolder
{
private:
    char padHead[0xb0];
public:
    NiAVObject* m_pkMesh;
};

class NiMeshParticleSystem : public NiParticleSystem
{
protected:
    // src: PC_PDB_2019 0x141c61810
    virtual void UpdateWorldData(NiUpdateData* apData);

private:
    MeshHolder* m_pkHolder;
    char padMid[0x40];
    float m_fTime;
    bool  m_bUpdateControllers;
    char padEnd[0xb];
};

void NiMeshParticleSystem::UpdateWorldData(NiUpdateData* apData)
{
    NiParticleSystem::UpdateWorldData(apData);

    MeshHolder* pkHolder = m_pkHolder;
    NiAVObject* pkMesh = pkHolder->m_pkMesh;

    {
        const int n0 = m_n0;
        const float z1 = m_v1.z * 1.0f;
        const float y1 = m_v1.y * 1.0f;
        const float x1 = m_v1.x * 1.0f;

        pkMesh->m_n0 = n0;
        pkMesh->m_v1.x = x1 * 1.0f;
        pkMesh->m_v1.y = y1 * 1.0f;
        pkMesh->m_v1.z = z1 * 1.0f;
    }

    {
        const int n1 = m_n1;
        const float x2 = m_v2.x * 1.0f;
        const float y2 = m_v2.y * 1.0f;
        const float z2 = m_v2.z * 1.0f;

        pkMesh->m_n1 = n1;
        pkMesh->m_v2.x = x2 * 1.0f;
        pkMesh->m_v2.y = y2 * 1.0f;
        pkMesh->m_v2.z = z2 * 1.0f;
    }

    {
        const int n2 = m_n2;
        const float x3 = m_v3.x * 1.0f;
        const float y3 = m_v3.y * 1.0f;
        const float z3 = m_v3.z * 1.0f;

        pkMesh->m_n2 = n2;
        pkMesh->m_v3.x = x3 * 1.0f;
        pkMesh->m_v3.y = y3 * 1.0f;
        pkMesh->m_v3.z = z3 * 1.0f;
    }

    pkMesh->m_kLocal_m_Translate_x = m_n3;
    pkMesh->m_kLocal_m_Translate_y = m_n4;
    pkMesh->m_kLocal_m_Translate_z = m_n5;
    _mm_store_ss(&pkMesh->m_kLocal_m_fScale, _mm_and_ps(_mm_load_ss(&m_kWorld_m_fScale),
        _mm_castsi128_ps(_mm_set1_epi32(0x7fffffff))));

    pkHolder->m_pkMesh->UpdateWorldData(apData);
}
}   // namespace ns_NiMeshParticleSystem_UpdateWorldData

// @f4 0x141c61920  gamebryo/corelibs/niparticle/NiMeshParticleSystem.cpp:188
uint64_t BSGeometry_UpdateWorldBound();

float NiMeshParticleSystem_UpdateWorldBound(uint64_t self)
{
    BSGeometry_UpdateWorldBound();
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(self + 0x160);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(value2 + 0xb0);
    const uint32_t value4 = *reinterpret_cast<const uint32_t*>(value3 + 0xb0);
    const float value5 = *reinterpret_cast<const float*>(value3 + 0xbc);
    *reinterpret_cast<uint32_t*>(self + 0xb0) = value4;
    const uint32_t value7 = *reinterpret_cast<const uint32_t*>(value3 + 0xb4);
    *reinterpret_cast<uint32_t*>(self + 0xb4) = value7;
    const uint32_t value9 = *reinterpret_cast<const uint32_t*>(value3 + 0xb8);
    *reinterpret_cast<uint32_t*>(self + 0xb8) = value9;
    *reinterpret_cast<float*>(self + 0xbc) = value5;
    return value5;
}

// @f4 0x141c61980  gamebryo/corelibs/niparticle/NiMeshParticleSystem.cpp:222
// Same code as 0x14019c020 (matched). Original name unknown.
void NiMeshParticleSystem_CreateObject();

void CreateNS_NiMeshParticleSystem_Create(void)
{
    NiMeshParticleSystem_CreateObject();
    return;
}

// @f4 0x141c61990
namespace ns_NiMeshParticleSystem_dtor {
// NiMeshParticleSystem_dtor: runs NiTPointerListBase_RemoveAll_NiPSysModifier on its part at +0x170, then NiParticles_dtor on itself.
// src: reasoned (name unknown)
struct Inner {
    uint64_t unk00;  // 00

    void NiTPointerListBase_RemoveAll_NiPSysModifier();
};

struct NiMeshParticleSystem {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t m_kName;  // 10
    uint64_t m_spControllers;  // 18
    uint64_t pExtra;  // 20
    uint64_t m_pkParent;  // 28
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
    uint64_t m_spCollisionObject;  // 100
    uint64_t m_uFlags;  // 108
    uint64_t uiUserData;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t spSkinInstance;  // 140
    uint64_t pRendererData;  // 148
    uint64_t uiVertexDesc;  // 150
    uint64_t unk158;  // 158
    uint64_t m_spModelData;  // 160
    uint64_t unk168;  // 168
    Inner part;  // 170

    void NiParticles_dtor();
    void NiMeshParticleSystem_dtor();
};

void NiMeshParticleSystem::NiMeshParticleSystem_dtor()
{
    part.NiTPointerListBase_RemoveAll_NiPSysModifier();
    NiParticles_dtor();
}
}   // namespace ns_NiMeshParticleSystem_dtor

// @f4 0x141c619c0
namespace ns_NiMeshParticleSystem_scalar_deleting_dtor {
struct NiMeshParticleSystem;

struct NiMeshParticleSystem
{
    uint8_t pad0[0x170];
    unsigned char m170; // +0x170
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_Deallocate(void*, void*, unsigned char);
void* MemoryManager_UpdateInitState(void*, void*);
void* NiParticles_dtor(void*);
void* NiTPointerListBase_RemoveAll_NiPSysModifier(void*, int);

void* NiMeshParticleSystem_scalar_deleting_dtor(NiMeshParticleSystem* apArg1, int apArg2)
{
    NiTPointerListBase_RemoveAll_NiPSysModifier(&apArg1->m170, apArg2);
    NiParticles_dtor(apArg1);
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
}   // namespace ns_NiMeshParticleSystem_scalar_deleting_dtor

// @f4 0x141c61a40  gamebryo/corelibs/niparticle/NiMeshParticleSystem.h:24
namespace ns_NiMeshParticleSystem_GetRTTI {
extern const NiRTTI NiMeshParticleSystem_ms_RTTI;

class NiMeshParticleSystem {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiMeshParticleSystem::GetRTTI() const
{
    return &NiMeshParticleSystem_ms_RTTI;
}
}   // namespace ns_NiMeshParticleSystem_GetRTTI

// @f4 0x142af2660  gamebryo/corelibs/niparticle/NiMeshParticleSystem.cpp:28
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiMeshParticleSystem_ms_RTTI;
extern TypeInfo NiParticleSystem_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiMeshParticleSystem type by name.  src: STRING "NiMeshParticleSystem"
void init_NiMeshParticleSystem_ms_RTTI()
{
    NiRTTI_ctor(&NiMeshParticleSystem_ms_RTTI, "NiMeshParticleSystem", &NiParticleSystem_ms_RTTI);
}
