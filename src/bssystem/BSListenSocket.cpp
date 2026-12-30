// Functions of bssystem/BSListenSocket in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <winsock2.h>
#include <ws2tcpip.h>
#include <stdint.h>
#include <stdlib.h>
#include "shared/Member10_Object.h"
#include "types/BSSocket.h"

// @f4 0x141b677a0  bssystem/BSListenSocket.cpp:47
namespace ns_BSListenSocket_ctor {
struct BSListenSocket;

struct BSListenSocket
{
	void** pVtable;
	char pad08[0x8];
	Member10_Object k10;
	unsigned short Port;
	char pad1a[0x2];
	unsigned int AcceptTimeoutMs;
	unsigned int SendTimeoutMs;
	unsigned int ReceiveTimeoutMs;
};

extern void* BSListenSocket_vftable[];
void BSSocket_ctor();
void BSFixedString_ctor(void*);
void BSListenSocket_Initialize(BSListenSocket*);

BSListenSocket* BSListenSocket_ctor(BSListenSocket* apThis, unsigned short aPort, int aAcceptTimeout, int aSendTimeout, int aReceiveTimeout)
{
	BSSocket_ctor();
	apThis->pVtable = BSListenSocket_vftable;
	BSFixedString_ctor(&apThis->k10);
	apThis->Port = (unsigned short)((unsigned short)aPort);
	apThis->AcceptTimeoutMs = (unsigned int)aAcceptTimeout;
	apThis->SendTimeoutMs = (unsigned int)aSendTimeout;
	apThis->ReceiveTimeoutMs = (unsigned int)aReceiveTimeout;
	BSListenSocket_Initialize(apThis);
	return apThis;
}
}   // namespace ns_BSListenSocket_ctor

// @f4 0x141b67820  bssystem/BSListenSocket.cpp:63
uint64_t BSSocket_ctor();
uint64_t BSFixedString_ctor_2(uint64_t, uint64_t);
uint64_t BSListenSocket_Initialize(uint64_t);

extern unsigned char BSListenSocket_vftable[];

uint64_t BSListenSocket_ctor_BSFixedString(uint64_t self, uint64_t arsname, uint16_t aPort, uint32_t aAcceptTimeout, uint32_t aSendTimeout, uint32_t aReceiveTimeout)
{
    BSSocket_ctor();
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(BSListenSocket_vftable);
    BSFixedString_ctor_2(self + 0x10, arsname);
    *reinterpret_cast<uint32_t*>(self + 0x20) = aSendTimeout;
    *reinterpret_cast<uint16_t*>(self + 0x18) = static_cast<uint16_t>(static_cast<uint32_t>(aPort));
    *reinterpret_cast<uint32_t*>(self + 0x24) = aReceiveTimeout;
    *reinterpret_cast<uint32_t*>(self + 0x1c) = aAcceptTimeout;
    BSListenSocket_Initialize(self);
    return self;
}

// @f4 0x141b678a0  bssystem/BSListenSocket.cpp:236
void BSSocket_Disconnect(void*);
void BSListenSocket_Initialize(void*);
void BSSocket_Close(void*);

void BSListenSocket_Renew(void* object)
{
    BSSocket_Disconnect(object);
    BSSocket_Close(object);
    BSListenSocket_Initialize(object);
}

// @f4 0x141b678d0  bssystem/BSListenSocket.cpp:179
namespace ns_BSListenSocket_Accept {
extern "C" __declspec(dllimport) int __stdcall select(int nfds, void* readfds, void* writefds, void* exceptfds, const void* timeout);
extern "C" __declspec(dllimport) unsigned __int64 __stdcall accept(unsigned __int64 s, void* addr, int* addrlen);

class BSSocketError
{
public:
    BSSocketError() : PlatformCode(0) {}
    BSSocketError(const BSSocketError& o) : PlatformCode(o.PlatformCode) {}
    BSSocketError& operator=(const BSSocketError& o) { PlatformCode = o.PlatformCode; return *this; }
    static BSSocketError FromPlatformCode(int code);
    int PlatformCode;
};

extern BSSocketError BSSocketError_NONE;


struct SocketFdSet
{
    unsigned int fd_count;
    unsigned __int64 fd_array[64];
};

struct SocketTimeVal
{
    long tv_sec;
    long tv_usec;
};

class BSListenSocket : public BSSocket
{
public:
    BSSocketError Accept(unsigned __int64& arSocket) const;

    char pad2[0x1c - 0x10];
    int AcceptTimeoutMs;
};

// src: PC_PDB_2019 0x141b678d0
BSSocketError BSListenSocket::Accept(unsigned __int64& arSocket) const
{
    BSSocketError err = BSSocketError_NONE;
    SocketFdSet fds;
    SocketTimeVal tv;
    tv.tv_sec = 0;
    tv.tv_usec = AcceptTimeoutMs * 1000;
    fds.fd_count = 1;
    fds.fd_array[0] = Socket;
    if (select(1, &fds, 0, 0, &tv) > 0)
    {
        unsigned __int64 s = accept(Socket, 0, 0);
        if (s != (unsigned __int64)-1)
        {
            arSocket = s;
            err = BSSocketError_NONE;
            return err;
        }
    }
    arSocket = (unsigned __int64)-1;
    err = BSSocketError::FromPlatformCode(-1);
    return err;
}
}   // namespace ns_BSListenSocket_Accept

