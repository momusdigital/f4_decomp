#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS
#include "Actor.h"
#include "BSPointerHandle.h"
#include "BSFixedString.h"
#include "BSScaleformExternalTexture.h"
#include "BSTArray_inst.h"
#include "Scaleform_GFx_Value.h"
#include "TESObjectREFR.h"
#include <stdlib.h>
#include "NiPointer.h"
#include "types/GameMenuBase.h"
#include "NiAVObject.h"
#include "types/BGSListForm.h"
#include "shared/BGSLocalizedString.h"
#include "types/TESContainer.h"
#include "enums/MiscStatManager.h"
#include "enums/UI_MESSAGE_TYPE.h"

template <> class NiPointer<TESObjectREFR> {
public:
  TESObjectREFR *m_pObject;
  TESObjectREFR *get() const { return m_pObject; }
  operator bool() const { return m_pObject != 0; }
};
class TESBoundObject : public TESForm {};
class TESFurniture : public TESBoundObject {};
class BGSTerminal : public TESFurniture {};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> RefHandle;

class BGSNote : public TESForm {
public:
  char noteComponents[0xf0 - sizeof(TESForm)];
  BSFixedString ProgramFile;
  unsigned __int64 uiNoteFormID;
  enum NoteType : char { Sound = 1, Program = 2, Terminal = 3 };
  NoteType cType;
};
class PlayerCharacter : public Actor {
public:
  char playerState[0xa40 - sizeof(Actor)];
  BGSNote *pCurrHolotape;
};
class TerminalRunResultsCallback {
public:
  char eventCallback[16];
  unsigned uiMode;
  unsigned __int64 uiTimeout;
};
class TerminalMenu : public GameMenuBase {
public:
  enum Mode { Hacking = 1, Login = 2, Browse = 3, PlayHolotape = 6 };
  Scaleform::GFx::Value gfxMenuElements[6];
  struct ListItem;
  BSTArray<ListItem, BSTArrayHeapAllocator> MenuItemList;
  BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> CulledObjectsA;
  BSTArray<BGSTerminal *, BSTArrayHeapAllocator> HistoryA;
  char LastSelectionMap[48];
  // The event callback is a single pointer and its timeout identifies the concrete callback type.
  TerminalRunResultsCallback *spTerminalRunResultsCallback;
  BSScaleformExternalTexture DisplayImage;
  char hCharScrollLoop[8];
  Mode eMode;
  unsigned __int64 uiSoundMark, uiResponseTextTimeout, uiLoginTextTimeout;
  bool bAutoEjectHolotapeOnExit, CancelPressRegistered, AutoLoadHolotape;
  virtual void AdvanceMovie(float afTimeDelta, unsigned __int64 auiTime);
};

extern void UIUtils_PlayMenuSound_char(char const *apSoundNameA);
extern void HackingGame_Update(unsigned __int64 auiTime);
extern bool TerminalMenu_IsTextAnimating(TerminalMenu *self);
extern void TerminalMenu_SetResponseText(TerminalMenu *self, char const *apText, unsigned int auiHowLongMS);
extern void TerminalMenu_SetMode(TerminalMenu *self, TerminalMenu::Mode aeNewMode);
extern BGSNote *TerminalMenuUtils_GetCurrentHolotape_BSPointerHandle(RefHandle &arhHolotapeOriginalRef, unsigned int &aruiCurrentHolotapeBaseID,
                              unsigned short &arusCurrentHolotapeRefID);
extern BGSTerminal *BGSNote_GetNoteTerminal(BGSNote const *self);
extern BGSTerminal *TerminalMenuUtils_GetTopLevel();
extern int BGSListForm_GetItemIndex(BGSListForm const *self, TESForm const *apForm);
extern void MiscStatManager_SetStat(int aeType, BSFixedString const &astrID, char const *apDisplayName, int aiValue,
                          bool abShowIfZero);
