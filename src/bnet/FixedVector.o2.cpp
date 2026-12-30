// Functions of bnet/FixedVector in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <utility>
#include <new>
#include <type_traits>
#include <stdint.h>
#include <algorithm>
#include <vector>
#include <stdarg.h>
#include <cstdarg>
#include <atomic>
#include <intrin.h>
#include <string.h>
#include <windows.h>
#include <winhttp.h>
#include <cstdint>
#include <ctype.h>
#include <memory>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <xutility>
#include <stdexcept>
#include <xmemory>

// @f4 0x1426aa410
namespace ns_bnet_impl_FixedVector_dtor_ElementNode_16 {
struct ArrayBuffer
{
    void* data;
    void* end;
    void* capacity;
    uint64_t size;
};

typedef void (*DataReleaser)(void* data);

extern DataReleaser bnet_impl_detail_ToValue_ctor_helper;

void bnet_impl_FixedVector_dtor_ElementNode_16(ArrayBuffer* buffer)
{
    void* data = buffer->data;
    if (data != buffer->end)
        buffer->end = data;
    buffer->size = 0;
    if (data != NULL)
    {
        bnet_impl_detail_ToValue_ctor_helper(data);
        buffer->data = NULL;
        buffer->end = NULL;
        buffer->capacity = NULL;
    }
}
}   // namespace ns_bnet_impl_FixedVector_dtor_ElementNode_16

// @f4 0x1426aa460
namespace ns_bnet_impl_FixedVector_dtor_ElementNode_20 {
struct ArrayBuffer
{
    void* data;
    void* end;
    void* capacity;
    uint64_t size;
};

typedef void (*DataReleaser)(void* data);

extern DataReleaser bnet_impl_detail_ToValue_ctor_helper;

void bnet_impl_FixedVector_dtor_ElementNode_20(ArrayBuffer* buffer)
{
    void* data = buffer->data;
    if (data != buffer->end)
        buffer->end = data;
    buffer->size = 0;
    if (data != NULL)
    {
        bnet_impl_detail_ToValue_ctor_helper(data);
        buffer->data = NULL;
        buffer->end = NULL;
        buffer->capacity = NULL;
    }
}
}   // namespace ns_bnet_impl_FixedVector_dtor_ElementNode_20

// @f4 0x1426aa4b0
namespace ns_bnet_impl_FixedVector_dtor_ElementNode_25 {
struct ArrayBuffer
{
    void* data;
    void* end;
    void* capacity;
    uint64_t size;
};

typedef void (*DataReleaser)(void* data);

extern DataReleaser bnet_impl_detail_ToValue_ctor_helper;

void bnet_impl_FixedVector_dtor_ElementNode_25(ArrayBuffer* buffer)
{
    void* data = buffer->data;
    if (data != buffer->end)
        buffer->end = data;
    buffer->size = 0;
    if (data != NULL)
    {
        bnet_impl_detail_ToValue_ctor_helper(data);
        buffer->data = NULL;
        buffer->end = NULL;
        buffer->capacity = NULL;
    }
}
}   // namespace ns_bnet_impl_FixedVector_dtor_ElementNode_25

// @f4 0x1426aa500
namespace ns_bnet_impl_FixedVector_dtor_JsonSubString_10 {
struct ArrayBuffer
{
    void* data;
    void* end;
    void* capacity;
    uint64_t size;
};

typedef void (*DataReleaser)(void* data);

extern DataReleaser bnet_impl_detail_ToValue_ctor_helper;

void bnet_impl_FixedVector_dtor_JsonSubString_10(ArrayBuffer* buffer)
{
    void* data = buffer->data;
    if (data != buffer->end)
        buffer->end = data;
    buffer->size = 0;
    if (data != NULL)
    {
        bnet_impl_detail_ToValue_ctor_helper(data);
        buffer->data = NULL;
        buffer->end = NULL;
        buffer->capacity = NULL;
    }
}
}   // namespace ns_bnet_impl_FixedVector_dtor_JsonSubString_10

// @f4 0x1426aabd0
namespace ns_bnet_impl_FixedVector_operator_assign_MediaImage {
// The map's stand-in name for the key half of an entry (0x68 bytes, moved by its constructor).
struct FixedString {
    FixedString(FixedString&& arOther);
    ~FixedString();

    unsigned char acData[0x68];
};

// The heap part of the nested vector: three pointers, released by its destructor.
struct EntryValueVector {
    EntryValueVector() : pFirst(0), pLast(0), pEnd(0) {}
    ~EntryValueVector();

    void* pFirst;
    void* pLast;
    void* pEnd;
};

// The value half: a nested FixedVector, built empty and then move-assigned.
struct EntryValue : EntryValueVector {
    EntryValue(EntryValue&& arOther) : uiSize(0) {
        bnet_impl_FixedVector_operator_assign_MediaImageFile_3_1_2(std::move(arOther));
    }
    EntryValue& bnet_impl_FixedVector_operator_assign_MediaImageFile_3_1_2(EntryValue&& arOther);   // its move assignment

    unsigned __int64 uiSize;
    unsigned char acStatic[0x468];
};

// One 0x4f0-byte entry: the key and its value.
struct Entry {
    Entry(Entry&& arOther) : kKey(std::move(arOther.kKey)), kValue(std::move(arOther.kValue)) {}

    FixedString kKey;     // 0x00
    EntryValue kValue;    // 0x68
};

namespace bnet {
namespace _impl {

template <class T>
class StdAllocator {
};

}  // namespace _impl
}  // namespace bnet

struct Nonscalar_ptr_iterator_tag {
};

// std::_Ptr_cat as Visual C++ 2012 writes it: the tag is returned without being initialized.
inline Nonscalar_ptr_iterator_tag Ptr_cat(Entry*, Entry*) {
    Nonscalar_ptr_iterator_tag kCat;
    return kCat;
}

// std::_Destroy_range<StdAllocator<Entry> > (first, last, allocator, iterator tag), out of line.
void std_Destroy_range_std_Wrap_alloc_bnet_impl_StdAllocator_bnet_MediaImage(Entry* apFirst, Entry* apLast, bnet::_impl::StdAllocator<Entry>& arAlloc,
                   Nonscalar_ptr_iterator_tag);

// The heap part: Visual C++ 2012's vector of the records.
struct RecordVector {
    // vector::clear() as Visual C++ 2012 writes it: destroy the elements, then forget them.
    void clear() {
        bnet::_impl::StdAllocator<Entry> kAlloc;
        std_Destroy_range_std_Wrap_alloc_bnet_impl_StdAllocator_bnet_MediaImage(pFirst, pLast, kAlloc, Ptr_cat(pFirst, pLast));
        pLast = pFirst;
    }
    bool empty() const { return pFirst == pLast; }
    void std_vector_operator_assign_MediaImage(RecordVector& arOther);   // the vector's move assignment

    Entry* pFirst;
    Entry* pLast;
    Entry* pEnd;
};


// bnet::_impl::FixedVector<Entry, 7, ...>: seven records in place, then the heap vector.
class RecordFixedVector {
public:
    RecordFixedVector& operator=(RecordFixedVector&& arOther);

    void clear() {
        if (kDynamic.empty())
            bnet_impl_FixedVector_ClearStaticBuffer_MediaImage();
        else
            kDynamic.clear();
        uiSize = 0;
    }

private:
    void bnet_impl_FixedVector_ClearStaticBuffer_MediaImage();   // ClearStaticBuffer
    Entry* GetStatic() { return reinterpret_cast<Entry*>(acStatic); }

    RecordVector kDynamic;              // 0x00
    unsigned __int64 uiSize;                      // 0x18
    unsigned char acStatic[0x20 * sizeof(Entry) / 0x20];  // 0x20
};

// src: reasoned name 0x1426aabd0: FixedVector's move assignment for entries of a key (the map's FixedString) and a nested vector (it calls the key's
// move constructor and the vectors' move assignments).
RecordFixedVector& RecordFixedVector::operator=(RecordFixedVector&& arOther) {
    clear();
    if (arOther.kDynamic.empty()) {
        for (unsigned __int64 i = 0; i < arOther.uiSize; ++i)
            ::new (&GetStatic()[i]) Entry(std::move(arOther.GetStatic()[i]));
        uiSize = arOther.uiSize;
        arOther.clear();
    } else {
        kDynamic.std_vector_operator_assign_MediaImage(arOther.kDynamic);
        uiSize = arOther.uiSize;
        arOther.uiSize = 0;
    }
    return *this;
}
}   // namespace ns_bnet_impl_FixedVector_operator_assign_MediaImage

// @f4 0x1426aad10
namespace ns_bnet_impl_FixedVector_operator_assign_MediaImageFile_3_1 {
struct FixedString
{
    FixedString(FixedString&& aOther);

    void*    pBegin;
    void*    pEnd;
    void*    pCapacity;
    uint64_t uiSize;
    char     acInlineBuffer[0x130];   // used while pBegin == pCapacity (no heap block)
};

struct ContainerElement
{
    ContainerElement(ContainerElement&& aOther)
        : kName(static_cast<FixedString&&>(aOther.kName))
    {
        uiUnknown150 = aOther.uiUnknown150;
        uiUnknown158 = aOther.uiUnknown158;
        uiUnknown160 = aOther.uiUnknown160;
        uiUnknown168 = aOther.uiUnknown168;
        uiUnknown170 = aOther.uiUnknown170;
    }

    FixedString kName;
    uint32_t uiUnknown150;   // meaning unknown
    uint64_t uiUnknown158;   // meaning unknown
    uint32_t uiUnknown160;   // meaning unknown
    uint64_t uiUnknown168;   // meaning unknown
    uint64_t uiUnknown170;   // meaning unknown
};

struct ElementContainer
{
    ContainerElement* pBegin;
    ContainerElement* pEnd;
    ContainerElement* pCapacity;
    uint64_t          uiCount;
    ContainerElement  akElements[1];   // inline storage, uiCount entries used
};

extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* apObject);

void ClearElementResources(ElementContainer* apContainer);
void std_vector_clear_MediaImageFile(ElementContainer* apContainer);
void std_vector_Tidy_MediaImageFile(ElementContainer* apContainer);

// src: reasoned name (move assignment of the container)
ElementContainer* bnet_impl_FixedVector_operator_assign_MediaImageFile_3_1(ElementContainer* apThis, ElementContainer* apOther)
{
    if (apThis->pBegin == apThis->pEnd)
        ClearElementResources(apThis);
    else
        std_vector_clear_MediaImageFile(apThis);
    apThis->uiCount = 0;

    if (apOther->pBegin == apOther->pEnd)
    {
        for (uint64_t i = 0; i < apOther->uiCount; ++i)
        {
            ContainerElement* pDst = &apThis->akElements[i];
            ContainerElement* pSrc = &apOther->akElements[i];
            new (pDst) ContainerElement(static_cast<ContainerElement&&>(*pSrc));
        }
        apThis->uiCount = apOther->uiCount;

        if (apOther->pBegin == apOther->pEnd)
        {
            for (uint64_t i = 0; i < apOther->uiCount; ++i)
            {
                ContainerElement* pElement = &apOther->akElements[i];
                if (pElement->kName.pBegin)
                {
                    bnet_impl_detail_ToValue_ctor_helper(pElement->kName.pBegin);
                    pElement->kName.pBegin = 0;
                    pElement->kName.pEnd = 0;
                    pElement->kName.pCapacity = 0;
                }
            }
        }
        else
            std_vector_clear_MediaImageFile(apOther);
    }
    else
    {
        if (apThis != apOther)
        {
            std_vector_Tidy_MediaImageFile(apThis);
            apThis->pBegin = apOther->pBegin;
            apThis->pEnd = apOther->pEnd;
            apThis->pCapacity = apOther->pCapacity;
            apOther->pBegin = 0;
            apOther->pEnd = 0;
            apOther->pCapacity = 0;
        }
        apThis->uiCount = apOther->uiCount;
    }

    apOther->uiCount = 0;
    return apThis;
}
}   // namespace ns_bnet_impl_FixedVector_operator_assign_MediaImageFile_3_1

// @f4 0x1426aae80
namespace ns_bnet_impl_FixedVector_operator_assign_MediaImageFile_3_1_2 {
inline void* operator new(size_t size, void* place) { (void)size; return place; }
inline void operator delete(void* ptr, void* place) { (void)ptr; (void)place; }

struct MediaImageFileEntry;
void bnet_MediaImageFile_ctor_2(MediaImageFileEntry* dest, MediaImageFileEntry* src);

struct MediaImageFileEntry {
    MediaImageFileEntry(MediaImageFileEntry* src) { bnet_MediaImageFile_ctor_2(this, src); }
    ~MediaImageFileEntry();
    uint8_t storage[0x178];
};

struct ImageVector {
    MediaImageFileEntry* begin;
    MediaImageFileEntry* end;
    uint64_t capacity;
};

struct FixedImageVector {
    ImageVector dynamic;
    uint64_t staticCount;
    MediaImageFileEntry staticBuffer[3];
};

void bnet_impl_FixedVector_ClearStaticBuffer_MediaImageFile(FixedImageVector* vec);
void std_vector_clear_MediaImageFile(FixedImageVector* vec);
void std_vector_operator_assign_MediaImageFile_2(FixedImageVector* dest, FixedImageVector* src);

FixedImageVector* bnet_impl_FixedVector_operator_assign_MediaImageFile_3_1_2(FixedImageVector* dest, FixedImageVector* src)
{
    if (dest->dynamic.begin == dest->dynamic.end)
        bnet_impl_FixedVector_ClearStaticBuffer_MediaImageFile(dest);
    else
        std_vector_clear_MediaImageFile(dest);

    dest->staticCount = 0;
    std_vector_operator_assign_MediaImageFile_2(dest, src);

    if (src->dynamic.begin == src->dynamic.end && src->staticCount > 0) {
        uint64_t i = 0;
        do {
            MediaImageFileEntry* element = dest->staticBuffer + i;
            new (element) MediaImageFileEntry(src->staticBuffer + i);
            ++i;
        } while (i < src->staticCount);
    }

    dest->staticCount = src->staticCount;
    return dest;
}
}   // namespace ns_bnet_impl_FixedVector_operator_assign_MediaImageFile_3_1_2

// @f4 0x1426aaf40
void bnet_impl_FixedVector_ClearStaticBuffer_MediaLink(void* a1);
void std_vector_bnet_MediaLink_bnet_impl_StdAllocator_bnet_MediaLink_Destroy(void* a1, void* a2, void* a3);
void bnet_impl_detail_FixedString_ctor_char_70(void* a1, void* a2);
void bnet_impl_detail_FixedString_ctor_char_300(void* a1, void* a2);
void* std_vector_operator_assign_MediaLink(void* a1, void* a2);

// Fixed-capacity string of 70 characters (0x68 bytes total).  // src: PDB 1.10.155
struct FixedString70 {
    char pad[0x68];
    FixedString70() {}
    FixedString70(FixedString70&& other) {
        bnet_impl_detail_FixedString_ctor_char_70(this, &other);
    }
    ~FixedString70();
};

// Fixed-capacity string of 300 characters (0x150 bytes total).  // src: PDB 1.10.155
struct FixedString300 {
    char pad[0x150];
    FixedString300() {}
    FixedString300(FixedString300&& other) {
        bnet_impl_detail_FixedString_ctor_char_300(this, &other);
    }
};

// Represents a media link element (448 bytes, 0x1C0).  // src: PDB 1.10.155
struct MediaLink {
    FixedString70 m_name;    // 0x00
    int m_linkType;          // 0x68
    int pad6C;               // 0x6C
    FixedString300 m_url;    // 0x70

    MediaLink(MediaLink&& other)
        : m_name(static_cast<FixedString70&&>(other.m_name)),
          m_linkType(other.m_linkType),
          m_url(static_cast<FixedString300&&>(other.m_url))
    {
    }
};

// Fixed-capacity vector of MediaLink: up to 10 elements in inline storage.  // src: PDB 1.10.155
struct FixedVector {
    MediaLink* first;
    MediaLink* last;
    MediaLink* capacityEnd;
    unsigned __int64 m_size;
    MediaLink m_buffer[10];

    void clear() {
        if (first == last) {
            bnet_impl_FixedVector_ClearStaticBuffer_MediaLink(this);
        } else {
            std_vector_bnet_MediaLink_bnet_impl_StdAllocator_bnet_MediaLink_Destroy(this, first, last);
            last = first;
        }
        m_size = 0;
    }
};

template <typename T, typename U>
inline T* PlacementNew(void* where, U&& val) {
    return ::new (where) T(static_cast<U&&>(val));
}

// bnet::_impl::FixedVector<bnet::MediaLink,10,1,bnet::_impl::StdAllocator<bnet::MediaLink>>::operator=  // src: PDB 1.10.155
FixedVector* bnet_impl_FixedVector_operator_assign_MediaLink(FixedVector* thisPtr, FixedVector* rhs)
{
    thisPtr->clear();

    if (rhs->first == rhs->last) {
        for (unsigned __int64 i = 0; i < rhs->m_size; ++i) {
            PlacementNew<MediaLink>(&thisPtr->m_buffer[i], static_cast<MediaLink&&>(rhs->m_buffer[i]));
        }
        thisPtr->m_size = rhs->m_size;
        rhs->clear();
    } else {
        std_vector_operator_assign_MediaLink(thisPtr, rhs);
        thisPtr->m_size = rhs->m_size;
        rhs->m_size = 0;
    }
    return thisPtr;
}

// @f4 0x1426ab060
namespace ns_bnet_impl_FixedVector_operator_assign_VCCS_Price_8_2 {
// The map's stand-in name for this vector's element: a 0x710-byte record copied by its constructor.
class RequestRecord {
public:
    RequestRecord(const RequestRecord& arOther);

    unsigned char acData[0x710];
};

namespace bnet {
namespace _impl {

template <class T>
class StdAllocator {
};

}  // namespace _impl
}  // namespace bnet

struct Nonscalar_ptr_iterator_tag {
};

// std::_Ptr_cat as Visual C++ 2012 writes it: the tag is returned without being initialized.
inline Nonscalar_ptr_iterator_tag Ptr_cat(RequestRecord*, RequestRecord*) {
    Nonscalar_ptr_iterator_tag kCat;
    return kCat;
}

// std::_Destroy_range<StdAllocator<RequestRecord> > (first, last, allocator, iterator tag), out of line.
void std_Destroy_range_std_Wrap_alloc_bnet_impl_StdAllocator_bnet_VCCS_Price(RequestRecord* apFirst, RequestRecord* apLast, bnet::_impl::StdAllocator<RequestRecord>& arAlloc,
                   Nonscalar_ptr_iterator_tag);

// The heap part: Visual C++ 2012's vector of the records.
struct RecordVector {
    // vector::clear() as Visual C++ 2012 writes it: destroy the elements, then forget them.
    void clear() {
        bnet::_impl::StdAllocator<RequestRecord> kAlloc;
        std_Destroy_range_std_Wrap_alloc_bnet_impl_StdAllocator_bnet_VCCS_Price(pFirst, pLast, kAlloc, Ptr_cat(pFirst, pLast));
        pLast = pFirst;
    }
    bool empty() const { return pFirst == pLast; }

    RequestRecord* pFirst;
    RequestRecord* pLast;
    RequestRecord* pEnd;
};

struct Handle;
Handle* MoveAssignHandle(Handle* apTarget, Handle* apSource);   // the map's name for the vector's move assignment

// bnet::_impl::FixedVector<RequestRecord, 7, ...>: seven records in place, then the heap vector.
class RecordFixedVector {
public:
    RecordFixedVector& operator=(RecordFixedVector&& arOther);

    void clear() {
        if (kDynamic.empty())
            bnet_impl_FixedVector_ClearStaticBuffer_Price();
        else
            kDynamic.clear();
        uiSize = 0;
    }

private:
    void bnet_impl_FixedVector_ClearStaticBuffer_Price();   // ClearStaticBuffer
    RequestRecord* GetStatic() { return reinterpret_cast<RequestRecord*>(acStatic); }

    RecordVector kDynamic;              // 0x00
    unsigned __int64 uiSize;                      // 0x18
    unsigned char acStatic[7 * sizeof(RequestRecord)];  // 0x20
};

// src: reasoned name 0x1426ab060: FixedVector's move assignment for the map's RequestRecord (it calls the map's
// RequestRecord copy constructor and MoveAssignHandle).
RecordFixedVector& RecordFixedVector::operator=(RecordFixedVector&& arOther) {
    clear();
    if (arOther.kDynamic.empty()) {
        for (unsigned __int64 i = 0; i < arOther.uiSize; ++i)
            ::new (&GetStatic()[i]) RequestRecord(arOther.GetStatic()[i]);
        uiSize = arOther.uiSize;
        arOther.clear();
    } else {
        MoveAssignHandle(reinterpret_cast<Handle*>(this), reinterpret_cast<Handle*>(&arOther));
        uiSize = arOther.uiSize;
        arOther.uiSize = 0;
    }
    return *this;
}
}   // namespace ns_bnet_impl_FixedVector_operator_assign_VCCS_Price_8_2

// @f4 0x1426ab180
namespace ns_bnet_impl_FixedVector_operator_assign_UgcReleaseNote {
// Layout of a bnet fixed string (heap vector, length, inline text), as read
// by its Append calls in the item copy constructor at 0x1426aa150.
template<int N>
struct FixedText
{
    char* pFirst;
    char* pLast;
    char* pEnd;
    uint64_t uiSize;
    char aStorage[N];   // inline text buffer of the string
};

// A bnet record of 0x330 bytes. Its real class name is not known. Layout from
// its copy constructor (0x1426aa150) and destructor (0x142622cb0).
struct LocalItem
{
    LocalItem(const LocalItem& arSource);

    FixedText<10> kText00;     // meaning unknown
    int iUnknown30;                      // meaning unknown
    FixedText<32> kText38;     // meaning unknown
    FixedText<512> kText78;    // meaning unknown
    int iUnknown298;                     // meaning unknown
    FixedText<40> kText2A0;    // meaning unknown
    FixedText<40> kText2E8;    // meaning unknown
};

void bnet_UgcReleaseNote_ctor(LocalItem* apItem, const LocalItem* apSource);   // item copy constructor
void bnet_UgcReleaseNote_dtor(LocalItem* apItem);                                   // item destructor

inline LocalItem::LocalItem(const LocalItem& arSource)
{
    bnet_UgcReleaseNote_ctor(this, &arSource);
}

// bnet::_impl::FixedVector<Item, N, true, StdAllocator<Item> >: a heap vector
// (pFirst, pLast, pEnd), the item count, then inline storage for N items.
struct ItemVector
{
    ItemVector& operator=(ItemVector&& arSource);

