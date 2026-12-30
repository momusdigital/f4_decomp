#include "Setting.h"
#include "enums/WARNING_TYPES.h"

class BSTimer;
class IMessageBoxCallback;
class MessageMenuManager;

extern void BSTimer_Disable(BSTimer *self);
extern void BSTimer_Enable(BSTimer *self);
extern void * operator_new(unsigned __int64 aSize);
extern void MessageMenuManager_Create(MessageMenuManager *self, char const * apHeaderText, char const * apBodyText, IMessageBoxCallback * apCallback, int aWarningContext, char const * apBtn1, char const * apBtn2, char const * apBtn3, char const * apBtn4, bool aEnsureUnique);

extern "C" __declspec(dllimport) int __stdcall MessageBoxA(struct HWND__ *hWnd, const char *lpText, const char *lpCaption, unsigned int uType);

extern bool bBlockMessageBoxes_uValue_str;
extern bool bonlyOnce_Main;
extern void *BSTSingletonSDMBase_pinstanceS_BSInputDeviceManager;
extern bool BSGraphics_gRenderer_Data_bInitialized;
extern bool BSGraphics_gRenderer_Data_bAppFullScreen;
extern MessageMenuManager *BSTSingletonSDMBase_pinstanceS_MessageMenuManager;
extern const char str_empty[];
extern BSTimer appTimer;
extern const void *MessageMenuCallback_vftable[];
extern SettingT<GameSettingCollection> pYesText;
extern SettingT<GameSettingCollection> pNoText;
extern SettingT<GameSettingCollection> pYesToAllText;

struct MessageMenuCallback {
    const void *const *vtable;
    int iButton;
};

static __forceinline IMessageBoxCallback *NewMessageMenuCallback()
{
    MessageMenuCallback *pCallback = (MessageMenuCallback *)operator_new(sizeof(MessageMenuCallback));
    if (pCallback) {
        pCallback->vtable = MessageMenuCallback_vftable;
        pCallback->iButton = 0;
    }
    return (IMessageBoxCallback *)pCallback;
}

static __forceinline char GetAutoResult(unsigned int aiType)
{
    char cType = aiType & 0xF;
    switch (cType) {
    case 2:
        return 5;
    default:
        return 6;
    }
}

// src: PC_PDB_2019 0x140d40a40
int MessageBoxA(const char *apText, const char *apCaption, unsigned int aiType)
{
    int iResult = 1;
    if (bBlockMessageBoxes_uValue_str)
        return GetAutoResult(aiType);
    BSTimer_Disable(&appTimer);
    char cType = aiType & 0xF;
    if (bonlyOnce_Main && BSTSingletonSDMBase_pinstanceS_BSInputDeviceManager) {
        bonlyOnce_Main = false;
        const char *pBtn1 = 0;
        const char *pBtn2 = 0;
        const char *pBtn3 = 0;
        switch (cType) {
        case 3:
            pBtn3 = pYesToAllText.uValue.str;
        case 4:
            pBtn1 = pYesText.uValue.str;
            pBtn2 = pNoText.uValue.str;
        }
        if (cType != 0 && cType != 2) {
            MessageMenuManager_Create(BSTSingletonSDMBase_pinstanceS_MessageMenuManager, str_empty, apText, NewMessageMenuCallback(), WARN_DEFAULT, pBtn1, pBtn2, pBtn3, 0, false);
        } else if (BSGraphics_gRenderer_Data_bInitialized && BSGraphics_gRenderer_Data_bAppFullScreen) {
            switch (cType) {
            case 2:
                iResult = 5;
                break;
            case 3:
            case 4:
                iResult = 6;
                break;
            }
        } else {
            iResult = ::MessageBoxA(0, apText, apCaption, aiType);
        }
        bonlyOnce_Main = true;
    } else if (!BSGraphics_gRenderer_Data_bInitialized || !BSGraphics_gRenderer_Data_bAppFullScreen) {
        iResult = ::MessageBoxA(0, apText, apCaption, aiType);
    }
    BSTimer_Enable(&appTimer);
    return iResult;
}
