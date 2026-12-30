// Functions of bsdevices/pc/BSPCGamepadDevice in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "enums/PC_GAMEPAD_TYPE.h"

// @f4 0x141b32510  bsdevices/pc/BSPCGamepadDevice.cpp:24
struct Object;

struct Object
{
	char pad00[0xb8];
	unsigned __int64 ub8;
	unsigned __int64 uc0;
	unsigned __int64 uc8;
	unsigned __int64 ud0;
	unsigned __int64 ud8;
	unsigned __int64 ue0;
	unsigned __int64 ue8;
	unsigned __int64 uf0;
	unsigned __int64 uf8;
	unsigned __int64 u100;
};

extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_ControlMap;
void ControlMap_SwitchGamepadBindings(unsigned __int64, unsigned int);

void BSPCGamepadDevice_Initialize(Object* apThis)
{
	ControlMap_SwitchGamepadBindings(BSTSingletonSDMBase_pinstanceS_ControlMap, PCPAD_DIRECTX);
	apThis->ub8 = 0;
	apThis->uc0 = 0;
	apThis->uc8 = 0;
	apThis->ud0 = 0;
	apThis->ud8 = 0;
	apThis->ue0 = 0;
	apThis->ue8 = 0;
	apThis->uf0 = 0;
	apThis->uf8 = 0;
	apThis->u100 = 0;
}

// @f4 0x141b32900  bsdevices/pc/BSPCGamepadDevice.cpp:108
class BSPCGamepadDevice;

void BSPCGamepadDevice_Shutdown(BSPCGamepadDevice*)
{
}

// @f4 0x141b32910  bsdevices/pc/BSPCGamepadDevice.cpp:112
// src: REASONED initializes the selected object fields to their observed default values.
void InitializeFieldsB8AndC0AndC8AndD0AndD8AndE0AndE8AndF0AndF8And100(uint8_t* fields) {
    *reinterpret_cast<uint64_t*>(fields + 184) = 0;
    *reinterpret_cast<uint64_t*>(fields + 192) = 0;
    *reinterpret_cast<uint64_t*>(fields + 200) = 0;
    *reinterpret_cast<uint64_t*>(fields + 208) = 0;
    *reinterpret_cast<uint64_t*>(fields + 216) = 0;
    *reinterpret_cast<uint64_t*>(fields + 224) = 0;
    *reinterpret_cast<uint64_t*>(fields + 232) = 0;
    *reinterpret_cast<uint64_t*>(fields + 240) = 0;
    *reinterpret_cast<uint64_t*>(fields + 248) = 0;
    *reinterpret_cast<uint64_t*>(fields + 256) = 0;
}

// @f4 0x141b32960  bsdevices/pc/BSPCGamepadDevice.cpp:123
uint64_t XInputSetState_2(uint32_t, uint64_t);

uint64_t BSPCGamepadDevice_SetVibration(uint64_t self, float afBigMotor, float afSmallMotor)
{
    struct LocalHelperState1 {
        uint16_t value1;
        uint16_t value2;
    };
    LocalHelperState1 localState1;
    localState1.value1 = static_cast<uint16_t>(static_cast<int64_t>(afBigMotor));
    localState1.value2 = static_cast<uint16_t>(static_cast<int64_t>(afSmallMotor));
    const uint64_t callResult1 = XInputSetState_2(0, reinterpret_cast<uintptr_t>(&localState1));
    return callResult1;
}

// @f4 0x141b32990
namespace ns_GetMinimumTimerPeriod {
extern "C" __declspec(dllimport) unsigned int __stdcall timeGetDevCaps(void* caps, unsigned int size);

struct TimeCaps {
    unsigned int periodMin;
    unsigned int periodMax;
};

// src: Windows import (timeGetDevCaps); the smallest timer period, at least 1 ms. Name unknown.
unsigned int GetMinimumTimerPeriod()
{
    unsigned int period = 1;
    TimeCaps caps;
    if (timeGetDevCaps(&caps, 8) == 0) {
        period = caps.periodMin > period ? caps.periodMin : period;
    }
    return period;
}
}   // namespace ns_GetMinimumTimerPeriod

// @f4 0x141b329e0
namespace ns_scePadRead_helper {
extern "C" void* memset_2(void* dest, int value, size_t count);
extern "C" void libpadResetIdentity(void* self);
extern "C" void libpadResetAccl(void* self);
extern "C" void libpadResetAngvel(void* self);

struct Cls {
    uint8_t unk00[4];
    uint32_t field04;
    uint8_t unk08[4];
    uint8_t field0c[0x10];
    uint8_t field1c[0xc];
    uint8_t field28[0x24];
    uint8_t field4c;
};

extern "C" void scePadRead_helper(Cls* self)
{
    memset_2(self, 0, 0x78);
    self->field04 = 0x80808080U;
    self->field4c = 0;
    libpadResetIdentity(&self->field0c);
    libpadResetAccl(&self->field1c);
    libpadResetAngvel(&self->field28);
}
}   // namespace ns_scePadRead_helper

