// Functions of Havok/common/serialize/util/xml/hkXmlLexAnalyzer in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <windows.h>
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/ThreadData.h"
#include "fields/hkParserBuffer.h"

// @f4 0x1419eb9e0  Havok/common/serialize/util/xml/hkXmlLexAnalyzer.cpp:33
namespace ns_hkXmlLexAnalyzer_ctor {
struct hkXmlLexAnalyzer;

struct hkXmlLexAnalyzer
{
    void* m0; // +0x0
    unsigned int m_memSizeAndRefCount; // +0x8
    uint8_t padc[0x4];
    unsigned char m10; // +0x10
    uint8_t pad11[0x3f];
    int m_state; // +0x50
};

extern unsigned char hkXmlLexAnalyzer_vftable[];
void hkParserBuffer_ctor(void*);

void* hkXmlLexAnalyzer_ctor(hkXmlLexAnalyzer* apArg1)
{
    apArg1->m_memSizeAndRefCount = 0xffff0001;
    apArg1->m0 = hkXmlLexAnalyzer_vftable;
    hkParserBuffer_ctor(&apArg1->m10);
    apArg1->m_state = 0;
    return apArg1;
}
}   // namespace ns_hkXmlLexAnalyzer_ctor

// @f4 0x1419eba20  Havok/common/serialize/util/xml/hkXmlLexAnalyzer.cpp:278
struct hkXmlLexAnalyzer
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t m_buffer_m_pos;
    uint64_t m_buffer_m_buffer_m_data;
    uint64_t unk38;
    uint64_t m_buffer_m_reader;
    uint64_t unk48;
    uint8_t flags;
    void advance();
};

void hkParserBuffer_lexemeCommit(void* sub);
void hkXmlLexAnalyzer_matchInBrackets(hkXmlLexAnalyzer* self);
void hkXmlLexAnalyzer_matchOutsideBrackets(hkXmlLexAnalyzer* self);

void hkXmlLexAnalyzer::advance()
{
    hkParserBuffer_lexemeCommit(&unk10);
    if (flags & 1)
        hkXmlLexAnalyzer_matchInBrackets(this);
    else
        hkXmlLexAnalyzer_matchOutsideBrackets(this);
}

// @f4 0x1419eba60  Havok/common/serialize/util/xml/hkXmlLexAnalyzer.cpp:37
namespace ns_hkXmlLexAnalyzer_lexComment {
// Havok 2014.1 hkParserBuffer.h
class hkParserBuffer : public hkReferencedObject
{
	public:

		__forceinline char nextChar()
		{
			if (m_pos >= m_buffer.end())
			{
				// Try reading
				read(MIN_READ_SIZE);
				if (m_pos >= m_buffer.end())
				{
					return 0;
				}
			}
			return *m_pos++;
		}

		int read(int size);

	protected:

		enum { MIN_READ_SIZE = 256 };

		int m_bufferStart;
		int m_lexemeStart;
		char* m_pos;
		hkArray<char> m_buffer;
};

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

	protected:

		Token _lexComment();
		Token _handleError(const char* desc);

		hkParserBuffer m_buffer;
		int m_state;
};

// src: PC_PDB_2019 0x1419eba60
hkXmlLexAnalyzer::Token hkXmlLexAnalyzer::_lexComment()
{
	const char match[] = "-->";
	hk_size_t matched = 0;
	for (;;)
	{
		const char c = m_buffer.nextChar();
		if (c == 0)
		{
			break;
		}
		if (match[matched] == c)
		{
			matched++;
			if (matched == 3)
			{
				return TOKEN_COMMENT;
			}
		}
		else
		{
			matched = 0;
		}
	}
	return _handleError("Badly formed comment");
}
}   // namespace ns_hkXmlLexAnalyzer_lexComment

