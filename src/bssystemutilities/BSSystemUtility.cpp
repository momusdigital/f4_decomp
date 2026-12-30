// Functions of bssystemutilities/BSSystemUtility in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <string.h>
#include "MemoryManager.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include "types/BSSysInfoSystemUtility.h"
#include "types/BSGameDataSystemUtility.h"
#include "types/BSDiscBootSystemUtility.h"
#include "types/BSSaveDataSystemUtility.h"
#include "types/BSSystemUtilitiesStrings.h"

// @f4 0x14292c470  bssystemutilities/BSSystemUtility.cpp:35
namespace ns_BSSystemUtility_dtor {
struct CallbackVtbl
{
    void* copied[4];
    void (*DeleteThis)(void* impl, bool local);
};

struct StoredCallback
{
    unsigned char opaque[0x18];
    void* _Impl;
};

// src: RTTI (class name)
class BSSystemUtility
{
public:
    virtual ~BSSystemUtility();

    char pad08[0xc0 - 0x8];
    StoredCallback callback;      // 0xc0
};

BSSystemUtility::~BSSystemUtility()
{
    StoredCallback* cb = &callback;
    void* impl = cb->_Impl;
    if (impl != nullptr)
    {
        CallbackVtbl* vtbl = *(CallbackVtbl**)impl;
        bool local = (impl != cb);
        vtbl->DeleteThis(impl, local);
        cb->_Impl = nullptr;
    }
    impl = cb->_Impl;
    if (impl != nullptr)
    {
        CallbackVtbl* vtbl = *(CallbackVtbl**)impl;
        bool local = (impl != cb);
        vtbl->DeleteThis(impl, local);
        cb->_Impl = nullptr;
    }
}
}   // namespace ns_BSSystemUtility_dtor

// @f4 0x14292c4d0  bssystemutilities/BSSystemUtility.cpp:51
namespace ns_BSSystemUtility_Initialize {
struct BSCacheDriveSystemUtility;




BSSysInfoSystemUtility& BSSysInfoSystemUtility_QInstance();
BSGameDataSystemUtility& BSGameDataSystemUtility_QInstance();
BSDiscBootSystemUtility& BSDiscBootSystemUtility_QInstance();
BSSaveDataSystemUtility& BSSaveDataSystemUtility_QInstance();
BSSystemUtilitiesStrings& BSSystemUtilitiesStrings_QInstance();
BSCacheDriveSystemUtility& BSCacheDriveSystemUtility_QInstance();
void BSSysInfoSystemUtility_Initialize(BSSysInfoSystemUtility*);
void BSGameDataSystemUtility_Initialize(BSGameDataSystemUtility*);
void BSCacheDriveSystemUtility_Initialize(BSCacheDriveSystemUtility*, bool);

struct BSSystemUtility {
    virtual ~BSSystemUtility();
    virtual void Update();
    virtual void Shutdown();
    virtual void InitializePlatform(const char* title, const char* defaultTitleID,
        unsigned int defaultParentalLevel, bool allowDiscEjectChange, bool clearCacheDrive);
    void Destroy();
    void Initialize(const char*, const char*, unsigned int, bool, bool, const void*, const void*);

