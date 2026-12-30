// Functions of bnet/VCCS/Price in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <type_traits>
#include <stdint.h>
#include <string.h>
#include <new>
#include <vector>
#include <utility>

// @f4 0x142622850
// Destructor of a bnet object: resets an optional member (0x630, engaged flag at 0x708), destroys the member at
// 0x118 (bnet_impl_FixedVector_dtor_AssociatedMedia) and frees the buffer at 0x20 with the bnet free.
extern void (*bnet_impl_detail_ToValue_ctor_helper_address)(void* p); // bnet free

struct Buffer
{
    void* first;
    void* last;
    void* end;
    ~Buffer()
    {
        if (first)
        {
            bnet_impl_detail_ToValue_ctor_helper_address(first);
            first = 0;
            last = 0;
            end = 0;
        }
    }
};

struct Member118
{
    ~Member118() { bnet_impl_FixedVector_dtor_AssociatedMedia(this); }
    static void bnet_impl_FixedVector_dtor_AssociatedMedia(Member118* self); // destructor body
    char data[0x518];
};

struct Value630
{
    static void bnet_VCCS_Currency_Info_dtor(Value630* self) throw(); // destructor body
    char data[0xd8];
};

struct Optional630
{
    ~Optional630()
    {
        if (engaged)
        {
            Value630::bnet_VCCS_Currency_Info_dtor(&value);
            engaged = false;
        }
    }
    Value630 value;
    bool engaged; // 0x708
};

struct Object
{
    __forceinline ~Object() {}
    char pad[0x20];
    Buffer buffer;          // 0x20
    char pad38[0xe0];
    Member118 member;       // 0x118
    Optional630 optional;   // 0x630
};

void bnet_VCCS_Price_dtor(Object* p)
{
    p->~Object();
}

// @f4 0x14268f600
namespace ns_bnet_VCCS_Price_ctor {
// src: reasoned name from the inline character buffer and its allocation state
// The heap block of a string, freed when copying the text fails.
struct StringAllocation
{
    StringAllocation() : begin(nullptr), end(nullptr), capacityEnd(nullptr) {}
    ~StringAllocation();

    char* begin;
    char* end;
    char* capacityEnd;
};

// src: reasoned name from the inline character buffer
class InlineString
{
public:
    InlineString(const InlineString& source);
    ~InlineString();

private:
    const char* Data() const
    {
        return block.capacityEnd == block.begin ? inlineText : block.begin;
    }

    StringAllocation block;
    size_t length;
    char inlineText[200];
};

void bnet_impl_detail_FixedString_Append_200_uint64(InlineString* destination, const char* text, size_t length);

inline InlineString::InlineString(const InlineString& source)
    : length(0)
{
    inlineText[0] = 0;
    block.end = block.begin;
    bnet_impl_detail_FixedString_Append_200_uint64(this, source.Data(), source.length);
}

// src: reasoned name from the inline storage and allocation state
struct RecordAllocation
{
    RecordAllocation() : begin(nullptr), end(nullptr), capacityEnd(nullptr) {}
    ~RecordAllocation();

    void* begin;
    void* end;
    void* capacityEnd;
};

// src: reasoned name from the array's inline storage
class InlineRecordArray
{
public:
    InlineRecordArray(const InlineRecordArray& source);
    ~InlineRecordArray();

private:
    RecordAllocation block;
    size_t count;
    std::aligned_storage<0x4f8, 8>::type inlineRecords;
};

void bnet_impl_FixedVector_operator_assign_AssociatedMedia(InlineRecordArray* destination, const InlineRecordArray* source);

inline InlineRecordArray::InlineRecordArray(const InlineRecordArray& source)
    : count(0)
{
    bnet_impl_FixedVector_operator_assign_AssociatedMedia(this, &source);
}

// src: reasoned name from the string record copy constructor
struct StringRecord
{
    StringRecord(const StringRecord& source);
    ~StringRecord();

    std::aligned_storage<0xd8, 8>::type contents;
};

// src: reasoned name from the engagement flag and in-place string record
class OptionalStringRecord
{
public:
    OptionalStringRecord(const OptionalStringRecord& source);

private:
    struct Storage
    {
        void Construct(const Storage& source)
        {
            new (&record) StringRecord(
                reinterpret_cast<const StringRecord&>(source.record));
        }

        std::aligned_storage<sizeof(StringRecord), 8>::type record;
    } storage;
    bool engaged;
};

inline OptionalStringRecord::OptionalStringRecord(const OptionalStringRecord& source)
    : engaged(source.engaged)
{
    if (source.engaged) {
        storage.Construct(source.storage);
    }
}

// src: reasoned name from the copied scalar fields and owned records
class RequestRecord
{
public:
    RequestRecord(const RequestRecord& source);

private:
    uint32_t kind;
    uint64_t identifier;
    uint64_t revision;
    bool active;
    InlineString text;
    uint64_t rangeStart;
    uint64_t rangeEnd;
    InlineRecordArray records;
    OptionalStringRecord details;
};

RequestRecord::RequestRecord(const RequestRecord& source)
    : kind(source.kind),
      identifier(source.identifier),
      revision(source.revision),
      active(source.active),
      text(source.text),
      rangeStart(source.rangeStart),
      rangeEnd(source.rangeEnd),
      records(source.records),
      details(source.details)
{
}
}   // namespace ns_bnet_VCCS_Price_ctor

