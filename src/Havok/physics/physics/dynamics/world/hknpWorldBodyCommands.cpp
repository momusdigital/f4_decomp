// Functions of Havok/physics/physics/dynamics/world/hknpWorldBodyCommands in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hknpSolverInfo.h"
#include <stdint.h>
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <windows.h>
#include <xmmintrin.h>
#include "havok_base.h"
#include "hkAabb16.h"
#include <emmintrin.h>
#include <algorithm>
#include "shared/ValueBuffer.h"
#include "shared/hknpConstraintIdDiscriminant.h"
#include "shared/hknpDeactivationState.h"
#include "shared/hknpStepInput.h"
#include "shared/hkpSolverResults.h"
#include "shared/hknpThreadSafetyCheck.h"
#include "hknpCollisionTypes.h"
#include "shared/hkBitFieldStorage.h"
#include "shared/hkBitFieldBase.h"
#include "shared/hkPtrAndInt.h"
#include "shared/hkSignal2.h"
#include "shared/hkFixedArray.h"
#include "shared/hkSignal.h"
#include "hkcdRay.h"
#include "shared/hknpBroadPhase.h"
#include "shared/hknpCollisionQueryContext.h"
#include "shared/hknpQueryFilterData.h"
#include "shared/hknpShapeKeyPath.h"
#include "shared/hknpShapeQueryInfo.h"
#include "shared/hknpSimulation.h"
#include "shared/hkDiagonalizedMassProperties.h"
#include "shared/hkSlot.h"
#include "types/hkpConstraintData.h"
#include "types/hkpConstraintAtom.h"
#include "types/hknpConstraint.h"
#include "types/hkBlockStreamAllocator.h"
#include "types/hkCommand.h"
#include "types/hknpWorldSignals.h"
#include "types/hknpBodyIdBaseDiscriminant.h"
#include "types/hknpMotionIdBaseDiscriminant.h"
#include "types/hknpMaterialIdBaseDiscriminant.h"
#include "types/hknpBodyQualityIdBaseDiscriminant.h"
#include "types/hknpSpaceSplitter.h"
#include "types/hknpCollisionCacheManager.h"
#include "types/hknpCollisionDispatcher.h"
#include "types/hknpCollisionQueryDispatcherBase.h"
#include "types/hknpContactConstraintSolver.h"
#include "types/hknpConstraintAtomSolver.h"
#include "types/hkPrimaryCommandDispatcher.h"
#include "types/hkSecondaryCommandDispatcher.h"
#include "types/hknpMaterialLibrary.h"
#include "types/hknpMotionPropertiesLibrary.h"
#include "types/hknpShapeTagCodec.h"
#include "types/hknpNullShapeTagCodec.h"
#include "types/hknpEventDispatcher.h"
#include "types/hknpInternalCommandProcessor.h"
#include "types/hknpPostCollideTask.h"
#include "types/hknpPostSolveTask.h"
#include "types/hknpSimulationContext.h"
#include "types/hknpActionManager.h"
#include "types/hknpIslandIdDiscriminant.h"
#include "types/hknpBodyIdPair.h"
#include "types/hknpSolverIdDiscriminant.h"

// @f4 0x1414b2b20  Havok/common/base/math/functions/sse/hkssemathfuncs.inl:1831
namespace ns_hkMath_quadAsin_hknpWorldBodyCommands {
// src: PC_PDB_2019 0x1414b2b20 (hkMath::quadAsin, a copy inlined into hknpWorldBodyCommands.cpp; named after its
// address like the other per-unit copies). Four-lane asin: |x| clamped to 1; near 0 it returns x itself, above 0.5
// it uses asin(x) = pi/2 - 2*asin(sqrt((1-x)/2)), otherwise the polynomial in x^2; the sign is put back at the end.

extern const __m128 hkMath_hkSse_signMask;   // sign mask (0x80000000)
extern const __m128 hkMath_hkSse_piOver2;   // pi / 2
extern const __m128 hkMath_hkSse_floatOne;   // 1.0f
extern const __m128 hkMath_hkSse_floatHalf;   // 0.5f
extern const __m128 linearLimit_hknpWorldBodyCommands;   // linearLimit
extern const __m128 coeff4_hknpWorldBodyCommands;   // coeff4
extern const __m128 coeff3_hknpWorldBodyCommands;   // coeff3
extern const __m128 coeff2_hknpWorldBodyCommands;   // coeff2
extern const __m128 coeff1_hknpWorldBodyCommands;   // coeff1
extern const __m128 coeff0_hknpWorldBodyCommands;   // coeff0

namespace hkMath
{
    __m128 LocalQuadAsin(__m128 xx);
}

__m128 hkMath::LocalQuadAsin(__m128 xx)
{
    __m128 x = _mm_andnot_ps(hkMath_hkSse_signMask, xx);
    const __m128 sign = _mm_and_ps(xx, hkMath_hkSse_signMask);
    x = _mm_min_ps(hkMath_hkSse_floatOne, x);

    const __m128 linearMask = _mm_cmplt_ps(x, linearLimit_hknpWorldBodyCommands);
    const __m128 z = _mm_mul_ps(_mm_sub_ps(hkMath_hkSse_floatOne, x), hkMath_hkSse_floatHalf);
    const __m128 bigMask = _mm_cmplt_ps(hkMath_hkSse_floatHalf, x);

    const __m128 s = _mm_or_ps(_mm_and_ps(_mm_sqrt_ps(z), bigMask), _mm_andnot_ps(bigMask, x));
    const __m128 z2 = _mm_or_ps(_mm_andnot_ps(bigMask, _mm_mul_ps(x, x)), _mm_and_ps(bigMask, z));

    __m128 poly = _mm_mul_ps(coeff4_hknpWorldBodyCommands, z2);
    poly = _mm_mul_ps(_mm_add_ps(poly, coeff3_hknpWorldBodyCommands), z2);
    poly = _mm_mul_ps(_mm_add_ps(poly, coeff2_hknpWorldBodyCommands), z2);
    poly = _mm_mul_ps(_mm_add_ps(poly, coeff1_hknpWorldBodyCommands), z2);
    poly = _mm_mul_ps(_mm_add_ps(poly, coeff0_hknpWorldBodyCommands), z2);
    const __m128 res = _mm_add_ps(_mm_mul_ps(poly, s), s);

    const __m128 big = _mm_sub_ps(hkMath_hkSse_piOver2, _mm_add_ps(res, res));
    const __m128 sel = _mm_or_ps(_mm_and_ps(big, bigMask), _mm_andnot_ps(bigMask, res));
    const __m128 result = _mm_or_ps(_mm_andnot_ps(linearMask, sel), _mm_and_ps(linearMask, x));
    return _mm_xor_ps(result, sign);
}
}   // namespace ns_hkMath_quadAsin_hknpWorldBodyCommands

// @f4 0x1414b2c20  Havok/common/base/math/functions/sse/hkssemathfuncs.inl:2138
namespace ns_hkMath_asin_hknpWorldBodyCommands {
extern const __m128 hkMath_hkSse_signMask;
extern const __m128 hkMath_hkSse_piOver2;
extern const __m128 hkMath_hkSse_floatOne;
extern const __m128 hkMath_hkSse_floatHalf;
extern const __m128 linearLimit_hknpWorldBodyCommands;
extern const __m128 coeff4_hknpWorldBodyCommands;
extern const __m128 coeff3_hknpWorldBodyCommands;
extern const __m128 coeff2_hknpWorldBodyCommands;
extern const __m128 coeff1_hknpWorldBodyCommands;
extern const __m128 coeff0_hknpWorldBodyCommands;

// hkMath::asin  // src: PC_PDB_2019 0x1414b2c20
float hkMath_asin_hknpWorldBodyCommands(float r)
{
    __m128 rr = _mm_load_ss(&r);
    __m128 a = _mm_andnot_ps(hkMath_hkSse_signMask, rr);
    a = _mm_min_ps(hkMath_hkSse_floatOne, a);
    __m128 sign = _mm_and_ps(hkMath_hkSse_signMask, rr);

    __m128 lessLimit = _mm_cmplt_ps(a, linearLimit_hknpWorldBodyCommands);

    __m128 zGT = _mm_mul_ps(hkMath_hkSse_floatHalf, _mm_sub_ps(hkMath_hkSse_floatOne, a));
    __m128 xGT = _mm_sqrt_ps(zGT);

    __m128 xLE = a;
    __m128 zLE = _mm_mul_ps(xLE, xLE);

    __m128 rangeMask = _mm_cmpgt_ps(a, hkMath_hkSse_floatHalf);

    __m128 x = _mm_or_ps(_mm_andnot_ps(rangeMask, xLE), _mm_and_ps(rangeMask, xGT));
    __m128 z = _mm_or_ps(_mm_andnot_ps(rangeMask, zLE), _mm_and_ps(rangeMask, zGT));

    __m128 zz = _mm_mul_ps(coeff4_hknpWorldBodyCommands, z);
    zz = _mm_add_ps(coeff3_hknpWorldBodyCommands, zz);
    zz = _mm_mul_ps(zz, z);
    zz = _mm_add_ps(coeff2_hknpWorldBodyCommands, zz);
    zz = _mm_mul_ps(zz, z);
    zz = _mm_add_ps(coeff1_hknpWorldBodyCommands, zz);
    zz = _mm_mul_ps(zz, z);
    zz = _mm_add_ps(coeff0_hknpWorldBodyCommands, zz);
    zz = _mm_mul_ps(zz, z);

    zz = _mm_mul_ps(zz, x);
    zz = _mm_add_ps(zz, x);

    __m128 zzGT = _mm_add_ps(zz, zz);
    zzGT = _mm_sub_ps(hkMath_hkSse_piOver2, zzGT);

    zz = _mm_or_ps(_mm_andnot_ps(rangeMask, zz), _mm_and_ps(rangeMask, zzGT));
    zz = _mm_or_ps(_mm_andnot_ps(lessLimit, zz), _mm_and_ps(lessLimit, a));
    return _mm_cvtss_f32(_mm_xor_ps(zz, sign));
}
}   // namespace ns_hkMath_asin_hknpWorldBodyCommands

// @f4 0x1414b2d30  Havok/physics/physics/dynamics/world/hknpWorldBodyCommands.cpp:77
namespace ns_hknpWorld_getBodyAabb {

struct hknpBodyIdBaseDiscriminant;



struct hknpBodyManager {
    uint64_t m_world; uint64_t unk08;
    hknpBody* m_bodies;
    const hknpBody& getBody(hknpBodyId id) const { return m_bodies[(int)id.value()]; }
};

class hkIntSpaceUtil {
public:
    hkVector4 m_bitOffsetLow;
    hkVector4 m_bitOffsetHigh;
    hkVector4 m_bitScale;
    hkVector4 m_bitScaleInv;
    hkAabb m_aabb;
    void restoreAabb(const hkAabb16& aabbIn, hkAabb& aabbOut) const {
        hkIntVector zero; zero.setZero();
        hkIntVector iv; iv.load<4>((const hkUint32*)&aabbIn);
        hkIntVector lo; lo.setCombineHead16To32(zero, iv);
        hkIntVector hi; hi.setCombineTail16To32(zero, iv);
        hkVector4 fmin; lo.convertS32ToF32(fmin);
        hkVector4 fmax; hi.convertS32ToF32(fmax);
        fmin.mul(m_bitScaleInv);
        fmax.mul(m_bitScaleInv);
        fmin.sub(m_bitOffsetLow);
        fmax.sub(m_bitOffsetLow);
        aabbOut.m_min = fmin;
        aabbOut.m_max = fmax;
    }
};

struct hknpReadAccessScope {
    hknpReadAccessScope(hknpThreadSafetyCheck& check) : m_check(check) { m_check.acquireReadAccess(); }
    ~hknpReadAccessScope() { m_check.releaseReadAccess(); }
    hknpThreadSafetyCheck& m_check;
};

class hknpWorld {
public:
    void* vtbl00;
    uint64_t unk08;
    hknpBodyManager m_bodyManager;
    uint64_t unk28; uint64_t unk30; uint64_t unk38; uint64_t unk40; uint64_t unk48; uint64_t unk50; uint64_t unk58; uint64_t unk60;
    uint64_t unk68; uint64_t unk70; uint64_t unk78; uint64_t unk80; uint64_t unk88; uint64_t unk90; uint64_t unk98; uint64_t unka0;
    uint64_t m_bodyManager_m_scheduledBodyChangeIndices_m_data; uint64_t unkb0; uint64_t unkb8; uint64_t unkc0; uint64_t unkc8; uint64_t unkd0; uint64_t unkd8; uint64_t unke0;
    uint64_t unke8; uint64_t unkf0; uint64_t unkf8; uint64_t unk100; uint64_t unk108; uint64_t unk110; uint64_t unk118; uint64_t unk120;
    uint64_t m_constraintManager_m_constraintBuffer; uint64_t unk130; uint64_t unk138; uint64_t unk140; uint64_t unk148; uint64_t unk150; uint64_t unk158; uint64_t unk160;
    uint64_t m_simulation; uint64_t unk170; uint64_t unk178;
    hkIntSpaceUtil m_intSpaceUtil;
    uint64_t unk1e0; uint64_t unk1e8; uint64_t unk1f0; uint64_t unk1f8; uint64_t unk200; uint64_t unk208; uint64_t unk210; uint64_t unk218;
    uint64_t m_lastFrameContactData_m_blockStreamPpu; uint64_t unk228; uint64_t unk230; uint64_t unk238; uint64_t unk240; uint64_t unk248; uint64_t unk250; uint64_t unk258;
    uint64_t unk260; uint64_t unk268; uint64_t unk270; uint64_t unk278; uint64_t unk280; uint64_t unk288; uint64_t unk290; uint64_t unk298;
    uint64_t unk2a0; uint64_t unk2a8; uint64_t unk2b0; uint64_t unk2b8; uint64_t unk2c0; uint64_t unk2c8; uint64_t unk2d0; uint64_t unk2d8;
    uint64_t unk2e0; uint64_t unk2e8; uint64_t unk2f0; uint64_t unk2f8; uint64_t unk300; uint64_t unk308; uint64_t unk310; uint64_t unk318;
    uint64_t m_constraintAtomSolver; uint64_t unk328; uint64_t unk330; uint64_t unk338; uint64_t unk340; uint64_t unk348; uint64_t unk350; uint64_t unk358;
    uint64_t unk360; uint64_t unk368; uint64_t unk370; uint64_t unk378; uint64_t unk380; uint64_t unk388; uint64_t unk390; uint64_t unk398;
    uint64_t unk3a0; uint64_t unk3a8; uint64_t unk3b0; uint64_t unk3b8; uint64_t unk3c0; uint64_t unk3c8; uint64_t unk3d0; uint64_t unk3d8;
    uint64_t unk3e0; uint64_t unk3e8; uint64_t unk3f0; uint64_t unk3f8; uint64_t unk400; uint64_t unk408; uint64_t unk410; uint64_t unk418;
    uint64_t unk420; uint64_t unk428; uint64_t unk430; uint64_t unk438; uint64_t unk440; uint64_t unk448; uint64_t unk450; uint64_t unk458;
    uint64_t unk460; uint64_t unk468; uint64_t unk470; uint64_t unk478; uint64_t unk480; uint64_t unk488; uint64_t unk490; uint64_t unk498;
    uint64_t m_deactivationManager; uint64_t unk4a8; uint64_t unk4b0; uint64_t unk4b8; uint64_t unk4c0; uint64_t unk4c8; uint64_t unk4d0; uint64_t unk4d8;
    uint64_t m_signals_m_bodyRemoved_m_slots_m_ptrAndInt; uint64_t unk4e8; uint64_t unk4f0; uint64_t unk4f8; uint64_t unk500; uint64_t unk508; uint64_t unk510; uint64_t unk518;
    uint64_t m_signals_m_bodyAttached_m_slots_m_ptrAndInt; uint64_t unk528; uint64_t unk530; uint64_t unk538; uint64_t unk540; uint64_t unk548; uint64_t unk550; uint64_t unk558;
    uint64_t m_signals_m_constraintEnabled_m_slots_m_ptrAndInt; uint64_t unk568; uint64_t unk570; uint64_t unk578; uint64_t unk580; uint64_t unk588; uint64_t unk590; uint64_t unk598;
    uint64_t m_traceDispatcher_m_pntr; uint64_t unk5a8; uint64_t unk5b0; uint64_t unk5b8; uint64_t unk5c0; uint64_t unk5c8; uint64_t unk5d0; uint64_t unk5d8;
    uint64_t m_dirtyMaterials_m_storage_m_words_m_data; uint64_t unk5e8; uint64_t unk5f0; uint64_t unk5f8; uint64_t unk600; uint64_t unk608; uint64_t unk610; uint64_t unk618;
    uint64_t m_shapeManager_m_freeMutableShapeInfos_m_data; uint64_t unk628; uint64_t unk630; uint64_t unk638; uint64_t unk640; uint64_t unk648; uint64_t unk650; uint64_t unk658;
    uint64_t m_postCollideTask; uint64_t unk668; uint64_t unk670; uint64_t unk678; uint64_t unk680; uint64_t unk688;
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;
    void getBodyAabb(hknpBodyId bodyId, hkAabb& aabbOut) const;
};

// src: PC_PDB_2019 0x1414b2d30
void hknpWorld::getBodyAabb(hknpBodyId bodyId, hkAabb& aabbOut) const {
    hknpReadAccessScope scope(m_threadSafetyCheck);
    const hknpBody& body = m_bodyManager.getBody(bodyId);
    m_intSpaceUtil.restoreAabb(body.m_aabb, aabbOut);
}
}   // namespace ns_hknpWorld_getBodyAabb

// @f4 0x1414b3820  Havok/physics/physics/dynamics/world/hknpWorldBodyCommands.cpp:870
namespace ns_hknpWorld_setBodyLinearVelocity {
// Havok physics world body commands (Dynamics/World).

class hknpWorld;


// src: PC_PDB_2019 0x1414b3820
enum hknpBodyFlag
{
	BODY_FLAG_KINEMATIC = 0x1,
	BODY_FLAG_ACTIVE = 0x2,
	BODY_FLAG_STATIC = 0x8
};

// src: PC_PDB_2019 0x1414b3820
struct hknpBody
{
	char m_unknown000[0x40];
	unsigned int m_flags;      // 0x40
	char m_unknown044[0x24];
	hknpBodyId m_motionId;     // 0x68
	char m_unknown06c[0x24];
};


// src: PC_PDB_2019 0x1414b3820
class hknpThreadSafetyCheck
{
	public:
		void acquireReadAccess();
		void releaseReadAccess();
		void acquireWriteAccess();
		void releaseWriteAccess();

		char m_unknown000[0x40];
};

// src: PC_PDB_2019 0x1414b3820
template <typename ARG1, typename ARG2>
class hkSignal2
{
	public:
		void fire(ARG1 arg1, ARG2 arg2);

		char m_unknown000[0x10];
};

// src: PC_PDB_2019 0x1414b3820
struct hknpWorldSignals
{
	char m_unknown000[0x88];
	hkSignal2<hknpWorld*, hknpBodyId> m_bodyChanged;   // 0x88
	char m_unknown098[0x50];
};

// src: PC_PDB_2019 0x1414b3820
struct hknpBodyManager
{
	char m_unknown000[0x10];
	hkArray<hknpBody, hkContainerHeapAllocator> m_bodies;   // 0x10
	char m_unknown020[0xa8];
};

// src: PC_PDB_2019 0x1414b3820
struct hknpMotionManager
{
	char m_unknown000[0x8];
	hkArray<hknpMotion, hkContainerHeapAllocator> m_motions;   // 0x8
	char m_unknown018[0x30];
};

// src: PC_PDB_2019 0x1414b7050
void hknpWorld_updateBodyAabbOfAcceleratedMotion(hknpWorld* world, hknpBodyId bodyId, const hknpMotion& motion);

// src: PC_PDB_2019 0x1414b3820
class hknpWorld
{
	public:
		void activateBody(hknpBodyId bodyId);

		// src: PC_PDB_2019 0x1414b3820
		void setBodyLinearVelocity(hknpBodyId bodyId, const hkVector4f& linearVelocity);

		char m_unknown000[0x10];
		hknpBodyManager m_bodyManager;             // 0x10
		hknpMotionManager m_motionManager;         // 0xd8
		char m_unknown120[0x390];
		hknpWorldSignals m_signals;                // 0x4b0
		char m_unknown598[0xf8];
		hknpThreadSafetyCheck m_threadSafetyCheck; // 0x690
};

// src: PC_PDB_2019 0x1414b3820
void hknpWorld::setBodyLinearVelocity(hknpBodyId bodyId, const hkVector4f& linearVelocity)
{
	hknpThreadSafetyCheck& threadSafetyCheck = m_threadSafetyCheck;

	threadSafetyCheck.acquireWriteAccess();
	threadSafetyCheck.acquireReadAccess();
	threadSafetyCheck.releaseReadAccess();
	threadSafetyCheck.acquireReadAccess();
	hknpBody& body = m_bodyManager.m_bodies[bodyId.m_value];
	threadSafetyCheck.releaseReadAccess();

	if ( (body.m_flags & BODY_FLAG_ACTIVE) != 0 )
	{
		hknpBodyId motionId = body.m_motionId;
		threadSafetyCheck.acquireWriteAccess();
		hknpMotion& motion = m_motionManager.m_motions[motionId.m_value];
		threadSafetyCheck.releaseWriteAccess();

		hkVector4f velocityChange;
		velocityChange.setSub(linearVelocity, motion.m_linearVelocity);
		velocityChange.setAbs(velocityChange);

		if ( !velocityChange.lessEqual(hkVector4f::getConstant<HK_QUADREAL_EPS>()).allAreSet(hkVector4ComparisonMask::MASK_XYZ) )
		{
			if ( 0 == (body.m_flags & (BODY_FLAG_KINEMATIC | BODY_FLAG_STATIC)) )
				activateBody(bodyId);

			motion.m_linearVelocity.setXYZ_0(linearVelocity);
			hknpWorld_updateBodyAabbOfAcceleratedMotion(this, bodyId, motion);
			m_signals.m_bodyChanged.fire(this, bodyId);
		}
	}

	threadSafetyCheck.releaseWriteAccess();
}
}   // namespace ns_hknpWorld_setBodyLinearVelocity

