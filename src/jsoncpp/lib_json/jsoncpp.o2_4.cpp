// Functions of jsoncpp/lib_json/jsoncpp in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x141494ee0  jsoncpp/src/lib_json/jsoncpp.cpp:3776
namespace ns_Json_Value_end_jsoncpp {
struct Self
{
    void** m_pField0;   // 0x00
    int8_t m_iField8;   // 0x08
};

struct Result
{
    void*   m_pField0;  // 0x00
    uint8_t m_uField8;  // 0x08
};

Result* Json_Value_end_jsoncpp(Self* self, Result* out)
{
    int v = self->m_iField8;
    if (v == 6 || v == 7)
    {
        void** p = self->m_pField0;
        if (p)
        {
            out->m_pField0 = *p;
            out->m_uField8 = 0;
            return out;
        }
    }
    out->m_pField0 = NULL;
    uint8_t* slot = &out->m_uField8;
    *slot = 1;
    return out;
}
}   // namespace ns_Json_Value_end_jsoncpp

// @f4 0x141494f20  jsoncpp/src/lib_json/jsoncpp.cpp:3750
namespace ns_Json_Value_end_jsoncpp_2 {
// The result object: a pointer plus a status byte.  src: reasoned name
struct Result {
    void* m_pField00;    // +0x00
    uint8_t m_ucField08; // +0x08
};

// The source object.  src: reasoned name
struct Self {
    void* m_pField00;   // +0x00
    int8_t m_cField08;  // +0x08
};

// Fills the result from the source, or marks it as failed.
// src: reasoned name
//
// The two-equality spelling makes cl emit `add eax,-6; cmp eax,1; ja`, and
// the byte-store pointer is what schedules the return pointer between the two
// fail stores.
Result* Json_Value_end_jsoncpp_2(Self* self, Result* pResult)
{
    int iValue = self->m_cField08;

    if (iValue == 6 || iValue == 7) {
        void* pValue = self->m_pField00;
        if (!pValue)
            goto fail;

        pResult->m_pField00 = *(void**)pValue;
        pResult->m_ucField08 = 0;
        return pResult;
    }

fail:
    pResult->m_pField00 = 0;
    uint8_t* pSlot = &pResult->m_ucField08;
    *pSlot = 1;
    return pResult;
}
}   // namespace ns_Json_Value_end_jsoncpp_2

// @f4 0x141494f60  VC/xtree:1591
// The pair that is copied out.
struct Pair
{
    void* first;
    void* second;
};

extern "C" Pair* std_Tree_Eqrange(void* key, void* temporary, void* extra);

// Looks the pair up and copies it to the output.
extern "C" Pair* std_Tree_equal_range(void* key, Pair* out, void* extra)
{
    unsigned char temporary[16];
    Pair* found = std_Tree_Eqrange(key, temporary, extra);
    void* first = found->first;
    void* second = found->second;
    out->second = second;
    out->first = first;
    return out;
}

// @f4 0x141494f90  VC/xtree:1508
struct TreeNode
{
    TreeNode* left;
    TreeNode* parent;
    TreeNode* right;
    char color;
    char isNil;
};

struct TreeIterator
{
    TreeNode* node;

    TreeIterator() : node(0) {}
    TreeIterator(TreeNode* value) : node(value) {}

    bool operator==(const TreeIterator& other) const
    {
        return node == other.node;
    }

    bool operator!=(const TreeIterator& other) const
    {
        return node != other.node;
    }

    TreeIterator& operator++()
    {
        if (node->isNil)
            return *this;
        if (!node->right->isNil)
        {
            node = leftmost(node->right);
        }
        else
        {
            TreeNode* parent;
            while (!(parent = node->parent)->isNil && node == parent->right)
                node = parent;
            node = parent;
        }
        return *this;
    }

    static TreeNode* leftmost(TreeNode* start)
    {
        while (!start->left->isNil)
            start = start->left;
        return start;
    }
    TreeIterator operator++(int)
    {
        TreeIterator previous = *this;
        ++*this;
        return previous;
    }
};

