// Functions of game/ai/camera/PlayerCameraTransitionState in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <math.h>

// @f4 0x1412506c0  game/ai/camera/PlayerCameraTransitionState.cpp:65
struct NiPoint3 {
  float x, y, z;
  NiPoint3 &operator=(const NiPoint3 &o) {
    x = o.x;
    y = o.y;
    z = o.z;
    return *this;
  }
  NiPoint3() {}
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3 operator-(const NiPoint3 &p) const {
    return NiPoint3(x - p.x, y - p.y, z - p.z);
  }
  NiPoint3 operator+(const NiPoint3 &p) const {
    return NiPoint3(x + p.x, y + p.y, z + p.z);
  }
  NiPoint3 operator*(float s) const { return NiPoint3(x * s, y * s, z * s); }
  float Normalize() {
    float length = sqrtf(x * x + y * y + z * z);
    if (length > 1e-6f) {
      float scale = 1.0f / length;
      x *= scale;
      y *= scale;
      z *= scale;
    } else {
      x = 0;
      y = 0;
      z = 0;
    }
    return length;
  }
};
struct NiQuaternion {
  float w, x, y, z;
  void Slerp(float, const NiQuaternion &, const NiQuaternion &);
  void ToRotation(float (*)[4]) const;
};
class SceneNode {
public:
  virtual ~SceneNode();
  virtual void DeleteThis();
  long refCount;
  void DecRefCount() {
    long remaining = _InterlockedDecrement(&refCount);
    if (!remaining)
      DeleteThis();
  }
  char sceneState[0x30 - 12];
  float rotation[3][4];
  NiPoint3 translation;
};
struct CameraRoot {
  SceneNode *node;
  CameraRoot() : node(0) {}
  ~CameraRoot() {
    if (node)
      node->DecRefCount();
  }
};
struct BSTSmartPointerIntrusiveRefCount {};
template <class T, class Policy> class BSTSmartPointer {
public:
  T *ptr;
  BSTSmartPointer() : ptr(0) {}
  ~BSTSmartPointer() {
    T *old = ptr;
    if (old && !_InterlockedDecrement(&old->refCount))
      delete old;
  }
  void operator=(const BSTSmartPointer &other) {
    T *incoming = other.ptr;
    if (incoming != ptr) {
      T *old = ptr;
      if (incoming)
        _InterlockedIncrement(&incoming->refCount);
      ptr = incoming;
      if (old && !_InterlockedDecrement(&old->refCount))
        delete old;
    }
  }
};
class TESCameraState;
typedef BSTSmartPointer<TESCameraState, BSTSmartPointerIntrusiveRefCount>
    StatePtr;
class TESCameraState {
public:
  virtual ~TESCameraState();
  virtual void CameraMethod01();
  virtual void CameraMethod02();
  virtual void CameraMethod03();
  virtual void CameraMethod04();
  virtual void CameraMethod05();
  virtual void CameraMethod06();
  virtual void CameraMethod07();
  virtual void CameraMethod08();
  virtual void CameraMethod09();
  virtual void CameraMethod10();
  virtual void Update(StatePtr &);
  virtual void GetRotation(NiQuaternion &);
  virtual void GetTranslation(NiPoint3 &);
  void *eventState;
  long refCount;
  void *camera;
  unsigned stateID;
};
struct CameraUpdate {
  float time;
  void *controller, *request;
  unsigned flags;
  CameraUpdate() : time(0), controller(0), request(0), flags(0) {}
};
extern unsigned __int64 appTimer_uiLastTime;
bool TESCamera_GetCameraRoot(void *, CameraRoot &);
void ProcessForwardableRequest(void *, void *);
void TransitionState_CorrectQuaternion(NiQuaternion &, NiQuaternion &);
class PlayerCameraTransitionState : public TESCameraState {
  unsigned __int64 uiStartTime;
  unsigned uiDuration;
  StatePtr spStartState, spEndState;
  enum InterpolationType { Linear, SmoothStep };
  InterpolationType eInterpolation;
  bool bUpdateStartState, bUpdateEndState;

protected:
  virtual void Update(StatePtr &);
};

// src: PC_PDB_2019 0x1412506c0
void PlayerCameraTransitionState::Update(StatePtr &aspNextState) {
  CameraRoot spcameraRoot;
  float progress = 1.0f;
  if (uiDuration) {
    progress = float(appTimer_uiLastTime - uiStartTime) / float(uiDuration);
    if (progress > 1.0f)
      progress = 1.0f;
    else if (progress < 0.0f)
      progress = 0.0f;
    switch (eInterpolation) {
    case SmoothStep:
      progress = (3.0f - 2.0f * progress) * (progress * progress);
      break;
    default:
      break;
    }
  }
  if (TESCamera_GetCameraRoot(camera, spcameraRoot) && spStartState.ptr &&
      spEndState.ptr) {
    StatePtr spunused;
    if (bUpdateStartState)
      spStartState.ptr->Update(spunused);
    if (bUpdateEndState)
      spEndState.ptr->Update(spunused);
    NiQuaternion StartRotation, EndRotation, rot;
    NiPoint3 StartTranslation, EndTranslation;
    spStartState.ptr->GetRotation(StartRotation);
    spStartState.ptr->GetTranslation(StartTranslation);
    spEndState.ptr->GetRotation(EndRotation);
    spEndState.ptr->GetTranslation(EndTranslation);
    TransitionState_CorrectQuaternion(StartRotation, EndRotation);
    if (progress == 1.0f)
      rot = EndRotation;
    else
      rot.Slerp(progress, StartRotation, EndRotation);
    rot.ToRotation(spcameraRoot.node->rotation);
    NiPoint3 translation;
    if (progress == 1.0f)
      translation = EndTranslation;
    else {
      NiPoint3 delta = EndTranslation - StartTranslation;
      float distance = delta.Normalize();
      float step = distance * progress;
      translation = StartTranslation + delta * step;
    }
    spcameraRoot.node->translation = translation;
    CameraUpdate update;
    ProcessForwardableRequest(spcameraRoot.node, &update);
  }
  if (progress == 1.0f)
    aspNextState = spEndState;
}
