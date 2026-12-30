#include "TESObjectREFR.h"
#include "BSFixedString.h"
#include "BSPointerHandle.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <string.h>
#include <new>
#include "Setting.h"
#include "Scaleform_GFx_Value.h"
#include "shared/NiBinaryStream.h"

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> ObjectRefHandle;

extern "C" __declspec(dllimport) int __stdcall OpenClipboard(void *);
extern "C" __declspec(dllimport) int __stdcall CloseClipboard();
extern "C" __declspec(dllimport) int __stdcall EmptyClipboard();
extern "C" __declspec(dllimport) int __stdcall IsClipboardFormatAvailable(unsigned int);
extern "C" __declspec(dllimport) void *__stdcall GetClipboardData(unsigned int);
extern "C" __declspec(dllimport) void *__stdcall SetClipboardData(unsigned int, void *);
extern "C" __declspec(dllimport) void *__stdcall GlobalAlloc(unsigned int, unsigned __int64);
extern "C" __declspec(dllimport) void *__stdcall GlobalLock(void *);
extern "C" __declspec(dllimport) int __stdcall GlobalUnlock(void *);
extern "C" __declspec(dllimport) unsigned __int64 __stdcall GetTickCount64();

namespace Scaleform {
namespace GFx {
class Value::ObjectInterface {
  public:
    bool SetMember(void *pdata, const char *name, const Value &value, bool isdobj); // SetMember
    bool GetMember(void *pdata, const char *name, Value *pval, bool isdobj) const;  // GetMember
    void ObjectRelease(Value *val, void *pobj);                                         // ObjectRelease
    bool Invoke(void *pdata, Value *presult, const char *name, const Value *pargs, unsigned __int64 nargs,
                       bool isdobj); // Invoke
};

class MenuValue : public Value {
  public:
    MenuValue() {
        pObjectInterface = 0;
        Type = VT_Undefined;
    }
    MenuValue(unsigned int v) {
        pObjectInterface = 0;
        Type = VT_UInt;
        mValue.UIValue = v;
    }
    MenuValue(const char *ps) {
        pObjectInterface = 0;
        Type = VT_String;
        mValue.pString = ps;
    }
    ~MenuValue() {
        if (IsManagedValue())
            ReleaseManagedValue();
        Type = VT_Undefined;
    }
    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }
    void ReleaseManagedValue() {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }
    bool IsDisplayObject() const { return (Type & VTC_TypeMask) == VT_DisplayObject; }
    void SetConvertBoolean() {
        Type = ValueType(VTC_ConvertBit | VT_Boolean);
        mValue.pData = 0;
    }
    bool GetBool() const { return mValue.BValue; }
    bool SetMember(const char *name, const Value &value) {
        return pObjectInterface->SetMember(mValue.pData, name, value, IsDisplayObject());
    }
    bool GetMember(const char *name, Value *pval) const {
        return pObjectInterface->GetMember(mValue.pData, name, pval, IsDisplayObject());
    }
    bool Invoke(const char *name, Value *presult = 0, const Value *pargs = 0, unsigned __int64 nargs = 0) {
        return pObjectInterface->Invoke(mValue.pData, presult, name, pargs, nargs, IsDisplayObject());
    }
};

class Event {
  public:
    enum EventType { MouseDown = 2, MouseUp = 3, KeyDown = 5, Type8 = 8, Type9 = 9, CharEvent = 0x1d };
    Event(EventType aeType) {
        Modifiers = 0;
        Type = aeType;
    }
    EventType Type;
    unsigned char Modifiers;
};
class KeyEvent : public Event {
  public:
    unsigned int KeyCode;
};
class CharEvent : public Event {
  public:
    CharEvent(unsigned int auiWchar, unsigned char aucKeyboardIndex)
        : Event(Event::CharEvent), WcharCode(auiWchar), KeyboardIndex(aucKeyboardIndex) {}
    unsigned int WcharCode;
    unsigned char KeyboardIndex;
};
class Movie {
  public:
    virtual void Unused00();
    virtual void Unused01();
    virtual void Unused02();
    virtual void Unused03();
    virtual void Unused04();
    virtual void Unused05();
    virtual void Unused06();
    virtual void Unused07();
    virtual void Unused08();
    virtual void Unused09();
    virtual void Unused10();
    virtual void Unused11();
    virtual void Unused12();
    virtual void Unused13();
    virtual void Unused14();
    virtual void Unused15();
    virtual void Unused16();
    virtual void Unused17();
    virtual void Unused18();
    virtual void Unused19();
    virtual void Unused20();
    virtual void Unused21();
    virtual void Unused22();
    virtual void Unused23();
    virtual void Unused24();
    virtual void Unused25();
    virtual void Unused26();
    virtual void Unused27();
    virtual void Unused28();
    virtual void Unused29();
    virtual void Unused30();
    virtual void Unused31();
    virtual void Unused32();
    virtual void Unused33();
    virtual void Unused34();
    virtual unsigned int HandleEvent(const Event &arEvent); // +0x118
};
} // namespace GFx
} // namespace Scaleform

