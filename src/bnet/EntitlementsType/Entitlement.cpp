// Functions of bnet/EntitlementsType/Entitlement in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdexcept>
#include <vector>
#include <new>
#include <string.h>
#include <stddef.h>
#include <algorithm>
#include <cstring>
#include <stdint.h>
#include <memory>
#include <type_traits>
#include "shared/Quad.h"

// @f4 0x142672a60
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
    char pad0[0x8];
    RangeBuf m0;
    char pad1[0x30];
    RangeBuf m1;
    char pad2[0xc8];
    RangeBuf m2;
    char pad3[0x38];
    RangeBuf m3;
    char pad4[0x38];
    RangeBuf m4;
    char pad5[0x38];
    RangeBuf m5;
    char pad6[0x30];
    RangeBuf m6;
    char pad7[0x50];
    Small m7;
    char pad8[0x100];
    Quad m8;
    char pad9[0x20];
    Quad m9;
};
Holder* bnet_EntitlementsType_Entitlement_ctor(Holder* self) {
    self->m0.Init();
    self->m1.Init();
    self->m2.Init();
    self->m3.Init();
    self->m4.Init();
    self->m5.Init();
    self->m6.Init();
    self->m7.Init();
    self->m8.Init();
    self->m9.Init();
    return self;
}

// @f4 0x142672f70
namespace ns_bnet_EntitlementsType_Entitlement_dtor {
extern void (*bnet_impl_detail_ToValue_ctor_helper_address)(void* p);   // the Bethesda.net free function

namespace bnet
{
namespace _impl
{
    // src: RTTI (bnet::_impl::StdAllocator<T>, reduced)
    template <class T>
    class StdAllocator
    {
    public:
        typedef T value_type;
        typedef T* pointer;
        typedef const T* const_pointer;
        typedef T& reference;
        typedef const T& const_reference;
        typedef size_t size_type;
        typedef ptrdiff_t difference_type;

        template <class U>
        struct rebind
        {
            typedef StdAllocator<U> other;
        };

        StdAllocator() {}
        template <class U>
        StdAllocator(const StdAllocator<U>&) {}

        T* allocate(size_t count);
        void deallocate(T* p, size_t) { bnet_impl_detail_ToValue_ctor_helper_address(p); }
    };
}
}

typedef std::vector<char, bnet::_impl::StdAllocator<char> > HeapChars;

// Reasoned: a fixed-capacity string whose destructor empties it first (heap vector, length).
struct ClearedString
{
    ~ClearedString()
    {
        if (m_heap.begin() != m_heap.end())
            m_heap.clear();
        m_length = 0;
    }

    HeapChars m_heap;     // 00
    size_t m_length;      // 18
};

// Reasoned: a Bethesda.net record of fixed-capacity strings; only the heap parts matter to its destructor.
// A string of one of the capacities.
template <int kPart>
struct HeapText
{
    HeapChars m_heap;
};

// A number and the name that goes with it.
template <int kPart>
struct Identifier
{
    uint64_t m_id;
    HeapChars m_name;
    char pad020[0x40];
};

struct Record_142672f70
{
    __forceinline ~Record_142672f70() {}

    Identifier<0> m_s000;       // 000
    HeapText<0> m_s060;         // 060
    char pad078[0x148 - 0x78];
    Identifier<1> m_s148;       // 148
    Identifier<2> m_s1a8;       // 1a8
    Identifier<3> m_s208;       // 208
    Identifier<4> m_s268;       // 268
    HeapText<1> m_s2c8;         // 2c8
    char pad2e0[0x450 - 0x2e0];
    ClearedString m_s450;       // 450
    char pad470[0x490 - 0x470];
    ClearedString m_s490;       // 490
};

// src: reasoned. Destroys the record's strings (the record's destructor).
void bnet_EntitlementsType_Entitlement_dtor(Record_142672f70* apRecord)
{
    apRecord->Record_142672f70::~Record_142672f70();
}
}   // namespace ns_bnet_EntitlementsType_Entitlement_dtor

