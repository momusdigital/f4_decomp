#include "NiRefObject.h"
#include "BSFixedString.h"
#include "NiPoint3.h"
#include <math.h>
class NiTimeController;
class NiAVObject;
class BSDynamicTriShape;
class BSFadeNode;
class BSGeometry;
class BSLines;
class BSMultiBoundNode;
class BSSegmentedTriShape;
class BSSubIndexTriShape;
class BSTriShape;
class NiAlphaProperty;
class NiCloningProcess;
class NiCollisionObject;
class NiControllerManager;
class NiCullingProcess;
class NiGeometry;
class NiLight;
class NiNode;
class NiObject;
class NiObjectGroup;
class NiObjectNET;
class NiParticleSystem;
class NiParticles;
class NiRTTI;
class NiStream;
class NiSwitchNode;
class NiTriBasedGeom;
class NiTriShape;
class NiTriStrips;
class NiUpdateData;
class PerformOpFunc;
class bhkNPCollisionObject;
struct bhkBlendCollisionObject;
struct bhkLimitedHingeConstraint;
struct bhkNiCollisionObject;
struct bhkRigidBody;
class NiRTTI {
public:
  const char *name;
  const NiRTTI *base;
};
class NiObject : public NiRefObject {
public:
  virtual NiRTTI const *GetRTTI() const;
  virtual NiNode const *IsNode() const;
  virtual NiNode *IsNode();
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
  virtual NiObject *CreateClone(NiCloningProcess &);
  virtual void LoadBinary(NiStream &);
  virtual void LinkObject(NiStream &);
  virtual bool RegisterStreamables(NiStream &stream);
  virtual void SaveBinary(NiStream &);
  virtual bool IsEqual(NiObject *pObject);
  virtual void ProcessClone(NiCloningProcess &kCloning);
  virtual void PostLinkObject(NiStream &);
  virtual bool StreamCanSkip();
  virtual const NiRTTI *GetStreamableRTTI() const;
  virtual unsigned GetBlockAllocationSize() const;
  virtual NiObjectGroup *GetGroup() const;
  virtual void SetGroup(NiObjectGroup *);
  virtual NiControllerManager *IsNiControllerManager();
  bool IsKindOf(const NiRTTI *type) const {
    for (const NiRTTI *p = GetRTTI(); p; p = p->base)
      if (p == type)
        return true;
    return false;
  }
};
class NiExtraDataContainer;
class NiObjectNET : public NiObject {
public:
  BSFixedString m_kName;
  NiTimeController *m_spControllers;
  NiExtraDataContainer* pExtra;
  void MoveExtraDataFrom(NiObjectNET &);
};
class NiTimeController : public NiObject {
public:
  virtual void Start(float fTime);
  virtual void Stop();
  virtual void unresolved_vfunc_42();
  virtual void SetTarget(NiObjectNET *pkTarget);
  char controllerState[0x30];
  NiTimeController *m_spNext;
};
class NiCollisionObject : public NiObject {
public:
  virtual void SetSceneGraphObject(NiAVObject *);
  NiAVObject *m_pkSceneObject;
};
template <class T> class NiPointer {
public:
  T *ptr;
  ~NiPointer() {
    if (ptr)
      ptr->DecRefCount();
  }
  void assign(T *p) {
    T *previous = ptr;
    if (previous != p) {
      if (p)
        p->IncRefCount();
      ptr = p;
      if (previous)
        previous->DecRefCount();
    }
  }
};
struct NiMatrix3 {
  struct __declspec(align(16)) NiPoint4 {
    float x, y, z, w;
    void Set(float sx, float sy, float sz, float sw) {
      x = sx;
      y = sy;
      z = sz;
      w = sw;
    }
    NiPoint4 &operator=(const NiPoint4 &r) {
      Set(r.x, r.y, r.z, r.w);
      return *this;
    }
  };
  NiPoint4 row[3];
};
struct NiTransform {
  NiMatrix3 rotate;
  NiPoint3 translate;
  float scale;
};
class NiAVObject : public NiObjectNET {
public:
  virtual void UpdateControllers(NiUpdateData &arData);
  virtual void PerformOp(PerformOpFunc &arOperation);
  virtual void AttachProperty(NiAlphaProperty *);
  virtual void SetDefaultMaterialNeedsUpdateFlag(bool);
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
  virtual void OnVisible(NiCullingProcess &);
  NiNode *m_pkParent;
  NiTransform m_kLocal, m_kWorld;
  char worldBound[16];
  NiTransform m_kPreviousWorld;
  NiPointer<NiCollisionObject> m_spCollisionObject;
  char flagsAndLOD[24];
  void SetCollisionObject(NiCollisionObject *collision) {
    m_spCollisionObject.assign(collision);
    if (m_spCollisionObject.ptr &&
        m_spCollisionObject.ptr->m_pkSceneObject != this)
      m_spCollisionObject.ptr->SetSceneGraphObject(this);
  }
};
class NiNode : public NiAVObject {
public:
  NiNode(unsigned);
  virtual void UpdateWorldBound();
  virtual void AttachChild(NiAVObject *pkChild, bool bFirstAvail);
  virtual void InsertChildAt(unsigned int i, NiAVObject *pkChild);
  virtual void DetachChild(NiAVObject *pkChild,
                           NiPointer<NiAVObject> &aspAVObject);
  struct Children {
    void *vptr;
    NiAVObject **data;
    unsigned short capacity, size;
  } m_kChildren;
};
class BSNiNode : public NiNode {
public:
  BSNiNode(NiNode *, bool) throw();
  static void SetNewName(NiNode *, const char *);
};
#define SetNodeName NiObjectNET_SetName
extern void SetNodeName(NiObjectNET *, BSFixedString &&);
namespace BSNiNodeUtils {
void ReparentSkinInstances(NiNode *, NiNode *);
}
extern const NiRTTI NiBillboardNode_ms_RTTI;

