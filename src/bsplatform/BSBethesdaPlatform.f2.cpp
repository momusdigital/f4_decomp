// Functions of bsplatform/BSBethesdaPlatform in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <map>
#include <windows.h>
#include "shared/DynamicMemoryManagementPol.h"

// @f4 0x142576940  bsplatform/BSBethesdaPlatform.cpp:3625
extern float real_42c80000;


class BSCriticalSection
{
public:
    void Enter() { EnterCriticalSection(&kSection); }   // guessed name
    void Leave() { LeaveCriticalSection(&kSection); }   // 0x1404e6a30 where not inlined

    CRITICAL_SECTION kSection;
};

// The default lock policy applied to a critical section.
template <>
struct BSAutoLockDefaultPolicy<BSCriticalSection> {
    static void Lock(BSCriticalSection& lock) { lock.Enter(); }
    static void Unlock(BSCriticalSection& lock) { lock.Leave(); }
};


template <class T, int N, class MemoryPolicy>
class BSStringT
{
public:
    T* pString;
    unsigned int uiLength;   // meaning unknown
    unsigned int uiCapacity; // meaning unknown
};

namespace BSPlatform {
struct BSAsyncRequestProgress;
}
float bnet_AsyncOperationProxy_GetProgress(BSPlatform::BSAsyncRequestProgress* apProgress);

namespace BSPlatform {

struct BSAsyncRequestProgress
{
    unsigned __int64 uiUnknown00;   // meaning unknown
};

class BSAsyncRequestBase
{
public:
    virtual ~BSAsyncRequestBase();

    BSAsyncRequestProgress kProgress;   // guessed name: argument of bnet_AsyncOperationProxy_GetProgress
};

class BSBNetAccountManager;
class BSModsManager;
class BSCreationClubManager;
class BSCoreServicesManager;

class BSTerminatedCallback
{
public:
    virtual void UnknownVirtual0();
};

enum EnvironmentType { ENV_UNKNOWN };

class BSBNetEnvironment
{
public:
    EnvironmentType eEnvironment;
    BSStringT<char, -1, DynamicMemoryManagementPol> sBeamKey;
    BSStringT<char, -1, DynamicMemoryManagementPol> sOAuthId;
    int iEntitlementsProductId;
    int iMotdProductId;
    BSStringT<char, -1, DynamicMemoryManagementPol> sLoggingKey;
    int iLoggingProductId;
    bool bEnableLogging;
    int iMinHttpResonseStatusToLog;
    bool bEnableEventLogging;
    bool bIsLiveEventLogging;
    BSStringT<char, -1, DynamicMemoryManagementPol> sAccountsURL;
    BSStringT<char, -1, DynamicMemoryManagementPol> sModsURL;
};

// Layout not known: 136 bytes, meaning unknown.
class BSBizIntEventManager
{
public:
    unsigned __int64 uiUnknown00;
    unsigned __int64 uiUnknown08;
    unsigned __int64 uiUnknown10;
    unsigned __int64 uiUnknown18;
    unsigned __int64 uiUnknown20;
    unsigned __int64 uiUnknown28;
    unsigned __int64 uiUnknown30;
    unsigned __int64 uiUnknown38;
    unsigned __int64 uiUnknown40;
    unsigned __int64 uiUnknown48;
    unsigned __int64 uiUnknown50;
    unsigned __int64 uiUnknown58;
    unsigned __int64 uiUnknown60;
    unsigned __int64 uiUnknown68;
    unsigned __int64 uiUnknown70;
    unsigned __int64 uiUnknown78;
    unsigned __int64 uiUnknown80;
};


class BSBethesdaPlatform;
extern BSBethesdaPlatform* BSTSingletonSDMBase_pinstanceS_BSPlatform;   // pinstanceS

struct BSTSingletonSDMOpStaticBuffer {};

template <class T, class Policy>
class BSTSingletonSDM
{
public:
    ~BSTSingletonSDM() { BSTSingletonSDMBase_pinstanceS_BSPlatform = 0; }

    unsigned char ucUnknown00;   // meaning unknown: base occupies one byte at offset 8
};

class BSBethesdaPlatform : public BSTSingletonSDM<BSBethesdaPlatform, BSTSingletonSDMOpStaticBuffer>
{
public:
    virtual void UnknownVirtual0();
    float GetRequestProgress(unsigned __int64 auiRequestId) const;

    bool bEnablePlatform;
    bool bInitialized;
    bool bEditor;
    BSBNetEnvironment Environment;
    BSStringT<char, -1, DynamicMemoryManagementPol> sCountryCode;
    BSStringT<char, -1, DynamicMemoryManagementPol> sLanguageCode;
    BSBNetAccountManager* pAccountManager;
    BSModsManager* pModsManager;
    BSCreationClubManager* pCreationClubManager;
    BSCoreServicesManager* pCoreServicesManager;
    BSBizIntEventManager BizIntEventManager;
    std::map<unsigned __int64, BSAsyncRequestBase*> AsyncRequests;
    BSCriticalSection AsyncRequestsCS;
    BSTerminatedCallback* pTerminatedCallback;
};

// src: PC_PDB_2019 0x142576940
float BSBethesdaPlatform::GetRequestProgress(unsigned __int64 auiRequestId) const
{
    float fProgress = 0.0f;

    if (bEnablePlatform) {
        BSAutoLock<BSCriticalSection> lock(const_cast<BSCriticalSection&>(AsyncRequestsCS));
        std::map<unsigned __int64, BSAsyncRequestBase*>::const_iterator it = AsyncRequests.find(auiRequestId);
        if (it != AsyncRequests.end() && it->second) {
            fProgress = bnet_AsyncOperationProxy_GetProgress(&it->second->kProgress) * real_42c80000;
            if (fProgress > real_42c80000)
                fProgress = real_42c80000;
            else if (fProgress < 0.0f)
                fProgress = 0.0f;
        }
    }
    return fProgress;
}

}
