// Functions of game/interface/menus/VATSMenu in the original source (src: PDB 1.10.155).
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include <new>
#include <stdlib.h>
#include <math.h>
#include "NiAVObject.h"
#include "NiTransform.h"
#include "Setting.h"
#include <float.h>
#include "NiRefObject.h"
#include "NiPointer.h"
#include "Actor.h"
#include "BSTArray_inst.h"
#include "NiPoint4.h"
#include <intrin.h>
#include "BSTSingletonImplicit.h"
#include "NiPoint3.h"
#include "types/UI.h"
#include "types/IDEvent.h"
#include "types/ButtonEvent.h"
#include "types/VATS.h"
#include "types/NiCamera.h"
#include "types/CursorMoveEvent.h"
#include "types/BGSBodyPart.h"
#include "enums/VATSMenuPrivate.h"

// @f4 0x140bd3c90  game/interface/menus/VATSMenu.cpp:3834
namespace ns_VATSMenu_HandleMenuButton {
enum UI_MESSAGE_TYPE { UI_MESSAGE_TYPE_HIDE = 4 };


extern UI* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;

namespace InterfaceStrings
{
const BSFixedString& QVATSMenu();
}

class BSUIMessageData
{
public:
    static void SendUIMessage(const BSFixedString& arMenuName, UI_MESSAGE_TYPE aeType, unsigned int auiValue);
};

namespace VANS
{
void SetShowEffect(bool abShow);
}

namespace VATSMenuPrivate
{
bool CanShowMenu();
}



extern float fVANSButtonHeldThreshold_uValue_str;

class VATSMenu
{
public:
    static void HandleMenuButton(const ButtonEvent& arButtonEvent);

protected:
    static void OpenMenu();
};

// src: PC_PDB_2019 0x140bd3c90
void VATSMenu::HandleMenuButton(const ButtonEvent& arButtonEvent)
{
    UI* ui = BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
    if (!ui->GetMenuOpen(InterfaceStrings::QVATSMenu()) && VATSMenuPrivate::CanShowMenu())
    {
        if (arButtonEvent.fValue != 0.0f && arButtonEvent.fHeldDownSecs >= fVANSButtonHeldThreshold_uValue_str)
        {
            BSUIMessageData::SendUIMessage(InterfaceStrings::QVATSMenu(), (UI_MESSAGE_TYPE)1, 4);
            VANS::SetShowEffect(true);
        }
        else if (arButtonEvent.fValue == 0.0f && arButtonEvent.fHeldDownSecs >= 0.0f)
        {
            OpenMenu();
        }
    }
}
}   // namespace ns_VATSMenu_HandleMenuButton

// @f4 0x140bd3d50  game/interface/menus/VATSMenu.cpp:3855
namespace ns_VATSMenu_HandleEvent_ButtonEvent {
// BSFixedString constructor from a C string.
void BSFixedString_ctor_char(BSFixedString* str, const char* text);
// Releases the static "ZoomIn" string at exit.
void atexit_UserEvents_QZoomIn_ZoomInStr();
int atexit_atonexit(void (*func)());

extern uint32_t UserEvents_QZoomIn_local_static_guard;
extern BSFixedString UserEvents_QZoomIn_ZoomInStr;

struct MenuStateQuery;
bool BSInputDeviceManager_QUsingGamepad(MenuStateQuery* query);
extern MenuStateQuery* BSTSingletonSDMBase_pinstanceS_BSInputDeviceManager;

struct CursorState;
void MenuCursor_CenterCursor(CursorState* cursor);
extern CursorState* BSTSingletonSDMBase_pinstanceS_MenuCursor;

struct InputQueue;
void UI_RefreshCursor(InputQueue* queue);
extern InputQueue* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;

struct InputEvent {
    virtual ~InputEvent();
    virtual void HasIDCode();
    virtual const BSFixedString* GetControlID();

    void* unk08;
    void* unk10;
    InputEvent* pNext;
    int uiTimeCode;
    int deviceType;
    void* strUserEvent_pData;
    void* unk30;
    float x;
    float y;
};

struct VatsMenuObj {
    virtual ~VatsMenuObj();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
};

struct ViewOwner {
    void VATSMenuPrivate_VatsMenuObj_SetMenuState(int mode);

    // Deep fields of an otherwise unknown object.
    VatsMenuObj* Notifier() { return reinterpret_cast<VatsMenuObj*>(reinterpret_cast<char*>(this) + 0xb0); }
    int PendingState() const { return *reinterpret_cast<const int*>(reinterpret_cast<const char*>(this) + 0x230); }
    int Mode() const { return *reinterpret_cast<const int*>(reinterpret_cast<const char*>(this) + 0x1238); }
};

class BSGFxShaderFXTarget;
class ButtonHintBar;
struct VATSMenu {
    void VATSMenu_HandleEvent_ButtonEvent(InputEvent* event);

    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* MenuObj_pObjectInterface;
    void* unk28;
    void* MenuObj_mValue;
    void* MenuObj_DataAux;
    void* pUIMovie;
    uint32_t flags;
    uint32_t unk4c;
    void* MenuName;
    void* unk58;
    void* unk60;
    void* unk68;
    void* ShaderFXObjectsA_pBuffer;
    void* unk78;
    void* unk80;
    BSGFxShaderFXTarget* pFilterHolder;
    ButtonHintBar* pButtonHintBar_mc;
    void* CachedColorFXInfosA_pBuffer;
    void* unka0;
    void* unka8;
    void* CachedBackgroundFXInfosA_pBuffer;
    void* unkb8;
    void* unkc0;
    void* CachedQuadsLock;
    void* MenuHUDMode_AlignedBuffer;
    ViewOwner* owner;
};

// Handles the "ZoomIn" control: clears or sets the zoom flags from the event values.
void VATSMenu::VATSMenu_HandleEvent_ButtonEvent(InputEvent* apEvent)
{
    owner->Notifier()->Unk08();
    if (apEvent->deviceType == 2)
        return;
    if (!(UserEvents_QZoomIn_local_static_guard & 1)) {
        UserEvents_QZoomIn_local_static_guard |= 1;
        BSFixedString_ctor_char(&UserEvents_QZoomIn_ZoomInStr, "ZoomIn");
        atexit_atonexit(atexit_UserEvents_QZoomIn_ZoomInStr);
    }
    if (apEvent->GetControlID()->pData != UserEvents_QZoomIn_ZoomInStr.pData)
        return;
    if (BSInputDeviceManager_QUsingGamepad(BSTSingletonSDMBase_pinstanceS_BSInputDeviceManager))
        return;
    if (owner->Mode() != 4)
        return;
    if (apEvent->x != 0.0f && apEvent->y == 0.0f) {
        flags &= ~0x10404u;
    } else if (apEvent->x == 0.0f && apEvent->y >= 0.0f) {
        flags |= 0x10404;
        MenuCursor_CenterCursor(BSTSingletonSDMBase_pinstanceS_MenuCursor);
        if (owner->PendingState() != 0)
            owner->VATSMenuPrivate_VatsMenuObj_SetMenuState(VATSMenuPrivate::STATE_TARGET_SELECT);
    }
    UI_RefreshCursor(BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer);
}
}   // namespace ns_VATSMenu_HandleEvent_ButtonEvent

