#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS
#include "Actor.h"
#include "NiTransform.h"

extern __declspec(align(16)) const float DirectX_g_XMIdentityR3[4];
extern const __m128 DirectX_g_XMOne;

static inline __m128 Load(const NiPoint4 &p) { return _mm_load_ps(p.m_pt); }
static inline void Store(NiPoint4 &p, __m128 v) { _mm_store_ps(p.m_pt, v); }
static inline void Copy(NiPoint4 &dest, const NiPoint4 &src) {
  dest.v.x = src.v.x;
  dest.v.y = src.v.y;
  dest.v.z = src.v.z;
  dest.v.w = src.v.w;
}

static inline __m128 RotateVector(__m128 right, __m128 forward, __m128 up, __m128 v) {
  __m128 y = _mm_mul_ps(forward, _mm_shuffle_ps(v, v, 0x55));
  __m128 x = _mm_mul_ps(right, _mm_shuffle_ps(v, v, 0));
  __m128 z = _mm_mul_ps(up, _mm_shuffle_ps(v, v, 0xaa));
  return _mm_add_ps(_mm_add_ps(x, y), z);
}

struct Basis {
  __m128 row[3];
};
static inline __m128 ApplyRow(const Basis &m, __m128 v) {
  return RotateVector(m.row[0], m.row[1], m.row[2], v);
}

static inline NiPoint3A Add(const NiPoint3A &lhs, NiPoint3A rhs) {
  return NiPoint3A(_mm_add_ps(lhs, rhs));
}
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
  __m128 offset = RotateVector(Load(rotation.m_pEntry[0]), Load(rotation.m_pEntry[1]),
                               Load(rotation.m_pEntry[2]), negative);
  offset = _mm_mul_ps(offset, reciprocal);
  // Swap x and w so the reciprocal replaces the scale lane.
  offset = _mm_shuffle_ps(offset, offset, 0x27);
  offset = _mm_move_ss(offset, reciprocal);
  _mm_store_ps(&dest.m_Translate.x, _mm_shuffle_ps(offset, offset, 0x27));
}

class TESWorldSpace;

extern const unsigned BSUntypedPointerHandle_21_5_hNull;
extern NiPoint3 const NiPoint3_ZERO;
struct ObjectRefHandle {
  unsigned value;
  ObjectRefHandle &operator=(const unsigned &id) {
    value = id;
    return *this;
  }
};
struct PLAYER_TARGET_LOC {
  TESWorldSpace *pWorld;
  TESObjectCELL *pInterior;
  class DoorTeleportData *pTransitionTel;
  NiPoint3 Location, Angle;
  class TESObjectREFR *pWalkThroughDoor;
  // The callback slot is cleared separately from its adjacent data word.
  void (*pfnArrivalFunc)(void *);
  __int64 iArrivalFuncData;
  ObjectRefHandle hFurnitureRef, hFastTravelMarker;
  float fFastTravelDist;
  bool bResetWeather, bAllowAutoSave, bPreventLoadMenu, bSkyTransition, bIsValid;
  void Clear() {
    pWorld = 0;
    pInterior = 0;
    pTransitionTel = 0;
    Location = NiPoint3_ZERO;
    Angle = NiPoint3_ZERO;
    pWalkThroughDoor = 0;
    pfnArrivalFunc = 0;
    iArrivalFuncData = 0;
    hFurnitureRef = BSUntypedPointerHandle_21_5_hNull;
    hFastTravelMarker = BSUntypedPointerHandle_21_5_hNull;
    fFastTravelDist = 0.0f;
    bResetWeather = false;
    bAllowAutoSave = true;
    bSkyTransition = false;
    bIsValid = false;
    bPreventLoadMenu = false;
  }
};

class DoorTeleportData {
public:
  TESObjectCELL *pTransitionCell;
  ObjectRefHandle hLinkedDoor;
  NiPoint3 position, rotation;
  unsigned char cFlags;
};
class TESBoundObject : public TESForm {};
static inline bool HasFlag(const TESForm *form, unsigned bit) {
  return ((form->iFormFlags >> bit) & 1) != 0;
}
struct ReferenceMethods {
  void *baseMethods[140];
  void *(*Get3D)(TESObjectREFR *);
};
static inline void *Get3D(TESObjectREFR *ref) {
  // The reference dispatches through its primary virtual table at slot 140.
  return (*reinterpret_cast<ReferenceMethods **>(ref))->Get3D(ref);
}
extern DoorTeleportData *TESObjectREFR_GetTeleport(const TESObjectREFR *);
extern void TESObjectREFR_GetTransform(const TESObjectREFR *, NiTransform &);
extern float Actor_GetLooking(const Actor *);
class PlayerCharacter : public Actor {
public:
  void RequestPositionPlayer(const PLAYER_TARGET_LOC &);
};
extern PlayerCharacter *pPlayer_2;
extern __declspec(thread) unsigned etMemContextS;
struct MemoryContext {
  unsigned previous;
  MemoryContext() : previous(etMemContextS) { etMemContextS = 102; }
  ~MemoryContext() { etMemContextS = previous; }
};
class TESObjectDOOR {
public:
  virtual void HandleCloseFinish(TESObjectREFR *, TESObjectREFR *);
  static bool IsRefInTransitionCell(const TESObjectREFR &, const TESObjectREFR &);
  static void RequestTransitionCell(TESObjectCELL &);
};
extern TESObjectREFR *FindTransitionCellDeltaTransform(NiTransform &, const TESObjectREFR &);
extern void DetachTransitionCell(TESObjectREFR &);
extern void BSPrecomputedVisibility_DoorStateData_SetDoorIDOpen(unsigned, bool);
struct TransitionContext {
  TESObjectREFR **linkedDoor;
  NiTransform *inverse;
  TESObjectREFR **transitionDoor;
  TransitionContext(TESObjectREFR *&door, NiTransform &transform, TESObjectREFR *&target)
      : linkedDoor(&door), inverse(&transform), transitionDoor(&target) {}
};
extern void TESObjectCELL_ForEachReference_lambda_789b5c97(TESObjectCELL *, const TransitionContext &);

