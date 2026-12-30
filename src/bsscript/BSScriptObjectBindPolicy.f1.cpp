// Functions of bsscript/BSScriptObjectBindPolicy in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <emmintrin.h>
#include <stdlib.h>
#include <intrin.h>
#include <algorithm>
#include <vector>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "BSSimpleList.h"
#include "Setting.h"
#include <chrono>
#include <string.h>
#include <type_traits>
#include "shared/Sink.h"

// @f4 0x142688160
namespace ns_std_swap_bnet_impl_FixedString_32_1_0_bnet_impl_StdAllocator_char {
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);

// the 32-character fixed string's append helper (its template name is not bound)
class DynFixedString
{
public:
    void Append(const char* text, unsigned __int64 count);
};

namespace bnet {
namespace _impl {
template <class T> class StdAllocator;
}
}

namespace std {
template <class T, class Allocator>
class vector
{
public:
    vector() : first(0), capacityEnd(0) {}

    ~vector()
    {
        if (first)
            bnet_impl_detail_ToValue_ctor_helper(first);
    }

    vector& operator=(vector&& other);

    bool HasStorage() const { return capacityEnd - first != 0; }
    void clear() { last = first; }

private:
    T* first;
    T* last;
    T* capacityEnd;
};
}

namespace bnet {
namespace _impl {
namespace _detail {
template <class T, unsigned int Capacity, bool Grow, bool Terminate, class Allocator>
class FixedString
{
public:
    FixedString(FixedString&& other)
    {
        Clear();
        MoveFrom(other);
        other.Clear();
    }

    __forceinline void Swap(FixedString& other)
    {
        FixedString temporary(static_cast<FixedString&&>(*this));
        const unsigned __int64 savedLength = temporary.length;

        Clear();
        MoveFrom(other);
        other.Clear();

        other.Clear();
        if (temporary.storage.HasStorage())
        {
            other.storage = static_cast<std::vector<T, Allocator>&&>(temporary.storage);
            other.length = temporary.length;
        }
        else
        {
            other.Append(temporary.local, savedLength);
        }
    }

private:
    void Append(const T* text, unsigned __int64 count)
    {
        reinterpret_cast<DynFixedString*>(this)->Append(text, count);
    }

    void Clear()
    {
        length = 0;
        local[0] = 0;
        storage.clear();
    }

    void MoveFrom(FixedString& other)
    {
        if (other.storage.HasStorage())
        {
            storage = static_cast<std::vector<T, Allocator>&&>(other.storage);
            length = other.length;
        }
        else
        {
            Append(other.local, other.length);
        }
    }

    std::vector<T, Allocator> storage;
    unsigned __int64 length;
    T local[Capacity];
};
}
}
}

typedef bnet::_impl::_detail::FixedString<char, 32, true, true,
    bnet::_impl::StdAllocator<char> > String;

void std_swap_bnet_impl_FixedString_32_1_0_bnet_impl_StdAllocator_char(String& first, String& second)
{
    first.Swap(second);
}
}   // namespace ns_std_swap_bnet_impl_FixedString_32_1_0_bnet_impl_StdAllocator_char

// @f4 0x142698dd0
extern const unsigned Sha256_Final_helper_data[64];

void Sha256_Update_helper(unsigned *state, const unsigned block[16]) {
  unsigned working[8], schedule[16];
  for (unsigned n = 0; n < 8; ++n)
    working[n] = state[n];
  for (unsigned base = 0; base < 64; base += 16) {
    // The previous 16 words form a ring. The next slot supplies the word from
    // 15 rounds ago.
    size_t next = 1;
    for (unsigned i = 0; i < 16; ++i, ++next) {
      unsigned word;
      if (base) {
        unsigned y = schedule[(i - 2) & 15], x = schedule[next & 15];
        unsigned &dst = schedule[(next - 1) & 15];
        dst += (_rotr(x, 7) ^ _rotr(x, 18) ^ (x >> 3)) +
               (_rotr(y, 17) ^ _rotr(y, 19) ^ (y >> 10)) +
               schedule[(i - 7) & 15];
        word = dst;
      } else {
        word = schedule[i] = block[i];
      }
      unsigned e = working[(4 - i) & 7], f = working[(5 - i) & 7],
               g = working[(6 - i) & 7];
      unsigned &h = working[(7 - i) & 7];
      h += (_rotr(e, 6) ^ _rotr(e, 11) ^ _rotr(e, 25)) + (g ^ (e & (f ^ g))) +
           Sha256_Final_helper_data[base + i] + word;
      working[(3 - i) & 7] += h;
      unsigned a = working[(0u - i) & 7], b = working[(1 - i) & 7],
               c = working[(2 - i) & 7];
      h += (_rotr(a, 2) ^ _rotr(a, 13) ^ _rotr(a, 22)) +
           ((a & b) | (c & (a | b)));
    }
  }
  for (unsigned i = 0; i < 8; ++i)
    state[i] += working[i];
}

