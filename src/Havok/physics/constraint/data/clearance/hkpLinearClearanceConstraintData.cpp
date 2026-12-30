// Functions of Havok/physics/constraint/data/clearance/hkpLinearClearanceConstraintData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <emmintrin.h>
#include <math.h>
#include <stdint.h>
#include "havok_base.h"
#include "types/hkpLinLimitConstraintAtom.h"

// @f4 0x141f730b0  Havok/physics/constraint/data/clearance/hkpLinearClearanceConstraintData.cpp:67
struct Obj
{
    char pad00[0x94];
    int16_t a;     // 0x94
    int16_t b;     // 0x96
};

Obj* hkpLinearClearanceConstraintData_Atoms_ctor_hkFinishLoadedObjectFlag(Obj* self, int flag)
{
    self->a = -1;
    self->b = -1;
    if (flag)
    {
        self->a = 0x70;
        self->b = 0x74;
    }
    return self;
}

// @f4 0x141f730e0  Havok/physics/constraint/data/clearance/hkpLinearClearanceConstraintData.cpp:15
namespace ns_hkpLinearClearanceConstraintData_ctor {

extern "C" const unsigned char hkpLinearClearanceConstraintData_vftable[];
extern "C" const hkVector4f g_vectorfConstants_29_m128_f32_0;
extern "C" const hkVector4f g_vectorfConstants_30_m128_f32_0;
extern "C" const hkVector4f g_vectorfConstants_31_m128_f32_0;




struct hkpConstraintAtom
{
    unsigned short m_type;
};

struct __declspec(align(16)) hkpSetLocalTransformsConstraintAtom : hkpConstraintAtom
{
    hkTransformf m_transformA;
    hkTransformf m_transformB;
};


struct hkpConstraintMotor;

struct hkpLinMotorConstraintAtom : hkpConstraintAtom
{
    hkBool m_isEnabled;
    unsigned char m_motorAxis;
    __int16 m_initializedOffset;
    __int16 m_previousTargetPositionOffset;
    float m_targetPosition;
    hkpConstraintMotor* m_motor;

    void setDefaults()
    {
        m_isEnabled = true;
        m_initializedOffset = -1;
        m_previousTargetPositionOffset = -1;
    }
};

struct hkpLinFrictionConstraintAtom : hkpConstraintAtom
{
    hkBool m_isEnabled;
    unsigned char m_frictionAxis;
    float m_maxFrictionForce;
    unsigned char m_padding[8];
};

struct hkpAngConstraintAtom : hkpConstraintAtom
{
    unsigned char m_firstConstrainedAxis;
    unsigned char m_numConstrainedAxes;
    unsigned char m_padding[12];
};

struct hkpLinLimitConstraintAtom : hkpConstraintAtom
{
    unsigned char m_axisIndex;
    float m_min;
    float m_max;
    unsigned char m_padding[4];
};

// src: PDB 1.10.155
struct hkBaseObject
{
    const void* __vftable;
};

struct hkReferencedObject : hkBaseObject
{
    unsigned int m_memSizeAndRefCount;
};

struct hkpConstraintData : hkReferencedObject
{
    unsigned __int64 m_userData;
};

struct hkpLinearClearanceConstraintData : hkpConstraintData
{
    struct __declspec(align(16)) Atoms
    {
        hkpSetLocalTransformsConstraintAtom m_transforms;
        hkpLinMotorConstraintAtom m_motor;
        hkpLinFrictionConstraintAtom m_friction0;
        hkpLinFrictionConstraintAtom m_friction1;
        hkpLinFrictionConstraintAtom m_friction2;
        hkpAngConstraintAtom m_ang;
        hkpLinLimitConstraintAtom m_linLimit0;
        hkpLinLimitConstraintAtom m_linLimit1;
        hkpLinLimitConstraintAtom m_linLimit2;
    };

    Atoms m_atoms;