// @f4 0x1414b3940  Havok/physics/physics/dynamics/world/hknpWorldBodyCommands.cpp:908
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpWorld_setBodyAngularVelocity {
// src: rebuilt from the listing and PDB layouts (PDB facts via Geiger-1 hklayout)
// target: ?setBodyAngularVelocity@hknpWorld@@QEAAXUhknpBodyId@@AEBVhkVector4f@@@Z
// unit:   -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuPhysics/Physics/hknpPhysics.h -Gd -TP
// source: Havok/Physics/Physics/Dynamics/World/hknpWorldBodyCommands.cpp (submit form: comments, line map and layout checks left out; full header: hklayout.h)
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif
template<class T0> class hkBlockStream;
template<class T0> struct hkSignal1;
template<class T0, class T1, class T2> struct hkSignal3;
template<class T0> class hknpGrid;
template<class T0, class T1, int V2, class T3> struct hkFreeListArray;
template<class T0> struct hkFreeListArrayElement;
struct _LIST_ENTRY;
struct _RTL_CRITICAL_SECTION;
struct _RTL_CRITICAL_SECTION_DEBUG;
class hkBitField;
namespace hkBlockStreamBase {
	struct Block;
}
namespace hkBlockStreamBase {
	class LinkedRange;
}
namespace hkBlockStreamBase {
	class Range;
}
namespace hkBlockStreamBase {
	class Stream;
}
namespace hkBlockStreamBase {
	class Writer;
}
class hkBlockStreamCommandWriter;
class hkCommand;
class hkCriticalSection;
class hkIntSpaceUtil;
class hkLocalFrame;
class hkPrimaryCommandDispatcher;
class hkRefCountedProperties;
class hkSecondaryCommandDispatcher;
struct hkSignal0;
struct hkSlot;
class hkTask;
struct hkTaskGraph;
class hkThreadLocalBlockStreamAllocator;
class hkUnionFind;
class hknpAction;
class hknpActionManager;
struct hknpBodyCinfo;
struct hknpBodyIdBaseDiscriminant;
struct hknpBodyIdPair;
class hknpBodyManager;
struct hknpBodyQualityIdBaseDiscriminant;
class hknpBodyQualityLibrary;
class hknpBroadPhaseConfig;
class hknpCdPairStream;
struct hknpClosestPointsQuery;
class hknpCollisionCacheManager;
class hknpCollisionCacheRange;
class hknpCollisionCacheStream;
class hknpCollisionDetector;
class hknpCollisionDispatcher;
class hknpCollisionFilter;
struct hknpCollisionPair;
struct hknpCollisionQuery;
class hknpCollisionQueryCollector;
class hknpCollisionQueryDispatcherBase;
class hknpCommandGrid;
class hknpConstraint;
class hknpConstraintAtomSolver;
class hknpConstraintCinfo;
class hknpConstraintManager;
class hknpConstraintSolver;
class hknpContactConstraintSolver;
class hknpCsAbstractJacGrid;
class hknpCsAtomJacGrid;
class hknpCsAtomJacRange;
class hknpCsContactJacGrid;
struct hknpCsContactJacInjector;
class hknpCsContactJacRange;
class hknpCsContactJacWriter;
class hknpCsJacAndTempsRange;
class hknpCsJacRange;
class hknpDeactivatedIsland;
class hknpDeactivationManager;
class hknpDeactivationStepInfo;
struct hknpDeactivationThreadData;
struct hknpEvent;
class hknpEventDispatcher;
struct hknpEventHandlerInput;
struct hknpEventSignal;
struct hknpEventType;
struct hknpIdxRange;
struct hknpImmediateConstraintIdDiscriminant;
class hknpInternalCommandProcessor;
struct hknpIslandIdDiscriminant;
struct hknpMaterialIdBaseDiscriminant;
class hknpMaterialLibrary;
struct hknpMotionCinfo;
struct hknpMotionIdBaseDiscriminant;
class hknpMotionManager;
struct hknpMotionPropertiesIdBaseDiscriminant;
class hknpMotionPropertiesLibrary;
class hknpNullShapeTagCodec;
class hknpPostCollideTask;
class hknpPostSolveTask;
struct hknpShapeCastQuery;
struct hknpShapeKeyMask;
class hknpShapeManager;
class hknpShapeSignals;
class hknpShapeTagCodec;
class hknpSimulationContext;
class hknpSolverData;
struct hknpSolverIdDiscriminant;
class hknpSolverStepInfo;
class hknpSolverSumVelocity;
class hknpSolverVelocity;
class hknpSpaceSplitter;
struct hknpSpaceSplitterData;
class hknpSurfaceVelocity;
class hknpThreadSafetyCheck;
class hknpWorld;
struct hknpWorldCinfo;
struct hknpWorldSignals;
struct hkpConstraintAtom;
class hkpConstraintData;
struct hkpConstraintRuntime;
template<> struct hkBitFieldStorage<hkArray<unsigned int,hkContainerHeapAllocator> >
{
	hkArray<unsigned int,hkContainerHeapAllocator> m_words;
	int m_numBits;
};
template<> class hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int,hkContainerHeapAllocator> > >
{
public:
	hkBitFieldStorage<hkArray<unsigned int,hkContainerHeapAllocator> > m_storage;
};
class hkBitField : public hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int,hkContainerHeapAllocator> > >
{
public:
};
namespace hkBlockStreamBase {
	class Stream
	{
	public:
		hkBlockStreamAllocator* m_allocator;
		int m_numTotalElements;
		hkBlockStreamBase::Stream* m_blockStreamPpu;
		hkBool m_partiallyFreed;
		hkBool m_zeroNewBlocks;
		hkBool m_isLocked;
		hkBool m_spuWronglySentConsumedBlockStreamBack;
		hkInplaceArrayAligned16<hkBlockStreamBase::Block *,24,hkContainerHeapAllocator> m_blocks;
	};
}
template<> class hkBlockStream<char> : public hkBlockStreamBase::Stream
{
public:
};
class hkIntSpaceUtil
{
public:
	hkVector4f m_bitOffsetLow;
	hkVector4f m_bitOffsetHigh;
	hkVector4f m_bitScale;
	hkVector4f m_bitScaleInv;
	hkAabb m_aabb;
};
class hknpBodyManager
{
public:
	struct PropertyBuffer;
	struct ScheduledBodyChange;
	enum ScheduledBodyFlagsEnum {};
	hknpWorld* m_world;
	hknpMotionManager* m_motionManager;
	hkArray<hknpBody,hkContainerHeapAllocator> m_bodies;
	hkBool m_bodyBufferIsUserOwned;
	hknpBodyId m_firstFreeBodyId;
	hkArray<hkAabb16,hkContainerHeapAllocator> m_previousAabbs;
	hkArray<hkStringPtr,hkContainerHeapAllocator> m_bodyNames;
	hkMap<unsigned short,hknpBodyManager::PropertyBuffer *,hkMapOperations<unsigned short>,hkContainerHeapAllocator> m_propertyMap;
	unsigned int m_numAllocatedBodies;
	unsigned int m_numMarkedBodies;
	unsigned int m_peakBodyIndex;
	hkArray<hknpBodyId,hkContainerHeapAllocator> m_activeBodyIds;
	hkArray<unsigned char,hkContainerHeapAllocator> m_bodyIdToCellIndexMap;
	hkArray<hknpBodyManager::ScheduledBodyChange,hkContainerHeapAllocator> m_scheduledBodyChanges;
	hkArray<unsigned int,hkContainerHeapAllocator> m_scheduledBodyChangeIndices;
	hkArray<hknpBodyId,hkContainerHeapAllocator> m_bodiesToAddAsActive;
	hkArray<hknpBodyId,hkContainerHeapAllocator> m_bodiesToAddAsInactive;
};
class hknpConstraintManager
{
public:
	hknpWorld* m_world;
	hknpConstraint* m_constraintBuffer;
	unsigned int m_capacity;
	hkBool m_constraintBufferIsUserOwned;
	hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> m_firstDestroyedConstraintId;
	hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> m_firstFreeConstraintId;
	unsigned int m_numAllocatedConstraints;
	unsigned int m_numDestroyedConstraints;
	hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> m_peakConstraintId;
};
class hknpMotionManager
{
public:
	struct CellData;
	hknpBodyManager* m_bodyManager;
	hkArray<hknpMotion,hkContainerHeapAllocator> m_motions;
	hkBool m_motionBufferIsUserOwned;
	hknpMotionId m_firstFreeMotionId;
	hknpMotionId m_firstMarkedMotionId;
	unsigned int m_numAllocatedMotions;
	unsigned int m_numMarkedMotions;
	unsigned int m_peakMotionIndex;
	hkArray<hknpMotionManager::CellData,hkContainerHeapAllocator> m_activeMotionGrid;
	hkBool m_isLocked;
};
class hknpShapeManager
{
public:
	struct MutableShapeInfo;
	hkArray<hknpShapeManager::MutableShapeInfo *,hkContainerHeapAllocator> m_mutableShapeInfos;
	hkArray<hknpShapeManager::MutableShapeInfo *,hkContainerHeapAllocator> m_freeMutableShapeInfos;
	hkBool m_isAnyShapeMutated;
};
struct _RTL_CRITICAL_SECTION
{
	_RTL_CRITICAL_SECTION_DEBUG* DebugInfo;
	long LockCount;
	long RecursionCount;
	void* OwningThread;
	void* LockSemaphore;
	unsigned __int64 SpinCount;
};
class hkCriticalSection
{
public:
	_RTL_CRITICAL_SECTION m_section;
};
class hknpThreadSafetyCheck
{
public:
	struct State;
	struct State
	{
		unsigned int m_numReaders : 5;
		unsigned int m_numWriters : 3;
		unsigned int m_writerThreadId : 24;
	};
	void acquireWriteAccess();
	void acquireReadAccess();
	void releaseReadAccess();
	void releaseWriteAccess();
	hknpThreadSafetyCheck::State m_state;
	hkCriticalSection m_criticalSection;
	hkBool m_enabled;
};
struct hknpWorldCinfo
{
	enum LeavingBroadPhaseBehavior {};
	enum SimulationType {};
	int m_bodyBufferCapacity;
	hknpBody* m_userBodyBuffer;
	int m_motionBufferCapacity;
	hknpMotion* m_userMotionBuffer;
	int m_constraintBufferCapacity;
	hknpConstraint* m_userConstraintBuffer;
	hkBlockStreamAllocator* m_persistentStreamAllocator;
	hkRefPtr<hknpMaterialLibrary> m_materialLibrary;
	hkRefPtr<hknpMotionPropertiesLibrary> m_motionPropertiesLibrary;
	hkRefPtr<hknpBodyQualityLibrary> m_qualityLibrary;
	hkEnum<hknpWorldCinfo::SimulationType,unsigned char> m_simulationType;
	int m_numSplitterCells;
	hkVector4f m_gravity;
	hkBool m_enableContactCaching;
	hkBool m_mergeEventsBeforeDispatch;
	hkEnum<hknpWorldCinfo::LeavingBroadPhaseBehavior,unsigned char> m_leavingBroadPhaseBehavior;
	hkAabb m_broadPhaseAabb;
	hkRefPtr<hknpBroadPhaseConfig> m_broadPhaseConfig;
	hkRefPtr<hknpCollisionFilter> m_collisionFilter;
	hkRefPtr<hknpShapeTagCodec> m_shapeTagCodec;
	float m_collisionTolerance;
	float m_relativeCollisionAccuracy;
	hkBool m_enableWeldingForDefaultObjects;
	hkBool m_enableWeldingForCriticalObjects;
	float m_solverTau;
	float m_solverDamp;
	int m_solverIterations;
	int m_solverMicrosteps;
	float m_defaultSolverTimestep;
	float m_maxApproachSpeedForHighQualitySolver;
	hkBool m_enableDeactivation;
	hkBool m_deleteCachesOnDeactivation;
	int m_largeIslandSize;
	hkBool m_enableSolverDynamicScheduling;
	hknpContactSolverType::Enum m_contactSolverType;
	float m_unitScale;
	hkBool m_applyUnitScaleToStaticConstants;
};
template<> class hkPtrAndInt<hkSlot,unsigned int,3>
{
public:
	unsigned __int64 m_ptrAndInt;
};
struct hkSlot
{
	virtual ~hkSlot();
	hkPtrAndInt<hkSlot,unsigned int,3> m_next;
	void* m_object;
};
template<> struct hkSignal1<hknpWorld *> : public hkSignal
{
};
template<> struct hkSignal2<hknpWorld *,hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> > : public hkSignal
{
};
template<> struct hkSignal2<hknpWorld *,hkVector4f const &> : public hkSignal
{
};
template<> struct hkSignal2<hknpWorld *,hknpBodyId> : public hkSignal
{
};
template<> struct hkSignal2<hknpWorld *,hknpBodyManager *> : public hkSignal
{
};
template<> struct hkSignal2<hknpWorld *,hknpConstraint *> : public hkSignal
{
};
template<> struct hkSignal2<hknpWorld *,hknpConstraintManager *> : public hkSignal
{
};
template<> struct hkSignal2<hknpWorld *,hknpMotionId> : public hkSignal
{
};
template<> struct hkSignal2<hknpWorld *,hknpMotionManager *> : public hkSignal
{
};
template<> struct hkSignal2<hknpWorld *,hknpSolverData *> : public hkSignal
{
};
template<> struct hkSignal2<hknpWorld *,hknpStepInput const &> : public hkSignal
{
};
template<> struct hkSignal3<hknpWorld *,hknpBodyCinfo const *,hknpBodyId> : public hkSignal
{
};
template<> struct hkSignal3<hknpWorld *,hknpBodyId,bool> : public hkSignal
{
};
template<> struct hkSignal3<hknpWorld *,hknpBodyId,hkRefPtr<hknpShape const > &> : public hkSignal
{
};
template<> struct hkSignal3<hknpWorld *,hknpBodyId,hknpBodyId> : public hkSignal
{
};
template<> struct hkSignal3<hknpWorld *,hknpBodyId,hknpMotionId> : public hkSignal
{
};
template<> struct hkSignal3<hknpWorld *,hknpConstraintCinfo const *,hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> > : public hkSignal
{
};
template<> struct hkSignal3<hknpWorld *,hknpMotionCinfo const *,hknpMotionId> : public hkSignal
{
};
struct hknpWorldSignals
{
	struct BodyAddedSignal;
	struct BodyAttachToCompoundSignal;
	struct BodyBufferChangedSignal;
	struct BodyBufferFullSignal;
	struct BodyChangedSignal;
	struct BodyCreatedSignal;
	struct BodyDestroyedSignal;
	struct BodyDetachToCompoundSignal;
	struct BodyRemovedSignal;
	struct BodyShapeSetSignal;
	struct BodySwitchStaticDynamicSignal;
	struct ConstraintBufferChangedSignal;
	struct ConstraintBufferFullSignal;
	struct ConstraintCreatedSignal;
	struct ConstraintDestroyedSignal;
	struct ConstraintDisabledSignal;
	struct ConstraintEnabledSignal;
	struct ImmediateConstraintAddedSignal;
	struct MotionBufferChangedSignal;
	struct MotionBufferFullSignal;
	struct MotionCreatedSignal;
	struct MotionDestroyedSignal;
	struct PostCollideSignal;
	struct PostSolveSignal;
	struct PreCollideSignal;
	struct PreSolveSignal;
	struct StaticBodyMovedSignal;
	struct WorldDestroyedSignal;
	struct WorldShiftedSignal;
	struct WorldDestroyedSignal : public hkSignal1<hknpWorld *>
	{
	};
	struct WorldShiftedSignal : public hkSignal2<hknpWorld *,hkVector4f const &>
	{
	};
	struct BodyBufferFullSignal : public hkSignal2<hknpWorld *,hknpBodyManager *>
	{
	};
	struct BodyBufferChangedSignal : public hkSignal2<hknpWorld *,hknpBodyManager *>
	{
	};
	struct BodyCreatedSignal : public hkSignal3<hknpWorld *,hknpBodyCinfo const *,hknpBodyId>
	{
	};
	struct BodyAddedSignal : public hkSignal2<hknpWorld *,hknpBodyId>
	{
	};
	struct BodyRemovedSignal : public hkSignal2<hknpWorld *,hknpBodyId>
	{
	};
	struct BodyDestroyedSignal : public hkSignal2<hknpWorld *,hknpBodyId>
	{
	};
	struct MotionBufferFullSignal : public hkSignal2<hknpWorld *,hknpMotionManager *>
	{
	};
	struct MotionBufferChangedSignal : public hkSignal2<hknpWorld *,hknpMotionManager *>
	{
	};
	struct MotionCreatedSignal : public hkSignal3<hknpWorld *,hknpMotionCinfo const *,hknpMotionId>
	{
	};
	struct MotionDestroyedSignal : public hkSignal2<hknpWorld *,hknpMotionId>
	{
	};
	struct StaticBodyMovedSignal : public hkSignal2<hknpWorld *,hknpBodyId>
	{
	};
	struct BodySwitchStaticDynamicSignal : public hkSignal3<hknpWorld *,hknpBodyId,bool>
	{
	};
	struct BodyAttachToCompoundSignal : public hkSignal3<hknpWorld *,hknpBodyId,hknpBodyId>
	{
	};
	struct BodyDetachToCompoundSignal : public hkSignal3<hknpWorld *,hknpBodyId,hknpMotionId>
	{
	};
	struct BodyShapeSetSignal : public hkSignal3<hknpWorld *,hknpBodyId,hkRefPtr<hknpShape const > &>
	{
	};
	struct BodyChangedSignal : public hkSignal2<hknpWorld *,hknpBodyId>
	{
	};
	struct ConstraintBufferFullSignal : public hkSignal2<hknpWorld *,hknpConstraintManager *>
	{
	};
	struct ConstraintBufferChangedSignal : public hkSignal2<hknpWorld *,hknpConstraintManager *>
	{
	};
	struct ConstraintCreatedSignal : public hkSignal3<hknpWorld *,hknpConstraintCinfo const *,hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> >
	{
	};
	struct ConstraintDestroyedSignal : public hkSignal2<hknpWorld *,hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> >
	{
	};
	struct ConstraintEnabledSignal : public hkSignal2<hknpWorld *,hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> >
	{
	};
	struct ConstraintDisabledSignal : public hkSignal2<hknpWorld *,hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> >
	{
	};
	struct ImmediateConstraintAddedSignal : public hkSignal2<hknpWorld *,hknpConstraint *>
	{
	};
	struct PreCollideSignal : public hkSignal2<hknpWorld *,hknpStepInput const &>
	{
	};
	struct PostCollideSignal : public hkSignal2<hknpWorld *,hknpSolverData *>
	{
	};
	struct PreSolveSignal : public hkSignal2<hknpWorld *,hknpSolverData *>
	{
	};
	struct PostSolveSignal : public hkSignal1<hknpWorld *>
	{
	};
	hknpWorldSignals::WorldDestroyedSignal m_worldDestroyed;
	hknpWorldSignals::WorldShiftedSignal m_worldShifted;
	hknpWorldSignals::BodyBufferFullSignal m_bodyBufferFull;
	hknpWorldSignals::BodyBufferChangedSignal m_bodyBufferChanged;
	hknpWorldSignals::BodyCreatedSignal m_bodyCreated;
	hknpWorldSignals::BodyAddedSignal m_bodyAdded;
	hknpWorldSignals::BodyRemovedSignal m_bodyRemoved;
	hknpWorldSignals::BodyDestroyedSignal m_bodyDestroyed;
	hknpWorldSignals::MotionBufferFullSignal m_motionBufferFull;
	hknpWorldSignals::MotionBufferChangedSignal m_motionBufferChanged;
	hknpWorldSignals::MotionCreatedSignal m_motionCreated;
	hknpWorldSignals::MotionDestroyedSignal m_motionDestroyed;
	hknpWorldSignals::StaticBodyMovedSignal m_staticBodyMoved;
	hknpWorldSignals::BodySwitchStaticDynamicSignal m_bodySwitchStaticDynamic;
	hknpWorldSignals::BodyAttachToCompoundSignal m_bodyAttached;
	hknpWorldSignals::BodyDetachToCompoundSignal m_bodyDetached;
	hknpWorldSignals::BodyShapeSetSignal m_bodyShapeChanged;
	hknpWorldSignals::BodyChangedSignal m_bodyChanged;
	hknpWorldSignals::ConstraintBufferFullSignal m_constraintBufferFull;
	hknpWorldSignals::ConstraintBufferChangedSignal m_constraintBufferChanged;
	hknpWorldSignals::ConstraintCreatedSignal m_constraintCreated;
	hknpWorldSignals::ConstraintDestroyedSignal m_constraintDestroyed;
	hknpWorldSignals::ConstraintEnabledSignal m_constraintEnabled;
	hknpWorldSignals::ConstraintDisabledSignal m_constraintDisabled;
	hknpWorldSignals::ImmediateConstraintAddedSignal m_immediateConstraintAdded;
	hknpWorldSignals::PreCollideSignal m_preCollide;
	hknpWorldSignals::PostCollideSignal m_postCollide;
	hknpWorldSignals::PreSolveSignal m_preSolve;
	hknpWorldSignals::PostSolveSignal m_postSolve;
};
class hknpWorld : public hkReferencedObject
{
public:
	enum SimulationStage {};
	void setBodyAngularVelocity(hknpBodyId bodyId, hkVector4f const & angularVelocity);
	void activateBody(hknpBodyId bodyId);
	hknpBodyManager m_bodyManager;
	hknpMotionManager m_motionManager;
	hknpConstraintManager m_constraintManager;
	hknpModifierManager* m_modifierManager;
	hkRefPtr<hkBlockStreamAllocator> m_persistentStreamAllocator;
	hkBlockStreamAllocator* m_stepLocalStreamAllocator;
	hknpSimulation* m_simulation;
	hknpSpaceSplitter* m_spaceSplitter;
	hknpBroadPhase* m_broadPhase;
	hkIntSpaceUtil m_intSpaceUtil;
	hkSimdFloat32 m_collisionTolerance;
	hknpCollisionCacheManager* m_collisionCacheManager;
	hknpCollisionDispatcher* m_collisionDispatcher;
	hknpCollisionQueryDispatcherBase* m_collisionQueryDispatcher;
	hkBool m_contactCachingEnabled;
	hkBlockStream<char> m_lastFrameContactData;
	hknpContactSolverType::Enum m_contactSolverType;
	hknpContactConstraintSolver* m_contactSolver;
	hknpConstraintAtomSolver* m_constraintAtomSolver;
	hknpSolverInfo m_solverInfo;
	hkBool m_enableSolverDynamicScheduling;
	hkArray<hknpSolverVelocity,hkContainerHeapAllocator> m_solverVelocities;
	hkArray<hknpSolverSumVelocity,hkContainerHeapAllocator> m_solverSumVelocities;
	hkBool m_deactivationEnabled;
	hknpDeactivationManager* m_deactivationManager;
	hkBool m_deleteCachesOnDeactivation;
	hknpWorldSignals m_signals;
	hkPrimaryCommandDispatcher* m_commandDispatcher;
	hkRefPtr<hkSecondaryCommandDispatcher> m_traceDispatcher;
	unsigned __int64 m_userData;
	hkVector4f m_gravity;
	hkRefPtr<hkReferencedObject> m_defaultModifierSet;
	hkRefPtr<hknpMaterialLibrary> m_materialLibrary;
	hkRefPtr<hknpMotionPropertiesLibrary> m_motionPropertiesLibrary;
	hkRefPtr<hknpBodyQualityLibrary> m_qualityLibrary;
	hkBitField m_dirtyMaterials;
	hkBitField m_dirtyQualities;
	hknpShapeManager m_shapeManager;
	hkRefPtr<hknpShapeTagCodec> m_shapeTagCodec;
	hknpNullShapeTagCodec* m_nullShapeTagCodec;
	hkRefPtr<hknpEventDispatcher> m_eventDispatcher;
	hkRefPtr<hknpInternalCommandProcessor> m_internalPhysicsCommandDispatcher;
	hkBool m_consistencyChecksEnabled;
	hknpPostCollideTask* m_postCollideTask;
	hknpPostSolveTask* m_postSolveTask;
	hkEnum<hknpWorld::SimulationStage,unsigned int> m_simulationStage;
	hknpSimulationContext* m_simulationContext;
	hknpActionManager* m_actionManager;
	hkEnum<hknpWorldCinfo::SimulationType,unsigned char> m_simulationType;
	hkBool m_mergeEventsBeforeDispatch;
	hkEnum<hknpWorldCinfo::LeavingBroadPhaseBehavior,unsigned char> m_leavingBroadPhaseBehavior;
	hknpThreadSafetyCheck m_threadSafetyCheck;
};
struct hknpMotionIdBaseDiscriminant
{
};
struct hknpBodyIdBaseDiscriminant
{
};
struct hknpMaterialIdBaseDiscriminant
{
};
struct hknpBodyQualityIdBaseDiscriminant
{
};
struct hknpMotionPropertiesIdBaseDiscriminant
{
};
class hkpConstraintData : public hkReferencedObject
{
public:
	enum ConstraintType {};
	unsigned __int64 m_userData;
};
class hknpConstraint
{
public:
	enum FlagsEnum {};
	hknpBodyId m_bodyIdA;
	hknpBodyId m_bodyIdB;
	hkRefPtr<hkpConstraintData> m_data;
	hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> m_id;
	hkHandle<unsigned short,65535,hknpImmediateConstraintIdDiscriminant> m_immediateId;
	hkFlags<hknpConstraint::FlagsEnum,unsigned char> m_flags;
	hkEnum<hkpConstraintData::ConstraintType,unsigned char> m_type;
	const hkpConstraintAtom* m_atoms;
	unsigned short m_sizeOfAtoms;
	unsigned short m_sizeOfSchemas;
	unsigned char m_numSolverResults;
	unsigned char m_numSolverElemTemps;
	unsigned short m_runtimeSize;
	hkpConstraintRuntime* m_runtime;
	unsigned __int64 m_userData;
};
namespace hkBlockStreamBase {
	class Range
	{
	public:
		hkBlockStreamBase::Block* m_startBlock;
		unsigned short m_startByteLocation;
		unsigned short m_startBlockNumElements;
		int m_numElements;
	};
}
struct hknpBodyCinfo
{
	const hknpShape* m_shape;
	hknpBodyId m_reservedBodyId;
	hknpMotionId m_motionId;
	hknpBodyQualityId m_qualityId;
	hknpMaterialId m_materialId;
	unsigned int m_collisionFilterInfo;
	hknpCollisionFlags m_flags;
	float m_collisionLookAheadDistance;
	hkStringPtr m_name;
	unsigned __int64 m_userData;
	hkVector4f m_position;
	hkQuaternionf m_orientation;
	hkFlags<hknpBody::SpuFlagsEnum,unsigned char> m_spuFlags;
	hkRefPtr<hkLocalFrame> m_localFrame;
};
struct hknpMotionCinfo
{
	hknpMotionPropertiesId m_motionPropertiesId;
	hkBool m_enableDeactivation;
	float m_inverseMass;
	float m_massFactor;
	float m_maxLinearAccelerationDistancePerStep;
	float m_maxRotationToPreventTunneling;
	hkVector4f m_inverseInertiaLocal;
	hkVector4f m_centerOfMassWorld;
	hkQuaternionf m_orientation;
	hkVector4f m_linearVelocity;
	hkVector4f m_angularVelocity;
};
class hknpConstraintCinfo
{
public:
	hkRefPtr<hkpConstraintData> m_constraintData;
	hknpBodyId m_bodyA;
	hknpBodyId m_bodyB;
	hkFlags<hknpConstraint::FlagsEnum,unsigned char> m_flags;
};
namespace hkBlockStreamBase {
	class Writer
	{
	public:
		hkBlockStreamBase::Stream* m_blockStream;
		hkBlockStreamBase::Block* m_currentBlock;
		int m_currentByteLocation;
		int m_currentBlockNumElems;
		hkThreadLocalBlockStreamAllocator* m_tlAllocator;
		hkBool m_finalized;
		int m_accessSize;
	};
}
template<> class hkBlockStream<unsigned char> : public hkBlockStreamBase::Stream
{
public:
	class Writer;
	class Writer : public hkBlockStreamBase::Writer
	{
	public:
	};
};
namespace hkBlockStreamBase {
	class LinkedRange : public hkBlockStreamBase::Range
	{
	public:
		hkBlockStreamBase::LinkedRange* m_next;
		unsigned char pad_0018[0x8];
	};
}
class hknpCsJacRange : public hkBlockStreamBase::LinkedRange
{
public:
	unsigned char m_solverId;
	unsigned char pad_0021[0xf];
};
class hknpCsJacAndTempsRange : public hknpCsJacRange
{
public:
	hkBlockStreamBase::Range m_tempsRange;
};
class hknpCsAtomJacRange : public hknpCsJacAndTempsRange
{
public:
};
template<> class hknpGrid<hknpCsAtomJacRange>
{
public:
	hkArray<hknpCsAtomJacRange,hkContainerHeapAllocator> m_entries;
};
class hknpCsAtomJacGrid : public hknpGrid<hknpCsAtomJacRange>
{
public:
};
class hknpCsContactJacWriter : public hkBlockStream<unsigned char>::Writer
{
public:
	struct SolveStateInfo;
	struct SolveStateInfo
	{
		int totalBytes;
		int maxNumPoints;
	};
	hknpCsContactJacWriter::SolveStateInfo m_solveStateInfo;
};
class hknpCsContactJacRange : public hknpCsJacAndTempsRange
{
public:
	hknpCsContactJacWriter::SolveStateInfo m_solveStateInfo;
	unsigned char pad_0048[0x8];
};
template<> class hknpGrid<hknpCsContactJacRange>
{
public:
	hkArray<hknpCsContactJacRange,hkContainerHeapAllocator> m_entries;
};
class hknpCsContactJacGrid : public hknpGrid<hknpCsContactJacRange>
{
public:
};
class hknpSolverData : public hkBaseObject
{
public:
	struct ThreadData;
	unsigned char pad_0008[0x8];
	hknpCsContactJacGrid m_jacMovingGrid;
	hknpCsContactJacGrid m_jacFixedGrid;
	hknpCsAtomJacGrid m_jacConstraintsGrid;
	hkBlockStream<unsigned char> m_contactSolverTempsStream;
	hkArray<hknpSolverData::ThreadData,hkContainerHeapAllocator> m_threadData;
	hknpSimulationContext* m_simulationContext;
	unsigned char pad_0158[0x8];
};
void hknpWorld_updateBodyAabbOfAcceleratedMotion(hknpWorld * world, hknpBodyId bodyId, hknpMotion const & motion);
extern void hkSignal2_hknpWorld_hknpBodyId_fire(hkSignal* signal, hknpWorld* world, hknpBodyId bodyId) throw();
extern void hknpWorld_updateBodyAabbOfAcceleratedMotion_hknpWorld_hknpBodyId(hknpWorld* world, hknpBodyId bodyId, const hknpMotion& motion) throw();

void hknpWorld::setBodyAngularVelocity(hknpBodyId bodyId, hkVector4f const & angularVelocity) throw()
{
    m_threadSafetyCheck.acquireWriteAccess();
    m_threadSafetyCheck.acquireReadAccess();
    m_threadSafetyCheck.releaseReadAccess();
    m_threadSafetyCheck.acquireReadAccess();
    hknpBody* body = &m_bodyManager.m_bodies[bodyId.value()];
    m_threadSafetyCheck.releaseReadAccess();
    if (body->m_flags.get() & 2)
    {
        int motionIdx = body->m_motionId.value();
        m_threadSafetyCheck.acquireWriteAccess();
        hknpMotion* motion = &m_motionManager.m_motions[motionIdx];
        m_threadSafetyCheck.releaseWriteAccess();
        hkVector4f current;
        current._setRotatedDir(motion->m_orientation, motion->m_angularVelocity);
        if (!angularVelocity.allEqual<3>(current, hkSimdFloat32::getConstant<HK_QUADREAL_EPS>()))
        {
            if (0 == (body->m_flags.get() & 9))
            {
                activateBody(bodyId);
            }
            motion->m_angularVelocity._setRotatedInverseDir(motion->m_orientation, angularVelocity);
            hknpWorld_updateBodyAabbOfAcceleratedMotion_hknpWorld_hknpBodyId(this, bodyId, *motion);
            hkSignal2_hknpWorld_hknpBodyId_fire(&m_signals.m_bodyChanged, this, bodyId);
        }
    }
    m_threadSafetyCheck.releaseWriteAccess();
}
}   // namespace ns_hknpWorld_setBodyAngularVelocity
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1414b3d70  Havok/physics/physics/dynamics/world/hknpWorldBodyCommands.cpp:1174
namespace ns_hknpWorld_setBodyVelocityAt {
struct hknpBodyId
{
    int value;
};


struct hknpBody
{
    uint8_t pad0[0x40];
    int flags;
    uint8_t pad44[0x24];
    int motionId;
};


struct hknpWorld
{
    unsigned char pad0[0x20];
    hknpBody* bodies;
    unsigned char pad28[0xb8];
    hknpMotion* motions;
    unsigned char pade8[0x450];
    unsigned char signal;
    unsigned char pad539[0x157];
    hknpThreadSafetyCheck threadSafetyCheck;
    void setBodyVelocityAt(hknpBodyId bodyId, const void* velocity, const void* position);
};

extern "C" void hknpThreadSafetyCheck_acquireReadAccess(hknpThreadSafetyCheck* check);
extern "C" void hknpThreadSafetyCheck_releaseReadAccess(hknpThreadSafetyCheck* check);
extern "C" void hknpThreadSafetyCheck_acquireWriteAccess(hknpThreadSafetyCheck* check);
extern "C" void hknpThreadSafetyCheck_releaseWriteAccess(hknpThreadSafetyCheck* check);
extern "C" void hknpWorld_activateBody(hknpWorld* world, hknpBodyId bodyId);
extern "C" void hknpWorld_updateBodyAabbOfAcceleratedMotion_hknpWorld_hknpBodyId(hknpWorld* world, hknpBodyId bodyId, const hknpMotion& motion);
extern "C" void hkSignal2_hknpWorld_hknpBodyId_fire(void* signal, hknpWorld* world, hknpBodyId bodyId);
extern "C" void hknpMotion_setPointVelocity(hknpMotion* motion, const void* velocity, const void* position);

void hknpWorld::setBodyVelocityAt(hknpBodyId bodyId, const void* velocity, const void* position)
{
    hknpThreadSafetyCheck* check = &threadSafetyCheck;
    hknpThreadSafetyCheck_acquireWriteAccess(check);
    hknpThreadSafetyCheck_acquireReadAccess(check);
    hknpThreadSafetyCheck_releaseReadAccess(check);
    hknpThreadSafetyCheck_acquireReadAccess(check);
    __int64 index = bodyId.value;
    hknpBody* body = (hknpBody*)((__int64)bodies + ((index + index * 8) << 4));
    hknpThreadSafetyCheck_releaseReadAccess(check);
    int flags = (&body->flags)[0];
    if ((flags & 2) != 0)
    {
        uint32_t activateFlags = flags & 9;
        if (0 == activateFlags)
        {
            hknpWorld_activateBody(this, bodyId);
        }
        __int64 motionIndex = body->motionId;
        hknpThreadSafetyCheck_acquireWriteAccess(check);
        hknpMotion* motion = (hknpMotion*)((__int64)motions + (motionIndex << 7));
        hknpThreadSafetyCheck_releaseWriteAccess(check);
        hknpMotion_setPointVelocity(motion, velocity, position);
        hknpWorld_updateBodyAabbOfAcceleratedMotion_hknpWorld_hknpBodyId(this, bodyId, *motion);
        hkSignal2_hknpWorld_hknpBodyId_fire(&signal, this, bodyId);
    }
    hknpThreadSafetyCheck_releaseWriteAccess(check);
}
}   // namespace ns_hknpWorld_setBodyVelocityAt

