#define NIPOINT3A_SPECIAL_MEMBERS
#include "NiTransform.h"
#include "Actor.h"
#include "BSTArray.h"
#include "BSFixedString.h"
#include "BSIntrusiveRefCounted.h"

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> RefHandle;

template <class T> class NiPointer {
public:
  NiPointer() : m_pObject(0) {}
  ~NiPointer() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  NiPointer &operator=(T *apObject) {
    T *pOld = m_pObject;
    if (pOld != apObject) {
      if (apObject)
        apObject->IncRefCount();
      m_pObject = apObject;
      if (pOld)
        pOld->DecRefCount();
    }
    return *this;
  }
  operator T *() const { return m_pObject; }
  T *m_pObject;
};

struct HandleEntry {
  unsigned int iHandleEntryBits;
  BSHandleRefObject *pObject;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// @f4-second-body 0x14000ab60
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(RefHandle &aHandle, NiPointer<TESObjectREFR> &spSmartPointerOut) {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    HandleEntry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<TESObjectREFR *>(rEntry.pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
      aHandle.iBits = 0;
      spSmartPointerOut = 0;
    }
  } else if (spSmartPointerOut.m_pObject) {
    NiPointer<TESObjectREFR> old;
    old.m_pObject = spSmartPointerOut.m_pObject;
    spSmartPointerOut.m_pObject = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}

extern __declspec(align(16)) const float DirectX_g_XMIdentityR3[4];
extern const __m128 DirectX_g_XMOne;

static inline __m128 Rotate(const NiMatrix3 &rotation, __m128 v) {
  __m128 y = _mm_mul_ps(_mm_load_ps(rotation.m_pEntry[1].m_pt), _mm_shuffle_ps(v, v, 0x55));
  __m128 x = _mm_mul_ps(_mm_load_ps(rotation.m_pEntry[0].m_pt), _mm_shuffle_ps(v, v, 0));
  __m128 z = _mm_mul_ps(_mm_load_ps(rotation.m_pEntry[2].m_pt), _mm_shuffle_ps(v, v, 0xaa));
  return _mm_add_ps(_mm_add_ps(x, y), z);
}

// The last lane of the translation vector holds the uniform scale.
struct TransposePairs {
  __m128 abLow;
  __m128 abHigh;
  __m128 cdLow;
  __m128 cdHigh;
  __m128 translation;
  static TransposePairs Load(const NiTransform &world) {
    TransposePairs pairs;
    const __m128 fourth = _mm_load_ps(DirectX_g_XMIdentityR3);
    __m128 a = _mm_load_ps(world.m_Rotate.m_pEntry[0].m_pt);
    __m128 b = _mm_load_ps(world.m_Rotate.m_pEntry[1].m_pt);
    __m128 c = _mm_load_ps(world.m_Rotate.m_pEntry[2].m_pt);
    pairs.abLow = _mm_shuffle_ps(a, b, 0x44);
    pairs.abHigh = _mm_shuffle_ps(a, b, 0xee);
    pairs.cdLow = _mm_shuffle_ps(c, fourth, 0x44);
    pairs.translation = _mm_load_ps(&world.m_Translate.x);
    pairs.cdHigh = _mm_shuffle_ps(c, fourth, 0xee);
    return pairs;
  }
};

static inline void InvertTransform(NiTransform &dest, const TransposePairs &pairs) {
  NiMatrix3 &rotation = dest.m_Rotate;
  __m128 negative = _mm_sub_ps(_mm_setzero_ps(), pairs.translation);
  _mm_store_ps(rotation.m_pEntry[0].m_pt, _mm_shuffle_ps(pairs.abLow, pairs.cdLow, 0x88));
  _mm_store_ps(rotation.m_pEntry[1].m_pt, _mm_shuffle_ps(pairs.abLow, pairs.cdLow, 0xdd));
  _mm_store_ps(rotation.m_pEntry[2].m_pt, _mm_shuffle_ps(pairs.abHigh, pairs.cdHigh, 0x88));
  __m128 reciprocal =
      _mm_div_ps(DirectX_g_XMOne, _mm_shuffle_ps(pairs.translation, pairs.translation, 0xff));
  __m128 offset = Rotate(rotation, negative);
  offset = _mm_mul_ps(offset, reciprocal);
  // Exchange x and w to insert the inverse scale in the low lane.
  offset = _mm_shuffle_ps(offset, offset, 0x27);
  offset = _mm_move_ss(offset, reciprocal);
  _mm_store_ps(&dest.m_Translate.x, _mm_shuffle_ps(offset, offset, 0x27));
}

struct CharacterData {
  NiTransform InitialMarkMS, CurrentOffsetMS, CurrentTransWS, UpdateDelta;
  BSFixedString sEventName;
  BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> hRefr;
  BSTArray<BSTEventSource<BSTransformDeltaEvent> *, BSTArrayHeapAllocator> DeltaTransformSourceA;
  BSFixedString AnimationName;
  float LastFrameZTranslation, LastFrameZDelta;
  unsigned uiStoredCollisionGroup, CharacterStateType;
  bool bMarkComputed, bLead, bAddedToScene, bRemovedEarly, bFlaggedForEarlyRemoval,
      bForcedTo3rdPerson;
};
static_assert(sizeof(CharacterData) == 0x150, "character stride");
struct SceneArray
    : BSTArray<CharacterData,
               BSTAlignedHeapArrayAllocator<16>::BSTAlignedHeapArrayAllocator_Allocator> {
  CharacterData *begin() const { return !size ? 0 : static_cast<CharacterData *>(pBuffer); }
  CharacterData *end() const { return !size ? 0 : static_cast<CharacterData *>(pBuffer) + size; }
};
class BGSSynchronizedAnimationInstance : public BSTEventSink<BSTransformDeltaEvent>,
                                         public BSIntrusiveRefCounted {
public:
  SceneArray CurSceneCharactersA;
  BSTArray<RefHandle, BSTSmallArrayHeapAllocator<8>> AllSceneCharactersA;
  BSReadWriteLock CharacterALock;
  CharacterData *pLeadCharacter;
  NiTransform LeadOffsetMS;
  float fSceneLocalTimeOffset;
  float fTotalSyncTime;
  unsigned uiFramesSinceProcessed;
  unsigned uiNumCharactersInScene, uiCurrentNumCharactersInScene, uiCharacterUpdated;
  unsigned __int64 uiStartTime;
  unsigned uiProcessEventsLockCount;
  void UpdateCurrentWorldSpacePosition();
  void UpdateModelSpace();
  void CalcDesiredWorldSpacePosition();
  void MoveActors();
};
class hknpBSWorld;
extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;
class bhkWorld {
public:
  char worldState[0x60];
  hknpBSWorld *spWorldNP;
};

extern void hknpBSWorld_markForWrite(hknpBSWorld const *self);
extern void hknpBSWorld_unmarkForRead(hknpBSWorld const *self);
extern void hknpBSWorld_unmarkForWrite(hknpBSWorld const *self);

struct WorldLock {
  enum Mode { Read, Write, None };
  hknpBSWorld *world;
  Mode mode;
  WorldLock(bhkWorld *owner) : mode(Write) {
    if (!bhkAutoWorldMark_UseEmptyMarks) {
      world = owner ? owner->spWorldNP : 0;
      if (world)
        hknpBSWorld_markForWrite(world);
    } else {
      mode = None;
      world = 0;
    }
  }
  ~WorldLock() {
    if (world) {
      if (mode == Read)
        hknpBSWorld_unmarkForRead(world);
      else
        hknpBSWorld_unmarkForWrite(world);
    }
  }
};

struct __declspec(align(16)) MoveData {
  NiPoint3A Angle, Displacement;
  float fTime, fCurrMoveSpeed;
  bool bVisible, bDeferMove, ForceAllowZTranslation;
};
class TESObjectCELL {
public:
  // The cell call targets the non-const GetHavokWorld overload.
  bhkWorld *GetHavokWorld();
};
enum MOVE_RESULTS : int;
class bhkCharacterController {
public:
  MOVE_RESULTS Move(MoveData &);
};
// These calls pass the receiver first. The transform getter writes through its second argument.
extern bhkCharacterController *Actor_GetCharController(const Actor *);
extern void TESObjectREFR_GetTransform(const TESObjectREFR *, NiTransform &);
extern NiTransform &NiTransform_operator_assign(NiTransform *, const NiTransform &);
extern float appTimer_fDelta;

// src: PC_PDB_2019 0x14080dda0
void BGSSynchronizedAnimationInstance::MoveActors() {
  fTotalSyncTime += appTimer_fDelta;
  uiFramesSinceProcessed = 0;
  UpdateCurrentWorldSpacePosition();
  UpdateModelSpace();
  CalcDesiredWorldSpacePosition();
  for (auto &character : CurSceneCharactersA) {
    if (character.bAddedToScene) {
      NiPointer<TESObjectREFR> spref;
      BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(character.hRefr, spref);
      if (spref) {
        Actor *actor = spref.m_pObject->cFormType == 65 ? static_cast<Actor *>(spref.m_pObject) : 0;
        if (actor && actor->pParentCell) {
          bhkCharacterController *controller = Actor_GetCharController(actor);
          if (controller && appTimer_fDelta > 0) {
            WorldLock lock(actor->pParentCell->GetHavokWorld());
            NiTransform actorTransform, inverseTransform;
            actorTransform.m_fScale = 1.0f;
            inverseTransform.m_fScale = 1.0f;
            TESObjectREFR_GetTransform(spref, actorTransform);
            InvertTransform(inverseTransform, TransposePairs::Load(actorTransform));
            NiTransform_operator_assign(&character.UpdateDelta, inverseTransform * character.CurrentTransWS);
            NiPoint3 euler;
            character.CurrentTransWS.m_Rotate.ToEulerAnglesZXY(euler.z, euler.x, euler.y);
            MoveData moveData;
            moveData.Angle = euler;
            moveData.Displacement = character.UpdateDelta.m_Translate;
            moveData.fTime = appTimer_fDelta;
            moveData.fCurrMoveSpeed = 0;
            moveData.bVisible = true;
            moveData.bDeferMove = false;
            moveData.ForceAllowZTranslation = true;
            controller->Move(moveData);
          }
        }
      }
    }
  }
}
