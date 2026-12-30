// Functions of gamebryo/corelibs/nisystem/NiMemoryDefines in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdlib.h>
#include <string.h>
#include <windows.h>
#include <setupapi.h>
#include <hidsdi.h>
#include <process.h>
#include <wchar.h>
#include <utility>
#include <string>

// @f4 0x141b38bd0
namespace ns_StartAddress_helper_4 {
struct PreparsedData;
struct HidCaps {
  unsigned short usage, usagePage;
  unsigned short inputReportLength, outputReportLength, featureReportLength;
  unsigned short reserved[17];
  unsigned short linkCollectionNodes, inputButtonCaps, inputValueCaps, inputDataIndices;
  unsigned short outputButtonCaps, outputValueCaps, outputDataIndices;
  unsigned short featureButtonCaps, featureValueCaps, featureDataIndices;
};
struct HidButtonCaps {
  unsigned char descriptor[72];
};
struct HidValueCaps {
  unsigned short usagePage;
  unsigned char reportID, isAlias;
  unsigned short bitField, linkCollection, linkUsage, linkUsagePage;
  unsigned char isRange, isStringRange, isDesignatorRange, isAbsolute, hasNull, reserved;
  unsigned short bitSize, reportCount, reserved2[5];
  unsigned unitsExp, units;
  int logicalMin, logicalMax, physicalMin, physicalMax;
  unsigned short usage, reportIndices[7];
};
struct MotionDeviceInfo {
  unsigned char identification[0x22];
  unsigned short firmware;
  unsigned char capabilities[12];
};
// Registration copies the numeric handle and report metadata into a device slot.
struct PadDescription {
  uintptr_t path;
  int id;
  uintptr_t handle, thread;
  unsigned short group, padIndex;
  int protocolVersion;
  unsigned char wireless, reportInfo[6], flags;
  char manufacturer[129], product[129], serial[129];
  MotionDeviceInfo info;
};
struct ControllerDevice {
  wchar_t *path;
  int id;
  void *handle, *thread;
  unsigned short group, padIndex;
  int protocolVersion;
  unsigned char wireless, reportInfo[6], flags;
  char manufacturer[129], product[129], serial[129];
  MotionDeviceInfo info;
};
struct CalibrationData {
  short gyroBias[3], gyroLimits[3][2], referenceSpeed[2], accelLimits[3][2];
  short reserved;
};
struct ControllerSample {
  unsigned __int64 timestamp;
  unsigned char group, index;
  unsigned flags;
  unsigned char parameters[6];
  unsigned short firstValue;
  unsigned char mode;
  unsigned short values[6];
  unsigned char reserved, rangeA, rangeB;
  unsigned short limits[4];
};
extern void *(*libpadDisconnect_data_3)(size_t);
extern void (*std_Alloc_destroy_Fn_data)(void *);
extern unsigned char StartAddress_data;
extern unsigned uPeriod;
extern void *libpadDisconnect_data_2[8];
extern "C" unsigned char HidD_GetPreparsedData(void *, PreparsedData **);
extern "C" unsigned char HidD_FreePreparsedData(PreparsedData *);
extern "C" unsigned char HidD_GetFeature(void *, void *, unsigned long);
extern "C" long HidP_GetCaps(PreparsedData *, HidCaps *);
extern "C" long HidP_GetButtonCaps(int, HidButtonCaps *, unsigned short *, PreparsedData *);
extern "C" long HidP_GetValueCaps(int, HidValueCaps *, unsigned short *, PreparsedData *);
extern "C" {
__declspec(dllimport) void *GetCurrentThread();
__declspec(dllimport) int SetThreadPriority(void *, int);
__declspec(dllimport) unsigned long GetLastError();
__declspec(dllimport) int ReadFile(void *, void *, unsigned long, unsigned long *, void *);
__declspec(dllimport) unsigned timeBeginPeriod(unsigned);
__declspec(dllimport) unsigned timeEndPeriod(unsigned);
__declspec(dllimport) void Sleep(unsigned long);
__declspec(dllimport) int TerminateThread(void *, unsigned);
__declspec(dllimport) void _endthread();
}
extern void StartAddress_helper_16(ControllerDevice *, const unsigned char *);
extern int libpadDisconnect(unsigned);
extern void StartAddress_helper_15(CalibrationData *, const unsigned char *, bool);
extern int libpadCreateDevice(int, int, const char *, const MotionDeviceInfo *, int,
                         CalibrationData *, unsigned char);
extern int jediIsInitialized();
extern unsigned __int64 libpadGetSystemTime();
extern void StartAddress_helper_14(ControllerDevice *, const unsigned char *, unsigned, bool,
                          ControllerSample *);
extern void libpadAppendReceiveData(unsigned, const ControllerSample *);
extern void libpadDeleteDevice(unsigned);
extern int libpadDeviceLock();
extern void libpadDeviceUnlock();

static inline void *Allocate(size_t size) {
  return libpadDisconnect_data_3 ? libpadDisconnect_data_3(size) : malloc(size);
}
static inline void FreeIfAllocated(void *buffer, void (*&release)(void *)) {
  if (buffer) {
    if (release) {
      release(buffer);
      release = std_Alloc_destroy_Fn_data;
    } else {
      free(buffer);
    }
  }
}
static inline bool HasFeature(const HidValueCaps *features, int count, unsigned short page,
                              unsigned short usage, unsigned short length, int reportID) {
  for (ptrdiff_t i = 0; i < count; ++i) {
    const HidValueCaps &f = features[i];
    if (f.usagePage == page && f.usage == usage && f.reportCount == length &&
        (reportID < 0 || f.reportID == reportID))
      return true;
  }
  return false;
}

struct PendingPad {
  bool active;
  int id;
};
extern PendingPad StartAddress_data_5[4];
extern "C" unsigned char HidD_SetFeature(void *, void *, unsigned long);
extern void StartAddress_helper_18(ControllerDevice *);
extern void StartAddress_helper_3(ControllerDevice *);
extern unsigned short get2BytesLe(const unsigned char *);
extern bool isJedi(unsigned short, unsigned short, int);
extern ControllerDevice *StartAddress_helper_10(const unsigned char *, unsigned char);
extern ControllerDevice *StartAddress_helper_5(const PadDescription *, wchar_t *, unsigned char);
extern int StartAddress_helper_8(ControllerDevice *);

static __forceinline void ClearPendingPad(int id) {
  for (ptrdiff_t i = 0; i < 4; ++i) {
    PendingPad &slot = StartAddress_data_5[i];
    if (slot.id == id) {
      slot.id = 0;
      slot.active = false;
      break;
    }
  }
}

static __forceinline void WaitForReport() {
  timeBeginPeriod(uPeriod);
  Sleep(2);
  timeEndPeriod(uPeriod);
}

void StartAddress_helper_4(ControllerDevice *device) {
  SetThreadPriority(GetCurrentThread(), 15);
  void *thread = device->thread;
  ControllerDevice *pad = 0;
  bool connected = false;
  bool waitingForDisconnect = false;
  bool pending = true;
  PreparsedData *data;
  if (HidD_GetPreparsedData(device->handle, &data)) {
    HidCaps caps;
    memset(&caps, 0, sizeof(caps));
    HidP_GetCaps(data, &caps);
    unsigned short buttonCount = caps.inputButtonCaps;
    HidButtonCaps *buttons =
        static_cast<HidButtonCaps *>(Allocate(buttonCount * sizeof(HidButtonCaps)));
    if (buttons)
      HidP_GetButtonCaps(0, buttons, &buttonCount, data);
    unsigned short valueCount = caps.inputValueCaps;
    HidValueCaps *values =
        static_cast<HidValueCaps *>(Allocate(valueCount * sizeof(HidValueCaps)));
    if (values)
      HidP_GetValueCaps(0, values, &valueCount, data);
    unsigned short featureCount = caps.featureValueCaps;
    HidValueCaps *features =
        static_cast<HidValueCaps *>(Allocate(featureCount * sizeof(HidValueCaps)));
    if (features)
      HidP_GetValueCaps(2, features, &featureCount, data);
    unsigned long inputLength = caps.inputReportLength;
    unsigned char *input = static_cast<unsigned char *>(Allocate(inputLength));
    unsigned long featureLength = caps.featureReportLength;
    size_t featureSize = featureLength;
    unsigned char *feature = static_cast<unsigned char *>(Allocate(featureSize));
    void (*release)(void *);
    if (inputLength >= 64 && featureLength >= 49) {
      if (!input || !feature) {
        release = std_Alloc_destroy_Fn_data;
        // Neither report buffer is released on this path.
        goto freeDescriptors;
      }
      bool firmware = HasFeature(features, featureCount, 0xff80, 0x43, 48, 0xa3);
      bool calibration = HasFeature(features, featureCount, 0xff00, 0x24, 36, 2);
      bool adapter = HasFeature(features, featureCount, 0xff80, 0x57, 48, 0xe1);
      bool pairing = HasFeature(features, featureCount, 0xff02, 0x21, 15, 0x12);
      bool identity = HasFeature(features, featureCount, 0xff80, 0x57, 4, 0xe3);
      bool control = HasFeature(features, featureCount, 0xff80, 0x57, 16, -1);
      if (firmware && calibration && pairing && adapter && control && identity) {
        memset(feature, 0, featureSize);
        feature[0] = 0xe1;
        if (HidD_GetFeature(device->handle, feature, 49)) {
          if (!libpadDeviceLock()) {
            StartAddress_helper_16(device, feature);
            libpadDeviceUnlock();
          }
          while (jediIsInitialized() && StartAddress_data) {
            if (!ReadFile(device->handle, input, inputLength, &inputLength, 0))
              break;
            unsigned char status = input[31];
            if (waitingForDisconnect) {
              if (!(status & 4)) {
                timeBeginPeriod(uPeriod);
                // The waiting path joins the delay after starting the timer period.
                goto sleep;
              }
              waitingForDisconnect = false;
              WaitForReport();
              continue;
            } else {
              if (connected) {
                if (status & 4) {
                  if (pad->flags) {
                    StartAddress_helper_18(pad);
                  } else if (!libpadDeviceLock()) {
                    if (pad->wireless) {
                      libpadDeleteDevice(pad->id);
                      StartAddress_helper_3(pad);
                    }
                    libpadDeviceUnlock();
                  }
                  pad = 0;
                  // Both detach paths clear the connection before the pending check.
                  goto disconnected;
                } else {
                  ControllerSample sample;
                  memset(&sample, 0, sizeof(sample));
                  sample.timestamp = libpadGetSystemTime();
                  sample.group = 0;
                  StartAddress_helper_14(pad, input, inputLength > 78 ? 78 : inputLength, false,
                                &sample);
                  libpadAppendReceiveData(pad->id, &sample);
                }
              } else if (!(status & 4)) {
                PadDescription description;
                memset(&description, 0, sizeof(description));
                memset(feature, 0, featureSize);
                feature[0] = 0xe3;
                if (!HidD_GetFeature(device->handle, feature, 5)) {
                  GetLastError();
                  break;
                }
                unsigned short group = get2BytesLe(feature + 1);
                description.group = group;
                description.padIndex = get2BytesLe(feature + 3);
                description.protocolVersion = device->protocolVersion;
                description.wireless = 1;
                description.flags = 0;
                if (!isJedi(group, description.padIndex, description.protocolVersion)) {
                  connected = false;
                  break;
                }
                memset(feature, 0, featureSize);
                feature[0] = 0x12;
                if (!HidD_GetFeature(device->handle, feature, 16)) {
                  GetLastError();
                  break;
                }
                for (int i = 0; i < 6; ++i) {
                  description.reportInfo[i] = feature[6 - i];
                  device->reportInfo[i] = feature[15 - i];
                }
                memcpy(description.manufacturer, device->manufacturer,
                       sizeof(description.manufacturer));
                memcpy(description.product, device->product, sizeof(description.product));
                memcpy(description.serial, device->serial, sizeof(description.serial));
                description.handle = reinterpret_cast<uintptr_t>(device->handle);
                pad = StartAddress_helper_10(description.reportInfo, 6);
                if (pad) {
                  memset(feature, 0, featureSize);
                  feature[0] = 0xe2;
                  feature[1] = 2;
                  if (!HidD_SetFeature(device->handle, feature, 17)) {
                    GetLastError();
                    break;
                  }
                  waitingForDisconnect = true;
                } else {
                  pad = StartAddress_helper_5(&description, device->path, 1);
                  if (pad) {
                    connected = true;
                    memset(feature, 0, featureSize);
                    feature[0] = 0xa3;
                    if (!HidD_GetFeature(device->handle, feature, 49)) {
                      GetLastError();
                      break;
                    }
                    if (!libpadDeviceLock()) {
                      StartAddress_helper_16(pad, feature);
                      libpadDeviceUnlock();
                    }
                    if (pad->info.firmware < 0x3100) {
                      libpadDisconnect(pad->id);
                      waitingForDisconnect = true;
                      // Old firmware skips the pending slot update for this report.
                      WaitForReport();
                      continue;
                    }
                    CalibrationData report;
                    memset(&report, 0, sizeof(report));
                    memset(feature, 0, featureSize);
                    feature[0] = 2;
                    if (!HidD_GetFeature(device->handle, feature, 37)) {
                      GetLastError();
                      break;
                    }
                    StartAddress_helper_15(&report, feature, true);
                    if (libpadCreateDevice(pad->id, pad->protocolVersion, pad->serial, &pad->info, 0,
                                      &report, calibration) < 0)
                      break;
                  } else {
                    memset(feature, 0, featureSize);
                    feature[0] = 0xe2;
                    feature[1] = 2;
                    if (!HidD_SetFeature(device->handle, feature, 17)) {
                      GetLastError();
                      break;
                    }
                    waitingForDisconnect = true;
                  disconnected:
                    connected = false;
                  }
                }
              }
              if (pending) {
                ClearPendingPad(device->id);
                pending = false;
              }
            }
            timeBeginPeriod(uPeriod);
          sleep:
            Sleep(2);
            timeEndPeriod(uPeriod);
          }
        } else {
          GetLastError();
        }
      }
    }
    if (pending)
      ClearPendingPad(device->id);
    release = std_Alloc_destroy_Fn_data;
    FreeIfAllocated(input, release);
    FreeIfAllocated(feature, release);
  freeDescriptors:
    FreeIfAllocated(buttons, release);
    FreeIfAllocated(values, release);
    FreeIfAllocated(features, release);
    HidD_FreePreparsedData(data);
    if (connected) {
      if (pad->flags)
        StartAddress_helper_18(pad);
      else {
        if (pad->wireless)
          libpadDeleteDevice(pad->id);
        StartAddress_helper_8(pad);
      }
    }
  }
  StartAddress_helper_8(device);
  if (!StartAddress_data)
    TerminateThread(thread, 0);
  else {
    for (ptrdiff_t i = 0; i < 8; ++i) {
      void **slot = &libpadDisconnect_data_2[i];
      if (*slot == thread) {
        *slot = 0;
        break;
      }
    }
  }
  _endthread();
}
}   // namespace ns_StartAddress_helper_4

