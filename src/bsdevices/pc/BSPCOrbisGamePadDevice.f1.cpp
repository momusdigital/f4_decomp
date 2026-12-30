// Functions of bsdevices/pc/BSPCOrbisGamePadDevice in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include <stdlib.h>
#include "enums/NV_COOLER_ACTIVITY_LEVEL.h"

// @f4 0x141b33e40
namespace ns_libpadGetHostBdAddr {
struct Source
{
    void* unk00;
    uint32_t kind;
};

struct Buffer
{
    uint8_t b0;
    uint8_t rest[63];
};

void* getDeviceByHandle(void* context, uint8_t flag);
int libpadReceiveFeatureReport(uint32_t kind, void* out, uint32_t outSize);

uint32_t libpadGetHostBdAddr(void* context, uint8_t* result)
{
    Source* source = (Source*)getDeviceByHandle(context, 1);
    if (source == 0)
        return 0x80920007;

    Buffer buffer;
    memset(&buffer, 0, sizeof(buffer));
    (&buffer.b0)[0] = 0x12;

    if (libpadReceiveFeatureReport(source->kind, &buffer, 0x10) != 0)
        return 0x809200ff;

    memset(result, 0, 8);
    result[0] = buffer.rest[14];
    result[1] = buffer.rest[13];
    result[2] = buffer.rest[12];
    result[3] = buffer.rest[11];
    result[4] = buffer.rest[10];
    result[5] = buffer.rest[9];
    return 0;
}
}   // namespace ns_libpadGetHostBdAddr

// @f4 0x141b33f30
namespace ns_libpadGetPadBdAddr {
struct HidDeviceContext
{
    uint64_t unk00;
};

struct HidDeviceHandle
{
    uint64_t unk00;
    uint32_t handle;
};

HidDeviceHandle* getDeviceByHandle(HidDeviceContext* context, bool flag);
int32_t libpadReceiveFeatureReport(uint32_t handle, uint8_t* reportBuffer, uint32_t reportSize);

int32_t libpadGetPadBdAddr(HidDeviceContext* context, uint8_t* outAddress)
{
    HidDeviceHandle* device = getDeviceByHandle(context, true);
    if (device == 0)
    {
        return static_cast<int32_t>(0x80920007);
    }

    uint8_t report[64];
    memset(report, 0, sizeof(report));
    report[0] = 0x12;
    if (libpadReceiveFeatureReport(device->handle, report, 16) != 0)
    {
        return static_cast<int32_t>(0x809200ff);
    }

    memset(outAddress, 0, 8);
    outAddress[0] = report[6];
    outAddress[1] = report[5];
    outAddress[2] = report[4];
    outAddress[3] = report[3];
    outAddress[4] = report[2];
    outAddress[5] = report[1];
    return 0;
}
}   // namespace ns_libpadGetPadBdAddr

// @f4 0x141b341c0
namespace ns_libpadSetAudioOutPath {
struct PadDeviceSlot {
    uint64_t unk00;
    uint32_t deviceId;
};

struct PadCommandPacket {
    uint8_t command;
    uint8_t reserved;
    uint8_t param;
    uint8_t unk03;
    uint32_t unk04;
    uint64_t unk08, unk10, unk18, unk20, unk28, unk30, unk38;
};

PadDeviceSlot* getDeviceByHandle(uint32_t handle, bool requireOpen);
int libpadSendFeatureReport(uint32_t deviceId, const void* data, uint32_t size);

// src: reasoned name 0x141b341c0
uint32_t libpadSetAudioOutPath(uint32_t handle, uint32_t param) {
    PadDeviceSlot* slot = getDeviceByHandle(handle, true);
    if (!slot) {
        return 0x80920007u;
    }

    PadCommandPacket packet;
    uint64_t* head = (uint64_t*)&packet;
    *head = 0;
    packet.command = 0xe0;
    packet.reserved = 0;
    packet.param = static_cast<uint8_t>(param);
    packet.unk08 = 0;
    packet.unk10 = 0;
    packet.unk18 = 0;
    packet.unk20 = 0;
    packet.unk28 = 0;
    packet.unk30 = 0;
    packet.unk38 = 0;

    int res = libpadSendFeatureReport(slot->deviceId, &packet, 3);
    if (res != 0) {
        res = static_cast<int>(0x809200ffu);
    }
    return static_cast<uint32_t>(res);
}
}   // namespace ns_libpadSetAudioOutPath

