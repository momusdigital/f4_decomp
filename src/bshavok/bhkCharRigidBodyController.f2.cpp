// Functions of bshavok/bhkCharRigidBodyController in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "hknpCollisionTypes.h"
#include "shared/hknpMaterialIdDiscriminant.h"
#include "MemoryManager.h"

// @f4 0x141dca960  bshavok/bhkCharRigidBodyController.cpp:557
namespace ns_bhkCharRigidBodyController_InitPhysicsSystemImpl {
struct hknpBodyQualityIdDiscriminant;
struct hknpMotionIdDiscriminant;

enum hknpBodyFlags { CHARACTER_BODY_FLAG = 0x40 };

struct hknpBodyCinfo {
  hknpBodyCinfo() throw();

  const hknpShape *m_shape;
  hkUint32 m_reservedBodyId;
  hknpMotionId m_motionId;
  hknpBodyQualityId m_qualityId;
  hknpMaterialId m_materialId;
  hkUint32 m_collisionFilterInfo;
  hkFlags<hknpBodyFlags, hkUint32> m_flags;
  hkReal m_collisionLookAheadDistance;
  const char *m_name;
  hkUlong m_userData;
  hkVector4f m_position;
  hkVector4f m_orientation;
  hkUlong m_spuFlags;
  hkReferencedObject *m_localFrame;
};

struct hknpMaterial {
  hknpMaterial() throw();


  const char *m_name;
  hkUint32 m_isExclusive;
  hkInt32 m_flags;
  hkUint8 m_triggerType;
  unsigned char m_triggerManifoldTolerance;
  hkHalf m_dynamicFriction, m_staticFriction, m_restitution;
  unsigned char m_frictionCombinePolicy, m_restitutionCombinePolicy;
  hkHalf m_weldingTolerance;
  float m_maxContactImpulse, m_fractionOfClippedImpulseToApply;
  unsigned char m_massChangerCategory;
  hkHalf m_massChangerHeavyObjectFactor;
  char contactSettings[0x28];
};

class hknpMotionCinfo {
public:
  hknpMotionPropertiesId m_motionPropertiesId;
  hkBool m_enableDeactivation;
  float m_inverseMass, m_massFactor, m_maxLinearAccelerationDistancePerStep,
      m_maxRotationToPreventTunneling;
  hkVector4f m_inverseInertiaLocal, m_centerOfMassWorld;
  hkQuaternionf m_orientation;
  hkVector4f m_linearVelocity, m_angularVelocity;
  hknpMotionCinfo() throw();
  void initializeWithMass(const hknpBodyCinfo *, int, float) throw();
};

class hknpMotionProperties {
public:
  unsigned m_flags;
  char properties[60];
  hknpMotionProperties() : m_flags(0) { setPreset(1, 9.81f, 1.0f); }
  void setPreset(int, float, float) throw();
};
extern void hknpMotionProperties_setPreset(hknpMotionProperties*, int, float, float) throw();
inline void hknpMotionProperties::setPreset(int p, float g, float u) throw() {
  hknpMotionProperties_setPreset(this,p,g,u);
}
class hknpPhysicsSystemData : public hkReferencedObject {
public:
  hknpPhysicsSystemData() throw();

