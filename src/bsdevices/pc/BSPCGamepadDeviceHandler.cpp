// Functions of bsdevices/pc/BSPCGamepadDeviceHandler in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include <windows.h>
#include <stdio.h>
#include <string.h>
#include <stdint.h>
#include "shared/DispatchObject.h"

// @f4 0x141b31b20  bsdevices/pc/BSPCGamepadDeviceHandler.cpp:25
namespace ns_BSPCGamepadDeviceHandler_ctor {
struct BSPCGamepadDeviceHandler
{
	void** pVtable;
	char pad08[0xa8];
	unsigned __int64 pCurrentPCGamePadDelegate;
};
extern void* BSPCGamepadDeviceHandler_vftable[];
void BSGamepadDevice_ctor(BSPCGamepadDeviceHandler* apThis);

BSPCGamepadDeviceHandler* BSPCGamepadDeviceHandler_ctor(BSPCGamepadDeviceHandler* apThis)
{
	BSGamepadDevice_ctor(apThis);
	apThis->pVtable = BSPCGamepadDeviceHandler_vftable;
	apThis->pCurrentPCGamePadDelegate = 0;
	return apThis;
}
}   // namespace ns_BSPCGamepadDeviceHandler_ctor

// @f4 0x141b31b60  bsdevices/pc/BSPCGamepadDeviceHandler.cpp:29
namespace ns_BSPCGamepadDeviceHandler_dtor {
// Vtables of the handler and its base class.  src: RTTI (class keys)
extern "C" char BSPCGamepadDeviceHandler_vftable[];   // ??_7BSPCGamepadDeviceHandler@@6B@
extern "C" char BSInputDevice_vftable[];   // ??_7BSInputDevice@@6B@

// Releases the gamepad device at +0xb0.  src: reasoned name
struct BSPCGamepadDeviceDelegate;

struct DeviceVtbl {
    void* pad000[4];                       // +0x00 .. +0x1f
    void (*release)(BSPCGamepadDeviceDelegate* self, int mode);   // +0x20
};

struct BSPCGamepadDeviceDelegate {
    DeviceVtbl* vtable;
};

// Destroys the object's base state.  src: reasoned name
void BSInputDevice_ClearButtonMap(void* self);

// Destroys the member at +0x48.  src: reasoned name
void BSTScatterTableBase_dtor_BSFixedStringCS_uint(void* member);

// Destroys the member at +0x18.  src: reasoned name
void BSTScatterTableBase_dtor_BSInputDevice(void* member);

// Gamepad device handler object.  src: reasoned name
struct BSPCGamepadDeviceHandler {
    void** vtable;          // +0
    char pad008[0xa8];
    BSPCGamepadDeviceDelegate* pCurrentPCGamePadDelegate;         // +0xb0
};

// Tears the gamepad handler down.  src: reasoned name
void BSPCGamepadDeviceHandler_dtor(BSPCGamepadDeviceHandler* self)
{
    self->vtable = (void**)BSPCGamepadDeviceHandler_vftable;

    BSPCGamepadDeviceDelegate* device = self->pCurrentPCGamePadDelegate;
    if (device)
        device->vtable->release(device, 1);

    self->vtable = (void**)BSInputDevice_vftable;
    BSInputDevice_ClearButtonMap(self);
    BSTScatterTableBase_dtor_BSFixedStringCS_uint((char*)self + 0x48);
    BSTScatterTableBase_dtor_BSInputDevice((char*)self + 0x18);
}
}   // namespace ns_BSPCGamepadDeviceHandler_dtor

// @f4 0x141b31bc0  bsdevices/pc/BSPCGamepadDeviceHandler.cpp:38
namespace ns_BSPCGamepadDeviceHandler_Initialize {
class BSPCGamepadDeviceHandler {
public:
    virtual void Initialize();
    virtual void Poll();
    virtual void Shutdown();
    virtual void IsConnected();
    virtual void Slot04();
    virtual void ClearInputState();
    virtual void SetVibration();
    virtual void SetDirectionRepeatRates();
    virtual void RestoreDirectionRepeatRates();
    virtual void SetDeviceLight();
    virtual void ResetDeviceLight();
    virtual void IsRemoteController();
    virtual void NormalizeThumbstickValue();
    virtual void DoEnableListeningMode();
    virtual void FindConnectedGamepadID();
};

void scePadInit(BSPCGamepadDeviceHandler* object);

// src: reasoned; scePadInit, then vtable slot 14. Name unknown.
void BSPCGamepadDeviceHandler_Initialize(BSPCGamepadDeviceHandler* object)
{
    scePadInit(object);
    object->FindConnectedGamepadID();
}
}   // namespace ns_BSPCGamepadDeviceHandler_Initialize

