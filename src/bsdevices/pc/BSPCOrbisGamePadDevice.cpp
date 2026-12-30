// Functions of bsdevices/pc/BSPCOrbisGamePadDevice in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <string.h>
#include <type_traits>
#include <math.h>
#include <new>
#include <stdexcept>
#include <string>
#include <functional>
#include <utility>
#include <stdlib.h>
#include <wchar.h>
#include <stddef.h>
#include <windows.h>
#include "enums/NV_COOLER_ACTIVITY_LEVEL.h"
#include "enums/PC_GAMEPAD_TYPE.h"

// @f4 0x141b33130
namespace ns_scePadReadState {
extern unsigned char scePadInit_data;

// src: PDB 1.10.155
struct ScePadAnalogStick
{
  unsigned char x;
  unsigned char y;
};

struct ScePadAnalogButtons
{
  unsigned char l2;
  unsigned char r2;
  unsigned char padding[2];
};

struct SceFQuaternion
{
  float x;
  float y;
  float z;
  float w;
};

struct SceFVector3
{
  float x;
  float y;
  float z;
};

struct ScePadTouch
{
  unsigned __int16 x;
  unsigned __int16 y;
  unsigned char id;
  unsigned char reserve[3];
};

struct ScePadTouchData
{
  unsigned char touchNum;
  unsigned char reserve[7];
  ScePadTouch touch[2];
};

struct ScePadExtensionUnitData
{
  unsigned int extensionUnitId;
  unsigned char reserve[1];
  unsigned char dataLength;
  unsigned char data[10];
};

struct ScePadData
{
  unsigned int buttons;
  ScePadAnalogStick leftStick;
  ScePadAnalogStick rightStick;
  ScePadAnalogButtons analogButtons;
  SceFQuaternion orientation;
  SceFVector3 acceleration;
  SceFVector3 angularVelocity;
  ScePadTouchData touchData;
  bool connected;
  unsigned __int64 timestamp;
  ScePadExtensionUnitData extensionUnitData;
  unsigned __int8 connectedCount;
  unsigned char reserve[2];
  unsigned char deviceUniqueDataLen;
  unsigned char deviceUniqueData[12];
};

// src: reasoned - the state of one pad report decoded by the pad library
struct PadTouch
{
  unsigned char id;
  unsigned char reserve;
  unsigned __int16 x;
  unsigned __int16 y;
};

struct PadRawData
{
  unsigned __int64 timestamp;
  unsigned int unk08;
  int buttons;
  unsigned char leftX;
  unsigned char leftY;
  unsigned char rightX;
  unsigned char rightY;
  unsigned char brake;
  unsigned char throttle;
  unsigned char unk16;
  unsigned char unk17;
  unsigned char unk18;
  unsigned char touchNum;
  PadTouch touch[2];
  unsigned char reserve26[0x2e];
  SceFVector3 angularVelocity;
  SceFVector3 acceleration;
  unsigned int unk6c;
  SceFQuaternion orientation;
};

struct Device
{
  unsigned char unk00;
  unsigned char connectedCount;
  unsigned char reserve02[0x4a];
  unsigned char connected;
  unsigned char reserve4d[0xfb];
  PadRawData* padData;
};

void scePadRead_helper(ScePadData* data);
int libpadCheckValidHandle(int handle);
int libpadGetReport(int handle, Device** device, char wait);
int libpadGiantLock();
void libpadGiantUnlock();
void libpadGetMotionFilter(int handle, unsigned int* filter);
void libpadResetAccl(SceFVector3* value);
void libpadResetAngvel(SceFVector3* value);
void libpadResetIdentity(SceFQuaternion* value);
char libpadGetInternalMode();

// src: PDB 1.10.155
int scePadReadState(int handle, ScePadData* data)
{
  unsigned int motionFilter;
  Device* device;

  if (!scePadInit_data)
    return 0x80920005;
  if (!data)
    return 0x80920001;
  if (libpadGiantLock() != 0)
    return 0x809200ff;
  if (libpadCheckValidHandle(handle) < 0)
  {
    libpadGiantUnlock();
    return 0x80920003;
  }
  scePadRead_helper(data);
  if (libpadGetReport(handle, &device, 1) == 0)
  {
    libpadGetMotionFilter(handle, &motionFilter);
    if (device->padData)
    {
      if (libpadGetInternalMode())
        data->buttons = device->padData->buttons;
      else
        data->buttons = device->padData->buttons & 0xFFFEFFFE;
      data->leftStick.x = device->padData->leftX;
      data->leftStick.y = device->padData->leftY;
      data->rightStick.x = device->padData->rightX;
      data->rightStick.y = device->padData->rightY;
      data->analogButtons.r2 = device->padData->throttle;
      data->analogButtons.l2 = device->padData->brake;
      if (device->connected == 1 && (motionFilter & 8) != 0)
      {
        data->orientation = device->padData->orientation;
        data->acceleration.x = device->padData->acceleration.x;
        data->acceleration.y = device->padData->acceleration.y;
        data->acceleration.z = device->padData->acceleration.z;
        data->angularVelocity.x = device->padData->angularVelocity.x;
        data->angularVelocity.y = device->padData->angularVelocity.y;
        data->angularVelocity.z = device->padData->angularVelocity.z;
      }
      else
      {
        libpadResetIdentity(&data->orientation);
        libpadResetAccl(&data->acceleration);
        libpadResetAngvel(&data->angularVelocity);
      }
      data->connected = true;
      data->connectedCount = device->connectedCount;
      data->timestamp = device->padData->timestamp;
      PadRawData* raw = device->padData;

      data->touchData.touchNum = raw->touchNum > 2 ? 2 : raw->touchNum;

      for (int i = 0; i < raw->touchNum; i++)
      {
        data->touchData.touch[i].x = raw->touch[i].x;
        data->touchData.touch[i].y = raw->touch[i].y;
        data->touchData.touch[i].id = raw->touch[i].id;
      }
    }
  }
  libpadGiantUnlock();
  return 0;
}
}   // namespace ns_scePadReadState

// @f4 0x141b33380
namespace ns_scePadResetLightBar {
extern "C" int libpadGiantLock();
extern "C" int libpadCheckValidHandle(int id);
extern "C" int libpadResetLightBar(int id);
extern "C" void libpadGiantUnlock();
extern "C" uint8_t scePadInit_data;

extern "C" int scePadResetLightBar(int id)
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
    int result = libpadResetLightBar(id);
    if (result < 0) {
        libpadGiantUnlock();
        return 0x809200ff;
    }
    libpadGiantUnlock();
    return result;
}
}   // namespace ns_scePadResetLightBar

// @f4 0x141b333f0
namespace ns_scePadResetOrientation {
extern "C" int libpadGiantLock();
extern "C" int libpadCheckValidHandle(int id);
extern "C" void libpadGiantUnlock();
extern "C" int libpadGetReport(int id, void** out, bool flag);
extern "C" void libpadResetIdentity(uint8_t* p);
extern "C" uint8_t scePadInit_data;

extern "C" int scePadResetOrientation(int id)
{
    void* out = nullptr;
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
    if (libpadGetReport(id, &out, true) == 0) {
        libpadResetIdentity(reinterpret_cast<uint8_t*>(out) + 0x118);
    }
    libpadGiantUnlock();
    return 0;
}
}   // namespace ns_scePadResetOrientation

// @f4 0x141b33480
namespace ns_scePadSetAngularVelocityDeadbandState {
extern "C" char scePadInit_data;
extern "C" int libpadGiantLock();
extern "C" int libpadCheckValidHandle(int id);
extern "C" void libpadGiantUnlock();
extern "C" int libpadGetMotionFilter(int id, int* out);
extern "C" int libpadSetMotionFilter(int id, int flags);

extern "C" int scePadSetAngularVelocityDeadbandState(int id, uint8_t enable)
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
    int flags;
    if (libpadGetMotionFilter(id, &flags) < 0) {
        libpadGiantUnlock();
        return 0x809200ff;
    }
    if (enable != 0) {
        flags |= 2;
    } else {
        flags &= 0xfffffffd;
    }
    if (libpadSetMotionFilter(id, flags) < 0) {
        libpadGiantUnlock();
        return 0x809200ff;
    }
    libpadGiantUnlock();
    return 0;
}
}   // namespace ns_scePadSetAngularVelocityDeadbandState

// @f4 0x141b33530
namespace ns_scePadSetLightBar {
extern "C" int libpadGiantLock();
extern "C" int libpadCheckValidHandle(int a);
extern "C" int libpadSetLightBar2(int a, void* b);
extern "C" void libpadGiantUnlock();
extern "C" uint8_t scePadInit_data;

extern "C" int scePadSetLightBar(int a, uint8_t* b)
{
    if (scePadInit_data == 0) {
        return 0x80920005;
    }
    if (b == nullptr) {
        return 0x80920001;
    }
    if (b[0] < 0xd && b[1] < 0xd && b[2] < 0xd) {
        return 0x80920006;
    }
    if (libpadGiantLock() != 0) {
        return 0x809200ff;
    }
    if (libpadCheckValidHandle(a) < 0) {
        libpadGiantUnlock();
        return 0x80920003;
    }
    int r = libpadSetLightBar2(a, b);
    if (r < 0) {
        libpadGiantUnlock();
        return 0x809200ff;
    }
    libpadGiantUnlock();
    return r;
}
}   // namespace ns_scePadSetLightBar

// @f4 0x141b335f0
namespace ns_scePadSetMotionSensorState {
extern "C" int libpadGiantLock();
extern "C" int libpadCheckValidHandle(uint32_t id);
extern "C" int libpadGetMotionFilter(uint32_t id, uint32_t* out);
extern "C" int libpadSetUpdateCounter(uint32_t id, uint32_t value);
extern "C" int libpadSetMotionFilter(uint32_t id, uint32_t value);
extern "C" void libpadGiantUnlock();
extern "C" uint8_t scePadInit_data;

extern "C" int scePadSetMotionSensorState(uint32_t id, uint8_t enable)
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
    uint32_t value;
    if (libpadGetMotionFilter(id, &value) < 0) {
        libpadGiantUnlock();
        return 0x809200ff;
    }
    if (enable != 0) {
        value |= 8;
    } else {
        value &= 0xfffffff7U;
        libpadSetUpdateCounter(id, 9);
    }
    if (libpadSetMotionFilter(id, value) < 0) {
        libpadGiantUnlock();
        return 0x809200ff;
    }
    libpadGiantUnlock();
    return 0;
}
}   // namespace ns_scePadSetMotionSensorState

// @f4 0x141b336b0
namespace ns_scePadSetTiltCorrectionState {
extern "C" int libpadGiantLock();
extern "C" int libpadCheckValidHandle(uint32_t id);
extern "C" int libpadGiantUnlock();
extern "C" int libpadGetMotionFilter(uint32_t id, uint32_t* out);
extern "C" int libpadSetMotionFilter(uint32_t id, uint32_t value);
extern "C" uint8_t scePadInit_data;

extern "C" int scePadSetTiltCorrectionState(uint32_t id, uint8_t flag)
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
    uint32_t value;
    if (libpadGetMotionFilter(id, &value) < 0) {
        libpadGiantUnlock();
        return 0x809200ff;
    }
    if (flag != 0) {
        value |= 4;
    } else {
        value &= 0xfffffffb;
    }
    if (libpadSetMotionFilter(id, value) < 0) {
        libpadGiantUnlock();
        return 0x809200ff;
    }
    libpadGiantUnlock();
    return 0;
}
}   // namespace ns_scePadSetTiltCorrectionState

// @f4 0x141b33760
namespace ns_scePadSetVibration {
struct Vibration
{
    uint8_t largeMotor;
    uint8_t smallMotor;
};

extern bool scePadInit_data;
int32_t libpadGiantLock();
void libpadGiantUnlock();
int32_t libpadCheckValidHandle(int32_t controller);
int32_t libpadRumbleStartDualShockEffect2(int32_t controller, uint8_t smallMotor, uint8_t largeMotor);

int32_t scePadSetVibration(int32_t controller, const Vibration* vibration)
{
    const int32_t notInitialized = static_cast<int32_t>(0x80920005u);
    const int32_t invalidArgument = static_cast<int32_t>(0x80920001u);
    const int32_t invalidController = static_cast<int32_t>(0x80920003u);
    const int32_t operationFailed = static_cast<int32_t>(0x809200ffu);

    if (!scePadInit_data)
    {
        return notInitialized;
    }
    if (!vibration)
    {
        return invalidArgument;
    }
    if (libpadGiantLock() != 0)
    {
        return operationFailed;
    }
    if (libpadCheckValidHandle(controller) < 0)
    {
        libpadGiantUnlock();
        return invalidController;
    }
    const int32_t result = libpadRumbleStartDualShockEffect2(controller, vibration->smallMotor, vibration->largeMotor);
    if (result < 0)
    {
        libpadGiantUnlock();
        return operationFailed;
    }
    libpadGiantUnlock();
    return result;
}
}   // namespace ns_scePadSetVibration

// @f4 0x141b33810
namespace ns_scePadTerminate {
extern unsigned char scePadInit_data;
void termPadLibrary();

void scePadTerminate()
{
    if (scePadInit_data != 0)
    {
        termPadLibrary();
        scePadInit_data = 0;
    }
}
}   // namespace ns_scePadTerminate

// @f4 0x141b33830  bsdevices/pc/BSPCOrbisGamepadDevice.cpp:58
extern "C" void NiMemStream_ctor_uint64(void* self, void* src, uint32_t size);
extern "C" void BSInputDevice_LoadButtonInfoFromStream_NiBinaryStream(void* self, void* src);
extern "C" void ControlMap_SwitchGamepadBindings(void* self, uint32_t flag);
extern "C" void NiMemStream_dtor(void* self);
extern "C" char OrbisGamepadString;
extern "C" void* BSTSingletonSDMBase_pinstanceS_ControlMap;

extern "C" void BSPCOrbisGamepadDevice_Initialize(void* self)
{
    uint8_t buf[0x40];
    NiMemStream_ctor_uint64(buf, &OrbisGamepadString, 0x10F);
    BSInputDevice_LoadButtonInfoFromStream_NiBinaryStream(self, buf);
    ControlMap_SwitchGamepadBindings(BSTSingletonSDMBase_pinstanceS_ControlMap, PCPAD_ORBIS);
    NiMemStream_dtor(buf);
}

// @f4 0x141b33c40  bsdevices/pc/BSPCOrbisGamepadDevice.cpp:67
namespace ns_BSPCOrbisGamepadDevice_Shutdown {
void scePadClose(int count);

// src: reasoned layout: a count at +0xc
struct BSPCOrbisGamepadDevice {
    char unk00[0xc];
    int count;  // 0c
};

// src: reasoned; scePadClose with the count when it is positive. Name unknown.
void BSPCOrbisGamepadDevice_Shutdown(BSPCOrbisGamepadDevice* object)
{
    int count = object->count;
    if (count > 0) {
        scePadClose(count);
    }
}
}   // namespace ns_BSPCOrbisGamepadDevice_Shutdown

// @f4 0x141b33c60  bsdevices/pc/BSPCOrbisGamepadDevice.cpp:75
// src: PDB 1.10.155
__int64 memset_2(__int64, int, int);

// src: PDB 1.10.155
class BSPCOrbisGamepadDevice
{
public:
	// src: PDB 1.10.155
	char pad_0[0xB8];
	char PrevState[0x90];  // BSGamepadDevice::GamepadState<ScePadData>
	char CurrState[0x90];  // BSGamepadDevice::GamepadState<ScePadData>

	void ClearInputState();  // src: PDB 1.10.155
};

// src: PDB 1.10.155
void BSPCOrbisGamepadDevice::ClearInputState()
{
	memset_2((__int64)&this->PrevState, 0, 0x90);
	memset_2((__int64)&this->CurrState, 0, 0x90);
}

// @f4 0x141b33d10  bsdevices/pc/BSPCOrbisGamepadDevice.cpp:180
namespace ns_BSPCOrbisGamepadDevice_SetDeviceLight {
// Packs a red/green/blue colour into a zeroed four-byte colour and passes it with the device's id to the callee.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; ColorInput, PadColor and their fields are our own words.
struct ColorInput
{
    int32_t red;     // 0
    int32_t green;   // 4
    int32_t blue;    // 8
};

struct PadColor
{
    uint8_t red;
    uint8_t green;
    uint8_t blue;
    uint8_t unknown03;
};

void scePadSetLightBar(int32_t deviceID, PadColor* color);

// src: RTTI (BSPCOrbisGamepadDevice, slot 9 of its vtable); deviceID after CommonLibF4 BSInputDeviceManager.h
// (BSInputDevice)
class BSPCOrbisGamepadDevice
{
public:
    void SetDeviceLight(const ColorInput* color);

    uint8_t unknown000[0xC];
    int32_t deviceID;   // 0C
};

void BSPCOrbisGamepadDevice::SetDeviceLight(const ColorInput* aiColorA)
{
    PadColor lightColor = {};
    lightColor.red = static_cast<uint8_t>(aiColorA->red);
    lightColor.green = static_cast<uint8_t>(aiColorA->green);
    lightColor.blue = static_cast<uint8_t>(aiColorA->blue);
    scePadSetLightBar(deviceID, &lightColor);
}
}   // namespace ns_BSPCOrbisGamepadDevice_SetDeviceLight

// @f4 0x141b33d50  bsdevices/pc/BSPCOrbisGamepadDevice.cpp:191
namespace ns_BSPCOrbisGamepadDevice_ResetDeviceLight {
int scePadResetLightBar(unsigned int a_handle);

// An object whose 32-bit handle at +0xC is passed to a library call that returns a status code.
struct BSPCOrbisGamepadDevice
{
	void* unk00;
	int eDeviceType;
	unsigned int _DeviceID;  // 0C

	int BSPCOrbisGamepadDevice_ResetDeviceLight();
};

// Runs the call on the object's handle and returns its status.
int BSPCOrbisGamepadDevice::BSPCOrbisGamepadDevice_ResetDeviceLight()
{
	return scePadResetLightBar(_DeviceID);
}
}   // namespace ns_BSPCOrbisGamepadDevice_ResetDeviceLight

// @f4 0x141b33d60  bsdevices/pc/BSPCOrbisGamepadDevice.cpp:41
namespace ns_BSPCOrbisGamepadDevice_NormalizeThumbstickValue {
class BSPCOrbisGamepadDevice;

float BSGamepadDevice_FLerp(float outLow, float outHigh, float inLow, float inHigh, float value);  // maps value from [inLow, inHigh] to [outLow, outHigh]

// src: modding community (NiClamp, inlined)
inline float ClampStick(float value, float low, float high)
{
    if (value > high) {
        return high;
    }
    if (!(value >= low)) {
        return low;
    }
    return value;
}

// src: RTTI (slot 12 of BSPCOrbisGamepadDevice's vtable); the function's name is not known. Turns the raw stick
// position (0..255 per axis) into [-1, 1] on both axes; the vertical axis is flipped.
void BSPCOrbisGamepadDevice_NormalizeThumbstickValue(const BSPCOrbisGamepadDevice* device, int aiXHardware, int aiYHardware, float* arfXOut, float* arfYOut)
{
    *arfXOut = ClampStick(BSGamepadDevice_FLerp(-1.0f, 1.0f, 0.0f, 255.0f, (float)aiXHardware), -1.0f, 1.0f);
    *arfYOut = ClampStick(BSGamepadDevice_FLerp(-1.0f, 1.0f, 255.0f, 0.0f, (float)aiYHardware), -1.0f, 1.0f);
}
}   // namespace ns_BSPCOrbisGamepadDevice_NormalizeThumbstickValue

