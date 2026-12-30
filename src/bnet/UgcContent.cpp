// Functions of bnet/UgcContent in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <type_traits>
#include <stdint.h>
#include <memory>
#include <new>
#include <utility>
#include <vector>

// @f4 0x142622920
namespace ns_bnet_UgcContent_dtor {
extern void (*bnet_impl_detail_ToValue_ctor_helper_address)(void*);
void bnet_impl_FixedVector_ClearStaticBuffer_10_16(void*);
void bnet_impl_FixedVector_ClearStaticBuffer_64_40(void*);
void bnet_impl_FixedVector_ClearStaticBuffer_128_16(void*);
void std_vector_Tidy_FixedString_10(void*);
void std_vector_Tidy_FixedString_64(void*);
void std_vector_Tidy_FixedString_128(void*);
void std_vector_clear_FixedString_10(void*);
void std_vector_clear_FixedString_64(void*);
void std_vector_clear_FixedString_128(void*);
void bnet_impl_FixedVector_dtor_MediaImage(void*);
void bnet_impl_FixedVector_dtor_MediaLink(void*);
void bnet_impl_FixedVector_dtor_Price(void*);
void bnet_impl_FixedVector_dtor_UgcReleaseNote(void*);

template <int kPart>
struct Vec3
{
    void* first;
    void* last;
    void* end;
    ~Vec3()
    {
        if (first != 0)
        {
            bnet_impl_detail_ToValue_ctor_helper_address(first);
            first = 0;
            last = 0;
            end = 0;
        }
    }
};

struct Vec4
{
    void* first;
    void* last;
    void* end;
    void* extra;
    ~Vec4()
    {
        void* p = first;
        if (p != last)
            last = p;
        extra = 0;
        if (p != 0)
        {
            bnet_impl_detail_ToValue_ctor_helper_address(p);
            first = 0;
            last = 0;
            end = 0;
        }
    }
};

struct VecBase128
{
    void* first;
    void* last;
    void* end;
    void* extra;
    ~VecBase128() { std_vector_Tidy_FixedString_128(this); }
};

struct FixedVec128 : VecBase128
{
    ~FixedVec128()
    {
        if (first == last)
            bnet_impl_FixedVector_ClearStaticBuffer_128_16(this);
        else
            std_vector_clear_FixedString_128(this);
        extra = 0;
    }
};

struct VecBase10
{
    void* first;
    void* last;
    void* end;
    void* extra;
    ~VecBase10() { std_vector_Tidy_FixedString_10(this); }
};

struct FixedVec10 : VecBase10
{
    ~FixedVec10()
    {
        if (first == last)
            bnet_impl_FixedVector_ClearStaticBuffer_10_16(this);
        else
            std_vector_clear_FixedString_10(this);
        extra = 0;
    }
};

struct VecBase64
{
    void* first;
    void* last;
    void* end;
    void* extra;
    ~VecBase64() { std_vector_Tidy_FixedString_64(this); }
};

struct FixedVec64 : VecBase64
{
    ~FixedVec64()
    {
        if (first == last)
            bnet_impl_FixedVector_ClearStaticBuffer_64_40(this);
        else
            std_vector_clear_FixedString_64(this);
        extra = 0;
    }
};

struct Sub2380
{
    uint8_t d;
    ~Sub2380() { bnet_impl_FixedVector_dtor_MediaImage(this); }
};

struct Sub5500
{
    uint8_t d;
    ~Sub5500() { bnet_impl_FixedVector_dtor_MediaLink(this); }
};

struct Sub66a0
{
    uint8_t d;
    ~Sub66a0() { bnet_impl_FixedVector_dtor_UgcReleaseNote(this); }
};

struct Sub8738
{
    uint8_t d;
    ~Sub8738() { bnet_impl_FixedVector_dtor_Price(this); }
};

struct UgcContent
{
    Vec3<0> m0;
    uint8_t pad18[0x18];
    Vec3<1> m30;
    uint8_t pad48[0x88];
    Vec3<2> md0;
    uint8_t pade8[0x208];
    Vec3<3> m2f0;
    uint8_t pad308[0x88];
    Vec3<4> m390;
    uint8_t pad3a8[0x30];
    Vec3<5> m3d8;
    uint8_t pad3f0[0x30];
    FixedVec64 m420;
    uint8_t pad440[0xf00];
    FixedVec10 m1340;
    uint8_t pad1360[0x300];
    FixedVec128 m1660;
    uint8_t pad1680[0xa00];
    Vec3<6> m2080;
    uint8_t pad2098[0x40];
    Vec4 m20d8;
    uint8_t pad20f8[0x30];
    Vec3<7> m2128;
    uint8_t pad2140[0x30];
    Vec3<8> m2170;
    uint8_t pad2188[0x60];
    Vec3<9> m21e8;
    uint8_t pad2200[0x128];
    Vec3<10> m2328;
    uint8_t pad2340[0x40];
    Sub2380 m2380;
    uint8_t pad2381[0x317f];
    Sub5500 m5500;
    uint8_t pad5501[0x119f];
    Sub66a0 m66a0;
    uint8_t pad66a1[0x1fff];
    Vec4 m86a0;
    uint8_t pad86c0[0x28];
    Vec4 m86e8;
    uint8_t pad8708[0x30];
    Sub8738 m8738;

