// Functions of Havok/physics/constraint/data/ragdolllimits/hkpRagdollLimitsData in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include <intrin.h>
#include <new>
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/ThreadData.h"
#include "shared/hkObj.h"
#include "types/hkpConeLimitConstraintAtom.h"
#include "types/hkpConstraintAtom.h"
#include "types/hkpConstraintData.h"
#include "types/hkpTwistLimitConstraintAtom.h"

// @f4 0x14192c4a0  Havok/physics/constraint/data/ragdolllimits/hkpRagdollLimitsData.cpp:49
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace ns_hkpRagdollLimitsData_setInWorldSpace {

#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf

class hkpRagdollLimitsData;
struct hkpSetLocalRotationsConstraintAtom;
struct hkpSetLocalRotationsConstraintAtom : public hkpConstraintAtom
{
    hkRotationf m_rotationA;   // 0x10
    hkRotationf m_rotationB;   // 0x40
};
class hkpRagdollLimitsData : public hkpConstraintData
{
public:
    struct Atoms;
    struct Atoms
    {
        hkpSetLocalRotationsConstraintAtom m_rotations;   // 0x0
        hkpTwistLimitConstraintAtom m_twistLimit;   // 0x70
        hkpConeLimitConstraintAtom m_coneLimit;   // 0x90
        hkpConeLimitConstraintAtom m_planesLimit;   // 0xb0
    };
    hkpRagdollLimitsData::Atoms m_atoms;   // 0x20
public:
    void setInWorldSpace(hkTransformf const & bodyATransform, hkTransformf const & bodyBTransform, hkVector4f const & twistAxisW, hkVector4f const & planeAxisW);
};


// src: havokstuff 2014SDK Common/Base/Math/Types/Sse/hkSseMathTypes.h:136 HK_TRANSPOSE3f (macro rewritten as an inline function)
static __forceinline void transpose3(hkVector4f& _a, hkVector4f& _b, hkVector4f& _c)
{
    const hkQuadFloat32 _tmp = _mm_unpacklo_ps(_a.m_quad,_b.m_quad);
    const hkQuadFloat32 _ctmp = _mm_shuffle_ps(_mm_unpackhi_ps(_a.m_quad,_b.m_quad),_c.m_quad,_MM_SHUFFLE(3,2,1,0));
    _a.m_quad = _mm_movelh_ps(_tmp,_c.m_quad);
    _b.m_quad = _mm_shuffle_ps(_mm_movehl_ps(_a.m_quad,_tmp),_c.m_quad,_MM_SHUFFLE(3,1,1,0));
    _c.m_quad = _ctmp;
}
// src: havokstuff 2014SDK Common/Base/Math/Vector/hkVector4Util.inl:878-905 hkVector4UtilImpl<hkFloat32>::rotateInversePoints (HK_FORCE_INLINE there)
static __forceinline void rotateInversePoints(const hkRotationf& t, const hkVector4f* vectorsIn, int numVectors, hkVector4f* vectorsOut)
{
    hkVector4f c1 = t.getColumn<1>();
    hkVector4f c0 = t.getColumn<0>();
    hkVector4f c2 = t.getColumn<2>();
    transpose3(c0,c1,c2);

    for( int i = 0; i < numVectors; ++i )
    {
        // src: havokstuff 2014SDK kit_include/hkPlanarPrelude.h:22348-22356 _setRotatedInverseDir body (intrinsics), y-first
        const hkQuadFloat32 b = vectorsIn[i].m_quad;
        const hkQuadFloat32 b1 = _mm_shuffle_ps( b, b, (((1) << 6) | ((1) << 4) | ((1) << 2) | ((1))));
        const hkQuadFloat32 b0 = _mm_shuffle_ps( b, b, (((0) << 6) | ((0) << 4) | ((0) << 2) | ((0))));
        const hkQuadFloat32 b2 = _mm_shuffle_ps( b, b, (((2) << 6) | ((2) << 4) | ((2) << 2) | ((2))));
        const hkQuadFloat32 r1 = _mm_mul_ps( b1, c1.m_quad );
        const hkQuadFloat32 r0 = _mm_mul_ps( b0, c0.m_quad );
        const hkQuadFloat32 r2 = _mm_mul_ps( b2, c2.m_quad );
        hkVector4f out;
        out.m_quad = _mm_add_ps( _mm_add_ps( r1, r0 ), r2 );
        vectorsOut[i] = out;
    }
}

// src: PC_PDB_2019 0x14192c4a0
void hkpRagdollLimitsData::setInWorldSpace(hkTransformf const & bodyATransform, hkTransformf const & bodyBTransform, hkVector4f const & twistAxisW, hkVector4f const & planeAxisW)
{
    hkVector4f constraintBaseInW[3];
    constraintBaseInW[0] = twistAxisW;
    constraintBaseInW[0].normalize<3>();
    constraintBaseInW[1] = planeAxisW;
    constraintBaseInW[1].normalize<3>();
    constraintBaseInW[2].setCross(constraintBaseInW[0], constraintBaseInW[1]);
    rotateInversePoints(bodyATransform.getRotation(), constraintBaseInW, 3, &m_atoms.m_rotations.m_rotationA.getColumn<0>());
    rotateInversePoints(bodyBTransform.getRotation(), constraintBaseInW, 3, &m_atoms.m_rotations.m_rotationB.getColumn<0>());
}

}   // namespace ns_hkpRagdollLimitsData_setInWorldSpace
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x14192c670  Havok/physics/constraint/data/ragdolllimits/hkpRagdollLimitsData.cpp:75
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace ns_hkpRagdollLimitsData_setInBodySpace {
// src: rebuilt from the listing and PDB layouts
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// target: ?setInBodySpace@hkpRagdollLimitsData@@QEAAXAEBVhkVector4f@@000@Z
// unit:   -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -Gd -TP
// source: Havok/Physics/Constraint/Data/RagdollLimits/hkpRagdollLimitsData.cpp (submit form: comments, line map and layout checks left out; full header: hklayout.h)
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
class hkpRagdollLimitsData;
struct hkpSetLocalRotationsConstraintAtom;
struct hkpSetLocalRotationsConstraintAtom : public hkpConstraintAtom
{
	hkRotationf m_rotationA;
	hkRotationf m_rotationB;
};
class hkpRagdollLimitsData : public hkpConstraintData
{
public:
	struct Atoms;
	struct Atoms
	{
		hkpSetLocalRotationsConstraintAtom m_rotations;
		hkpTwistLimitConstraintAtom m_twistLimit;
		hkpConeLimitConstraintAtom m_coneLimit;
		hkpConeLimitConstraintAtom m_planesLimit;
	};
	void setInBodySpace(hkVector4f const & planeAxisA, hkVector4f const & planeAxisB, hkVector4f const & twistAxisA, hkVector4f const & twistAxisB);
	hkpRagdollLimitsData::Atoms m_atoms;
};
void hkpRagdollLimitsData::setInBodySpace(hkVector4f const & planeAxisA, hkVector4f const & planeAxisB, hkVector4f const & twistAxisA, hkVector4f const & twistAxisB)
{
	hkRotationf* __restrict rAp = &m_atoms.m_rotations.m_rotationA; hkRotationf& rA = *rAp;
	hkRotationf* __restrict rBp = &m_atoms.m_rotations.m_rotationB; hkRotationf& rB = *rBp;
	rA.getColumn(0) = twistAxisA;
	rA.getColumn(0).normalize<3>();
	rA.getColumn(1) = planeAxisA;
	rA.getColumn(1).normalize<3>();
	rA.getColumn(2).setCross(rA.getColumn(0), rA.getColumn(1));
	rB.getColumn(0) = twistAxisB;
	rB.getColumn(0).normalize<3>();
	rB.getColumn(1) = planeAxisB;
	rB.getColumn(1).normalize<3>();
	rB.getColumn(2).setCross(rB.getColumn(0), rB.getColumn(1));
}
}   // namespace ns_hkpRagdollLimitsData_setInBodySpace
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x14192c880  Havok/physics/constraint/data/ragdolllimits/hkpRagdollLimitsData.cpp:126
namespace ns_hkpRagdollLimitsData_setConeLimitStabilization {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

class hkpRagdollLimitsData
{
public:
    uint8_t unknown000[0xb6];
    uint8_t m_atoms_m_coneLimit_m_memOffsetToAngleOffset;
public:
    void setConeLimitStabilization(uint8_t enabled);
};

void hkpRagdollLimitsData::setConeLimitStabilization(uint8_t enable)
{
    uint8_t value = (enable != 0);
    value <<= 4;
    m_atoms_m_coneLimit_m_memOffsetToAngleOffset = value;
}
}   // namespace ns_hkpRagdollLimitsData_setConeLimitStabilization