// @f4 0x141b34020
namespace ns_libpadResetLightBar {
// Three one-byte settings stored together.
struct ByteTriple
{
    uint8_t first;
    uint8_t second;
    uint8_t third;
};

// Object found by id; only the settings this function forwards are named.
struct IdObject
{
    uint8_t headerData[0x23b0];
    ByteTriple settings;  // 0x23b0
};

IdObject* getDeviceByHandle(uint32_t id, int flags);
int setSystemColor(IdObject* object);
int libpadSetLightBar2(uint32_t id, ByteTriple* settings);

// Re-applies the object's settings for id; 0x8001002D when there is no such object.
int libpadResetLightBar(uint32_t id)
{
    IdObject* object = getDeviceByHandle(id, 0);
    if (!object)
        return 0x8001002d;

    int result = setSystemColor(object);
    if (result != 0)
        return result;

    ByteTriple settings;
    settings.first = object->settings.first;
    settings.second = object->settings.second;
    settings.third = object->settings.third;
    return libpadSetLightBar2(id, &settings);
}
}   // namespace ns_libpadResetLightBar

// @f4 0x141b34090
namespace ns_libpadRumbleStartDualShockEffect2 {
extern "C" __int64 getDeviceByHandle(int aHandle, bool aRefresh);
extern "C" int libpadSendOutputReportAsync(int aHandle, void* apReport, unsigned short aSize, void (*apCallback)(int, int, int));
extern "C" __int64 libpadGetSystemTime();
extern "C" void libpadSetLightBar2_helper(int, int, int);

struct OutputReport
{
    unsigned char type;
    unsigned char flags;
    unsigned short reserved;
    unsigned char largeMotor;
    unsigned char smallMotor;
    unsigned char rest[26];
};

// Starts a dual-shock rumble effect on the device. // src: PDB 1.10.155 (_libpadRumbleStartDualShockEffect2)
extern "C" int libpadRumbleStartDualShockEffect2(int aHandle, unsigned char aLarge, unsigned char aSmall)
{
    unsigned int result = 0;
    __int64 device = getDeviceByHandle(aHandle, 0);
    if (device == 0)
        return 0x8001002d;

    if (*(unsigned char*)device != 0)
    {
        __int64 first = *(__int64*)(device + 0x2390);
        __int64 report;
        bool fresh;

        if (first == 0)
        {
            report = device + 0x2350;
            *(__int64*)(device + 0x2390) = report;
            memset((void*)report, 0, 32);
            fresh = true;
        }
        else
        {
            report = *(__int64*)(device + 0x2398);
            if (report == 0)
            {
                report = device + 0x2350;
                if (first == device + 0x2350)
                    report = device + 0x2370;
                *(__int64*)(device + 0x2398) = report;
            }
            fresh = false;
        }

        if (report == 0)
            return 0x80010004;

        OutputReport* out = (OutputReport*)report;
        if (fresh)
        {
            memset(out, 0, 32);
            out->type = 5;
            out->flags = 1;
            out->largeMotor = aLarge;
            out->smallMotor = aSmall;
            result = libpadSendOutputReportAsync(*(unsigned int*)(device + 8), out, 32, libpadSetLightBar2_helper);
        }
        else
        {
            out->flags |= 1;
            out->type = 5;
            out->largeMotor = aLarge;
            out->smallMotor = aSmall;
        }

        if (aLarge != 0 || aSmall != 0)
        {
            *(unsigned char*)(device + 0x23a0) = 1;
            *(__int64*)(device + 0x23a8) = libpadGetSystemTime();
        }
        else
        {
            *(unsigned char*)(device + 0x23a0) = aSmall;
        }
    }

    return result;
}
}   // namespace ns_libpadRumbleStartDualShockEffect2

// @f4 0x141b34340
namespace ns_libpadSetLightBar2 {
struct LocalCommand
{
    uint8_t type;
    uint8_t flags;
    uint8_t unk02;
    uint8_t unk03;
    uint8_t unk04;
    uint8_t unk05;
    uint8_t red;
    uint8_t green;
    uint8_t blue;
    uint8_t unk09;
    uint16_t unk0A;
    uint32_t unk0C;
    uint64_t unk10;
    uint64_t unk18;
};

struct Device
{
    typedef LocalCommand Command;

    Command* AcquireCommand(bool& isNew)
    {
        Command* command = currentCommand;
        if (!command) {
            command = &commandBuffer0;
            currentCommand = command;
            memset(command, 0, sizeof(Command));
            isNew = true;
        } else {
            Command* current = command;
            command = pendingCommand;
            if (!command) {
                command = (current == &commandBuffer0) ? &commandBuffer1 : &commandBuffer0;
                pendingCommand = command;
            }
            isNew = false;
        }
        return command;
    }

