// Functions of bnet/WindowsToSDKError in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdio.h>
#include <stdarg.h>
#include <intrin.h>
#include <atomic>
#include <stdint.h>
#include <cassert>
#include <windows.h>
#include <vector>
#include <assert.h>
#include <string.h>
#include <stddef.h>

// @f4 0x142642c50
namespace ns_bnet_WindowsToSDKError_GetError {
uint64_t bnet_WindowsToSDKError_GetError(unsigned error) {
    uint64_t result = uint64_t(1) << 48;
    switch (error) {
    case 0: result = 0; break;
    case 18: result = (uint64_t(26) << 48) | 3; break;
    case 8: result = (uint64_t(26) << 48) | 0; break;
    case 6: result = (uint64_t(26) << 48) | 2; break;
    case 50: result = (uint64_t(26) << 48) | 5; break;
    case 259: result = (uint64_t(26) << 48) | 4; break;
    case 122: result = (uint64_t(26) << 48) | 1; break;
    case 87: result = (uint64_t(26) << 48) | 6; break;
    case 12001: result = (uint64_t(27) << 48) | 0; break;
    case 12005: result = (uint64_t(3) << 48) | 0; break;
    case 12006: result = (uint64_t(3) << 48) | 1; break;
    case 12029: result = (uint64_t(3) << 48) | 5; break;
    case 12002: result = (uint64_t(3) << 48) | 6; break;
    case 12007: result = (uint64_t(3) << 48) | 7; break;
    case 12017: result = (uint64_t(3) << 48) | 8; break;
    case 12004: result = (uint64_t(27) << 48) | 1; break;
    case 12009: result = (uint64_t(27) << 48) | 2; break;
    case 12011: result = (uint64_t(27) << 48) | 3; break;
    case 12012: result = (uint64_t(27) << 48) | 4; break;
    case 12015: result = (uint64_t(27) << 48) | 5; break;
    case 12018: result = (uint64_t(27) << 48) | 6; break;
    case 12019: result = (uint64_t(27) << 48) | 7; break;
    case 12030: result = (uint64_t(27) << 48) | 8; break;
    case 12032: result = (uint64_t(27) << 48) | 9; break;
    case 12044: result = (uint64_t(27) << 48) | 10; break;
    case 12100: result = (uint64_t(27) << 48) | 11; break;
    case 12101: result = (uint64_t(27) << 48) | 12; break;
    case 12102: result = (uint64_t(27) << 48) | 13; break;
    case 12103: result = (uint64_t(27) << 48) | 14; break;
    case 12150: result = (uint64_t(27) << 48) | 15; break;
    case 12152: result = (uint64_t(27) << 48) | 16; break;
    case 12153: result = (uint64_t(27) << 48) | 17; break;
    case 12154: result = (uint64_t(27) << 48) | 18; break;
    case 12155: result = (uint64_t(27) << 48) | 19; break;
    case 12156: result = (uint64_t(27) << 48) | 20; break;
    case 12178: result = (uint64_t(27) << 48) | 21; break;
    case 12166: result = (uint64_t(27) << 48) | 22; break;
    case 12167: result = (uint64_t(27) << 48) | 23; break;
    case 12176: result = (uint64_t(27) << 48) | 24; break;
    case 12177: result = (uint64_t(27) << 48) | 25; break;
    case 12172: result = (uint64_t(27) << 48) | 26; break;
    case 12175: result = (uint64_t(27) << 48) | 27; break;
    case 12037: result = (uint64_t(27) << 48) | 28; break;
    case 12038: result = (uint64_t(27) << 48) | 29; break;
    case 12045: result = (uint64_t(27) << 48) | 30; break;
    case 12057: result = (uint64_t(27) << 48) | 31; break;
    case 12157: result = (uint64_t(27) << 48) | 32; break;
    case 12169: result = (uint64_t(27) << 48) | 33; break;
    case 12170: result = (uint64_t(27) << 48) | 34; break;
    case 12179: result = (uint64_t(27) << 48) | 35; break;
    case 12180: result = (uint64_t(27) << 48) | 36; break;
    case 12181: result = (uint64_t(27) << 48) | 37; break;
    case 12182: result = (uint64_t(27) << 48) | 38; break;
    case 12183: result = (uint64_t(27) << 48) | 39; break;
    case 12184: result = (uint64_t(27) << 48) | 40; break;
    case 12185: result = (uint64_t(27) << 48) | 41; break;
    case 12186: result = (uint64_t(27) << 48) | 42; break;
    }
    return result;
}
}   // namespace ns_bnet_WindowsToSDKError_GetError

