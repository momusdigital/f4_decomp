#include "f4_common.h"
#include <deque>
// jsoncpp types (public jsoncpp layout; the game links jsoncpp).  src: modding community (Buffout 4 PDB)
#include <string>

namespace Json {
class Value;

class Reader {
public:
    typedef const char* Location;
    enum TokenType { tokenEndOfStream = 0 };
    class Token {
    public:
        TokenType type_;
        Location start_;
        Location end_;
    };
    class ErrorInfo {
    public:
        Token token_;
        std::string message_;
        Location extra_;
    };
};

class OurReader {
public:
    typedef const char* Location;
    enum TokenType { tokenEndOfStream = 0 };
    class Token {
    public:
        TokenType type_;
        Location start_;
        Location end_;
    };
    class ErrorInfo {
    public:
        Token token_;
        std::string message_;
        Location extra_;
    };
};
}
// std::_Deque_iterator<...Json::Value*...>::operator-  // src: modding community (Buffout 4 PDB)
template std::deque<Json::Value*>::iterator std::deque<Json::Value*>::iterator::operator-(std::deque<Json::Value*>::difference_type) const;
