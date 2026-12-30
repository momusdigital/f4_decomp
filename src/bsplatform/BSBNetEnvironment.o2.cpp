// Functions of bsplatform/BSBNetEnvironment in the original source (src: PDB 1.10.155).
#define _VARIADIC_MAX 10
#include "f4_common.h"
#include <stdint.h>
#include "Setting.h"
#include <string.h>
#include <functional>
#include <utility>
#include <chrono>
#include <type_traits>
#include "MemoryManager.h"

// @f4 0x1425b2070  bsplatform/BSBNetEnvironment.cpp:337
namespace ns_BSPlatform_BSBNetEnvironment_SetToTesting {
extern "C" void BSStringT_char_1_DynamicMemoryManagementPol_Set(void* self, void* str, bool flag);
extern "C" void* szTestingClientKey;
extern "C" void* szTestingEditorKey;
extern "C" void* szTestingOAuthId;
extern "C" void* szTestingLoggingKey;
extern "C" void* szTestingAccountsURL;
extern "C" void* szTestingModsURL;
extern "C" uint8_t bTestingEnableLogging;
extern "C" uint8_t bTestingEnableEventLogging;
extern "C" uint32_t iTestingMinHttpResonseStatusToLog;
extern "C" uint8_t bTestingIsLiveEventLogging;

struct BSBNetEnvironment {
    uint32_t unk00;
    uint32_t unk04;
    uint8_t unk08[0x10];
    uint8_t unk18[0x10];
    uint32_t unk28;
    uint32_t unk2c;
    uint8_t unk30[0x10];
    uint32_t unk40;
    uint8_t unk44;
    uint8_t unk45[0x3];
    uint32_t unk48;
    uint8_t unk4c;
    uint8_t unk4d;
    uint8_t unk4e[0x2];
    uint8_t unk50[0x10];
    uint8_t unk60[0x10];
};

extern "C" void BSPlatform_BSBNetEnvironment_SetToTesting(BSBNetEnvironment* self, bool abEditor)
{
    self->unk00 = 2;
    void* str = szTestingClientKey;
    if (abEditor) {
        str = szTestingEditorKey;
    }
    BSStringT_char_1_DynamicMemoryManagementPol_Set(&self->unk08, str, false);
    BSStringT_char_1_DynamicMemoryManagementPol_Set(&self->unk18, szTestingOAuthId, false);
    self->unk28 = 5;
    self->unk2c = 8;
    BSStringT_char_1_DynamicMemoryManagementPol_Set(&self->unk30, szTestingLoggingKey, false);
    self->unk40 = 0x61;
    self->unk44 = bTestingEnableLogging;
    self->unk48 = iTestingMinHttpResonseStatusToLog;
    self->unk4c = bTestingEnableEventLogging;
    self->unk4d = bTestingIsLiveEventLogging;
    BSStringT_char_1_DynamicMemoryManagementPol_Set(&self->unk50, szTestingAccountsURL, false);
    BSStringT_char_1_DynamicMemoryManagementPol_Set(&self->unk60, szTestingModsURL, false);
}
}   // namespace ns_BSPlatform_BSBNetEnvironment_SetToTesting

// @f4 0x1425b2140  bsplatform/BSBNetEnvironment.cpp:363
uint64_t BSStringT_char_1_DynamicMemoryManagementPol_Set(uint64_t, uint64_t, uint32_t);

extern uint64_t szIntegrationClientKey;
extern uint64_t szIntegrationEditorKey;
extern uint64_t szIntegrationOAuthId;
extern uint64_t szIntegrationLoggingKey;
extern uint8_t bIntegrationEnableLogging;
extern uint32_t iIntegrationMinHttpResonseStatusToLog;
extern uint8_t bIntegrationEnableEventLogging;
extern uint8_t bIntegrationIsLiveEventLogging;
extern uint64_t szIntegrationAccountsURL;
extern uint64_t szIntegrationModsURL;

