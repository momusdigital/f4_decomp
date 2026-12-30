#include "f4_common.h"
#include "Setting.h"
#include <stdarg.h>
#include "types/BSTimer.h"

// src: Windows SDK (winuser.h)
extern "C" __declspec(dllimport) int __stdcall MessageBoxA(void* hWnd, const char* lpText, const char* lpCaption, unsigned int uType);

// src: PC_PDB_2019 (class name)
class IMessageBoxCallback;
// src: PC_PDB_2019 (enum name)
enum WARNING_TYPES { WARNING_NONE = 0 };
// Shows the game's own message boxes.  src: PC_PDB_2019 (class name)
class MessageMenuManager {
public:
    // src: PC_PDB_2019 (bound name); parameter names src: reasoned
    void Create(const char* apTitle, const char* apBody, IMessageBoxCallback* apCallback, WARNING_TYPES aeWarning,
                const char* apButton1, const char* apButton2, const char* apButton3, const char* apButton4, bool abFlag);
};

// src: PC_PDB_2019 (data names)
extern SettingT<GameSettingCollection> sYes;
extern SettingT<GameSettingCollection> sNo;
extern SettingT<GameSettingCollection> pYesToAllText;
// The game clock.  src: reasoned
extern BSTimer appTimer;
// The message menu manager.  src: reasoned
extern MessageMenuManager* BSTSingletonSDMBase_pinstanceS_MessageMenuManager;
// Whether the game's message menu may be used (false while one is being made).  src: reasoned
extern bool bonlyOnce_BGSMessageBox;
// Set to hide Windows message boxes.  src: reasoned
extern bool BSGraphics_bFullScreen_uValue_str;
// The interface; the game's message menu needs it.  src: reasoned
extern void* BSTSingletonSDMBase_pinstanceS_BSInputDeviceManager;

// src: PC_PDB_2019 (namespace name)
namespace BGSMessageBox {
    // src: PC_PDB_2019 (bound name)
    int BGSMessageBox(unsigned int uiType, const char* apText, const char* apCaption, ...);
}

int BGSMessageBox::BGSMessageBox(unsigned int uiType, const char* apText, const char* apCaption, ...)
{
    int iResult = 1;
    va_list varArgs;
    va_start(varArgs, apCaption);
    appTimer.Disable();
    char cType = uiType & 0xf;
    if (bonlyOnce_BGSMessageBox && BSTSingletonSDMBase_pinstanceS_BSInputDeviceManager) {
        bonlyOnce_BGSMessageBox = false;
        const char* pButton1 = 0;
        const char* pButton2 = 0;
        const char* pButton3 = 0;
        switch (cType) {
        case 3:
            pButton3 = pYesToAllText.uValue.str;
        case 4:
            pButton1 = sYes.uValue.str;
            pButton2 = sNo.uValue.str;
            break;
        }
        if (cType != 0 && cType != 2) {
            BSTSingletonSDMBase_pinstanceS_MessageMenuManager->Create("", apText, 0, WARNING_NONE, pButton1, pButton2, pButton3, 0, false);
        } else if (!BSGraphics_bFullScreen_uValue_str) {
            iResult = MessageBoxA(0, apText, apCaption, uiType);
        }
        bonlyOnce_BGSMessageBox = true;
    } else if (!BSGraphics_bFullScreen_uValue_str) {
        iResult = MessageBoxA(0, apText, apCaption, uiType);
    }
    appTimer.Enable();
    va_end(varArgs);
    return iResult;
}