// src: PC_PDB_2019 0x141cd4740
BSNiNode::BSNiNode(NiNode *apNode, bool abKeepChildren) throw() : NiNode(0) {
  NiNode *parent = apNode->m_pkParent;
  SetNodeName(this, static_cast<BSFixedString &&>(apNode->m_kName));
  if (abKeepChildren &&
      (apNode->m_spControllers || apNode->IsKindOf(&NiBillboardNode_ms_RTTI))) {
    SetNewName(apNode, "Anim");
    NiNode::AttachChild(apNode, true);
  } else {
    for (NiTimeController *ctrl = apNode->m_spControllers; ctrl;) {
      NiTimeController *next = ctrl->m_spNext;
      if (ctrl->IsNiControllerManager())
        ctrl->NiTimeController::SetTarget(this);
      else
        ctrl->SetTarget(this);
      ctrl = next;
    }
    SetCollisionObject(apNode->m_spCollisionObject.ptr);
    apNode->SetCollisionObject(0);
    for (unsigned i = 0; i < apNode->m_kChildren.size; ++i) {
      NiAVObject *child = apNode->m_kChildren.data[i];
      if (child)
        NiNode::AttachChild(child, true);
    }
    m_kLocal.translate = apNode->m_kLocal.translate;
    m_kLocal.rotate = apNode->m_kLocal.rotate;
    m_kLocal.scale = fabsf(apNode->m_kLocal.scale);
    MoveExtraDataFrom(*apNode);
    if (parent) {
      NiPointer<NiAVObject> spDetachedChild;
      spDetachedChild.ptr = 0;
      parent->DetachChild(apNode, spDetachedChild);
    }
    BSNiNodeUtils::ReparentSkinInstances(this, this);
  }
  if (parent)
    parent->AttachChild(this, true);
  NiNode::UpdateWorldBound();
}
