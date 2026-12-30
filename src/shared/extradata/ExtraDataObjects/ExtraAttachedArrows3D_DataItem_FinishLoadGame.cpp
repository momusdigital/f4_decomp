#define NIPOINT3_SPECIAL_MEMBERS
#include "BSFixedString.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "TESForm.h"
class NiTimeController;
class NiExtraDataContainer;
#include <math.h>
extern "C" __declspec(dllimport) unsigned long long __stdcall GetTickCount64();
class __declspec(align(16)) NiPoint4 {
public:
  float x, y, z, w;
  NiPoint4 &operator=(const NiPoint4 &p) {
    Set(p.x, p.y, p.z, p.w);
    return *this;
  }
  void Set(float a, float b, float c, float d) {
    x = a;
    y = b;
    z = c;
    w = d;
  }
};
class NiMatrix3 {
public:
  NiPoint4 m_pEntry[3];
  NiMatrix3 &operator=(const NiMatrix3 &rhs) {
    for (int i = 0; i < 3; ++i)
      m_pEntry[i] = rhs.m_pEntry[i];
    return *this;
  }
};
class NiTransform {
public:
  NiMatrix3 m_Rotate;
  NiPoint3 m_Translate;
  float m_fScale;
};

class BSDynamicTriShape;
class BSFadeNode;
class BSGeometry;
class BSLines;
class BSMultiBoundNode;
class BSSegmentedTriShape;
class BSSubIndexTriShape;
class BSTriShape;
class NiCloningProcess;
class NiControllerManager;
class NiGeometry;
class NiLight;
class NiNode;
class NiObjectGroup;
class NiParticleSystem;
class NiParticles;
class NiRTTI;
class NiStream;
class NiSwitchNode;
class NiTriBasedGeom;
class NiTriShape;
class NiTriStrips;
struct bhkBlendCollisionObject;
struct bhkLimitedHingeConstraint;
class bhkNPCollisionObject;
struct bhkNiCollisionObject;
struct bhkRigidBody;
class NiAlphaProperty;
class NiCollisionObject;
class NiCullingProcess;
class NiObject;
class NiUpdateData;
class PerformOpFunc;
class NiObject : public NiRefObject {
public:
  virtual const NiRTTI *GetRTTI() const;
  virtual NiNode *IsNode();
  virtual const NiNode *IsNode() const;
  virtual NiSwitchNode *IsSwitchNode();
  virtual BSFadeNode *IsFadeNode();
  virtual BSMultiBoundNode *IsMultiBoundNode();
  virtual BSGeometry *IsGeometry();
  virtual NiTriStrips *IsTriStrips();
  virtual BSTriShape *IsTriShape();
  virtual BSDynamicTriShape *IsDynamicTriShape();
  virtual BSSegmentedTriShape *IsSegmentedTriShape();
  virtual BSSubIndexTriShape *IsSubIndexTriShape();
  virtual NiGeometry *IsNiGeometry();
  virtual NiTriBasedGeom *IsNiTriBasedGeom();
  virtual NiTriShape *IsNiTriShape();
  virtual NiParticles *IsParticlesGeom();
  virtual NiParticleSystem *IsParticleSystem();
  virtual BSLines *IsLinesGeom();
  virtual NiLight *IsLight();
  virtual bhkNiCollisionObject *IsBhkNiCollisionObject();
  virtual bhkBlendCollisionObject *IsBhkBlendCollisionObject();
  virtual bhkRigidBody *IsBhkRigidBody() const;
  virtual bhkLimitedHingeConstraint *IsBhkLimitedHingeConstraint();
  virtual bhkNPCollisionObject *IsbhkNPCollisionObject();
  virtual NiObject *CreateClone(NiCloningProcess &__formal);
  virtual void LoadBinary(NiStream &);
  virtual void LinkObject(NiStream &);
  virtual bool RegisterStreamables(NiStream &stream);
  virtual void SaveBinary(NiStream &__formal);
  virtual bool IsEqual(NiObject *pObject);
  virtual void ProcessClone(NiCloningProcess &kCloning);
  virtual unsigned int GetBlockAllocationSize() const;
  virtual void PostLinkObject(NiStream &__formal);
  virtual NiRTTI const *GetStreamableRTTI() const;
  virtual void SetGroup(NiObjectGroup *__formal);
  virtual NiObjectGroup *GetGroup() const;
  virtual NiControllerManager *IsNiControllerManager();
  virtual void unresolved_vfunc_39();
  NiObject *Clone();
};
class NiCamera;
class NiUpdateData {
public:
  float fTime;
  NiCamera *pCamera;
  unsigned uiFlags, uiRenderObjects, uiFadeNodeDepth;
  NiUpdateData()
      : fTime(0), pCamera(0), uiFlags(0), uiRenderObjects(0),
        uiFadeNodeDepth(0) {}
};
class NiAVObject : public NiObject {
public:
  virtual void UpdateControllers(NiUpdateData &arData);
  virtual void PerformOp(PerformOpFunc &arOperation);
  virtual void AttachProperty(NiAlphaProperty *__formal);
  virtual void SetDefaultMaterialNeedsUpdateFlag(bool __formal);
  virtual void unresolved_vfunc_44();
  virtual void SetAppCulled(bool bAppCulled);
  virtual NiAVObject *GetObjectByName(BSFixedString const &kName);
  virtual void SetSelectiveUpdateFlags(bool &bSelectiveUpdate,
                                       bool bSelectiveUpdateTransforms,
                                       bool &bRigid);
  virtual void UpdateDownwardPass(NiUpdateData &arData, unsigned int uFlags);
  virtual void UpdateSelectedDownwardPass(NiUpdateData &arData,
                                          unsigned int uFlags);
  virtual void UpdateRigidDownwardPass(NiUpdateData &arData,
                                       unsigned int uFlags);
  virtual void UpdateWorldBound();
  virtual void UpdateWorldData(NiUpdateData *apData);
  virtual void UpdateTransformAndBounds(NiUpdateData &arData);
  virtual void UpdateTransforms(NiUpdateData &arData);
  virtual void PreAttachUpdate(NiNode *pEventualParent, NiUpdateData &arData);
  virtual void PostAttachUpdate();
  virtual void OnVisible(NiCullingProcess &__formal);
  BSFixedString m_kName;
  NiTimeController *m_spControllers;
  NiExtraDataContainer *pExtra;
  NiNode *m_pkParent;
  NiTransform m_kLocal, m_kWorld;
  char m_kWorldBound[16];
  NiTransform m_kPreviousWorld;
  NiCollisionObject* m_spCollisionObject;
  unsigned long long m_uFlags, uiUserData;
  void Update(NiUpdateData &);
};
class NiNode : public NiAVObject {
public:
  virtual void AttachChild(NiAVObject *child, bool firstAvail);
};
template <class T> class NiPointer {
public:
  T *m_pObject;
  NiPointer() : m_pObject(0) {}
  ~NiPointer() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  operator T *() const { return m_pObject; }
  T *operator->() const { return m_pObject; }
  NiPointer &operator=(T *object) {
    T *old = m_pObject;
    if (old != object) {
      if (object)
        object->IncRefCount();
      m_pObject = object;
      if (old)
        old->DecRefCount();
    }
    return *this;
  }
};
class TESModel : public BaseFormComponent {
public:
  virtual const char *GetModel() const;
};
class TESBoundObject : public TESForm {
  char boundObjectData[0x68 - sizeof(TESForm)];
};
class TESFullName : public BaseFormComponent {
  void *fullName;
};
class BGSProjectile : public TESBoundObject,
                      public TESFullName,
                      public TESModel {};
