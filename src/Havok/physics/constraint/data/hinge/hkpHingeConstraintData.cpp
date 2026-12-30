// Functions of Havok/physics/constraint/data/hinge/hkpHingeConstraintData in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include <intrin.h>
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/ThreadData.h"
#include "shared/hkObj.h"
#include "havok_base.h"
#include "types/hkp2dAngConstraintAtom.h"
#include "types/hkpConstraintMotor.h"
#include "types/hkpConstraintData.h"

// @f4 0x14192e800  Havok/physics/constraint/data/hinge/hkpHingeConstraintData.cpp:51
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace ns_hkpHingeConstraintData_setInBodySpace {
// src: rebuilt from the listing and PDB layouts; hkVector4Util::calculatePerpendicularVector Havok 2014 hkVector4Util.inl:515 (in prelude)

#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf

struct hkpBallSocketConstraintAtom;
struct hkpConstraintAtom;
class hkpHingeConstraintData;
struct hkpSetLocalTransformsConstraintAtom;
struct hkpSetupStabilizationAtom;
struct hkpConstraintAtom
{
    enum AtomType {};   // enumerators are not in the PDB facts
    enum SolvingMethod {};   // enumerators are not in the PDB facts
    hkEnum<hkpConstraintAtom::AtomType,unsigned short> m_type;   // 0x0
};
struct hkpBallSocketConstraintAtom : public hkpConstraintAtom
{
    hkEnum<hkpConstraintAtom::SolvingMethod,unsigned char> m_solvingMethod;   // 0x2
    unsigned char m_bodiesToNotify;   // 0x3
    hkUFloat8 m_velocityStabilizationFactor;   // 0x4
    hkBool m_enableLinearImpulseLimit;   // 0x5
    float m_breachImpulse;   // 0x8
    float m_inertiaStabilizationFactor;   // 0xc
};
struct hkpSetLocalTransformsConstraintAtom : public hkpConstraintAtom
{
    hkTransformf m_transformA;   // 0x10
    hkTransformf m_transformB;   // 0x50
};
struct hkpSetupStabilizationAtom : public hkpConstraintAtom
{
    hkBool m_enabled;   // 0x2
    unsigned char m_padding[1];   // 0x3
    float m_maxLinImpulse;   // 0x4
    float m_maxAngImpulse;   // 0x8
    float m_maxAngle;   // 0xc
};
class hkpHingeConstraintData : public hkpConstraintData
{
public:
    struct Atoms;
    // havok/source/physics/constraint/data/hinge/hkphingeconstraintdata.h:41  (size 0xc0)
    struct Atoms
    {
        hkpSetLocalTransformsConstraintAtom m_transforms;   // 0x0
        hkpSetupStabilizationAtom m_setupStabilization;   // 0x90
        hkp2dAngConstraintAtom m_2dAng;   // 0xa0
        hkpBallSocketConstraintAtom m_ballSocket;   // 0xb0
    };
    void setInBodySpace(hkVector4f const & pivotA, hkVector4f const & pivotB, hkVector4f const & axisA, hkVector4f const & axisB);   // the target
    hkpHingeConstraintData::Atoms m_atoms;   // 0x20
};

typedef hkpHingeConstraintData hkl_t0;
typedef hkpConstraintData hkl_t1;
typedef hkpHingeConstraintData::Atoms hkl_t2;
typedef hkpSetLocalTransformsConstraintAtom hkl_t3;
typedef hkpConstraintAtom hkl_t4;
typedef hkpSetupStabilizationAtom hkl_t5;
typedef hkp2dAngConstraintAtom hkl_t6;
typedef hkpBallSocketConstraintAtom hkl_t7;

void hkpHingeConstraintData::setInBodySpace(hkVector4f const & pivotA, hkVector4f const & pivotB, hkVector4f const & axisA, hkVector4f const & axisB)
{
    hkRotationf& rA = m_atoms.m_transforms.m_transformA.getRotation();
    hkRotationf& rB = m_atoms.m_transforms.m_transformB.getRotation();
    m_atoms.m_transforms.m_transformA.setTranslation(pivotA);
    m_atoms.m_transforms.m_transformB.setTranslation(pivotB);

    rA.getColumn<0>() = axisA;
    rA.getColumn<0>().normalize<3>();
    hkVector4f perp; hkVector4Util::calculatePerpendicularVector(rA.getColumn<0>(), perp);
    rA.getColumn<1>() = perp;
    perp.normalize<3>();
    rA.getColumn<1>() = perp;
    rA.getColumn<2>().setCross(rA.getColumn<0>(), rA.getColumn<1>());


    rB.getColumn<0>() = axisB;
    rB.getColumn<0>().normalize<3>();
    hkVector4Util::calculatePerpendicularVector(rB.getColumn<0>(), rB.getColumn<1>());
    rB.getColumn<1>().normalize<3>();
    hkVector4f cB; cB.setCross(rB.getColumn<0>(), rB.getColumn<1>());
    rB.getColumn<2>() = cB;
}
}   // namespace ns_hkpHingeConstraintData_setInBodySpace
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x14192eac0  Havok/physics/constraint/data/hinge/hkpHingeConstraintData.cpp:29
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace ns_hkpHingeConstraintData_setInWorldSpace {
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf

extern const __declspec(align(16)) int hkMath_hkSse_floatThree[4];
extern const __declspec(align(16)) int hkMath_hkSse_floatHalf[4];

class hkpHingeConstraintData
{
public:
    struct Atoms
    {
        unsigned short m_atomsType;
        unsigned char  m_pad02[0x0E];
        hkTransformf   m_transformA;
        hkTransformf   m_transformB;
    };

    void setInWorldSpace(hkTransformf const& bodyATransform,
                         hkTransformf const& bodyBTransform,
                         hkVector4f const& pivot,
                         hkVector4f const& axis);

    unsigned char m_base[0x20];
    Atoms m_atoms;
};

// src: PC_PDB_2019 0x14192eac0
void hkpHingeConstraintData::setInWorldSpace(
    hkTransformf const& bodyATransform,
    hkTransformf const& bodyBTransform,
    hkVector4f const& pivot,
    hkVector4f const& axis)
{
    hkVector4f perpToAxle2;
    hkVector4f perpToAxle1;
    hkVector4Util::calculatePerpendicularVector(axis, perpToAxle1);
    perpToAxle1.normalize<3>();
    perpToAxle2.setCross(axis, perpToAxle1);

    m_atoms.m_transformA.getRotation().getColumn<0>().setRotatedInverseDir(bodyATransform.getRotation(), axis);
    m_atoms.m_transformA.getRotation().getColumn<1>().setRotatedInverseDir(bodyATransform.getRotation(), perpToAxle1);
    m_atoms.m_transformA.getRotation().getColumn<2>().setRotatedInverseDir(bodyATransform.getRotation(), perpToAxle2);
    m_atoms.m_transformA.getTranslation().setTransformedInversePos(bodyATransform, pivot);

    m_atoms.m_transformB.getRotation().getColumn<0>().setRotatedInverseDir(bodyBTransform.getRotation(), axis);
    m_atoms.m_transformB.getRotation().getColumn<1>().setRotatedInverseDir(bodyBTransform.getRotation(), perpToAxle1);
    m_atoms.m_transformB.getRotation().getColumn<2>().setRotatedInverseDir(bodyBTransform.getRotation(), perpToAxle2);
    m_atoms.m_transformB.getTranslation().setTransformedInversePos(bodyBTransform, pivot);
}
}   // namespace ns_hkpHingeConstraintData_setInWorldSpace
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x14192ec90  Havok/physics/constraint/data/hinge/hkpHingeConstraintData.cpp:128
// Slot 60 of NiFloatInterpolator (RTTI): always returns true.
int hkpHingeConstraintData_getType()
{
    return 1;
}

