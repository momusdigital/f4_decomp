// Functions of shared/nvflex/Simulation in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "Setting.h"
#include <float.h>
#include <string.h>
#include "NiPoint4.h"
#include "BSTArray_inst.h"

// @f4 0x14026b220  shared/nvflex/simulation.cpp:85
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_NVFlex_Simulation_ctor {
#define BSTARRAY_SPECIAL_MEMBERS

struct FlexSolver;
struct FlexExtContainer;
struct FlexExtForceField;
enum FlexRelaxationMode { GlobalRelaxation };
struct FlexParams {
  int mNumIterations;
  float mGravity[3];
  float mRadius;
  float mSolidRestDistance;
  float mFluidRestDistance;
  float mDynamicFriction;
  float mStaticFriction;
  float mParticleFriction;
  float mRestitution;
  float mAdhesion;
  float mSleepThreshold;
  float mMaxSpeed;
  float mShockPropagation;
  float mDissipation;
  float mDamping;
  float mInertiaBias;
  float mWind[3];
  float mDrag;
  float mLift;
  bool mFluid;
  float mCohesion;
  float mSurfaceTension;
  float mViscosity;
  float mVorticityConfinement;
  float mAnisotropyScale;
  float mAnisotropyMin;
  float mAnisotropyMax;
  float mSmoothing;
  float mSolidPressure;
  float mFreeSurfaceDrag;
  float mBuoyancy;
  float mDiffuseThreshold;
  float mDiffuseBuoyancy;
  float mDiffuseDrag;
  int mDiffuseBallistic;
  float mDiffuseSortAxis[3];
  float mPlasticThreshold;
  float mPlasticCreep;
  float mCollisionDistance;
  float mParticleCollisionMargin;
  float mShapeCollisionMargin;
  float mPlanes[8][4];
  int mNumPlanes;
  FlexRelaxationMode mRelaxationMode;
  float mRelaxationFactor;
};
extern "C" {
void *flexAlloc(int);
FlexSolver *flexCreateSolver(int, int, unsigned char);
FlexExtContainer *flexExtCreateContainer(FlexSolver *, int);
void flexExtGetParticleData(FlexExtContainer *, NiPoint4 **, NiPoint3 **, int **, void *, int **);
void flexSetParams(FlexSolver *, const FlexParams *);
}
struct FlexExtSmoothTimeStepper {
  float mData[128];
  int mCount;
  float mMaxDt;
  FlexExtSmoothTimeStepper() : mCount(0), mMaxDt(1.0f / 30.0f) {}
};
namespace NVFlex {
namespace timer {
class CPU;
}
template <class T> struct Timer {
  const char *name;
  double enterTime;
  bool myTimerOff;
  Timer(const char *);
  ~Timer();
};
class Simulation;
class Quaternion;
class CollisionGeometryCache {
  char cachedGeometry[440];

public:
  CollisionGeometryCache();
};
class PinnedArrayAllocator {
  void *pBuffer;
  unsigned uiAllocSize;

public:
  PinnedArrayAllocator() : pBuffer(0), uiAllocSize(0) {}
};
class DebrisRenderer : public NiRefObject {
  char m_debrisNodes[48];
  Simulation &m_sim;

public:
  DebrisRenderer(Simulation &);
  static void *operator new(size_t size) {
    return MemoryManager::Instance().Allocate(size, 0, false);
  }
  static void operator delete(void *ptr) { MemoryManager::Instance().Deallocate(ptr, false); }
};
class Simulation {
  struct Explosion;
  struct Instance;
  FlexSolver *solver;
  FlexExtContainer *container;
  FlexParams parameters;
  char predictBoundsCallback[48], predictBoundsCallbackParameters[12];
  float maxTimeStep;
  BSTArray<NiPoint4, BSTArrayHeapAllocator> newParticles;
  BSTArray<NiPoint3, BSTArrayHeapAllocator> newVelocities;
  BSTArray<int, BSTArrayHeapAllocator> newPhases;
  BSTArray<int, PinnedArrayAllocator> rigidOffsets;
  BSTArray<int, PinnedArrayAllocator> rigidIndices;
  BSTArray<float, PinnedArrayAllocator> rigidCoefficients;
  BSTArray<NiPoint3, PinnedArrayAllocator> rigidLocalPositions;
  BSTArray<int, PinnedArrayAllocator> rigidDebrisIds;
  BSTArray<Quaternion, PinnedArrayAllocator> rigidRotations;
  BSTArray<NiPoint3, PinnedArrayAllocator> rigidTranslations;
  BSTArray<Quaternion, BSTArrayHeapAllocator> rigidRotationsPrev;
  BSTArray<NiPoint3, BSTArrayHeapAllocator> rigidTranslationsPrev;
  BSTArray<Quaternion, BSTArrayHeapAllocator> rigidRotationsNext;
  BSTArray<NiPoint3, BSTArrayHeapAllocator> rigidTranslationsNext;
  float tickCount;
  BSTArray<Explosion, BSTArrayHeapAllocator> explosions;
  BSTArray<FlexExtForceField, PinnedArrayAllocator> forceFields;
  BSTArray<Instance, BSTArrayHeapAllocator> instances;
  int groupCounter;
  NiPoint4 *positions;
  int *phases;
  NiPoint3 *velocities;
  int *activeIndices;
  int numActive;
  float killRadius;
  int maxNeighbors, maxParticles;
  DebrisRenderer *renderer;
  FlexExtSmoothTimeStepper timeStepper;
  CollisionGeometryCache collisionGeometry;
  NiPoint3 *simLower, *simUpper;

public:
  Simulation() throw();
};
} // namespace NVFlex
using namespace NVFlex;
extern Setting NVFlex_iQuality;
extern Setting NVFlex_fKillRadius0;
extern Setting NVFlex_iMaxParticles0;
extern Setting NVFlex_iMaxNeighbors0;
extern Setting NVFlex_fKillRadius1;
extern Setting NVFlex_iMaxParticles1;
extern Setting NVFlex_iMaxNeighbors1;
extern Setting NVFlex_fKillRadius2;
extern Setting NVFlex_iMaxParticles2;
extern Setting NVFlex_iMaxNeighbors2;
extern float default_gravity_Simulation;
extern float NVFlex_adhesion;
extern float NVFlex_collisionDistance;
extern float NVFlex_damping;
extern float NVFlex_dissipation;
extern float NVFlex_frictionDynamic;
extern float NVFlex_frictionStatic;
extern float NVFlex_frictionParticle;
extern float NVFlex_maxSpeed;
extern float NVFlex_radius;
extern float NVFlex_restitution;
extern float NVFlex_sleepThreshold;
extern float NVFlex_solidRestDistance;

// src: PC_PDB_2019 0x14026b220
Simulation::Simulation() throw()
    : maxTimeStep(1.0f / 24.0f), tickCount(0), groupCounter(0), numActive(0), renderer(0) {
  Timer<timer::CPU> t("NVFlex::Simulation::Simulation");
  if (NVFlex_iQuality.uValue.i < 1) {
    killRadius = NVFlex_fKillRadius0.uValue.f;
    maxParticles = NVFlex_iMaxParticles0.uValue.i;
    maxNeighbors = NVFlex_iMaxNeighbors0.uValue.i;
  } else if (NVFlex_iQuality.uValue.i == 1) {
    killRadius = NVFlex_fKillRadius1.uValue.f;
    maxParticles = NVFlex_iMaxParticles1.uValue.i;
    maxNeighbors = NVFlex_iMaxNeighbors1.uValue.i;
  } else {
    killRadius = NVFlex_fKillRadius2.uValue.f;
    maxParticles = NVFlex_iMaxParticles2.uValue.i;
    maxNeighbors = NVFlex_iMaxNeighbors2.uValue.i;
  }
  memset(&parameters, 0, sizeof(parameters));
  parameters.mAnisotropyScale = 1;
  float gravity = default_gravity_Simulation;
  parameters.mAnisotropyMin = 0.1f;
  parameters.mAnisotropyMax = 2;
  parameters.mSmoothing = 1;
  parameters.mNumIterations = 3;
  parameters.mGravity[0] = 0;
  parameters.mGravity[1] = 0;
  parameters.mGravity[2] = gravity;
  parameters.mShockPropagation = 0;
  parameters.mInertiaBias = 0.005f;
  parameters.mRelaxationMode = GlobalRelaxation;
  parameters.mRelaxationFactor = 0.4f;
  parameters.mAdhesion = NVFlex_adhesion;
  parameters.mCollisionDistance = NVFlex_collisionDistance;
  parameters.mDamping = NVFlex_damping;
  parameters.mDissipation = NVFlex_dissipation;
  parameters.mDynamicFriction = NVFlex_frictionDynamic;
  parameters.mStaticFriction = NVFlex_frictionStatic;
  parameters.mParticleFriction = NVFlex_frictionParticle;
  parameters.mMaxSpeed = NVFlex_maxSpeed;
  parameters.mNumPlanes = 0;
  parameters.mPlanes[0][0] = 0;
  parameters.mPlanes[0][1] = 0;
  parameters.mPlanes[0][2] = 1;
  parameters.mPlanes[0][3] = 0;
  parameters.mRadius = NVFlex_radius;
  parameters.mRestitution = NVFlex_restitution;
  parameters.mSleepThreshold = NVFlex_sleepThreshold;
  parameters.mSolidRestDistance = NVFlex_solidRestDistance;
  parameters.mShapeCollisionMargin = NVFlex_radius * 0.125f;
  parameters.mParticleCollisionMargin = NVFlex_radius * 0.25f;
  parameters.mFluidRestDistance = NVFlex_radius * 0.5f;
  simLower = static_cast<NiPoint3 *>(flexAlloc(sizeof(NiPoint3)));
  simUpper = static_cast<NiPoint3 *>(flexAlloc(sizeof(NiPoint3)));
  NiPoint3 *lower = simLower;
  lower->x = FLT_MAX;
  lower->y = FLT_MAX;
  lower->z = FLT_MAX;
  NiPoint3 high = {-simLower->x, -simLower->y, -simLower->z};
  NiPoint3 *dest = simUpper;
  dest->x = high.x;
  dest->y = high.y;
  dest->z = high.z;
  solver = flexCreateSolver(maxParticles, 0, static_cast<unsigned char>(maxNeighbors));
  container = flexExtCreateContainer(solver, maxParticles);
  flexExtGetParticleData(container, &positions, &velocities, &phases, 0, &activeIndices);
  flexSetParams(solver, &parameters);
  DebrisRenderer *debris = new DebrisRenderer(*this);
  DebrisRenderer *old = renderer;
  if (old != debris) {
    if (debris)
      debris->IncRefCount();
    renderer = debris;
    if (old)
      old->DecRefCount();
  }
}
}   // namespace ns_NVFlex_Simulation_ctor
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
