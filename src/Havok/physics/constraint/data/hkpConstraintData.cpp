// Functions of Havok/physics/constraint/data/hkpConstraintData in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include <intrin.h>
#include <cstdint>
#include "hkPlanarPrelude.h"
#include "shared/Stats.h"
#include "shared/hkpConstraintInfo.h"
#include "havok_base.h"
#include "types/hkpConstraintQueryOut.h"
#include "types/hkpConstraintAtom.h"

// @f4 0x1419c8270  Havok/common/base/math/functions/sse/hkssemathfuncs.inl:823
int hkMath_max2_int_int_hkpConstraintData(int apArg1, int apArg2)
{
    return (apArg1 > apArg2 ? apArg1 : apArg2);
}

// @f4 0x1419c8280  Havok/common/base/math/functions/hkmathfuncs.h:828
int hkMath_max2_int(int apArg1, int apArg2)
{
    return (apArg1 > apArg2 ? apArg1 : apArg2);
}

// @f4 0x1419c8290  Havok/physics/constraint/data/hkpConstraintData.cpp:16
namespace ns_hkpConstraintData_ctor {
struct hkpConstraintData;

struct hkpConstraintData
{
    void* m0; // +0x0
};

extern unsigned char hkpConstraintData_vftable[];

hkpConstraintData* hkpConstraintData_ctor(hkpConstraintData* apArg1)
{
    apArg1->m0 = hkpConstraintData_vftable;
    return apArg1;
}
}   // namespace ns_hkpConstraintData_ctor

// @f4 0x1419c82b0  Havok/physics/constraint/data/hkpConstraintData.cpp:187
namespace ns_hkpConstraintData_setMaximumLinearImpulse {
struct hkpConstraintData
{
    void hkpConstraintData_setMaximumLinearImpulse();
};

void hkpConstraintData::hkpConstraintData_setMaximumLinearImpulse()
{
}
}   // namespace ns_hkpConstraintData_setMaximumLinearImpulse

// @f4 0x1419c82c0  Havok/physics/constraint/data/hkpConstraintData.cpp:192
namespace ns_hkpConstraintData_setMaximumAngularImpulse {
struct hkpConstraintData
{
    void hkpConstraintData_setMaximumAngularImpulse();
};

void hkpConstraintData::hkpConstraintData_setMaximumAngularImpulse()
{
}
}   // namespace ns_hkpConstraintData_setMaximumAngularImpulse

// @f4 0x1419c82d0  Havok/physics/constraint/data/hkpConstraintData.cpp:197
namespace ns_hkpConstraintData_setBreachImpulse {
// hkpConstraintData::setBodyToNotify - notification hook with no work to do.
// src: PC_PDB_2019 0x1419c82d0

class hkpConstraintData {
public:
    virtual void setBodyToNotify(int bodyIdx);
};

void hkpConstraintData::setBodyToNotify(int breachImpulse) {
}
}   // namespace ns_hkpConstraintData_setBreachImpulse

// @f4 0x1419c82e0  Havok/physics/constraint/data/hkpConstraintData.cpp:202
namespace ns_hkpConstraintData_getMaximumLinearImpulse {
// src: PC_PDB_2019 0x1419c82e0
//
// hkpConstraintData::getMaximumLinearImpulse: the base constraint data has no
// impulse limit, so it reports the largest impulse the solver can hold.

class hkpConstraintData
{
public:
	virtual float getMaximumLinearImpulse() const;
};

float hkpConstraintData::getMaximumLinearImpulse() const
{
	return 3.40282e38f;
}
}   // namespace ns_hkpConstraintData_getMaximumLinearImpulse

// @f4 0x1419c82f0  Havok/physics/constraint/data/hkpConstraintData.cpp:207
namespace ns_hkpConstraintData_getMaximumAngularImpulse {
// Havok's largest finite real (stored as 0x7f7fffee).
static const float HK_REAL_MAX = 3.40282e+38f;


class hkpConstraintData : public hkReferencedObject
{
public:
    virtual float getMaximumAngularImpulse() const;

    unsigned __int64 m_userData;
};

// src: PC_PDB_2019 0x1419c82f0
// Plain constraints never break: the breaking impulse is the largest real.
// (The linker folded this identical body into slot 11 as well.)
float hkpConstraintData::getMaximumAngularImpulse() const
{
    return HK_REAL_MAX;
}
}   // namespace ns_hkpConstraintData_getMaximumAngularImpulse

// @f4 0x1419c8300  Havok/physics/constraint/data/hkpConstraintData.cpp:212
namespace ns_hkpConstraintData_getBreachImpulse {
// Havok's largest finite real (stored as 0x7f7fffee).
static const float HK_REAL_MAX = 3.40282e+38f;


class hkpConstraintData : public hkReferencedObject
{
public:
    virtual float getBreachImpulse() const;

    unsigned __int64 m_userData;
};

// src: PC_PDB_2019 0x1419c8300
// Plain constraints never break: the breaking impulse is the largest real.
float hkpConstraintData::getBreachImpulse() const
{
    return HK_REAL_MAX;
}
}   // namespace ns_hkpConstraintData_getBreachImpulse

// @f4 0x1419c8310  Havok/physics/constraint/data/hkpConstraintData.cpp:223
namespace ns_hkpConstraintData_setBodyToNotify {
struct hkpConstraintData
{
    void hkpConstraintData_setBodyToNotify();
};

void hkpConstraintData::hkpConstraintData_setBodyToNotify()
{
}
}   // namespace ns_hkpConstraintData_setBodyToNotify

// @f4 0x1419c8320  Havok/physics/constraint/data/hkpConstraintData.cpp:217
unsigned char hkpConstraintData_getNotifiedBodyIndex()
{
    return 0xff;
}

// @f4 0x1419c8330  Havok/physics/constraint/data/hkpConstraintData.cpp:228
namespace ns_hkpConstraintData_setSolvingMethod {
struct hkpConstraintData
{
    void hkpConstraintData_setSolvingMethod();
};

void hkpConstraintData::hkpConstraintData_setSolvingMethod()
{
}
}   // namespace ns_hkpConstraintData_setSolvingMethod

// @f4 0x1419c8340  Havok/physics/constraint/data/hkpConstraintData.cpp:233
namespace ns_hkpConstraintData_setInertiaStabilizationFactor {
struct Object;

struct Object
{
    int m0; // +0x0
};


Object* hkpConstraintData_setInertiaStabilizationFactor(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 1;
    return apArg2;
}
}   // namespace ns_hkpConstraintData_setInertiaStabilizationFactor

// @f4 0x1419c8350  Havok/physics/constraint/data/hkpConstraintData.cpp:238
namespace ns_hkpConstraintData_getInertiaStabilizationFactor {
struct Object;

struct Object
{
    int m0; // +0x0
};


Object* hkpConstraintData_getInertiaStabilizationFactor(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 1;
    return apArg2;
}
}   // namespace ns_hkpConstraintData_getInertiaStabilizationFactor

