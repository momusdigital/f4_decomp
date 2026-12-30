// Functions of game/ai/combat/Projectile in the original source (src: PDB 1.10.155).
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSSoundHandle.h"
#include "NiTransform.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include <math.h>
#include <intrin.h>
#include <xmmintrin.h>
#include "NiMatrix3.h"
#include "NiPoint3A.h"
#include "shared/CFilter.h"
#include "BSPointerHandle.h"
#include "shared/HandleManager.h"
#include "NiPointer.h"
#include "BSTArray_inst.h"
#include "TESFileContainer.h"
#include "OBJ_REFR.h"
#include "AIProcess.h"
#include "BSFixedString.h"
#include "shared/EffectSetting.h"
#include "shared/Hazard.h"
#include "NiAVObject.h"
#include "fields/Projectile.h"
#include "types/BSFadeNode.h"
#include "IPostAnimationChannelUpdateFunctor.h"
#include "types/BSAnimationUpdateData.h"
#include "IAnimationGraphManagerHolder.h"
#include "types/BGSProjectileData.h"
#include "types/ActorCause.h"
#include "TESObjectREFR.h"
#include "types/Projectile.h"
#include "types/TESObjectCELL.h"
#include "types/LOADED_REF_DATA.h"
#include "types/ExtraDataList.h"
#include "types/bhkNPCollisionObject.h"
#include "types/BGSDecalGroup.h"
#include "types/BGSImpactDataSet.h"
#include "types/BGSImpactManager.h"
#include "types/MagicCaster.h"
#include "types/BSTempEffectParticle.h"