// @f4 0x142699000
namespace ns_Sha256_Update {
// src: reasoned name (SHA-256 style update (eight 32-bit state words, 64-bit byte count,
// 64-byte block buffer packed big-endian into sixteen words before the transform).
struct Sha256Context
{
    unsigned int     state[8];   // 00
    unsigned __int64 count;      // 20
    unsigned char    buffer[64]; // 28
};

void Sha256_Update_helper(Sha256Context* ctx, const unsigned int* block);

void Sha256Update(Sha256Context* ctx, const unsigned char* data, unsigned __int64 len)
{
    unsigned int words[16];
    unsigned int index = (unsigned int)ctx->count & 0x3f;
    while (len--) {
        ctx->buffer[index] = *data++;
        ++ctx->count;
        if (++index == 64) {
            index = 0;
            unsigned int* w = words;
            for (unsigned int i = 0; i < 16; ++i) {
                unsigned int x = ctx->buffer[i * 4];
                x = (x << 8) + ctx->buffer[i * 4 + 1];
                x = (x << 8) + ctx->buffer[i * 4 + 2];
                x = (x << 8) + ctx->buffer[i * 4 + 3];
                *w++ = x;
            }
            Sha256_Update_helper(ctx, words);
        }
    }
}
}   // namespace ns_Sha256_Update

// @f4 0x1426990e0
namespace ns_Sha256_Final_helper {
extern const unsigned char Sha256_Final_helper_data[];

struct Sha256Ctx
{
    unsigned int state[8];
    unsigned int count[2];
    unsigned char buffer[64];
};

// SHA-256 block compression, public-domain algorithm. // src: PDB 1.10.155 (sub_1426990E0)
unsigned int Sha256_Final_helper(Sha256Ctx* ctx)
{
    unsigned int W[16];
    unsigned int data32[16];
    unsigned int T[8];
    unsigned int j;
    unsigned int i;
    unsigned int k;
    const unsigned int* K = (const unsigned int*)Sha256_Final_helper_data;

    for (k = 0; k < 16; ++k)
        data32[k] = ((unsigned int)ctx->buffer[k * 4] << 24)
                  + ((unsigned int)ctx->buffer[k * 4 + 1] << 16)
                  + ((unsigned int)ctx->buffer[k * 4 + 2] << 8)
                  + ((unsigned int)ctx->buffer[k * 4 + 3]);

    for (j = 0; j < 8; ++j)
        T[j] = ctx->state[j];

    for (j = 0; j < 64; j += 16)
    {
        for (i = 0; i < 16; ++i)
        {
            unsigned int kIndex = i + j;
            T[(7 - i) & 7] += (_rotr(T[(4 - i) & 7], 6) ^ _rotr(T[(4 - i) & 7], 11) ^ _rotr(T[(4 - i) & 7], 25))
                            + (T[(6 - i) & 7] ^ (T[(4 - i) & 7] & (T[(5 - i) & 7] ^ T[(6 - i) & 7])))
                            + K[kIndex]
                            + (j ? (W[i & 15] += (_rotr(W[(i + 1) & 15], 7) ^ _rotr(W[(i + 1) & 15], 18) ^ (W[(i + 1) & 15] >> 3))
                                                 + (_rotr(W[(i - 2) & 15], 17) ^ _rotr(W[(i - 2) & 15], 19) ^ (W[(i - 2) & 15] >> 10))
                                                 + W[(i - 7) & 15])
                                 : (W[i] = data32[i]));
            T[(3 - i) & 7] += T[(7 - i) & 7];
            T[(7 - i) & 7] += (_rotr(T[(0 - i) & 7], 2) ^ _rotr(T[(0 - i) & 7], 13) ^ _rotr(T[(0 - i) & 7], 22))
                            + ((T[(0 - i) & 7] & T[(1 - i) & 7]) | (T[(2 - i) & 7] & (T[(0 - i) & 7] | T[(1 - i) & 7])));
        }
    }

    for (j = 0; j < 8; ++j)
        ctx->state[j] += T[j];
    return T[7];
}
}   // namespace ns_Sha256_Final_helper

// @f4 0x1426a5af0
namespace ns_std_Rotate_bnet_UgcReleaseNote_int64_bnet_UgcReleaseNote {
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void *);
namespace bnet {
template <unsigned Capacity> class FixedString {
  char *m_data;
  char *m_end, *m_capacityEnd;
  size_t m_length;
  char m_buffer[Capacity];

public:
  void releaseDynamicStorage() {
    if (m_data) {
      bnet_impl_detail_ToValue_ctor_helper(m_data);
      m_data = 0;
      m_end = 0;
      m_capacityEnd = 0;
    }
  }
};

class UgcReleaseNote;
extern void bnet_UgcReleaseNote_ctor(UgcReleaseNote *, const UgcReleaseNote &);
extern UgcReleaseNote &bnet_UgcReleaseNote_operator_assign(UgcReleaseNote *, const UgcReleaseNote &);
class UgcReleaseNote {
  FixedString<10> m_id;
  int m_version;
  FixedString<32> m_versionName;
  FixedString<512> m_description;
  int m_platform;
  FixedString<33> m_published, m_updated;

public:
  UgcReleaseNote(const UgcReleaseNote &other) { bnet_UgcReleaseNote_ctor(this, other); }
  UgcReleaseNote &operator=(const UgcReleaseNote &other) {
    return bnet_UgcReleaseNote_operator_assign(this, other);
  }
  ~UgcReleaseNote() {
    m_updated.releaseDynamicStorage();
    m_published.releaseDynamicStorage();
    m_description.releaseDynamicStorage();
    m_versionName.releaseDynamicStorage();
    m_id.releaseDynamicStorage();
  }
};
} // namespace bnet
// src: PDB 1.10.155
template void std::_Rotate(bnet::UgcReleaseNote *, bnet::UgcReleaseNote *,
                           bnet::UgcReleaseNote *, __int64 *,
                           bnet::UgcReleaseNote *);
}   // namespace ns_std_Rotate_bnet_UgcReleaseNote_int64_bnet_UgcReleaseNote

