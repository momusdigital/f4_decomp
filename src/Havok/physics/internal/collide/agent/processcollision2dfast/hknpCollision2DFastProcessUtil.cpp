// Functions of Havok/physics/internal/collide/agent/processcollision2dfast/hknpCollision2DFastProcessUtil in the original source (src: PDB 1.10.155).
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <xmmintrin.h>
#include <type_traits>
#include "hknpSolverInfo.h"
#include <emmintrin.h>
#include <intrin.h>
#include "hkAabb16.h"
#include "hknpCollisionTypes.h"

// @f4 0x141910a00  Havok/physics/internal/collide/agent/processcollision2dfast/hknpCollision2DFastProcessUtil.inl:46
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// Layout header for hknpCollision2dUtil_computePlanesInA (0x141910a00, 349 bytes). Inline this text into the source; keep the shared include.
//
// decorated:
// params:     bothShapesAreConvexPolytope, shapeA, faceA, shapeB, faceB, aTb, planeAinAout, minAngleAOut, planeBinAout, minAngleBOut
// locals:     planeBinB, minAngleBOutMem, minAngleAOutMem, planeAinAMem, planeBinBMem  (names only: the PDB facts carry no local types)
// inlined:    getFaceInfo, transformPlaneEquation, load
// vcalls:     through vtable slots +0x68 (slot 13)
// lines:      22 statement groups from the dev PDB line table (1.10.155 rva 0x19109f0, identical)
//   +0x00..+0x17 hknpcollision2dfastprocessutil.inl:46  7 ins  INLINED from hknpcollision2dfastprocessutil.inl
//   +0x18..+0x1b hknpcollision2dfastprocessutil.inl:48  2 ins  INLINED from hknpcollision2dfastprocessutil.inl
//   +0x1c..+0x4c hknpcollision2dfastprocessutil.inl:51  10 ins  INLINED from hknpcollision2dfastprocessutil.inl
//   +0x4d..+0x4f hknpcollision2dfastprocessutil.inl:52  1 ins  INLINED from hknpcollision2dfastprocessutil.inl
//   +0x50..+0x51 hknpcollision2dfastprocessutil.inl:51  1 ins  INLINED from hknpcollision2dfastprocessutil.inl
//   +0x52..+0x81 hknpcollision2dfastprocessutil.inl:52  11 ins  INLINED from hknpcollision2dfastprocessutil.inl
//   +0x82..+0x83 hknpcollision2dfastprocessutil.inl:54  1 ins  INLINED from hknpcollision2dfastprocessutil.inl
//   +0x84..+0x9d hknpcollision2dfastprocessutil.inl:59  6 ins  calls qword ptr [rax + 0x68]  INLINED from hknpcollision2dfastprocessutil.inl
//   +0x9e..+0xa9 hknpcollision2dfastprocessutil.inl:62  2 ins  INLINED from hknpcollision2dfastprocessutil.inl
//   +0xaa..+0xae hknpcollision2dfastprocessutil.inl:61  1 ins  INLINED from hknpcollision2dfastprocessutil.inl
//   +0xaf..+0xb0 hknpcollision2dfastprocessutil.inl:62  1 ins  INLINED from hknpcollision2dfastprocessutil.inl
//   +0xb1..+0xc5 hknpcollision2dfastprocessutil.inl:64  6 ins  calls qword ptr [rax + 0x68]  INLINED from hknpcollision2dfastprocessutil.inl
//   +0xc6..+0xcd hknpcollision2dfastprocessutil.inl:66  1 ins  INLINED from hknpcollision2dfastprocessutil.inl
//   +0xce..+0xd5 hknpcollision2dfastprocessutil.inl:67  1 ins  INLINED from hknpcollision2dfastprocessutil.inl
//   +0xd6..+0xdd hknpcollision2dfastprocessutil.inl:66  2 ins  INLINED from hknpcollision2dfastprocessutil.inl
//   +0xde..+0xe3 hknpcollision2dfastprocessutil.inl:67  2 ins  INLINED from hknpcollision2dfastprocessutil.inl
//   +0xe4..+0xeb hknpcollision2dfastprocessutil.inl:69  1 ins  INLINED from hknpcollision2dfastprocessutil.inl
//   +0xec..+0xf0 hknpcollision2dfastprocessutil.inl:70  1 ins  INLINED from hknpcollision2dfastprocessutil.inl
//   +0xf1..+0x14a hknpcollision2dfastprocessutil.inl:69  25 ins  INLINED from hknpcollision2dfastprocessutil.inl
//   +0x14b..+0x14f hknpcollision2dfastprocessutil.inl:70  1 ins  INLINED from hknpcollision2dfastprocessutil.inl
//   +0x150..+0x156 hknpcollision2dfastprocessutil.inl:69  2 ins  INLINED from hknpcollision2dfastprocessutil.inl
//   +0x157..+0x15c hknpcollision2dfastprocessutil.inl:70  3 ins  INLINED from hknpcollision2dfastprocessutil.inl
//   statement order: 46 48 51 52 51 52 54 59 62 61 62 64 66 67 66 67 69 70 69 70 69 70
// NOTE:       hkArray growth: the prelude's pushBack/reserve name hkContainerHeapAllocator::s_alloc (game: hkContainerHeapAllocator_s_alloc). On 2026-11-28
//             the checker showed that lea as an unnamed [rip] row with s_alloc, with extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc
//             and with a byte-array cast alike (one row each time); pushBack and an explicit _reserveMore + pushBackUnchecked gave the same code.
//             Index with a[(int)i] (operator[]), not a.begin()[i]: on 141755c00 begin() moved the address math (5 rows -> 15).
// object:     hknpCollision2DFastProcessUtil.obj  (module hknpCollision2DFastProcessUtil.obj, compiler 17.0.61219.0, build_diff identical, tier high)
// source:     Havok/Physics/Internal/Collide/Agent/ProcessCollision2DFast/hknpCollision2DFastProcessUtil.cpp
// flags:      -Zi -W4 -WX -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuPhysics/Internal/hknpInternal.h -Gd -TP
// NOTE:       this unit is /fp:fast WITHOUT /EHsc (no C++ exception handling): check with those flags
// defines:    _WINDOWS WIN32 _WIN32 NDEBUG _LIB _ALLOW_ITERATOR_DEBUG_LEVEL_MISMATCH HK_PHYSICS_BUILD HK_DISABLE_MATH_CONSTRUCTORS HK_DISABLE_OLD_VECTOR4_INTERFACE HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION _UNICODE UNICODE
// types:      0 defined here, 0 forward-declared, 0 enums
// Every field below is at its PDB offset; the checks at the end generate no code.

#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif


class hknpShapeSignals;
class hknpShapeKeyMask;
class hkRefCountedProperties;
typedef char sz_shape[sizeof(hknpConvexPolytopeShape) == 80 ? 1 : -1];
typedef char off_planes[offsetof(hknpConvexPolytopeShape, m_planes) == 64 ? 1 : -1];