// @f4 0x1419c8360  Havok/physics/constraint/data/hkpConstraintData.cpp:31
// src: PC_PDB_2019 0x1419c8360  virtual hkpSolverResults* hkpConstraintData::getSolverResults(hkpConstraintRuntime* runtime) const
void* hkpConstraintData_getSolverResults(unsigned __int64 size, void* p)
{
    return p;
}

// @f4 0x1419c8370  Havok/physics/constraint/data/hkpConstraintData.cpp:23
extern void hkString_memSet(uint64_t, uint64_t);

void hkpConstraintData_addInstance(uint64_t self,int64_t runtime)
{
  if (runtime == 0) {
    return;
  }
  hkString_memSet((uint64_t)(runtime), (uint64_t)(0));
  return;
}

// @f4 0x1419c8390  Havok/physics/constraint/data/hkpConstraintData.cpp:243
namespace ns_hkpConstraintData_buildJacobian {
class hkpConstraintQueryIn;
class hkpConstraintQueryOut;

// src: PC_PDB_2019 0x1419c8390
class hkpConstraintData
{
public:
    virtual void buildJacobian(hkpConstraintQueryIn const& in, hkpConstraintQueryOut const& out);
};

void hkpConstraintData::buildJacobian(hkpConstraintQueryIn const& in, hkpConstraintQueryOut const& out)
{
}
}   // namespace ns_hkpConstraintData_buildJacobian

// @f4 0x1419c83a0  Havok/physics/constraint/data/hkpConstraintData.cpp:248
class hkpConstraintQueryIn;

class hkpConstraintData {
public:
    virtual void buildJacobianCallback(hkpConstraintQueryIn const& in, hkpConstraintQueryOut const& out);
};

// src: PC_PDB_2019 0x1419c83a0
void hkpConstraintData::buildJacobianCallback(hkpConstraintQueryIn const& in, hkpConstraintQueryOut const& out) {}

// @f4 0x1419c83b0  Havok/physics/constraint/data/hkpConstraintData.cpp:58
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkpConstraintData_getConstraintInfoUtil {
// src: rebuilt from the listing, jump table and PDB layouts (Havok 2014 hkpConstraintData::getConstraintInfoUtil; atom enum from havokstuff 2014SDK Physics/Constraint/Atom/hkpConstraintAtom.h:39-94)
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// target: ?getConstraintInfoUtil@hkpConstraintData@@SAXPEBUhkpConstraintAtom@@HAEAUConstraintInfo@1@@Z
// unit:   -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -Gd -TP
// source: Havok/Physics/Constraint/Data/hkpConstraintData.cpp (submit form: comments, line map and layout checks left out; full header: hklayout.h)
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif
struct hkpConstraintAtom;
class hkpConstraintData;
class hkpConstraintData : public hkReferencedObject
{
public:
	struct ConstraintInfo;
	struct ConstraintInfo : public hkpConstraintInfo
	{
		hkpConstraintAtom* m_atoms;
		unsigned int m_sizeOfAllAtoms;
		unsigned int m_extraSchemaSize;
	};
	static void getConstraintInfoUtil(hkpConstraintAtom const * atoms, int sizeOfAllAtoms, hkpConstraintData::ConstraintInfo & infoOut);
	unsigned __int64 m_userData;
};
struct hkpConstraintAtom
{
	enum AtomType {};
	hkEnum<hkpConstraintAtom::AtomType,unsigned short> m_type;
};
void hkpConstraintData::getConstraintInfoUtil(hkpConstraintAtom const * atoms, int sizeOfAllAtoms, hkpConstraintData::ConstraintInfo & infoOut)
{
	infoOut.m_atoms = const_cast<hkpConstraintAtom*>(atoms);
	infoOut.m_sizeOfAllAtoms = sizeOfAllAtoms;
	infoOut.m_maxSizeOfSchema = 0;
	infoOut.m_sizeOfSchemas = 0;
	infoOut.m_numSolverResults = 0;
	infoOut.m_numSolverElemTemps = 0;
	infoOut.m_sizeOfSchemas += 0x20;
	const hkpConstraintAtom* atom = atoms;
	const hkpConstraintAtom* end = hkAddByteOffsetConst(atoms, sizeOfAllAtoms);
	while (atom < end)
	{
	next_switch:
		bool skipAdvance = false;
		switch (atom->m_type)
		{
		case 0:
			atom = (const hkpConstraintAtom*)(((hkUlong)atom + 15) & ~(hkUlong)15);
			goto next_switch;
		case 5:
			infoOut.m_sizeOfSchemas += 0x90; infoOut.m_numSolverResults += 3; infoOut.m_numSolverElemTemps += 3; infoOut.m_extraSchemaSize += -0x10;
			break;
		case 24:
			infoOut.m_sizeOfSchemas += 0x30; infoOut.m_numSolverResults += 3; infoOut.m_numSolverElemTemps += 3; infoOut.m_extraSchemaSize += 0x40;
			break;
		case 25:
		case 26:
			infoOut.m_sizeOfSchemas += 0x80; infoOut.m_numSolverResults += 3; infoOut.m_numSolverElemTemps += 3; infoOut.m_extraSchemaSize += 0x40;
			atom = hkAddByteOffsetConst(atom, 0x60);
			continue;
		case 6:
			infoOut.m_sizeOfSchemas += 0x30; infoOut.m_numSolverResults += 1; infoOut.m_numSolverElemTemps += 1; infoOut.m_extraSchemaSize += 0x40;
			atom = hkAddByteOffsetConst(atom, 0xc);
			continue;
		case 7:
		case 14:
			infoOut.m_sizeOfSchemas += 0x30; infoOut.m_numSolverResults += 1; infoOut.m_numSolverElemTemps += 1;
			break;
		case 23:
			break;
		case 8:
		case 9:
		case 21:
		case 22:
			infoOut.m_sizeOfSchemas += 0x40; infoOut.m_numSolverResults += 1; infoOut.m_numSolverElemTemps += 1;
			break;
		case 10:
		case 12:
			infoOut.m_sizeOfSchemas += 0x40; infoOut.m_numSolverResults += 2; infoOut.m_numSolverElemTemps += 2;
			break;
		case 11:
			infoOut.m_sizeOfSchemas += 0x50; infoOut.m_numSolverResults += 2; infoOut.m_numSolverElemTemps += 2;
			atom = hkAddByteOffsetConst(atom, 0x18);
			continue;
		case 13:
			{
				const int n = ((const unsigned char*)atom)[3];
				infoOut.m_numSolverResults += n;
				infoOut.m_sizeOfSchemas += n * 32;
				infoOut.m_numSolverElemTemps += n;
			}
			break;
		case 15:
		case 16:
			infoOut.m_sizeOfSchemas += 0x30; infoOut.m_numSolverResults += 1; infoOut.m_numSolverElemTemps += 1;
			atom = hkAddByteOffsetConst(atom, 0x20);
			continue;
		case 17:
			{
				const int n = ((const unsigned char*)atom)[4];
				infoOut.m_sizeOfSchemas += n * 48;
				infoOut.m_numSolverResults += n * 2;
				infoOut.m_numSolverElemTemps += n * 2;
			}
			break;
		case 18:
			infoOut.m_sizeOfSchemas += 0x40; infoOut.m_numSolverResults += 2; infoOut.m_numSolverElemTemps += 2;
			atom = hkAddByteOffsetConst(atom, 0x28);
			continue;
		case 19:
			infoOut.m_sizeOfSchemas += 0xc0; infoOut.m_numSolverResults += 6; infoOut.m_numSolverElemTemps += 6;
			atom = hkAddByteOffsetConst(atom, 0x60);
			continue;
		case 20:
			infoOut.m_sizeOfSchemas += 0x40; infoOut.m_numSolverResults += 1; infoOut.m_numSolverElemTemps += 1;
			atom = hkAddByteOffsetConst(atom, 0x40);
			continue;
		case 28:
			infoOut.m_sizeOfSchemas += 0x70; infoOut.m_numSolverElemTemps += 2;
			atom = hkAddByteOffsetConst(atom, 0x30);
			continue;
		case 3:
			atom = hkAddByteOffsetConst(atom, 0x30);
			continue;
		case 2:
			atom = hkAddByteOffsetConst(atom, 0x90);
			continue;
		case 4:
			atom = hkAddByteOffsetConst(atom, 0x70);
			continue;
		case 1:
			return;
		case 30:
		case 31:
		case 32:
		case 33:
		case 34:
			return;
		case 27:
		case 29:
		default:
			skipAdvance = true;
			break;
		}
		if (!skipAdvance)
			atom = hkAddByteOffsetConst(atom, 0x10);
	}
}
}   // namespace ns_hkpConstraintData_getConstraintInfoUtil
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1419c8610  Havok/physics/constraint/data/hkpConstraintInfo.h:326
namespace ns_hkpConstraintInfo_add_hkpJacobianSchemaInfo_AngularLimits1D {
// src: PC_PDB_2019 0x1419c8610
namespace hkpJacobianSchemaInfo {
struct Bilateral1D;
}

struct hkpConstraintInfo
{
    int m_maxSizeOfSchema;
    int m_sizeOfSchemas;
    int m_numSolverResults;
    int m_numSolverElemTemps;