    char titleName[128];
    const void* networkId;
    const void* networkSignature;
};

// src: PC_PDB_2019 0x14292c4d0
void BSSystemUtility::Initialize(const char* apcTitle, const char* apcDefaultTitleID,
    unsigned int auiDefaultParentalLevel, bool abAllowDiscEjectChange, bool abClearCacheDrive,
    const void* apTitleNetworkId, const void* apTitleNetworkSignature)
{
    Destroy();
    if (apcTitle) {
        size_t length = strlen(apcTitle);
        const size_t maxLength = sizeof(titleName) - 1;
        length = length > maxLength ? maxLength : length;
        strncpy_s(titleName, length + 1, apcTitle, length);
    }

    networkId = apTitleNetworkId;
    networkSignature = apTitleNetworkSignature;
    BSSysInfoSystemUtility_Initialize(&BSSysInfoSystemUtility_QInstance());
    BSGameDataSystemUtility_Initialize(&BSGameDataSystemUtility_QInstance());
    BSDiscBootSystemUtility_QInstance().Initialize(apcDefaultTitleID, auiDefaultParentalLevel, abAllowDiscEjectChange);
    BSSaveDataSystemUtility_QInstance().Initialize();
    BSSystemUtilitiesStrings_QInstance().Initialize();
    BSCacheDriveSystemUtility_Initialize(&BSCacheDriveSystemUtility_QInstance(), abClearCacheDrive);
    InitializePlatform(apcTitle, apcDefaultTitleID, auiDefaultParentalLevel, abAllowDiscEjectChange,
        abClearCacheDrive);
}
}   // namespace ns_BSSystemUtility_Initialize

// @f4 0x14292c5f0  bssystemutilities/BSSystemUtility.cpp:82
namespace ns_BSSystemUtility_Destroy {
class Resettable
{
public:
    virtual void v0();
    virtual void v1();
    virtual void Reset();       // 0x10
};

struct Manager;
struct Pool;

Manager* BSSysInfoSystemUtility_QInstance() throw();
void BSSysInfoSystemUtility_Destroy(Manager* manager) throw();
Resettable* BSDiscBootSystemUtility_QInstance() throw();
Resettable* BSSaveDataSystemUtility_QInstance() throw();
Resettable* BSSystemUtilitiesStrings_QInstance() throw();
Pool* BSGameDataSystemUtility_QInstance() throw();
void BSGameDataSystemUtility_Destroy(Pool* pool) throw();
Pool* BSCacheDriveSystemUtility_QInstance() throw();
void BSCacheDriveSystemUtility_Destroy(Pool* pool) throw();

class BSSystemUtility
{
public:
    virtual void v0();
    virtual void GetAuthenticationInfo();
    virtual void QHardwareDipSwitch();
    virtual void DoInitialize();
    virtual void Clear();       // 0x20
    virtual void DoUpdate();
    virtual void DoGetUserSignedIn();
    virtual void DoGetUserName();
    virtual void DoGetUserIcon();
    virtual void DoDisplaySelectUserDialog();
    virtual void DoDisplayNoUserWarningDialog();
    virtual void DoDisplaySelectUserDialogAsync();
    virtual void DoDisplayMarketplaceDialog();
    virtual void DoGetAdditionalContentIsOwned();
    virtual void DoGetAdditionalContentIsInstalled();
    virtual void DoGetAdditionalContentIsAvailable();
    virtual void DoGetAdditionalContentIsDownloaded();
    virtual void DoDeleteAdditionalContent();
    virtual void DoGetAdditionalContentDataPrefix();
    virtual void Finish(uint32_t flag);     // 0x98

    void BSSystemUtility_Destroy();

    uint8_t block[0x80];            // 0x08
    char pad88[0x98 - 0x88];
    uint64_t pEventNotificationCallback;                   // 0x98
    uint64_t pFocusNotificationCallback;                   // 0xa0
    char padA8[0xb8 - 0xa8];
    uint32_t eRegion;                   // 0xb8
    uint8_t bLostFocus;                    // 0xbc
    char padBd[0xe0 - 0xbd];
    uint32_t iRequireMinimumProcessor;                   // 0xe0
    uint8_t UserEngaged;                    // 0xe4
};

void BSSystemUtility::BSSystemUtility_Destroy()
{
    UserEngaged = 0;
    BSSysInfoSystemUtility_Destroy(BSSysInfoSystemUtility_QInstance());
    BSDiscBootSystemUtility_QInstance()->Reset();
    BSSaveDataSystemUtility_QInstance()->Reset();
    BSSystemUtilitiesStrings_QInstance()->Reset();
    BSGameDataSystemUtility_Destroy(BSGameDataSystemUtility_QInstance());
    BSCacheDriveSystemUtility_Destroy(BSCacheDriveSystemUtility_QInstance());
    memset(block, 0, sizeof(block));
    bLostFocus = 0;
    eRegion = 0;
    pEventNotificationCallback = 0;
    pFocusNotificationCallback = 0;
    Clear();
    iRequireMinimumProcessor = 0;
    Finish(0);
}
}   // namespace ns_BSSystemUtility_Destroy