// @f4 0x14192c8a0  Havok/physics/constraint/data/ragdolllimits/hkpRagdollLimitsData.cpp:149
namespace ns_hkpRagdollLimitsData_getType {
class hkpRagdollLimitsData { public: virtual int getType() const; };
// src: PC_PDB_2019 0x14192c8a0
int hkpRagdollLimitsData::getType() const { return 19; }
}   // namespace ns_hkpRagdollLimitsData_getType

// @f4 0x14192c9b0  Havok/physics/constraint/data/ragdolllimits/hkpRagdollLimitsData.cpp:92
namespace ns_hkpRagdollLimitsData_getConstraintInfo {
struct hkpRagdollLimitsData;

struct hkpRagdollLimitsData
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

void hkpConstraintData_getConstraintInfoUtil(void*, int, void*);

void hkpRagdollLimitsData_getConstraintInfo(hkpRagdollLimitsData* apArg1, void* infoOut)
{
    hkpConstraintData_getConstraintInfoUtil(&apArg1->m20, 0xd0, infoOut);
}
}   // namespace ns_hkpRagdollLimitsData_getConstraintInfo

// @f4 0x14192c9d0  Havok/physics/constraint/data/ragdolllimits/hkpRagdollLimitsData.cpp:97
namespace ns_hkpRagdollLimitsData_getRuntimeInfo {
class hkpRagdollLimitsData;
struct RuntimeInfo;

struct RuntimeInfo
{
    int m_sizeOfExternalRuntime; // +0x0
    int m_numSolverResults; // +0x4
};


void hkpRagdollLimitsData_getRuntimeInfo(const hkpRagdollLimitsData* apArg1, void* wantRuntime, RuntimeInfo* infoOut)
{
    infoOut->m_numSolverResults = 3;
    infoOut->m_sizeOfExternalRuntime = 0x1c;
}
}   // namespace ns_hkpRagdollLimitsData_getRuntimeInfo