// @f4 0x140bd4430  game/interface/menus/VATSMenu.cpp:213
namespace ns_VANS_SetShowEffect {
class ActorValueInfo;

struct Block64 {
    uint64_t f0, f1, f2, f3, f4, f5, f6, f7;
};

class ActorValue {
public:
    Block64 b000, b040, b080, b0C0, b100, b140, b180, b1C0, b200;
    uint64_t unk240, unk248, unk250, unk258, unk260;
    ActorValueInfo* pVANS;
};


class MagicItem;
class Actor;

class MagicCaster {
public:
    virtual ~MagicCaster();
    virtual void Update();
    virtual void CastSpellImmediate(MagicItem* apSpell, bool abNoHitEffectArt, Actor* apTarget, float afEffectiveness, bool abHostileEffectivenessOnly, float afMagnitudeOverride, Actor* apCause);

    void InterruptCast(bool abRefund);
};

class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo& arInfo) const;
};

class MagicTarget {
public:
    bool IsSpellTarget(MagicItem* apSpell);
};

class ActorBase {
public:
    virtual ~ActorBase();
    virtual void GetFormComponentType(); virtual void InitializeDataComponent(); virtual void ClearDataComponent(); virtual void InitComponent();
    virtual void VF005(); virtual void VF006(); virtual void InitializeData(); virtual void ClearData();
    virtual void Load(); virtual void LoadPartial(); virtual void LoadEdit(); virtual void CreateDuplicateForm();
    virtual void AddChange(); virtual void RemoveChange(); virtual void FindInFileFast(); virtual void CheckSaveGame();
    virtual void SaveGame(); virtual void LoadGame(); virtual void InitLoadGame(); virtual void FinishLoadGame();
    virtual void Revert(); virtual void InitItemImpl(); virtual void GetRevertFile(); virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType(); virtual void GetFormDetailedString(); virtual void GetKnown(); virtual void GetRandomAnim();
    virtual void GetPlayable(); virtual void IsHeadingMarker(); virtual void IsHeadtrackMarker(); virtual void GetDangerous();
    virtual void QHasCurrents(); virtual void GetObstacle(); virtual void QIsLODLandObject(); virtual void GetOnLocalMap();
    virtual void GetMustUpdate(); virtual void SetOnLocalMap(); virtual void GetIgnoredBySandbox(); virtual void SetDelete();
    virtual void SetAltered(); virtual void SaveObjectBound(); virtual void LoadObjectBound(); virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform(); virtual void IsBoundObject(); virtual void IsObject(); virtual void IsMagicItem();
    virtual void IsWater(); virtual void VF050(); virtual void VF051(); virtual void GetRefCount();
    virtual void GetTextForParsedSubTag(); virtual void Copy(); virtual void BelongsInGroup(); virtual void CreateGroupData();
    virtual void GetFormEditorIDLength(); virtual void GetFormEditorID(); virtual void SetFormEditorID(); virtual void IsParentForm();
    virtual void IsParentFormTree(); virtual void IsFormTypeChild(); virtual void LoopingActivate(); virtual void Activate();
    virtual void SetFormID(); virtual void GetObjectTypeName(); virtual void QAvailableInGame(); virtual void GetObjectTemplate();
    virtual void GetPreviewTransform(); virtual void GetSoundTagComponent(); virtual void GetFilledSlots(); virtual void GetFilledSlotsImpl();
    virtual void GetDesirability(); virtual void Predestroy(); virtual void PreModelLoaderQueueing(); virtual void VF076();
    virtual void VF077(); virtual void IsTalking(); virtual void ForceEditorLocation(); virtual void Update3DPosition();
    virtual void UpdateSoundCallBack(); virtual void SetDialoguewithPlayer(); virtual void AddDynamicIdleCRC(); virtual void GetPreviousDynamicIdleCRCS();
    virtual void GetFullLODRef(); virtual void SetFullLODRef(); virtual void GetSequencer(); virtual void QCanUpdateSync();
    virtual void GetAllowPromoteToPersistent(); virtual void DoesFloat(); virtual void CheckForCurrentAliasPackage(); virtual void GetCurrentScene();
    virtual void SetCurrentScene(); virtual void UpdateInDialogue(); virtual void GetExclusiveBranch(); virtual void SetExclusiveBranch();
    virtual void StopCurrentDialogue(); virtual void FadeCurrentDialogue(); virtual void PauseCurrentDialogue(); virtual void ResumeCurrentDialogue();
    virtual void SetActorCause(); virtual void GetActorCause(); virtual void GetActorWidthOrRefDiameter(); virtual void GetActorHeightOrRefBound();
    virtual void GetStartingAngle(); virtual void GetStartingLocation(); virtual void SetStartingPosition(); virtual void UpdateRefLight();
    virtual void RemoveItem(); virtual void AddWornOutfitImpl(); virtual void AddWornItem(); virtual void VF112();
    virtual void VF113(); virtual void SetEquipStateLocked(); virtual void SendContainerChangedEvent(); virtual void UnequipArmorFromSlot();
    virtual void RemoveAllObjectsWorn(); virtual void PostRemoveWornObject(); virtual void Set3DUpdateFlag(); virtual void ClearAll3DUpdateFlags();
    virtual void AdjustItemWeight(); virtual void AddObjecttoContainer(); virtual void GetLookingAtLocation();
    virtual MagicCaster* GetMagicCaster(int aeSource);

