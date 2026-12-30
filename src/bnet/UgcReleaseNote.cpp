// Functions of bnet/UgcReleaseNote in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <type_traits>
#include <stdint.h>
#include <new>
#include <utility>
#include <vector>

// @f4 0x142622cb0
struct Block {
    void* data;
    void* end;
    void* capacity;
};

struct Holder {
    Block blockA;           // 0x00
    uint8_t unk18[0x20];
    Block blockB;           // 0x38
    uint8_t unk50[0x28];
    Block blockC;           // 0x78
    uint8_t unk90[0x210];
    Block blockD;           // 0x2a0
    uint8_t unk2B8[0x30];
    Block blockE;           // 0x2e8
};

extern void (*bnet_impl_detail_ToValue_ctor_helper_address)(void*);

static inline void Release(Block* block)
{
    if (block->data != 0) {
        bnet_impl_detail_ToValue_ctor_helper_address(block->data);
        block->data = 0;
        block->end = 0;
        block->capacity = 0;
    }
}

void bnet_UgcReleaseNote_dtor(Holder* holder)
{
    Release(&holder->blockE);
    Release(&holder->blockD);
    Release(&holder->blockC);
    Release(&holder->blockB);
    Release(&holder->blockA);
}

// @f4 0x14263e880
namespace ns_bnet_UgcReleaseNote_operator_assign {
// src: reasoned -- bnet::_impl::_detail::FixedString family, f4blk.
// The function is the memberwise copy assignment of a request object: three
// templated FixedStrings (capacity 10, 32, 512) interleaved with a dword each,
// followed by two DynFixedString members.

namespace std {
struct __declspec(dllimport) _Container_base0 {
    void _Orphan_all();
};

template <class T, class Alloc>
class vector {
public:
    T* _Myfirst;
    T* _Mylast;
    T* _Myend;
    ~vector();
};
}

namespace bnet {
namespace _impl {

template <class T>
class StdAllocator {
public:
    typedef T value_type;
};

namespace _detail {

template <class CharT, size_t N, int A, int B, class Allocator = bnet::_impl::StdAllocator<CharT> >
class FixedString {
private:
    void Append(const CharT* str, unsigned __int64 len);

public:
    std::vector<CharT, Allocator> m_dynamicBuffer;   // +0x00
    unsigned __int64 m_length;                       // +0x18
    CharT m_buffer[N];                               // +0x20

    FixedString& operator=(const FixedString& other)
    {
        m_length = 0;
        m_buffer[0] = 0;
        m_dynamicBuffer._Mylast = m_dynamicBuffer._Myfirst;
        const unsigned __int64 len = other.m_length;
        const CharT* str = (other.m_dynamicBuffer._Myend != other.m_dynamicBuffer._Myfirst)
            ? other.m_dynamicBuffer._Myfirst
            : other.m_buffer;
        Append(str, len);
        return *this;
    }
};

} // namespace _detail
} // namespace _impl
} // namespace bnet

// +0x00 data, +0x08 alias, +0x10 end, +0x18 length, +0x20 inline buffer.
struct DynFixedString {
    char* m_pData;             // +0x00
    char* m_pAlias;            // +0x08
    char* m_pEnd;              // +0x10
    unsigned __int64 m_length; // +0x18
    char m_buffer[40];         // +0x20   (0x48 total)

