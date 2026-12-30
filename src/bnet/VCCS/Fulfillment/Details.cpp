// Functions of bnet/VCCS/Fulfillment/Details in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <xmmintrin.h>
#include <utility>
#include <memory>
#include <vector>
#include <stdint.h>
#include <algorithm>
#include <cstring>

// @f4 0x142611d20
namespace ns_bnet_VCCS_Fulfillment_Details_ctor {
// Copies a tagged record: copies the tag at +0x238, then constructs the payload in place
// depending on the tag (0 = default payload, 1 = string-record copy, max = nothing). Returns this.
// src: names from shared map: StringRecord copy ctor; reasoned: Record, Empty_bnet_VCCS_Fulfillment_Entitlement_ctor, bnet_VCCS_Fulfillment_Details_ctor
struct StringRecord {
    __int64 data[71];
    StringRecord(const StringRecord& o);
    ~StringRecord();
};
struct Empty_bnet_VCCS_Fulfillment_Entitlement_ctor {
    Empty_bnet_VCCS_Fulfillment_Entitlement_ctor();
    ~Empty_bnet_VCCS_Fulfillment_Entitlement_ctor();
};
struct Record {
    __int64 data[71];
    int tag;
    void make_empty() { Empty_bnet_VCCS_Fulfillment_Entitlement_ctor* p = (Empty_bnet_VCCS_Fulfillment_Entitlement_ctor*)this; ::new (p) Empty_bnet_VCCS_Fulfillment_Entitlement_ctor(); }
    void make_string(const Record& o) { StringRecord* p = (StringRecord*)this; ::new (p) StringRecord(*(const StringRecord*)&o); }
};

Record* bnet_VCCS_Fulfillment_Details_ctor(Record* self, const Record& o)
{
    self->tag = o.tag;
    if (self->tag != 0x7fffffff) {
        switch (self->tag) {
        case 0:
            self->make_empty();
            break;
        case 1:
            self->make_string(o);
            break;
        }
    }
    return self;
}
}   // namespace ns_bnet_VCCS_Fulfillment_Details_ctor

// @f4 0x142611d80
namespace ns_bnet_VCCS_Fulfillment_Details_ctor_2 {
// Copies a tagged record: copies the tag at +0x238, then constructs the payload in place
// depending on the tag (0 = default payload, 1 = string-record copy, max = nothing). Returns this.
// src: names from shared map: StringRecord copy ctor; reasoned: Record, Empty_bnet_VCCS_Fulfillment_Entitlement_ctor, bnet_VCCS_Fulfillment_Details_ctor_2
struct StringRecord {
    __int64 data[71];
    StringRecord(const StringRecord& o);
    ~StringRecord();
};
struct Empty_bnet_VCCS_Fulfillment_Entitlement_ctor {
    Empty_bnet_VCCS_Fulfillment_Entitlement_ctor();
    ~Empty_bnet_VCCS_Fulfillment_Entitlement_ctor();
};
struct Record {
    __int64 data[71];
    int tag;
    void make_empty() { Empty_bnet_VCCS_Fulfillment_Entitlement_ctor* p = (Empty_bnet_VCCS_Fulfillment_Entitlement_ctor*)this; ::new (p) Empty_bnet_VCCS_Fulfillment_Entitlement_ctor(); }
    void make_string(const Record& o) { StringRecord* p = (StringRecord*)this; ::new (p) StringRecord(*(const StringRecord*)&o); }
};

Record* bnet_VCCS_Fulfillment_Details_ctor_2(Record* self, const Record& o)
{
    self->tag = o.tag;
    if (self->tag != 0x7fffffff) {
        switch (self->tag) {
        case 0:
            self->make_empty();
            break;
        case 1:
            self->make_string(o);
            break;
        }
    }
    return self;
}
}   // namespace ns_bnet_VCCS_Fulfillment_Details_ctor_2