    uint64_t unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48, unk50;
};

class Actor : public ActorBase, public ActorValueOwner {
public:
    uint64_t unk60, unk68, unk70, unk78, unk80, unk88, unk90, unk98;
    uint64_t unkA0, unkA8, unkB0, unkB8, unkC0, unkC8, unkD0, unkD8;
    uint64_t unkE0, unkE8, unkF0, unkF8, unk100, unk108;
    MagicTarget kMagicTarget;
};

extern MagicItem* VANSpellObject_pForm;
extern Actor* pPlayer_2;

namespace VANS {

// src: PC_PDB_2019 0x140bd4430
void SetShowEffect(bool abShow) {
    MagicItem* pSpell = VANSpellObject_pForm;
    MagicCaster* pCaster = pPlayer_2->GetMagicCaster(2);
    if (pSpell && pCaster) {
        Actor* pPlayer = pPlayer_2;
        const ActorValueInfo& rAV = *BSTSingletonImplicit<ActorValue>::QInstance().pVANS;
        if (pPlayer->GetActorValue(rAV) != 0.0f) {
            if (!pPlayer_2->kMagicTarget.IsSpellTarget(pSpell) && abShow) {
                pCaster->CastSpellImmediate(pSpell, false, pPlayer_2, 1.0f, false, 0.0f, 0);
            } else if (!abShow) {
                pCaster->InterruptCast(false);
            }
        }
    }
}

} // namespace VANS
}   // namespace ns_VANS_SetShowEffect

// @f4 0x140bd9c40  game/interface/menus/VATSMenu.cpp:3362
namespace ns_VATSMenuPrivate_VatsMenuObj_HandleEvent_ButtonEvent {
class BSFixedString {
public:
  const char *pString;
  BSFixedString(const char *) throw();
  bool operator==(const BSFixedString &arRHS) const throw() { return pString == arRHS.pString; }
};

namespace UserEvents {
const BSFixedString &QClick() throw();
const BSFixedString &QNextTarget() throw();
const BSFixedString &QPrevTarget() throw();
const BSFixedString &QZoomIn() throw();
const BSFixedString &QNextPart() throw();
const BSFixedString &QPrevPart() throw();
const BSFixedString &QPick() throw();
const BSFixedString &QAccept() throw();
const BSFixedString &QActivate() throw();
const BSFixedString &QApplyCritical() throw();
} // namespace UserEvents

extern unsigned UserEvents_QCancel_local_static_guard;
extern BSFixedString UserEvents_QCancel_CancelStr;
extern void atexit_UserEvents_QCancel_CancelStr() throw();
static inline const BSFixedString &QCancel() throw() {
  if (!(UserEvents_QCancel_local_static_guard & 1)) {
    UserEvents_QCancel_local_static_guard |= 1;
    new (&UserEvents_QCancel_CancelStr) BSFixedString("Cancel");
    atexit(atexit_UserEvents_QCancel_CancelStr);
  }
  return UserEvents_QCancel_CancelStr;
}

class InputEvent {
public:
  virtual ~InputEvent() throw();
  virtual bool HasIDCode() const throw();
  virtual const BSFixedString &QUserEvent() const throw();
  int eDeviceType;
  int pad0c;
  int eEventType;
  int pad14;
  InputEvent *pNext;
  char pad20[8];
};

class ButtonEvent : public InputEvent {
public:
  BSFixedString strUserEvent;
  int iIDCode;
  int pad34;
  float fValue;
  float fHeldDownSecs;
  bool IsDown() const throw() { return fValue != 0.0f && fHeldDownSecs == 0.0f; }
  bool IsUp() const throw() { return fValue == 0.0f && fHeldDownSecs >= 0.0f; }
};

extern VATS *BSTSingletonSDMBase_pinstanceS_VATS;

struct CursorState {
  char pad[0x28];
  int iCursorPosY;
};
extern CursorState *BSTSingletonSDMBase_pinstanceS_MenuCursor;
extern unsigned int BSGraphics_gState_uiBackBufferHeight;

struct MenuStateInfo {
  int eKind;
  char pad[20];
};
extern MenuStateInfo MenuStates[];

class MenuBase {
public:
  virtual void v0() throw();
  char pad[0xa8];
};

class BSInputEventUser {
public:
  virtual ~BSInputEventUser() throw();
  virtual bool ShouldHandleEvent(const InputEvent *apEvent) throw();
  virtual void HandleEvent(const ButtonEvent *apEvent) throw();
  char pad8[0x8];
};

struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {};
namespace VATSMenuPrivate {
enum MenuStateIndex { STATE_3 = 3, STATE_4 = 4, STATE_5 = 5 };
class VatsMenuObj : public MenuBase, public BSInputEventUser {
public:
  char pad0c0[0x220 - 0xc0];
  PointerArray TargetsA;
  char pad238[0x1230 - 0x238];
  unsigned int uiHeadingTargetIndex;
  unsigned int uiSelectedPartIndex;
  int eStateIndex;
  char pad123c[0x15cd - 0x123c];
  bool bCancelHeld;

