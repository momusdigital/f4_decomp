// Functions of Havok/physics/physics/extensions/charactercontrol/proxy/hknpCharacterProxy in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <new>
#include <Windows.h>
#include <stddef.h>
#include <stdint.h>
#include "shared/hkObj.h"
#include "shared/hknpConstraintIdDiscriminant.h"
#include "shared/hknpStepInput.h"
#include "havok_base.h"
#include "shared/Vector4.h"
#include "shared/hkSlot.h"
#include "hknpCollisionTypes.h"
#include "shared/hkBitFieldStorage.h"
#include "shared/hkBitFieldBase.h"
#include "shared/hkPtrAndInt.h"
#include "shared/hkSignal2.h"
#include "hkAabb16.h"
#include "shared/hkSignal.h"
#include "shared/hknpBroadPhase.h"
#include "shared/hknpCollisionQueryContext.h"
#include "shared/hknpDeactivationState.h"
#include "shared/hknpQueryFilterData.h"
#include "shared/hknpShapeQueryInfo.h"
#include "shared/hknpSimulation.h"
#include "hknpSolverInfo.h"
#include "types/hkLocalFrame.h"
#include "types/hkSurfaceConstraintInteraction.h"
#include "types/hknpMaterialLibrary.h"
#include "types/hkSimplePropertyValue.h"

// @f4 0x141a6c0a0  Havok/common/base/math/functions/sse/hkssemathfuncs.inl:1415
namespace ns_hkMath_quadCos_hknpCharacterProxy {
extern "C" __declspec(align(16)) const float hkMath_hkSse_sinCoeff0[4];
extern "C" const __m128 hkMath_hkSse_sinCoeff1;
extern "C" const __m128 hkMath_hkSse_sinCoeff2;
extern "C" __declspec(align(16)) const float hkMath_hkSse_cosCoeff0[4];
extern "C" const __m128 hkMath_hkSse_cosCoeff1;
extern "C" const __m128 hkMath_hkSse_cosCoeff2;
extern "C" const __m128 hkMath_hkSse_signMask;
extern "C" const __m128 hkMath_hkSse_fourOverPi;
extern "C" const __m128 hkMath_hkSse_DP1;
extern "C" const __m128 hkMath_hkSse_DP2;
extern "C" const __m128 hkMath_hkSse_DP3;
extern "C" const __m128 hkMath_hkSse_floatOne;
extern "C" __declspec(align(16)) const float hkMath_hkSse_floatHalf[4];
extern "C" const __m128i hkMath_hkSse_intOne;

namespace hkMath {

// src: PC_PDB_2019 0x141a6c0a0
__m128 quadCos(const __m128& inX) {
    __m128 x = _mm_andnot_ps(hkMath_hkSse_signMask, inX);
    __m128 y = _mm_mul_ps(x, hkMath_hkSse_fourOverPi);

    __m128i one = hkMath_hkSse_intOne;
    __m128i two = _mm_add_epi32(one, one);
    __m128i four = _mm_add_epi32(two, two);

    __m128i emm2 = _mm_cvttps_epi32(y);
    emm2 = _mm_add_epi32(emm2, one);
    emm2 = _mm_andnot_si128(one, emm2);
    y = _mm_cvtepi32_ps(emm2);

    emm2 = _mm_sub_epi32(emm2, two);

    __m128i emm0 = _mm_andnot_si128(emm2, four);
    emm0 = _mm_slli_epi32(emm0, 29);

    emm2 = _mm_and_si128(emm2, two);
    emm2 = _mm_cmpeq_epi32(emm2, _mm_setzero_si128());

    __m128 sign_bit = _mm_castsi128_ps(emm0);
    __m128 poly_mask = _mm_castsi128_ps(emm2);

    __m128 xmm1 = _mm_mul_ps(y, hkMath_hkSse_DP1);
    __m128 xmm2 = _mm_mul_ps(y, hkMath_hkSse_DP2);
    __m128 xmm3 = _mm_mul_ps(y, hkMath_hkSse_DP3);
    x = _mm_add_ps(x, xmm1);
    x = _mm_add_ps(x, xmm2);
    x = _mm_add_ps(x, xmm3);

    __m128 z = _mm_mul_ps(x, x);
    __m128 y1 = _mm_load_ps(hkMath_hkSse_cosCoeff0);
    y1 = _mm_mul_ps(y1, z);
    y1 = _mm_add_ps(y1, hkMath_hkSse_cosCoeff1);
    y1 = _mm_mul_ps(y1, z);
    y1 = _mm_add_ps(y1, hkMath_hkSse_cosCoeff2);
    y1 = _mm_mul_ps(y1, z);
    y1 = _mm_mul_ps(y1, z);
    __m128 tmp = _mm_mul_ps(_mm_load_ps(hkMath_hkSse_floatHalf), z);
    y1 = _mm_sub_ps(y1, tmp);
    y1 = _mm_add_ps(y1, hkMath_hkSse_floatOne);

    __m128 y2 = _mm_load_ps(hkMath_hkSse_sinCoeff0);
    y2 = _mm_mul_ps(y2, z);
    y2 = _mm_add_ps(y2, hkMath_hkSse_sinCoeff1);
    y2 = _mm_mul_ps(y2, z);
    y2 = _mm_add_ps(y2, hkMath_hkSse_sinCoeff2);
    y2 = _mm_mul_ps(y2, z);
    y2 = _mm_mul_ps(y2, x);
    y2 = _mm_add_ps(y2, x);

    xmm3 = poly_mask;
    y2 = _mm_and_ps(xmm3, y2);
    y1 = _mm_andnot_ps(xmm3, y1);
    y1 = _mm_or_ps(y2, y1);

    y1 = _mm_min_ps(y1, hkMath_hkSse_floatOne);
    y1 = _mm_xor_ps(y1, sign_bit);
    return y1;
}

}  // namespace hkMath
}   // namespace ns_hkMath_quadCos_hknpCharacterProxy

// @f4 0x141a6c1d0  Havok/common/base/math/functions/sse/hkssemathfuncs.inl:2124
namespace ns_hkMath_cos_hknpCharacterProxy {
extern "C" const __m128 hkMath_hkSse_sinCoeff0;
extern "C" const __m128 hkMath_hkSse_sinCoeff1;
extern "C" const __m128 hkMath_hkSse_sinCoeff2;
extern "C" const __m128 hkMath_hkSse_cosCoeff0;
extern "C" const __m128 hkMath_hkSse_cosCoeff1;
extern "C" const __m128 hkMath_hkSse_cosCoeff2;
extern "C" const __m128 hkMath_hkSse_signMask;
extern "C" const __m128 hkMath_hkSse_fourOverPi;
extern "C" const __m128 hkMath_hkSse_DP1;
extern "C" const __m128 hkMath_hkSse_DP2;
extern "C" const __m128 hkMath_hkSse_DP3;
extern "C" const __m128 hkMath_hkSse_floatOne;
extern "C" const __m128 hkMath_hkSse_floatHalf;
extern "C" const __m128i hkMath_hkSse_intOne;

namespace hkMath {

__forceinline __m128 quadCosInl(const __m128& inX) {
    __m128 x = _mm_andnot_ps(hkMath_hkSse_signMask, inX);
    __m128 y = _mm_mul_ps(x, hkMath_hkSse_fourOverPi);

    __m128i one = hkMath_hkSse_intOne;
    __m128i two = _mm_add_epi32(one, one);
    __m128i four = _mm_add_epi32(two, two);

    __m128i emm2 = _mm_cvttps_epi32(y);
    emm2 = _mm_add_epi32(emm2, one);
    emm2 = _mm_andnot_si128(one, emm2);
    y = _mm_cvtepi32_ps(emm2);

    emm2 = _mm_sub_epi32(emm2, two);

    __m128i emm0 = _mm_andnot_si128(emm2, four);
    emm0 = _mm_slli_epi32(emm0, 29);

    emm2 = _mm_and_si128(emm2, two);
    emm2 = _mm_cmpeq_epi32(emm2, _mm_setzero_si128());

    __m128 sign_bit = _mm_castsi128_ps(emm0);
    __m128 poly_mask = _mm_castsi128_ps(emm2);

    __m128 xmm1 = _mm_mul_ps(y, hkMath_hkSse_DP1);
    __m128 xmm2 = _mm_mul_ps(y, hkMath_hkSse_DP2);
    __m128 xmm3 = _mm_mul_ps(y, hkMath_hkSse_DP3);
    x = _mm_add_ps(x, xmm1);
    x = _mm_add_ps(x, xmm2);
    x = _mm_add_ps(x, xmm3);

    __m128 z = _mm_mul_ps(x, x);
    __m128 y1 = hkMath_hkSse_cosCoeff0;
    y1 = _mm_mul_ps(y1, z);
    y1 = _mm_add_ps(y1, hkMath_hkSse_cosCoeff1);
    y1 = _mm_mul_ps(y1, z);
    y1 = _mm_add_ps(y1, hkMath_hkSse_cosCoeff2);
    y1 = _mm_mul_ps(y1, z);
    y1 = _mm_mul_ps(y1, z);
    __m128 tmp = _mm_mul_ps(z, hkMath_hkSse_floatHalf);
    y1 = _mm_sub_ps(y1, tmp);
    y1 = _mm_add_ps(y1, hkMath_hkSse_floatOne);

    __m128 y2 = hkMath_hkSse_sinCoeff0;
    y2 = _mm_mul_ps(y2, z);
    y2 = _mm_add_ps(y2, hkMath_hkSse_sinCoeff1);
    y2 = _mm_mul_ps(y2, z);
    y2 = _mm_add_ps(y2, hkMath_hkSse_sinCoeff2);
    y2 = _mm_mul_ps(y2, z);
    y2 = _mm_mul_ps(y2, x);
    y2 = _mm_add_ps(y2, x);

    xmm3 = poly_mask;
    y2 = _mm_and_ps(xmm3, y2);
    y1 = _mm_andnot_ps(xmm3, y1);
    y1 = _mm_or_ps(y2, y1);

    y1 = _mm_min_ps(y1, hkMath_hkSse_floatOne);
    y1 = _mm_xor_ps(y1, sign_bit);
    return y1;
}

}  // namespace hkMath

// src: PC_PDB_2019 0x141a6c1d0
namespace hkMath {
float cos(float r) {
    __m128 rr = _mm_load_ss(&r);
    return _mm_cvtss_f32(hkMath::quadCosInl(rr));
}

}  // namespace hkMath
}   // namespace ns_hkMath_cos_hknpCharacterProxy

// @f4 0x141a6dfc0  Havok/physics/physics/extensions/charactercontrol/proxy/hknpCharacterProxy.cpp:686
namespace ns_hknpCharacterProxy_applyDeferredUpdates {
extern uint32_t hkMonitorStream_m_instance;
extern const char str_TtCharacterProxyDeferredUpdate[];
extern const char str_Et[];
extern void* imp_TlsGetValue;


class hkAabb16;
struct hknpWorld
{
    uint8_t pad0[0x38];
    hkAabb16* m_solver;
};

struct hknpCharacterProxyInternals
{
    uint8_t pad0[1];
};

struct ProfileScope
{
    const char* m_name;
    uint32_t m_ticks;
    uint8_t pad0c[4];
};

struct ProfileContext
{
    uint8_t pad0[8];
    ProfileScope* m_current;
    uint8_t pad10[8];
    ProfileScope* m_end;
};

struct ObjectInteraction
{
    hknpBodyId m_bodyId;
    uint8_t pad04[0xc];
    hkVector4f m_impulse;
    hkVector4f m_position;
};

struct hkArrayBaseObjectInteraction
{
    ObjectInteraction* m_data;
    int32_t m_count;
    int32_t m_capacity;
};

struct hkArrayObjectInteraction
{
    hkArrayBaseObjectInteraction m_base;
};

void hknpWorld_applyBodyImpulseAt(hknpWorld* world, hknpBodyId bodyId, const hkVector4f& impulse, const hkVector4f& position);
hknpCharacterProxyInternals* hknpCharacterProxy_getInternals(hknpCharacterProxyInternals* proxy);
void hknpCharacterProxyInternals_updatePhantom(hknpCharacterProxyInternals* internals);

class hknpCharacterProxy
{
public:
    void applyDeferredUpdates(const hkArrayObjectInteraction& objectInteractions);

    uint8_t pad0[0x38];
    hknpWorld* m_world;
};

static inline void* TlsGetValue(uint32_t index)
{
    return ((void* (__stdcall *)(uint32_t))imp_TlsGetValue)(index);
}

static inline void PushScope(ProfileContext* context, const char* name)
{
    ProfileScope* scope = context->m_current;
    if (scope < context->m_end)
    {
        scope->m_name = name;
        uint64_t ticks = __rdtsc();
        scope->m_ticks = (uint32_t)ticks;
        context->m_current = scope + 1;
    }
}

// src: PC_PDB_2019 0x141a6dfc0
void hknpCharacterProxy::applyDeferredUpdates(const hkArrayObjectInteraction& objectInteractions)
{
    ProfileContext* context = (ProfileContext*)TlsGetValue(hkMonitorStream_m_instance);
    PushScope(context, str_TtCharacterProxyDeferredUpdate);

    for (int32_t index = 0; index < objectInteractions.m_base.m_count; ++index)
    {
        ObjectInteraction* interaction = &objectInteractions.m_base.m_data[index];
        hknpWorld_applyBodyImpulseAt(m_world, interaction->m_bodyId, interaction->m_impulse, interaction->m_position);
    }

    hknpCharacterProxyInternals* internals = hknpCharacterProxy_getInternals((hknpCharacterProxyInternals*)this);
    hknpCharacterProxyInternals_updatePhantom(internals);

    context = (ProfileContext*)TlsGetValue(hkMonitorStream_m_instance);
    PushScope(context, str_Et);
}
}   // namespace ns_hknpCharacterProxy_applyDeferredUpdates

