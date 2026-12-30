// Functions of bssystem/BSSocketError in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <winsock2.h>
#include <ws2tcpip.h>
#include <stdint.h>
#include <stdlib.h>

// @f4 0x141b676e0  bssystem/BSSocketError.cpp:46
extern "C" __declspec(dllimport) int __stdcall WSAGetLastError();

extern int BSSocketError_NONE;
extern int BSSocketError_WOULDBLOCK;
extern int BSSocketError_CONNRESET;
extern int BSSocketError_NOTCONN;
extern int BSSocketError_TIMEDOUT;
extern int BSSocketError_OTHER;

int* BSSocketError_FromPlatformCode(int* result, int aiPlatformCode) {
    *result = BSSocketError_NONE;
    if (aiPlatformCode == -1) {
        switch (WSAGetLastError()) {
        case 10035:
            *result = BSSocketError_WOULDBLOCK;
            break;
        case 10054:
            *result = BSSocketError_CONNRESET;
            break;
        case 10057:
            *result = BSSocketError_NOTCONN;
            break;
        case 10060:
            *result = BSSocketError_TIMEDOUT;
            break;
        default:
            *result = BSSocketError_OTHER;
            break;
        }
    }
    return result;
}