    bool active;
    uint8_t unk01;
    uint16_t unk02;
    uint32_t unk04;
    uint32_t handle;
    uint32_t unk0C;
    uint64_t unk0010;
    uint64_t unk0018;
    uint64_t unk0020;
    uint64_t unk0028;
    uint64_t unk0030;
    uint64_t unk0038;
    uint64_t unk0040;
    uint64_t unk0048;
    uint64_t unk0050;
    uint64_t unk0058;
    uint64_t unk0060;
    uint64_t unk0068;
    uint64_t unk0070;
    uint64_t unk0078;
    uint64_t unk0080;
    uint64_t unk0088;
    uint64_t unk0090;
    uint64_t unk0098;
    uint64_t unk00A0;
    uint64_t unk00A8;
    uint64_t unk00B0;
    uint64_t unk00B8;
    uint64_t unk00C0;
    uint64_t unk00C8;
    uint64_t unk00D0;
    uint64_t unk00D8;
    uint64_t unk00E0;
    uint64_t unk00E8;
    uint64_t unk00F0;
    uint64_t unk00F8;
    uint64_t unk0100;
    uint64_t unk0108;
    uint64_t unk0110;
    uint64_t unk0118;
    uint64_t unk0120;
    uint64_t unk0128;
    uint64_t unk0130;
    uint64_t unk0138;
    uint64_t unk0140;
    uint64_t unk0148;
    uint64_t unk0150;
    uint64_t unk0158;
    uint64_t unk0160;
    uint64_t unk0168;
    uint64_t unk0170;
    uint64_t unk0178;
    uint64_t unk0180;
    uint64_t unk0188;
    uint64_t unk0190;
    uint64_t unk0198;
    uint64_t unk01A0;
    uint64_t unk01A8;
    uint64_t unk01B0;
    uint64_t unk01B8;
    uint64_t unk01C0;
    uint64_t unk01C8;
    uint64_t unk01D0;
    uint64_t unk01D8;
    uint64_t unk01E0;
    uint64_t unk01E8;
    uint64_t unk01F0;
    uint64_t unk01F8;
    uint64_t unk0200;
    uint64_t unk0208;
    uint64_t unk0210;
    uint64_t unk0218;
    uint64_t unk0220;
    uint64_t unk0228;
    uint64_t unk0230;
    uint64_t unk0238;
    uint64_t unk0240;
    uint64_t unk0248;
    uint64_t unk0250;
    uint64_t unk0258;
    uint64_t unk0260;
    uint64_t unk0268;
    uint64_t unk0270;
    uint64_t unk0278;
    uint64_t unk0280;
    uint64_t unk0288;
    uint64_t unk0290;
    uint64_t unk0298;
    uint64_t unk02A0;
    uint64_t unk02A8;
    uint64_t unk02B0;
    uint64_t unk02B8;
    uint64_t unk02C0;
    uint64_t unk02C8;
    uint64_t unk02D0;
    uint64_t unk02D8;
    uint64_t unk02E0;
    uint64_t unk02E8;
    uint64_t unk02F0;
    uint64_t unk02F8;
    uint64_t unk0300;
    uint64_t unk0308;
    uint64_t unk0310;
    uint64_t unk0318;
    uint64_t unk0320;
    uint64_t unk0328;
    uint64_t unk0330;
    uint64_t unk0338;
    uint64_t unk0340;
    uint64_t unk0348;
    uint64_t unk0350;
    uint64_t unk0358;
    uint64_t unk0360;
    uint64_t unk0368;
    uint64_t unk0370;
    uint64_t unk0378;
    uint64_t unk0380;
    uint64_t unk0388;
    uint64_t unk0390;
    uint64_t unk0398;
    uint64_t unk03A0;
    uint64_t unk03A8;
    uint64_t unk03B0;
    uint64_t unk03B8;
    uint64_t unk03C0;
    uint64_t unk03C8;
    uint64_t unk03D0;
    uint64_t unk03D8;
    uint64_t unk03E0;
    uint64_t unk03E8;
    uint64_t unk03F0;
    uint64_t unk03F8;
    uint64_t unk0400;
    uint64_t unk0408;
    uint64_t unk0410;
    uint64_t unk0418;
    uint64_t unk0420;
    uint64_t unk0428;
    uint64_t unk0430;
    uint64_t unk0438;
    uint64_t unk0440;
    uint64_t unk0448;
    uint64_t unk0450;
    uint64_t unk0458;
    uint64_t unk0460;
    uint64_t unk0468;
    uint64_t unk0470;
    uint64_t unk0478;
    uint64_t unk0480;
    uint64_t unk0488;
    uint64_t unk0490;
    uint64_t unk0498;
    uint64_t unk04A0;
    uint64_t unk04A8;
    uint64_t unk04B0;
    uint64_t unk04B8;
    uint64_t unk04C0;
    uint64_t unk04C8;
    uint64_t unk04D0;
    uint64_t unk04D8;
    uint64_t unk04E0;
    uint64_t unk04E8;
    uint64_t unk04F0;
    uint64_t unk04F8;
    uint64_t unk0500;
    uint64_t unk0508;
    uint64_t unk0510;
    uint64_t unk0518;
    uint64_t unk0520;
    uint64_t unk0528;
    uint64_t unk0530;
    uint64_t unk0538;
    uint64_t unk0540;
    uint64_t unk0548;
    uint64_t unk0550;
    uint64_t unk0558;
    uint64_t unk0560;
    uint64_t unk0568;
    uint64_t unk0570;
    uint64_t unk0578;
    uint64_t unk0580;
    uint64_t unk0588;
    uint64_t unk0590;
    uint64_t unk0598;
    uint64_t unk05A0;
    uint64_t unk05A8;
    uint64_t unk05B0;
    uint64_t unk05B8;
    uint64_t unk05C0;
    uint64_t unk05C8;
    uint64_t unk05D0;
    uint64_t unk05D8;
    uint64_t unk05E0;
    uint64_t unk05E8;
    uint64_t unk05F0;
    uint64_t unk05F8;
    uint64_t unk0600;
    uint64_t unk0608;
    uint64_t unk0610;
    uint64_t unk0618;
    uint64_t unk0620;
    uint64_t unk0628;
    uint64_t unk0630;
    uint64_t unk0638;
    uint64_t unk0640;
    uint64_t unk0648;
    uint64_t unk0650;
    uint64_t unk0658;
    uint64_t unk0660;
    uint64_t unk0668;
    uint64_t unk0670;
    uint64_t unk0678;
    uint64_t unk0680;
    uint64_t unk0688;
    uint64_t unk0690;
    uint64_t unk0698;
    uint64_t unk06A0;
    uint64_t unk06A8;
    uint64_t unk06B0;
    uint64_t unk06B8;
    uint64_t unk06C0;
    uint64_t unk06C8;
    uint64_t unk06D0;
    uint64_t unk06D8;
    uint64_t unk06E0;
    uint64_t unk06E8;
    uint64_t unk06F0;
    uint64_t unk06F8;
    uint64_t unk0700;
    uint64_t unk0708;
    uint64_t unk0710;
    uint64_t unk0718;
    uint64_t unk0720;
    uint64_t unk0728;
    uint64_t unk0730;
    uint64_t unk0738;
    uint64_t unk0740;
    uint64_t unk0748;
    uint64_t unk0750;
    uint64_t unk0758;
    uint64_t unk0760;
    uint64_t unk0768;
    uint64_t unk0770;
    uint64_t unk0778;
    uint64_t unk0780;
    uint64_t unk0788;
    uint64_t unk0790;
    uint64_t unk0798;
    uint64_t unk07A0;
    uint64_t unk07A8;
    uint64_t unk07B0;
    uint64_t unk07B8;
    uint64_t unk07C0;
    uint64_t unk07C8;
    uint64_t unk07D0;
    uint64_t unk07D8;
    uint64_t unk07E0;
    uint64_t unk07E8;
    uint64_t unk07F0;
    uint64_t unk07F8;
    uint64_t unk0800;
    uint64_t unk0808;
    uint64_t unk0810;
    uint64_t unk0818;
    uint64_t unk0820;
    uint64_t unk0828;
    uint64_t unk0830;
    uint64_t unk0838;
    uint64_t unk0840;
    uint64_t unk0848;
    uint64_t unk0850;
    uint64_t unk0858;
    uint64_t unk0860;
    uint64_t unk0868;
    uint64_t unk0870;
    uint64_t unk0878;
    uint64_t unk0880;
    uint64_t unk0888;
    uint64_t unk0890;
    uint64_t unk0898;
    uint64_t unk08A0;
    uint64_t unk08A8;
    uint64_t unk08B0;
    uint64_t unk08B8;
    uint64_t unk08C0;
    uint64_t unk08C8;
    uint64_t unk08D0;
    uint64_t unk08D8;
    uint64_t unk08E0;
    uint64_t unk08E8;
    uint64_t unk08F0;
    uint64_t unk08F8;
    uint64_t unk0900;
    uint64_t unk0908;
    uint64_t unk0910;
    uint64_t unk0918;
    uint64_t unk0920;
    uint64_t unk0928;
    uint64_t unk0930;
    uint64_t unk0938;
    uint64_t unk0940;
    uint64_t unk0948;
    uint64_t unk0950;
    uint64_t unk0958;
    uint64_t unk0960;
    uint64_t unk0968;
    uint64_t unk0970;
    uint64_t unk0978;
    uint64_t unk0980;
    uint64_t unk0988;
    uint64_t unk0990;
    uint64_t unk0998;
    uint64_t unk09A0;
    uint64_t unk09A8;
    uint64_t unk09B0;
    uint64_t unk09B8;
    uint64_t unk09C0;
    uint64_t unk09C8;
    uint64_t unk09D0;
    uint64_t unk09D8;
    uint64_t unk09E0;
    uint64_t unk09E8;
    uint64_t unk09F0;
    uint64_t unk09F8;
    uint64_t unk0A00;
    uint64_t unk0A08;
    uint64_t unk0A10;
    uint64_t unk0A18;
    uint64_t unk0A20;
    uint64_t unk0A28;
    uint64_t unk0A30;
    uint64_t unk0A38;
    uint64_t unk0A40;
    uint64_t unk0A48;
    uint64_t unk0A50;
    uint64_t unk0A58;
    uint64_t unk0A60;
    uint64_t unk0A68;
    uint64_t unk0A70;
    uint64_t unk0A78;
    uint64_t unk0A80;
    uint64_t unk0A88;
    uint64_t unk0A90;
    uint64_t unk0A98;
    uint64_t unk0AA0;
    uint64_t unk0AA8;
    uint64_t unk0AB0;
    uint64_t unk0AB8;
    uint64_t unk0AC0;
    uint64_t unk0AC8;
    uint64_t unk0AD0;
    uint64_t unk0AD8;
    uint64_t unk0AE0;
    uint64_t unk0AE8;
    uint64_t unk0AF0;
    uint64_t unk0AF8;
    uint64_t unk0B00;
    uint64_t unk0B08;
    uint64_t unk0B10;
    uint64_t unk0B18;
    uint64_t unk0B20;
    uint64_t unk0B28;
    uint64_t unk0B30;
    uint64_t unk0B38;
    uint64_t unk0B40;
    uint64_t unk0B48;
    uint64_t unk0B50;
    uint64_t unk0B58;
    uint64_t unk0B60;
    uint64_t unk0B68;
    uint64_t unk0B70;
    uint64_t unk0B78;
    uint64_t unk0B80;
    uint64_t unk0B88;
    uint64_t unk0B90;
    uint64_t unk0B98;
    uint64_t unk0BA0;
    uint64_t unk0BA8;
    uint64_t unk0BB0;
    uint64_t unk0BB8;
    uint64_t unk0BC0;
    uint64_t unk0BC8;
    uint64_t unk0BD0;
    uint64_t unk0BD8;
    uint64_t unk0BE0;
    uint64_t unk0BE8;
    uint64_t unk0BF0;
    uint64_t unk0BF8;
    uint64_t unk0C00;
    uint64_t unk0C08;
    uint64_t unk0C10;
    uint64_t unk0C18;
    uint64_t unk0C20;
    uint64_t unk0C28;
    uint64_t unk0C30;
    uint64_t unk0C38;
    uint64_t unk0C40;
    uint64_t unk0C48;
    uint64_t unk0C50;
    uint64_t unk0C58;
    uint64_t unk0C60;
    uint64_t unk0C68;
    uint64_t unk0C70;
    uint64_t unk0C78;
    uint64_t unk0C80;
    uint64_t unk0C88;
    uint64_t unk0C90;
    uint64_t unk0C98;
    uint64_t unk0CA0;
    uint64_t unk0CA8;
    uint64_t unk0CB0;
    uint64_t unk0CB8;
    uint64_t unk0CC0;
    uint64_t unk0CC8;
    uint64_t unk0CD0;
    uint64_t unk0CD8;
    uint64_t unk0CE0;
    uint64_t unk0CE8;
    uint64_t unk0CF0;
    uint64_t unk0CF8;
    uint64_t unk0D00;
    uint64_t unk0D08;
    uint64_t unk0D10;
    uint64_t unk0D18;
    uint64_t unk0D20;
    uint64_t unk0D28;
    uint64_t unk0D30;
    uint64_t unk0D38;
    uint64_t unk0D40;
    uint64_t unk0D48;
    uint64_t unk0D50;
    uint64_t unk0D58;
    uint64_t unk0D60;
    uint64_t unk0D68;
    uint64_t unk0D70;
    uint64_t unk0D78;
    uint64_t unk0D80;
    uint64_t unk0D88;
    uint64_t unk0D90;
    uint64_t unk0D98;
    uint64_t unk0DA0;
    uint64_t unk0DA8;
    uint64_t unk0DB0;
    uint64_t unk0DB8;
    uint64_t unk0DC0;
    uint64_t unk0DC8;
    uint64_t unk0DD0;
    uint64_t unk0DD8;
    uint64_t unk0DE0;
    uint64_t unk0DE8;
    uint64_t unk0DF0;
    uint64_t unk0DF8;
    uint64_t unk0E00;
    uint64_t unk0E08;
    uint64_t unk0E10;
    uint64_t unk0E18;
    uint64_t unk0E20;
    uint64_t unk0E28;
    uint64_t unk0E30;
    uint64_t unk0E38;
    uint64_t unk0E40;
    uint64_t unk0E48;
    uint64_t unk0E50;
    uint64_t unk0E58;
    uint64_t unk0E60;
    uint64_t unk0E68;
    uint64_t unk0E70;
    uint64_t unk0E78;
    uint64_t unk0E80;
    uint64_t unk0E88;
    uint64_t unk0E90;
    uint64_t unk0E98;
    uint64_t unk0EA0;
    uint64_t unk0EA8;
    uint64_t unk0EB0;
    uint64_t unk0EB8;
    uint64_t unk0EC0;
    uint64_t unk0EC8;
    uint64_t unk0ED0;
    uint64_t unk0ED8;
    uint64_t unk0EE0;
    uint64_t unk0EE8;
    uint64_t unk0EF0;
    uint64_t unk0EF8;
    uint64_t unk0F00;
    uint64_t unk0F08;
    uint64_t unk0F10;
    uint64_t unk0F18;
    uint64_t unk0F20;
    uint64_t unk0F28;
    uint64_t unk0F30;
    uint64_t unk0F38;
    uint64_t unk0F40;
    uint64_t unk0F48;
    uint64_t unk0F50;
    uint64_t unk0F58;
    uint64_t unk0F60;
    uint64_t unk0F68;
    uint64_t unk0F70;
    uint64_t unk0F78;
    uint64_t unk0F80;
    uint64_t unk0F88;
    uint64_t unk0F90;
    uint64_t unk0F98;
    uint64_t unk0FA0;
    uint64_t unk0FA8;
    uint64_t unk0FB0;
    uint64_t unk0FB8;
    uint64_t unk0FC0;
    uint64_t unk0FC8;
    uint64_t unk0FD0;
    uint64_t unk0FD8;
    uint64_t unk0FE0;
    uint64_t unk0FE8;
    uint64_t unk0FF0;
    uint64_t unk0FF8;
    uint64_t unk1000;
    uint64_t unk1008;
    uint64_t unk1010;
    uint64_t unk1018;
    uint64_t unk1020;
    uint64_t unk1028;
    uint64_t unk1030;
    uint64_t unk1038;
    uint64_t unk1040;
    uint64_t unk1048;
    uint64_t unk1050;
    uint64_t unk1058;
    uint64_t unk1060;
    uint64_t unk1068;
    uint64_t unk1070;
    uint64_t unk1078;
    uint64_t unk1080;
    uint64_t unk1088;
    uint64_t unk1090;
    uint64_t unk1098;
    uint64_t unk10A0;
    uint64_t unk10A8;
    uint64_t unk10B0;
    uint64_t unk10B8;
    uint64_t unk10C0;
    uint64_t unk10C8;
    uint64_t unk10D0;
    uint64_t unk10D8;
    uint64_t unk10E0;
    uint64_t unk10E8;
    uint64_t unk10F0;
    uint64_t unk10F8;
    uint64_t unk1100;
    uint64_t unk1108;
    uint64_t unk1110;
    uint64_t unk1118;
    uint64_t unk1120;
    uint64_t unk1128;
    uint64_t unk1130;
    uint64_t unk1138;
    uint64_t unk1140;
    uint64_t unk1148;
    uint64_t unk1150;
    uint64_t unk1158;
    uint64_t unk1160;
    uint64_t unk1168;
    uint64_t unk1170;
    uint64_t unk1178;
    uint64_t unk1180;
    uint64_t unk1188;
    uint64_t unk1190;
    uint64_t unk1198;
    uint64_t unk11A0;
    uint64_t unk11A8;
    uint64_t unk11B0;
    uint64_t unk11B8;
    uint64_t unk11C0;
    uint64_t unk11C8;
    uint64_t unk11D0;
    uint64_t unk11D8;
    uint64_t unk11E0;
    uint64_t unk11E8;
    uint64_t unk11F0;
    uint64_t unk11F8;
    uint64_t unk1200;
    uint64_t unk1208;
    uint64_t unk1210;
    uint64_t unk1218;
    uint64_t unk1220;
    uint64_t unk1228;
    uint64_t unk1230;
    uint64_t unk1238;
    uint64_t unk1240;
    uint64_t unk1248;
    uint64_t unk1250;
    uint64_t unk1258;
    uint64_t unk1260;
    uint64_t unk1268;
    uint64_t unk1270;
    uint64_t unk1278;
    uint64_t unk1280;
    uint64_t unk1288;
    uint64_t unk1290;
    uint64_t unk1298;
    uint64_t unk12A0;
    uint64_t unk12A8;
    uint64_t unk12B0;
    uint64_t unk12B8;
    uint64_t unk12C0;
    uint64_t unk12C8;
    uint64_t unk12D0;
    uint64_t unk12D8;
    uint64_t unk12E0;
    uint64_t unk12E8;
    uint64_t unk12F0;
    uint64_t unk12F8;
    uint64_t unk1300;
    uint64_t unk1308;
    uint64_t unk1310;
    uint64_t unk1318;
    uint64_t unk1320;
    uint64_t unk1328;
    uint64_t unk1330;
    uint64_t unk1338;
    uint64_t unk1340;
    uint64_t unk1348;
    uint64_t unk1350;
    uint64_t unk1358;
    uint64_t unk1360;
    uint64_t unk1368;
    uint64_t unk1370;
    uint64_t unk1378;
    uint64_t unk1380;
    uint64_t unk1388;
    uint64_t unk1390;
    uint64_t unk1398;
    uint64_t unk13A0;
    uint64_t unk13A8;
    uint64_t unk13B0;
    uint64_t unk13B8;
    uint64_t unk13C0;
    uint64_t unk13C8;
    uint64_t unk13D0;
    uint64_t unk13D8;
    uint64_t unk13E0;
    uint64_t unk13E8;
    uint64_t unk13F0;
    uint64_t unk13F8;
    uint64_t unk1400;
    uint64_t unk1408;
    uint64_t unk1410;
    uint64_t unk1418;
    uint64_t unk1420;
    uint64_t unk1428;
    uint64_t unk1430;
    uint64_t unk1438;
    uint64_t unk1440;
    uint64_t unk1448;
    uint64_t unk1450;
    uint64_t unk1458;
    uint64_t unk1460;
    uint64_t unk1468;
    uint64_t unk1470;
    uint64_t unk1478;
    uint64_t unk1480;
    uint64_t unk1488;
    uint64_t unk1490;
    uint64_t unk1498;
    uint64_t unk14A0;
    uint64_t unk14A8;
    uint64_t unk14B0;
    uint64_t unk14B8;
    uint64_t unk14C0;
    uint64_t unk14C8;
    uint64_t unk14D0;
    uint64_t unk14D8;
    uint64_t unk14E0;
    uint64_t unk14E8;
    uint64_t unk14F0;
    uint64_t unk14F8;
    uint64_t unk1500;
    uint64_t unk1508;
    uint64_t unk1510;
    uint64_t unk1518;
    uint64_t unk1520;
    uint64_t unk1528;
    uint64_t unk1530;
    uint64_t unk1538;
    uint64_t unk1540;
    uint64_t unk1548;
    uint64_t unk1550;
    uint64_t unk1558;
    uint64_t unk1560;
    uint64_t unk1568;
    uint64_t unk1570;
    uint64_t unk1578;
    uint64_t unk1580;
    uint64_t unk1588;
    uint64_t unk1590;
    uint64_t unk1598;
    uint64_t unk15A0;
    uint64_t unk15A8;
    uint64_t unk15B0;
    uint64_t unk15B8;
    uint64_t unk15C0;
    uint64_t unk15C8;
    uint64_t unk15D0;
    uint64_t unk15D8;
    uint64_t unk15E0;
    uint64_t unk15E8;
    uint64_t unk15F0;
    uint64_t unk15F8;
    uint64_t unk1600;
    uint64_t unk1608;
    uint64_t unk1610;
    uint64_t unk1618;
    uint64_t unk1620;
    uint64_t unk1628;
    uint64_t unk1630;
    uint64_t unk1638;
    uint64_t unk1640;
    uint64_t unk1648;
    uint64_t unk1650;
    uint64_t unk1658;
    uint64_t unk1660;
    uint64_t unk1668;
    uint64_t unk1670;
    uint64_t unk1678;
    uint64_t unk1680;
    uint64_t unk1688;
    uint64_t unk1690;
    uint64_t unk1698;
    uint64_t unk16A0;
    uint64_t unk16A8;
    uint64_t unk16B0;
    uint64_t unk16B8;
    uint64_t unk16C0;
    uint64_t unk16C8;
    uint64_t unk16D0;
    uint64_t unk16D8;
    uint64_t unk16E0;
    uint64_t unk16E8;
    uint64_t unk16F0;
    uint64_t unk16F8;
    uint64_t unk1700;
    uint64_t unk1708;
    uint64_t unk1710;
    uint64_t unk1718;
    uint64_t unk1720;
    uint64_t unk1728;
    uint64_t unk1730;
    uint64_t unk1738;
    uint64_t unk1740;
    uint64_t unk1748;
    uint64_t unk1750;
    uint64_t unk1758;
    uint64_t unk1760;
    uint64_t unk1768;
    uint64_t unk1770;
    uint64_t unk1778;
    uint64_t unk1780;
    uint64_t unk1788;
    uint64_t unk1790;
    uint64_t unk1798;
    uint64_t unk17A0;
    uint64_t unk17A8;
    uint64_t unk17B0;
    uint64_t unk17B8;
    uint64_t unk17C0;
    uint64_t unk17C8;
    uint64_t unk17D0;
    uint64_t unk17D8;
    uint64_t unk17E0;
    uint64_t unk17E8;
    uint64_t unk17F0;
    uint64_t unk17F8;
    uint64_t unk1800;
    uint64_t unk1808;
    uint64_t unk1810;
    uint64_t unk1818;
    uint64_t unk1820;
    uint64_t unk1828;
    uint64_t unk1830;
    uint64_t unk1838;
    uint64_t unk1840;
    uint64_t unk1848;
    uint64_t unk1850;
    uint64_t unk1858;
    uint64_t unk1860;
    uint64_t unk1868;
    uint64_t unk1870;
    uint64_t unk1878;
    uint64_t unk1880;
    uint64_t unk1888;
    uint64_t unk1890;
    uint64_t unk1898;
    uint64_t unk18A0;
    uint64_t unk18A8;
    uint64_t unk18B0;
    uint64_t unk18B8;
    uint64_t unk18C0;
    uint64_t unk18C8;
    uint64_t unk18D0;
    uint64_t unk18D8;
    uint64_t unk18E0;
    uint64_t unk18E8;
    uint64_t unk18F0;
    uint64_t unk18F8;
    uint64_t unk1900;
    uint64_t unk1908;
    uint64_t unk1910;
    uint64_t unk1918;
    uint64_t unk1920;
    uint64_t unk1928;
    uint64_t unk1930;
    uint64_t unk1938;
    uint64_t unk1940;
    uint64_t unk1948;
    uint64_t unk1950;
    uint64_t unk1958;
    uint64_t unk1960;
    uint64_t unk1968;
    uint64_t unk1970;
    uint64_t unk1978;
    uint64_t unk1980;
    uint64_t unk1988;
    uint64_t unk1990;
    uint64_t unk1998;
    uint64_t unk19A0;
    uint64_t unk19A8;
    uint64_t unk19B0;
    uint64_t unk19B8;
    uint64_t unk19C0;
    uint64_t unk19C8;
    uint64_t unk19D0;
    uint64_t unk19D8;
    uint64_t unk19E0;
    uint64_t unk19E8;
    uint64_t unk19F0;
    uint64_t unk19F8;
    uint64_t unk1A00;
    uint64_t unk1A08;
    uint64_t unk1A10;
    uint64_t unk1A18;
    uint64_t unk1A20;
    uint64_t unk1A28;
    uint64_t unk1A30;
    uint64_t unk1A38;
    uint64_t unk1A40;
    uint64_t unk1A48;
    uint64_t unk1A50;
    uint64_t unk1A58;
    uint64_t unk1A60;
    uint64_t unk1A68;
    uint64_t unk1A70;
    uint64_t unk1A78;
    uint64_t unk1A80;
    uint64_t unk1A88;
    uint64_t unk1A90;
    uint64_t unk1A98;
    uint64_t unk1AA0;
    uint64_t unk1AA8;
    uint64_t unk1AB0;
    uint64_t unk1AB8;
    uint64_t unk1AC0;
    uint64_t unk1AC8;
    uint64_t unk1AD0;
    uint64_t unk1AD8;
    uint64_t unk1AE0;
    uint64_t unk1AE8;
    uint64_t unk1AF0;
    uint64_t unk1AF8;
    uint64_t unk1B00;
    uint64_t unk1B08;
    uint64_t unk1B10;
    uint64_t unk1B18;
    uint64_t unk1B20;
    uint64_t unk1B28;
    uint64_t unk1B30;
    uint64_t unk1B38;
    uint64_t unk1B40;
    uint64_t unk1B48;
    uint64_t unk1B50;
    uint64_t unk1B58;
    uint64_t unk1B60;
    uint64_t unk1B68;
    uint64_t unk1B70;
    uint64_t unk1B78;
    uint64_t unk1B80;
    uint64_t unk1B88;
    uint64_t unk1B90;
    uint64_t unk1B98;
    uint64_t unk1BA0;
    uint64_t unk1BA8;
    uint64_t unk1BB0;
    uint64_t unk1BB8;
    uint64_t unk1BC0;
    uint64_t unk1BC8;
    uint64_t unk1BD0;
    uint64_t unk1BD8;
    uint64_t unk1BE0;
    uint64_t unk1BE8;
    uint64_t unk1BF0;
    uint64_t unk1BF8;
    uint64_t unk1C00;
    uint64_t unk1C08;
    uint64_t unk1C10;
    uint64_t unk1C18;
    uint64_t unk1C20;
    uint64_t unk1C28;
    uint64_t unk1C30;
    uint64_t unk1C38;
    uint64_t unk1C40;
    uint64_t unk1C48;
    uint64_t unk1C50;
    uint64_t unk1C58;
    uint64_t unk1C60;
    uint64_t unk1C68;
    uint64_t unk1C70;
    uint64_t unk1C78;
    uint64_t unk1C80;
    uint64_t unk1C88;
    uint64_t unk1C90;
    uint64_t unk1C98;
    uint64_t unk1CA0;
    uint64_t unk1CA8;
    uint64_t unk1CB0;
    uint64_t unk1CB8;
    uint64_t unk1CC0;
    uint64_t unk1CC8;
    uint64_t unk1CD0;
    uint64_t unk1CD8;
    uint64_t unk1CE0;
    uint64_t unk1CE8;
    uint64_t unk1CF0;
    uint64_t unk1CF8;
    uint64_t unk1D00;
    uint64_t unk1D08;
    uint64_t unk1D10;
    uint64_t unk1D18;
    uint64_t unk1D20;
    uint64_t unk1D28;
    uint64_t unk1D30;
    uint64_t unk1D38;
    uint64_t unk1D40;
    uint64_t unk1D48;
    uint64_t unk1D50;
    uint64_t unk1D58;
    uint64_t unk1D60;
    uint64_t unk1D68;
    uint64_t unk1D70;
    uint64_t unk1D78;
    uint64_t unk1D80;
    uint64_t unk1D88;
    uint64_t unk1D90;
    uint64_t unk1D98;
    uint64_t unk1DA0;
    uint64_t unk1DA8;
    uint64_t unk1DB0;
    uint64_t unk1DB8;
    uint64_t unk1DC0;
    uint64_t unk1DC8;
    uint64_t unk1DD0;
    uint64_t unk1DD8;
    uint64_t unk1DE0;
    uint64_t unk1DE8;
    uint64_t unk1DF0;
    uint64_t unk1DF8;
    uint64_t unk1E00;
    uint64_t unk1E08;
    uint64_t unk1E10;
    uint64_t unk1E18;
    uint64_t unk1E20;
    uint64_t unk1E28;
    uint64_t unk1E30;
    uint64_t unk1E38;
    uint64_t unk1E40;
    uint64_t unk1E48;
    uint64_t unk1E50;
    uint64_t unk1E58;
    uint64_t unk1E60;
    uint64_t unk1E68;
    uint64_t unk1E70;
    uint64_t unk1E78;
    uint64_t unk1E80;
    uint64_t unk1E88;
    uint64_t unk1E90;
    uint64_t unk1E98;
    uint64_t unk1EA0;
    uint64_t unk1EA8;
    uint64_t unk1EB0;
    uint64_t unk1EB8;
    uint64_t unk1EC0;
    uint64_t unk1EC8;
    uint64_t unk1ED0;
    uint64_t unk1ED8;
    uint64_t unk1EE0;
    uint64_t unk1EE8;
    uint64_t unk1EF0;
    uint64_t unk1EF8;
    uint64_t unk1F00;
    uint64_t unk1F08;
    uint64_t unk1F10;
    uint64_t unk1F18;
    uint64_t unk1F20;
    uint64_t unk1F28;
    uint64_t unk1F30;
    uint64_t unk1F38;
    uint64_t unk1F40;
    uint64_t unk1F48;
    uint64_t unk1F50;
    uint64_t unk1F58;
    uint64_t unk1F60;
    uint64_t unk1F68;
    uint64_t unk1F70;
    uint64_t unk1F78;
    uint64_t unk1F80;
    uint64_t unk1F88;
    uint64_t unk1F90;
    uint64_t unk1F98;
    uint64_t unk1FA0;
    uint64_t unk1FA8;
    uint64_t unk1FB0;
    uint64_t unk1FB8;
    uint64_t unk1FC0;
    uint64_t unk1FC8;
    uint64_t unk1FD0;
    uint64_t unk1FD8;
    uint64_t unk1FE0;
    uint64_t unk1FE8;
    uint64_t unk1FF0;
    uint64_t unk1FF8;
    uint64_t unk2000;
    uint64_t unk2008;
    uint64_t unk2010;
    uint64_t unk2018;
    uint64_t unk2020;
    uint64_t unk2028;
    uint64_t unk2030;
    uint64_t unk2038;
    uint64_t unk2040;
    uint64_t unk2048;
    uint64_t unk2050;
    uint64_t unk2058;
    uint64_t unk2060;
    uint64_t unk2068;
    uint64_t unk2070;
    uint64_t unk2078;
    uint64_t unk2080;
    uint64_t unk2088;
    uint64_t unk2090;
    uint64_t unk2098;
    uint64_t unk20A0;
    uint64_t unk20A8;
    uint64_t unk20B0;
    uint64_t unk20B8;
    uint64_t unk20C0;
    uint64_t unk20C8;
    uint64_t unk20D0;
    uint64_t unk20D8;
    uint64_t unk20E0;
    uint64_t unk20E8;
    uint64_t unk20F0;
    uint64_t unk20F8;
    uint64_t unk2100;
    uint64_t unk2108;
    uint64_t unk2110;
    uint64_t unk2118;
    uint64_t unk2120;
    uint64_t unk2128;
    uint64_t unk2130;
    uint64_t unk2138;
    uint64_t unk2140;
    uint64_t unk2148;
    uint64_t unk2150;
    uint64_t unk2158;
    uint64_t unk2160;
    uint64_t unk2168;
    uint64_t unk2170;
    uint64_t unk2178;
    uint64_t unk2180;
    uint64_t unk2188;
    uint64_t unk2190;
    uint64_t unk2198;
    uint64_t unk21A0;
    uint64_t unk21A8;
    uint64_t unk21B0;
    uint64_t unk21B8;
    uint64_t unk21C0;
    uint64_t unk21C8;
    uint64_t unk21D0;
    uint64_t unk21D8;
    uint64_t unk21E0;
    uint64_t unk21E8;
    uint64_t unk21F0;
    uint64_t unk21F8;
    uint64_t unk2200;
    uint64_t unk2208;
    uint64_t unk2210;
    uint64_t unk2218;
    uint64_t unk2220;
    uint64_t unk2228;
    uint64_t unk2230;
    uint64_t unk2238;
    uint64_t unk2240;
    uint64_t unk2248;
    uint64_t unk2250;
    uint64_t unk2258;
    uint64_t unk2260;
    uint64_t unk2268;
    uint64_t unk2270;
    uint64_t unk2278;
    uint64_t unk2280;
    uint64_t unk2288;
    uint64_t unk2290;
    uint64_t unk2298;
    uint64_t unk22A0;
    uint64_t unk22A8;
    uint64_t unk22B0;
    uint64_t unk22B8;
    uint64_t unk22C0;
    uint64_t unk22C8;
    uint64_t unk22D0;
    uint64_t unk22D8;
    uint64_t unk22E0;
    uint64_t unk22E8;
    uint64_t unk22F0;
    uint64_t unk22F8;
    uint64_t unk2300;
    uint64_t unk2308;
    uint64_t unk2310;
    uint64_t unk2318;
    uint64_t unk2320;
    uint64_t unk2328;
    uint64_t unk2330;
    uint64_t unk2338;
    uint64_t unk2340;
    uint64_t unk2348;
    Command commandBuffer0;
    Command commandBuffer1;
    Command* currentCommand;
    Command* pendingCommand;
    uint64_t unk23A0;
    uint64_t unk23A8;
    uint8_t red;
    uint8_t green;
    uint8_t blue;
};

Device* getDeviceByHandle(void* owner, uint32_t index);
uint32_t libpadSendOutputReportAsync(uint32_t handle, LocalCommand* command, uint32_t size, void* callback);
void libpadSetLightBar2_helper();

uint32_t libpadSetLightBar2(void* owner, const uint8_t* color)
{
    uint32_t result = 0;
    Device* device = getDeviceByHandle(owner, 0);
    if (!device)
        return 0x8001002D;
    if (device->active) {
        bool isNew;
        LocalCommand* command = device->AcquireCommand(isNew);
        if (!command)
            return 0x80010004;
        if (isNew) {
            memset(command, 0, sizeof(LocalCommand));
            command->type = 5;
            command->flags = 2;
            command->red = color[0];
            command->green = color[1];
            command->blue = color[2];
            result = libpadSendOutputReportAsync(device->handle, command, sizeof(LocalCommand), libpadSetLightBar2_helper);
        } else {
            command->flags |= 2;
            command->type = 5;
            command->red = color[0];
            command->green = color[1];
            command->blue = color[2];
        }
    }
    device->red = color[0];
    device->green = color[1];
    device->blue = color[2];
    return result;
}
}   // namespace ns_libpadSetLightBar2

