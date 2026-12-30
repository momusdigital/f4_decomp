// Functions of bspathfinding/PathFollowerStatePlayIdle in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include <xmmintrin.h>
#include <intrin.h>
#include "shared/IPathFollowerState.h"
#include "shared/IMovementPlayIdleResult.h"
#include "types/BSPathingSolution.h"
#include "IMovementState.h"

// @f4 0x142567c00  bspathfinding/PathFollowerStatePlayIdle.cpp:80
class NiMatrix3 {
public:
  __declspec(align(16)) float entry[3][4];
};

extern const float real_3f800000;

class NiTransform {
public:
  NiMatrix3 m_Rotate;
  NiPoint3 m_Translate;
  float m_fScale;
  NiTransform() : m_fScale(real_3f800000) {}
};

class MovementCorrection {
public:
  bool SetTargetLocation(const NiPoint3 &arTargetLocation);
};

class PathIdleData {
public:
  unsigned int uiRefCount;
  MovementCorrection correction;
  char pad[0x98];
  __declspec(align(16)) float animEndPoint[4];
  char pad2[0xc0];
  char idleInfo[8];
  unsigned int uiIdleID;
};


template <class T> struct BSTSmartPointerIntrusiveRefCount {
  static void Release(T *apPtr);
};

template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount<T> >
class BSTSmartPointer {
public:
  T *pPtr;
  BSTSmartPointer &operator=(const BSTSmartPointer &arRHS) {
    T *pNew = arRHS.pPtr;
    T *pOld = pPtr;
    if (pNew != pOld) {
      if (pNew)
        _InterlockedIncrement((long *)&pNew->uiRefCount);
      pPtr = pNew;
      RefCount::Release(pOld);
    }
    return *this;
  }
  void reset() {
    if (pPtr) {
      T *pOld = pPtr;
      pPtr = 0;
      RefCount::Release(pOld);
    }
  }
};


class IMovementSelectIdle {
public:
  virtual void vf0();
  virtual void SelectIdle();
  virtual void RetrieveIdleData();
  virtual void PlayIdle(unsigned int auiIdleID, const void *apIdleInfo, MovementCorrection *apCorrection,
                        const BSTSmartPointer<IMovementPlayIdleResult> &aspIdleResult);
  virtual void StopIdle();
  virtual void StartIdle();
};

class IMovementControllerRegisterInterface {
public:
  virtual void vf0();
  virtual void RegisterInterface();
  virtual void vf2();
  virtual IMovementSelectIdle *QueryInterface(const void *apType);
};

extern const char IMovementSelectIdle_TypeString[];

struct BSPathingRequest {
  char pad[0x83];
  unsigned char Goal_Location_uiClientData;
};

struct PathFollowerStateUpdateData {
  char pad[0x20];
  BSPathingRequest *pRequest;
  BSPathingSolution* pPath;
  IMovementState *pState;
  IMovementControllerRegisterInterface *pContext;
};

class PathFollowerStatePlayIdle : public IPathFollowerState {
public:
  enum STATE { STATE_0, STATE_PLAYING, STATE_DONE, STATE_3, STATE_STARTING };
  BSTSmartPointer<PathIdleData> spIdleData;
  STATE eState;
  void Init(const PathFollowerStateUpdateData &arData, const BSTSmartPointer<PathIdleData> &aspIdleData,
            const NiPoint3 &arGoalLocation, float afGoalRadius,
            const BSTSmartPointer<IMovementPlayIdleResult> &aspIdleResult);
};

// src: PC_PDB_2019 0x142567c00
void PathFollowerStatePlayIdle::Init(const PathFollowerStateUpdateData &arData,
                                     const BSTSmartPointer<PathIdleData> &aspIdleData,
                                     const NiPoint3 &arGoalLocation, float afGoalRadius,
                                     const BSTSmartPointer<IMovementPlayIdleResult> &aspIdleResult) {
  spIdleData = aspIdleData;
  IMovementSelectIdle *pPlayIdle = arData.pContext ? arData.pContext->QueryInterface(IMovementSelectIdle_TypeString) : 0;
  if (pPlayIdle && spIdleData.pPtr) {
    if ((arData.pRequest->Goal_Location_uiClientData & 3) == 1 && afGoalRadius > 0.0f) {
      NiTransform actorXForm;
      arData.pState->GetCCTransform(actorXForm);
      __m128 point = _mm_load_ps(spIdleData.pPtr->animEndPoint);
      __m128 translate = _mm_load_ps(&actorXForm.m_Translate.x);
      __m128 rotated = _mm_add_ps(
          _mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(point, point, 0x55), _mm_load_ps(actorXForm.m_Rotate.entry[1])),
                     _mm_mul_ps(_mm_shuffle_ps(point, point, 0), _mm_load_ps(actorXForm.m_Rotate.entry[0]))),
          _mm_mul_ps(_mm_shuffle_ps(point, point, 0xaa), _mm_load_ps(actorXForm.m_Rotate.entry[2])));
      __m128 world = _mm_add_ps(_mm_mul_ps(rotated, _mm_shuffle_ps(translate, translate, 0xff)), translate);
      NiPoint3 untweenedAnimEndPoint;
      untweenedAnimEndPoint.x = _mm_cvtss_f32(world);
      untweenedAnimEndPoint.y = _mm_cvtss_f32(_mm_shuffle_ps(world, world, 0x55));
      untweenedAnimEndPoint.z = _mm_cvtss_f32(_mm_shuffle_ps(world, world, 0xaa));
      float fDX = untweenedAnimEndPoint.x - arGoalLocation.x;
      float fDY = untweenedAnimEndPoint.y - arGoalLocation.y;
      if (fDX * fDX + fDY * fDY < afGoalRadius * afGoalRadius)
        spIdleData.pPtr->correction.SetTargetLocation(untweenedAnimEndPoint);
    }
    eState = STATE_STARTING;
    pPlayIdle->StartIdle();
    PathIdleData *pIdle = spIdleData.pPtr;
    pPlayIdle->PlayIdle(pIdle->uiIdleID, pIdle->idleInfo, &pIdle->correction, aspIdleResult);
    if (eState == STATE_STARTING)
      eState = STATE_PLAYING;
  } else {
    spIdleData.reset();
    eState = STATE_DONE;
  }
}