    template <class T> void add();
};

template <> void hkpConstraintInfo::add<hkpJacobianSchemaInfo::Bilateral1D>()
{
    m_sizeOfSchemas += 0x30;
    ++m_numSolverResults;
    ++m_numSolverElemTemps;
}
}   // namespace ns_hkpConstraintInfo_add_hkpJacobianSchemaInfo_AngularLimits1D

// @f4 0x1419c8620  Havok/physics/constraint/data/hkpConstraintInfo.h:326
namespace ns_hkpConstraintInfo_add_hkpJacobianSchemaInfo_AngularMotor1D {
// src: PC_PDB_2019 0x1419c8620
//
// Adds the angular-motor schema's contribution to the constraint info.

struct hkpConstraintInfo {
    unsigned char pad_0000[0x04];
    unsigned int m_uiMaxSchemaSize;     // +0x04
    unsigned int m_uiSchemaSize;        // +0x08
    unsigned int m_uiNumSolverResults;  // +0x0C
    void add();
};

void hkpConstraintInfo::add()
{
    m_uiMaxSchemaSize += 0x40;
    m_uiSchemaSize += 2;
    m_uiNumSolverResults += 2;
}
}   // namespace ns_hkpConstraintInfo_add_hkpJacobianSchemaInfo_AngularMotor1D

// @f4 0x1419c8630  Havok/physics/constraint/data/hkpConstraintInfo.h:326
namespace ns_hkpConstraintInfo_add_hkpJacobianSchemaInfo_Bilateral1D {
struct hkpJacobianSchemaInfo {
    struct BilateralUserTau1D {};
};

struct hkpConstraintInfo {
    int m_maxSizeOfSchema;
    int m_sizeOfSchemas;
    int m_numSolverResults;
    int m_numSolverElemTemps;

    template <typename T> void add();
};

// src: PC_PDB_2019 0x1419c8630
template <>
void hkpConstraintInfo::add<hkpJacobianSchemaInfo::BilateralUserTau1D>() {
    m_sizeOfSchemas += 0x30;
    ++m_numSolverResults;
    ++m_numSolverElemTemps;
}
}   // namespace ns_hkpConstraintInfo_add_hkpJacobianSchemaInfo_Bilateral1D

// @f4 0x1419c8640  Havok/physics/constraint/data/hkpConstraintInfo.h:326
namespace ns_hkpConstraintInfo_add_hkpJacobianSchemaInfo_BilateralUserTau1D {
struct hkpConstraintInfo
{
    uint32_t m_maxSizeOfSchema;
    uint32_t m_sizeOfSchemas;
    uint32_t m_numSolverResults;
    uint32_t m_numSolverElemTemps;
    void add();
};

void hkpConstraintInfo::add()
{
    m_sizeOfSchemas += 0x40;
    m_numSolverResults++;
    m_numSolverElemTemps++;
}
}   // namespace ns_hkpConstraintInfo_add_hkpJacobianSchemaInfo_BilateralUserTau1D

// @f4 0x1419c8650  Havok/physics/constraint/data/hkpConstraintInfo.h:326
namespace ns_hkpConstraintInfo_add_hkpJacobianSchemaInfo_DeformableAngular3D {
struct hkpConstraintInfo
{
    uint32_t m_maxSizeOfSchema;
    uint32_t m_sizeOfSchemas;
    uint32_t m_numSolverResults;
    uint32_t m_numSolverElemTemps;
    void add();
};

void hkpConstraintInfo::add()
{
    m_sizeOfSchemas -= 0xFFFFFF80;
    m_numSolverResults += 3;
    m_numSolverElemTemps += 3;
}
}   // namespace ns_hkpConstraintInfo_add_hkpJacobianSchemaInfo_DeformableAngular3D

// @f4 0x1419c8660  Havok/physics/constraint/data/hkpConstraintInfo.h:326
namespace ns_hkpConstraintInfo_add_hkpJacobianSchemaInfo_DeformableLinear3D {
struct hkpConstraintInfo
{
    uint32_t m_maxSizeOfSchema;
    uint32_t m_sizeOfSchemas;
    uint32_t m_numSolverResults;
    uint32_t m_numSolverElemTemps;
    void add();
};

void hkpConstraintInfo::add()
{
    m_sizeOfSchemas -= 0xFFFFFF80;
    m_numSolverResults += 3;
    m_numSolverElemTemps += 3;
}
}   // namespace ns_hkpConstraintInfo_add_hkpJacobianSchemaInfo_DeformableLinear3D

// @f4 0x1419c8670  Havok/physics/constraint/data/hkpConstraintInfo.h:326
namespace ns_hkpConstraintInfo_add_hkpJacobianSchemaInfo_LinearMotor1D {
struct hkpConstraintInfo
{
    uint32_t m_maxSizeOfSchema;
    uint32_t m_sizeOfSchemas;
    uint32_t m_numSolverResults;
    uint32_t m_numSolverElemTemps;
    void add();
};

void hkpConstraintInfo::add()
{
    m_sizeOfSchemas += 0x50;
    m_numSolverResults += 2;
    m_numSolverElemTemps += 2;
}
}   // namespace ns_hkpConstraintInfo_add_hkpJacobianSchemaInfo_LinearMotor1D

