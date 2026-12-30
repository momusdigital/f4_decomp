#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "Actor.h"
#include "NiTransform.h"

class TESWorldSpace;

extern const unsigned BSUntypedPointerHandle_21_5_hNull;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> ObjectRefHandle;

class TESObjectCELL : public TESForm {
public:
  char cellData[0x40 - sizeof(TESForm)];
  unsigned flags;
  bool Interior() const { return (flags & 1) != 0; }
};
struct PLAYER_TARGET_LOC {
  TESWorldSpace *pWorld;
  TESObjectCELL *pInterior;
  class DoorTeleportData *pTransitionTel;
  NiPoint3 Location, Angle;
  class TESObjectREFR *pWalkThroughDoor;
  void (*pfnArrivalFunc)(int64_t);
  int64_t iArrivalFuncData;
  ObjectRefHandle hFurnitureRef, hFastTravelMarker;
  float fFastTravelDist;
  bool bResetWeather, bAllowAutoSave, bPreventLoadMenu, bSkyTransition, bIsValid;
  void Clear() {
    pWorld = 0;
    pInterior = 0;
    pTransitionTel = 0;
    Location = NiPoint3::ZERO;
    Angle = NiPoint3::ZERO;
    pWalkThroughDoor = 0;
    pfnArrivalFunc = 0;
    iArrivalFuncData = 0;
    hFurnitureRef.iBits = BSUntypedPointerHandle_21_5_hNull;
    hFastTravelMarker.iBits = BSUntypedPointerHandle_21_5_hNull;
    fFastTravelDist = 0.0f;
    bResetWeather = false;
    bAllowAutoSave = true;
    bSkyTransition = false;
    bIsValid = false;
    bPreventLoadMenu = false;
  }
};
static __forceinline void SetRow(NiPoint4 &row, float x, float y, float z, float w) {
  row.v.x = x;
  row.v.y = y;
  row.v.z = z;
  row.v.w = w;
}
static __forceinline void CopyRow(NiPoint4 &dst, const NiPoint4 &src) {
  SetRow(dst, src.v.x, src.v.y, src.v.z, src.v.w);
}
static __forceinline void CopyRotation(NiMatrix3 &dst, const NiMatrix3 &src) {
  for (int i = 0; i < 3; ++i)
    CopyRow(dst.m_pEntry[i], src.m_pEntry[i]);
}

class NiCamera;
class NiUpdateData {
public:
  float fTime;
  NiCamera* pCamera;
  unsigned Flags, RenderObjects, FadeNodeDepth;
  NiUpdateData() : fTime(0), pCamera(0), Flags(0), RenderObjects(0), FadeNodeDepth(0) {}
};
class NiAVObject {
public:
  char objectData[0x30];
  NiTransform local;
};
extern void NiAVObject_Update(NiAVObject *, NiUpdateData &);
class bhkNPCollisionObject {
public:
  static void ResetSim(NiAVObject *, bool);
};
class ExtraDataList {
public:
  ObjectRefHandle GetContainerReferenceHandle() const;
  bool HasExtra(unsigned char acType) const;
};
// The handle factory writes through the first argument and takes the reference second.
extern ObjectRefHandle *BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(ObjectRefHandle *handle, TESObjectREFR *ref);
// The death check, scene lookup and physics initialization use the primary reference table.
struct Methods {
  void *beforeInit[0x85];
  void (*InitHavok)(TESObjectREFR *);
  void *before3D[6];
  NiAVObject *(*Get3D)(TESObjectREFR *);
  void *beforeDead[0xc0 - 0x8d];
  bool (*IsDead)(TESObjectREFR *, bool);
};
static inline Methods *Dispatch(TESObjectREFR *ref) { return *reinterpret_cast<Methods **>(ref); }
class PlayerCharacter : public Actor {
public:
  void RequestPositionPlayer(const PLAYER_TARGET_LOC &);
  void CheckForQuestTargetUpdate(TESObjectREFR *);
};
extern PlayerCharacter *pPlayer_2;
extern class TES *tes_2;
template <class T> class NiPointer {
public:
  T *m_pObject;
  NiPointer &operator=(T *obj) {
    T *old = m_pObject;
    if (old != obj) {
      if (obj)
        obj->IncRefCount();
      m_pObject = obj;
      if (old)
        old->DecRefCount();
    }
    return *this;
  }
  NiPointer() : m_pObject(0) {}
  explicit NiPointer(const ObjectRefHandle &handle);
  void reset() {
    if (m_pObject) {
      NiPointer<T> previous;
      previous.m_pObject = m_pObject;
      m_pObject = 0;
    }
  }
  ~NiPointer() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
};
struct HandleEntry {
  uint32_t iHandleEntryBits;
  NiPointer<BSHandleRefObject> spPointer;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// @f4-second-body 0x14000ac90
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const ObjectRefHandle &aHandle, NiPointer<TESObjectREFR> &spSmartPointerOut) {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    HandleEntry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<TESObjectREFR *>(rEntry.spPointer.m_pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut.reset();
  }
  return spSmartPointerOut.m_pObject != 0;
}

template <>
__forceinline NiPointer<TESObjectREFR>::NiPointer(const ObjectRefHandle &handle) : m_pObject(0) {
  BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(handle, *this);
}
extern bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(ObjectRefHandle &, NiPointer<TESObjectREFR> &);

