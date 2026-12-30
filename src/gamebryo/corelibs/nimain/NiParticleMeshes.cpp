// Functions of gamebryo/corelibs/nimain/NiParticleMeshes in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include <emmintrin.h>
#include <new>
#include <string.h>
#include <intrin.h>
#include "MemoryManager.h"
#include "types/NiCloningProcess.h"
#include "types/NiRTTI.h"

// @f4 0x141bd40b0  gamebryo/corelibs/nimain/NiParticleMeshes.cpp:128
namespace ns_NiParticleMeshes_CreateClone {
extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;


enum MEM_CONTEXT : int { kCamera = 0x3b };
extern __declspec(thread) MEM_CONTEXT etMemContextS;

class AutoMemContext
{
public:
    explicit AutoMemContext(MEM_CONTEXT context) : previousContext(etMemContextS) { etMemContextS = context; }
    MEM_CONTEXT previousContext;
};

class NiObject : public NiRefObject
{
public:
    static void* operator new(size_t size) throw()
    {
        return MemoryManager::Instance().Allocate(size, 16, true);
    }
    static void operator delete(void* memory)
    {
        MemoryManager::Instance().Deallocate(memory, true);
    }
};


class NiParticles : public NiObject
{
protected:
    __declspec(nothrow) NiParticles();

public:
    void CopyMembers(NiParticles* clone, NiCloningProcess& kCloning);

protected:
    char particlesData[352];
};

struct TimeBase
{
    float m_fTime;
};

class NiParticleMeshes : public NiParticles, public TimeBase
{
public:
    NiParticleMeshes() : m_bUpdateControllers(true) { m_fTime = 0.0f; }
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);
    bool m_bUpdateControllers;
    char tailPad[8];
};

// src: PC_PDB_2019 0x141bd40b0
NiObject* NiParticleMeshes::CreateClone(NiCloningProcess& kCloning)
{
    AutoMemContext context(kCamera);
    NiParticleMeshes* clone = new NiParticleMeshes;
    CopyMembers(clone, kCloning);
    etMemContextS = context.previousContext;
    return clone;
}
}   // namespace ns_NiParticleMeshes_CreateClone

// @f4 0x141bd41a0  gamebryo/corelibs/nimain/NiParticleMeshes.cpp:143
void NiParticles_LoadBinary();

void NiParticleMeshes_LoadBinary(void)
{
    NiParticles_LoadBinary();
    return;
}

// @f4 0x141bd41b0  gamebryo/corelibs/nimain/NiParticleMeshes.cpp:148
void NiParticles_LinkObject();

void NiParticleMeshes_LinkObject(void)
{
    NiParticles_LinkObject();
    return;
}

// @f4 0x141bd41c0  gamebryo/corelibs/nimain/NiParticleMeshes.cpp:153
void NiParticles_RegisterStreamables();

void NiParticleMeshes_RegisterStreamables(void)
{
    NiParticles_RegisterStreamables();
    return;
}

// @f4 0x141bd41d0  gamebryo/corelibs/nimain/NiParticleMeshes.cpp:158
void NiParticles_SaveBinary();

void NiParticleMeshes_SaveBinary(void)
{
    NiParticles_SaveBinary();
    return;
}

// @f4 0x141bd41e0  gamebryo/corelibs/nimain/NiParticleMeshes.cpp:163
void NiParticles_IsEqual();

void NiParticleMeshes_IsEqual(void)
{
    NiParticles_IsEqual();
    return;
}

// @f4 0x141bd42b0  gamebryo/corelibs/nimain/NiParticleMeshes.cpp:24
namespace ns_NiParticleMeshes_ctor_NiParticleMeshesData {
extern "C" void NiParticles_ctor_NiParticlesData(void* self);
extern "C" void* NiParticleMeshes_vftable;

struct NiParticleMeshes {
    void* vtable;
    uint8_t unk08[0x168];
    uint32_t m_fTime;
    uint8_t m_bUpdateControllers;
};

extern "C" NiParticleMeshes* NiParticleMeshes_ctor_NiParticleMeshesData(NiParticleMeshes* self)
{
    NiParticles_ctor_NiParticlesData(self);
    self->vtable = &NiParticleMeshes_vftable;
    self->m_bUpdateControllers = 1;
    self->m_fTime = 0;
    return self;
}
}   // namespace ns_NiParticleMeshes_ctor_NiParticleMeshesData