enum UI_MESSAGE_RESULTS { UI_MESSAGE_HANDLED = 0, UI_MESSAGE_IGNORE = 1, UI_MESSAGE_PASS = 2 };

class ScriptCompiler;
class ControlMap;

class IUIMessageData {
  public:
    virtual ~IUIMessageData();
    char pad_0008[0x10];
};
class BSUIScaleformData : public IUIMessageData {
  public:
    const Scaleform::GFx::Event *pEvent; // 0x18
};
class BSUIMessageData : public IUIMessageData {
  public:
    void *pString;             // 0x18
    BSFixedString fixedString; // 0x20
};
class ConsoleData : public IUIMessageData {
  public:
    enum DATA_TYPE { kProcessLog = 0, kSetPickRef = 1, kExecBatch = 2, kClearHistory = 3 };
    DATA_TYPE eType; // 0x18
    char pad_001c[0xc];
    ObjectRefHandle hRef;  // 0x28
    NiBinaryStream *pFile; // 0x30
};
class UIMessage {
  public:
    virtual ~UIMessage();
    virtual void Unused01();
    virtual IUIMessageData *QData(); // +0x10
    BSFixedString menu;
    int type; // 0x10
};

struct StringBuffer {
    char *data;
    ~StringBuffer() {
        if (data)
            MemoryManager::Instance().Deallocate(data, false);
    }
};

// The formatted buffer transfers to StringBuffer for release after clipboard access.
class BSString {
  public:
    BSString() : pString(0), sLen(0), sMaxLen(0) {}
    char *pString;
    unsigned short sLen;
    unsigned short sMaxLen;
};
// The formatter receives the destination first, followed by the format and arguments.
extern int BSStringT_char_1_DynamicMemoryManagementPol_SPrintF(BSString *self, const char *apFormat, ...);

