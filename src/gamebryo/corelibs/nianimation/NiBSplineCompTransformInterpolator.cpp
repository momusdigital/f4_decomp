// Functions of gamebryo/corelibs/nianimation/NiBSplineCompTransformInterpolator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include <float.h>
#include <cfloat>
#include <intrin.h>
#include <stdint.h>
#include <stddef.h>
#include "shared/NiQuaternion.h"

// @f4 0x141c37dd0  gamebryo/corelibs/nianimation/NiBSplineCompTransformInterpolator.cpp:190
extern "C" void NiBSplineTransformInterpolator_CopyMembers(void* self, void* other);

struct NiBSplineCompTransformInterpolator_CopyMembers_Struct
{
    uint8_t unk00[0x60];
    uint32_t unk60;
    uint32_t unk64;
    uint32_t unk68;
    uint32_t unk6c;
    uint32_t unk70;
    uint32_t unk74;
};

extern "C" void NiBSplineCompTransformInterpolator_CopyMembers(NiBSplineCompTransformInterpolator_CopyMembers_Struct* self, NiBSplineCompTransformInterpolator_CopyMembers_Struct* other)
{
    NiBSplineTransformInterpolator_CopyMembers(self, other);
    other->unk60 = self->unk60;
    other->unk64 = self->unk64;
    other->unk68 = self->unk68;
    other->unk6c = self->unk6c;
    other->unk70 = self->unk70;
    other->unk74 = self->unk74;
}

// @f4 0x141c37e20  gamebryo/corelibs/nianimation/NiBSplineCompTransformInterpolator.cpp:207
struct SplineInterp;

struct TransformInterpArg {
    char pad00[0x398];
    SplineInterp* spline;
};

struct TransformInterp {
    char pad00[0x60];
    char buffer[0x18];
};

struct SplineInterp {
    void** vtable;
    int64_t total;
};

typedef int64_t (*SplineFn)(SplineInterp*, void*, unsigned int);

void NiBSplineTransformInterpolator_LoadBinary(TransformInterp*, TransformInterpArg*);

void NiBSplineCompTransformInterpolator_LoadBinary(TransformInterp* self, TransformInterpArg* arg)
{
    NiBSplineTransformInterpolator_LoadBinary(self, arg);
    SplineInterp* spline = arg->spline;
    spline->total += ((SplineFn)spline->vtable[5])(spline, self->buffer, 0x18u);
}

// @f4 0x141c37e70  gamebryo/corelibs/nianimation/NiBSplineCompTransformInterpolator.cpp:213
void NiBSplineTransformInterpolator_LinkObject();

void NiBSplineCompTransformInterpolator_LinkObject(void)
{
    NiBSplineTransformInterpolator_LinkObject();
    return;
}

// @f4 0x141c37e80  gamebryo/corelibs/nianimation/NiBSplineCompTransformInterpolator.cpp:218
namespace ns_NiBSplineCompTransformInterpolator_RegisterStreamables {
// Virtual slot 29: forwards to NiBSplineTransformInterpolator_RegisterStreamables and returns its byte result as a bool.

class NiBSplineCompTransformInterpolator  // src: RTTI
{
public:
	uint8_t NiBSplineTransformInterpolator_RegisterStreamables();
	bool RegisterStreamables();
};

bool NiBSplineCompTransformInterpolator::RegisterStreamables()
{
	return NiBSplineTransformInterpolator_RegisterStreamables() != 0;
}
}   // namespace ns_NiBSplineCompTransformInterpolator_RegisterStreamables

// @f4 0x141c37ea0  gamebryo/corelibs/nianimation/NiBSplineCompTransformInterpolator.cpp:227
namespace ns_NiBSplineCompTransformInterpolator_SaveBinary {
// SaveBinary: NiBSplineCompTransformInterpolator, virtual function slot 30 (save). Saves the
// base interpolator, then writes the 0x18 bytes of compression data at +0x60 to the stream's file
// and advances the file position.

class NiBinaryStream
{
public:
    virtual void Unk_00(); virtual void Unk_01(); virtual void Seek(); virtual void GetPosition();
    virtual void GetBufferInfo(); virtual void DoRead();
    virtual uint64_t Write(const void* a_data, uint32_t a_size);