// @f4 0x141bd42f0  gamebryo/corelibs/nimain/NiParticleMeshes.cpp:68
extern "C" void BSGeometry_UpdateDownwardPass(void* rcx, void* rdx);

struct TargetData {
    uint8_t unk00[0x10];
    uint8_t flag;
};

void NiParticleMeshes_UpdateDownwardPass(void* rcx, void* rdx) {
    uint32_t* field_170 = (uint32_t*)((uint8_t*)rcx + 0x170);
    uint32_t val_rdx = *(uint32_t*)rdx;
    *field_170 = val_rdx;

    uint8_t* field_174 = (uint8_t*)((uint8_t*)rcx + 0x174);
    TargetData* data_rdx = (TargetData*)rdx;
    *field_174 = data_rdx->flag & 1;

    BSGeometry_UpdateDownwardPass(rcx, rdx);
}

// @f4 0x141bd4310  gamebryo/corelibs/nimain/NiParticleMeshes.cpp:79
void BSGeometry_UpdateSelectedDownwardPass();

struct Mesh
{
    uint8_t unknown000[0x170];
    uint32_t flags;
};

void NiParticleMeshes_UpdateSelectedDownwardPass(Mesh* object, const uint32_t& flags)
{
    object->flags = flags;
    BSGeometry_UpdateSelectedDownwardPass();
}

// @f4 0x141bd4330  gamebryo/corelibs/nimain/NiParticleMeshes.cpp:90
void BSGeometry_UpdateRigidDownwardPass(void *object);

void NiParticleMeshes_UpdateRigidDownwardPass(void *object, const uint32_t *source) {
  uint32_t value = *source;
  *reinterpret_cast<uint32_t *>(static_cast<char *>(object) + 0x170) = value;
  BSGeometry_UpdateRigidDownwardPass(object);
}

// @f4 0x141bd4350  gamebryo/corelibs/nimain/NiParticleMeshes.cpp:41
namespace ns_NiParticleMeshes_UpdateWorldData {
// src: PC_PDB_2019 0x141bd4350
// NiParticleMeshes::UpdateWorldData(NiUpdateData* apData)

class NiUpdateData;

// BSGeometry's update is the base call this override forwards to.
class BSGeometry
{
public:
    virtual void UpdateWorldData(NiUpdateData* apData);
};

class NiParticleMeshesData;

// The object each particle mesh keeps at +0x90 holds a per-frame state block and
// refreshes it through a virtual at vtable slot 48.
class NiNode
{
public:
    virtual void vtbl0() = 0;
    virtual void vtbl1() = 0;
    virtual void vtbl2() = 0;
    virtual void vtbl3() = 0;
    virtual void vtbl4() = 0;
    virtual void vtbl5() = 0;
    virtual void vtbl6() = 0;
    virtual void vtbl7() = 0;
    virtual void vtbl8() = 0;
    virtual void vtbl9() = 0;
    virtual void vtbl10() = 0;
    virtual void vtbl11() = 0;
    virtual void vtbl12() = 0;
    virtual void vtbl13() = 0;
    virtual void vtbl14() = 0;
    virtual void vtbl15() = 0;
    virtual void vtbl16() = 0;
    virtual void vtbl17() = 0;
    virtual void vtbl18() = 0;
    virtual void vtbl19() = 0;
    virtual void vtbl20() = 0;
    virtual void vtbl21() = 0;
    virtual void vtbl22() = 0;
    virtual void vtbl23() = 0;
    virtual void vtbl24() = 0;
    virtual void vtbl25() = 0;
    virtual void vtbl26() = 0;
    virtual void vtbl27() = 0;
    virtual void vtbl28() = 0;
    virtual void vtbl29() = 0;
    virtual void vtbl30() = 0;
    virtual void vtbl31() = 0;
    virtual void vtbl32() = 0;
    virtual void vtbl33() = 0;
    virtual void vtbl34() = 0;
    virtual void vtbl35() = 0;
    virtual void vtbl36() = 0;
    virtual void vtbl37() = 0;
    virtual void vtbl38() = 0;
    virtual void vtbl39() = 0;
    virtual void vtbl40() = 0;
    virtual void vtbl41() = 0;
    virtual void vtbl42() = 0;
    virtual void vtbl43() = 0;
    virtual void vtbl44() = 0;
    virtual void vtbl45() = 0;
    virtual void vtbl46() = 0;
    virtual void vtbl47() = 0;

