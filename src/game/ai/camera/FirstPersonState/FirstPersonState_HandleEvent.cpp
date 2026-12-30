#include "f4_common.h"

// src: PC_PDB_2019 0x141243ea0 -- FirstPersonState::HandleEvent
// Virtual slot 8. Decorated target: ?HandleEvent@FirstPersonState@@UEAAXPEBVButtonEvent@@@Z

inline void* operator new(size_t, void* apWhere) throw() { return apWhere; }
inline void operator delete(void*, void*) throw() {}
extern "C" int atexit(void (*)());

class BSFixedString
{
public:
    BSFixedString(char const* text) throw();
    BSFixedString(BSFixedString const& other) throw();
    ~BSFixedString() throw();

    void* pData;
};

class ButtonEvent
{
public:
    virtual void unk00();
    virtual void HasIDCode();
    virtual BSFixedString const* getName() const;

    uint8_t pAssocMsg[0x1c];
    mutable uint32_t result;
    uint8_t unk28[0x10];
    float fValue;
    float fHeldDownSecs;
};

class PlayerCamera
{
public:
    void Force3rdPerson();
    void Set3rdPerson();
    void SetDialogueCameraAllow1stP(bool allow);
};

class FirstPersonState
{
public:
    virtual void HandleEvent(ButtonEvent const* event) throw();

protected:
    void Set3rdPersonSittingValues();

public:
    uint8_t unk00[0x10];
    PlayerCamera* camera;
    uint8_t unk20[0x63];
    bool povFlag;
};

extern int UserEvents_QZoomOut_local_static_guard;
extern BSFixedString UserEvents_QZoomOut_ZoomOutStr;
extern char str_ZoomOut[];
extern void atexit_UserEvents_QZoomOut_ZoomOutStr();
extern int UserEvents_QTogglePOV_local_static_guard;
extern BSFixedString UserEvents_QTogglePOV_TogglePOVStr;
extern char str_TogglePOV[];
extern void atexit_UserEvents_QTogglePOV_TogglePOVStr();

class TutorialEvent
{
public:
    TutorialEvent(BSFixedString const& eventName) throw() : name(eventName), pAssocMsg(0) {}

    BSFixedString name;
    uint64_t pAssocMsg;
};

template <class T>
class BSTEventSource
{
public:
    void Notify(T const& event);
};

class PlayerControls
{
public:
    uint8_t unk00[0x8b];
    bool Data_bVanityModeEnabled;
};

class PipboyManager
{
public:
    uint8_t unk00[0x1a8];
    uint32_t eLoweringReason;
    uint8_t unk1ac[0x1a];
    bool bPipboyOpening;
    bool bPipboyClosing;
};

class UI
{
public:
    bool GetMenuOpen(BSFixedString const& name);

    uint8_t unk00[0x120];
    BSTEventSource<TutorialEvent> tutorialSource;
};

namespace InterfaceStrings {
    BSFixedString const& QScopeMenu();
}

extern UI* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
extern PlayerCamera* BSTSingletonSDMBase_pinstanceS_PlayerCamera;
extern PlayerControls* BSTSingletonSDMBase_pinstanceS_PlayerControls;
extern PipboyManager* BSTSingletonSDMBase_pinstanceS_PipboyManager;
extern char str_ThirdPersonEntered[];
extern float fTogglePOVDelay_uValue_str;
extern float f1st3rdSwitchDelay_G_uValue_str;

__forceinline static void NotifyThirdPerson(BSFixedString const& name)
{
    TutorialEvent event(name);
    BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer->tutorialSource.Notify(event);
}

// src: PC_PDB_2019 0x141243ea0
void FirstPersonState::HandleEvent(ButtonEvent const* apEvent) throw()
{
    if (0.0f != apEvent->fValue && 0.0f == apEvent->fHeldDownSecs)
    {
        if (!(UserEvents_QZoomOut_local_static_guard & 1))
        {
            UserEvents_QZoomOut_local_static_guard |= 1;
            new (&UserEvents_QZoomOut_ZoomOutStr) BSFixedString(str_ZoomOut);
            atexit(&atexit_UserEvents_QZoomOut_ZoomOutStr);
        }
        if (apEvent->getName()->pData == UserEvents_QZoomOut_ZoomOutStr.pData)
        {
            camera->Force3rdPerson();
            Set3rdPersonSittingValues();
            NotifyThirdPerson(BSFixedString(str_ThirdPersonEntered));
            goto done;
        }
    }

    if (!(UserEvents_QTogglePOV_local_static_guard & 1))
    {
        UserEvents_QTogglePOV_local_static_guard |= 1;
        new (&UserEvents_QTogglePOV_TogglePOVStr) BSFixedString(str_TogglePOV);
        atexit(&atexit_UserEvents_QTogglePOV_TogglePOVStr);
    }
    if (apEvent->getName()->pData != UserEvents_QTogglePOV_TogglePOVStr.pData)
        goto done;

    if (!BSTSingletonSDMBase_pinstanceS_PlayerControls->Data_bVanityModeEnabled)
        goto done;

    if ((0.0f != apEvent->fValue && 0.0f == apEvent->fHeldDownSecs) || !povFlag)
        povFlag = true;
    if (!povFlag)
        goto checkFlag;

    UI* ui = BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
    if (ui->GetMenuOpen(InterfaceStrings::QScopeMenu()))
        goto checkFlag;

    if (BSTSingletonSDMBase_pinstanceS_PipboyManager->bPipboyOpening || BSTSingletonSDMBase_pinstanceS_PipboyManager->bPipboyClosing || BSTSingletonSDMBase_pinstanceS_PipboyManager->eLoweringReason != 0)
        goto checkFlag;

    if (0.0f == apEvent->fValue && fTogglePOVDelay_uValue_str <= apEvent->fHeldDownSecs)
    {
        BSTSingletonSDMBase_pinstanceS_PlayerCamera->SetDialogueCameraAllow1stP(true);
        camera->Set3rdPerson();
    }
    else if (0.0f != apEvent->fValue && f1st3rdSwitchDelay_G_uValue_str <= apEvent->fHeldDownSecs)
    {
        camera->Force3rdPerson();
    }
    else
    {
        goto checkFlag;
    }

    Set3rdPersonSittingValues();
    NotifyThirdPerson(BSFixedString(str_ThirdPersonEntered));

checkFlag:
    if (0.0f == apEvent->fValue && 0.0f <= apEvent->fHeldDownSecs)
        povFlag = false;

done:
    apEvent->result = 2;
}
