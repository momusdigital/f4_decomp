#include "f4_common.h"

// bnet_HttpRequest_scalar_deleting_dtor_VCCS -- src: RTTI vftable in the executable.
// Scalar deleting destructor of
// bnet::HttpRequest<bnet::Callback<bnet::UniquePtr<bnet::CCS::Wallet::PurchaseResult>, bnet::HttpResponseInfo> >

void __cdecl FreeDefaultAlignedAllocation(void* p);

namespace bnet {
class VCCS { public: class Wallet { public: class PurchaseResult {}; }; };
template<class T> class UniquePtr { T* p; };
class HttpResponseInfo {};
template<class T, class U> class Callback {};
}

// out-of-line base destructor binds to bnet_BaseHttpRequest_dtor; primary polymorphic base at offset 0
namespace bnet_BaseHttpRequest_dtor {
struct Base {
    virtual ~Base();
    void __cdecl operator delete(void* p) { ::FreeDefaultAlignedAllocation(p); }
};
}

// member destructor binds to bnet_impl_JsonBuilder_dtor
namespace bnet_impl_JsonBuilder_dtor {
struct Member { ~Member(); };
}

namespace bnet {

template<class T> class HttpRequest : public bnet_BaseHttpRequest_dtor::Base {
    // vptr inherited from Base at offset 0
    char m_pad[0x215d8 - 8];
    bnet_impl_JsonBuilder_dtor::Member m_member;   // offset 0x215d8
    char m_pad2[0x22648 - 0x215d8 - sizeof(bnet_impl_JsonBuilder_dtor::Member)];
    void* m_arg;                      // offset 0x22648
    void (*m_fn)(void*);              // offset 0x22650
public:
    virtual ~HttpRequest()
    {
        if (m_fn)
            m_fn(m_arg);
        m_arg = 0;
    }
};

template class HttpRequest< Callback< UniquePtr<VCCS::Wallet::PurchaseResult>, HttpResponseInfo > >;

} // namespace bnet
