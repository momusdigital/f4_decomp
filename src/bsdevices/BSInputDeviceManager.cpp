// Functions of bsdevices/BSInputDeviceManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include <new>
#include <type_traits>
#include "MemoryManager.h"
#include "shared/InputEvent.h"
#include "types/BSInputDevice.h"
#include "BSFixedString.h"
#include "enums/INPUT_DEVICE.h"
#include "enums/INPUT_EVENT_TYPE.h"

// @f4 0x141b2bd10  bsdevices/BSInputDeviceManager.cpp:41
namespace ns_BSInputDeviceManager_ctor {
struct BSInputDevice {
    virtual void Initialize(); virtual void Poll(); virtual void Shutdown();
    virtual bool Check();
};
#pragma pack(push,1)
struct BSInputDeviceManager {
    char pad0[8];
    uint64_t f8, f10;
    BSInputDevice* dev;
    uint64_t f20, f28;
    char pad30[3];
    uint8_t b33;
    uint8_t b34;
    uint8_t b35;
};
#pragma pack(pop)
struct Flags {
    char pad[0x141];
    uint8_t flag;
};

extern BSInputDeviceManager* BSTSingletonSDMBase_pinstanceS_BSInputDeviceManager;
extern void* BSTSingletonSDMBase_pinstanceS_BSInputEventQueue;
extern char BSTSingletonSDMOpStaticBuffer_BSInputEventQueue_QBuffer_cBuffer;
extern Flags* BSTSingletonSDMBase_pinstanceS_ControlMap;
void* BSInputEventQueue_ctor(void* p);
void BSInputDeviceManager_CreateInputDevices(BSInputDeviceManager* self);

BSInputDeviceManager* BSInputDeviceManager_ctor(BSInputDeviceManager* self) {
    BSTSingletonSDMBase_pinstanceS_BSInputDeviceManager = self;
    self->b33 = 1;
    self->b34 = 0;
    self->b35 = 1;
    if (!BSTSingletonSDMBase_pinstanceS_BSInputEventQueue)
        BSTSingletonSDMBase_pinstanceS_BSInputEventQueue = BSInputEventQueue_ctor(&BSTSingletonSDMOpStaticBuffer_BSInputEventQueue_QBuffer_cBuffer);
    self->f8 = 0;
    self->f10 = 0;
    self->dev = 0;
    self->f20 = 0;
    self->f28 = 0;
    BSInputDeviceManager_CreateInputDevices(self);
    if (self->dev && self->dev->Check())
        BSTSingletonSDMBase_pinstanceS_ControlMap->flag = 1;
    else
        BSTSingletonSDMBase_pinstanceS_ControlMap->flag = 0;
    return self;
}
}   // namespace ns_BSInputDeviceManager_ctor

// @f4 0x141b2bdb0  bsdevices/BSInputDeviceManager.cpp:50
namespace ns_BSInputDeviceManager_dtor {
extern "C" void BSInputEventQueue_dtor(void* ptr);
extern "C" void* BSTSingletonSDMBase_pinstanceS_BSInputEventQueue;
extern "C" void* BSTSingletonSDMBase_pinstanceS_BSInputDeviceManager;

struct BSInputDeviceManager {
    uint8_t unk00[8];
    void* slots[5];
};

extern "C" void BSInputDeviceManager_dtor(BSInputDeviceManager* self)
{
    void* p = BSTSingletonSDMBase_pinstanceS_BSInputEventQueue;
    if (p != nullptr) {
        BSInputEventQueue_dtor(p);
        BSTSingletonSDMBase_pinstanceS_BSInputEventQueue = nullptr;
    }
    void** slot = &self->slots[0];
    uint64_t count = 5;
    do {
        void* obj = *slot;
        if (obj != nullptr) {
            reinterpret_cast<BSInputDevice*>(obj)->Shutdown();
            void* obj2 = *slot;
            if (obj2 != nullptr) {
                delete reinterpret_cast<BSInputDevice*>(obj2);
            }
            *slot = nullptr;
        }
        ++slot;
    } while (--count);
    BSTSingletonSDMBase_pinstanceS_BSInputDeviceManager = nullptr;
}
}   // namespace ns_BSInputDeviceManager_dtor

// @f4 0x141b2be30  bsdevices/BSInputDeviceManager.cpp:79

void Rumble_Update(float timeDelta); // polls the remaining input sources

// src: RTTI
class BSInputDeviceManager
{
public:
    void PollInputDevices(float timeDelta);

