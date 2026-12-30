// Functions of bnet/Network/PlatformNetworkHandler in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <winsock2.h>
#include <new>
#include <memory>
#include <vector>
#include <string.h>
#include <stdint.h>
#include <algorithm>
#include <xutility>

// @f4 0x1425f24d0
namespace ns_bnet_Network_PlatformNetworkHandler_dtor {
extern "C" __declspec(dllimport) int __stdcall WSACleanup();

// Keeps Winsock started for the lifetime of the network object.
struct WinsockSession {
    bool started;  // 00

    void bnet_Network_PlatformNetworkHandler_dtor();
};

// Shuts Winsock down again if it was started.
void WinsockSession::bnet_Network_PlatformNetworkHandler_dtor()
{
    if (started) {
        WSACleanup();
        started = false;
    }
}
}   // namespace ns_bnet_Network_PlatformNetworkHandler_dtor

// @f4 0x1425f3ae0
namespace ns_bnet_Network_PlatformNetworkHandler_Close {
extern "C" __declspec(dllimport) int __stdcall WSACleanup();

// Reasoned: shuts down sockets if they were started.
struct bnet_Network_PlatformNetworkHandler_Close_Network
{
    int32_t bnet_Network_PlatformNetworkHandler_Close();

    bool started; // 0x00
};

int32_t bnet_Network_PlatformNetworkHandler_Close_Network::bnet_Network_PlatformNetworkHandler_Close()
{
    if (started)
    {
        WSACleanup();
        started = false;
    }
    return 0;
}
}   // namespace ns_bnet_Network_PlatformNetworkHandler_Close