extern bool TESObjectREFR_RemoveInventoryRef(TESObjectREFR *, TESObjectREFR *, TESObjectREFR *, bool);
extern TESWorldSpace *TESObjectREFR_GetWorldSpace(const TESObjectREFR *);

extern void Actor_WarpTo(Actor *, const NiPoint3 &, float, float, TESObjectCELL *, TESWorldSpace *,
                          bool, bool, bool);
extern void TESObjectREFR_MoveHavokSaveData(TESObjectREFR *, const NiPoint3 &, const NiPoint3 &);
extern void TESObjectREFR_SetLocationOnReference(TESObjectREFR *, const NiPoint3 &);
extern void TESObjectREFR_SetAngleOnReference(TESObjectREFR *, const NiPoint3 &);
class TES {
public:
  bool IsCellLoaded(TESObjectCELL *, bool);
};
extern NiMatrix3 &TESObjectREFR_GetOrientation(const TESObjectREFR *, NiMatrix3 &);
extern void TESObjectREFR_MoveRefToNewSpace(TESObjectREFR *, TESObjectCELL *, TESWorldSpace *);

class Script : public TESForm {
public:
  static void MoveToFunctionBase(TESObjectREFR *, TESObjectREFR *, float, float, float);
};
// src: PC_PDB_2019 0x1404fdd60
void Script::MoveToFunctionBase(TESObjectREFR *apMoveRef, TESObjectREFR *apTargetRef, float afX,
                                float afY, float afZ) {
  if (apMoveRef == pPlayer_2 && Dispatch(pPlayer_2)->IsDead(pPlayer_2, false))
    return;
  if (!apMoveRef || !apTargetRef)
    return;
  ObjectRefHandle hcurrcont = apMoveRef->spExtraList.pPtr->GetContainerReferenceHandle();
  NiPointer<TESObjectREFR> spcurrcont;
  BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(hcurrcont, spcurrcont);
  if (spcurrcont.m_pObject)
    TESObjectREFR_RemoveInventoryRef(spcurrcont.m_pObject, apMoveRef, 0, true);
  NiPointer<TESObjectREFR> sptargetref(
      apTargetRef->spExtraList.pPtr->GetContainerReferenceHandle());
  if (!sptargetref.m_pObject)
    sptargetref = apTargetRef;
  TESObjectREFR *target = sptargetref.m_pObject;
  TESObjectCELL *cell = target->pParentCell;
  TESWorldSpace *world = TESObjectREFR_GetWorldSpace(target);
  NiPoint3 rotation = sptargetref.m_pObject->data.Angle;
  NiPoint3 position = sptargetref.m_pObject->data.Location;
  position.x += afX;
  position.y += afY;
  position.z += afZ;
  if (apMoveRef == pPlayer_2) {
    PLAYER_TARGET_LOC loc;
    loc.Clear();
    loc.Location = position;
    loc.Angle.z = rotation.z;
    loc.Angle.x = rotation.x;
    loc.bResetWeather = true;
    loc.bIsValid = true;
    if (world)
      loc.pWorld = world;
    else if (cell && cell->Interior())
      loc.pInterior = cell;
    ObjectRefHandle furniture;
    if (!(target->m_uiRefCount & 0x3ff)) {
      furniture.iBits = BSUntypedPointerHandle_21_5_hNull;
      loc.hFurnitureRef = furniture;
      pPlayer_2->RequestPositionPlayer(loc);
    } else {
      BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(&furniture, target);
      loc.hFurnitureRef = furniture;
      pPlayer_2->RequestPositionPlayer(loc);
    }
  } else if (Actor *actor = apMoveRef->cFormType == 65 ? static_cast<Actor *>(apMoveRef) : 0) {
    Actor_WarpTo(actor, position, rotation.z, 0, cell, world, true, false, false);
  } else {
    if (!Dispatch(apMoveRef)->Get3D(apMoveRef) && apMoveRef->spExtraList.pPtr->HasExtra(60))
      TESObjectREFR_MoveHavokSaveData(apMoveRef, position, rotation);
    TESObjectREFR_SetLocationOnReference(apMoveRef, position);
    TESObjectREFR_SetAngleOnReference(apMoveRef, rotation);
    if (cell && tes_2->IsCellLoaded(cell, false)) {
      if (NiAVObject *node = Dispatch(apMoveRef)->Get3D(apMoveRef)) {
        node->local.m_Translate = apMoveRef->data.Location;
        NiMatrix3 rot;
        CopyRotation(node->local.m_Rotate, TESObjectREFR_GetOrientation(apMoveRef, rot));
        bhkNPCollisionObject::ResetSim(node, true);
        NiUpdateData UpdateData;
        NiAVObject_Update(node, UpdateData);
      }
    }
    TESObjectREFR_MoveRefToNewSpace(apMoveRef, cell, world);
    if (apMoveRef->pParentCell && tes_2->IsCellLoaded(apMoveRef->pParentCell, false))
      Dispatch(apMoveRef)->InitHavok(apMoveRef);
  }
  pPlayer_2->CheckForQuestTargetUpdate(apMoveRef);
}
