#include "f4_common.h"

// bnet_SessionValidateRequest_scalar_deleting_dtor -- src: RTTI vftable in the executable; bnet::SessionValidateRequest slot 0.
// Scalar deleting destructor of HttpRequest<Callback<UniquePtr<SessionValidateResult>, HttpResponseInfo> >.

void __cdecl FreeDefaultAlignedAllocation(void* p);

namespace bnet {
namespace detail {

// Base sub-object at +0x0: its destructor is the out-of-line base teardown.
struct RequestBase {
    virtual ~RequestBase();
};

// Destructible sub-object at +0x215d8.
struct bnet_impl_JsonBuilder_dtor_ {
    ~bnet_impl_JsonBuilder_dtor_();

    char m_data[0x1070];
};

} // namespace detail

template <class Callback>
class SessionRequest : public detail::RequestBase {
    char m_pad08[0x215d8 - 0x8];             // padding up to callback holder
    detail::bnet_impl_JsonBuilder_dtor_ m_callback;       // +0x215d8
    void* m_argument;                        // +0x22648
    void (*m_release)(void*);                // +0x22650

public:
    virtual ~SessionRequest()
    {
        if (m_release)
            m_release(m_argument);
        m_argument = 0;
    }
    void operator delete(void* p) { ::FreeDefaultAlignedAllocation(p); }
};

class SessionValidateCallback;

// Emits the scalar deleting destructor.
template class SessionRequest<SessionValidateCallback>;

} // namespace bnet
