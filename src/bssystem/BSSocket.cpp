// Functions of bssystem/BSSocket in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <winsock2.h>
#include <ws2tcpip.h>
#include <stdint.h>
#include <stdlib.h>

// @f4 0x141b670b0  bssystem/BSSocket.cpp:30
namespace ns_BSSocket_InitSDM {
extern "C" __declspec(dllimport) int __stdcall WSAStartup(unsigned short version, void* data);

// src: reasoned; the 408-byte WSADATA block
struct WSAData {
    char data[0x198];
};

// src: Windows import (WSAStartup); starts Winsock 2.2. Name unknown.
int BSSocket_InitSDM()
{
    WSAData wsaData;
    return WSAStartup(0x202, &wsaData);
}
}   // namespace ns_BSSocket_InitSDM

// @f4 0x141b670e0  bssystem/BSSocket.cpp:54
extern void (*imp_WSACleanup)(void);

void BSSocket_KillSDM(void)
{
    imp_WSACleanup();
    return;
}

// @f4 0x141b670f0  bssystem/BSSocket.cpp:85
// src: REASONED compares an unsigned field with the requested or fixed value.
bool QwordAt8DiffersWithFFFFFFFFFFFFFFFF(const uint64_t* fields) {
    return fields[1] != 0xffffffffffffffff;
}

// @f4 0x141b67100  bssystem/BSSocket.cpp:99
namespace ns_BSSocket_Disconnect {
extern "C" __declspec(dllimport) int __stdcall shutdown(unsigned long long socket, int how);
extern "C" __declspec(dllimport) int __stdcall WSAGetLastError();

class BSSocket {
public:
    virtual void Send();
    virtual void Receive();
    virtual void DoDisconnect();
    unsigned long long socket;  // 08
public:
    void Disconnect();
};

// src: Windows import (shutdown with SD_BOTH, WSAGetLastError); shuts the socket down, then vtable slot 2. Name unknown.
void BSSocket::Disconnect()
{
    shutdown(socket, 2);
    WSAGetLastError();
    DoDisconnect();
}
}   // namespace ns_BSSocket_Disconnect

// @f4 0x141b67140  bssystem/BSSocket.cpp:126
extern "C" __declspec(dllimport) int __stdcall closesocket(unsigned long long socket);

class BSSocket {
public:
    virtual void Send();
    virtual void Receive();
    virtual void DoDisconnect();
    virtual void DoClose();
    unsigned long long socket;  // 08
public:
    void Close();
};

// src: Windows import (closesocket); closes the socket, marks it invalid and runs vtable slot 3. Name unknown.
void BSSocket::Close()
{
    closesocket(socket);
    socket = (unsigned long long)-1;
    DoClose();
}

// @f4 0x141b67170  bssystem/BSSocket.cpp:151
namespace ns_BSSocket_Send {
extern "C" __declspec(dllimport) int __stdcall send(void* s, const char* buf, int len, int flags);
extern "C" void BSSocketError_FromPlatformCode(void* self, int result);

extern "C" void* BSSocket_Send(void* self, void* a2, const char* apBufferC, uint64_t auiBufferSize)
{
    void* s = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 8);
    int result = send(s, apBufferC, static_cast<int>(auiBufferSize), 0);
    BSSocketError_FromPlatformCode(a2, result);
    return a2;
}
}   // namespace ns_BSSocket_Send

// @f4 0x141b671b0  bssystem/BSSocket.cpp:169
namespace ns_BSSocket_Receive {
// Socket handle of the connection.  src: reasoned name
extern "C" uint32_t BSSocketError_NONE;

// Receives data on a socket.  src: reasoned name
extern "C" __declspec(dllimport) int __stdcall recv(uint64_t socket, char* buffer, int length, int flags);

// Records the receive result.  src: reasoned name
void BSSocketError_FromPlatformCode(int* result, int value);

// Connection object handled here.  src: reasoned name
struct Connection {
    char pad000[8];
    uint64_t socket;    // +8
};

// Receives a packet and reports the received length.  src: reasoned name
int* BSSocket_Receive(Connection* self, int* result, char* apBuffer, size_t auiBufferSize, int64_t* aruiBytesReceived)
{
    int count = recv(self->socket, apBuffer, (int)auiBufferSize, 0);
    BSSocketError_FromPlatformCode(result, count);

    *aruiBytesReceived = ((int32_t)BSSocketError_NONE == *result) ? count : 0;
    return result;
}
}   // namespace ns_BSSocket_Receive

// @f4 0x141b67210  bssystem/BSSocket.cpp:110
extern "C" __declspec(dllimport) int __stdcall shutdown(unsigned long long socket, int how);
extern "C" __declspec(dllimport) int __stdcall WSAGetLastError();

// src: Windows import (shutdown with SD_BOTH, then WSAGetLastError); shuts the socket down both ways. Name unknown.
int BSSocket_Disconnect_uint64(unsigned long long socket)
{
    shutdown(socket, 2);
    return WSAGetLastError();
}

// @f4 0x141b67230  bssystem/BSSocket.cpp:77
namespace ns_BSSocket_ctor {
struct BSSocket
{
	void** pVtable;
	unsigned __int64 Socket;
};
extern void* BSSocket_vftable[];

BSSocket* BSSocket_ctor(BSSocket* apThis)
{
	apThis->Socket = 0xffffffffffffffff;
	apThis->pVtable = BSSocket_vftable;
	return apThis;
}
}   // namespace ns_BSSocket_ctor