struct Tree
{
    TreeNode* head;
    size_t count;

    void std_Tree_Erase_Json(TreeNode* node);
    TreeIterator std_Tree_erase_Tmap_traits_Json_Value_jsoncpp_2(TreeIterator position);
    TreeIterator std_Tree_erase_Tmap_traits_Json_Value_jsoncpp(TreeIterator first, TreeIterator last);
};

// Erases the range [first, last) of a tree and returns the iterator after it.
TreeIterator Tree::std_Tree_erase_Tmap_traits_Json_Value_jsoncpp(TreeIterator first, TreeIterator last)
{
    if (first.node == head->left && last.node == head)
    {
        std_Tree_Erase_Json(head->parent);
        head->parent = head;
        head->left = head;
        head->right = head;
        count = 0;
        return TreeIterator(head->left);
    }
    while (first != last)
        std_Tree_erase_Tmap_traits_Json_Value_jsoncpp_2(first++);
    return first;
}

// @f4 0x14149bb70  jsoncpp/src/lib_json/jsoncpp.cpp:1482
namespace ns_Json_OurReader_readComment {
// src: PC_PDB_2019 0x14149bb70
// src: jsoncpp 1.6.2 src/lib_json/json_reader.cpp (OurReader::readComment)

namespace Json {
enum CommentPlacement { commentBefore = 0, commentAfterOnSameLine, commentAfter };
class OurReader {
public:
  typedef char Char;
  typedef const Char* Location;
  bool readComment();
private:
  Char getNextChar() {
    if (current_ == end_) return 0;
    return *current_++;
  }
  bool readCStyleComment() {
    while (current_ != end_) {
      Char c = getNextChar();
      if (c == '*' && *current_ == '/')
        break;
    }
    return getNextChar() == '/';
  }
  bool readCppStyleComment() {
    while (current_ != end_) {
      Char c = getNextChar();
      if (c == 10)
        break;
      if (c == 13) {
        if (current_ != end_ && *current_ == 10)
          getNextChar();
        break;
      }
    }
    return true;
  }
  void addComment(Location begin, Location end, CommentPlacement placement);
  char unused_[0x70];
  Location begin_;
  Location end_;
  Location current_;
  Location lastValueEnd_;
  char unused2_[0x38];
  bool collectComments_;
};

static bool containsNewLine(OurReader::Location begin, OurReader::Location end) {
  for (; begin < end; ++begin)
    if (*begin == 10 || *begin == 13)
      return true;
  return false;
}

bool OurReader::readComment() {
  Location commentBegin = current_ - 1;
  Char c = getNextChar();
  bool successful = false;
  if (c == '*')
    successful = readCStyleComment();
  else if (c == '/')
    successful = readCppStyleComment();
  if (!successful)
    return false;

  if (collectComments_) {
    CommentPlacement placement = commentBefore;
    if (lastValueEnd_ && !containsNewLine(lastValueEnd_, commentBegin)) {
      if (c != '*' || !containsNewLine(commentBegin, current_))
        placement = commentAfterOnSameLine;
    }

    addComment(commentBegin, current_, placement);
  }
  return true;
}
}
}   // namespace ns_Json_OurReader_readComment