  virtual void HandleEvent(const ButtonEvent *apEvent) throw();
  void CancelTargetSelect() throw();
  void QueueAction() throw();
  void SetMenuState(MenuStateIndex aeState) throw();
  void ExecuteCritical() throw();
  void StartPlayback() throw();
  void CycleBodyPart(bool aDirection) throw();
  void CycleTarget(bool abDirection) throw();

private:
  bool MousePickTarget() throw();
};

// src: PC_PDB_2019 0x140bd9c40
void VatsMenuObj::HandleEvent(const ButtonEvent *apEvent) throw() {
  if (MenuStates[eStateIndex].eKind == 1)
    return;
  if (!(apEvent->IsDown() || apEvent->IsUp()))
    return;
  const BSFixedString &userEvent = apEvent->QUserEvent();
  bool bDown = apEvent->IsDown();
  if (userEvent == QCancel()) {
    if (bCancelHeld) {
      if (eStateIndex == 5)
        BSTSingletonSDMBase_pinstanceS_VATS->QuitVATSPlayback(true, false, false);
      else if ((unsigned)(eStateIndex - 3) <= 1)
        CancelTargetSelect();
    }
    bCancelHeld = bDown;
  } else if (apEvent->IsUp() && userEvent == UserEvents::QClick() && (unsigned)(eStateIndex - 3) <= 1) {
    if (!MousePickTarget()) {
      float fRatio = (float)BSTSingletonSDMBase_pinstanceS_MenuCursor->iCursorPosY / (float)BSGraphics_gState_uiBackBufferHeight;
      if (fRatio < 0.9f)
        QueueAction();
    }
  } else if (bDown) {
    if (userEvent == UserEvents::QNextTarget() || userEvent == UserEvents::QPrevTarget()) {
      if (uiHeadingTargetIndex != (unsigned)-1)
        CycleTarget(userEvent == UserEvents::QNextTarget());
    } else if (userEvent == UserEvents::QZoomIn()) {
      if (TargetsA.size != 0 && (unsigned)(eStateIndex - 3) <= 1)
        SetMenuState((MenuStateIndex)((eStateIndex == 3) + 3));
    } else if (userEvent == UserEvents::QNextPart() || userEvent == UserEvents::QPrevPart()) {
      CycleBodyPart(userEvent == UserEvents::QNextPart());
    } else if (userEvent == UserEvents::QPick()) {
      if ((unsigned)(eStateIndex - 3) <= 1) {
        QueueAction();
        SetMenuState(STATE_3);
      }
    } else if (userEvent == UserEvents::QAccept() || apEvent->strUserEvent == UserEvents::QActivate()) {
      StartPlayback();
    } else if (userEvent == UserEvents::QApplyCritical()) {
      ExecuteCritical();
    }
  }
}
} // namespace VATSMenuPrivate
}   // namespace ns_VATSMenuPrivate_VatsMenuObj_HandleEvent_ButtonEvent

// @f4 0x140bd9f90  game/interface/menus/VATSMenu.cpp:3348
namespace ns_VATSMenuPrivate_VatsMenuObj_HandleEvent_ThumbstickEvent {
struct ThumbstickEvent;
struct Object2;
struct VatsMenuObj;

struct ThumbstickEvent
{
    virtual void vf0();
    virtual void HasIDCode();
    virtual Object2* QUserEvent();
    uint8_t pad8[0x1c];
    int eHandled; // +0x24
    uint8_t pad28[0x10];
    float fXValue; // +0x38
    float fYValue; // +0x3c
};

struct Object2
{
    void* m0; // +0x0
};

struct VatsMenuObj
{
    uint8_t pad0[0x1470];
    unsigned char m1470; // +0x1470
    uint8_t pad1471[0xf];
    unsigned char m1480; // +0x1480
    uint8_t pad1481[0x7];
    float m1488; // +0x1488
    uint8_t pad148c[0x90];
    unsigned char m151c; // +0x151c
};

extern float fVATSInputFreeLookDelay_uValue_str;
extern int UserEvents_QLook_local_static_guard;
extern int UserEvents_QChangePart_local_static_guard;
extern void* UserEvents_QLook_LookStr;
extern void* UserEvents_QChangePart_ChangePartStr;
void* VATSMenuPrivate_ThumbstickInputHandler_Process(void*, float, float);
void* BSFixedString_ctor_char(void*, const char*);
void* atexit_atonexit(void (*)());
void atexit_UserEvents_QLook_LookStr();
void atexit_UserEvents_QChangePart_ChangePartStr();

void VATSMenuPrivate_VatsMenuObj_HandleEvent_ThumbstickEvent(VatsMenuObj* apArg1, ThumbstickEvent* apEvent)
{
    if ((UserEvents_QChangePart_local_static_guard & 1) == 0)
    {
        UserEvents_QChangePart_local_static_guard = UserEvents_QChangePart_local_static_guard | 1;
        BSFixedString_ctor_char(&UserEvents_QChangePart_ChangePartStr, "ChangePart");
        atexit_atonexit(atexit_UserEvents_QChangePart_ChangePartStr);
    }
    Object2* result3 = apEvent->QUserEvent();
    if (result3->m0 == UserEvents_QChangePart_ChangePartStr)
    {
        VATSMenuPrivate_ThumbstickInputHandler_Process(&apArg1->m1470, apEvent->fXValue, apEvent->fYValue);
        apEvent->eHandled = InputEvent::HR_HANDLED_STOP;
        return;
    }
    if ((UserEvents_QLook_local_static_guard & 1) == 0)
    {
        UserEvents_QLook_local_static_guard = UserEvents_QLook_local_static_guard | 1;
        BSFixedString_ctor_char(&UserEvents_QLook_LookStr, "Look");
        atexit_atonexit(atexit_UserEvents_QLook_LookStr);
    }
    Object2* result7 = apEvent->QUserEvent();
    if (result7->m0 == UserEvents_QLook_LookStr)
    {
        VATSMenuPrivate_ThumbstickInputHandler_Process(&apArg1->m1480, apEvent->fXValue, apEvent->fYValue);
        apArg1->m151c = (fVATSInputFreeLookDelay_uValue_str <= apArg1->m1488);
        apEvent->eHandled = InputEvent::HR_HANDLED_CONTINUE;
    }
}
}   // namespace ns_VATSMenuPrivate_VatsMenuObj_HandleEvent_ThumbstickEvent

