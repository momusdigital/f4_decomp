// Functions of Havok/common/serialize/util/xml/hkXmlStreamParser in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <cstdint>
#include "hkPlanarPrelude.h"
#include <stdint.h>
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/ThreadData.h"
#include "shared/hkObj.h"
#include "shared/hkStringMapOperations.h"
#include "shared/hkSubString.h"
#include "havok_base.h"
#include "types/hkStreamReader.h"

// @f4 0x141941f10  Havok/common/serialize/util/xml/hkXmlStreamParser.cpp:231
struct Object;

struct Object
{
    uint8_t pad0[0xb0];
    int mb0; // +0xb0
};

int hkXmlStreamParser_advance_2(void*);

void hkXmlStreamParser_advance(Object* apArg1)
{
    apArg1->mb0 = hkXmlStreamParser_advance_2(apArg1);
}

// @f4 0x141941fd0  Havok/common/serialize/util/xml/hkXmlStreamParser.cpp:250
namespace ns_hkXmlStreamParser_getBlockName {

// Havok 2014.1 hkSubString.h
struct hkSubString
{
	public:
		__forceinline explicit hkSubString(const char* start, const char* end) : m_start(start), m_end(end) {}
		__forceinline hkSubString(const hkSubString& rhs) : m_start(rhs.m_start), m_end(rhs.m_end) {}
		__forceinline hkSubString() : m_start(0), m_end(0) {}

		const char* m_start;
		const char* m_end;
};

// Havok 2014.1 hkCachedHashMap.h
template <typename Operations, typename Allocator>
class hkCachedHashMap
{
	public:
		hkCachedHashMap(Operations ops = Operations());
		~hkCachedHashMap();

	protected:
		struct Elem
		{
			hkUlong hash;
			hkUlong key;
			hkUlong value;
		};

		Elem* m_elem;
		int m_numElems;
		int m_hashMod;
		Operations m_ops;
};

// Havok 2014.1 hkStringMap.h
template <typename V, typename Allocator = hkContainerHeapAllocator>
class hkStringMap
{
	protected:
		hkCachedHashMap<hkStringMapOperations, Allocator> m_map;
};

// Havok 2014.1 hkParserBuffer.h
class hkParserBuffer : public hkReferencedObject
{
	public:
		__forceinline hkSubString getLexeme(int startIndex, int endIndex) const;

	protected:
		int m_bufferStart;
		int m_lexemeStart;
		char* m_pos;
		hkArray<char> m_buffer;
		hkStreamReader* m_reader;
		int m_row;
		int m_col;
};

// Havok 2014.1 hkParserBuffer.inl
__forceinline hkSubString hkParserBuffer::getLexeme(int startIndex, int endIndex) const
{
	const char* base = m_buffer.begin() + m_bufferStart;
	return hkSubString(base + startIndex, base + endIndex);
}

// Havok 2014.1 hkXmlLexAnalyzer.h
class hkXmlLexAnalyzer : public hkReferencedObject
{
	public:
		__forceinline hkSubString getLexeme(int startIndex, int endIndex) const { return m_buffer.getLexeme(startIndex, endIndex); }

	protected:
		hkParserBuffer m_buffer;
		int m_state;
};

// Havok 2014.1 hkXmlStreamParser.h
class hkXmlStreamParser : public hkReferencedObject
{
	public:
		enum Token
		{
			TOKEN_QBLOCK,
			TOKEN_BLOCK_START,
			TOKEN_BLOCK_START_END,
			TOKEN_BLOCK_END,
			TOKEN_TEXT,
			TOKEN_WHITESPACE,
			TOKEN_ERROR,
			TOKEN_EOF,
		};

		hkSubString getBlockName() const;

	protected:
		struct SubString
		{
			int m_start;
			int m_end;
		};

		hkStringMap<int> m_attribMap;
		hkArray<const char*> m_keys;
		hkArray<char> m_keyStorage;
		hkXmlLexAnalyzer m_lex;
		hkArray<SubString> m_lexemes;
		Token m_token;
};

// src: PC_PDB_2019 0x141941fd0
hkSubString hkXmlStreamParser::getBlockName() const
{
	if (m_lexemes.getSize() > 0)
	{
		const SubString& sub = m_lexemes[0];
		return m_lex.getLexeme(sub.m_start, sub.m_end);
	}
	return hkSubString();
}
}   // namespace ns_hkXmlStreamParser_getBlockName

// @f4 0x141942020  Havok/common/serialize/util/xml/hkXmlStreamParser.cpp:236
namespace ns_hkXmlStreamParser_getValue {
class hkStreamReader;

// Havok 2014.1 hkSubString.h
struct hkSubString
{
	public:
		__forceinline explicit hkSubString(const char* start, const char* end) : m_start(start), m_end(end) {}
		__forceinline hkSubString(const hkSubString& rhs) : m_start(rhs.m_start), m_end(rhs.m_end) {}
		__forceinline hkSubString() : m_start(0), m_end(0) {}
		__forceinline void operator=(const hkSubString& rhs) { m_start = rhs.m_start; m_end = rhs.m_end; }