// @f4 0x141b32a20
extern uint8_t scePadInit_data;

bool jediIsInitialized()
{
    return scePadInit_data != 0;
}

// @f4 0x141b32a30
namespace ns_scePadClose {
extern "C" uint8_t scePadInit_data;
extern "C" int libpadGiantLock();
extern "C" int libpadCheckValidHandle(int id);
extern "C" void libpadGiantUnlock();
extern "C" int libpadFreeHandle(int id);

extern "C" int scePadClose(int id)
{
    if (scePadInit_data == 0) {
        return 0x80920005;
    }
    if (libpadGiantLock() != 0) {
        return 0x809200ff;
    }
    if (libpadCheckValidHandle(id) < 0) {
        libpadGiantUnlock();
        return 0x80920003;
    }
    int result = libpadFreeHandle(id);
    if (result < 0) {
        result = 0x809200ff;
    }
    libpadGiantUnlock();
    return result;
}
}   // namespace ns_scePadClose

// @f4 0x141b32aa0
namespace ns_scePadGetControllerInformation {
// scePadGetControllerInformation // src: PDB 1.10.155
// DualShock4 support: fills a controller-information record for a pad handle.

extern const float real_42c80000;   // 100.0f touch-pad pixel-density divisor
extern unsigned char scePadInit_data; // libpad initialized flag

// src: reasoned (fields from the PDB pseudocode, layout from the disassembly)
struct PadReport {
    unsigned char connected;      // +0x000
    unsigned char connectionType; // +0x001
    unsigned char pad02[0x12A];
    unsigned int touchResolutionScale; // +0x12c
    unsigned short touchResolutionX;   // +0x130
    unsigned short touchResolutionY;   // +0x132
    unsigned char touchPadInfo;        // +0x134
    unsigned char touchPadMode;        // +0x135
    unsigned char pad136[0x12];
    unsigned __int64 reportData; // +0x148
};

// ScePadControllerInformation // src: reasoned (PS4 libpad layout)
struct PadInfo {
    float touchPadPixelDensity;   // +0x00
    unsigned short touchResolutionX; // +0x04
    unsigned short touchResolutionY; // +0x06
    unsigned char touchPadInfo;      // +0x08
    unsigned char connectionType;    // +0x09
    unsigned char connectedCount;    // +0x0a
    unsigned char deviceClass;       // +0x0b
    unsigned char deviceClassData;   // +0x0c
    unsigned char pad0d[15];         // record is 28 bytes
};

extern "C" {
int libpadGiantLock();                                        // _libpadGiantLock
int libpadCheckValidHandle(unsigned int handle);                     // _libpadCheckValidHandle
int libpadGetReport(unsigned int handle, PadReport** report, int block); // _libpadGetReport
void libpadGiantUnlock();                                       // _libpadGiantUnlock
}

// releases the libpad giant lock on scope exit // src: reasoned
struct GiantLock {
    ~GiantLock() { libpadGiantUnlock(); }
};

// SCE_PAD_ERROR_* // src: reasoned
int scePadGetControllerInformation(unsigned int handle, PadInfo* info)
{
    if (scePadInit_data == 0)
        return (int)0x80920005; // not initialized
    if (info == 0)
        return (int)0x80920001; // invalid argument
    if (libpadGiantLock() != 0)
        return (int)0x809200ff; // already locked

    PadReport* report;
    int ret;
    if (libpadCheckValidHandle(handle) < 0) {
        libpadGiantUnlock();
        return (int)0x80920003; // invalid handle
    }

    GiantLock lock;
    if (libpadGetReport(handle, &report, 0) == 0) {
        memset(info, 0, sizeof(PadInfo));
        if (report->connected != 0 && report->reportData != 0) {
            info->touchPadPixelDensity = (float)report->touchResolutionScale / real_42c80000;
            info->touchResolutionX = report->touchResolutionX;
            info->touchResolutionY = report->touchResolutionY;
            info->touchPadInfo = report->touchPadInfo;
            info->connectionType = report->touchPadMode;
            info->connectedCount = 0;
            info->deviceClass = report->connectionType;
            info->deviceClassData = 1;
            ret = 0;
            return ret;
        }
        info->deviceClassData = 0;
        info->deviceClass = report->connectionType;
        ret = 0;
        return ret;
    }
    ret = (int)0x80920003;
    return ret;
}
}   // namespace ns_scePadGetControllerInformation

