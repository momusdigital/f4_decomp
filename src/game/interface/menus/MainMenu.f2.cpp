// Functions of game/interface/menus/MainMenu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "shared/SWFToCodeFunctionHandler.h"

// @f4 0x1412a1b20  game/interface/menus/MainMenu.cpp:2397
class BSFixedString {
public:
    bool operator==(const BSFixedString& other) const { return data == other.data; }

private:
    const char* data;
};

class InputEvent {
public:
    virtual ~InputEvent();
    virtual bool HasIDCode() const;
    virtual const BSFixedString& QUserEvent() const;

    enum HandledState { kHandled = 2 };
    void SetHandled() const { handled = kHandled; }

private:
    unsigned char eventState[0x1C];
    mutable HandledState handled;
};

class ButtonEvent : public InputEvent {
public:
    bool IsUp() const { return value == 0.0f && heldDownSecs >= 0.0f; }

private:
    unsigned char idState[0x10];
    float value;
    float heldDownSecs;
};

namespace UserEvents {
const BSFixedString& QAccept();
}

namespace UIUtils {
void PlayMenuSound_PreESM(const char* sound, unsigned int context);
}

class BinkMovieQueue {
public:
    void Clear();
};

extern BinkMovieQueue* pMoviePlayer;
extern const char* sMenuStartSoundFile_uValue_str;
extern unsigned int uMenuPreESMAttenmB_uValue_str;

class BSSystemUtility {
public:
    static BSSystemUtility& QInstance();
    bool IsUserEngaged() const { return userEngaged; }

private:
    unsigned char systemState[0xE4];
    bool userEngaged;
};

class BSInputEventUser {
public:
    virtual ~BSInputEventUser();
    virtual void HandleEvent(const ButtonEvent* event);

private:
    bool inputEnabled;
};


class IMenu : public SWFToCodeFunctionHandler, public BSInputEventUser {
public:
    void HandleEvent(const ButtonEvent* event) override;
    void RefreshPlatform();

protected:
    enum MenuFlag { kInputEnabled = 0x400 };
    unsigned char menuState[0x38];
    unsigned int menuFlags;
};

class MainMenu : public IMenu {
public:
    void HandleEvent(const ButtonEvent* event) override;
    void ShowLoading(bool showSpinner);

private:
    void InvokeSetAllowSkip(bool allowSkip, bool showEngagementPrompt);
    void RefreshUser();

    bool CanHandleMenuInput() {
        struct VTable {
            void* precedingMethods[22];
            bool (*CanHandleMenuInput)(MainMenu* menu);
        };
        return (*reinterpret_cast<const VTable* const*>(this))->CanHandleMenuInput(this);
    }

    unsigned char mainMenuState[0x219];
    bool introFinished;
    bool allowSkip;
    bool acceptEngagement;
    bool pendingEngagement;
    bool engagementPrompt;
};

// src: PC_PDB_2019 0x1412a1b20
void MainMenu::HandleEvent(const ButtonEvent* apEvent) {
    if (BSSystemUtility::QInstance().IsUserEngaged()) {
        if (CanHandleMenuInput()) {
            return IMenu::HandleEvent(apEvent);
        }
    } else if (apEvent->IsUp() && allowSkip) {
        if (!introFinished) {
            pMoviePlayer->Clear();
        } else {
            UIUtils::PlayMenuSound_PreESM(sMenuStartSoundFile_uValue_str, uMenuPreESMAttenmB_uValue_str);
            InvokeSetAllowSkip(allowSkip, false);
            ShowLoading(false);
            menuFlags |= kInputEnabled;
            RefreshPlatform();
            RefreshUser();
            const BSFixedString& accept = UserEvents::QAccept();
            if (apEvent->QUserEvent() == accept && engagementPrompt) {
                acceptEngagement = true;
            }
        }
    }
    apEvent->SetHandled();
}