// @f4 0x1426a8480
namespace ns_std_swap_bnet_impl_FixedString_64_1_1_bnet_impl_StdAllocator_char {
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);

namespace bnet {
namespace _impl {
template <class T> class StdAllocator;
}
}

namespace std {
template <class T, class Allocator>
class vector
{
public:
    vector() : first(0), capacityEnd(0) {}

    ~vector()
    {
        if (first)
            bnet_impl_detail_ToValue_ctor_helper(first);
    }

    vector& operator=(vector&& other);

    bool HasStorage() const { return capacityEnd - first != 0; }
    void clear() { last = first; }

private:
    T* first;
    T* last;
    T* capacityEnd;
};
}

namespace bnet {
namespace _impl {
namespace _detail {
template <class T, unsigned int Capacity, bool Grow, bool Terminate, class Allocator>
class FixedString
{
public:
    FixedString(FixedString&& other)
    {
        Clear();
        MoveFrom(other);
        other.Clear();
    }

    __forceinline void Swap(FixedString& other)
    {
        FixedString temporary(static_cast<FixedString&&>(*this));
        const unsigned __int64 savedLength = temporary.length;

        Clear();
        MoveFrom(other);
        other.Clear();

        other.Clear();
        if (temporary.storage.HasStorage())
        {
            other.storage = static_cast<std::vector<T, Allocator>&&>(temporary.storage);
            other.length = temporary.length;
        }
        else
        {
            other.Append(temporary.local, savedLength);
        }
    }

private:
    void Append(const T* text, unsigned __int64 count);

    void Clear()
    {
        length = 0;
        local[0] = 0;
        storage.clear();
    }

    void MoveFrom(FixedString& other)
    {
        if (other.storage.HasStorage())
        {
            storage = static_cast<std::vector<T, Allocator>&&>(other.storage);
            length = other.length;
        }
        else
        {
            Append(other.local, other.length);
        }
    }

    std::vector<T, Allocator> storage;
    unsigned __int64 length;
    T local[Capacity];
};
}
}
}

typedef bnet::_impl::_detail::FixedString<char, 64, true, true,
    bnet::_impl::StdAllocator<char> > String;

void std_swap_bnet_impl_FixedString_64_1_1_bnet_impl_StdAllocator_char(String& first, String& second)
{
    first.Swap(second);
}
}   // namespace ns_std_swap_bnet_impl_FixedString_64_1_1_bnet_impl_StdAllocator_char

// @f4 0x1426a85d0
namespace ns_std_swap_bnet_impl_FixedString_128_1_1_bnet_impl_StdAllocator_char {
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);

namespace bnet {
namespace _impl {
template <class T> class StdAllocator;
}
}

namespace std {
template <class T, class Allocator>
class vector
{
public:
    vector() : first(0), capacityEnd(0) {}

    ~vector()
    {
        if (first)
            bnet_impl_detail_ToValue_ctor_helper(first);
    }

    vector& operator=(vector&& other);

    bool HasStorage() const { return capacityEnd - first != 0; }
    void clear() { last = first; }

private:
    T* first;
    T* last;
    T* capacityEnd;
};
}

namespace bnet {
namespace _impl {
namespace _detail {
template <class T, unsigned int Capacity, bool Grow, bool Terminate, class Allocator>
class FixedString
{
public:
    FixedString(FixedString&& other)
    {
        Clear();
        MoveFrom(other);
        other.Clear();
    }

    __forceinline void Swap(FixedString& other)
    {
        FixedString temporary(static_cast<FixedString&&>(*this));
        const unsigned __int64 savedLength = temporary.length;

        Clear();
        MoveFrom(other);
        other.Clear();

        other.Clear();
        if (temporary.storage.HasStorage())
        {
            other.storage = static_cast<std::vector<T, Allocator>&&>(temporary.storage);
            other.length = temporary.length;
        }
        else
        {
            other.Append(temporary.local, savedLength);
        }
    }

private:
    void Append(const T* text, unsigned __int64 count);

    void Clear()
    {
        length = 0;
        local[0] = 0;
        storage.clear();
    }

    void MoveFrom(FixedString& other)
    {
        if (other.storage.HasStorage())
        {
            storage = static_cast<std::vector<T, Allocator>&&>(other.storage);
            length = other.length;
        }
        else
        {
            Append(other.local, other.length);
        }
    }

    std::vector<T, Allocator> storage;
    unsigned __int64 length;
    T local[Capacity];
};
}
}
}