// @f4 0x14292c6c0  bssystemutilities/BSSystemUtility.cpp:253
namespace ns_BSSystemUtility_Update {
struct BSSystemUtility {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
};


void BSSystemUtility_Update(__int64 self)
{
    (*(__int64*)((char*)((__int64)(self))));
    ((BSSystemUtility*)((__int64)(self)))->s5();
    return;
}
}   // namespace ns_BSSystemUtility_Update

// @f4 0x14292c6d0  bssystemutilities/BSSystemUtility.cpp:125
namespace ns_BSSystemUtility_GetUserSignedIn {
struct BSSystemUtility {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
};


void BSSystemUtility_GetUserSignedIn(__int64 self)
{
    (*(__int64*)((char*)((__int64)(self))));
    ((BSSystemUtility*)((__int64)(self)))->s6();
    return;
}
}   // namespace ns_BSSystemUtility_GetUserSignedIn

// @f4 0x14292c6e0  bssystemutilities/BSSystemUtility.cpp:135
namespace ns_BSSystemUtility_GetUserNameA {
struct BSSystemUtility {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
};


void BSSystemUtility_GetUserNameA(__int64 self)
{
    (*(__int64*)((char*)((__int64)(self))));
    ((BSSystemUtility*)((__int64)(self)))->s7();
    return;
}
}   // namespace ns_BSSystemUtility_GetUserNameA

// @f4 0x14292c6f0  bssystemutilities/BSSystemUtility.cpp:147
namespace ns_BSSystemUtility_GetUserIcon {
struct BSSystemUtility {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
};


void BSSystemUtility_GetUserIcon(__int64 self)
{
    (*(__int64*)((char*)((__int64)(self))));
    ((BSSystemUtility*)((__int64)(self)))->s8();
    return;
}
}   // namespace ns_BSSystemUtility_GetUserIcon

// @f4 0x14292c700  bssystemutilities/BSSystemUtility.cpp:163
namespace ns_BSSystemUtility_AuthenticateUser {
struct BSSystemUtility;

struct BSSystemUtility
{
    virtual void vf0();
    virtual void GetAuthenticationInfo();
    virtual void QHardwareDipSwitch();
    virtual void DoInitialize();
    virtual void DoDestroy();
    virtual void DoUpdate();
    virtual void DoGetUserSignedIn();
    virtual void DoGetUserName();
    virtual void DoGetUserIcon();
    virtual void DoDisplaySelectUserDialog();
    virtual void DoDisplayNoUserWarningDialog();
    virtual void DoDisplaySelectUserDialogAsync();
    virtual void DoDisplayMarketplaceDialog();
    virtual void DoGetAdditionalContentIsOwned();
    virtual void DoGetAdditionalContentIsInstalled();
    virtual void DoGetAdditionalContentIsAvailable();
    virtual void DoGetAdditionalContentIsDownloaded();
    virtual void DoDeleteAdditionalContent();
    virtual void DoGetAdditionalContentDataPrefix();
    virtual void DoRequireMinimumProcessorResources();
    virtual void DoSetUserFromController();
    virtual void DoResumeDeferredSignOut();
    virtual void DoAuthenticateUser();
    void AuthenticateUser();
};


void BSSystemUtility::AuthenticateUser()
{
    DoAuthenticateUser();
}
}   // namespace ns_BSSystemUtility_AuthenticateUser