// @f4 0x1414b3e60  Havok/physics/physics/dynamics/world/hknpWorldBodyCommands.cpp:1096
namespace ns_hknpWorld_applyBodyLinearImpulse {
struct Tag {};
struct hknpWorld;
struct Object2;
struct Object3;

struct hknpBodyId
{
    int value;
};

struct hknpWorld
{
    uint8_t pad0[0x20];
    hknpBody* m_bodyManager_m_bodies_m_data;
    uint8_t pad28[0xb8];
    hknpMotion* m_motionManager_m_motions_m_data;
    uint8_t pade8[0x450];
    uint8_t m538;
    uint8_t pad539[0x157];
    unsigned char m690;
    void applyBodyLinearImpulse(hknpBodyId bodyId, const void* apArg3, Tag);
};

struct Object2
{
    uint8_t pad0[0x40];
    int32_t m40;
    uint8_t pad44[0x24];
    int m68;
};

struct Object3
{
    uint8_t pad0[0x20];
    double m20;
    uint8_t pad28[0x18];
    __m128 m40;
};

void* hknpThreadSafetyCheck_acquireReadAccess(void*);
void* hknpThreadSafetyCheck_releaseReadAccess(void*);
void* hknpThreadSafetyCheck_acquireWriteAccess(void*);
void* hknpThreadSafetyCheck_releaseWriteAccess(void*);
void* hknpWorld_updateBodyAabbOfAcceleratedMotion_hknpWorld_hknpBodyId(hknpWorld*, hknpBodyId, const Object3&);
void* hkSignal2_hknpWorld_hknpBodyId_fire(void*, hknpWorld*, hknpBodyId);
void* hknpWorld_activateBody(hknpWorld*, hknpBodyId);

void hknpWorld::applyBodyLinearImpulse(hknpBodyId bodyId, const void* linearImpulse, Tag)
{
    unsigned char* check = &m690;
    hknpThreadSafetyCheck_acquireWriteAccess(check);
    hknpThreadSafetyCheck_acquireReadAccess(check);
    hknpThreadSafetyCheck_releaseReadAccess(check);
    hknpThreadSafetyCheck_acquireReadAccess(check);
    Object2* value5 = (Object2*)((uint8_t*)m_bodyManager_m_bodies_m_data + (int64_t)bodyId.value * 144);
    hknpThreadSafetyCheck_releaseReadAccess(check);
    if (((&value5->m40)[0] & 2) != 0)
    {
        if (0 == (value5->m40 & 9u))
        {
            hknpWorld_activateBody(this, bodyId);
        }
        auto t1 = (&value5->m68)[0];
        hknpThreadSafetyCheck_acquireWriteAccess(check);
        __int64 value8 = (__int64)t1;
        auto t3 = (uint8_t*)m_motionManager_m_motions_m_data;
        Object3* value10 = (Object3*)(t3 + (value8 << 7));
        hknpThreadSafetyCheck_releaseWriteAccess(check);
        __m128i xmm0 = _mm_castpd_si128(_mm_load_sd(&value10->m20));
        __m128i xmm1 = _mm_setzero_si128();
        xmm1 = _mm_unpacklo_epi16(xmm1, xmm0);
        __m128 result = _mm_castsi128_ps(xmm1);
        result = _mm_shuffle_ps(result, result, 0xff);
        result = _mm_mul_ps(result, *(__m128*)linearImpulse);
        result = _mm_add_ps(result, value10->m40);
        value10->m40 = result;
        hknpWorld_updateBodyAabbOfAcceleratedMotion_hknpWorld_hknpBodyId(this, bodyId, *value10);
        hkSignal2_hknpWorld_hknpBodyId_fire(&m538, this, bodyId);
    }
    hknpThreadSafetyCheck_releaseWriteAccess(check);
}
}   // namespace ns_hknpWorld_applyBodyLinearImpulse

// @f4 0x1414b3f60  Havok/physics/physics/dynamics/world/hknpWorldBodyCommands.cpp:1122
namespace ns_hknpWorld_applyBodyAngularImpulse {
// Havok physics world body commands (Dynamics/World).

class hknpWorld;


// src: PC_PDB_2019 0x1414b3f60
enum hknpBodyFlag
{
	BODY_FLAG_KINEMATIC = 0x1,
	BODY_FLAG_ACTIVE = 0x2,
	BODY_FLAG_STATIC = 0x8
};

// src: PC_PDB_2019 0x1414b3f60
struct hknpBody
{
	char m_unknown000[0x40];
	unsigned int m_flags;      // 0x40
	char m_unknown044[0x24];
	hknpBodyId m_motionId;     // 0x68
	char m_unknown06c[0x24];
};


// src: PC_PDB_2019 0x1414b3f60
class hknpThreadSafetyCheck
{
	public:
		void acquireReadAccess();
		void releaseReadAccess();
		void acquireWriteAccess();
		void releaseWriteAccess();

		char m_unknown000[0x40];
};

// src: PC_PDB_2019 0x1414b3f60
template <typename ARG1, typename ARG2>
class hkSignal2
{
	public:
		void fire(ARG1 arg1, ARG2 arg2);

		char m_unknown000[0x10];
};

// src: PC_PDB_2019 0x1414b3f60
struct hknpWorldSignals
{
	char m_unknown000[0x88];
	hkSignal2<hknpWorld*, hknpBodyId> m_bodyChanged;   // 0x88
	char m_unknown098[0x50];
};

// src: PC_PDB_2019 0x1414b3f60
struct hknpBodyManager
{
	char m_unknown000[0x10];
	hkArray<hknpBody, hkContainerHeapAllocator> m_bodies;   // 0x10
	char m_unknown020[0xa8];
};

// src: PC_PDB_2019 0x1414b3f60
struct hknpMotionManager
{
	char m_unknown000[0x8];
	hkArray<hknpMotion, hkContainerHeapAllocator> m_motions;   // 0x8
	char m_unknown018[0x30];
};

// src: PC_PDB_2019 0x1414b7050
void hknpWorld_updateBodyAabbOfAcceleratedMotion(hknpWorld* world, hknpBodyId bodyId, const hknpMotion& motion);

// src: PC_PDB_2019 0x1414b3f60
class hknpWorld
{
	public:
		void activateBody(hknpBodyId bodyId);

		// src: PC_PDB_2019 0x1414b3f60
		void applyBodyAngularImpulse(hknpBodyId bodyId, const hkVector4f& angularImpulse);

		char m_unknown000[0x10];
		hknpBodyManager m_bodyManager;             // 0x10
		hknpMotionManager m_motionManager;         // 0xd8
		char m_unknown120[0x390];
		hknpWorldSignals m_signals;                // 0x4b0
		char m_unknown598[0xf8];
		hknpThreadSafetyCheck m_threadSafetyCheck; // 0x690
};

// src: PC_PDB_2019 0x1414b3f60
void hknpWorld::applyBodyAngularImpulse(hknpBodyId bodyId, const hkVector4f& angularImpulse)
{
	hknpThreadSafetyCheck& threadSafetyCheck = m_threadSafetyCheck;

	threadSafetyCheck.acquireWriteAccess();
	threadSafetyCheck.acquireReadAccess();
	threadSafetyCheck.releaseReadAccess();
	threadSafetyCheck.acquireReadAccess();
	hknpBody& body = m_bodyManager.m_bodies[bodyId.m_value];
	threadSafetyCheck.releaseReadAccess();

	if ( (body.m_flags & BODY_FLAG_ACTIVE) != 0 )
	{
		if ( 0 == (body.m_flags & (BODY_FLAG_KINEMATIC | BODY_FLAG_STATIC)) )
			activateBody(bodyId);

		hknpBodyId motionId = body.m_motionId;
		threadSafetyCheck.acquireWriteAccess();
		hknpMotion& motion = m_motionManager.m_motions[motionId.m_value];
		threadSafetyCheck.releaseWriteAccess();

		hkVector4f inverseInertia;
		inverseInertia.load<4>(motion.m_inverseInertia);

		// The impulse turns into a world-space angular velocity change.
		hkVector4f angularVelocityChange;
		angularVelocityChange._setRotatedInverseDir(motion.m_orientation, angularImpulse);
		angularVelocityChange.mul(inverseInertia);
		motion.m_angularVelocity.add(angularVelocityChange);

		hknpWorld_updateBodyAabbOfAcceleratedMotion(this, bodyId, motion);
		m_signals.m_bodyChanged.fire(this, bodyId);
	}

	threadSafetyCheck.releaseWriteAccess();
}
}   // namespace ns_hknpWorld_applyBodyAngularImpulse

// @f4 0x1414b4fb0  Havok/physics/physics/dynamics/world/hknpWorldBodyCommands.cpp:1200
namespace ns_hknpWorld_setBodyCenterOfMass {
// Havok physics world body commands (Dynamics/World).

class hknpWorld;


// src: PC_PDB_2019 0x1414b4fb0
enum hknpBodyFlag
{
	BODY_FLAG_KINEMATIC = 0x1,
	BODY_FLAG_ACTIVE = 0x2,
	BODY_FLAG_STATIC = 0x8
};


// src: PDB 1.10.155
struct hknpBody
{
	hkTransformf m_transform;             // 0x00
	unsigned int m_flags;                 // 0x40
	char m_unknown044[0x20];
	hknpBodyId m_nextAttachedBodyId;      // 0x64
	hknpBodyId m_motionId;                // 0x68
	char m_unknown06c[0x24];

	void setBodyToMotionTranslation(const hkVector4f& translation);
	void updateComCenteredBoundingRadius(const hknpMotion& motion);
};

// src: PC_PDB_2019 0x1414b4fb0
class hknpThreadSafetyCheck
{
	public:
		void acquireReadAccess();
		void releaseReadAccess();
		void acquireWriteAccess();
		void releaseWriteAccess();

		char m_unknown000[0x40];
};

// src: PC_PDB_2019 0x1414b4fb0
template <typename ARG1, typename ARG2>
class hkSignal2
{
	public:
		void fire(ARG1 arg1, ARG2 arg2);

		char m_unknown000[0x10];
};

// src: PC_PDB_2019 0x1414b4fb0
struct hknpWorldSignals
{
	char m_unknown000[0x88];
	hkSignal2<hknpWorld*, hknpBodyId> m_bodyChanged;   // 0x88
	char m_unknown098[0x50];
};

// src: PC_PDB_2019 0x1414b4fb0
struct hknpBodyManager
{
	char m_unknown000[0x10];
	hkArray<hknpBody, hkContainerHeapAllocator> m_bodies;   // 0x10
	char m_unknown020[0xa8];
};

// src: PC_PDB_2019 0x1414b4fb0
struct hknpMotionManager
{
	char m_unknown000[0x8];
	hkArray<hknpMotion, hkContainerHeapAllocator> m_motions;   // 0x8
	char m_unknown018[0x30];
};

// src: PC_PDB_2019 0x1414b4fb0
class hknpWorld
{
	public:
		void activateBody(hknpBodyId bodyId);

		// src: PC_PDB_2019 0x1414b4fb0
		void setBodyCenterOfMass(hknpBodyId bodyId, const hkVector4f& centerOfMass);

		char m_unknown000[0x10];
		hknpBodyManager m_bodyManager;             // 0x10
		hknpMotionManager m_motionManager;         // 0xd8
		char m_unknown120[0x390];
		hknpWorldSignals m_signals;                // 0x4b0
		char m_unknown598[0xf8];
		hknpThreadSafetyCheck m_threadSafetyCheck; // 0x690
};

// src: PC_PDB_2019 0x1414b4fb0
void hknpWorld::setBodyCenterOfMass(hknpBodyId bodyId, const hkVector4f& centerOfMass)
{
	hknpThreadSafetyCheck& threadSafetyCheck = m_threadSafetyCheck;

	threadSafetyCheck.acquireWriteAccess();
	threadSafetyCheck.acquireReadAccess();
	threadSafetyCheck.releaseReadAccess();
	threadSafetyCheck.acquireReadAccess();
	hknpBody& body = m_bodyManager.m_bodies[bodyId.m_value];
	threadSafetyCheck.releaseReadAccess();

	if ( (body.m_flags & BODY_FLAG_ACTIVE) != 0 )
	{
		if ( 0 == (body.m_flags & (BODY_FLAG_KINEMATIC | BODY_FLAG_STATIC)) )
			activateBody(bodyId);

		hknpBodyId motionId = body.m_motionId;
		threadSafetyCheck.acquireWriteAccess();
		hknpMotion& motion = m_motionManager.m_motions[motionId.m_value];
		threadSafetyCheck.releaseWriteAccess();

		motion.m_centerOfMassAndMassFactor.setXYZ(centerOfMass);

		hknpBodyId attachedId = bodyId;
		do
		{
			hknpBody& attachedBody = m_bodyManager.m_bodies[attachedId.m_value];

			hkVector4f translationDelta;
			translationDelta.setSub(motion.m_centerOfMassAndMassFactor, attachedBody.m_transform.getTranslation());

			// The body rotation's columns turn into the rows of the inverse rotation.
			hkVector4f rotationRow0, rotationRow1, rotationRow2;
			rotationRow0 = attachedBody.m_transform.getRotation().getColumn<0>();
			rotationRow1 = attachedBody.m_transform.getRotation().getColumn<1>();
			rotationRow2 = attachedBody.m_transform.getRotation().getColumn<2>();
			{
				const hkQuadFloat32 tempLow = _mm_unpacklo_ps(rotationRow0.m_quad, rotationRow1.m_quad);
				const hkQuadFloat32 tempHigh = _mm_shuffle_ps(_mm_unpackhi_ps(rotationRow0.m_quad, rotationRow1.m_quad), rotationRow2.m_quad, 0xE4);
				rotationRow0.m_quad = _mm_movelh_ps(tempLow, rotationRow2.m_quad);
				rotationRow1.m_quad = _mm_shuffle_ps(_mm_movehl_ps(rotationRow0.m_quad, tempLow), rotationRow2.m_quad, 0xD4);
				rotationRow2.m_quad = tempHigh;
			}

			hkVector4f xb, yb, zb;
			xb.setBroadcast<0>(translationDelta);
			yb.setBroadcast<1>(translationDelta);
			zb.setBroadcast<2>(translationDelta);

			hkVector4f centerOfMassLocal;
			// Centre of mass in body space: the offset from the body's origin, rotated back.
			centerOfMassLocal.setMul(xb, rotationRow0);
			centerOfMassLocal.addMul(yb, rotationRow1);
			centerOfMassLocal.addMul(zb, rotationRow2);
			attachedBody.setBodyToMotionTranslation(centerOfMassLocal);
			attachedBody.updateComCenteredBoundingRadius(motion);
			attachedId = attachedBody.m_nextAttachedBodyId;
		}
		while ( attachedId.m_value != bodyId.m_value );

		m_signals.m_bodyChanged.fire(this, bodyId);
	}

	threadSafetyCheck.releaseWriteAccess();
}
}   // namespace ns_hknpWorld_setBodyCenterOfMass

