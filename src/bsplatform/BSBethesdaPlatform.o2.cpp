// Functions of bsplatform/BSBethesdaPlatform in the original source (src: PDB 1.10.155).
#define _VARIADIC_MAX 10
#include "f4_common.h"
#include <stdlib.h>
#include <intrin.h>
#include "MemoryManager.h"
#include <functional>
#include <utility>
#include "BSTArray.h"
#include <stddef.h>
#include <memory>
#include <map>
#include "BSSpinLock.h"
#include <Windows.h>
#include <type_traits>
#include <stdarg.h>
#include <stdio.h>
#include <emmintrin.h>
#include <windows.h>
#include "BSTSingletonSDM.h"
#include "shared/DynamicMemoryManagementPol.h"
#include "BSTArray_inst.h"
#include "shared/BSStorage.h"
#include "enums/BSPlatform.h"

// @f4 0x142572260  bsplatform/BSBethesdaPlatform.cpp:159
namespace ns_BSPlatform_BSBethesdaPlatform_Initialize {
// ---- globals of the unit -------------------------------------------------
extern bool bEnableBNetPlatform_uValue_str;                 // bEnableBNetPlatform
extern const char str_FALLOUT4[];         // "FALLOUT4"
extern const char* sLanguage_uValue_str;          // sLanguage.uValue.str
extern const char* sBNetEnvironment_uValue_str;          // sBNetEnvironment.uValue.str
extern const char str_empty[];         // empty text used as the default value
extern unsigned int uBdkJobThreadCount;         // uBdkJobThreadCount

// ---- helpers of the platform --------------------------------------------
void BSPlatform_BSBethesdaPlatform_SetCountryCode(void* platform, const char* countryCode);
void BSPlatform_BSBethesdaPlatform_SetLanguageCode(void* platform, const char* languageCode);
void BSPlatform_BSBNetEnvironment_SetEnvironment(void* environment, const char* name, bool a, bool b, int issuerId);
unsigned __int64 bnet_impl_StringUtil_CodePointLength_char(const char* text);
void bnet_impl_detail_FixedString_Append_char_256_0_1(void* destination, const char* text);
void bnet_impl_detail_FixedString_Append_33_0_uint64(void* destination, const char* text, unsigned __int64 length);
void bnet_impl_detail_FixedString_Append_char_129_0(void* destination, const char* text);
void OnBDKError();
void bnet_ServerInfo_UrlPort_dtor(void* serverInfo);
void bnet_impl_StringUtil_SafeCopy_char(const char* source, char* destination, unsigned __int64 size);
void bnet_ServerInfo_ctor_Gateway(void* serverInfo, unsigned char target);
void bnet_BNetOption_SetSystemEnabled(void* option, int server, bool enabled);
void bnet_BNetOption_SetJobThreadCount(void* option, unsigned int count);
int bnet_LanguageStringToEnum(const char* language);
void BSPlatform_BSCreationClubManager_Initialize(void* manager);
void BSPlatform_BSBizIntEventManager_HandleBNetInitialize(void* eventManager);

// ---- bnet value types ---------------------------------------------------
template <int N> struct FixedString {
    unsigned __int64 m_reserved;
    unsigned __int64 m_length;
    char m_buffer[N];

    void Clear() { m_length = 0; m_buffer[0] = 0; }
};

namespace bnet {
class Allocator {
public:
    void* m_allocate;
    void* m_release;
    void* m_context;
};

struct _bnet_Allocator_ctor_uint64 : Allocator {
    _bnet_Allocator_ctor_uint64(void* (*allocate)(unsigned __int64), void (*release)(void*));
};

enum LoggerSeverity {};
enum LoggerChannel {};

struct Product {
    char m_name[128];                          // 0x00
    char m_version[32];                        // 0x80
    FixedString<256> m_beamKey;                // 0xa0
    FixedString<33> m_webPurifyKey;            // 0x1b0
    FixedString<256> m_oauthClientId;          // 0x1e8
    FixedString<33> m_applicationId;           // 0x2f8
    FixedString<256> m_notificationsProductId; // 0x330
    FixedString<33> m_gspApiKey;               // 0x440
    FixedString<256> m_bnetKey;                // 0x478
    bool m_shouldUseBeamAuth;                  // 0x588
    __int64 m_loggingProductId;                // 0x590
    FixedString<129> m_loggingSecretKey;       // 0x598
    int m_BILoggingPlatform;                   // 0x630
    bool m_automatedMetricsLogging;            // 0x634
};

struct BNetOption {
    unsigned char m_data[0x360];
    ~BNetOption();
};

struct _bnet_BNetOption_ctor_Allocator : BNetOption {
    _bnet_BNetOption_ctor_Allocator(const Allocator& allocator, void (*logger)(LoggerSeverity, LoggerChannel, const char*), unsigned int count, bool flag);
};

struct _bnet_MakeCallback_BNetErrorResult {
    unsigned char m_data[0x150];
    _bnet_MakeCallback_BNetErrorResult(void (*handler)());
    ~_bnet_MakeCallback_BNetErrorResult() { m_data[0] = 0; }
};

class Gateway {
public:
    enum Environment {};
    unsigned char m_target;
};

class ServerInfo {
public:
    struct UrlPort {
        unsigned char m_data[0x230];
        ~UrlPort();
    };
    UrlPort m_ports[20];
    unsigned char m_tail[0x10];
};

struct _bnet_ServerInfo_ctor_Gateway : ServerInfo {
    _bnet_ServerInfo_ctor_Gateway(Gateway gateway);
};
}

unsigned char BSPlatform_ConvertBdk(int environment);
bnet::Gateway* bnet_Gateway_ctor_Environment(bnet::Gateway* gateway, unsigned char environment);

// ---- platform classes ---------------------------------------------------
int bnet_BNet_Initialize_BNetOption(void* product, int language, void* servers, void* terminatedCallback, const bnet::_bnet_MakeCallback_BNetErrorResult& callback, void* option);

namespace BSPlatform {
class BSBethesdaPlatform;

class BSBNetAccountManager {
public:
    void* m_unused0;
    void* m_unused1;
    void* m_unused2;
    void* m_unused3;
    BSBNetAccountManager(BSBethesdaPlatform* platform);
    void Initialize(int productId);
};

class BSModsManager {
public:
    void* m_unused0;
    void* m_unused1;
    void* m_unused2;
    void* m_unused3;
    void* m_unused4;
    void* m_unused5;
    void* m_unused6;
    BSModsManager(BSBethesdaPlatform* platform, BSBNetAccountManager* accountManager);
    void Initialize();
};

class BSCreationClubManager {
public:
    void* m_unused0;
    void* m_unused1;
    void* m_unused2;
    void* m_unused3;
    void* m_unused4;
    BSCreationClubManager(BSBethesdaPlatform* platform, BSBNetAccountManager* accountManager);
};

class BSCoreServicesManager {
public:
    void* m_unused0;
    void* m_unused1;
    void* m_unused2;
    void* m_unused3;
    BSCoreServicesManager(BSBethesdaPlatform* platform);
    void Initialize(int productId);
};

struct BSBNetEnvironment {
    int eEnvironment;                     // 0x00
    unsigned char m_pad04[4];
    const char* sBeamKey;                 // 0x08
    unsigned char m_pad10[8];
    const char* sOAuthId;                 // 0x18
    unsigned char m_pad20[8];
    int iEntitlementsProductId;           // 0x28
    int iMotdProductId;                   // 0x2c
    const char* sLoggingKey;              // 0x30
    unsigned char m_pad38[8];
    int iLoggingProductId;                // 0x40
    unsigned char m_pad44[0x2c];
};

struct BSString {
    const char* pString;
    void* pAllocationInfo;

    const char* c_str() const { return pString != 0 ? pString : str_empty; }
};

class BSBethesdaPlatform {
public:
    unsigned char m_pad00[9];
    bool bEnablePlatform;                                  // 0x09
    bool bInitialized;                                     // 0x0a
    bool bEditor;                                          // 0x0b
    unsigned char m_pad0c[4];
    BSBNetEnvironment Environment;                         // 0x10
    BSString sCountryCode;                                 // 0x80
    BSString sLanguageCode;                                // 0x90
    BSBNetAccountManager* pAccountManager;                 // 0xa0
    BSModsManager* pModsManager;                           // 0xa8
    BSCreationClubManager* pCreationClubManager;           // 0xb0
    BSCoreServicesManager* pCoreServicesManager;           // 0xb8
    unsigned char BizIntEventManager[0x88];                // 0xc0
    unsigned char AsyncRequests[0x38];                     // 0x148
    void* pTerminatedCallback;                             // 0x180

    void Initialize(bool abEditor, int aiIssuerId);        // src: PC_PDB_2019 0x142572260
};
}

// Starts the platform services: the Bethesda.net gateway, the account, mods, Creation Club and core services managers.
void BSPlatform::BSBethesdaPlatform::Initialize(bool abEditor, int aiIssuerId)
{
    this->bEnablePlatform = bEnableBNetPlatform_uValue_str;
    this->bEditor = abEditor;

    if (this->bEnablePlatform && !this->bInitialized)
    {
        bnet::Product bnetProduct;

        BSPlatform_BSBethesdaPlatform_SetCountryCode(this, 0);
        BSPlatform_BSBethesdaPlatform_SetLanguageCode(this, sLanguage_uValue_str);

        BSPlatform_BSBNetEnvironment_SetEnvironment(&this->Environment, sBNetEnvironment_uValue_str, true, this->bEditor, aiIssuerId);

        const char* pString = this->Environment.sBeamKey != 0 ? this->Environment.sBeamKey : str_empty;

        bnetProduct.m_beamKey.Clear();
        bnet_impl_detail_FixedString_Append_char_256_0_1(&bnetProduct.m_beamKey, pString);

        bnetProduct.m_webPurifyKey.Clear();
        bnet_impl_detail_FixedString_Append_33_0_uint64(&bnetProduct.m_webPurifyKey, str_empty, bnet_impl_StringUtil_CodePointLength_char(str_empty));

        bnetProduct.m_oauthClientId.Clear();
        bnetProduct.m_applicationId.Clear();
        bnetProduct.m_notificationsProductId.Clear();
        bnetProduct.m_gspApiKey.Clear();
        bnet_impl_detail_FixedString_Append_33_0_uint64(&bnetProduct.m_gspApiKey, str_empty, bnet_impl_StringUtil_CodePointLength_char(str_empty));

        bnetProduct.m_bnetKey.Clear();
        bnetProduct.m_shouldUseBeamAuth = true;
        bnetProduct.m_loggingProductId = 0;
        bnetProduct.m_loggingSecretKey.Clear();
        bnetProduct.m_BILoggingPlatform = 0;
        bnetProduct.m_automatedMetricsLogging = true;

        bnet_impl_StringUtil_SafeCopy_char(str_empty, bnetProduct.m_name, 0x80);
        bnet_impl_StringUtil_SafeCopy_char(str_empty, bnetProduct.m_version, 0x20);
        bnet_impl_StringUtil_SafeCopy_char(str_FALLOUT4, bnetProduct.m_name, 0x80);

        bnetProduct.m_shouldUseBeamAuth = true;

        const char* pOAuthId = this->Environment.sOAuthId != 0 ? this->Environment.sOAuthId : str_empty;
        bnetProduct.m_oauthClientId.Clear();
        bnet_impl_detail_FixedString_Append_char_256_0_1(&bnetProduct.m_oauthClientId, pOAuthId);

        const char* pLoggingKey = this->Environment.sLoggingKey != 0 ? this->Environment.sLoggingKey : str_empty;
        bnetProduct.m_loggingSecretKey.Clear();
        bnet_impl_detail_FixedString_Append_char_129_0(&bnetProduct.m_loggingSecretKey, pLoggingKey);

        bnetProduct.m_loggingProductId = this->Environment.iLoggingProductId;
        bnetProduct.m_automatedMetricsLogging = false;

        bnet::Gateway gateway;
        bnet::_bnet_ServerInfo_ctor_Gateway bnetServers(*bnet_Gateway_ctor_Environment(&gateway, BSPlatform_ConvertBdk(this->Environment.eEnvironment)));

        bnet::_bnet_BNetOption_ctor_Allocator bnetOptions(bnet::_bnet_Allocator_ctor_uint64(malloc, free), 0, 4, false);
        bnet_BNetOption_SetSystemEnabled(&bnetOptions, 5, true);
        bnet_BNetOption_SetSystemEnabled(&bnetOptions, 15, true);
        bnet_BNetOption_SetSystemEnabled(&bnetOptions, 4, true);
        bnet_BNetOption_SetSystemEnabled(&bnetOptions, 14, true);
        bnet_BNetOption_SetSystemEnabled(&bnetOptions, 2, true);
        bnet_BNetOption_SetSystemEnabled(&bnetOptions, 6, true);
        bnet_BNetOption_SetSystemEnabled(&bnetOptions, 10, true);
        bnet_BNetOption_SetJobThreadCount(&bnetOptions, uBdkJobThreadCount);


        int bnetResult = bnet_BNet_Initialize_BNetOption(&bnetProduct,
                                       bnet_LanguageStringToEnum(this->sLanguageCode.c_str()),
                                       &bnetServers,
                                       this->pTerminatedCallback, bnet::_bnet_MakeCallback_BNetErrorResult(OnBDKError), &bnetOptions);

        if (bnetResult == 0)
        {
            this->bInitialized = true;

            if (this->pAccountManager == 0)
            {
                BSBNetAccountManager* pManager = new BSBNetAccountManager(this);
                this->pAccountManager = pManager;
                if (pManager != 0)
                    pManager->Initialize(this->Environment.iEntitlementsProductId);
            }

            if (this->pModsManager == 0)
            {
                this->pModsManager = new BSModsManager(this, this->pAccountManager);
                if (this->pModsManager != 0)
                    this->pModsManager->Initialize();
            }

            if (this->pCreationClubManager == 0)
            {
                this->pCreationClubManager = new BSCreationClubManager(this, this->pAccountManager);
                if (this->pCreationClubManager != 0)
                    BSPlatform_BSCreationClubManager_Initialize(this->pCreationClubManager);
            }

            if (this->pCoreServicesManager == 0)
            {
                this->pCoreServicesManager = new BSCoreServicesManager(this);
                if (this->pCoreServicesManager != 0)
                    this->pCoreServicesManager->Initialize(this->Environment.iMotdProductId);
            }

            BSPlatform_BSBizIntEventManager_HandleBNetInitialize(this->BizIntEventManager);
        }
    }
}
}   // namespace ns_BSPlatform_BSBethesdaPlatform_Initialize

// @f4 0x142572740  bsplatform/BSBethesdaPlatform.cpp:258
namespace ns_BSPlatform_BSBethesdaPlatform_Shutdown {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* manager, void* state);

struct BSBethesdaPlatform {
    uint8_t unk00[0xa0];
    void* accountManager;
    void* modsManager;
    void* contentManager;
    void* coreServices;
    uint8_t eventManager[8];
    void Shutdown();
};

void BSPlatform_BSBizIntEventManager_HandleBNetShutdown(void* eventManager);
void BSPlatform_BSCoreServicesManager_Shutdown(void* manager);
void BSPlatform_BSCreationClubManager_Shutdown(void* manager);
void BSPlatform_BSModsManager_Shutdown(void* manager);
void BSPlatform_BSBNetAccountManager_Shutdown(void* manager);
void bnet_BNet_Terminate();
void BSPlatform_BSCoreServicesManager_dtor(void* manager);
void BSPlatform_BSCreationClubManager_dtor(void* manager);
void BSPlatform_BSModsManager_dtor(void* manager);
void BSPlatform_BSBNetAccountManager_dtor(void* manager);

// Shuts down the platform services, then destroys and frees each manager.
void BSBethesdaPlatform::Shutdown()
{
    BSPlatform_BSBizIntEventManager_HandleBNetShutdown(eventManager);
    if (this->coreServices) {
        BSPlatform_BSCoreServicesManager_Shutdown(this->coreServices);
    }
    if (this->contentManager) {
        BSPlatform_BSCreationClubManager_Shutdown(this->contentManager);
    }
    if (this->modsManager) {
        BSPlatform_BSModsManager_Shutdown(this->modsManager);
    }
    if (this->accountManager) {
        BSPlatform_BSBNetAccountManager_Shutdown(this->accountManager);
    }
    bnet_BNet_Terminate();

    void* coreServices = this->coreServices;
    if (coreServices) {
        BSPlatform_BSCoreServicesManager_dtor(coreServices);
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(coreServices, false);
    }
    void* contentManager = this->contentManager;
    this->coreServices = 0;
    if (contentManager) {
        BSPlatform_BSCreationClubManager_dtor(contentManager);
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(contentManager, false);
    }
    void* modsManager = this->modsManager;
    this->contentManager = 0;
    if (modsManager) {
        BSPlatform_BSModsManager_dtor(modsManager);
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(modsManager, false);
    }
    void* accountManager = this->accountManager;
    this->modsManager = 0;
    if (accountManager) {
        BSPlatform_BSBNetAccountManager_dtor(accountManager);
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(accountManager, false);
    }
    this->accountManager = 0;
}
}   // namespace ns_BSPlatform_BSBethesdaPlatform_Shutdown

