// Functions of bssystemutilities/BSSaveDataSystemUtility in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <string.h>
#include "MemoryManager.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include "shared/FixedLengthMemoryManagementPol.h"
#include "shared/BSStaticStringT.h"

// @f4 0x14292c160  bssystemutilities/BSSaveDataSystemUtility.cpp:32
extern uint8_t BSSaveDataSystemUtility_vftable[];

void BSSaveDataSystemUtility_dtor(uint64_t *self)

{
  *self = (uint64_t)BSSaveDataSystemUtility_vftable;
  if (self[0x48] != 0) {
    self[0x48] = 0;
  }
  return;
}

// @f4 0x14292c190  bssystemutilities/BSSaveDataSystemUtility.cpp:40
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
};


void BSSaveDataSystemUtility_Initialize(__int64 self)
{
    (*(__int64*)((char*)((__int64)(self))));
    ((vc0*)((__int64)(self)))->s2();
    return;
}

// @f4 0x14292c1a0  bssystemutilities/BSSaveDataSystemUtility.cpp:49
namespace ns_BSSaveDataSystemUtility_Destroy {
class BSSaveDataSystemUtilityFile;
struct BSSaveDataSystemUtility
{
    void BSSaveDataSystemUtility_Destroy();

    uint8_t unk00[0x8];
    void* pSaveDataEventCallback; // 0x08
    uint8_t unk10[0x10];
    BSSaveDataSystemUtilityFile* pSaveDataFile; // 0x20
};

// Clears both pointers.
void BSSaveDataSystemUtility::BSSaveDataSystemUtility_Destroy()
{
    pSaveDataEventCallback = NULL;
    pSaveDataFile = NULL;
}
}   // namespace ns_BSSaveDataSystemUtility_Destroy

// @f4 0x14292c1c0  bssystemutilities/BSSaveDataSystemUtility.cpp:59
namespace ns_BSSaveDataSystemUtility_GetCanSave {
struct BSSaveDataSystemUtility;

struct BSSaveDataSystemUtility
{
    virtual void vf0();
    virtual void Initialize();
    virtual void Destroy();
    virtual void FillPlayerIDNameMap();
    virtual void CreateUtilFile();
    virtual void GetSaveDataEntries();
    virtual void GetMostRecentSaveDataEntry();
    virtual void FormatSaveDataName();
    virtual void SaveData();
    virtual void LoadData();
    virtual void DeleteData();
    virtual void AutoSaveData();
    virtual void AutoLoadData();
    virtual void QuickSaveData();
    virtual void QuickLoadData();
    virtual void SaveUserData();
    virtual void LoadUserData();
    virtual void CallPlatformSpecificUI();
    virtual void WarnMinimumDiskSpaceNotMet();
    virtual void DoGetCanSave();
    void GetCanSave();
};


void BSSaveDataSystemUtility::GetCanSave()
{
    DoGetCanSave();
}
}   // namespace ns_BSSaveDataSystemUtility_GetCanSave

// @f4 0x14292c1d0  bssystemutilities/BSSaveDataSystemUtility.cpp:68
namespace ns_BSSaveDataSystemUtility_ValidateUser {
struct BSSaveDataSystemUtility;

struct BSSaveDataSystemUtility
{
    virtual void vf0();
    virtual void Initialize();
    virtual void Destroy();
    virtual void FillPlayerIDNameMap();
    virtual void CreateUtilFile();
    virtual void GetSaveDataEntries();
    virtual void GetMostRecentSaveDataEntry();
    virtual void FormatSaveDataName();
    virtual void SaveData();
    virtual void LoadData();
    virtual void DeleteData();
    virtual void AutoSaveData();
    virtual void AutoLoadData();
    virtual void QuickSaveData();
    virtual void QuickLoadData();
    virtual void SaveUserData();
    virtual void LoadUserData();
    virtual void CallPlatformSpecificUI();
    virtual void WarnMinimumDiskSpaceNotMet();
    virtual void DoGetCanSave();
    virtual void DoValidateUser();
    void ValidateUser();
};


void BSSaveDataSystemUtility::ValidateUser()
{
    DoValidateUser();
}
}   // namespace ns_BSSaveDataSystemUtility_ValidateUser