// @f4 0x140bdb8b0  game/interface/menus/VATSMenu.cpp:3056
namespace ns_VATSMenuPrivate_VatsMenuObj_MousePickTarget {
class NiAVObject;
class NiTransform {
public:
  float rotate[12];
  NiPoint3 translate;
  float scale;
};
class NiAVObject {
public:
  char pad[0x70];
  NiTransform world;
};
class Projectile {
public:
  static NiAVObject *PickSceneGraph(NiAVObject *apObject, const NiPoint3 &arPickFrom, const NiPoint3 &arDirection, float &arfPickLength, bool abIgnoreHead);
};
class TESObjectREFR {
public:
  virtual void v0();
  virtual void GetFormComponentType();
  virtual void InitializeDataComponent();
  virtual void ClearDataComponent();
  virtual void InitComponent();
  virtual void v5();
  virtual void v6();
  virtual void InitializeData();
  virtual void ClearData();
  virtual void Load();
  virtual void LoadPartial();
  virtual void LoadEdit();
  virtual void CreateDuplicateForm();
  virtual void AddChange();
  virtual void RemoveChange();
  virtual void FindInFileFast();
  virtual void CheckSaveGame();
  virtual void SaveGame();
  virtual void LoadGame();
  virtual void InitLoadGame();
  virtual void FinishLoadGame();
  virtual void Revert();
  virtual void InitItemImpl();
  virtual void GetRevertFile();
  virtual void GetDescriptionOwnerFile();
  virtual void GetSavedFormType();
  virtual void GetFormDetailedString();
  virtual void GetKnown();
  virtual void GetRandomAnim();
  virtual void GetPlayable();
  virtual void IsHeadingMarker();
  virtual void IsHeadtrackMarker();
  virtual void GetDangerous();
  virtual void QHasCurrents();
  virtual void GetObstacle();
  virtual void QIsLODLandObject();
  virtual void GetOnLocalMap();
  virtual void GetMustUpdate();
  virtual void SetOnLocalMap();
  virtual void GetIgnoredBySandbox();
  virtual void SetDelete();
  virtual void SetAltered();
  virtual void SaveObjectBound();
  virtual void LoadObjectBound();
  virtual void SavePreviewTransform();
  virtual void LoadPreviewTransform();
  virtual void IsBoundObject();
  virtual void IsObject();
  virtual void IsMagicItem();
  virtual void IsWater();
  virtual void v50();
  virtual void v51();
  virtual void GetRefCount();
  virtual void GetTextForParsedSubTag();
  virtual void Copy();
  virtual void BelongsInGroup();
  virtual void CreateGroupData();
  virtual void GetFormEditorIDLength();
  virtual void GetFormEditorID();
  virtual void SetFormEditorID();
  virtual void IsParentForm();
  virtual void IsParentFormTree();
  virtual void IsFormTypeChild();
  virtual void LoopingActivate();
  virtual void Activate();
  virtual void SetFormID();
  virtual void GetObjectTypeName();
  virtual void QAvailableInGame();
  virtual void GetObjectTemplate();
  virtual void GetPreviewTransform();
  virtual void GetSoundTagComponent();
  virtual void GetFilledSlots();
  virtual void GetFilledSlotsImpl();
  virtual void GetDesirability();
  virtual void Predestroy();
  virtual void PreModelLoaderQueueing();
  virtual void v76();
  virtual void v77();
  virtual void IsTalking();
  virtual void ForceEditorLocation();
  virtual void Update3DPosition();
  virtual void UpdateSoundCallBack();
  virtual void SetDialoguewithPlayer();
  virtual void AddDynamicIdleCRC();
  virtual void GetPreviousDynamicIdleCRCS();
  virtual void GetFullLODRef();
  virtual void SetFullLODRef();
  virtual void GetSequencer();
  virtual void QCanUpdateSync();
  virtual void GetAllowPromoteToPersistent();
  virtual void DoesFloat();
  virtual void CheckForCurrentAliasPackage();
  virtual void GetCurrentScene();
  virtual void SetCurrentScene();
  virtual void UpdateInDialogue();
  virtual void GetExclusiveBranch();
  virtual void SetExclusiveBranch();
  virtual void StopCurrentDialogue();
  virtual void FadeCurrentDialogue();
  virtual void PauseCurrentDialogue();
  virtual void ResumeCurrentDialogue();
  virtual void SetActorCause();
  virtual void GetActorCause();
  virtual void GetActorWidthOrRefDiameter();
  virtual void GetActorHeightOrRefBound();
  virtual void GetStartingAngle();
  virtual void GetStartingLocation();
  virtual void SetStartingPosition();
  virtual void UpdateRefLight();
  virtual void RemoveItem();
  virtual void AddWornOutfitImpl();
  virtual void AddWornItem();
  virtual void v112();
  virtual void v113();
  virtual void SetEquipStateLocked();
  virtual void SendContainerChangedEvent();
  virtual void UnequipArmorFromSlot();
  virtual void RemoveAllObjectsWorn();
  virtual void PostRemoveWornObject();
  virtual void Set3DUpdateFlag();
  virtual void ClearAll3DUpdateFlags();
  virtual void AdjustItemWeight();
  virtual void AddObjecttoContainer();
  virtual void GetLookingAtLocation();
  virtual void GetMagicCaster();
  virtual void GetMagicTarget();
  virtual void IsChild();
  virtual void GetTemplateActorBase();
  virtual void SetTemplateActorBase();
  virtual void GetFaceNodeSkinned();
  virtual void GetFaceNode();
  virtual void ClampToGround();
  virtual void DetachHavok();
  virtual void InitHavok();
  virtual void Load3D();
  virtual void Release3DRelatedData();
  virtual void Set3D();
  virtual void ShouldBackgroundClone();
  virtual void IsReadyForAttach();
  virtual void v139();
  virtual void v140();
  virtual void GetFullyLoaded3D();
  virtual void Is3rdPersonVisible();
  virtual void PopulateGraphProjectsToLoad();
  virtual void GetTESModel();
  virtual void GetVisualsRace();
  virtual void GetPhysicsTransform();
  virtual void GetBoundMin();
  virtual void GetBoundMax();
  virtual void GetBehaviorRootNameOverrides();
  virtual void GetBehaviorRootNameReplacement();
  virtual void GetBehaviorRootData();
  virtual void OnHeadInitialized();
  virtual void InitNonNPCAnimation();
  virtual void CheckAndFixSkinAndBoneOrder();
  virtual void ModifyAnimationUpdateData();
  virtual void ShouldSaveAnimationOnUnloading();
  virtual void ShouldSaveAnimationOnSaving();
  virtual void ShouldPerformRevert();
  virtual void UpdateAnimation();
  virtual void CollectPickNodes();
  virtual void v161();
  virtual void v162();
  virtual void GetCurrentBiped();
  virtual void SetBiped();
  virtual void AttachWeapon();
  virtual void RemoveWeapon();
  virtual void CreateInventoryList();
  virtual void DestroyInventoryList();
  virtual void SetRunsInLow();
  virtual void SetObjectReference();
  virtual void MoveHavok();
  virtual void GetLinearVelocity();
  virtual void ApplyMovementDelta();
  virtual void SetActionComplete();
  virtual void SetMovementComplete();
  virtual void Disable();
  virtual void ResetInventory();
  virtual NiAVObject *GetCurrent3D() const;
};
template <class T> class BSTArray {
public:
  T *data;
  unsigned int capacity;
  unsigned int pad;
  unsigned int size;
  unsigned int pad2;
  T &operator[](unsigned int i) { return data[i]; }
};
namespace VATSMenuPrivate {
struct TargetHeading {
  unsigned int uiTargetIndex;
  float fHeading;
};
class VatsMenuObj {
  char pad0[0x220];
public:
  BSTArray<NiPointer<TESObjectREFR> > TargetsA;
  BSTArray<TargetHeading> TargetsByHeadingA;
  char pad1[0x1230 - 0x250];
  unsigned int uiHeadingTargetIndex;
private:
  bool MousePickTarget();
  void SelectTarget(unsigned int auiTargetIndex);
};
}
struct CursorState {
  char pad[0x24];
  int iCursorPosX, iCursorPosY;
};
struct WorldCameraState {
  char pad[0x140];
  NiCamera *pCamera;
};
extern WorldCameraState *Main_spWorldRoot;
extern CursorState *BSTSingletonSDMBase_pinstanceS_MenuCursor;
extern unsigned int BSGraphics_gState_uiBackBufferWidth, BSGraphics_gState_uiBackBufferHeight;
using namespace VATSMenuPrivate;
// src: PC_PDB_2019 0x140bdb8b0
bool VatsMenuObj::MousePickTarget() {
  NiCamera *camera = Main_spWorldRoot->pCamera;
  NiPoint3 dir, origin;
  camera->WindowPointToRay(BSTSingletonSDMBase_pinstanceS_MenuCursor->iCursorPosX, BSTSingletonSDMBase_pinstanceS_MenuCursor->iCursorPosY, origin, dir,
                           (float)BSGraphics_gState_uiBackBufferWidth, (float)BSGraphics_gState_uiBackBufferHeight);
  dir.Unitize();
  float bestZ = 3.402823466e+38f;
  unsigned int bestIndex = (unsigned int)-1;
  for (unsigned int i = 0; i < TargetsA.size; ++i) {
    NiAVObject *p3D = TargetsA[TargetsByHeadingA[i].uiTargetIndex]->GetCurrent3D();
    float pickLength = 10000.0f;
    if (Projectile::PickSceneGraph(p3D, origin, dir, pickLength, false)) {
      float screenZ, screenX, screenY;
      camera->WorldPtToScreenPt3(p3D->world.translate, screenX, screenY, screenZ, 1e-5f);
      if (screenZ < bestZ) {
        bestZ = screenZ;
        bestIndex = i;
      }
    }
  }
  if (bestIndex != (unsigned int)-1 && bestIndex != uiHeadingTargetIndex) {
    SelectTarget(bestIndex);
    return true;
  }
  return false;
}
}   // namespace ns_VATSMenuPrivate_VatsMenuObj_MousePickTarget

