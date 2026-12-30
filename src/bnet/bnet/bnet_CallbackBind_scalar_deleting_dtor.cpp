#include "f4_common.h"

// bnet_CallbackBind_scalar_deleting_dtor_ListLegalDocumentsFlow  // src: reasoned

void FreeDefaultAlignedAllocation(void*);

namespace bnet {

class LegalDocument {};

namespace _impl {
template<class T> class StdAllocator {};
template<class T, int N, int M, class A> class FixedVector {};
}

template<class T> class UniquePtr {
    T* p;
public:
    ~UniquePtr();
};

class HttpResponseInfo {};

class BaseCallback {
public:
    virtual ~BaseCallback() {}
};

template<class T, class U> class Callback : public BaseCallback {
    void* m_pad0;
    void* m_pad1;
    void* m_arg;
    void (*m_fn)(void*);
public:
    virtual ~Callback();
    static void operator delete(void* p) { ::FreeDefaultAlignedAllocation(p); }
};

template<class T, class U> Callback<T,U>::~Callback() {
    if (m_fn) m_fn(m_arg);
    m_arg = 0;
}

} // namespace bnet

template class bnet::Callback<
    bnet::UniquePtr< bnet::_impl::FixedVector<bnet::LegalDocument, 4, 0, bnet::_impl::StdAllocator<bnet::LegalDocument> > >,
    bnet::HttpResponseInfo>;