// @f4 0x14292c710  bssystemutilities/BSSystemUtility.cpp:155
namespace ns_BSSystemUtility_DisplaySelectUserDialog {
// src: PC_PDB_2019 0x14292c710
class BSSystemUtility
{
public:
    void DisplayNoUserWarningDialog();

private:
    virtual void Slot0();
    virtual void GetAuthenticationInfo();
    virtual void QHardwareDipSwitch();
    virtual void DoInitialize();
    virtual void DoDestroy();
    virtual void DoUpdate();
    virtual void DoGetUserSignedIn();
    virtual void DoGetUserName();
    virtual void DoGetUserIcon();

    // src: reasoned from the warning dialog wrapper
    virtual void DisplayNoUserWarningDialogImpl();
};

// src: PC_PDB_2019 0x14292c710
void BSSystemUtility::DisplayNoUserWarningDialog()
{
    DisplayNoUserWarningDialogImpl();
}
}   // namespace ns_BSSystemUtility_DisplaySelectUserDialog

// @f4 0x14292c720  bssystemutilities/BSSystemUtility.cpp:171
namespace ns_BSSystemUtility_DisplaySelectUserDialogAsync {
struct BSSystemUtility {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
};


void BSSystemUtility_DisplaySelectUserDialogAsync(__int64 self)
{
    (*(__int64*)((char*)((__int64)(self))));
    ((BSSystemUtility*)((__int64)(self)))->s11();
    return;
}
}   // namespace ns_BSSystemUtility_DisplaySelectUserDialogAsync

// @f4 0x14292c730  bssystemutilities/BSSystemUtility.cpp:179
namespace ns_BSSystemUtility_DisplayNoUserWarningDialog {
struct BSSystemUtility {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
};


void BSSystemUtility_DisplayNoUserWarningDialog(__int64 self)
{
    (*(__int64*)((char*)((__int64)(self))));
    ((BSSystemUtility*)((__int64)(self)))->s10();
    return;
}
}   // namespace ns_BSSystemUtility_DisplayNoUserWarningDialog

// @f4 0x14292c740  bssystemutilities/BSSystemUtility.cpp:187
namespace ns_BSSystemUtility_DisplayMarketplaceDialog {
struct BSSystemUtility {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12();
};


void BSSystemUtility_DisplayMarketplaceDialog(__int64 self)
{
    (*(__int64*)((char*)((__int64)(self))));
    ((BSSystemUtility*)((__int64)(self)))->s12();
    return;
}
}   // namespace ns_BSSystemUtility_DisplayMarketplaceDialog

// @f4 0x14292c750  bssystemutilities/BSSystemUtility.cpp:195
namespace ns_BSSystemUtility_GetAdditionalContentIsOwned {
struct BSSystemUtility {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12();
    virtual void s13();
};


void BSSystemUtility_GetAdditionalContentIsOwned(__int64 self)
{
    (*(__int64*)((char*)((__int64)(self))));
    ((BSSystemUtility*)((__int64)(self)))->s13();
    return;
}
}   // namespace ns_BSSystemUtility_GetAdditionalContentIsOwned

// @f4 0x14292c760  bssystemutilities/BSSystemUtility.cpp:211
namespace ns_BSSystemUtility_GetAdditionalContentIsAvailable {
struct BSSystemUtility {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12();
    virtual void s13();
    virtual void s14();
    virtual void s15();
};


void BSSystemUtility_GetAdditionalContentIsAvailable(__int64 self)
{
    (*(__int64*)((char*)((__int64)(self))));
    ((BSSystemUtility*)((__int64)(self)))->s15();
    return;
}
}   // namespace ns_BSSystemUtility_GetAdditionalContentIsAvailable

