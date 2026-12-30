// Functions of game/interface/UIUtils in the original source (src: PDB 1.10.155).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSScrapArray.h"
#include "Actor.h"
#include "types/MessageMenuManager.h"

// @f4 0x1412c0e20  game/interface/UIUtils.cpp:543
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BuildBotList")
#pragma push_macro("CreateVariableButtons")
#pragma push_macro("PlayerHasWeapons")
#pragma push_macro("ReferenceHasArmor")
#pragma push_macro("SendUIPtrMessage")
#pragma push_macro("ShowHUDMessage")
namespace ns_UIUtils_ShowCraftingMenu {
#define BSSCRAPARRAY_SPECIAL_MEMBERS

class TESFurniture;
template <int IndexBits, int AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
};
template <class T, class Handle = BSUntypedPointerHandle<21, 5>>
class BSPointerHandle : public Handle {
public:
  BSPointerHandle() {}
  BSPointerHandle(const BSPointerHandle &other) { this->value = other.value; }
};
class TESObjectREFR {
public:
  char referenceData[0xe0];
  TESFurniture *pObjectReference;
  bool IsFurniture() const;
  BSPointerHandle<Actor> GetMarkerUser(unsigned index,
                                       bool ignoreReservations) const;
  BSPointerHandle<TESObjectREFR> GetHandle();
};
class TESFurniture {
public:
  char furnitureState[0x178];
  signed char benchType;
  bool IsWorkbench(TESObjectREFR const *) const;
};
class IMessageBoxCallback;
class UI {
public:
  static UI *GetSingleton();
  bool GetMenuOpen(const BSFixedString &);
};
enum UI_MESSAGE_TYPE { kShow = 1, kHide = 3 };
class UIMessageQueue {
public:
  static UIMessageQueue *GetSingleton();
  void AddMessage(const BSFixedString &, UI_MESSAGE_TYPE);
};
extern unsigned BSUntypedPointerHandle_21_5_hNull;
extern TESObjectREFR *pPlayer_2;
extern MessageMenuManager *BSTSingletonSDMBase_pinstanceS_MessageMenuManager;
extern UI *BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
extern UIMessageQueue *BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
inline UI *UI::GetSingleton() { return BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer; }
inline UIMessageQueue *UIMessageQueue::GetSingleton() { return BSTSingletonSDMBase_pinstanceS_UIMessageQueue; }
extern const char str_empty[];
extern const char *sSelectBotToMod_uValue_str, *sModMenuNoPowerArmorToMod_uValue_str, *sModMenuNoWeaponsToMod_uValue_str,
    *sModMenuNoArmorToMod_uValue_str;
extern void *operator_new(size_t);
extern void *RobotSelectionCallback_ctor(void *);
extern void BSTArray_dtor_BSStringT_char_1_DynamicMemoryManagementPol_BSScrapArrayAllocator(void *);
extern void BSTArrayBase_ctor(BSTArrayBase *);
class ButtonArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
  ButtonArray() { BSTArrayBase_ctor(this); }
};
class WorkbenchMenuBase {
public:
  struct InitParams {
    BSPointerHandle<TESObjectREFR> hWorkbench;
    char initData[0x24];
    InitParams();
    static void *operator new(size_t n) { return operator_new(n); }
  };
};
class IMessageBoxCallback {};
struct RobotSelectionCallback : IMessageBoxCallback {
  char selectionData[0x28];
  BSPointerHandle<TESObjectREFR> hWorkbench;
  unsigned selection;
};
namespace InterfaceStrings {
const BSFixedString &QPowerArmorModMenu();
const BSFixedString &QExamineMenu();
const BSFixedString &QCookingMenu();
const BSFixedString &QCraftingMenu();
const BSFixedString &QRobotModMenu();
} // namespace InterfaceStrings
extern bool ReferenceHasArmor(TESObjectREFR *, bool, TESObjectREFR *);
extern bool PlayerHasWeapons(TESObjectREFR *);
#define BuildBotList RobotSelectionCallback_BuildBotList
extern void BuildBotList(void *, void *);
#define CreateVariableButtons MessageMenuManager_Create_VariableButtons
extern void CreateVariableButtons(MessageMenuManager *, const char *,
                                  const char *, IMessageBoxCallback *, int,
                                  void *, bool, bool);