// @f4 0x1414b5120  Havok/physics/physics/dynamics/world/hknpWorldBodyCommands.cpp:1248
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("hkSse_floatTwo")
namespace ns_hknpWorld_setBodyInertia {
// src: layouts from PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout; function body rebuilt from the listing and PDB line map. Two Havok 2014 SDK inlines are written out verbatim because their literal constants cannot bind to the game's copies: unrollf_setReciprocal<A,HK_DIV_SET_MAX> (Common/Base/Math/Vector/Sse/hkSseVector4.inl:1043, HK_FORCE_INLINE) with its 3.40282e+38f bound to xmm_5f7ffff05f7ffff05f7ffff05f7ffff0, and the HK_ROUND_NEAREST half pack store (hkSseVector4.inl:1990) with g_vectorfConstants[HK_QUADREAL_PACK_HALF] = g_vectorfConstants_47_m128_f32_0
#define hkSse_floatTwo hkMath_hkSse_floatTwo
// target: ?setBodyInertia@hknpWorld@@QEAAXUhknpBodyId@@AEBVhkVector4f@@@Z
// unit:   -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuPhysics/Physics/hknpPhysics.h -Gd -TP
// source: Havok/Physics/Physics/Dynamics/World/hknpWorldBodyCommands.cpp (submit form: comments, line map and layout checks left out; full header: hklayout.h)
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif
template<class T0> struct hkBitFieldStorage;
template<class T0> class hkBlockStream;
template<class T0> struct hkSignal1;
template<class T0, class T1, class T2> struct hkSignal3;
template<class T0> class hknpGrid;
template<class T0, class T1, int V2, class T3> struct hkFreeListArray;
template<class T0> struct hkFreeListArrayElement;
struct _LIST_ENTRY;
struct _RTL_CRITICAL_SECTION;
struct _RTL_CRITICAL_SECTION_DEBUG;
class hkBitField;
namespace hkBlockStreamBase {
	struct Block;
}
namespace hkBlockStreamBase {
	class LinkedRange;
}
namespace hkBlockStreamBase {
	class Range;
}
namespace hkBlockStreamBase {
	class Stream;
}
namespace hkBlockStreamBase {
	class Writer;
}
class hkBlockStreamCommandWriter;
class hkCommand;
class hkCriticalSection;
class hkIntSpaceUtil;
class hkLocalFrame;
class hkPrimaryCommandDispatcher;
class hkRefCountedProperties;
class hkSecondaryCommandDispatcher;
struct hkSignal0;
struct hkSlot;
class hkTask;
struct hkTaskGraph;
class hkThreadLocalBlockStreamAllocator;
class hkUnionFind;
class hknpAction;
class hknpActionManager;
struct hknpBodyCinfo;
struct hknpBodyIdBaseDiscriminant;
struct hknpBodyIdPair;
class hknpBodyManager;
struct hknpBodyQualityIdBaseDiscriminant;
class hknpBodyQualityLibrary;
class hknpBroadPhaseConfig;
class hknpCdPairStream;
struct hknpClosestPointsQuery;
class hknpCollisionCacheManager;
class hknpCollisionCacheRange;
class hknpCollisionCacheStream;
class hknpCollisionDetector;
class hknpCollisionDispatcher;
class hknpCollisionFilter;
struct hknpCollisionPair;
struct hknpCollisionQuery;
class hknpCollisionQueryCollector;
class hknpCollisionQueryDispatcherBase;
class hknpCommandGrid;
class hknpConstraint;
class hknpConstraintAtomSolver;
class hknpConstraintCinfo;
class hknpConstraintManager;
class hknpConstraintSolver;
class hknpContactConstraintSolver;
class hknpCsAbstractJacGrid;
class hknpCsAtomJacGrid;
class hknpCsAtomJacRange;
class hknpCsContactJacGrid;
struct hknpCsContactJacInjector;
class hknpCsContactJacRange;
class hknpCsContactJacWriter;
class hknpCsJacAndTempsRange;
class hknpCsJacRange;
class hknpDeactivatedIsland;
class hknpDeactivationManager;
class hknpDeactivationStepInfo;
struct hknpDeactivationThreadData;
struct hknpEvent;
class hknpEventDispatcher;
struct hknpEventHandlerInput;
struct hknpEventSignal;
struct hknpEventType;
struct hknpIdxRange;
struct hknpImmediateConstraintIdDiscriminant;
class hknpInternalCommandProcessor;
struct hknpIslandIdDiscriminant;
struct hknpMaterialIdBaseDiscriminant;
class hknpMaterialLibrary;
struct hknpMotionCinfo;
struct hknpMotionIdBaseDiscriminant;
class hknpMotionManager;
struct hknpMotionPropertiesIdBaseDiscriminant;
class hknpMotionPropertiesLibrary;
class hknpNullShapeTagCodec;
class hknpPostCollideTask;
class hknpPostSolveTask;
struct hknpShapeCastQuery;
struct hknpShapeKeyMask;
class hknpShapeManager;
class hknpShapeSignals;
class hknpShapeTagCodec;
class hknpSimulationContext;
class hknpSolverData;
struct hknpSolverIdDiscriminant;
class hknpSolverStepInfo;
class hknpSolverSumVelocity;
class hknpSolverVelocity;
class hknpSpaceSplitter;
struct hknpSpaceSplitterData;
class hknpSurfaceVelocity;
class hknpThreadSafetyCheck;
class hknpWorld;
struct hknpWorldCinfo;
struct hknpWorldSignals;
struct hkpConstraintAtom;
class hkpConstraintData;
struct hkpConstraintRuntime;
template<> struct hkBitFieldStorage<hkArray<unsigned int,hkContainerHeapAllocator> >
{
	hkArray<unsigned int,hkContainerHeapAllocator> m_words;
	int m_numBits;
};
template<> class hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int,hkContainerHeapAllocator> > >
{
public:
	hkBitFieldStorage<hkArray<unsigned int,hkContainerHeapAllocator> > m_storage;
};
class hkBitField : public hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int,hkContainerHeapAllocator> > >
{
public:
};
namespace hkBlockStreamBase {
	class Stream
	{
	public:
		hkBlockStreamAllocator* m_allocator;
		int m_numTotalElements;
		hkBlockStreamBase::Stream* m_blockStreamPpu;
		hkBool m_partiallyFreed;
		hkBool m_zeroNewBlocks;
		hkBool m_isLocked;
		hkBool m_spuWronglySentConsumedBlockStreamBack;
		hkInplaceArrayAligned16<hkBlockStreamBase::Block *,24,hkContainerHeapAllocator> m_blocks;
	};
}
template<> class hkBlockStream<char> : public hkBlockStreamBase::Stream
{
public:
};
class hkIntSpaceUtil
{
public:
	hkVector4f m_bitOffsetLow;
	hkVector4f m_bitOffsetHigh;
	hkVector4f m_bitScale;
	hkVector4f m_bitScaleInv;
	hkAabb m_aabb;
};
class hknpBodyManager
{
public:
	struct PropertyBuffer;
	struct ScheduledBodyChange;
	enum ScheduledBodyFlagsEnum {};
	hknpWorld* m_world;
	hknpMotionManager* m_motionManager;
	hkArray<hknpBody,hkContainerHeapAllocator> m_bodies;
	hkBool m_bodyBufferIsUserOwned;
	hknpBodyId m_firstFreeBodyId;
	hkArray<hkAabb16,hkContainerHeapAllocator> m_previousAabbs;
	hkArray<hkStringPtr,hkContainerHeapAllocator> m_bodyNames;
	hkMap<unsigned short,hknpBodyManager::PropertyBuffer *,hkMapOperations<unsigned short>,hkContainerHeapAllocator> m_propertyMap;
	unsigned int m_numAllocatedBodies;
	unsigned int m_numMarkedBodies;
	unsigned int m_peakBodyIndex;
	hkArray<hknpBodyId,hkContainerHeapAllocator> m_activeBodyIds;
	hkArray<unsigned char,hkContainerHeapAllocator> m_bodyIdToCellIndexMap;
	hkArray<hknpBodyManager::ScheduledBodyChange,hkContainerHeapAllocator> m_scheduledBodyChanges;
	hkArray<unsigned int,hkContainerHeapAllocator> m_scheduledBodyChangeIndices;
	hkArray<hknpBodyId,hkContainerHeapAllocator> m_bodiesToAddAsActive;
	hkArray<hknpBodyId,hkContainerHeapAllocator> m_bodiesToAddAsInactive;
};
class hknpConstraintManager
{
public:
	hknpWorld* m_world;
	hknpConstraint* m_constraintBuffer;
	unsigned int m_capacity;
	hkBool m_constraintBufferIsUserOwned;
	hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> m_firstDestroyedConstraintId;
	hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> m_firstFreeConstraintId;
	unsigned int m_numAllocatedConstraints;
	unsigned int m_numDestroyedConstraints;
	hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> m_peakConstraintId;
};
class hknpMotionManager
{
public:
	struct CellData;
	hknpBodyManager* m_bodyManager;
	hkArray<hknpMotion,hkContainerHeapAllocator> m_motions;
	hkBool m_motionBufferIsUserOwned;
	hknpMotionId m_firstFreeMotionId;
	hknpMotionId m_firstMarkedMotionId;
	unsigned int m_numAllocatedMotions;
	unsigned int m_numMarkedMotions;
	unsigned int m_peakMotionIndex;
	hkArray<hknpMotionManager::CellData,hkContainerHeapAllocator> m_activeMotionGrid;
	hkBool m_isLocked;
};
class hknpShapeManager
{
public:
	struct MutableShapeInfo;
	hkArray<hknpShapeManager::MutableShapeInfo *,hkContainerHeapAllocator> m_mutableShapeInfos;
	hkArray<hknpShapeManager::MutableShapeInfo *,hkContainerHeapAllocator> m_freeMutableShapeInfos;
	hkBool m_isAnyShapeMutated;
};
struct _RTL_CRITICAL_SECTION
{
	_RTL_CRITICAL_SECTION_DEBUG* DebugInfo;
	long LockCount;
	long RecursionCount;
	void* OwningThread;
	void* LockSemaphore;
	unsigned __int64 SpinCount;
};
class hkCriticalSection
{
public:
	_RTL_CRITICAL_SECTION m_section;
};
class hknpThreadSafetyCheck
{
public:
	struct State;
	struct State
	{
		unsigned int m_numReaders : 5;
		unsigned int m_numWriters : 3;
		unsigned int m_writerThreadId : 24;
	};
	void acquireWriteAccess();
	void acquireReadAccess();
	void releaseReadAccess();
	void releaseWriteAccess();
	hknpThreadSafetyCheck::State m_state;
	hkCriticalSection m_criticalSection;
	hkBool m_enabled;
};
struct hknpWorldCinfo
{
	enum LeavingBroadPhaseBehavior {};
	enum SimulationType {};
	int m_bodyBufferCapacity;
	hknpBody* m_userBodyBuffer;
	int m_motionBufferCapacity;
	hknpMotion* m_userMotionBuffer;
	int m_constraintBufferCapacity;
	hknpConstraint* m_userConstraintBuffer;
	hkBlockStreamAllocator* m_persistentStreamAllocator;
	hkRefPtr<hknpMaterialLibrary> m_materialLibrary;
	hkRefPtr<hknpMotionPropertiesLibrary> m_motionPropertiesLibrary;
	hkRefPtr<hknpBodyQualityLibrary> m_qualityLibrary;
	hkEnum<hknpWorldCinfo::SimulationType,unsigned char> m_simulationType;
	int m_numSplitterCells;
	hkVector4f m_gravity;
	hkBool m_enableContactCaching;
	hkBool m_mergeEventsBeforeDispatch;
	hkEnum<hknpWorldCinfo::LeavingBroadPhaseBehavior,unsigned char> m_leavingBroadPhaseBehavior;
	hkAabb m_broadPhaseAabb;
	hkRefPtr<hknpBroadPhaseConfig> m_broadPhaseConfig;
	hkRefPtr<hknpCollisionFilter> m_collisionFilter;
	hkRefPtr<hknpShapeTagCodec> m_shapeTagCodec;
	float m_collisionTolerance;
	float m_relativeCollisionAccuracy;
	hkBool m_enableWeldingForDefaultObjects;
	hkBool m_enableWeldingForCriticalObjects;
	float m_solverTau;
	float m_solverDamp;
	int m_solverIterations;
	int m_solverMicrosteps;
	float m_defaultSolverTimestep;
	float m_maxApproachSpeedForHighQualitySolver;
	hkBool m_enableDeactivation;
	hkBool m_deleteCachesOnDeactivation;
	int m_largeIslandSize;
	hkBool m_enableSolverDynamicScheduling;
	hknpContactSolverType::Enum m_contactSolverType;
	float m_unitScale;
	hkBool m_applyUnitScaleToStaticConstants;
};
template<> class hkPtrAndInt<hkSlot,unsigned int,3>
{
public:
	unsigned __int64 m_ptrAndInt;
};
struct hkSlot
{
	virtual ~hkSlot();
	hkPtrAndInt<hkSlot,unsigned int,3> m_next;
	void* m_object;
};
template<> struct hkSignal1<hknpWorld *> : public hkSignal
{
};
template<> struct hkSignal2<hknpWorld *,hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> > : public hkSignal
{
};
template<> struct hkSignal2<hknpWorld *,hkVector4f const &> : public hkSignal
{
};
template<> struct hkSignal2<hknpWorld *,hknpBodyId> : public hkSignal
{
};
template<> struct hkSignal2<hknpWorld *,hknpBodyManager *> : public hkSignal
{
};
template<> struct hkSignal2<hknpWorld *,hknpConstraint *> : public hkSignal
{
};
template<> struct hkSignal2<hknpWorld *,hknpConstraintManager *> : public hkSignal
{
};
template<> struct hkSignal2<hknpWorld *,hknpMotionId> : public hkSignal
{
};
template<> struct hkSignal2<hknpWorld *,hknpMotionManager *> : public hkSignal
{
};
template<> struct hkSignal2<hknpWorld *,hknpSolverData *> : public hkSignal
{
};
template<> struct hkSignal2<hknpWorld *,hknpStepInput const &> : public hkSignal
{
};
template<> struct hkSignal3<hknpWorld *,hknpBodyCinfo const *,hknpBodyId> : public hkSignal
{
};
template<> struct hkSignal3<hknpWorld *,hknpBodyId,bool> : public hkSignal
{
};
template<> struct hkSignal3<hknpWorld *,hknpBodyId,hkRefPtr<hknpShape const > &> : public hkSignal
{
};
template<> struct hkSignal3<hknpWorld *,hknpBodyId,hknpBodyId> : public hkSignal
{
};
template<> struct hkSignal3<hknpWorld *,hknpBodyId,hknpMotionId> : public hkSignal
{
};
template<> struct hkSignal3<hknpWorld *,hknpConstraintCinfo const *,hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> > : public hkSignal
{
};
template<> struct hkSignal3<hknpWorld *,hknpMotionCinfo const *,hknpMotionId> : public hkSignal
{
};
struct hknpWorldSignals
{
	struct BodyAddedSignal;
	struct BodyAttachToCompoundSignal;
	struct BodyBufferChangedSignal;
	struct BodyBufferFullSignal;
	struct BodyChangedSignal;
	struct BodyCreatedSignal;
	struct BodyDestroyedSignal;
	struct BodyDetachToCompoundSignal;
	struct BodyRemovedSignal;
	struct BodyShapeSetSignal;
	struct BodySwitchStaticDynamicSignal;
	struct ConstraintBufferChangedSignal;
	struct ConstraintBufferFullSignal;
	struct ConstraintCreatedSignal;
	struct ConstraintDestroyedSignal;
	struct ConstraintDisabledSignal;
	struct ConstraintEnabledSignal;
	struct ImmediateConstraintAddedSignal;
	struct MotionBufferChangedSignal;
	struct MotionBufferFullSignal;
	struct MotionCreatedSignal;
	struct MotionDestroyedSignal;
	struct PostCollideSignal;
	struct PostSolveSignal;
	struct PreCollideSignal;
	struct PreSolveSignal;
	struct StaticBodyMovedSignal;
	struct WorldDestroyedSignal;
	struct WorldShiftedSignal;
	struct WorldDestroyedSignal : public hkSignal1<hknpWorld *>
	{
	};
	struct WorldShiftedSignal : public hkSignal2<hknpWorld *,hkVector4f const &>
	{
	};
	struct BodyBufferFullSignal : public hkSignal2<hknpWorld *,hknpBodyManager *>
	{
	};
	struct BodyBufferChangedSignal : public hkSignal2<hknpWorld *,hknpBodyManager *>
	{
	};
	struct BodyCreatedSignal : public hkSignal3<hknpWorld *,hknpBodyCinfo const *,hknpBodyId>
	{
	};
	struct BodyAddedSignal : public hkSignal2<hknpWorld *,hknpBodyId>
	{
	};
	struct BodyRemovedSignal : public hkSignal2<hknpWorld *,hknpBodyId>
	{
	};
	struct BodyDestroyedSignal : public hkSignal2<hknpWorld *,hknpBodyId>
	{
	};
	struct MotionBufferFullSignal : public hkSignal2<hknpWorld *,hknpMotionManager *>
	{
	};
	struct MotionBufferChangedSignal : public hkSignal2<hknpWorld *,hknpMotionManager *>
	{
	};
	struct MotionCreatedSignal : public hkSignal3<hknpWorld *,hknpMotionCinfo const *,hknpMotionId>
	{
	};
	struct MotionDestroyedSignal : public hkSignal2<hknpWorld *,hknpMotionId>
	{
	};
	struct StaticBodyMovedSignal : public hkSignal2<hknpWorld *,hknpBodyId>
	{
	};
	struct BodySwitchStaticDynamicSignal : public hkSignal3<hknpWorld *,hknpBodyId,bool>
	{
	};
	struct BodyAttachToCompoundSignal : public hkSignal3<hknpWorld *,hknpBodyId,hknpBodyId>
	{
	};
	struct BodyDetachToCompoundSignal : public hkSignal3<hknpWorld *,hknpBodyId,hknpMotionId>
	{
	};
	struct BodyShapeSetSignal : public hkSignal3<hknpWorld *,hknpBodyId,hkRefPtr<hknpShape const > &>
	{
	};
	struct BodyChangedSignal : public hkSignal2<hknpWorld *,hknpBodyId>
	{
	};
	struct ConstraintBufferFullSignal : public hkSignal2<hknpWorld *,hknpConstraintManager *>
	{
	};
	struct ConstraintBufferChangedSignal : public hkSignal2<hknpWorld *,hknpConstraintManager *>
	{
	};
	struct ConstraintCreatedSignal : public hkSignal3<hknpWorld *,hknpConstraintCinfo const *,hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> >
	{
	};
	struct ConstraintDestroyedSignal : public hkSignal2<hknpWorld *,hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> >
	{
	};
	struct ConstraintEnabledSignal : public hkSignal2<hknpWorld *,hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> >
	{
	};
	struct ConstraintDisabledSignal : public hkSignal2<hknpWorld *,hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> >
	{
	};
	struct ImmediateConstraintAddedSignal : public hkSignal2<hknpWorld *,hknpConstraint *>
	{
	};
	struct PreCollideSignal : public hkSignal2<hknpWorld *,hknpStepInput const &>
	{
	};
	struct PostCollideSignal : public hkSignal2<hknpWorld *,hknpSolverData *>
	{
	};
	struct PreSolveSignal : public hkSignal2<hknpWorld *,hknpSolverData *>
	{
	};
	struct PostSolveSignal : public hkSignal1<hknpWorld *>
	{
	};
	hknpWorldSignals::WorldDestroyedSignal m_worldDestroyed;
	hknpWorldSignals::WorldShiftedSignal m_worldShifted;
	hknpWorldSignals::BodyBufferFullSignal m_bodyBufferFull;
	hknpWorldSignals::BodyBufferChangedSignal m_bodyBufferChanged;
	hknpWorldSignals::BodyCreatedSignal m_bodyCreated;
	hknpWorldSignals::BodyAddedSignal m_bodyAdded;
	hknpWorldSignals::BodyRemovedSignal m_bodyRemoved;
	hknpWorldSignals::BodyDestroyedSignal m_bodyDestroyed;
	hknpWorldSignals::MotionBufferFullSignal m_motionBufferFull;
	hknpWorldSignals::MotionBufferChangedSignal m_motionBufferChanged;
	hknpWorldSignals::MotionCreatedSignal m_motionCreated;
	hknpWorldSignals::MotionDestroyedSignal m_motionDestroyed;
	hknpWorldSignals::StaticBodyMovedSignal m_staticBodyMoved;
	hknpWorldSignals::BodySwitchStaticDynamicSignal m_bodySwitchStaticDynamic;
	hknpWorldSignals::BodyAttachToCompoundSignal m_bodyAttached;
	hknpWorldSignals::BodyDetachToCompoundSignal m_bodyDetached;
	hknpWorldSignals::BodyShapeSetSignal m_bodyShapeChanged;
	hknpWorldSignals::BodyChangedSignal m_bodyChanged;
	hknpWorldSignals::ConstraintBufferFullSignal m_constraintBufferFull;
	hknpWorldSignals::ConstraintBufferChangedSignal m_constraintBufferChanged;
	hknpWorldSignals::ConstraintCreatedSignal m_constraintCreated;
	hknpWorldSignals::ConstraintDestroyedSignal m_constraintDestroyed;
	hknpWorldSignals::ConstraintEnabledSignal m_constraintEnabled;
	hknpWorldSignals::ConstraintDisabledSignal m_constraintDisabled;
	hknpWorldSignals::ImmediateConstraintAddedSignal m_immediateConstraintAdded;
	hknpWorldSignals::PreCollideSignal m_preCollide;
	hknpWorldSignals::PostCollideSignal m_postCollide;
	hknpWorldSignals::PreSolveSignal m_preSolve;
	hknpWorldSignals::PostSolveSignal m_postSolve;
};
class hknpWorld : public hkReferencedObject
{
public:
	enum SimulationStage {};
	void setBodyInertia(hknpBodyId bodyId, hkVector4f const & inertia);
	hknpBodyManager m_bodyManager;
	hknpMotionManager m_motionManager;
	hknpConstraintManager m_constraintManager;
	hknpModifierManager* m_modifierManager;
	hkRefPtr<hkBlockStreamAllocator> m_persistentStreamAllocator;
	hkBlockStreamAllocator* m_stepLocalStreamAllocator;
	hknpSimulation* m_simulation;
	hknpSpaceSplitter* m_spaceSplitter;
	hknpBroadPhase* m_broadPhase;
	hkIntSpaceUtil m_intSpaceUtil;
	hkSimdFloat32 m_collisionTolerance;
	hknpCollisionCacheManager* m_collisionCacheManager;
	hknpCollisionDispatcher* m_collisionDispatcher;
	hknpCollisionQueryDispatcherBase* m_collisionQueryDispatcher;
	hkBool m_contactCachingEnabled;
	hkBlockStream<char> m_lastFrameContactData;
	hknpContactSolverType::Enum m_contactSolverType;
	hknpContactConstraintSolver* m_contactSolver;
	hknpConstraintAtomSolver* m_constraintAtomSolver;
	hknpSolverInfo m_solverInfo;
	hkBool m_enableSolverDynamicScheduling;
	hkArray<hknpSolverVelocity,hkContainerHeapAllocator> m_solverVelocities;
	hkArray<hknpSolverSumVelocity,hkContainerHeapAllocator> m_solverSumVelocities;
	hkBool m_deactivationEnabled;
	hknpDeactivationManager* m_deactivationManager;
	hkBool m_deleteCachesOnDeactivation;
	hknpWorldSignals m_signals;
	hkPrimaryCommandDispatcher* m_commandDispatcher;
	hkRefPtr<hkSecondaryCommandDispatcher> m_traceDispatcher;
	unsigned __int64 m_userData;
	hkVector4f m_gravity;
	hkRefPtr<hkReferencedObject> m_defaultModifierSet;
	hkRefPtr<hknpMaterialLibrary> m_materialLibrary;
	hkRefPtr<hknpMotionPropertiesLibrary> m_motionPropertiesLibrary;
	hkRefPtr<hknpBodyQualityLibrary> m_qualityLibrary;
	hkBitField m_dirtyMaterials;
	hkBitField m_dirtyQualities;
	hknpShapeManager m_shapeManager;
	hkRefPtr<hknpShapeTagCodec> m_shapeTagCodec;
	hknpNullShapeTagCodec* m_nullShapeTagCodec;
	hkRefPtr<hknpEventDispatcher> m_eventDispatcher;
	hkRefPtr<hknpInternalCommandProcessor> m_internalPhysicsCommandDispatcher;
	hkBool m_consistencyChecksEnabled;
	hknpPostCollideTask* m_postCollideTask;
	hknpPostSolveTask* m_postSolveTask;
	hkEnum<hknpWorld::SimulationStage,unsigned int> m_simulationStage;
	hknpSimulationContext* m_simulationContext;
	hknpActionManager* m_actionManager;
	hkEnum<hknpWorldCinfo::SimulationType,unsigned char> m_simulationType;
	hkBool m_mergeEventsBeforeDispatch;
	hkEnum<hknpWorldCinfo::LeavingBroadPhaseBehavior,unsigned char> m_leavingBroadPhaseBehavior;
	hknpThreadSafetyCheck m_threadSafetyCheck;
};
struct hknpMotionIdBaseDiscriminant
{
};
struct hknpBodyIdBaseDiscriminant
{
};
struct hknpMaterialIdBaseDiscriminant
{
};
struct hknpBodyQualityIdBaseDiscriminant
{
};
struct hknpMotionPropertiesIdBaseDiscriminant
{
};
class hkpConstraintData : public hkReferencedObject
{
public:
	enum ConstraintType {};
	unsigned __int64 m_userData;
};
class hknpConstraint
{
public:
	enum FlagsEnum {};
	hknpBodyId m_bodyIdA;
	hknpBodyId m_bodyIdB;
	hkRefPtr<hkpConstraintData> m_data;
	hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> m_id;
	hkHandle<unsigned short,65535,hknpImmediateConstraintIdDiscriminant> m_immediateId;
	hkFlags<hknpConstraint::FlagsEnum,unsigned char> m_flags;
	hkEnum<hkpConstraintData::ConstraintType,unsigned char> m_type;
	const hkpConstraintAtom* m_atoms;
	unsigned short m_sizeOfAtoms;
	unsigned short m_sizeOfSchemas;
	unsigned char m_numSolverResults;
	unsigned char m_numSolverElemTemps;
	unsigned short m_runtimeSize;
	hkpConstraintRuntime* m_runtime;
	unsigned __int64 m_userData;
};
namespace hkBlockStreamBase {
	class Range
	{
	public:
		hkBlockStreamBase::Block* m_startBlock;
		unsigned short m_startByteLocation;
		unsigned short m_startBlockNumElements;
		int m_numElements;
	};
}
struct hknpBodyCinfo
{
	const hknpShape* m_shape;
	hknpBodyId m_reservedBodyId;
	hknpMotionId m_motionId;
	hknpBodyQualityId m_qualityId;
	hknpMaterialId m_materialId;
	unsigned int m_collisionFilterInfo;
	hknpCollisionFlags m_flags;
	float m_collisionLookAheadDistance;
	hkStringPtr m_name;
	unsigned __int64 m_userData;
	hkVector4f m_position;
	hkQuaternionf m_orientation;
	hkFlags<hknpBody::SpuFlagsEnum,unsigned char> m_spuFlags;
	hkRefPtr<hkLocalFrame> m_localFrame;
};
struct hknpMotionCinfo
{
	hknpMotionPropertiesId m_motionPropertiesId;
	hkBool m_enableDeactivation;
	float m_inverseMass;
	float m_massFactor;
	float m_maxLinearAccelerationDistancePerStep;
	float m_maxRotationToPreventTunneling;
	hkVector4f m_inverseInertiaLocal;
	hkVector4f m_centerOfMassWorld;
	hkQuaternionf m_orientation;
	hkVector4f m_linearVelocity;
	hkVector4f m_angularVelocity;
};
class hknpConstraintCinfo
{
public:
	hkRefPtr<hkpConstraintData> m_constraintData;
	hknpBodyId m_bodyA;
	hknpBodyId m_bodyB;
	hkFlags<hknpConstraint::FlagsEnum,unsigned char> m_flags;
};
namespace hkBlockStreamBase {
	class Writer
	{
	public:
		hkBlockStreamBase::Stream* m_blockStream;
		hkBlockStreamBase::Block* m_currentBlock;
		int m_currentByteLocation;
		int m_currentBlockNumElems;
		hkThreadLocalBlockStreamAllocator* m_tlAllocator;
		hkBool m_finalized;
		int m_accessSize;
	};
}
template<> class hkBlockStream<unsigned char> : public hkBlockStreamBase::Stream
{
public:
	class Writer;
	class Writer : public hkBlockStreamBase::Writer
	{
	public:
	};
};
namespace hkBlockStreamBase {
	class LinkedRange : public hkBlockStreamBase::Range
	{
	public:
		hkBlockStreamBase::LinkedRange* m_next;
		unsigned char pad_0018[0x8];
	};
}
class hknpCsJacRange : public hkBlockStreamBase::LinkedRange
{
public:
	unsigned char m_solverId;
	unsigned char pad_0021[0xf];
};
class hknpCsJacAndTempsRange : public hknpCsJacRange
{
public:
	hkBlockStreamBase::Range m_tempsRange;
};
class hknpCsAtomJacRange : public hknpCsJacAndTempsRange
{
public:
};
template<> class hknpGrid<hknpCsAtomJacRange>
{
public:
	hkArray<hknpCsAtomJacRange,hkContainerHeapAllocator> m_entries;
};
class hknpCsAtomJacGrid : public hknpGrid<hknpCsAtomJacRange>
{
public:
};
class hknpCsContactJacWriter : public hkBlockStream<unsigned char>::Writer
{
public:
	struct SolveStateInfo;
	struct SolveStateInfo
	{
		int totalBytes;
		int maxNumPoints;
	};
	hknpCsContactJacWriter::SolveStateInfo m_solveStateInfo;
};
class hknpCsContactJacRange : public hknpCsJacAndTempsRange
{
public:
	hknpCsContactJacWriter::SolveStateInfo m_solveStateInfo;
	unsigned char pad_0048[0x8];
};
template<> class hknpGrid<hknpCsContactJacRange>
{
public:
	hkArray<hknpCsContactJacRange,hkContainerHeapAllocator> m_entries;
};
class hknpCsContactJacGrid : public hknpGrid<hknpCsContactJacRange>
{
public:
};
class hknpSolverData : public hkBaseObject
{
public:
	struct ThreadData;
	unsigned char pad_0008[0x8];
	hknpCsContactJacGrid m_jacMovingGrid;
	hknpCsContactJacGrid m_jacFixedGrid;
	hknpCsAtomJacGrid m_jacConstraintsGrid;
	hkBlockStream<unsigned char> m_contactSolverTempsStream;
	hkArray<hknpSolverData::ThreadData,hkContainerHeapAllocator> m_threadData;
	hknpSimulationContext* m_simulationContext;
	unsigned char pad_0158[0x8];
};
extern const hkQuadFloat32 g_vectorfConstants_47_m128_f32_0;
extern const hkQuadFloat32 xmm_5f7ffff05f7ffff05f7ffff05f7ffff0;
struct hkl_recipSetMax { static void apply(hkQuadFloat32& self, hkVector4fParameter a)
{
	const hkQuadFloat32 equalsZero = _mm_cmpeq_ps(a.m_quad, _mm_setzero_ps());
	hkVector4f aNonZero = a;
	hkQuadFloat32 e; hkVector4_AdvancedInterface::unrollf_setReciprocal<HK_ACC_23_BIT, HK_DIV_IGNORE>::apply(e, aNonZero);
	hkQuadFloat32 huge = xmm_5f7ffff05f7ffff05f7ffff05f7ffff0;
	const __m128i mask = _mm_slli_epi32(_mm_srli_epi32(_mm_castps_si128(a.m_quad),31),31);
	huge = _mm_xor_ps(huge, _mm_castsi128_ps(mask));
	self = _mm_or_ps( _mm_and_ps(equalsZero, huge), _mm_andnot_ps(equalsZero, e) );
} };

extern void hkSignal2_hknpWorld_hknpBodyId_fire(hkSignal* signal, hknpWorld* world, hknpBodyId bodyId) throw();

struct hkl_WriteCheck
{
    hknpThreadSafetyCheck* m_check;
    hkl_WriteCheck(hknpThreadSafetyCheck* check) : m_check(check) { m_check->acquireWriteAccess(); }
    ~hkl_WriteCheck() throw() { m_check->releaseWriteAccess(); }
};
struct hkl_ReadCheck
{
    hknpThreadSafetyCheck* m_check;
    hkl_ReadCheck(hknpThreadSafetyCheck* check) : m_check(check) { m_check->acquireReadAccess(); }
    ~hkl_ReadCheck() throw() { m_check->releaseReadAccess(); }
};

void hknpWorld::setBodyInertia(hknpBodyId bodyId, hkVector4f const & inertia) throw()
{
    hknpThreadSafetyCheck* check = &m_threadSafetyCheck;
    hkl_WriteCheck writeCheck(check);
    {
        hkl_ReadCheck readCheck(check);
    }
    hknpBody* body;
    {
        hkl_ReadCheck readCheck(check);
        body = &m_bodyManager.m_bodies[bodyId.value()];
    }
    if (body->m_flags.get() & 2)
    {
        int motionIdx = body->m_motionId.value();
        hknpMotion* motion;
        {
            hkl_WriteCheck motionCheck(check);
            motion = &m_motionManager.m_motions[motionIdx];
        }
        hkVector4f inv;
        hkl_recipSetMax::apply(inv.m_quad, inertia);
        hkVector4f old;
        old.load<4, HK_IO_SIMD_ALIGNED>(motion->m_inverseInertia);
        inv.setXYZ_W(inv, old);
        __m128i t0 = _mm_srai_epi32(_mm_castps_si128(_mm_mul_ps(inv.m_quad, g_vectorfConstants_47_m128_f32_0)), 16);
        _mm_store_sd((double*)motion->m_inverseInertia, _mm_castsi128_pd(_mm_packs_epi32(t0, t0)));
        hkSignal2_hknpWorld_hknpBodyId_fire(&m_signals.m_bodyChanged, this, bodyId);
    }
}
}   // namespace ns_hknpWorld_setBodyInertia
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x1414b6500  Havok/physics/physics/dynamics/world/hknpWorldBodyCommands.cpp:1342
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpWorld_forceBodyPairCollisions {
// src: rebuilt from the listing and PDB layouts (PDB facts, Mathisto PC_PDB_2019, via Geiger-1 hklayout); virtual filterBodyPairs (slot 4) named from the PDB
// target: ?forceBodyPairCollisions@hknpWorld@@QEAAXPEAUhknpBodyIdPair@@H@Z
// unit:   -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuPhysics/Physics/hknpPhysics.h -Gd -TP
// source: Havok/Physics/Physics/Dynamics/World/hknpWorldBodyCommands.cpp (submit form: comments, line map and layout checks left out; full header: hklayout.h)
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif
template<class T0> struct hkBitFieldStorage;
template<class T0> class hkBitFieldBase;
template<class T0> class hkBlockStream;
template<class T0> class hknpGrid;
template<class T0> struct hkSignal1;
template<class T0, class T1, int V2> class hkPtrAndInt;
template<class T0, class T1, class T2> struct hkSignal3;
template<class T0, class T1, int V2, class T3> struct hkFreeListArray;
template<class T0> struct hkFreeListArrayElement;
template<int V0> struct hknpMxContactJacobianBase;
struct _LIST_ENTRY;
struct _RTL_CRITICAL_SECTION;
struct _RTL_CRITICAL_SECTION_DEBUG;
class hkBitField;
namespace hkBlockStreamBase {
	struct Block;
}
namespace hkBlockStreamBase {
	class LinkedRange;
}
namespace hkBlockStreamBase {
	class Range;
}
namespace hkBlockStreamBase {
	class Stream;
}
namespace hkBlockStreamBase {
	class Writer;
}
class hkBlockStreamCommandWriter;
class hkCommand;
class hkCriticalSection;
struct hkGeometry;
class hkIntSpaceUtil;
class hkLocalFrame;
class hkPrimaryCommandDispatcher;
class hkRefCountedProperties;
class hkSecondaryCommandDispatcher;
struct hkSignal0;
struct hkSlot;
class hkTask;
struct hkTaskGraph;
class hkThreadLocalBlockStreamAllocator;
class hkUnionFind;
namespace hkcdGsk {
	struct Cache;
}
struct hknpAabbQuery;
class hknpAction;
class hknpActionManager;
struct hknpBodyCinfo;
struct hknpBodyIdBaseDiscriminant;
struct hknpBodyIdPair;
class hknpBodyManager;
struct hknpBodyQualityIdBaseDiscriminant;
class hknpBodyQualityLibrary;
class hknpBroadPhaseConfig;
class hknpCdPairStream;
struct hknpClosestPointsQuery;
class hknpCollisionCacheManager;
class hknpCollisionCacheRange;
class hknpCollisionCacheStream;
class hknpCollisionDetector;
class hknpCollisionDispatcher;
class hknpCollisionFilter;
struct hknpCollisionPair;
struct hknpCollisionQuery;
class hknpCollisionQueryCollector;
class hknpCollisionQueryDispatcherBase;
struct hknpCollisionQueryType;
class hknpCommandGrid;
class hknpConstraint;
class hknpConstraintAtomSolver;
class hknpConstraintCinfo;
class hknpConstraintManager;
class hknpConstraintSolver;
class hknpContactConstraintSolver;
struct hknpContactJacobian;
class hknpCsAbstractJacGrid;
class hknpCsAtomJacGrid;
class hknpCsAtomJacRange;
class hknpCsContactJacGrid;
struct hknpCsContactJacInjector;
class hknpCsContactJacRange;
class hknpCsContactJacWriter;
class hknpCsJacAndTempsRange;
class hknpCsJacRange;
class hknpCsUint8Writer;
class hknpDeactivatedIsland;
class hknpDeactivationManager;
class hknpDeactivationStepInfo;
struct hknpDeactivationThreadData;
struct hknpEvent;
class hknpEventDispatcher;
struct hknpEventHandlerInput;
struct hknpEventSignal;
struct hknpEventType;
struct hknpIdxRange;
struct hknpImmediateConstraintIdDiscriminant;
class hknpInternalCommandProcessor;
struct hknpIslandIdDiscriminant;
struct hknpMaterialIdBaseDiscriminant;
class hknpMaterialLibrary;
class hknpModifierManager;
class hknpMotion;
struct hknpMotionCinfo;
struct hknpMotionId;
struct hknpMotionIdBaseDiscriminant;
class hknpMotionManager;
class hknpMotionProperties;
struct hknpMotionPropertiesId;
struct hknpMotionPropertiesIdBaseDiscriminant;
class hknpMotionPropertiesLibrary;
class hknpNullShapeTagCodec;
struct hknpPointQuery;
class hknpPostCollideTask;
class hknpPostSolveTask;
struct hknpQueryFilterData;
struct hknpRayCastQuery;
class hknpShape;
struct hknpShapeCastQuery;
struct hknpShapeCollector;
struct hknpShapeKeyMask;
struct hknpShapeKeyPath;
class hknpShapeManager;
struct hknpShapeQueryInfo;
class hknpShapeSignals;
class hknpShapeTagCodec;
struct hknpShapeType;
class hknpSimulation;
class hknpSimulationContext;
class hknpSimulationThreadContext;
class hknpSolverData;
struct hknpSolverIdDiscriminant;
struct hknpSolverStep;
class hknpSolverStepInfo;
class hknpSolverSumVelocity;
class hknpSolverVelocity;
class hknpSpaceSplitter;
struct hknpSpaceSplitterData;
class hknpSurfaceVelocity;
class hknpThreadSafetyCheck;
class hknpTriangleShape;
class hknpWeldingModifier;
class hknpWorld;
struct hknpWorldCinfo;
struct hknpWorldSignals;
struct hkpConstraintAtom;
class hkpConstraintData;
struct hkpConstraintRuntime;
template<> struct hkBitFieldStorage<hkArray<unsigned int,hkContainerHeapAllocator> >
{
	hkArray<unsigned int,hkContainerHeapAllocator> m_words;
	int m_numBits;
};
template<> class hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int,hkContainerHeapAllocator> > >
{
public:
	hkBitFieldStorage<hkArray<unsigned int,hkContainerHeapAllocator> > m_storage;
};
class hkBitField : public hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int,hkContainerHeapAllocator> > >
{
public:
};
namespace hkBlockStreamBase {
	class Stream
	{
	public:
		hkBlockStreamAllocator* m_allocator;
		int m_numTotalElements;
		hkBlockStreamBase::Stream* m_blockStreamPpu;
		hkBool m_partiallyFreed;
		hkBool m_zeroNewBlocks;
		hkBool m_isLocked;
		hkBool m_spuWronglySentConsumedBlockStreamBack;
		hkInplaceArrayAligned16<hkBlockStreamBase::Block *,24,hkContainerHeapAllocator> m_blocks;
	};
}
template<> class hkBlockStream<char> : public hkBlockStreamBase::Stream
{
public:
};
class hkIntSpaceUtil
{
public:
	hkVector4f m_bitOffsetLow;
	hkVector4f m_bitOffsetHigh;
	hkVector4f m_bitScale;
	hkVector4f m_bitScaleInv;
	hkAabb m_aabb;
};
class hknpBodyManager
{
public:
	struct PropertyBuffer;
	struct ScheduledBodyChange;
	enum ScheduledBodyFlagsEnum {};
	hknpWorld* m_world;
	hknpMotionManager* m_motionManager;
	hkArray<hknpBody,hkContainerHeapAllocator> m_bodies;
	hkBool m_bodyBufferIsUserOwned;
	hknpBodyId m_firstFreeBodyId;
	hkArray<hkAabb16,hkContainerHeapAllocator> m_previousAabbs;
	hkArray<hkStringPtr,hkContainerHeapAllocator> m_bodyNames;
	hkMap<unsigned short,hknpBodyManager::PropertyBuffer *,hkMapOperations<unsigned short>,hkContainerHeapAllocator> m_propertyMap;
	unsigned int m_numAllocatedBodies;
	unsigned int m_numMarkedBodies;
	unsigned int m_peakBodyIndex;
	hkArray<hknpBodyId,hkContainerHeapAllocator> m_activeBodyIds;
	hkArray<unsigned char,hkContainerHeapAllocator> m_bodyIdToCellIndexMap;
	hkArray<hknpBodyManager::ScheduledBodyChange,hkContainerHeapAllocator> m_scheduledBodyChanges;
	hkArray<unsigned int,hkContainerHeapAllocator> m_scheduledBodyChangeIndices;
	hkArray<hknpBodyId,hkContainerHeapAllocator> m_bodiesToAddAsActive;
	hkArray<hknpBodyId,hkContainerHeapAllocator> m_bodiesToAddAsInactive;
};
class hknpConstraintManager
{
public:
	hknpWorld* m_world;
	hknpConstraint* m_constraintBuffer;
	unsigned int m_capacity;
	hkBool m_constraintBufferIsUserOwned;
	hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> m_firstDestroyedConstraintId;
	hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> m_firstFreeConstraintId;
	unsigned int m_numAllocatedConstraints;
	unsigned int m_numDestroyedConstraints;
	hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> m_peakConstraintId;
};
struct hknpMotionId : public hkHandle<unsigned int,2147483647,hknpMotionIdBaseDiscriminant>
{
	hknpMotionId() {}
	explicit hknpMotionId(int value) : hkHandle<unsigned int,2147483647,hknpMotionIdBaseDiscriminant>(value) {}
	hknpMotionId(const hkHandle<unsigned int,2147483647,hknpMotionIdBaseDiscriminant>& handle) : hkHandle<unsigned int,2147483647,hknpMotionIdBaseDiscriminant>(handle) {}
};
class hknpMotionManager
{
public:
	struct CellData;
	hknpBodyManager* m_bodyManager;
	hkArray<hknpMotion,hkContainerHeapAllocator> m_motions;
	hkBool m_motionBufferIsUserOwned;
	hknpMotionId m_firstFreeMotionId;
	hknpMotionId m_firstMarkedMotionId;
	unsigned int m_numAllocatedMotions;
	unsigned int m_numMarkedMotions;
	unsigned int m_peakMotionIndex;
	hkArray<hknpMotionManager::CellData,hkContainerHeapAllocator> m_activeMotionGrid;
	hkBool m_isLocked;
};
class hknpShapeManager
{
public:
	struct MutableShapeInfo;
	hkArray<hknpShapeManager::MutableShapeInfo *,hkContainerHeapAllocator> m_mutableShapeInfos;
	hkArray<hknpShapeManager::MutableShapeInfo *,hkContainerHeapAllocator> m_freeMutableShapeInfos;
	hkBool m_isAnyShapeMutated;
};
struct _RTL_CRITICAL_SECTION
{
	_RTL_CRITICAL_SECTION_DEBUG* DebugInfo;
	long LockCount;
	long RecursionCount;
	void* OwningThread;
	void* LockSemaphore;
	unsigned __int64 SpinCount;
};
class hkCriticalSection
{
public:
	_RTL_CRITICAL_SECTION m_section;
};
class hknpThreadSafetyCheck
{
public:
	struct State;
	struct State
	{
		unsigned int m_numReaders : 5;
		unsigned int m_numWriters : 3;
		unsigned int m_writerThreadId : 24;
	};
	void acquireWriteAccess();
	void acquireReadAccess();
	void releaseReadAccess();
	void releaseWriteAccess();
	hknpThreadSafetyCheck::State m_state;
	hkCriticalSection m_criticalSection;
	hkBool m_enabled;
};
struct hknpWorldCinfo
{
	enum LeavingBroadPhaseBehavior {};
	enum SimulationType {};
	int m_bodyBufferCapacity;
	hknpBody* m_userBodyBuffer;
	int m_motionBufferCapacity;
	hknpMotion* m_userMotionBuffer;
	int m_constraintBufferCapacity;
	hknpConstraint* m_userConstraintBuffer;
	hkBlockStreamAllocator* m_persistentStreamAllocator;
	hkRefPtr<hknpMaterialLibrary> m_materialLibrary;
	hkRefPtr<hknpMotionPropertiesLibrary> m_motionPropertiesLibrary;
	hkRefPtr<hknpBodyQualityLibrary> m_qualityLibrary;
	hkEnum<hknpWorldCinfo::SimulationType,unsigned char> m_simulationType;
	int m_numSplitterCells;
	hkVector4f m_gravity;
	hkBool m_enableContactCaching;
	hkBool m_mergeEventsBeforeDispatch;
	hkEnum<hknpWorldCinfo::LeavingBroadPhaseBehavior,unsigned char> m_leavingBroadPhaseBehavior;
	hkAabb m_broadPhaseAabb;
	hkRefPtr<hknpBroadPhaseConfig> m_broadPhaseConfig;
	hkRefPtr<hknpCollisionFilter> m_collisionFilter;
	hkRefPtr<hknpShapeTagCodec> m_shapeTagCodec;
	float m_collisionTolerance;
	float m_relativeCollisionAccuracy;
	hkBool m_enableWeldingForDefaultObjects;
	hkBool m_enableWeldingForCriticalObjects;
	float m_solverTau;
	float m_solverDamp;
	int m_solverIterations;
	int m_solverMicrosteps;
	float m_defaultSolverTimestep;
	float m_maxApproachSpeedForHighQualitySolver;
	hkBool m_enableDeactivation;
	hkBool m_deleteCachesOnDeactivation;
	int m_largeIslandSize;
	hkBool m_enableSolverDynamicScheduling;
	hknpContactSolverType::Enum m_contactSolverType;
	float m_unitScale;
	hkBool m_applyUnitScaleToStaticConstants;
};
template<> class hkPtrAndInt<hkSlot,unsigned int,3>
{
public:
	unsigned __int64 m_ptrAndInt;
};
struct hkSlot
{
	virtual ~hkSlot();
	hkPtrAndInt<hkSlot,unsigned int,3> m_next;
	void* m_object;
};
template<> struct hkSignal1<hknpWorld *> : public hkSignal
{
};
template<> struct hkSignal2<hknpWorld *,hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> > : public hkSignal
{
};
template<> struct hkSignal2<hknpWorld *,hkVector4f const &> : public hkSignal
{
};
template<> struct hkSignal2<hknpWorld *,hknpBodyId> : public hkSignal
{
};
template<> struct hkSignal2<hknpWorld *,hknpBodyManager *> : public hkSignal
{
};
template<> struct hkSignal2<hknpWorld *,hknpConstraint *> : public hkSignal
{
};
template<> struct hkSignal2<hknpWorld *,hknpConstraintManager *> : public hkSignal
{
};
template<> struct hkSignal2<hknpWorld *,hknpMotionId> : public hkSignal
{
};
template<> struct hkSignal2<hknpWorld *,hknpMotionManager *> : public hkSignal
{
};
template<> struct hkSignal2<hknpWorld *,hknpSolverData *> : public hkSignal
{
};
template<> struct hkSignal2<hknpWorld *,hknpStepInput const &> : public hkSignal
{
};
template<> struct hkSignal3<hknpWorld *,hknpBodyCinfo const *,hknpBodyId> : public hkSignal
{
};
template<> struct hkSignal3<hknpWorld *,hknpBodyId,bool> : public hkSignal
{
};
template<> struct hkSignal3<hknpWorld *,hknpBodyId,hkRefPtr<hknpShape const > &> : public hkSignal
{
};
template<> struct hkSignal3<hknpWorld *,hknpBodyId,hknpBodyId> : public hkSignal
{
};
template<> struct hkSignal3<hknpWorld *,hknpBodyId,hknpMotionId> : public hkSignal
{
};
template<> struct hkSignal3<hknpWorld *,hknpConstraintCinfo const *,hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> > : public hkSignal
{
};
template<> struct hkSignal3<hknpWorld *,hknpMotionCinfo const *,hknpMotionId> : public hkSignal
{
};
struct hknpWorldSignals
{
	struct BodyAddedSignal;
	struct BodyAttachToCompoundSignal;
	struct BodyBufferChangedSignal;
	struct BodyBufferFullSignal;
	struct BodyChangedSignal;
	struct BodyCreatedSignal;
	struct BodyDestroyedSignal;
	struct BodyDetachToCompoundSignal;
	struct BodyRemovedSignal;
	struct BodyShapeSetSignal;
	struct BodySwitchStaticDynamicSignal;
	struct ConstraintBufferChangedSignal;
	struct ConstraintBufferFullSignal;
	struct ConstraintCreatedSignal;
	struct ConstraintDestroyedSignal;
	struct ConstraintDisabledSignal;
	struct ConstraintEnabledSignal;
	struct ImmediateConstraintAddedSignal;
	struct MotionBufferChangedSignal;
	struct MotionBufferFullSignal;
	struct MotionCreatedSignal;
	struct MotionDestroyedSignal;
	struct PostCollideSignal;
	struct PostSolveSignal;
	struct PreCollideSignal;
	struct PreSolveSignal;
	struct StaticBodyMovedSignal;
	struct WorldDestroyedSignal;
	struct WorldShiftedSignal;
	struct WorldDestroyedSignal : public hkSignal1<hknpWorld *>
	{
	};
	struct WorldShiftedSignal : public hkSignal2<hknpWorld *,hkVector4f const &>
	{
	};
	struct BodyBufferFullSignal : public hkSignal2<hknpWorld *,hknpBodyManager *>
	{
	};
	struct BodyBufferChangedSignal : public hkSignal2<hknpWorld *,hknpBodyManager *>
	{
	};
	struct BodyCreatedSignal : public hkSignal3<hknpWorld *,hknpBodyCinfo const *,hknpBodyId>
	{
	};
	struct BodyAddedSignal : public hkSignal2<hknpWorld *,hknpBodyId>
	{
	};
	struct BodyRemovedSignal : public hkSignal2<hknpWorld *,hknpBodyId>
	{
	};
	struct BodyDestroyedSignal : public hkSignal2<hknpWorld *,hknpBodyId>
	{
	};
	struct MotionBufferFullSignal : public hkSignal2<hknpWorld *,hknpMotionManager *>
	{
	};
	struct MotionBufferChangedSignal : public hkSignal2<hknpWorld *,hknpMotionManager *>
	{
	};
	struct MotionCreatedSignal : public hkSignal3<hknpWorld *,hknpMotionCinfo const *,hknpMotionId>
	{
	};
	struct MotionDestroyedSignal : public hkSignal2<hknpWorld *,hknpMotionId>
	{
	};
	struct StaticBodyMovedSignal : public hkSignal2<hknpWorld *,hknpBodyId>
	{
	};
	struct BodySwitchStaticDynamicSignal : public hkSignal3<hknpWorld *,hknpBodyId,bool>
	{
	};
	struct BodyAttachToCompoundSignal : public hkSignal3<hknpWorld *,hknpBodyId,hknpBodyId>
	{
	};
	struct BodyDetachToCompoundSignal : public hkSignal3<hknpWorld *,hknpBodyId,hknpMotionId>
	{
	};
	struct BodyShapeSetSignal : public hkSignal3<hknpWorld *,hknpBodyId,hkRefPtr<hknpShape const > &>
	{
	};
	struct BodyChangedSignal : public hkSignal2<hknpWorld *,hknpBodyId>
	{
	};
	struct ConstraintBufferFullSignal : public hkSignal2<hknpWorld *,hknpConstraintManager *>
	{
	};
	struct ConstraintBufferChangedSignal : public hkSignal2<hknpWorld *,hknpConstraintManager *>
	{
	};
	struct ConstraintCreatedSignal : public hkSignal3<hknpWorld *,hknpConstraintCinfo const *,hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> >
	{
	};
	struct ConstraintDestroyedSignal : public hkSignal2<hknpWorld *,hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> >
	{
	};
	struct ConstraintEnabledSignal : public hkSignal2<hknpWorld *,hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> >
	{
	};
	struct ConstraintDisabledSignal : public hkSignal2<hknpWorld *,hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> >
	{
	};
	struct ImmediateConstraintAddedSignal : public hkSignal2<hknpWorld *,hknpConstraint *>
	{
	};
	struct PreCollideSignal : public hkSignal2<hknpWorld *,hknpStepInput const &>
	{
	};
	struct PostCollideSignal : public hkSignal2<hknpWorld *,hknpSolverData *>
	{
	};
	struct PreSolveSignal : public hkSignal2<hknpWorld *,hknpSolverData *>
	{
	};
	struct PostSolveSignal : public hkSignal1<hknpWorld *>
	{
	};
	hknpWorldSignals::WorldDestroyedSignal m_worldDestroyed;
	hknpWorldSignals::WorldShiftedSignal m_worldShifted;
	hknpWorldSignals::BodyBufferFullSignal m_bodyBufferFull;
	hknpWorldSignals::BodyBufferChangedSignal m_bodyBufferChanged;
	hknpWorldSignals::BodyCreatedSignal m_bodyCreated;
	hknpWorldSignals::BodyAddedSignal m_bodyAdded;
	hknpWorldSignals::BodyRemovedSignal m_bodyRemoved;
	hknpWorldSignals::BodyDestroyedSignal m_bodyDestroyed;
	hknpWorldSignals::MotionBufferFullSignal m_motionBufferFull;
	hknpWorldSignals::MotionBufferChangedSignal m_motionBufferChanged;
	hknpWorldSignals::MotionCreatedSignal m_motionCreated;
	hknpWorldSignals::MotionDestroyedSignal m_motionDestroyed;
	hknpWorldSignals::StaticBodyMovedSignal m_staticBodyMoved;
	hknpWorldSignals::BodySwitchStaticDynamicSignal m_bodySwitchStaticDynamic;
	hknpWorldSignals::BodyAttachToCompoundSignal m_bodyAttached;
	hknpWorldSignals::BodyDetachToCompoundSignal m_bodyDetached;
	hknpWorldSignals::BodyShapeSetSignal m_bodyShapeChanged;
	hknpWorldSignals::BodyChangedSignal m_bodyChanged;
	hknpWorldSignals::ConstraintBufferFullSignal m_constraintBufferFull;
	hknpWorldSignals::ConstraintBufferChangedSignal m_constraintBufferChanged;
	hknpWorldSignals::ConstraintCreatedSignal m_constraintCreated;
	hknpWorldSignals::ConstraintDestroyedSignal m_constraintDestroyed;
	hknpWorldSignals::ConstraintEnabledSignal m_constraintEnabled;
	hknpWorldSignals::ConstraintDisabledSignal m_constraintDisabled;
	hknpWorldSignals::ImmediateConstraintAddedSignal m_immediateConstraintAdded;
	hknpWorldSignals::PreCollideSignal m_preCollide;
	hknpWorldSignals::PostCollideSignal m_postCollide;
	hknpWorldSignals::PreSolveSignal m_preSolve;
	hknpWorldSignals::PostSolveSignal m_postSolve;
};
class hknpWorld : public hkReferencedObject
{
public:
	enum SimulationStage {};
	void forceBodyPairCollisions(hknpBodyIdPair * srcPairs, int numSrcPairs);
	hknpBodyManager m_bodyManager;
	hknpMotionManager m_motionManager;
	hknpConstraintManager m_constraintManager;
	hknpModifierManager* m_modifierManager;
	hkRefPtr<hkBlockStreamAllocator> m_persistentStreamAllocator;
	hkBlockStreamAllocator* m_stepLocalStreamAllocator;
	hknpSimulation* m_simulation;
	hknpSpaceSplitter* m_spaceSplitter;
	hknpBroadPhase* m_broadPhase;
	hkIntSpaceUtil m_intSpaceUtil;
	hkSimdFloat32 m_collisionTolerance;
	hknpCollisionCacheManager* m_collisionCacheManager;
	hknpCollisionDispatcher* m_collisionDispatcher;
	hknpCollisionQueryDispatcherBase* m_collisionQueryDispatcher;
	hkBool m_contactCachingEnabled;
	hkBlockStream<char> m_lastFrameContactData;
	hknpContactSolverType::Enum m_contactSolverType;
	hknpContactConstraintSolver* m_contactSolver;
	hknpConstraintAtomSolver* m_constraintAtomSolver;
	hknpSolverInfo m_solverInfo;
	hkBool m_enableSolverDynamicScheduling;
	hkArray<hknpSolverVelocity,hkContainerHeapAllocator> m_solverVelocities;
	hkArray<hknpSolverSumVelocity,hkContainerHeapAllocator> m_solverSumVelocities;
	hkBool m_deactivationEnabled;
	hknpDeactivationManager* m_deactivationManager;
	hkBool m_deleteCachesOnDeactivation;
	hknpWorldSignals m_signals;
	hkPrimaryCommandDispatcher* m_commandDispatcher;
	hkRefPtr<hkSecondaryCommandDispatcher> m_traceDispatcher;
	unsigned __int64 m_userData;
	hkVector4f m_gravity;
	hkRefPtr<hkReferencedObject> m_defaultModifierSet;
	hkRefPtr<hknpMaterialLibrary> m_materialLibrary;
	hkRefPtr<hknpMotionPropertiesLibrary> m_motionPropertiesLibrary;
	hkRefPtr<hknpBodyQualityLibrary> m_qualityLibrary;
	hkBitField m_dirtyMaterials;
	hkBitField m_dirtyQualities;
	hknpShapeManager m_shapeManager;
	hkRefPtr<hknpShapeTagCodec> m_shapeTagCodec;
	hknpNullShapeTagCodec* m_nullShapeTagCodec;
	hkRefPtr<hknpEventDispatcher> m_eventDispatcher;
	hkRefPtr<hknpInternalCommandProcessor> m_internalPhysicsCommandDispatcher;
	hkBool m_consistencyChecksEnabled;
	hknpPostCollideTask* m_postCollideTask;
	hknpPostSolveTask* m_postSolveTask;
	hkEnum<hknpWorld::SimulationStage,unsigned int> m_simulationStage;
	hknpSimulationContext* m_simulationContext;
	hknpActionManager* m_actionManager;
	hkEnum<hknpWorldCinfo::SimulationType,unsigned char> m_simulationType;
	hkBool m_mergeEventsBeforeDispatch;
	hkEnum<hknpWorldCinfo::LeavingBroadPhaseBehavior,unsigned char> m_leavingBroadPhaseBehavior;
	hknpThreadSafetyCheck m_threadSafetyCheck;
};
struct hknpMotionPropertiesId : public hkHandle<unsigned short,65535,hknpMotionPropertiesIdBaseDiscriminant>
{
	hknpMotionPropertiesId() {}
	explicit hknpMotionPropertiesId(int value) : hkHandle<unsigned short,65535,hknpMotionPropertiesIdBaseDiscriminant>(value) {}
	hknpMotionPropertiesId(const hkHandle<unsigned short,65535,hknpMotionPropertiesIdBaseDiscriminant>& handle) : hkHandle<unsigned short,65535,hknpMotionPropertiesIdBaseDiscriminant>(handle) {}
};
struct hknpMotionIdBaseDiscriminant
{
};
class hknpShape : public hkReferencedObject
{
public:
	struct BuildSurfaceGeometryConfig;
	struct GetShapeKeysConfig;
	struct MassConfig;
	struct SdfContactPoint;
	struct SdfQuery;
	enum FlagsEnum {};
	hkFlags<hknpShape::FlagsEnum,unsigned short> m_flags;
	unsigned char m_numShapeKeyBits;
	hkEnum<hknpCollisionDispatchType::Enum,unsigned char> m_dispatchType;
	float m_convexRadius;
	unsigned __int64 m_userData;
	hkRefCountedProperties* m_properties;
	unsigned char pad_0028[0x8];
};
struct hknpBodyIdBaseDiscriminant
{
};
struct hknpMaterialIdBaseDiscriminant
{
};
struct hknpBodyQualityIdBaseDiscriminant
{
};
struct hknpMotionPropertiesIdBaseDiscriminant
{
};
class hkpConstraintData : public hkReferencedObject
{
public:
	enum ConstraintType {};
	unsigned __int64 m_userData;
};
class hknpConstraint
{
public:
	enum FlagsEnum {};
	hknpBodyId m_bodyIdA;
	hknpBodyId m_bodyIdB;
	hkRefPtr<hkpConstraintData> m_data;
	hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> m_id;
	hkHandle<unsigned short,65535,hknpImmediateConstraintIdDiscriminant> m_immediateId;
	hkFlags<hknpConstraint::FlagsEnum,unsigned char> m_flags;
	hkEnum<hkpConstraintData::ConstraintType,unsigned char> m_type;
	const hkpConstraintAtom* m_atoms;
	unsigned short m_sizeOfAtoms;
	unsigned short m_sizeOfSchemas;
	unsigned char m_numSolverResults;
	unsigned char m_numSolverElemTemps;
	unsigned short m_runtimeSize;
	hkpConstraintRuntime* m_runtime;
	unsigned __int64 m_userData;
};
class hknpModifierManager
{
public:
	struct ModifierEntries;
	struct ModifierEntry;
	struct ModifierEntry
	{
		hknpCollisionFlags m_enablingFlags;
		hknpModifier* m_modifier;
	};
	struct ModifierEntries
	{
		int m_allEnablingFlags;
		int m_numModifiers;
		hknpModifierManager::ModifierEntry m_entries[8];
	};
	hknpModifierManager::ModifierEntries m_modifiersPerFunction[10];
	hknpWeldingModifier* m_neighborWeldingModifier;
	hknpWeldingModifier* m_motionWeldingModifier;
	hknpWeldingModifier* m_triangleWeldingModifier;
	hknpConstraintSolver* m_constraintSolvers[8];
	hknpCollisionDetector* m_collisionDetectors[8];
	hkRefPtr<hknpCollisionFilter> m_collisionFilter;
	hknpCollisionFlags m_globalBodyFlags;
	unsigned char m_globalBodyFlagCounts[32];
};
class hknpCollisionFilter : public hkReferencedObject
{
public:
    virtual int filterBodyPairs(const hknpWorld&, hknpBodyIdPair*, int) = 0;
	enum Type {};
	hkEnum<hknpCollisionFilter::Type,unsigned char> m_type;
};
namespace hkBlockStreamBase {
	class Range
	{
	public:
		hkBlockStreamBase::Block* m_startBlock;
		unsigned short m_startByteLocation;
		unsigned short m_startBlockNumElements;
		int m_numElements;
	};
}
template<> class hkBlockStream<hknpCollisionCache> : public hkBlockStreamBase::Stream
{
public:
};
class hknpCollisionCacheStream : public hkBlockStream<hknpCollisionCache>
{
public:
};
template<> class hknpGrid<hkBlockStreamBase::Range>
{
public:
	hkArray<hkBlockStreamBase::Range,hkContainerHeapAllocator> m_entries;
};
class hknpCollisionCacheManager
{
public:
	hknpCollisionCacheStream m_cacheStream;
	hknpCollisionCacheStream m_childCacheStream;
	hknpCollisionCacheStream m_mergeCacheStream;
	hknpCollisionCacheStream m_mergeChildCacheStream;
	hknpCollisionCacheStream m_newCacheStream;
	hknpCollisionCacheStream m_newChildCacheStream;
	hknpCollisionCacheStream m_inactiveCacheStream;
	hknpCollisionCacheStream m_inactiveChildCacheStream;
	hknpCollisionCacheStream m_newUserCacheStream;
	hknpCollisionCacheStream m_newUserChildCacheStream;
	hknpCollisionCacheStream m_crossGridCacheStream;
	hknpCollisionCacheStream m_crossGridChildCacheStream;
	hkArray<hknpBodyIdPair,hkContainerHeapAllocator> m_forcedNewBodyPairs;
	hknpGrid<hkBlockStreamBase::Range> m_cacheGrid;
	hknpGrid<hkBlockStreamBase::Range> m_mergeCacheGrid;
	hknpGrid<hkBlockStreamBase::Range> m_inactiveCacheGrid;
};
struct hknpBodyIdPair
{
	hknpBodyId m_bodyA;
	hknpBodyId m_bodyB;
};
struct hknpBodyCinfo
{
	const hknpShape* m_shape;
	hknpBodyId m_reservedBodyId;
	hknpMotionId m_motionId;
	hknpBodyQualityId m_qualityId;
	hknpMaterialId m_materialId;
	unsigned int m_collisionFilterInfo;
	hknpCollisionFlags m_flags;
	float m_collisionLookAheadDistance;
	hkStringPtr m_name;
	unsigned __int64 m_userData;
	hkVector4f m_position;
	hkQuaternionf m_orientation;
	hkFlags<hknpBody::SpuFlagsEnum,unsigned char> m_spuFlags;
	hkRefPtr<hkLocalFrame> m_localFrame;
};
struct hknpMotionCinfo
{
	hknpMotionPropertiesId m_motionPropertiesId;
	hkBool m_enableDeactivation;
	float m_inverseMass;
	float m_massFactor;
	float m_maxLinearAccelerationDistancePerStep;
	float m_maxRotationToPreventTunneling;
	hkVector4f m_inverseInertiaLocal;
	hkVector4f m_centerOfMassWorld;
	hkQuaternionf m_orientation;
	hkVector4f m_linearVelocity;
	hkVector4f m_angularVelocity;
};
class hknpConstraintCinfo
{
public:
	hkRefPtr<hkpConstraintData> m_constraintData;
	hknpBodyId m_bodyA;
	hknpBodyId m_bodyB;
	hkFlags<hknpConstraint::FlagsEnum,unsigned char> m_flags;
};
namespace hkBlockStreamBase {
	class Writer
	{
	public:
		hkBlockStreamBase::Stream* m_blockStream;
		hkBlockStreamBase::Block* m_currentBlock;
		int m_currentByteLocation;
		int m_currentBlockNumElems;
		hkThreadLocalBlockStreamAllocator* m_tlAllocator;
		hkBool m_finalized;
		int m_accessSize;
	};
}
template<> class hkBlockStream<unsigned char> : public hkBlockStreamBase::Stream
{
public:
	class Writer;
	class Writer : public hkBlockStreamBase::Writer
	{
	public:
	};
};
namespace hkBlockStreamBase {
	class LinkedRange : public hkBlockStreamBase::Range
	{
	public:
		hkBlockStreamBase::LinkedRange* m_next;
		unsigned char pad_0018[0x8];
	};
}
class hknpCsJacRange : public hkBlockStreamBase::LinkedRange
{
public:
	unsigned char m_solverId;
	unsigned char pad_0021[0xf];
};
class hknpCsJacAndTempsRange : public hknpCsJacRange
{
public:
	hkBlockStreamBase::Range m_tempsRange;
};
class hknpCsAtomJacRange : public hknpCsJacAndTempsRange
{
public:
};
template<> class hknpGrid<hknpCsAtomJacRange>
{
public:
	hkArray<hknpCsAtomJacRange,hkContainerHeapAllocator> m_entries;
};
class hknpCsAtomJacGrid : public hknpGrid<hknpCsAtomJacRange>
{
public:
};
class hknpCsContactJacWriter : public hkBlockStream<unsigned char>::Writer
{
public:
	struct SolveStateInfo;
	struct SolveStateInfo
	{
		int totalBytes;
		int maxNumPoints;
	};
	hknpCsContactJacWriter::SolveStateInfo m_solveStateInfo;
};
class hknpCsContactJacRange : public hknpCsJacAndTempsRange
{
public:
	hknpCsContactJacWriter::SolveStateInfo m_solveStateInfo;
	unsigned char pad_0048[0x8];
};
template<> class hknpGrid<hknpCsContactJacRange>
{
public:
	hkArray<hknpCsContactJacRange,hkContainerHeapAllocator> m_entries;
};
class hknpCsContactJacGrid : public hknpGrid<hknpCsContactJacRange>
{
public:
};
class hknpSolverData : public hkBaseObject
{
public:
	struct SimpleMaterial;
	struct ThreadData;
	unsigned char pad_0008[0x8];
	hknpCsContactJacGrid m_jacMovingGrid;
	hknpCsContactJacGrid m_jacFixedGrid;
	hknpCsAtomJacGrid m_jacConstraintsGrid;
	hkBlockStream<unsigned char> m_contactSolverTempsStream;
	hkArray<hknpSolverData::ThreadData,hkContainerHeapAllocator> m_threadData;
	hknpSimulationContext* m_simulationContext;
	unsigned char pad_0158[0x8];
};
struct hkl_WriteCheck
{
    hknpThreadSafetyCheck* m_check;
    hkl_WriteCheck(hknpThreadSafetyCheck* check) : m_check(check) { m_check->acquireWriteAccess(); }
    ~hkl_WriteCheck() throw() { m_check->releaseWriteAccess(); }
};
struct hkl_ReadCheck
{
    hknpThreadSafetyCheck* m_check;
    hkl_ReadCheck(hknpThreadSafetyCheck* check) : m_check(check) { m_check->acquireReadAccess(); }
    ~hkl_ReadCheck() throw() { m_check->releaseReadAccess(); }
};
void hknpWorld::forceBodyPairCollisions(hknpBodyIdPair* srcPairs, int numSrcPairs) throw()
{
    hkl_WriteCheck writeCheck(&m_threadSafetyCheck);
    {
        hkl_ReadCheck readCheck(&m_threadSafetyCheck);
    }
    hkArray<hknpBodyIdPair,hkContainerHeapAllocator>& dst = m_collisionCacheManager->m_forcedNewBodyPairs;
    int oldSize = dst.getSize();
    dst.reserve(oldSize + numSrcPairs);
    for (int i = 0; i < numSrcPairs; i++)
    {
        hknpBody* bodyA;
        hknpBodyId idA = srcPairs[i].m_bodyA;
        {
            hkl_ReadCheck readCheck(&m_threadSafetyCheck);
            bodyA = &m_bodyManager.m_bodies[(int)idA.value()];
        }
        hknpBody* bodyB;
        hknpBodyId idB = srcPairs[i].m_bodyB;
        {
            hkl_ReadCheck readCheck(&m_threadSafetyCheck);
            bodyB = &m_bodyManager.m_bodies[(int)idB.value()];
        }
        if ((int)(bodyA->m_broadPhaseId + 1) != 0 && (int)(bodyB->m_broadPhaseId + 1) != 0
            && bodyA->m_id.value() != 0 && bodyB->m_id.value() != 0)
        {
            hknpBodyIdPair* p = dst.begin() + dst.getSize();
            p->m_bodyA = srcPairs[i].m_bodyA;
            p->m_bodyB = srcPairs[i].m_bodyB;
            dst.setSizeUnchecked(dst.getSize() + 1);
        }
    }
    int numNew = dst.getSize() - oldSize;
    hknpCollisionFilter* filter;
    {
        hkl_ReadCheck readCheck(&m_threadSafetyCheck);
        filter = m_modifierManager->m_collisionFilter;
    }
    if (filter && numNew > 0)
    {
        {
            hkl_ReadCheck readCheck(&m_threadSafetyCheck);
            filter = m_modifierManager->m_collisionFilter;
        }
        int n = filter->filterBodyPairs(*this, &dst[oldSize], numNew);
        if (n < numNew)
        {
            dst.setSize(oldSize + n);
        }
    }
}
}   // namespace ns_hknpWorld_forceBodyPairCollisions
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1414b7050  Havok/physics/physics/dynamics/world/hknpWorldBodyCommands.cpp:27
namespace ns_hknpWorld_updateBodyAabbOfAcceleratedMotion {
struct hknpBodyId {
    uint32_t value;
};


struct hknpBody {
    uint8_t pad00[0x64];
    int32_t nextBodyId;
    uint8_t pad68[0x0a];
    uint8_t qualityIndex;
    uint8_t pad73[0x1d];
};

class hknpBodyQualityLibrary;
struct hknpWorld {
    uint8_t pad00[0x20];
    hknpBody* bodies;
    uint8_t pad28[0x158];
    uint8_t field180;
    uint8_t pad181[0x5f];
    uint8_t field1e0;
    uint8_t pad1e1[0x14f];
    uint8_t field330;
    uint8_t pad331[0x2a7];
    hknpBodyQualityLibrary* qualityTable;
    uint8_t pad5e0[0xb0];
    uint8_t field690;
    uint8_t pad691[0x14f];
};

void hknpThreadSafetyCheck_acquireReadAccess(void* state, int32_t index, void* arg);
void hknpThreadSafetyCheck_releaseReadAccess(void* state);
void hknpMotionUtil_calcSweptBodyAabb(hknpBody* body, hknpMotion const* motion, void* quality, void* tolerance, void* solverInfo, void* intSpaceUtil);

// src: PC_PDB_2019 0x1414b7050
void hknpWorld_updateBodyAabbOfAcceleratedMotion(hknpWorld* world, hknpBodyId bodyId, hknpMotion const& motion)
{
    hknpThreadSafetyCheck_acquireReadAccess(&world->field690, (int32_t)bodyId.value, (void*)&motion);
    void* qualityTable = world->qualityTable;
    hknpThreadSafetyCheck_releaseReadAccess(&world->field690);

    int32_t current = (int32_t)bodyId.value;
    do {
        hknpBody* body = &world->bodies[current];
        hknpMotionUtil_calcSweptBodyAabb(body, &motion, (uint8_t*)qualityTable + ((uint64_t)body->qualityIndex + 2) * 16,
                      &world->field1e0, &world->field330, &world->field180);
        current = body->nextBodyId;
    } while (current != (int32_t)bodyId.value);
}
}   // namespace ns_hknpWorld_updateBodyAabbOfAcceleratedMotion