		const char* m_start;
		const char* m_end;
};

// Havok 2014.1 hkCachedHashMap.h
template <typename Operations, typename Allocator>
class hkCachedHashMap
{
	public:
		hkCachedHashMap(Operations ops = Operations());
		~hkCachedHashMap();
		hkUlong getWithDefault(hkUlong key, hkUlong def) const;

	protected:
		struct Elem
		{
			hkUlong hash;
			hkUlong key;
			hkUlong value;
		};

		Elem* m_elem;
		int m_numElems;
		int m_hashMod;
		Operations m_ops;
};

// Havok 2014.1 hkStringMap.h
template <typename V, typename Allocator = hkContainerHeapAllocator>
class hkStringMap
{
	public:
		__forceinline V getWithDefault(const char* key, V def) const { return (V)m_map.getWithDefault(hkUlong(key), hkUlong(def)); }

	protected:
		hkCachedHashMap<hkStringMapOperations, Allocator> m_map;
};

// Havok 2014.1 hkParserBuffer.h
class hkParserBuffer : public hkReferencedObject
{
	public:
		__forceinline hkSubString getLexeme(int startIndex, int endIndex) const;

	protected:
		int m_bufferStart;
		int m_lexemeStart;
		char* m_pos;
		hkArray<char> m_buffer;
		hkStreamReader* m_reader;
		int m_row;
		int m_col;
};

// Havok 2014.1 hkParserBuffer.inl
__forceinline hkSubString hkParserBuffer::getLexeme(int startIndex, int endIndex) const
{
	const char* base = m_buffer.begin() + m_bufferStart;
	return hkSubString(base + startIndex, base + endIndex);
}

// Havok 2014.1 hkXmlLexAnalyzer.h
class hkXmlLexAnalyzer : public hkReferencedObject
{
	public:
		__forceinline hkSubString getLexeme(int startIndex, int endIndex) const { return m_buffer.getLexeme(startIndex, endIndex); }

	protected:
		hkParserBuffer m_buffer;
		int m_state;
};

// Havok 2014.1 hkXmlStreamParser.h
class hkXmlStreamParser : public hkReferencedObject
{
	public:
		enum Token
		{
			TOKEN_QBLOCK,
			TOKEN_BLOCK_START,
			TOKEN_BLOCK_START_END,
			TOKEN_BLOCK_END,
			TOKEN_TEXT,
			TOKEN_WHITESPACE,
			TOKEN_ERROR,
			TOKEN_EOF,
		};

		hkResult getValue(const char* key, hkSubString& value) const;

	protected:
		struct SubString
		{
			int m_start;
			int m_end;
		};

		hkStringMap<int> m_attribMap;
		hkArray<const char*> m_keys;
		hkArray<char> m_keyStorage;
		hkXmlLexAnalyzer m_lex;
		hkArray<SubString> m_lexemes;
		Token m_token;
};

// src: PC_PDB_2019 0x141942020
hkResult hkXmlStreamParser::getValue(const char* key, hkSubString& valueOut) const
{
	int index = m_attribMap.getWithDefault(key, -1);
	if (index < 0)
	{
		return HK_FAILURE;
	}
	const SubString& sub = m_lexemes[index];
	valueOut = m_lex.getLexeme(sub.m_start, sub.m_end);
	return HK_SUCCESS;
}
}   // namespace ns_hkXmlStreamParser_getValue

// @f4 0x1419420c0  Havok/common/serialize/util/xml/hkXmlStreamParser.cpp:438
namespace ns_hkXmlStreamParser_getIntAttribute {
typedef int64_t hkInt64;
typedef uint32_t hkUint32;


struct hkResult
{
    hkResult() {}
    hkResult(hkResultEnum b) : m_enum(b) {}

    bool operator==(hkResultEnum e) const { return m_enum == e; }
    bool operator!=(hkResultEnum e) const { return m_enum != e; }

    hkResultEnum m_enum;
};

struct hkSubString
{
    hkSubString() : m_start(0), m_end(0) {}

    const char* m_start;
    const char* m_end;
};



class hkXmlStreamParser : public hkReferencedObject
{
public:
    hkResult getValue(const char* key, hkSubString& valueOut) const;
    hkResult getIntAttribute(const char* key, int& value) const;
    static hkResult parseInt(const hkSubString& subString, hkInt64& valueOut);
};

// Reads the quoted value of attribute key as an integer.
// src: PC_PDB_2019 0x1419420c0
hkResult hkXmlStreamParser::getIntAttribute(const char* key, int& value) const
{
    hkSubString subString;
    if (getValue(key, subString) == HK_SUCCESS && subString.m_start[0] == '"' && subString.m_end[-1] == '"')
    {
        subString.m_start++;
        subString.m_end--;

        hkInt64 localValue = 0;
        hkResult res = parseInt(subString, localValue);
        value = int(localValue);
        return res;
    }
    return HK_FAILURE;
}
}   // namespace ns_hkXmlStreamParser_getIntAttribute

