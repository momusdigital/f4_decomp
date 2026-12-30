// Functions of jsoncpp/lib_json/jsoncpp in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <assert.h>
#include <string>
#include <sstream>
#include <stdlib.h>
#include <vector>
#include <ostream>

// @f4 0x1414a02a0  jsoncpp/src/lib_json/jsoncpp.cpp:416
namespace ns_Json_Reader_skipCommentTokens {
// src: PC_PDB_2019 0x1414a02a0
// src: jsoncpp 1.6.2 src/lib_json/json_reader.cpp (Reader::skipCommentTokens, readToken inlined)

extern const char str_json_rue[];
extern const char String2_part[];
extern const char str_json_ull[];

namespace Json {
class Reader {
public:
  typedef char Char;
  typedef const Char* Location;
  enum TokenType {
    tokenEndOfStream = 0, tokenObjectBegin, tokenObjectEnd, tokenArrayBegin, tokenArrayEnd, tokenString,
    tokenNumber, tokenTrue, tokenFalse, tokenNull, tokenArraySeparator, tokenMemberSeparator, tokenComment, tokenError
  };
  class Token {
  public:
    TokenType type_;
    Location start_;
    Location end_;
  };
  void skipCommentTokens(Token& token);
private:
  bool readToken(Token& token);
  bool readComment();
  void readNumber();
  bool readString();
  void skipSpaces() {
    while (current_ != end_) {
      Char c = *current_;
      if (c == ' ' || c == '\t' || c == '\r' || c == '\n')
        ++current_;
      else
        break;
    }
  }
  bool match(Location pattern, int patternLength) {
    if (end_ - current_ < patternLength)
      return false;
    int index = patternLength;
    while (index--)
      if (current_[index] != pattern[index + 1])
        return false;
    current_ += patternLength;
    return true;
  }
  Char getNextChar() {
    if (current_ == end_)
      return 0;
    return *current_++;
  }
  char unused_[0x78];
  Location end_;
  Location current_;
  char unused2_[0x30];
  bool allowComments_;
};

inline bool Reader::readToken(Token& token) {
  skipSpaces();
  token.start_ = current_;
  Char c = getNextChar();
  bool ok = true;
  switch (c) {
  case '{':
    token.type_ = tokenObjectBegin;
    break;
  case '}':
    token.type_ = tokenObjectEnd;
    break;
  case '[':
    token.type_ = tokenArrayBegin;
    break;
  case ']':
    token.type_ = tokenArrayEnd;
    break;
  case '"':
    token.type_ = tokenString;
    ok = readString();
    break;
  case '/':
    token.type_ = tokenComment;
    ok = readComment();
    break;
  case '0':
  case '1':
  case '2':
  case '3':
  case '4':
  case '5':
  case '6':
  case '7':
  case '8':
  case '9':
  case '-':
    token.type_ = tokenNumber;
    readNumber();
    break;
  case 't':
    token.type_ = tokenTrue;
    ok = match(str_json_rue, 3);
    break;
  case 'f':
    token.type_ = tokenFalse;
    ok = match(String2_part, 4);
    break;
  case 'n':
    token.type_ = tokenNull;
    ok = match(str_json_ull, 3);
    break;
  case ',':
    token.type_ = tokenArraySeparator;
    break;
  case ':':
    token.type_ = tokenMemberSeparator;
    break;
  case 0:
    token.type_ = tokenEndOfStream;
    break;
  default:
    ok = false;
    break;
  }
  if (!ok)
    token.type_ = tokenError;
  token.end_ = current_;
  return true;
}

void Reader::skipCommentTokens(Token& token) {
  if (allowComments_) {
    do {
      readToken(token);
    } while (token.type_ == tokenComment);
  } else {
    readToken(token);
  }
}
}
}   // namespace ns_Json_Reader_skipCommentTokens

// @f4 0x1414a0660  VC/sstream:552
void std_basic_stringbuf_char_std_char_traits_char_std_allocator_char_str(unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned int);

unsigned __int64 std_basic_ostringstream_char_std_char_traits_char_std_allocator_char_str(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3)
{
	std_basic_stringbuf_char_std_char_traits_char_std_allocator_char_str(auiArg0 + 8, auiArg1, auiArg2, auiArg3, 0);
	return auiArg1;
}

// @f4 0x1414a0a40  jsoncpp/src/lib_json/jsoncpp.cpp:4146
#undef NDEBUG

// jsoncpp strnpbrk (src: jsoncpp amalgamation, src/lib_json/jsoncpp.cpp)
const char* Json_strnpbrk(const char* s, const char* accept, size_t n)
{
#line 4147 "src\\lib_json\\jsoncpp.cpp"
	assert((s || !n) && accept);
	const char* const end = s + n;
	for (const char* cur = s; cur < end; ++cur) {
		const int c = *cur;
		for (const char* a = accept; *a; ++a) {
			if (*a == c)
				return cur;
		}
	}
	return 0;
}

// @f4 0x1414a0be0  jsoncpp/src/lib_json/jsoncpp.cpp:2574
namespace ns_Json_throwLogicError {
// src: PC_PDB_2019 0x1414a0be0

namespace Json
{
	void throwLogicError(const std::string& msg)
	{
		std::ostringstream oss;
		oss << msg;
		_wassert(L"false && oss.str().c_str()", L"src\\lib_json\\jsoncpp.cpp", 2578);
		abort();
	}
}
}   // namespace ns_Json_throwLogicError

