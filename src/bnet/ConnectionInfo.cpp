// Functions of bnet/ConnectionInfo in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <winsock2.h>
#include <new>
#include <memory>
#include <vector>
#include <string.h>
#include <windows.h>
#include <stdint.h>
#include <assert.h>
#include <stddef.h>
#include <algorithm>

// @f4 0x1425f2270
void bnet_ConnectionInfo_Server_dtor();
void eh_vector_destructor_iterator(void*, int, int, void (*)());

void bnet_ConnectionInfo_dtor(void* apArg1)
{
    eh_vector_destructor_iterator(apArg1, 0xa68, 0x14, bnet_ConnectionInfo_Server_dtor);
}

// @f4 0x142643cf0
namespace ns_bnet_ConnectionInfo_ctor {
void bnet_ConnectionInfo_Server_operator_assign(__int64, __int64);

// A server entry of the connection info: 0xa68 bytes whose members are opaque
// here, because the function only constructs and tears the array down.
struct bnet_ConnectionInfo_Server_ctor_3_
{
    unsigned char bytes[0xa68];

    bnet_ConnectionInfo_Server_ctor_3_();
    ~bnet_ConnectionInfo_Server_ctor_3_();
};

// The array element adds no members to the server entry, so the array
// construction runs the entry constructor and the teardown runs the element
// destructor.
struct ServerElem_bnet_ConnectionInfo_Server_dtor : bnet_ConnectionInfo_Server_ctor_3_
{
    using bnet_ConnectionInfo_Server_ctor_3_::bnet_ConnectionInfo_Server_ctor_3_;
    ~ServerElem_bnet_ConnectionInfo_Server_dtor();
};

// src: reasoned - the owner of a 20-entry server array
struct LocalC
{
    ServerElem_bnet_ConnectionInfo_Server_dtor m_servers[20];

    LocalC(__int64 source);
};

LocalC::LocalC(__int64 source) : m_servers()
{
    __int64 self = (__int64)this;
    __int64 index = self;
    __int64 count = 20;
    __int64 sourceOffset = source - self;
    do
    {
        bnet_ConnectionInfo_Server_operator_assign(index, sourceOffset + index);
        index += 2664;
        --count;
    } while (count != 0);
}
}   // namespace ns_bnet_ConnectionInfo_ctor

// @f4 0x142643d80
namespace ns_bnet_ConnectionInfo_ctor_2 {
void bnet_ConnectionInfo_Server_operator_assign_2(__int64, __int64);

// A server entry of the connection info: 0xa68 bytes whose members are opaque
// here, because the function only constructs and tears the array down.
struct bnet_ConnectionInfo_Server_ctor_3_
{
    unsigned char bytes[0xa68];

    bnet_ConnectionInfo_Server_ctor_3_();
    ~bnet_ConnectionInfo_Server_ctor_3_();
};

// The array element adds no members to the server entry, so the array
// construction runs the entry constructor and the teardown runs the element
// destructor.
struct ServerElem_bnet_ConnectionInfo_Server_dtor : bnet_ConnectionInfo_Server_ctor_3_
{
    using bnet_ConnectionInfo_Server_ctor_3_::bnet_ConnectionInfo_Server_ctor_3_;
    ~ServerElem_bnet_ConnectionInfo_Server_dtor();
};

// src: reasoned - the owner of a 20-entry server array
struct LocalC
{
    ServerElem_bnet_ConnectionInfo_Server_dtor m_servers[20];

    LocalC(__int64 source);
};

LocalC::LocalC(__int64 source) : m_servers()
{
    __int64 self = (__int64)this;
    __int64 index = self;
    __int64 count = 20;
    __int64 sourceOffset = source - self;
    do
    {
        bnet_ConnectionInfo_Server_operator_assign_2(index, sourceOffset + index);
        index += 2664;
        --count;
    } while (count != 0);
}
}   // namespace ns_bnet_ConnectionInfo_ctor_2