// @f4 0x141a6e0d0  Havok/physics/physics/extensions/charactercontrol/proxy/hknpCharacterProxy.cpp:875
namespace ns_hknpCharacterProxy_setShape {
extern const hkTransformf g_vectorfConstants_29_m128_f32_0;



class hknpWorld
{
public:
    void setBodyShape(hknpBodyId bodyId, const hknpShape* shape);
};

class hknpCharacterProxyInternals;

class hknpCharacterProxy : public hkReferencedObject
{
public:
    struct Contact
    {
        char m_pad[0x40];
    };

    void setShape(const hknpShape* shape);

    hkArray<Contact> m_manifold;          // +0x10
    const hknpShape* m_shape;             // +0x20
    unsigned __int64 m_userData;          // +0x28
    hknpBodyId m_bodyId;                  // +0x30
    unsigned int m_collisionFilterInfo;   // +0x34
    hknpWorld* m_world;                   // +0x38
    hkTransformf m_transform;             // +0x40
    hkAabb m_aabb;                        // +0x80

protected:
    static hknpCharacterProxyInternals* __cdecl getInternals(hknpCharacterProxy* proxy);
};

class hknpCharacterProxyInternals
{
public:
    void fireContactRemoved(const hknpCharacterProxy::Contact& contact) const;
    void fireShapeChanged(const hknpShape* shape) const;
};

// src: PC_PDB_2019 0x141a6e0d0
void hknpCharacterProxy::setShape(const hknpShape* shape)
{
    shape->addReference();
    if (m_bodyId.isValid())
    {
        m_world->setBodyShape(m_bodyId, shape);
    }
    if (m_shape)
    {
        m_shape->removeReference();
    }
    m_shape = shape;
    shape->calcAabb(g_vectorfConstants_29_m128_f32_0, m_aabb);

    hknpCharacterProxyInternals* internals = getInternals(this);
    for (int i = 0; i < m_manifold.getSize(); ++i)
    {
        internals->fireContactRemoved(m_manifold[i]);
    }
    m_manifold.clear();
    internals->fireShapeChanged(shape);
}
}   // namespace ns_hknpCharacterProxy_setShape

// @f4 0x141a6e200  Havok/physics/physics/extensions/charactercontrol/proxy/hknpCharacterProxy.cpp:961
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpCharacterProxy_addCharacterProperty {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// body: rebuilt from the listing and PDB layouts (no SDK source for hknp); throw() on declarations drops the EH frame; the property is built before the acquire and in its own scope so the release compiles as a tail jump
// target: ?addCharacterProperty@hknpCharacterProxy@@IEAAXXZ
// unit:   -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuPhysics/Physics/hknpPhysics.h -Gd -TP
// source: Havok/Physics/Physics/Extensions/CharacterControl/Proxy/hknpCharacterProxy.cpp (submit form: comments, line map and layout checks left out; full header: hklayout.h)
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
class hknpAction;
class hknpActionManager;
struct hknpBodyCinfo;
struct hknpBodyIdBaseDiscriminant;
struct hknpBodyIdPair;
class hknpBodyManager;
struct hknpBodyQualityIdBaseDiscriminant;
class hknpBodyQualityLibrary;
class hknpBroadPhaseConfig;
class hknpCharacterProxy;
class hknpCharacterProxyListener;
struct hknpCharacterProxyProperty;
struct hknpClosestPointsQuery;
class hknpCollisionCacheManager;
class hknpCollisionCacheRange;
class hknpCollisionCacheStream;
class hknpCollisionDetector;
class hknpCollisionDispatcher;
class hknpCollisionFilter;
class hknpCollisionQueryCollector;
class hknpCollisionQueryDispatcherBase;
class hknpCommandGrid;
class hknpConstraint;
class hknpConstraintAtomSolver;
class hknpConstraintCinfo;
class hknpConstraintManager;
class hknpConstraintSolver;
class hknpContactConstraintSolver;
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
class hknpEventDispatcher;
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
class hknpCharacterProxy : public hkReferencedObject
{
public:
	struct Contact;
	struct TriggerShape;
protected:
	void addCharacterProperty() throw();
public:
	hkArray<hknpCharacterProxy::Contact,hkContainerHeapAllocator> m_manifold;
	const hknpShape* m_shape;
	unsigned __int64 m_userData;
	hknpBodyId m_bodyId;
	unsigned int m_collisionFilterInfo;
	hknpWorld* m_world;
	hkTransformf m_transform;
	hkAabb m_aabb;
	hkVector4f m_velocity;
	hkVector4f m_lastDisplacement;
	float m_dynamicFriction;
	float m_staticFriction;
	hkVector4f m_up;
	float m_keepDistance;
	float m_keepContactTolerance;
	float m_contactAngleSensitivity;
	int m_userPlanes;
	float m_maxCharacterSpeedForSolver;
	float m_characterStrength;
	float m_characterMass;
	hkArray<hknpCharacterProxyListener *,hkContainerHeapAllocator> m_listeners;
	hkArray<hknpCharacterProxy::TriggerShape,hkContainerHeapAllocator> m_overlappingTriggers;
	float m_maxSlopeCosine;
	float m_penetrationRecoverySpeed;
	int m_maxCastIterations;
	hkBool m_refreshManifoldInCheckSupport;
};
struct hknpBodyIdBaseDiscriminant
{
};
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
	template<class T0> void setProperty(hknpBodyId, unsigned short, T0 const &) throw();   // callee 0x141a6f4b0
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
	void acquireWriteAccess() throw();
	void releaseWriteAccess() throw();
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
struct hknpCharacterProxyProperty
{
    hknpCharacterProxy* m_proxy;
};
struct hkl_WriteCheck
{
    hknpThreadSafetyCheck* m_check;
    hkl_WriteCheck(hknpThreadSafetyCheck* check) : m_check(check) {}
    void acquire() { m_check->acquireWriteAccess(); }
    ~hkl_WriteCheck() throw() { m_check->releaseWriteAccess(); }
};

void hknpCharacterProxy::addCharacterProperty() throw()
{
    hknpWorld* world = m_world;
    hknpBodyId bid = m_bodyId;
    hkl_WriteCheck wc(&world->m_threadSafetyCheck);
    {
        hknpCharacterProxyProperty prop;
        prop.m_proxy = this;
        wc.acquire();
        world->m_bodyManager.setProperty(bid, (unsigned short)0xf001, prop);
    }
}
}   // namespace ns_hknpCharacterProxy_addCharacterProperty
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141a6e260  Havok/physics/physics/extensions/charactercontrol/proxy/hknpCharacterProxy.cpp:97
namespace ns_hknpCharacterProxy_getInternals {
// src: PC_PDB_2019 0x141a6e260  static hknpCharacterProxyInternals* hknpCharacterProxy::getInternals(hknpCharacterProxy* proxy)
struct hknpCharacterProxy_getInternals
{
    hknpCharacterProxy_getInternals();
};

hknpCharacterProxy_getInternals::hknpCharacterProxy_getInternals()
{
}
}   // namespace ns_hknpCharacterProxy_getInternals

// @f4 0x141a6e270  Havok/physics/physics/extensions/charactercontrol/proxy/hknpCharacterProxy.cpp:407
namespace ns_hknpCharacterProxyInternals_QueryCollector_ctor {
extern void* const hknpCollisionQueryCollector_vftable[];
extern void* const hknpCharacterProxyInternals_QueryCollector_vftable[];
extern __m128 g_vectorfConstants_34_m128_f32_0;

struct hknpAllHitsCollector
{
    uint64_t unk00;
    uint32_t m_hints;
};

struct QueryCollector
{
    void* vfptr;
    uint32_t m_hints;
    __m128 unk10;
    void* items;
    uint32_t m_triggerHits_m_size;
    uint32_t unk2c;
    uint64_t storage[8];
    const hknpAllHitsCollector* source;
    void* context;
    uint8_t flags;
};

QueryCollector* hknpCharacterProxyInternals_QueryCollector_ctor(QueryCollector* self,
                                         hknpAllHitsCollector* collector,
                                         void* materialLibrary,
                                         bool collectTriggerHits)
{
    self->vfptr = (void*)hknpCollisionQueryCollector_vftable;
    self->m_hints = 0;
    (&self->unk10)[0] = g_vectorfConstants_34_m128_f32_0;
    self->vfptr = (void*)hknpCharacterProxyInternals_QueryCollector_vftable;
    self->m_triggerHits_m_size = 0;
    self->unk2c = 0x80000004;
    (&self->items)[0] = self->storage;
    self->source = collector;
    (&self->context)[0] = materialLibrary;
    (&self->flags)[0] = collectTriggerHits;
    self->m_hints = self->source->m_hints;
    return self;
}
}   // namespace ns_hknpCharacterProxyInternals_QueryCollector_ctor

// @f4 0x141a6e2e0  Havok/physics/physics/extensions/charactercontrol/proxy/hknpCharacterProxy.cpp:414
namespace ns_hknpCharacterProxyInternals_QueryCollector_addHit {
// src: PC_PDB_2019 0x141a6e2e0
class hkMemoryAllocator;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc; // hkContainerHeapAllocator::s_alloc

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int elemSize);
};

template <class T> class hkArray
{
public:
    T& expandOne()
    {
        if (m_size == (m_capacityAndFlags & 0x3fffffff))
            hkArrayUtil::_reserveMore(hkContainerHeapAllocator_s_alloc, this, sizeof(T));
        return m_data[m_size++];
    }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};



class hknpMaterialLibrary
{
public:
    char pad00[0x28];
    hknpMaterial* m_entries; // +0x28
};

struct hknpCollisionResult
{
    struct BodyInfo
    {
        hknpBodyId m_bodyId;          // +0x00
        unsigned short m_shapeMaterialId; // +0x04
        unsigned short pad06;
        unsigned int m_shapeKey;      // +0x08
        char pad0c[0x0c];
    };
    float m_position[4];
    float m_normal[4];
    float m_fraction;       // +0x20
    char pad24[4];
    BodyInfo m_queryBodyInfo; // +0x28
    BodyInfo m_hitBodyInfo;   // +0x40
    int m_queryType;
    unsigned int m_hitResult;
};

class hknpCollisionQueryCollector
{
public:
    virtual ~hknpCollisionQueryCollector();
    virtual void reset();
    virtual void Fn02();
    virtual void addHit(const hknpCollisionResult& hit); // slot 3
    char pad08[0x18];
};

class hknpAllHitsCollector : public hknpCollisionQueryCollector {};


namespace hknpCharacterProxyInternals {

struct TriggerHit
{
    TriggerHit(hknpBodyId bodyId, unsigned int shapeKey, bool type, float fraction)
        : m_bodyId(bodyId), m_shapeKey(shapeKey), m_type(type), m_fraction(fraction) {}
    hknpBodyId m_bodyId;
    unsigned int m_shapeKey;
    hkBool m_type;
    float m_fraction;
};

class QueryCollector : public hknpCollisionQueryCollector
{
public:
    virtual void addHit(const hknpCollisionResult& hit);
    hkArray<TriggerHit> m_triggerHits;    // +0x20 (inplace 4)
    TriggerHit m_storage[4];
    hknpAllHitsCollector* m_collector;    // +0x70
    const hknpMaterialLibrary* m_materialLibrary; // +0x78
    bool m_collectTriggerHits;            // +0x80
};

void QueryCollector::addHit(const hknpCollisionResult& hit)
{
    const hknpMaterial& material = m_materialLibrary->m_entries[hit.m_hitBodyInfo.m_shapeMaterialId];
    if (material.m_triggerType == 0)
    {
        m_collector->addHit(hit);
        return;
    }
    if (m_collectTriggerHits)
        new (&m_triggerHits.expandOne()) TriggerHit(hit.m_hitBodyInfo.m_bodyId, hit.m_hitBodyInfo.m_shapeKey, true, hit.m_fraction);
}

}
}   // namespace ns_hknpCharacterProxyInternals_QueryCollector_addHit

// @f4 0x141a6e390  Havok/physics/physics/extensions/charactercontrol/proxy/hknpCharacterProxy.cpp:431
namespace ns_hknpCharacterProxyInternals_QueryCollector_hasHit {
struct hknpAllHitsCollector {
    virtual void unk00();
    virtual void unk08();
    virtual void reset();
    virtual void addHit();
    virtual void hasHit();
};

struct QueryCollector {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    hknpAllHitsCollector* object;
};

void hknpCharacterProxyInternals_QueryCollector_hasHit(QueryCollector* holder)
{
    holder->object->hasHit();
}
}   // namespace ns_hknpCharacterProxyInternals_QueryCollector_hasHit

// @f4 0x141a6e3b0  Havok/physics/physics/extensions/charactercontrol/proxy/hknpCharacterProxy.cpp:436
namespace ns_hknpCharacterProxyInternals_QueryCollector_getNumHits {
struct QueryCollector;
struct hknpAllHitsCollector;

struct QueryCollector
{
    uint8_t pad0[0x70];
    hknpAllHitsCollector* m_collector; // +0x70
};

struct hknpAllHitsCollector
{
    virtual void vf0();
    virtual void vf1();
    virtual void reset();
    virtual void addHit();
    virtual void hasHit();
    virtual void getNumHits();
};


void hknpCharacterProxyInternals_QueryCollector_getNumHits(QueryCollector* apArg1)
{
    apArg1->m_collector->getNumHits();
}
}   // namespace ns_hknpCharacterProxyInternals_QueryCollector_getNumHits

// @f4 0x141a6e3d0  Havok/physics/physics/extensions/charactercontrol/proxy/hknpCharacterProxy.cpp:441
namespace ns_hknpCharacterProxyInternals_QueryCollector_getHits {
struct QueryCollector;
struct hknpAllHitsCollector;

struct QueryCollector
{
    uint8_t pad0[0x70];
    hknpAllHitsCollector* m_collector; // +0x70
};

struct hknpAllHitsCollector
{
    virtual void vf0();
    virtual void vf1();
    virtual void reset();
    virtual void addHit();
    virtual void hasHit();
    virtual void getNumHits();
    virtual void getHits();
};


void hknpCharacterProxyInternals_QueryCollector_getHits(QueryCollector* apArg1)
{
    apArg1->m_collector->getHits();
}
}   // namespace ns_hknpCharacterProxyInternals_QueryCollector_getHits