// @f4 0x141b34490
namespace ns_libpadSetVolumeGain {
extern const uint8_t PadHeadsetVolumeCurve[];
extern const uint8_t PadSpeakerVolumeCurve[];
extern const uint8_t PadMicrophoneVolumeCurve[];

struct PadOutputReport {
    uint8_t data[0x20];
};

struct PadControllerContext {
    uint8_t isConnected;            // 0x0000
    uint8_t pad01[7];               // 0x0001
    uint32_t deviceHandle;          // 0x0008
    uint8_t pad0c[0x2350 - 0x0c];   // 0x000c
    PadOutputReport slot0;          // 0x2350
    PadOutputReport slot1;          // 0x2370
    PadOutputReport* activeReport;  // 0x2390
    PadOutputReport* pendingReport; // 0x2398
};

struct PadLightColorParam {
    uint8_t red;
    uint8_t green;
    uint8_t unused;
    uint8_t blue;
};

PadControllerContext* getDeviceByHandle(int32_t handle, int32_t flags);
int32_t libpadSendOutputReportAsync(uint32_t deviceHandle, PadOutputReport* report, uint32_t length, void (*callback)());
void libpadSetLightBar2_helper();

int32_t libpadSetVolumeGain(int32_t handle, const PadLightColorParam* param) {
    int32_t result = 0;
    PadControllerContext* ctx = getDeviceByHandle(handle, 0);
    if (!ctx) {
        return (int32_t)0x80920007;
    }
    if (ctx->isConnected != 0) {
        PadOutputReport* report = 0;
        bool sendNow = false;
        if (ctx->activeReport == 0) {
            report = &ctx->slot0;
            ctx->activeReport = report;
            memset(report, 0, sizeof(PadOutputReport));
            sendNow = true;
        } else {
            report = ctx->pendingReport;
            if (report == 0) {
                report = (ctx->activeReport == &ctx->slot0) ? &ctx->slot1 : &ctx->slot0;
                ctx->pendingReport = report;
            }
            sendNow = false;
        }

        if (!report) {
            return (int32_t)0x80010004;
        }

        if (sendNow) {
            memset(report, 0, sizeof(PadOutputReport));
            report->data[0] = 5;
            if (param->red != 0xff) {
                report->data[1] |= 0x80;
                report->data[0x16] = PadSpeakerVolumeCurve[param->red];
            }
            if (param->green != 0xff) {
                report->data[1] |= 0x30;
                report->data[0x13] = PadHeadsetVolumeCurve[param->green];
                report->data[0x14] = PadHeadsetVolumeCurve[param->green];
            }
            if (param->blue != 0xff) {
                report->data[1] |= 0x40;
                report->data[0x15] = PadMicrophoneVolumeCurve[param->blue];
            }
            result = libpadSendOutputReportAsync(ctx->deviceHandle, report, sizeof(PadOutputReport), libpadSetLightBar2_helper);
        } else {
            report->data[0] = 5;
            if (param->red != 0xff) {
                report->data[1] |= 0x80;
                report->data[0x16] = PadSpeakerVolumeCurve[param->red];
            }
            if (param->green != 0xff) {
                report->data[1] |= 0x30;
                report->data[0x13] = PadHeadsetVolumeCurve[param->green];
                report->data[0x14] = PadHeadsetVolumeCurve[param->green];
            }
            if (param->blue != 0xff) {
                report->data[1] |= 0x40;
                report->data[0x15] = PadMicrophoneVolumeCurve[param->blue];
            }
        }
    }
    return result;
}
}   // namespace ns_libpadSetVolumeGain

// @f4 0x141b346a0
namespace ns_libpadSetLightBar2_helper {
struct Object {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

struct Context {
    uint64_t unk00;
    uint32_t unk08;
    uint8_t unk0C[0x2384];
    Object* pending;
    Object* nextBuffer;
};

int libpadGiantLock(void* context, void* param, uint32_t index);
Context* getDeviceByDeviceId(uint32_t index);
int libpadGiantUnlock();

typedef int (*Handler)(void*, void*, uint32_t);
void libpadSendOutputReportAsync(uint32_t owner, Object* buffer, uint32_t size, Handler handler);

extern uint8_t libpadSetLightBar2_helper_address;

int libpadSetLightBar2_helper(void* context, void* param, uint32_t index)
{
    int status = libpadGiantLock(context, param, index);
    if (status != 0)
        return status;

    Context* obj = getDeviceByDeviceId(index);
    if (obj != 0)
    {
        Object* buffer = obj->pending;
        if (buffer != 0)
            memset(buffer, 0, sizeof(Object));

        Object* next = obj->nextBuffer;
        if (next != 0)
        {
            obj->pending = next;
            obj->nextBuffer = 0;
        }
        else
        {
            obj->pending = 0;
        }

        Object* remaining = obj->pending;
        if (remaining != 0)
            libpadSendOutputReportAsync(obj->unk08, remaining, 0x20, reinterpret_cast<Handler>(&libpadSetLightBar2_helper_address));
    }

    return libpadGiantUnlock();
}
}   // namespace ns_libpadSetLightBar2_helper

// @f4 0x141b34740
// src: reasoned; reads a little-endian 16-bit value. Name unknown.
unsigned int get2BytesLe(const unsigned char* bytes)
{
    return (bytes[1] << 8) | bytes[0];
}

// @f4 0x141b34750
// src: reasoned; reads a little-endian 32-bit value. Name unknown.
unsigned int get4BytesLe(const unsigned char* bytes)
{
    return (((((bytes[3] << 8) | bytes[2]) << 8) | bytes[1]) << 8) | bytes[0];
}

// @f4 0x141b34770
namespace ns_libpadAppendReceiveData {
struct PadDevice
{
    uint8_t m00;
    uint8_t pad01[7];
    int32_t m08;
    uint8_t pad0c[0x138 - 0xc];
    int32_t m138;
    int32_t m13c;
    int32_t m140;
    uint8_t pad144[4];
    void* m148;
};

extern unsigned char libpadCreateDevice_data[];
extern unsigned char libpadFreeHandle_data[];

int libpadGiantLock(void);
void libpadGiantUnlock(void);
void libpadUpdateMotion(void*, void*, void*);

extern "C" void* memset(void*, int, size_t);

void libpadAppendReceiveData(int a1, uint64_t* a2)
{
    if (libpadGiantLock() != 0)
        return;

    PadDevice* pc4 = (PadDevice*)libpadFreeHandle_data;
    PadDevice* end = (PadDevice*)libpadCreateDevice_data;

    do
    {
        if (pc4->m00 != 0 && pc4->m08 == a1)
        {
            char* _Dst = (char*)pc4 + (int64_t)pc4->m140 * 0x88 + 0x150;
            memset(_Dst, 0, 0x88);

            uint64_t tmp_val = *a2;
            int r9d = 0;
            *(uint64_t*)_Dst = tmp_val;
            *(uint32_t*)(_Dst + 0xc) = *(uint32_t*)((int64_t)a2 + 0xc);
            _Dst[0x10] = *(char*)(a2 + 2);
            _Dst[0x11] = *(char*)((int64_t)a2 + 0x11);
            _Dst[0x12] = *(char*)((int64_t)a2 + 0x12);
            _Dst[0x13] = *(char*)((int64_t)a2 + 0x13);
            _Dst[0x14] = *(char*)((int64_t)a2 + 0x14);
            _Dst[0x15] = *(char*)((int64_t)a2 + 0x15);
            _Dst[0x16] = *(char*)(a2 + 1);
            _Dst[0x80] = *(int8_t*)((int64_t)a2 + 9);
            _Dst[0x17] = *(char*)((int64_t)a2 + 0x26);

            signed char val27 = *(signed char*)((int64_t)a2 + 0x27);
            if (val27 >= 0)
            {
                r9d = 1;
                _Dst[0x1a] = val27 & 0x7f;
                *(uint16_t*)(_Dst + 0x1c) = *(uint16_t*)((int64_t)a2 + 0x2a);
                *(uint16_t*)(_Dst + 0x1e) = *(uint16_t*)((int64_t)a2 + 0x2c);
            }

            unsigned char val5 = *(unsigned char*)(a2 + 5);
            if ((signed char)val5 >= 0)
            {
                int u3 = r9d;
                int64_t l1 = (int64_t)u3 * 6;
                (&_Dst[l1 + 0x1a])[0] = val5 & 0x7f;
                r9d++;
                *(uint16_t*)(_Dst + l1 + 0x1c) = *(uint16_t*)((int64_t)a2 + 0x2e);
                *(uint16_t*)(_Dst + (int64_t)u3 * 6 + 0x1e) = *(uint16_t*)(a2 + 6);
            }

            _Dst[0x18] = 0;
            _Dst[0x19] = (char)r9d;
            libpadUpdateMotion(pc4, _Dst, a2);

            if ((&pc4->m138)[0] < 0x40)
            {
                pc4->m140 = (pc4->m140 + 1) % 0x40;
                (&pc4->m138)[0]++;
            }
            else
            {
                pc4->m140 = (pc4->m140 + 1) % 0x40;
                pc4->m13c = pc4->m140;
            }
            pc4->m148 = _Dst;
            break;
        }
        pc4 = (PadDevice*)((char*)pc4 + 0x23b8);
    } while ((int64_t)pc4 < (int64_t)end);

    libpadGiantUnlock();
}
}   // namespace ns_libpadAppendReceiveData

// @f4 0x141b34910
namespace ns_libpadGetHandle_helper {
// The motion-device table record, as in the submitted sibling 0x141b34b50 (same table, 4 records of 0x23b8 bytes).
struct MotionDeviceInfo {
    unsigned char identification[0x22];
    unsigned short firmware;
    unsigned char capabilities[0x0c];
};
struct Indicator { unsigned char red, green, blue, reserved; };
struct MotionDevice {
    unsigned char active, generation;
    int moveHandle, padHandle, userIndex, version;
    MotionDeviceInfo info;
    int connection, portInfo;
    unsigned char calibration[0x38];
    unsigned char tracker[0x94];
    unsigned char filter[0x10];
    int samples, mode, timing;
    unsigned char inputChannel, outputChannel;
    unsigned char transferState[0x227a];
    Indicator indicator;
    int reserved;
};
extern MotionDevice libpadFreeHandle_data[4];
extern unsigned char libpadCreateDevice_data;   // handle generation counter (the byte after the table)
extern void setSystemColor(MotionDevice*);
extern void libpadCreateDevice_helper(MotionDevice*);

// src: device table, from the submitted sibling 0x141b34b50 (no PDB name)
int libpadGetHandle_helper(int userIndex, int* pHandle)
{
    for (int index = 0; index < 4; ++index) {
        MotionDevice& device = libpadFreeHandle_data[index];
        if (device.padHandle && !device.moveHandle) {
            if (++libpadCreateDevice_data == 0)
                libpadCreateDevice_data = 1;
            device.moveHandle = *pHandle = (libpadCreateDevice_data << 8) + userIndex;
            device.userIndex = userIndex;
            device.portInfo = 9;
            setSystemColor(&device);
            libpadCreateDevice_helper(&device);
            return 0;
        }
    }
    for (int index = 0; index < 4; ++index) {
        MotionDevice& device = libpadFreeHandle_data[index];
        if (!device.moveHandle) {
            if (++libpadCreateDevice_data == 0)
                libpadCreateDevice_data = 1;
            device.moveHandle = *pHandle = (libpadCreateDevice_data << 8) + userIndex;
            device.userIndex = userIndex;
            device.portInfo = 9;
            switch (userIndex) {
            case 0:   // its own exit: the listing tests 0 before the 1..4 chain (an empty case 0 is folded into default)
                libpadCreateDevice_helper(&device);
                return 0;
            case 1:
                device.indicator.red = 0;
                device.indicator.green = 0;
                device.indicator.blue = 0x40;
                break;
            case 2:
                device.indicator.red = 0x40;
                device.indicator.green = 0;
                device.indicator.blue = 0;
                break;
            case 3:
                device.indicator.red = 0;
                device.indicator.green = 0x40;
                device.indicator.blue = 0;
                break;
            case 4:
                device.indicator.red = 0x20;
                device.indicator.green = 0;
                device.indicator.blue = 0x20;
                break;
            }
            libpadCreateDevice_helper(&device);
            return 0;
        }
    }
    return 0x8001002d;
}
}   // namespace ns_libpadGetHandle_helper

// @f4 0x141b34a90
namespace ns_libpadCheckValidHandle {
// src: reasoned; the four 0x23b8-byte controller slots at 0x145b5ce00 (in-use flag, handle, id)
struct ControllerSlot {
    bool used;            // 00
    char pad01[3];
    int handle;           // 04
    int id;               // 08
    char rest[0x23ac];
};

extern ControllerSlot libpadFreeHandle_data[4];

// src: reasoned; 0 when a slot has the handle, else 0x80010002 (not found). Name unknown.
unsigned int libpadCheckValidHandle(int handle)
{
    if (handle > 0) {
        for (int i = 0; i < 4; ++i) {
            if (libpadFreeHandle_data[i].handle == handle) {
                return 0;
            }
        }
    }
    return 0x80010002;
}
}   // namespace ns_libpadCheckValidHandle

// @f4 0x141b34ac0
namespace ns_libpadCheckVibrationTimeOut {
extern "C" __declspec(dllimport) unsigned long __stdcall timeGetTime();

int libpadGiantLock();
int libpadGiantUnlock();
int libpadRumbleStartDualShockEffect2(int handle, int largeMotorSpeed, int smallMotorSpeed);

// src: reasoned from the device lookup and vibration timeout.
struct LibpadDeviceSlot
{
    bool inUse;
    int handle;
    int deviceId;
    std::aligned_storage<0x2394, 4>::type deviceState;
    bool vibrating;
    volatile int64_t vibrationStartTime;  // src: reasoned from the device timestamp read.
    std::aligned_storage<8, 8>::type deviceStateTail;
};

extern LibpadDeviceSlot libpadFreeHandle_data[4];

// src: reasoned from the millisecond clock and microsecond device timer.
struct LibpadClockSample
{
    int64_t microseconds;