// @f4 0x14192c9e0  Havok/common/base/types/hkBaseTypes.h:749
// src: PC_PDB_2019 0x14192c9e0
struct hkEnum_hkpConeLimitConstraintAtom_MeasurementMode_unsigned_char_ctor
{
    hkEnum_hkpConeLimitConstraintAtom_MeasurementMode_unsigned_char_ctor();
};

hkEnum_hkpConeLimitConstraintAtom_MeasurementMode_unsigned_char_ctor::hkEnum_hkpConeLimitConstraintAtom_MeasurementMode_unsigned_char_ctor()
{
}

// @f4 0x14192c9f0  Havok/physics/constraint/data/ragdolllimits/hkpRagdollLimitsData.h:55
namespace ns_hkpRagdollLimitsData_Atoms_ctor {
struct Atoms;

struct Atoms
{
    unsigned short m_rotations_m_type; // +0x0
    uint8_t pad2[0x6e];
    unsigned short m_twistLimit_m_type; // +0x70
    unsigned char m_twistLimit_m_isEnabled; // +0x72
    uint8_t pad73[0x1d];
    unsigned short m_coneLimit_m_type; // +0x90
    unsigned char m_coneLimit_m_isEnabled; // +0x92
    uint8_t pad93[0x3];
    unsigned char m_coneLimit_m_memOffsetToAngleOffset; // +0x96
    uint8_t pad97[0x19];
    unsigned short m_planesLimit_m_type; // +0xb0
    unsigned char m_planesLimit_m_isEnabled; // +0xb2
    uint8_t padb3[0x3];
    unsigned char m_planesLimit_m_memOffsetToAngleOffset; // +0xb6
};


Atoms* hkpRagdollLimitsData_Atoms_ctor(Atoms* apArg1)
{
    apArg1->m_rotations_m_type = 4;
    apArg1->m_twistLimit_m_type = 0xf;
    (&apArg1->m_twistLimit_m_isEnabled)[0] = 1;
    apArg1->m_coneLimit_m_type = 0x10;
    apArg1->m_coneLimit_m_isEnabled = 1;
    apArg1->m_coneLimit_m_memOffsetToAngleOffset = 0;
    (&apArg1->m_planesLimit_m_type)[0] = 0x10;
    apArg1->m_planesLimit_m_isEnabled = 1;
    apArg1->m_planesLimit_m_memOffsetToAngleOffset = 0;
    return apArg1;
}
}   // namespace ns_hkpRagdollLimitsData_Atoms_ctor

