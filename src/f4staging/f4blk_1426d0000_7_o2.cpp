// src/f4staging/f4blk_1426d0000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdexcept>
#include <new>
#include <type_traits>
#include <utility>
#include <memory>
#include <stdint.h>
#include <vector>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x1426d7080
namespace f4m_1426d7080 {
namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char* message);
}
struct Element_1426d7080 {
    char data[0x4f0];
};
struct Vector_1426d7080 {
    Element_1426d7080* first;
    Element_1426d7080* last;
    Element_1426d7080* end;
};
size_t FUN_1426b1100(Vector_1426d7080* vector, size_t count);
void FUN_1426d6dc0(Vector_1426d7080* vector, size_t capacity);

// Makes room for count more 0x4f0-byte elements (growth from FUN_1426b1100, reallocation by FUN_1426d6dc0).
void FUN_1426d7080(Vector_1426d7080* vector, size_t count)
{
    if (static_cast<size_t>(vector->end - vector->last) < count) {
        size_t size = vector->last - vector->first;
        if (0x33D91D2A2067B2 - size < count) {
            std::_Xlength_error("vector<T> too long");
        }
        FUN_1426d6dc0(vector, FUN_1426b1100(vector, size + count));
    }
}
}   // namespace f4m_1426d7080

// @f4 0x1426d7120
namespace f4m_1426d7120 {
namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char* message);
}
struct Element_1426d7120 {
    char data[0x178];
};
struct Vector_1426d7120 {
    Element_1426d7120* first;
    Element_1426d7120* last;
    Element_1426d7120* end;
};
size_t FUN_1426b1160(Vector_1426d7120* vector, size_t count);
void FUN_1426d6ea0(Vector_1426d7120* vector, size_t capacity);

// Makes room for count more 0x178-byte elements (growth from FUN_1426b1160, reallocation by FUN_1426d6ea0).
void FUN_1426d7120(Vector_1426d7120* vector, size_t count)
{
    if (static_cast<size_t>(vector->end - vector->last) < count) {
        size_t size = vector->last - vector->first;
        if (0xAE4C415C9882B9 - size < count) {
            std::_Xlength_error("vector<T> too long");
        }
        FUN_1426d6ea0(vector, FUN_1426b1160(vector, size + count));
    }
}
}   // namespace f4m_1426d7120

// @f4 0x1426d71c0
namespace f4m_1426d71c0 {
// 448-byte vector element; its fields are not used here.
struct Record
{
    uint8_t bytes[0x1c0];
};

// std::vector<Record> storage (first, last, end of capacity).
struct RecordVector
{
    Record* first;
    Record* last;
    Record* end;

    size_t size() const { return last - first; }
    size_t max_size() const { return static_cast<size_t>(-1) / sizeof(Record); }
    size_t unused_capacity() const { return end - last; }

    size_t FUN_1426b11c0(size_t count);  // grow-to
    void FUN_1426d6fb0(size_t count);    // reallocate
    void FUN_1426d71c0(size_t count);
};

// Reserve: make room for count more elements, growing geometrically.
void RecordVector::FUN_1426d71c0(size_t count)
{
    if (unused_capacity() < count)
    {
        if (max_size() - size() < count)
            std::_Xlength_error("vector<T> too long");
        FUN_1426d6fb0(FUN_1426b11c0(size() + count));
    }
}
}   // namespace f4m_1426d71c0

// @f4 0x1426d7260
namespace f4m_1426d7260 {
void FUN_1426aca30(void* apThis);

void* FUN_1426d7260(void* apThis)
{
	FUN_1426aca30(apThis);
	return apThis;
}
}   // namespace f4m_1426d7260

// @f4 0x1426d7280
namespace f4m_1426d7280 {
// src: REASONED returns the last slot address using external storage or the buffer embedded in the object.
uintptr_t LastSlotAddressStride4F0(const uintptr_t* fields) {
    const uintptr_t offset = fields[3] * 0x4f0;
    const uintptr_t base = fields[0];
    if (base != fields[1]) {
        return offset - 0x4f0 + base;
    }
    return offset - 0x4d0 + reinterpret_cast<uintptr_t>(fields);
}
}   // namespace f4m_1426d7280