    virtual void UpdateData(NiUpdateData* apData, unsigned int uiFlags);  // 48

    void* pad8[5];      // 0x08
    int   iState0;      // 0x30
    float fState0x;     // 0x34
    float fState0y;     // 0x38
    float fState0z;     // 0x3c
    int   iState1;      // 0x40
    float fState1x;     // 0x44
    float fState1y;     // 0x48
    float fState1z;     // 0x4c
    int   iState2;      // 0x50
    float fState2x;     // 0x54
    float fState2y;     // 0x58
    float fState2z;     // 0x5c
    int   m_kLocal_m_Translate_x;      // 0x60
    int   m_kLocal_m_Translate_y;      // 0x64
    int   m_kLocal_m_Translate_z;      // 0x68
    float m_kLocal_m_fScale;   // 0x6c
};

class NiParticleMeshesData
{
public:
    void UpdateParticles();

    void*  pad0[0x12];
    NiNode* m_pRendererData;  // 0x90
};

class NiParticleMeshes
{
public:
    virtual void UpdateWorldData(NiUpdateData* apData);

    void* padBase[0x0d];      // 0x08
    int   iAccum0;            // 0x70
    float fAccum0x;           // 0x74
    float fAccum0y;           // 0x78
    float fAccum0z;           // 0x7c
    int   iAccum1;            // 0x80
    float fAccum1x;           // 0x84
    float fAccum1y;           // 0x88
    float fAccum1z;           // 0x8c
    int   iAccum2;            // 0x90
    float fAccum2x;           // 0x94
    float fAccum2y;           // 0x98
    float fAccum2z;           // 0x9c
    int   iAccum3;            // 0xa0
    int   iAccum4;            // 0xa4
    int   iAccum5;            // 0xa8
    float fAccumMagnitude;    // 0xac
    void* padTail[0x16];      // 0xb0
    NiParticleMeshesData* m_spData;  // 0x160
};

void NiParticleMeshes::UpdateWorldData(NiUpdateData* apData)
{
    ((BSGeometry*)this)->BSGeometry::UpdateWorldData(apData);

    if (!apData)
        return;

    NiParticleMeshesData* pData = m_spData;
    pData->UpdateParticles();
    NiNode* pRenderer = pData->m_pRendererData;

    float f0z = fAccum0z, f0y = fAccum0y, f0x = fAccum0x;
    pRenderer->iState0 = iAccum0;
    pRenderer->fState0x = f0x;
    pRenderer->fState0y = f0y;
    pRenderer->fState0z = f0z;

    float f1x = fAccum1x, f1y = fAccum1y, f1z = fAccum1z;
    pRenderer->iState1 = iAccum1;
    pRenderer->fState1x = f1x;
    pRenderer->fState1y = f1y;
    pRenderer->fState1z = f1z;

    float f2x = fAccum2x, f2y = fAccum2y, f2z = fAccum2z;
    pRenderer->iState2 = iAccum2;
    pRenderer->fState2x = f2x;
    pRenderer->fState2y = f2y;
    pRenderer->fState2z = f2z;

    pRenderer->m_kLocal_m_Translate_x = iAccum3;
    pRenderer->m_kLocal_m_Translate_y = iAccum4;
    pRenderer->m_kLocal_m_Translate_z = iAccum5;

    float fMag = _mm_cvtss_f32(
        _mm_and_ps(_mm_load_ss(&fAccumMagnitude),
                   _mm_castsi128_ps(_mm_set1_epi32(0x7fffffff))));
    pRenderer->m_kLocal_m_fScale = fMag;
    pRenderer->UpdateData(apData, 0);
}
}   // namespace ns_NiParticleMeshes_UpdateWorldData