    uint64_t       unk00;
    BSInputDevice* devices[5]; // 0x08
    uint8_t        unk30[5];
    bool           enabled;    // 0x35
};

// Polls every device, then the other input sources, while enabled.
void BSInputDeviceManager::PollInputDevices(float timeDelta)
{
    if (enabled)
    {
        for (int i = 0; i < 5; ++i)
        {
            if (devices[i])
            {
                devices[i]->Poll(timeDelta);
            }
        }
        Rumble_Update(timeDelta);
    }
}

// @f4 0x141b2bea0  bsdevices/BSInputDeviceManager.cpp:114
extern "C" bool BSInputDevice_GetButtonNameFromID(void* self, uint32_t index, void* arg);

extern "C" bool BSInputDeviceManager_GetButtonNameFromID(void* self, int32_t index, uint32_t arg, void* ptr)
{
    void* entry = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + (static_cast<int64_t>(index) * 8) + 8);
    if (entry != nullptr) {
        if (BSInputDevice_GetButtonNameFromID(entry, arg, ptr)) {
            return true;
        }
    }
    return false;
}

// @f4 0x141b2bee0  bsdevices/BSInputDeviceManager.cpp:123
int BSInputDevice_GetButtonIDFromName(void* slot, void* value);

// src: reasoned layout: slots from +8
struct Table {
    void* unk00;     // 00
    void* slots[1];  // 08
};

// src: reasoned; BSInputDevice_GetButtonIDFromName on slot i with the value, or -1 for an empty slot. Name unknown.
int BSInputDeviceManager_GetButtonIDFromName(const Table* table, int i, void* value)
{
    void* slot = table->slots[i];
    if (slot) {
        return BSInputDevice_GetButtonIDFromName(slot, value);
    }
    return -1;
}

// @f4 0x141b2bf00  bsdevices/BSInputDeviceManager.cpp:133
extern "C" bool BSInputDevice_GetKeyCodeFromID(void* self, uint32_t index, void* arg);

extern "C" bool BSInputDeviceManager_GetKeyCodeFromID(void* self, int32_t index, uint32_t arg, void* ptr)
{
    void* entry = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + (static_cast<int64_t>(index) * 8) + 8);
    if (entry != nullptr) {
        if (BSInputDevice_GetKeyCodeFromID(entry, arg, ptr)) {
            return true;
        }
    }
    return false;
}

// @f4 0x141b2bf40  bsdevices/BSInputDeviceManager.cpp:139
namespace ns_BSInputDeviceManager_QUsingGamepad {
// Answers a yes/no question.  src: reasoned name
struct BSInputDevice {
    virtual void Initialize();
    virtual void Poll();
    virtual void Shutdown();
    virtual bool Check() = 0;  // vtable +0x18
};

// An object with an optional part at +0x18.  src: reasoned name
struct BSInputDeviceManager {
    char unknown000[0x18];
    BSInputDevice* part;

    bool BSInputDeviceManager_QUsingGamepad() const;
};

// True when there is a part and it says yes.
bool BSInputDeviceManager::BSInputDeviceManager_QUsingGamepad() const
{
    return part && part->Check();
}
}   // namespace ns_BSInputDeviceManager_QUsingGamepad

// @f4 0x141b2bf70  bsdevices/BSInputDeviceManager.cpp:155
namespace ns_BSInputDeviceManager_IsGamepadConnected {
// Answers a yes/no question.  src: reasoned name
struct BSInputDevice {
    virtual void Initialize();
    virtual void Poll();
    virtual void Shutdown();
    virtual bool Check() = 0;  // vtable +0x18
};

// An object with an optional part at +0x18.  src: reasoned name
struct BSInputDeviceManager {
    char unknown000[0x18];
    BSInputDevice* part;

    bool BSInputDeviceManager_IsGamepadConnected() const;
};

// True when there is a part and it says yes.
bool BSInputDeviceManager::BSInputDeviceManager_IsGamepadConnected() const
{
    return part && part->Check();
}
}   // namespace ns_BSInputDeviceManager_IsGamepadConnected

// @f4 0x141b2bfa0  bsdevices/BSInputDeviceManager.cpp:162
namespace ns_BSInputDeviceManager_IsDebugGamepadConnected {
// Answers a yes/no question.  src: reasoned name
struct BSInputDevice {
    virtual void Initialize();
    virtual void Poll();
    virtual void Shutdown();
    virtual bool Check() = 0;  // vtable +0x18
};

// An object with an optional part at +0x20.  src: reasoned name
struct BSInputDeviceManager {
    char unknown000[0x20];
    BSInputDevice* part;