// @f4 0x1426d72b0
namespace f4m_1426d72b0 {
// src: REASONED returns the last slot address using external storage or the buffer embedded in the object.
uintptr_t LastSlotAddressStride178(const uintptr_t* fields) {
    const uintptr_t offset = fields[3] * 0x178;
    const uintptr_t base = fields[0];
    if (base != fields[1]) {
        return offset - 0x178 + base;
    }
    return offset - 0x158 + reinterpret_cast<uintptr_t>(fields);
}
}   // namespace f4m_1426d72b0

// @f4 0x1426d72e0
namespace f4m_1426d72e0 {
// src: REASONED returns the last slot address using external storage or the buffer embedded in the object.
uintptr_t LastSlotAddressStride1C0(const uintptr_t* fields) {
    const uintptr_t offset = fields[3] * 0x1c0;
    const uintptr_t base = fields[0];
    if (base != fields[1]) {
        return offset - 0x1c0 + base;
    }
    return offset - 0x1a0 + reinterpret_cast<uintptr_t>(fields);
}
}   // namespace f4m_1426d72e0

// @f4 0x1426d7310
namespace f4m_1426d7310 {
struct Entry_1426d7310 {
    char data[0x4f0];
};
struct Object_1426d7310 {
    Entry_1426d7310* begin;     // 00
    Entry_1426d7310* end;       // 08
    Entry_1426d7310* capacity;  // 10
};

// The capacity in entries, or 10 when the array is empty.
size_t FUN_1426d7310(Object_1426d7310* object)
{
    Entry_1426d7310* begin = object->begin;
    if (begin != object->end) {
        return object->capacity - begin;
    }
    return 10;
}
}   // namespace f4m_1426d7310

// @f4 0x1426d7350
namespace f4m_1426d7350 {
struct Entry_1426d7350 {
    char data[0x178];
};
struct Object_1426d7350 {
    Entry_1426d7350* begin;     // 00
    Entry_1426d7350* end;       // 08
    Entry_1426d7350* capacity;  // 10
};

// The capacity in entries, or 3 when the array is empty.
size_t FUN_1426d7350(Object_1426d7350* object)
{
    Entry_1426d7350* begin = object->begin;
    if (begin != object->end) {
        return object->capacity - begin;
    }
    return 3;
}
}   // namespace f4m_1426d7350

// @f4 0x1426d7390
namespace f4m_1426d7390 {
struct Entry_1426d7390 {
    char data[0x1c0];
};
struct Object_1426d7390 {
    Entry_1426d7390* begin;     // 00
    Entry_1426d7390* end;       // 08
    Entry_1426d7390* capacity;  // 10
};

// The capacity in entries, or 10 when the array is empty.
size_t FUN_1426d7390(Object_1426d7390* object)
{
    Entry_1426d7390* begin = object->begin;
    if (begin != object->end) {
        return object->capacity - begin;
    }
    return 10;
}
}   // namespace f4m_1426d7390

// @f4 0x1426d73d0
namespace f4m_1426d73d0 {
struct C {
    long long unk00;
    long long unk08;
    void* unk10;
};

void* FUN_1426d73d0(C* self)
{
    return self->unk10;
}
}   // namespace f4m_1426d73d0

// @f4 0x1426d73e0
namespace f4m_1426d73e0 {
struct Entry_1426d73e0 {
    char data[0x48];
};
struct Object_1426d73e0 {
    char pad00[8];
    size_t index;             // 08
    Entry_1426d73e0* entries; // 10
};

// The entry at the object's index.
Entry_1426d73e0* FUN_1426d73e0(Object_1426d73e0* object)
{
    return &object->entries[object->index];
}
}   // namespace f4m_1426d73e0

// @f4 0x1426d7400
namespace f4m_1426d7400 {
// Returns the record's leading word.
void* FUN_1426d7400(void** record)
{
    return *record;
}
}   // namespace f4m_1426d7400

// @f4 0x1426d7410
namespace f4m_1426d7410 {
void* FUN_1426d7410(void** slot)
{
    return *slot;
}
}   // namespace f4m_1426d7410

