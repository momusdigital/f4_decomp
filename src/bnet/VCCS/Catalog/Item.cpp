// Functions of bnet/VCCS/Catalog/Item in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <vector>
#include <type_traits>
#include <cstdint>
#include <memory>

// @f4 0x14268bbf0
// bnet-style fixed string (same shape as bnet::_impl::_detail::FixedString, PC_PDB_2019 0x1425dc310):
// std::vector<char> storage + length + N-char inline buffer.
template <size_t N>
struct LocalFixedString
{
    LocalFixedString() : m_length(0)
    {
        m_buffer[0] = 0;
        m_data.clear();
    }

    std::vector<char> m_data;       // 0x00
    size_t m_length;                // 0x18
    char m_buffer[N];               // 0x20
};

// Small-buffer vector of the same family (as the FixedString<128> vector deleted by bnet_impl_Memory_Delete_128_8):
// std::vector storage + element count + raw inline element storage (element type unknown).
template <size_t Bytes>
struct FixedVector
{
    FixedVector() : m_size(0) {}

    std::vector<char> m_data;       // 0x00
    size_t m_size;                  // 0x18
    char m_storage[Bytes];          // 0x20
};

class Context
{
public:
    Context();

    uint64_t m_header;                          // 0x0000 (not initialised here)
    LocalFixedString<0x50> m_string0;      // 0x0008
    LocalFixedString<0x38> m_string1;      // 0x0078
    LocalFixedString<0x130> m_string2;     // 0x00d0
    LocalFixedString<0x28> m_string3;      // 0x0220
    FixedVector<0x3880> m_list0;      // 0x0268
    LocalFixedString<0xc8> m_string4;      // 0x3b08
    FixedVector<0x298> m_list1;       // 0x3bf0
    FixedVector<0x4f8> m_list2;       // 0x3ea8
    FixedVector<8> m_list3;           // 0x43c0
};

Context::Context()
{
}

// @f4 0x14268c030
typedef void (*FreeFn)(void*);
extern FreeFn bnet_impl_detail_ToValue_ctor_helper;

extern "C" void bnet_impl_FixedVector_dtor_AssociatedMedia(void*);
extern "C" void bnet_impl_FixedVector_dtor_Price(void*);
extern "C" void bnet_impl_FixedVector_dtor_Fulfillment(void*);

struct Target {
    ~Target();
};

// A three-word array: a live allocation followed by its end and capacity words.
template <int kPart>
struct Trio {
    void* p;
    void* q;
    void* r;
    ~Trio()
    {
        if (p) {
            bnet_impl_detail_ToValue_ctor_helper(p);
            p = 0;
            q = 0;
            r = 0;
        }
    }
};

struct Array268 {
    ~Array268() { bnet_impl_FixedVector_dtor_Price(this); }
};
struct Array3BF0 {
    ~Array3BF0() { bnet_impl_FixedVector_dtor_Fulfillment(this); }
};
struct Array3EA8 {
    ~Array3EA8() { bnet_impl_FixedVector_dtor_AssociatedMedia(this); }
};
struct Member43C0 {
    ~Member43C0() { reinterpret_cast<Target*>(this)->~Target(); }
};

// The member order fixes the reverse destruction order.
struct bnet_VCCS_Catalog_Item_dtor {
    char pad0[8];
    Trio<0> a8;
    char pad1[0x58];
    Trio<1> a78;
    char pad2[0x40];
    Trio<2> ad0;
    char pad3[0x138];
    Trio<3> a220;
    char pad4[0x30];
    Array268 a268;
    char pad5[0x389f];
    Trio<4> a3b08;
    char pad6[0xd0];
    Array3BF0 a3bf0;
    char pad7[0x2b7];
    Array3EA8 a3ea8;
    char pad8[0x517];
    Member43C0 a43c0;

    ~bnet_VCCS_Catalog_Item_dtor();
};