void hknpCollision2dUtil_computePlanesInA(int bothShapesAreConvexPolytope, hknpShape const * shapeA, int faceA, hknpShape const * shapeB, int faceB, hkTransformf const & aTb, hkVector4f * planeAinAout, int * minAngleAOut, hkVector4f * planeBinAout, int * minAngleBOut)
{
    hkVector4f planeBinB;
    if (bothShapesAreConvexPolytope)
    {
        const hknpConvexPolytopeShape* polyA = static_cast<const hknpConvexPolytopeShape*>(shapeA);
        const hknpConvexPolytopeShape* polyB = static_cast<const hknpConvexPolytopeShape*>(shapeB);
        polyB->hknpConvexPolytopeShape::getFaceInfo(faceB, planeBinB, *minAngleBOut);
        polyA->hknpConvexPolytopeShape::getFaceInfo(faceA, *planeAinAout, *minAngleAOut);
    }
    else
    {
        int minAngleBOutMem;
        hkVector4f planeBinBMem;
        shapeB->getFaceInfo(faceB, planeBinBMem, minAngleBOutMem);
        planeBinB = planeBinBMem;
        *minAngleBOut = minAngleBOutMem;
        int minAngleAOutMem;
        hkVector4f planeAinAMem;
        shapeA->getFaceInfo(faceA, planeAinAMem, minAngleAOutMem);
        *planeAinAout = planeAinAMem;
        *minAngleAOut = minAngleAOutMem;
    }
    hkVector4fUtil::transformPlaneEquation(aTb, planeBinB, *planeBinAout);
}
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141910db0  Havok/physics/internal/collide/agent/processcollision2dfast/hknpCollision2DFastProcessUtil.inl:320
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_setupManifoldAndCvxManifoldCache {
#define HK_DISABLE_MATH_CONSTRUCTORS


struct hknpBodyQuality {
  int m_priority;
  unsigned m_supportedFlags, m_requestedFlags;
};

struct hknpMotion {
  char m_motionState[56];
  unsigned short m_motionPropertiesId;
};

class hknpMaterial {
public:
  char m_nameAndOwnership[12];
  hknpCollisionFlags m_flags;
};

struct hknpCdBodyBase {
  const hknpBody *m_body;
  const hknpBodyQuality *m_quality;
  const hknpMotion *m_motion;
  const class hknpShape *m_rootShape;
  const hknpMaterial *m_material;
  unsigned m_shapeKey;
};

struct hknpMotionProperties {
  unsigned m_isExclusive;
  hknpCollisionFlags m_flags;
  char m_parameters[56];
};

class hknpModifierSharedData;
class hknpSimulationThreadContext;
struct hknpCollisionCacheDestructReason {
  enum Enum : int;
};

class hknpManifoldCollisionCache;
struct hknpManifold {
  char m_contactGeometry[144];
  unsigned char m_manifoldType, m_useIncreasedIterations, m_isNewSurface, m_isNewManifold;
  int m_numVerticesOfQuad;
  const hknpMaterial *m_materialB;
  unsigned m_shapeKeyA, m_shapeKeyB;
  hknpManifoldCollisionCache *m_collisionCache, *m_collisionCacheInMainMemory;
  hkVector4f m_comAOffset, m_comBOffset, m_invInertiaAndMassFactorA, m_invInertiaAndMassFactorB;
};

class hknpManifoldCollisionCache {
public:
  unsigned m_bodies[2];
  unsigned char m_type, m_sizeDiv16, m_scratch, m_properties;
  unsigned short m_linearTim, m_qualityFlagsOrTriggerFlags;
  char m_gskCache[5];
  unsigned char m_propertyKeysUsed;
  unsigned short m_shapeBmaterialId;
  unsigned m_propertyOffsets;
  unsigned m_separatingNormal;
  unsigned m_manifoldSolverInfo;
  hknpCollisionFlags m_collisionFlags;
  void demoteToCvxCvxCache() {
    m_propertyKeysUsed = 0;
    m_propertyOffsets = 0;
    m_properties = 0;
    m_sizeDiv16 = 2;
  }
  void setFrictionAndRestitution(const hknpMaterial &, const hknpMaterial &);
  void fireManifoldDestroyed(const hknpSimulationThreadContext &, const hknpModifierSharedData &,
                             const hknpCdBodyBase &, const hknpCdBodyBase &,
                             hknpCollisionCacheDestructReason::Enum);
};

class hknpModifier {
public:
  struct ManifoldCreatedCallbackInput {
    hknpManifoldCollisionCache *m_collisionCache;
    hknpManifoldCollisionCache *m_collisionCacheInMainMemory;
    hknpManifold *m_manifold;
  };
  virtual ~hknpModifier();
  virtual void getEnabledFunctions();
  virtual void manifoldCreatedCallback(const hknpSimulationThreadContext &,
                                       const hknpModifierSharedData &, const hknpCdBodyBase &,
                                       const hknpCdBodyBase &, ManifoldCreatedCallbackInput &);
  virtual void manifoldProcessCallback(const hknpSimulationThreadContext &,
                                       const hknpModifierSharedData &, const hknpCdBodyBase &,
                                       const hknpCdBodyBase &, hknpManifold &);
  virtual void manifoldDestroyedCallback(const hknpSimulationThreadContext &,
                                         const hknpModifierSharedData &, const hknpCdBodyBase &,
                                         const hknpCdBodyBase &, hknpManifoldCollisionCache *, int);
};

struct hknpWeldingModifier {
  virtual ~hknpWeldingModifier();
  struct WeldingInfo {
    unsigned m_qualityFlags;
  };
  virtual void postMeshCollideCallback(const hknpSimulationThreadContext &,
                                       const hknpModifierSharedData &, WeldingInfo &,
                                       const hknpCdBodyBase &, const hknpCdBodyBase &,
                                       hknpManifold *, int);
};

struct hknpModifierManager {
  struct ModifierEntry {
    hknpCollisionFlags m_enablingFlags;
    hknpModifier *m_modifier;
  };
  struct ModifierEntries {
    unsigned m_allEnablingFlags;
    int m_numModifiers;
    ModifierEntry m_entries[8];
  };
  ModifierEntries m_modifiersPerFunction[10];
  hknpWeldingModifier *m_neighborWeldingModifier, *m_motionWeldingModifier,
      *m_triangleWeldingModifier;
  char m_detectors[136];
  hknpCollisionFlags m_globalBodyFlags;
};

class hknpSimulationThreadContext {
public:
  char m_libraries[40];
  hkPadSpu<const hknpMotionProperties *> m_motionProperties;
  hkPadSpu<hknpModifierManager *> m_modifierManager;
};
// The cache and output stores leave both input materials live for the friction update.
// The main-memory slot is unused here. Both cache fields receive the same pointer.
// src: PC_PDB_2019 0x141910db0
int setupManifoldAndCvxManifoldCache(
    const hknpSimulationThreadContext &tl, const hknpModifierSharedData &sharedData,
    const hknpCdBodyBase &cdBodyA, const hknpCdBodyBase &cdBodyB, int delayProcessCallback,
    int numContactPoints, hknpManifoldCollisionCache *__restrict manifoldCache,
    hknpManifoldCollisionCache *cacheOnPpu, unsigned cacheQualityFlags,
    hknpManifold *__restrict manifoldOut, int numManifoldsGenerated) {
  if (numContactPoints) {
    manifoldOut->m_shapeKeyA = cdBodyA.m_shapeKey;
    const hknpMaterial *materialB = cdBodyB.m_material;
    manifoldOut->m_shapeKeyB = cdBodyB.m_shapeKey;
    manifoldOut->m_collisionCache = manifoldCache;
    manifoldOut->m_materialB = materialB;
    manifoldOut->m_collisionCacheInMainMemory = manifoldCache;
    manifoldOut->m_manifoldType = 0;
    manifoldOut->m_useIncreasedIterations = (cacheQualityFlags >> 6) & 1;
    manifoldOut->m_comAOffset.setZero();
    manifoldOut->m_comBOffset.setZero();
    manifoldOut->m_invInertiaAndMassFactorA.setConstant<HK_QUADREAL_1>();
    manifoldOut->m_invInertiaAndMassFactorB.setConstant<HK_QUADREAL_1>();
    ++numManifoldsGenerated;
    manifoldOut->m_isNewManifold = 0;

    hknpCollisionFlags combinedBodyAndMaterialFlags;
    combinedBodyAndMaterialFlags.setAll(
        tl.m_motionProperties[cdBodyA.m_motion->m_motionPropertiesId].m_flags.get());
    combinedBodyAndMaterialFlags.orWith(
        tl.m_motionProperties[cdBodyB.m_motion->m_motionPropertiesId].m_flags.get());
    combinedBodyAndMaterialFlags.orWith(cdBodyA.m_material->m_flags.get());
    combinedBodyAndMaterialFlags.orWith(cdBodyB.m_material->m_flags.get());
    combinedBodyAndMaterialFlags.orWith(tl.m_modifierManager->m_globalBodyFlags.get());
    combinedBodyAndMaterialFlags.orWith(cdBodyA.m_body->m_flags.get());
    combinedBodyAndMaterialFlags.orWith(cdBodyB.m_body->m_flags.get());

    if (manifoldCache->m_propertyOffsets == 0xaaa00) {
      manifoldCache->m_propertyOffsets = 0;
      manifoldOut->m_isNewSurface = manifoldOut->m_isNewManifold = 1;
      manifoldCache->m_collisionFlags = combinedBodyAndMaterialFlags;
      manifoldCache->setFrictionAndRestitution(*cdBodyA.m_material, *materialB);
      hknpModifier::ManifoldCreatedCallbackInput callbackInput;
      callbackInput.m_manifold = manifoldOut;
      callbackInput.m_collisionCache = manifoldCache;
      callbackInput.m_collisionCacheInMainMemory = manifoldCache;
      if (tl.m_modifierManager->m_modifiersPerFunction[0].m_allEnablingFlags &
          combinedBodyAndMaterialFlags.get()) {
        const hknpModifierManager::ModifierEntries &modifiersPerFunction =
            tl.m_modifierManager->m_modifiersPerFunction[0];
        int uniqueIterator = 0;
        do {
          const hknpModifierManager::ModifierEntry &entry =
              modifiersPerFunction.m_entries[uniqueIterator];
          if (entry.m_enablingFlags.get() & combinedBodyAndMaterialFlags.get())
            entry.m_modifier->manifoldCreatedCallback(tl, sharedData, cdBodyA, cdBodyB,
                                                      callbackInput);
        } while (++uniqueIterator < modifiersPerFunction.m_numModifiers);
      }
      if (manifoldCache->m_qualityFlagsOrTriggerFlags & 1) {
        manifoldOut->m_collisionCache = 0;
        manifoldOut->m_collisionCacheInMainMemory = 0;
        manifoldCache->fireManifoldDestroyed(
            tl, sharedData, cdBodyA, cdBodyB,
            static_cast<hknpCollisionCacheDestructReason::Enum>(::hknpCollisionCacheDestructReason::CACHE_DISABLED));
        manifoldCache->demoteToCvxCvxCache();
        return numManifoldsGenerated;
      }
    }

    if (!delayProcessCallback) {
      const hknpBodyQuality &qA = *cdBodyA.m_quality;
      const hknpBodyQuality &qB = *cdBodyB.m_quality;
      unsigned combinedBodyQuality =
          (qA.m_priority >= qB.m_priority ? qA.m_requestedFlags & qB.m_supportedFlags
                                          : qA.m_supportedFlags & qB.m_requestedFlags) &
          ~0x280u;
      const hknpModifierManager *manager = tl.m_modifierManager;
      if (combinedBodyQuality & 0x380) {
        hknpWeldingModifier *modifier = 0;
        if (combinedBodyQuality & 0x80)
          modifier = manager->m_neighborWeldingModifier;
        else if (combinedBodyQuality & 0x100)
          modifier = manager->m_motionWeldingModifier;
        else if (combinedBodyQuality & 0x200)
          modifier = manager->m_triangleWeldingModifier;
        hknpWeldingModifier::WeldingInfo info = {combinedBodyQuality};
        modifier->postMeshCollideCallback(tl, sharedData, info, cdBodyA, cdBodyB, manifoldOut, 1);
      }
      if (tl.m_modifierManager->m_modifiersPerFunction[1].m_allEnablingFlags &
          combinedBodyAndMaterialFlags.get()) {
        const hknpModifierManager::ModifierEntries &modifiersPerFunction =
            tl.m_modifierManager->m_modifiersPerFunction[1];
        int uniqueIterator = 0;
        do {
          const hknpModifierManager::ModifierEntry &e =
              modifiersPerFunction.m_entries[uniqueIterator];
          if (e.m_enablingFlags.get() & combinedBodyAndMaterialFlags.get())
            e.m_modifier->manifoldProcessCallback(tl, sharedData, cdBodyA, cdBodyB, *manifoldOut);
        } while (++uniqueIterator < modifiersPerFunction.m_numModifiers);
      }
    }
  } else {
    if (manifoldCache->m_propertyOffsets != 0xaaa00) {
      hknpCollisionFlags flags;
      flags.setAll(manifoldCache->m_collisionFlags.get());
      if (tl.m_modifierManager->m_modifiersPerFunction[0].m_allEnablingFlags & flags.get()) {
        const hknpModifierManager::ModifierEntries &modifiersPerFunction =
            tl.m_modifierManager->m_modifiersPerFunction[0];
        int uniqueIterator = 0;
        do {
          const hknpModifierManager::ModifierEntry &e =
              modifiersPerFunction.m_entries[uniqueIterator];
          if (e.m_enablingFlags.get() & flags.get())
            e.m_modifier->manifoldDestroyedCallback(tl, sharedData, cdBodyA, cdBodyB, manifoldCache,
                                                    1);
        } while (++uniqueIterator < modifiersPerFunction.m_numModifiers);
      }
    }
    manifoldCache->demoteToCvxCvxCache();
  }
  return numManifoldsGenerated;
}
}   // namespace ns_setupManifoldAndCvxManifoldCache
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141911190  Havok/physics/internal/collide/agent/processcollision2dfast/hknpCollision2DFastProcessUtil.inl:539
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpCollision2DFastProcessUtil_faceFaceIntersect {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION


extern const hkVector4f hknpFullManifoldUtil_onePlusEpsilon;   // hknpFullManifoldUtil_onePlusEpsilon
extern const hkVector4f hknpFullManifoldUtil_minusEpsilon;   // hknpFullManifoldUtil_minusEpsilon
extern const hkVector4f hknpFullManifoldUtil_QuadRealEdgeDistance;   // largest distance from an edge that still counts as inside

struct hknpFullManifoldUtil
{
    static void faceFaceIntersect_2D(hknpManifoldUtilVertices* __restrict verts, int numVerticesA, int numVerticesB);
    static void faceFaceIntersect_2D_4(hknpManifoldUtilVertices* verts);

};

// Clips four edges of B against four edges of A, one to one.
__forceinline void computeMinMax(const hk4xVector2f& vertsA, const hk4xVector2f& vertsB, const hk4xVector2f& edgesA,
    const hk4xVector2f& edgesB, const hk4xVector2f& normalsB, hkVector4f& minFractions, hkVector4f& maxFractions, hkVector4f& minDistA)
{
    hk4xVector2f d; d.setSub(vertsB, vertsA);
    hkVector4f num; hk4xVector2f::dotPerpendicular(d, edgesA, num);
    hk4xVector2f::dotPerpendicular(d, normalsB, minDistA);
    hkVector4f den; hk4xVector2f::dotPerpendicular(edgesA, edgesB, den);

    hkVector4fComparison isZero = den.equalZero();
    hkVector4f invDen; invDen.setReciprocal<HK_ACC_23_BIT, HK_DIV_IGNORE>(den);
    invDen.setSelect(isZero, hkVector4f::getConstant<HK_QUADREAL_HIGH>(), invDen);
    hkVector4f f; f.setMul(num, invDen);

    hkVector4fComparison neg = den.lessZero();
    minFractions = f;
    minFractions.zeroIfTrue(neg);
    maxFractions.setSelect(neg, f, hkVector4f::getConstant<HK_QUADREAL_1>());
}

// Clips four edges of B against four edges of A, every edge against every other one.
__forceinline void computeMinMax4(const hk4xVector2f& vertsA, const hk4xVector2f& vertsB, const hk4xVector2f& edgesA,
    const hk4xVector2f& edgesB, hkVector4f& minFractions, hkVector4f& maxFractions, hkVector4f& minDistA)
{
    hk4xVector2f normalsB; normalsB.setNormalize<HK_ACC_12_BIT, HK_SQRT_SET_ZERO>(edgesB);
    hk4xVector2f vA = vertsA;
    hk4xVector2f eA = edgesA;
    computeMinMax(vA, vertsB, eA, edgesB, normalsB, minFractions, maxFractions, minDistA);
    {
        hkVector4f minF, maxF, dist;
        vA.setPermutation<hkVectorPermutation::YZWX>(vA);
        eA.setPermutation<hkVectorPermutation::YZWX>(eA);
    minDistA.setPermutation<hkVectorPermutation::YZWX>(minDistA);
        computeMinMax(vA, vertsB, eA, edgesB, normalsB, minF, maxF, dist);
        minFractions.setMax(minFractions, minF);
        maxFractions.setMin(maxFractions, maxF);
        minDistA.setMax(minDistA, dist);
        minDistA.setPermutation<hkVectorPermutation::YZWX>(minDistA);
    }
    {
        hkVector4f minF, maxF, dist;
        vA.setPermutation<hkVectorPermutation::YZWX>(vA);
        eA.setPermutation<hkVectorPermutation::YZWX>(eA);
        computeMinMax(vA, vertsB, eA, edgesB, normalsB, minF, maxF, dist);
        minFractions.setMax(minFractions, minF);
        maxFractions.setMin(maxFractions, maxF);
        minDistA.setMax(minDistA, dist);
        minDistA.setPermutation<hkVectorPermutation::YZWX>(minDistA);
    }
    {
        hkVector4f minF, maxF, dist;
        vA.setPermutation<hkVectorPermutation::YZWX>(vA);
        eA.setPermutation<hkVectorPermutation::YZWX>(eA);
        computeMinMax(vA, vertsB, eA, edgesB, normalsB, minF, maxF, dist);
        minFractions.setMax(minFractions, minF);
        maxFractions.setMin(maxFractions, maxF);
        minDistA.setMax(minDistA, dist);
        minDistA.setPermutation<hkVectorPermutation::YZWX>(minDistA);
    }
}

__forceinline void hknpFullManifoldUtil::faceFaceIntersect_2D_4(hknpManifoldUtilVertices* __restrict verts)
{
    const hk4xVector2f& vertsB = verts->m_verticesB[0];
    hk4xVector2f vertsA; verts->get4VerticesAbb(0, vertsA);
    hk4xVector2f edgesA; edgesA.setPermutation<hkVectorPermutation::YZWX>(vertsA); edgesA.setSub(edgesA, vertsA);
    hk4xVector2f edgesB; edgesB.setPermutation<hkVectorPermutation::YZWX>(vertsB); edgesB.setSub(edgesB, vertsB);

    hkVector4f minFractions, maxFractions, minDistA;
    computeMinMax4(vertsA, vertsB, edgesA, edgesB, minFractions, maxFractions, minDistA);

    minFractions.setMin(minFractions, hknpFullManifoldUtil_onePlusEpsilon);
    maxFractions.setMax(maxFractions, hknpFullManifoldUtil_minusEpsilon);

    // The two clipped ends of each edge of B.
    hk4xVector2f minCp; minCp.setAddMul(vertsB, edgesB, minFractions);
    hk4xVector2f maxCp; maxCp.setAddMul(vertsB, edgesB, maxFractions);
    verts->set4VerticesAbb(4, minCp);
    verts->set4VerticesAbb(8, maxCp);

    hkVector4f distB = verts->m_distancesB[0];
    hkVector4f distNextB; distNextB.setPermutation<hkVectorPermutation::YZWX>(distB);
    hkVector4f distDeltaB; distDeltaB.setSub(distNextB, distB);
    hkVector4f minDst; minDst.setAddMul(distB, distDeltaB, minFractions);
    hkVector4f maxDst; maxDst.setAddMul(distB, distDeltaB, maxFractions);
    minDst.store<4>(&verts->m_distancesABB[4]);
    maxDst.store<4>(&verts->m_distancesABB[8]);

    hkVector4fComparison validLoMask = minFractions.greaterEqualZero();
    hkVector4fComparison validSpan = minFractions.lessEqual(maxFractions);
    hkVector4fComparison validHiMask = maxFractions.less(hkVector4f::getConstant<HK_QUADREAL_1>());
    validLoMask.setAnd(validLoMask, validSpan);
    validHiMask.setAnd(validHiMask, validSpan);
    verts->m_isValid[0] = minDistA.less(hknpFullManifoldUtil_QuadRealEdgeDistance);
    verts->m_isValid[1] = validLoMask;
    verts->m_isValid[2] = validHiMask;
}

__forceinline void hknpFullManifoldUtil::faceFaceIntersect_2D(hknpManifoldUtilVertices* __restrict verts, int numVerticesA, int numVerticesB)
{
    hk4xVector2f* __restrict verticesB = verts->m_verticesB;
    const int numVerticesA_div4 = numVerticesA >> 2;
    const int numVerticesB_div4 = numVerticesB >> 2;

    // Repeat the first vertices behind the last ones, so that the last edge closes the polygon.
    {
        hk4xVector2f h; verts->get4VerticesAbb(0, h);
        verts->set4VerticesAbb(numVerticesA, h);
    }
    verticesB[numVerticesB_div4] = verticesB[0];
    verts->m_distancesB[numVerticesB_div4] = verts->m_distancesB[0];

    hkVector4f max; max.setConstant<HK_QUADREAL_MAX>();
    hkVector4f min; min.setNeg<4>(max);

    hkQuadReal minDistsA_M[4];
    minDistsA_M[0] = min.m_quad;
    minDistsA_M[1] = min.m_quad;
    minDistsA_M[2] = min.m_quad;
    minDistsA_M[3] = min.m_quad;

    int j_div4 = numVerticesB_div4 - 1;
    do
    {
        hk4xVector2f vertsB = verticesB[j_div4];
        hk4xVector2f vertsB_next = verticesB[j_div4 + 1];
        hk4xVector2f vertsB_nextX; vertsB_nextX.setSelect<hkVector4ComparisonMask::MASK_X>(vertsB_next, vertsB);
        vertsB_nextX.setPermutation<hkVectorPermutation::YZWX>(vertsB_nextX);
        hk4xVector2f edgesB; edgesB.setSub(vertsB_nextX, vertsB);

        hkVector4f maxFractions = max;
        hkVector4f minFractions = min;
        int i_div4 = 0;
        do
        {
            hk4xVector2f vertsA; verts->get4VerticesAbb(i_div4 << 2, vertsA);
            hk4xVector2f vertsA_nextX; verts->get4VerticesAbb((i_div4 + 1) << 2, vertsA_nextX);
            vertsA_nextX.setSelect<hkVector4ComparisonMask::MASK_X>(vertsA_nextX, vertsA);
            vertsA_nextX.setPermutation<hkVectorPermutation::YZWX>(vertsA_nextX);
            hk4xVector2f edgesA; edgesA.setSub(vertsA_nextX, vertsA);

            hkVector4f mins, maxs, distA;
            computeMinMax4(vertsA, verticesB[j_div4], edgesA, edgesB, mins, maxs, distA);

            hkVector4f minDistA = reinterpret_cast<const hkVector4f&>(minDistsA_M[i_div4]);
            minFractions.setMax(minFractions, mins);
            maxFractions.setMin(maxFractions, maxs);
            minDistA.setMax(minDistA, distA);
            minDistsA_M[i_div4] = minDistA.m_quad;
        }
        while (++i_div4 < numVerticesA_div4);

        minFractions.setMin(minFractions, hknpFullManifoldUtil_onePlusEpsilon);
        maxFractions.setMax(maxFractions, hknpFullManifoldUtil_minusEpsilon);

        hkVector4f distB = verts->m_distancesB[j_div4];
        hkVector4f distNextB; distNextB.setSelect<hkVector4ComparisonMask::MASK_X>(verts->m_distancesB[j_div4 + 1], distB);
        hkVector4f distNextB_1; distNextB_1.setPermutation<hkVectorPermutation::YZWX>(distNextB);
        hkVector4f distDeltaB; distDeltaB.setSub(distNextB_1, distB);
        hkVector4f minDst; minDst.setAddMul(distB, distDeltaB, minFractions);
        hkVector4f maxDst; maxDst.setAddMul(distB, distDeltaB, maxFractions);
        minDst.store<4>(&verts->m_distancesABB[(numVerticesA_div4 + j_div4) << 2]);
        maxDst.store<4>(&verts->m_distancesABB[(numVerticesA_div4 + numVerticesB_div4 + j_div4) << 2]);

        hkVector4fComparison validLoMask = minFractions.greaterEqualZero();
        hkVector4fComparison validSpan = minFractions.lessEqual(maxFractions);
        hkVector4fComparison validHiMask = maxFractions.less(hkVector4f::getConstant<HK_QUADREAL_1>());
        validLoMask.setAnd(validLoMask, validSpan);
        validHiMask.setAnd(validHiMask, validSpan);

        // The two clipped ends of each edge of B.
        hk4xVector2f minCp; minCp.setAddMul(vertsB, edgesB, minFractions);
        hk4xVector2f maxCp; maxCp.setAddMul(vertsB, edgesB, maxFractions);
        verts->m_isValid[numVerticesA_div4 + j_div4] = validLoMask;
        verts->m_isValid[numVerticesA_div4 + numVerticesB_div4 + j_div4] = validHiMask;
        verts->set4VerticesAbb((numVerticesA_div4 + j_div4) << 2, minCp);
        verts->set4VerticesAbb((numVerticesA_div4 + numVerticesB_div4 + j_div4) << 2, maxCp);
    }
    while (--j_div4 >= 0);

    int i_div4 = 0;
    do
    {
        hkVector4f minDistA; minDistA.m_quad = minDistsA_M[i_div4];
        verts->m_isValid[i_div4] = minDistA.less(hknpFullManifoldUtil_QuadRealEdgeDistance);
    }
    while (++i_div4 < numVerticesA_div4);
}

// src: PC_PDB_2019 0x141911190
void hknpCollision2DFastProcessUtil_faceFaceIntersect(hknpManifoldUtilVertices* __restrict manifoldVerticesInMemory, int numVerticesA4, int numVerticesB4, __int64 unusedArg4)
{
    if (numVerticesA4 + numVerticesB4 == 8)
    {
        hknpFullManifoldUtil::faceFaceIntersect_2D_4(manifoldVerticesInMemory);
    }
    else
    {
        hknpFullManifoldUtil::faceFaceIntersect_2D(manifoldVerticesInMemory, numVerticesA4, numVerticesB4);
    }
}
}   // namespace ns_hknpCollision2DFastProcessUtil_faceFaceIntersect
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141913110  Havok/physics/internal/collide/fullmanifoldutil/hknpFullManifoldUtil.inl:205
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#define HK_DISABLE_MATH_CONSTRUCTORS

