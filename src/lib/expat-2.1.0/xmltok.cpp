// Functions of lib/expat-2.1.0/xmltok in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x1424402d0
// Reports that no special handling is requested.
int isNever()
{
    return 0;
}

// @f4 0x1424402e0
namespace ns_utf8_isName2 {
struct GlobalDataTable
{
    uint8_t unknown000[0x3027960];
    uint32_t unknown3027960[0x180];
    uint8_t unknown3027f60[8];
};

extern GlobalDataTable lambda_1472f570_operator_call_helper;

uint32_t utf8_isName2(void* object, const uint8_t* source)
{
    GlobalDataTable* table = &lambda_1472f570_operator_call_helper;
    uint64_t first = source[0];
    uint32_t second = source[1];
    uint32_t shift = second & 0x1f;
    uint64_t low = first & 3;
    uint64_t group = (uint32_t)(first >> 2) & 7;
    uint64_t mapped = table->unknown3027f60[group];
    uint64_t row = low + mapped * 4;
    int high = (second >> 5) & 1;
    uint64_t index = (int64_t)high + row * 2;
    uint32_t value = table->unknown3027960[index];
    return value & (1u << shift);
}
}   // namespace ns_utf8_isName2

// @f4 0x1424403a0
extern "C" uint8_t lambda_1472f570_operator_call_helper;

uint32_t utf8_isNmstrt2(const void* unused, const uint8_t* input)
{
    const uint8_t* image = &lambda_1472f570_operator_call_helper;
    uint64_t low = input[0];
    uint32_t high = input[1];
    uint32_t lowBits = static_cast<uint32_t>(low) & 3;
    uint32_t lookup = image[((low >> 2) & 7) + 0x3027e60];
    uint64_t base = lowBits + static_cast<uint64_t>(lookup) * 4;
    uint32_t bitIndex = high & 0x1f;
    int64_t extra = static_cast<int64_t>(static_cast<int32_t>(high >> 5) & 1);
    uint64_t index = static_cast<uint64_t>(extra) + base * 2;
    uint32_t flags = *reinterpret_cast<const uint32_t*>(image + 0x3027960 + index * 4);
    uint32_t mask = 1u << bitIndex;
    return flags & mask;
}

// @f4 0x142440460
// Reasoned: 0 for the start of a valid two-byte UTF-8 sequence, else 1 (the decoder itself is not used).
struct utf8_isInvalid2_Decoder
{
    int32_t utf8_isInvalid2(const uint8_t* text) const;
};

int32_t utf8_isInvalid2_Decoder::utf8_isInvalid2(const uint8_t* text) const
{
    if (text[0] < 0xc2 || (int8_t)text[1] >= 0 || (text[1] & 0xc0) == 0xc0)
        return 1;
    return 0;
}

// @f4 0x142440500
// Validates the three trail bytes of a four-byte UTF-8 character.
// Returns 1 when the four bytes are a malformed sequence, 0 when they are well formed.
int utf8_isInvalid4(void* owner, const unsigned char* text)
{
    if ((text[3] & 0x80) == 0 || (text[3] & 0xC0) == 0xC0)
        return 1;
    if ((text[2] & 0x80) == 0 || (text[2] & 0xC0) == 0xC0)
        return 1;

    if (text[0] == 0xF0)
    {
        if (text[1] < 0x90 || (text[1] & 0xC0) == 0xC0)
            return 1;
    }
    else
    {
        if ((text[1] & 0x80) == 0)
            return 1;

        int invalid;
        if (text[0] == 0xF4)
            invalid = text[1] > 0x8F;
        else
            invalid = (text[1] & 0xC0) == 0xC0;

        if (invalid)
            return 1;
    }
    return 0;
}

// @f4 0x142443c80
// Encodes bytes from the source range into the destination buffer, using a
// two-byte form for source bytes with the high bit set and one byte otherwise.
// The first argument is unused by this routine.
void latin1_toUtf8(void*, char** src, char* srcEnd, char** dst, char* dstEnd)
{
    if (*src == srcEnd) {
        return;
    }
    do {
        unsigned char c = static_cast<unsigned char>(**src);
        if (c & 0x80) {
            if (dstEnd - *dst < 2) {
                return;
            }
            **dst = static_cast<char>(0xC0 | (c >> 6));
            ++*dst;
            **dst = static_cast<char>(0x80 | (c & 0x3F));
        } else {
            if (*dst == dstEnd) {
                return;
            }
            **dst = static_cast<char>(c);
        }
        ++*dst;
        ++*src;
    } while (*src != srcEnd);
}