// @f4 0x141b34260
namespace ns_libpadSetHostBdAddr {
// A paired device's address and its 128-bit key, as handed to libpadSetHostBdAddr.  src: reasoned name
struct DeviceKeyRecord
{
    uint8_t address[6];    // 00 (most significant byte first)
    uint64_t key[2];       // 08
};

// The open connection getDeviceByHandle returns.  src: reasoned name
struct DeviceConnection
{
    void* pOwner;          // 00
    uint32_t uiHandle;     // 08
};

struct DeviceManager;

DeviceConnection* getDeviceByHandle(DeviceManager* apManager, bool abOpen);
int libpadSendFeatureReport(uint32_t auiHandle, const uint8_t* apCommand, uint32_t auiSize);

// src: reasoned name (unbound): sends command 0x13 (address in reverse byte order, then the key); returns 0 or an
// HRESULT-style error (0x80920007 = no connection, 0x809200ff = the send failed).
int libpadSetHostBdAddr(DeviceManager* apManager, const DeviceKeyRecord* apRecord)
{
    DeviceConnection* pConnection = getDeviceByHandle(apManager, true);
    if (!pConnection)
        return 0x80920007;

    uint8_t command[64];
    memset(command, 0, sizeof(command));
    command[0] = 0x13;
    command[6] = apRecord->address[0];
    command[5] = apRecord->address[1];
    command[4] = apRecord->address[2];
    command[3] = apRecord->address[3];
    command[2] = apRecord->address[4];
    command[1] = apRecord->address[5];
    memcpy(&command[7], apRecord->key, sizeof(apRecord->key));
    int iResult = libpadSendFeatureReport(pConnection->uiHandle, command, 0x17);
    if (iResult)
        iResult = 0x809200ff;
    return iResult;
}
}   // namespace ns_libpadSetHostBdAddr

// @f4 0x141b34b50
namespace ns_libpadCreateDevice {
struct MotionCalibrationReport {
    short gyroBias[3];
    short gyroLimits[3][2];
    short referenceSpeed[2];
    short accelLimits[3][2];
};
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
extern int libpadGiantLock();
extern void libpadGiantUnlock();
extern void libpadCreateDevice_helper(MotionDevice*);
extern void InitializeFieldsCAnd0And8(unsigned char*);
extern int ApplyMotionCalibration(MotionDevice&, MotionCalibrationReport&);
extern void gbeInit(unsigned char*);
extern void gbeSetup(unsigned char*, short*);

// src: device table registration and motion calibration
int libpadCreateDevice(int padHandle, int version, const char*, const MotionDeviceInfo* info,
                  int connection, MotionCalibrationReport* report, unsigned char calibrate)
{
    if (libpadGiantLock())
        return 0x80010001;
    for (int index = 0; index < 4; ++index) {
        MotionDevice& device = libpadFreeHandle_data[index];
        if (device.active == NVAPI_ACTIVE && device.padHandle == padHandle) {
            device.version = version;
            device.connection = connection;
            libpadCreateDevice_helper(&device);
            libpadGiantUnlock();
            return 0;
        }
    }
    for (int index = 0; index < 4; ++index) {
        MotionDevice& device = libpadFreeHandle_data[index];
        if (!device.active) {
            Indicator indicator = device.indicator;
            unsigned char generation = device.generation;
            int portInfo = device.portInfo;
            int moveHandle = device.moveHandle;
            int userIndex = device.userIndex;
            memset(&device, 0, sizeof(device));
            device.padHandle = padHandle;
            device.version = version;
            memcpy_s(&device.info, sizeof(device.info), info, sizeof(*info));
            device.connection = connection;
            if (calibrate == 1) {
                InitializeFieldsCAnd0And8(device.filter);
                device.samples = 0;
                ApplyMotionCalibration(device, *report);
                gbeInit(device.tracker);
                short calibration[8] = {};
                calibration[0] = report->gyroBias[0];
                calibration[1] = report->gyroBias[1];
                calibration[2] = report->gyroBias[2];
                calibration[3] = report->gyroLimits[0][0];
                calibration[4] = report->gyroLimits[1][0];
                calibration[5] = report->gyroLimits[2][0];
                calibration[6] = report->referenceSpeed[0];
                calibration[7] = report->referenceSpeed[1];
                gbeSetup(device.tracker, calibration);
            }
            if (device.info.firmware >= 0x2250) {
                device.mode = 0x1186;
                device.timing = 0x3ae0780;
            } else {
                device.mode = 0x107c;
                device.timing = 0x2f20780;
            }
            device.inputChannel = 13;
            device.outputChannel = 13;
            device.indicator = indicator;
            device.portInfo = portInfo;
            device.userIndex = userIndex;
            device.generation = generation + 1;
            device.moveHandle = moveHandle;
            device.active = NVAPI_ACTIVE;
            libpadCreateDevice_helper(&device);
            libpadGiantUnlock();
            return 0;
        }
    }
    libpadGiantUnlock();
    return 0x8001002d;
}
}   // namespace ns_libpadCreateDevice