// @f4 0x141b32bf0
namespace ns_scePadInit {
extern "C" __declspec(dllimport) void* __cdecl malloc(size_t size);
extern "C" __declspec(dllimport) void __cdecl free(void* block);
extern "C" __declspec(dllimport) uint32_t __stdcall timeGetDevCaps(void* caps, uint32_t size);

extern uint8_t scePadInit_data;
void registerMallocFunction(void* allocFunc);
void registerFreeFunction(void* freeFunc);
void setTimerResolution(uint32_t period);
bool initPadLibrary();

struct TimeCaps {
    uint32_t periodMin;
    uint32_t periodMax;
};

uint32_t scePadInit()
{
    if (!scePadInit_data) {
        if (&free == 0 || &malloc == 0)
            return 0x80920001;
        registerMallocFunction(malloc);
        registerFreeFunction(free);
        uint32_t period = 1;
        TimeCaps caps;
        if (timeGetDevCaps(&caps, period + 7) == 0 && caps.periodMin > period)
            period = caps.periodMin;
        setTimerResolution(period);
        if (!initPadLibrary())
            return 0x809200ff;
        scePadInit_data = 1;
    }
    return 0;
}
}   // namespace ns_scePadInit

// @f4 0x141b32c90
namespace ns_scePadInit2 {
extern "C" __declspec(dllimport) unsigned int __stdcall timeGetDevCaps(void* ptc, unsigned int cbtc);

struct TimeCaps { unsigned int wPeriodMin; unsigned int wPeriodMax; };

struct TimerObj { void* handle; void* data; };

extern bool scePadInit_data;
void registerMallocFunction(void*);
void registerFreeFunction(void*);
void setTimerResolution(unsigned int);
bool initPadLibrary();

int scePadInit2(TimerObj* obj)
{
    if (scePadInit_data)
        return 0;
    if (!obj || !obj->data || !obj->handle)
        return 0x80920001;
    registerMallocFunction(obj->handle);
    registerFreeFunction(obj->data);
    unsigned int period = 1;
    TimeCaps caps;
    if (timeGetDevCaps(&caps, 8) == 0 && caps.wPeriodMin > period)
        period = caps.wPeriodMin;
    setTimerResolution(period);
    if (!initPadLibrary())
        return 0x809200ff;
    scePadInit_data = true;
    return 0;
}
}   // namespace ns_scePadInit2

// @f4 0x141b32d20
extern "C" {

// Set once the record store this entry point reads from exists; calls that arrive before it
// are refused outright.
extern unsigned char scePadInit_data;

// Takes and hands back the lock that guards those records. Taking it only fails when the lock
// was never created.
long libpadGiantLock();
void libpadGiantUnlock();

// Reserves a record for one of the known ids and writes the handle it is given.
long libpadGetHandle(unsigned long record, long* handle);

// Locked request for one of the four known records. Both of the middle arguments have to be
// unused, and the fourth one is not looked at here.
long scePadOpen(unsigned long record, unsigned long a2, unsigned long a3, unsigned long a4)
{
    if (scePadInit_data == 0) {
        return 0x80920005L;
    }
    if (a2 != 0) {
        return 0x80920001L;
    }
    if (a3 != 0) {
        return 0x80920001L;
    }
    if (record - 1 > 3) {
        return 0x80920001L;
    }
    if (libpadGiantLock() != 0) {
        return 0x809200ffL;
    }

    long handle;
    long code = libpadGetHandle(record, &handle);
    if (code < 0) {
        code = code == 0x80010001L ? 0x80920004L : 0x809200ffL;
    }
    else {
        code = handle;
    }
    libpadGiantUnlock();
    return code;
}

}