// @f4 0x140fcc3b0  game/ai/combat/Projectile.cpp:1867
namespace ns_Projectile_Update {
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
class TESBoundObject : public TESForm {};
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
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>
    ObjectRefHandle;
struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
template <class T, class M> class BSPointerHandleManagerInterface {
public:
  typedef BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> H;
  static bool GetSmartPointer(const H &handle, NiPointer<T> &out) throw() {
    if (handle.value) {
      unsigned index = handle.value & 0x1fffff;
      unsigned age = handle.value & 0x3e00000;
      HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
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
extern VATS *BSTSingletonSDMBase_pinstanceS_VATS;
extern ObjectRefHandle hPlayer_2;
extern float appTimer_fDelta;
class NiLight {
public:
  char lightState[0x144];
  float m_fDimmer;
};
extern bool BSSoundHandle_Stop(BSSoundHandle *) throw();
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
  ActorCause* spActorCause;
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
  float delta = appTimer_fDelta;
  if (TestFlag(ClearImpacts))
    RemoveImpacts();
  if (!TestFlag(SkipUpdate)) {
    if (Check3DLoaded()) {
      if (BSTSingletonSDMBase_pinstanceS_VATS->eMode == 1 && !TestFlag(IgnoreVATSTime)) {
        if (hShooter.value == hPlayer_2.value)
          delta *= BSTSingletonSDMBase_pinstanceS_VATS->GetPlayerUpdateMult();
        else {
          NiPointer<TESObjectREFR> spshooter(ObjectRefHandle(this->hShooter));
          if (spshooter.ptr == BSTSingletonSDMBase_pinstanceS_VATS->spVATSTarget)
            delta *= BSTSingletonSDMBase_pinstanceS_VATS->GetUpdateMult(spshooter.ptr);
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
    BSSoundHandle_Stop(&hSndHandle);
}
}   // namespace ns_Projectile_Update

// @f4 0x140fce290  game/ai/combat/Projectile.cpp:4746
// src: PC_PDB_2019 0x140fce290

extern float DEG_1_Projectile;




void Projectile::SetProjectileOrientation(const NiMatrix3& aRot)
{
	float fy;
	float fz;
	float fx;
	aRot.ToEulerAnglesZXY(fz, fx, fy);
	SetAngleOnReferenceZ(fz);

	float fClamped = DEG_1_Projectile * 89.0f;
	if (fx < -fClamped) {
		SetAngleOnReferenceX(-fClamped);
	} else {
		if (fx <= fClamped) {
			fClamped = fx;
		}
		SetAngleOnReferenceX(fClamped);
	}
}

// @f4 0x140fd0a80  game/ai/combat/Projectile.cpp:4824
// The base limit.  src: reasoned name
extern "C" float DEG_1_Projectile;

// The scale applied to the limit.  src: reasoned name
extern "C" float real_42b20000;

// Applies the clamped value.  src: reasoned name
extern "C" float TESObjectREFR_SetAngleOnReferenceX(void* aSelf, float aValue);

// Clamps the value to the symmetric limit.
// src: reasoned name
float Projectile_SetLooking(void* self, float afAngle)
{
    float limit = real_42b20000 * DEG_1_Projectile;
    if (afAngle < -limit)
        return TESObjectREFR_SetAngleOnReferenceX(self, -limit);

    if (afAngle > limit)
        return TESObjectREFR_SetAngleOnReferenceX(self, limit);

    return TESObjectREFR_SetAngleOnReferenceX(self, afAngle);
}

// @f4 0x140fd0ac0  game/ai/combat/Projectile.cpp:4853
namespace ns_Projectile_ApplyGravity {
class TESBoundObject;
class BGSInventoryList;

extern const float DEG_1_Projectile;   // DEG_1 (degrees to radians, this unit's copy)





struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* pPtr;
};





class TESObjectREFR : public TESForm
{
public:
    void SetAngleOnReferenceX(float afAngle);

    // Unused virtual slots: placeholders that only keep the vtable layout.
    virtual void UnknownVirtual250();
    virtual void UnknownVirtual258();
    virtual void UnknownVirtual260();
    virtual void UnknownVirtual268();
    virtual void UnknownVirtual270();
    virtual void UnknownVirtual278();
    virtual void UnknownVirtual280();
    virtual void UnknownVirtual288();
    virtual void UnknownVirtual290();
    virtual void UnknownVirtual298();
    virtual void UnknownVirtual2A0();
    virtual void UnknownVirtual2A8();
    virtual void UnknownVirtual2B0();
    virtual void UnknownVirtual2B8();
    virtual void UnknownVirtual2C0();
    virtual void UnknownVirtual2C8();
    virtual void UnknownVirtual2D0();
    virtual void UnknownVirtual2D8();
    virtual void UnknownVirtual2E0();
    virtual void UnknownVirtual2E8();
    virtual void UnknownVirtual2F0();
    virtual void UnknownVirtual2F8();
    virtual void UnknownVirtual300();
    virtual void UnknownVirtual308();
    virtual void UnknownVirtual310();
    virtual void UnknownVirtual318();
    virtual void UnknownVirtual320();
    virtual void UnknownVirtual328();
    virtual void UnknownVirtual330();
    virtual void UnknownVirtual338();
    virtual void UnknownVirtual340();
    virtual void UnknownVirtual348();
    virtual void UnknownVirtual350();
    virtual void UnknownVirtual358();
    virtual void UnknownVirtual360();
    virtual void UnknownVirtual368();
    virtual void UnknownVirtual370();
    virtual void UnknownVirtual378();
    virtual void UnknownVirtual380();
    virtual void UnknownVirtual388();
    virtual void UnknownVirtual390();
    virtual void UnknownVirtual398();
    virtual void UnknownVirtual3A0();
    virtual void UnknownVirtual3A8();
    virtual void UnknownVirtual3B0();
    virtual void UnknownVirtual3B8();
    virtual void UnknownVirtual3C0();
    virtual void UnknownVirtual3C8();
    virtual void UnknownVirtual3D0();
    virtual void UnknownVirtual3D8();
    virtual void UnknownVirtual3E0();
    virtual void UnknownVirtual3E8();
    virtual void UnknownVirtual3F0();
    virtual void UnknownVirtual3F8();
    virtual void UnknownVirtual400();
    virtual void UnknownVirtual408();
    virtual void UnknownVirtual410();
    virtual void UnknownVirtual418();
    virtual void UnknownVirtual420();
    virtual void UnknownVirtual428();
    virtual void UnknownVirtual430();
    virtual void UnknownVirtual438();
    virtual void UnknownVirtual440();
    virtual void UnknownVirtual448();
    virtual void UnknownVirtual450();
    virtual void UnknownVirtual458();
    virtual void UnknownVirtual460();
    virtual void UnknownVirtual468();
    virtual void UnknownVirtual470();
    virtual void UnknownVirtual478();
    virtual void UnknownVirtual480();
    virtual void UnknownVirtual488();
    virtual void UnknownVirtual490();
    virtual void UnknownVirtual498();
    virtual void UnknownVirtual4A0();
    virtual void UnknownVirtual4A8();
    virtual void UnknownVirtual4B0();
    virtual void UnknownVirtual4B8();
    virtual void UnknownVirtual4C0();
    virtual void UnknownVirtual4C8();
    virtual void UnknownVirtual4D0();
    virtual void UnknownVirtual4D8();
    virtual void UnknownVirtual4E0();
    virtual void UnknownVirtual4E8();
    virtual void UnknownVirtual4F0();
    virtual void UnknownVirtual4F8();
    virtual void UnknownVirtual500();
    virtual void UnknownVirtual508();
    virtual void UnknownVirtual510();
    virtual void UnknownVirtual518();
    virtual void UnknownVirtual520();
    virtual void UnknownVirtual528();
    virtual void UnknownVirtual530();
    virtual void UnknownVirtual538();
    virtual void UnknownVirtual540();
    virtual void UnknownVirtual548();
    virtual void UnknownVirtual550();
    virtual void UnknownVirtual558();
    virtual void UnknownVirtual560();
    virtual void UnknownVirtual568();
    virtual void UnknownVirtual570();
    virtual void UnknownVirtual578();
    virtual void UnknownVirtual580();
    virtual void UnknownVirtual588();
    virtual void UnknownVirtual590();
    virtual void UnknownVirtual598();
    virtual void UnknownVirtual5A0();
    virtual void UnknownVirtual5A8();
    virtual void UnknownVirtual5B0();
    virtual void UnknownVirtual5B8();
    virtual void UnknownVirtual5C0();
    virtual void UnknownVirtual5C8();
    virtual void UnknownVirtual5D0();
    virtual void UnknownVirtual5D8();
    virtual void UnknownVirtual5E0();
    virtual void UnknownVirtual5E8();
    virtual void UnknownVirtual5F0();
    virtual void UnknownVirtual5F8();
    virtual void UnknownVirtual600();
    virtual void UnknownVirtual608();
    virtual void UnknownVirtual610();
    virtual void UnknownVirtual618();
    virtual void UnknownVirtual620();
    virtual void UnknownVirtual628();

    uint64_t uiUnknown20;    // meaning unknown (other bases)
    uint64_t uiUnknown28;    // meaning unknown (other bases)
    uint64_t uiUnknown30;    // meaning unknown (other bases)
    uint64_t uiUnknown38;    // meaning unknown (other bases)
    uint64_t uiUnknown40;    // meaning unknown (other bases)
    uint64_t uiUnknown48;    // meaning unknown (other bases)
    uint64_t uiUnknown50;    // meaning unknown (other bases)
    uint64_t uiUnknown58;    // meaning unknown (other bases)
    uint64_t uiUnknown60;    // meaning unknown (other bases)
    uint64_t uiUnknown68;    // meaning unknown (other bases)
    uint64_t uiUnknown70;    // meaning unknown (other bases)
    uint64_t uiUnknown78;    // meaning unknown (other bases)
    uint64_t uiUnknown80;    // meaning unknown (other bases)
    uint64_t uiUnknown88;    // meaning unknown (other bases)
    uint64_t uiUnknown90;    // meaning unknown (other bases)
    uint64_t uiUnknown98;    // meaning unknown (other bases)
    uint64_t uiUnknownA0;    // meaning unknown (other bases)
    uint64_t uiUnknownA8;    // meaning unknown (other bases)
    uint64_t uiUnknownB0;    // meaning unknown (other bases)
    TESObjectCELL* pParentCell;                  // +B8
    OBJ_REFR data;                               // +C0
    LOADED_REF_DATA* pLoadedData;                // +F0
    BGSInventoryList* pInventoryList;            // +F8
    BSTSmartPointer<ExtraDataList> spExtraList;  // +100
    unsigned short usRefScale;                   // +108
    unsigned char eModelState;                   // +10A
    bool bPredestroyed;                          // +10B
};

class Projectile : public TESObjectREFR
{
public:
    class ImpactData;

    bool ApplyGravity(const NiPoint3& arMovementVector, float afTimeDelta);

    // Unused virtual slots: placeholders that only keep the vtable layout.
    virtual void UnknownVirtual630();
    virtual void UnknownVirtual638();
    virtual void UnknownVirtual640();
    virtual void UnknownVirtual648();
    virtual void UnknownVirtual650();
    virtual void UnknownVirtual658();
    virtual void UnknownVirtual660();
    virtual void UnknownVirtual668();
    virtual void UnknownVirtual670();
    virtual void UnknownVirtual678();
    virtual void UnknownVirtual680();
    virtual void UnknownVirtual688();
    virtual void UnknownVirtual690();
    virtual void UnknownVirtual698();
    virtual void UnknownVirtual6A0();
    virtual void UnknownVirtual6A8();
    virtual void UnknownVirtual6B0();
    virtual void UnknownVirtual6B8();
    virtual void UnknownVirtual6C0();
    virtual float GetGravity();   // name is a guess: returns the projectile form's gravity (1 when a form flag is set)

    BSTArray<ImpactData, BSTArrayHeapAllocator> ImpactsA;   // +110
    NiTransform kFollowOffset;                              // +130
    NiPointer<bhkNPCollisionObject> spCollisionObject;      // +170
    NiPointer<TESObjectREFR> spDroppedRefr;                 // +178
    NiPoint3 MovementDirection;                             // +180
    NiPoint3 Velocity;                                      // +18C
};

// Arc cosine clamped to [-1, 1].
inline float NiACos(float fValue)
{
    if (fValue > -1.0f)
    {
        if (fValue < 1.0f)
            return acosf(fValue);
        return 0.0f;
    }
    return 3.1415927f;
}

// src: PC_PDB_2019 0x140fd0ac0
bool Projectile::ApplyGravity(const NiPoint3& arMovementVector, float afTimeDelta)
{
    float fGravity = GetGravity();
    if (fGravity != 0.0f)
    {
        float fDrop = afTimeDelta * 686.37866f * fGravity;   // the game's gravity constant for this unit
        float fX = arMovementVector.x;
        float fY = arMovementVector.y;
        float fZ = arMovementVector.z;
        Velocity.z -= fDrop;
        float fOldLength = sqrtf(fX * fX + fY * fY + fZ * fZ);
        float fNewZ = fZ - fDrop;
        float fNewLength = sqrtf(fX * fX + fY * fY + fNewZ * fNewZ);
        float fCos = (fDrop * fDrop - fOldLength * fOldLength - fNewLength * fNewLength) / (-2.0f * fOldLength * fNewLength);
        float fAngle = NiACos(fCos) + data.Angle.x;

        float fLimit = DEG_1_Projectile * 89.0f;
        if (fAngle < -fLimit)
            SetAngleOnReferenceX(-fLimit);
        else
            SetAngleOnReferenceX(fAngle > fLimit ? fLimit : fAngle);
        return true;
    }
    return false;
}
}   // namespace ns_Projectile_ApplyGravity

// @f4 0x140fd2d70  game/ai/combat/Projectile.cpp:4634
namespace ns_Projectile_AimAtPoint {
class NiPoint3 {
public:
    float x, y, z;
    NiPoint3() {}
    NiPoint3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}
    NiPoint3 operator-(const NiPoint3& pt) const { return NiPoint3(x - pt.x, y - pt.y, z - pt.z); }
    NiPoint3& operator=(const NiPoint3& pt) { x = pt.x; y = pt.y; z = pt.z; return *this; }
    float Length() const { return sqrtf(x * x + y * y + z * z); }
    float Unitize() {
        float fLength = Length();
        if (fLength > 1e-06f) {
            float fRecip = 1.0f / fLength;
            x *= fRecip;
            y *= fRecip;
            z *= fRecip;
        } else {
            x = 0.0f;
            y = 0.0f;
            z = 0.0f;
            fLength = 0.0f;
        }
        return fLength;
    }
    float GetZAngleFromVector() const;
};

class BGSProjectile {
public:
    char pad[0xc0];
    unsigned int iFlags;
    float fGravity;
    float GetGravity() const { return (static_cast<unsigned char>(iFlags >> 17) & 1) ? 1.0f : fGravity; }
};

struct OBJ_REFR {
    NiPoint3 angle;
    float pad0c;
    NiPoint3 location;
    float pad1c;
    BGSProjectile* objectReference;
};

class TESObjectREFR {
public:
    void SetAngleOnReferenceZ(float afz);
    void SetAngleOnReferenceX(float afx);

    char pad[0xc0];
    OBJ_REFR data;
};

extern float DEG_1_Projectile;

class Projectile : public TESObjectREFR {
public:
    void AimAtPoint(const NiPoint3& arTargetLocation);
};

// src: PC_PDB_2019 0x140fd2d70
void Projectile::AimAtPoint(const NiPoint3& arTargetLocation) {
    NiPoint3 direction;
    direction = arTargetLocation - data.location;
    if (direction.Unitize() > 0.0f) {
        float fXAngle = data.angle.x;
        float fGravity = data.objectReference->GetGravity();
        if (fGravity == 0.0f)
            fXAngle = -atanf(direction.z / (1.0f - direction.z * direction.z));
        float fZAngle = fabsf(direction.z) == 1.0f ? 0.0f : direction.GetZAngleFromVector();
        if (fGravity == 0.0f || fabsf(fZAngle - data.angle.z) <= 2.5f)
            SetAngleOnReferenceZ(fZAngle);
        float fMaxAngle = DEG_1_Projectile * 89.0f;
        float fAngle = fMaxAngle;
        if (fXAngle < -fMaxAngle)
            fAngle = -fMaxAngle;
        else if (fXAngle <= fMaxAngle)
            fAngle = fXAngle;
        SetAngleOnReferenceX(fAngle);
    }
}
}   // namespace ns_Projectile_AimAtPoint

// @f4 0x140fd3b20  game/ai/combat/Projectile.cpp:5569
extern float real_3f800000;
extern unsigned char ProjectilePowerStr[];
extern unsigned char ProjectilePowerStrFloat[];
unsigned char BShkbAnimationGraph_SetVariableImpl_float(__int64, __int64, float);
void BShkbAnimationGraph_SetVariableImpl_int(__int64, __int64, int);

unsigned char Projectile_InitializeAnimationGraphVariables(__int64 obj, __int64 obj2)
{
    __int64 ptr;
    __int64 ptr2;
    float f;
    float f2;
    float f3;
    float f4;
    BShkbAnimationGraph_SetVariableImpl_int(*(__int64*)obj2, (__int64)ProjectilePowerStr, (int)*(float *)&((fields::Projectile *)obj)->eCastingSource);
    ptr = *(__int64 *)&((fields::Projectile *)obj)->spMuzzleFlashArt_m_pObject;
    if (ptr != 0) {
        ptr2 = *(__int64 *)&((fields::Projectile *)obj)->pParticles;
        f = *(float *)&((fields::Projectile *)obj)->eCastingSource;
        if (ptr2 != 0) {
            f2 = *(float*)(ptr2 + 0xfc);
        } else {
            f2 = *(float*)(ptr + 0x294);
        }
        f3 = real_3f800000;
        f4 = (f - f2) / (f3 - f2);
        if (!(f4 <= (float)0)) {
            if (f4 < f3) goto done;
            goto done2;
        }
        f4 = (float)0;
        done:
        f3 = f4;
        goto done2;
    }
    f3 = *(float *)&((fields::Projectile *)obj)->eCastingSource;
    done2:
    BShkbAnimationGraph_SetVariableImpl_float(*(__int64*)obj2, (__int64)ProjectilePowerStrFloat, f3);
    return 1;
}

// @f4 0x140fd4e00  game/ai/combat/Projectile.cpp:2186
namespace ns_Projectile_CastSpell {
// Projectile::CastSpell  // src: PDB 1.10.155


struct HitData;
struct MagicItem;
struct Actor;

// BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >  // src: PDB 1.10.155
struct RefHandle
{
    unsigned int iBits;
};

struct BSHandleRefObject  // src: PDB 1.10.155
{
    virtual void slot0();
    virtual void DeleteThis();  // src: PDB 1.10.155
    unsigned int m_uiRefCount;  // src: PDB 1.10.155

    void DecRefHandle()  // src: F4SE
    {
        if ((_InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
};


struct TESObjectREFR : TESForm, BSHandleRefObject  // src: PDB 1.10.155
{
};

struct ActorVtbl
{
    unsigned char pad00[0x600];
    bool(__fastcall *IsDead)(Actor *, bool);  // 0x600  // src: PDB 1.10.155 Actor::IsDead
};

struct Actor  // src: PDB 1.10.155
{
    ActorVtbl *vtable;          // 0x00
    unsigned char pad08[0x12];  // 0x08
    unsigned char cFormType;    // 0x1a
    unsigned char pad1b[0x2e5]; // 0x1b
    AIProcess *pCurrentProcess; // 0x300
};

struct MagicItemVtbl
{
    unsigned char pad00[0x348];
    int(__fastcall *GetCastingType)(MagicItem *);  // 0x348  // src: PDB 1.10.155 MagicItem::GetCastingType
    unsigned char pad350[8];                       // 0x350
    int(__fastcall *GetDelivery)(MagicItem *);     // 0x358  // src: PDB 1.10.155 MagicItem::GetDelivery
};

struct MagicItem  // src: PDB 1.10.155
{
    MagicItemVtbl *vtable;  // 0x00
};

struct BSPointerHandleSmartPointerBase
{
    BSPointerHandleSmartPointerBase() {}
    BSPointerHandleSmartPointerBase(const BSPointerHandleSmartPointerBase &) {}
};

struct BSPointerHandleSmartPointer : BSPointerHandleSmartPointerBase  // src: PDB 1.10.155
{
    TESObjectREFR *m_pObject;  // 0x00
};

struct Projectile  // src: PDB 1.10.155
{
    unsigned char pad00[0x180];
    NiPoint3 MovementDirection;   // 0x180
    unsigned char pad18c[0x1c];   // 0x18c
    RefHandle hShooter;           // 0x1a8
    unsigned char pad1ac[0x1c];   // 0x1ac
    MagicItem *pSpell;            // 0x1c8
    unsigned char pad1d0[0x90];   // 0x1d0
    unsigned __int64 uiFlags;     // 0x260

    // Projectile::CastSpell  // src: PDB 1.10.155
    void CastSpell(TESObjectREFR *apTargetRef, const NiPoint3 *arHitLocation,
                       float afEffectiveness, float afAreaOverride);
};

extern const float real_7f7fffff;
extern float fDeathForceSpellImpactMult_uValue_str;

MagicCaster *__fastcall Projectile_DetermineMagicCaster(const Projectile *);  // Projectile::DetermineMagicCaster  // src: PDB 1.10.155
 __declspec(noalias) void __fastcall BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const RefHandle *, BSPointerHandleSmartPointer *);  // BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>::GetSmartPointer
bool __fastcall Actor_WouldSpellKill(Actor *, Actor *, MagicItem *, bool, float *, float *,
                              bool);  // Actor::WouldSpellKill  // src: PDB 1.10.155
void __fastcall Actor_DoWeaponKillForce_float(Actor *, Actor *, float, float, const NiPoint3 *, const NiPoint3 *,
                              bool, const HitData *);  // Actor::DoWeaponKillForce  // src: PDB 1.10.155
float __fastcall CombatFormulas_GetDeathForce(float, bool);  // CombatFormulas::GetDeathForce  // src: PDB 1.10.155
void __fastcall AIProcess_SetDeathForce(AIProcess *, float);  // AIProcess::SetDeathForce  // src: PDB 1.10.155
void __fastcall AIProcess_SetDeathForceDirection(AIProcess *, const NiPoint3 *);  // AIProcess::SetDeathForceDirection  // src: PDB 1.10.155
void __fastcall MagicCaster_FindTargets_NiPoint3(MagicCaster *, const NiPoint3 *, Projectile *, TESObjectREFR *, float,
                              float, bool, bool);  // MagicCaster::FindTargets  // src: PDB 1.10.155

void Projectile::CastSpell(TESObjectREFR *apTargetRef, const NiPoint3 *arHitLocation,
                               float afEffectiveness, float afAreaOverride)
{
    MagicCaster *caster = Projectile_DetermineMagicCaster(this);

    if (caster != nullptr)
    {
    if (apTargetRef != nullptr)
    {
        Actor *target = apTargetRef->cFormType == 65 ? (Actor *)apTargetRef : nullptr;


            if (target != nullptr && this->pSpell->vtable->GetDelivery(this->pSpell) == 2
                && this->pSpell->vtable->GetCastingType(this->pSpell) == 1)
            {
                RefHandle aHandle;
                aHandle.iBits = this->hShooter.iBits;

                BSPointerHandleSmartPointer spshooter;
                spshooter.m_pObject = nullptr;
                BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(&aHandle, &spshooter);

                TESObjectREFR *m_pObject = spshooter.m_pObject;
                Actor *shooter = nullptr;
                if (m_pObject != nullptr && m_pObject->cFormType == 65)
                    shooter = (Actor *)m_pObject;


                float fwhen = real_7f7fffff;
                float fdamage = 0.0f;

                bool wouldKill = Actor_WouldSpellKill(target, shooter, this->pSpell,
                                               (this->uiFlags >> 28) & 1, &fwhen, &fdamage, false);

                if (fwhen == 0.0f)
                {
                    if (target->vtable->IsDead(target, false))
                    {
                        Actor_DoWeaponKillForce_float(target, shooter, fdamage, fDeathForceSpellImpactMult_uValue_str,
                                      &this->MovementDirection, arHitLocation, true, nullptr);
                    }
                    else if (wouldKill)
                    {
                        AIProcess *process = target->pCurrentProcess;
                        if (process != nullptr)
                        {
                            float forceMult = fDeathForceSpellImpactMult_uValue_str;
                            float deathForce = CombatFormulas_GetDeathForce(fdamage, true);
                            AIProcess_SetDeathForce(process, deathForce * forceMult);

                            AIProcess_SetDeathForceDirection(process, &this->MovementDirection);
                        }
                    }
                }

                if (m_pObject != nullptr)
                    m_pObject->DecRefHandle();
        }
    }

    MagicCaster_FindTargets_NiPoint3(caster, arHitLocation, this, apTargetRef, afEffectiveness, afAreaOverride,
                  false, false);
    }
}
}   // namespace ns_Projectile_CastSpell

// @f4 0x140fd53b0  game/ai/combat/Projectile.cpp:2355
namespace ns_Projectile_Sync3DWithReference {
struct ProjectilePoint {
    float x, y, z;
    ProjectilePoint& operator=(const ProjectilePoint& rhs) {
        x = rhs.x; y = rhs.y; z = rhs.z;
        return *this;
    }
};
struct __declspec(align(16)) RotationRow {
    float x, y, z, w;
    RotationRow() {}
    RotationRow(const RotationRow& v) { _mm_store_ps(&x, _mm_load_ps(&v.x)); }
    RotationRow& operator=(const RotationRow& rhs) {
        x = rhs.x; y = rhs.y; z = rhs.z; w = rhs.w;
        return *this;
    }
};
struct __declspec(align(16)) NiTransform {
    RotationRow first, second, third;
    NiTransform() {}
    NiTransform(const NiTransform& v) : first(v.first), second(v.second), third(v.third) {}
    void NiMatrix3_FromEulerAnglesZXY(float yaw, float pitch, float roll);
    bool NiMatrix3_ToEulerAnglesZXY(float& yaw, float& pitch, float& roll) const;
};
struct NiAVObject {
    char objectState[0x30];
    NiTransform m_kLocal;
    ProjectilePoint m_kLocal_m_Translate;
};
struct Projectile;
struct ProjectileMethods {
    void (*other[140])();
    NiAVObject* (*getNode)(Projectile*);
};
struct Projectile {
    ProjectileMethods* methods;
    char formData[0xb8];
    ProjectilePoint angles;
    unsigned rotationState;
    ProjectilePoint position;
    char flightState[0xa4];
    ProjectilePoint movementDirection;
    char impactData[0xd4];
    unsigned __int64 flags;
    bool adjustsElevation() const { return ((flags >> 6) & 1) != 0; }
    void Sync3DWithReference(bool rotate, bool elevate, NiAVObject* node);
};
extern const float NI_HALF_PI_Projectile;
void Projectile::Sync3DWithReference(bool abSyncRotation, bool abDoArcReorientation, NiAVObject* node) {
    if (!node) node = methods->getNode(this);
    if (node) {
        node->m_kLocal_m_Translate = position;
        if (abSyncRotation) {
            NiTransform rot;
            rot.NiMatrix3_FromEulerAnglesZXY(angles.z, angles.x, angles.y);
            node->m_kLocal = rot;
        }
        if (abDoArcReorientation && adjustsElevation()) {
            NiTransform rot = node->m_kLocal;
            float fz, pitch, fy;
            rot.NiMatrix3_ToEulerAnglesZXY(fz, pitch, fy);
            float sine = movementDirection.z;
            pitch = -(sine > -1.0f ? (sine < 1.0f ? asinf(sine) : NI_HALF_PI_Projectile) : -NI_HALF_PI_Projectile);
            rot.NiMatrix3_FromEulerAnglesZXY(fz, pitch, fy);
            node->m_kLocal = rot;
        }
    }
}
}   // namespace ns_Projectile_Sync3DWithReference

// @f4 0x140fd58a0  game/ai/combat/Projectile.cpp:3485
namespace ns_Projectile_SpawnCollisionEffects {
class Actor;
class ActorCause;
class BGSHazard;
class BGSImpactData;
class BGSMaterialType;
class MagicItem;
class NiCamera;
class TESObjectCELL;
class TESObjectREFR;

extern unsigned BSUntypedPointerHandle_21_5_hNull;
template <int Bits, int Age> class BSUntypedPointerHandle {
public:
  unsigned uiHandle;
  BSUntypedPointerHandle() : uiHandle(BSUntypedPointerHandle_21_5_hNull) {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &other)
      : uiHandle(other.uiHandle) {}
};
template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H {};

class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long uiRefCount;
  void IncRefCount() throw() { _InterlockedIncrement(&uiRefCount); }
  void DecRefCount() throw() {
    if (!(_InterlockedDecrement(&uiRefCount) & 0x3ff))
      DeleteThis();
  }
};
template <class T> class NiPointer {
public:
  T *pObject;
  NiPointer() : pObject(0) {}
  ~NiPointer() throw() {
    if (pObject)
      pObject->DecRefCount();
  }
  NiPointer &operator=(T *apObject) throw() {
    T *pold = pObject;
    if (pold != apObject) {
      if (apObject)
        apObject->IncRefCount();
      pObject = apObject;
      if (pold)
        pold->DecRefCount();
    }
    return *this;
  }
  operator T *() const { return pObject; }
  T *operator->() const { return pObject; }
};

template <class Handle> class BSPointerHandleManager {
public:
  struct Entry {
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
  };
};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry
    BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(const BSPointerHandle<T> &aHandle,
                              NiPointer<T> &spSmartPointerOut) throw();
};
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    const BSPointerHandle<T> &aHandle, NiPointer<T> &spSmartPointerOut) throw() {
  const unsigned int iBits = aHandle.uiHandle;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry &rEntry =
        BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) ||
        (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (static_cast<unsigned int>(spSmartPointerOut.pObject->uiRefCount) >>
         11) != iIndex) {
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.pObject != 0;
}

template <class T> class BSPointerHandleSmartPointer : public NiPointer<T> {
public:
  BSPointerHandleSmartPointer(const BSPointerHandle<T> &aHandle) throw() {
    BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(aHandle,
                                                                       *this);
  }
};

class NiPoint3 {
public:
  float x, y, z;
  NiPoint3() {}
  NiPoint3(const NiPoint3 &pt) : x(pt.x), y(pt.y), z(pt.z) {}
  NiPoint3 &operator=(const NiPoint3 &pt) {
    x = pt.x;
    y = pt.y;
    z = pt.z;
    return *this;
  }
  NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
  NiPoint3 operator-(const NiPoint3 &pt) const {
    return NiPoint3(x - pt.x, y - pt.y, z - pt.z);
  }
  float Length() const { return sqrtf(x * x + y * y + z * z); }
};
__declspec(align(16)) class NiPoint3A : public NiPoint3 {
public:
  NiPoint3A() {}
  NiPoint3A(const NiPoint3 &pt) : NiPoint3(pt) {}
  NiPoint3A(const NiPoint3A &pt) { _mm_store_ps(&x, _mm_load_ps(&pt.x)); }
  explicit NiPoint3A(__m128 v) { _mm_store_ps(&x, v); }
  NiPoint3A operator-() const {
    return NiPoint3A(_mm_sub_ps(_mm_setzero_ps(), _mm_load_ps(&x)));
  }
};

class TESForm {
public:
  virtual ~TESForm();
  char formData[12];
  unsigned formID;
  char formFlags[2];
  unsigned char cFormType;
};
struct TESModelMethods {
  void *lifetime[7];
  const char *(*GetModel)(const void *);
};
class TESModel {
public:
  TESModelMethods *methods;
  char modelData[0x28];
  const char *GetModel() const throw() { return methods->GetModel(this); }
};
class BGSImpactData : public TESForm, public TESModel {
public:
  enum ORIENTATION : int;
  float fEffectDuration;
  ORIENTATION eOrient;
  char impactFields[0x38];
  BGSHazard *pHazard;
};
class BGSMaterialType {
public:
  char formData[0x60];
  BSFixedString *materialNameStorage;
  const BSFixedString &GetName() const {
    return *reinterpret_cast<const BSFixedString *>(&materialNameStorage);
  }
};
struct MagicItemMethods {
  void *formMethods[105];
  int (*GetCastingType)(const MagicItem *);
};
class MagicItem : public TESForm {
public:
  int GetCastingType() const throw() {
    return (*reinterpret_cast<MagicItemMethods *const *>(this))
        ->GetCastingType(this);
  }
};
class ActorCause {
public:
  BSPointerHandle<Actor> hActor;
  const BSPointerHandle<Actor> &GetActor() const { return hActor; }
};
struct RefMethods {
  void *formMethods[102];
  ActorCause *(*GetActorCause)(const TESObjectREFR *);
  void *moreMethods[37];
  NiAVObject *(*Get3D)(const TESObjectREFR *);
};
class TESBoundObject : public TESForm {};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char refData[0x88];
  TESObjectCELL *pParentCell;
  char refData2[0x20];
  TESBoundObject *pObjectReference;
  char refData3[0x28];
  BSPointerHandle<TESObjectREFR> GetHandle() throw();
  const char *GetBaseFullName() const throw();
  ActorCause *GetActorCause() const throw() {
    return (*reinterpret_cast<RefMethods *const *>(this))->GetActorCause(this);
  }
  NiAVObject *Get3D() const throw() {
    return (*reinterpret_cast<RefMethods *const *>(this))->Get3D(this);
  }
};
class Actor : public TESObjectREFR {
public:
  char actorData[0x1f0];
  AIProcess *pCurrentProcess;
};
inline Actor *AsActor(TESObjectREFR *obj) {
  return obj ? (obj->cFormType == 65 ? static_cast<Actor *>(obj) : 0) : 0;
}
class BGSProjectile : public TESBoundObject {
public:
  char projectileData[0xe0];
  float fForce;
};
class NiCamera {
public:
  char objectData[0xa0];
  NiPoint3 kWorldTranslate;
};
class TESObjectWEAP : public TESBoundObject {
public:
  struct InstanceData {
    char instanceFields[0x58];
    BGSImpactDataSet *pImpactDataSet;
  };
  char weaponFields[0x178];
  InstanceData weaponData;
};
template <class T> struct BGSObjectInstanceT {
  T *pObject;
  typename T::InstanceData *spInstanceData;
};

struct ImpactSoundData {
  BGSImpactData *pImpactData;
  const NiPoint3 *pLocation;
  NiAVObject *pObjectToFollow;
  void *pSound1;
  void *pSound2;
  bool bPlaySound1;
  bool bPlaySound2;
  bool bPlayedSound;
  void *pMovementData;
  ImpactSoundData(BGSImpactData *apImpactData, const NiPoint3 *apLocation)
      : pImpactData(apImpactData), pLocation(apLocation), pObjectToFollow(0),
        pSound1(0), pSound2(0), bPlaySound1(true), bPlaySound2(false),
        bPlayedSound(false), pMovementData(0) {}
};
struct ImpactSoundDebugData {};
extern NiPoint3 NiPoint3_ZERO;
struct SpawnData {
  BGSHazard *pHazard;
  TESObjectCELL *pCell;
  NiPoint3 kLocation;
  NiPoint3 kContactNormal;
  NiPoint3 kAngle;
  ActorCause *pActorCause;
  float fMagnitude;
  float fRadius;
  float fLifetime;
  bool bHostile;
  bool bFlag1;
  bool bFlag2;
  SpawnData()
      : kAngle(NiPoint3_ZERO), pActorCause(0), fMagnitude(0.0f), fRadius(0.0f), fLifetime(0.0f),
        bHostile(false), bFlag1(false), bFlag2(false) {}
};

extern BGSImpactDataSet *EffectSetting_GetImpactDataSet(EffectSetting *self, bool abDualCasting) throw();
extern BGSMaterialType *BGSMaterialType_GetMaterialFromID(unsigned int auiID) throw();
extern BGSImpactData *BGSImpactDataSet_GetImpactData_BGSMaterialType(BGSImpactDataSet *self,
                                    const BGSMaterialType *apType) throw();
extern int BGSImpactData_GetSoundLevelValue(const BGSImpactData *self) throw();
extern void AIProcess_SetActorsDetectionEvent(AIProcess *self, Actor *apActor,
                          const NiPoint3 &arLocation, int aiSoundLevel,
                          TESObjectREFR *apRef) throw();
extern NiCamera *Main_WorldRootCamera() throw();
extern const BSFixedString &BSFixedString_QEmptyString() throw();
extern void TESObjectREFR_Events_SendHit(const NiPointer<TESObjectREFR> &ahTarget,
                          const NiPointer<TESObjectREFR> &ahCause,
                          unsigned int auiSourceFormID,
                          unsigned int auiProjectileFormID,
                          const BSFixedString &arMaterial) throw();
extern void BGSImpactData_CalculateOrientationVector(BGSImpactData::ORIENTATION aeOrientation,
                          const NiPoint3A &arProjectileMovement,
                          const NiPoint3A &arSurfaceNormal, bool abBackface,
                          NiPoint3A &arOrientationVec) throw();
extern void BSUtilities_GetRotationZToVectorTranspose(const NiPoint3A &apVector, NiMatrix3 &arResult) throw();
extern BSTempEffectParticle *BSTempEffectParticle_Spawn_NiMatrix3(TESObjectCELL *apCell,
                                           float afLifetime,
                                           const char *apParticleFilename,
                                           const NiMatrix3 &aRotation,
                                           const NiPoint3 &aPosition,
                                           float afScale, unsigned int auiFlags,
                                           NiAVObject *apFollowObject) throw();
extern BSTempEffectParticle *BSTempEffectParticle_Spawn(TESObjectCELL *apCell,
                                           float afLifetime,
                                           const char *apParticleFilename,
                                           const NiPoint3 &aVector,
                                           const NiPoint3 &aPosition,
                                           float afScale, unsigned int aiFlags,
                                           NiAVObject *apFollowObject) throw();
extern void NVFlex_SpawnDebrisFromImpact(TESObjectCELL *cell, const char *collideeName,
                          float force, float decalSize, const char *nifName,
                          const BSFixedString &matName, const NiPoint3 &hitLoc,
                          const NiPoint3 &n) throw();
extern bool BGSImpactManager_PlayImpactDataSounds(BGSImpactManager *self, ImpactSoundData &arSD,
                          const ImpactSoundDebugData &arDD) throw();
extern void SpawnData_InheritAndScale(SpawnData *self, MagicItem *apSpell,
                          EffectSetting *apEffect, bool abDualCast,
                          float afScale) throw();
extern Hazard *Hazard_Spawn(const SpawnData &arSpawnData) throw();

extern BGSImpactManager *BSTSingletonSDMBase_pinstanceS_BGSImpactManager;
extern float fGunParticleCameraDistance_uValue_str;
extern float appTimer_fDelta;
extern unsigned hPlayer_2;
extern float fHitEffectThresholdSevere_uValue_str;
extern float fHitEffectThresholdMod_uValue_str;
extern int Main_iSceneIsComplex;
extern const char str_empty[];

class NiLight;
class BGSExplosion;
class Projectile : public TESObjectREFR {
public:
  class ImpactData {
  public:
    char impactFields[0x4c];
    float fDecalSize;
    char impactFields2[10];
    bool bEffectSpawned;
    bool bBackface;
  };
  char projectileFields[0x70];
  NiPoint3 MovementDirection;
  NiPoint3 Velocity;
  NiLight* spLight;
  ActorCause* spActorCause;
  BSPointerHandle<TESObjectREFR> hShooter;
  BSPointerHandle<TESObjectREFR> hDesiredTarget;
  char sounds[16];
  BGSExplosion* pExplosion;
  MagicItem *pSpell;
  int eCastingSource;
  EffectSetting *pAVEffect;
  char artFields[0x38];
  float fPower;
  char flightFields[0x1c];
  BGSObjectInstanceT<TESObjectWEAP> WeaponSource;
  char ammoFields[0x18];
  unsigned __int64 uiFlags;

  bool QDualCast() const { return ((uiFlags >> 28) & 1) != 0; }
  BGSImpactDataSet *GetImpactDataSet() const {
    BGSImpactDataSet *pset = 0;
    if (WeaponSource.pObject) {
      pset = WeaponSource.spInstanceData
                 ? WeaponSource.spInstanceData->pImpactDataSet
                 : WeaponSource.pObject->weaponData.pImpactDataSet;
    } else if (pAVEffect) {
      pset = EffectSetting_GetImpactDataSet(pAVEffect, QDualCast());
    }
    return pset;
  }
  void ApplyDecals(const NiPoint3 &arContactPoint,
                   const NiPoint3 &arContactNormal, unsigned int aeMaterial,
                   bool abPermanent, BGSImpactData *apImpactData,
                   BGSDecalGroup *apDecalGroup, bool abForceAdd,
                   ImpactData *apImpactInstance) throw();

protected:
  void SpawnCollisionEffects(TESObjectREFR *apCollidee,
                             const NiPoint3 &arContactPoint,
                             const NiPoint3 &arContactNormal,
                             unsigned int aeMaterial,
                             bool abRotateToProjectileDirection,
                             ImpactData *apImpactInstance);
};

// src: PC_PDB_2019 0x140fd58a0
void Projectile::SpawnCollisionEffects(TESObjectREFR *apCollidee,
                                       const NiPoint3 &arContactPoint,
                                       const NiPoint3 &arContactNormal,
                                       unsigned int aeMaterial,
                                       bool abRotateToProjectileDirection,
                                       ImpactData *apImpactInstance) {
  if (apImpactInstance) {
    if (apImpactInstance->bEffectSpawned)
      return;
    apImpactInstance->bEffectSpawned = true;
  }

  BGSImpactDataSet *pimpactSet = GetImpactDataSet();
  BGSMaterialType *pmaterial = BGSMaterialType_GetMaterialFromID(aeMaterial);
  BGSImpactData *pimpact =
      (pimpactSet && pmaterial) ? BGSImpactDataSet_GetImpactData_BGSMaterialType(pimpactSet, pmaterial) : 0;

  if (pimpact) {
    ActorCause *pcause = GetActorCause();
    BSPointerHandle<Actor> hactorCause =
        pcause ? pcause->GetActor() : BSPointerHandle<Actor>();
    NiPointer<Actor> spactorCause;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hactorCause, spactorCause);
    if (spactorCause) {
      AIProcess *pprocess = spactorCause->pCurrentProcess;
      if (pprocess)
        AIProcess_SetActorsDetectionEvent(pprocess, spactorCause, arContactPoint,
                      BGSImpactData_GetSoundLevelValue(pimpact), 0);
    }
  }

  if (AsActor(apCollidee) && !pSpell)
    return;

  NiPoint3 kcameraDiff = arContactPoint - Main_WorldRootCamera()->kWorldTranslate;
  float fmaxDistance = fGunParticleCameraDistance_uValue_str;
  unsigned int uiskip;
  if (hShooter.uiHandle != hPlayer_2 && appTimer_fDelta >= fHitEffectThresholdSevere_uValue_str)
    uiskip = 12;
  else
    uiskip = appTimer_fDelta >= fHitEffectThresholdMod_uValue_str ? 4 : 0;
  if (Main_iSceneIsComplex ||
      kcameraDiff.Length() > fmaxDistance / (float)((uiskip >> 2) + 1))
    uiskip |= 3;

  if (apCollidee) {
    unsigned int uisourceID = 0;
    if (WeaponSource.pObject)
      uisourceID = WeaponSource.pObject->formID;
    else if (pSpell)
      uisourceID = pSpell->formID;
    ActorCause *pcause = GetActorCause();
    BSPointerHandle<Actor> hactorCause =
        pcause ? pcause->GetActor() : BSPointerHandle<Actor>();
    NiPointer<Actor> spactorCause;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hactorCause, spactorCause);
    BSPointerHandle<TESObjectREFR> hrefrCause =
        spactorCause ? BSPointerHandle<TESObjectREFR>(spactorCause->GetHandle())
                     : BSPointerHandle<TESObjectREFR>();
    NiPointer<TESObjectREFR> sprefrCause;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hrefrCause, sprefrCause);
    BSPointerHandleSmartPointer<TESObjectREFR> htarget(apCollidee->GetHandle());
    TESObjectREFR_Events_SendHit(htarget, sprefrCause, uisourceID,
                  pObjectReference->formID,
                  pmaterial ? pmaterial->GetName() : BSFixedString_QEmptyString());
  }