// @f4 0x1426d7420
namespace f4m_1426d7420 {
void* FUN_1426d7420(void** slot)
{
    return *slot;
}
}   // namespace f4m_1426d7420

// @f4 0x1426d7430
namespace f4m_1426d7430 {
struct Element_FUN_1426a1c90
{
    Element_FUN_1426a1c90(const Element_FUN_1426a1c90& o) throw();
    char data[0x4f0];
};

struct DynArray_1426d69c0
{
    void MigrateToDynamic(uint64_t count) throw();

    Element_FUN_1426a1c90* first;       // 0x00
    Element_FUN_1426a1c90* last;        // 0x08
    uint64_t pad10;
    uint64_t count;                     // 0x18
    Element_FUN_1426a1c90 inlineData[10];   // 0x20

    void FUN_1426d7430(const Element_FUN_1426a1c90* element);
};

void FUN_1426d7680(DynArray_1426d69c0* self, const Element_FUN_1426a1c90* element) throw();

void DynArray_1426d69c0::FUN_1426d7430(const Element_FUN_1426a1c90* element)
{
    if (first != last)
    {
        FUN_1426d7680(this, element);
        count = last - first;
        return;
    }
    uint64_t needed = count + 1;
    if (needed > 10)
    {
        MigrateToDynamic(needed);
        FUN_1426d7680(this, element);
        count = last - first;
    }
    else
    {
        Element_FUN_1426a1c90* p = &inlineData[needed - 1];
        p->Element_FUN_1426a1c90::Element_FUN_1426a1c90(*element);
        ++count;
    }
}
}   // namespace f4m_1426d7430

// @f4 0x1426d74e0
namespace f4m_1426d74e0 {
struct Item_1426d77a0;
void FUN_1426a9840(Item_1426d77a0* slot, const Item_1426d77a0& item);

struct Item_1426d77a0
{
    uint8_t data[0x178];
    __forceinline Item_1426d77a0(const Item_1426d77a0& other)
    {
        FUN_1426a9840(this, other);
    }
};

struct Vec_1426d77a0
{
    uint8_t* begin;
    uint8_t* end;
    uint64_t unk10;
    uint64_t count;
};

void FUN_1426d77a0(Vec_1426d77a0* vec, const Item_1426d77a0& item);
void FUN_1426d6a70(Vec_1426d77a0* vec, uint64_t newCount);

// src: PDB 1.10.155 bnet::_impl::FixedVector<bnet::MediaImageFile,3,1,bnet::_impl::StdAllocator<bnet::MediaImageFile> >::push_back
void FUN_1426d74e0(Vec_1426d77a0* vec, const Item_1426d77a0& item)
{
    uint64_t next = static_cast<uint64_t>(-2);

    if (vec->begin != vec->end)
    {
        FUN_1426d77a0(vec, item);
        next = static_cast<uint64_t>((vec->end - vec->begin) / 0x178);
    }
    else
    {
        uint64_t newCount = vec->count + 1;
        if (newCount > 3)
        {
            FUN_1426d6a70(vec, newCount);
            FUN_1426d77a0(vec, item);
            next = static_cast<uint64_t>((vec->end - vec->begin) / 0x178);
        }
        else
        {
            Item_1426d77a0* slot = reinterpret_cast<Item_1426d77a0*>(
                reinterpret_cast<uint8_t*>(vec) - 0x158 + newCount * 0x178);
            ::new (static_cast<void*>(slot)) Item_1426d77a0(item);
            ++vec->count;
            return;
        }
    }

    vec->count = next;
}
}   // namespace f4m_1426d74e0