// @f4 0x14149bcb0  jsoncpp/src/lib_json/jsoncpp.cpp:518
namespace ns_Json_Reader_readComment {
// src: PC_PDB_2019 0x14149bcb0
// src: jsoncpp 1.6.2 src/lib_json/json_reader.cpp (Reader::readComment)

namespace Json {
enum CommentPlacement { commentBefore = 0, commentAfterOnSameLine, commentAfter };
class Reader {
public:
  typedef char Char;
  typedef const Char* Location;
  bool readComment();
private:
  Char getNextChar() {
    if (current_ == end_) return 0;
    return *current_++;
  }
  bool readCStyleComment() {
    while (current_ != end_) {
      Char c = getNextChar();
      if (c == '*' && *current_ == '/')
        break;
    }
    return getNextChar() == '/';
  }
  bool readCppStyleComment() {
    while (current_ != end_) {
      Char c = getNextChar();
      if (c == 10)
        break;
      if (c == 13) {
        if (current_ != end_ && *current_ == 10)
          getNextChar();
        break;
      }
    }
    return true;
  }
  void addComment(Location begin, Location end, CommentPlacement placement);
  char unused_[0x70];
  Location begin_;
  Location end_;
  Location current_;
  Location lastValueEnd_;
  char unused2_[0x2c];
  bool collectComments_;
};

static bool containsNewLine(Reader::Location begin, Reader::Location end) {
  for (; begin < end; ++begin)
    if (*begin == 10 || *begin == 13)
      return true;
  return false;
}

bool Reader::readComment() {
  Location commentBegin = current_ - 1;
  Char c = getNextChar();
  bool successful = false;
  if (c == '*')
    successful = readCStyleComment();
  else if (c == '/')
    successful = readCppStyleComment();
  if (!successful)
    return false;

  if (collectComments_) {
    CommentPlacement placement = commentBefore;
    if (lastValueEnd_ && !containsNewLine(lastValueEnd_, commentBegin)) {
      if (c != '*' || !containsNewLine(commentBegin, current_))
        placement = commentAfterOnSameLine;
    }

    addComment(commentBegin, current_, placement);
  }
  return true;
}
}
}   // namespace ns_Json_Reader_readComment

// @f4 0x14149be90  jsoncpp/src/lib_json/jsoncpp.cpp:1542
namespace ns_Json_OurReader_readNumber {
// src: PC_PDB_2019 0x14149be90
// src: jsoncpp 1.6.2 src/lib_json/json_reader.cpp (OurReader::readNumber)

namespace Json {
class OurReader {
public:
  void readNumber();
private:
  char unused_[0x70];
  const char* begin_;
  const char* end_;
  const char* current_;
};

void OurReader::readNumber() {
  const char *p = current_;
  char c = '0';
  while (c >= '0' && c <= '9')
    c = (current_ = p) < end_ ? *p++ : 0;
  if (c == '.') {
    c = (current_ = p) < end_ ? *p++ : 0;
    while (c >= '0' && c <= '9')
      c = (current_ = p) < end_ ? *p++ : 0;
  }
  if (c == 'e' || c == 'E') {
    c = (current_ = p) < end_ ? *p++ : 0;
    if (c == '+' || c == '-')
      c = (current_ = p) < end_ ? *p++ : 0;
    while (c >= '0' && c <= '9')
      c = (current_ = p) < end_ ? *p++ : 0;
  }
}
}
}   // namespace ns_Json_OurReader_readNumber

// @f4 0x14149bf60  jsoncpp/src/lib_json/jsoncpp.cpp:597
// Json::Reader::readNumber  // src: PDB 1.10.155
struct JsonReaderNumber
{
	char pad0[0x78];
	const char* end_;
	const char* current_;
};

void Json_Reader_readNumber(JsonReaderNumber* self)
{
	const char* current = self->current_;
	const char* end;
	char i;

	for (i = '0'; i >= '0'; i = *current++)
	{
		if (i > '9')
			break;
		self->current_ = current;
		if (current >= self->end_)
			return;
	}

	if (i == '.')
	{
		self->current_ = current;
		end = self->end_;
		if (current >= end)
			return;
		for (i = *current++; i >= '0'; i = *current++)
		{
			if (i > '9')
				break;
			self->current_ = current;
			if (current >= end)
				return;
		}
	}

	if (((unsigned char)(i - 'E') & 0xdf) == 0)
	{
		end = self->end_;
		self->current_ = current;
		if (current >= end)
			return;
		i = *current++;
		if ((i == '+') || (i == '-'))
		{
			self->current_ = current;
			if (current >= end)
				return;
			i = *current++;
		}
		if (i < '0')
			return;
		for (; i >= '0'; i = *current++)
		{
			if (i > '9')
				return;
			self->current_ = current;
			if (current >= end)
				return;
		}
	}
}