    int64_t ElapsedSince(const volatile int64_t& startMicroseconds) const
    {
        return microseconds - startMicroseconds;
    }
};

// src: PDB 1.10.155 (_libpadCheckVibrationTimeOut).
int _libpadCheckVibrationTimeOut(int deviceId)
{
    const int lockResult = libpadGiantLock();
    if (lockResult != 0)
    {
        return lockResult;
    }

    for (int index = 0; index < 4; ++index)
    {
        const LibpadDeviceSlot& device = libpadFreeHandle_data[index];
        if (device.inUse && device.deviceId == deviceId)
        {
            if (device.vibrating)
            {
                const int64_t microsecondsPerMillisecond = 1000;
                const int64_t vibrationTimeoutMicroseconds = 5000000;
                const LibpadClockSample now = {static_cast<int64_t>(timeGetTime()) * microsecondsPerMillisecond};
                if (now.ElapsedSince(device.vibrationStartTime) > vibrationTimeoutMicroseconds)
                {
                    libpadRumbleStartDualShockEffect2(device.handle, 0, 0);
                }
            }
            return libpadGiantUnlock();
        }
    }
    return libpadGiantUnlock();
}
}   // namespace ns_libpadCheckVibrationTimeOut

// @f4 0x141b34db0
namespace ns_libpadDeleteDevice {
struct Slot
{
    bool used;              // 0x00
    char pad01[0x8 - 0x1];
    uint32_t id;            // 0x08
    char pad0C[0x23B8 - 0xC];
};

extern Slot libpadFreeHandle_data[4];

int libpadGiantLock();        // locks the slots (0 on success)
void libpadGiantUnlock();       // unlocks them

// Frees the slot holding the id.
void libpadDeleteDevice(uint32_t id)
{
    if (libpadGiantLock())
        return;
    for (int i = 0; i < 4; ++i)
    {
        Slot& slot = libpadFreeHandle_data[i];
        if (slot.used && slot.id == id)
        {
            slot.id = 0;
            slot.used = false;
            break;
        }
    }
    libpadGiantUnlock();
}
}   // namespace ns_libpadDeleteDevice

// @f4 0x141b34e10
namespace ns_libpadFreeHandle {
struct VoiceSlot {
    uint8_t unk00;
    bool active;
    uint8_t unk02[2];
    uint32_t id;
    uint32_t unk08;
    uint32_t state;
    uint8_t unk10[0x23a8];
};

extern VoiceSlot libpadFreeHandle_data[4];
void libpadFreeHandle_helper(VoiceSlot* slot);

// Stops the voice with the id; 0x8001002d when none has it.
int32_t libpadFreeHandle(uint32_t id) {
    for (int32_t i = 0; i < 4; ++i) {
        VoiceSlot* slot = &libpadFreeHandle_data[i];
        if (slot->id == id) {
            libpadFreeHandle_helper(slot);
            slot->active = false;
            slot->id = 0;
            slot->state = 0;
            return 0;
        }
    }
    return static_cast<int32_t>(0x8001002d);
}
}   // namespace ns_libpadFreeHandle

// @f4 0x141b34e60
// Converts a four-digit binary-coded decimal value to an integer; a nibble above 9 counts as 9.  src: reasoned name
unsigned int BcdToDecimal(unsigned short bcd)
{
    unsigned int ones = (bcd & 0xF) > 9 ? 9 : bcd & 0xF;
    unsigned int tens = (bcd & 0xF0) > 0x90 ? 9 : (bcd >> 4) & 0xF;
    unsigned int hundreds = (bcd & 0xF00) > 0x900 ? 9 : (bcd >> 8) & 0xF;
    unsigned int thousands = (bcd & 0xF000) > 0x9000 ? 9 : bcd >> 12;
    return ((thousands * 10 + hundreds) * 10 + tens) * 10 + ones;
}

// @f4 0x141b34f10
// Packs 1 to 9999 as four binary-coded decimal digits.
uint16_t libpadGetDcb(int aiValue)
{
    if (aiValue <= 0 || aiValue >= 10000) {
        return 0;
    }
    uint16_t result = (uint16_t)(aiValue / 1000) * 0x1000;
    aiValue %= 1000;
    result += (uint16_t)(aiValue / 100) * 0x100;
    aiValue %= 100;
    result += (uint16_t)(aiValue / 10) * 0x10;
    aiValue %= 10;
    return result + aiValue;
}

// @f4 0x141b34fa0
namespace ns_libpadGetHandle {
// Slot record of a fixed-size table; only the leading key is read here.
struct SlotRecord {
    int key;
    unsigned char reserved[0x23b4];
};

extern SlotRecord libpadGetHandle_data[4];

int libpadGetHandle_helper(int index, void* context);

// Looks up the requested slot key (clamped to 4). A registered key reports
// a fixed status code; otherwise the call is forwarded and its result is
// reduced to a non-positive value.
int libpadGetHandle(int index, void* context)
{
    if (index > 4) {
        index = 4;
    }
    for (int i = 0; i < 4; ++i) {
        if (libpadGetHandle_data[i].key == index) {
            return static_cast<int>(0x80010001);
        }
    }
    int result = libpadGetHandle_helper(index, context);
    return result < 0 ? result : 0;
}
}   // namespace ns_libpadGetHandle

// @f4 0x141b34ff0
namespace ns_libpadGetReport {
struct Entry
{
    uint8_t active;
    uint8_t unk01;
    uint8_t unk02;
    uint8_t unk03;
    uint32_t id;
    uint8_t pad08[0x23b8 - 8];
};

extern Entry libpadFreeHandle_data[];
extern Entry libpadCreateDevice_data;

int libpadGetReport(uint32_t id, Entry** out, uint8_t requireActive)
{
    Entry* entry = libpadFreeHandle_data;

    while (true)
    {
        if (!(requireActive && entry->active == NVAPI_INACTIVE))
        {
            if (entry->id == id)
                break;
        }
        entry += 1;
        if ((intptr_t)entry >= (intptr_t)&libpadCreateDevice_data)
        {
            entry = 0;
            break;
        }
    }

    *out = entry;
    return entry != 0 ? 0 : 0x8001002d;
}
}   // namespace ns_libpadGetReport

// @f4 0x141b35040
namespace ns_libpadGetSystemTime {
extern "C" __declspec(dllimport) unsigned long __stdcall timeGetTime();

// src: Windows import (timeGetTime); the time in milliseconds times 1000 (microseconds). Name unknown.
unsigned long long libpadGetSystemTime()
{
    return (unsigned long long)timeGetTime() * 1000;
}
}   // namespace ns_libpadGetSystemTime

// @f4 0x141b35060
unsigned int libpadGetbitLe(const unsigned char* buf, int pos, int count, bool signExtend) {
    unsigned int result = 0;
    unsigned int bit = 0;
    int i = 0;
    for (; i < count; ++i) {
        bit = (buf[pos / 8] >> (pos % 8)) & 1;
        ++pos;
        result |= bit << i;
    }
    if (signExtend && bit) {
        for (; i < 32; ++i) result |= 1 << i;
    }
    return result;
}

// @f4 0x141b35120
namespace ns_libpadInitializeAllDevice {
// src: reasoned (layout from the disassembly; libpad device state)
struct PadState {
    unsigned char pad00[0xC];
    unsigned int mode;        // +0x0C
    unsigned char pad10[0x38];
    unsigned int field48;     // +0x48
    unsigned char pad4C[0x2364];
};

struct PadSlot {
    PadState state;           // +0x0000
    unsigned char report[8];  // +0x23B0
};

extern unsigned char libpadInitializeAllDevice_data[];
extern unsigned char instance_pBuckets_354[];

extern "C" void libpadCreateDevice_helper(PadState* state);

// src: PDB 1.10.155 (_libpadInitializeAllDevice)
extern "C" void _libpadInitializeAllDevice()
{
    unsigned char* p = libpadInitializeAllDevice_data;
    do
    {
        PadSlot* slot = (PadSlot*)(p - offsetof(PadSlot, report));
        if (slot != 0)
        {
            int mode = slot->state.mode;
            slot->state.field48 = 9;
            if (mode != 0)
            switch (mode)
            {
            case 1:
                slot->report[0] = 0;
                slot->report[1] = 0;
                slot->report[2] = 0x40;
                break;
            case 2:
                slot->report[0] = 0x40;
                slot->report[1] = 0;
                slot->report[2] = 0;
                break;
            case 3:
                slot->report[0] = 0;
                slot->report[1] = 0x40;
                slot->report[2] = 0;
                break;
            case 4:
                slot->report[0] = 0x20;
                slot->report[1] = 0;
                slot->report[2] = 0x20;
                break;
            }
            libpadCreateDevice_helper(&slot->state);
        }
        p += 0x23B8;
    } while ((intptr_t)p < (intptr_t)instance_pBuckets_354);
}
}   // namespace ns_libpadInitializeAllDevice

// @f4 0x141b35280
namespace ns_setSystemColor_caller {
extern "C" void setSystemColor(void* self);
extern "C" void libpadCreateDevice_helper(void* self);

struct Obj {
    uint8_t unk00[0x48];
    uint32_t type;
};

extern "C" void setSystemColor_caller(Obj* self)
{
    if (self == nullptr) {
        return;
    }
    self->type = 9;
    setSystemColor(self);
    libpadCreateDevice_helper(self);
}
}   // namespace ns_setSystemColor_caller

// @f4 0x141b35480
namespace ns_getDeviceByDeviceId {
struct Entry
{
    uint8_t unknown000;
    uint8_t unknown001[0x7];
    uint32_t unknown008;
    uint8_t unknown00c[0x23ac];
};

extern unsigned char libpadFreeHandle_data[];
extern unsigned char libpadCreateDevice_data[];

void* getDeviceByDeviceId(uint32_t value)
{
    Entry* current = (Entry*)libpadFreeHandle_data;
    Entry* end = (Entry*)libpadCreateDevice_data;
    do
    {
        if (current->unknown000 != 0 && current->unknown008 == value)
            return current;
        ++current;
    } while ((intptr_t)current < (intptr_t)end);
    return NULL;
}
}   // namespace ns_getDeviceByDeviceId

// @f4 0x141b354b0
namespace ns_getDeviceByHandle {
// One record of the static table; the entries are 0x23B8 bytes apart.
// src: reasoned name
struct TableEntry
{
    unsigned char m_bEnabled;  // +0x0000
    char pad01[3];             // +0x0001
    int m_iId;                 // +0x0004
};

// The table's first and one-past-last entries.  src: reasoned name
extern "C" char libpadFreeHandle_data[];
extern "C" char libpadCreateDevice_data[];

// Finds the entry with the id, optionally only among the enabled ones.
// src: reasoned name
TableEntry* getDeviceByHandle(int aId, bool aOnlyEnabled)
{
    TableEntry* entry = (TableEntry*)libpadFreeHandle_data;
    TableEntry* stop = (TableEntry*)libpadCreateDevice_data;
    do
    {
        if (!(aOnlyEnabled && entry->m_bEnabled == 0) && entry->m_iId == aId)
            return entry;
    } while ((long long)(entry = (TableEntry*)((char*)entry + 0x23B8)) < (long long)stop);
    return NULL;
}
}   // namespace ns_getDeviceByHandle

// @f4 0x141b354e0
// src: reasoned color lookup
extern const unsigned char PlayerLightBarColors[][3];
int GetPlayerLightBarColor(int kind, unsigned char* r, unsigned char* g, unsigned char* b)
{
  int i;
  switch (kind) {
  case 1: i = 0; break;
  case 2: i = 1; break;
  case 3: i = 2; break;
  case 4: i = 3; break;
  case 5: i = 4; break;
  default: return -1;
  }
  *r = PlayerLightBarColors[i][0];
  *g = PlayerLightBarColors[i][1];
  *b = PlayerLightBarColors[i][2];
  return 0;
}

// @f4 0x141b35540
namespace ns_isClone {
extern "C" uint8_t isClone(uint16_t a, uint16_t b)
{
    uint16_t v = 0x54c;
    uint8_t result = 0;
    if (v == a) {
        uint16_t w = 0xba0;
        uint8_t flag = 1;
        if (w == b) {
            result = flag;
        }
    }
    return result;
}
}   // namespace ns_isClone

// @f4 0x141b35570
namespace ns_libpadIsDeviceIdOpen {
struct libpadIsDeviceIdOpen_Slot
{
    int32_t id;
    uint8_t unk04[0x23b4];
};

extern libpadIsDeviceIdOpen_Slot libpadGetHandle_data[4];

// Reasoned: whether any of the four slots has the id.
bool libpadIsDeviceIdOpen(int32_t id)
{
    for (int32_t i = 0; i < 4; ++i)
    {
        if (libpadGetHandle_data[i].id == id)
            return true;
    }
    return false;
}
}   // namespace ns_libpadIsDeviceIdOpen

// @f4 0x141b355a0
namespace ns_isJedi {
bool isJedi(uint16_t a, uint16_t b, int32_t c)
{
    bool result = false;
    if (0x54c == a)
    {
        if (0x5c4 == b || 0x9cc == b)
        {
            if (c >= 0x17)
                result = true;
        }
    }
    return result;
}
}   // namespace ns_isJedi

// @f4 0x141b355e0
// Validates an id triple: the two leading words must equal fixed markers, the third must be
// at least 0x3000 and its high nibble must not be one of the reserved type codes.
bool isJediPlus(unsigned short marker1, unsigned short marker2, unsigned short type)
{
    bool result = false;
    if (0x54C == marker1 && 0x9CC == marker2)
    {
        if (type < 0x3000)
            return false;
        switch (type & 0xF000)
        {
        case 0x3000:
        case 0x4000:
        case 0x5000:
        case 0x8000:
        case 0x9000:
            return false;
        }
        result = true;
    }
    return result;
}

// @f4 0x141b35640
int32_t scale_int(int32_t value, int32_t lowerBound, int32_t upperBound, int32_t startValue, int32_t endValue)
{
    int32_t span = upperBound;
    int32_t one = 1;
    if (value < lowerBound)
        value = lowerBound;
    if (value > upperBound)
        value = upperBound;
    value -= lowerBound;
    int32_t delta = endValue - startValue;
    span -= lowerBound;
    if (span == 0)
        span = one;
    int32_t numerator = span / 2 + value * delta;
    return numerator / span + startValue;
}

// @f4 0x141b35680
namespace ns_setSystemColor {
// setSystemColor (116 bytes): sets a pair of adjacent fields on an object
// according to a small kind selector. No shared type in include/, so the
// layout is reconstructed locally (Q9 placeholder name, Q4 offsets).
typedef struct {
    unsigned char pad0[0xc];
    int  kind;
    unsigned char pad1[0x23a0];
} Obj;

unsigned int setSystemColor(Obj* obj)
{
    unsigned char* base = (unsigned char*)obj + 0x23b0;
    if (!obj || !obj->kind)
        return 0x8001002du;
    switch (obj->kind) {
        case 4:
            base[0] = 0x20; base[1] = 0;    base[2] = 0x20;
            break;
        case 3:
            base[0] = 0;    base[1] = 0x40; base[2] = 0;
            break;
        case 2:
            base[0] = 0x40; base[1] = 0;    base[2] = 0;
            break;
        case 1:
            base[0] = 0;    base[1] = 0;    base[2] = 0x40;
            break;
        default:
            return 0x80010002u;
    }
    return 0;
}
}   // namespace ns_setSystemColor

// @f4 0x141b35700
namespace ns_hidBtCrc32 {
extern uint32_t myCrc32_data[256];

uint32_t hidBtCrc32(uint32_t crc, const uint8_t* data, int length)
{
    int remaining = length;
    const uint8_t* current = data;
    uint32_t result = crc;
    if (length > 0) {
        uint32_t* table = myCrc32_data;
        do {
            uint64_t mixed = *current;
            uint32_t shifted = result;
            --remaining;
            mixed ^= shifted;
            shifted >>= 8;
            ++current;
            result = table[static_cast<uint8_t>(mixed)] ^ shifted;
        } while (remaining > 0);
    }
    return result;
}
}   // namespace ns_hidBtCrc32

// @f4 0x141b35750
namespace ns_myCrc32 {
// The 256-entry CRC table.  src: reasoned name
extern "C" uint32_t myCrc32_data[256];

// Updates the CRC over the byte range.  src: reasoned name
uint32_t myCrc32(uint32_t crc, const uint8_t* data, int32_t count)
{
    while (count-- > 0)
    {
        crc = myCrc32_data[(crc ^ *data++) & 0xff] ^ (crc >> 8);
    }
    return crc;
}
}   // namespace ns_myCrc32

// @f4 0x141b35790
namespace ns_libpadDeviceLock {
extern uint8_t libpadGiantLock_data;
extern unsigned char CriticalSection_2[];

extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void*);

int libpadDeviceLock()
{
    if (libpadGiantLock_data != 0) {
        EnterCriticalSection(CriticalSection_2);
        return 0;
    }
    return -0x7ffefffe;
}
}   // namespace ns_libpadDeviceLock

// @f4 0x141b357c0
namespace ns_libpadDeviceUnlock {
extern uint8_t libpadGiantLock_data;
extern unsigned char CriticalSection_2[];

extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void*);

void libpadDeviceUnlock()
{
    if (libpadGiantLock_data != 0) {
        LeaveCriticalSection(CriticalSection_2);
    }
}
}   // namespace ns_libpadDeviceUnlock

// @f4 0x141b357e0
namespace ns_libpadGiantLock {
extern uint8_t libpadGiantLock_data;
extern unsigned char libpadGiantLock_data_2[];

extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void*);

int libpadGiantLock()
{
    if (libpadGiantLock_data != 0) {
        EnterCriticalSection(libpadGiantLock_data_2);
        return 0;
    }
    return -0x7ffefffe;
}
}   // namespace ns_libpadGiantLock

// @f4 0x141b35810
namespace ns_libpadGiantUnlock {
extern uint8_t libpadGiantLock_data;
extern unsigned char libpadGiantLock_data_2[];

extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void*);

void libpadGiantUnlock()
{
    if (libpadGiantLock_data != 0) {
        LeaveCriticalSection(libpadGiantLock_data_2);
    }
}
}   // namespace ns_libpadGiantUnlock

// @f4 0x141b35830
namespace ns_libpadInitializeUtility {
extern bool libpadGiantLock_data;
extern unsigned char libpadGiantLock_data_2[];
extern unsigned char CriticalSection_2[];

extern "C" __declspec(dllimport) void __stdcall InitializeCriticalSection(void*);

void libpadInitializeUtility()
{
    if (!libpadGiantLock_data) {
        InitializeCriticalSection(libpadGiantLock_data_2);
        InitializeCriticalSection(CriticalSection_2);
    }
    libpadGiantLock_data = true;
}
}   // namespace ns_libpadInitializeUtility

// @f4 0x141b35870
namespace ns_libpadTerminateUtility {
extern uint8_t libpadGiantLock_data;
extern unsigned char libpadGiantLock_data_2[];
extern unsigned char CriticalSection_2[];

extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(void*);

void libpadTerminateUtility()
{
    libpadGiantLock_data = 0;
    DeleteCriticalSection(libpadGiantLock_data_2);
    DeleteCriticalSection(CriticalSection_2);
}
}   // namespace ns_libpadTerminateUtility

// @f4 0x141b358a0
namespace ns_getCrc32OnBtHid {
extern const unsigned int myCrc32_data[256];

// src: reasoned (byte-wise CRC with inverted initial/final value)
unsigned int getCrc32OnBtHid(uint8_t seed, const uint8_t* data, int size)
{
    unsigned int crc = myCrc32_data[~(uint64_t)seed & 0xff] ^ 0xffffff;
    for (int count = size - 4; count > 0; count--)
    {
        unsigned int value = *data++;
        crc = myCrc32_data[(value ^ crc) & 0xff] ^ (crc >> 8);
    }
    return ~crc;
}
}   // namespace ns_getCrc32OnBtHid

// @f4 0x141b35900
namespace ns_hasCrcErrorOnBtHid {
extern uint32_t myCrc32_data[256];

bool hasCrcErrorOnBtHid(uint8_t seed, const uint8_t* data, int size)
{
    const uint32_t* table = myCrc32_data;
    uint32_t expected = *(const uint32_t*)(data + size - 4);
    int remaining = size - 4;
    const uint8_t* current = data;
    bool valid = true;

    uint32_t crc = table[(~(uint64_t)seed) & 0xFF] ^ 0x00FFFFFF;
    while (remaining > 0)
    {
        uint64_t byte = *current;
        --remaining;
        crc = table[(crc ^ byte) & 0xFF] ^ (crc >> 8);
        ++current;
    }

    if (expected == ~crc)
        valid = false;

    return valid;
}
}   // namespace ns_hasCrcErrorOnBtHid

// @f4 0x141b359d0
namespace ns_libpadGetMotionFilter {
uint64_t getDeviceByHandle(uint64_t, uint32_t);

uint32_t libpadGetMotionFilter(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult1 = getDeviceByHandle(arg1, 0);
    if (!(callResult1 == 0)) {
        const uint32_t value2 = *reinterpret_cast<const uint32_t*>(callResult1 + 0x48);
        *reinterpret_cast<uint32_t*>(arg2) = value2;
        return 0;
    }
    return 0x8001002du;
}
}   // namespace ns_libpadGetMotionFilter

// @f4 0x141b35a00
namespace ns_libpadResetAccl {
// Reasoned: resets an id, a scale of 1.0 and a count.
struct libpadResetAccl_Object
{
    void libpadResetAccl();

    uint32_t id;    // 0x00
    float    scale; // 0x04
    uint32_t count; // 0x08
};

void libpadResetAccl_Object::libpadResetAccl()
{
    scale = 1.0f;
    count = 0;
    id = 0;
}
}   // namespace ns_libpadResetAccl

// @f4 0x141b35a10
// src: REASONED initializes the selected object fields to their observed default values.
void InitializeFields0And8(uint8_t* fields) {
    *reinterpret_cast<uint64_t*>(fields + 0) = 0;
    *reinterpret_cast<uint32_t*>(fields + 8) = 0;
}

// @f4 0x141b35a20
// src: REASONED initializes the selected object fields to their observed default values.
void InitializeFieldsCAnd0And8(uint8_t* fields) {
    *reinterpret_cast<uint32_t*>(fields + 12) = 0x3f800000;
    *reinterpret_cast<uint64_t*>(fields + 0) = 0;
    *reinterpret_cast<uint32_t*>(fields + 8) = 0;
}

// @f4 0x141b35a30
namespace ns_libpadSetMotionFilter {
// One record of the engine's fixed-size record table.  src: reasoned name
struct Record {
    uint8_t pad00[0x48];
    int32_t field48; // +0x48
};

// Finds the record with the requested id.  src: reasoned name
extern "C" Record* getDeviceByHandle(uint32_t id, uint8_t onlyUsed);

// Stores a value in the record with the given id and reports whether the
// record exists.  src: reasoned name
int32_t SetRecordValue(uint32_t id, int32_t value)
{
    Record* record = getDeviceByHandle(id, 0);
    if (record != NULL) {
        record->field48 = value;
        return 0;
    }

    return (int32_t)0x8001002d;
}
}   // namespace ns_libpadSetMotionFilter

// @f4 0x141b35a60
namespace ns_libpadSetUpdateCounter {
struct Result0;

struct Result0
{
	char pad00[0x128];
	unsigned int u128;
};

Result0* getDeviceByHandle(unsigned __int64, unsigned int);

unsigned int libpadSetUpdateCounter(unsigned __int64 auiArg0, unsigned int auiArg1)
{
	Result0* r0 = getDeviceByHandle(auiArg0, 0);
	Result0* v0 = r0;
	if (v0)
	{
	v0->u128 = (unsigned int)auiArg1;
	return 0;
	}
	return 0x8001002d;
}
}   // namespace ns_libpadSetUpdateCounter

// @f4 0x141b35c30
namespace ns_libpadUpdateMotionCalibData {
struct MotionCalibrationReport {
    short gyroBias[3];
    short gyroLimits[3][2];
    short referenceSpeed[2];
    short accelLimits[3][2];
};
struct MotionDevice {
    unsigned char deviceHeader[16];
    int version;
    unsigned char deviceInfo[0x38];
    bool calibrated;
    float gyroBias[3], gyroScale[3], accelBias[3], accelScale[3];
    float motionParameter;
};

// src: reasoned from the gyro and accelerometer calibration ranges
int ApplyMotionCalibration(MotionDevice &device, MotionCalibrationReport &report) {
    const int version = device.version;
    float biasX = report.gyroBias[0];
    float biasY = report.gyroBias[1];
    float biasZ = report.gyroBias[2];
    float gyroPlusX = report.gyroLimits[0][0];
    float gyroMinusX = report.gyroLimits[0][1];
    float gyroPlusY = report.gyroLimits[1][0];
    float gyroMinusY = report.gyroLimits[1][1];
    float gyroPlusZ = report.gyroLimits[2][0];
    float gyroMinusZ = report.gyroLimits[2][1];

    float positiveSpeed, negativeSpeed;
    if (version == 17) {
        report.referenceSpeed[0] = 540;
        report.referenceSpeed[1] = 540;
        positiveSpeed = 540.0f;
        negativeSpeed = 540.0f;
    } else {
        positiveSpeed = report.referenceSpeed[0];
        negativeSpeed = report.referenceSpeed[1];
    }

    float accelPlusX = report.accelLimits[0][0];
    float accelMinusX = report.accelLimits[0][1];
    float accelPlusY = report.accelLimits[1][0];
    float accelMinusY = report.accelLimits[1][1];
    float accelPlusZ = report.accelLimits[2][0];
    float accelMinusZ = report.accelLimits[2][1];

    float gyroRangeX = fabsf(gyroPlusX - biasX) + fabsf(gyroMinusX - biasX);
    float gyroRangeY = fabsf(gyroPlusY - biasY) + fabsf(gyroMinusY - biasY);
    float gyroRangeZ = fabsf(gyroPlusZ - biasZ) + fabsf(gyroMinusZ - biasZ);
    if (0.0f == gyroRangeX || 0.0f == gyroRangeY || 0.0f == gyroRangeZ)
        return static_cast<int>(0x80010002u);

    const float radiansPerDegree = 0.01745329252f;
    float speed = (positiveSpeed + negativeSpeed) * 0.5f * radiansPerDegree;
    device.gyroBias[0] = biasX;
    device.gyroBias[1] = biasY;
    device.gyroBias[2] = biasZ;
    device.gyroScale[0] = speed / (gyroRangeX * 0.5f);
    device.gyroScale[1] = speed / (gyroRangeY * 0.5f);
    device.gyroScale[2] = speed / (gyroRangeZ * 0.5f);

    float accelRangeX = fabsf(accelPlusX) + fabsf(accelMinusX);
    device.accelBias[0] = accelPlusX - accelRangeX * 0.5f;
    float accelRangeY = fabsf(accelPlusY) + fabsf(accelMinusY);
    device.accelBias[1] = accelPlusY - accelRangeY * 0.5f;
    float accelRangeZ = fabsf(accelPlusZ) + fabsf(accelMinusZ);
    device.accelBias[2] = accelPlusZ - accelRangeZ * 0.5f;
    device.accelScale[0] = 2.0f / accelRangeX;
    device.accelScale[1] = 2.0f / accelRangeY;
    device.accelScale[2] = 2.0f / accelRangeZ;
    if (version > 18)
        device.motionParameter = 5.33f;
    else
        device.motionParameter = 7.1f;
    device.calibrated = true;
    return 0;
}
}   // namespace ns_libpadUpdateMotionCalibData