typedef bnet::_impl::_detail::FixedString<char, 128, true, true,
    bnet::_impl::StdAllocator<char> > String;

void std_swap_bnet_impl_FixedString_128_1_1_bnet_impl_StdAllocator_char(String& first, String& second)
{
    first.Swap(second);
}
}   // namespace ns_std_swap_bnet_impl_FixedString_128_1_1_bnet_impl_StdAllocator_char

// @f4 0x1426a8880
namespace ns_std_swap_bnet_MediaImageFile {
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);

struct FixedString {
    char* begin;
    char* cur;
    char* storage;
    unsigned long long size;
    char inlineChar;
    FixedString(FixedString&& other);
    ~FixedString() { if (begin) bnet_impl_detail_ToValue_ctor_helper(begin); }
};

struct ScanState {
    int mode;
    void* source;
    int flags;
    void* first;
    void* second;
};

struct Scanner : FixedString {
    char buffer[0x150 - sizeof(FixedString)];
    ScanState state;
    Scanner(Scanner& other)
        : FixedString(static_cast<FixedString&&>(other))
    {
        state.mode = other.state.mode;
        state.source = other.state.source;
        state.flags = other.state.flags;
        state.first = other.state.first;
        state.second = other.state.second;
    }
};

void bnet_MediaImageFile_operator_assign(Scanner* self, Scanner* out);
void std_vector_char_bnet_impl_StdAllocator_char_operator_assign(Scanner* out, FixedString* text);
void bnet_impl_detail_FixedString_Append_300_uint64(Scanner* out, char* data, unsigned long long size);

// reasoned name
void std_swap_bnet_MediaImageFile(Scanner* self, Scanner* out)
{
    Scanner snapshot(*self);
    bnet_MediaImageFile_operator_assign(self, out);
    out->size = 0;
    out->inlineChar = 0;
    out->cur = out->begin;
    if (snapshot.storage - snapshot.begin) {
        std_vector_char_bnet_impl_StdAllocator_char_operator_assign(out, &snapshot);
        out->size = snapshot.size;
    } else {
        bnet_impl_detail_FixedString_Append_300_uint64(out, &snapshot.inlineChar, snapshot.size);
    }
    snapshot.size = 0;
    snapshot.inlineChar = 0;
    snapshot.cur = snapshot.begin;
    out->state.mode = snapshot.state.mode;
    out->state.source = snapshot.state.source;
    out->state.flags = snapshot.state.flags;
    out->state.first = snapshot.state.first;
    out->state.second = snapshot.state.second;
}
}   // namespace ns_std_swap_bnet_MediaImageFile

// @f4 0x1426a89e0
namespace ns_std_swap_bnet_MediaLink {
// src: reasoned name. std::swap for a Bethesda.net record made of a short fixed-capacity string, an int and a long
// fixed-capacity string: move the first into a temporary, move the second over the first, move the temporary over
// the second (the record's move assignment, bnet_MediaLink_operator_assign, is not inlined), then destroy the temporary.

extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* p);   // the Bethesda.net free function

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
        void deallocate(T* p, size_t) { bnet_impl_detail_ToValue_ctor_helper(p); }
    };
}
}

// src: shared symbol map (LocalFixedString: Bethesda.net fixed-capacity string, 0x68 bytes; heap vector first)
struct LocalFixedString
{
    LocalFixedString(LocalFixedString&& other);

    std::vector<char, bnet::_impl::StdAllocator<char> > m_heap;   // 00
    size_t m_length;                                              // 18
    char m_local[0x48];                                           // 20
};

// src: shared symbol map (FixedString: Bethesda.net fixed-capacity string, 0x150 bytes; heap vector first)
struct FixedString
{
    FixedString(FixedString&& other);

    std::vector<char, bnet::_impl::StdAllocator<char> > m_heap;   // 00
    size_t m_length;                                              // 18
    char m_local[0x130];                                          // 20
};

// The record (layout from the member-wise move).
struct Record
{
    Record(Record&& other)
        : m_name(static_cast<LocalFixedString&&>(other.m_name)),
          m_type(other.m_type),
          m_value(static_cast<FixedString&&>(other.m_value))
    {
    }

    Record& operator=(Record&& other);

    LocalFixedString m_name;    // 000
    int m_type;                      // 068
    FixedString m_value;   // 070
};

void bnet_MediaLink_operator_assign(Record* dest, Record* src);   // the record's move assignment

inline Record& Record::operator=(Record&& other)
{
    bnet_MediaLink_operator_assign(this, &other);
    return *this;
}

void std_swap_bnet_MediaLink(Record& a, Record& b)
{
    Record tmp(static_cast<Record&&>(a));
    a = static_cast<Record&&>(b);
    b = static_cast<Record&&>(tmp);
}
}   // namespace ns_std_swap_bnet_MediaLink

