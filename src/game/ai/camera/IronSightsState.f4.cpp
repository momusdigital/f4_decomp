// Functions of game/ai/camera/IronSightsState in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include <intrin.h>
#include "NiPointer.h"
#include "types/NiCamera.h"

// @f4 0x141248500  game/ai/camera/IronSightsState.cpp:29
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace ns_IronSightsState_Update {
#define NIPOINT3COPY_SPECIAL_MEMBERS

class __declspec(align(16)) NiPoint4 {
public:
  float x, y, z, w;
  NiPoint4 &operator=(const NiPoint4 &r) {
    x = r.x;
    y = r.y;
    z = r.z;
    w = r.w;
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
  void SetCol(unsigned index, float x, float y, float z) {
    m_pEntry[index].Set(x, y, z, 0.0f);
  }
};
class NiQuaternion {
public:
  float m_fW, m_fX, m_fY, m_fZ;
  void ToRotation(NiMatrix3 &rot) const;
};

class NiUpdateData {
public:
  NiUpdateData()
      : fTime(0), pCamera(0), uiFlags(0), uiRenderObjects(0),
        uiFadeNodeDepth(0) {}
  float fTime;
  NiCamera* pCamera;
  unsigned uiFlags, uiRenderObjects, uiFadeNodeDepth;
};
struct NiTransform {
  NiMatrix3 m_Rotate;
  NiPoint3 m_Translate;
  float m_fScale;
};
class NiNode;
class NiAVObject : public NiRefObject {
public:
  unsigned char pad_0010[0x18];
  NiNode *m_pkParent;
  NiTransform m_kLocal, m_kWorld;
  void SetTranslate(const NiPoint3 &pt) { m_kLocal.m_Translate = pt; }
  void SetRotate(const NiMatrix3 &rot) { m_kLocal.m_Rotate = rot; }
  void Update(NiUpdateData &arData);
};
class NiNode : public NiAVObject {};
class TESCamera {
public:
  bool GetCameraRoot(NiPointer<NiNode> &aspRoot);
};
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class R> class BSTSmartPointer;
class TESCameraState {
public:
  virtual ~TESCameraState();
  virtual void ShouldHandleEvent();
  virtual void Slot02();
  virtual void Slot03();
  virtual void Slot04();
  virtual void Slot05();
  virtual void Slot06();
  virtual void Slot07();
  virtual void Slot08();
  virtual void Begin();
  virtual void End();
  virtual void
  Update(BSTSmartPointer<TESCameraState, BSTSmartPointerIntrusiveRefCount> &);
  virtual void GetRotation(NiQuaternion &aRotation) const;
  virtual void GetTranslation(NiPoint3 &arTranslation) const;
  char inputUser[8];
  unsigned uiRefCount;
  TESCamera *pCamera;
  unsigned uiId;
};

class IronSightsState : public TESCameraState {
public:
  NiAVObject *pCameraObject;
  virtual void
  Update(BSTSmartPointer<TESCameraState, BSTSmartPointerIntrusiveRefCount> &);
};

// src: PC_PDB_2019 0x141248500
void IronSightsState::Update(
    BSTSmartPointer<TESCameraState, BSTSmartPointerIntrusiveRefCount> &) {
  NiPoint3 newPosition;
  GetTranslation(newPosition);
  NiQuaternion newRotation;
  GetRotation(newRotation);
  NiPointer<NiNode> spcameraRoot;
  if (pCamera->GetCameraRoot(spcameraRoot)) {
    NiMatrix3 rot;
    newRotation.ToRotation(rot);
    spcameraRoot->SetRotate(rot);
    spcameraRoot->SetTranslate(newPosition);
    NiUpdateData update;
    spcameraRoot->Update(update);
  }
}

// @f4-second-body 0x1401a27b0
void NiQuaternion::ToRotation(NiMatrix3 &rot) const {
  float tx = 2.0f * m_fX;
  float ty = 2.0f * m_fY;
  float tz = 2.0f * m_fZ;
  float twx = tx * m_fW;
  float twy = ty * m_fW;
  float twz = tz * m_fW;
  float txx = tx * m_fX;
  float txy = ty * m_fX;
  float txz = tz * m_fX;
  float tyy = ty * m_fY;
  float tyz = tz * m_fY;
  float tzz = tz * m_fZ;

  rot.SetCol(0, 1.0f - (tyy + tzz), txy + twz, txz - twy);
  rot.SetCol(1, txy - twz, 1.0f - (txx + tzz), tyz + twx);
  rot.SetCol(2, txz + twy, tyz - twx, 1.0f - (txx + tyy));
}
}   // namespace ns_IronSightsState_Update
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