// @f4 0x1425728f0  bsplatform/BSBethesdaPlatform.cpp:300
namespace ns_BSPlatform_BSBethesdaPlatform_Update {
struct BSBethesdaPlatform;

struct BSBethesdaPlatform
{
	char pad00[0x9];
	unsigned char u9;
	unsigned char ua;
	char pad0b[0x95];
	unsigned __int64 ua0;
	unsigned __int64 ua8;
	unsigned __int64 ub0;
	unsigned __int64 ub8;
    void Update();
};

void bnet_BNet_Pump();
void BSPlatform_BSBNetAccountManager_Update(unsigned __int64);
void BSPlatform_BSModsManager_Update(unsigned __int64);
void BSPlatform_BSCreationClubManager_Update(unsigned __int64);
void BSPlatform_BSCoreServicesManager_Update(unsigned __int64);

void BSBethesdaPlatform::Update()
{
	if (u9)
	{
	if (ua)
	{
	bnet_BNet_Pump();
	unsigned __int64 ua02 = ua0;
	if (ua02)
	{
	BSPlatform_BSBNetAccountManager_Update(ua02);
	}
	unsigned __int64 ua82 = ua8;
	if (ua82)
	{
	BSPlatform_BSModsManager_Update(ua82);
	}
	unsigned __int64 ub02 = ub0;
	if (ub02)
	{
	BSPlatform_BSCreationClubManager_Update(ub02);
	}
	unsigned __int64 ub82 = ub8;
	if (ub82)
	{
	BSPlatform_BSCoreServicesManager_Update(ub82);
	return;
	}
	}
	}
}
}   // namespace ns_BSPlatform_BSBethesdaPlatform_Update

// @f4 0x142572960  bsplatform/BSBethesdaPlatform.cpp:333
struct UpdateHandler;

struct UpdateState
{
    void* dispatch;
    bool active;
    bool attached;
    bool ready;
    uint8_t instanceData[0x95];
    UpdateHandler* handler;
};

bool BSPlatform_BSBNetAccountManager_IsLoggedIn(UpdateHandler* handler, bool advance);

bool BSPlatform_BSBethesdaPlatform_IsLoggedIn(const UpdateState* state, bool advance)
{
    if (state->attached && state->ready)
    {
        UpdateHandler* handler = state->handler;
        if (handler)
        {
            return BSPlatform_BSBNetAccountManager_IsLoggedIn(handler, advance);
        }
    }
    return false;
}

// @f4 0x142572990  bsplatform/BSBethesdaPlatform.cpp:354
namespace ns_BSPlatform_BSBethesdaPlatform_Login {
extern int BSPlatform_BSBNetAccountManager_Login(void* object);

class BSBethesdaPlatform
{
public:
    int BSPlatform_BSBethesdaPlatform_Login();

    uint8_t unknown000[0x9];
    uint8_t bEnablePlatform;
    uint8_t unknown00a[0x96];
    void* unknown0a0;
};

int BSBethesdaPlatform::BSPlatform_BSBethesdaPlatform_Login()
{
    if (bEnablePlatform != 0) {
        if (unknown0a0 != NULL)
            return BSPlatform_BSBNetAccountManager_Login(unknown0a0);
        return BSPlatform::BNET_NOT_INITIALIZED;
    }
    return BSPlatform::BNET_NOT_ENABLED;
}
}   // namespace ns_BSPlatform_BSBethesdaPlatform_Login

// @f4 0x1425729c0  bsplatform/BSBethesdaPlatform.cpp:384
namespace ns_BSPlatform_BSBethesdaPlatform_LoginAsync {
namespace BSPlatform
{
    enum BNetResult { BNET_OK = 0 };

    typedef std::function<void (BNetResult, uint64_t)> LoginCallback;

    class BSBNetAccountManager
    {
    public:
        uint64_t LoginAsync(const char* apUsername, const char* apPassword, LoginCallback aCallback);
    };

    class BSBethesdaPlatform
    {
    public:
        virtual ~BSBethesdaPlatform();
        uint64_t LoginAsync(const char* apUsername, const char* apPassword, LoginCallback aCallback);

        char pad08[1];
        bool bEnablePlatform;                   // 0x09
        char pad0a[0xa0 - 0x0a];
        BSBNetAccountManager* pAccountManager;  // 0xa0
    };

    // src: PC_PDB_2019 0x1425729c0
    uint64_t BSBethesdaPlatform::LoginAsync(const char* apUsername, const char* apPassword, LoginCallback aCallback)
    {
        uint64_t result = (uint64_t)-1;
        if (bEnablePlatform && pAccountManager)
            result = pAccountManager->LoginAsync(apUsername, apPassword, aCallback);
        return result;
    }
}
}   // namespace ns_BSPlatform_BSBethesdaPlatform_LoginAsync

// @f4 0x142572ae0  bsplatform/BSBethesdaPlatform.cpp:435
#pragma push_macro("_VARIADIC_MAX")
namespace ns_BSPlatform_BSBethesdaPlatform_LoginSteamAsync {
#define _VARIADIC_MAX 10

namespace BSPlatform {

typedef std::function<void(int32_t, uint64_t)> LocalFn;

} // namespace BSPlatform

typedef BSPlatform::LocalFn Fn_t;
extern uint64_t BSPlatform_BSBNetAccountManager_LoginSteamAsync(void* apMgr, void*, uint64_t, Fn_t);

namespace BSPlatform {

struct SubMgr {
    uint8_t dummy;
};

struct Platform {
    uint8_t pad00[9];
    bool bInitialized;
    uint8_t pad0a[0x96];
    SubMgr* pMgr;

    uint64_t LoginSteamAsync(void* apData, uint64_t uSize, Fn_t cb);
};

// Forwards LoginSteamAsync request to the sub-manager when initialized.
// src: PC_PDB_2019 0x142572ae0
uint64_t Platform::LoginSteamAsync(void* apAppTicket, uint64_t auiTicketSize, Fn_t aCallback) {
    uint64_t uiRet = (uint64_t)-1;
    if (bInitialized && pMgr) {
        uiRet = BSPlatform_BSBNetAccountManager_LoginSteamAsync(pMgr, apAppTicket, auiTicketSize, aCallback);
    }
    return uiRet;
}

} // namespace BSPlatform
}   // namespace ns_BSPlatform_BSBethesdaPlatform_LoginSteamAsync
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x142572c00  bsplatform/BSBethesdaPlatform.cpp:482
namespace ns_BSPlatform_BSBethesdaPlatform_LoginPS4Async {
// src: PDB 1.10.155


namespace BSPlatform
{
enum BNetResult
{
    BNET_RESULT_OK = 0
};

class BSBNetAccountManager;

class BSBethesdaPlatform
{
public:
    uint64_t LoginPS4Async(std::function<void(BNetResult, uint64_t)> callback);

private:
    uint8_t m_unk00[0x09];                    // 0x000
    bool m_bReady;                            // 0x009
    uint8_t m_unk0A[0x96];                    // 0x00A
    BSBNetAccountManager* m_pAccountManager;  // 0x0A0
};

class BSBNetAccountManager
{
public:
    uint64_t LoginPS4Async(std::function<void(BNetResult, uint64_t)> callback);
};

uint64_t BSBethesdaPlatform::LoginPS4Async(std::function<void(BNetResult, uint64_t)> aCallback)
{
    uint64_t result = (uint64_t)-1;
    if (m_bReady && m_pAccountManager)
        result = m_pAccountManager->LoginPS4Async(aCallback);
    return result;
}
}  // namespace BSPlatform
}   // namespace ns_BSPlatform_BSBethesdaPlatform_LoginPS4Async

// @f4 0x142572d00  bsplatform/BSBethesdaPlatform.cpp:529
#pragma push_macro("_VARIADIC_MAX")
namespace ns_BSPlatform_BSBethesdaPlatform_LoginXboxOneAsync {
#define _VARIADIC_MAX 10

namespace BSPlatform {

typedef std::function<void(int32_t, uint64_t)> LocalFn;

} // namespace BSPlatform

typedef BSPlatform::LocalFn Fn_t;
extern uint64_t BSPlatform_BSBNetAccountManager_LoginXboxOneAsync(void* apMgr, Fn_t);

namespace BSPlatform {

struct SubMgr {
    uint8_t dummy;
};

struct Platform {
    uint8_t pad00[9];
    bool bInitialized;
    uint8_t pad0a[0x96];
    SubMgr* pMgr;

    uint64_t LoginXboxOneAsync(Fn_t cb);
};

// Forwards LoginXboxOneAsync request to the sub-manager when initialized.
// src: PC_PDB_2019 0x142572d00
uint64_t Platform::LoginXboxOneAsync(Fn_t aCallback) {
    uint64_t uiRet = (uint64_t)-1;
    if (bInitialized && pMgr) {
        uiRet = BSPlatform_BSBNetAccountManager_LoginXboxOneAsync(pMgr, aCallback);
    }
    return uiRet;
}

} // namespace BSPlatform
}   // namespace ns_BSPlatform_BSBethesdaPlatform_LoginXboxOneAsync
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x142572dd0  bsplatform/BSBethesdaPlatform.cpp:548
namespace ns_BSPlatform_BSBethesdaPlatform_Logout {
struct BSBethesdaPlatform
{
    uint8_t unk00[0x9];
    uint8_t flag;
    uint8_t unk0a[0x90];
    void* unk0a0;
};

extern "C" int32_t BSPlatform_BSBNetAccountManager_Logout(void* self);

extern "C" int32_t BSPlatform_BSBethesdaPlatform_Logout(BSBethesdaPlatform* self)
{
    if (self->flag != 0)
    {
        if (self->unk0a0 != nullptr)
        {
            return BSPlatform_BSBNetAccountManager_Logout(self->unk0a0);
        }

        return BSPlatform::BNET_NOT_INITIALIZED;
    }

    return BSPlatform::BNET_NOT_ENABLED;
}
}   // namespace ns_BSPlatform_BSBethesdaPlatform_Logout

// @f4 0x142572e00  bsplatform/BSBethesdaPlatform.cpp:575
namespace ns_BSPlatform_BSBethesdaPlatform_GetDefaultNewsOptIn {
extern const char str_empty;
extern const char* bnet_CountryEnumToString(uint32_t id);

struct BSBethesdaPlatform
{
    uint8_t unk00[0x80];
    const char* name;
    uint16_t nameLength;
    bool GetDefaultNewsOptIn();
};

static inline const char* nameOf(BSBethesdaPlatform* form)
{
    return form->name != 0 ? form->name : &str_empty;
}

bool BSBethesdaPlatform::GetDefaultNewsOptIn()
{
    bool result = false;
    if (nameLength != 0) {
        if (_stricmp(nameOf(this), bnet_CountryEnumToString(0xe2)) == 0 || _stricmp(nameOf(this), bnet_CountryEnumToString(0x1d)) == 0 || _stricmp(nameOf(this), bnet_CountryEnumToString(0xaf)) == 0 || _stricmp(nameOf(this), bnet_CountryEnumToString(0xd9)) == 0)
            result = true;
    }
    return result;
}
}   // namespace ns_BSPlatform_BSBethesdaPlatform_GetDefaultNewsOptIn

// @f4 0x142572f40  bsplatform/BSBethesdaPlatform.cpp:680
namespace ns_BSPlatform_BSBethesdaPlatform_CreateQuickAccountAsync {
namespace BSPlatform
{
    enum BNetResult { BNetResult_None };

    class BSBNetAccountInfo;

    class BSBNetAccountManager
    {
    public:
        unsigned __int64 CreateQuickAccountAsync(const BSBNetAccountInfo& arAccountInfo, std::function<void (BNetResult, unsigned __int64)> aCallback);
    };

    class BSBethesdaPlatform
    {
    public:
        virtual ~BSBethesdaPlatform();

        // src: PC_PDB_2019 0x142572f40
        unsigned __int64 CreateQuickAccountAsync(const BSBNetAccountInfo& arAccountInfo, std::function<void (BNetResult, unsigned __int64)> aCallback);

        char pad08;
        bool bEnablePlatform;               // 0x09
        char pad0a[0xa0 - 0x0a];
        BSBNetAccountManager* pAccountManager;        // 0xa0
    };

    unsigned __int64 BSBethesdaPlatform::CreateQuickAccountAsync(const BSBNetAccountInfo& arAccountInfo, std::function<void (BNetResult, unsigned __int64)> aCallback)
    {
        unsigned __int64 id = (unsigned __int64)-1;
        if (bEnablePlatform && pAccountManager)
            id = pAccountManager->CreateQuickAccountAsync(arAccountInfo, aCallback);
        return id;
    }
}
}   // namespace ns_BSPlatform_BSBethesdaPlatform_CreateQuickAccountAsync

// @f4 0x142573050  bsplatform/BSBethesdaPlatform.cpp:727
namespace ns_BSPlatform_BSBethesdaPlatform_IsAccountLinkableAsync {


// Two empty bases: the Visual C++ layout gives the singleton base one byte (members start at +0x09).
template <class Traits>
struct BSTSingletonSDMBase : public Traits, public BSTSingletonSDMOpStaticBuffer<Traits>
{
};


namespace BSPlatform
{
enum BNetResult
{
};

class BSBNetAccountManager
{
public:
    unsigned __int64 IsAccountLinkableAsync(std::function<void(BNetResult, unsigned __int64)> aCallback);
};

class BSBethesdaPlatform : public BSTSingletonSDM<BSBethesdaPlatform, BSTSingletonSDMOpStaticBuffer>
{
public:
    virtual ~BSBethesdaPlatform();

    unsigned __int64 IsAccountLinkableAsync(std::function<void(BNetResult, unsigned __int64)> aCallback);

    bool bEnablePlatform;  // +0x09
    bool bInitialized;     // +0x0a
    bool bEditor;          // +0x0b
    char m_pad0c[0xa0 - 0x0c];
    BSBNetAccountManager* pAccountManager;  // +0xa0
};

// src: PC_PDB_2019 0x142573050 (BSPlatform/BSBethesdaPlatform.cpp)
// BSBethesdaPlatform::IsAccountLinkableAsync: forwards the request to the account manager when the platform is on.
unsigned __int64 BSBethesdaPlatform::IsAccountLinkableAsync(std::function<void(BNetResult, unsigned __int64)> aCallback)
{
    unsigned __int64 uiRequestID = (unsigned __int64)-1;
    if (bEnablePlatform && pAccountManager)
    {
        uiRequestID = pAccountManager->IsAccountLinkableAsync(aCallback);
    }
    return uiRequestID;
}

}  // namespace BSPlatform
}   // namespace ns_BSPlatform_BSBethesdaPlatform_IsAccountLinkableAsync

// @f4 0x142573150  bsplatform/BSBethesdaPlatform.cpp:778
#pragma push_macro("_VARIADIC_MAX")
namespace ns_BSPlatform_BSBethesdaPlatform_LinkSteamAsync {
#define _VARIADIC_MAX 10

namespace BSPlatform {

typedef std::function<void(int32_t, uint64_t)> LocalFn;

} // namespace BSPlatform

typedef BSPlatform::LocalFn Fn_t;
extern uint64_t BSPlatform_BSBNetAccountManager_LinkSteamAsync(void* apMgr, void*, uint64_t, Fn_t);

namespace BSPlatform {

struct SubMgr {
    uint8_t dummy;
};

struct Platform {
    uint8_t pad00[9];
    bool bInitialized;
    uint8_t pad0a[0x96];
    SubMgr* pMgr;

    uint64_t LinkSteamAsync(void* apData, uint64_t uSize, Fn_t cb);
};

// Forwards LinkSteamAsync request to the sub-manager when initialized.
// src: PC_PDB_2019 0x142573150
uint64_t Platform::LinkSteamAsync(void* apAppTicket, uint64_t auiTicketSize, Fn_t aCallback) {
    uint64_t uiRet = (uint64_t)-1;
    if (bInitialized && pMgr) {
        uiRet = BSPlatform_BSBNetAccountManager_LinkSteamAsync(pMgr, apAppTicket, auiTicketSize, aCallback);
    }
    return uiRet;
}

} // namespace BSPlatform
}   // namespace ns_BSPlatform_BSBethesdaPlatform_LinkSteamAsync
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x142573270  bsplatform/BSBethesdaPlatform.cpp:825
#pragma push_macro("_VARIADIC_MAX")
namespace ns_BSPlatform_BSBethesdaPlatform_LinkPS4Async {
#define _VARIADIC_MAX 10

namespace BSPlatform {

typedef std::function<void(int32_t, uint64_t)> LocalFn;

} // namespace BSPlatform

typedef BSPlatform::LocalFn Fn_t;
extern uint64_t BSPlatform_BSBNetAccountManager_LinkPS4Async(void* apMgr, Fn_t);

namespace BSPlatform {

struct SubMgr {
    uint8_t dummy;
};

struct Platform {
    uint8_t pad00[9];
    bool bInitialized;
    uint8_t pad0a[0x96];
    SubMgr* pMgr;