// @f4 0x14292c770  bssystemutilities/BSSystemUtility.cpp:203
namespace ns_BSSystemUtility_GetAdditionalContentIsInstalled {
// src: PC_PDB_2019 0x14292c770
class BSSystemUtility
{
public:
    bool GetAdditionalContentIsInstalled(unsigned int aDLCIndex) const;

private:
    // src: reasoned from virtual dispatch order. Earlier slots are unidentified.
    virtual void Unk00();
    virtual void GetAuthenticationInfo();
    virtual void QHardwareDipSwitch();
    virtual void DoInitialize();
    virtual void DoDestroy();
    virtual void DoUpdate();
    virtual void DoGetUserSignedIn();
    virtual void DoGetUserName();
    virtual void DoGetUserIcon();
    virtual void DoDisplaySelectUserDialog();
    virtual void DoDisplayNoUserWarningDialog();
    virtual void DoDisplaySelectUserDialogAsync();
    virtual void DoDisplayMarketplaceDialog();
    virtual void DoGetAdditionalContentIsOwned();
    virtual bool GetAdditionalContentIsInstalledImpl(unsigned int aDLCIndex) const;
};

// src: PC_PDB_2019 0x14292c770
bool BSSystemUtility::GetAdditionalContentIsInstalled(unsigned int aDLCIndex) const
{
    return GetAdditionalContentIsInstalledImpl(aDLCIndex);
}
}   // namespace ns_BSSystemUtility_GetAdditionalContentIsInstalled

// @f4 0x14292c780  bssystemutilities/BSSystemUtility.cpp:219
namespace ns_BSSystemUtility_GetAdditionalContentIsDownloaded {
struct BSSystemUtility;

struct BSSystemUtility
{
    virtual void vf0();
    virtual void GetAuthenticationInfo();
    virtual void QHardwareDipSwitch();
    virtual void DoInitialize();
    virtual void DoDestroy();
    virtual void DoUpdate();
    virtual void DoGetUserSignedIn();
    virtual void DoGetUserName();
    virtual void DoGetUserIcon();
    virtual void DoDisplaySelectUserDialog();
    virtual void DoDisplayNoUserWarningDialog();
    virtual void DoDisplaySelectUserDialogAsync();
    virtual void DoDisplayMarketplaceDialog();
    virtual void DoGetAdditionalContentIsOwned();
    virtual void DoGetAdditionalContentIsInstalled();
    virtual void DoGetAdditionalContentIsAvailable();
    virtual void DoGetAdditionalContentIsDownloaded();
    void GetAdditionalContentIsDownloaded();
};


void BSSystemUtility::GetAdditionalContentIsDownloaded()
{
    DoGetAdditionalContentIsDownloaded();
}
}   // namespace ns_BSSystemUtility_GetAdditionalContentIsDownloaded

// @f4 0x14292c790  bssystemutilities/BSSystemUtility.cpp:227
namespace ns_BSSystemUtility_DeleteAdditionalContent {
struct BSSystemUtility;

struct BSSystemUtility
{
    virtual void vf0();
    virtual void GetAuthenticationInfo();
    virtual void QHardwareDipSwitch();
    virtual void DoInitialize();
    virtual void DoDestroy();
    virtual void DoUpdate();
    virtual void DoGetUserSignedIn();
    virtual void DoGetUserName();
    virtual void DoGetUserIcon();
    virtual void DoDisplaySelectUserDialog();
    virtual void DoDisplayNoUserWarningDialog();
    virtual void DoDisplaySelectUserDialogAsync();
    virtual void DoDisplayMarketplaceDialog();
    virtual void DoGetAdditionalContentIsOwned();
    virtual void DoGetAdditionalContentIsInstalled();
    virtual void DoGetAdditionalContentIsAvailable();
    virtual void DoGetAdditionalContentIsDownloaded();
    virtual void DoDeleteAdditionalContent();
    void DeleteAdditionalContent();
};


void BSSystemUtility::DeleteAdditionalContent()
{
    DoDeleteAdditionalContent();
}
}   // namespace ns_BSSystemUtility_DeleteAdditionalContent