// @f4 0x14149d0f0  jsoncpp/src/lib_json/jsoncpp.cpp:1563
namespace ns_Json_OurReader_readString {
// src: PC_PDB_2019 0x14149d0f0
// src: jsoncpp 1.6.2 src/lib_json/json_reader.cpp (OurReader::readString)

namespace Json {
class OurReader {
public:
  typedef char Char;
  bool readString();
private:
  Char getNextChar();
  char unused_[0x70];
  const char* begin_;
  const char* end_;
  const char* current_;
  const char* lastValueEnd_;
};

OurReader::Char OurReader::getNextChar() {
  if (current_ == end_) return 0;
  return *current_++;
}

bool OurReader::readString() {
  Char c = 0;
  while (current_ != end_) {
    c = getNextChar();
    if (c == 0x5c)
      getNextChar();
    else if (c == '"')
      break;
  }
  return c == '"';
}
}
}   // namespace ns_Json_OurReader_readString

// @f4 0x14149d140  jsoncpp/src/lib_json/jsoncpp.cpp:619
namespace ns_Json_Reader_readString {
// src: PC_PDB_2019 0x14149d140
// src: jsoncpp 1.6.2 src/lib_json/json_reader.cpp (Reader::readString)

namespace Json {
class Reader {
public:
  typedef char Char;
  bool readString();
private:
  Char getNextChar();
  char unused_[0x70];
  const char* begin_;
  const char* end_;
  const char* current_;
  const char* lastValueEnd_;
};

Reader::Char Reader::getNextChar() {
  if (current_ == end_) return 0;
  return *current_++;
}

bool Reader::readString() {
  Char c = 0;
  while (current_ != end_) {
    c = getNextChar();
    if (c == 0x5c)
      getNextChar();
    else if (c == '"')
      break;
  }
  return c == '"';
}
}
}   // namespace ns_Json_Reader_readString

// @f4 0x14149d190  jsoncpp/src/lib_json/jsoncpp.cpp:1576
namespace ns_Json_OurReader_readStringSingleQuote {
// src: PC_PDB_2019 0x14149d190
// src: jsoncpp 1.6.2 src/lib_json/json_reader.cpp (OurReader::readStringSingleQuote)

namespace Json {
class OurReader {
public:
  typedef char Char;
  bool readStringSingleQuote();
private:
  Char getNextChar();
  char unused_[0x70];
  const char* begin_;
  const char* end_;
  const char* current_;
  const char* lastValueEnd_;
};

OurReader::Char OurReader::getNextChar() {
  if (current_ == end_) return 0;
  return *current_++;
}

bool OurReader::readStringSingleQuote() {
  Char c = 0;
  while (current_ != end_) {
    c = getNextChar();
    if (c == 0x5c)
      getNextChar();
    else if (c == 0x27)
      break;
  }
  return c == 0x27;
}
}
}   // namespace ns_Json_OurReader_readStringSingleQuote

// @f4 0x14149d1e0  jsoncpp/src/lib_json/jsoncpp.cpp:1384
namespace ns_Json_OurReader_readToken {
// Json::OurReader::readToken  // src: PDB 1.10.155

struct OurFeatures  // src: PDB 1.10.155
{
    bool allowComments_;
    bool strictRoot_;
    bool allowDroppedNullPlaceholders_;
    bool allowNumericKeys_;
    bool allowSingleQuotes_;
    bool failIfExtra_;
    bool rejectDupKeys_;
    int stackLimit_;
};

struct Token  // src: PDB 1.10.155
{
    enum TokenType  // src: PDB 1.10.155
    {
        tokenEndOfStream = 0,
        tokenObjectBegin,
        tokenObjectEnd,
        tokenArrayBegin,
        tokenArrayEnd,
        tokenString,
        tokenNumber,
        tokenTrue,
        tokenFalse,
        tokenNull,
        tokenArraySeparator,
        tokenMemberSeparator,
        tokenComment,
        tokenError
    };