// @f4 0x141b32db0
namespace ns_scePadRead {
class MotionDevice;
extern unsigned char scePadInit_data;
extern int libpadGiantLock();
extern void libpadGiantUnlock();
extern int libpadCheckValidHandle(int);
extern int libpadGetReport(int, MotionDevice **, unsigned char);
extern void libpadGetMotionFilter(int, unsigned *);
extern bool libpadGetInternalMode();
extern void scePadRead_helper(void *);
extern void libpadResetAccl(unsigned char *);
extern void InitializeFieldsCAnd0And8(unsigned char *);
extern void InitializeFields0And8(unsigned char *);

struct MotionTouch {
    unsigned char id;
    unsigned char pad;
    unsigned short x, y;
};
struct MotionRecord {
    unsigned long long timestamp;
    unsigned char reserved8[4];
    unsigned buttons;
    unsigned char analog[6];
    unsigned char reserved16[3];
    unsigned char touchCount;
    MotionTouch touches[9];
    unsigned char reserved50[4];
    float angularVelocity[3];
    float acceleration[3];
    unsigned char reserved6c[4];
    float orientation[4];
    unsigned char reserved80[8];
};
class MotionDevice {
public:
    unsigned char active, slot;
    unsigned char reserved2[0x4a];
    unsigned char fullPrecision;
    unsigned char reserved4d[0x138 - 0x4d];
    struct Cursor {
        volatile int pending;
        int committed;
        int head;
        unsigned char reserved144[4];
        void *samples;
    } cursor;
    MotionRecord ring[64];
};
struct MotionSampleTouch {
    unsigned short x, y;
    unsigned char id;
    unsigned char pad[3];
};
struct MotionSample {
    unsigned buttons;
    unsigned char analog[6];
    unsigned char reserved0a[2];
    float orientation[4];
    float acceleration[3];
    float angularVelocity[3];
    unsigned char touchCount;
    unsigned char reserved35[7];
    MotionSampleTouch touches[2];
    unsigned char connected;
    unsigned char reserved4d[3];
    unsigned long long timestamp;
    unsigned char reserved58[0x10];
    unsigned char slot;
    unsigned char reserved69[0x78 - 0x69];
};

// Read the newest available samples in chronological order.
int scePadRead(int handle, MotionSample *out, int count) {
    int result = 0;
    int start = 0;
    if (!scePadInit_data)
        return 0x80920005;
    if (!out || count < 1 || count > 64)
        return 0x80920001;
    if (libpadGiantLock())
        return 0x809200ff;
    if (libpadCheckValidHandle(handle) < 0) {
        libpadGiantUnlock();
        return 0x80920003;
    }
    MotionDevice *device;
    if (libpadGetReport(handle, &device, 1) == 0) {
        unsigned flags;
        libpadGetMotionFilter(handle, &flags);
        MotionDevice::Cursor *state = &device->cursor;
        int pending = state->pending;
        if (pending < count)
            count = pending;
        if (state->samples != 0) {
            if (count > 0)
                start = (state->head - count + 64) % 64;
            for (int i = 0; i < count; ++i) {
                int index = (i + start) % 64;
                out[i].buttons = libpadGetInternalMode() ? device->ring[index].buttons
                                                 : (device->ring[index].buttons & 0xfffefffe);
                out[i].analog[0] = device->ring[index].analog[0];
                out[i].analog[1] = device->ring[index].analog[1];
                out[i].analog[2] = device->ring[index].analog[2];
                out[i].analog[3] = device->ring[index].analog[3];
                out[i].analog[5] = device->ring[index].analog[5];
                out[i].analog[4] = device->ring[index].analog[4];
                if (device->fullPrecision == 1 && (flags & 8)) {
                    out[i].orientation[0] = device->ring[index].orientation[0];
                    out[i].orientation[1] = device->ring[index].orientation[1];
                    out[i].orientation[2] = device->ring[index].orientation[2];
                    out[i].orientation[3] = device->ring[index].orientation[3];
                    out[i].acceleration[0] = device->ring[index].acceleration[0];
                    out[i].acceleration[1] = device->ring[index].acceleration[1];
                    out[i].acceleration[2] = device->ring[index].acceleration[2];
                    out[i].angularVelocity[0] = device->ring[index].angularVelocity[0];
                    out[i].angularVelocity[1] = device->ring[index].angularVelocity[1];
                    out[i].angularVelocity[2] = device->ring[index].angularVelocity[2];
                } else {
                    InitializeFieldsCAnd0And8(reinterpret_cast<unsigned char *>(out[i].orientation));
                    libpadResetAccl(reinterpret_cast<unsigned char *>(out[i].acceleration));
                    InitializeFields0And8(reinterpret_cast<unsigned char *>(out[i].angularVelocity));
                }
                out[i].connected = 1;
                out[i].slot = device->slot;
                out[i].timestamp = device->ring[index].timestamp;
                out[i].touchCount = device->ring[index].touchCount > 2 ? 2 : device->ring[index].touchCount;
                const MotionTouch *touches = device->ring[index].touches;
                for (int k = 0; k < device->ring[index].touchCount; ++k) {
                    out[i].touches[k].x = touches[k].x;
                    out[i].touches[k].y = touches[k].y;
                    out[i].touches[k].id = touches[k].id;
                }
                ++result;
            }
            if (count > 0) {
                state->committed = state->head;
                state->pending = 0;
            } else {
                result = 0;
            }
            // Successful reads skip the fallback sample and share the final unlock.
            goto unlock;
        }
    }
    scePadRead_helper(out);
    result = 1;
unlock:
    libpadGiantUnlock();
    return result;
}
}   // namespace ns_scePadRead