    hkpLinearClearanceConstraintData* hkpLinearClearanceConstraintData_ctor();
};

// hkpLinearClearanceConstraintData::hkpLinearClearanceConstraintData  // src: PDB 1.10.155
hkpLinearClearanceConstraintData* hkpLinearClearanceConstraintData::hkpLinearClearanceConstraintData_ctor()
{
    m_memSizeAndRefCount = 0xffff0001;
    __vftable = hkpLinearClearanceConstraintData_vftable;
    m_userData = 0;

    m_atoms.m_transforms.m_type = 2;
    m_atoms.m_motor.m_type = 11;
    m_atoms.m_motor.setDefaults();

    m_atoms.m_friction0.m_type = 10;
    m_atoms.m_friction0.m_isEnabled = true;
    m_atoms.m_friction1.m_type = 10;
    m_atoms.m_friction1.m_isEnabled = true;
    m_atoms.m_friction2.m_type = 10;
    m_atoms.m_friction2.m_isEnabled = true;

    m_atoms.m_ang.m_type = 13;
    m_atoms.m_linLimit0.m_type = 9;
    m_atoms.m_linLimit1.m_type = 9;
    m_atoms.m_linLimit2.m_type = 9;

    m_atoms.m_transforms.m_transformA.setIdentity();
    m_atoms.m_transforms.m_transformB.setIdentity();

    m_atoms.m_linLimit0.m_min = 0.0f;
    m_atoms.m_linLimit0.m_max = 0.0f;
    m_atoms.m_linLimit0.m_axisIndex = 0;

    m_atoms.m_linLimit1.m_min = 0.0f;
    m_atoms.m_linLimit1.m_max = 0.0f;
    m_atoms.m_linLimit1.m_axisIndex = 1;

    m_atoms.m_linLimit2.m_min = 0.0f;
    m_atoms.m_linLimit2.m_max = 0.0f;
    m_atoms.m_linLimit2.m_axisIndex = 2;

    m_atoms.m_friction0.m_maxFrictionForce = 0.0f;
    m_atoms.m_friction0.m_frictionAxis = 0;

    m_atoms.m_friction1.m_maxFrictionForce = 0.0f;
    m_atoms.m_friction1.m_frictionAxis = 1;

    m_atoms.m_friction2.m_maxFrictionForce = 0.0f;
    m_atoms.m_friction2.m_frictionAxis = 2;

    m_atoms.m_motor.m_isEnabled = false;
    m_atoms.m_motor.m_motorAxis = 0;
    m_atoms.m_motor.m_initializedOffset = 0x70;
    m_atoms.m_motor.m_previousTargetPositionOffset = 0x74;
    m_atoms.m_motor.m_targetPosition = 0.0f;
    m_atoms.m_motor.m_motor = 0;

    m_atoms.m_ang.m_firstConstrainedAxis = 0;
    m_atoms.m_ang.m_numConstrainedAxes = 3;

    return this;
}
}   // namespace ns_hkpLinearClearanceConstraintData_ctor

// @f4 0x141f73260  Havok/physics/constraint/data/clearance/hkpLinearClearanceConstraintData.cpp:77
namespace ns_hkpLinearClearanceConstraintData_dtor {


template <class T>
class hkRefPtr
{
public:
    ~hkRefPtr() throw()
    {
        hkReferencedObject* p = m_pntr;
        if (p)
            p->removeReference();
    }
    T* m_pntr;
};

class hkpConstraintData : public hkReferencedObject
{
public:
    virtual ~hkpConstraintData() throw() {}

    char pad10[0x20 - 0x10];
};

struct Atoms
{
    ~Atoms() throw() {}
    char atomsPad[0xc0 - 0x20];
    hkRefPtr<hkReferencedObject> m_ref;
    char tail[0x140 - 0xc8];
};

class hkpLinearClearanceConstraintData : public hkpConstraintData
{
public:
    virtual ~hkpLinearClearanceConstraintData() throw();
    Atoms m_atoms;
};

hkpLinearClearanceConstraintData::~hkpLinearClearanceConstraintData() throw()
{
}
}   // namespace ns_hkpLinearClearanceConstraintData_dtor

