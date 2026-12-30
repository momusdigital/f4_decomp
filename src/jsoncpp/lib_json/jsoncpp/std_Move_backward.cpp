#include <deque>
#include <string>

namespace Json {
    typedef const char* Location;

    // src: PC_PDB_2019 (class names); layout from jsoncpp's reader (public source)
    class OurReader {
    public:
        enum TokenType {
            tokenEndOfStream = 0
        };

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

typedef std::deque<Json::OurReader::ErrorInfo>::iterator ErrorInfoIterator;

// src: PC_PDB_2019 0x141484b70
template ErrorInfoIterator std::_Move_backward(ErrorInfoIterator _First, ErrorInfoIterator _Last, ErrorInfoIterator _Dest);