// @f4 0x14292c1e0  bssystemutilities/BSSaveDataSystemUtility.cpp:77
namespace ns_BSSaveDataSystemUtility_ValidateUserAsync {
struct BSSaveDataSystemUtility;

struct BSSaveDataSystemUtility
{
    virtual void vf0();
    virtual void Initialize();
    virtual void Destroy();
    virtual void FillPlayerIDNameMap();
    virtual void CreateUtilFile();
    virtual void GetSaveDataEntries();
    virtual void GetMostRecentSaveDataEntry();
    virtual void FormatSaveDataName();
    virtual void SaveData();
    virtual void LoadData();
    virtual void DeleteData();
    virtual void AutoSaveData();
    virtual void AutoLoadData();
    virtual void QuickSaveData();
    virtual void QuickLoadData();
    virtual void SaveUserData();
    virtual void LoadUserData();
    virtual void CallPlatformSpecificUI();
    virtual void WarnMinimumDiskSpaceNotMet();
    virtual void DoGetCanSave();
    virtual void DoValidateUser();
    virtual void DoValidateUserAsync();
    void ValidateUserAsync();
};


void BSSaveDataSystemUtility::ValidateUserAsync()
{
    DoValidateUserAsync();
}
}   // namespace ns_BSSaveDataSystemUtility_ValidateUserAsync

// @f4 0x14292c1f0  bssystemutilities/BSSaveDataSystemUtility.cpp:86
namespace ns_BSSaveDataSystemUtility_GetFreeSpaceSize {
struct BSSaveDataSystemUtility;

struct BSSaveDataSystemUtility
{
    virtual void vf0();
    virtual void Initialize();
    virtual void Destroy();
    virtual void FillPlayerIDNameMap();
    virtual void CreateUtilFile();
    virtual void GetSaveDataEntries();
    virtual void GetMostRecentSaveDataEntry();
    virtual void FormatSaveDataName();
    virtual void SaveData();
    virtual void LoadData();
    virtual void DeleteData();
    virtual void AutoSaveData();
    virtual void AutoLoadData();
    virtual void QuickSaveData();
    virtual void QuickLoadData();
    virtual void SaveUserData();
    virtual void LoadUserData();
    virtual void CallPlatformSpecificUI();
    virtual void WarnMinimumDiskSpaceNotMet();
    virtual void DoGetCanSave();
    virtual void DoValidateUser();
    virtual void DoValidateUserAsync();
    virtual void DoGetFreeSpaceSize();
    void GetFreeSpaceSize();
};


void BSSaveDataSystemUtility::GetFreeSpaceSize()
{
    DoGetFreeSpaceSize();
}
}   // namespace ns_BSSaveDataSystemUtility_GetFreeSpaceSize

// @f4 0x14292c200  bssystemutilities/BSSaveDataSystemUtility.cpp:114
class BSSaveDataSystemUtility;

int BSSaveDataSystemUtility_CreateUtilFile(const BSSaveDataSystemUtility*)
{
    return 0;
}

// @f4 0x14292c210  bssystemutilities/BSSaveDataSystemUtility.cpp:95
namespace ns_BSSaveDataSystemUtility_GetMostRecentlyAccessedSaveDataEntry {
struct BSSaveDataSystemUtility {
    char pad00[0x28];
    char name[0x104];  // 28
    bool GetMostRecentlyAccessedSaveDataEntry(char* out);
};

// Copies the name into out (MAX_PATH bytes); false when it is empty.
bool BSSaveDataSystemUtility::GetMostRecentlyAccessedSaveDataEntry(char* aEntry)
{
    if (strlen(name)) {
        strcpy_s(aEntry, 0x104, name);
        return true;
    }
    return false;
}
}   // namespace ns_BSSaveDataSystemUtility_GetMostRecentlyAccessedSaveDataEntry