// The output holds one owning reference and releases its handle count at scope exit.
class RefPointer {
  public:
    RefPointer() : m_pObject(0) {}
    ~RefPointer() {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    RefPointer &operator=(TESObjectREFR *pObject) {
        if (m_pObject != pObject) {
            TESObjectREFR *pOld = m_pObject;
            if (pObject)
                pObject->IncRefCount();
            m_pObject = pObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    TESObjectREFR *m_pObject;
};

struct HandleEntry {
    unsigned int iHandleEntryBits;
    BSHandleRefObject *spPointer;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// @f4-second-body 0x14000ab60
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(ObjectRefHandle &aHandle, RefPointer &spSmartPointerOut) {
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        HandleEntry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<TESObjectREFR *>(rEntry.spPointer);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
            (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
            aHandle.iBits = 0;
            spSmartPointerOut = 0;
        }
    } else {
        spSmartPointerOut = 0;
    }
    return spSmartPointerOut.m_pObject != 0;
}

namespace Rumble {
class AutoRumblePause {
  public:
    AutoRumblePause();
    ~AutoRumblePause();
    static void *operator new(size_t aSize);
    static void operator delete(void *apMem) { MemoryManager::Instance().Deallocate(apMem, false); }
    char data;
};
} // namespace Rumble
extern void *operator_new(unsigned __int64 aSize);
inline void *Rumble::AutoRumblePause::operator new(size_t aSize) { return operator_new(aSize); }

class PlayerCharacter {
  public:
    class ScopedInventoryChangeMessageContext {
      public:
        ScopedInventoryChangeMessageContext(bool, bool);
        ~ScopedInventoryChangeMessageContext();
        char data[2];
    };
    void UpdateTotalPlayingTime(); // UpdateTotalPlayingTime
    void ResetPlayingTimeStart() {
        if (!(cFlags & 0x20))
            uiPlayingTimeStart = GetTickCount64();
    }
    char pad_0000[0xc08];
    unsigned __int64 uiPlayingTimeStart; // 0xc08
    char pad_0c10[0x1f2];
    unsigned char cFlags; // 0xe02
};

class HWND__;
class Main {
  public:
    void *QWindow() const { return hWnd; }
    char pad_0000[0x30];
    HWND__* hWnd;
};
class MenuControls {
  public:
    char pad_0000[0x55];
    bool bConsoleOpen;
};
extern Main *appMain;
inline Main *GetMain() { return appMain; }
extern ControlMap *BSTSingletonSDMBase_pinstanceS_ControlMap;
extern PlayerCharacter *pPlayer_2;
extern MenuControls *BSTSingletonSDMBase_pinstanceS_MenuCursor;
class UI;
extern UI *BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
extern ScriptCompiler *Console_pCompiler;
extern bool Main_bGameDataLoaded;
extern ObjectRefHandle Console_hPickRef; // Console's current pick reference
extern int Console_iCurrentPickIndex;             // index into the pick list
struct ConsolePickList : BSTArrayHeapAllocator, BSTArrayBase {
    const ObjectRefHandle &operator[](unsigned int i) const {
        return static_cast<const ObjectRefHandle *>(data)[i];
    }
};
extern ConsolePickList Console_ConsolePickRefs; // pick list
extern ObjectRefHandle BSUntypedPointerHandle_21_5_hNull; // the null handle
extern void *ConsoleLogPrinter_vftable[];         // ConsoleLogPrinter vftable
extern void *IStringForwarder_vftable[];         // IStringForwarder vftable

extern Setting iConsoleSizeScreenPercent; // size
extern Setting rConsoleTextColor; // textColor
extern Setting iConsoleTextSize; // textSize
extern Setting rConsoleHistoryTextColor; // historyTextColor
extern Setting iConsoleHistoryCharBufferSize; // historyCharBufferSize
extern Setting VertexTypeSizes_4; // command prompt

extern void ControlMap_SetTextEntryMode(ControlMap *self, bool abAllow); // ControlMap::SetTextEntryMode
extern const BSFixedString &InterfaceStrings_QClosingAllMenus();               // InterfaceStrings::QClosingAllMenus
extern const BSFixedString &InterfaceStrings_QGenericMenu();               // InterfaceStrings::QGenericMenu
class UI {
  public:
    bool GetMenuOpen(const BSFixedString &aMenuName); // UI::GetMenuOpen
};
extern void GenericMenu_ProcessConsoleLog(); // GenericMenu::ProcessConsoleLog
extern void Main_DoBeforeNewOrLoad(); // Main::DoBeforeNewOrLoad
extern void Console_CalculateConsolePickRefs(); // Console::CalculateConsolePickRefs

class IStringForwarder {
  public:
    IStringForwarder() { vtbl = IStringForwarder_vftable; }
    ~IStringForwarder() { vtbl = IStringForwarder_vftable; }
    void **vtbl;
};
class ConsoleLogPrinter : public IStringForwarder {
  public:
    ConsoleLogPrinter() { vtbl = ConsoleLogPrinter_vftable; }
};
// The batch call passes the address of a temporary handle.
extern void Script_ExecConsoleBatch(NiBinaryStream &arFile, ScriptCompiler &arCompiler, const ObjectRefHandle &ahRef,
                          IStringForwarder *apStringForwarder); // Script::ExecConsoleBatch

inline ObjectRefHandle GetConsolePickRef(int aiIndex) {
    if (aiIndex >= 0 && (unsigned int)aiIndex < Console_ConsolePickRefs.size)
        return Console_ConsolePickRefs[aiIndex];
    return BSUntypedPointerHandle_21_5_hNull;
}
struct ReferenceMethods {
    void *preceding[58];
    const char *(*GetDisplayFullName)(TESObjectREFR *);
};
inline const char *GetDisplayFullName(TESObjectREFR *ref) {
    return (*reinterpret_cast<ReferenceMethods **>(ref))->GetDisplayFullName(ref);
}
inline bool IsSameString(const BSFixedString &arA, const BSFixedString &arB) { return arA.pData == arB.pData; }

class Console {
  public:
    virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage &arMessage);
    // The handle arrives indirectly as a copy in caller storage.
    void SetCurrentPickREFR(const ObjectRefHandle &ahREFR); // Console::SetCurrentPickREFR
    void ProcessConsoleLog();                              // Console::ProcessConsoleLog
    // The base menu starts at the same address as the console.
    void IMenu_SetMenuCanBeVisible(bool abMenuCanBeVisible); // IMenu::SetMenuCanBeVisible

    char pad_0008[0x18];
    Scaleform::GFx::MenuValue menuObj; // 0x20
    Scaleform::GFx::Movie *uiMovie;    // 0x40
    char pad_0048[0x98];
    Rumble::AutoRumblePause *pRumbleLock; // 0xe0
    bool bMinimized;                      // 0xe8
};

// src: PC_PDB_2019 0x14125a810
UI_MESSAGE_RESULTS Console::ProcessMessage(UIMessage &arMessage) {
    UI_MESSAGE_RESULTS returnVal = bMinimized ? UI_MESSAGE_PASS : UI_MESSAGE_HANDLED;
    if (!uiMovie)
        return returnVal;

    switch (arMessage.type) {
    case 0: {
        Scaleform::GFx::MenuValue stringArg(VertexTypeSizes_4.uValue.str);
        menuObj.Invoke("SetCommandPrompt", 0, &stringArg, 1);
        if (arMessage.QData()) {
            ConsoleData *pData = static_cast<ConsoleData *>(arMessage.QData());
            switch (pData->eType) {
            case ConsoleData::kProcessLog: {
                UI *ui = BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
                if (ui->GetMenuOpen(InterfaceStrings_QGenericMenu()))
                    GenericMenu_ProcessConsoleLog();
                else
                    ProcessConsoleLog();
                break;
            }
            case ConsoleData::kSetPickRef:
                SetCurrentPickREFR(ObjectRefHandle(pData->hRef));
                break;
            case ConsoleData::kExecBatch:
                if (pData->pFile) {
                    PlayerCharacter::ScopedInventoryChangeMessageContext scopedMessageContext(true, false);
                    if (!Main_bGameDataLoaded)
                        Main_DoBeforeNewOrLoad();
                    ConsoleLogPrinter clp;
                    Script_ExecConsoleBatch(*pData->pFile, *Console_pCompiler,
                                  ObjectRefHandle(pData->hRef.iBits ? pData->hRef : Console_hPickRef), &clp);
                }
                break;
            case ConsoleData::kClearHistory:
                menuObj.Invoke("ClearHistory");
                break;
            }
            returnVal = UI_MESSAGE_HANDLED;
        }
        break;
    }
    case 1: {
        menuObj.SetMember("size", Scaleform::GFx::MenuValue(iConsoleSizeScreenPercent.uValue.u));
        menuObj.SetMember("textColor", Scaleform::GFx::MenuValue(rConsoleTextColor.uValue.u >> 8));
        menuObj.SetMember("textSize", Scaleform::GFx::MenuValue(iConsoleTextSize.uValue.u));
        menuObj.SetMember("historyTextColor", Scaleform::GFx::MenuValue(rConsoleHistoryTextColor.uValue.u >> 8));
        menuObj.SetMember("historyCharBufferSize", Scaleform::GFx::MenuValue(iConsoleHistoryCharBufferSize.uValue.u));
        if (bMinimized) {
            menuObj.Invoke("Minimize");
        } else {
            menuObj.Invoke("Show");
            ControlMap_SetTextEntryMode(BSTSingletonSDMBase_pinstanceS_ControlMap, true);
            if (pPlayer_2)
                pPlayer_2->UpdateTotalPlayingTime();
        }
        IMenu_SetMenuCanBeVisible(true);
        BSTSingletonSDMBase_pinstanceS_MenuCursor->bConsoleOpen = true;
        pRumbleLock = new Rumble::AutoRumblePause();
        ProcessConsoleLog();
        returnVal = UI_MESSAGE_HANDLED;
        break;
    }
    case 3: {
        Scaleform::GFx::MenuValue value;
        value.SetConvertBoolean();
        if (!arMessage.QData() ||
            !IsSameString(static_cast<BSUIMessageData *>(arMessage.QData())->fixedString, InterfaceStrings_QClosingAllMenus())) {
            if (!bMinimized && menuObj.GetMember("shown", &value) && value.GetBool()) {
                menuObj.Invoke("Hide");
                returnVal = UI_MESSAGE_IGNORE;
            } else if (menuObj.GetMember("hiding", &value) && value.GetBool()) {
                returnVal = UI_MESSAGE_IGNORE;
            }
        }
        if (returnVal != UI_MESSAGE_IGNORE) {
            ControlMap_SetTextEntryMode(BSTSingletonSDMBase_pinstanceS_ControlMap, false);
            if (pPlayer_2)
                pPlayer_2->ResetPlayingTimeStart();
            BSTSingletonSDMBase_pinstanceS_MenuCursor->bConsoleOpen = false;
        }
        delete pRumbleLock;
        pRumbleLock = 0;
        break;
    }
    case 5:
        if (arMessage.QData() && !bMinimized) {
            const Scaleform::GFx::Event *pEvent = static_cast<BSUIScaleformData *>(arMessage.QData())->pEvent;
            if (pEvent->Type == Scaleform::GFx::Event::CharEvent) {
                const Scaleform::GFx::CharEvent *pCharEvent =
                    static_cast<const Scaleform::GFx::CharEvent *>(pEvent);
                if (pCharEvent->WcharCode == 0x16) {
                    if (OpenClipboard(GetMain()->QWindow())) {
                        if (IsClipboardFormatAvailable(1) || IsClipboardFormatAvailable(7)) {
                            void *hData = GetClipboardData(1);
                            const char *pText = static_cast<const char *>(GlobalLock(hData));
                            if (pText) {
                                const size_t uiLength = strlen(pText);
                                for (size_t i = 0; i < uiLength; ++i) {
                                    Scaleform::GFx::CharEvent virtualChar(pText[i], pCharEvent->KeyboardIndex);
                                    uiMovie->HandleEvent(virtualChar);
                                }
                            }
                            GlobalUnlock(hData);
                            CloseClipboard();
                        }
                    }
                } else if (pCharEvent->WcharCode == 3) {
                    RefPointer sppickRef;
                    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(Console_hPickRef, sppickRef);
                    TESObjectREFR *pPickRef = sppickRef.m_pObject;
                    if (pPickRef) {
                        BSString pickName;
                        unsigned formID = pPickRef->iFormID;
                        BSStringT_char_1_DynamicMemoryManagementPol_SPrintF(&pickName, "'%s' (%08x)", GetDisplayFullName(pPickRef), formID);
                        int opened = OpenClipboard(GetMain()->QWindow());
                        StringBuffer buffer = {pickName.pString};
                        char *text = buffer.data;
                        if (opened) {
                            EmptyClipboard();
                            unsigned short length = pickName.sLen;
                            void *hData = GlobalAlloc(
                                0x2000, (size_t)(length == 0xffff ? (unsigned)strlen(text) : length) + 1);
                            char *pBuffer = static_cast<char *>(GlobalLock(hData));
                            const unsigned int uiLength = (length == 0xffff ? (unsigned)strlen(text) : length);
                            strncpy_s(pBuffer, (size_t)uiLength + 1, text ? text : "", uiLength);
                            GlobalUnlock(hData);
                            SetClipboardData(1, hData);
                            CloseClipboard();
                        }
                    }
                } else if (pCharEvent->WcharCode != 0x60) {
                    uiMovie->HandleEvent(*pEvent);
                }
            } else if (pEvent->Type == Scaleform::GFx::Event::KeyDown) {
                const Scaleform::GFx::KeyEvent *pKeyEvent = static_cast<const Scaleform::GFx::KeyEvent *>(pEvent);
                if (pKeyEvent->KeyCode == 0x26)
                    menuObj.Invoke("PreviousCommand");
                else if (pKeyEvent->KeyCode == 0x28)
                    menuObj.Invoke("NextCommand");
                else
                    uiMovie->HandleEvent(*pEvent);
            } else if (pEvent->Type == Scaleform::GFx::Event::MouseDown) {
                Console_CalculateConsolePickRefs();
                SetCurrentPickREFR(ObjectRefHandle(GetConsolePickRef(Console_iCurrentPickIndex).iBits == Console_hPickRef.iBits
                                                  ? ObjectRefHandle(BSUntypedPointerHandle_21_5_hNull)
                                                  : ObjectRefHandle(GetConsolePickRef(Console_iCurrentPickIndex))));
            } else {
                if (pEvent->Type != Scaleform::GFx::Event::Type8 && pEvent->Type != Scaleform::GFx::Event::Type9 &&
                    pEvent->Type != Scaleform::GFx::Event::MouseUp)
                    uiMovie->HandleEvent(*pEvent);
            }
        }
        break;
    case 7:
        returnVal = UI_MESSAGE_PASS;
        break;
    }
    return returnVal;
}