// @f4 0x141b31bf0  bsdevices/pc/BSPCGamepadDeviceHandler.cpp:50
// src: reasoned layout from this function: the gamepad device (slot 3 says it is connected, slot 1 polls it)
class GamepadDevice {
public:
    virtual void v00();
    virtual void v01(float time);
    virtual void v02();
    virtual bool v03();

    uint32_t unk08;
    int32_t userIndex;   // 0C
    uint8_t unk10[0x9c];
    bool enabled;        // AC
};

// src: RTTI (.?AVBSPCGamepadDeviceHandler@@, a BSInputDevice); fields from this function; slot 14 resets it
class BSPCGamepadDeviceHandlerView {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();

    uint32_t unk08;
    int32_t userIndex;      // 0C
    uint8_t unk10[0x9c];
    bool enabled;           // AC
    uint8_t unkAD[3];
    GamepadDevice* device;  // B0
};

extern bool bGamepadEnable_G_uValue_str;   // whether gamepad input is allowed

// src: RTTI (slot 1 of BSPCGamepadDeviceHandler's vtable); the function's name is not known. Copies the enabled flag
// and user index to the device, resets the handler (slot 14) unless it is enabled with a user and input is allowed,
// and polls a connected device with the frame time.
void BSPCGamepadDeviceHandler_Poll(BSPCGamepadDeviceHandlerView* handler, float time)
{
    if (handler->device) {
        handler->device->enabled = handler->enabled;
        handler->device->userIndex = handler->userIndex;
    }
    if (!handler->enabled || handler->userIndex == -1 || !bGamepadEnable_G_uValue_str) {
        handler->v14();
    }
    if (handler->device && handler->device->v03() && bGamepadEnable_G_uValue_str) {
        handler->device->v01(time);
    }
}

// @f4 0x141b31c90  bsdevices/pc/BSPCGamepadDeviceHandler.cpp:73
namespace ns_BSPCGamepadDeviceHandler_Shutdown {
struct Arg;
// Takes the forwarded argument.  src: reasoned name
struct BSPCGamepadDeviceDelegate {
    virtual void Initialize();
    virtual void Poll();
    virtual void Handle(Arg* arg) = 0;  // vtable +0x10
};

// An object with an optional part at +0xb0.  src: reasoned name
struct BSPCGamepadDeviceHandler {
    char unknown000[0xb0];
    BSPCGamepadDeviceDelegate* part;

    void BSPCGamepadDeviceHandler_Shutdown(Arg* arg);
};

// Forwards the argument to the part, if there is one.
void BSPCGamepadDeviceHandler::BSPCGamepadDeviceHandler_Shutdown(Arg* arg)
{
    if (part)
        part->Handle(arg);
}
}   // namespace ns_BSPCGamepadDeviceHandler_Shutdown

// @f4 0x141b31cb0  bsdevices/pc/BSPCGamepadDeviceHandler.cpp:173
namespace ns_BSPCGamepadDeviceHandler_ClearInputState {
// src: RTTI — BSPCGamepadDeviceHandler, virtual function slot 5.
// The forwarded object's slot at vtable +0x28 is modelled as onDeviceChange.
class BSPCGamepadDeviceDelegate {
public:
    virtual void Initialize() {}
    virtual void Poll() {}
    virtual void Shutdown() {}
    virtual void IsConnected() {}
    virtual void slot4() {}
    virtual void onDeviceChange() {}
};

// src: RTTI — BSPCGamepadDeviceHandler stand-in (only the fields this function needs).
class BSPCGamepadDeviceHandler {
public:
    char unk00[0xb0];
    BSPCGamepadDeviceDelegate* target;   // +0xb0

    void ClearInputState();
};

void BSPCGamepadDeviceHandler::ClearInputState() {
    if (target)
        target->onDeviceChange();
}
}   // namespace ns_BSPCGamepadDeviceHandler_ClearInputState

