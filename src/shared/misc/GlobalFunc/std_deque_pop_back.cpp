#include "f4_common.h"
#include <deque>

namespace Json
{
    class Reader
    {
    public:
        class ErrorInfo
        {
        public:
            ~ErrorInfo();
            char data[0x40];
        };
    };
}

// src: PC_PDB_2019 0x1401d26c0
template void std::deque<Json::Reader::ErrorInfo, std::allocator<Json::Reader::ErrorInfo> >::pop_back();
