// Functions of gamebryo/corelibs/nianimation/NiBlendColorInterpolator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stddef.h>
#include <stdint.h>
#include "NiRefObject.h"
#include <new>

// @f4 0x141c31ab0  gamebryo/corelibs/nianimation/NiBlendColorInterpolator.cpp:145
class NiCloningProcess;

// src: reasoned - Gamebryo-style CopyMembers: base members first, then this class's five fields.
class ClonedObject
{
public:
	void NiBlendInterpolator_CopyMembers(ClonedObject* a_dest, NiCloningProcess& a_cloning);  // base CopyMembers
	void NiBlendColorInterpolator_CopyMembers(ClonedObject* a_dest, NiCloningProcess& a_cloning);

	uint8_t  unk00[0x48];
	float    value48;  // 48
	float    value4C;  // 4C
	float    value50;  // 50
	float    value54;  // 54
	bool     flag58;   // 58
};

void ClonedObject::NiBlendColorInterpolator_CopyMembers(ClonedObject* a_dest, NiCloningProcess& a_cloning)
{
	NiBlendInterpolator_CopyMembers(a_dest, a_cloning);
	a_dest->value48 = value48;
	a_dest->value4C = value4C;
	a_dest->value50 = value50;
	a_dest->value54 = value54;
	a_dest->flag58 = flag58;
}

// @f4 0x141c31b80  gamebryo/corelibs/nianimation/NiBlendColorInterpolator.cpp:171
namespace ns_NiBlendColorInterpolator_LinkObject {
// src: PC_PDB_2019 0x141c31b80
class NiStream;

// src: PC_PDB_2019 0x141c29d10
class NiBlendInterpolator
{
public:
    virtual void LinkObject(NiStream& kStream);
};

class NiBlendColorInterpolator : public NiBlendInterpolator
{
public:
    virtual void LinkObject(NiStream& kStream) override;
};

// src: PC_PDB_2019 0x141c31b80
void NiBlendColorInterpolator::LinkObject(NiStream& kStream)
{
    NiBlendInterpolator::LinkObject(kStream);
}
}   // namespace ns_NiBlendColorInterpolator_LinkObject

// @f4 0x141c31b90  gamebryo/corelibs/nianimation/NiBlendColorInterpolator.cpp:176
void NiBlendInterpolator_RegisterStreamables();

void NiBlendColorInterpolator_RegisterStreamables(void)
{
    NiBlendInterpolator_RegisterStreamables();
    return;
}

// @f4 0x141c31ba0  gamebryo/corelibs/nianimation/NiBlendColorInterpolator.cpp:181
namespace ns_NiBlendColorInterpolator_SaveBinary {
// Writes a blend color interpolator: its base class's data, then its color value.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class NiStream;

// Layout after CommonLibF4 NiColor.h.
class NiColorA
{
public:
    void NiColorA_SaveBinary(NiStream& stream);   // writes the color

    float r;
    float g;
    float b;
    float a;
};

// src: RTTI (NiBlendInterpolator)
class NiBlendInterpolator
{
public:
    void NiBlendInterpolator_SaveBinary(NiStream& stream);   // NiBlendInterpolator::SaveBinary, the base class's own

    unsigned char unknown000[0x48];
};

// src: RTTI (NiBlendColorInterpolator); the value field as the NIF format names it (NifTools nif.xml).
class NiBlendColorInterpolator : public NiBlendInterpolator
{
public:
    void NiBlendColorInterpolator_SaveBinary(NiStream& stream);

    NiColorA value;
};

void NiBlendColorInterpolator::NiBlendColorInterpolator_SaveBinary(NiStream& kStream)
{
    NiBlendInterpolator::NiBlendInterpolator_SaveBinary(kStream);
    value.NiColorA_SaveBinary(kStream);
}
}   // namespace ns_NiBlendColorInterpolator_SaveBinary