extern void MiscStatManager_SendStatUpdateEvent(BSFixedString const &astrID);
extern BSFixedString const &BGSNote_GetNoteProgram(BGSNote const *self);
extern char const *BSstristr_BGSModelMaterialSwap(char const *apString1, char const *apString2);
extern void HolotapeMenu_ShowHolotapeInTerminal(BSFixedString const &astrHolotapePath);
extern void PlayerCharacter_PlayHolotape(PlayerCharacter *self, BGSNote *apHolotape);
extern void BGSLocalizedString_SetString(BGSLocalizedString *self, char const *apData);
extern void TerminalRunResultsCallback_Run(TerminalRunResultsCallback *self);
extern bool PlayerCharacter_IsHolotapePlaying(PlayerCharacter const *self, BGSNote *apHolotape);
extern bool BGSLocalizedString_GetEquals_char(BGSLocalizedString const *self, char const *apOtherString);
extern void TerminalMenu_PopulateList(TerminalMenu *self);
extern TESContainer *TESFurniture_GetContainer(const TESFurniture *self);
extern bool TerminalMenuUtils_CurrentlyAtTopLevel();
extern void BSUIMessageData_SendUIStringMessage(BSFixedString const &arMenuName, int aeType, BSFixedString const &arFixedString);
extern void BSFixedString_ctor_char(BSFixedString *, const char *);
extern unsigned __int64 appTimer_uiLastTime;
extern const char *sPleaseWaitLogin_uValue_str, *sStopTape_uValue_str, *sPlayTape_uValue_str;
extern BGSTerminal *TerminalMenuUtils_pTerminalObj, *TerminalMenuUtils_pDefaultTerminalObj;
extern BGSListForm *FutureRetroHolotapes_DO_pForm;
extern BSFixedString TESTrackedEvents_strPlayedFutureRetroHolotape, tmButtons, thButtonState;
extern BGSLocalizedString TerminalMenuUtils_holotapeMenuItemHandler;
extern PlayerCharacter *pPlayer_2;
extern NiPointer<TESObjectREFR> TerminalMenuUtils_spTerminalRef;
extern bool TerminalMenuUtils_bHolotapeButtonEnabled;
extern unsigned S34_TerminalMenu;
extern void atexit_TerminalMenu_AdvanceMovie_tmButtons(), atexit_TerminalMenu_AdvanceMovie_thButtonState();
// The tail call forwards the entire 64-bit timestamp, although the base method declares a 32-bit time.
extern void IMenu_AdvanceMovie(GameMenuBase *, float, unsigned __int64);

static __forceinline BGSNote *currentHolotape() {
  RefHandle handle;
  unsigned baseID;
  unsigned short refID;
  return TerminalMenuUtils_GetCurrentHolotape_BSPointerHandle(handle, baseID, refID);
}

static __forceinline BGSTerminal *GetBaseObject(const TESObjectREFR *ref) {
  return static_cast<BGSTerminal *>(ref->data.pObjectReference);
}

static __forceinline BGSTerminal *topLevel() {
  BGSTerminal *top = 0;
  if (TerminalMenuUtils_spTerminalRef)
    top = GetBaseObject(TerminalMenuUtils_spTerminalRef.get());
  else if (TerminalMenuUtils_pDefaultTerminalObj)
    top = TerminalMenuUtils_pDefaultTerminalObj;
  else if (BGSNote *tape = pPlayer_2->pCurrHolotape)
    top = BGSNote_GetNoteTerminal(tape);
  return top;
}