// @f4 0x141b679a0  bssystem/BSListenSocket.cpp:69
namespace ns_BSListenSocket_Initialize {
struct BSListenSocket;

struct BSListenSocket
{
    uint8_t pad0[0x8];
    void* __restrict m8;
    uint8_t pad10[0x10];
    int SendTimeoutMs;
    int ReceiveTimeoutMs;
    void Initialize();
};

extern "C" __declspec(dllimport) void* __stdcall socket(int, int, int);
extern "C" __declspec(dllimport) void* __stdcall setsockopt(void*, int, int, void*, int);
extern "C" __declspec(dllimport) void* __stdcall listen(void*, int) throw();
void BSListenSocket_Bind(BSListenSocket*) throw();
void BSListenSocket::Initialize()
{
    void* result = socket(1 + 1, 1, 5 + 1);
    {
      int value = 1;
      m8 = result;
      setsockopt(result, 0xffff, 4, &value, 4);
      {
        value = (&ReceiveTimeoutMs)[0];
        setsockopt((m8), 0xffff, 0x1006, &value, 4);
      }
      value = SendTimeoutMs;
      setsockopt(m8, 0xffff, 0x1005, &value, 4);
    }
    BSListenSocket_Bind(this);
    listen((&m8)[0], 1);
}
}   // namespace ns_BSListenSocket_Initialize

// @f4 0x141b67a60  bssystem/BSListenSocket.cpp:78
namespace ns_BSListenSocket_Create {
extern "C" __declspec(dllimport) uint64_t __stdcall socket(int af, int type, int protocol);

// Reasoned: creates the TCP socket (0x08).
struct BSListenSocket
{
    void BSListenSocket_Create();

    uint64_t unk00;
    uint64_t Socket; // 0x08
};

void BSListenSocket::BSListenSocket_Create()
{
    Socket = socket(2, 1, 6);
}
}   // namespace ns_BSListenSocket_Create

// @f4 0x141b67a90  bssystem/BSListenSocket.cpp:90
namespace ns_BSListenSocket_SetOptions {
extern "C" __declspec(dllimport) int __stdcall setsockopt(uintptr_t s, int level, int optname, const char* optval, int optlen);

struct BSListenSocket {
    uint8_t unk00[8];
    uintptr_t sock;
    uint8_t unk10[0x10];
    int SendTimeoutMs;
    int ReceiveTimeoutMs;
};

extern "C" void BSListenSocket_SetOptions(const BSListenSocket* self)
{
    int optval = 1;
    int optlen = 4;
    setsockopt(self->sock, 0xffff, 4, reinterpret_cast<const char*>(&optval), optlen);
    optval = self->ReceiveTimeoutMs;
    optlen = 4;
    setsockopt(self->sock, 0xffff, 0x1006, reinterpret_cast<const char*>(&optval), optlen);
    optval = self->SendTimeoutMs;
    optlen = 4;
    setsockopt(self->sock, 0xffff, 0x1005, reinterpret_cast<const char*>(&optval), optlen);
}
}   // namespace ns_BSListenSocket_SetOptions

// @f4 0x141b67b30  bssystem/BSListenSocket.cpp:120
namespace ns_BSListenSocket_Bind {
// src: reasoned name unknown; kept as the placeholder.
// Binds a listening socket to its port on any local address (TCP over IPv4).

struct AddrInfoW
{
    int ai_flags;
    int ai_family;
    int ai_socktype;
    int ai_protocol;
    size_t ai_addrlen;
    wchar_t* ai_canonname;
    void* ai_addr;
    AddrInfoW* ai_next;
};

extern "C" __declspec(dllimport) int __stdcall GetAddrInfoW(const wchar_t* nodeName, const wchar_t* serviceName,
                                                            const AddrInfoW* hints,
                                                            AddrInfoW** result);
extern "C" __declspec(dllimport) void __stdcall FreeAddrInfoW(AddrInfoW* addrInfo);
extern "C" __declspec(dllimport) int __stdcall bind(uint64_t s, const void* name, int nameLength);

struct BSListenSocket
{
    void* vtbl;
    uint64_t socket;
    void* Name;
    uint16_t Port;

    void BSListenSocket_Bind();
};

void BSListenSocket::BSListenSocket_Bind()
{
    wchar_t portA[10];
    AddrInfoW hints;
    memset(&hints, 0, sizeof(hints));
    hints.ai_family = 2;     // AF_INET
    hints.ai_socktype = 1;   // SOCK_STREAM
    hints.ai_protocol = 6;   // IPPROTO_TCP
    hints.ai_flags = 1;      // AI_PASSIVE
    _itow_s(Port, portA, 10, 10);
    AddrInfoW* paddr;
    GetAddrInfoW(0, portA, &hints, &paddr);
    bind(socket, paddr->ai_addr, (int)paddr->ai_addrlen);
    FreeAddrInfoW(paddr);
}
}   // namespace ns_BSListenSocket_Bind
