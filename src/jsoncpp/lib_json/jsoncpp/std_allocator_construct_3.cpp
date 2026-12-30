#include "f4_common.h"
#include <memory>
#include <string>

namespace Json {

class Reader {
public:
    struct StructuredError {
        unsigned __int64 offset_start;
        unsigned __int64 offset_limit;
        std::string message;
    };
};

}

// src: PC_PDB_2019 0x141485fc0
template void std::allocator<Json::Reader::StructuredError>::construct<Json::Reader::StructuredError, Json::Reader::StructuredError&>(
    Json::Reader::StructuredError* _Ptr,
    Json::Reader::StructuredError& _V0);