    bool BSInputDeviceManager_IsDebugGamepadConnected() const;
};

// True when there is a part and it says yes.
bool BSInputDeviceManager::BSInputDeviceManager_IsDebugGamepadConnected() const
{
    return part && part->Check();
}
}   // namespace ns_BSInputDeviceManager_IsDebugGamepadConnected

// @f4 0x141b2bfd0  bsdevices/BSInputDeviceManager.cpp:147
namespace ns_BSInputDeviceManager_QGamepad {
class BSGamepadDevice;
struct BSInputDeviceManager {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    void* unk18;
    void* QGamepad();
};

void* BSInputDeviceManager::QGamepad() {
    return unk18;
}
}   // namespace ns_BSInputDeviceManager_QGamepad

// @f4 0x141b2bfe0  bsdevices/BSInputDeviceManager.cpp:148
namespace ns_BSInputDeviceManager_QDebugGamepad {
class BSGamepadDevice;
struct BSInputDeviceManager {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
    void* QDebugGamepad();
};

void* BSInputDeviceManager::QDebugGamepad() {
    return unk20;
}
}   // namespace ns_BSInputDeviceManager_QDebugGamepad

// @f4 0x141b2bff0  bsdevices/BSInputDeviceManager.cpp:150
namespace ns_BSInputDeviceManager_QKeyboard {
class BSKeyboardDevice;
struct BSInputDeviceManager {
    uint64_t unk00;
    void* unk08;
    void* QKeyboard();
};

void* BSInputDeviceManager::QKeyboard() {
    return unk08;
}
}   // namespace ns_BSInputDeviceManager_QKeyboard

// @f4 0x141b2c000  bsdevices/BSInputDeviceManager.cpp:151
namespace ns_BSInputDeviceManager_QVkeyboard {
class BSVirtualKeyboardDevice;
struct BSInputDeviceManager {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void* unk28;
    void* QVkeyboard();
};

void* BSInputDeviceManager::QVkeyboard() {
    return unk28;
}
}   // namespace ns_BSInputDeviceManager_QVkeyboard

// @f4 0x141b2c010  bsdevices/BSInputDeviceManager.cpp:149
namespace ns_BSInputDeviceManager_QMouse {
class BSMouseDevice;
struct BSInputDeviceManager {
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
    void* QMouse();
};

void* BSInputDeviceManager::QMouse() {
    return unk10;
}
}   // namespace ns_BSInputDeviceManager_QMouse

// @f4 0x141b2c020  bsdevices/BSInputDeviceManager.cpp:169
class Device {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
};

struct Manager {
    void* vtable;                    // 00
    Device* devices[5];    // 08
};

// src: reasoned; runs slot 5 on each of the five devices that exist. Name unknown.
void BSInputDeviceManager_ClearInputState(Manager* manager)
{
    for (int i = 0; i < 5; ++i) {
        Device* device = manager->devices[i];
        if (device) {
            device->Slot05();
        }
    }
}

// @f4 0x141b2c060  bsdevices/BSInputDeviceManager.cpp:180
namespace ns_BSInputDeviceManager_ProcessGamepadEnabledChange {
extern unsigned char bGamepadEnable_G_uValue_str;

// src: reasoned layout: a pending byte at +0x33 and its flag at +0x34
struct BSInputDeviceManager {
    char unk00[0x33];
    unsigned char bQueuedGamepadEnableValue;  // 33
    bool bValueQueued;         // 34
    void ProcessGamepadEnabledChange();
};

// src: reasoned; publishes the pending byte to the global once. Name unknown.
void BSInputDeviceManager::ProcessGamepadEnabledChange()
{
    if (bValueQueued) {
        bGamepadEnable_G_uValue_str = bQueuedGamepadEnableValue;
        bValueQueued = false;
    }
}
}   // namespace ns_BSInputDeviceManager_ProcessGamepadEnabledChange