// @f4 0x141b351c0
namespace ns_libpadCreateDevice_helper {
void libpadSendOutputReport(uint32_t handle, const void* msg, uint32_t size);

struct MsgPacket {
    uint8_t f0;
    uint8_t f1;
    uint16_t f2;
    uint8_t f4;
    uint8_t f5;
    uint8_t data[26];
};

struct MsgStruct {
    uint8_t kind;
    uint8_t pad01[0x07];
    uint32_t handle;
    uint32_t flag;
    uint8_t pad10[0x23a0];
    uint8_t data[3];
};

// src: unknown
void libpadCreateDevice_helper(MsgStruct* self) {
    if (self->kind == 1) {
        MsgPacket pkt;
        memset(&pkt, 0, sizeof(pkt));
        pkt.f0 = 5;
        pkt.f1 = 1;
        pkt.f4 = 0;
        pkt.f5 = 0;
        libpadSendOutputReport(self->handle, &pkt, sizeof(pkt));
    }
    if (self->flag != 0 && self->kind == 1) {
        MsgPacket pkt;
        memset(&pkt, 0, sizeof(pkt));
        pkt.f0 = 5;
        pkt.f1 = 2;
        pkt.data[0] = self->data[0];
        pkt.data[1] = self->data[1];
        pkt.data[2] = self->data[2];
        libpadSendOutputReport(self->handle, &pkt, sizeof(pkt));
    }
}
}   // namespace ns_libpadCreateDevice_helper

// @f4 0x141b352b0
namespace ns_libpadSendOutputReport_caller {
// Sends a fixed output report to the pad when it is in state 1.


struct PadDevice
{
    uint8_t state;          // 0x00
    uint8_t reserved[7];    // 0x01
    int32_t padIndex;       // 0x08
};

int libpadSendOutputReport(int padIndex, unsigned char* report, unsigned short length);

void libpadSendOutputReport_caller(PadDevice* device)
{
    if (device->state == 1)
    {
        int padIndex = device->padIndex;
        unsigned char report[32] = {};
        report[0] = 5;
        report[2] = 3;
        libpadSendOutputReport(padIndex, report, sizeof(report));
    }
}
}   // namespace ns_libpadSendOutputReport_caller

// @f4 0x141b35350
namespace ns_libpadTerminateAllDevice {
// One slot of a HID device table (devices are written through HidD_* output reports) (4 slots of 0x23b8 bytes at libpadFreeHandle_data).
struct HidDeviceSlot
{
    unsigned char state;      // 00 1 = connected
    __declspec(align(8)) unsigned int deviceId;    // 08 id the output routine looks the device up by
    char data[0x23b8 - 0x0c];    // rest of the slot, not used here
};

extern HidDeviceSlot libpadFreeHandle_data[4];

// Writes an output report of the given length to the HID device with this id.
int libpadSendOutputReport(unsigned int deviceId, const unsigned char* report, unsigned short length);

// Sends report 5 / command 3 to every connected device of the table.
void libpadTerminateAllDevice()
{
    for (int i = 0; i < 4; ++i) {
        HidDeviceSlot* slot = &libpadFreeHandle_data[i];
        if (slot && slot->state == 1) {
            unsigned char report[32] = {};
            report[0] = 5;
            report[2] = 3;
            libpadSendOutputReport(slot->deviceId, report, sizeof(report));
        }
    }
}
}   // namespace ns_libpadTerminateAllDevice

