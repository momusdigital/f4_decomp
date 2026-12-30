#include "f4_common.h"
#include <string>
#include <new>

namespace Json
{
    class Reader
    {
    public:
        struct StructuredError
        {
            uint64_t offset_start;
            uint64_t offset_limit;
            std::string message;
        };
    };
}

// src: PC_PDB_2019 0x1414860e0
template <>
template <>
void std::allocator_traits<std::allocator<Json::Reader::StructuredError> >::construct<Json::Reader::StructuredError, const Json::Reader::StructuredError&>(
    std::allocator<Json::Reader::StructuredError>& _Al, Json::Reader::StructuredError* _Ptr, const Json::Reader::StructuredError& _V0)
{
    ::new (_Ptr) Json::Reader::StructuredError(_V0);
}