    bool UsesHeap() const { return pFirst != pLast; }
    LocalItem* Local() { return reinterpret_cast<LocalItem*>(aStorage); }

    LocalItem* pFirst;
    LocalItem* pLast;
    LocalItem* pEnd;
    uint64_t uiSize;
    char aStorage[sizeof(LocalItem)];   // inline item storage (the real item count is not known)
};

void bnet_impl_FixedVector_clear_UgcReleaseNote(ItemVector* apVector);   // clear: destroy all items, count = 0
void std_vector_Tidy_UgcReleaseNote(ItemVector* apVector);   // free the heap vector buffer

// src: reasoned name 0x1426ab180 (move assignment of a bnet FixedVector of 0x330-byte items)
ItemVector& ItemVector::operator=(ItemVector&& arSource)
{
    bnet_impl_FixedVector_clear_UgcReleaseNote(this);
    if (!arSource.UsesHeap())
    {
        for (uint64_t i = 0; i < arSource.uiSize; ++i)
            new (Local() + i) LocalItem(arSource.Local()[i]);
        uiSize = arSource.uiSize;
        if (!arSource.UsesHeap())
        {
            for (uint64_t i = 0; i < arSource.uiSize; ++i)
                bnet_UgcReleaseNote_dtor(arSource.Local() + i);
        }
        else
        {
            LocalItem* pItemsEnd = arSource.pLast;
            for (LocalItem* pItem = arSource.pFirst; pItem != pItemsEnd; ++pItem)
                if (pItem)
                    bnet_UgcReleaseNote_dtor(pItem);
            arSource.pLast = arSource.pFirst;
        }
    }
    else
    {
        if (this != &arSource)
        {
            std_vector_Tidy_UgcReleaseNote(this);
            pFirst = arSource.pFirst;
            pLast = arSource.pLast;
            pEnd = arSource.pEnd;
            arSource.pFirst = 0;
            arSource.pLast = 0;
            arSource.pEnd = 0;
        }
        uiSize = arSource.uiSize;
    }
    arSource.uiSize = 0;
    return *this;
}
}   // namespace ns_bnet_impl_FixedVector_operator_assign_UgcReleaseNote

// @f4 0x1426ab2b0
// Vector of 32-bit values with an inline buffer; count tracks the values held inline.
struct InlineValueBuffer
{
    uint32_t* first;
    uint32_t* last;
    uint32_t* capacityEnd;
    size_t count;        // 0x18
    uint32_t local[8];   // 0x20

    void clear()
    {
        if (first != last)
            last = first;
        count = 0;
    }

    void std_vector_operator_assign_Platform_2(InlineValueBuffer& other);
    InlineValueBuffer& bnet_impl_FixedVector_operator_assign_Platform_10(InlineValueBuffer& other);
};

// Move assignment: copies inline values across, or takes over the other buffer's heap storage.
InlineValueBuffer& InlineValueBuffer::bnet_impl_FixedVector_operator_assign_Platform_10(InlineValueBuffer& other)
{
    clear();
    if (other.first == other.last)
    {
        for (size_t i = 0; i < other.count; ++i)
            new (&local[i]) uint32_t(other.local[i]);
        count = other.count;
        other.clear();
    }
    else
    {
        std_vector_operator_assign_Platform_2(other);
        count = other.count;
        other.count = 0;
    }
    return *this;
}

// @f4 0x1426acee0
namespace ns_bnet_impl_FixedVector_ClearStaticBuffer_UgcComment {
struct Element {
    char data[0x4a0];
};
struct Array {
    char pad00[0x18];
    size_t count;                 // 18
    Element items[1];   // 20
};
void bnet_UgcComment_dtor(Element* element);

// Destroys the count elements of the inline array (bnet_UgcComment_dtor).
void bnet_impl_FixedVector_ClearStaticBuffer_UgcComment(Array* array)
{
    for (size_t i = 0; i < array->count; ++i) {
        bnet_UgcComment_dtor(&array->items[i]);
    }
}
}   // namespace ns_bnet_impl_FixedVector_ClearStaticBuffer_UgcComment

// @f4 0x1426afbe0
namespace ns_bnet_impl_FixedVector_CopyStaticToDynamic_ElementNode_10 {
extern "C" void std_vector_Reallocate_ElementNode(void* self, size_t count);
extern "C" void std_vector_Reserve_ElementNode(void* self, size_t count);
extern "C" const char str_vector_T_too_long[];
extern "C" void (*imp_Xlength_error_std_YAXPEBD_Z)(const char*);

// A vector that keeps up to ten elements inside the object.
struct SmallVector : std::vector<void*>
{
    size_t inlineSize;        // 0x18
    void* inlineData[10];     // 0x20

    __forceinline void MoveInlineToHeap(size_t count)
    {
        if ((size_t)(this->_Myend - this->_Myfirst) < count)
        {
            if (count > this->max_size())
            {
                std::_Xlength_error(str_vector_T_too_long);
            }
            else
            {
                std_vector_Reallocate_ElementNode(this, count);
            }
        }

        for (size_t i = 0; i < inlineSize; ++i)
        {
            void** source = &inlineData[i];
            void** end = this->_Mylast;
            if (source < end && !(this->_Myfirst > source))
            {
                size_t index = source - this->_Myfirst;
                if (end == this->_Myend)
                    std_vector_Reserve_ElementNode(this, 1);
                void** dest = this->_Mylast;
                if (dest != 0)
                    *dest = this->_Myfirst[index];
            }
            else
            {
                if (end == this->_Myend)
                    std_vector_Reserve_ElementNode(this, 1);
                void** dest = this->_Mylast;
                if (dest != 0)
                    *dest = *source;
            }
            ++this->_Mylast;
        }
    }
};

// Moves the inline elements into the heap block.
extern "C" void bnet_impl_FixedVector_CopyStaticToDynamic_ElementNode_10(SmallVector* self, size_t count)
{
    self->MoveInlineToHeap(count);
}
}   // namespace ns_bnet_impl_FixedVector_CopyStaticToDynamic_ElementNode_10

// @f4 0x1426afcd0
namespace ns_bnet_impl_FixedVector_CopyStaticToDynamic_ElementNode_16 {
struct Holder {
    uint64_t* myfirst;
    uint64_t* mylast;
    uint64_t* myend;
    size_t count;
    uint64_t items[1];

    // src: reasoned name
    void ReserveAndCopy(size_t cap);
};


extern "C" void __fastcall std_vector_Reallocate_ElementNode(Holder* self, size_t n);
extern "C" void __fastcall std_vector_Reserve_ElementNode(Holder* self, size_t n);

// Reserves vector capacity and appends each stored item into the buffer.
void Holder::ReserveAndCopy(size_t cap) {
    if ((size_t)(myend - myfirst) < cap) {
        if (cap > 0x1fffffffffffffffULL) {
            std::_Xlength_error("vector<T> too long");
        }
        std_vector_Reallocate_ElementNode(this, cap);
    }
    for (size_t i = 0; i < count; ++i) {
        const uint64_t* ptr = &items[i];
        uint64_t* last = mylast;
        if (ptr < last && myfirst <= ptr) {
            size_t off = ptr - myfirst;
            if (last == myend) {
                std_vector_Reserve_ElementNode(this, 1);
            }
            if (mylast) {
                *mylast = myfirst[off];
            }
        } else {
            if (last == myend) {
                std_vector_Reserve_ElementNode(this, 1);
            }
            if (mylast) {
                *mylast = *ptr;
            }
        }
        ++mylast;
    }
}
}   // namespace ns_bnet_impl_FixedVector_CopyStaticToDynamic_ElementNode_16

// @f4 0x1426afdc0
namespace ns_bnet_impl_FixedVector_CopyStaticToDynamic_ElementNode_20 {
struct Holder {
    uint64_t* myfirst;
    uint64_t* mylast;
    uint64_t* myend;
    size_t count;
    uint64_t items[1];

    // src: reasoned name
    void ReserveAndCopy(size_t cap);
};


extern "C" void __fastcall std_vector_Reallocate_ElementNode(Holder* self, size_t n);
extern "C" void __fastcall std_vector_Reserve_ElementNode(Holder* self, size_t n);

// Reserves vector capacity and appends each stored item into the buffer.
void Holder::ReserveAndCopy(size_t cap) {
    if ((size_t)(myend - myfirst) < cap) {
        if (cap > 0x1fffffffffffffffULL) {
            std::_Xlength_error("vector<T> too long");
        }
        std_vector_Reallocate_ElementNode(this, cap);
    }
    for (size_t i = 0; i < count; ++i) {
        const uint64_t* ptr = &items[i];
        uint64_t* last = mylast;
        if (ptr < last && myfirst <= ptr) {
            size_t off = ptr - myfirst;
            if (last == myend) {
                std_vector_Reserve_ElementNode(this, 1);
            }
            if (mylast) {
                *mylast = myfirst[off];
            }
        } else {
            if (last == myend) {
                std_vector_Reserve_ElementNode(this, 1);
            }
            if (mylast) {
                *mylast = *ptr;
            }
        }
        ++mylast;
    }
}
}   // namespace ns_bnet_impl_FixedVector_CopyStaticToDynamic_ElementNode_20

// @f4 0x1426afeb0
namespace ns_bnet_impl_FixedVector_CopyStaticToDynamic_ElementNode_25 {
struct Holder {
    uint64_t* myfirst;
    uint64_t* mylast;
    uint64_t* myend;
    size_t count;
    uint64_t items[1];

    // src: reasoned name
    void ReserveAndCopy(size_t cap);
};


extern "C" void __fastcall std_vector_Reallocate_ElementNode(Holder* self, size_t n);
extern "C" void __fastcall std_vector_Reserve_ElementNode(Holder* self, size_t n);

// Reserves vector capacity and appends each stored item into the buffer.
void Holder::ReserveAndCopy(size_t cap) {
    if ((size_t)(myend - myfirst) < cap) {
        if (cap > 0x1fffffffffffffffULL) {
            std::_Xlength_error("vector<T> too long");
        }
        std_vector_Reallocate_ElementNode(this, cap);
    }
    for (size_t i = 0; i < count; ++i) {
        const uint64_t* ptr = &items[i];
        uint64_t* last = mylast;
        if (ptr < last && myfirst <= ptr) {
            size_t off = ptr - myfirst;
            if (last == myend) {
                std_vector_Reserve_ElementNode(this, 1);
            }
            if (mylast) {
                *mylast = myfirst[off];
            }
        } else {
            if (last == myend) {
                std_vector_Reserve_ElementNode(this, 1);
            }
            if (mylast) {
                *mylast = *ptr;
            }
        }
        ++mylast;
    }
}
}   // namespace ns_bnet_impl_FixedVector_CopyStaticToDynamic_ElementNode_25

// @f4 0x1426affa0
namespace ns_bnet_impl_FixedVector_CopyStaticToDynamic_FixedString_128_16 {
namespace std {
    __declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char*);

}

extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* ptr);


struct Elem {
    void* ptr;
    void* last;
    void* end;
    uint8_t post[0x88];
};

struct DynArray;
extern void std_vector_Reallocate_FixedString_128(DynArray* self, size_t count);
extern void std_vector_push_back_FixedString_128(DynArray* self, const Elem& val);

struct DynArray {
    Elem* m_first;
    Elem* m_last;
    Elem* m_end;
    size_t m_inlineSize;
    Elem m_inlineBuf[1];

    // src: reasoned name (migrate inline element buffer to dynamic vector storage)
    void MigrateToDynamic(size_t newCap);
};

void DynArray::MigrateToDynamic(size_t newCap) {
    if (static_cast<size_t>(m_end - m_first) < newCap) {
        if (newCap > static_cast<size_t>(0x199999999999999ULL)) {
            std::_Xlength_error("vector<T> too long");
        }
        std_vector_Reallocate_FixedString_128(this, newCap);
    }
    for (size_t i = 0; i < m_inlineSize; ++i) {
        std_vector_push_back_FixedString_128(this, m_inlineBuf[i]);
    }
    for (size_t i = 0; i < m_inlineSize; ++i) {
        if (m_inlineBuf[i].ptr) {
            bnet_impl_detail_ToValue_ctor_helper(m_inlineBuf[i].ptr);
            m_inlineBuf[i].ptr = 0;
            m_inlineBuf[i].last = 0;
            m_inlineBuf[i].end = 0;
        }
    }
}
}   // namespace ns_bnet_impl_FixedVector_CopyStaticToDynamic_FixedString_128_16

// @f4 0x1426b0080
namespace ns_bnet_impl_FixedVector_CopyStaticToDynamic_JsonSubString_10 {
namespace std {
    __declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char*);
}

struct Elem { uint64_t v[2]; };

struct DynArray;
extern void std_vector_Reallocate_JsonSubString(DynArray* self, size_t count);
extern void std_vector_Reserve_JsonSubString(DynArray* self, size_t count);

static inline void Construct(Elem* dst, const Elem& src) { new (dst) Elem(src); }

struct DynArray {
    Elem* m_first;
    Elem* m_last;
    Elem* m_end;
    size_t m_inlineSize;
    Elem m_inlineBuf[1];

    // src: reasoned name (migrate inline POD buffer to dynamic vector storage)
    void MigrateToDynamic(size_t newCap);
};

void DynArray::MigrateToDynamic(size_t newCap) {
    if (static_cast<size_t>(m_end - m_first) < newCap) {
        if (newCap > static_cast<size_t>(0xfffffffffffffffULL)) {
            std::_Xlength_error("vector<T> too long");
        }
        std_vector_Reallocate_JsonSubString(this, newCap);
    }
    for (size_t i = 0; i < m_inlineSize; ++i) {
        const Elem& val = m_inlineBuf[i];
        if (&val < m_last && m_first <= &val) {
            size_t idx = static_cast<size_t>(&val - m_first);
            if (m_last == m_end) {
                std_vector_Reserve_JsonSubString(this, 1);
            }
            Construct(m_last, m_first[idx]);
            ++m_last;
        } else {
            if (m_last == m_end) {
                std_vector_Reserve_JsonSubString(this, 1);
            }
            Construct(m_last, val);
            ++m_last;
        }
    }
}
}   // namespace ns_bnet_impl_FixedVector_CopyStaticToDynamic_JsonSubString_10

// @f4 0x1426b0180
namespace ns_bnet_impl_FixedVector_CopyStaticToDynamic_Price {
// A 0x710-byte record.
struct LargeRecord
{
    uint8_t recordData[0x710];
};

// Owner of a record vector and a fixed block of records filled into it.
struct RecordSet
{
    std::vector<LargeRecord> records;  // 0x00
    uint64_t count;                    // 0x18
    LargeRecord pending[1];            // 0x20, count entries
};

void std_vector_Reallocate_Price(std::vector<LargeRecord>* records, size_t capacity);
void std_vector_push_back_Price(RecordSet* set, LargeRecord* record);
void bnet_impl_FixedVector_ClearStaticBuffer_Price(RecordSet* set);

// Reserves room for capacity records, adds every pending record, then finishes the set.
void bnet_impl_FixedVector_CopyStaticToDynamic_Price(RecordSet* set, size_t capacity)
{
    if (set->records.capacity() < capacity)
    {
        if (set->records.max_size() < capacity)
            std::_Xlength_error("vector<T> too long");
        std_vector_Reallocate_Price(&set->records, capacity);
    }
    for (uint64_t i = 0; i < set->count; ++i)
        std_vector_push_back_Price(set, &set->pending[i]);
    bnet_impl_FixedVector_ClearStaticBuffer_Price(set);
}
}   // namespace ns_bnet_impl_FixedVector_CopyStaticToDynamic_Price

// @f4 0x1426b0230
namespace ns_bnet_impl_FixedVector_CopyStaticToDynamic_UgcAuthor {
namespace std {
    __declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char*);

}

extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* ptr);


struct Elem {
    void* ptr;
    void* last;
    void* end;
    uint8_t post[0x30];
};

struct DynArray;
extern void std_vector_Reallocate_UgcAuthor(DynArray* self, size_t count);
extern void std_vector_push_back_UgcAuthor(DynArray* self, const Elem& val);

struct DynArray {
    Elem* m_first;
    Elem* m_last;
    Elem* m_end;
    size_t m_inlineSize;
    Elem m_inlineBuf[1];

    // src: reasoned name (migrate inline element buffer to dynamic vector storage)
    void MigrateToDynamic(size_t newCap);
};

void DynArray::MigrateToDynamic(size_t newCap) {
    if (static_cast<size_t>(m_end - m_first) < newCap) {
        if (newCap > static_cast<size_t>(0x38e38e38e38e38eULL)) {
            std::_Xlength_error("vector<T> too long");
        }
        std_vector_Reallocate_UgcAuthor(this, newCap);
    }
    for (size_t i = 0; i < m_inlineSize; ++i) {
        std_vector_push_back_UgcAuthor(this, m_inlineBuf[i]);
    }
    for (size_t i = 0; i < m_inlineSize; ++i) {
        if (m_inlineBuf[i].ptr) {
            bnet_impl_detail_ToValue_ctor_helper(m_inlineBuf[i].ptr);
            m_inlineBuf[i].ptr = 0;
            m_inlineBuf[i].last = 0;
            m_inlineBuf[i].end = 0;
        }
    }
}
}   // namespace ns_bnet_impl_FixedVector_CopyStaticToDynamic_UgcAuthor

// @f4 0x1426b0310
namespace ns_bnet_impl_FixedVector_CopyStaticToDynamic_UgcComment {
namespace std {
    __declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char*);
}

struct Elem {
    uint8_t raw[0x4a0];
};

struct DynArray;
extern void std_vector_Reallocate_UgcComment(DynArray* self, size_t count);
extern void std_vector_push_back_UgcComment(DynArray* self, const Elem& val);
extern void bnet_UgcComment_dtor(Elem* elem);

struct DynArray {
    Elem* m_first;
    Elem* m_last;
    Elem* m_end;
    size_t m_inlineSize;
    Elem m_inlineBuf[1];

    // src: reasoned name (migrate inline element buffer to dynamic vector storage)
    void MigrateToDynamic(size_t newCap);
};

void DynArray::MigrateToDynamic(size_t newCap) {
    if (static_cast<size_t>(m_end - m_first) < newCap) {
        if (newCap > static_cast<size_t>(0x3759f22983759fULL)) {
            std::_Xlength_error("vector<T> too long");
        }
        std_vector_Reallocate_UgcComment(this, newCap);
    }
    for (size_t i = 0; i < m_inlineSize; ++i) {
        std_vector_push_back_UgcComment(this, m_inlineBuf[i]);
    }
    for (size_t i = 0; i < m_inlineSize; ++i) {
        bnet_UgcComment_dtor(&m_inlineBuf[i]);
    }
}
}   // namespace ns_bnet_impl_FixedVector_CopyStaticToDynamic_UgcComment

// @f4 0x1426b03f0
namespace ns_bnet_impl_FixedVector_CopyStaticToDynamic_UgcContent {
namespace std {
    __declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char*);
}

struct Elem {
    uint8_t raw[0xbfe0];
};

struct DynArray;
extern void std_vector_Reallocate_UgcContent(DynArray* self, size_t count);
extern void std_vector_push_back_UgcContent(DynArray* self, const Elem& val);
extern void bnet_UgcContent_dtor(Elem* elem);

struct DynArray {
    Elem* m_first;
    Elem* m_last;
    Elem* m_end;
    size_t m_inlineSize;
    Elem m_inlineBuf[1];

    // src: reasoned name (migrate inline element buffer to dynamic vector storage)
    void MigrateToDynamic(size_t newCap);
};

void DynArray::MigrateToDynamic(size_t newCap) {
    if (static_cast<size_t>(m_end - m_first) < newCap) {
        if (newCap > static_cast<size_t>(0x1558e42606566ULL)) {
            std::_Xlength_error("vector<T> too long");
        }
        std_vector_Reallocate_UgcContent(this, newCap);
    }
    for (size_t i = 0; i < m_inlineSize; ++i) {
        std_vector_push_back_UgcContent(this, m_inlineBuf[i]);
    }
    for (size_t i = 0; i < m_inlineSize; ++i) {
        bnet_UgcContent_dtor(&m_inlineBuf[i]);
    }
}
}   // namespace ns_bnet_impl_FixedVector_CopyStaticToDynamic_UgcContent

// @f4 0x1426b04d0
namespace ns_bnet_impl_FixedVector_CopyStaticToDynamic_UgcNotification {
struct StagedRecord
{
    uint8_t recordData[512];
};

struct StagedRecordVector
{
    StagedRecord* first;
    StagedRecord* last;
    StagedRecord* limit;
    size_t stagedCount;

    StagedRecord* StagedRecords()
    {
        return reinterpret_cast<StagedRecord*>(this + 1);
    }

    void bnet_impl_FixedVector_CopyStaticToDynamic_UgcNotification(size_t capacity);
};

void std_vector_Reallocate_UgcNotification(StagedRecordVector* records, size_t capacity);
void std_vector_push_back_UgcNotification(StagedRecordVector* records, const StagedRecord& record);
void bnet_UgcNotification_dtor(StagedRecord* record);

void StagedRecordVector::bnet_impl_FixedVector_CopyStaticToDynamic_UgcNotification(size_t capacity)
{
    if (static_cast<size_t>(limit - first) < capacity)
    {
        if (capacity > size_t(-1) / sizeof(StagedRecord))
            std::_Xlength_error("vector<T> too long");
        std_vector_Reallocate_UgcNotification(this, capacity);
    }

    for (size_t index = 0; index < stagedCount; ++index)
        std_vector_push_back_UgcNotification(this, StagedRecords()[index]);

    for (size_t index = 0; index < stagedCount; ++index)
        bnet_UgcNotification_dtor(&StagedRecords()[index]);
}
}   // namespace ns_bnet_impl_FixedVector_CopyStaticToDynamic_UgcNotification

// @f4 0x1426b0590
namespace ns_bnet_impl_FixedVector_CopyStaticToDynamic_UgcReleaseNote {
namespace std {
    __declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char*);
}

struct Elem {
    uint8_t raw[0x330];
};