// @f4 0x1419ebb10  Havok/common/serialize/util/xml/hkXmlLexAnalyzer.cpp:159
namespace ns_hkXmlLexAnalyzer_matchInBrackets {
class hkStreamReader;
class hkParserBuffer : public hkReferencedObject {
public:
  int m_bufferStart, m_lexemeStart;
  char *m_pos;
  hkArray<char> m_buffer;
  hkStreamReader *m_reader;
  int m_row, m_col;
  int read(int);
  void lexemeCommit();
  char getChar() {
    if (m_pos >= m_buffer.end()) {
      read(256);
      if (m_pos >= m_buffer.end())
        return 0;
    }
    return *m_pos++;
  }
  void rewindChar() {
    if (m_pos > m_buffer.begin() + m_lexemeStart)
      --m_pos;
  }
};
class hkXmlLexAnalyzer : public hkReferencedObject {
public:
  enum Token {
    TOKEN_EOF = 5,
    TOKEN_END_BRACKET,
    TOKEN_END_PROCESSING,
    TOKEN_EQUALS = 9,
    TOKEN_SLASH = 11
  };

protected:
  hkParserBuffer m_buffer;
  int m_state;
  Token _matchInBrackets(), _lexWhiteSpace(), _lexIdentifier(),
      _lexQuotedString(), _handleError(const char *);
};
// src: PC_PDB_2019 0x1419ebb10
hkXmlLexAnalyzer::Token hkXmlLexAnalyzer::_matchInBrackets() {
  for (;;) {
    char c = m_buffer.getChar();
    switch (c) {
    case ' ':
    case '\t':
    case '\r':
    case '\n':
      _lexWhiteSpace();
      m_buffer.lexemeCommit();
      break;
    case '?':
      if (m_state & 2) {
        if (m_buffer.getChar() == '>') {
          m_state &= ~3;
          return TOKEN_END_PROCESSING;
        }
        m_buffer.rewindChar();
      }
      break;
    case 0:
      return TOKEN_EOF;
    case '=':
      return TOKEN_EQUALS;
    case '>':
      if (m_state & 2)
        return _handleError("Expecting ?> to close <? section");
      m_state &= ~1;
      return TOKEN_END_BRACKET;
    case '/':
      return TOKEN_SLASH;
    case '"':
      return _lexQuotedString();
    default:
      if ((static_cast<unsigned char>(c - 'a') <= 'z' - 'a') ||
          (static_cast<unsigned char>(c - 'A') <= 'Z' - 'A') || c == '_' ||
          c == ':')
        return _lexIdentifier();
      return _handleError("Unexpected token");
    }
  }
}
}   // namespace ns_hkXmlLexAnalyzer_matchInBrackets

// @f4 0x1419ebd80  Havok/common/serialize/util/xml/hkXmlLexAnalyzer.cpp:128
namespace ns_hkXmlLexAnalyzer_lexText {
// Havok 2014.1 hkParserBuffer.h
class hkParserBuffer : public hkReferencedObject
{
	public:

		__forceinline char nextChar()
		{
			if (m_pos >= m_buffer.end())
			{
				// Try reading
				read(MIN_READ_SIZE);
				if (m_pos >= m_buffer.end())
				{
					return 0;
				}
			}
			return *m_pos++;
		}

		inline void rewindChar()
		{
			if (m_pos > m_buffer.begin() + m_lexemeStart)
			{
				m_pos--;
			}
		}

		int read(int size);

	protected:

		enum { MIN_READ_SIZE = 256 };

		int m_bufferStart;
		int m_lexemeStart;
		char* m_pos;
		hkArray<char> m_buffer;
};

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

	protected:

		__forceinline static hkBool isWhiteSpace(char c) { return c == ' ' || c == '\t' || c == 0xd || c == 0xa; }

		Token _lexText();

		hkParserBuffer m_buffer;
		int m_state;
};

