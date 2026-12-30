#include "BSPointerHandle.h"
#include "BSSoundHandle.h"
#include "MemoryManager.h"
#include "TESObjectREFR.h"
class BSAudio;
class BSAudioManager;
class BSISoundDescriptor;
class MemoryManager;
class NiPoint3;
class NiPoint3A;
class TESObjectREFR;
extern bool FUN_141ac81a0(BSSoundHandle const *self);
extern bool FUN_141ac88c0(BSSoundHandle *self, bool abImmediate);
extern class BSAudio &FUN_141ac9a70();
extern float FUN_141accf10(BSAudioManager const *self, class NiPoint3 const &arEmitterPosition);
extern bool FUN_141aca5d0(BSAudioManager *self, class BSSoundHandle &arHandle,
                          class BSISoundDescriptor const &arDescriptor, float afDistance,
                          unsigned int auiUsageFlags, void *apData);
extern bool FUN_1405598f0(class TESObjectREFR const &arRef, class NiPoint3A &arBeamLoc,
                          class NiPoint3A &arOffset);
extern bool FUN_141ac8680(BSSoundHandle *self, class NiPoint3 const &arPos);
extern bool FUN_141ac86d0(BSSoundHandle *self, class NiPoint3 const &arPos);
extern bool FUN_141ac8040(BSSoundHandle *self);
extern float FUN_141b12e50(float aMin, float aMax);
extern bool FUN_141ac8a60(BSSoundHandle *self, unsigned short ausMilliseconds);

class BSISoundDescriptor {
public:
  virtual ~BSISoundDescriptor();
};
struct BGSSoundDescriptorForm : TESForm, BSISoundDescriptor {};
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
      FUN_141ac8a60(&sound, 500);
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
class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
                              NiPointer<T> &spSmartPointerOut);
};
struct HandleEntry {
  unsigned iHandleEntryBits;
  BSHandleRefObject *pObject;
};
extern HandleEntry DAT_1438cd030[];
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle, NiPointer<T> &spSmartPointerOut) {
  const unsigned iBits = aHandle.iBits;
  if (iBits) {
    const unsigned iIndex = iBits & 0x1fffff;
    const unsigned iAge = iBits & 0x3e00000;
    HandleEntry &rEntry = DAT_1438cd030[iIndex];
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

class BSAudioManager {};
class BSAudio : public BSAudioManager {};
struct UpdateRepeater {
  const float &frameTime;
};
extern const NiPoint3 DAT_145c08da0;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> RefHandle;

// src: PC_PDB_2019 0x140c929c0
int FUN_140c929c0(UpdateRepeater *self, RefHandle &aRepeaterRefHndl, RepeaterPtr aspRepeaterData,
                  bool &arShouldRemove) throw() {
  BSSoundHandle &sound = aspRepeaterData.p->sound;
  if (!FUN_141ac81a0(&sound)) {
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
          FUN_141ac88c0(&sound, false);
        float distance = FUN_141accf10(&FUN_141ac9a70(), sprepeaterRef.ptr->data.Location);
        FUN_141aca5d0(&FUN_141ac9a70(), sound, *descriptor, distance, 16, 0);
        NiPoint3A beamPos, offset;
        beamPos.x = DAT_145c08da0.x;
        beamPos.y = DAT_145c08da0.y;
        beamPos.z = DAT_145c08da0.z;
        offset.x = DAT_145c08da0.x;
        offset.y = DAT_145c08da0.y;
        offset.z = DAT_145c08da0.z;
        if (FUN_1405598f0(*sprepeaterRef.ptr, beamPos, offset)) {
          FUN_141ac8680(&sound, beamPos);
          FUN_141ac86d0(&sound, offset);
        } else
          FUN_141ac8680(&sound, sprepeaterRef.ptr->data.Location);
        FUN_141ac8040(&sound);
        source = aspRepeaterData.p->source;
        remaining = FUN_141b12e50(source->RepeatData.MinDelay, source->RepeatData.MaxDelay);
      }
    }
    aspRepeaterData.p->timeRemaining = remaining;
  }
  return 1;
}