    uint64_t LinkPS4Async(Fn_t cb);
};

// Forwards LinkPS4Async request to the sub-manager when initialized.
// src: PC_PDB_2019 0x142573270
uint64_t Platform::LinkPS4Async(Fn_t aCallback) {
    uint64_t uiRet = (uint64_t)-1;
    if (bInitialized && pMgr) {
        uiRet = BSPlatform_BSBNetAccountManager_LinkPS4Async(pMgr, aCallback);
    }
    return uiRet;
}

} // namespace BSPlatform
}   // namespace ns_BSPlatform_BSBethesdaPlatform_LinkPS4Async
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x142573370  bsplatform/BSBethesdaPlatform.cpp:872
#pragma push_macro("_VARIADIC_MAX")
namespace ns_BSPlatform_BSBethesdaPlatform_LinkXboxOneAsync {
#define _VARIADIC_MAX 10

namespace BSPlatform {

typedef std::function<void(int32_t, uint64_t)> LocalFn;

} // namespace BSPlatform

typedef BSPlatform::LocalFn Fn_t;
extern uint64_t BSPlatform_BSBNetAccountManager_LinkXboxOneAsync(void* apMgr, Fn_t);

namespace BSPlatform {

struct SubMgr {
    uint8_t dummy;
};

struct Platform {
    uint8_t pad00[9];
    bool bInitialized;
    uint8_t pad0a[0x96];
    SubMgr* pMgr;

    uint64_t LinkXboxOneAsync(Fn_t cb);
};

// Forwards LinkXboxOneAsync request to the sub-manager when initialized.
// src: PC_PDB_2019 0x142573370
uint64_t Platform::LinkXboxOneAsync(Fn_t aCallback) {
    uint64_t uiRet = (uint64_t)-1;
    if (bInitialized && pMgr) {
        uiRet = BSPlatform_BSBNetAccountManager_LinkXboxOneAsync(pMgr, aCallback);
    }
    return uiRet;
}

} // namespace BSPlatform
}   // namespace ns_BSPlatform_BSBethesdaPlatform_LinkXboxOneAsync
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x142573470  bsplatform/BSBethesdaPlatform.cpp:921
#pragma push_macro("_VARIADIC_MAX")
namespace ns_BSPlatform_BSBethesdaPlatform_UnlinkSteamAsync {
#define _VARIADIC_MAX 10

namespace BSPlatform {

typedef std::function<void(int32_t, uint64_t)> LocalFn;

} // namespace BSPlatform

typedef BSPlatform::LocalFn Fn_t;
extern uint64_t BSPlatform_BSBNetAccountManager_UnlinkSteamAsync(void* apMgr, const void*, Fn_t);

namespace BSPlatform {

struct SubMgr {
    uint8_t dummy;
};

struct Platform {
    uint8_t pad00[9];
    bool bInitialized;
    uint8_t pad0a[0x96];
    SubMgr* pMgr;

    uint64_t UnlinkSteamAsync(const void* apArg, Fn_t cb);
};

// Forwards UnlinkSteamAsync request to the sub-manager when initialized.
// src: PC_PDB_2019 0x142573470
uint64_t Platform::UnlinkSteamAsync(const void* apPassword, Fn_t aCallback) {
    uint64_t uiRet = (uint64_t)-1;
    if (bInitialized && pMgr) {
        uiRet = BSPlatform_BSBNetAccountManager_UnlinkSteamAsync(pMgr, apPassword, aCallback);
    }
    return uiRet;
}

} // namespace BSPlatform
}   // namespace ns_BSPlatform_BSBethesdaPlatform_UnlinkSteamAsync
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x142573580  bsplatform/BSBethesdaPlatform.cpp:970
namespace ns_BSPlatform_BSBethesdaPlatform_UnlinkPS4Async {
namespace BSPlatform {

enum BNetResult {
    BNET_RESULT_OK = 0
};

class BSBNetAccountManager {
public:
    unsigned long long UnlinkPS4Async(char const* apPassword, std::function<void(BNetResult, unsigned long long)> aCallback);
};

class BSBethesdaPlatform {
public:
    unsigned long long UnlinkPS4Async(char const* apPassword, std::function<void(BNetResult, unsigned long long)> aCallback);

private:
    char m_pad0[9];
    bool bEnablePlatform;
    char m_pad1[0x96];
    BSBNetAccountManager* pAccountManager;
    char m_pad2[0x188 - 0xa8];
};

}

// src: PC_PDB_2019 0x142573580
unsigned long long BSPlatform::BSBethesdaPlatform::UnlinkPS4Async(char const* apPassword, std::function<void (BSPlatform::BNetResult, unsigned long long)> aCallback)
{
    unsigned long long result = (unsigned long long)-1;
    if (bEnablePlatform && pAccountManager != 0)
        result = pAccountManager->UnlinkPS4Async(apPassword, aCallback);
    return result;
}
}   // namespace ns_BSPlatform_BSBethesdaPlatform_UnlinkPS4Async

// @f4 0x142573690  bsplatform/BSBethesdaPlatform.cpp:1019
namespace ns_BSPlatform_BSBethesdaPlatform_UnlinkXboxOneAsync {
namespace BSPlatform
{
    enum BNetResult { BNetResult_None };

    class BSBNetAccountManager
    {
    public:
        unsigned __int64 UnlinkXboxOneAsync(const char* apPassword, std::function<void (BNetResult, unsigned __int64)> aCallback);
    };

    class BSBethesdaPlatform
    {
    public:
        virtual ~BSBethesdaPlatform();

        // src: PC_PDB_2019 0x142573690
        unsigned __int64 UnlinkXboxOneAsync(const char* apPassword, std::function<void (BNetResult, unsigned __int64)> aCallback);

        char pad08;
        bool bEnablePlatform;               // 0x09
        char pad0a[0xa0 - 0x0a];
        BSBNetAccountManager* pAccountManager;        // 0xa0
    };

    unsigned __int64 BSBethesdaPlatform::UnlinkXboxOneAsync(const char* apPassword, std::function<void (BNetResult, unsigned __int64)> aCallback)
    {
        unsigned __int64 id = (unsigned __int64)-1;
        if (bEnablePlatform && pAccountManager)
            id = pAccountManager->UnlinkXboxOneAsync(apPassword, aCallback);
        return id;
    }
}
}   // namespace ns_BSPlatform_BSBethesdaPlatform_UnlinkXboxOneAsync

// @f4 0x1425737a0  bsplatform/BSBethesdaPlatform.cpp:1068
#pragma push_macro("_VARIADIC_MAX")
namespace ns_BSPlatform_BSBethesdaPlatform_VerifyLinkAsync {
#define _VARIADIC_MAX 10

namespace BSPlatform {

typedef std::function<void(int32_t, uint64_t)> LocalFn;

} // namespace BSPlatform

typedef BSPlatform::LocalFn Fn_t;
extern uint64_t BSPlatform_BSBNetAccountManager_VerifyLinkAsync(void* apMgr, int32_t, Fn_t);

namespace BSPlatform {

struct SubMgr {
    uint8_t dummy;
};

struct Platform {
    uint8_t pad00[9];
    bool bInitialized;
    uint8_t pad0a[0x96];
    SubMgr* pMgr;

    uint64_t VerifyLinkAsync(int32_t ePlatform, Fn_t cb);
};

// Forwards VerifyLinkAsync request to the sub-manager when initialized.
// src: PC_PDB_2019 0x1425737a0
uint64_t Platform::VerifyLinkAsync(int32_t aePlatform, Fn_t aCallback) {
    uint64_t uiRet = (uint64_t)-1;
    if (bInitialized && pMgr) {
        uiRet = BSPlatform_BSBNetAccountManager_VerifyLinkAsync(pMgr, aePlatform, aCallback);
    }
    return uiRet;
}

} // namespace BSPlatform
}   // namespace ns_BSPlatform_BSBethesdaPlatform_VerifyLinkAsync
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x1425738a0  bsplatform/BSBethesdaPlatform.cpp:1115
#pragma push_macro("_VARIADIC_MAX")
namespace ns_BSPlatform_BSBethesdaPlatform_RequestCodeAsync {
#define _VARIADIC_MAX 10

// src: PC_PDB_2019 0x1425738a0
//
// BSBethesdaPlatform::RequestCodeAsync forwards the caller's completion handler to the
// account manager and reports its request id; an uninitialised platform answers with an
// invalid id.

namespace BSPlatform
{
enum BNetResult
{
	BNetResult_None
};

class BSBNetAccountManager
{
public:
	unsigned __int64 RequestCodeAsync(std::function<void(BNetResult, unsigned __int64)> aCallback);
};

class BSBethesdaPlatform
{
public:
	virtual ~BSBethesdaPlatform();

	char pad_0008[1];
	bool bEnablePlatform;
	bool bInitialized;
	bool bEditor;
	char pad_000c[4];
	char pad_0010[0x90];
	BSBNetAccountManager* pAccountManager;

	unsigned __int64 RequestCodeAsync(std::function<void(BNetResult, unsigned __int64)> aCallback);
};

unsigned __int64 BSBethesdaPlatform::RequestCodeAsync(std::function<void(BNetResult, unsigned __int64)> aCallback)
{
	unsigned __int64 uiRequest = (unsigned __int64)-1;
	if (bEnablePlatform && pAccountManager)
		uiRequest = pAccountManager->RequestCodeAsync(aCallback);
	return uiRequest;
}
}
}   // namespace ns_BSPlatform_BSBethesdaPlatform_RequestCodeAsync
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x1425739a0  bsplatform/BSBethesdaPlatform.cpp:1164
namespace ns_BSPlatform_BSBethesdaPlatform_VerifyCodeAsync {


namespace BSPlatform
{
	enum BNetResult
	{
	};

	class BSBNetAccountManager
	{
	public:
		unsigned __int64 VerifyCodeAsync(const char* apOTPCode, std::function<void(BNetResult, unsigned __int64)> aCallback);
	};

	class BSBethesdaPlatform : public BSTSingletonSDM<BSBethesdaPlatform, BSTSingletonSDMOpStaticBuffer>
	{
	public:
		virtual ~BSBethesdaPlatform();

		bool bEnablePlatform;
		bool bInitialized;
		bool bEditor;

		BSBNetAccountManager* AccountManager() const { return *(BSBNetAccountManager* const*)((const char*)this + 0xa0); }

		unsigned __int64 VerifyCodeAsync(const char* apOTPCode, std::function<void(BNetResult, unsigned __int64)> aCallback);
	};

	// src: PC_PDB_2019 0x1425739a0
	unsigned __int64 BSBethesdaPlatform::VerifyCodeAsync(const char* apOTPCode, std::function<void(BNetResult, unsigned __int64)> aCallback)
	{
		unsigned __int64 requestID = (unsigned __int64)-1;
		if (bEnablePlatform && AccountManager())
			requestID = AccountManager()->VerifyCodeAsync(apOTPCode, aCallback);
		return requestID;
	}
}
}   // namespace ns_BSPlatform_BSBethesdaPlatform_VerifyCodeAsync

// @f4 0x142573ab0  bsplatform/BSBethesdaPlatform.cpp:1214
#pragma push_macro("_VARIADIC_MAX")
namespace ns_BSPlatform_BSBethesdaPlatform_GetLegalDocumentsListAsync {
enum BNetResult {};
#define _VARIADIC_MAX 10

namespace BSPlatform {

typedef std::function<void(BNetResult, uint64_t)> LocalFn;

} // namespace BSPlatform

typedef BSPlatform::LocalFn Fn_t;
extern uint64_t BSPlatform_BSBNetAccountManager_GetLegalDocumentsListAsync(void* apMgr, bool, Fn_t);

namespace BSPlatform {

struct SubMgr {
    uint8_t dummy;
};

struct Platform {
    uint8_t pad00[9];
    bool bInitialized;
    uint8_t pad0a[0x96];
    SubMgr* pMgr;

    uint64_t GetLegalDocumentsListAsync(bool bArg, Fn_t cb);
};

// Forwards GetLegalDocumentsListAsync request to the sub-manager when initialized.
// src: PC_PDB_2019 0x142573ab0
uint64_t Platform::GetLegalDocumentsListAsync(bool abDownloadContent, Fn_t aCallback) {
    uint64_t uiRet = (uint64_t)-1;
    if (bInitialized && pMgr) {
        uiRet = BSPlatform_BSBNetAccountManager_GetLegalDocumentsListAsync(pMgr, abDownloadContent, aCallback);
    }
    return uiRet;
}

} // namespace BSPlatform
}   // namespace ns_BSPlatform_BSBethesdaPlatform_GetLegalDocumentsListAsync
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x142573bc0  bsplatform/BSBethesdaPlatform.cpp:1262
#pragma push_macro("_VARIADIC_MAX")
namespace ns_BSPlatform_BSBethesdaPlatform_GetUnacceptedLegalDocumentsListAsync {
enum BNetResult {};
#define _VARIADIC_MAX 10

namespace BSPlatform {

typedef std::function<void(BNetResult, uint64_t)> LocalFn;

} // namespace BSPlatform

typedef BSPlatform::LocalFn Fn_t;
extern uint64_t BSPlatform_BSBNetAccountManager_GetUnacceptedLegalDocumentsListAsync(void* apMgr, Fn_t);

namespace BSPlatform {

struct SubMgr {
    uint8_t dummy;
};

struct Platform {
    uint8_t pad00[9];
    bool bInitialized;
    uint8_t pad0a[0x96];
    SubMgr* pMgr;

    uint64_t GetUnacceptedLegalDocumentsListAsync(Fn_t cb);
};

// Forwards GetUnacceptedLegalDocumentsListAsync request to the sub-manager when initialized.
// src: PC_PDB_2019 0x142573bc0
uint64_t Platform::GetUnacceptedLegalDocumentsListAsync(Fn_t aCallback) {
    uint64_t uiRet = (uint64_t)-1;
    if (bInitialized && pMgr) {
        uiRet = BSPlatform_BSBNetAccountManager_GetUnacceptedLegalDocumentsListAsync(pMgr, aCallback);
    }
    return uiRet;
}

} // namespace BSPlatform
}   // namespace ns_BSPlatform_BSBethesdaPlatform_GetUnacceptedLegalDocumentsListAsync
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x142573cc0  bsplatform/BSBethesdaPlatform.cpp:1311
namespace ns_BSPlatform_BSBethesdaPlatform_AcceptLegalDocumentAsync {
// src: PC_PDB_2019 0x142573cc0
namespace BSPlatform
{
    enum BNetResult { };

    class BSBNetAccountManager
    {
    public:
        unsigned __int64 AcceptLegalDocumentAsync(int aiDocumentId, std::function<void (BNetResult, unsigned __int64)> aCallback);
    };

    class BSBethesdaPlatform
    {
    public:
        unsigned __int64 AcceptLegalDocumentAsync(int aiDocumentId, std::function<void (BNetResult, unsigned __int64)> aCallback);

        uint8_t pad00[9];
        bool bInitialized;                         // 0x09
        uint8_t pad0a[0xa0 - 0x0a];
        BSBNetAccountManager* pAccountManager;     // 0xa0
    };

    // Forwards the request to the account manager once the platform is ready; otherwise returns an invalid id.
    unsigned __int64 BSBethesdaPlatform::AcceptLegalDocumentAsync(int aiDocumentId, std::function<void (BNetResult, unsigned __int64)> aCallback)
    {
        unsigned __int64 requestId = (unsigned __int64)-1;
        if (bInitialized && pAccountManager)
            requestId = pAccountManager->AcceptLegalDocumentAsync(aiDocumentId, aCallback);
        return requestId;
    }
}
}   // namespace ns_BSPlatform_BSBethesdaPlatform_AcceptLegalDocumentAsync

// @f4 0x142573dc0  bsplatform/BSBethesdaPlatform.cpp:1359
namespace ns_BSPlatform_BSBethesdaPlatform_GetEntitlementsListAsync {
template <class T, class A> class BSTArray;

namespace BSPlatform
{
    enum BNetResult { BNET_OK = 0 };
    class BSEntitlement;

    typedef std::function<void (BNetResult, uint64_t, const BSTArray<BSEntitlement, BSTArrayHeapAllocator>&)> EntitlementsCallback;

    class BSBNetAccountManager
    {
    public:
        uint64_t GetEntitlementsListAsync(EntitlementsCallback aCallback);
    };

    class BSBethesdaPlatform
    {
    public:
        virtual ~BSBethesdaPlatform();
        uint64_t GetEntitlementsListAsync(EntitlementsCallback aCallback);

        char pad08[1];
        bool bEnablePlatform;                   // 0x09
        char pad0a[0xa0 - 0x0a];
        BSBNetAccountManager* pAccountManager;  // 0xa0
    };

    // src: PC_PDB_2019 0x142573dc0
    uint64_t BSBethesdaPlatform::GetEntitlementsListAsync(EntitlementsCallback aCallback)
    {
        uint64_t result = (uint64_t)-1;
        if (bEnablePlatform && pAccountManager)
            result = pAccountManager->GetEntitlementsListAsync(aCallback);
        return result;
    }
}
}   // namespace ns_BSPlatform_BSBethesdaPlatform_GetEntitlementsListAsync

