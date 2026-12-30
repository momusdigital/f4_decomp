// Functions of bnet/FixedVector in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>

// @f4 0x1426d0280
namespace ns_bnet_impl_FixedVector_emplace_back_Entitlements {
// 0x730-byte record; its constructor is out of line.
struct Record
{
    uint8_t bytes[0x730];

    Record() { bnet_EntitlementsType_BaseMapping_ctor(); }
    Record* bnet_EntitlementsType_BaseMapping_ctor();
};

// Heap storage for records, laid out as first/last/end pointers.
struct RecordVector
{
    Record* first;
    Record* last;
    Record* end;

    void std_vector_Reserve_Entitlements(size_t extra);

    bool Empty() const { return first == last; }
    void Construct(Record* where) { new (where) Record(); }
    void EmplaceBack()
    {
        if (last == end)
            std_vector_Reserve_Entitlements(1);
        Construct(last);
        ++last;
    }
};

// Small vector: a heap vector of records plus one record stored inline.
struct RecordList
{
    RecordVector heap;
    size_t count;
    Record inlineRecords[1];

    void bnet_impl_FixedVector_CopyStaticToDynamic_Entitlements(size_t newCount);
    Record* bnet_impl_FixedVector_emplace_back_Entitlements();
};

// Appends a default-constructed record and returns it. While the heap vector is empty the
// first record lives inline; a second one moves the inline record to the heap first.
Record* RecordList::bnet_impl_FixedVector_emplace_back_Entitlements()
{
    if (!heap.Empty())
    {
        heap.EmplaceBack();
        Record* last = heap.last;
        count = last - heap.first;
        return last - 1;
    }
    size_t newCount = count + 1;
    if (newCount > 1)
    {
        bnet_impl_FixedVector_CopyStaticToDynamic_Entitlements(newCount);
        heap.EmplaceBack();
        Record* last = heap.last;
        count = last - heap.first;
        return last - 1;
    }
    Record* record = new (&inlineRecords[newCount - 1]) Record();
    ++count;
    return record;
}
}   // namespace ns_bnet_impl_FixedVector_emplace_back_Entitlements

// @f4 0x1426d6b50
namespace ns_bnet_impl_FixedVector_CopyStaticToDynamic_MediaLink {
// src: vector reserve diagnostic and fixed-vector storage layout
namespace std { __declspec(dllimport) __declspec(noreturn) void _Xlength_error(const char*); }
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);
struct Buffer {
    char* first;
    char* last;
    char* limit;
    ~Buffer() {
        if (first) {
            bnet_impl_detail_ToValue_ctor_helper(first);
            first = 0;
            last = 0;
            limit = 0;
        }
    }
};
struct Record {
    Buffer firstBuffer;
    char firstInline[0x58];
    Buffer secondBuffer;
    char recordData[0x138];
};
struct RecordVector {
    Record* first;
    Record* last;
    Record* limit;
    size_t localCount;
    Record local[1];
    void std_vector_Reallocate_MediaLink(size_t count);
    void std_vector_push_back_MediaLink(Record& record);
    void bnet_impl_FixedVector_CopyStaticToDynamic_MediaLink(size_t capacity);
};
void RecordVector::bnet_impl_FixedVector_CopyStaticToDynamic_MediaLink(size_t capacity) {
    if (static_cast<size_t>(limit - first) < capacity) {
        if (capacity > size_t(-1) / sizeof(Record))
            std::_Xlength_error("vector<T> too long");
        std_vector_Reallocate_MediaLink(capacity);
    }
    for (size_t i = 0; i < localCount; ++i)
        std_vector_push_back_MediaLink(local[i]);
    for (size_t i = 0; i < localCount; ++i)
        local[i].~Record();
}
}   // namespace ns_bnet_impl_FixedVector_CopyStaticToDynamic_MediaLink