// src: PC_PDB_2019 0x140bc78e0
void TerminalMenu::AdvanceMovie(float afTimeDelta, unsigned __int64 auiTime) {
  if (uiSoundMark && appTimer_uiLastTime > uiSoundMark) {
    UIUtils_PlayMenuSound_char("UITerminalHardDriveA");
    UIUtils_PlayMenuSound_char("UITerminalHardDriveB");
    uiSoundMark = 0;
  }
  if (eMode == Hacking)
    HackingGame_Update(auiTime);
  else if (eMode == Login) {
    if (!uiResponseTextTimeout && !TerminalMenu_IsTextAnimating(this)) {
      if (uiLoginTextTimeout && appTimer_uiLastTime > uiLoginTextTimeout) {
        TerminalMenu_SetResponseText(this, sPleaseWaitLogin_uValue_str, 5000);
        uiLoginTextTimeout = appTimer_uiLastTime + 2000;
      } else if (!uiLoginTextTimeout)
        uiLoginTextTimeout = appTimer_uiLastTime + 100;
    } else if (uiLoginTextTimeout && appTimer_uiLastTime > uiLoginTextTimeout)
      TerminalMenu_SetMode(this, Browse);
  } else if (uiResponseTextTimeout && appTimer_uiLastTime >= uiResponseTextTimeout &&
             (AutoLoadHolotape || !TerminalMenu_IsTextAnimating(this))) {
    TerminalMenu_SetResponseText(this, 0, 5000);
    if (eMode == PlayHolotape) {
      BGSNote *note = currentHolotape();
      if (note)
        switch (note->cType) {
        case BGSNote::Sound:
          PlayerCharacter_PlayHolotape(pPlayer_2, note);
          BGSLocalizedString_SetString(&TerminalMenuUtils_holotapeMenuItemHandler, sStopTape_uValue_str);
          TerminalMenu_SetMode(this, Browse);
          break;
        case BGSNote::Program: {
          if (FutureRetroHolotapes_DO_pForm && BGSListForm_GetItemIndex(FutureRetroHolotapes_DO_pForm, note) >= 0) {
            MiscStatManager_SetStat(MiscStatManager::MST_NOT_SHOWN, TESTrackedEvents_strPlayedFutureRetroHolotape, TESTrackedEvents_strPlayedFutureRetroHolotape.QString(), 1, true);
            MiscStatManager_SendStatUpdateEvent(TESTrackedEvents_strPlayedFutureRetroHolotape);
          }
          const BSFixedString &program = BGSNote_GetNoteProgram(note);
          if (program.pData != BSFixedString::QEmptyString().pData &&
              BSstristr_BGSModelMaterialSwap(program.QString(), ".swf")) {
            HolotapeMenu_ShowHolotapeInTerminal(program);
            TerminalMenuUtils_pTerminalObj = TerminalMenuUtils_GetTopLevel();
          }
          break;
        }
        case BGSNote::Terminal:
          TerminalMenuUtils_pTerminalObj = BGSNote_GetNoteTerminal(note);
          if (!TerminalMenuUtils_pTerminalObj)
            TerminalMenuUtils_pTerminalObj = TerminalMenuUtils_GetTopLevel();
          TerminalMenu_SetMode(this, Browse);
        }
    }
  }
  if (spTerminalRunResultsCallback->uiTimeout && appTimer_uiLastTime >= spTerminalRunResultsCallback->uiTimeout)
    TerminalRunResultsCallback_Run(spTerminalRunResultsCallback);
  if (eMode == Browse && TerminalMenuUtils_pTerminalObj == topLevel()) {
    BGSNote *note = currentHolotape();
    if (note && !PlayerCharacter_IsHolotapePlaying(pPlayer_2, note) && BGSLocalizedString_GetEquals_char(&TerminalMenuUtils_holotapeMenuItemHandler, sStopTape_uValue_str)) {
      BGSLocalizedString_SetString(&TerminalMenuUtils_holotapeMenuItemHandler, sPlayTape_uValue_str);
      TerminalMenu_PopulateList(this);
    }
  }
  bool showButton = TerminalMenuUtils_spTerminalRef && TESFurniture_GetContainer(GetBaseObject(TerminalMenuUtils_spTerminalRef.get())) && eMode == Browse &&
                    TerminalMenuUtils_CurrentlyAtTopLevel() && !TerminalMenu_IsTextAnimating(this);
  if (showButton ^ TerminalMenuUtils_bHolotapeButtonEnabled) {
    if (!(S34_TerminalMenu & 1)) {
      S34_TerminalMenu |= 1;
      BSFixedString_ctor_char(&tmButtons, "TerminalMenuButtons");
      atexit(atexit_TerminalMenu_AdvanceMovie_tmButtons);
    }
    if (!(S34_TerminalMenu & 2)) {
      S34_TerminalMenu |= 2;
      BSFixedString_ctor_char(&thButtonState, "ToggleHolotapeButtonState");
      atexit(atexit_TerminalMenu_AdvanceMovie_thButtonState);
    }
    BSUIMessageData_SendUIStringMessage(tmButtons, UIMT_USER_EVENT, thButtonState);
  }
  IMenu_AdvanceMovie(this, afTimeDelta, auiTime);
}
