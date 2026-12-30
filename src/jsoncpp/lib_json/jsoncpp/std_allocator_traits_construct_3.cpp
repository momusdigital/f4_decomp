#include "f4_common.h"
#include <memory>
#include <string>

namespace Json
{
    class PathArgument
    {
    public:
        enum Kind
        {
            first,
            index,
            key,
            null
        };

        std::string key_;
        unsigned int index_;
        Kind kind_;
    };
}

// src: PC_PDB_2019 0x141486990
// std::allocator_traits<std::allocator<Json::PathArgument>>::construct<Json::PathArgument, Json::PathArgument&>
namespace std
{
    template<>
    template<>
    void allocator_traits<allocator<Json::PathArgument>>::construct<Json::PathArgument, Json::PathArgument&>(
        allocator<Json::PathArgument>& _Al, Json::PathArgument* _Ptr, Json::PathArgument& _V0)
    {
        ::new (_Ptr) Json::PathArgument(_V0);
    }
}
