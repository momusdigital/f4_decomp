// Functions of gamebryo/corelibs/nianimation/NiBlendQuaternionInterpolator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <stdint.h>
#include <intrin.h>
#include "types/NiInterpolator.h"

// @f4 0x141c32b60  gamebryo/corelibs/nianimation/NiBlendQuaternionInterpolator.cpp:170
namespace ns_NiBlendQuaternionInterpolator_CreateClone {
struct NiQuaternion {
    float r, g, b, a;
};

extern "C" {
extern __declspec(thread) uint32_t etMemContextS;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern void* NiBlendQuaternionInterpolator_vftable[];
extern NiQuaternion NiInterpolator_INVALID_QUATERNION;
void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
void* __fastcall MemoryManager_Allocate(void* mgr, uint64_t size, uint32_t align, bool aligned);
void NiBlendInterpolator_ctor(void* mem);
void NiBlendInterpolator_CopyMembers(void* self, void* dst, void* arg);
}

struct TlsGuard {
    uint32_t prev;
    TlsGuard(uint32_t v) : prev(etMemContextS) { etMemContextS = v; }
    ~TlsGuard() { etMemContextS = prev; }
};

struct NiBlendQuaternionInterpolator {
    void* vtbl;
    uint8_t pad08[0x40];
    NiQuaternion m_kQuaternionValue;
    NiBlendQuaternionInterpolator() {
        NiBlendInterpolator_ctor(this);
        vtbl = NiBlendQuaternionInterpolator_vftable;
        m_kQuaternionValue = NiInterpolator_INVALID_QUATERNION;
    }
};

// Clones the NiObject instance under TLS category 0x74 and copies its color field.
// src: PC_PDB_2019 0x141c32b60
NiBlendQuaternionInterpolator* CreateClone(NiBlendQuaternionInterpolator* self, void* kCloning) {
    TlsGuard guard(0x74);
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* mem = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x58, 0, false);
    NiBlendQuaternionInterpolator* obj = mem ? new (mem) NiBlendQuaternionInterpolator() : 0;
    NiBlendInterpolator_CopyMembers(self, obj, kCloning);
    obj->m_kQuaternionValue = self->m_kQuaternionValue;
    return obj;
}
}   // namespace ns_NiBlendQuaternionInterpolator_CreateClone

// @f4 0x141c32c70  gamebryo/corelibs/nianimation/NiBlendQuaternionInterpolator.cpp:174
namespace ns_NiBlendQuaternionInterpolator_CopyMembers {
struct NiBlendQuaternionInterpolator {
    unsigned char baseState[0x48];
    float m_kQuaternionValue_m_fW;
    float m_kQuaternionValue_m_fX;
    float m_kQuaternionValue_m_fY;
    float m_kQuaternionValue_m_fZ;
    void CopyMembers(NiBlendQuaternionInterpolator* destination) const;
};

extern "C" void NiBlendInterpolator_CopyMembers(const NiBlendQuaternionInterpolator*, NiBlendQuaternionInterpolator*);

void NiBlendQuaternionInterpolator::CopyMembers(NiBlendQuaternionInterpolator* pkDest) const
{
    NiBlendInterpolator_CopyMembers(this, pkDest);
    pkDest->m_kQuaternionValue_m_fW = m_kQuaternionValue_m_fW;
    pkDest->m_kQuaternionValue_m_fX = m_kQuaternionValue_m_fX;
    pkDest->m_kQuaternionValue_m_fY = m_kQuaternionValue_m_fY;
    pkDest->m_kQuaternionValue_m_fZ = m_kQuaternionValue_m_fZ;
}
}   // namespace ns_NiBlendQuaternionInterpolator_CopyMembers

// @f4 0x141c32cb0  gamebryo/corelibs/nianimation/NiBlendQuaternionInterpolator.cpp:188
namespace ns_NiBlendQuaternionInterpolator_LoadBinary {
struct Stream;

struct NiQuaternion
{
    void NiQuaternion_LoadBinary(Stream* stream) throw();
};

class NiBlendQuaternionInterpolator
{
public:
    void LoadBinary(Stream* stream) throw();
    void NiBlendInterpolator_LoadBinary(Stream* stream) throw();