// @f4 0x141b31cd0  bsdevices/pc/BSPCGamepadDeviceHandler.cpp:186
namespace ns_BSPCGamepadDeviceHandler_SetVibration {
struct Arg;
// Takes the forwarded argument.  src: reasoned name
struct BSPCGamepadDeviceDelegate {
    virtual void Initialize();
    virtual void Poll();
    virtual void Shutdown();
    virtual void IsConnected();
    virtual void Unknown04();
    virtual void ClearInputState();
    virtual void Handle(Arg* arg) = 0;  // vtable +0x30
};

// An object with an optional part at +0xb0.  src: reasoned name
struct BSPCGamepadDeviceHandler {
    char unknown000[0xb0];
    BSPCGamepadDeviceDelegate* part;

    void BSPCGamepadDeviceHandler_SetVibration(Arg* arg);
};

// Forwards the argument to the part, if there is one.
void BSPCGamepadDeviceHandler::BSPCGamepadDeviceHandler_SetVibration(Arg* afBigMotor)
{
    if (part)
        part->Handle(afBigMotor);
}
}   // namespace ns_BSPCGamepadDeviceHandler_SetVibration

// @f4 0x141b31f20  bsdevices/pc/BSPCGamepadDeviceHandler.cpp:211
namespace ns_BSPCGamepadDeviceHandler_SetDirectionRepeatRates {
struct Arg;
// Takes the forwarded argument.  src: reasoned name
struct BSPCGamepadDeviceDelegate {
    virtual void Initialize();
    virtual void Poll();
    virtual void Shutdown();
    virtual void IsConnected();
    virtual void Unknown04();
    virtual void ClearInputState();
    virtual void SetVibration();
    virtual void Handle(Arg* arg) = 0;  // vtable +0x38
};

// An object with an optional part at +0xb0.  src: reasoned name
struct BSPCGamepadDeviceHandler {
    char unknown000[0xb0];
    BSPCGamepadDeviceDelegate* part;

    void BSPCGamepadDeviceHandler_SetDirectionRepeatRates(Arg* arg);
};

// Forwards the argument to the part, if there is one.
void BSPCGamepadDeviceHandler::BSPCGamepadDeviceHandler_SetDirectionRepeatRates(Arg* afRepeatShort)
{
    if (part)
        part->Handle(afRepeatShort);
}
}   // namespace ns_BSPCGamepadDeviceHandler_SetDirectionRepeatRates

// @f4 0x141b31f40  bsdevices/pc/BSPCGamepadDeviceHandler.cpp:218
namespace ns_BSPCGamepadDeviceHandler_RestoreDirectionRepeatRates {
struct Arg;
// Takes the forwarded argument.  src: reasoned name
struct BSPCGamepadDeviceDelegate {
    virtual void Initialize();
    virtual void Poll();
    virtual void Shutdown();
    virtual void IsConnected();
    virtual void Unknown04();
    virtual void ClearInputState();
    virtual void SetVibration();
    virtual void SetDirectionRepeatRates();
    virtual void Handle(Arg* arg) = 0;  // vtable +0x40
};

// An object with an optional part at +0xb0.  src: reasoned name
struct BSPCGamepadDeviceHandler {
    char unknown000[0xb0];
    BSPCGamepadDeviceDelegate* part;

    void BSPCGamepadDeviceHandler_RestoreDirectionRepeatRates(Arg* arg);
};

// Forwards the argument to the part, if there is one.
void BSPCGamepadDeviceHandler::BSPCGamepadDeviceHandler_RestoreDirectionRepeatRates(Arg* abLeft)
{
    if (part)
        part->Handle(abLeft);
}
}   // namespace ns_BSPCGamepadDeviceHandler_RestoreDirectionRepeatRates

// @f4 0x141b31f60  bsdevices/pc/BSPCGamepadDeviceHandler.cpp:194
namespace ns_BSPCGamepadDeviceHandler_SetDeviceLight {
struct Arg;
// Takes the forwarded argument.  src: reasoned name
struct BSPCGamepadDeviceDelegate {
    virtual void Initialize();
    virtual void Poll();
    virtual void Shutdown();
    virtual void IsConnected();
    virtual void Unknown04();
    virtual void ClearInputState();
    virtual void SetVibration();
    virtual void SetDirectionRepeatRates();
    virtual void RestoreDirectionRepeatRates();
    virtual void Handle(Arg* arg) = 0;  // vtable +0x48
};

// An object with an optional part at +0xb0.  src: reasoned name
struct BSPCGamepadDeviceHandler {
    char unknown000[0xb0];
    BSPCGamepadDeviceDelegate* part;