// @f4-second-body 0x1419134d0
inline void computeMinMax(const hk4xVector2f& vertsA, const hk4xVector2f& vertsB, const hk4xVector2f& edgeA, const hk4xVector2f& edgeB,
	const hk4xVector2f& edgeBNormalized, hkVector4f& mins, hkVector4f& maxs, hkVector4f& distA)
{
	hk4xVector2f delta; delta.setSub(vertsB, vertsA);
	hkVector4f num; hk4xVector2f::dotPerpendicular(delta, edgeA, num);
	hk4xVector2f::dotPerpendicular(delta, edgeBNormalized, distA);
	hkVector4f den; hk4xVector2f::dotPerpendicular(edgeA, edgeB, den);
	hkVector4fComparison denIsZero = den.equalZero();
	hkVector4f invDen; invDen.setReciprocal<HK_ACC_23_BIT, HK_DIV_IGNORE>(den);
	invDen.setSelect(denIsZero, hkVector4f::getConstant<HK_QUADREAL_HIGH>(), invDen);
	hkVector4f fraction; fraction.setMul(invDen, num);
	hkVector4fComparison negative = den.lessZero();
	mins = fraction;
	mins.zeroIfTrue(negative);
	maxs.setSelect(negative, fraction, hkVector4f::getConstant<HK_QUADREAL_1>());
}

