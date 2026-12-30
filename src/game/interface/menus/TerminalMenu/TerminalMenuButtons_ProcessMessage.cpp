#include "f4_common.h"
#include "BSFixedString.h"
#include "MemoryManager.h"
#include "Setting.h"
#include "shared/DynamicMemoryManagementPol.h"
#include "TESObjectREFR.h"
#include "types/TESFullName.h"

namespace Scaleform {
namespace GFx {

class Value {
public:
    class ObjectInterface {
    public:
        bool Invoke(void* pdata, Value* presult, const char* name, const Value* pargs, unsigned __int64 nargs, bool isdobj);
        void ObjectRelease(Value* val, void* pobj);
    };

    Value() : pObjectInterface(0), Type(0) {}
    Value(const char* ps) : pObjectInterface(0), Type(6) { mValue.pString = ps; }
    ~Value()
    {
        if (IsManagedValue())
            ReleaseManagedValue();
        Type = 0;
    }

    const Value& operator=(const char* ps)
    {
        SetString(ps);
        return *this;
    }

    bool IsManagedValue() const { return (Type >> 6) & 1; }
    bool IsDisplayObject() const { return (Type & 0x8F) == 0xA; }
    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }
    void SetString(const char* ps)
    {
        if (IsManagedValue())
            ReleaseManagedValue();
        Type = 6;
        mValue.pString = ps;
    }

    bool Invoke(const char* name, Value* presult = 0, const Value* pargs = 0, unsigned __int64 nargs = 0)
    {
        return pObjectInterface->Invoke(mValue.pData, presult, name, pargs, nargs, IsDisplayObject());
    }

    ObjectInterface* pObjectInterface;
    uint32_t Type;
    union {
        void* pData;
        const char* pString;
        bool BValue;
    } mValue;
    unsigned __int64 DataAux;
};

}
}

extern const char str_empty[1];


template <class T, int N, class Policy>
class BSStringT
{
public:
    BSStringT() : pString(0), sLen(0), sMaxLen(0) {}
    BSStringT(const T* apString) : pString(0), sLen(0), sMaxLen(0) { Set(apString, 0); }
    ~BSStringT()
    {
        if (pString)
            MemoryManager::Instance().Deallocate(pString, false);
    }
    BSStringT& operator=(const T* apString)
    {
        Set(apString, 0);
        return *this;
    }

    __declspec(noalias) bool Set(const T* apString, unsigned __int64 auiLength);
    __declspec(noalias) int SPrintF(const T* apFormat, ...);
    const T* c_str() const { return pString ? pString : str_empty; }

    T* pString;
    uint16_t sLen;
    uint16_t sMaxLen;
};

class BSString : public BSStringT<char, -1, DynamicMemoryManagementPol>
{
public:
    BSString() {}
    BSString(const char* apString) : BSStringT<char, -1, DynamicMemoryManagementPol>(apString) {}
    BSString& operator=(const char* apString)
    {
        Set(apString, 0);
        return *this;
    }
};


bool operator==(const BSFixedString& arString, const char* apString);

extern SettingT<GameSettingCollection> sBack;
extern SettingT<GameSettingCollection> sExit;
extern SettingT<GameSettingCollection> sEjectTape;
extern SettingT<GameSettingCollection> sTerminalLoadHolotape;


template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : uiHandle(0) {}
    uint32_t uiHandle;
};

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H
{
};


class BGSNote
{
public:
    char pad00[0xb8];
    TESFullName kFullName;   // b8
};

namespace TerminalMenuUtils
{
    BGSNote* GetCurrentHolotape(BSPointerHandle<TESObjectREFR>& arRef, unsigned int& auiIndex, unsigned short& ausFlags);
}

enum UI_MESSAGE_RESULTS
{
    UI_MESSAGE_RESULT_HANDLED = 0,
    UI_MESSAGE_RESULT_IGNORE = 1,
    UI_MESSAGE_RESULT_PASS = 2
};

enum UI_MESSAGE_TYPE
{
    UI_MESSAGE_TYPE_SCALEFORM = 6,
    UI_MESSAGE_TYPE_UPDATE_CONTROLS = 11
};

class IUIMessageData
{
public:
    virtual ~IUIMessageData();
};

class BSUIMessageData : public IUIMessageData
{
public:
    char pad08[0x20 - 0x08];
    BSFixedString fixedData;   // 20
    bool bData;                // 28
};

class UIMessage
{
public:
    virtual ~UIMessage();
    virtual void Unk01();
    virtual IUIMessageData* QData();

    BSFixedString Menu;      // 08
    UI_MESSAGE_TYPE eType;   // 10
};

class IMenu
{
public:
    virtual ~IMenu();
    virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage& arMessage);

    char pad08[0x20 - 0x08];
    Scaleform::GFx::Value MenuObj;   // 20
};

class GameMenuBase : public IMenu
{
};

class TerminalMenuButtons : public GameMenuBase
{
public:
    virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage& arMessage);
};

extern void* TerminalMenuUtils_spTerminalRef;
extern bool TerminalMenuUtils_bHolotapeButtonVisible;
extern bool TerminalMenuUtils_bHolotapeButtonEnabled;

// src: PC_PDB_2019 0x140bcb230
UI_MESSAGE_RESULTS TerminalMenuButtons::ProcessMessage(UIMessage& arMessage)
{
    UI_MESSAGE_RESULTS eResult = UI_MESSAGE_RESULT_PASS;
    if (arMessage.eType == UI_MESSAGE_TYPE_UPDATE_CONTROLS)
    {
        eResult = GameMenuBase::ProcessMessage(arMessage);
    }
    else if (TerminalMenuUtils_spTerminalRef && arMessage.eType == UI_MESSAGE_TYPE_SCALEFORM && arMessage.QData())
    {
        const BSUIMessageData* pdata = static_cast<const BSUIMessageData*>(arMessage.QData());
        if (pdata)
        {
            if (pdata->fixedData == "SetExitButtonText")
            {
                BSString strbuttonText(pdata->bData ? sBack.uValue.str : sExit.uValue.str);
                Scaleform::GFx::Value buttonText(strbuttonText.c_str());
                MenuObj.Invoke("SetExitButtonText", 0, &buttonText, 1);
                eResult = UI_MESSAGE_RESULT_HANDLED;
            }
            else if (pdata->fixedData == "SetHolotapeButtonText")
            {
                BSString strbuttonText;
                Scaleform::GFx::Value buttonText;
                BSPointerHandle<TESObjectREFR> href;
                unsigned int uiIndex;
                unsigned short usFlags;
                BGSNote* pholotape = TerminalMenuUtils::GetCurrentHolotape(href, uiIndex, usFlags);
                if (pholotape)
                {
                    const char* pformat = sEjectTape.uValue.str;
                    strbuttonText.SPrintF("%s: %s", pformat, pholotape->kFullName.GetFullName());
                }
                else
                {
                    strbuttonText = sTerminalLoadHolotape.uValue.str;
                }
                buttonText = strbuttonText.c_str();
                MenuObj.Invoke("SetHolotapeButtonText", 0, &buttonText, 1);
                eResult = UI_MESSAGE_RESULT_HANDLED;
            }
            else if (pdata->fixedData == "ToggleHolotapeButtonState")
            {
                MenuObj.Invoke("ToggleHolotapeButtonState");
                TerminalMenuUtils_bHolotapeButtonVisible = true;
                TerminalMenuUtils_bHolotapeButtonEnabled = !TerminalMenuUtils_bHolotapeButtonEnabled;
                eResult = UI_MESSAGE_RESULT_HANDLED;
            }
        }
    }
    return eResult;
}