// @f4 0x141b2c080  bsdevices/BSInputDeviceManager.cpp:194
namespace ns_BSInputDeviceManager_SetInputDeviceLightState {
extern uint32_t iGamepadLight_PowerArmorLightR_uValue_str;
extern uint32_t iGamepadLight_PowerArmorLightG_uValue_str;
extern uint32_t iGamepadLight_PowerArmorLightB_uValue_str;
extern uint32_t iGamepadLight_PowerArmorR_uValue_str;
extern uint32_t iGamepadLight_PowerArmorG_uValue_str;
extern uint32_t iGamepadLight_PowerArmorB_uValue_str;
extern uint32_t iGamepadLight_PipboyLightR_uValue_str;
extern uint32_t iGamepadLight_PipboyLightG_uValue_str;
extern uint32_t iGamepadLight_PipboyLightB_uValue_str;

struct ConfigTriple {
    uint32_t first;
    uint32_t second;
    uint32_t third;
};

struct BSGamepadDevice {
    virtual void Initialize() = 0;
    virtual void Poll() = 0;
    virtual void Shutdown() = 0;
    virtual bool IsConnected() = 0;
    virtual void unk20() = 0;
    virtual void ClearInputState() = 0;
    virtual void SetVibration() = 0;
    virtual void SetDirectionRepeatRates() = 0;
    virtual void RestoreDirectionRepeatRates() = 0;
    virtual void SetDeviceLight(ConfigTriple* value) = 0;
    virtual void ResetDeviceLight() = 0;
};

struct BSInputDeviceManager {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    BSGamepadDevice* iface;
    uint64_t unk20;
    uint64_t unk28;
    uint8_t flags[3];
    void SetInputDeviceLightState(int index, bool value);
};

void BSInputDeviceManager::SetInputDeviceLightState(int aeLightState, bool abBeginState)
{
    if (iface == 0)
        return;

    if (!iface->IsConnected())
        return;

    flags[aeLightState] = abBeginState;

    int count = 0;
    for (int i = 0; i < 3; ++i) {
        if (flags[i] != 0) {
            ConfigTriple aiColorA = {};
            switch (count) {
            case 0:
                aiColorA.first = iGamepadLight_PowerArmorLightR_uValue_str;
                aiColorA.second = iGamepadLight_PowerArmorLightG_uValue_str;
                aiColorA.third = iGamepadLight_PowerArmorLightB_uValue_str;
                break;
            case 1:
                aiColorA.first = iGamepadLight_PowerArmorR_uValue_str;
                aiColorA.second = iGamepadLight_PowerArmorG_uValue_str;
                aiColorA.third = iGamepadLight_PowerArmorB_uValue_str;
                break;
            case 2:
                aiColorA.first = iGamepadLight_PipboyLightR_uValue_str;
                aiColorA.second = iGamepadLight_PipboyLightG_uValue_str;
                aiColorA.third = iGamepadLight_PipboyLightB_uValue_str;
                break;
            }
            iface->SetDeviceLight(&aiColorA);
            return;
        }
        ++count;
    }

    return iface->ResetDeviceLight();
}
}   // namespace ns_BSInputDeviceManager_SetInputDeviceLightState

// @f4 0x141b2c180  bsdevices/BSInputDeviceManager.cpp:57
namespace ns_BSInputDeviceManager_CreateInputDevices {
uint64_t BSInputDeviceFactory_CreateInputDevice(uint32_t);
class BSInputDevice {
public:

    virtual uint64_t Initialize() = 0;
};

void BSInputDeviceManager_CreateInputDevices(uint64_t self)
{
    const uint64_t callResult151 = BSInputDeviceFactory_CreateInputDevice(ID_KEYBOARD);
    *reinterpret_cast<uint64_t*>(self + 0x8) = callResult151;
    const uint64_t callResult291 = BSInputDeviceFactory_CreateInputDevice(ID_VIRTUAL_KEYBOARD);
    *reinterpret_cast<uint64_t*>(self + 0x28) = callResult291;
    const uint64_t callResult431 = BSInputDeviceFactory_CreateInputDevice(ID_MOUSE);
    *reinterpret_cast<uint64_t*>(self + 0x10) = callResult431;
    const uint64_t callResult571 = BSInputDeviceFactory_CreateInputDevice(ID_GAMEPAD);
    *reinterpret_cast<uint64_t*>(self + 0x18) = callResult571;
    const uint64_t callResult711 = BSInputDeviceFactory_CreateInputDevice(ID_GAMEPAD);
    *reinterpret_cast<uint64_t*>(self + 0x20) = callResult711;
    uint64_t loopValue1 = callResult711;
    uint64_t loopValue2 = static_cast<uint64_t>(0);
    for (;;) {
        const uint64_t value821 = *reinterpret_cast<const uint64_t*>(self + (loopValue2 * 8) + 0x8);
        if (!(value821 == 0)) {
            if (!(loopValue2 != 3)) {
                const uint64_t value961 = *reinterpret_cast<const uint64_t*>(self + 0x20);
                loopValue1 = value961;
                *reinterpret_cast<uint32_t*>(loopValue1 + 0xa8) = 1;
            }
            const uint64_t value1101 = *reinterpret_cast<const uint64_t*>(self + (loopValue2 * 8) + 0x8);
            const uint64_t value1151 = *reinterpret_cast<const uint64_t*>(value1101);
            loopValue1 = value1151;
            const uint64_t callResult1181 = reinterpret_cast<BSInputDevice*>(value1101)->Initialize();
            loopValue1 = callResult1181;
        }
        loopValue2 = (loopValue2 + 1);
        if (!(static_cast<int64_t>(loopValue2) < static_cast<int64_t>(5))) {
            break;
        }
    }
}
}   // namespace ns_BSInputDeviceManager_CreateInputDevices

