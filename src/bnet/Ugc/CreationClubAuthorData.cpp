// Functions of bnet/Ugc/CreationClubAuthorData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdarg.h>
#include <cstdarg>
#include <new>
#include <stdint.h>
#include <memory>
#include <vector>

// @f4 0x14262bdc0
namespace bnet {
namespace _impl {

template <class Char>
class StdAllocator : public std::allocator<Char>
{
public:
    template <class Other>
    struct rebind
    {
        typedef StdAllocator<Other> other;
    };

    void deallocate(Char* storage, size_t count);
};

namespace _detail {

template <class Char, size_t Capacity, int StoragePolicy, int OverflowPolicy, class Allocator>
class FixedString
{
public:
    FixedString(const FixedString& source) : m_size(0)
    {
        m_inlineData[0] = 0;
        m_storage.clear();
        Append(source.Data(), source.m_size);
    }

    ~FixedString();

private:
    const Char* Data() const
    {
        if (m_storage.capacity() == 0)
            return m_inlineData;
        return m_storage.data();
    }

    void Append(const Char* text, size_t length);

    std::vector<Char, Allocator> m_storage;
    size_t m_size;
    Char m_inlineData[Capacity];
};

}
}
}

typedef bnet::_impl::_detail::FixedString<char, 64, 1, 1, bnet::_impl::StdAllocator<char> > MetadataString;

struct MetadataValue
{
    MetadataString first;
    MetadataString second;
    MetadataString third;
    uint32_t type;

    MetadataValue(const MetadataValue& source);
};

MetadataValue::MetadataValue(const MetadataValue& source)
    : first(source.first), second(source.second), third(source.third), type(source.type)
{
}

// @f4 0x14262c960
extern "C" void (*bnet_impl_detail_ToValue_ctor_helper)(void* ptr);

struct bnet_Ugc_CreationClubAuthorData_dtor_Struct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
};

extern "C" void bnet_Ugc_CreationClubAuthorData_dtor(bnet_Ugc_CreationClubAuthorData_dtor_Struct* self)
{
    void* ptr = reinterpret_cast<void*>(self->unkC0);
    if (ptr != nullptr) {
        bnet_impl_detail_ToValue_ctor_helper(ptr);
        self->unkC0 = 0;
        self->unkC8 = 0;
        self->unkD0 = 0;
    }
    ptr = reinterpret_cast<void*>(self->unk60);
    if (ptr != nullptr) {
        bnet_impl_detail_ToValue_ctor_helper(ptr);
        self->unk60 = 0;
        self->unk68 = 0;
        self->unk70 = 0;
    }
    ptr = reinterpret_cast<void*>(self->unk00);
    if (ptr != nullptr) {
        bnet_impl_detail_ToValue_ctor_helper(ptr);
        self->unk00 = 0;
        self->unk08 = 0;
        self->unk10 = 0;
    }
}
