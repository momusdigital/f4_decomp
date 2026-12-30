#include "f4_common.h"

// src: PDB 1.10.155 ServerInfo::SetServer
extern wchar_t str_src_ServerInfo_cpp[];
extern wchar_t str_static_cast_int_server[];
extern "C" __declspec(dllimport) void __cdecl _wassert(const wchar_t*, const wchar_t*, unsigned int);

extern "C" const char* bnet_impl_StringUtil_FindString_2(const char*, const char*);
extern "C" const char* bnet_EndpointRootPath(int, int);

namespace bnet {

class ServerInfo;

namespace _impl {
template <class T>
class StdAllocator {};
namespace _detail {
template <class T, unsigned N, unsigned M, bool B, class A>
class FixedString {
    uint64_t unk00;
    uint64_t unk08;
    char text[256];
    void Append(const char* str);
    friend class ::bnet::ServerInfo;
};
}
}

enum BNetServer {};


template <class T, bool B>
class Optional {
public:
    T value;
    bool hasValue;
    uint8_t unk05;
    uint8_t unk06;
    uint8_t unk07;
    Optional(const Optional& other);
    ~Optional()
    {
        if (hasValue)
            hasValue = false;
    }
    Optional& operator=(const Optional& other)
    {
        if (hasValue) {
            if (other.hasValue) {
                value = other.value;
                return *this;
            }
            hasValue = false;
            return *this;
        } else if (other.hasValue) {
            value = other.value;
            hasValue = true;
        }
        return *this;
    }
};

class ServerInfo {
public:
    struct Protocol {
        uint32_t raw;
        Protocol& operator=(const Protocol& other)
        {
            raw = other.raw;
            return *this;
        }
    };
    typedef _impl::_detail::FixedString<char, 256, 0, 1, _impl::StdAllocator<char> > String;
    struct Entry {
        String name;
        String server;
        uint16_t code;
        uint16_t unk222;
        Optional<Protocol, false> info;
        uint32_t unk22c;
    };
    Entry entries[20];
    void SetServer(int server, const char* name1, const char* name2,
                   uint16_t code, Optional<Protocol, false> info, bool resolve);
};

void ServerInfo::SetServer(int server, const char* name1, const char* name2,
                           uint16_t code, Optional<Protocol, false> info, bool resolve)
{
    if ((unsigned int)server > 0x13)
        _wassert(str_static_cast_int_server, str_src_ServerInfo_cpp, 40);

    int64_t idx = server;
    entries[idx].name.unk08 = 0;
    entries[idx].name.text[0] = 0;
    entries[idx].name.Append(name1);

    String& target = entries[idx].server;
    target.unk08 = 0;
    target.text[0] = 0;
    target.Append(name2);

    entries[idx].code = code;
    entries[idx].info = info;

    if (resolve) {
        int special = bnet_impl_StringUtil_FindString_2(name1, "bnet.run") ||
            bnet_impl_StringUtil_FindString_2(name1, "api.bethesda.net");
        const char* resolved = bnet_EndpointRootPath((int)idx, (unsigned char)special);
        target.unk08 = 0;
        target.text[0] = 0;
        target.Append(resolved);
    }
}

}