// @f4 0x14192ca40  Havok/physics/constraint/atom/hkpConstraintAtom.h:847
namespace ns_hkpConeLimitConstraintAtom_ctor {
// addr: 0x14192ca40
// src: reasoned (Havok cone limit constraint atom initialisation)
//
// Tags the atom with the cone limit type, enables it, and starts with no
// offset between the atom and the angle offset.

enum AtomType
{
	TYPE_CONE_LIMIT = 0x10
};

struct hkAtomTypeEnum
{
	unsigned short m_storage;

	hkAtomTypeEnum(AtomType e) : m_storage((unsigned short)e) {}
};


struct hkpConstraintAtom
{
	hkAtomTypeEnum m_type;          // +0x00

	hkpConstraintAtom(AtomType type) : m_type(type) {}
};

struct hkpConeLimitConstraintAtom : public hkpConstraintAtom
{
	hkBool m_isEnabled;             // +0x02
	unsigned char m_twistAxisInA;             // +0x03
	unsigned char m_refAxisInB;               // +0x04
	unsigned char m_angleMeasurementMode;     // +0x05
	unsigned char m_memOffsetToAngleOffset;   // +0x06
	float         m_minAngle;                 // +0x08
	float         m_maxAngle;                 // +0x0c
	float         m_angularLimitsTauFactor;   // +0x10
	unsigned char m_padding[12];              // +0x14

	hkpConeLimitConstraintAtom();
};

hkpConeLimitConstraintAtom::hkpConeLimitConstraintAtom()
	: hkpConstraintAtom(TYPE_CONE_LIMIT)
{
	m_isEnabled = true;
	m_memOffsetToAngleOffset = 0;
}
}   // namespace ns_hkpConeLimitConstraintAtom_ctor

// @f4 0x14192ca60  Havok/physics/constraint/atom/hkpConstraintAtom.h:562
namespace ns_hkpSetLocalRotationsConstraintAtom_ctor {
struct hkpSetLocalRotationsConstraintAtom;

struct hkpSetLocalRotationsConstraintAtom
{
    unsigned short m_type; // +0x0
};


hkpSetLocalRotationsConstraintAtom* hkpSetLocalRotationsConstraintAtom_ctor(hkpSetLocalRotationsConstraintAtom* apArg1)
{
    apArg1->m_type = 4;
    return apArg1;
}
}   // namespace ns_hkpSetLocalRotationsConstraintAtom_ctor

// @f4 0x14192ca70  Havok/physics/constraint/atom/hkpConstraintAtom.h:800
namespace ns_hkpTwistLimitConstraintAtom_ctor {
// addr: 0x14192ca70
// src: REASONED: small value/type descriptor constructor

struct Value
{
    unsigned short m_bits;
    Value(int v) { m_bits = (unsigned short)v; }
};

class Descriptor
{
public:
    Descriptor();

    Value m_value;  // +0x00
    unsigned char   m_type;   // +0x02
};

Descriptor::Descriptor()
    : m_value(0x0f), m_type(1)
{
}
}   // namespace ns_hkpTwistLimitConstraintAtom_ctor

// @f4 0x14192ca80
namespace ns_hkpRagdollLimitsData_dtor {
struct hkpRagdollLimitsData;

struct hkpRagdollLimitsData
{
    void* m0; // +0x0
};

extern unsigned char hkBaseObject_vftable[];

void* hkpRagdollLimitsData_dtor(hkpRagdollLimitsData* apArg1)
{
    apArg1->m0 = hkBaseObject_vftable;
    return hkBaseObject_vftable;
}
}   // namespace ns_hkpRagdollLimitsData_dtor

// @f4 0x14192ca90  Havok/physics/constraint/data/ragdolllimits/hkpRagdollLimitsData.h:73
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkpRagdollLimitsData_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x14192caf0
namespace ns_hkpRagdollLimitsData_scalar_deleting_dtor {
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
        uint32_t allocSize = (sz == 0xffff) ? 0xf0 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkpRagdollLimitsData_scalar_deleting_dtor