    ~UgcContent();
};

UgcContent::~UgcContent()
{
}
}   // namespace ns_bnet_UgcContent_dtor

// @f4 0x142629670
extern "C" {
    extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* ptr) throw();
    const char* bnet_LanguageEnumToString(int idx);
    void bnet_impl_detail_FixedString_Append_char_50(void* dst, const char* src) throw(...);
}

struct CharBlock
{
    void* ptr;
    void* cur;
    void* cap;

    CharBlock() : ptr(0), cur(0), cap(0) {}
    ~CharBlock();
};

template <int kPart>
struct BNetStr {
    CharBlock block;
    uint64_t len;
    uint8_t flag;
    uint8_t pad[7];

    BNetStr() : len(0) {
        flag = 0;
        block.cur = block.ptr;
    }

    BNetStr(const char* s) : len(0) {
        flag = 0;
        block.cur = block.ptr;
        bnet_impl_detail_FixedString_Append_char_50(this, s);
    }

    ~BNetStr();
};

template <int kBytes>
struct BNetVec4 {
    uint64_t f0;
    uint64_t f8;
    uint64_t f10;
    uint64_t f18;

    BNetVec4() : f0(0), f8(0), f10(0), f18(0) {}
    ~BNetVec4();
};

struct BNetSub21D0 {
    int64_t f0;
    int32_t f8;
    uint32_t padC;
    uint64_t f10;
    BNetStr<1> s18;

    BNetSub21D0() : f0(-1), f8(-1), f10(0), s18() {}
};

struct BNetPayload {
    BNetStr<2> s0;
    uint8_t pad28[8];
    BNetStr<3> s30;
    uint8_t pad58[0x78];
    BNetStr<4> sd0;
    uint8_t padf8[0x1f8];
    BNetStr<5> s2f0;
    uint8_t pad318[0x78];
    BNetStr<6> s390;
    uint8_t pad3b8[0x20];
    BNetStr<7> s3d8;
    uint8_t pad400[0x20];
    BNetVec4<1> v420;
    uint8_t pad440[0xf00];
    BNetVec4<2> v1340;
    uint8_t pad1360[0x300];
    BNetVec4<3> v1660;
    uint8_t pad1680[0xa00];
    BNetStr<8> s2080;
    uint8_t pada8[0x30];
    BNetVec4<4> v20d8;
    uint8_t pad20f8[0x30];
    BNetStr<9> s2128;
    uint8_t pad2150[0x20];
    BNetStr<10> s2170;
    uint8_t pad2198[0x38];
    BNetSub21D0 sub21d0;
    uint8_t pad2210[0xf8];
    BNetVec4<5> v2308;
    BNetStr<11> s2328;
    uint8_t pad2350[0x20];
    uint8_t b2370;
    uint8_t pad2371[3];
    uint32_t dw2374;
    uint32_t dw2378;
    uint8_t b237c;
    uint8_t pad237d[3];
    BNetVec4<6> v2380;
    uint8_t pad23a0[0x3160];
    BNetVec4<7> v5500;
    uint8_t pad5520[0x1180];
    BNetVec4<8> v66a0;
    uint8_t pad66c0[0x1fe0];
    BNetVec4<9> v86a0;
    uint8_t pad86c0[0x28];
    BNetVec4<10> v86e8;
    uint8_t pad8708[0x28];
    uint8_t b8730;
    uint8_t pad8731[3];
    int32_t dw8734;
    BNetVec4<11> v8738;
    uint8_t pad8758[0x3880];
    uint8_t bbfd8;
    uint8_t padbfd9[7];

    BNetPayload();
};

// Initializes a BNet payload structure with empty buffers, vectors, and default sentinel fields.
// src: reasoned name
BNetPayload::BNetPayload()
    : s0(), s30(), sd0(), s2f0(), s390(), s3d8(), v420(), v1340(), v1660(),
      s2080(bnet_LanguageEnumToString(2)), v20d8(), s2128(), s2170(), sub21d0(),
      v2308(), s2328(), b2370(0), dw2374(0), dw2378(0), b237c(1),
      v2380(), v5500(), v66a0(), v86a0(), v86e8(),
      b8730(0), dw8734(-1), v8738(), bbfd8(0)
{
}

