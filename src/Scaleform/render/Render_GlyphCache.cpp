// Functions of Scaleform/render/Render_GlyphCache in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include <math.h>
#include <intrin.h>
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stdarg.h>
#include <windows.h>
#include "shared/AllocInfo.h"
#include "shared/Matrix3x4.h"
#include "shared/Pointer.h"
#include "shared/TableType.h"
#include "shared/TargetStruct.h"
#include "shared/HandleManager.h"
#include "shared/VirtualObject.h"
#include "enums/Scaleform_Render.h"

// @f4 0x14242ff30  Scaleform/kernel/sf_hash.h:383
namespace ns_Scaleform_HashSetBase_GetAlt_VectorGlyphShape {
struct VectorGlyphKey {
    uint64_t id;        // 0x00
    uint16_t w08;       // 0x08
    uint8_t b0a;        // 0x0a
    uint8_t b0b;        // 0x0b
    uint16_t w0c;       // 0x0c
    uint16_t w0e;       // 0x0e
};

struct Entry {
    char data[0x18];
};

struct Table {
    uint64_t pad00;
    uint64_t sizeMask;  // 0x08
    char pad10[0x10];
    Entry entries[1];     // 0x20
};

struct HashSet;
int64_t Scaleform_HashSetBase_findIndexCore_VectorGlyphShape(const HashSet* set, const VectorGlyphKey* key, uint64_t hash) throw();

struct HashSet {
    Table* table;

    Entry* Scaleform_HashSetBase_GetAlt_VectorGlyphShape(const VectorGlyphKey* key) const;
};

Entry* HashSet::Scaleform_HashSetBase_GetAlt_VectorGlyphShape(const VectorGlyphKey* key) const
{
    Table* t = table;
    if (t) {
        uint64_t hash = (uint64_t)key->w0e ^ key->w0c ^ key->b0b ^ key->b0a ^ key->w08 ^ (key->id >> 6) ^ key->id;
        hash &= t->sizeMask;
        int64_t index = Scaleform_HashSetBase_findIndexCore_VectorGlyphShape(this, key, hash);
        if (index >= 0)
            return &t->entries[index];
    }
    return 0;
}
}   // namespace ns_Scaleform_HashSetBase_GetAlt_VectorGlyphShape

// @f4 0x14242ffa0  Scaleform/render/Render_GlyphCache.cpp:1306
namespace ns_Scaleform_Render_RecursiveBlur_ImgBlurWrapperX {
// src: PC_PDB_2019 0x14242ffa0 (function name, class names, template arguments)
// src: PDB 1.10.155 (members, method and parameter names, layouts, base classes)
namespace Scaleform
{
    // src: PDB 1.10.155 (member)
    struct ArrayDefaultPolicy
    {
        unsigned __int64 Capacity;
    };

    template <class T, int Id>
    struct AllocatorLH_POD
    {
    };

    // src: PDB 1.10.155 (members)
    template <class T, class Allocation, class Sizing>
    struct ArrayDataBase
    {
        typedef T Element;

        T* Data;
        unsigned __int64 Size;
        Sizing Policy;
    };

    // src: PDB 1.10.155 (base, Resize); the shared symbol map names Resize for both instances used here
    template <class T, class Allocation, class Sizing>
    struct ArrayData : public ArrayDataBase<T, Allocation, Sizing>
    {
        void Resize(unsigned __int64 newSize);
    };

    // src: PDB 1.10.155 (member, Resize, operator[])
    template <class Storage>
    class ArrayBase
    {
    public:
        void Resize(unsigned __int64 newSize) { Data.Resize(newSize); }
        typename Storage::Element& operator[](unsigned __int64 index) { return Data.Data[index]; }

        Storage Data;
    };

    // src: PDB 1.10.155 (base)
    template <class T, int Id, class Sizing>
    class ArrayLH_POD : public ArrayBase<ArrayData<T, AllocatorLH_POD<T, Id>, Sizing> >
    {
    };

    namespace Render
    {
        // src: PDB 1.10.155 (members, GetWidth, GetHeight, GetPixel, CopySpanTo): a rectangle of an 8-bit image, read
        // and written row by row
        class ImgBlurWrapperX
        {
        public:
            unsigned GetWidth() const { return W; }
            unsigned GetHeight() const { return H; }
            unsigned char GetPixel(unsigned column, unsigned row) const { return Img[Pitch * (Sy + row) + Sx + column]; }

            void CopySpanTo(unsigned column, unsigned row, unsigned count, const unsigned char* source)
            {
                memcpy(Img + Pitch * (Sy + row) + Sx + column, source, count);
            }

        private:
            unsigned char* Img;
            unsigned Pitch;
            unsigned Sx;
            unsigned Sy;
            unsigned W;
            unsigned H;
        };

        template <class Image, class SumArray, class ByteArray>
        void RecursiveBlur(Image& img, float radius, SumArray& sum, ByteArray& buf);

        // A recursive Gaussian blur of the image along its rows: each row runs forward through the third-order filter
        // into the sum buffer, padded on both sides, then backward into the byte buffer, which is copied back.
        template <>
        void RecursiveBlur<ImgBlurWrapperX, ArrayLH_POD<float, 2, ArrayDefaultPolicy>,
                           ArrayLH_POD<unsigned char, 2, ArrayDefaultPolicy> >(
            ImgBlurWrapperX& img, float radius, ArrayLH_POD<float, 2, ArrayDefaultPolicy>& sum,
            ArrayLH_POD<unsigned char, 2, ArrayDefaultPolicy>& buf)
        {
            if (radius < 0.62f)
                radius = 0.62f;

            int width = img.GetWidth();
            int height = img.GetHeight();
            int margin = int(ceilf(radius)) + 3;
            int column, row;

            // the filter's coefficients for this radius
            float sigma = radius * 0.5f;
            float scale = (sigma < 2.5f) ?
                          3.97156f - 4.14554f * sqrtf(1 - 0.26891f * sigma) :
                          0.98711f * sigma - 0.96330f;

            float scale2 = scale * scale;
            float scale3 = scale2 * scale;

            float norm = 1.0f / (1.578250f + 2.444130f * scale + 1.428100f * scale2 + 0.422205f * scale3);
            float back1 = 2.44413f * scale + 2.85619f * scale2 + 1.26661f * scale3;
            float back2 = -1.42810f * scale2 + -1.26661f * scale3;
            float back3 = 0.422205f * scale3;

            float gain = 1.0f - (back1 + back2 + back3) * norm;

            back1 *= norm;
            back2 *= norm;
            back3 *= norm;

            sum.Resize(width + 2 * margin);
            buf.Resize(width + 2 * margin);

            for (row = 0; row < height; row++)
            {
                float out0 = 0, out1 = 0, out2 = 0, out3 = 0;

                for (column = 0; column < margin; ++column)
                    sum[column] = 0;

                // forward
                for (column = 0; column < width; ++column)
                {
                    out0 = sum[column + margin] = gain * img.GetPixel(column, row) + back1 * out1 + back2 * out2 + back3 * out3;
                    out3 = out2;
                    out2 = out1;
                    out1 = out0;
                }

                for (column = 0; column < margin; ++column)
                {
                    out0 = sum[column + width + margin] = back1 * out1 + back2 * out2 + back3 * out3;
                    out3 = out2;
                    out2 = out1;
                    out1 = out0;
                }

                out0 = out1 = out2 = out3 = 0;

                // backward, rounded into the byte buffer
                for (column = width + margin + margin - 1; column >= margin; --column)
                {
                    out0 = gain * sum[column] + back1 * out1 + back2 * out2 + back3 * out3;
                    out3 = out2;
                    out2 = out1;
                    out1 = out0;
                    buf[column] = (unsigned char)(out0 + 0.5f);
                }
                img.CopySpanTo(0, row, width, &buf[margin]);
            }
        }
    }
}
}   // namespace ns_Scaleform_Render_RecursiveBlur_ImgBlurWrapperX

// @f4 0x1424306d0  Scaleform/render/Render_GlyphCache.cpp:1306
namespace ns_Scaleform_Render_RecursiveBlur_ImgBlurWrapperY {
// src: PC_PDB_2019 0x1424306d0 (function name, class names, template arguments)
// src: PDB 1.10.155 (members, method and parameter names, layouts, base classes)
namespace Scaleform
{
    // src: PDB 1.10.155 (member)
    struct ArrayDefaultPolicy
    {
        unsigned __int64 Capacity;
    };

    template <class T, int Id>
    struct AllocatorLH_POD
    {
    };

    // src: PDB 1.10.155 (members)
    template <class T, class Allocation, class Sizing>
    struct ArrayDataBase
    {
        typedef T Element;

        T* Data;
        unsigned __int64 Size;
        Sizing Policy;
    };

    // src: PDB 1.10.155 (base, Resize); the shared symbol map names Resize for both instances used here
    template <class T, class Allocation, class Sizing>
    struct ArrayData : public ArrayDataBase<T, Allocation, Sizing>
    {
        void Resize(unsigned __int64 newSize);
    };

    // src: PDB 1.10.155 (member, Resize, operator[])
    template <class Storage>
    class ArrayBase
    {
    public:
        void Resize(unsigned __int64 newSize) { Data.Resize(newSize); }
        typename Storage::Element& operator[](unsigned __int64 index) { return Data.Data[index]; }

        Storage Data;
    };

    // src: PDB 1.10.155 (base)
    template <class T, int Id, class Sizing>
    class ArrayLH_POD : public ArrayBase<ArrayData<T, AllocatorLH_POD<T, Id>, Sizing> >
    {
    };

    namespace Render
    {
        // src: PDB 1.10.155 (members, GetWidth, GetHeight, GetPixel, CopySpanTo): a rectangle of an 8-bit image, read
        // and written column by column (its columns are the blur's rows)
        class ImgBlurWrapperY
        {
        public:
            unsigned GetWidth() const { return H; }
            unsigned GetHeight() const { return W; }
            unsigned char GetPixel(unsigned column, unsigned row) const { return Img[Pitch * (Sy + column) + Sx + row]; }

            void CopySpanTo(unsigned column, unsigned row, unsigned count, const unsigned char* source)
            {
                unsigned char* pixel = Img + Pitch * (Sy + column) + Sx + row;
                do
                {
                    *pixel = *source++;
                    pixel += Pitch;
                } while (--count);
            }

        private:
            unsigned char* Img;
            unsigned Pitch;
            unsigned Sx;
            unsigned Sy;
            unsigned W;
            unsigned H;
        };

        template <class Image, class SumArray, class ByteArray>
        void RecursiveBlur(Image& img, float radius, SumArray& sum, ByteArray& buf);

        // A recursive Gaussian blur of the image along its columns: each row runs forward through the third-order filter
        // into the sum buffer, padded on both sides, then backward into the byte buffer, which is copied back.
        template <>
        void RecursiveBlur<ImgBlurWrapperY, ArrayLH_POD<float, 2, ArrayDefaultPolicy>,
                           ArrayLH_POD<unsigned char, 2, ArrayDefaultPolicy> >(
            ImgBlurWrapperY& img, float radius, ArrayLH_POD<float, 2, ArrayDefaultPolicy>& sum,
            ArrayLH_POD<unsigned char, 2, ArrayDefaultPolicy>& buf)
        {
            if (radius < 0.62f)
                radius = 0.62f;

            int width = img.GetWidth();
            int height = img.GetHeight();
            int margin = int(ceilf(radius)) + 3;
            int column, row;

            // the filter's coefficients for this radius
            float sigma = radius * 0.5f;
            float scale = (sigma < 2.5f) ?
                          3.97156f - 4.14554f * sqrtf(1 - 0.26891f * sigma) :
                          0.98711f * sigma - 0.96330f;

            float scale2 = scale * scale;
            float scale3 = scale2 * scale;

            float norm = 1.0f / (1.578250f + 2.444130f * scale + 1.428100f * scale2 + 0.422205f * scale3);
            float back1 = 2.44413f * scale + 2.85619f * scale2 + 1.26661f * scale3;
            float back2 = -1.42810f * scale2 + -1.26661f * scale3;
            float back3 = 0.422205f * scale3;

            float gain = 1.0f - (back1 + back2 + back3) * norm;

            back1 *= norm;
            back2 *= norm;
            back3 *= norm;

            sum.Resize(width + 2 * margin);
            buf.Resize(width + 2 * margin);

            for (row = 0; row < height; row++)
            {
                float out0 = 0, out1 = 0, out2 = 0, out3 = 0;

                for (column = 0; column < margin; ++column)
                    sum[column] = 0;

                // forward
                for (column = 0; column < width; ++column)
                {
                    out0 = sum[column + margin] = gain * img.GetPixel(column, row) + back1 * out1 + back2 * out2 + back3 * out3;
                    out3 = out2;
                    out2 = out1;
                    out1 = out0;
                }

                for (column = 0; column < margin; ++column)
                {
                    out0 = sum[column + width + margin] = back1 * out1 + back2 * out2 + back3 * out3;
                    out3 = out2;
                    out2 = out1;
                    out1 = out0;
                }

                out0 = out1 = out2 = out3 = 0;

                // backward, rounded into the byte buffer
                for (column = width + margin + margin - 1; column >= margin; --column)
                {
                    out0 = gain * sum[column] + back1 * out1 + back2 * out2 + back3 * out3;
                    out3 = out2;
                    out2 = out1;
                    out1 = out0;
                    buf[column] = (unsigned char)(out0 + 0.5f);
                }
                img.CopySpanTo(0, row, width, &buf[margin]);
            }
        }
    }
}
}   // namespace ns_Scaleform_Render_RecursiveBlur_ImgBlurWrapperY

// @f4 0x142430e10  Scaleform/kernel/sf_hash.h:291
namespace ns_Scaleform_HashSetBase_RemoveAlt_VectorGlyphShape {
namespace Scaleform
{
namespace Render
{
struct FontCacheHandle;  // src: PDB 1.10.155

struct VectorGlyphKey  // src: PDB 1.10.155
{
    FontCacheHandle* pFont;       // 0x00
    unsigned __int16 GlyphIndex;  // 0x08
    unsigned __int8 HintedVector; // 0x0A
    unsigned __int8 HintedRaster; // 0x0B
    unsigned __int16 Flags;       // 0x0C
    unsigned __int16 Outline;     // 0x0E
};

struct VectorGlyphShape  // src: PDB 1.10.155
{
    char pad0[0x38];
    VectorGlyphKey Key;  // 0x38
};
} // namespace Render

struct VectorGlyphShapePtr  // src: PDB 1.10.155
{
    Render::VectorGlyphShape* pObject;
};

struct HashsetCachedEntry  // src: PDB 1.10.155
{
    unsigned __int64 NextInChain;  // 0x00
    unsigned __int64 HashValue;    // 0x08
    VectorGlyphShapePtr Value;     // 0x10
};

struct TableType  // src: PDB 1.10.155
{
    unsigned __int64 EntryCount;         // 0x00
    unsigned __int64 SizeMask;           // 0x08
    HashsetCachedEntry Entries[1];       // 0x10
};

struct HashSetBase  // src: PDB 1.10.155
{
    TableType* pTable;  // 0x00
};
} // namespace Scaleform

void Scaleform_HashsetCachedEntry_Clear_VectorGlyphShape(Scaleform::HashsetCachedEntry* entry);  // Clear
void Scaleform_HashsetCachedEntry_ctor_Render_GlyphCache(Scaleform::HashsetCachedEntry* entry, const Scaleform::HashsetCachedEntry* src);  // constructor

// RemoveAlt: erase the entry whose key matches, relinking its collision chain.  // src: PC_PDB_2019 0x142430e10
void Scaleform_HashSetBase_RemoveAlt_VectorGlyphShape(Scaleform::HashSetBase* self, Scaleform::Render::VectorGlyphShape* const& key)
{
    Scaleform::TableType* pTable = self->pTable;
    if (pTable == nullptr)
        return;

    Scaleform::Render::VectorGlyphShape* shape = key;
    const Scaleform::Render::VectorGlyphKey& glyphKey = shape->Key;
    unsigned __int64 hash = (unsigned __int64)glyphKey.pFont
        ^ ((unsigned __int64)glyphKey.pFont >> 6)
        ^ glyphKey.GlyphIndex
        ^ glyphKey.HintedVector
        ^ glyphKey.HintedRaster
        ^ glyphKey.Flags
        ^ (unsigned __int64)glyphKey.Outline;
    hash &= pTable->SizeMask;

    Scaleform::HashsetCachedEntry* entry = &pTable->Entries[hash];
    if (entry->NextInChain == (unsigned __int64)-2 || entry->HashValue != hash)
        return;

    unsigned __int64 target = hash;
    unsigned __int64 prev = (unsigned __int64)-1;
    while (entry->HashValue != target || entry->Value.pObject != shape)
    {
        prev = hash;
        hash = entry->NextInChain;
        if (hash == (unsigned __int64)-1)
            return;
        entry = &pTable->Entries[hash];
    }

    if (target == hash)
    {
        if (entry->NextInChain != (unsigned __int64)-1)
        {
            Scaleform::HashsetCachedEntry* nextEntry = &pTable->Entries[entry->NextInChain];
            Scaleform_HashsetCachedEntry_Clear_VectorGlyphShape(entry);
            Scaleform_HashsetCachedEntry_ctor_Render_GlyphCache(entry, nextEntry);
            entry = nextEntry;
        }
    }
    else
    {
        pTable->Entries[prev].NextInChain = entry->NextInChain;
    }

    Scaleform_HashsetCachedEntry_Clear_VectorGlyphShape(entry);
    --self->pTable->EntryCount;
}
}   // namespace ns_Scaleform_HashSetBase_RemoveAlt_VectorGlyphShape

// @f4 0x1424312f0  Scaleform/kernel/sf_hash.h:700
namespace ns_Scaleform_HashSetBase_findIndexCore_VectorGlyphShape {
namespace Scaleform {
template <class C> class Ptr { public: C* operator->() const { return pObject; } C* pObject; };
namespace Render {
struct VectorGlyphKey {
    bool operator==(const VectorGlyphKey& k) const {
        return pFont == k.pFont && GlyphIndex == k.GlyphIndex && HintedVector == k.HintedVector && HintedRaster == k.HintedRaster && Outline == k.Outline && Flags == k.Flags;
    }
    void* pFont;          // 00
    uint16_t GlyphIndex;  // 08
    uint8_t HintedVector; // 0a
    uint8_t HintedRaster; // 0b
    uint16_t Outline;     // 0c
    uint16_t Flags;       // 0e
};
struct VectorGlyphShape {
    struct PtrHashFunctor {};
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    VectorGlyphKey Key;   // 38
};
inline bool operator==(const Ptr<VectorGlyphShape>& p, const VectorGlyphKey& k) { return p->Key == k; }
}
template <class C, int SID> struct AllocatorLH {};
template <class C, class HashF>
class HashsetCachedEntry {
public:
    bool IsEmpty() const { return NextInChain == -2; }
    size_t GetCachedHash(size_t) const { return HashValue; }
    intptr_t NextInChain;
    size_t HashValue;
    C Value;
};
template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase {
public:
    struct TableType { size_t EntryCount; size_t SizeMask; };
private:
    template <class K> intptr_t findIndexCore(const K& key, size_t hashValue) const;
    const Entry& E(size_t index) const { return reinterpret_cast<const Entry*>(pTable + 1)[index]; }
    TableType* pTable;
};
}

using namespace Scaleform;
using namespace Scaleform::Render;
typedef Ptr<VectorGlyphShape> VGPtr;
typedef HashsetCachedEntry<VGPtr, VectorGlyphShape::PtrHashFunctor> VGEntry;
typedef HashSetBase<VGPtr, VectorGlyphShape::PtrHashFunctor, VectorGlyphShape::PtrHashFunctor, AllocatorLH<VGPtr, 2>, VGEntry> VGHash;

// src: PC_PDB_2019 0x1424312f0
template <>
template <>
intptr_t VGHash::findIndexCore<VectorGlyphKey>(const VectorGlyphKey& key, size_t hashValue) const {
    size_t index = hashValue;
    const VGEntry* e = &E(index);
    if (e->IsEmpty() || e->GetCachedHash(pTable->SizeMask) != index)
        return -1;
    for (;;) {
        if (e->GetCachedHash(pTable->SizeMask) == hashValue && e->Value == key)
            return index;
        index = e->NextInChain;
        if (index == (size_t)-1)
            break;
        e = &E(index);
    }
    return -1;
}
}   // namespace ns_Scaleform_HashSetBase_findIndexCore_VectorGlyphShape

// @f4 0x142431380  Scaleform/kernel/sf_array.h:430
extern "C" TargetStruct* Scaleform_ArrayBase_ctor_uchar(TargetStruct* self)
{
    self->unk00 = 0;
    self->unk08 = 0;
    self->unk10 = 0;

    return self;
}

// @f4 0x1424313a0  Scaleform/kernel/sf_array.h:430
extern "C" TargetStruct* Scaleform_ArrayBase_ctor_float(TargetStruct* self)
{
    self->unk00 = 0;
    self->unk08 = 0;
    self->unk10 = 0;

    return self;
}

// @f4 0x1424313c0  Scaleform/kernel/sf_array.h:219
// Clears a three-pointer record and returns it.

struct PointerTriple
{
	PointerTriple* Scaleform_ArrayData_ctor_uchar();

	void* first;   // 00
	void* second;  // 08
	void* third;   // 10
};

PointerTriple* PointerTriple::Scaleform_ArrayData_ctor_uchar()
{
	first = 0;
	second = 0;
	third = 0;
	return this;
}

// @f4 0x1424313e0  Scaleform/kernel/sf_array.h:219
extern "C" TargetStruct* Scaleform_ArrayData_ctor_float(TargetStruct* self)
{
    self->unk00 = 0;
    self->unk08 = 0;
    self->unk10 = 0;

    return self;
}

// @f4 0x142431400  Scaleform/kernel/sf_array.h:88
extern "C" TargetStruct* Scaleform_ArrayDataBase_ctor_uchar(TargetStruct* self)
{
    self->unk00 = 0;
    self->unk08 = 0;
    self->unk10 = 0;

    return self;
}

// @f4 0x142431420  Scaleform/kernel/sf_array.h:88
extern "C" TargetStruct* Scaleform_ArrayDataBase_ctor_float(TargetStruct* self)
{
    self->unk00 = 0;
    self->unk08 = 0;
    self->unk10 = 0;

    return self;
}

// @f4 0x142431440  Scaleform/kernel/sf_array.h:897
extern "C" TargetStruct* Scaleform_ArrayLH_POD_unsigned_char_75_Scaleform_ArrayDefaultPolicy_ctor(TargetStruct* self)
{
    self->unk00 = 0;
    self->unk08 = 0;
    self->unk10 = 0;

    return self;
}

// @f4 0x142431460  Scaleform/kernel/sf_array.h:897
extern "C" TargetStruct* Scaleform_ArrayLH_POD_float_2_Scaleform_ArrayDefaultPolicy_ctor(TargetStruct* self)
{
    self->unk00 = 0;
    self->unk08 = 0;
    self->unk10 = 0;

    return self;
}

// @f4 0x142431480  Scaleform/kernel/sf_arraypaged.h:152
namespace ns_Scaleform_ArrayPagedBase_ctor {
struct TargetStruct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
};

extern "C" TargetStruct* Scaleform_ArrayPagedBase_ctor(TargetStruct* self)
{
    self->unk08 = 0;
    self->unk10 = 0;
    self->unk18 = 0;
    self->unk20 = 0;

    return self;
}
}   // namespace ns_Scaleform_ArrayPagedBase_ctor

// @f4 0x1424314a0
namespace ns_Scaleform_ArrayPagedLH_POD_ctor {
struct TargetStruct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
};

extern "C" TargetStruct* Scaleform_ArrayPagedLH_POD_ctor(TargetStruct* self)
{
    self->unk08 = 0;
    self->unk10 = 0;
    self->unk18 = 0;
    self->unk20 = 0;

    return self;
}
}   // namespace ns_Scaleform_ArrayPagedLH_POD_ctor

// @f4 0x1424314c0  Scaleform/kernel/sf_arrayunsafe.h:56
extern "C" TargetStruct* Scaleform_ArrayUnsafeBase_ctor(TargetStruct* self)
{
    self->unk00 = 0;
    self->unk08 = 0;
    self->unk10 = 0;

    return self;
}

// @f4 0x1424314e0  Scaleform/kernel/sf_arrayunsafe.h:268
extern "C" TargetStruct* Scaleform_ArrayUnsafeLH_POD_Scaleform_Render_Texture_UpdateDesc_2_ctor(TargetStruct* self)
{
    self->unk00 = 0;
    self->unk08 = 0;
    self->unk10 = 0;

    return self;
}

// @f4 0x142431500  Scaleform/kernel/sf_hash.h:914
Pointer* Scaleform_HashSet_ctor_VectorGlyphShape(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}

// @f4 0x142431510  Scaleform/kernel/sf_hash.h:196
Pointer* Scaleform_HashSetBase_ctor_VectorGlyphShape(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}

// @f4 0x142431520  Scaleform/kernel/sf_hash.h:973
Pointer* Scaleform_HashSetLH_ctor_Ptr(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}

// @f4 0x142431530  Scaleform/kernel/sf_hash.h:153
namespace ns_Scaleform_HashsetCachedEntry_ctor_Render_GlyphCache {
struct Obj {
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
};

extern "C" Obj* Scaleform_HashsetCachedEntry_ctor_Render_GlyphCache(Obj* self, Obj* e)
{
    self->unk00 = e->unk00;
    self->unk08 = e->unk08;
    void* p = e->unk10;
    if (p != nullptr) {
        void** vtbl = *reinterpret_cast<void***>(reinterpret_cast<uint8_t*>(p) + 0x10);
        typedef void (*Fn)(void*);
        Fn fn = reinterpret_cast<Fn>(vtbl[1]);
        fn(reinterpret_cast<uint8_t*>(p) + 0x10);
    }
    self->unk10 = e->unk10;
    return self;
}
}   // namespace ns_Scaleform_HashsetCachedEntry_ctor_Render_GlyphCache

// @f4 0x142431580  Scaleform/kernel/sf_hash.h:155
struct SharedReference
{
    virtual void Release();
    virtual void AddReference();
};

struct SharedValue
{
    void* dispatch;
    void* value;
    SharedReference reference;
};

struct ValueBinding
{
    void* owner;
    void* metadata;
    SharedValue* sharedValue;
};

ValueBinding* Scaleform_HashsetCachedEntry_ctor_Ptr_Render_VectorGlyphShape_PtrHashFunctor_int64(ValueBinding* binding, SharedValue* const& source, void* owner)
{
    binding->owner = owner;
    if (source)
    {
        source->reference.AddReference();
    }
    binding->sharedValue = source;
    return binding;
}

// @f4 0x142431630  Scaleform/kernel/SF_RefCount.h:402
struct Scaleform_Ptr_Scaleform_Render_ShapeMeshProvider_ctor_AS3_All_Obj {
    void* unk00;
};


extern "C" Scaleform_Ptr_Scaleform_Render_ShapeMeshProvider_ctor_AS3_All_Obj* Scaleform_Ptr_Scaleform_Render_VectorGlyphShape_ctor_Render_GlyphCache(Scaleform_Ptr_Scaleform_Render_ShapeMeshProvider_ctor_AS3_All_Obj* out, Scaleform_Ptr_Scaleform_Render_ShapeMeshProvider_ctor_AS3_All_Obj** src)
{
    Scaleform_Ptr_Scaleform_Render_ShapeMeshProvider_ctor_AS3_All_Obj* p = *src;
    if (p != nullptr) {
        void** vtable = *reinterpret_cast<void***>(reinterpret_cast<uint8_t*>(p) + 0x10);
        typedef void (*ReleaseFn)(void*);
        ReleaseFn fn = reinterpret_cast<ReleaseFn>(vtable[1]);
        fn(reinterpret_cast<uint8_t*>(p) + 0x10);
    }
    out->unk00 = *src;
    return out;
}

