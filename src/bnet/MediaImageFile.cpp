// Functions of bnet/MediaImageFile in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <type_traits>
#include <stdint.h>
#include <utility>
#include <new>
#include <algorithm>

// @f4 0x1426227c0
namespace ns_bnet_MediaImageFile_dtor {
extern "C" __declspec(dllimport) void __stdcall bnet_impl_detail_ToValue_ctor_helper(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void bnet_MediaImageFile_dtor(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        bnet_impl_detail_ToValue_ctor_helper(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace ns_bnet_MediaImageFile_dtor

// @f4 0x1426a9840
namespace ns_bnet_MediaImageFile_ctor {
struct Arg1;
struct Object;

struct Arg1
{
	char pad00[0x150];
	unsigned int u150;
	char pad154[0x4];
	unsigned __int64 u158;
	unsigned int u160;
	char pad164[0x4];
	unsigned __int64 u168;
	unsigned __int64 u170;
};

struct Object
{
	char pad00[0x150];
	unsigned int u150;
	char pad154[0x4];
	unsigned __int64 u158;
	unsigned int u160;
	char pad164[0x4];
	unsigned __int64 u168;
	unsigned __int64 u170;
};

void bnet_impl_detail_FixedString_ctor_char_300();

Object* bnet_MediaImageFile_ctor(Object* apThis, Arg1* apArg1)
{
	bnet_impl_detail_FixedString_ctor_char_300();
	apThis->u150 = apArg1->u150;
	apThis->u158 = apArg1->u158;
	apThis->u160 = apArg1->u160;
	apThis->u168 = apArg1->u168;
	apThis->u170 = apArg1->u170;
	return apThis;
}
}   // namespace ns_bnet_MediaImageFile_ctor

// @f4 0x1426a98b0
namespace ns_bnet_MediaImageFile_ctor_2 {
void bnet_impl_detail_FixedString_Append_300_uint64(void* self, const char* str, size_t len);

namespace bnet {

struct CharVec {
    char* first;
    char* last;
    char* end;

    CharVec() : first(0), last(0), end(0) {}
    ~CharVec();
    void clear() { last = first; }
};

struct FixedString300 {
    CharVec vec;
    size_t length;
    char buffer[300];

    FixedString300(const FixedString300& other)
        : vec(), length(0) {
        buffer[0] = 0;
        vec.clear();
        const char* src = (other.vec.end == other.vec.first) ? other.buffer : other.vec.first;
        bnet_impl_detail_FixedString_Append_300_uint64(this, src, other.length);
    }
};

struct FixedStringEntry {
    FixedString300 str;
    uint32_t field150;
    uint64_t field158;
    uint32_t field160;
    uint64_t field168;
    uint64_t field170;

    // src: reasoned name 0x1426a98b0
    FixedStringEntry(const FixedStringEntry& other);
};

FixedStringEntry::FixedStringEntry(const FixedStringEntry& other)
    : str(other.str)
    , field150(other.field150)
    , field158(other.field158)
    , field160(other.field160)
    , field168(other.field168)
    , field170(other.field170) {}

}
}   // namespace ns_bnet_MediaImageFile_ctor_2

// @f4 0x1426ab910
namespace ns_bnet_MediaImageFile_operator_assign {
struct Move {
    char* begin; char* cur; char* p10; void* count; char buf[1];
    void Clear() { count = 0; buf[0] = 0; cur = begin; }
};

struct Tail
{
    Move text;            // 0x00
    char pad21[0x150 - sizeof(Move)];
    int a;                          // 0x150
    uint64_t b;                     // 0x158
    int c;                          // 0x160
    uint64_t d;                     // 0x168
    uint64_t e;                     // 0x170
};

void std_vector_char_bnet_impl_StdAllocator_char_operator_assign(Move* self, Move* other);
void bnet_impl_detail_FixedString_Append_300_uint64(Move* self, void* buf, void* count);

Tail* bnet_MediaImageFile_operator_assign(Tail* self, Tail* other)
{
    self->text.Clear();
    if (other->text.p10 - other->text.begin != 0)
    {
        std_vector_char_bnet_impl_StdAllocator_char_operator_assign(&self->text, &other->text);
        self->text.count = other->text.count;
    }
    else
    {
        bnet_impl_detail_FixedString_Append_300_uint64(&self->text, other->text.buf, other->text.count);
    }
    other->text.Clear();
    self->a = other->a;
    self->b = other->b;
    self->c = other->c;
    self->d = other->d;
    self->e = other->e;
    return self;
}
}   // namespace ns_bnet_MediaImageFile_operator_assign

// @f4 0x1426ab9c0
namespace ns_bnet_MediaImageFile_operator_assign_2 {
struct Str {
    char* begin; char* cur; char* p10; uint64_t count; char buf[1];
    char* Data() { return p10 == begin ? buf : begin; }
};

struct Tail
{
    Str text;             // 0x00
    char pad21[0x150 - sizeof(Str)];
    int a;                          // 0x150
    uint64_t b;                     // 0x158
    int c;                          // 0x160
    uint64_t d;                     // 0x168
    uint64_t e;                     // 0x170
};

void bnet_impl_detail_FixedString_Append_300_uint64(Str* self, char* data, uint64_t count);

Tail* bnet_MediaImageFile_operator_assign_2(Tail* self, Tail* other)
{
    self->text.count = 0;
    self->text.buf[0] = 0;
    self->text.cur = self->text.begin;
    bnet_impl_detail_FixedString_Append_300_uint64(&self->text, other->text.Data(), other->text.count);
    self->a = other->a;
    self->b = other->b;
    self->c = other->c;
    self->d = other->d;
    self->e = other->e;
    return self;
}
}   // namespace ns_bnet_MediaImageFile_operator_assign_2
