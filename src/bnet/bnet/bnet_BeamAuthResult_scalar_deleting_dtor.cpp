#include "f4_common.h"

// bnet_BeamAuthResult_scalar_deleting_dtor: scalar deleting destructor for Callback
// src: reasoned

void __cdecl FreeDefaultAlignedAllocation(void* p);

namespace bnet {

struct CallbackOwnedPointer {
    void* m_ptr;
    void (*m_deleter)(void*);

    ~CallbackOwnedPointer() {
        if (m_deleter) {
            m_deleter(m_ptr);
        }
        m_ptr = 0;
    }
};

class Callback {
    CallbackOwnedPointer m_ptr0;
    CallbackOwnedPointer m_ptr1;

public:
    void operator delete(void* p) {
        ::FreeDefaultAlignedAllocation(p);
    }
};

template<class T> void trigger(T* p) {
    delete p;
}

template void trigger<Callback>(Callback*);

} // namespace bnet