// @f4 0x14292c7a0  bssystemutilities/BSSystemUtility.cpp:235
namespace ns_BSSystemUtility_GetAdditionalContentDataPrefix {
struct BSSystemUtility;

struct BSSystemUtility
{
    virtual void vf0();
    virtual void GetAuthenticationInfo();
    virtual void QHardwareDipSwitch();
    virtual void DoInitialize();
    virtual void DoDestroy();
    virtual void DoUpdate();
    virtual void DoGetUserSignedIn();
    virtual void DoGetUserName();
    virtual void DoGetUserIcon();
    virtual void DoDisplaySelectUserDialog();
    virtual void DoDisplayNoUserWarningDialog();
    virtual void DoDisplaySelectUserDialogAsync();
    virtual void DoDisplayMarketplaceDialog();
    virtual void DoGetAdditionalContentIsOwned();
    virtual void DoGetAdditionalContentIsInstalled();
    virtual void DoGetAdditionalContentIsAvailable();
    virtual void DoGetAdditionalContentIsDownloaded();
    virtual void DoDeleteAdditionalContent();
    virtual void DoGetAdditionalContentDataPrefix();
    void GetAdditionalContentDataPrefix();
};


void BSSystemUtility::GetAdditionalContentDataPrefix()
{
    DoGetAdditionalContentDataPrefix();
}
}   // namespace ns_BSSystemUtility_GetAdditionalContentDataPrefix

// @f4 0x14292c7b0  bssystemutilities/BSSystemUtility.cpp:245
namespace ns_BSSystemUtility_SetUserFromController {
struct BSSystemUtility;

struct BSSystemUtility
{
    virtual void vf0();
    virtual void GetAuthenticationInfo();
    virtual void QHardwareDipSwitch();
    virtual void DoInitialize();
    virtual void DoDestroy();
    virtual void DoUpdate();
    virtual void DoGetUserSignedIn();
    virtual void DoGetUserName();
    virtual void DoGetUserIcon();
    virtual void DoDisplaySelectUserDialog();
    virtual void DoDisplayNoUserWarningDialog();
    virtual void DoDisplaySelectUserDialogAsync();
    virtual void DoDisplayMarketplaceDialog();
    virtual void DoGetAdditionalContentIsOwned();
    virtual void DoGetAdditionalContentIsInstalled();
    virtual void DoGetAdditionalContentIsAvailable();
    virtual void DoGetAdditionalContentIsDownloaded();
    virtual void DoDeleteAdditionalContent();
    virtual void DoGetAdditionalContentDataPrefix();
    virtual void DoRequireMinimumProcessorResources();
    virtual void DoSetUserFromController();
    void SetUserFromController();
};


void BSSystemUtility::SetUserFromController()
{
    DoSetUserFromController();
}
}   // namespace ns_BSSystemUtility_SetUserFromController

// @f4 0x14292c7c0  bssystemutilities/BSSystemUtility.cpp:273
namespace ns_BSSystemUtility_ResumeDeferredSignOut {
struct BSSystemUtility;

struct BSSystemUtility
{
    virtual void vf0();
    virtual void GetAuthenticationInfo();
    virtual void QHardwareDipSwitch();
    virtual void DoInitialize();
    virtual void DoDestroy();
    virtual void DoUpdate();
    virtual void DoGetUserSignedIn();
    virtual void DoGetUserName();
    virtual void DoGetUserIcon();
    virtual void DoDisplaySelectUserDialog();
    virtual void DoDisplayNoUserWarningDialog();
    virtual void DoDisplaySelectUserDialogAsync();
    virtual void DoDisplayMarketplaceDialog();
    virtual void DoGetAdditionalContentIsOwned();
    virtual void DoGetAdditionalContentIsInstalled();
    virtual void DoGetAdditionalContentIsAvailable();
    virtual void DoGetAdditionalContentIsDownloaded();
    virtual void DoDeleteAdditionalContent();
    virtual void DoGetAdditionalContentDataPrefix();
    virtual void DoRequireMinimumProcessorResources();
    virtual void DoSetUserFromController();
    virtual void DoResumeDeferredSignOut();
    void ResumeDeferredSignOut();
};


void BSSystemUtility::ResumeDeferredSignOut()
{
    DoResumeDeferredSignOut();
}
}   // namespace ns_BSSystemUtility_ResumeDeferredSignOut