    char pad[0x48];
    NiQuaternion member;    // 0x48
};

void NiBlendQuaternionInterpolator::LoadBinary(Stream* kStream) throw()
{
    NiBlendInterpolator_LoadBinary(kStream);
    member.NiQuaternion_LoadBinary(kStream);
}
}   // namespace ns_NiBlendQuaternionInterpolator_LoadBinary

// @f4 0x141c32cf0  gamebryo/corelibs/nianimation/NiBlendQuaternionInterpolator.cpp:195
void NiBlendInterpolator_LinkObject();

void NiBlendQuaternionInterpolator_LinkObject(void)
{
    NiBlendInterpolator_LinkObject();
    return;
}

// @f4 0x141c32d00  gamebryo/corelibs/nianimation/NiBlendQuaternionInterpolator.cpp:200
void NiBlendInterpolator_RegisterStreamables();

void NiBlendQuaternionInterpolator_RegisterStreamables(void)
{
    NiBlendInterpolator_RegisterStreamables();
    return;
}

// @f4 0x141c32d10  gamebryo/corelibs/nianimation/NiBlendQuaternionInterpolator.cpp:205
extern "C" {
    void NiBlendInterpolator_SaveBinary(void* param1, void* param2);
    void NiQuaternion_SaveBinary(void* param1, void* param2);
}

void NiBlendQuaternionInterpolator_SaveBinary(void* self, void* kStream) {
    void* rbx = self;
    void* rdi = kStream;

    NiBlendInterpolator_SaveBinary(rbx, rdi);

    void* arg_rcx = (uint8_t*)rbx + 0x48;
    void* arg_rdx = rdi;

    NiQuaternion_SaveBinary(arg_rcx, arg_rdx);
}

// @f4 0x141c32e90  gamebryo/corelibs/nianimation/NiBlendQuaternionInterpolator.cpp:27
namespace ns_NiBlendQuaternionInterpolator_ctor_bool {
extern "C" void NiBlendInterpolator_ctor_bool(void* self);
extern "C" void* NiBlendQuaternionInterpolator_vftable;
extern "C" uint32_t NiInterpolator_INVALID_QUATERNION;
extern "C" uint32_t NiInterpolator_INVALID_QUATERNION_m_fX;
extern "C" uint32_t NiInterpolator_INVALID_QUATERNION_m_fY;
extern "C" uint32_t NiInterpolator_INVALID_QUATERNION_m_fZ;

struct NiBlendQuaternionInterpolator {
    void* vtable;
    uint64_t unk08[8];
    uint32_t m_kQuaternionValue_m_fW;
    uint32_t m_kQuaternionValue_m_fX;
    uint32_t m_kQuaternionValue_m_fY;
    uint32_t m_kQuaternionValue_m_fZ;
};

extern "C" NiBlendQuaternionInterpolator* NiBlendQuaternionInterpolator_ctor_bool(NiBlendQuaternionInterpolator* self)
{
    NiBlendInterpolator_ctor_bool(self);
    self->vtable = &NiBlendQuaternionInterpolator_vftable;
    self->m_kQuaternionValue_m_fW = NiInterpolator_INVALID_QUATERNION;
    self->m_kQuaternionValue_m_fX = NiInterpolator_INVALID_QUATERNION_m_fX;
    self->m_kQuaternionValue_m_fY = NiInterpolator_INVALID_QUATERNION_m_fY;
    self->m_kQuaternionValue_m_fZ = NiInterpolator_INVALID_QUATERNION_m_fZ;
    return self;
}
}   // namespace ns_NiBlendQuaternionInterpolator_ctor_bool

// @f4 0x141c32ee0  gamebryo/corelibs/nianimation/NiBlendQuaternionInterpolator.cpp:145
class NiObjectNET;
struct NiQuaternion;