// @f4 0x141b35ff0
namespace ns_std_operator_wchar_t_std_char_traits_wchar_t_myallocator_wchar_t {
struct Value;
int std_basic_string_compare(const Value*, const Value*);
bool std_operator_wchar_t_std_char_traits_wchar_t_myallocator_wchar_t(const Value* left, const Value* right)
{
    return std_basic_string_compare(left, right) < 0;
}
}   // namespace ns_std_operator_wchar_t_std_char_traits_wchar_t_myallocator_wchar_t

// @f4 0x141b36080
namespace ns_std_Tree_Buynode_if_nil_wchar_t {
// Nothing in the executable names this function, the helper it reaches, or the values that pass through
// them, so all three keep the placeholder names built from their addresses.  The helper is declared and not
// defined: this file is the routine that calls it, not the routine that does the work.
//
// Only the size of this type is evidenced.  It arrives in one register and leaves in the same kind of
// register, untouched, which is what makes it eight bytes; what those eight bytes hold is not visible here,
// and the code that runs after this one is no help either, since the helper only keeps the value and hands
// it on again.
struct Reference
{
    void *value;
};

void std_Tree_buy_Buynode_wchar_t(void *subject, Reference reference);

// Hands one reference to the helper and keeps nothing for itself: whatever the helper produces is not looked
// at on the way out, so there is no answer to give and the call is the whole of the work.
//
// Three things come in and two go on.  The first goes to the helper exactly as it arrived; the third goes
// to it in the next slot along, which is the only thing this function does to any of them.  The second is
// not used here at all - nothing in the function reads it, so nothing here says what it is - and the pair
// that continues is the pair the helper wants, so no argument is invented to make the call look tidier.
//
// Passing the reference on as the small structure it is, rather than as a number of the same width, is what
// makes this an ordinary call with a frame of its own: the value stays in its register either way, but a
// structure handed over by value is why the call is a call rather than a jump into the helper.
void std_Tree_Buynode_if_nil_wchar_t(void *subject, void *unused, Reference reference)
{
    std_Tree_buy_Buynode_wchar_t(subject, reference);
}
}   // namespace ns_std_Tree_Buynode_if_nil_wchar_t

// @f4 0x141b360d0
namespace ns_std_Alloc_destroy_Fn_myallocator {
extern "C" void* std_Alloc_destroy_Fn_data;
extern "C" void* imp_free;

struct String {
    union {
        char inlineBuf[16];
        char* heapPtr;
    };
    uint64_t length;
    uint64_t capacity;
};

extern "C" void std_Alloc_destroy_Fn_myallocator(String* self, void* unused, String* r8)
{
    uint64_t* obj = reinterpret_cast<uint64_t*>(r8);
    if (obj[3] >= 8) {
        void* ptr = reinterpret_cast<void*>(obj[0]);
        void (*dealloc)(void*) = reinterpret_cast<void (*)(void*)>(std_Alloc_destroy_Fn_data);
        if (dealloc != nullptr) {
            dealloc(ptr);
        } else {
            reinterpret_cast<void (*)(void*)>(imp_free)(ptr);
        }
    }
    obj[3] = 7;
    obj[2] = 0;
    *reinterpret_cast<uint16_t*>(obj) = 0;
}
}   // namespace ns_std_Alloc_destroy_Fn_myallocator

// @f4 0x141b36110
namespace ns_std_Alloc_construct_Fn_myallocator {
struct WStr;
void std_basic_string_Assign_rv(WStr* self, const WStr* src);
struct WStr
{
    unsigned short buf[8];
    unsigned long long uiSize;
    unsigned long long uiRes;
    WStr(const WStr& r)
    {
        uiRes = 7;
        uiSize = 0;
        buf[0] = 0;
        std_basic_string_Assign_rv(this, &r);
    }
};
void std_Alloc_construct_Fn_myallocator(void* unused0, void* unused1, WStr* pDest, const WStr* pSrc)
{
    new (pDest) WStr(*pSrc);
}
}   // namespace ns_std_Alloc_construct_Fn_myallocator

// @f4 0x141b36180
namespace ns_std_Tree_Insert_at_wchar_t {
// src: FNV red-black insertion reference. FO4 node flags18/19, 64-byte node maximum, external allocation and one-pointer iterator recovered from target.
struct Value{void* field0;void* field8;void* field10;void* field18;};struct Node{Node* left;Node* parent;Node* right;unsigned char color,isnil;unsigned short field1a;unsigned field1c;Value value;};struct TreeIterator{Node* node;TreeIterator(Node* n,const void*):node(n){}TreeIterator(const TreeIterator& other):node(other.node){}};
struct Tree{Node* head;size_t count;size_t max_size()const{return (size_t)-1/sizeof(Node);}Node*& _Root(){return head->parent;}Node*& _Lmost(){return head->left;}Node*& _Rmost(){return head->right;}static Node*& _Left(Node* n){return n->left;}static Node*& _Right(Node* n){return n->right;}static Node*& _Parent(Node* n){return n->parent;}static unsigned char& _Color(Node* n){return n->color;}Node* std_Tree_buy_Buynode_wchar_t(const Value&);
void RotateLeft(Node* n){Node* p=n->right;n->right=p->left;if(!p->left->isnil)p->left->parent=n;p->parent=n->parent;if(n==head->parent)head->parent=p;else if(n==n->parent->left)n->parent->left=p;else n->parent->right=p;p->left=n;n->parent=p;}
void RotateRight(Node* n){Node* p=n->left;n->left=p->right;if(!p->right->isnil)p->right->parent=n;p->parent=n->parent;if(n==head->parent)head->parent=p;else if(n==n->parent->right)n->parent->right=p;else n->parent->left=p;p->right=n;n->parent=p;}
TreeIterator std_Tree_Insert_at_Tset_traits(bool,Node*,const Value&);};
TreeIterator Tree::std_Tree_Insert_at_Tset_traits(bool addLeft, Node* parent, const Value& value)
{
    if (max_size() - 1 <= count)
        std::_Xlength_error("map/set<T> too long");
    Node* added = std_Tree_buy_Buynode_wchar_t(value);
    ++count;added->parent=parent;
    if (parent == head)
    {
        _Root() = added;
        _Lmost() = added;
        _Rmost() = added;
    }
    else if (addLeft)
    {
        _Left(parent) = added;
        if (parent == _Lmost())
            _Lmost() = added;
    }
    else
    {
        _Right(parent) = added;
        if (parent == _Rmost())
            _Rmost() = added;
    }
    for (Node* node = added; _Color(_Parent(node)) == 0;)
    {
        if (_Parent(node) == _Left(_Parent(_Parent(node))))
        {
            parent = _Right(_Parent(_Parent(node)));
            if (_Color(parent) == 0)
            {
                _Color(_Parent(node)) = 1;
                _Color(parent) = 1;
                _Color(_Parent(_Parent(node))) = 0;
                node = _Parent(_Parent(node));
            }
            else
            {
                if (node == _Right(_Parent(node)))
                {
                    node = _Parent(node);
                    RotateLeft(node);
                }
                _Color(_Parent(node)) = 1;
                _Color(_Parent(_Parent(node))) = 0;
                RotateRight(_Parent(_Parent(node)));
            }
        }
        else
        {
            parent = _Left(_Parent(_Parent(node)));
            if (_Color(parent) == 0)
            {
                _Color(_Parent(node)) = 1;
                _Color(parent) = 1;
                _Color(_Parent(_Parent(node))) = 0;
                node = _Parent(_Parent(node));
            }
            else
            {
                if (node == _Left(_Parent(node)))
                {
                    node = _Parent(node);
                    RotateRight(node);
                }
                _Color(_Parent(node)) = 1;
                _Color(_Parent(_Parent(node))) = 0;
                RotateLeft(_Parent(_Parent(node)));
            }
        }
    }
    _Color(_Root()) = 1;
    return TreeIterator(added, this);
}
}   // namespace ns_std_Tree_Insert_at_wchar_t

// @f4 0x141b36450
namespace ns_std_Tree_Insert_nohint_wchar_t {
// src: the shared symbol map (std::basic_string<wchar_t, std::char_traits<wchar_t>, myallocator<wchar_t> >)
template <class T>
class myallocator : public std::allocator<T>
{
public:
    template <class U>
    struct rebind
    {
        typedef myallocator<U> other;
    };

    myallocator() {}
    myallocator(const myallocator&) {}
    template <class U>
    myallocator(const myallocator<U>&) {}
};

typedef std::basic_string<wchar_t, std::char_traits<wchar_t>, myallocator<wchar_t> > MyWString;

// src: the shared symbol map (std::_Tree_buy<WString, std::allocator<WString> >)
struct WString : public MyWString
{
};

// A set of wide strings laid out as the standard library's red-black tree: a head node (left = leftmost,
// parent = root, right = rightmost; isnil set) and the element count.
// src: PC_PDB_2019 0x141b36450 (std::_Tree<std::_Tset_traits<WString, std::less<WString>, std::allocator<WString>, 0> >)
class WStringSet
{
public:
    struct Node
    {
        Node* pLeft;      // 0x00
        Node* pParent;    // 0x08
        Node* pRight;     // 0x10
        char cColor;      // 0x18
        char cIsNil;      // 0x19
        WString kValue;   // 0x20
    };

    // Marks an insert that has no prepared node (the value is copied into a new one).
    struct NoNode
    {
    };

    class iterator
    {
    public:
        iterator(Node* apNode) : pNode(apNode) {}

        bool operator==(const iterator& arRhs) const { return pNode == arRhs.pNode; }

        iterator& operator--()
        {
            if (pNode->cIsNil)
                pNode = pNode->pRight;
            else if (!pNode->pLeft->cIsNil)
            {
                Node* pMax = pNode->pLeft;
                while (!pMax->pRight->cIsNil)
                    pMax = pMax->pRight;
                pNode = pMax;
            }
            else
            {
                Node* pParent;
                while (!(pParent = pNode->pParent)->cIsNil && pNode == pParent->pLeft)
                    pNode = pParent;
                if (!pNode->cIsNil)
                    pNode = pParent;
            }
            return *this;
        }

        Node* pNode;
    };

    typedef std::pair<iterator, bool> InsertResult;

    iterator begin() const { return iterator(pHead->pLeft); }

    InsertResult InsertNoHint(bool abLeftish, const WString& arValue, NoNode aNewNode);

    // Links a new node holding the value next to the found place.
    iterator std_Tree_Insert_at_Tset_traits(bool abAddLeft, Node* apWhere, const WString& arValue, NoNode aNewNode);

    Node* pHead;          // 0x00
    std::size_t uiSize;   // 0x08
};

// Inserts a name unless the set already holds it (std::set<WString>::insert without a hint).
WStringSet::InsertResult WStringSet::InsertNoHint(bool abLeftish, const WString& arValue, NoNode aNewNode)
{
    try
    {
        std::less<WString> kLess;
        Node* pTry = pHead->pParent;
        Node* pWhere = pHead;
        bool bAddLeft = true;

        // Walk down to the leaf the value belongs under (leftish: before equal elements).
        while (!pTry->cIsNil)
        {
            pWhere = pTry;
            if (abLeftish)
                bAddLeft = !kLess(pTry->kValue, arValue);
            else
                bAddLeft = kLess(arValue, pTry->kValue);
            pTry = bAddLeft ? pTry->pLeft : pTry->pRight;
        }

        // A duplicate would sit just before the place found: check against the previous element.
        iterator kWhere(pWhere);
        if (bAddLeft)
        {
            if (kWhere == begin())
                return InsertResult(std_Tree_Insert_at_Tset_traits(true, pWhere, arValue, aNewNode), true);
            --kWhere;
        }

        if (kLess(kWhere.pNode->kValue, arValue))
            return InsertResult(std_Tree_Insert_at_Tset_traits(bAddLeft, pWhere, arValue, aNewNode), true);
        return InsertResult(kWhere, false);
    }
    catch (...)
    {
        // A prepared node would be freed here; without one there is nothing to undo.
        throw;
    }
}
}   // namespace ns_std_Tree_Insert_nohint_wchar_t

// @f4 0x141b36770
namespace ns_std_Wrap_alloc_construct_myallocator {
struct WStr
{
    wchar_t buf[8];
    unsigned long long size;
    unsigned long long cap;
    WStr(WStr&& o);
};
void std_basic_string_Assign_rv(WStr*, WStr*);
WStr::WStr(WStr&& o)
{
    cap = 7;
    size = 0;
    buf[0] = 0;
    std_basic_string_Assign_rv(this, &o);
}
struct Alloc { void std_Wrap_alloc_construct_myallocator(WStr* p, WStr&& v); };
void Alloc::std_Wrap_alloc_construct_myallocator(WStr* p, WStr&& v)
{
    ::new (p) WStr((WStr&&)v);
}
}   // namespace ns_std_Wrap_alloc_construct_myallocator

// @f4 0x141b367f0
namespace ns_std_allocator_traits_construct_myallocator {
struct WorkItem
{
    uint16_t unk00;
    uint16_t unk02;
    uint32_t unk04;
    uint64_t unk08;
    void* unk10;
    uint64_t unk18;

    WorkItem(void* context);
};

void std_basic_string_Assign_rv(WorkItem* item, void* context);

inline WorkItem::WorkItem(void* context)
{
    unk18 = 7;
    unk10 = 0;
    unk00 = 0;
    std_basic_string_Assign_rv(this, context);
}

void std_allocator_traits_construct_myallocator(void* owner, WorkItem* item, void* context)
{
    ::new (item) WorkItem(context);
}
}   // namespace ns_std_allocator_traits_construct_myallocator

// @f4 0x141b368a0
// Optional replacement for free used by the wide-string allocator.
extern void (*std_Alloc_destroy_Fn_data)(void* memory);

// Wide string storage (small-buffer layout: eight characters inline, else a heap pointer).
struct WideStringData
{
    union
    {
        wchar_t buffer[8];
        wchar_t* pointer;
    };
    size_t size;      // 0x10
    size_t capacity;  // 0x18
};

// Allocator side of the wide string.
struct WideStringAllocator
{
    void std_Wrap_alloc_destroy_myallocator(WideStringData* string);
};

// Frees the string's heap buffer (if any) and resets it to an empty inline string.
void WideStringAllocator::std_Wrap_alloc_destroy_myallocator(WideStringData* string)
{
    if (string->capacity >= 8)
    {
        if (std_Alloc_destroy_Fn_data)
            std_Alloc_destroy_Fn_data(string->pointer);
        else
            free(string->pointer);
    }
    string->capacity = 7;
    string->size = 0;
    string->buffer[0] = 0;
}