// src: PC_PDB_2019 0x141913110
void computeMinMax4(const hk4xVector2f& verticesA, const hk4xVector2f& vertsB, const hk4xVector2f& edgeDirectionsA4,
	const hk4xVector2f& edgeDirectionsB4, hkVector4f& minFractions, hkVector4f& maxFractions, hkVector4f& minDistA)
{
	hkVector4f edgeBLen2; hk4xVector2f::dot(edgeDirectionsB4, edgeDirectionsB4, edgeBLen2);
	hkVector4f invEdgeBLen; invEdgeBLen.setSqrtInverse<HK_ACC_12_BIT, HK_SQRT_SET_ZERO>(edgeBLen2);
	hk4xVector2f edgeDirectionsB4Normalized; edgeDirectionsB4Normalized.setMul(edgeDirectionsB4, invEdgeBLen);

	hk4xVector2f vertsAPerm = verticesA;
	hk4xVector2f edgesAPerm = edgeDirectionsA4;
	computeMinMax(vertsAPerm, vertsB, edgesAPerm, edgeDirectionsB4, edgeDirectionsB4Normalized, minFractions, maxFractions, minDistA);
	minDistA.setPermutation<hkVectorPermutation::YZWX>(minDistA);

	{
		vertsAPerm.setPermutation<hkVectorPermutation::YZWX>(vertsAPerm);
		edgesAPerm.setPermutation<hkVectorPermutation::YZWX>(edgesAPerm);
		hkVector4f mins, maxs, distA;
		computeMinMax(vertsAPerm, vertsB, edgesAPerm, edgeDirectionsB4, edgeDirectionsB4Normalized, mins, maxs, distA);
		minFractions.setMax(minFractions, mins);
		maxFractions.setMin(maxFractions, maxs);
		minDistA.setMax(minDistA, distA);
		minDistA.setPermutation<hkVectorPermutation::YZWX>(minDistA);
	}
	{
		vertsAPerm.setPermutation<hkVectorPermutation::YZWX>(vertsAPerm);
		edgesAPerm.setPermutation<hkVectorPermutation::YZWX>(edgesAPerm);
		hkVector4f mins, maxs, distA;
		computeMinMax(vertsAPerm, vertsB, edgesAPerm, edgeDirectionsB4, edgeDirectionsB4Normalized, mins, maxs, distA);
		minFractions.setMax(minFractions, mins);
		maxFractions.setMin(maxFractions, maxs);
		minDistA.setMax(minDistA, distA);
		minDistA.setPermutation<hkVectorPermutation::YZWX>(minDistA);
	}
	{
		vertsAPerm.setPermutation<hkVectorPermutation::YZWX>(vertsAPerm);
		edgesAPerm.setPermutation<hkVectorPermutation::YZWX>(edgesAPerm);
		hkVector4f mins, maxs, distA;
		computeMinMax(vertsAPerm, vertsB, edgesAPerm, edgeDirectionsB4, edgeDirectionsB4Normalized, mins, maxs, distA);
		minFractions.setMax(minFractions, mins);
		maxFractions.setMin(maxFractions, maxs);
		minDistA.setMax(minDistA, distA);
		minDistA.setPermutation<hkVectorPermutation::YZWX>(minDistA);
	}
}
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141913a90  Havok/common/base/math/vector/hkvector4util.inl:1402
namespace ns_hkVector4UtilImpl_float_dot4xyz1_1vs4 {

template<typename FT>
class hkVector4UtilImpl
{
public:
    static void dot3_1vs4(const hkVector4f& vectorIn, const hkVector4f& a0, const hkVector4f& a1,
                          const hkVector4f& a2, const hkVector4f& a3, hkVector4f& dotsOut)
    {
        const __m128 m0 = _mm_mul_ps(a0.m_quad, vectorIn.m_quad);
        const __m128 m1 = _mm_mul_ps(a1.m_quad, vectorIn.m_quad);
        const __m128 m2 = _mm_mul_ps(a2.m_quad, vectorIn.m_quad);
        const __m128 m3 = _mm_mul_ps(a3.m_quad, vectorIn.m_quad);
        const __m128 tmp0 = _mm_shuffle_ps(m0, m1, _MM_SHUFFLE(1, 0, 1, 0));
        const __m128 tmp1 = _mm_shuffle_ps(m0, m1, _MM_SHUFFLE(3, 2, 3, 2));
        const __m128 tmp2 = _mm_shuffle_ps(m2, m3, _MM_SHUFFLE(1, 0, 1, 0));
        const __m128 tmp3 = _mm_shuffle_ps(m2, m3, _MM_SHUFFLE(3, 2, 3, 2));
        const __m128 x = _mm_shuffle_ps(tmp0, tmp2, _MM_SHUFFLE(2, 0, 2, 0));
        const __m128 y = _mm_shuffle_ps(tmp0, tmp2, _MM_SHUFFLE(3, 1, 3, 1));
        const __m128 z = _mm_shuffle_ps(tmp1, tmp3, _MM_SHUFFLE(2, 0, 2, 0));
        dotsOut.m_quad = _mm_add_ps(_mm_add_ps(x, y), z);
    }

    // The dot products of vectorIn.xyz with a0..a3, plus vectorIn.w.
    // src: PC_PDB_2019 0x141913a90
    static void dot4xyz1_1vs4(const hkVector4f& vectorIn, const hkVector4f& a0, const hkVector4f& a1,
                              const hkVector4f& a2, const hkVector4f& a3, hkVector4f& dotsOut)
    {
        hkVector4f dots3;
        dot3_1vs4(vectorIn, a0, a1, a2, a3, dots3);
        const __m128 w = _mm_shuffle_ps(vectorIn.m_quad, vectorIn.m_quad, _MM_SHUFFLE(3, 3, 3, 3));
        dotsOut.m_quad = _mm_add_ps(dots3.m_quad, w);
    }
};

template void hkVector4UtilImpl<float>::dot4xyz1_1vs4(const hkVector4f& vectorIn, const hkVector4f& a0, const hkVector4f& a1,
                                                      const hkVector4f& a2, const hkVector4f& a3, hkVector4f& dotsOut);
}   // namespace ns_hkVector4UtilImpl_float_dot4xyz1_1vs4