// src: PC_PDB_2019 0x1419ebd80
hkXmlLexAnalyzer::Token hkXmlLexAnalyzer::_lexText()
{
	m_buffer.rewindChar();
	for (;;)
	{
		const char c = m_buffer.nextChar();
		if (c == 0)
		{
			break;
		}
		if (c == '<' || isWhiteSpace(c))
		{
			m_buffer.rewindChar();
			break;
		}
	}
	return TOKEN_TEXT;
}
}   // namespace ns_hkXmlLexAnalyzer_lexText

// @f4 0x1419ebe30  Havok/common/serialize/util/xml/hkXmlLexAnalyzer.cpp:231
namespace ns_hkXmlLexAnalyzer_matchOutsideBrackets {
class hkStreamReader;

// Havok 2014.1 hkParserBuffer.h, hkParserBuffer.inl
class hkParserBuffer : public hkReferencedObject
{
	public:

		hkBool matchAndConsume(const char* text);

		inline char getChar();

		__forceinline char nextChar();

		int read(int size);

	protected:

		enum { MIN_READ_SIZE = 256 };

		int m_bufferStart;
		int m_lexemeStart;
		char* m_pos;
		hkArray<char> m_buffer;
		hkStreamReader* m_reader;
		int m_row;
		int m_col;
};

inline char hkParserBuffer::getChar()
{
	char c = *m_pos;
	if (c == 0)
	{
		read(MIN_READ_SIZE);
		c = *m_pos;
	}
	return c;
}

__forceinline char hkParserBuffer::nextChar()
{
	if (m_pos >= m_buffer.end())
	{
		// Try reading
		read(MIN_READ_SIZE);
		if (m_pos >= m_buffer.end())
		{
			return 0;
		}
	}
	return *m_pos++;
}

// Havok 2014.1 hkXmlLexAnalyzer.h
class hkXmlLexAnalyzer : public hkReferencedObject
{
	public:

		enum
		{
			IN_BRACKETS = 0x1,
			IN_QBLOCK   = 0x2
		};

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

		__forceinline static hkBool __cdecl isWhiteSpace(char c) { return c == ' ' || c == '\t' || c == 0xd || c == 0xa; }

	protected:

		Token _lexComment();
		Token _lexText();
		Token _matchOutsideBrackets();
		Token _lexWhiteSpace();

		hkParserBuffer m_buffer;
		int m_state;
};

// src: PC_PDB_2019 0x1419ebe30
hkXmlLexAnalyzer::Token hkXmlLexAnalyzer::_matchOutsideBrackets()
{
	const char c = m_buffer.nextChar();
	switch (c)
	{
		case 0:
		{
			return TOKEN_EOF;
		}
		case '<':
		{
			if (m_buffer.getChar() == '?')
			{
				m_buffer.nextChar();
				m_state |= IN_BRACKETS | IN_QBLOCK;
				return TOKEN_START_QBLOCK;
			}
			if (m_buffer.matchAndConsume("!--"))
			{
				return _lexComment();
			}
			m_state |= IN_BRACKETS;
			return TOKEN_START_BLOCK;
		}
		default:
		{
			if (isWhiteSpace(c))
			{
				return _lexWhiteSpace();
			}
			return _lexText();
		}
	}
}
}   // namespace ns_hkXmlLexAnalyzer_matchOutsideBrackets

// @f4 0x1419ebf90  Havok/common/serialize/util/xml/hkXmlLexAnalyzer.cpp:64
namespace ns_hkXmlLexAnalyzer_lexQuotedString {
// Havok 2014.1 hkParserBuffer.h
class hkParserBuffer : public hkReferencedObject
{
	public:

		__forceinline char nextChar()
		{
			if (m_pos >= m_buffer.end())
			{
				// Try reading
				read(MIN_READ_SIZE);
				if (m_pos >= m_buffer.end())
				{
					return 0;
				}
			}
			return *m_pos++;
		}

		int read(int size);

	protected:

		enum { MIN_READ_SIZE = 256 };

		int m_bufferStart;
		int m_lexemeStart;
		char* m_pos;
		hkArray<char> m_buffer;
};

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