// @f4 0x141f732e0  Havok/physics/constraint/data/clearance/hkpLinearClearanceConstraintData.cpp:87
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace ns_hkpLinearClearanceConstraintData_setInWorldSpace {
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf

class hkpLinearClearanceConstraintData {
public:
    enum Type { TYPE_PRISMATIC, TYPE_CYLINDRICAL, TYPE_PLANAR };
    void setInWorldSpace(Type, const hkTransformf&, const hkTransformf&,
                         const hkVector4f&, const hkVector4f&, const hkVector4f&);
    void setInBodySpace(Type, const hkVector4f&, const hkVector4f&, const hkVector4f&,
                        const hkVector4f&, const hkVector4f&, const hkVector4f&);
};

// src: PC_PDB_2019 0x141f732e0
void hkpLinearClearanceConstraintData::setInWorldSpace(Type type, const hkTransformf& bodyATransform,
    const hkTransformf& bodyBTransform, const hkVector4f& pivot, const hkVector4f& axis1, const hkVector4f& axis2) {
    hkVector4f lpA, lpB, l1A, l1B, l2A, l2B;
    l1A.setRotatedInverseDir(bodyATransform.getRotation(), axis1);
    l1A.normalize<3>();
    l2A.setRotatedInverseDir(bodyATransform.getRotation(), axis2);
    l2A.normalize<3>();
    lpA.setTransformedInversePos(bodyATransform, pivot);
    l1B.setRotatedInverseDir(bodyBTransform.getRotation(), axis1);
    l1B.normalize<3>();
    l2B.setRotatedInverseDir(bodyBTransform.getRotation(), axis2);
    l2B.normalize<3>();
    lpB.setTransformedInversePos(bodyBTransform, pivot);
    setInBodySpace(type, lpA, lpB, l1A, l1B, l2A, l2B);
}
}   // namespace ns_hkpLinearClearanceConstraintData_setInWorldSpace
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x141f73550  Havok/physics/constraint/data/clearance/hkpLinearClearanceConstraintData.cpp:101
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatOne")
#pragma push_macro("hkSse_floatThree")
#pragma push_macro("hkSse_pi")
#pragma push_macro("hkSse_piOver2")
#pragma push_macro("hkSse_signMask")
namespace ns_hkpLinearClearanceConstraintData_setInBodySpace {
#define hkSse_floatOne hkMath_hkSse_floatOne
#define hkSse_signMask hkMath_hkSse_signMask
#define hkSse_pi hkMath_hkSse_pi
#define hkSse_piOver2 hkMath_hkSse_piOver2
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf

extern __declspec(align(16)) const hkInt32 hkMath_hkSse_floatThree[4];
extern __declspec(align(16)) const hkInt32 hkMath_hkSse_floatHalf[4];

__forceinline static hkQuadFloat32 __cdecl quadRsqrt(const hkQuadFloat32& r)
{
	const hkQuadFloat32 e = _mm_rsqrt_ps(r);
	const hkQuadFloat32 he = _mm_mul_ps(*(__m128*)hkMath_hkSse_floatHalf, e);
	const hkQuadFloat32 ree = _mm_mul_ps(_mm_mul_ps(r, e), e);
	return _mm_mul_ps(he, _mm_sub_ps(*(__m128*)hkMath_hkSse_floatThree, ree));
}

template <hkMathAccuracyMode A>
__forceinline static hkSingleFloat32 sqrtInv(hkSimdFloat32Parameter self)
{
	const hkSingleFloat32 equalsZero = _mm_cmple_ps(self.m_real, _mm_setzero_ps());
	hkSimdFloat32 selfNonZero = self;
	hkSingleFloat32 e;
	switch (A)
	{
		case HK_ACC_23_BIT: e = quadRsqrt(selfNonZero.m_real); break;
		case HK_ACC_12_BIT: e = _mm_rsqrt_ps(selfNonZero.m_real); break;
		default: e = _mm_div_ps(g_vectorfConstants[HK_QUADREAL_1], _mm_sqrt_ps(selfNonZero.m_real)); break;
	}
	return _mm_andnot_ps(equalsZero, e);
}

class hkpLinearClearanceConstraintData
{
public:
	enum Type
	{
		TYPE_0 = 0,
		TYPE_1 = 1,
		TYPE_2 = 2
	};

	struct Atoms
	{
		unsigned short m_transformsAtomType;
		unsigned short m_transformsAtomPad;
		unsigned int m_transformsAtomFlags[3];

		hkTransformf m_transformA;
		hkTransformf m_transformB;

		unsigned char m_atomsTail[0x4b];

		unsigned char m_linLimitPad;
	};

	void setInBodySpace(Type type, hkVector4f const& pivotA, hkVector4f const& pivotB,
	                    hkVector4f const& axis1A, hkVector4f const& axis1B,
	                    hkVector4f const& axis2A, hkVector4f const& axis2B);