    TokenType type_;
    const char* start_;
    const char* end_;
};

struct OurReader  // src: PDB 1.10.155
{
    char nodesPad[0x78];
    const char* end_;
    const char* current_;
    const char* lastValueEnd_;
    void* lastValue_;
    char commentsBeforePad[0x24];
    OurFeatures features_;
    bool collectComments_;

    void skipSpaces();
    char getNextChar();

    // The keyword literals sit one byte after a NUL marker in the image, so the
    // comparison reads the characters that follow pattern[0].
    bool match(const char* pattern, int patternLength)
    {
        if (end_ - current_ < patternLength)
            return false;
        int index = patternLength;
        while (index--)
            if (current_[index] != pattern[index + 1])
                return false;
        current_ += patternLength;
        return true;
    }
    char readToken(Token* token);
};

extern "C" const char str_json_rue[];  // NUL marker, then "rue"
extern "C" const char String2_part[];  // NUL marker, then "alse"
extern "C" const char str_json_ull[];  // NUL marker, then "ull"

bool Json_OurReader_readComment(OurReader*);   // readComment
void Json_OurReader_readNumber(OurReader*);   // readNumber
bool Json_OurReader_readString(OurReader*);   // readString
bool Json_OurReader_readStringSingleQuote(OurReader*);   // readStringSingleQuote

void OurReader::skipSpaces()
{
    while (current_ != end_)
    {
        char c = *current_;
        if (c == ' ' || c == '\t' || c == '\r' || c == '\n')
            ++current_;
        else
            break;
    }
}

char OurReader::getNextChar()
{
    if (current_ == end_)
        return 0;
    return *current_++;
}

char OurReader::readToken(Token* token)
{
    skipSpaces();
    token->start_ = current_;
    char c = getNextChar();
    bool ok = true;

    switch (c)
    {
    case '{':
        token->type_ = Token::tokenObjectBegin;
        break;
    case '}':
        token->type_ = Token::tokenObjectEnd;
        break;
    case '[':
        token->type_ = Token::tokenArrayBegin;
        break;
    case ']':
        token->type_ = Token::tokenArrayEnd;
        break;
    case '"':
        token->type_ = Token::tokenString;
        ok = Json_OurReader_readString(this);
        break;
    case '\'':
        if (features_.allowSingleQuotes_)
        {
            token->type_ = Token::tokenString;
            ok = Json_OurReader_readStringSingleQuote(this);
            break;
        }
        // fall through
    case '/':
        token->type_ = Token::tokenComment;
        ok = Json_OurReader_readComment(this);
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
        token->type_ = Token::tokenNumber;
        Json_OurReader_readNumber(this);
        break;
    case 't':
        token->type_ = Token::tokenTrue;
        ok = match(str_json_rue, 3);
        break;
    case 'f':
        token->type_ = Token::tokenFalse;
        ok = match(String2_part, 4);
        break;
    case 'n':
        token->type_ = Token::tokenNull;
        ok = match(str_json_ull, 3);
        break;
    case ',':
        token->type_ = Token::tokenArraySeparator;
        break;
    case ':':
        token->type_ = Token::tokenMemberSeparator;
        break;
    case 0:
        token->type_ = Token::tokenEndOfStream;
        break;
    default:
        ok = false;
        break;
    }

    if (!ok)
        token->type_ = Token::tokenError;
    token->end_ = current_;
    return 1;
}
}   // namespace ns_Json_OurReader_readToken

// @f4 0x14149d4e0  jsoncpp/src/lib_json/jsoncpp.cpp:426
namespace ns_Json_Reader_readToken {
// src: PC_PDB_2019 0x14149d4e0
// src: jsoncpp 1.6.2 src/lib_json/json_reader.cpp (Reader::readToken)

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
  bool readToken(Token& token);
private:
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
};

bool Reader::readToken(Token& token) {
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
}
}   // namespace ns_Json_Reader_readToken