// @f4 0x140bdbab0  game/interface/menus/VATSMenu.cpp:2965
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
namespace ns_VATSMenuPrivate_VatsMenuObj_MousePickLimb {
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS



namespace VATSMenuPrivate {
struct PartInfo {
  const BGSBodyPart *pPart;
  NiPointer<NiAVObject> spPartObj;
  char selectionData[0x28];
};

struct PartStorage {
  unsigned capacity;
  union {
    PartInfo *heap;
    char buffer[16 * sizeof(PartInfo)];
  };
  PartInfo *data() {
    return (capacity & 0x80000000u) ? reinterpret_cast<PartInfo *>(buffer) : heap;
  }
};
struct PartArray : PartStorage, BSTArrayBase {
  PartInfo &operator[](unsigned i) { return data()[i]; }
};

class VatsMenuObj {
  void MousePickLimb(const CursorMoveEvent *apEvent);
public:
  void SelectPart(unsigned int auiPartIndex);
private:
  char state[0x310];
  PartArray TargetBodyPartsA;
  char selection[0x1234 - 0x6a0];
  unsigned uiSelectedPartIndex, eStateIndex;
};
}

struct SceneView {
  char scene[0x140];
  NiCamera *camera;
};
extern SceneView *Main_spWorldRoot;
extern unsigned BSGraphics_gState_uiBackBufferWidth, BSGraphics_gState_uiBackBufferHeight;
extern int BSGraphics_gState_uiScreenWidth, BSGraphics_gState_uiScreenHeight;
extern SettingT<INISettingCollection> uVATSMouseLimbPickEdgeSwitch;
extern SettingT<INISettingCollection> fVATSMouseLimbPickMinimumPrecision;
extern float VatsEffectControl_ScreenEffects_fBurstState, VatsEffectControl_ScreenEffects_fBurstFadeRate, fVatsEffectBurstIntensity_uValue_str, fVatsEffectBurstFadeRate_uValue_str;

// src: PC_PDB_2019 0x140bdbab0
void VATSMenuPrivate::VatsMenuObj::MousePickLimb(const CursorMoveEvent *apEvent) {
  if (!apEvent)
    return;
  if (eStateIndex != 3 || TargetBodyPartsA.size <= 0)
    return;
  int x = apEvent->iCursorPosX, y = apEvent->iCursorPosY;
  int width = BSGraphics_gState_uiScreenWidth, height = BSGraphics_gState_uiScreenHeight;
  NiCamera *camera = Main_spWorldRoot->camera;
  NiPoint3 dir, origin;
  camera->WindowPointToRay(x, y, origin, dir,
                           static_cast<float>(BSGraphics_gState_uiBackBufferWidth),
                           static_cast<float>(BSGraphics_gState_uiBackBufferHeight));
  float best = -FLT_MAX;
  unsigned selected = ~0u;
  for (unsigned i = 0; i < TargetBodyPartsA.size; ++i) {
    const int topEdge = static_cast<int>(uVATSMouseLimbPickEdgeSwitch.uValue.u);
    NiAVObject *node = TargetBodyPartsA[i].spPartObj;
    if (!node)
      continue;
    NiPoint3 worldTrans = node->m_kWorld.m_Translate;
    if (y < topEdge) {
      float screenX, screenY, screenZ;
      camera->WorldPtToScreenPt3(worldTrans, screenX, screenY, screenZ, 0.00001f);
      if (screenY > 1.0f) {
        selected = i;
        break;
      }
    } else if (y >= height - static_cast<int>(uVATSMouseLimbPickEdgeSwitch.uValue.u)) {
      float screenX, screenY, screenZ;
      camera->WorldPtToScreenPt3(worldTrans, screenX, screenY, screenZ, 0.00001f);
      if (screenY < 0.0f) {
        selected = i;
        break;
      }
    } else if (x < static_cast<int>(uVATSMouseLimbPickEdgeSwitch.uValue.u)) {
      float screenX, screenY, screenZ;
      camera->WorldPtToScreenPt3(worldTrans, screenX, screenY, screenZ, 0.00001f);
      if (screenX < 0.0f) {
        selected = i;
        break;
      }
    } else if (x >= width - static_cast<int>(uVATSMouseLimbPickEdgeSwitch.uValue.u)) {
      float screenX, screenY, screenZ;
      camera->WorldPtToScreenPt3(worldTrans, screenX, screenY, screenZ, 0.00001f);
      if (screenX > 1.0f) {
        selected = i;
        break;
      }
    } else {
      worldTrans -= origin;
      worldTrans.Unitize();
      float alignment = dir.Dot(worldTrans);
      if (alignment > fVATSMouseLimbPickMinimumPrecision.Float() && alignment > best) {
        best = alignment;
        selected = i;
      }
    }
  }
  if (selected != ~0u && selected != uiSelectedPartIndex) {
    SelectPart(selected);
    VatsEffectControl_ScreenEffects_fBurstState = fVatsEffectBurstIntensity_uValue_str;
    VatsEffectControl_ScreenEffects_fBurstFadeRate = fVatsEffectBurstFadeRate_uValue_str;
  }
}
}   // namespace ns_VATSMenuPrivate_VatsMenuObj_MousePickLimb
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")