// @f4 0x142573ec0  bsplatform/BSBethesdaPlatform.cpp:1409
#pragma push_macro("_VARIADIC_MAX")
namespace ns_BSPlatform_BSBethesdaPlatform_CreateUGCAsync {
enum BNetResult {};
#define _VARIADIC_MAX 10

namespace BSPlatform {

typedef std::function<void(BNetResult, uint64_t)> LocalFn;

} // namespace BSPlatform

typedef BSPlatform::LocalFn Fn_t;
extern uint64_t BSPlatform_BSModsManager_CreateUGCAsync(void* apMgr, const void*, Fn_t);

namespace BSPlatform {

struct SubMgr {
    uint8_t dummy;
};

struct Platform {
    uint8_t pad00[9];
    bool bInitialized;
    uint8_t pad0a[0x9e];
    SubMgr* pMgr;

    uint64_t CreateUGCAsync(const void* apArg, Fn_t cb);
};

// Forwards CreateUGCAsync request to the sub-manager when initialized.
// src: PC_PDB_2019 0x142573ec0
uint64_t Platform::CreateUGCAsync(const void* arContent, Fn_t aCallback) {
    uint64_t uiRet = (uint64_t)-1;
    if (bInitialized && pMgr) {
        uiRet = BSPlatform_BSModsManager_CreateUGCAsync(pMgr, arContent, aCallback);
    }
    return uiRet;
}

} // namespace BSPlatform
}   // namespace ns_BSPlatform_BSBethesdaPlatform_CreateUGCAsync
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x142573fd0  bsplatform/BSBethesdaPlatform.cpp:1458
namespace ns_BSPlatform_BSBethesdaPlatform_UpdateUGCAsync {
// src: PC_PDB_2019 0x142573fd0

namespace BSPlatform
{
enum BNetResult
{
    BNETRESULT_OK = 0,
    BNETRESULT_FAIL = 1
};

class BSUserContent;
class BSNetAccountManager;

class DynamicMemoryManagementPol
{
};

class BSModsManager
{
public:
    unsigned __int64 UpdateUGCAsync(const BSUserContent& arContent,
                                    std::function<void(BNetResult, unsigned __int64)> aCallback);
};

class BSBNetEnvironment
{
public:
    // Engine environment state; the pack fixes its 112-byte footprint, not its internals.
    unsigned __int64 m_state[14];
};

template <typename T, int N, typename Alloc>
class BSStringT
{
public:
    T* m_data;
    int m_length;
    int m_capacity;
};

typedef BSStringT<char, -1, DynamicMemoryManagementPol> BSString;

class BSBethesdaPlatform
{
public:
    virtual ~BSBethesdaPlatform();

    unsigned __int64 UpdateUGCAsync(const BSUserContent& arContent,
                                    std::function<void(BNetResult, unsigned __int64)> aCallback);

private:
    unsigned char m_singletonBase;

public:
    bool bEnablePlatform;
    bool bInitialized;
    bool bEditor;
    BSBNetEnvironment Environment;
    BSString sCountryCode;
    BSString sLanguageCode;
    BSNetAccountManager* pAccountManager;
    BSModsManager* pModsManager;
};

unsigned __int64 BSBethesdaPlatform::UpdateUGCAsync(const BSUserContent& arContent,
                                                    std::function<void(BNetResult, unsigned __int64)> aCallback)
{
    unsigned __int64 uiRequestId = (unsigned __int64)-1;
    if (bEnablePlatform && pModsManager)
        uiRequestId = pModsManager->UpdateUGCAsync(arContent, aCallback);
    return uiRequestId;
}
}
}   // namespace ns_BSPlatform_BSBethesdaPlatform_UpdateUGCAsync

// @f4 0x1425740e0  bsplatform/BSBethesdaPlatform.cpp:1508
#pragma push_macro("_VARIADIC_MAX")
namespace ns_BSPlatform_BSBethesdaPlatform_GetUGCAsync {
enum BNetResult {};
#define _VARIADIC_MAX 10

namespace BSPlatform {

typedef std::function<void(BNetResult, uint64_t)> LocalFn;

} // namespace BSPlatform

typedef BSPlatform::LocalFn Fn_t;
extern uint64_t BSPlatform_BSModsManager_GetUGCAsync(void* apMgr, const void*, Fn_t);

namespace BSPlatform {

struct SubMgr {
    uint8_t dummy;
};

struct Platform {
    uint8_t pad00[9];
    bool bInitialized;
    uint8_t pad0a[0x9e];
    SubMgr* pMgr;

    uint64_t GetUGCAsync(const void* apArg, Fn_t cb);
};

// Forwards GetUGCAsync request to the sub-manager when initialized.
// src: PC_PDB_2019 0x1425740e0
uint64_t Platform::GetUGCAsync(const void* apContentId, Fn_t aCallback) {
    uint64_t uiRet = (uint64_t)-1;
    if (bInitialized && pMgr) {
        uiRet = BSPlatform_BSModsManager_GetUGCAsync(pMgr, apContentId, aCallback);
    }
    return uiRet;
}

} // namespace BSPlatform
}   // namespace ns_BSPlatform_BSBethesdaPlatform_GetUGCAsync
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x1425741f0  bsplatform/BSBethesdaPlatform.cpp:1557
namespace ns_BSPlatform_BSBethesdaPlatform_DeleteUGCAsync {
namespace BSPlatform
{
    enum BNetResult { BNetResult_None };

    class BSModsManager
    {
    public:
        unsigned __int64 DeleteUGCAsync(const char* apContentId, std::function<void (BNetResult, unsigned __int64)> aCallback);
    };

    class BSBethesdaPlatform
    {
    public:
        virtual ~BSBethesdaPlatform();

        // src: PC_PDB_2019 0x1425741f0
        unsigned __int64 DeleteUGCAsync(const char* apContentId, std::function<void (BNetResult, unsigned __int64)> aCallback);

        char pad08;
        bool bEnablePlatform;               // 0x09
        char pad0a[0xa8 - 0x0a];
        BSModsManager* pModsManager;        // 0xa8
    };

    unsigned __int64 BSBethesdaPlatform::DeleteUGCAsync(const char* apContentId, std::function<void (BNetResult, unsigned __int64)> aCallback)
    {
        unsigned __int64 id = (unsigned __int64)-1;
        if (bEnablePlatform && pModsManager)
            id = pModsManager->DeleteUGCAsync(apContentId, aCallback);
        return id;
    }
}
}   // namespace ns_BSPlatform_BSBethesdaPlatform_DeleteUGCAsync

// @f4 0x142574300  bsplatform/BSBethesdaPlatform.cpp:1767
namespace ns_BSPlatform_BSBethesdaPlatform_SubscribeAsync {
namespace BSPlatform
{
    enum BNetResult { BNetResult_None };

    class BSModsManager
    {
    public:
        unsigned __int64 SubscribeAsync(const char* apContentId, std::function<void (BNetResult, unsigned __int64)> aCallback);
    };

    class BSBethesdaPlatform
    {
    public:
        virtual ~BSBethesdaPlatform();

        // src: PC_PDB_2019 0x142574300
        unsigned __int64 SubscribeAsync(const char* apContentId, std::function<void (BNetResult, unsigned __int64)> aCallback);

        char pad08;
        bool bEnablePlatform;               // 0x09
        char pad0a[0xa8 - 0x0a];
        BSModsManager* pModsManager;        // 0xa8
    };

    unsigned __int64 BSBethesdaPlatform::SubscribeAsync(const char* apContentId, std::function<void (BNetResult, unsigned __int64)> aCallback)
    {
        unsigned __int64 id = (unsigned __int64)-1;
        if (bEnablePlatform && pModsManager)
            id = pModsManager->SubscribeAsync(apContentId, aCallback);
        return id;
    }
}
}   // namespace ns_BSPlatform_BSBethesdaPlatform_SubscribeAsync

// @f4 0x142574410  bsplatform/BSBethesdaPlatform.cpp:1816
#pragma push_macro("_VARIADIC_MAX")
namespace ns_BSPlatform_BSBethesdaPlatform_UnsubscribeAsync {
#define _VARIADIC_MAX 10

namespace BSPlatform {

typedef std::function<void(int32_t, uint64_t)> LocalFn;

} // namespace BSPlatform

typedef BSPlatform::LocalFn Fn_t;
extern uint64_t BSPlatform_BSModsManager_UnsubscribeAsync(void* apMgr, const void*, Fn_t);

namespace BSPlatform {

struct SubMgr {
    uint8_t dummy;
};

struct Platform {
    uint8_t pad00[9];
    bool bInitialized;
    uint8_t pad0a[0x9e];
    SubMgr* pMgr;

    uint64_t UnsubscribeAsync(const void* apArg, Fn_t cb);
};

// Forwards UnsubscribeAsync request to the sub-manager when initialized.
// src: PC_PDB_2019 0x142574410
uint64_t Platform::UnsubscribeAsync(const void* apContentId, Fn_t aCallback) {
    uint64_t uiRet = (uint64_t)-1;
    if (bInitialized && pMgr) {
        uiRet = BSPlatform_BSModsManager_UnsubscribeAsync(pMgr, apContentId, aCallback);
    }
    return uiRet;
}

} // namespace BSPlatform
}   // namespace ns_BSPlatform_BSBethesdaPlatform_UnsubscribeAsync
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x142574520  bsplatform/BSBethesdaPlatform.cpp:1865
namespace ns_BSPlatform_BSBethesdaPlatform_FollowAsync {
namespace BSPlatform
{
    enum BNetResult { BNetResult_None };

    class BSModsManager
    {
    public:
        unsigned __int64 FollowAsync(const char* apContentId, std::function<void (BNetResult, unsigned __int64)> aCallback);
    };

    class BSBethesdaPlatform
    {
    public:
        virtual ~BSBethesdaPlatform();

        // src: PC_PDB_2019 0x142574520
        unsigned __int64 FollowAsync(const char* apContentId, std::function<void (BNetResult, unsigned __int64)> aCallback);

        char pad08;
        bool bEnablePlatform;               // 0x09
        char pad0a[0xa8 - 0x0a];
        BSModsManager* pModsManager;        // 0xa8
    };

    unsigned __int64 BSBethesdaPlatform::FollowAsync(const char* apContentId, std::function<void (BNetResult, unsigned __int64)> aCallback)
    {
        unsigned __int64 id = (unsigned __int64)-1;
        if (bEnablePlatform && pModsManager)
            id = pModsManager->FollowAsync(apContentId, aCallback);
        return id;
    }
}
}   // namespace ns_BSPlatform_BSBethesdaPlatform_FollowAsync

// @f4 0x142574630  bsplatform/BSBethesdaPlatform.cpp:1914
namespace ns_BSPlatform_BSBethesdaPlatform_UnfollowAsync {


// Two empty bases: the Visual C++ layout gives the singleton base one byte (members start at +0x09).
template <class Traits>
struct BSTSingletonSDMBase : public Traits, public BSTSingletonSDMOpStaticBuffer<Traits>
{
};


namespace BSPlatform
{
enum BNetResult
{
};

class BSModsManager
{
public:
    unsigned __int64 UnfollowAsync(const char* apContentId, std::function<void(BNetResult, unsigned __int64)> aCallback);
};

class BSBethesdaPlatform : public BSTSingletonSDM<BSBethesdaPlatform, BSTSingletonSDMOpStaticBuffer>
{
public:
    virtual ~BSBethesdaPlatform();

    unsigned __int64 UnfollowAsync(const char* apContentId, std::function<void(BNetResult, unsigned __int64)> aCallback);

    bool bEnablePlatform;  // +0x09
    bool bInitialized;     // +0x0a
    bool bEditor;          // +0x0b
    char m_pad0c[0xa8 - 0x0c];
    BSModsManager* pModsManager;  // +0xa8
};

// src: PC_PDB_2019 0x142574630
unsigned __int64 BSBethesdaPlatform::UnfollowAsync(const char* apContentId, std::function<void(BNetResult, unsigned __int64)> aCallback)
{
    unsigned __int64 uiRequestID = (unsigned __int64)-1;
    if (bEnablePlatform && pModsManager)
    {
        uiRequestID = pModsManager->UnfollowAsync(apContentId, aCallback);
    }
    return uiRequestID;
}

}  // namespace BSPlatform
}   // namespace ns_BSPlatform_BSBethesdaPlatform_UnfollowAsync

// @f4 0x142574740  bsplatform/BSBethesdaPlatform.cpp:1965
#pragma push_macro("_VARIADIC_MAX")
namespace ns_BSPlatform_BSBethesdaPlatform_RateContentAsync {
#define _VARIADIC_MAX 10

namespace BSPlatform {

typedef std::function<void(int32_t, uint64_t)> LocalFn;

} // namespace BSPlatform

typedef BSPlatform::LocalFn Fn_t;
extern uint64_t BSPlatform_BSModsManager_RateContentAsync(void* apMgr, const char*, int32_t, Fn_t);

namespace BSPlatform {

struct SubMgr {
    uint8_t dummy;
};

struct Platform {
    uint8_t pad00[9];
    bool bInitialized;
    uint8_t pad0a[0x9e];
    SubMgr* pMgr;

    uint64_t RateContentAsync(const char* apStr, int32_t iVal, Fn_t cb);
};

// Forwards RateContentAsync request to the sub-manager when initialized.
// src: PC_PDB_2019 0x142574740
uint64_t Platform::RateContentAsync(const char* apContentId, int32_t aiRating, Fn_t aCallback) {
    uint64_t uiRet = (uint64_t)-1;
    if (bInitialized && pMgr) {
        uiRet = BSPlatform_BSModsManager_RateContentAsync(pMgr, apContentId, aiRating, aCallback);
    }
    return uiRet;
}

} // namespace BSPlatform
}   // namespace ns_BSPlatform_BSBethesdaPlatform_RateContentAsync
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x142574860  bsplatform/BSBethesdaPlatform.cpp:2018
#pragma push_macro("_VARIADIC_MAX")
namespace ns_BSPlatform_BSBethesdaPlatform_FlagContentAsync {
#define _VARIADIC_MAX 10

namespace BSPlatform {

typedef std::function<void(int32_t, uint64_t)> LocalFn;

} // namespace BSPlatform

typedef BSPlatform::LocalFn Fn_t;
extern uint64_t BSPlatform_BSModsManager_FlagContentAsync(void* apMgr, const char*, int32_t, const char*, Fn_t);

namespace BSPlatform {

struct SubMgr {
    uint8_t dummy;
};

struct Platform {
    uint8_t pad00[9];
    bool bInitialized;
    uint8_t pad0a[0x9e];
    SubMgr* pMgr;

    uint64_t FlagContentAsync(const char* apStr, int32_t eType, const char* apReason, Fn_t cb);
};

// Forwards FlagContentAsync request to the sub-manager when initialized.
// src: PC_PDB_2019 0x142574860
uint64_t Platform::FlagContentAsync(const char* apContentId, int32_t aeAbuseType, const char* apMessage, Fn_t aCallback) {
    uint64_t uiRet = (uint64_t)-1;
    if (bInitialized && pMgr) {
        uiRet = BSPlatform_BSModsManager_FlagContentAsync(pMgr, apContentId, aeAbuseType, apMessage, aCallback);
    }
    return uiRet;
}

} // namespace BSPlatform
}   // namespace ns_BSPlatform_BSBethesdaPlatform_FlagContentAsync
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x142574990  bsplatform/BSBethesdaPlatform.cpp:2066
#pragma push_macro("_VARIADIC_MAX")
namespace ns_BSPlatform_BSBethesdaPlatform_GetAuthoredContentListAsync {
enum BNetResult {};
#define _VARIADIC_MAX 10

namespace BSPlatform {

typedef std::function<void(BNetResult, uint64_t)> LocalFn;

} // namespace BSPlatform

typedef BSPlatform::LocalFn Fn_t;
extern uint64_t BSPlatform_BSModsManager_GetAuthoredContentListAsync(void* apMgr, Fn_t);

namespace BSPlatform {

struct SubMgr {
    uint8_t dummy;
};

struct Platform {
    uint8_t pad00[9];
    bool bInitialized;
    uint8_t pad0a[0x9e];
    SubMgr* pMgr;

    uint64_t GetAuthoredContentListAsync(Fn_t cb);
};

// Forwards GetAuthoredContentListAsync request to the sub-manager when initialized.
// src: PC_PDB_2019 0x142574990
uint64_t Platform::GetAuthoredContentListAsync(Fn_t aCallback) {
    uint64_t uiRet = (uint64_t)-1;
    if (bInitialized && pMgr) {
        uiRet = BSPlatform_BSModsManager_GetAuthoredContentListAsync(pMgr, aCallback);
    }
    return uiRet;
}

} // namespace BSPlatform
}   // namespace ns_BSPlatform_BSBethesdaPlatform_GetAuthoredContentListAsync
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x142574a90  bsplatform/BSBethesdaPlatform.cpp:2114
#pragma push_macro("_VARIADIC_MAX")
namespace ns_BSPlatform_BSBethesdaPlatform_GetSubscribedContentListAsync {
enum BNetResult {};
#define _VARIADIC_MAX 10

namespace BSPlatform {

typedef std::function<void(BNetResult, uint64_t)> LocalFn;

} // namespace BSPlatform

typedef BSPlatform::LocalFn Fn_t;
extern uint64_t BSPlatform_BSModsManager_GetSubscribedContentListAsync(void* apMgr, Fn_t);

namespace BSPlatform {

struct SubMgr {
    uint8_t dummy;
};

struct Platform {
    uint8_t pad00[9];
    bool bInitialized;
    uint8_t pad0a[0x9e];
    SubMgr* pMgr;

