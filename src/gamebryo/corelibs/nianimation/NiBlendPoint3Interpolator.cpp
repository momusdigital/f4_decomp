// Functions of gamebryo/corelibs/nianimation/NiBlendPoint3Interpolator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <stdint.h>
#include "types/NiInterpolator.h"

// @f4 0x141c32400  gamebryo/corelibs/nianimation/NiBlendPoint3Interpolator.cpp:146
namespace ns_NiBlendPoint3Interpolator_CopyMembers {
struct NiBlendPoint3Interpolator;
struct Arg1;

struct NiBlendPoint3Interpolator
{
	char pad00[0x48];
	unsigned int u48;
	unsigned int u4c;
	unsigned int u50;
	unsigned char m_bValidValue;
    void CopyMembers(Arg1* apArg1);
};

struct Arg1
{
	char pad00[0x48];
	unsigned int u48;
	unsigned int u4c;
	unsigned int u50;
	unsigned char u54;
};

void NiBlendInterpolator_CopyMembers();

void NiBlendPoint3Interpolator::CopyMembers(Arg1* pkDest)
{
	NiBlendInterpolator_CopyMembers();
	pkDest->u48 = u48;
	pkDest->u4c = u4c;
	pkDest->u50 = u50;
	unsigned char u542 = m_bValidValue;
	pkDest->u54 = (unsigned char)u542;
}
}   // namespace ns_NiBlendPoint3Interpolator_CopyMembers

// @f4 0x141c324b0  gamebryo/corelibs/nianimation/NiBlendPoint3Interpolator.cpp:171
void NiBlendInterpolator_LinkObject();

void NiBlendPoint3Interpolator_LinkObject(void)
{
    NiBlendInterpolator_LinkObject();
    return;
}

// @f4 0x141c324c0  gamebryo/corelibs/nianimation/NiBlendPoint3Interpolator.cpp:176
void NiBlendInterpolator_RegisterStreamables();

void NiBlendPoint3Interpolator_RegisterStreamables(void)
{
    NiBlendInterpolator_RegisterStreamables();
    return;
}

// @f4 0x141c324d0  gamebryo/corelibs/nianimation/NiBlendPoint3Interpolator.cpp:181
extern "C" {
    void NiBlendInterpolator_SaveBinary(void* param1, void* param2);
    void NiPoint3_SaveBinary(void* param1, void* param2);
}

void NiBlendPoint3Interpolator_SaveBinary(void* self, void* kStream) {
    void* rbx = self;
    void* rdi = kStream;

    NiBlendInterpolator_SaveBinary(rbx, rdi);

    void* arg_rcx = (uint8_t*)rbx + 0x48;
    void* arg_rdx = rdi;

    NiPoint3_SaveBinary(arg_rcx, arg_rdx);
}

// @f4 0x141c32640  gamebryo/corelibs/nianimation/NiBlendPoint3Interpolator.cpp:28
namespace ns_NiBlendPoint3Interpolator_ctor_bool {
class NiBlendInterpolator_ctor_bool_
{
public:
    NiBlendInterpolator_ctor_bool_() throw();
    virtual ~NiBlendInterpolator_ctor_bool_() throw();

    char pad08[0x48 - 8];
};

struct NiPoint3
{
    float x, y, z;
    NiPoint3() {}
    NiPoint3(const NiPoint3& o) : x(o.x), y(o.y), z(o.z) {}
};

extern NiPoint3 NiInterpolator_INVALID_POINT3;  // NiPoint3::INVALID_POINT

class NiBlendPoint3Interpolator : public NiBlendInterpolator_ctor_bool_
{
public:
    NiBlendPoint3Interpolator() throw();
    virtual ~NiBlendPoint3Interpolator() throw();

    NiPoint3 m_kPoint3Value;    // 0x48
    bool m_bValidValue;         // 0x54
};

NiBlendPoint3Interpolator::NiBlendPoint3Interpolator() throw()
    : m_kPoint3Value(NiInterpolator_INVALID_POINT3), m_bValidValue(false)
{
}
}   // namespace ns_NiBlendPoint3Interpolator_ctor_bool

