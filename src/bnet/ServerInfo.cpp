// Functions of bnet/ServerInfo in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <new>
#include <stdint.h>
#include <intrin.h>
#include <windows.h>

// @f4 0x1425ad310
namespace ns_bnet_ServerInfo_ctor_char {
const char* bnet_impl_StringUtil_FindString_2(const char* apString, const char* apFind);

namespace bnet {
class ServerInfo {
public:
	struct UrlPort {
		UrlPort();
		~UrlPort();
		char data[0x230];
	};

	UrlPort urls[20];
	char unk2bc0;

	ServerInfo(const char* apHost, uint16_t ausPort);
	void bnet_ServerInfo_SetAllServers(const char* apHost, uint16_t ausPort);
	void bnet_ServerInfo_SetAllRootPaths(bool abSecure);
};
}

static inline bool IsBethesdaHost(const char* apHost)
{
	return bnet_impl_StringUtil_FindString_2(apHost, "bnet.run") || bnet_impl_StringUtil_FindString_2(apHost, "api.bethesda.net");
}

// src: reasoned name (bnet::ServerInfo ctor)
bnet::ServerInfo::ServerInfo(const char* apHost, uint16_t ausPort)
{
	unk2bc0 = 8;
	bnet_ServerInfo_SetAllServers(apHost, ausPort);
	bnet_ServerInfo_SetAllRootPaths(IsBethesdaHost(apHost));
}
}   // namespace ns_bnet_ServerInfo_ctor_char

// @f4 0x1425ad3c0
namespace ns_bnet_ServerInfo_ctor_Gateway {
extern const char str_empty[];

namespace bnet {
    // src: PDB 1.10.155
    class Gateway {
    public:
        unsigned char value;
    };

    template <class T, int Mode>
    class Optional {
    public:
        Optional() : hasValue(false) {}
        Optional(const Optional& other);

    private:
        T value;
        bool hasValue;
    };

    class ServerInfo {
    public:
        ServerInfo(Gateway gateway);

        struct Protocol {
            int value;
        };

        void SetServer(int index, const char* url, const char* path, unsigned short port,
                       Optional<Protocol, 0> protocol, bool enabled);

    private:
        class UrlPort {
        public:
            UrlPort();
            ~UrlPort();

        private:
            // src: reasoned from the endpoint arguments and element size
            char url[552];
            unsigned short port;
            Protocol protocol;
        };

        UrlPort servers[20];
        Gateway gateway;
    };

    extern "C" const char* bnet_Gateway_Url(const Gateway* gateway);
    extern "C" const char* bnet_Gateway_NotificationUrl(const Gateway* gateway);
    extern "C" void bnet_ServerInfo_SetAllServers(ServerInfo* info, const char* url, unsigned short port);
    extern "C" void bnet_ServerInfo_SetAllRootPaths(ServerInfo* info, bool enabled);

    // src: PDB 1.10.155
    ServerInfo::ServerInfo(Gateway gateway) : gateway(gateway)
    {
        const unsigned short port = 443;
        bnet_ServerInfo_SetAllServers(this, bnet_Gateway_Url(&gateway), port);
        const char* url = bnet_Gateway_NotificationUrl(&gateway);
        SetServer(8, url, str_empty, port, Optional<Protocol, 0>(), true);
        bnet_ServerInfo_SetAllRootPaths(this, true);
    }
}
}   // namespace ns_bnet_ServerInfo_ctor_Gateway

// @f4 0x1425ad620
namespace ns_bnet_ServerInfo_SetAllServers {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

struct Object2
{
    void* m0; // +0x0
    unsigned char m8; // +0x8
    uint8_t pad9[0x20f];
    unsigned short m218; // +0x218
};

extern int bnet_Logger_s_minSeverity;
extern int bnet_Logger_s_maxDetail;
extern void* bnet_Logger_s_logFct;
void* bnet_Logger_Log_bnet_BdkMemoryLogT(int, const char*, const char*);
void* bnet_impl_detail_FixedString_Append_char_256_0_1_uint64(void*, void*, void*);
void* bnet_impl_StringUtil_CodePointLength_char(void*);

void bnet_ServerInfo_SetAllServers(Object* apArg1, void* apArg2, unsigned short apArg3)
{
    Object2* cur;
    __int64 cur2;
    void* result;
    void* result2;
    void* result3;
    cur = (Object2*)&apArg1->m10;
    cur2 = 0x14;
    do
    {
        ((Object2*)((uint8_t*)cur - 0x8))->m0 = 0;
        ((Object2*)((uint8_t*)cur - 0x8))->m8 = 0;
        if (apArg2 == 0)
        {
            if (!((bnet_Logger_s_logFct != 0 && bnet_Logger_s_minSeverity <= 4) && bnet_Logger_s_maxDetail >= 0))
            {
                goto L_86;
            }
            result = bnet_Logger_Log_bnet_BdkMemoryLogT((int)(__int64)apArg2 + 4, "FixedString Warning: %s\012Add BNET_FIXED_STRING_ASSERTS preprocessor flag to trigger assert.", "Appending FixedString with nullptr");
        }
        else
        {
            result2 = bnet_impl_StringUtil_CodePointLength_char(apArg2);
            result3 = bnet_impl_detail_FixedString_Append_char_256_0_1_uint64((uint8_t*)cur - 0x10, apArg2, result2);
        }
        L_86: ;
        ((Object2*)((uint8_t*)cur - 0x8))->m218 = apArg3;
        cur = (Object2*)((uint8_t*)cur + 0x230);
        cur2 = cur2 - 1;
    } while ((cur2) != 0);
}
}   // namespace ns_bnet_ServerInfo_SetAllServers

// @f4 0x1425ad840
namespace ns_bnet_ServerInfo_SetServer {
extern const char str_empty[];

// An output record whose flag starts false.
struct Result
{
    uint32_t unk00;
    bool     flag; // 0x04
};

void bnet_ServerInfo_SetServer_Optional(void* a, void* b, void* c, const char* text, uint16_t d, Result* result, bool e);

// Calls the general form with the default text, a fresh result record and true.
void bnet_ServerInfo_SetServer(void* a, void* b, void* c, uint16_t d)
{
    Result result;
    result.flag = false;
    bnet_ServerInfo_SetServer_Optional(a, b, c, str_empty, d, &result, true);
}
}   // namespace ns_bnet_ServerInfo_SetServer

// @f4 0x1425ad870
uint64_t bnet_ServerInfo_SetServer_Optional(uint64_t, uint64_t, uint64_t, uint64_t, uint16_t, uint64_t, uint8_t);

extern unsigned char str_empty[];

uint64_t bnet_ServerInfo_SetServer_Protocol(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4, uint64_t arg5)
{
    struct LocalHelperState1 {
        uint32_t value1;
        uint8_t value2;
    };
    LocalHelperState1 localState1;
    localState1.value2 = 1;
    localState1.value1 = static_cast<uint32_t>(arg5);
    const uint64_t callResult1 = bnet_ServerInfo_SetServer_Optional(arg1, arg2, arg3, reinterpret_cast<uintptr_t>(str_empty), static_cast<uint16_t>(arg4), reinterpret_cast<uintptr_t>(&localState1), 1);
    return callResult1;
}