// src: RTTI (.?AVNiBlendQuaternionInterpolator@@, a NiBlendInterpolator); fields from this function, names from the modding community (Gamebryo)
struct NiBlendQuaternionInterpolatorUpdateView {
    void* vtable;
    void* unk08;
    float lastTime;          // 10
    uint16_t unk14;
    uint16_t unk16;
    uint16_t unk18;
    uint8_t interpCount;     // 1A
};

bool NiBlendQuaternionInterpolator_StoreSingleValue(NiBlendQuaternionInterpolatorUpdateView* interpolator, float time, NiObjectNET* target, NiQuaternion& value);  // StoreSingleValue
void NiBlendInterpolator_ComputeNormalizedWeights(NiBlendQuaternionInterpolatorUpdateView* interpolator);                                                  // NiBlendInterpolator::ComputeNormalizedWeights
bool NiBlendQuaternionInterpolator_BlendValues(NiBlendQuaternionInterpolatorUpdateView* interpolator, float time, NiObjectNET* target, NiQuaternion& value);  // BlendValues

// src: modding community (NiInterpolator::Update, slot 43, overridden by NiBlendQuaternionInterpolator) and RTTI. One interpolator
// stores its value directly; several are weighted and blended; the time is remembered either way.
bool Update(NiBlendQuaternionInterpolatorUpdateView* interpolator, float time, NiObjectNET* target, NiQuaternion& value)
{
    bool result = false;
    if (interpolator->interpCount == 1) {
        result = NiBlendQuaternionInterpolator_StoreSingleValue(interpolator, time, target, value);
    } else if (interpolator->interpCount > 0) {
        NiBlendInterpolator_ComputeNormalizedWeights(interpolator);
        result = NiBlendQuaternionInterpolator_BlendValues(interpolator, time, target, value);
    }
    interpolator->lastTime = time;
    return result;
}

// @f4 0x141c32f60  gamebryo/corelibs/nianimation/NiBlendQuaternionInterpolator.cpp:36
class NiBlendQuaternionInterpolator;

bool NiBlendQuaternionInterpolator_IsQuaternionValueSupported(const NiBlendQuaternionInterpolator*)
{
    return true;
}

// @f4 0x141c32f70  gamebryo/corelibs/nianimation/NiBlendQuaternionInterpolator.cpp:32
namespace ns_NiBlendQuaternionInterpolator_ctor {
extern "C" void NiBlendInterpolator_ctor(void* self);
extern "C" void* NiBlendQuaternionInterpolator_vftable;
extern "C" uint32_t NiInterpolator_INVALID_QUATERNION;
extern "C" uint32_t NiInterpolator_INVALID_QUATERNION_m_fX;
extern "C" uint32_t NiInterpolator_INVALID_QUATERNION_m_fY;
extern "C" uint32_t NiInterpolator_INVALID_QUATERNION_m_fZ;

struct NiBlendQuaternionInterpolator {
    void* vtable;
    uint64_t unk08[8];
    uint32_t m_kQuaternionValue_m_fW;
    uint32_t m_kQuaternionValue_m_fX;
    uint32_t m_kQuaternionValue_m_fY;
    uint32_t m_kQuaternionValue_m_fZ;
};

extern "C" NiBlendQuaternionInterpolator* NiBlendQuaternionInterpolator_ctor(NiBlendQuaternionInterpolator* self)
{
    NiBlendInterpolator_ctor(self);
    self->vtable = &NiBlendQuaternionInterpolator_vftable;
    self->m_kQuaternionValue_m_fW = NiInterpolator_INVALID_QUATERNION;
    self->m_kQuaternionValue_m_fX = NiInterpolator_INVALID_QUATERNION_m_fX;
    self->m_kQuaternionValue_m_fY = NiInterpolator_INVALID_QUATERNION_m_fY;
    self->m_kQuaternionValue_m_fZ = NiInterpolator_INVALID_QUATERNION_m_fZ;
    return self;
}
}   // namespace ns_NiBlendQuaternionInterpolator_ctor