	void* m_vtable;
	int m_userData;
	int m_unk0c;
	int m_unk10;
	int m_unk14;
	int m_unk18;
	int m_unk1c;
	Atoms m_atoms;
};

// src: PC_PDB_2019 0x141f73550
void hkpLinearClearanceConstraintData::setInBodySpace(Type type, hkVector4f const& pivotA,
                                                      hkVector4f const& pivotB,
                                                      hkVector4f const& axis1A,
                                                      hkVector4f const& axis1B,
                                                      hkVector4f const& axis2A,
                                                      hkVector4f const& axis2B)
{
	hkTransformf& transformA = m_atoms.m_transformA;
	hkTransformf& transformB = m_atoms.m_transformB;

	transformA.getTranslation() = pivotA;
	transformB.getTranslation() = pivotB;

	transformA.getColumn(0) = axis1A;
	transformA.getColumn(0).normalize3();
	transformA.getColumn(1) = axis2A;
	transformA.getColumn(1).normalize3();
	transformA.getColumn(2).setCross(transformA.getColumn(0), transformA.getColumn(1));

	transformB.getColumn(0) = axis1B;
	transformB.getColumn(0).normalize3();
	transformB.getColumn(1) = axis2B;
	transformB.getColumn(1).normalize3();
	transformB.getColumn(2).setCross(transformB.getColumn(0), transformB.getColumn(1));

	const hkInt8 ConstraintAxes[3] = { 3, 2, 0 };
	m_atoms.m_linLimitPad = ConstraintAxes[type];
}
}   // namespace ns_hkpLinearClearanceConstraintData_setInBodySpace
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatOne")
#pragma pop_macro("hkSse_floatThree")
#pragma pop_macro("hkSse_pi")
#pragma pop_macro("hkSse_piOver2")
#pragma pop_macro("hkSse_signMask")

// @f4 0x141f73750  Havok/physics/constraint/data/clearance/hkpLinearClearanceConstraintData.cpp:122
class Shared
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void Destroy();

    union
    {
        volatile long state;        // 0x08
        struct
        {
            uint16_t count;
            uint16_t extra;
        };
    };

    void AddRef() throw()
    {
        if (extra)
        {
            long old, desired;
            do
            {
                old = state;
                desired = old ^ (((old + 1) ^ old) & 0xffff);
            } while (_InterlockedCompareExchange(&state, desired, old) != old);
        }
    }

    void Release() throw()
    {
        if (extra)
        {
            long old, desired;
            do
            {
                old = state;
                desired = old ^ (((old - 1) ^ old) & 0xffff);
            } while (_InterlockedCompareExchange(&state, desired, old) != old);
            if ((uint16_t)desired == 0)
                Destroy();
        }
    }
};

struct Holder
{
    char pad[0xc0];
    Shared* ptr;
};

void hkpLinearClearanceConstraintData_setMotor(Holder* self, Shared* incoming)
{
    if (incoming)
        incoming->AddRef();
    Shared* old = self->ptr;
    if (old)
        old->Release();
    self->ptr = incoming;
}

// @f4 0x141f73820  Havok/physics/constraint/data/clearance/hkpLinearClearanceConstraintData.cpp:159
// Returns the constraint-data type identifier for this constraint.
int hkpLinearClearanceConstraintData_getType()
{
    return 0x19;
}

// @f4 0x141f73830  Havok/physics/constraint/data/clearance/hkpLinearClearanceConstraintData.cpp:150
namespace ns_hkpLinearClearanceConstraintData_isValid {

extern float real_3727c5ac; // 1e-5f


class hkpConstraintData
{
public:
    virtual ~hkpConstraintData();
};


class hkpLinearClearanceConstraintData : public hkpConstraintData
{
public:
    virtual hkBool isValid() const;
    char pad08[0x28];
    hkRotationf m_rotationA;   // +0x30
    char pad60[0x10];
    hkRotationf m_rotationB;   // +0x70
    char padA0[0x5b];
    unsigned char m_type;      // +0xfb
    char padFC[0x0c];
    hkpLinLimitConstraintAtom m_linLimit0; // +0x108
    hkpLinLimitConstraintAtom m_linLimit1; // +0x118
    hkpLinLimitConstraintAtom m_linLimit2; // +0x128
};

hkBool hkpLinearClearanceConstraintData::isValid() const
{
    return m_rotationA.isOrthonormal() && m_rotationB.isOrthonormal() &&
           m_linLimit0.m_max >= m_linLimit0.m_min &&
           m_linLimit1.m_max >= m_linLimit1.m_min &&
           m_linLimit2.m_max >= m_linLimit2.m_min &&
           m_type <= 3;
}
}   // namespace ns_hkpLinearClearanceConstraintData_isValid

