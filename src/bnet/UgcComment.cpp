// Functions of bnet/UgcComment in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <utility>
#include <new>
#include <vector>

// @f4 0x1426a9a50
namespace bnet
{
namespace _impl
{
template <class Char>
class StdAllocator;

// src: reasoned name for fixed strings' inline storage and bookkeeping
template <class Char, size_t Capacity>
struct FixedStringStorage
{
    Char* data;
    size_t length;
    size_t capacity;
    size_t allocationSize;
    Char buffer[Capacity];
};

namespace _detail
{
// src: registered move constructor names
template <class Char, size_t Capacity, bool Overflow, bool Terminated, class Allocator>
class FixedString
{
public:
    FixedString(FixedString&& source);
    ~FixedString();

private:
    FixedStringStorage<Char, Capacity> storage;
};
}

}
}

// src: registered move constructor name
struct LocalFixedString
{
    LocalFixedString(LocalFixedString&& source);
    ~LocalFixedString();

    bnet::_impl::FixedStringStorage<char, 512> storage;
};

// src: registered move constructor name
struct FixedStringCopy
{
    FixedStringCopy(FixedStringCopy&& source);
    ~FixedStringCopy();

    bnet::_impl::FixedStringStorage<char, 40> storage;
};

namespace bnet
{
namespace _impl
{
// src: reasoned name for the implementation used by each fixed string
template <size_t Capacity, bool Overflow, bool Terminated, class Allocator>
struct FixedStringImplementation
{
    typedef _detail::FixedString<char, Capacity, Overflow, Terminated, Allocator> Type;
};

template <>
struct FixedStringImplementation<512, true, true, StdAllocator<char>>
{
    typedef LocalFixedString Type;
};

template <>
struct FixedStringImplementation<40, true, true, StdAllocator<char>>
{
    typedef FixedStringCopy Type;
};

// src: registered names for the fixed string wrapper
template <size_t Capacity, bool Overflow, bool Terminated, class Allocator>
class FixedString : public FixedStringImplementation<Capacity, Overflow, Terminated, Allocator>::Type
{
    typedef typename FixedStringImplementation<Capacity, Overflow, Terminated, Allocator>::Type Base;

public:
    FixedString(FixedString&& source) : Base(std::move(source))
    {
    }
};
}

// src: reasoned name for a record of embedded fixed strings
class StringRecord
{
public:
    StringRecord(StringRecord&& source);

private:
    _impl::FixedString<64, true, true, _impl::StdAllocator<char>> primaryText;
    _impl::FixedString<10, true, true, _impl::StdAllocator<char>> shortText;
    _impl::FixedString<32, true, true, _impl::StdAllocator<char>> secondaryText;
    _impl::FixedString<512, true, true, _impl::StdAllocator<char>> longText;
    _impl::FixedString<256, true, true, _impl::StdAllocator<char>> extendedText;
    _impl::FixedString<40, true, true, _impl::StdAllocator<char>> firstIdentifier;
    _impl::FixedString<40, true, true, _impl::StdAllocator<char>> secondIdentifier;
};

// src: reasoned name for the memberwise move constructor
StringRecord::StringRecord(StringRecord&& source)
    : primaryText(std::move(source.primaryText)),
      shortText(std::move(source.shortText)),
      secondaryText(std::move(source.secondaryText)),
      longText(std::move(source.longText)),
      extendedText(std::move(source.extendedText)),
      firstIdentifier(std::move(source.firstIdentifier)),
      secondIdentifier(std::move(source.secondIdentifier))
{
}
}

// @f4 0x1426a9b00
// src: reasoned
struct RangeBuf {
    volatile uint64_t pBegin, pCur; uint64_t pEnd, pCap;
    volatile uint8_t bFlag;
    void Init() { pBegin = 0; pCur = 0; pEnd = 0; pCap = 0; bFlag = 0; pCur = pBegin; }
};
struct Holder {
    RangeBuf b0;
    char pad1[0x38];
    RangeBuf b1;
    char pad2[0x8];
    RangeBuf b2;
    char pad3[0x18];
    RangeBuf b3;
    char pad4[0x1f8];
    RangeBuf b4;
    char pad5[0xf8];
    RangeBuf b5;
    char pad6[0x20];
    RangeBuf b6;
};

Holder* bnet_UgcComment_ctor_2(Holder* self) {
    self->b0.Init();
    self->b1.Init();
    self->b2.Init();
    self->b3.Init();
    self->b4.Init();
    self->b5.Init();
    self->b6.Init();
    return self;
}

// @f4 0x1426aa550
extern "C" void (*bnet_impl_detail_ToValue_ctor_helper)(void*);