// @f4 0x141b2c220  bsdevices/BSInputDeviceManager.cpp:96
namespace ns_BSInputDeviceManager_DestroyInputDevices {
struct BSInputDeviceManager {
    uint8_t unk00[8];
    void* slots[5];
};

extern "C" void BSInputDeviceManager_DestroyInputDevices(BSInputDeviceManager* self)
{
    void** slot = &self->slots[0];
    uint64_t count = 5;
    do {
        void* obj = *slot;
        if (obj != nullptr) {
            void** vtable = *reinterpret_cast<void***>(obj);
            reinterpret_cast<BSInputDevice*>(obj)->Shutdown();
            obj = *slot;
            if (obj != nullptr) {
                vtable = *reinterpret_cast<void***>(obj);
                delete reinterpret_cast<BSInputDevice*>(obj);
            }
            *slot = nullptr;
        }
        ++slot;
    } while (--count);
}
}   // namespace ns_BSInputDeviceManager_DestroyInputDevices

// @f4 0x141b2c850  bsdevices/BSInputEvent.h:171
namespace ns_CursorMoveEvent_ctor {
extern void* CursorMoveEvent_vftable[]; // ??_7CursorMoveEvent@@6B@

void IDEvent_ctor(void* event); // base constructor

// A pointer-sized handle, cleared by value-initialisation.
struct Handle
{
    void* value;
};

// src: RTTI
class CursorMoveEvent
{
public:
    CursorMoveEvent* CursorMoveEvent_ctor(); // constructor

    void**   vtable; // 0x00
    uint32_t eDevice;  // 0x08
    uint32_t _DeviceID;
    uint32_t eEventType;  // 0x10
    uint8_t  unk14[0x1c];
    uint32_t iIDCode;  // 0x30
    uint32_t unk34;
    Handle unk38; // 0x38
};

CursorMoveEvent* CursorMoveEvent::CursorMoveEvent_ctor()
{
    IDEvent_ctor(this);
    vtable = CursorMoveEvent_vftable;
    eDevice = 1;
    unk38 = Handle();
    eEventType = 2;
    iIDCode = 0xa00;
    return this;
}
}   // namespace ns_CursorMoveEvent_ctor

// @f4 0x141b2c8d0  bsdevices/BSInputEvent.h:243
namespace ns_KinectEvent_ctor {

struct KinectEvent
{
	void** pVtable;
	unsigned int eDevice;
	char pad0c[0x4];
	unsigned int eEventType;
	char pad14[0x24];
	BSFixedString strHeard;
};
void IDEvent_ctor(KinectEvent* apThis);
extern void* KinectEvent_vftable[];
void BSFixedString_ctor(void* apThis);

KinectEvent* KinectEvent_ctor(KinectEvent* apThis)
{
	IDEvent_ctor(apThis);
	apThis->pVtable = KinectEvent_vftable;
	BSFixedString_ctor(&apThis->strHeard);
	apThis->eDevice = ID_KINECT;
	apThis->eEventType = IET_KINECT;
	return apThis;
}
}   // namespace ns_KinectEvent_ctor

// @f4 0x141b2c910  bsdevices/BSInputEvent.h:155
namespace ns_MouseMoveEvent_ctor {
extern void* MouseMoveEvent_vftable[]; // ??_7MouseMoveEvent@@6B@

void IDEvent_ctor(void* event); // base constructor

// A pointer-sized handle, cleared by value-initialisation.
struct Handle
{
    void* value;
};

// src: RTTI
class MouseMoveEvent
{
public:
    MouseMoveEvent* MouseMoveEvent_ctor(); // constructor

