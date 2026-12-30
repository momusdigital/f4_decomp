#include "f4_common.h"
#include <deque>

// src: PDB 1.10.155
extern "C" void operator_delete_BGSAIWorldLocation(void* block);

namespace Json {
namespace OurReader {
    enum TokenType {
        tokenEndOfStream = 0
    };

    struct Token {
        TokenType type_;
        const char* start_;
        const char* end_;
    };

    struct MyString {
        union {
            char _Buf[16];
            char* _Ptr;
        } _Bx;
        size_t _Mysize;
        size_t _Myres;

        ~MyString() {
            if (this->_Myres >= 16) {
                operator_delete_BGSAIWorldLocation(this->_Bx._Ptr);
            }
            this->_Myres = 15;
            this->_Mysize = 0;
            this->_Bx._Buf[0] = 0;
        }
    };

    struct ErrorInfo {
        Token token_;
        MyString message_;
        const char* extra_;
    };
}
}

// src: PDB 1.10.155
template void std::deque<Json::OurReader::ErrorInfo>::pop_back();
