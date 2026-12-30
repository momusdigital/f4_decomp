// Functions of bssystem/BSSocketServer in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <winsock2.h>
#include <Windows.h>
#include <windows.h>
#include <string.h>
#include <stdlib.h>
#include <intrin.h>
#include "fields/BSSocketServer.h"

// @f4 0x1429718a0  bssystem/BSSocketServer.cpp:23
struct Object
{
	void** pVtable;
	char pad08[0x8];
	unsigned __int64 uiValue;
};
extern void* BSSocketServer_vftable[];
void BSSocket_ctor(Object* apThis);

Object* BSSocketServer_ctor(Object* apThis)
{
	BSSocket_ctor(apThis);
	apThis->pVtable = BSSocketServer_vftable;
	apThis->uiValue = 0xffffffffffffffff;
	return apThis;
}

// @f4 0x1429718d0  bssystem/BSSocketServer.cpp:172
namespace ns_BSSocketServer_Connect {
// src: PC_PDB_2019 0x1429718d0 (declaration types; members are read and written at byte offsets)

extern "C" __declspec(dllimport) uint64_t __stdcall accept(uint64_t, uint32_t, uint32_t);
extern "C" __declspec(dllimport) uint64_t __stdcall socket(uint32_t, uint32_t, uint32_t);
extern "C" __declspec(dllimport) void __stdcall FreeAddrInfoW(uint64_t);
extern "C" __declspec(dllimport) void __stdcall GetAddrInfoW(uint32_t, uint8_t*, uint8_t*, uint8_t*);
extern "C" __declspec(dllimport) void __stdcall _itow_s(uint32_t, uint8_t*, uint32_t, uint32_t);
extern "C" __declspec(dllimport) void __stdcall bind(uint64_t, uint64_t, uint32_t);
extern "C" __declspec(dllimport) void __stdcall listen(uint64_t, uint32_t);

void BSSocketServer_Connect(uint8_t* self, uint32_t auiPort)
{
    uint64_t l58[3];
    uint64_t l40[7];
    uint64_t h8;
    uint64_t r0;
    uint64_t t1;
    uint64_t r2;
    r0 = socket(0x17, 1, 6);
    *(uint64_t *)&((fields::BSSocketServer *)self)->ServerSocket = r0;
    *(uint64_t*)(l40) = (uint64_t)0;
    *(uint64_t*)((uint8_t*)l40 + 0x8) = (uint64_t)0;
    *(uint32_t*)((uint8_t*)l40 + 0x4) = 0x17;
    *(uint32_t*)((uint8_t*)l40 + 0x8) = 1;
    *(uint32_t*)((uint8_t*)l40 + 0xc) = 6;
    *(uint32_t*)(l40) = 1;
    *(uint64_t*)((uint8_t*)l40 + 0x10) = (uint64_t)0;
    *(uint64_t*)((uint8_t*)l40 + 0x18) = (uint64_t)0;
    *(uint64_t*)((uint8_t*)l40 + 0x20) = (uint64_t)0;
    *(uint64_t*)((uint8_t*)l40 + 0x28) = (uint64_t)0;
    _itow_s(auiPort, ((uint8_t*)l58), 0xa, 0xa);
    GetAddrInfoW(0, ((uint8_t*)l58), ((uint8_t*)l40), (uint8_t*)&h8);
    bind(*(uint64_t *)&((fields::BSSocketServer *)self)->ServerSocket, *(uint64_t*)((uint8_t*)(uint8_t*)h8 + 0x20), *(uint32_t*)((uint8_t*)(uint8_t*)h8 + 0x10));
    FreeAddrInfoW(h8);
    listen(*(uint64_t *)&((fields::BSSocketServer *)self)->ServerSocket, 1);
    t1 = *(uint64_t *)&((fields::BSSocketServer *)self)->ServerSocket;
    r2 = accept(t1, 0, 0);
    *(uint64_t *)&((fields::BSSocketServer *)self)->Socket = r2;
}
}   // namespace ns_BSSocketServer_Connect

// @f4 0x1429719d0  bssystem/BSSocketServer.cpp:30
struct Connection {
    char pad00[0x10];
    SOCKET socket;  // 10
};

// Shuts down both directions of the connection's socket.
void BSSocketServer_DoDisconnect(Connection* connection)
{
    shutdown(connection->socket, SD_BOTH);
}

