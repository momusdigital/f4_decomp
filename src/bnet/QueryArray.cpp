// Functions of bnet/QueryArray in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <vector>
#include <string.h>
#include <stdint.h>
#include <stdio.h>
#include <algorithm>
#include "shared/TextBuffer.h"

// @f4 0x14263d080


struct Buffer
{
    __forceinline Buffer(const Buffer& other) : m_length(0)
    {
        m_buffer[0] = 0;
        m_data.Clear();
        const uint64_t count = other.m_length;
        const char* text = other.m_data.first;
        if (other.m_data.end == other.m_data.first)
            text = other.m_buffer;
        bnet_impl_detail_FixedString_Append_500_uint64(text, count);
    }
    void bnet_impl_detail_FixedString_Append_500_uint64(const char* text, uint64_t length);

    TextBuffer m_data;      // +0x0
    uint64_t m_length;      // +0x18
    char m_buffer[0x1f8];       // +0x20
};

class bnet_QueryArray_ctor
{
public:
    bnet_QueryArray_ctor(const bnet_QueryArray_ctor& arOther);

    Buffer kBuffer;
    unsigned __int64 uiValue;
    bool bFlagA;
    bool bFlagB;
};

bnet_QueryArray_ctor::bnet_QueryArray_ctor(const bnet_QueryArray_ctor& arOther)
    : kBuffer(arOther.kBuffer), uiValue(arOther.uiValue), bFlagA(arOther.bFlagA), bFlagB(arOther.bFlagB)
{
}