bnet_VCCS_Catalog_Item_dtor::~bnet_VCCS_Catalog_Item_dtor() {}

// @f4 0x14268ede0
namespace bnet
{
    template <int N> struct FixedStringT;
    template <class T, int STORAGE> struct FixedVecT;
}

void bnet_impl_detail_FixedString_Append_80_uint64(bnet::FixedStringT<0x50>* apThis, const char* apStr, uint64_t auiLen);   // FixedString::Append
void bnet_impl_detail_FixedString_Append_50_uint64(bnet::FixedStringT<0x38>* apThis, const char* apStr, uint64_t auiLen);   // FixedString<char,50>::Append
void bnet_impl_detail_FixedString_Append_300_uint64(bnet::FixedStringT<0x130>* apThis, const char* apStr, uint64_t auiLen);  // FixedString::Append
void bnet_impl_detail_FixedString_Append_40_uint64(bnet::FixedStringT<0x28>* apThis, const char* apStr, uint64_t auiLen);   // FixedString::Append
void bnet_impl_detail_FixedString_Append_200_uint64(bnet::FixedStringT<0xc8>* apThis, const char* apStr, uint64_t auiLen);   // FixedString::Append

namespace bnet
{
    template <int N> __forceinline void AppendT(FixedStringT<N>* apThis, const char* apStr, uint64_t auiLen);
    template <> __forceinline void AppendT<0x50>(FixedStringT<0x50>* p, const char* s, uint64_t n) { bnet_impl_detail_FixedString_Append_80_uint64(p, s, n); }
    template <> __forceinline void AppendT<0x38>(FixedStringT<0x38>* p, const char* s, uint64_t n) { bnet_impl_detail_FixedString_Append_50_uint64(p, s, n); }
    template <> __forceinline void AppendT<0x130>(FixedStringT<0x130>* p, const char* s, uint64_t n) { bnet_impl_detail_FixedString_Append_300_uint64(p, s, n); }
    template <> __forceinline void AppendT<0x28>(FixedStringT<0x28>* p, const char* s, uint64_t n) { bnet_impl_detail_FixedString_Append_40_uint64(p, s, n); }
    template <> __forceinline void AppendT<0xc8>(FixedStringT<0xc8>* p, const char* s, uint64_t n) { bnet_impl_detail_FixedString_Append_200_uint64(p, s, n); }

    // The heap block of a string, freed when copying the text fails.
    struct FixedStringBlock
    {
        FixedStringBlock() : pBegin(0), pEnd(0), pCapacity(0) {}
        ~FixedStringBlock();

        char* pBegin;
        char* pEnd;
        char* pCapacity;
    };

    template <int N>
    struct FixedStringT
    {
        FixedStringT(const FixedStringT& arOther) : uiLength(0)
        {
            cBuffer[0] = 0;
            kBlock.pEnd = kBlock.pBegin;
            const char* pData = arOther.kBlock.pBegin;
            if (arOther.kBlock.pCapacity == pData)
                pData = arOther.cBuffer;
            AppendT<N>(this, pData, arOther.uiLength);
        }
        ~FixedStringT();

        FixedStringBlock kBlock;
        uint64_t uiLength;
        char cBuffer[N];
    };

    template <class T>
    struct FixedVecBlock
    {
        FixedVecBlock() : pBegin(0), pEnd(0), pCapacity(0) {}
        ~FixedVecBlock();

        void* pBegin;
        void* pEnd;
        void* pCapacity;
    };

    template <class T, int STORAGE>
    struct FixedVecT
    {
        FixedVecT(const FixedVecT& arOther) : uiLength(0)
        {
            T::Assign(this, arOther);
        }
        ~FixedVecT();

        FixedVecBlock<T> kBlock;
        uint64_t uiLength;
        uint8_t aInlineStorage[STORAGE];
    };
}

