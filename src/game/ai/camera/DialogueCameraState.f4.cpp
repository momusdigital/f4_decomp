// Functions of game/ai/camera/DialogueCameraState in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include <intrin.h>
#include "Setting.h"
#include "NiPointer.h"
#include "types/NiCamera.h"
#include "types/BGSCameraShot.h"

// @f4 0x14083bbb0  game/ai/camera/DialogueCameraState.cpp:670
namespace ns_DialogueCameraState_UpdateCamera {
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
  void ToRotation(NiMatrix3 &rot) const throw();
};

class NiUpdateData {
public:
  NiUpdateData() throw()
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
class NiAVObject : public NiRefObject {
public:
  char sceneData[0x20];
  NiTransform m_kLocal, m_kWorld;
  void SetTranslate(const NiPoint3 &pt) {
    m_kLocal.m_Translate.x = pt.x;
    m_kLocal.m_Translate.y = pt.y;
    m_kLocal.m_Translate.z = pt.z;
  }
  void SetRotate(const NiMatrix3 &rot) { m_kLocal.m_Rotate = rot; }
  void Update(NiUpdateData &arData) throw();
};
class NiNode : public NiAVObject {};
class TESCamera {
public:
  bool GetCameraRoot(NiPointer<NiNode> &aspRoot) throw();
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
  virtual void GetRotation(NiQuaternion &aRotation) const throw();
  virtual void GetTranslation(NiPoint3 &arTranslation) const throw();
  char inputUser[8];
  unsigned uiRefCount;
  TESCamera *pCamera;
  unsigned uiId;
};

class TESObjectREFR : public TESForm {
public:
  char refData[0xd0 - sizeof(TESForm)];
  NiPoint3 location;
  static TESObjectREFR *FindReferenceFor3D(NiAVObject *) throw();
};
class Actor : public TESObjectREFR {
public:
  float GetEyeLevel() const throw();
};
class PlayerCamera : public TESCamera {
public:
  bool ApplyCameraCaster(const NiPoint3 &, NiPoint3 &, Actor *&,
                         NiPoint3 *) throw();
  void CollideAndFadeOutActor(NiPoint3 &, Actor *&, bool) throw();
  NiQuaternion ApplyCameraShake(const NiQuaternion &) throw();
};
extern NiAVObject *BGSCameraShot_GetLocationNode(const BGSCameraShot *) throw();
class DialogueCameraState : public TESCameraState {
  char thirdPersonData[0x148 - sizeof(TESCameraState)];
  BGSCameraShot *pCamera;
  char dialogueParticipants[0x1a0 - 0x150];
  TESObjectREFR *spDialogueEventCamRef;
  char dialogueSettings[0x200 - 0x1a8];
  NiPoint3 CamTranslation;

protected:
  void UpdateCamera();
};
inline void CopyPoint(NiPoint3 &dest, const NiPoint3 &src) {
  dest.x = src.x;
  dest.y = src.y;
  dest.z = src.z;
}
// src: PC_PDB_2019 0x14083bbb0
void DialogueCameraState::UpdateCamera() {
  if (!pCamera)
    return;
  NiPoint3 translation;
  GetTranslation(translation);
  NiPointer<NiNode> spcameraRoot;
  NiQuaternion newRotation;
  if (TESCameraState::pCamera->GetCameraRoot(spcameraRoot)) {
    if (!spDialogueEventCamRef) {
      NiPoint3 casterOrigin;
      CopyPoint(casterOrigin, translation);
      if (pCamera) {
        NiAVObject *target = BGSCameraShot_GetLocationNode(pCamera);
        if (target) {
          TESObjectREFR *ref = TESObjectREFR::FindReferenceFor3D(target);
          if (ref) {
            Actor *actor = ref->cFormType == 65 ? static_cast<Actor *>(ref) : 0;
            if (actor) {
              CopyPoint(casterOrigin, ref->location);
              casterOrigin.z += actor->GetEyeLevel();
            } else {
              CopyPoint(casterOrigin, target->m_kWorld.m_Translate);
            }
            Actor *pcollideActor;
            if (static_cast<PlayerCamera *>(TESCameraState::pCamera)
                    ->ApplyCameraCaster(casterOrigin, translation,
                                        pcollideActor, 0))
              CopyPoint(CamTranslation, translation);
            static_cast<PlayerCamera *>(TESCameraState::pCamera)
                ->CollideAndFadeOutActor(translation, pcollideActor, false);
          }
        }
      }
    }
    GetRotation(newRotation);
    newRotation = static_cast<PlayerCamera *>(TESCameraState::pCamera)
                      ->ApplyCameraShake(newRotation);
    NiMatrix3 rot;
    newRotation.ToRotation(rot);
    spcameraRoot->SetRotate(rot);
  } else {
    GetRotation(newRotation);
  }
  spcameraRoot->SetTranslate(translation);
  NiUpdateData update;
  spcameraRoot->Update(update);
}

// @f4-second-body 0x1401a27b0
void NiQuaternion::ToRotation(NiMatrix3 &rot) const throw() {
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
}   // namespace ns_DialogueCameraState_UpdateCamera

// @f4 0x142a6ec80  game/ai/camera/DialogueCameraState.cpp:71
namespace ns_init_bDialgoueCameraPlayShootCameras {
// src: PC_PDB_2019 0x142a6ec80: bDialgoueCameraPlayShootCameras. One definition, two functions: its dynamic initializer 0x142a6ec80 and its atexit
// destructor 0x142bc3af0.
SettingT<INISettingCollection> bDialgoueCameraPlayShootCameras("bDialogueCaemraPlayerShootCameras:Dialogue", false);
}   // namespace ns_init_bDialgoueCameraPlayShootCameras

// @f4 0x142a6ece0  game/ai/camera/DialogueCameraState.cpp:68
// src: PC_PDB_2019 0x142a6ece0: bDialogueCameraPlayerTooClose2ndWay. One definition, two functions: its dynamic initializer 0x142a6ece0 and its atexit
// destructor 0x142bc3b30.
SettingT<INISettingCollection> bDialogueCameraPlayerTooClose2ndWay("bDialogueCameraPlayerTooClose2ndWay:Dialogue", true);

// @f4 0x142a6ed40  game/ai/camera/DialogueCameraState.cpp:56
namespace ns_init_bDialogueCameraSkipNPCtoNPCCamera {
// src: PC_PDB_2019 0x142a6ed40: bDialogueCameraSkipNPCtoNPCCamera. One definition, two functions: its dynamic initializer 0x142a6ed40 and its atexit
// destructor 0x142bc3b70.
SettingT<INISettingCollection> bDialogueCameraSkipNPCtoNPCCamera("bDialogueCameraSkipNPCtoNPCCamera:Dialogue", false);
}   // namespace ns_init_bDialogueCameraSkipNPCtoNPCCamera

// @f4 0x142a6eda0  game/ai/camera/DialogueCameraState.cpp:55
// src: PC_PDB_2019 0x142a6eda0: bDialogueCameraSkipShortLineResetTimer. One definition, two functions: its dynamic initializer 0x142a6eda0 and its atexit
// destructor 0x142bc3bb0.
SettingT<INISettingCollection> bDialogueCameraSkipShortLineResetTimer("bDialogueCameraSkipShortLineResetTimer:Dialogue", false);

// @f4 0x142a6f0c0  game/ai/camera/DialogueCameraState.cpp:61
namespace ns_init_fDialogueCameraPlayerControlsDelay {
// src: PC_PDB_2019 0x142a6f0c0: fDialogueCameraPlayerControlsDelay. One definition, two functions: its dynamic initializer 0x142a6f0c0 and its atexit
// destructor 0x142bc3d70.
SettingT<INISettingCollection> fDialogueCameraPlayerControlsDelay("fDialogueCameraPlayerControlsDelay:Dialogue", 0.13333334f);
}   // namespace ns_init_fDialogueCameraPlayerControlsDelay

// @f4 0x142bc3af0
// src: PC_PDB_2019 0x142a6ec80: bDialgoueCameraPlayShootCameras. One definition, two functions: its dynamic initializer 0x142a6ec80 and its atexit
// destructor 0x142bc3af0.
SettingT<INISettingCollection> bDialgoueCameraPlayShootCameras("bDialogueCaemraPlayerShootCameras:Dialogue", false);

// @f4 0x142bc3b30
namespace ns_atexit_bDialogueCameraPlayerTooClose2ndWay {
// src: PC_PDB_2019 0x142a6ece0: bDialogueCameraPlayerTooClose2ndWay. One definition, two functions: its dynamic initializer 0x142a6ece0 and its atexit
// destructor 0x142bc3b30.
SettingT<INISettingCollection> bDialogueCameraPlayerTooClose2ndWay("bDialogueCameraPlayerTooClose2ndWay:Dialogue", true);
}   // namespace ns_atexit_bDialogueCameraPlayerTooClose2ndWay

// @f4 0x142bc3b70
// src: PC_PDB_2019 0x142a6ed40: bDialogueCameraSkipNPCtoNPCCamera. One definition, two functions: its dynamic initializer 0x142a6ed40 and its atexit
// destructor 0x142bc3b70.
SettingT<INISettingCollection> bDialogueCameraSkipNPCtoNPCCamera("bDialogueCameraSkipNPCtoNPCCamera:Dialogue", false);

// @f4 0x142bc3bb0
namespace ns_atexit_bDialogueCameraSkipShortLineResetTimer {
// src: PC_PDB_2019 0x142a6eda0: bDialogueCameraSkipShortLineResetTimer. One definition, two functions: its dynamic initializer 0x142a6eda0 and its atexit
// destructor 0x142bc3bb0.
SettingT<INISettingCollection> bDialogueCameraSkipShortLineResetTimer("bDialogueCameraSkipShortLineResetTimer:Dialogue", false);
}   // namespace ns_atexit_bDialogueCameraSkipShortLineResetTimer

// @f4 0x142bc3bf0
// src: PC_PDB_2019 0x142a6ee20: fDialogueCameraCutVoiceLength. One definition, two functions: its dynamic initializer 0x142a6ee20 and its atexit
// destructor 0x142bc3bf0.
SettingT<INISettingCollection> fDialogueCameraCutVoiceLength("fDialogueCameraCutVoiceLength:Dialogue", 1.2f);

// @f4 0x142bc3c30
// src: PC_PDB_2019 0x142a6ee90: fDialogueCameraLeftThumbstickExit. One definition, two functions: its dynamic initializer 0x142a6ee90 and its atexit
// destructor 0x142bc3c30.
SettingT<INISettingCollection> fDialogueCameraLeftThumbstickExit("fDialogueCameraLeftThumbstickExit:Dialogue", 0.5f);

// @f4 0x142bc3c70
// src: PC_PDB_2019 0x142a6ef00: fDialogueCameraMouseMoveExit. One definition, two functions: its dynamic initializer 0x142a6ef00 and its atexit
// destructor 0x142bc3c70.
SettingT<INISettingCollection> fDialogueCameraMouseMoveExit("fDialogueCameraMouseMoveExit:Dialogue", 80.0f);

// @f4 0x142bc3cb0
// src: PC_PDB_2019 0x142a6ef70: fDialogueCameraNextSceneDelay. One definition, two functions: its dynamic initializer 0x142a6ef70 and its atexit
// destructor 0x142bc3cb0.
SettingT<INISettingCollection> fDialogueCameraNextSceneDelay("fDialogueCameraNextSceneDelay:Dialogue", 0.75f);

// @f4 0x142bc3cf0
// src: PC_PDB_2019 0x142a6efe0: fDialogueCameraOffscreenBorder. One definition, two functions: its dynamic initializer 0x142a6efe0 and its atexit
// destructor 0x142bc3cf0.
SettingT<INISettingCollection> fDialogueCameraOffscreenBorder("fDialogueCameraOffscreenBorder:Dialogue", 0.1f);

// @f4 0x142bc3d30
// src: PC_PDB_2019 0x142a6f050: fDialogueCameraOffscreenSpring. One definition, two functions: its dynamic initializer 0x142a6f050 and its atexit
// destructor 0x142bc3d30.
SettingT<INISettingCollection> fDialogueCameraOffscreenSpring("fDialogueCameraOffscreenSpring:Dialogue", 1.0f);

// @f4 0x142bc3d70
// src: PC_PDB_2019 0x142a6f0c0: fDialogueCameraPlayerControlsDelay. One definition, two functions: its dynamic initializer 0x142a6f0c0 and its atexit
// destructor 0x142bc3d70.
SettingT<INISettingCollection> fDialogueCameraPlayerControlsDelay("fDialogueCameraPlayerControlsDelay:Dialogue", 0.13333334f);

// @f4 0x142bc3db0
namespace ns_atexit_fDialogueCameraPlayerControlsRightStickTimer {
// src: PC_PDB_2019 0x142a6f130: fDialogueCameraPlayerControlsRightStickTimer. One definition, two functions: its dynamic initializer 0x142a6f130 and its atexit
// destructor 0x142bc3db0.
SettingT<INISettingCollection> fDialogueCameraPlayerControlsRightStickTimer("fDialogueCameraPlayerControlsRightStickTimer:Dialogue", 1.5f);
}   // namespace ns_atexit_fDialogueCameraPlayerControlsRightStickTimer

// @f4 0x142bc3df0
// src: PC_PDB_2019 0x142a6f1a0: fDialogueCameraPlayerControlsTimer. One definition, two functions: its dynamic initializer 0x142a6f1a0 and its atexit
// destructor 0x142bc3df0.
SettingT<INISettingCollection> fDialogueCameraPlayerControlsTimer("fDialogueCameraPlayerControlsTimer:Dialogue", 0.6f);

// @f4 0x142bc3e30
// src: PC_PDB_2019 0x142a6f210: fDialogueCameraPlayerDesiredDist2ndWay. One definition, two functions: its dynamic initializer 0x142a6f210 and its atexit
// destructor 0x142bc3e30.
SettingT<INISettingCollection> fDialogueCameraPlayerDesiredDist2ndWay("fDialogueCameraPlayerDesiredDist2ndWay:Dialogue", 50.0f);

// @f4 0x142bc3e70
// src: PC_PDB_2019 0x142a6f280: fDialogueCameraPlayerDesiredDist. One definition, two functions: its dynamic initializer 0x142a6f280 and its atexit
// destructor 0x142bc3e70.
SettingT<INISettingCollection> fDialogueCameraPlayerDesiredDist("fDialogueCameraPlayerDesiredDist:Dialogue", 80.0f);

// @f4 0x142bc3eb0
// src: PC_PDB_2019 0x142a6f2f0: fDialogueCameraPlayerForceResponseDelay. One definition, two functions: its dynamic initializer 0x142a6f2f0 and its atexit
// destructor 0x142bc3eb0.
SettingT<INISettingCollection> fDialogueCameraPlayerForceResponseDelay("fDialogueCameraPlayerForceResponseDelay:Dialogue", 1.0f);

// @f4 0x142bc3ef0
// src: PC_PDB_2019 0x142a6f360: fDialogueCameraPlayerPosDeltaExit. One definition, two functions: its dynamic initializer 0x142a6f360 and its atexit
// destructor 0x142bc3ef0.
SettingT<INISettingCollection> fDialogueCameraPlayerPosDeltaExit("fDialogueCameraPlayerPosDeltaExit:Dialogue", 60.0f);

// @f4 0x142bc3f30
// src: PC_PDB_2019 0x142a6f3d0: fDialogueCameraPlayerRotBlendOutTime. One definition, two functions: its dynamic initializer 0x142a6f3d0 and its atexit
// destructor 0x142bc3f30.
SettingT<INISettingCollection> fDialogueCameraPlayerRotBlendOutTime("fDialogueCameraPlayerRotBlendOutTime:Dialogue", 70.0f);

// @f4 0x142bc3f70
// src: PC_PDB_2019 0x142a6f440: fDialogueCameraPlayerRotDeltaExit. One definition, two functions: its dynamic initializer 0x142a6f440 and its atexit
// destructor 0x142bc3f70.
SettingT<INISettingCollection> fDialogueCameraPlayerRotDeltaExit("fDialogueCameraPlayerRotDeltaExit:Dialogue", 8.0f);

// @f4 0x142bc3fb0
namespace ns_atexit_fDialogueCameraPlayerTooCloseDist {
// src: PC_PDB_2019 0x142a6f4b0: fDialogueCameraPlayerTooCloseDist. One definition, two functions: its dynamic initializer 0x142a6f4b0 and its atexit
// destructor 0x142bc3fb0.
SettingT<INISettingCollection> fDialogueCameraPlayerTooCloseDist("fDialogueCameraPlayerTooCloseDist:Dialogue", 65.0f);
}   // namespace ns_atexit_fDialogueCameraPlayerTooCloseDist

// @f4 0x142bc3ff0
// src: PC_PDB_2019 0x142a6f520: fDialogueCameraSkipShortLineCameraTimer. One definition, two functions: its dynamic initializer 0x142a6f520 and its atexit
// destructor 0x142bc3ff0.
SettingT<INISettingCollection> fDialogueCameraSkipShortLineCameraTimer("fDialogueCameraSkipShortLineCameraTimer:Dialogue", 7.0f);
