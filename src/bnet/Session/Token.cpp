// Functions of bnet/Session/Token in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <string.h>
#include <vector>
#include <cstdint>
#include <atomic>
#include <stdarg.h>
#include <cstdarg>
#include <new>

// @f4 0x1425df600
namespace ns_bnet_Session_Token_dtor {
extern "C" __declspec(dllimport) void __stdcall bnet_impl_detail_ToValue_ctor_helper(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void bnet_Session_Token_dtor(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        bnet_impl_detail_ToValue_ctor_helper(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace ns_bnet_Session_Token_dtor

// @f4 0x1425df9a0
struct StandInStruct {
    void* field0;
    uint8_t pad8[0x8];
    void* field10;
    uint8_t pad18[0x8];
    void* field20;
};

void* bnet_Session_Token_GetSessionId(StandInStruct* obj)
{
    void* rax = obj->field0;
    if (obj->field10 != rax) {
        return rax;
    }
    return &obj->field20;
}

// @f4 0x1425dfad0
namespace ns_bnet_Session_Token_IsSet {
// bnet_Session_Token_IsSet: whether the 64-bit count at +0x18 is above zero.
// src: reasoned (name unknown)
struct Object {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t count;  // 18

    bool bnet_Session_Token_IsSet();
};

bool Object::bnet_Session_Token_IsSet()
{
    return count > 0;
}
}   // namespace ns_bnet_Session_Token_IsSet

// @f4 0x1425fed30
namespace ns_bnet_Session_Token_ctor {
struct CharVector {
    char* first;
    char* last;
    char* end;

    CharVector() : first(0), last(0), end(0) {}
    ~CharVector();

    void Clear() { last = first; }
};

class FixedString {
public:
    FixedString(const FixedString& source);

private:
    const char* CStr() const {
        return heap.end != heap.first ? heap.first : inlineBuffer;
    }

    void bnet_impl_detail_FixedString_Append_2000_uint64(const char* text, size_t size);

    CharVector heap;
    size_t length;
    char inlineBuffer[2000];
};

inline FixedString::FixedString(const FixedString& source) : heap(), length(0)
{
    inlineBuffer[0] = 0;
    heap.Clear();
    bnet_impl_detail_FixedString_Append_2000_uint64(source.CStr(), source.length);
}

class StringBuffer {
public:
    StringBuffer(const StringBuffer& source);

private:
    FixedString text;
    size_t readPosition;
    size_t writePosition;
};

// src: reasoned name (string buffer copy constructor)
StringBuffer::StringBuffer(const StringBuffer& source)
    : text(source.text), readPosition(source.readPosition), writePosition(source.writePosition)
{
}
}   // namespace ns_bnet_Session_Token_ctor

// @f4 0x1425ff720
namespace ns_bnet_Session_Token_operator_assign {
struct Buffer
{
	char* first;            // 0x00
	char* current;          // 0x08
	char* limit;            // 0x10
	uint64_t length;        // 0x18
	char buf[0x7f0 - 0x20]; // 0x20
	uint64_t extra0;        // 0x7f0
	uint64_t extra1;        // 0x7f8

	void Clear() { length = 0; buf[0] = 0; current = first; }
	const char* Data() const { return limit == first ? buf : first; }
	Buffer& bnet_Session_Token_operator_assign(const Buffer& other);
};

void bnet_impl_detail_FixedString_Append_2000_uint64(Buffer* self, const char* data, uint64_t length) throw();
Buffer& Buffer::bnet_Session_Token_operator_assign(const Buffer& other)
{
	Clear();
	bnet_impl_detail_FixedString_Append_2000_uint64(this, other.Data(), other.length);
	extra0 = other.extra0;
	extra1 = other.extra1;
	return *this;
}
}   // namespace ns_bnet_Session_Token_operator_assign

// @f4 0x1426d9cf0
namespace ns_bnet_Session_Token_ctor_FixedString {
struct Handle {
    void* pointer;
};
struct Object {
    char pad00[0x7f0];
    Handle a;  // 7F0
    Handle b;  // 7F8
};
void bnet_impl_detail_FixedString_ctor_char_2000(Object* object, void* source);

// Constructs through bnet_impl_detail_FixedString_ctor_char_2000, then stores a and b at +0x7f0.
Object* bnet_Session_Token_ctor_FixedString(Object* object, void* source, Handle a, Handle b)
{
    bnet_impl_detail_FixedString_ctor_char_2000(object, source);
    object->a = a;
    object->b = b;
    return object;
}
}   // namespace ns_bnet_Session_Token_ctor_FixedString