// @f4 0x142612120
namespace ns_bnet_VCCS_Fulfillment_Details_dtor {
struct Details;

__int64 __fastcall bnet_VCCS_Fulfillment_Entitlement_dtor(Details* self);
__int64 __fastcall bnet_VCCS_Currency_Info_dtor(Details* self);

struct Details {
    char pad[0x238];
    int state;
};

// bnet::VCCS::Fulfillment::Details::~Details  // src: PDB 1.10.155
void __fastcall bnet_VCCS_Fulfillment_Details_dtor(Details* self) {
    int state = self->state;
    if (state != 0x7FFFFFFF) {
        switch (state) {
            case 0: bnet_VCCS_Fulfillment_Entitlement_dtor(self); break;
            case 1: bnet_VCCS_Currency_Info_dtor(self); break;
        }
    }
}
}   // namespace ns_bnet_VCCS_Fulfillment_Details_dtor

// @f4 0x142612240
namespace ns_bnet_VCCS_Fulfillment_Details_operator_assign {
// src: reasoned -- tagged record; state at +0x238 selects destructor and
// copy-constructor variants in this assignment operator.
struct Record {
    char m_pad[0x238];
    int  m_state;
};
extern "C" {
    void bnet_VCCS_Fulfillment_Entitlement_dtor(void* p);
    void bnet_VCCS_Currency_Info_dtor(void* p);
}
struct StringRecord {
    char m_pad[0x230];
    StringRecord(const StringRecord& other);
};
namespace bnet_VCCS_Fulfillment_Entitlement_ctor { struct Obj { Obj(const Obj& other); }; }

enum { INVALID_STATE = 0x7fffffff };

Record* bnet_VCCS_Fulfillment_Details_operator_assign(Record* self, const Record* src)
{
    if (self->m_state != INVALID_STATE) {
        switch (self->m_state) {
        case 0: bnet_VCCS_Fulfillment_Entitlement_dtor(self); break;
        case 1: bnet_VCCS_Currency_Info_dtor(self); break;
        }
    }
    int state = src->m_state;
    self->m_state = state;
    if (state != INVALID_STATE) {
        switch (state) {
        case 0: { void* q = self; new (q) bnet_VCCS_Fulfillment_Entitlement_ctor::Obj(*(const bnet_VCCS_Fulfillment_Entitlement_ctor::Obj*)src); (void)q; } break;
        case 1: { void* q = self; new (q) StringRecord(*(const StringRecord*)src); (void)q; } break;
        }
    }
    return self;
}
}   // namespace ns_bnet_VCCS_Fulfillment_Details_operator_assign

// @f4 0x1426122e0
namespace ns_bnet_VCCS_Fulfillment_Details_operator_assign_2 {
// src: reasoned -- tagged record; state at +0x238 selects destructor and
// copy-constructor variants in this assignment operator.
struct Record {
    char m_pad[0x238];
    int  m_state;
};
extern "C" {
    void bnet_VCCS_Fulfillment_Entitlement_dtor(void* p);
    void bnet_VCCS_Currency_Info_dtor(void* p);
}
struct StringRecord {
    char m_pad[0x230];
    StringRecord(const StringRecord& other);
};
namespace bnet_VCCS_Fulfillment_Entitlement_ctor { struct Obj { Obj(const Obj& other); }; }

enum { INVALID_STATE = 0x7fffffff };

Record* bnet_VCCS_Fulfillment_Details_operator_assign_2(Record* self, const Record* src)
{
    if (self->m_state != INVALID_STATE) {
        switch (self->m_state) {
        case 0: bnet_VCCS_Fulfillment_Entitlement_dtor(self); break;
        case 1: bnet_VCCS_Currency_Info_dtor(self); break;
        }
    }
    int state = src->m_state;
    self->m_state = state;
    if (state != INVALID_STATE) {
        switch (state) {
        case 0: { void* q = self; new (q) bnet_VCCS_Fulfillment_Entitlement_ctor::Obj(*(const bnet_VCCS_Fulfillment_Entitlement_ctor::Obj*)src); (void)q; } break;
        case 1: { void* q = self; new (q) StringRecord(*(const StringRecord*)src); (void)q; } break;
        }
    }
    return self;
}
}   // namespace ns_bnet_VCCS_Fulfillment_Details_operator_assign_2
