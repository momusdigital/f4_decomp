// Functions of Havok/behavior/physicsbridge/charactercontroller/proxy/hkbnpCharacterProxyController in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "shared/hknpThreadSafetyCheck.h"
#include "types/hkStepInfo.h"

// @f4 0x1419bfa40  Havok/behavior/physicsbridge/charactercontroller/proxy/hkbnpCharacterProxyController.cpp:64
#pragma push_macro("g_vectorfConstants")
namespace ns_hkbnpCharacterProxyController_integrate {
#define g_vectorfConstants g_vectorfConstants_2

struct hknpCollisionResult {
  struct BodyInfo {
    hkHandle<unsigned, 0x7fffffff, struct BodyTag> m_bodyId;
    hkHandle<unsigned short, 0xffff, struct MaterialTag> m_shapeMaterialId;
    hkPadSpu<unsigned> m_shapeKey;
    hkPadSpu<unsigned> m_shapeCollisionFilterInfo;
    hkPadSpu<hkUlong> m_shapeUserData;
  };
  hkVector4f m_position;
  hkVector4f m_normal;
  float m_fraction;
  BodyInfo m_queryBodyInfo;
  BodyInfo m_hitBodyInfo;
  unsigned m_queryType;
  unsigned m_hitResult;
  hknpCollisionResult() { reset(); }
  void reset() {
    m_queryType = 0;
    m_position.setZero();
    m_normal.setZero();
    m_fraction = 3.40282e38f;
    m_queryBodyInfo.m_bodyId = m_queryBodyInfo.m_bodyId.invalid();
    m_queryBodyInfo.m_shapeKey = ~0u;
    m_queryBodyInfo.m_shapeMaterialId =
        m_queryBodyInfo.m_shapeMaterialId.invalid();
    m_queryBodyInfo.m_shapeCollisionFilterInfo = 0;
    m_queryBodyInfo.m_shapeUserData = 0;
    m_hitBodyInfo.m_bodyId = m_hitBodyInfo.m_bodyId.invalid();
    m_hitBodyInfo.m_shapeKey = ~0u;
    m_hitBodyInfo.m_shapeMaterialId = m_hitBodyInfo.m_shapeMaterialId.invalid();
    m_hitBodyInfo.m_shapeCollisionFilterInfo = 0;
    m_hitBodyInfo.m_shapeUserData = 0;
    m_hitResult = 0;
  }
};

class hknpCollisionQueryCollector : public hkBaseObject {
public:
  hknpCollisionQueryCollector() : m_hints(0) {}
  virtual void reset() = 0;
  virtual void addHit(const hknpCollisionResult &) = 0;
  virtual bool hasHit() const = 0;
  virtual int getNumHits() const = 0;
  virtual const hknpCollisionResult *getHits() const = 0;
  unsigned m_hints;
  hkSimdFloat32 m_earlyOutThreshold;
};
class hknpAllHitsCollector : public hknpCollisionQueryCollector {
public:
  void addHit(const hknpCollisionResult &);
  bool hasHit() const;
  int getNumHits() const;
  const hknpCollisionResult *getHits() const;
  hkInplaceArray<hknpCollisionResult, 10> m_hits;

  __forceinline hknpAllHitsCollector() { reset(); }
  ~hknpAllHitsCollector() { reset(); }
  void reset() {
    m_hits.clear();
    m_earlyOutThreshold = hkSimdFloat32::getConstant<HK_QUADREAL_HIGH>();
  }
};

class hkStepInfo {
public:
  float m_startTime, m_endTime, m_deltaTime, m_invDeltaTime;
};
struct hknpWorld {
  char simulationState[0x5b0];
  hkVector4f m_gravity;
  char queryState[0xd0];
  hknpThreadSafetyCheck m_threadSafetyCheck;
};
class hknpCharacterProxy {
public:
  char configuration[0x38];
  hknpWorld *m_world;
  char contactState[0x60];
  hkVector4f m_linearVelocity;
  struct ObjectInteraction;
  void integrateWithCollectors(const hkStepInfo &, const hkVector4f &,
                               hknpAllHitsCollector &, hknpAllHitsCollector &,
                               hkArray<ObjectInteraction> *);
};
class hkbnpCharacterProxyController {
public:
  virtual void integrate(const hkVector4f &newVelocity, float timestep);
  char controllerState[0x48];
  hkRefPtr<hknpCharacterProxy> m_characterProxy;
};

// src: PC_PDB_2019 0x1419bfa40
void hkbnpCharacterProxyController::integrate(const hkVector4f &newVelocity,
                                              float timestep) {
  m_characterProxy->m_linearVelocity = newVelocity;
  hkStepInfo si;
  si.m_deltaTime = timestep;
  si.m_invDeltaTime = 1.0f / timestep;

  hknpThreadSafetyCheck &check = m_characterProxy->m_world->m_threadSafetyCheck;
  hknpWorld &world = *m_characterProxy->m_world;
  check.acquireReadAccess();
  const hkVector4f &gravity = world.m_gravity;
  check.releaseReadAccess();

  hknpAllHitsCollector castCollector, startCollector;
  m_characterProxy->integrateWithCollectors(si, gravity,
                                            castCollector, startCollector, 0);
}
}   // namespace ns_hkbnpCharacterProxyController_integrate
#pragma pop_macro("g_vectorfConstants")