    uint64_t GetSubscribedContentListAsync(Fn_t cb);
};

// Forwards GetSubscribedContentListAsync request to the sub-manager when initialized.
// src: PC_PDB_2019 0x142574a90
uint64_t Platform::GetSubscribedContentListAsync(Fn_t aCallback) {
    uint64_t uiRet = (uint64_t)-1;
    if (bInitialized && pMgr) {
        uiRet = BSPlatform_BSModsManager_GetSubscribedContentListAsync(pMgr, aCallback);
    }
    return uiRet;
}

} // namespace BSPlatform
}   // namespace ns_BSPlatform_BSBethesdaPlatform_GetSubscribedContentListAsync
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x142574b90  bsplatform/BSBethesdaPlatform.cpp:2162
#pragma push_macro("_VARIADIC_MAX")
namespace ns_BSPlatform_BSBethesdaPlatform_GetFollowedContentListAsync {
enum BNetResult {};
#define _VARIADIC_MAX 10

namespace BSPlatform {

typedef std::function<void(BNetResult, uint64_t)> LocalFn;

} // namespace BSPlatform

typedef BSPlatform::LocalFn Fn_t;
extern uint64_t BSPlatform_BSModsManager_GetFollowedContentListAsync(void* apMgr, Fn_t);

namespace BSPlatform {

struct SubMgr {
    uint8_t dummy;
};

struct Platform {
    uint8_t pad00[9];
    bool bInitialized;
    uint8_t pad0a[0x9e];
    SubMgr* pMgr;

    uint64_t GetFollowedContentListAsync(Fn_t cb);
};

// Forwards GetFollowedContentListAsync request to the sub-manager when initialized.
// src: PC_PDB_2019 0x142574b90
uint64_t Platform::GetFollowedContentListAsync(Fn_t aCallback) {
    uint64_t uiRet = (uint64_t)-1;
    if (bInitialized && pMgr) {
        uiRet = BSPlatform_BSModsManager_GetFollowedContentListAsync(pMgr, aCallback);
    }
    return uiRet;
}

} // namespace BSPlatform
}   // namespace ns_BSPlatform_BSBethesdaPlatform_GetFollowedContentListAsync
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x142574c90  bsplatform/BSBethesdaPlatform.cpp:2210
namespace ns_BSPlatform_BSBethesdaPlatform_GetFeaturedContentListAsync {
// src: PC_PDB_2019 0x142574c90
// unsigned __int64 BSPlatform::BSBethesdaPlatform::GetFeaturedContentListAsync(std::function<...> aCallback):
// hands the request to the mods manager when the platform is enabled; returns the request id, or -1.

class BSTArrayHeapAllocator;
template <class T, class Allocator>
class BSTArray;

namespace BSPlatform
{
    // src: PC_PDB_2019 (BSPlatform::BNetResult)
    enum BNetResult
    {
        kSuccess = 0
    };

    class BSUserContent;

    typedef std::function<void(BNetResult, unsigned __int64, const BSTArray<BSUserContent, BSTArrayHeapAllocator>&)>
        FeaturedContentCallback;

    // src: PC_PDB_2019 (BSPlatform::BSModsManager)
    class BSModsManager
    {
    public:
        unsigned __int64 GetFeaturedContentListAsync(FeaturedContentCallback aCallback);
    };

    // src: PC_PDB_2019 (BSPlatform::BSBethesdaPlatform, reduced)
    class BSBethesdaPlatform
    {
    public:
        virtual ~BSBethesdaPlatform();

        unsigned __int64 GetFeaturedContentListAsync(FeaturedContentCallback aCallback);

        char unk08;                      // 08 (BSTSingletonSDM base)
        bool bEnablePlatform;            // 09
        bool bInitialized;               // 0A
        bool bEditor;                    // 0B
        char unk0C[0xA8 - 0x0C];
        BSModsManager* pModsManager;     // A8
    };

    unsigned __int64 BSBethesdaPlatform::GetFeaturedContentListAsync(FeaturedContentCallback aCallback)
    {
        unsigned __int64 uiRequestID = (unsigned __int64)-1;
        if (bEnablePlatform && pModsManager)
            uiRequestID = pModsManager->GetFeaturedContentListAsync(aCallback);
        return uiRequestID;
    }
}
}   // namespace ns_BSPlatform_BSBethesdaPlatform_GetFeaturedContentListAsync

// @f4 0x142574d90  bsplatform/BSBethesdaPlatform.cpp:2260
#pragma push_macro("_VARIADIC_MAX")
namespace ns_BSPlatform_BSBethesdaPlatform_SearchContentAsync {
enum BNetResult {};
#define _VARIADIC_MAX 10

namespace BSPlatform {

typedef std::function<void(BNetResult, uint64_t)> LocalFn;

} // namespace BSPlatform

typedef BSPlatform::LocalFn Fn_t;
extern uint64_t BSPlatform_BSModsManager_SearchContentAsync(void* apMgr, const void*, Fn_t);

namespace BSPlatform {

struct SubMgr {
    uint8_t dummy;
};

struct Platform {
    uint8_t pad00[9];
    bool bInitialized;
    uint8_t pad0a[0x9e];
    SubMgr* pMgr;

    uint64_t SearchContentAsync(const void* apArg, Fn_t cb);
};

// Forwards SearchContentAsync request to the sub-manager when initialized.
// src: PC_PDB_2019 0x142574d90
uint64_t Platform::SearchContentAsync(const void* arSearchParams, Fn_t aCallback) {
    uint64_t uiRet = (uint64_t)-1;
    if (bInitialized && pMgr) {
        uiRet = BSPlatform_BSModsManager_SearchContentAsync(pMgr, arSearchParams, aCallback);
    }
    return uiRet;
}

} // namespace BSPlatform
}   // namespace ns_BSPlatform_BSBethesdaPlatform_SearchContentAsync
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x142574e70  bsplatform/BSBethesdaPlatform.cpp:2281
struct BSPlatform_BSBethesdaPlatform_GetCategoriesList_Part;
int32_t BSPlatform_BSModsManager_GetCategoriesList(BSPlatform_BSBethesdaPlatform_GetCategoriesList_Part* part);

// Reasoned: state: 5 when inactive (0x09), else from the part (0xa8), 6 without one.
struct BSPlatform_BSBethesdaPlatform_GetCategoriesList_Object
{
    int32_t BSPlatform_BSBethesdaPlatform_GetCategoriesList() const;

    uint8_t        unk00[9];
    bool           active; // 0x09
    uint8_t        unk0a[0xa8 - 0xa];
    BSPlatform_BSBethesdaPlatform_GetCategoriesList_Part*   part;   // 0xa8
};

int32_t BSPlatform_BSBethesdaPlatform_GetCategoriesList_Object::BSPlatform_BSBethesdaPlatform_GetCategoriesList() const
{
    if (active)
    {
        if (part)
            return BSPlatform_BSModsManager_GetCategoriesList(part);
        return 6;
    }
    return 5;
}

// @f4 0x142574ea0  bsplatform/BSBethesdaPlatform.cpp:2309
#pragma push_macro("_VARIADIC_MAX")
namespace ns_BSPlatform_BSBethesdaPlatform_GetCategoriesListAsync {
enum BNetResult {};
#define _VARIADIC_MAX 10

namespace BSPlatform {

typedef std::function<void(BNetResult, uint64_t)> LocalFn;

} // namespace BSPlatform

typedef BSPlatform::LocalFn Fn_t;
extern uint64_t BSPlatform_BSModsManager_GetCategoriesListAsync(void* apMgr, Fn_t);

namespace BSPlatform {

struct SubMgr {
    uint8_t dummy;
};

struct Platform {
    uint8_t pad00[9];
    bool bInitialized;
    uint8_t pad0a[0x9e];
    SubMgr* pMgr;

    uint64_t GetCategoriesListAsync(Fn_t cb);
};

// Forwards GetCategoriesListAsync request to the sub-manager when initialized.
// src: PC_PDB_2019 0x142574ea0
uint64_t Platform::GetCategoriesListAsync(Fn_t aCallback) {
    uint64_t uiRet = (uint64_t)-1;
    if (bInitialized && pMgr) {
        uiRet = BSPlatform_BSModsManager_GetCategoriesListAsync(pMgr, aCallback);
    }
    return uiRet;
}

} // namespace BSPlatform
}   // namespace ns_BSPlatform_BSBethesdaPlatform_GetCategoriesListAsync
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x142574ff0  bsplatform/BSBethesdaPlatform.cpp:2404
#pragma push_macro("_VARIADIC_MAX")
namespace ns_BSPlatform_BSBethesdaPlatform_GetBlacklistAsync {
enum BNetResult {};
#define _VARIADIC_MAX 10

namespace BSPlatform {

typedef std::function<void(BNetResult, uint64_t)> LocalFn;

} // namespace BSPlatform

typedef BSPlatform::LocalFn Fn_t;
extern uint64_t BSPlatform_BSModsManager_GetBlacklistAsync(void* apMgr, Fn_t);

namespace BSPlatform {

struct SubMgr {
    uint8_t dummy;
};

struct Platform {
    uint8_t pad00[9];
    bool bInitialized;
    uint8_t pad0a[0x9e];
    SubMgr* pMgr;

    uint64_t GetBlacklistAsync(Fn_t cb);
};

// Forwards GetBlacklistAsync request to the sub-manager when initialized.
// src: PC_PDB_2019 0x142574ff0
uint64_t Platform::GetBlacklistAsync(Fn_t aCallback) {
    uint64_t uiRet = (uint64_t)-1;
    if (bInitialized && pMgr) {
        uiRet = BSPlatform_BSModsManager_GetBlacklistAsync(pMgr, aCallback);
    }
    return uiRet;
}

} // namespace BSPlatform
}   // namespace ns_BSPlatform_BSBethesdaPlatform_GetBlacklistAsync
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x1425750c0  bsplatform/BSBethesdaPlatform.cpp:2425
namespace ns_BSPlatform_BSBethesdaPlatform_GetCreation {
extern int BSPlatform_BSCreationClubManager_GetCreation(void* object);

class BSBethesdaPlatform
{
public:
    int BSPlatform_BSBethesdaPlatform_GetCreation();

    uint8_t unknown000[0x9];
    uint8_t unknown009;
    uint8_t unknown00a[0xa6];
    void* unknown0b0;
};

int BSBethesdaPlatform::BSPlatform_BSBethesdaPlatform_GetCreation()
{
    if (unknown009 != 0) {
        if (unknown0b0 != NULL)
            return BSPlatform_BSCreationClubManager_GetCreation(unknown0b0);
        return BSPlatform::BNET_NOT_INITIALIZED;
    }
    return BSPlatform::BNET_NOT_ENABLED;
}
}   // namespace ns_BSPlatform_BSBethesdaPlatform_GetCreation

// @f4 0x1425750f0  bsplatform/BSBethesdaPlatform.cpp:2454
namespace ns_BSPlatform_BSBethesdaPlatform_GetCreationAsync {
// BSPlatform::BSBethesdaPlatform::GetCreationAsync
// src: PDB 1.10.155 (name only; the body is reconstructed from the listing)


namespace BSPlatform
{
    enum BNetResult
    {
    };

    class BSCreation;

    class BSCreationClubManager
    {
    public:
        uint64_t GetCreationAsync(
            const char* name,
            std::function<void(BNetResult, uint64_t, const BSCreation&)> callback);
    };
}

// Stand-in for the platform object: only the two fields the function reads.
struct BSBethesdaPlatform
{
    uint8_t gap0000[9];                                  // +0x00
    uint8_t creationClubReady;                           // +0x09
    uint8_t gap000a[0xa6];                               // +0x0a
    BSPlatform::BSCreationClubManager* creationManager;  // +0xb0
    uint64_t GetCreationAsync(const char* name, std::function<void(BSPlatform::BNetResult, uint64_t, const BSPlatform::BSCreation&)> callback);
};

uint64_t BSBethesdaPlatform::GetCreationAsync(

    const char* apContentId,
    std::function<void(BSPlatform::BNetResult, uint64_t, const BSPlatform::BSCreation&)> aCallback)
{
    uint64_t result = static_cast<uint64_t>(-1);
    if (creationClubReady && creationManager)
        result = creationManager->GetCreationAsync(apContentId, aCallback);
    return result;
}
}   // namespace ns_BSPlatform_BSBethesdaPlatform_GetCreationAsync

// @f4 0x142575200  bsplatform/BSBethesdaPlatform.cpp:2503
#pragma push_macro("_VARIADIC_MAX")
namespace ns_BSPlatform_BSBethesdaPlatform_PurchaseCreationAsync {
#define _VARIADIC_MAX 10

namespace BSPlatform {

typedef std::function<void(int32_t, uint64_t)> LocalFn;

} // namespace BSPlatform

typedef BSPlatform::LocalFn Fn_t;
extern uint64_t BSPlatform_BSCreationClubManager_PurchaseCreationAsync(void* apMgr, const void*, Fn_t);

namespace BSPlatform {

struct SubMgr {
    uint8_t dummy;
};

struct Platform {
    uint8_t pad00[9];
    bool bInitialized;
    uint8_t pad0a[0xa6];
    SubMgr* pMgr;

    uint64_t PurchaseCreationAsync(const void* apArg, Fn_t cb);
};

// Forwards PurchaseCreationAsync request to the sub-manager when initialized.
// src: PC_PDB_2019 0x142575200
uint64_t Platform::PurchaseCreationAsync(const void* arCreation, Fn_t aCallback) {
    uint64_t uiRet = (uint64_t)-1;
    if (bInitialized && pMgr) {
        uiRet = BSPlatform_BSCreationClubManager_PurchaseCreationAsync(pMgr, arCreation, aCallback);
    }
    return uiRet;
}

} // namespace BSPlatform
}   // namespace ns_BSPlatform_BSBethesdaPlatform_PurchaseCreationAsync
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x142575310  bsplatform/BSBethesdaPlatform.cpp:2551
#pragma push_macro("_VARIADIC_MAX")
namespace ns_BSPlatform_BSBethesdaPlatform_GetWalletBalanceAsync {
enum BNetResult {};
#define _VARIADIC_MAX 10

namespace BSPlatform {

typedef std::function<void(BNetResult, uint64_t)> LocalFn;

} // namespace BSPlatform

typedef BSPlatform::LocalFn Fn_t;
extern uint64_t BSPlatform_BSCreationClubManager_GetWalletBalanceAsync(void* apMgr, Fn_t);

namespace BSPlatform {

struct SubMgr {
    uint8_t dummy;
};

struct Platform {
    uint8_t pad00[9];
    bool bInitialized;
    uint8_t pad0a[0xa6];
    SubMgr* pMgr;

    uint64_t GetWalletBalanceAsync(Fn_t cb);
};

// Forwards GetWalletBalanceAsync request to the sub-manager when initialized.
// src: PC_PDB_2019 0x142575310
uint64_t Platform::GetWalletBalanceAsync(Fn_t aCallback) {
    uint64_t uiRet = (uint64_t)-1;
    if (bInitialized && pMgr) {
        uiRet = BSPlatform_BSCreationClubManager_GetWalletBalanceAsync(pMgr, aCallback);
    }
    return uiRet;
}

} // namespace BSPlatform
}   // namespace ns_BSPlatform_BSBethesdaPlatform_GetWalletBalanceAsync
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x142575410  bsplatform/BSBethesdaPlatform.cpp:2598
#pragma push_macro("_VARIADIC_MAX")
namespace ns_BSPlatform_BSBethesdaPlatform_RefreshBNetEntitlementsAsync {
#define _VARIADIC_MAX 10

namespace BSPlatform {

typedef std::function<void(int32_t, uint64_t)> LocalFn;

} // namespace BSPlatform

typedef BSPlatform::LocalFn Fn_t;
extern uint64_t BSPlatform_BSCreationClubManager_RefreshBNetEntitlementsAsync(void* apMgr, Fn_t);

namespace BSPlatform {

struct SubMgr {
    uint8_t dummy;
};

struct Platform {
    uint8_t pad00[9];
    bool bInitialized;
    uint8_t pad0a[0xa6];
    SubMgr* pMgr;

