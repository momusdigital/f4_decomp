// Functions of bnet/CdpFileInfoRequest in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <xmemory>
#include <vector>
#include <intrin.h>
#include <stdint.h>
#include <type_traits>
#include <utility>
#include <memory>

// @f4 0x14269ab40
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

// @f4 0x14269b570
extern "C" int bnet_ElementNode_GetString(void* json, const char* key, void* out);
extern "C" void bnet_JsonSubString_CopyTo_64_1(void* out, void* src);
extern "C" int bnet_ElementNode_GetInteger(void* json, const char* key, void* out);
extern "C" const char str_sha[];
extern "C" const char str_sha_not_found_in_Json[];
extern "C" const char str_chunk_size[];
extern "C" const char str_chunk_size_not_found_in_Json[];
extern "C" const char str_Negative_chunk_size_found_in_Json[];
extern "C" const char str_index[];

struct Cls {
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30(const char* msg);
};

struct Out {
    uint64_t unk00;
    uint64_t unk08;
};

extern "C" uint64_t bnet_CdpFileInfoRequest_ExtractChunkInfoFromChunkNode(Cls* self, void* json, Out* out)
{
    uint64_t buf[2];
    buf[0] = 0;
    buf[1] = 0;
    if (bnet_ElementNode_GetString(json, str_sha, buf) != 0) {
        self->Unk30(str_sha_not_found_in_Json);
        return 0x2000000000005ULL;
    }
    bnet_JsonSubString_CopyTo_64_1(buf, reinterpret_cast<uint8_t*>(out) + 0x10);
    int chunkSize;
    if (bnet_ElementNode_GetInteger(json, str_chunk_size, &chunkSize) != 0) {
        self->Unk30(str_chunk_size_not_found_in_Json);
        return 0x2000000000005ULL;
    }
    int cs = chunkSize;
    if (cs < 0) {
        self->Unk30(str_Negative_chunk_size_found_in_Json);
        return 0x2000000000006ULL;
    }
    out->unk00 = static_cast<uint64_t>(cs);
    int index;
    if (bnet_ElementNode_GetInteger(json, str_index, &index) != 0) {
        self->Unk30("\"index\" not found in Json");
        return 0x2000000000005ULL;
    }
    int idx = index;
    if (idx < 0) {
        self->Unk30("Negative \"index\" found in Json");
        return 0x2000000000006ULL;
    }
    out->unk08 = static_cast<uint64_t>(idx);
    return 0;
}

// @f4 0x14269ba90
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
class CdpFileInfoRequest
{
private:
    static FixedString256 GetEndpoint(const FixedString32& project, const FixedString32& branch);
};
}

// src: PDB 1.10.155 0x14269ba90
FixedString256 bnet::CdpFileInfoRequest::GetEndpoint(const FixedString32& project, const FixedString32& branch)
{
    FixedString256 path("/cdp-user/projects/");
    path += project;
    path += "/branches/";
    path += branch;
    path += "/tree/.json";
    return path;
}