// @f4 0x1426a9c30
namespace ns_bnet_UgcContent_ctor_2 {
extern "C" void bnet_impl_detail_FixedString_ctor_char_10(void*, void*) throw(...);
extern "C" void bnet_impl_detail_FixedString_ctor_char_128(void*, void*) throw(...);
extern "C" void bnet_impl_detail_FixedString_ctor_char_512_1_0(void*, void*) throw(...);
extern "C" void bnet_impl_detail_FixedString_ctor_char_33(void*, void*) throw(...);
extern "C" void bnet_impl_FixedVector_operator_assign_64_40(void*, void*) throw(...);
extern "C" void bnet_impl_FixedVector_operator_assign_FixedString_16(void*, void*) throw(...);
extern "C" void bnet_impl_FixedVector_operator_assign_128_16(void*, void*) throw(...);
extern "C" void bnet_impl_FixedVector_operator_assign_Platform_10(void*, void*) throw(...);
extern "C" void bnet_impl_detail_FixedString_ctor_char_40(void*, void*) throw(...);
extern "C" void bnet_impl_detail_FixedString_ctor_char_64(void*, void*) throw(...);
extern "C" void bnet_impl_detail_FixedString_ctor_char_256(void*, void*) throw(...);
extern "C" void bnet_impl_FixedVector_operator_assign_MediaImage(void*, void*) throw(...);
extern "C" void bnet_impl_FixedVector_operator_assign_MediaLink(void*, void*) throw(...);
extern "C" void bnet_impl_FixedVector_operator_assign_UgcReleaseNote(void*, void*) throw(...);
extern "C" void bnet_impl_FixedVector_operator_assign_VCCS_Price_8_2(void*, void*) throw(...);
extern "C" void bnet_impl_detail_FixedString_Append_50_uint64(void*, const char*, unsigned __int64) throw(...);

namespace bnet
{
    enum Platform : int
    {
        PlatformUnknown
    };

    struct MediaImageFile
    {
        unsigned char storage[376];
    };

    struct MediaImage;
    struct MediaLink;
    struct UgcReleaseNote;

    namespace VCCS
    {
        struct AssociatedMedia
        {
            unsigned char storage[1272];
        };

        struct Price;
    }

    namespace _impl
    {
        template <class T>
        struct StdAllocator
        {
        };

        namespace _detail
        {
            template <int Size, int Flag1, int Flag2>
            struct FixedStringMove;

            template <>
            struct FixedStringMove<10, 1, 1>
            {
                static void Apply(void* destination, void* source)
                {
                    bnet_impl_detail_FixedString_ctor_char_10(destination, source);
                }
            };

            template <>
            struct FixedStringMove<128, 1, 1>
            {
                static void Apply(void* destination, void* source)
                {
                    bnet_impl_detail_FixedString_ctor_char_128(destination, source);
                }
            };

            template <>
            struct FixedStringMove<512, 1, 0>
            {
                static void Apply(void* destination, void* source)
                {
                    bnet_impl_detail_FixedString_ctor_char_512_1_0(destination, source);
                }
            };

            template <>
            struct FixedStringMove<33, 1, 1>
            {
                static void Apply(void* destination, void* source)
                {
                    bnet_impl_detail_FixedString_ctor_char_33(destination, source);
                }
            };

            template <>
            struct FixedStringMove<40, 1, 1>
            {
                static void Apply(void* destination, void* source)
                {
                    bnet_impl_detail_FixedString_ctor_char_40(destination, source);
                }
            };

            template <>
            struct FixedStringMove<64, 1, 1>
            {
                static void Apply(void* destination, void* source)
                {
                    bnet_impl_detail_FixedString_ctor_char_64(destination, source);
                }
            };

            template <>
            struct FixedStringMove<256, 1, 1>
            {
                static void Apply(void* destination, void* source)
                {
                    bnet_impl_detail_FixedString_ctor_char_256(destination, source);
                }
            };

            template <class Character, int Size, int Flag1, int Flag2, class Allocator>
            struct FixedString
            {
                struct DynamicBuffer
                {
                    Character* _Myfirst;
                    Character* _Mylast;
                    Character* _Myend;
                } m_dynamicBuffer;
                unsigned __int64 m_length;
                Character m_buffer[Size];

                FixedString(FixedString&& other)
                {
                    FixedStringMove<Size, Flag1, Flag2>::Apply(this, &other);
                }
                ~FixedString();
            };

            template <>
            struct FixedString<char, 50, 1, 1, StdAllocator<char> >
            {
                struct DynamicBuffer
                {
                    char* _Myfirst;
                    char* _Mylast;
                    char* _Myend;

                    DynamicBuffer() : _Myfirst(0), _Mylast(0), _Myend(0)
                    {
                    }

