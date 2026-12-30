// Functions of bnet/UgcNotification in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <memory>
#include <stdint.h>
#include <new>
#include <utility>
#include <vector>

// @f4 0x142638a70
struct Block {
    void* data;
    void* end;
    void* capacity;
};

struct Holder {
    Block blockA;           // 0x00
    uint8_t unk18[0x18];
    Block blockB;           // 0x30
    uint8_t unk48[0x20];
    Block blockC;           // 0x68
    uint8_t unk80[0x108];
    Block blockD;           // 0x188
    uint8_t unk1A0[0x30];
    Block blockE;           // 0x1d0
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

void bnet_UgcNotification_dtor(void* object)
{
    Holder* holder = (Holder*)object;
    Release(&holder->blockE);
    Release(&holder->blockD);
    Release(&holder->blockC);
    Release(&holder->blockB);
    Release(&holder->blockA);
}

// @f4 0x1426aa010
// src: reasoned string layout and field names
template <size_t Capacity>
class NotificationString
{
    char* data;
    size_t length;
    size_t capacity;
    void* allocator;
    char inlineData[Capacity];

};

// src: mapped fixed-string constructor symbols
struct FixedString
{
    NotificationString<14> text;

    FixedString(FixedString&& other);
    ~FixedString();
};

namespace bnet
{
// src: fixed-string move constructors
template <size_t Capacity>
class MovableNotificationString
{
    NotificationString<Capacity> text;

public:
    MovableNotificationString(MovableNotificationString&& other);
    ~MovableNotificationString();
};

typedef MovableNotificationString<20> NotificationTitle;
typedef MovableNotificationString<256> NotificationMessage;
typedef MovableNotificationString<33> NotificationSource;
typedef MovableNotificationString<10> NotificationCategory;

void bnet_impl_detail_FixedString_ctor_char_20(NotificationTitle& destination, NotificationTitle&& source);
void bnet_impl_detail_FixedString_ctor_char_256(NotificationMessage& destination, NotificationMessage&& source);
void bnet_impl_detail_FixedString_ctor_char_33(NotificationSource& destination, NotificationSource&& source);
void bnet_impl_detail_FixedString_ctor_char_10(NotificationCategory& destination, NotificationCategory&& source);

template <>
inline MovableNotificationString<20>::MovableNotificationString(NotificationTitle&& other)
{
    bnet_impl_detail_FixedString_ctor_char_20(*this, std::move(other));
}

template <>
inline MovableNotificationString<256>::MovableNotificationString(NotificationMessage&& other)
{
    auto& destination = *this;
    auto&& source = std::move(other);
    bnet_impl_detail_FixedString_ctor_char_256(destination, std::move(source));
}

template <>
inline MovableNotificationString<33>::MovableNotificationString(NotificationSource&& other)
{
    bnet_impl_detail_FixedString_ctor_char_33(*this, std::move(other));
}

template <>
inline MovableNotificationString<10>::MovableNotificationString(NotificationCategory&& other)
{
    auto& destination = *this;
    auto&& source = std::move(other);
    bnet_impl_detail_FixedString_ctor_char_10(destination, std::move(source));
}

// src: RTTI and reasoned field names
struct UgcNotification
{
    FixedString identifier;
    NotificationTitle title;
    NotificationMessage message;
    NotificationSource source;
    NotificationCategory category;

    UgcNotification(UgcNotification&& other);
};

UgcNotification::UgcNotification(UgcNotification&& other)
    : identifier(std::move(other.identifier))
    , title(std::move(other.title))
    , message(std::move(other.message))
    , source(std::move(other.source))
    , category(std::move(other.category))
{
}
}

// @f4 0x1426b0690
// Returns its argument unchanged.
void* bnet_UgcNotification_GetRefAction(void* object)
{
    return object;
}

// @f4 0x1426b0720
namespace ns_bnet_UgcNotification_GetRefContentId {
struct Obj { char m_pad[1]; };
Obj* bnet_UgcNotification_GetRefContentId(Obj* self) { return (Obj*)(self + 0x1d0); }
}   // namespace ns_bnet_UgcNotification_GetRefContentId

// @f4 0x1426b08a0
namespace ns_bnet_UgcNotification_GetRefPubished {
struct Obj { char m_pad[1]; };
Obj* bnet_UgcNotification_GetRefPubished(Obj* self) { return (Obj*)(self + 0x188); }
}   // namespace ns_bnet_UgcNotification_GetRefPubished

// @f4 0x1426b0920
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint8_t unk30;
};

void* bnet_UgcNotification_GetRefText(UnkObject* self) {
    return &self->unk30;
}

// @f4 0x1426b0970
// bnet_UgcNotification_GetRefUrl: returns the address of the sub-object at offset 0x68.
// src: reasoned name from the field-address-return shape.
struct Self {
    void* f00; void* f08; void* f10; void* f18; void* f20; void* f28; void* f30;
    void* f38; void* f40; void* f48; void* f50; void* f58; void* f60;
    char  value68;
};

void* bnet_UgcNotification_GetRefUrl(Self* self) {
    return &self->value68;
}