    void**   vtable; // 0x00
    uint32_t eDevice;  // 0x08
    uint32_t _DeviceID;
    uint32_t eEventType;  // 0x10
    uint8_t  unk14[0x1c];
    uint32_t iIDCode;  // 0x30
    uint32_t unk34;
    Handle unk38; // 0x38
};

MouseMoveEvent* MouseMoveEvent::MouseMoveEvent_ctor()
{
    IDEvent_ctor(this);
    vtable = MouseMoveEvent_vftable;
    eDevice = 1;
    unk38 = Handle();
    eEventType = 1;
    iIDCode = 0xa00;
    return this;
}
}   // namespace ns_MouseMoveEvent_ctor

// @f4 0x141b2c950  bsdevices/BSInputEvent.h:197
namespace ns_ThumbstickEvent_ctor {
struct ThumbstickEvent
{
	void** pVtable;
	unsigned int eDevice;
	char pad0c[0x4];
	unsigned int eEventType;
	char pad14[0x24];
	unsigned __int64 u38;
	unsigned __int64 u40;
};
extern void* ThumbstickEvent_vftable[];
void IDEvent_ctor(ThumbstickEvent* apThis);

ThumbstickEvent* ThumbstickEvent_ctor(ThumbstickEvent* apThis)
{
	IDEvent_ctor(apThis);
	apThis->pVtable = ThumbstickEvent_vftable;
	apThis->eDevice = ID_GAMEPAD;
	apThis->u38 = 0;
	apThis->u40 = 0;
	apThis->eEventType = IET_THUMBSTICK;
	return apThis;
}
}   // namespace ns_ThumbstickEvent_ctor

// @f4 0x141b2c9f0
namespace ns_BSInputEventQueue_dtor {
extern "C" void BSFixedString_dtor(void* self);
extern "C" void* InputEvent_vftable;
extern "C" void* BSTSingletonSDMBase_pinstanceS_BSInputEventQueue;

struct BSInputEventQueue {
    uint8_t unk00[0x788];
};

extern "C" void BSInputEventQueue_dtor(BSInputEventQueue* self)
{
    uint8_t* base = reinterpret_cast<uint8_t*>(self);
    void* vft = &InputEvent_vftable;

    uint8_t* rbx = base + 0xf00;
    int esi = 2;
    do {
        rbx -= 0x40;
        BSFixedString_dtor(rbx + 0x10);
        BSFixedString_dtor(rbx);
        --esi;
        *reinterpret_cast<void**>(rbx - 0x28) = vft;
    } while (esi >= 0);

    uint8_t* rax = base + 0xe18;
    int ecx = 2;
    do {
        --ecx;
        rax -= 0x30;
        *reinterpret_cast<void**>(rax) = vft;
    } while (ecx >= 0);

    rbx = base + 0xd88;
    esi = 5;
    do {
        rbx -= 0x48;
        BSFixedString_dtor(rbx + 0x28);
        --esi;
        *reinterpret_cast<void**>(rbx) = vft;
    } while (esi >= 0);

    rbx = base + 0xbd8;
    esi = 2;
    do {
        rbx -= 0x40;
        BSFixedString_dtor(rbx + 0x28);
        --esi;
        *reinterpret_cast<void**>(rbx) = vft;
    } while (esi >= 0);

    rbx = base + 0xb18;
    int edi = 2;
    do {
        rbx -= 0x40;
        BSFixedString_dtor(rbx + 0x28);
        --edi;
        *reinterpret_cast<void**>(rbx) = vft;
    } while (edi >= 0);

    rax = base + 0xa58;
    ecx = 0xe;
    do {
        --ecx;
        rax -= 0x30;
        *reinterpret_cast<void**>(rax) = vft;
    } while (ecx >= 0);

    rbx = base + 0x788;
    edi = 0x1d;
    do {
        rbx -= 0x40;
        BSFixedString_dtor(rbx + 0x28);
        --edi;
        *reinterpret_cast<void**>(rbx) = vft;
    } while (edi >= 0);

    BSTSingletonSDMBase_pinstanceS_BSInputEventQueue = nullptr;
}
}   // namespace ns_BSInputEventQueue_dtor

// @f4 0x141b2cb40
namespace ns_CursorMoveEvent_dtor {
struct BSFixedString
{
    ~BSFixedString();
};

struct InputEvent
{
    virtual ~InputEvent() {}
    uint8_t unknown008[0x20];
};

struct CursorMoveEvent : InputEvent
{
    BSFixedString strUserEvent;
};

void CursorMoveEvent_dtor(CursorMoveEvent* event)
{
    event->strUserEvent.~BSFixedString();
    event->InputEvent::~InputEvent();
}
}   // namespace ns_CursorMoveEvent_dtor

