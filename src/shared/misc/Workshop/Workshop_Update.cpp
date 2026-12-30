#include <string.h>
#define NDEBUG
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define HKMASKALIGN_SPECIAL_MEMBERS
#define HKVOLATILE_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT4_SPECIAL_MEMBERS
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_Workshop
#include "f4_common.h"
#include <float.h>
#include <math.h>
#include <intrin.h>
#include <DirectXMath.h>
#include "hkPlanarPrelude.h"
#include "BSTArray.h"
#include "BSTAlignedHeapArrayAllocator_16.h"
#include "BSTEventSink.h"
#include "BSTSmallArrayHeapAllocator_112.h"
#include "BSTSmallArrayHeapAllocator_16.h"
#include "BSTSmallArrayHeapAllocator_176.h"
#include "BSTSmallArrayHeapAllocator_24.h"
#include "BSTSmallArrayHeapAllocator_4.h"
#include "BSTSmallArrayHeapAllocator_48.h"
#include "BSTSmallArrayHeapAllocator_8.h"
#include "BSSpinLock.h"
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "BSFixedString.h"
#include "MemoryManager.h"
#include "BSExtraData.h"
#include "types/ActiveEffect.h"
#include "types/ActorMagicCaster.h"
#include "types/ActorMover.h"
template <class T>
class BSTArrayConstIterator
{
public:
  BSTArrayConstIterator(T* p = nullptr) : pCur(p) {}
  ~BSTArrayConstIterator() {}
  const T& operator*() const { return *pCur; }
  BSTArrayConstIterator& operator++() { ++pCur; return *this; }
  bool operator!=(const BSTArrayConstIterator& rhs) const { return pCur != rhs.pCur; }
protected:
  T* pCur;
};
template <class T>
class BSTArrayIterator : public BSTArrayConstIterator<T>
{
public:
  BSTArrayIterator(T* p = nullptr) : BSTArrayConstIterator<T>(p) {}
  T& operator*() const { return *this->pCur; }
  BSTArrayIterator& operator++() { ++this->pCur; return *this; }
};
#include "BSTArray_inst.h"
template <class T, class TAlloc> inline bool BSTArrEmpty(const BSTArray<T, TAlloc>& a) { return a.size == 0; }
template <class T, class TAlloc> inline uint32_t BSTArrSize(const BSTArray<T, TAlloc>& a) { return a.size; }
template <class T, class TAlloc> inline T* BSTArrBuf(BSTArray<T, TAlloc>& a) { return static_cast<T*>(a.QBuffer()); }
template <class T, class TAlloc> inline const T* BSTArrBuf(const BSTArray<T, TAlloc>& a) { return a.QBuffer(); }
template <class T, class TAlloc> inline void BSTArrClear(BSTArray<T, TAlloc>& a) { if (a.QBuffer()) { a.Deallocate(); a.size = 0; } }
template <class T, class TAlloc> inline BSTArrayIterator<T> begin(BSTArray<T, TAlloc>& a) { return BSTArrayIterator<T>(a.size == 0 ? nullptr : BSTArrBuf(a)); }
template <class T, class TAlloc> inline BSTArrayIterator<T> end(BSTArray<T, TAlloc>& a) { return BSTArrayIterator<T>(a.size == 0 ? nullptr : BSTArrBuf(a) + a.size); }
template <class T, class TAlloc> inline BSTArrayConstIterator<T> begin(const BSTArray<T, TAlloc>& a) { return BSTArrayConstIterator<T>(a.size == 0 ? nullptr : const_cast<T*>(BSTArrBuf(a))); }
template <class T, class TAlloc> inline BSTArrayConstIterator<T> end(const BSTArray<T, TAlloc>& a) { return BSTArrayConstIterator<T>(a.size == 0 ? nullptr : const_cast<T*>(BSTArrBuf(a)) + a.size); }

#include "BSSimpleList.h"
#include "Setting.h"
#include "NiPointer.h"
#include "NiPoint3.h"
template<int V0, int V1> class BSUntypedPointerHandle;
template<> class BSUntypedPointerHandle<21, 5>
{
public:
  BSUntypedPointerHandle() : iBits(0) {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle& arOther) : iBits(arOther.iBits) {}
  bool operator==(const BSUntypedPointerHandle<21, 5>& kRhs) const { return iBits == kRhs.iBits; }
  bool operator!=(const BSUntypedPointerHandle<21, 5>& kRhs) const { return iBits != kRhs.iBits; }
  unsigned int iBits;
  static const BSUntypedPointerHandle<21, 5> hNull;
};
template<class T0, class T1> class BSPointerHandle : public T1
{
public:
  BSPointerHandle() {}
  BSPointerHandle(const BSPointerHandle& arOther) : T1(arOther) {}
  BSPointerHandle(const T1& arOther) : T1(arOther) {}
  BSPointerHandle& operator=(const T1& arOther) { this->iBits = arOther.iBits; return *this; }
};
#include "TESForm.h"
#include "BSHandleRefObject.h"
#include "BSTEventSource.h"
#include "IAnimationGraphManagerHolder.h"
#include "IKeywordFormBase.h"
#include "ActorValueOwner.h"
#include "BSTSmartPointer_ExtraDataList_BSTSmartPointerIntrusiveRefCoun_02fcbc.h"
#include "ACTOR_CRITICAL_STAGE.h"
#include "AITimeStamp.h"
#include "ActorState.h"
#include "ActorValueStorage.h"
#include "BSNonReentrantSpinLock.h"
#include "BSTSmallArray_SpellItem_1.h"
#include "BSTSmartPointer_BipedAnim_BSTSmartPointerIntrusiveRefCount.h"
#include "BSTSmartPointer_MovementControllerNPC_BSTSmartPointerIntrusiv_ceab66.h"
#include "IPostAnimationChannelUpdateFunctor.h"
#include "BSTSmartPointer_ActiveEffect_BSTSmartPointerIntrusiveRefCount.h"
class Actor;
class EffectItem;
class MagicItem;
class TESBoundObject;
class TESObjectREFR;
class MagicTarget
{
public:
  struct AddTargetData;
  struct SpellDispelData
  {
    const MagicItem* pSpell;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hCaster;
    BSTSmartPointer<ActiveEffect, ::BSTSmartPointerIntrusiveRefCount> spActiveEffect;
    MagicTarget::SpellDispelData* pNext;
  };
  virtual ~MagicTarget();
  virtual bool AddTarget(MagicTarget::AddTargetData& arData);
  virtual TESObjectREFR* GetTargetStatsObject();
  virtual bool MagicTargetIsActor();
  virtual void unresolved_vfunc_4();
  virtual void InvalidateCommandedActorEffect(ActiveEffect*);
  virtual void unresolved_vfunc_6();
  virtual void unresolved_vfunc_7();
  virtual float CheckResistance(MagicItem const*, EffectItem*, TESBoundObject*) const;
protected:
  virtual void EffectActiveStatusChanged(ActiveEffect*);
  virtual void EffectRemoved(ActiveEffect*);
  virtual bool CheckAbsorb(Actor*, MagicItem*, EffectItem const*);
public:
  virtual void unresolved_vfunc_12();
  MagicTarget::SpellDispelData* pPostUpdateDispelList;
  unsigned char ucFlags;
  unsigned char pad_0011[0x7];
};
#include "Modifiers.h"

class __declspec(align(16)) NiPoint3A : public NiPoint3
{
public:
  NiPoint3A() {}
  NiPoint3A(const NiPoint3& pt) { x = pt.x; y = pt.y; z = pt.z; }
  NiPoint3A(float fx, float fy, float fz) { x = fx; y = fy; z = fz; }
  __forceinline NiPoint3A(const __m128& kV) { DirectX::XMStoreFloat4A(reinterpret_cast<DirectX::XMFLOAT4A*>(&x), kV); }
  __forceinline const NiPoint3A& operator=(const NiPoint3& pt) { x = pt.x; y = pt.y; z = pt.z; return *this; }
  __forceinline const NiPoint3A& operator=(const NiPoint3A& pt) { DirectX::XMStoreFloat4A(reinterpret_cast<DirectX::XMFLOAT4A*>(&x), DirectX::XMLoadFloat4A(reinterpret_cast<const DirectX::XMFLOAT4A*>(&pt.x))); return *this; }
  __forceinline const NiPoint3A& operator=(const __m128& kV) { DirectX::XMStoreFloat4A(reinterpret_cast<DirectX::XMFLOAT4A*>(&x), kV); return *this; }
  __forceinline operator __m128() const { return DirectX::XMLoadFloat4A(reinterpret_cast<const DirectX::XMFLOAT4A*>(&x)); }
  NiPoint3A operator+(const NiPoint3A& pt) const { return NiPoint3A(_mm_add_ps(*this, pt)); }
  NiPoint3A operator-(const NiPoint3A& pt) const { return NiPoint3A(_mm_sub_ps(*this, pt)); }
  NiPoint3A operator*(float fScalar) const { using namespace DirectX; return NiPoint3A(XMVectorMultiply(XMLoadFloat4A(reinterpret_cast<const XMFLOAT4A*>(&x)), XMVectorReplicate(fScalar))); }
  NiPoint3A& operator+=(const NiPoint3A& pt) { using namespace DirectX; XMStoreFloat4A(reinterpret_cast<XMFLOAT4A*>(&x), XMVectorAdd(static_cast<XMVECTOR>(*this), static_cast<XMVECTOR>(pt))); return *this; }
  unsigned char pad_000c[0x4];
};

class __declspec(align(16)) NiPoint4
{
public:
  struct NiPoint4Struct
  {
    float x;
    float y;
    float z;
    float w;
  };
  union
  {
    NiPoint4Struct v;
    float m_pt[4];
    __m128 m_quad;
  };
  bool CloseEnough(const NiPoint4& kPt, float fEps) const;
  NiPoint4() {}
  void Set(float afX, float afY, float afZ, float afW) { v.x = afX; v.y = afY; v.z = afZ; v.w = afW; }
  __forceinline const float& operator[](unsigned int i) const { return m_pt[i]; }
  __forceinline NiPoint4(const __m128& kV) { DirectX::XMStoreFloat4A(reinterpret_cast<DirectX::XMFLOAT4A*>(m_pt), kV); }
  __forceinline operator __m128() const { return DirectX::XMLoadFloat4A(reinterpret_cast<const DirectX::XMFLOAT4A*>(m_pt)); }
  __forceinline NiPoint4& operator=(const __m128& kV) { DirectX::XMStoreFloat4A(reinterpret_cast<DirectX::XMFLOAT4A*>(m_pt), kV); return *this; }
  const NiPoint4& operator=(const NiPoint4& arPt) { Set(arPt.v.x, arPt.v.y, arPt.v.z, arPt.v.w); return *this; }
};

class NiMatrix3
{
public:
  NiMatrix3() {}

  __forceinline NiMatrix3(const __m128& r0, const __m128& r1, const __m128& r2)
  {
    m_pEntry[0] = r0;
    m_pEntry[1] = r1;
    m_pEntry[2] = r2;
  }
  __forceinline const float& GetEntry(unsigned int uiRow, unsigned int uiCol) const { return m_pEntry[uiCol].m_pt[uiRow]; }
  __forceinline NiPoint3 operator*(const NiPoint3& pt) const {
    NiPoint3 kResult;
    kResult.x = pt.x * GetEntry(0, 0) + pt.y * GetEntry(0, 1) + pt.z * GetEntry(0, 2);
    kResult.y = pt.x * GetEntry(1, 0) + pt.y * GetEntry(1, 1) + pt.z * GetEntry(1, 2);
    kResult.z = pt.x * GetEntry(2, 0) + pt.y * GetEntry(2, 1) + pt.z * GetEntry(2, 2);
    return kResult;
  }
  __forceinline const float& GetRowEntry(unsigned int uiRow, unsigned int uiCol) const { return m_pEntry[uiCol][uiRow]; }
  __forceinline NiPoint3A TransformVector(const NiPoint3& pt) const {
    return NiPoint3A(
      pt.x * GetRowEntry(0, 0) + pt.y * GetRowEntry(0, 1) + pt.z * GetRowEntry(0, 2),
      pt.x * GetRowEntry(1, 0) + pt.y * GetRowEntry(1, 1) + pt.z * GetRowEntry(1, 2),
      pt.x * GetRowEntry(2, 0) + pt.y * GetRowEntry(2, 1) + pt.z * GetRowEntry(2, 2));
  }
  NiMatrix3 operator*(const NiMatrix3& mat) const;
  bool Inverse(NiMatrix3& kInverse) const;
  void FromEulerAnglesZXY(float fZAngle, float fXAngle, float fYAngle);
  bool ToEulerAnglesZXY(float& rfZAngle, float& rfXAngle, float& rfYAngle) const;

  NiPoint4 m_pEntry[3];
};

class NiTransform
{
public:
  NiTransform() { m_fScale = 1.0f; }
  // Q14: copied as two aligned 32 byte halves, rows 0 and 1, then row 2 with the translation and scale
  __forceinline NiTransform(const NiTransform& r) { memcpy(this, &r, 32); memcpy(&m_Rotate.m_pEntry[2], &r.m_Rotate.m_pEntry[2], 32); }
  __forceinline NiTransform& operator=(const NiTransform& r)
  {
    _mm_store_ps(m_Rotate.m_pEntry[0].m_pt, _mm_load_ps(r.m_Rotate.m_pEntry[0].m_pt));
    _mm_store_ps(m_Rotate.m_pEntry[1].m_pt, _mm_load_ps(r.m_Rotate.m_pEntry[1].m_pt));
    _mm_store_ps(m_Rotate.m_pEntry[2].m_pt, _mm_load_ps(r.m_Rotate.m_pEntry[2].m_pt));
    _mm_store_ps(&m_Translate.x, _mm_load_ps(&r.m_Translate.x));
    return *this;
  }
  NiPoint3A operator*(const NiPoint3& kPoint) const;
  NiTransform operator*(const NiTransform& xform) const;
  void MakeIdentity();

  NiMatrix3 m_Rotate;
  NiPoint3 m_Translate;
  float m_fScale;
};

class TESBoundObject;
struct __declspec(align(16)) OBJ_REFR
{
  NiPoint3A Angle;
  NiPoint3A Location;
  TESBoundObject* pObjectReference;
};

namespace ActorValueEvents { struct ActorValueChangedEvent; }
class BGSInventoryList;
struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
class ExtraDataList;
struct LOADED_REF_DATA;
class TESObjectCELL;
namespace BGSInventoryListEvent { struct Event; }

class NiAVObject;
class TESObjectREFR : public TESForm, public BSHandleRefObject, public BSTEventSink<BSActiveGraphIfInactiveEvent>, public BSTEventSink<BSAnimationGraphEvent>, public BSTEventSink<BGSInventoryListEvent::Event>, public IAnimationGraphManagerHolder, public IKeywordFormBase, public ActorValueOwner, public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
public:
  virtual void _vfn_074();
  virtual void _vfn_075();
  virtual void _vfn_076();
  virtual void _vfn_077();
  virtual void _vfn_078();
  virtual void _vfn_079();
  virtual void _vfn_080();
  virtual void _vfn_081();
  virtual void _vfn_082();
  virtual void _vfn_083();
  virtual void _vfn_084();
  virtual void _vfn_085();
  virtual void _vfn_086();
  virtual void _vfn_087();
  virtual void _vfn_088();
  virtual void _vfn_089();
  virtual void _vfn_090();
  virtual void _vfn_091();
  virtual void _vfn_092();
  virtual void _vfn_093();
  virtual void _vfn_094();
  virtual void _vfn_095();
  virtual void _vfn_096();
  virtual void _vfn_097();
  virtual void _vfn_098();
  virtual void _vfn_099();
  virtual void _vfn_100();
  virtual void _vfn_101();
  virtual void _vfn_102();
  virtual void _vfn_103();
  virtual void _vfn_104();
  virtual void _vfn_105();
  virtual void _vfn_106();
  virtual void _vfn_107();
  virtual void _vfn_108();
  virtual void _vfn_109();
  virtual void _vfn_110();
  virtual void _vfn_111();
  virtual void _vfn_112();
  virtual void _vfn_113();
  virtual void _vfn_114();
  virtual void _vfn_115();
  virtual void _vfn_116();
  virtual void _vfn_117();
  virtual void _vfn_118();
  virtual void _vfn_119();
  virtual void _vfn_120();
  virtual void _vfn_121();
  virtual void _vfn_122();
  virtual void _vfn_123();
  virtual void _vfn_124();
  virtual void _vfn_125();
  virtual void _vfn_126();
  virtual void _vfn_127();
  virtual void _vfn_128();
  virtual void _vfn_129();
  virtual void _vfn_130();
  virtual void _vfn_131();
  virtual void _vfn_132();
  virtual void _vfn_133();
  virtual void _vfn_134();
  virtual void _vfn_135();
  virtual void _vfn_136();
  virtual void _vfn_137();
  virtual void _vfn_138();
  virtual void _vfn_139();
  virtual NiAVObject* Get3D() const;
  virtual void _vfn_141();
  virtual void _vfn_142();
  virtual void _vfn_143();
  virtual void _vfn_144();
  virtual void _vfn_145();
  virtual void _vfn_146();
  virtual NiPoint3 GetBoundMin() const;
  virtual NiPoint3 GetBoundMax() const;
  BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetHandle();
  inline const NiPoint3A& GetLocation() const { return data.Location; }
  inline const NiPoint3A& GetAngle() const { return data.Angle; }
  inline unsigned char GetModelState() const { return eModelState; }
  inline bool Is3DLoaded() const { return eModelState != 1; }
  inline ExtraDataList* GetExtraList() const { return spExtraList.pPtr; }
  inline bool IsInGameFormFlagSet(unsigned short ausFlag) const { return (sInGameFormFlags & ausFlag) != 0; }
  bool IsSpline() const;
  void RegisterWithPrecomputedVisibility() const;
  void StoreRefAttachNodeInitialPosition();
  void GetTransform(NiTransform& arOut) const;
  void SetAngleOnReferenceX(float aX);
  void SetAngleOnReferenceY(float aY);
  void SetAngleOnReferenceZ(float aZ);
  void SetLocationOnReference(const NiPoint3& arLoc);
  BSExtraData* GetExtraData(unsigned char aType) const;
  static TESObjectREFR* FindReferenceFor3D(NiAVObject* apObj);
  TESObjectCELL* pParentCell;
  OBJ_REFR data;
  LOADED_REF_DATA* pLoadedData;
  BGSInventoryList* pInventoryList;
  BSTSmartPointer<ExtraDataList, ::BSTSmartPointerIntrusiveRefCount> spExtraList;
  unsigned short usRefScale;
  unsigned char eModelState;
  bool bPredestroyed;
  unsigned char pad_010c[0x4];
};

class AIProcess;
struct ActorCPMEvent;
class BGSDialogueBranch;
class BGSKeyword;
class BGSLocation;
struct BSMovementDataChangedEvent;
struct BSSubGraphActivationUpdate;
class BSTransformDeltaEvent;
class BipedAnim;
struct CastPowerItem;
class CombatController;
class MagicItem;
class MovementControllerNPC;
class MovementMessageUpdateRequestImmediate;
class Perks;
class SpellItem;
class TESFaction;
class TESPackage;
class TESRace;
class bhkCharacterMoveFinishEvent;
class bhkCharacterStateChangeEvent;
class bhkNonSupportContactEvent;
namespace PerkValueEvents {
  struct PerkEntryUpdatedEvent;
  struct PerkValueChangedEvent;
}