// @f4 0x142431670  Scaleform/kernel/SF_RefCount.h:397
namespace ns_Scaleform_Ptr_Scaleform_Render_VectorGlyphShape_ctor_Render_GlyphCache_2 {
struct MeshProvider_RCImpl
{
    virtual void unknown000();
    virtual void unknown008();
};

struct VectorGlyphShape
{
    uint8_t unknown000[0x10];
    MeshProvider_RCImpl object;
};

struct Slot
{
    VectorGlyphShape* object;
};

Slot* Scaleform_Ptr_Scaleform_Render_VectorGlyphShape_ctor_Render_GlyphCache_2(Slot* slot, VectorGlyphShape* pobj)
{
    if (pobj != NULL)
        pobj->object.unknown008();
    slot->object = pobj;
    return slot;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_VectorGlyphShape_ctor_Render_GlyphCache_2

// @f4 0x142431d50  Scaleform/render/Render_GlyphCache.h:157
namespace ns_Scaleform_Render_GlyphScanlineFilter_ctor {
namespace Scaleform {
namespace Render {
class GlyphScanlineFilter {
public:
    GlyphScanlineFilter(float centerWeight, float innerWeight, float outerWeight);

private:
    unsigned char Center[256];
    unsigned char Inner[256];
    unsigned char Outer[256];
};

// src: PC_PDB_2019 0x142431d50
GlyphScanlineFilter::GlyphScanlineFilter(float prim, float second, float tert)
{
    const float normalization = 1.0f / (2.0f * second + prim + 2.0f * tert);
    prim *= normalization;
    second *= normalization;
    tert *= normalization;
    for (unsigned intensity = 0; intensity < 256; ++intensity) {
        Center[intensity] = static_cast<unsigned char>(floorf(intensity * prim));
        Inner[intensity] = static_cast<unsigned char>(floorf(intensity * second));
        Outer[intensity] = static_cast<unsigned char>(floorf(intensity * tert));
    }
}
}
}
}   // namespace ns_Scaleform_Render_GlyphScanlineFilter_ctor

// @f4 0x1424322d0  Scaleform/kernel/sf_hash.h:1284
namespace ns_Scaleform_Hash_dtor_GlyphParamHash {
struct Element
{
    uint8_t unknown000[8];
    uint64_t count;
    int64_t unknown010;
    uint8_t ArenaIsEmpty[8];
};

struct Object
{
    Element* buffer;
};

struct MemoryHeap
{
    virtual void unknown000() = 0;
    virtual void CreateArena() = 0;
    virtual void DestroyArena() = 0;
    virtual void ArenaIsEmpty() = 0;
    virtual void CreateHeap() = 0;
    virtual void SetLimitHandler() = 0;
    virtual void SetLimit() = 0;
    virtual void AddRef() = 0;
    virtual void Release() = 0;
    virtual void unknown048() = 0;
    virtual void unknown050() = 0;
    virtual void Realloc() = 0;
    virtual void Free(Element* buffer) = 0;
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

void Scaleform_Hash_dtor_GlyphParamHash(Object* object)
{
    if (object->buffer != NULL)
    {
        uint64_t count = object->buffer->count;
        for (uint64_t i = 0; i <= count; ++i)
        {
            if (object->buffer[i].unknown010 != -2)
                object->buffer[i].unknown010 = -2;
        }
        Scaleform_Memory_pGlobalHeap->Free(object->buffer);
        object->buffer = NULL;
    }
}
}   // namespace ns_Scaleform_Hash_dtor_GlyphParamHash

// @f4 0x142432330  Scaleform/kernel/sf_hash.h:1414
namespace ns_Scaleform_HashLH_dtor_GlyphParamHash {
struct MemoryHeap
{
    virtual void v00();
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual void v20();
    virtual void v28();
    virtual void v30();
    virtual void v38();
    virtual void v40();
    virtual void v48();
    virtual void v50();
    virtual void v58();
    virtual void Free(void* block);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

struct Slot
{
    int64_t key;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

struct Table
{
    uint64_t unk00;
    uint64_t mask;
    Slot slots[1];
};

struct Owner
{
    Table* table;
};

void Scaleform_HashLH_dtor_Render(Owner* owner)
{
    if (owner->table)
    {
        uint64_t mask = owner->table->mask;
        for (uint64_t i = 0; i <= mask; ++i)
        {
            if (owner->table->slots[i].key != -2)
                owner->table->slots[i].key = -2;
        }
        Scaleform_Memory_pGlobalHeap->Free(owner->table);
        owner->table = 0;
    }
}
}   // namespace ns_Scaleform_HashLH_dtor_GlyphParamHash

// @f4 0x142432390  Scaleform/kernel/sf_hash.h:919
namespace ns_Scaleform_HashSet_dtor_GlyphParamHash {
struct MemoryHeap
{
    virtual void v00();
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual void v20();
    virtual void v28();
    virtual void v30();
    virtual void v38();
    virtual void v40();
    virtual void v48();
    virtual void v50();
    virtual void v58();
    virtual void Free(void* block);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

struct Slot
{
    int64_t key;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

struct Table
{
    uint64_t unk00;
    uint64_t mask;
    Slot slots[1];
};

struct Owner
{
    Table* table;
};

void Scaleform_HashSet_dtor_GlyphParamHash(Owner* owner)
{
    if (owner->table)
    {
        uint64_t mask = owner->table->mask;
        for (uint64_t i = 0; i <= mask; ++i)
        {
            if (owner->table->slots[i].key != -2)
                owner->table->slots[i].key = -2;
        }
        Scaleform_Memory_pGlobalHeap->Free(owner->table);
        owner->table = 0;
    }
}
}   // namespace ns_Scaleform_HashSet_dtor_GlyphParamHash

// @f4 0x142432400  Scaleform/kernel/sf_hash.h:202
namespace ns_Scaleform_HashSetBase_dtor_GlyphParamHash {
struct MemoryHeap
{
    virtual void v00();
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual void v20();
    virtual void v28();
    virtual void v30();
    virtual void v38();
    virtual void v40();
    virtual void v48();
    virtual void v50();
    virtual void v58();
    virtual void Free(void* block);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

struct Slot
{
    int64_t key;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

struct Table
{
    uint64_t unk00;
    uint64_t mask;
    Slot slots[1];
};

struct Owner
{
    Table* table;
};

void Scaleform_HashSetBase_dtor_GlyphParamHash(Owner* owner)
{
    if (owner->table)
    {
        uint64_t mask = owner->table->mask;
        for (uint64_t i = 0; i <= mask; ++i)
        {
            if (owner->table->slots[i].key != -2)
                owner->table->slots[i].key = -2;
        }
        Scaleform_Memory_pGlobalHeap->Free(owner->table);
        owner->table = 0;
    }
}
}   // namespace ns_Scaleform_HashSetBase_dtor_GlyphParamHash

// @f4 0x142432460  Scaleform/kernel/sf_hash.h:202
namespace ns_Scaleform_HashSetBase_dtor_VectorGlyphShape {
extern "C" unsigned __int64 Scaleform_Memory_pGlobalHeap;

// Value held by a hash-set entry; the ref-counted object begins 0x10 bytes in.
struct MeshProvider_RCImpl {
    virtual void firstVirtual() {}
    virtual void secondVirtual() {}
    virtual void releaseValue() {}
};

struct HashEntry {
    unsigned __int64 nextInChain;  // +0x00
    unsigned __int64 reserved;     // +0x08
    void*            value;       // +0x10
};  // sizeof = 0x18

struct HashSetTable {
    unsigned __int64 reserved0;    // +0x00
    unsigned __int64 sizeMask;     // +0x08
    HashEntry        entries[1];   // +0x10
};  // sizeof = 0x10 + entries

struct GlobalHeap {
    void** vtable;                 // +0x00
};

struct GlyphHashSet {
    HashSetTable* pTable;          // +0x00
    void Scaleform_HashSetBase_dtor_VectorGlyphShape();
};

void GlyphHashSet::Scaleform_HashSetBase_dtor_VectorGlyphShape()
{
    if (pTable != nullptr)
    {
        for (unsigned __int64 i = 0, n = pTable->sizeMask; i <= n; ++i)
        {
            HashEntry* entry = &pTable->entries[i];
            if (entry->nextInChain != (unsigned __int64)-2)
            {
                void* held = entry->value;
                if (held != nullptr)
                {
                    MeshProvider_RCImpl* obj = (MeshProvider_RCImpl*)((char*)held + 0x10);
                    obj->releaseValue();
                }
                entry->nextInChain = (unsigned __int64)-2;
            }
        }

        GlobalHeap* heap = (GlobalHeap*)Scaleform_Memory_pGlobalHeap;
        ((void (__fastcall *)(GlobalHeap*, void*))heap->vtable[12])(heap, pTable);
        pTable = nullptr;
    }
}
}   // namespace ns_Scaleform_HashSetBase_dtor_VectorGlyphShape

// @f4 0x142432510  Scaleform/kernel/sf_listalloc.h:96
namespace ns_Scaleform_ListAllocBase_dtor_GlyphNode {
// Scaleform::ListAllocBase<Scaleform::Render::GlyphNode, 127, ...>::~ListAllocBase
// src: PDB 1.10.155

struct MemoryHeapVtbl;

// Scaleform heap object: the first word is the vtable pointer.
struct MemoryHeap {
    const MemoryHeapVtbl* pVtbl;  // 0x00
};

// Virtual table of the heap; the release entry sits at 0x60.
struct MemoryHeapVtbl {
    void* pfn_00[12];                                  // 0x00
    void (*Free)(MemoryHeap* heap, void* pMemory);  // 0x60
};

// One page of the block allocator: the node storage, then the list link.
struct ListAllocPage {
    char Nodes[0x1fc0];
    ListAllocPage* pNext;  // 0x1fc0
};

// Allocator base: a singly linked list of pages.
struct ListAllocBase {
    ListAllocPage* FirstPage;  // 0x00
};

extern "C" MemoryHeap* Scaleform_Memory_pGlobalHeap;  // Scaleform::Memory::pGlobalHeap

void Scaleform_ListAllocBase_dtor_GlyphNode(ListAllocBase* self)
{
    ListAllocPage* page = self->FirstPage;
    while (page != nullptr) {
        ListAllocPage* pNext = page->pNext;
        Scaleform_Memory_pGlobalHeap->pVtbl->Free(Scaleform_Memory_pGlobalHeap, page);
        page = pNext;
    }
}
}   // namespace ns_Scaleform_ListAllocBase_dtor_GlyphNode

// @f4 0x142432550  Scaleform/kernel/sf_listalloc.h:96
namespace ns_Scaleform_ListAllocBase_dtor_GlyphSlot {
extern "C" void* Scaleform_Memory_pGlobalHeap;

extern "C" void Scaleform_ListAllocBase_dtor_GlyphSlot(void* self)
{
    void* node = *static_cast<void**>(self);
    if (node != nullptr) {
        do {
            void* obj = Scaleform_Memory_pGlobalHeap;
            void* next = *reinterpret_cast<void**>(static_cast<uint8_t*>(node) + 0x3398);
            void** vtable = *static_cast<void***>(obj);
            typedef void (*Fn)(void*, void*);
            Fn fn = reinterpret_cast<Fn>(vtable[0x60 / 8]);
            fn(obj, node);
            node = next;
        } while (node != nullptr);
    }
}
}   // namespace ns_Scaleform_ListAllocBase_dtor_GlyphSlot

// @f4 0x142432590  Scaleform/kernel/sf_listalloc.h:96
namespace ns_Scaleform_ListAllocBase_dtor_TextNotifier {
struct Node
{
    uint8_t unknown000[0xfe0];
    Node* next;
};

struct MemoryHeap
{
    virtual void unknown000() = 0;
    virtual void unknown008() = 0;
    virtual void unknown010() = 0;
    virtual void unknown018() = 0;
    virtual void unknown020() = 0;
    virtual void unknown028() = 0;
    virtual void unknown030() = 0;
    virtual void unknown038() = 0;
    virtual void unknown040() = 0;
    virtual void unknown048() = 0;
    virtual void unknown050() = 0;
    virtual void unknown058() = 0;
    virtual void unknown060(Node* node) = 0;
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

void Scaleform_ListAllocBase_dtor_TextNotifier(Node** object)
{
    Node* current = *object;
    if (current == NULL)
        return;
    Node* next;
    do
    {
        MemoryHeap* iface = Scaleform_Memory_pGlobalHeap;
        next = current->next;
        iface->unknown060(current);
        current = next;
    } while (next != NULL);
}
}   // namespace ns_Scaleform_ListAllocBase_dtor_TextNotifier

// @f4 0x1424325d0
namespace ns_Scaleform_ListAllocLH_POD_Scaleform_Render_GlyphNode_127_75_dtor {
extern "C" void* Scaleform_Memory_pGlobalHeap;

extern "C" void Scaleform_ListAllocLH_POD_Scaleform_Render_GlyphNode_127_75_dtor(void* self)
{
    void* node = *static_cast<void**>(self);
    if (node != nullptr) {
        do {
            void* obj = Scaleform_Memory_pGlobalHeap;
            void* next = *reinterpret_cast<void**>(static_cast<uint8_t*>(node) + 0x1fc0);
            void** vtable = *static_cast<void***>(obj);
            typedef void (*Fn)(void*, void*);
            Fn fn = reinterpret_cast<Fn>(vtable[0x60 / 8]);
            fn(obj, node);
            node = next;
        } while (node != nullptr);
    }
}
}   // namespace ns_Scaleform_ListAllocLH_POD_Scaleform_Render_GlyphNode_127_75_dtor

// @f4 0x142432610
namespace ns_Scaleform_ListAllocLH_POD_Scaleform_Render_GlyphSlot_127_75_dtor {
extern "C" void* Scaleform_Memory_pGlobalHeap;

extern "C" void Scaleform_ListAllocLH_POD_Scaleform_Render_GlyphSlot_127_75_dtor(void* self)
{
    void* node = *static_cast<void**>(self);
    if (node != nullptr) {
        do {
            void* obj = Scaleform_Memory_pGlobalHeap;
            void* next = *reinterpret_cast<void**>(static_cast<uint8_t*>(node) + 0x3398);
            void** vtable = *static_cast<void***>(obj);
            typedef void (*Fn)(void*, void*);
            Fn fn = reinterpret_cast<Fn>(vtable[0x60 / 8]);
            fn(obj, node);
            node = next;
        } while (node != nullptr);
    }
}
}   // namespace ns_Scaleform_ListAllocLH_POD_Scaleform_Render_GlyphSlot_127_75_dtor

// @f4 0x142432650
namespace ns_Scaleform_ListAllocLH_POD_Scaleform_Render_TextNotifier_127_75_dtor {
struct Node
{
    uint8_t unknown000[0xfe0];
    Node* next;
};

struct MemoryHeap
{
    virtual void unknown000() = 0;
    virtual void unknown008() = 0;
    virtual void unknown010() = 0;
    virtual void unknown018() = 0;
    virtual void unknown020() = 0;
    virtual void unknown028() = 0;
    virtual void unknown030() = 0;
    virtual void unknown038() = 0;
    virtual void unknown040() = 0;
    virtual void unknown048() = 0;
    virtual void unknown050() = 0;
    virtual void unknown058() = 0;
    virtual void unknown060(Node* node) = 0;
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

void Scaleform_ListAllocLH_POD_Scaleform_Render_TextNotifier_127_75_dtor(Node** object)
{
    Node* current = *object;
    if (current == NULL)
        return;
    Node* next;
    do
    {
        MemoryHeap* iface = Scaleform_Memory_pGlobalHeap;
        next = current->next;
        iface->unknown060(current);
        current = next;
    } while (next != NULL);
}
}   // namespace ns_Scaleform_ListAllocLH_POD_Scaleform_Render_TextNotifier_127_75_dtor

// @f4 0x142432740
namespace ns_Scaleform_Render_ShapeDataPacked_dtor_ArrayLH_POD {
struct Member30
{
	char data[0x18];
};

struct Member48
{
	char data[0x8];
};

struct Object
{
	char pad00[0x30];
	Member30 k30;
	Member48 k48;
};
void Scaleform_ArrayDataBase_dtor_Render_StrokeStyleType(void* apThis);
void Scaleform_ArrayDataBase_dtor_Render_FillStyleType(void* apThis);
void Scaleform_RefCountImplCore_dtor(Object* apThis);

void Scaleform_Render_ShapeDataPacked_dtor_ArrayLH_POD(Object* apThis)
{
	Scaleform_ArrayDataBase_dtor_Render_StrokeStyleType(&apThis->k48);
	Scaleform_ArrayDataBase_dtor_Render_FillStyleType(&apThis->k30);
	Scaleform_RefCountImplCore_dtor(apThis);
}
}   // namespace ns_Scaleform_Render_ShapeDataPacked_dtor_ArrayLH_POD

// @f4 0x142432790  Scaleform/render/Render_FontCacheHandle.h:45
namespace ns_Scaleform_Render_FontCacheHandleManager_dtor {
struct Lock
{
	char data[0x8];
};

struct FontCacheHandleManager
{
	void** pVtable;
	char pad08[0x8];
	Lock k10;
};
extern void* Scaleform_Render_FontCacheHandleManager_vftable[];
void Scaleform_Render_FontCacheHandleManager_DestroyAllFonts(FontCacheHandleManager* apThis);
void Scaleform_Lock_dtor(void* apThis);
void Scaleform_RefCountImplCore_dtor(FontCacheHandleManager* apThis);

void Scaleform_Render_FontCacheHandleManager_dtor(FontCacheHandleManager* apThis)
{
	apThis->pVtable = Scaleform_Render_FontCacheHandleManager_vftable;
	Scaleform_Render_FontCacheHandleManager_DestroyAllFonts(apThis);
	Scaleform_Lock_dtor(&apThis->k10);
	Scaleform_RefCountImplCore_dtor(apThis);
}
}   // namespace ns_Scaleform_Render_FontCacheHandleManager_dtor

// @f4 0x1424327c0  Scaleform/render/Render_GlyphCache.cpp:267
namespace ns_Scaleform_Render_GlyphCache_dtor {
extern unsigned char Scaleform_Render_TessBase_vftable[];
void Scaleform_Render_LinearHeap_ClearAndRelease(void* heap);

struct RefCount {
    long refCount;
};

struct RefCountVImpl {
    virtual void reserved0();
    virtual void reserved1();
    virtual void Release();
};

struct MemoryHeap {
    virtual void reserved0();
    virtual void reserved1();
    virtual void reserved2();
    virtual void reserved3();
    virtual void reserved4();
    virtual void reserved5();
    virtual void reserved6();
    virtual void reserved7();
    virtual void reserved8();
    virtual void reserved9();
    virtual void reserved10();
    virtual void reserved11();
    virtual void Free(void* data);
};

struct DataArray {
    void* data;
    unsigned char reserved[0x10];
};

struct ImageWord {
    union {
        void* ptr;
        RefCount* counted;
        RefCountVImpl* released;
    };
};

struct ImageData {
    union {
        struct {
            unsigned char reserved00[0x18];
            RefCount* count;
            unsigned char reserved20[0x20];
            RefCountVImpl* fillA;
            RefCountVImpl* fillB;
            void* reserved50;
            unsigned char reserved58[0x08];
            unsigned char queue[0x20];
        };
        ImageWord words[16];
    };
};

struct Fitter {
    void* vftable;
    unsigned char reserved[0x08];
    unsigned char heap[0x110];
    ~Fitter()
    {
        Scaleform_Render_LinearHeap_ClearAndRelease(heap);
        vftable = Scaleform_Render_TessBase_vftable;
    }
};

struct Rasterizer {
    void* vftable;
    unsigned char heap[0x5c8];
    ~Rasterizer()
    {
        Scaleform_Render_LinearHeap_ClearAndRelease(heap);
        vftable = Scaleform_Render_TessBase_vftable;
    }
};

struct GlyphCache {
    void* refCountVftable;
    unsigned char reserved08[0x08];
    void* cacheBaseVftable;
    void* configVftable;
    unsigned char fields20[0x78];
    ImageData textures[32];
    unsigned char queue1098[0x70];
    ImageWord loopAnchor;
    unsigned char fields1110[0xe8];
    RefCountVImpl* updateBuffer;
    unsigned char glyphsToUpdate[0x28];
    DataArray rectsToUpdate;
    unsigned char textLists[0x20];
    void* notifierVftable;
    unsigned char reserved1268[0x08];
    void* fontHandleManager;
    unsigned char fields1278[0x20];
    unsigned char vectorGlyphCache[0x08];
    void* solidFill;
    void* maskFill;
    unsigned char fields12b0[0x108];
    Fitter fitter;
    Rasterizer rasterizer;
    DataArray rasterData;
    DataArray rasterDataSrc;
    DataArray knockOutCopy;
    unsigned char reserved1af0[0x08];
    DataArray blurStack;
    DataArray blurSum;
    unsigned char heap1[0x28];
    unsigned char heap2[0x28];
    void* strokerVftable;
    unsigned char strokerRest[0x50];
    void* tmpPath1Vftable;
    unsigned char tmpPath1Rest[0x58];
    void* tmpPath2Vftable;
};

extern unsigned char Scaleform_Render_GlyphCache_vftable_RefCountBase[];
extern unsigned char Scaleform_Render_GlyphCache_vftable_CacheBase[];
extern unsigned char Scaleform_Render_GlyphCache_vftable_GlyphCacheConfig[];
extern unsigned char Scaleform_Render_TessBase_vftable[];
extern unsigned char Scaleform_Render_GlyphEvictNotifier_vftable[];
extern unsigned char Scaleform_Render_GlyphCacheConfig_vftable[];
extern unsigned char Scaleform_Render_CacheBase_vftable[];
extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

void Scaleform_Render_GlyphCache_Destroy(GlyphCache* cache);
void Scaleform_Render_LinearHeap_ClearAndRelease(void* heap);
void Scaleform_RefCountNTSImpl_Release(void* object);
void Scaleform_RefCountImpl_Release(void* object);
void Scaleform_HashSetBase_dtor_VectorGlyphShape(void* hashSet);
void Scaleform_ArrayPagedBase_ClearAndRelease_GlyphCache(void* array);
void Scaleform_Render_GlyphQueue_dtor(void* queue);
void Scaleform_Render_ImageData_freePlanes(ImageData* image);
void Scaleform_RefCountImplCore_dtor(GlyphCache* cache);

void Scaleform_Render_GlyphCache_dtor(GlyphCache* cache)
{
    cache->refCountVftable = Scaleform_Render_GlyphCache_vftable_RefCountBase;
    cache->cacheBaseVftable = Scaleform_Render_GlyphCache_vftable_CacheBase;
    cache->configVftable = Scaleform_Render_GlyphCache_vftable_GlyphCacheConfig;
    Scaleform_Render_GlyphCache_Destroy(cache);

    cache->tmpPath2Vftable = Scaleform_Render_TessBase_vftable;
    cache->tmpPath1Vftable = Scaleform_Render_TessBase_vftable;
    cache->strokerVftable = Scaleform_Render_TessBase_vftable;
    Scaleform_Render_LinearHeap_ClearAndRelease(&cache->heap2);
    Scaleform_Render_LinearHeap_ClearAndRelease(&cache->heap1);

    Scaleform_Memory_pGlobalHeap->Free(cache->blurSum.data);
    Scaleform_Memory_pGlobalHeap->Free(cache->blurStack.data);
    Scaleform_Memory_pGlobalHeap->Free(cache->knockOutCopy.data);
    Scaleform_Memory_pGlobalHeap->Free(cache->rasterDataSrc.data);
    Scaleform_Memory_pGlobalHeap->Free(cache->rasterData.data);

    cache->rasterizer.~Rasterizer();
    cache->fitter.~Fitter();

    if (cache->maskFill)
        Scaleform_RefCountNTSImpl_Release(cache->maskFill);
    if (cache->solidFill)
        Scaleform_RefCountNTSImpl_Release(cache->solidFill);

    Scaleform_HashSetBase_dtor_VectorGlyphShape(&cache->vectorGlyphCache);

    if (cache->fontHandleManager)
        Scaleform_RefCountImpl_Release(cache->fontHandleManager);

    void* updateData = cache->rectsToUpdate.data;
    cache->notifierVftable = Scaleform_Render_GlyphEvictNotifier_vftable;
    Scaleform_Memory_pGlobalHeap->Free(updateData);

    Scaleform_ArrayPagedBase_ClearAndRelease_GlyphCache(&cache->glyphsToUpdate);

    if (cache->updateBuffer)
        cache->updateBuffer->Release();

    Scaleform_Render_GlyphQueue_dtor(&cache->queue1098);

    int index = 31;
    ImageWord* slot = &cache->loopAnchor;
    for (; index >= 0; --index) {
        slot -= 16;
        if (slot[0].counted)
            Scaleform_RefCountNTSImpl_Release(slot[0].counted);
        if (slot[-1].released)
            slot[-1].released->Release();
        if (slot[-2].released)
            slot[-2].released->Release();
        Scaleform_Render_ImageData_freePlanes(reinterpret_cast<ImageData*>(slot - 10));
        RefCount* count = slot[-7].counted;
        if (count && _InterlockedDecrement(&count->refCount) == 0)
            Scaleform_Memory_pGlobalHeap->Free(count);
    }

    cache->configVftable = Scaleform_Render_GlyphCacheConfig_vftable;
    cache->cacheBaseVftable = Scaleform_Render_CacheBase_vftable;
    Scaleform_RefCountImplCore_dtor(cache);
}
}   // namespace ns_Scaleform_Render_GlyphCache_dtor

// @f4 0x142432a00
extern void* Scaleform_Render_TessBase_vftable[];
void Scaleform_Render_LinearHeap_ClearAndRelease(void* apThis);

void Scaleform_Render_GlyphFitter_dtor(void** apThis)
{
	Scaleform_Render_LinearHeap_ClearAndRelease(apThis + 2);
	*apThis = Scaleform_Render_TessBase_vftable;
}

// @f4 0x142432a30
namespace ns_Scaleform_Render_GlyphQueue_dtor {
class LocalHandleManager;

class MemoryManager {
public:
    virtual void unk00();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void unk48();
    virtual void unk50();
    virtual void Realloc();
    virtual void Free(void* block);
};

extern LocalHandleManager* Scaleform_Memory_pGlobalHeap;

void Scaleform_Render_Fence_Release(void* object);

struct NodeFE0 {
    uint8_t unk00[0xfe0];
    NodeFE0* next;
};

struct Node1FC0 {
    uint8_t unk00[0x1fc0];
    Node1FC0* next;
};

struct Node3398 {
    uint8_t unk00[0x3398];
    Node3398* next;
};

struct Slot {
    int64_t key;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

struct Table {
    uint64_t unk00;
    uint64_t lastIndex;
    Slot slots[1];
};

struct GlyphQueue {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    Node3398* unk20;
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
    void* unkC0;
    Node1FC0* unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    void* unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    Table* table108;
    uint64_t unk110;
    NodeFE0* unk118;
};

void Scaleform_Render_GlyphQueue_dtor(GlyphQueue* object)
{
    NodeFE0* node = object->unk118;
    while (node) {
        NodeFE0* next = node->next;
        ((MemoryManager*)(*&Scaleform_Memory_pGlobalHeap))->Free(node);
        node = next;
    }

    if (object->table108) {
        uint64_t last = object->table108->lastIndex;
        for (uint64_t index = 0; index <= last; ++index) {
            if (object->table108->slots[index].key != -2)
                object->table108->slots[index].key = -2;
        }
        ((MemoryManager*)(*&Scaleform_Memory_pGlobalHeap))->Free(object->table108);
        object->table108 = 0;
    }

    ((MemoryManager*)(*&Scaleform_Memory_pGlobalHeap))->Free(object->unkF0);

    Node1FC0* other = object->unkC8;
    while (other) {
        Node1FC0* next = other->next;
        ((MemoryManager*)(*&Scaleform_Memory_pGlobalHeap))->Free(other);
        other = next;
    }

    if (object->unkC0)
        Scaleform_Render_Fence_Release(object->unkC0);

    Node3398* tail = object->unk20;
    while (tail) {
        Node3398* next = tail->next;
        ((MemoryManager*)(*&Scaleform_Memory_pGlobalHeap))->Free(tail);
        tail = next;
    }
}
}   // namespace ns_Scaleform_Render_GlyphQueue_dtor

// @f4 0x142432b50
namespace ns_Scaleform_Render_GlyphRaster_dtor {
class MemoryHeap;
struct GlyphRaster;

class MemoryHeap
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12(unsigned __int64);
};

struct GlyphRaster
{
	char pad00[0x10];
	unsigned __int64 u10;
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountNTSImplCore_dtor(GlyphRaster*);

void Scaleform_Render_GlyphRaster_dtor(GlyphRaster* apThis)
{
	unsigned __int64 u102 = apThis->u10;
	Scaleform_Memory_pGlobalHeap->V12(u102);
	Scaleform_RefCountNTSImplCore_dtor(apThis);
}
}   // namespace ns_Scaleform_Render_GlyphRaster_dtor

// @f4 0x142432b80
namespace ns_Scaleform_Render_GlyphShape_dtor {
class MemoryHeap;
struct GlyphShape;

class MemoryHeap
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12(unsigned __int64);
};

struct Member30_Object
{
	char data[0x18];
};

struct Member48_Object
{
	char data[0x18];
};

struct GlyphShape
{
	char pad00[0x30];
	Member30_Object FillStyles;
	Member48_Object StrokeStyles;
	unsigned __int64 Data_Data_Data;
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_ArrayDataBase_dtor_Render_StrokeStyleType(void*);
void Scaleform_ArrayDataBase_dtor_Render_FillStyleType(void*);
void Scaleform_RefCountImplCore_dtor(GlyphShape*);

void Scaleform_Render_GlyphShape_dtor(GlyphShape* apThis)
{
	unsigned __int64 u602 = apThis->Data_Data_Data;
	Scaleform_Memory_pGlobalHeap->V12(u602);
	Scaleform_ArrayDataBase_dtor_Render_StrokeStyleType(&apThis->StrokeStyles);
	Scaleform_ArrayDataBase_dtor_Render_FillStyleType(&apThis->FillStyles);
	Scaleform_RefCountImplCore_dtor(apThis);
}
}   // namespace ns_Scaleform_Render_GlyphShape_dtor

// @f4 0x142432be0
namespace ns_Scaleform_Render_GlyphTextureMapper_dtor {
uint64_t Scaleform_Render_ImageData_freePlanes(uint64_t);
struct InterlockedWord4At0 {
    volatile long value;
};
class MemoryHeap {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
class DispatchInterface_32 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual uint64_t Release() = 0;
};
class RefCountVImpl {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual uint64_t Invoke() = 0;
};
uint64_t Scaleform_RefCountNTSImpl_Release(uint64_t);

extern uint64_t Scaleform_Memory_pGlobalHeap;

struct GlyphTextureMapper {
    uint8_t unknown0[56];
    uint64_t field38;
    uint8_t unknown40[32];
    uint64_t field60;
    uint64_t field68;
    uint64_t field70;
};

uint64_t Scaleform_Render_GlyphTextureMapper_dtor(const GlyphTextureMapper* typed1)
{
    const uint64_t value91 = typed1->field70;
    if (!(value91 == 0)) {
        Scaleform_RefCountNTSImpl_Release(value91);
    }
    const uint64_t value231 = typed1->field68;
    if (!(value231 == 0)) {
        const uint64_t value321 = *reinterpret_cast<const uint64_t*>(value231);
        reinterpret_cast<RefCountVImpl*>(value231)->Invoke();
    }
    const uint64_t value381 = typed1->field60;
    if (!(value381 == 0)) {
        const uint64_t value471 = *reinterpret_cast<const uint64_t*>(value381);
        reinterpret_cast<DispatchInterface_32*>(value381)->Release();
    }
    const uint64_t callResult571 = Scaleform_Render_ImageData_freePlanes(reinterpret_cast<uintptr_t>(typed1) + 0x20);
    const uint64_t value621 = typed1->field38;
    if (value621 == 0) {
        return callResult571;
    } else {
        const uint32_t atomicValue711 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At0*>(value621)->value));
        if (atomicValue711 != 0) {
            return callResult571;
        } else {
            const uint64_t value761 = Scaleform_Memory_pGlobalHeap;
            const uint64_t value831 = *reinterpret_cast<const uint64_t*>(value761);
            return reinterpret_cast<MemoryHeap*>(value761)->Invoke(value621);
        }
    }
}
}   // namespace ns_Scaleform_Render_GlyphTextureMapper_dtor

// @f4 0x142432c60  Scaleform/render/Render_TextMeshProvider.h:126
namespace ns_Scaleform_Render_VectorGlyphShape_dtor {
struct VectorGlyphShape;

struct MeshKeySetHandle
{
	char data[0x30];
};

struct VectorGlyphShape
{
	char* p0;
	char pad08[0x8];
	char* p10;
	MeshKeySetHandle k18;
	unsigned __int64 u48;
	unsigned __int64 u50;
};

extern char Scaleform_Render_VectorGlyphShape_vftable_RefCountBase[];
extern char Scaleform_Render_VectorGlyphShape_vftable_MeshProvider[];
extern char Scaleform_Render_MeshProvider_KeySupport_vftable_RefCountBase[];
extern char Scaleform_Render_MeshProvider_KeySupport_vftable[];
extern char Scaleform_Render_MeshProvider_vftable[];
void Scaleform_RefCountNTSImpl_Release(unsigned __int64);
void Scaleform_RefCountImpl_Release(unsigned __int64);
void Scaleform_Render_MeshKeySetHandle_releaseCache(void*);
void Scaleform_RefCountImplCore_dtor(VectorGlyphShape*);

void Scaleform_Render_VectorGlyphShape_dtor(VectorGlyphShape* apThis)
{
	apThis->p0 = Scaleform_Render_VectorGlyphShape_vftable_RefCountBase;
	apThis->p10 = Scaleform_Render_VectorGlyphShape_vftable_MeshProvider;
	unsigned __int64 u502 = apThis->u50;
	if (u502)
	{
	Scaleform_RefCountNTSImpl_Release(u502);
	}
	unsigned __int64 u482 = apThis->u48;
	if (u482)
	{
	Scaleform_RefCountImpl_Release(u482);
	}
	apThis->p0 = Scaleform_Render_MeshProvider_KeySupport_vftable_RefCountBase;
	apThis->p10 = Scaleform_Render_MeshProvider_KeySupport_vftable;
	Scaleform_Render_MeshKeySetHandle_releaseCache(&apThis->k18);
	apThis->p10 = Scaleform_Render_MeshProvider_vftable;
	Scaleform_RefCountImplCore_dtor(apThis);
}
}   // namespace ns_Scaleform_Render_VectorGlyphShape_dtor

// @f4 0x142432d10  Scaleform/kernel/sf_array.h:548
namespace ns_Scaleform_ArrayBase_operator_assign_uchar {
// src: reasoned name. Resizes the destination buffer then copies the source bytes.
void Scaleform_ArrayData_Resize_uchar_AllocatorLH_POD(void* dst, uint64_t size);

struct ByteBuf
{
    unsigned char* data;  // 0x00
    uint64_t size;        // 0x08
};
ByteBuf* Scaleform_ArrayBase_operator_assign_uchar(ByteBuf* dst, ByteBuf* a)
{
    Scaleform_ArrayData_Resize_uchar_AllocatorLH_POD(dst, a->size);
    for (uint64_t i = 0; i < dst->size; i++)
        dst->data[i] = a->data[i];
    return dst;
}
}   // namespace ns_Scaleform_ArrayBase_operator_assign_uchar

// @f4 0x142432d60  Scaleform/kernel/sf_array.h:901
namespace ns_Scaleform_ArrayLH_POD_operator_assign {
// Growable byte buffer: data pointer and byte count.
struct ByteBuffer
{
    uint8_t* data;
    size_t size;  // 0x08
};

void Scaleform_ArrayData_Resize_uchar_AllocatorLH_POD(ByteBuffer* buffer, size_t size);

// Assignment: resizes to other's size and copies its bytes.
ByteBuffer* Scaleform_ArrayLH_POD_operator_assign(ByteBuffer* buffer, const ByteBuffer* a)
{
    Scaleform_ArrayData_Resize_uchar_AllocatorLH_POD(buffer, a->size);
    for (size_t i = 0; i < buffer->size; ++i)
        buffer->data[i] = a->data[i];
    return buffer;
}
}   // namespace ns_Scaleform_ArrayLH_POD_operator_assign

// @f4 0x142432db0  Scaleform/kernel/SF_RefCount.h:447
namespace ns_Scaleform_Ptr_Scaleform_Render_VectorGlyphShape_operator_assign_Render_GlyphCache {
struct Cls {
    void* ptr;
};

extern "C" void* Scaleform_Ptr_Scaleform_Render_VectorGlyphShape_operator_assign_Render_GlyphCache(Cls* self, Cls* src)
{
    void* p = src->ptr;
    if (p != nullptr) {
        void** vt = *reinterpret_cast<void***>(static_cast<uint8_t*>(p) + 0x10);
        reinterpret_cast<void(*)(void*)>(vt[1])(static_cast<uint8_t*>(p) + 0x10);
    }
    void* q = self->ptr;
    if (q != nullptr) {
        void** vt = *reinterpret_cast<void***>(static_cast<uint8_t*>(q) + 0x10);
        reinterpret_cast<void(*)(void*)>(vt[2])(static_cast<uint8_t*>(q) + 0x10);
    }
    self->ptr = src->ptr;
    return self;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_VectorGlyphShape_operator_assign_Render_GlyphCache

// @f4 0x142432e00  Scaleform/kernel/SF_RefCount.h:455
namespace ns_Scaleform_Ptr_Scaleform_Render_VectorGlyphShape_operator_assign_Render_GlyphCache_2 {
struct MeshProvider_RCImpl
{
    virtual void Dummy0();
    virtual void IncRef();
    virtual void DecRef();
};

struct Holder
{
    MeshProvider_RCImpl* object;
};

struct Target
{
    void* vtbl;
    void* pad;
    MeshProvider_RCImpl sub;   // +0x10
};

Holder* Scaleform_Ptr_Scaleform_Render_VectorGlyphShape_operator_assign_Render_GlyphCache_2(Holder* self, Target* psrc)
{
    if (psrc)
        psrc->sub.IncRef();
    Target* old = (Target*)self->object;
    if (old)
        old->sub.DecRef();
    self->object = (MeshProvider_RCImpl*)psrc;
    return self;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_VectorGlyphShape_operator_assign_Render_GlyphCache_2

// @f4 0x142432e50  Scaleform/kernel/SF_RefCount.h:462
namespace ns_Scaleform_Ptr_Scaleform_Render_FontCacheHandleManager_operator_assign {
struct Object;
void Scaleform_RefCountImpl_Release(Object* object);

// An owning pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* Scaleform_Ptr_Scaleform_Render_FontCacheHandleManager_operator_assign(Object* other);
};

// Releases the current object and takes the new one.
ObjectPtr* ObjectPtr::Scaleform_Ptr_Scaleform_Render_FontCacheHandleManager_operator_assign(Object* src)
{
    if (object)
        Scaleform_RefCountImpl_Release(object);
    object = src;
    return this;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_FontCacheHandleManager_operator_assign

// @f4 0x142432e90  Scaleform/kernel/SF_RefCount.h:462
namespace ns_Scaleform_Ptr_Scaleform_Render_GlyphRaster_operator_assign {
struct Object;
void Scaleform_RefCountNTSImpl_Release(Object* object);

// An owning pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* Scaleform_Ptr_Scaleform_Render_GlyphRaster_operator_assign(Object* other);
};

// Releases the current object and takes the new one.
ObjectPtr* ObjectPtr::Scaleform_Ptr_Scaleform_Render_GlyphRaster_operator_assign(Object* src)
{
    if (object)
        Scaleform_RefCountNTSImpl_Release(object);
    object = src;
    return this;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_GlyphRaster_operator_assign

// @f4 0x142432ed0  Scaleform/kernel/SF_RefCount.h:462
namespace ns_Scaleform_Ptr_Scaleform_Render_GlyphShape_operator_assign {
struct Object;
void Scaleform_RefCountImpl_Release(Object* object);

// An owning pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* Scaleform_Ptr_Scaleform_Render_GlyphShape_operator_assign(Object* other);
};

// Releases the current object and takes the new one.
ObjectPtr* ObjectPtr::Scaleform_Ptr_Scaleform_Render_GlyphShape_operator_assign(Object* src)
{
    if (object)
        Scaleform_RefCountImpl_Release(object);
    object = src;
    return this;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_GlyphShape_operator_assign

// @f4 0x142432f10  Scaleform/kernel/SF_RefCount.h:462
namespace ns_Scaleform_Ptr_Scaleform_Render_GlyphTextureImage_operator_assign_Render_GlyphCache {
struct RefCountVImpl {
    virtual void Unk00();
    virtual void Unk08();
    virtual void Release();
};

struct Holder {
    RefCountVImpl* ptr;
};

extern "C" Holder* Scaleform_Ptr_Scaleform_Render_GlyphTextureImage_operator_assign_Render_GlyphCache(Holder* self, RefCountVImpl* src)
{
    RefCountVImpl* old = self->ptr;
    if (old != nullptr) {
        old->Release();
    }
    self->ptr = src;
    return self;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_GlyphTextureImage_operator_assign_Render_GlyphCache

// @f4 0x142432f50  Scaleform/kernel/SF_RefCount.h:455
namespace ns_Scaleform_Ptr_Scaleform_Render_GlyphTextureImage_operator_assign_Render_GlyphCache_2 {
struct RefCountVImpl
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
};

struct ObjectSlot
{
    RefCountVImpl* object;
};

ObjectSlot* Scaleform_Ptr_Scaleform_Render_GlyphTextureImage_operator_assign_Render_GlyphCache_2(ObjectSlot* slot, RefCountVImpl* psrc)
{
    if (psrc)
        psrc->unknown008();
    RefCountVImpl* previous = slot->object;
    if (previous)
        previous->unknown010();
    slot->object = psrc;
    return slot;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_GlyphTextureImage_operator_assign_Render_GlyphCache_2

// @f4 0x142432f90  Scaleform/kernel/SF_RefCount.h:455
namespace ns_Scaleform_Ptr_Scaleform_Render_RawImage_operator_assign_Render_GlyphCache {
struct RefCountVImpl
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
};

struct ObjectSlot
{
    RefCountVImpl* object;
};

ObjectSlot* Scaleform_Ptr_Scaleform_Render_RawImage_operator_assign_Render_GlyphCache(ObjectSlot* slot, RefCountVImpl* psrc)
{
    if (psrc)
        psrc->unknown008();
    RefCountVImpl* previous = slot->object;
    if (previous)
        previous->unknown010();
    slot->object = psrc;
    return slot;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_RawImage_operator_assign_Render_GlyphCache

// @f4 0x142433214
namespace ns_Scaleform_Render_GlyphCache_vector_deleting_dtor {
namespace Scaleform {
namespace Render {

struct GlyphCachePrimaryBase {
    virtual ~GlyphCachePrimaryBase();
    char pad[0x8];
};

struct GlyphCacheSecondaryBase {
    virtual ~GlyphCacheSecondaryBase();
};

class GlyphCache : public GlyphCachePrimaryBase, public GlyphCacheSecondaryBase {
public:
    // src: RTTI 0x142433214
    virtual ~GlyphCache();
};

} // namespace Render
} // namespace Scaleform

template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<Scaleform::Render::GlyphCache>();
}   // namespace ns_Scaleform_Render_GlyphCache_vector_deleting_dtor

// @f4 0x142433220
namespace ns_Scaleform_Render_GlyphCache_vector_deleting_dtor_2 {
namespace Scaleform {
namespace Render {

struct GlyphCachePrimaryBase {
    virtual ~GlyphCachePrimaryBase();
    char pad[0x10];
};

struct GlyphCacheSecondaryBase {
    virtual ~GlyphCacheSecondaryBase();
};

class GlyphCache : public GlyphCachePrimaryBase, public GlyphCacheSecondaryBase {
public:
    // src: RTTI 0x142433220
    virtual ~GlyphCache();
};

} // namespace Render
} // namespace Scaleform

template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<Scaleform::Render::GlyphCache>();
}   // namespace ns_Scaleform_Render_GlyphCache_vector_deleting_dtor_2

// @f4 0x14243322c
namespace ns_Scaleform_Render_VectorGlyphShape_vector_deleting_dtor {
namespace Scaleform {
    // src: reasoned from the reference-counted primary base and its size
    template <class T, int Stat>
    class RefCountBase
    {
    public:
        virtual ~RefCountBase();
        int RefCount;
    };

    namespace Render {
        // src: PC_PDB_2019 0x142f1af90
        class MeshProvider
        {
        public:
            virtual ~MeshProvider();
        };

        class MeshProvider_RCImpl : public RefCountBase<MeshProvider_RCImpl, 2>, public MeshProvider
        {
        public:
            MeshProvider_RCImpl();
            MeshProvider_RCImpl(const MeshProvider_RCImpl&);
            virtual ~MeshProvider_RCImpl();
        };

        // src: PC_PDB_2019 0x142433650
        // src: PC_PDB_2019 0x14243322c
        // Destruction through MeshProvider adjusts to the complete glyph shape.
        struct VectorGlyphShape : MeshProvider_RCImpl
        {
            template <class Provider>
            explicit VectorGlyphShape(const Provider& provider) : MeshProvider_RCImpl(provider) {}
            virtual ~VectorGlyphShape();
        };

        template VectorGlyphShape::VectorGlyphShape(const MeshProvider_RCImpl&);
    }
}
}   // namespace ns_Scaleform_Render_VectorGlyphShape_vector_deleting_dtor

// @f4 0x142433240
namespace ns_Scaleform_Ptr_Scaleform_Render_VectorGlyphShape_scalar_deleting_dtor {
extern "C" void operator_delete_BGSAIWorldLocation(void* ptr);

struct Cls {
    void* ptr;
};

extern "C" Cls* Scaleform_Ptr_Scaleform_Render_VectorGlyphShape_scalar_deleting_dtor(Cls* self, uint32_t flags)
{
    void* p = self->ptr;
    if (p != nullptr) {
        void** vtbl = *reinterpret_cast<void***>(static_cast<uint8_t*>(p) + 0x10);
        void (*fn)(void*) = reinterpret_cast<void (*)(void*)>(vtbl[2]);
        fn(static_cast<uint8_t*>(p) + 0x10);
    }
    if (flags & 1) {
        operator_delete_BGSAIWorldLocation(self);
    }
    return self;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_VectorGlyphShape_scalar_deleting_dtor

// @f4 0x142433280
namespace ns_Scaleform_RefCountBase_scalar_deleting_dtor_FontCacheHandleManager {
class MemoryHeap
{
public:
	virtual void Unknown00();
	virtual void Size();
	virtual void GetMemoryStats();
	virtual void ContainsBlockImpl();
	virtual void AllocateAlignImpl();
	virtual void DeallocateAlignImpl();
	virtual void TryAllocateImpl();
	virtual void GetName();
	virtual void Allocate();
	virtual void Unknown09();
	virtual void PointerInHeap();
	virtual void TotalSize();
	virtual void Deallocate(void* apMemory);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountImplCore_dtor(void* apThis);

void* Scaleform_RefCountBase_scalar_deleting_dtor_FontCacheHandleManager(void* apThis, unsigned int auiFlags)
{
	Scaleform_RefCountImplCore_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_RefCountBase_scalar_deleting_dtor_FontCacheHandleManager

// @f4 0x1424332c0
namespace ns_Scaleform_RefCountBase_scalar_deleting_dtor_GlyphCache {
class MemoryHeap
{
public:
	virtual void Unknown00();
	virtual void Size();
	virtual void GetMemoryStats();
	virtual void ContainsBlockImpl();
	virtual void AllocateAlignImpl();
	virtual void DeallocateAlignImpl();
	virtual void TryAllocateImpl();
	virtual void GetName();
	virtual void Allocate();
	virtual void Unknown09();
	virtual void PointerInHeap();
	virtual void TotalSize();
	virtual void Deallocate(void* apMemory);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountImplCore_dtor(void* apThis);

void* Scaleform_RefCountBase_scalar_deleting_dtor_GlyphCache(void* apThis, unsigned int auiFlags)
{
	Scaleform_RefCountImplCore_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_RefCountBase_scalar_deleting_dtor_GlyphCache

// @f4 0x142433300
namespace ns_Scaleform_RefCountBaseNTS_scalar_deleting_dtor_GlyphRaster {
class MemoryHeap
{
public:
	virtual void Unknown00();
	virtual void CreateArena();
	virtual void DestroyArena();
	virtual void ArenaIsEmpty();
	virtual void CreateHeap();
	virtual void SetLimitHandler();
	virtual void SetLimit();
	virtual void AddRef();
	virtual void Release();
	virtual void Unknown09();
	virtual void Unknown10();
	virtual void Realloc();
	virtual void Deallocate(void* apMemory);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountNTSImplCore_dtor(void* apThis);

void* Scaleform_RefCountBaseNTS_scalar_deleting_dtor_GlyphRaster(void* apThis, unsigned int auiFlags)
{
	Scaleform_RefCountNTSImplCore_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_RefCountBaseNTS_scalar_deleting_dtor_GlyphRaster

// @f4 0x142433340
namespace ns_Scaleform_RefCountBaseStatImpl_scalar_deleting_dtor_RefCountNTSImpl_75 {
class MemoryHeap
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Unknown04();
	virtual void Unknown05();
	virtual void Unknown06();
	virtual void Unknown07();
	virtual void Unknown08();
	virtual void Unknown09();
	virtual void Unknown10();
	virtual void Unknown11();
	virtual void Deallocate(void* apMemory);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountNTSImplCore_dtor(void* apThis);

void* Scaleform_RefCountBaseStatImpl_scalar_deleting_dtor_RefCountNTSImpl_75(void* apThis, unsigned int auiFlags)
{
	Scaleform_RefCountNTSImplCore_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_RefCountBaseStatImpl_scalar_deleting_dtor_RefCountNTSImpl_75

// @f4 0x142433380
namespace ns_Scaleform_Render_ShapeDataPacked_scalar_deleting_dtor_ArrayLH_POD {
extern "C" void Scaleform_ArrayDataBase_dtor_Render_StrokeStyleType(void* self);
extern "C" void Scaleform_ArrayDataBase_dtor_Render_FillStyleType(void* self);
extern "C" void Scaleform_RefCountImplCore_dtor(void* self);
extern "C" void* Scaleform_Memory_pGlobalHeap;

struct Cls {
    uint8_t unk00[0x30];
    uint64_t unk30;
    uint8_t unk38[0x10];
    uint64_t unk48;
};

extern "C" Cls* Scaleform_Render_ShapeDataPacked_scalar_deleting_dtor_ArrayLH_POD(Cls* self, uint32_t flags)
{
    Scaleform_ArrayDataBase_dtor_Render_StrokeStyleType(reinterpret_cast<uint8_t*>(self) + 0x48);
    Scaleform_ArrayDataBase_dtor_Render_FillStyleType(reinterpret_cast<uint8_t*>(self) + 0x30);
    Scaleform_RefCountImplCore_dtor(self);
    if (flags & 1) {
        void* obj = Scaleform_Memory_pGlobalHeap;
        void** vtable = *reinterpret_cast<void***>(obj);
        reinterpret_cast<void(*)(void*, void*)>(vtable[0xC])(obj, self);
    }
    return self;
}
}   // namespace ns_Scaleform_Render_ShapeDataPacked_scalar_deleting_dtor_ArrayLH_POD

// @f4 0x1424333d0
namespace ns_Scaleform_Render_CacheBase_scalar_deleting_dtor {
void operator_delete_BGSAIWorldLocation(void *object);

extern void *Scaleform_Render_CacheBase_vftable;

struct CacheBase {
    void *vftable;   // 00
};

// Releases the object when the delete flag is set.
CacheBase *Scaleform_Render_CacheBase_scalar_deleting_dtor(CacheBase *object, unsigned char flags)
{
    object->vftable = &Scaleform_Render_CacheBase_vftable;
    if (flags & 1)
        operator_delete_BGSAIWorldLocation(object);
    return object;
}
}   // namespace ns_Scaleform_Render_CacheBase_scalar_deleting_dtor

// @f4 0x142433400
extern void* Scaleform_Render_GlyphEvictNotifier_vftable[];
void FreeDefaultAlignedAllocation(void* apMemory);

void** Scaleform_Render_GlyphCache_EvictNotifier_scalar_deleting_dtor(void** apThis, unsigned int auiFlags)
{
	*apThis = Scaleform_Render_GlyphEvictNotifier_vftable;
	if (auiFlags & 1)
		FreeDefaultAlignedAllocation(apThis);
	return apThis;
}

// @f4 0x142433430
namespace ns_Scaleform_Render_FontCacheHandleManager_scalar_deleting_dtor {
extern "C" void* Scaleform_Render_FontCacheHandleManager_vftable;
extern "C" void Scaleform_Render_FontCacheHandleManager_DestroyAllFonts(void* self);
extern "C" void Scaleform_Lock_dtor(void* self);
extern "C" void Scaleform_RefCountImplCore_dtor(void* self);
extern "C" void* Scaleform_Memory_pGlobalHeap;

struct FontCacheHandleManager {
    void* vtable;
    uint64_t unk08;
    uint8_t unk10[0x10];
};

extern "C" FontCacheHandleManager* Scaleform_Render_FontCacheHandleManager_scalar_deleting_dtor(FontCacheHandleManager* self, uint32_t flags)
{
    self->vtable = &Scaleform_Render_FontCacheHandleManager_vftable;
    Scaleform_Render_FontCacheHandleManager_DestroyAllFonts(self);
    Scaleform_Lock_dtor(reinterpret_cast<uint8_t*>(self) + 0x10);
    Scaleform_RefCountImplCore_dtor(self);
    if (flags & 1) {
        void* mgr = Scaleform_Memory_pGlobalHeap;
        void** vtbl = *reinterpret_cast<void***>(mgr);
        typedef void (*FreeFn)(void*, void*);
        FreeFn fn = reinterpret_cast<FreeFn>(vtbl[0x60 / 8]);
        fn(mgr, self);
    }
    return self;
}
}   // namespace ns_Scaleform_Render_FontCacheHandleManager_scalar_deleting_dtor

// @f4 0x142433490
namespace ns_Scaleform_Render_GlyphCache_scalar_deleting_dtor {
class MemoryHeap
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Unknown04();
	virtual void Unknown05();
	virtual void Unknown06();
	virtual void Unknown07();
	virtual void Unknown08();
	virtual void Unknown09();
	virtual void Unknown10();
	virtual void Unknown11();
	virtual void Deallocate(void* apMemory);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_Render_GlyphCache_dtor(void* apThis);

void* Scaleform_Render_GlyphCache_scalar_deleting_dtor(void* apThis, unsigned int auiFlags)
{
	Scaleform_Render_GlyphCache_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_Render_GlyphCache_scalar_deleting_dtor

// @f4 0x1424334d0
extern void* Scaleform_Render_GlyphCacheConfig_vftable[];
void FreeDefaultAlignedAllocation(void* apMemory);

void** Scaleform_Render_GlyphCacheConfig_scalar_deleting_dtor(void** apThis, unsigned int auiFlags)
{
	*apThis = Scaleform_Render_GlyphCacheConfig_vftable;
	if (auiFlags & 1)
		FreeDefaultAlignedAllocation(apThis);
	return apThis;
}

// @f4 0x142433500
extern void* Scaleform_Render_GlyphEvictNotifier_vftable[];
void FreeDefaultAlignedAllocation(void* apMemory);

void** Scaleform_Render_GlyphEvictNotifier_scalar_deleting_dtor(void** apThis, unsigned int auiFlags)
{
	*apThis = Scaleform_Render_GlyphEvictNotifier_vftable;
	if (auiFlags & 1)
		FreeDefaultAlignedAllocation(apThis);
	return apThis;
}

// @f4 0x142433530
namespace ns_Scaleform_Render_GlyphRaster_scalar_deleting_dtor {
extern "C" void* Scaleform_Memory_pGlobalHeap;
extern "C" void Scaleform_RefCountNTSImplCore_dtor(void* self);

struct GlyphRaster {
    void* vtable;
    uint64_t unk08;
    void* unk10;
};

extern "C" GlyphRaster* Scaleform_Render_GlyphRaster_scalar_deleting_dtor(GlyphRaster* self, uint32_t flags)
{
    void* mgr = Scaleform_Memory_pGlobalHeap;
    void** vt = *reinterpret_cast<void***>(mgr);
    typedef void (*Fn60)(void*, void*);
    reinterpret_cast<Fn60>(vt[0xc])(mgr, self->unk10);
    Scaleform_RefCountNTSImplCore_dtor(self);
    if (flags & 1) {
        void* mgr2 = Scaleform_Memory_pGlobalHeap;
        void** vt2 = *reinterpret_cast<void***>(mgr2);
        reinterpret_cast<Fn60>(vt2[0xc])(mgr2, self);
    }
    return self;
}
}   // namespace ns_Scaleform_Render_GlyphRaster_scalar_deleting_dtor

// @f4 0x142433580
namespace ns_Scaleform_Render_GlyphShape_scalar_deleting_dtor {
// The engine-wide block allocator interface.
class MemoryHeap {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Free(void* memory);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

struct GlyphShape {
    uint8_t unk00[0x30];
    uint8_t children[0x18];
    uint8_t links[0x18];
    void* Data_Data_Data;
};

void Scaleform_ArrayDataBase_dtor_Render_StrokeStyleType(void* links);
void Scaleform_ArrayDataBase_dtor_Render_FillStyleType(void* children);
void Scaleform_RefCountImplCore_dtor(GlyphShape* node);

// The node's deleting destructor: frees its buffer, destroys its members and base, and frees the node when asked.
GlyphShape* Scaleform_Render_GlyphShape_scalar_deleting_dtor(GlyphShape* node, uint32_t flags) {
    Scaleform_Memory_pGlobalHeap->Free(node->Data_Data_Data);
    Scaleform_ArrayDataBase_dtor_Render_StrokeStyleType(node->links);
    Scaleform_ArrayDataBase_dtor_Render_FillStyleType(node->children);
    Scaleform_RefCountImplCore_dtor(node);
    if (flags & 1) {
        Scaleform_Memory_pGlobalHeap->Free(node);
    }
    return node;
}
}   // namespace ns_Scaleform_Render_GlyphShape_scalar_deleting_dtor

// @f4 0x1424335e0
namespace ns_Scaleform_Render_GlyphTextureImage_scalar_deleting_dtor {
class MemoryHeap
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Unknown04();
	virtual void Unknown05();
	virtual void Unknown06();
	virtual void Unknown07();
	virtual void Unknown08();
	virtual void Unknown09();
	virtual void Unknown10();
	virtual void Unknown11();
	virtual void Deallocate(void* apMemory);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_Render_Image_dtor(void* apThis);

void* Scaleform_Render_GlyphTextureImage_scalar_deleting_dtor(void* apThis, unsigned int auiFlags)
{
	Scaleform_Render_Image_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_Render_GlyphTextureImage_scalar_deleting_dtor

// @f4 0x142433620
extern void* Scaleform_Render_TessBase_vftable[];
void FreeDefaultAlignedAllocation(void* apMemory);

void** Scaleform_Render_StrokeScaler_scalar_deleting_dtor(void** apThis, unsigned int auiFlags)
{
	*apThis = Scaleform_Render_TessBase_vftable;
	if (auiFlags & 1)
		FreeDefaultAlignedAllocation(apThis);
	return apThis;
}

// @f4 0x142433650
namespace ns_Scaleform_Render_VectorGlyphShape_scalar_deleting_dtor {
class MemoryHeap
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Unknown04();
	virtual void Unknown05();
	virtual void Unknown06();
	virtual void Unknown07();
	virtual void Unknown08();
	virtual void Unknown09();
	virtual void Unknown10();
	virtual void Unknown11();
	virtual void Deallocate(void* apMemory);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_Render_VectorGlyphShape_dtor(void* apThis);

void* Scaleform_Render_VectorGlyphShape_scalar_deleting_dtor(void* apThis, unsigned int auiFlags)
{
	Scaleform_Render_VectorGlyphShape_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_Render_VectorGlyphShape_scalar_deleting_dtor

// @f4 0x142433690  Scaleform/render/Render_Stroker.h:277
class Scaleform_Render_StrokeScaler_AddVertex_Child
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();    virtual void SetSize(float x, float y); // 0x20
};

// Reasoned: stores the size (0x18) and passes it, scaled (0x10), to the child (0x08).
struct Scaleform_Render_StrokeScaler_AddVertex_Object
{
    void Scaleform_Render_StrokeScaler_AddVertex(float x, float y);

    uint64_t             unk00;
    Scaleform_Render_StrokeScaler_AddVertex_Child* child;  // 0x08
    float                scaleX; // 0x10
    float                scaleY; // 0x14
    float                x;      // 0x18
    float                y;      // 0x1c
};

void Scaleform_Render_StrokeScaler_AddVertex_Object::Scaleform_Render_StrokeScaler_AddVertex(float newX, float newY)
{
    x = newX;
    y = newY;
    child->SetSize(newX * scaleX, newY * scaleY);
}

// @f4 0x1424336c0  Scaleform/render/Render_GlyphCache.h:208
namespace ns_Scaleform_Render_TextureUpdatePacker_Allocate {
struct TextureUpdatePacker {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
};

extern "C" bool Scaleform_Render_TextureUpdatePacker_Allocate(TextureUpdatePacker* self, uint32_t w, uint32_t h, uint32_t* x, uint32_t* y)
{
    uint32_t ecx = self->unk08;
    if (ecx + w <= self->unk00) {
        uint32_t r10d = self->unk0c + h;
        if (r10d <= self->unk04) {
            *x = ecx;
            *y = self->unk0c;
            self->unk08 += w;
            if (h > self->unk10) {
                self->unk10 = h;
            }
            return true;
        }
    }
    self->unk0c += self->unk10;
    uint32_t eax = self->unk0c;
    if (eax + h <= self->unk04) {
        *x = 0;
        *y = self->unk0c;
        self->unk08 = w;
        self->unk10 = h;
        return true;
    }
    return false;
}
}   // namespace ns_Scaleform_Render_TextureUpdatePacker_Allocate

// @f4 0x1424337c0  Scaleform/render/Render_GlyphCache.h:258
namespace ns_Scaleform_Render_GlyphCache_EvictNotifier_ApplyInUseList {
class PinnedArrayAllocator;
void Scaleform_Render_GlyphCache_ApplyInUseList(PinnedArrayAllocator* allocator);

class EvictNotifier
{
public:
    void Scaleform_Render_GlyphCache_EvictNotifier_ApplyInUseList();

private:
    const void* vtable;
    PinnedArrayAllocator* allocator;
};

void EvictNotifier::Scaleform_Render_GlyphCache_EvictNotifier_ApplyInUseList()
{
    Scaleform_Render_GlyphCache_ApplyInUseList(allocator);
}
}   // namespace ns_Scaleform_Render_GlyphCache_EvictNotifier_ApplyInUseList

// @f4 0x1424337d0  Scaleform/render/Render_GlyphCache.cpp:792
namespace ns_Scaleform_Render_GlyphCache_ApplyInUseList {
// src: Scaleform GFx 4.3.28, Src/Render/Render_GlyphCache.cpp, GlyphCache::ApplyInUseList (line 791)
// src: Scaleform GFx 4.3.28, Src/Kernel/SF_List.h (ListNode, List), Src/Render/Render_TextMeshProvider.h (flags)
// src: PC_PDB_2019 0x1424337d0
namespace Scaleform {

typedef size_t UPInt;

template <class T>
class ListNode
{
public:
    union {
        T*    pPrev;
        void* pVoidPrev;
    };
    union {
        T*    pNext;
        void* pVoidNext;
    };
    void InsertNodeBefore(T* p)
    {
        p->pNext          = pNext->pPrev; // this
        p->pPrev          = pPrev;
        pPrev->pNext      = p;
        pPrev             = p;
    }
};

template <class T, class B = T>
class List
{
public:
    typedef T ValueType;
    List()
    {
        Root.pNext = Root.pPrev = (ValueType*)&Root;
    }
    void Clear()
    {
        Root.pNext = Root.pPrev = (ValueType*)&Root;
    }
    ValueType* GetFirst() { return (ValueType*)Root.pNext; }
    bool IsNull(const ValueType* p) const { return p == (const T*)(const B*)&Root; }
    void PushBack(ValueType* p)
    {
        p->pPrev          =  Root.pPrev;
        p->pNext          = (ValueType*)&Root;
        Root.pPrev->pNext =  p;
        Root.pPrev        =  p;
    }

    ListNode<B> Root;
};

namespace Render {

class MeshProvider
{
public:
    virtual ~MeshProvider();
};

class TextMeshProvider : public MeshProvider, public ListNode<TextMeshProvider>
{
public:
    enum BatchFlags
    {
        BF_InUseList = 0x0002,
        BF_InPinList = 0x0004
    };

    void SetInUseList(bool f) { if (f) Flags |= BF_InUseList; else Flags &= ~BF_InUseList; }
    void SetInPinList(bool f) { if (f) Flags |= BF_InPinList; else Flags &= ~BF_InPinList; }
    bool IsInUseList() const  { return (Flags & (BF_InUseList | BF_InPinList)) == BF_InUseList; }
    bool IsInUse() const;
    void PinSlots();

    unsigned char pad18[8];
    unsigned      Flags;
};

class GlyphCache
{
public:
    void ApplyInUseList();

    unsigned char                         pad00[0x1240];
    List<TextMeshProvider>                TextInUse;
    List<TextMeshProvider>                TextInPin;
};

void GlyphCache::ApplyInUseList()
{
    TextMeshProvider* tm = TextInUse.GetFirst();
    while (!TextInUse.IsNull(tm))
    {
        TextMeshProvider* next = tm->pNext;
        tm->SetInUseList(false);
        tm->PinSlots();
        TextInPin.PushBack(tm);
        tm->SetInPinList(true);
        tm = next;
    }
    TextInUse.Clear();
}

}
}
}   // namespace ns_Scaleform_Render_GlyphCache_ApplyInUseList

// @f4 0x142433890  Scaleform/kernel/sf_hash.h:414
namespace ns_Scaleform_HashSetBase_CheckExpand_VectorGlyphShape {
struct Data
{
    uint64_t count;
    uint64_t capacity;
};

struct Container
{
    Data* data;
};

void Scaleform_HashSetBase_setRawCapacity_VectorGlyphShape(Container* object, void* context, uint64_t size);

void Scaleform_HashSetBase_CheckExpand_VectorGlyphShape(Container* object, void* pmemAddr)
{
    Data* data = object->data;
    if (data == NULL)
    {
        Scaleform_HashSetBase_setRawCapacity_VectorGlyphShape(object, pmemAddr, 8);
        return;
    }
    uint64_t capacity = data->capacity;
    uint64_t count = data->count;
    if (count * 5 <= capacity * 4 + 4)
        return;
    Scaleform_HashSetBase_setRawCapacity_VectorGlyphShape(object, pmemAddr, capacity * 2 + 2);
}
}   // namespace ns_Scaleform_HashSetBase_CheckExpand_VectorGlyphShape

// @f4 0x1424339b0  Scaleform/kernel/sf_hash.h:236
namespace ns_Scaleform_HashSetBase_Clear_VectorGlyphShape {
class MeshProvider_RCImpl
{
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
};

struct Object
{
    uint64_t unk00;
    uint64_t unk08;
    MeshProvider_RCImpl unk10;
};

struct Slot
{
    int64_t key;
    uint64_t unk08;
    Object* obj;
};

struct Table
{
    uint64_t unk00;
    uint64_t lastIndex;
    Slot slots[1];
};

class MemoryManager
{
public:
    virtual void unk00();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void unk48();
    virtual void unk50();
    virtual void Realloc();
    virtual void Free(void* block);
};


extern HandleManager* Scaleform_Memory_pGlobalHeap;

void Scaleform_HashSetBase_Clear_VectorGlyphShape(Table** self)
{
    Table* table = *self;
    if (table)
    {
        uint64_t last = table->lastIndex;
        for (uint64_t index = 0; index <= last; ++index)
        {
            Slot& slot = (*self)->slots[index];
            if (slot.key != -2)
            {
                Object* obj = slot.obj;
                if (obj)
                    obj->unk10.unk10();
                slot.key = -2;
            }
        }
        ((MemoryManager*)Scaleform_Memory_pGlobalHeap)->Free(*self);
        *self = 0;
    }
}
}   // namespace ns_Scaleform_HashSetBase_Clear_VectorGlyphShape

// @f4 0x142433a40  Scaleform/kernel/sf_hash.h:166
namespace ns_Scaleform_HashsetCachedEntry_Clear_VectorGlyphShape {

struct VectorGlyphShape
{
    uint8_t unknown000[0x10];
    VirtualObject virtualObject;
};

struct ObjectHolder
{
    VirtualObject* object;
    uint8_t unknown008[0x8];
    VectorGlyphShape* child;
};

void Scaleform_HashsetCachedEntry_Clear_VectorGlyphShape(ObjectHolder* holder)
{
    VectorGlyphShape* child = holder->child;
    if (child != NULL)
        child->virtualObject.unknown010();
    holder->object = (VirtualObject*)-2;
}
}   // namespace ns_Scaleform_HashsetCachedEntry_Clear_VectorGlyphShape

// @f4 0x142433ac0  Scaleform/kernel/SF_RefCount.h:521
extern "C" {
    void Scaleform_RefCountImpl_Release(void* param);
}

void Scaleform_Ptr_Scaleform_Render_FontCacheHandleManager_Clear(void** param) {
    void* sub_ptr = *param;
    if (sub_ptr != nullptr) {
        Scaleform_RefCountImpl_Release(sub_ptr);
    }
    *param = nullptr;
}

// @f4 0x142433af0  Scaleform/render/Render_Stroker.h:273
// Does nothing (an empty override or callback).
void Scaleform_Render_StrokeScaler_Clear()
{
}

// @f4 0x142433b00  Scaleform/render/Render_GlyphCache.h:201
// src: REASONED initializes the selected object fields to their observed default values.
void InitializeFields8And10(uint8_t* fields) {
    *reinterpret_cast<uint64_t*>(fields + 8) = 0;
    *reinterpret_cast<uint32_t*>(fields + 16) = 0;
}

// @f4 0x142433b10  Scaleform/kernel/sf_arraypaged.h:155
namespace ns_Scaleform_ArrayPagedBase_ClearAndRelease_GlyphCache {
// The heap the engine allocates from.  src: reasoned name (the global heap the
// allocation helpers in this build share); its Free entry sits at vtable 0x60.
class IMemoryHeap {
public:
    virtual void* Allocate(size_t size, uint32_t alignment);
    virtual void* Reallocate(void* memory, size_t size, uint32_t alignment);
    virtual size_t GetSize();
    virtual size_t GetFreeSize();
    virtual size_t GetLargestFreeBlock();
    virtual size_t GetTotalFreeSize();
    virtual void SetFull();
    virtual void ClearFull();
    virtual const char* GetName();
    virtual void SetName(const char* name);
    virtual void* GetHandle();
    virtual void* GetParent();
    virtual void Free(void* memory);
};

extern IMemoryHeap* Scaleform_Memory_pGlobalHeap;

struct HeapPointerBlock {
    void* link00;
    void* link08;
    size_t count;
    void* link18;
    void** items;
};

void Scaleform_ArrayPagedBase_ClearAndRelease_GlyphCache(HeapPointerBlock* self)
{
    if (self->count != 0) {
        void** item = self->items + self->count - 1;
        for (; self->count != 0; --item) {
            --self->count;
            Scaleform_Memory_pGlobalHeap->Free(*item);
        }
        --self->count;
        Scaleform_Memory_pGlobalHeap->Free(self->items);
    }
    self->link18 = 0;
    self->count = 0;
    self->link08 = 0;
    self->items = 0;
}
}   // namespace ns_Scaleform_ArrayPagedBase_ClearAndRelease_GlyphCache

// @f4 0x142433ba0  Scaleform/render/Render_GlyphCache.cpp:300
namespace ns_Scaleform_Render_GlyphCache_ClearCache {
extern "C" void Scaleform_Render_GlyphCache_UnpinAllSlots(void* self);
extern "C" void Scaleform_Render_GlyphQueue_Clear(void* self);
extern "C" void Scaleform_HashSetBase_Clear_VectorGlyphShape(void* self);

struct GlyphCache {
    uint8_t unk00[0x11d4];
    uint32_t unk11d4;
    uint32_t unk11d8;
    uint32_t unk11dc;
    uint8_t unk11e0[0x10];
    uint32_t unk11f0;
    uint32_t unk11f4;
    uint8_t unk11f8[0x20];
    uint32_t unk1218;
    uint32_t unk121c;
    uint8_t unk1220[0x50];
    void* unk1270;
    void* unk1278;
    uint8_t unk1280[0x8];
};

extern "C" void Scaleform_Render_GlyphCache_ClearCache(GlyphCache* self)
{
    Scaleform_Render_GlyphCache_UnpinAllSlots(reinterpret_cast<uint8_t*>(self) - 0x18);
    Scaleform_Render_GlyphQueue_Clear(reinterpret_cast<uint8_t*>(self) + 0x1080);
    self->unk11d4 = 0;
    self->unk11d8 = 0;
    self->unk11dc = 0;
    self->unk11f0 = 0;
    self->unk11f4 = 0;
    self->unk1218 = 0;
    self->unk121c = 0;
    void* rcx = reinterpret_cast<uint8_t*>(self) + 0x1270;
    void* rax = nullptr;
    if (rcx != nullptr) {
        rax = reinterpret_cast<uint8_t*>(rcx) - 0x28;
    }
    *reinterpret_cast<void**>(rcx) = rax;
    *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rcx) + 8) = rax;
    Scaleform_HashSetBase_Clear_VectorGlyphShape(reinterpret_cast<uint8_t*>(self) + 0x1280);
}
}   // namespace ns_Scaleform_Render_GlyphCache_ClearCache

// @f4 0x142433c20  Scaleform/render/Render_Stroker.h:282
// Does nothing (an empty override or callback).
void Scaleform_Render_StrokeScaler_ClosePath()
{
}

// @f4 0x142433c30  Scaleform/kernel/sf_allocator.h:270
// Pair of same-shaped records this copy moves between.
struct WordRecord {
    uint32_t value;  // 0x00
};

void Scaleform_ConstructorPOD_float_Construct(WordRecord* target, const WordRecord* source)
{
    target->value = source->value;
}

// @f4 0x142433c40  Scaleform/kernel/sf_allocator.h:270
struct DataBlock7
{
    uint32_t field00;
    uint32_t field04;
    uint32_t field08;
    uint32_t field0c;
    uint32_t field10;
    uint32_t field14;
    uint32_t field18;
};

extern "C" void Scaleform_ConstructorPOD_Construct_Render(DataBlock7* dest, DataBlock7* src)
{
    dest->field00 = src->field00;
    dest->field04 = src->field04;
    dest->field08 = src->field08;
    dest->field0c = src->field0c;
    dest->field10 = src->field10;
    dest->field14 = src->field14;
    dest->field18 = src->field18;
}

// @f4 0x142433c70  Scaleform/kernel/sf_allocator.h:281
// Does nothing (an empty override or callback).
void Scaleform_ConstructorPOD_float_ConstructArray()
{
}

// @f4 0x142433c80  Scaleform/kernel/sf_allocator.h:281
// Does nothing (an empty override or callback).
void Scaleform_ConstructorPOD_ConstructArray_Render()
{
}

// @f4 0x142433c90  Scaleform/render/Render_GlyphCache.cpp:1259
struct PixelCopyRegion { unsigned char* data; unsigned int pitch; unsigned int x; unsigned int y; };
// src: reasoned name; copies bytes into a pitched region at a relative pixel offset.
void CopyPitchedRegionBytes(PixelCopyRegion* region, unsigned int x, unsigned int y,
    unsigned int count, const void* source)
{
    unsigned __int64 offset = (region->y + y) * region->pitch;
    offset += region->x;
    offset += x;
    memcpy(region->data + offset, source, count);
}

// @f4 0x142433cc0  Scaleform/render/Render_GlyphCache.cpp:1284
struct Scaleform_Render_ImgBlurWrapperY_CopySpanTo_Struct {
    uint8_t* unk00;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
};

extern "C" void Scaleform_Render_ImgBlurWrapperY_CopySpanTo(Scaleform_Render_ImgBlurWrapperY_CopySpanTo_Struct* self, uint32_t x, uint32_t y, uint32_t count, uint8_t* src)
{
    uint32_t a = self->unk10 + x;
    uint32_t b = self->unk0c;
    uint32_t c = a * self->unk08;
    uint64_t offset = (uint64_t)c + b + y;
    uint8_t* dst = self->unk00 + offset;
    do {
        *dst = *src;
        src++;
        dst += self->unk08;
    } while (--count);
}

// @f4 0x142433d00  Scaleform/render/Render_GlyphCache.cpp:58
namespace ns_Scaleform_Render_GlyphTextureImage_Create {
// Scaleform::Render::GlyphTextureImage vftable
extern const void* const Scaleform_Render_GlyphTextureImage_vftable[];

namespace Scaleform
{
    typedef unsigned __int64 UPInt;

    class MemoryHeap
    {
    public:
        virtual void vf00();
        virtual void vf08();
        virtual void vf10();
        virtual void vf18();
        virtual void vf20();
        virtual void vf28();
        virtual void vf30();
        virtual void vf38();
        virtual void vf40();
        virtual void vf48();
        virtual void* Alloc(UPInt size, unsigned flags);
    };

    class RefCountImplCore
    {
    public:
        RefCountImplCore() : RefCount(1) {}
        virtual ~RefCountImplCore();

        volatile int RefCount;
    };

    template <class T>
    class AtomicValueBase
    {
    public:
        AtomicValueBase() {}
        AtomicValueBase(T v) : Value(v) {}

        volatile T Value;
    };

    template <class C>
    class AtomicPtr : public AtomicValueBase<C*>
    {
    public:
        AtomicPtr() : AtomicValueBase<C*>(0) {}
    };

    struct ArrayDefaultPolicy
    {
        ArrayDefaultPolicy() : Capacity(0) {}

        UPInt Capacity;
    };

    template <class T, int SID>
    struct AllocatorLH
    {
    };

    template <class T, class Allocator, class SizePolicy>
    struct ArrayData
    {
        ArrayData() : Data(0), Size(0) {}

        void Resize(UPInt newSize);

        T* Data;
        UPInt Size;
        SizePolicy Policy;
    };

    template <class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
    class ArrayLH
    {
    public:
        void Resize(UPInt newSize) { Data.Resize(newSize); }
        T& operator[](UPInt index) { return Data.Data[index]; }

        ArrayData<T, AllocatorLH<T, SID>, SizePolicy> Data;
    };

    class StringLH
    {
    public:
        StringLH();

        void* pData;
    };

    namespace Render
    {
        class Texture;
        template <class T>
        class Matrix2x4;

        class ImageUpdateSync
        {
        public:
            virtual ~ImageUpdateSync();
        };

        enum ImageFormat
        {
            Image_None,
            Image_A8 = 9
        };

        template <class T>
        class Size
        {
        public:
            Size() {}
            Size(const Size& sz) { SetSize(sz.Width, sz.Height); }
            void SetSize(T w, T h) { Width = w; Height = h; }

            T Width, Height;
        };

        class ImageBase : public RefCountImplCore
        {
        public:
            virtual void AddRef();
            virtual void Release();
        };

        class Texture;

        class Image : public ImageBase
        {
        public:
            Image(ImageUpdateSync* sync = 0) : pUpdateSync(sync), pInverseMatrix(0) {}
            virtual ~Image();

        protected:
            void initTexture_NoAddRef(Texture* ptexture);

        public:

            AtomicPtr<Texture> pTexture;
            ImageUpdateSync* pUpdateSync;
            Matrix2x4<float>* pInverseMatrix;
        };

        struct TextureFormat
        {
            struct Mapping;
        };

        class TextureManager
        {
        public:
            virtual ~TextureManager();
            virtual Texture* CreateTexture(ImageFormat format, unsigned mipLevels, const Size<unsigned long>& size, unsigned use, ImageBase* pimage, TextureFormat::Mapping* pmapping = 0);
        };

        class GlyphCache;

        class TextureImage : public Image
        {
        public:
            TextureImage(ImageFormat format, const Size<unsigned long>& size, unsigned use, ImageUpdateSync* sync = 0)
                : Image(sync), Format(format), ISize(size), Use(use) {}
            virtual ~TextureImage();

            ImageFormat Format;
            Size<unsigned long> ISize;
            unsigned Use;
        };

        // The game's GlyphTextureImage vftable (Scaleform_Render_GlyphTextureImage_vftable) has no symbol-map name,
        // so the ctor stores it by hand.
        class __declspec(novtable) GlyphTextureImage : public TextureImage
        {
        public:
            GlyphTextureImage(GlyphCache* cache, unsigned textureId, const Size<unsigned long>& size, unsigned use)
                : TextureImage(Image_A8, size, use), pCache(cache), TextureId(textureId)
            {
                *reinterpret_cast<const void* const**>(this) = Scaleform_Render_GlyphTextureImage_vftable;
            }

            void* operator new(UPInt size, MemoryHeap* heap) { return heap->Alloc(size, 0); }
            void operator delete(void* p, MemoryHeap* heap);

            static GlyphTextureImage* Create(MemoryHeap* heap, TextureManager* texMan, GlyphCache* cache, unsigned textureId, const Size<unsigned long>& size, unsigned use);

            GlyphCache* pCache;
            unsigned TextureId;
        };

        // src: PC_PDB_2019 0x142433d00
        GlyphTextureImage* GlyphTextureImage::Create(MemoryHeap* heap, TextureManager* texMan, GlyphCache* cache, unsigned textureId, const Size<unsigned long>& size, unsigned use)
        {
            GlyphTextureImage* pimage = new (heap) GlyphTextureImage(cache, textureId, size, use);
            Texture* ptexture = texMan->CreateTexture(Image_A8, 1, size, use, pimage, 0);
            if (!ptexture)
            {
                pimage->Release();
                return 0;
            }
            pimage->initTexture_NoAddRef(ptexture);
            return pimage;
        }    }
}
}   // namespace ns_Scaleform_Render_GlyphTextureImage_Create

// @f4 0x142434940  Scaleform/render/Render_GlyphCache.cpp:273
namespace ns_Scaleform_Render_GlyphCache_Destroy {
namespace Scaleform {

template <class T, int N> struct AllocatorLH {};

struct RefCountVImpl_Base
{
    virtual ~RefCountVImpl_Base();
    int RefCount;
};

void Scaleform_RefCountImpl_Release(void* obj);      // RefCountVImpl::Release

template <class T>
class Ptr
{
public:
    Ptr& operator=(int)
    {
        T* old = pObject;
        if (old)
            Scaleform_RefCountImpl_Release(old);
        pObject = 0;
        return *this;
    }
    T* operator->() const { return pObject; }
    operator T*() const { return pObject; }
    T* pObject;
};

template <class T>
struct ListNode
{
    T* pPrev;
    T* pNext;
};

template <class T>
class List
{
public:
    void Clear() { Root.pNext = Root.pPrev = static_cast<T*>(&Root); }
    ListNode<T> Root;
};

namespace Render {

struct VectorGlyphShapeFields : public RefCountVImpl_Base
{
    char pad[0x28 - 0x10];
};

struct VectorGlyphShape : public VectorGlyphShapeFields, public ListNode<VectorGlyphShape>
{
    struct PtrHashFunctor {};
};

}

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase
{
public:
    void Clear();
    void* pTable;
};

template <class C, class HashF>
class HashsetCachedEntry {};

namespace Render {

class FontCacheHandleManager : public RefCountVImpl_Base
{
public:
    void DestroyAllFonts();
};

struct RQCacheInterface
{
    void* pad0;
    void* pOwner;
};

struct GlyphQueue
{
    void Clear();
    char data[0x148];
};

struct GlyphTextureMapper
{
    bool bValid;
    char pad01[0x7b];
    uint32_t Value;
};

struct TextureUpdatePacker
{
    char pad00[8];
    uint32_t CurX;                          // 0x08
    uint32_t CurY;                          // 0x0c
    uint32_t Count;                         // 0x10
};

struct PagedArray
{
    char pad00[8];
    void* pPages;                           // 0x08
    char pad10[0x28 - 0x10];
};

struct UnsafeArray
{
    char pad00[8];
    void* pData;                            // 0x08
    char pad10[0x18 - 0x10];
};

class GlyphCache
{
public:
    void Destroy();
    void UnpinAllSlots();

    char pad00[0x80];
    uint32_t MaxNumTextures;                // 0x80
    char pad84[0x98 - 0x84];
    GlyphTextureMapper Textures[32];        // 0x98
    GlyphQueue Queue;                       // 0x1098
    uint32_t Method;                        // 0x11e0
    TextureUpdatePacker UpdatePacker;       // 0x11e4
    char pad11f8[0x1200 - 0x11f8];
    PagedArray GlyphsToUpdate;              // 0x1200
    UnsafeArray RectsToUpdate;              // 0x1228
    char pad1240[0x1270 - 0x1240];
    Ptr<FontCacheHandleManager> pFontHandleManager;     // 0x1270
    RQCacheInterface* pRQCaches;            // 0x1278
    char pad1280[0x1288 - 0x1280];
    List<VectorGlyphShape> VectorGlyphShapeList;        // 0x1288
    HashSetBase<Ptr<VectorGlyphShape>, VectorGlyphShape::PtrHashFunctor, VectorGlyphShape::PtrHashFunctor,
                AllocatorLH<Ptr<VectorGlyphShape>, 2>,
                HashsetCachedEntry<Ptr<VectorGlyphShape>, VectorGlyphShape::PtrHashFunctor> > VectorGlyphCache;  // 0x1298
};

// src: PC_PDB_2019 0x142434940
void GlyphCache::Destroy()
{
    UnpinAllSlots();
    Queue.Clear();
    for (unsigned int i = 0; i < MaxNumTextures; ++i)
    {
        Textures[i].bValid = false;
        Textures[i].Value = 0;
    }
    UpdatePacker.CurX = 0;
    UpdatePacker.CurY = 0;
    UpdatePacker.Count = 0;
    GlyphsToUpdate.pPages = 0;
    RectsToUpdate.pData = 0;
    VectorGlyphShapeList.Clear();
    VectorGlyphCache.Clear();
    if (pFontHandleManager)
    {
        pFontHandleManager->DestroyAllFonts();
        pFontHandleManager = 0;
    }
    if (pRQCaches)
    {
        pRQCaches->pOwner = 0;
        pRQCaches = 0;
    }
}

} }
}   // namespace ns_Scaleform_Render_GlyphCache_Destroy

// @f4 0x142434ab0  Scaleform/render/Render_GlyphCache.h:257
extern void Scaleform_Render_TextMeshProvider_OnEvictSlots(void* value);

void Scaleform_Render_GlyphCache_EvictNotifier_Evict(void*, void* value)
{
    Scaleform_Render_TextMeshProvider_OnEvictSlots(value);
}

// @f4 0x142434ac0  Scaleform/render/Render_GlyphCache.cpp:784
extern void Scaleform_Render_TextMeshProvider_OnEvictSlots(void* value);

void Scaleform_Render_GlyphCache_EvictText(void*, void* value)
{
    Scaleform_Render_TextMeshProvider_OnEvictSlots(value);
}

// @f4 0x142434ad0  Scaleform/render/Render_GlyphCache.h:172
uint32_t Scaleform_Render_GlyphScanlineFilter_Filter(uint64_t self, uint64_t src, uint64_t dst)
{
    const uint8_t value1 = *reinterpret_cast<const uint8_t*>(src + 0x2);
    const uint8_t value2 = *reinterpret_cast<const uint8_t*>((static_cast<uint64_t>(static_cast<uint32_t>(value1)) + self) + 0x200);
    *reinterpret_cast<uint8_t*>(dst) = (*reinterpret_cast<const uint8_t*>(dst) + static_cast<uint8_t>(static_cast<uint32_t>(value2)));
    const uint8_t value4 = *reinterpret_cast<const uint8_t*>((static_cast<uint64_t>(static_cast<uint32_t>(value1)) + self) + 0x100);
    *reinterpret_cast<uint8_t*>(dst + 0x1) = (*reinterpret_cast<const uint8_t*>(dst + 0x1) + static_cast<uint8_t>(static_cast<uint32_t>(value4)));
    const uint8_t value6 = *reinterpret_cast<const uint8_t*>((static_cast<uint64_t>(static_cast<uint32_t>(value1)) + self));
    *reinterpret_cast<uint8_t*>(dst + 0x2) = (*reinterpret_cast<const uint8_t*>(dst + 0x2) + static_cast<uint8_t>(static_cast<uint32_t>(value6)));
    const uint8_t value8 = *reinterpret_cast<const uint8_t*>((static_cast<uint64_t>(static_cast<uint32_t>(value1)) + self) + 0x100);
    *reinterpret_cast<uint8_t*>(dst + 0x3) = (*reinterpret_cast<const uint8_t*>(dst + 0x3) + static_cast<uint8_t>(static_cast<uint32_t>(value8)));
    const uint8_t value10 = *reinterpret_cast<const uint8_t*>((static_cast<uint64_t>(static_cast<uint32_t>(value1)) + self) + 0x200);
    *reinterpret_cast<uint8_t*>(dst + 0x4) = (*reinterpret_cast<const uint8_t*>(dst + 0x4) + static_cast<uint8_t>(static_cast<uint32_t>(value10)));
    return static_cast<uint32_t>(value10);
}

// @f4 0x142434b10  Scaleform/render/Render_Stroker.h:286
// Does nothing (an empty override or callback).
void Scaleform_Render_StrokeScaler_FinalizePath()
{
}

// @f4 0x142434b20  Scaleform/render/Render_GlyphCache.cpp:732
namespace ns_Scaleform_Render_GlyphCache_FindGlyph {
struct GlyphCache;

struct GlyphQueue
{
	char data[0x8];
};

struct GlyphCache
{
	char pad00[0x1098];
	GlyphQueue k1098;
    unsigned __int64 FindGlyph(unsigned __int64 auiArg1, unsigned __int64 auiArg2);
};

unsigned __int64 Scaleform_Render_GlyphQueue_FindGlyph(void*, unsigned __int64);
unsigned __int64 Scaleform_Render_GlyphQueue_CreateNotifier(void*, unsigned __int64, unsigned __int64);
void Scaleform_Render_TextMeshProvider_AddNotifier(unsigned __int64, unsigned __int64);

unsigned __int64 GlyphCache::FindGlyph(unsigned __int64 tm, unsigned __int64 gp)
{
	unsigned __int64 glyph = Scaleform_Render_GlyphQueue_FindGlyph(&k1098, gp);
	if (glyph)
	{
	unsigned __int64 createNotifier = Scaleform_Render_GlyphQueue_CreateNotifier(&k1098, glyph, tm);
	Scaleform_Render_TextMeshProvider_AddNotifier(tm, createNotifier);
	}
	return glyph;
}
}   // namespace ns_Scaleform_Render_GlyphCache_FindGlyph

// @f4 0x142434ba0  Scaleform/kernel/sf_hash.h:172
namespace ns_Scaleform_HashsetCachedEntry_Free_VectorGlyphShape {

struct VectorGlyphShape
{
    uint8_t unknown000[0x10];
    VirtualObject virtualObject;
};

struct ObjectHolder
{
    VirtualObject* object;
    uint8_t unknown008[0x8];
    VectorGlyphShape* child;
};

void Scaleform_HashsetCachedEntry_Free_VectorGlyphShape(ObjectHolder* holder)
{
    VectorGlyphShape* child = holder->child;
    if (child != NULL)
        child->virtualObject.unknown010();
    holder->object = (VirtualObject*)-2;
}
}   // namespace ns_Scaleform_HashsetCachedEntry_Free_VectorGlyphShape

// @f4 0x142434c40  Scaleform/render/Render_GlyphCache.cpp:1604
namespace ns_Scaleform_Render_GlyphCache_GetCachedFontSize {
// src: PC_PDB_2019 0x142434c40
// Scaleform::Render::GlyphCache::GetCachedFontSize: snaps a screen font size to a cached raster size (quarter steps
// for optimized-readability glyphs, the size ramp otherwise) unless an exact fit is asked for, then clamps sizes a
// little over the largest slot down to the slot.

extern const unsigned int FontSizeRamp_1[];  // the font size ramp

namespace Scaleform
{
namespace Render
{
struct GlyphParam
{
    enum
    {
        OptRead = 1
    };

    bool IsOptRead() const { return (Flags & OptRead) != 0; }

    void* pFont;
    unsigned short GlyphIndex;
    unsigned short FontSize;
    unsigned short Flags;
    unsigned short BlurX;
    unsigned short BlurY;
    unsigned short BlurStrength;
};

struct GlyphCacheParams
{
    char pad00[0x1c];
    float MaxRasterScale;
    char pad20[0x18];
};

class GlyphCache
{
public:
    float GetCachedFontSize(const GlyphParam& gp, float screenSize, bool exactFit) const;

    char pad000[0x20];
    GlyphCacheParams Param;
    char pad058[0x84 - 0x58];
    unsigned int MaxSlotHeight;
    unsigned int SlotPadding;
    char pad08c[0x12b0 - 0x8c];
    unsigned char SizeIndex[256];
};

float GlyphCache::GetCachedFontSize(const GlyphParam& gp, float screenSize, bool exactFit) const
{
    if (!exactFit)
    {
        if (!gp.IsOptRead())
        {
            unsigned int size = unsigned(floorf(screenSize));
            size += (size + 3) / 4;
            screenSize = float((size > 255) ? 255 : FontSizeRamp_1[SizeIndex[size]]);
        }
        else
        {
            screenSize = floorf(screenSize * 4.0f + 0.5f) * 0.25f;
        }
    }
    float maxSize = float(MaxSlotHeight - 2 * SlotPadding);
    if (maxSize * Param.MaxRasterScale >= screenSize)
    {
        if (maxSize >= screenSize)
            return screenSize;
        screenSize = maxSize;
    }
    return screenSize;
}
}
}
}   // namespace ns_Scaleform_Render_GlyphCache_GetCachedFontSize

// @f4 0x142434d00  Scaleform/render/Render_GlyphCache.cpp:1631
namespace ns_Scaleform_Render_GlyphCache_GetCachedShadowSize {
extern unsigned int FontSizeRamp_1[256];

namespace Scaleform {
namespace Render {

class GlyphRaster {
    char reserved[0x38];
public:
    unsigned int HintedSize; // +0x38
};

class GlyphCache {
    char reserved0[0x84];
public:
    unsigned int MaxSlotHeight; // +0x84
    unsigned int SlotPadding;   // +0x88
private:
    char reserved1[0x12b0 - 0x8c];
public:
    unsigned char FontSizeMap[256]; // +0x12b0

    float GetCachedShadowSize(float screenSize, const GlyphRaster* ras) const;
};

} // namespace Render
} // namespace Scaleform

// src: PC_PDB_2019 0x142434d00
float Scaleform::Render::GlyphCache::GetCachedShadowSize(float screenSize, const Scaleform::Render::GlyphRaster* ras) const
{
    if (ras)
        return float(ras->HintedSize);

    unsigned int index = (unsigned int)floorf(screenSize);
    unsigned int shadowSize = 255u;
    if (index <= 255u)
        shadowSize = FontSizeRamp_1[FontSizeMap[index]];

    unsigned int maxSize = MaxSlotHeight - 2u * SlotPadding;
    float fshadow = float(shadowSize);
    float fmax = float(maxSize);
    return (fmax >= fshadow) ? fshadow : fmax;
}
}   // namespace ns_Scaleform_Render_GlyphCache_GetCachedShadowSize

// @f4 0x142434db0  Scaleform/render/Render_GlyphCache.cpp:475
namespace ns_Scaleform_Render_GlyphCache_GetFill {
struct Element
{
    void* unk00;
    uint8_t unk08[0x78];
};

struct GlyphCache
{
    uint8_t unk00[0x108];
    Element items[35];
    uint8_t unk1288[0x18];
    void* unk12a0;
    void* unk12a8;
    void* GetFill(int selector, uint32_t index);
};

void* GlyphCache::GetFill(int type, uint32_t textureId)
{
    switch (type)
    {
    case Scaleform::Render::TextLayer_Background: return unk12a0;
    case Scaleform::Render::TextLayer_Selection: return unk12a0;
    case Scaleform::Render::TextLayer_Shadow: return items[textureId].unk00;
    case Scaleform::Render::TextLayer_ShadowText: return items[textureId].unk00;
    case Scaleform::Render::TextLayer_RasterText: return items[textureId].unk00;
    case Scaleform::Render::TextLayer_PackedText: return 0;
    case Scaleform::Render::TextLayer_PackedDFAText: return 0;
    case Scaleform::Render::TextLayer_Images: return 0;
    case Scaleform::Render::TextLayer_Shapes: return unk12a0;
    case Scaleform::Render::TextLayer_Underline: return unk12a0;
    case Scaleform::Render::TextLayer_Cursor: return unk12a0;
    case Scaleform::Render::TextLayer_Mask: return unk12a8;
    case Scaleform::Render::TextLayer_Shapes_Masked: return unk12a0;
    case Scaleform::Render::TextLayer_Underline_Masked: return unk12a0;
    default: return 0;
    }
}
}   // namespace ns_Scaleform_Render_GlyphCache_GetFill

// @f4 0x142434e30  Scaleform/render/Render_GlyphCache.h:127
namespace ns_Scaleform_Render_GlyphTextureMapper_GetFill {
struct GlyphTextureMapper {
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
    void* unk70;
    void* GetFill();
};

void* GlyphTextureMapper::GetFill() {
    return unk70;
}
}   // namespace ns_Scaleform_Render_GlyphTextureMapper_GetFill

// @f4 0x142434e40  Scaleform/render/render_shapedatapacked.h:443
namespace ns_Scaleform_Render_ShapeDataPacked_GetFillStyle_ArrayLH_POD {
// The two helpers operate on the handle stored in a Slot.  They are bound
// by address in the shared symbol map.
void Scaleform_RefCountImpl_AddRef(void* handle);
void Scaleform_RefCountImpl_Release(void* handle);

// A slot: a 4-byte id followed by an 8-byte handle (16 bytes overall).
struct FillStyleType {
    uint32_t Color;
    void* pFill;
};

// Container with its slot array pointer at offset 0x30.
struct SlotContainer {
    char reserved[0x30];
    FillStyleType* slots;
};

// Scaleform_Render_ShapeDataPacked_GetFillStyle_ArrayLH_POD: copy the 1-based slot `index` of `self` into `out`,
// transferring ownership of the handle.
void Scaleform_Render_ShapeDataPacked_GetFillStyle_ArrayLH_POD(SlotContainer* self, uint32_t idx, FillStyleType* p) {
    FillStyleType* src = &self->slots[idx - 1];
    p->Color = src->Color;
    if (src->pFill)
        Scaleform_RefCountImpl_AddRef(src->pFill);
    if (p->pFill)
        Scaleform_RefCountImpl_Release(p->pFill);
    p->pFill = src->pFill;
}
}   // namespace ns_Scaleform_Render_ShapeDataPacked_GetFillStyle_ArrayLH_POD

// @f4 0x142434e90  Scaleform/render/render_shapedatapacked.h:432
namespace ns_Scaleform_Render_ShapeDataPacked_GetFillStyleCount_ArrayLH_POD {
struct Object
{
    uint8_t unk00[0x38];
    uint32_t value; // 0x38
};

// Returns the 32-bit field at offset 0x38.
uint32_t Scaleform_Render_ShapeDataPacked_GetFillStyleCount_ArrayLH_POD(const Object* object)
{
    return object->value;
}
}   // namespace ns_Scaleform_Render_ShapeDataPacked_GetFillStyleCount_ArrayLH_POD

// @f4 0x142434ea0  Scaleform/kernel/sf_list.h:145
namespace ns_Scaleform_List_GetFirst_VectorGlyphShape {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* Scaleform_List_GetFirst_VectorGlyphShape(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_Scaleform_List_GetFirst_VectorGlyphShape

// @f4 0x142434eb0  Scaleform/kernel/sf_list.h:145
namespace ns_Scaleform_List_GetFirst_TextMeshProvider {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* Scaleform_List_GetFirst_TextMeshProvider(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_Scaleform_List_GetFirst_TextMeshProvider

// @f4 0x142434ec0  Scaleform/render/render_glyphparam.h:114
extern "C" float real_3d800000;

float Scaleform_Render_GlyphParam_GetFontSize(uint8_t* obj)
{
    struct Target {
        uint8_t unk00[0xA];
        uint16_t val;
    };
    Target* target = (Target*)obj;
    float factor = real_3d800000;
    float fval = (float)target->val;
    return fval * factor;
}

// @f4 0x142434ee0  Scaleform/render/Render_Rasterizer.h:81
namespace ns_Scaleform_Render_Rasterizer_GetGamma1 {
// Scaleform::Render::Rasterizer::GetGamma1 // src: PDB 1.10.155
// Returns the rasterizer's Gamma1 correction factor, stored at offset 0x34.
struct Rasterizer {
    unsigned char pad00[0x34]; // fields before Gamma1 are unused here
    float Gamma1;              // src: PDB 1.10.155
    float GetGamma1();
};

float Rasterizer::GetGamma1()
{
    return Gamma1;
}
}   // namespace ns_Scaleform_Render_Rasterizer_GetGamma1

// @f4 0x142434ef0  Scaleform/render/Render_Rasterizer.h:84
namespace ns_Scaleform_Render_Rasterizer_GetGamma2 {
struct Rasterizer {
    char m_pad[0x38];
    float m_value;
    float GetGamma2();
};

float Rasterizer::GetGamma2() { return m_value; }
}   // namespace ns_Scaleform_Render_Rasterizer_GetGamma2

// @f4 0x142434f00  Scaleform/render/Render_TextMeshProvider.h:94
struct HashKey
{
    uint64_t value;
    uint16_t unk08;
    uint8_t unk0a;
    uint8_t unk0b;
    uint16_t unk0c;
    uint16_t unk0e;
};

uint64_t Scaleform_Render_VectorGlyphKey_GetHashValue(const HashKey* key)
{
    uint64_t value = key->value;
    uint64_t hash = key->unk0b;
    hash ^= key->unk0e;
    hash ^= key->unk0c;
    hash ^= key->unk0a;
    hash ^= key->unk08;
    hash ^= value >> 6;
    hash ^= value;
    return hash;
}

// @f4 0x142434f40  Scaleform/render/Render_GlyphCache.cpp:1255
namespace ns_Scaleform_Render_ImgBlurWrapperX_GetHeight {
struct ImgBlurWrapperX
{
    int unk00;
    int unk04;
    int Pitch;
    int Sx;
    int Sy;
    int W;
    int H;
    int GetHeight() const;
};
int ImgBlurWrapperX::GetHeight() const
{
    return H;
}
}   // namespace ns_Scaleform_Render_ImgBlurWrapperX_GetHeight

// @f4 0x142434f50  Scaleform/render/Render_GlyphCache.cpp:1280
namespace ns_Scaleform_Render_ImgBlurWrapperY_GetHeight {
struct ImgBlurWrapperY
{
    int unk00;
    int unk04;
    int Pitch;
    int Sx;
    int Sy;
    int W;
    int GetHeight() const;
};
int ImgBlurWrapperY::GetHeight() const
{
    return W;
}
}   // namespace ns_Scaleform_Render_ImgBlurWrapperY_GetHeight

// @f4 0x142434f60  Scaleform/render/Render_Font.h:75
namespace ns_Scaleform_Render_GlyphShape_GetHintedSize {
struct GlyphShape
{
    int unk00;
    int unk04;
    int RefCount;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int Decoder_OneOverMultiplier;
    int unk24;
    int StartingPos;
    int Multiplier;
    int unk30;
    int unk34;
    int unk38;
    int unk3c;
    int unk40;
    int unk44;
    int unk48;
    int unk4c;
    int unk50;
    int unk54;
    int unk58;
    int unk5c;
    int unk60;
    int unk64;
    int unk68;
    int unk6c;
    int unk70;
    int unk74;
    int HintedSize;
    int GetHintedSize() const;
};
int GlyphShape::GetHintedSize() const
{
    return HintedSize;
}
}   // namespace ns_Scaleform_Render_GlyphShape_GetHintedSize

// @f4 0x142434f70  Scaleform/render/Render_GlyphCache.cpp:510
struct InputContainer
{
    uint8_t unk00[0xf8];
    uint64_t data_ptr;
};

extern "C" void* Scaleform_Render_GlyphCache_GetImage(InputContainer* self, uint32_t index)
{
    uint64_t base = static_cast<uint64_t>(index) << 7;
    InputContainer* target = reinterpret_cast<InputContainer*>(reinterpret_cast<uint8_t*>(self) + base);
    void* ptr = reinterpret_cast<void*>(target->data_ptr);

    if (ptr != nullptr)
    {
        return ptr;
    }

    return *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(target) + 0x100);
}

// @f4 0x142434fa0  Scaleform/render/Render_GlyphCache.cpp:213
// Reasoned: the object at 0x60, or the fallback at 0x68.
struct Scaleform_Render_GlyphTextureMapper_GetImage_Object
{
    void* Scaleform_Render_GlyphTextureMapper_GetImage() const;

    uint8_t unk00[0x60];
    void*   primary;  // 0x60
    void*   fallback; // 0x68
};

void* Scaleform_Render_GlyphTextureMapper_GetImage_Object::Scaleform_Render_GlyphTextureMapper_GetImage() const
{
    return primary ? primary : fallback;
}

// @f4 0x142434fb0  Scaleform/render/Render_Stroker.h:274
namespace ns_Scaleform_Render_StrokeScaler_GetLastX {
struct StrokeScaler {
    char m_pad[0x18];
    float LastX;
};

float Scaleform_Render_StrokeScaler_GetLastX(StrokeScaler* self) { return self->LastX; }
}   // namespace ns_Scaleform_Render_StrokeScaler_GetLastX

// @f4 0x142434fc0  Scaleform/render/Render_Stroker.h:275
namespace ns_Scaleform_Render_StrokeScaler_GetLastY {
struct StrokeScaler {
    char m_pad[0x1c];
    float LastY;
};

float Scaleform_Render_StrokeScaler_GetLastY(StrokeScaler* self) { return self->LastY; }
}   // namespace ns_Scaleform_Render_StrokeScaler_GetLastY

// @f4 0x142434fd0  Scaleform/render/Render_Font.h:349
namespace ns_Scaleform_Render_Font_GetLowerCaseTop {
// Scaleform_Render_Font_GetLowerCaseTop: 45 bytes.
// Lazy cached count getter: a signed short cached at offset 0x20
// starts out zero, in which case Scaleform_Render_Font_calcLowerUpperTop is called to fill it
// in. A zero or negative cache reads as zero; a positive cached
// value is returned as-is. Only the cached field is modelled; the
// shared headers do not define the enclosing class yet.

struct Font
{
    char reserved[0x20];
    short cachedValue;
    int GetLowerCaseTop();
};

void Scaleform_Render_Font_calcLowerUpperTop(Font* object);

int Font::GetLowerCaseTop()
{
    if (cachedValue == 0)
        Scaleform_Render_Font_calcLowerUpperTop(this);
    if (cachedValue <= 0)
        return 0;
    return cachedValue;
}
}   // namespace ns_Scaleform_Render_Font_GetLowerCaseTop

// @f4 0x142435010  Scaleform/render/Render_Stroker.h:293
// Does nothing (an empty override or callback).
void Scaleform_Render_StrokeScaler_GetMesh()
{
}

// @f4 0x142435020  Scaleform/render/Render_Stroker.h:290
// Returns zero.
int Scaleform_Render_StrokeScaler_GetMeshCount() { return 0; }

// @f4 0x142435030  Scaleform/render/Render_Stroker.h:292
// Returns zero.
int Scaleform_Render_StrokeScaler_GetMeshTriangleCount() { return 0; }

// @f4 0x142435040  Scaleform/render/Render_Stroker.h:291
// Stub that always reports zero.
int Scaleform_Render_StrokeScaler_GetMeshVertexCount()
{
    return 0;
}

// @f4 0x142435050  Scaleform/render/Render_Rasterizer.h:113
namespace ns_Scaleform_Render_Rasterizer_GetMinX {
struct Rasterizer {
    char m_pad[0x2a8];
    int m_value;
    int GetMinX();
};

int Rasterizer::GetMinX() { return m_value; }
}   // namespace ns_Scaleform_Render_Rasterizer_GetMinX

// @f4 0x142435060  Scaleform/render/Render_GlyphFitter.h:92
namespace ns_Scaleform_Render_GlyphFitter_GetNumContours {
struct GlyphFitter {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    void* unk40;
    void* GetNumContours();
};

void* GlyphFitter::GetNumContours() {
    return unk40;
}
}   // namespace ns_Scaleform_Render_GlyphFitter_GetNumContours

// @f4 0x142435070  Scaleform/render/Render_Rasterizer.h:117
struct Value_142435070;

struct Object_142435070
{
    Value_142435070* Scaleform_Render_Rasterizer_GetNumScanlines() const;

    uint8_t          unk000[0x288];
    Value_142435070* value; // 0x288
};

// Returns the value at 0x288.
Value_142435070* Object_142435070::Scaleform_Render_Rasterizer_GetNumScanlines() const
{
    return value;
}

// @f4 0x142435080  Scaleform/render/Render_GlyphCache.cpp:327
struct Scaleform_Render_GlyphCache_GetNumTextures_Slot
{
    uint8_t unk00[8];
    bool    used; // +0x08
    uint8_t unk09[0x77];
};

// Reasoned: the number of used slots.
struct Scaleform_Render_GlyphCache_GetNumTextures_Pool
{
    uint32_t Scaleform_Render_GlyphCache_GetNumTextures() const;

    uint8_t            unk00[0x80];
    uint32_t           count; // 0x80
    uint8_t            unk84[0xc];
    Scaleform_Render_GlyphCache_GetNumTextures_Slot slots[1]; // 0x90
};

uint32_t Scaleform_Render_GlyphCache_GetNumTextures_Pool::Scaleform_Render_GlyphCache_GetNumTextures() const
{
    uint32_t used = 0;
    for (uint32_t i = 0; i < count; ++i)
    {
        if (slots[i].used)
            ++used;
    }
    return used;
}

// @f4 0x1424350b0  Scaleform/render/Render_GlyphCache.h:294
namespace ns_Scaleform_Render_GlyphCache_GetParams {
struct GlyphCache {
    uint64_t unk00;
    uint8_t unk08;
};

void* Scaleform_Render_GlyphCache_GetParams(GlyphCache* self) {
    return &self->unk08;
}
}   // namespace ns_Scaleform_Render_GlyphCache_GetParams

// @f4 0x1424350c0  Scaleform/render/Render_GlyphCache.cpp:1256
struct Scaleform_Render_ImgBlurWrapperX_GetPixel_Context
{
    uint64_t unk00;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
};

extern "C" uint8_t Scaleform_Render_ImgBlurWrapperX_GetPixel(Scaleform_Render_ImgBlurWrapperX_GetPixel_Context* self, uint32_t edx, uint32_t r8d)
{
    uint32_t val10 = self->unk10;
    uint32_t val08 = self->unk08;
    uint32_t val0c = self->unk0c;
    uint64_t base = self->unk00;

    uint32_t eax = val10 + r8d;
    eax = (eax * val08) + val0c;
    eax = eax + edx;

    return static_cast<uint8_t>(*(uint8_t*)(static_cast<uintptr_t>(base) + eax));
}

// @f4 0x1424350e0  Scaleform/render/Render_GlyphCache.cpp:1281
// A window onto a grid of bytes stored row after row.
struct ByteGrid {
    uint8_t Scaleform_Render_ImgBlurWrapperY_GetPixel(uint32_t row, uint32_t column) const;

    uint8_t* cells;
    uint32_t rowSize;
    uint32_t firstColumn;
    uint32_t firstRow;
};

// Returns the byte at a row and column of the window.
uint8_t ByteGrid::Scaleform_Render_ImgBlurWrapperY_GetPixel(uint32_t row, uint32_t column) const
{
    return cells[(row + firstRow) * rowSize + firstColumn + column];
}

// @f4 0x142435100  Scaleform/kernel/SF_RefCount.h:530
struct Object_142435100
{
    uint64_t value; // 0x00
};

// Returns the 64-bit field at offset 0x0.
uint64_t Scaleform_Ptr_Scaleform_Render_GlyphTextureImage_GetPtr(const Object_142435100* object)
{
    return object->value;
}

// @f4 0x142435110  Scaleform/render/render_containers.h:220
namespace ns_Scaleform_Render_ArrayPaged_GetSize_ContourType {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* Scaleform_Render_ArrayPaged_GetSize_ContourType(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_Scaleform_Render_ArrayPaged_GetSize_ContourType

// @f4 0x142435120  Scaleform/kernel/sf_arraypaged.h:317
namespace ns_Scaleform_ArrayPagedBase_GetSize_GlyphCache {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* Scaleform_ArrayPagedBase_GetSize_GlyphCache(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_Scaleform_ArrayPagedBase_GetSize_GlyphCache

// @f4 0x142435130  Scaleform/render/render_containers.h:531
namespace ns_Scaleform_Render_ArrayUnsafe_short_GetSize {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* Scaleform_Render_ArrayUnsafe_short_GetSize(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_Scaleform_Render_ArrayUnsafe_short_GetSize

// @f4 0x142435140  Scaleform/render/render_containers.h:531
namespace ns_Scaleform_Render_ArrayUnsafe_Scaleform_Render_Rasterizer_SortedY_GetSize {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* Scaleform_Render_ArrayUnsafe_Scaleform_Render_Rasterizer_SortedY_GetSize(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_Scaleform_Render_ArrayUnsafe_Scaleform_Render_Rasterizer_SortedY_GetSize

// @f4 0x142435150  Scaleform/kernel/sf_hash.h:406
struct PointerChain {
    PointerChain* next;
};

PointerChain* Scaleform_HashSetBase_GetSize_Ptr(PointerChain* chain)
{
    if (chain->next == 0)
        return chain->next;
    return chain->next->next;
}

// @f4 0x142435160  Scaleform/render/render_shapedatapacked.h:457
struct Record_142435160
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
};
int Scaleform_Render_ShapeDataPacked_GetStartingPos_ArrayLH_POD(const Record_142435160* record)
{
    return record->unk28;
}

// @f4 0x142435170  Scaleform/render/render_glyphparam.h:118
extern "C" float real_40200000;
extern "C" float real_3f800000;

struct Obj_142435170 {
    uint8_t unk00[0xc];
    uint8_t flags;
};

extern "C" float Scaleform_Render_GlyphParam_GetStretch(Obj_142435170* self)
{
    if (self->flags & 0x4) {
        return real_40200000;
    }
    return real_3f800000;
}

// @f4 0x142435190  Scaleform/render/render_shapedatapacked.h:449
struct Scaleform_Render_ShapeDataPacked_GetStrokeStyle_Entry
{
    uint8_t data[0x28];
};

void Scaleform_Render_StrokeStyleType_operator_assign(void* target, Scaleform_Render_ShapeDataPacked_GetStrokeStyle_Entry* entry);

// Reasoned: hands entry i (1-based; 40-byte entries at 0x48) to the target.
struct Scaleform_Render_ShapeDataPacked_GetStrokeStyle_Table
{
    void Scaleform_Render_ShapeDataPacked_GetStrokeStyle(uint32_t number, void* target);

    uint8_t              unk00[0x48];
    Scaleform_Render_ShapeDataPacked_GetStrokeStyle_Entry* entries; // 0x48
};

void Scaleform_Render_ShapeDataPacked_GetStrokeStyle_Table::Scaleform_Render_ShapeDataPacked_GetStrokeStyle(uint32_t number, void* target)
{
    Scaleform_Render_StrokeStyleType_operator_assign(target, &entries[number - 1]);
}

// @f4 0x1424351b0  Scaleform/render/render_shapedatapacked.h:437
struct Record_1424351b0
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
    int unk34;
    int unk38;
    int unk3c;
    int unk40;
    int unk44;
    int unk48;
    int unk4c;
    int unk50;
};
int Scaleform_Render_ShapeDataPacked_GetStrokeStyleCount_ArrayLH_POD(const Record_1424351b0* record)
{
    return record->unk50;
}

// @f4 0x1424351c0  Scaleform/render/Render_GlyphCache.h:342
// An object with a 16-bit word at +0x40 whose top bit is a flag.
struct FlaggedWord_1424351c0
{
	void* unk00;
	void* unk08;
	void* unk10;
	void* unk18;
	void* unk20;
	void* unk28;
	void* unk30;
	void* unk38;
	unsigned short m_word;  // 40
};

// An object holding a pointer to such an object at +0x18.
struct FlaggedWordRef_1424351c0
{
	void* unk00;
	void* unk08;
	void* unk10;
	FlaggedWord_1424351c0* m_target;  // 18
};

// Returns the target's word without its top bit; the first argument is not read.
unsigned int Scaleform_Render_GlyphCache_GetTextureId(void* a_unused, const FlaggedWordRef_1424351c0& a_ref)
{
	return a_ref.m_target->m_word & ~0x8000;
}

// @f4 0x1424351d0  Scaleform/render/Render_Stroker.h:295
// Does nothing (an empty override or callback).
void Scaleform_Render_StrokeScaler_GetTrianglesI16()
{
}

// @f4 0x1424351e0  Scaleform/render/Render_GlyphFitter.h:90
namespace ns_Scaleform_Render_GlyphFitter_GetUnitsPerPixelY {
struct GlyphFitter {
    char m_pad_0x0[0x108];
    int m_value;
    int GetUnitsPerPixelY();
};

int GlyphFitter::GetUnitsPerPixelY() { return m_value; }
}   // namespace ns_Scaleform_Render_GlyphFitter_GetUnitsPerPixelY

// @f4 0x1424351f0  Scaleform/render/Render_Font.h:355
namespace ns_Scaleform_Render_Font_GetUpperCaseTop {
struct Font
{
    char pad00[0x22];
    short count;                // 0x22

    int Scaleform_Render_Font_GetUpperCaseTop();
};

void Scaleform_Render_Font_calcLowerUpperTop(Font* self);

int Font::Scaleform_Render_Font_GetUpperCaseTop()
{
    if (count == 0)
        Scaleform_Render_Font_calcLowerUpperTop(this);
    short value = count;
    if (value <= 0)
        return 0;
    return value;
}
}   // namespace ns_Scaleform_Render_Font_GetUpperCaseTop

// @f4 0x142435250  Scaleform/render/Render_Stroker.h:289
// Reports that no special handling is requested.
int Scaleform_Render_StrokeScaler_GetVertexCount()
{
    return 0;
}

// @f4 0x142435260  Scaleform/render/Render_Stroker.h:294
int Scaleform_Render_StrokeScaler_GetVertices()
{
    return 0;
}

// @f4 0x142435270  Scaleform/render/Render_GlyphCache.cpp:1254
struct Record_142435270
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
};
int Scaleform_Render_ImgBlurWrapperX_GetWidth(const Record_142435270* record)
{
    return record->unk14;
}

// @f4 0x142435280  Scaleform/render/Render_GlyphCache.cpp:1279
struct Object_142435280
{
    uint8_t unk00[0x18];
    uint32_t value; // 0x18
};

// Returns the 32-bit field at offset 0x18.
uint32_t Scaleform_Render_ImgBlurWrapperY_GetWidth(const Object_142435280* object)
{
    return object->value;
}

// @f4 0x142435290  Scaleform/render/Render_GlyphCache.cpp:1598
struct Obj_Scaleform_Render_GlyphCache_GlyphFits
{
    char pad0[0x3c];
    float scale;        // 0x3c
    char pad40[0x84 - 0x40];
    uint32_t count;     // 0x84

    bool Scaleform_Render_GlyphCache_GlyphFits(uint32_t value);
};

bool Obj_Scaleform_Render_GlyphCache_GlyphFits::Scaleform_Render_GlyphCache_GlyphFits(uint32_t value)
{
    return (float)value < (float)count * scale;
}

// @f4 0x1424352c0  Scaleform/render/Render_Font.h:307
struct Object_1424352c0
{
    uint32_t Scaleform_Render_Font_HasNativeHinting() const;

    uint8_t unk00[0x1C];
    uint32_t unkBits : 5; // 0x1C
    uint32_t flag : 1;    // bit 5
};

// Returns flag bit 5.
uint32_t Object_1424352c0::Scaleform_Render_Font_HasNativeHinting() const
{
    return flag;
}

// @f4 0x1424352d0  Scaleform/render/Render_GlyphCache.cpp:424
namespace ns_Scaleform_Render_GlyphCache_Initialize {
class HAL {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual uint64_t Invoke() = 0;
};
uint64_t Scaleform_Render_GlyphCache_initialize(uint64_t);

uint64_t Scaleform_Render_GlyphCache_Initialize(uint64_t self, uint64_t ren, uint64_t fillMan)
{
    *reinterpret_cast<uint64_t*>(self + 0x60) = ren;
    *reinterpret_cast<uint64_t*>(self + 0x68) = fillMan;
    const uint64_t callResult1 = reinterpret_cast<HAL*>(ren)->Invoke();
    if (static_cast<uint8_t>(callResult1) == 0) {
        return callResult1;
    }
    return Scaleform_Render_GlyphCache_initialize(self);
}
}   // namespace ns_Scaleform_Render_GlyphCache_Initialize

// @f4 0x142435350  Scaleform/render/render_shapedatapacked.h:426
struct Scaleform_Render_ShapeDataPacked_IsEmpty_Buffer
{
    uint64_t unk00;
    uint64_t size; // 0x08
};

// Reasoned: whether there is no buffer (0x10) or it holds no more than the position (0x28).
struct Scaleform_Render_ShapeDataPacked_IsEmpty_Reader
{
    bool Scaleform_Render_ShapeDataPacked_IsEmpty() const;

    uint8_t               unk00[0x10];
    Scaleform_Render_ShapeDataPacked_IsEmpty_Buffer* buffer; // 0x10
    uint8_t               unk18[0x10];
    uint32_t              position; // 0x28
};

bool Scaleform_Render_ShapeDataPacked_IsEmpty_Reader::Scaleform_Render_ShapeDataPacked_IsEmpty() const
{
    if (!buffer || buffer->size <= position)
        return true;
    return false;
}

// @f4 0x142435370  Scaleform/render/Render_Font.h:72
struct Object_142435370
{
    bool Scaleform_Render_GlyphShape_IsEmpty() const;

    uint8_t unk00[0x68];
    void* value; // 0x68
};

// Compares the field with zero.
bool Object_142435370::Scaleform_Render_GlyphShape_IsEmpty() const
{
    return value == NULL;
}

// @f4 0x142435380  Scaleform/render/Render_MeshKey.h:219
// Head of a doubly linked list of meshes.
struct ListLink
{
    ListLink* prev;
    ListLink* next;
};

// The meshes belonging to one glyph key set.
struct MeshKeySet
{
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    int unk10;
    int unk14;
    int unk18;
    int unk1C;
    int unk20;
    int unk24;
    ListLink meshes;
};

// True when no mesh is attached to the list.
bool Scaleform_Render_MeshKeySet_IsEmpty(MeshKeySet* keySet)
{
    ListLink* root = &keySet->meshes;
    return root->next == root;
}

// @f4 0x142435390  Scaleform/render/Render_MeshKey.h:233
// Scaleform intrusive list root: empty when it points at itself.
struct ListRoot_142435390
{
    bool IsEmpty() const { return pNext == this; }

    void* pPrev;    // 0x00
    void* pNext;    // 0x08
};

struct Data_142435390
{
    char pad00[0x28];
    ListRoot_142435390 items;       // 0x28
};

class Owner_142435390
{
public:
    bool Scaleform_Render_MeshKeySetHandle_IsEmpty() const;

    void* vtable;                   // 0x00
    Data_142435390* volatile data;  // 0x08: replaced by other threads
};

// True when there is no data or its item list is empty.
bool Owner_142435390::Scaleform_Render_MeshKeySetHandle_IsEmpty() const
{
    return !data || data->items.IsEmpty();
}

// @f4 0x1424353b0  Scaleform/render/Render_MeshKey.h:150
struct Scaleform_Render_MeshProvider_KeySupport_IsEmpty_Link
{
    Scaleform_Render_MeshProvider_KeySupport_IsEmpty_Link* prev; // 0x00
    Scaleform_Render_MeshProvider_KeySupport_IsEmpty_Link* next; // 0x08
    bool IsEmpty() const { return next == this; }
};

struct Scaleform_Render_MeshProvider_KeySupport_IsEmpty_Data
{
    uint8_t            unk00[0x28];
    Scaleform_Render_MeshProvider_KeySupport_IsEmpty_Link list; // 0x28
};

// Reasoned: whether there is no data (0x20) or its list is empty.
struct Scaleform_Render_MeshProvider_KeySupport_IsEmpty_Object
{
    bool Scaleform_Render_MeshProvider_KeySupport_IsEmpty() const;

    uint8_t             unk00[0x20];
    Scaleform_Render_MeshProvider_KeySupport_IsEmpty_Data* volatile data; // 0x20
};

bool Scaleform_Render_MeshProvider_KeySupport_IsEmpty_Object::Scaleform_Render_MeshProvider_KeySupport_IsEmpty() const
{
    return !data || data->list.IsEmpty();
}

// @f4 0x1424353d0  Scaleform/kernel/sf_hash.h:158
bool Scaleform_HashsetCachedEntry_IsEndOfChain_Ptr(const uint64_t* self)
{
    return *self == 0xffffffffffffffffULL;
}

// @f4 0x1424353e0  Scaleform/render/Render_TextMeshProvider.h:387
extern "C" {
    int32_t Scaleform_Render_TextMeshProvider_GetMeshUseStatus(void* param_rcx);
}

bool Scaleform_Render_TextMeshProvider_IsInUse(void* self)
{
    int32_t result = Scaleform_Render_TextMeshProvider_GetMeshUseStatus(self);

    return (result >= 4);
}

// @f4 0x142435480  Scaleform/render/Render_GlyphCache.cpp:2117
// A log message header: its level and flags.
struct Header_142435480
{
    uint32_t flags;
};

struct Log_142435480
{
    virtual void unk00();
    virtual void Write(const Header_142435480* header, const char* format, va_list args); // slot 1
};

struct Object_142435480
{
    void Scaleform_Render_GlyphCache_LogError(const char* format, ...);

    uint8_t     unk0000[0x1280];
    Log_142435480* log; // 0x1280
};

void Object_142435480::Scaleform_Render_GlyphCache_LogError(const char* format, ...)
{
    if (log)
    {
        va_list args;
        va_start(args, format);
        Header_142435480 header;
        header.flags = 0x33000;
        log->Write(&header, format, args);
    }
}

// @f4 0x1424354c0  Scaleform/render/Render_GlyphCache.cpp:2107
namespace ns_Scaleform_Render_GlyphCache_LogWarning {
// A log message header: its level and flags.
struct Header_1424354c0
{
    uint32_t flags;
};

struct Log
{
    virtual void unk00();
    virtual void Write(const Header_1424354c0* header, const char* format, va_list args); // slot 1
};

struct GlyphCache
{
    void Scaleform_Render_GlyphCache_LogWarning(const char* format, ...);

    uint8_t     unk0000[0x1280];
    Log* log; // 0x1280
};

void GlyphCache::Scaleform_Render_GlyphCache_LogWarning(const char* fmt, ...)
{
    if (log)
    {
        va_list args;
        va_start(args, fmt);
        Header_1424354c0 header;
        header.flags = 0x23000;
        log->Write(&header, fmt, args);
    }
}
}   // namespace ns_Scaleform_Render_GlyphCache_LogWarning

// @f4 0x142435500  Scaleform/render/Render_GlyphCache.cpp:126
struct Cls_142435500 {
    uint8_t unk00[0x4];
    uint32_t state;
    uint8_t unk08[0x18];
    void* ptr20;
    uint8_t unk28[0x8];
    void* result30;
    uint8_t unk38[0x28];
    void* obj60;
    void* obj68;
    uint8_t unk70[0x8];
    uint8_t flag78;
};

extern "C" void* Scaleform_Render_GlyphTextureMapper_Map(Cls_142435500* self)
{
    uint32_t state = self->state;
    if (state != 0) {
        if (state == 2) {
            if (self->flag78 == 0) {
                void* obj = self->obj60;
                void** vtable = *reinterpret_cast<void***>(obj);
                typedef bool (*Fn)(void*, void*, uint32_t, uint32_t);
                bool ok = reinterpret_cast<Fn>(vtable[0x88 / 8])(obj, &self->ptr20, 0, 0);
                if (!ok) {
                    return nullptr;
                }
                self->flag78 = 1;
            }
            return self->result30;
        }
        return nullptr;
    }
    if (self->flag78 == 0) {
        void* obj = self->obj68;
        void** vtable = *reinterpret_cast<void***>(obj);
        typedef bool (*Fn)(void*, void*, uint32_t, uint32_t);
        bool ok = reinterpret_cast<Fn>(vtable[0x88 / 8])(obj, &self->ptr20, 0, 1);
        if (!ok) {
            return nullptr;
        }
        self->flag78 = 1;
    }
    return self->result30;
}

// @f4 0x142435560  Scaleform/render/Render_GlyphCache.cpp:443
namespace ns_Scaleform_Render_GlyphCache_MergeCacheSlots {
struct GlyphCache;

struct GlyphCache
{
    uint8_t pad0[0x1098];
    unsigned char m1098; // +0x1098
    void MergeCacheSlots();
};

void Scaleform_Render_GlyphQueue_MergeEmptySlots(void*);

void GlyphCache::MergeCacheSlots()
{
    Scaleform_Render_GlyphQueue_MergeEmptySlots(&m1098);
}
}   // namespace ns_Scaleform_Render_GlyphCache_MergeCacheSlots

// @f4 0x142435570  Scaleform/render/Render_GlyphCache.cpp:436
namespace ns_Scaleform_Render_GlyphCache_OnBeginFrame {
namespace Scaleform
{
// Scaleform's smart pointer: tests through the "safe bool" member-pointer conversion.
template <class C>
class Ptr
{
public:
    typedef C* (Ptr<C>::*bool_type)() const;

    C* GetPtr() const { return pObject; }
    C* operator->() const { return pObject; }
    operator bool_type() const { return pObject ? &Ptr<C>::GetPtr : 0; }

protected:
    C* pObject;
};

namespace Render
{
class HAL
{
public:
    virtual void VirtualSlot00();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual bool IsInitialized() const;   // reasoned name: the cache is set up only once the renderer is ready
};

class FontCacheHandleManager
{
public:
    void ProcessKillList();
};

// src: PC_PDB_2019 (pRenderer at +0x60, pFontHandleManager at +0x1270)
class GlyphCache
{
public:
    void OnBeginFrame();

private:
    void initialize();

    // reasoned name: sets the cache up once the renderer is ready; true when it is set up
    bool EnsureInitialized()
    {
        if (!GetFontHandleManager())
        {
            HAL* pRenderer = GetRenderer();
            if (!pRenderer || !pRenderer->IsInitialized())
                return false;
            initialize();
        }
        return GetFontHandleManager() ? true : false;
    }
    HAL* GetRenderer() const { return *(HAL* const*)(this + 0x60); }
    const Ptr<FontCacheHandleManager>& GetFontHandleManager() const
    {
        return *(const Ptr<FontCacheHandleManager>*)(this + 0x1270);
    }
};

// src: PC_PDB_2019 0x142435570
void GlyphCache::OnBeginFrame()
{
    if (EnsureInitialized())
        GetFontHandleManager()->ProcessKillList();
}
}
}
}   // namespace ns_Scaleform_Render_GlyphCache_OnBeginFrame

// @f4 0x1424355c0  Scaleform/render/Render_GlyphCache.cpp:449
// Does nothing (an empty override or callback).
void Scaleform_Render_GlyphCache_OnEndFrame()
{
}

// @f4 0x1424355d0  Scaleform/render/Render_GlyphCache.cpp:322
namespace ns_Scaleform_Render_GlyphCache_PrintMemStats {
struct GlyphCache;

struct GlyphCache
{
    uint8_t pad0[0x1098];
    unsigned char m1098; // +0x1098
    void PrintMemStats();
};

void Scaleform_Render_GlyphQueue_PrintMemStats(void*);

void GlyphCache::PrintMemStats()
{
    Scaleform_Render_GlyphQueue_PrintMemStats(&m1098);
}
}   // namespace ns_Scaleform_Render_GlyphCache_PrintMemStats

// @f4 0x1424355e0  Scaleform/kernel/sf_arraypaged.h:181
namespace ns_Scaleform_ArrayPagedBase_PushBack_GlyphCache {
struct RecordEntry_1424355e0 {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
};

struct UpdateRect {
    RecordEntry_1424355e0 entries[64];
};

struct RecordBuffer_1424355e0 {
    uint64_t unk00;
    uint64_t count;
    uint64_t blockCapacity;
    uint64_t unk18;
    UpdateRect** blocks;
};

extern "C" void Scaleform_ArrayPagedBase_allocatePage_GlyphCache(RecordBuffer_1424355e0* buffer, uint64_t blockIndex);

void Scaleform_ArrayPagedBase_PushBack_GlyphCache(RecordBuffer_1424355e0* buffer, const RecordEntry_1424355e0* val)
{
    uint64_t blockIndex = buffer->count >> 6;
    if (blockIndex >= buffer->blockCapacity)
        Scaleform_ArrayPagedBase_allocatePage_GlyphCache(buffer, blockIndex);

    UpdateRect* block = buffer->blocks[blockIndex];
    RecordEntry_1424355e0* slot = &block->entries[buffer->count & 0x3f];
    *slot = *val;
    buffer->count++;
}
}   // namespace ns_Scaleform_ArrayPagedBase_PushBack_GlyphCache

// @f4 0x1424356a0  Scaleform/render/Render_GlyphCache.cpp:1726
namespace ns_Scaleform_Render_GlyphCache_RasterizeGlyph {
// src: Scaleform GFx 4.3.28, Src/Render/Render_GlyphCache.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x1424356a0
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
typedef short               SInt16;
typedef unsigned short      UInt16;
typedef unsigned long       UInt32;
}
namespace Scaleform {
struct AtomicOpsRawBase
{
};
struct AtomicOpsRaw_4ByteImpl : public AtomicOpsRawBase
{
};
struct AtomicOpsRaw_8ByteImpl : public AtomicOpsRawBase
{
};
template<class O>
struct AtomicOpsRaw_DefImpl : public O
{
};
template<int size>
struct AtomicOpsRaw : public AtomicOpsRawBase { };
template<class C>
class AtomicOps
{
    typedef AtomicOpsRaw<sizeof(C)>       Ops;
};
template<class T>
class AtomicValueBase
{
};
template<class T>
class AtomicInt : public AtomicValueBase<T>
{
};
}
namespace Scaleform {
enum StatBasicValues
{
    StatGroup_Default              = 0,
    StatGroup_Core                 = 16,
    Stat_Mem                       = StatGroup_Default + 1,
    Stat_Default_Mem               = Stat_Mem + 1,
    StatHeap_Start                 =  StatGroup_Core,
    Stat_MaxId         = 64 << 6,
    Stat_EntryCount    = 512,
    HeapId_Default     = 1
};
enum StatGroup
{
    StatGroup_Renderer             = 1 << 6,
    StatGroup_RenderGen            = 2 << 6,
    StatGroup_GFxFontCache         = 3 << 6,
    StatGroup_GFxMovieData         = 4 << 6,
    StatGroup_GFxMovieView         = 5 << 6,
    StatGroup_GFxRenderCache       = 6 << 6,
    StatGroup_GFxPlayer            = 7 << 6,
    StatGroup_GFxIME               = 8 << 6,
    StatGroup_GFxAmp               = 9 << 6,
    Stat_Image_Mem = Stat_Default_Mem + 1,
    Stat_String_Mem,
    Stat_Debug_Mem,
        Stat_DebugHUD_Mem,
        Stat_DebugTracker_Mem,
        Stat_StatBag_Mem,
};
}
namespace Scaleform {
template<class T>
struct ListNode
{
    union {
        T*    pPrev;
        void* pVoidPrev;
    };
    union {
        T*    pNext;
        void* pVoidNext;
    };
};
template<class T, class B = T> class List
{
private:
    ListNode<B> Root;
};
template<class T, class Accessor> class List2
{
public:
    typedef T ValueType;
private:
    ValueType Root;
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
};
}
namespace Scaleform {
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
template<int Stat>
class NewOverrideBase
{
};
}
namespace Scaleform {
template<int SID = Stat_Default_Mem>
class AllocatorBaseLH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseDH
{
};
template<class T>
class ConstructorPOD
{
};
template<class T>
class ConstructorMov
{
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH_POD : AllocatorBaseLH<SID>, ConstructorPOD<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
struct ArrayDefaultPolicy
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
    typedef T                                           ValueType;
    ValueType*  Data;
    UPInt       Size;
    SizePolicy  Policy;
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
    void Resize(UPInt newSize);
};
template<class ArrayData> class ArrayBase
{
public:
    typedef typename ArrayData::ValueType       ValueType;
    void    Resize(UPInt newSize)       { Data.Resize(newSize); }
    ValueType& operator [] (UPInt index)
    {
        return Data.Data[index];
    }
protected:
    ArrayData   Data;
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH_POD : public ArrayBase<ArrayData<T, AllocatorLH_POD<T, SID>, SizePolicy> >
{
};
}
namespace Scaleform {
template<class T>
class ConstructorPagedPOD : public ConstructorPOD<T>
{
};
template<class T, int SID> struct AllocatorPagedLH_POD : AllocatorBaseLH<SID>, ConstructorPagedPOD<T> {};
template<class T, int PageSh, int PtrPoolInc, class Allocator>
class ArrayPagedBase : public Allocator
{
private:
    UPInt Size;
    UPInt NumPages;
    UPInt MaxPages;
    T**   Pages;
};
template<class T, int PageSh=6, int PtrPoolInc=64, int SID=Stat_Default_Mem>
class ArrayPagedLH_POD :
    public ArrayPagedBase<T, PageSh, PtrPoolInc, AllocatorPagedLH_POD<T, SID> >
{
};
}
namespace Scaleform {
template<class T, class Allocator> class ArrayUnsafeBase
{
private:
    T*    Data;
    UPInt Size;
    UPInt Capacity;
};
template<class T, int SID=Stat_Default_Mem>
class ArrayUnsafeLH_POD :
    public ArrayUnsafeBase<T, AllocatorLH_POD<T, SID> >
{
};
}
namespace Scaleform {
class RefCountImplCore
{
protected:
    int    RefCount;
public:
     virtual ~RefCountImplCore();
};
class RefCountNTSImplCore
{
};
class RefCountImpl : public RefCountImplCore
{
};
class RefCountVImpl : public RefCountImplCore
{
};
class RefCountNTSImpl : public RefCountNTSImplCore
{
};
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
};
template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat>
{
};
template<class C, int Stat>
class RefCountBaseV : public RefCountBaseStatImpl<RefCountVImpl, Stat>
{
};
template<class C, int Stat>
class RefCountBaseNTS : public RefCountBaseStatImpl<RefCountNTSImpl, Stat>
{
};
template<class C>
class Ptr
{
protected:
    C   *pObject;
};
}
namespace Scaleform {
class Log : public RefCountBase<Log, Stat_Default_Mem>
{
};
}
namespace Scaleform { namespace Render {
template <class T>
class Size
{
};
template <class T>
class Point
{
public:
    T   x;
    T   y;
};
template <class T>
class RectData
{
};
template <class T>
class Rect : public RectData<T>
{
};
typedef Rect<float>  RectF;
template<>
class RectData<float>
{
public:
    __declspec(align(16)) float x1;
    float y1, x2, y2;
};
}}
namespace Scaleform { namespace Render {
class LinearHeap
{
    struct PageType
    {
    };
private:
    MemoryHeap*     pHeap;
    UPInt           Granularity;
    PageType*       pPagePool;
    PageType*       pLastPage;
    UPInt           MaxPages;
};
template<class T, unsigned PageSh, unsigned PtrPoolInc> class ArrayPaged
{
private:
    LinearHeap* pHeap;
    UPInt       Size;
    UPInt       NumPages;
    UPInt       MaxPages;
    T**         Pages;
};
template<class T> class ArrayUnsafe
{
public:
    UPInt GetSize() const
    {
        return Size;
    }
private:
    LinearHeap* pHeap;
    UPInt       Size;
    T*          Array;
};
}}
namespace Scaleform { namespace Render {
template <typename T>
class Matrix2x4Data
{
public:
    static const unsigned Rows = 2;
    T   M[Rows][4];
};
template <typename T>
class Matrix2x4 : public Matrix2x4Data<T>
{
};
typedef Matrix2x4<float> Matrix2F;
}}
namespace Scaleform {
enum GStatRenderer
{
    StatRender_Default = StatGroup_Renderer,
    StatRender_Mem,
        StatRender_MeshStaging_Mem,
        StatRender_RenderPipeline_Mem,
        StatRender_MeshCacheMgmt_Mem,
        StatRender_Context_Mem,
        StatRender_NodeData_Mem,
        StatRender_TreeCache_Mem,
        StatRender_TextureManager_Mem,
        StatRender_MatrixPool_Mem,
        StatRender_Text_Mem,
        StatRender_Font_Mem
};
}
namespace Scaleform { namespace Render {
class TextureManager;
class HAL;
}}
namespace Scaleform { namespace Render {
enum ImageTarget
{
    ImageTarget_Any       = 0,
    ImageTarget_X360      = 0x2000,
    ImageTarget_PS3       = 0x3000,
    ImageTarget_Wii       = 0x4000,
    ImageTarget_3DS       = 0x5000,
    ImageTarget_PSVita    = 0x6000,
    ImageTarget_WiiU      = 0x7000,
    ImageTarget_Adreno    = 0x8000,
    ImageTarget_DX11      = 0x9000,
    ImageTarget_Orbis     = 0xA000,
    ImageTarget_Mask      = 0xF000
};
enum ImageStorage
{
    ImageStorage_Linear   = 0,
    ImageStorage_Swizzle  = 0x10000,
    ImageStorage_Tile     = 0x20000,
    ImageStorage_Mask     = 0x30000
};
enum ImageFormat
{
    Image_None          = 0,
    Image_R8G8B8A8      = 1,
    Image_B8G8R8A8      = 2,
    Image_R8G8B8        = 3,
    Image_B8G8R8        = 4,
    Image_A8            = 9,
    Image_R4G4B4A4      = 20,
    Image_DXT1          = 50,
    Image_DXT3          = 51,
    Image_DXT5          = 52,
    Image_BC1           = Image_DXT1,
    Image_BC2           = Image_DXT3,
    Image_BC3           = Image_DXT5,
    Image_BC7,
    Image_PVRTC_RGB_4BPP,
    Image_PVRTC_RGBA_4BPP,
    Image_PVRTC_RGB_2BPP,
    Image_PVRTC_RGBA_2BPP,
    Image_ETC1_RGB_4BPP,
    Image_ETC1_RGBA_8BPP,
    Image_ETC2_RGB,
    Image_ETC2_RGBA,
    Image_ETC2_RGBA1,
    Image_ATCIC,
    Image_ATCICA,
    Image_ATCICI,
    Image_Compressed_Start = Image_DXT1,
    Image_Compressed_End   = Image_ATCICI,
    Image_P8            = 100,
    Image_VideoFormat_Start = 200,
    Image_Y8_U2_V2      = Image_VideoFormat_Start,
    Image_Y8_U2_V2_A8,
    Image_Y4_U2_V2,
    Image_VideoFormat_End = Image_Y4_U2_V2,
    ImageFormat_Mask    = 0xFFF,
    Image_Begin_HWSpecific     = 0x1000,
    Image_X360_R8G8B8A8        = ImageTarget_X360 | Image_R8G8B8A8 | ImageStorage_Tile,
    Image_X360_A8              = ImageTarget_X360 | Image_A8       | ImageStorage_Tile,
    Image_X360_DXT1            = ImageTarget_X360 | Image_DXT1     | ImageStorage_Tile,
    Image_X360_DXT3            = ImageTarget_X360 | Image_DXT3     | ImageStorage_Tile,
    Image_X360_DXT5            = ImageTarget_X360 | Image_DXT5     | ImageStorage_Tile,
    Image_PS3_R8G8B8A8_SZ      = ImageTarget_PS3 | Image_R8G8B8A8 | ImageStorage_Swizzle,
    Image_PS3_A8_SZ            = ImageTarget_PS3 | Image_A8       | ImageStorage_Swizzle,
    Image_PS3_A8R8G8B8         = ImageTarget_PS3 | Image_R8G8B8A8,
    Image_PS3_R8G8B8           = ImageTarget_PS3 | Image_R8G8B8,
    Image_PS3_A8               = ImageTarget_PS3 | Image_A8,
    Image_PS3_DXT1             = ImageTarget_PS3 | Image_DXT1,
    Image_PS3_DXT3             = ImageTarget_PS3 | Image_DXT3,
    Image_PS3_DXT5             = ImageTarget_PS3 | Image_DXT5,
    Image_Wii_R8G8B8A8         = ImageTarget_Wii | Image_R8G8B8A8 | ImageStorage_Tile,
    Image_Wii_A8               = ImageTarget_Wii | Image_A8       | ImageStorage_Tile,
    Image_Wii_DXT1             = ImageTarget_Wii | Image_DXT1,
    Image_3DS_R8G8B8A8         = ImageTarget_3DS | Image_R8G8B8A8       | ImageStorage_Swizzle,
    Image_3DS_R8G8B8           = ImageTarget_3DS | Image_B8G8R8         | ImageStorage_Swizzle,
    Image_3DS_A8               = ImageTarget_3DS | Image_A8             | ImageStorage_Swizzle,
    Image_3DS_ETC1             = ImageTarget_3DS | Image_ETC1_RGB_4BPP  | ImageStorage_Tile,
    Image_3DS_ETC1_RGBA        = ImageTarget_3DS | Image_ETC1_RGBA_8BPP | ImageStorage_Tile,
    Image_PSVita_DXT1             = ImageTarget_PSVita | Image_DXT1            | ImageStorage_Swizzle,
    Image_PSVita_DXT3             = ImageTarget_PSVita | Image_DXT3            | ImageStorage_Swizzle,
    Image_PSVita_DXT5             = ImageTarget_PSVita | Image_DXT5            | ImageStorage_Swizzle,
    Image_WiiU_DXT1               = ImageTarget_WiiU   | Image_DXT1            | ImageStorage_Swizzle,
    Image_WiiU_DXT3               = ImageTarget_WiiU   | Image_DXT3            | ImageStorage_Swizzle,
    Image_WiiU_DXT5               = ImageTarget_WiiU   | Image_DXT5            | ImageStorage_Swizzle,
    Image_Orbis_BC1             = ImageTarget_Orbis    | Image_BC1            | ImageStorage_Tile,
    Image_Orbis_BC2             = ImageTarget_Orbis    | Image_BC2            | ImageStorage_Tile,
    Image_Orbis_BC3             = ImageTarget_Orbis    | Image_BC3            | ImageStorage_Tile,
    Image_Orbis_BC7             = ImageTarget_Orbis    | Image_BC7            | ImageStorage_Tile,
    ImageFormat_Convertible = 0x100000,
    Image_Conv_R8G8B8A8     = Image_R8G8B8A8 | ImageFormat_Convertible,
    Image_Conv_B8G8R8A8     = Image_B8G8R8A8 | ImageFormat_Convertible,
    Image_Conv_A8           = Image_A8 | ImageFormat_Convertible,
};
struct ImagePlane
{
    UInt32      Width, Height;
    UPInt       Pitch;
    UPInt       DataSize;
    UByte*      pData;
};
class Palette
{
};
class ImageData
{
public:
    ImageFormat Format;
    unsigned    Use;
    UByte       Flags;
    ImagePlane* pPlanes;
    Ptr<Palette> pPalette;
private:
    ImagePlane  Plane0;
};
class Image;
class Texture : public RefCountBase<Texture, StatRender_TextureManager_Mem>, public ListNode<Texture>
{
public:
    struct UpdateDesc
    {
    };
};
class ImageBase : public RefCountBaseV<Image, Stat_Image_Mem>
{
};
class Image : public ImageBase
{
};
class RawImage : public Image
{
};
class TextureImage : public Image
{
};
}}
namespace Scaleform { namespace Render {
class FontCacheHandle;
struct GlyphParam
{
    FontCacheHandle*    pFont;
    UInt16              GlyphIndex;
    UInt16              FontSize;
    UInt16              Flags;
    UInt16              BlurX;
    UInt16              BlurY;
    enum FlagsType
    {
        OptRead    = 0x0001,
        AutoFit    = 0x0002,
        Stretch    = 0x0004,
        FauxBold   = 0x0008,
        FauxItalic = 0x0010,
        KnockOut   = 0x0020,
        HideObject = 0x0040,
        FineBlur   = 0x0080,
        BitmapFont = 0x0100,
        UseRaster  = 0x0200,
        ForceVector = 0x0400,
        OutlineMask= 0xF000
    };
    float    GetFontSize()     const { return float(FontSize) / 16.0f; }
    bool     IsAutoFit()       const { return (Flags & AutoFit) != 0; }
    float    GetStretch()      const { return (Flags & Stretch) ? 2.5f : 1.0f; }
};
struct TextFieldParam
{
    GlyphParam  TextParam;
    GlyphParam  ShadowParam;
    UInt32      ShadowColor;
};
}}
namespace Scaleform { namespace Render {
    template <typename T>
    class Matrix4x4;
    template <typename T>
    class Matrix3x4Data
    {
    };
}}
namespace Scaleform {
template<class C, class HashF>
class HashsetCachedEntry
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetBase
{
private:
    struct TableType
    {
    };
    TableType*  pTable;
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSet : public HashSetBase<C, HashF, AltHashF, Allocator, Entry>
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         int SID = Stat_Default_Mem,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetLH : public HashSet<C, HashF, AltHashF, AllocatorLH<C, SID>, Entry>
{
};
template<class C, class U, class HashF>
struct HashNode
{
    struct NodeHashF
    {
    };
    struct NodeAltHashF
    {
    };
};
template<class C, class HashF>
class HashsetCachedNodeEntry
{
};
template<class C, class U,
         class HashF = FixedSizeHash<C>,
         class Allocator = AllocatorGH<C>,
         class HashNode = Scaleform::HashNode<C,U,HashF>,
         class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF>,
         class Container =  HashSet<HashNode, typename HashNode::NodeHashF,
             typename HashNode::NodeAltHashF, Allocator,
             Entry> >
class Hash
{
public:
    Container   mHash;
};
template<class C, class U,
         class HashF = FixedSizeHash<C>,
         int SID = Stat_Default_Mem,
         class HashNode = Scaleform::HashNode<C,U,HashF>,
         class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF> >
class HashLH
    : public Hash<C, U, HashF, AllocatorLH<C, SID>, HashNode, Entry>
{
};
}
namespace Scaleform { namespace Render {
class PrimitiveFillManager;
}}
namespace Scaleform { namespace Render {
typedef float CoordType;
}}
namespace Scaleform { namespace Render {
namespace ContextImpl {
    class Context;
}
    using ContextImpl::Context;
}}
namespace Scaleform { namespace Render { namespace ContextImpl {
class Entry
{
};
class Context
{
};
}}}
namespace Scaleform { namespace Render {
class ShapeDataInterface : public RefCountBase<ShapeDataInterface, StatRender_TreeCache_Mem>
{
};
}}
namespace Scaleform {
template<class T, int PageSize, class Allocator> class ListAllocBase
{
private:
    struct PageType
    {
    };
    struct NodeType
    {
    };
private:
    PageType*   FirstPage;
    PageType*   LastPage;
    unsigned    NumElementsInPage;
    NodeType*   FirstEmptySlot;
    void*       pHeapOrPtr;
};
template<class T, int PageSize=127, int SID=Stat_Default_Mem>
class ListAllocLH_POD :
    public ListAllocBase<T, PageSize, AllocatorLH_POD<T, SID> >
{
};
}
namespace Scaleform { namespace Render {
class Fence
{
};
}}
namespace Scaleform { namespace Render {
class MeshProvider
{
};
class MeshProvider_RCImpl : public RefCountBase<MeshProvider_RCImpl, Stat_Default_Mem>,
    public MeshProvider
{
};
class PrimitiveFill : public RefCountBaseNTS<PrimitiveFill, StatRender_TreeCache_Mem>
{
};
class CacheBase
{
public:
    virtual ~CacheBase() ;
};
class RQCacheInterface
{
};
}}
namespace Scaleform { namespace Render {
class GlyphCache;
class Font : public RefCountBase<Font, StatRender_Font_Mem>
{
    friend class FontCacheHandleManager;
public:
    inline UInt16 GetLowerCaseTop(GlyphCache* log)
    {
        if (LowerCaseTop == 0)
            calcLowerUpperTop(log);
        return (LowerCaseTop <= 0) ? 0 : LowerCaseTop;
    }
    inline UInt16 GetUpperCaseTop(GlyphCache* log)
    {
        if (UpperCaseTop == 0)
            calcLowerUpperTop(log);
        return (UpperCaseTop <= 0) ? 0 : UpperCaseTop;
    }
protected:
    void   calcLowerUpperTop(GlyphCache* log);
    float    Ascent;
    float    Descent;
    float    Leading;
    unsigned Flags;
    SInt16   LowerCaseTop, UpperCaseTop;
};
}}
namespace Scaleform { namespace Render {
struct VertexBasic
{
};
struct PathBasic
{
};
class TessBase
{
public:
    virtual ~TessBase() ;
};
class VertexPath : public TessBase
{
private:
    ArrayPaged<VertexBasic, 4, 16>  Vertices;
    ArrayPaged<PathBasic, 2, 4>     Paths;
    unsigned                        LastVertex;
};
}}
namespace Scaleform { namespace Render {
class MeshProvider_KeySupport : public MeshProvider_RCImpl
{
};
}}
namespace Scaleform { namespace Render {
struct GlyphNode;
struct VectorGlyphShape : public MeshProvider_KeySupport, public ListNode<VectorGlyphShape>
{
    struct PtrHashFunctor
    {
    };
};
struct GlyphRunData
{
    TextFieldParam      Param;
    RectF               Bounds;
    Font*               pFont;
    FontCacheHandle*    pFontHandle;
    float               FontSize;
    unsigned            VectorSize;
    unsigned            RasterSize;
    float               NomWidth;
    float               NomHeight;
    float               TexHeight;
    UInt32              mColor;
    float               NewLineX;
    float               NewLineY;
    RectF               GlyphBounds;
    Matrix2F            DirMtx;
    Matrix2F            InvMtx;
    float               HeightRatio;
    unsigned            HintedNomHeight;
    const ShapeDataInterface* pShape;
};
class TextMeshProvider : public ListNode<TextMeshProvider>, public MeshProvider
{
};
}}
namespace Scaleform { namespace Render {
struct GlyphRect
{
    UInt16 x,y,w,h;
};
struct GlyphBand;
class GlyphEvictNotifier
{
public:
    virtual ~GlyphEvictNotifier() ;
};
struct TextNotifier : public ListNode<TextNotifier>
{
};
struct GlyphSlot : ListNode<GlyphSlot>
{
    GlyphNode*          pRoot;
    GlyphSlot*          pPrevInBand;
    GlyphSlot*          pNextInBand;
    GlyphSlot*          pPrevActive;
    GlyphSlot*          pNextActive;
    GlyphBand*          pBand;
    UInt16              TextureId;
    UInt16              x,w;
    unsigned            PinCount;
    List<TextNotifier>  TextFields;
    Ptr<Fence>          SlotFence;
};
struct GlyphSlot_Active
{
};
struct GlyphNode
{
    GlyphParam     Param;
    GlyphSlot*     pSlot;
    GlyphNode*     pNext;
    GlyphNode*     pNex2;
    GlyphRect      mRect;
    Point<SInt16>  Origin;
    float          Scale;
};
struct GlyphParamHash
{
};
class GlyphQueue
{
public:
    enum { SID = StatRender_Font_Mem };
private:
    typedef HashLH<GlyphParamHash, GlyphNode*, GlyphParamHash, SID> CachedGlyphsType;
    typedef List2<GlyphSlot, GlyphSlot_Active>                      ActiveSlotsType;
    unsigned                                    MinSlotSpace;
    unsigned                                    FirstTexture;
    unsigned                                    NumTextures;
    unsigned                                    TextureWidth;
    unsigned                                    TextureHeight;
    unsigned                                    MaxSlotHeight;
    unsigned                                    NumBandsInTexture;
    ListAllocLH_POD<GlyphSlot, 127, SID>        Slots;
    List<GlyphSlot>                             SlotQueue;
    unsigned                                    SlotQueueSize;
    ActiveSlotsType                             ActiveSlots;
    ListAllocLH_POD<GlyphNode, 127, SID>        Glyphs;
    ArrayUnsafeLH_POD<GlyphBand, SID>           Bands;
    CachedGlyphsType                            GlyphHTable;
    unsigned                                    NumUsedBands;
    ListAllocLH_POD<TextNotifier, 127, SID>     Notifiers;
    GlyphEvictNotifier*                         pEvictNotifier;
};
}}
namespace Scaleform { namespace Render {
struct GlyphCacheParams
{
    unsigned TextureWidth;
    unsigned TextureHeight;
    unsigned NumTextures;
    unsigned MaxSlotHeight;
    unsigned SlotPadding;
    unsigned TexUpdWidth;
    unsigned TexUpdHeight;
    float    MaxRasterScale;
    unsigned MaxVectorCacheSize;
    float    FauxItalicAngle;
    float    FauxBoldRatio;
    float    OutlineRatio;
    float    ShadowQuality;
    bool     UseAutoFit;
};
class GlyphCacheConfig
{
public:
    virtual ~GlyphCacheConfig() ;
};
}}
namespace Scaleform { namespace Render {
    class GlyphFitter : public TessBase
{
    enum DirType
    {
        DirCW  = 1,
        DirCCW = 2
    };
public:
    struct VertexType
    {
    };
    struct ContourType
    {
    };
private:
    int                             NominalFontHeight;
    LinearHeap                      LHeap;
    ArrayPaged<ContourType, 2, 4>   Contours;
    ArrayPaged<VertexType, 4, 16>   Vertices;
    ArrayUnsafe<UByte>              Events;
    ArrayPaged<VertexType, 4, 16>   LerpPairs;
    ArrayUnsafe<SInt16>             LerpRampX;
    ArrayUnsafe<SInt16>             LerpRampY;
    SInt16                          MinX;
    SInt16                          MinY;
    SInt16                          MaxX;
    DirType                         Direction;
    int                             UnitsPerPixelX;
    int                             UnitsPerPixelY;
    int                             SnappedHeight;
    float                           StartX;
    float                           LastXf;
    float                           LastYf;
};
}}
namespace Scaleform { namespace Render {
class Rasterizer : public TessBase
{
public:
    enum FillRuleType
    {
        FillNonZero,
        FillEvenOdd
    };
    void            SetGamma1(float g);
    float           GetGamma1() const            { return Gamma1; }
    virtual void        Clear();
    int         GetMinX() const { return MinX; }
    int         GetMinY() const { return MinY; }
    int         GetMaxX() const { return MaxX; }
    int         GetMaxY() const { return MaxY; }
    UPInt       GetNumScanlines() const { return SortedYs.GetSize(); }
    bool SortCells();
    void SweepScanline(unsigned scanline, unsigned char* raster,
                       unsigned numChannels = 1, int gammaIdx = 0) const;
private:
    struct Cell
    {
        int x, y, Cover, Area;
    };
    struct SortedY
    {
    };
    LinearHeap                  LHeap;
    FillRuleType                FillRule;
    float                       Gamma1;
    float                       Gamma2;
    UByte                       GammaLut[2][256];
    ArrayPaged<Cell, 4, 16>     Cells;
    ArrayUnsafe<Cell*>          SortedCells;
    ArrayUnsafe<SortedY>        SortedYs;
    Cell                        CurrCell;
    int                         MinX;
    int                         MinY;
    int                         MaxX;
    int                         MaxY;
    int                         StartX;
    int                         StartY;
    int                         LastX;
    float                       LastXf;
    float                       LastYf;
};
}}
namespace Scaleform { namespace Render {
struct StrokeVertex
{
};
class StrokePath
{
public:
    typedef ArrayPaged<StrokeVertex, 4, 16> ContainerType;
private:
    ContainerType Path;
};
class StrokerTypes
{
public:
    enum LineCapType
    {
        ButtCap,
        SquareCap,
        RoundCap
    };
    enum LineJoinType
    {
        MiterJoin,
        MiterBevelJoin,
        RoundJoin,
        BevelJoin
    };
};
class Stroker : public StrokerTypes, public TessBase
{
private:
    LinearHeap*     pHeap;
    StrokePath      Path;
    CoordType       Width;
    LineJoinType    LineJoin;
    LineCapType     StartLineCap;
    LineCapType     EndLineCap;
    CoordType       MiterLimit;
    CoordType       CurveTolerance;
    CoordType       IntersectionEpsilon;
};
}}
namespace Scaleform { namespace Render {
class GlyphTextureImage : public TextureImage
{
};
class GlyphTextureMapper
{
private:
    unsigned                Method;
    TextureManager*         pTexMan;
    GlyphCache*             pCache;
    unsigned                TextureId;
    ImageData               Data;
    Ptr<RawImage>           pRawImg;
    Ptr<GlyphTextureImage>  pTexImg;
    Ptr<PrimitiveFill>      pFill;
    bool                    Mapped;
};
class GlyphScanlineFilter
{
private:
    UByte Primary[256];
    UByte Secondary[256];
    UByte Tertiary[256];
};
class TextureUpdatePacker
{
private:
    unsigned Width, Height, LastX, LastY, LastMaxHeight;
};
class GlyphCache : public RefCountBase<GlyphCache, Stat_Default_Mem>,
                   public CacheBase, public GlyphCacheConfig
{
    enum
    {
        SID = Stat_Default_Mem
    };
    enum
    {
        TexturePoolSize = 32
    };
    class EvictNotifier : public GlyphEvictNotifier
    {
    public:
        GlyphCache* pCache;
    };
public:
    enum RasResult
    {
        Res_Success,
        Res_ShapeIsEmpty,
        Res_ShapeNotFound,
        Res_ShapeIsTooBig,
        Res_NoRasterCache,
        Res_CacheFull
    };
    GlyphNode*  RasterizeGlyph(GlyphRunData& data, TextMeshProvider* tm, const GlyphParam& gp);
private:
    struct UpdateRect
    {
    };
    typedef Texture::UpdateDesc UpdateDesc;
    GlyphNode* allocateGlyph(TextMeshProvider* tm, const GlyphParam& gp, unsigned w, unsigned h);
    GlyphNode* getPrerasterizedGlyph(GlyphRunData& data, TextMeshProvider* tm, const GlyphParam& gp);
    void addShapeToRasterizer(const ShapeDataInterface* shape, float scaleX, float scaleY);
    void addShapeAutoFit(const ShapeDataInterface* shape, unsigned nomHeight,
                         int lowerCaseTop, int upperCaseTop,
                         float screenSize, float stretch);
    void filterScanline(UByte* sl, unsigned w) const;
    void cacheFullWarning();
    bool updateTextureGlyph(const GlyphNode* node);
private:
    typedef HashSetLH<Ptr<VectorGlyphShape>, VectorGlyphShape::PtrHashFunctor> VectorGlyphHashSet;
    GlyphCacheParams        Param;
    MemoryHeap*             pHeap;
    HAL*                    pRenderer;
    PrimitiveFillManager*   pFillMan;
    TextureManager*         pTexMan;
    unsigned                TextureWidth;
    unsigned                TextureHeight;
    unsigned                MaxNumTextures;
    unsigned                MaxSlotHeight;
    unsigned                SlotPadding;
    float                   ScaleU;
    float                   ScaleV;
    GlyphTextureMapper      Textures[TexturePoolSize];
    GlyphQueue              Queue;
    TextureUpdatePacker     UpdatePacker;
    Ptr<RawImage>           UpdateBuffer;
    ArrayPagedLH_POD<UpdateRect, 6, 16, SID>    GlyphsToUpdate;
    ArrayUnsafeLH_POD<UpdateDesc, SID>          RectsToUpdate;
    List<TextMeshProvider>                      TextInUse;
    List<TextMeshProvider>                      TextInPin;
    EvictNotifier                               Notifier;
    Ptr<FontCacheHandleManager>                 pFontHandleManager;
    RQCacheInterface*                           pRQCaches;
    Log*                                        pLog;
    List<VectorGlyphShape>  VectorGlyphShapeList;
    VectorGlyphHashSet      VectorGlyphCache;
    Ptr<PrimitiveFill>      pSolidFill;
    Ptr<PrimitiveFill>      pMaskFill;
    UByte                   FontSizeMap[256];
    RasResult               Result;
    GlyphFitter             Fitter;
    Rasterizer              Ras;
    GlyphScanlineFilter     ScanlineFilter;
    ArrayLH_POD<UByte, SID> RasterData;
    ArrayLH_POD<UByte, SID> RasterDataSrc;
    ArrayLH_POD<UByte, SID> KnockOutCopy;
    unsigned                RasterPitch;
    ArrayLH_POD<UByte, SID> BlurStack;
    ArrayLH_POD<float, SID> BlurSum;
    LinearHeap              LHeap1;
    LinearHeap              LHeap2;
    Stroker                 mStroker;
    VertexPath              TmpPath1;
    VertexPath              TmpPath2;
    unsigned                RasterizationCount;
};
}}
namespace Scaleform { namespace Render {
class FontCacheHandle : public ListNode<FontCacheHandle>, public NewOverrideBase<StatRender_Font_Mem>
{
public:
    FontCacheHandleManager*  pManager;
    Font*                    pFont;
};
}}
namespace Scaleform { namespace Render {
GlyphNode* GlyphCache::RasterizeGlyph(GlyphRunData& data, TextMeshProvider* tm, const GlyphParam& gp)
{
    if (MaxNumTextures == 0)
    {
        Result = Res_NoRasterCache;
        return 0;
    }
    if (data.RasterSize)
    {
        return getPrerasterizedGlyph(data, tm, gp);
    }
    if (data.pShape == 0)
    {
        Result = Res_ShapeNotFound;
        return 0;
    }
    int   lowerCaseTop = 0;
    int   upperCaseTop = 0;
    bool  autoFit = Param.UseAutoFit && gp.IsAutoFit();
    float stretch = gp.GetStretch();
    if (autoFit)
    {
        lowerCaseTop = gp.pFont->pFont->GetLowerCaseTop(this);
        upperCaseTop = gp.pFont->pFont->GetUpperCaseTop(this);
        if (lowerCaseTop == 0 || upperCaseTop == 0)
            autoFit = false;
    }
    float nomHeight = data.NomHeight;
    if (data.HintedNomHeight)
    {
        nomHeight = (float)data.HintedNomHeight;
        autoFit = false;
    }
    float scale = gp.GetFontSize() / nomHeight;
    float y1 = floor(data.GlyphBounds.y1 * scale);
    float y2 =  ceil(data.GlyphBounds.y2 * scale);
    if (y1 >= y2)
        y1 = y2 = 0;
    unsigned h = unsigned(y2 - y1) + 2*SlotPadding;
    if (h >= MaxSlotHeight)
    {
        Result = Res_ShapeIsTooBig;
        return 0;
    }
    GlyphNode* node = 0;
    Ras.Clear();
    if (autoFit)
        addShapeAutoFit(data.pShape, (unsigned)data.NomHeight, lowerCaseTop, upperCaseTop, gp.GetFontSize(), stretch);
    else
        addShapeToRasterizer(data.pShape, scale*stretch, scale);
    int padX = SlotPadding;
    int padY = SlotPadding;
    int imgX1 = 0;
    int imgX2 = 0;
    int imgY1 = 0;
    int imgY2 = 0;
    if (Ras.SortCells())
    {
        imgX1 = Ras.GetMinX() - padX;
        imgX2 = Ras.GetMaxX() + padX;
        imgY1 = Ras.GetMinY() - padY;
        imgY2 = Ras.GetMaxY() + padY;
    }
    unsigned imgW  = imgX2 - imgX1 + 1;
    unsigned imgH  = imgY2 - imgY1 + 1;
    if (imgH > MaxSlotHeight)
        imgH = MaxSlotHeight;
    node = allocateGlyph(tm, gp, imgW, imgH);
    if (node == 0)
    {
        Result = Res_CacheFull;
        cacheFullWarning();
        return 0;
    }
    node->Origin.x = SInt16(imgX1 * 16);
    node->Origin.y = SInt16(imgY1 * 16);
    node->Scale = 1;
    RasterData.Resize(imgW * imgH);
    RasterPitch = imgW;
    memset(&RasterData[0], 0, imgW * imgH);
    if (Ras.GetGamma1() != 1.0f)
        Ras.SetGamma1(1.0f);
    bool filter = imgW >= 5 && stretch > 1;
    unsigned i;
    unsigned numSl = 0;
    for(i = 0; i < Ras.GetNumScanlines() && (padY+i) < imgH; ++i)
    {
        UByte* sl = &RasterData[(padY+i)*RasterPitch];
        Ras.SweepScanline(i, sl+padX, 1, 0);
        if (filter)
            filterScanline(sl, imgW);
        ++numSl;
    }
    updateTextureGlyph(node);
    ++RasterizationCount;
    Ras.Clear();
    return node;
}
}}
}   // namespace ns_Scaleform_Render_GlyphCache_RasterizeGlyph

// @f4 0x142435ad0  Scaleform/render/Render_GlyphCache.cpp:1966
namespace ns_Scaleform_Render_GlyphCache_RasterizeShadow {
// src: Scaleform GFx 4.3.28, Src/Render/Render_GlyphCache.cpp, GlyphCache::RasterizeShadow (with knockOut inlined)
// src: PC_PDB_2019 0x142435ad0

extern "C" float ceilf(float);

namespace Scaleform { namespace Render {

typedef unsigned char  UByte;
typedef unsigned char  UInt8;
typedef short          SInt16;
typedef unsigned short UInt16;
typedef size_t         UPInt;

template<class T> struct ArrayLH_POD
{
    T*    Data;
    UPInt Size;
    UPInt Policy;
    void Scaleform_ArrayData_Resize_uchar_AllocatorLH_POD(UPInt newSize);
    ArrayLH_POD& Scaleform_ArrayLH_POD_operator_assign(const ArrayLH_POD& a);
    inline UPInt GetSize() const { return Size; }
    inline T& operator[](UPInt i) { return Data[i]; }
    inline const T& operator[](UPInt i) const { return Data[i]; }
    inline void Resize(UPInt newSize) { Scaleform_ArrayData_Resize_uchar_AllocatorLH_POD(newSize); }
    inline void operator=(const ArrayLH_POD& a) { Scaleform_ArrayLH_POD_operator_assign(a); }
};

struct ShapeDataInterface;
struct TextMeshProvider;
struct GlyphRaster;

struct GlyphParam
{
    void*  pFont;
    UInt16 GlyphIndex;
    UInt16 FontSize;
    UInt16 Flags;
    UInt16 BlurX;
    UInt16 BlurY;
    UInt16 BlurStrength;
    enum { KnockOut = 0x20 };
    inline float GetFontSize() const { return float(FontSize) / 16.0f; }
    inline bool  IsKnockOut() const { return (Flags & KnockOut) != 0; }
    inline float GetBlurX() const { return float(BlurX) / 16.0f; }
    inline float GetBlurY() const { return float(BlurY) / 16.0f; }
    inline float GetBlurStrength() const { return float(BlurStrength) / 16.0f; }
};

struct GlyphNode
{
    char   pad0[0x38];
    SInt16 OriginX, OriginY;
    float  Scale;
};

struct GlyphRunData
{
    char  pad0[0x70];
    float NomHeight;
    char  pad1[0x90 - 0x74];
    float GlyphBoundsX1, GlyphBoundsY1, GlyphBoundsX2, GlyphBoundsY2;
    char  pad2[0xe0 - 0xa0];
    float    HeightRatio;
    unsigned HintedNomHeight;
    const ShapeDataInterface* pShape;
};

class Rasterizer
{
public:
    virtual ~Rasterizer();
    virtual void Clear();
    char  pad0[0x38 - 8];
    float Gamma2;
    char  pad1[0x288 - 0x3c];
    UPInt NumScanlines;
    char  pad2[0x2a8 - 0x290];
    int   MinX, MinY, MaxX, MaxY;
    bool Scaleform_Render_Rasterizer_SetGamma2(float g);
    void Scaleform_Render_Rasterizer_SetGamma2_unused();
    inline float GetGamma2() const { return Gamma2; }
    int  GetMinX() const { return MinX; }
    int  GetMinY() const { return MinY; }
    int  GetMaxX() const { return MaxX; }
    int  GetMaxY() const { return MaxY; }
    UPInt GetNumScanlines() const { return NumScanlines; }
    bool Scaleform_Render_Rasterizer_SortCells();
    void Scaleform_Render_Rasterizer_SweepScanline(unsigned scanline, unsigned char* raster, unsigned numChannels, int gammaIdx) const;
    inline void SetGamma2(float g) { Scaleform_Render_Rasterizer_SetGamma2(g); }
    inline bool SortCells() { return Scaleform_Render_Rasterizer_SortCells(); }
    inline void SweepScanline(unsigned scanline, unsigned char* raster, unsigned numChannels = 1, int gammaIdx = 0) const
    { Scaleform_Render_Rasterizer_SweepScanline(scanline, raster, numChannels, gammaIdx); }
};

class GlyphCache
{
public:
    char     pad0[0x80];
    unsigned MaxNumTextures;
    unsigned MaxSlotHeight;
    unsigned SlotPadding;
    float    ScaleU, ScaleV;
    float    ShadowQuality;
    char     pad1[0x13b0 - 0x98];
    int      Result;
    char     pad2[0x14d8 - 0x13b4];
    Rasterizer Ras;
    char     pad3[0x1aa8 - 0x14d8 - sizeof(Rasterizer)];
    ArrayLH_POD<UByte> RasterData;
    ArrayLH_POD<UByte> RasterDataSrc;
    ArrayLH_POD<UByte> KnockOutCopy;
    unsigned RasterPitch;
    char     pad4[0x1c90 - 0x1af4];
    unsigned RasterizationCount;
    bool     RasterCacheWarning;

    enum { Res_NoRasterCache = 4, Res_ShapeNotFound = 2, Res_CacheFull = 5 };

    void LogWarning(const char* fmt, ...);
    GlyphNode* Scaleform_Render_GlyphCache_createShadowFromRaster(GlyphRunData& data, TextMeshProvider* tm, const GlyphParam& gp, float screenSize, const GlyphRaster* ras);
    void Scaleform_Render_GlyphCache_addShapeToRasterizer(const ShapeDataInterface* shape, float scaleX, float scaleY);
    GlyphNode* Scaleform_Render_GlyphCache_allocateGlyph(TextMeshProvider* tm, const GlyphParam& gp, unsigned w, unsigned h);
    void Scaleform_Render_GlyphCache_recursiveBlur(UByte* raster, unsigned pitch, unsigned x, unsigned y, unsigned w, unsigned h, float bx, float by);
    void Scaleform_Render_GlyphCache_strengthenImage(UByte* raster, unsigned pitch, unsigned x, unsigned y, unsigned w, unsigned h, float s, int bias);
    bool Scaleform_Render_GlyphCache_updateTextureGlyph(const GlyphNode* node);
    void Scaleform_Render_GlyphCache_LogWarning(const char* fmt);

    inline void cacheFullWarning()
    {
        if (RasterCacheWarning)
        {
            Scaleform_Render_GlyphCache_LogWarning("Warning: Increase raster glyph cache capacity - see GlyphCacheParams");
            RasterCacheWarning = false;
        }
    }
    inline void knockOut(UByte* raster)
    {
        const UInt8* src = &KnockOutCopy[0];
              UInt8* dst = raster;
        for (UPInt i = 0; i < KnockOutCopy.GetSize(); ++i)
        {
            unsigned s = 255 - *src++;
            unsigned d = *dst;
            *dst++ = UInt8((s * d + 255) >> 8);
        }
    }

    GlyphNode* RasterizeShadow(GlyphRunData& data, TextMeshProvider* tm, const GlyphParam& gp, float screenSize, const GlyphRaster* ras);
};

// src: PC_PDB_2019 0x142435ad0
GlyphNode* GlyphCache::RasterizeShadow(GlyphRunData& data, TextMeshProvider* tm, const GlyphParam& gp, float screenSize, const GlyphRaster* ras)
{
    if (MaxNumTextures == 0)
    {
        Result = Res_NoRasterCache;
        return 0;
    }

    GlyphNode* node = 0;
    if (ras)
    {
        node = Scaleform_Render_GlyphCache_createShadowFromRaster(data, tm, gp, screenSize, ras);
        if (node)
            return node;
    }

    if (data.pShape == 0)
    {
        Result = Res_ShapeNotFound;
        return 0;
    }

    float k = gp.GetFontSize() / screenSize;
    float blurX = gp.GetBlurX() * k * data.HeightRatio;
    float blurY = gp.GetBlurY() * k * data.HeightRatio;

    float maxH = float(MaxSlotHeight) * ShadowQuality - float(2*SlotPadding);
    float rasterScale = 1;
    float vectorScale = gp.GetFontSize() / (data.HintedNomHeight ? (float)data.HintedNomHeight : data.NomHeight);

    float y1 = data.GlyphBoundsY1;
    float y2 = data.GlyphBoundsY2;

    if (y1 >= y2)
        y1 = y2 = 0;

    y1 = y1 * vectorScale - blurY;
    y2 = y2 * vectorScale + blurY;
    float h = y2 - y1;

    if (h >= maxH)
    {
        k = maxH / h;
        vectorScale *= k;
        blurX *= k;
        blurY *= k;
        rasterScale = 1/k;
    }

    int intBlurX = int(ceilf(blurX));
    int intBlurY = int(ceilf(blurY));

    Ras.Clear();
    Scaleform_Render_GlyphCache_addShapeToRasterizer(data.pShape, vectorScale, vectorScale);

    int padX = SlotPadding + intBlurX;
    int padY = SlotPadding + intBlurY;

    int imgX1 = 0;
    int imgX2 = 0;
    int imgY1 = 0;
    int imgY2 = 0;

    if (Ras.SortCells())
    {
        imgX1 = Ras.GetMinX() - padX;
        imgX2 = Ras.GetMaxX() + padX;
        imgY1 = Ras.GetMinY() - padY;
        imgY2 = Ras.GetMaxY() + padY;
    }

    unsigned imgW  = imgX2 - imgX1 + 1;
    unsigned imgH  = imgY2 - imgY1 + 1;

    if (imgH > MaxSlotHeight)
        imgH = MaxSlotHeight;

    node = Scaleform_Render_GlyphCache_allocateGlyph(tm, gp, imgW, imgH);
    if (node == 0)
    {
        Result = Res_CacheFull;
        cacheFullWarning();
        return 0;
    }

    node->OriginX = SInt16(imgX1 * 16);
    node->OriginY = SInt16(imgY1 * 16);
    node->Scale = rasterScale;

    RasterData.Resize(imgW * imgH);
    RasterPitch = imgW;

    memset(&RasterData[0], 0, imgW * imgH);
    if (imgW > 1 && imgH > 1)
    {
        float gamma = 1.0f;
        if (gp.BlurX || gp.BlurY)
        {
            gamma = 0.4f;
        }
        if (gamma != Ras.GetGamma2())
            Ras.SetGamma2(gamma);

        unsigned i;
        for(i = 0; i < Ras.GetNumScanlines() && (padY+i) < imgH; ++i)
        {
            UByte* sl = &RasterData[(padY+i)*RasterPitch];
            Ras.SweepScanline(i, sl+padX, 1, 1);
        }

        int bias = 0;
        int imgX = 0;
        int imgY = 0;
        if (gp.IsKnockOut())
            KnockOutCopy = RasterData;

        if (blurX > 0 || blurY > 0)
        {
            Scaleform_Render_GlyphCache_recursiveBlur(&RasterData[0], RasterPitch, imgX, imgY, imgW, imgH, blurX, blurY);
            bias = 8;
        }

        Scaleform_Render_GlyphCache_strengthenImage(&RasterData[0], RasterPitch, imgX, imgY, imgW, imgH,
                      gp.GetBlurStrength(), (gp.GetBlurStrength() <= 1) ? 0 : bias);

        if (gp.IsKnockOut())
            knockOut(&RasterData[0]);
    }

    Scaleform_Render_GlyphCache_updateTextureGlyph(node);
    ++RasterizationCount;
    Ras.Clear();
    return node;
}

}}
}   // namespace ns_Scaleform_Render_GlyphCache_RasterizeShadow

// @f4 0x142436670  Scaleform/render/render_shapedatapacked.h:475
namespace ns_Scaleform_Render_ShapeDataPacked_ReadEdge_ArrayLH_POD {
struct Object;

struct Object
{
    uint8_t pad0[0x18];
    unsigned char m18; // +0x18
};

void Scaleform_Render_ShapeDataPackedDecoder_ReadEdge_ArrayLH_POD(void*);

void Scaleform_Render_ShapeDataPacked_ReadEdge_ArrayLH_POD(Object* apArg1)
{
    Scaleform_Render_ShapeDataPackedDecoder_ReadEdge_ArrayLH_POD(&apArg1->m18);
}
}   // namespace ns_Scaleform_Render_ShapeDataPacked_ReadEdge_ArrayLH_POD

// @f4 0x142436680  Scaleform/render/render_shapedatapacked.h:114
namespace ns_Scaleform_Render_ShapeDataPackedDecoder_ReadEdge_ArrayLH_POD {
// src: PC_PDB_2019 0x142436680 (Scaleform::Render::ShapeDataPackedDecoder<ArrayLH_POD<UByte> >::ReadEdge,
// Scaleform/Render/Render_GlyphCache.cpp): decodes the next packed edge, advances the pen and returns the
// edge's end (and control) point scaled back to float coordinates.

namespace Scaleform
{
    // src: PC_PDB_2019 (Scaleform::ArrayDefaultPolicy)
    struct ArrayDefaultPolicy
    {
    };

    // src: PC_PDB_2019 (Scaleform::ArrayLH_POD)
    template <class T, int SID, class SizePolicy>
    class ArrayLH_POD
    {
    };

    namespace Render
    {
        // src: Scaleform SDK (Render_Path.h)
        enum PathEdgeType
        {
            Edge_EndPath = 0,
            Edge_LineTo = 1,
            Edge_QuadTo = 2
        };

        // src: Scaleform SDK (Render_PathDataPacker.h)
        enum
        {
            Edge_HLine = 0,
            Edge_VLine = 1,
            Edge_Line = 2,
            Edge_Quad = 3,
            Edge_MaxCoord = 5
        };

        // src: PC_PDB_2019 (Scaleform::Render::ShapePosInfo)
        struct ShapePosInfo
        {
            unsigned int Pos;            // 00
            int StartX;                  // 04
            int StartY;                  // 08
            int LastX;                   // 0c
            int LastY;                   // 10
            unsigned int FillBase;       // 14
            unsigned int StrokeBase;     // 18
            unsigned int NumFillBits;    // 1c
            unsigned int NumStrokeBits;  // 20
            unsigned int Fill0;          // 24
            unsigned int Fill1;          // 28
            unsigned int Stroke;         // 2c
            float Sfactor;               // 30
            bool Initialized;            // 34
        };

        // src: PC_PDB_2019 (Scaleform::Render::PathDataDecoder)
        template <class ContainerType>
        class PathDataDecoder
        {
        public:
            unsigned ReadEdge(unsigned pos, int* data) const;

            const ContainerType* pData;   // 00
        };

        // src: PC_PDB_2019 (Scaleform::Render::ShapeDataPackedDecoder)
        template <class ContainerType>
        class ShapeDataPackedDecoder
        {
        public:
            PathEdgeType ReadEdge(ShapePosInfo* pos, float* coord) const;

            PathDataDecoder<ContainerType> Decoder;   // 00
            float OneOverMultiplier;                  // 08
        };

        template <>
        PathEdgeType ShapeDataPackedDecoder<ArrayLH_POD<unsigned char, 2, ArrayDefaultPolicy> >::ReadEdge(ShapePosInfo* pos, float* coord) const
        {
            int tmp[Edge_MaxCoord];
            pos->Pos += Decoder.ReadEdge(pos->Pos, tmp);
            switch (tmp[0])
            {
            case Edge_HLine:
                pos->LastX += tmp[1];
                coord[0] = pos->LastX * OneOverMultiplier;
                coord[1] = pos->LastY * OneOverMultiplier;
                return Edge_LineTo;

            case Edge_VLine:
                pos->LastY += tmp[1];
                coord[0] = pos->LastX * OneOverMultiplier;
                coord[1] = pos->LastY * OneOverMultiplier;
                return Edge_LineTo;

            case Edge_Line:
                pos->LastX += tmp[1];
                pos->LastY += tmp[2];
                coord[0] = pos->LastX * OneOverMultiplier;
                coord[1] = pos->LastY * OneOverMultiplier;
                return Edge_LineTo;

            case Edge_Quad:
                tmp[1] += pos->LastX;
                tmp[2] += pos->LastY;
                tmp[3] += pos->LastX;
                tmp[4] += pos->LastY;
                coord[0] = tmp[1] * OneOverMultiplier;
                coord[1] = tmp[2] * OneOverMultiplier;
                coord[2] = tmp[3] * OneOverMultiplier;
                coord[3] = tmp[4] * OneOverMultiplier;
                pos->LastX = tmp[3];
                pos->LastY = tmp[4];
                return Edge_QuadTo;
            }
            return Edge_EndPath;
        }
    }
}
}   // namespace ns_Scaleform_Render_ShapeDataPackedDecoder_ReadEdge_ArrayLH_POD

// @f4 0x1424367c0  Scaleform/render/render_shapedatapacked.h:467
namespace ns_Scaleform_Render_ShapeDataPacked_ReadPathInfo_ArrayLH_POD {
struct Object;

struct Object
{
    uint8_t pad0[0x18];
    unsigned char m18; // +0x18
};

void Scaleform_Render_ShapeDataPackedDecoder_ReadPathInfo_ArrayLH_POD(void*);

void Scaleform_Render_ShapeDataPacked_ReadPathInfo_ArrayLH_POD(Object* apArg1)
{
    Scaleform_Render_ShapeDataPackedDecoder_ReadPathInfo_ArrayLH_POD(&apArg1->m18);
}
}   // namespace ns_Scaleform_Render_ShapeDataPacked_ReadPathInfo_ArrayLH_POD

// @f4 0x1424367d0  Scaleform/render/render_shapedatapacked.h:93
namespace ns_Scaleform_Render_ShapeDataPackedDecoder_ReadPathInfo_ArrayLH_POD {
// src: PC_PDB_2019 0x1424367d0
// Scaleform::Render::ShapeDataPackedDecoder<Scaleform::ArrayLH_POD<unsigned char, 2,
// Scaleform::ArrayDefaultPolicy> >::ReadPathInfo(ShapePosInfo*, float*, unsigned*)
// const, from Scaleform/Render/Render_GlyphCache.cpp.

namespace Scaleform {

typedef size_t        UPInt;
typedef unsigned char UByte;
typedef unsigned char UInt8;
typedef unsigned      UInt32;

// Resize policy of the shape arrays. Only the capacity field is stored.
struct ArrayDefaultPolicy
{
    ArrayDefaultPolicy() : Capacity(0) {}
    UPInt GetMinCapacity() const { return 0; }
    UPInt GetGranularity() const { return 4; }
    bool  NeverShrinking() const { return false; }
    UPInt GetCapacity() const { return Capacity; }
    void  SetCapacity(UPInt capacity) { Capacity = capacity; }
private:
    UPInt Capacity;
};

// Array of plain data with a heap-allocated buffer.
template<class T, int SID = 0, class SizePolicy = ArrayDefaultPolicy>
class ArrayLH_POD
{
public:
    typedef T ValueType;

    UPInt GetSize() const { return Size; }
    T     ValueAt(UPInt index) const { return pData[index]; }

    T*         pData;
    UPInt      Size;
    SizePolicy Policy;
};

namespace Render {

enum ShapePathType
{
    Shape_EndShape = 0,
    Shape_NewPath  = 1,
    Shape_NewLayer = 2
};

struct ShapePosInfo
{
    unsigned Pos;
    int StartX, StartY;
    int LastX, LastY;
    unsigned FillBase, StrokeBase;
    unsigned NumFillBits, NumStrokeBits;
    unsigned Fill0, Fill1, Stroke;
    float Sfactor;
    bool Initialized;
};

struct FillStyleType;
struct StrokeStyleType;

struct PathDataPackerTypes
{
};

// Reads the packed path records out of the shape byte container.
template<class ContainerType>
class PathDataDecoder : public PathDataPackerTypes
{
public:
    PathDataDecoder(const ContainerType& data) : pData(&data) {}

    char ReadChar(unsigned pos) const
    {
        return (char)pData->ValueAt(pos);
    }

    float ReadFloat(unsigned pos) const
    {
        float v = 0;
        UInt8* p = (UInt8*)&v;
        p[0] = pData->ValueAt(pos+0);
        p[1] = pData->ValueAt(pos+1);
        p[2] = pData->ValueAt(pos+2);
        p[3] = pData->ValueAt(pos+3);
        return v;
    }

    unsigned ReadUInt15(unsigned pos, unsigned* v) const
    {
        unsigned t = UInt8(pData->ValueAt(pos));
        if (!(t & 1))
        {
            *v = t >> 1;
            return 1;
        }
        *v = (t >> 1) | (pData->ValueAt(pos+1) << 7);
        return 2;
    }

    unsigned ReadUInt30(unsigned pos, unsigned* v) const
    {
        unsigned t = UInt8(pData->ValueAt(pos));
        switch(t & 3)
        {
        case 0:
            *v = t >> 2;
            return 1;

        case 1:
            t  = t >> 2;
            *v = t | (pData->ValueAt(pos+1) << 6);
            return 2;

        case 2:
            t  = t >> 2;
            t  = t | (pData->ValueAt(pos+1) << 6);
            *v = t | (pData->ValueAt(pos+2) << 14);
            return 3;
        }
        t  = t >> 2;
        t  = t | (pData->ValueAt(pos+1) << 6);
        t  = t | (pData->ValueAt(pos+2) << 14);
        *v = t | (pData->ValueAt(pos+3) << 22);
        return 4;
    }

    unsigned ReadSInt30(unsigned pos, int* v) const;

private:
    const ContainerType* pData;
};

// Packed shape data: a byte container plus the multiplier that turns the
// stored integer coordinates into floats.
template<class ContainerType>
class ShapeDataPackedDecoder
{
    enum DataTags
    {
        Tag_EndShape = 0,
        Tag_NewPath  = 1,
        Tag_NewLayer = 2
    };

public:
    ShapePathType ReadPathInfo(ShapePosInfo* pos, float* coord,
                               unsigned* styles) const;

private:
    PathDataDecoder<ContainerType> Decoder;
    float                          OneOverMultiplier;
};

//------------------------------------------------------------------------
template<class ContainerType>
ShapePathType ShapeDataPackedDecoder<ContainerType>::ReadPathInfo(
    ShapePosInfo* pos, float* coord, unsigned* styles) const
{
    unsigned tag;
    pos->Pos += Decoder.ReadUInt15(pos->Pos, &tag);
    if (tag != Tag_EndShape)
    {
        pos->Pos += Decoder.ReadUInt30(pos->Pos, &styles[0]);
        pos->Pos += Decoder.ReadUInt30(pos->Pos, &styles[1]);
        pos->Pos += Decoder.ReadUInt30(pos->Pos, &styles[2]);
        pos->Pos += Decoder.ReadSInt30(pos->Pos, &pos->StartX);
        pos->Pos += Decoder.ReadSInt30(pos->Pos, &pos->StartY);

        pos->LastX = pos->StartX;
        pos->LastY = pos->StartY;
        coord[0] = pos->StartX * OneOverMultiplier;
        coord[1] = pos->StartY * OneOverMultiplier;
    }
    return (ShapePathType)tag;
}

template class ShapeDataPackedDecoder<
    ArrayLH_POD<unsigned char, 2, ArrayDefaultPolicy> >;

}} // Scaleform::Render
}   // namespace ns_Scaleform_Render_ShapeDataPackedDecoder_ReadPathInfo_ArrayLH_POD

// @f4 0x142436a90  Scaleform/render/render_pathdatapacker.h:763
namespace ns_Scaleform_Render_PathDataDecoder_ReadRawEdge_ArrayLH_POD {
extern "C" const unsigned char Scaleform_Render_PathDataDecoder_Sizes_ArrayLH_POD[16];

namespace Scaleform {
struct ArrayDefaultPolicy {};
template <class T, int SID, class SizePolicy>
class ArrayLH_POD {
public:
    const T& operator[](size_t index) const { return Data[index]; }
    T* Data;
    size_t Size;
};

namespace Render {
class PathDataPackerTypes {};

template <class ContainerType>
class PathDataDecoder : public PathDataPackerTypes {
public:
    unsigned ReadRawEdge(unsigned pos, unsigned char* data) const;
    const ContainerType* Data;
};

// src: PC_PDB_2019 0x142436a90
template <>
unsigned PathDataDecoder<ArrayLH_POD<unsigned char, 2, ArrayDefaultPolicy> >::ReadRawEdge(unsigned pos, unsigned char* data) const
{
    unsigned i;
    data[0] = (*Data)[pos++];
    unsigned nb = Scaleform_Render_PathDataDecoder_Sizes_ArrayLH_POD[data[0] & 0xF];
    ++data;
    for (i = 0; i < nb; ++i) {
        *data++ = (*Data)[pos++];
    }
    return nb + 1;
}
}
}
}   // namespace ns_Scaleform_Render_PathDataDecoder_ReadRawEdge_ArrayLH_POD

// @f4 0x142436b00  Scaleform/render/render_pathdatapacker.h:808
struct Buf { const signed char* data; };
struct Reader { Buf* buf; };

int Scaleform_Render_PathDataDecoder_ReadSInt30(Reader* self, uint32_t pos, int* out)
{
    const signed char* d = self->buf->data;
    int value = d[pos];
    int tag = value & 3;
    value >>= 2;
    switch (tag) {
    case 0:
        *out = value;
        return 1;
    case 1:
        *out = (d[pos + 1] << 6) | (value & 0x3f);
        return 2;
    case 2:
        *out = (((d[pos + 2] << 8) | (uint8_t)d[pos + 1]) << 6) | (value & 0x3f);
        return 3;
    default:
        *out = (((((d[pos + 3] << 8) | (uint8_t)d[pos + 2]) << 8) | (uint8_t)d[pos + 1]) << 6) | (value & 0x3f);
        return 4;
    }
}

// @f4 0x142436bb0  Scaleform/render/render_pathdatapacker.h:733
extern "C" uint32_t Scaleform_Render_PathDataDecoder_ReadUInt15(void* self, uint32_t index, uint32_t* out)
{
    uint8_t* base = *reinterpret_cast<uint8_t**>(self);
    uint8_t* data = *reinterpret_cast<uint8_t**>(base);
    uint32_t value = data[index];
    if ((value & 1) == 0) {
        *out = value >> 1;
        return 1;
    }
    *out = (static_cast<uint32_t>(data[index + 1]) << 7) | (value >> 1);
    return 2;
}

// @f4 0x142436bf0  Scaleform/render/Render_GlyphCache.cpp:722
namespace ns_Scaleform_Render_GlyphCache_RegisterFont {
namespace Scaleform
{
    template <class C>
    class Ptr
    {
    public:
        C* GetPtr() const { return pObject; }
        C* operator->() const { return pObject; }
        operator C*() const { return pObject; }
        C* pObject;
    };

    namespace Render
    {
        class Font;
        class FontCacheHandle;

        class FontCacheHandleManager
        {
        public:
            FontCacheHandle* RegisterFont(Font* font);
        };

        class HAL
        {
        public:
            virtual void v0();
            virtual void v1();
            virtual void v2();
            virtual void v3();
            virtual bool IsInitialized() const;
        };

        class GlyphCache
        {
        public:
            FontCacheHandle* RegisterFont(Font* font);
            bool ensureInitialized()
            {
                if (!pFontHandleManager)
                {
                    if (!pRenderer || !pRenderer->IsInitialized())
                        return false;
                    initialize();
                }
                return pFontHandleManager != 0;
            }
        private:
            void initialize();
        public:
            char pad00[0x60];
            HAL* pRenderer;                                 // 0x60
            char pad68[0x1270 - 0x68];
            Ptr<FontCacheHandleManager> pFontHandleManager; // 0x1270
        };
    }
}

// src: PC_PDB_2019 0x142436bf0
Scaleform::Render::FontCacheHandle* Scaleform::Render::GlyphCache::RegisterFont(Font* font)
{
    if (ensureInitialized())
        return pFontHandleManager->RegisterFont(font);
    return 0;
}
}   // namespace ns_Scaleform_Render_GlyphCache_RegisterFont

// @f4 0x142436cb0  Scaleform/kernel/sf_array.h:114
namespace ns_Scaleform_ArrayDataBase_Reserve_float_AllocatorLH_POD {
namespace Scaleform {
typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};

// Only the slots this function calls are named.
class MemoryHeap
{
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void* Alloc(UPInt size, const AllocInfo* info);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return false; }
    UPInt GetGranularity() const { return 4; }
    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};
}

namespace Scaleform {
template <class T, int SID>
struct AllocatorLH_POD
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(pheapAddr, size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};
}

namespace Scaleform {
// src: PC_PDB_2019 0x142436cb0
template <>
void ArrayDataBase<float, AllocatorLH_POD<float, 2>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorLH_POD<float, 2> Allocator;
    if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
        return;
    if (newCapacity == 0) {
        if (Data) {
            Allocator::Free(Data);
            Data = 0;
        }
        Policy.SetCapacity(0);
    } else {
        UPInt gran = Policy.GetGranularity();
        newCapacity = (newCapacity + gran - 1) / gran * gran;
        if (Data) {
            Data = (float*)Allocator::Realloc(Data, sizeof(float) * newCapacity);
        } else {
            Data = (float*)Allocator::Alloc(pheapAddr, sizeof(float) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace ns_Scaleform_ArrayDataBase_Reserve_float_AllocatorLH_POD

// @f4 0x142436d50  Scaleform/kernel/sf_arrayunsafe.h:98
namespace ns_Scaleform_ArrayUnsafeBase_Reserve_Texture {
// The two head fields of a record block: its storage and its live count.
struct BlockSpan {
    void *data;
    size_t count;
};

// A growable block of fixed-size records.
struct RecordBlock {
    BlockSpan span;
    size_t capacity;

    // src: reasoned name (replaces the storage when the requested count grows)
    void SetCapacity(size_t minCount, size_t extraCount);
};

// The block heap behind the shared global allocator.
class MemoryHeap {
public:
    virtual void vt00() = 0;
    virtual void vt01() = 0;
    virtual void vt02() = 0;
    virtual void vt03() = 0;
    virtual void vt04() = 0;
    virtual void vt05() = 0;
    virtual void vt06() = 0;
    virtual void vt07() = 0;
    virtual void vt08() = 0;
    virtual void vt09() = 0;
    virtual void vt10() = 0;
    virtual void vt11() = 0;
    virtual void Release(void *block) = 0;
    virtual void vt13() = 0;
    virtual void *Allocate(RecordBlock *owner, size_t bytes, int *type) = 0;
};

extern MemoryHeap *Scaleform_Memory_pGlobalHeap;

// Scaleform_ArrayUnsafeBase_Reserve_Texture: replaces the block when minCount exceeds the capacity, then
// clears the live count.
void RecordBlock::SetCapacity(size_t cap, size_t extraTail)
{
    if (cap > this->capacity) {
        Scaleform_Memory_pGlobalHeap->Release(this->span.data);
        size_t total = cap + extraTail;
        this->capacity = total;
        if (total != 0) {
            int type = 2;
            void *block = Scaleform_Memory_pGlobalHeap->Allocate(this, total * 0x38, &type);
            this->span.count = 0;
            this->span.data = block;
        } else {
            memset(&this->span, 0, sizeof(this->span));
        }
        return;
    }
    this->span.count = 0;
}
}   // namespace ns_Scaleform_ArrayUnsafeBase_Reserve_Texture

// @f4 0x142436e10  Scaleform/kernel/sf_array.h:234
namespace ns_Scaleform_ArrayData_Resize_float_AllocatorLH_POD {
extern "C" void Scaleform_ArrayDataBase_Reserve_float_AllocatorLH_POD(void* self, void* param_rdx, uint64_t param_r8);

struct Scaleform_ArrayData_Resize_UserDataState_Struct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" void Scaleform_ArrayData_Resize_float_AllocatorLH_POD(Scaleform_ArrayData_Resize_UserDataState_Struct* self, uint64_t newSize)
{
    if (newSize < self->unk08)
    {
        if (newSize < (self->unk10 >> 1))
        {
            Scaleform_ArrayDataBase_Reserve_float_AllocatorLH_POD(self, self, newSize);
            self->unk08 = newSize;
            return;
        }
    }
    else if (newSize > self->unk10)
    {
        Scaleform_ArrayDataBase_Reserve_float_AllocatorLH_POD(self, self, newSize + (newSize >> 2));
        self->unk08 = newSize;
        return;
    }
    self->unk08 = newSize;
}
}   // namespace ns_Scaleform_ArrayData_Resize_float_AllocatorLH_POD

// @f4 0x142436e90  Scaleform/kernel/sf_arrayunsafe.h:122
namespace ns_Scaleform_ArrayUnsafeBase_Resize_Texture {
struct Object
{
    uint8_t unknown000[0x8];
    uint64_t unknown008;
};

void Scaleform_ArrayUnsafeBase_Reserve_Texture(Object* object, uint64_t value);

void Scaleform_ArrayUnsafeBase_Resize_Texture(Object* object, uint64_t size)
{
    Scaleform_ArrayUnsafeBase_Reserve_Texture(object, size);
    object->unknown008 = size;
}
}   // namespace ns_Scaleform_ArrayUnsafeBase_Resize_Texture

// @f4 0x142436ec0  Scaleform/kernel/sf_array.h:176
namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_float_AllocatorLH_POD {
// Scaleform::ArrayDataBase<float, Scaleform::AllocatorLH_POD<float, 2>,
// Scaleform::ArrayDefaultPolicy>::ResizeNoConstruct  // src: PDB 1.10.155
// Scaleform::ArrayDataBase<...>::Reserve  // src: PDB 1.10.155

struct ArrayDefaultPolicy {
    unsigned __int64 Capacity;
};

struct FloatArrayData {
    float* Data;
    unsigned __int64 Size;
    ArrayDefaultPolicy Policy;

    void Scaleform_ArrayDataBase_ResizeNoConstruct_float_AllocatorLH_POD(const void* pheapAddr, unsigned __int64 newSize);
};

void Scaleform_ArrayDataBase_Reserve_float_AllocatorLH_POD(FloatArrayData* pArray, const void* pheapAddr, unsigned __int64 newCapacity);

void FloatArrayData::Scaleform_ArrayDataBase_ResizeNoConstruct_float_AllocatorLH_POD(const void* pheapAddr, unsigned __int64 newSize)
{
    unsigned __int64 originalSize = newSize;
    unsigned __int64 reserveSize = newSize;
    if (newSize < Size)
    {
        if (originalSize >= (Policy.Capacity >> 1))
        {
            Size = originalSize;
            return;
        }
    }
    else
    {
        if (originalSize <= Policy.Capacity)
        {
            Size = originalSize;
            return;
        }
        reserveSize += reserveSize >> 2;
    }
    Scaleform_ArrayDataBase_Reserve_float_AllocatorLH_POD(this, pheapAddr, reserveSize);
    Size = originalSize;
}
}   // namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_float_AllocatorLH_POD

// @f4 0x142437010  Scaleform/render/Render_GlyphCache.cpp:312
namespace ns_Scaleform_Render_GlyphCache_SetParams {
class HAL {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual uint64_t IsInitialized() = 0;
};
uint64_t Scaleform_Render_GlyphCache_initialize(uint64_t);

uint8_t Scaleform_Render_GlyphCache_SetParams(uint64_t self, uint64_t params)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(params);
    *reinterpret_cast<uint32_t*>(self + 0x8) = value1;
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(params + 0x4);
    *reinterpret_cast<uint32_t*>(self + 0xc) = value3;
    const uint32_t value5 = *reinterpret_cast<const uint32_t*>(params + 0x8);
    *reinterpret_cast<uint32_t*>(self + 0x10) = value5;
    const uint32_t value7 = *reinterpret_cast<const uint32_t*>(params + 0xc);
    *reinterpret_cast<uint32_t*>(self + 0x14) = value7;
    const uint32_t value9 = *reinterpret_cast<const uint32_t*>(params + 0x10);
    *reinterpret_cast<uint32_t*>(self + 0x18) = value9;
    const uint32_t value11 = *reinterpret_cast<const uint32_t*>(params + 0x14);
    *reinterpret_cast<uint32_t*>(self + 0x1c) = value11;
    const uint32_t value13 = *reinterpret_cast<const uint32_t*>(params + 0x18);
    *reinterpret_cast<uint32_t*>(self + 0x20) = value13;
    const uint32_t value15 = *reinterpret_cast<const uint32_t*>(params + 0x1c);
    *reinterpret_cast<uint32_t*>(self + 0x24) = value15;
    const uint32_t value17 = *reinterpret_cast<const uint32_t*>(params + 0x20);
    *reinterpret_cast<uint32_t*>(self + 0x28) = value17;
    const uint32_t value19 = *reinterpret_cast<const uint32_t*>(params + 0x24);
    *reinterpret_cast<uint32_t*>(self + 0x2c) = value19;
    const uint32_t value21 = *reinterpret_cast<const uint32_t*>(params + 0x28);
    *reinterpret_cast<uint32_t*>(self + 0x30) = value21;
    const uint32_t value23 = *reinterpret_cast<const uint32_t*>(params + 0x2c);
    *reinterpret_cast<uint32_t*>(self + 0x34) = value23;
    const uint32_t value25 = *reinterpret_cast<const uint32_t*>(params + 0x30);
    *reinterpret_cast<uint32_t*>(self + 0x38) = value25;
    const uint32_t value27 = *reinterpret_cast<const uint32_t*>(params + 0x34);
    *reinterpret_cast<uint32_t*>(self + 0x3c) = value27;
    const uint64_t value29 = *reinterpret_cast<const uint64_t*>(self + 0x48);
    if (value29 == 0) {
        return 1;
    }
    const uint64_t callResult1 = reinterpret_cast<HAL*>(value29)->IsInitialized();
    if (static_cast<uint8_t>(callResult1) == 0) {
        return 1;
    }
    Scaleform_Render_GlyphCache_initialize(self - 0x18);
    return 1;
}
}   // namespace ns_Scaleform_Render_GlyphCache_SetParams

// @f4 0x142437090  Scaleform/render/Render_Matrix2x4.h:610
namespace ns_Scaleform_Render_Matrix2x4_float_Shearing {
extern "C" float __cdecl tanf(float);

namespace Scaleform { namespace Render {

template<typename T> class Matrix2x4
{
public:
    T M[2][4];

    Matrix2x4(T m00, T m01, T m02, T m03, T m10, T m11, T m12, T m13)
    {
        M[0][0] = m00; M[0][1] = m01; M[0][2] = m02; M[0][3] = m03;
        M[1][0] = m10; M[1][1] = m11; M[1][2] = m12; M[1][3] = m13;
    }

    static Matrix2x4 Shearing(T sh, T sv);
};

// src: PC_PDB_2019 0x142437090
template<typename T> Matrix2x4<T> Matrix2x4<T>::Shearing(T sh, T sv)
{
    return Matrix2x4<T>(1, tanf(sv), 0, 0, tanf(sh), 1, 0, 0);
}

template Matrix2x4<float> Matrix2x4<float>::Shearing(float, float);

}}
}   // namespace ns_Scaleform_Render_Matrix2x4_float_Shearing

// @f4 0x1424370f0  Scaleform/render/Render_GlyphCache.cpp:1581
namespace ns_Scaleform_Render_GlyphCache_SnapFontSizeToRamp {
extern const unsigned FontSizeRamp_1[];

namespace Scaleform {
namespace Render {

// src: PC_PDB_2019 0x1424370f0
class GlyphCache {
public:
    float SnapFontSizeToRamp(float screenSize) const;

    char pad[4784];
    unsigned char FontSizeMap[256];
};

float GlyphCache::SnapFontSizeToRamp(float screenSize) const
{
    unsigned size = (unsigned)floorf(screenSize);
    size += (size + 3) >> 2;
    return (float)((size <= 255) ? FontSizeRamp_1[FontSizeMap[size]] : 255u);
}

}
}
}   // namespace ns_Scaleform_Render_GlyphCache_SnapFontSizeToRamp

// @f4 0x142437140  Scaleform/render/Render_GlyphCache.cpp:1590
namespace ns_Scaleform_Render_GlyphCache_SnapShadowSizeToRamp {
extern uint32_t FontSizeRamp_1[];

struct GlyphCache
{
    char pad00[0x12b0];
    uint8_t indices[256];       // 0x12b0

    float Scaleform_Render_GlyphCache_SnapShadowSizeToRamp(float position);
};

float GlyphCache::Scaleform_Render_GlyphCache_SnapShadowSizeToRamp(float screenSize)
{
    uint32_t index = (uint32_t)floorf(screenSize);
    uint32_t value = 0xff;
    if (index <= 0xff)
        value = FontSizeRamp_1[indices[index]];
    return (float)value;
}
}   // namespace ns_Scaleform_Render_GlyphCache_SnapShadowSizeToRamp

// @f4 0x142437200  Scaleform/render/Render_Stroker.h:288
struct Arg1;

#pragma pack(push, 1)
struct Arg1
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned int u10;
	unsigned __int64 u14;
	unsigned int u1c;
};
#pragma pack(pop)

Arg1* Scaleform_Render_StrokeScaler_StretchTo(void*, Arg1* apArg1)
{
	apArg1->u0 = 0x3f800000;
	apArg1->u14 = 0x3f800000;
	apArg1->u8 = 0;
	apArg1->u10 = 0;
	apArg1->u1c = 0;
	return apArg1;
}

// @f4 0x142437220  Scaleform/render/Render_GlyphCache.cpp:705
namespace ns_Scaleform_Render_GlyphCache_TextureLost {
// src: PC_PDB_2019 0x142437220
namespace Scaleform {
typedef unsigned __int64 UPInt;
namespace Render {

class GlyphQueue
{
public:
    void CleanUpTexture(unsigned int textureId);
    char data[0x148];
};


template <class T, int PageSh> class ArrayPagedLH_POD
{
public:
    UPInt GetSize() const { return Size; }
    T& operator[](UPInt i) { return Pages[i >> PageSh][i & ((1 << PageSh) - 1)]; }
    void CutAt(UPInt newSize)
    {
        if (newSize < Size)
            Size = newSize;
    }
    char pad00[0x8];
    UPInt Size;          // +0x08
    UPInt NumPages;      // +0x10
    UPInt MaxPages;      // +0x18
    T** Pages;           // +0x20
};

class GlyphCache
{
public:
    struct UpdateRect
    {
        unsigned int Data[6];
        unsigned int TextureId; // +0x18
    };
    struct TextureSlot
    {
        bool Dirty;               // +0x00 (+0x98)
        char pad01[0x7b];
        unsigned int NumGlyphs;   // +0x7c (+0x114)
    };

    void TextureLost(unsigned int textureId, unsigned int reason);

    char pad0000[0x98];
    TextureSlot Textures[32];                          // +0x98
    GlyphQueue Queue;                                  // +0x1098
    char pad11e0[0x1200 - 0x11e0];
    ArrayPagedLH_POD<UpdateRect, 6> GlyphsToUpdate;    // +0x1200
};

void GlyphCache::TextureLost(unsigned int textureId, unsigned int reason)
{
    Queue.CleanUpTexture(textureId);
    UPInt j = 0;
    for (UPInt i = 0; i < GlyphsToUpdate.GetSize(); ++i)
    {
        if (GlyphsToUpdate[i].TextureId != textureId)
            GlyphsToUpdate[j++] = GlyphsToUpdate[i];
    }
    GlyphsToUpdate.CutAt(j);
    Textures[textureId].Dirty = false;
    Textures[textureId].NumGlyphs = 0;
}

} }
}   // namespace ns_Scaleform_Render_GlyphCache_TextureLost

// @f4 0x142437310  Scaleform/render/Render_GlyphCache.cpp:73
namespace ns_Scaleform_Render_GlyphTextureImage_TextureLost {
struct GlyphTextureImage;

struct GlyphTextureImage
{
	char pad00[0x38];
	unsigned __int64 u38;
	unsigned int u40;
};

void Scaleform_Render_Image_releaseTexture();
void Scaleform_Render_GlyphCache_TextureLost(unsigned __int64, unsigned int, unsigned int);

void Scaleform_Render_GlyphTextureImage_TextureLost(GlyphTextureImage* apThis, unsigned int reason)
{
	Scaleform_Render_Image_releaseTexture();
	Scaleform_Render_GlyphCache_TextureLost(apThis->u38, apThis->u40, (unsigned int)reason);
}
}   // namespace ns_Scaleform_Render_GlyphTextureImage_TextureLost

// @f4 0x142437340  Scaleform/render/Render_Stroker.h:287
// Does nothing (an empty override or callback).
void Scaleform_Render_StrokeScaler_Transform()
{
}

// @f4 0x142437350  Scaleform/render/Render_GlyphCache.cpp:682
namespace ns_Scaleform_Render_GlyphCache_UnlockBuffers {
namespace Scaleform {
namespace Render {
class TextureManager;
class Texture {
    struct VTable {
        void (*beforeUpdate[17])();
        bool (*Update)(Texture*);
    };
    const VTable* Methods;

public:
    bool Update() { return Methods->Update(this); }
};

class Image {
    struct VTable {
        void (*beforeUnmap[18])();
        bool (*Unmap)(Image*);
        void (*beforeGetTexture[2])();
        Texture* (*GetTexture)(Image*, TextureManager*);
    };
    const VTable* Methods;

public:
    bool Unmap() { return Methods->Unmap(this); }
    Texture* GetTexture(TextureManager* manager) { return Methods->GetTexture(this, manager); }
};

struct GlyphTextureMapper {
    enum UpdateMethod { MapTexture, PartialUpdate, WholeImage };

    bool Valid;
    UpdateMethod Method;
    TextureManager* pTextureManager;
    unsigned char mappingState[0x50];
    Image* pRawImage;
    Image* pTextureImage;
    void* pFill;
    bool Mapped;

    void Unmap()
    {
        switch (Method) {
        case MapTexture:
            if (!Mapped)
                return;
            pTextureImage->Unmap();
            break;
        case WholeImage:
            if (!Mapped)
                return;
            pRawImage->Unmap();
            pRawImage->GetTexture(pTextureManager)->Update();
            break;
        default:
            return;
        }
        Mapped = false;
    }
};

class GlyphCacheOwner {
    unsigned char referenceState[8];
public:
    virtual ~GlyphCacheOwner();
};
class GlyphBufferCache {
public:
    virtual void UnlockBuffers() = 0;
};

class GlyphCache : public GlyphCacheOwner, public GlyphBufferCache {
    unsigned char cacheParams[0x68];
    unsigned TextureCount;
    unsigned char textureState[0x14];
    GlyphTextureMapper Textures[32];
    unsigned char updateState[0x148];
    GlyphTextureMapper::UpdateMethod Method;
    unsigned char packingState[0x94];
    struct CacheLock {
        unsigned char queueState[0x10];
        unsigned Flags;
        enum { GlyphCacheLocked = 2 };
    }* pCacheLock;

    void partialUpdateTextures();

public:
    virtual void UnlockBuffers();
};

// src: PC_PDB_2019 0x142437350
void GlyphCache::UnlockBuffers()
{
    if (Method == GlyphTextureMapper::PartialUpdate)
        partialUpdateTextures();
    for (unsigned index = 0; index < TextureCount; ++index)
        Textures[index].Unmap();
    pCacheLock->Flags &= ~CacheLock::GlyphCacheLocked;
}
}
}
}   // namespace ns_Scaleform_Render_GlyphCache_UnlockBuffers

// @f4 0x142437430  Scaleform/render/Render_GlyphCache.cpp:162
namespace ns_Scaleform_Render_GlyphTextureMapper_Unmap {
// src: Scaleform GFx 4.3.28, Src/Render/Render_GlyphCache.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x142437430
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
typedef unsigned long       UInt32;
}
namespace Scaleform {
struct AtomicOpsRawBase
{
};
struct AtomicOpsRaw_4ByteImpl : public AtomicOpsRawBase
{
};
struct AtomicOpsRaw_8ByteImpl : public AtomicOpsRawBase
{
};
template<class O>
struct AtomicOpsRaw_DefImpl : public O
{
};
template<int size>
struct AtomicOpsRaw : public AtomicOpsRawBase { };
template<class C>
class AtomicOps
{
};
template<class T>
class AtomicValueBase
{
};
template<class T>
class AtomicPtr : public AtomicValueBase<T*>
{
};
template<class T>
class AtomicInt : public AtomicValueBase<T>
{
};
}
namespace Scaleform {
enum StatBasicValues
{
    StatGroup_Default              = 0,
    StatGroup_Core                 = 16,
    Stat_Mem                       = StatGroup_Default + 1,
    Stat_Default_Mem               = Stat_Mem + 1,
    StatHeap_Start                 =  StatGroup_Core,
    Stat_MaxId         = 64 << 6,
    Stat_EntryCount    = 512,
    HeapId_Default     = 1
};
enum StatGroup
{
    StatGroup_Renderer             = 1 << 6,
    StatGroup_RenderGen            = 2 << 6,
    StatGroup_GFxFontCache         = 3 << 6,
    StatGroup_GFxMovieData         = 4 << 6,
    StatGroup_GFxMovieView         = 5 << 6,
    StatGroup_GFxRenderCache       = 6 << 6,
    StatGroup_GFxPlayer            = 7 << 6,
    StatGroup_GFxIME               = 8 << 6,
    StatGroup_GFxAmp               = 9 << 6,
    Stat_Image_Mem = Stat_Default_Mem + 1,
    Stat_String_Mem,
    Stat_Debug_Mem,
        Stat_DebugHUD_Mem,
        Stat_DebugTracker_Mem,
        Stat_StatBag_Mem,
};
}
namespace Scaleform {
template<class T>
struct ListNode
{
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
};
}
namespace Scaleform {
class Memory
{
public:
    static MemoryHeap*  __stdcall GetGlobalHeap()                 ;
};
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
}
namespace Scaleform {
template<int SID = Stat_Default_Mem>
class AllocatorBaseLH
{
};
template<class T>
class ConstructorPOD
{
};
template<class T>
class ConstructorMov
{
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH_POD : AllocatorBaseLH<SID>, ConstructorPOD<T> {};
}
namespace Scaleform {
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class ArrayData> class ArrayBase
{
};
}
namespace Scaleform {
template<class T>
class ConstructorPagedPOD : public ConstructorPOD<T>
{
};
template<class T, int SID> struct AllocatorPagedLH_POD : AllocatorBaseLH<SID>, ConstructorPagedPOD<T> {};
template<class T, int PageSh, int PtrPoolInc, class Allocator>
class ArrayPagedBase : public Allocator
{
};
}
namespace Scaleform {
template<class T, class Allocator> class ArrayUnsafeBase
{
};
}
namespace Scaleform {
class RefCountImplCore
{
public:
     virtual ~RefCountImplCore();
};
class RefCountNTSImplCore
{
};
class RefCountImpl : public RefCountImplCore
{
};
class RefCountVImpl : public RefCountImplCore
{
public:
    virtual void      AddRef();
    virtual void      Release();
};
class RefCountNTSImpl : public RefCountNTSImplCore
{
};
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
};
template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat>
{
};
template<class C, int Stat>
class RefCountBaseV : public RefCountBaseStatImpl<RefCountVImpl, Stat>
{
};
template<class C, int Stat>
class RefCountBaseNTS : public RefCountBaseStatImpl<RefCountNTSImpl, Stat>
{
};
template<class C>
class Ptr
{
protected:
    C   *pObject;
public:
    inline C* operator -> ()  const        { return pObject; }
};
}
namespace Scaleform { namespace Render {
template <class T>
class Size
{
};
template <class T>
class RectData
{
};
template <class T>
class Rect : public RectData<T>
{
};
}}
namespace Scaleform { namespace Render {
template <typename T>
class Matrix2x4Data
{
};
template <typename T>
class Matrix2x4 : public Matrix2x4Data<T>
{
};
typedef Matrix2x4<float> Matrix2F;
}}
namespace Scaleform {
enum GStatRenderer
{
    StatRender_Default = StatGroup_Renderer,
    StatRender_Mem,
        StatRender_MeshStaging_Mem,
        StatRender_RenderPipeline_Mem,
        StatRender_MeshCacheMgmt_Mem,
        StatRender_Context_Mem,
        StatRender_NodeData_Mem,
        StatRender_TreeCache_Mem,
        StatRender_TextureManager_Mem,
        StatRender_MatrixPool_Mem,
        StatRender_Text_Mem,
        StatRender_Font_Mem
};
}
namespace Scaleform { namespace Render {
class TextureManager;
class HAL;
}}
namespace Scaleform { namespace Render {
class RenderTargetData;
struct ImageFillMode;
enum ImageTarget
{
    ImageTarget_Any       = 0,
    ImageTarget_X360      = 0x2000,
    ImageTarget_PS3       = 0x3000,
    ImageTarget_Wii       = 0x4000,
    ImageTarget_3DS       = 0x5000,
    ImageTarget_PSVita    = 0x6000,
    ImageTarget_WiiU      = 0x7000,
    ImageTarget_Adreno    = 0x8000,
    ImageTarget_DX11      = 0x9000,
    ImageTarget_Orbis     = 0xA000,
    ImageTarget_Mask      = 0xF000
};
enum ImageStorage
{
    ImageStorage_Linear   = 0,
    ImageStorage_Swizzle  = 0x10000,
    ImageStorage_Tile     = 0x20000,
    ImageStorage_Mask     = 0x30000
};
enum ImageFormat
{
    Image_None          = 0,
    Image_R8G8B8A8      = 1,
    Image_B8G8R8A8      = 2,
    Image_R8G8B8        = 3,
    Image_B8G8R8        = 4,
    Image_A8            = 9,
    Image_R4G4B4A4      = 20,
    Image_DXT1          = 50,
    Image_DXT3          = 51,
    Image_DXT5          = 52,
    Image_BC1           = Image_DXT1,
    Image_BC2           = Image_DXT3,
    Image_BC3           = Image_DXT5,
    Image_BC7,
    Image_PVRTC_RGB_4BPP,
    Image_PVRTC_RGBA_4BPP,
    Image_PVRTC_RGB_2BPP,
    Image_PVRTC_RGBA_2BPP,
    Image_ETC1_RGB_4BPP,
    Image_ETC1_RGBA_8BPP,
    Image_ETC2_RGB,
    Image_ETC2_RGBA,
    Image_ETC2_RGBA1,
    Image_ATCIC,
    Image_ATCICA,
    Image_ATCICI,
    Image_Compressed_Start = Image_DXT1,
    Image_Compressed_End   = Image_ATCICI,
    Image_P8            = 100,
    Image_VideoFormat_Start = 200,
    Image_Y8_U2_V2      = Image_VideoFormat_Start,
    Image_Y8_U2_V2_A8,
    Image_Y4_U2_V2,
    Image_VideoFormat_End = Image_Y4_U2_V2,
    ImageFormat_Mask    = 0xFFF,
    Image_Begin_HWSpecific     = 0x1000,
    Image_X360_R8G8B8A8        = ImageTarget_X360 | Image_R8G8B8A8 | ImageStorage_Tile,
    Image_X360_A8              = ImageTarget_X360 | Image_A8       | ImageStorage_Tile,
    Image_X360_DXT1            = ImageTarget_X360 | Image_DXT1     | ImageStorage_Tile,
    Image_X360_DXT3            = ImageTarget_X360 | Image_DXT3     | ImageStorage_Tile,
    Image_X360_DXT5            = ImageTarget_X360 | Image_DXT5     | ImageStorage_Tile,
    Image_PS3_R8G8B8A8_SZ      = ImageTarget_PS3 | Image_R8G8B8A8 | ImageStorage_Swizzle,
    Image_PS3_A8_SZ            = ImageTarget_PS3 | Image_A8       | ImageStorage_Swizzle,
    Image_PS3_A8R8G8B8         = ImageTarget_PS3 | Image_R8G8B8A8,
    Image_PS3_R8G8B8           = ImageTarget_PS3 | Image_R8G8B8,
    Image_PS3_A8               = ImageTarget_PS3 | Image_A8,
    Image_PS3_DXT1             = ImageTarget_PS3 | Image_DXT1,
    Image_PS3_DXT3             = ImageTarget_PS3 | Image_DXT3,
    Image_PS3_DXT5             = ImageTarget_PS3 | Image_DXT5,
    Image_Wii_R8G8B8A8         = ImageTarget_Wii | Image_R8G8B8A8 | ImageStorage_Tile,
    Image_Wii_A8               = ImageTarget_Wii | Image_A8       | ImageStorage_Tile,
    Image_Wii_DXT1             = ImageTarget_Wii | Image_DXT1,
    Image_3DS_R8G8B8A8         = ImageTarget_3DS | Image_R8G8B8A8       | ImageStorage_Swizzle,
    Image_3DS_R8G8B8           = ImageTarget_3DS | Image_B8G8R8         | ImageStorage_Swizzle,
    Image_3DS_A8               = ImageTarget_3DS | Image_A8             | ImageStorage_Swizzle,
    Image_3DS_ETC1             = ImageTarget_3DS | Image_ETC1_RGB_4BPP  | ImageStorage_Tile,
    Image_3DS_ETC1_RGBA        = ImageTarget_3DS | Image_ETC1_RGBA_8BPP | ImageStorage_Tile,
    Image_PSVita_DXT1             = ImageTarget_PSVita | Image_DXT1            | ImageStorage_Swizzle,
    Image_PSVita_DXT3             = ImageTarget_PSVita | Image_DXT3            | ImageStorage_Swizzle,
    Image_PSVita_DXT5             = ImageTarget_PSVita | Image_DXT5            | ImageStorage_Swizzle,
    Image_WiiU_DXT1               = ImageTarget_WiiU   | Image_DXT1            | ImageStorage_Swizzle,
    Image_WiiU_DXT3               = ImageTarget_WiiU   | Image_DXT3            | ImageStorage_Swizzle,
    Image_WiiU_DXT5               = ImageTarget_WiiU   | Image_DXT5            | ImageStorage_Swizzle,
    Image_Orbis_BC1             = ImageTarget_Orbis    | Image_BC1            | ImageStorage_Tile,
    Image_Orbis_BC2             = ImageTarget_Orbis    | Image_BC2            | ImageStorage_Tile,
    Image_Orbis_BC3             = ImageTarget_Orbis    | Image_BC3            | ImageStorage_Tile,
    Image_Orbis_BC7             = ImageTarget_Orbis    | Image_BC7            | ImageStorage_Tile,
    ImageFormat_Convertible = 0x100000,
    Image_Conv_R8G8B8A8     = Image_R8G8B8A8 | ImageFormat_Convertible,
    Image_Conv_B8G8R8A8     = Image_B8G8R8A8 | ImageFormat_Convertible,
    Image_Conv_A8           = Image_A8 | ImageFormat_Convertible,
};
typedef Size<UInt32> ImageSize;
typedef Rect<UInt32> ImageRect;
struct ImagePlane
{
    UInt32      Width, Height;
    UPInt       Pitch;
    UPInt       DataSize;
    UByte*      pData;
};
class Palette
{
};
class ImageData
{
public:
    ImageFormat Format;
    unsigned    Use;
    UByte       Flags;
    ImagePlane* pPlanes;
    Ptr<Palette> pPalette;
private:
    ImagePlane  Plane0;
};
class Image;
class Texture : public RefCountBase<Texture, StatRender_TextureManager_Mem>, public ListNode<Texture>
{
public:
    virtual bool            Initialize() = 0;
    virtual bool            IsValid() const = 0;
    virtual Image*          GetImage() const = 0;
    virtual ImageFormat     GetFormat() const = 0;
    virtual ImageFormat     GetImageFormat() const;
    virtual ImageSize       GetTextureSize(unsigned plane =0) const = 0;
    virtual void            GetUVGenMatrix(Matrix2F* mat) const;
    virtual void            ImageLost();
    virtual void            LoseManager();
    virtual void            LoseTextureData();
    virtual void            ReleaseHWTextures(bool staging = true) = 0;
    virtual void            ApplyTexture(unsigned stageIndex, const ImageFillMode& fm) = 0;
    virtual bool            Map(ImageData* pdata, unsigned mipLevel = 0, unsigned levelCount = 0);
    virtual bool            Unmap();
    virtual bool            UpdateRenderTargetData(Render::RenderTargetData*, Render::HAL* = 0) ;
    virtual bool            UpdateStagingData(Render::RenderTargetData*) ;
    virtual bool            Update();
};
class ImageUpdate;
class ImageUpdateSync
{
};
class ImageBase : public RefCountBaseV<Image, Stat_Image_Mem>
{
public:
    enum ImageType
    {
        Type_ImageBase,
        Type_Image,
        Type_RawImage,
        Type_GradientImage,
        Type_TextureImage,
        Type_SubImage,
        Type_DrawableImage,
        Type_Other
    };
    virtual ImageType       GetImageType() const  ;
    virtual ImageFormat     GetFormat() const   = 0;
    virtual ImageSize       GetSize() const     = 0;
    virtual ImageRect       GetRect() const ;
    virtual unsigned        GetMipmapCount() const = 0;
    typedef void (__stdcall *  CopyScanlineFunc)(UByte* pd, const UByte* ps, UPInt size,
                                                  Palette* psrcColorMap, void* arg);
    static void __stdcall  CopyScanlineDefault(UByte* pd, const UByte* ps,
                                                UPInt size, Palette*, void*);
    virtual bool    Decode(ImageData* pdest, CopyScanlineFunc copyScanline = CopyScanlineDefault,
                           void* arg = 0) const;
    virtual Image* GetAsImage() = 0;
    virtual bool IsDelegate() const ;
};
class Image : public ImageBase
{
public:
    virtual Image*          CreateSubImage(const ImageRect& rect,
                                           MemoryHeap* pheap = Memory::GetGlobalHeap());
    virtual unsigned        GetUse() const = 0;
    virtual void            SetMatrix(const Matrix2F& mat, MemoryHeap* heap = 0);
    virtual void            GetMatrix(Matrix2F* mat) const;
    virtual void            SetMatrixInverse(const Matrix2F& mat, MemoryHeap* heap = 0);
    virtual bool            GetMatrixInverse(Matrix2F* mat) const;
    virtual bool            Map(ImageData* pdata, unsigned levelIndex = 0, unsigned levelCount = 0);
    virtual bool            Unmap() ;
    virtual bool    Update();
    virtual bool   Update(ImageUpdate* pupdate);
    virtual Texture*        GetTexture(TextureManager* pmanager);
};
class RawImage : public Image
{
};
class TextureImage : public Image
{
};
}}
namespace Scaleform { namespace Render { namespace ContextImpl {
class Entry
{
};
}}}
namespace Scaleform { namespace Render {
class PrimitiveFill : public RefCountBaseNTS<PrimitiveFill, StatRender_TreeCache_Mem>
{
};
class CacheBase
{
};
}}
namespace Scaleform { namespace Render {
class GlyphCache;
}}
namespace Scaleform { namespace Render {
class TessBase
{
};
}}
namespace Scaleform { namespace Render {
class GlyphCacheConfig
{
};
}}
namespace Scaleform { namespace Render {
class StrokerTypes
{
};
}}
namespace Scaleform { namespace Render {
class GlyphTextureImage : public TextureImage
{
};
class GlyphTextureMapper
{
public:
    bool        Unmap();
private:
    bool                    Valid;
    unsigned                Method;
    TextureManager*         pTexMan;
    GlyphCache*             pCache;
    unsigned                TextureId;
    ImageData               Data;
    Ptr<RawImage>           pRawImg;
    Ptr<GlyphTextureImage>  pTexImg;
    Ptr<PrimitiveFill>      pFill;
    bool                    Mapped;
};
class GlyphCache : public RefCountBase<GlyphCache, Stat_Default_Mem>,
                   public CacheBase, public GlyphCacheConfig
{
public:
    enum TextureUpdateMethod
    {
        TU_DirectMap,
        TU_MultipleUpdate,
        TU_WholeImage
    };
};
}}
namespace Scaleform { namespace Render {
bool GlyphTextureMapper::Unmap()
{
    bool ret = false;
    switch(Method)
    {
    case GlyphCache::TU_DirectMap:
        ((void)0);
        if (Mapped)
        {
            ret = pTexImg->Unmap();
            Mapped = false;
        }
        break;
    case GlyphCache::TU_MultipleUpdate:
        ((void)0);
        break;
    case GlyphCache::TU_WholeImage:
        ((void)0);
        if (Mapped)
        {
            ret = pRawImg->Unmap();
            Texture* tex = pRawImg->GetTexture(pTexMan);
            tex->Update();
            Mapped = false;
        }
        break;
    }
    return ret;
}
}}
}   // namespace ns_Scaleform_Render_GlyphTextureMapper_Unmap

// @f4 0x1424374c0  Scaleform/render/Render_GlyphCache.cpp:762
namespace ns_Scaleform_Render_GlyphCache_UnpinAllSlots {
extern "C" void __fastcall Scaleform_Render_GlyphQueue_UnpinAllSlots(void* p);

struct Slot {
    uint64_t pad0;
    Slot* pPrev;
    Slot* pNext;
    uint64_t pad18;
    uint32_t flags;
};

struct List {
    Slot* pPrev;
    Slot* pNext;
    Slot* GetNull() {
        return this ? reinterpret_cast<Slot*>(reinterpret_cast<uint8_t*>(this) - 8) : 0;
    }
    void Clear() {
        Slot* n = GetNull();
        pPrev = n;
        pNext = n;
    }
};

struct GlyphCache {
    uint8_t pad0[0x1098];
    uint8_t f1098[0x1a8];
    List list1;
    List list2;
    void UnpinAllSlots();
};

// Unpins all cached glyph slots and clears both pinned slot lists.
// src: PC_PDB_2019 0x1424374c0
void GlyphCache::UnpinAllSlots() {
    for (Slot* s = list1.pNext; s != list1.GetNull(); s = s->pNext) {
        s->flags &= ~6u;
    }
    for (Slot* s = list2.pNext; s != list2.GetNull(); s = s->pNext) {
        s->flags &= ~6u;
    }
    list1.Clear();
    list2.Clear();
    Scaleform_Render_GlyphQueue_UnpinAllSlots(f1098);
}
}   // namespace ns_Scaleform_Render_GlyphCache_UnpinAllSlots

// @f4 0x142437550  Scaleform/render/Render_GlyphCache.cpp:197
namespace ns_Scaleform_Render_GlyphTextureMapper_Update {
struct Texture
{
    virtual void unk00();
    virtual void Initialize();
    virtual void IsValid();
    virtual void GetImage();
    virtual void GetFormat();
    virtual void GetImageFormat();
    virtual void GetTextureSize();
    virtual void GetUVGenMatrix();
    virtual void ImageLost();
    virtual void LoseManager();
    virtual void LoseTextureData();
    virtual void ReleaseHWTextures();
    virtual void ApplyTexture();
    virtual void Map();
    virtual void Unmap();
    virtual void UpdateRenderTargetData();
    virtual void UpdateStagingData();
    virtual void unk88();
    virtual bool unk90(void* data, uint32_t index, uint32_t flags);
};

struct Image
{
    virtual void unk00();
    virtual void AddRef();
    virtual void Release();
    virtual void GetImageType();
    virtual void GetFormat();
    virtual void GetSize();
    virtual void GetRect();
    virtual void GetMipmapCount();
    virtual void Decode();
    virtual void GetAsImage();
    virtual void IsDelegate();
    virtual void CreateSubImage();
    virtual void GetUse();
    virtual void SetMatrix();
    virtual void GetMatrix();
    virtual void SetMatrixInverse();
    virtual void GetMatrixInverse();
    virtual void Map();
    virtual void Unmap();
    virtual void unk98();
    virtual void unka0();
    virtual Texture* GetTexture(void* key);
};

struct GlyphTextureMapper
{
    uint8_t unk00[4];
    uint32_t Method;
    void* pTexMan;
    uint8_t unk10[0x58];
    Image* pTexImg;
    bool Update(void* data, uint32_t index);
};

bool GlyphTextureMapper::Update(void* updates, uint32_t count)
{
    if (Method == 1)
    {
        Texture* target = pTexImg->GetTexture(pTexMan);
        if (!target)
            return false;
        return target->unk90(updates, count, 0);
    }
    return false;
}
}   // namespace ns_Scaleform_Render_GlyphTextureMapper_Update

// @f4 0x1424375b0  Scaleform/render/Render_GlyphCache.h:259
namespace ns_Scaleform_Render_GlyphCache_EvictNotifier_UpdatePinList {
class PinnedArrayAllocator;
void Scaleform_Render_GlyphCache_UpdatePinList(PinnedArrayAllocator* allocator);

class EvictNotifier
{
public:
    void Scaleform_Render_GlyphCache_EvictNotifier_UpdatePinList();

private:
    const void* vtable;
    PinnedArrayAllocator* pCache;
};

void EvictNotifier::Scaleform_Render_GlyphCache_EvictNotifier_UpdatePinList()
{
    Scaleform_Render_GlyphCache_UpdatePinList(pCache);
}
}   // namespace ns_Scaleform_Render_GlyphCache_EvictNotifier_UpdatePinList

// @f4 0x1424375c0  Scaleform/render/Render_GlyphCache.cpp:813
namespace ns_Scaleform_Render_GlyphCache_UpdatePinList {
namespace Scaleform
{
	template <class T>
	struct ListNode
	{
		T* pPrev;  // 00
		T* pNext;  // 08

		void RemoveNode()
		{
			pPrev->pNext = pNext;
			pNext->pPrev = pPrev;
		}
	};

	template <class T>
	class List
	{
	public:
		T* GetFirst() const { return root.pNext; }
		bool IsNull(const T* a_node) const { return a_node == static_cast<const T*>(&root); }

		static void Remove(T* a_node)
		{
			a_node->RemoveNode();
			a_node->pPrev = reinterpret_cast<T*>(-1);
			a_node->pNext = reinterpret_cast<T*>(-1);
		}

		ListNode<T> root;
	};

	class CachedEntryBase
	{
	public:
		virtual ~CachedEntryBase();
	};

	class CachedEntry : public CachedEntryBase, public ListNode<CachedEntry>
	{
	public:
		int32_t Scaleform_Render_TextMeshProvider_GetMeshUseStatus();  // use state
		void Scaleform_Render_TextMeshProvider_UnpinSlots();      // release resources

		uint64_t unk18;  // 18
		uint32_t flags;  // 20
	};

	// src: reasoned - drops every cached entry whose state is below 4; true when any was removed.
	class EntryCache
	{
	public:
		bool Scaleform_Render_GlyphCache_UpdatePinList();

		uint8_t           unk0000[0x1250];
		List<CachedEntry> entries;  // 1250
	};

	bool EntryCache::Scaleform_Render_GlyphCache_UpdatePinList()
	{
		bool removed = false;
		CachedEntry* entry = entries.GetFirst();
		while (!entries.IsNull(entry)) {
			CachedEntry* next = entry->pNext;
			if (entry->Scaleform_Render_TextMeshProvider_GetMeshUseStatus() < 4) {
				entry->flags &= ~4u;
				entry->Scaleform_Render_TextMeshProvider_UnpinSlots();
				List<CachedEntry>::Remove(entry);
				removed = true;
			}
			entry = next;
		}
		return removed;
	}
}
}   // namespace ns_Scaleform_Render_GlyphCache_UpdatePinList

// @f4 0x142437670  Scaleform/kernel/sf_arraypaged.h:394
namespace ns_Scaleform_ArrayPagedBase_acquireDataPtr_GlyphCache {
extern "C" void Scaleform_ArrayPagedBase_allocatePage_GlyphCache(void* self, uint64_t index);

struct Scaleform_ArrayPagedBase_acquireDataPtr_GlyphCache_Struct {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t* unk20;
};

extern "C" void* Scaleform_ArrayPagedBase_acquireDataPtr_GlyphCache(Scaleform_ArrayPagedBase_acquireDataPtr_GlyphCache_Struct* self)
{
    uint64_t index = self->unk08 >> 6;
    if (index >= self->unk10) {
        Scaleform_ArrayPagedBase_allocatePage_GlyphCache(self, index);
    }
    uint64_t offset = (self->unk08 & 0x3F) * 0x1C;
    return reinterpret_cast<uint8_t*>(self->unk20[index]) + offset;
}
}   // namespace ns_Scaleform_ArrayPagedBase_acquireDataPtr_GlyphCache

// @f4 0x142437e70  Scaleform/render/Render_GlyphCache.cpp:743
namespace ns_Scaleform_Render_GlyphCache_allocateGlyph {
struct GlyphCache;

struct GlyphQueue
{
	char data[0x8];
};

struct GlyphCache
{
	char pad00[0x1098];
	GlyphQueue k1098;
};

unsigned __int64 Scaleform_Render_GlyphQueue_AllocateGlyph(void*, unsigned __int64, unsigned int, unsigned int);
unsigned __int64 Scaleform_Render_GlyphQueue_CreateNotifier(void*, unsigned __int64, unsigned __int64);
void Scaleform_Render_TextMeshProvider_AddNotifier(unsigned __int64, unsigned __int64);

unsigned __int64 Scaleform_Render_GlyphCache_allocateGlyph(GlyphCache* apThis, unsigned __int64 tm, unsigned __int64 gp, unsigned int w, unsigned int h)
{
	unsigned __int64 allocateGlyph = Scaleform_Render_GlyphQueue_AllocateGlyph(&apThis->k1098, gp, (unsigned int)w, (unsigned int)h);
	if (allocateGlyph)
	{
	unsigned __int64 createNotifier = Scaleform_Render_GlyphQueue_CreateNotifier(&apThis->k1098, allocateGlyph, tm);
	Scaleform_Render_TextMeshProvider_AddNotifier(tm, createNotifier);
	}
	return allocateGlyph;
}
}   // namespace ns_Scaleform_Render_GlyphCache_allocateGlyph

// @f4 0x142437ee0  Scaleform/kernel/sf_arraypaged.h:372
namespace ns_Scaleform_ArrayPagedBase_allocatePage_GlyphCache {
namespace Scaleform {
struct AllocInfo {
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};
class MemoryHeap {
public:
    virtual void VUnk000();
    virtual void VUnk001();
    virtual void VUnk002();
    virtual void VUnk003();
    virtual void VUnk004();
    virtual void VUnk005();
    virtual void VUnk006();
    virtual void VUnk007();
    virtual void VUnk008();
    virtual void VUnk009();
    virtual void VUnk010();
    virtual void* Realloc(void* oldPtr, size_t newSize);
    virtual void VUnk012();
    virtual void VUnk013();
    virtual void* AllocAutoHeap(const void* thisPtr, size_t size, const AllocInfo* info);
};
}
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Scaleform::Memory::pGlobalHeap

namespace Scaleform {
template <class T, int SID>
class AllocatorPagedLH_POD {
public:
    static void* Alloc(const void* pheapAddr, size_t size) { AllocInfo info(SID); return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(pheapAddr, size, &info); }
    static void* Realloc(void* p, size_t newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
};

template <class T, int PageSh, int PtrPoolInc, class Allocator>
class ArrayPagedBase : public Allocator {
public:
    enum { PageSize = 1 << PageSh };
    void allocatePage(size_t nb);
    uint64_t pad00;
    size_t Size;       // 08
    size_t NumPages;   // 10
    size_t MaxPages;   // 18
    T** Pages;         // 20
};

namespace Render {
class GlyphCache {
public:
    struct UpdateRect {
        uint32_t m_data[7];
    };
};
}
}

// src: PC_PDB_2019 0x142437ee0
template <>
void Scaleform::ArrayPagedBase<Scaleform::Render::GlyphCache::UpdateRect, 6, 16, Scaleform::AllocatorPagedLH_POD<Scaleform::Render::GlyphCache::UpdateRect, 2> >::allocatePage(size_t nb) {
    typedef Scaleform::Render::GlyphCache::UpdateRect T;
    typedef Scaleform::AllocatorPagedLH_POD<T, 2> Allocator;
    if (nb >= MaxPages) {
        if (Pages)
            Pages = static_cast<T**>(Allocator::Realloc(Pages, (MaxPages + 16) * sizeof(T*)));
        else
            Pages = static_cast<T**>(Allocator::Alloc(this, 16 * sizeof(T*)));
        MaxPages += 16;
    }
    Pages[nb] = static_cast<T*>(Allocator::Alloc(this, PageSize * sizeof(T)));
    NumPages++;
}
}   // namespace ns_Scaleform_ArrayPagedBase_allocatePage_GlyphCache

// @f4 0x142437f80  Scaleform/render/Render_GlyphCache.cpp:2127
uint64_t Scaleform_Render_GlyphCache_LogWarning(uint64_t, uint64_t);

extern unsigned char str_Warning_Increase_raster_glyph_cache_capa[];

void Scaleform_Render_GlyphCache_cacheFullWarning(uint64_t self)
{
    const uint8_t value1 = *reinterpret_cast<const uint8_t*>(self + 0x1c94);
    if (value1 == 0) {
        return;
    }
    Scaleform_Render_GlyphCache_LogWarning(self, reinterpret_cast<uintptr_t>(str_Warning_Increase_raster_glyph_cache_capa));
    *reinterpret_cast<uint8_t*>(self + 0x1c94) = 0;
    return;
}

// @f4 0x142437fb0  Scaleform/render/Render_GlyphCache.cpp:2146
namespace ns_Scaleform_Render_GlyphCache_checkInitialization {
class HAL {
public:
    virtual void v00();
    virtual void initHAL();
    virtual void initMatrices();
    virtual void shutdownHAL();
    virtual bool IsReady();
};

struct GlyphCache;
void Scaleform_Render_GlyphCache_initialize(GlyphCache* resource);

struct GlyphCache {
    bool Scaleform_Render_GlyphCache_checkInitialization();

    uint8_t unk00[0x60];
    HAL* check;
    uint8_t unk68[0x1270 - 0x68];
    void* resource;
};

// Creates the resource once its source is ready; true when it exists.
bool GlyphCache::Scaleform_Render_GlyphCache_checkInitialization() {
    if (!resource) {
        if (!check || !check->IsReady()) {
            return false;
        }
        Scaleform_Render_GlyphCache_initialize(this);
    }
    return resource != 0;
}
}   // namespace ns_Scaleform_Render_GlyphCache_checkInitialization

// @f4 0x142438df0  Scaleform/render/Render_GlyphCache.cpp:565
void memcpy_2(uint64_t, uint64_t, uint64_t);

void Scaleform_Render_GlyphCache_copyImageData(uint64_t self,int64_t pl,int64_t data,uint32_t pitch,uint32_t dstX,
                  int dstY,uint32_t w,uint32_t h)

{
  uint32_t index;

  index = 0;
  if (h != 0) {
    do {
      memcpy_2((uint64_t)((uint64_t)(index + dstY) * *(int64_t *)(pl + 8) +
                          (uint64_t)dstX + *(int64_t *)(pl + 0x18)),(uint64_t)(data),(uint64_t)(w));
      index = index + 1;
      data = data + (uint64_t)pitch;
    } while (index < h);
  }
  return;
}

// @f4 0x142438e90  Scaleform/render/Render_GlyphCache.cpp:1867
namespace ns_Scaleform_Render_GlyphCache_createShadowFromRaster {
// src: Scaleform GFx 4.3.28, Src/Render/Render_GlyphCache.cpp, GlyphCache::createShadowFromRaster
// src: PC_PDB_2019 0x142438e90

extern "C" float ceilf(float);

namespace Scaleform {

typedef size_t UPInt;
typedef unsigned char UByte;
typedef short SInt16;

template<class T> class ArrayLH_POD
{
public:
    T*    Data;
    UPInt Size;
    UPInt Policy;

    void Scaleform_ArrayData_Resize_uchar_AllocatorLH_POD(UPInt newSize);

    UPInt GetSize() const { return Size; }
    void Resize(UPInt newSize) { Scaleform_ArrayData_Resize_uchar_AllocatorLH_POD(newSize); }
    T& operator[](UPInt index) { return Data[index]; }
    const T& operator[](UPInt index) const { return Data[index]; }
    const ArrayLH_POD& operator=(const ArrayLH_POD& a)
    {
        Resize(a.GetSize());
        for (UPInt i = 0; i < Size; i++)
            *(Data + i) = a[i];
        return *this;
    }
};

namespace Render {

struct GlyphParam
{
    void*          pFont;
    unsigned short GlyphIndex;
    unsigned short FontSize;
    unsigned short Flags;
    unsigned short BlurX;
    unsigned short BlurY;
    unsigned short BlurStrength;

    enum { KnockOut = 0x0020 };

    float GetFontSize()     const { return float(FontSize) / 16.0f; }
    bool  IsKnockOut()      const { return (Flags & KnockOut) != 0; }
    float GetBlurX()        const { return float(BlurX) / 16.0f; }
    float GetBlurY()        const { return float(BlurY) / 16.0f; }
    float GetBlurStrength() const { return float(BlurStrength) / 16.0f; }
};

struct Point16 { SInt16 x, y; };

struct GlyphNode
{
    GlyphParam Param;
    void*      pSlot;
    GlyphNode* pNext;
    GlyphNode* pNex2;
    unsigned short mRect[4];
    Point16    Origin;
    float      Scale;
};

struct GlyphRaster
{
    void*                 vtbl;
    int                   RefCount;
    ArrayLH_POD<UByte>    Raster;
    unsigned              Width;
    unsigned              Height;
    int                   OriginX;
    int                   OriginY;
    unsigned              HintedSize;
};

struct GlyphRunData
{
    char  Head[224];
    float HeightRatio;
};

struct TextNotifier;

class TextMeshProvider
{
public:
    void Scaleform_Render_TextMeshProvider_AddNotifier(TextNotifier* n);
    void AddNotifier(TextNotifier* n) { Scaleform_Render_TextMeshProvider_AddNotifier(n); }
};

struct GlyphQueue
{
    GlyphNode*    Scaleform_Render_GlyphQueue_AllocateGlyph(const GlyphParam& gp, unsigned w, unsigned h);
    TextNotifier* Scaleform_Render_GlyphQueue_CreateNotifier(GlyphNode* node, TextMeshProvider* tm);
    GlyphNode*    AllocateGlyph(const GlyphParam& gp, unsigned w, unsigned h) { return Scaleform_Render_GlyphQueue_AllocateGlyph(gp, w, h); }
    TextNotifier* CreateNotifier(GlyphNode* node, TextMeshProvider* tm) { return Scaleform_Render_GlyphQueue_CreateNotifier(node, tm); }
};

enum ResizeImageType { ResizeNone, ResizeRgbToRgb, ResizeRgbaToRgba, ResizeRgbToRgba, ResizeGray };
void ResizeImageBilinear(UByte* pdest, int dw, int dh, int dpitch,
                         const UByte* psrc, int sw, int sh, int spitch, ResizeImageType type);

class GlyphCache
{
public:
    enum RasResult { Res_Success, Res_CacheFull = 5 };

    char     Head0[0x84];
    unsigned MaxSlotHeight;
    unsigned SlotPadding;
    char     Head1[0x94 - 0x8c];
    float    ShadowQuality;
    char     Head2[0x1098 - 0x98];
    GlyphQueue Queue;
    char     Head3[0x13b0 - 0x1098 - sizeof(GlyphQueue)];
    int      Result;
    char     Head4[0x1aa8 - 0x13b4];
    ArrayLH_POD<UByte> RasterData;
    ArrayLH_POD<UByte> RasterDataSrc;
    ArrayLH_POD<UByte> KnockOutCopy;
    unsigned RasterPitch;
    char     Head5[0x1c90 - 0x1af4];
    unsigned RasterizationCount;
    bool     RasterCacheWarning;

    void LogWarning(const char* msg);
    void Scaleform_Render_GlyphCache_LogWarning(const char* msg);
    void recursiveBlur(UByte* img, unsigned imgPitch, unsigned x, unsigned y, unsigned w, unsigned h, float rx, float ry);
    void strengthenImage(UByte* img, unsigned imgPitch, unsigned x, unsigned y, unsigned w, unsigned h, float ratio, int bias);
    bool updateTextureGlyph(const GlyphNode* node);
    void Scaleform_Render_GlyphCache_recursiveBlur(UByte* img, unsigned imgPitch, unsigned x, unsigned y, unsigned w, unsigned h, float rx, float ry);
    void Scaleform_Render_GlyphCache_strengthenImage(UByte* img, unsigned imgPitch, unsigned x, unsigned y, unsigned w, unsigned h, float ratio, int bias);
    bool Scaleform_Render_GlyphCache_updateTextureGlyph(const GlyphNode* node);

    void cacheFullWarning()
    {
        if (RasterCacheWarning)
        {
            Scaleform_Render_GlyphCache_LogWarning("Warning: Increase raster glyph cache capacity - see GlyphCacheParams");
            RasterCacheWarning = false;
        }
    }
    GlyphNode* allocateGlyph(TextMeshProvider* tm, const GlyphParam& gp, unsigned w, unsigned h)
    {
        GlyphNode* node = Queue.AllocateGlyph(gp, w, h);
        if (node)
        {
            tm->AddNotifier(Queue.CreateNotifier(node, tm));
        }
        return node;
    }
    void knockOut(UByte* raster)
    {
        const UByte* src = &KnockOutCopy[0];
        UByte* dst = raster;

        for (UPInt i = 0; i < KnockOutCopy.GetSize(); ++i)
        {
            unsigned s = 255 - *src++;
            unsigned d = *dst;
            *dst++ = UByte((s * d + 255) >> 8);
        }
    }

    GlyphNode* createShadowFromRaster(GlyphRunData& data, TextMeshProvider* tm, const GlyphParam& gp, float screenSize, const GlyphRaster* ras);
};

GlyphNode* GlyphCache::createShadowFromRaster(GlyphRunData& data, TextMeshProvider* tm, const GlyphParam& gp, float screenSize, const GlyphRaster* ras)
{
    float k = gp.GetFontSize() / screenSize;
    float blurX = gp.GetBlurX() * k * data.HeightRatio;
    float blurY = gp.GetBlurY() * k * data.HeightRatio;

    float maxH = float(MaxSlotHeight) * ShadowQuality - float(2*SlotPadding);

    float rasterScale = 1;
    float h = float(ras->Height + 2*blurY);

    if (h >= maxH)
    {
        k = maxH / h;
        blurX *= k;
        blurY *= k;
        rasterScale = k;
    }

    int intBlurX = int(ceilf(blurX));
    int intBlurY = int(ceilf(blurY));

    int padX = SlotPadding + intBlurX;
    int padY = SlotPadding + intBlurY;

    unsigned imgW = ras->Width  + 2*padX + 1;
    unsigned imgH = ras->Height + 2*padY + 1;

    unsigned imgWs = unsigned(ceilf(float(imgW) * rasterScale));
    unsigned imgHs = unsigned(ceilf(float(imgH) * rasterScale));

    if (imgHs > MaxSlotHeight)
        imgHs = MaxSlotHeight;

    GlyphNode* node = allocateGlyph(tm, gp, imgWs, imgHs);
    if (node == 0)
    {
        Result = Res_CacheFull;
        cacheFullWarning();
        return 0;
    }

    node->Origin.x = SInt16(float(-ras->OriginX*16 - padX*16) * imgWs / imgW);
    node->Origin.y = SInt16(float(-ras->OriginY*16 - padY*16) * imgHs / imgH);
    node->Scale = (float(imgH) / float(imgHs) + float(imgW) / float(imgWs)) / 2;

    RasterDataSrc.Resize(imgW * imgH);

    RasterData.Resize(imgWs * imgHs);
    RasterPitch = imgWs;

    memset(&RasterDataSrc[0], 0, imgW * imgH);

    if (imgW > 1 && imgH > 1)
    {
        unsigned y;
        for (y = 0; y < ras->Height && y+padY < imgH; ++y)
        {
            memcpy(&RasterDataSrc[(y+padY)*imgW + padX], &ras->Raster[y*ras->Width], ras->Width);
        }

        int bias = 0;
        int imgX = 0;
        int imgY = 0;
        if (gp.IsKnockOut())
            KnockOutCopy = RasterDataSrc;

        if (blurX > 0 || blurY > 0)
        {
            Scaleform_Render_GlyphCache_recursiveBlur(&RasterDataSrc[0], imgW, imgX, imgY, imgW, imgH, blurX, blurY);
            bias = 8;
        }

        Scaleform_Render_GlyphCache_strengthenImage(&RasterDataSrc[0], imgW, imgX, imgY, imgW, imgH,
                      gp.GetBlurStrength(), (gp.GetBlurStrength() <= 1) ? 0 : bias);

        if (gp.IsKnockOut())
            knockOut(&RasterDataSrc[0]);
    }

    if (imgH == imgHs && imgW == imgWs)
    {
        RasterData = RasterDataSrc;
    }
    else
    {
        memset(&RasterData[0], 0, imgWs * imgHs);
        ResizeImageBilinear(&RasterData[0], imgWs, imgHs, imgWs,
                            &RasterDataSrc[0], imgW, imgH, imgW,
                            ResizeGray);
    }

    Scaleform_Render_GlyphCache_updateTextureGlyph(node);
    ++RasterizationCount;
    return node;
}

}}
}   // namespace ns_Scaleform_Render_GlyphCache_createShadowFromRaster

// @f4 0x142439520  Scaleform/kernel/sf_listalloc.h:180
namespace ns_Scaleform_ListAllocBase_freeMem_GlyphNode {
extern "C" void* Scaleform_Memory_pGlobalHeap;

extern "C" void Scaleform_ListAllocBase_freeMem_GlyphNode(void* self)
{
    void* node = *static_cast<void**>(self);
    if (node != nullptr) {
        do {
            void* obj = Scaleform_Memory_pGlobalHeap;
            void* next = *reinterpret_cast<void**>(static_cast<uint8_t*>(node) + 0x1fc0);
            void** vtable = *static_cast<void***>(obj);
            typedef void (*Fn)(void*, void*);
            Fn fn = reinterpret_cast<Fn>(vtable[0x60 / 8]);
            fn(obj, node);
            node = next;
        } while (node != nullptr);
    }
}
}   // namespace ns_Scaleform_ListAllocBase_freeMem_GlyphNode

// @f4 0x142439560  Scaleform/kernel/sf_listalloc.h:180
namespace ns_Scaleform_ListAllocBase_freeMem_GlyphSlot {
extern "C" void* Scaleform_Memory_pGlobalHeap;

extern "C" void Scaleform_ListAllocBase_freeMem_GlyphSlot(void* self)
{
    void* node = *static_cast<void**>(self);
    if (node != nullptr) {
        do {
            void* obj = Scaleform_Memory_pGlobalHeap;
            void* next = *reinterpret_cast<void**>(static_cast<uint8_t*>(node) + 0x3398);
            void** vtable = *static_cast<void***>(obj);
            typedef void (*Fn)(void*, void*);
            Fn fn = reinterpret_cast<Fn>(vtable[0x60 / 8]);
            fn(obj, node);
            node = next;
        } while (node != nullptr);
    }
}
}   // namespace ns_Scaleform_ListAllocBase_freeMem_GlyphSlot

// @f4 0x1424395a0  Scaleform/kernel/sf_listalloc.h:180
namespace ns_Scaleform_ListAllocBase_freeMem_TextNotifier {
struct Node
{
    uint8_t unknown000[0xfe0];
    Node* next;
};

struct MemoryHeap
{
    virtual void unknown000() = 0;
    virtual void CreateArena() = 0;
    virtual void DestroyArena() = 0;
    virtual void ArenaIsEmpty() = 0;
    virtual void CreateHeap() = 0;
    virtual void SetLimitHandler() = 0;
    virtual void SetLimit() = 0;
    virtual void AddRef() = 0;
    virtual void Release() = 0;
    virtual void unknown048() = 0;
    virtual void unknown050() = 0;
    virtual void Realloc() = 0;
    virtual void Free(Node* node) = 0;
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

void Scaleform_ListAllocBase_freeMem_TextNotifier(Node** object)
{
    Node* current = *object;
    if (current == NULL)
        return;
    Node* next;
    do
    {
        MemoryHeap* iface = Scaleform_Memory_pGlobalHeap;
        next = current->next;
        iface->Free(current);
        current = next;
    } while (next != NULL);
}
}   // namespace ns_Scaleform_ListAllocBase_freeMem_TextNotifier

// @f4 0x142439850  Scaleform/render/Render_GlyphCache.cpp:1641
namespace ns_Scaleform_Render_GlyphCache_getPrerasterizedGlyph {
namespace Scaleform {

typedef unsigned char UByte;
typedef unsigned short UInt16;
typedef short SInt16;
typedef unsigned __int64 UPInt;

struct ArrayDefaultPolicy
{
    UPInt Capacity;
};

template<class T, int SID>
struct AllocatorLH_POD
{
};

template<class T, class Allocator, class SizePolicy>
class ArrayData
{
public:
    void Resize(UPInt newSize);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};

namespace Render {

class FontCacheHandle;
struct GlyphSlot;
struct TextNotifier;

struct GlyphParam
{
    FontCacheHandle* pFont;
    UInt16 GlyphIndex;
    UInt16 FontSize;
    UInt16 Flags;
    UInt16 BlurX;
    UInt16 BlurY;
    UInt16 BlurStrength;
};

struct GlyphRect
{
    SInt16 x, y, w, h;
};

template<class T>
struct Point
{
    T x, y;
};

struct GlyphNode
{
    GlyphParam Param;
    GlyphSlot* pSlot;
    GlyphNode* pNext;
    GlyphNode* pNex2;
    GlyphRect mRect;
    Point<SInt16> Origin;
    float Scale;
};

class ShapeDataInterface
{
public:
    virtual ~ShapeDataInterface();
    virtual bool IsEmpty() const;
};

struct GlyphRaster
{
    void* pVTable;
    int RefCount;
    ArrayData<UByte, AllocatorLH_POD<UByte, 2>, ArrayDefaultPolicy> Raster;
    unsigned Width;
    unsigned Height;
    int OriginX;
    int OriginY;
};

struct GlyphRunData
{
    char Pad0[0xe8];
    const ShapeDataInterface* pShape;
    const GlyphRaster* pRaster;
    char Pad1[0x08];
};

class TextMeshProvider
{
public:
    void AddNotifier(TextNotifier* notifier);
};

class GlyphQueue
{
public:
    GlyphNode* AllocateGlyph(const GlyphParam& gp, unsigned w, unsigned h);
    TextNotifier* CreateNotifier(GlyphNode* node, TextMeshProvider* tm);

    char Pad[0x148];
};

class GlyphCache
{
public:
    enum RasResult
    {
        Res_Success,
        Res_NoTextures,
        Res_ShapeIsEmpty,
        Res_ShapeIsTooBig,
        Res_ShapeTooComplex,
        Res_CacheFull
    };

    void LogWarning(const char* fmt, ...);

private:
    bool updateTextureGlyph(const GlyphNode* node);
    GlyphNode* getPrerasterizedGlyph(GlyphRunData& data, TextMeshProvider* tm, const GlyphParam& gp);

public:

    char Pad0[0x84];
    unsigned MaxSlotHeight;
    unsigned SlotPadding;
    char Pad1[0x1098 - 0x8c];
    GlyphQueue Queue;
    char Pad2[0x13b0 - 0x11e0];
    RasResult Result;
    char Pad3[0x1aa8 - 0x13b4];
    ArrayData<UByte, AllocatorLH_POD<UByte, 2>, ArrayDefaultPolicy> RasterData;
    char Pad4[0x1af0 - 0x1ac0];
    unsigned RasterPitch;
    char Pad5[0x1c90 - 0x1af4];
    unsigned RasterizationCount;
    bool RasterCacheWarning;
    bool RasterTooBigWarning;
};

// src: PC_PDB_2019 0x142439850
GlyphNode* GlyphCache::getPrerasterizedGlyph(GlyphRunData& data, TextMeshProvider* tm, const GlyphParam& gp)
{
    const GlyphRaster* ras = data.pRaster;
    if (ras->Height + SlotPadding * 2 >= MaxSlotHeight && !data.pShape->IsEmpty())
    {
        Result = Res_ShapeIsTooBig;
        return 0;
    }

    unsigned pad = SlotPadding;
    int x0 = -int(ras->OriginX + pad);
    int y0 = -int(ras->OriginY + pad);
    int x1 = int(ras->Width) - ras->OriginX + pad;
    int y1 = int(ras->Height) - ras->OriginY + pad;
    unsigned w = x1 - x0 + 1;
    unsigned h = y1 - y0 + 1;

    if (h > MaxSlotHeight)
    {
        h = MaxSlotHeight;
        if (RasterTooBigWarning)
        {
            LogWarning("Warning: Raster glyph is too big - increase GlyphCacheParams.MaxSlotHeight");
            RasterTooBigWarning = false;
        }
    }

    GlyphNode* node = Queue.AllocateGlyph(gp, w, h);
    if (node)
    {
        tm->AddNotifier(Queue.CreateNotifier(node, tm));
        node->Origin.x = SInt16(x0 << 4);
        node->Origin.y = SInt16(y0 << 4);
        node->Scale = 1.0f;

        RasterData.Resize(w * h);
        RasterPitch = w;
        memset(&RasterData.Data[0], 0, w * h);

        unsigned i;
        for (i = 0; i < ras->Height && i + pad < h; ++i)
        {
            memcpy(&RasterData.Data[(i + pad) * RasterPitch + pad],
                   &ras->Raster.Data[ras->Width * i], ras->Width);
        }
        updateTextureGlyph(node);
        ++RasterizationCount;
        return node;
    }

    Result = Res_CacheFull;
    if (RasterCacheWarning)
    {
        LogWarning("Warning: Increase raster glyph cache capacity - see GlyphCacheParams");
        RasterCacheWarning = false;
    }
    return 0;
}

}
}
}   // namespace ns_Scaleform_Render_GlyphCache_getPrerasterizedGlyph

// @f4 0x14243a4c0  Scaleform/render/Render_GlyphCache.cpp:2136
uint64_t Scaleform_Render_GlyphCache_LogWarning(uint64_t, uint64_t);

extern unsigned char str_Warning_Raster_glyph_is_too_big_increase[];

void Scaleform_Render_GlyphCache_rasterTooBigWarning(uint64_t self)
{
    const uint8_t value1 = *reinterpret_cast<const uint8_t*>(self + 0x1c95);
    if (value1 == 0) {
        return;
    }
    Scaleform_Render_GlyphCache_LogWarning(self, reinterpret_cast<uintptr_t>(str_Warning_Raster_glyph_is_too_big_increase));
    *reinterpret_cast<uint8_t*>(self + 0x1c95) = 0;
    return;
}

// @f4 0x14243a4f0  Scaleform/render/Render_GlyphCache.cpp:1383
namespace ns_Scaleform_Render_GlyphCache_recursiveBlur {
struct Surface;
struct FilterBuffer
{
    void* data;
    size_t capacity;
    size_t size;
};

struct GlyphCache
{
    uint8_t filterState[0x1af8];
    FilterBuffer scratch;
    FilterBuffer coefficients;
    void recursiveBlur(Surface* surface, unsigned int rowStride, unsigned int pixelStride, unsigned int channelCount, unsigned int width, unsigned int height, float firstRadius, float secondRadius);
};

struct FilterRegion
{
    Surface* surface;
    int32_t rowStride;
    int32_t pixelStride;
    int32_t channelCount;
    int32_t width;
    int32_t height;
};

void Scaleform_Render_RecursiveBlur_ImgBlurWrapperX(const FilterRegion& region, float radius, FilterBuffer* coefficients, FilterBuffer* scratch);
void Scaleform_Render_RecursiveBlur_ImgBlurWrapperY(const FilterRegion& region, float radius, FilterBuffer* coefficients, FilterBuffer* scratch);

void GlyphCache::recursiveBlur(Surface* img, unsigned int pitch, unsigned int sx,
                  unsigned int sy, unsigned int w, unsigned int h, float rx, float ry)
{
    {
        const FilterRegion firstRegion = {img, pitch, sx, sy, w, h};
        Scaleform_Render_RecursiveBlur_ImgBlurWrapperX(firstRegion, rx, &coefficients, &scratch);

    }
    {
        const FilterRegion secondRegion = {img, pitch, sx, sy, w, h};
        Scaleform_Render_RecursiveBlur_ImgBlurWrapperY(secondRegion, ry, &coefficients, &scratch);
    }
}
}   // namespace ns_Scaleform_Render_GlyphCache_recursiveBlur

// @f4 0x14243a600  Scaleform/kernel/sf_hash.h:829
namespace ns_Scaleform_HashSetBase_setRawCapacity_VectorGlyphShape {
struct MemoryHeap {
    virtual void v0();
    virtual void Size();
    virtual void GetMemoryStats();
    virtual void ContainsBlockImpl();
    virtual void AllocateAlignImpl();
    virtual void DeallocateAlignImpl();
    virtual void TryAllocateImpl();
    virtual void GetName();
    virtual void Allocate();
    virtual void Deallocate();
    virtual void* Alloc(uintptr_t size, const AllocInfo* info);
    virtual void TotalSize();
    virtual void Free(void* ptr);
    virtual void ShouldTrySmallBlockPools();
    virtual void* AllocAutoHeap(const void* thisPtr, uintptr_t size, const AllocInfo* info);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
extern uint8_t Scaleform_Alg_UpperBit(uintptr_t v);

struct MeshProvider_RCImpl { virtual void v0(); virtual void AddRef(); virtual void Release(); };
struct VGS {
    uint8_t unk00[0x10];
    MeshProvider_RCImpl refBase;
    uint8_t unk18[0x20];
    uint64_t f38;
    uint16_t f40;
    uint8_t f42;
    uint8_t f43;
    uint16_t f44;
    uint16_t f46;
};
struct Val { VGS* pObject; };
__forceinline uintptr_t HashVgs(VGS* p) {
    return p->f38 ^ (p->f38 >> 6) ^ (uintptr_t)p->f40 ^ (uintptr_t)p->f42 ^ (uintptr_t)p->f43 ^ (uintptr_t)p->f44 ^ (uintptr_t)p->f46;
}

struct Entry {
    intptr_t NextInChain;
    uintptr_t CachedHash;
    Val Value;

    __forceinline bool IsEmpty() const { return NextInChain == -2; }
    __forceinline void Clear() {
        if (Value.pObject) { Value.pObject->refBase.Release(); }
        NextInChain = -2;
    }
};

struct HashSetBase {
    TableType* pTable;

    __forceinline Entry& E(uintptr_t index) {
        return *(((Entry*)(pTable + 1)) + index);
    }
    void setRawCapacity(void* pmemAddr, uintptr_t newSize);
};

extern void Scaleform_HashSetBase_Clear_VectorGlyphShape(HashSetBase* self);
extern void Scaleform_HashSetBase_add_VectorGlyphShape(HashSetBase* self, void* pmemAddr, const Val& key, uintptr_t hashValue);

// src: PC_PDB_2019 0x14243a600
void HashSetBase::setRawCapacity(void* pheapAddr, uintptr_t newSize) {
    if (newSize == 0) {
        Scaleform_HashSetBase_Clear_VectorGlyphShape(this);
        return;
    }
    if (newSize < 8) {
        newSize = 8;
    } else {
        newSize = ((uintptr_t)1) << (Scaleform_Alg_UpperBit(newSize - 1) + 1);
    }

    HashSetBase newHash;
    newHash.pTable = 0;
    AllocInfo info;
    info.StatId = 2u;
    newHash.pTable = (TableType*)Scaleform_Memory_pGlobalHeap->AllocAutoHeap(pheapAddr, sizeof(TableType) + sizeof(Entry) * newSize, &info);
    newHash.pTable->EntryCount = 0;
    newHash.pTable->SizeMask = newSize - 1;
    for (uintptr_t i = 0; i < newSize; ++i) {
        newHash.E(i).NextInChain = -2;
    }

    if (pTable) {
        for (uintptr_t i = 0, n = pTable->SizeMask; i <= n; ++i) {
            Entry* e = &E(i);
            if (!e->IsEmpty()) {
                uintptr_t hashValue = HashVgs(e->Value.pObject);
                Scaleform_HashSetBase_add_VectorGlyphShape(&newHash, pheapAddr, e->Value, hashValue);
                e->Clear();
            }
        }
        Scaleform_Memory_pGlobalHeap->Free(pTable);
    }
    pTable = newHash.pTable;
}
}   // namespace ns_Scaleform_HashSetBase_setRawCapacity_VectorGlyphShape

// @f4 0x14243a790  Scaleform/render/Render_GlyphCache.cpp:1397
namespace ns_Scaleform_Render_GlyphCache_strengthenImage {
// src: PC_PDB_2019 0x14243a790
namespace Scaleform { namespace Render {
class GlyphCache {
public:
    void strengthenImage(unsigned char* img, unsigned int pitch, unsigned int sx, unsigned int sy,
                       unsigned int w, unsigned int h, float ratio, int bias);
};

void GlyphCache::strengthenImage(unsigned char* img, unsigned int pitch, unsigned int sx, unsigned int sy,
                               unsigned int w, unsigned int h, float ratio, int bias)
{
    if (ratio == 1.0f)
        return;
    for (unsigned int y = 0; y < h; y++) {
        unsigned char* p = img + (sy + y) * pitch + sx;
        for (unsigned int x = 0; x < w; x++, p++) {
            int v = (int)((float)(*p - bias) * ratio + 0.5f) + bias;
            if (v < 0) v = 0;
            else if (v > 255) v = 255;
            *p = (unsigned char)v;
        }
    }
}
}}
}   // namespace ns_Scaleform_Render_GlyphCache_strengthenImage

// @f4 0x142b37e90  Scaleform/render/Render_GlyphCache.cpp:44
void atexit_Scaleform_Render_RasterGlyphVertex_Format();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_Scaleform_Render_RasterGlyphVertex_Format()
{
    atexit_atonexit(atexit_Scaleform_Render_RasterGlyphVertex_Format);
}

// @f4 0x142b37ea0  Scaleform/kernel/sf_hash.h:1244
extern Matrix3x4 Scaleform_Render_Matrix3x4_float_Identity;

// src: reasoned name, twin of 0x142b212d0 (zeroes a 3x4 float matrix and sets its diagonal to 1)
void InitIdentityMatrix()
{
    memset(&Scaleform_Render_Matrix3x4_float_Identity, 0, sizeof(Scaleform_Render_Matrix3x4_float_Identity));
    Scaleform_Render_Matrix3x4_float_Identity.rows[0][0] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity.rows[1][1] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity.rows[2][2] = 1.0f;
}

// @f4 0x142c01be0
// Same code as 0x1425b0830 (matched). Original name unknown.

extern void* Scaleform_Render_RasterGlyphVertex_Format_pSysFormat_pObject;

void Scaleform_RefCountImpl_Release(void* instance);

void atexit_Scaleform_Render_RasterGlyphVertex_Format()
{
    if (Scaleform_Render_RasterGlyphVertex_Format_pSysFormat_pObject) {
        Scaleform_RefCountImpl_Release(Scaleform_Render_RasterGlyphVertex_Format_pSysFormat_pObject);
    }
}
