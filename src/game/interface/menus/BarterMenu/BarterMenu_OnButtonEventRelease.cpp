#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "BSFixedString.h"
#include "BSIntrusiveRefCounted.h"
#include "MemoryManager.h"
#include "Scaleform_GFx_Value.h"
#include "TESObjectREFR.h"
#include "BSPointerHandle.h"
#include "BSTArray_inst.h"
#include <new>
#include <stdlib.h>
#include "NiPointer.h"
#include "shared/NiRect.h"
#include "Actor.h"

extern unsigned UserEvents_QCancel_local_static_guard, UserEvents_QXButton_local_static_guard;
extern BSFixedString UserEvents_QCancel_CancelStr, UserEvents_QXButton_XButtonStr;
extern void atexit_UserEvents_QCancel_CancelStr();
extern void atexit_UserEvents_QXButton_XButtonStr();

namespace UserEvents {
inline const BSFixedString& QCancel() {
    if (!(UserEvents_QCancel_local_static_guard & 1)) {
        UserEvents_QCancel_local_static_guard |= 1;
        new (&UserEvents_QCancel_CancelStr) BSFixedString("Cancel");
        atexit(atexit_UserEvents_QCancel_CancelStr);
    }
    return UserEvents_QCancel_CancelStr;
}
inline const BSFixedString& QXButton() {
    if (!(UserEvents_QXButton_local_static_guard & 1)) {
        UserEvents_QXButton_local_static_guard |= 1;
        new (&UserEvents_QXButton_XButtonStr) BSFixedString("XButton");
        atexit(atexit_UserEvents_QXButton_XButtonStr);
    }
    return UserEvents_QXButton_XButtonStr;
}
const BSFixedString& QYButton();
const BSFixedString& QL3();
const BSFixedString& QR3();
const BSFixedString& QRShoulder();
}

namespace InterfaceStrings { const BSFixedString& QBarterMenu(); }
enum UI_MESSAGE_TYPE { UI_MESSAGE_HIDE = 3 };
class UIMessageQueue {
public:
    void AddMessage(const BSFixedString& arMenu, UI_MESSAGE_TYPE aeType);
};
extern UIMessageQueue* BSTSingletonSDMBase_pinstanceS_UIMessageQueue;

class BarterMenu;
class IMessageBoxCallback : public BSIntrusiveRefCounted {
public:
    IMessageBoxCallback() {
        BSIntrusiveRefCounted& refs = *this;
        refs.uiRefCount = 0;
    }
    virtual ~IMessageBoxCallback();
    virtual void operator()(unsigned) = 0;
};
namespace nsBarterMenu {
class HideMenuCallback : public IMessageBoxCallback {
    BarterMenu* pThisMenu;
public:
    explicit HideMenuCallback(BarterMenu* menu) : pThisMenu(menu) {}
    virtual void operator()(unsigned);
    static void* operator new(size_t size) { return MemoryManager::Instance().Allocate(size, 0, false); }
};
class VendorCapsTooLowCallback : public IMessageBoxCallback {
    BarterMenu* pThisMenu;
public:
    explicit VendorCapsTooLowCallback(BarterMenu* menu) : pThisMenu(menu) {}
    virtual void operator()(unsigned);
};
class ConfirmTradeCallback : public IMessageBoxCallback {
    BarterMenu* pThisMenu;
public:
    explicit ConfirmTradeCallback(BarterMenu* menu) : pThisMenu(menu) {}
    virtual void operator()(unsigned);
};
class CancelTradeInProgressCallback : public IMessageBoxCallback {
    BarterMenu* pThisMenu;
public:
    explicit CancelTradeInProgressCallback(BarterMenu* menu) : pThisMenu(menu) {}
    virtual void operator()(unsigned);
};
}

enum WARNING_TYPES { BarterWarning = 26 };
class MessageMenuManager {
public:
    void Create(const char* apHeaderText, const char* apBodyText, IMessageBoxCallback* apCallback,
                WARNING_TYPES aWarningContext, const char* apBtn1, const char* apBtn2,
                const char* apBtn3, const char* apBtn4, bool aEnsureUnique);
};
extern MessageMenuManager* BSTSingletonSDMBase_pinstanceS_MessageMenuManager;
extern TESObjectREFR* TESDataHandler_spBarterContainer;
extern unsigned TESObjectREFR_GetGoldAmount(const TESObjectREFR* self);


namespace Scaleform { namespace GFx {
class Value::ObjectInterface {
public:
    bool GetMember(void* pdata, const char* name, Value* pval, bool isdobj) const;
    void ObjectRelease(Value* val, void* pobj);
    bool Invoke(void* pdata, Value* presult, const char* name, const Value* pargs, size_t nargs, bool isdobj);
};
}}

using Scaleform::GFx::Value;
struct ScopedValue : Value {
    ScopedValue() { pObjectInterface = 0; Type = VT_Undefined; }
    ~ScopedValue() {
        if (static_cast<unsigned char>(static_cast<unsigned>(Type) >> 6) & 1)
            pObjectInterface->ObjectRelease(this, mValue.pData);
    }
};

class ButtonEvent;
class UIMessage;
enum UI_MESSAGE_RESULTS : int;
enum MENU_RENDER_CONTEXT : int;
struct UIShaderFXInfo;
namespace Scaleform { namespace GFx {
class FunctionHandler {
public:
    struct Params;
};
}}

