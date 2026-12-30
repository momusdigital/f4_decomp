// Functions of bssteam/BSSystemUtility_Steam in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include <new>
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "types/BSSteamSystemUtility.h"

// @f4 0x1414813f0  bssteam/BSSystemUtility_Steam.cpp:16
extern int S1_BSSystemUtility_Steam;
extern unsigned char stutility[];
void BSSteamSystemUtility_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BSSystemUtility_QInstance_stutility();

void* BSSystemUtility_QInstance()
{
    if ((S1_BSSystemUtility_Steam & 1) == 0)
    {
        S1_BSSystemUtility_Steam = S1_BSSystemUtility_Steam | 1;
        BSSteamSystemUtility_ctor(stutility);
        atexit_atonexit(atexit_BSSystemUtility_QInstance_stutility);
    }
    return stutility;
}

// @f4 0x141481440  sdk/steamworks/public/steam/steam_api.h:231
namespace ns_CCallResult_BSSteamSystemUtility_EncryptedAppTicketResponse_t_dtor {
extern "C" __declspec(dllimport) void SteamAPI_UnregisterCallResult(void* callback, uint64_t handle);

class BSSteamSystemUtility;
struct EncryptedAppTicketResponse_t;

template <class T, class U>
struct CCallResult
{
    uint8_t  m_auGap08[8];
    uint64_t m_uHandle10;  // 0x10

    ~CCallResult();

    virtual void Run();
};

template <class T, class U>
CCallResult<T, U>::~CCallResult()
{
    uint64_t handle = m_uHandle10;
    if (handle)
    {
        SteamAPI_UnregisterCallResult(this, handle);
        m_uHandle10 = 0;
    }
}

template <class T, class U>
void CCallResult<T, U>::Run()
{
}

template struct CCallResult<BSSteamSystemUtility, EncryptedAppTicketResponse_t>;
}   // namespace ns_CCallResult_BSSteamSystemUtility_EncryptedAppTicketResponse_t_dtor

// @f4 0x1414814b0
namespace ns_BSSteamSystemUtility_dtor {
typedef uint64_t SteamAPICall_t;
struct EncryptedAppTicketResponse_t { int m_eResult; };
struct DlcInstalled_t { uint32_t m_nAppID; };
struct GameOverlayActivated_t { uint8_t m_bActive; };

extern "C" __declspec(dllimport) void SteamAPI_UnregisterCallback(void* pCallback);
extern "C" __declspec(dllimport) void SteamAPI_UnregisterCallResult(void* pCallback, SteamAPICall_t hAPICall);

class CCallbackBase
{
public:
    CCallbackBase() { m_nCallbackFlags = 0; m_iCallback = 0; }
    virtual void Run(void* pvParam) = 0;
    virtual void Run(void* pvParam, bool bIOFailure, SteamAPICall_t hSteamAPICall) = 0;
    virtual int GetCallbackSizeBytes() = 0;

    uint8_t m_nCallbackFlags;
    int m_iCallback;
};

class BSSteamSystemUtility;

template <class T, class P, bool bGameServer>
class CCallback : protected CCallbackBase
{
public:
    virtual ~CCallback() throw() { if (m_nCallbackFlags & 0x01) SteamAPI_UnregisterCallback(this); }
    virtual void Run(void* pvParam);
    virtual void Run(void* pvParam, bool bIOFailure, SteamAPICall_t hSteamAPICall);
    virtual int GetCallbackSizeBytes();

    T* m_pObj;
    void (T::*m_Func)(P*);
};

template <class T, class P>
class CCallResult : protected CCallbackBase
{
public:
    virtual ~CCallResult() throw() { Cancel(); }
    void Cancel()
    {
        if (m_hAPICall) {
            SteamAPI_UnregisterCallResult(this, m_hAPICall);
            m_hAPICall = 0;
        }
    }
    virtual void Run(void* pvParam);
    virtual void Run(void* pvParam, bool bIOFailure, SteamAPICall_t hSteamAPICall);
    virtual int GetCallbackSizeBytes();

    SteamAPICall_t m_hAPICall;
    T* m_pObj;
    void (T::*m_Func)(P*, bool);
};

class BSSystemUtility
{
public:
    virtual ~BSSystemUtility() throw();
    uint8_t pad[0xe0];
};

class __declspec(novtable) BSSteamSystemUtility : public BSSystemUtility
{
public:
    virtual ~BSSteamSystemUtility() throw();

    CCallback<BSSteamSystemUtility, GameOverlayActivated_t, false> OverlayActivatedCallback;   // 0xe8
    CCallback<BSSteamSystemUtility, DlcInstalled_t, false> DlcInstalledCallback;               // 0x108
    bool bSteamInitialized;
    CCallResult<BSSteamSystemUtility, EncryptedAppTicketResponse_t> UserAuthenticatedCallback;  // 0x130
};

// src: PC_PDB_2019 0x1414814b0
BSSteamSystemUtility::~BSSteamSystemUtility() throw()
{
}
}   // namespace ns_BSSteamSystemUtility_dtor

