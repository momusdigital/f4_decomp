// Functions of bnet/HttpResponse/GeoLocation in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x142681a70
// src: reasoned name (no PDB entry). Copy constructor of a Bethesda.net record made of fixed-size strings: five small
// strings and two growable FixedString<char,32>/<char,64> fields, each copied by Append(source text, length).

namespace bnet
{
namespace _impl
{
    // src: RTTI (bnet::_impl::StdAllocator<T>, reduced)
    template <class T>
    class StdAllocator
    {
    };

namespace _detail
{
    // src: PC_PDB_2019 (bnet::_impl::_detail::FixedString<CharT, N, ?, ?, Alloc>, reduced): inline buffer, heap
    // storage once it outgrows it
    // src: reasoned (the heap storage of a growable FixedString: begin / last / end of the allocation)
    template <class CharT>
    class FixedStringStorage
    {
    public:
        FixedStringStorage() : m_pBegin(0), m_pLast(0), m_pEnd(0) {}
        ~FixedStringStorage();

        CharT* m_pBegin;  // 00
        CharT* m_pLast;   // 08
        CharT* m_pEnd;    // 10
    };

    template <class CharT, int N, int A, int B, class Alloc>
    class FixedString
    {
    public:
        FixedString(const FixedString& other) : m_length(0)
        {
            m_buffer[0] = 0;
            m_storage.m_pLast = m_storage.m_pBegin;
            Append(other.c_str(), other.m_length);
        }
        ~FixedString();

        const CharT* c_str() const { return m_storage.m_pEnd != m_storage.m_pBegin ? m_storage.m_pBegin : m_buffer; }

    private:
        void Append(const CharT* str, unsigned __int64 count);

        FixedStringStorage<CharT> m_storage;  // 00
        unsigned __int64 m_length;    // 18
        CharT m_buffer[N];            // 20
    };
}
}
}

// src: reasoned (the small bnet fixed string the record uses; its Append is unnamed)
class LocalFixedString
{
public:
    LocalFixedString(const LocalFixedString& other) : m_length(0)
    {
        m_buffer[0] = 0;
        Append(other.m_buffer, other.m_length);
    }

    void Append(const char* str, unsigned __int64 count);

private:
    bnet::_impl::StdAllocator<char> m_allocator;  // 00
    unsigned __int64 m_length;                    // 08
    char m_buffer[8];                             // 10
};

namespace bnet_HttpResponse_GeoLocation_ctor
{
    // src: reasoned (record of seven strings; its copy constructor is the target)
    struct StringRecord
    {
        StringRecord(const StringRecord& other);

        LocalFixedString sField00;                                                                   // 000
        bnet::_impl::_detail::FixedString<char, 32, 1, 1, bnet::_impl::StdAllocator<char> > sField18;    // 018
        LocalFixedString sField58;                                                                   // 058
        LocalFixedString sField70;                                                                   // 070
        LocalFixedString sField88;                                                                   // 088
        bnet::_impl::_detail::FixedString<char, 64, 1, 1, bnet::_impl::StdAllocator<char> > sFieldA0;    // 0A0
        LocalFixedString sField100;                                                                  // 100
    };
}

bnet_HttpResponse_GeoLocation_ctor::StringRecord::StringRecord(const StringRecord& other)
    : sField00(other.sField00), sField18(other.sField18), sField58(other.sField58), sField70(other.sField70),
      sField88(other.sField88), sFieldA0(other.sFieldA0), sField100(other.sField100)
{
}

// @f4 0x142681ef0
// src: reasoned name -- releases two three-pointer blocks held by the object
// through the registered cleanup callback, clearing each block afterwards.
typedef void (*CleanupFn)(void*);
extern CleanupFn bnet_impl_detail_ToValue_ctor_helper_address;

struct Holder {
    void* field00;
    void* field08;
    void* field10;
    void* block18;
    void* block20;
    void* block28;
    void* field30;
    void* field38;
    void* field40;
    void* field48;
    void* field50;
    void* field58;
    void* field60;
    void* field68;
    void* field70;
    void* field78;
    void* field80;
    void* field88;
    void* field90;
    void* field98;
    void* blockA0;
    void* blockA8;
    void* blockB0;

    void bnet_HttpResponse_GeoLocation_dtor();
};

void Holder::bnet_HttpResponse_GeoLocation_dtor()
{
    if (this->blockA0) {
        bnet_impl_detail_ToValue_ctor_helper_address(this->blockA0);
        this->blockA0 = nullptr;
        this->blockA8 = nullptr;
        this->blockB0 = nullptr;
    }
    if (this->block18) {
        bnet_impl_detail_ToValue_ctor_helper_address(this->block18);
        this->block18 = nullptr;
        this->block20 = nullptr;
        this->block28 = nullptr;
    }
}