// @f4 0x141b3a070
namespace ns_StartAddress_helper_9 {
struct PreparsedData;
struct HidCaps {
  unsigned short usage, usagePage;
  unsigned short inputReportLength, outputReportLength, featureReportLength;
  unsigned short reserved[17];
  unsigned short linkCollectionNodes, inputButtonCaps, inputValueCaps, inputDataIndices;
  unsigned short outputButtonCaps, outputValueCaps, outputDataIndices;
  unsigned short featureButtonCaps, featureValueCaps, featureDataIndices;
};
struct HidButtonCaps {
  unsigned char descriptor[72];
};
struct HidValueCaps {
  unsigned short usagePage;
  unsigned char reportID, isAlias;
  unsigned short bitField, linkCollection, linkUsage, linkUsagePage;
  unsigned char isRange, isStringRange, isDesignatorRange, isAbsolute, hasNull, reserved;
  unsigned short bitSize, reportCount, reserved2[5];
  unsigned unitsExp, units;
  int logicalMin, logicalMax, physicalMin, physicalMax;
  unsigned short usage, reportIndices[7];
};
struct MotionDeviceInfo {
  unsigned char identification[0x22];
  unsigned short firmware;
  unsigned char capabilities[12];
};
struct ControllerDevice {
  wchar_t *path;
  int id;
  void *handle, *thread;
  unsigned short group, padIndex;
  int protocolVersion;
  unsigned char wireless, reportInfo[6], flags;
  char manufacturer[129], product[129], serial[129];
  MotionDeviceInfo info;
};
struct CalibrationData {
  short gyroBias[3], gyroLimits[3][2], referenceSpeed[2], accelLimits[3][2];
  short reserved;
};
struct ControllerSample {
  unsigned __int64 timestamp;
  unsigned char group, index;
  unsigned flags;
  unsigned char parameters[6];
  unsigned short firstValue;
  unsigned char mode;
  unsigned short values[6];
  unsigned char reserved, rangeA, rangeB;
  unsigned short limits[4];
};
extern void *(*libpadDisconnect_data_3)(size_t);
extern void (*std_Alloc_destroy_Fn_data)(void *);
extern unsigned char StartAddress_data;
extern unsigned uPeriod;
extern void *libpadDisconnect_data_2[8];
extern "C" unsigned char HidD_GetPreparsedData(void *, PreparsedData **);
extern "C" unsigned char HidD_FreePreparsedData(PreparsedData *);
extern "C" unsigned char HidD_GetFeature(void *, void *, unsigned long);
extern "C" long HidP_GetCaps(PreparsedData *, HidCaps *);
extern "C" long HidP_GetButtonCaps(int, HidButtonCaps *, unsigned short *, PreparsedData *);
extern "C" long HidP_GetValueCaps(int, HidValueCaps *, unsigned short *, PreparsedData *);
extern "C" {
__declspec(dllimport) void *GetCurrentThread();
__declspec(dllimport) int SetThreadPriority(void *, int);
__declspec(dllimport) unsigned long GetLastError();
__declspec(dllimport) int ReadFile(void *, void *, unsigned long, unsigned long *, void *);
__declspec(dllimport) unsigned timeBeginPeriod(unsigned);
__declspec(dllimport) unsigned timeEndPeriod(unsigned);
__declspec(dllimport) void Sleep(unsigned long);
__declspec(dllimport) int CloseHandle(void *);
__declspec(dllimport) int TerminateThread(void *, unsigned);
__declspec(dllimport) void _endthread();
}
extern void StartAddress_helper_16(ControllerDevice *, const unsigned char *);
extern int libpadDisconnect(unsigned);
extern void StartAddress_helper_15(CalibrationData *, const unsigned char *, bool);
extern int libpadCreateDevice(int, int, const char *, const MotionDeviceInfo *, int, CalibrationData *,
                         unsigned char);
extern int jediIsInitialized();
extern unsigned __int64 libpadGetSystemTime();
extern void StartAddress_helper_14(ControllerDevice *, const unsigned char *, unsigned, bool, ControllerSample *);
extern void libpadAppendReceiveData(unsigned, const ControllerSample *);
extern void libpadDeleteDevice(unsigned);
extern int libpadDeviceLock();
extern void libpadDeviceUnlock();

static inline void *Allocate(size_t size) {
  return libpadDisconnect_data_3 ? libpadDisconnect_data_3(size) : malloc(size);
}
static inline void Free(void *buffer) {
  if (std_Alloc_destroy_Fn_data)
    std_Alloc_destroy_Fn_data(buffer);
  else
    free(buffer);
}
static inline void FreeIfAllocated(void *buffer, void (*&release)(void *)) {
  if (!buffer)
    return;
  if (release) {
    release(buffer);
    release = std_Alloc_destroy_Fn_data;
  } else {
    free(buffer);
  }
}
static inline bool HasFeature(const HidValueCaps *features, int count, unsigned short page,
                              unsigned short usage, unsigned short length, int reportID) {
  for (ptrdiff_t i = 0; i < count; ++i) {
    const HidValueCaps &f = features[i];
    if (f.usagePage == page && f.usage == usage && f.reportCount == length &&
        (reportID < 0 || f.reportID == reportID))
      return true;
  }
  return false;
}

// Only input reports use a variable transfer length. Feature reads use fixed sizes.
struct ReportState {
  unsigned long transferLength;
  unsigned short descriptorCount;
};

struct ControllerReports {
  ReportState feature;
  ReportState input;
  unsigned short inputValueCount;
  PreparsedData *data;
};

void StartAddress_helper_9(ControllerDevice *device) {
  SetThreadPriority(GetCurrentThread(), 15);
  void *thread = device->thread;
  ControllerReports reports;
  if (HidD_GetPreparsedData(device->handle, &reports.data)) {
    HidCaps caps;
    memset(&caps, 0, sizeof(caps));
    HidP_GetCaps(reports.data, &caps);

    unsigned short &buttonCount = reports.input.descriptorCount;
    buttonCount = caps.inputButtonCaps;
    HidButtonCaps *buttons =
        static_cast<HidButtonCaps *>(Allocate(buttonCount * sizeof(HidButtonCaps)));
    HidP_GetButtonCaps(0, buttons, &buttonCount, reports.data);

    reports.inputValueCount = caps.inputValueCaps;
    HidValueCaps *values =
        static_cast<HidValueCaps *>(Allocate(reports.inputValueCount * sizeof(HidValueCaps)));
    HidP_GetValueCaps(0, values, &reports.inputValueCount, reports.data);

    reports.feature.descriptorCount = caps.featureValueCaps;
    HidValueCaps *features =
        static_cast<HidValueCaps *>(Allocate(reports.feature.descriptorCount * sizeof(HidValueCaps)));
    HidP_GetValueCaps(2, features, &reports.feature.descriptorCount, reports.data);

    unsigned long &inputLength = reports.input.transferLength;
    inputLength = caps.inputReportLength;
    unsigned char *input = static_cast<unsigned char *>(Allocate(inputLength));
    unsigned long featureLength = caps.featureReportLength;
    size_t featureSize = featureLength;
    unsigned char *feature = static_cast<unsigned char *>(Allocate(featureSize));
    void (*release)(void *);
    if (inputLength >= 64 && featureLength >= 49) {
      if (!input || !feature) {
        release = std_Alloc_destroy_Fn_data;
        // A missing buffer jumps directly to descriptor cleanup.
        goto freeDescriptors;
      }
      memset(input, 0, inputLength);
      if (device->protocolVersion >= 19) {
        bool firmwareSupported =
            HasFeature(features, reports.feature.descriptorCount, 0xff80, 0x43, 48, 0xa3);
        bool incompatible =
            HasFeature(features, reports.feature.descriptorCount, 0xff04, 0x27, 52, 6);
        if (!incompatible && firmwareSupported) {
          // The optional feature scan rejoins initialization on a hit or a miss.
          for (int i = 0; i < reports.feature.descriptorCount; ++i) {
            const HidValueCaps &f = features[i];
            if (f.usagePage == 0xff02 && f.usage == 0x22 && f.reportCount == 22)
              break;
          }
          memset(feature, 0, featureSize);
          feature[0] = 0xa3;
          if (HidD_GetFeature(device->handle, feature, 49)) {
            StartAddress_helper_16(device, feature);
            if (device->info.firmware >= 0x3100 && libpadDisconnect(device->id) >= 0) {
              CalibrationData calibration;
              memset(&calibration, 0, sizeof(calibration));
              memset(feature, 0, featureSize);
              feature[0] = 2;
              if (HidD_GetFeature(device->handle, feature, 37)) {
                StartAddress_helper_15(&calibration, feature, false);
                if (libpadCreateDevice(device->id, device->protocolVersion, device->serial, &device->info, 0,
                                  &calibration, true) >= 0) {
                  while (jediIsInitialized() && StartAddress_data) {
                    if (!ReadFile(device->handle, input, inputLength, &inputLength, 0))
                      break;
                    ControllerSample sample;
                    memset(&sample, 0, sizeof(sample));
                    sample.timestamp = libpadGetSystemTime();
                    sample.group = false;
                    StartAddress_helper_14(device, input, 78ul < inputLength ? 78ul : inputLength,
                                  false, &sample);
                    libpadAppendReceiveData(device->id, &sample);
                    timeBeginPeriod(uPeriod);
                    Sleep(2);
                    timeEndPeriod(uPeriod);
                  }
                }
              } else
                GetLastError();
            }
          } else
            GetLastError();
        }
      }
    }
    release = std_Alloc_destroy_Fn_data;
    FreeIfAllocated(input, release);
    FreeIfAllocated(feature, release);
  freeDescriptors:
    FreeIfAllocated(buttons, release);
    FreeIfAllocated(values, release);
    FreeIfAllocated(features, release);
    HidD_FreePreparsedData(reports.data);
  }
  libpadDeleteDevice(device->id);
  if (!libpadDeviceLock()) {
    if (!device->wireless)
      CloseHandle(device->handle);
    Free(device->path);
    memset(device, 0, sizeof(*device));
    libpadDeviceUnlock();
  }
  if (!StartAddress_data)
    TerminateThread(thread, 0);
  else {
    for (ptrdiff_t i = 0; i < 8; ++i) {
      void **slot = &libpadDisconnect_data_2[i];
      if (*slot == thread) {
        *slot = 0;
        break;
      }
    }
  }
  _endthread();
}
}   // namespace ns_StartAddress_helper_9

