// Functions of Havok/physics/constraint/data/fixed/hkpFixedConstraintData in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <xmmintrin.h>
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/ThreadData.h"
#include "shared/hkObj.h"
#include "havok_base.h"
#include "types/hkp3dAngConstraintAtom.h"
#include "types/hkpConstraintMotor.h"
#include "types/hkpConstraintData.h"

// @f4 0x14192b530  Havok/physics/constraint/data/fixed/hkpFixedConstraintData.cpp:24
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkpFixedConstraintData_setInWorldSpace {
// src: rebuilt from the listing and PDB layouts; logic is hkTransform::_setMulInverseMul (havokstuff 2014SDK hkTransform.inl, HK_FORCE_INLINE there) applied to each body
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// target: ?setInWorldSpace@hkpFixedConstraintData@@QEAAXAEBVhkTransformf@@00@Z
// unit:   -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -Gd -TP
// source: Havok/Physics/Constraint/Data/Fixed/hkpFixedConstraintData.cpp (submit form: comments, line map and layout checks left out; full header: hklayout.h)
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif
struct hkpBallSocketConstraintAtom;
struct hkpConstraintAtom;
class hkpFixedConstraintData;
struct hkpSetLocalTransformsConstraintAtom;
struct hkpSetupStabilizationAtom;
struct hkpConstraintAtom
{
	enum AtomType {};
	enum SolvingMethod {};
	hkEnum<hkpConstraintAtom::AtomType,unsigned short> m_type;
};
struct hkpBallSocketConstraintAtom : public hkpConstraintAtom
{
	hkEnum<hkpConstraintAtom::SolvingMethod,unsigned char> m_solvingMethod;
	unsigned char m_bodiesToNotify;
	hkUFloat8 m_velocityStabilizationFactor;
	hkBool m_enableLinearImpulseLimit;
	float m_breachImpulse;
	float m_inertiaStabilizationFactor;
};
struct hkpSetLocalTransformsConstraintAtom : public hkpConstraintAtom
{
	hkTransformf m_transformA;
	hkTransformf m_transformB;
};
struct hkpSetupStabilizationAtom : public hkpConstraintAtom
{
	hkBool m_enabled;
	unsigned char m_padding[1];
	float m_maxLinImpulse;
	float m_maxAngImpulse;
	float m_maxAngle;
};
class hkpFixedConstraintData : public hkpConstraintData
{
public:
	struct Atoms;
	struct Atoms
	{
		hkpSetLocalTransformsConstraintAtom m_transforms;
		hkpSetupStabilizationAtom m_setupStabilization;
		hkpBallSocketConstraintAtom m_ballSocket;
		hkp3dAngConstraintAtom m_ang;
	};
	void setInWorldSpace(hkTransformf const & bodyATransform, hkTransformf const & bodyBTransform, hkTransformf const & pivot);
	hkpFixedConstraintData::Atoms m_atoms;
};
void hkpFixedConstraintData::setInWorldSpace(hkTransformf const & bodyATransform, hkTransformf const & bodyBTransform, hkTransformf const & pivot)
{
	m_atoms.m_transforms.m_transformA._setMulInverseMul(bodyATransform, pivot);
	m_atoms.m_transforms.m_transformB._setMulInverseMul(bodyBTransform, pivot);
}
}   // namespace ns_hkpFixedConstraintData_setInWorldSpace
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14192b6f0  Havok/physics/constraint/data/fixed/hkpFixedConstraintData.cpp:102
struct Obj
{
    int hkpFixedConstraintData_getType();
};

int Obj::hkpFixedConstraintData_getType()
{
    return 0x17;
}

// @f4 0x14192b700  Havok/physics/constraint/data/fixed/hkpFixedConstraintData.cpp:90
namespace ns_hkpFixedConstraintData_isValid {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0xb2];
    unsigned char mb2; // +0xb2
    uint8_t padb3[0xf];
    unsigned char mc2; // +0xc2
};

struct Object2
{
    unsigned char m0; // +0x0
};


Object2* hkpFixedConstraintData_isValid(Object* apArg1, Object2* apArg2)
{
    if (apArg1->mc2 == 0)
    {
        if (apArg1->mb2 == 0)
        {
            apArg2->m0 = 0;
            return apArg2;
        }
    }
    apArg2->m0 = 1;
    return apArg2;
}
}   // namespace ns_hkpFixedConstraintData_isValid