struct DynArray;
extern void std_vector_Reallocate_UgcReleaseNote(DynArray* self, size_t count);
extern void std_vector_push_back_UgcReleaseNote(DynArray* self, const Elem& val);
extern void bnet_UgcReleaseNote_dtor(Elem* elem);

struct DynArray {
    Elem* m_first;
    Elem* m_last;
    Elem* m_end;
    size_t m_inlineSize;
    Elem m_inlineBuf[1];

    // src: reasoned name (migrate inline element buffer to dynamic vector storage)
    void MigrateToDynamic(size_t newCap);
};

void DynArray::MigrateToDynamic(size_t newCap) {
    if (static_cast<size_t>(m_end - m_first) < newCap) {
        if (newCap > static_cast<size_t>(0x50505050505050ULL)) {
            std::_Xlength_error("vector<T> too long");
        }
        std_vector_Reallocate_UgcReleaseNote(this, newCap);
    }
    for (size_t i = 0; i < m_inlineSize; ++i) {
        std_vector_push_back_UgcReleaseNote(this, m_inlineBuf[i]);
    }
    for (size_t i = 0; i < m_inlineSize; ++i) {
        bnet_UgcReleaseNote_dtor(&m_inlineBuf[i]);
    }
}
}   // namespace ns_bnet_impl_FixedVector_CopyStaticToDynamic_UgcReleaseNote

// @f4 0x1426b0760
// Returns its argument unchanged.
void* bnet_impl_FixedVector_GetRefDynamicBuffer_ElementNode_10(void* object)
{
    return object;
}

// @f4 0x1426b0770
// Returns its argument unchanged.
void* bnet_impl_FixedVector_GetRefDynamicBuffer_ElementNode_10_2(void* object)
{
    return object;
}

// @f4 0x1426b0780
// Returns its argument unchanged.
void* bnet_impl_FixedVector_GetRefDynamicBuffer_ElementNode_16(void* object)
{
    return object;
}

// @f4 0x1426b0790
// Returns its argument unchanged.
void* bnet_impl_FixedVector_GetRefDynamicBuffer_ElementNode_16_2(void* object)
{
    return object;
}

// @f4 0x1426b07a0
// Returns its argument unchanged.
void* bnet_impl_FixedVector_GetRefDynamicBuffer_ElementNode_20(void* object)
{
    return object;
}

// @f4 0x1426b07b0
// Returns its argument unchanged.
void* bnet_impl_FixedVector_GetRefDynamicBuffer_ElementNode_20_2(void* object)
{
    return object;
}

// @f4 0x1426b07c0
// Returns its argument unchanged.
void* bnet_impl_FixedVector_GetRefDynamicBuffer_ElementNode_25(void* object)
{
    return object;
}

// @f4 0x1426b07d0
// Returns its argument unchanged.
void* bnet_impl_FixedVector_GetRefDynamicBuffer_ElementNode_25_2(void* object)
{
    return object;
}

// @f4 0x1426b07e0
// Returns its argument unchanged.
void* bnet_impl_FixedVector_GetRefDynamicBuffer_JsonSubString_10(void* object)
{
    return object;
}

// @f4 0x1426b07f0
// Returns its argument unchanged.
void* bnet_impl_FixedVector_GetRefDynamicBuffer_JsonSubString_10_2(void* object)
{
    return object;
}

// @f4 0x1426b0800
// Returns its argument unchanged.
void* bnet_impl_FixedVector_GetRefDynamicBuffer_UgcComment_20(void* object)
{
    return object;
}

// @f4 0x1426b0810
// Returns its argument unchanged.
void* bnet_impl_FixedVector_GetRefDynamicBuffer_UgcComment_20_2(void* object)
{
    return object;
}

// @f4 0x1426b09f0
// Always true (a trivial override).
bool bnet_impl_FixedVector_IsOverflowEnabled_ElementNode_10()
{
    return true;
}

// @f4 0x1426b0a00
// Always true (a trivial override).
bool bnet_impl_FixedVector_IsOverflowEnabled_ElementNode_16()
{
    return true;
}

// @f4 0x1426b0a10
// Always true (a trivial override).
bool bnet_impl_FixedVector_IsOverflowEnabled_ElementNode_20()
{
    return true;
}

// @f4 0x1426b0a20
// Always true (a trivial override).
bool bnet_impl_FixedVector_IsOverflowEnabled_ElementNode_25()
{
    return true;
}

// @f4 0x1426b0a30
// Always true (a trivial override).
bool bnet_impl_FixedVector_IsOverflowEnabled_FixedString_128()
{
    return true;
}

// @f4 0x1426b0a40
// Always true (a trivial override).
bool bnet_impl_FixedVector_IsOverflowEnabled_JsonSubString_10()
{
    return true;
}

// @f4 0x1426b0a50
// Always true (a trivial override).
bool bnet_impl_FixedVector_IsOverflowEnabled_VCCS()
{
    return true;
}

// @f4 0x1426b0a60
// Always true (a trivial override).
bool bnet_impl_FixedVector_IsOverflowEnabled_UgcAuthor()
{
    return true;
}

// @f4 0x1426b0a70
// Always true (a trivial override).
bool bnet_impl_FixedVector_IsOverflowEnabled_UgcComment()
{
    return true;
}

// @f4 0x1426b0a80
// Always true (a trivial override).
bool bnet_impl_FixedVector_IsOverflowEnabled_UgcContent()
{
    return true;
}

// @f4 0x1426b0a90
// Always true (a trivial override).
bool bnet_impl_FixedVector_IsOverflowEnabled_UgcNotification()
{
    return true;
}

// @f4 0x1426b0aa0
// Always true (a trivial override).
bool bnet_impl_FixedVector_IsOverflowEnabled_UgcReleaseNote()
{
    return true;
}

// @f4 0x1426b0ac0
namespace ns_bnet_impl_FixedVector_IsUsingDynamicBuffer_ElementNode_10 {
class TESFileArray;
class TESForm {
public:
    bool bnet_impl_FixedVector_IsUsingDynamicBuffer_ElementNode_10();

    void* vtable;
    TESFileArray* SourceFiles_pArray;
};

bool TESForm::bnet_impl_FixedVector_IsUsingDynamicBuffer_ElementNode_10()
{
    return vtable != SourceFiles_pArray;
}
}   // namespace ns_bnet_impl_FixedVector_IsUsingDynamicBuffer_ElementNode_10

// @f4 0x1426b0ad0
namespace ns_bnet_impl_FixedVector_IsUsingDynamicBuffer_ElementNode_16 {
class TESFileArray;
class TESForm {
public:
    bool bnet_impl_FixedVector_IsUsingDynamicBuffer_ElementNode_16();

    void* vtable;
    TESFileArray* SourceFiles_pArray;
};

bool TESForm::bnet_impl_FixedVector_IsUsingDynamicBuffer_ElementNode_16()
{
    return vtable != SourceFiles_pArray;
}
}   // namespace ns_bnet_impl_FixedVector_IsUsingDynamicBuffer_ElementNode_16

// @f4 0x1426b0ae0
namespace ns_bnet_impl_FixedVector_IsUsingDynamicBuffer_ElementNode_20 {
class TESFileArray;
class TESForm {
public:
    bool bnet_impl_FixedVector_IsUsingDynamicBuffer_ElementNode_20();

    void* vtable;
    TESFileArray* SourceFiles_pArray;
};

bool TESForm::bnet_impl_FixedVector_IsUsingDynamicBuffer_ElementNode_20()
{
    return vtable != SourceFiles_pArray;
}
}   // namespace ns_bnet_impl_FixedVector_IsUsingDynamicBuffer_ElementNode_20

// @f4 0x1426b0af0
namespace ns_bnet_impl_FixedVector_IsUsingDynamicBuffer_ElementNode_25 {
class TESFileArray;
class TESForm {
public:
    bool bnet_impl_FixedVector_IsUsingDynamicBuffer_ElementNode_25();

    void* vtable;
    TESFileArray* SourceFiles_pArray;
};

bool TESForm::bnet_impl_FixedVector_IsUsingDynamicBuffer_ElementNode_25()
{
    return vtable != SourceFiles_pArray;
}
}   // namespace ns_bnet_impl_FixedVector_IsUsingDynamicBuffer_ElementNode_25

// @f4 0x1426b0b00
namespace ns_bnet_impl_FixedVector_IsUsingDynamicBuffer_JsonSubString_10 {
class TESFileArray;
class TESForm {
public:
    bool bnet_impl_FixedVector_IsUsingDynamicBuffer_JsonSubString_10();

    void* vtable;
    TESFileArray* SourceFiles_pArray;
};

bool TESForm::bnet_impl_FixedVector_IsUsingDynamicBuffer_JsonSubString_10()
{
    return vtable != SourceFiles_pArray;
}
}   // namespace ns_bnet_impl_FixedVector_IsUsingDynamicBuffer_JsonSubString_10

// @f4 0x1426b0b10
namespace ns_bnet_impl_FixedVector_IsUsingDynamicBuffer_UgcComment {
class TESFileArray;
class TESForm {
public:
    bool IsInitialized();

    void* vtable;
    TESFileArray* SourceFiles_pArray;
};

bool TESForm::IsInitialized()
{
    return vtable != SourceFiles_pArray;
}
}   // namespace ns_bnet_impl_FixedVector_IsUsingDynamicBuffer_UgcComment

// @f4 0x1426b0b20
// Returns the record unchanged; no field is read.
void* bnet_impl_FixedVector_MoveDynamicBuffer_FixedString_16(void* self)
{
    return self;
}

// @f4 0x1426b0b30
// Returns its argument unchanged.
void* bnet_impl_FixedVector_MoveDynamicBuffer_64_40(void* object)
{
    return object;
}

// @f4 0x1426b0b40
// Returns its argument unchanged.
void* bnet_impl_FixedVector_MoveDynamicBuffer_128_16(void* object)
{
    return object;
}

// @f4 0x1426b0b50
// Returns its argument unchanged.
void* bnet_impl_FixedVector_MoveDynamicBuffer_MediaImage(void* object)
{
    return object;
}

// @f4 0x1426b0b60
// Returns its argument unchanged.
void* bnet_impl_FixedVector_MoveDynamicBuffer_MediaImageFile(void* object)
{
    return object;
}

// @f4 0x1426b0b70
// Returns its argument unchanged.
void* bnet_impl_FixedVector_MoveDynamicBuffer_MediaLink(void* object)
{
    return object;
}

// @f4 0x1426b0b80
// Returns its argument unchanged.
void* bnet_impl_FixedVector_MoveDynamicBuffer_VCCS(void* object)
{
    return object;
}

// @f4 0x1426b0b90
// Returns the record unchanged; no field is read.
void* bnet_impl_FixedVector_MoveDynamicBuffer_UgcReleaseNote(void* self)
{
    return self;
}

// @f4 0x1426b0ba0
// Returns its argument unchanged.
void* bnet_impl_FixedVector_MoveDynamicBuffer_Platform(void* object)
{
    return object;
}

// @f4 0x1426b0d10
uintptr_t bnet_impl_FixedVector_StaticBuffer_ElementNode_10_1(uintptr_t rcx, uintptr_t rdx)
{
    return rcx + (rdx + 4) * 8;
}

// @f4 0x1426b0d20
uintptr_t bnet_impl_FixedVector_StaticBuffer_ElementNode_10_1_2(uintptr_t rcx, uintptr_t rdx)
{
    return rcx + (rdx + 4) * 8;
}

// @f4 0x1426b0d30
uintptr_t bnet_impl_FixedVector_StaticBuffer_ElementNode_16(uintptr_t rcx, uintptr_t rdx)
{
    return rcx + (rdx + 4) * 8;
}

// @f4 0x1426b0d40
uintptr_t bnet_impl_FixedVector_StaticBuffer_ElementNode_20_1(uintptr_t rcx, uintptr_t rdx)
{
    return rcx + (rdx + 4) * 8;
}

// @f4 0x1426b0d50
uintptr_t bnet_impl_FixedVector_StaticBuffer_ElementNode_20_1_2(uintptr_t rcx, uintptr_t rdx)
{
    return rcx + (rdx + 4) * 8;
}

// @f4 0x1426b0d60
uintptr_t bnet_impl_FixedVector_StaticBuffer_ElementNode_25_1(uintptr_t rcx, uintptr_t rdx)
{
    return rcx + (rdx + 4) * 8;
}

// @f4 0x1426b0d70
uintptr_t bnet_impl_FixedVector_StaticBuffer_ElementNode_25_1_2(uintptr_t rcx, uintptr_t rdx)
{
    return rcx + (rdx + 4) * 8;
}

// @f4 0x1426b0d80
namespace ns_bnet_impl_FixedVector_StaticBuffer_JsonSubString_10_1 {
struct Entry10
{
	void* pA;
	void* pB;
};

Entry10* bnet_impl_FixedVector_StaticBuffer_JsonSubString_10_1(Entry10* apThis, __int64 aiIndex)
{
	return &apThis[aiIndex + 2];
}
}   // namespace ns_bnet_impl_FixedVector_StaticBuffer_JsonSubString_10_1

// @f4 0x1426b0d90
namespace ns_bnet_impl_FixedVector_StaticBuffer_JsonSubString_10_1_2 {
struct Entry10
{
	void* pA;
	void* pB;
};

Entry10* bnet_impl_FixedVector_StaticBuffer_JsonSubString_10_1_2(Entry10* apThis, __int64 aiIndex)
{
	return &apThis[aiIndex + 2];
}
}   // namespace ns_bnet_impl_FixedVector_StaticBuffer_JsonSubString_10_1_2

// @f4 0x1426b0da0
namespace ns_bnet_impl_FixedVector_StaticBuffer_JsonSubString_40_1_2 {
struct Entry10
{
	void* pA;
	void* pB;
};

Entry10* bnet_impl_FixedVector_StaticBuffer_JsonSubString_40_1_2(Entry10* apThis, __int64 aiIndex)
{
	return &apThis[aiIndex + 2];
}
}   // namespace ns_bnet_impl_FixedVector_StaticBuffer_JsonSubString_40_1_2

// @f4 0x1426b0db0
struct Obj {
    char m_pad[1];
};
void* bnet_impl_FixedVector_StaticBuffer_UgcComment(Obj* self, __int64 i) { return self + 0x20 + i * 0x4a0; }

// @f4 0x1426b2420
// src: REASONED returns the last slot address using external storage or the buffer embedded in the object.
uintptr_t LastSlotAddressStride710(const uintptr_t* fields) {
    const uintptr_t offset = fields[3] * 0x710;
    const uintptr_t base = fields[0];
    if (base != fields[1]) {
        return offset - 0x710 + base;
    }
    return offset - 0x6f0 + reinterpret_cast<uintptr_t>(fields);
}

// @f4 0x1426b2450
struct bnet_impl_FixedVector_back_UgcAuthor_Element
{
    uint8_t data[0x48];
};

// Reasoned: small-buffer array: the last element, in the heap storage or the inline storage (0x28).
struct bnet_impl_FixedVector_back_UgcAuthor_Array
{
    bnet_impl_FixedVector_back_UgcAuthor_Element* bnet_impl_FixedVector_back_UgcAuthor();

    bnet_impl_FixedVector_back_UgcAuthor_Element* begin; // 0x00
    bnet_impl_FixedVector_back_UgcAuthor_Element* end;   // 0x08
    uint64_t               unk10;
    uint64_t               count; // 0x18
    bnet_impl_FixedVector_back_UgcAuthor_Element  local[1]; // 0x20
};

bnet_impl_FixedVector_back_UgcAuthor_Element* bnet_impl_FixedVector_back_UgcAuthor_Array::bnet_impl_FixedVector_back_UgcAuthor()
{
    if (begin != end)
        return &begin[count - 1];
    return &local[count - 1];
}

// @f4 0x1426b2480
// src: REASONED returns the last slot address using external storage or the buffer embedded in the object.
uintptr_t LastSlotAddressStride4A0(const uintptr_t* fields) {
    const uintptr_t offset = fields[3] * 0x4a0;
    const uintptr_t base = fields[0];
    if (base != fields[1]) {
        return offset - 0x4a0 + base;
    }
    return offset - 0x480 + reinterpret_cast<uintptr_t>(fields);
}

// @f4 0x1426b24b0
// src: REASONED returns the last slot address using external storage or the buffer embedded in the object.
uintptr_t LastSlotAddressStrideBFE0(const uintptr_t* fields) {
    const uintptr_t offset = fields[3] * 0xbfe0;
    const uintptr_t base = fields[0];
    if (base != fields[1]) {
        return offset - 0xbfe0 + base;
    }
    return offset - 0xbfc0 + reinterpret_cast<uintptr_t>(fields);
}

// @f4 0x1426b24e0
namespace ns_bnet_impl_FixedVector_back_UgcNotification {
struct Entry {
    char data[0x200];
};
struct Object {
    Entry* begin;      // 00
    Entry* end;        // 08
    char pad10[8];
    size_t count;                // 18
    Entry inlineData[1];  // 20
};

// The last element: in the heap array when there is one, else in the inline storage at +0x20.
Entry* bnet_impl_FixedVector_back_UgcNotification(Object* object)
{
    size_t count = object->count;
    Entry* begin = object->begin;
    if (begin != object->end) {
        return &begin[count - 1];
    }
    return &object->inlineData[count - 1];
}
}   // namespace ns_bnet_impl_FixedVector_back_UgcNotification

// @f4 0x1426b2510
// src: REASONED returns the last slot address using external storage or the buffer embedded in the object.
uintptr_t LastSlotAddressStride330(const uintptr_t* fields) {
    const uintptr_t offset = fields[3] * 0x330;
    const uintptr_t base = fields[0];
    if (base != fields[1]) {
        return offset - 0x330 + base;
    }
    return offset - 0x310 + reinterpret_cast<uintptr_t>(fields);
}

// @f4 0x1426b25d0
namespace ns_bnet_impl_FixedVector_begin_ElementNode_16 {
struct StandInStruct {
    void* first;
    void* second;

};

void* bnet_impl_FixedVector_begin_ElementNode_16(StandInStruct* obj)
{
    if (obj->first == obj->second) {
        return reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(obj) + 0x20);
    }
    return obj->first;
}
}   // namespace ns_bnet_impl_FixedVector_begin_ElementNode_16

// @f4 0x1426b25e0
namespace ns_bnet_impl_FixedVector_begin_ElementNode_32 {
struct StandInStruct {
    void* first;
    void* second;

};

void* bnet_impl_FixedVector_begin_ElementNode_32(StandInStruct* obj)
{
    if (obj->first == obj->second) {
        return reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(obj) + 0x20);
    }
    return obj->first;
}
}   // namespace ns_bnet_impl_FixedVector_begin_ElementNode_32

// @f4 0x1426b26b0
namespace ns_bnet_impl_FixedVector_capacity_ElementNode_10 {
// Three positions in an array of uint64_t.  src: reasoned name
struct Span {
    uint64_t* first;
    uint64_t* second;
    uint64_t* third;

    int64_t bnet_impl_FixedVector_capacity_ElementNode_10() const;
};

// The count from first to third, or 10 when the span is empty.
int64_t Span::bnet_impl_FixedVector_capacity_ElementNode_10() const
{
    return first != second ? third - first : 10;
}
}   // namespace ns_bnet_impl_FixedVector_capacity_ElementNode_10

// @f4 0x1426b26d0
namespace ns_bnet_impl_FixedVector_capacity_ElementNode_16 {
// Three positions in an array of uint64_t.  src: reasoned name
struct Span {
    uint64_t* first;
    uint64_t* second;
    uint64_t* third;

    int64_t bnet_impl_FixedVector_capacity_ElementNode_16() const;
};

// The count from first to third, or 16 when the span is empty.
int64_t Span::bnet_impl_FixedVector_capacity_ElementNode_16() const
{
    return first != second ? third - first : 16;
}
}   // namespace ns_bnet_impl_FixedVector_capacity_ElementNode_16

// @f4 0x1426b26f0
namespace ns_bnet_impl_FixedVector_capacity_ElementNode_20 {
// Three positions in an array of uint64_t.  src: reasoned name
struct Span {
    uint64_t* first;
    uint64_t* second;
    uint64_t* third;

    int64_t bnet_impl_FixedVector_capacity_ElementNode_20() const;
};

// The count from first to third, or 20 when the span is empty.
int64_t Span::bnet_impl_FixedVector_capacity_ElementNode_20() const
{
    return first != second ? third - first : 20;
}
}   // namespace ns_bnet_impl_FixedVector_capacity_ElementNode_20

// @f4 0x1426b2710
namespace ns_bnet_impl_FixedVector_capacity_ElementNode_25 {
struct Range
{
    int64_t* first;     // 0x00
    int64_t* last;      // 0x08
    int64_t* cursor;    // 0x10

    int64_t bnet_impl_FixedVector_capacity_ElementNode_25();
};

int64_t Range::bnet_impl_FixedVector_capacity_ElementNode_25()
{
    if (first != last)
        return cursor - first;
    return 25;
}
}   // namespace ns_bnet_impl_FixedVector_capacity_ElementNode_25

// @f4 0x1426b2730
// A block of 160-byte slots: the current pointer sits at 0x10.  src: reasoned name
struct SlotBlock
{
    char* m_pBegin;    // 0x00
    char* m_pEnd;      // 0x08
    char* m_pCurrent;  // 0x10
};

// src: reasoned name — the slot count, with the small-buffer size for an empty block.
size_t SlotBlock_GetCount(const SlotBlock* block)
{
    if (block->m_pBegin != block->m_pEnd)
        return (size_t)((block->m_pCurrent - block->m_pBegin) / 160);

    return 16;
}

// @f4 0x1426b2770
namespace ns_bnet_impl_FixedVector_capacity_JsonSubString_10 {
struct Entry {
    char data[0x10];
};
struct Object {
    Entry* begin;     // 00
    Entry* end;       // 08
    Entry* capacity;  // 10
};

// The capacity in entries, or 10 when the array is empty.
size_t bnet_impl_FixedVector_capacity_JsonSubString_10(Object* object)
{
    Entry* begin = object->begin;
    if (begin != object->end) {
        return object->capacity - begin;
    }
    return 10;
}
}   // namespace ns_bnet_impl_FixedVector_capacity_JsonSubString_10

