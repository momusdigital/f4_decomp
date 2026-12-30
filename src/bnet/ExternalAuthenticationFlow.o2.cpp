// Functions of bnet/ExternalAuthenticationFlow in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <memory>
#include <new>
#include <stdint.h>
#include "BSSpinLock.h"
#include "BSTArray.h"

// @f4 0x1426598a0
namespace ns_bnet_ExternalAuthenticationFlow_dtor {
// src: RTTI (bnet::ExternalAuthenticationFlow : bnet::AuthenticationFlow, member bnet::ExternalAuthInfo)

void bnet_AuthenticationFlow_dtor(void* apFlow);   // bnet::AuthenticationFlow::~AuthenticationFlow

namespace bnet
{
    // src: bnet allocator free hook (the one every bnet container releases through)
    extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* apMemory);

    // src: RTTI (bnet::_impl::_detail::FixedString<char,...>, reduced to its heap part)
    struct FixedString
    {
        ~FixedString()
        {
            if (_Myfirst)
            {
                bnet_impl_detail_ToValue_ctor_helper(_Myfirst);
                _Myfirst = 0;
                _Mylast = 0;
                _Myend = 0;
            }
        }

        char* _Myfirst;   // 00
        char* _Mylast;    // 08
        char* _Myend;     // 10
    };

    // src: RTTI
    struct ExternalAuthInfo
    {
        virtual ~ExternalAuthInfo() {}

        int iType;             // 08
        FixedString kToken;    // 10
    };

    // src: RTTI (AuthenticationFlow, reduced to its size; its dtor is not bound yet)
    class AuthenticationFlow
    {
    public:
        ~AuthenticationFlow() { bnet_AuthenticationFlow_dtor(this); }

        char m_body[0x180];
    };

    // src: RTTI
    class ExternalAuthenticationFlow : public AuthenticationFlow
    {
    public:
        ~ExternalAuthenticationFlow();

        ExternalAuthInfo kAuthInfo;   // 180
    };

    // src: RTTI 0x1426598a0
    ExternalAuthenticationFlow::~ExternalAuthenticationFlow()
    {
    }
}
}   // namespace ns_bnet_ExternalAuthenticationFlow_dtor

