// Functions of game/interface/menus/PlayBinkMenu in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x140ba1810  game/interface/menus/PlayBinkMenu.cpp:244
// src: reasoned layout: the object at +0x18 of the UI singleton, its count at +0x30
struct BinkMenuStack {
    uint8_t unk00[0x30];
    uint32_t count;  // 30

    bool HasEntries() const
    {
        return count != 0;
    }
};

// src: reasoned layout from this function (a UI singleton)
struct BinkUIView {
    void* unk00;
    void* unk08;
    void* unk10;
    BinkMenuStack* stack;  // 18
    uint8_t unk20[0x21];
    bool unk41;            // 41

    bool HasMenus() const
    {
        return stack ? stack->HasEntries() : false;
    }
};

extern BinkUIView* pMoviePlayer;

struct BinkMenuValue;

bool Scaleform_GFx_Value_ObjectInterface_SetMember(void* objectInterface, void* data, const char* name, const BinkMenuValue& value,
                   bool isDisplayObject) throw();                              // the movie's ObjectInterface::SetMember
void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(void* objectInterface, BinkMenuValue* value, void* data) throw();  // its ObjectRelease
void MoviePlayer_StopSequence(BinkUIView* ui);                                            // closes the Bink menu

// src: modding community (Scaleform GFx::Value as the game uses it: object interface, type, data). Only what this
// function needs: a bool value, the managed-bit release, the display-object test and SetMember.
struct BinkMenuValue {
    void* objectInterface;  // 00
    uint32_t type;          // 08 2 = bool; 0x40 = managed
    uint32_t pad0C;
    void* data;             // 10

    BinkMenuValue(bool value) : objectInterface(0), type(2)
    {
        *reinterpret_cast<bool*>(&data) = value;
    }
    ~BinkMenuValue()
    {
        if (IsManagedValue()) {
            Scaleform_GFx_Value_ObjectInterface_ObjectRelease(objectInterface, this, data);
        }
    }
    bool IsManagedValue() const
    {
        return ((type >> 6) & 1) != 0;
    }
    bool IsDisplayObject() const
    {
        return (type & 0x8F) == 10;
    }
    bool SetMember(const char* name, const BinkMenuValue& value)
    {
        return Scaleform_GFx_Value_ObjectInterface_SetMember(objectInterface, data, name, value, IsDisplayObject());
    }
};

// src: reasoned layout from this function: the button event (its value at +0x38, held time at +0x3C)
struct BinkButtonEvent {
    uint8_t unk00[0x38];
    float value;        // 38
    float heldDownSecs; // 3C
};

// src: RTTI (.?AVPlayBinkMenu@@, its BSInputEventUser part); fields from this function
struct PlayBinkMenuButtonView {
    void* vtable;
    void* unk08;
    BinkMenuValue menuObject;  // 10 the menu's movie object
    void* unk028;
    void* unk030;
    void* unk038;
    void* unk040;
    void* unk048;
    void* unk050;
    void* unk058;
    void* unk060;
    void* unk068;
    void* unk070;
    void* unk078;
    void* unk080;
    void* unk088;
    void* unk090;
    void* unk098;
    void* unk0A0;
    void* unk0A8;
    void* unk0B0;
    void* unk0B8;
    void* unk0C0;
    void* unk0C8;
    void* unk0D0;
    uint64_t unkD8;            // D8
    uint64_t unkE0;            // E0
};

// src: modding community (BSInputEventUser::OnButtonEvent, slot 8) and RTTI (PlayBinkMenu). On a released button:
// the first time it allows the movie to confirm (allowConfirm = true) and remembers +0xD8 in +0xE0; after that it
// closes the menu.
void OnButtonEvent(PlayBinkMenuButtonView* menu, BinkButtonEvent* apEvent)
{
    if (apEvent->value == 0.0f && !(0.0f > apEvent->heldDownSecs)) {
        if (menu->unkE0 == 0) {
            menu->menuObject.SetMember("allowConfirm", BinkMenuValue(true));
            menu->unkE0 = menu->unkD8;
        } else {
            MoviePlayer_StopSequence(pMoviePlayer);
        }
    }
}