class Actor : public TESObjectREFR, public MagicTarget, public ActorState, public BSTEventSink<BSMovementDataChangedEvent>, public BSTEventSink<BSTransformDeltaEvent>, public BSTEventSink<BSSubGraphActivationUpdate>, public BSTEventSink<bhkCharacterMoveFinishEvent>, public BSTEventSink<bhkNonSupportContactEvent>, public BSTEventSink<bhkCharacterStateChangeEvent>, public IPostAnimationChannelUpdateFunctor, public BSTEventSource<MovementMessageUpdateRequestImmediate>, public BSTEventSource<PerkValueEvents::PerkValueChangedEvent>, public BSTEventSource<PerkValueEvents::PerkEntryUpdatedEvent>, public BSTEventSource<ActorCPMEvent>
{
public:
  float GetEyeLevel() const;
  bool UseScreenSpaceMovement() const;
  bool IsImmobile() const;
  __declspec(align(4)) unsigned char m_uFlags[0x4];
  float fUpdateTargetTimer;
  NiPoint3 EditorLocCoord;
  NiPoint3 EditorLocRot;
  TESForm* pEditorLocForm;
  BGSLocation* pEditorLocation;
  AIProcess* pCurrentProcess;
  ActorMover* pActorMover;
  BGSKeyword* pSpeakingAnimArchType;
  BSTSmartPointer<MovementControllerNPC, ::BSTSmartPointerIntrusiveRefCount> spMovementController;
  TESPackage* pInitialPackage;
  CombatController* pCombatController;
  TESFaction* pVendorFaction;
  ActorValueStorage AVStorage;
  BGSDialogueBranch* pExclusiveBranch;
  ACTOR_CRITICAL_STAGE eCriticalStage;
  BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> > hDialogueItemTarget;
  BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> > hCurrentCombatTarget;
  BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> > hMyKiller;
  float fCheckMyDeadBodyTimer;
  float fVoiceTimer;
  float fVoiceLengthTotal;
  float fUnderWaterTimer;
  int iThiefCrimeStamp;
  int iActionValue;
  float fTimeronAction;
  AITimeStamp fCalculateVendorFactionTimer;
  unsigned int iIntimidateBribeDayStamp;
  float fEquippedWeight;
  BSTSmallArray<SpellItem *,1> AddedSpellsA;
  ActorMagicCaster* pMagicCastersA[4];
  MagicItem* pSelectedSpell[4];
  CastPowerItem* pCastPowerItems;
  TESForm* pSelectedPower;
  TESRace* pRace;
  Perks* pPerks;
  BSTSmartPointer<BipedAnim, ::BSTSmartPointerIntrusiveRefCount> spBiped;
  BSNonReentrantSpinLock AddingToOrRemovingFromScene;
  BSReadWriteLock PerkArrayLock;
  unsigned int uiFlags;
  unsigned int uiMoreFlags;
  Modifiers HealthModifiers;
  Modifiers ActionPointsModifiers;
  Modifiers StaminaModifiers;
  Modifiers RadsModifiers;
  float fLastUpdate;
  unsigned int iLastSeenTime;
  float fArmorRating;
  float fArmorBaseFactorSum;
  unsigned int nVisFlags : 4;
  bool bRaceSwitchPending : 1;
  unsigned char pad_048b[0x5];
};

class AIProcess { public: void ForceFadeToNormal(Actor* apActor); };
#include "Workshop_ContextData.h"
namespace BSConnectPoint { class Parent; }
template<class T0, template<class> class T1> class BSTSmartPointer;
template<class T0> struct BSTSmartPointerIntrusiveRefCount;
class TESObjectREFR;
class hknpShape;
class bhkNPCollisionObject;

template<> class BSTSmartPointer<BSConnectPoint::Parent, ::BSTSmartPointerIntrusiveRefCount>
{
public:
  BSTSmartPointer() : pPtr(nullptr) {}
  BSTSmartPointer(const BSTSmartPointer& arOther);
  ~BSTSmartPointer();
  const BSTSmartPointer& operator=(const BSTSmartPointer& arRhs);
  BSConnectPoint::Parent* operator->() const { return pPtr; }
  operator bool() const { return pPtr != nullptr; }
  BSConnectPoint::Parent* pPtr;   // 0x0
};

namespace Workshop
{
  struct PlacementItemData
  {
    PlacementItemData(TESObjectREFR& arPlacementItem);
    PlacementItemData();
    ~PlacementItemData();
    void Clear();
    void Set(TESObjectREFR& arPlacementItem);

    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hPlacementItem;
    BSTArray<hknpShape*, BSTArrayHeapAllocator> DropProxyA;
    BSTArray<bhkNPCollisionObject*, BSTArrayHeapAllocator> BodyA;
    BSTArray<BSTSmartPointer<BSConnectPoint::Parent, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> SnapPointsA;
    BSTSmartPointer<BSConnectPoint::Parent, ::BSTSmartPointerIntrusiveRefCount> spRecenterPoint;
    hkAabb DropProxyExtents;
    float SinkDepth;
    __forceinline bool HasBodies() const { return !BSTArrEmpty(BodyA); }
    __forceinline bool IsSetFlag() const { return IsSet; }
    __forceinline bool IsClampUp() const { return ClampUp; }
    float ZOffset;
    float IntersectTolerance;
    float SnapPointQueryRadius;
    float ForwardCastZRot;
    float XYBoundOverride;
    float XBoundMinOverride;
    float XBoundMaxOverride;
    float YBoundMinOverride;
    float YBoundMaxOverride;
    float ZBoundMinOverride;
    float ZBoundMaxOverride;
    unsigned int DropProxyIndex;
    bool AnythingIsGround;
    bool ClampUp;
    bool ForwardCast;
    bool Recenter;
    bool IgnoreSimpleIntersection;
    bool AllowUnsupportedStacking;
    bool IsSet;
    bool MustSnap;
    bool StacksWhenSnapped;
  };
}
#include "Workshop_ExtraData.h"
#include "hkcdRay.h"

class NiAVObject;
class NiCamera;
class BSFadeNode;
class PlayerCharacter;
class TESObjectCELL;
class hknpShape;
class hknpBSWorld;
class hknpWorld;
class bhkWorld;
class bhkNPCollisionObject;
class TaskQueueInterface;
class HandleManager;
enum COL_LAYER : int;

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

// Shared engine globals and constants
extern const __m128 xmm_000000003f8000000000000000000000;   // (0, 0, 1, 0)
extern const unsigned int hknpBSCustomCollisionFilter_QueryFilterValueSC;
extern void* hknpBSCustomCollisionFilter_vftable[];        // hknpBSCustomCollisionFilter vftable
extern void* hknpConvexShape_vftable[];        // hknpConvexShape vftable
extern void* hknpSphereShape_vftable[];        // hknpSphereShape vftable
extern const __m128 g_vectorfConstants_34_m128_f32_0;   // HK_QUADREAL_HIGH
extern const NiTransform NiTransform_IDENTITY;     // identity transform

// Settings and Workshop state globals
extern bool Workshop_StackLocationsValid;
extern bool Workshop_bEditMode;
extern bool Workshop_bAllAttachedSplinesValid;
extern float fHk2BSScaleSC_Workshop; // fHk2BSScaleSC
extern unsigned int uWorkshopSnapTargetOnlyThreshold_uValue_str;
extern SettingT<INISettingCollection> Workshop_fPointInFrustumRadius;
extern float Workshop_fMaxPushAwayDistance_uValue_str;
extern SettingT<INISettingCollection> Workshop_fDropModeCastDist;
extern float Workshop_fDropModeCastDist_uValue_str;
extern SettingT<INISettingCollection> bWorkshopEnableGridBasedSnapping;
extern float fWorkshopSnapIntersectAdjust_uValue_str;

extern unsigned int VatsEffectControl_Targets_iSize;
extern bool Workshop_bAdjustMode;           // free vertical / air placement flag
extern bool Workshop_bCurrentItemFloating;           // unsupported/floating flag
extern bool Workshop_bCurrentItemIntersecting;           // intersecting flag
extern bool Workshop_bSplineIntersecting;           // spline intersects flag
extern bool Workshop_ExitSignaled;           // pending exit workshop
extern bool Workshop_AllowReentryOnExit;           // exit force flag
extern unsigned char Workshop_InternalPlacementStatus;  // current placement status
extern unsigned char Workshop_ExternalPlacementStatus;  // last notified placement status
extern bool Workshop_bActiveEdit;           // moving existing item flag
extern bool Workshop_MultiSelect;           // expanded active edit flag
extern unsigned int Workshop_LastPlacedSplineConnectionType;   // first spline snap point index
extern unsigned int Workshop_CurrentPowerConnectionType;   // second spline snap point index
extern float Workshop_fItemZRotation;          // user Z rotation offset
extern float Workshop_fItemZRotDelta;          // center placement distance offset
extern float Workshop_BuildTimer;          // placement cooldown timer
extern float Workshop_fKeepDistanceFromContextCamera;          // half radius
extern bool Workshop_bRotateOutsideUpdate;
extern bool Workshop_bSnappedLastFrame;           // snap sound played flag
extern unsigned int Workshop_CurrentSnapCandidate;   // active snap index
extern unsigned int Workshop_SnapCandidateCount;   // total snap candidates
extern const float fBS2HkScaleSC_Workshop;    // fBS2HkScaleSC
extern const float DEG_180_Workshop;    // DEG_180
extern BSTArray<ObjectRefHandle, BSTArrayHeapAllocator> Workshop_UpdatePositionItemsA;
extern ObjectRefHandle Workshop_hPlacementItem; // current workshop edit handle
extern ObjectRefHandle Workshop_hCurrentSettledRef; // supporting ref handle
extern ObjectRefHandle Workshop_hLastPlacedSplineMarker; // spline first ref handle
extern ObjectRefHandle Workshop_hCurrentPowerConnection; // spline hover target handle
extern ObjectRefHandle Workshop_hFirstPowerConnection; // spline last ref handle
extern ObjectRefHandle Workshop_hCurrentWorkshop; // active workshop ref handle
extern NiPoint3 Workshop_PlacementItemTranslLS;        // placement offset (x, y, z)
extern NiPoint3 Workshop_ItemBoundOffset;        // recenter / bound offset
extern ObjectRefHandle Workshop_hSnappedReference; // snapped target ref handle
extern Workshop::PlacementItemData Workshop_CurrentPlacementItemData;
extern unsigned int Workshop_MovingStackedItemsA_iSize;
extern DirectX::XMVECTORF32 vBS2HkScaleSC_Workshop;          // vBS2HkScaleSC
extern COL_LAYER enavCutLayer;       // enavCutLayer
extern bool bwasInvalid;            // bwasInvalid
extern TaskQueueInterface* TaskQueueInterface_pInstance;
extern float appTimer_fDelta;           // frame delta time
extern NiPointer<PlayerCharacter> pPlayer;
extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;

class PlayerCharacter : public Actor
{
public:
};

struct NiQuaternion
{
  void ToRotation(NiMatrix3& arMat) const;
  float w, x, y, z;
};

namespace BSConnectPoint
{
  class Parent
  {
  public:
    long uiRefCount;          // 0x00
    unsigned int pad04;       // 0x04
    BSFixedString sParent;    // 0x08
    BSFixedString sName;      // 0x10
    NiQuaternion qRot;        // 0x18
    NiPoint3 vPosition;       // 0x28
  };
}

struct hknpBodyId : public hkHandle<unsigned int, 0x7fffffff, hknpBodyId>
{
  hknpBodyId() {}
  explicit hknpBodyId(unsigned int aVal) : hkHandle<unsigned int, 0x7fffffff, hknpBodyId>(static_cast<int>(aVal)) {}
  static hknpBodyId invalid() { return hknpBodyId(0x7fffffffu); }
  inline void setInvalid() { m_value = 0x7fffffffu; }
};
struct hknpMaterialIdDiscriminant;
typedef hkHandle<hkUint16, 0xffff, hknpMaterialIdDiscriminant> hknpMaterialId;

class hknpBody
{
public:
  inline unsigned int getCollisionFilterInfo() const { return m_collisionFilterInfo; }
  inline unsigned int getCollisionLayer() const { return getCollisionFilterInfo() & 0x7f; }
  unsigned char pad00[0x44];
  unsigned int m_collisionFilterInfo; // 0x44
};

#include <new>

class hknpShape : public hkReferencedObject
{
public:
  enum FlagsEnum { IS_CONVEX_SHAPE = 0x1, IS_SPHERE_SHAPE = 0x10, IS_CONVEX_POLYTOPE_SHAPE = 0x100 };
  enum DispatchType { CONVEX = 1 };
  __forceinline void setProperties(void* apProps) { m_properties = apProps; }
  __forceinline void setFlags(unsigned short aFlags) { m_flags.setAll(aFlags); }
  __forceinline void setNumShapeKeyBits(unsigned char aBits) { m_numShapeKeyBits = aBits; }
  __forceinline void setDispatchType(DispatchType aType) { m_dispatchType = aType; }
  __forceinline void setConvexRadius(float aRadius) { m_convexRadius = aRadius; }
  __forceinline void setUserData(unsigned __int64 aData) { m_userData = aData; }
  __forceinline hknpShape(float aRadius, unsigned short aFlags)
  {
    setProperties(nullptr);
    setFlags(aFlags);
    setNumShapeKeyBits(0);
    setDispatchType(CONVEX);
    setConvexRadius(aRadius);
    setUserData(0);
  }
  hkFlags<FlagsEnum, unsigned short> m_flags; // 0x10
  unsigned char m_numShapeKeyBits; // 0x12
  hkEnum<DispatchType, unsigned char> m_dispatchType; // 0x13
  float m_convexRadius;            // 0x14
  unsigned __int64 m_userData;     // 0x18
  struct hkRefCountedProperties { ~hkRefCountedProperties(); };
  virtual ~hknpShape()
  {
    if (m_properties && getAllocatedSize() != 0)
    {
      static_cast<hkRefCountedProperties*>(m_properties)->~hkRefCountedProperties();
      hkMemoryRouter::getInstance().heap().blockFree(m_properties, 0x10);
    }
    m_properties = nullptr;
  }
  void* m_properties;              // 0x20
};

class hknpConvexShape : public hknpShape
{
public:
  struct __declspec(align(16)) Vertices
  {
    unsigned short size;
    unsigned short offset;
    hkVector4f* data() { return reinterpret_cast<hkVector4f*>(reinterpret_cast<char*>(this) + offset); }
  };
  __forceinline void initVerticesHeader(unsigned short aNumVerts, unsigned short aOffset)
  {
    m_vertices.size = aNumVerts;
    m_vertices.offset = aOffset;
  }
  __forceinline hknpConvexShape(float aRadius, unsigned short aFlags, unsigned short aNumVerts)
    : hknpShape(aRadius, aFlags)
  {
    *reinterpret_cast<void***>(this) = hknpConvexShape_vftable;
    initVerticesHeader(aNumVerts, 0x10);
  }
  virtual ~hknpConvexShape() {}
  Vertices m_vertices; // 0x30
};

class hknpSphereShape : public hknpConvexShape
{
public:
  __forceinline void setCenterVertex(hkVector4f* verts, int idx, const hkVector4f& aCenter)
  {
    verts[idx] = aCenter;
    verts[idx].setInt24W(0);
  }
  __forceinline void init(const hkVector4f& aCenter)
  {
    setFlags(0x111);
    hkVector4f* verts = m_vertices.data();
    setCenterVertex(verts, 0, aCenter);
    setCenterVertex(verts, 1, aCenter);
    setCenterVertex(verts, 2, aCenter);
    setCenterVertex(verts, 3, aCenter);
  }
  __forceinline hknpSphereShape(const hkVector4f& aCenter, float aRadius)
    : hknpConvexShape(aRadius, 1, 4)
  {
    *reinterpret_cast<void***>(this) = hknpSphereShape_vftable;
    init(aCenter);
  }
  static __forceinline int getBufferSizeRequired(int aNumVerts)
  {
    return static_cast<int>(sizeof(hknpSphereShape) + aNumVerts * sizeof(hkVector4f));
  }
  static __forceinline hknpSphereShape* createInPlace(const hkVector4f& aCenter, float aRadius, unsigned char* apBuf, int /*aBufferSize*/)
  {
    hknpSphereShape* pShape = apBuf ? new (apBuf) hknpSphereShape(aCenter, aRadius) : nullptr;
    pShape->setMemorySizeAndFlags(0);
    return pShape;
  }
};

template <hkVector4ComparisonMask::Mask M>
static __forceinline void SetBoxVertex(hkVector4f& dst, const hkVector4f& a, const hkVector4f& b)
{
  dst.setSelect<M>(a, b);
  dst.zeroComponent<3>();
}
static __forceinline int GetConvexShapeBufferSize(int aNumVerts)
{
  return static_cast<int>(sizeof(hknpConvexShape) + aNumVerts * sizeof(hkVector4f));
}
static __forceinline hknpConvexShape* CreateBoxShapeInPlace(const hkAabb& arAabb, unsigned char* apBuf, int aBufferSize = 0x100)
{
  const int kNumVerts = 8;
  if (kNumVerts <= 0 || kNumVerts > 256)
    return nullptr;
  if (aBufferSize < GetConvexShapeBufferSize(kNumVerts))
    return nullptr;
  if (!apBuf)
    return nullptr;
  hknpConvexShape* pBox = new (apBuf) hknpConvexShape(0.0f, 1, 8);
  pBox->setMemorySizeAndFlags(0);
  const hkVector4f vmin = arAabb.m_min;
  const hkVector4f vmax = arAabb.m_max;
  hkVector4f* verts = pBox->m_vertices.data();
  verts[0] = vmax; verts[0].zeroComponent<3>();
  SetBoxVertex<hkVector4ComparisonMask::MASK_X>(verts[1], vmin, vmax);
  SetBoxVertex<hkVector4ComparisonMask::MASK_Y>(verts[2], vmin, vmax);
  SetBoxVertex<hkVector4ComparisonMask::MASK_XY>(verts[3], vmin, vmax);
  SetBoxVertex<hkVector4ComparisonMask::MASK_Z>(verts[4], vmin, vmax);
  SetBoxVertex<hkVector4ComparisonMask::MASK_XZ>(verts[5], vmin, vmax);
  SetBoxVertex<hkVector4ComparisonMask::MASK_YZ>(verts[6], vmin, vmax);
  SetBoxVertex<hkVector4ComparisonMask::MASK_XYZ>(verts[7], vmin, vmax);
  pBox->m_vertices.data()[0].setInt24W(0);
  pBox->m_vertices.data()[1].setInt24W(1);
  pBox->m_vertices.data()[2].setInt24W(2);
  pBox->m_vertices.data()[3].setInt24W(3);
  pBox->m_vertices.data()[4].setInt24W(4);
  pBox->m_vertices.data()[5].setInt24W(5);
  pBox->m_vertices.data()[6].setInt24W(6);
  pBox->m_vertices.data()[7].setInt24W(7);
  return pBox;
}