// @f4 0x141b353e0
namespace ns_libpadFreeHandle_helper {
struct TargetRecord
{
    bool flag;
    unsigned char pad01[7];
    int code;
    unsigned char pad0c[4];
};

struct LocalPayload
{
    unsigned char bytes[0x20];
};

void libpadSendOutputReport(int code, const LocalPayload* payload, unsigned int size);

// src: PC_PDB_2019 0x141b353e0
void libpadFreeHandle_helper(const TargetRecord* record)
{
    if (!record)
        return;

    if (record->flag == true)
    {
        LocalPayload payload = {};
        payload.bytes[0] = 5;
        payload.bytes[2] = 3;
        libpadSendOutputReport(record->code, &payload, 0x20);
    }
}
}   // namespace ns_libpadFreeHandle_helper

// @f4 0x141b35a90
struct Vec2 {
    float x, y;
};

struct PacketSource {
    unsigned int header0, header1, header2, header3, header4;
    unsigned short reserved14;
    unsigned short frame;
    unsigned char mode;
    unsigned char reserved19;
    short posX, posY, posZ;
    short rotA, rotB, rotC;
};

struct PacketSink {
    unsigned int header[20];
    unsigned short frame;
    unsigned short reserved52;
    float posX, posY, posZ, rotA, rotB, rotC;
    unsigned char mode;
    unsigned char reserved6d[3];
    Vec2 extraXY;
    float extraZ, extraW;
};

struct PositionCodec {
    unsigned int header[18];
    unsigned int flags;
    unsigned int reserved4C;
    float baseX, baseY, baseZ;
    float scaleX, scaleY, scaleZ;
    float baseA, baseB, baseC;
    float scaleA, scaleB, scaleC;
    unsigned int reserved80;
    unsigned int table[37];
    float resetX, resetY, resetZ, resetW;
    unsigned int resetCount;
};

int gbeUpdate(void* table, unsigned short a, unsigned short b, unsigned short c, float* out1, float* out2);

// libpadUpdateMotion
void libpadUpdateMotion(PositionCodec* codec, PacketSink* sink, const PacketSource* src)
{
    bool ready = codec->resetCount >= 10;
    if ((codec->flags & 1) && ready) {
        float result[4];
        float extra[4];
        if (gbeUpdate(codec->table, src->posX, src->posY, src->posZ, result, extra)) {
            codec->baseX = result[0];
            codec->baseY = result[1];
            codec->baseZ = result[2];
        }
    }
    sink->frame = src->frame;
    sink->mode = src->mode;
    if (ready) {
        float rotA = ((float)src->rotA - codec->baseA) * codec->scaleA;
        float rotB = ((float)src->rotB - codec->baseB) * codec->scaleB;
        float rotC = ((float)src->rotC - codec->baseC) * codec->scaleC;
        float posX = ((float)src->posX - codec->baseX) * codec->scaleX;
        float posY = ((float)src->posY - codec->baseY) * codec->scaleY;
        float posZ = ((float)src->posZ - codec->baseZ) * codec->scaleZ;
        sink->rotA = rotA;
        sink->rotB = rotB;
        sink->rotC = rotC;
        sink->posX = posX;
        sink->posY = posY;
        sink->posZ = posZ;
    } else {
        sink->rotB = 1.0f;
        sink->rotC = 0.0f;
        sink->posX = 0.0f;
        sink->posY = 0.0f;
        sink->posZ = 0.0f;
        sink->rotA = 0.0f;
        codec->resetX = 0.0f;
        codec->resetY = 0.0f;
        codec->resetZ = 0.0f;
        codec->resetW = 1.0f;
        Vec2& xy = sink->extraXY;
        xy.x = 0.0f;
        xy.y = 0.0f;
        sink->extraZ = 0.0f;
        sink->extraW = 1.0f;
        codec->resetCount++;
    }
}