                    ~DynamicBuffer();
                } m_dynamicBuffer;
                unsigned __int64 m_length;
                char m_buffer[50];

                FixedString(FixedString&& other) : m_dynamicBuffer(), m_length(0)
                {
                    m_buffer[0] = 0;
                    m_dynamicBuffer._Mylast = m_dynamicBuffer._Myfirst;

                    const char* text = other.m_dynamicBuffer._Myfirst;
                    if (other.m_dynamicBuffer._Myend == text)
                        text = other.m_buffer;
                    bnet_impl_detail_FixedString_Append_50_uint64(this, text, other.m_length);
                }

                ~FixedString();
                void Append(const char* text, unsigned __int64 length);
            };
        }

        template <int Size, int Flag1, int Flag2, class Allocator>
        struct FixedString : _detail::FixedString<char, Size, Flag1, Flag2, Allocator>
        {
            typedef _detail::FixedString<char, Size, Flag1, Flag2, Allocator> Base;

            FixedString(FixedString&& other) : Base(static_cast<Base&&>(other))
            {
            }

            ~FixedString();
        };

        template <class T, int Capacity>
        struct FixedVectorMove;

        template <class T, class Allocator>
        struct VectorBase
        {
            T* _Myfirst;
            T* _Mylast;
            T* _Myend;

            VectorBase() : _Myfirst(0), _Mylast(0), _Myend(0)
            {
            }

            ~VectorBase();
        };

        template <class T, int Capacity, int Flag, class Allocator>
        struct FixedVector : VectorBase<T, Allocator>
        {
            unsigned __int64 m_size;
            unsigned char m_buffer[Capacity * sizeof(T)];

            FixedVector(FixedVector&& other)
                : VectorBase<T, Allocator>(), m_size(0)
            {
                FixedVectorMove<T, Capacity>::Apply(this, &other);
            }

            ~FixedVector();
        };

        template <class T, int Capacity>
        struct FixedVectorMove
        {
        };

        typedef FixedString<64, 1, 1, StdAllocator<char> > CategoryString;
        typedef FixedString<10, 1, 1, StdAllocator<char> > RequiredModString;
        typedef FixedString<128, 1, 1, StdAllocator<char> > RequiredDlcString;

        template <>
        struct FixedVectorMove<CategoryString, 40>
        {
            static void Apply(void* destination, void* source)
            {
                bnet_impl_FixedVector_operator_assign_64_40(destination, source);
            }
        };

        template <>
        struct FixedVectorMove<RequiredModString, 16>
        {
            static void Apply(void* destination, void* source)
            {
                bnet_impl_FixedVector_operator_assign_FixedString_16(destination, source);
            }
        };

        template <>
        struct FixedVectorMove<RequiredDlcString, 16>
        {
            static void Apply(void* destination, void* source)
            {
                bnet_impl_FixedVector_operator_assign_128_16(destination, source);
            }
        };

        template <>
        struct FixedVectorMove<Platform, 10>
        {
            static void Apply(void* destination, void* source)
            {
                bnet_impl_FixedVector_operator_assign_Platform_10(destination, source);
            }
        };

        template <>
        struct FixedVectorMove<MediaImage, 10>
        {
            static void Apply(void* destination, void* source)
            {
                bnet_impl_FixedVector_operator_assign_MediaImage(destination, source);
            }
        };

        template <>
        struct FixedVectorMove<MediaLink, 10>
        {
            static void Apply(void* destination, void* source)
            {
                bnet_impl_FixedVector_operator_assign_MediaLink(destination, source);
            }
        };

        template <>
        struct FixedVectorMove<UgcReleaseNote, 10>
        {
            static void Apply(void* destination, void* source)
            {
                bnet_impl_FixedVector_operator_assign_UgcReleaseNote(destination, source);
            }
        };

        template <>
        struct FixedVectorMove<VCCS::Price, 8>
        {
            static void Apply(void* destination, void* source)
            {
                bnet_impl_FixedVector_operator_assign_VCCS_Price_8_2(destination, source);
            }
        };
    }

    struct MediaImage
    {
        _impl::FixedString<70, 1, 1, _impl::StdAllocator<char> > m_name;
        _impl::FixedVector<MediaImageFile, 3, 1, _impl::StdAllocator<MediaImageFile> > m_files;
    };

    struct MediaLink
    {
        enum LinkType : int
        {
            LinkUnknown
        };

        _impl::FixedString<70, 1, 1, _impl::StdAllocator<char> > m_name;
        LinkType m_linkType;
        _impl::FixedString<300, 1, 1, _impl::StdAllocator<char> > m_url;
    };

