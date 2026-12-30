// Functions of bsmain/BSParentVelocityModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiObject.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "types/NiPSysModifier.h"
#include "types/BSParentVelocityModifier.h"

// @f4 0x141cfc030  bsmain/BSParentVelocityModifier.cpp:232
// src: PC_PDB_2019 0x141cfc030
// Parent-velocity particle modifier equality: the base modifier comparison
// must pass, then the damping values must be equal.




bool BSParentVelocityModifier::IsEqual(NiObject* pkObject)
{
    bool bResult = NiPSysModifier::IsEqual(pkObject);
    if (bResult)
        bResult = static_cast<BSParentVelocityModifier*>(pkObject)->fDamping == fDamping;
    return bResult;
}

// @f4 0x141cfc210  bsmain/BSParentVelocityModifier.cpp:78
namespace ns_BSParentVelocityModifier_Update {
struct NiPoint3 {
  float x, y, z;
  void operator=(const NiPoint3 &other) {
    x = other.x;
    y = other.y;
    z = other.z;
  }
  NiPoint3() {}
  NiPoint3(const NiPoint3 &b) : x(b.x), y(b.y), z(b.z) {}
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3 operator+(const NiPoint3 &b) const {
    return NiPoint3(x + b.x, y + b.y, z + b.z);
  }
  NiPoint3 operator-(const NiPoint3 &b) const {
    return NiPoint3(x - b.x, y - b.y, z - b.z);
  }
  NiPoint3 operator*(float k) const { return NiPoint3(x * k, y * k, z * k); }
  NiPoint3 operator/(float k) const {
    float inv = 1.0f / k;
    return NiPoint3(x * inv, y * inv, z * inv);
  }
  bool operator==(const NiPoint3 &b) const {
    return x == b.x && y == b.y && z == b.z;
  }
};
extern const NiPoint3 NiPoint3_ZERO;
struct NiNode {
  char sceneData[160];
  NiPoint3 m_kWorld_m_Translate;
};
struct NiParticleSystem {
  char objectData[40];
  NiNode *m_pkParent;
};
struct NiParticleInfo {
  NiPoint3 m_kVelocity;
  char state[20];
};
struct NiPSysData {
  char header[20];
  unsigned short m_usActive;
  char simulation[122];
  NiParticleInfo *m_pkParticleInfo;
};
struct BSParentVelocityModifier;
struct VelocityModifierMethods {
  void *inherited[42];
  void (*reset)(BSParentVelocityModifier *);
};
struct BSParentVelocityModifier {
  VelocityModifierMethods *methods;
  char baseData[24];
  NiParticleSystem *emitter;
  char modifierData[8];
  float deltaTime, lastTime, scale;
  NiPoint3 lastPosition, lastVelocity;
};

bool BSParentVelocityModifier_Update(BSParentVelocityModifier *self, float afTime,
                   NiPSysData *apData) {
  if (apData->m_usActive) {
    NiNode *parent = self->emitter->m_pkParent;
    if (!parent) {
      self->methods->reset(self);
      return true;
    }
    if (self->lastPosition == NiPoint3_ZERO) {
      self->lastVelocity = NiPoint3_ZERO;
      self->lastTime = afTime;
      self->lastPosition = parent->m_kWorld_m_Translate;
    }
    unsigned count = apData->m_usActive;
    NiPoint3 position = parent->m_kWorld_m_Translate;
    float elapsed = afTime - self->lastTime;
    if (elapsed != 0.0f) {
      NiPoint3 offset = (position - self->lastPosition) * self->scale;
      NiPoint3 velocity = offset / elapsed;
      NiPoint3 change = velocity - self->lastVelocity;
      if (!(change == NiPoint3_ZERO)) {
        NiParticleInfo *particle = apData->m_pkParticleInfo;
        while (count--) {
          particle->m_kVelocity = particle->m_kVelocity + change;
          ++particle;
        }
      }
      self->lastVelocity = velocity;
    }
    self->deltaTime = elapsed;
    self->lastTime = afTime;
    self->lastPosition = position;
  }
  return true;
}
}   // namespace ns_BSParentVelocityModifier_Update