// @f4 0x141b3aed0
namespace ns_StartAddress_helper_12 {
// HID feature-report read (no PDB name; same library as tried/0x141b37e50, whose HID types are reused here).
struct PreparsedData;
struct HidCaps {
  unsigned short usage, usagePage;
  unsigned short inputReportLength, outputReportLength, featureReportLength;
  unsigned short reserved[17];
  unsigned short linkCollectionNodes, inputButtonCaps, inputValueCaps, inputDataIndices;
  unsigned short outputButtonCaps, outputValueCaps, outputDataIndices;
  unsigned short featureButtonCaps, featureValueCaps, featureDataIndices;
};
extern void *(*libpadDisconnect_data_3)(size_t); // optional user allocator
extern void (*std_Alloc_destroy_Fn_data)(void *);   // optional user free
extern "C" unsigned char HidD_GetPreparsedData(void *, PreparsedData **);
extern "C" unsigned char HidD_FreePreparsedData(PreparsedData *);
extern "C" long HidP_GetCaps(PreparsedData *, HidCaps *);
extern "C" unsigned char HidD_GetFeature(void *, void *, unsigned long);
extern "C" __declspec(dllimport) unsigned long __stdcall GetLastError();

enum ReportStatus {
  reportOk = 0,
  reportFailed = 0x8001002b,
  lengthExceeded = 0x80010028,
  insufficientMemory = 0x80010004
};

unsigned StartAddress_helper_12(void *handle, unsigned char *data, unsigned char count, unsigned short length) {
  memset(data, 0, count);
  if (handle) {
    PreparsedData *preparsed;
    if (!HidD_GetPreparsedData(handle, &preparsed))
      return reportFailed;
    HidCaps caps;
    memset(&caps, 0, sizeof(caps));
    if (HidP_GetCaps(preparsed, &caps) != 0x110000) {
      HidD_FreePreparsedData(preparsed);
      return reportFailed;
    }
    unsigned featureLength = caps.featureReportLength;
    size_t size = featureLength;
    if (featureLength >= length) {
      unsigned char *buffer =
          static_cast<unsigned char *>(libpadDisconnect_data_3 ? libpadDisconnect_data_3(featureLength) : malloc(featureLength));
      if (buffer) {
        if (featureLength > 64) {
          // The listing tests the count as a signed int loop bound (movzx, test, jle), stores 0xff to the first byte
          // only and returns: a loop over the output that returns on its first pass (it also leaks the buffer and
          // the preparsed data, as the game does).
          for (int i = 0; i < count; ++i) {
            data[i] = 0xff;
            return reportOk;
          }
        }
        memset(buffer, 0, size);
        buffer[0] = length == 7 ? 0xe5 : 0x12;
        if (HidD_GetFeature(handle, buffer, length)) {
          for (int i = 0; i < count; ++i)
            data[i] = buffer[6 - i];
          if (std_Alloc_destroy_Fn_data)
            std_Alloc_destroy_Fn_data(buffer);
          else
            free(buffer);
          HidD_FreePreparsedData(preparsed);
        } else {
          if (std_Alloc_destroy_Fn_data)
            std_Alloc_destroy_Fn_data(buffer);
          else
            free(buffer);
          GetLastError();
          HidD_FreePreparsedData(preparsed);
          return reportFailed;
        }
      } else {
        HidD_FreePreparsedData(preparsed);
        return insufficientMemory;
      }
    } else {
      HidD_FreePreparsedData(preparsed);
      return lengthExceeded;
    }
  }
  return reportOk;
}
}   // namespace ns_StartAddress_helper_12