// @f4 0x14192b730  Havok/physics/constraint/data/fixed/hkpFixedConstraintData.cpp:71
namespace ns_hkpFixedConstraintData_getConstraintInfo {
struct hkpFixedConstraintData;

struct hkpFixedConstraintData
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

void hkpConstraintData_getConstraintInfoUtil(void*, int, void*);

void hkpFixedConstraintData_getConstraintInfo(hkpFixedConstraintData* apArg1, void* infoOut)
{
    hkpConstraintData_getConstraintInfoUtil(&apArg1->m20, 0xc0, infoOut);
}
}   // namespace ns_hkpFixedConstraintData_getConstraintInfo

// @f4 0x14192b770  Havok/physics/constraint/data/fixed/hkpFixedConstraintData.cpp:43
namespace ns_hkpFixedConstraintData_setMaximumAngularImpulse {
class hkpFixedConstraintData
{
public:
    void setMaximumAngularImpulse(float maxImpulse);

    char m_constraintData[184];
    float m_maxAngularImpulse; // in m_atoms (angular motor/friction atom)
};

// Stores the most angular impulse the fixed constraint may apply.
// (The 2019 symbols put getMaximumAngularImpulse here, but this code is a setter.)
void hkpFixedConstraintData::setMaximumAngularImpulse(float maxAngularImpulse)
{
    m_maxAngularImpulse = maxAngularImpulse;
}
}   // namespace ns_hkpFixedConstraintData_setMaximumAngularImpulse

// @f4 0x14192b780  Havok/physics/constraint/data/fixed/hkpFixedConstraintData.cpp:48
namespace ns_hkpFixedConstraintData_getMaximumLinearImpulse {
struct hkpFixedConstraintData;

struct hkpFixedConstraintData
{
    uint8_t pad0[0xb4];
    float m_atoms_m_setupStabilization_m_maxLinImpulse; // +0xb4
};


float hkpFixedConstraintData_getMaximumLinearImpulse(const hkpFixedConstraintData* apArg1)
{
    return apArg1->m_atoms_m_setupStabilization_m_maxLinImpulse;
}
}   // namespace ns_hkpFixedConstraintData_getMaximumLinearImpulse

// @f4 0x14192b790  Havok/physics/constraint/data/fixed/hkpFixedConstraintData.cpp:53
namespace ns_hkpFixedConstraintData_getMaximumAngularImpulse {
struct hkpFixedConstraintData;

struct hkpFixedConstraintData
{
    uint8_t pad0[0xb8];
    float m_atoms_m_setupStabilization_m_maxAngImpulse; // +0xb8
};


float hkpFixedConstraintData_getMaximumAngularImpulse(const hkpFixedConstraintData* apArg1)
{
    return apArg1->m_atoms_m_setupStabilization_m_maxAngImpulse;
}
}   // namespace ns_hkpFixedConstraintData_getMaximumAngularImpulse

// @f4 0x14192b7a0  Havok/physics/constraint/data/fixed/hkpFixedConstraintData.cpp:58
namespace ns_hkpFixedConstraintData_setBodyToNotify {
// src: PC_PDB_2019 0x14192b7a0
// hkpFixedConstraintData::setBodyToNotify

class hkpConstraintData
{
public:
    virtual ~hkpConstraintData();

private:
    unsigned char m_state[0x18];    // 0x08, state of the base constraint data
};

class hkpFixedConstraintData : public hkpConstraintData
{
public:
    struct Atoms
    {
        unsigned char m_state[0xA3];        // 0x00
        unsigned char m_bodyToNotify;       // 0xA3
    };

    virtual void reservedSlot();
    virtual void setBodyToNotify(int bodyIdx);

private:
    Atoms m_atoms;                      // 0x20
};

void hkpFixedConstraintData::setBodyToNotify(int bodyIdx)
{
    m_atoms.m_bodyToNotify = 1 << bodyIdx;
}
}   // namespace ns_hkpFixedConstraintData_setBodyToNotify

// @f4 0x14192b7c0  Havok/physics/constraint/data/fixed/hkpFixedConstraintData.cpp:64
namespace ns_hkpFixedConstraintData_getNotifiedBodyIndex {
struct hkpFixedConstraintData
{
    uint8_t unk00[0xc3];
    uint8_t m_atoms_m_ballSocket_m_bodiesToNotify;
};

uint32_t hkpFixedConstraintData_getNotifiedBodyIndex(const hkpFixedConstraintData* obj)
{
    return obj->m_atoms_m_ballSocket_m_bodiesToNotify >> 1;
}
}   // namespace ns_hkpFixedConstraintData_getNotifiedBodyIndex