// @f4 0x1414b7110  Havok/physics/physics/dynamics/world/hknpWorldBodyCommands.cpp:44
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpWorld_expandBodyAabb {
#define HK_DISABLE_MATH_CONSTRUCTORS

extern const hkVector4f hkIntSpaceUtil_s_aabb16Max; // s_aabb16Max

struct hknpBodyIdBaseDiscriminant;


struct hknpBodyManager
{
    unsigned char unknown000[0x10];
    hkArray<hknpBody, hkContainerHeapAllocator> m_bodies;
};

// src: Havok 2014.1.0 SDK, hkIntSpaceUtil.inl
class hkIntSpaceUtil
{
public:
    void convertAabb(const hkAabb& aabbF, hkAabb16& aabbOut) const
    {
        hkVector4f mi;
        mi.setAdd(m_bitOffsetLow, aabbF.m_min);
        hkVector4f ma;
        ma.setAdd(m_bitOffsetHigh, aabbF.m_max);

        mi.mul(m_bitScale);
        ma.mul(m_bitScale);

        hkVector4f minVal;
        minVal.setZero();
        hkVector4f maxVal;
        maxVal.m_quad = hkIntSpaceUtil_s_aabb16Max.m_quad;

        mi.setMax(minVal, mi);
        ma.setMax(minVal, ma);
        mi.setMin(maxVal, mi);
        ma.setMin(maxVal, ma);

        hkIntVector imi;
        imi.setConvertF32toS32(mi);
        hkIntVector ima;
        ima.setConvertF32toS32(ma);

        ((hkIntVector&)aabbOut).setConvertU32ToU16(imi, ima);
    }

    hkVector4f m_bitOffsetLow;
    hkVector4f m_bitOffsetHigh;
    hkVector4f m_bitScale;
    hkVector4f m_bitScaleInv;
    hkAabb m_aabb;
};

class hknpWorld
{
public:
    void getBodyAabb(hknpBodyId bodyId, hkAabb& aabbOut) const;

    unsigned char unknown000[0x10];
    hknpBodyManager m_bodyManager;
    unsigned char unknown038[0x180 - 0x10 - sizeof(hknpBodyManager)];
    hkIntSpaceUtil m_intSpaceUtil;
};

// src: PC_PDB_2019 0x1414b7110
void hknpWorld_expandBodyAabb(hknpWorld* world, hknpBodyId bodyId, const hkVector4f& direction)
{
    hknpBodyId currentId = bodyId;
    do
    {
        hkAabb aabb;
        world->getBodyAabb(currentId, aabb);
        hknpBody& body = world->m_bodyManager.m_bodies[currentId.value()];
        hkAabb expanded;
        expanded.m_max.setAdd(aabb.m_max, direction);
        expanded.m_min.setAdd(aabb.m_min, direction);
        expanded.m_max.setMax(expanded.m_max, aabb.m_max);
        expanded.m_min.setMin(expanded.m_min, aabb.m_min);
        currentId = body.m_nextAttachedBodyId;
        world->m_intSpaceUtil.convertAabb(expanded, body.m_aabb);
    } while (currentId != bodyId);
}
}   // namespace ns_hknpWorld_expandBodyAabb
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1414b7ad0  Havok/common/base/container/array/hkarray.h:389
namespace ns_hkInplaceArray_hknpBodyId_32_hkContainerHeapAllocator_dtor {
// The heap every buffer's block comes from: an object with a virtual free entry.
class hkMemoryAllocator {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

// Frees the buffer's block and marks the buffer empty.
void hkInplaceArray_hknpBodyId_32_hkContainerHeapAllocator_dtor(ValueBuffer* buffer)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 4;
        hkMemoryAllocator* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkInplaceArray_hknpBodyId_32_hkContainerHeapAllocator_dtor

// @f4 0x1414b7c40  Havok/physics/physics/dynamics/motion/hknpMotion.inl:218
#pragma push_macro("g_vectorfConstants")
namespace ns_hknpMotion_applyAngularImpulse_hknpWorldBodyCommands {
#define g_vectorfConstants g_vectorfConstants_2

class hknpMotion
{
public:
    void _applyAngularImpulse(const hkVector4f& angImpulseWorld);