struct VecA; struct VecB; struct VecC; struct VecD;
bnet::FixedVecT<VecA, 0x3b08 - 0x288>& bnet_impl_FixedVector_operator_assign_VCCS_Price_8(bnet::FixedVecT<VecA, 0x3b08 - 0x288>* apThis, const bnet::FixedVecT<VecA, 0x3b08 - 0x288>& arOther);
bnet::FixedVecT<VecB, 0x3ea8 - 0x3c10>& bnet_impl_FixedVector_operator_assign_Fulfillment(bnet::FixedVecT<VecB, 0x3ea8 - 0x3c10>* apThis, const bnet::FixedVecT<VecB, 0x3ea8 - 0x3c10>& arOther);
bnet::FixedVecT<VecC, 0x43c0 - 0x3ec8>& bnet_impl_FixedVector_operator_assign_AssociatedMedia(bnet::FixedVecT<VecC, 0x43c0 - 0x3ec8>* apThis, const bnet::FixedVecT<VecC, 0x43c0 - 0x3ec8>& arOther);
bnet::FixedVecT<VecD, 8>& bnet_impl_FixedVector_operator_assign_Catalog(bnet::FixedVecT<VecD, 8>* apThis, const bnet::FixedVecT<VecD, 8>& arOther);
struct VecA { static __forceinline void Assign(bnet::FixedVecT<VecA, 0x3b08 - 0x288>* p, const bnet::FixedVecT<VecA, 0x3b08 - 0x288>& o) { bnet_impl_FixedVector_operator_assign_VCCS_Price_8(p, o); } };
struct VecB { static __forceinline void Assign(bnet::FixedVecT<VecB, 0x3ea8 - 0x3c10>* p, const bnet::FixedVecT<VecB, 0x3ea8 - 0x3c10>& o) { bnet_impl_FixedVector_operator_assign_Fulfillment(p, o); } };
struct VecC { static __forceinline void Assign(bnet::FixedVecT<VecC, 0x43c0 - 0x3ec8>* p, const bnet::FixedVecT<VecC, 0x43c0 - 0x3ec8>& o) { bnet_impl_FixedVector_operator_assign_AssociatedMedia(p, o); } };
struct VecD { static __forceinline void Assign(bnet::FixedVecT<VecD, 8>* p, const bnet::FixedVecT<VecD, 8>& o) { bnet_impl_FixedVector_operator_assign_Catalog(p, o); } };

struct bnet_VCCS_Catalog_Item_ctor_2
{
    bnet_VCCS_Catalog_Item_ctor_2(const bnet_VCCS_Catalog_Item_ctor_2& arOther);

    int iValue;                                  // 0000
    bnet::FixedStringT<0x50> kStr08;             // 0008
    bnet::FixedStringT<0x38> kStr78;             // 0078
    bnet::FixedStringT<0x130> kStrD0;            // 00d0
    bnet::FixedStringT<0x28> kStr220;            // 0220
    bnet::FixedVecT<VecA, 0x3b08 - 0x288> kVec268;   // 0268
    bnet::FixedStringT<0xc8> kStr3b08;           // 3b08
    bnet::FixedVecT<VecB, 0x3ea8 - 0x3c10> kVec3bf0;              // 3bf0
    bnet::FixedVecT<VecC, 0x43c0 - 0x3ec8> kVec3ea8;              // 3ea8
    bnet::FixedVecT<VecD, 8> kVec43c0;              // 43c0
};

bnet_VCCS_Catalog_Item_ctor_2::bnet_VCCS_Catalog_Item_ctor_2(const bnet_VCCS_Catalog_Item_ctor_2& arOther)
    : iValue(arOther.iValue), kStr08(arOther.kStr08), kStr78(arOther.kStr78), kStrD0(arOther.kStrD0), kStr220(arOther.kStr220),
      kVec268(arOther.kVec268), kStr3b08(arOther.kStr3b08), kVec3bf0(arOther.kVec3bf0), kVec3ea8(arOther.kVec3ea8), kVec43c0(arOther.kVec43c0)
{
}