    uint64_t m_uiAbsoluteCurrentPos;
};

struct NiStream
{
    unsigned char pad000[0x3a0];
    NiBinaryStream* file;
};

class NiBSplineTransformInterpolator
{
public:
    virtual void Unk_00();

    void SaveBinary(NiStream* a_stream);
};

class NiBSplineCompTransformInterpolator : public NiBSplineTransformInterpolator
{
public:
    void SaveBinary(NiStream* a_stream);

    unsigned char pad008[0x58];
    unsigned char compressionData[0x18];
};

void NiBSplineCompTransformInterpolator::SaveBinary(NiStream* kStream)
{
    NiBSplineTransformInterpolator::SaveBinary(kStream);
    NiBinaryStream* file = kStream->file;
    file->m_uiAbsoluteCurrentPos += file->Write(compressionData, sizeof(compressionData));
}
}   // namespace ns_NiBSplineCompTransformInterpolator_SaveBinary

// @f4 0x141c38030  gamebryo/corelibs/nianimation/NiBSplineCompTransformInterpolator.cpp:30
struct Object;

struct Object
{
	void** pVtable;
	char pad08[0x58];
	unsigned __int64 u60;
	unsigned __int64 u68;
	unsigned __int64 u70;
};

extern void* NiBSplineCompTransformInterpolator_vftable[];
void NiBSplineTransformInterpolator_ctor_NiBSplineData(Object*, unsigned __int64, unsigned __int64, unsigned __int64, unsigned int, unsigned __int64);

Object* NiBSplineCompTransformInterpolator_ctor(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3, unsigned int auiArg4, unsigned __int64 auiArg5)
{
	NiBSplineTransformInterpolator_ctor_NiBSplineData(apThis, auiArg1, auiArg2, auiArg3, (unsigned int)auiArg4, auiArg5);
	apThis->pVtable = NiBSplineCompTransformInterpolator_vftable;
	apThis->u60 = 0x7f7fffff7f7fffff;
	apThis->u68 = 0x7f7fffff7f7fffff;
	apThis->u70 = 0x7f7fffff7f7fffff;
	return apThis;
}

// @f4 0x141c38080  gamebryo/corelibs/nianimation/NiBSplineCompTransformInterpolator.cpp:39
namespace ns_NiBSplineCompTransformInterpolator_ctor_NiQuatTransform {

class NiQuatTransform {
public:
    NiPoint3 m_kTranslate;
    NiQuaternion m_kRotate;
    float m_fScale;

    NiQuatTransform(const NiQuatTransform& rhs) {
        m_kTranslate = rhs.m_kTranslate;
        m_kRotate = rhs.m_kRotate;
        m_fScale = rhs.m_fScale;
    }
};

class NiBSplineTransformInterpolator {
public:
    virtual ~NiBSplineTransformInterpolator();
    NiBSplineTransformInterpolator(NiQuatTransform kPoseValue);

    uint64_t m_base08;
    uint64_t m_base10;
    uint64_t m_base18;
    uint64_t m_base20;
    uint64_t m_base28;
    uint64_t m_base30;
    uint64_t m_base38;
    uint64_t m_base40;
    uint64_t m_base48;
    uint64_t m_base50;
    uint64_t m_base58;
};

class NiBSplineCompTransformInterpolator : public NiBSplineTransformInterpolator {
public:
    float m_afCompScalars[6];

    NiBSplineCompTransformInterpolator(NiQuatTransform kPoseValue);
};

// src: PC_PDB_2019 0x141c38080
NiBSplineCompTransformInterpolator::NiBSplineCompTransformInterpolator(NiQuatTransform kPoseValue)
    : NiBSplineTransformInterpolator(kPoseValue)
{
    for (unsigned int ui = 0; ui < 6; ++ui) {
        m_afCompScalars[ui] = FLT_MAX;
    }
}
}   // namespace ns_NiBSplineCompTransformInterpolator_ctor_NiQuatTransform