// @f4 0x141913b40  Havok/physics/internal/collide/fullmanifoldutil/hknpFullManifoldUtil.inl:714
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpFullManifoldUtil_faceFaceIntersect_2D {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION

struct hknpManifoldUtilVertices
{
    hkVector4f m_normalWs;
    hkVector4f m_uAxisWs;
    hkVector4f m_vAxisWs;
    hkVector4f m_pos0Ws;
    hkSimdFloat32 m_minDistance;
    hkVector4f m_distancesB[5];
    hkVector4fComparison m_isValid[12];
    float m_distancesABB[48];
    hk4xVector2f m_verticesB[5];
    float m_verticesABB_u[48];
    float m_verticesABB_v[48];
    int m_debugNumContactPoints;

    __forceinline void get4VerticesAbb(int i, hk4xVector2f& vertsOut) const
    {
        vertsOut.m_x.load<4>(&m_verticesABB_u[i]);
        vertsOut.m_y.load<4>(&m_verticesABB_v[i]);
    }

    __forceinline void set4VerticesAbb(int i, const hk4xVector2f& verts)
    {
        verts.m_x.store<4>(&m_verticesABB_u[i]);
        verts.m_y.store<4>(&m_verticesABB_v[i]);
    }
};

extern const hkVector4f hknpFullManifoldUtil_onePlusEpsilon;   // hknpFullManifoldUtil_onePlusEpsilon
extern const hkVector4f hknpFullManifoldUtil_minusEpsilon;   // hknpFullManifoldUtil_minusEpsilon
extern const hkVector4f hknpFullManifoldUtil_QuadRealEdgeDistance;   // largest distance from an edge that still counts as inside

struct hknpFullManifoldUtil
{
    static void faceFaceIntersect_2D(hknpManifoldUtilVertices* __restrict verts, int numVerticesA, int numVerticesB);

private:
    static void computeMinMax(const hk4xVector2f& vertsA, const hk4xVector2f& vertsB, const hk4xVector2f& edgesA, const hk4xVector2f& edgesB,
        const hk4xVector2f& normalsB, hkVector4f& minFractions, hkVector4f& maxFractions, hkVector4f& minDistA);
    static void computeMinMax4(const hk4xVector2f& vertsA, const hk4xVector2f& vertsB, const hk4xVector2f& edgesA, const hk4xVector2f& edgesB,
        hkVector4f& minFractions, hkVector4f& maxFractions, hkVector4f& minDistA);
};

// Clips four edges of B against four edges of A, one to one.
__forceinline void hknpFullManifoldUtil::computeMinMax(const hk4xVector2f& vertsA, const hk4xVector2f& vertsB, const hk4xVector2f& edgesA,
    const hk4xVector2f& edgesB, const hk4xVector2f& normalsB, hkVector4f& minFractions, hkVector4f& maxFractions, hkVector4f& minDistA)
{
    hk4xVector2f d; d.setSub(vertsB, vertsA);
    hkVector4f num; hk4xVector2f::dotPerpendicular(d, edgesA, num);
    hk4xVector2f::dotPerpendicular(d, normalsB, minDistA);
    hkVector4f den; hk4xVector2f::dotPerpendicular(edgesA, edgesB, den);

    hkVector4fComparison isZero = den.equalZero();
    hkVector4f invDen; invDen.setReciprocal<HK_ACC_23_BIT, HK_DIV_IGNORE>(den);
    invDen.setSelect(isZero, hkVector4f::getConstant<HK_QUADREAL_HIGH>(), invDen);
    hkVector4f f; f.setMul(num, invDen);

    hkVector4fComparison neg = den.lessZero();
    minFractions = f;
    minFractions.zeroIfTrue(neg);
    maxFractions.setSelect(neg, f, hkVector4f::getConstant<HK_QUADREAL_1>());
}

// Clips four edges of B against four edges of A, every edge against every other one.
__forceinline void hknpFullManifoldUtil::computeMinMax4(const hk4xVector2f& vertsA, const hk4xVector2f& vertsB, const hk4xVector2f& edgesA,
    const hk4xVector2f& edgesB, hkVector4f& minFractions, hkVector4f& maxFractions, hkVector4f& minDistA)
{
    hk4xVector2f normalsB; normalsB.setNormalize<HK_ACC_12_BIT, HK_SQRT_SET_ZERO>(edgesB);
    hk4xVector2f vA = vertsA;
    hk4xVector2f eA = edgesA;
    computeMinMax(vA, vertsB, eA, edgesB, normalsB, minFractions, maxFractions, minDistA);
    minDistA.setPermutation<hkVectorPermutation::YZWX>(minDistA);
    {
        hkVector4f minF, maxF, dist;
        vA.setPermutation<hkVectorPermutation::YZWX>(vA);
        eA.setPermutation<hkVectorPermutation::YZWX>(eA);
        computeMinMax(vA, vertsB, eA, edgesB, normalsB, minF, maxF, dist);
        minFractions.setMax(minFractions, minF);
        maxFractions.setMin(maxFractions, maxF);
        minDistA.setMax(minDistA, dist);
        minDistA.setPermutation<hkVectorPermutation::YZWX>(minDistA);
    }
    {
        hkVector4f minF, maxF, dist;
        vA.setPermutation<hkVectorPermutation::YZWX>(vA);
        eA.setPermutation<hkVectorPermutation::YZWX>(eA);
        computeMinMax(vA, vertsB, eA, edgesB, normalsB, minF, maxF, dist);
        minFractions.setMax(minFractions, minF);
        maxFractions.setMin(maxFractions, maxF);
        minDistA.setMax(minDistA, dist);
        minDistA.setPermutation<hkVectorPermutation::YZWX>(minDistA);
    }
    {
        hkVector4f minF, maxF, dist;
        vA.setPermutation<hkVectorPermutation::YZWX>(vA);
        eA.setPermutation<hkVectorPermutation::YZWX>(eA);
        computeMinMax(vA, vertsB, eA, edgesB, normalsB, minF, maxF, dist);
        minFractions.setMax(minFractions, minF);
        maxFractions.setMin(maxFractions, maxF);
        minDistA.setMax(minDistA, dist);
        minDistA.setPermutation<hkVectorPermutation::YZWX>(minDistA);
    }
}

// src: PC_PDB_2019 0x141913b40
void hknpFullManifoldUtil::faceFaceIntersect_2D(hknpManifoldUtilVertices* __restrict verts, int numVerticesA, int numVerticesB)
{
    hk4xVector2f* __restrict verticesB = verts->m_verticesB;
    const int numVerticesA_div4 = numVerticesA >> 2;
    const int numVerticesB_div4 = numVerticesB >> 2;

    // Repeat the first vertices behind the last ones, so that the last edge closes the polygon.
    {
        hk4xVector2f h; verts->get4VerticesAbb(0, h);
        verts->set4VerticesAbb(numVerticesA, h);
    }
    verticesB[numVerticesB_div4] = verticesB[0];
    verts->m_distancesB[numVerticesB_div4] = verts->m_distancesB[0];

    hkVector4f max; max.setConstant<HK_QUADREAL_MAX>();
    hkVector4f min; min.setNeg<4>(max);

    hkQuadReal minDistsA_M[4];
    minDistsA_M[0] = min.m_quad;
    minDistsA_M[1] = min.m_quad;
    minDistsA_M[2] = min.m_quad;
    minDistsA_M[3] = min.m_quad;

    int j_div4 = numVerticesB_div4 - 1;
    do
    {
        hk4xVector2f vertsB = verticesB[j_div4];
        hk4xVector2f vertsB_next = verticesB[j_div4 + 1];
        hk4xVector2f vertsB_nextX; vertsB_nextX.setSelect<hkVector4ComparisonMask::MASK_X>(vertsB_next, vertsB);
        vertsB_nextX.setPermutation<hkVectorPermutation::YZWX>(vertsB_nextX);
        hk4xVector2f edgesB; edgesB.setSub(vertsB_nextX, vertsB);

        hkVector4f maxFractions = max;
        hkVector4f minFractions = min;
        int i_div4 = 0;
        do
        {
            hk4xVector2f vertsA; verts->get4VerticesAbb(i_div4 << 2, vertsA);
            hk4xVector2f vertsA_nextX; verts->get4VerticesAbb((i_div4 + 1) << 2, vertsA_nextX);
            vertsA_nextX.setSelect<hkVector4ComparisonMask::MASK_X>(vertsA_nextX, vertsA);
            vertsA_nextX.setPermutation<hkVectorPermutation::YZWX>(vertsA_nextX);
            hk4xVector2f edgesA; edgesA.setSub(vertsA_nextX, vertsA);

            hkVector4f mins, maxs, distA;
            computeMinMax4(vertsA, verticesB[j_div4], edgesA, edgesB, mins, maxs, distA);

            hkVector4f minDistA = reinterpret_cast<const hkVector4f&>(minDistsA_M[i_div4]);
            minFractions.setMax(minFractions, mins);
            maxFractions.setMin(maxFractions, maxs);
            minDistA.setMax(minDistA, distA);
            minDistsA_M[i_div4] = minDistA.m_quad;
        }
        while (++i_div4 < numVerticesA_div4);

        minFractions.setMin(minFractions, hknpFullManifoldUtil_onePlusEpsilon);
        maxFractions.setMax(maxFractions, hknpFullManifoldUtil_minusEpsilon);

        hkVector4f distB = verts->m_distancesB[j_div4];
        hkVector4f distNextB; distNextB.setSelect<hkVector4ComparisonMask::MASK_X>(verts->m_distancesB[j_div4 + 1], distB);
        hkVector4f distNextB_1; distNextB_1.setPermutation<hkVectorPermutation::YZWX>(distNextB);
        hkVector4f distDeltaB; distDeltaB.setSub(distNextB_1, distB);
        hkVector4f minDst; minDst.setAddMul(distB, distDeltaB, minFractions);
        hkVector4f maxDst; maxDst.setAddMul(distB, distDeltaB, maxFractions);
        minDst.store<4>(&verts->m_distancesABB[(numVerticesA_div4 + j_div4) << 2]);
        maxDst.store<4>(&verts->m_distancesABB[(numVerticesA_div4 + numVerticesB_div4 + j_div4) << 2]);

        hkVector4fComparison validLoMask = minFractions.greaterEqualZero();
        hkVector4fComparison validSpan = minFractions.lessEqual(maxFractions);
        hkVector4fComparison validHiMask = maxFractions.less(hkVector4f::getConstant<HK_QUADREAL_1>());
        validLoMask.setAnd(validLoMask, validSpan);
        validHiMask.setAnd(validHiMask, validSpan);

        // The two clipped ends of each edge of B.
        hk4xVector2f minCp; minCp.setAddMul(vertsB, edgesB, minFractions);
        hk4xVector2f maxCp; maxCp.setAddMul(vertsB, edgesB, maxFractions);
        verts->m_isValid[numVerticesA_div4 + j_div4] = validLoMask;
        verts->m_isValid[numVerticesA_div4 + numVerticesB_div4 + j_div4] = validHiMask;
        verts->set4VerticesAbb((numVerticesA_div4 + j_div4) << 2, minCp);
        verts->set4VerticesAbb((numVerticesA_div4 + numVerticesB_div4 + j_div4) << 2, maxCp);
    }
    while (--j_div4 >= 0);

    int i_div4 = 0;
    do
    {
        hkVector4f minDistA; minDistA.m_quad = minDistsA_M[i_div4];
        verts->m_isValid[i_div4] = minDistA.less(hknpFullManifoldUtil_QuadRealEdgeDistance);
    }
    while (++i_div4 < numVerticesA_div4);
}
}   // namespace ns_hknpFullManifoldUtil_faceFaceIntersect_2D
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141914210  Havok/physics/internal/collide/fullmanifoldutil/hknpFullManifoldUtil.inl:650
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpFullManifoldUtil_faceFaceIntersect_2D_4 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION

struct hknpManifoldUtilVertices
{
    hkVector4f m_normalWs;
    hkVector4f m_uAxisWs;
    hkVector4f m_vAxisWs;
    hkVector4f m_pos0Ws;
    hkSimdFloat32 m_minDistance;
    hkVector4f m_distancesB[5];
    hkVector4fComparison m_isValid[12];
    float m_distancesABB[48];
    hk4xVector2f m_verticesB[5];
    float m_verticesABB_u[48];
    float m_verticesABB_v[48];
    int m_debugNumContactPoints;

    __forceinline void get4VerticesAbb(int i, hk4xVector2f& vertsOut) const
    {
        vertsOut.m_x.load<4>(&m_verticesABB_u[i]);
        vertsOut.m_y.load<4>(&m_verticesABB_v[i]);
    }

    __forceinline void set4VerticesAbb(int i, const hk4xVector2f& verts)
    {
        verts.m_x.store<4>(&m_verticesABB_u[i]);
        verts.m_y.store<4>(&m_verticesABB_v[i]);
    }
};