struct hknpQueryFilterData
{
  hknpMaterialId m_materialId;
  unsigned int m_collisionFilterInfo;
  unsigned __int64 m_userData;
  __forceinline void setMaterialId(hknpMaterialId aId) { m_materialId = aId; }
  __forceinline void setCollisionFilterInfo(unsigned int aInfo) { m_collisionFilterInfo = aInfo; }
  __forceinline void setUserData(unsigned __int64 aData) { m_userData = aData; }
  __forceinline void reset() { setMaterialId(hknpMaterialId::invalid()); setCollisionFilterInfo(0); setUserData(0); }
  __forceinline hknpQueryFilterData() { reset(); }
};

class hknpCollisionFilter : public hkReferencedObject
{
public:
  __forceinline void setType(unsigned char aType) { m_type = aType; }
  __forceinline hknpCollisionFilter(unsigned char aType) { setType(aType); }
  virtual ~hknpCollisionFilter() {}
  hkEnum<unsigned char, unsigned char> m_type; // 0x10
};

class hknpBSCustomCollisionFilter : public hknpCollisionFilter
{
public:
  __forceinline void setIgnoreNoCollisionFlag(bool b) { IgnoreNoCollisionFlag = b; }
  __forceinline void setFilterMask(unsigned int ui) { uiFilter = ui; }
  __forceinline hknpBSCustomCollisionFilter(unsigned __int64 aLayers)
    : hknpCollisionFilter(4)
  {
    *reinterpret_cast<void***>(this) = hknpBSCustomCollisionFilter_vftable;
    CollideAgainstLayers = aLayers;
    setIgnoreNoCollisionFlag(false);
    setFilterMask(0x60000);
  }
  unsigned __int64 CollideAgainstLayers; // 0x18
  unsigned int uiFilter;                 // 0x20
  virtual ~hknpBSCustomCollisionFilter() {}
  bool IgnoreNoCollisionFlag;            // 0x24
};

struct hknpCollisionQuery
{
  __forceinline void setLevelOfDetail(unsigned char aLod) { m_levelOfDetail = aLod; }
  __forceinline hknpCollisionQuery() { setFilter(nullptr); setLevelOfDetail(0); }
  __forceinline void setFilter(const hknpBSCustomCollisionFilter* apFilter) { m_filter = apFilter; }
  __forceinline void setCollisionFilterInfo(unsigned int aInfo) { m_filterData.setCollisionFilterInfo(aInfo); }
  const hknpBSCustomCollisionFilter* m_filter;
  hknpQueryFilterData m_filterData;
  hkEnum<unsigned char, unsigned char> m_levelOfDetail;
};

struct hknpClosestPointsQuery : hknpCollisionQuery
{
  __forceinline void setShape(const hknpShape* apShape) { m_shape = apShape; }
  __forceinline void setMaxDistance(float aDist) { m_maxDistance = aDist; }
  __forceinline void setBody(const hknpBody* apBody) { m_body = apBody; }
  __forceinline hknpClosestPointsQuery(const hknpShape* apShape, float aMaxDistance)
  {
    setShape(apShape);
    setMaxDistance(aMaxDistance);
    setBody(nullptr);
  }
  const hknpShape* m_shape;
  float m_maxDistance;
  const hknpBody* m_body;
};

class hknpCollisionQueryCollector : public hkBaseObject
{
public:
  __forceinline hknpCollisionQueryCollector() : m_hints() { m_hints.clear(); m_earlyOutThreshold.m_real = g_vectorfConstants_34_m128_f32_0; }
  virtual ~hknpCollisionQueryCollector() {}
  __forceinline void setEarlyOutThreshold(const hkSimdFloat32& aThresh) { m_earlyOutThreshold = aThresh; }
  __forceinline void setHints(int aHints) { m_hints.setAll(aHints); }
  __forceinline hkSimdFloat32 getEarlyOutThreshold() const { return m_earlyOutThreshold; }
  __forceinline virtual void reset() { hkSimdFloat32 m; m.m_real = g_vectorfConstants_34_m128_f32_0; setEarlyOutThreshold(m); }
  hkFlags<int, int> m_hints;
  hkSimdFloat32 m_earlyOutThreshold;
};

struct hknpCollisionResult
{
  struct BodyInfo
  {
    __forceinline void setShapeKey(unsigned int k) { m_shapeKey = k; }
    __forceinline void setShapeMaterialId(hknpMaterialId m) { m_shapeMaterialId = m; }
    __forceinline void setShapeCollisionFilterInfo(unsigned int i) { m_shapeCollisionFilterInfo = i; }
    __forceinline void setShapeUserData(unsigned __int64 u) { m_shapeUserData = u; }
    __forceinline void reset()
    {
      m_bodyId.setInvalid();
      setShapeKey(0xffffffff);
      setShapeMaterialId(hknpMaterialId::invalid());
      setShapeCollisionFilterInfo(0);
      setShapeUserData(0);
    }
    hknpBodyId m_bodyId;
    hknpMaterialId m_shapeMaterialId;
    unsigned int m_shapeKey;
    unsigned int m_shapeCollisionFilterInfo;
    unsigned __int64 m_shapeUserData;
  };
  __forceinline hknpCollisionResult() { reset(); }
  __forceinline void reset()
  {
    m_queryType = 0;
    m_hitResult.clear();
    m_fraction = 3.40282e+38f;
    m_position.setZero();
    m_normal.setZero();
    m_queryBodyInfo.reset();
    m_hitBodyInfo.reset();
  }
  hkVector4f m_position;
  hkVector4f m_normal;
  float m_fraction;
  BodyInfo m_queryBodyInfo;
  BodyInfo m_hitBodyInfo;
  hkEnum<int, int> m_queryType;
  hkFlags<unsigned int, unsigned int> m_hitResult;
};

class hknpClosestHitCollector : public hknpCollisionQueryCollector
{
public:
  __forceinline hknpClosestHitCollector() { reset(); }
  virtual ~hknpClosestHitCollector() {}
  __forceinline void resetPositionAndNormal()
  {
    m_hit.m_position.setZero();
    m_hit.m_normal.setZero();
  }
  __forceinline void resetBodyInfos()
  {
    m_hit.m_queryBodyInfo.reset();
    m_hit.m_hitBodyInfo.reset();
  }
  __forceinline void resetHit()
  {
    resetPositionAndNormal();
    resetBodyInfos();
  }
  __forceinline bool hasHit() const { return m_hasHit != false; }
  __forceinline void setHasHit(bool b) { m_hasHit = b; }
  __forceinline void setQueryType(int t) { m_hit.m_queryType = t; }
  __forceinline void setHitResult(unsigned int r) { m_hit.m_hitResult.setAll(r); }
  __forceinline void setFraction(float f) { m_hit.m_fraction = f; }
  __forceinline void resetHeader()
  {
    setQueryType(0);
    setHitResult(0);
    setFraction(3.40282e+38f);
  }
  __forceinline virtual void reset()
  {
    resetHeader();
    hknpCollisionQueryCollector::reset();
    resetHit();
    setHasHit(false);
  }
  hknpCollisionResult m_hit;
  hkBool m_hasHit;
};

struct hknpRayCastQuery;
struct hknpShapeCastQuery;
class hknpWorld
{
public:
  void getClosestPoints(const hknpClosestPointsQuery& arQuery, const hkTransformf& arTransform, hknpCollisionQueryCollector* apCollector) const;
  void castRay(const hknpRayCastQuery& arQuery, hknpCollisionQueryCollector* apCollector) const;
  void castShape(const hknpShapeCastQuery& arQuery, const hkRotationf& arRot, hknpCollisionQueryCollector* apCollector, hknpCollisionQueryCollector* apStartCollector) const;
};

struct hknpThreadSafetyCheck
{
  void acquireReadAccess();
  void releaseReadAccess();
};

class hknpBSWorld : public hknpWorld
{
public:
  void hknpBSWorld_markForWrite() const; // hknpBSWorld::markForWrite (src: PC_PDB_2019 0x141d6d890)
  void unmarkForWrite() const;
  void markForRead() const; // hknpBSWorld::markForRead (src: PC_PDB_2019 0x141d6d8d0)
  void unmarkForRead() const;

  unsigned char pad00[0x20];
  const unsigned char* pBodies; // 0x20 (stride 0x90, filterInfo at +0x44)
  unsigned char pad28[0x128];
  const unsigned char* pWorldFilterObj; // 0x150 (filter at +0x5e8)
  unsigned char pad158[0x538];
  hknpThreadSafetyCheck m_safety; // 0x690
};

class bhkWorld
{
public:
  unsigned char pad00[0x60];
  hknpBSWorld* pWorld; // 0x60
};

class bhkNPCollisionObject
{
public:
  const hknpBody* GetBody() const;
  const hknpShape* GetShape() const;
  bool GetTransform(hkTransformf& arTransform) const;
  bool GetAabb(hkAabb& arAabb) const;
  static bhkNPCollisionObject* Getbhk(const hknpBSWorld* apWorld, const hknpBodyId& arBodyId);

  unsigned char pad00[0x10];
  NiAVObject* pSceneObj; // 0x10
};

class bhkAutoWorldMark
{
public:
  enum MarkType
  {
    Read = 0,
    Write = 1,
    Empty = 2
  };

  bhkAutoWorldMark(const bhkWorld* apWorld, MarkType aeMark);
  ~bhkAutoWorldMark();
  __forceinline void MarkRead() const { pWorld->markForRead(); }
  __forceinline void MarkWrite() const { pWorld->hknpBSWorld_markForWrite(); }
  __forceinline void UnmarkRead() const { pWorld->unmarkForRead(); }
  __forceinline void UnmarkWrite() const { pWorld->unmarkForWrite(); }
  void Mark(const bhkWorld* apWorld);
  void Unmark();
  void ChangeMark(MarkType aeNewMark);

  mutable const hknpBSWorld* pWorld;
  mutable MarkType eMark;
};

// also kept as a separate function at 0x140064d40
inline void bhkAutoWorldMark::Mark(const bhkWorld* apWorld)
{
  if (!bhkAutoWorldMark_UseEmptyMarks)
  {
    pWorld = apWorld ? apWorld->pWorld : 0;
    if (pWorld)
    {
      switch (eMark)
      {
      case Read:
        MarkRead();
        break;
      case Write:
        MarkWrite();
        break;
      default:
        pWorld = 0;
        eMark = Empty;
        break;
      }
    }
  }
  else
  {
    pWorld = 0;
    eMark = Empty;
  }
}

inline bhkAutoWorldMark::bhkAutoWorldMark(const bhkWorld* apWorld, MarkType aeMark)
  : eMark(aeMark)
{
  Mark(apWorld);
}

inline void bhkAutoWorldMark::Unmark()
{
  if (pWorld)
  {
    if (eMark == Read)
      UnmarkRead();
    else
      UnmarkWrite();
  }
}

inline void bhkAutoWorldMark::ChangeMark(MarkType aeNewMark)
{
  if (pWorld)
  {
    Unmark();
    switch (aeNewMark)
    {
    case Read:
      MarkRead();
      eMark = Read;
      break;
    case Write:
      MarkWrite();
      eMark = Write;
      break;
    case Empty:
    default:
      pWorld = 0;
      eMark = Empty;
      break;
    }
  }

}

// also kept as a separate function at 0x1400586c0
inline bhkAutoWorldMark::~bhkAutoWorldMark()
{
  ChangeMark(Empty);
}

class ScrapHeap;
struct BSTObjectArenaScrapAllocBase
{
  BSTObjectArenaScrapAllocBase();
  ScrapHeap* pHeap;
};

struct BSTObjectArenaScrapAlloc : BSTObjectArenaScrapAllocBase
{
  void* Allocate(unsigned int auiBytes) const;
};

template <class T, class TAlloc, unsigned int PageSize>
class BSTObjectArena : public TAlloc
{
public:
  struct Page
  {
    T entries[PageSize];
    Page* pNext;
  };
  BSTObjectArena()
    : pHead(nullptr), ppTail(&pHead), pCurr(nullptr), pAvail(nullptr),
     pCurrAddPos(nullptr), pCurrHeadPos(nullptr), uiSize(0)
  {}
  ~BSTObjectArena();
  static __forceinline void ConstructSlot(void* apSlot, const T& arVal)
  {
    if (apSlot)
      new (apSlot) T(arVal);
  }
  void Emplace(const T& arVal)
  {
    ConstructSlot(Reserve(), arVal);
  }

  static T* PageEnd(Page* apPage) { return apPage->entries + PageSize; }
  static Page* AdvancePage(Page* apPage, T*& arCur, T*& arEnd)
  {
    apPage = apPage->pNext;
    if (apPage) {
      arCur = apPage->entries;
      arEnd = PageEnd(apPage);
    }
    return apPage;
  }
  unsigned int QSize() const { return uiSize; }
  template <class TFunc>
  int ForEach(const TFunc& aFunc) const
  {
    Page* page = pHead;
    T* cur = pCurrHeadPos;
    T* pageEnd = PageEnd(page);
    unsigned int rem = QSize();
    int keepGoing = 1;
    while (rem != 0) {
      --rem;
      if (keepGoing != 1)
        break;
      keepGoing = aFunc(*cur);
      ++cur;
      if (cur >= pageEnd)
        page = AdvancePage(page, cur, pageEnd);
    }
    return keepGoing;
  }

  struct const_iterator
  {
    const T* pCur;
    const Page* pPage;
    const_iterator() : pCur(nullptr), pPage(nullptr) {}
    const_iterator(const T* apCur, const Page* apPage) : pCur(apCur), pPage(apPage) {}
    const_iterator(const const_iterator& arOther) : pCur(arOther.pCur), pPage(arOther.pPage) {}
    const T& operator*() const { return *pCur; }
    const_iterator& operator++()
    {
      ++pCur;
      if (pCur >= &pPage->entries[PageSize]) {
        pPage = pPage->pNext;
        if (pPage)
          pCur = pPage->entries;
      }
      return *this;
    }
    const_iterator operator++(int) { const_iterator tmp(*this); ++(*this); return tmp; }
    bool operator==(const const_iterator& arRhs) const { return pCur == arRhs.pCur; }
    bool operator!=(const const_iterator& arRhs) const { return !(*this == arRhs); }
  };
  const_iterator begin() const
  {
    return (pCurrHeadPos == pCurrAddPos) ? end() : const_iterator(pHead ? pCurrHeadPos : nullptr, pHead);
  }
  const_iterator end() const
  {
    const T* p = pCurrAddPos;
    if (pCurr && p >= &pCurr->entries[PageSize]) {
      if (pCurr->pNext)
        p = pCurr->pNext->entries;
    }
    return const_iterator(p, nullptr);
  }

  Page* pHead;
  Page** ppTail;
  Page* pCurr;
  Page* pAvail;
  T* pCurrAddPos;
  T* pCurrHeadPos;
  unsigned int uiSize;

private:
  // @f4-second-body 0x14024b470
  void* Reserve()
  {
    if (!pCurr || pCurrAddPos == pCurr->entries + PageSize)
    {
      Page* pNext = pAvail;
      if (pNext)
        pAvail = pNext->pNext;
      else
        pNext = static_cast<Page*>(this->Allocate(sizeof(Page)));
      if (pNext)
      {
        pNext->pNext = nullptr;
        *ppTail = pNext;
        ppTail = &pNext->pNext;
      }
      pCurr = pNext;
      pCurrAddPos = pNext->entries;
      if (!pCurrHeadPos)
        pCurrHeadPos = pNext->entries;
    }
    void* pRet = pCurrAddPos;
    ++uiSize;
    ++pCurrAddPos;
    return pRet;
  }
};

template <class T, class U>
struct ArrayEqualFunctor
{
  ArrayEqualFunctor() {}
  bool operator()(const T& a, const U& b) const { return a == b; }
};

template <class T, class TPred, class TAlloc, class TKey, unsigned int PageSize>
unsigned int Find(const BSTObjectArena<T, TAlloc, PageSize>& arArena, const TKey& arKey, const TPred& arPred)
{
  unsigned int idx = 0;
  for (typename BSTObjectArena<T, TAlloc, PageSize>::const_iterator it = arArena.begin(); it != arArena.end(); it++, ++idx) {
    if (arPred(*it, arKey))
      return idx;
  }
  return ~0u;
}

template <class T, class TAlloc, unsigned int PageSize>
inline unsigned int AddUniqueToArena(BSTObjectArena<T, TAlloc, PageSize>& arArena, const T& arVal)
{
  unsigned int uiIdx = Find<T, ArrayEqualFunctor<T, T>, TAlloc, T, PageSize>(arArena, arVal, ArrayEqualFunctor<T, T>());
  if (uiIdx == ~0u) {
    uiIdx = arArena.uiSize;
    arArena.Emplace(arVal);
  }
  return uiIdx;
}
template <class T> inline const T& ListGetItem(const BSSimpleList<T>* apNode) { return apNode->m_item; }
template <class T> inline BSSimpleList<T>* ListGetNext(const BSSimpleList<T>* apNode) { return apNode->m_pkNext; }
typedef BSTObjectArena<TESObjectREFR*, BSTObjectArenaScrapAlloc, 32> RefArena;
typedef BSTObjectArena<hknpBodyId, BSTObjectArenaScrapAlloc, 32> BodyIdArena;

template <class T, class TAlloc>
unsigned int AddUnique(BSTArray<T, TAlloc>& arArray, const T& arItem);

// Functions defined elsewhere
extern "C" bool BSTArray_CopyTo_TESObjectREFR(const BSTArray<TESObjectREFR*, BSTArrayHeapAllocator>* apSrc, BSTArray<TESObjectREFR*, BSTArrayHeapAllocator>* apDst);
extern "C" void BSTObjectArena_ForEach_lambda_93215e38(const RefArena* apArena, TESObjectREFR*** apOut);
inline BSTSmartPointer<BSConnectPoint::Parent, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(const BSTSmartPointer& arOther) : pPtr(arOther.pPtr)
{
  if (pPtr)
    _InterlockedIncrement(&pPtr->uiRefCount);
}
inline BSTSmartPointer<BSConnectPoint::Parent, ::BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer()
{
  BSConnectPoint::Parent* p = pPtr;
  if (p && _InterlockedDecrement(&p->uiRefCount) == 0)
  {
    p->sName.~BSFixedString();
    p->sParent.~BSFixedString();
    MemoryManager::Instance().Deallocate(p, false);
  }
}
// @f4-second-body 0x14023b410
inline const BSTSmartPointer<BSConnectPoint::Parent, ::BSTSmartPointerIntrusiveRefCount>& BSTSmartPointer<BSConnectPoint::Parent, ::BSTSmartPointerIntrusiveRefCount>::operator=(const BSTSmartPointer& arRhs)
{
  BSConnectPoint::Parent* pNew = arRhs.pPtr;
  BSConnectPoint::Parent* pOld = pPtr;
  if (pNew != pOld)
  {
    if (pNew)
      _InterlockedIncrement(&pNew->uiRefCount);
    pPtr = pNew;
    if (pOld && _InterlockedDecrement(&pOld->uiRefCount) == 0)
    {
      pOld->sName.~BSFixedString();
      pOld->sParent.~BSFixedString();
      MemoryManager::Instance().Deallocate(pOld, false);
    }
  }
  return *this;
}
extern "C" NiCamera* Main_WorldRootCamera();
extern "C" void SetVATShaderColor(int aColorIndex);
extern "C" void SetHightlightedItem(NiAVObject* apObj);

