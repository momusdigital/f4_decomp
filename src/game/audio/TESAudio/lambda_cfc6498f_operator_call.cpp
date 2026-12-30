#include "BSSoundHandle.h"
#include "BSPointerHandle.h"
#include "MemoryManager.h"
#include "TESObjectREFR.h"
#include "shared/BSAudio.h"
#include "shared/BSAudioManager.h"
#include "shared/BSISoundDescriptor.h"
#include "NiPoint3.h"
#include "NiPoint3A.h"
#include "shared/HandleManager.h"
#include "types/BGSSoundDescriptorForm.h"
#include "enums/BSContainer.h"
extern bool BSSoundHandle_IsPaused(BSSoundHandle const *self);
extern bool BSSoundHandle_Release(BSSoundHandle *self, bool abImmediate);
extern class BSAudio &BSAudioManager_QInstance();
extern float BSAudioManager_GetListenerDistance(BSAudioManager const *self, class NiPoint3 const &arEmitterPosition);
extern bool BSAudioManager_GetSoundHandle(BSAudioManager *self, class BSSoundHandle &arHandle,
                          class BSISoundDescriptor const &arDescriptor, float afDistance,
                          unsigned int auiUsageFlags, void *apData);
extern bool TESSound_CalcBeamData(class TESObjectREFR const &arRef, class NiPoint3A &arBeamLoc,
                          class NiPoint3A &arOffset);
extern bool BSSoundHandle_SetPosition(BSSoundHandle *self, class NiPoint3 const &arPos);
extern bool BSSoundHandle_SetBeamEnd(BSSoundHandle *self, class NiPoint3 const &arPos);
extern bool BSSoundHandle_Play(BSSoundHandle *self);
extern float BSRandom_Float(float aMin, float aMax);
extern bool BSSoundHandle_FadeOutAndRelease(BSSoundHandle *self, unsigned short ausMilliseconds);

namespace TESSoundDefs {
struct RepeaterData {
  float MinDelay, MaxDelay;
  bool Stackable;
};
}
class TESSound {
public:
  char formData[0x68];
  BGSSoundDescriptorForm *pDescriptor;
  TESSoundDefs::RepeaterData RepeatData;
};
struct RepeaterData {
  long refCount;
  BSSoundHandle sound;
  TESSound *source;
  float timeRemaining;
  __forceinline ~RepeaterData() {
    if (sound.iSoundID != ~0u)
      BSSoundHandle_FadeOutAndRelease(&sound, 500);
  }
  static void operator delete(void *p) { MemoryManager::Instance().Deallocate(p, false); }
};
struct RepeaterPtr {
  RepeaterData *p;
  RepeaterPtr(const RepeaterPtr &other) : p(other.p) {
    if (p)
      _InterlockedIncrement(&p->refCount);
  }
  __forceinline ~RepeaterPtr() {
    RepeaterData *held = p;
    if (held && !_InterlockedDecrement(&held->refCount))
      delete held;
  }
};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
  ~NiPointer() {
    if (ptr)
      ptr->DecRefCount();
  }
  T *operator->() const { return ptr; }
  T &operator*() const { return *ptr; }
  operator T *() const { return ptr; }
  NiPointer &operator=(T *apObject) {
    T *pold = ptr;
    if (pold != apObject) {
      if (apObject)
        apObject->IncRefCount();
      ptr = apObject;
      if (pold)
        pold->DecRefCount();
    }
    return *this;
  }
};
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
                              NiPointer<T> &spSmartPointerOut);
};
struct HandleEntry {
  unsigned iHandleEntryBits;
  BSHandleRefObject *pObject;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle, NiPointer<T> &spSmartPointerOut) {
  const unsigned iBits = aHandle.iBits;
  if (iBits) {
    const unsigned iIndex = iBits & 0x1fffff;
    const unsigned iAge = iBits & 0x3e00000;
    HandleEntry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (static_cast<unsigned>(spSmartPointerOut.ptr->m_uiRefCount) >> 11) != iIndex) {
      aHandle.iBits = 0;
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.ptr != 0;
}
typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> RefResolver;

struct UpdateRepeater {
  const float &frameTime;
};
extern const NiPoint3 NiPoint3_ZERO;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> RefHandle;

// src: PC_PDB_2019 0x140c929c0
int TESAudio_lambda_cfc6498f_operator_call(UpdateRepeater *self, RefHandle &aRepeaterRefHndl, RepeaterPtr aspRepeaterData,
                  bool &arShouldRemove) throw() {
  BSSoundHandle &sound = aspRepeaterData.p->sound;
  if (!BSSoundHandle_IsPaused(&sound)) {
    float remaining = aspRepeaterData.p->timeRemaining - self->frameTime;
    if (remaining <= 0.0f) {
      NiPointer<TESObjectREFR> sprepeaterRef;
      RefResolver::GetSmartPointer(aRepeaterRefHndl, sprepeaterRef);
      if (!sprepeaterRef.ptr)
        arShouldRemove = true;
      else {
        TESSound *source = aspRepeaterData.p->source;
        BGSSoundDescriptorForm *descriptor = source->pDescriptor;
        if (!source->RepeatData.Stackable)
          BSSoundHandle_Release(&sound, false);
        float distance = BSAudioManager_GetListenerDistance(&BSAudioManager_QInstance(), sprepeaterRef.ptr->data.Location);
        BSAudioManager_GetSoundHandle(&BSAudioManager_QInstance(), sound, *descriptor, distance, 16, 0);
        NiPoint3A beamPos, offset;
        beamPos.x = NiPoint3_ZERO.x;
        beamPos.y = NiPoint3_ZERO.y;
        beamPos.z = NiPoint3_ZERO.z;
        offset.x = NiPoint3_ZERO.x;
        offset.y = NiPoint3_ZERO.y;
        offset.z = NiPoint3_ZERO.z;
        if (TESSound_CalcBeamData(*sprepeaterRef.ptr, beamPos, offset)) {
          BSSoundHandle_SetPosition(&sound, beamPos);
          BSSoundHandle_SetBeamEnd(&sound, offset);
        } else
          BSSoundHandle_SetPosition(&sound, sprepeaterRef.ptr->data.Location);
        BSSoundHandle_Play(&sound);
        source = aspRepeaterData.p->source;
        remaining = BSRandom_Float(source->RepeatData.MinDelay, source->RepeatData.MaxDelay);
      }
    }
    aspRepeaterData.p->timeRemaining = remaining;
  }
  return BSContainer::Continue;
}