// @f4 0x1426d75a0
namespace f4m_1426d75a0 {
struct FixedString_1426a9130 {
    char* first;
    char* last;
    char* limit;
    size_t length;
    char local[72];
    FixedString_1426a9130(FixedString_1426a9130&& other);
    ~FixedString_1426a9130();
};
struct FixedString_1426a8e00 {
    char* first;
    char* last;
    char* limit;
    size_t length;
    char local[304];
    FixedString_1426a8e00(FixedString_1426a8e00&& other);
};
struct TextValue {
    FixedString_1426a8e00 data;
    TextValue(TextValue&& other) : data(std::move(other.data)) {}
};
struct TextEntry {
    FixedString_1426a9130 key;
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
    void FUN_1426d7870(Element&& item);
    Element* first;
    Element* last;
    Element* limit;
};
class InlineTextEntries {
public:
    void FUN_1426d6b50(size_t capacity);
    void FUN_1426d75a0(Element&& item);
private:
    DynamicVector dynamic;
    size_t count;
    std::aligned_storage<sizeof(Element), __alignof(Element)>::type slots[10];
};
// src: the dynamic-vector append and element constructor bound by this packet's symbol map.
void InlineTextEntries::FUN_1426d75a0(Element&& item)
{
    if (dynamic.first != dynamic.last) {
        dynamic.FUN_1426d7870(std::move(item));
        count = dynamic.last - dynamic.first;
    } else {
        size_t required = count + 1;
        if (required > 10) {
            FUN_1426d6b50(required);
            dynamic.FUN_1426d7870(std::move(item));
            count = dynamic.last - dynamic.first;
        } else {
            ConstructAt(reinterpret_cast<Element*>(&slots[required - 1]), std::move(item));
            ++count;
        }
    }
}
}   // namespace f4m_1426d75a0

// @f4 0x1426d7680
namespace f4m_1426d7680 {
struct FixedString_1426a9130 {
    char* first;
    char* last;
    char* limit;
    size_t length;
    char local[72];
    FixedString_1426a9130(FixedString_1426a9130&& source);
    void FUN_142621f70();
    ~FixedString_1426a9130() { FUN_142621f70(); }
};
struct ContainerStorage {
    void* first;
    void* last;
    void* limit;
    size_t count;
    unsigned char local[0x488 - 32];
    ContainerStorage() : first(nullptr), last(nullptr), limit(nullptr) {}
    void FUN_142622560();
    ~ContainerStorage() { FUN_142622560(); }
};
struct ElementContainer : ContainerStorage {
    void FUN_1426aae80(ElementContainer& source);
    // Zero count after ContainerStorage finishes constructing so it sits inside the base-constructed EH state.
    ElementContainer(ElementContainer&& source) { count = 0; FUN_1426aae80(source); }
};
struct Record {
    FixedString_1426a9130 name;
    ElementContainer elements;
    Record(Record&& source) : name(std::move(source.name)), elements(std::move(source.elements)) {}
};
static_assert(sizeof(Record) == 0x4f0, "record stride");
class ElementRecordVector {
public:
    Record* first;
    Record* last;
    Record* limit;

    void FUN_1426d7080(size_t extra);
    void push_back(Record&& entry);
};

// src: vector storage, reserve call, alias handling and placement construction verified against the target.
void ElementRecordVector::push_back(Record&& entry)
{
    std::allocator<Record> allocator;
    if (&entry < last && first <= &entry) {
        size_t index = &entry - first;
        if (last == limit)
            FUN_1426d7080(1);
        std::allocator_traits<std::allocator<Record> >::construct(allocator, last, std::move(first[index]));
    } else {
        if (last == limit)
            FUN_1426d7080(1);
        std::allocator_traits<std::allocator<Record> >::construct(allocator, last, std::move(entry));
    }
    ++last;
}
}   // namespace f4m_1426d7680

// @f4 0x1426d77a0
namespace f4m_1426d77a0 {
// src: PDB 1.10.155

struct Item_1426d77a0;
void FUN_1426a9840(Item_1426d77a0* dst, const Item_1426d77a0* src);
void FUN_1426d7120(void* self, size_t count);

struct Item_1426d77a0 {
    uint8_t unk00[0x178];
    Item_1426d77a0(const Item_1426d77a0& o) { FUN_1426a9840(this, &o); }
};

struct Vec_1426d77a0 {
    Item_1426d77a0* _Myfirst;
    Item_1426d77a0* _Mylast;
    Item_1426d77a0* _Myend;