// @f4 0x142643e10
namespace ns_bnet_ConnectionInfo_ctor_ServerInfo {
extern const char str_empty[];   // empty string

unsigned __int64 bnet_impl_StringUtil_CodePointLength_char(const char* apText);   // strlen
void bnet_ConnectionInfo_Server_ctor_3(void* apInfo);   // ConnectionInfo::ConnectionInfo
void bnet_ConnectionInfo_Server_dtor(void* apInfo);   // ConnectionInfo::~ConnectionInfo
void eh_vector_constructor_iterator(void* apArray, unsigned __int64 auiSize, int aiCount, void (*apConstructor)(void*), void (*apDestructor)(void*));   // eh vector constructor iterator
void eh_vector_destructor_iterator(void* apArray, unsigned __int64 auiSize, int aiCount, void (*apDestructor)(void*));   // eh vector destructor iterator

// The server's name as wide text.
class FixedWString {
public:
    void AssignChar(const char* apText, unsigned __int64 auiLength);
};

// The game's unnamed ConnectionInfo constructor is at 0x142644180 and its unnamed destructor is at
// 0x1425f24f0; the namespace names make the compiler's constructor and destructor symbols resolve to them.
namespace _bnet_ConnectionInfo_Server_ctor_3 {
    struct ConnectionInfoBase {
        ConnectionInfoBase();
        unsigned char m_000[0x120];             // 0x000
        FixedWString m_name;          // 0x120
        unsigned char m_121[0xa68 - 0x121];
    };
}

namespace _bnet_ConnectionInfo_Server_dtor {
    struct ConnectionInfo : public _bnet_ConnectionInfo_Server_ctor_3::ConnectionInfoBase {
        using _bnet_ConnectionInfo_Server_ctor_3::ConnectionInfoBase::ConnectionInfoBase;
        ~ConnectionInfo();
    };
}

namespace bnet {

// The services the library talks to.
enum class BNetServer {
    Count = 20
};

// src: PDB 1.10.155
// How to reach one server (0xa68 bytes).
typedef _bnet_ConnectionInfo_Server_dtor::ConnectionInfo ConnectionInfo;

void bnet_ConnectionInfo_SetServer_ServerInfo_Protocol_2(const char* apHost, unsigned short ausProtocol, unsigned int auiPort, const char* apPath, ConnectionInfo* apInfo);
void bnet_ConnectionInfo_SetServer_2(const char* apHost, unsigned short ausProtocol, const char* apPath, ConnectionInfo* apInfo);

// One server as the configuration gives it (0x230 bytes).
struct ServerInfoEntry {
    char acHost[0x110];                     // 0x000
    char acName[0x100];                     // 0x110
    unsigned short usProtocol;              // 0x210
    unsigned int uiPort;                    // 0x214
    bool bHasPort;                          // 0x218
    unsigned char m_219[0x230 - 0x219];
};

// src: PDB 1.10.155
struct ServerInfo {
    unsigned char m_00[0x10];               // 0x00
    ServerInfoEntry kServers[20];           // 0x10
};

// The connection of every server, made from the configuration.
class ServerConnections {
public:
    explicit ServerConnections(const ServerInfo& arInfo);

private:
    ConnectionInfo m_kServers[20];
};

}   // namespace bnet

using namespace bnet;

// src: reasoned name 0x142643e10: makes the connection of every server from the configuration (ConnectionInfo.cpp).
ServerConnections::ServerConnections(const ServerInfo& arInfo)
{
    for (unsigned __int64 i = 0; i < static_cast<unsigned __int64>(BNetServer::Count); ++i) {
        const ServerInfoEntry& kEntry = arInfo.kServers[i];
        BNetServer server = static_cast<BNetServer>(i);
        if (kEntry.bHasPort) {
            unsigned int uiPort = kEntry.uiPort;
            unsigned short usProtocol = kEntry.usProtocol;
#line 200 "src\\network\\ConnectionInfo.cpp"
            assert(static_cast< int >( server ) >= 0 && server < BNetServer::Count);
            ConnectionInfo& kInfo = m_kServers[static_cast<int>(server)];
            FixedWString* pName = &kInfo.m_name;
            pName->AssignChar(kEntry.acName, bnet_impl_StringUtil_CodePointLength_char(kEntry.acName) + 1);
            bnet_ConnectionInfo_SetServer_ServerInfo_Protocol_2(kEntry.acHost, usProtocol, uiPort, str_empty, &kInfo);
        } else {
            unsigned short usProtocol = kEntry.usProtocol;
#line 195 "src\\network\\ConnectionInfo.cpp"
            assert(static_cast< int >( server ) >= 0 && server < BNetServer::Count);
            ConnectionInfo& kInfo = m_kServers[static_cast<int>(server)];
            FixedWString* pName = &kInfo.m_name;
            pName->AssignChar(kEntry.acName, bnet_impl_StringUtil_CodePointLength_char(kEntry.acName) + 1);
            bnet_ConnectionInfo_SetServer_2(kEntry.acHost, usProtocol, str_empty, &kInfo);
        }
    }
}
}   // namespace ns_bnet_ConnectionInfo_ctor_ServerInfo