// @f4 0x141b3b100
namespace ns_StartAddress_2 {
extern "C" {
}

// Heap hooks installed by the pad library; null means the C runtime heap.
static void* (__cdecl* libpadDisconnect_data_3)(size_t); // libpadDisconnect_data_3
// both heap hooks are statics of the pad library's own file (set by its init in the same unit)
static void (__cdecl* std_Alloc_destroy_Fn_data)(void*);   // std_Alloc_destroy_Fn_data

extern uint8_t StartAddress_data; // StartAddress_data
extern uint8_t StartAddress_data_2; // StartAddress_data_2
extern void* hThread_2;   // hThread_2

struct DeviceEntry
{
    wchar_t* path;              // +0x00
    uint32_t code;              // +0x08
    uint32_t unk0c;             // +0x0c
    // the open file handle kept as an integer; the listing places the record locals among the protected
    // buffers right under the text arrays, which a void* member here prevents
    uintptr_t handle;           // +0x10
    uintptr_t thread;           // +0x18
    uint16_t vendorId;          // +0x20
    uint16_t productId;         // +0x22
    uint32_t version;           // +0x24
    uint8_t connected;          // +0x28
    uint8_t report[6];          // +0x29
    uint8_t flag2f;             // +0x2f
    uint8_t manufacturer[0x81]; // +0x30
    uint8_t product[0x81];      // +0xb1
    uint8_t serial[0x81];       // +0x132
    uint8_t unk1b3;             // +0x1b3
    uint8_t unk1b4;             // +0x1b4
    uint8_t unk1b5;             // +0x1b5
    uint8_t unk1b6;             // +0x1b6
    uint8_t unk1b7;             // +0x1b7
    uint64_t unk1b8;            // +0x1b8
    uint64_t unk1c0;            // +0x1c0
    uint64_t unk1c8;            // +0x1c8
    uint64_t unk1d0;            // +0x1d0
    uint64_t unk1d8;            // +0x1d8
    uint64_t unk1e0;            // +0x1e0
};

extern DeviceEntry libpadDisconnect_data[8]; // libpadDisconnect_data
extern uintptr_t libpadDisconnect_data_2[8];   // libpadDisconnect_data_2

struct PathFilter
{
    uint8_t used;      // +0x00
    uint8_t report[6]; // +0x01
    uint8_t unk07;     // +0x07
    wchar_t* path;     // +0x08
};

struct DeviceCode
{
    uint8_t used;  // +0x00
    uint8_t unk01; // +0x01
    uint16_t unk02; // +0x02
    uint32_t code; // +0x04
};

extern PathFilter StartAddress_data_4[4]; // StartAddress_data_4
extern DeviceCode StartAddress_data_5[4]; // StartAddress_data_5

inline void* allocateBuffer(size_t size)
{
    if (libpadDisconnect_data_3)
        return libpadDisconnect_data_3(size);
    return malloc(size);
}

inline void freeBuffer(void* memory)
{
    if (std_Alloc_destroy_Fn_data)
        std_Alloc_destroy_Fn_data(memory);
    else
        free(memory);
}

// The pad library's allocator: the heap hooks, else the C runtime heap.
// derived from std::allocator for the members the library does not replace
template <class T>
class myallocator : public std::allocator<T>
{
public:
    template <class U>
    struct rebind
    {
        typedef myallocator<U> other;
    };