// @f4 0x141b37a90
namespace ns_libpadDisconnect {
char HidD_GetPreparsedData_2(void* deviceHandle, void** preparsedData);
int HidP_GetCaps_2(void* preparsedData, void* capabilities);
void HidD_FreePreparsedData_2(void* preparsedData);
char HidD_SetFeature_2(void* deviceHandle, void* report, int reportSize);
void memset_2(void* destination, int value, size_t count);
extern "C" __declspec(dllimport) unsigned long __stdcall GetLastError();

extern void (*std_Alloc_destroy_Fn_data)(void*);
extern void* (*libpadDisconnect_data_3)(size_t);

struct PadEntry
{
    void* device;
    int index;
    uint8_t reserved00c[4];
    void* handle;
    uint8_t reserved018[0x10];
    uint8_t disconnectFlag;
    uint8_t reserved029[0x1bf];
};

extern PadEntry libpadDisconnect_data[];
extern PadEntry libpadDisconnect_data_2;

// src: PDB 1.10.155
int _libpadDisconnect(int index)
{
    PadEntry* entries = libpadDisconnect_data;
    PadEntry* entry = entries;
    void* handle;
    bool foundHandle = false;
    do
    {
        if (entry->device && entry->index == index)
        {
            handle = entry->handle;
            foundHandle = true;
            break;
        }
        ++entry;
    } while ((__int64)entry < (__int64)&libpadDisconnect_data_2);
    if (!foundHandle)
        handle = nullptr;

    PadEntry* foundScanEntry;
    bool foundScan = false;
    do
    {
        if (entries->device && entries->index == index)
        {
            foundScanEntry = entries;
            foundScan = true;
            break;
        }
        ++entries;
    } while ((__int64)entries < (__int64)&libpadDisconnect_data_2);
    unsigned char reportByte = foundScan && foundScanEntry->disconnectFlag ? 0xe2 : 0x14;

    if (handle)
    {
        void* preparsedData;
        if (!HidD_GetPreparsedData_2(handle, &preparsedData))
            return 0x8001002b;

        uint8_t capabilities[0x40];
        memset(capabilities, 0, sizeof(capabilities));
        if (HidP_GetCaps_2(preparsedData, capabilities) != 0x110000)
        {
            HidD_FreePreparsedData_2(preparsedData);
            return 0x8001002b;
        }

        unsigned int reportSize = *(unsigned short*)(capabilities + 8);
        if (reportSize >= 0x11)
        {
            size_t featureSize = reportSize;
            uint8_t* buffer = libpadDisconnect_data_3 ? (uint8_t*)libpadDisconnect_data_3((unsigned int)featureSize) : (uint8_t*)malloc(featureSize);
            if (buffer)
            {
                memset_2(buffer, 0, featureSize);
                buffer[0] = reportByte;
                buffer[1] = 2;

                if (HidD_SetFeature_2(handle, buffer, 0x11))
                {
                    if (std_Alloc_destroy_Fn_data)
                        std_Alloc_destroy_Fn_data(buffer);
                    else
                        free(buffer);
                    HidD_FreePreparsedData_2(preparsedData);
                    return 0;
                }

                if (std_Alloc_destroy_Fn_data)
                    std_Alloc_destroy_Fn_data(buffer);
                else
                    free(buffer);
                GetLastError();
                HidD_FreePreparsedData_2(preparsedData);
                return 0x8001002b;
            }
            HidD_FreePreparsedData_2(preparsedData);
            return 0x80010004;
        }
        HidD_FreePreparsedData_2(preparsedData);
        return 0x80010028;
    }
    return 0x8001002d;
}
}   // namespace ns_libpadDisconnect