class ExtraDataList
{
public:
  BSSimpleList<ObjectRefHandle>* GetAttachRefChildren() const;
  void SetBendableSplineInfo(const float* apThickness, const float* apSlack, const NiPoint3* apHalfExtents, const bool* apWindDetached);
};
class TESObjectCELL
{
public:
  bhkWorld* GetHavokWorld();
};
class TaskQueueInterface
{
public:
  void QueueUpdate3D(TESObjectREFR* apRef, unsigned int auiFlags);
  void QueueRebuildBendableSpline(TESObjectREFR& arRef, bool abUpdateCollision, NiAVObject* __restrict apObject);
};

template <class T, class TManager>
class BSPointerHandleManagerInterface
{
public:
  static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arOut);
  static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arOut);
};
typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> RefHandleInterface;

struct Lambda
{
  bhkWorld** ppWorld;
};

namespace BSVisit
{
  enum BSVisitControl : int;
  template <class TFunc>
  BSVisitControl TraverseScenegraphNPCollision(NiAVObject* apObj, const TFunc& arFunc);
}

bool PointInFrustum(NiPoint3 aPoint, NiCamera* apCamera, float aMargin);

class VatsEffectControl
{
public:
  static void Disable(bool abFlag);
};

namespace UIUtils
{
  void PlayMenuSound(const char* apSound);
}

namespace PowerUtils
{
  bool ItemIsPowerReceiver(const TESObjectREFR& arRef);
  void EnableSparks(bool abEnable, const Workshop::ContextData& arContext);
  void SyncSparks(const NiPoint3& arPos, float afZAngle);
  void UpdateMovingWirelessItem(TESObjectREFR& arRef, Workshop::ExtraData& arExtra);
}

namespace SplineUtils
{
  bool HasSplineBetweenReferences(ObjectRefHandle aFirst, ObjectRefHandle aSecond, unsigned int auiIndex);
  float GetSplineSlack(float afDistSq);
  void GetSplineSnapPointLocation(const TESObjectREFR& arRef, unsigned int auiIndex, NiPoint3& arOut);
}

namespace Workshop
{
  struct PlacementStatusEvent
  {
    unsigned char ucStatus;
  };
}

template<>
class BSTEventSource<Workshop::PlacementStatusEvent>
{
public:
  void Notify(const Workshop::PlacementStatusEvent& arEvent);
};

namespace Workshop
{
  struct __declspec(align(16)) GroundInfo
  {
    GroundInfo()
      : pSettledRef(nullptr),
       pCeilingRef(nullptr),
       GroundHeight(-FLT_MAX),
       GroundHeightAtCenter(-FLT_MAX),
       CeilingHeight(-FLT_MAX),
       DepthSunk(-FLT_MAX),
       BoundHeight(0.0f),
       BoundMaxZ(0.0f),
       SettledBody(hknpBodyId::invalid()),
       CeilingBody(hknpBodyId::invalid()),
       SinkValid(true),
       IsGround(false),
       Unsupported(false),
       Intersects(false)
    {}
    ~GroundInfo()
    {
      BSTArrClear(SupportingRefsA);
    }
    // also kept as a separate function at 0x14023b5d0
    GroundInfo& operator=(const GroundInfo& arRhs)
    {
      GroundHeight = arRhs.GroundHeight;
      GroundHeightAtCenter = arRhs.GroundHeightAtCenter;
      DepthSunk = arRhs.DepthSunk;
      SinkValid = arRhs.SinkValid;
      IsGround = arRhs.IsGround;
      BoundHeight = arRhs.BoundHeight;
      BoundMaxZ = arRhs.BoundMaxZ;
      SettledBody = arRhs.SettledBody;
      pSettledRef = arRhs.pSettledRef;
      Unsupported = arRhs.Unsupported;
      Intersects = arRhs.Intersects;
      CeilingHeight = arRhs.CeilingHeight;
      pCeilingRef = arRhs.pCeilingRef;
      CeilingBody = arRhs.CeilingBody;
      BSTArray_CopyTo_TESObjectREFR(&arRhs.SupportingRefsA, &SupportingRefsA);
      return *this;
    }
    bool ClampToGround(const PlacementItemData& arItemData, NiPoint3& arLoc, bool abFlag);
    void CorrectZLocation(const PlacementItemData& arItemData, float& arZ);

    BSTArray<TESObjectREFR*, BSTArrayHeapAllocator> SupportingRefsA; // 0x00
    NiPoint3 ForwardClampPosWS;                                     // 0x18
    unsigned int pad24;                                             // 0x24
    TESObjectREFR* pSettledRef;                                     // 0x28
    TESObjectREFR* pCeilingRef;                                     // 0x30
    float GroundHeight;                                             // 0x38
    float GroundHeightAtCenter;                                     // 0x3c
    float CeilingHeight;                                            // 0x40
    float DepthSunk;                                                // 0x44
    float BoundHeight;                                              // 0x48
    float BoundMaxZ;                                                // 0x4c
    hknpBodyId SettledBody;                                         // 0x50
    hknpBodyId CeilingBody;                                         // 0x54
    bool SinkValid;                                                 // 0x58
    bool IsGround;                                                  // 0x59
    bool Unsupported;
    __forceinline bool GetIsGround() const { return IsGround; }
    __forceinline bool GetSinkValid() const { return SinkValid; }
    __forceinline bool GetUnsupported() const { return Unsupported; }
    __forceinline bool GetIntersects() const { return Intersects; }                                               // 0x5a
    bool Intersects;                                                // 0x5b
    unsigned int pad5c;                                             // 0x5c
  };

  struct __declspec(align(16)) SnapPointEntry
  {
    ObjectRefHandle hRef;
    unsigned int pad04;
    BSTSmartPointer<BSConnectPoint::Parent, BSTSmartPointerIntrusiveRefCount> spParent;
    BSTSmartPointer<BSConnectPoint::Parent, BSTSmartPointerIntrusiveRefCount> spPoint;
    unsigned char pad18[0x08];
    NiTransform Transform;
    float fBestDist;
    float fBestAngle;
  };

  }
class __declspec(align(16)) hknpUniqueBodyIdHitCollector : public hknpCollisionQueryCollector
{
public:
  hknpUniqueBodyIdHitCollector();
  virtual ~hknpUniqueBodyIdHitCollector();
  unsigned char pad20[0x3e0];
};
namespace Workshop
{
  class __declspec(align(16)) hknpClosestConnectPointCollector : public hknpUniqueBodyIdHitCollector
  {
  public:
    hknpClosestConnectPointCollector(const TESObjectREFR* apRef, float afRadius, const NiTransform& arTransform, const bhkWorld& arWorld);
    virtual ~hknpClosestConnectPointCollector();
    void SetParentConnectPoint(const BSTSmartPointer<BSConnectPoint::Parent, BSTSmartPointerIntrusiveRefCount>& arPoint);
    bool getClosestSnapPointTransf(NiTransform& arOutTransform, BSTSmartPointer<BSConnectPoint::Parent, BSTSmartPointerIntrusiveRefCount>& arOutPoint, unsigned int auiIndex) const;
    unsigned int GetNumSnapPoints() const
    {
      unsigned int n = 0;
      if (BestSnap.fBestDist != FLT_MAX)
        n = SnapEntriesA.size + 1;
      return n;
    }
    const BSUntypedPointerHandle<21, 5>& GetClosestSnapPointRef(unsigned int auiIndex) const
    {
      if (BestSnap.fBestDist != FLT_MAX) {
        if (auiIndex == 0 || auiIndex > SnapEntriesA.size)
          return BestSnap.hRef;
        SnapPointEntry* entry = static_cast<SnapPointEntry**>(SnapEntriesA.data)[auiIndex - 1];
        if (entry)
          return entry->hRef;
      }
      return ObjectRefHandle::hNull;
    }
    const SnapPointEntry* GetSnapEntry(unsigned int auiIndex) const
    {
      if (BestSnap.fBestDist != FLT_MAX) {
        if (auiIndex == 0 || auiIndex > SnapEntriesA.size)
          return &BestSnap;
        return static_cast<SnapPointEntry**>(SnapEntriesA.data)[auiIndex - 1];
      }
      return nullptr;
    }

    const NiTransform* pItemTransform;                             // 0x400
    NiPoint3 parentPosWS;                                          // 0x408
    float pad414;                                                  // 0x414
    const bhkWorld* pWorld;                                        // 0x418
    BSTArray<SnapPointEntry*, BSTArrayHeapAllocator> SnapEntriesA; // 0x420
    SnapPointEntry BestSnap;                                       // 0x440
    SnapPointEntry SecondSnap;                                     // 0x4b0
    NiTransform ItemTransformCopy;                                 // 0x520
    BSTSmartPointer<BSConnectPoint::Parent, BSTSmartPointerIntrusiveRefCount> spParentPoint; // 0x560
    const TESObjectREFR* pRef;                                     // 0x568
    unsigned char pad570[0x08];                                    // 0x570
    float fMaxRadiusSq;                                            // 0x578
  };

}

namespace Workshop
{
  struct CountRefScrapPage
  {
    unsigned char pad00[0x30];
    void* pNext;
    unsigned char pad38[0x30];
    unsigned int uiUsed;
    unsigned char pad6c[0x14];
  };
  class __declspec(align(16)) hknpCountIntersectingRefsCollector : public hknpUniqueBodyIdHitCollector
  {
  public:
    hknpCountIntersectingRefsCollector(const TESObjectREFR* apRef, const TESObjectREFR* apSnappedRef,
      const BSTSmartPointer<BSConnectPoint::Parent, BSTSmartPointerIntrusiveRefCount>& arPoint,
      const bhkWorld& arWorld, RefArena& arIgnoreRefs);
    virtual ~hknpCountIntersectingRefsCollector();

    hknpBodyId IgnoreBody;        // 0x400
    BSTObjectArenaScrapAlloc kScrap; // 0x408
    unsigned int uiScrapCount;    // 0x410
    unsigned int uiScrapCap;      // 0x414
    CountRefScrapPage* pScrapData;// 0x418
    void* pScrapExtra;            // 0x420
    RefArena* pIgnoreRefs;        // 0x428
    BSTSmartPointer<BSConnectPoint::Parent, ::BSTSmartPointerIntrusiveRefCount> spSnappedPoint; // 0x430
    const TESObjectREFR* pRef;    // 0x438
    const TESObjectREFR* pSnappedRef; // 0x440
    const bhkWorld* pWorld;       // 0x448
    int iCount;                   // 0x450
    unsigned char pad454[0x0c];   // 0x454..0x45f
  };

  class __declspec(align(16)) hknpWorkshopIntersectCollector : public hknpClosestHitCollector
  {
  public:
    hknpWorkshopIntersectCollector(const hknpBSWorld& arWorld, RefArena& arIgnoreRefs, bool abCheckSink, BodyIdArena* apIgnoreBodies);

    __forceinline void reset() { hknpClosestHitCollector::reset(); }

    BodyIdArena HitBodiesA;       // 0x90..0xcf
    unsigned char padD0[0x10];    // 0xd0..0xdf
  };

  bool IsPowered(TESObjectREFR& arRef);
  bool IsMannequin(const TESObjectREFR* apRef);
  Actor* IsTurret(TESObjectREFR* apRef);
  bool CheckSplineIntersections(const ContextData& arContext, TESObjectREFR& arSpline, TESObjectREFR* apFirst, TESObjectREFR* apLast);
  bool IsSplineValid(const TESObjectREFR* apSpline);
  bool CheckBuildRadius(TESObjectREFR& arRef, const NiPoint3& arLoc);
  void GetGroundInfo(GroundInfo& arInfo, const PlacementItemData& arItemData, TESObjectREFR* apRefr,
           const NiTransform& arOriginTransform, const TESObjectREFR* apIgnoreRef, bool abRelative);
  void HighlightPowerConnections(TESObjectCELL* apCell);
  bool IsLocationValid(const TESObjectREFR* apRef);
  TESObjectREFR* FindMagRefr(TESObjectREFR& arRef, const NiPoint3& arLoc, const NiPoint3& arEuler, const ContextData& arContext);
  void SnapToTransform(const NiTransform& arTransform, NiPoint3& arLoc, NiPoint3& arEuler, bool abFlag);
  void CenterPlacementItem(const ContextData& arContext, NiPoint3& arLoc, float& arZRot, float afOffset);
  bool UpdateAttachedSplines(const ContextData& arContext, TESObjectREFR* apRef);
  void ProcessResourceRecalculations();
  void UpdateMovingStackedItems(const TESObjectREFR& arWorkshop, const NiPoint3& arLoc, float afZRot);
  void DropUnsupportedItems(const ContextData& arContext);
  void RunBedChecks(TESObjectREFR* apWorkshop);
  bool GetNavcutCollisionLayer(COL_LAYER& arLayer);
  bool CastSelection(const ContextData& arContext, const PlacementItemData& arItemData, GroundInfo& arGroundInfo,
           const hkVector4f& arCastVec, NiPoint3& arLoc, NiPoint3& arEuler,
           RefArena& arIgnoreRefs, BodyIdArena& arIgnoreBodies);
  void CheckPlayerPosition(TESObjectREFR* apWorkshop);
  void ProcessExitWorkshop(const ContextData& arContext, bool abForce);
  void ProcessExpandActiveEdit(const ContextData& arContext);
  template <class TEvent>
  BSTEventSource<TEvent>& QSource();

  void Update(const ContextData& arContext);
}

extern Workshop::GroundInfo Workshop_kLastGroundInfo;

// Layout access helpers for unmodeled NiAVObject / BSFadeNode / TESObjectREFR vtable slots
struct NiTFlags64
{
  unsigned __int64 uiFlags;
  __forceinline void SetBit(unsigned __int64 aBit, bool abSet) { if (abSet) uiFlags |= aBit; else uiFlags &= ~aBit; }
  __forceinline void Set(unsigned __int64 aBit) { uiFlags |= aBit; }
};
struct NiAVObjectView
{
  void** vtbl;
  unsigned char pad08[0x68];
  __forceinline void SetBit(unsigned __int64 aBit, bool abSet) { flags.SetBit(aBit, abSet); }
  NiTransform world;       // 0x70
  NiPoint3 worldBoundCenter; // 0xb0
  float fRadius;           // 0xbc
  unsigned char padC0[0x48];
  NiTFlags64 flags; // 0x108
};

struct BSFadeNodeView : NiAVObjectView
{
  unsigned char pad110[0x90];
  float fFadeA0;  // 0x1a0
  float fFadeA4;  // 0x1a4
  unsigned char pad1A8[0x0c];
  float fFadeB4;  // 0x1b4
};

static inline void MarkRefChanged(TESObjectREFR* apRef, unsigned int auiFlags)
{
  typedef void (*Fn)(TESObjectREFR*, unsigned int);
  (*reinterpret_cast<Fn* const*>(apRef))[0x68 / 8](apRef, auiFlags);
}

static inline void DrawPlayerWeapon(PlayerCharacter* apPlayer, bool abDraw)
{
  typedef void (*Fn)(PlayerCharacter*, bool);
  (*reinterpret_cast<Fn* const*>(apPlayer))[0x648 / 8](apPlayer, abDraw);
}

static inline BSFadeNodeView* AsFadeNode(NiAVObject* apObj)
{
  typedef BSFadeNodeView* (*Fn)(NiAVObject*);
  return (*reinterpret_cast<Fn* const*>(apObj))[0x30 / 8](apObj);
}

static __forceinline void NI2HK(const NiMatrix3& arIn, hkRotationf& arOut)
{
  using namespace DirectX;
  hkVector4f c0, c1, c2;
  c0.m_quad = XMVectorAndInt(static_cast<XMVECTOR>(arIn.m_pEntry[0]), g_XMMask3);
  c1.m_quad = XMVectorAndInt(static_cast<XMVECTOR>(arIn.m_pEntry[1]), g_XMMask3);
  c2.m_quad = XMVectorAndInt(static_cast<XMVECTOR>(arIn.m_pEntry[2]), g_XMMask3);
  arOut.getColumn<0>() = c0;
  arOut.getColumn<1>() = c1;
  arOut.getColumn<2>() = c2;
}

static __forceinline void NI2HKPos(const NiPoint3& arIn, hkVector4f& arOut)
{
  using namespace DirectX;
  arOut.m_quad = XMVectorOrInt(XMVectorMultiply(*reinterpret_cast<const __m128*>(&arIn.x), vBS2HkScaleSC_Workshop), g_XMIdentityR3);
}

static __forceinline void ConvertNiToHkTransform(const NiTransform& arIn, hkTransformf& arOut)
{
  NI2HK(arIn.m_Rotate, arOut.getRotation());
  NI2HKPos(arIn.m_Translate, arOut.getTranslation());
}

// @f4-second-body 0x14000a540
inline NiPoint3A NiTransform::operator*(const NiPoint3& arPt) const
{
  NiPoint3A kResult;
  kResult = m_Rotate.TransformVector(arPt) * m_fScale + m_Translate;
  return kResult;
}

// Q14: a by-value wrapper around a vector, used for the first row of the matrix product below; the form is chosen for the operand order
struct NiSimd { __m128 m; };
#ifdef __clang__
static __forceinline __m128 Mul(NiSimd a, NiSimd b) { return _mm_mul_ps(a.m, b.m); }
#else
static __forceinline __m128 Mul(NiSimd a, NiSimd b) { return DirectX::operator*(a.m, b.m); }
#endif
__forceinline NiMatrix3 NiMatrix3::operator*(const NiMatrix3& mat) const
{
  using namespace DirectX;
  const NiSimd kA0 = { _mm_load_ps(m_pEntry[0].m_pt) };
  const NiSimd kA1 = { _mm_load_ps(m_pEntry[1].m_pt) };
  const NiSimd kA2 = { _mm_load_ps(m_pEntry[2].m_pt) };
  const XMVECTOR kB1 = _mm_load_ps(mat.m_pEntry[1].m_pt);
  const NiSimd kX0 = { XMVectorSwizzle<0,0,0,0>(_mm_load_ps(mat.m_pEntry[0].m_pt)) };
  const NiSimd kY0 = { XMVectorSwizzle<1,1,1,1>(_mm_load_ps(mat.m_pEntry[0].m_pt)) };
  const NiSimd kZ0 = { XMVectorSwizzle<2,2,2,2>(_mm_load_ps(mat.m_pEntry[0].m_pt)) };
  XMVECTOR r0 = Mul(kX0, kA0);
  r0 += Mul(kY0, kA1);
  r0 += Mul(kZ0, kA2);
  const XMVECTOR r1 = (XMVectorSwizzle<0,0,0,0>(kB1) * kA0.m) + (XMVectorSwizzle<1,1,1,1>(kB1) * kA1.m) + (XMVectorSwizzle<2,2,2,2>(kB1) * kA2.m);
  const XMVECTOR r2 = (XMVectorSwizzle<0,0,0,0>(_mm_load_ps(mat.m_pEntry[2].m_pt)) * kA0.m) + (XMVectorSwizzle<1,1,1,1>(_mm_load_ps(mat.m_pEntry[2].m_pt)) * kA1.m) + (XMVectorSwizzle<2,2,2,2>(_mm_load_ps(mat.m_pEntry[2].m_pt)) * kA2.m);
  return NiMatrix3(r0, r1, r2);
}