    uint64_t RefreshBNetEntitlementsAsync(Fn_t cb);
};

// Forwards RefreshBNetEntitlementsAsync request to the sub-manager when initialized.
// src: PC_PDB_2019 0x142575410
uint64_t Platform::RefreshBNetEntitlementsAsync(Fn_t aCallback) {
    uint64_t uiRet = (uint64_t)-1;
    if (bInitialized && pMgr) {
        uiRet = BSPlatform_BSCreationClubManager_RefreshBNetEntitlementsAsync(pMgr, aCallback);
    }
    return uiRet;
}

} // namespace BSPlatform
}   // namespace ns_BSPlatform_BSBethesdaPlatform_RefreshBNetEntitlementsAsync
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x142575510  bsplatform/BSBethesdaPlatform.cpp:2651
#pragma push_macro("_VARIADIC_MAX")
namespace ns_BSPlatform_BSBethesdaPlatform_RefreshFirstPartyEntitlementsAsync {
#define _VARIADIC_MAX 10

namespace BSPlatform {

typedef std::function<void(int32_t, uint64_t)> LocalFn;

} // namespace BSPlatform

typedef BSPlatform::LocalFn Fn_t;
extern uint64_t BSPlatform_BSCreationClubManager_RefreshSteamEntitlementsAsync(void* apMgr, Fn_t);

namespace BSPlatform {

struct SubMgr {
    uint8_t dummy;
};

struct Platform {
    uint8_t pad00[9];
    bool bInitialized;
    uint8_t pad0a[0xa6];
    SubMgr* pMgr;

    uint64_t RefreshFirstPartyEntitlementsAsync(Fn_t cb);
};

// Forwards RefreshFirstPartyEntitlementsAsync request to the sub-manager when initialized.
// src: PC_PDB_2019 0x142575510
uint64_t Platform::RefreshFirstPartyEntitlementsAsync(Fn_t aCallback) {
    uint64_t uiRet = (uint64_t)-1;
    if (bInitialized && pMgr) {
        uiRet = BSPlatform_BSCreationClubManager_RefreshSteamEntitlementsAsync(pMgr, aCallback);
    }
    return uiRet;
}

} // namespace BSPlatform
}   // namespace ns_BSPlatform_BSBethesdaPlatform_RefreshFirstPartyEntitlementsAsync
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x142575610  bsplatform/BSBethesdaPlatform.cpp:2708
#pragma push_macro("_VARIADIC_MAX")
namespace ns_BSPlatform_BSBethesdaPlatform_RefreshSteamEntitlementsAsync {
#define _VARIADIC_MAX 10

namespace BSPlatform {

typedef std::function<void(int32_t, uint64_t)> LocalFn;

} // namespace BSPlatform

typedef BSPlatform::LocalFn Fn_t;
extern uint64_t BSPlatform_BSCreationClubManager_RefreshSteamEntitlementsAsync_uchar(void* apMgr, void*, uint64_t, Fn_t);

namespace BSPlatform {

struct SubMgr {
    uint8_t dummy;
};

struct Platform {
    uint8_t pad00[9];
    bool bInitialized;
    uint8_t pad0a[0xa6];
    SubMgr* pMgr;

    uint64_t RefreshSteamEntitlementsAsync(void* apData, uint64_t uSize, Fn_t cb);
};

// Forwards RefreshSteamEntitlementsAsync request to the sub-manager when initialized.
// src: PC_PDB_2019 0x142575610
uint64_t Platform::RefreshSteamEntitlementsAsync(void* apAppTicket, uint64_t auiTicketSize, Fn_t aCallback) {
    uint64_t uiRet = (uint64_t)-1;
    if (bInitialized && pMgr) {
        uiRet = BSPlatform_BSCreationClubManager_RefreshSteamEntitlementsAsync_uchar(pMgr, apAppTicket, auiTicketSize, aCallback);
    }
    return uiRet;
}

} // namespace BSPlatform
}   // namespace ns_BSPlatform_BSBethesdaPlatform_RefreshSteamEntitlementsAsync
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x142575730  bsplatform/BSBethesdaPlatform.cpp:2758
namespace ns_BSPlatform_BSBethesdaPlatform_GetPurchasedCreationsListAsync {
template <class T, class Allocator>
class BSTArray;

namespace BSPlatform {

enum BNetResult {};

class BSCreation;
class BSSearchParams;

typedef std::function<void(BNetResult, unsigned __int64, const BSTArray<BSCreation, BSTArrayHeapAllocator>&)> PurchasedCreationsCallback;

// src: PC_PDB_2019
class BSCreationClubManager {
public:
    unsigned __int64 GetPurchasedCreationsListAsync(const BSSearchParams& arSearchParams, PurchasedCreationsCallback aCallback);
};

// src: PC_PDB_2019
class BSBethesdaPlatform {
public:
    virtual ~BSBethesdaPlatform();

    unsigned __int64 GetPurchasedCreationsListAsync(const BSSearchParams& arSearchParams, PurchasedCreationsCallback aCallback);

    char cSingleton;                                // 08
    bool bEnablePlatform;                           // 09
    bool bInitialized;                              // 0a
    bool bEditor;                                   // 0b
    char pad0C[0xb0 - 0x0c];
    BSCreationClubManager* pCreationClubManager;    // b0
};

// src: PC_PDB_2019 0x142575730
unsigned __int64 BSBethesdaPlatform::GetPurchasedCreationsListAsync(const BSSearchParams& arSearchParams, PurchasedCreationsCallback aCallback)
{
    unsigned __int64 uiRequestID = (unsigned __int64)-1;
    if (bEnablePlatform && pCreationClubManager)
        uiRequestID = pCreationClubManager->GetPurchasedCreationsListAsync(arSearchParams, aCallback);
    return uiRequestID;
}

}
}   // namespace ns_BSPlatform_BSBethesdaPlatform_GetPurchasedCreationsListAsync

// @f4 0x142575840  bsplatform/BSBethesdaPlatform.cpp:2806
#pragma push_macro("_VARIADIC_MAX")
namespace ns_BSPlatform_BSBethesdaPlatform_GetFeaturedCreationsListAsync {
enum BNetResult {};
#define _VARIADIC_MAX 10

namespace BSPlatform {

typedef std::function<void(BNetResult, uint64_t)> LocalFn;

} // namespace BSPlatform

typedef BSPlatform::LocalFn Fn_t;
extern uint64_t BSPlatform_BSCreationClubManager_GetFeaturedCreationsListAsync(void* apMgr, Fn_t);

namespace BSPlatform {

struct SubMgr {
    uint8_t dummy;
};

struct Platform {
    uint8_t pad00[9];
    bool bInitialized;
    uint8_t pad0a[0xa6];
    SubMgr* pMgr;

    uint64_t GetFeaturedCreationsListAsync(Fn_t cb);
};

// Forwards GetFeaturedCreationsListAsync request to the sub-manager when initialized.
// src: PC_PDB_2019 0x142575840
uint64_t Platform::GetFeaturedCreationsListAsync(Fn_t aCallback) {
    uint64_t uiRet = (uint64_t)-1;
    if (bInitialized && pMgr) {
        uiRet = BSPlatform_BSCreationClubManager_GetFeaturedCreationsListAsync(pMgr, aCallback);
    }
    return uiRet;
}

} // namespace BSPlatform
}   // namespace ns_BSPlatform_BSBethesdaPlatform_GetFeaturedCreationsListAsync
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x142575940  bsplatform/BSBethesdaPlatform.cpp:2856
#pragma push_macro("_VARIADIC_MAX")
namespace ns_BSPlatform_BSBethesdaPlatform_SearchCreationsAsync {
enum BNetResult {};
#define _VARIADIC_MAX 10

namespace BSPlatform {

typedef std::function<void(BNetResult, uint64_t)> LocalFn;

} // namespace BSPlatform

typedef BSPlatform::LocalFn Fn_t;
extern uint64_t BSPlatform_BSCreationClubManager_SearchCreationsAsync(void* apMgr, const void*, Fn_t);

namespace BSPlatform {

struct SubMgr {
    uint8_t dummy;
};

struct Platform {
    uint8_t pad00[9];
    bool bInitialized;
    uint8_t pad0a[0xa6];
    SubMgr* pMgr;

    uint64_t SearchCreationsAsync(const void* apArg, Fn_t cb);
};

// Forwards SearchCreationsAsync request to the sub-manager when initialized.
// src: PC_PDB_2019 0x142575940
uint64_t Platform::SearchCreationsAsync(const void* arSearchParams, Fn_t aCallback) {
    uint64_t uiRet = (uint64_t)-1;
    if (bInitialized && pMgr) {
        uiRet = BSPlatform_BSCreationClubManager_SearchCreationsAsync(pMgr, arSearchParams, aCallback);
    }
    return uiRet;
}

} // namespace BSPlatform
}   // namespace ns_BSPlatform_BSBethesdaPlatform_SearchCreationsAsync
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x142575a50  bsplatform/BSBethesdaPlatform.cpp:2905
namespace ns_BSPlatform_BSBethesdaPlatform_GetCreationClubCategoriesListAsync {
// src: PC_PDB_2019 0x142575a50


template <class T, int DELTA, class POLICY>
class BSStringT
{
public:
	T* pData;
	unsigned int uiSize;
	unsigned int uiCapacity;
};


namespace BSPlatform
{
	enum BNetResult
	{
		BNET_RESULT_OK = 0,
		BNET_RESULT_FAILED = 1,
		BNET_RESULT_ABORTED = 2,
		BNET_RESULT_TIMED_OUT = 3,
		BNET_RESULT_PENDING = 4,
		BNET_RESULT_INVALID_ARGUMENT = 5,
		BNET_RESULT_SERVICE_UNAVAILABLE = 6,
		BNET_RESULT_NOT_LOGGED_IN = 7,
	};

	enum BSBNetEnvironment
	{
		BNET_ENV_UNKNOWN = 0,
	};

	typedef std::function<void (BNetResult, unsigned __int64,
		BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol>, BSTArrayHeapAllocator> const&)> CategoriesListCallback;

	class BSCreationClubManager
	{
	public:
		unsigned __int64 GetCategoriesListAsync(CategoriesListCallback aCallback);
	};

	class BSBethesdaPlatform
	{
	public:
		virtual ~BSBethesdaPlatform();

		unsigned __int64 GetCreationClubCategoriesListAsync(CategoriesListCallback aCallback);

	private:
		bool bUnused08;
		bool bEnablePlatform;
		bool bInitialized;
		bool bEditor;
		char cUnused0C[4];
		BSBNetEnvironment Environment;
		char cUnused14[0x6C];
		BSStringT<char, -1, DynamicMemoryManagementPol> sCountryCode;
		BSStringT<char, -1, DynamicMemoryManagementPol> sLanguageCode;
		class BSBNetAccountManager* pAccountManager;
		class BSModsManager* pModsManager;
		BSCreationClubManager* pCreationClubManager;
	};
}

unsigned __int64 BSPlatform::BSBethesdaPlatform::GetCreationClubCategoriesListAsync(
	BSPlatform::CategoriesListCallback aCallback)
{
	unsigned __int64 uiRequestId = (unsigned __int64)-1;

	if (bEnablePlatform && pCreationClubManager)
		uiRequestId = pCreationClubManager->GetCategoriesListAsync(aCallback);

	return uiRequestId;
}
}   // namespace ns_BSPlatform_BSBethesdaPlatform_GetCreationClubCategoriesListAsync

// @f4 0x142575b40  bsplatform/BSBethesdaPlatform.cpp:2944
namespace ns_BSPlatform_BSBethesdaPlatform_GetCreationClubCategoriesListCached {
struct BSBethesdaPlatform
{
    uint8_t unk00[0x09];
    uint8_t flag;
    uint8_t unk0a[0xa1];
    void* unk0b0;
};

extern "C" uint32_t BSPlatform_BSCreationClubManager_GetCategoriesListCached(void* self);

extern "C" uint32_t BSPlatform_BSBethesdaPlatform_GetCreationClubCategoriesListCached(BSBethesdaPlatform* self)
{
    if (self->flag != 0)
    {
        if (self->unk0b0 != nullptr)
        {
            return BSPlatform_BSCreationClubManager_GetCategoriesListCached(self->unk0b0);
        }

        return BSPlatform::BNET_NOT_INITIALIZED;
    }

    return BSPlatform::BNET_NOT_ENABLED;
}
}   // namespace ns_BSPlatform_BSBethesdaPlatform_GetCreationClubCategoriesListCached

// @f4 0x142575b70  bsplatform/BSBethesdaPlatform.cpp:2973
struct BSPlatform_BSBethesdaPlatform_GetCreationsListFromVccsEntitlements_Part;
int32_t BSPlatform_BSCreationClubManager_GetCreationsListFromVccsEntitlements(BSPlatform_BSBethesdaPlatform_GetCreationsListFromVccsEntitlements_Part* part);

// Reasoned: state: 5 when inactive (0x09), else from the part (0xb0), 6 without one.
struct BSPlatform_BSBethesdaPlatform_GetCreationsListFromVccsEntitlements_Object
{
    int32_t BSPlatform_BSBethesdaPlatform_GetCreationsListFromVccsEntitlements() const;

    uint8_t        unk00[9];
    bool           active; // 0x09
    uint8_t        unk0a[0xb0 - 0xa];
    BSPlatform_BSBethesdaPlatform_GetCreationsListFromVccsEntitlements_Part*   part;   // 0xb0
};

int32_t BSPlatform_BSBethesdaPlatform_GetCreationsListFromVccsEntitlements_Object::BSPlatform_BSBethesdaPlatform_GetCreationsListFromVccsEntitlements() const
{
    if (active)
    {
        if (part)
            return BSPlatform_BSCreationClubManager_GetCreationsListFromVccsEntitlements(part);
        return 6;
    }
    return 5;
}

// @f4 0x142575ba0  bsplatform/BSBethesdaPlatform.cpp:3002
namespace ns_BSPlatform_BSBethesdaPlatform_GetCreationsListFromVccsEntitlementsAsync {
template <class T, class Allocator> class BSTArray;

namespace BSPlatform
{
	enum BNetResult {};
	class BSCreation;

	typedef std::function<void(BNetResult, unsigned __int64, const BSTArray<BSCreation, BSTArrayHeapAllocator>&)> CreationsCallback;

	class BSCreationClubManager
	{
	public:
		unsigned __int64 GetCreationsListFromVccsEntitlementsAsync(const BSTArray<unsigned int, BSTArrayHeapAllocator>& arEntitlementIdList, CreationsCallback aCallback);
	};

	class BSBethesdaPlatform
	{
	public:
		unsigned __int64 GetCreationsListFromVccsEntitlementsAsync(const BSTArray<unsigned int, BSTArrayHeapAllocator>& arEntitlementIdList, CreationsCallback aCallback);

		uint8_t unk00[9];
		bool bInitialized;                       // 09
		uint8_t unk0A[0xA6];
		BSCreationClubManager* pCreationClub;    // B0
	};

	// src: PC_PDB_2019 0x142575ba0
	unsigned __int64 BSBethesdaPlatform::GetCreationsListFromVccsEntitlementsAsync(const BSTArray<unsigned int, BSTArrayHeapAllocator>& arEntitlementIdList, CreationsCallback aCallback)
	{
		unsigned __int64 requestId = static_cast<unsigned __int64>(-1);
		if (bInitialized && pCreationClub)
			requestId = pCreationClub->GetCreationsListFromVccsEntitlementsAsync(arEntitlementIdList, aCallback);
		return requestId;
	}
}
}   // namespace ns_BSPlatform_BSBethesdaPlatform_GetCreationsListFromVccsEntitlementsAsync

// @f4 0x142575cb0  bsplatform/BSBethesdaPlatform.cpp:3052
#pragma push_macro("_VARIADIC_MAX")
namespace ns_BSPlatform_BSBethesdaPlatform_GetVccsCatalogItemEntitlementListAsync {
enum BNetResult {};
#define _VARIADIC_MAX 10

namespace BSPlatform {

typedef std::function<void(BNetResult, uint64_t)> LocalFn;

} // namespace BSPlatform

typedef BSPlatform::LocalFn Fn_t;
extern uint64_t BSPlatform_BSCreationClubManager_GetVccsCatalogItemEntitlementListAsync(void* apMgr, const void*, Fn_t);

namespace BSPlatform {

struct SubMgr {
    uint8_t dummy;
};

struct Platform {
    uint8_t pad00[9];
    bool bInitialized;
    uint8_t pad0a[0xa6];
    SubMgr* pMgr;

    uint64_t GetVccsCatalogItemEntitlementListAsync(const void* apArg, Fn_t cb);
};

// Forwards GetVccsCatalogItemEntitlementListAsync request to the sub-manager when initialized.
// src: PC_PDB_2019 0x142575cb0
uint64_t Platform::GetVccsCatalogItemEntitlementListAsync(const void* apCatalogItemId, Fn_t aCallback) {
    uint64_t uiRet = (uint64_t)-1;
    if (bInitialized && pMgr) {
        uiRet = BSPlatform_BSCreationClubManager_GetVccsCatalogItemEntitlementListAsync(pMgr, apCatalogItemId, aCallback);
    }
    return uiRet;
}

} // namespace BSPlatform
}   // namespace ns_BSPlatform_BSBethesdaPlatform_GetVccsCatalogItemEntitlementListAsync
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x142575dc0  bsplatform/BSBethesdaPlatform.cpp:3102
#pragma push_macro("_VARIADIC_MAX")
namespace ns_BSPlatform_BSBethesdaPlatform_GetBundleChildCreationsAsync {
enum BNetResult {};
#define _VARIADIC_MAX 10

namespace BSPlatform {

typedef std::function<void(BNetResult, uint64_t)> LocalFn;

} // namespace BSPlatform

typedef BSPlatform::LocalFn Fn_t;
extern uint64_t BSPlatform_BSCreationClubManager_GetBundleChildCreationsAsync(void* apMgr, const void*, Fn_t);

namespace BSPlatform {

struct SubMgr {
    uint8_t dummy;
};

struct Platform {
    uint8_t pad00[9];
    bool bInitialized;
    uint8_t pad0a[0xa6];
    SubMgr* pMgr;