extern const hkVector4f hknpFullManifoldUtil_onePlusEpsilon;   // hknpFullManifoldUtil_onePlusEpsilon
extern const hkVector4f hknpFullManifoldUtil_minusEpsilon;   // hknpFullManifoldUtil_minusEpsilon
extern const hkVector4f hknpFullManifoldUtil_QuadRealEdgeDistance;   // largest distance from an edge that still counts as inside

struct hknpFullManifoldUtil
{
    static void faceFaceIntersect_2D_4(hknpManifoldUtilVertices* verts);

private:
    static void computeMinMax(const hk4xVector2f& vertsA, const hk4xVector2f& vertsB, const hk4xVector2f& edgesA, const hk4xVector2f& edgesB,
        const hk4xVector2f& normalsB, hkVector4f& minFractions, hkVector4f& maxFractions, hkVector4f& minDistA);
    static void computeMinMax4(const hk4xVector2f& vertsA, const hk4xVector2f& vertsB, const hk4xVector2f& edgesA, const hk4xVector2f& edgesB,
        hkVector4f& minFractions, hkVector4f& maxFractions, hkVector4f& minDistA);
};

// Clips four edges of B against four edges of A, one to one.
__forceinline void hknpFullManifoldUtil::computeMinMax(const hk4xVector2f& vertsA, const hk4xVector2f& vertsB, const hk4xVector2f& edgesA,
    const hk4xVector2f& edgesB, const hk4xVector2f& normalsB, hkVector4f& minFractions, hkVector4f& maxFractions, hkVector4f& minDistA)
{
    hk4xVector2f d; d.setSub(vertsB, vertsA);
    hkVector4f num; hk4xVector2f::dotPerpendicular(d, edgesA, num);
    hk4xVector2f::dotPerpendicular(d, normalsB, minDistA);
    hkVector4f den; hk4xVector2f::dotPerpendicular(edgesA, edgesB, den);

    hkVector4fComparison isZero = den.equalZero();
    hkVector4f invDen; invDen.setReciprocal<HK_ACC_23_BIT, HK_DIV_IGNORE>(den);
    invDen.setSelect(isZero, hkVector4f::getConstant<HK_QUADREAL_HIGH>(), invDen);
    hkVector4f f; f.setMul(num, invDen);

    hkVector4fComparison neg = den.lessZero();
    minFractions = f;
    minFractions.zeroIfTrue(neg);
    maxFractions.setSelect(neg, f, hkVector4f::getConstant<HK_QUADREAL_1>());
}

// Clips four edges of B against four edges of A, every edge against every other one.
__forceinline void hknpFullManifoldUtil::computeMinMax4(const hk4xVector2f& vertsA, const hk4xVector2f& vertsB, const hk4xVector2f& edgesA,
    const hk4xVector2f& edgesB, hkVector4f& minFractions, hkVector4f& maxFractions, hkVector4f& minDistA)
{
    hk4xVector2f normalsB; normalsB.setNormalize<HK_ACC_12_BIT, HK_SQRT_SET_ZERO>(edgesB);
    hk4xVector2f vA = vertsA;
    hk4xVector2f eA = edgesA;
    computeMinMax(vA, vertsB, eA, edgesB, normalsB, minFractions, maxFractions, minDistA);
    minDistA.setPermutation<hkVectorPermutation::YZWX>(minDistA);
    {
        hkVector4f minF, maxF, dist;
        vA.setPermutation<hkVectorPermutation::YZWX>(vA);
        eA.setPermutation<hkVectorPermutation::YZWX>(eA);
        computeMinMax(vA, vertsB, eA, edgesB, normalsB, minF, maxF, dist);
        minFractions.setMax(minFractions, minF);
        maxFractions.setMin(maxFractions, maxF);
        minDistA.setMax(minDistA, dist);
        minDistA.setPermutation<hkVectorPermutation::YZWX>(minDistA);
    }
    {
        hkVector4f minF, maxF, dist;
        vA.setPermutation<hkVectorPermutation::YZWX>(vA);
        eA.setPermutation<hkVectorPermutation::YZWX>(eA);
        computeMinMax(vA, vertsB, eA, edgesB, normalsB, minF, maxF, dist);
        minFractions.setMax(minFractions, minF);
        maxFractions.setMin(maxFractions, maxF);
        minDistA.setMax(minDistA, dist);
        minDistA.setPermutation<hkVectorPermutation::YZWX>(minDistA);
    }
    {
        hkVector4f minF, maxF, dist;
        vA.setPermutation<hkVectorPermutation::YZWX>(vA);
        eA.setPermutation<hkVectorPermutation::YZWX>(eA);
        computeMinMax(vA, vertsB, eA, edgesB, normalsB, minF, maxF, dist);
        minFractions.setMax(minFractions, minF);
        maxFractions.setMin(maxFractions, maxF);
        minDistA.setMax(minDistA, dist);
        minDistA.setPermutation<hkVectorPermutation::YZWX>(minDistA);
    }
}

// src: PC_PDB_2019 0x141914210
void hknpFullManifoldUtil::faceFaceIntersect_2D_4(hknpManifoldUtilVertices* __restrict verts)
{
    const hk4xVector2f& vertsB = verts->m_verticesB[0];
    hk4xVector2f vertsA; verts->get4VerticesAbb(0, vertsA);
    hk4xVector2f edgesA; edgesA.setPermutation<hkVectorPermutation::YZWX>(vertsA); edgesA.setSub(edgesA, vertsA);
    hk4xVector2f edgesB; edgesB.setPermutation<hkVectorPermutation::YZWX>(vertsB); edgesB.setSub(edgesB, vertsB);

    hkVector4f minFractions, maxFractions, minDistA;
    computeMinMax4(vertsA, vertsB, edgesA, edgesB, minFractions, maxFractions, minDistA);

    minFractions.setMin(minFractions, hknpFullManifoldUtil_onePlusEpsilon);
    maxFractions.setMax(maxFractions, hknpFullManifoldUtil_minusEpsilon);

    // The two clipped ends of each edge of B.
    hk4xVector2f minCp; minCp.setAddMul(vertsB, edgesB, minFractions);
    hk4xVector2f maxCp; maxCp.setAddMul(vertsB, edgesB, maxFractions);
    verts->set4VerticesAbb(4, minCp);
    verts->set4VerticesAbb(8, maxCp);

    hkVector4f distB = verts->m_distancesB[0];
    hkVector4f distNextB; distNextB.setPermutation<hkVectorPermutation::YZWX>(distB);
    hkVector4f distDeltaB; distDeltaB.setSub(distNextB, distB);
    hkVector4f minDst; minDst.setAddMul(distB, distDeltaB, minFractions);
    hkVector4f maxDst; maxDst.setAddMul(distB, distDeltaB, maxFractions);
    minDst.store<4>(&verts->m_distancesABB[4]);
    maxDst.store<4>(&verts->m_distancesABB[8]);

    hkVector4fComparison validLoMask = minFractions.greaterEqualZero();
    hkVector4fComparison validSpan = minFractions.lessEqual(maxFractions);
    hkVector4fComparison validHiMask = maxFractions.less(hkVector4f::getConstant<HK_QUADREAL_1>());
    validLoMask.setAnd(validLoMask, validSpan);
    validHiMask.setAnd(validHiMask, validSpan);
    verts->m_isValid[1] = validLoMask;
    verts->m_isValid[2] = validHiMask;
    verts->m_isValid[0] = minDistA.less(hknpFullManifoldUtil_QuadRealEdgeDistance);
}
}   // namespace ns_hknpFullManifoldUtil_faceFaceIntersect_2D_4
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141914f40  Havok/physics/internal/collide/agent/processcollision2dfast/hknpCollision2DFastProcessUtil.cpp:33
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#define HK_DISABLE_MATH_CONSTRUCTORS




// src: PC_PDB_2019 0x141914f40
int findBestQuad(unsigned char* __restrict selectedVertices, int numSelectedVertices,
    int* __restrict selectedMaskInOut, int closestPoint, const hkSimdFloat32& collisionAccuracy,
    const hkcdVertex* __restrict vertices, int numVertices, const hkSimdFloat32* __restrict distances,
    hknpConvexConvexManifoldCollisionCache* __restrict manifoldCache, const hkVector4f& planeA,
    const hkTransformf& transformA)
{
    const int startPointIndex = selectedVertices[closestPoint];
    const int prevStartPointIndex = manifoldCache->m_startPointIndex;
    int prevSelectedMask;
    memcpy(&prevSelectedMask, manifoldCache->m_bestQuad, sizeof(prevSelectedMask));
    if (prevStartPointIndex != 0xff && (*selectedMaskInOut & prevSelectedMask) == prevSelectedMask)
    {
        hkSimdFloat32 distance;
        distance.setAdd(distances[startPointIndex], collisionAccuracy);
        if (distances[prevStartPointIndex].isLess(distance))
        {
            *selectedMaskInOut = prevSelectedMask;
            int indexMask = 1;
            int index = 0;
            for (int i = 0; i < 4; ++index, indexMask <<= 1)
            {
                if (prevSelectedMask & indexMask)
                {
                    selectedVertices[i++] = static_cast<unsigned char>(index);
                }
            }
            return prevStartPointIndex;
        }
    }

    hkMath::swap(selectedVertices[0], selectedVertices[closestPoint]);
    const hkVector4f p0 = vertices[startPointIndex];
    int furthestPoint = -1;
    hkSimdFloat32 maxDist = hkSimdFloat32::getConstant<HK_QUADREAL_MINUS_MAX>();
    for (int i = 1; i < numSelectedVertices; ++i)
    {
        hkVector4f diff;
        diff.setSub(vertices[selectedVertices[i]], p0);
        const hkSimdFloat32 distance = diff.lengthSquared<3>();
        if (distance.isGreater(maxDist))
        {
            maxDist = distance;
            furthestPoint = i;
        }
    }

    // Q14: Initialize the extrema before swapping in the farthest vertex.
    int minIndex = -1;
    int maxIndex = -1;
    hkMath::swap(selectedVertices[1], selectedVertices[furthestPoint]);
    const hkSimdFloat32 minDistance = distances[startPointIndex];
    // Q14: Read the tangent vertex index into a separate byte temporary.
    unsigned char tangentPoint;
    memcpy(&tangentPoint, selectedVertices + 1, sizeof(tangentPoint));
    hkVector4f diff;
    diff.setSub(vertices[tangentPoint], p0);
    hkVector4f tangent;
    tangent.setCross(diff, planeA);

    hkSimdFloat32 minValue = hkSimdFloat32::getConstant<HK_QUADREAL_MAX>();
    hkSimdFloat32 maxValue = hkSimdFloat32::getConstant<HK_QUADREAL_MINUS_MAX>();
    for (int i = 2; i < numSelectedVertices; ++i)
    {
        const int index = selectedVertices[i];
        hkVector4f p0pi;
        p0pi.setSub(vertices[index], p0);
        const hkSimdFloat32 tangentDot = p0pi.dot<3>(tangent);
        const hkSimdFloat32 value = tangentDot / (distances[index] - minDistance + collisionAccuracy);
        if (value.isLess(minValue))
        {
            minValue = value;
            minIndex = index;
        }
        if (value.isGreater(maxValue))
        {
            maxValue = value;
            maxIndex = index;
        }
    }

    selectedVertices[2] = static_cast<unsigned char>(minIndex);
    selectedVertices[3] = static_cast<unsigned char>(maxIndex);
    *selectedMaskInOut = (1 << selectedVertices[0]) | (1 << selectedVertices[3]) |
        (1 << selectedVertices[2]) | (1 << selectedVertices[1]);
    return startPointIndex;
}
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1419152c0  Havok/physics/physics/collide/shape/convex/hknpConvexShapeUtil.inl:167
extern __declspec(align(16)) const hkUint32 g_intVectorConstants_5_0[4];