// @f4 0x1419c8680  Havok/physics/constraint/data/hkpConstraintInfo.h:326
namespace ns_hkpConstraintInfo_add_hkpJacobianSchemaInfo_Pulley1D {
struct hkpConstraintInfo
{
    uint32_t m_maxSizeOfSchema;
    uint32_t m_sizeOfSchemas;
    uint32_t m_numSolverResults;
    uint32_t m_numSolverElemTemps;
    void add();
};

void hkpConstraintInfo::add()
{
    m_sizeOfSchemas += 0x40;
    m_numSolverResults++;
    m_numSolverElemTemps++;
}
}   // namespace ns_hkpConstraintInfo_add_hkpJacobianSchemaInfo_Pulley1D

// @f4 0x1419c8690  Havok/physics/constraint/data/hkpConstraintInfo.h:326
namespace ns_hkpConstraintInfo_add_hkpJacobianSchemaInfo_StableAngular3D {
namespace hkpJacobianSchemaInfo
{
	struct StableAngular3D
	{
		enum
		{
			SCHEMA_SIZE = 48,
			NUM_SOLVER_RESULTS = 3,
			NUM_SOLVER_ELEM_TEMPS = 3
		};
	};
}

struct hkpConstraintInfo
{
	int m_maxSizeOfSchema;
	int m_sizeOfSchemas;
	int m_numSolverResults;
	int m_numSolverElemTemps;

	template <typename T>
	void add()
	{
		m_sizeOfSchemas += T::SCHEMA_SIZE;
		m_numSolverResults += T::NUM_SOLVER_RESULTS;
		m_numSolverElemTemps += T::NUM_SOLVER_ELEM_TEMPS;
	}
};

// src: PC_PDB_2019 0x1419c8690
template void hkpConstraintInfo::add<hkpJacobianSchemaInfo::StableAngular3D>();
}   // namespace ns_hkpConstraintInfo_add_hkpJacobianSchemaInfo_StableAngular3D

// @f4 0x1419c86a0  Havok/physics/constraint/data/hkpConstraintInfo.h:326
namespace ns_hkpConstraintInfo_add_hkpJacobianSchemaInfo_StableStiffSpring {
// The schema sizes and solver result counts of one constraint atom type.
struct hkpJacobianSchemaInfo {
    struct StableStiffSpring {
        enum { Sizeof = 0x30, NumSolverResults = 1, NumSolverElemTemps = 1 };
    };
};

// What a constraint needs from the solver: schema bytes, results and temporaries.
struct hkpConstraintInfo {
    // Accounts for one atom of the given schema type.
    template <typename SCHEMA>
    void add()
    {
        m_sizeOfSchemas += SCHEMA::Sizeof;
        m_numSolverResults += SCHEMA::NumSolverResults;
        m_numSolverElemTemps += SCHEMA::NumSolverElemTemps;
    }

    int m_maxSizeOfSchema;
    int m_sizeOfSchemas;
    int m_numSolverResults;
    int m_numSolverElemTemps;
};

// src: PC_PDB_2019 0x1419c86a0
template void hkpConstraintInfo::add<hkpJacobianSchemaInfo::StableStiffSpring>();
}   // namespace ns_hkpConstraintInfo_add_hkpJacobianSchemaInfo_StableStiffSpring

// @f4 0x1419c86b0  Havok/physics/constraint/data/hkpConstraintInfo.h:326
namespace ns_hkpConstraintInfo_add_hkpJacobianSchemaInfo_WheelFriction {
struct hkpJacobianSchemaInfo
{
    struct WheelFriction
    {
        enum
        {
            Sizeof = 0x70,
            NumSolverResults = 0,
            NumSolverElemTemps = 2
        };
    };
};

struct hkpConstraintInfo
{
    // src: PC_PDB_2019 0x1419c86b0
    template<typename SCHEMA>
    void add()
    {
        m_sizeOfSchemas += SCHEMA::Sizeof;
        m_numSolverResults += SCHEMA::NumSolverResults;
        m_numSolverElemTemps += SCHEMA::NumSolverElemTemps;
    }

    int m_maxSizeOfSchema;
    int m_sizeOfSchemas;
    int m_numSolverResults;
    int m_numSolverElemTemps;
};

template void hkpConstraintInfo::add<hkpJacobianSchemaInfo::WheelFriction>();
}   // namespace ns_hkpConstraintInfo_add_hkpJacobianSchemaInfo_WheelFriction

// @f4 0x1419c86c0  Havok/physics/constraint/data/hkpConstraintInfo.h:327
namespace ns_hkpConstraintInfo_addMultiple_hkpJacobianSchemaInfo_Angular1D {
// src: PC_PDB_2019 0x1419c86c0
//
// hkpConstraintInfo::addMultiple: adds n solver results and n element temporaries,
// and grows the schema-size total by the block each schema of the given kind
// takes, which is 32 bytes for the angular 1-D schema.

namespace hkpJacobianSchemaInfo
{
struct Angular1D
{
};
}

class hkpConstraintInfo
{
public:
	template <class Schema>
	void addMultiple(int n)
	{
		m_sizeOfSchemas += n * 32;
		m_numSolverResults += n;
		m_numSolverElemTemps += n;
	}

	int m_maxSizeOfSchema;     // +0
	int m_sizeOfSchemas;       // +4
	int m_numSolverResults;    // +8
	int m_numSolverElemTemps;  // +0xc
};

template void hkpConstraintInfo::addMultiple<hkpJacobianSchemaInfo::Angular1D>(int n);
}   // namespace ns_hkpConstraintInfo_addMultiple_hkpJacobianSchemaInfo_Angular1D

// @f4 0x1419c86d0  Havok/physics/constraint/data/hkpConstraintInfo.h:327
// src: PDB 1.10.155 (names and layouts of this function and its classes)

void hkpConstraintInfo_addMultiple_hkpJacobianSchemaInfo_AngularFriction1D(hkpConstraintInfo* info, int n)
{
    info->m_sizeOfSchemas += (n * 3) * 16;
    info->m_numSolverResults += n * 2;
    info->m_numSolverElemTemps += n * 2;
}

// @f4 0x1419c86f0  Havok/physics/constraint/data/hkpConstraintInfo.h:327
// src: PDB 1.10.155 (names and layouts of this function and its classes)

void hkpConstraintInfo_addMultiple_hkpJacobianSchemaInfo_AngularMotor1D(hkpConstraintInfo* object, int n)
{
    object->m_sizeOfSchemas += n << 6;
    object->m_numSolverResults += n + n;
    object->m_numSolverElemTemps += n + n;
}

// @f4 0x1419c8710  Havok/common/base/types/hkBaseTypes.h:57
// hkAddByteOffsetConst_hkpConstraintAtom: adds a byte offset to a buffer pointer.
char* hkAddByteOffsetConst_hkpConstraintAtom(char* a, size_t b) {
    return a + b;
}