// @f4 0x141b2cb80
namespace ns_KinectEvent_dtor {
// The engine's fixed string; only its destructor is used here.  src: RTTI
class BSFixedString {
public:
    ~BSFixedString();

    void* m_data;
};

// The input event object whose two strings are released.  src: reasoned name
struct InputEvent {
    void* m_vtbl;           // +0x00
    uint8_t m_pad08[0x20];
    BSFixedString m_str28;  // +0x28
    uint8_t m_pad30[8];
    BSFixedString m_str38;  // +0x38
};

// The base input-event vtable.  src: RTTI
extern "C" uint8_t InputEvent_vftable[];

// Releases the two strings and installs the base event's vtable.
// src: reasoned name
void DestroyInputEvent(InputEvent* self)
{
    self->m_str38.~BSFixedString();
    self->m_str28.~BSFixedString();
    self->m_vtbl = InputEvent_vftable;
}
}   // namespace ns_KinectEvent_dtor

// @f4 0x141b2cbb0
namespace ns_MouseMoveEvent_dtor {
struct BSFixedString
{
    ~BSFixedString();
};

struct InputEvent
{
    virtual ~InputEvent() {}
    uint8_t unknown008[0x20];
};

struct MouseMoveEvent : InputEvent
{
    BSFixedString strUserEvent;
};

void MouseMoveEvent_dtor(MouseMoveEvent* event)
{
    event->strUserEvent.~BSFixedString();
    event->InputEvent::~InputEvent();
}
}   // namespace ns_MouseMoveEvent_dtor

// @f4 0x141b2cbe0
namespace ns_ThumbstickEvent_dtor {
struct BSFixedString
{
    ~BSFixedString();
};

struct InputEvent
{
    virtual ~InputEvent() {}
    uint8_t unknown008[0x20];
};

struct ThumbstickEvent : InputEvent
{
    BSFixedString strUserEvent;
};

void ThumbstickEvent_dtor(ThumbstickEvent* event)
{
    event->strUserEvent.~BSFixedString();
    event->InputEvent::~InputEvent();
}
}   // namespace ns_ThumbstickEvent_dtor

// @f4 0x141b2cc10
namespace ns_BSInputEventQueue_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSInputEventQueue_dtor(void*, int);

void* BSInputEventQueue_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSInputEventQueue_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSInputEventQueue_scalar_deleting_dtor

// @f4 0x141b2cc70
namespace ns_CharacterEvent_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed


// src: RTTI (.?AVCharacterEvent@@)
class CharacterEvent : public InputEvent {
public:
    virtual ~CharacterEvent() {}
};

// src: RTTI (slot 0 of CharacterEvent's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CharacterEvent* object, unsigned int flags)
{
    object->CharacterEvent::~CharacterEvent();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CharacterEvent_scalar_deleting_dtor

// @f4 0x141b2ccc0
namespace ns_CursorMoveEvent_scalar_deleting_dtor {
extern "C" void BSFixedString_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" void* InputEvent_vftable;
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" char MemoryManager_Instance_cbuffer;

extern "C" InputEvent* CursorMoveEvent_scalar_deleting_dtor(InputEvent* self, uint32_t flags)
{
    BSFixedString_dtor(reinterpret_cast<uint8_t*>(self) + 0x28);
    self->vtable = &InputEvent_vftable;
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, false);
    }
    return self;
}
}   // namespace ns_CursorMoveEvent_scalar_deleting_dtor

// @f4 0x141b2cd30
namespace ns_DeviceConnectEvent_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed


// src: RTTI (.?AVDeviceConnectEvent@@)
class DeviceConnectEvent : public InputEvent {
public:
    virtual ~DeviceConnectEvent() {}
};

// src: RTTI (slot 0 of DeviceConnectEvent's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(DeviceConnectEvent* object, unsigned int flags)
{
    object->DeviceConnectEvent::~DeviceConnectEvent();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_DeviceConnectEvent_scalar_deleting_dtor

// @f4 0x141b2cd80
namespace ns_KinectEvent_scalar_deleting_dtor {
extern "C" void BSFixedString_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" void* InputEvent_vftable;
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" int MemoryManager_Instance_cbuffer;


extern "C" InputEvent* KinectEvent_scalar_deleting_dtor(InputEvent* self, int flags)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    BSFixedString_dtor(p + 0x38);
    BSFixedString_dtor(p + 0x28);
    self->vtable = &InputEvent_vftable;
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, false);
    }
    return self;
}
}   // namespace ns_KinectEvent_scalar_deleting_dtor