// @f4 0x14292c270  bssystemutilities/BSSaveDataSystemUtility.cpp:25
namespace ns_BSSaveDataSystemUtility_ctor {
struct FileTime { uint32_t dwLowDateTime; uint32_t dwHighDateTime; };
class BSSaveDataSystemUtilityFile;
class BSSaveDataSystemUtility {
public:
    struct SaveDataEntry {
        char cName[260];
        FileTime LastModifiedTime;
        bool NeedsSynchronization;
        BSStaticStringT<260> Metadata;
        SaveDataEntry() : NeedsSynchronization(false) {
            cName[0] = 0;
            memset(&LastModifiedTime, 0, sizeof(LastModifiedTime));
        }
    };
    virtual ~BSSaveDataSystemUtility();
    void* pSaveDataEventCallback;
    bool bIsActive;
    uint64_t FilterID;
    BSSaveDataSystemUtilityFile* pSaveDataFile;
    SaveDataEntry MostRecentEntry;
    int eCurrentOperation;
    int eSaveResult;
    int eLoadResult;
    int eDeleteResult;
    int eResultFailedReason;
    unsigned int uiInsufficientSpaceFileSize;
    void* pDeleteCompleteCallback;
    void* pfnTranslateFileIDToPlayerIDFunc;
    void* pfnTranslatePlayerIDToPlayerNameSuffixFunc;
    BSSaveDataSystemUtility();
};

// src: PC_PDB_2019 0x14292c270
BSSaveDataSystemUtility::BSSaveDataSystemUtility()
    : pSaveDataEventCallback(0), bIsActive(false), FilterID(0), pSaveDataFile(0),
      eCurrentOperation(0), pDeleteCompleteCallback(0)
{}
}   // namespace ns_BSSaveDataSystemUtility_ctor

// @f4 0x14292c2c0
namespace ns_BSSaveDataSystemUtility_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

// src: reasoned layout: a handle the utility owns, cleared when it is destroyed
struct SaveDataHandle {
    void* handle;

    ~SaveDataHandle()
    {
        if (handle) {
            handle = 0;
        }
    }
};

// src: RTTI (.?AVBSSaveDataSystemUtility@@); fields from this function
class BSSaveDataSystemUtilityFile;
class BSSaveDataSystemUtility {
public:
    virtual ~BSSaveDataSystemUtility() {}

    void* pSaveDataEventCallback;
    void* unk010;
    void* FilterID;
    BSSaveDataSystemUtilityFile* pSaveDataFile;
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
    void* unk0D8;
    void* unk0E0;
    void* unk0E8;
    void* unk0F0;
    void* unk0F8;
    void* unk100;
    void* unk108;
    void* unk110;
    void* unk118;
    void* unk120;
    void* unk128;
    void* unk130;
    void* unk138;
    void* unk140;
    void* unk148;
    void* unk150;
    void* unk158;
    void* unk160;
    void* unk168;
    void* unk170;
    void* unk178;
    void* unk180;
    void* unk188;
    void* unk190;
    void* unk198;
    void* unk1A0;
    void* unk1A8;
    void* unk1B0;
    void* unk1B8;
    void* unk1C0;
    void* unk1C8;
    void* unk1D0;
    void* unk1D8;
    void* unk1E0;
    void* unk1E8;
    void* unk1F0;
    void* unk1F8;
    void* unk200;
    void* unk208;
    void* unk210;
    void* unk218;
    void* unk220;
    void* unk228;
    void* unk230;
    void* unk238;
    SaveDataHandle unk240;  // 240 (cleared on destruction)
};