struct Cls {
    uint8_t unk00[0x60];
    void* ptr60;
    void* ptr68;
    void* ptr70;
    uint8_t unk78[0x18];
    void* ptr90;
    void* ptr98;
    void* ptrA0;
    uint8_t unkA8[0x28];
    void* ptrD0;
    void* ptrD8;
    void* ptrE0;
    uint8_t unkE8[0x208];
    void* ptr2F0;
    void* ptr2F8;
    void* ptr300;
    uint8_t unk308[0x108];
    void* ptr410;
    void* ptr418;
    void* ptr420;
    uint8_t unk428[0x30];
    void* ptr458;
    void* ptr460;
    void* ptr468;
};

extern "C" void bnet_UgcComment_dtor(Cls* self)
{
    if (self->ptr458 != nullptr) {
        bnet_impl_detail_ToValue_ctor_helper(self->ptr458);
        self->ptr458 = nullptr;
        self->ptr460 = nullptr;
        self->ptr468 = nullptr;
    }
    if (self->ptr410 != nullptr) {
        bnet_impl_detail_ToValue_ctor_helper(self->ptr410);
        self->ptr410 = nullptr;
        self->ptr418 = nullptr;
        self->ptr420 = nullptr;
    }
    if (self->ptr2F0 != nullptr) {
        bnet_impl_detail_ToValue_ctor_helper(self->ptr2F0);
        self->ptr2F0 = nullptr;
        self->ptr2F8 = nullptr;
        self->ptr300 = nullptr;
    }
    if (self->ptrD0 != nullptr) {
        bnet_impl_detail_ToValue_ctor_helper(self->ptrD0);
        self->ptrD0 = nullptr;
        self->ptrD8 = nullptr;
        self->ptrE0 = nullptr;
    }
    if (self->ptr90 != nullptr) {
        bnet_impl_detail_ToValue_ctor_helper(self->ptr90);
        self->ptr90 = nullptr;
        self->ptr98 = nullptr;
        self->ptrA0 = nullptr;
    }
    if (self->ptr60 != nullptr) {
        bnet_impl_detail_ToValue_ctor_helper(self->ptr60);
        self->ptr60 = nullptr;
        self->ptr68 = nullptr;
        self->ptr70 = nullptr;
    }
    void* p0 = *reinterpret_cast<void**>(self);
    if (p0 != nullptr) {
        bnet_impl_detail_ToValue_ctor_helper(p0);
        *reinterpret_cast<void**>(self) = nullptr;
        *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 8) = nullptr;
        *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x10) = nullptr;
    }
}

// @f4 0x1426b06a0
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
    uint8_t unk60;
};

void* bnet_UgcComment_GetRefAuthorId(UnkObject* self) {
    return &self->unk60;
}

// @f4 0x1426b06c0
namespace ns_bnet_UgcComment_GetRefAvatar {
struct Obj { char m_pad[1]; };
Obj* bnet_UgcComment_GetRefAvatar(Obj* self) { return (Obj*)(self + 0x2f0); }
}   // namespace ns_bnet_UgcComment_GetRefAvatar

// @f4 0x1426b06f0
namespace ns_bnet_UgcComment_GetRefComment {
struct Obj { char m_pad[1]; };
Obj* bnet_UgcComment_GetRefComment(Obj* self) { return (Obj*)(self + 0xd0); }
}   // namespace ns_bnet_UgcComment_GetRefComment

// @f4 0x1426b0700
namespace ns_bnet_UgcComment_GetRefCommentId {
struct Obj { char m_pad[1]; };
Obj* bnet_UgcComment_GetRefCommentId(Obj* self) { return (Obj*)(self + 0x90); }
}   // namespace ns_bnet_UgcComment_GetRefCommentId

// @f4 0x1426b08b0
namespace ns_bnet_UgcComment_GetRefPublished {
struct Obj { char m_pad[1]; };
Obj* bnet_UgcComment_GetRefPublished(Obj* self) { return (Obj*)(self + 0x410); }
}   // namespace ns_bnet_UgcComment_GetRefPublished

// @f4 0x1426b0930
namespace ns_bnet_UgcComment_GetRefUpdated {
struct Obj { char m_pad[1]; };
Obj* bnet_UgcComment_GetRefUpdated(Obj* self) { return (Obj*)(self + 0x458); }
}   // namespace ns_bnet_UgcComment_GetRefUpdated

// @f4 0x1426b0990
// Returns its argument unchanged.
void* bnet_UgcComment_GetRefUsername(void* object)
{
    return object;
}