    uint64_t GetBundleChildCreationsAsync(const void* apArg, Fn_t cb);
};

// Forwards GetBundleChildCreationsAsync request to the sub-manager when initialized.
// src: PC_PDB_2019 0x142575dc0
uint64_t Platform::GetBundleChildCreationsAsync(const void* apCatalogItemId, Fn_t aCallback) {
    uint64_t uiRet = (uint64_t)-1;
    if (bInitialized && pMgr) {
        uiRet = BSPlatform_BSCreationClubManager_GetBundleChildCreationsAsync(pMgr, apCatalogItemId, aCallback);
    }
    return uiRet;
}

} // namespace BSPlatform
}   // namespace ns_BSPlatform_BSBethesdaPlatform_GetBundleChildCreationsAsync
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x142575ed0  bsplatform/BSBethesdaPlatform.cpp:3152
#pragma push_macro("_VARIADIC_MAX")
namespace ns_BSPlatform_BSBethesdaPlatform_CreateCreationAsync {
enum BNetResult {};
#define _VARIADIC_MAX 10

namespace BSPlatform {

typedef std::function<void(BNetResult, uint64_t)> LocalFn;

} // namespace BSPlatform

typedef BSPlatform::LocalFn Fn_t;
extern uint64_t BSPlatform_BSCreationClubManager_CreateCreationAsync(void* apMgr, const void*, Fn_t);

namespace BSPlatform {

struct SubMgr {
    uint8_t dummy;
};

struct Platform {
    uint8_t pad00[9];
    bool bInitialized;
    uint8_t pad0a[0xa6];
    SubMgr* pMgr;

    uint64_t CreateCreationAsync(const void* apArg, Fn_t cb);
};

// Forwards CreateCreationAsync request to the sub-manager when initialized.
// src: PC_PDB_2019 0x142575ed0
uint64_t Platform::CreateCreationAsync(const void* arCreation, Fn_t aCallback) {
    uint64_t uiRet = (uint64_t)-1;
    if (bInitialized && pMgr) {
        uiRet = BSPlatform_BSCreationClubManager_CreateCreationAsync(pMgr, arCreation, aCallback);
    }
    return uiRet;
}

} // namespace BSPlatform
}   // namespace ns_BSPlatform_BSBethesdaPlatform_CreateCreationAsync
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x142575fe0  bsplatform/BSBethesdaPlatform.cpp:3201
#pragma push_macro("_VARIADIC_MAX")
namespace ns_BSPlatform_BSBethesdaPlatform_UpdateCreationAsync {
#define _VARIADIC_MAX 10

namespace BSPlatform {

typedef std::function<void(int32_t, uint64_t)> LocalFn;

} // namespace BSPlatform

typedef BSPlatform::LocalFn Fn_t;
extern uint64_t BSPlatform_BSCreationClubManager_UpdateCreationAsync(void* apMgr, const void*, Fn_t);

namespace BSPlatform {

struct SubMgr {
    uint8_t dummy;
};

struct Platform {
    uint8_t pad00[9];
    bool bInitialized;
    uint8_t pad0a[0xa6];
    SubMgr* pMgr;

    uint64_t UpdateCreationAsync(const void* apArg, Fn_t cb);
};

// Forwards UpdateCreationAsync request to the sub-manager when initialized.
// src: PC_PDB_2019 0x142575fe0
uint64_t Platform::UpdateCreationAsync(const void* arCreation, Fn_t aCallback) {
    uint64_t uiRet = (uint64_t)-1;
    if (bInitialized && pMgr) {
        uiRet = BSPlatform_BSCreationClubManager_UpdateCreationAsync(pMgr, arCreation, aCallback);
    }
    return uiRet;
}

} // namespace BSPlatform
}   // namespace ns_BSPlatform_BSBethesdaPlatform_UpdateCreationAsync
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x1425760f0  bsplatform/BSBethesdaPlatform.cpp:3250
#pragma push_macro("_VARIADIC_MAX")
namespace ns_BSPlatform_BSBethesdaPlatform_DeleteCreationAsync {
#define _VARIADIC_MAX 10

namespace BSPlatform {

typedef std::function<void(int32_t, uint64_t)> LocalFn;

} // namespace BSPlatform

typedef BSPlatform::LocalFn Fn_t;
extern uint64_t BSPlatform_BSCreationClubManager_DeleteCreationAsync(void* apMgr, const void*, Fn_t);

namespace BSPlatform {

struct SubMgr {
    uint8_t dummy;
};

struct Platform {
    uint8_t pad00[9];
    bool bInitialized;
    uint8_t pad0a[0xa6];
    SubMgr* pMgr;

    uint64_t DeleteCreationAsync(const void* apArg, Fn_t cb);
};

// Forwards DeleteCreationAsync request to the sub-manager when initialized.
// src: PC_PDB_2019 0x1425760f0
uint64_t Platform::DeleteCreationAsync(const void* apContentId, Fn_t aCallback) {
    uint64_t uiRet = (uint64_t)-1;
    if (bInitialized && pMgr) {
        uiRet = BSPlatform_BSCreationClubManager_DeleteCreationAsync(pMgr, apContentId, aCallback);
    }
    return uiRet;
}

} // namespace BSPlatform
}   // namespace ns_BSPlatform_BSBethesdaPlatform_DeleteCreationAsync
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x142576200  bsplatform/BSBethesdaPlatform.cpp:3298
namespace ns_BSPlatform_BSBethesdaPlatform_GetAuthoredCreationsListAsync {


// Two empty bases: the Visual C++ layout gives the singleton base one byte (members start at +0x09).
template <class Traits>
struct BSTSingletonSDMBase : public Traits, public BSTSingletonSDMOpStaticBuffer<Traits>
{
};


namespace BSPlatform
{
enum BNetResult
{
};

class BSCreation;

class BSCreationClubManager
{
public:
    unsigned __int64 GetAuthoredCreationsListAsync(std::function<void(BNetResult, unsigned __int64, const BSTArray<BSCreation, BSTArrayHeapAllocator>&)> aCallback);
};

class BSBethesdaPlatform : public BSTSingletonSDM<BSBethesdaPlatform, BSTSingletonSDMOpStaticBuffer>
{
public:
    virtual ~BSBethesdaPlatform();

    unsigned __int64 GetAuthoredCreationsListAsync(std::function<void(BNetResult, unsigned __int64, const BSTArray<BSCreation, BSTArrayHeapAllocator>&)> aCallback);

    bool bEnablePlatform;  // +0x09
    bool bInitialized;     // +0x0a
    bool bEditor;          // +0x0b
    char m_pad0c[0xb0 - 0x0c];
    BSCreationClubManager* pCreationClubManager;  // +0xb0
};

// src: PC_PDB_2019 0x142576200
unsigned __int64 BSBethesdaPlatform::GetAuthoredCreationsListAsync(std::function<void(BNetResult, unsigned __int64, const BSTArray<BSCreation, BSTArrayHeapAllocator>&)> aCallback)
{
    unsigned __int64 uiRequestID = (unsigned __int64)-1;
    if (bEnablePlatform && pCreationClubManager)
    {
        uiRequestID = pCreationClubManager->GetAuthoredCreationsListAsync(aCallback);
    }
    return uiRequestID;
}

}  // namespace BSPlatform
}   // namespace ns_BSPlatform_BSBethesdaPlatform_GetAuthoredCreationsListAsync

// @f4 0x1425762d0  bsplatform/BSBethesdaPlatform.cpp:1578
namespace ns_BSPlatform_BSBethesdaPlatform_UploadBinaryData {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)


namespace BSPlatform
{

enum BNetResult
{
};

class BSModsManager
{
public:
    BNetResult UploadBinaryData(char const* path, std::unique_ptr<BSStorage> storage);
};

class BSBethesdaPlatform
{
public:
    uint8_t unknown000[0x9];
    uint8_t unknown009;
    uint8_t unknown00a[0x9e];
    BSModsManager* modsManager;
};

}

BSPlatform::BNetResult BSPlatform_BSBethesdaPlatform_UploadBinaryData(BSPlatform::BSBethesdaPlatform* object, char const* apContentId, std::unique_ptr<BSStorage> aupSource)
{
    BSPlatform::BNetResult result;
    if (object->unknown009 != 0)
    {
        if (object->modsManager != NULL)
        {
            result = object->modsManager->UploadBinaryData(apContentId, std::move(aupSource));
        }
        else
        {
            result = (BSPlatform::BNetResult)6;
        }
    }
    else
    {
        result = (BSPlatform::BNetResult)5;
    }
    return result;
}
}   // namespace ns_BSPlatform_BSBethesdaPlatform_UploadBinaryData

// @f4 0x142576350  bsplatform/BSBethesdaPlatform.cpp:1608
#pragma push_macro("_VARIADIC_MAX")
namespace ns_BSPlatform_BSBethesdaPlatform_UploadBinaryDataAsync {
#define _VARIADIC_MAX 10

namespace BSPlatform {

struct BinData {
    virtual ~BinData() {}
};

typedef std::function<void(int32_t, uint64_t)> LocalFn;
typedef std::unique_ptr<BinData> BinPtr;

} // namespace BSPlatform

extern uint64_t BSPlatform_BSModsManager_UploadBinaryDataAsync(void* apMgr, const char* apName, BSPlatform::BinPtr apData, BSPlatform::LocalFn cb);

namespace BSPlatform {

struct Platform {
    uint8_t pad00[9];
    bool bInitialized;
    uint8_t pad0a[0x9e];
    void* pMgr;

    // Forwards UploadBinaryDataAsync request to the platform sub-manager when initialized.
    // src: PC_PDB_2019 0x142576350
    uint64_t UploadBinaryDataAsync(const char* apName, BinPtr apData, LocalFn cb);
};

uint64_t Platform::UploadBinaryDataAsync(const char* apContentId, BinPtr aupSource, LocalFn aCallback) {
    uint64_t uiRet = (uint64_t)-1;
    if (bInitialized && pMgr) {
        uiRet = BSPlatform_BSModsManager_UploadBinaryDataAsync(pMgr, apContentId, std::move(aupSource), aCallback);
    }
    return uiRet;
}

} // namespace BSPlatform
}   // namespace ns_BSPlatform_BSBethesdaPlatform_UploadBinaryDataAsync
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x142576490  bsplatform/BSBethesdaPlatform.cpp:1665
namespace ns_BSPlatform_BSBethesdaPlatform_DownloadBinaryDataAsync {
namespace BSPlatform {

enum class BNetResult : int {};

class BSModsManager {
public:
    unsigned __int64 DownloadBinaryDataAsync(char const* contentId, int projectId, int branchId,
                                              char const* fileName, unsigned __int64 fileSize,
                                              std::function<void(BNetResult, unsigned __int64, char const*)> callback);
};

// Stand-in for the bethesda platform object; only the fields this function reads are laid out.
class BSBethesdaPlatform {
public:
    unsigned __int64 DownloadBinaryDataAsync(char const* apContentId, int aiProjectId, int aiBranchId,
                                              char const* apFileName, unsigned __int64 auiFileSize,
                                              std::function<void(BNetResult, unsigned __int64, char const*)> aCallback);

private:
    char reserved0[9];
    bool bEnablePlatform;
    char reserved1[0xa8 - 10];
    BSModsManager* pModsManager;
};

}  // namespace BSPlatform

// src: PC_PDB_2019 0x142576490
unsigned __int64 BSPlatform::BSBethesdaPlatform::DownloadBinaryDataAsync(
    char const* apContentId, int aiProjectId, int aiBranchId, char const* apFileName, unsigned __int64 auiFileSize,
    std::function<void(BNetResult, unsigned __int64, char const*)> aCallback) {
    unsigned __int64 result = static_cast<unsigned __int64>(-1);
    if (bEnablePlatform && pModsManager) {
        result = pModsManager->DownloadBinaryDataAsync(apContentId, aiProjectId, aiBranchId, apFileName, auiFileSize, aCallback);
    }
    return result;
}
}   // namespace ns_BSPlatform_BSBethesdaPlatform_DownloadBinaryDataAsync

// @f4 0x1425765d0  bsplatform/BSBethesdaPlatform.cpp:1718
#pragma push_macro("_VARIADIC_MAX")
namespace ns_BSPlatform_BSBethesdaPlatform_DownloadImageAsync {
#define _VARIADIC_MAX 10

namespace BSPlatform {

typedef std::function<void(int32_t, uint64_t)> LocalFn;

} // namespace BSPlatform

typedef BSPlatform::LocalFn Fn_t;
extern uint64_t BSPlatform_BSModsManager_DownloadImageAsync(void* apMgr, const char*, void*, uint64_t, Fn_t);

namespace BSPlatform {

struct SubMgr {
    uint8_t dummy;
};

struct Platform {
    uint8_t pad00[9];
    bool bInitialized;
    uint8_t pad0a[0x9e];
    SubMgr* pMgr;

    uint64_t DownloadImageAsync(const char* apStr, void* apBuf, uint64_t uSize, Fn_t cb);
};

// Forwards DownloadImageAsync request to the sub-manager when initialized.
// src: PC_PDB_2019 0x1425765d0
uint64_t Platform::DownloadImageAsync(const char* apImageURL, void* apImageBuffer, uint64_t auiBufferSize, Fn_t aCallback) {
    uint64_t uiRet = (uint64_t)-1;
    if (bInitialized && pMgr) {
        uiRet = BSPlatform_BSModsManager_DownloadImageAsync(pMgr, apImageURL, apImageBuffer, auiBufferSize, aCallback);
    }
    return uiRet;
}

} // namespace BSPlatform
}   // namespace ns_BSPlatform_BSBethesdaPlatform_DownloadImageAsync
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x142576700  bsplatform/BSBethesdaPlatform.cpp:3346
namespace ns_BSPlatform_BSBethesdaPlatform_GetMOTDAsync {
// src: PC_PDB_2019 0x142576700
// unsigned __int64 BSPlatform::BSBethesdaPlatform::GetMOTDAsync(std::function<...> aCallback):
// hands the request to the core services manager when the platform is enabled; returns the request id, or -1.

namespace BSPlatform
{
    // src: PC_PDB_2019 (BSPlatform::BNetResult)
    enum BNetResult
    {
        kSuccess = 0
    };

    typedef std::function<void(BNetResult, unsigned __int64, const char*)> MOTDCallback;

    // src: PC_PDB_2019 (BSPlatform::BSCoreServicesManager)
    class BSCoreServicesManager
    {
    public:
        unsigned __int64 GetMOTDAsync(MOTDCallback aCallback);
    };

    // src: PC_PDB_2019 (BSPlatform::BSBethesdaPlatform, reduced)
    class BSBethesdaPlatform
    {
    public:
        virtual ~BSBethesdaPlatform();

        unsigned __int64 GetMOTDAsync(MOTDCallback aCallback);

        char unk08;                                  // 08 (BSTSingletonSDM base)
        bool bEnablePlatform;                        // 09
        bool bInitialized;                           // 0A
        bool bEditor;                                // 0B
        char unk0C[0xB8 - 0x0C];
        BSCoreServicesManager* pCoreServicesManager; // B8
    };

    unsigned __int64 BSBethesdaPlatform::GetMOTDAsync(MOTDCallback aCallback)
    {
        unsigned __int64 uiRequestID = (unsigned __int64)-1;
        if (bEnablePlatform && pCoreServicesManager)
            uiRequestID = pCoreServicesManager->GetMOTDAsync(aCallback);
        return uiRequestID;
    }
}
}   // namespace ns_BSPlatform_BSBethesdaPlatform_GetMOTDAsync

// @f4 0x142576830  bsplatform/BSBethesdaPlatform.cpp:3422
#pragma push_macro("_VARIADIC_MAX")
namespace ns_BSPlatform_BSBethesdaPlatform_GetExternalServerStatusAsync {
enum BNetResult {};
#define _VARIADIC_MAX 10

namespace BSPlatform {

typedef std::function<void(BNetResult, uint64_t)> LocalFn;

} // namespace BSPlatform

typedef BSPlatform::LocalFn Fn_t;
extern uint64_t BSPlatform_BSCoreServicesManager_GetExternalServerStatusAsync(void* apMgr, Fn_t);

namespace BSPlatform {

struct SubMgr {
    uint8_t dummy;
};

struct Platform {
    uint8_t pad00[9];
    bool bInitialized;
    uint8_t pad0a[0xae];
    SubMgr* pMgr;