// @f4 0x141bd4470  gamebryo/corelibs/nimain/NiParticleMeshes.cpp:118
namespace ns_NiParticleMeshes_OnVisible {
class NiNode {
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
    virtual void* OnVisible(void* a, void* b);
};

struct Inner {
    char unk00[0x90];
    NiNode* target;  // 90
};

struct NiParticleMeshes {
    char unk000[0x160];
    Inner* m_spModelData;  // 160
};

// src: reasoned; forwards both arguments to slot 57 of the inner target. Name unknown.
void* NiParticleMeshes_OnVisible(const NiParticleMeshes* object, void* kCuller, void* b)
{
    return object->m_spModelData->target->OnVisible(kCuller, b);
}
}   // namespace ns_NiParticleMeshes_OnVisible

// @f4 0x141bd4490  gamebryo/corelibs/nimain/NiParticleMeshes.cpp:102
struct Object;
struct Type1_160;
class Type2_90;
struct Arg3;

struct Object
{
	char pad00[0x160];
	Type1_160* p160;
};

struct Type1_160
{
	char pad00[0x90];
	Type2_90* p90;
};

class Type2_90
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
	virtual void V30();
	virtual void V31();
	virtual void V32();
	virtual void V33();
	virtual void V34();
	virtual void V35();
	virtual void V36();
	virtual void V37();
	virtual void V38();
	virtual void V39();
	virtual void V40();
	virtual void V41();
	virtual void V42();
	virtual void V43();
	virtual void V44();
	virtual void V45();
	virtual void V46();
	virtual unsigned __int64 V47(unsigned __int64, unsigned char, Arg3*);
	char pad08[0x100];
	unsigned __int64 u108;
};

struct Arg3
{
	unsigned char u0;
};

void BSGeometry_SetSelectiveUpdateFlags(Object*, unsigned __int64, unsigned char);

void NiParticleMeshes_SetSelectiveUpdateFlags(Object* apThis, unsigned __int64 auiArg1, void*, Arg3* apArg3)
{
	BSGeometry_SetSelectiveUpdateFlags(apThis, auiArg1, 1);
	Type2_90* p902 = apThis->p160->p90;
	unsigned __int64 r1 = p902->V47(auiArg1, 1, apArg3);
	unsigned __int64 v1 = r1;
	apArg3->u0 = 0;
	p902->u108 = p902->u108 & 0xffffffffffffffef;
}

// @f4 0x141bd4500  gamebryo/corelibs/nimain/NiParticleMeshes.cpp:32
namespace ns_NiParticleMeshes_ctor {
extern "C" void NiParticles_ctor(void* self);
extern "C" void* NiParticleMeshes_vftable;

struct NiParticleMeshes {
    void* vtable;
    uint8_t unk08[0x168];
    uint32_t m_fTime;
    uint8_t m_bUpdateControllers;
};

extern "C" NiParticleMeshes* NiParticleMeshes_ctor(NiParticleMeshes* self)
{
    NiParticles_ctor(self);
    self->vtable = &NiParticleMeshes_vftable;
    self->m_bUpdateControllers = 1;
    self->m_fTime = 0;
    return self;
}
}   // namespace ns_NiParticleMeshes_ctor

// @f4 0x141bd4560
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, unsigned char);
void MemoryManager_UpdateInitState(void*, void*);
void NiParticles_dtor(void*, int);

void* NiParticleMeshes_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    NiParticles_dtor(apArg1, apArg2);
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

// @f4 0x141bd45d0  gamebryo/corelibs/nimain/NiParticleMeshes.h:26
namespace ns_NiParticleMeshes_GetRTTI {
extern const NiRTTI NiParticleMeshes_ms_RTTI;

class NiParticleMeshes {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiParticleMeshes::GetRTTI() const
{
    return &NiParticleMeshes_ms_RTTI;
}
}   // namespace ns_NiParticleMeshes_GetRTTI

// @f4 0x141bd45e0  gamebryo/corelibs/nimain/nismartpointer.h:191
__int64 NiPointer_NiParticlesData_getPtr(const __int64* value)
{
    return *value;
}

// @f4 0x142af0050  gamebryo/corelibs/nimain/NiParticleMeshes.cpp:19
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiParticleMeshes_ms_RTTI;
extern TypeInfo NiParticles_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiParticleMeshes type by name.  src: STRING "NiParticleMeshes"
void init_NiParticleMeshes_ms_RTTI()
{
    NiRTTI_ctor(&NiParticleMeshes_ms_RTTI, "NiParticleMeshes", &NiParticles_ms_RTTI);
}