uint64_t BSPlatform_BSBNetEnvironment_SetToIntegration(uint64_t self, uint64_t abEditor)
{
    *reinterpret_cast<uint32_t*>(self) = 3;
    const uint64_t value2 = szIntegrationClientKey;
    const uint64_t value3 = szIntegrationEditorKey;
    BSStringT_char_1_DynamicMemoryManagementPol_Set((self + 8), (static_cast<uint8_t>(abEditor) != 0) ? value3 : value2, 0);
    const uint64_t value5 = szIntegrationOAuthId;
    BSStringT_char_1_DynamicMemoryManagementPol_Set(self + 0x18, value5, 0);
    *reinterpret_cast<uint32_t*>(self + 0x28) = 5;
    *reinterpret_cast<uint32_t*>(self + 0x2c) = 8;
    const uint64_t value9 = szIntegrationLoggingKey;
    BSStringT_char_1_DynamicMemoryManagementPol_Set(self + 0x30, value9, 0);
    *reinterpret_cast<uint32_t*>(self + 0x40) = 0x46;
    const uint8_t value12 = bIntegrationEnableLogging;
    *reinterpret_cast<uint8_t*>(self + 0x44) = static_cast<uint8_t>(static_cast<uint32_t>(value12));
    const uint32_t value14 = iIntegrationMinHttpResonseStatusToLog;
    *reinterpret_cast<uint32_t*>(self + 0x48) = value14;
    const uint8_t value16 = bIntegrationEnableEventLogging;
    *reinterpret_cast<uint8_t*>(self + 0x4c) = static_cast<uint8_t>(static_cast<uint32_t>(value16));
    const uint8_t value18 = bIntegrationIsLiveEventLogging;
    *reinterpret_cast<uint8_t*>(self + 0x4d) = static_cast<uint8_t>(static_cast<uint32_t>(value18));
    const uint64_t value20 = szIntegrationAccountsURL;
    BSStringT_char_1_DynamicMemoryManagementPol_Set(self + 0x50, value20, 0);
    const uint64_t value22 = szIntegrationModsURL;
    return BSStringT_char_1_DynamicMemoryManagementPol_Set(self + 0x60, value22, 0);
}

// @f4 0x1425b2210  bsplatform/BSBNetEnvironment.cpp:389
uint64_t BSStringT_char_1_DynamicMemoryManagementPol_Set(uint64_t, uint64_t, uint32_t);

extern uint64_t szStagingClientKey;
extern uint64_t szStagingEditorKey;
extern uint64_t szStagingOAuthId;
extern uint64_t szStagingLoggingKey;
extern uint8_t bStagingEnableLogging;
extern uint32_t iStagingMinHttpResonseStatusToLog;
extern uint8_t bStagingEnableEventLogging;
extern uint8_t bStagingIsLiveEventLogging;
extern uint64_t szStagingAccountsURL;
extern uint64_t szStagingModsURL;

uint64_t BSPlatform_BSBNetEnvironment_SetToStaging(uint64_t self, uint8_t abEditor)
{
    *reinterpret_cast<uint32_t*>(self) = 5;
    const uint64_t value2 = szStagingClientKey;
    const uint64_t value3 = szStagingEditorKey;
    BSStringT_char_1_DynamicMemoryManagementPol_Set((self + 8), (static_cast<uint8_t>(static_cast<uint32_t>(abEditor)) != 0) ? value3 : value2, 0);
    const uint64_t value5 = szStagingOAuthId;
    BSStringT_char_1_DynamicMemoryManagementPol_Set(self + 0x18, value5, 0);
    *reinterpret_cast<uint32_t*>(self + 0x28) = 5;
    *reinterpret_cast<uint32_t*>(self + 0x2c) = 8;
    const uint64_t value9 = szStagingLoggingKey;
    BSStringT_char_1_DynamicMemoryManagementPol_Set(self + 0x30, value9, 0);
    *reinterpret_cast<uint32_t*>(self + 0x40) = 0x46;
    const uint8_t value12 = bStagingEnableLogging;
    *reinterpret_cast<uint8_t*>(self + 0x44) = static_cast<uint8_t>(static_cast<uint32_t>(value12));
    const uint32_t value14 = iStagingMinHttpResonseStatusToLog;
    *reinterpret_cast<uint32_t*>(self + 0x48) = value14;
    const uint8_t value16 = bStagingEnableEventLogging;
    *reinterpret_cast<uint8_t*>(self + 0x4c) = static_cast<uint8_t>(static_cast<uint32_t>(value16));
    const uint8_t value18 = bStagingIsLiveEventLogging;
    *reinterpret_cast<uint8_t*>(self + 0x4d) = static_cast<uint8_t>(static_cast<uint32_t>(value18));
    const uint64_t value20 = szStagingAccountsURL;
    BSStringT_char_1_DynamicMemoryManagementPol_Set(self + 0x50, value20, 0);
    const uint64_t value22 = szStagingModsURL;
    return BSStringT_char_1_DynamicMemoryManagementPol_Set(self + 0x60, value22, 0);
}