    struct UgcReleaseNote
    {
        _impl::FixedString<10, 1, 1, _impl::StdAllocator<char> > m_id;
        int m_version;
        _impl::FixedString<32, 1, 1, _impl::StdAllocator<char> > m_versionName;
        _impl::FixedString<512, 1, 0, _impl::StdAllocator<char> > m_description;
        Platform m_platform;
        _impl::FixedString<33, 1, 1, _impl::StdAllocator<char> > m_published;
        _impl::FixedString<33, 1, 1, _impl::StdAllocator<char> > m_updated;
    };

    namespace VCCS
    {
        struct CurrencyInfoStorage
        {
            __declspec(align(8)) unsigned char storage[216];
            bool hasData;
        };

        struct Price
        {
            int m_id;
            unsigned __int64 m_amount;
            unsigned __int64 m_originalAmount;
            bool m_isOnSale;
            _impl::FixedString<200, 1, 1, _impl::StdAllocator<char> > m_tag;
            unsigned __int64 m_startTime;
            unsigned __int64 m_endTime;
            _impl::FixedVector<AssociatedMedia, 1, 1, _impl::StdAllocator<AssociatedMedia> > m_media;
            CurrencyInfoStorage m_currencyInfo;
        };
    }

    // src: PDB 1.10.155
    struct UgcContent
    {
        _impl::FixedString<10, 1, 1, _impl::StdAllocator<char> > m_contentId;
        _impl::FixedString<128, 1, 1, _impl::StdAllocator<char> > m_name;
        _impl::FixedString<512, 1, 0, _impl::StdAllocator<char> > m_description;
        _impl::FixedString<128, 1, 1, _impl::StdAllocator<char> > m_product;
        _impl::FixedString<33, 1, 1, _impl::StdAllocator<char> > m_published;
        _impl::FixedString<33, 1, 1, _impl::StdAllocator<char> > m_updated;
        _impl::FixedVector<_impl::FixedString<64, 1, 1, _impl::StdAllocator<char> >, 40, 1,
            _impl::StdAllocator<_impl::FixedString<64, 1, 1, _impl::StdAllocator<char> > > > m_categories;
        _impl::FixedVector<_impl::FixedString<10, 1, 1, _impl::StdAllocator<char> >, 16, 1,
            _impl::StdAllocator<_impl::FixedString<10, 1, 1, _impl::StdAllocator<char> > > > m_requiredMods;
        _impl::FixedVector<_impl::FixedString<128, 1, 1, _impl::StdAllocator<char> >, 16, 1,
            _impl::StdAllocator<_impl::FixedString<128, 1, 1, _impl::StdAllocator<char> > > > m_requiredDlc;
        _impl::FixedString<50, 1, 1, _impl::StdAllocator<char> > m_language;
        _impl::FixedVector<Platform, 10, 1, _impl::StdAllocator<Platform> > m_platforms;
        int m_entitlementId;
        _impl::FixedString<40, 1, 1, _impl::StdAllocator<char> > m_authorId;
        _impl::FixedString<64, 1, 1, _impl::StdAllocator<char> > m_username;
        int m_projectId;
        int m_branchId;
        int m_version;
        unsigned __int64 m_fileSize;
        _impl::FixedString<256, 1, 1, _impl::StdAllocator<char> > m_urlPreview;
        unsigned __int64 m_previewSize;
        int m_viewCount;
        int m_followerCount;
        int m_likeCount;
        float m_rating;
        int m_ratingCount;
        bool m_isPublished;
        bool m_isSubscribed;
        bool m_isPublic;
        bool m_canBeMarkedPublic;
        _impl::FixedString<33, 1, 1, _impl::StdAllocator<char> > m_canBeMarkedPublicDate;
        bool m_isWip;
        int m_downloadCount;
        int m_weekDownloadCount;
        bool m_isBrief;
        _impl::FixedVector<MediaImage, 10, 1, _impl::StdAllocator<MediaImage> > m_mediaImages;
        _impl::FixedVector<MediaLink, 10, 1, _impl::StdAllocator<MediaLink> > m_mediaLinks;
        _impl::FixedVector<UgcReleaseNote, 10, 1, _impl::StdAllocator<UgcReleaseNote> > m_releaseNotes;
        _impl::FixedVector<Platform, 10, 1, _impl::StdAllocator<Platform> > m_publicPlatforms;
        _impl::FixedVector<Platform, 10, 1, _impl::StdAllocator<Platform> > m_privatePlatforms;
        bool m_cc_isCreationClubContent;
        int m_cc_catalogItemId;
        _impl::FixedVector<VCCS::Price, 8, 1, _impl::StdAllocator<VCCS::Price> > m_priceList;
        bool m_isBundle;

        UgcContent(UgcContent&& other);
    };

