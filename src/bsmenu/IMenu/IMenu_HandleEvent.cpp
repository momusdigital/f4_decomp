#include "f4_common.h"
#include "shared/SWFToCodeFunctionHandler.h"
class BSFixedString {
    const char *text;

  public:
    BSFixedString(const BSFixedString &);
    ~BSFixedString();
    BSFixedString &operator=(const BSFixedString &);
    const char *QString() const;
};
extern __declspec(thread) unsigned etMemContextS;
struct MemoryContext {
    unsigned previous;
    MemoryContext(unsigned id) : previous(etMemContextS) { etMemContextS = id; }
    ~MemoryContext() { etMemContextS = previous; }
};
extern bool Scaleform_GFx_Value_ObjectInterface_HasMember(void *, void *, const char *, bool);
extern bool Scaleform_GFx_Value_ObjectInterface_Invoke(void *, void *, void *, const char *, void *, unsigned __int64, bool);
extern void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(void *, void *, void *);
namespace Scaleform {
namespace GFx {
class Value {
  public:
    void *pObjectInterface;
    unsigned Type;
    union {
        void *object;
        const char *string;
        bool boolean;
        unsigned char byte;
    } mValue;
    unsigned __int64 DataAux;
    Value() : pObjectInterface(0), Type(0) {}
    void release() {
        if (static_cast<unsigned char>(Type >> 6) & 1) {
            Scaleform_GFx_Value_ObjectInterface_ObjectRelease(pObjectInterface, this, mValue.object);
            pObjectInterface = 0;
        }
    }
    ~Value() {
        release();
        Type = 0;
    }
    enum ValueType { DisplayObject = 10 };
    ValueType kind() const { return ValueType(Type & 0x8fu); }
    bool isDisplayObject() const { return kind() == DisplayObject; }
};
} // namespace GFx
} // namespace Scaleform
using Scaleform::GFx::Value;
class ButtonEvent;
struct ButtonMethods {
    void *reserved[2];
    const BSFixedString &(*getUserEvent)(const ButtonEvent *);
};
class ButtonEvent {
  public:
    ButtonMethods *methods;
    char eventData[0x1c];
    mutable unsigned handled;
    BSFixedString rawEvent;
    unsigned id;
    bool remapped;
    float value, heldDownSecs;
};
class IMenu;
struct MenuMethods {
    void *reserved[14];
    bool (*useRawEvent)(IMenu *, const ButtonEvent *);
    bool (*onRelease)(IMenu *, const BSFixedString &);
};
class BSInputEventUser {
  public:
    virtual void HandleEvent(const ButtonEvent *);
    void *inputState;
};
class IMenu : public SWFToCodeFunctionHandler, public BSInputEventUser {
    Value MenuObj;

  public:
    virtual void HandleEvent(const ButtonEvent *);
    MenuMethods *methods() { return *reinterpret_cast<MenuMethods **>(this); }
};
// src: PC_PDB_2019 0x14210f730
void IMenu::HandleEvent(const ButtonEvent *apEvent) {
    BSFixedString strEvent(apEvent->methods->getUserEvent(apEvent));
    if (apEvent->remapped && methods()->useRawEvent(this, apEvent))
        strEvent = apEvent->rawEvent;
    if (static_cast<unsigned char>(MenuObj.kind()) != 0 &&
        Scaleform_GFx_Value_ObjectInterface_HasMember(MenuObj.pObjectInterface, MenuObj.mValue.object, "ProcessUserEvent",
                      MenuObj.isDisplayObject())) {
        Value params[2];
        Value returnVal;
        const char *eventName = strEvent.QString();
        params[0].release();
        params[0].Type = 6;
        params[0].mValue.string = eventName;
        unsigned pressed = (apEvent->value != 0.0f && apEvent->heldDownSecs == 0.0f) ? 1 : 0;
        params[1].release();
        params[1].Type = 2;
        params[1].mValue.byte = static_cast<unsigned char>(pressed);
        {
            MemoryContext scope(68);
            Scaleform_GFx_Value_ObjectInterface_Invoke(MenuObj.pObjectInterface, MenuObj.mValue.object, &returnVal,
                          "ProcessUserEvent", params, 2, MenuObj.isDisplayObject());
        }
        if (returnVal.kind() == 2 && returnVal.mValue.boolean)
            apEvent->handled = 2;
    }
    if (apEvent->handled != 2 && apEvent->value == 0.0f && apEvent->heldDownSecs >= 0.0f &&
        methods()->onRelease(this, strEvent))
        apEvent->handled = 2;
}