inline float NI2HK(float afVal) { return fBS2HkScaleSC_Workshop * afVal; }
static __forceinline void NI2HK(const NiPoint3& arPt, hkVector4f& arOut)
{
  arOut.m_quad.m128_f32[0] = arPt.x * fBS2HkScaleSC_Workshop;
  arOut.m_quad.m128_f32[1] = arPt.y * fBS2HkScaleSC_Workshop;
  arOut.m_quad.m128_f32[2] = arPt.z * fBS2HkScaleSC_Workshop;
  arOut.m_quad.m128_f32[3] = 0.0f;
}
static __forceinline hkVector4f BuildCastVector(const NiPoint3& arLookDir)
{
  hkVector4f v;
  NI2HK(arLookDir, v);
  v.normalize<3>();
  v.m_quad = DirectX::XMVectorMultiply(v.m_quad, DirectX::XMVectorReplicate(Workshop_fDropModeCastDist.Float()));
  return v;
}

struct BSHandleEntry
{
  unsigned int uiFlags;
  unsigned int pad04;
  BSHandleRefObject* pObject;
};
extern BSHandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// @f4-second-body 0x14000ab60
template<>
bool BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(
  BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& arHandle,
  NiPointer<TESObjectREFR>& arspRef)
{
  unsigned int uiHandle = arHandle.iBits;
  if (uiHandle != 0)
  {
    unsigned int uiIndex = uiHandle & 0x1fffff;
    unsigned int uiAge = uiHandle & 0x3e00000;
    BSHandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
    arspRef = static_cast<TESObjectREFR*>(rEntry.pObject);
    unsigned int uiFlags = rEntry.uiFlags;
    if ((uiFlags & 0x4000000) == 0 || (uiFlags & 0x3e00000) != uiAge || (arspRef->m_uiRefCount >> 11) != uiIndex)
    {
      arHandle.iBits = 0;
      arspRef = nullptr;
    }
  }
  else
  {
    arspRef = nullptr;
  }
  return arspRef != nullptr;
}

// @f4-second-body 0x14000ac90
template<>
bool BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(
  const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& arHandle,
  NiPointer<TESObjectREFR>& arspRef)
{
  unsigned int uiHandle = arHandle.iBits;
  if (uiHandle != 0)
  {
    unsigned int uiIndex = uiHandle & 0x1fffff;
    unsigned int uiAge = uiHandle & 0x3e00000;
    BSHandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
    arspRef = static_cast<TESObjectREFR*>(rEntry.pObject);
    unsigned int uiFlags = rEntry.uiFlags;
    if ((uiFlags & 0x4000000) == 0 || (uiFlags & 0x3e00000) != uiAge || (arspRef->m_uiRefCount >> 11) != uiIndex)
    {
      arspRef = nullptr;
    }
  }
  else
  {
    arspRef = nullptr;
  }
  return arspRef != nullptr;
}

inline bool NiMatrix3::Inverse(NiMatrix3& kInverse) const
{
  kInverse.m_pEntry[0].v.x = m_pEntry[1].v.y * m_pEntry[2].v.z - m_pEntry[1].v.z * m_pEntry[2].v.y;
  kInverse.m_pEntry[0].v.y = m_pEntry[0].v.z * m_pEntry[2].v.y - m_pEntry[0].v.y * m_pEntry[2].v.z;
  kInverse.m_pEntry[0].v.z = m_pEntry[0].v.y * m_pEntry[1].v.z - m_pEntry[0].v.z * m_pEntry[1].v.y;
  kInverse.m_pEntry[1].v.x = m_pEntry[1].v.z * m_pEntry[2].v.x - m_pEntry[1].v.x * m_pEntry[2].v.z;
  kInverse.m_pEntry[1].v.y = m_pEntry[0].v.x * m_pEntry[2].v.z - m_pEntry[0].v.z * m_pEntry[2].v.x;
  kInverse.m_pEntry[1].v.z = m_pEntry[0].v.z * m_pEntry[1].v.x - m_pEntry[0].v.x * m_pEntry[1].v.z;
  kInverse.m_pEntry[2].v.x = m_pEntry[1].v.x * m_pEntry[2].v.y - m_pEntry[1].v.y * m_pEntry[2].v.x;
  kInverse.m_pEntry[2].v.y = m_pEntry[0].v.y * m_pEntry[2].v.x - m_pEntry[0].v.x * m_pEntry[2].v.y;
  kInverse.m_pEntry[2].v.z = m_pEntry[0].v.x * m_pEntry[1].v.y - m_pEntry[0].v.y * m_pEntry[1].v.x;

  float fDet = m_pEntry[0].v.x * kInverse.m_pEntry[0].v.x +
        m_pEntry[0].v.y * kInverse.m_pEntry[1].v.x +
        m_pEntry[0].v.z * kInverse.m_pEntry[2].v.x;
  if (fabsf(fDet) <= 1e-6f)
    return false;

  float fInvDet = 1.0f / fDet;
  kInverse.m_pEntry[0].v.x *= fInvDet;
  kInverse.m_pEntry[0].v.y *= fInvDet;
  kInverse.m_pEntry[0].v.z *= fInvDet;
  kInverse.m_pEntry[0].v.w = 0.0f;
  kInverse.m_pEntry[1].v.x *= fInvDet;
  kInverse.m_pEntry[1].v.y *= fInvDet;
  kInverse.m_pEntry[1].v.z *= fInvDet;
  kInverse.m_pEntry[1].v.w = 0.0f;
  kInverse.m_pEntry[2].v.x *= fInvDet;
  kInverse.m_pEntry[2].v.y *= fInvDet;
  kInverse.m_pEntry[2].v.z *= fInvDet;
  kInverse.m_pEntry[2].v.w = 0.0f;
  return true;
}

extern const __m128 xmm_40800000408000004080000040800000;   // (4, 4, 4, 4)
extern const __m128 xmm_bf800000bf800000bf800000bf800000;   // (-1, -1, -1, -1)
extern const __m128 xmm_3e8000003e8000003e8000003e800000;   // (0.25, 0.25, 0.25, 0.25)
extern SettingT<INISettingCollection> Workshop_fWorkshopForwardCastMaxXYBound;
extern void* Workshop_ForwardCastCollector_vftable[];        // ForwardCastCollector vftable
extern const hkTransformf g_vectorfConstants_29_m128_f32_0; // identity hkTransformf

struct hknpRayCastQuery : hknpCollisionQuery
{
  hkcdRay m_ray;
  unsigned int m_flags;
  hknpRayCastQuery() : m_flags(0) {}
};

struct hknpShapeCastQuery : hknpCollisionQuery
{
  const hknpShape* m_shape;
  hkcdRay m_ray;
  float m_maxExtraPenetration;
  hkFlags<unsigned int, unsigned int> m_flags;
  const void* m_shapeTagCodec;
  hknpShapeCastQuery() : m_shape(nullptr), m_maxExtraPenetration(0.001f), m_flags(0), m_shapeTagCodec(nullptr) {}
  hknpShapeCastQuery(const hknpShape& aShape, const hkVector4f& aFrom, const hkVector4f& aTo)
    : m_shape(&aShape), m_maxExtraPenetration(0.001f), m_flags(0), m_shapeTagCodec(nullptr)
  {
    hkVector4f dir;
    dir.setSub(aTo, aFrom);
    dir.setComponent<3>(hkSimdFloat32::getConstant<HK_QUADREAL_1>());
    dir.zeroIfTrue(dir.equalZero());
    m_ray.m_direction = dir;
    hkVector4f inv;
    inv.setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_MAX>(dir);
    inv.setInt24W(dir.greaterEqualZero().getMask<hkVector4ComparisonMask::MASK_XYZ>());
    m_ray.m_invDirection = inv;
    m_ray.m_origin = aFrom;
  }
};

namespace TESHavokUtilities
{
  TESObjectREFR* FindBodyIdRef(const hknpBSWorld& arWorld, hknpBodyId aBodyId);
}

extern "C" bool BSVisit_TraverseScenegraphNPCollision_lambda_e42b014b(NiAVObject* apObj, unsigned int** appCount);
extern "C" NiPoint3* HK2NI_NiPoint3(NiPoint3* apOut, const hkVector4f* apIn);
void ComputeBodyTransf(NiAVObject* apObj, const NiTransform& arTransf, const bhkNPCollisionObject& arCol, hkTransformf& arOut);
bool getBestFitPlane(unsigned int auiCount, const float* apPoints, unsigned int auiStride, const float* apWeights, unsigned int auiWeightStride, float* apPlaneOut);
extern "C" void hkVector4f_setTransformedPos_hkTransformf(hkVector4f* apOut, const hkTransformf* apTransf, const hkVector4f* apIn);
extern "C" unsigned int* bhkNPCollisionObject_GetCollisionFilterInfo(const bhkNPCollisionObject* apCol, unsigned int* apOut);

namespace Workshop
{
  class __declspec(align(16)) ForwardCastCollector : public hknpClosestHitCollector
  {
  public:
    ForwardCastCollector(const hknpBSWorld* apWorld)
      : hknpClosestHitCollector(), pWorld(apWorld)
    {
      *reinterpret_cast<void***>(this) = Workshop_ForwardCastCollector_vftable;
    }
    const hknpBSWorld* pWorld; // 0x90
  };

  class __declspec(align(16)) hknpWorkshopCastCollector : public hknpClosestHitCollector
  {
  public:
    hknpWorkshopCastCollector(const hknpBSWorld& arWorld, bool abFlag1, const TESObjectREFR* apRef, bool abFlag2, bool abFlag3);
    virtual void reset();
    unsigned char pad90[0x20];
  };
}

static inline void ShapeCalcAabb(const hknpShape* apShape, const hkTransformf& arTransf, hkAabb& arAabb)
{
  typedef void (*Fn)(const hknpShape*, const hkTransformf&, hkAabb&);
  (*reinterpret_cast<Fn* const*>(apShape))[0x30 / 8](apShape, arTransf, arAabb);
}

static __forceinline void SetRayEndpoints(hkcdRay& arRay, const hkVector4f& arStart, const hkVector4f& arEnd)
{
  hkVector4f dir;
  dir.setSub(arEnd, arStart);
  dir.setComponent<3>(hkSimdFloat32::getConstant<HK_QUADREAL_1>());
  dir.zeroIfTrue(dir.equalZero());
  arRay.m_direction = dir;
  hkVector4f inv;
  inv.setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_MAX>(dir);
  inv.setInt24W(dir.greaterEqualZero().getMask<hkVector4ComparisonMask::MASK_XYZ>());
  arRay.m_invDirection = inv;
  arRay.m_origin = arStart;
}

static inline NiPoint3 HkVecToBS(const hkVector4f& arVec)
{
  NiPoint3 r;
  r.x = arVec.getComponent(0).getReal() * fHk2BSScaleSC_Workshop;
  r.y = arVec.getComponent(1).getReal() * fHk2BSScaleSC_Workshop;
  r.z = arVec.getComponent(2).getReal() * fHk2BSScaleSC_Workshop;
  return r;
}

void Workshop::CenterPlacementItem(const ContextData& arContext, NiPoint3& arLoc, float& arZRot, float afOffset)
{
  float fRelZ = arZRot - arContext.fZAngle;
  NiMatrix3 kOrigRot;
  kOrigRot.FromEulerAnglesZXY(arZRot, 0.0f, 0.0f);
  NiPoint3 kCenter = kOrigRot * Workshop_ItemBoundOffset;

  NiTransform kToCenter;
  kToCenter.MakeIdentity();
  kToCenter.m_Translate = -kCenter;

  NiTransform kFromCenter;
  kFromCenter.MakeIdentity();
  kFromCenter.m_Translate = kCenter;

  NiTransform kRot;
  kRot.MakeIdentity();
  kRot.m_Rotate.FromEulerAnglesZXY(afOffset, 0.0f, 0.0f);

  NiTransform kItem;
  kItem.m_Translate = NiPoint3::ZERO;
  kItem.m_Rotate.FromEulerAnglesZXY(fRelZ, 0.0f, 0.0f);
  kItem.m_fScale = 1.0f;

  kItem = kFromCenter * kRot * kToCenter * kItem;
  float fZ, fX, fY;
  kItem.m_Rotate.ToEulerAnglesZXY(fZ, fX, fY);
  arLoc += kItem.m_Translate;
  arZRot = fZ + arContext.fZAngle;
}

