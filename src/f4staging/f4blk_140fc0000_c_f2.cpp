// src/f4staging/f4blk_140fc0000_c_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSoundHandle.h"
#include "NiRefObject.h"
#include "TESForm.h"

// @f4 0x140fcc3b0
namespace f4m_140fcc3b0 {
class BSFadeNode {
public:
  char nodeState[0x1a0];
  float fCurrentFade;
};
class NiAVObject {
public:
  virtual ~NiAVObject();
  virtual void ObjectSlot1();
  virtual void ObjectSlot2();
  virtual void ObjectSlot3();
  virtual void ObjectSlot4();
  virtual void ObjectSlot5();
  virtual BSFadeNode *IsFadeNode() throw();
  char objectState[0x100];
  unsigned __int64 m_uFlags;
  bool TestFlag(unsigned bit) const { return ((m_uFlags >> bit) & 1) != 0; }
};
struct BSAnimationUpdateData {
  float fDeltaTime;
  const void *pOptionalEyePosition;
  void *pUpdateFunctor;
  unsigned short usMinUpdateBones;
  bool bForceUpdate, bCanInterpolate, bVisible, bEnableFootIK;
};
class IAnimationGraphManagerHolder {
public:
  bool UpdateAnimationGraphManager(const BSAnimationUpdateData &) throw();
  void *interfaceData;
};
class TESBoundObject : public TESForm {};
class BGSProjectileData {
public:
  char flightParameters[0x3c];
  float fFadeOutTime;
  char timingParameters[0x68 - 0x40];
  float fLifetime;
};
class BGSProjectile : public TESBoundObject {
public:
  char formData[0xc0 - sizeof(TESBoundObject)];
  BGSProjectileData Data;
};

class BSHandleRefObject : public NiRefObject {
public:
  void Release() {
    if (!(_InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount)) &
          0x3ff))
      DeleteThis();
  }
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  virtual void ReferenceSlot74();
  virtual void ReferenceSlot75();
  virtual void ReferenceSlot76();
  virtual void ReferenceSlot77();
  virtual void ReferenceSlot78();
  virtual void ReferenceSlot79();
  virtual void ReferenceSlot80();
  virtual void ReferenceSlot81();
  virtual void ReferenceSlot82();
  virtual void ReferenceSlot83();
  virtual void ReferenceSlot84();
  virtual void ReferenceSlot85();
  virtual void ReferenceSlot86();
  virtual void ReferenceSlot87();
  virtual void ReferenceSlot88();
  virtual void ReferenceSlot89();
  virtual void ReferenceSlot90();
  virtual void ReferenceSlot91();
  virtual void ReferenceSlot92();
  virtual void ReferenceSlot93();
  virtual void ReferenceSlot94();
  virtual void ReferenceSlot95();
  virtual void ReferenceSlot96();
  virtual void ReferenceSlot97();
  virtual void ReferenceSlot98();
  virtual void ReferenceSlot99();
  virtual void ReferenceSlot100();
  virtual void ReferenceSlot101();
  virtual void ReferenceSlot102();
  virtual void ReferenceSlot103();
  virtual void ReferenceSlot104();
  virtual void ReferenceSlot105();
  virtual void ReferenceSlot106();
  virtual void ReferenceSlot107();
  virtual void ReferenceSlot108();
  virtual void ReferenceSlot109();
  virtual void ReferenceSlot110();
  virtual void ReferenceSlot111();
  virtual void ReferenceSlot112();
  virtual void ReferenceSlot113();
  virtual void ReferenceSlot114();
  virtual void ReferenceSlot115();
  virtual void ReferenceSlot116();
  virtual void ReferenceSlot117();
  virtual void ReferenceSlot118();
  virtual void ReferenceSlot119();
  virtual void ReferenceSlot120();
  virtual void ReferenceSlot121();
  virtual void ReferenceSlot122();
  virtual void ReferenceSlot123();
  virtual void ReferenceSlot124();
  virtual void ReferenceSlot125();
  virtual void ReferenceSlot126();
  virtual void ReferenceSlot127();
  virtual void ReferenceSlot128();
  virtual void ReferenceSlot129();
  virtual void ReferenceSlot130();
  virtual void ReferenceSlot131();
  virtual void ReferenceSlot132();
  virtual void ReferenceSlot133();
  virtual void ReferenceSlot134();
  virtual void ReferenceSlot135();
  virtual void ReferenceSlot136();
  virtual void ReferenceSlot137();
  virtual void ReferenceSlot138();
  virtual void ReferenceSlot139();
  virtual NiAVObject *Get3D() const throw();
  char eventSinks[0x48 - 0x30];
  IAnimationGraphManagerHolder animationGraphHolder;
  char referenceData[0xe0 - 0x50];
  TESBoundObject *pObjectReference;
  char loadData[0x110 - 0xe8];
};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
  template <class H> explicit NiPointer(const H &handle) throw();
  ~NiPointer() throw() {
    if (ptr)
      ptr->Release();
  }
  void Set(T *value) {
    T *old = ptr;
    if (old != value) {
      if (value)
        value->IncRefCount();
      ptr = value;
      if (old)
        old->Release();
    }
  }
};
template <unsigned I, unsigned A> class BSUntypedPointerHandle {
public:
  unsigned value;
};
template <class T, class H> class BSPointerHandle : public H {
public:
  BSPointerHandle(unsigned bits = 0) { value = bits; }
  BSPointerHandle(const BSPointerHandle &rhs) { value = rhs.value; }
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>
    ObjectRefHandle;
class HandleManager;
struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry DAT_1438cd030[];
template <class T, class M> class BSPointerHandleManagerInterface {
public:
  typedef BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> H;
  static bool GetSmartPointer(const H &handle, NiPointer<T> &out) throw() {
    if (handle.value) {
      unsigned index = handle.value & 0x1fffff;
      unsigned age = handle.value & 0x3e00000;
      HandleEntry &entry = DAT_1438cd030[index];
      out.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (out.ptr->m_uiRefCount >> 11) != index) {

        out.Set(0);
      }
    } else
      out.Set(0);
    return out.ptr != 0;
  }
};

