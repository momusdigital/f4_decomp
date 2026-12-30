#include "f4_common.h"
#include "Actor.h"
#include "BSFixedString.h"
#include "BSTArray_inst.h"
#include "BSTEventSink.h"
#include "NiPointer_NiTexture.h"

#include <memory>
#include <type_traits>
#include "types/HUDModeType.h"
#include "types/UserEventEnabledEvent.h"

// src: modding community
enum UI_MESSAGE_TYPE
{
    UIMT_UPDATE = 0,
    UIMT_SHOW = 1,
    UIMT_RESHOW = 2,
    UIMT_HIDE = 3,
    UIMT_SCALEFORM_EVENT = 5
};

// src: modding community
enum UI_MESSAGE_RESULTS
{
    UIMR_HANDLED,
    UIMR_IGNORE,
    UIMR_PASS_ON
};

class IUIMessageData;

// src: PC_PDB_2019 0x141278e40, PDB 1.10.155 for QData
class UIMessage
{
public:
    virtual ~UIMessage();
    virtual IUIMessageData* QData();
    virtual const IUIMessageData* QData() const;

    // src: reasoned name for the destination menu comparison
    bool IsForMenu(const BSFixedString& menu) const
    {
        return Menu.pData == menu.pData;
    }

    BSFixedString Menu;
    UI_MESSAGE_TYPE eType;
};

// src: PDB 1.10.155
class IUIMessageData : public UIMessage
{
};

// src: PDB 1.10.155
enum HUDDataClass
{
    HUD_DATA = 1
};

// src: PDB 1.10.155
class HUDDataBase : public IUIMessageData
{
public:
    BSFixedString MessageType;
    HUDDataClass eClassType;
};

// src: PC_PDB_2019 0x1412790b0
class HUDData : public HUDDataBase
{
};

namespace InterfaceStrings
{
    // src: PC_PDB_2019 0x14204b4f0
    const BSFixedString& QHUDMenu();
}

// src: PC_PDB_2019 0x140eb5ce0
class PlayerCharacter
{
public:
    Actor* GetActorDoingPlayerCommand();
};

// src: PC_PDB_2019 0x145aa4388
template <>
class NiPointer<PlayerCharacter>
{
public:
    PlayerCharacter* m_pObject;
};

extern NiPointer<PlayerCharacter> pPlayer; // src: PC_PDB_2019 0x145aa4388
void Actor_SetCommandState(Actor* actor, bool enabled, bool locked); // src: PC_PDB_2019, Actor::SetCommandState

// src: PDB 1.10.155
class HUDComponentBase
{
public:
    virtual ~HUDComponentBase();
    virtual void UpdateDisplayObject();
    virtual bool ProcessHUDMessage(const HUDDataBase& data);
};

// src: PC_PDB_2019 0x141282cd0, allocator size and inline storage from its element type
template <>
class BSTSmallArrayHeapAllocator<256>
{
protected:
    unsigned int capacity : 31;
    unsigned int usingInlineStorage : 1;
    union
    {
        std::aligned_storage<256, 8>::type inlineStorage;
        void* heapStorage;
    } storage;

    void* QBuffer()
    {
        return usingInlineStorage ? &storage.inlineStorage : storage.heapStorage;
    }
};

typedef std::unique_ptr<HUDComponentBase> HUDComponentPtr; // src: PC_PDB_2019 0x141278e40

// src: PC_PDB_2019, BSTArray::RemoveAt iterator type
template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* element) : element(element) {}

    bool operator!=(const BSTArrayIterator& other) const
    {
        return element != other.element;
    }

    T& operator*() const
    {
        return *element;
    }

    BSTArrayIterator& operator++()
    {
        ++element;
        return *this;
    }

private:
    T* element;
};

// src: PC_PDB_2019 0x141278e40
template <>
class BSTSmallArray<HUDComponentPtr, 32> : public BSTArray<HUDComponentPtr, BSTSmallArrayHeapAllocator<256>>
{
public:
    BSTArrayIterator<HUDComponentPtr> begin()
    {
        if (!size)
            return nullptr;
        return static_cast<HUDComponentPtr*>(QBuffer());
    }