    UgcContent::UgcContent(UgcContent&& other)
        : m_contentId(std::move(other.m_contentId)),
          m_name(std::move(other.m_name)),
          m_description(std::move(other.m_description)),
          m_product(std::move(other.m_product)),
          m_published(std::move(other.m_published)),
          m_updated(std::move(other.m_updated)),
          m_categories(std::move(other.m_categories)),
          m_requiredMods(std::move(other.m_requiredMods)),
          m_requiredDlc(std::move(other.m_requiredDlc)),
          m_language(std::move(other.m_language)),
          m_platforms(std::move(other.m_platforms)),
          m_entitlementId(other.m_entitlementId),
          m_authorId(std::move(other.m_authorId)),
          m_username(std::move(other.m_username)),
          m_projectId(other.m_projectId),
          m_branchId(other.m_branchId),
          m_version(other.m_version),
          m_fileSize(other.m_fileSize),
          m_urlPreview(std::move(other.m_urlPreview)),
          m_previewSize(other.m_previewSize),
          m_viewCount(other.m_viewCount),
          m_followerCount(other.m_followerCount),
          m_likeCount(other.m_likeCount),
          m_rating(other.m_rating),
          m_ratingCount(other.m_ratingCount),
          m_isPublished(other.m_isPublished),
          m_isSubscribed(other.m_isSubscribed),
          m_isPublic(other.m_isPublic),
          m_canBeMarkedPublic(other.m_canBeMarkedPublic),
          m_canBeMarkedPublicDate(std::move(other.m_canBeMarkedPublicDate)),
          m_isWip(other.m_isWip),
          m_downloadCount(other.m_downloadCount),
          m_weekDownloadCount(other.m_weekDownloadCount),
          m_isBrief(other.m_isBrief),
          m_mediaImages(std::move(other.m_mediaImages)),
          m_mediaLinks(std::move(other.m_mediaLinks)),
          m_releaseNotes(std::move(other.m_releaseNotes)),
          m_publicPlatforms(std::move(other.m_publicPlatforms)),
          m_privatePlatforms(std::move(other.m_privatePlatforms)),
          m_cc_isCreationClubContent(other.m_cc_isCreationClubContent),
          m_cc_catalogItemId(other.m_cc_catalogItemId),
          m_priceList(std::move(other.m_priceList)),
          m_isBundle(other.m_isBundle)
    {
    }
}
}   // namespace ns_bnet_UgcContent_ctor_2

// @f4 0x1426ac5c0
// A fixed-capacity vector of platforms: up to ten elements live in inline
// storage, further elements spill into a std::vector. The owning object keeps
// it at offset 0x20D8.
struct PlatformFixedVector {
    unsigned int* first;       // first dynamic element
    unsigned int* last;        // one past the last dynamic element
    unsigned int* capacityEnd; // end of the dynamic allocation
    unsigned __int64 size;     // total element count, static and dynamic
    unsigned int staticSlots[10];
};

struct PlatformVectorHolder {
    unsigned char reserved[0x20D8];
    PlatformFixedVector vector;
};

void bnet_impl_FixedVector_CopyStaticToDynamic_Platform_10(PlatformFixedVector* vector, unsigned __int64 newSize);
void std_vector_bnet_Platform_bnet_impl_StdAllocator_bnet_Platform_push_back_BSModsManager(PlatformFixedVector* vector, const unsigned int* value);

// Real name (reasoned): PlatformVector::AddPlatform — appends a platform to the
// fixed vector the owner keeps at offset 0x20D8: ten inline slots first, then
// elements move to the dynamic vector once they no longer fit.  // src: reasoned
unsigned __int64 bnet_UgcContent_AddPlatform(PlatformVectorHolder* holder, unsigned int platform)
{
    PlatformFixedVector* vector = &holder->vector;
    if (vector->first == vector->last)
    {
        unsigned __int64 newSize = vector->size + 1;
        if (newSize > 10)
        {
            bnet_impl_FixedVector_CopyStaticToDynamic_Platform_10(vector, newSize);
        }
        else
        {
            unsigned int* slot = &vector->staticSlots[newSize - 1];
            if (slot != nullptr)
                *slot = platform;
            ++vector->size;
            return newSize;
        }
    }
    std_vector_bnet_Platform_bnet_impl_StdAllocator_bnet_Platform_push_back_BSModsManager(vector, &platform);
    unsigned __int64 result = vector->last - vector->first;
    vector->size = result;
    return result;
}

// @f4 0x1426b0670
namespace ns_bnet_UgcContent_GetMediaImagesInternal {
struct Obj { char m_pad[1]; };
Obj* bnet_UgcContent_GetMediaImagesInternal(Obj* self) { return (Obj*)(self + 0x2380); }
}   // namespace ns_bnet_UgcContent_GetMediaImagesInternal