// @f4 0x141a6e3f0  Havok/physics/physics/extensions/charactercontrol/proxy/hknpCharacterProxy.cpp:446
namespace ns_hknpCharacterProxyInternals_QueryCollector_reset {
struct QueryCollector;
struct hknpAllHitsCollector;

struct QueryCollector
{
    uint8_t pad0[0x28];
    int m28; // +0x28
    uint8_t pad2c[0x44];
    hknpAllHitsCollector* m70; // +0x70
};

struct hknpAllHitsCollector
{
    virtual void vf0();
    virtual void vf1();
    virtual void reset();
};


void hknpCharacterProxyInternals_QueryCollector_reset(QueryCollector* apArg1)
{
    apArg1->m70->reset();
    apArg1->m28 = 0;
}
}   // namespace ns_hknpCharacterProxyInternals_QueryCollector_reset

// @f4 0x141a6eba0  Havok/physics/physics/extensions/charactercontrol/proxy/hknpCharacterProxy.cpp:935
extern "C" void hknpWorld_destroyBodies(void* self, void* lock, uint32_t count, uint32_t flag);

struct hknpCharacterProxyInternals_removePhantom_Struct {
    uint8_t unk00[0x30];
    uint32_t unk30;
    uint32_t unk34;
    void* unk38;
};

extern "C" void hknpCharacterProxyInternals_removePhantom(hknpCharacterProxyInternals_removePhantom_Struct* self)
{
    if (self->unk30 != 0x7FFFFFFF) {
        void* p = self->unk38;
        if (p != nullptr) {
            hknpWorld_destroyBodies(p, &self->unk30, 1, 1);
        }
        self->unk30 = 0x7FFFFFFF;
    }
}

// @f4 0x141a6ebe0  Havok/physics/physics/extensions/charactercontrol/proxy/hknpCharacterProxy.cpp:949
namespace ns_hknpCharacterProxyInternals_updatePhantom {


struct hknpActivationBehavior {
    enum Enum { ZERO, ACTIVATE, ALL };
};

class hknpWorld {
public:
    void setBodyTransform(hknpBodyId bodyId, const hkTransformf& transform, hknpActivationBehavior::Enum activation);
};

class hknpCharacterProxy {
public:
    uint8_t unk00[0x30];
    hknpBodyId bodyId;          // 0x30
    uint32_t m_collisionFilterInfo;
    hknpWorld* world;           // 0x38
    hkTransformf transform;     // 0x40
    uint8_t unk80[304 - 0x80];
};

class hknpCharacterProxyInternals : public hknpCharacterProxy {
public:
    void updatePhantom();
};

// Moves the phantom body to the proxy's transform when the proxy has one.
// src: PC_PDB_2019 0x141a6ebe0
void hknpCharacterProxyInternals::updatePhantom()
{
    if (bodyId.isValid())
        world->setBodyTransform(bodyId, transform, hknpActivationBehavior::ACTIVATE);
}
}   // namespace ns_hknpCharacterProxyInternals_updatePhantom

// @f4 0x141a6ec10  Havok/physics/physics/extensions/charactercontrol/proxy/hknpCharacterProxy.cpp:349
namespace ns_hknpCharacterProxyInternals_updateOverlappingTriggers {

// src: PC_PDB_2019 0x141a6ec10 hknpCharacterProxyInternals::updateOverlappingTriggers

struct hknpBodyId { hkUint32 m_serialAndIndex; };  // src: reasoned

class hknpTriggerEvent {
public:
    enum Status { STATUS_ENTERED = 0, STATUS_EXITED = 1 };  // src: reasoned
};

class hknpCharacterProxy {
public:
    struct TriggerShape {
        hknpBodyId m_bodyId;
        hkUint32 m_shapeKey;
        hkBool m_seen;  // src: reasoned
        bool operator==(const TriggerShape& o) const
        {
            return m_bodyId.m_serialAndIndex == o.m_bodyId.m_serialAndIndex && m_shapeKey == o.m_shapeKey;
        }
    };
    char pad0[0x110];
    hkArray<TriggerShape, hkContainerHeapAllocator> m_overlappingTriggers;  // +0x110 src: reasoned
    char pad120[0x130 - 0x120];
};

template <typename T>
class hkLocalArray : public hkArray<T, hkContainerHeapAllocator> {
public:
    T* m_localMemory;
    int m_initialCapacity;
};

class hknpCharacterProxyInternals : public hknpCharacterProxy {
public:
    void fireTriggerVolumeInteraction(hknpBodyId bodyId, hkUint32 shapeKey, hknpTriggerEvent::Status status) const;
    void updateOverlappingTriggers(const hkLocalArray<hknpCharacterProxy::TriggerShape>& triggersSeen);
};

void hknpCharacterProxyInternals::updateOverlappingTriggers(const hkLocalArray<hknpCharacterProxy::TriggerShape>& triggersSeen)
{
    for (int i = 0; i < m_overlappingTriggers.getSize(); i++)
        m_overlappingTriggers[i].m_seen = false;

    for (int i = 0; i < triggersSeen.getSize(); i++) {
        const TriggerShape& t = triggersSeen[i];
        int idx = m_overlappingTriggers.indexOf(t);
        if (idx == -1) {
            if (t.m_seen) {
                fireTriggerVolumeInteraction(t.m_bodyId, t.m_shapeKey, hknpTriggerEvent::STATUS_ENTERED);
                m_overlappingTriggers.pushBack(t);
                continue;
            }
            fireTriggerVolumeInteraction(t.m_bodyId, t.m_shapeKey, hknpTriggerEvent::STATUS_ENTERED);
        } else if (t.m_seen) {
            m_overlappingTriggers[idx].m_seen = true;
            continue;
        } else {
            m_overlappingTriggers.removeAt(idx);
        }
        fireTriggerVolumeInteraction(t.m_bodyId, t.m_shapeKey, hknpTriggerEvent::STATUS_EXITED);
    }

    for (int i = m_overlappingTriggers.getSize() - 1; i >= 0; i--) {
        const TriggerShape& ts = m_overlappingTriggers[i];
        if (!ts.m_seen) {
            fireTriggerVolumeInteraction(ts.m_bodyId, ts.m_shapeKey, hknpTriggerEvent::STATUS_EXITED);
            m_overlappingTriggers.removeAt(i);
        }
    }
}
}   // namespace ns_hknpCharacterProxyInternals_updateOverlappingTriggers

// @f4 0x141a6ee50  Havok/physics/physics/extensions/charactercontrol/proxy/hknpCharacterProxy.cpp:312
namespace ns_hknpCharacterProxyInternals_updateTriggersSeen {
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

struct TriggerArrayAllocator
{
    hkMemoryAllocator& get(const void*) { return hkContainerHeapAllocator_s_alloc; }
};

struct hknpCharacterProxy
{
    struct TriggerShape
    {
        int m_bodyId;
        int m_shapeKey;
        hkBool m_seenThisStep;

        bool operator==(const TriggerShape& o) const { return m_bodyId == o.m_bodyId && m_shapeKey == o.m_shapeKey; }
    };
};

template <typename T>
class hkLocalArray : public hkArray<T, TriggerArrayAllocator>
{
public:
    T* m_localMemory;
    int m_initialCapacity;
};

class hknpCollisionQueryCollector
{
public:
    virtual ~hknpCollisionQueryCollector();
    void* m_unk08;
    void* m_unk10;
    void* m_unk18;
};

struct hknpCharacterProxyInternals
{
    struct TriggerHit
    {
        hknpCharacterProxy::TriggerShape m_trigger;
        float m_fraction;
    };

    class QueryCollector : public hknpCollisionQueryCollector
    {
    public:
        hkArray<TriggerHit, TriggerArrayAllocator> m_triggerHits;
    };

    static void updateTriggersSeen(const QueryCollector* collector, float maxFraction, hkLocalArray<hknpCharacterProxy::TriggerShape>& triggersSeen);
};

// src: PC_PDB_2019 0x141a6ee50
void hknpCharacterProxyInternals::updateTriggersSeen(const QueryCollector* collector, float maxFraction, hkLocalArray<hknpCharacterProxy::TriggerShape>& triggersSeen)
{
    for (int i = 0; i < triggersSeen.getSize(); i++) {
        triggersSeen[i].m_seenThisStep = false;
    }

    for (int i = 0; i < collector->m_triggerHits.getSize(); i++) {
        const TriggerHit& hit = collector->m_triggerHits[i];
        if (hit.m_fraction <= maxFraction) {
            int index = triggersSeen.indexOf(hit.m_trigger);
            if (index != -1) {
                triggersSeen[index].m_seenThisStep = true;
            } else {
                triggersSeen.pushBack(hit.m_trigger);
            }
        }
    }
}
}   // namespace ns_hknpCharacterProxyInternals_updateTriggersSeen

// @f4 0x141a6f170  Havok/physics/physics/dynamics/body/hknpBodyManager.inl:276
namespace ns_hknpBodyManager_getProperty_hknpCharacterProxyProperty {

struct HkArrayBase
{
	unsigned int* m_data;
	int m_size;
	int m_capacity;
};

struct HkBitFieldStorage
{
	HkArrayBase m_words;
	unsigned int m_numBits;
};

struct hkBitField
{
	HkBitFieldStorage m_storage;
};

struct PropertyBuffer
{
	int m_bufferSize;
	int m_propertySize;
	hkBitField m_occupancy;
	void* m_properties;
};

PropertyBuffer* hkMapBase_getWithDefault_ushort(void* map, unsigned __int16 key, void* defaultValue);

// hknpBodyManager::getProperty<hknpCharacterProxyProperty>  // src: PDB 1.10.155
void* hknpBodyManager_getProperty_hknpCharacterProxyProperty(void* manager, hknpBodyId bodyId, unsigned __int16 key)
{
	PropertyBuffer* buffer = hkMapBase_getWithDefault_ushort((char*)manager + 0x48, key, nullptr);
	if (buffer != nullptr
		&& buffer->m_occupancy.m_storage.m_numBits > bodyId.m_value
		&& ((buffer->m_occupancy.m_storage.m_words.m_data[((long long)(int)bodyId.m_value) >> 5] >> (bodyId.m_value & 0x1F)) & 1u) != 0)
	{
		return (char*)buffer->m_properties + (unsigned __int64)bodyId.m_value * 8;
	}
	return nullptr;
}
}   // namespace ns_hknpBodyManager_getProperty_hknpCharacterProxyProperty

// @f4 0x141a6f1f0  Havok/common/base/memory/router/hkMemoryRouter.h:372
namespace ns_hkAllocateStack_hknpCharacterProxy_TriggerShape {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* hkLifoAllocator_allocateFromNewSlab(void* stack, int bytes);

struct hkLifoAllocator {
    uint64_t unk00[2];
    int32_t m_maxAllocSize;
    uint32_t pad14;
    uint8_t* m_cur;
    uint8_t* m_end;
};

struct hkMemoryRouter {
    hkLifoAllocator m_stack;
};

struct TriggerShape { uint32_t d[3]; };

TriggerShape* hkAllocateStack_hknpCharacterProxy_TriggerShape(int n) {
    hkMemoryRouter* r = (hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int bytes = ((n * (int)sizeof(TriggerShape)) + 0x7f) & ~0x7f;
    uint8_t* cur = r->m_stack.m_cur;
    uint8_t* next = cur + bytes;
    if (bytes <= r->m_stack.m_maxAllocSize && next <= r->m_stack.m_end) {
        r->m_stack.m_cur = next;
        return (TriggerShape*)cur;
    }
    return (TriggerShape*)hkLifoAllocator_allocateFromNewSlab(&r->m_stack, bytes);
}
}   // namespace ns_hkAllocateStack_hknpCharacterProxy_TriggerShape

// @f4 0x141a6f240  Havok/common/base/memory/router/hkMemoryRouter.h:372
namespace ns_hkAllocateStack_hkSurfaceConstraintInfo {
struct ScratchArena
{
    void* allocator;
    char* allocation;
    int32_t maximumRequest;
    char* cursor;
    char* end;
};

extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
char* hkLifoAllocator_allocateFromNewSlab(ScratchArena* arena, int32_t bytes);

char* hkAllocateStack_hkSurfaceConstraintInfo(int32_t n)
{
    ScratchArena* arena = static_cast<ScratchArena*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    const int32_t bytes = (n * 64 + 127) & ~127;
    char* start = arena->cursor;
    char* next = start + bytes;
    if (bytes <= arena->maximumRequest && next <= arena->end)
    {
        arena->cursor = next;
        return start;
    }
    return hkLifoAllocator_allocateFromNewSlab(arena, bytes);
}
}   // namespace ns_hkAllocateStack_hkSurfaceConstraintInfo

// @f4 0x141a6f290  Havok/common/base/memory/router/hkMemoryRouter.h:372
namespace ns_hkAllocateStack_hkSurfaceConstraintInteraction {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* hkLifoAllocator_allocateFromNewSlab(void* stack, int bytes);

struct hkLifoAllocator {
    uint64_t unk00[2];
    int32_t m_maxAllocSize;
    uint32_t pad14;
    uint8_t* m_cur;
    uint8_t* m_end;
};

struct hkMemoryRouter {
    hkLifoAllocator m_stack;
};


hkSurfaceConstraintInteraction* hkAllocateStack_hkSurfaceConstraintInteraction(int n) {
    hkMemoryRouter* r = (hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int bytes = ((n * (int)sizeof(hkSurfaceConstraintInteraction)) + 0x7f) & ~0x7f;
    uint8_t* cur = r->m_stack.m_cur;
    uint8_t* next = cur + bytes;
    if (bytes <= r->m_stack.m_maxAllocSize && next <= r->m_stack.m_end) {
        r->m_stack.m_cur = next;
        return (hkSurfaceConstraintInteraction*)cur;
    }
    return (hkSurfaceConstraintInteraction*)hkLifoAllocator_allocateFromNewSlab(&r->m_stack, bytes);
}
}   // namespace ns_hkAllocateStack_hkSurfaceConstraintInteraction

// @f4 0x141a6f2e0  Havok/common/base/memory/router/hkMemoryRouter.h:385
namespace ns_hkDeallocateStack_hknpCharacterProxy_TriggerShape {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long a_index);

// The thread's scrap heap: a stack of blocks; the newest block can be handed back by moving the top down.
struct ScrapHeapa6f2e0
{
	void*  unk00;    // 00
	void*  unk08;    // 08
	int    m_limit;  // 10: largest block served from the stack
	int    unk14;    // 14
	char*  m_top;    // 18: end of the newest block
	void*  unk20;    // 20
	void*  m_floor;  // 28
};

// The TLS slot that holds the thread's scrap heap.
extern unsigned long hkMemoryRouter_s_memoryRouter;

// The scrap heap's general free (block and its 16-byte aligned size).
void hkLifoAllocator_slowBlockFree(ScrapHeapa6f2e0* a_heap, void* a_block, int a_size);

// Frees a scrap block of a_count 12-byte elements: when it is the newest block on the thread's scrap stack, the top
// just moves back down to it; otherwise the heap's general free takes it.
void hkDeallocateStack_hknpCharacterProxy_TriggerShape(void* ptr, int n)
{
	int size = (n * 12 + 0x7f) & ~0x7f;
	ScrapHeapa6f2e0* heap = static_cast<ScrapHeapa6f2e0*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
	int aligned = (size + 0xf) & ~0xf;
	if (size <= heap->m_limit && static_cast<char*>(ptr) + aligned == heap->m_top && heap->m_floor != ptr) {
		heap->m_top = static_cast<char*>(ptr);
		return;
	}
	hkLifoAllocator_slowBlockFree(heap, ptr, aligned);
}
}   // namespace ns_hkDeallocateStack_hknpCharacterProxy_TriggerShape

// @f4 0x141a6f350  Havok/common/base/memory/router/hkMemoryRouter.h:385
namespace ns_hkDeallocateStack_hkSurfaceConstraintInfo {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's per-thread last-in-first-out allocator for short-lived blocks.  src: modding community (Buffout 4 PDB)
class hkLifoAllocator {
public:
    // hkLifoAllocator::slowBlockFree  // src: modding community (Buffout 4 PDB)
    void hkLifoAllocator_slowBlockFree(void* block, int numBytes);

