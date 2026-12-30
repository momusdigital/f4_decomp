#include "f4_common.h"
#include <deque>
#include <string>

namespace Json {
class Reader {
public:
    class Token {
        unsigned char storage[24];
    };

    class ErrorInfo {
    public:
        ErrorInfo(const ErrorInfo&);
    private:
        Token token_;
        std::string message_;
        const char* extra_;
    };
};
}

static_assert(sizeof(Json::Reader::ErrorInfo) == 64, "Reader error layout");

// src: PC_PDB_2019 0x14149a9c0
template void std::deque<Json::Reader::ErrorInfo>::push_back(Json::Reader::ErrorInfo const&);