// @f4 0x14192eca0  Havok/physics/constraint/data/hinge/hkpHingeConstraintData.cpp:115
namespace ns_hkpHingeConstraintData_isValid {
extern float real_3727c5ac;

bool hkRotationf_isOrthonormal(void* target, float tolerance);

struct Check {
    float unk00;
    float unk04;
    float unk08;
};

struct Object {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    Check check30;
    uint32_t unk3c;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    Check check70;
    uint32_t unk7c;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint16_t unkB0;
    uint8_t flagB2;
    uint8_t unkB3;
    uint32_t unkB4;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint16_t unkD0;
    uint8_t flagD2;
};

bool* hkpHingeConstraintData_isValid(Object* object, bool* result)
{
    if (object->flagD2 == 0 && object->flagB2 == 0) {
        *result = false;
        return result;
    }

    bool passed = hkRotationf_isOrthonormal(&object->check30, real_3727c5ac)
               && hkRotationf_isOrthonormal(&object->check70, real_3727c5ac);
    *result = passed;
    return result;
}
}   // namespace ns_hkpHingeConstraintData_isValid

// @f4 0x14192ed30  Havok/physics/constraint/data/hinge/hkpHingeConstraintData.cpp:108
namespace ns_hkpHingeConstraintData_getConstraintInfo {
struct hkpHingeConstraintData;

struct hkpHingeConstraintData
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

void hkpConstraintData_getConstraintInfoUtil(void*, int, void*);

void hkpHingeConstraintData_getConstraintInfo(hkpHingeConstraintData* apArg1, void* infoOut)
{
    hkpConstraintData_getConstraintInfoUtil(&apArg1->m20, 0xc0, infoOut);
}
}   // namespace ns_hkpHingeConstraintData_getConstraintInfo