// @f4 0x1426b0680
namespace ns_bnet_UgcContent_GetMediaLinksInternal {
struct Obj { char m_pad[1]; };
Obj* bnet_UgcContent_GetMediaLinksInternal(Obj* self) { return (Obj*)(self + 0x5500); }
}   // namespace ns_bnet_UgcContent_GetMediaLinksInternal

// @f4 0x1426b06b0
namespace ns_bnet_UgcContent_GetRefAuthorId {
struct Obj { char m_pad[1]; };
Obj* bnet_UgcContent_GetRefAuthorId(Obj* self) { return (Obj*)(self + 0x2128); }
}   // namespace ns_bnet_UgcContent_GetRefAuthorId

// @f4 0x1426b0710
// Returns its argument unchanged.
void* bnet_UgcContent_GetRefContentId(void* object)
{
    return object;
}

// @f4 0x1426b0740
namespace ns_bnet_UgcContent_GetRefDescription {
struct Obj { char m_pad[1]; };
Obj* bnet_UgcContent_GetRefDescription(Obj* self) { return (Obj*)(self + 0xd0); }
}   // namespace ns_bnet_UgcContent_GetRefDescription

// @f4 0x1426b0850
namespace ns_bnet_UgcContent_GetRefLanguage {
struct Obj { char m_pad[1]; };
Obj* bnet_UgcContent_GetRefLanguage(Obj* self) { return (Obj*)(self + 0x2080); }
}   // namespace ns_bnet_UgcContent_GetRefLanguage

// @f4 0x1426b0860
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint8_t unk30;
};

void* bnet_UgcContent_GetRefName(UnkObject* self) {
    return &self->unk30;
}

// @f4 0x1426b0890
namespace ns_bnet_UgcContent_GetRefProduct {
struct Obj { char m_pad[1]; };
Obj* bnet_UgcContent_GetRefProduct(Obj* self) { return (Obj*)(self + 0x2f0); }
}   // namespace ns_bnet_UgcContent_GetRefProduct

// @f4 0x1426b08c0
namespace ns_bnet_UgcContent_GetRefPublished {
struct Obj { char m_pad[1]; };
Obj* bnet_UgcContent_GetRefPublished(Obj* self) { return (Obj*)(self + 0x390); }
}   // namespace ns_bnet_UgcContent_GetRefPublished

// @f4 0x1426b08e0
namespace ns_bnet_UgcContent_GetRefReleaseNotes {
struct Obj { char m_pad[1]; };
Obj* bnet_UgcContent_GetRefReleaseNotes(Obj* self) { return (Obj*)(self + 0x66a0); }
}   // namespace ns_bnet_UgcContent_GetRefReleaseNotes

// @f4 0x1426b0940
namespace ns_bnet_UgcContent_GetRefUpdated {
struct Obj { char m_pad[1]; };
Obj* bnet_UgcContent_GetRefUpdated(Obj* self) { return (Obj*)(self + 0x3d8); }
}   // namespace ns_bnet_UgcContent_GetRefUpdated

// @f4 0x1426b0980
namespace ns_bnet_UgcContent_GetRefUrlPreview {
struct Obj { char m_pad[1]; };
Obj* bnet_UgcContent_GetRefUrlPreview(Obj* self) { return (Obj*)(self + 0x21e8); }
}   // namespace ns_bnet_UgcContent_GetRefUrlPreview

// @f4 0x1426b09a0
namespace ns_bnet_UgcContent_GetRefUsername {
struct Obj { char m_pad[1]; };
Obj* bnet_UgcContent_GetRefUsername(Obj* self) { return (Obj*)(self + 0x2170); }
}   // namespace ns_bnet_UgcContent_GetRefUsername

// @f4 0x1426b0bf0
namespace ns_bnet_UgcContent_SetBranchId {
struct Obj {
    char m_pad_0x0[0x21d4];
    int m_value;
};

void bnet_UgcContent_SetBranchId(Obj* self, int v) { self->m_value = v; }
}   // namespace ns_bnet_UgcContent_SetBranchId

// @f4 0x1426b0c00
namespace ns_bnet_UgcContent_SetEntitlementId {
struct Obj {
    char m_pad_0x0[0x2120];
    int m_value;
};

void bnet_UgcContent_SetEntitlementId(Obj* self, int v) { self->m_value = v; }
}   // namespace ns_bnet_UgcContent_SetEntitlementId

// @f4 0x1426b0c10
namespace ns_bnet_UgcContent_SetFileSize {
struct Obj {
    char m_pad_0x0[0x21e0];
    void* m_value;
};

void bnet_UgcContent_SetFileSize(Obj* self, void* v) { self->m_value = v; }
}   // namespace ns_bnet_UgcContent_SetFileSize

// @f4 0x1426b0c20
// Holder whose 32-bit value lives at byte offset 0x2314.  // src: reasoned
struct ValueHolder
{
    char m_padding[0x2314];
    int m_value;
};

