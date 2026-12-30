// Functions of game/interface/menus/DialogueMenu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "enums/bnet_EventLogType.h"

// @f4 0x14126b7c0  game/interface/menus/DialogueMenu.cpp:387
class BSFixedString
{
public:
    bool operator==(const BSFixedString& o) const { return data == o.data; }
    const char* data;
};

namespace UserEvents {
const BSFixedString& QPrimaryAttack();
const BSFixedString& QMultiActivateA();
const BSFixedString& QMultiActivateB();
const BSFixedString& QMultiActivateX();
const BSFixedString& QMultiActivateY();
}

enum DIALOGUE_SUBTYPE { DS_PLACEHOLDER = 0 };

class ButtonEvent
{
public:
    virtual void v0();
    virtual void HasIDCode();
    virtual const BSFixedString& QUserEvent() const;    // 0x10

    char pad08[0x24 - 0x8];
    uint32_t eventType;         // 0x24
    BSFixedString userEvent;    // 0x28
    char pad30[8];
    float fValue;               // 0x38
    float fHeldDownSecs;        // 0x3c
};

class MenuTopicManager
{
public:
    void TryToInterruptDialogueLine(DIALOGUE_SUBTYPE aSubtype);

    char pad00[0x55];
    bool flag55;
};

extern MenuTopicManager* BSTSingletonSDMBase_pinstanceS_MenuTopicManager;

class IMenu
{
public:
    virtual void v0(); virtual void Call(); virtual void MapCodeObjectFunctions(); virtual void ProcessMessage();
    virtual void AdvanceMovie(); virtual void PreDisplay(); virtual void PostDisplay(); virtual void PassesRenderConditionText();
    virtual void HandleEvent(const ButtonEvent* apEvent);   // 0x40
};

class GameMenuBase : public IMenu
{
};

class DialogueMenu : public GameMenuBase
{
public:
    virtual void HandleEvent(const ButtonEvent* apEvent);

    char pad[0x154 - sizeof(IMenu)];
    bool buttonsShown;
};

// src: PC_PDB_2019 0x14126b7c0
void DialogueMenu::HandleEvent(const ButtonEvent* apEvent)
{
    IMenu::HandleEvent(apEvent);
    if (apEvent->eventType != bnet::EventLogType::UserLogin && apEvent->fValue == 0.0f && apEvent->fHeldDownSecs >= 0.0f && buttonsShown && !BSTSingletonSDMBase_pinstanceS_MenuTopicManager->flag55)
    {
        if (apEvent->userEvent == UserEvents::QPrimaryAttack() || apEvent->QUserEvent() == UserEvents::QMultiActivateA())
            BSTSingletonSDMBase_pinstanceS_MenuTopicManager->TryToInterruptDialogueLine((DIALOGUE_SUBTYPE)0x71);
        else if (apEvent->QUserEvent() == UserEvents::QMultiActivateB())
            BSTSingletonSDMBase_pinstanceS_MenuTopicManager->TryToInterruptDialogueLine((DIALOGUE_SUBTYPE)0x72);
        else if (apEvent->QUserEvent() == UserEvents::QMultiActivateX())
            BSTSingletonSDMBase_pinstanceS_MenuTopicManager->TryToInterruptDialogueLine((DIALOGUE_SUBTYPE)0x73);
        else if (apEvent->QUserEvent() == UserEvents::QMultiActivateY())
            BSTSingletonSDMBase_pinstanceS_MenuTopicManager->TryToInterruptDialogueLine((DIALOGUE_SUBTYPE)0x74);
    }
}
