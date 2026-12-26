// src/f4staging/f4blk_141930000_1_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141931590
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace f4m_141931590 {
// src: rebuilt from the listing and PDB layouts (PC_PDB_2019 0x141931590); hkpParametricCurve virtual names/order from PC_PDB_2019 type stream (cf. SDK hkpParametricCurve.h); hkp1d*Info layouts from PC_PDB_2019; callees named FUN_<addr> (names: dl/pdb155_names.tsv)
#define hkSse_floatThree DAT_142db9ea0
#define hkSse_floatHalf DAT_142db9eb0
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// Layout header for hkpPointToPathConstraintData::buildJacobian (0x141931590, 1101 bytes). Inline this text into the source; keep the shared include.
//
// decorated:  ?buildJacobian@hkpPointToPathConstraintData@@UEAAXAEBVhkpConstraintQueryIn@@AEAVhkpConstraintQueryOut@@@Z
// signature:  public: virtual void __cdecl hkpPointToPathConstraintData::buildJacobian(class hkpConstraintQueryIn const &,class hkpConstraintQueryOut &)
// params:     hkpConstraintQueryIn const & in, hkpConstraintQueryOut & out
// locals:     ws_T_Rks, ws_T_Aks, bp, pathPoint, tangent, lfi, bp2, rightR, bpLim  (names only: the PDB facts carry no local types)
// inlined:    (none recorded)
// callee:     0x141507a10 hkTransformf::setMul
//   note:     hkTransformf::setMul is a member of the shared hkTransformf: public: void __cdecl hkTransformf::setMul(class hkTransformf const &,class hkTransformf const &)
// vcalls:     through vtable slots +0x28 (slot 5), +0x30 (slot 6), +0x38 (slot 7), +0x40 (slot 8), +0x48 (slot 9), +0x50 (slot 10), +0x58 (slot 11), +0x88 (slot 17)
//   vtable:   hkpConstraintData: slot 4 (+0x20) holds _purecall, not a hkpConstraintData member (folded code or pure virtual)
//   vtable:   hkpParametricCurve: slot 4 (+0x20) holds _purecall, not a hkpParametricCurve member (folded code or pure virtual)
//   vtable:   hkpPointToPathConstraintData: base hkpConstraintData: slot 4 (+0x20) holds _purecall, not a hkpConstraintData member (folded code or pure virtual)
// lines:      93 statement groups from the dev PDB line table (1.10.155 rva 0x1931580, relocations only)
//   +0x00..+0x2a hkppointtopathconstraintdata.cpp:85  12 ins
//   +0x2b..+0x2e hkppointtopathconstraintdata.cpp:88  1 ins
//   +0x2f..+0x34 hkppointtopathconstraintdata.cpp:85  2 ins
//   +0x35..+0x55 hkppointtopathconstraintdata.cpp:88  7 ins  calls qword ptr [rsi + 0x88]
//   +0x56..+0x6a hkppointtopathconstraintdata.cpp:102  4 ins  calls ?setMul@hkTransformf@@QEAAXAEBV1@0@Z
//   +0x6b..+0x7b hkppointtopathconstraintdata.cpp:103  4 ins  calls ?setMul@hkTransformf@@QEAAXAEBV1@0@Z
//   +0x7c..+0x83 hkppointtopathconstraintdata.cpp:115  2 ins
//   +0x84..+0x94 hkppointtopathconstraintdata.cpp:114  4 ins
//   +0x95..+0x9e hkppointtopathconstraintdata.cpp:115  2 ins
//   +0x9f..+0xe3 hkppointtopathconstraintdata.cpp:114  20 ins
//   +0xe4..+0xee hkppointtopathconstraintdata.cpp:115  3 ins  calls qword ptr [rax + 0x28]
//   +0xef..+0xf3 hkppointtopathconstraintdata.cpp:116  1 ins
//   +0xf4..+0xf8 hkppointtopathconstraintdata.cpp:124  1 ins
//   +0xf9..+0xff hkppointtopathconstraintdata.cpp:116  2 ins
//   +0x100..+0x104 hkppointtopathconstraintdata.cpp:115  1 ins
//   +0x105..+0x108 hkppointtopathconstraintdata.cpp:124  1 ins
//   +0x109..+0x115 hkppointtopathconstraintdata.cpp:116  3 ins
//   +0x116..+0x118 hkppointtopathconstraintdata.cpp:124  1 ins
//   +0x119..+0x12a hkppointtopathconstraintdata.cpp:116  4 ins
//   +0x12b..+0x12d hkppointtopathconstraintdata.cpp:124  1 ins
//   +0x12e..+0x136 hkppointtopathconstraintdata.cpp:116  2 ins
//   +0x137..+0x139 hkppointtopathconstraintdata.cpp:124  1 ins  calls qword ptr [rax + 0x30]
//   +0x13a..+0x160 hkppointtopathconstraintdata.cpp:126  10 ins
//   +0x161..+0x164 hkppointtopathconstraintdata.cpp:132  1 ins
//   +0x165..+0x167 hkppointtopathconstraintdata.cpp:126  1 ins
//   +0x168..+0x176 hkppointtopathconstraintdata.cpp:127  3 ins
//   +0x177..+0x179 hkppointtopathconstraintdata.cpp:132  1 ins
//   +0x17a..+0x1d8 hkppointtopathconstraintdata.cpp:127  27 ins
//   +0x1d9..+0x21d hkppointtopathconstraintdata.cpp:128  19 ins
//   +0x21e..+0x220 hkppointtopathconstraintdata.cpp:129  1 ins
//   +0x221..+0x223 hkppointtopathconstraintdata.cpp:128  1 ins
//   +0x224..+0x227 hkppointtopathconstraintdata.cpp:129  1 ins
//   +0x228..+0x22a hkppointtopathconstraintdata.cpp:128  1 ins
//   +0x22b..+0x22f hkppointtopathconstraintdata.cpp:132  1 ins
//   +0x230..+0x232 hkppointtopathconstraintdata.cpp:128  1 ins
//   +0x233..+0x24b hkppointtopathconstraintdata.cpp:129  6 ins
//   +0x24c..+0x24e hkppointtopathconstraintdata.cpp:132  1 ins  calls qword ptr [rax + 0x48]
//   +0x24f..+0x259 hkppointtopathconstraintdata.cpp:136  2 ins
//   +0x25a..+0x266 hkppointtopathconstraintdata.cpp:139  2 ins
//   +0x267..+0x277 hkppointtopathconstraintdata.cpp:136  3 ins
//   +0x278..+0x27a hkppointtopathconstraintdata.cpp:139  1 ins
//   +0x27b..+0x282 hkppointtopathconstraintdata.cpp:136  2 ins
//   +0x283..+0x284 hkppointtopathconstraintdata.cpp:139  1 ins
//   +0x285..+0x28f hkppointtopathconstraintdata.cpp:150  3 ins
//   +0x290..+0x295 hkppointtopathconstraintdata.cpp:148  1 ins
//   +0x296..+0x29a hkppointtopathconstraintdata.cpp:144  1 ins
//   +0x29b..+0x2a0 hkppointtopathconstraintdata.cpp:147  1 ins
//   +0x2a1..+0x2a5 hkppointtopathconstraintdata.cpp:149  1 ins
//   +0x2a6..+0x2ae hkppointtopathconstraintdata.cpp:150  2 ins
//   +0x2af..+0x2b8 hkppointtopathconstraintdata.cpp:158  3 ins
//   +0x2b9..+0x2bc hkppointtopathconstraintdata.cpp:155  1 ins
//   +0x2bd..+0x2c1 hkppointtopathconstraintdata.cpp:156  1 ins
//   +0x2c2..+0x2c5 hkppointtopathconstraintdata.cpp:157  1 ins
//   +0x2c6..+0x2ca hkppointtopathconstraintdata.cpp:158  1 ins
//   +0x2cb..+0x2d1 hkppointtopathconstraintdata.cpp:160  2 ins
//   +0x2d2..+0x2d6 hkppointtopathconstraintdata.cpp:159  1 ins
//   +0x2d7..+0x2de hkppointtopathconstraintdata.cpp:160  2 ins
//   +0x2df..+0x2e8 hkppointtopathconstraintdata.cpp:165  2 ins
//   +0x2e9..+0x2ec hkppointtopathconstraintdata.cpp:169  1 ins
//   +0x2ed..+0x2f0 hkppointtopathconstraintdata.cpp:170  1 ins
//   +0x2f1..+0x2fb hkppointtopathconstraintdata.cpp:171  3 ins
//   +0x2fc..+0x300 hkppointtopathconstraintdata.cpp:169  1 ins
//   +0x301..+0x305 hkppointtopathconstraintdata.cpp:170  1 ins
//   +0x306..+0x30a hkppointtopathconstraintdata.cpp:168  1 ins
//   +0x30b..+0x30f hkppointtopathconstraintdata.cpp:171  1 ins
//   +0x310..+0x315 hkppointtopathconstraintdata.cpp:174  1 ins
//   +0x316..+0x320 hkppointtopathconstraintdata.cpp:175  3 ins
//   +0x321..+0x329 hkppointtopathconstraintdata.cpp:173  2 ins
//   +0x32a..+0x335 hkppointtopathconstraintdata.cpp:174  3 ins
//   +0x336..+0x33a hkppointtopathconstraintdata.cpp:175  1 ins
//   +0x33b..+0x340 hkppointtopathconstraintdata.cpp:177  2 ins
//   +0x341..+0x354 hkppointtopathconstraintdata.cpp:179  5 ins  calls qword ptr [rax + 0x50]
//   +0x355..+0x359 hkppointtopathconstraintdata.cpp:180  1 ins
//   +0x35a..+0x35d hkppointtopathconstraintdata.cpp:182  1 ins
//   +0x35e..+0x368 hkppointtopathconstraintdata.cpp:186  3 ins
//   +0x369..+0x36d hkppointtopathconstraintdata.cpp:182  1 ins
//   +0x36e..+0x38f hkppointtopathconstraintdata.cpp:180  9 ins
//   +0x390..+0x398 hkppointtopathconstraintdata.cpp:184  2 ins
//   +0x399..+0x39b hkppointtopathconstraintdata.cpp:180  1 ins
//   +0x39c..+0x3a3 hkppointtopathconstraintdata.cpp:183  2 ins
//   ... 13 more groups
//   statement order: 85 88 85 88 102 103 115 114 115 114 115 116 124 116 115 124 116 124 116 124 116 124 126 132 126 127 132 127 128 129 128 129 128 132 128 129 132 136 139 136 139 136 139 150 148 144 147 149 150 158 155 156 157 158 160 159 160 165 169 170
// NOTE:       hkArray growth: the prelude's pushBack/reserve name hkContainerHeapAllocator::s_alloc (game: DAT_14382a4d0). On 2026-11-28
//             the checker showed that lea as an unnamed [rip] row with s_alloc, with extern hkContainerHeapAllocator::Allocator DAT_14382a4d0
//             and with a byte-array cast alike (one row each time); pushBack and an explicit _reserveMore + pushBackUnchecked gave the same code.
//             Index with a[(int)i] (operator[]), not a.begin()[i]: on 141755c00 begin() moved the address math (5 rows -> 15).
// object:     hkpPointToPathConstraintData.obj  (module hkpPointToPathConstraintData.obj, compiler 17.0.61030.0, build_diff relocations only, tier high)
// source:     Havok/Physics/Constraint/Data/PointToPath/hkpPointToPathConstraintData.cpp
// flags:      -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -Gd -TP
// NOTE:       this unit is /fp:fast WITHOUT /EHsc (no C++ exception handling): check with those flags
// defines:    _WINDOWS WIN32 _WIN32 NDEBUG _LIB _ALLOW_ITERATOR_DEBUG_LEVEL_MISMATCH HK_DISABLE_MATH_CONSTRUCTORS HK_DISABLE_OLD_VECTOR4_INTERFACE HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION HK_PHYSICS_BUILD _UNICODE UNICODE
// class hdr:  havok/source/physics/constraint/data/pointtopath/hkppointtopathconstraintdata.h:21
// types:      12 defined here, 2 forward-declared, 4 enums
// enums:      hkpConstraintAtom::AtomType, hkpPointToPathConstraintData::OrientationConstraintType, hkpVelocityAccumulator::hkpAccumulatorContext, hkpVelocityAccumulator::hkpAccumulatorType (no class record: taken as enums, 4 bytes; enumerators not in the facts)
// Every field below is at its PDB offset; the checks at the end generate no code.

#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif

struct hkpBridgeAtoms;
struct hkpBridgeConstraintAtom;
struct hkpConstraintAtom;
class hkpConstraintData;
struct hkpConstraintInstance;
class hkpConstraintQueryIn;
class hkpConstraintQueryOut;
class hkpConstraintQueryStepInfo;
struct hkpConstraintRuntime;
class hkpJacobianSchema;
struct hkpSolverResults;
class hkpParametricCurve;
class hkpPointToPathConstraintData;
class hkpVelocityAccumulator;
struct hkpViolatedConstraintArray;
// havok/source/physics/constraint/atom/hkpconstraintatom.h:32  (size 0x2)
struct hkpConstraintAtom
{
    enum AtomType {};   // enumerators are not in the PDB facts
    hkEnum<hkpConstraintAtom::AtomType,unsigned short> m_type;   // 0x0
};
// havok/source/physics/constraint/atom/bridge/hkpbridgeconstraintatom.h:24  (size 0x20)
struct hkpBridgeConstraintAtom : public hkpConstraintAtom
{
    void* m_buildJacobianFunc;   // 0x8; function pointer of unrecorded signature
    hkpConstraintData* m_constraintData;   // 0x10
    unsigned char m_padding[4];   // 0x18
};
// havok/source/physics/constraint/atom/bridge/hkpbridgeconstraintatom.h:68  (size 0x20)
struct hkpBridgeAtoms
{
    hkpBridgeConstraintAtom m_bridgeAtom;   // 0x0
};
// havok/source/physics/constraint/data/hkpconstraintdata.h:33  (size 0x18)
class hkpConstraintData : public hkReferencedObject
{
public:
    // virtual list not emitted: slot 4 (+0x20) holds _purecall, not a hkpConstraintData member (folded code or pure virtual)
    unsigned __int64 m_userData;   // 0x10
};
// havok/source/physics/constraint/data/pointtopath/hkppointtopathconstraintdata.h:21  (size 0xd0)
class hkpPointToPathConstraintData : public hkpConstraintData
{
public:
    enum OrientationConstraintType {};   // enumerators are not in the PDB facts
    // virtual list not emitted: base hkpConstraintData: slot 4 (+0x20) holds _purecall, not a hkpConstraintData member (folded code or pure virtual)
    virtual void buildJacobian(hkpConstraintQueryIn const & in, hkpConstraintQueryOut & out);   // the target
    unsigned char pad_0018[0x8];
    hkpBridgeAtoms m_atoms;   // 0x20
    hkpParametricCurve* m_path;   // 0x40
    float m_maxFrictionForce;   // 0x48
    hkEnum<hkpPointToPathConstraintData::OrientationConstraintType,signed char> m_angularConstrainedDOF;   // 0x4c
    hkTransformf m_transform_OS_KS[2];   // 0x50
};
// havok/source/physics/constraint/data/pointtopath/hkpparametriccurve.h:16  (size 0x10)
class hkpParametricCurve : public hkReferencedObject
{
public:
    virtual void getPoint(float t, hkVector4f& pointOnPathOut) const = 0;
    virtual float getNearestPoint(float t, const hkVector4f& nearPoint, hkVector4f& pointOnPathOut) const = 0;
    virtual void getTangent(float t, hkVector4f& tangentOut) const = 0;
    virtual float getStart() const = 0;
    virtual float getEnd() const = 0;
    virtual float getLengthFromStart(float t) const = 0;
    virtual void getBinormal(float t, hkVector4f& up) const = 0;
    virtual hkBool isClosedLoop() const = 0;
};
// Havok/physics/constraintsolver/constraint/hkpconstraintqueryin.h:21  (size 0x30)
class hkpConstraintQueryStepInfo
{
public:
    hkPadSpu<float> m_subStepDeltaTime;   // 0x0
    hkPadSpu<float> m_microStepDeltaTime;   // 0x4
    hkPadSpu<float> m_subStepInvDeltaTime;   // 0x8
    hkPadSpu<float> m_frameDeltaTime;   // 0xc
    hkPadSpu<float> m_frameInvDeltaTime;   // 0x10
    hkPadSpu<float> m_invNumSteps;   // 0x14
    hkPadSpu<float> m_invNumStepsTimesMicroSteps;   // 0x18
    hkPadSpu<float> m_maxConstraintViolationSqrd;   // 0x1c
    hkPadSpu<float> m_rhsFactor;   // 0x20
    hkPadSpu<float> m_virtMassFactor;   // 0x24
    hkPadSpu<float> m_frictionRhsFactor;   // 0x28
    unsigned char pad_002c[0x4];
};
// Havok/physics/constraintsolver/constraint/hkpconstraintqueryin.h:56  (size 0x90)
class hkpConstraintQueryIn : public hkpConstraintQueryStepInfo
{
public:
    hkPadSpu<hkpVelocityAccumulator const *> m_bodyA;   // 0x30
    hkPadSpu<hkpVelocityAccumulator const *> m_bodyB;   // 0x38
    hkPadSpu<hkTransformf const *> m_transformA;   // 0x40
    hkPadSpu<hkTransformf const *> m_transformB;   // 0x48
    hkPadSpu<float> m_tau;   // 0x50
    hkPadSpu<float> m_damping;   // 0x54
    hkSimdFloat32 m_maxConstraintViolationSqrd;   // 0x60
    hkPadSpu<hkpConstraintInstance *> m_constraintInstance;   // 0x70
    hkPadSpu<hkpViolatedConstraintArray *> m_violatedConstraints;   // 0x78
    hkPadSpu<unsigned int> m_accumulatorAIndex;   // 0x80
    hkPadSpu<unsigned int> m_accumulatorBIndex;   // 0x84
    void (*m_beginConstraints)(const hkpConstraintQueryIn&, hkpConstraintQueryOut&, hkpSolverResults*, int);   // 0x88
};
// Havok/physics/constraintsolver/accumulator/hkpvelocityaccumulator.h:18  (size 0x80)
class hkpVelocityAccumulator
{
public:
    enum hkpAccumulatorContext {};   // enumerators are not in the PDB facts
    enum hkpAccumulatorType {};   // enumerators are not in the PDB facts
    hkEnum<hkpVelocityAccumulator::hkpAccumulatorType,unsigned char> m_type;   // 0x0
    hkEnum<hkpVelocityAccumulator::hkpAccumulatorContext,unsigned char> m_context;   // 0x1
    unsigned int m_deactivationClass;   // 0x4
    float m_gravityFactor;   // 0x8
    hkVector4f m_linearVel;   // 0x10
    hkVector4f m_angularVel;   // 0x20
    hkVector4f m_invMasses;   // 0x30
    hkVector4f m_scratch0;   // 0x40
    hkVector4f m_scratch1;   // 0x50
    hkVector4f m_scratch2;   // 0x60
    hkVector4f m_scratch3;   // 0x70
};
// Havok/physics/constraintsolver/solve/hkpsolverinfo.h:225  (size 0x408)
struct hkpViolatedConstraintArray
{
    unsigned int m_nextFreeElement;   // 0x0
    hkpConstraintInstance* m_constraints[128];   // 0x8
};
// Havok/physics/constraintsolver/constraint/hkpconstraintqueryout.h:19  (size 0x18)
class hkpConstraintQueryOut
{
public:
    hkPadSpu<hkpJacobianSchema *> m_jacobianSchemas;   // 0x0
    hkPadSpu<hkpConstraintRuntime *> m_constraintRuntime;   // 0x8
    hkPadSpu<void *> m_constraintRuntimeInMainMemory;   // 0x10
};
// Havok/physics/constraintsolver/jacobian/hkpjacobianschema.h:64  (size 0x1)
class hkpJacobianSchema
{
public:
};


struct hkp1dLinearBilateralConstraintInfo { hkVector4f m_pivotA; hkVector4f m_pivotB; hkVector4f m_constrainedDofW; };
struct hkp1dAngularBilateralConstraintInfo { hkVector4f m_zeroErrorAxisAinW; hkVector4f m_constrainedDofW; hkVector4f m_perpZeroErrorAxisBinW; };
struct hkp1dLinearLimitInfo : public hkp1dLinearBilateralConstraintInfo { float m_min; float m_max; };
struct hkp1dLinearFrictionInfo { hkVector4f m_pivot; hkVector4f m_constrainedDofW; float m_maxFrictionForce; hkpSolverResults* m_lastSolverResults; };

void FUN_1419e7d90(const hkp1dLinearBilateralConstraintInfo& bp, const hkpConstraintQueryIn& in, hkpConstraintQueryOut& out);
void FUN_1419e8440(const hkp1dAngularBilateralConstraintInfo& bp, const hkpConstraintQueryIn& in, hkpConstraintQueryOut& out);
void FUN_1419e85a0(const hkp1dLinearLimitInfo& bp, const hkpConstraintQueryIn& in, hkpConstraintQueryOut& out);
void FUN_1419e8790(const hkp1dLinearFrictionInfo& lfi, const hkpConstraintQueryIn& in, hkpConstraintQueryOut& out);

struct hkpSolverResults { float m_impulseApplied; float m_internalSolverData; };
struct hkpPTPRuntime { hkpSolverResults m_solverResults[8]; float m_parametricPosition; };

void hkpPointToPathConstraintData::buildJacobian(const hkpConstraintQueryIn& in, hkpConstraintQueryOut& out)
{
	in.m_beginConstraints(in, out, (hkpSolverResults*)out.m_constraintRuntime.val(), 8);

	hkTransformf ws_T_Rks;
	ws_T_Rks.setMul(*in.m_transformB.val(), m_transform_OS_KS[1]);
	hkTransformf ws_T_Aks;
	ws_T_Aks.setMul(*in.m_transformA.val(), m_transform_OS_KS[0]);

	hkpPTPRuntime* runtime = (hkpPTPRuntime*)out.m_constraintRuntime.val();
	hkp1dLinearBilateralConstraintInfo bp;
	hkVector4f pivotB;
	{
		hkVector4f pathPoint;
		hkVector4f d;
		d.setSub(ws_T_Aks.getTranslation(), ws_T_Rks.getTranslation());
		pathPoint._setRotatedInverseDir(ws_T_Rks.getRotation(), d);
		runtime->m_parametricPosition = m_path->getNearestPoint(runtime->m_parametricPosition, pathPoint, pathPoint);
		pivotB._setTransformedPos(ws_T_Rks, pathPoint);
	}

	hkVector4f tangentWs;
	{
		hkVector4f tangent;
		m_path->getTangent(runtime->m_parametricPosition, tangent);
		tangentWs._setRotatedDir(ws_T_Rks.getRotation(), tangent);
	}

	hkVector4f perp;
	hkVector4Util::calculatePerpendicularVector(tangentWs, perp);
	perp.normalize<3>();
	hkVector4f rightR;
	rightR.setCross(tangentWs, perp);

	hkVector4f piv;
	{
		hkReal len = m_path->getLengthFromStart(runtime->m_parametricPosition);
		hkSimdFloat32 s; s.setFromFloat(-len);
		piv.setMul(s, tangentWs);
		piv.add(ws_T_Aks.getTranslation());
	}
	if (m_maxFrictionForce > 0.0f)
	{
		hkp1dLinearFrictionInfo lfi;
		lfi.m_constrainedDofW = tangentWs;
		lfi.m_pivot = piv;
		lfi.m_maxFrictionForce = m_maxFrictionForce;
		lfi.m_lastSolverResults = runtime->m_solverResults;
		FUN_1419e8790(lfi, in, out);
	}
	bp.m_pivotA = ws_T_Aks.getTranslation();
	bp.m_pivotB = pivotB;
	bp.m_constrainedDofW = perp;
	FUN_1419e7d90(bp, in, out);
	bp.m_constrainedDofW = rightR;
	FUN_1419e7d90(bp, in, out);

	if (m_angularConstrainedDOF.val() > 1)
	{
		hkp1dAngularBilateralConstraintInfo bp2;
		bp2.m_zeroErrorAxisAinW = tangentWs;
		bp2.m_perpZeroErrorAxisBinW = ws_T_Aks.getColumn<2>();
		bp2.m_constrainedDofW = ws_T_Aks.getColumn<1>();
		FUN_1419e8440(bp2, in, out);
		bp2.m_perpZeroErrorAxisBinW = ws_T_Aks.getColumn<1>();
		bp2.m_constrainedDofW.setNeg<4>(ws_T_Aks.getColumn<2>());
		FUN_1419e8440(bp2, in, out);
		if (m_angularConstrainedDOF.val() == 3)
		{
			hkVector4f up;
			m_path->getBinormal(runtime->m_parametricPosition, up);
			hkVector4f upWs; upWs._setRotatedDir(ws_T_Rks.getRotation(), up);
			bp2.m_zeroErrorAxisAinW = ws_T_Aks.getColumn<2>();
			bp2.m_perpZeroErrorAxisBinW.setNeg<4>(upWs);
			bp2.m_constrainedDofW = ws_T_Aks.getColumn<0>();
			FUN_1419e8440(bp2, in, out);
		}
	}

	if (!m_path->isClosedLoop())
	{
		hkp1dLinearLimitInfo bpLim;
		bpLim.m_pivotA = ws_T_Aks.getTranslation();
		bpLim.m_pivotB = piv;
		bpLim.m_min = m_path->getLengthFromStart(m_path->getStart());
		bpLim.m_max = m_path->getLengthFromStart(m_path->getEnd());
		bpLim.m_constrainedDofW = tangentWs;
		FUN_1419e85a0(bpLim, in, out);
	}
}
}   // namespace f4m_141931590
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