// @f4 0x142644610
namespace ns_bnet_ConnectionInfo_operator_assign {
namespace std {
struct _Container_base0 {
    __declspec(dllimport) void _Orphan_all();
    __declspec(dllimport) void _Swap_all(_Container_base0 &);
};
} // namespace std

extern void (*bnet_impl_detail_ToValue_ctor_helper)(void *);
struct WideBuffer {
    wchar_t *begin, *end, *limit;
    size_t capacity() const { return limit - begin; }
    void clear() { end = begin; }
    void take(WideBuffer &other) {
        if (this != &other) {
            if (begin) {
                bnet_impl_detail_ToValue_ctor_helper(begin);
                begin = 0;
                end = 0;
                limit = 0;
            }
            begin = other.begin;
            end = other.end;
            limit = other.limit;
            other.begin = 0;
            other.end = 0;
            other.limit = 0;
        }
    }
};

struct ByteBuffer : std::_Container_base0 {
    char *begin, *end, *limit;
    size_t capacity() const { return limit - begin; }
    void clear() {
        _Orphan_all();
        end = begin;
    }
    void take(ByteBuffer &other) {
        if (this != &other) {
            if (begin) {
                _Orphan_all();
                bnet_impl_detail_ToValue_ctor_helper(begin);
                begin = 0;
                end = 0;
                limit = 0;
            }
            _Swap_all(other);
            begin = other.begin;
            end = other.end;
            limit = other.limit;
            other.begin = 0;
            other.end = 0;
            other.limit = 0;
        }
    }
};
template <class T, class Buffer, unsigned N> struct InlineString {
    Buffer buffer;
    size_t length;
    T local[N];
    void clear() {
        length = 0;
        local[0] = 0;
        buffer.clear();
    }
    void assign(const T *data, size_t size);
    void take(InlineString &other) {
        clear();
        if (other.buffer.capacity() > 0) {
            buffer.take(other.buffer);
            length = other.length;
        } else {
            assign(other.local, other.length);
        }
        other.clear();
    }
};
typedef InlineString<wchar_t, WideBuffer, 128> WideString;
typedef InlineString<char, ByteBuffer, 2048> ByteString;
extern void bnet_impl_detail_FixedString_Append_wchar_t_128(WideString *, const wchar_t *, size_t);
extern void bnet_impl_detail_FixedString_Append_2048_uint64(ByteString *, const char *, size_t);
template <> inline void WideString::assign(const wchar_t *data, size_t size) {
    bnet_impl_detail_FixedString_Append_wchar_t_128(this, data, size);
}
template <> inline void ByteString::assign(const char *data, size_t size) {
    bnet_impl_detail_FixedString_Append_2048_uint64(this, data, size);
}
struct Record {
    WideString first, second;
    unsigned short category;
    unsigned char flags;
    unsigned id;
    ByteString text;
    Record &operator=(Record &&other) {
        first.take(other.first);
        second.take(other.second);
        category = other.category;
        flags = other.flags;
        id = other.id;
        text.take(other.text);
        return *this;
    }
};
struct RecordTable {
    Record records[20];
};
RecordTable *bnet_ConnectionInfo_operator_assign(RecordTable *dest, RecordTable *source) {
    for (size_t i = 21; i > 1; --i) {
        dest->records[21 - i] = static_cast<Record &&>(source->records[21 - i]);
    }
    return dest;
}
}   // namespace ns_bnet_ConnectionInfo_operator_assign

// @f4 0x142644930
namespace ns_bnet_ConnectionInfo_operator_assign_2 {
class FixedString
{
public:
    void Append(const char* a_str, size_t a_len);

    const char* c_str() const { return end != data ? data : inlineBuffer; }

    FixedString& operator=(const FixedString& a_rhs)
    {
        length = 0;
        inlineBuffer[0] = 0;
        cursor = data;
        Append(a_rhs.c_str(), a_rhs.length);
        return *this;
    }

    char* data;                // 00
    char* cursor;              // 08
    char* end;                 // 10
    size_t length;             // 18
    char inlineBuffer[0x800];  // 20
};

struct FixedWString;
void bnet_impl_detail_FixedString_Append_wchar_t_128(FixedWString* a_this, const wchar_t* a_str, size_t a_len);

struct FixedWString
{
    size_t capacity() const { return end - data; }
    bool usesHeap() const { return capacity() > 0; }
    const wchar_t* c_str() const { return usesHeap() ? data : inlineBuffer; }

    FixedWString& operator=(const FixedWString& a_rhs)
    {
        length = 0;
        inlineBuffer[0] = 0;
        cursor = data;
        bnet_impl_detail_FixedString_Append_wchar_t_128(this, a_rhs.c_str(), a_rhs.length);
        return *this;
    }

    wchar_t* data;              // 00
    wchar_t* cursor;            // 08
    wchar_t* end;               // 10
    size_t length;              // 18
    wchar_t inlineBuffer[0x80]; // 20
};

struct Entry
{
    Entry& operator=(const Entry& a_rhs)
    {
        first = a_rhs.first;
        second = a_rhs.second;
        unk240 = a_rhs.unk240;
        unk242 = a_rhs.unk242;
        unk244 = a_rhs.unk244;
        third = a_rhs.third;
        return *this;
    }

    FixedWString first;   // 000
    FixedWString second;  // 120
    uint16_t unk240;      // 240
    uint8_t unk242;       // 242
    uint32_t unk244;      // 244
    FixedString third;    // 248
};

struct EntryTable
{
    EntryTable& operator=(const EntryTable& a_rhs);