    BSTArrayIterator<HUDComponentPtr> end()
    {
        return size ? static_cast<HUDComponentPtr*>(QBuffer()) + size : nullptr;
    }
};

// src: PC_PDB_2019 0x14210ee50
class IMenu
{
public:
    virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage& arMessage);
};

// src: PC_PDB_2019 0x141278e40, size of the primary base subobject
class GameMenuBase : public IMenu
{
    std::aligned_storage<224 - sizeof(IMenu), 8>::type menuBaseData;
};

class RequestHUDModesEvent;

// src: PC_PDB_2019 0x141278e40
class HUDMenu : public GameMenuBase,
                public BSTEventSink<UserEventEnabledEvent>,
                public BSTEventSink<RequestHUDModesEvent>
{
protected:
    virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage& arMessage);

private:
    bool OnHUDMessage(const HUDData& data); // src: PC_PDB_2019 0x1412790b0

    // src: PDB 1.10.155
    enum ShowMenuState
    {
        SMS_CONSTRUCTED,
        SMS_SHOWN,
        SMS_HIDDEN,
        SMS_RESHOW_ON_DESTRUCTOR
    };

    BSTSmallArray<HUDComponentPtr, 32> HUDObjectsA;
    BSTArray<HUDModeType, BSTArrayHeapAllocator> HUDModesA;
    ShowMenuState eHUDShowMenuState;
};

// src: PC_PDB_2019 0x141278e40
UI_MESSAGE_RESULTS HUDMenu::ProcessMessage(UIMessage& arMessage)
{
    UI_MESSAGE_RESULTS result = UIMR_PASS_ON;

    // Q14: Keep the menu test separate from the payload lookup.
    const bool& targetsHUD = arMessage.IsForMenu(InterfaceStrings::QHUDMenu());
    const HUDDataBase* hudData = targetsHUD && arMessage.QData()
                                 ? static_cast<const HUDDataBase*>(arMessage.QData())
                                 : nullptr;

    switch (arMessage.eType)
    {
    case UIMT_UPDATE:
        if (hudData)
        {
            if (hudData->eClassType == HUD_DATA && OnHUDMessage(static_cast<const HUDData&>(*hudData)))
                return result;

            for (const auto& component : HUDObjectsA)
            {
                if (component->ProcessHUDMessage(*hudData))
                    break;
            }
        }
        break;

    case UIMT_RESHOW:
        // Q14: Keep the two show dispatches distinct.
        goto showMenu;
    case UIMT_SHOW:
    showMenu:
        switch (eHUDShowMenuState)
        {
        case SMS_CONSTRUCTED:
            eHUDShowMenuState = SMS_SHOWN;
            result = UIMR_HANDLED;
            break;
        case SMS_SHOWN:
            result = UIMR_IGNORE;
            break;
        case SMS_HIDDEN:
            eHUDShowMenuState = SMS_RESHOW_ON_DESTRUCTOR;
            result = UIMR_IGNORE;
            break;
        case SMS_RESHOW_ON_DESTRUCTOR:
            result = UIMR_IGNORE;
            break;
        }
        break;

    case UIMT_HIDE:
        if (Actor* actor = pPlayer.m_pObject->GetActorDoingPlayerCommand())
            Actor_SetCommandState(actor, false, false);

        switch (eHUDShowMenuState)
        {
        case SMS_CONSTRUCTED:
            // Q14: Keep the dispatches for the two hide states distinct.
            goto hideMenu;
        case SMS_SHOWN:
        hideMenu:
            eHUDShowMenuState = SMS_HIDDEN;
            result = UIMR_HANDLED;
            break;
        case SMS_HIDDEN:
            result = UIMR_HANDLED;
            break;
        case SMS_RESHOW_ON_DESTRUCTOR:
            eHUDShowMenuState = SMS_HIDDEN;
            result = UIMR_IGNORE;
            break;
        }
        break;

    case UIMT_SCALEFORM_EVENT:
        break;

    default:
        result = IMenu::ProcessMessage(arMessage);
        break;
    }

    return result;
}