// @f4 0x1419c0160  Havok/physics/physics/extensions/charactercontrol/proxy/hknpCharacterProxy.inl:63
#pragma push_macro("g_vectorfConstants")
namespace ns_hknpCharacterProxy_integrate {
#define g_vectorfConstants g_vectorfConstants_2

struct hknpCollisionResult {
  struct BodyInfo {
    hkHandle<unsigned, 0x7fffffff, struct BodyTag> m_bodyId;
    hkHandle<unsigned short, 0xffff, struct MaterialTag> m_shapeMaterialId;
    hkPadSpu<unsigned> m_shapeKey;
    hkPadSpu<unsigned> m_shapeCollisionFilterInfo;
    hkPadSpu<hkUlong> m_shapeUserData;
  };
  hkVector4f m_position;
  hkVector4f m_normal;
  float m_fraction;
  BodyInfo m_queryBodyInfo;
  BodyInfo m_hitBodyInfo;
  unsigned m_queryType;
  unsigned m_hitResult;
  hknpCollisionResult() { reset(); }
  void reset() {
    m_queryType = 0;
    m_position.setZero();
    m_normal.setZero();
    m_fraction = 3.40282e38f;
    m_queryBodyInfo.m_bodyId = m_queryBodyInfo.m_bodyId.invalid();
    m_queryBodyInfo.m_shapeKey = ~0u;
    m_queryBodyInfo.m_shapeMaterialId =
        m_queryBodyInfo.m_shapeMaterialId.invalid();
    m_queryBodyInfo.m_shapeCollisionFilterInfo = 0;
    m_queryBodyInfo.m_shapeUserData = 0;
    m_hitBodyInfo.m_bodyId = m_hitBodyInfo.m_bodyId.invalid();
    m_hitBodyInfo.m_shapeKey = ~0u;
    m_hitBodyInfo.m_shapeMaterialId = m_hitBodyInfo.m_shapeMaterialId.invalid();
    m_hitBodyInfo.m_shapeCollisionFilterInfo = 0;
    m_hitBodyInfo.m_shapeUserData = 0;
    m_hitResult = 0;
  }
};

class hknpCollisionQueryCollector : public hkBaseObject {
public:
  hknpCollisionQueryCollector() : m_hints(0) {}
  virtual void reset() = 0;
  virtual void addHit(const hknpCollisionResult &) = 0;
  virtual bool hasHit() const = 0;
  virtual int getNumHits() const = 0;
  virtual const hknpCollisionResult *getHits() const = 0;
  unsigned m_hints;
  hkSimdFloat32 m_earlyOutThreshold;
};
class hknpAllHitsCollector : public hknpCollisionQueryCollector {
public:
  void addHit(const hknpCollisionResult &);
  bool hasHit() const;
  int getNumHits() const;
  const hknpCollisionResult *getHits() const;
  hkInplaceArray<hknpCollisionResult, 10> m_hits;

  __forceinline hknpAllHitsCollector() { reset(); }
  ~hknpAllHitsCollector() throw() { reset(); }
  void reset() {
    m_hits.clear();
    m_earlyOutThreshold = hkSimdFloat32::getConstant<HK_QUADREAL_HIGH>();
  }
};

class hknpCharacterProxy {
public:
  struct ObjectInteraction;
  void integrateWithCollectors(const hkStepInfo &, const hkVector4f &,
                               hknpAllHitsCollector &, hknpAllHitsCollector &,
                               hkArray<ObjectInteraction> *);
  void integrate(const hkStepInfo &, const hkVector4f &);
};
// src: PC_PDB_2019 0x1419c0160
void hknpCharacterProxy::integrate(const hkStepInfo &stepInfo,
                                   const hkVector4f &worldGravity) {
  hknpAllHitsCollector castCollector, startCollector;
  integrateWithCollectors(stepInfo, worldGravity, castCollector, startCollector,
                          0);
}
}   // namespace ns_hknpCharacterProxy_integrate
#pragma pop_macro("g_vectorfConstants")
