// Functions of bnet/CMS in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <memory>
#include <vector>
#include <stdexcept>
#include <stdarg.h>
#include <stdint.h>

// @f4 0x142613ea0
// src: reasoned CmsListMessagesRequest wrapper 0x142613ea0
struct RequestOwner
{
    void* m_object;
    void (*m_deleter)(void*);
    ~RequestOwner()
    {
        if (m_deleter)
            m_deleter(m_object);
        m_object = 0;
    }
};

struct AllocatorTag
{
    AllocatorTag() {}
};

namespace bnet
{
    class AsyncOperationProxy
    {
    public:
        void* m_observer;
        ~AsyncOperationProxy();
    };
}

struct RequestManager
{
    bnet::AsyncOperationProxy bnet_Network_Push(const RequestOwner& a_request);
};

class CmsListMessagesRequest
{
public:
    CmsListMessagesRequest(void* a_tag, int a_product, int a_type, int a_count, void* a_callback);
};

struct MemoryFiveArgs
{
    template <class T, class A, class B, class C, class D, class E>
    static T* PlacementNew(void* a_memory, A a_first, B a_second, C a_third, D a_fourth, E a_fifth)
    {
        return ::new (a_memory) T(a_first, a_second, a_third, a_fourth, a_fifth);
    }
};

extern void* (*bnet_impl_Memory_s_allocator)(unsigned long long a_size);
extern RequestManager* bnet_g_bnet;

int bnet_GetCurrentPlatform();
RequestOwner bnet_impl_UniquePtrFactory_Create_bnet_BaseHttpRequest(void* a_object);

bnet::AsyncOperationProxy bnet_CMS_ListMessages(int a_type, int a_count, void* a_callback)
{
    AllocatorTag tag;
    int product = bnet_GetCurrentPlatform();
    return bnet_g_bnet->bnet_Network_Push(bnet_impl_UniquePtrFactory_Create_bnet_BaseHttpRequest(MemoryFiveArgs::PlacementNew<CmsListMessagesRequest, void*, int, int, int, void*>(bnet_impl_Memory_s_allocator(0x22668), &tag, product, a_type, a_count, a_callback)));
}

// @f4 0x142693bf0
extern "C" {
    void operator_delete_BGSAIWorldLocation(void* p);
}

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

    virtual ~HttpRequest() {
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor(HttpRequest* p, unsigned int flags) {
    p->HttpRequest::~HttpRequest();
    if (flags & 1) {
        operator_delete_BGSAIWorldLocation(p);
    }
    return p;
}

// @f4 0x142693c70
void bnet_CMS_Message_dtor(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* bnet_CMS_Message_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    bnet_CMS_Message_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}

// @f4 0x1426941f0
// Counts a value down and answers 0 however it gets here: every way out of this function gives the same
// answer, so the run-down itself is all the work that is left, and what it counts down to is not returned.
// The count is asked about at each step - before spending anything, after the first two units are spent,
// and once more after the last unit is taken - and the last of those asks answers the same as the others.
// Nothing in the executable names this function and nothing refers to it, so it keeps its placeholder name.
unsigned int bnet_CMS_GetCMSPlatform(unsigned int count)
{
    if (count == 0)
    {
        return 0;
    }

    // Two units spent, each one checked as it goes.
    if (--count == 0 || --count == 0)
    {
        return 0;
    }

    if (count == 0)
    {
        return 0;
    }

    return 0;
}
