// Functions of bsmenu/IMenu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSFixedString.h"
#include "shared/SWFToCodeFunctionHandler.h"
#include "shared/BSInputEventUser.h"
#include "types/UI.h"
#include "types/BSInputDeviceManager.h"

// @f4 0x14210ecf0  bsmenu/IMenu.cpp:47
namespace ns_IMenu_ctor {
namespace Scaleform {
// The reference count of Scaleform objects.  src: PC_PDB_2019 (class name); layout src: modding community
// (Scaleform SDK: RefCount is volatile)
class RefCountImplCore {
public:
    RefCountImplCore() : RefCount(1) {}
    virtual ~RefCountImplCore();
    volatile int RefCount;
};
// A counted pointer of Scaleform objects.  src: PC_PDB_2019 (class name)
template <class T>
class Ptr {
public:
    Ptr() : pObject(0) {}
    T* pObject;
};
namespace GFx {
class Movie;
// A function a movie calls in the game.  src: PC_PDB_2019 (class name)
class FunctionHandler : public RefCountImplCore {
public:
    virtual ~FunctionHandler();
};
// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    Value() : pObjectInterface(0), Type(0) {}
    void* pObjectInterface;
    uint32_t Type;
    void* pData;
    uint64_t DataAux;
};
}  // namespace GFx
}  // namespace Scaleform

// The engine's shared string.  src: PC_PDB_2019 (class name)
class BSFixedString {
public:
    // src: PC_PDB_2019 (bound names)
    BSFixedString();
    ~BSFixedString();
    const char* data;
};

// The Scaleform callback side of a menu.  src: PC_PDB_2019 (class name)
class SWFToCodeFunctionHandler : public Scaleform::GFx::FunctionHandler {
public:
    virtual ~SWFToCodeFunctionHandler();
};
// An object that takes input events.  src: PC_PDB_2019 (class name)
class BSInputEventUser {
public:
    BSInputEventUser() : inputEventHandlingEnabled(true) {}
    virtual ~BSInputEventUser();
    bool inputEventHandlingEnabled;
};

// How deep a menu is drawn.  src: PC_PDB_2019 (enum name); value src: modding community (CommonLibF4)
enum UI_DEPTH_PRIORITY {
    kDepth_StandardMenu = 6,
};
// The events the player's input sends.  src: PC_PDB_2019 (namespace name)
namespace UserEvents {
    // The input contexts.  src: PC_PDB_2019 (enum name); value src: modding community (CommonLibF4)
    enum INPUT_CONTEXT_ID {
        kContext_None = 34,
    };
}

// A menu.  src: PC_PDB_2019 (class name, bases and field names)
class IMenu : public SWFToCodeFunctionHandler, public BSInputEventUser {
public:
    // src: PC_PDB_2019 (bound name)
    IMenu();
    virtual ~IMenu();

    Scaleform::GFx::Value MenuObj;                         // +20
    Scaleform::Ptr<Scaleform::GFx::Movie> pUIMovie;        // +40
    BSFixedString CustomRendererName;                      // +48
    BSFixedString MenuName;                                // +50
    unsigned int uiMenuFlags;                                // +58
    unsigned int AdvanceWithoutRenderCount;                    // +5C
    bool bPassesTopMenuTest;                              // +60
    bool bMenuCanBeVisible;                               // +61
    bool bHasQuadsForCumstomRenderer;                      // +62
    bool bHasDoneFirstAdvanceMovie;                       // +63
    unsigned char ucDepthPriority;                               // +64
    UserEvents::INPUT_CONTEXT_ID eInputContext;           // +68
};

// Sets a menu up with no movie, no flags, standard depth and no input context.
// src: PC_PDB_2019 0x14210ecf0
IMenu::IMenu()
    : uiMenuFlags(0), AdvanceWithoutRenderCount(0), bPassesTopMenuTest(true), bMenuCanBeVisible(true),
      bHasQuadsForCumstomRenderer(false), bHasDoneFirstAdvanceMovie(false), ucDepthPriority(kDepth_StandardMenu),
      eInputContext(UserEvents::kContext_None)
{
}
}   // namespace ns_IMenu_ctor