// @f4 0x1426a8ac0
namespace ns_std_swap_bnet_VCCS_Price {
extern unsigned __int64 bnet_impl_detail_ToValue_ctor_helper;

extern void bnet_VCCS_Price_ctor(void* dest, const void* src);
extern void bnet_VCCS_Price_operator_assign(void* dest, const void* src);
extern void bnet_VCCS_Currency_Info_dtor(void* info);
extern void bnet_impl_FixedVector_dtor_AssociatedMedia(void* vector);

// src: PDB 1.10.155 bnet::_impl::FixedString<200,1,1>
struct PriceTag
{
    unsigned __int64 m_begin;
    unsigned __int64 m_end;
    unsigned __int64 m_capacity;
    unsigned __int64 m_length;
    char m_buffer[200];

    ~PriceTag()
    {
        if (m_begin)
            reinterpret_cast<void (*)(void*)>(bnet_impl_detail_ToValue_ctor_helper)(reinterpret_cast<void*>(m_begin));
    }
};

// src: PDB 1.10.155 bnet::_impl::FixedVector<bnet::VCCS::AssociatedMedia,1,1>
struct PriceMedia
{
    char m_data[0x518];

    ~PriceMedia()
    {
        bnet_impl_FixedVector_dtor_AssociatedMedia(m_data);
    }
};

// src: PDB 1.10.155 bnet::Optional<bnet::VCCS::Currency::Info,1>
struct PriceCurrencyInfo
{
    char m_data[0xd8];
    bool m_has;
    char m_pad[7];

    ~PriceCurrencyInfo()
    {
        if (m_has)
        {
            bnet_VCCS_Currency_Info_dtor(m_data);
            m_has = false;
        }
    }
};

// src: PDB 1.10.155 bnet::VCCS::Price
struct Price
{
    int m_id;                        // 0x000
    char m_pad0[4];
    unsigned __int64 m_amount;       // 0x008
    unsigned __int64 m_originalAmount; // 0x010
    bool m_isOnSale;                 // 0x018
    char m_pad1[7];
    PriceTag m_tag;                  // 0x020
    unsigned __int64 m_startTime;    // 0x108
    unsigned __int64 m_endTime;      // 0x110
    PriceMedia m_media;              // 0x118
    PriceCurrencyInfo m_currencyInfo; // 0x630

    Price(const Price* other)
    {
        bnet_VCCS_Price_ctor(this, other);
    }
};

// src: PDB 1.10.155 std::swap<bnet::VCCS::Price>
void std_swap_bnet_VCCS_Price(Price* first, Price* second)
{
    Price temp(first);
    bnet_VCCS_Price_operator_assign(first, second);
    bnet_VCCS_Price_operator_assign(second, &temp);
}
}   // namespace ns_std_swap_bnet_VCCS_Price

// @f4 0x1426a8b80
namespace ns_std_swap_bnet_UgcReleaseNote {
// src: reasoned. A swap of two Bethesda.net records (0x330 bytes, a run of bnet FixedString fields): copy the first into a
// temporary, assign the second to the first, then the temporary to the second (std::swap before move semantics).

struct BnetRecord;
void bnet_UgcReleaseNote_ctor(BnetRecord* self, const BnetRecord* other);                         // copy constructor
BnetRecord* bnet_UgcReleaseNote_operator_assign(BnetRecord* self, const BnetRecord* other);         // operator=
void bnet_UgcReleaseNote_dtor(BnetRecord* self);                                                           // destructor

struct BnetRecord
{
    BnetRecord(const BnetRecord& other) { bnet_UgcReleaseNote_ctor(this, &other); }
    ~BnetRecord() { bnet_UgcReleaseNote_dtor(this); }
    BnetRecord& operator=(const BnetRecord& other) { return *bnet_UgcReleaseNote_operator_assign(this, &other); }

    char m_fields[0x330];   // strings and values, not used here
};

void SwapBnetRecords(BnetRecord& a, BnetRecord& b)
{
    BnetRecord tmp(a);
    a = b;
    b = tmp;
}
}   // namespace ns_std_swap_bnet_UgcReleaseNote

// @f4 0x1426c5420
namespace ns_bnet_SessionValidateConverter_CreateValidateSessionData_helper {
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);

// src: reasoned
struct JsonErrorMessage
{
    char* heapBegin;
    char* heapEnd;
    char* heapCapacity;
    size_t inlineLength;
    char inlineText[64];

    JsonErrorMessage() : heapBegin(0), heapCapacity(0), inlineLength(0)
    {
        inlineText[0] = '\0';
        // Q14: Initialization order.
        heapEnd = heapBegin;
    }

    ~JsonErrorMessage()
    {
        if (heapBegin)
            bnet_impl_detail_ToValue_ctor_helper(heapBegin);
    }

    const char* c_str() const
    {
        return heapCapacity == heapBegin ? inlineText : heapBegin;
    }
};

struct JsonValue;

// src: reasoned
struct JsonErrorSink
{
    char* storage;
    size_t length;
    char firstCharacter;

    void Assign(const char* text);
};

int bnet_ElementNode_GetInteger(JsonValue* object, const char* key, int32_t* seconds);
JsonErrorMessage* bnet_impl_detail_FixedString_format_64_1(JsonErrorMessage* message, const char* format, ...);
void bnet_impl_detail_FixedString_Append_char_512(JsonErrorSink* error, const char* text);