    void construct(Item_1426d77a0* _Ptr, const Item_1426d77a0& _Val) {
        void* _Vptr = _Ptr;
        ::new (_Vptr) Item_1426d77a0(_Val);
    }
    void push_back(const Item_1426d77a0& _Val);
};

void Vec_1426d77a0::push_back(const Item_1426d77a0& _Val)
{
    if (&_Val < _Mylast && _Myfirst <= &_Val) {
        size_t _Idx = &_Val - _Myfirst;
        if (_Mylast == _Myend) {
            FUN_1426d7120(this, 1);
        }
        const Item_1426d77a0& _Ref = _Myfirst[_Idx];
        construct(_Mylast, _Ref);
    } else {
        if (_Mylast == _Myend) {
            FUN_1426d7120(this, 1);
        }
        construct(_Mylast, _Val);
    }
    ++_Mylast;
}
}   // namespace f4m_1426d77a0

// @f4 0x1426d7870
namespace f4m_1426d7870 {
// The two string sizes follow from the field offsets and the vector stride.
// Their move constructor names are bound in the shared symbol map.
struct FixedString_1426a9130 {
    char* first;
    char* last;
    char* limit;
    size_t length;
    char local[72];
    FixedString_1426a9130(FixedString_1426a9130&& other);
    ~FixedString_1426a9130();
};
struct FixedString_1426a8e00 {
    char* first;
    char* last;
    char* limit;
    size_t length;
    char local[304];
    FixedString_1426a8e00(FixedString_1426a8e00&& other);
};
struct TextValue {
    FixedString_1426a8e00 data;
    TextValue(TextValue&& other) : data(std::move(other.data)) {}
};
struct TextEntry {
    FixedString_1426a9130 key;
    unsigned int value;
    TextValue text;

    TextEntry(TextEntry&& other)
        : key(std::move(other.key)), value(other.value), text(std::move(other.text)) {}
};
static_assert(sizeof(TextEntry) == 448, "text entry stride");

class TextEntryVector {
public:
    TextEntry* first;
    TextEntry* last;
    TextEntry* limit;

    void FUN_1426d71c0(size_t extra);
    void push_back(TextEntry&& entry);
};

// src: vector storage, reserve call, alias handling and placement construction verified against the target.
void TextEntryVector::push_back(TextEntry&& entry)
{
    std::allocator<TextEntry> allocator;
    if (&entry < last && first <= &entry) {
        size_t index = &entry - first;
        if (last == limit)
            FUN_1426d71c0(1);
        std::allocator_traits<std::allocator<TextEntry> >::construct(allocator, last, std::move(first[index]));
    } else {
        if (last == limit)
            FUN_1426d71c0(1);
        std::allocator_traits<std::allocator<TextEntry> >::construct(allocator, last, std::move(entry));
    }
    ++last;
}
}   // namespace f4m_1426d7870

// @f4 0x1426d7980
namespace f4m_1426d7980 {
struct _1426d7980_Item {
    uint8_t data[0x4f0];
};

extern "C" void __fastcall FUN_1426d6dc0(void* v, size_t n);


struct _1426d7980_Vec {
    _1426d7980_Item* first;
    _1426d7980_Item* last;
    _1426d7980_Item* end;

    // src: reasoned name
    void Reserve_1426d7980(size_t n);
};


// Reserves capacity for at least n elements if below current capacity.
void _1426d7980_Vec::Reserve_1426d7980(size_t n) {
    if (static_cast<size_t>(end - first) < n) {
        if (n > 0x33d91d2a2067b2ull) {
            std::_Xlength_error("vector<T> too long");
        }
        FUN_1426d6dc0(this, n);
    }
}
}   // namespace f4m_1426d7980

// @f4 0x1426d79e0
namespace f4m_1426d79e0 {
struct VectorElement
{
    uint8_t serializedState[376];
};

struct ElementVector
{
    VectorElement* begin;
    VectorElement* end;
    VectorElement* capacityEnd;
};

void FUN_1426d6ea0(ElementVector* vector, size_t capacity);

void FUN_1426d79e0(ElementVector* vector, size_t capacity)
{
    if (static_cast<size_t>(vector->capacityEnd - vector->begin) < capacity)
    {
        if (capacity > static_cast<size_t>(-1) / sizeof(VectorElement))
            std::_Xlength_error("vector<T> too long");
        return FUN_1426d6ea0(vector, capacity);
    }
}
}   // namespace f4m_1426d79e0