// @f4 0x1419c8720  Havok/common/base/types/hkBaseTypes.h:759
// src: PC_PDB_2019 0x1419c8720  hkEnum<hkpConstraintAtom::AtomType,unsigned short>::operator hkpConstraintAtom::AtomType() const
struct hkEnum_operator_enum_hkpConstraintAtom_AtomType
{
    uint16_t value;           // 0x00
    unsigned int get() const;
};

unsigned int hkEnum_operator_enum_hkpConstraintAtom_AtomType::get() const
{
    return value;
}

// @f4 0x1419c8730  Havok/physics/constraint/atom/hkpConstraintAtom.h:709
struct AllocationStats {
    uint32_t pad0;
    uint32_t bytes;
    uint32_t countA;
    uint32_t countB;
};

void hkp2dAngConstraintAtom_addToConstraintInfo(void*, AllocationStats* stats) {
    stats->bytes += 0x40;
    stats->countA += 2;
    stats->countB += 2;
}

// @f4 0x1419c8740  Havok/physics/constraint/atom/hkpConstraintAtom.h:235
namespace ns_hkp3dAngConstraintAtom_addToConstraintInfo {
struct hkp3dAngConstraintAtom;
struct hkpConstraintInfo
{
    uint32_t m_maxSizeOfSchema;
    uint32_t m_sizeOfSchemas;
    uint32_t m_numSolverResults;
    uint32_t m_numSolverElemTemps;
};

void hkp3dAngConstraintAtom_addToConstraintInfo(const hkp3dAngConstraintAtom* unused, hkpConstraintInfo& infoOut)
{
    infoOut.m_sizeOfSchemas += 0x30;
    infoOut.m_numSolverResults += 3;
    infoOut.m_numSolverElemTemps += 3;
}
}   // namespace ns_hkp3dAngConstraintAtom_addToConstraintInfo

// @f4 0x1419c8750  Havok/physics/constraint/atom/hkpConstraintAtom.h:737
namespace ns_hkpAngConstraintAtom_addToConstraintInfo {
// src: PC_PDB_2019 0x1419c8750
//
// hkpAngConstraintAtom::addToConstraintInfo: one angular row per constrained axis
// goes into the constraint's totals, each row taking a 32-byte schema block.

class hkpConstraintInfo
{
public:
	int m_maxSizeOfSchema;     // +0
	int m_sizeOfSchemas;       // +4
	int m_numSolverResults;    // +8
	int m_numSolverElemTemps;  // +0xc
};

class hkpConstraintAtom
{
public:
	unsigned short m_type;   // +0
};

class hkpAngConstraintAtom : public hkpConstraintAtom
{
public:
	void addToConstraintInfo(hkpConstraintInfo& infoOut) const;

	unsigned char m_firstConstrainedAxis;   // +2
	unsigned char m_numConstrainedAxes;     // +3
};

void hkpAngConstraintAtom::addToConstraintInfo(hkpConstraintInfo& infoOut) const
{
	unsigned char ucAxes = m_numConstrainedAxes;
	infoOut.m_sizeOfSchemas += ucAxes * 32;
	infoOut.m_numSolverResults += ucAxes;
	infoOut.m_numSolverElemTemps += ucAxes;
}
}   // namespace ns_hkpAngConstraintAtom_addToConstraintInfo

// @f4 0x1419c8770  Havok/physics/constraint/atom/hkpConstraintAtom.h:899
struct hkpAngFrictionConstraintAtom {
    unsigned short m_type;
    unsigned char m_isEnabled;
    unsigned char m_firstFrictionAxis;
    unsigned char m_numFrictionAxes;
    unsigned char m_pad5;
    unsigned char m_pad6;
    unsigned char m_pad7;
    float m_maxFrictionTorque;
    int m_padding;

    void addToConstraintInfo(hkpConstraintInfo& infoOut) const;
};

// src: PC_PDB_2019 0x1419c8770
void hkpAngFrictionConstraintAtom::addToConstraintInfo(hkpConstraintInfo& infoOut) const
{
    int n = m_numFrictionAxes;
    infoOut.m_sizeOfSchemas += 48 * n;
    infoOut.m_numSolverResults += 2 * n;
    infoOut.m_numSolverElemTemps += 2 * n;
}

// @f4 0x1419c8790  Havok/physics/constraint/atom/hkpConstraintAtom.h:774
void hkpAngLimitConstraintAtom_addToConstraintInfo(void* unused, Stats* stats)
{
    stats->unk04 += 0x30;
    stats->unk08++;
    stats->unk0c++;
}

// @f4 0x1419c87a0  Havok/physics/constraint/atom/hkpConstraintAtom.h:942
namespace ns_hkpAngMotorConstraintAtom_addToConstraintInfo {
// src: PC_PDB_2019 0x1419c87a0
//
// Adds the angular-motor atom's schema contribution to the constraint info.

struct hkpConstraintInfo {
    unsigned char pad_0000[0x04];
    unsigned int m_uiMaxSchemaSize;     // +0x04
    unsigned int m_uiSchemaSize;        // +0x08
    unsigned int m_uiNumSolverResults;  // +0x0C
};

class hkpAngMotorConstraintAtom {
public:
    void addToConstraintInfo(hkpConstraintInfo& apInfo) const;
};

void hkpAngMotorConstraintAtom::addToConstraintInfo(hkpConstraintInfo& infoOut) const
{
    infoOut.m_uiMaxSchemaSize += 0x40;
    infoOut.m_uiSchemaSize += 2;
    infoOut.m_uiNumSolverResults += 2;
}
}   // namespace ns_hkpAngMotorConstraintAtom_addToConstraintInfo

// @f4 0x1419c87b0  Havok/physics/constraint/atom/hkpConstraintAtom.h:390
namespace ns_hkpBallSocketConstraintAtom_addToConstraintInfo {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

struct hkpConstraintInfo
{
    uint8_t unknown000[0x4];
    uint32_t m_sizeOfSchemas;
    uint32_t m_numSolverResults;
    uint32_t m_numSolverElemTemps;
};

struct hkpBallSocketConstraintAtom
{
    uint8_t unknown000[0x10];
    void addToConstraintInfo(hkpConstraintInfo& infoOut) const;
};

void hkpBallSocketConstraintAtom::addToConstraintInfo(hkpConstraintInfo& infoOut) const
{
    infoOut.m_sizeOfSchemas += 0x90;
    infoOut.m_numSolverResults += 3;
    infoOut.m_numSolverElemTemps += 3;
}
}   // namespace ns_hkpBallSocketConstraintAtom_addToConstraintInfo

// @f4 0x1419c87c0  Havok/physics/constraint/atom/hkpConstraintAtom.h:1313
void hkpCogWheelConstraintAtom_addToConstraintInfo(void* unused, Stats* stats)
{
    stats->unk04 += 0x40;
    stats->unk08++;
    stats->unk0c++;
}

// @f4 0x1419c87d0  Havok/physics/constraint/atom/hkpConstraintAtom.h:852
void hkpConeLimitConstraintAtom_addToConstraintInfo(void* unused, Stats* stats)
{
    stats->unk04 += 0x30;
    stats->unk08++;
    stats->unk0c++;
}