    Entry entries[20];
};

// src: reasoned name (copy assignment: copies each of the 20 entries, returns *this)
EntryTable& EntryTable::operator=(const EntryTable& a_rhs)
{
    for (unsigned short i = 0; i < 20; ++i)
        entries[i] = a_rhs.entries[i];
    return *this;
}
}   // namespace ns_bnet_ConnectionInfo_operator_assign_2

// @f4 0x1426453a0
namespace ns_bnet_ConnectionInfo_DoSetServer {
// src: string in the exe ("server < BNetServer::Count" assertion in src\network\ConnectionInfo.cpp)
namespace BNetServer
{
    enum Type
    {
        Count = 20
    };
}

struct ServerEndpoint;

size_t bnet_impl_StringUtil_CodePointLength_char(const char* string);                                              // string length
void bnet_impl_FixedWString_128_1_1_bnet_impl_StdAllocator_wchar_t_Set_uint64(void* buffer, const char* string, size_t size);                   // copies a string into a buffer
void bnet_ConnectionInfo_SetServer_2(const char* url, uint16_t port, const char* extra, ServerEndpoint* endpoint);  // parses the URL into the endpoint

extern const wchar_t str_static_cast_int_server[];  // L"static_cast< int >( server ) >= 0 && server < BNetServer::Count"
extern const wchar_t str_src_network_ConnectionInfo_cpp[];  // L"src\\network\\ConnectionInfo.cpp"

// src: string in the exe (src\network\ConnectionInfo.cpp)
class ConnectionInfo
{
public:
    void SetServer(BNetServer::Type server, const char* url, const char* name, uint16_t port, const char* extra);
};

// One 0xA68-byte endpoint record per server.
struct ServerEndpoint
{
    void* GetName() { return this + 0x120; }
};

// reasoned name: fills in the endpoint record of one Bethesda.net server
void ConnectionInfo::SetServer(BNetServer::Type server, const char* url, const char* name, uint16_t port, const char* extra)
{
    if (!(static_cast< int >( server ) >= 0 && server < BNetServer::Count))
        _wassert(str_static_cast_int_server, str_src_network_ConnectionInfo_cpp, 195);
    ServerEndpoint* endpoint = (ServerEndpoint*)(this + (ptrdiff_t)server * 0xA68);
    bnet_impl_FixedWString_128_1_1_bnet_impl_StdAllocator_wchar_t_Set_uint64(endpoint->GetName(), name, bnet_impl_StringUtil_CodePointLength_char(name) + 1);
    bnet_ConnectionInfo_SetServer_2(url, port, extra, endpoint);
}
}   // namespace ns_bnet_ConnectionInfo_DoSetServer

