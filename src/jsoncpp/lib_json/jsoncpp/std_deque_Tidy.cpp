#include "f4_common.h"
#include <deque>
#include <string>

namespace Json
{
    class OurReader
    {
    public:
        struct Token
        {
            int type_;
            const char* start_;
            const char* end_;
        };

        struct ErrorInfo
        {
            Token token_;
            std::string message_;
            const char* extra_;
        };
    };
}

// src: PC_PDB_2019 0x14148ee10
template void std::deque<Json::OurReader::ErrorInfo, std::allocator<Json::OurReader::ErrorInfo> >::_Tidy();
