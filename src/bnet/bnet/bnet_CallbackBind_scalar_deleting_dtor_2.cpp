#include "f4_common.h"

// bnet_CallbackBind_scalar_deleting_dtor_VCCS: scalar deleting destructor of
// bnet::Callback<bnet::UniquePtr<bnet::CCS::Wallet::PurchaseResult>, bnet::HttpResponseInfo>
// // src: reasoned

void __cdecl FreeDefaultAlignedAllocation(void* p);

namespace bnet {

class VCCS { public: class Wallet { public: class PurchaseResult {}; }; };

template<class T> class UniquePtr { T* p; };

class HttpResponseInfo {};

class BaseCallback {
public:
    virtual ~BaseCallback() {}
    void __cdecl operator delete(void* p) { ::FreeDefaultAlignedAllocation(p); }
};

template<class T, class U> class Callback : public BaseCallback {
    char m_pad[0x10];
    void* m_arg;
    void (*m_fn)(void*);
protected:
    virtual ~Callback()
    {
        if (m_fn)
            m_fn(m_arg);
        m_arg = 0;
    }
};

template class Callback< UniquePtr<VCCS::Wallet::PurchaseResult>, HttpResponseInfo >;

} // namespace bnet