	protected:

		Token _lexQuotedString();
		Token _handleError(const char* desc);

		hkParserBuffer m_buffer;
		int m_state;
};

// src: PC_PDB_2019 0x1419ebf90
hkXmlLexAnalyzer::Token hkXmlLexAnalyzer::_lexQuotedString()
{
	hkBool escaped = false;
	for (;;)
	{
		const char c = m_buffer.nextChar();
		if (c == 0)
		{
			break;
		}
		if (escaped)
		{
			escaped = false;
		}
		else if (c == '\\')
		{
			escaped = true;
		}
		else if (c == '"')
		{
			return TOKEN_QUOTED_STRING;
		}
	}
	return _handleError("Didn't hit terminating \"");
}
}   // namespace ns_hkXmlLexAnalyzer_lexQuotedString

// @f4 0x1419ec040  Havok/common/serialize/util/xml/hkXmlLexAnalyzer.cpp:272
// _handleError reports a lexical error token to the caller.
int hkXmlLexAnalyzer_handleError(char const* desc) {
    return 12;
}

// @f4 0x1419ec050  Havok/common/serialize/util/xml/hkXmlLexAnalyzer.cpp:96
namespace ns_hkXmlLexAnalyzer_lexIdentifier {
// Havok 2014.1 hkParserBuffer.h
class hkParserBuffer : public hkReferencedObject
{
	public:

		__forceinline char nextChar()
		{
			if (m_pos >= m_buffer.end())
			{
				// Try reading
				read(MIN_READ_SIZE);
				if (m_pos >= m_buffer.end())
				{
					return 0;
				}
			}
			return *m_pos++;
		}

		inline char getChar();

		int read(int size);

	protected:

		enum { MIN_READ_SIZE = 256 };

		int m_bufferStart;
		int m_lexemeStart;
		char* m_pos;
		hkArray<char> m_buffer;
};

// Havok 2014.1 hkParserBuffer.inl
inline char hkParserBuffer::getChar()
{
	char c = *m_pos;
	if (c == 0)
	{
		read(MIN_READ_SIZE);
		c = *m_pos;
	}
	return c;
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

		__forceinline static hkBool __cdecl isLetter(char c) { return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z'); }
		__forceinline static hkBool __cdecl isDigit(char c) { return c >= '0' && c <= '9'; }
		__forceinline static hkBool __cdecl isAlphaNumeric(char c) { return isLetter(c) || isDigit(c); }

	protected:

		Token _lexIdentifier();

		hkParserBuffer m_buffer;
		int m_state;
};

// src: PC_PDB_2019 0x1419ec050
hkXmlLexAnalyzer::Token hkXmlLexAnalyzer::_lexIdentifier()
{
	for (;;)
	{
		const char c = m_buffer.getChar();
		if (isAlphaNumeric(c) || c == '_' || c == ':')
		{
			m_buffer.nextChar();
		}
		else
		{
			return TOKEN_IDENTIFIER;
		}
	}
}
}   // namespace ns_hkXmlLexAnalyzer_lexIdentifier

// @f4 0x1419ec0e0  Havok/common/serialize/util/xml/hkXmlLexAnalyzer.cpp:112
namespace ns_hkXmlLexAnalyzer_lexWhiteSpace {
// Havok 2014.1 hkParserBuffer.h
class hkParserBuffer : public hkReferencedObject
{
	public:

		__forceinline char nextChar()
		{
			if (m_pos >= m_buffer.end())
			{
				// Try reading
				read(MIN_READ_SIZE);
				if (m_pos >= m_buffer.end())
				{
					return 0;
				}
			}
			return *m_pos++;
		}

		inline char getChar();

		int read(int size);

	protected:

		enum { MIN_READ_SIZE = 256 };