// @f4 0x1426b2790
namespace ns_bnet_impl_FixedVector_capacity_Price {
struct Entry {
    char data[0x710];
};
struct Object {
    Entry* begin;     // 00
    Entry* end;       // 08
    Entry* capacity;  // 10
};

// The capacity in entries, or 8 when the array is empty.
size_t bnet_impl_FixedVector_capacity_Price(Object* object)
{
    Entry* begin = object->begin;
    if (begin != object->end) {
        return object->capacity - begin;
    }
    return 8;
}
}   // namespace ns_bnet_impl_FixedVector_capacity_Price

// @f4 0x1426b27d0
namespace ns_bnet_impl_FixedVector_capacity_UgcAuthor {
struct Entry {
    char data[0x48];
};
struct Object {
    Entry* begin;     // 00
    Entry* end;       // 08
    Entry* capacity;  // 10
};

// The capacity in entries, or 20 when the array is empty.
size_t bnet_impl_FixedVector_capacity_UgcAuthor(Object* object)
{
    Entry* begin = object->begin;
    if (begin != object->end) {
        return object->capacity - begin;
    }
    return 20;
}
}   // namespace ns_bnet_impl_FixedVector_capacity_UgcAuthor

// @f4 0x1426b2810
namespace ns_bnet_impl_FixedVector_capacity_UgcComment {
struct Buffer
{
    uint8_t* begin;
    uint8_t* end;
    uint8_t* capacity;
};

int64_t bnet_impl_FixedVector_capacity_UgcComment(Buffer* object)
{
    uint8_t* begin = object->begin;
    if (begin != object->end) {
        int64_t count = object->capacity - begin;
        return count / 1184;
    }
    return 0x14;
}
}   // namespace ns_bnet_impl_FixedVector_capacity_UgcComment

// @f4 0x1426b2850
namespace ns_bnet_impl_FixedVector_capacity_UgcContent {
struct Element
{
    char data[49120];
};

struct Vector
{
    Element* first;       // 0x00
    Element* last;        // 0x08
    Element* end;         // 0x10

    int64_t bnet_impl_FixedVector_capacity_UgcContent();
};

int64_t Vector::bnet_impl_FixedVector_capacity_UgcContent()
{
    if (first != last)
        return end - first;
    return 25;
}
}   // namespace ns_bnet_impl_FixedVector_capacity_UgcContent

// @f4 0x1426b2890
namespace ns_bnet_impl_FixedVector_capacity_UgcNotification {
struct Entry {
    char data[0x200];
};
struct Object {
    Entry* begin;     // 00
    Entry* end;       // 08
    Entry* capacity;  // 10
};

// The capacity in entries, or 20 when the array is empty.
size_t bnet_impl_FixedVector_capacity_UgcNotification(Object* object)
{
    Entry* begin = object->begin;
    if (begin != object->end) {
        return object->capacity - begin;
    }
    return 20;
}
}   // namespace ns_bnet_impl_FixedVector_capacity_UgcNotification

// @f4 0x1426b28b0
namespace ns_bnet_impl_FixedVector_capacity_UgcReleaseNote {
struct Entry {
    char data[0x330];
};
struct Object {
    Entry* begin;     // 00
    Entry* end;       // 08
    Entry* capacity;  // 10
};

// The capacity in entries, or 10 when the array is empty.
size_t bnet_impl_FixedVector_capacity_UgcReleaseNote(Object* object)
{
    Entry* begin = object->begin;
    if (begin != object->end) {
        return object->capacity - begin;
    }
    return 10;
}
}   // namespace ns_bnet_impl_FixedVector_capacity_UgcReleaseNote

// @f4 0x1426b2a50
namespace ns_bnet_impl_FixedVector_cbegin_ElementNode_10 {
struct StandInStruct {
    void* first;
    void* second;

};

void* bnet_impl_FixedVector_cbegin_ElementNode_10(StandInStruct* obj)
{
    if (obj->first == obj->second) {
        return reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(obj) + 0x20);
    }
    return obj->first;
}
}   // namespace ns_bnet_impl_FixedVector_cbegin_ElementNode_10

// @f4 0x1426b2a60
namespace ns_bnet_impl_FixedVector_cbegin_ElementNode_20 {
struct StandInStruct {
    void* first;
    void* second;

};

void* bnet_impl_FixedVector_cbegin_ElementNode_20(StandInStruct* obj)
{
    if (obj->first == obj->second) {
        return reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(obj) + 0x20);
    }
    return obj->first;
}
}   // namespace ns_bnet_impl_FixedVector_cbegin_ElementNode_20

// @f4 0x1426b2a70
namespace ns_bnet_impl_FixedVector_cbegin_ElementNode_25 {
struct StandInStruct {
    void* first;
    void* second;

};

void* bnet_impl_FixedVector_cbegin_ElementNode_25(StandInStruct* obj)
{
    if (obj->first == obj->second) {
        return reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(obj) + 0x20);
    }
    return obj->first;
}
}   // namespace ns_bnet_impl_FixedVector_cbegin_ElementNode_25

// @f4 0x1426b2a80
namespace ns_bnet_impl_FixedVector_cbegin_JsonSubString_10 {
struct StandInStruct {
    void* first;
    void* second;

};

void* bnet_impl_FixedVector_cbegin_JsonSubString_10(StandInStruct* obj)
{
    if (obj->first == obj->second) {
        return reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(obj) + 0x20);
    }
    return obj->first;
}
}   // namespace ns_bnet_impl_FixedVector_cbegin_JsonSubString_10

// @f4 0x1426b2a90
namespace ns_bnet_impl_FixedVector_cbegin_JsonSubString_40 {
struct StandInStruct {
    void* first;
    void* second;

};

void* bnet_impl_FixedVector_cbegin_JsonSubString_40(StandInStruct* obj)
{
    if (obj->first == obj->second) {
        return reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(obj) + 0x20);
    }
    return obj->first;
}
}   // namespace ns_bnet_impl_FixedVector_cbegin_JsonSubString_40

// @f4 0x1426b2aa0
namespace ns_bnet_impl_FixedVector_cend_ElementNode_10 {
struct Object {
    void** begin;     // 00
    void** end;       // 08
    char pad10[8];
    size_t count;     // 18
    void* inlineData[1];  // 20
};

// The element past count: in the heap array when there is one, else in the inline storage at +0x20.
void** bnet_impl_FixedVector_cend_ElementNode_10(Object* object)
{
    void** begin = object->begin;
    size_t count = object->count;
    if (begin != object->end) {
        return &begin[count];
    }
    return &object->inlineData[count];
}
}   // namespace ns_bnet_impl_FixedVector_cend_ElementNode_10

// @f4 0x1426b2ac0
namespace ns_bnet_impl_FixedVector_cend_ElementNode_20 {
struct Object {
    void** begin;     // 00
    void** end;       // 08
    char pad10[8];
    size_t count;     // 18
    void* inlineData[1];  // 20
};

// The element past count: in the heap array when there is one, else in the inline storage at +0x20.
void** bnet_impl_FixedVector_cend_ElementNode_20(Object* object)
{
    void** begin = object->begin;
    size_t count = object->count;
    if (begin != object->end) {
        return &begin[count];
    }
    return &object->inlineData[count];
}
}   // namespace ns_bnet_impl_FixedVector_cend_ElementNode_20

// @f4 0x1426b2ae0
namespace ns_bnet_impl_FixedVector_cend_ElementNode_25 {
struct TargetStruct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

extern "C" uint64_t bnet_impl_FixedVector_cend_ElementNode_25(TargetStruct* self)
{
    uint64_t rdx = self->unk00;
    uint64_t rax = self->unk18;

    if (rdx != self->unk08)
    {
        return (rdx + rax * 8);
    }

    return (uintptr_t)self + (rax + 4) * 8;
}
}   // namespace ns_bnet_impl_FixedVector_cend_ElementNode_25

// @f4 0x1426b2b00
namespace ns_bnet_impl_FixedVector_cend_JsonSubString_10 {
struct Entry {
    char data[0x10];
};
struct Object {
    Entry* begin;      // 00
    Entry* end;        // 08
    char pad10[8];
    size_t count;                // 18
    Entry inlineData[1];  // 20
};

// The element past count: in the heap array when there is one, else in the inline storage at +0x20.
Entry* bnet_impl_FixedVector_cend_JsonSubString_10(Object* object)
{
    Entry* begin = object->begin;
    size_t count = object->count;
    if (begin != object->end) {
        return &begin[count];
    }
    return &object->inlineData[count];
}
}   // namespace ns_bnet_impl_FixedVector_cend_JsonSubString_10

// @f4 0x1426b2b30
namespace ns_bnet_impl_FixedVector_cend_JsonSubString_40 {
struct Entry {
    char data[0x10];
};
struct Object {
    Entry* begin;      // 00
    Entry* end;        // 08
    char pad10[8];
    size_t count;                // 18
    Entry inlineData[1];  // 20
};

// The element past count: in the heap array when there is one, else in the inline storage at +0x20.
Entry* bnet_impl_FixedVector_cend_JsonSubString_40(Object* object)
{
    Entry* begin = object->begin;
    size_t count = object->count;
    if (begin != object->end) {
        return &begin[count];
    }
    return &object->inlineData[count];
}
}   // namespace ns_bnet_impl_FixedVector_cend_JsonSubString_40

// @f4 0x1426b2b60
namespace ns_bnet_impl_FixedVector_clear_ElementNode_10 {
struct TargetStruct
{
    void* unk00;
    void* unk08;
    uint64_t unk10;
    uint64_t unk18;
};

extern "C" void bnet_impl_FixedVector_clear_ElementNode_10(TargetStruct* self)
{
    void* val = self->unk00;
    self->unk18 = 0;
    if (val != self->unk08)
    {
        self->unk08 = val;
    }
}
}   // namespace ns_bnet_impl_FixedVector_clear_ElementNode_10

// @f4 0x1426b2b80
namespace ns_bnet_impl_FixedVector_clear_ElementNode_16 {
struct TargetStruct
{
    void* unk00;
    void* unk08;
    uint64_t unk10;
    uint64_t unk18;
};

extern "C" void bnet_impl_FixedVector_clear_ElementNode_16(TargetStruct* self)
{
    void* val = self->unk00;
    self->unk18 = 0;
    if (val != self->unk08)
    {
        self->unk08 = val;
    }
}
}   // namespace ns_bnet_impl_FixedVector_clear_ElementNode_16

// @f4 0x1426b2ba0
namespace ns_bnet_impl_FixedVector_clear_ElementNode_20 {
struct TargetStruct
{
    void* unk00;
    void* unk08;
    uint64_t unk10;
    uint64_t unk18;
};

extern "C" void bnet_impl_FixedVector_clear_ElementNode_20(TargetStruct* self)
{
    void* val = self->unk00;
    self->unk18 = 0;
    if (val != self->unk08)
    {
        self->unk08 = val;
    }
}
}   // namespace ns_bnet_impl_FixedVector_clear_ElementNode_20

// @f4 0x1426b2bc0
namespace ns_bnet_impl_FixedVector_clear_ElementNode_25 {
struct TargetStruct
{
    void* unk00;
    void* unk08;
    uint64_t unk10;
    uint64_t unk18;
};

extern "C" void bnet_impl_FixedVector_clear_ElementNode_25(TargetStruct* self)
{
    void* val = self->unk00;
    self->unk18 = 0;
    if (val != self->unk08)
    {
        self->unk08 = val;
    }
}
}   // namespace ns_bnet_impl_FixedVector_clear_ElementNode_25

// @f4 0x1426b2be0
namespace ns_bnet_impl_FixedVector_clear_JsonSubString_10 {
struct TargetStruct
{
    void* unk00;
    void* unk08;
    uint64_t unk10;
    uint64_t unk18;
};

extern "C" void bnet_impl_FixedVector_clear_JsonSubString_10(TargetStruct* self)
{
    void* val = self->unk00;
    self->unk18 = 0;
    if (val != self->unk08)
    {
        self->unk08 = val;
    }
}
}   // namespace ns_bnet_impl_FixedVector_clear_JsonSubString_10

// @f4 0x1426b2f40
namespace ns_bnet_impl_FixedVector_end_ElementNode {
struct TargetStruct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

extern "C" uint64_t bnet_impl_FixedVector_end_ElementNode(TargetStruct* self)
{
    uint64_t rdx = self->unk00;
    uint64_t rax = self->unk18;

    if (rdx != self->unk08)
    {
        return (rdx + rax * 8);
    }

    return (uintptr_t)self + (rax + 4) * 8;
}
}   // namespace ns_bnet_impl_FixedVector_end_ElementNode

// @f4 0x1426b3660
extern void bnet_impl_FixedVector_CopyStaticToDynamic_ElementNode_10(void* self, uint64_t newCap);
extern void std_vector_push_back_ElementNode(void* self, const uint64_t* val);

void bnet_impl_FixedVector_push_back_ElementNode_10(void* self, const uint64_t* val)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint64_t* begin = *reinterpret_cast<uint64_t**>(base);
    uint64_t* end = *reinterpret_cast<uint64_t**>(base + 8);
    if (begin == end) {
        uint64_t nextCount = *reinterpret_cast<uint64_t*>(base + 0x18) + 1;
        if (nextCount > 0xa) {
            bnet_impl_FixedVector_CopyStaticToDynamic_ElementNode_10(self, nextCount);
            std_vector_push_back_ElementNode(self, val);
        } else {
            uint64_t* slot = reinterpret_cast<uint64_t*>(base + 0x18 + nextCount * 8);
            if (slot != nullptr) {
                *slot = *val;
            }
            ++(*reinterpret_cast<uint64_t*>(base + 0x18));
            return;
        }
    } else {
        std_vector_push_back_ElementNode(self, val);
    }
    *reinterpret_cast<int64_t*>(base + 0x18) =
        *reinterpret_cast<uint64_t**>(base + 8) - *reinterpret_cast<uint64_t**>(base);
}

// @f4 0x1426b36e0
extern void bnet_impl_FixedVector_CopyStaticToDynamic_ElementNode_16(void* self, uint64_t newCap);
extern void std_vector_push_back_ElementNode(void* self, const uint64_t* val);

void bnet_impl_FixedVector_push_back_ElementNode_16(void* self, const uint64_t* val)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint64_t* begin = *reinterpret_cast<uint64_t**>(base);
    uint64_t* end = *reinterpret_cast<uint64_t**>(base + 8);
    if (begin == end) {
        uint64_t nextCount = *reinterpret_cast<uint64_t*>(base + 0x18) + 1;
        if (nextCount > 0x10) {
            bnet_impl_FixedVector_CopyStaticToDynamic_ElementNode_16(self, nextCount);
            std_vector_push_back_ElementNode(self, val);
        } else {
            uint64_t* slot = reinterpret_cast<uint64_t*>(base + 0x18 + nextCount * 8);
            if (slot != nullptr) {
                *slot = *val;
            }
            ++(*reinterpret_cast<uint64_t*>(base + 0x18));
            return;
        }
    } else {
        std_vector_push_back_ElementNode(self, val);
    }
    *reinterpret_cast<int64_t*>(base + 0x18) =
        *reinterpret_cast<uint64_t**>(base + 8) - *reinterpret_cast<uint64_t**>(base);
}

// @f4 0x1426b3760
extern void bnet_impl_FixedVector_CopyStaticToDynamic_ElementNode_20(void* self, uint64_t newCap);
extern void std_vector_push_back_ElementNode(void* self, const uint64_t* val);

void bnet_impl_FixedVector_push_back_ElementNode_20(void* self, const uint64_t* val)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint64_t* begin = *reinterpret_cast<uint64_t**>(base);
    uint64_t* end = *reinterpret_cast<uint64_t**>(base + 8);
    if (begin == end) {
        uint64_t nextCount = *reinterpret_cast<uint64_t*>(base + 0x18) + 1;
        if (nextCount > 0x14) {
            bnet_impl_FixedVector_CopyStaticToDynamic_ElementNode_20(self, nextCount);
            std_vector_push_back_ElementNode(self, val);
        } else {
            uint64_t* slot = reinterpret_cast<uint64_t*>(base + 0x18 + nextCount * 8);
            if (slot != nullptr) {
                *slot = *val;
            }
            ++(*reinterpret_cast<uint64_t*>(base + 0x18));
            return;
        }
    } else {
        std_vector_push_back_ElementNode(self, val);
    }
    *reinterpret_cast<int64_t*>(base + 0x18) =
        *reinterpret_cast<uint64_t**>(base + 8) - *reinterpret_cast<uint64_t**>(base);
}

// @f4 0x1426b37e0
// bnet_impl_FixedVector_push_back_ElementNode_25: push_back on a vector with 25 inline slots. While the heap vector is unused, the
// value goes into the inline slots; when they run out, the contents move to the heap vector,
// which then takes the value and defines the count.

struct InlineVector
{
    void bnet_impl_FixedVector_push_back_ElementNode_25(void* const& a_value);
    void bnet_impl_FixedVector_CopyStaticToDynamic_ElementNode_25(uint64_t a_count);
    void std_vector_push_back_ElementNode(void* const& a_value);

    void** first;
    void** last;
    void** end;
    uint64_t count;
    void* inlineSlots[25];
};

void InlineVector::bnet_impl_FixedVector_push_back_ElementNode_25(void* const& a_value)
{
    if (first == last) {
        uint64_t newCount = count + 1;
        if (newCount > 25) {
            bnet_impl_FixedVector_CopyStaticToDynamic_ElementNode_25(newCount);
            std_vector_push_back_ElementNode(a_value);
        } else {
            new (&inlineSlots[newCount - 1]) void*(a_value);
            ++count;
            return;
        }
    } else {
        std_vector_push_back_ElementNode(a_value);
    }
    count = last - first;
}

// @f4 0x1426b3860
namespace ns_bnet_impl_FixedVector_push_back_FixedString_128 {
namespace bnet { namespace _impl {
template<class T> class StdAllocator;
namespace _detail {
template<class C, size_t N, bool Grow, bool Terminate, class Alloc>
class FixedString {
public:
    C* first;
    C* last;
    C* limit;
    size_t size;
    C local[N];
    FixedString(FixedString&& source);
};
}
template<size_t N, bool Grow, bool Terminate, class Alloc>
class FixedString : public _detail::FixedString<char,N,Grow,Terminate,Alloc> {
    typedef _detail::FixedString<char,N,Grow,Terminate,Alloc> Base;
public:
    FixedString(FixedString&& other) : Base(std::move(other)) {}
};
}}
typedef bnet::_impl::FixedString<128,true,true,bnet::_impl::StdAllocator<char> > Element;

template<class T> static void ConstructAt(T* destination, Element&& item) {
    new (destination) T(std::move(item));
}
class DynamicStrings {
public:
    void std_vector_push_back_FixedString_128(Element&& item);
    Element* first;
    Element* last;
    Element* limit;
};
class DynArray {
public:
    void MigrateToDynamic(size_t capacity);
    void push_back(Element&& item);
private:
    DynamicStrings dynamic;
    size_t count;
    std::aligned_storage<sizeof(Element), __alignof(Element)>::type slots[16];
};
// src: the dynamic-vector append and element constructor bound by this packet's symbol map.
void DynArray::push_back(Element&& item)
{
    if (dynamic.first != dynamic.last) {
        dynamic.std_vector_push_back_FixedString_128(std::move(item));
        count = dynamic.last - dynamic.first;
    } else {
        size_t required = count + 1;
        if (required > 16) {
            MigrateToDynamic(required);
            dynamic.std_vector_push_back_FixedString_128(std::move(item));
            count = dynamic.last - dynamic.first;
        } else {
            ConstructAt(reinterpret_cast<Element*>(&slots[required - 1]), std::move(item));
            ++count;
        }
    }
}
}   // namespace ns_bnet_impl_FixedVector_push_back_FixedString_128

// @f4 0x1426b3920
// A 16-byte item.  src: reasoned name
struct PairItem {
    void* first;
    void* second;
};

// Appends to the heap part of a small vector.  src: reasoned name
void std_vector_push_back_bnet_JsonSubString_2(void* vector, const PairItem* item);

// A vector that keeps up to 10 items inline and moves to the heap once they no longer fit.  src: reasoned name
struct SmallPairVector {
    PairItem* begin;
    PairItem* end;
    PairItem* capacityEnd;
    size_t count;
    PairItem inlineItems[10];

    void bnet_impl_FixedVector_CopyStaticToDynamic_JsonSubString_10(size_t needed);
    void bnet_impl_FixedVector_push_back_JsonSubString_10(const PairItem* item);
};

// Appends an item, inline while there is room, otherwise on the heap.
void SmallPairVector::bnet_impl_FixedVector_push_back_JsonSubString_10(const PairItem* item)
{
    if (begin == end) {
        size_t needed = count + 1;
        if (needed > 10) {
            bnet_impl_FixedVector_CopyStaticToDynamic_JsonSubString_10(needed);
            std_vector_push_back_bnet_JsonSubString_2(this, item);
            count = end - begin;
        } else {
            new (&inlineItems[needed - 1]) PairItem(*item);
            ++count;
        }
    } else {
        std_vector_push_back_bnet_JsonSubString_2(this, item);
        count = end - begin;
    }
}

// @f4 0x1426b39a0
namespace ns_bnet_impl_FixedVector_push_back_Price {
struct Item {
    unsigned __int64 storage[226];
    Item(const Item& source);
};
void bnet_VCCS_Price_ctor(Item*, const Item*);
inline Item::Item(const Item& source) { bnet_VCCS_Price_ctor(this,&source); }
typedef Item Element;

template<class T> static void ConstructAt(T* destination, const Element& item) {
    new (destination) T(item);
}
class bnet_VCCS_Price_bnet_impl_StdAllocator_bnet_VCCS_Price_Vector {
public:
    void push_back(const Element& item);
    Element* first;
    Element* last;
    Element* limit;
};
class InlinePriceVector {
public:
    void bnet_impl_FixedVector_CopyStaticToDynamic_Price(size_t capacity);
    void push_back(const Element& item);
private:
    bnet_VCCS_Price_bnet_impl_StdAllocator_bnet_VCCS_Price_Vector dynamic;
    size_t count;
    std::aligned_storage<sizeof(Element), __alignof(Element)>::type slots[8];
};
// src: the dynamic-vector append and element constructor bound by this packet's symbol map.
void InlinePriceVector::push_back(const Element& item)
{
    if (dynamic.first != dynamic.last) {
        dynamic.push_back(item);
        count = dynamic.last - dynamic.first;
    } else {
        size_t required = count + 1;
        if (required > 8) {
            bnet_impl_FixedVector_CopyStaticToDynamic_Price(required);
            dynamic.push_back(item);
            count = dynamic.last - dynamic.first;
        } else {
            ConstructAt(reinterpret_cast<Element*>(&slots[required - 1]), item);
            ++count;
        }
    }
}
}   // namespace ns_bnet_impl_FixedVector_push_back_Price