// @f4 0x141942170  Havok/common/serialize/util/xml/hkXmlStreamParser.cpp:547
namespace ns_hkXmlStreamParser_getRealAttribute {
struct StringSpan
{
    char* begin;
    char* end;
};

struct ParseResult
{
    int status;
};

ParseResult* hkXmlStreamParser_getValue(void* reader, void* scratch, void* context, StringSpan* span);
void hkXmlStreamParser_parseReal(ParseResult* result, StringSpan* span, void* arg4);

ParseResult* hkXmlStreamParser_getRealAttribute(void* reader, ParseResult* result, void* key, void* value)
{
    void* scratch;
    StringSpan subString;
    subString.begin = 0;
    subString.end = 0;

    ParseResult* parsed = hkXmlStreamParser_getValue(reader, &scratch, key, &subString);
    if (parsed->status == 0 && *subString.begin == '"' && subString.end[-1] == '"')
    {
        ++subString.begin;
        --subString.end;
        hkXmlStreamParser_parseReal(result, &subString, value);
        return result;
    }
    result->status = 1;
    return result;
}
}   // namespace ns_hkXmlStreamParser_getRealAttribute

// @f4 0x141942200  Havok/common/serialize/util/xml/hkXmlStreamParser.cpp:459
namespace ns_hkXmlStreamParser_hasAttribute {
// src: PC_PDB_2019 0x141942200
// The parser looks up key and reports whether the lookup succeeded.

struct SubString
{
    unsigned __int64 begin;
    unsigned __int64 end;
};

int* hkXmlStreamParser_getValue(void* parser, int* status, const char* key, SubString* subString);

unsigned char* hkXmlStreamParser_hasAttribute(void* parser, unsigned char* out, const char* key)
{
    int status;
    SubString subString;
    int* result = hkXmlStreamParser_getValue(parser, &status, key, &subString);
    *out = (unsigned char)(*result == 0);
    return out;
}
}   // namespace ns_hkXmlStreamParser_hasAttribute

// @f4 0x141942230  Havok/common/serialize/util/xml/hkXmlStreamParser.cpp:263
int64_t * hkXmlStreamParser_getLexeme(int64_t argument1,int64_t *argument2)
{
  *argument2 = (int64_t)*(int *)(argument1 + 0x6c) + *(int64_t *)(argument1 + 0x78);
  argument2[1] = *(int64_t *)(argument1 + 0x70);
  return argument2;
}

// @f4 0x141942250  Havok/common/serialize/util/xml/hkXmlStreamParser.cpp:286
namespace ns_hkXmlStreamParser_dumpParse {
// Havok 2014.1 hkSubString.h
struct hkSubString
{
	public:

		const char* m_start;
		const char* m_end;

		friend hkOstream& operator<<(hkOstream& stream, const hkSubString& text);
};

// Havok 2014.1 hkXmlStreamParser.h, only what this function uses.
class hkXmlStreamParser : public hkReferencedObject
{
	public:

		enum Token
		{
			TOKEN_QBLOCK,
			TOKEN_BLOCK_START,
			TOKEN_BLOCK_START_END,
			TOKEN_BLOCK_END,
			TOKEN_TEXT,
			TOKEN_WHITESPACE,
			TOKEN_ERROR,
			TOKEN_EOF,
		};

		Token advance();
		hkSubString getBlockName() const;
		hkSubString getLexeme() const;
		void dumpParse(hkOstream& out);
};

// Writes the block name and its attributes (helper in the same unit, not in the map).
void dumpAttributes(hkXmlStreamParser& parser, hkOstream& out);

// Reads the whole stream and writes each token back out as XML text.
// src: PC_PDB_2019 0x141942250
void hkXmlStreamParser::dumpParse(hkOstream& out)
{
	while ( true )
	{
		Token tok = advance();
		switch (tok)
		{
			case TOKEN_QBLOCK:
			{
				out << "<?";
				dumpAttributes(*this, out);
				out << "?>\n";
				break;
			}
			case TOKEN_BLOCK_START:
			case TOKEN_BLOCK_START_END:
			{
				out << "<";
				dumpAttributes(*this, out);
				if (tok == TOKEN_BLOCK_START_END)
				{
					out << "/";
				}
				out << ">\n";
				break;
			}
			case TOKEN_BLOCK_END:
			{
				out << "</" << getBlockName() << ">\n";
				break;
			}
			case TOKEN_TEXT:
			case TOKEN_WHITESPACE:
			{
				out << getLexeme();
				break;
			}
			case TOKEN_ERROR:
			case TOKEN_EOF:
			{
				return;
			}
		}
	}
}
}   // namespace ns_hkXmlStreamParser_dumpParse

// @f4 0x1419423a0  Havok/common/serialize/util/xml/hkXmlStreamParser.cpp:565
struct Range
{
    const char* begin;
    const char* end;
};

bool* hkXmlStreamParser_needsDecode(bool* result, Range* range)
{
    for (const char* p = range->begin, *e = range->end; p < e; ++p)
    {
        if (*p == '&')
        {
            *result = true;
            return result;
        }
    }

    *result = false;
    return result;
}

