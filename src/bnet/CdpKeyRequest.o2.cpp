// Functions of bnet/CdpKeyRequest in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdexcept>
#include <new>
#include <stdint.h>
#include <vector>

// @f4 0x14269d2e0
struct Member {
    ~Member();   // 0x14260c2a0
};

struct Base {
    virtual ~Base();   // 0x14260c030
};

struct HttpRequest : public Base {
    char unk08[0x215d0];
    Member m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest();
};

// src: PDB 1.10.155
HttpRequest::~HttpRequest() {
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}

// @f4 0x14269dd20
namespace bnet
{
    // bnet's free hook (set at startup).
    extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* apMemory);
}

// The length of a text.
size_t bnet_impl_StringUtil_CodePointLength_char(const char* text);

// The pointers of a string's storage (a vector in the original).
struct TextStorage
{
    TextStorage() : first(0), last(0), limit(0) {}
    ~TextStorage()
    {
        if (first)
        {
            bnet::bnet_impl_detail_ToValue_ctor_helper(first);
            first = 0;
            last = 0;
            limit = 0;
        }
    }
    void clear() { last = first; }

    char* first;
    char* last;
    char* limit;
};

// bnet::_impl::FixedString<32, 1, 1, StdAllocator<char>>, read only here.
class FixedString32
{
public:
    const char* c_str() const { return storage.limit - storage.first != 0 ? storage.first : local; }
    size_t length() const { return count; }

private:
    TextStorage storage;
    size_t count;
    char local[32];
};

// bnet::_impl::FixedString<256, 1, 1, StdAllocator<char>>, named after its destructor.
class bnet_impl_FixedString_256_1_1_bnet_impl_StdAllocator_char_dtor
{
public:
    bnet_impl_FixedString_256_1_1_bnet_impl_StdAllocator_char_dtor(const char* text) : count(0)
    {
        local[0] = 0;
        storage.clear();
        bnet_impl_detail_FixedString_Append_256_uint64(text, bnet_impl_StringUtil_CodePointLength_char(text));
    }
    ~bnet_impl_FixedString_256_1_1_bnet_impl_StdAllocator_char_dtor();

    bnet_impl_FixedString_256_1_1_bnet_impl_StdAllocator_char_dtor& operator+=(const char* text)
    {
        bnet_impl_detail_FixedString_Append_256_uint64(text, bnet_impl_StringUtil_CodePointLength_char(text));
        return *this;
    }
    bnet_impl_FixedString_256_1_1_bnet_impl_StdAllocator_char_dtor& operator+=(const FixedString32& other)
    {
        bnet_impl_detail_FixedString_Append_256_uint64(other.c_str(), other.length());
        return *this;
    }

private:
    // Appends a number of characters.
    void bnet_impl_detail_FixedString_Append_256_uint64(const char* text, size_t count);

    TextStorage storage;
    size_t count;
    char local[256];
};
typedef bnet_impl_FixedString_256_1_1_bnet_impl_StdAllocator_char_dtor FixedString256;

namespace bnet
{
class CdpKeyRequest
{
private:
    static FixedString256 GetEndpoint(const FixedString32& project, const FixedString32& branch);
};
}

// src: PDB 1.10.155 0x14269dd20
FixedString256 bnet::CdpKeyRequest::GetEndpoint(const FixedString32& project, const FixedString32& branch)
{
    FixedString256 path("/cdp-user/projects/");
    path += project;
    path += "/branches/";
    path += branch;
    path += "/depots/.json";
    return path;
}
