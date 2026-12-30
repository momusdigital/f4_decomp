// Functions of bnet/Network/PlatformNetworkHandler in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <atomic>
#include <vector>

// @f4 0x1425f17e0
struct NetConfig {
    char pad[0x1cc];
    unsigned short wsaVersion;
};

struct WsaData {
    unsigned short wVersion;
    unsigned short wHighVersion;
    unsigned short iMaxSockets;
    unsigned short iMaxUdpDg;
    char* lpVendorInfo;
    char szDescription[257];
    char szSystemStatus[129];
};

struct FixedString {
    char dynamicBuffer;
    unsigned __int64 length;
    char buffer[256];
};

struct BNetErrorResult {
    unsigned __int64 error;
    FixedString message;
};

extern "C" __declspec(dllimport) int WSAStartup(unsigned short wVersionRequested, WsaData* lpWSAData);
extern "C" unsigned __int64 bnet_WindowsToSDKError_GetWSAError(int errorCode);
extern "C" unsigned __int64 bnet_impl_StringUtil_CodePointLength_char(const char* text);
extern "C" void bnet_impl_detail_FixedString_Append_char_256_0_uint64(FixedString* string, const char* text, unsigned __int64 length);
extern "C" void bnet_OnInternalError_operator_call(void* callback, BNetErrorResult* error);
extern "C" const char str_Could_not_start_WSA[];

// Platform network handler constructor: starts WSA and reports a startup failure.
// src: PDB 1.10.155
bool* bnet_Network_PlatformNetworkHandler_ctor(bool* result, NetConfig* config, void* unused, void* onInternalError)
{
    *result = false;
    unsigned short version = config->wsaVersion;
    if (version != 0) {
        WsaData wsaData;
        int status = WSAStartup(version, &wsaData);
        if (status != 0) {
            BNetErrorResult error;
            error.error = bnet_WindowsToSDKError_GetWSAError(status);
            error.message.length = 0;
            error.message.buffer[0] = 0;
            unsigned __int64 length = bnet_impl_StringUtil_CodePointLength_char(str_Could_not_start_WSA);
            bnet_impl_detail_FixedString_Append_char_256_0_uint64(&error.message, str_Could_not_start_WSA, length);
            bnet_OnInternalError_operator_call(onInternalError, &error);
        } else {
            *result = true;
        }
    }
    return result;
}