    hkVector4f m_centerOfMassAndMassFactor;
    hkQuaternionf m_orientation;
    hkHalf m_inverseInertia[4];
    unsigned int m_firstAttachedBodyId;
    unsigned int m_solverId;
    hkHalf m_linearVelocityCage[3];
    hkHalf m_integrationFactor;
    unsigned short m_motionPropertiesId;
    hkHalf m_maxLinearAccelerationDistancePerStep;
    hkHalf m_maxRotationToPreventTunneling;
    unsigned char m_cellIndex;
    unsigned char m_spaceSplitterWeight;
    hkVector4f m_linearVelocity;
    hkVector4f m_angularVelocity;
    hkVector4f m_previousStepLinearVelocity;
    hkVector4f m_previousStepAngularVelocity;
};

// src: PC_PDB_2019 0x14174eeb0
void hknpMotion::_applyAngularImpulse(const hkVector4f& angImpulseWorld)
{
    hkVector4f invInertia;
    invInertia.load<4>(m_inverseInertia);

    hkVector4f localImpulse;
    localImpulse._setRotatedInverseDir(m_orientation, angImpulseWorld);
    localImpulse.mul(invInertia);
    m_angularVelocity.add(localImpulse);
}
}   // namespace ns_hknpMotion_applyAngularImpulse_hknpWorldBodyCommands
#pragma pop_macro("g_vectorfConstants")

// @f4 0x1414b7d00  Havok/physics/physics/dynamics/motion/hknpMotion.inl:172
namespace ns_hknpMotion_applyPointImpulse_hknpWorldBodyCommands {
extern "C" {
extern const __m128 g_vectorfConstants_18_m128_f32_0;
}

class hknpMotion {
public:
    void _applyPointImpulse(const hkVector4f& impulse, const hkVector4f& position);

    hkVector4f m_centerOfMassAndMassFactor;
    hkQuaternionf m_orientation;
    hkHalf m_inverseInertia[4];
    uint8_t m_pad28[0x18];
    hkVector4f m_linearVelocity;
    hkVector4f m_angularVelocity;
    hkVector4f m_previousStepLinearVelocity;
    hkVector4f m_previousStepAngularVelocity;
};

// src: PC_PDB_2019 0x1414b7d00
void hknpMotion::_applyPointImpulse(const hkVector4f& impulse, const hkVector4f& position) {
    hkVector4f invInertia;
    invInertia.load<4>(m_inverseInertia);

    hkVector4f relPos;
    relPos.setSub(position, m_centerOfMassAndMassFactor);

    hkVector4f angImp;
    angImp.setCross(relPos, impulse);

    hkVector4f q = m_orientation.m_vec;
    hkSimdFloat32 qReal = q.getComponent<3>();
    hkVector4f qImag2;
    qImag2.m_quad = _mm_sub_ps(_mm_mul_ps(qReal.m_real, qReal.m_real), g_vectorfConstants_18_m128_f32_0);

    hkSimdFloat32 dot = q.dot<3>(angImp);
    hkVector4f crossVQ;
    crossVQ.setCross(angImp, q);

    hkVector4f localAngImp;
    localAngImp.setMul(dot, q);
    localAngImp.addMul(qImag2, angImp);
    localAngImp.addMul(crossVQ, qReal);
    localAngImp.add(localAngImp);

    hkSimdFloat32 invMass = invInertia.getComponent<3>();
    hkVector4f newLinVel;
    newLinVel.setAddMul(m_linearVelocity, impulse, invMass);

    hkVector4f newAngVel;
    newAngVel.setAddMul(m_angularVelocity, localAngImp, invInertia);

    newLinVel.zeroComponent<3>();
    newAngVel.zeroComponent<3>();

    m_linearVelocity = newLinVel;
    m_angularVelocity = newAngVel;
}
}   // namespace ns_hknpMotion_applyPointImpulse_hknpWorldBodyCommands

// @f4 0x1414b7df0  Havok/common/base/container/array/hkarray.inl:361
namespace ns_hkArrayBase_hknpBodyManager_ScheduledBodyChange_expandOne {
struct ScheduledBodyChange
{
    uint32_t m_bodyId;
    uint32_t unk04;
    uint32_t m_pendingAddIndex;
};

struct Object
{
    ScheduledBodyChange* data;
    int32_t size;
    uint32_t flags;
};

void hkArrayUtil_reserveMore(void* lockBase, Object* array, uint32_t allocatorTag);

ScheduledBodyChange* hkArrayBase_hknpBodyManager_ScheduledBodyChange_expandOne(Object* array, void* alloc)
{
    if (array->size == (int32_t)(array->flags & 0x3fffffff))
        hkArrayUtil_reserveMore(alloc, array, 0xc);

    int64_t index = array->size;
    ScheduledBodyChange* element = array->data + index;
    ++array->size;
    return element;
}
}   // namespace ns_hkArrayBase_hknpBodyManager_ScheduledBodyChange_expandOne

// @f4 0x1414b7e40  Havok/common/base/types/hkSignalSlots.hxx:124
namespace ns_hkSignal2_hknpWorld_hknpBodyId_fire_hknpWorldBodyCommands {
class hknpWorld;


class hkSlotBase
{
public:
    virtual void Destroy(int mode);
    virtual void matchMethod();
    virtual void Fire(hknpWorld* world, hknpBodyId bodyId);

    uintptr_t m_next;
};

template <class A, class B>
class hkSignal2
{
public:
    void _fire(A p0, B p1);

    uintptr_t m_slots;
};

// src: PC_PDB_2019 0x1414b7e40
template <>
void hkSignal2<hknpWorld*, hknpBodyId>::_fire(hknpWorld* p0, hknpBodyId p1)
{
    m_slots &= ~(uintptr_t)2;
    m_slots |= 1;
    uintptr_t current = m_slots & ~(uintptr_t)3;
    uintptr_t* link = &m_slots;
    while (current)
    {
        hkSlotBase* slot = (hkSlotBase*)current;
        uintptr_t next = slot->m_next & ~(uintptr_t)3;
        if ((*(uint8_t*)&slot->m_next & 3) != 0)
        {
            slot->Destroy(1);
            *link = (*link & 3) | next;
        }
        else
        {
            slot->Fire(p0, p1);
            if ((*(uint8_t*)&slot->m_next & 3) != 0)
            {
                slot->Destroy(1);
                *link = (*link & 3) | next;
            }
            else
            {
                link = &slot->m_next;
            }
        }
        current = next;
    }
    m_slots &= ~(uintptr_t)3;
}
}   // namespace ns_hkSignal2_hknpWorld_hknpBodyId_fire_hknpWorldBodyCommands

// @f4 0x1414b7f20  Havok/common/base/types/hkSignalSlots.hxx:124
namespace ns_hkSignal3_hknpWorld_hknpBodyId_hkRefPtr_hknpShape_fire_hknpWorldBodyCommands {
class hknpWorld;

class hkSlotBase
{
public:
    virtual ~hkSlotBase();
    virtual void matchMethod();
    virtual void fire(hknpWorld* p0, hknpBodyId p1, hkRefPtr<hknpShape const>& p2);

    uintptr_t m_next;   // 0x08 (low bits: flags)
    bool IsFlagged() const { return ((uint32_t)m_next & 3) != 0; }
};

template <class A, class B, class C>
class hkSignal3
{
public:
    void _fire(A p0, B p1, C p2);

    uintptr_t m_slots;      // low bits: flags
};

// src: PC_PDB_2019 0x1414b7f20
template <>
void hkSignal3<hknpWorld*, hknpBodyId, hkRefPtr<hknpShape const>&>::_fire(hknpWorld* p0, hknpBodyId p1, hkRefPtr<hknpShape const>& p2)
{
    m_slots = (m_slots & ~(uintptr_t)2) | 1;
    uintptr_t* link = &m_slots;
    hkSlotBase* slot = (hkSlotBase*)(m_slots & ~(uintptr_t)3);
    while (slot)
    {
        hkSlotBase* next = (hkSlotBase*)(slot->m_next & ~(uintptr_t)3);
        if (slot->IsFlagged())
        {
            delete slot;
            *link = (*link & 3) | (uintptr_t)next;
        }
        else
        {
            slot->fire(p0, p1, p2);
            if (slot->IsFlagged())
            {
                delete slot;
                *link = (*link & 3) | (uintptr_t)next;
            }
            else
            {
                link = &slot->m_next;
            }
        }
        slot = next;
    }
    m_slots &= ~(uintptr_t)3;
}
}   // namespace ns_hkSignal3_hknpWorld_hknpBodyId_hkRefPtr_hknpShape_fire_hknpWorldBodyCommands

// @f4 0x1414b8000  Havok/common/base/types/hkSignalSlots.hxx:124
namespace ns_hkSignal3_hknpWorld_hknpBodyId_bool_fire_hknpWorldBodyCommands {
class hknpWorld;

class hkSlotBase
{
public:
    virtual ~hkSlotBase();
    virtual void matchMethod();
    virtual void fire(hknpWorld* p0, hknpBodyId p1, bool p2);

    union
    {
        uintptr_t m_next;   // 0x08 (low bits: flags)
        uint8_t m_nextFlags;
    };
    bool IsFlagged() const { return (m_nextFlags & 3) != 0; }
};

template <class A, class B, class C>
class hkSignal3
{
public:
    void _fire(A p0, B p1, C p2);

    uintptr_t m_slots;      // low bits: flags
};

// src: PC_PDB_2019 0x1414b8000
template <>
void hkSignal3<hknpWorld*, hknpBodyId, bool>::_fire(hknpWorld* p0, hknpBodyId p1, bool p2)
{
    m_slots = (m_slots & ~(uintptr_t)2) | 1;
    uintptr_t* link = &m_slots;
    hkSlotBase* slot = (hkSlotBase*)(m_slots & ~(uintptr_t)3);
    while (slot)
    {
        hkSlotBase* next = (hkSlotBase*)(slot->m_next & ~(uintptr_t)3);
        if (slot->IsFlagged())
        {
            delete slot;
            *link = (*link & 3) | (uintptr_t)next;
        }
        else
        {
            slot->fire(p0, p1, p2);
            if (slot->IsFlagged())
            {
                delete slot;
                *link = (*link & 3) | (uintptr_t)next;
            }
            else
            {
                link = &slot->m_next;
            }
        }
        slot = next;
    }
    m_slots &= ~(uintptr_t)3;
}
}   // namespace ns_hkSignal3_hknpWorld_hknpBodyId_bool_fire_hknpWorldBodyCommands

// @f4 0x1414b80e0  Havok/physics/physics/dynamics/motion/hknpMotion.inl:167
namespace ns_hknpMotion_getAngularVelocity_hknpWorldBodyCommands {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

struct hkVector4f
{
    __m128 value;
};

struct hknpMotion
{
    uint8_t unknown000[0x10];
    hkVector4f angular;
    uint8_t unknown020[0x30];
    hkVector4f angular2;
};

extern "C" const __m128 g_vectorfConstants_18_m128_f32_0;

void hknpMotion_getAngularVelocity_hknpWorldBodyCommands(const hknpMotion* object, hkVector4f& angVelocityOut)
{
    __m128 angular = object->angular.value;
    __m128 inertia = object->angular2.value;

    __m128 inertiaCross = inertia;
    __m128 angularCross = angular;
    __m128 product = inertia;

    angularCross = _mm_shuffle_ps(angularCross, angular, _MM_SHUFFLE(3, 0, 2, 1));
    product = _mm_mul_ps(product, angular);
    inertiaCross = _mm_shuffle_ps(inertiaCross, inertia, _MM_SHUFFLE(3, 0, 2, 1));

    __m128 sum = product;
    __m128 w = angular;

    angularCross = _mm_mul_ps(angularCross, inertia);
    sum = _mm_shuffle_ps(sum, product, _MM_SHUFFLE(1, 1, 1, 1));
    w = _mm_shuffle_ps(w, angular, _MM_SHUFFLE(3, 3, 3, 3));

    inertiaCross = _mm_mul_ps(inertiaCross, angular);
    inertiaCross = _mm_sub_ps(inertiaCross, angularCross);

    __m128 first = product;
    first = _mm_shuffle_ps(first, product, _MM_SHUFFLE(0, 0, 0, 0));
    product = _mm_shuffle_ps(product, product, _MM_SHUFFLE(2, 2, 2, 2));

    sum = _mm_add_ps(sum, first);

    __m128 wSquared = w;
    wSquared = _mm_mul_ps(wSquared, w);

    inertiaCross = _mm_shuffle_ps(inertiaCross, inertiaCross, _MM_SHUFFLE(3, 0, 2, 1));
    sum = _mm_add_ps(sum, product);

    wSquared = _mm_sub_ps(wSquared, g_vectorfConstants_18_m128_f32_0);
    sum = _mm_mul_ps(sum, angular);
    inertiaCross = _mm_mul_ps(inertiaCross, w);

    wSquared = _mm_mul_ps(wSquared, inertia);
    sum = _mm_add_ps(sum, wSquared);
    sum = _mm_add_ps(sum, inertiaCross);
    sum = _mm_add_ps(sum, sum);

    angVelocityOut.value = sum;
}
}   // namespace ns_hknpMotion_getAngularVelocity_hknpWorldBodyCommands

// @f4 0x1414b8160  Havok/common/base/container/array/hkarray.inl:274
namespace ns_hkArrayBase_pushBack_hknpIslandIdDiscriminant {
// Havok's array base: storage, size and capacity with a "do not deallocate" flag; the allocator is passed
// to every operation that allocates or frees.

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);

    template <class T>
    void _bufFree(T* p, int numElements) { bufFree(p, numElements * int(sizeof(T))); }

    // Allocates room for at least numInOut elements and returns how many fit.
    template <class T>
    T* _bufAlloc(int& numInOut)
    {
        int numBytes = numInOut * int(sizeof(T));
        T* p = bufAlloc(numBytes);
        numInOut = numBytes / int(sizeof(T));
        return p;
    }
};

namespace hkTrait
{
template <bool B>
struct TraitBool
{
    enum
    {
        result = B
    };
};
}


struct hkArrayUtil
{
    // Destroys n elements, last first.
    template <class T>
    static __forceinline void destruct(T* ptr, int numElements)
    {
        for (int i = numElements - 1; i >= 0; --i)
            ptr[i].~T();
    }

    // Copy-constructs n plain-data elements from one value.
    template <class T>
    static __forceinline void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }

    // Copies n plain-data elements.
    template <class T>
    static __forceinline void copy(T* dst, const T* src, int n)
    {
        for (int i = 0; i < n; ++i)
            dst[i] = src[i];
    }

    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
};

template <class T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void _clearAndDeallocate(hkMemoryAllocator& alloc);
    void _pushBack(hkMemoryAllocator& alloc, const T& t);
    void _setSize(hkMemoryAllocator& alloc, int n, const T& fill);

protected:
    hkArrayBase& copyFromArray(hkMemoryAllocator& alloc, const hkArrayBase& a, hkTrait::TraitBool<true>);

public:

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T>
__forceinline void hkArrayBase<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        alloc._bufFree<T>(m_data, getCapacity());
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}

template <class T>
__forceinline void hkArrayBase<T>::_pushBack(hkMemoryAllocator& alloc, const T& t)
{
    if (m_size == getCapacity())
        hkArrayUtil::_reserveMore(alloc, this, int(sizeof(T)));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
    m_size++;
}

template <class T>
__forceinline void hkArrayBase<T>::_setSize(hkMemoryAllocator& alloc, int n, const T& fill)
{
    const int cap = getCapacity();
    if (cap < n)
    {
        int cap2 = 2 * cap;
        int newSize = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newSize, int(sizeof(T)));
    }
    hkArrayUtil::destruct<T>(m_data + n, m_size - n);
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, n - m_size, fill);
    m_size = n;
}

// The container heap allocator's shared instance.
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;


template <class T, class Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    void pushBack(const T& t);
    void clearAndDeallocate();
    T* expandBy(int n);
};

template <class T, class Allocator>
__forceinline void hkArray<T, Allocator>::pushBack(const T& t)
{
    this->_pushBack(Allocator::get(), t);
}

template <class T, class Allocator>
__forceinline void hkArray<T, Allocator>::clearAndDeallocate()
{
    this->_clearAndDeallocate(Allocator::get());
}

template <class T, class Allocator>
__forceinline T* hkArray<T, Allocator>::expandBy(int n)
{
    const int oldSize = this->m_size;
    const int newSize = oldSize + n;
    const int cap = this->getCapacity();
    if (cap < newSize)
    {
        int cap2 = 2 * cap;
        hkArrayUtil::_reserve(Allocator::get(), this, (newSize < cap2) ? cap2 : newSize, int(sizeof(T)));
    }
    this->m_size += n;
    return this->m_data + oldSize;
}


struct hknpIslandIdDiscriminant
{
};

// src: PC_PDB_2019 0x1414b8160
template <>
void hkArrayBase<hkHandle<unsigned short, 0xFFFFu, hknpIslandIdDiscriminant>>::_pushBack(hkMemoryAllocator& alloc, hkHandle<unsigned short, 0xFFFFu, hknpIslandIdDiscriminant> const& t)
{
    if (m_size == getCapacity())
        hkArrayUtil::_reserveMore(alloc, this, int(sizeof(hkHandle<unsigned short, 0xFFFFu, hknpIslandIdDiscriminant>)));
    hkArrayUtil::constructWithCopy<hkHandle<unsigned short, 0xFFFFu, hknpIslandIdDiscriminant>>(m_data + m_size, 1, t);
    m_size++;
}
}   // namespace ns_hkArrayBase_pushBack_hknpIslandIdDiscriminant

// @f4 0x1414b81b0  Havok/common/base/container/array/hkarray.inl:76
namespace ns_hkArrayBase_hknpBodyIdPair_reserve {
struct HashSlot;
struct HashTable;

struct LocalHashSlot
{
    uint32_t value;
};

struct LocalHashTable
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void hkArrayUtil_reserve(HashSlot*,void*,HashTable*,int,int);

LocalHashSlot* hkArrayBase_hknpBodyIdPair_reserve(LocalHashTable* table, LocalHashSlot* slot, void* alloc, int n)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < n)
    {
        const int doubled = count * 2;
        if (n < doubled)
            n = doubled;
        hkArrayUtil_reserve((HashSlot*)slot, alloc, (HashTable*)table, n, 8);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace ns_hkArrayBase_hknpBodyIdPair_reserve

// @f4 0x1414b8200  Havok/common/base/math/quaternion/hkQuaternionf.inl:328
namespace ns_hkQuaternionf_set_hknpWorldBodyCommands {
struct hkVector4f {
    float x;
    float y;
    float z;
    float w;
};

// src: Havok 2014.1.0 SDK
struct hkRotationf {
    hkVector4f column0;
    hkVector4f m_col1;
    hkVector4f m_col2;

    float operator()(int row, int col) const
    {
        return (&column0.x)[col * 4 + row];
    }
};

__declspec(align(16)) struct Quat4f {
    float x;
    float y;
    float z;
    float w;
};

// src: Havok 2014.1.0 SDK (hkMath::sqrt)
static float hkSqrt(const float r)
{
    const __m128 s = _mm_sqrt_ss(_mm_load_ss(&r));
    return _mm_cvtss_f32(s);
}

// Sets the quaternion from an orthonormal rotation matrix.
// src: Havok 2014.1.0 SDK (hkQuaternion_setFromRotationFpu)
void hkQuaternionf_set(Quat4f* quaternion, const hkRotationf& r)
{
    const float trace = (r)(0, 0) + (r)(1, 1) + (r)(2, 2);
    const float half = 0.5f;

    __declspec(align(16)) float v[4];
    if (trace > 0.0f) {
        float s = hkSqrt(trace + 1.0f);
        float t = half / s;
        v[0] = ((r)(2, 1) - (r)(1, 2)) * t;
        v[1] = ((r)(0, 2) - (r)(2, 0)) * t;
        v[2] = ((r)(1, 0) - (r)(0, 1)) * t;
        v[3] = half * s;
    } else {
        const int next[] = {1, 2, 0};
        int i = 0;

        if ((r)(1, 1) > (r)(0, 0))
            i = 1;
        if ((r)(2, 2) > (r)(i, i))
            i = 2;

        int j = next[i];
        int k = next[j];

        float s = hkSqrt((r)(i, i) - ((r)(j, j) + (r)(k, k)) + 1.0f);
        float t = half / s;

        v[i] = half * s;
        v[3] = ((r)(k, j) - (r)(j, k)) * t;
        v[j] = ((r)(j, i) + (r)(i, j)) * t;
        v[k] = ((r)(k, i) + (r)(i, k)) * t;
    }

    _mm_store_ps(&quaternion->x, _mm_load_ps(v));
}
}   // namespace ns_hkQuaternionf_set_hknpWorldBodyCommands

// @f4 0x1414b8390  Havok/physics/physics/dynamics/motion/hknpMotion.inl:238
#pragma push_macro("g_vectorfConstants")
namespace ns_hknpMotion_setAngularVelocity_hknpWorldBodyCommands {
#define g_vectorfConstants g_vectorfConstants_2



struct hkPackedUnitVector3 {
    unsigned short m_values[3];
};



class hknpMotion { public:
    void _setAngularVelocity(hkVector4f const&);
    hknpMotion& operator=(hknpMotion const& other) { hkString::memCpy16NonEmpty(this,&other,sizeof(hknpMotion)/16); return *this; }
    hkVector4f m_centerOfMassAndMassFactor;
    hkQuaternionf m_orientation;
    hkHalf m_inverseInertia[4];
    hknpBodyId m_firstAttachedBodyId;
    hkHandle<unsigned int, 2147483647u, hknpSolverIdDiscriminant> m_solverId;
    hkHalf m_linearVelocityCage[3];
    hkHalf m_integrationFactor;
    hknpMotionPropertiesId m_motionPropertiesId;
    hkHalf m_maxLinearAccelerationDistancePerStep;
    hkHalf m_maxRotationToPreventTunneling;
    unsigned char m_cellIndex;
    unsigned char m_spaceSplitterWeight;
    hkVector4f m_linearVelocity;
    hkVector4f m_angularVelocity;
    hkVector4f m_previousStepLinearVelocity;
    hkVector4f m_previousStepAngularVelocity;
};

// src: PC_PDB_2019 0x1414b8390
void hknpMotion::_setAngularVelocity(hkVector4f const& angVelocity){
 m_angularVelocity._setRotatedInverseDir(m_orientation,angVelocity);
}
}   // namespace ns_hknpMotion_setAngularVelocity_hknpWorldBodyCommands
#pragma pop_macro("g_vectorfConstants")

// @f4 0x1414b8490  Havok/common/base/container/array/hkarray.inl:310
namespace ns_hkArrayBase_hknpBodyIdPair_setSize {
// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and hkArray.inl,
// Common/Base/Container/Array/hkArrayUtil.h,
// Common/Base/Types/hkBaseTypes.h
// src: PC_PDB_2019 0x1414b8490 (void hkArrayBase<struct hknpBodyIdPair>::_setSize(class hkMemoryAllocator &,int)); 0x1414d7140 (hkArrayUtil::_reserve)






template <typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = int(0x3FFFFFFF) };

    int getCapacity() const { return (m_capacityAndFlags & static_cast<int>(CAPACITY_MASK)); }
    hkResult _reserve(hkMemoryAllocator& alloc, int n)
    {
    const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            return hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }

        return HK_SUCCESS;
    }
    void _setSize(hkMemoryAllocator& alloc, int n);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <typename T>
void hkArrayBase<T>::_setSize(hkMemoryAllocator& alloc, int n)
{
    _reserve(alloc, n);
    m_size = n;
}