// @f4 0x1425b22e0  bsplatform/BSBNetEnvironment.cpp:415
uint64_t BSStringT_char_1_DynamicMemoryManagementPol_Set(uint64_t, uint64_t, uint32_t);

extern uint64_t szCertificationClientKey;
extern uint64_t szCertificationEditorKey;
extern uint64_t szCertificationOAuthId;
extern uint64_t szCertificationLoggingKey;
extern uint8_t bCertificationEnableLogging;
extern uint32_t iCertificationMinHttpResonseStatusToLog;
extern uint8_t bCertificationEnableEventLogging;
extern uint8_t bCertificationIsLiveEventLogging;
extern uint64_t szCertificationAccountsURL;
extern uint64_t szCertificationModsURL;

uint64_t BSPlatform_BSBNetEnvironment_SetToCertification(uint64_t self, uint8_t abEditor)
{
    *reinterpret_cast<uint32_t*>(self) = 6;
    const uint64_t value2 = szCertificationClientKey;
    const uint64_t value3 = szCertificationEditorKey;
    BSStringT_char_1_DynamicMemoryManagementPol_Set((self + 8), (static_cast<uint8_t>(static_cast<uint32_t>(abEditor)) != 0) ? value3 : value2, 0);
    const uint64_t value5 = szCertificationOAuthId;
    BSStringT_char_1_DynamicMemoryManagementPol_Set(self + 0x18, value5, 0);
    *reinterpret_cast<uint32_t*>(self + 0x28) = 4;
    *reinterpret_cast<uint32_t*>(self + 0x2c) = 6;
    const uint64_t value9 = szCertificationLoggingKey;
    BSStringT_char_1_DynamicMemoryManagementPol_Set(self + 0x30, value9, 0);
    *reinterpret_cast<uint32_t*>(self + 0x40) = 0x49;
    const uint8_t value12 = bCertificationEnableLogging;
    *reinterpret_cast<uint8_t*>(self + 0x44) = static_cast<uint8_t>(static_cast<uint32_t>(value12));
    const uint32_t value14 = iCertificationMinHttpResonseStatusToLog;
    *reinterpret_cast<uint32_t*>(self + 0x48) = value14;
    const uint8_t value16 = bCertificationEnableEventLogging;
    *reinterpret_cast<uint8_t*>(self + 0x4c) = static_cast<uint8_t>(static_cast<uint32_t>(value16));
    const uint8_t value18 = bCertificationIsLiveEventLogging;
    *reinterpret_cast<uint8_t*>(self + 0x4d) = static_cast<uint8_t>(static_cast<uint32_t>(value18));
    const uint64_t value20 = szCertificationAccountsURL;
    BSStringT_char_1_DynamicMemoryManagementPol_Set(self + 0x50, value20, 0);
    const uint64_t value22 = szCertificationModsURL;
    return BSStringT_char_1_DynamicMemoryManagementPol_Set(self + 0x60, value22, 0);
}

// @f4 0x1425b23b0  bsplatform/BSBNetEnvironment.cpp:441
uint64_t BSStringT_char_1_DynamicMemoryManagementPol_Set(uint64_t, uint64_t, uint32_t);

