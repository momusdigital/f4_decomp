#include "f4_common.h"

extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);
void operator delete(void* p) throw();

namespace bnet {

class ExternalAuthInfo
{
public:
    virtual ~ExternalAuthInfo()
    {
        if (m_handle)
        {
            bnet_impl_detail_ToValue_ctor_helper(m_handle);
            m_handle = 0;
            m_size = 0;
            m_capacity = 0;
        }
    }

    void* m_unused;         // 0x08
    void* m_handle;         // 0x10
    void* m_size;           // 0x18
    void* m_capacity;       // 0x20
};

class Base_bnet_AuthenticationFlow_dtor
{
public:
    virtual ~Base_bnet_AuthenticationFlow_dtor() throw();

    char pad08[0x180 - 0x8];
};

class ExternalAuthenticationFlow : public Base_bnet_AuthenticationFlow_dtor
{
public:
    void* bnet_GameAccountExternalAuthenticationFlow_scalar_deleting_dtor(uint32_t flags);

    ExternalAuthInfo m_info;        // 0x180
};

void* ExternalAuthenticationFlow::bnet_GameAccountExternalAuthenticationFlow_scalar_deleting_dtor(uint32_t flags)
{
    this->ExternalAuthenticationFlow::~ExternalAuthenticationFlow();
    if (flags & 1)
        operator delete(this);
    return this;
}

}