    uint64_t GetExternalServerStatusAsync(Fn_t cb);
};

// Forwards GetExternalServerStatusAsync request to the sub-manager when initialized.
// src: PC_PDB_2019 0x142576830
uint64_t Platform::GetExternalServerStatusAsync(Fn_t aCallback) {
    uint64_t uiRet = (uint64_t)-1;
    if (bInitialized && pMgr) {
        uiRet = BSPlatform_BSCoreServicesManager_GetExternalServerStatusAsync(pMgr, aCallback);
    }
    return uiRet;
}

} // namespace BSPlatform
}   // namespace ns_BSPlatform_BSBethesdaPlatform_GetExternalServerStatusAsync
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x142576a50  bsplatform/BSBethesdaPlatform.cpp:3648
namespace ns_BSPlatform_BSBethesdaPlatform_CancelRequest {
extern "C" {
    extern char str_User_Cancelled[];
    __declspec(dllimport) void __stdcall EnterCriticalSection(void* cs);
    __declspec(dllimport) void __stdcall LeaveCriticalSection(void* cs);
}
extern void BSPlatform_BSBNetLogger_SubmitResponseForLogging_BNetResult(uint64_t reqId, uint32_t code, const char* msg);
extern void bnet_AsyncOperationProxy_Cancel(void* obj);

struct CSLock {
    void* cs;
    __forceinline CSLock(void* c) : cs(c) {
        EnterCriticalSection(cs);
    }
    __forceinline ~CSLock() {
        if (cs) {
            LeaveCriticalSection(cs);
        }
    }
};

struct BSBethesdaPlatform {
    uint8_t pad00[9];
    bool bInitialized;
    uint8_t pad0a[0x13e];
    std::map<uint64_t, uint8_t*> reqMap;
    uint8_t csBuf[0x28];

    // Cancels an active platform request by ID under the request map critical section.
    // src: PC_PDB_2019 0x142576a50
    void CancelRequest(uint64_t reqId);
};

void BSBethesdaPlatform::CancelRequest(uint64_t auiRequestId) {
    if (bInitialized) {
        BSPlatform_BSBNetLogger_SubmitResponseForLogging_BNetResult(auiRequestId, BSPlatform::BNET_CANCELLED, str_User_Cancelled);
        CSLock lock(csBuf);
        std::map<uint64_t, uint8_t*>::iterator it = reqMap.find(auiRequestId);
        if (it != reqMap.end() && it->second) {
            bnet_AsyncOperationProxy_Cancel(it->second + 8);
        }
    }
}
}   // namespace ns_BSPlatform_BSBethesdaPlatform_CancelRequest

// @f4 0x142576b30  bsplatform/BSBethesdaPlatform.cpp:3760
namespace ns_BSPlatform_BSBethesdaPlatform_DeleteRequest {
// src: PC_PDB_2019, platform singleton base in the class layout.


// src: PC_PDB_2019, AsyncRequestsCS in the platform class layout.
class BSCriticalSection
{
public:
    void Lock() { EnterCriticalSection(&section); }
    void Unlock() { LeaveCriticalSection(&section); }

private:
    CRITICAL_SECTION section; // src: reasoned from the critical section API.
};

namespace BSPlatform
{
// src: PC_PDB_2019, AsyncRequests mapped type.
class BSAsyncRequestBase
{
public:
    virtual ~BSAsyncRequestBase();
};

// src: PC_PDB_2019, platform class layout.
class BSBNetAccountManager;
class BSModsManager;
class BSCreationClubManager;
class BSCoreServicesManager;
class BSTerminatedCallback;

class BSBethesdaPlatform
    : public BSTSingletonSDM<BSBethesdaPlatform, BSTSingletonSDMOpStaticBuffer>
{
public:
    virtual ~BSBethesdaPlatform();
    bool DeleteRequest(unsigned __int64 auiRequestId);

private:
    bool bEnablePlatform;
    bool bInitialized;
    bool bEditor;
    std::aligned_storage<112, 8>::type Environment;
    std::aligned_storage<16, 8>::type sCountryCode;
    std::aligned_storage<16, 8>::type sLanguageCode;
    BSBNetAccountManager* pAccountManager;
    BSModsManager* pModsManager;
    BSCreationClubManager* pCreationClubManager;
    BSCoreServicesManager* pCoreServicesManager;
    std::aligned_storage<136, 8>::type BizIntEventManager;
    std::map<unsigned __int64, BSAsyncRequestBase*> AsyncRequests;
    BSCriticalSection AsyncRequestsCS;
    BSTerminatedCallback* pTerminatedCallback;
};
}

// src: PC_PDB_2019 0x142576b30
bool BSPlatform::BSBethesdaPlatform::DeleteRequest(unsigned __int64 auiRequestId)
{
    BSAutoLock<BSCriticalSection> lock(AsyncRequestsCS);
    bool deleted = false;
    std::map<unsigned __int64, BSAsyncRequestBase*>::iterator request =
        AsyncRequests.find(auiRequestId);
    if (request != AsyncRequests.end()) {
        delete request->second;
        AsyncRequests.erase(request);
        deleted = true;
    }
    return deleted;
}
}   // namespace ns_BSPlatform_BSBethesdaPlatform_DeleteRequest

// @f4 0x142576c10  bsplatform/BSBethesdaPlatform.cpp:3782
namespace ns_BSPlatform_BSBethesdaPlatform_HandleFirstPartyUserSignedIn {
extern uint8_t str_BSPlatform_BSBethesdaPlatform_HandleFirs;
void* BSPlatform_LogLocalOnlyMessage(void*);

void* BSPlatform_BSBethesdaPlatform_HandleFirstPartyUserSignedIn(void) {
    return BSPlatform_LogLocalOnlyMessage(&str_BSPlatform_BSBethesdaPlatform_HandleFirs);
}
}   // namespace ns_BSPlatform_BSBethesdaPlatform_HandleFirstPartyUserSignedIn

// @f4 0x142576c30  bsplatform/BSBethesdaPlatform.cpp:3794
extern uint8_t str_BSPlatform_BSBethesdaPlatform_HandleFirs_2;
void* BSPlatform_LogLocalOnlyMessage(void*);

void* BSPlatform_BSBethesdaPlatform_HandleFirstPartyUserSignedOut(void) {
    return BSPlatform_LogLocalOnlyMessage(&str_BSPlatform_BSBethesdaPlatform_HandleFirs_2);
}

// @f4 0x142576c50  bsplatform/BSBethesdaPlatform.cpp:3812
namespace ns_BSPlatform_BSBethesdaPlatform_HandleAppConstrained {
extern "C" void BSPlatform_LogLocalOnlyMessage(void* self);
extern "C" void BSPlatform_BSBizIntEventManager_HandleAppConstrained(void* self, uint8_t flag);
extern "C" void* str_BSPlatform_BSBethesdaPlatform_HandleAppC;

extern "C" void BSPlatform_BSBethesdaPlatform_HandleAppConstrained(void* self, bool aIsConstrained)
{
    uint8_t saved = aIsConstrained;
    BSPlatform_LogLocalOnlyMessage(&str_BSPlatform_BSBethesdaPlatform_HandleAppC);
    BSPlatform_BSBizIntEventManager_HandleAppConstrained(reinterpret_cast<uint8_t*>(self) + 0xC0, saved);
}
}   // namespace ns_BSPlatform_BSBethesdaPlatform_HandleAppConstrained

// @f4 0x142576c90  bsplatform/BSBethesdaPlatform.cpp:3823
namespace ns_BSPlatform_BSBethesdaPlatform_SubmitBizIntClientTrackingEvent {
struct BSBethesdaPlatform;

struct BSBethesdaPlatform
{
    uint8_t pad0[0xc0];
    unsigned char mc0; // +0xc0
    void SubmitBizIntClientTrackingEvent();
};

void BSPlatform_BSBizIntEventManager_HandleClientTrackingEvent(void*);

void BSBethesdaPlatform::SubmitBizIntClientTrackingEvent()
{
    BSPlatform_BSBizIntEventManager_HandleClientTrackingEvent(&mc0);
}
}   // namespace ns_BSPlatform_BSBethesdaPlatform_SubmitBizIntClientTrackingEvent

// @f4 0x142576cb0  bsplatform/BSBethesdaPlatform.cpp:3468
namespace ns_BSPlatform_BSBethesdaPlatform_LogClientErrorToBNet {
namespace BSPlatform
{
    struct Pair50 { Pair50() throw() : v(_mm_setzero_si128()) {} __m128i v; };
    struct BSErrorLogInfo
    {
        BSErrorLogInfo(uint32_t k, uint32_t m, int64_t p0, int64_t p1) throw()
            : kind(k), module(m), a10(0), a18(0), a20(0), a28(0), a30(0), a38(0), param0(p0), param1(p1), a60(0)
        {
        }
        uint32_t kind;          // 0x00
        uint64_t module;         // 0x08
        uint32_t a10;           // 0x10
        uint64_t a18;
        uint64_t a20;
        uint64_t a28;
        uint32_t a30;           // 0x30
        uint64_t a38;
        int64_t param0;         // 0x40
        int64_t param1;         // 0x48
        Pair50 a50;        // 0x50
        uint64_t a60;           // 0x60
    };

    void LogErrorToBNet(const BSErrorLogInfo& info, const char* message);

    namespace Logger
    {
        enum ClientModule { ClientModule_None };
    }

    class BSBethesdaPlatform
    {
    public:
        static void LogClientErrorToBNet(Logger::ClientModule aeClientModule, __int64 aParam0, __int64 aParam1, const char* apFormat, ...);
    };
}

// src: PC_PDB_2019 0x142576cb0
void BSPlatform::BSBethesdaPlatform::LogClientErrorToBNet(Logger::ClientModule aeClientModule, __int64 aParam0, __int64 aParam1, const char* apFormat, ...)
{
    char szBuffer[0x400] = { 0 };
    va_list args;
    va_start(args, apFormat);
    vsprintf_s(szBuffer, sizeof(szBuffer), apFormat, args);
    va_end(args);

    BSErrorLogInfo logErrorInfo(0x63, aeClientModule, aParam0, aParam1);
    LogErrorToBNet(logErrorInfo, szBuffer);
}
}   // namespace ns_BSPlatform_BSBethesdaPlatform_LogClientErrorToBNet

// @f4 0x142576d70  bsplatform/BSBethesdaPlatform.cpp:3498
void BSPlatform_GetBNetResultString();

void BSPlatform_BSBethesdaPlatform_GetBNetResultString(void)
{
    BSPlatform_GetBNetResultString();
    return;
}

// @f4 0x142576d80  bsplatform/BSBethesdaPlatform.cpp:3508
void BSPlatform_GetBNetResultUserMessage();

void BSPlatform_BSBethesdaPlatform_GetBNetResultUserMessage(void)
{
    BSPlatform_GetBNetResultUserMessage();
    return;
}

// @f4 0x142576d90  bsplatform/BSBethesdaPlatform.cpp:3539
namespace ns_BSPlatform_BSBethesdaPlatform_SetCountryCode {
extern "C" {
__declspec(dllimport) long __stdcall GetUserGeoID(unsigned long GeoClass);
__declspec(dllimport) int __stdcall GetGeoInfoW(long Location, unsigned long GeoType, wchar_t* lpGeoData, int cchData, unsigned short LangId);
__declspec(dllimport) int __stdcall WideCharToMultiByte(unsigned int CodePage, unsigned long dwFlags, const wchar_t* lpWideCharStr, int cchWideChar, char* lpMultiByteStr, int cbMultiByte, const char* lpDefaultChar, int* lpUsedDefaultChar);
__declspec(dllimport) int __cdecl _strupr_s(char* str, size_t numberOfElements);
}

struct FixedString;
void BSStringT_char_1_DynamicMemoryManagementPol_Set(FixedString* target, const char* value, int mode);

struct FixedString {
    char* data;
    uint16_t length;

    void SetUppercase(const char* value)
    {
        BSStringT_char_1_DynamicMemoryManagementPol_Set(this, value, 2);
        if (data != 0)
            _strupr_s(data, length + 1);
    }
};

struct BSBethesdaPlatform {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    FixedString name;
    void SetCountryCode(const char* suppliedName);
};

extern const char str_empty[];

char* bnet_CountryEnumToString(uint32_t id);

void BSBethesdaPlatform::SetCountryCode(const char* apCountryCode)
{
    FixedString* name = &this->name;
    BSStringT_char_1_DynamicMemoryManagementPol_Set(name, str_empty, 0);

    if (apCountryCode != 0 && *apCountryCode != 0) {
        name->SetUppercase(apCountryCode);
    } else {
        wchar_t pcountryCode[16] = { 0 };
        long geoId = GetUserGeoID(16);
        GetGeoInfoW(geoId, 4, pcountryCode, 32, 0);
        if (pcountryCode[0] != 0) {
            char pbuffer[16] = { 0 };
            WideCharToMultiByte(65001, 0, pcountryCode, -1, pbuffer, 16, 0, 0);
            name->SetUppercase(pbuffer);
        }
    }

    if (this->name.length == 0) {
        const char* fallback = bnet_CountryEnumToString(0xe2);
        name->SetUppercase(fallback);
    }
}
}   // namespace ns_BSPlatform_BSBethesdaPlatform_SetCountryCode

// @f4 0x142576ef0  bsplatform/BSBethesdaPlatform.cpp:3598
namespace ns_BSPlatform_BSBethesdaPlatform_SetLanguageCode {

template <class T, int32_t N, class Policy>
class BSStringT  // src: symbol registry
{
public:
	bool Set(const T* a_string, uint64_t a_length);

	void MakeLower()
	{
		if (data)
			_strlwr_s(data, length + 1);
	}

	T*       data;     // 00
	uint16_t length;   // 08
	uint16_t maxSize;  // 0A
};

typedef BSStringT<char, -1, DynamicMemoryManagementPol> BSString;

namespace BSPlatform
{
	const char* GetBDKLanguageFromBGSLanguage(const char* a_language);
}

int32_t bnet_LanguageStringToEnum(const char* a_language);  // language id
const char* bnet_LanguageEnumToString(int32_t a_id);  // language code

extern const char str_empty[];  // ""

class BSBethesdaPlatform
{
public:
	void BSPlatform_BSBethesdaPlatform_SetLanguageCode(const char* a_language);

	uint8_t  unk00[0x90];
	BSString language;  // 90
};

void BSBethesdaPlatform::BSPlatform_BSBethesdaPlatform_SetLanguageCode(const char* apLanguage)
{
	language.Set(str_empty, 0);
	if (apLanguage && *apLanguage)
		language.Set(bnet_LanguageEnumToString(bnet_LanguageStringToEnum(BSPlatform::GetBDKLanguageFromBGSLanguage(apLanguage))), 0);
	if (language.length == 0)
		language.Set(bnet_LanguageEnumToString(2), 2);
	language.MakeLower();
}
}   // namespace ns_BSPlatform_BSBethesdaPlatform_SetLanguageCode

// @f4 0x142576fb0  bsplatform/BSBethesdaPlatform.cpp:3671
namespace ns_BSPlatform_BSBethesdaPlatform_AddRequest {
struct BSCriticalSection {
    CRITICAL_SECTION cs;
    void Lock() { EnterCriticalSection(&cs); }
    void Unlock() { LeaveCriticalSection(&cs); }
};

struct BSCriticalSectionLock {
    BSCriticalSection* pLock;
    explicit BSCriticalSectionLock(BSCriticalSection& lock) : pLock(&lock) {
        pLock->Lock();
    }
    ~BSCriticalSectionLock() {
        if (pLock) {
            pLock->Unlock();
        }
    }
};


namespace BSPlatform {

class BSAsyncRequestBase {
public:
    virtual ~BSAsyncRequestBase();
    uint8_t asyncProxy[32];
    __int64 iCreateTime;
    uint64_t sName;
    unsigned int uNameCrc32;
};

class BSBethesdaPlatform : public BSTSingletonSDM<BSBethesdaPlatform, BSTSingletonSDMOpStaticBuffer> {
public:
    virtual ~BSBethesdaPlatform();

    bool bEnablePlatform;
    bool bInitialized;
    bool bEditor;
    uint8_t Environment[112];
    uint8_t sCountryCode[16];
    uint8_t sLanguageCode[16];
    void* pAccountManager;
    void* pModsManager;
    void* pCreationClubManager;
    void* pCoreServicesManager;
    uint8_t BizIntEventManager[136];
    std::map<unsigned __int64, BSAsyncRequestBase*> AsyncRequests;
    BSCriticalSection AsyncRequestsCS;
    void* pTerminatedCallback;

private:
    bool AddRequest(unsigned __int64 auiRequestId, BSAsyncRequestBase* apRequest);
};

// src: PC_PDB_2019 0x142576fb0
bool BSBethesdaPlatform::AddRequest(unsigned __int64 auiRequestId, BSAsyncRequestBase* apRequest) {
    if (auiRequestId == static_cast<unsigned __int64>(-1) || !apRequest) {
        return false;
    }

    BSCriticalSectionLock lock(AsyncRequestsCS);
    return AsyncRequests.insert(std::make_pair(auiRequestId, apRequest)).second;
}

}
}   // namespace ns_BSPlatform_BSBethesdaPlatform_AddRequest