// @f4 0x141c32fc0  gamebryo/corelibs/nianimation/NiBlendQuaternionInterpolator.cpp:42
namespace ns_NiBlendQuaternionInterpolator_InterpolatorIsCorrectType {

struct NiBlendQuaternionInterpolator {
    uint64_t unk00;  // 00

    void NiBlendQuaternionInterpolator_InterpolatorIsCorrectType(NiInterpolator* a_object);
};

void NiBlendQuaternionInterpolator::NiBlendQuaternionInterpolator_InterpolatorIsCorrectType(NiInterpolator* pkInterpolator)
{
    pkInterpolator->IsQuaternionValueSupported();
}
}   // namespace ns_NiBlendQuaternionInterpolator_InterpolatorIsCorrectType

// @f4 0x141c33420  gamebryo/corelibs/nianimation/NiBlendQuaternionInterpolator.cpp:184
// Same code as 0x14019c020 (matched). Original name unknown.
void NiBlendQuaternionInterpolator_CreateObject();

void CreateNS_NiBlendQuaternionInterpolator_Create(void)
{
    NiBlendQuaternionInterpolator_CreateObject();
    return;
}

// @f4 0x141c33440
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NiBlendInterpolator_dtor(void*, int);

void* NiBlendQuaternionInterpolator_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    NiBlendInterpolator_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}

// @f4 0x141c334a0  gamebryo/corelibs/nianimation/NiBlendQuaternionInterpolator.h:28
namespace ns_NiBlendQuaternionInterpolator_GetRTTI {
struct NiRTTI;
extern const NiRTTI NiBlendQuaternionInterpolator_ms_RTTI;

class NiBlendQuaternionInterpolator {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiBlendQuaternionInterpolator::GetRTTI() const
{
    return &NiBlendQuaternionInterpolator_ms_RTTI;
}
}   // namespace ns_NiBlendQuaternionInterpolator_GetRTTI

// @f4 0x141c334b0  gamebryo/corelibs/nianimation/NiBlendQuaternionInterpolator.h:44
void NiInterpolator_Update();

void NiBlendQuaternionInterpolator_Update(void)
{
    NiInterpolator_Update();
    return;
}

// @f4 0x141c334c0  gamebryo/corelibs/nianimation/NiBlendQuaternionInterpolator.h:46
void NiInterpolator_Update_NiColorA();

void NiBlendQuaternionInterpolator_Update_NiColorA(void)
{
    NiInterpolator_Update_NiColorA();
    return;
}

// @f4 0x141c334d0  gamebryo/corelibs/nianimation/NiBlendQuaternionInterpolator.h:45
void NiInterpolator_Update_NiPoint3();

void NiBlendQuaternionInterpolator_Update_NiPoint3(void)
{
    NiInterpolator_Update_NiPoint3();
    return;
}

// @f4 0x141c334e0  gamebryo/corelibs/nianimation/NiBlendQuaternionInterpolator.h:47
void NiInterpolator_Update_NiQuatTransform();

void NiBlendQuaternionInterpolator_Update_NiQuatTransform(void)
{
    NiInterpolator_Update_NiQuatTransform();
    return;
}

// @f4 0x141c334f0  gamebryo/corelibs/nianimation/NiBlendQuaternionInterpolator.h:43
void NiInterpolator_Update_bool();

void NiBlendQuaternionInterpolator_Update_bool(void)
{
    NiInterpolator_Update_bool();
    return;
}

// @f4 0x142af1500  gamebryo/corelibs/nianimation/NiBlendQuaternionInterpolator.cpp:20
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiBlendQuaternionInterpolator_ms_RTTI;
extern TypeInfo NiBlendInterpolator_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiBlendQuaternionInterpolator type by name.  src: STRING "NiBlendQuaternionInterpolator"
void init_NiBlendQuaternionInterpolator_ms_RTTI()
{
    NiRTTI_ctor(&NiBlendQuaternionInterpolator_ms_RTTI, "NiBlendQuaternionInterpolator", &NiBlendInterpolator_ms_RTTI);
}