// @f4 0x142645430
namespace ns_bnet_ConnectionInfo_DoSetServer_ServerInfo {
size_t bnet_impl_StringUtil_CodePointLength_char(const char* text);

// A text buffer filled by bnet_impl_FixedWString_128_1_1_bnet_impl_StdAllocator_wchar_t_Set_uint64.
struct TextBuffer {
    void bnet_impl_FixedWString_128_1_1_bnet_impl_StdAllocator_wchar_t_Set_uint64(const char* text, size_t size);
};

// What is known about one of the servers.
struct ServerInfo {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    TextBuffer address;
    uint8_t unk121;
    uint16_t unk122;
    uint32_t unk124;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2A0;
    uint64_t unk2A8;
    uint64_t unk2B0;
    uint64_t unk2B8;
    uint64_t unk2C0;
    uint64_t unk2C8;
    uint64_t unk2D0;
    uint64_t unk2D8;
    uint64_t unk2E0;
    uint64_t unk2E8;
    uint64_t unk2F0;
    uint64_t unk2F8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    uint64_t unk328;
    uint64_t unk330;
    uint64_t unk338;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t unk350;
    uint64_t unk358;
    uint64_t unk360;
    uint64_t unk368;
    uint64_t unk370;
    uint64_t unk378;
    uint64_t unk380;
    uint64_t unk388;
    uint64_t unk390;
    uint64_t unk398;
    uint64_t unk3A0;
    uint64_t unk3A8;
    uint64_t unk3B0;
    uint64_t unk3B8;
    uint64_t unk3C0;
    uint64_t unk3C8;
    uint64_t unk3D0;
    uint64_t unk3D8;
    uint64_t unk3E0;
    uint64_t unk3E8;
    uint64_t unk3F0;
    uint64_t unk3F8;
    uint64_t unk400;
    uint64_t unk408;
    uint64_t unk410;
    uint64_t unk418;
    uint64_t unk420;
    uint64_t unk428;
    uint64_t unk430;
    uint64_t unk438;
    uint64_t unk440;
    uint64_t unk448;
    uint64_t unk450;
    uint64_t unk458;
    uint64_t unk460;
    uint64_t unk468;
    uint64_t unk470;
    uint64_t unk478;
    uint64_t unk480;
    uint64_t unk488;
    uint64_t unk490;
    uint64_t unk498;
    uint64_t unk4A0;
    uint64_t unk4A8;
    uint64_t unk4B0;
    uint64_t unk4B8;
    uint64_t unk4C0;
    uint64_t unk4C8;
    uint64_t unk4D0;
    uint64_t unk4D8;
    uint64_t unk4E0;
    uint64_t unk4E8;
    uint64_t unk4F0;
    uint64_t unk4F8;
    uint64_t unk500;
    uint64_t unk508;
    uint64_t unk510;
    uint64_t unk518;
    uint64_t unk520;
    uint64_t unk528;
    uint64_t unk530;
    uint64_t unk538;
    uint64_t unk540;
    uint64_t unk548;
    uint64_t unk550;
    uint64_t unk558;
    uint64_t unk560;
    uint64_t unk568;
    uint64_t unk570;
    uint64_t unk578;
    uint64_t unk580;
    uint64_t unk588;
    uint64_t unk590;
    uint64_t unk598;
    uint64_t unk5A0;
    uint64_t unk5A8;
    uint64_t unk5B0;
    uint64_t unk5B8;
    uint64_t unk5C0;
    uint64_t unk5C8;
    uint64_t unk5D0;
    uint64_t unk5D8;
    uint64_t unk5E0;
    uint64_t unk5E8;
    uint64_t unk5F0;
    uint64_t unk5F8;
    uint64_t unk600;
    uint64_t unk608;
    uint64_t unk610;
    uint64_t unk618;
    uint64_t unk620;
    uint64_t unk628;
    uint64_t unk630;
    uint64_t unk638;
    uint64_t unk640;
    uint64_t unk648;
    uint64_t unk650;
    uint64_t unk658;
    uint64_t unk660;
    uint64_t unk668;
    uint64_t unk670;
    uint64_t unk678;
    uint64_t unk680;
    uint64_t unk688;
    uint64_t unk690;
    uint64_t unk698;
    uint64_t unk6A0;
    uint64_t unk6A8;
    uint64_t unk6B0;
    uint64_t unk6B8;
    uint64_t unk6C0;
    uint64_t unk6C8;
    uint64_t unk6D0;
    uint64_t unk6D8;
    uint64_t unk6E0;
    uint64_t unk6E8;
    uint64_t unk6F0;
    uint64_t unk6F8;
    uint64_t unk700;
    uint64_t unk708;
    uint64_t unk710;
    uint64_t unk718;
    uint64_t unk720;
    uint64_t unk728;
    uint64_t unk730;
    uint64_t unk738;
    uint64_t unk740;
    uint64_t unk748;
    uint64_t unk750;
    uint64_t unk758;
    uint64_t unk760;
    uint64_t unk768;
    uint64_t unk770;
    uint64_t unk778;
    uint64_t unk780;
    uint64_t unk788;
    uint64_t unk790;
    uint64_t unk798;
    uint64_t unk7A0;
    uint64_t unk7A8;
    uint64_t unk7B0;
    uint64_t unk7B8;
    uint64_t unk7C0;
    uint64_t unk7C8;
    uint64_t unk7D0;
    uint64_t unk7D8;
    uint64_t unk7E0;
    uint64_t unk7E8;
    uint64_t unk7F0;
    uint64_t unk7F8;
    uint64_t unk800;
    uint64_t unk808;
    uint64_t unk810;
    uint64_t unk818;
    uint64_t unk820;
    uint64_t unk828;
    uint64_t unk830;
    uint64_t unk838;
    uint64_t unk840;
    uint64_t unk848;
    uint64_t unk850;
    uint64_t unk858;
    uint64_t unk860;
    uint64_t unk868;
    uint64_t unk870;
    uint64_t unk878;
    uint64_t unk880;
    uint64_t unk888;
    uint64_t unk890;
    uint64_t unk898;
    uint64_t unk8A0;
    uint64_t unk8A8;
    uint64_t unk8B0;
    uint64_t unk8B8;
    uint64_t unk8C0;
    uint64_t unk8C8;
    uint64_t unk8D0;
    uint64_t unk8D8;
    uint64_t unk8E0;
    uint64_t unk8E8;
    uint64_t unk8F0;
    uint64_t unk8F8;
    uint64_t unk900;
    uint64_t unk908;
    uint64_t unk910;
    uint64_t unk918;
    uint64_t unk920;
    uint64_t unk928;
    uint64_t unk930;
    uint64_t unk938;
    uint64_t unk940;
    uint64_t unk948;
    uint64_t unk950;
    uint64_t unk958;
    uint64_t unk960;
    uint64_t unk968;
    uint64_t unk970;
    uint64_t unk978;
    uint64_t unk980;
    uint64_t unk988;
    uint64_t unk990;
    uint64_t unk998;
    uint64_t unk9A0;
    uint64_t unk9A8;
    uint64_t unk9B0;
    uint64_t unk9B8;
    uint64_t unk9C0;
    uint64_t unk9C8;
    uint64_t unk9D0;
    uint64_t unk9D8;
    uint64_t unk9E0;
    uint64_t unk9E8;
    uint64_t unk9F0;
    uint64_t unk9F8;
    uint64_t unkA00;
    uint64_t unkA08;
    uint64_t unkA10;
    uint64_t unkA18;
    uint64_t unkA20;
    uint64_t unkA28;
    uint64_t unkA30;
    uint64_t unkA38;
    uint64_t unkA40;
    uint64_t unkA48;
    uint64_t unkA50;
    uint64_t unkA58;
    uint64_t unkA60;
};

struct Connector;
void* bnet_ConnectionInfo_SetServer_ServerInfo_Protocol_2(Connector* connector, uint16_t port, uint32_t options, void* context, ServerInfo* server);

// The servers of the online service, by number.
struct ConnectionInfo {
    enum { ServerCount = 20 };