// @f4 0x1426b3a60
namespace ns_bnet_impl_FixedVector_push_back_UgcAuthor {
struct LocalFixedString {
    char* first;
    char* last;
    char* limit;
    size_t size;
    char local[40];
    LocalFixedString(LocalFixedString&& source);
};
typedef LocalFixedString Element;

template<class T> static void ConstructAt(T* destination, Element&& item) {
    new (destination) T(std::move(item));
}
class DynamicStrings {
public:
    void std_vector_push_back_UgcAuthor(Element&& item);
    Element* first;
    Element* last;
    Element* limit;
};
class DynArray {
public:
    void MigrateToDynamic(size_t capacity);
    void push_back(Element&& item);
private:
    DynamicStrings dynamic;
    size_t count;
    std::aligned_storage<sizeof(Element), __alignof(Element)>::type slots[20];
};
// src: the dynamic-vector append and element constructor bound by this packet's symbol map.
void DynArray::push_back(Element&& item)
{
    if (dynamic.first != dynamic.last) {
        dynamic.std_vector_push_back_UgcAuthor(std::move(item));
        count = dynamic.last - dynamic.first;
    } else {
        size_t required = count + 1;
        if (required > 20) {
            MigrateToDynamic(required);
            dynamic.std_vector_push_back_UgcAuthor(std::move(item));
            count = dynamic.last - dynamic.first;
        } else {
            ConstructAt(reinterpret_cast<Element*>(&slots[required - 1]), std::move(item));
            ++count;
        }
    }
}
}   // namespace ns_bnet_impl_FixedVector_push_back_UgcAuthor

// @f4 0x1426b3b20
namespace ns_bnet_impl_FixedVector_push_back_UgcComment {
struct DynArrayItem;

// Copy-constructs an item (0x4a0 bytes) in place.
void bnet_UgcComment_ctor(DynArrayItem* item, const DynArrayItem& other);

// Item kept by the array: 0x4a0 bytes with a user copy constructor.
struct DynArrayItem
{
    DynArrayItem(const DynArrayItem& other) { bnet_UgcComment_ctor(this, other); }

    char data[0x4a0];    // contents not used here
};

// Appends to the heap vector (std::vector<item>::push_back).
void std_vector_push_back_UgcComment(void* vector, const DynArrayItem& item);

// Small-buffer array: up to 20 items live inline; past that they move to a heap vector.
class DynArray
{
public:
    void MigrateToDynamic(unsigned __int64 newCount);
    void PushBack(const DynArrayItem& item);

    DynArrayItem* first;     // 00 heap vector (empty while the items are inline)
    DynArrayItem* last;      // 08
    DynArrayItem* end;       // 10
    unsigned __int64 count;            // 18
    DynArrayItem local[20];  // 20
};

// Adds one item: to the heap vector when already migrated, migrating first when the inline buffer is full.
void DynArray::PushBack(const DynArrayItem& item)
{
    if (first != last) {
        std_vector_push_back_UgcComment(this, item);
        count = last - first;
    } else {
        unsigned __int64 newCount = count + 1;
        if (newCount > 20) {
            MigrateToDynamic(newCount);
            std_vector_push_back_UgcComment(this, item);
            count = last - first;
        } else {
            DynArrayItem* slot = &local[newCount - 1];
            new (slot) DynArrayItem(item);
            ++count;
        }
    }
}
}   // namespace ns_bnet_impl_FixedVector_push_back_UgcComment

// @f4 0x1426b3be0
namespace ns_bnet_impl_FixedVector_push_back_UgcContent {
struct Item {
    unsigned __int64 storage[6140];
    void bnet_UgcContent_ctor_2(const Item& source);
    Item(const Item& source) { bnet_UgcContent_ctor_2(source); }
};
typedef Item Element;

template<class T> static void ConstructAt(T* destination, const Element& item) {
    new (destination) T(item);
}
class Vec {
public:
    void push_back(const Element& item);
    Element* first;
    Element* last;
    Element* limit;
};
class DynArray {
public:
    void MigrateToDynamic(size_t capacity);
    void push_back(const Element& item);
private:
    Vec dynamic;
    size_t count;
    std::aligned_storage<sizeof(Element), __alignof(Element)>::type slots[25];
};
// src: the dynamic-vector append and element constructor bound by this packet's symbol map.
void DynArray::push_back(const Element& item)
{
    if (dynamic.first != dynamic.last) {
        dynamic.push_back(item);
        count = dynamic.last - dynamic.first;
    } else {
        size_t required = count + 1;
        if (required > 25) {
            MigrateToDynamic(required);
            dynamic.push_back(item);
            count = dynamic.last - dynamic.first;
        } else {
            ConstructAt(reinterpret_cast<Element*>(&slots[required - 1]), item);
            ++count;
        }
    }
}
}   // namespace ns_bnet_impl_FixedVector_push_back_UgcContent

// @f4 0x1426b3ca0
namespace ns_bnet_impl_FixedVector_push_back_UgcNotification {
struct Entry {
    unsigned long long storage[64];
    void bnet_UgcNotification_ctor(Entry& source);
    Entry(Entry&& source) { bnet_UgcNotification_ctor(source); }
};
static_assert(sizeof(Entry) == 512, "record stride");
typedef Entry Element;

template<class T> static void ConstructAt(T* destination, Element&& item) {
    new (destination) T(std::move(item));
}
class DynamicEntries {
public:
    void std_vector_push_back_UgcNotification(Element&& item);
    Element* first;
    Element* last;
    Element* limit;
};
class InlineEntries {
public:
    void bnet_impl_FixedVector_CopyStaticToDynamic_UgcNotification(size_t capacity);
    void bnet_impl_FixedVector_push_back_UgcNotification(Element&& item);
private:
    DynamicEntries dynamic;
    size_t count;
    std::aligned_storage<sizeof(Element), __alignof(Element)>::type slots[20];
};
// src: the dynamic-vector append and element constructor bound by this packet's symbol map.
void InlineEntries::bnet_impl_FixedVector_push_back_UgcNotification(Element&& item)
{
    if (dynamic.first != dynamic.last) {
        dynamic.std_vector_push_back_UgcNotification(std::move(item));
        count = dynamic.last - dynamic.first;
    } else {
        size_t required = count + 1;
        if (required > 20) {
            bnet_impl_FixedVector_CopyStaticToDynamic_UgcNotification(required);
            dynamic.std_vector_push_back_UgcNotification(std::move(item));
            count = dynamic.last - dynamic.first;
        } else {
            ConstructAt(reinterpret_cast<Element*>(&slots[required - 1]), std::move(item));
            ++count;
        }
    }
}
}   // namespace ns_bnet_impl_FixedVector_push_back_UgcNotification

// @f4 0x1426b3d30
namespace ns_bnet_impl_FixedVector_push_back_UgcReleaseNote {
struct Item {
    unsigned __int64 storage[102];
    void bnet_UgcReleaseNote_ctor(const Item& source);
    Item(const Item& source) { bnet_UgcReleaseNote_ctor(source); }
};
typedef Item Element;

template<class T> static void ConstructAt(T* destination, const Element& item) {
    new (destination) T(item);
}
class Vec {
public:
    void push_back(const Element& item);
    Element* first;
    Element* last;
    Element* limit;
};
class DynArray {
public:
    void MigrateToDynamic(size_t capacity);
    void push_back(const Element& item);
private:
    Vec dynamic;
    size_t count;
    std::aligned_storage<sizeof(Element), __alignof(Element)>::type slots[10];
};
// src: the dynamic-vector append and element constructor bound by this packet's symbol map.
void DynArray::push_back(const Element& item)
{
    if (dynamic.first != dynamic.last) {
        dynamic.push_back(item);
        count = dynamic.last - dynamic.first;
    } else {
        size_t required = count + 1;
        if (required > 10) {
            MigrateToDynamic(required);
            dynamic.push_back(item);
            count = dynamic.last - dynamic.first;
        } else {
            ConstructAt(reinterpret_cast<Element*>(&slots[required - 1]), item);
            ++count;
        }
    }
}
}   // namespace ns_bnet_impl_FixedVector_push_back_UgcReleaseNote

// @f4 0x1426b4360
namespace ns_bnet_impl_FixedVector_reserve_ElementNode_10 {
namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char* message);
}
struct Element {
    char data[0x8];
};
struct Vector {
    Element* first;
    Element* last;
    Element* end;
};
void std_vector_Reallocate_ElementNode(Vector* vector, size_t count);

// Reserves room for count 0x8-byte elements.
inline void Reserve(Vector* vector, size_t count)
{
    if (static_cast<size_t>(vector->end - vector->first) < count) {
        if (count > 0x1FFFFFFFFFFFFFFF) {
            std::_Xlength_error("vector<T> too long");
        }
        std_vector_Reallocate_ElementNode(vector, count);
    }
}

// Grows the vector when count exceeds its capacity (10 when empty).
void bnet_impl_FixedVector_reserve_ElementNode_10(Vector* vector, size_t count)
{
    size_t capacity = vector->first != vector->last ? vector->end - vector->first : 10;
    if (count > capacity) {
        Reserve(vector, count);
    }
}
}   // namespace ns_bnet_impl_FixedVector_reserve_ElementNode_10

// @f4 0x1426b43c0
namespace ns_bnet_impl_FixedVector_reserve_ElementNode_16 {
struct Item {
    uint8_t data[0x8];
};

extern "C" void __fastcall std_vector_Reallocate_ElementNode(void* v, size_t n);

struct Vec {
    Item* first;
    Item* last;
    Item* end;

    size_t Cap() const { return static_cast<size_t>(end - first); }
    void Reserve(size_t n) {
        if (Cap() < n) {
            if (n > 0x1fffffffffffffffull) {
                std::_Xlength_error("vector<T> too long");
            }
            std_vector_Reallocate_ElementNode(this, n);
        }
    }
    void EnsureCap(size_t n) {
        size_t minCap = (first != last) ? Cap() : 16;
        if (n > minCap) {
            Reserve(n);
        }
    }
};


struct Helper {
    // src: reasoned name
    static void EnsureVecCap(Vec* v, size_t n);
};


// Ensures vector capacity exceeds minimum threshold before reserving n elements.
void Helper::EnsureVecCap(Vec* v, size_t n) {
    v->EnsureCap(n);
}
}   // namespace ns_bnet_impl_FixedVector_reserve_ElementNode_16

// @f4 0x1426b4420
namespace ns_bnet_impl_FixedVector_reserve_ElementNode_20 {
extern const char str_vector_T_too_long[];  // "vector<T> too long"

namespace std
{
    __declspec(dllimport) __declspec(noreturn) void _Xlength_error(const char* message);
}

// Vector-like storage for bnet::ElementNode* (8-byte elements)  // src: reasoned
struct ElementVector
{
    unsigned __int64* first;       // 0x00
    unsigned __int64* last;        // 0x08
    unsigned __int64* capacityEnd; // 0x10
};

// Reallocate the vector to hold at least the requested count  // src: reasoned
extern "C" unsigned __int64 std_vector_Reallocate_ElementNode(ElementVector* self, unsigned __int64 count);

// Reserve: ensure capacity >= count, return current capacity  // src: reasoned
unsigned __int64 bnet_impl_FixedVector_reserve_ElementNode_20(ElementVector* self, unsigned __int64 count)
{
    unsigned __int64* first = self->first;
    unsigned __int64 capacity;
    if (first != self->last)
        capacity = (unsigned __int64)(self->capacityEnd - first);
    else
        capacity = 20;

    if (count > capacity)
    {
        capacity = (unsigned __int64)(self->capacityEnd - first);
        if (capacity < count)
        {
            if (count > 0x1FFFFFFFFFFFFFFFULL)
                std::_Xlength_error(str_vector_T_too_long);
            return std_vector_Reallocate_ElementNode(self, count);
        }
    }
    return capacity;
}
}   // namespace ns_bnet_impl_FixedVector_reserve_ElementNode_20

// @f4 0x1426b4480
namespace ns_bnet_impl_FixedVector_reserve_ElementNode_25 {
struct Item {
    uint8_t data[0x8];
};

extern "C" void __fastcall std_vector_Reallocate_ElementNode(void* v, size_t n);

struct Vec {
    Item* first;
    Item* last;
    Item* end;

    size_t Cap() const { return static_cast<size_t>(end - first); }
    void Reserve(size_t n) {
        if (Cap() < n) {
            if (n > 0x1fffffffffffffffull) {
                std::_Xlength_error("vector<T> too long");
            }
            std_vector_Reallocate_ElementNode(this, n);
        }
    }
    void EnsureCap(size_t n) {
        size_t minCap = (first != last) ? Cap() : 25;
        if (n > minCap) {
            Reserve(n);
        }
    }
};


struct Helper {
    // src: reasoned name
    static void EnsureVecCap(Vec* v, size_t n);
};


// Ensures vector capacity exceeds minimum threshold before reserving n elements.
void Helper::EnsureVecCap(Vec* v, size_t n) {
    v->EnsureCap(n);
}
}   // namespace ns_bnet_impl_FixedVector_reserve_ElementNode_25

// @f4 0x1426b44e0
namespace ns_bnet_impl_FixedVector_reserve_JsonSubString_10 {
// bnet_impl_FixedVector_reserve_JsonSubString_10: checks whether a 16-byte-element vector can hold a requested element count,
// growing it through the allocation helper when the capacity is insufficient.

extern "C" void std_vector_Reallocate_JsonSubString(void* array, size_t count);

namespace std
{
    __declspec(dllimport, noreturn) void __cdecl _Xlength_error(const char* message);
}

struct ElementVector
{
    void* first;
    void* last;
    void* storageEnd;
};

void bnet_impl_FixedVector_reserve_JsonSubString_10(ElementVector* array, size_t count)
{
    size_t available;
    if (array->first != array->last)
        available = (size_t)(((char*)array->storageEnd - (char*)array->first) >> 4);
    else
        available = 10;

    if (count <= available)
        return;

    size_t capacity = (size_t)(((char*)array->storageEnd - (char*)array->first) >> 4);
    if (capacity >= count)
        return;

    if (count > 0x0FFFFFFFFFFFFFFFULL)
        std::_Xlength_error("vector<T> too long");

    std_vector_Reallocate_JsonSubString(array, count);
}
}   // namespace ns_bnet_impl_FixedVector_reserve_JsonSubString_10

// @f4 0x1426b4540
namespace ns_bnet_impl_FixedVector_reserve_VCCS {
struct Element {
    char data[0x710];
};
struct Vector {
    Element* first;
    Element* last;
    Element* end;
};
void std_vector_reserve_Price(Vector* vector, size_t count);

// Grows the vector (std_vector_reserve_Price) when count exceeds its capacity (8 when empty).
void bnet_impl_FixedVector_reserve_VCCS(Vector* vector, size_t count)
{
    size_t capacity = vector->first != vector->last ? vector->end - vector->first : 8;
    if (count > capacity) {
        std_vector_reserve_Price(vector, count);
    }
}
}   // namespace ns_bnet_impl_FixedVector_reserve_VCCS

// @f4 0x1426b4590
// One record of the growable contiguous buffer: 72 bytes.
struct ScrapRecord {
    uint8_t bytes[72];
};

// A growable contiguous buffer of records: the first live record, the end of
// the live range, and the end of the allocated block.
struct RecordBuffer {
    ScrapRecord* begin;
    ScrapRecord* end;
    ScrapRecord* capacity;
};

const int32_t kInitialRecordCount = 20;

void std_vector_bnet_UgcAuthor_bnet_impl_StdAllocator_bnet_UgcAuthor_reserve(RecordBuffer* buffer, size_t count);

// Makes sure the buffer can hold at least count records. A buffer whose live
// range is still empty is treated as already holding room for the initial
// record count, so it is only grown from that point on.
void bnet_impl_FixedVector_reserve_UgcAuthor(RecordBuffer* buffer, size_t count)
{
    size_t room;
    if (buffer->begin != buffer->end) {
        room = (size_t)(buffer->capacity - buffer->begin);
    } else {
        room = kInitialRecordCount;
    }
    if (count > room)
        std_vector_bnet_UgcAuthor_bnet_impl_StdAllocator_bnet_UgcAuthor_reserve(buffer, count);
}

// @f4 0x1426b45e0
namespace ns_bnet_impl_FixedVector_reserve_UgcComment {
struct Element {
    char data[0x4a0];
};
struct Vector {
    Element* first;
    Element* last;
    Element* end;
};
void std_vector_reserve_UgcComment(Vector* vector, size_t count);

// Grows the vector (std_vector_reserve_UgcComment) when count exceeds its capacity (20 when empty).
void bnet_impl_FixedVector_reserve_UgcComment(Vector* vector, size_t count)
{
    size_t capacity = vector->first != vector->last ? vector->end - vector->first : 20;
    if (count > capacity) {
        std_vector_reserve_UgcComment(vector, count);
    }
}
}   // namespace ns_bnet_impl_FixedVector_reserve_UgcComment

// @f4 0x1426b4630
namespace ns_bnet_impl_FixedVector_reserve_UgcContent {
struct Element {
    char data[0xbfe0];
};
struct Vector {
    Element* first;
    Element* last;
    Element* end;
};
void std_vector_reserve_UgcContent(Vector* vector, size_t count);

// Grows the vector (std_vector_reserve_UgcContent) when count exceeds its capacity (25 when empty).
void bnet_impl_FixedVector_reserve_UgcContent(Vector* vector, size_t count)
{
    size_t capacity = vector->first != vector->last ? vector->end - vector->first : 25;
    if (count > capacity) {
        std_vector_reserve_UgcContent(vector, count);
    }
}
}   // namespace ns_bnet_impl_FixedVector_reserve_UgcContent

// @f4 0x1426b4680
namespace ns_bnet_impl_FixedVector_reserve_UgcNotification {
namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char* message);
}
struct Element {
    char data[0x200];
};
struct Vector {
    Element* first;
    Element* last;
    Element* end;
};
void std_vector_Reallocate_UgcNotification(Vector* vector, size_t count);

// Reserves room for count 0x200-byte elements.
inline void Reserve(Vector* vector, size_t count)
{
    if (static_cast<size_t>(vector->end - vector->first) < count) {
        if (count > 0x7FFFFFFFFFFFFF) {
            std::_Xlength_error("vector<T> too long");
        }
        std_vector_Reallocate_UgcNotification(vector, count);
    }
}

// Grows the vector when count exceeds its capacity (20 when empty).
void bnet_impl_FixedVector_reserve_UgcNotification(Vector* vector, size_t count)
{
    size_t capacity = vector->first != vector->last ? vector->end - vector->first : 20;
    if (count > capacity) {
        Reserve(vector, count);
    }
}
}   // namespace ns_bnet_impl_FixedVector_reserve_UgcNotification

// @f4 0x1426b6b40
namespace ns_bnet_impl_FixedVector_char_4000_1_bnet_impl_StdAllocator_char_dtor {
struct OwnedBlock
{
    void* data;
    void* end;
    void* unk10;
    void* capacity;
};

extern void (*bnet_impl_detail_ToValue_ctor_helper_address)(void*);

void bnet_impl_FixedVector_char_4000_1_bnet_impl_StdAllocator_char_dtor(OwnedBlock* block)
{
    if (block->data != block->end)
        block->end = block->data;
    block->capacity = nullptr;
    if (block->data != nullptr)
    {
        bnet_impl_detail_ToValue_ctor_helper_address(block->data);
        block->data = nullptr;
        block->end = nullptr;
        block->unk10 = nullptr;
    }
}
}   // namespace ns_bnet_impl_FixedVector_char_4000_1_bnet_impl_StdAllocator_char_dtor

// @f4 0x1426b6b90
namespace ns_bnet_impl_FixedVector_dtor_uchar_8096 {
extern void (*bnet_impl_detail_ToValue_ctor_helper_address)(void*);

struct Buffer
{
    char* begin;
    char* end;
    char* capacityEnd;
    size_t position;
};

void bnet_impl_FixedVector_dtor_uchar_8096(Buffer* buffer)
{
    if (buffer->begin != buffer->end)
        buffer->end = buffer->begin;
    buffer->position = 0;
    if (buffer->begin)
    {
        bnet_impl_detail_ToValue_ctor_helper_address(buffer->begin);
        buffer->begin = 0;
        buffer->end = 0;
        buffer->capacityEnd = 0;
    }
}
}   // namespace ns_bnet_impl_FixedVector_dtor_uchar_8096

// @f4 0x1426b6be0
namespace ns_bnet_impl_FixedVector_dtor_uchar_4000 {
struct ArrayBuffer
{
    void* data;
    void* end;
    void* capacity;
    uint64_t size;
};

typedef void (*DataReleaser)(void* data);

extern DataReleaser bnet_impl_detail_ToValue_ctor_helper_address;

void bnet_impl_FixedVector_dtor_uchar_4000(ArrayBuffer* buffer)
{
    void* data = buffer->data;
    if (data != buffer->end)
        buffer->end = data;
    buffer->size = 0;
    if (data != NULL)
    {
        bnet_impl_detail_ToValue_ctor_helper_address(data);
        buffer->data = NULL;
        buffer->end = NULL;
        buffer->capacity = NULL;
    }
}
}   // namespace ns_bnet_impl_FixedVector_dtor_uchar_4000

// @f4 0x1426b7280
namespace ns_bnet_impl_FixedVector_CopyStaticToDynamic_char_4000 {
namespace std {
    __declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char*);
}

typedef char Elem;

struct DynArray;
extern void std_vector_char_bnet_impl_StdAllocator_char_Reallocate_BSModsManager(DynArray* self, size_t count);
extern void std_vector_char_bnet_impl_StdAllocator_char_Reserve_BSModsManager(DynArray* self, size_t count);

static inline void Construct(Elem* dst, const Elem& src) { if (dst) *dst = src; }

struct DynArray {
    Elem* m_first;
    Elem* m_last;
    Elem* m_end;
    size_t m_inlineSize;
    Elem m_inlineBuf[1];