// @f4 0x14292c7d0  bssystemutilities/BSSystemUtility.cpp:261
// The object whose mode changes.  src: reasoned name
struct ModeOwner {
    uint8_t m_pad00[0xa0];
    void (*m_callback)(uint32_t mode);  // +0xa0
    uint8_t m_padA8[0x14];
    uint8_t m_modeBC;                   // +0xbc
};

// Notifies the owner when the mode changes, then records the new mode.
// src: reasoned name
void SetMode(ModeOwner* self, uint8_t mode)
{
    if (mode != self->m_modeBC && self->m_callback != 0)
        self->m_callback(mode);

    self->m_modeBC = mode;
}

// @f4 0x14292c830  bssystemutilities/BSSystemUtility.cpp:115
namespace ns_BSSystemUtility_RequireMinimumProcessorResources {
class BSSystemUtility {
public:
    virtual void Unk00();
    virtual void GetAuthenticationInfo();
    virtual void QHardwareDipSwitch();
    virtual void DoInitialize();
    virtual void DoDestroy();
    virtual void DoUpdate();
    virtual void DoGetUserSignedIn();
    virtual void DoGetUserName();
    virtual void DoGetUserIcon();
    virtual void DoDisplaySelectUserDialog();
    virtual void DoDisplayNoUserWarningDialog();
    virtual void DoDisplaySelectUserDialogAsync();
    virtual void DoDisplayMarketplaceDialog();
    virtual void DoGetAdditionalContentIsOwned();
    virtual void DoGetAdditionalContentIsInstalled();
    virtual void DoGetAdditionalContentIsAvailable();
    virtual void DoGetAdditionalContentIsDownloaded();
    virtual void DoDeleteAdditionalContent();
    virtual void DoGetAdditionalContentDataPrefix();
    virtual void SetActive(bool active);  // slot 19
    char pad08[0xd8];
    int32_t iRequireMinimumProcessor;  // E0
public:
    void RequireMinimumProcessorResources(bool add);
};

// Adds or removes a user and reports whether any are left (slot 19).
void BSSystemUtility::RequireMinimumProcessorResources(bool aRequire)
{
    iRequireMinimumProcessor += aRequire ? 1 : -1;
    SetActive(iRequireMinimumProcessor > 0);
}
}   // namespace ns_BSSystemUtility_RequireMinimumProcessorResources

// @f4 0x14292c860  bssystemutilities/BSSystemUtility.cpp:27
uint64_t memset_2(uint64_t, uint32_t, uint32_t);

extern unsigned char BSSystemUtility_vftable[];

uint64_t BSSystemUtility_ctor(uint64_t self)
{
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(BSSystemUtility_vftable);
    *reinterpret_cast<uint64_t*>((self + 8) + 0x80) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>((self + 8) + 0x88) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>((self + 8) + 0x90) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>((self + 8) + 0x98) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint32_t*>((self + 8) + 0xa8) = 0;
    *reinterpret_cast<uint8_t*>((self + 8) + 0xac) = static_cast<uint8_t>(0);
    *reinterpret_cast<uint32_t*>((self + 8) + 0xb0) = 0;
    *reinterpret_cast<uint16_t*>((self + 8) + 0xb4) = static_cast<uint16_t>(0);
    *reinterpret_cast<uint64_t*>((self + 8) + 0xd0) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint32_t*>((self + 8) + 0xd8) = 0;
    *reinterpret_cast<uint16_t*>((self + 8) + 0xdc) = static_cast<uint16_t>(0);
    memset_2((self + 8), 0, 0x80);
    return self;
}