template void hkArrayBase<hknpBodyIdPair>::_setSize(hkMemoryAllocator& alloc, int n);
}   // namespace ns_hkArrayBase_hknpBodyIdPair_setSize

// @f4 0x1414b84f0  Havok/physics/physics/dynamics/world/hknpWorld.inl:279
namespace ns_hknpWorld_accessMotionUnchecked {
struct hknpMotionId
{
    int m_value;
};


class hknpThreadSafetyCheck
{
public:
    void acquireWriteAccess();
    void releaseWriteAccess();

    unsigned char m_padding00_40[0x40];
};

struct hknpWriteAccessGuard
{
    hknpThreadSafetyCheck& m_check;

    hknpWriteAccessGuard(hknpThreadSafetyCheck& check)
        : m_check(check)
    {
        m_check.acquireWriteAccess();
    }

    ~hknpWriteAccessGuard()
    {
        m_check.releaseWriteAccess();
    }
};

class hknpBodyManager
{
public:
    unsigned char m_padding00_c8[0xc8];
};

class hknpMotionManager
{
public:
    unsigned char m_padding00_08[0x08];
    hknpMotion* m_motions;
};

class hknpWorld
{
public:
    unsigned char m_base[0x10];
    hknpBodyManager m_bodyManager;
    hknpMotionManager m_motionManager;
    unsigned char m_mid[0x690 - 0x10 - sizeof(hknpBodyManager) - sizeof(hknpMotionManager)];
    hknpThreadSafetyCheck m_threadSafetyCheck;

    hknpMotion& accessMotionUnchecked(hknpMotionId motionId);
};

// src: PC_PDB_2019 0x1414b84f0
hknpMotion& hknpWorld::accessMotionUnchecked(hknpMotionId motionId)
{
    hknpWriteAccessGuard guard(m_threadSafetyCheck);
    return m_motionManager.m_motions[motionId.m_value];
}
}   // namespace ns_hknpWorld_accessMotionUnchecked

// @f4 0x1414b8740  Havok/physics/physics/dynamics/world/hknpWorld.inl:498
namespace ns_hknpWorld_areConsistencyChecksEnabled {
struct hknpWorld;

struct hknpWorld
{
    uint8_t pad0[0x690];
    unsigned char m690; // +0x690
    int areConsistencyChecksEnabled();
};

void hknpThreadSafetyCheck_acquireReadAccess(void*);
void hknpThreadSafetyCheck_releaseReadAccess(void*);

int hknpWorld::areConsistencyChecksEnabled()
{
    hknpThreadSafetyCheck_acquireReadAccess(&m690);
    hknpThreadSafetyCheck_releaseReadAccess(&m690);
    return 0;
}
}   // namespace ns_hknpWorld_areConsistencyChecksEnabled

// @f4 0x1414b8780  Havok/physics/physics/dynamics/motion/hknpMotionUtil.inl:115
namespace ns_hknpMotionUtil_calcStaticBodyAabb {
// addr: 0x1414b8780
// src: reasoned name

class hknpShape
{
public:
    virtual void unk00();
    virtual void unk08();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void getType();
    virtual void calcSize();
    virtual void Prepare(void* arg);
};

struct hknpBody
{
    char pad[0x48];
    hknpShape* m_shape;
};

extern "C" __m128 g_vectorfConstants_18_m128_f32_0;

void hknpMotionUtil_calcStaticBodyAabb(hknpBody* body, const __m128* collisionTolance, __m128* aabbOut)
{
    body->m_shape->Prepare(body);
    __m128 delta = _mm_mul_ps(*collisionTolance, g_vectorfConstants_18_m128_f32_0);
    __m128 upper = _mm_add_ps(aabbOut[1], delta);
    __m128 lower = _mm_sub_ps(aabbOut[0], delta);
    aabbOut[1] = upper;
    aabbOut[0] = lower;
}
}   // namespace ns_hknpMotionUtil_calcStaticBodyAabb

// @f4 0x1414b88f0  Havok/common/base/container/array/hkarray.h:351
namespace ns_hkArray_expandOne_hknpBodyManager {
// addr: 0x1414b88f0
// src: reasoned

struct ScheduledBodyChange
{
    float v[3];
};

struct Array
{
    ScheduledBodyChange* m_data;
    int m_size;
    int m_capacityAndFlags;
};

extern uint8_t hkContainerHeapAllocator_s_alloc;

void hkArrayUtil_reserveMore(uint8_t& alloc, void* array, int sizeElem);

ScheduledBodyChange* hkArray_expandOne_hknpBodyManager(Array* array)
{
    if (array->m_size == (array->m_capacityAndFlags & 0x3fffffff))
        hkArrayUtil_reserveMore(hkContainerHeapAllocator_s_alloc, array, sizeof(ScheduledBodyChange));
    return &array->m_data[array->m_size++];
}
}   // namespace ns_hkArray_expandOne_hknpBodyManager

// @f4 0x1414b8940  Havok/common/base/types/hkSignalSlots.hxx:120
namespace ns_hkSignal2_hknpWorld_hknpBodyId_fire_hknpWorldBodyCommands_2 {
struct Arg2 { uint32_t v; };

struct SignalSlot {
    union {
        uintptr_t next;
        uint8_t flags;
    };

    virtual ~SignalSlot() {}
    virtual void pad1() = 0;
    virtual void Call(void* arg0, Arg2 arg1) = 0;
};

struct Signal {
    uintptr_t slots;

    void Fire(void* arg0, Arg2 arg1);
};

// Fires a Havok signal, invoking active slots and unlinking/deleting marked ones.
// src: PC_PDB_2019 0x1414b8940
void Signal::Fire(void* p0, Arg2 p1) {
    slots &= ~2ull;
    slots |= 1ull;
    uintptr_t* prev = &slots;
    SignalSlot* cur = reinterpret_cast<SignalSlot*>(slots & ~3ull);
    while (cur) {
        SignalSlot* next = reinterpret_cast<SignalSlot*>(cur->next & ~3ull);
        if (cur->flags & 3) {
            delete cur;
            *prev = (static_cast<uint32_t>(*prev) & 3u) | reinterpret_cast<uintptr_t>(next);
        } else {
            cur->Call(p0, p1);
            if (cur->flags & 3) {
                delete cur;
                *prev = (static_cast<uint32_t>(*prev) & 3u) | reinterpret_cast<uintptr_t>(next);
            } else {
                prev = &cur->next;
            }
        }
        cur = next;
    }
    slots &= ~3ull;
}
}   // namespace ns_hkSignal2_hknpWorld_hknpBodyId_fire_hknpWorldBodyCommands_2

// @f4 0x1414b8a20  Havok/common/base/types/hkSignalSlots.hxx:120
namespace ns_hkSignal3_hknpWorld_hknpBodyId_hkRefPtr_hknpShape_fire_hknpWorldBodyCommands_2 {
struct Arg2 { uint32_t v; };

struct SignalSlot {
    union {
        uintptr_t next;
        uint8_t flags;
    };

    virtual ~SignalSlot() {}
    virtual void pad1() = 0;
    virtual void Call(void* arg0, Arg2 arg1, void* arg2) = 0;
};

struct Signal {
    uintptr_t slots;

    void Fire(void* arg0, Arg2 arg1, void* arg2);
};

// Fires a Havok signal, invoking active slots and unlinking/deleting marked ones.
// src: PC_PDB_2019 0x1414b8a20
void Signal::Fire(void* p0, Arg2 p1, void* p2) {
    slots &= ~2ull;
    slots |= 1ull;
    uintptr_t* prev = &slots;
    SignalSlot* cur = reinterpret_cast<SignalSlot*>(slots & ~3ull);
    while (cur) {
        SignalSlot* next = reinterpret_cast<SignalSlot*>(cur->next & ~3ull);
        if (cur->flags & 3) {
            delete cur;
            *prev = (static_cast<uint32_t>(*prev) & 3u) | reinterpret_cast<uintptr_t>(next);
        } else {
            cur->Call(p0, p1, p2);
            if (cur->flags & 3) {
                delete cur;
                *prev = (static_cast<uint32_t>(*prev) & 3u) | reinterpret_cast<uintptr_t>(next);
            } else {
                prev = &cur->next;
            }
        }
        cur = next;
    }
    slots &= ~3ull;
}
}   // namespace ns_hkSignal3_hknpWorld_hknpBodyId_hkRefPtr_hknpShape_fire_hknpWorldBodyCommands_2

// @f4 0x1414b8b00  Havok/common/base/types/hkSignalSlots.hxx:120
namespace ns_hkSignal3_hknpWorld_hknpBodyId_bool_fire_hknpWorldBodyCommands_2 {
struct Arg2 { uint32_t v; };

struct SignalSlot {
    union {
        uintptr_t next;
        uint8_t flags;
    };

    virtual ~SignalSlot() {}
    virtual void pad1() = 0;
    virtual void Call(void* arg0, Arg2 arg1, bool arg2) = 0;
};

struct Signal {
    uintptr_t slots;

    void Fire(void* arg0, Arg2 arg1, bool arg2);
};

// Fires a Havok signal, invoking active slots and unlinking/deleting marked ones.
// src: PC_PDB_2019 0x1414b8b00
void Signal::Fire(void* p0, Arg2 p1, bool p2) {
    slots &= ~2ull;
    slots |= 1ull;
    uintptr_t* prev = &slots;
    SignalSlot* cur = reinterpret_cast<SignalSlot*>(slots & ~3ull);
    while (cur) {
        SignalSlot* next = reinterpret_cast<SignalSlot*>(cur->next & ~3ull);
        if (cur->flags & 3) {
            delete cur;
            *prev = (static_cast<uint32_t>(*prev) & 3u) | reinterpret_cast<uintptr_t>(next);
        } else {
            cur->Call(p0, p1, p2);
            if (cur->flags & 3) {
                delete cur;
                *prev = (static_cast<uint32_t>(*prev) & 3u) | reinterpret_cast<uintptr_t>(next);
            } else {
                prev = &cur->next;
            }
        }
        cur = next;
    }
    slots &= ~3ull;
}
}   // namespace ns_hkSignal3_hknpWorld_hknpBodyId_bool_fire_hknpWorldBodyCommands_2

// @f4 0x1414b8c10  Havok/common/base/math/quaternion/hkQuaternionf.inl:191
namespace ns_hkQuaternionf_getAngle {
class hkQuaternionf {
public:
    hkSimdFloat32 getAngleSr() const;
    float getAngle() const;
    hkVector4f m_vec;
};

// src: PC_PDB_2019 0x1414b8c10
float hkQuaternionf::getAngle() const {
    return getAngleSr().getReal();
}
}   // namespace ns_hkQuaternionf_getAngle

// @f4 0x1414b8cb0  Havok/physics/physics/dynamics/world/hknpWorld.inl:364
namespace ns_hknpWorld_getBodyQualityLibrary {

class hknpBodyQualityLibrary
{
public:
    unsigned char m_pad_0000[544];
};

class hknpWorld
{
public:
    hknpBodyQualityLibrary const* getBodyQualityLibrary() const;

    unsigned char m_pad_0000[0x5D8];                         // +0x000
    hknpBodyQualityLibrary* m_qualityLibrary;                                                     // +0x5D8
    unsigned char m_pad_x[0x690 - 0x5E0];                    // +0x5E0
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;      // +0x690
};

namespace
{
class ReadAccess
{
public:
    ReadAccess(hknpThreadSafetyCheck& rCheck) : m_rCheck(rCheck) { m_rCheck.acquireReadAccess(); }
    ~ReadAccess() { m_rCheck.releaseReadAccess(); }

private:
    hknpThreadSafetyCheck& m_rCheck;
};
}

// src: PC_PDB_2019 0x1414b8cb0
hknpBodyQualityLibrary const* hknpWorld::getBodyQualityLibrary() const
{
    ReadAccess kAccess(m_threadSafetyCheck);

    return m_qualityLibrary;
}
}   // namespace ns_hknpWorld_getBodyQualityLibrary

// @f4 0x1414b8d90  Havok/physics/physics/collide/shape/hknpShape.inl:112
namespace ns_hknpShape_getMassProperties_hkDiagonalizedMassProperties {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x20];
    void* m20; // +0x20
};

struct Object2
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

struct Object3
{
    int m0; // +0x0
};

Object2* hkRefCountedProperties_accessProperty(void*, int, void*);
void hkCompressedMassProperties_unpack_hkDiagonalizedMassProperties(void*, void*);

void* hknpShape_getMassProperties_hkDiagonalizedMassProperties(Object* apArg1, Object3* apArg2, void* massPropertiesOut)
{
    if (apArg1->m20 != 0)
    {
        Object2* result = hkRefCountedProperties_accessProperty(apArg1->m20, 0xf100, massPropertiesOut);
        if (result != 0)
        {
            hkCompressedMassProperties_unpack_hkDiagonalizedMassProperties(&result->m10, massPropertiesOut);
            apArg2->m0 = 0;
            return apArg2;
        }
    }
    apArg2->m0 = 1;
    return apArg2;
}
}   // namespace ns_hknpShape_getMassProperties_hkDiagonalizedMassProperties

// @f4 0x1414b8df0  Havok/physics/physics/collide/shape/hknpShape.inl:123
namespace ns_hknpShape_getMassProperties_hkMassProperties {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x20];
    void* m20; // +0x20
};

struct Object2
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

struct Object3
{
    int m0; // +0x0
};

Object2* hkRefCountedProperties_accessProperty(void*, int, void*);
void hkCompressedMassProperties_unpack_hkMassProperties(void*, void*);

void* hknpShape_getMassProperties_hkMassProperties(Object* apArg1, Object3* apArg2, void* massPropertiesOut)
{
    if (apArg1->m20 != 0)
    {
        Object2* result = hkRefCountedProperties_accessProperty(apArg1->m20, 0xf100, massPropertiesOut);
        if (result != 0)
        {
            hkCompressedMassProperties_unpack_hkMassProperties(&result->m10, massPropertiesOut);
            apArg2->m0 = 0;
            return apArg2;
        }
    }
    apArg2->m0 = 1;
    return apArg2;
}
}   // namespace ns_hknpShape_getMassProperties_hkMassProperties

// @f4 0x1414b8e70  Havok/physics/physics/dynamics/world/hknpWorld.inl:148
namespace ns_hknpWorld_getSimulatedBody {

struct ReadAccessGuard
{
    ReadAccessGuard(hknpThreadSafetyCheck& c) throw() : m_check(c) { m_check.acquireReadAccess(); }
    ~ReadAccessGuard() throw() { m_check.releaseReadAccess(); }
    hknpThreadSafetyCheck& m_check;
};

struct hknpBodyId { int m_serialAndIndex; };


class hknpWorld
{
public:
    const hknpBody& getSimulatedBody(hknpBodyId bodyId) const;

    char pad0[0x20];
    hknpBody* m_bodies;                         // 0x20
    char pad28[0x690 - 0x28];
    hknpThreadSafetyCheck m_threadSafetyCheck;  // 0x690
};

// src: PC_PDB_2019 0x1414b8e70
const hknpBody& hknpWorld::getSimulatedBody(hknpBodyId bodyId) const
{
    ReadAccessGuard guard(const_cast<hknpThreadSafetyCheck&>(m_threadSafetyCheck));
    return m_bodies[bodyId.m_serialAndIndex];
}
}   // namespace ns_hknpWorld_getSimulatedBody

// @f4 0x1414b8ef0  Havok/physics/physics/dynamics/motion/hknpMotion.inl:149
int hkString_memCmp(void* source, void* dest, uint32_t size);

bool hknpMotion_hasInfiniteMass(char* self)
{
    uint64_t value = 0;
    int result = hkString_memCmp(self + 0x20, &value, 8);
    return result == 0;
}

// @f4 0x1414b8f60  Havok/common/base/math/quaternion/hkQuaternionf.inl:277
#pragma push_macro("hkQuaternion_setFromRotationFpu")
namespace ns_hkQuaternion_setFromRotationFpu_hkRotationf {
// Keep the shared header's inline copy of this helper out of the way so the
// out-of-line definition below is the one that carries the real name.
#define hkQuaternion_setFromRotationFpu hkQuaternion_setFromRotationFpu_hdr
#undef hkQuaternion_setFromRotationFpu

// src: PC_PDB_2019 0x1414b8f60

void hkQuaternion_setFromRotationFpu(const hkRotationf& r, hkVector4f& vec)
{
    const hkFloat32 trace = r(0,0) + r(1,1) + r(2,2);
    const hkFloat32 half = hkFloat32(0.5f);
    __declspec(align(16)) hkFloat32 v[4];
    if( trace > hkFloat32(0) )
    {
        hkFloat32 s = hkMath::sqrt( trace + hkFloat32(1) );
        hkFloat32 t = half / s;
        v[0] = (r(2,1)-r(1,2)) * t;
        v[1] = (r(0,2)-r(2,0)) * t;
        v[2] = (r(1,0)-r(0,1)) * t;
        v[3] = half * s;
    }
    else
    {
        const int next[] = {1,2,0};
        int i=0;
        if(r(1,1) > r(0,0)) i=1;
        if(r(2,2) > r(i,i)) i=2;
        int j = next[i];
        int k = next[j];
        hkFloat32 s = hkMath::sqrt(r(i,i) - (r(j,j)+r(k,k)) + hkFloat32(1));
        hkFloat32 t = half / s;
        v[i] = half * s;
        v[3] = (r(k,j)-r(j,k)) * t;
        v[j] = (r(j,i)+r(i,j)) * t;
        v[k] = (r(k,i)+r(i,k)) * t;
    }
    vec.load<4>(v);
}
}   // namespace ns_hkQuaternion_setFromRotationFpu_hkRotationf
#pragma pop_macro("hkQuaternion_setFromRotationFpu")

// @f4 0x1414b9130  Havok/physics/physics/dynamics/world/hknpWorld.inl:208
namespace ns_hknpWorld_isDeactivationEnabled {

namespace
{
class ReadAccess
{
public:
    ReadAccess(hknpThreadSafetyCheck& rCheck) : m_rCheck(rCheck) { m_rCheck.acquireReadAccess(); }
    ~ReadAccess() { m_rCheck.releaseReadAccess(); }

private:
    hknpThreadSafetyCheck& m_rCheck;
};
}

class hknpWorld
{
public:
    unsigned int isDeactivationEnabled() const;

    unsigned char m_pad_0000[0x498];                        // +0x000
    unsigned char m_deactivationEnabled;                    // +0x498
    unsigned char m_pad_0499[0x690 - 0x499];                // +0x499
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;      // +0x690
};

// src: PC_PDB_2019 0x1414b9130
unsigned int hknpWorld::isDeactivationEnabled() const
{
    ReadAccess kAccess(m_threadSafetyCheck);

    return m_deactivationEnabled != 0;
}
}   // namespace ns_hknpWorld_isDeactivationEnabled

// @f4 0x1414b9200  Havok/physics/physics/collide/shape/hknpShape.inl:183
namespace ns_hknpShape_isMutable {
struct hknpShape;

struct hknpShape
{
    virtual void vf0();
    virtual void vf1();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void getType();
    virtual void calcSize();
    virtual void calcAabb();
    virtual void* getMutationSignals();
    bool isMutable();
};


bool hknpShape::isMutable()
{
    return (getMutationSignals() != 0);
}
}   // namespace ns_hknpShape_isMutable

// @f4 0x1414b9250  Havok/physics/physics/dynamics/simulation/deactivation/hknpDeactivationManager.inl:70
namespace ns_hknpDeactivationManager_markIslandForActivation {

typedef hkHandle<unsigned int, 0x7fffffff, hknpConstraintIdDiscriminant> hknpConstraintId;

namespace hknpModifier
{
    struct ConstraintSolverCallbackInput
    {
        hknpConstraintId m_constraintId;   // 0x00
        uint16_t m_immediateId;    // 0x04
    };
}

struct _RTL_CRITICAL_SECTION_DEBUG;
struct _RTL_CRITICAL_SECTION
{
    _RTL_CRITICAL_SECTION_DEBUG* DebugInfo;
    long LockCount;
    long RecursionCount;
    void* OwningThread;
    void* LockSemaphore;
    unsigned long long SpinCount;
};

class hkCriticalSection
{
public:
    _RTL_CRITICAL_SECTION m_section;
};

struct hknpThreadSafetyCheck
{
    struct State
    {
        unsigned int m_numReaders : 5;
        unsigned int m_numWriters : 3;
        unsigned int m_writerThreadId : 24;
    };
    State m_state;
    hkCriticalSection m_criticalSection;
    hkBool m_enabled;

    void acquireReadAccess();
    void releaseReadAccess();
    void acquireWriteAccess();
    void releaseWriteAccess();

    template <int MODE>
    struct Accessor {
        hknpThreadSafetyCheck& m_owner;
        explicit Accessor(hknpThreadSafetyCheck& owner) : m_owner(owner) { if (MODE) m_owner.acquireWriteAccess(); else m_owner.acquireReadAccess(); }
        ~Accessor() { if (MODE) m_owner.releaseWriteAccess(); else m_owner.releaseReadAccess(); }
    };
};



class hkBlockStreamBase
{
public:
    class Block;
    class Range
    {
    public:
        Block* m_startBlock;
        unsigned short m_startByteLocation;
        unsigned short m_startBlockNumElements;
        int m_numElements;
    };
    class Stream
    {
    public:
        hkBlockStreamAllocator* m_allocator;
        int m_numTotalElements;
        Stream* m_blockStreamPpu;
        hkBool m_partiallyFreed;
        hkBool m_zeroNewBlocks;
        hkBool m_isLocked;
        hkBool m_spuWronglySentConsumedBlockStreamBack;
        hkInplaceArrayAligned16<Block*, 24, hkContainerHeapAllocator> m_blocks;
    };
};

template <class T> class hkBlockStream : public hkBlockStreamBase::Stream {};


struct hknpWorld;

struct hknpConstraintManager
{
    hknpWorld* m_world;
    hknpConstraint* m_constraintBuffer;
    unsigned int m_capacity;
    bool m_constraintBufferIsUserOwned;
    unsigned int m_firstDestroyedConstraintId;
    unsigned int m_firstFreeConstraintId;
    unsigned int m_numAllocatedConstraints;
    unsigned int m_numDestroyedConstraints;
    unsigned int m_peakConstraintId;
};

class hknpBody;
class hknpBodyManager;
class hknpMotionManager;

class hknpBody
{
public:
    __forceinline hkBool32 isValid() const { return m_flags.anyIsSet(3); }
    hkTransformf m_transform;
    hknpCollisionFlags m_flags;
    unsigned int m_collisionFilterInfo;
    const hknpShape* m_shape;
    hkAabb16 m_aabb;
    hknpBodyId m_id;
    hknpBodyId m_nextAttachedBodyId;
    hknpMotionId m_motionId;
    unsigned int m_broadPhaseId;
    hknpMaterialId m_materialId;
    hknpBodyQualityId m_qualityId;
    unsigned char m_timAngle;
    unsigned short m_maxTimDistance;
    unsigned short m_maxContactDistance;
    unsigned int m_indexIntoActiveListOrDeactivatedIslandId;
    hkHalf m_radiusOfComCenteredBoundingSphere;
    unsigned char m_spuFlags;
    unsigned char m_shapeSizeDiv16;
    hkPackedUnitVector<4> m_motionToBodyRotation;
    unsigned long long m_userData;
};


class hknpBodyManager
{
public:
    class PropertyBuffer;
    struct ScheduledBodyChange;
    __forceinline hkBool32 isBodyValid(hknpBodyId bodyId) const
    {
        return bodyId.value() < hkUint32(m_bodies.getCapacity()) && m_bodies[bodyId.value()].isValid();
    }
    hknpWorld* m_world;
    hknpMotionManager* m_motionManager;
    hkArray<hknpBody, hkContainerHeapAllocator> m_bodies;
    hkBool m_bodyBufferIsUserOwned;
    hknpBodyId m_firstFreeBodyId;
    hkArray<hkAabb16, hkContainerHeapAllocator> m_previousAabbs;
    hkArray<hkStringPtr, hkContainerHeapAllocator> m_bodyNames;
    hkMap<unsigned short, PropertyBuffer*, hkMapOperations<unsigned short>, hkContainerHeapAllocator> m_propertyMap;
    unsigned int m_numAllocatedBodies;
    unsigned int m_numMarkedBodies;
    unsigned int m_peakBodyIndex;
    hkArray<hknpBodyId, hkContainerHeapAllocator> m_activeBodyIds;
    hkArray<unsigned char, hkContainerHeapAllocator> m_bodyIdToCellIndexMap;
    hkArray<ScheduledBodyChange, hkContainerHeapAllocator> m_scheduledBodyChanges;
    hkArray<unsigned int, hkContainerHeapAllocator> m_scheduledBodyChangeIndices;
    hkArray<hknpBodyId, hkContainerHeapAllocator> m_bodiesToAddAsActive;
    hkArray<hknpBodyId, hkContainerHeapAllocator> m_bodiesToAddAsInactive;
};

class hknpMotionManager
{
public:
    struct CellData;
    hknpBodyManager* m_bodyManager;
    hkArray<hknpMotion, hkContainerHeapAllocator> m_motions;
    hkBool m_motionBufferIsUserOwned;
    hknpMotionId m_firstFreeMotionId;
    hknpMotionId m_firstMarkedMotionId;
    unsigned int m_numAllocatedMotions;
    unsigned int m_numMarkedMotions;
    unsigned int m_peakMotionIndex;
    hkArray<CellData, hkContainerHeapAllocator> m_activeMotionGrid;
    hkBool m_isLocked;
};

class hkIntSpaceUtil
{
public:
    hkVector4f m_bitOffsetLow;
    hkVector4f m_bitOffsetHigh;
    hkVector4f m_bitScale;
    hkVector4f m_bitScaleInv;
    hkAabb m_aabb;
};

class hkBitField : public hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int, hkContainerHeapAllocator> > > {};

class hknpShapeManager
{
public:
    struct MutableShapeInfo;
    hkArray<MutableShapeInfo*, hkContainerHeapAllocator> m_mutableShapeInfos;
    hkArray<MutableShapeInfo*, hkContainerHeapAllocator> m_freeMutableShapeInfos;
    hkBool m_isAnyShapeMutated;
};

class hknpSolverVelocity;
class hknpSolverSumVelocity;
class hknpDeactivationManager;
class hknpBodyQualityLibrary;
namespace hknpContactSolverType { enum Enum { DEFAULT_SOLVER }; }

typedef hkHandle<unsigned short, 0xffff, hknpIslandIdDiscriminant> hknpIslandId;
class hknpCollisionCacheRange : public hkBlockStreamBase::Range {};

class hknpDeactivatedIsland
{
public:
    struct ActivationInfo;
    hknpCollisionCacheRange m_inactiveCaches;
    hknpCollisionCacheRange m_inactiveChildCaches;
    hkArray<hknpBodyId, hkContainerHeapAllocator> m_bodyIds;
    hkArray<ActivationInfo, hkContainerHeapAllocator> m_activationListeners;
    hkArray<hknpBodyIdPair, hkContainerHeapAllocator> m_bodyPairsWithoutCache;
    hknpIslandId m_islandId;
    hknpIslandId m_nextConnectedIslandId;
    hknpIslandId m_headConnectedIslandId;
    unsigned short m_garbageIndex;
    hkBool m_useExclusiveCacheRanges;
    hkBool m_isMarkedForActivation;
};

class hknpDeactivationManager
{
public:
    void markIslandForActivation(hknpIslandId islandId);
    hknpWorld* m_world;
    hkArray<hknpDeactivationState, hkContainerHeapAllocator> m_deactivationStates;
    hkArray<hknpDeactivatedIsland*, hkContainerHeapAllocator> m_deactivatedIslands;
    hkArray<hknpIslandId, hkContainerHeapAllocator> m_freeIslandIds;
    hkPointerMap<unsigned long long, int, hkContainerHeapAllocator> m_bodyLinks;
    hkArray<hknpBodyId, hkContainerHeapAllocator> m_bodiesMarkedForDeactivation;
    hkArray<hknpIslandId, hkContainerHeapAllocator> m_islandsMarkedForActivation;
    hkArray<hknpDeactivatedIsland*, hkContainerHeapAllocator> m_newlyDeactivatedIslands;
    hkArray<hknpIslandId, hkContainerHeapAllocator> m_inactiveIslands;
    int m_totalGarbage;
    int m_garbageIterator;
    int m_garbageIteratorEnd;
    int m_largeIslandSize;
    hkArray<hknpBodyId, hkContainerHeapAllocator> m_newActivatedBodyIds;
    hkArray<hknpBodyIdPair, hkContainerHeapAllocator> m_activatedBodyPairsWithoutCache;
    hkArray<hknpCollisionCacheRange, hkContainerHeapAllocator> m_newActivatedCacheRanges;
};

struct hknpWorld : public hkReferencedObject
{
    __forceinline hkBool32 isDeactivationEnabled() const
    {
        hknpThreadSafetyCheck::Accessor<0> access(m_threadSafetyCheck);
        return m_deactivationEnabled;
    }