    void BSPCGamepadDeviceHandler_SetDeviceLight(Arg* arg);
};

// Forwards the argument to the part, if there is one.
void BSPCGamepadDeviceHandler::BSPCGamepadDeviceHandler_SetDeviceLight(Arg* aiColorA)
{
    if (part)
        part->Handle(aiColorA);
}
}   // namespace ns_BSPCGamepadDeviceHandler_SetDeviceLight

// @f4 0x141b31f80  bsdevices/pc/BSPCGamepadDeviceHandler.cpp:202
namespace ns_BSPCGamepadDeviceHandler_ResetDeviceLight {
// Real name: BSPCGamepadDeviceHandler::ResetDeviceLight  // src: PDB 1.10.155
class BSPCGamepadDeviceDelegate
{
public:
    virtual void Initialize() {}
    virtual void Poll(float) {}
    virtual void Shutdown() {}
    virtual bool IsConnected() { return false; }
    virtual void dtr_BSInputDevice() {}
    virtual void ClearInputState() {}
    virtual void SetVibration(float, float) {}
    virtual void SetDirectionRepeatRates(float, float, bool) {}
    virtual void RestoreDirectionRepeatRates(bool) {}
    virtual void SetDeviceLight(const unsigned int (*)[3]) {}
    virtual void ResetDeviceLight() {}
};

class BSPCGamepadDeviceHandler
{
public:
    unsigned char basePadding[0xb0];
    BSPCGamepadDeviceDelegate* pCurrentPCGamePadDelegate;
};

void BSPCGamepadDeviceHandler_ResetDeviceLight(BSPCGamepadDeviceHandler* handler)
{
    BSPCGamepadDeviceDelegate* delegate = handler->pCurrentPCGamePadDelegate;
    if (delegate != nullptr)
        delegate->ResetDeviceLight();
}
}   // namespace ns_BSPCGamepadDeviceHandler_ResetDeviceLight

// @f4 0x141b31fa0
namespace ns_BSPCGamepadDevice_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const BSPCGamepadDevice_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* BSPCGamepadDevice_ctor();
};
// Base class constructor.
void BSGamepadDevice_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::BSPCGamepadDevice_ctor()
{
    BSGamepadDevice_ctor(this);
    vftable = BSPCGamepadDevice_vftable;
    return this;
}
}   // namespace ns_BSPCGamepadDevice_ctor

// @f4 0x141b31fd0
extern const char BSPCGamepadDeviceDelegate_vftable[];
void BSGamepadDevice_ctor(DispatchObject* self);

DispatchObject* BSPCGamepadDeviceDelegate_ctor(DispatchObject* self)
{
    BSGamepadDevice_ctor(self);
    self->dispatch = BSPCGamepadDeviceDelegate_vftable;
    return self;
}

// @f4 0x141b32000
namespace ns_BSPCOrbisGamepadDevice_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const BSPCOrbisGamepadDevice_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* BSPCOrbisGamepadDevice_ctor();
};
// Base class constructor.
void BSGamepadDevice_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::BSPCOrbisGamepadDevice_ctor()
{
    BSGamepadDevice_ctor(this);
    vftable = BSPCOrbisGamepadDevice_vftable;
    return this;
}
}   // namespace ns_BSPCOrbisGamepadDevice_ctor

// @f4 0x141b32030
extern void* BSInputDevice_vftable[];
void BSInputDevice_ClearButtonMap(void* apThis);
void BSTScatterTableBase_dtor_BSFixedStringCS_uint(void* apThis);
void BSTScatterTableBase_dtor_BSInputDevice(void* apThis);

void BSPCGamepadDevice_dtor(void** apThis)
{
	*apThis = BSInputDevice_vftable;
	BSInputDevice_ClearButtonMap(apThis);
	BSTScatterTableBase_dtor_BSFixedStringCS_uint(reinterpret_cast<char*>(apThis) + 0x48);
	BSTScatterTableBase_dtor_BSInputDevice(reinterpret_cast<char*>(apThis) + 0x18);
}