// @f4 0x14263d3a0
namespace ns_bnet_QueryArray_dtor {
extern "C" __declspec(dllimport) void __stdcall bnet_impl_detail_ToValue_ctor_helper(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void bnet_QueryArray_dtor(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        bnet_impl_detail_ToValue_ctor_helper(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace ns_bnet_QueryArray_dtor

// @f4 0x1426b5500
namespace ns_bnet_QueryArray_Close {
extern char str_empty_35[];
struct Writer {
    char pad00[0x218];
    size_t depth;   // 218
    char pad220;
    bool pretty;    // 221
};
void bnet_impl_detail_FixedString_Append_500_uint64(Writer* writer, const char* text, uint32_t count);

// Closes one nesting level, writing the newline at 0x142d38004 when pretty-printing.
void bnet_QueryArray_Close(Writer* writer)
{
    if (writer->depth) {
        if (writer->pretty) {
            bnet_impl_detail_FixedString_Append_500_uint64(writer, str_empty_35, 1);
        }
        --writer->depth;
    }
}
}   // namespace ns_bnet_QueryArray_Close

// @f4 0x1426b5540
namespace ns_bnet_QueryArray_Open {
extern char str_empty_46[];
extern char str_empty_77[];
struct Writer {
    char pad00[0x218];
    size_t depth;   // 218
    char pad220;
    bool pretty;    // 221
};
void bnet_impl_detail_FixedString_Append_500_uint64(Writer* writer, const char* text, uint32_t count);

// Opens one nesting level, writing the separator (1 or 2 characters) first when pretty-printing.
void bnet_QueryArray_Open(Writer* writer)
{
    if (writer->pretty) {
        if (writer->pad220) {
            bnet_impl_detail_FixedString_Append_500_uint64(writer, str_empty_46, 1);
        } else {
            bnet_impl_detail_FixedString_Append_500_uint64(writer, str_empty_77, 2);
        }
    }
    ++writer->depth;
    writer->pad220 = 1;
}
}   // namespace ns_bnet_QueryArray_Open

// @f4 0x1426b5590
namespace ns_bnet_QueryArray_Push {
struct Writer;

// The separator written between entries.  src: reasoned name
extern const char str_empty_14[];

void bnet_impl_detail_FixedString_Append_500_uint64(Writer* writer, const char* text, uint64_t length);

// src: reasoned name
struct Writer {
    char unknown000[0x218];
    void* stream;
    bool first;
};

// A small string: heap pointer, end, inline storage.  src: reasoned name
struct Text {
    const char* data;
    char unknown008[8];
    const char* end;
    uint64_t length;
    char buffer[0x10];
};

// Writes a separator (unless first) and then the text.  src: reasoned name
void bnet_QueryArray_Push(Writer* writer, Text* text)
{
    if (!writer->stream)
        return;
    if (!writer->first)
        bnet_impl_detail_FixedString_Append_500_uint64(writer, str_empty_14, 1);
    writer->first = false;
    uint64_t length = text->length;
    bnet_impl_detail_FixedString_Append_500_uint64(writer, text->end != text->data ? text->data : text->buffer, length);
}
}   // namespace ns_bnet_QueryArray_Push

// @f4 0x1426b55f0
// JSON-style writer: writes a value as a quoted item, preceded by a comma unless it is the first item.

struct JsonWriter;

struct WritableValue
{
	void bnet_impl_StringUtil_PercentEncode_500(JsonWriter* a_writer);  // writes the value's text
};

struct JsonWriter
{
	void bnet_impl_detail_FixedString_Append_500_uint64(const char* a_text, uint32_t a_length);  // raw write
	void bnet_QueryArray_Push_char(WritableValue* a_value);

	uint64_t unk000;  // 000
	uint64_t unk008;  // 008
	uint64_t unk010;  // 010
	uint64_t unk018;  // 018
	uint64_t unk020;  // 020
	uint64_t unk028;  // 028
	uint64_t unk030;  // 030
	uint64_t unk038;  // 038
	uint64_t unk040;  // 040
	uint64_t unk048;  // 048
	uint64_t unk050;  // 050
	uint64_t unk058;  // 058
	uint64_t unk060;  // 060
	uint64_t unk068;  // 068
	uint64_t unk070;  // 070
	uint64_t unk078;  // 078
	uint64_t unk080;  // 080
	uint64_t unk088;  // 088
	uint64_t unk090;  // 090
	uint64_t unk098;  // 098
	uint64_t unk0A0;  // 0A0
	uint64_t unk0A8;  // 0A8
	uint64_t unk0B0;  // 0B0
	uint64_t unk0B8;  // 0B8
	uint64_t unk0C0;  // 0C0
	uint64_t unk0C8;  // 0C8
	uint64_t unk0D0;  // 0D0
	uint64_t unk0D8;  // 0D8
	uint64_t unk0E0;  // 0E0
	uint64_t unk0E8;  // 0E8
	uint64_t unk0F0;  // 0F0
	uint64_t unk0F8;  // 0F8
	uint64_t unk100;  // 100
	uint64_t unk108;  // 108
	uint64_t unk110;  // 110
	uint64_t unk118;  // 118
	uint64_t unk120;  // 120
	uint64_t unk128;  // 128
	uint64_t unk130;  // 130
	uint64_t unk138;  // 138
	uint64_t unk140;  // 140
	uint64_t unk148;  // 148
	uint64_t unk150;  // 150
	uint64_t unk158;  // 158
	uint64_t unk160;  // 160
	uint64_t unk168;  // 168
	uint64_t unk170;  // 170
	uint64_t unk178;  // 178
	uint64_t unk180;  // 180
	uint64_t unk188;  // 188
	uint64_t unk190;  // 190
	uint64_t unk198;  // 198
	uint64_t unk1A0;  // 1A0
	uint64_t unk1A8;  // 1A8
	uint64_t unk1B0;  // 1B0
	uint64_t unk1B8;  // 1B8
	uint64_t unk1C0;  // 1C0
	uint64_t unk1C8;  // 1C8
	uint64_t unk1D0;  // 1D0
	uint64_t unk1D8;  // 1D8
	uint64_t unk1E0;  // 1E0
	uint64_t unk1E8;  // 1E8
	uint64_t unk1F0;  // 1F0
	uint64_t unk1F8;  // 1F8
	uint64_t unk200;  // 200
	uint64_t unk208;  // 208
	uint64_t unk210;  // 210
	void* output;       // 218
	bool firstItem;     // 220
};

void JsonWriter::bnet_QueryArray_Push_char(WritableValue* a_value)
{
	if (!output || !a_value)
		return;
	if (!firstItem)
		bnet_impl_detail_FixedString_Append_500_uint64(",", 1);
	firstItem = false;
	bnet_impl_detail_FixedString_Append_500_uint64("\"", 1);
	a_value->bnet_impl_StringUtil_PercentEncode_500(this);
	bnet_impl_detail_FixedString_Append_500_uint64("\"", 1);
}

// @f4 0x1426b5680
namespace ns_bnet_QueryArray_Push_NoQuotesT {
extern char str_empty_14[];
struct Writer {
    char pad00[0x218];
    size_t depth;   // 218
    char pad220;
    bool pretty;    // 221
};
void bnet_impl_detail_FixedString_Append_500_uint64(Writer* writer, const char* text, uint32_t count);
void bnet_impl_StringUtil_PercentEncode_500(void* value, Writer* writer);

// Writes the value (bnet_impl_StringUtil_PercentEncode_500) inside an open level, with the separator at 0x142c5aa80 before all but the first.
void bnet_QueryArray_Push_NoQuotesT(Writer* writer, void* value)
{
    if (writer->depth && value) {
        if (!writer->pad220) {
            bnet_impl_detail_FixedString_Append_500_uint64(writer, str_empty_14, 1);
        }
        writer->pad220 = 0;
        bnet_impl_StringUtil_PercentEncode_500(value, writer);
    }
}
}   // namespace ns_bnet_QueryArray_Push_NoQuotesT

// @f4 0x1426b56e0
namespace ns_bnet_QueryArray_Push_bool {
struct Object;

struct Object
{
	char pad00[0x218];
	unsigned __int64 u218;
	unsigned char u220;
};

extern char str_empty_14[];
extern char str_empty_42[];
void bnet_impl_detail_FixedString_Append_500_uint64(Object*, void*, unsigned int);
void bnet_impl_StringUtil_PercentEncode_500(unsigned __int64, Object*);

void bnet_QueryArray_Push_bool(Object* apThis, unsigned __int64 auiArg1, unsigned char auiArg2)
{
	if (apThis->u218)
	{
	if (auiArg1)
	{
	if (!apThis->u220)
	{
	bnet_impl_detail_FixedString_Append_500_uint64(apThis, str_empty_14, 1);
	}
	apThis->u220 = 0;
	if ((unsigned char)((unsigned char)auiArg2))
	{
	bnet_impl_detail_FixedString_Append_500_uint64(apThis, str_empty_42, 1);
	bnet_impl_StringUtil_PercentEncode_500(auiArg1, apThis);
	bnet_impl_detail_FixedString_Append_500_uint64(apThis, str_empty_42, 1);
	return;
	}
	bnet_impl_StringUtil_PercentEncode_500(auiArg1, apThis);
	}
	}
}
}   // namespace ns_bnet_QueryArray_Push_bool