    // src: reasoned name (migrate inline POD buffer to dynamic vector storage)
    void MigrateToDynamic(size_t newCap);
};

void DynArray::MigrateToDynamic(size_t newCap) {
    if (static_cast<size_t>(m_end - m_first) < newCap) {
        if (newCap > static_cast<size_t>(0xffffffffffffffffULL)) {
            std::_Xlength_error("vector<T> too long");
        }
        std_vector_char_bnet_impl_StdAllocator_char_Reallocate_BSModsManager(this, newCap);
    }
    for (size_t i = 0; i < m_inlineSize; ++i) {
        const Elem& val = m_inlineBuf[i];
        if (&val < m_last && m_first <= &val) {
            size_t idx = static_cast<size_t>(&val - m_first);
            if (m_last == m_end) {
                std_vector_char_bnet_impl_StdAllocator_char_Reserve_BSModsManager(this, 1);
            }
            Construct(m_last, m_first[idx]);
            ++m_last;
        } else {
            if (m_last == m_end) {
                std_vector_char_bnet_impl_StdAllocator_char_Reserve_BSModsManager(this, 1);
            }
            Construct(m_last, val);
            ++m_last;
        }
    }
}
}   // namespace ns_bnet_impl_FixedVector_CopyStaticToDynamic_char_4000

// @f4 0x1426b7360
namespace ns_bnet_impl_FixedVector_CopyStaticToDynamic_uchar_8096 {
namespace std {
    __declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char*);
}

typedef char Elem;

struct DynArray;
extern void std_vector_unsigned_char_bnet_impl_StdAllocator_unsigned_char_Reallocate(DynArray* self, size_t count);
extern void std_vector_unsigned_char_bnet_impl_StdAllocator_unsigned_char_Reserve(DynArray* self, size_t count);

static inline void Construct(Elem* dst, const Elem& src) { if (dst) *dst = src; }

struct DynArray {
    Elem* m_first;
    Elem* m_last;
    Elem* m_end;
    size_t m_inlineSize;
    Elem m_inlineBuf[1];

    // src: reasoned name (migrate inline POD buffer to dynamic vector storage)
    void MigrateToDynamic(size_t newCap);
};

void DynArray::MigrateToDynamic(size_t newCap) {
    if (static_cast<size_t>(m_end - m_first) < newCap) {
        if (newCap > static_cast<size_t>(0xffffffffffffffffULL)) {
            std::_Xlength_error("vector<T> too long");
        }
        std_vector_unsigned_char_bnet_impl_StdAllocator_unsigned_char_Reallocate(this, newCap);
    }
    for (size_t i = 0; i < m_inlineSize; ++i) {
        const Elem& val = m_inlineBuf[i];
        if (&val < m_last && m_first <= &val) {
            size_t idx = static_cast<size_t>(&val - m_first);
            if (m_last == m_end) {
                std_vector_unsigned_char_bnet_impl_StdAllocator_unsigned_char_Reserve(this, 1);
            }
            Construct(m_last, m_first[idx]);
            ++m_last;
        } else {
            if (m_last == m_end) {
                std_vector_unsigned_char_bnet_impl_StdAllocator_unsigned_char_Reserve(this, 1);
            }
            Construct(m_last, val);
            ++m_last;
        }
    }
}
}   // namespace ns_bnet_impl_FixedVector_CopyStaticToDynamic_uchar_8096

// @f4 0x1426b7440
namespace ns_bnet_impl_FixedVector_CopyStaticToDynamic_uchar_4000 {
namespace std {
    __declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char*);
}

typedef char Elem;

struct DynArray;
extern void std_vector_unsigned_char_bnet_impl_StdAllocator_unsigned_char_Reallocate(DynArray* self, size_t count);
extern void std_vector_unsigned_char_bnet_impl_StdAllocator_unsigned_char_Reserve(DynArray* self, size_t count);

static inline void Construct(Elem* dst, const Elem& src) { if (dst) *dst = src; }

struct DynArray {
    Elem* m_first;
    Elem* m_last;
    Elem* m_end;
    size_t m_inlineSize;
    Elem m_inlineBuf[1];

    // src: reasoned name (migrate inline POD buffer to dynamic vector storage)
    void MigrateToDynamic(size_t newCap);
};

void DynArray::MigrateToDynamic(size_t newCap) {
    if (static_cast<size_t>(m_end - m_first) < newCap) {
        if (newCap > static_cast<size_t>(0xffffffffffffffffULL)) {
            std::_Xlength_error("vector<T> too long");
        }
        std_vector_unsigned_char_bnet_impl_StdAllocator_unsigned_char_Reallocate(this, newCap);
    }
    for (size_t i = 0; i < m_inlineSize; ++i) {
        const Elem& val = m_inlineBuf[i];
        if (&val < m_last && m_first <= &val) {
            size_t idx = static_cast<size_t>(&val - m_first);
            if (m_last == m_end) {
                std_vector_unsigned_char_bnet_impl_StdAllocator_unsigned_char_Reserve(this, 1);
            }
            Construct(m_last, m_first[idx]);
            ++m_last;
        } else {
            if (m_last == m_end) {
                std_vector_unsigned_char_bnet_impl_StdAllocator_unsigned_char_Reserve(this, 1);
            }
            Construct(m_last, val);
            ++m_last;
        }
    }
}
}   // namespace ns_bnet_impl_FixedVector_CopyStaticToDynamic_uchar_4000

// @f4 0x1426b9140
// A growable character buffer: two pointers bound the active range, a count
// tracks the number of stored characters, and short content lives inline.
struct CharBuffer {
    char* begin;         // 0x00
    char* end;           // 0x08
    uint64_t reserved;   // 0x10
    uint64_t count;      // 0x18
    char storage[0xFA0]; // 0x20
};

extern "C" {
void std_vector_unsigned_char_bnet_impl_StdAllocator_unsigned_char_push_back(CharBuffer* buffer, const char* text);
void bnet_impl_FixedVector_CopyStaticToDynamic_uchar_4000(CharBuffer* buffer, uint64_t count);
}

// Appends one character to a buffer, growing it when the inline capacity is
// exceeded.  bnet_impl_FixedVector_push_back_uchar_4000
void bnet_impl_FixedVector_push_back_uchar_4000(CharBuffer* buffer, const char* text)
{
    if (buffer->begin != buffer->end) {
        std_vector_unsigned_char_bnet_impl_StdAllocator_unsigned_char_push_back(buffer, text);
        buffer->count = (uint64_t)(buffer->end - buffer->begin);
        return;
    }
    uint64_t need = buffer->count + 1;
    if (need > 0xFA0) {
        bnet_impl_FixedVector_CopyStaticToDynamic_uchar_4000(buffer, need);
    } else {
        char* slot = (char*)buffer + need + 0x1f;
        if (slot != nullptr) {
            *slot = *text;
        }
        ++buffer->count;
        return;
    }
    std_vector_unsigned_char_bnet_impl_StdAllocator_unsigned_char_push_back(buffer, text);
    buffer->count = (uint64_t)(buffer->end - buffer->begin);
}

// @f4 0x1426b91b0
extern void bnet_impl_FixedVector_CopyStaticToDynamic_wchar_t(void* self, uint64_t newCap);
extern void std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_push_back(void* self, const uint64_t* val);

void bnet_impl_FixedVector_push_back_wchar_t_3_1_2(void* self, const uint64_t* val)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint64_t* begin = *reinterpret_cast<uint64_t**>(base);
    uint64_t* end = *reinterpret_cast<uint64_t**>(base + 8);
    if (begin == end) {
        uint64_t nextCount = *reinterpret_cast<uint64_t*>(base + 0x18) + 1;
        if (nextCount > 0x3) {
            bnet_impl_FixedVector_CopyStaticToDynamic_wchar_t(self, nextCount);
            std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_push_back(self, val);
        } else {
            uint64_t* slot = reinterpret_cast<uint64_t*>(base + 0x18 + nextCount * 8);
            if (slot != nullptr) {
                *slot = *val;
            }
            ++(*reinterpret_cast<uint64_t*>(base + 0x18));
            return;
        }
    } else {
        std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_push_back(self, val);
    }
    *reinterpret_cast<int64_t*>(base + 0x18) =
        *reinterpret_cast<uint64_t**>(base + 8) - *reinterpret_cast<uint64_t**>(base);
}

// @f4 0x1426b9400
namespace ns_bnet_impl_FixedVector_char_4000_1_bnet_impl_StdAllocator_char_resize {
namespace bnet { namespace _impl {
    template <class T> class StdAllocator {};
} }

namespace std {
    template <class T, class A>
    class vector
    {
    public:
        void resize(size_t newSize);
        T* first;
        T* last;
        T* end;
    };
}

class DynArray_1426b7280 : public std::vector<char, bnet::_impl::StdAllocator<char> >
{
public:
    void MigrateToDynamic(size_t newSize);
    size_t size;                // 0x18
    char inlineData[0xfa0];     // 0x20
};

void bnet_impl_FixedVector_char_4000_1_bnet_impl_StdAllocator_char_resize(DynArray_1426b7280* self, size_t newSize)
{
    if (self->first == self->last)
    {
        size_t oldSize = self->size;
        if (newSize > oldSize)
        {
            if (newSize > 0xfa0)
            {
                self->MigrateToDynamic(newSize);
                self->resize(newSize);
                self->size = self->last - self->first;
            }
            else
            {
                for (size_t i = oldSize; i < newSize; ++i)
                    ::new (&self->inlineData[i]) char(0);
                self->size = newSize;
            }
        }
        else
            self->size = newSize;
    }
    else
    {
        self->resize(newSize);
        self->size = self->last - self->first;
    }
}
}   // namespace ns_bnet_impl_FixedVector_char_4000_1_bnet_impl_StdAllocator_char_resize

// @f4 0x1426b94a0
namespace ns_bnet_impl_FixedVector_resize_uchar_8096 {
struct DynArray_1426b7360
{
    uint8_t* m00;
    uint8_t* m08;
    uint8_t pad10[8];
    uint64_t m18;
    uint8_t data[1];

    void MigrateToDynamic(uint64_t count);
};

void std_vector_unsigned_char_bnet_impl_StdAllocator_unsigned_char_resize(DynArray_1426b7360* array, uint64_t count);

// src: RTTI
void bnet_impl_FixedVector_resize_uchar_8096(DynArray_1426b7360* array, uint64_t count)
{
    if (array->m00 != array->m08)
    {
        std_vector_unsigned_char_bnet_impl_StdAllocator_unsigned_char_resize(array, count);
        array->m18 = (uint64_t)(array->m08 - array->m00);
        return;
    }
    uint64_t size = array->m18;
    if (count > size)
    {
        if (count > 0x1fa0)
        {
            array->MigrateToDynamic(count);
            goto call_path;
        }
        if (size < count)
        {
            uint8_t* fill = array->data + size;
            uint64_t remaining = count - size;
            do
            {
                if (fill)
                    *fill = 0;
                ++fill;
                --remaining;
            } while (remaining != 0);
        }
        array->m18 = count;
        return;
    }
    array->m18 = count;
    return;

call_path:
    std_vector_unsigned_char_bnet_impl_StdAllocator_unsigned_char_resize(array, count);
    array->m18 = (uint64_t)(array->m08 - array->m00);
}
}   // namespace ns_bnet_impl_FixedVector_resize_uchar_8096

// @f4 0x1426b9540
namespace ns_bnet_impl_FixedVector_resize_uchar_4000 {
// src: PDB 1.10.155

struct bnet__impl__StdAllocator_uchar
{
};

struct std__vector_uchar
{
    unsigned char *_Myfirst;
    unsigned char *_Mylast;
    unsigned char *_Myend;
};

struct bnet__impl__FixedVector_uchar_4000 : std__vector_uchar
{
    unsigned __int64 m_size;
    unsigned char m_buffer[4000];
};

void bnet_impl_FixedVector_CopyStaticToDynamic_uchar_4000(bnet__impl__FixedVector_uchar_4000 *vec, unsigned __int64 newSize);
void std_vector_unsigned_char_bnet_impl_StdAllocator_unsigned_char_resize(std__vector_uchar *vec, unsigned __int64 newSize);

unsigned char *bnet_impl_FixedVector_resize_uchar_4000(bnet__impl__FixedVector_uchar_4000 *vec, unsigned __int64 newSize)
{
    unsigned char *result = vec->_Mylast;
    if (vec->_Myfirst != result)
    {
        std_vector_unsigned_char_bnet_impl_StdAllocator_unsigned_char_resize(vec, newSize);
        unsigned __int64 count = (unsigned __int64)(vec->_Mylast - vec->_Myfirst);
        vec->m_size = count;
        return (unsigned char *)count;
    }
    unsigned __int64 mSize = vec->m_size;
    if (newSize > mSize)
    {
        if (newSize > 0xFA0)
        {
            bnet_impl_FixedVector_CopyStaticToDynamic_uchar_4000(vec, newSize);
            std_vector_unsigned_char_bnet_impl_StdAllocator_unsigned_char_resize(vec, newSize);
            unsigned __int64 count = (unsigned __int64)(vec->_Mylast - vec->_Myfirst);
            vec->m_size = count;
            return (unsigned char *)count;
        }
        unsigned char *p = result;
        if (mSize < newSize)
        {
            p = vec->m_buffer + mSize;
            unsigned __int64 count = newSize - mSize;
            do
            {
                if (p)
                    *p = 0;
                p++;
                count--;
            }
            while (count);
        }
        vec->m_size = newSize;
        return p;
    }
    vec->m_size = newSize;
    return result;
}
}   // namespace ns_bnet_impl_FixedVector_resize_uchar_4000

// @f4 0x1426cacd0
namespace ns_bnet_impl_FixedVector_dtor_ElementNode_8 {
struct OwnedBlock
{
    void* data;
    void* end;
    void* unk10;
    void* capacity;
};

extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);

void bnet_impl_FixedVector_dtor_ElementNode_8(OwnedBlock* block)
{
    if (block->data != block->end)
        block->end = block->data;
    block->capacity = nullptr;
    if (block->data != nullptr)
    {
        bnet_impl_detail_ToValue_ctor_helper(block->data);
        block->data = nullptr;
        block->end = nullptr;
        block->unk10 = nullptr;
    }
}
}   // namespace ns_bnet_impl_FixedVector_dtor_ElementNode_8

// @f4 0x1426cbeb0
namespace ns_bnet_impl_FixedVector_CopyStaticToDynamic_int_8 {
struct Holder {
    uint32_t* myfirst;
    uint32_t* mylast;
    uint32_t* myend;
    size_t count;
    uint32_t items[1];

    // src: reasoned name
    void ReserveAndCopy(size_t cap);
};


extern "C" void __fastcall std_vector_int_bnet_impl_StdAllocator_int_Reallocate(Holder* self, size_t n);
extern "C" void __fastcall std_vector_int_bnet_impl_StdAllocator_int_Reserve(Holder* self, size_t n);

// Reserves vector capacity and appends each stored item into the buffer.
void Holder::ReserveAndCopy(size_t cap) {
    if ((size_t)(myend - myfirst) < cap) {
        if (cap > 0x3fffffffffffffffULL) {
            std::_Xlength_error("vector<T> too long");
        }
        std_vector_int_bnet_impl_StdAllocator_int_Reallocate(this, cap);
    }
    for (size_t i = 0; i < count; ++i) {
        const uint32_t* ptr = &items[i];
        uint32_t* last = mylast;
        if (ptr < last && myfirst <= ptr) {
            size_t off = ptr - myfirst;
            if (last == myend) {
                std_vector_int_bnet_impl_StdAllocator_int_Reserve(this, 1);
            }
            if (mylast) {
                *mylast = myfirst[off];
            }
        } else {
            if (last == myend) {
                std_vector_int_bnet_impl_StdAllocator_int_Reserve(this, 1);
            }
            if (mylast) {
                *mylast = *ptr;
            }
        }
        ++mylast;
    }
}
}   // namespace ns_bnet_impl_FixedVector_CopyStaticToDynamic_int_8

// @f4 0x1426cbfa0
namespace ns_bnet_impl_FixedVector_CopyStaticToDynamic_ElementNode_8 {
struct Holder {
    uint64_t* myfirst;
    uint64_t* mylast;
    uint64_t* myend;
    size_t count;
    uint64_t items[1];

    // src: reasoned name
    void ReserveAndCopy(size_t cap);
};


extern "C" void __fastcall std_vector_Reallocate_ElementNode(Holder* self, size_t n);
extern "C" void __fastcall std_vector_Reserve_ElementNode(Holder* self, size_t n);

// Reserves vector capacity and appends each stored item into the buffer.
void Holder::ReserveAndCopy(size_t cap) {
    if ((size_t)(myend - myfirst) < cap) {
        if (cap > 0x1fffffffffffffffULL) {
            std::_Xlength_error("vector<T> too long");
        }
        std_vector_Reallocate_ElementNode(this, cap);
    }
    for (size_t i = 0; i < count; ++i) {
        const uint64_t* ptr = &items[i];
        uint64_t* last = mylast;
        if (ptr < last && myfirst <= ptr) {
            size_t off = ptr - myfirst;
            if (last == myend) {
                std_vector_Reserve_ElementNode(this, 1);
            }
            if (mylast) {
                *mylast = myfirst[off];
            }
        } else {
            if (last == myend) {
                std_vector_Reserve_ElementNode(this, 1);
            }
            if (mylast) {
                *mylast = *ptr;
            }
        }
        ++mylast;
    }
}
}   // namespace ns_bnet_impl_FixedVector_CopyStaticToDynamic_ElementNode_8

// @f4 0x1426cc090
namespace ns_bnet_impl_FixedVector_CopyStaticToDynamic_Platform_8 {
struct Holder {
    uint32_t* myfirst;
    uint32_t* mylast;
    uint32_t* myend;
    size_t count;
    uint32_t items[1];

    // src: reasoned name
    void ReserveAndCopy(size_t cap);
};


extern "C" void __fastcall std_vector_bnet_Platform_bnet_impl_StdAllocator_bnet_Platform_Reallocate(Holder* self, size_t n);
extern "C" void __fastcall std_vector_bnet_Platform_bnet_impl_StdAllocator_bnet_Platform_Reserve(Holder* self, size_t n);

// Reserves vector capacity and appends each stored item into the buffer.
void Holder::ReserveAndCopy(size_t cap) {
    if ((size_t)(myend - myfirst) < cap) {
        if (cap > 0x3fffffffffffffffULL) {
            std::_Xlength_error("vector<T> too long");
        }
        std_vector_bnet_Platform_bnet_impl_StdAllocator_bnet_Platform_Reallocate(this, cap);
    }
    for (size_t i = 0; i < count; ++i) {
        const uint32_t* ptr = &items[i];
        uint32_t* last = mylast;
        if (ptr < last && myfirst <= ptr) {
            size_t off = ptr - myfirst;
            if (last == myend) {
                std_vector_bnet_Platform_bnet_impl_StdAllocator_bnet_Platform_Reserve(this, 1);
            }
            if (mylast) {
                *mylast = myfirst[off];
            }
        } else {
            if (last == myend) {
                std_vector_bnet_Platform_bnet_impl_StdAllocator_bnet_Platform_Reserve(this, 1);
            }
            if (mylast) {
                *mylast = *ptr;
            }
        }
        ++mylast;
    }
}
}   // namespace ns_bnet_impl_FixedVector_CopyStaticToDynamic_Platform_8

// @f4 0x1426cc300
namespace ns_bnet_impl_FixedVector_int_8_1_bnet_impl_StdAllocator_int_back {
struct TargetStruct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

extern "C" uint64_t bnet_impl_FixedVector_int_8_1_bnet_impl_StdAllocator_int_back(TargetStruct* self)
{
    uint64_t rdx = self->unk00;
    uint64_t rax = self->unk18;

    if (rdx != self->unk08)
    {
        return (rdx + (rax - 1) * 4);
    }

    return (uintptr_t)self + (rax + 7) * 4;
}
}   // namespace ns_bnet_impl_FixedVector_int_8_1_bnet_impl_StdAllocator_int_back

// @f4 0x1426cc330
namespace ns_bnet_impl_FixedVector_int_8_1_bnet_impl_StdAllocator_int_capacity {
// A contiguous buffer described by its live range and its allocation.
typedef struct {
    char* begin;
    char* end;
    char* allocationEnd;
} ArrayBuffer;

// bnet_impl_FixedVector_int_8_1_bnet_impl_StdAllocator_int_capacity
// Returns the element capacity of the buffer; an empty buffer reports a minimum of eight.
ptrdiff_t bnet_impl_FixedVector_int_8_1_bnet_impl_StdAllocator_int_capacity(ArrayBuffer* buffer)
{
    if (buffer->begin != buffer->end)
        return (buffer->allocationEnd - buffer->begin) >> 2;
    return 8;
}
}   // namespace ns_bnet_impl_FixedVector_int_8_1_bnet_impl_StdAllocator_int_capacity

// @f4 0x1426cc350
namespace ns_bnet_impl_FixedVector_capacity_ElementNode_8 {
// Three positions in an array of uint64_t.  src: reasoned name
struct Span {
    uint64_t* first;
    uint64_t* second;
    uint64_t* third;

    int64_t bnet_impl_FixedVector_capacity_ElementNode_8() const;
};

// The count from first to third, or 8 when the span is empty.
int64_t Span::bnet_impl_FixedVector_capacity_ElementNode_8() const
{
    return first != second ? third - first : 8;
}
}   // namespace ns_bnet_impl_FixedVector_capacity_ElementNode_8

// @f4 0x1426cc370
namespace ns_bnet_impl_FixedVector_capacity_Platform {
// Three positions in an array of uint32_t.  src: reasoned name
struct Span {
    uint32_t* first;
    uint32_t* second;
    uint32_t* third;

    int64_t bnet_impl_FixedVector_capacity_Platform() const;
};

// The count from first to third, or 8 when the span is empty.
int64_t Span::bnet_impl_FixedVector_capacity_Platform() const
{
    return first != second ? third - first : 8;
}
}   // namespace ns_bnet_impl_FixedVector_capacity_Platform

// @f4 0x1426cc390
namespace ns_bnet_impl_FixedVector_cbegin_ElementNode_8 {
struct StandInStruct {
    void* first;
    void* second;

};

void* bnet_impl_FixedVector_cbegin_ElementNode_8(StandInStruct* obj)
{
    if (obj->first == obj->second) {
        return reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(obj) + 0x20);
    }
    return obj->first;
}
}   // namespace ns_bnet_impl_FixedVector_cbegin_ElementNode_8