// @f4 0x141c326a0  gamebryo/corelibs/nianimation/NiBlendPoint3Interpolator.cpp:117
namespace ns_NiBlendPoint3Interpolator_Update_NiPoint3 {
class NiObjectNET;
struct NiPoint3;

// src: RTTI (.?AVNiBlendPoint3Interpolator@@, a NiBlendInterpolator); fields from this function, names from the modding community (Gamebryo)
struct NiBlendPoint3Interpolator {
    void* vtable;
    void* unk08;
    float m_fLastTime;          // 10
    uint16_t unk14;
    uint16_t unk16;
    uint16_t unk18;
    uint8_t m_ucInterpCount;     // 1A
};

bool NiBlendPoint3Interpolator_StoreSingleValue(NiBlendPoint3Interpolator* interpolator, float time, NiObjectNET* target, NiPoint3& value);  // StoreSingleValue
void NiBlendInterpolator_ComputeNormalizedWeights(NiBlendPoint3Interpolator* interpolator);                                                  // NiBlendInterpolator::ComputeNormalizedWeights
bool NiBlendPoint3Interpolator_BlendValues(NiBlendPoint3Interpolator* interpolator, float time, NiObjectNET* target, NiPoint3& value);  // BlendValues

// src: modding community (NiInterpolator::Update, slot 42, overridden by NiBlendPoint3Interpolator) and RTTI. One interpolator
// stores its value directly; several are weighted and blended; the time is remembered either way.
bool Update(NiBlendPoint3Interpolator* interpolator, float fTime, NiObjectNET* pkInterpTarget, NiPoint3& kValue)
{
    bool result = false;
    if (interpolator->m_ucInterpCount == 1) {
        result = NiBlendPoint3Interpolator_StoreSingleValue(interpolator, fTime, pkInterpTarget, kValue);
    } else if (interpolator->m_ucInterpCount > 0) {
        NiBlendInterpolator_ComputeNormalizedWeights(interpolator);
        result = NiBlendPoint3Interpolator_BlendValues(interpolator, fTime, pkInterpTarget, kValue);
    }
    interpolator->m_fLastTime = fTime;
    return result;
}
}   // namespace ns_NiBlendPoint3Interpolator_Update_NiPoint3

// @f4 0x141c32720  gamebryo/corelibs/nianimation/NiBlendPoint3Interpolator.cpp:37
class NiBlendPoint3Interpolator;

bool NiBlendPoint3Interpolator_IsPoint3ValueSupported(const NiBlendPoint3Interpolator*)
{
    return true;
}

// @f4 0x141c32730  gamebryo/corelibs/nianimation/NiBlendPoint3Interpolator.cpp:33
namespace ns_NiBlendPoint3Interpolator_ctor {
// src: PC_PDB_2019 0x141c32730 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

class NiBlendInterpolator
{
protected:
    NiBlendInterpolator();
    virtual ~NiBlendInterpolator();
    uint8_t pad08[0x40];
};

struct NiPoint3
{
    NiPoint3(const NiPoint3& a) : x(a.x), y(a.y), z(a.z) {}

    float x;
    float y;
    float z;
};

extern NiPoint3 NiInterpolator_INVALID_POINT3;

class NiBlendPoint3Interpolator : public NiBlendInterpolator
{
public:
protected:
    NiBlendPoint3Interpolator();

public:
    NiPoint3 m_kPoint3Value;   // 48 NiPoint3
    bool m_bValidValue;   // 54
};

NiBlendPoint3Interpolator::NiBlendPoint3Interpolator()
    : NiBlendInterpolator(), m_kPoint3Value(NiInterpolator_INVALID_POINT3), m_bValidValue(false)
{
}
}   // namespace ns_NiBlendPoint3Interpolator_ctor