    // Frees a block; the top block of the current slab just moves the top back.  src: reasoned
    void blockFree(void* block, int numBytes)
    {
        int alignedBytes = (numBytes + 15) & ~15;
        if (numBytes <= slabSize && static_cast<char*>(block) + alignedBytes == current && firstNonLifoEnd != block) {
            current = block;
        } else {
            hkLifoAllocator_slowBlockFree(block, alignedBytes);
        }
    }

    uint8_t pad00[0x10];
    // Field names: src: reasoned
    int slabSize;
    void* current;
    uint8_t pad20[0x8];
    void* firstNonLifoEnd;
};

// The thread-local slot of the thread's memory router (its stack allocator comes first).  src: reasoned
extern unsigned long hkMemoryRouter_s_memoryRouter;

// class key unknown (no RTTI)
class hkSurfaceConstraintInfo {
    uint8_t data[64];  // src: reasoned (the size the code uses)
};

// Frees numElements Ts taken from the thread's Havok stack allocator (blocks are 128-byte multiples).
// src: modding community (Buffout 4 PDB)
template <class T>
void hkDeallocateStack(T* elements, int numElements);

template <>
void hkDeallocateStack<hkSurfaceConstraintInfo>(hkSurfaceConstraintInfo* elements, int numElements)
{
    int numBytes = (numElements * static_cast<int>(sizeof(hkSurfaceConstraintInfo)) + 127) & ~127;
    hkLifoAllocator& allocator = *static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    allocator.blockFree(elements, numBytes);
}
}   // namespace ns_hkDeallocateStack_hkSurfaceConstraintInfo

// @f4 0x141a6f3c0  Havok/common/base/memory/router/hkMemoryRouter.h:385
namespace ns_hkDeallocateStack_hkSurfaceConstraintInteraction {
// src: reasoned name for the per-thread allocator state.
struct ThreadLocalStackAllocator
{
    const void* vtable;
    void* implementation;
    int slabSize;
    char* cursor;
    char* slabEnd;
    char* deferredFreeEnd;
};

extern "C" DWORD hkMemoryRouter_s_memoryRouter;
void hkLifoAllocator_slowBlockFree(ThreadLocalStackAllocator* allocator, void* block, int size);

// src: reasoned name from the size rounding and cursor rewind.
void ReleaseThreadLocalBlocks(char* ptr, int n)
{
    int size = (n * 16 + 127) & ~127;
    ThreadLocalStackAllocator* allocator =
        static_cast<ThreadLocalStackAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int alignedSize = (size + 15) & ~15;
    if (size <= allocator->slabSize && ptr + alignedSize == allocator->cursor &&
        allocator->deferredFreeEnd != ptr)
    {
        allocator->cursor = ptr;
        return;
    }
    hkLifoAllocator_slowBlockFree(allocator, ptr, alignedSize);
}
}   // namespace ns_hkDeallocateStack_hkSurfaceConstraintInteraction

// @f4 0x141a6f440  Havok/physics/physics/dynamics/world/hknpWorld.inl:431
namespace ns_hknpWorld_setBodyProperty_hknpCharacterProxyProperty {
// addr: 0x14063fbd0
// src: public symbol names, PC_PDB_2019 0x14063fbd0


struct hknpThreadSafetyCheck {
    uint8_t unk00[8];
};

struct hknpBodyManager {
    uint8_t unk00[0x680];
};

void hknpThreadSafetyCheck_acquireWriteAccess(hknpThreadSafetyCheck* check) throw();
void hknpThreadSafetyCheck_releaseWriteAccess(hknpThreadSafetyCheck* check) throw();
void hknpBodyManager_setProperty_hknpCharacterProxyProperty(hknpBodyManager* manager, hknpBodyId id, unsigned short key, const float& value) throw();

struct hknpWorld {
    uint8_t unk00[0x10];
    hknpBodyManager m_bodyManager;
    hknpThreadSafetyCheck m_threadSafetyCheck;
    void hknpWorld_setBodyProperty_hknpCharacterProxyProperty(hknpBodyId bodyId, unsigned short key, const float& value);
};

struct WriteGuard {
    hknpThreadSafetyCheck& check;
    WriteGuard(hknpThreadSafetyCheck& c) : check(c) { hknpThreadSafetyCheck_acquireWriteAccess(&check); }
    ~WriteGuard() { hknpThreadSafetyCheck_releaseWriteAccess(&check); }
};

void hknpWorld::hknpWorld_setBodyProperty_hknpCharacterProxyProperty(hknpBodyId bodyId, unsigned short key, const float& value)
{
    WriteGuard guard(m_threadSafetyCheck);
    hknpBodyManager_setProperty_hknpCharacterProxyProperty(&m_bodyManager, bodyId, key, value);
}
}   // namespace ns_hknpWorld_setBodyProperty_hknpCharacterProxyProperty

// @f4 0x141a6f4b0  Havok/physics/physics/dynamics/body/hknpBodyManager.inl:244
namespace ns_hknpBodyManager_setProperty_hknpCharacterProxyProperty {
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;
typedef uint64_t hkUint64;
typedef unsigned int hkBool32;

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

struct hkContainerHeapAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*) { return hkContainerHeapAllocator_s_alloc; }

    // hkContainerHeapAllocator::s_alloc
    static Allocator hkContainerHeapAllocator_s_alloc;
};

template<typename T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
};

class hkBitField
{
public:
    int get(int index) const { return (m_words.m_data[index >> 5] >> (index & 31)) & 1; }
    void set(int index) { m_words.m_data[index >> 5] |= 1 << (index & 31); }

    hkArray<hkUint32, hkContainerHeapAllocator> m_words;
    int m_numBits;
};





struct hknpBodyIdBaseDiscriminant;

struct hknpBodyId : public hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>
{
};



class hknpCharacterProxy;

struct hknpCharacterProxyProperty
{
    hknpCharacterProxy* m_proxyController;
};


class hknpBody;
class hknpWorld;
class hknpMotionManager;

class hknpBodyManager
{
public:
    // Per-body property storage of one property key: occupancy bits + one value slot per body.
    struct PropertyBuffer
    {
        static PropertyBuffer* construct(int propertySize, int capacity, const PropertyBuffer* oldBuffer);
        static void destruct(PropertyBuffer* buffer);

        int m_bufferSize;
        hkBitField m_occupancy;
        void* m_properties;
    };

        // Sets property `key` of body `id`, growing (or creating) the key's buffer as needed.
    // src: PC_PDB_2019 0x141a6f4b0
    template<typename T>
    void setProperty(hknpBodyId bodyId, hkUint16 key, const T& value)
    {
        PropertyBuffer* buffer = m_propertyMap.getWithDefault(key, 0);
        if (!buffer)
        {
            buffer = PropertyBuffer::construct(sizeof(T), m_bodies.getCapacity(), 0);
            m_propertyMap.insert(key, buffer);
        }
        else if (bodyId.value() >= static_cast<unsigned int>(buffer->m_occupancy.m_numBits))
        {
            PropertyBuffer* newBuffer = PropertyBuffer::construct(sizeof(T), m_bodies.getCapacity(), buffer);
            PropertyBuffer::destruct(buffer);
            buffer = newBuffer;
            m_propertyMap.insert(key, buffer);
        }
        buffer->m_occupancy.set(bodyId.value());
        static_cast<T*>(buffer->m_properties)[bodyId.value()] = value;
    }

    hknpWorld* m_world;
    hknpMotionManager* m_motionManager;
    hkArray<hknpBody, hkContainerHeapAllocator> m_bodies;
    char m_bodyBufferIsUserOwned;
    hknpBodyId m_firstFreeBodyId;
    hkArray<int, hkContainerHeapAllocator> m_previousAabbs;
    hkArray<void*, hkContainerHeapAllocator> m_bodyNames;
    hkMap<hkUint16, PropertyBuffer*> m_propertyMap;
};

template void hknpBodyManager::setProperty<hknpCharacterProxyProperty>(hknpBodyId id, hkUint16 key, const hknpCharacterProxyProperty& value);
}   // namespace ns_hknpBodyManager_setProperty_hknpCharacterProxyProperty

// @f4 0x141a6f590  Havok/common/base/types/hkSignalSlots.hxx:97
namespace ns_hkSignal1_subscribe_hknpCharacterProxy {
// hkSignal1_subscribe_hknpCharacterProxy: subscribes a member function of a hknpCharacterProxy to a Havok one-argument signal: a new member
// slot (from the thread's Havok heap) is put at the head of the signal's slot list, keeping the list's flag bits.
// Written after the Havok 2014.1.0 SDK headers (hkSignalSlots.h and .hxx, hkPtrAndInt.h and .inl, hkMemoryRouter.h,
// hkMemoryAllocator.h, hkThreadLocalData.h), whose HK_FORCE_INLINE is __forceinline on this compiler; private stand-ins
// of those classes until include/ has them. The thread-local slot of the memory router is a placeholder global.

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);



// src: Havok 2014.1.0 SDK, Common/Base/Memory/Router/hkMemoryRouter.h
class hkMemoryRouter
{
public:
    static inline hkMemoryRouter& getInstance();
    inline hkMemoryAllocator& heap() { return *m_heap; }

    uint8_t unknown000[0x58];   // the stack (lifo) allocator and the temp allocator
    hkMemoryAllocator* m_heap;
};

extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter

inline hkMemoryRouter& hkMemoryRouter::getInstance()
{
    return *hkMemoryRouter_s_memoryRouter.getData();
}

// src: Havok 2014.1.0 SDK, Common/Base/Types/hkPtrAndInt.h and .inl
template <class PTYPE, class ITYPE = unsigned, ITYPE MASK = 0x3>
class hkPtrAndInt
{
public:
    __forceinline hkPtrAndInt(PTYPE* pntr, ITYPE i = 0) : m_ptrAndInt(reinterpret_cast<uintptr_t>(pntr) | static_cast<uintptr_t>(i)) {}
    __forceinline PTYPE* getPtr() const { return reinterpret_cast<PTYPE*>(m_ptrAndInt & ~static_cast<uintptr_t>(MASK)); }
    __forceinline ITYPE getInt() const { return static_cast<ITYPE>(m_ptrAndInt) & MASK; }
    __forceinline void setPtr(PTYPE* e) { m_ptrAndInt = reinterpret_cast<uintptr_t>(e) | getInt(); }

    uintptr_t m_ptrAndInt;
};

// src: Havok 2014.1.0 SDK, Common/Base/Types/hkSignalSlots.h
struct hkSlot
{
    typedef hkPtrAndInt<hkSlot> SlotList;

    __forceinline hkSlot(SlotList& slots, void* object, const char* name) : m_next(slots.getPtr()), m_object(object)
    {
        // Replaces the head of the list with this slot, keeping the list's flag bits.
        slots.setPtr(this);
    }
    __forceinline virtual ~hkSlot() {}
    virtual uint32_t matchMethod(const void* methodData, int methodLength) const = 0;

    mutable SlotList m_next;
    void* m_object;
};

struct hkSignal
{
    typedef hkPtrAndInt<hkSlot> SlotList;

    mutable SlotList m_slots;
};

// src: Havok 2014.1.0 SDK, Common/Base/Types/hkSignalSlots.hxx (the one-argument signal)
template <typename P0>
struct hkSignal1 : hkSignal
{
    struct Slot : hkSlot
    {
        template <typename TYPE>
        __forceinline Slot(SlotList& _slots, TYPE* object, const char* name) : hkSlot(_slots, object, name) {}
        virtual ~Slot() {}
        virtual void call(P0 p0) = 0;
    };

    template <typename TYPE, typename METHOD>
    struct MemberSlot : Slot
    {
        __forceinline void* operator new(size_t nbytes) { return hkMemoryRouter::getInstance().heap().blockAlloc(sizeof(MemberSlot)); }

        __forceinline MemberSlot(SlotList& _slots, TYPE* object, METHOD method, const char* name) : Slot(_slots, object, name), m_method(method) {}