// @f4 0x1426cc3a0
namespace ns_bnet_impl_FixedVector_cend_ElementNode_8 {
struct TargetStruct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

extern "C" uint64_t bnet_impl_FixedVector_cend_ElementNode_8(TargetStruct* self)
{
    uint64_t rdx = self->unk00;
    uint64_t rax = self->unk18;

    if (rdx != self->unk08)
    {
        return (rdx + rax * 8);
    }

    return (uintptr_t)self + (rax + 4) * 8;
}
}   // namespace ns_bnet_impl_FixedVector_cend_ElementNode_8

// @f4 0x1426cc3c0
namespace ns_bnet_impl_FixedVector_clear_ElementNode_8 {
struct TargetStruct
{
    void* unk00;
    void* unk08;
    uint64_t unk10;
    uint64_t unk18;
};

extern "C" void bnet_impl_FixedVector_clear_ElementNode_8(TargetStruct* self)
{
    void* val = self->unk00;
    self->unk18 = 0;
    if (val != self->unk08)
    {
        self->unk08 = val;
    }
}
}   // namespace ns_bnet_impl_FixedVector_clear_ElementNode_8

// @f4 0x1426cc400
namespace ns_bnet_impl_FixedVector_int_8_1_bnet_impl_StdAllocator_int_emplace_back {
// A uint32 vector with room for eight values inline.
struct SmallIndexVector;
void std_vector_int_bnet_impl_StdAllocator_int_Reserve(SmallIndexVector* vector, uint64_t extra);

struct SmallIndexVector {
    uint32_t* bnet_impl_FixedVector_int_8_1_bnet_impl_StdAllocator_int_emplace_back();

    uint32_t* PushHeap() {
        if (end == capacityEnd) {
            std_vector_int_bnet_impl_StdAllocator_int_Reserve(this, 1);
        }
        new (end) uint32_t(0);
        ++end;
        count = end - begin;
        return end - 1;
    }

    uint32_t* begin;
    uint32_t* end;
    uint32_t* capacityEnd;
    uint64_t count;
    uint32_t inlineData[8];
};

void std_vector_int_bnet_impl_StdAllocator_int_Reserve(SmallIndexVector* vector, uint64_t extra);
void bnet_impl_FixedVector_CopyStaticToDynamic_int_8(SmallIndexVector* vector, uint64_t needed);

// Appends a zero and returns it.
uint32_t* SmallIndexVector::bnet_impl_FixedVector_int_8_1_bnet_impl_StdAllocator_int_emplace_back() {
    if (begin != end) {
        return PushHeap();
    }
    uint64_t needed = count + 1;
    if (needed > 8) {
        bnet_impl_FixedVector_CopyStaticToDynamic_int_8(this, needed);
        return PushHeap();
    }
    uint32_t* value = new (&inlineData[needed - 1]) uint32_t(0);
    ++count;
    return value;
}
}   // namespace ns_bnet_impl_FixedVector_int_8_1_bnet_impl_StdAllocator_int_emplace_back

// @f4 0x1426cc4f0
extern void bnet_impl_FixedVector_CopyStaticToDynamic_ElementNode_8(void* self, uint64_t newCap);
extern void std_vector_push_back_ElementNode(void* self, const uint64_t* val);

void bnet_impl_FixedVector_push_back_ElementNode_8(void* self, const uint64_t* val)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint64_t* begin = *reinterpret_cast<uint64_t**>(base);
    uint64_t* end = *reinterpret_cast<uint64_t**>(base + 8);
    if (begin == end) {
        uint64_t nextCount = *reinterpret_cast<uint64_t*>(base + 0x18) + 1;
        if (nextCount > 0x8) {
            bnet_impl_FixedVector_CopyStaticToDynamic_ElementNode_8(self, nextCount);
            std_vector_push_back_ElementNode(self, val);
        } else {
            uint64_t* slot = reinterpret_cast<uint64_t*>(base + 0x18 + nextCount * 8);
            if (slot != nullptr) {
                *slot = *val;
            }
            ++(*reinterpret_cast<uint64_t*>(base + 0x18));
            return;
        }
    } else {
        std_vector_push_back_ElementNode(self, val);
    }
    *reinterpret_cast<int64_t*>(base + 0x18) =
        *reinterpret_cast<uint64_t**>(base + 8) - *reinterpret_cast<uint64_t**>(base);
}

// @f4 0x1426cc570
namespace ns_bnet_impl_FixedVector_push_back_Platform_8 {
extern "C" void bnet_impl_FixedVector_CopyStaticToDynamic_Platform_8(void* self, uint64_t count);
extern "C" void std_vector_bnet_Platform_bnet_impl_StdAllocator_bnet_Platform_push_back_BSModsManager_2(void* self, void* value);

struct Cls {
    uint32_t* begin;
    uint32_t* end;
    uint8_t unk10[8];
    uint64_t unk18;
    uint32_t unk20;
};

extern "C" void bnet_impl_FixedVector_push_back_Platform_8(Cls* self, uint32_t* value)
{
    uint32_t* rax = self->end;
    if (self->begin != rax) {
        std_vector_bnet_Platform_bnet_impl_StdAllocator_bnet_Platform_push_back_BSModsManager_2(self, value);
    } else {
        uint64_t count = self->unk18 + 1;
        if (count > 8U) {
            bnet_impl_FixedVector_CopyStaticToDynamic_Platform_8(self, count);
            std_vector_bnet_Platform_bnet_impl_StdAllocator_bnet_Platform_push_back_BSModsManager_2(self, value);
        } else {
            uint32_t* slot = reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x1c) + count;
            if (slot != nullptr) {
                *slot = *value;
            }
            ++self->unk18;
            return;
        }
    }
    int64_t diff = reinterpret_cast<int64_t>(self->end) - reinterpret_cast<int64_t>(self->begin);
    self->unk18 = static_cast<uint64_t>(diff >> 2);
}
}   // namespace ns_bnet_impl_FixedVector_push_back_Platform_8

// @f4 0x1426cc5f0
namespace ns_bnet_impl_FixedVector_int_8_1_bnet_impl_StdAllocator_int_reserve {
namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char* message);
}
struct Element {
    char data[0x4];
};
struct Vector {
    Element* first;
    Element* last;
    Element* end;
};
void std_vector_int_bnet_impl_StdAllocator_int_Reallocate(Vector* vector, size_t count);

// Reserves room for count 0x4-byte elements.
inline void Reserve(Vector* vector, size_t count)
{
    if (static_cast<size_t>(vector->end - vector->first) < count) {
        if (count > 0x3FFFFFFFFFFFFFFF) {
            std::_Xlength_error("vector<T> too long");
        }
        std_vector_int_bnet_impl_StdAllocator_int_Reallocate(vector, count);
    }
}

// Grows the vector when count exceeds its capacity (8 when empty).
void bnet_impl_FixedVector_int_8_1_bnet_impl_StdAllocator_int_reserve(Vector* vector, size_t count)
{
    size_t capacity = vector->first != vector->last ? vector->end - vector->first : 8;
    if (count > capacity) {
        Reserve(vector, count);
    }
}
}   // namespace ns_bnet_impl_FixedVector_int_8_1_bnet_impl_StdAllocator_int_reserve

// @f4 0x1426cc650
namespace ns_bnet_impl_FixedVector_reserve_ElementNode_8 {
struct Item {
    uint8_t data[0x8];
};

extern "C" void __fastcall std_vector_Reallocate_ElementNode(void* v, size_t n);

struct Vec {
    Item* first;
    Item* last;
    Item* end;

    size_t Cap() const { return static_cast<size_t>(end - first); }
    void Reserve(size_t n) {
        if (Cap() < n) {
            if (n > 0x1fffffffffffffffull) {
                std::_Xlength_error("vector<T> too long");
            }
            std_vector_Reallocate_ElementNode(this, n);
        }
    }
    void EnsureCap(size_t n) {
        size_t minCap = (first != last) ? Cap() : 8;
        if (n > minCap) {
            Reserve(n);
        }
    }
};


struct Helper {
    // src: reasoned name
    static void EnsureVecCap(Vec* v, size_t n);
};


// Ensures vector capacity exceeds minimum threshold before reserving n elements.
void Helper::EnsureVecCap(Vec* v, size_t n) {
    v->EnsureCap(n);
}
}   // namespace ns_bnet_impl_FixedVector_reserve_ElementNode_8

// @f4 0x1426cf3f0
namespace ns_bnet_impl_FixedVector_dtor_Entitlements {

extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);

struct HeapVector;
void bnet_impl_FixedVector_clear_Entitlements(HeapVector* p);

struct Object
{
    ~Object();

    char m_data[0x730];
};

// The heap part of the vector: it destroys what it holds and frees its block when it goes away.
struct HeapVector
{
    ~HeapVector()
    {
        if (first)
        {
            Object* const end = last;
            for (Object* item = first; item != end; ++item)
            {
                if (item)
                    item->~Object();
            }
            bnet_impl_detail_ToValue_ctor_helper(first);
            first = 0;
            last = 0;
            limit = 0;
        }
    }

    Object* first;
    Object* last;
    Object* limit;
};

// src: reasoned from the byte pattern shared with sibling destructors in
// src/f4staging/f4blk_o2.cpp.
struct DynArray
{
    __forceinline ~DynArray() { bnet_impl_FixedVector_clear_Entitlements(&items); }

    HeapVector items;
};

void bnet_impl_FixedVector_dtor_Entitlements(DynArray* self)
{
    self->~DynArray();
}

}   // namespace ns_bnet_impl_FixedVector_dtor_Entitlements

// @f4 0x1426cf870
namespace ns_bnet_impl_FixedVector_ClearStaticBuffer_Entitlements {
struct Element {
    char data[0x730];
};
struct Array {
    char pad00[0x18];
    size_t count;                 // 18
    Element items[1];   // 20
};
void bnet_EntitlementsType_BaseMapping_dtor(Element* element);

// Destroys the count elements of the inline array (bnet_EntitlementsType_BaseMapping_dtor).
void bnet_impl_FixedVector_ClearStaticBuffer_Entitlements(Array* array)
{
    for (size_t i = 0; i < array->count; ++i) {
        bnet_EntitlementsType_BaseMapping_dtor(&array->items[i]);
    }
}
}   // namespace ns_bnet_impl_FixedVector_ClearStaticBuffer_Entitlements

// @f4 0x1426cfb10
namespace ns_bnet_impl_FixedVector_CopyStaticToDynamic_Entitlements {
namespace std {
    __declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char*);
}

struct Elem {
    uint8_t raw[0x730];
};

struct DynArray;
extern void std_vector_Reallocate_Mapping(DynArray* self, size_t count);
extern void std_vector_push_back_Mapping(DynArray* self, const Elem& val);
extern void bnet_EntitlementsType_BaseMapping_dtor(Elem* elem);

struct DynArray {
    Elem* m_first;
    Elem* m_last;
    Elem* m_end;
    size_t m_inlineSize;
    Elem m_inlineBuf[1];

    // src: reasoned name (migrate inline element buffer to dynamic vector storage)
    void MigrateToDynamic(size_t newCap);
};

void DynArray::MigrateToDynamic(size_t newCap) {
    if (static_cast<size_t>(m_end - m_first) < newCap) {
        if (newCap > static_cast<size_t>(0x239e0d5b450239ULL)) {
            std::_Xlength_error("vector<T> too long");
        }
        std_vector_Reallocate_Mapping(this, newCap);
    }
    for (size_t i = 0; i < m_inlineSize; ++i) {
        std_vector_push_back_Mapping(this, m_inlineBuf[i]);
    }
    for (size_t i = 0; i < m_inlineSize; ++i) {
        bnet_EntitlementsType_BaseMapping_dtor(&m_inlineBuf[i]);
    }
}
}   // namespace ns_bnet_impl_FixedVector_CopyStaticToDynamic_Entitlements

// @f4 0x1426cfff0
// src: REASONED returns the last slot address using external storage or the buffer embedded in the object.
uintptr_t LastSlotAddressStride730(const uintptr_t* fields) {
    const uintptr_t offset = fields[3] * 0x730;
    const uintptr_t base = fields[0];
    if (base != fields[1]) {
        return offset - 0x730 + base;
    }
    return offset - 0x710 + reinterpret_cast<uintptr_t>(fields);
}

// @f4 0x1426d0050
namespace ns_bnet_impl_FixedVector_capacity_Entitlements {
struct Entry {
    char data[0x730];
};
struct Object {
    Entry* begin;     // 00
    Entry* end;       // 08
    Entry* capacity;  // 10
};

// The capacity in entries, or 1 when the array is empty.
size_t bnet_impl_FixedVector_capacity_Entitlements(Object* object)
{
    Entry* begin = object->begin;
    if (begin != object->end) {
        return object->capacity - begin;
    }
    return 1;
}
}   // namespace ns_bnet_impl_FixedVector_capacity_Entitlements

// @f4 0x1426d00c0
namespace ns_bnet_impl_FixedVector_cbegin_ElementNode {
struct StandInStruct {
    void* first;
    void* second;

};

void* bnet_impl_FixedVector_cbegin_ElementNode(StandInStruct* obj)
{
    if (obj->first == obj->second) {
        return reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(obj) + 0x20);
    }
    return obj->first;
}
}   // namespace ns_bnet_impl_FixedVector_cbegin_ElementNode

// @f4 0x1426d00d0
namespace ns_bnet_impl_FixedVector_cend_ElementNode {
struct TargetStruct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

extern "C" uint64_t bnet_impl_FixedVector_cend_ElementNode(TargetStruct* self)
{
    uint64_t rdx = self->unk00;
    uint64_t rax = self->unk18;

    if (rdx != self->unk08)
    {
        return (rdx + rax * 8);
    }

    return (uintptr_t)self + (rax + 4) * 8;
}
}   // namespace ns_bnet_impl_FixedVector_cend_ElementNode

// @f4 0x1426d00f0
namespace ns_bnet_impl_FixedVector_clear_Entitlements {
extern "C" void bnet_EntitlementsType_BaseMapping_dtor(void* self);
extern "C" void std_vector_clear_Entitlements(void* self);

struct Cls {
    void* unk00;
    void* unk08;
    uint8_t unk10[8];
    uint64_t unk18;
    uint8_t unk20[0x730];
};

extern "C" void bnet_impl_FixedVector_clear_Entitlements(Cls* self)
{
    if (self->unk00 == self->unk08) {
        uint64_t i = 0;
        if (self->unk18 > 0) {
            uint8_t* p = self->unk20;
            do {
                bnet_EntitlementsType_BaseMapping_dtor(p);
                ++i;
                p += 0x730;
            } while (i < self->unk18);
            self->unk18 = 0;
            return;
        }
        self->unk18 = 0;
        return;
    }
    std_vector_clear_Entitlements(self);
    self->unk18 = 0;
}
}   // namespace ns_bnet_impl_FixedVector_clear_Entitlements

// @f4 0x1426d22d0
namespace ns_bnet_impl_FixedVector_CopyStaticToDynamic_AssociatedMedia {
namespace std {
    __declspec(dllimport, noreturn) void _Xlength_error(const char* message);
}

struct VectorItem {
    char storage[0x4f8];
};

struct VectorHost {
    char* first;         // 0x00
    char* last;          // 0x08
    char* storageEnd;    // 0x10
    size_t count;        // 0x18
    VectorItem items[1]; // 0x20
};

void std_vector_Reallocate_AssociatedMedia(VectorHost* self, size_t requested);
void std_vector_push_back_AssociatedMedia(VectorHost* self, void* item);
void bnet_impl_FixedVector_ClearStaticBuffer_AssociatedMedia(VectorHost* self);

void bnet_impl_FixedVector_CopyStaticToDynamic_AssociatedMedia(VectorHost* self, size_t requested)
{
    size_t capacity = (size_t)((self->storageEnd - self->first) / (ptrdiff_t)sizeof(VectorItem));
    if (capacity < requested) {
        if (requested > (size_t)-1 / sizeof(VectorItem)) {
            std::_Xlength_error("vector<T> too long");
        }
        std_vector_Reallocate_AssociatedMedia(self, requested);
    }
    for (size_t i = 0; i < self->count; ++i) {
        std_vector_push_back_AssociatedMedia(self, &self->items[i]);
    }
    bnet_impl_FixedVector_ClearStaticBuffer_AssociatedMedia(self);
}
}   // namespace ns_bnet_impl_FixedVector_CopyStaticToDynamic_AssociatedMedia

// @f4 0x1426d2380
namespace ns_bnet_impl_FixedVector_CopyStaticToDynamic_Catalog {
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* block);

// A heap buffer released through the allocator's free function.
struct Buffer {
    void* data;
    uint64_t size;
    uint64_t capacity;

    void Release()
    {
        if (data) {
            bnet_impl_detail_ToValue_ctor_helper(data);
            data = 0;
            size = 0;
            capacity = 0;
        }
    }
};

// 408-byte record: two buffers and other data.
struct Record {
    Buffer first;
    uint8_t pad18[0x30];
    Buffer second;
    uint8_t pad60[0x198 - 0x60];
};

struct RecordVector {
    Record* first;
    Record* last;
    Record* end;
};

struct RecordSet;

void std_vector_Reallocate_LocalizationData(RecordSet* set, uint64_t count);
void std_vector_push_back_Catalog(RecordSet* set, Record* record);

struct RecordSet {
    RecordVector records;
    uint64_t count;
    Record pending[1];

    void Reserve(uint64_t wanted)
    {
        if ((uint64_t)(records.end - records.first) < wanted) {
            if (0xa0a0a0a0a0a0a0ULL < wanted)
                std::_Xlength_error("vector<T> too long");
            std_vector_Reallocate_LocalizationData(this, wanted);
        }
    }
};

// Reserves room for the given number of records, moves every pending record into the vector and then releases the
// pending records' buffers.
void bnet_impl_FixedVector_CopyStaticToDynamic_Catalog(RecordSet* set, uint64_t wanted)
{
    set->Reserve(wanted);
    for (uint64_t i = 0; i < set->count; ++i)
        std_vector_push_back_Catalog(set, &set->pending[i]);
    for (uint64_t i = 0; i < set->count; ++i) {
        Record* record = &set->pending[i];
        record->second.Release();
        record->first.Release();
    }
}
}   // namespace ns_bnet_impl_FixedVector_CopyStaticToDynamic_Catalog

// @f4 0x1426d2490
namespace ns_bnet_impl_FixedVector_CopyStaticToDynamic_Fulfillment {
namespace std {
    __declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char*);
}

struct Elem {
    uint8_t raw[0x298];
};

struct DynArray;
extern void std_vector_Reallocate_Fulfillment(DynArray* self, size_t count);
extern void std_vector_push_back_Fulfillment(DynArray* self, const Elem& val);
extern void bnet_impl_FixedVector_ClearStaticBuffer_Fulfillment(DynArray* self);

struct DynArray {
    Elem* m_first;
    Elem* m_last;
    Elem* m_end;
    size_t m_inlineSize;
    Elem m_inlineBuf[1];

    // src: reasoned name (migrate inline element buffer to dynamic vector storage)
    void MigrateToDynamic(size_t newCap);
};

void DynArray::MigrateToDynamic(size_t newCap) {
    if (static_cast<size_t>(m_end - m_first) < newCap) {
        if (newCap > static_cast<size_t>(0x62b2e43dafcea6ULL)) {
            std::_Xlength_error("vector<T> too long");
        }
        std_vector_Reallocate_Fulfillment(this, newCap);
    }
    for (size_t i = 0; i < m_inlineSize; ++i) {
        std_vector_push_back_Fulfillment(this, m_inlineBuf[i]);
    }
    bnet_impl_FixedVector_ClearStaticBuffer_Fulfillment(this);
}
}   // namespace ns_bnet_impl_FixedVector_CopyStaticToDynamic_Fulfillment

// @f4 0x1426d2c20
// src: REASONED returns the last slot address using external storage or the buffer embedded in the object.
uintptr_t LastSlotAddressStride4F8(const uintptr_t* fields) {
    const uintptr_t offset = fields[3] * 0x4f8;
    const uintptr_t base = fields[0];
    if (base != fields[1]) {
        return offset - 0x4f8 + base;
    }
    return offset - 0x4d8 + reinterpret_cast<uintptr_t>(fields);
}

// @f4 0x1426d2c50
// src: REASONED returns the last slot address using external storage or the buffer embedded in the object.
uintptr_t LastSlotAddressStride298(const uintptr_t* fields) {
    const uintptr_t offset = fields[3] * 0x298;
    const uintptr_t base = fields[0];
    if (base != fields[1]) {
        return offset - 0x298 + base;
    }
    return offset - 0x278 + reinterpret_cast<uintptr_t>(fields);
}

// @f4 0x1426d2cb0
namespace ns_bnet_impl_FixedVector_capacity_AssociatedMedia {
struct Range
{
    uint8_t* begin;
    uint8_t* end;
    uint8_t* current;
};

uint64_t bnet_impl_FixedVector_capacity_AssociatedMedia(Range* object)
{
    uint8_t* begin = object->begin;
    if (begin != object->end)
        return (object->current - begin) / 1272;
    return 1;
}
}   // namespace ns_bnet_impl_FixedVector_capacity_AssociatedMedia

// @f4 0x1426d2cf0
namespace ns_bnet_impl_FixedVector_capacity_Catalog {
struct Entry {
    char data[0x198];
};
struct Object {
    Entry* begin;     // 00
    Entry* end;       // 08
    Entry* capacity;  // 10
};

// The capacity in entries, or 5 when the array is empty.
size_t bnet_impl_FixedVector_capacity_Catalog(Object* object)
{
    Entry* begin = object->begin;
    if (begin != object->end) {
        return object->capacity - begin;
    }
    return 5;
}
}   // namespace ns_bnet_impl_FixedVector_capacity_Catalog

// @f4 0x1426d2d30
namespace ns_bnet_impl_FixedVector_capacity_Fulfillment {
struct Entry {
    char data[0x298];
};
struct Object {
    Entry* begin;     // 00
    Entry* end;       // 08
    Entry* capacity;  // 10
};

// The capacity in entries, or 1 when the array is empty.
size_t bnet_impl_FixedVector_capacity_Fulfillment(Object* object)
{
    Entry* begin = object->begin;
    if (begin != object->end) {
        return object->capacity - begin;
    }
    return 1;
}
}   // namespace ns_bnet_impl_FixedVector_capacity_Fulfillment