// @f4 0x1429719f0  bssystem/BSSocketServer.cpp:45
namespace ns_BSSocketServer_DoClose {
// src: RTTI
//
// The table at 0x1430a2e88 is preceded by an object locator that reaches the type
// descriptor for class BSSocketServer, and this function is the entry three slots
// into that table.  The class and the slot are the evidence for a virtual member;
// the slots before it and the rest of the class are not modelled, because nothing
// here says what they are.
//
// The function hands the socket it holds to the socket-closing routine and marks
// the handle unused afterwards.  The handle is pointer sized: the read of it and
// the write of the unused marker are both the width of a pointer.  Only the two
// fields needed to place and hold it are declared.
extern "C" __declspec(dllimport) int closesocket(unsigned __int64 socket);

class BSSocketServer
{
public:
    virtual void CloseSocket();

protected:
    void*            Socket;        // not reached here; places the handle below
    unsigned __int64 socket;           // closed and then marked unused
};

void BSSocketServer::CloseSocket()
{
    closesocket(this->socket);
    this->socket = ~static_cast<unsigned __int64>(0);
}
}   // namespace ns_BSSocketServer_DoClose

// @f4 0x142971a20  bssystem/BSSocketServer.cpp:62
namespace ns_BSSocketServer_Create {
extern "C" __declspec(dllimport) uint64_t __stdcall socket(int af, int type, int protocol);

// Reasoned: creates the IPv6 TCP socket (0x10).
struct BSSocketServer
{
    void BSSocketServer_Create();

    uint64_t unk00;
    uint64_t Socket;
    uint64_t ServerSocket; // 0x10
};

void BSSocketServer::BSSocketServer_Create()
{
    ServerSocket = socket(23, 1, 6);
}
}   // namespace ns_BSSocketServer_Create

// @f4 0x142971a60  bssystem/BSSocketServer.cpp:96
namespace ns_BSSocketServer_Bind {
struct sockaddr;

// What a name lookup is asked for and what it answers.  src: Windows Sockets (ADDRINFOW)
struct addrinfoW {
    int ai_flags;
    int ai_family;
    int ai_socktype;
    int ai_protocol;
    size_t ai_addrlen;
    wchar_t* ai_canonname;
    sockaddr* ai_addr;
    addrinfoW* ai_next;
};

extern "C" __declspec(dllimport) int __stdcall GetAddrInfoW(const wchar_t* nodeName, const wchar_t* serviceName,
                                                             const addrinfoW* hints, addrinfoW** result);
extern "C" __declspec(dllimport) void __stdcall FreeAddrInfoW(addrinfoW* info);
extern "C" __declspec(dllimport) int __stdcall bind(uintptr_t socket, const sockaddr* name, int nameLength);

// A listening connection.
struct BSSocketServer {
    enum { Passive = 1, FamilyInet6 = 23, SocketStream = 1, ProtocolTcp = 6 };

    void BSSocketServer_Bind(unsigned int port);

    uint64_t unk00;
    uint64_t Socket;
    uintptr_t socket;
};

// Binds the socket to a port on every local address: looks up the passive TCP address for the port over IPv6
// and binds to the first answer.
void BSSocketServer::BSSocketServer_Bind(unsigned int auiPort)
{
    addrinfoW hints;
    memset(&hints, 0, sizeof(hints));
    hints.ai_family = FamilyInet6;
    hints.ai_socktype = SocketStream;
    hints.ai_protocol = ProtocolTcp;
    hints.ai_flags = Passive;

    wchar_t portA[10];
    _itow_s(auiPort, portA, 10);

    addrinfoW* paddr;
    GetAddrInfoW(0, portA, &hints, &paddr);
    bind(socket, paddr->ai_addr, static_cast<int>(paddr->ai_addrlen));
    FreeAddrInfoW(paddr);
}
}   // namespace ns_BSSocketServer_Bind

// @f4 0x142971b30  bssystem/BSSocketServer.cpp:153
namespace ns_BSSocketServer_Accept {
extern "C" __declspec(dllimport) uint64_t __stdcall accept(uint64_t s, void* addr, int* addrlen);

// Reasoned: accepts a connection on the listening socket (0x10) into 0x08.
struct BSSocketServer
{
    void BSSocketServer_Accept();

    uint64_t unk00;
    uint64_t client; // 0x08
    uint64_t listen; // 0x10
};

void BSSocketServer::BSSocketServer_Accept()
{
    client = accept(listen, NULL, NULL);
}
}   // namespace ns_BSSocketServer_Accept
