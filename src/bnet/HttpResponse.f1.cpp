// Functions of bnet/HttpResponse in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <vector>

// @f4 0x142682890
extern "C" void (*bnet_impl_detail_ToValue_ctor_helper)(void*);

namespace bnet {

struct BasicSubString {
    const char* data;
    uint64_t length;

    const char* GetData() const { return data; }
    uint64_t GetLength() const { return length; }
};

namespace _impl {

template<class T>
class StdAllocator {
public:
    typedef T value_type;
    typedef T* pointer;
    typedef const T* const_pointer;
    typedef T& reference;
    typedef const T& const_reference;
    typedef size_t size_type;
    typedef ptrdiff_t difference_type;

    template<class U> struct rebind { typedef StdAllocator<U> other; };

    StdAllocator() {}
    template<class U> StdAllocator(const StdAllocator<U>&) {}
    pointer allocate(size_type count);
    void deallocate(pointer p, size_type) {
        if (p) {
            bnet_impl_detail_ToValue_ctor_helper(p);
        }
    }
    void construct(pointer p, const T& val) { *p = val; }
    void destroy(pointer) {}
    size_type max_size() const { return static_cast<size_type>(-1) / sizeof(T); }
};

namespace _detail {

template<class CharT, size_t BufSize, int A, int B, class Alloc>
class FixedString {
public:
    FixedString() {
        Clear();
    }

    FixedString(const BasicSubString& sub) {
        Clear();
        Append(sub.GetData(), sub.GetLength());
    }

    void Clear() {
        length = 0;
        buffer[0] = 0;
        vec.clear();
    }

    void bnet_impl_detail_FixedString_reserve_char_32(uint64_t len);
    void bnet_impl_detail_FixedString_reserve_char_64(uint64_t len);
    FixedString& bnet_impl_FixedString_32_1_1_bnet_impl_StdAllocator_char_operator_assign(const FixedString& value);
    FixedString& bnet_impl_FixedString_64_1_1_bnet_impl_StdAllocator_char_operator_assign_2(const FixedString& value);

    std::vector<CharT, Alloc> vec;
    uint64_t length;
    CharT buffer[BufSize];

private:
    void Append(const CharT* str, uint64_t len);
};

} // namespace _detail
} // namespace _impl
} // namespace bnet

typedef bnet::_impl::_detail::FixedString<char, 32, 1, 1, bnet::_impl::StdAllocator<char> > FixedStr32;
typedef bnet::_impl::_detail::FixedString<char, 64, 1, 1, bnet::_impl::StdAllocator<char> > FixedStr64;

struct FixedString_142682310 {
    uint64_t reserved;
    uint64_t length;
    char buffer[8];

    FixedString_142682310() {
        Clear();
    }

    FixedString_142682310(const bnet::BasicSubString& sub) {
        Clear();
        Append(sub.GetData(), sub.GetLength());
    }

    void Clear() {
        length = 0;
        buffer[0] = 0;
    }

    FixedString_142682310& operator=(const FixedString_142682310& rhs) {
        Clear();
        Append(rhs.buffer, rhs.length);
        return *this;
    }

    void bnet_impl_detail_FixedString_reserve_4_0(uint64_t len);
    void Append(const char* ptr, uint64_t len);
};

namespace bnet {

struct GeoLocation {
    GeoLocation() {}

    FixedString_142682310 country;
    FixedStr32 currency;
    FixedString_142682310 numeric;
    FixedString_142682310 alpha2;
    FixedString_142682310 alpha3;
    FixedStr64 city;
    FixedString_142682310 state;
};

struct HttpResponse {
    const BasicSubString* bnet_HttpResponse_GetHeaderValue(const char* name) const;
    GeoLocation GetGeoLocation() const;
};

// src: reasoned (parses X-Geo-* HTTP response headers into a GeoLocation struct)
GeoLocation HttpResponse::GetGeoLocation() const
{
    const BasicSubString* header;
    GeoLocation out;

    if ((header = bnet_HttpResponse_GetHeaderValue("X-Geo-Country")) != 0) {
        out.country.bnet_impl_detail_FixedString_reserve_4_0(header->GetLength());
        out.country = FixedString_142682310(*header);
    }
    if ((header = bnet_HttpResponse_GetHeaderValue("X-Geo-Country-Currency")) != 0) {
        out.currency.bnet_impl_detail_FixedString_reserve_char_32(header->GetLength());
        out.currency.bnet_impl_FixedString_32_1_1_bnet_impl_StdAllocator_char_operator_assign(FixedStr32(*header));
    }
    if ((header = bnet_HttpResponse_GetHeaderValue("X-Geo-Country-Numeric")) != 0) {
        out.numeric.bnet_impl_detail_FixedString_reserve_4_0(header->GetLength());
        out.numeric = FixedString_142682310(*header);
    }
    if ((header = bnet_HttpResponse_GetHeaderValue("X-Geo-Country-Alpha-2")) != 0) {
        out.alpha2.bnet_impl_detail_FixedString_reserve_4_0(header->GetLength());
        out.alpha2 = FixedString_142682310(*header);
    }
    if ((header = bnet_HttpResponse_GetHeaderValue("X-Geo-Country-Alpha-3")) != 0) {
        out.alpha3.bnet_impl_detail_FixedString_reserve_4_0(header->GetLength());
        out.alpha3 = FixedString_142682310(*header);
    }
    if ((header = bnet_HttpResponse_GetHeaderValue("X-Geo-City")) != 0) {
        out.city.bnet_impl_detail_FixedString_reserve_char_64(header->GetLength());
        out.city.bnet_impl_FixedString_64_1_1_bnet_impl_StdAllocator_char_operator_assign_2(FixedStr64(*header));
    }
    if ((header = bnet_HttpResponse_GetHeaderValue("X-Geo-State")) != 0) {
        out.state.bnet_impl_detail_FixedString_reserve_4_0(header->GetLength());
        out.state = FixedString_142682310(*header);
    }

    return out;
}

} // namespace bnet