    myallocator() throw() {}
    myallocator(const myallocator&) throw() {}
    template <class U>
    myallocator(const myallocator<U>&) throw() {}

    T* allocate(size_t count)
    {
        return static_cast<T*>(allocateBuffer(count * sizeof(T)));
    }

    void deallocate(T* memory, size_t)
    {
        freeBuffer(memory);
    }
};

typedef std::basic_string<wchar_t, std::char_traits<wchar_t>, myallocator<wchar_t> > WStringBase;

struct WString : public WStringBase
{
    WString(const wchar_t* text) : WStringBase(text) {}
};

class WStringSet
{
public:
    struct Node
    {
        Node* left;    // +0x00
        Node* parent;  // +0x08
        Node* right;   // +0x10
        uint8_t color; // +0x18
        uint8_t isnil; // +0x19
        uint8_t unk1a; // +0x1a
        WString value; // +0x20
    };

    class iterator
    {
    public:
        Node* node;

        iterator(Node* where) : node(where) {}

        bool operator==(const iterator& other) const
        {
            return node == other.node;
        }
    };

    struct NoNode
    {
        uint8_t unk00;
    };

    WStringSet();

    ~WStringSet()
    {
        clear();
        freeBuffer(head);
    }

    // one level of the tree erase, the rest through the out-of-line erase
    void eraseTree(Node* root)
    {
        for (Node* node = root; !node->isnil; root = node)
        {
            std_Tree_Erase_wchar_t(this, node->right);
            node = node->left;
            root->value.~WString();
            freeBuffer(root);
        }
    }

