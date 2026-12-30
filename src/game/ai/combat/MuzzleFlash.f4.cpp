// Functions of game/ai/combat/MuzzleFlash in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <float.h>
#include <intrin.h>
#include "shared/BGSEquipIndex.h"

// @f4 0x140fc6ef0  game/ai/combat/MuzzleFlash.cpp:70
class NiAVObject {
public:
  virtual ~NiAVObject();
  virtual void DeleteThis();
  long m_uiRefCount;
  void DecRefCount() {
    unsigned remaining = _InterlockedDecrement(&m_uiRefCount);
    if (remaining == 0)
      DeleteThis();
  }
};
class NiLight : public NiAVObject {};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
  ~NiPointer() {
    if (ptr)
      ptr->DecRefCount();
  }
  void operator=(T *p) {
    T *old = ptr;
    if (old != p) {
      if (p)
        _InterlockedIncrement(&p->m_uiRefCount);
      ptr = p;
      if (old)
        old->DecRefCount();
    }
  }
};
class TBO_InstanceData {
public:
  virtual ~TBO_InstanceData();
  long refs;
};
class TESForm;
class BGSObjectInstance {
public:
  TESForm *pObject;
  TBO_InstanceData *spInstanceData;
  BGSObjectInstance(TESForm *object = 0, TBO_InstanceData *data = 0);
  BGSObjectInstance(const BGSObjectInstance &);
  ~BGSObjectInstance() {
    TBO_InstanceData *data = spInstanceData;
    if (data && !_InterlockedDecrement(&data->refs))
      delete data;
  }
};
template <class T> class BGSObjectInstanceT : public BGSObjectInstance {
public:
  BGSObjectInstanceT() : BGSObjectInstance(0, 0) {}
  BGSObjectInstanceT(const BGSObjectInstanceT &r) : BGSObjectInstance(r) {}
};
template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
};
template <class T, class H> class BSPointerHandle : public H {
public:
  BSPointerHandle() { this->value = 0; }
  BSPointerHandle(const BSPointerHandle &h) { this->value = h.value; }
};
class TESObjectREFR;
struct ReferenceMethods {
  void *other[140];
  NiAVObject *(*Get3D)(TESObjectREFR *);
};
class TESForm {
public:
  ReferenceMethods *methods;
  char formData[0x12];
  unsigned char formType;
};
class TESObjectREFR : public TESForm {
public:
  BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> GetHandle();
};
class Actor : public TESObjectREFR {
public:
  NiAVObject *GetFireNode(BGSEquipIndex) const;
};
class TESObjectWEAP : public TESForm {
public:
  NiAVObject *GetFireNode(NiAVObject *, NiAVObject *, bool) const;
};
class BGSProjectile {
public:
  char baseForm[0xf8];
  float flashDuration;
};
class Projectile {
public:
  char referenceData[0x1f0];
  NiAVObject *spMuzzleFlashArt;
  char projectileState[0x40];
  BGSObjectInstanceT<TESObjectWEAP> WeaponSource;
  char projectileAmmo[8];
  BGSEquipIndex equipIndex;
  NiAVObject *GetFireNode() const;
  BGSProjectile *GetProjectileBase() const;
};
class MuzzleFlash {
public:
  bool bEnabled, bMPSEnabled, bUpdateLight;
  float fEnableTimer, fDurationTimer;
  NiPointer<NiAVObject> spAVObject, spFireNode;
  NiPointer<NiLight> spLight;
  BGSProjectile *pProjectile;
  TESObjectWEAP *pWeaponSource;
  BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>
      hParentReference;
  MuzzleFlash(Projectile *, TESObjectREFR *);
  void Init(TESObjectREFR *);
};

// src: PC_PDB_2019 0x140fc6ef0
MuzzleFlash::MuzzleFlash(Projectile *apProjectile, TESObjectREFR *apParentRef) {
  spAVObject = 0;
  spLight = 0;
  pProjectile = apProjectile ? apProjectile->GetProjectileBase() : 0;
  pWeaponSource = static_cast<TESObjectWEAP *>(
      (apProjectile
           ? BGSObjectInstanceT<TESObjectWEAP>(apProjectile->WeaponSource)
           : BGSObjectInstanceT<TESObjectWEAP>())
          .pObject);
  if (apParentRef)
    hParentReference = apParentRef->GetHandle();
  bEnabled = false;
  bMPSEnabled = false;
  bUpdateLight = false;
  fEnableTimer = -FLT_MAX;
  fDurationTimer = pProjectile ? pProjectile->flashDuration : 0.0f;
  spFireNode = apProjectile ? apProjectile->GetFireNode() : 0;
  if (apParentRef && !spFireNode.ptr) {
    if (apProjectile) {
      Actor *actor =
          apParentRef->formType == 65 ? static_cast<Actor *>(apParentRef) : 0;
      spFireNode = actor ? static_cast<Actor *>(apParentRef)
                               ->GetFireNode(apProjectile->equipIndex)
                         : 0;
    }
    if (!spFireNode.ptr)
      spFireNode = pWeaponSource
                       ? pWeaponSource->GetFireNode(
                             apParentRef->methods->Get3D(apParentRef), 0, true)
                       : 0;
  }
  spAVObject = apProjectile ? apProjectile->spMuzzleFlashArt : 0;
  Init(apParentRef);
}