    void* DoSetServer(int32_t server, Connector* connector, const char* address, uint16_t port, uint32_t options,
                        void* context);

    ServerInfo servers[ServerCount];
};

// Records the address of one of the servers and starts connecting to it.
void* ConnectionInfo::DoSetServer(int32_t server, Connector* connector, const char* address, uint16_t port,
                                    uint32_t options, void* context)
{
    (void)((static_cast<int>(server) >= 0 && server < ServerCount)
           || (_wassert(L"static_cast< int >( server ) >= 0 && server < BNetServer::Count",
                        L"src\\network\\ConnectionInfo.cpp", 200),
               0));
    ServerInfo* info = &servers[server];
    info->address.bnet_impl_FixedWString_128_1_1_bnet_impl_StdAllocator_wchar_t_Set_uint64(address, bnet_impl_StringUtil_CodePointLength_char(address) + 1);
    return bnet_ConnectionInfo_SetServer_ServerInfo_Protocol_2(connector, port, options, context, info);
}
}   // namespace ns_bnet_ConnectionInfo_DoSetServer_ServerInfo

// @f4 0x1426454e0
namespace ns_bnet_ConnectionInfo_GetServer {
enum class BNetServer : int32_t
{
    Count = 20
};

struct ConnectionInfo
{
    uint8_t connectionState[0xa68];
};

ConnectionInfo* bnet_ConnectionInfo_GetServer(ConnectionInfo* entries, BNetServer server)
{
    if (!(static_cast<int32_t>(server) >= 0 && server < BNetServer::Count))
    {
        _wassert(L"static_cast< int >( server ) >= 0 && server < BNetServer::Count", L"src\\network\\ConnectionInfo.cpp", 136);
    }
    return entries + static_cast<int32_t>(server);
}
}   // namespace ns_bnet_ConnectionInfo_GetServer

// @f4 0x142645560
namespace ns_bnet_ConnectionInfo_MoveServer {
extern "C" void* imp_wassert;
extern "C" const char str_src_network_ConnectionInfo_cpp[];
extern "C" const char str_static_cast_int_server[];

extern "C" uint8_t* bnet_ConnectionInfo_MoveServer(uint8_t* self, int32_t index)
{
    int32_t idx = index;
    if ((uint32_t)idx > 0x13) {
        typedef void (__cdecl *WassertFn)(const char*, const char*, uint32_t);
        reinterpret_cast<WassertFn>(imp_wassert)(str_static_cast_int_server, str_src_network_ConnectionInfo_cpp, 0x83);
    }
    return self + (int64_t)idx * 0xA68;
}
}   // namespace ns_bnet_ConnectionInfo_MoveServer

// @f4 0x1426457d0
extern "C" uint64_t bnet_impl_StringUtil_CodePointLength_char(void* self);
extern "C" void bnet_impl_FixedWString_128_1_1_bnet_impl_StdAllocator_wchar_t_Set_uint64(void* self, void* a, uint64_t b);
extern "C" void bnet_ConnectionInfo_SetServer_2(void* self, uint16_t a, void* b, void* c);

extern "C" void bnet_ConnectionInfo_SetServer(void* self, void* a, uint16_t b, void* c, void* d)
{
    uint64_t len = bnet_impl_StringUtil_CodePointLength_char(a);
    bnet_impl_FixedWString_128_1_1_bnet_impl_StdAllocator_wchar_t_Set_uint64(static_cast<uint8_t*>(d) + 0x120, a, len + 1);
    bnet_ConnectionInfo_SetServer_2(self, b, c, d);
}