// @f4 0x141b2cdf0
namespace ns_MouseMoveEvent_scalar_deleting_dtor {
extern "C" void BSFixedString_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" void* InputEvent_vftable;
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" char MemoryManager_Instance_cbuffer;

extern "C" InputEvent* MouseMoveEvent_scalar_deleting_dtor(InputEvent* self, uint32_t flags)
{
    BSFixedString_dtor(reinterpret_cast<uint8_t*>(self) + 0x28);
    self->vtable = &InputEvent_vftable;
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, false);
    }
    return self;
}
}   // namespace ns_MouseMoveEvent_scalar_deleting_dtor

// @f4 0x141b2ce60
namespace ns_ThumbstickEvent_scalar_deleting_dtor {
extern "C" void BSFixedString_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" void* InputEvent_vftable;
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" char MemoryManager_Instance_cbuffer;

extern "C" InputEvent* ThumbstickEvent_scalar_deleting_dtor(InputEvent* self, uint32_t flags)
{
    BSFixedString_dtor(reinterpret_cast<uint8_t*>(self) + 0x28);
    self->vtable = &InputEvent_vftable;
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, false);
    }
    return self;
}
}   // namespace ns_ThumbstickEvent_scalar_deleting_dtor

// @f4 0x141b2cf00  bscore/bstsingleton.h:184
namespace ns_BSTSingletonSDM_BSInputEventQueue_BSTSingletonSDMOpStaticBuffer_InitSDM {
extern unsigned char BSTSingletonSDMOpStaticBuffer_BSInputEventQueue_QBuffer_cBuffer[];
extern void* BSTSingletonSDMBase_pinstanceS_BSInputEventQueue;
void* BSInputEventQueue_ctor(void*);

void BSTSingletonSDM_BSInputEventQueue_BSTSingletonSDMOpStaticBuffer_InitSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_BSInputEventQueue == 0)
    {
        BSTSingletonSDMBase_pinstanceS_BSInputEventQueue = BSInputEventQueue_ctor(BSTSingletonSDMOpStaticBuffer_BSInputEventQueue_QBuffer_cBuffer);
    }
}
}   // namespace ns_BSTSingletonSDM_BSInputEventQueue_BSTSingletonSDMOpStaticBuffer_InitSDM

// @f4 0x141b2cf30  bscore/bstsingleton.h:101
namespace ns_BSTSingletonSDMBase_InitSDM_BSInputEventQueue {
extern unsigned char BSTSingletonSDMOpStaticBuffer_BSInputEventQueue_QBuffer_cBuffer[];
extern void* BSTSingletonSDMBase_pinstanceS_BSInputEventQueue;
void* BSInputEventQueue_ctor(void*);

void BSTSingletonSDMBase_InitSDM_BSInputEventQueue()
{
    if (BSTSingletonSDMBase_pinstanceS_BSInputEventQueue == 0)
    {
        BSTSingletonSDMBase_pinstanceS_BSInputEventQueue = BSInputEventQueue_ctor(BSTSingletonSDMOpStaticBuffer_BSInputEventQueue_QBuffer_cBuffer);
    }
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_BSInputEventQueue

// @f4 0x141b2cf60  bscore/bstsingleton.h:197
extern void* BSTSingletonSDMBase_pinstanceS_BSInputEventQueue;
void BSInputEventQueue_dtor(void*);

void BSTSingletonSDM_BSInputEventQueue_BSTSingletonSDMOpStaticBuffer_KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_BSInputEventQueue != 0)
    {
        BSInputEventQueue_dtor(BSTSingletonSDMBase_pinstanceS_BSInputEventQueue);
        BSTSingletonSDMBase_pinstanceS_BSInputEventQueue = 0;
    }
}

// @f4 0x141b2cf90  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_BSInputEventQueue {
extern void* BSTSingletonSDMBase_pinstanceS_BSInputEventQueue;
void BSInputEventQueue_dtor(void*);

void BSTSingletonSDMBase_KillSDM_BSInputEventQueue()
{
    if (BSTSingletonSDMBase_pinstanceS_BSInputEventQueue != 0)
    {
        BSInputEventQueue_dtor(BSTSingletonSDMBase_pinstanceS_BSInputEventQueue);
        BSTSingletonSDMBase_pinstanceS_BSInputEventQueue = 0;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_BSInputEventQueue