extern uint64_t szProductionClientKey;
extern uint64_t szProductionEditorKey;
extern uint64_t szProductionOAuthId;
extern uint64_t szProductionLoggingKey;
extern uint8_t bProductionEnableLogging;
extern uint32_t iProductionMinHttpResonseStatusToLog;
extern uint8_t bProductionEnableEventLogging;
extern uint8_t bProductionIsLiveEventLogging;
extern uint64_t szProductionAccountsURL;
extern uint64_t szProductionModsURL;

uint64_t BSPlatform_BSBNetEnvironment_SetToProduction(uint64_t self, uint64_t abEditor)
{
    *reinterpret_cast<uint32_t*>(self) = 7;
    const uint64_t value2 = szProductionClientKey;
    const uint64_t value3 = szProductionEditorKey;
    BSStringT_char_1_DynamicMemoryManagementPol_Set((self + 8), (static_cast<uint8_t>(abEditor) != 0) ? value3 : value2, 0);
    const uint64_t value5 = szProductionOAuthId;
    BSStringT_char_1_DynamicMemoryManagementPol_Set(self + 0x18, value5, 0);
    *reinterpret_cast<uint32_t*>(self + 0x28) = 4;
    *reinterpret_cast<uint32_t*>(self + 0x2c) = 6;
    const uint64_t value9 = szProductionLoggingKey;
    BSStringT_char_1_DynamicMemoryManagementPol_Set(self + 0x30, value9, 0);
    *reinterpret_cast<uint32_t*>(self + 0x40) = 0x4c;
    const uint8_t value12 = bProductionEnableLogging;
    *reinterpret_cast<uint8_t*>(self + 0x44) = static_cast<uint8_t>(static_cast<uint32_t>(value12));
    const uint32_t value14 = iProductionMinHttpResonseStatusToLog;
    *reinterpret_cast<uint32_t*>(self + 0x48) = value14;
    const uint8_t value16 = bProductionEnableEventLogging;
    *reinterpret_cast<uint8_t*>(self + 0x4c) = static_cast<uint8_t>(static_cast<uint32_t>(value16));
    const uint8_t value18 = bProductionIsLiveEventLogging;
    *reinterpret_cast<uint8_t*>(self + 0x4d) = static_cast<uint8_t>(static_cast<uint32_t>(value18));
    const uint64_t value20 = szProductionAccountsURL;
    BSStringT_char_1_DynamicMemoryManagementPol_Set(self + 0x50, value20, 0);
    const uint64_t value22 = szProductionModsURL;
    return BSStringT_char_1_DynamicMemoryManagementPol_Set(self + 0x60, value22, 0);
}

// @f4 0x1425b2480  bsplatform/BSBNetEnvironment.cpp:466
extern const char str_empty[];
extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(char* apInstanceBuffer, unsigned int* apuiInitFence);
extern void MemoryManager_Deallocate(MemoryManager* self, void* apMem, bool abAlignmentRequired);

template<class T, int N>
class DynamicMemoryManagementPol {
protected:
    size_t Allocate(size_t count, T*& buffer) {
        if (count > static_cast<size_t>(N))
            count = static_cast<size_t>(N);
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        buffer = static_cast<T*>(reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer)->Allocate(count * sizeof(T), 0, false));
        return buffer ? count : 0;
    }
    void Deallocate(T*& buffer) {
        T* allocation = buffer;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer), allocation, false);
        buffer = 0;
    }
};

template<class T, int N, template<class, int> class Policy>
class BSStringT : public Policy<T, N> {
public:
    T* pString;
    unsigned short sLen;
    unsigned short sMaxLen;

    bool Set(const T* apString, unsigned __int64 auiMaxLen = 0) {
        size_t length = apString ? strlen(apString) : 0;
        size_t required = (auiMaxLen ? auiMaxLen : length) + 1;
        T* old = pString;
        if (required > sMaxLen) {
            size_t capacity = this->Allocate(required, pString);
            sMaxLen = static_cast<unsigned short>(capacity > 65535 ? 65535 : capacity);
            if (required > sMaxLen)
                required = sMaxLen;
        }
        if (required <= length)
            length = required - 1;
        if (pString) {
            if (apString && sMaxLen) {
                size_t bound = length > sMaxLen ? sMaxLen : length;
                if (apString + length > pString && pString + bound > apString)
                    memmove_s(pString, bound, apString, length);
                else
                    memcpy_s(pString, bound, apString, length);
                pString[length] = 0;
                sLen = static_cast<unsigned short>(length > 65535 ? 65535 : length);
            } else {
                if (!apString) {
                    if (required)
                        *pString = 0;
                    else {
                        pString = 0;
                        sMaxLen = 0;
                    }
                }
                sLen = 0;
            }
            if (old && old != pString)
                this->Deallocate(old);
        }
        return length != 0;
    }