// @f4 0x141b368e0
namespace ns_std_allocator_destroy_wchar_t {
extern "C" void* std_Alloc_destroy_Fn_data;
extern "C" void* imp_free;

struct Cls {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

extern "C" void std_allocator_destroy_wchar_t(void* a, Cls* self)
{
    if (self->unk18 >= 8) {
        void* p = reinterpret_cast<void*>(self->unk00);
        void (*fn)(void*) = reinterpret_cast<void (*)(void*)>(std_Alloc_destroy_Fn_data);
        if (fn != nullptr) {
            fn(p);
        } else {
            reinterpret_cast<void (*)(void*)>(imp_free)(p);
        }
    }
    self->unk18 = 7;
    self->unk10 = 0;
    *reinterpret_cast<uint16_t*>(self) = 0;
}
}   // namespace ns_std_allocator_destroy_wchar_t

// @f4 0x141b36920
namespace ns_std_allocator_traits_destroy_myallocator {
extern void (*std_Alloc_destroy_Fn_data)(void*);

struct WString
{
    union
    {
        wchar_t buf[8];
        wchar_t* ptr;
    };
    uint64_t size;        // 0x10
    uint64_t capacity;    // 0x18
};

void std_allocator_traits_destroy_myallocator(void* unused, WString* s)
{
    if (s->capacity >= 8)
    {
        void* p = s->ptr;
        if (std_Alloc_destroy_Fn_data)
            std_Alloc_destroy_Fn_data(p);
        else
            free(p);
    }
    s->capacity = 7;
    s->size = 0;
    s->buf[0] = 0;
}
}   // namespace ns_std_allocator_traits_destroy_myallocator

// @f4 0x141b369d0
namespace ns_std_Tree_ctor_wchar_t {
void* std_Tree_alloc_Buyheadnode_wchar_t(void*);

void* std_Tree_ctor_wchar_t(void* apArg1)
{
    *(void**)((uint8_t*)apArg1 + 0) = nullptr;
    *(void**)((uint8_t*)apArg1 + 8) = nullptr;
    void* result = std_Tree_alloc_Buyheadnode_wchar_t(apArg1);
    *(void**)apArg1 = result;
    return apArg1;
}
}   // namespace ns_std_Tree_ctor_wchar_t

// @f4 0x141b36a00
namespace ns_std_Tree_alloc_ctor_wchar_t {
void* std_Tree_alloc_Buyheadnode_wchar_t(void*);

void* std_Tree_alloc_ctor_wchar_t(void* apArg1)
{
    *(void**)((uint8_t*)apArg1 + 0) = nullptr;
    *(void**)((uint8_t*)apArg1 + 8) = nullptr;
    void* result = std_Tree_alloc_Buyheadnode_wchar_t(apArg1);
    *(void**)apArg1 = result;
    return apArg1;
}
}   // namespace ns_std_Tree_alloc_ctor_wchar_t

// @f4 0x141b36a30
namespace ns_std_Tree_buy_ctor_wchar_t {
void* std_Tree_alloc_Buyheadnode_wchar_t(void*);

void* std_Tree_buy_ctor_wchar_t(void* apArg1)
{
    *(void**)((uint8_t*)apArg1 + 0) = nullptr;
    *(void**)((uint8_t*)apArg1 + 8) = nullptr;
    void* result = std_Tree_alloc_Buyheadnode_wchar_t(apArg1);
    *(void**)apArg1 = result;
    return apArg1;
}
}   // namespace ns_std_Tree_buy_ctor_wchar_t

// @f4 0x141b36a60
namespace ns_std_Tree_comp_ctor_wchar_t {
void* std_Tree_alloc_Buyheadnode_wchar_t(void*);

void* std_Tree_comp_ctor_wchar_t(void* apArg1)
{
    *(void**)((uint8_t*)apArg1 + 0) = nullptr;
    *(void**)((uint8_t*)apArg1 + 8) = nullptr;
    void* result = std_Tree_alloc_Buyheadnode_wchar_t(apArg1);
    *(void**)apArg1 = result;
    return apArg1;
}
}   // namespace ns_std_Tree_comp_ctor_wchar_t

// @f4 0x141b36b10
namespace ns_std_basic_string_ctor_basic_string {
struct Object
{
	volatile unsigned short u0;
	char pad02[0xe];
	volatile unsigned __int64 u10;
	volatile unsigned __int64 u18;
};
void std_basic_string_Assign_rv(Object* apThis);

Object* std_basic_string_ctor_basic_string(Object* apThis)
{
	apThis->u18 = 7;
	apThis->u10 = 0;
	apThis->u0 = 0;
	std_basic_string_Assign_rv(apThis);
	return apThis;
}
}   // namespace ns_std_basic_string_ctor_basic_string

// @f4 0x141b36b40
extern "C" void std_basic_string_assign(void* self, const uint16_t* str, uint64_t len);

struct Str {
    uint16_t unk00;
    uint8_t unk02[6];
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

extern "C" Str* std_basic_string_ctor(Str* self, const uint16_t* str)
{
    uint64_t len = 0;
    self->unk18 = 7;
    self->unk10 = 0;
    self->unk00 = 0;
    if (str[0] != 0) {
        len = 0xFFFFFFFFFFFFFFFFULL;
        do {
            ++len;
        } while (str[len] != 0);
    }
    std_basic_string_assign(self, str, len);
    return self;
}

// @f4 0x141b36bc0
namespace ns_std_set_ctor_wchar_t {
void* std_Tree_alloc_Buyheadnode_wchar_t(void*);

void* std_set_ctor_wchar_t(void* apArg1)
{
    *(void**)((uint8_t*)apArg1 + 0) = nullptr;
    *(void**)((uint8_t*)apArg1 + 8) = nullptr;
    void* result = std_Tree_alloc_Buyheadnode_wchar_t(apArg1);
    *(void**)apArg1 = result;
    return apArg1;
}
}   // namespace ns_std_set_ctor_wchar_t

// @f4 0x141b36bf0
namespace ns_std_Tree_dtor_wchar_t {
// The iterator the erase writes.  src: reasoned name
struct Iterator
{
    void* m_pNode;   // 0x00
    Iterator() {}
};

// Erases a range and writes the resulting iterator.  src: reasoned name
extern "C" void* std_Tree_erase_Tset_traits_basic_string_wchar_t(void* aTree, Iterator&& aOut, void* aFirst, void* aLast);

// The engine's deallocator hook.  src: reasoned name
extern "C" void (*std_Alloc_destroy_Fn_data)(void* aObj);

// The CRT free.  src: CRT
extern "C" __declspec(dllimport) void free(void* aObj);

// The tree.  src: reasoned name
struct Self
{
    void* m_pHead;   // 0x00
};

// Erases every node and frees the head.
// src: reasoned name
void std_Tree_dtor_wchar_t(Self* self)
{
    std_Tree_erase_Tset_traits_basic_string_wchar_t(self, Iterator(), *(void**)self->m_pHead, self->m_pHead);

    void (*dealloc)(void*) = std_Alloc_destroy_Fn_data;
    if (dealloc)
        dealloc(self->m_pHead);
    else
        free(self->m_pHead);
}
}   // namespace ns_std_Tree_dtor_wchar_t

// @f4 0x141b36c90
extern void (*std_Alloc_destroy_Fn_data)(void *memory);

void std_basic_string_dtor(void *object) {
  char *bytes = static_cast<char *>(object);
  if (*reinterpret_cast<uint64_t *>(bytes + 0x18) >= 8) {
    void *memory = *reinterpret_cast<void **>(bytes);
    if (std_Alloc_destroy_Fn_data) {
      std_Alloc_destroy_Fn_data(memory);
    } else {
      free(memory);
    }
  }
  *reinterpret_cast<uint64_t *>(bytes + 0x18) = 7;
  *reinterpret_cast<uint64_t *>(bytes + 0x10) = 0;
  *reinterpret_cast<uint16_t *>(bytes) = 0;
}

// @f4 0x141b36cd0
namespace ns_std_set_dtor_wchar_t {
struct TreeNode
{
    TreeNode* left;
    TreeNode* parent;
    TreeNode* right;
};

struct Tree
{
    TreeNode* sentinel;
    size_t size;

    void std_Tree_erase_Tset_traits_basic_string_wchar_t(TreeNode** next, TreeNode* first, TreeNode* last);
    void std_set_dtor_wchar_t();
};

extern void (*std_Alloc_destroy_Fn_data)(void* block);

inline void ReleaseTreeNode(TreeNode* node)
{
    if (std_Alloc_destroy_Fn_data)
        return std_Alloc_destroy_Fn_data(node);
    return free(node);
}

void Tree::std_set_dtor_wchar_t()
{
    {
        TreeNode* next;
        TreeNode* last = sentinel;
        std_Tree_erase_Tset_traits_basic_string_wchar_t(&next, last->left, last);
    }
    return ReleaseTreeNode(sentinel);
}
}   // namespace ns_std_set_dtor_wchar_t

// @f4 0x141b36e50
void std_Tree_unchecked_const_iterator_operator_dec_wchar_t();

void *std_Tree_const_iterator_operator_dec_wchar_t(void *object) {
  std_Tree_unchecked_const_iterator_operator_dec_wchar_t();
  return object;
}

// @f4 0x141b36e70
namespace ns_std_Tree_unchecked_const_iterator_operator_dec_wchar_t {
// A red-black tree node of a std::map (VS2012 layout).
struct TreeNode {
    TreeNode* left;
    TreeNode* parent;
    TreeNode* right;
    char color;
    char isNil;
};

struct TreeIterator {
    TreeNode* ptr;

    TreeIterator& operator--();
};

// src: reasoned name (std::_Tree iterator operator--: steps to the in-order predecessor)
TreeIterator& TreeIterator::operator--()
{
    if (ptr->isNil) {
        ptr = ptr->right;
    } else if (!ptr->left->isNil) {
        TreeNode* node = ptr->left;
        while (!node->right->isNil)
            node = node->right;
        ptr = node;
    } else {
        TreeNode* node;
        while (!(node = ptr->parent)->isNil && ptr == node->left)
            ptr = node;
        if (!ptr->isNil)
            ptr = node;
    }
    return *this;
}
}   // namespace ns_std_Tree_unchecked_const_iterator_operator_dec_wchar_t

// @f4 0x141b36ef0
namespace ns_std_less_operator_call_wchar_t {
int std_basic_string_compare(void* a, void* b);

// src: reasoned; true when std_basic_string_compare on the last two arguments is negative (a less-than functor). Name unknown.
bool std_less_operator_call_wchar_t(void* unused, void* a, void* b)
{
    return std_basic_string_compare(a, b) < 0;
}
}   // namespace ns_std_less_operator_call_wchar_t

// @f4 0x141b36f10
namespace ns_std_basic_string_scalar_deleting_dtor_wchar_t {
struct WideString
{
    union
    {
        wchar_t* heap;
        wchar_t inlineText[8];
    };
    size_t length;
    size_t capacity;

    WideString* std_basic_string_scalar_deleting_dtor_wchar_t(uint32_t deletionFlags);
};

extern void (*std_Alloc_destroy_Fn_data)(void*);
void operator_delete_BGSAIWorldLocation(void* storage);

inline void ReleaseStringBuffer(void* buffer)
{
    if (std_Alloc_destroy_Fn_data)
        std_Alloc_destroy_Fn_data(buffer);
    else
        free(buffer);
}

WideString* WideString::std_basic_string_scalar_deleting_dtor_wchar_t(uint32_t deletionFlags)
{
    if (capacity >= 8)
        ReleaseStringBuffer(heap);
    capacity = 7;
    length = 0;
    inlineText[0] = L'\0';
    if (deletionFlags & 1)
        operator_delete_BGSAIWorldLocation(this);
    return this;
}
}   // namespace ns_std_basic_string_scalar_deleting_dtor_wchar_t

// @f4 0x141b36fe0
namespace ns_std_Tree_alloc_Buyheadnode_wchar_t {
extern "C" __declspec(dllimport) void* __cdecl malloc(size_t size);
extern "C" __declspec(dllimport) void __cdecl free(void* ptr);

extern unsigned __int64 libpadDisconnect_data_3;
extern unsigned __int64 std_Alloc_destroy_Fn_data;

struct TreeNode
{
    TreeNode* parent;
    TreeNode* left;
    TreeNode* right;
    unsigned char color;
    unsigned char isNil;
};

struct TreeAllocator
{
    // std::_Tree_alloc::_Buyheadnode // src: PDB 1.10.155
    TreeNode* std_Tree_alloc_Buyheadnode_wchar_t();
};

TreeNode* TreeAllocator::std_Tree_alloc_Buyheadnode_wchar_t()
{
    TreeNode* node;
    if (libpadDisconnect_data_3 != 0)
        node = (TreeNode*)(*(void* (__cdecl*)(size_t))libpadDisconnect_data_3)(0x40);
    else
        node = (TreeNode*)malloc(0x40);

    try
    {
        if (&node->parent != nullptr)
            node->parent = node;
        if (&node->left != nullptr)
            node->left = node;
        if (&node->right != nullptr)
            node->right = node;
    }
    catch (...)
    {
        if (std_Alloc_destroy_Fn_data != 0)
            (*(void (__cdecl*)(void*))std_Alloc_destroy_Fn_data)(node);
        else
            free(node);
        throw;
    }

    node->color = 1;
    node->isNil = 1;
    return node;
}
}   // namespace ns_std_Tree_alloc_Buyheadnode_wchar_t

// @f4 0x141b37040
namespace ns_std_Tree_buy_Buynode0_wchar_t {
extern unsigned __int64 libpadDisconnect_data_3;
extern unsigned __int64 std_Alloc_destroy_Fn_data;

// The first three members of a std::_Tree node are the link pointers.
struct TreeNode {
    void* left;
    void* parent;
    void* right;
};

// std::_Tree_buy<std::basic_string<wchar_t,std::char_traits<wchar_t>,myallocator<wchar_t>>,
// myallocator<std::basic_string<wchar_t,std::char_traits<wchar_t>,myallocator<wchar_t>>>>::_Buynode0()  // src: PDB 1.10.155
void* std_Tree_buy_Buynode0_basic_string(void* a1)
{
    void* pnode = libpadDisconnect_data_3
        ? ((void* (*)(size_t))libpadDisconnect_data_3)(0x40)
        : malloc(0x40);

    try {
        {
            void** p = &((TreeNode*)pnode)->left;
            if (p)
                *p = *(void**)a1;
        }
        {
            void** p = &((TreeNode*)pnode)->parent;
            if (p)
                *p = *(void**)a1;
        }
        {
            void** p = &((TreeNode*)pnode)->right;
            if (p)
                *p = *(void**)a1;
        }
    } catch (...) {
        if (std_Alloc_destroy_Fn_data)
            ((void (*)(void*))std_Alloc_destroy_Fn_data)(pnode);
        else
            free(pnode);
        throw;
    }
    return pnode;
}
}   // namespace ns_std_Tree_buy_Buynode0_wchar_t

// @f4 0x141b37210
namespace ns_std_Tree_Erase_wchar_t {
typedef void (*Callback)(__int64);
extern __int64 imp_free;
extern __int64 std_Alloc_destroy_Fn_data;
void std_Tree_Erase_wchar_t(__int64, __int64);

void std_Tree_Erase_wchar_t(__int64 value, __int64 obj)
{
    __int64 ptr;
    __int64 ptr2;
    __int64 value2;
    __int64 value3;
    __int64 value4;
    ptr = obj;
    ptr2 = obj;
    if (*(unsigned char*)(obj + 0x19) == 0) {
        do {
            std_Tree_Erase_wchar_t(value, *(__int64*)(ptr2 + 0x10));
            ptr2 = *(__int64*)ptr2;
            value2 = std_Alloc_destroy_Fn_data;
            if ((unsigned __int64)*(__int64*)(ptr + 0x38) >= 8) {
                value3 = *(__int64*)(ptr + 0x20);
                if (value2 != 0) {
                    ((Callback)value2)(value3);
                    value2 = std_Alloc_destroy_Fn_data;
                    goto done;
                }
                ((Callback)imp_free)(value3);
            }
            done:
            *(__int64*)(ptr + 0x38) = 7;
            value4 = ptr;
            *(__int64*)(ptr + 0x30) = 0;
            *(unsigned short*)(ptr + 0x20) = 0;
            if (value2 != 0) {
                ((Callback)value2)(value4);
            } else {
                ((Callback)imp_free)(value4);
            }
            ptr = ptr2;
        } while (*(unsigned char*)(ptr2 + 0x19) == 0);
    }
}
}   // namespace ns_std_Tree_Erase_wchar_t

// @f4 0x141b37320
namespace ns_std_basic_string_Grow {
// Wide string growth helper (std::basic_string<wchar_t>::_Grow layout).
struct WideString
{
    enum { BUF_SIZE = 8 };
    union
    {
        wchar_t buffer[BUF_SIZE];
        wchar_t* pointer;
    } storage;
    size_t size;
    size_t reserved;

    void std_basic_string_Copy(size_t newSize, size_t oldLength);
    void std_basic_string_Tidy(bool built, size_t newSize);

    wchar_t* Data() { return BUF_SIZE <= reserved ? storage.pointer : storage.buffer; }
    void Eos(size_t newSize) { size = newSize; Data()[newSize] = 0; }

    bool std_basic_string_Grow(size_t newSize, bool trim);
};

void std_basic_string_Tidy_dummy();

bool WideString::std_basic_string_Grow(size_t newSize, bool trim)
{
    if (static_cast<size_t>(0x7ffffffffffffffe) < newSize)
        std::_Xlength_error("string too long");
    if (reserved < newSize)
        std_basic_string_Copy(newSize, size);
    else if (trim && newSize < BUF_SIZE)
        std_basic_string_Tidy(true, newSize < size ? newSize : size);
    else if (newSize == 0)
        Eos(0);
    return 0 < newSize;
}
}   // namespace ns_std_basic_string_Grow

// @f4 0x141b37450
namespace ns_std_Tree_Lbound_wchar_t {
struct WStringTreeNode {
    WStringTreeNode* left;
    WStringTreeNode* parent;
    WStringTreeNode* right;
    char color;
    char isNil;
    char pad[6];
    std::wstring key;
};

struct WStringTree {
    WStringTreeNode* head;

    WStringTreeNode* std_Tree_Lbound_wchar_t(const std::wstring& keyVal) const;
};

WStringTreeNode* WStringTree::std_Tree_Lbound_wchar_t(const std::wstring& keyVal) const
{
    WStringTreeNode* pNode = head->parent;
    WStringTreeNode* where = head;

    while (!pNode->isNil) {
        if (pNode->key < keyVal) {
            pNode = pNode->right;
        } else {
            where = pNode;
            pNode = pNode->left;
        }
    }

    return where;
}
}   // namespace ns_std_Tree_Lbound_wchar_t

// @f4 0x141b37540
namespace ns_std_Tree_Lrotate_wchar_t {
struct TreeNode
{
    TreeNode* left;
    TreeNode* parent;
    TreeNode* right;
    uint8_t color;
    bool isSentinel;
};

struct OrderedTree
{
    TreeNode* head;
};

void std_Tree_Lrotate_wchar_t(OrderedTree* tree, TreeNode* node)
{
    TreeNode* pivot = node->right;
    node->right = pivot->left;
    if (!pivot->left->isSentinel)
        pivot->left->parent = node;

    pivot->parent = node->parent;
    if (node == tree->head->parent)
        tree->head->parent = pivot;
    else if (node == node->parent->left)
        node->parent->left = pivot;
    else
        node->parent->right = pivot;

    pivot->left = node;
    node->parent = pivot;
}
}   // namespace ns_std_Tree_Lrotate_wchar_t

// @f4 0x141b375a0
namespace ns_std_Tree_val_Max_basic_string {
// src: reasoned (std::_Tree node: left, parent, right, colour, isnil at +0x19)
struct Node {
    Node* left;    // 00
    Node* parent;  // 08
    Node* right;   // 10
    char color;              // 18
    bool isnil;              // 19
};

// src: reasoned (std::_Tree::_Max); the rightmost node below the given one. Name unknown.
Node* std_Tree_val_Max_basic_string(Node* node)
{
    while (!node->right->isnil) {
        node = node->right;
    }
    return node;
}
}   // namespace ns_std_Tree_val_Max_basic_string

// @f4 0x141b375d0
namespace ns_std_Tree_val_Min_basic_string {
// src: reasoned (std::_Tree node: left, parent, right, colour, isnil at +0x19)
struct Node {
    Node* left;    // 00
    Node* parent;  // 08
    Node* right;   // 10
    char color;              // 18
    bool isnil;              // 19
};

// src: reasoned (std::_Tree::_Min); the leftmost node below the given one. Name unknown.
Node* std_Tree_val_Min_basic_string(Node* node)
{
    while (!node->left->isnil) {
        node = node->left;
    }
    return node;
}
}   // namespace ns_std_Tree_val_Min_basic_string

// @f4 0x141b375f0
__int64 std_Tree_unchecked_const_iterator_Mynode_basic_string(const __int64* value)
{
    return *value;
}

// @f4 0x141b37600
namespace ns_std_String_val_std_Simple_types_wchar_t_Myptr {
// src: reasoned (std::wstring layout: 8-character buffer or heap pointer, then size and reserve)
struct WString {
    union {
        wchar_t buffer[8];
        wchar_t* pointer;
    };
    unsigned long long size;     // 10
    unsigned long long reserve;  // 18
};

// src: reasoned; the character data (heap pointer once the reserve reaches 8, else the inline buffer). Name unknown.
wchar_t* std_String_val_std_Simple_types_wchar_t_Myptr(WString* text)
{
    return text->reserve >= 8 ? text->pointer : text->buffer;
}
}   // namespace ns_std_String_val_std_Simple_types_wchar_t_Myptr

// @f4 0x141b37610
namespace ns_std_String_val_std_Simple_types_wchar_t_Myptr_2 {
// src: reasoned (std::wstring layout: 8-character buffer or heap pointer, then size and reserve)
struct WString {
    union {
        wchar_t buffer[8];
        wchar_t* pointer;
    };
    unsigned long long size;     // 10
    unsigned long long reserve;  // 18
};

// src: reasoned; the character data, the const accessor. Name unknown.
const wchar_t* std_String_val_std_Simple_types_wchar_t_Myptr_2(const WString* text)
{
    return text->reserve >= 8 ? text->pointer : text->buffer;
}
}   // namespace ns_std_String_val_std_Simple_types_wchar_t_Myptr_2

// @f4 0x141b37620
namespace ns_std_Tree_val_Myval_basic_string {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint8_t unk20;
};

void* std_Tree_val_Myval_basic_string(UnkObject* self) {
    return &self->unk20;
}
}   // namespace ns_std_Tree_val_Myval_basic_string

// @f4 0x141b37630
namespace ns_std_Tree_val_Parent_basic_string {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Tree_val_Parent_basic_string(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Tree_val_Parent_basic_string

// @f4 0x141b37640
namespace ns_std_Tree_val_Right_basic_string {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t unk10;
};

void* std_Tree_val_Right_basic_string(UnkObject* self) {
    return &self->unk10;
}
}   // namespace ns_std_Tree_val_Right_basic_string

// @f4 0x141b37650
namespace ns_std_Tree_Rmost_Tset_traits {
struct Target
{
    uint8_t unk00[0x10];
    uint8_t member; // 0x10
};

struct Object
{
    uint8_t* std_Tree_Rmost_Tset_traits() const;

    Target* target; // 0x00
};

// The address of the target's member at 0x10.
uint8_t* Object::std_Tree_Rmost_Tset_traits() const
{
    return &target->member;
}
}   // namespace ns_std_Tree_Rmost_Tset_traits

// @f4 0x141b37660
namespace ns_std_Tree_Root_Tset_traits {
struct Target
{
    uint8_t unk00[0x8];
    uint8_t member; // 0x08
};

struct Object
{
    uint8_t* std_Tree_Root_Tset_traits() const;