    DynFixedString& operator=(const DynFixedString& other);
};

extern "C" void bnet_impl_detail_FixedString_Append_33_uint64(DynFixedString* self, const char* str, unsigned __int64 len);

DynFixedString& DynFixedString::operator=(const DynFixedString& other)
{
    m_length = 0;
    m_buffer[0] = 0;
    m_pAlias = m_pData;
    const unsigned __int64 len = other.m_length;
    const char* str = (other.m_pEnd != other.m_pData) ? other.m_pData : other.m_buffer;
    bnet_impl_detail_FixedString_Append_33_uint64(this, str, len);
    return *this;
}

typedef bnet::_impl::_detail::FixedString<char, 10, 1, 1, bnet::_impl::StdAllocator<char> >  FS10;
typedef bnet::_impl::_detail::FixedString<char, 32, 1, 1, bnet::_impl::StdAllocator<char> >  FS32;
typedef bnet::_impl::_detail::FixedString<char, 512, 1, 0, bnet::_impl::StdAllocator<char> > FS512;

struct Obj {
    FS10                     m_a;   // +0x000 .. +0x02f
    unsigned int             m_b;   // +0x030
    unsigned char            m_p0[4];// +0x034
    FS32                     m_c;   // +0x038 .. +0x077
    FS512                    m_d;   // +0x078 .. +0x297
    unsigned int             m_e;   // +0x298
    unsigned char            m_p1[4];// +0x29c
    DynFixedString m_f;   // +0x2a0 .. +0x2e7
    DynFixedString m_g;   // +0x2e8 .. +0x32f
};

// bnet_UgcReleaseNote_operator_assign: memberwise copy assignment.
Obj* bnet_UgcReleaseNote_operator_assign(Obj* dest, const Obj* src)
{
    dest->m_a = src->m_a;
    dest->m_b = src->m_b;
    dest->m_c = src->m_c;
    dest->m_d = src->m_d;
    dest->m_e = src->m_e;
    dest->m_f = src->m_f;
    dest->m_g = src->m_g;
    return dest;
}
}   // namespace ns_bnet_UgcReleaseNote_operator_assign

// @f4 0x1426aa150
namespace ns_bnet_UgcReleaseNote_ctor {
extern "C" void bnet_impl_detail_FixedString_Append_10_uint64(void*, const char*, unsigned __int64) throw(...);
extern "C" void bnet_impl_detail_FixedString_Append_char_512_1(void*, const char*, unsigned __int64) throw(...);
extern "C" void bnet_impl_detail_FixedString_Append_32_uint64(void*, const char*, unsigned __int64) throw(...);
extern "C" void bnet_impl_detail_FixedString_Append_33_uint64(void*, const char*, unsigned __int64) throw(...);

namespace bnet
{
    enum Platform : int
    {
        PlatformUnknown
    };

    namespace _impl
    {
        template <class T>
        struct StdAllocator
        {
        };

        namespace _detail
        {
            template <int Size, int Flag1, int Flag2>
            struct FixedStringCopy;

            template <>
            struct FixedStringCopy<10, 1, 1>
            {
                static void Apply(void* destination, const char* text, unsigned __int64 length)
                {
                    bnet_impl_detail_FixedString_Append_10_uint64(destination, text, length);
                }
            };

            template <>
            struct FixedStringCopy<32, 1, 1>
            {
                static void Apply(void* destination, const char* text, unsigned __int64 length)
                {
                    bnet_impl_detail_FixedString_Append_32_uint64(destination, text, length);
                }
            };

            template <>
            struct FixedStringCopy<512, 1, 0>
            {
                static void Apply(void* destination, const char* text, unsigned __int64 length)
                {
                    bnet_impl_detail_FixedString_Append_char_512_1(destination, text, length);
                }
            };

            template <>
            struct FixedStringCopy<33, 1, 1>
            {
                static void Apply(void* destination, const char* text, unsigned __int64 length)
                {
                    bnet_impl_detail_FixedString_Append_33_uint64(destination, text, length);
                }
            };

            template <class Character, int Size, int Flag1, int Flag2, class Allocator>
            struct FixedString
            {
                struct DynamicBuffer
                {
                    Character* volatile _Myfirst;
                    Character* volatile _Mylast;
                    Character* _Myend;

                    DynamicBuffer() : _Myfirst(0), _Mylast(0), _Myend(0)
                    {
                    }

                    ~DynamicBuffer();
                } m_dynamicBuffer;
                unsigned __int64 m_length;
                Character m_buffer[Size];

                FixedString(FixedString& other) : m_dynamicBuffer(), m_length(0)
                {
                    m_buffer[0] = 0;
                    m_dynamicBuffer._Mylast = m_dynamicBuffer._Myfirst;

                    const char* text = other.m_dynamicBuffer._Myfirst;
                    if (other.m_dynamicBuffer._Myend == text)
                        text = other.m_buffer;
                    FixedStringCopy<Size, Flag1, Flag2>::Apply(this, text, other.m_length);
                }