    explicit BSStringT(const T* text) : pString(0), sLen(0), sMaxLen(0) {
        Set(text);
    }

    ~BSStringT() {
        if (pString)
            this->Deallocate(pString);
    }

    BSStringT& operator=(const BSStringT& rhs) {
        Set(rhs.c_str());
        return *this;
    }
    const T* c_str() const { return pString ? pString : str_empty; }
};

typedef BSStringT<char, -1, DynamicMemoryManagementPol> BSString;

extern SettingT<INISettingCollection> sBethesdaBeamKey, sBethesdaOAuthId, iBethesdaEntitlementsProductId, iBethesdaMotdProductId;
extern SettingT<INISettingCollection> sBethesdaLoggingKey, iBethesdaLoggingProductId, iEnableLogging, iMinHttpResonseStatusToLog_2;
extern SettingT<INISettingCollection> iEnableEventLogging, iIsLiveEventLogging, sAccountsURL_2, sModsURL_2;

namespace BSPlatform {
enum EnvironmentType : int;
class BSBNetEnvironment {
    EnvironmentType eEnvironment;
    BSString sBeamKey;
    BSString sOAuthId;
    int iEntitlementsProductId;
    int iMotdProductId;
    BSString sLoggingKey;
    int iLoggingProductId;
    bool bEnableLogging;
    int iMinHttpResonseStatusToLog;
    bool bEnableEventLogging;
    bool bIsLiveEventLogging;
    BSString sAccountsURL;
    BSString sModsURL;

    void ApplyINIOverrides();
};

// src: PC_PDB_2019 0x1425b2480
void BSBNetEnvironment::ApplyINIOverrides() {
    BSString sbethesdaBeamKey(sBethesdaBeamKey.uValue.str);
    if (sbethesdaBeamKey.sLen)
        sBeamKey = sbethesdaBeamKey;

    BSString sbethesdaOAuthId(sBethesdaOAuthId.uValue.str);
    if (sbethesdaOAuthId.sLen)
        sOAuthId = sbethesdaOAuthId;

    if (iBethesdaEntitlementsProductId.uValue.i > 0)
        iEntitlementsProductId = iBethesdaEntitlementsProductId.uValue.i;
    if (iBethesdaMotdProductId.uValue.i > 0)
        iMotdProductId = iBethesdaMotdProductId.uValue.i;

    BSString sbethesdaLoggingKey(sBethesdaLoggingKey.uValue.str);
    if (sbethesdaLoggingKey.sLen)
        sLoggingKey = sbethesdaLoggingKey;

    if (iBethesdaLoggingProductId.uValue.i > 0)
        iLoggingProductId = iBethesdaLoggingProductId.uValue.i;
    if (iEnableLogging.uValue.i >= 0)
        bEnableLogging = iEnableLogging.uValue.i != 0;
    if (iMinHttpResonseStatusToLog_2.uValue.i != 0)
        iMinHttpResonseStatusToLog = iMinHttpResonseStatusToLog_2.uValue.i;
    if (iEnableEventLogging.uValue.i >= 0)
        bEnableEventLogging = iEnableEventLogging.uValue.i != 0;
    if (iIsLiveEventLogging.uValue.i >= 0)
        bIsLiveEventLogging = iIsLiveEventLogging.uValue.i != 0;

    BSString saccountsURL(sAccountsURL_2.uValue.str);
    if (saccountsURL.sLen)
        sAccountsURL = saccountsURL;

    BSString smodsURL(sModsURL_2.uValue.str);
    if (smodsURL.sLen)
        sModsURL = smodsURL;
}
}