// @f4 0x140bde7b0  game/interface/menus/VATSMenu.cpp:1838
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
namespace ns_VATSMenu_lambda_3cc52c5b_operator_call {
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS

namespace VATSMenuPrivate
{
class VatsMenuObj
{
  public:
    unsigned char menuState[0x120];
    unsigned char Camera[0xc0];
    unsigned char SavedCameraState[0x40];
    BSTArray<NiPointer<TESObjectREFR>, BSTArrayHeapAllocator> TargetsA;

    TESObjectREFR* GetTarget(unsigned index) const
    {
        return static_cast<const NiPointer<TESObjectREFR>*>(TargetsA.data)[index];
    }
};

struct lambda_3cc52c5bc63062d21b6b33555d838b96
{
    int operator()(unsigned auiIndex1, unsigned auiIndex2) const;
    VatsMenuObj* pThis;
    NiPoint3* pcamPos;
    NiPoint3* pcamVec;
};
}

extern SettingT<INISettingCollection> fVATSInitialTargetAngleWeight;
extern Actor* pPlayer_2;
extern bool Actor_GetHostileToActor(Actor* self, Actor* apActor);

static inline __m128 cameraPosition(const NiPoint3& point)
{
    // The fourth lane is padding in an aligned position.
    NiPoint4 pos;
    pos.v.x = point.x;
    pos.v.y = point.y;
    pos.v.z = point.z;
    return _mm_load_ps(pos.m_pt);
}

static inline Actor* asActor(TESObjectREFR* ref)
{
    return ref->cFormType == 0x41 ? static_cast<Actor*>(ref) : 0;
}

static inline float viewAngle(float cosine)
{
    if (cosine > -1.0f)
        return cosine < 1.0f ? acosf(cosine) : 0.0f;
    return 3.14159265358979323846f;
}

// src: PC_PDB_2019 0x140bde7b0
int VATSMenuPrivate::lambda_3cc52c5bc63062d21b6b33555d838b96::operator()(unsigned auiIndex1,
                                                                         unsigned auiIndex2) const
{
    Actor* a = asActor(pThis->GetTarget(auiIndex1));
    Actor* b = asActor(pThis->GetTarget(auiIndex2));
    int priorityA = a && !Actor_GetHostileToActor(a, pPlayer_2) ? 1 : 0;
    int priorityB = b && !Actor_GetHostileToActor(b, pPlayer_2) ? 1 : 0;
    int difference = priorityA - priorityB;
    if (!difference)
    {
        NiPoint3 deltaA = pThis->GetTarget(auiIndex1)->data.Location - NiPoint3A(cameraPosition(*pcamPos));
        const TESObjectREFR* targetB = pThis->GetTarget(auiIndex2);
        const NiPoint3& directionA = *pcamVec;
        const __m128 origin = cameraPosition(*pcamPos);
        // Location starts on a 16-byte boundary. The fourth lane is padding.
        const NiPoint4 posB = reinterpret_cast<const NiPoint4&>(targetB->data.Location);
        NiPoint3 deltaB = NiPoint3A(_mm_sub_ps(_mm_load_ps(posB.m_pt), origin));
        float forwardA = deltaA.Dot(directionA);
        float forwardB = deltaB.Dot(*pcamVec);
        if (forwardA < 0.0f && forwardB >= 0.0f)
            return 1;
        if (forwardB < 0.0f && forwardA >= 0.0f)
            return -1;

        float lengthA = deltaA.Length();
        float lengthB = deltaB.Length();
        float angleA = lengthA > 0.0f ? viewAngle(forwardA / lengthA) : 3.14159265358979323846f;
        float angleB = lengthB > 0.0f ? viewAngle(forwardB / lengthB) : 3.14159265358979323846f;
        float cost = (fVATSInitialTargetAngleWeight.Float() * angleA + 1.0f) * lengthA -
                     (fVATSInitialTargetAngleWeight.Float() * angleB + 1.0f) * lengthB;
        if (cost < 0.0f)
            return -1;
        return cost > 0.0f ? 1 : 0;
    }
    return difference;
}
}   // namespace ns_VATSMenu_lambda_3cc52c5b_operator_call
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")