// src: RTTI (slot 0 of BSSaveDataSystemUtility's vtable: its scalar deleting destructor, written out). Runs the
// destructor, which clears the pointer at +0x240, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSSaveDataSystemUtility* object, unsigned int flags)
{
    object->BSSaveDataSystemUtility::~BSSaveDataSystemUtility();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSSaveDataSystemUtility_scalar_deleting_dtor

// @f4 0x14292c330  bssystemutilities/BSSaveDataSystemUtility.h:247
namespace ns_BSSaveDataSystemUtility_AutoLoadData {
class BSSaveDataSystemUtilityFile;
struct BSSaveDataSystemUtility {
    uint64_t unk00;
    uint64_t pSaveDataEventCallback;
    uint64_t unk10;
    uint64_t FilterID;
    void* pSaveDataFile;
};

void BSSaveDataSystemUtility_AutoLoadData(BSSaveDataSystemUtility* self, BSSaveDataSystemUtilityFile* apSaveDataFile) {
    self->pSaveDataFile = apSaveDataFile;
}
}   // namespace ns_BSSaveDataSystemUtility_AutoLoadData

// @f4 0x14292c340  bssystemutilities/BSSaveDataSystemUtility.h:242
namespace ns_BSSaveDataSystemUtility_AutoSaveData {
class BSSaveDataSystemUtilityFile;
struct BSSaveDataSystemUtility {
    uint64_t unk00;
    uint64_t pSaveDataEventCallback;
    uint64_t unk10;
    uint64_t FilterID;
    void* pSaveDataFile;
};

void BSSaveDataSystemUtility_AutoSaveData(BSSaveDataSystemUtility* self, BSSaveDataSystemUtilityFile* apSaveDataFile) {
    self->pSaveDataFile = apSaveDataFile;
}
}   // namespace ns_BSSaveDataSystemUtility_AutoSaveData

// @f4 0x14292c350  bssystemutilities/BSSaveDataSystemUtility.h:270
class BSSaveDataSystemUtility;

void BSSaveDataSystemUtility_CallPlatformSpecificUI(BSSaveDataSystemUtility*)
{
}

// @f4 0x14292c360  bssystemutilities/BSSaveDataSystemUtility.h:237
class BSSaveDataSystemUtility;

void BSSaveDataSystemUtility_DeleteData(BSSaveDataSystemUtility*)
{
}

// @f4 0x14292c370  bssystemutilities/BSSaveDataSystemUtility.h:334
class BSSaveDataSystemUtility;

bool BSSaveDataSystemUtility_DoGetCanSave(const BSSaveDataSystemUtility*)
{
    return true;
}

// @f4 0x14292c380  bssystemutilities/BSSaveDataSystemUtility.h:337
class BSSaveDataSystemUtility;

int BSSaveDataSystemUtility_DoGetFreeSpaceSize(const BSSaveDataSystemUtility*)
{
    return 0;
}

// @f4 0x14292c390  bssystemutilities/BSSaveDataSystemUtility.h:335
class BSSaveDataSystemUtility;

bool BSSaveDataSystemUtility_DoValidateUser(const BSSaveDataSystemUtility*)
{
    return true;
}

// @f4 0x14292c3a0  bssystemutilities/BSSaveDataSystemUtility.h:336
class BSSaveDataSystemUtility;

bool BSSaveDataSystemUtility_DoValidateUserAsync(const BSSaveDataSystemUtility*)
{
    return true;
}

// @f4 0x14292c3b0  bssystemutilities/BSSaveDataSystemUtility.h:57
class BSSaveDataSystemUtility;

void BSSaveDataSystemUtility_FillPlayerIDNameMap(BSSaveDataSystemUtility*)
{
}

// @f4 0x14292c3c0  bssystemutilities/BSSaveDataSystemUtility.h:224
class BSSaveDataSystemUtility;

void BSSaveDataSystemUtility_FormatSaveDataName(BSSaveDataSystemUtility*)
{
}

// @f4 0x14292c3d0  bssystemutilities/BSSaveDataSystemUtility.h:211
class BSSaveDataSystemUtility;

bool BSSaveDataSystemUtility_GetMostRecentSaveDataEntry(const BSSaveDataSystemUtility*)
{
    return false;
}

// @f4 0x14292c3e0  bssystemutilities/BSSaveDataSystemUtility.h:206
class BSSaveDataSystemUtility;

int BSSaveDataSystemUtility_GetSaveDataEntries(const BSSaveDataSystemUtility*)
{
    return 0;
}

// @f4 0x14292c3f0  bssystemutilities/BSSaveDataSystemUtility.h:234
namespace ns_BSSaveDataSystemUtility_LoadData {
class BSSaveDataSystemUtilityFile;
struct BSSaveDataSystemUtility {
    uint64_t unk00;
    uint64_t pSaveDataEventCallback;
    uint64_t unk10;
    uint64_t FilterID;
    void* pSaveDataFile;
};

void BSSaveDataSystemUtility_LoadData(BSSaveDataSystemUtility* self, BSSaveDataSystemUtilityFile* apSaveDataFile) {
    self->pSaveDataFile = apSaveDataFile;
}
}   // namespace ns_BSSaveDataSystemUtility_LoadData

// @f4 0x14292c400  bssystemutilities/BSSaveDataSystemUtility.h:267
namespace ns_BSSaveDataSystemUtility_LoadUserData {
class BSSaveDataSystemUtilityFile;
struct BSSaveDataSystemUtility {
    uint64_t unk00;
    uint64_t pSaveDataEventCallback;
    uint64_t unk10;
    uint64_t FilterID;
    void* pSaveDataFile;
};

void BSSaveDataSystemUtility_LoadUserData(BSSaveDataSystemUtility* self, BSSaveDataSystemUtilityFile* apSaveDataFile) {
    self->pSaveDataFile = apSaveDataFile;
}
}   // namespace ns_BSSaveDataSystemUtility_LoadUserData

// @f4 0x14292c410  bssystemutilities/BSSaveDataSystemUtility.h:257
namespace ns_BSSaveDataSystemUtility_QuickLoadData {
class BSSaveDataSystemUtilityFile;
struct BSSaveDataSystemUtility {
    uint64_t unk00;
    uint64_t pSaveDataEventCallback;
    uint64_t unk10;
    uint64_t FilterID;
    void* pSaveDataFile;
};

void BSSaveDataSystemUtility_QuickLoadData(BSSaveDataSystemUtility* self, BSSaveDataSystemUtilityFile* apSaveDataFile) {
    self->pSaveDataFile = apSaveDataFile;
}
}   // namespace ns_BSSaveDataSystemUtility_QuickLoadData

// @f4 0x14292c420  bssystemutilities/BSSaveDataSystemUtility.h:252
namespace ns_BSSaveDataSystemUtility_QuickSaveData {
class BSSaveDataSystemUtilityFile;
struct BSSaveDataSystemUtility {
    uint64_t unk00;
    uint64_t pSaveDataEventCallback;
    uint64_t unk10;
    uint64_t FilterID;
    void* pSaveDataFile;
};

void BSSaveDataSystemUtility_QuickSaveData(BSSaveDataSystemUtility* self, BSSaveDataSystemUtilityFile* apSaveDataFile) {
    self->pSaveDataFile = apSaveDataFile;
}
}   // namespace ns_BSSaveDataSystemUtility_QuickSaveData

// @f4 0x14292c430  bssystemutilities/BSSaveDataSystemUtility.h:229
namespace ns_BSSaveDataSystemUtility_SaveData {
class BSSaveDataSystemUtilityFile;
struct BSSaveDataSystemUtility {
    uint64_t unk00;
    uint64_t pSaveDataEventCallback;
    uint64_t unk10;
    uint64_t FilterID;
    void* pSaveDataFile;
};

void BSSaveDataSystemUtility_SaveData(BSSaveDataSystemUtility* self, BSSaveDataSystemUtilityFile* apSaveDataFile) {
    self->pSaveDataFile = apSaveDataFile;
}
}   // namespace ns_BSSaveDataSystemUtility_SaveData

// @f4 0x14292c440  bssystemutilities/BSSaveDataSystemUtility.h:262
namespace ns_BSSaveDataSystemUtility_SaveUserData {
class BSSaveDataSystemUtilityFile;
struct BSSaveDataSystemUtility {
    uint64_t unk00;
    uint64_t pSaveDataEventCallback;
    uint64_t unk10;
    uint64_t FilterID;
    void* pSaveDataFile;
};

void BSSaveDataSystemUtility_SaveUserData(BSSaveDataSystemUtility* self, BSSaveDataSystemUtilityFile* apSaveDataFile) {
    self->pSaveDataFile = apSaveDataFile;
}
}   // namespace ns_BSSaveDataSystemUtility_SaveUserData

// @f4 0x14292c450  bssystemutilities/BSSaveDataSystemUtility.h:119
// Copies text into a MAX_PATH (260) character buffer.
void BSSaveDataSystemUtility_SaveDataEntry_SetName(char* buffer, const char* text)
{
    strcpy_s(buffer, 0x104, text);
}

// @f4 0x14292c460  bssystemutilities/BSSaveDataSystemUtility.h:273
class BSSaveDataSystemUtility;

void BSSaveDataSystemUtility_WarnMinimumDiskSpaceNotMet(BSSaveDataSystemUtility*)
{
}