class hknpConvexShapeUtil {
public:
    static void getSupportingFace(const hkVector4f* __restrict planeA, int facesA, const hkVector4f& surfacePointA, int& faceAOut);
};

// src: PC_PDB_2019 0x1419152c0
void hknpConvexShapeUtil::getSupportingFace(const hkVector4f* __restrict planeA, int facesA, const hkVector4f& surfacePointA, int& faceAOut)
{

    int numFacesAminus4 = facesA - 4;
    hkVector4f pA;
    pA.setXYZ_W(surfacePointA, hkVector4f::getConstant<HK_QUADREAL_1>());

    hkVector4f bestDotA;
    hkVector4fUtil::dot4_4vs4(
        planeA[numFacesAminus4], pA,
        planeA[numFacesAminus4 + 1], pA,
        planeA[numFacesAminus4 + 2], pA,
        planeA[numFacesAminus4 + 3], pA,
        bestDotA);

    hkIntVector stepIndices;
    stepIndices.splatImmediate32<4>();
    hkIntVector curIndices = *reinterpret_cast<const hkIntVector*>(g_intVectorConstants_5_0);
    hkIntVector bestIndicesA;
    bestIndicesA.setAll(numFacesAminus4);
    bestIndicesA.setAddU32(bestIndicesA, curIndices);

    for (int i = numFacesAminus4; i > 0; i -= 4)
    {
        hkVector4f curDot;
        hkVector4fUtil::dot4_4vs4(planeA[0], pA, planeA[1], pA, planeA[2], pA, planeA[3], pA, curDot);
        hkVector4fComparison comp = bestDotA.less(curDot);
        bestDotA.setSelect(comp, curDot, bestDotA);
        bestIndicesA.setSelect(comp, curIndices, bestIndicesA);
        curIndices.setAddU32(curIndices, stepIndices);
        planeA += 4;
    }

    faceAOut = bestIndicesA.getComponentAtVectorMax(bestDotA);

}

// @f4 0x1419154f0  Havok/physics/internal/collide/agent/processcollision2dfast/hknpCollision2DFastProcessUtil.inl:447



// src: PC_PDB_2019 0x1419154f0 (inlined)
static __forceinline int vertexIsValid(const hknpManifoldUtilVertices& vertices, int index)
{
    return ((const int*)vertices.m_isValid)[index];
}

// src: PC_PDB_2019 0x1419154f0 (inlined)
static __forceinline hkSimdFloat32 closestDistanceOf4Points(const hknpManifoldUtilVertices& vertices, int a, int b, int c, int d)
{
    const float* distances = vertices.m_distancesABB;   // name is a placeholder (not in PDB locals)
    hkSimdFloat32 da; da.load<1>(&distances[a]);
    hkSimdFloat32 db; db.load<1>(&distances[b]);
    hkSimdFloat32 dc; dc.load<1>(&distances[c]);
    hkSimdFloat32 dd; dd.load<1>(&distances[d]);
    hkSimdFloat32 dab; dab.setMin(da, db);
    hkSimdFloat32 dcd; dcd.setMin(dc, dd);
    hkSimdFloat32 result; result.setMin(dab, dcd);
    return result;
}

// src: PC_PDB_2019 0x1419154f0 inlinee, name truncated to "hknpCollision2DFastProcessUtil_c"; suffix reasoned from behaviour
static __forceinline int hknpCollision2DFastProcessUtil_calcNeighbourIndex(int b, int numVerticesB4, int numVerticesB)
{
    if (b >= numVerticesB4)
    {
        b -= numVerticesB4;
        return (b + 1 < numVerticesB) ? b + 1 : 0;
    }
    if (b > 0) return numVerticesB4 - 1 + b;
    return numVerticesB4 - 1 + numVerticesB;
}

// src: PC_PDB_2019 0x1419154f0
unsigned int hknpCollision2DFastProcessUtil_checkIfBestQuadIsStillValid(const hknpModifierSharedData& sharedData, hknpConvexConvexManifoldCollisionCache* __restrict manifoldCache, const hknpManifoldUtilVertices& manifoldVerticesInMemory, int numVerticesA4, int numVerticesB4, int numVerticesB, const hkSimdFloat32& closestActiveDistance)
{
    unsigned int closestPointisStillClosest = 0;
    int cachedBestQuad0 = manifoldCache->m_bestQuad[0];
    int cachedBestQuad1 = manifoldCache->m_bestQuad[1];
    int cachedBestQuad2 = manifoldCache->m_bestQuad[2];
    int cachedBestQuad3 = manifoldCache->m_bestQuad[3];
    int vI0 = vertexIsValid(manifoldVerticesInMemory, cachedBestQuad0);
    int vI1 = vertexIsValid(manifoldVerticesInMemory, cachedBestQuad1);
    int vI2 = vertexIsValid(manifoldVerticesInMemory, cachedBestQuad2);
    int vI3 = vertexIsValid(manifoldVerticesInMemory, cachedBestQuad3);
    int allValid = vI0 & vI1 & vI2 & vI3;
    if (!allValid)
    {
        if (!vI0)
        {
            if (cachedBestQuad0 < numVerticesA4) return 0;
            int b = hknpCollision2DFastProcessUtil_calcNeighbourIndex(cachedBestQuad0 - numVerticesA4, numVerticesB4, numVerticesB);
            b += numVerticesA4;
            if (!vertexIsValid(manifoldVerticesInMemory, b)) return 0;
            manifoldCache->m_bestQuad[0] = hkUint8(b);
        }
        if (!vI1)
        {
            if (cachedBestQuad1 < numVerticesA4) return 0;
            int b = hknpCollision2DFastProcessUtil_calcNeighbourIndex(cachedBestQuad1 - numVerticesA4, numVerticesB4, numVerticesB);
            b += numVerticesA4;
            if (!vertexIsValid(manifoldVerticesInMemory, b)) return 0;
            manifoldCache->m_bestQuad[1] = hkUint8(b);
        }
        if (!vI2)
        {
            if (cachedBestQuad2 < numVerticesA4) return 0;
            int b = hknpCollision2DFastProcessUtil_calcNeighbourIndex(cachedBestQuad2 - numVerticesA4, numVerticesB4, numVerticesB);
            b += numVerticesA4;
            if (!vertexIsValid(manifoldVerticesInMemory, b)) return 0;
            manifoldCache->m_bestQuad[2] = hkUint8(b);
        }
        if (!vI3)
        {
            if (cachedBestQuad3 < numVerticesA4) return 0;
            int b = hknpCollision2DFastProcessUtil_calcNeighbourIndex(cachedBestQuad3 - numVerticesA4, numVerticesB4, numVerticesB);
            b += numVerticesA4;
            if (!vertexIsValid(manifoldVerticesInMemory, b)) return 0;
            manifoldCache->m_bestQuad[3] = hkUint8(b);
        }
    }

    hkSimdFloat32 collisionAccuracy = sharedData.m_solverInfo->m_collisionAccuracy;
    hkSimdFloat32 closestManifoldDistance = closestDistanceOf4Points(manifoldVerticesInMemory, cachedBestQuad0, cachedBestQuad1, cachedBestQuad2, cachedBestQuad3);
    closestPointisStillClosest = closestManifoldDistance.isLess(collisionAccuracy + closestActiveDistance);
    return closestPointisStillClosest;
}

// @f4 0x141915740  Havok/physics/internal/collide/agent/processcollision2dfast/hknpCollision2DFastProcessUtil.inl:78
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("g_vectorfConstants")
namespace ns_hknpCollision2dUtil_matchContactPointSolverProperties {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define g_vectorfConstants g_vectorfConstants_2

struct hknpManifoldUtilVertices {
  hkVector4f m_normalWs, m_uAxisWs, m_vAxisWs, m_pos0Ws;
  hkSimdFloat32 m_minDistance;
  hkVector4f m_distancesB[5];
  hkVector4fComparison m_isValid[12];
  float m_distancesABB[48];
  hk4xVector2f m_verticesB[5];
  float m_verticesABB_u[48], m_verticesABB_v[48];
  hkDebugOnlyMember<int> m_debugNumContactPoints;

  hkSimdFloat32 distanceBetweenSqrd(int vertex, int newBest) const {
    const hkSimdFloat32 du =
        hkSimdFloat32::convert(_mm_set1_ps(m_verticesABB_u[vertex])) -
        hkSimdFloat32::convert(_mm_set1_ps(m_verticesABB_u[newBest]));
    const hkSimdFloat32 dv =
        hkSimdFloat32::convert(_mm_set1_ps(m_verticesABB_v[vertex])) -
        hkSimdFloat32::convert(_mm_set1_ps(m_verticesABB_v[newBest]));
    return du * du + dv * dv;
  }
};




struct hknpCollisionCache {
  unsigned m_bodyA, m_bodyB;
  unsigned char m_type, m_sizeDiv16;
  struct {
    unsigned char m_scratchByte, m_propertyOffsetDiv16;
  } m_scratch;
  unsigned short m_linearTim, m_qualityFlagsOrTriggerFlags;
};

struct hknpGskCollisionCache : hknpCollisionCache {
  struct {
    unsigned char m_vertexIds[4], m_dimAb;
  } m_gskCache;
  unsigned char m_propertyKeysUsed;
  unsigned short m_shapeBmaterialId;
  unsigned m_propertyOffsets, m_separatingNormal;

  int getPropertiesBufferOffset() const { return m_scratch.m_propertyOffsetDiv16 * 16; }
  int propertySizeForRounding() const { return (m_propertyOffsets & 15) * 4 + 15; }
};

struct hknpManifoldCollisionCache : hknpGskCollisionCache {
  unsigned m_manifoldSolverInfo, m_collisionFlags;
  const void *m_contactJacobianBlock;
  unsigned short m_contactJacobianOffset;
  hkHalf m_friction, m_staticFrictionExtra, m_restitution, m_maxImpulse;
  unsigned char m_fractionOfClippedImpulseToApply, m_numContactPoints;
  unsigned m_scratch2;
  hkVector4f m_integratedFrictionRhs;