// @f4 0x140bded20  game/interface/menus/VATSMenu.cpp:2119
namespace ns_VATSMenuPrivate_TargetHeadingComparator {
namespace VATSMenuPrivate {
struct TargetHeading
{
    uint32_t unk00;
    float heading;      // 0x04
};
}

// Sort comparison of the V.A.T.S. targets: smallest heading first.
int VATSMenuPrivate_TargetHeadingComparator(const VATSMenuPrivate::TargetHeading& arTarget1, const VATSMenuPrivate::TargetHeading& arTarget2)
{
    int order = 0;
    if (arTarget1.heading < arTarget2.heading)
        order = -1;
    else if (arTarget1.heading > arTarget2.heading)
        order = 1;
    return order;
}
}   // namespace ns_VATSMenuPrivate_TargetHeadingComparator

// @f4 0x140be37c0  game/interface/menus/VATSMenu.cpp:865
namespace ns_VATSMenuPrivate_ActionInfo_ctor_ActionPoints {
float BSRandom_Float0To1();

struct NiPointerTESObjectREFR {
    void* m_pObject;
};

struct NiPointerNiAVObject {
    void* m_pObject;
};

namespace VATSMenuPrivate {
struct PartInfo {
    const void* pPart;
    NiPointerNiAVObject spPartObj;
    uint8_t pad16[28];
    unsigned int fChanceToHit;
};

struct ActionInfo {
    NiPointerTESObjectREFR spTarget;
    const void* pPart;
    NiPointerNiAVObject spAimObj;
    int eAction;
    unsigned int uiNumRoundsToFire;
    unsigned int uiLoadedAmmoCount;
    float fActionPointCost;
    unsigned int fChanceToHit;
    float fDamageMult;
    bool bAttackSuccess;
    bool bCritical;

    ActionInfo(int aeAction, NiPointerTESObjectREFR const& aspTarget, PartInfo const& arTargetPart, unsigned int auiNumRoundsToFire, unsigned int auiLoadedAmmoCount, float afCost);
};
}

// src: PC_PDB_2019 0x140be37c0
VATSMenuPrivate::ActionInfo::ActionInfo(int aeAction, NiPointerTESObjectREFR const& aspTarget, VATSMenuPrivate::PartInfo const& arTargetPart, unsigned int auiNumRoundsToFire, unsigned int auiLoadedAmmoCount, float afCost)
{
    void* target = aspTarget.m_pObject;
    spTarget.m_pObject = target;
    target = aspTarget.m_pObject;
    if (target != nullptr) {
        _InterlockedIncrement((long*)((uint8_t*)target + 0x28));
    }
    spTarget.m_pObject = target;

    pPart = arTargetPart.pPart;

    void* aim = arTargetPart.spPartObj.m_pObject;
    spAimObj.m_pObject = aim;
    aim = arTargetPart.spPartObj.m_pObject;
    if (aim != nullptr) {
        _InterlockedIncrement((long*)((uint8_t*)aim + 0x8));
    }
    spAimObj.m_pObject = aim;

    eAction = aeAction;
    uiNumRoundsToFire = auiNumRoundsToFire;
    uiLoadedAmmoCount = auiLoadedAmmoCount;
    fActionPointCost = afCost;
    fChanceToHit = arTargetPart.fChanceToHit;
    fDamageMult = 1.0f;
    bCritical = false;

    float chance = *((float*)&fChanceToHit);
    if (chance > 0.0f) {
        float roll = BSRandom_Float0To1();
        if (roll <= chance) {
            bAttackSuccess = true;
            return;
        }
    }
    bAttackSuccess = false;
}
}   // namespace ns_VATSMenuPrivate_ActionInfo_ctor_ActionPoints
