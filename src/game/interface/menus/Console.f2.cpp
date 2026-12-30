// Functions of game/interface/menus/Console in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray_inst.h"
#include "BSFixedString.h"
#include "shared/DynamicMemoryManagementPol.h"
#include "shared/BSInputEventUser.h"

// @f4 0x141262770  game/interface/menus/Console.cpp:224
enum ModifierKey { LeftShift = 0xa0, LeftControl = 0xa2, LeftAlt = 0xa4 };
enum INPUT_DEVICE { INPUT_DEVICE_KEYBOARD = 0 };
enum INPUT_EVENT_TYPE { INPUT_EVENT_TYPE_BUTTON = 0 };

class InputEvent {
public:
    virtual ~InputEvent();
    INPUT_DEVICE device;        // 0x08
    int deviceID;               // 0x0c
    INPUT_EVENT_TYPE eventType; // 0x10
    InputEvent *next;           // 0x18
    unsigned timingYieldID;     // 0x20
    mutable int eHandled;       // 0x24
};

class IDEvent : public InputEvent {
public:
    BSFixedString strUserEvent; // 0x28
    int idCode;                 // 0x30
};

class ButtonEvent : public IDEvent {
public:
    float value;        // 0x38
    float heldDownSecs; // 0x3c
};

template <class Char, int Size, class Policy> class BSStringT {
public:
    Char *text;
    unsigned short length, capacity;
};

typedef BSStringT<char, -1, DynamicMemoryManagementPol> ConsoleString;
struct ConsoleHotkey {
    ConsoleString name;
    ConsoleString command;
    INPUT_DEVICE device; // 0x20
    int idCode;          // 0x24
    unsigned modifiers;  // 0x28
    bool hidden;         // 0x2c
};

class Console {
public:
    static void ExecuteCommand(const char *apCommand);
};

struct MenuModeState {
    char menuState[0x1e0];
    unsigned uiMenuMode; // 0x1e0
};
struct ConsoleBlockState {
    char consoleState[0x140];
    unsigned char ucBlocked; // 0x140
};

extern bool bUseConsoleHotkeys_uValue_str;
extern MenuModeState *BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
extern ConsoleBlockState *BSTSingletonSDMBase_pinstanceS_ControlMap;
extern BSTArray<ConsoleHotkey, BSTArrayHeapAllocator> ConsoleHotkeyArray_2;


namespace {
class ConsoleHotkeyManager : public BSInputEventUser {
protected:
    virtual void PerformInputProcessing(const InputEvent *apQueueHead);
};

// src: PC_PDB_2019 0x141262770
void ConsoleHotkeyManager::PerformInputProcessing(const InputEvent *apQueueHead) {
    if (!bUseConsoleHotkeys_uValue_str || BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer->uiMenuMode > 0 || BSTSingletonSDMBase_pinstanceS_ControlMap->ucBlocked > 0 || !ConsoleHotkeyArray_2.size)
        return;
    unsigned modifiers = 0;
    for (const InputEvent *event = apQueueHead; event; event = event->next) {
        const ButtonEvent *button =
            event->eventType == INPUT_EVENT_TYPE_BUTTON ? static_cast<const ButtonEvent *>(event) : 0;
        if (button && button->value != 0.0f && button->heldDownSecs >= 0.0f &&
            button->device == INPUT_DEVICE_KEYBOARD) {
            // Q14: Binding the converted key by reference keeps the scan on the incoming queue pointer.
            const unsigned &key = button->idCode;
            switch (key) {
                case LeftShift:
                    modifiers |= 1;
                    break;
                case LeftControl:
                    modifiers |= 2;
                    break;
                case LeftAlt:
                    modifiers |= 4;
                    break;
            }
        }
    }
    for (const InputEvent *event = apQueueHead; event; event = event->next) {
        const ButtonEvent *button =
            event->eventType == INPUT_EVENT_TYPE_BUTTON ? static_cast<const ButtonEvent *>(event) : 0;
        if (button) {
            int idCode = button->idCode;
            unsigned index = (unsigned)-1;
            for (unsigned i = 0; i < ConsoleHotkeyArray_2.size && index == (unsigned)-1; ++i) {
                const ConsoleHotkey &hotkey = static_cast<const ConsoleHotkey *>(ConsoleHotkeyArray_2.data)[i];
                if (hotkey.idCode == idCode && hotkey.modifiers == modifiers && hotkey.device == event->device)
                    index = i;
            }
            if (index != (unsigned)-1) {
                if (button->value != 0.0f && button->heldDownSecs == 0.0f) {
                    const char *command =
                        static_cast<const ConsoleHotkey *>(ConsoleHotkeyArray_2.data)[index].command.text;
                    Console::ExecuteCommand(command ? command : "");
                }
                event->eHandled = 2;
            }
        }
    }
}
} // namespace