#define ShowHUDMessage SendHUDMessage_ShowHUDMessage
extern void ShowHUDMessage(const char *, const char *, bool, bool);
#define SendUIPtrMessage BSUIMessageData_SendUIPtrMessage
extern void SendUIPtrMessage(const BSFixedString &, int, void *);
namespace UIUtils {
// src: PC_PDB_2019 0x1412c0e20
void ShowCraftingMenu(TESObjectREFR *apFurniture) {
  if (apFurniture) {
    if (apFurniture->IsFurniture() &&
        apFurniture->pObjectReference->IsWorkbench(apFurniture)) {
      BSPointerHandle<Actor> hactor = apFurniture->GetMarkerUser(0, true);
      bool occupied = hactor.value != BSUntypedPointerHandle_21_5_hNull &&
                      hactor.value != pPlayer_2->GetHandle().value;
      int type = apFurniture->pObjectReference->benchType;
      switch (type) {
      case 2:
      case 7:
        if (!occupied) {
          if ((apFurniture->pObjectReference->benchType == 7 &&
               ReferenceHasArmor(pPlayer_2, false, apFurniture)) ||
              (apFurniture->pObjectReference->benchType == 2 &&
               PlayerHasWeapons(apFurniture))) {
            WorkbenchMenuBase::InitParams *params =
                new WorkbenchMenuBase::InitParams;
            params->hWorkbench = apFurniture->GetHandle();
            SendUIPtrMessage(InterfaceStrings::QExamineMenu(), kShow, params);
          } else {
            ShowHUDMessage(type == 7 ? sModMenuNoArmorToMod_uValue_str : sModMenuNoWeaponsToMod_uValue_str, 0, true,
                           true);
          }
        }
        break;
      case 5:
        if (!occupied) {
          WorkbenchMenuBase::InitParams *params =
              new WorkbenchMenuBase::InitParams;
          params->hWorkbench = apFurniture->GetHandle();
          SendUIPtrMessage(InterfaceStrings::QCookingMenu(), kShow, params);
        }
        break;
      case 8:
        if (!occupied) {
          if (ReferenceHasArmor(pPlayer_2, true, apFurniture) ||
              ReferenceHasArmor(apFurniture, true, apFurniture)) {
            WorkbenchMenuBase::InitParams *params =
                new WorkbenchMenuBase::InitParams;
            params->hWorkbench = apFurniture->GetHandle();
            SendUIPtrMessage(InterfaceStrings::QPowerArmorModMenu(), kShow,
                             params);
          } else
            ShowHUDMessage(sModMenuNoPowerArmorToMod_uValue_str, 0, true, true);
        }
        break;
      case 9:
        if (!occupied) {
          void *storage = operator_new(sizeof(RobotSelectionCallback));
          RobotSelectionCallback *callback =
              storage ? static_cast<RobotSelectionCallback *>(
                            RobotSelectionCallback_ctor(storage))
                      : 0;
          callback->hWorkbench = apFurniture->GetHandle();
          ButtonArray buttonA;
          BuildBotList(callback, &buttonA);
          if (buttonA.size > 0)
            CreateVariableButtons(BSTSingletonSDMBase_pinstanceS_MessageMenuManager, str_empty, sSelectBotToMod_uValue_str,
                                  callback, 26, &buttonA, false, false);
          BSTArray_dtor_BSStringT_char_1_DynamicMemoryManagementPol_BSScrapArrayAllocator(&buttonA);
        }
        break;
      }
    }
  } else {
    if (UI::GetSingleton()->GetMenuOpen(InterfaceStrings::QCraftingMenu())) {
      UIMessageQueue::GetSingleton()->AddMessage(
          InterfaceStrings::QCraftingMenu(), kHide);
    } else if (UI::GetSingleton()->GetMenuOpen(
                   InterfaceStrings::QExamineMenu())) {
      UIMessageQueue::GetSingleton()->AddMessage(
          InterfaceStrings::QExamineMenu(), kHide);
    } else if (UI::GetSingleton()->GetMenuOpen(
                   InterfaceStrings::QCookingMenu())) {
      UIMessageQueue::GetSingleton()->AddMessage(
          InterfaceStrings::QCookingMenu(), kHide);
    } else if (UI::GetSingleton()->GetMenuOpen(
                   InterfaceStrings::QPowerArmorModMenu())) {
      UIMessageQueue::GetSingleton()->AddMessage(
          InterfaceStrings::QPowerArmorModMenu(), kHide);
    } else if (UI::GetSingleton()->GetMenuOpen(
                   InterfaceStrings::QRobotModMenu())) {
      UIMessageQueue::GetSingleton()->AddMessage(
          InterfaceStrings::QRobotModMenu(), kHide);
    }
  }
}
} // namespace UIUtils
}   // namespace ns_UIUtils_ShowCraftingMenu
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BuildBotList")
#pragma pop_macro("CreateVariableButtons")
#pragma pop_macro("PlayerHasWeapons")
#pragma pop_macro("ReferenceHasArmor")
#pragma pop_macro("SendUIPtrMessage")
#pragma pop_macro("ShowHUDMessage")