// The primary menu table dispatches ConfirmInvestment through slot 20.
class ContainerMenuBase {
protected:
    unsigned char inputAndMovieState[0x18];
    Value MenuObj;
    unsigned char inventoryState[0x430 - 0x40];

    virtual ~ContainerMenuBase();
    virtual void Call(const Scaleform::GFx::FunctionHandler::Params&);
    virtual void MapCodeObjectFunctions();
    virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage&);
    virtual void AdvanceMovie(float, unsigned __int64);
    virtual void PreDisplay();
    virtual void PostDisplay();
    virtual bool PassesRenderConditionText(MENU_RENDER_CONTEXT, const BSFixedString&) const;
    virtual void SetIsTopButtonBar(bool);
    virtual void OnMenuStackChanged(const BSFixedString&, bool);
    virtual void OnMenuDisplayStateChanged();
    virtual void OnAddedToMenuStack();
    virtual void OnRemovedFromMenuStack();
    virtual bool CanAdvanceMovie(bool);
    virtual bool CanHandleWhenDisabled(const ButtonEvent*);
    virtual bool OnButtonEventRelease(const BSFixedString&);
    virtual bool CacheShaderFXQuadsForRenderer_Impl();
    virtual void TransferCachedShaderFXQuadsForRenderer(const BSFixedString&);
    virtual void SetViewportRect(const NiRect<float>&);
    typedef BSTAlignedHeapArrayAllocator<16>::BSTAlignedHeapArrayAllocator_Allocator ShaderAllocator;
    virtual void AppendShaderFXInfos(BSTArray<UIShaderFXInfo, ShaderAllocator>&,
                                     BSTArray<UIShaderFXInfo, ShaderAllocator>&) const;
    virtual void ConfirmInvestment();
public:
    void SetMessageBoxMode(bool aMessageBoxMode);
    bool IsDisplayObject() const { return (MenuObj.Type & Value::VTC_TypeMask) == Value::VT_DisplayObject; }
    void Invoke(const char* name) {
        MenuObj.pObjectInterface->Invoke(MenuObj.mValue.pData, 0, name, 0, 0, IsDisplayObject());
    }
};
struct BarterMap {
    void* mapState;
    unsigned flags, capacity, freeCount, freeIndex;
    void* sentinel;
    void* allocator;
    void* entries;
    unsigned size() const { return capacity - freeCount; }
    bool empty() const { return size() == 0; }
};
class BSGFxShaderFXTarget;
class BarterMenu : public ContainerMenuBase {
    BarterMap BarteredItems;
    BSGFxShaderFXTarget* pCapsTransferInfo_mc;
    BSGFxShaderFXTarget* pCapsTransferBackground_mc;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hVendorChestRef;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hVendorActor;
    unsigned char PlayerTentativeInv[128], ContainerTentativeInv[128];
    bool ConfirmingTrade;

    int GetCapsOwedByPlayer() const;
    virtual void ConfirmInvestment();
    virtual bool OnButtonEventRelease(const BSFixedString& arEventName);
    __forceinline void Confirm(const char* message, IMessageBoxCallback* callback) {
        BSTSingletonSDMBase_pinstanceS_MessageMenuManager->Create("", message, callback, BarterWarning, "$OK", "$Cancel", 0, 0, false);
        SetMessageBoxMode(true);
    }
};

// src: PC_PDB_2019 0x140afae80
bool BarterMenu::OnButtonEventRelease(const BSFixedString& arEventName) {
    using namespace nsBarterMenu;
    bool handled = true;
    if (arEventName.pData == UserEvents::QCancel().pData) {
        if (!BarteredItems.empty())
            Confirm("$CancelTradeInProgress", new HideMenuCallback(this));
        else {
            UIMessageQueue* queue = BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
            queue->AddMessage(InterfaceStrings::QBarterMenu(), UI_MESSAGE_HIDE);
        }
    } else if (arEventName.pData == UserEvents::QXButton().pData) {
        ScopedValue isValidTrade;
        MenuObj.pObjectInterface->GetMember(MenuObj.mValue.pData, "isValidTrade", &isValidTrade, IsDisplayObject());
        if (isValidTrade.mValue.BValue) {
            ConfirmingTrade = true;
            NiPointer<TESObjectREFR> vendor = TESDataHandler_spBarterContainer;
            unsigned caps = vendor ? TESObjectREFR_GetGoldAmount(vendor) : 0;
            int owed = GetCapsOwedByPlayer();
            if (owed < 0 && caps < static_cast<unsigned>(-owed))
                Confirm("$VendorCapsTooLow", new VendorCapsTooLowCallback(this));
            else
                Confirm("$ConfirmTrade", new ConfirmTradeCallback(this));
        }
    } else if (arEventName.pData == UserEvents::QYButton().pData) {
        if (!BarteredItems.empty())
            Confirm("$CancelTradeInProgress", new CancelTradeInProgressCallback(this));
    } else if (arEventName.pData == UserEvents::QL3().pData) {
        Invoke("requestSort");
    } else if (arEventName.pData == UserEvents::QR3().pData) {
        Invoke("onInspect");
    } else if (arEventName.pData == UserEvents::QRShoulder().pData) {
        ConfirmInvestment();
    } else {
        handled = false;
    }
    return handled;
}