    void clear()
    {
        eraseTree(head->parent);
        head->parent = head;
        head->left = head;
        head->right = head;
        size = 0;
    }

    iterator end()
    {
        return iterator(head);
    }

    iterator lower_bound(const WString& key)
    {
        return iterator(std_Tree_Lbound_wchar_t(this, &key));
    }

    iterator find(const WString& key)
    {
        iterator where = lower_bound(key);
        return where == end() || key < where.node->value ? end() : where;
    }

    std::pair<iterator, bool> InsertNoHint(bool leftish, const WString& key, NoNode where);

    static Node* std_Tree_alloc_Buyheadnode_wchar_t(WStringSet* set);               // _Buyheadnode
    static void std_Tree_Erase_wchar_t(WStringSet* set, Node* root);     // _Erase
    static Node* std_Tree_Lbound_wchar_t(WStringSet* set, const WString* key); // _Lbound

    Node* head;  // +0x00
    size_t size; // +0x08
};

extern WStringSet::NoNode StartAddress_data_3; // StartAddress_data_3

inline WStringSet::WStringSet()
{
    head = 0;
    size = 0;
    head = std_Tree_alloc_Buyheadnode_wchar_t(this);
}

int jediIsInitialized();
void StartAddress_helper_7();
bool StartAddress_helper_13();
int StartAddress_helper_12(HANDLE handle, uint8_t* report, uint8_t reportSize, uint16_t featureSize);
DeviceEntry* StartAddress_helper_10(uint8_t* report, uint8_t size);
void StartAddress_helper_6(const wchar_t* path, uint8_t* report, uint8_t size);
DeviceEntry* StartAddress_helper_5(DeviceEntry* device, const wchar_t* path, uint8_t mode);
uint8_t isJedi(uint16_t vendorId, uint16_t productId, uint32_t version);
uint8_t isClone(uint16_t vendorId, uint16_t productId);
int libpadDeviceLock();
void libpadDeviceUnlock();
uint32_t BcdToDecimal(uint16_t value);

void StartAddress_helper_4(void* device);
void StartAddress_helper_9(void* device);

// an open device slot whose path equals this one
inline bool isPathOpen(const wchar_t* path)
{
    for (int knownIndex = 0; knownIndex < 8; ++knownIndex)
    {
        DeviceEntry& known = libpadDisconnect_data[knownIndex];
        if (known.path != 0 && wcscmp(known.path, path) == 0 && known.connected == 0)
            return true;
    }
    return false;
}

void StartAddress_2()
{
    bool firstPass = true;
    GUID hidGuid;
    memset(&hidGuid, 0, sizeof(hidGuid));
    HidD_GetHidGuid(&hidGuid);
    {
        WStringSet failedPaths;

        while (StartAddress_data_2 != 0)
        {
            if (jediIsInitialized() != 0)
            {
                HDEVINFO deviceSet = SetupDiGetClassDevsW(&hidGuid, 0, 0, DIGCF_PRESENT | DIGCF_DEVICEINTERFACE | DIGCF_ALLCLASSES);
                if (deviceSet != 0)
                {
                    DWORD index = 0;
                    if (!firstPass)
                    {
                        StartAddress_helper_7();
                        StartAddress_data_4[0].used = false;
                        StartAddress_data_4[1].used = false;
                        StartAddress_data_4[2].used = false;
                        StartAddress_data_4[3].used = false;
                    }
                    while (StartAddress_data_2 != 0)
                    {
                        SP_DEVICE_INTERFACE_DATA interfaceData;
                        memset(&interfaceData, 0, sizeof(interfaceData));
                        interfaceData.cbSize = sizeof(interfaceData);
                        if (SetupDiEnumDeviceInterfaces(deviceSet, 0, &hidGuid, index, &interfaceData))
                        {
                        DWORD requiredSize = 0;
                        SetupDiGetDeviceInterfaceDetailW(deviceSet, &interfaceData, 0, 0, &requiredSize, 0);
                        SP_DEVICE_INTERFACE_DETAIL_DATA_W* detail = (SP_DEVICE_INTERFACE_DETAIL_DATA_W*)allocateBuffer(requiredSize);
                        detail->cbSize = sizeof(SP_DEVICE_INTERFACE_DETAIL_DATA_W);
                        if (SetupDiGetDeviceInterfaceDetailW(deviceSet, &interfaceData, detail, requiredSize, &requiredSize, 0))
                        {
                            PathFilter* matchedFilter = 0;
                            for (int filterIndex = 0; filterIndex < 4; ++filterIndex)
                            {
                                PathFilter& filter = StartAddress_data_4[filterIndex];
                                if (filter.path != 0 && wcscmp(filter.path, detail->DevicePath) == 0)
                                {
                                    matchedFilter = &filter;
                                    break;
                                }
                            }

                            if (matchedFilter != 0)
                            {
                                if (!isPathOpen(detail->DevicePath))
                                    matchedFilter->used = true;
                            }
                            else if (!isPathOpen(detail->DevicePath) && failedPaths.find(WString(detail->DevicePath)) == failedPaths.end())
                            {
                                HANDLE file = CreateFileW(detail->DevicePath, GENERIC_READ | GENERIC_WRITE, FILE_SHARE_READ | FILE_SHARE_WRITE, 0, OPEN_EXISTING, 0, 0);
                                if (file != INVALID_HANDLE_VALUE)
                                {
                                    HIDD_ATTRIBUTES attributes;
                                    memset(&attributes, 0, sizeof(attributes));
                                    attributes.Size = sizeof(attributes);
                                    DeviceEntry* matched = 0;
                                    if (HidD_GetAttributes(file, &attributes))
                                    {
                                        uint32_t version = BcdToDecimal(attributes.VersionNumber);
                                        DeviceEntry* device = 0;
                                        if (isJedi(attributes.VendorID, attributes.ProductID, version))
                                        {
                                            if (!StartAddress_helper_13() || firstPass)
                                                // each early exit closes, frees and steps on by itself; the listing's register seats follow this form,
                                                // the compiler merges the copies into the shared close / free blocks
                                                { CloseHandle(file); freeBuffer(detail); ++index; continue; }

                                            uint8_t report[6];
                                            if (StartAddress_helper_12(file, report, sizeof(report), 0x10) != 0)
                                                { freeBuffer(detail); ++index; continue; }

                                            DeviceEntry deviceA;
                                            memset(&deviceA, 0, sizeof(deviceA));
                                            matched = StartAddress_helper_10(report, 6);
                                            if (matched == 0)
                                            {
                                            deviceA.connected = 0;
                                            deviceA.flag2f = 0;
                                            deviceA.report[0] = report[0];
                                            deviceA.report[1] = report[1];
                                            deviceA.report[2] = report[2];
                                            deviceA.report[3] = report[3];
                                            deviceA.report[4] = report[4];
                                            deviceA.report[5] = report[5];
                                            deviceA.handle = (uintptr_t)file;
                                            deviceA.vendorId = attributes.VendorID;
                                            deviceA.productId = attributes.ProductID;
                                            deviceA.version = version;

                                            wchar_t text[0x81];
                                            memset(deviceA.manufacturer, 0, sizeof(deviceA.manufacturer));
                                            memset(text, 0, sizeof(text));
                                            if (HidD_GetManufacturerString(file, text, sizeof(text)))
                                                memcpy(deviceA.manufacturer, text, sizeof(deviceA.manufacturer));

                                            memset(deviceA.product, 0, sizeof(deviceA.product));
                                            memset(text, 0, sizeof(text));
                                            if (HidD_GetProductString(file, text, sizeof(text)))
                                                memcpy(deviceA.product, text, sizeof(deviceA.product));

                                            memset(deviceA.serial, 0, sizeof(deviceA.serial));
                                            memset(text, 0, sizeof(text));
                                            if (HidD_GetSerialNumberString(file, text, sizeof(text)))
                                                memcpy(deviceA.serial, text, sizeof(deviceA.serial));

                                            device = StartAddress_helper_5(&deviceA, detail->DevicePath, 1);
                                            }
                                            else
                                            {
                                                StartAddress_helper_6(detail->DevicePath, report, 6);
                                                CloseHandle(file);
                                                if (libpadDeviceLock() == 0)
                                                {
                                                    matched->flag2f = 1;
                                                    libpadDeviceUnlock();
                                                }
                                            }
                                        }
                                        else if (isClone(attributes.VendorID, attributes.ProductID))
                                        {
                                            DeviceEntry deviceB;
                                            memset(&deviceB, 0, sizeof(deviceB));
                                            deviceB.handle = (uintptr_t)file;
                                            deviceB.vendorId = attributes.VendorID;
                                            deviceB.productId = attributes.ProductID;
                                            deviceB.version = version;
                                            deviceB.connected = 0;
                                            deviceB.flag2f = 0;
                                            memset(deviceB.report, 0, sizeof(deviceB.report));

                                            wchar_t text[0x81];
                                            memset(deviceB.manufacturer, 0, sizeof(deviceB.manufacturer));
                                            memset(text, 0, sizeof(text));
                                            if (HidD_GetManufacturerString(file, text, sizeof(text)))
                                                memcpy(deviceB.manufacturer, text, sizeof(deviceB.manufacturer));

                                            memset(deviceB.product, 0, sizeof(deviceB.product));
                                            memset(text, 0, sizeof(text));
                                            if (HidD_GetProductString(file, text, sizeof(text)))
                                                memcpy(deviceB.product, text, sizeof(deviceB.product));

                                            memset(deviceB.serial, 0, sizeof(deviceB.serial));
                                            memset(text, 0, sizeof(text));
                                            if (HidD_GetSerialNumberString(file, text, sizeof(text)))
                                                memcpy(deviceB.serial, text, sizeof(deviceB.serial));

                                            device = StartAddress_helper_5(&deviceB, detail->DevicePath, 0);
                                            if (firstPass && device != 0)
                                            {
                                                uint32_t code = device->code;
                                                if (code - 1 <= 7)
                                                {
                                                    for (int slotIndex = 0; slotIndex < 4; ++slotIndex)
                                                    {
                                                        DeviceCode& slot = StartAddress_data_5[slotIndex];
                                                        if (!slot.used)
                                                        {
                                                            slot.code = code;
                                                            slot.used = true;
                                                            break;
                                                        }
                                                    }
                                                }
                                            }
                                        }

                                        if (device != 0 && StartAddress_data != 0)
                                        {
                                        if (isClone(device->vendorId, device->productId))
                                        {
                                            if (!StartAddress_data)
                                                { CloseHandle(file); freeBuffer(detail); ++index; continue; }
                                            uintptr_t thread = _beginthread(StartAddress_helper_4, 0, device);
                                            device->thread = thread;
                                            if (thread != (uintptr_t)-1)
                                            {
                                                for (int slotIndex = 0; slotIndex < 8; ++slotIndex)
                                                {
                                                    uintptr_t& slot = libpadDisconnect_data_2[slotIndex];
                                                    if (slot == 0)
                                                    {
                                                        slot = thread;
                                                        break;
                                                    }
                                                }
                                                freeBuffer(detail); ++index; continue;
                                            }
                                            CloseHandle(file); freeBuffer(detail); ++index; continue;
                                        }
                                        else
                                        {
                                            if (!StartAddress_data)
                                                { CloseHandle(file); freeBuffer(detail); ++index; continue; }
                                            uintptr_t thread = _beginthread(StartAddress_helper_9, 0, device);
                                            device->thread = thread;
                                            if (thread != (uintptr_t)-1)
                                            {
                                                for (int slotIndex = 0; slotIndex < 8; ++slotIndex)
                                                {
                                                    uintptr_t& slot = libpadDisconnect_data_2[slotIndex];
                                                    if (slot == 0)
                                                    {
                                                        slot = thread;
                                                        break;
                                                    }
                                                }
                                                freeBuffer(detail); ++index; continue;
                                            }
                                            CloseHandle(file); freeBuffer(detail); ++index; continue;
                                        }
                                        { freeBuffer(detail); ++index; continue; }
                                        }
                                    }

                                    if (matched == 0)
                                    {
                                    failedPaths.InsertNoHint(false, WString(detail->DevicePath), StartAddress_data_3);

                                    CloseHandle(file);
                                    }
                                }
                            }
                        }
                        freeBuffer(detail);
                        ++index;
                        }
                        else if (GetLastError() == ERROR_NO_MORE_ITEMS)
                        {
                            break;
                        }
                    }
                    firstPass = false;
                    SetupDiDestroyDeviceInfoList(deviceSet);
                }
            }
            Sleep(500);
        }

        StartAddress_data_4[0].used = false;
        StartAddress_data_4[1].used = false;
        StartAddress_data_4[2].used = false;
        StartAddress_data_4[3].used = false;
        StartAddress_helper_7();
    }
    TerminateThread(hThread_2, 0);
    _endthread();
}
}   // namespace ns_StartAddress_2

