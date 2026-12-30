// Functions of shared/misc/BSBipNode in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiMatrix3.h"
#include "NiPoint3.h"
#include <math.h>
#include <float.h>
#include "NiTransform.h"
#include "NiObjectNET.h"
#include "NiAVObject.h"
#include "shared/NiQuaternion.h"

// @f4 0x1401c9860  shared/misc/BSBipNode.cpp:31
namespace ns_BSTransCon_UpdateTarget {

class NiQuaternion
{
public:
    void ToRotation(NiMatrix3& kRot) const;

    float m_fW, m_fX, m_fY, m_fZ;
};

extern NiPoint3 NiQuatTransform_INVALID_TRANSLATE;      // NiQuatTransform invalid translate
extern NiQuaternion NiQuatTransform_INVALID_ROTATE;  // NiQuatTransform invalid rotate
extern const float NiQuatTransform_INVALID_SCALE;   // NiQuatTransform invalid scale

class NiQuatTransform
{
public:
    NiQuatTransform() : m_kTranslate(NiQuatTransform_INVALID_TRANSLATE), m_kRotate(NiQuatTransform_INVALID_ROTATE), m_fScale(NiQuatTransform_INVALID_SCALE) {}

    bool IsTranslateValid() const { return m_kTranslate.x != -FLT_MAX; }
    bool IsRotateValid() const { return m_kRotate.m_fX != -FLT_MAX; }
    bool IsScaleValid() const { return m_fScale != -FLT_MAX; }

    NiPoint3 m_kTranslate;
    NiQuaternion m_kRotate;
    float m_fScale;
};




class NiBlendTransformInterpolator
{
public:
    virtual void Unk_00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual void IsParticleSystem();
    virtual void IsLinesGeom();
    virtual void IsLight();
    virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject();
    virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint();
    virtual void IsbhkNPCollisionObject();
    virtual void CreateClone();
    virtual void LoadBinary();
    virtual void LinkObject();
    virtual void RegisterStreamables();
    virtual void SaveBinary();
    virtual void IsEqual();
    virtual void ProcessClone();
    virtual void PostLinkObject();
    virtual void StreamCanSkip();
    virtual void GetStreamableRTTI();
    virtual void GetBlockAllocationSize();
    virtual void GetGroup();
    virtual void SetGroup();
    virtual void IsNiControllerManager();
    virtual bool Update(float fTime, NiObjectNET* pkInterpTarget, NiQuatTransform& kValue);

    uint64_t unk8;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t m_pkInterpArray;
    uint64_t m_pkSingleInterpolator;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
};

class NiMultiTargetTransformController
{
public:
    virtual ~NiMultiTargetTransformController();

    uint64_t unk8;
    uint16_t m_uFlags;                                  // +0x10
    uint8_t unk12;
    uint8_t unk13;
    uint32_t m_fFrequency;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t m_pkTarget;
    uint64_t m_spNext_m_pObject;
    NiBlendTransformInterpolator* m_pkBlendInterps;     // +0x48
    NiAVObject** m_ppkTargets;                          // +0x50
    uint16_t m_usNumInterps;                            // +0x58
};

class BSTransCon : public NiMultiTargetTransformController
{
public:
    void UpdateTarget(unsigned short asIndex, float afTime);
};

// src: PC_PDB_2019 0x1401c9860
void BSTransCon::UpdateTarget(unsigned short asIndex, float afTime)
{
    NiQuatTransform kTransform;
    NiAVObject* pkTarget = m_ppkTargets[asIndex];
    if (pkTarget && ((uint8_t)(pkTarget->m_uFlags >> 1) & 1))
    {
        if (m_pkBlendInterps[asIndex].Update(afTime, pkTarget, kTransform))
        {
            if (kTransform.IsTranslateValid())
                pkTarget->m_kLocal.m_Translate = kTransform.m_kTranslate;
            if (kTransform.IsRotateValid())
                kTransform.m_kRotate.ToRotation(pkTarget->m_kLocal.m_Rotate);
            if (kTransform.IsScaleValid())
                pkTarget->m_kLocal.m_fScale = fabs(kTransform.m_fScale);
            else if ((uint8_t)(m_uFlags >> 6) & 1)
                pkTarget->m_kLocal.m_fScale = (float)fabs(1.0);
        }
    }
}
}   // namespace ns_BSTransCon_UpdateTarget

// @f4 0x1401c99d0  shared/misc/BSBipNode.cpp:68
namespace ns_BSTransCon_UpdateAllButTarget {
struct NiPoint3 {
  float x, y, z;
  NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
  void operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
  }
};
extern const NiPoint3 NiQuatTransform_INVALID_TRANSLATE;
extern const NiQuaternion NiQuatTransform_INVALID_ROTATE;
extern const float NiQuatTransform_INVALID_SCALE;
struct NiAVObject {
  char sceneGraphData[0x30];
  NiMatrix3 rotate;
  NiPoint3 translate;
  float scale;
  char worldState[0x98];
  unsigned __int64 flags;
  bool selective() const { return (flags & 2) != 0; }
};
struct NiQuatTransform {
  NiPoint3 translate;
  NiQuaternion rotate;
  float scale;
  NiQuatTransform()
      : translate(NiQuatTransform_INVALID_TRANSLATE), rotate(NiQuatTransform_INVALID_ROTATE), scale(NiQuatTransform_INVALID_SCALE) {}
  void apply(NiAVObject &target) const {
    if (translate.x != -FLT_MAX)
      target.translate = translate;
    if (rotate.x != -FLT_MAX)
      rotate.ToRotation(target.rotate);
    if (scale != -FLT_MAX)
      target.scale = fabsf(scale);
  }
};
struct NiBlendTransformInterpolator;
struct BlendMethods {
  void *interpolationMethods[40];
  bool (*update)(NiBlendTransformInterpolator *, float, NiAVObject *,
                 NiQuatTransform *);
};
struct NiBlendTransformInterpolator {
  BlendMethods *methods;
  char blendState[0x40];
};
struct BSTransCon {
  char objectState[0x10];
  unsigned short m_uFlags;
  bool active() const { return (m_uFlags & 8) != 0; }
  char controllerState[0x36];
  NiBlendTransformInterpolator *m_pkBlendInterps;
  NiAVObject **m_ppkTargets;
  unsigned short m_usNumInterps;
    void UpdateAllButTarget(float time, bool normalPass);
};
void BSTransCon::UpdateAllButTarget(float afTime,
                   bool abSkipSelectiveUpdateTest) {
  if (!active() || !m_usNumInterps)
    return;
  NiQuatTransform kTransform;
  int last = m_usNumInterps - 1;
  int i = 0;
  for (; i < last; ++i) {
    NiAVObject *target = m_ppkTargets[i];
    if (!target)
      continue;
    if (!abSkipSelectiveUpdateTest) {
      if (!target->selective())
        continue;
    } else if (target->selective())
      continue;
    if (m_pkBlendInterps[i].methods->update(
            &m_pkBlendInterps[i], afTime, target, &kTransform))
      kTransform.apply(*target);
  }
  NiAVObject *target = m_ppkTargets[i];
  if (target && (abSkipSelectiveUpdateTest || target->selective())) {
    if (m_pkBlendInterps[i].methods->update(
            &m_pkBlendInterps[i], afTime, target, &kTransform))
      kTransform.apply(*target);
  }
}
}   // namespace ns_BSTransCon_UpdateAllButTarget