  if (!pimpact)
    return;

  if (!(uiskip & 10))
    ApplyDecals(arContactPoint, arContactNormal, aeMaterial, false, pimpact, 0,
                false, apImpactInstance);
  float fdecalSize = 0.0f;

  if (!(uiskip & 8)) {
    const char *pmodel = pimpact->GetModel();
    if (pmodel && *pmodel) {
      bool bbackface = apImpactInstance ? apImpactInstance->bBackface : false;
      NiPoint3A impactEffectVector;
      BGSImpactData_CalculateOrientationVector(pimpact->eOrient, MovementDirection, arContactNormal,
                    bbackface, impactEffectVector);
      NiAVObject *pfollow = apCollidee ? apCollidee->Get3D() : 0;
      if (abRotateToProjectileDirection) {
        NiMatrix3 particleRot;
        BSUtilities_GetRotationZToVectorTranspose(impactEffectVector, particleRot);
        BSTempEffectParticle_Spawn_NiMatrix3(pParentCell, pimpact->fEffectDuration, pmodel,
                      particleRot, arContactPoint, 1.0f, 7, pfollow);
      } else {
        BSTempEffectParticle_Spawn(pParentCell, pimpact->fEffectDuration, pmodel,
                      impactEffectVector, arContactPoint, 1.0f, 7, pfollow);
      }
      const BSFixedString &matName =
          pmaterial ? pmaterial->GetName() : BSFixedString_QEmptyString();
      float fforce = static_cast<BGSProjectile *>(pObjectReference)->fForce;
      if (apImpactInstance)
        fdecalSize = apImpactInstance->fDecalSize;
      NiPoint3 spawnNorm = bbackface ? -impactEffectVector : impactEffectVector;
      NVFlex_SpawnDebrisFromImpact(pParentCell,
                    apCollidee ? apCollidee->GetBaseFullName() : str_empty,
                    fforce, fdecalSize, pmodel, matName, arContactPoint,
                    spawnNorm);
    }
  }