// @f4 0x142643170
namespace ns_bnet_WindowsToSDKError_GetLastError {
void bnet_WindowsToSDKError_GetError(uint32_t error);

void bnet_WindowsToSDKError_GetLastError()
{
    uint32_t error = GetLastError();
    bnet_WindowsToSDKError_GetError(error);
}
}   // namespace ns_bnet_WindowsToSDKError_GetLastError

// @f4 0x142643190
namespace ns_bnet_WindowsToSDKError_GetLastWSAError {
extern "C" __declspec(dllimport) int __stdcall WSAGetLastError();
int bnet_WindowsToSDKError_GetWSAError(int socketError);

int bnet_WindowsToSDKError_GetLastWSAError()
{
    return bnet_WindowsToSDKError_GetWSAError(WSAGetLastError());
}
}   // namespace ns_bnet_WindowsToSDKError_GetLastWSAError

// @f4 0x142643380
namespace ns_bnet_WindowsToSDKError_GetWSAError {
unsigned __int64 bnet_WindowsToSDKError_GetWSAError(int error) {
    const unsigned __int64 socketError = 0x1c000000000000ULL;
    switch (error) {
    case 0: return 0;
    case 6: // WSA_INVALID_HANDLE
        return socketError;
    case 8: // WSA_NOT_ENOUGH_MEMORY
        return socketError + 1;
    case 87: // WSA_INVALID_PARAMETER
        return socketError + 2;
    case 10004: // WSAEINTR
        return socketError + 3;
    case 10013: // WSAEACCES
        return socketError + 4;
    case 10014: // WSAEFAULT
        return socketError + 5;
    case 10022: // WSAEINVAL
        return socketError + 6;
    case 10024: // WSAEMFILE
        return socketError + 7;
    case 10035: // WSAEWOULDBLOCK
        return socketError + 8;
    case 10036: // WSAEINPROGRESS
        return socketError + 9;
    case 10037: // WSAEALREADY
        return socketError + 10;
    case 10038: // WSAENOTSOCK
        return socketError + 11;
    case 10040: // WSAEMSGSIZE
        return socketError + 12;
    case 10041: // WSAEPROTOTYPE
        return socketError + 13;
    case 10043: // WSAEPROTONOSUPPORT
        return socketError + 14;
    case 10044: // WSAESOCKTNOSUPPORT
        return socketError + 15;
    case 10047: // WSAEAFNOSUPPORT
        return socketError + 16;
    case 10048: // WSAEADDRINUSE
        return socketError + 17;
    case 10049: // WSAEADDRNOTAVAIL
        return socketError + 18;
    case 10050: // WSAENETDOWN
        return socketError + 19;
    case 10051: // WSAENETUNREACH
        return socketError + 20;
    case 10053: // WSAECONNABORTED
        return socketError + 21;
    case 10054: // WSAECONNRESET
        return socketError + 22;
    case 10055: // WSAENOBUFS
        return socketError + 23;
    case 10056: // WSAEISCONN
        return socketError + 24;
    case 10060: // WSAETIMEDOUT
        return socketError + 25;
    case 10061: // WSAECONNREFUSED
        return socketError + 26;
    case 10093: // WSANOTINITIALISED
        return socketError + 27;
    case 10104: // WSAEINVALIDPROCTABLE
        return socketError + 28;
    case 10105: // WSAEINVALIDPROVIDER
        return socketError + 29;
    case 10106: // WSAEPROVIDERFAILEDINIT
        return socketError + 30;
    case 10109: // WSATYPE_NOT_FOUND
        return socketError + 31;
    case 11001: // WSAHOST_NOT_FOUND
        return socketError + 32;
    case 11002: // WSATRY_AGAIN
        return socketError + 33;
    case 11003: // WSANO_RECOVERY
        return socketError + 34;
    case 11004: // WSANO_DATA
        return socketError + 35;
    default: return 0x1000000000000ULL;
    }
}
}   // namespace ns_bnet_WindowsToSDKError_GetWSAError