  hkArray<hknpMaterial> m_materials;
  hkArray<hknpMotionProperties> m_motionProperties;
  hkArray<hknpMotionCinfo> m_motionCinfos;
  hkArray<hknpBodyCinfo> m_bodyCinfos;
  hkArray<char> m_constraintCinfos;
  hkArray<hkRefPtr<const hkReferencedObject>> m_referencedObjects;
  const char *m_name;
};


extern char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(char*, unsigned*) throw();
extern void* MemoryManager_Allocate(MemoryManager*, size_t, unsigned, bool) throw();
class bhkWorld;
class bhkPhysicsSystem {
public:
  virtual ~bhkPhysicsSystem();
  virtual void DeleteThis();
  long refCount;
  void *spSystemData, *spSystemInstance;
  bool ActivateOnAdd;
  void* operator new(size_t size) throw() {
    if (MemoryManager_Instance_uiinitFence != 2) MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer), size, 0, false);
  }
  bhkPhysicsSystem(hknpPhysicsSystemData&) throw();
  bool CreateInstance(bhkWorld&, const hkTransformf&) throw();
};
class bhkCharacterControllerCinfo {
public:
  char objectInfo[16];
  unsigned iColFilter;
  bhkWorld* pWorld;
  char shapeInfo[0x78];
  bool bImmobile;
};
class bhkCharRigidBodyControllerCinfo : public bhkCharacterControllerCinfo {
public:
  char controllerSettings[0xd0-sizeof(bhkCharacterControllerCinfo)];
  hkVector4f position, orientation;
  float mass, dynamicFriction, staticFriction, weldingTolerance;
};
class bhkCharacterController {
public:
  virtual ~bhkCharacterController();
  char collisionObject[0x18];
  bhkPhysicsSystem* spSystem;
  unsigned uiSystemBodyIdx;
  hknpShape* GetShape() const throw();
};
class bhkCharRigidBodyController : public bhkCharacterController {
  virtual void InitPhysicsSystemImpl(const bhkCharacterControllerCinfo&) throw();
};
extern const hkTransformf g_vectorfConstants_29_m128_f32_0;

// src: PC_PDB_2019 0x141dca960
void bhkCharRigidBodyController::InitPhysicsSystemImpl(const bhkCharacterControllerCinfo& arInfo) throw() {
  const bhkCharRigidBodyControllerCinfo& info = static_cast<const bhkCharRigidBodyControllerCinfo&>(arInfo);
  hknpPhysicsSystemData* data = new hknpPhysicsSystemData();
  hknpBodyCinfo& body = data->m_bodyCinfos.expandOne();
  body.m_shape = GetShape();
  body.m_materialId = hknpMaterialId(data->m_materials.getSize());
  body.m_collisionFilterInfo = info.iColFilter;
  body.m_flags.orWith(CHARACTER_BODY_FLAG);
  body.m_reservedBodyId = 0x7fffffff;
  body.m_qualityId = hknpBodyQualityId(16);
  body.m_position = info.position;
  body.m_orientation = info.orientation;
  body.m_motionId = hknpMotionId(data->m_motionCinfos.getSize());
  hknpMaterial& mat = data->m_materials.expandOne();
  mat.m_dynamicFriction.set<true>(info.dynamicFriction);
  mat.m_staticFriction.set<true>(info.staticFriction);
  mat.m_frictionCombinePolicy = 1;
  mat.m_restitution.set<true>(0.0f);
  mat.m_weldingTolerance.set<true>(info.weldingTolerance);
  mat.m_massChangerCategory = 2;
  mat.m_massChangerHeavyObjectFactor.setOne();
  hknpMotionCinfo& motion = data->m_motionCinfos.expandOne();
  motion.initializeWithMass(&body, 1, info.mass);
  motion.m_inverseInertiaLocal.setZero();
  motion.m_motionPropertiesId = hknpMotionPropertiesId(0xffff);
  if (info.bImmobile) {
    motion.m_motionPropertiesId = hknpMotionPropertiesId(0);
    hknpMotionProperties& prop = data->m_motionProperties.expandOne();
    prop.setPreset(0, 9.81f, 1.0f);
    prop.m_flags = 0;
  }
  data->m_referencedObjects.pushBack(body.m_shape);
  bhkPhysicsSystem* system = new bhkPhysicsSystem(*data);
  bhkPhysicsSystem* previous = spSystem;
  if (previous != system) {
    if (system) _InterlockedIncrement(&system->refCount);
    spSystem = system;
    if (previous && !_InterlockedDecrement(&previous->refCount)) previous->DeleteThis();
  }
  spSystem->ActivateOnAdd = true;
  data->removeReference();
  uiSystemBodyIdx = 0;
  if (info.pWorld) spSystem->CreateInstance(*info.pWorld, g_vectorfConstants_29_m128_f32_0);
}
}   // namespace ns_bhkCharRigidBodyController_InitPhysicsSystemImpl