// @f4 0x1419423e0  Havok/common/serialize/util/xml/hkXmlStreamParser.cpp:580
namespace ns_hkXmlStreamParser_decodeString {
class hkXmlStreamParser {
public:
    static hkResult decodeString(const hkSubString&, hkStringBuf&);
};

// src: PC_PDB_2019 0x1419423e0
hkResult hkXmlStreamParser::decodeString(const hkSubString& subString, hkStringBuf& buf) {
    buf.clear();
    const char* cur = subString.m_start;
    const char* end = subString.m_end;
    while (cur < end) {
        if (*cur == '&') {
            int remaining = int(end - cur);
            if (remaining >= 5 && !hkString::strNcmp(cur + 1, "amp;", 4)) {
                buf.append("&", 1); cur += 5;
            } else if (remaining >= 4 && !hkString::strNcmp(cur + 1, "lt;", 3)) {
                buf.append("<", 1); cur += 4;
            } else if (remaining >= 4 && !hkString::strNcmp(cur + 1, "gt;", 3)) {
                buf.append(">", 1); cur += 4;
            } else if (remaining >= 6 && !hkString::strNcmp(cur + 1, "quot;", 5)) {
                buf.append("\"", 1); cur += 6;
            } else if (remaining >= 6 && !hkString::strNcmp(cur + 1, "apos;", 5)) {
                buf.append("'", 1); cur += 6;
            } else if (cur[1] == '#' && cur[2] >= '0' && cur[2] <= '9' && remaining >= 4) {
                const char* p = cur + 2;
                while (p < end && *p >= '0' && *p <= '9') ++p;
                if (p >= end || *p != ';' || int(p - cur) > 16) return HK_FAILURE;
                char buffer[16];
                hkString::strNcpy(buffer, cur + 2, int(p - cur) - 2);
                buffer[p - cur - 2] = 0;
                int value = hkString::atoi(buffer);
                if (unsigned(value) > 255) return HK_FAILURE;
                buffer[0] = char(value);
                buffer[1] = 0;
                buf.append(buffer);
                cur = p + 1;
            } else return HK_FAILURE;
        } else {
            const char* p = cur + 1;
            while (p < end && *p != '&') ++p;
            buf.append(cur, int(p - cur));
            cur = p;
        }
    }
    return HK_SUCCESS;
}
}   // namespace ns_hkXmlStreamParser_decodeString

// @f4 0x141942650  Havok/common/serialize/util/xml/hkXmlStreamParser.cpp:378
namespace ns_hkXmlStreamParser_parseInt_int {
typedef struct
{
    const char* m_start;
    const char* m_end;
    int getLength() const { return (int)((unsigned int)(uintptr_t)m_end - (unsigned int)(uintptr_t)m_start); }
} hkSubString;

typedef struct
{
    // src: PC_PDB_2019 0x141942650
    static hkResult parseInt(const hkSubString& subString, int& signOut, unsigned __int64& magOut);
} hkXmlStreamParser;

hkResult hkXmlStreamParser::parseInt(const hkSubString& subString, int& signOut, unsigned __int64& magOut)
{
    signOut = 1;
    if (subString.getLength() <= 0)
        return HK_FAILURE;

    const char* end = subString.m_end;
    const char* start = subString.m_start;
    const char* p = subString.m_start;
    if (*p == '-')
    {
        signOut = -1;
        ++start;
        p = start;
    }
    if (p >= end)
        return HK_FAILURE;

    if (end - p > 2 && p[0] == '0' && (p[1] == 'x' || p[1] == 'X'))
    {
        p += 2;
        while (p < end)
        {
            unsigned char c = *p;
            if ((unsigned char)(c - '0') <= 9 ||
                (unsigned char)(c - 'A') <= 5 ||
                (unsigned char)(c - 'a') <= 5)
                ++p;
            else
                return HK_FAILURE;
        }
    }
    else
    {
        while (p < end)
        {
            unsigned char c = *p;
            if ((unsigned char)(c - '0') > 9)
                return HK_FAILURE;
            ++p;
        }
    }

    char buffer[0x20];
    hkString::strNcpy(buffer, start, (int)(end - start));
    buffer[end - start] = 0;
    magOut = hkString::atoull(buffer, 0);
    return HK_SUCCESS;
}
}   // namespace ns_hkXmlStreamParser_parseInt_int

// @f4 0x141942780  Havok/common/serialize/util/xml/hkXmlStreamParser.cpp:333
namespace ns_hkXmlStreamParser_parseInt_int64 {
// src: PC_PDB_2019 0x141942780
// static hkResult hkXmlStreamParser::parseInt(const hkSubString& subString, hkInt64& valueOut)
// (Havok/Common/Serialize/Util/Xml/hkXmlStreamParser.cpp): parses an optionally negative decimal integer.

typedef __int64 hkInt64;
typedef unsigned __int64 hkUint64;



// src: PC_PDB_2019 (hkSubString)
struct hkSubString
{
    int length() const { return int(m_end - m_start); }