// @f4 0x14192b7d0  Havok/physics/constraint/data/fixed/hkpFixedConstraintData.cpp:107
struct StateObject
{
    char pad00[0xb2];
    uint8_t unkB2;
    char padB3[0xc2 - 0xb3];
    uint8_t unkC2;
};

void hkpFixedConstraintData_setSolvingMethod(StateObject* object, int mode)
{
    if (mode != 0)
    {
        if (--mode != 0)
            return;
        object->unkB2 = (uint8_t)mode;
        object->unkC2 = 1;
    }
    else
    {
        object->unkB2 = 1;
        object->unkC2 = 0;
    }
}

// @f4 0x14192b800  Havok/physics/constraint/data/fixed/hkpFixedConstraintData.cpp:133
namespace ns_hkpFixedConstraintData_getInertiaStabilizationFactor {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0xcc];
    int mcc; // +0xcc
};

struct Object2
{
    int m0; // +0x0
};

struct Object3
{
    int m0; // +0x0
};


Object2* hkpFixedConstraintData_getInertiaStabilizationFactor(Object* apArg1, Object2* apArg2, Object3* inertiaStabilizationFactorOut)
{
    int value = apArg1->mcc;
    apArg2->m0 = 0;
    inertiaStabilizationFactorOut->m0 = value;
    return apArg2;
}
}   // namespace ns_hkpFixedConstraintData_getInertiaStabilizationFactor

// @f4 0x14192b820  Havok/physics/constraint/data/fixed/hkpFixedConstraintData.cpp:139
namespace ns_hkpFixedConstraintData_setInertiaStabilizationFactor {
// The clamp bound is the shared one-float constant at this address.
extern float real_3f800000;

// A local pointer to a volatile float keeps the parameter's spill/reload visible.
// The volatile qualification lives in this typedef, outside the function body.
typedef float volatile volatile_float;

// Minimal stand-in for hkpFixedConstraintData (Q5 debt): only the field the
// function touches is given a meaningful name.
struct hkpFixedConstraintData
{
    __int64 m_q00;
    __int64 m_q08;
    __int64 m_q10;
    __int64 m_q18;
    __int64 m_q20;
    __int64 m_q28;
    __int64 m_q30;
    __int64 m_q38;
    __int64 m_q40;
    __int64 m_q48;
    __int64 m_q50;
    __int64 m_q58;
    __int64 m_q60;
    __int64 m_q68;
    __int64 m_q70;
    __int64 m_q78;
    __int64 m_q80;
    __int64 m_q88;
    __int64 m_q90;
    __int64 m_q98;
    __int64 m_qa0;
    __int64 m_qa8;
    __int64 m_qb0;
    __int64 m_qb8;
    __int64 m_qc0;
    float m_qc8;
    float m_inertiaStabilizationFactor;
};

// src: PC_PDB_2019 0x14192b820
int* hkpFixedConstraintData_setInertiaStabilizationFactor(hkpFixedConstraintData* object, int* result, float value)
{
    float one = real_3f800000;
    float zero = 0.0f;
    float tmp = value;
    volatile_float* source = &tmp;
    __m128 v = _mm_set_ss(*source);

    *result = 0;
    __m128 larger = _mm_max_ss(v, _mm_load_ss(&zero));
    __m128 clamped = _mm_min_ss(larger, _mm_load_ss(&one));
    _mm_store_ss(&object->m_inertiaStabilizationFactor, clamped);
    return result;
}
}   // namespace ns_hkpFixedConstraintData_setInertiaStabilizationFactor

