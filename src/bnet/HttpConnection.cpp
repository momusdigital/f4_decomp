// Functions of bnet/HttpConnection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <utility>
#include <windows.h>
#include <winhttp.h>
#include <memory>
#include <new>
#include <vector>
#include <stdlib.h>
#include <string.h>

// @f4 0x142620170
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t unk10;
};

unsigned int bnet_HttpConnection_IsSecure(UnkObject* self) {
    return self->unk10;
}

// @f4 0x14267d190
struct Arg1;
struct Object;

struct Arg1
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned char u10;
};

struct Object
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned char u10;
};

Object* bnet_HttpConnection_ctor(Object* apThis, Arg1* apArg1)
{
	apThis->u0 = apArg1->u0;
	apThis->u8 = apArg1->u8;
	unsigned char u102 = apArg1->u10;
	apThis->u10 = (unsigned char)u102;
	apArg1->u0 = 0;
	apArg1->u8 = 0;
	return apThis;
}

// @f4 0x14267d1c0
// src: REASONED initializes the selected object fields to their observed default values.
uint8_t* InitializeFields0And8And10(uint8_t* fields) {
    *reinterpret_cast<uint64_t*>(fields + 0) = 0;
    *reinterpret_cast<uint64_t*>(fields + 8) = 0;
    fields[16] = 0;
    return fields;
}

// @f4 0x14267d1d0
namespace ns_bnet_HttpConnection_dtor {
extern "C" __declspec(dllimport) bool __stdcall WinHttpCloseHandle(void* handle);

struct Cls {
    void* handle0;
    void* handle8;
};

extern "C" void bnet_HttpConnection_dtor(Cls* self)
{
    void* h = self->handle8;
    if (h != nullptr) {
        WinHttpCloseHandle(h);
        self->handle8 = nullptr;
    }
    void* h0 = self->handle0;
    if (h0 != nullptr) {
        WinHttpCloseHandle(h0);
        self->handle0 = nullptr;
    }
}
}   // namespace ns_bnet_HttpConnection_dtor

// @f4 0x14267d240
namespace ns_bnet_HttpConnection_Close {
extern "C" __declspec(dllimport) int __stdcall WinHttpCloseHandle(void* handle);

struct Cls {
    void* handle0;
    void* handle8;
};

extern "C" int bnet_HttpConnection_Close(Cls* self)
{
    if (self->handle8 != nullptr) {
        WinHttpCloseHandle(self->handle8);
        self->handle8 = nullptr;
    }
    if (self->handle0 != nullptr) {
        WinHttpCloseHandle(self->handle0);
        self->handle0 = nullptr;
    }
    return 0;
}
}   // namespace ns_bnet_HttpConnection_Close

// @f4 0x14267d280
extern "C" __declspec(dllimport) void* __stdcall WinHttpOpen(const wchar_t* agent, unsigned long accessType, const wchar_t* proxy, const wchar_t* bypass, unsigned long flags);
extern "C" __declspec(dllimport) int __stdcall WinHttpSetOption(void* handle, unsigned long option, void* buffer, unsigned long length);
extern "C" __declspec(dllimport) void* __stdcall WinHttpConnect(void* session, const wchar_t* server, unsigned short port, unsigned long reserved);

extern const wchar_t str_bnet[];

struct Config
{
    wchar_t* host;              // 0x00
    char pad08[8];
    wchar_t* hostEnd;           // 0x10
    char pad18[8];
    wchar_t hostInline[1];      // 0x20
    char pad22[0x240 - 0x22];
    uint16_t port;              // 0x240
    char pad242[1];

    const wchar_t* Name() const
    {
        ptrdiff_t count = hostEnd - host;
        __assume(count >= 0);
        return count != 0 ? host : hostInline;
    }
    size_t Length() const { return hostEnd - host; }
};

struct Session
{
    void* session;              // 0x00
    void* connection;           // 0x08
    uint8_t flag;               // 0x10

    uint64_t bnet_HttpConnection_Connect(Config* config);
    void bnet_HttpConnection_Close();
};

uint64_t bnet_WindowsToSDKError_GetLastError();

uint64_t Session::bnet_HttpConnection_Connect(Config* config)
{
    if (connection)
        return 0x3000000000004ULL;
    flag = *((uint8_t*)config + 0x242);
    session = WinHttpOpen(str_bnet, 0, 0, 0, 0x10000000);
    if (!session)
        return bnet_WindowsToSDKError_GetLastError();
    unsigned long option = 0xa80;
    WinHttpSetOption(session, 0x54, &option, 4);
    uint16_t port = config->port;
    const wchar_t* server = config->Name();
    connection = WinHttpConnect(session, server, port, 0);
    if (!connection)
    {
        uint64_t error = bnet_WindowsToSDKError_GetLastError();
        bnet_HttpConnection_Close();
        return error;
    }
    WinHttpSetOption(connection, 0x54, &option, 4);
    return 0;
}