bool Workshop::CastSelection(const ContextData& arContext, const PlacementItemData& arItemData, GroundInfo& arGroundInfo,
              const hkVector4f& arCastVec, NiPoint3& arLoc, NiPoint3& arEuler,
              RefArena& arIgnoreRefs, BodyIdArena& arIgnoreBodies)
{
  bool bResult = false;
  bhkWorld* pWorld = arContext.pParentCell ? arContext.pParentCell->GetHavokWorld() : nullptr;
  if (!pWorld || !pWorld->pWorld)
    return false;

  if (arItemData.ForwardCast) {
    bhkNPCollisionObject* pBody = static_cast<bhkNPCollisionObject**>(arItemData.BodyA.data)[0];
    hkAabb aabb;
    ShapeCalcAabb(pBody->GetShape(), g_vectorfConstants_29_m128_f32_0, aabb);

    float maxExt = Workshop_fWorkshopForwardCastMaxXYBound.Float();
    if (aabb.m_max.m_quad.m128_f32[0] > maxExt) aabb.m_max.m_quad.m128_f32[0] = maxExt;
    if (aabb.m_max.m_quad.m128_f32[1] > maxExt) aabb.m_max.m_quad.m128_f32[1] = maxExt;
    if (aabb.m_max.m_quad.m128_f32[2] > maxExt) aabb.m_max.m_quad.m128_f32[2] = maxExt;
    float minExt = -maxExt;
    if (aabb.m_min.m_quad.m128_f32[0] < minExt) aabb.m_min.m_quad.m128_f32[0] = minExt;
    if (aabb.m_min.m_quad.m128_f32[1] < minExt) aabb.m_min.m_quad.m128_f32[1] = minExt;
    if (aabb.m_min.m_quad.m128_f32[2] < minExt) aabb.m_min.m_quad.m128_f32[2] = minExt;

    hkVector4f castDir;
    castDir.m_quad = _mm_mul_ps(xmm_40800000408000004080000040800000, arCastVec.m_quad);

    NiPoint3 lookDir = arContext.LookDir;
    float lookLen = sqrtf(lookDir.x * lookDir.x + lookDir.y * lookDir.y + lookDir.z * lookDir.z);
    if (lookLen > 1e-6f) {
      float inv = 1.0f / lookLen;
      lookDir.x *= inv;
      lookDir.y *= inv;
      lookDir.z *= inv;
    } else {
      lookDir = NiPoint3(0.0f, 0.0f, 0.0f);
    }

    float faceY = (lookDir.y > 0.0f) ? aabb.m_max.m_quad.m128_f32[1] : aabb.m_min.m_quad.m128_f32[1];
    hkVector4f corners[4];
    for (unsigned int i = 0; i < 4; ++i) {
      corners[i] = aabb.m_max;
      corners[i].m_quad.m128_f32[1] = faceY;
      if (i == 1) {
        corners[i].m_quad.m128_f32[2] = aabb.m_min.m_quad.m128_f32[2];
      } else if (i == 2) {
        corners[i].m_quad.m128_f32[2] = aabb.m_min.m_quad.m128_f32[2];
        corners[i].m_quad.m128_f32[0] = aabb.m_min.m_quad.m128_f32[0];
      } else if (i == 3) {
        corners[i].m_quad.m128_f32[0] = aabb.m_min.m_quad.m128_f32[0];
      }
    }

    float edgeDistSq[4];
    float maxEdgeSq = 0.0f;
    for (unsigned int i = 0; i < 4; ++i) {
      unsigned int next = (i < 3) ? (i + 1) : 0;
      hkVector4f d;
      d.m_quad = _mm_sub_ps(corners[i].m_quad, corners[next].m_quad);
      float sq = d.m_quad.m128_f32[0] * d.m_quad.m128_f32[0] +
           d.m_quad.m128_f32[1] * d.m_quad.m128_f32[1] +
           d.m_quad.m128_f32[2] * d.m_quad.m128_f32[2];
      edgeDistSq[i] = sq;
      if (sq > maxEdgeSq) maxEdgeSq = sq;
    }
    float fitTolerance = maxEdgeSq * 4.0f;

    hkTransformf bodyTransf;
    pBody->GetTransform(bodyTransf);

    NiTransform itemTransf;
    itemTransf.m_Translate = arLoc;
    itemTransf.m_Rotate.FromEulerAnglesZXY(arEuler.z, arEuler.x, arEuler.y);
    itemTransf.m_fScale = 1.0f;

    TESObjectREFR* pBodyRef = TESObjectREFR::FindReferenceFor3D(pBody->pSceneObj);
    if (pBodyRef) {
      ComputeBodyTransf(pBodyRef->Get3D(), itemTransf, *pBody, bodyTransf);
    }

    hkVector4f negCast;
    negCast.m_quad = _mm_mul_ps(xmm_bf800000bf800000bf800000bf800000, arCastVec.m_quad);
    negCast.normalize<3>();

    NiPoint3 playerDiff = pPlayer->data.Location - arLoc;
    float horizDist = sqrtf(playerDiff.x * playerDiff.x + playerDiff.y * playerDiff.y) * fBS2HkScaleSC_Workshop;
    hkVector4f pullBack;
    pullBack.m_quad = _mm_mul_ps(negCast.m_quad, _mm_set_ps1(horizDist));
    castDir.m_quad = _mm_sub_ps(castDir.m_quad, pullBack.m_quad);

    NiPoint3 pullBackBS = HkVecToBS(pullBack);
    NiPoint3 startLoc(arLoc.x + pullBackBS.x, arLoc.y + pullBackBS.y, arLoc.z + pullBackBS.z);

    NiMatrix3 ctxRot;
    ctxRot.FromEulerAnglesZXY(arContext.fZAngle, 0.0f, 0.0f);
    bodyTransf.getRotation().getColumn<0>().m_quad = DirectX::XMVectorAndInt(_mm_load_ps(ctxRot.m_pEntry[0].m_pt), DirectX::g_XMMask3);
    bodyTransf.getRotation().getColumn<1>().m_quad = DirectX::XMVectorAndInt(_mm_load_ps(ctxRot.m_pEntry[1].m_pt), DirectX::g_XMMask3);
    bodyTransf.getRotation().getColumn<2>().m_quad = DirectX::XMVectorAndInt(_mm_load_ps(ctxRot.m_pEntry[2].m_pt), DirectX::g_XMMask3);

    RefArena localHitRefs;
    BodyIdArena localHitBodies;
    bool bBadSurface = false;
    unsigned int hitCount = 0;
    float minHitDist = FLT_MAX;
    hkVector4f hitPts[4];
    float weights[4];

    for (unsigned int i = 0; i < 4; ++i) {
      hkVector4f rayStart;
      hkVector4f_setTransformedPos_hkTransformf(&rayStart, &bodyTransf, &corners[i]);
      rayStart.m_quad = _mm_add_ps(rayStart.m_quad, pullBack.m_quad);
      hkVector4f rayEnd;
      rayEnd.m_quad = _mm_add_ps(rayStart.m_quad, castDir.m_quad);

      hknpRayCastQuery query;
      SetRayEndpoints(query.m_ray, rayStart, rayEnd);
      hknpBSCustomCollisionFilter filter(0x20022016ULL);
      query.m_filterData.m_collisionFilterInfo = hknpBSCustomCollisionFilter_QueryFilterValueSC;
      query.m_filter = &filter;

      ForwardCastCollector collector(pWorld->pWorld);
      pWorld->pWorld->castRay(query, &collector);

      if (collector.m_hasHit) {
        TESObjectREFR* pHitRef = TESHavokUtilities::FindBodyIdRef(*pWorld->pWorld, collector.m_hit.m_hitBodyInfo.m_bodyId);
        if (pHitRef) {
          const TESForm* pBase = reinterpret_cast<const TESForm*>(pHitRef->data.pObjectReference);
          if (pBase && pBase->cFormType == 0x20) {
            bhkNPCollisionObject* pHitCol = bhkNPCollisionObject::Getbhk(pWorld->pWorld, collector.m_hit.m_hitBodyInfo.m_bodyId);
            NiAVObject* pHitObj = pHitCol ? pHitCol->pSceneObj : nullptr;
            if (pHitObj) {
              hknpBSWorld* pWView = pWorld->pWorld;
              pWView->m_safety.acquireReadAccess();
              unsigned int filterInfo = *reinterpret_cast<const unsigned int*>(
                pWView->pBodies + static_cast<size_t>(collector.m_hit.m_hitBodyInfo.m_bodyId.m_value) * 0x90 + 0x44);
              pWView->m_safety.releaseReadAccess();
              unsigned int count = 0;
              unsigned int* pCount = &count;
              BSVisit_TraverseScenegraphNPCollision_lambda_e42b014b(pHitObj, &pCount);
              if (count == 0 || (filterInfo & 0x7f) == 2)
                bBadSurface = true;
            }
          }
          AddUniqueToArena(localHitRefs, pHitRef);
        } else if ((collector.m_hit.m_hitBodyInfo.m_shapeCollisionFilterInfo >> 16) == 7) {
          AddUniqueToArena(localHitBodies, collector.m_hit.m_hitBodyInfo.m_bodyId);
        }

        hitPts[i] = collector.m_hit.m_position;
        hkVector4f d = query.m_ray.m_direction;
        float rayLen = sqrtf(d.m_quad.m128_f32[0] * d.m_quad.m128_f32[0] +
                  d.m_quad.m128_f32[1] * d.m_quad.m128_f32[1] +
                  d.m_quad.m128_f32[2] * d.m_quad.m128_f32[2]);
        float hitDist = rayLen * collector.m_hit.m_fraction;
        if (hitDist < minHitDist) minHitDist = hitDist;
        weights[i] = 1.0f;
        ++hitCount;
      } else {
        hitPts[i] = rayStart;
        weights[i] = 0.0f;
      }
    }

    bool bBadFit = false;
    hkVector4f planeNormal;
    planeNormal.m_quad = _mm_setzero_ps();
    if (hitCount > 2) {
      float plane[4];
      getBestFitPlane(4, &hitPts[0].m_quad.m128_f32[0], 16, weights, 4, plane);
      planeNormal.m_quad = _mm_setr_ps(plane[0], plane[1], plane[2], 0.0f);
      for (unsigned int i = 0; i < 4 && !bBadFit; ++i) {
        unsigned int next = (i < 3) ? (i + 1) : 0;
        hkVector4f d;
        d.m_quad = _mm_sub_ps(hitPts[i].m_quad, hitPts[next].m_quad);
        float sq = d.m_quad.m128_f32[0] * d.m_quad.m128_f32[0] +
             d.m_quad.m128_f32[1] * d.m_quad.m128_f32[1] +
             d.m_quad.m128_f32[2] * d.m_quad.m128_f32[2];
        if (fabsf(sq - edgeDistSq[i]) > fitTolerance)
          bBadFit = true;
      }
    }

    if (fabsf(planeNormal.m_quad.m128_f32[2]) <= 0.2f && hitCount > 2 &&
      planeNormal.m_quad.m128_f32[0] == planeNormal.m_quad.m128_f32[0] &&
      planeNormal.m_quad.m128_f32[1] == planeNormal.m_quad.m128_f32[1] &&
      planeNormal.m_quad.m128_f32[2] == planeNormal.m_quad.m128_f32[2]) {
      hkVector4f castNorm = castDir;
      castNorm.normalize<3>();
      float dot = castNorm.m_quad.m128_f32[0] * planeNormal.m_quad.m128_f32[0] +
            castNorm.m_quad.m128_f32[1] * planeNormal.m_quad.m128_f32[1] +
            castNorm.m_quad.m128_f32[2] * planeNormal.m_quad.m128_f32[2];
      if (dot > 0.0f)
        planeNormal.m_quad = _mm_mul_ps(planeNormal.m_quad, xmm_bf800000bf800000bf800000bf800000);

      hkVector4f avgHit;
      avgHit.m_quad = _mm_setzero_ps();
      for (unsigned int i = 0; i < 4; ++i)
        avgHit.m_quad = _mm_add_ps(avgHit.m_quad, hitPts[i].m_quad);
      avgHit.m_quad = _mm_mul_ps(avgHit.m_quad, xmm_3e8000003e8000003e8000003e800000);

      NiPoint3 fwd = itemTransf.m_Rotate * NiPoint3(0.0f, -1.0f, 0.0f);
      float fDot = fwd.x * planeNormal.m_quad.m128_f32[0] +
            fwd.y * planeNormal.m_quad.m128_f32[1] +
            fwd.z * planeNormal.m_quad.m128_f32[2];
      if (fDot > 1.0f) fDot = 1.0f;
      if (fDot < -1.0f) fDot = -1.0f;
      float angle = acosf(fDot);
      float crossDot = (-planeNormal.m_quad.m128_f32[1]) * fwd.x + planeNormal.m_quad.m128_f32[0] * fwd.y;
      if (crossDot > 0.0f)
        angle = -angle;
      arEuler.z += angle;
      arLoc = HkVecToBS(avgHit);

      for (RefArena::Page* pg = localHitRefs.pHead; pg; pg = pg->pNext) {
        TESObjectREFR** cur = (pg == localHitRefs.pHead) ? localHitRefs.pCurrHeadPos : pg->entries;
        TESObjectREFR** end = (pg == localHitRefs.pCurr) ? localHitRefs.pCurrAddPos : (pg->entries + 32);
        for (; cur < end; ++cur) {
          if (*cur)
            arIgnoreRefs.Emplace(*cur);
        }
      }
      for (BodyIdArena::Page* pg = localHitBodies.pHead; pg; pg = pg->pNext) {
        hknpBodyId* cur = (pg == localHitBodies.pHead) ? localHitBodies.pCurrHeadPos : pg->entries;
        hknpBodyId* end = (pg == localHitBodies.pCurr) ? localHitBodies.pCurrAddPos : (pg->entries + 32);
        for (; cur < end; ++cur)
          arIgnoreBodies.Emplace(*cur);
      }
      return !bBadFit && !bBadSurface;
    } else if (hitCount != 0) {
      float distBS = minHitDist * fHk2BSScaleSC_Workshop;
      arLoc.x = startLoc.x + lookDir.x * distBS;
      arLoc.y = startLoc.y + lookDir.y * distBS;
      arLoc.z = startLoc.z + lookDir.z * distBS;
      arGroundInfo.Unsupported = true;
      return true;
    }
    return false;
  }

  if (arGroundInfo.CeilingHeight > -FLT_MAX) {
    NiPointer<TESObjectREFR> spItem;
    RefHandleInterface::GetSmartPointer(arItemData.hPlacementItem, spItem);
    if (spItem) {
      arLoc.z = arGroundInfo.CeilingHeight - (spItem->GetBoundMax() - spItem->GetBoundMin()).z + arItemData.ZOffset;
      if (arGroundInfo.pCeilingRef)
        AddUniqueToArena(arIgnoreRefs, arGroundInfo.pCeilingRef);
      bResult = true;
      arEuler.x = 0.0f;
      arEuler.y = 0.0f;
      return bResult;
    }
  }

  hknpWorkshopCastCollector collector(*pWorld->pWorld, true, nullptr, true, false);
  bhkNPCollisionObject* pBestBody = nullptr;
  if (arItemData.BodyA.size == 1) {
    pBestBody = static_cast<bhkNPCollisionObject**>(arItemData.BodyA.data)[0];
  }
  if (!pBestBody) {
    float bestMaxZ = -FLT_MAX;
    bhkNPCollisionObject** ppCols = static_cast<bhkNPCollisionObject**>(arItemData.BodyA.data);
    for (unsigned int i = 0; i < arItemData.BodyA.size; ++i) {
      bhkNPCollisionObject* pCol = ppCols[i];
      hkAabb aabb;
      pCol->GetAabb(aabb);
      if (aabb.m_max.m_quad.m128_f32[2] > bestMaxZ) {
        bestMaxZ = aabb.m_max.m_quad.m128_f32[2];
        pBestBody = pCol;
      }
    }
  }
  if (pBestBody) {
    hkTransformf bodyTransf;
    pBestBody->GetTransform(bodyTransf);

    NiTransform itemTransf;
    itemTransf.m_Translate = arLoc;
    itemTransf.m_Rotate.FromEulerAnglesZXY(arEuler.z, arEuler.x, arEuler.y);
    itemTransf.m_fScale = 1.0f;

    NiPointer<TESObjectREFR> spItem;
    RefHandleInterface::GetSmartPointer(arItemData.hPlacementItem, spItem);
    NiAVObject* pItem3D = spItem ? spItem->Get3D() : nullptr;
    ComputeBodyTransf(pItem3D, itemTransf, *pBestBody, bodyTransf);

    collector.reset();
    const hknpShape* pShape = pBestBody->GetShape();
    if (arItemData.DropProxyA.size != 0)
      pShape = static_cast<hknpShape**>(arItemData.DropProxyA.data)[0];

    hkVector4f startPos = bodyTransf.getTranslation();
    hkVector4f endPos;
    endPos.setAdd(startPos, arCastVec);
    hknpShapeCastQuery query(*pShape, startPos, endPos);

    unsigned int colFilter = 0;
    query.m_filterData.m_collisionFilterInfo = *bhkNPCollisionObject_GetCollisionFilterInfo(pBestBody, &colFilter);

    hknpBSWorld* pWView = pWorld->pWorld;
    pWView->m_safety.acquireReadAccess();
    query.m_filter = *reinterpret_cast<const hknpBSCustomCollisionFilter* const*>(pWView->pWorldFilterObj + 0x5e8);
    pWView->m_safety.releaseReadAccess();

    hkRotationf rot = bodyTransf.getRotation();
    {
      bhkAutoWorldMark mark(pWorld, bhkAutoWorldMark::Read);
      pWorld->pWorld->castShape(query, rot, &collector, nullptr);
    }

    if (collector.m_hasHit) {
      float scale = (query.m_ray.m_direction.m_quad.m128_f32[3] != 0.0f)
        ? (collector.m_hit.m_fraction / query.m_ray.m_direction.m_quad.m128_f32[3])
        : 0.0f;
      hkVector4f offsetHK;
      offsetHK.m_quad = _mm_mul_ps(_mm_set_ps1(scale), arCastVec.m_quad);
      NiPoint3 offsetBS;
      HK2NI_NiPoint3(&offsetBS, &offsetHK);
      arLoc.x += offsetBS.x;
      arLoc.y += offsetBS.y;
      arLoc.z += offsetBS.z;
      if (offsetBS.z > arGroundInfo.GroundHeight) {
        TESObjectREFR* pHitRef = TESHavokUtilities::FindBodyIdRef(*pWorld->pWorld, collector.m_hit.m_hitBodyInfo.m_bodyId);
        if (pHitRef)
          AddUniqueToArena(arIgnoreRefs, pHitRef);
        else if ((collector.m_hit.m_hitBodyInfo.m_shapeCollisionFilterInfo >> 16) == 7)
          AddUniqueToArena(arIgnoreBodies, collector.m_hit.m_hitBodyInfo.m_bodyId);
        bResult = true;
      }
    }
  }

  arEuler.x = 0.0f;
  arEuler.y = 0.0f;
  return bResult;
}

Workshop::hknpCountIntersectingRefsCollector::hknpCountIntersectingRefsCollector(
  const TESObjectREFR* apRef, const TESObjectREFR* apSnappedRef,
  const BSTSmartPointer<BSConnectPoint::Parent, BSTSmartPointerIntrusiveRefCount>& arPoint,
  const bhkWorld& arWorld, RefArena& arIgnoreRefs)
  : hknpUniqueBodyIdHitCollector(),
   IgnoreBody(hknpBodyId::invalid()),
   kScrap(),
   uiScrapCount(0),
   uiScrapCap(6),
   pScrapData(nullptr),
   pScrapExtra(nullptr),
   pIgnoreRefs(&arIgnoreRefs),
   spSnappedPoint(arPoint),
   pRef(apRef),
   pSnappedRef(apSnappedRef),
   pWorld(&arWorld),
   iCount(0)
{
  CountRefScrapPage* p = static_cast<CountRefScrapPage*>(kScrap.Allocate(sizeof(CountRefScrapPage)));
  p->uiUsed = 0;
  p->pNext = nullptr;
  pScrapData = p;
}

bool Workshop::hknpClosestConnectPointCollector::getClosestSnapPointTransf(
  NiTransform& arOutTransform,
  BSTSmartPointer<BSConnectPoint::Parent, BSTSmartPointerIntrusiveRefCount>& arOutPoint,
  unsigned int auiIndex) const
{
  const SnapPointEntry* pEntry = GetSnapEntry(auiIndex);
  if (!pEntry)
    return false;
  arOutTransform.m_Rotate.m_pEntry[0] = pEntry->Transform.m_Rotate.m_pEntry[0];
  arOutTransform.m_Rotate.m_pEntry[1] = pEntry->Transform.m_Rotate.m_pEntry[1];
  arOutTransform.m_Rotate.m_pEntry[2] = pEntry->Transform.m_Rotate.m_pEntry[2];
  arOutTransform.m_Translate.x = pEntry->Transform.m_Translate.x;
  arOutTransform.m_Translate.y = pEntry->Transform.m_Translate.y;
  arOutTransform.m_Translate.z = pEntry->Transform.m_Translate.z;
  arOutTransform.m_fScale = pEntry->Transform.m_fScale;
  arOutPoint = pEntry->spParent;
  return true;
}

bool Workshop::GroundInfo::ClampToGround(const PlacementItemData& arItemData, NiPoint3& arLoc, bool abFlag)
{
  if (arItemData.ClampUp) {
    if (arLoc.z - arItemData.ZOffset < GroundHeight)
      arLoc.z = GroundHeight + arItemData.ZOffset;
    return false;
  }
  if (arItemData.SinkDepth != 0.0f && SinkValid)
    return false;
  if (GroundHeight > -FLT_MAX && (abFlag || arLoc.z - arItemData.ZOffset - GroundHeight <= (Workshop_fDropModeCastDist_uValue_str * fHk2BSScaleSC_Workshop))) {
    float targetZ = GroundHeight + arItemData.ZOffset;
    if ((abFlag || fabsf(arLoc.z - targetZ) < 10.0f ||
      PointInFrustum(NiPoint3(arLoc.x, arLoc.y, targetZ), Main_WorldRootCamera(), Workshop_fPointInFrustumRadius.Float())) &&
      (!arItemData.ForwardCast || arLoc.z < targetZ)) {
      arLoc.z = targetZ;
      return true;
    }
  }
  return false;
}

// @f4-second-body 0x1402419b0
void Workshop::GroundInfo::CorrectZLocation(const PlacementItemData& arItemData, float& arZ)
{
  if (arItemData.ClampUp)
    return;
  if (arItemData.SinkDepth != 0.0f && IsGround) {
    if (GroundHeight > -FLT_MAX && !SinkValid && BoundMaxZ - BoundHeight <= GroundHeight) {
      arZ = GroundHeight - arItemData.SinkDepth + arItemData.ZOffset;
      SinkValid = true;
    }
  } else if (GroundHeight > -FLT_MAX && arZ - arItemData.ZOffset < GroundHeight) {
    arZ = GroundHeight + arItemData.ZOffset;
  }
}