inline void JsonErrorSink::Assign(const char* text)
{
    length = 0;
    firstCharacter = '\0';
    bnet_impl_detail_FixedString_Append_char_512(this, text);
}

// src: reasoned
struct JsonLookup
{
    JsonValue* object;
    JsonErrorSink* error;

    std::chrono::system_clock::time_point bnet_SessionValidateConverter_CreateValidateSessionData_helper(const char* key);
};

// src: reasoned
std::chrono::system_clock::time_point JsonLookup::bnet_SessionValidateConverter_CreateValidateSessionData_helper(const char* key)
{
    int32_t seconds;
    if (bnet_ElementNode_GetInteger(object, key, &seconds) == 0) {
        return std::chrono::system_clock::now() + std::chrono::seconds(seconds);
    } else {
        JsonErrorMessage message;
        error->Assign(bnet_impl_detail_FixedString_format_64_1(&message, "\"%s\" not found in Json", key)->c_str());
    }

    return std::chrono::system_clock::time_point();
}
}   // namespace ns_bnet_SessionValidateConverter_CreateValidateSessionData_helper

// @f4 0x1426cc840
namespace ns_bnet_Optional_int_1_Apply_lambda_0bdf1425_helper {
// Bethesda.net client: formats an integer category id ("%d") into a temporary string and stores it in the
// owner's parameter set under the key "categoryID" (string in the executable). The owner type is unknown.

namespace bnet
{
    // bnet's free hook (set at startup).
    extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* apMemory);

    // Fixed-capacity string with heap overflow (bnet::_impl::FixedString<16,...>): heap vector, length, local buffer.
    class SmallString
    {
    public:
        SmallString()
        {
            m_pHeapBegin = 0;
            m_pHeapCapacity = 0;
            m_uiLength = 0;
            m_acBuffer[0] = 0;
            m_pHeapEnd = 0;
        }

        ~SmallString()
        {
            if (m_pHeapBegin)
            {
                bnet_impl_detail_ToValue_ctor_helper(m_pHeapBegin);
                m_pHeapBegin = 0;
                m_pHeapEnd = 0;
                m_pHeapCapacity = 0;
            }
        }

        const char* c_str() const { return m_pHeapCapacity == m_pHeapBegin ? m_acBuffer : m_pHeapBegin; }

        char*    m_pHeapBegin;     // 00
        char*    m_pHeapEnd;       // 08
        char*    m_pHeapCapacity;  // 10
        uint64_t m_uiLength;       // 18
        char     m_acBuffer[16];   // 20
    };

    // Formats into a string (printf style) and returns it.
    SmallString& bnet_impl_detail_FixedString_format_16_1(SmallString& arString, const char* apFormat, ...);

    class ParameterSet;

    // Stores a named string value.
    void bnet_Url_AppendQuery(ParameterSet* apSet, const char* apName, const char* apValue);

    struct CategoryOwner
    {
        ParameterSet* pParameters;   // 00
    };

    void bnet_Optional_int_1_Apply_lambda_0bdf1425_helper(CategoryOwner* apOwner, int aiCategoryID)
    {
        SmallString kValue;
        bnet_Url_AppendQuery(apOwner->pParameters, "categoryID", bnet_impl_detail_FixedString_format_16_1(kValue, "%d", aiCategoryID).c_str());
    }
}
}   // namespace ns_bnet_Optional_int_1_Apply_lambda_0bdf1425_helper

// @f4 0x1426cc8d0
namespace ns_bnet_Optional_int_1_Apply_lambda_81a30206_helper {
// The Bethesda.net SDK's free hook (no symbol yet).
extern "C" void (*bnet_impl_detail_ToValue_ctor_helper_global)(void* apMemory);

// The SDK's string with a 16-byte inline buffer: heap storage only once it outgrows it.
class DynFixedString
{
public:
	DynFixedString()
	{
		pHeap = 0;
		pHeapEnd = 0;
		uiCapacity = 0;
		Buffer[0] = 0;
		uiLength = 0;
	}
	~DynFixedString()
	{
		if (pHeap)
		{
			bnet_impl_detail_ToValue_ctor_helper_global(pHeap);
		}
	}

	DynFixedString& bnet_impl_detail_FixedString_format_16_1(const char* apFormat, ...);

	const char* c_str() const { return pHeapEnd != pHeap ? pHeap : Buffer; }

	char* pHeap;
	unsigned __int64 uiLength;
	char* pHeapEnd;
	unsigned __int64 uiCapacity;
	char Buffer[16];
};

class QueryParams
{
public:
	void bnet_Url_AppendQuery(const char* apName, const char* apValue);
};

// A request builder holding its query parameters (no symbol yet).
struct PagedRequest
{
	void bnet_Optional_int_1_Apply_lambda_81a30206_helper(int aiPage);

	QueryParams* pParams;
};

void PagedRequest::bnet_Optional_int_1_Apply_lambda_81a30206_helper(int aiPage)
{
	pParams->bnet_Url_AppendQuery("page", DynFixedString().bnet_impl_detail_FixedString_format_16_1("%d", aiPage).c_str());
}
}   // namespace ns_bnet_Optional_int_1_Apply_lambda_81a30206_helper