template <class T>
template <class H>
NiPointer<T>::NiPointer(const H &handle) throw() : ptr(0) {
  BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(handle,
                                                                     *this);
}
class VATS {
public:
  char state[0x40];
  unsigned eMode;
  char cameraContext[0x90 - 0x44];
  TESObjectREFR *spVATSTarget;
  float GetPlayerUpdateMult() const throw();
  float GetUpdateMult(const TESObjectREFR *) const throw();
};
extern VATS *DAT_1458e2a30;
extern ObjectRefHandle DAT_145aa4390;
extern float DAT_145b5b6d0;
class NiLight {
public:
  char lightState[0x144];
  float m_fDimmer;
};
extern bool FUN_141ac8110(BSSoundHandle *) throw();
namespace CELLJobs {
struct AnimatedRefJobData;
}
class Projectile : public TESObjectREFR {
public:
  virtual void ProjectileSlot141();
  virtual void ProjectileSlot142();
  virtual void ProjectileSlot143();
  virtual void ProjectileSlot144();
  virtual void ProjectileSlot145();
  virtual void ProjectileSlot146();
  virtual void ProjectileSlot147();
  virtual void ProjectileSlot148();
  virtual void ProjectileSlot149();
  virtual void ProjectileSlot150();
  virtual void ProjectileSlot151();
  virtual void ProjectileSlot152();
  virtual void ProjectileSlot153();
  virtual void ProjectileSlot154();
  virtual void ProjectileSlot155();
  virtual void ProjectileSlot156();
  virtual void ProjectileSlot157();
  virtual void ProjectileSlot158();
  virtual void ProjectileSlot159();
  virtual void ProjectileSlot160();
  virtual void ProjectileSlot161();
  virtual void ProjectileSlot162();
  virtual void ProjectileSlot163();
  virtual void ProjectileSlot164();
  virtual void ProjectileSlot165();
  virtual void ProjectileSlot166();
  virtual void ProjectileSlot167();
  virtual void ProjectileSlot168();
  virtual void ProjectileSlot169();
  virtual void ProjectileSlot170();
  virtual void ProjectileSlot171();
  virtual void ProjectileSlot172();
  virtual void ProjectileSlot173();
  virtual void ProjectileSlot174();
  virtual void ProjectileSlot175();
  virtual void ProjectileSlot176();
  virtual void ProjectileSlot177();
  virtual void ProjectileSlot178();
  virtual void ProjectileSlot179();
  virtual void ProjectileSlot180();
  virtual void ProjectileSlot181();
  virtual void ProjectileSlot182();
  virtual void ProjectileSlot183();
  virtual void ProjectileSlot184();
  virtual void ProjectileSlot185();
  virtual void ProjectileSlot186();
  virtual void ProjectileSlot187();
  virtual void ProjectileSlot188();
  virtual void ProjectileSlot189();
  virtual void ProjectileSlot190();
  virtual void ProjectileSlot191();
  virtual void ProjectileSlot192();
  virtual void ProjectileSlot193();
  virtual void ProjectileSlot194();
  virtual void ProjectileSlot195();
  virtual void ProjectileSlot196();
  virtual void ProjectileSlot197();
  virtual void ProjectileSlot198();
  virtual void ProjectileSlot199();
  virtual void ProjectileSlot200();
  virtual void ProjectileSlot201();
  virtual void ProjectileSlot202();
  virtual void ProjectileSlot203();
  virtual void ProjectileSlot204();
  virtual void ProjectileSlot205();
  virtual void ProjectileSlot206();
  virtual void UpdateImpl(float) throw();
  virtual bool ProcessImpacts() throw();
  virtual void Update3D(CELLJobs::AnimatedRefJobData *) throw();
  virtual void ProjectileSlot210();
  virtual void ProjectileSlot211();
  virtual void ProjectileSlot212();
  virtual bool GetStopMainSoundAfterImpact() const throw();
  char impactAndMovement[0x198 - 0x110];
  NiLight *spLight;
  void *spActorCause;
  ObjectRefHandle hShooter, hDesiredTarget;
  BSSoundHandle hSndHandle;
  char projectileData[0x224 - 0x1b8];
  float fAge, fDamage, fAlpha;
  char weaponAndRange[0x260 - 0x230];
  unsigned __int64 uiFlags;
  enum FlagBit {
    IgnoreVATSTime = 2,
    FadeWithAge = 5,
    SkipUpdate = 25,
    ClearImpacts = 39
  };
  bool TestFlag(unsigned bit) const { return ((uiFlags >> bit) & 1) != 0; }
  void RemoveImpacts() throw();
  void Update(CELLJobs::AnimatedRefJobData &arData);

protected:
  bool Check3DLoaded() throw();
};
inline float ClampAlpha(float alpha, float low, float high) {
  if (alpha <= high) {
    high = alpha;
    if (alpha < low)
      return low;
  }
  return high;
}
// src: PC_PDB_2019 0x140fcc3b0
void Projectile::Update(CELLJobs::AnimatedRefJobData &arData) {
  float delta = DAT_145b5b6d0;
  if (TestFlag(ClearImpacts))
    RemoveImpacts();
  if (!TestFlag(SkipUpdate)) {
    if (Check3DLoaded()) {
      if (DAT_1458e2a30->eMode == 1 && !TestFlag(IgnoreVATSTime)) {
        if (hShooter.value == DAT_145aa4390.value)
          delta *= DAT_1458e2a30->GetPlayerUpdateMult();
        else {
          NiPointer<TESObjectREFR> spshooter(ObjectRefHandle(this->hShooter));
          if (spshooter.ptr == DAT_1458e2a30->spVATSTarget)
            delta *= DAT_1458e2a30->GetUpdateMult(spshooter.ptr);
        }
      }
      if (TestFlag(FadeWithAge)) {
        const BGSProjectile *base =
            static_cast<const BGSProjectile *>(pObjectReference);
        if (base->Data.fFadeOutTime > 0) {
          float alpha = (base->Data.fLifetime - fAge) / base->Data.fFadeOutTime;
          if (alpha > 1)
            alpha = 1;
          else if (alpha < 0)
            alpha = 0;
          if (alpha != fAlpha) {
            fAlpha = alpha;
            NiAVObject *object = Get3D();
            if (object && object->TestFlag(14)) {
              BSFadeNode *node = object->IsFadeNode();
              if (node)
                node->fCurrentFade = fAlpha;
            }
          }
        }
      }
      BSAnimationUpdateData updateData = {delta, 0,    0,    0,
                                          true,  true, true, true};
      animationGraphHolder.UpdateAnimationGraphManager(updateData);
      UpdateImpl(delta);
      fAge += delta;
      if (spLight && TestFlag(FadeWithAge))
        spLight->m_fDimmer = ClampAlpha(fAlpha, 0.0f, 1.0f);
    }
    Update3D(&arData);
  }
  if (ProcessImpacts() && GetStopMainSoundAfterImpact())
    FUN_141ac8110(&hSndHandle);
}
}   // namespace f4m_140fcc3b0