// @f4 0x141b32060
extern void* BSInputDevice_vftable[];
void BSInputDevice_ClearButtonMap(void* apThis);
void BSTScatterTableBase_dtor_BSFixedStringCS_uint(void* apThis);
void BSTScatterTableBase_dtor_BSInputDevice(void* apThis);

void BSPCGamepadDeviceDelegate_dtor(void** apThis)
{
	*apThis = BSInputDevice_vftable;
	BSInputDevice_ClearButtonMap(apThis);
	BSTScatterTableBase_dtor_BSFixedStringCS_uint(reinterpret_cast<char*>(apThis) + 0x48);
	BSTScatterTableBase_dtor_BSInputDevice(reinterpret_cast<char*>(apThis) + 0x18);
}

// @f4 0x141b32090
namespace ns_BSPCOrbisGamepadDevice_dtor {
class BSInputDevice;

void BSInputDevice_ClearButtonMap(BSInputDevice* device) throw();

// The device's two button hash maps (BSTHashMap, 0x30 bytes each); only their destructors are used here.
struct BSInputDeviceButtonMap {
    ~BSInputDeviceButtonMap();

    uint32_t unk00;
    uint32_t freeCount;     // 0x04
    uint32_t unk08;
    uint32_t unk0C;
    uint64_t sentinel;      // 0x10
    uint64_t unk18;
    void* entries;          // 0x20
    uint64_t unk28;
};

struct BSInputDeviceCodeMap {
    ~BSInputDeviceCodeMap();

    uint32_t unk00;
    uint32_t freeCount;     // 0x04
    uint32_t unk08;
    uint32_t unk0C;
    uint64_t sentinel;      // 0x10
    uint64_t unk18;
    void* entries;          // 0x20
    uint64_t unk28;
};

void BSTScatterTableBase_dtor_BSInputDevice(BSInputDeviceButtonMap* map) throw();
void BSTScatterTableBase_dtor_BSFixedStringCS_uint(BSInputDeviceCodeMap* map) throw();

inline BSInputDeviceButtonMap::~BSInputDeviceButtonMap() { BSTScatterTableBase_dtor_BSInputDevice(this); }
inline BSInputDeviceCodeMap::~BSInputDeviceCodeMap() { BSTScatterTableBase_dtor_BSFixedStringCS_uint(this); }

// src: RTTI (BSInputDevice vtable)
class BSInputDevice {
public:
    virtual ~BSInputDevice();

    uint32_t deviceType;                    // 0x08
    uint32_t deviceID;                      // 0x0C
    uint64_t unk10;
    BSInputDeviceButtonMap buttonNameMap;   // 0x18
    BSInputDeviceCodeMap buttonCodeMap;     // 0x48
};

BSInputDevice::~BSInputDevice()
{
    BSInputDevice_ClearButtonMap(this);
}
}   // namespace ns_BSPCOrbisGamepadDevice_dtor

// @f4 0x141b320c0
namespace ns_BSPCGamepadDevice_scalar_deleting_dtor {
extern "C" {
    extern const void* BSInputDevice_vftable[];
    extern uint32_t MemoryManager_Instance_uiinitFence;
    extern uint8_t MemoryManager_Instance_cbuffer[];
    void BSInputDevice_ClearButtonMap(void* p);
    void BSTScatterTableBase_dtor_BSFixedStringCS_uint(void* p);
    void BSTScatterTableBase_dtor_BSInputDevice(void* p);
    void MemoryManager_UpdateInitState(void* a, void* b);
    void MemoryManager_Deallocate(void* a, void* b, int c);
}

struct BSPCGamepadDevice {
    const void** vptr;
    uint64_t unk08[2];
    uint64_t m18[6];
    uint64_t m48;
};

BSPCGamepadDevice* BSPCGamepadDevice_scalar_deleting_dtor(BSPCGamepadDevice* self, uint32_t flags) {
    self->vptr = BSInputDevice_vftable;
    BSInputDevice_ClearButtonMap(self);
    BSTScatterTableBase_dtor_BSFixedStringCS_uint(&self->m48);
    BSTScatterTableBase_dtor_BSInputDevice(&self->m18);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, self, 0);
    }
    return self;
}
}   // namespace ns_BSPCGamepadDevice_scalar_deleting_dtor