    Target* target; // 0x00
};

// The address of the target's member at 0x8.
uint8_t* Object::std_Tree_Root_Tset_traits() const
{
    return &target->member;
}
}   // namespace ns_std_Tree_Root_Tset_traits

// @f4 0x141b37670
namespace ns_std_Tree_Rrotate_wchar_t {
struct Node
{
    Node* unknown000;
    Node* unknown008;
    Node* unknown010;
    uint8_t unknown018[1];
    uint8_t unknown019;
};

struct List
{
    Node* unknown000;
};

void std_Tree_Rrotate_wchar_t(List* list, Node* entry)
{
    Node* node = entry->unknown000;
    entry->unknown000 = node->unknown010;
    if (node->unknown010->unknown019 == 0)
        node->unknown010->unknown008 = entry;
    node->unknown008 = entry->unknown008;
    Node* head = list->unknown000;
    if (entry == head->unknown008)
    {
        head->unknown008 = node;
        node->unknown010 = entry;
        entry->unknown008 = node;
        return;
    }
    if (entry == entry->unknown008->unknown010)
    {
        entry->unknown008->unknown010 = node;
        node->unknown010 = entry;
        entry->unknown008 = node;
        return;
    }
    entry->unknown008->unknown000 = node;
    node->unknown010 = entry;
    entry->unknown008 = node;
}
}   // namespace ns_std_Tree_Rrotate_wchar_t

// @f4 0x141b376d0
namespace ns_std_Tree_Tidy_wchar_t {
// src: reasoned layout: a list whose head node starts with its first-node pointer
struct Node {
    Node* next;  // 00
};

struct List {
    Node* head;  // 00
};

void std_Tree_erase_Tset_traits_basic_string_wchar_t(List* list, void** result, Node* first, Node* last);

// src: reasoned; std_Tree_erase_Tset_traits_basic_string_wchar_t over [head->next, head) into a discarded result (clear via erase(begin, end)). Name unknown.
void std_Tree_Tidy_wchar_t(List* list)
{
    void* result;
    std_Tree_erase_Tset_traits_basic_string_wchar_t(list, &result, list->head->next, list->head);
}
}   // namespace ns_std_Tree_Tidy_wchar_t

// @f4 0x141b376f0
namespace ns_std_basic_string_Tidy {
typedef void (*FreeFunction)(void* a_memory);
extern FreeFunction std_Alloc_destroy_Fn_data;  // optional free hook

struct WideStringStorage
{
	void std_basic_string_Tidy(bool a_built, size_t a_newSize);

	union
	{
		wchar_t  buffer[8];
		wchar_t* ptr;
	};
	size_t size;      // 10
	size_t reserved;  // 18
};

void WideStringStorage::std_basic_string_Tidy(bool a_built, size_t a_newSize)
{
	if (!a_built) {
	} else if (8 <= reserved) {
		wchar_t* old = ptr;
		if (a_newSize >= 1)
			memcpy(buffer, old, a_newSize * sizeof(wchar_t));
		if (std_Alloc_destroy_Fn_data)
			std_Alloc_destroy_Fn_data(old);
		else
			free(old);
	}
	reserved = 7;
	size = a_newSize;
	buffer[a_newSize] = 0;
}
}   // namespace ns_std_basic_string_Tidy

// @f4 0x141b37760
namespace ns_std_basic_string_Xlen {
namespace std {
__declspec(dllimport) __declspec(noreturn) void _Xlength_error(const char* message);
}

// src: a string in the executable ("string too long"): std::basic_string's length error (_Xlen).
void std_basic_string_Xlen()
{
    std::_Xlength_error("string too long");
}
}   // namespace ns_std_basic_string_Xlen

// @f4 0x141b37780
namespace ns_std_basic_string_Xran {
namespace std {
__declspec(dllimport) __declspec(noreturn) void _Xout_of_range(const char* message);
}

// src: a string in the executable ("invalid string position"): std::basic_string's range error (_Xran).
void std_basic_string_Xran()
{
    std::_Xout_of_range("invalid string position");
}
}   // namespace ns_std_basic_string_Xran

// @f4 0x141b377a0
namespace ns_StartAddress_helper {
// Private stand-in until include/ has the type; the fields are named by
// what the code reads and writes, the gaps by offset.
struct Entry
{
    void* buffer;
    int slot;
    uint8_t unknown00c[0x14];
    uint16_t field020;
    uint16_t field022;
    int field024;
    uint8_t unknown028[0x1c0];
};

extern Entry libpadDisconnect_data[];
extern void* (*libpadDisconnect_data_3)(size_t);

bool isClone(unsigned short, unsigned short); // isClone (src: PDB 1.10.155)
bool isJedi(unsigned short, unsigned short, int); // isJedi (src: PDB 1.10.155)

Entry* StartAddress_helper(const wchar_t* name, unsigned char mode)
{
    int jediCount = 0;   // count of second-kind entries
    int cloneCount = 0;   // count of first-kind entries

    for (int index = 0; index < 8; ++index)   // counting loop index
    {
        Entry& entry = libpadDisconnect_data[index];   // counting loop entry
        if (entry.buffer != 0)
        {
            if (isClone(entry.field020, entry.field022))
            {
                ++cloneCount;
            }
            else if (isJedi(entry.field020, entry.field022, entry.field024))
            {
                ++jediCount;
            }
        }
    }

    if (jediCount == 4 && mode == 1)
        return 0;
    if (cloneCount == 4 && mode == 0)
        return 0;

    for (int index = 0; index < 8; ++index)   // allocation loop index
    {
        Entry& entry = libpadDisconnect_data[index];   // allocation loop entry
        if (entry.buffer == 0)
        {
            size_t length = wcslen(name) + 1;   // name length plus terminator
            size_t bytes = length * sizeof(wchar_t);   // name allocation size in bytes
            entry.buffer = libpadDisconnect_data_3 != 0 ? libpadDisconnect_data_3(bytes) : malloc(bytes);
            if (entry.buffer != 0)
            {
                memset(entry.buffer, 0, bytes);
                wcsncpy_s(static_cast<wchar_t*>(entry.buffer), length, name, (size_t)-1);
                entry.slot = index + 1;
                return &entry;
            }
        }
    }

    return 0;
}
}   // namespace ns_StartAddress_helper

// @f4 0x141b378e0
namespace ns_StartAddress_helper_2 {
// The table holds eight records. Only the first two members are known.
struct TextRecordPrefix
{
    wchar_t* text;
    int index;
};

extern unsigned char libpadDisconnect_data[];
extern void* (*libpadDisconnect_data_3)(size_t);

TextRecordPrefix* StartAddress_helper_2(const wchar_t* text, void*, int index)
{
    if (index < 1 || index > 8)
        return NULL;

    const ptrdiff_t recordSize = 0x1e8;
    TextRecordPrefix* record = reinterpret_cast<TextRecordPrefix*>(libpadDisconnect_data + (index - 1) * recordSize);
    if (!record->text) {
        size_t length = wcslen(text) + 1;
        size_t bytes = length * sizeof(wchar_t);
        record->text = static_cast<wchar_t*>(libpadDisconnect_data_3 ? libpadDisconnect_data_3(bytes) : malloc(bytes));
        if (record->text) {
            memset(record->text, 0, bytes);
            wcsncpy_s(record->text, length, text, _TRUNCATE);
            record->index = index;
            return record;
        }
    }
    return NULL;
}
}   // namespace ns_StartAddress_helper_2

// @f4 0x141b379c0
namespace ns_StartAddress_helper_3 {
extern "C" void* imp_CloseHandle;
extern "C" void* imp_free;
extern "C" void* std_Alloc_destroy_Fn_data;
extern "C" void* memset_2(void* dest, int value, size_t count);

struct Cls {
    void* unk00;
    uint8_t unk08[8];
    void* handle;
    uint8_t unk18[0x10];
    uint8_t flag28;
};

extern "C" void StartAddress_helper_3(Cls* self)
{
    if (self == nullptr) {
        return;
    }
    if (self->flag28 == 0) {
        reinterpret_cast<void(__stdcall*)(void*)>(imp_CloseHandle)(self->handle);
    }
    void* fn = std_Alloc_destroy_Fn_data;
    void* ptr = self->unk00;
    if (fn != nullptr) {
        reinterpret_cast<void(__cdecl*)(void*)>(fn)(ptr);
    } else {
        reinterpret_cast<void(__cdecl*)(void*)>(imp_free)(ptr);
    }
    memset_2(self, 0, 0x1e8);
}
}   // namespace ns_StartAddress_helper_3

// @f4 0x141b37a10
namespace ns_initPadLibrary {
// src: RTTI
extern "C" __declspec(dllimport) unsigned long long _beginthread(void (*start)(void*), unsigned int stackSize, void* arg);

extern "C" unsigned char initPadLibrary_data;
extern "C" unsigned char StartAddress_data;
extern "C" unsigned char StartAddress_data_2;
extern "C" unsigned char initPadLibrary_data_2;
extern "C" unsigned long long hThread_2;
extern "C" unsigned long long initPadLibrary_data_3;

void libpadInitializeUtility();
void libpadInitializeAllDevice();
void StartAddress_2(void* arg);
void ProcessPadWriteQueue(void* arg);

bool initPadLibrary()
{
    if (!initPadLibrary_data)
    {
        libpadInitializeUtility();
        libpadInitializeAllDevice();

        StartAddress_data_2 = 1;
        StartAddress_data = 1;
        initPadLibrary_data_2 = 1;
        initPadLibrary_data = 1;

        unsigned long long first = _beginthread(StartAddress_2, 0, 0);
        hThread_2 = first;
        if (first == (unsigned long long)-1)
            return false;

        unsigned long long second = _beginthread(ProcessPadWriteQueue, 0, 0);
        initPadLibrary_data_3 = second;
        if (second == (unsigned long long)-1)
            return false;
    }
    return true;
}
}   // namespace ns_initPadLibrary

// @f4 0x141b37c90
namespace ns_libpadGetInternalMode {
extern uint8_t libpadGetInternalMode_data;

uint32_t libpadGetInternalMode()
{
    return libpadGetInternalMode_data;
}
}   // namespace ns_libpadGetInternalMode

// @f4 0x141b37ca0
namespace ns_libpadGetProductId {
int libpadDeviceLock();
void libpadDeviceUnlock();

// ours: a stand-in for a libpad device record (0x1e8 bytes; fields by the offsets this function touches; the PDB has no type for it).
struct LibpadDevice
{
    wchar_t* name;        // 000 (own name)
    int deviceId;         // 008 (own name)
    uint8_t unknown010[0x16];
    uint16_t productId;   // 022 (own name)
    uint8_t unknown024[4];
    uint8_t unknown028;   // 028
    uint8_t unknown029[0x1BF];
};

extern LibpadDevice libpadDisconnect_data[8];

int libpadGetProductId(int deviceId, unsigned short* productId)
{
    if (libpadDeviceLock() != 0)
    {
        return 0;
    }

    LibpadDevice* found = 0;  // Q14: matching device record, kept for the bytes (the PDB lists no such local); 418 B with it, 214 B for a pointer-walk first search
    for (int i = 0; i < 8; ++i)  // Q14: table index, kept for the bytes (the PDB lists no such local); 418 B with the index, 214 B for a pointer-walk first search
    {
        if (libpadDisconnect_data[i].name != 0 && libpadDisconnect_data[i].deviceId == deviceId)
        {
            found = &libpadDisconnect_data[i];
        }
    }

    if (found != 0 && found->unknown028 != 0)
    {
        wchar_t* foundName = found->name;  // Q14: found record's name, kept for the bytes (the PDB lists no such local); 418 B with it, 419 B when the name is reloaded on every iteration
        for (int i = 0; i < 8; ++i)  // Q14: table index, kept for the bytes (the PDB lists no such local); 418 B with the index; a pointer-walk second search is the same 418 B extent but tests unsigned where the game's test is signed
        {
            LibpadDevice* entry = &libpadDisconnect_data[i];  // Q14: table walk pointer, kept for the bytes (the PDB lists no such local); 418 B with it, 462 B when the table is indexed directly in the loop body
            if (entry->name != 0 && wcscmp(entry->name, foundName) == 0 && entry->unknown028 == 0)
            {
                *productId = entry->productId;
                libpadDeviceUnlock();
                return 0;
            }
        }
        libpadDeviceUnlock();
        return (int)0x80920007;
    }
    else if (found == 0)
    {
        libpadDeviceUnlock();
        return (int)0x80920007;
    }
    else
    {
        *productId = found->productId;
        libpadDeviceUnlock();
        return 0;
    }
}
}   // namespace ns_libpadGetProductId

// @f4 0x141b384c0
namespace ns_libpadSendOutputReportAsync {
struct _RTL_CRITICAL_SECTION;
typedef _RTL_CRITICAL_SECTION CRITICAL_SECTION;
typedef void* HANDLE;

extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION* apSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION* apSection);
extern "C" __declspec(dllimport) int __stdcall ReleaseSemaphore(HANDLE ahSemaphore, long aiReleaseCount, long* apPreviousCount);


extern CRITICAL_SECTION libpadSendOutputReportAsync_data; // guards both lists
extern HANDLE hObject_2;
extern void* (*libpadDisconnect_data_3)(size_t size);
extern void (*std_Alloc_destroy_Fn_data)(void* memory);

// A message waiting for the worker thread; free nodes are recycled through a separate list.
struct QueuedMessage
{
    uint32_t id;         // 00
    void* data;          // 08
    uint16_t length;     // 10
    void* callback;      // 18
    QueuedMessage* next; // 20
};

extern QueuedMessage* libpadSendOutputReportAsync_data_2; // pending messages, oldest first
extern QueuedMessage* libpadSendOutputReportAsync_data_3; // free nodes

// Copies the message into a new block and appends it to the pending list, then wakes the worker.
uint32_t libpadSendOutputReportAsync(uint32_t id, const void* data, uint16_t length, void* callback)
{
    uint16_t storedLength = length;
    uint32_t storedId = id;
    size_t allocationSize = storedLength;
    void* storedCallback = callback;
    const void* storedData = data;

    void* memory = libpadDisconnect_data_3 != 0 ? libpadDisconnect_data_3(allocationSize) : malloc(allocationSize);
    if (memory == 0)
        return 0x80010004;

    memcpy(memory, storedData, allocationSize);

    EnterCriticalSection(&libpadSendOutputReportAsync_data);
    QueuedMessage* node = 0;
    QueuedMessage* freeHead = libpadSendOutputReportAsync_data_3;
    if (freeHead != 0) {
        node = freeHead;
        libpadSendOutputReportAsync_data_3 = freeHead->next;
        freeHead->next = 0;
    }
    LeaveCriticalSection(&libpadSendOutputReportAsync_data);

    if (node == 0) {
        if (std_Alloc_destroy_Fn_data != 0)
            std_Alloc_destroy_Fn_data(memory);
        else
            free(memory);
        return 0x80010004;
    }

    node->id = storedId;
    node->data = memory;
    node->length = storedLength;
    node->next = 0;
    node->callback = storedCallback;

    EnterCriticalSection(&libpadSendOutputReportAsync_data);
    node->next = 0;
    if (libpadSendOutputReportAsync_data_2 == 0) {
        libpadSendOutputReportAsync_data_2 = node;
    } else {
        QueuedMessage* tail = libpadSendOutputReportAsync_data_2;
        while (tail->next != 0)
            tail = tail->next;
        tail->next = node;
    }
    LeaveCriticalSection(&libpadSendOutputReportAsync_data);

    ReleaseSemaphore(hObject_2, 1, 0);
    return 0;
}
}   // namespace ns_libpadSendOutputReportAsync

// @f4 0x141b38620
namespace ns_termPadLibrary {
// src: PDB 1.10.155 (_termPadLibrary)

extern uint8_t initPadLibrary_data;
extern uint8_t StartAddress_data;
extern uint8_t StartAddress_data_2;
extern uint8_t initPadLibrary_data_2;
extern HANDLE hThread_2;
extern HANDLE initPadLibrary_data_3;
extern HANDLE libpadDisconnect_data_2[];
extern HANDLE StartAddress_data_4[];
extern HANDLE hObject_2;
extern uint64_t std_Alloc_destroy_Fn_data;
extern uint64_t libpadDisconnect_data_3;

uint64_t libpadGetSystemTime();
void libpadTerminateAllDevice();
void libpadTerminateUtility();

bool TerminatePadLibrary()
{
    if (initPadLibrary_data == 1)
    {
        libpadTerminateAllDevice();
        StartAddress_data_2 = 0;
        DWORD exitCode = 0x103;
        if (hThread_2 != 0)
        {
            uint64_t start = libpadGetSystemTime();
            uint64_t now;
            do {
                GetExitCodeThread(hThread_2, &exitCode);
                Sleep(100);
                now = libpadGetSystemTime();
            } while (exitCode == 0x103 && now - start < 5000000);
            if (exitCode == 0x103)
                TerminateThread(hThread_2, 0);
            hThread_2 = 0;
        }
        StartAddress_data = 0;

        HANDLE* thread = libpadDisconnect_data_2;
        HANDLE* end = StartAddress_data_4;
        do
        {
            exitCode = 0x103;
            if (*thread != 0)
            {
                uint64_t start = libpadGetSystemTime();
                uint64_t now;
                do {
                    GetExitCodeThread(*thread, &exitCode);
                    Sleep(100);
                    now = libpadGetSystemTime();
                } while (exitCode == 0x103 && now - start < 5000000);
                if (exitCode == 0x103)
                    TerminateThread(*thread, 0);
                *thread = 0;
            }
            ++thread;
        } while ((int64_t)thread < (int64_t)end);

        initPadLibrary_data_2 = 0;
        ReleaseSemaphore(hObject_2, 1, 0);

        exitCode = 0x103;
        if (initPadLibrary_data_3 != 0)
        {
            uint64_t start = libpadGetSystemTime();
            uint64_t now;
            do {
                GetExitCodeThread(initPadLibrary_data_3, &exitCode);
                Sleep(100);
                now = libpadGetSystemTime();
            } while (exitCode == 0x103 && now - start < 5000000);
            if (exitCode == 0x103)
                TerminateThread(initPadLibrary_data_3, 0);
            initPadLibrary_data_3 = 0;
        }
        libpadTerminateUtility();
        initPadLibrary_data = 0;
    }
    libpadDisconnect_data_3 = 0;
    std_Alloc_destroy_Fn_data = 0;
    return true;
}
}   // namespace ns_termPadLibrary

// @f4 0x141b38a20
namespace ns_std_basic_string_assign_wchar_t_myallocator {
struct WString;
extern WString* std_basic_string_assign_basic_string(WString* self, const WString* rhs, size_t off, size_t count);
extern void std_basic_string_Copy(WString* self, size_t newCapacity, size_t oldSize);

struct WString {
    union {
        wchar_t buf[8];
        wchar_t* ptr;
    } u;
    size_t size;
    size_t reserved;

    wchar_t* data() { return reserved >= 8 ? u.ptr : u.buf; }
    __forceinline void eos(size_t n)
    {
        size = n;
        data()[n] = 0;
    }
    static __forceinline void copy(wchar_t* dest, const wchar_t* src, size_t n)
    {
        if (n)
            memcpy(dest, src, n * sizeof(wchar_t));
    }
    __forceinline bool grow(size_t n)
    {
        if (n > 0x7ffffffffffffffeULL)
            std::_Xlength_error("string too long");
        if (reserved < n) {
            std_basic_string_Copy(this, n, size);
        } else if (n == 0) {
            eos(0);
        }
        return 0 < n;
    }
    WString& assign(const wchar_t* str, size_t count);
};

// src: reasoned name (basic_string<wchar_t>::assign)
WString& WString::assign(const wchar_t* str, size_t count)
{
    if (str && str >= data() && data() + size > str) {
        return *std_basic_string_assign_basic_string(this, this, str - data(), count);
    }
    if (grow(count)) {
        copy(data(), str, count);
        eos(count);
    }
    return *this;
}
}   // namespace ns_std_basic_string_assign_wchar_t_myallocator