                // same copy, with the length read before the buffer test (the game's last member copy)
                FixedString(FixedString& other, bool) : m_dynamicBuffer(), m_length(0)
                {
                    m_buffer[0] = 0;
                    m_dynamicBuffer._Mylast = m_dynamicBuffer._Myfirst;

                    unsigned __int64 length = other.m_length;
                    const char* text = other.m_dynamicBuffer._Myfirst;
                    if (other.m_dynamicBuffer._Myend == text)
                        text = other.m_buffer;
                    FixedStringCopy<Size, Flag1, Flag2>::Apply(this, text, length);
                }

                ~FixedString();

                void Append(const char* text, unsigned __int64 length);
            };
        }

        template <int Size, int Flag1, int Flag2, class Allocator>
        struct FixedString : _detail::FixedString<char, Size, Flag1, Flag2, Allocator>
        {
            typedef _detail::FixedString<char, Size, Flag1, Flag2, Allocator> Base;

            FixedString(FixedString& other) : Base(other)
            {
            }

            FixedString(FixedString& other, bool abLengthFirst) : Base(other, abLengthFirst)
            {
            }

            ~FixedString();
        };
    }

    struct UgcReleaseNote
    {
        _impl::FixedString<10, 1, 1, _impl::StdAllocator<char> > m_id;
        int m_version;
        _impl::FixedString<32, 1, 1, _impl::StdAllocator<char> > m_versionName;
        _impl::FixedString<512, 1, 0, _impl::StdAllocator<char> > m_description;
        Platform m_platform;
        _impl::FixedString<33, 1, 1, _impl::StdAllocator<char> > m_published;
        _impl::FixedString<33, 1, 1, _impl::StdAllocator<char> > m_updated;

        UgcReleaseNote(UgcReleaseNote& other);
    };

    // src: PDB 1.10.155 0x1426aa150
    UgcReleaseNote::UgcReleaseNote(UgcReleaseNote& other)
        : m_id(other.m_id),
          m_version(other.m_version),
          m_versionName(other.m_versionName),
          m_description(other.m_description),
          m_platform(other.m_platform),
          m_published(other.m_published),
          m_updated(other.m_updated, true)
    {
    }
}
}   // namespace ns_bnet_UgcReleaseNote_ctor

// @f4 0x1426b0750
namespace ns_bnet_UgcReleaseNote_GetRefDescription {
struct UnkObject {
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
    uint8_t unk78;
};

void* bnet_UgcReleaseNote_GetRefDescription(UnkObject* self) {
    return &self->unk78;
}
}   // namespace ns_bnet_UgcReleaseNote_GetRefDescription

// @f4 0x1426b0840
// Returns its argument unchanged.
void* bnet_UgcReleaseNote_GetRefId(void* object)
{
    return object;
}

// @f4 0x1426b0880
namespace ns_bnet_UgcReleaseNote_GetRefPlatform {
struct Obj { char m_pad[1]; };
Obj* bnet_UgcReleaseNote_GetRefPlatform(Obj* self) { return (Obj*)(self + 0x298); }
}   // namespace ns_bnet_UgcReleaseNote_GetRefPlatform

// @f4 0x1426b08d0
namespace ns_bnet_UgcReleaseNote_GetRefPublished {
struct Obj { char m_pad[1]; };
Obj* bnet_UgcReleaseNote_GetRefPublished(Obj* self) { return (Obj*)(self + 0x2a0); }
}   // namespace ns_bnet_UgcReleaseNote_GetRefPublished

// @f4 0x1426b0950
namespace ns_bnet_UgcReleaseNote_GetRefUpdated {
struct Obj { char m_pad[1]; };
Obj* bnet_UgcReleaseNote_GetRefUpdated(Obj* self) { return (Obj*)(self + 0x2e8); }
}   // namespace ns_bnet_UgcReleaseNote_GetRefUpdated

// @f4 0x1426b09b0
namespace ns_bnet_UgcReleaseNote_GetRefVersionName {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint8_t unk38;
};

void* bnet_UgcReleaseNote_GetRefVersionName(UnkObject* self) {
    return &self->unk38;
}
}   // namespace ns_bnet_UgcReleaseNote_GetRefVersionName

// @f4 0x1426b0ce0
struct Object
{
    uint8_t unk00[0x30];
    uint32_t value; // 0x30
};

// Sets the 32-bit field at offset 0x30.
void bnet_UgcReleaseNote_SetVersion(Object* object, uint32_t value)
{
    object->value = value;
}
