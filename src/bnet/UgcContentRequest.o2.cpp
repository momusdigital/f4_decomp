// Functions of bnet/UgcContentRequest in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <memory>
#include <new>
#include <atomic>

// @f4 0x142629b60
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

// @f4 0x14262a020
extern const char* bnet_UgcContentRequest_ENDPOINT;
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);

// The pointers of a string's storage.
struct TextStorage
{
    char* first;
    char* last;
    char* limit;
    TextStorage() : first(0), last(0), limit(0) {}
    ~TextStorage()
    {
        if (first)
            bnet_impl_detail_ToValue_ctor_helper(first);
    }
};

// bnet::_impl::FixedString<1024, 1, 1, StdAllocator<char>>, named after its destructor.
class bnet_impl_FixedString_1024_1_1_bnet_impl_StdAllocator_char_dtor
{
public:
    bnet_impl_FixedString_1024_1_1_bnet_impl_StdAllocator_char_dtor(const char* text) : length(0)
    {
        local[0] = 0;
        storage.last = storage.first;
        bnet_impl_detail_FixedString_Append_char_1024(text);
    }
    ~bnet_impl_FixedString_1024_1_1_bnet_impl_StdAllocator_char_dtor();

    // Appends text.
    void bnet_impl_detail_FixedString_Append_char_1024(const char* text);

    TextStorage storage;
    uint64_t length;
    char local[1024];
};
typedef bnet_impl_FixedString_1024_1_1_bnet_impl_StdAllocator_char_dtor FixedString1024;

namespace bnet
{
class UgcContentRequest
{
private:
    static FixedString1024 GetQuery(const char* contentId);
};
}

// src: PDB 1.10.155 0x14262a020
FixedString1024 bnet::UgcContentRequest::GetQuery(const char* contentId)
{
    FixedString1024 query(bnet_UgcContentRequest_ENDPOINT);
    query.bnet_impl_detail_FixedString_Append_char_1024(contentId);
    return query;
}
