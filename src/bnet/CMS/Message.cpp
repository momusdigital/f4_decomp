// Functions of bnet/CMS/Message in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <memory>
#include <vector>
#include "shared/Quad.h"

// @f4 0x142693360
extern void bnet_impl_detail_FixedString_Append_500_uint64(void *, const char *, size_t);
extern void bnet_impl_detail_FixedString_Append_33_uint64(void *, const char *, size_t);

namespace bnet {
namespace _impl {
template <class T> class StdAllocator {
public:
  typedef T value_type;
  typedef T *pointer;
  typedef const T *const_pointer;
  typedef T &reference;
  typedef const T &const_reference;
  typedef size_t size_type;
  typedef ptrdiff_t difference_type;
  template <class U> struct rebind {
    typedef StdAllocator<U> other;
  };
  StdAllocator() {}
  template <class U> StdAllocator(const StdAllocator<U> &) {}
  T *allocate(size_t count);
  void deallocate(T *data, size_t count);
};
namespace _detail {
template <class Char, unsigned N, int Resize = 1, int Terminate = 1,
          class Alloc = StdAllocator<Char>>
class FixedString {
  std::vector<Char, Alloc> m_dynamicBuffer;
  size_t m_length;
  Char m_buffer[N];
  void Append(const char *, size_t);

public:
  FixedString(const FixedString &source) : m_length(0) {
    m_buffer[0] = 0;
    m_dynamicBuffer.clear();
    const size_t length = source.m_length;
    const Char *data = source.m_dynamicBuffer.capacity()
                           ? source.m_dynamicBuffer.data()
                           : source.m_buffer;
    Append(data, length);
  }
};
template <>
inline void FixedString<char, 500>::Append(const char *src, size_t count) {
  bnet_impl_detail_FixedString_Append_500_uint64(this, src, count);
}
template <>
inline void FixedString<char, 33>::Append(const char *src, size_t count) {
  bnet_impl_detail_FixedString_Append_33_uint64(this, src, count);
}
} // namespace _detail
template <unsigned N, int Grow = 1, int Terminate = 1,
          class Alloc = StdAllocator<char>>
class FixedString
    : public _detail::FixedString<char, N, Grow, Terminate, Alloc> {};
} // namespace _impl
using _impl::FixedString;
enum Language : unsigned;
namespace CMS {
enum TypeId : unsigned;
enum MessageId : unsigned;
class Message {
  TypeId m_typeId;
  MessageId m_messageId;
  Language m_language;
  FixedString<64> m_title;
  FixedString<500> m_content;
  FixedString<32> m_version;
  FixedString<33> m_creationDate;
  FixedString<64> m_author;
  FixedString<33> m_modificationDate;
  FixedString<64> m_lastEditor;
  FixedString<10> m_languageCode;

public:
  Message(const Message &other);
};
// src: PC_PDB_2019 0x142693360
Message::Message(const Message &other)
    : m_typeId(other.m_typeId), m_messageId(other.m_messageId),
      m_language(other.m_language), m_title(other.m_title),
      m_content(other.m_content), m_version(other.m_version),
      m_creationDate(other.m_creationDate), m_author(other.m_author),
      m_modificationDate(other.m_modificationDate),
      m_lastEditor(other.m_lastEditor), m_languageCode(other.m_languageCode) {}
} // namespace CMS
} // namespace bnet

// @f4 0x1426935f0
namespace ns_bnet_CMS_Message_ctor_2 {
// src: reasoned
struct RangeBuf {
    volatile uint64_t pBegin, pCur; uint64_t pEnd, pCap;
    volatile uint8_t bFlag;
    void Init() { pBegin = 0; pCur = 0; pEnd = 0; pCap = 0; bFlag = 0; pCur = pBegin; }
};
// src: reasoned
struct Small { uint64_t v; uint8_t f; void Init() { v = 0; f = 0; } };
// src: reasoned
struct Triple { uint64_t a, b, c; void Init() { a = 0; b = 0; c = 0; } };
// src: reasoned
struct Head { uint64_t a; uint32_t b; void Init() { a = (uint64_t)-1; b = 0xf; } };
struct Holder {
    Head m0;
    RangeBuf m1;
    char pad2[0x38];
    RangeBuf m2;
    char pad3[0x1f0];
    RangeBuf m3;
    char pad4[0x18];
    RangeBuf m4;
    char pad5[0x20];
    RangeBuf m5;
    char pad6[0x38];
    RangeBuf m6;
    char pad7[0x20];
    RangeBuf m7;
    char pad8[0x38];
    RangeBuf m8;
};
Holder* bnet_CMS_Message_ctor_2(Holder* self) {
    self->m0.Init();
    self->m1.Init();
    self->m2.Init();
    self->m3.Init();
    self->m4.Init();
    self->m5.Init();
    self->m6.Init();
    self->m7.Init();
    self->m8.Init();
    return self;
}
}   // namespace ns_bnet_CMS_Message_ctor_2

// @f4 0x142693960
namespace ns_bnet_CMS_Message_dtor {
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);

struct Holder {
    uint8_t unk00[0x10];
    void* block10;
    void* block18;
    void* block20;
    uint8_t unk28[0x48];
    void* block70;
    void* block78;
    void* block80;
    uint8_t unk88[0x200];
    void* block288;
    void* block290;
    void* block298;
    uint8_t unk2a0[0x28];
    void* block2c8;
    void* block2d0;
    void* block2d8;
    uint8_t unk2e0[0x30];
    void* block310;
    void* block318;
    void* block320;
    uint8_t unk328[0x48];
    void* block370;
    void* block378;
    void* block380;
    uint8_t unk388[0x30];
    void* block3b8;
    void* block3c0;
    void* block3c8;
    uint8_t unk3d0[0x48];
    void* block418;
    void* block420;
    void* block428;
};

void bnet_CMS_Message_dtor(Holder* holder)
{
    if (holder->block418) {
        bnet_impl_detail_ToValue_ctor_helper(holder->block418);
        holder->block418 = 0;
        holder->block420 = 0;
        holder->block428 = 0;
    }
    if (holder->block3b8) {
        bnet_impl_detail_ToValue_ctor_helper(holder->block3b8);
        holder->block3b8 = 0;
        holder->block3c0 = 0;
        holder->block3c8 = 0;
    }
    if (holder->block370) {
        bnet_impl_detail_ToValue_ctor_helper(holder->block370);
        holder->block370 = 0;
        holder->block378 = 0;
        holder->block380 = 0;
    }
    if (holder->block310) {
        bnet_impl_detail_ToValue_ctor_helper(holder->block310);
        holder->block310 = 0;
        holder->block318 = 0;
        holder->block320 = 0;
    }
    if (holder->block2c8) {
        bnet_impl_detail_ToValue_ctor_helper(holder->block2c8);
        holder->block2c8 = 0;
        holder->block2d0 = 0;
        holder->block2d8 = 0;
    }
    if (holder->block288) {
        bnet_impl_detail_ToValue_ctor_helper(holder->block288);
        holder->block288 = 0;
        holder->block290 = 0;
        holder->block298 = 0;
    }
    if (holder->block70) {
        bnet_impl_detail_ToValue_ctor_helper(holder->block70);
        holder->block70 = 0;
        holder->block78 = 0;
        holder->block80 = 0;
    }
    if (holder->block10) {
        bnet_impl_detail_ToValue_ctor_helper(holder->block10);
        holder->block10 = 0;
        holder->block18 = 0;
        holder->block20 = 0;
    }
}
}   // namespace ns_bnet_CMS_Message_dtor