// src: PC_PDB_2019 0x14033d500
void TESObjectDOOR::HandleCloseFinish(TESObjectREFR *apItemActivated, TESObjectREFR *apActionRef) {
  MemoryContext context;
  if (apItemActivated) {
    DoorTeleportData *teleport = TESObjectREFR_GetTeleport(apItemActivated);
    if (teleport) {
      if (teleport->pTransitionCell && apActionRef && apActionRef == pPlayer_2 &&
          IsRefInTransitionCell(*pPlayer_2, *apItemActivated)) {
        NiTransform inv;
        TESObjectREFR *ptransdoor;
        {
          NiTransform deltatrans;
          deltatrans.m_fScale = 1.0f;
          ptransdoor = FindTransitionCellDeltaTransform(deltatrans, *apItemActivated);
          if (ptransdoor) {
            inv.m_fScale = 1.0f;
            InvertTransform(inv, TransposePairs::Load(deltatrans));
          }
        }
        if (ptransdoor) {
          {
            NiTransform playertrans;
            playertrans.m_fScale = 1.0f;
            TESObjectREFR_GetTransform(pPlayer_2, playertrans);
            PLAYER_TARGET_LOC loc;
            loc.Clear();
            loc.bIsValid = true;

            // The packed load below needs a 16-byte aligned point.
            __declspec(align(16)) NiPoint3A offset;
            offset.x = playertrans.m_Translate.x - apItemActivated->data.Location.x;
            offset.z = playertrans.m_Translate.z - apItemActivated->data.Location.z;
            offset.y = playertrans.m_Translate.y - apItemActivated->data.Location.y;
            const __m128 &forward = Load(inv.m_Rotate.m_pEntry[1]);
            const __m128 &displacement = _mm_load_ps(&offset.x);
            const __m128 &right = Load(inv.m_Rotate.m_pEntry[0]);
            const __m128 &up = Load(inv.m_Rotate.m_pEntry[2]);
            loc.Location =
                Add(ptransdoor->data.Location, RotateVector(right, forward, up, displacement));
            const NiMatrix3 axes = playertrans.m_Rotate;
            Basis basis;
            basis.row[0] = Load(axes.m_pEntry[0]);
            basis.row[1] = Load(axes.m_pEntry[1]);
            basis.row[2] = Load(axes.m_pEntry[2]);

            NiMatrix3 rotation;
            Store(rotation.m_pEntry[0], ApplyRow(basis, Load(inv.m_Rotate.m_pEntry[0])));
            Store(rotation.m_pEntry[1], ApplyRow(basis, Load(inv.m_Rotate.m_pEntry[1])));
            Store(rotation.m_pEntry[2], ApplyRow(basis, Load(inv.m_Rotate.m_pEntry[2])));
            Copy(playertrans.m_Rotate.m_pEntry[0], rotation.m_pEntry[0]);
            Copy(playertrans.m_Rotate.m_pEntry[1], rotation.m_pEntry[1]);
            Copy(playertrans.m_Rotate.m_pEntry[2], rotation.m_pEntry[2]);
            playertrans.m_Rotate.ToEulerAnglesXYZ(loc.Angle.x, loc.Angle.y, loc.Angle.z);
            loc.Angle.x = Actor_GetLooking(pPlayer_2);
            loc.pInterior = teleport->pTransitionCell;
            loc.pTransitionTel = teleport;
            loc.bAllowAutoSave = (teleport->cFlags & 2) == 0;
            loc.bPreventLoadMenu = true;
            pPlayer_2->RequestPositionPlayer(loc);
          }
          RequestTransitionCell(*teleport->pTransitionCell);
          {
            TESObjectREFR *linked = apItemActivated;
            TESObjectCELL_ForEachReference_lambda_789b5c97(linked->pParentCell, TransitionContext(apItemActivated, inv, ptransdoor));
          }
        }
        DetachTransitionCell(*apItemActivated);
      }
    } else if (Get3D(apItemActivated) && !HasFlag(apItemActivated->data.pObjectReference, 4)) {
      BSPrecomputedVisibility_DoorStateData_SetDoorIDOpen(apItemActivated->iFormID, false);
    }
  }
}