// @f4 0x142690aa0
namespace ns_bnet_VCCS_Price_operator_assign {
struct BNetString;
struct SubPayload;
struct StringRecord;

void bnet_impl_detail_FixedString_Append_200_uint64(BNetString* self, const char* str, size_t len);
void bnet_impl_FixedVector_operator_assign_AssociatedMedia(SubPayload* self, const SubPayload* rhs);
void bnet_VCCS_Currency_Info_operator_assign(StringRecord* self, const StringRecord* rhs);
void bnet_VCCS_Currency_Info_dtor(StringRecord* self);

struct BNetString {
    char* pHeapBegin;
    char* pHeapEnd;
    char* pHeapCap;
    size_t uiLength;
    char szInline[0xc8];

    const char* Data() const {
        return (pHeapCap == pHeapBegin) ? szInline : pHeapBegin;
    }

    void Assign(const BNetString& rhs) {
        uiLength = 0;
        szInline[0] = '\0';
        pHeapEnd = pHeapBegin;
        bnet_impl_detail_FixedString_Append_200_uint64(this, rhs.Data(), rhs.uiLength);
    }
};

struct SubPayload {
    uint8_t storage[0x518];

    void Assign(const SubPayload& rhs) {
        bnet_impl_FixedVector_operator_assign_AssociatedMedia(this, &rhs);
    }
};

struct StringRecord {
    uint8_t storage[0xd8];

    StringRecord(const StringRecord& rhs);
};

struct OptionalRecord {
    uint8_t storage[0xd8];
    bool hasValue;

    void* GetStorage() { return storage; }
    OptionalRecord& operator=(const OptionalRecord& rhs) {
        if (hasValue) {
            if (rhs.hasValue) {
                bnet_VCCS_Currency_Info_operator_assign(
                    reinterpret_cast<StringRecord*>(storage),
                    reinterpret_cast<const StringRecord*>(rhs.storage));
            } else {
                bnet_VCCS_Currency_Info_dtor(reinterpret_cast<StringRecord*>(storage));
                hasValue = false;
            }
        } else if (rhs.hasValue) {
            new (GetStorage()) StringRecord(*reinterpret_cast<const StringRecord*>(rhs.storage));
            hasValue = true;
        }
        return *this;
    }
};

struct UgcRecord {
    uint32_t field00;
    uint32_t pad04;
    uint64_t field08;
    uint64_t field10;
    uint8_t field18;
    uint8_t pad19[7];
    BNetString name;
    uint64_t field108;
    uint64_t field110;
    SubPayload payload;
    OptionalRecord optionalRecord;

    UgcRecord& bnet_VCCS_Price_operator_assign(const UgcRecord& rhs);
};

UgcRecord& UgcRecord::bnet_VCCS_Price_operator_assign(const UgcRecord& rhs) {
    field00 = rhs.field00;
    field08 = rhs.field08;
    field10 = rhs.field10;
    field18 = rhs.field18;
    name.Assign(rhs.name);
    field108 = rhs.field108;
    field110 = rhs.field110;
    payload.Assign(rhs.payload);
    optionalRecord = rhs.optionalRecord;
    return *this;
}
}   // namespace ns_bnet_VCCS_Price_operator_assign

// @f4 0x1426a99b0
// The large object being cleared.  src: reasoned name
struct LargeObject
{
    uint32_t m_uField00;    // 0x000
    uint8_t m_auGap04[4];
    void* m_pField08;       // 0x008
    void* m_pField10;       // 0x010
    uint8_t m_bField18;     // 0x018
    uint8_t m_auGap19[7];
    void* m_pField20;       // 0x020
    void* m_pField28;       // 0x028
    void* m_pField30;       // 0x030
    void* m_pField38;       // 0x038
    uint8_t m_bField40;     // 0x040
    uint8_t m_auGap41[0xc7];
    void* m_pField108;      // 0x108
    void* m_pField110;      // 0x110
    void* m_pField118;      // 0x118
    void* m_pField120;      // 0x120
    void* m_pField128;      // 0x128
    void* m_pField130;      // 0x130
    uint8_t m_auGap138[0x5d0];
    volatile uint8_t m_bField708;  // 0x708
};

// src: reasoned name — clears every member of the object.
LargeObject* bnet_VCCS_Price_ctor_2(LargeObject* self)
{
    self->m_uField00 = 0;
    self->m_pField08 = NULL;
    self->m_pField10 = NULL;
    self->m_bField18 = 0;
    void** pair = &self->m_pField20;
    pair[0] = NULL;
    pair[1] = NULL;
    self->m_pField30 = NULL;
    self->m_pField38 = NULL;
    self->m_bField40 = 0;
    void* const& head = self->m_pField20;
    void*& tail = self->m_pField28;
    tail = head;
    self->m_pField108 = NULL;
    self->m_pField110 = NULL;
    self->m_pField118 = NULL;
    self->m_pField120 = NULL;
    self->m_pField128 = NULL;
    self->m_pField130 = NULL;
    self->m_bField708 = 0;
    return self;
}