// @f4 0x1426d7a40
namespace f4m_1426d7a40 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls1426d7a40 {
public:
    char* f00;          // +0x00
    char* f08;          // +0x08
    char* f10;          // +0x10
};

namespace std {
    __declspec(dllimport) __declspec(noreturn) void _Xlength_error(const char*);
}

extern void FUN_1426d6fb0(void*, uint64_t);

void FUN_1426d7a40(Cls1426d7a40* self, uint64_t p2)
{
    int64_t span = self->f10 - self->f00;
    int64_t count = span / 448;
    if ((uint64_t)count >= p2) {
        return;
    }
    if (p2 > 0x92492492492492ULL) {
        std::_Xlength_error("vector<T> too long");
    }
    FUN_1426d6fb0(self, p2);
}
}   // namespace f4m_1426d7a40

// @f4 0x1426d7aa0
namespace f4m_1426d7aa0 {
// An optional StringRecord: assign over the held value, or copy-construct one in place and mark it set.
// src: reasoned name (Optional_1426d7aa0::assign); StringRecord_142611f30's copy constructor is from the shared map.

struct StringRecord_142611f30 {
    char data[0xd8];
    StringRecord_142611f30(const StringRecord_142611f30& other);
    ~StringRecord_142611f30();
};

void FUN_1426908b0(StringRecord_142611f30* self, const StringRecord_142611f30& other);

inline void construct(StringRecord_142611f30* where, const StringRecord_142611f30& value)
{
    ::new ((void*)where) StringRecord_142611f30(value);
}

struct Optional_1426d7aa0 {
    StringRecord_142611f30 value;
    bool set;
    Optional_1426d7aa0& assign(const StringRecord_142611f30& other);
};

Optional_1426d7aa0& Optional_1426d7aa0::assign(const StringRecord_142611f30& other)
{
    if (set) {
        FUN_1426908b0(&value, other);
    } else {
        construct(&value, other);
        set = true;
    }
    return *this;
}
}   // namespace f4m_1426d7aa0

// @f4 0x1426d7af0
namespace f4m_1426d7af0 {
// An optional StringRecord: assign over the held value, or copy-construct one in place and mark it set.
// src: reasoned name (Optional_1426d7af0::assign; the same code as 1426d7aa0); StringRecord_142611f30's copy constructor is from the shared map.

struct StringRecord_142611f30 {
    char data[0xd8];
    StringRecord_142611f30(const StringRecord_142611f30& other);
    ~StringRecord_142611f30();
};

void FUN_1426908b0(StringRecord_142611f30* self, const StringRecord_142611f30& other);

inline void construct(StringRecord_142611f30* where, const StringRecord_142611f30& value)
{
    ::new ((void*)where) StringRecord_142611f30(value);
}

struct Optional_1426d7af0 {
    StringRecord_142611f30 value;
    bool set;
    Optional_1426d7af0& assign(const StringRecord_142611f30& other);
};

Optional_1426d7af0& Optional_1426d7af0::assign(const StringRecord_142611f30& other)
{
    if (set) {
        FUN_1426908b0(&value, other);
    } else {
        construct(&value, other);
        set = true;
    }
    return *this;
}
}   // namespace f4m_1426d7af0

// @f4 0x1426d7b60
namespace f4m_1426d7b60 {
int32_t FUN_14269fb10(void* table, void* key, void** found); // 0 when found

// src: reasoned (a lookup context: the table and two out values)
struct Lookup_1426d7b60
{
    bool FUN_1426d7b60(void* key, void (*visit)(void* found, void* argument, void** a, void* b), void* argument);

    uint64_t unk00;
    void*    table;  // 0x08
    void**   result; // 0x10
    void*    extra;  // 0x18
};

// Finds the key and runs the visitor on it; true when the visitor left the result empty.
bool Lookup_1426d7b60::FUN_1426d7b60(void* key, void (*visit)(void* found, void* argument, void** a, void* b), void* argument)
{
    void* found;
    if (FUN_14269fb10(table, key, &found) == 0)
    {
        visit(found, argument, result, extra);
        return *result ? false : true;
    }
    return false;
}
}   // namespace f4m_1426d7b60