// @f4 0x1426d2f30
namespace ns_bnet_impl_FixedVector_emplace_back_AssociatedMedia {
struct Object
{
    uint8_t* begin;
    uint8_t* end;
    uint64_t unk10;
    uint64_t count;
};

void std_vector_emplace_back_AssociatedMedia(Object* buffer);
void bnet_impl_FixedVector_CopyStaticToDynamic_AssociatedMedia(Object* buffer, uint64_t value);
uint8_t* bnet_impl_Memory_PlacementNew_bnet_VCCS_AssociatedMedia(uint8_t* slot);

uint8_t* bnet_impl_FixedVector_emplace_back_AssociatedMedia(Object* buffer)
{
    if (buffer->begin != buffer->end)
    {
        std_vector_emplace_back_AssociatedMedia(buffer);
        buffer->count = (buffer->end - buffer->begin) / 0x4f8;
        return buffer->end - 0x4f8;
    }

    const uint64_t next = buffer->count + 1;
    if (next > 1)
    {
        bnet_impl_FixedVector_CopyStaticToDynamic_AssociatedMedia(buffer, next);
        std_vector_emplace_back_AssociatedMedia(buffer);
        buffer->count = (buffer->end - buffer->begin) / 0x4f8;
        return buffer->end - 0x4f8;
    }

    uint8_t* slot = bnet_impl_Memory_PlacementNew_bnet_VCCS_AssociatedMedia(reinterpret_cast<uint8_t*>(buffer) - 0x4d8 + next * 0x4f8);
    ++buffer->count;
    return slot;
}
}   // namespace ns_bnet_impl_FixedVector_emplace_back_AssociatedMedia

// @f4 0x1426d2fe0
namespace ns_bnet_impl_FixedVector_emplace_back_Fulfillment {
struct Cursor {
    Cursor() : data(), field_18(0), flag(0) {}

    std::vector<uint8_t> data;
    void* field_18;
    uint8_t flag;
};

struct Element {
    Element()
    {
        cursor.data.clear();
        limit = 0x7fffffff;
        active = 0;
    }

    void* field_00;
    Cursor cursor;
    uint8_t field_30[0x240];
    int32_t limit;
    uint8_t field_274[0x1c];
    uint8_t active;
    uint8_t field_291[7];
};

struct ElementList {
    Element* begin;
    Element* end;
    void* field_10;
    size_t count;
    Element inlineElements[1];
};

void bnet_impl_FixedVector_CopyStaticToDynamic_Fulfillment(ElementList* list, size_t capacity);
void std_vector_emplace_back_Fulfillment(ElementList* list);

// Appends a default-constructed element, using the inline storage while the list is empty and holds nothing yet.
Element* bnet_impl_FixedVector_emplace_back_Fulfillment(ElementList* list)
{
    if (list->begin != list->end) {
        std_vector_emplace_back_Fulfillment(list);
        list->count = list->end - list->begin;
        return list->end - 1;
    }
    size_t newCount = list->count + 1;
    if (newCount > 1) {
        bnet_impl_FixedVector_CopyStaticToDynamic_Fulfillment(list, newCount);
        std_vector_emplace_back_Fulfillment(list);
        list->count = list->end - list->begin;
        return list->end - 1;
    }
    Element* element = new (&list->inlineElements[newCount - 1]) Element;
    ++list->count;
    return element;
}
}   // namespace ns_bnet_impl_FixedVector_emplace_back_Fulfillment

// @f4 0x1426d30c0
namespace ns_bnet_impl_FixedVector_emplace_back_Price {
struct Element {
    uint8_t data[0x710];
};

struct Container {
    uint8_t* begin;
    uint8_t* current;
    uint64_t unk10;
    uint64_t count;
    Element elements[8];
};

void std_vector_emplace_back_Price(Container* container);
void bnet_impl_FixedVector_CopyStaticToDynamic_Price(Container* container, uint64_t count);
Element* bnet_impl_Memory_PlacementNew_bnet_VCCS_Price(Element* element);

Element* bnet_impl_FixedVector_emplace_back_Price(Container* container)
{
    Container* self = container;

    if (self->begin != self->current)
    {
        std_vector_emplace_back_Price(self);
        uint8_t* end = self->current;
        self->count = (int64_t)(end - self->begin) / (int64_t)sizeof(Element);
        return reinterpret_cast<Element*>(end) - 1;
    }

    uint64_t next = self->count + 1;
    if (next > 8)
    {
        bnet_impl_FixedVector_CopyStaticToDynamic_Price(self, next);
        std_vector_emplace_back_Price(self);
        uint8_t* end = self->current;
        self->count = (int64_t)(end - self->begin) / (int64_t)sizeof(Element);
        return reinterpret_cast<Element*>(end) - 1;
    }

    Element* element = bnet_impl_Memory_PlacementNew_bnet_VCCS_Price(&self->elements[next - 1]);
    ++self->count;
    return element;
}
}   // namespace ns_bnet_impl_FixedVector_emplace_back_Price

// @f4 0x1426d3320
namespace ns_bnet_impl_FixedVector_push_back_Catalog {
struct StringPair {
    unsigned __int64 storage[51];
    StringPair(const StringPair& source);
};
struct Item : StringPair {};
typedef Item Element;

template<class T> static void ConstructAt(T* destination, const Element& item) {
    new (destination) T(item);
}
class Vec {
public:
    void push_back(const Element& item);
    Element* first;
    Element* last;
    Element* limit;
};
class StringPairVector {
public:
    void bnet_impl_FixedVector_CopyStaticToDynamic_Catalog(size_t capacity);
    void push_back(const Element& item);
private:
    Vec dynamic;
    size_t count;
    std::aligned_storage<sizeof(Element), __alignof(Element)>::type slots[5];
};
// src: the dynamic-vector append and element constructor bound by this packet's symbol map.
void StringPairVector::push_back(const Element& item)
{
    if (dynamic.first != dynamic.last) {
        dynamic.push_back(item);
        count = dynamic.last - dynamic.first;
    } else {
        size_t required = count + 1;
        if (required > 5) {
            bnet_impl_FixedVector_CopyStaticToDynamic_Catalog(required);
            dynamic.push_back(item);
            count = dynamic.last - dynamic.first;
        } else {
            ConstructAt(reinterpret_cast<Element*>(&slots[required - 1]), item);
            ++count;
        }
    }
}
}   // namespace ns_bnet_impl_FixedVector_push_back_Catalog

// @f4 0x1426d69c0
namespace ns_bnet_impl_FixedVector_CopyStaticToDynamic_MediaImage {
namespace std {
    __declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char*);
}

struct Elem {
    uint8_t raw[0x4f0];
};

struct DynArray;
extern void std_vector_Reallocate_MediaImage(DynArray* self, size_t count);
extern void std_vector_push_back_MediaImage(DynArray* self, const Elem& val);
extern void bnet_impl_FixedVector_ClearStaticBuffer_MediaImage(DynArray* self);

struct DynArray {
    Elem* m_first;
    Elem* m_last;
    Elem* m_end;
    size_t m_inlineSize;
    Elem m_inlineBuf[1];

    // src: reasoned name (migrate inline element buffer to dynamic vector storage)
    void MigrateToDynamic(size_t newCap);
};

void DynArray::MigrateToDynamic(size_t newCap) {
    if (static_cast<size_t>(m_end - m_first) < newCap) {
        if (newCap > static_cast<size_t>(0x33d91d2a2067b2ULL)) {
            std::_Xlength_error("vector<T> too long");
        }
        std_vector_Reallocate_MediaImage(this, newCap);
    }
    for (size_t i = 0; i < m_inlineSize; ++i) {
        std_vector_push_back_MediaImage(this, m_inlineBuf[i]);
    }
    bnet_impl_FixedVector_ClearStaticBuffer_MediaImage(this);
}
}   // namespace ns_bnet_impl_FixedVector_CopyStaticToDynamic_MediaImage

// @f4 0x1426d6a70
namespace ns_bnet_impl_FixedVector_CopyStaticToDynamic_MediaImageFile {
namespace std {
    __declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char*);

}

extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* ptr);


struct Elem {
    void* ptr;
    void* last;
    void* end;
    uint8_t post[0x160];
};

struct DynArray;
extern void std_vector_Reallocate_MediaImageFile(DynArray* self, size_t count);
extern void std_vector_push_back_MediaImageFile(DynArray* self, const Elem& val);

struct DynArray {
    Elem* m_first;
    Elem* m_last;
    Elem* m_end;
    size_t m_inlineSize;
    Elem m_inlineBuf[1];

    // src: reasoned name (migrate inline element buffer to dynamic vector storage)
    void MigrateToDynamic(size_t newCap);
};

void DynArray::MigrateToDynamic(size_t newCap) {
    if (static_cast<size_t>(m_end - m_first) < newCap) {
        if (newCap > static_cast<size_t>(0xae4c415c9882b9ULL)) {
            std::_Xlength_error("vector<T> too long");
        }
        std_vector_Reallocate_MediaImageFile(this, newCap);
    }
    for (size_t i = 0; i < m_inlineSize; ++i) {
        std_vector_push_back_MediaImageFile(this, m_inlineBuf[i]);
    }
    for (size_t i = 0; i < m_inlineSize; ++i) {
        if (m_inlineBuf[i].ptr) {
            bnet_impl_detail_ToValue_ctor_helper(m_inlineBuf[i].ptr);
            m_inlineBuf[i].ptr = 0;
            m_inlineBuf[i].last = 0;
            m_inlineBuf[i].end = 0;
        }
    }
}
}   // namespace ns_bnet_impl_FixedVector_CopyStaticToDynamic_MediaImageFile

// @f4 0x1426d7280
// src: REASONED returns the last slot address using external storage or the buffer embedded in the object.
uintptr_t LastSlotAddressStride4F0(const uintptr_t* fields) {
    const uintptr_t offset = fields[3] * 0x4f0;
    const uintptr_t base = fields[0];
    if (base != fields[1]) {
        return offset - 0x4f0 + base;
    }
    return offset - 0x4d0 + reinterpret_cast<uintptr_t>(fields);
}

// @f4 0x1426d72b0
// src: REASONED returns the last slot address using external storage or the buffer embedded in the object.
uintptr_t LastSlotAddressStride178(const uintptr_t* fields) {
    const uintptr_t offset = fields[3] * 0x178;
    const uintptr_t base = fields[0];
    if (base != fields[1]) {
        return offset - 0x178 + base;
    }
    return offset - 0x158 + reinterpret_cast<uintptr_t>(fields);
}

// @f4 0x1426d72e0
// src: REASONED returns the last slot address using external storage or the buffer embedded in the object.
uintptr_t LastSlotAddressStride1C0(const uintptr_t* fields) {
    const uintptr_t offset = fields[3] * 0x1c0;
    const uintptr_t base = fields[0];
    if (base != fields[1]) {
        return offset - 0x1c0 + base;
    }
    return offset - 0x1a0 + reinterpret_cast<uintptr_t>(fields);
}

// @f4 0x1426d7310
namespace ns_bnet_impl_FixedVector_capacity_MediaImage {
struct Entry {
    char data[0x4f0];
};
struct Object {
    Entry* begin;     // 00
    Entry* end;       // 08
    Entry* capacity;  // 10
};

// The capacity in entries, or 10 when the array is empty.
size_t bnet_impl_FixedVector_capacity_MediaImage(Object* object)
{
    Entry* begin = object->begin;
    if (begin != object->end) {
        return object->capacity - begin;
    }
    return 10;
}
}   // namespace ns_bnet_impl_FixedVector_capacity_MediaImage

// @f4 0x1426d7350
namespace ns_bnet_impl_FixedVector_capacity_MediaImageFile {
struct Entry {
    char data[0x178];
};
struct Object {
    Entry* begin;     // 00
    Entry* end;       // 08
    Entry* capacity;  // 10
};

// The capacity in entries, or 3 when the array is empty.
size_t bnet_impl_FixedVector_capacity_MediaImageFile(Object* object)
{
    Entry* begin = object->begin;
    if (begin != object->end) {
        return object->capacity - begin;
    }
    return 3;
}
}   // namespace ns_bnet_impl_FixedVector_capacity_MediaImageFile

// @f4 0x1426d7390
namespace ns_bnet_impl_FixedVector_capacity_MediaLink {
struct Entry {
    char data[0x1c0];
};
struct Object {
    Entry* begin;     // 00
    Entry* end;       // 08
    Entry* capacity;  // 10
};

// The capacity in entries, or 10 when the array is empty.
size_t bnet_impl_FixedVector_capacity_MediaLink(Object* object)
{
    Entry* begin = object->begin;
    if (begin != object->end) {
        return object->capacity - begin;
    }
    return 10;
}
}   // namespace ns_bnet_impl_FixedVector_capacity_MediaLink

// @f4 0x1426d7430
namespace ns_bnet_impl_FixedVector_push_back_MediaImage {
struct Element_bnet_impl_Memory_PlacementNew_bnet_MediaImage_bnet_MediaImage
{
    Element_bnet_impl_Memory_PlacementNew_bnet_MediaImage_bnet_MediaImage(const Element_bnet_impl_Memory_PlacementNew_bnet_MediaImage_bnet_MediaImage& o) throw();
    char data[0x4f0];
};

struct DynArray
{
    void MigrateToDynamic(uint64_t count) throw();

    Element_bnet_impl_Memory_PlacementNew_bnet_MediaImage_bnet_MediaImage* first;       // 0x00
    Element_bnet_impl_Memory_PlacementNew_bnet_MediaImage_bnet_MediaImage* last;        // 0x08
    uint64_t pad10;
    uint64_t count;                     // 0x18
    Element_bnet_impl_Memory_PlacementNew_bnet_MediaImage_bnet_MediaImage inlineData[10];   // 0x20

    void bnet_impl_FixedVector_push_back_MediaImage(const Element_bnet_impl_Memory_PlacementNew_bnet_MediaImage_bnet_MediaImage* element);
};

void std_vector_push_back_MediaImage(DynArray* self, const Element_bnet_impl_Memory_PlacementNew_bnet_MediaImage_bnet_MediaImage* element) throw();

void DynArray::bnet_impl_FixedVector_push_back_MediaImage(const Element_bnet_impl_Memory_PlacementNew_bnet_MediaImage_bnet_MediaImage* element)
{
    if (first != last)
    {
        std_vector_push_back_MediaImage(this, element);
        count = last - first;
        return;
    }
    uint64_t needed = count + 1;
    if (needed > 10)
    {
        MigrateToDynamic(needed);
        std_vector_push_back_MediaImage(this, element);
        count = last - first;
    }
    else
    {
        Element_bnet_impl_Memory_PlacementNew_bnet_MediaImage_bnet_MediaImage* p = &inlineData[needed - 1];
        p->Element_bnet_impl_Memory_PlacementNew_bnet_MediaImage_bnet_MediaImage::Element_bnet_impl_Memory_PlacementNew_bnet_MediaImage_bnet_MediaImage(*element);
        ++count;
    }
}
}   // namespace ns_bnet_impl_FixedVector_push_back_MediaImage

// @f4 0x1426d74e0
namespace ns_bnet_impl_FixedVector_push_back_MediaImageFile {
struct Item;
void bnet_MediaImageFile_ctor(Item* slot, const Item& item);

struct Item
{
    uint8_t data[0x178];
    __forceinline Item(const Item& other)
    {
        bnet_MediaImageFile_ctor(this, other);
    }
};

struct Vec
{
    uint8_t* begin;
    uint8_t* end;
    uint64_t unk10;
    uint64_t count;
};

void std_vector_push_back_MediaImageFile(Vec* vec, const Item& item);
void bnet_impl_FixedVector_CopyStaticToDynamic_MediaImageFile(Vec* vec, uint64_t newCount);

// src: PDB 1.10.155 bnet::_impl::FixedVector<bnet::MediaImageFile,3,1,bnet::_impl::StdAllocator<bnet::MediaImageFile> >::push_back
void bnet_impl_FixedVector_push_back_MediaImageFile(Vec* vec, const Item& item)
{
    uint64_t next = static_cast<uint64_t>(-2);

    if (vec->begin != vec->end)
    {
        std_vector_push_back_MediaImageFile(vec, item);
        next = static_cast<uint64_t>((vec->end - vec->begin) / 0x178);
    }
    else
    {
        uint64_t newCount = vec->count + 1;
        if (newCount > 3)
        {
            bnet_impl_FixedVector_CopyStaticToDynamic_MediaImageFile(vec, newCount);
            std_vector_push_back_MediaImageFile(vec, item);
            next = static_cast<uint64_t>((vec->end - vec->begin) / 0x178);
        }
        else
        {
            Item* slot = reinterpret_cast<Item*>(
                reinterpret_cast<uint8_t*>(vec) - 0x158 + newCount * 0x178);
            ::new (slot) Item(item);
            ++vec->count;
            return;
        }
    }

    vec->count = next;
}
}   // namespace ns_bnet_impl_FixedVector_push_back_MediaImageFile

// @f4 0x1426d75a0
namespace ns_bnet_impl_FixedVector_push_back_MediaLink {
struct LocalFixedString {
    char* first;
    char* last;
    char* limit;
    size_t length;
    char local[72];
    LocalFixedString(LocalFixedString&& other);
    ~LocalFixedString();
};
struct FixedString {
    char* first;
    char* last;
    char* limit;
    size_t length;
    char local[304];
    FixedString(FixedString&& other);
};
struct TextValue {
    FixedString data;
    TextValue(TextValue&& other) : data(std::move(other.data)) {}
};
struct TextEntry {
    LocalFixedString key;
    unsigned int value;
    TextValue text;

    TextEntry(TextEntry&& other)
        : key(std::move(other.key)), value(other.value), text(std::move(other.text)) {}
};
static_assert(sizeof(TextEntry) == 448, "text entry stride");


typedef TextEntry Element;

template<class T> static void ConstructAt(T* destination, Element&& item) {
    new (destination) T(std::move(item));
}
class DynamicVector {
public:
    void std_vector_push_back_MediaLink(Element&& item);
    Element* first;
    Element* last;
    Element* limit;
};
class InlineTextEntries {
public:
    void bnet_impl_FixedVector_CopyStaticToDynamic_MediaLink(size_t capacity);
    void bnet_impl_FixedVector_push_back_MediaLink(Element&& item);
private:
    DynamicVector dynamic;
    size_t count;
    std::aligned_storage<sizeof(Element), __alignof(Element)>::type slots[10];
};
// src: the dynamic-vector append and element constructor bound by this packet's symbol map.
void InlineTextEntries::bnet_impl_FixedVector_push_back_MediaLink(Element&& item)
{
    if (dynamic.first != dynamic.last) {
        dynamic.std_vector_push_back_MediaLink(std::move(item));
        count = dynamic.last - dynamic.first;
    } else {
        size_t required = count + 1;
        if (required > 10) {
            bnet_impl_FixedVector_CopyStaticToDynamic_MediaLink(required);
            dynamic.std_vector_push_back_MediaLink(std::move(item));
            count = dynamic.last - dynamic.first;
        } else {
            ConstructAt(reinterpret_cast<Element*>(&slots[required - 1]), std::move(item));
            ++count;
        }
    }
}
}   // namespace ns_bnet_impl_FixedVector_push_back_MediaLink

// @f4 0x1426db280
namespace ns_bnet_impl_FixedVector_CopyStaticToDynamic_LegalDocument {
namespace std {
    __declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char*);
}

struct Elem {
    uint8_t raw[0x128];
};

struct DynArray;
extern void std_vector_Reallocate_LegalDocument(DynArray* self, size_t count);
extern void std_vector_push_back_LegalDocument(DynArray* self, const Elem& val);
extern void bnet_LegalDocument_dtor(Elem* elem);

struct DynArray {
    Elem* m_first;
    Elem* m_last;
    Elem* m_end;
    size_t m_inlineSize;
    Elem m_inlineBuf[1];

    // src: reasoned name (migrate inline element buffer to dynamic vector storage)
    void MigrateToDynamic(size_t newCap);
};

void DynArray::MigrateToDynamic(size_t newCap) {
    if (static_cast<size_t>(m_end - m_first) < newCap) {
        if (newCap > static_cast<size_t>(0xdd67c8a60dd67cULL)) {
            std::_Xlength_error("vector<T> too long");
        }
        std_vector_Reallocate_LegalDocument(this, newCap);
    }
    for (size_t i = 0; i < m_inlineSize; ++i) {
        std_vector_push_back_LegalDocument(this, m_inlineBuf[i]);
    }
    for (size_t i = 0; i < m_inlineSize; ++i) {
        bnet_LegalDocument_dtor(&m_inlineBuf[i]);
    }
}
}   // namespace ns_bnet_impl_FixedVector_CopyStaticToDynamic_LegalDocument

// @f4 0x1426dbac0
namespace ns_bnet_impl_FixedVector_push_back_LegalDocument {
struct Item;
void bnet_LegalDocument_ctor(Item* dest, const Item* src);
struct Item {
    unsigned __int64 storage[37];
    Item(const Item& src) {
        bnet_LegalDocument_ctor(this, &src);
    }
};
class Vec {
public:
    void push_back(const Item& item);
    Item* first;
    Item* last;
    Item* limit;
};
template<class T> static void ConstructAt(T* dest, const T& item) { new (dest) T(item); }
class DynArray {
public:
    void MigrateToDynamic(size_t required);
    void bnet_impl_FixedVector_push_back_LegalDocument(const Item& item);
private:
    Vec dynamic;
    size_t count;
    std::aligned_storage<sizeof(Item), __alignof(Item)>::type slots[5];
};

void DynArray::bnet_impl_FixedVector_push_back_LegalDocument(const Item& item)
{
    if (dynamic.first != dynamic.last) {
        dynamic.push_back(item);
        count = dynamic.last - dynamic.first;
    } else {
        size_t required = count + 1;
        if (required > 5) {
            MigrateToDynamic(required);
            dynamic.push_back(item);
            count = dynamic.last - dynamic.first;
        } else {
            ConstructAt(reinterpret_cast<Item*>(&slots[required - 1]), item);
            ++count;
        }
    }
}
}   // namespace ns_bnet_impl_FixedVector_push_back_LegalDocument