// @f4 0x141b3c880
namespace ns_StartAddress_helper_17 {
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void*);

int libpadDeviceLock(); // _libpadDeviceLock
void libpadDeviceUnlock(); // _libpadDeviceUnlock

struct PadDevice
{
    wchar_t* name;
    uint32_t deviceId;
    uint32_t unknown00c;
    void* handle;
    uint64_t unknown018;
    uint16_t unknown020;
    uint16_t unknown022;
    uint32_t unknown024;
    uint8_t unknown028;
    uint8_t unknown029[7];
    uint8_t unknown030[0x80];
    uint8_t unknown0b0;
    uint8_t unknown0b1[0x81];
    uint8_t unknown132[0x81];
    uint8_t unknown1b3[0x35];
};

PadDevice* StartAddress_helper_2(const wchar_t* name, bool value, uint32_t deviceId);
extern void (*std_Alloc_destroy_Fn_data)(void*);

// src: unknown (no PDB)
PadDevice* StartAddress_helper_17(PadDevice* device, const wchar_t* name, void* handle)
{
    if (libpadDeviceLock() != 0) {
        return 0;
    }
    if (device == 0) {
        return 0;
    }
    uint32_t deviceId = device->deviceId;
    if (deviceId >= 1 && deviceId <= 8) {
        uint8_t savedBuf[0x1e8];
        PadDevice& saved = *reinterpret_cast<PadDevice*>(savedBuf);
        saved.handle = handle;
        saved.unknown020 = device->unknown020;
        saved.unknown022 = device->unknown022;
        saved.unknown024 = device->unknown024;
        saved.unknown028 = 0;
        saved.unknown029[0] = device->unknown029[0];
        saved.unknown029[1] = device->unknown029[1];
        saved.unknown029[6] = 0;
        for (int i = 2; i < 6; ++i) {
            saved.unknown029[i] = device->unknown029[i];
        }
        memcpy(saved.unknown030, device->unknown030, sizeof(saved.unknown030));
        saved.unknown0b0 = device->unknown0b0;
        memcpy(savedBuf + 0xb1, device->unknown0b1, 0x81);
        memcpy(savedBuf + 0x132, device->unknown132, 0x81);

        if (device->unknown028 == 0) {
            CloseHandle(device->handle);
        }
        if (std_Alloc_destroy_Fn_data != 0) {
            std_Alloc_destroy_Fn_data(device->name);
        } else {
            free(device->name);
        }
        memset(device, 0, sizeof(PadDevice));

        PadDevice* result = StartAddress_helper_2(name, true, deviceId);
        if (result != 0) {
            result->handle = saved.handle;
            result->unknown020 = saved.unknown020;
            result->unknown022 = saved.unknown022;
            result->unknown024 = saved.unknown024;
            result->unknown028 = saved.unknown028;
            result->unknown029[6] = saved.unknown029[6];
            memcpy(result->unknown029, saved.unknown029, 6);
            uint8_t* dst30 = result->unknown030;
            memcpy(dst30, saved.unknown030, 0x80);
            result->unknown0b0 = saved.unknown0b0;
            memcpy(result->unknown0b1, savedBuf + 0xb1, 0x81);
            memcpy(result->unknown132, saved.unknown132, sizeof(result->unknown132));
        }
        libpadDeviceUnlock();
        return result;
    }
    return 0;
}
}   // namespace ns_StartAddress_helper_17