// @f4 0x141c38450  gamebryo/corelibs/nianimation/NiBSplineCompTransformInterpolator.cpp:177
class NiBSplineCompTransformInterpolator;

bool NiBSplineCompTransformInterpolator_UsesCompressedControlPoints(const NiBSplineCompTransformInterpolator*)
{
    return true;
}

// @f4 0x141c38460  gamebryo/corelibs/nianimation/NiBSplineCompTransformInterpolator.cpp:203
void NiBSplineCompTransformInterpolator_CreateObject();

void CreateNS_NiBSplineCompTransformInterpolator_Create(void)
{
    NiBSplineCompTransformInterpolator_CreateObject();
    return;
}

// @f4 0x141c38470
void NiBSplineInterpolator_dtor();

void NiBSplineCompTransformInterpolator_dtor(void)
{
    NiBSplineInterpolator_dtor();
    return;
}

// @f4 0x141c38480
void NiBSplineInterpolator_dtor();

void NiBSplineTransformInterpolator_dtor(void)
{
    NiBSplineInterpolator_dtor();
    return;
}

// @f4 0x141c38490
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NiBSplineInterpolator_dtor(void*, int);

void* NiBSplineCompTransformInterpolator_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    NiBSplineInterpolator_dtor(apArg1, apArg2);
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

// @f4 0x141c384f0  gamebryo/corelibs/nianimation/NiBSplineCompTransformInterpolator.h:23
namespace ns_NiBSplineCompTransformInterpolator_GetRTTI {
struct NiRTTI;
extern const NiRTTI NiBSplineCompTransformInterpolator_ms_RTTI;

class NiBSplineCompTransformInterpolator {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiBSplineCompTransformInterpolator::GetRTTI() const
{
    return &NiBSplineCompTransformInterpolator_ms_RTTI;
}
}   // namespace ns_NiBSplineCompTransformInterpolator_GetRTTI

// @f4 0x141c38500  gamebryo/corelibs/nianimation/NiBSplineCompTransformInterpolator.h:50
void NiInterpolator_Update();

void NiBSplineCompTransformInterpolator_Update(void)
{
    NiInterpolator_Update();
    return;
}

// @f4 0x141c38510  gamebryo/corelibs/nianimation/NiBSplineCompTransformInterpolator.h:52
void NiInterpolator_Update_NiColorA();

void NiBSplineCompTransformInterpolator_Update_NiColorA(void)
{
    NiInterpolator_Update_NiColorA();
    return;
}

// @f4 0x141c38520  gamebryo/corelibs/nianimation/NiBSplineCompTransformInterpolator.h:51
void NiInterpolator_Update_NiPoint3();

void NiBSplineCompTransformInterpolator_Update_NiPoint3(void)
{
    NiInterpolator_Update_NiPoint3();
    return;
}

// @f4 0x141c38530  gamebryo/corelibs/nianimation/NiBSplineCompTransformInterpolator.h:53
void NiInterpolator_Update_NiQuaternion();

void NiBSplineCompTransformInterpolator_Update_NiQuaternion(void)
{
    NiInterpolator_Update_NiQuaternion();
    return;
}

// @f4 0x141c38540  gamebryo/corelibs/nianimation/NiBSplineCompTransformInterpolator.h:49
void NiInterpolator_Update_bool();

void NiBSplineCompTransformInterpolator_Update_bool(void)
{
    NiInterpolator_Update_bool();
    return;
}

// @f4 0x142af1690  gamebryo/corelibs/nianimation/NiBSplineCompTransformInterpolator.cpp:21
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiBSplineCompTransformInterpolator_ms_RTTI;
extern TypeInfo NiBSplineTransformInterpolator_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiBSplineCompTransformInterpolator type by name.  src: STRING "NiBSplineCompTransformInterpolator"
void init_NiBSplineCompTransformInterpolator_ms_RTTI()
{
    NiRTTI_ctor(&NiBSplineCompTransformInterpolator_ms_RTTI, "NiBSplineCompTransformInterpolator", &NiBSplineTransformInterpolator_ms_RTTI);
}