  if (!(uiskip & 1)) {
    ImpactSoundData soundData(pimpact, &arContactPoint);
    ImpactSoundDebugData debugData;
    BGSImpactManager_PlayImpactDataSounds(BSTSingletonSDMBase_pinstanceS_BGSImpactManager, soundData, debugData);
  }

  if (pimpact->pHazard && pParentCell) {
    SpawnData spawnData;
    spawnData.pHazard = pimpact->pHazard;
    spawnData.pCell = pParentCell;
    spawnData.kLocation = arContactPoint;
    spawnData.kContactNormal = arContactNormal;
    spawnData.pActorCause = GetActorCause();
    spawnData.bHostile = pSpell ? pSpell->GetCastingType() != 2 : true;
    SpawnData_InheritAndScale(&spawnData, pSpell, pAVEffect, QDualCast(), fPower);
    Hazard_Spawn(spawnData);
  }
}
}   // namespace ns_Projectile_SpawnCollisionEffects

// @f4 0x140fd7090  game/ai/combat/Projectile.cpp:5419
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_Projectile_ComputeCastInfo {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS

enum COL_LAYER : int;

class BGSProjectile
{
public:
    COL_LAYER GetCollisionLayer() const;
};

class hknpBSWorld
{
public:
    uint8_t pad00[0x1C0];
    __m128 broadphaseLowerExtent;
    __m128 broadphaseUpperExtent;
};

class bhkWorld
{
public:
    uint8_t pad00[0x60];
    hknpBSWorld* spWorldNP;

    void GetOrigin(NiPoint3& origin) const;
};

class Projectile;

struct ProjectileVTable
{
    uint8_t pad00[0x700];
    unsigned int (*GetCollisionGroup)(Projectile const*);
};

class Projectile
{
public:
    void ComputeCastInfo(bhkWorld const& arWorld, NiPoint3A& arOrigin,
                         NiPoint3A& arLength, CFilter& arFilter) const;

private:
    ProjectileVTable const* vtable;
    uint8_t pad08[0xB8];
    NiPoint3A Angle;
    NiPoint3A Position;
    BGSProjectile* pProjectileBase;
    uint8_t padE8[0x138];
    float fRange;
    uint8_t pad224[0x30];
    float fDistanceMoved;
    float fMovementDelta;
    float fScale;
    uint64_t uiFlags;
};

namespace DirectX
{
    struct __declspec(align(16)) XMVECTORF32
    {
        __m128 v;
    };

    extern XMVECTORF32 const g_XMOne;
}

extern __m128 vHk2BSScaleSC_Projectile;

static inline float MaxFloat(float a, float b)
{
    return a > b ? a : b;
}

// src: PC_PDB_2019 0x140fd7090
void Projectile::ComputeCastInfo(bhkWorld const& arWorld, NiPoint3A& arOrigin,
                                 NiPoint3A& arLength, CFilter& arFilter) const
{
    arOrigin = Position;

    NiMatrix3 rot;
    rot.FromEulerAnglesZYX(Angle.z, 0.0f, Angle.x);

    NiPoint3 dir(rot.m_pEntry[1].v.x, rot.m_pEntry[1].v.y, rot.m_pEntry[1].v.z);
    dir.Unitize();

    arFilter.uiFilter = 0;
    const unsigned int layer = static_cast<unsigned int>(pProjectileBase->GetCollisionLayer());
    arFilter.uiFilter &= ~0x7Fu;
    arFilter.uiFilter |= layer & 0x7Fu;
    const unsigned int group = vtable->GetCollisionGroup(this);
    reinterpret_cast<uint16_t*>(&arFilter.uiFilter)[1] = 0;
    arFilter.uiFilter |= group << 16;

    const float dist = (uiFlags & 1) ? (fRange - fDistanceMoved) : fMovementDelta;
    arLength.z = dir.z * dist;
    arLength.y = dir.y * dist;
    arLength.x = dir.x * dist;

    __declspec(align(16)) NiPoint3A kbroadphaseCenter;
    arWorld.GetOrigin(kbroadphaseCenter);

    hknpBSWorld const* world = arWorld.spWorldNP;
    if (!world)
        return;

    const __m128 kbroadphaseUpperExtent = _mm_mul_ps(world->broadphaseUpperExtent, vHk2BSScaleSC_Projectile);
    const __m128 kbroadphaseLowerExtent = _mm_mul_ps(world->broadphaseLowerExtent, vHk2BSScaleSC_Projectile);
    const __m128 half = _mm_div_ps(DirectX::g_XMOne.v, _mm_set1_ps(2.0f));
    const __m128 kbroadphaseDiagonal = _mm_mul_ps(half, _mm_sub_ps(kbroadphaseUpperExtent, kbroadphaseLowerExtent));
    const __m128 koriginFromBroadphaseCenter = _mm_sub_ps(arOrigin, kbroadphaseCenter);

    const float maxOriginYZ = MaxFloat(
        fabsf(koriginFromBroadphaseCenter.m128_f32[1] / kbroadphaseDiagonal.m128_f32[1]),
        fabsf(koriginFromBroadphaseCenter.m128_f32[2] / kbroadphaseDiagonal.m128_f32[2]));
    const float maxOrigin = MaxFloat(
        fabsf(koriginFromBroadphaseCenter.m128_f32[0] / kbroadphaseDiagonal.m128_f32[0]),
        maxOriginYZ);
    if (maxOrigin > 1.0f)
        return;

    const float invDiagX = 1.0f / kbroadphaseDiagonal.m128_f32[0];
    const __m128 kend = _mm_add_ps(arLength, arOrigin);
    const float endX = kend.m128_f32[0] - kbroadphaseCenter.x;
    const float ey = fabsf((kend.m128_f32[1] - kbroadphaseCenter.y) / kbroadphaseDiagonal.m128_f32[1]);
    const float ez = fabsf((kend.m128_f32[2] - kbroadphaseCenter.z) / kbroadphaseDiagonal.m128_f32[2]);
    const float maxEndYZ = MaxFloat(ey, ez);
    const float maxEnd = MaxFloat(
        fabsf(endX * invDiagX),
        maxEndYZ);
    if (!(maxEnd > 1.0f))
        return;

    if (arLength.x + arOrigin.x > kbroadphaseUpperExtent.m128_f32[0])
        arLength = _mm_mul_ps(_mm_set1_ps((kbroadphaseUpperExtent.m128_f32[0] - arOrigin.x) / arLength.x), arLength);

    if (arLength.y + arOrigin.y > kbroadphaseUpperExtent.m128_f32[1])
        arLength = _mm_mul_ps(_mm_set1_ps((kbroadphaseUpperExtent.m128_f32[1] - arOrigin.y) / arLength.y), arLength);

    if (arLength.z + arOrigin.z > kbroadphaseUpperExtent.m128_f32[2])
        arLength = _mm_mul_ps(_mm_set1_ps((kbroadphaseUpperExtent.m128_f32[2] - arOrigin.z) / arLength.z), arLength);

    if (!(arLength.x + arOrigin.x >= kbroadphaseLowerExtent.m128_f32[0]))
        arLength = _mm_mul_ps(_mm_set1_ps((kbroadphaseLowerExtent.m128_f32[0] - arOrigin.x) / arLength.x), arLength);

    if (!(arLength.y + arOrigin.y >= kbroadphaseLowerExtent.m128_f32[1]))
        arLength = _mm_mul_ps(_mm_set1_ps((kbroadphaseLowerExtent.m128_f32[1] - arOrigin.y) / arLength.y), arLength);

    if (!(arLength.z + arOrigin.z >= kbroadphaseLowerExtent.m128_f32[2]))
        arLength = _mm_mul_ps(_mm_set1_ps((kbroadphaseLowerExtent.m128_f32[2] - arOrigin.z) / arLength.z), arLength);
}
}   // namespace ns_Projectile_ComputeCastInfo
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