    hknpBodyManager m_bodyManager;
    hknpMotionManager m_motionManager;
    hknpConstraintManager m_constraintManager;
    hknpModifierManager* m_modifierManager;
    hkRefPtr<hkBlockStreamAllocator> m_persistentStreamAllocator;
    hkBlockStreamAllocator* m_stepLocalStreamAllocator;
    hknpSimulation* m_simulation;
    hknpSpaceSplitter* m_spaceSplitter;
    hknpBroadPhase* m_broadPhase;
    hkIntSpaceUtil m_intSpaceUtil;
    hkSimdFloat32 m_collisionTolerance;
    hknpCollisionCacheManager* m_collisionCacheManager;
    hknpCollisionDispatcher* m_collisionDispatcher;
    hknpCollisionQueryDispatcherBase* m_collisionQueryDispatcher;
    hkBool m_contactCachingEnabled;
    hkBlockStream<char> m_lastFrameContactData;
    hknpContactSolverType::Enum m_contactSolverType;
    hknpContactConstraintSolver* m_contactSolver;
    hknpConstraintAtomSolver* m_constraintAtomSolver;
    hknpSolverInfo m_solverInfo;
    hkBool m_enableSolverDynamicScheduling;
    hkArray<hknpSolverVelocity, hkContainerHeapAllocator> m_solverVelocities;
    hkArray<hknpSolverSumVelocity, hkContainerHeapAllocator> m_solverSumVelocities;
    hkBool m_deactivationEnabled;
    hknpDeactivationManager* m_deactivationManager;
    hkBool m_deleteCachesOnDeactivation;
    hknpWorldSignals m_signals;
    hkPrimaryCommandDispatcher* m_commandDispatcher;
    hkRefPtr<hkSecondaryCommandDispatcher> m_traceDispatcher;
    unsigned long long m_userData;
    hkVector4f m_gravity;
    hkRefPtr<hkReferencedObject> m_defaultModifierSet;
    hkRefPtr<hknpMaterialLibrary> m_materialLibrary;
    hkRefPtr<hknpMotionPropertiesLibrary> m_motionPropertiesLibrary;
    hkRefPtr<hknpBodyQualityLibrary> m_qualityLibrary;
    hkBitField m_dirtyMaterials;
    hkBitField m_dirtyQualities;
    hknpShapeManager m_shapeManager;
    hkRefPtr<hknpShapeTagCodec> m_shapeTagCodec;
    hknpNullShapeTagCodec* m_nullShapeTagCodec;
    hkRefPtr<hknpEventDispatcher> m_eventDispatcher;
    hkRefPtr<hknpInternalCommandProcessor> m_internalPhysicsCommandDispatcher;
    hkBool m_consistencyChecksEnabled;
    hknpPostCollideTask* m_postCollideTask;
    hknpPostSolveTask* m_postSolveTask;
    unsigned int m_simulationStage;
    hknpSimulationContext* m_simulationContext;
    hknpActionManager* m_actionManager;
    unsigned char m_simulationType;
    hkBool m_mergeEventsBeforeDispatch;
    unsigned char m_leavingBroadPhaseBehavior;
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;

    __forceinline const hknpBody& getBody(hknpBodyId bodyId) const
    {
        hknpThreadSafetyCheck::Accessor<0> access(m_threadSafetyCheck);
        return m_bodyManager.m_bodies[bodyId.value()];
    }

    __forceinline hkBool32 isBodyValid(hknpBodyId bodyId) const
    {
        hknpThreadSafetyCheck::Accessor<0> access(m_threadSafetyCheck);
        return m_bodyManager.isBodyValid(bodyId);
    }

    __forceinline const hknpMotion& getMotion(hknpMotionId motionId) const
    {
        hknpThreadSafetyCheck::Accessor<0> access(m_threadSafetyCheck);
        return m_motionManager.m_motions[static_cast<int>(motionId.m_value)];
    }
};

// src: PC_PDB_2019 0x1414b9250
void hknpDeactivationManager::markIslandForActivation(hknpIslandId islandId)
{
    hknpIslandId current = m_deactivatedIslands[islandId.value()]->m_headConnectedIslandId;
    do {
        hknpDeactivatedIsland* island = m_deactivatedIslands[current.value()];
        if (!island->m_isMarkedForActivation) {
            hkArray<hknpIslandId>& markedIslands = m_islandsMarkedForActivation;
            const int capacity = markedIslands.getCapacity();
            island->m_isMarkedForActivation = true;
            if (markedIslands.getSize() == capacity)
                hkArrayUtil::_reserveMore(hkContainerHeapAllocator().get(&markedIslands), &markedIslands, sizeof(current));
            markedIslands.pushBackUnchecked(current);
        }
        current = island->m_nextConnectedIslandId;
    } while (current.isValid());
}
}   // namespace ns_hknpDeactivationManager_markIslandForActivation

// @f4 0x1414b9320  Havok/common/base/container/array/hkarray.h:345
namespace ns_hkArray_pushBack_hknpIslandIdDiscriminant {
// src: PC_PDB_2019 0x1414b9320
class hkMemoryAllocator;
struct hkArrayUtil
{
    static void _reserveMore(hkMemoryAllocator& allocator, void* array, int elementSize);
};

struct hknpIslandIdDiscriminant;



template<class T, class Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    void pushBack(const T& item);
};
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

template<>
void hkArray<hkHandle<unsigned short, 65535u, hknpIslandIdDiscriminant>, hkContainerHeapAllocator>::pushBack(const hkHandle<unsigned short, 65535u, hknpIslandIdDiscriminant>& e)
{
    if (m_size == (m_capacityAndFlags & 0x3fffffff)) {
        hkArrayUtil::_reserveMore(hkContainerHeapAllocator_s_alloc, this, sizeof(hkHandle<unsigned short, 65535u, hknpIslandIdDiscriminant>));
    }
    std::copy_n(&e, 1, m_data + m_size);
    ++m_size;
}
}   // namespace ns_hkArray_pushBack_hknpIslandIdDiscriminant

// @f4 0x1414b93a0  Havok/common/base/container/array/hkarray.h:346
namespace ns_hkArray_hknpBodyIdPair_hkContainerHeapAllocator_reserve {
struct HashSlot;
struct HashTable;

struct LocalHashSlot
{
    uint32_t value;
};

struct LocalHashTable
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};

extern char hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserve(HashSlot*,void*,HashTable*,int,int);

LocalHashSlot* hkArray_hknpBodyIdPair_hkContainerHeapAllocator_reserve(LocalHashTable* table, LocalHashSlot* slot, int size)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < size)
    {
        const int doubled = count * 2;
        if (size < doubled)
            size = doubled;
        hkArrayUtil_reserve((HashSlot*)slot, &hkContainerHeapAllocator_s_alloc, (HashTable*)table, size, 8);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace ns_hkArray_hknpBodyIdPair_hkContainerHeapAllocator_reserve

// @f4 0x1414b9620  Havok/physics/physics/dynamics/simulation/deactivation/hknpDeactivationManager.inl:17
namespace ns_hknpDeactivationManager_setBodyDeactivation {

typedef hkHandle<unsigned int, 0x7fffffff, hknpConstraintIdDiscriminant> hknpConstraintId;

namespace hknpModifier
{
    struct ConstraintSolverCallbackInput
    {
        hknpConstraintId m_constraintId;   // 0x00
        uint16_t m_immediateId;    // 0x04
    };
}

struct _RTL_CRITICAL_SECTION_DEBUG;
struct _RTL_CRITICAL_SECTION
{
    _RTL_CRITICAL_SECTION_DEBUG* DebugInfo;
    long LockCount;
    long RecursionCount;
    void* OwningThread;
    void* LockSemaphore;
    unsigned long long SpinCount;
};

class hkCriticalSection
{
public:
    _RTL_CRITICAL_SECTION m_section;
};

struct hknpThreadSafetyCheck
{
    struct State
    {
        unsigned int m_numReaders : 5;
        unsigned int m_numWriters : 3;
        unsigned int m_writerThreadId : 24;
    };
    State m_state;
    hkCriticalSection m_criticalSection;
    hkBool m_enabled;

    void acquireReadAccess();
    void releaseReadAccess();
    void acquireWriteAccess();
    void releaseWriteAccess();

    template <int MODE>
    struct Accessor {
        hknpThreadSafetyCheck& m_owner;
        explicit Accessor(hknpThreadSafetyCheck& owner) : m_owner(owner) { if (MODE) m_owner.acquireWriteAccess(); else m_owner.acquireReadAccess(); }
        ~Accessor() { if (MODE) m_owner.releaseWriteAccess(); else m_owner.releaseReadAccess(); }
    };
};



class hkBlockStreamBase
{
public:
    class Block;
    class Range
    {
    public:
        Block* m_startBlock;
        unsigned short m_startByteLocation;
        unsigned short m_startBlockNumElements;
        int m_numElements;
    };
    class Stream
    {
    public:
        hkBlockStreamAllocator* m_allocator;
        int m_numTotalElements;
        Stream* m_blockStreamPpu;
        hkBool m_partiallyFreed;
        hkBool m_zeroNewBlocks;
        hkBool m_isLocked;
        hkBool m_spuWronglySentConsumedBlockStreamBack;
        hkInplaceArrayAligned16<Block*, 24, hkContainerHeapAllocator> m_blocks;
    };
};

template <class T> class hkBlockStream : public hkBlockStreamBase::Stream {};


struct hknpWorld;

struct hknpConstraintManager
{
    hknpWorld* m_world;
    hknpConstraint* m_constraintBuffer;
    unsigned int m_capacity;
    bool m_constraintBufferIsUserOwned;
    unsigned int m_firstDestroyedConstraintId;
    unsigned int m_firstFreeConstraintId;
    unsigned int m_numAllocatedConstraints;
    unsigned int m_numDestroyedConstraints;
    unsigned int m_peakConstraintId;
};

class hknpBody;
class hknpBodyManager;
class hknpMotionManager;

class hknpBody
{
public:
    __forceinline hkBool32 isValid() const { return m_flags.anyIsSet(3); }
    hkTransformf m_transform;
    hknpCollisionFlags m_flags;
    unsigned int m_collisionFilterInfo;
    const hknpShape* m_shape;
    hkAabb16 m_aabb;
    hknpBodyId m_id;
    hknpBodyId m_nextAttachedBodyId;
    hknpMotionId m_motionId;
    unsigned int m_broadPhaseId;
    hknpMaterialId m_materialId;
    hknpBodyQualityId m_qualityId;
    unsigned char m_timAngle;
    unsigned short m_maxTimDistance;
    unsigned short m_maxContactDistance;
    unsigned int m_indexIntoActiveListOrDeactivatedIslandId;
    hkHalf m_radiusOfComCenteredBoundingSphere;
    unsigned char m_spuFlags;
    unsigned char m_shapeSizeDiv16;
    hkPackedUnitVector<4> m_motionToBodyRotation;
    unsigned long long m_userData;
};


class hknpBodyManager
{
public:
    class PropertyBuffer;
    struct ScheduledBodyChange;
    __forceinline hkBool32 isBodyValid(hknpBodyId bodyId) const
    {
        return bodyId.value() < hkUint32(m_bodies.getCapacity()) && m_bodies[bodyId.value()].isValid();
    }
    hknpWorld* m_world;
    hknpMotionManager* m_motionManager;
    hkArray<hknpBody, hkContainerHeapAllocator> m_bodies;
    hkBool m_bodyBufferIsUserOwned;
    hknpBodyId m_firstFreeBodyId;
    hkArray<hkAabb16, hkContainerHeapAllocator> m_previousAabbs;
    hkArray<hkStringPtr, hkContainerHeapAllocator> m_bodyNames;
    hkMap<unsigned short, PropertyBuffer*, hkMapOperations<unsigned short>, hkContainerHeapAllocator> m_propertyMap;
    unsigned int m_numAllocatedBodies;
    unsigned int m_numMarkedBodies;
    unsigned int m_peakBodyIndex;
    hkArray<hknpBodyId, hkContainerHeapAllocator> m_activeBodyIds;
    hkArray<unsigned char, hkContainerHeapAllocator> m_bodyIdToCellIndexMap;
    hkArray<ScheduledBodyChange, hkContainerHeapAllocator> m_scheduledBodyChanges;
    hkArray<unsigned int, hkContainerHeapAllocator> m_scheduledBodyChangeIndices;
    hkArray<hknpBodyId, hkContainerHeapAllocator> m_bodiesToAddAsActive;
    hkArray<hknpBodyId, hkContainerHeapAllocator> m_bodiesToAddAsInactive;
};

class hknpMotionManager
{
public:
    struct CellData;
    hknpBodyManager* m_bodyManager;
    hkArray<hknpMotion, hkContainerHeapAllocator> m_motions;
    hkBool m_motionBufferIsUserOwned;
    hknpMotionId m_firstFreeMotionId;
    hknpMotionId m_firstMarkedMotionId;
    unsigned int m_numAllocatedMotions;
    unsigned int m_numMarkedMotions;
    unsigned int m_peakMotionIndex;
    hkArray<CellData, hkContainerHeapAllocator> m_activeMotionGrid;
    hkBool m_isLocked;
};

class hkIntSpaceUtil
{
public:
    hkVector4f m_bitOffsetLow;
    hkVector4f m_bitOffsetHigh;
    hkVector4f m_bitScale;
    hkVector4f m_bitScaleInv;
    hkAabb m_aabb;
};

class hkBitField : public hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int, hkContainerHeapAllocator> > > {};

class hknpShapeManager
{
public:
    struct MutableShapeInfo;
    hkArray<MutableShapeInfo*, hkContainerHeapAllocator> m_mutableShapeInfos;
    hkArray<MutableShapeInfo*, hkContainerHeapAllocator> m_freeMutableShapeInfos;
    hkBool m_isAnyShapeMutated;
};

class hknpSolverVelocity;
class hknpSolverSumVelocity;
class hknpDeactivationManager;
class hknpBodyQualityLibrary;
namespace hknpContactSolverType { enum Enum { DEFAULT_SOLVER }; }

typedef hkHandle<unsigned short, 0xffff, hknpIslandIdDiscriminant> hknpIslandId;
class hknpCollisionCacheRange : public hkBlockStreamBase::Range {};

class hknpDeactivatedIsland
{
public:
    struct ActivationInfo;
    hknpCollisionCacheRange m_inactiveCaches;
    hknpCollisionCacheRange m_inactiveChildCaches;
    hkArray<hknpBodyId, hkContainerHeapAllocator> m_bodyIds;
    hkArray<ActivationInfo, hkContainerHeapAllocator> m_activationListeners;
    hkArray<hknpBodyIdPair, hkContainerHeapAllocator> m_bodyPairsWithoutCache;
    hknpIslandId m_islandId;
    hknpIslandId m_nextConnectedIslandId;
    hknpIslandId m_headConnectedIslandId;
    unsigned short m_garbageIndex;
    hkBool m_useExclusiveCacheRanges;
    hkBool m_isMarkedForActivation;
};

class hknpDeactivationManager
{
public:
    void setBodyDeactivation(hknpBodyId bodyId, bool enableDeactivation);
    hknpWorld* m_world;
    hkArray<hknpDeactivationState, hkContainerHeapAllocator> m_deactivationStates;
    hkArray<hknpDeactivatedIsland*, hkContainerHeapAllocator> m_deactivatedIslands;
    hkArray<hknpIslandId, hkContainerHeapAllocator> m_freeIslandIds;
    hkPointerMap<unsigned long long, int, hkContainerHeapAllocator> m_bodyLinks;
    hkArray<hknpBodyId, hkContainerHeapAllocator> m_bodiesMarkedForDeactivation;
    hkArray<hknpIslandId, hkContainerHeapAllocator> m_islandsMarkedForActivation;
    hkArray<hknpDeactivatedIsland*, hkContainerHeapAllocator> m_newlyDeactivatedIslands;
    hkArray<hknpIslandId, hkContainerHeapAllocator> m_inactiveIslands;
    int m_totalGarbage;
    int m_garbageIterator;
    int m_garbageIteratorEnd;
    int m_largeIslandSize;
    hkArray<hknpBodyId, hkContainerHeapAllocator> m_newActivatedBodyIds;
    hkArray<hknpBodyIdPair, hkContainerHeapAllocator> m_activatedBodyPairsWithoutCache;
    hkArray<hknpCollisionCacheRange, hkContainerHeapAllocator> m_newActivatedCacheRanges;
};

struct hknpWorld : public hkReferencedObject
{
    __forceinline hkBool32 isDeactivationEnabled() const
    {
        hknpThreadSafetyCheck::Accessor<0> access(m_threadSafetyCheck);
        return m_deactivationEnabled;
    }

    hknpBodyManager m_bodyManager;
    hknpMotionManager m_motionManager;
    hknpConstraintManager m_constraintManager;
    hknpModifierManager* m_modifierManager;
    hkRefPtr<hkBlockStreamAllocator> m_persistentStreamAllocator;
    hkBlockStreamAllocator* m_stepLocalStreamAllocator;
    hknpSimulation* m_simulation;
    hknpSpaceSplitter* m_spaceSplitter;
    hknpBroadPhase* m_broadPhase;
    hkIntSpaceUtil m_intSpaceUtil;
    hkSimdFloat32 m_collisionTolerance;
    hknpCollisionCacheManager* m_collisionCacheManager;
    hknpCollisionDispatcher* m_collisionDispatcher;
    hknpCollisionQueryDispatcherBase* m_collisionQueryDispatcher;
    hkBool m_contactCachingEnabled;
    hkBlockStream<char> m_lastFrameContactData;
    hknpContactSolverType::Enum m_contactSolverType;
    hknpContactConstraintSolver* m_contactSolver;
    hknpConstraintAtomSolver* m_constraintAtomSolver;
    hknpSolverInfo m_solverInfo;
    hkBool m_enableSolverDynamicScheduling;
    hkArray<hknpSolverVelocity, hkContainerHeapAllocator> m_solverVelocities;
    hkArray<hknpSolverSumVelocity, hkContainerHeapAllocator> m_solverSumVelocities;
    hkBool m_deactivationEnabled;
    hknpDeactivationManager* m_deactivationManager;
    hkBool m_deleteCachesOnDeactivation;
    hknpWorldSignals m_signals;
    hkPrimaryCommandDispatcher* m_commandDispatcher;
    hkRefPtr<hkSecondaryCommandDispatcher> m_traceDispatcher;
    unsigned long long m_userData;
    hkVector4f m_gravity;
    hkRefPtr<hkReferencedObject> m_defaultModifierSet;
    hkRefPtr<hknpMaterialLibrary> m_materialLibrary;
    hkRefPtr<hknpMotionPropertiesLibrary> m_motionPropertiesLibrary;
    hkRefPtr<hknpBodyQualityLibrary> m_qualityLibrary;
    hkBitField m_dirtyMaterials;
    hkBitField m_dirtyQualities;
    hknpShapeManager m_shapeManager;
    hkRefPtr<hknpShapeTagCodec> m_shapeTagCodec;
    hknpNullShapeTagCodec* m_nullShapeTagCodec;
    hkRefPtr<hknpEventDispatcher> m_eventDispatcher;
    hkRefPtr<hknpInternalCommandProcessor> m_internalPhysicsCommandDispatcher;
    hkBool m_consistencyChecksEnabled;
    hknpPostCollideTask* m_postCollideTask;
    hknpPostSolveTask* m_postSolveTask;
    unsigned int m_simulationStage;
    hknpSimulationContext* m_simulationContext;
    hknpActionManager* m_actionManager;
    unsigned char m_simulationType;
    hkBool m_mergeEventsBeforeDispatch;
    unsigned char m_leavingBroadPhaseBehavior;
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;

    __forceinline const hknpBody& getBody(hknpBodyId bodyId) const
    {
        hknpThreadSafetyCheck::Accessor<0> access(m_threadSafetyCheck);
        return m_bodyManager.m_bodies[bodyId.value()];
    }

    __forceinline hkBool32 isBodyValid(hknpBodyId bodyId) const
    {
        hknpThreadSafetyCheck::Accessor<0> access(m_threadSafetyCheck);
        return m_bodyManager.isBodyValid(bodyId);
    }

    __forceinline const hknpMotion& getMotion(hknpMotionId motionId) const
    {
        hknpThreadSafetyCheck::Accessor<0> access(m_threadSafetyCheck);
        return m_motionManager.m_motions[static_cast<int>(motionId.m_value)];
    }
};

// src: PC_PDB_2019 0x1414b9620
void hknpDeactivationManager::setBodyDeactivation(hknpBodyId bodyId, bool enableDeactivation)
{
    const hknpBody& body = m_world->getBody(bodyId);
    if (body.m_flags.anyIsSet(2)) {
        if (enableDeactivation) {
            if (m_deactivationStates[static_cast<int>(body.m_motionId.value())].m_numDeactivationChecks == 0xff)
                m_deactivationStates[static_cast<int>(body.m_motionId.value())].m_numDeactivationChecks = 0;
        } else {
            m_deactivationStates[static_cast<int>(body.m_motionId.value())].m_numDeactivationChecks = 0xff;
            if (!body.m_flags.anyIsSet(8)) {
                hknpIslandId islandId = m_deactivatedIslands[static_cast<unsigned short>(body.m_indexIntoActiveListOrDeactivatedIslandId)]->m_headConnectedIslandId;
                do {
                    hknpDeactivatedIsland* island = m_deactivatedIslands[islandId.value()];
                    if (!island->m_isMarkedForActivation) {
                        island->m_isMarkedForActivation = true;
                        m_islandsMarkedForActivation.pushBack(islandId);
                    }
                    islandId = island->m_nextConnectedIslandId;
                } while (islandId.isValid());
            }
        }
    }
}
}   // namespace ns_hknpDeactivationManager_setBodyDeactivation

// @f4 0x1414b98c0  Havok/physics/physics/dynamics/body/hknpBodyManager.inl:203
namespace ns_hknpBodyManager_setScheduledBodyFlags {
struct hknpBodyId
{
    uint32_t value;
};

struct hkFlags_ScheduledBodyFlagsEnum
{
    uint16_t value;
};

struct ScheduledBodyChange
{
    uint32_t m_bodyId;
    uint16_t m_scheduledBodyFlags;
    uint8_t pad06[2];
};

extern unsigned char hkContainerHeapAllocator_s_alloc[];

extern "C" void hkArrayUtil_reserveMore(void*, void*, int);
extern "C" void hknpBodyManager_ScheduledBodyChange_clear(ScheduledBodyChange*);

struct hknpBodyManager
{
    uint8_t pad00[0x88];
    ScheduledBodyChange* m_scheduledBodyChanges;
    uint32_t m_scheduledBodyChangesCount;
    uint32_t m_scheduledBodyChangesCapacityAndFlags;
    uint32_t m_peakBodyIndex;
    uint8_t pad98[8];
    hknpBodyId* m_bodyIdToCellIndexMap;

    void setScheduledBodyFlags(hknpBodyId bodyId, hkFlags_ScheduledBodyFlagsEnum flags);
};

// src: PC_PDB_2019 0x1414b98c0
void hknpBodyManager::setScheduledBodyFlags(hknpBodyId bodyId, hkFlags_ScheduledBodyFlagsEnum flags)
{
    hknpBodyId* map = *(hknpBodyId**)((uint8_t*)this + 0x98);
    int64_t bodyIndex = (int64_t)(int32_t)bodyId.value;
    hknpBodyId* entry = &map[bodyIndex];
    int32_t changeIndex = (int32_t)entry->value;

    if (changeIndex != 0x7fffffff)
    {
        int64_t scaled = (int64_t)changeIndex + (int64_t)changeIndex * 2;
        ScheduledBodyChange* changes = *(ScheduledBodyChange**)((uint8_t*)this + 0x88);
        ((ScheduledBodyChange*)((uint8_t*)changes + scaled * 4))->m_scheduledBodyFlags |= flags.value;
        return;
    }

    entry->value = *(uint32_t*)((uint8_t*)this + 0x90);

    ScheduledBodyChange* changes = (ScheduledBodyChange*)((uint8_t*)this + 0x88);
    int32_t count = *(int32_t*)((uint8_t*)changes + 8);

    if (count == (*(uint32_t*)((uint8_t*)changes + 12) & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, changes, 12);

    int64_t count64 = (int64_t)(int32_t)*(int32_t*)((uint8_t*)changes + 8);
    int64_t scaled = count64 + count64 * 2;
    ScheduledBodyChange* change = (ScheduledBodyChange*)((uint8_t*)*(ScheduledBodyChange**)changes + scaled * 4);
    *(int32_t*)((uint8_t*)changes + 8) = (int32_t)(count64 + 1);
    hknpBodyManager_ScheduledBodyChange_clear(change);
    change->m_bodyId = bodyId.value;
    change->m_scheduledBodyFlags |= flags.value;
}
}   // namespace ns_hknpBodyManager_setScheduledBodyFlags

// @f4 0x1414b9980  Havok/physics/physics/dynamics/body/hknpBody.inl:126
namespace ns_hknpBody_setShape {
// hkReferencedObject reference counting is on (a bool set when the memory system is multithreaded-safe)
extern bool hknpBody_s_isShapeReferenceCountingEnabled;

// src: Havok (hkReferencedObject, reduced: 16-bit reference count in the low half of the word at +8, memory size
// and flags in the high half; a size of 0 marks an object that is never freed)
class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void Unk01();
    virtual void getClassType();
    virtual void deleteThisReferencedObject() const;   // slot 3

    void addReference() const
    {
        if (hknpBody_s_isShapeReferenceCountingEnabled && m_memSizeAndFlags != 0)
        {
            long oldValue;
            long newValue;
            do
            {
                oldValue = m_countAndSize;
                newValue = ((oldValue + 1) ^ oldValue) & 0xffff ^ oldValue;
            } while (_InterlockedCompareExchange(&m_countAndSize, newValue, oldValue) != oldValue);
        }
    }

    void removeReference() const
    {
        if (hknpBody_s_isShapeReferenceCountingEnabled && m_memSizeAndFlags != 0)
        {
            long oldValue;
            long newValue;
            do
            {
                oldValue = m_countAndSize;
                newValue = ((oldValue - 1) ^ oldValue) & 0xffff ^ oldValue;
            } while (_InterlockedCompareExchange(&m_countAndSize, newValue, oldValue) != oldValue);
            if ((short)newValue == 0)
                deleteThisReferencedObject();
        }
    }

    union
    {
        mutable volatile long m_countAndSize;   // 08
        struct
        {
            short m_referenceCount;             // 08
            unsigned short m_memSizeAndFlags;   // 0a
        };
    };
};

// src: PC_PDB_2019 (hknpShape)
class hknpShape : public hkReferencedObject
{
public:
    virtual void getType();
    virtual int calcSize() const;   // slot 5

    unsigned short m_flags;         // 10
};

// src: PC_PDB_2019 (hknpBody, the fields used here)
class hknpBody
{
public:
    enum SpuFlagsEnum
    {
        FORCE_NARROW_PHASE_PPU = 1
    };

    void setShape(const hknpShape* shape);

    float m_transform[16];                  // 00 hkTransformf
    unsigned int m_flags;                   // 40
    unsigned int m_collisionFilterInfo;     // 44
    const hknpShape* m_shape;               // 48
    unsigned short m_aabb[8];               // 50 hkAabb16
    unsigned int m_id;                      // 60
    unsigned int m_nextAttachedBodyId;      // 64
    unsigned int m_motionId;                // 68
    unsigned int m_broadPhaseId;            // 6c
    unsigned short m_materialId;            // 70
    unsigned char m_qualityId;              // 72
    unsigned char m_timAngle;               // 73
    unsigned short m_maxTimDistance;        // 74
    unsigned short m_maxContactDistance;    // 76
    unsigned int m_indexIntoActiveListOrDeactivatedIslandId;   // 78
    unsigned short m_radiusOfComCenteredBoundingSphere;        // 7c hkHalf
    unsigned char m_spuFlags;               // 7e
    unsigned char m_shapeSizeDiv16;         // 7f
};

// src: PC_PDB_2019 0x1414b9980 (Havok/Physics/Physics/Dynamics/World/hknpWorldBodyCommands.cpp)
// Replaces the body's shape, keeping the reference counts, and records the shape's size for the SPU.
void hknpBody::setShape(const hknpShape* shape)
{
    const hknpShape* oldShape = m_shape;
    m_shape = shape;
    if (shape)
    {
        shape->addReference();
        int shapeSize = shape->calcSize();
        m_shapeSizeDiv16 = (unsigned char)(shapeSize >> 4);
        // large shapes, and shapes with flag 0x400 (its name is not known), are not handled on the SPU
        if (shapeSize > 0x800 || (shape->m_flags & 0x400))
            m_spuFlags |= FORCE_NARROW_PHASE_PPU;
    }
    else
    {
        m_shapeSizeDiv16 = 0;
    }
    if (oldShape)
        oldShape->removeReference();
}
}   // namespace ns_hknpBody_setShape

// @f4 0x1414b9a60  Havok/common/base/container/array/hkarray.h:348
namespace ns_hkArray_hknpBodyIdPair_hkContainerHeapAllocator_setSize {
class hkMemoryAllocator {};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
struct LocalAlloc {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};
struct Elem {
    uint8_t unk00[8];
};
template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    void setSize(int n);
};

// src: PC_PDB_2019 0x1414b9a60
template <>
void hkArray<Elem, LocalAlloc>::setSize(int size) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < size) {
        int cap2 = 2 * cap;
        int newCap = (size < cap2) ? cap2 : size;
        hkArrayUtil::_reserve(LocalAlloc::get(), this, newCap, static_cast<int>(sizeof(Elem)));
    }
    m_size = size;
}
}   // namespace ns_hkArray_hknpBodyIdPair_hkContainerHeapAllocator_setSize