// @f4 0x141481540  sdk/steamworks/public/steam/steam_api.h:221
namespace ns_CCallResult_BSSteamSystemUtility_EncryptedAppTicketResponse_t_Cancel {
extern "C" __declspec(dllimport) void SteamAPI_UnregisterCallResult(void* callback, uint64_t call);

struct CallResultHolder
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

void CCallResult_BSSteamSystemUtility_EncryptedAppTicketResponse_t_Cancel(CallResultHolder* object)
{
    uint64_t callResult = object->unknown010;
    if (callResult)
    {
        SteamAPI_UnregisterCallResult(object, callResult);
        object->unknown010 = 0;
    }
}
}   // namespace ns_CCallResult_BSSteamSystemUtility_EncryptedAppTicketResponse_t_Cancel

// @f4 0x141481570  sdk/steamworks/public/steam/steam_api.h:251
// Returns the fixed value 0x4; what the value means is not known yet.
int CCallResult_GetCallbackSizeBytes()
{
    return 0x4;
}

// @f4 0x141481580  sdk/steamworks/public/steam/steam_api.h:327
// Returns the fixed value 0x4; what the value means is not known yet.
int CCallback_BSSteamSystemUtility_DlcInstalled_t_0_GetCallbackSizeBytes()
{
    return 0x4;
}

// @f4 0x141481590  sdk/steamworks/public/steam/steam_api.h:327
// Returns the fixed value 0x1; what the value means is not known yet.
int CCallback_GetCallbackSizeBytes()
{
    return 0x1;
}

// @f4 0x1414815a0  sdk/steamworks/public/steam/steam_api.h:238
namespace ns_CCallResult_BSSteamSystemUtility_EncryptedAppTicketResponse_t_Run_BSSystemUtility_Steam {

typedef void (BSSteamSystemUtility::*CallResultFunc)(void* result, bool ioFailure);

struct CCallResultView {
    void* vtable;                           // 00
    unsigned char callbackFlags;            // 08
    int callback;                           // 0c
    unsigned long long apiCall;             // 10
    BSSteamSystemUtility* object; // 18
    CallResultFunc func;          // 20
};

// src: RTTI (slot 1 of CCallResult<BSSteamSystemUtility, EncryptedAppTicketResponse_t>; Steamworks CCallResult::Run(void*))
void CCallResult_BSSteamSystemUtility_EncryptedAppTicketResponse_t_Run_BSSystemUtility_Steam(CCallResultView* call, void* pvParam)
{
    call->apiCall = 0;
    (call->object->*call->func)(pvParam, false);
}
}   // namespace ns_CCallResult_BSSteamSystemUtility_EncryptedAppTicketResponse_t_Run_BSSystemUtility_Steam

// @f4 0x1414815c0  sdk/steamworks/public/steam/steam_api.h:243
namespace ns_CCallResult_BSSteamSystemUtility_EncryptedAppTicketResponse_t_Run_bool {

typedef void (BSSteamSystemUtility::*CallResultFunc)(void* result, bool ioFailure);

struct CCallResultView {
    void* vtable;                           // 00
    unsigned char callbackFlags;            // 08
    int callback;                           // 0c
    unsigned long long apiCall;             // 10
    BSSteamSystemUtility* object; // 18
    CallResultFunc func;          // 20
};

// src: RTTI (slot 0 of CCallResult<BSSteamSystemUtility, EncryptedAppTicketResponse_t>; Steamworks CCallResult::Run(void*, bool, SteamAPICall_t))
void CCallResult_BSSteamSystemUtility_EncryptedAppTicketResponse_t_Run_bool(CCallResultView* call, void* pvParam, bool bIOFailure, unsigned long long hSteamAPICall)
{
    if (hSteamAPICall == call->apiCall) {
        call->apiCall = 0;
        (call->object->*call->func)(pvParam, bIOFailure);
    }
}
}   // namespace ns_CCallResult_BSSteamSystemUtility_EncryptedAppTicketResponse_t_Run_bool

// @f4 0x1414815e0  sdk/steamworks/public/steam/steam_api.h:319
namespace ns_CCallback_BSSteamSystemUtility_DlcInstalled_t_0_Run_BSSystemUtility_Steam {
struct Object
{
    void CCallback_BSSteamSystemUtility_DlcInstalled_t_0_Run_BSSystemUtility_Steam();

    uint8_t unk00[0x10];
    void* context; // 0x10
    void (*callback)(void* context); // 0x18
};

// Calls the callback with the context.
void Object::CCallback_BSSteamSystemUtility_DlcInstalled_t_0_Run_BSSystemUtility_Steam()
{
    callback(context);
}
}   // namespace ns_CCallback_BSSteamSystemUtility_DlcInstalled_t_0_Run_BSSystemUtility_Steam