// @f4 0x141b37e50
namespace ns_libpadReceiveFeatureReport {
struct PadDevice {
  void *interfaceData;
  int id;
  void *handle;
  char deviceInfo[0x1d0];
};

struct PreparsedData;
struct HidCaps {
  unsigned short usage, usagePage;
  unsigned short inputReportLength, outputReportLength, featureReportLength;
  unsigned short reserved[17];
  unsigned short linkCollectionNodes, inputButtonCaps, inputValueCaps, inputDataIndices;
  unsigned short outputButtonCaps, outputValueCaps, outputDataIndices;
  unsigned short featureButtonCaps, featureValueCaps, featureDataIndices;
};

extern PadDevice libpadDisconnect_data[8];
extern void *(*libpadDisconnect_data_3)(size_t);
extern void (*std_Alloc_destroy_Fn_data)(void *);
extern "C" unsigned char HidD_GetPreparsedData(void *, PreparsedData **);
extern "C" unsigned char HidD_FreePreparsedData(PreparsedData *);
extern "C" long HidP_GetCaps(PreparsedData *, HidCaps *);
extern "C" unsigned char HidD_GetFeature(void *, void *, unsigned long);
extern "C" __declspec(dllimport) unsigned long __stdcall GetLastError();
// hasCrcErrorOnBtHid returns the error flag in the low byte.
extern bool hasCrcErrorOnBtHid(unsigned char reportID, const void *report, unsigned length);

enum ReportStatus {
  reportOk = 0,
  invalidDevice = int(0x8001002d),
  reportFailed = int(0x8001002b),
  lengthExceeded = int(0x80010028),
  insufficientMemory = int(0x80010004)
};

// src: PDB 1.10.155
int _libpadReceiveFeatureReport(int deviceID, unsigned char *report, unsigned short length) {
  void *handle = 0;
  for (int i = 0; i < 8; ++i) {
    const PadDevice& device = libpadDisconnect_data[i];
    if (device.interfaceData && device.id == deviceID) {
      handle = device.handle;
      break;
    }
  }

  int status;
  if (handle) {
    PreparsedData *data;
    if (HidD_GetPreparsedData(handle, &data)) {
      HidCaps caps;
      memset(&caps, 0, sizeof(caps));
      if (HidP_GetCaps(data, &caps) != 0x110000) {
        HidD_FreePreparsedData(data);
        return reportFailed;
      }
      const unsigned featureLength = caps.featureReportLength;
      const size_t reportLength = featureLength;
      const unsigned long requested = length;
      if (featureLength >= requested) {
        void *buffer = libpadDisconnect_data_3 ? libpadDisconnect_data_3(reportLength) : malloc(reportLength);
        if (buffer) {
          bool checkCrc;
          if (featureLength > 64u)
            checkCrc = true;
          else
            checkCrc = false;

          memset(buffer, 0, reportLength);
          memcpy(buffer, report, length);
          status = HidD_GetFeature(handle, buffer, requested) ? reportOk : reportFailed;
          GetLastError();
          if (!status) {
            if (checkCrc && hasCrcErrorOnBtHid(0xa3, buffer, requested))
              status = reportFailed;
            else {
              memset(report, 0, length);
              memcpy(report, buffer, length);
            }
          }
          if (std_Alloc_destroy_Fn_data)
            std_Alloc_destroy_Fn_data(buffer);
          else
            free(buffer);
        } else {
          status = insufficientMemory;
        }
      } else {
        status = lengthExceeded;
      }
      HidD_FreePreparsedData(data);
    } else {
      status = reportFailed;
    }
  } else {
    status = invalidDevice;
  }
  return status;
}
}   // namespace ns_libpadReceiveFeatureReport