// @f4 0x1426cc960
namespace ns_bnet_Optional_int_1_Apply_lambda_9a05dd94_helper {
// Bethesda.net client: formats an integer category id ("%d") into a temporary string and stores it in the
// owner's parameter set under the key "size" (string in the executable). The owner type is unknown.

namespace bnet
{
    // bnet's free hook (set at startup).
    extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* apMemory);

    // Fixed-capacity string with heap overflow (bnet::_impl::FixedString<16,...>): heap vector, length, local buffer.
    class SmallString
    {
    public:
        SmallString()
        {
            m_pHeapBegin = 0;
            m_pHeapCapacity = 0;
            m_uiLength = 0;
            m_acBuffer[0] = 0;
            m_pHeapEnd = 0;
        }

        ~SmallString()
        {
            if (m_pHeapBegin)
            {
                bnet_impl_detail_ToValue_ctor_helper(m_pHeapBegin);
                m_pHeapBegin = 0;
                m_pHeapEnd = 0;
                m_pHeapCapacity = 0;
            }
        }

        const char* c_str() const { return m_pHeapCapacity == m_pHeapBegin ? m_acBuffer : m_pHeapBegin; }

        char*    m_pHeapBegin;     // 00
        char*    m_pHeapEnd;       // 08
        char*    m_pHeapCapacity;  // 10
        uint64_t m_uiLength;       // 18
        char     m_acBuffer[16];   // 20
    };

    // Formats into a string (printf style) and returns it.
    SmallString& bnet_impl_detail_FixedString_format_16_1(SmallString& arString, const char* apFormat, ...);

    class ParameterSet;

    // Stores a named string value.
    void bnet_Url_AppendQuery(ParameterSet* apSet, const char* apName, const char* apValue);

    struct SizeOwner
    {
        ParameterSet* pParameters;   // 00
    };

    void bnet_Optional_int_1_Apply_lambda_9a05dd94_helper(SizeOwner* apOwner, int aiSize)
    {
        SmallString kValue;
        bnet_Url_AppendQuery(apOwner->pParameters, "size", bnet_impl_detail_FixedString_format_16_1(kValue, "%d", aiSize).c_str());
    }
}
}   // namespace ns_bnet_Optional_int_1_Apply_lambda_9a05dd94_helper

// @f4 0x1426cc9f0
namespace ns_bnet_Optional_int_1_Apply_lambda_a9c20a15_helper {
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* p); // bnet free
extern char str_d; // format text

// bnet fixed-capacity string layout
struct Str
{
    char* first;
    char* last;
    char* end;
    unsigned __int64 length;
    char buffer[16];
    Str() : first(0), last(0), end(0), length(0) { buffer[0] = 0; last = first; }
    __forceinline ~Str()
    {
        if (first)
            bnet_impl_detail_ToValue_ctor_helper(first);
    }
    const char* c_str() const { return end == first ? buffer : first; }
};

Str& bnet_impl_detail_FixedString_format_16_1(Str* s, const char* fmt, unsigned int v);
void bnet_Url_AppendQuery(void* obj, const char* name, const char* value);

void bnet_Optional_int_1_Apply_lambda_a9c20a15_helper(void** self, unsigned int v)
{
    Str s;
    bnet_Url_AppendQuery(*self, "platformID", bnet_impl_detail_FixedString_format_16_1(&s, &str_d, v).c_str());
}
}   // namespace ns_bnet_Optional_int_1_Apply_lambda_a9c20a15_helper

// @f4 0x1426cca80
namespace ns_bnet_Optional_int_1_Apply_lambda_afd6c5bb_helper {
// src: REASONED - the string helpers and the shared object it feeds are unnamed in the symbol map.

class DynFixedString;

extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);

DynFixedString* bnet_impl_detail_FixedString_format_16_1(DynFixedString* self, const char* format, ...);
void bnet_Url_AppendQuery(void* container, const char* key, const char* value);

class DynFixedString
{
public:
    DynFixedString()
        : m_data(0), m_allocEnd(0), m_size(0)
    {
        m_inline[0] = 0;
        m_end = m_data;
    }

    ~DynFixedString()
    {
        if (m_data)
            bnet_impl_detail_ToValue_ctor_helper(m_data);
    }

    const char* c_str() const { return (m_allocEnd == m_data) ? m_inline : m_data; }

    char* m_data;
    char* m_end;
    char* m_allocEnd;
    size_t m_size;
    char m_inline[0x10];
};

void bnet_Optional_int_1_Apply_lambda_afd6c5bb_helper(void** container, unsigned int id)
{
    DynFixedString str;
    const char* value = bnet_impl_detail_FixedString_format_16_1(&str, "%d", id)->c_str();
    bnet_Url_AppendQuery(*container, "productID", value);
}
}   // namespace ns_bnet_Optional_int_1_Apply_lambda_afd6c5bb_helper

// @f4 0x1426ccb10
namespace ns_bnet_Optional_int_1_Apply_lambda_bd2b3f64_helper {
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);
extern char str_d[];
extern const char str_franchiseID[];