// @f4 0x14265a070
namespace ns_bnet_ExternalAuthenticationFlow_OnVCCSFulfillmentFirstPartyUpdated {
namespace bnet {

class HttpResponseInfo;

class RequestOutcome
{
public:
    void bnet_AuthenticationFlow_AssignSystem_Status(int failed, uint64_t error, const HttpResponseInfo& response);
};

struct FlowContext
{
    uint64_t unk000, unk008, unk010, unk018, unk020, unk028, unk030, unk038;
    uint64_t unk040, unk048, unk050, unk058, unk060, unk068, unk070, unk078;
    uint64_t unk080, unk088, unk090, unk098, unk0a0, unk0a8, unk0b0, unk0b8;
    uint64_t unk0c0, unk0c8, unk0d0, unk0d8, unk0e0, unk0e8, unk0f0, unk0f8;
    uint64_t unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178;
    uint64_t unk180, unk188, unk190, unk198, unk1a0, unk1a8, unk1b0, unk1b8;
    uint64_t unk1c0, unk1c8, unk1d0, unk1d8, unk1e0, unk1e8, unk1f0, unk1f8;
    uint64_t unk200, unk208, unk210, unk218, unk220, unk228, unk230, unk238;
    uint64_t unk240, unk248, unk250, unk258, unk260, unk268, unk270, unk278;
    uint64_t unk280, unk288, unk290, unk298, unk2a0, unk2a8, unk2b0, unk2b8;
    uint64_t unk2c0, unk2c8, unk2d0, unk2d8, unk2e0, unk2e8, unk2f0, unk2f8;
    uint64_t unk300, unk308, unk310, unk318, unk320, unk328, unk330, unk338;
    uint64_t unk340, unk348, unk350, unk358, unk360, unk368, unk370, unk378;
    uint64_t unk380, unk388, unk390, unk398, unk3a0, unk3a8, unk3b0, unk3b8;
    uint64_t unk3c0, unk3c8, unk3d0, unk3d8, unk3e0, unk3e8, unk3f0, unk3f8;
    uint64_t unk400, unk408, unk410, unk418, unk420, unk428, unk430, unk438;
    uint64_t unk440, unk448, unk450, unk458, unk460, unk468, unk470, unk478;
    uint64_t unk480, unk488, unk490, unk498, unk4a0, unk4a8, unk4b0, unk4b8;
    uint64_t unk4c0, unk4c8, unk4d0, unk4d8, unk4e0, unk4e8, unk4f0, unk4f8;
    uint64_t unk500, unk508, unk510, unk518, unk520, unk528, unk530, unk538;
    uint64_t unk540, unk548, unk550, unk558, unk560, unk568, unk570, unk578;
    uint64_t unk580, unk588, unk590, unk598, unk5a0, unk5a8, unk5b0, unk5b8;
    uint64_t unk5c0, unk5c8, unk5d0, unk5d8, unk5e0, unk5e8, unk5f0, unk5f8;
    uint64_t unk600, unk608, unk610, unk618, unk620, unk628, unk630, unk638;
    uint64_t unk640, unk648, unk650, unk658, unk660, unk668, unk670, unk678;
    uint64_t unk680, unk688, unk690, unk698, unk6a0, unk6a8, unk6b0, unk6b8;
    uint64_t unk6c0, unk6c8, unk6d0, unk6d8, unk6e0, unk6e8, unk6f0, unk6f8;
    uint64_t unk700, unk708, unk710, unk718, unk720, unk728, unk730, unk738;
    uint64_t unk740, unk748, unk750, unk758, unk760, unk768, unk770, unk778;
    uint64_t unk780, unk788, unk790, unk798, unk7a0, unk7a8, unk7b0, unk7b8;
    uint64_t unk7c0, unk7c8, unk7d0, unk7d8, unk7e0, unk7e8, unk7f0, unk7f8;
    uint64_t unk800, unk808, unk810, unk818, unk820, unk828, unk830, unk838;
    uint64_t unk840, unk848, unk850, unk858, unk860, unk868, unk870, unk878;
    uint64_t unk880, unk888, unk890, unk898, unk8a0, unk8a8, unk8b0, unk8b8;
    uint64_t unk8c0, unk8c8, unk8d0, unk8d8, unk8e0, unk8e8, unk8f0, unk8f8;
    uint64_t unk900, unk908, unk910, unk918, unk920, unk928, unk930, unk938;
    uint64_t unk940, unk948, unk950, unk958, unk960, unk968, unk970, unk978;
    uint64_t unk980, unk988;
    RequestOutcome outcome;         // 0x990
};

class AuthenticationFlow
{
public:
    void bnet_ExternalAuthenticationFlow_OnVCCSFulfillmentFirstPartyUpdated(uint64_t requestId, void* requestResult, uint64_t error, const HttpResponseInfo& response);

private:
    uint64_t unk000, unk008, unk010, unk018, unk020, unk028, unk030, unk038;
    uint64_t unk040, unk048, unk050, unk058, unk060, unk068, unk070, unk078;
    uint64_t unk080, unk088, unk090, unk098, unk0a0, unk0a8, unk0b0, unk0b8;
    uint64_t unk0c0, unk0c8, unk0d0, unk0d8, unk0e0, unk0e8, unk0f0, unk0f8;
    uint64_t unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140;
    FlowContext* context;       // 0x148
};

// Completion of the entitlement update that the flow sends before it goes on: notes the outcome in the context.
void AuthenticationFlow::bnet_ExternalAuthenticationFlow_OnVCCSFulfillmentFirstPartyUpdated(uint64_t, void*, uint64_t error, const HttpResponseInfo& response)
{
    if (context)
        context->outcome.bnet_AuthenticationFlow_AssignSystem_Status(error != 0, error, response);
}

}
}   // namespace ns_bnet_ExternalAuthenticationFlow_OnVCCSFulfillmentFirstPartyUpdated