        virtual void call(P0 p0) { (reinterpret_cast<TYPE*>(Slot::m_object)->*m_method)(p0); }

        virtual uint32_t matchMethod(const void* methodData, int methodLength) const
        {
            const bool sizeMatch = methodLength == sizeof(METHOD);
            const bool addrMatch = *reinterpret_cast<const METHOD*>(methodData) == m_method;
            return sizeMatch && addrMatch;
        }

        METHOD m_method;
    };

    // Connects a member method to this signal (the SDK's subscribe).
    template <typename TYPE, typename METHOD>
    Slot* hkSignal1_subscribe_hknpCharacterProxy(TYPE* object, METHOD method, const char* name)
    {
        return new MemberSlot<TYPE, METHOD>(m_slots, object, method, name);
    }
};

class hknpWorld;

// src: RTTI (class name)
class __single_inheritance hknpCharacterProxy;

typedef hkSignal1<hknpWorld*> SignalType;
typedef void (hknpCharacterProxy::*SlotMethod)(hknpWorld*);

template SignalType::Slot* SignalType::hkSignal1_subscribe_hknpCharacterProxy<hknpCharacterProxy, SlotMethod>(hknpCharacterProxy* object, SlotMethod method, const char* name);
}   // namespace ns_hkSignal1_subscribe_hknpCharacterProxy

// @f4 0x141a6f810  Havok/common/base/container/localarray/hklocalarray.h:35
namespace ns_hkLocalArray_hknpCharacterProxy_TriggerShape_ctor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's per-thread last-in-first-out allocator for short-lived blocks.  src: modding community (Buffout 4 PDB)
class hkLifoAllocator {
public:
    // hkLifoAllocator::slowBlockAlloc  // src: modding community (Buffout 4 PDB)
    void* hkLifoAllocator_allocateFromNewSlab(int numBytes);

    // Takes a block from the top of the current slab, or asks for a new slab.  src: reasoned
    void* blockAlloc(int numBytes)
    {
        void* block = current;
        char* end = static_cast<char*>(block) + numBytes;
        if (numBytes <= slabSize && end <= slabEnd) {
            current = end;
            return block;
        }
        return hkLifoAllocator_allocateFromNewSlab(numBytes);
    }

    uint8_t pad00[0x10];
    // Field names: src: reasoned
    int slabSize;
    void* current;
    void* slabEnd;
};

// The thread-local slot of the thread's memory router (its stack allocator comes first).  src: reasoned
extern unsigned long hkMemoryRouter_s_memoryRouter;

// Takes numElements Ts from the thread's Havok stack allocator (blocks are 128-byte multiples).
// src: modding community (Buffout 4 PDB)
template <class T>
inline T* hkAllocateStack(int numElements)
{
    hkLifoAllocator& allocator = *static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int numBytes = (numElements * static_cast<int>(sizeof(T)) + 127) & ~127;
    return static_cast<T*>(allocator.blockAlloc(numBytes));
}

// src: RTTI (class key)
class hknpCharacterProxy {
public:
    // class key unknown (no RTTI)
    struct TriggerShape {
        uint8_t data[0xC];  // src: reasoned (the size the code uses)
    };
};

// Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T>
class hkArray {
public:
    enum { DONT_DEALLOCATE_FLAG = 0x80000000 };

    hkArray() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// An hkArray whose first block comes from the thread's stack allocator.  src: modding community (Buffout 4 PDB)
template <class T>
class hkLocalArray : public hkArray<T> {
public:
    hkLocalArray(int capacity);

    T* m_localMemory;
    int m_initialCapacity;
};

// Reserves room for capacity items on the thread's Havok stack.  src: modding community (Buffout 4 PDB)
template <>
hkLocalArray<hknpCharacterProxy::TriggerShape>::hkLocalArray(int capacity)
{
    m_initialCapacity = capacity;
    m_data = capacity ? hkAllocateStack<hknpCharacterProxy::TriggerShape>(capacity) : 0;
    m_localMemory = m_data;
    m_capacityAndFlags = capacity | DONT_DEALLOCATE_FLAG;
}
}   // namespace ns_hkLocalArray_hknpCharacterProxy_TriggerShape_ctor

// @f4 0x141a6f8a0  Havok/common/base/container/localarray/hklocalarray.h:35
namespace ns_hkLocalArray_hkSurfaceConstraintInfo_ctor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's per-thread last-in-first-out allocator for short-lived blocks.  src: modding community (Buffout 4 PDB)
class hkLifoAllocator {
public:
    // hkLifoAllocator::slowBlockAlloc  // src: modding community (Buffout 4 PDB)
    void* hkLifoAllocator_allocateFromNewSlab(int numBytes);

    // Takes a block from the top of the current slab, or asks for a new slab.  src: reasoned
    void* blockAlloc(int numBytes)
    {
        void* block = current;
        char* end = static_cast<char*>(block) + numBytes;
        if (numBytes <= slabSize && end <= slabEnd) {
            current = end;
            return block;
        }
        return hkLifoAllocator_allocateFromNewSlab(numBytes);
    }

    uint8_t pad00[0x10];
    // Field names: src: reasoned
    int slabSize;
    void* current;
    void* slabEnd;
};

// The thread-local slot of the thread's memory router (its stack allocator comes first).  src: reasoned
extern unsigned long hkMemoryRouter_s_memoryRouter;

// Takes numElements Ts from the thread's Havok stack allocator (blocks are 128-byte multiples).
// src: modding community (Buffout 4 PDB)
template <class T>
inline T* hkAllocateStack(int numElements)
{
    hkLifoAllocator& allocator = *static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int numBytes = (numElements * static_cast<int>(sizeof(T)) + 127) & ~127;
    return static_cast<T*>(allocator.blockAlloc(numBytes));
}

// class key unknown (no RTTI)
struct hkSurfaceConstraintInfo {
    uint8_t data[0x40];  // src: reasoned (the size the code uses)
};

// Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T>
class hkArray {
public:
    enum { DONT_DEALLOCATE_FLAG = 0x80000000 };

    hkArray() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// An hkArray whose first block comes from the thread's stack allocator.  src: modding community (Buffout 4 PDB)
template <class T>
class hkLocalArray : public hkArray<T> {
public:
    hkLocalArray(int capacity);

    T* m_localMemory;
    int m_initialCapacity;
};

// Reserves room for capacity items on the thread's Havok stack.  src: modding community (Buffout 4 PDB)
template <>
hkLocalArray<hkSurfaceConstraintInfo>::hkLocalArray(int capacity)
{
    m_initialCapacity = capacity;
    m_data = capacity ? hkAllocateStack<hkSurfaceConstraintInfo>(capacity) : 0;
    m_localMemory = m_data;
    m_capacityAndFlags = capacity | DONT_DEALLOCATE_FLAG;
}
}   // namespace ns_hkLocalArray_hkSurfaceConstraintInfo_ctor

// @f4 0x141a6f920  Havok/common/base/container/localarray/hklocalarray.h:35
namespace ns_hkLocalArray_hkSurfaceConstraintInteraction_ctor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's per-thread last-in-first-out allocator for short-lived blocks.  src: modding community (Buffout 4 PDB)
class hkLifoAllocator {
public:
    // hkLifoAllocator::slowBlockAlloc  // src: modding community (Buffout 4 PDB)
    void* hkLifoAllocator_allocateFromNewSlab(int numBytes);

    // Takes a block from the top of the current slab, or asks for a new slab.  src: reasoned
    void* blockAlloc(int numBytes)
    {
        void* block = current;
        char* end = static_cast<char*>(block) + numBytes;
        if (numBytes <= slabSize && end <= slabEnd) {
            current = end;
            return block;
        }
        return hkLifoAllocator_allocateFromNewSlab(numBytes);
    }

    uint8_t pad00[0x10];
    // Field names: src: reasoned
    int slabSize;
    void* current;
    void* slabEnd;
};

// The thread-local slot of the thread's memory router (its stack allocator comes first).  src: reasoned
extern unsigned long hkMemoryRouter_s_memoryRouter;

// Takes numElements Ts from the thread's Havok stack allocator (blocks are 128-byte multiples).
// src: modding community (Buffout 4 PDB)
template <class T>
inline T* hkAllocateStack(int numElements)
{
    hkLifoAllocator& allocator = *static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int numBytes = (numElements * static_cast<int>(sizeof(T)) + 127) & ~127;
    return static_cast<T*>(allocator.blockAlloc(numBytes));
}


// Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T>
class hkArray {
public:
    enum { DONT_DEALLOCATE_FLAG = 0x80000000 };

    hkArray() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// An hkArray whose first block comes from the thread's stack allocator.  src: modding community (Buffout 4 PDB)
template <class T>
class hkLocalArray : public hkArray<T> {
public:
    hkLocalArray(int capacity);

    T* m_localMemory;
    int m_initialCapacity;
};

// Reserves room for capacity items on the thread's Havok stack.  src: modding community (Buffout 4 PDB)
template <>
hkLocalArray<hkSurfaceConstraintInteraction>::hkLocalArray(int capacity)
{
    m_initialCapacity = capacity;
    m_data = capacity ? hkAllocateStack<hkSurfaceConstraintInteraction>(capacity) : 0;
    m_localMemory = m_data;
    m_capacityAndFlags = capacity | DONT_DEALLOCATE_FLAG;
}
}   // namespace ns_hkLocalArray_hkSurfaceConstraintInteraction_ctor

// @f4 0x141a6fa50  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hknpCharacterProxyListener_hkContainerHeapAllocator_dtor {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkArray_hknpCharacterProxyListener_hkContainerHeapAllocator_dtor(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 8);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace ns_hkArray_hknpCharacterProxyListener_hkContainerHeapAllocator_dtor

// @f4 0x141a6fab0  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hknpCharacterProxy_Contact_hkContainerHeapAllocator_dtor {
// Base interface of the Havok memory system; only the virtuals up to bufFree
// matter for the array.  // src: PDB 1.10.155
struct hkMemoryAllocator
{
	virtual ~hkMemoryAllocator();
	virtual void* blockAlloc(int numBytes);
	virtual void blockFree(void* p, int numBytes);
	virtual void* bufAlloc(int& reqNumBytesInOut);
	virtual void bufFree(void* p, int numBytes);
};

// Allocator that hands the request to the heap.  // src: PDB 1.10.155
struct hkContainerHeapAllocator : hkMemoryAllocator
{
	static hkContainerHeapAllocator s_alloc;
};

// A character-proxy contact record; the buffer is freed in 64-byte blocks.
// src: PDB 1.10.155
struct Contact
{
	unsigned char m_pad[0x40];
};

// src: PDB 1.10.155
struct CharacterProxyContactArray
{
	Contact* m_data;   // 0x00
	int m_size;                      // 0x08
	int m_capacityAndFlags;          // 0x0C, top two bits carry flags
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

// Destroys the array and returns its buffer to the heap.  A negative capacity
// means the array still uses inplace storage, so only the bookkeeping is reset.
// src: PDB 1.10.155  hkArray<hknpCharacterProxy::Contact,
// hkContainerHeapAllocator>::~hkArray
void hkArray_hknpCharacterProxy_Contact_hkContainerHeapAllocator_dtor(CharacterProxyContactArray* array)
{
	hkMemoryAllocator& allocator = hkContainerHeapAllocator_s_alloc;
	int capacityAndFlags = array->m_capacityAndFlags;

	array->m_size = 0;
	if (capacityAndFlags >= 0)
	{
		allocator.bufFree(array->m_data, (capacityAndFlags & 0x3FFFFFFF) * 64);
		array->m_data = nullptr;
		array->m_capacityAndFlags = (int)0x80000000;
	}
	else
	{
		array->m_data = nullptr;
		array->m_capacityAndFlags = (int)0x80000000;
	}
}
}   // namespace ns_hkArray_hknpCharacterProxy_Contact_hkContainerHeapAllocator_dtor

// @f4 0x141a6fb10  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_dtor_hknpCharacterProxyInternals {
struct hkMemoryAllocator
{
    virtual ~hkMemoryAllocator();
    virtual void* BlockAllocate(int32_t bytes);
    virtual void BlockFree(void* memory, int32_t bytes);
    virtual void* BufferAllocate(int32_t& bytes);
    virtual void BufferFree(void* memory, int32_t bytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct HavokArray
{
    void* elements;
    int32_t count;
    int32_t capacityAndFlags;

    void hkArray_dtor_hknpCharacterProxyInternals();
};

void HavokArray::hkArray_dtor_hknpCharacterProxyInternals()
{
    const int32_t elementSize = 16;
    const int32_t capacity = capacityAndFlags;
    count = 0;
    if (capacity >= 0)
    {
        hkMemoryAllocator* heap = &hkContainerHeapAllocator_s_alloc;
        heap->BufferFree(elements, (capacity & 0x3fffffff) * elementSize);
    }
    elements = 0;
    capacityAndFlags = INT32_MIN;
}
}   // namespace ns_hkArray_dtor_hknpCharacterProxyInternals

// @f4 0x141a6fb70  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hknpCharacterProxy_TriggerShape_hkContainerHeapAllocator_dtor {
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];

struct hkArray48 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

void hkArray_hknpCharacterProxy_TriggerShape_hkContainerHeapAllocator_dtor(hkArray48* self) {
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0) {
        hkMemoryAllocator* alloc = (hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc;
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 12);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace ns_hkArray_hknpCharacterProxy_TriggerShape_hkContainerHeapAllocator_dtor

// @f4 0x141a6fbd0  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hkSurfaceConstraintInfo_hkContainerHeapAllocator_dtor {
// The global Havok memory allocator singleton: RTTI ??_R0?AVhkMemoryAllocator@@@8 at 0x14382a4e0,
// vtable ??_7hkMemoryAllocator@@6B@ at 0x142dbce88.  src: RTTI in the executable.
struct AllocVTable {
    void* rtti;                                     // +0x00
    void* (*BlockAlloc)(void*, int);                // +0x08
    void (*BlockFree)(void*, void*, int);           // +0x10
    void* (*BufAlloc)(void*, int);                  // +0x18
    void (*BufFree)(void*, void*, int);             // +0x20
};

struct AllocObject {
    AllocVTable* vtable;                            // +0x00
};

extern AllocObject hkContainerHeapAllocator_s_alloc;

// An array whose backing block is released in units of 64-byte items.  src: layout read from the call site.
struct Target {
    void* data;          // +0x00
    uint32_t size;       // +0x08
    int32_t capacity;    // +0x0c, high bit set means the block is not owned
};

void hkArray_hkSurfaceConstraintInfo_hkContainerHeapAllocator_dtor(Target* self) {
    int32_t cap = self->capacity;
    self->size = 0;
    if (cap >= 0) {
        hkContainerHeapAllocator_s_alloc.vtable->BufFree(&hkContainerHeapAllocator_s_alloc, self->data, (cap & 0x3fffffff) * 64);
    }
    self->data = nullptr;
    self->capacity = 0x80000000;
}
}   // namespace ns_hkArray_hkSurfaceConstraintInfo_hkContainerHeapAllocator_dtor