struct Scratch
{
    void* data;         // 0x00
    char buf[8];        // 0x08
    void* field10;
    void* field18;
    bool flag;          // 0x20
    void* spare;        // 0x28
    Scratch() throw() : data(0), field10(0), field18(0), flag(false) { for (int i = 0; i < 8; ++i) buf[i] = 0; }
    ~Scratch()
    {
        if (data)
            bnet_impl_detail_ToValue_ctor_helper(data);
    }
};

struct Entry
{
    char* begin;        // 0x00
    char* pad08;
    char* end;          // 0x10
    char* pad18;
    char inlineBuf[1];  // 0x20
};

struct Writer
{
    Sink* sink;
};

Entry* bnet_impl_detail_FixedString_format_16_1(Scratch* scratch, const char* name, int id);
void bnet_Url_AppendQuery(Sink* sink, const char* key, const char* value);

void bnet_Optional_int_1_Apply_lambda_bd2b3f64_helper(Writer* writer, int id)
{
    Scratch scratch;
    Entry* entry = bnet_impl_detail_FixedString_format_16_1(&scratch, str_d, id);
    const char* value = entry->begin;
    if (entry->end == value)
        value = entry->inlineBuf;
    bnet_Url_AppendQuery(writer->sink, str_franchiseID, value);
}
}   // namespace ns_bnet_Optional_int_1_Apply_lambda_bd2b3f64_helper

// @f4 0x1426d5970
struct RijndaelTestVector  // src: reasoned
{
    int keylen;
    unsigned char key[32];
    unsigned char pt[16];
    unsigned char ct[16];
};

struct SymmetricKey  // src: reasoned
{
    unsigned char bytes[4256];
};

extern const RijndaelTestVector rijndael_test_data[];

extern "C" void zeromem(void* buffer, size_t size);
extern "C" int rijndael_setup(const unsigned char* key, int keylen, int numRounds, SymmetricKey* skey);
extern "C" void rijndael_ecb_encrypt(const unsigned char* pt, unsigned char* ct, SymmetricKey* skey);
extern "C" void rijndael_ecb_decrypt(const unsigned char* ct, unsigned char* pt, SymmetricKey* skey);

int rijndael_test()  // src: PDB 1.10.155
{
    unsigned char tmp[2][16];
    SymmetricKey key;
    int err;
    __int64 y;
    for (int i = 0; i < 3; ++i)
    {
        zeromem(&key, sizeof(key));
        if ((err = rijndael_setup(rijndael_test_data[i].key, rijndael_test_data[i].keylen, 0, &key)) != 0)
            return err;

        rijndael_ecb_encrypt(rijndael_test_data[i].pt, tmp[0], &key);
        rijndael_ecb_decrypt(tmp[0], tmp[1], &key);
        if (memcmp(tmp[0], rijndael_test_data[i].ct, 16) || memcmp(tmp[1], rijndael_test_data[i].pt, 16))
            return 5;

        for (y = 0; y < 16; ++y)
            tmp[0][y] = 0;
        for (y = 0; y < 1000; ++y)
            rijndael_ecb_encrypt(tmp[0], tmp[0], &key);
        for (y = 0; y < 1000; ++y)
            rijndael_ecb_decrypt(tmp[0], tmp[0], &key);
        for (y = 0; y < 16; ++y)
            if (tmp[0][y] != 0)
                return 5;
    }
    return 0;
}

// @f4 0x1426da050
namespace ns_bnet_SessionTokenRequest_ApplyResponse_helper {
// Small owning string with a 64-byte inline buffer, released through the allocator's free hook.
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);

struct JsonMessage
{
    char* m_begin;
    char* m_cur;
    char* m_end;
    size_t m_cap;
    char m_buf[64];

    JsonMessage() : m_begin(0), m_end(0), m_cap(0)
    {
        m_buf[0] = 0;
        m_cur = 0;
    }
    ~JsonMessage()
    {
        if (m_begin)
            bnet_impl_detail_ToValue_ctor_helper(m_begin);
    }
    const char* c_str() const { return m_end != m_begin ? m_begin : m_buf; }
};

JsonMessage& bnet_impl_detail_FixedString_format_64_1(JsonMessage& message, const char* format, const char* arg);
int bnet_ElementNode_GetInteger(void* json, const char* key, int* value);

struct JsonErrorSink
{
    virtual void v00();
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual void v20();
    virtual void v28();
    virtual void Error(const char* message);
};

struct JsonReader
{
    JsonErrorSink* m_errors;
    void* m_json;

    std::chrono::system_clock::time_point bnet_SessionTokenRequest_ApplyResponse_helper(const char* key);
};

// Reads a number of seconds from the JSON object and returns that long from now.
std::chrono::system_clock::time_point JsonReader::bnet_SessionTokenRequest_ApplyResponse_helper(const char* key)
{
    int seconds;
    if (bnet_ElementNode_GetInteger(m_json, key, &seconds) == 0)
        return std::chrono::system_clock::now() + std::chrono::seconds(seconds);

    m_errors->Error(bnet_impl_detail_FixedString_format_64_1(JsonMessage(), "\"%s\" not found in Json", key).c_str());
    return std::chrono::system_clock::time_point();
}
}   // namespace ns_bnet_SessionTokenRequest_ApplyResponse_helper