// @f4 0x141b32140
// src: RTTI (??_7BSInputDevice@@6B@ vtable reference in the target).
// The input device base object; only the fields the initializer touches are named.
struct BSInputDevice {
    virtual void vfunc() {}
    void* unk08;
    void* unk10;
    void* field18;
    void* unk20;
    void* DeviceButtons_pTerminator;
    void* unk30;
    void* DeviceButtons_pTable;
    void* unk40;
    void* field48;
    void* unk50;
    void* ButtonNameIDMap_pTerminator;

    BSInputDevice(int arg);
};

extern int32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern void MemoryManager_UpdateInitState(void* a1, void* a2);
extern void MemoryManager_Deallocate(void* a1, void* a2, void* a3);
extern void BSInputDevice_ClearButtonMap(void* a1);
extern void BSTScatterTableBase_dtor_BSFixedStringCS_uint(void* a1);
extern void BSTScatterTableBase_dtor_BSInputDevice(void* a1);

// BSInputDevice base initializer (BSPCGamepadDeviceDelegate, virtual slot 4).
BSInputDevice::BSInputDevice(int arg)
{
    BSInputDevice_ClearButtonMap(this);
    BSTScatterTableBase_dtor_BSFixedStringCS_uint(&field48);
    BSTScatterTableBase_dtor_BSInputDevice(&field18);
    if (arg & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, 0);
    }
}

// @f4 0x141b321c0
namespace ns_BSPCGamepadDeviceHandler_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;struct Allocator{void MemoryManager_UpdateInitState(int*);void MemoryManager_Deallocate(void*,bool);};extern Allocator MemoryManager_Instance_cbuffer;extern void* BSPCGamepadDeviceHandler_vftable[];extern void* BSInputDevice_vftable[];
struct BSPCGamepadDeviceDelegate{virtual void Initialize();virtual void Poll();virtual void Shutdown();virtual void IsConnected();virtual void DeleteThis(unsigned);};
struct Part18{void* field00;void* field08;void* field10;void* field18;void* field20;void* field28;void BSTScatterTableBase_dtor_BSInputDevice();};struct Part48{void* field00;void* field08;void* field10;void* field18;void* field20;void* field28;void* field30;void* field38;void* field40;void* field48;void* field50;void* field58;void* field60;void BSTScatterTableBase_dtor_BSFixedStringCS_uint();};struct BSPCGamepadDeviceHandler{void* vtable;void* field08;void* field10;Part18 a;Part48 b;BSPCGamepadDeviceDelegate* data;void BSInputDevice_ClearButtonMap();BSPCGamepadDeviceHandler* BSPCGamepadDeviceHandler_scalar_deleting_dtor(unsigned);};BSPCGamepadDeviceHandler* BSPCGamepadDeviceHandler::BSPCGamepadDeviceHandler_scalar_deleting_dtor(unsigned flags){vtable=BSPCGamepadDeviceHandler_vftable;if(data)data->DeleteThis(1);vtable=BSInputDevice_vftable;BSInputDevice_ClearButtonMap();b.BSTScatterTableBase_dtor_BSFixedStringCS_uint();a.BSTScatterTableBase_dtor_BSInputDevice();if(flags&1){if(MemoryManager_Instance_uiinitFence!=2)MemoryManager_Instance_cbuffer.MemoryManager_UpdateInitState(&MemoryManager_Instance_uiinitFence);MemoryManager_Instance_cbuffer.MemoryManager_Deallocate(this,false);}return this;}
}   // namespace ns_BSPCGamepadDeviceHandler_scalar_deleting_dtor