// @f4 0x14192b8a0  Havok/physics/constraint/data/fixed/hkpFixedConstraintData.h:43
#pragma push_macro("HK_FORCE_INLINE")
#pragma push_macro("HK_REAL_HIGH")
#pragma push_macro("HK_REAL_MAX")
namespace ns_hkpFixedConstraintData_Atoms_ctor {
// Havok's forced inlining.  src: modding community (Havok headers)
#define HK_FORCE_INLINE __forceinline


// Entries of Havok's vector constant table: the unit vectors along x, y and z.  src: reasoned (values read from the
// game's data; the symbol map has no names for them)
extern const __m128 g_vectorfConstants_29_m128_f32_0;
extern const __m128 g_vectorfConstants_30_m128_f32_0;
extern const __m128 g_vectorfConstants_31_m128_f32_0;



// The largest float value Havok uses as "no limit", and the square root of it.  src: modding community (Havok
// headers)
#define HK_REAL_MAX 3.40282e+38f
#define HK_REAL_HIGH 1.8446726e+19f


// The constraint atoms used here.  src: modding community (Havok headers); offsets src: reasoned (from the stores)
struct hkpConstraintAtom {
    // src: modding community (Havok headers)
    enum AtomType {
        TYPE_SET_LOCAL_TRANSFORMS = 2,
        TYPE_SET_LOCAL_TRANSLATIONS = 3,
        TYPE_BALL_SOCKET = 5,
        TYPE_2D_ANG = 12,
        TYPE_SETUP_STABILIZATION = 23,
        TYPE_3D_ANG = 24
    };
    // src: modding community (Havok headers)
    enum SolvingMethod {
        METHOD_STABILIZED = 0,
        METHOD_OLD = 1
    };
    HK_FORCE_INLINE hkpConstraintAtom(AtomType type) : m_type(type) {}
    hkEnum<AtomType, unsigned short> m_type;
};
struct __declspec(align(16)) hkpSetLocalTransformsConstraintAtom : public hkpConstraintAtom {
    HK_FORCE_INLINE hkpSetLocalTransformsConstraintAtom() : hkpConstraintAtom(TYPE_SET_LOCAL_TRANSFORMS) {}
    hkTransformf m_transformA;       // +10
    hkTransformf m_transformB;       // +50
};
struct hkpSetupStabilizationAtom : public hkpConstraintAtom {
    HK_FORCE_INLINE hkpSetupStabilizationAtom() : hkpConstraintAtom(TYPE_SETUP_STABILIZATION)
    {
        m_enabled = false;
        m_maxLinImpulse = HK_REAL_MAX;
        m_maxAngImpulse = HK_REAL_MAX;
        m_maxAngle = HK_REAL_HIGH;
    }
    hkBool m_enabled;                // +02
    float m_maxLinImpulse;           // +04
    float m_maxAngImpulse;           // +08
    float m_maxAngle;                // +0C
};
struct hkp3dAngConstraintAtom : public hkpConstraintAtom {
    HK_FORCE_INLINE hkp3dAngConstraintAtom() : hkpConstraintAtom(TYPE_3D_ANG) {}
    unsigned char m_padding[14];
};
struct hkpBallSocketConstraintAtom : public hkpConstraintAtom {
    HK_FORCE_INLINE hkpBallSocketConstraintAtom() : hkpConstraintAtom(TYPE_BALL_SOCKET)
    {
        m_solvingMethod = METHOD_OLD;
        m_bodiesToNotify = 0;
        m_velocityStabilizationFactor = 1.0f;
        m_enableLinearImpulseLimit = false;
        m_breachImpulse = HK_REAL_MAX;
        m_inertiaStabilizationFactor = 0.0f;
    }
    hkEnum<SolvingMethod, unsigned char> m_solvingMethod;   // +02
    unsigned char m_bodiesToNotify;                         // +03
    hkUFloat8 m_velocityStabilizationFactor;                // +04
    hkBool m_enableLinearImpulseLimit;                      // +05
    float m_breachImpulse;                                  // +08
    float m_inertiaStabilizationFactor;                     // +0C
};

// A joint that holds two bodies fixed to each other.  src: PC_PDB_2019 (class name)
class hkpFixedConstraintData {
public:
    // The atoms, in solver order.  src: PC_PDB_2019 (struct name); members src: modding community (Havok headers)
    struct __declspec(align(16)) Atoms {
        Atoms();
        hkpSetLocalTransformsConstraintAtom m_transforms;     // +00
        hkpSetupStabilizationAtom m_setupStabilization;       // +90
        hkpBallSocketConstraintAtom m_ballSocket;             // +A0
        hkp3dAngConstraintAtom m_ang;                         // +B0
    };
};

// Each atom sets its own defaults.  src: PC_PDB_2019 0x14192b8a0
hkpFixedConstraintData::Atoms::Atoms()
{
}
}   // namespace ns_hkpFixedConstraintData_Atoms_ctor
#pragma pop_macro("HK_FORCE_INLINE")
#pragma pop_macro("HK_REAL_HIGH")
#pragma pop_macro("HK_REAL_MAX")

// @f4 0x14192b960  Havok/physics/constraint/data/fixed/hkpFixedConstraintData.h:60
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkpFixedConstraintData_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x14192b9b0
namespace ns_hkpFixedConstraintData_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* hkBaseObject_vftable;

struct hkMemoryAllocator {
    virtual void v0();
    virtual void blockAlloc();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    hkMemoryAllocator* alloc58;
};

hkObj* target(hkObj* self, uint32_t flags) {
    self->vtbl = &hkBaseObject_vftable;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0xe0 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkpFixedConstraintData_scalar_deleting_dtor