// @f4 0x142645850
namespace ns_bnet_ConnectionInfo_SetServer_ServerInfo_Protocol {
struct FormatArguments;
struct FormatBuffer
{
    char* begin;
    char* end;
    char* limit;
    size_t length;
    char inlineStorage[256];
};

struct FormatState
{
    FormatBuffer output;
    FormatBuffer source;
};

size_t bnet_impl_StringUtil_CodePointLength_char(const char* text);
void bnet_impl_FixedWString_128_1_1_bnet_impl_StdAllocator_wchar_t_Set_uint64(FormatBuffer* buffer, const char* text, size_t count);
void bnet_ConnectionInfo_SetServer_ServerInfo_Protocol_2(const char* format, uint16_t flags, uint32_t mode,
                  const FormatArguments* arguments, FormatState* state);

void bnet_ConnectionInfo_SetServer_ServerInfo_Protocol(const char* format, const char* source, uint16_t flags,
                  uint32_t mode, const FormatArguments* arguments, FormatState* state)
{
    const size_t length = bnet_impl_StringUtil_CodePointLength_char(source);
    bnet_impl_FixedWString_128_1_1_bnet_impl_StdAllocator_wchar_t_Set_uint64(&state->source, source, length + 1);
    return bnet_ConnectionInfo_SetServer_ServerInfo_Protocol_2(format, flags, mode, arguments, state);
}
}   // namespace ns_bnet_ConnectionInfo_SetServer_ServerInfo_Protocol

// @f4 0x1426458d0
namespace ns_bnet_ConnectionInfo_SetServer_2 {

extern void* bnet_ConnectionInfo_HTTP_PREFIX;
extern void* bnet_ConnectionInfo_HTTPS_PREFIX;
extern void* bnet_ConnectionInfo_WS_PREFIX;
extern void* bnet_ConnectionInfo_WSS_PREFIX;

extern "C" uint64_t bnet_impl_StringUtil_CodePointLength_char(uint64_t obj);
extern "C" uint32_t bnet_impl_StringUtil_Compare_char_uint64(uint64_t obj, const void* key, uint32_t size);
extern "C" void bnet_UrlUtil_FindDomain_char(void* dst, void* src);
extern "C" void bnet_UrlUtil_FindProtocol_char(void* dst, void* src);
extern "C" void bnet_impl_detail_FixedString_Append_char_2048(void* obj, uint64_t value);
extern "C" void bnet_impl_FixedWString_128_1_1_bnet_impl_StdAllocator_wchar_t_Set_uint64(uint64_t obj, uint64_t a2, uint64_t a3);

// The sub-object at +0x248 that bnet_impl_detail_FixedString_Append_char_2048 fills; fields are named by their offsets.
struct bnet_ConnectionInfo_SetServer_2_Block
{
    uint64_t field00;
    uint64_t field08;
    uint8_t pad10[8];
    uint64_t field18;
    uint8_t field20;
};

struct bnet_ConnectionInfo_SetServer_2_Target
{
    uint8_t pad00[0x240];
    uint16_t field240;
    uint8_t field242;
    uint8_t pad243;
    uint32_t field244;
    bnet_ConnectionInfo_SetServer_2_Block block248;
};

// src: PC_PDB_2019 0x1426458d0
void bnet_ConnectionInfo_SetServer_2(uint64_t obj, uint16_t value, uint64_t arg3, bnet_ConnectionInfo_SetServer_2_Target* target)
{
    uint64_t result[2];
    uint64_t count;
    uint32_t status;

    {
        uint64_t pair[2];
        pair[0] = obj;
        pair[1] = bnet_impl_StringUtil_CodePointLength_char(obj);
        bnet_UrlUtil_FindProtocol_char(result, pair);
    }
    count = result[1];

    if (count == 0)
    {
        bnet_ConnectionInfo_SetServer_2_Block* block = &target->block248;
        target->field240 = value;
        target->field244 = (uint32_t)count;
        target->field242 = (uint8_t)count;
        block->field18 = count;
        block->field20 = (uint8_t)count;
        block->field08 = block->field00;
        bnet_impl_detail_FixedString_Append_char_2048(block, arg3);

        status = bnet_impl_StringUtil_Compare_char_uint64(obj, bnet_ConnectionInfo_HTTPS_PREFIX, 8);
        if (status == 0)
            target->field242 = 1;

        uint64_t pair[2];
        pair[0] = obj;
        pair[1] = bnet_impl_StringUtil_CodePointLength_char(obj);
        uint64_t out[2];
        bnet_UrlUtil_FindDomain_char(out, pair);
        bnet_impl_FixedWString_128_1_1_bnet_impl_StdAllocator_wchar_t_Set_uint64((uint64_t)target, out[0], out[1]);
        return;
    }

    if (count >= 4)
    {
        status = bnet_impl_StringUtil_Compare_char_uint64(result[0], bnet_ConnectionInfo_HTTP_PREFIX, 4);
        if (status != 0)
            count = result[1];
        else
        {
            bnet_ConnectionInfo_SetServer_2_Block* block = &target->block248;
            target->field240 = value;
            target->field244 = 0;
            target->field242 = 0;
            block->field18 = 0;
            block->field20 = 0;
            block->field08 = block->field00;
            bnet_impl_detail_FixedString_Append_char_2048(block, arg3);
            status = bnet_impl_StringUtil_Compare_char_uint64(obj, bnet_ConnectionInfo_HTTPS_PREFIX, 8);
            if (status == 0)
                target->field242 = 1;

            uint64_t pair[2];
            uint64_t src[2];
            src[0] = obj;
            src[1] = bnet_impl_StringUtil_CodePointLength_char(obj);
            bnet_UrlUtil_FindDomain_char(pair, src);
            bnet_impl_FixedWString_128_1_1_bnet_impl_StdAllocator_wchar_t_Set_uint64((uint64_t)target, pair[0], pair[1]);
            return;
        }
    }

    if (count >= 2)
    {
        status = bnet_impl_StringUtil_Compare_char_uint64(result[0], bnet_ConnectionInfo_WS_PREFIX, 2);
        if (status == 0)
        {
            bnet_ConnectionInfo_SetServer_2_Block* block = &target->block248;
            target->field242 = (uint8_t)status;
            target->field240 = value;
            target->field244 = 1;
            block->field18 = 0;
            block->field20 = 0;
            block->field08 = block->field00;
            bnet_impl_detail_FixedString_Append_char_2048(block, arg3);
            status = bnet_impl_StringUtil_Compare_char_uint64(obj, bnet_ConnectionInfo_WSS_PREFIX, 6);
            if (status == 0)
                target->field242 = 1;

            uint64_t pair[2];
            uint64_t src[2];
            src[0] = obj;
            src[1] = bnet_impl_StringUtil_CodePointLength_char(obj);
            bnet_UrlUtil_FindDomain_char(pair, src);
            bnet_impl_FixedWString_128_1_1_bnet_impl_StdAllocator_wchar_t_Set_uint64((uint64_t)target, pair[0], pair[1]);
        }
    }
}
}   // namespace ns_bnet_ConnectionInfo_SetServer_2