// @f4 0x141a6fc30  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hkSurfaceConstraintInteraction_hkContainerHeapAllocator_dtor {
// The Havok container heap allocator; slot 4 frees a buffer.
struct hkMemoryAllocator {
    virtual void Slot0();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void BufFree(void* buffer, int32_t bytes);
};
// The allocator instance (hkContainerHeapAllocator::s_alloc).
extern char hkContainerHeapAllocator_s_alloc[];


// hkArray<Item>: data, size, capacity (top bit = buffer not owned).
struct HavokArray {
    hkSurfaceConstraintInteraction* data;  // 00
    int32_t size;         // 08
    int32_t capacity;     // 0C

    void hkArray_hkSurfaceConstraintInteraction_hkContainerHeapAllocator_dtor();
};

// hkArray::clearAndDeallocate.
void HavokArray::hkArray_hkSurfaceConstraintInteraction_hkContainerHeapAllocator_dtor()
{
    size = 0;
    if (capacity >= 0)
    {
        reinterpret_cast<hkMemoryAllocator*>(hkContainerHeapAllocator_s_alloc)->BufFree(data, (capacity & 0x3fffffff) * static_cast<int32_t>(sizeof(hkSurfaceConstraintInteraction)));
    }
    data = NULL;
    capacity = static_cast<int32_t>(0x80000000);
}
}   // namespace ns_hkArray_hkSurfaceConstraintInteraction_hkContainerHeapAllocator_dtor

// @f4 0x141a6fcf0  Havok/common/base/container/array/hkarray.h:389
namespace ns_hkInplaceArray_dtor_hknpCharacterProxyInternals {
// The Havok container heap allocator; slot 4 frees a buffer.
struct hkMemoryAllocator {
    virtual void Slot0();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void BufFree(void* buffer, int32_t bytes);
};
// The allocator instance (hkContainerHeapAllocator::s_alloc).
extern char hkContainerHeapAllocator_s_alloc[];

// A 16-byte element.
struct TriggerHit {
    float v[4];
};

// hkArray<Item>: data, size, capacity (top bit = buffer not owned).
struct HavokArray {
    TriggerHit* data;  // 00
    int32_t size;         // 08
    int32_t capacity;     // 0C

    void hkInplaceArray_dtor_hknpCharacterProxyInternals();
};

// hkArray::clearAndDeallocate.
void HavokArray::hkInplaceArray_dtor_hknpCharacterProxyInternals()
{
    size = 0;
    if (capacity >= 0)
    {
        reinterpret_cast<hkMemoryAllocator*>(hkContainerHeapAllocator_s_alloc)->BufFree(data, (capacity & 0x3fffffff) * static_cast<int32_t>(sizeof(TriggerHit)));
    }
    data = NULL;
    capacity = static_cast<int32_t>(0x80000000);
}
}   // namespace ns_hkInplaceArray_dtor_hknpCharacterProxyInternals

// @f4 0x141a6fd50  Havok/common/base/container/localarray/hklocalarray.h:54
namespace ns_hkLocalArray_hknpCharacterProxy_TriggerShape_dtor {
// src: Havok (hkLocalArray<T>::~hkLocalArray): returns the local buffer to the thread's LIFO allocator (hkDeallocateStack; frees in place when it is the
// in place when it is the last block of the slab, otherwise hkLifoAllocator::slowBlockFree, hkLifoAllocator_slowBlockFree), then
// the hkArray base frees heap storage through hkContainerHeapAllocator::s_alloc (hkContainerHeapAllocator_s_alloc).

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot of the thread's router)

// src: Havok (hkLifoAllocator)
class hkLifoAllocator
{
public:
    void fastBlockFree(void* p, int numBytesIn)
    {
        int numBytes = (numBytesIn + 15) & ~15;
        if (numBytesIn <= m_slabSize && (char*)p + numBytes == m_cur && m_firstNonLifoEnd != p)
            m_cur = p;
        else
            hkLifoAllocator_slowBlockFree(p, numBytes);
    }

    void hkLifoAllocator_slowBlockFree(void* p, int numBytes) throw();   // hkLifoAllocator::slowBlockFree

    void* m_vtable;              // 00
    void* m_impl;                // 08
    int m_slabSize;              // 10
    void* m_cur;                 // 18
    void* m_end;                 // 20
    void* m_firstNonLifoEnd;     // 28
};

// src: Havok (hkMemoryRouter, one per thread, found through a TLS slot; its LIFO stack comes first)
class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance() { return *(hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter); }
    hkLifoAllocator& stack() { return m_stack; }

    hkLifoAllocator m_stack;   // 00
};

template <class T>
void LocalHkDeallocateStack(T* p, int n)
{
    hkMemoryRouter::getInstance().stack().fastBlockFree(p, (n * (int)sizeof(T) + 127) & ~127);
}

// src: Havok (hkMemoryAllocator)
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);   // slot 4
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc

struct Element
{
    char data[0xc];
};

// src: Havok (hkArrayBase<T> / hkArray<T, hkContainerHeapAllocator>)
template <class T>
class LocalHkArray
{
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };

    ~LocalHkArray() { _clearAndDeallocate(hkContainerHeapAllocator_s_alloc); }

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    void clear() { m_size = 0; }

    void _clearAndDeallocate(hkMemoryAllocator& alloc)
    {
        clear();
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
            alloc.bufFree(m_data, getCapacity() * (int)sizeof(T));
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    T* m_data;                 // 00
    int m_size;                // 08
    int m_capacityAndFlags;    // 0c
};

// src: Havok (hkLocalArray<T>: an hkArray whose first buffer comes from the thread's LIFO allocator)
template <class T>
class LocalHkLocalArray : public LocalHkArray<T>
{
public:
    ~LocalHkLocalArray()
    {
        if (m_localMemory == this->m_data)
            this->m_size = 0;
        LocalHkDeallocateStack(m_localMemory, m_initialCapacity);
    }

    T* m_localMemory;          // 10
    int m_initialCapacity;     // 18
};

template class LocalHkLocalArray<Element>;
}   // namespace ns_hkLocalArray_hknpCharacterProxy_TriggerShape_dtor

// @f4 0x141a6ff90
namespace ns_hknpCharacterProxyInternals_QueryCollector_dtor {
class hkMemoryAllocator {
public:
    virtual void unk00();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void bufFree(void* block, uint32_t bytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
extern const void* const hkBaseObject_vftable[];


struct QueryCollector {
    const void* const* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* m_triggerHits_m_data;
    uint32_t m_triggerHits_m_size;
    int32_t m_triggerHits_m_capacityAndFlags;
};

void hknpCharacterProxyInternals_QueryCollector_dtor(QueryCollector* buffer)
{
    int32_t count = buffer->m_triggerHits_m_capacityAndFlags;
    buffer->m_triggerHits_m_size = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 16;
        hkMemoryAllocator* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->bufFree(buffer->m_triggerHits_m_data, bytes);
    }
    buffer->m_triggerHits_m_data = 0;
    buffer->m_triggerHits_m_capacityAndFlags = static_cast<int32_t>(0x80000000u);
    buffer->vtable = hkBaseObject_vftable;
}
}   // namespace ns_hknpCharacterProxyInternals_QueryCollector_dtor

// @f4 0x141a6fff0  Havok/common/base/types/hkSignalSlots.hxx:51
namespace ns_hkSignal1_MemberSlot_operator_new_hknpCharacterProxy {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)




// operator new of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void* hkSignal1_MemberSlot_operator_new_hknpCharacterProxy()
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(0x20);
}
}   // namespace ns_hkSignal1_MemberSlot_operator_new_hknpCharacterProxy

// @f4 0x141a70030  Havok/common/base/types/hkSignalSlots.hxx:51
namespace ns_hkSignal1_MemberSlot_operator_delete_hknpCharacterProxy {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)




// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hkSignal1_MemberSlot_operator_delete_hknpCharacterProxy(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x20);
    }
}
}   // namespace ns_hkSignal1_MemberSlot_operator_delete_hknpCharacterProxy

// @f4 0x141a70070  Havok/physics/physics/extensions/charactercontrol/proxy/hknpCharacterProxyInternals.h:47
namespace ns_hknpCharacterProxyInternals_QueryCollector_operator_delete {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)




// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hknpCharacterProxyInternals_QueryCollector_operator_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x90);
    }
}
}   // namespace ns_hknpCharacterProxyInternals_QueryCollector_operator_delete

// @f4 0x141a700b0  Havok/physics/physics/extensions/charactercontrol/proxy/hknpCharacterProxy.h:109
namespace ns_hknpCharacterProxy_operator_delete {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)




// hkReferencedObject::operator delete (HK_DECLARE_CLASS_ALLOCATOR, hkMemoryRouter.h), out of line
void hknpCharacterProxy_operator_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace ns_hknpCharacterProxy_operator_delete