// @f4 0x1419c87e0  Havok/physics/constraint/atom/hkpConstraintAtom.h:321
// src: PC_PDB_2019 0x1419c87e0
// hkpDeformableAngConstraintAtom::addToConstraintInfo
// Adds the size and the solver counts of this constraint atom to the constraint info.

struct hkpDeformableAngConstraintAtom
{
    void addToConstraintInfo(hkpConstraintInfo& infoOut) const;
};

void hkpDeformableAngConstraintAtom::addToConstraintInfo(hkpConstraintInfo& infoOut) const
{
    infoOut.m_sizeOfSchemas += 128;
    infoOut.m_numSolverResults += 3;
    infoOut.m_numSolverElemTemps += 3;
}

// @f4 0x1419c87f0  Havok/physics/constraint/atom/hkpConstraintAtom.h:268
// The counter block the update touches: three words at +0x04, +0x08 and +0x0c.
struct CounterBlock {
    int m_reserved;   // +0x00
    int m_a;          // +0x04
    int m_b;          // +0x08
    int m_c;          // +0x0c
};

// src: no development-build name is bound to this address
void hkpDeformableLinConstraintAtom_addToConstraintInfo(void* owner, CounterBlock* counters)
{
    counters->m_a += 128;
    counters->m_b += 3;
    counters->m_c += 3;
}

// @f4 0x1419c8800  Havok/physics/constraint/atom/hkpConstraintAtom.h:617
void hkpLinConstraintAtom_addToConstraintInfo(void* unused, Stats* stats)
{
    stats->unk04 += 0x30;
    stats->unk08++;
    stats->unk0c++;
}

// @f4 0x1419c8810  Havok/physics/constraint/atom/hkpConstraintAtom.h:1032
namespace ns_hkpLinFrictionConstraintAtom_addToConstraintInfo {
// src: PC_PDB_2019 0x1419c8810

class hkpConstraintMotor;
struct hkpLinMotorConstraintAtom
{
    void addToConstraintInfo(hkpConstraintInfo& infoOut) const;

    unsigned char m_unk000[2];             // 0x00
    bool m_isEnabled;                      // 0x02
    unsigned char m_motorAxis;             // 0x03
    short m_initializedOffset;             // 0x04
    short m_previousTargetPositionOffset;  // 0x06
    float m_targetPosition;                // 0x08
    hkpConstraintMotor* m_motor;                         // 0x10
};

void hkpLinMotorConstraintAtom::addToConstraintInfo(hkpConstraintInfo& infoOut) const
{
    infoOut.m_sizeOfSchemas += 0x40;
    infoOut.m_numSolverResults += 2;
    infoOut.m_numSolverElemTemps += 2;
}
}   // namespace ns_hkpLinFrictionConstraintAtom_addToConstraintInfo

// @f4 0x1419c8820  Havok/physics/constraint/atom/hkpConstraintAtom.h:677
void hkpLinLimitConstraintAtom_addToConstraintInfo(void* unused, Stats* stats)
{
    stats->unk04 += 0x40;
    stats->unk08++;
    stats->unk0c++;
}

// @f4 0x1419c8830  Havok/physics/constraint/atom/hkpConstraintAtom.h:1201
namespace ns_hkpLinMotorConstraintAtom_addToConstraintInfo {
struct hkpLinMotorConstraintAtom;
struct hkpConstraintInfo
{
    uint32_t m_maxSizeOfSchema;
    uint32_t m_sizeOfSchemas;
    uint32_t m_numSolverResults;
    uint32_t m_numSolverElemTemps;
};

void hkpLinMotorConstraintAtom_addToConstraintInfo(const hkpLinMotorConstraintAtom* unused, hkpConstraintInfo& infoOut)
{
    infoOut.m_sizeOfSchemas += 0x50;
    infoOut.m_numSolverResults += 2;
    infoOut.m_numSolverElemTemps += 2;
}
}   // namespace ns_hkpLinMotorConstraintAtom_addToConstraintInfo

// @f4 0x1419c8840  Havok/physics/constraint/atom/hkpConstraintAtom.h:646
void hkpLinSoftConstraintAtom_addToConstraintInfo(void* unused, Stats* stats)
{
    stats->unk04 += 0x40;
    stats->unk08++;
    stats->unk0c++;
}

// @f4 0x1419c8850  Havok/physics/constraint/atom/hkpConstraintAtom.h:1239
void hkpPulleyConstraintAtom_addToConstraintInfo(void* unused, Stats* stats)
{
    stats->unk04 += 0x40;
    stats->unk08++;
    stats->unk0c++;
}

// @f4 0x1419c8860  Havok/physics/constraint/atom/hkpConstraintAtom.h:1266
void hkpRackAndPinionConstraintAtom_addToConstraintInfo(void* unused, Stats* stats)
{
    stats->unk04 += 0x40;
    stats->unk08++;
    stats->unk0c++;
}

// @f4 0x1419c8870  Havok/physics/constraint/atom/hkpConstraintAtom.h:996
namespace ns_hkpRagdollMotorConstraintAtom_addToConstraintInfo {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

struct hkpConstraintInfo
{
    uint8_t unknown000[0x4];
    uint32_t m_sizeOfSchemas;
    uint32_t m_numSolverResults;
    uint32_t m_numSolverElemTemps;
};

struct hkpRagdollMotorConstraintAtom
{
    uint8_t unknown000[0x4];
    void addToConstraintInfo(hkpConstraintInfo& info) const;
};

void hkpRagdollMotorConstraintAtom::addToConstraintInfo(hkpConstraintInfo& infoOut) const
{
    infoOut.m_sizeOfSchemas += 0xc0;
    infoOut.m_numSolverResults += 6;
    infoOut.m_numSolverElemTemps += 6;
}
}   // namespace ns_hkpRagdollMotorConstraintAtom_addToConstraintInfo

// @f4 0x1419c8880  Havok/physics/constraint/atom/hkpConstraintAtom.h:491
void hkpStiffSpringConstraintAtom_addToConstraintInfo(void* unused, Stats* stats)
{
    stats->unk04 += 0x30;
    stats->unk08++;
    stats->unk0c++;
}

// @f4 0x1419c8890  Havok/physics/constraint/atom/hkpConstraintAtom.h:804
void hkpTwistLimitConstraintAtom_addToConstraintInfo(void* unused, Stats* stats)
{
    stats->unk04 += 0x30;
    stats->unk08++;
    stats->unk0c++;
}

// @f4 0x1419c88a0  Havok/physics/constraint/atom/hkpConstraintAtom.h:1137
namespace ns_hkpWheelFrictionConstraintAtom_addToConstraintInfo {
class hkpWheelFrictionConstraintAtom {
public:
    void addToConstraintInfo(hkpConstraintInfo& infoOut) const;
};

// src: PC_PDB_2019 0x1419c88a0
void hkpWheelFrictionConstraintAtom::addToConstraintInfo(hkpConstraintInfo& infoOut) const {
    infoOut.m_sizeOfSchemas += 0x70;
    infoOut.m_numSolverElemTemps += 2;
}
}   // namespace ns_hkpWheelFrictionConstraintAtom_addToConstraintInfo