// @f4 0x141b38280
namespace ns_libpadSendOutputReport {
extern uint8_t libpadDisconnect_data[];
extern uint8_t libpadDisconnect_data_2[];
extern void (*std_Alloc_destroy_Fn_data)(void*);
extern void* (*libpadDisconnect_data_3)(size_t);

extern "C" unsigned char HidD_GetPreparsedData(void* apDeviceObject, void** appPreparsedData);
extern "C" int32_t HidP_GetCaps(void* apPreparsedData, void* apCapabilities);
extern "C" unsigned char HidD_FreePreparsedData(void* apPreparsedData);
extern "C" __declspec(dllimport) int WriteFile(
    void* apFile,
    const void* apBuffer,
    unsigned long aulNumberOfBytesToWrite,
    unsigned long* apNumberOfBytesWritten,
    void* apOverlapped);
extern "C" uint32_t getCrc32OnBtHid(uint8_t aucHeader, uint8_t* apBuffer, uint32_t auiSize);

static inline void* padAlloc(size_t n)
{
    if (libpadDisconnect_data_3) return libpadDisconnect_data_3(n);
    return malloc(n);
}
static inline void padFree(void* p)
{
    if (std_Alloc_destroy_Fn_data) std_Alloc_destroy_Fn_data(p);
    else free(p);
}

struct ScePadHidDevice
{
    void* pInterface;
    uint32_t uiHandle;
    void* pDeviceHandle;
    uint8_t aDeviceState[0x1D0];
};

struct SceHidCaps
{
    uint16_t usUsage;
    uint16_t usUsagePage;
    uint16_t usInputReportByteLength;
    uint16_t usOutputReportByteLength;
    uint16_t usFeatureReportByteLength;
    uint8_t aReserved[54];
};

// src: reasoned name (Sony libScePad Windows HID output report sender, 0x141b38280)
uint32_t scePadSendHidOutputReport(int32_t aiHandle, const uint8_t* apData, uint16_t ausLength)
{
    uint32_t uiStatus;
    uint16_t usResultLength;
    void* pPreparsedData;

    ScePadHidDevice* pDevice = reinterpret_cast<ScePadHidDevice*>(libpadDisconnect_data);
    ScePadHidDevice* const pDevicesEnd = reinterpret_cast<ScePadHidDevice*>(libpadDisconnect_data_2);
    for (;;)
    {
        if (pDevice->pInterface && pDevice->uiHandle == static_cast<uint32_t>(aiHandle))
        {
            break;
        }
        ++pDevice;
        if (reinterpret_cast<intptr_t>(pDevice) >= reinterpret_cast<intptr_t>(pDevicesEnd))
        {
            uiStatus = 0x8001002Du;
            goto finish;
        }
    }

    void* pDeviceHandle = pDevice->pDeviceHandle;
    if (!pDeviceHandle)
    {
        uiStatus = 0x8001002Du;
        goto finish;
    }

    if (HidD_GetPreparsedData(pDeviceHandle, &pPreparsedData))
    {
        SceHidCaps kCaps;
        memset(&kCaps, 0, sizeof(kCaps));
        if (HidP_GetCaps(pPreparsedData, &kCaps) != 0x110000)
        {
            HidD_FreePreparsedData(pPreparsedData);
            return 0x8001002Bu;
        }

        uint32_t uiReportLength = kCaps.usOutputReportByteLength;
        usResultLength = ausLength;
        unsigned long ulBytesWritten = 0x4Eu;
        if (uiReportLength >= ausLength)
        {
            uint8_t* pBuffer = static_cast<uint8_t*>(padAlloc(uiReportLength));
            if (pBuffer)
            {
                bool bBluetooth;
                if (uiReportLength > 0x20u) { bBluetooth = true; } else { bBluetooth = false; }
                memset(pBuffer, 0, uiReportLength);
                if (bBluetooth)
                {
                    if (uiReportLength < ulBytesWritten)
                    {
                        HidD_FreePreparsedData(pPreparsedData);
                        return 0x8001002Bu;
                    }
                    pBuffer[0] = 0x11u;
                    pBuffer[1] = 0xC0u;
                    pBuffer[2] = 0x00u;
                    memcpy(pBuffer + 3, apData + 1, static_cast<int32_t>(ausLength) - 1);
                    uint32_t uiCrc = getCrc32OnBtHid(0xA2u, pBuffer, ulBytesWritten);
                    uint32_t uiCrcOffset = ulBytesWritten - 4u;
                    *reinterpret_cast<uint32_t*>(pBuffer + uiCrcOffset) = uiCrc;
                }
                else
                {
                    memcpy(pBuffer, apData, ausLength);
                    pBuffer[0] = 0x05u;
                }

                uiStatus = WriteFile(pDeviceHandle, pBuffer, uiReportLength, &ulBytesWritten, 0)
                    ? 0u
                    : 0x8001002Bu;

                padFree(pBuffer);
            }
            else
            {
                uiStatus = 0x80010004u;
            }
        }
        else
        {
            uiStatus = 0x80010028u;
        }

        HidD_FreePreparsedData(pPreparsedData);
    }
    else
    {
        uiStatus = 0x8001002Bu;
    }

finish:
    return uiStatus ? uiStatus : usResultLength;
}
}   // namespace ns_libpadSendOutputReport