// @f4 0x1414815f0  sdk/steamworks/public/steam/steam_api.h:323
namespace ns_CCallback_BSSteamSystemUtility_DlcInstalled_t_0_Run_bool {
struct Object
{
    void CCallback_BSSteamSystemUtility_DlcInstalled_t_0_Run_bool();

    uint8_t unk00[0x10];
    void* context; // 0x10
    void (*callback)(void* context); // 0x18
};

// Calls the callback with the context.
void Object::CCallback_BSSteamSystemUtility_DlcInstalled_t_0_Run_bool()
{
    callback(context);
}
}   // namespace ns_CCallback_BSSteamSystemUtility_DlcInstalled_t_0_Run_bool

// @f4 0x141481600  sdk/steamworks/public/steam/steam_api.h:319
namespace ns_CCallback_BSSteamSystemUtility_GameOverlayActivated_t_0_Run_BSSystemUtility_Steam {
struct Object
{
    void CCallback_BSSteamSystemUtility_GameOverlayActivated_t_0_Run_BSSystemUtility_Steam();

    uint8_t unk00[0x10];
    void* context; // 0x10
    void (*callback)(void* context); // 0x18
};

// Calls the callback with the context.
void Object::CCallback_BSSteamSystemUtility_GameOverlayActivated_t_0_Run_BSSystemUtility_Steam()
{
    callback(context);
}
}   // namespace ns_CCallback_BSSteamSystemUtility_GameOverlayActivated_t_0_Run_BSSystemUtility_Steam

// @f4 0x141481610  sdk/steamworks/public/steam/steam_api.h:323
namespace ns_CCallback_BSSteamSystemUtility_GameOverlayActivated_t_0_Run_bool {
struct Object
{
    void CCallback_BSSteamSystemUtility_GameOverlayActivated_t_0_Run_bool();

    uint8_t unk00[0x10];
    void* context; // 0x10
    void (*callback)(void* context); // 0x18
};

// Calls the callback with the context.
void Object::CCallback_BSSteamSystemUtility_GameOverlayActivated_t_0_Run_bool()
{
    callback(context);
}
}   // namespace ns_CCallback_BSSteamSystemUtility_GameOverlayActivated_t_0_Run_bool

// @f4 0x141481620  sdk/steamworks/public/steam/steam_api.h:311
extern void (*imp_SteamAPI_UnregisterCallback)(void);

void CCallback_BSSteamSystemUtility_DlcInstalled_t_0_Unregister(void)
{
    imp_SteamAPI_UnregisterCallback();
    return;
}

// @f4 0x141481630  sdk/steamworks/public/steam/steam_api.h:311
extern "C" __declspec(dllimport) void SteamAPI_UnregisterCallback(void* callback); // src: steam_api import

// Reasoned: the Steam callback's unregister call.
void CCallback_BSSteamSystemUtility_GameOverlayActivated_t_0_Unregister(void* callback)
{
    SteamAPI_UnregisterCallback(callback);
}

// @f4 0x142bfbde0
extern unsigned char CCallback_BSSteamSystemUtility_GameOverlayActivated_t_0_vftable[];
extern unsigned char CCallback_BSSteamSystemUtility_DlcInstalled_t_0_vftable[];
extern unsigned char CCallResult_BSSteamSystemUtility_EncryptedAppTicketResponse_t_vftable[];
extern unsigned char stutility[];
extern unsigned char stutility_OverlayActivatedCallback_m_nCallbackFlags;
extern unsigned char stutility_DlcInstalledCallback_m_nCallbackFlags;
extern void* stutility_at_e8;
extern void* stutility_at_108;
extern void* stutility_at_130;
extern void* stutility_UserAuthenticatedCallback_m_hAPICall;
void BSSystemUtility_dtor(void*);
extern "C" __declspec(dllimport) void __stdcall SteamAPI_UnregisterCallResult(void*, void*);
extern "C" __declspec(dllimport) void __stdcall SteamAPI_UnregisterCallback(void*);

void atexit_BSSystemUtility_QInstance_stutility()
{
    stutility_at_130 = CCallResult_BSSteamSystemUtility_EncryptedAppTicketResponse_t_vftable;
    if (stutility_UserAuthenticatedCallback_m_hAPICall != 0)
    {
        SteamAPI_UnregisterCallResult(&stutility_at_130, stutility_UserAuthenticatedCallback_m_hAPICall);
        stutility_UserAuthenticatedCallback_m_hAPICall = 0;
    }
    stutility_at_108 = CCallback_BSSteamSystemUtility_DlcInstalled_t_0_vftable;
    if ((stutility_DlcInstalledCallback_m_nCallbackFlags & 1) != 0)
    {
        SteamAPI_UnregisterCallback(&stutility_at_108);
    }
    stutility_at_e8 = CCallback_BSSteamSystemUtility_GameOverlayActivated_t_0_vftable;
    if ((stutility_OverlayActivatedCallback_m_nCallbackFlags & 1) != 0)
    {
        SteamAPI_UnregisterCallback(&stutility_at_e8);
    }
    BSSystemUtility_dtor(stutility);
}