// @f4 0x1426d7bd0
namespace f4m_1426d7bd0 {
// FUN_1426d7bd0: reads one named member of a JSON object through a reader function. When the member is found it is
// handed to the reader (a null member is skipped when asked) and the read succeeds unless an error was recorded;
// when it is missing and not optional, a "not found" message is reported and the error set. The reader context, the
// JSON value and the error are private stand-ins in own words.

struct JsonObject;
struct MessageSink;

struct JsonValue
{
    int32_t type;
};

typedef void (*ReadFunction)(JsonValue* value, void* out, uint64_t* error, MessageSink* messages);

int FUN_14269fb10(JsonObject* object, const char* key, JsonValue** value);   // finds a member by name
void FUN_142694bc0(MessageSink* messages, const char* format, ...);         // reports a formatted message

struct JsonReader
{
    bool FUN_1426d7bd0(const char* key, ReadFunction read, void* out, bool optional, bool skipNull);

    const char* name;
    JsonObject* object;
    uint64_t* error;
    MessageSink* messages;
};

bool JsonReader::FUN_1426d7bd0(const char* key, ReadFunction read, void* out, bool optional, bool skipNull)
{
    JsonValue* value;
    if (FUN_14269fb10(object, key, &value) == 0)
    {
        if (skipNull && value->type == 6)
            return false;
        read(value, out, error, messages);
        return *error == 0;
    }
    if (!optional)
    {
        FUN_142694bc0(messages, "%s: \"%s\" not found in JSON", name, key);
        *error = 0x2000000000005;
    }
    return false;
}
}   // namespace f4m_1426d7bd0

// @f4 0x1426d7c80
namespace f4m_1426d7c80 {
// FUN_1426d7c80: reads field a_key from a JSON object into a_out. When the field is missing,
// logs "<reader>: "<key>" not found in JSON" and records error 0x2000000000005.

struct JsonValue
{
    void* type;
    void* data;
};

struct JsonObject;
struct JsonLog;

int FUN_1426a0030(JsonObject* a_object, const char* a_key, JsonValue* a_value);
void FUN_1426d7da0(JsonValue* a_value, void* a_out);
void FUN_142694bc0(JsonLog* a_log, const char* a_format, ...);

struct JsonFieldReader
{
    bool FUN_1426d7c80(const char* a_key, void* a_out);

    const char* name;
    JsonObject* object;
    uint64_t* error;
    JsonLog* log;
};

bool JsonFieldReader::FUN_1426d7c80(const char* a_key, void* a_out)
{
    JsonValue value;
    value.type = 0;
    value.data = 0;
    if (FUN_1426a0030(object, a_key, &value) == 0) {
        FUN_1426d7da0(&value, a_out);
        return true;
    }
    FUN_142694bc0(log, "%s: \"%s\" not found in JSON", name, a_key);
    *error = 0x2000000000005ULL;
    return false;
}
}   // namespace f4m_1426d7c80

// @f4 0x1426d7d10
namespace f4m_1426d7d10 {
struct JsonObject;
struct JsonReaderLog;
struct JsonValue
{
    void* data;
    void* owner;
};
struct JsonReadError
{
    static const uint64_t MissingKey = 0x0002000000000005ULL;
    uint64_t code;
};
struct JsonReader
{
    const char* context;
    JsonObject* object;
    JsonReadError* error;
    JsonReaderLog* log;
};

int FUN_1426a0030(JsonObject* object, const char* key, JsonValue* value);
void FUN_1426d7e50(JsonValue* value, void* destination);
void FUN_142694bc0(JsonReaderLog* log, const char* format, ...);

bool FUN_1426d7d10(JsonReader* reader, const char* key, void* destination)
{
    JsonValue value = { 0, 0 };
    if (!FUN_1426a0030(reader->object, key, &value))
    {
        FUN_1426d7e50(&value, destination);
        return true;
    }

    FUN_142694bc0(reader->log, "%s: \"%s\" not found in JSON", reader->context, key);
    reader->error->code = JsonReadError::MissingKey;
    return false;
}
}   // namespace f4m_1426d7d10