    const char* m_start;
    const char* m_end;
};

// src: PC_PDB_2019 (hkString)
namespace hkString
{
    void strNcpy(char* dst, const char* src, int n);
}

// True for a decimal digit.
static inline bool _isDigit(char c)
{
    return c >= '0' && c <= '9';
}

hkUint64 hkString_atoll(const char* in, const char** end);   // hkString::atoull

// src: PC_PDB_2019 (hkXmlStreamParser, reduced)
class hkXmlStreamParser
{
public:
    static hkResult parseInt(const hkSubString& subString, hkInt64& valueOut);
};

hkResult hkXmlStreamParser::parseInt(const hkSubString& subString, hkInt64& valueOut)
{
    if (subString.length() <= 0)
        return HK_FAILURE;

    const char* start = subString.m_start;
    const char* end = subString.m_end;
    const char* cur = start;
    if (*cur == '-')
        cur++;
    if (cur >= end)
        return HK_FAILURE;

    if (!_isDigit(*cur))
        return HK_FAILURE;
    while (++cur < end) {
        if (!_isDigit(*cur))
            return HK_FAILURE;
    }

    char buffer[32];
    hkString::strNcpy(buffer, start, int(end - start));
    buffer[end - start] = 0;
    valueOut = hkInt64(hkString_atoll(buffer, 0));
    return HK_SUCCESS;
}
}   // namespace ns_hkXmlStreamParser_parseInt_int64

// @f4 0x141942a30  Havok/common/serialize/util/xml/hkXmlStreamParser.cpp:144
namespace ns_hkXmlStreamParser_pushLexeme {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

void hkArrayUtil_reserveMore(void* allocator, void* array, int entrySize);

extern unsigned char hkContainerHeapAllocator_s_alloc[];

struct SubString
{
    int32_t first;
    int32_t second;
};

struct LexemeArray
{
    SubString* entries;
    int32_t count;
    int32_t capacityAndFlags;
};

class hkXmlStreamParser
{
public:
    void _pushLexeme();
    uint8_t unknown000[0x68];
    int32_t m_lex_m_buffer_m_bufferStart;
    int32_t m_lex_m_buffer_m_lexemeStart;
    int32_t unknown070;
    uint8_t unknown074[0x4];
    int32_t unknown078;
    uint8_t unknown07c[0x24];
    LexemeArray lexemes;
};

void hkXmlStreamParser::_pushLexeme()
{
    LexemeArray& array = lexemes;
    int32_t capacity = array.capacityAndFlags & 0x3fffffff;
    if (array.count == capacity)
        hkArrayUtil_reserveMore(hkContainerHeapAllocator_s_alloc, &array, sizeof(SubString));
    int32_t index = array.count;
    SubString* entry = array.entries + index;
    array.count = index + 1;
    entry->first = m_lex_m_buffer_m_lexemeStart - m_lex_m_buffer_m_bufferStart;
    entry->second = unknown070 - unknown078 - m_lex_m_buffer_m_bufferStart;
}
}   // namespace ns_hkXmlStreamParser_pushLexeme

// @f4 0x141942aa0  Havok/common/serialize/util/xml/hkXmlStreamParser.cpp:20
namespace ns_hkXmlStreamParser_parseBlock {
// src: PC_PDB_2019 0x141942aa0

class hkXmlLexAnalyzer {
public:
    enum Token {
        TOKEN_EOF = 0,
        TOKEN_OPEN = 1,
        TOKEN_EMPTY = 2,
        TOKEN_CLOSE = 3,
        TOKEN_ERROR = 6,
        TOKEN_IDENT = 8,
        TOKEN_EQ = 9,
        TOKEN_STR = 0xa,
        TOKEN_SLASH = 0xb,
    };

    Token advance();
};

class hkXmlStreamParser {
public:
    enum Token {
        TOKEN_ERROR = 6,
        TOKEN_OPEN = 1,
        TOKEN_EMPTY = 2,
        TOKEN_CLOSE = 3,
    };

    uint8_t m_unk00[0x48];
    hkXmlLexAnalyzer m_lex;

protected:
    void _pushLexeme();
    void _extractAttributes();
    Token _parseBlock();
};

hkXmlStreamParser::Token hkXmlStreamParser::_parseBlock() {
    hkXmlLexAnalyzer::Token tok = m_lex.advance();
    if (tok == hkXmlLexAnalyzer::TOKEN_SLASH) {
        if (m_lex.advance() != hkXmlLexAnalyzer::TOKEN_IDENT) {
            return TOKEN_ERROR;
        }
        _pushLexeme();
        return (m_lex.advance() == hkXmlLexAnalyzer::TOKEN_ERROR)
            ? TOKEN_CLOSE
            : TOKEN_ERROR;
    }
    if (tok != hkXmlLexAnalyzer::TOKEN_IDENT) {
        return TOKEN_ERROR;
    }
    _pushLexeme();
    tok = m_lex.advance();
    while (true) {
        if (tok == hkXmlLexAnalyzer::TOKEN_ERROR) {
            _extractAttributes();
            return TOKEN_OPEN;
        }
        if (tok != hkXmlLexAnalyzer::TOKEN_IDENT) {
            if (tok != hkXmlLexAnalyzer::TOKEN_SLASH) {
                return TOKEN_ERROR;
            }
            hkXmlLexAnalyzer::Token t = m_lex.advance();
            _extractAttributes();
            return (t == hkXmlLexAnalyzer::TOKEN_ERROR)
                ? TOKEN_EMPTY
                : TOKEN_ERROR;
        }
        _pushLexeme();
        if (m_lex.advance() != hkXmlLexAnalyzer::TOKEN_EQ || m_lex.advance() != hkXmlLexAnalyzer::TOKEN_STR) {
            return TOKEN_ERROR;
        }
        _pushLexeme();
        tok = m_lex.advance();
    }
}
}   // namespace ns_hkXmlStreamParser_parseBlock