// @f4 0x1419c88b0  Havok/physics/constraint/atom/hkpConstraintAtom.h:707
namespace ns_hkp2dAngConstraintAtom_next {
// src: PC_PDB_2019 0x1419c88b0
struct hkpConstraintAtom;
class hkpAngConstraintAtom {
public:
    struct hkpConstraintAtom * next() const;
};

struct hkpConstraintAtom * hkpAngConstraintAtom::next() const
{
    return reinterpret_cast<struct hkpConstraintAtom *>(const_cast<char*>(reinterpret_cast<const char*>(this)) + 0x10);
}
}   // namespace ns_hkp2dAngConstraintAtom_next

// @f4 0x1419c88c0  Havok/physics/constraint/atom/hkpConstraintAtom.h:233
namespace ns_hkp3dAngConstraintAtom_next {
// src: PC_PDB_2019 0x1419c88c0
struct hkpConstraintAtom;
class hkp3dAngConstraintAtom {
public:
    struct hkpConstraintAtom * next() const;
};

struct hkpConstraintAtom * hkp3dAngConstraintAtom::next() const
{
    return reinterpret_cast<struct hkpConstraintAtom *>(const_cast<char*>(reinterpret_cast<const char*>(this)) + 0x10);
}
}   // namespace ns_hkp3dAngConstraintAtom_next

// @f4 0x1419c88d0  Havok/physics/constraint/atom/hkpConstraintAtom.h:735
namespace ns_hkpAngConstraintAtom_next {
// src: PC_PDB_2019 0x1419c88d0
struct hkpConstraintAtom;
class hkpAngLimitConstraintAtom {
public:
    struct hkpConstraintAtom * next() const;
};

struct hkpConstraintAtom * hkpAngLimitConstraintAtom::next() const
{
    return reinterpret_cast<struct hkpConstraintAtom *>(const_cast<char*>(reinterpret_cast<const char*>(this)) + 0x10);
}
}   // namespace ns_hkpAngConstraintAtom_next

// @f4 0x1419c88e0  Havok/physics/constraint/atom/hkpConstraintAtom.h:897
namespace ns_hkpAngFrictionConstraintAtom_next {
// src: PC_PDB_2019 0x1419c88e0
struct hkpConstraintAtom;
class hkpAngFrictionConstraintAtom {
public:
    struct hkpConstraintAtom * next() const;
};

struct hkpConstraintAtom * hkpAngFrictionConstraintAtom::next() const
{
    return reinterpret_cast<struct hkpConstraintAtom *>(const_cast<char*>(reinterpret_cast<const char*>(this)) + 0x10);
}
}   // namespace ns_hkpAngFrictionConstraintAtom_next

// @f4 0x1419c88f0  Havok/physics/constraint/atom/hkpConstraintAtom.h:772
namespace ns_hkpAngLimitConstraintAtom_next {
// src: PC_PDB_2019 0x1419c88f0
struct hkpConstraintAtom;
class hkpBallSocketConstraintAtom {
public:
    struct hkpConstraintAtom * next() const;
};

struct hkpConstraintAtom * hkpBallSocketConstraintAtom::next() const
{
    return reinterpret_cast<struct hkpConstraintAtom *>(const_cast<char*>(reinterpret_cast<const char*>(this)) + 0x10);
}
}   // namespace ns_hkpAngLimitConstraintAtom_next

// @f4 0x1419c8900  Havok/physics/constraint/atom/hkpConstraintAtom.h:940
// src: PC_PDB_2019 0x1419c8900
class hkpAngMotorConstraintAtom {
public:
    struct hkpConstraintAtom * next() const;
};

struct hkpConstraintAtom * hkpAngMotorConstraintAtom::next() const
{
    return reinterpret_cast<struct hkpConstraintAtom *>(const_cast<char*>(reinterpret_cast<const char*>(this)) + 0x28);
}

// @f4 0x1419c8910  Havok/physics/constraint/atom/hkpConstraintAtom.h:379
namespace ns_hkpBallSocketConstraintAtom_next {
struct hkpConstraintAtom;
struct Obj
{
    char pad[16];
    char f;
};

void* hkpBallSocketConstraintAtom_next(Obj* p)
{
    return &p->f;
}
}   // namespace ns_hkpBallSocketConstraintAtom_next

// @f4 0x1419c8920  Havok/physics/constraint/atom/hkpConstraintAtom.h:1311
namespace ns_hkpCogWheelConstraintAtom_next {
// src: PC_PDB_2019 0x1419c8920
struct hkpConstraintAtom;
class hkpCogWheelConstraintAtom {
public:
    struct hkpConstraintAtom * next() const;
};

struct hkpConstraintAtom * hkpCogWheelConstraintAtom::next() const
{
    return reinterpret_cast<struct hkpConstraintAtom *>(const_cast<char*>(reinterpret_cast<const char*>(this)) + 0x10);
}
}   // namespace ns_hkpCogWheelConstraintAtom_next

// @f4 0x1419c8930  Havok/physics/constraint/atom/hkpConstraintAtom.h:850
namespace ns_hkpConeLimitConstraintAtom_next {
struct hkpConstraintAtom;
struct Obj
{
    char pad[32];
    char f;
};

void* hkpConeLimitConstraintAtom_next(Obj* p)
{
    return &p->f;
}
}   // namespace ns_hkpConeLimitConstraintAtom_next

// @f4 0x1419c8940  Havok/physics/constraint/atom/hkpConstraintAtom.h:319
namespace ns_hkpDeformableAngConstraintAtom_next {
// src: PC_PDB_2019 0x1419c8940
struct hkpConstraintAtom;
class hkpDeformableAngConstraintAtom {
public:
    struct hkpConstraintAtom * next() const;
};

struct hkpConstraintAtom * hkpDeformableAngConstraintAtom::next() const
{
    return reinterpret_cast<struct hkpConstraintAtom *>(const_cast<char*>(reinterpret_cast<const char*>(this)) + 0x60);
}
}   // namespace ns_hkpDeformableAngConstraintAtom_next

// @f4 0x1419c8950  Havok/physics/constraint/atom/hkpConstraintAtom.h:266
namespace ns_hkpDeformableLinConstraintAtom_next {
struct hkpConstraintAtom;
struct Obj
{
    char pad[96];
    char f;
};

void* hkpDeformableLinConstraintAtom_next(Obj* p)
{
    return &p->f;
}
}   // namespace ns_hkpDeformableLinConstraintAtom_next

// @f4 0x1419c8960  Havok/physics/constraint/atom/hkpConstraintAtom.h:1030
namespace ns_hkpLinFrictionConstraintAtom_next {
// src: PC_PDB_2019 0x1419c8960
struct hkpConstraintAtom;
class hkpLinFrictionConstraintAtom {
public:
    struct hkpConstraintAtom * next() const;
};

struct hkpConstraintAtom * hkpLinFrictionConstraintAtom::next() const
{
    return reinterpret_cast<struct hkpConstraintAtom *>(const_cast<char*>(reinterpret_cast<const char*>(this)) + 0x10);
}
}   // namespace ns_hkpLinFrictionConstraintAtom_next

