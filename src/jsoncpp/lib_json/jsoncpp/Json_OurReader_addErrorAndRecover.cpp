// src: PC_PDB_2019 0x14148f640
// src: jsoncpp 1.6.2 src/lib_json/json_reader.cpp (OurReader::addErrorAndRecover, recoverFromError inlined)
#include "f4_common.h"
#include <string>
#include <memory>

namespace Json {
class OurReader {
public:
  enum TokenType { tokenEndOfStream = 0 };
  class Token {
  public:
    TokenType type_;
    const char* start_;
    const char* end_;
  };
  class ErrorInfo {
  public:
    Token token_;
    std::string message_;
    const char* extra_;
  };
  bool addErrorAndRecover(const std::string& message, Token& token, TokenType skipUntilToken);
private:
  bool readToken(Token& token);
  bool addError(const std::string& message, Token& token, const char* extra = 0);
  char unused0_[0x28];
  char errors_[0x28];
};
}
namespace std {
template <class T, class A = allocator<T> > class deque;
template <> class deque<Json::OurReader::ErrorInfo, allocator<Json::OurReader::ErrorInfo> > {
public:
  size_t size() const { return mysize_; }
  void resize(size_t newsize);
private:
  void* proxy_;
  void* map_;
  size_t mapsize_;
  size_t myoff_;
  size_t mysize_;
};
}
namespace Json {
bool OurReader::addErrorAndRecover(const std::string& message, Token& token, TokenType skipUntilToken) {

  addError(message, token);
  int errorCount = int(((std::deque<ErrorInfo>*)errors_)->size());
  Token skip;
  for (;;) {
    if (!readToken(skip))
      ((std::deque<ErrorInfo>*)errors_)->resize(errorCount);
    if (skip.type_ == skipUntilToken || skip.type_ == tokenEndOfStream)
      break;
  }
  ((std::deque<ErrorInfo>*)errors_)->resize(errorCount);
  return false;
}
}