// @f4 0x1414a0ca0  jsoncpp/src/lib_json/jsoncpp.cpp:2566
namespace ns_Json_throwRuntimeError {
// src: PC_PDB_2019 0x1414a0ca0

namespace Json
{
	void throwRuntimeError(const std::string& msg)
	{
		std::ostringstream oss;
		oss << msg;
		_wassert(L"false && oss.str().c_str()", L"src\\lib_json\\jsoncpp.cpp", 2570);
		abort();
	}
}
}   // namespace ns_Json_throwRuntimeError

// @f4 0x1414a0e60  VC/Stack:132
namespace ns_std_stack_Json_Value_std_deque_Json_Value_std_allocator_Json_Value_top {
// src: PC_PDB_2019 0x1414a0e60
// std::stack<Json::Value *, std::deque<Json::Value *, std::allocator<Json::Value *> > >::top

namespace {
struct Deque;
struct Iterator {
    uint64_t map;
    uint64_t reserved;
    uint64_t index;
};
struct Block {
    uint64_t reserved;
    uint64_t blocks;
    uint64_t count;
};
}

extern "C" {
Iterator* std_deque_Json_Value_std_allocator_Json_Value_end(Deque* self, Iterator* result);
Iterator* std_Deque_iterator_operator_sub(Iterator* self, Iterator* result, long long offset);
}

uint64_t* std_stack_Json_Value_std_deque_Json_Value_std_allocator_Json_Value_top(Deque* self)
{
    Iterator after;
    Iterator end;
    Iterator* const last = std_deque_Json_Value_std_allocator_Json_Value_end(self, &end);
    Iterator* const position = std_Deque_iterator_operator_sub(last, &after, 1);

    uint64_t* block = reinterpret_cast<uint64_t*>(position->map);
    if (block != nullptr) {
        block = reinterpret_cast<uint64_t*>(*block);
    }
    Block* const control = reinterpret_cast<Block*>(block);
    const uint64_t countValue = control->count;
    const uint64_t index = position->index;
    const uint64_t slotIndex = (index >> 1) & (countValue - 1);
    uint64_t** const slots = reinterpret_cast<uint64_t**>(control->blocks);
    uint64_t* const slot = slots[slotIndex];
    return slot + (index & 1);
}
}   // namespace ns_std_stack_Json_Value_std_deque_Json_Value_std_allocator_Json_Value_top

// @f4 0x1414a0f20  jsoncpp/src/lib_json/jsoncpp.cpp:4959
namespace ns_Json_BuiltStyledStreamWriter_unindent {
extern const char str_src_lib_json_jsoncpp_cpp[];
extern const char str_indentString_size_indentat[];
extern "C" __declspec(dllimport) void __cdecl _wassert(const wchar_t* msg, const wchar_t* file, unsigned line);

struct String140262570
{
    String140262570& Append(uint64_t count, char ch);   // std_basic_string_char_std_char_traits_char_std_allocator_char_append_Debris

    union
    {
        char buf[16];
        char* ptr;
    } bx;                       // 0x00
    uint64_t size;              // 0x10
    uint64_t capacity;          // 0x18

    char* Data() { return capacity < 16 ? bx.buf : bx.ptr; }

    void Resize(uint64_t newSize, char ch)
    {
        if (newSize <= size)
        {
            size = newSize;
            Data()[newSize] = 0;
        }
        else
            Append(newSize - size, ch);
    }
};

struct BuiltStyledStreamWriter
{
    char pad00[0x28];
    String140262570 indentString_;       // 0x28
    char pad48[0x18];
    uint64_t indentation___Mysize;              // 0x60
    void unindent();
};

void BuiltStyledStreamWriter::unindent()
{
    if (!(indentString_.size >= indentation___Mysize))
        _wassert((const wchar_t*)str_indentString_size_indentat, (const wchar_t*)str_src_lib_json_jsoncpp_cpp, 0x1360);
    indentString_.Resize(indentString_.size - indentation___Mysize, 0);
}
}   // namespace ns_Json_BuiltStyledStreamWriter_unindent

// @f4 0x1414a0f90  jsoncpp/src/lib_json/jsoncpp.cpp:4679
namespace ns_Json_StyledStreamWriter_unindent {
// src: PC_PDB_2019 0x1414a0f90
// src: jsoncpp 1.6.2 src/lib_json/json_writer.cpp (StyledStreamWriter::unindent)

extern wchar_t str_src_lib_json_jsoncpp_cpp[];
extern wchar_t str_indentString_size_indentat[];
extern void (__cdecl* imp_wassert)(const wchar_t*, const wchar_t*, unsigned int);

namespace Json {
class StyledStreamWriter {
public:
  void unindent();
private:
  std::vector<std::string> childValues_;
  std::ostream* document_;
  std::string indentString_;
  int rightMargin_;
  std::string indentation_;
  bool addChildValues_;
};

void StyledStreamWriter::unindent() {
  if (!(indentString_.size() >= indentation_.size())) imp_wassert(str_indentString_size_indentat, str_src_lib_json_jsoncpp_cpp, 4680);
  indentString_.resize(indentString_.size() - indentation_.size());
}
}
}   // namespace ns_Json_StyledStreamWriter_unindent