// @f4 0x141942bc0  Havok/common/serialize/util/xml/hkXmlStreamParser.cpp:96
namespace ns_hkXmlStreamParser_parseQBlock {

// Havok 2014.1 hkSubString.h
struct hkSubString
{
	public:
		__forceinline explicit hkSubString(const char* start, const char* end) : m_start(start), m_end(end) {}
		__forceinline hkSubString(const hkSubString& rhs) : m_start(rhs.m_start), m_end(rhs.m_end) {}
		__forceinline hkSubString() : m_start(0), m_end(0) {}

		const char* m_start;
		const char* m_end;
};

// Havok 2014.1 hkCachedHashMap.h
template <typename Operations, typename Allocator>
class hkCachedHashMap
{
	public:
		hkCachedHashMap(Operations ops = Operations());
		~hkCachedHashMap();

	protected:
		struct Elem
		{
			hkUlong hash;
			hkUlong key;
			hkUlong value;
		};

		Elem* m_elem;
		int m_numElems;
		int m_hashMod;
		Operations m_ops;
};

// Havok 2014.1 hkStringMap.h
template <typename V, typename Allocator = hkContainerHeapAllocator>
class hkStringMap
{
	protected:
		hkCachedHashMap<hkStringMapOperations, Allocator> m_map;
};

// Havok 2014.1 hkParserBuffer.h
class hkParserBuffer : public hkReferencedObject
{
	public:
		__forceinline hkSubString getLexeme(int startIndex, int endIndex) const;

	protected:
		int m_bufferStart;
		int m_lexemeStart;
		char* m_pos;
		hkArray<char> m_buffer;
		hkStreamReader* m_reader;
		int m_row;
		int m_col;
};

// Havok 2014.1 hkParserBuffer.inl
__forceinline hkSubString hkParserBuffer::getLexeme(int startIndex, int endIndex) const
{
	const char* base = m_buffer.begin() + m_bufferStart;
	return hkSubString(base + startIndex, base + endIndex);
}

// Havok 2014.1 hkXmlLexAnalyzer.h
class hkXmlLexAnalyzer : public hkReferencedObject
{
	public:
		enum Token
		{
			TOKEN_START_BLOCK = 0,
			TOKEN_START_QBLOCK,
			TOKEN_TEXT,
			TOKEN_WHITESPACE,
			TOKEN_COMMENT,
			TOKEN_EOF,

			TOKEN_END_BLOCK,
			TOKEN_END_QBLOCK,
			TOKEN_IDENTIFIER,
			TOKEN_EQUALS,
			TOKEN_QUOTED_STRING,
			TOKEN_SLASH,

			TOKEN_ERROR,

			TOKEN_COUNT_OF,
		};

		Token advance();

	protected:
		hkParserBuffer m_buffer;
		int m_state;
};

// Havok 2014.1 hkXmlStreamParser.h
class hkXmlStreamParser : public hkReferencedObject
{
	public:
		enum Token
		{
			TOKEN_QBLOCK,
			TOKEN_BLOCK_START,
			TOKEN_BLOCK_START_END,
			TOKEN_BLOCK_END,
			TOKEN_TEXT,
			TOKEN_WHITESPACE,

			TOKEN_ERROR,
			TOKEN_EOF,
		};

	protected:
		struct SubString
		{
			int m_start;
			int m_end;
		};

		void _pushLexeme();
		Token _parseQBlock();
		void _extractAttributes();

		hkStringMap<int> m_attribMap;
		hkArray<const char*> m_keys;
		hkArray<char> m_keyStorage;
		hkXmlLexAnalyzer m_lex;
		hkArray<SubString> m_lexemes;
		Token m_token;
};

// src: PC_PDB_2019 0x141942bc0
hkXmlStreamParser::Token hkXmlStreamParser::_parseQBlock()
{
	if (m_lex.advance() != hkXmlLexAnalyzer::TOKEN_IDENTIFIER)
	{
		return TOKEN_ERROR;
	}
	_pushLexeme();

	while (true)
	{
		switch (m_lex.advance())
		{
			case hkXmlLexAnalyzer::TOKEN_END_QBLOCK:
			{
				_extractAttributes();
				return TOKEN_QBLOCK;
			}
			case hkXmlLexAnalyzer::TOKEN_IDENTIFIER:
			{
				break;
			}
			default:
			{
				return TOKEN_ERROR;
			}
		}
		_pushLexeme();
		if (m_lex.advance() != hkXmlLexAnalyzer::TOKEN_EQUALS)
		{
			return TOKEN_ERROR;
		}
		if (m_lex.advance() != hkXmlLexAnalyzer::TOKEN_QUOTED_STRING)
		{
			return TOKEN_ERROR;
		}
		_pushLexeme();
	}
}
}   // namespace ns_hkXmlStreamParser_parseQBlock

