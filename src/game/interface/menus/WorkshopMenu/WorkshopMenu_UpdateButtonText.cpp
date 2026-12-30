#include "f4_common.h"
#include "Actor.h"
#include "NiPointer.h"
#include "BSPointerHandle.h"

#include "Scaleform_GFx_Value.h"
#include "Workshop_WorkshopMenuNode.h"
#include "types/BGSKeyword.h"
#include "types/BGSPerk.h"

using Scaleform::GFx::Value;
class MenuValue;
// The argument array contains 23 contiguous values with inline construction and cleanup.
extern bool Scaleform_GFx_Value_ObjectInterface_Invoke(Value::ObjectInterface *self, void *data, Value *result, const char *name,
                          const MenuValue *args, size_t argCount, bool isDisplayObject);
extern void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(Value::ObjectInterface *self, Value *value, void *data);

class MenuValue : public Value {
public:
  MenuValue() {
    pObjectInterface = nullptr;
    Type = VT_Undefined;
  }
  MenuValue(bool value) {
    pObjectInterface = nullptr;
    Type = VT_Boolean;
    mValue.BValue = value;
  }
  MenuValue(unsigned value) {
    pObjectInterface = nullptr;
    Type = VT_UInt;
    mValue.UIValue = value;
  }
  ~MenuValue() {
    if (IsManagedValue())
      ReleaseManagedValue();
    Type = VT_Undefined;
  }
  bool IsManagedValue() const {
    return ((static_cast<uint32_t>(Type) >> 6) & 1) != 0;
  }
  bool IsDisplayObject() const {
    return (Type & VTC_TypeMask) == VT_DisplayObject;
  }
  void ReleaseManagedValue() {
    Scaleform_GFx_Value_ObjectInterface_ObjectRelease(pObjectInterface, this, mValue.pData);
    pObjectInterface = 0;
  }
  bool Invoke(const char *name, Value *result, const MenuValue *args, size_t argCount) {
    return Scaleform_GFx_Value_ObjectInterface_Invoke(pObjectInterface, mValue.pData, result, name, args, argCount, IsDisplayObject());
  }
};
static_assert(sizeof(MenuValue) == sizeof(Value), "Menu arguments retain the movie value stride");


// The primary table supplies IsDead and the keyword base supplies HasKeyword.
struct ReferenceMethods {
  void *inherited[192];
  bool (*IsDead)(TESObjectREFR *, bool);
};
struct KeywordMethods {
  void *destructor;
  bool (*HasKeyword)(IKeywordFormBase *, const BGSKeyword *, const void *);
};
static inline bool IsLivingActor(TESObjectREFR *picked) {
  TESObjectREFR *actor = picked->cFormType == 65 ? picked : 0;
  return actor && !(*reinterpret_cast<ReferenceMethods **>(picked))->IsDead(picked, false);
}
static inline bool HasKeyword(TESObjectREFR *picked, const BGSKeyword *keyword) {
  IKeywordFormBase *keywords = picked;
  return (*reinterpret_cast<KeywordMethods **>(keywords))->HasKeyword(keywords, keyword, 0);
}
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> RefHandle;
struct HandleEntry {
  unsigned iHandleEntryBits;
  NiPointer<BSHandleRefObject> spPointer;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// The static lookup takes the mutable handle and output by reference with no receiver.
// @f4-second-body 0x14000ab60
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(RefHandle &aHandle, NiPointer<TESObjectREFR> &spSmartPointerOut) {
  const unsigned bits = aHandle.iBits;
  if (bits) {
    const unsigned index = bits & 0x1fffff;
    const unsigned age = bits & 0x3e00000;
    HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
    spSmartPointerOut = static_cast<TESObjectREFR *>(static_cast<BSHandleRefObject *>(entry.spPointer));
    if (!(entry.iHandleEntryBits & 0x4000000) || (entry.iHandleEntryBits & 0x3e00000) != age ||
        (spSmartPointerOut->m_uiRefCount >> 11) != index) {
      aHandle.iBits = 0;
      spSmartPointerOut = nullptr;
    }
  } else {
    spSmartPointerOut = nullptr;
  }
  return spSmartPointerOut != nullptr;
}

// @f4-second-body 0x14000ac90
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const RefHandle &aHandle, NiPointer<TESObjectREFR> &spSmartPointerOut) {
  const unsigned bits = aHandle.iBits;
  if (bits) {
    const unsigned index = bits & 0x1fffff;
    const unsigned age = bits & 0x3e00000;
    HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
    spSmartPointerOut = static_cast<TESObjectREFR *>(static_cast<BSHandleRefObject *>(entry.spPointer));
    if (!(entry.iHandleEntryBits & 0x4000000) || (entry.iHandleEntryBits & 0x3e00000) != age ||
        (spSmartPointerOut->m_uiRefCount >> 11) != index) {
      spSmartPointerOut = nullptr;
    }
  } else {
    spSmartPointerOut = nullptr;
  }
  return spSmartPointerOut != nullptr;
}