// @f4 0x141b32260
namespace ns_BSPCOrbisGamepadDevice_scalar_deleting_dtor {
extern "C" {
    extern const void* BSInputDevice_vftable[];
    extern uint32_t MemoryManager_Instance_uiinitFence;
    extern uint8_t MemoryManager_Instance_cbuffer[];
    void BSInputDevice_ClearButtonMap(void* p);
    void BSTScatterTableBase_dtor_BSFixedStringCS_uint(void* p);
    void BSTScatterTableBase_dtor_BSInputDevice(void* p);
    void MemoryManager_UpdateInitState(void* a, void* b);
    void MemoryManager_Deallocate(void* a, void* b, int c);
}

struct BSPCOrbisGamepadDevice {
    const void** vptr;
    uint64_t unk08[2];
    uint64_t m18[6];
    uint64_t m48;
};

BSPCOrbisGamepadDevice* BSPCOrbisGamepadDevice_scalar_deleting_dtor(BSPCOrbisGamepadDevice* self, uint32_t flags) {
    self->vptr = BSInputDevice_vftable;
    BSInputDevice_ClearButtonMap(self);
    BSTScatterTableBase_dtor_BSFixedStringCS_uint(&self->m48);
    BSTScatterTableBase_dtor_BSInputDevice(&self->m18);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, self, 0);
    }
    return self;
}
}   // namespace ns_BSPCOrbisGamepadDevice_scalar_deleting_dtor

// @f4 0x141b322e0  bsdevices/pc/BSPCGamepadDeviceDelegate.h:31
class BSPCGamepadDeviceDelegate;

void BSPCGamepadDeviceDelegate_ClearInputState(BSPCGamepadDeviceDelegate*)
{
}

// @f4 0x141b322f0  bsdevices/pc/BSPCGamepadDeviceDelegate.h:28
class BSPCGamepadDeviceDelegate;

void BSPCGamepadDeviceDelegate_Initialize(BSPCGamepadDeviceDelegate*)
{
}

// @f4 0x141b32300  bsdevices/pc/BSPCGamepadDeviceDelegate.h:29
class BSPCGamepadDeviceDelegate;

void BSPCGamepadDeviceDelegate_Poll(BSPCGamepadDeviceDelegate*)
{
}

// @f4 0x141b32310  bsdevices/pc/BSPCGamepadDeviceDelegate.h:39
namespace ns_BSPCGamepadDeviceDelegate_SetConnectedState {
struct BSPCGamepadDeviceDelegate {
    char m_pad[0xac];
    unsigned char bConnected;
    void SetConnectedState(bool v);
};

void BSPCGamepadDeviceDelegate::SetConnectedState(bool abConnected) { bConnected = abConnected; }
}   // namespace ns_BSPCGamepadDeviceDelegate_SetConnectedState

// @f4 0x141b32320  bsdevices/pc/BSPCGamepadDeviceDelegate.h:38
namespace ns_BSPCGamepadDeviceDelegate_SetDeviceID {
struct BSPCGamepadDeviceDelegate
{
    uint8_t unk00[0xC];
    uint32_t _DeviceID; // 0x0C
    void SetDeviceID(uint32_t value);
};

// Sets the 32-bit field at offset 0xC.
void BSPCGamepadDeviceDelegate::SetDeviceID(uint32_t auiDeviceId)
{
    _DeviceID = auiDeviceId;
}
}   // namespace ns_BSPCGamepadDeviceDelegate_SetDeviceID

// @f4 0x141b32330  bsdevices/pc/BSPCGamepadDeviceDelegate.h:41
namespace ns_BSPCGamepadDeviceDelegate_SetGamepadDeviceHandler {
class BSPCGamepadDeviceHandler;
struct BSPCGamepadDeviceDelegate {
    char m_pad_0x0[0xb0];
    void* pGamepadDeviceHandler;
    void SetGamepadDeviceHandler(BSPCGamepadDeviceHandler* v);
};

void BSPCGamepadDeviceDelegate::SetGamepadDeviceHandler(BSPCGamepadDeviceHandler* apDeviceHandler) { pGamepadDeviceHandler = apDeviceHandler; }
}   // namespace ns_BSPCGamepadDeviceDelegate_SetGamepadDeviceHandler

// @f4 0x141b32340  bsdevices/pc/BSPCGamepadDeviceDelegate.h:33
class BSPCGamepadDeviceDelegate;

void BSPCGamepadDeviceDelegate_SetVibration(BSPCGamepadDeviceDelegate*)
{
}

// @f4 0x141b32350  bsdevices/pc/BSPCGamepadDeviceDelegate.h:30
class BSPCGamepadDeviceDelegate;

void BSPCGamepadDeviceDelegate_Shutdown(BSPCGamepadDeviceDelegate*)
{
}