namespace BSResource {
enum ErrorCode {};
}
namespace BSModelDB {
struct DBTraits {
  struct ArgsType {
    unsigned eLODFadeMult, uiLoadLevel;
    bool bPrepareAfterLoad : 1, bFaceGenModel : 1, bUseErrorMarker : 1,
        bPerformProcess : 1, bCreateFadeNode : 1, bLoadTextures : 1;
    ArgsType()
        : eLODFadeMult(0), uiLoadLevel(0), bPrepareAfterLoad(true),
          bFaceGenModel(false), bUseErrorMarker(true), bPerformProcess(true),
          bCreateFadeNode(false), bLoadTextures(true) {}
  };
};
BSResource::ErrorCode Demand(const char *, NiPointer<NiNode> &,
                             const DBTraits::ArgsType &);
} // namespace BSModelDB
class TESObjectREFR {
public:
  static bool HasAddonFlags(NiNode *);
  static void DetachAddonNodes(NiNode *);
};
class bhkWorld {
public:
  static bool RemoveObjects(NiAVObject *, bool, bool);
};
namespace bhkUtilFunctions {
void RemoveHavokFromSceneGraph(NiAVObject *);
}
class bhkNPCollisionObject : public NiObject {
public:
  NiAVObject *m_pkSceneObject;
};
bhkNPCollisionObject *GetCollisionObjectByIndexInSceneGraph(NiAVObject *, int,
                                                            bool, bool, bool);
class ExtraAttachedArrows3D {
public:
  class DataItem {
  public:
    NiPointer<NiAVObject> spArrow3D;
    unsigned long long uiTimeStamp;
    BGSProjectile *pSource;
    void Clear();
    void FinishLoadGame(NiAVObject *ap3DRoot) throw();
  };
};
// src: PC_PDB_2019 0x1400c21f0
void ExtraAttachedArrows3D::DataItem::FinishLoadGame(
    NiAVObject *ap3DRoot) throw() {
  uiTimeStamp = GetTickCount64() - uiTimeStamp;
  if (!pSource || !spArrow3D)
    return;
  const unsigned short index =
      static_cast<unsigned short>(spArrow3D->uiUserData);
  NiMatrix3 rotate = spArrow3D->m_kLocal.m_Rotate;
  const NiPoint3 &position = spArrow3D->m_kLocal.m_Translate;
  NiPoint3 translate(position.x, position.y, position.z);
  float scale = spArrow3D->m_kLocal.m_fScale;
  NiPointer<NiNode> sploadedArrow3D;
  BSModelDB::Demand(pSource->GetModel(), sploadedArrow3D,
                    BSModelDB::DBTraits::ArgsType());
  NiObject *clone = sploadedArrow3D ? sploadedArrow3D->Clone() : 0;
  spArrow3D = clone ? clone->IsNode() : 0;
  if (spArrow3D) {
    if (TESObjectREFR::HasAddonFlags(spArrow3D->IsNode()))
      TESObjectREFR::DetachAddonNodes(spArrow3D->IsNode());
    bhkWorld::RemoveObjects(spArrow3D, true, false);
    bhkUtilFunctions::RemoveHavokFromSceneGraph(spArrow3D);
    spArrow3D->m_uFlags |= 0x400;
    bhkNPCollisionObject *collision = GetCollisionObjectByIndexInSceneGraph(
        ap3DRoot, index, true, true, true);
    NiNode *parent = collision && collision->m_pkSceneObject
                         ? collision->m_pkSceneObject->IsNode()
                         : 0;
    if (parent) {
      parent->AttachChild(spArrow3D, true);
      spArrow3D->m_kLocal.m_Translate = translate;
      spArrow3D->m_kLocal.m_Rotate = rotate;
      spArrow3D->m_kLocal.m_fScale = fabsf(scale);
      NiUpdateData data;
      spArrow3D->Update(data);
    } else
      Clear();
  }
}