// @f4 0x14292c8f0
namespace ns_BSSystemUtility_scalar_deleting_dtor {
struct BSSystemUtility;
struct Object2;
struct Object3;

struct BSSystemUtility
{
    void* m0; // +0x0
    uint8_t pad8[0xb8];
    unsigned char mc0; // +0xc0
};

struct Object2
{
    uint8_t pad0[0x18];
    Object3* m18; // +0x18
};

struct Object3
{
    virtual void _Copy();
    virtual void _Move();
    virtual void _Do_call();
    virtual void _Target_type();
    virtual void* _Delete_this(bool);
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char BSSystemUtility_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_Deallocate(void*, BSSystemUtility*, int);
void* MemoryManager_UpdateInitState(void*, void*);

BSSystemUtility* BSSystemUtility_scalar_deleting_dtor(BSSystemUtility* apArg1, int apArg2)
{
    apArg1->m0 = BSSystemUtility_vftable;
    Object2* sub = (Object2*)&apArg1->mc0;
    if (sub->m18 != 0)
    {
        sub->m18->_Delete_this((sub->m18 != (void*)sub));
        sub->m18 = 0;
    }
    if (sub->m18 != 0)
    {
        sub->m18->_Delete_this((sub->m18 != (void*)sub));
        sub->m18 = 0;
    }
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
}   // namespace ns_BSSystemUtility_scalar_deleting_dtor

// @f4 0x14292c9a0  bssystemutilities/BSSystemUtility.h:331
class BSSystemUtility;

void BSSystemUtility_DoAuthenticateUser(BSSystemUtility*)
{
}

// @f4 0x14292c9b0  bssystemutilities/BSSystemUtility.h:279
class BSSystemUtility;

void BSSystemUtility_DoDestroy(BSSystemUtility*)
{
}

// @f4 0x14292c9c0  bssystemutilities/BSSystemUtility.h:301
class BSSystemUtility;

void BSSystemUtility_DoDisplayMarketplaceDialog(BSSystemUtility*)
{
}

// @f4 0x14292c9d0  bssystemutilities/BSSystemUtility.h:310
class BSSystemUtility;

bool BSSystemUtility_DoGetAdditionalContentIsAvailable(const BSSystemUtility*)
{
    return false;
}

// @f4 0x14292c9e0  bssystemutilities/BSSystemUtility.h:313
class BSSystemUtility;

bool BSSystemUtility_DoGetAdditionalContentIsDownloaded(const BSSystemUtility*)
{
    return false;
}

// @f4 0x14292c9f0  bssystemutilities/BSSystemUtility.h:307
class BSSystemUtility;

bool BSSystemUtility_DoGetAdditionalContentIsInstalled(const BSSystemUtility*)
{
    return false;
}

// @f4 0x14292ca00  bssystemutilities/BSSystemUtility.h:304
class BSSystemUtility;

bool BSSystemUtility_DoGetAdditionalContentIsOwned(const BSSystemUtility*)
{
    return false;
}

// @f4 0x14292ca10  bssystemutilities/BSSystemUtility.h:277
class BSSystemUtility;

void BSSystemUtility_DoInitialize(BSSystemUtility*)
{
}

// @f4 0x14292ca20  bssystemutilities/BSSystemUtility.h:281
class BSSystemUtility;

void BSSystemUtility_DoUpdate(BSSystemUtility*)
{
}

// @f4 0x14292ca30  bssystemutilities/BSSystemUtility.h:84
class BSSystemUtility;

void BSSystemUtility_GetAuthenticationInfo(BSSystemUtility*)
{
}