// @f4 0x14192ed50  Havok/physics/constraint/data/hinge/hkpHingeConstraintData.cpp:69
namespace ns_hkpHingeConstraintData_setBreachImpulse {
// src: REASONED 0x14192ed50 - the neighbouring vtable slot (0x14192ed60) returns the float stored
// here from the same offset, so this slot is the setter that pairs with it.

class hkpConstraintData
{
public:
    virtual ~hkpConstraintData();

private:
    unsigned __int64 m_state[3];
};

class hkpHingeConstraintData : public hkpConstraintData
{
public:
    virtual void setBreachImpulse(float value);

    struct Atoms
    {
        unsigned __int64 m_state[0x17];
        float m_breachImpulse;
    };

    Atoms m_atoms;
};

void hkpHingeConstraintData::setBreachImpulse(float breachImpulse)
{
    m_atoms.m_breachImpulse = breachImpulse;
}
}   // namespace ns_hkpHingeConstraintData_setBreachImpulse

// @f4 0x14192ed60  Havok/physics/constraint/data/hinge/hkpHingeConstraintData.cpp:74
namespace ns_hkpHingeConstraintData_getBreachImpulse {
struct hkpHingeConstraintData;

struct hkpHingeConstraintData
{
    uint8_t pad0[0xd8];
    float m_atoms_m_ballSocket_m_breachImpulse; // +0xd8
};


float hkpHingeConstraintData_getBreachImpulse(const hkpHingeConstraintData* apArg1)
{
    return apArg1->m_atoms_m_ballSocket_m_breachImpulse;
}
}   // namespace ns_hkpHingeConstraintData_getBreachImpulse

// @f4 0x14192ed70  Havok/physics/constraint/data/hinge/hkpHingeConstraintData.cpp:79
namespace ns_hkpHingeConstraintData_setBodyToNotify {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

class hkpHingeConstraintData
{
public:
    uint8_t unknown008[0xcb];
    uint8_t notifiedBodyIndex;

    virtual void setBodyToNotify(int bodyIdx);
};

void hkpHingeConstraintData_setBodyToNotify(hkpHingeConstraintData* object, int bodyIdx)
{
    object->notifiedBodyIndex = (uint8_t)(1 << bodyIdx);
}
}   // namespace ns_hkpHingeConstraintData_setBodyToNotify

// @f4 0x14192ed90  Havok/physics/constraint/data/hinge/hkpHingeConstraintData.cpp:87
namespace ns_hkpHingeConstraintData_getNotifiedBodyIndex {
struct hkpHingeConstraintData
{
    uint8_t unk00[0xd3];
    uint8_t m_atoms_m_ballSocket_m_bodiesToNotify;
};

uint32_t hkpHingeConstraintData_getNotifiedBodyIndex(const hkpHingeConstraintData* obj)
{
    return obj->m_atoms_m_ballSocket_m_bodiesToNotify >> 1;
}
}   // namespace ns_hkpHingeConstraintData_getNotifiedBodyIndex

// @f4 0x14192eda0  Havok/physics/constraint/data/hinge/hkpHingeConstraintData.cpp:136
namespace ns_hkpHingeConstraintData_setSolvingMethod {
// src: PC_PDB_2019 0x14192eda0
// hkpHingeConstraintData::setSolvingMethod
// Selects the solving mode by setting the two atom bytes.

class hkpConstraintAtom
{
public:
	enum SolvingMethod
	{
		SOLVING_METHOD_0 = 0,
		SOLVING_METHOD_1 = 1
	};
};

class hkpHingeConstraintData
{
public:
	virtual void setSolvingMethod(hkpConstraintAtom::SolvingMethod method);

	char m_prefix[0xaa];        // 0x8 .. 0xb1
	unsigned char m_atomByte;   // 0xb2
	char m_gap[0x1f];           // 0xb3 .. 0xd1
	unsigned char m_flagByte;   // 0xd2
};

void hkpHingeConstraintData::setSolvingMethod(hkpConstraintAtom::SolvingMethod method)
{
	switch (method)
	{
	case hkpConstraintAtom::SOLVING_METHOD_0:
		m_atomByte = 1;
		m_flagByte = 0;
		break;
	case hkpConstraintAtom::SOLVING_METHOD_1:
		m_atomByte = 0;
		m_flagByte = 1;
		break;
	}
}
}   // namespace ns_hkpHingeConstraintData_setSolvingMethod