// @f4 0x141c31d30  gamebryo/corelibs/nianimation/NiBlendColorInterpolator.cpp:28
namespace ns_NiBlendColorInterpolator_ctor_bool {
extern "C" void NiBlendInterpolator_ctor_bool(void* self);
extern "C" void* NiBlendColorInterpolator_vftable;
extern "C" uint32_t NiInterpolator_INVALID_COLORA;
extern "C" uint32_t NiInterpolator_INVALID_COLORA_g;
extern "C" uint32_t NiInterpolator_INVALID_COLORA_b;
extern "C" uint32_t NiInterpolator_INVALID_COLORA_a;

struct NiBlendColorInterpolator {
    void* vtable;
    uint8_t unk08[0x40];
    uint32_t m_kColorValue_r;
    uint32_t m_kColorValue_g;
    uint32_t m_kColorValue_b;
    uint32_t m_kColorValue_a;
    uint8_t m_bValidValue;
};

extern "C" NiBlendColorInterpolator* NiBlendColorInterpolator_ctor_bool(NiBlendColorInterpolator* self)
{
    NiBlendInterpolator_ctor_bool(self);
    self->vtable = &NiBlendColorInterpolator_vftable;
    self->m_kColorValue_r = NiInterpolator_INVALID_COLORA;
    self->m_kColorValue_g = NiInterpolator_INVALID_COLORA_g;
    self->m_kColorValue_b = NiInterpolator_INVALID_COLORA_b;
    self->m_kColorValue_a = NiInterpolator_INVALID_COLORA_a;
    self->m_bValidValue = 0;
    return self;
}
}   // namespace ns_NiBlendColorInterpolator_ctor_bool

// @f4 0x141c31d80  gamebryo/corelibs/nianimation/NiBlendColorInterpolator.cpp:117
namespace ns_NiBlendColorInterpolator_Update_NiColorA {
class NiObjectNET;
struct NiColorA;

// src: RTTI (.?AVNiBlendColorInterpolator@@, a NiBlendInterpolator); fields from this function, names from the modding community (Gamebryo)
struct NiBlendColorInterpolator {
    void* vtable;
    void* unk08;
    float m_fLastTime;          // 10
    uint16_t unk14;
    uint16_t unk16;
    uint16_t unk18;
    uint8_t m_ucInterpCount;     // 1A
};

bool NiBlendColorInterpolator_StoreSingleValue(NiBlendColorInterpolator* interpolator, float time, NiObjectNET* target, NiColorA& value);  // StoreSingleValue
void NiBlendInterpolator_ComputeNormalizedWeights(NiBlendColorInterpolator* interpolator);                                                  // NiBlendInterpolator::ComputeNormalizedWeights
bool NiBlendColorInterpolator_BlendValues(NiBlendColorInterpolator* interpolator, float time, NiObjectNET* target, NiColorA& value);  // BlendValues

// src: modding community (NiInterpolator::Update, slot 41, overridden by NiBlendColorInterpolator) and RTTI. One interpolator
// stores its value directly; several are weighted and blended; the time is remembered either way.
bool Update(NiBlendColorInterpolator* interpolator, float fTime, NiObjectNET* pkInterpTarget, NiColorA& kValue)
{
    bool result = false;
    if (interpolator->m_ucInterpCount == 1) {
        result = NiBlendColorInterpolator_StoreSingleValue(interpolator, fTime, pkInterpTarget, kValue);
    } else if (interpolator->m_ucInterpCount > 0) {
        NiBlendInterpolator_ComputeNormalizedWeights(interpolator);
        result = NiBlendColorInterpolator_BlendValues(interpolator, fTime, pkInterpTarget, kValue);
    }
    interpolator->m_fLastTime = fTime;
    return result;
}
}   // namespace ns_NiBlendColorInterpolator_Update_NiColorA

// @f4 0x141c31e00  gamebryo/corelibs/nianimation/NiBlendColorInterpolator.cpp:37
class NiBlendColorInterpolator;

bool NiBlendColorInterpolator_IsColorAValueSupported(const NiBlendColorInterpolator*)
{
    return true;
}

// @f4 0x141c31e10  gamebryo/corelibs/nianimation/NiBlendColorInterpolator.cpp:33
namespace ns_NiBlendColorInterpolator_ctor {
extern "C" void NiBlendInterpolator_ctor(void* self);
extern "C" void* NiBlendColorInterpolator_vftable;
extern "C" uint32_t NiInterpolator_INVALID_COLORA;
extern "C" uint32_t NiInterpolator_INVALID_COLORA_g;
extern "C" uint32_t NiInterpolator_INVALID_COLORA_b;
extern "C" uint32_t NiInterpolator_INVALID_COLORA_a;

struct NiBlendColorInterpolator {
    void* vtable;
    uint8_t unk08[0x40];
    uint32_t m_kColorValue_r;
    uint32_t m_kColorValue_g;
    uint32_t m_kColorValue_b;
    uint32_t m_kColorValue_a;
    uint8_t m_bValidValue;
};

extern "C" NiBlendColorInterpolator* NiBlendColorInterpolator_ctor(NiBlendColorInterpolator* self)
{
    NiBlendInterpolator_ctor(self);
    self->vtable = &NiBlendColorInterpolator_vftable;
    self->m_kColorValue_r = NiInterpolator_INVALID_COLORA;
    self->m_kColorValue_g = NiInterpolator_INVALID_COLORA_g;
    self->m_kColorValue_b = NiInterpolator_INVALID_COLORA_b;
    self->m_kColorValue_a = NiInterpolator_INVALID_COLORA_a;
    self->m_bValidValue = 0;
    return self;
}
}   // namespace ns_NiBlendColorInterpolator_ctor