// @f4 0x141a701b0
namespace ns_hkSignal1_MemberSlot_scalar_deleting_dtor_hknpCharacterProxy {
extern const void* const hkSlot_vftable[];
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI MemberSlotOfhknpCharacterProxy; REASONED destroys the object and conditionally releases its storage.
void* DeleteMemberSlotOfhknpCharacterProxy(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = hkSlot_vftable;
    if (flags & 1) {
        const uint32_t size = 32;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace ns_hkSignal1_MemberSlot_scalar_deleting_dtor_hknpCharacterProxy

// @f4 0x141a70280
namespace ns_hknpCharacterProxy_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hknpCharacterProxy_dtor(void* self);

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
    hknpCharacterProxy_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x130 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hknpCharacterProxy_scalar_deleting_dtor

// @f4 0x141a702e0  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hknpCharacterProxyListener_clearAndDeallocate {
typedef void* Element;
struct hkMemoryAllocator {
    virtual void slot0();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void ReturnMemory(void*, int);
};
struct Array {
    Element* data;
    int count;
    int capacity;
    void hkArrayBase_hknpCharacterProxyListener_clearAndDeallocate(hkMemoryAllocator& allocator);
};
// src: New Vegas Havok array clear/deallocate reference; concrete original type unknown.
void Array::hkArrayBase_hknpCharacterProxyListener_clearAndDeallocate(hkMemoryAllocator& alloc) {
    count = 0;
    if ((capacity & 0x80000000) == 0)
        alloc.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace ns_hkArrayBase_hknpCharacterProxyListener_clearAndDeallocate

// @f4 0x141a70340  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hknpCharacterProxy_Contact_clearAndDeallocate {
struct Contact { __m128 normal, velocity; float friction, upFriction, downFriction, dynamic; int priority; };

struct hkMemoryAllocator
{
    virtual void slot0();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void ReturnMemory(void*, int);
};
struct Array
{
    Contact* data;
    int count;
    int capacity;
    void hkArrayBase_hknpCharacterProxy_Contact_clearAndDeallocate(hkMemoryAllocator& allocator);
};
// src: New Vegas Havok array clear and deallocate reference.
void Array::hkArrayBase_hknpCharacterProxy_Contact_clearAndDeallocate(hkMemoryAllocator& alloc)
{
    count = 0;
    if ((capacity & 0x80000000) == 0)
        alloc.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Contact));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace ns_hkArrayBase_hknpCharacterProxy_Contact_clearAndDeallocate

// @f4 0x141a703a0  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hknpCharacterProxyInternals_TriggerHit_clearAndDeallocate {
struct TriggerHit { void* agent; void* collidable; };
struct hkMemoryAllocator {
    virtual void slot0();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void ReturnMemory(void*, int);
};
struct Array {
    TriggerHit* data;
    int count;
    int capacity;
    void hkArrayBase_hknpCharacterProxyInternals_TriggerHit_clearAndDeallocate(hkMemoryAllocator& allocator);
};
// src: New Vegas Havok array clear/deallocate reference; concrete original type unknown.
void Array::hkArrayBase_hknpCharacterProxyInternals_TriggerHit_clearAndDeallocate(hkMemoryAllocator& alloc) {
    count = 0;
    if ((capacity & 0x80000000) == 0)
        alloc.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(TriggerHit));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace ns_hkArrayBase_hknpCharacterProxyInternals_TriggerHit_clearAndDeallocate

// @f4 0x141a70400  Havok/common/base/container/array/hkarray.inl:169
// Clears the count and returns owned storage through the allocator.
struct MemoryInterface {
 virtual void slot0(); virtual void slot1(); virtual void slot2(); virtual void slot3();
 virtual void returnStorage(void*, int);
};
struct Buffer {
 void* storage; int used; int capacityFlags;
 void hkArrayBase_hknpCharacterProxy_TriggerShape_clearAndDeallocate(MemoryInterface& memory);
};
void Buffer::hkArrayBase_hknpCharacterProxy_TriggerShape_clearAndDeallocate(MemoryInterface& memory) {
 used=0;
 if((capacityFlags&0x80000000)==0) memory.returnStorage(storage,(capacityFlags&0x3fffffff)*12);
 storage=0; capacityFlags=0x80000000;
}

// @f4 0x141a70450  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkSurfaceConstraintInfo_clearAndDeallocate {
struct hkSurfaceConstraintInfo { __m128 normal, velocity; float friction, upFriction, downFriction, dynamic; int priority; };

struct hkMemoryAllocator
{
    virtual void slot0();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void ReturnMemory(void*, int);
};
struct Array
{
    hkSurfaceConstraintInfo* data;
    int count;
    int capacity;
    void hkArrayBase_hkSurfaceConstraintInfo_clearAndDeallocate(hkMemoryAllocator& allocator);
};
// src: New Vegas Havok array clear and deallocate reference.
void Array::hkArrayBase_hkSurfaceConstraintInfo_clearAndDeallocate(hkMemoryAllocator& alloc)
{
    count = 0;
    if ((capacity & 0x80000000) == 0)
        alloc.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(hkSurfaceConstraintInfo));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace ns_hkArrayBase_hkSurfaceConstraintInfo_clearAndDeallocate

// @f4 0x141a704b0  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkSurfaceConstraintInteraction_clearAndDeallocate {
struct hkMemoryAllocator {
    virtual void slot0();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void ReturnMemory(void*, int);
};
struct Array {
    hkSurfaceConstraintInteraction* data;
    int count;
    int capacity;
    void hkArrayBase_hkSurfaceConstraintInteraction_clearAndDeallocate(hkMemoryAllocator& allocator);
};
// src: New Vegas Havok array clear/deallocate reference; concrete original type unknown.
void Array::hkArrayBase_hkSurfaceConstraintInteraction_clearAndDeallocate(hkMemoryAllocator& alloc) {
    count = 0;
    if ((capacity & 0x80000000) == 0)
        alloc.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(hkSurfaceConstraintInteraction));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace ns_hkArrayBase_hkSurfaceConstraintInteraction_clearAndDeallocate

// @f4 0x141a70510  Havok/common/base/container/array/hkarray.inl:361
namespace ns_hkArrayBase_hknpCharacterProxy_ObjectInteraction_expandOne {
// Havok's heap allocator interface.  src: modding community (Buffout 4 PDB)



// Havok's untyped array growth.  src: modding community (Buffout 4 PDB)
struct hkArrayUtil {
    // hkArrayUtil::_reserve  // src: modding community (Buffout 4 PDB)
    static hkResult hkArrayUtil_reserve(hkMemoryAllocator& allocator, void* array, int requestedCapacity, int elementSize);
    // hkArrayUtil::_reserveMore  // src: modding community (Buffout 4 PDB)
    static void hkArrayUtil_reserveMore(hkMemoryAllocator& allocator, void* array, int elementSize);
};

// src: RTTI (class key)
class hknpCharacterProxy {
public:
    // class key unknown (no RTTI)
    struct ObjectInteraction {
        uint8_t data[0x30];  // src: reasoned (the size the code uses)
    };
};

// The storage of Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    hkResult _reserve(hkMemoryAllocator& allocator, int n);
    T& _expandOne(hkMemoryAllocator& allocator);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// Adds one item at the end (growing the block when full) and returns it.  src: modding community (Buffout 4 PDB)
template <>
hknpCharacterProxy::ObjectInteraction& hkArrayBase<hknpCharacterProxy::ObjectInteraction>::_expandOne(hkMemoryAllocator& alloc)
{
    if (m_size == getCapacity()) {
        hkArrayUtil::hkArrayUtil_reserveMore(alloc, this, sizeof(hknpCharacterProxy::ObjectInteraction));
    }
    return m_data[m_size++];
}
}   // namespace ns_hkArrayBase_hknpCharacterProxy_ObjectInteraction_expandOne

// @f4 0x141a70560  Havok/common/base/container/array/hkarray.inl:361
namespace ns_hkArrayBase_hknpCharacterProxyInternals_TriggerHit_expandOne {
struct TriggerHit { void* object; void* context; };
struct Allocator;
struct Array;
void hkArrayUtil_reserveMore(Allocator& allocator, Array* array, int elementSize);
struct Array
{
    TriggerHit* data;
    int count;
    int capacity;
    TriggerHit& hkArrayBase_hknpCharacterProxyInternals_TriggerHit_expandOne(Allocator& allocator);
};

// src: New Vegas Havok array expansion reference.
TriggerHit& Array::hkArrayBase_hknpCharacterProxyInternals_TriggerHit_expandOne(Allocator& alloc)
{
    if (count == (capacity & 0x3fffffff))
        hkArrayUtil_reserveMore(alloc, this, sizeof(TriggerHit));
    return data[count++];
}
}   // namespace ns_hkArrayBase_hknpCharacterProxyInternals_TriggerHit_expandOne

// @f4 0x141a705b0  Havok/common/base/container/array/hkarray.inl:274
namespace ns_hkArrayBase_hknpCharacterProxy_Contact_pushBack {
struct Contact
{
    __m128 rotationX;
    __m128 rotationY;
    __m128 rotationZ;
    __m128 translation;
};

struct TransformArray
{
    Contact* entries;
    int32_t size;
    uint32_t capacityAndFlags;
};

struct ArrayAllocator;
void hkArrayUtil_reserveMore(ArrayAllocator* allocator, TransformArray* array, uint32_t entrySize);

void hkArrayBase_hknpCharacterProxy_Contact_pushBack(TransformArray* array, ArrayAllocator* alloc, const Contact& t)
{
    if (array->size == (array->capacityAndFlags & 0x3fffffff))
        hkArrayUtil_reserveMore(alloc, array, sizeof(Contact));
    new (array->entries + array->size) Contact(t);
    ++array->size;
}
}   // namespace ns_hkArrayBase_hknpCharacterProxy_Contact_pushBack

// @f4 0x141a70620  Havok/common/base/container/array/hkarray.inl:274
namespace ns_hkArrayBase_hknpCharacterProxy_TriggerShape_pushBack {
// src: New Vegas reference; FO4 target uses its address-specific name.
struct TriggerShape { float t,a,b; };
struct Allocator;
extern void hkArrayUtil_reserveMore(Allocator&, void*, int);
struct Array {
 TriggerShape* data; int count; int capacity;
 void hkArrayBase_hknpCharacterProxy_TriggerShape_pushBack(Allocator& allocator, const TriggerShape& value);
};
void Array::hkArrayBase_hknpCharacterProxy_TriggerShape_pushBack(Allocator& alloc, const TriggerShape& t) {
 if(count==(capacity&0x3fffffff)) hkArrayUtil_reserveMore(alloc,this,sizeof(TriggerShape));
 new (data+count) TriggerShape(t);
 ++count;
}
}   // namespace ns_hkArrayBase_hknpCharacterProxy_TriggerShape_pushBack

// @f4 0x141a70690  Havok/common/base/container/array/hkarray.inl:76
namespace ns_hkArrayBase_hknpCharacterProxy_ObjectInteraction_reserve {
extern "C" void hkArrayUtil_reserve(int32_t* res, void* alloc, void* arr, int numElem, int elemSize);

struct hkArray16 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

int32_t* hkArrayBase_hknpCharacterProxy_ObjectInteraction_reserve(hkArray16* self, int32_t* res, void* alloc, int n) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = cap + cap;
        hkArrayUtil_reserve(res, alloc, self, (n < cap2) ? cap2 : n, 0x30);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace ns_hkArrayBase_hknpCharacterProxy_ObjectInteraction_reserve

// @f4 0x141a706e0  Havok/common/base/container/array/hkarray.inl:76
namespace ns_hkArrayBase_hkSurfaceConstraintInfo_reserve {
extern "C" void hkArrayUtil_reserve(int32_t* res, void* alloc, void* arr, int numElem, int elemSize);

struct hkArray16 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

int32_t* hkArrayBase_hkSurfaceConstraintInfo_reserve(hkArray16* self, int32_t* res, void* alloc, int n) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = cap + cap;
        hkArrayUtil_reserve(res, alloc, self, (n < cap2) ? cap2 : n, 0x40);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace ns_hkArrayBase_hkSurfaceConstraintInfo_reserve

// @f4 0x141a70730  Havok/common/base/container/array/hkarray.inl:76
namespace ns_hkArrayBase_hkSurfaceConstraintInteraction_reserve {
extern "C" void hkArrayUtil_reserve(int32_t* res, void* alloc, void* arr, int numElem, int elemSize);

struct hkArray16 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

int32_t* hkArrayBase_hkSurfaceConstraintInteraction_reserve(hkArray16* self, int32_t* res, void* alloc, int n) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = cap + cap;
        hkArrayUtil_reserve(res, alloc, self, (n < cap2) ? cap2 : n, 0x10);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace ns_hkArrayBase_hkSurfaceConstraintInteraction_reserve

// @f4 0x141a70780  Havok/common/base/container/array/hkarray.inl:310
namespace ns_hkArrayBase_hkSurfaceConstraintInfo_setSize {
// src: Havok (hkArrayBase<T>::_setSize for a 64-byte element): sets the size to n, first reserving
// max(n, twice the capacity) through hkArrayUtil::_reserve when the capacity is too small.



struct Element
{
    char data[0x40];
};

// src: Havok (hkArrayBase<T>)
template <class T>
class LocalHkArrayBase
{
public:
    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }
    void _setSize(hkMemoryAllocator& alloc, int n);

    T* m_data;                 // 00
    int m_size;                // 08
    int m_capacityAndFlags;    // 0c
};

// src: Havok (hkArrayUtil::_reserve)
hkResult hkArrayUtil_reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);

template <class T>
void LocalHkArrayBase<T>::_setSize(hkMemoryAllocator& alloc, int n)
{
    if (getCapacity() < n) {
        int capacity2 = 2 * getCapacity();
        int newCapacity = (n < capacity2) ? capacity2 : n;
        hkArrayUtil_reserve(alloc, this, newCapacity, sizeof(T));
    }
    m_size = n;
}

template class LocalHkArrayBase<Element>;
}   // namespace ns_hkArrayBase_hkSurfaceConstraintInfo_setSize

// @f4 0x141a707e0  Havok/common/base/container/array/hkarray.inl:310
namespace ns_hkArrayBase_hkSurfaceConstraintInteraction_setSize {
// Stand-in for the array this method grows: inline data pointer, element count,
// and a packed capacity word whose low 30 bits hold the real capacity.
struct StageArray {
    void* data;
    int size;
    int capacityFlags;
};

// Grows the backing store of an array to at least minCount elements and writes
// the outcome to *result.  src: call site
extern "C" void* hkArrayUtil_reserve(bool* result, void* allocator, StageArray* array,
                               int minCount, int itemSize);

void hkArrayBase_hkSurfaceConstraintInteraction_setSize(StageArray* array, void* alloc, int count)
{
    int capacity = array->capacityFlags & 0x3fffffff;
    if (capacity < count) {
        int doubled = capacity + capacity;
        int newCapacity = count < doubled ? doubled : count;
        bool result;
        hkArrayUtil_reserve(&result, alloc, array, newCapacity, 2 * sizeof(void*));
        array->size = count;
    } else {
        array->size = count;
    }
}
}   // namespace ns_hkArrayBase_hkSurfaceConstraintInteraction_setSize

// @f4 0x141a70860  Havok/common/base/types/hkSignalSlots.hxx:58
namespace ns_hkSignal1_MemberSlot_call_hknpCharacterProxy {
struct Object
{
    void hkSignal1_MemberSlot_call_hknpCharacterProxy();

    uint8_t unk00[0x10];
    void* context; // 0x10
    void (*callback)(void* context); // 0x18
};

// Calls the callback with the context.
void Object::hkSignal1_MemberSlot_call_hknpCharacterProxy()
{
    callback(context);
}
}   // namespace ns_hkSignal1_MemberSlot_call_hknpCharacterProxy

// @f4 0x141a70870  Havok/common/base/container/array/hkarray.inl:90
namespace ns_hkArrayBase_hknpCharacterProxyListener_clear {
// hkArrayBase_hknpCharacterProxyListener_clear: sets the 32-bit value at +0x08 to zero.
// src: reasoned (name unknown)
struct Object {
    uint64_t unk00;  // 00
    uint32_t value;  // 08

    void hkArrayBase_hknpCharacterProxyListener_clear();
};

void Object::hkArrayBase_hknpCharacterProxyListener_clear()
{
    value = 0;
}
}   // namespace ns_hkArrayBase_hknpCharacterProxyListener_clear

// @f4 0x141a70880  Havok/common/base/container/array/hkarray.inl:90
namespace ns_hkArrayBase_hknpCharacterProxy_Contact_clear {
// hkArrayBase_hknpCharacterProxy_Contact_clear: sets the 32-bit value at +0x08 to zero.
// src: reasoned (name unknown)
struct Object {
    uint64_t unk00;  // 00
    uint32_t value;  // 08

    void hkArrayBase_hknpCharacterProxy_Contact_clear();
};

void Object::hkArrayBase_hknpCharacterProxy_Contact_clear()
{
    value = 0;
}
}   // namespace ns_hkArrayBase_hknpCharacterProxy_Contact_clear

// @f4 0x141a70890  Havok/common/base/container/array/hkarray.inl:90
namespace ns_hkArrayBase_hknpCharacterProxyInternals_TriggerHit_clear {
// hkArrayBase_hknpCharacterProxyInternals_TriggerHit_clear: sets the 32-bit value at +0x08 to zero.
// src: reasoned (name unknown)
struct Object {
    uint64_t unk00;  // 00
    uint32_t value;  // 08

    void hkArrayBase_hknpCharacterProxyInternals_TriggerHit_clear();
};

void Object::hkArrayBase_hknpCharacterProxyInternals_TriggerHit_clear()
{
    value = 0;
}
}   // namespace ns_hkArrayBase_hknpCharacterProxyInternals_TriggerHit_clear

// @f4 0x141a708a0  Havok/common/base/container/array/hkarray.inl:90
namespace ns_hkArrayBase_hknpCharacterProxy_TriggerShape_clear {
// hkArrayBase_hknpCharacterProxy_TriggerShape_clear: sets the 32-bit value at +0x08 to zero.
// src: reasoned (name unknown)
struct Object {
    uint64_t unk00;  // 00
    uint32_t value;  // 08

    void hkArrayBase_hknpCharacterProxy_TriggerShape_clear();
};

void Object::hkArrayBase_hknpCharacterProxy_TriggerShape_clear()
{
    value = 0;
}
}   // namespace ns_hkArrayBase_hknpCharacterProxy_TriggerShape_clear

// @f4 0x141a708b0  Havok/common/base/container/array/hkarray.inl:90
namespace ns_hkArrayBase_hkSurfaceConstraintInfo_clear {
// hkArrayBase_hkSurfaceConstraintInfo_clear: sets the 32-bit value at +0x08 to zero.
// src: reasoned (name unknown)
struct Object {
    uint64_t unk00;  // 00
    uint32_t value;  // 08

    void hkArrayBase_hkSurfaceConstraintInfo_clear();
};

void Object::hkArrayBase_hkSurfaceConstraintInfo_clear()
{
    value = 0;
}
}   // namespace ns_hkArrayBase_hkSurfaceConstraintInfo_clear

// @f4 0x141a708c0  Havok/common/base/container/array/hkarray.inl:90
namespace ns_hkArrayBase_hkSurfaceConstraintInteraction_clear {
// hkArrayBase_hkSurfaceConstraintInteraction_clear: sets the 32-bit value at +0x08 to zero.
// src: reasoned (name unknown)
struct Object {
    uint64_t unk00;  // 00
    uint32_t value;  // 08

    void hkArrayBase_hkSurfaceConstraintInteraction_clear();
};

void Object::hkArrayBase_hkSurfaceConstraintInteraction_clear()
{
    value = 0;
}
}   // namespace ns_hkArrayBase_hkSurfaceConstraintInteraction_clear

// @f4 0x141a708d0  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hknpCharacterProxyListener {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkArray_clearAndDeallocate_hknpCharacterProxyListener(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 8);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace ns_hkArray_clearAndDeallocate_hknpCharacterProxyListener

// @f4 0x141a70930  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_Contact {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkArray_clearAndDeallocate_Contact(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 64);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace ns_hkArray_clearAndDeallocate_Contact

// @f4 0x141a70990  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hknpCharacterProxyInternals {
// The Havok container heap allocator; slot 4 frees a buffer.
struct hkMemoryAllocator {
    virtual void Slot0();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void BufFree(void* buffer, int32_t bytes);
};
// The allocator instance (hkContainerHeapAllocator::s_alloc).
extern char hkContainerHeapAllocator_s_alloc[];

// A 16-byte element.
struct TriggerHit {
    float v[4];
};

// hkArray<Item>: data, size, capacity (top bit = buffer not owned).
struct HavokArray {
    TriggerHit* data;  // 00
    int32_t size;         // 08
    int32_t capacity;     // 0C

    void hkArray_clearAndDeallocate_hknpCharacterProxyInternals();
};

// hkArray::clearAndDeallocate.
void HavokArray::hkArray_clearAndDeallocate_hknpCharacterProxyInternals()
{
    size = 0;
    if (capacity >= 0)
    {
        reinterpret_cast<hkMemoryAllocator*>(hkContainerHeapAllocator_s_alloc)->BufFree(data, (capacity & 0x3fffffff) * static_cast<int32_t>(sizeof(TriggerHit)));
    }
    data = NULL;
    capacity = static_cast<int32_t>(0x80000000);
}
}   // namespace ns_hkArray_clearAndDeallocate_hknpCharacterProxyInternals

// @f4 0x141a709f0  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_TriggerShape {
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];

struct hkArray48 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

void hkArray_clearAndDeallocate_TriggerShape(hkArray48* self) {
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0) {
        hkMemoryAllocator* alloc = (hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc;
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 12);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace ns_hkArray_clearAndDeallocate_TriggerShape

// @f4 0x141a70a50  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hkSurfaceConstraintInfo {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkArray_clearAndDeallocate_hkSurfaceConstraintInfo(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 64);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace ns_hkArray_clearAndDeallocate_hkSurfaceConstraintInfo

// @f4 0x141a70ab0  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hkSurfaceConstraintInteraction {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkArray_clearAndDeallocate_hkSurfaceConstraintInteraction(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 16);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace ns_hkArray_clearAndDeallocate_hkSurfaceConstraintInteraction

// @f4 0x141a70b10  Havok/common/base/container/array/hkarray.h:351
namespace ns_hkArray_expandOne_hknpCharacterProxy {
struct ArrayAllocator;
extern ArrayAllocator hkContainerHeapAllocator_s_alloc;


struct ObjectInteraction
{
    Vector4 rows[3];
};

struct TransformArray
{
    ObjectInteraction* entries;
    int32_t count;
    uint32_t capacityAndFlags;

    ObjectInteraction* hkArray_expandOne_hknpCharacterProxy();
};

void hkArrayUtil_reserveMore(ArrayAllocator* allocator, TransformArray* array, int32_t elementSize);

ObjectInteraction* TransformArray::hkArray_expandOne_hknpCharacterProxy()
{
    if (count == static_cast<int32_t>(capacityAndFlags & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, this, sizeof(ObjectInteraction));

    ObjectInteraction* entry = &entries[count];
    ++count;
    return entry;
}
}   // namespace ns_hkArray_expandOne_hknpCharacterProxy

// @f4 0x141a70b60  Havok/common/base/container/array/hkarray.h:351
namespace ns_hkArray_expandOne_hknpCharacterProxyInternals {
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];
extern "C" void hkArrayUtil_reserveMore(const void** alloc, void* arr, int elemSize);
struct TriggerHit { uint64_t a, b; };
struct hkArray16 { TriggerHit* m_data; int32_t m_size; int32_t m_capacityAndFlags; };
TriggerHit* hkArray_expandOne_hknpCharacterProxyInternals(hkArray16* self) {
    if (self->m_size == (self->m_capacityAndFlags & 0x3fffffff)) {
        hkArrayUtil_reserveMore(hkContainerHeapAllocator_s_alloc, self, (int)sizeof(TriggerHit));
    }
    return &self->m_data[self->m_size++];
}
}   // namespace ns_hkArray_expandOne_hknpCharacterProxyInternals

// @f4 0x141a70cf0  Havok/common/base/types/hkSignalSlots.hxx:61
namespace ns_hkSignal1_MemberSlot_matchMethod_hknpCharacterProxy {
// hkSignal1<hknpWorld*>::MemberSlot<hknpCharacterProxy, void (hknpCharacterProxy::*)(hknpWorld*)>::matchMethod
// src: PDB 1.10.155
// src: reasoned (hkSlot / Slot member layout: hkSignalSlots.h)


struct hkMemberSlot : hkSlot
{
    // A pointer to a member function of hknpCharacterProxy, stored as a plain code pointer.
    void* m_method;   // +0x18
};

int hkSignal1_MemberSlot_matchMethod_hknpCharacterProxy(const hkMemberSlot* self, const void* methodData, int methodLength)
{
    return methodLength == sizeof(void*) && *(const void**)methodData == self->m_method;
}
}   // namespace ns_hkSignal1_MemberSlot_matchMethod_hknpCharacterProxy

// @f4 0x141a70d10  Havok/common/base/container/array/hkarray.h:345
namespace ns_hkArray_hknpCharacterProxy_Contact_hkContainerHeapAllocator_pushBack {
// hkArray_hknpCharacterProxy_Contact_hkContainerHeapAllocator_pushBack: appends a 4x4 matrix to a growable array, growing it through the array
// allocator when it is full.

struct ArrayAllocator
{
    unsigned char pad00[0x8];
};

extern ArrayAllocator hkContainerHeapAllocator_s_alloc;

struct Contact
{
    __m128 rows[4];
};

struct MatrixArray
{
    void hkArray_hknpCharacterProxy_Contact_hkContainerHeapAllocator_pushBack(const Contact& a_value);

    Contact* data;
    int size;
    unsigned int capacity;
};

void hkArrayUtil_reserveMore(ArrayAllocator* a_allocator, MatrixArray* a_array, unsigned int a_elementSize);

void MatrixArray::hkArray_hknpCharacterProxy_Contact_hkContainerHeapAllocator_pushBack(const Contact& e)
{
    if (size == static_cast<int>(capacity & 0x3fffffff)) {
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, this, 0x40);
    }
    new (data + size) Contact(e);
    ++size;
}
}   // namespace ns_hkArray_hknpCharacterProxy_Contact_hkContainerHeapAllocator_pushBack

// @f4 0x141a70d80  Havok/common/base/container/array/hkarray.h:345
namespace ns_hkArray_pushBack_hknpCharacterProxy {
// One 12-byte stored element.  src: reasoned name
struct TriggerShape
{
    uint32_t m_bodyId;   // +0x00
    uint32_t m_shapeKey;   // +0x04
    uint32_t c;   // +0x08
};

// The array: data, element count and the packed capacity-and-flags word.
// src: reasoned name
struct Array
{
    TriggerShape* data;             // +0x00
    int32_t  count;            // +0x08
    int32_t  capacityAndFlags; // +0x0c
};

// Grows the array to hold one more element.  src: reasoned name
extern "C" void hkArrayUtil_reserveMore(void* allocator, void* array, uint32_t elementSize);

// The array allocator singleton.  src: reasoned name
extern "C" char hkContainerHeapAllocator_s_alloc[];

// Appends one element to the array.  src: reasoned name
void hkArray_pushBack_hknpCharacterProxy(Array* self, const TriggerShape* e)
{
    if (self->count == (self->capacityAndFlags & 0x3fffffff))
        hkArrayUtil_reserveMore(hkContainerHeapAllocator_s_alloc, self, 0xc);

    TriggerShape* element = &self->data[self->count];
    if (element != NULL)
    {
        element->m_bodyId = e->m_bodyId;
        element->m_shapeKey = e->m_shapeKey;
        element->c = e->c;
    }
    ++self->count;
}
}   // namespace ns_hkArray_pushBack_hknpCharacterProxy

// @f4 0x141a70e40  Havok/common/base/container/array/hkarray.h:346
namespace ns_hkArray_reserve_hknpCharacterProxy {
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];
extern "C" void hkArrayUtil_reserve(int32_t* res, const void** alloc, void* arr, int numElem, int elemSize);
struct hkArray32 { void* m_data; int32_t m_size; int32_t m_capacityAndFlags; };
int32_t* hkArray_reserve_hknpCharacterProxy(hkArray32* self, int32_t* res, int size) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < size) {
        int cap2 = cap + cap;
        hkArrayUtil_reserve(res, hkContainerHeapAllocator_s_alloc, self, (size < cap2) ? cap2 : size, 0x30);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace ns_hkArray_reserve_hknpCharacterProxy

// @f4 0x141a70f10  Havok/common/base/container/array/hkarray.h:348
namespace ns_hkArray_hkSurfaceConstraintInfo_hkContainerHeapAllocator_setSize {
// Havok's heap allocator interface.  src: modding community (Buffout 4 PDB)
class hkMemoryAllocator;



// Havok's untyped array growth.  src: modding community (Buffout 4 PDB)
struct hkArrayUtil {
    // hkArrayUtil::_reserve  // src: modding community (Buffout 4 PDB)
    static hkResult hkArrayUtil_reserve(hkMemoryAllocator& allocator, void* array, int requestedCapacity, int elementSize);
    // hkArrayUtil::_reserveMore  // src: modding community (Buffout 4 PDB)
    static void hkArrayUtil_reserveMore(hkMemoryAllocator& allocator, void* array, int elementSize);
};

// class key unknown (no RTTI)
struct hkSurfaceConstraintInfo {
    uint8_t data[0x40];  // src: reasoned (the size the code uses)
};


// hkContainerHeapAllocator::s_alloc  // src: reasoned (the allocator Havok containers use)
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

// The allocator Havok containers use.  src: modding community (Buffout 4 PDB)
struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

// Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T, class Allocator>
class hkArray : public hkArrayBase<T> {
public:
    hkResult reserve(int n);
    hkResult reserveExactly(int n);
    void setSize(int n);
};

// Sets the item count, growing the block when needed.  src: modding community (Buffout 4 PDB)
template <>
void hkArray<hkSurfaceConstraintInfo, hkContainerHeapAllocator>::setSize(int size)
{
    int capacity = getCapacity();
    if (capacity < size) {
        int doubled = capacity * 2;
        int newCapacity = size < doubled ? doubled : size;
        hkArrayUtil::hkArrayUtil_reserve(hkContainerHeapAllocator::get(), this, newCapacity, sizeof(hkSurfaceConstraintInfo));
    }
    m_size = size;
}
}   // namespace ns_hkArray_hkSurfaceConstraintInfo_hkContainerHeapAllocator_setSize

// @f4 0x141a70f70  Havok/common/base/container/array/hkarray.h:348
namespace ns_hkArray_hkSurfaceConstraintInteraction_hkContainerHeapAllocator_setSize {
// src: PDB 1.10.155
struct hkArrayBase_hkSurfaceConstraintInteraction {
    void* m_data;
    uint32_t m_size;
    uint32_t m_capacityAndFlags;
};


extern unsigned char hkContainerHeapAllocator_s_alloc[];

// hkArrayUtil::_reserve  // src: PDB 1.10.155
void hkArrayUtil_reserve(hkResult* result, void* allocator, void** ppData, uint32_t capacity, uint32_t itemSize);

// hkArray<hkSurfaceConstraintInteraction,hkContainerHeapAllocator>::setSize  // src: PDB 1.10.155
void hkArray_hkSurfaceConstraintInteraction_hkContainerHeapAllocator_setSize(hkArrayBase_hkSurfaceConstraintInteraction* thisPtr, int size)
{
    int capacity = thisPtr->m_capacityAndFlags & 0x3FFFFFFF;
    if (capacity < size) {
        int doubled = capacity * 2;
        int newCapacity = size;
        if (size < doubled)
            newCapacity = doubled;
        hkResult result;
        hkArrayUtil_reserve(&result, hkContainerHeapAllocator_s_alloc, &thisPtr->m_data, newCapacity, 16);
        thisPtr->m_size = size;
    } else {
        thisPtr->m_size = size;
    }
}
}   // namespace ns_hkArray_hkSurfaceConstraintInteraction_hkContainerHeapAllocator_setSize