// @f4 0x142443d40
// Classifies a UTF-16 code unit from its high and low bytes.
int unicode_byte_type(char hi, char lo)
{
    switch ((unsigned char)hi) {
    case 0xD8:
    case 0xD9:
    case 0xDA:
    case 0xDB:
        return 7;
    case 0xDC:
    case 0xDD:
    case 0xDE:
    case 0xDF:
        return 8;
    case 0xFF:
        // In this case the high byte is 0xFF, the largest byte value.
        if ((unsigned char)lo >= 0xFE) {
            if ((unsigned char)lo > (unsigned char)hi) {
                break;
            }
            return 0;
        }
        break;
    }
    return 29;
}

// @f4 0x14244b300
extern uint8_t utf8_encoding;
void* normal_updatePosition(void*);

void* initUpdatePosition(void) {
    return normal_updatePosition(&utf8_encoding);
}

// @f4 0x14244b8d0
// src: reasoned name unknown; kept as the placeholder.

// Byte types of the Latin-1 encoding (0 marks characters that are not allowed in XML).
extern const unsigned char latin1_encoding_type[];

// Validates a character reference: surrogates, U+FFFE/U+FFFF and non-XML Latin-1 characters give -1.
int checkCharRefNumber(int result)
{
    switch (result >> 8) {
    case 0xD8:
    case 0xD9:
    case 0xDA:
    case 0xDB:
    case 0xDC:
    case 0xDD:
    case 0xDE:
    case 0xDF:
        return -1;
    case 0:
        if (latin1_encoding_type[result] == 0)
            return -1;
        break;
    case 0xFF:
        if (result == 0xFFFE)
            return -1;
        if (result == 0xFFFF)
            return -1;
        break;
    }
    return result;
}

// @f4 0x14244b920
uint32_t XmlUtf8Encode(int codePoint, uint8_t* buffer)
{
    if (codePoint < 0)
        return 0;

    if (codePoint < 0x80) {
        buffer[0] = (uint8_t)codePoint;
        return 1;
    }

    if (codePoint < 0x800) {
        buffer[0] = (uint8_t)((codePoint >> 6) | 0xC0);
        buffer[1] = (uint8_t)((codePoint & 0x3F) | 0x80);
        return 2;
    }

    if (codePoint < 0x10000) {
        buffer[0] = (uint8_t)((codePoint >> 12) | 0xE0);
        buffer[1] = (uint8_t)(((codePoint >> 6) & 0x3F) | 0x80);
        buffer[2] = (uint8_t)((codePoint & 0x3F) | 0x80);
        return 3;
    }

    if (codePoint < 0x110000) {
        buffer[0] = (uint8_t)((codePoint >> 18) | 0xF0);
        buffer[1] = (uint8_t)(((codePoint >> 12) & 0x3F) | 0x80);
        buffer[2] = (uint8_t)(((codePoint >> 6) & 0x3F) | 0x80);
        buffer[3] = (uint8_t)((codePoint & 0x3F) | 0x80);
        return 4;
    }

    return 0;
}

// @f4 0x14244b9c0
// Encodes one Unicode scalar value as UTF-16 into out, returning the number
// of 16-bit code units written (0 for an invalid scalar).  src: reasoned name
int Utf16_EncodeScalar(int codePoint, uint16_t* out)
{
    if (codePoint < 0)
        return 0;

    if (codePoint < 0x10000)
    {
        *out = (uint16_t)codePoint;
        return 1;
    }

    if (codePoint < 0x110000)
    {
        codePoint -= 0x10000;
        *out = (uint16_t)(0xD800 + (codePoint >> 10));
        out[1] = (uint16_t)(0xDC00 + (codePoint & 0x3FF));
        return 2;
    }

    return 0;
}

// @f4 0x14244ba20
// Returns the fixed value 0x7e8; what the value means is not known yet.
int XmlSizeOfUnknownEncoding()
{
    return 0x7e8;
}

// @f4 0x14244bb10
namespace ns_unknown_isInvalid {
int32_t checkCharRefNumber(uint32_t code); // looks the code up

struct Object
{
    uint32_t unknown_isInvalid();

    uint8_t  unk000[0x1D8];
    uint32_t (*query)(void* context); // 0x1D8
    void*    context;                 // 0x1E0
};

// 1 when the queried code is out of range or unknown, otherwise 0.
uint32_t Object::unknown_isInvalid()
{
    uint32_t code = query(context);
    if ((code & 0xFFFF0000) == 0 && checkCharRefNumber(code) >= 0)
    {
        return 0;
    }
    return 1;
}
}   // namespace ns_unknown_isInvalid

// @f4 0x14244c690
struct UnkStruct {
    uint8_t unk00[0xca];
    uint8_t unkca;
};

extern "C" UnkStruct* XmlInitUnknownEncoding();

void XmlInitUnknownEncodingNS()
{
    UnkStruct* ptr = XmlInitUnknownEncoding();

    if (ptr != nullptr)
    {
        ptr->unkca = 0x17;
    }
}