// @f4 0x141c31e60  gamebryo/corelibs/nianimation/NiBlendColorInterpolator.cpp:43
// NiBlendColorInterpolator_InterpolatorIsCorrectType: calls virtual function 50 of the given object (this object is not used).
// src: reasoned (name unknown)
class Inner_141c31e60 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk1A();
    virtual void Unk1B();
    virtual void Unk1C();
    virtual void Unk1D();
    virtual void Unk1E();
    virtual void Unk1F();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk2A();
    virtual void Unk2B();
    virtual void Unk2C();
    virtual void Unk2D();
    virtual void Unk2E();
    virtual void Unk2F();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();  // 190
};

struct Object_141c31e60 {
    uint64_t unk00;  // 00

    void NiBlendColorInterpolator_InterpolatorIsCorrectType(Inner_141c31e60* a_object);
};

void Object_141c31e60::NiBlendColorInterpolator_InterpolatorIsCorrectType(Inner_141c31e60* a_object)
{
    a_object->Unk32();
}

// @f4 0x141c32190  gamebryo/corelibs/nianimation/NiBlendColorInterpolator.cpp:156
// Same code as 0x14019c020 (matched). Original name unknown.
void NiBlendColorInterpolator_CreateObject();

void CreateNS_NiBlendColorInterpolator_Create(void)
{
    NiBlendColorInterpolator_CreateObject();
    return;
}

// @f4 0x141c32230
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NiBlendInterpolator_dtor(void*, int);

void* NiBlendColorInterpolator_scalar_deleting_dtor(void* apArg1, int apArg2)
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

// @f4 0x141c32290  gamebryo/corelibs/nianimation/NiBlendColorInterpolator.h:27
namespace ns_NiBlendColorInterpolator_GetRTTI {
struct NiRTTI;
extern const NiRTTI NiBlendColorInterpolator_ms_RTTI;

class NiBlendColorInterpolator {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiBlendColorInterpolator::GetRTTI() const
{
    return &NiBlendColorInterpolator_ms_RTTI;
}
}   // namespace ns_NiBlendColorInterpolator_GetRTTI

// @f4 0x141c322a0  gamebryo/corelibs/nianimation/NiBlendColorInterpolator.h:43
void NiInterpolator_Update();

void NiBlendColorInterpolator_Update(void)
{
    NiInterpolator_Update();
    return;
}

// @f4 0x141c322b0  gamebryo/corelibs/nianimation/NiBlendColorInterpolator.h:44
void NiInterpolator_Update_NiPoint3();

void NiBlendColorInterpolator_Update_NiPoint3(void)
{
    NiInterpolator_Update_NiPoint3();
    return;
}

// @f4 0x141c322c0  gamebryo/corelibs/nianimation/NiBlendColorInterpolator.h:45
void NiInterpolator_Update_NiQuatTransform();

void NiBlendColorInterpolator_Update_NiQuatTransform(void)
{
    NiInterpolator_Update_NiQuatTransform();
    return;
}

// @f4 0x141c322d0  gamebryo/corelibs/nianimation/NiBlendColorInterpolator.h:46
void NiInterpolator_Update_NiQuaternion();

void NiBlendColorInterpolator_Update_NiQuaternion(void)
{
    NiInterpolator_Update_NiQuaternion();
    return;
}

// @f4 0x141c322e0  gamebryo/corelibs/nianimation/NiBlendColorInterpolator.h:42
void NiInterpolator_Update_bool();

void NiBlendColorInterpolator_Update_bool(void)
{
    NiInterpolator_Update_bool();
    return;
}

// @f4 0x142af14c0  gamebryo/corelibs/nianimation/NiBlendColorInterpolator.cpp:21
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiBlendColorInterpolator_ms_RTTI;
extern TypeInfo NiBlendInterpolator_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiBlendColorInterpolator type by name.  src: STRING "NiBlendColorInterpolator"
void init_NiBlendColorInterpolator_ms_RTTI()
{
    NiRTTI_ctor(&NiBlendColorInterpolator_ms_RTTI, "NiBlendColorInterpolator", &NiBlendInterpolator_ms_RTTI);
}