// @f4 0x142645ad0
namespace ns_bnet_ConnectionInfo_SetServer_ServerInfo_Protocol_2 {
struct Target {
    uint8_t unk000[0x240];
    uint16_t field240;
    uint8_t field242;
    uint8_t unk243;
    uint32_t field244;
    uint8_t unk248[0x18];
    uint64_t field260;
    uint8_t field268;
};

struct Object {
    uint64_t first;
    uint64_t second;
};

extern void* bnet_ConnectionInfo_WSS_PREFIX;
extern void* bnet_ConnectionInfo_HTTPS_PREFIX;

void bnet_impl_detail_FixedString_Append_char_2048(void* part, void* arg);
int bnet_impl_StringUtil_Compare_char_uint64(void* obj, void* str, int len);
void* bnet_impl_StringUtil_CodePointLength_char(void* obj);
void bnet_UrlUtil_FindDomain_char(Object* out, Object* in);
void bnet_impl_FixedWString_128_1_1_bnet_impl_StdAllocator_wchar_t_Set_uint64(Target* target, uint64_t a, uint64_t b);

void bnet_ConnectionInfo_SetServer_ServerInfo_Protocol_2(void* obj, uint16_t a, int mode, void* arg, Target* target)
{
    void* part = &target->unk248[0];

    target->field240 = a;
    target->field244 = mode;
    target->field242 = 0;

    uint64_t* header = (uint64_t*)part;
    header[3] = 0;
    ((uint8_t*)part)[0x20] = 0;
    header[1] = header[0];

    bnet_impl_detail_FixedString_Append_char_2048(part, arg);

    switch (mode) {
    case 0:
        if (!bnet_impl_StringUtil_Compare_char_uint64(obj, bnet_ConnectionInfo_HTTPS_PREFIX, 8))
            target->field242 = 1;
        break;
    case 1:
        if (!bnet_impl_StringUtil_Compare_char_uint64(obj, bnet_ConnectionInfo_WSS_PREFIX, 6))
            target->field242 = 1;
        break;
    }

    Object in;
    in.first = (uint64_t)obj;
    in.second = (uint64_t)bnet_impl_StringUtil_CodePointLength_char(obj);

    Object out;
    bnet_UrlUtil_FindDomain_char(&out, &in);
    bnet_impl_FixedWString_128_1_1_bnet_impl_StdAllocator_wchar_t_Set_uint64(target, out.first, out.second);
}
}   // namespace ns_bnet_ConnectionInfo_SetServer_ServerInfo_Protocol_2