// @f4 0x14192edd0  Havok/physics/constraint/data/hinge/hkpHingeConstraintData.cpp:165
namespace ns_hkpHingeConstraintData_getInertiaStabilizationFactor {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0xdc];
    int mdc; // +0xdc
};

struct Object2
{
    int m0; // +0x0
};

struct Object3
{
    int m0; // +0x0
};


Object2* hkpHingeConstraintData_getInertiaStabilizationFactor(Object* apArg1, Object2* apArg2, Object3* inertiaStabilizationFactorOut)
{
    int value = apArg1->mdc;
    apArg2->m0 = 0;
    inertiaStabilizationFactorOut->m0 = value;
    return apArg2;
}
}   // namespace ns_hkpHingeConstraintData_getInertiaStabilizationFactor

// @f4 0x14192edf0  Havok/physics/constraint/data/hinge/hkpHingeConstraintData.cpp:174
namespace ns_hkpHingeConstraintData_setInertiaStabilizationFactor {
// The clamp bound is the shared one-float constant at this address.
extern float real_3f800000;

// A local pointer to a volatile float keeps the parameter's spill/reload visible.
// The volatile qualification lives in this typedef, outside the function body.
typedef float volatile volatile_float;

// Minimal stand-in for hkpHingeConstraintData (Q5 debt): only the field the
// function touches is given a meaningful name.
struct hkpHingeConstraintData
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
    __int64 m_qc8;
    __int64 m_qd0;
    float m_qd8;
    float m_inertiaStabilizationFactor;
};

// src: PC_PDB_2019 0x14192edf0
int* hkpHingeConstraintData_setInertiaStabilizationFactor(hkpHingeConstraintData* object, int* result, float value)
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
}   // namespace ns_hkpHingeConstraintData_setInertiaStabilizationFactor

// @f4 0x14192ee40  Havok/physics/constraint/data/hinge/hkpHingeConstraintData.cpp:94
struct SizeInfo
{
    uint32_t size;
    uint32_t kind;
};

void hkpHingeConstraintData_getRuntimeInfo(uint32_t unused, uint8_t flag, SizeInfo* info)
{
    if (flag)
    {
        info->kind = 5;
        info->size = 0x28;
    }
    else
    {
        info->size = 0;
        info->kind = 0;
    }
}

// @f4 0x14192ee60  Havok/physics/constraint/data/hinge/hkpHingeConstraintData.h:51
#pragma push_macro("HK_FORCE_INLINE")
#pragma push_macro("HK_REAL_HIGH")
#pragma push_macro("HK_REAL_MAX")
namespace ns_hkpHingeConstraintData_Atoms_ctor {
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
struct hkp2dAngConstraintAtom : public hkpConstraintAtom {
    HK_FORCE_INLINE hkp2dAngConstraintAtom() : hkpConstraintAtom(TYPE_2D_ANG) {}
    unsigned char m_freeRotationAxis;        // +02
    unsigned char m_padding[13];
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

// A hinge: a ball socket that turns about one axis only.  src: PC_PDB_2019 (class name)
class hkpHingeConstraintData {
public:
    // The atoms, in solver order.  src: PC_PDB_2019 (struct name); members src: modding community (Havok headers)
    struct __declspec(align(16)) Atoms {
        Atoms();
        hkpSetLocalTransformsConstraintAtom m_transforms;     // +00
        hkpSetupStabilizationAtom m_setupStabilization;       // +90
        hkp2dAngConstraintAtom m_2dAng;                       // +A0
        hkpBallSocketConstraintAtom m_ballSocket;             // +B0
    };
};

// Each atom sets its own defaults.  src: PC_PDB_2019 0x14192ee60
hkpHingeConstraintData::Atoms::Atoms()
{
}
}   // namespace ns_hkpHingeConstraintData_Atoms_ctor
#pragma pop_macro("HK_FORCE_INLINE")
#pragma pop_macro("HK_REAL_HIGH")
#pragma pop_macro("HK_REAL_MAX")

// @f4 0x14192ef10  Havok/physics/constraint/data/hinge/hkpHingeConstraintData.h:69
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkpHingeConstraintData_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x14192ef60
namespace ns_hkpHingeConstraintData_scalar_deleting_dtor {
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
}   // namespace ns_hkpHingeConstraintData_scalar_deleting_dtor