  float *getImpulsesApplied() {
    return getImpulsesApplied(propertySizeForRounding());
  }
  float *getImpulsesApplied(int sizeForRounding) {
    int full = m_propertyKeysUsed & 1;
    int partial = sizeForRounding & ~15;
    int offset = getPropertiesBufferOffset() + (1 - full) * partial + full * 64;
    return reinterpret_cast<float *>(hkAddByteOffset(this, offset));
  }
  float *getDistanceOffsets(int sizeForRounding, hkLong stride) {
    return hkAddByteOffset(getImpulsesApplied(sizeForRounding), int(stride * sizeof(float)));
  }
  float *getPreviousFrameRhs(int sizeForRounding, hkLong stride) {
    return hkAddByteOffset(getImpulsesApplied(sizeForRounding), int(stride * 2 * sizeof(float)));
  }
  hkLong paddedCount() const { return hkLong(m_numContactPoints + 3) & ~hkLong(3); }
  int solverPropertiesSize() const { return int(paddedCount() * 12); }
};

struct hknpConvexConvexManifoldCollisionCache : hknpManifoldCollisionCache {
  hkPackedUnitVector<3> m_normal;
  unsigned short m_faceIndices;
  unsigned char m_bestQuad[4], m_angularTim, m_angularTimPadding, m_startPointIndex;
  unsigned short m_contactCacheLinearTim;
};
extern const unsigned char hkVector4ComparisonMask_indexRemap_2[16][4];

// src: PC_PDB_2019 0x141915740
int hknpCollision2dUtil_matchContactPointSolverProperties(
    const hknpManifoldUtilVertices &manifoldVerticesInMemory, const hknpCdBody &cdBodyA,
    const hknpCdBody &cdBodyB, hknpConvexConvexManifoldCollisionCache *__restrict manifoldCache,
    int newBestQuad[], int numContactPoints) {
  hkVector4f propertyBuffer[12];
  const int oldSizeForRounding = manifoldCache->propertySizeForRounding();
  hkString::memCpy16NonEmpty(propertyBuffer, manifoldCache->getImpulsesApplied(),
                             manifoldCache->solverPropertiesSize() >> 4);

  const int oldCount = manifoldCache->m_numContactPoints;
  const hkLong oldStride = hkLong(oldCount + 3) & ~hkLong(3);
  const float *impulses = reinterpret_cast<const float *>(propertyBuffer);
  const float *oldDistanceOffset = hkAddByteOffset(impulses, int(oldStride * sizeof(float)));
  const float *oldPrevFrameRhs = hkAddByteOffset(impulses, int(oldStride * 2 * sizeof(float)));

  manifoldCache->m_numContactPoints = static_cast<unsigned char>(numContactPoints);
  hkString::memClear16(manifoldCache->getImpulsesApplied(oldSizeForRounding),
                       manifoldCache->solverPropertiesSize() >> 4);

  const int full = manifoldCache->m_propertyKeysUsed & 1;
  const int sizeForRounding = manifoldCache->propertySizeForRounding();
  const int offsetDiv16 = manifoldCache->m_scratch.m_propertyOffsetDiv16;
  const int partial = sizeForRounding & ~15;
  // The low key bit denotes a full 64-byte property area.
  const int header = (1 - full) * partial + (offsetDiv16 << 4) + (full << 6);
  const int newCount = manifoldCache->m_numContactPoints;
  const hkLong newStride = hkLong(newCount + 3) & ~hkLong(3);
  const unsigned total = header + int(newStride * 12);
  manifoldCache->m_sizeDiv16 = hkUint8(total >> 4);

  float *newImpulses = manifoldCache->getImpulsesApplied(sizeForRounding);
  float *newDistanceOffset = manifoldCache->getDistanceOffsets(sizeForRounding, newStride);
  float *newPrevFrameRhs = manifoldCache->getPreviousFrameRhs(sizeForRounding, newStride);

  const hkLong filter = propertyBuffer[0].greaterZero().getMask() & (hkLong(15) >> (4 - oldCount));
  const unsigned char *remap = hkVector4ComparisonMask_indexRemap_2[filter];

  int d = 0;
  for (int i = 0; i < oldCount; ++i) {
    const int s = remap[i];
    const int vertex = manifoldCache->m_bestQuad[s];
    bool found = false;
    for (int search = 0; search < numContactPoints; ++search) {
      if (vertex != newBestQuad[search])
        continue;
      newImpulses[d] = impulses[s];
      newDistanceOffset[d] = oldDistanceOffset[s];
      newPrevFrameRhs[d] = oldPrevFrameRhs[s];
      manifoldCache->m_bestQuad[d++] = static_cast<unsigned char>(vertex);
      newBestQuad[search] = newBestQuad[--numContactPoints];
      for (; search < numContactPoints; ++search) {
        if (vertex == newBestQuad[search])
          newBestQuad[search--] = newBestQuad[--numContactPoints];
      }
      found = true;
      break;
    }

    // For an unmatched vertex, keep the first contact within the radius tolerance.
    if (!found) {
      for (int j = 0; j < numContactPoints; ++j) {
        const int newBest = newBestQuad[j];
        hkSimdFloat32 objRadiusA, objRadiusB, objRadius;
        objRadiusA.load<1>(&cdBodyA.m_body->m_radiusOfComCenteredBoundingSphere);
        objRadiusB.load<1>(&cdBodyB.m_body->m_radiusOfComCenteredBoundingSphere);
        objRadius.setMin(objRadiusA, objRadiusB);
        objRadius.mul(hkSimdFloat32::getConstant<HK_QUADREAL_INV_15>());
        const hkSimdFloat32 dist = manifoldVerticesInMemory.distanceBetweenSqrd(vertex, newBest);
        if (dist.isLess(objRadius * objRadius)) {
          manifoldCache->m_bestQuad[d] = static_cast<unsigned char>(newBest);
          newImpulses[d] = impulses[s];
          newDistanceOffset[d] = oldDistanceOffset[s];
          newPrevFrameRhs[d] = oldPrevFrameRhs[s];
          newBestQuad[j] = newBestQuad[--numContactPoints];
          ++d;
          break;
        }
      }
    }
  }

  for (int i = 0; i < numContactPoints; ++i)
    manifoldCache->m_bestQuad[d++] = static_cast<unsigned char>(newBestQuad[i]);
  return d;
}
}   // namespace ns_hknpCollision2dUtil_matchContactPointSolverProperties
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("g_vectorfConstants")

// @f4 0x141915dd0  Havok/common/base/math/vector/hkvector4util.inl:1746
#pragma push_macro("HK_FORCE_INLINE")
namespace ns_hkVector4UtilImpl_float_setXAtVectorMax {
// hkVector4UtilImpl<float>::setXAtVectorMax
// src: PC_PDB_2019 0x141915dd0 (Havok/Physics/Internal/Collide/Agent/ProcessCollision2DFast/hknpCollision2DFastProcessUtil.cpp);
// setSelect, setBroadcast, greater, setPermutation and setMax are inlined.

#define HK_FORCE_INLINE __forceinline


class hkVector4f
{
public:
    HK_FORCE_INLINE void setPermutation(const hkVector4f& v) { m_quad = _mm_movehl_ps(v.m_quad, v.m_quad); }
    template <int I>
    HK_FORCE_INLINE void setBroadcast(const hkVector4f& v) { m_quad = _mm_shuffle_ps(v.m_quad, v.m_quad, _MM_SHUFFLE(I, I, I, I)); }
    HK_FORCE_INLINE void setMax(const hkVector4f& a, const hkVector4f& b) { m_quad = _mm_max_ps(a.m_quad, b.m_quad); }
    HK_FORCE_INLINE hkVector4fComparison greater(const hkVector4f& a) const
    {
        hkVector4fComparison cmp;
        cmp.m_mask = _mm_cmpgt_ps(m_quad, a.m_quad);
        return cmp;
    }
    HK_FORCE_INLINE void setSelect(const hkVector4fComparison& comp, const hkVector4f& trueValue, const hkVector4f& falseValue)
    {
        m_quad = _mm_or_ps(_mm_and_ps(comp.m_mask, trueValue.m_quad), _mm_andnot_ps(comp.m_mask, falseValue.m_quad));
    }

    __m128 m_quad;
};

class hkIntVector
{
public:
    HK_FORCE_INLINE void setPermutation(const hkIntVector& v) { m_quad = _mm_shuffle_epi32(v.m_quad, _MM_SHUFFLE(3, 2, 3, 2)); }
    template <int I>
    HK_FORCE_INLINE void setBroadcast(const hkIntVector& v) { m_quad = _mm_shuffle_epi32(v.m_quad, _MM_SHUFFLE(I, I, I, I)); }
    HK_FORCE_INLINE void setSelect(const hkVector4fComparison& comp, const hkIntVector& trueValue, const hkIntVector& falseValue)
    {
        const __m128i mask = _mm_castps_si128(comp.m_mask);
        m_quad = _mm_or_si128(_mm_and_si128(mask, trueValue.m_quad), _mm_andnot_si128(mask, falseValue.m_quad));
    }

    __m128i m_quad;
};

template <typename FT>
struct hkVector4UtilImpl
{
    static void setXAtVectorMax(const hkVector4f& check, hkIntVector& iVinOut, hkVector4f& v0InOut, hkVector4f& v1InOut);
};

template <>
void hkVector4UtilImpl<float>::setXAtVectorMax(const hkVector4f& check, hkIntVector& iVinOut, hkVector4f& v0InOut, hkVector4f& v1InOut)
{
    // X/Y against Z/W
    hkVector4f checkZW; checkZW.setPermutation(check);
    const hkVector4fComparison cmpZW = checkZW.greater(check);
    hkVector4f maxXY; maxXY.setMax(checkZW, check);

    hkIntVector ivZW; ivZW.setPermutation(iVinOut);
    hkIntVector ivXY; ivXY.setSelect(cmpZW, ivZW, iVinOut);
    hkVector4f v0ZW; v0ZW.setPermutation(v0InOut);
    hkVector4f v0XY; v0XY.setSelect(cmpZW, v0ZW, v0InOut);
    hkVector4f v1ZW; v1ZW.setPermutation(v1InOut);
    hkVector4f v1XY; v1XY.setSelect(cmpZW, v1ZW, v1InOut);

    // X against Y
    hkVector4f maxY; maxY.setBroadcast<1>(maxXY);
    const hkVector4fComparison cmpY = maxY.greater(maxXY);

    hkIntVector ivY; ivY.setBroadcast<1>(ivXY);
    iVinOut.setSelect(cmpY, ivY, ivXY);
    hkVector4f v0Y; v0Y.setBroadcast<1>(v0XY);
    v0InOut.setSelect(cmpY, v0Y, v0XY);
    hkVector4f v1Y; v1Y.setBroadcast<1>(v1XY);
    v1InOut.setSelect(cmpY, v1Y, v1XY);
}
}   // namespace ns_hkVector4UtilImpl_float_setXAtVectorMax
#pragma pop_macro("HK_FORCE_INLINE")