// @f4 0x1419c8970  Havok/physics/constraint/atom/hkpConstraintAtom.h:675
namespace ns_hkpLinLimitConstraintAtom_next {
// src: PC_PDB_2019 0x1419c8970
struct hkpConstraintAtom;
class hkpLinSoftConstraintAtom {
public:
    struct hkpConstraintAtom * next() const;
};

struct hkpConstraintAtom * hkpLinSoftConstraintAtom::next() const
{
    return reinterpret_cast<struct hkpConstraintAtom *>(const_cast<char*>(reinterpret_cast<const char*>(this)) + 0x10);
}
}   // namespace ns_hkpLinLimitConstraintAtom_next

// @f4 0x1419c8980  Havok/physics/constraint/atom/hkpConstraintAtom.h:1199
namespace ns_hkpLinMotorConstraintAtom_next {
// src: PC_PDB_2019 0x1419c8980
struct hkpConstraintAtom;
class hkpLinMotorConstraintAtom {
public:
    struct hkpConstraintAtom * next() const;
};

struct hkpConstraintAtom * hkpLinMotorConstraintAtom::next() const
{
    return reinterpret_cast<struct hkpConstraintAtom *>(const_cast<char*>(reinterpret_cast<const char*>(this)) + 0x18);
}
}   // namespace ns_hkpLinMotorConstraintAtom_next

// @f4 0x1419c8990  Havok/physics/constraint/atom/hkpConstraintAtom.h:644
namespace ns_hkpLinSoftConstraintAtom_next {
// src: PC_PDB_2019 0x1419c8990
struct hkpConstraintAtom;
class hkpRackAndPinionConstraintAtom {
public:
    struct hkpConstraintAtom * next() const;
};

struct hkpConstraintAtom * hkpRackAndPinionConstraintAtom::next() const
{
    return reinterpret_cast<struct hkpConstraintAtom *>(const_cast<char*>(reinterpret_cast<const char*>(this)) + 0x10);
}
}   // namespace ns_hkpLinSoftConstraintAtom_next

// @f4 0x1419c89a0  Havok/physics/constraint/atom/hkpConstraintAtom.h:1237
// src: PC_PDB_2019 0x1419c89a0
class hkpPulleyConstraintAtom {
public:
    struct hkpConstraintAtom * next() const;
};

struct hkpConstraintAtom * hkpPulleyConstraintAtom::next() const
{
    return reinterpret_cast<struct hkpConstraintAtom *>(const_cast<char*>(reinterpret_cast<const char*>(this)) + 0x40);
}

// @f4 0x1419c89b0  Havok/physics/constraint/atom/hkpConstraintAtom.h:1264
// Returns a pointer to the member located at offset 0x10 of the object.
void* hkpRackAndPinionConstraintAtom_next(void* pThis) {
    return static_cast<char*>(pThis) + 0x10;
}

// @f4 0x1419c89c0  Havok/physics/constraint/atom/hkpConstraintAtom.h:994
// src: PC_PDB_2019 0x1419c89c0
class hkpRagdollMotorConstraintAtom {
public:
    struct hkpConstraintAtom * next() const;
};

struct hkpConstraintAtom * hkpRagdollMotorConstraintAtom::next() const
{
    return reinterpret_cast<struct hkpConstraintAtom *>(const_cast<char*>(reinterpret_cast<const char*>(this)) + 0x60);
}

// @f4 0x1419c89d0  Havok/physics/constraint/atom/hkpConstraintAtom.h:565
// Object whose data member begins at byte offset 0x70.
struct Container {
    char prefix[0x70];
    int value;
};

// Returns the address of the value member held by the container.
int* hkpSetLocalRotationsConstraintAtom_next(Container* container) {
    return &container->value;
}

// @f4 0x1419c89e0  Havok/physics/constraint/atom/hkpConstraintAtom.h:517
namespace ns_hkpSetLocalTransformsConstraintAtom_next {
struct hkpConstraintAtom;
struct Object;

struct Object
{
    uint8_t pad0[0x90];
    unsigned char m90; // +0x90
};


void* hkpSetLocalTransformsConstraintAtom_next(Object* apArg1)
{
    return &apArg1->m90;
}
}   // namespace ns_hkpSetLocalTransformsConstraintAtom_next

// @f4 0x1419c89f0  Havok/physics/constraint/atom/hkpConstraintAtom.h:541
// hkpSetLocalTranslationsConstraintAtom_next: returns a pointer to the object's data at offset 0x30.
void* hkpSetLocalTranslationsConstraintAtom_next(void* object)
{
    return (char*)object + 0x30;
}

// @f4 0x1419c8a00  Havok/physics/constraint/atom/hkpConstraintAtom.h:167
namespace ns_hkpSetupStabilizationAtom_next {
// src: PC_PDB_2019 0x1419c8a00
struct hkpConstraintAtom;
class hkpSetupStabilizationAtom {
public:
    struct hkpConstraintAtom * next() const;
};

struct hkpConstraintAtom * hkpSetupStabilizationAtom::next() const
{
    return reinterpret_cast<struct hkpConstraintAtom *>(const_cast<char*>(reinterpret_cast<const char*>(this)) + 0x10);
}
}   // namespace ns_hkpSetupStabilizationAtom_next

// @f4 0x1419c8a10  Havok/physics/constraint/atom/hkpConstraintAtom.h:489
// Returns a pointer to the member at offset 0xC of the supplied object.
void* hkpStiffSpringConstraintAtom_next(void* self) {
    return (char*)self + 0xC;
}

// @f4 0x1419c8a20  Havok/physics/constraint/atom/hkpConstraintAtom.h:802
namespace ns_hkpTwistLimitConstraintAtom_next {
// src: PC_PDB_2019 0x1419c8a20
struct hkpConstraintAtom;
class hkpTwistLimitConstraintAtom {
public:
    struct hkpConstraintAtom * next() const;
};

struct hkpConstraintAtom * hkpTwistLimitConstraintAtom::next() const
{
    return reinterpret_cast<struct hkpConstraintAtom *>(const_cast<char*>(reinterpret_cast<const char*>(this)) + 0x20);
}
}   // namespace ns_hkpTwistLimitConstraintAtom_next

// @f4 0x1419c8a30  Havok/physics/constraint/atom/hkpConstraintAtom.h:1135
namespace ns_hkpWheelFrictionConstraintAtom_next {
// src: PC_PDB_2019 0x1419c8a30
struct hkpConstraintAtom;
class hkpWheelFrictionConstraintAtom {
public:
    struct hkpConstraintAtom * next() const;
};

struct hkpConstraintAtom * hkpWheelFrictionConstraintAtom::next() const
{
    return reinterpret_cast<struct hkpConstraintAtom *>(const_cast<char*>(reinterpret_cast<const char*>(this)) + 0x30);
}
}   // namespace ns_hkpWheelFrictionConstraintAtom_next

// @f4 0x1419c8a40  Havok/physics/constraint/atom/hkpConstraintAtom.h:383
// src: RTTI, NiColorInterpolator, virtual function slot 63.
int hkpBallSocketConstraintAtom_numSolverResults()
{
    return 3;
}