static inline NiPoint3 UnitCrossInline(const NiPoint3& a, const NiPoint3& b) {
  float cx = a.y * b.z - a.z * b.y;
  float cy = a.z * b.x - a.x * b.z;
  float cz = a.x * b.y - a.y * b.x;
  float fLength = sqrtf(cx * cx + cy * cy + cz * cz);
  if (fLength > 1e-06f)
    return NiPoint3(cx, cy, cz) / fLength;
  return NiPoint3(0.0f, 0.0f, 0.0f);
}
static inline NiPoint3 PlacementLocation(const Workshop::ContextData& arContext, const NiPoint3& arFwd, const NiPoint3& arRight, const NiPoint3& arUp)
{
  return arContext.LookPos + arFwd * Workshop_PlacementItemTranslLS.y + arRight * Workshop_PlacementItemTranslLS.x + arUp * Workshop_PlacementItemTranslLS.z;
}
static inline void MoveToGround(NiPoint3& arLocation, const NiPoint3& arGround, float afOldZ) { arLocation.z += arGround.z - afOldZ; }
// src: PC_PDB_2019 0x1401ef4e0
void Workshop::Update(const ContextData& arContext)
{
  if (Workshop_ExitSignaled) {
    bool bForce = Workshop_AllowReentryOnExit;
    Workshop_ExitSignaled = false;
    ProcessExitWorkshop(arContext, bForce);
    return;
  }
  NiPointer<TESObjectREFR> spworkshop;
  RefHandleInterface::GetSmartPointer(Workshop_hCurrentWorkshop, spworkshop);

  if (Workshop_BuildTimer > 0.0f)
    Workshop_BuildTimer -= appTimer_fDelta;
  if (Workshop_BuildTimer < 0.0f)
    Workshop_BuildTimer = 0.0f;

  CheckPlayerPosition(spworkshop);
  if (static_cast<int>(pPlayer->nWeaponState) >= 3)
    DrawPlayerWeapon(pPlayer, false);

  ProcessResourceRecalculations();
  DropUnsupportedItems(arContext);
  ProcessExpandActiveEdit(arContext);

  NiPointer<TESObjectREFR> spworkshopRef;
  RefHandleInterface::GetSmartPointer(Workshop_hPlacementItem, spworkshopRef);
  const bool bIsSpline = spworkshopRef && spworkshopRef->IsSpline();

  ObjectRefHandle hcurrentWorkshopEdit =
    ((Workshop_hPlacementItem != ObjectRefHandle::hNull && Workshop_bActiveEdit) || !Workshop_bEditMode)
    ? static_cast<const BSUntypedPointerHandle<21, 5>&>(Workshop_hPlacementItem)
    : ObjectRefHandle::hNull;

  NiPointer<TESObjectREFR> spworkshopItem;
  RefHandleInterface::GetSmartPointer(hcurrentWorkshopEdit, spworkshopItem);

  if (spworkshopItem && !Workshop_bEditMode && !spworkshopItem->Is3DLoaded())
    return;

  Workshop_bCurrentItemIntersecting = false;
  Workshop_bAllAttachedSplinesValid = true;
  Workshop_bSplineIntersecting = false;

  if (spworkshopItem) {
    const NiPoint3 rightVector = NiPoint3::UNIT_Z.UnitCross(arContext.LookDir);
    const NiPoint3 upVector = !Workshop_bAdjustMode ? rightVector.UnitCross(arContext.LookDir) : NiPoint3::UNIT_Z;
    const NiPoint3 fwdVector = !Workshop_bAdjustMode ? arContext.LookDir : UnitCrossInline(rightVector, upVector);

    // Q14: the placement is computed by a helper of its own (its name is not known from the game) and kept in origLoc first
    NiPoint3 origLoc = PlacementLocation(arContext, fwdVector, rightVector, upVector);
    NiPoint3 workshopItemLoc = origLoc;
    NiPoint3 expandedOffset = NiPoint3::ZERO;

    if (Workshop_MultiSelect && Workshop_CurrentPlacementItemData.IsSetFlag()) {
      NiPointer<TESObjectREFR> spgroundItem;
      RefHandleInterface::GetSmartPointer(Workshop_CurrentPlacementItemData.hPlacementItem, spgroundItem);
      if (spgroundItem != spworkshopItem) {
        expandedOffset = spworkshopItem->GetLocation() - spgroundItem->GetLocation();
      }
    }

    float fworkshopZRot = arContext.fZAngle + Workshop_fItemZRotation;
    const float origZRot = fworkshopZRot;
    bool bClamped = false;
    bool bSnappedAny = false;
    bool bSnapped = false;

    NiAVObject* p3D = spworkshopItem->Is3DLoaded() ? spworkshopItem->Get3D() : nullptr;
    if (p3D && !Workshop_CurrentPlacementItemData.IsSetFlag()) {
      Actor* pTurret = IsTurret(spworkshopItem);
      if (pTurret && pTurret->pCurrentProcess)
        pTurret->pCurrentProcess->ForceFadeToNormal(pTurret);

      BSFadeNodeView* pFade = AsFadeNode(p3D);
      if (pFade) {
        pFade->fFadeB4 = 1.0f;
        pFade->fFadeA4 = 1.0f;
        pFade->fFadeA0 = 1.0f;
        pFade->SetBit(0x2000000000ULL, true);
      }

      NiAVObjectView* pObjView = reinterpret_cast<NiAVObjectView*>(p3D);
      Workshop_fKeepDistanceFromContextCamera = pObjView->fRadius * 0.5f;
      if (!Workshop_bEditMode) {
        float minDist = pObjView->fRadius * 2.0f;
        float dist = Workshop_PlacementItemTranslLS.y > minDist ? Workshop_PlacementItemTranslLS.y : minDist;
        Workshop_PlacementItemTranslLS.y = Workshop_fMaxPushAwayDistance_uValue_str < dist ? Workshop_fMaxPushAwayDistance_uValue_str : dist;
        origLoc = PlacementLocation(arContext, fwdVector, rightVector, upVector);
        workshopItemLoc = origLoc;
      }

      bhkWorld* pw = arContext.pParentCell ? arContext.pParentCell->GetHavokWorld() : nullptr;
      if (pw) {
        Lambda visitor = { &pw };
        BSVisit::TraverseScenegraphNPCollision(p3D, visitor);
      }

      if (!PowerUtils::ItemIsPowerReceiver(*spworkshopItem))
        pObjView->SetBit(8ULL, false);

      Workshop_CurrentPlacementItemData.Set(*spworkshopItem);
      if (Workshop_CurrentPlacementItemData.Recenter) {
        Workshop_ItemBoundOffset = Workshop_CurrentPlacementItemData.spRecenterPoint.pPtr->vPosition;
      } else {
        NiMatrix3 worldRotInv;
        pObjView->world.m_Rotate.Inverse(worldRotInv);
        NiPoint3 delta = pObjView->worldBoundCenter - pObjView->world.m_Translate;
        Workshop_ItemBoundOffset = worldRotInv * delta;
      }
    }

    NiMatrix3 boundRotation;
    boundRotation.FromEulerAnglesZXY(origZRot, 0.0f, 0.0f);
    workshopItemLoc -= boundRotation * Workshop_ItemBoundOffset;
    CenterPlacementItem(arContext, workshopItemLoc, fworkshopZRot, Workshop_fItemZRotDelta);

    if (!bIsSpline && p3D) {
      spworkshopRef->RegisterWithPrecomputedVisibility();
      if (spworkshopRef->IsInGameFormFlagSet(4))
        spworkshopRef->StoreRefAttachNodeInitialPosition();
    }

    NiPoint3 groundReferenceLoc = workshopItemLoc - expandedOffset;
    const float origGroundZ = groundReferenceLoc.z;

    GroundInfo groundInfo;

    if (Workshop_CurrentPlacementItemData.HasBodies()) {
      NiTransform itemTransform;
      itemTransform.m_Translate = groundReferenceLoc;
      itemTransform.m_Rotate.FromEulerAnglesZXY(fworkshopZRot, 0.0f, 0.0f);
      itemTransform.m_fScale = 1.0f;
      GetGroundInfo(groundInfo, Workshop_CurrentPlacementItemData, spworkshopItem, itemTransform, nullptr, false);
      if (Workshop_CurrentPlacementItemData.ForwardCast)
        fworkshopZRot += Workshop_CurrentPlacementItemData.ForwardCastZRot;
    }

    if (!Workshop_bAdjustMode && !bIsSpline) {
      if (Workshop_CurrentPlacementItemData.IsClampUp()) {
        if (groundReferenceLoc.z - Workshop_CurrentPlacementItemData.ZOffset < groundInfo.GroundHeight)
          groundReferenceLoc.z = Workshop_CurrentPlacementItemData.ZOffset + groundInfo.GroundHeight;
      } else if ((Workshop_CurrentPlacementItemData.SinkDepth == 0.0f || !groundInfo.GetSinkValid()) && groundInfo.GroundHeight > -FLT_MAX) {
        if (groundReferenceLoc.z - Workshop_CurrentPlacementItemData.ZOffset - groundInfo.GroundHeight <= (Workshop_fDropModeCastDist_uValue_str * fHk2BSScaleSC_Workshop)) {
          float targetZ = Workshop_CurrentPlacementItemData.ZOffset + groundInfo.GroundHeight;
          if ((fabsf(groundReferenceLoc.z - targetZ) < 10.0f ||
            PointInFrustum(NiPoint3(groundReferenceLoc.x, groundReferenceLoc.y, targetZ), Main_WorldRootCamera(), Workshop_fPointInFrustumRadius.Float())) &&
            (!Workshop_CurrentPlacementItemData.ForwardCast || groundReferenceLoc.z < targetZ)) {
            groundReferenceLoc.z = targetZ;
          }
        }
      }
    }

    Workshop_kLastGroundInfo = groundInfo;

    TESObjectREFR* pforwardSettledRef = nullptr;
    RefArena ignoreIntersectRefsA;
    BodyIdArena ignoreBodiesA;

    if (Workshop_CurrentPlacementItemData.HasBodies()) {
      NiPoint3 workshopItemRot;
      workshopItemRot.x = spworkshopItem->GetAngle().x;
      workshopItemRot.y = spworkshopItem->GetAngle().y;
      workshopItemRot.z = fworkshopZRot;

      if (!Workshop_MultiSelect && !BSTArrEmpty(Workshop_CurrentPlacementItemData.SnapPointsA) && BSTArrSize(Workshop_CurrentPlacementItemData.SnapPointsA) < uWorkshopSnapTargetOnlyThreshold_uValue_str) {
        if (Workshop_CurrentPlacementItemData.ForwardCast) {
          NiPoint3 workshopItemEuler(spworkshopItem->GetAngle().x, spworkshopItem->GetAngle().y, fworkshopZRot);
          hkVector4f castVector = BuildCastVector(arContext.LookDir);
          bClamped = CastSelection(arContext, Workshop_CurrentPlacementItemData, groundInfo, castVector, groundReferenceLoc, workshopItemEuler, ignoreIntersectRefsA, ignoreBodiesA);
          if (bClamped) {
            fworkshopZRot = workshopItemEuler.z + Workshop_CurrentPlacementItemData.ForwardCastZRot;
            ignoreIntersectRefsA.ForEach([&](TESObjectREFR* apRef) -> int {
              pforwardSettledRef = apRef;
              return pforwardSettledRef == nullptr ? 1 : 0;
            });
          }
        }

        bhkWorld* pw = arContext.pParentCell ? arContext.pParentCell->GetHavokWorld() : nullptr;
        if (pw) {
          hknpBSWorld* pbsWorld = pw->pWorld;
          float snapRadius = Workshop_CurrentPlacementItemData.SnapPointQueryRadius;
          __declspec(align(16)) unsigned char shapeBuffer[0x100];
          hknpSphereShape::createInPlace(hkVector4f::getZero(), NI2HK(snapRadius), shapeBuffer, sizeof(shapeBuffer));

          NiTransform itemTransform;
          itemTransform.m_Translate = groundReferenceLoc;
          itemTransform.m_Rotate.FromEulerAnglesZXY(fworkshopZRot, 0.0f, 0.0f);
          itemTransform.m_fScale = 1.0f;

          hkTransformf queryTransformHK;
          ConvertNiToHkTransform(itemTransform, queryTransformHK);

          hknpClosestConnectPointCollector collector(spworkshopItem, snapRadius, itemTransform, *pw);

          typedef BSTSmartPointer<BSConnectPoint::Parent, BSTSmartPointerIntrusiveRefCount> SnapPtr;
          for (auto& snapRaw : Workshop_CurrentPlacementItemData.SnapPointsA) {
            SnapPtr& snap = *&snapRaw;
            NiPoint3 pt = itemTransform * snap.pPtr->vPosition;
            if (PointInFrustum(pt, Main_WorldRootCamera(), Workshop_fPointInFrustumRadius.Float())) {
              NiTransform ksnapPointTransform;
              ksnapPointTransform = NiTransform_IDENTITY;
              ksnapPointTransform.m_Translate = pt;
              hkTransformf kqueryTransformHK;
              ConvertNiToHkTransform(ksnapPointTransform, kqueryTransformHK);
              collector.SetParentConnectPoint(snap);

              hknpClosestPointsQuery query(reinterpret_cast<const hknpShape*>(shapeBuffer), 0.0f);
              hknpBSCustomCollisionFilter customFilter(0x4008006ULL);
              query.setCollisionFilterInfo(hknpBSCustomCollisionFilter_QueryFilterValueSC);
              query.setFilter(&customFilter);
              {
                bhkAutoWorldMark mark(pw, bhkAutoWorldMark::Read);
                pbsWorld->getClosestPoints(query, kqueryTransformHK, &collector);
              }
            }
          }

          unsigned int totalSnaps = 0;
          if (collector.BestSnap.fBestDist != FLT_MAX)
            totalSnaps = collector.SnapEntriesA.size + 1;
          Workshop_SnapCandidateCount = totalSnaps;
          if (Workshop_CurrentSnapCandidate > totalSnaps)
            Workshop_CurrentSnapCandidate = 0;

          NiTransform magPointTransf;
          SnapPtr closestItemPoint;

          if (collector.getClosestSnapPointTransf(magPointTransf, closestItemPoint, Workshop_CurrentSnapCandidate)) {
            const SnapPointEntry* pSnapEntry = collector.GetSnapEntry(Workshop_CurrentSnapCandidate);
            ObjectRefHandle snappedHandleCopy = pSnapEntry ? pSnapEntry->hRef : ObjectRefHandle::hNull;
            NiPointer<TESObjectREFR> spsnappedRef;
            RefHandleInterface::GetSmartPointer(static_cast<const ObjectRefHandle&>(snappedHandleCopy), spsnappedRef);
            // Q14: the smart pointer is tested through a plain pointer
            TESObjectREFR* pSnappedRef = spsnappedRef;
            if (pSnappedRef) {
              NiTransform itemTransfWS;
              const NiPoint3& vPos = closestItemPoint.pPtr->vPosition;
              itemTransfWS.m_Translate = itemTransform * vPos;

              NiMatrix3 itemPointRotLS;
              closestItemPoint.pPtr->qRot.ToRotation(itemPointRotLS);
              itemTransfWS.m_Rotate = itemTransform.m_Rotate * itemPointRotLS;

              NiMatrix3 itemRotInv;
              itemTransfWS.m_Rotate.Inverse(itemRotInv);
              NiMatrix3 diffRot;
              diffRot = itemRotInv * magPointTransf.m_Rotate;

              NiPoint3 eulerDiff;
              diffRot.ToEulerAnglesZXY(eulerDiff.z, eulerDiff.x, eulerDiff.y);

              NiTransform itemTransfNew;
              itemTransfNew.m_Translate = itemTransform.m_Translate;
              itemTransfNew.m_fScale = itemTransform.m_fScale;
              float newZRot = eulerDiff.z - DEG_180_Workshop + fworkshopZRot;
              itemTransfNew.m_Rotate.FromEulerAnglesZXY(newZRot, 0.0f, 0.0f);

              const NiPoint3 newLoc = magPointTransf.m_Translate - itemTransfNew * vPos + groundReferenceLoc;
              itemTransfNew.m_Translate = newLoc;

              SnapPtr spsnappedPoint;
              const SnapPointEntry* pEntry = collector.GetSnapEntry(Workshop_CurrentSnapCandidate);
              if (pEntry)
                spsnappedPoint = pEntry->spPoint;

              {
              GroundInfo tempGroundInfo;
              GetGroundInfo(tempGroundInfo, Workshop_CurrentPlacementItemData, spworkshopItem, itemTransfNew, spsnappedRef, false);

              if (tempGroundInfo.pSettledRef && itemTransfNew.m_Translate.z != tempGroundInfo.pSettledRef->GetLocation().z)
                AddUniqueToArena(ignoreIntersectRefsA, tempGroundInfo.pSettledRef);

              for (TESObjectREFR* pitem : tempGroundInfo.SupportingRefsA) {
                if (pitem && itemTransfNew.m_Translate.z != pitem->GetLocation().z)
                  AddUniqueToArena(ignoreIntersectRefsA, pitem);
              }

              BSSimpleList<ObjectRefHandle>* pChildren = spworkshopItem->GetExtraList()->GetAttachRefChildren();
              while (pChildren) {
                NiPointer<TESObjectREFR> spchild;
                RefHandleInterface::GetSmartPointer(ListGetItem(pChildren), spchild);
                if (spchild)
                  AddUniqueToArena(ignoreIntersectRefsA, static_cast<TESObjectREFR*>(spchild));
                pChildren = ListGetNext(pChildren);
              }

              if (!Workshop_CurrentPlacementItemData.MustSnap && !Workshop_CurrentPlacementItemData.ForwardCast) {
                hknpCountIntersectingRefsCollector otherRefscollector(spworkshopItem, spsnappedRef, spsnappedPoint, *pw, ignoreIntersectRefsA);
                NiTransform queryTransform = itemTransfNew;
                ConvertNiToHkTransform(queryTransform, queryTransformHK);

                NiPoint3 boundMin = spworkshopItem->GetBoundMin();
                boundMin.z += Workshop_CurrentPlacementItemData.SinkDepth;
                NiPoint3 boundMax = spworkshopItem->GetBoundMax();

                if (Workshop_CurrentPlacementItemData.XYBoundOverride != 0.0f) {
                  float halfXY = Workshop_CurrentPlacementItemData.XYBoundOverride * 0.5f;
                  boundMax.x = halfXY;
                  boundMin.x = -halfXY;
                  boundMax.y = halfXY;
                  boundMin.y = -halfXY;
                } else {
                  if (Workshop_CurrentPlacementItemData.XBoundMaxOverride != 0.0f) boundMax.x = Workshop_CurrentPlacementItemData.XBoundMaxOverride;
                  if (Workshop_CurrentPlacementItemData.XBoundMinOverride != 0.0f) boundMin.x = Workshop_CurrentPlacementItemData.XBoundMinOverride;
                  if (Workshop_CurrentPlacementItemData.YBoundMaxOverride != 0.0f) boundMax.y = Workshop_CurrentPlacementItemData.YBoundMaxOverride;
                  if (Workshop_CurrentPlacementItemData.YBoundMinOverride != 0.0f) boundMin.y = Workshop_CurrentPlacementItemData.YBoundMinOverride;
                  if (Workshop_CurrentPlacementItemData.ZBoundMaxOverride != 0.0f) boundMax.z = Workshop_CurrentPlacementItemData.ZBoundMaxOverride;
                  if (Workshop_CurrentPlacementItemData.ZBoundMinOverride != 0.0f) boundMin.z = Workshop_CurrentPlacementItemData.ZBoundMinOverride;
                }

                float margin = fWorkshopSnapIntersectAdjust_uValue_str;
                float dblMargin = margin * 2.0f;
                float dx = boundMax.x - boundMin.x;
                float sx = (dx > dblMargin) ? margin : dx * 0.2f;
                boundMax.x -= sx; boundMin.x += sx;
                float dy = boundMax.y - boundMin.y;
                float sy = (dy > dblMargin) ? margin : dy * 0.2f;
                boundMax.y -= sy; boundMin.y += sy;
                float dz = boundMax.z - boundMin.z;
                float sz = (dz > dblMargin) ? margin : dz * 0.2f;
                boundMax.z -= sz; boundMin.z += sz;

                hkAabb aabb;
                aabb.m_min.m_quad.m128_f32[3] = 0.0f;
                aabb.m_max.m_quad.m128_f32[3] = 0.0f;
                float fScale = fBS2HkScaleSC_Workshop;
                aabb.m_min.m_quad.m128_f32[0] = fScale * boundMin.x;
                aabb.m_min.m_quad.m128_f32[1] = fScale * boundMin.y;
                aabb.m_min.m_quad.m128_f32[2] = fScale * boundMin.z;
                aabb.m_max.m_quad.m128_f32[0] = fScale * boundMax.x;
                aabb.m_max.m_quad.m128_f32[1] = fScale * boundMax.y;
                aabb.m_max.m_quad.m128_f32[2] = fScale * boundMax.z;

                CreateBoxShapeInPlace(aabb, shapeBuffer);
                if (tempGroundInfo.GetIsGround())
                  otherRefscollector.IgnoreBody = tempGroundInfo.SettledBody;

                {
                  hknpClosestPointsQuery query(reinterpret_cast<const hknpShape*>(shapeBuffer), 0.0f);
                  hknpBSCustomCollisionFilter customFilter(0x24000116ULL);
                  query.setCollisionFilterInfo(hknpBSCustomCollisionFilter_QueryFilterValueSC);
                  query.setFilter(&customFilter);
                  {
                    bhkAutoWorldMark mark(pw, bhkAutoWorldMark::Read);
                    pbsWorld->getClosestPoints(query, queryTransformHK, &otherRefscollector);
                  }
                }
                Workshop_bCurrentItemIntersecting = (otherRefscollector.iCount != 0);
              } else {
                Workshop_bCurrentItemIntersecting = false;
              }

              if (!Workshop_bCurrentItemIntersecting) {
                Workshop_hSnappedReference = spsnappedRef->GetHandle();

                float boundH = (spworkshopItem->GetBoundMax() - spworkshopItem->GetBoundMin()).z;

                if (!Workshop_CurrentPlacementItemData.MustSnap && !Workshop_bCurrentItemIntersecting && tempGroundInfo.GetIsGround()) {
                  float groundZ = tempGroundInfo.GroundHeight < tempGroundInfo.GroundHeightAtCenter ? tempGroundInfo.GroundHeight : tempGroundInfo.GroundHeightAtCenter;
                  if (static_cast<int>(groundZ) >= static_cast<int>(itemTransfNew.m_Translate.z - Workshop_CurrentPlacementItemData.ZOffset + boundH))
                    Workshop_bCurrentItemIntersecting = true;
                }
                if (Workshop_bCurrentItemIntersecting)
                  bClamped = false;

                groundReferenceLoc = newLoc;
                fworkshopZRot = newZRot;
                bSnapped = !Workshop_bCurrentItemIntersecting;
                if (bSnapped && Workshop_CurrentPlacementItemData.StacksWhenSnapped) {
                  Workshop_hCurrentSettledRef = spsnappedRef->GetHandle();
                }
                bSnappedAny = true;
              }
              }

            }
          }

        }
      } else {
        Workshop_CurrentSnapCandidate = 0;
        Workshop_SnapCandidateCount = 0;
        if (bWorkshopEnableGridBasedSnapping.uValue.b) {
          TESObjectREFR* pMagRef = FindMagRefr(*spworkshopItem, workshopItemLoc, workshopItemRot, arContext);
          if (pMagRef) {
            NiTransform magTransf;
            pMagRef->GetTransform(magTransf);
            workshopItemLoc = origLoc;
            workshopItemRot.z = arContext.fZAngle + Workshop_fItemZRotation;
            SnapToTransform(magTransf, workshopItemLoc, workshopItemRot, true);
            NiMatrix3 rotMat;
            rotMat.FromEulerAnglesZXY(workshopItemRot.z, 0.0f, 0.0f);
            NiPoint3 offsetRot = rotMat * Workshop_ItemBoundOffset;
            workshopItemLoc.x -= offsetRot.x;
            workshopItemLoc.y -= offsetRot.y;
            CenterPlacementItem(arContext, workshopItemLoc, workshopItemRot.z, 0.0f);
            fworkshopZRot = workshopItemRot.z;
            bSnapped = true;
          }
        }
      }
      if (bClamped || bSnapped) {
        if (!bClamped)
          bClamped = (Workshop_CurrentPlacementItemData.SinkDepth == 0.0f || groundInfo.GetSinkValid());
      }
    }

    if (bSnapped) {
      if (!Workshop_bSnappedLastFrame) {
        Workshop_bSnappedLastFrame = true;
        UIUtils::PlayMenuSound("UIWorkshopModeItemSnapSuccess");
      }
    } else {
      Workshop_bSnappedLastFrame = false;
    }

    if (!bIsSpline) {
      if (Workshop_CurrentPlacementItemData.HasBodies() && !bSnapped && !bSnappedAny) {
        groundInfo.CorrectZLocation(Workshop_CurrentPlacementItemData, groundReferenceLoc.z);
        if (Workshop_CurrentPlacementItemData.SinkDepth == 0.0f || !groundInfo.GetSinkValid()) {
          NiPoint3 workshopItemEuler(spworkshopItem->GetAngle().x, spworkshopItem->GetAngle().y, fworkshopZRot);
          if (!Workshop_CurrentPlacementItemData.IsClampUp() && !Workshop_CurrentPlacementItemData.ForwardCast) {
            if (!Workshop_bAdjustMode) {
              bClamped = groundInfo.ClampToGround(Workshop_CurrentPlacementItemData, groundReferenceLoc, false);
            } else {
              bClamped = fabsf(groundReferenceLoc.z - Workshop_CurrentPlacementItemData.ZOffset - groundInfo.GroundHeight) < 0.1f;
            }
          } else {
            hkVector4f castVector;
            if (Workshop_CurrentPlacementItemData.ForwardCast) {
              NI2HK(arContext.LookDir, castVector);
              castVector.normalize<3>();
              castVector.m_quad = DirectX::XMVectorMultiply(castVector.m_quad, DirectX::XMVectorReplicate(Workshop_fDropModeCastDist.Float()));
            } else {
              hkVector4f up;
              up.m_quad = _mm_load_ps(reinterpret_cast<const float*>(&xmm_000000003f8000000000000000000000));
              castVector.m_quad = DirectX::XMVectorMultiply(up.m_quad, DirectX::XMVectorReplicate(Workshop_fDropModeCastDist.Float()));
            }
            bClamped = CastSelection(arContext, Workshop_CurrentPlacementItemData, groundInfo, castVector, workshopItemLoc, workshopItemEuler, ignoreIntersectRefsA, ignoreBodiesA);
            if (bClamped) {
              TESObjectREFR** ppForwardSettled = &pforwardSettledRef;
              BSTObjectArena_ForEach_lambda_93215e38(&ignoreIntersectRefsA, &ppForwardSettled);
            }
          }
          if (Workshop_CurrentPlacementItemData.ForwardCast) {
            fworkshopZRot = workshopItemEuler.z + Workshop_CurrentPlacementItemData.ForwardCastZRot;
            spworkshopItem->SetAngleOnReferenceX(workshopItemEuler.x);
            spworkshopItem->SetAngleOnReferenceY(workshopItemEuler.y);
          }
        }
      }

      if (Workshop_CurrentPlacementItemData.SinkDepth != 0.0f && !groundInfo.GetSinkValid() && !bSnapped)
        groundInfo.CorrectZLocation(Workshop_CurrentPlacementItemData, groundReferenceLoc.z);

      if (Workshop_MultiSelect && !Workshop_CurrentPlacementItemData.ForwardCast) {
        MoveToGround(workshopItemLoc, groundReferenceLoc, origGroundZ);
      } else if (!(((Workshop_CurrentPlacementItemData.ForwardCast && !bSnapped) || Workshop_CurrentPlacementItemData.IsClampUp()) && bClamped)) {
        workshopItemLoc = groundReferenceLoc;
      }

      spworkshopItem->SetLocationOnReference(workshopItemLoc);
      spworkshopItem->SetAngleOnReferenceZ(fworkshopZRot);

      AddUnique(Workshop_UpdatePositionItemsA, spworkshopItem->GetHandle());

      if (Workshop_hPlacementItem != ObjectRefHandle::hNull && Workshop_bActiveEdit) {
        if (Workshop_MultiSelect) {
          Workshop_bAllAttachedSplinesValid = true;
        } else {
          Workshop_bAllAttachedSplinesValid = UpdateAttachedSplines(arContext, spworkshopItem);
          if (spworkshop) {
            BSExtraData* pExtra = spworkshop->GetExtraData(0xbf);
            if (pExtra)
              PowerUtils::UpdateMovingWirelessItem(*spworkshopItem, *static_cast<Workshop::ExtraData*>(pExtra));
          }
        }
        if (spworkshopRef && spworkshop)
          UpdateMovingStackedItems(*spworkshop, workshopItemLoc, fworkshopZRot);
      }
    } else {
      if (Workshop_hCurrentPowerConnection != ObjectRefHandle::hNull && Workshop_hCurrentPowerConnection != Workshop_hFirstPowerConnection &&
        !SplineUtils::HasSplineBetweenReferences(Workshop_hCurrentPowerConnection, Workshop_hFirstPowerConnection, Workshop_CurrentPowerConnectionType)) {
        NiPointer<TESObjectREFR> spselectedPower;
        RefHandleInterface::GetSmartPointer(Workshop_hCurrentPowerConnection, spselectedPower);
        if (spselectedPower)
          SplineUtils::GetSplineSnapPointLocation(*spselectedPower, Workshop_CurrentPowerConnectionType, workshopItemLoc);
        PowerUtils::EnableSparks(false, arContext);
      } else if (Workshop_hLastPlacedSplineMarker != ObjectRefHandle::hNull) {
        NiPointer<TESObjectREFR> spfirstConnection;
        RefHandleInterface::GetSmartPointer(Workshop_hFirstPowerConnection, spfirstConnection);
        if (spfirstConnection && IsPowered(*spfirstConnection)) {
          PowerUtils::EnableSparks(true, arContext);
          NiPointer<TESObjectREFR> spendPoint;
          RefHandleInterface::GetSmartPointer(Workshop_hLastPlacedSplineMarker, spendPoint);
          if (spendPoint) {
            NiPoint3 wireDirWS;
            wireDirWS = workshopItemLoc - spendPoint->GetLocation();
            wireDirWS.Unitize();
            if (wireDirWS.x != 0.0f || wireDirWS.y != 0.0f)
              PowerUtils::SyncSparks(workshopItemLoc, wireDirWS.GetZAngleFromVector());
          }
        }
      }

      NiPointer<TESObjectREFR> spendPoint;
      RefHandleInterface::GetSmartPointer(Workshop_hLastPlacedSplineMarker, spendPoint);
      if (spendPoint) {
        NiPoint3 endPos;
        SplineUtils::GetSplineSnapPointLocation(*spendPoint, Workshop_LastPlacedSplineConnectionType, endPos);
        // Q14: the midpoint is summed component by component
        NiPoint3 splineLoc = NiPoint3(endPos.x + workshopItemLoc.x, endPos.y + workshopItemLoc.y, endPos.z + workshopItemLoc.z) * 0.5f;
        spworkshopItem->SetLocationOnReference(splineLoc);

        NiPoint3 diff = workshopItemLoc - endPos;
        NiPoint3 halfExtents3 = diff * 0.5f;
        float fslack = SplineUtils::GetSplineSlack(diff.Dot(diff));
        spworkshopItem->GetExtraList()->SetBendableSplineInfo(nullptr, &fslack, &halfExtents3, nullptr);
        TaskQueueInterface_pInstance->QueueRebuildBendableSpline(*spworkshopItem, true, nullptr);
        MarkRefChanged(spworkshopItem, 0x80000000u);
        AddUnique(Workshop_UpdatePositionItemsA, spworkshopItem->GetHandle());
      }
    }

    bool bValid = false;
    bool bUpdateHighlight = false;
    if (Workshop_CurrentPlacementItemData.HasBodies() && !bIsSpline) {
      bhkWorld* pw = arContext.pParentCell ? arContext.pParentCell->GetHavokWorld() : nullptr;
      if (pw && pw->pWorld) {
        bUpdateHighlight = true;
        hknpBSWorld* pbsWorld = pw->pWorld;
        bool bIntersects;
        if (!bSnapped && !Workshop_CurrentPlacementItemData.ForwardCast && groundInfo.GetIntersects()) {
          bIntersects = true;
        } else {
          bIntersects = false;
          if (!bSnapped) {
          if (groundInfo.pSettledRef) {
            NiAVObjectView* pSettled3D = reinterpret_cast<NiAVObjectView*>(groundInfo.pSettledRef->Get3D());
            if (workshopItemLoc.z >= (pSettled3D->world * groundInfo.pSettledRef->GetBoundMax()).z)
              AddUniqueToArena(ignoreIntersectRefsA, groundInfo.pSettledRef);
          }

          for (TESObjectREFR* psupportingRef : groundInfo.SupportingRefsA) {
            if (psupportingRef)
              AddUniqueToArena(ignoreIntersectRefsA, psupportingRef);
          }

          BSSimpleList<ObjectRefHandle>* pChildren = spworkshopItem->GetExtraList()->GetAttachRefChildren();
          while (pChildren) {
            NiPointer<TESObjectREFR> spchild;
            RefHandleInterface::GetSmartPointer(ListGetItem(pChildren), spchild);
            if (spchild)
              AddUniqueToArena(ignoreIntersectRefsA, static_cast<TESObjectREFR*>(spchild));
            pChildren = ListGetNext(pChildren);
          }

          if (Workshop_CurrentPlacementItemData.IsClampUp() && groundInfo.CeilingBody.isValid())
            AddUniqueToArena(ignoreBodiesA, groundInfo.CeilingBody);
          if (!Workshop_CurrentPlacementItemData.ForwardCast && groundInfo.SettledBody.isValid())
            AddUniqueToArena(ignoreBodiesA, groundInfo.SettledBody);

          hknpWorkshopIntersectCollector intersectCollector(*pbsWorld, ignoreIntersectRefsA, Workshop_CurrentPlacementItemData.SinkDepth > 0.0f, &ignoreBodiesA);

          for (bhkNPCollisionObject* pCol : Workshop_CurrentPlacementItemData.BodyA) {
            if (static_cast<int>(enavCutLayer) == 0)
              GetNavcutCollisionLayer(enavCutLayer);
            if (!pCol || !pCol->GetBody())
              continue;
            unsigned int layer = pCol->GetBody()->getCollisionLayer();
            if (layer == 0x1f || layer == static_cast<unsigned int>(enavCutLayer))
              continue;

            intersectCollector.reset();
            hknpClosestPointsQuery query(pCol->GetShape(), -0.1f);
            hkTransformf bodyTransf;
            if (pCol->GetTransform(bodyTransf)) {
              hknpBSCustomCollisionFilter customFilter(0x24000716ULL);
              query.setCollisionFilterInfo(hknpBSCustomCollisionFilter_QueryFilterValueSC);
              query.setFilter(&customFilter);
              {
                bhkAutoWorldMark mark(pw, bhkAutoWorldMark::Read);
                pbsWorld->getClosestPoints(query, bodyTransf, &intersectCollector);
              }
            }
            bIntersects = intersectCollector.hasHit();
            if (bIntersects)
              break;
          }
          }
        }

        if (!bSnapped) {
          if (!Workshop_bCurrentItemIntersecting)
            Workshop_bCurrentItemIntersecting = (bIntersects && bClamped);
        }
        if (Workshop_bCurrentItemIntersecting)
          Workshop_InternalPlacementStatus = 3;
        if (!Workshop_bAllAttachedSplinesValid)
          Workshop_InternalPlacementStatus = 9;

        bValid = !bIntersects && Workshop_bAllAttachedSplinesValid && (bSnapped || bClamped || (Workshop_CurrentPlacementItemData.SinkDepth > 0.0f && groundInfo.SinkValid));
        if (!bValid && !bClamped && !bSnapped && !bIntersects) {
          Workshop_bCurrentItemFloating = true;
          if (!Workshop_bCurrentItemIntersecting)
            Workshop_InternalPlacementStatus = 2;
        } else {
          Workshop_bCurrentItemFloating = false;
        }

        if (bValid && Workshop_MovingStackedItemsA_iSize != 0 && !Workshop_StackLocationsValid) {
          Workshop_InternalPlacementStatus = 7;
          bValid = false;
        }

        if (Workshop_BuildTimer > 0.0f) {
          Workshop_InternalPlacementStatus = 0xd;
          bValid = false;
        } else if (bValid) {
          bValid = IsLocationValid(spworkshopItem);
          if (bValid) {
            // Each check runs only while the placement is still valid.
            if (!bSnapped && groundInfo.Unsupported && (Workshop_CurrentPlacementItemData.SinkDepth == 0.0f || !groundInfo.SinkValid)) {
              bValid = false;
              Workshop_InternalPlacementStatus = 0xa;
            } else {
              // Q14: the snap requirement is read first and dropped for a snapped item
              bool bNeedsSnap = Workshop_CurrentPlacementItemData.MustSnap;
              if (bSnapped)
                bNeedsSnap = false;
              if (bValid && bNeedsSnap) {
                bValid = false;
                Workshop_InternalPlacementStatus = 0xb;
              }
            }
            if (bValid && !bSnapped && !CheckBuildRadius(*spworkshopItem, workshopItemLoc)) {
              bValid = false;
              Workshop_InternalPlacementStatus = 0xc;
            }
            if (bValid) {
              Workshop_InternalPlacementStatus = 1;
              if (!bSnapped || !Workshop_CurrentPlacementItemData.StacksWhenSnapped) {
                if (!Workshop_CurrentPlacementItemData.ForwardCast && !Workshop_CurrentPlacementItemData.IsClampUp()) {
                  Workshop_hCurrentSettledRef = (!bSnapped && groundInfo.pSettledRef) ? groundInfo.pSettledRef->GetHandle() : ObjectRefHandle::hNull;
                } else {
                  Workshop_hCurrentSettledRef = (pforwardSettledRef && bClamped) ? pforwardSettledRef->GetHandle() : ObjectRefHandle::hNull;
                }
              }
            }
          }
        } else if (Workshop_InternalPlacementStatus == 1) {
          Workshop_InternalPlacementStatus = 3;
        }
      }
    } else if (bIsSpline) {
      NiPointer<TESObjectREFR> splast;
      RefHandleInterface::GetSmartPointer(Workshop_hLastPlacedSplineMarker, splast);
      NiPointer<TESObjectREFR> spfirst;
      RefHandleInterface::GetSmartPointer(Workshop_hFirstPowerConnection, spfirst);
      Workshop_bSplineIntersecting = CheckSplineIntersections(arContext, *spworkshopRef, splast, spfirst);
      if (!IsSplineValid(spworkshopItem) && Workshop_InternalPlacementStatus != 2) {
        VatsEffectControl::Disable(true);
        SetVATShaderColor(3);
        SetHightlightedItem(spworkshopItem->Get3D());
        bwasInvalid = true;
      } else if (bwasInvalid) {
        bwasInvalid = false;
        VatsEffectControl::Disable(true);
        SetVATShaderColor(2);
        HighlightPowerConnections(spworkshopItem->pParentCell);
      }
    }
    if (bUpdateHighlight) {
      SetVATShaderColor(bValid ? 1 : 3);
      if (VatsEffectControl_Targets_iSize <= 0)
        SetHightlightedItem(spworkshopItem->Get3D());
    }
  }

  RunBedChecks(spworkshop);
  Workshop_bRotateOutsideUpdate = false;
  unsigned char ucCurStatus = Workshop_InternalPlacementStatus;
  if (ucCurStatus != Workshop_ExternalPlacementStatus) {
    Workshop_ExternalPlacementStatus = ucCurStatus;
    PlacementStatusEvent ev;
    ev.ucStatus = ucCurStatus;
    QSource<PlacementStatusEvent>().Notify(ev);
  }

  if (spworkshopItem && Workshop_CurrentPlacementItemData.IsSetFlag() && Workshop_CurrentPlacementItemData.Recenter)
    TaskQueueInterface_pInstance->QueueUpdate3D(spworkshopItem, 0);
}