// @f4 0x141942c60  Havok/common/serialize/util/xml/hkXmlStreamParser.cpp:151
namespace ns_hkXmlStreamParser_extractAttributes {

template <typename OPS, typename ALLOC>
class hkCachedHashMap {
public:
    char pad[0x18];
    void clear();
    void insert(hkUlong key, hkUlong val);
};

struct Token_942c60 {
    int m_start;
    int m_end;
};

struct hkXmlStreamParser {
    char pad[0x10];
    hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator> m_map;
    hkArray<const char*> m_ptrs;
    hkArray<char> m_buf;
    char pad2[0x68 - 0x48];
    int m_lex_m_buffer_m_bufferStart;
    char pad3[0x78 - 0x6c];
    const char* m_lex_m_buffer_m_buffer_m_data;
    char pad4[0xa0 - 0x80];
    hkArray<Token_942c60> m_tokens;

    void hkXmlStreamParser_extractAttributes();
};

void hkXmlStreamParser::hkXmlStreamParser_extractAttributes() {
    m_map.clear();
    m_ptrs.clear();
    int totalLen = 0;
    for (int i = 1; i < m_tokens.getSize(); i += 2) {
        totalLen += (m_tokens[i].m_end - m_tokens[i].m_start) + 1;
    }
    m_buf.setSize(totalLen);
    char* dst = m_buf.begin();
    for (int i = 1; i < m_tokens.getSize(); i += 2) {
        int start = m_tokens[i].m_start;
        int len = m_tokens[i].m_end - start;
        hkString::strNcpy(dst, m_lex_m_buffer_m_buffer_m_data + m_lex_m_buffer_m_bufferStart + start, len);
        dst[len] = '\0';
        m_ptrs.pushBack(dst);
        m_map.insert((hkUlong)dst, (hkUlong)(i + 1));
        dst += len + 1;
    }
}
}   // namespace ns_hkXmlStreamParser_extractAttributes

// @f4 0x141942dc0  Havok/common/serialize/util/xml/hkXmlStreamParser.cpp:185
namespace ns_hkXmlStreamParser_advance_2 {
// src: PC_PDB_2019 0x141942dc0
// Havok XML stream parser: fetches the next token from the lexer, mapping the
// lexer's token onto the parser's token. Comments are skipped. Attribute,
// key and lexeme storage belong to the token that is about to be read, so
// they are emptied first.


template <typename KEY_OPS, typename ALLOC>
class hkCachedHashMap
{
public:
    void clear();

private:
    void* m_map;
    int m_numElems;
    int m_capacity;
    void* m_reserve;
};

template <typename T, typename ALLOC>
class hkStringMap : public hkCachedHashMap<hkStringMapOperations, ALLOC>
{
};


class hkParserBuffer
{
public:
    void bufferCommit();

private:
    void* m_vtable;
    int m_state[14];
};

class hkXmlLexAnalyzer
{
public:
    enum Token
    {
        TOKEN_OPEN_BLOCK,
        TOKEN_OPEN_QBLOCK,
        TOKEN_DATA,
        TOKEN_WHITESPACE,
        TOKEN_COMMENT,
        TOKEN_EOF,
        TOKEN_ERROR,
        TOKEN_CLOSE_QBLOCK,
        TOKEN_NAME,
        TOKEN_ASSIGN,
        TOKEN_QUOTED_STRING,
        TOKEN_SLASH
    };

    Token advance();

    void* m_vtable;
    void* m_streamReader;
    hkParserBuffer m_buffer;
    unsigned int m_flags;
    int m_lineNumber;
};


struct SubString
{
    const char* m_start;
    const char* m_end;
};

class hkXmlStreamParser : public hkReferencedObject
{
public:
    enum Token
    {
        TOKEN_NULL,
        TOKEN_OPEN_BLOCK,
        TOKEN_OPEN_BLOCK_SELF_CLOSING,
        TOKEN_CLOSE_BLOCK,
        TOKEN_DATA,
        TOKEN_WHITESPACE,
        TOKEN_ERROR,
        TOKEN_EOF
    };

protected:
    Token _advance();
    Token _parseBlock();
    Token _parseQBlock();

private:
    hkStringMap<int, hkContainerHeapAllocator> m_attribMap;
    hkArray<const char*, hkContainerHeapAllocator> m_keys;
    hkArray<char, hkContainerHeapAllocator> m_keyStorage;
    hkXmlLexAnalyzer m_lex;
    hkArray<SubString, hkContainerHeapAllocator> m_lexemes;
    Token m_token;
};

hkXmlStreamParser::Token hkXmlStreamParser::_advance()
{
    m_keys.clear();
    m_attribMap.clear();
    m_lex.m_buffer.bufferCommit();
    m_lexemes.clear();

    hkXmlLexAnalyzer::Token lexToken = m_lex.advance();
    for (;;)
    {
        switch (lexToken)
        {
        case hkXmlLexAnalyzer::TOKEN_OPEN_BLOCK:
            return _parseBlock();
        case hkXmlLexAnalyzer::TOKEN_OPEN_QBLOCK:
            return _parseQBlock();
        case hkXmlLexAnalyzer::TOKEN_DATA:
            return TOKEN_DATA;
        case hkXmlLexAnalyzer::TOKEN_WHITESPACE:
            return TOKEN_WHITESPACE;
        case hkXmlLexAnalyzer::TOKEN_EOF:
            return TOKEN_EOF;
        case hkXmlLexAnalyzer::TOKEN_COMMENT:
            break;
        default:
            return TOKEN_ERROR;
        }
        lexToken = m_lex.advance();
    }
}
}   // namespace ns_hkXmlStreamParser_advance_2