// @f4 0x1426d7da0
namespace f4m_1426d7da0 {
struct TextSpan {
    char* data;
    size_t size;
};

char FUN_14260e980(char value);
void FUN_1426123e0(void* output, const char* bytes, unsigned int count);
size_t FUN_1426d7f00(char* position, unsigned int length, void* output);

// Walks a character span, handling backslash escape sequences into an output buffer.
void FUN_1426d7da0(TextSpan* text, void* output)
{
    bool escaped = false;
    char* current = text->data;
    char* end = current + text->size;
    for (; current != end; ++current) {
        char value;
        if (escaped) {
            if (*current == 'u') {
                current = current - 2 + FUN_1426d7f00(current - 1, 6, output);
                escaped = false;
                continue;
            }
            escaped = false;
            value = FUN_14260e980(*current);
        } else {
            if (*current == '\\') {
                escaped = true;
                continue;
            }
            value = *current;
        }
        FUN_1426123e0(output, &value, 1);
    }
}
}   // namespace f4m_1426d7da0

// @f4 0x1426d7e50
namespace f4m_1426d7e50 {
struct TextSpan {
    char* data;
    size_t size;
};

char FUN_14260e980(char value);
void FUN_142691140(void* output, const char* bytes, unsigned int count);
size_t FUN_1426d8080(char* position, unsigned int length, void* output);

// Walks a character span, handling backslash escape sequences into an output buffer.
void FUN_1426d7e50(TextSpan* text, void* output)
{
    bool escaped = false;
    char* current = text->data;
    char* end = current + text->size;
    for (; current != end; ++current) {
        char value;
        if (escaped) {
            if (*current == 'u') {
                current = current - 2 + FUN_1426d8080(current - 1, 6, output);
                escaped = false;
                continue;
            }
            escaped = false;
            value = FUN_14260e980(*current);
        } else {
            if (*current == '\\') {
                escaped = true;
                continue;
            }
            value = *current;
        }
        FUN_142691140(output, &value, 1);
    }
}
}   // namespace f4m_1426d7e50

// @f4 0x1426d7f00
namespace f4m_1426d7f00 {
// bnet::_impl::StringUtil::UTF16toUTF8<bnet::_impl::FixedString<128,1,1,StdAllocator<char> > >
// src: PDB 1.10.155 0x1426d7f00

struct FixedString128;

// bnet::_impl::StringUtil::ConvertUTF16toUTF8Code  // src: PDB 1.10.155 0x14259b7f0
extern "C" unsigned short FUN_14259b7f0(const char* pHex);
// bnet::_impl::_detail::FixedString<char,128,1,1,StdAllocator<char> >::Append
// src: PC_PDB_2019 0x142594e60
extern "C" void FUN_1426123e0(FixedString128* str, const char* pSrc, size_t count);

extern "C" size_t FUN_1426d7f00(const char* const pSrc, size_t length, FixedString128* out)
{
    const char* const pEnd = pSrc + length;

    for (const char* p = pSrc; p != pEnd; ++p) {
        if (p[0] == '\\' && (size_t)(pEnd - p) >= 6 && p[1] == 'u') {
            const char* const pHex = p + 2;
            const unsigned short usCode = FUN_14259b7f0(pHex);

            if (usCode < 0x0080) {
                char buffer[2];
                buffer[0] = (char)usCode;
                buffer[1] = 0;
                FUN_1426123e0(out, buffer, 1);
            } else if (usCode < 0x0800) {
                char buffer[3];
                buffer[0] = (char)(0xC0 | (usCode >> 6));
                buffer[1] = (char)(0x80 | (usCode & 0x3F));
                buffer[2] = 0;
                FUN_1426123e0(out, buffer, 2);
            } else if (usCode < 0xD800 || usCode >= 0xE000) {
                char buffer[4];
                buffer[0] = (char)(0xE0 | (usCode >> 12));
                buffer[1] = (char)(0x80 | ((usCode >> 6) & 0x3F));
                buffer[2] = (char)(0x80 | (usCode & 0x3F));
                buffer[3] = 0;
                FUN_1426123e0(out, buffer, 3);
            }

            p = pHex + 3;
        } else {
            FUN_1426123e0(out, p, 1);
        }
    }

    return (size_t)(pEnd - pSrc);
}
}   // namespace f4m_1426d7f00
