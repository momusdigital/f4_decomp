#include "f4_common.h"

// bnet_VCCS_Fulfillment_Item_scalar_deleting_dtor: scalar deleting destructor of the bnet HTTP request element.
// src: sibling teardown disassembly

void __cdecl FreeDefaultAlignedAllocation(void* p);
extern "C" void bnet_VCCS_Fulfillment_Details_dtor(void*) throw(...);
extern "C" { extern void (*const bnet_impl_detail_ToValue_ctor_helper)(void*); }

namespace bnet {

struct PtrTriple {
    void* m_ptr08;
    void* m_ptr10;
    void* m_ptr18;
    ~PtrTriple() {
        if (m_ptr08) {
            bnet_impl_detail_ToValue_ctor_helper(m_ptr08);
            m_ptr08 = 0;
            m_ptr10 = 0;
            m_ptr18 = 0;
        }
    }
};

struct FieldGuard {
    char m_pad[0x20];
    ~FieldGuard() { bnet_VCCS_Fulfillment_Details_dtor(this); }
};

struct FlagGuard {
    char m_flag;
    char m_pad[7];
    ~FlagGuard() { if (m_flag) m_flag = 0; }
};

class RequestElement {
    char       m_pad00[8];
    PtrTriple  m_ptrs;
    char       m_pad20[0x38 - 0x20];
    FieldGuard m_field;
    char       m_pad58[0x290 - 0x58];
    FlagGuard  m_flag;

public:
    void operator delete(void* p) { ::FreeDefaultAlignedAllocation(p); }
};

template <class T> void trigger(T* p) { delete p; }
template void trigger<RequestElement>(RequestElement*);

} // namespace bnet