// @f4 0x141c32790  gamebryo/corelibs/nianimation/NiBlendPoint3Interpolator.cpp:43
namespace ns_NiBlendPoint3Interpolator_InterpolatorIsCorrectType {

struct NiBlendPoint3Interpolator {
    uint64_t unk00;  // 00

    void NiBlendPoint3Interpolator_InterpolatorIsCorrectType(NiInterpolator* a_object);
};

void NiBlendPoint3Interpolator::NiBlendPoint3Interpolator_InterpolatorIsCorrectType(NiInterpolator* pkInterpolator)
{
    pkInterpolator->IsPoint3ValueSupported();
}
}   // namespace ns_NiBlendPoint3Interpolator_InterpolatorIsCorrectType

// @f4 0x141c32a80  gamebryo/corelibs/nianimation/NiBlendPoint3Interpolator.cpp:157
// Same code as 0x14019c020 (matched). Original name unknown.
void NiBlendPoint3Interpolator_CreateObject();

void CreateNS_NiBlendPoint3Interpolator_Create(void)
{
    NiBlendPoint3Interpolator_CreateObject();
    return;
}

// @f4 0x141c32aa0
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NiBlendInterpolator_dtor(void*, int);

void* NiBlendPoint3Interpolator_scalar_deleting_dtor(void* apArg1, int apArg2)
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

// @f4 0x141c32b00  gamebryo/corelibs/nianimation/NiBlendPoint3Interpolator.h:27
namespace ns_NiBlendPoint3Interpolator_GetRTTI {
struct NiRTTI;
extern const NiRTTI NiBlendPoint3Interpolator_ms_RTTI;

class NiBlendPoint3Interpolator {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiBlendPoint3Interpolator::GetRTTI() const
{
    return &NiBlendPoint3Interpolator_ms_RTTI;
}
}   // namespace ns_NiBlendPoint3Interpolator_GetRTTI

// @f4 0x141c32b10  gamebryo/corelibs/nianimation/NiBlendPoint3Interpolator.h:43
void NiInterpolator_Update();

void NiBlendPoint3Interpolator_Update(void)
{
    NiInterpolator_Update();
    return;
}

// @f4 0x141c32b20  gamebryo/corelibs/nianimation/NiBlendPoint3Interpolator.h:45
void NiInterpolator_Update_NiColorA();

void NiBlendPoint3Interpolator_Update_NiColorA(void)
{
    NiInterpolator_Update_NiColorA();
    return;
}

// @f4 0x141c32b30  gamebryo/corelibs/nianimation/NiBlendPoint3Interpolator.h:44
void NiInterpolator_Update_NiQuatTransform();

void NiBlendPoint3Interpolator_Update_NiQuatTransform(void)
{
    NiInterpolator_Update_NiQuatTransform();
    return;
}

// @f4 0x141c32b40  gamebryo/corelibs/nianimation/NiBlendPoint3Interpolator.h:46
void NiInterpolator_Update_NiQuaternion();

void NiBlendPoint3Interpolator_Update_NiQuaternion(void)
{
    NiInterpolator_Update_NiQuaternion();
    return;
}

// @f4 0x141c32b50  gamebryo/corelibs/nianimation/NiBlendPoint3Interpolator.h:42
void NiInterpolator_Update_bool();

void NiBlendPoint3Interpolator_Update_bool(void)
{
    NiInterpolator_Update_bool();
    return;
}

// @f4 0x142af14e0  gamebryo/corelibs/nianimation/NiBlendPoint3Interpolator.cpp:21
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiBlendPoint3Interpolator_ms_RTTI;
extern TypeInfo NiBlendInterpolator_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiBlendPoint3Interpolator type by name.  src: STRING "NiBlendPoint3Interpolator"
void init_NiBlendPoint3Interpolator_ms_RTTI()
{
    NiRTTI_ctor(&NiBlendPoint3Interpolator_ms_RTTI, "NiBlendPoint3Interpolator", &NiBlendInterpolator_ms_RTTI);
}