// @f4 0x142673680
namespace ns_bnet_EntitlementsType_Entitlement_operator_assign {
template <size_t N> struct BNetText {
  std::vector<char> buffer;
  size_t length;
  char local[N];
  const char *text() const { return buffer.capacity() ? buffer.data() : local; }
  void append(const char *, size_t);
  BNetText &operator=(const BNetText &rhs) {
    length = 0;
    local[0] = 0;
    buffer.clear();
    append(rhs.text(), rhs.length);
    return *this;
  }
};
void bnet_impl_detail_FixedString_Append_50_0(BNetText<50> *, const char *, size_t);
void bnet_impl_detail_FixedString_Append_200_uint64(BNetText<200> *, const char *, size_t);
void bnet_impl_detail_FixedString_Append_80_uint64(BNetText<80> *, const char *, size_t);
template <> inline void BNetText<50>::append(const char *s, size_t n) {
  bnet_impl_detail_FixedString_Append_50_0(this, s, n);
}
template <> inline void BNetText<200>::append(const char *s, size_t n) {
  bnet_impl_detail_FixedString_Append_200_uint64(this, s, n);
}
template <> inline void BNetText<80>::append(const char *s, size_t n) {
  bnet_impl_detail_FixedString_Append_80_uint64(this, s, n);
}
struct EntitlementIdentifier {
  unsigned status, id;
  BNetText<50> name;
};
struct BNetFixedString {
  void *type;
  size_t used;
  char text[256];
  void bnet_impl_detail_FixedString_Append_char_256_0_1_uint64(const char *, size_t);
  BNetFixedString &operator=(const BNetFixedString &rhs) {
    used = 0;
    text[0] = 0;
    bnet_impl_detail_FixedString_Append_char_256_0_1_uint64(rhs.text, rhs.used);
    return *this;
  }
};
struct RecordList {
  void *first, *last, *limit;
  size_t count;
  char storage[32];
};
void bnet_impl_FixedVector_int_8_1_bnet_impl_StdAllocator_int_operator_assign(RecordList *, const RecordList *);
void bnet_impl_FixedVector_operator_assign_Platform_8(RecordList *, const RecordList *);
struct Entitlement {
  EntitlementIdentifier entitlementID;
  BNetText<200> description;
  EntitlementIdentifier categoryID, publisherID, productID, franchiseID;
  BNetText<80> businessID;
  BNetFixedString inGameID;
  unsigned status;
  bool stackable, consumable, expired;
  RecordList platformIDs, platforms;
};
Entitlement *bnet_EntitlementsType_Entitlement_operator_assign(Entitlement *dest, const Entitlement *src) {
  dest->entitlementID = src->entitlementID;
  dest->description = src->description;
  dest->categoryID = src->categoryID;
  dest->publisherID = src->publisherID;
  dest->productID = src->productID;
  dest->franchiseID = src->franchiseID;
  dest->businessID = src->businessID;
  dest->inGameID = src->inGameID;
  dest->status = src->status;
  dest->stackable = src->stackable;
  dest->consumable = src->consumable;
  dest->expired = src->expired;
  bnet_impl_FixedVector_int_8_1_bnet_impl_StdAllocator_int_operator_assign(&dest->platformIDs, &src->platformIDs);
  bnet_impl_FixedVector_operator_assign_Platform_8(&dest->platforms, &src->platforms);
  return dest;
}
}   // namespace ns_bnet_EntitlementsType_Entitlement_operator_assign