// Stores the supplied value into the holder.
void bnet_UgcContent_SetFollowerCount(ValueHolder* holder, int value)
{
    holder->m_value = value;
}

// @f4 0x1426b0c30
namespace ns_bnet_UgcContent_SetIsBrief {
struct Obj {
    char m_pad_0x0[0x237c];
    unsigned char m_value;
};

void bnet_UgcContent_SetIsBrief(Obj* self, unsigned char v) { self->m_value = v; }
}   // namespace ns_bnet_UgcContent_SetIsBrief

// @f4 0x1426b0c40
namespace ns_bnet_UgcContent_SetIsPublic {
struct Obj {
    char m_pad_0x0[0x2326];
    unsigned char m_value;
};

void bnet_UgcContent_SetIsPublic(Obj* self, unsigned char v) { self->m_value = v; }
}   // namespace ns_bnet_UgcContent_SetIsPublic

// @f4 0x1426b0c50
namespace ns_bnet_UgcContent_SetIsPublished {
struct Obj {
    char m_pad_0x0[0x2324];
    unsigned char m_value;
};

void bnet_UgcContent_SetIsPublished(Obj* self, unsigned char v) { self->m_value = v; }
}   // namespace ns_bnet_UgcContent_SetIsPublished

// @f4 0x1426b0c60
namespace ns_bnet_UgcContent_SetIsSubscribed {
struct Obj {
    char m_pad_0x0[0x2325];
    unsigned char m_value;
};

void bnet_UgcContent_SetIsSubscribed(Obj* self, unsigned char v) { self->m_value = v; }
}   // namespace ns_bnet_UgcContent_SetIsSubscribed

// @f4 0x1426b0c70
namespace ns_bnet_UgcContent_SetLikeCount {
struct Obj {
    char m_pad_0x0[0x2318];
    int m_value;
};

void bnet_UgcContent_SetLikeCount(Obj* self, int v) { self->m_value = v; }
}   // namespace ns_bnet_UgcContent_SetLikeCount

// @f4 0x1426b0c80
namespace ns_bnet_UgcContent_SetPreviewSize {
struct Obj {
    char m_pad_0x0[0x2308];
    void* m_value;
};

void bnet_UgcContent_SetPreviewSize(Obj* self, void* v) { self->m_value = v; }
}   // namespace ns_bnet_UgcContent_SetPreviewSize

// @f4 0x1426b0c90
namespace ns_bnet_UgcContent_SetProjectId {
struct Obj {
    char m_pad_0x0[0x21d0];
    int m_value;
};

void bnet_UgcContent_SetProjectId(Obj* self, int v) { self->m_value = v; }
}   // namespace ns_bnet_UgcContent_SetProjectId

// @f4 0x1426b0ca0
void bnet_UgcContent_SetRating(void* self, float value)
{
    *reinterpret_cast<float*>(static_cast<unsigned char*>(self) + 0x231c) = value;
}

// @f4 0x1426b0cb0
namespace ns_bnet_UgcContent_SetRatingCount {
struct Obj {
    char m_pad_0x0[0x2320];
    int m_value;
};

void bnet_UgcContent_SetRatingCount(Obj* self, int v) { self->m_value = v; }
}   // namespace ns_bnet_UgcContent_SetRatingCount

// @f4 0x1426b0cc0
namespace ns_bnet_UgcContent_SetTotalDownloadCount {
struct Obj {
    char m_pad_0x0[0x2374];
    int m_value;
};

void bnet_UgcContent_SetTotalDownloadCount(Obj* self, int v) { self->m_value = v; }
}   // namespace ns_bnet_UgcContent_SetTotalDownloadCount

// @f4 0x1426b0cd0
namespace ns_bnet_UgcContent_SetVersion {
struct Obj {
    char m_pad_0x0[0x21d8];
    int m_value;
};

void bnet_UgcContent_SetVersion(Obj* self, int v) { self->m_value = v; }
}   // namespace ns_bnet_UgcContent_SetVersion

// @f4 0x1426b0cf0
namespace ns_bnet_UgcContent_SetViewCount {
struct Obj {
    char m_pad_0x0[0x2310];
    int m_value;
};

void bnet_UgcContent_SetViewCount(Obj* self, int v) { self->m_value = v; }
}   // namespace ns_bnet_UgcContent_SetViewCount

// @f4 0x1426b0d00
namespace ns_bnet_UgcContent_SetWeekDownloadCount {
struct Obj {
    char m_pad_0x0[0x2378];
    int m_value;
};

void bnet_UgcContent_SetWeekDownloadCount(Obj* self, int v) { self->m_value = v; }
}   // namespace ns_bnet_UgcContent_SetWeekDownloadCount
