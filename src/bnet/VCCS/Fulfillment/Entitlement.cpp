// Functions of bnet/VCCS/Fulfillment/Entitlement in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <xmmintrin.h>
#include <utility>
#include <memory>
#include <vector>
#include <stdint.h>
#include <algorithm>
#include <cstring>
#include <stdlib.h>

// @f4 0x142611de0
void bnet_impl_detail_FixedString_Append_80_uint64(void*, const char*, size_t);
void bnet_impl_detail_FixedString_Append_40_uint64(void*, const char*, size_t);
namespace bnet { namespace _impl {
template<class C> class StdAllocator;
namespace _detail {
template<class C, int N, int Grow, int Terminate, class Alloc> class FixedString {
    std::vector<C> storage;
    size_t length;
    C local[N];
    void Append(const C*, size_t);
public:
    FixedString(const FixedString& other) : length(0) {
        local[0] = 0;
        storage.clear();
        const C* data = other.storage.capacity() ? other.storage.data() : other.local;
        if (N == 80) bnet_impl_detail_FixedString_Append_80_uint64(this,data,other.length);
        else if (N == 40) bnet_impl_detail_FixedString_Append_40_uint64(this,data,other.length);
        else Append(data,other.length);
    }
};
template<class C,int N,int Terminate,class Alloc> class FixedString<C,N,0,Terminate,Alloc> {
    Alloc* allocator;
    size_t length;
    C local[N];
    void Append(const C*,size_t);
public:
    FixedString(const FixedString& other) : length(0) {
        local[0] = 0;
        Append(other.local,other.length);
    }
};
}}}
using bnet::_impl::_detail::FixedString;
typedef bnet::_impl::StdAllocator<char> CharAllocator;
struct BnetStringRecord {
    uint64_t id;
    FixedString<char,50,1,1,CharAllocator> name;
    unsigned type;
    FixedString<char,80,1,1,CharAllocator> label;
    FixedString<char,256,0,1,CharAllocator> description;
    FixedString<char,40,1,1,CharAllocator> tag;
    bool enabled, active;
    BnetStringRecord(const BnetStringRecord& other);
};
// src: reasoned from memberwise copy construction of four fixed strings
BnetStringRecord::BnetStringRecord(const BnetStringRecord& other) : id(other.id), name(other.name), type(other.type), label(other.label), description(other.description), tag(other.tag), enabled(other.enabled), active(other.active) {}

// @f4 0x142612150
extern uint64_t (*bnet_impl_detail_ToValue_ctor_helper_address)(uint64_t);

void bnet_VCCS_Fulfillment_Entitlement_dtor(uint64_t arg1)
{
    const uint64_t value131 = *reinterpret_cast<const uint64_t*>(arg1 + 0x1e8);
    if (!(value131 == 0)) {
        bnet_impl_detail_ToValue_ctor_helper_address(value131);
        *reinterpret_cast<uint64_t*>(arg1 + 0x1e8) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint64_t*>(arg1 + 0x1f0) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint64_t*>(arg1 + 0x1f8) = static_cast<uint64_t>(0);
    }
    const uint64_t value541 = *reinterpret_cast<const uint64_t*>(arg1 + 0x68);
    if (!(value541 == 0)) {
        bnet_impl_detail_ToValue_ctor_helper_address(value541);
        *reinterpret_cast<uint64_t*>(arg1 + 0x68) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint64_t*>(arg1 + 0x70) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint64_t*>(arg1 + 0x78) = static_cast<uint64_t>(0);
    }
    const uint64_t value811 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    if (!(value811 == 0)) {
        bnet_impl_detail_ToValue_ctor_helper_address(value811);
        *reinterpret_cast<uint64_t*>(arg1 + 0x8) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint64_t*>(arg1 + 0x10) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint64_t*>(arg1 + 0x18) = static_cast<uint64_t>(0);
    }
}

// @f4 0x1426e1a70
struct Cursor
{
    void* volatile head;    // 0x00
    void* volatile tail;    // 0x08
    void* a;                // 0x10
    void* b;                // 0x18
    volatile char flag;              // 0x20

    void Reset()
    {
        head = 0;
        tail = 0;
        a = 0;
        b = 0;
        flag = 0;
        tail = head;
    }
};

struct Big
{
    char pad00[8];
    Cursor first;             // 0x08
    char pad30[0x68 - 0x30];
    Cursor second;            // 0x68
    char pad90[0xe0 - 0x90];
    void* extra;                        // 0xe0
    char extraFlag;                     // 0xe8
    char padE9[0x1e8 - 0xe9];
    Cursor third;             // 0x1e8
};

Big* bnet_VCCS_Fulfillment_Entitlement_ctor_2(Big* self)
{
    self->first.Reset();
    self->second.Reset();
    self->extra = 0;
    self->extraFlag = 0;
    self->third.Reset();
    return self;
}