// @f4 0x1426cef00
namespace ns_bnet_EntitlementsType_Entitlement_ctor_2 {
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void *);
namespace bnet {
enum Platform : int;
namespace _impl {
template <class T> class StdAllocator : public std::allocator<T> {
public:
  template <class U> struct rebind {
    typedef StdAllocator<U> other;
  };
  void deallocate(T *p, size_t) { bnet_impl_detail_ToValue_ctor_helper(p); }
  T *allocate(size_t);
};
} // namespace _impl
} // namespace bnet
template <size_t N> struct BNetText {
  std::vector<char, bnet::_impl::StdAllocator<char>> buffer;
  size_t length;
  char local[N];
  const char *text() const { return buffer.capacity() ? buffer.data() : local; }
  void append(const char *, size_t);
  BNetText(const BNetText &rhs) {
    length = 0;
    local[0] = 0;
    buffer.clear();
    append(rhs.text(), rhs.length);
  }
};
void bnet_impl_detail_FixedString_Append_50_0(BNetText<50> *, const char *, size_t);
void bnet_impl_detail_FixedString_Append_200_uint64(BNetText<200> *, const char *, size_t);
void bnet_impl_detail_FixedString_Append_80_uint64(BNetText<80> *, const char *, size_t);
template <> inline void BNetText<50>::append(const char *s, size_t n) {
  bnet_impl_detail_FixedString_Append_50_0(this, s, n);
}
template <> inline void BNetText<200>::append(const char *s, size_t n) {
  bnet_impl_detail_FixedString_Append_200_uint64(this, s, n);
}
template <> inline void BNetText<80>::append(const char *s, size_t n) {
  bnet_impl_detail_FixedString_Append_80_uint64(this, s, n);
}
template <int kPart> struct EntitlementIdentifier {
  unsigned status, id;
  BNetText<50> name;

  ~EntitlementIdentifier();
};
struct BNetFixedString {
  void *type;
  size_t used;
  char text[256];
  void bnet_impl_detail_FixedString_Append_char_256_0_1_uint64(const char *, size_t);
  BNetFixedString(const BNetFixedString &rhs) {
    used = 0;
    text[0] = 0;
    bnet_impl_detail_FixedString_Append_char_256_0_1_uint64(rhs.text, rhs.used);
  }
};
template <class T> struct RecordList {
  std::vector<T, bnet::_impl::StdAllocator<T>> records;
  size_t count;
  T local[8];
};
struct PlatformIDs;
struct Platforms;
PlatformIDs *bnet_impl_FixedVector_int_8_1_bnet_impl_StdAllocator_int_operator_assign(PlatformIDs *, const PlatformIDs *);
Platforms *bnet_impl_FixedVector_operator_assign_Platform_8(Platforms *, const Platforms *);
struct PlatformIDs : RecordList<int> {
  PlatformIDs(const PlatformIDs &src) {
    count = 0;
    bnet_impl_FixedVector_int_8_1_bnet_impl_StdAllocator_int_operator_assign(this, &src);
  }
};
struct Platforms : RecordList<bnet::Platform> {
  Platforms(const Platforms &src) {
    count = 0;
    bnet_impl_FixedVector_operator_assign_Platform_8(this, &src);
  }
};
struct Entitlement {
  Entitlement(const Entitlement &);
  EntitlementIdentifier<0> entitlementID;
  BNetText<200> description;
  EntitlementIdentifier<1> categoryID;
  EntitlementIdentifier<2> publisherID;
  EntitlementIdentifier<3> productID;
  EntitlementIdentifier<4> franchiseID;
  BNetText<80> businessID;
  BNetFixedString inGameID;
  unsigned status;
  bool stackable, consumable, expired;
  PlatformIDs platformIDs;
  Platforms platforms;
};

// src: reasoned from the entitlement assignment and member order
Entitlement::Entitlement(const Entitlement &src)
    : entitlementID(src.entitlementID), description(src.description),
      categoryID(src.categoryID), publisherID(src.publisherID), productID(src.productID),
      franchiseID(src.franchiseID), businessID(src.businessID), inGameID(src.inGameID),
      status(src.status), stackable(src.stackable), consumable(src.consumable),
      expired(src.expired), platformIDs(src.platformIDs), platforms(src.platforms) {}
}   // namespace ns_bnet_EntitlementsType_Entitlement_ctor_2