// @f4 0x141942ed0  Havok/common/serialize/util/xml/hkXmlStreamParser.cpp:269
extern uint8_t str_empty_8[];
extern uint8_t str_empty_11[];
extern uint64_t hkOstream_operator_shl_char_2(uint64_t, uint64_t);
extern void operator_shl(uint64_t, uint64_t);
extern uint64_t hkXmlStreamParser_getBlockName(uint64_t, uint64_t);
extern void hkXmlStreamParser_getValue(uint64_t, uint64_t, uint64_t, uint64_t);

void dumpAttributes(int64_t argument1,uint64_t argument2)
{
  uint64_t value1;
  uint64_t value2;
  int64_t index2;
  int index;
  uint8_t buffer8 [8];
  uint64_t frame28[2];

  value1 = hkXmlStreamParser_getBlockName((uint64_t)(argument1), (uint64_t)(frame28));
  operator_shl((uint64_t)(argument2), (uint64_t)(value1));
  index = 0;
  if (0 < *(int *)(argument1 + 0x30)) {
    index2 = 0;
    do {
      value1 = *(uint64_t *)(index2 + *(int64_t *)(argument1 + 0x28));
      value2 = hkOstream_operator_shl_char_2((uint64_t)(argument2), (uint64_t)(str_empty_11));
      value2 = hkOstream_operator_shl_char_2((uint64_t)(value2), (uint64_t)(value1));
      hkOstream_operator_shl_char_2((uint64_t)(value2), (uint64_t)(str_empty_8));
      frame28[0] = 0;
      frame28[1] = 0;
      hkXmlStreamParser_getValue((uint64_t)(argument1), (uint64_t)(buffer8), (uint64_t)(value1), (uint64_t)(frame28));
      operator_shl((uint64_t)(argument2), (uint64_t)(frame28));
      index = index + 1;
      index2 = index2 + 8;
    } while (index < *(int *)(argument1 + 0x30));
  }
  return;
}

// @f4 0x141943000  Havok/common/serialize/util/xml/hkXmlStreamParser.h:21
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkXmlStreamParser_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x141943080
namespace ns_hkXmlStreamParser_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkXmlStreamParser_dtor(void* self);

struct hkMemoryAllocator {
    virtual void v0();
    virtual void blockAlloc();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    hkMemoryAllocator* alloc58;
};

hkObj* target(hkObj* self, uint32_t flags) {
    hkXmlStreamParser_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0xb8 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkXmlStreamParser_scalar_deleting_dtor

// @f4 0x1419430e0  Havok/common/base/container/array/hkarray.inl:361
namespace ns_hkArrayBase_hkXmlStreamParser_SubString_expandOne {

class hkArrayUtil
{
public:
	static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};

namespace hkXmlStreamParser
{
	struct SubString
	{
		char m_pad[8];
	};
}

template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	T& _expandOne(hkMemoryAllocator& alloc);
};

// src: PC_PDB_2019 0x1419430e0
template <typename T>
T& hkArrayBase<T>::_expandOne(hkMemoryAllocator& alloc)
{
	if (m_size == (m_capacityAndFlags & 0x3FFFFFFF))
		hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
	T& ref = m_data[m_size];
	++m_size;
	return ref;
}

template class hkArrayBase<hkXmlStreamParser::SubString>;
}   // namespace ns_hkArrayBase_hkXmlStreamParser_SubString_expandOne

// @f4 0x141943140  Havok/common/base/container/array/hkarray.h:351
namespace ns_hkArray_hkXmlStreamParser_SubString_hkContainerHeapAllocator_expandOne {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};
extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};
struct hkContainerHeapAllocator { static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; } };   // hkContainerTempAllocator::s_alloc
template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T> {
public:
    T& expandOne();
    ~hkArray() {
        this->m_size = 0;
        releaseMemory();
    }
    void releaseMemory() {
        if ((this->m_capacityAndFlags & hkArrayBase<T>::DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(this->m_data, this->getCapacity() * sizeof(T));
        this->m_data = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }
};
class hkXmlStreamParser { public: struct SubString { int m_start; int m_end; }; };

// src: PC_PDB_2019 0x141943140
template <>
hkXmlStreamParser::SubString& hkArray<hkXmlStreamParser::SubString, hkContainerHeapAllocator>::expandOne() {
    if (this->m_size == this->getCapacity())
        hkArrayUtil::_reserveMore(hkContainerHeapAllocator::get(), this, sizeof(hkXmlStreamParser::SubString));
    return this->m_data[this->m_size++];
}
}   // namespace ns_hkArray_hkXmlStreamParser_SubString_hkContainerHeapAllocator_expandOne