extern bool TESObjectREFR_IsSpline(const TESObjectREFR *);
static inline NiPointer<TESObjectREFR> Lookup(const RefHandle &handle) {
  NiPointer<TESObjectREFR> result;
  BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(handle, result);
  return result;
}
static inline NiPointer<TESObjectREFR> Lookup(RefHandle &handle) {
  NiPointer<TESObjectREFR> result;
  BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(handle, result);
  return result;
}
class ViewCasterBase {
public:
  RefHandle QActivatePickRef() const;
};
extern ViewCasterBase *BSTSingletonSDMBase_pinstanceS_ViewCaster;
extern RefHandle Workshop_hLastPlacedSplineMarker, Workshop_hPlacementItem;
extern BGSPerk *WorkshopLocalLeaderPerk_DO_pForm;
extern BGSKeyword *WorkShopObject_DO_pForm, *WNPC_Command_KW_pForm, *WNPC_Move_KW_pForm, *WNPC_Caravan_KW_pForm;
extern unsigned Workshop_CurrentPowerConnectionType;
extern unsigned short Workshop_uiCurrentRow;
class PlayerCharacter;
extern PlayerCharacter *pPlayer_2;
namespace Workshop {
bool HasRecipe(const TESObjectREFR &);
bool IsInventoryItem(const TESObjectREFR &);
bool QNewItemMode();
bool HasActiveEditItem();
bool IsPlacementItemWire();
bool CanPlaceItem();
bool GetAvailableCount(unsigned &, unsigned, unsigned);
unsigned GetBuildCount(const WorkshopMenuNode &, unsigned &);
WorkshopMenuNode *GetSelectedWorkshopMenuNode(unsigned, unsigned &);
bool IsDeadActor(const TESObjectREFR *);
float GetBudgetFraction();
bool HasPlacementItem();
bool CanStorePlacementItem();
bool CanScrapPlacementRef(bool);
bool ItemNeedsRepair(const TESObjectREFR *);
bool CanSelectPlacementRef();
bool IsScrappingBlocked(const TESObjectREFR &);
} // namespace Workshop
namespace PowerUtils {
bool ItemIsPowerConnection(const TESObjectREFR &);
}
namespace nsWorkshopMenu {
bool ItemCanBeRepaired(const TESObjectREFR *);
}
extern Actor *PlayerCharacter_GetActorDoingPlayerCommand(PlayerCharacter *);
class PlayerCharacter : public Actor {};
extern unsigned char Actor_GetPerkRank(Actor *, const BGSPerk *);
extern Workshop::WorkshopMenuNode Workshop_WireNode;
class WorkshopMenu {
  char eventInterfaces[0x20];
  MenuValue MenuObj;

protected:
  unsigned ShouldShowTagForSearch();

public:
  void UpdateButtonText();
};
static inline unsigned AvailableCount(unsigned row, unsigned column) {
  unsigned count;
  bool found = Workshop::GetAvailableCount(count, row, column);
  return !found ? 0 : count;
}

// src: PC_PDB_2019 0x140bf2240
void WorkshopMenu::UpdateButtonText() {
  using namespace Workshop;
  if (!MenuObj.IsDisplayObject())
    return;
  TESObjectREFR *picked = Lookup(BSTSingletonSDMBase_pinstanceS_ViewCaster->QActivatePickRef());
  NiPointer<TESObjectREFR> splast = Lookup(Workshop_hLastPlacedSplineMarker);
  NiPointer<TESObjectREFR> spplacementRef = Lookup(Workshop_hPlacementItem);
  TESObjectREFR *placement = spplacementRef;
  bool hasRecipe, inventory;
  if (placement) {
    hasRecipe = TESObjectREFR_IsSpline(placement) || HasRecipe(*placement);
    inventory = IsInventoryItem(*placement);
  } else {
    hasRecipe = false;
    inventory = false;
  }
  BGSPerk *perk = WorkshopLocalLeaderPerk_DO_pForm;
  bool powerConnection = !QNewItemMode() && placement && PowerUtils::ItemIsPowerConnection(*placement);
  unsigned storedCountOutVar = 0;
  bool buildable =
      GetBuildCount(Workshop_WireNode, storedCountOutVar) || (HasActiveEditItem() && IsPlacementItemWire());
  unsigned column = 0;
  GetSelectedWorkshopMenuNode(Workshop_uiCurrentRow, column);
  bool canPlace =
      CanPlaceItem() && (hasRecipe || inventory) && (AvailableCount(Workshop_uiCurrentRow, column) || placement);
  bool deadActor = IsDeadActor(picked);
  MenuValue setButtonTextArgs[] = {QNewItemMode() && hasRecipe && GetBudgetFraction() < 1.0f,
                                   HasActiveEditItem(),
                                   HasPlacementItem() && (hasRecipe || inventory || deadActor),
                                   CanStorePlacementItem(),
                                   CanScrapPlacementRef(false),
                                   ItemNeedsRepair(placement),
                                   CanSelectPlacementRef(),
                                   canPlace,
                                   placement && TESObjectREFR_IsSpline(placement) && !splast,
                                   IsPlacementItemWire(),
                                   powerConnection,
                                   buildable,
                                   picked && IsLivingActor(picked),
                                   PlayerCharacter_GetActorDoingPlayerCommand(pPlayer_2) && !deadActor,
                                   picked && !deadActor && HasKeyword(picked, WorkShopObject_DO_pForm),
                                   ItemNeedsRepair(placement) &&
                                       !nsWorkshopMenu::ItemCanBeRepaired(placement),
                                   placement && IsScrappingBlocked(*placement),
                                   picked && !deadActor && HasKeyword(picked, WNPC_Command_KW_pForm),
                                   picked && !deadActor && HasKeyword(picked, WNPC_Move_KW_pForm),
                                   perk && Actor_GetPerkRank(pPlayer_2, perk),
                                   picked && !deadActor && HasKeyword(picked, WNPC_Caravan_KW_pForm),
                                   ShouldShowTagForSearch() != 0,
                                   Workshop_CurrentPowerConnectionType};
  MenuObj.Invoke("SetButtonText", 0, setButtonTextArgs,
                 sizeof(setButtonTextArgs) / sizeof(*setButtonTextArgs));
}