// @f4 0x141f738d0  Havok/physics/constraint/data/clearance/hkpLinearClearanceConstraintData.cpp:137
void hkpConstraintData_getConstraintInfoUtil(void* dest, uint32_t size, const void* src);

void hkpLinearClearanceConstraintData_getConstraintInfo(void* object, const void* src)
{
    hkpConstraintData_getConstraintInfoUtil(static_cast<char*>(object) + 0x20, 0x118, src);
}

// @f4 0x141f738f0  Havok/physics/constraint/data/clearance/hkpLinearClearanceConstraintData.cpp:142
struct Object;

struct Object
{
    int m0; // +0x0
    int m4; // +0x4
};


void hkpLinearClearanceConstraintData_getRuntimeInfo(void* apArg1, void* apArg2, Object* apArg3)
{
    apArg3->m4 = 0xe;
    apArg3->m0 = 0x78;
}

// @f4 0x141f73900  Havok/physics/constraint/data/clearance/hkpLinearClearanceConstraintData.h:70
// The numbers registered on the object: a kind word and a table of small
// 0x10-byte parameter slots.  The slots are volatile: each one is published as
// it is written and read back without further synchronisation.
// src: reasoned name
struct InitTarget {
    volatile uint16_t kind;                 // 0x000
    unsigned char unknown002[0x8e];
    volatile uint16_t rangeValue;           // 0x090
    volatile uint8_t rangeEnabled;          // 0x092
    unsigned char unknown093[1];
    volatile int16_t rangeLow;             // 0x094
    volatile int16_t rangeHigh;            // 0x096
    unsigned char unknown098[0x10];
    volatile uint16_t slotA8Value;          // 0x0a8
    volatile uint8_t slotA8Enabled;         // 0x0aa
    unsigned char unknown0ab[0x0d];
    volatile uint16_t slotB8Value;          // 0x0b8
    volatile uint8_t slotB8Enabled;         // 0x0ba
    unsigned char unknown0bb[0x0d];
    volatile uint16_t slotC8Value;          // 0x0c8
    volatile uint8_t slotC8Enabled;         // 0x0ca
    unsigned char unknown0cb[0x0d];
    volatile uint16_t slotD8Value;          // 0x0d8
    unsigned char unknown0da[0x0e];
    volatile uint16_t slotE8Value;          // 0x0e8
    unsigned char unknown0ea[0x0e];
    volatile uint16_t slotF8Value;          // 0x0f8
    unsigned char unknown0fa[0x0e];
    volatile uint16_t slot108Value;         // 0x108
};

// Initialises the object's parameter table and returns it.  src: reasoned name
InitTarget* hkpLinearClearanceConstraintData_Atoms_ctor(InitTarget* self)
{
    self->kind = 2;
    self->rangeValue = 0xb;
    self->rangeEnabled = 1;
    self->rangeLow = -1;
    self->rangeHigh = -1;

    self->slotA8Value = 0xa;
    self->slotA8Enabled = 1;
    self->slotB8Value = 0xa;
    self->slotB8Enabled = 1;
    self->slotC8Value = 0xa;
    self->slotC8Enabled = 1;

    self->slotD8Value = 0xd;
    self->slotE8Value = 9;
    self->slotF8Value = 9;
    self->slot108Value = 9;
    return self;
}

// @f4 0x141f73990  Havok/physics/constraint/data/clearance/hkpLinearClearanceConstraintData.h:75
// Returns its argument unchanged.
void* hkpLinearClearanceConstraintData_Atoms_getAtoms(void* object)
{
    return object;
}

// @f4 0x141f739a0  Havok/physics/constraint/data/clearance/hkpLinearClearanceConstraintData.h:167
// Returns its argument unchanged.
void* hkpLinearClearanceConstraintData_getRuntime(void* object)
{
    return object;
}

// @f4 0x141f739b0  Havok/physics/constraint/data/clearance/hkpLinearClearanceConstraintData.h:78
// src: reasoned - constant getter
int hkpLinearClearanceConstraintData_Atoms_getSizeOfAllAtoms()
{
    return 0x118;
}