		int m_bufferStart;
		int m_lexemeStart;
		char* m_pos;
		hkArray<char> m_buffer;
};

// Havok 2014.1 hkParserBuffer.inl
inline char hkParserBuffer::getChar()
{
	char c = *m_pos;
	if (c == 0)
	{
		read(MIN_READ_SIZE);
		c = *m_pos;
	}
	return c;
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

		__forceinline static hkBool __cdecl isLetter(char c) { return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z'); }
		__forceinline static hkBool __cdecl isDigit(char c) { return c >= '0' && c <= '9'; }
		__forceinline static hkBool __cdecl isAlphaNumeric(char c) { return isLetter(c) || isDigit(c); }

	protected:

		Token _lexWhiteSpace();

		hkParserBuffer m_buffer;
		int m_state;
};

// src: PC_PDB_2019 0x1419ec0e0
hkXmlLexAnalyzer::Token hkXmlLexAnalyzer::_lexWhiteSpace()
{
	for (;;)
	{
		const char c = m_buffer.getChar();
		if (c == ' ' || c == '\t' || c == '\n' || c == '\r')
		{
			m_buffer.nextChar();
		}
		else
		{
			return TOKEN_WHITESPACE;
		}
	}
}
}   // namespace ns_hkXmlLexAnalyzer_lexWhiteSpace

// @f4 0x1419ec170  Havok/common/serialize/util/xml/hkXmlLexAnalyzer.h:16
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkXmlLexAnalyzer_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x1419ec1c0
namespace ns_hkXmlLexAnalyzer_scalar_deleting_dtor {
void hkParserBuffer_dtor(void* self);

extern char hkBaseObject_vftable;
extern DWORD hkMemoryRouter_s_memoryRouter;

struct hkMemoryAllocator {
    virtual void unk00();
    virtual void blockAlloc();
    virtual void blockFree(void* ptr, uint32_t size);
};

struct TlsBlock {
    char pad00[0x58];
    hkMemoryAllocator* allocator;
};

struct hkXmlLexAnalyzer {
    void* vtable;
    char pad08[0x2];
    uint16_t size0a;
};

hkXmlLexAnalyzer* hkXmlLexAnalyzer_scalar_deleting_dtor(hkXmlLexAnalyzer* self, int flags)
{
    hkParserBuffer_dtor((char*)self + 0x10);
    self->vtable = &hkBaseObject_vftable;

    if (flags & 1)
    {
        uint32_t size = 0x58;
        if (self->size0a != 0xffff)
            size = self->size0a;

        TlsBlock* tls = (TlsBlock*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        hkMemoryAllocator* allocator = tls->allocator;
        allocator->blockFree(self, size);
    }

    return self;
}
}   // namespace ns_hkXmlLexAnalyzer_scalar_deleting_dtor

// @f4 0x1419ec240  Havok/common/serialize/util/xml/hkParserBuffer.inl:11
extern void hkParserBuffer_read(uint64_t, uint64_t);

char hkParserBuffer_getChar(int64_t self)
{
  char pos;

  pos = **(char * *)&((fields::hkParserBuffer *)self)->m_pos;
  if (pos == '\0') {
    hkParserBuffer_read((uint64_t)(self), (uint64_t)(0x100));
    pos = **(char * *)&((fields::hkParserBuffer *)self)->m_pos;
  }
  return pos;
}

// @f4 0x1419ec2c0  Havok/common/serialize/util/xml/hkParserBuffer.inl:60
struct hkParserBuffer {
    uint8_t unk00[0x18];
    const uint8_t* m_pos;
    uint8_t* m_buffer_m_data;
    int32_t m_buffer_m_size;
    uint8_t nextChar();
};

void hkParserBuffer_read(hkParserBuffer* reader, int32_t count);

uint8_t hkParserBuffer::nextChar()
{
    if (m_pos >= m_buffer_m_data + m_buffer_m_size)
    {
        hkParserBuffer_read(this, 0x100);
        if (m_pos >= m_buffer_m_data + m_buffer_m_size)
            return 0;
    }

    uint8_t value = *m_pos;
    m_pos++;
    return value;
}