// @f4 0x14210ef40  bsmenu/IMenu.cpp:370
namespace ns_IMenu_RefreshPlatform {
namespace Scaleform {
class RefCountVImpl {
public:
    virtual ~RefCountVImpl();
private:
    long RefCount;
};
template<class T> class Ptr { T* pObject; };

namespace GFx {
class Movie;
class Value {
public:
    // Type codes and bits used here; names are plain descriptions.
    enum ValueType { kUndefined, kBoolean = 2, kUInt = 4, kDisplayObject = 10,
                     kManagedBit = 0x40, kTypeMask = 0x8f };
    class ObjectInterface {
    public:
        bool HasMember(void*, const char*, bool) const;
        bool Invoke(void*, Value*, const char*, const Value*, size_t, bool);
        void ObjectRelease(Value*, void*);
    };
    Value() : pObjectInterface(0), Type(kUndefined) {}
    ~Value() { SetUndefined(); }

    bool IsManagedValue() const { return (Type & kManagedBit) != 0; }
    void SetUndefined()
    {
        if (IsManagedValue()) {
            pObjectInterface->ObjectRelease(this, mValue.pData);
            pObjectInterface = 0;
        }
        Type = kUndefined;
    }
    void SetUInt(unsigned int n) { SetUndefined(); Type = kUInt; mValue.uiValue = n; }
    void SetBoolean(bool b) { SetUndefined(); Type = kBoolean; mValue.bValue = b; }
    bool IsUndefined() const { return (Type & kTypeMask) == kUndefined; }
    bool IsDisplayObject() const { return (Type & kTypeMask) == kDisplayObject; }

    bool HasMember(const char* name) const
    {
        return pObjectInterface->HasMember(mValue.pData, name, IsDisplayObject());
    }
    bool Invoke(const char* name, Value* result, const Value* args, size_t count)
    {
        return pObjectInterface->Invoke(mValue.pData, result, name, args, count, IsDisplayObject());
    }

private:
    ObjectInterface* pObjectInterface;
    ValueType Type;
    union ValueUnion { void* pData; unsigned int uiValue; bool bValue; } mValue;
    unsigned __int64 DataAux;
};
}
}

namespace InterfaceStrings { const BSFixedString& QCursorMenu(); }
enum UI_MESSAGE_TYPE { kUpdate, kShow, kHide = 3 };
class UIMessageQueue { public: void AddMessage(const BSFixedString&, UI_MESSAGE_TYPE); };
bool BSInputDeviceManager_QUsingGamepad(BSInputDeviceManager*); // BSInputDeviceManager::IsGamepadConnected
extern BSInputDeviceManager* BSTSingletonSDMBase_pinstanceS_BSInputDeviceManager;
extern UI* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
extern UIMessageQueue* BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
class IMenu : public SWFToCodeFunctionHandler, public BSInputEventUser {
public:
    void RefreshPlatform();
private:
    Scaleform::GFx::Value MenuObj;
    Scaleform::Ptr<Scaleform::GFx::Movie> pUIMovie;
    BSFixedString CustomRendererName;
    BSFixedString MenuName;
    unsigned int uiMenuFlags;
};

// src: PC_PDB_2019 0x14210ef40
void IMenu::RefreshPlatform()
{
    bool gamepad = BSInputDeviceManager_QUsingGamepad(BSTSingletonSDMBase_pinstanceS_BSInputDeviceManager);
    Scaleform::GFx::Value platformInfo[2];
    if (gamepad)
        platformInfo[0].SetUInt(1);
    else
        platformInfo[0].SetUInt(0);
    platformInfo[1].SetBoolean(false);

    if (!MenuObj.IsUndefined() && MenuObj.HasMember("SetPlatform"))
        MenuObj.Invoke("SetPlatform", 0, platformInfo, 2);

    if ((uiMenuFlags & 0x400) > 0) {
        if (gamepad) {
            uiMenuFlags &= ~4u;
            UIMessageQueue* queue = BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
            queue->AddMessage(InterfaceStrings::QCursorMenu(), kHide);
        } else {
            uiMenuFlags |= 4u;
            UI* ui = BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
            bool cursorOpen = ui->GetMenuOpen(InterfaceStrings::QCursorMenu());
            UIMessageQueue* queue = BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
            if (cursorOpen)
                queue->AddMessage(InterfaceStrings::QCursorMenu(), kUpdate);
            else
                queue->AddMessage(InterfaceStrings::QCursorMenu(), kShow);
        }
    }
}
}   // namespace ns_IMenu_RefreshPlatform
