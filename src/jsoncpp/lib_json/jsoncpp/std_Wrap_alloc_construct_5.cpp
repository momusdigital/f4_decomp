#include "f4_common.h"
#include <string>
#include <new>
#include <xmemory>

namespace Json
{
enum Kind
{
    kind_unknown = 0
};

class PathArgument
{
public:
    std::string key_;
    unsigned int index_;
    Kind kind_;
};
}

// src: PC_PDB_2019 0x141486a00
template void std::_Wrap_alloc<std::allocator<Json::PathArgument> >::construct<Json::PathArgument, Json::PathArgument const&>(Json::PathArgument*, Json::PathArgument const&);

void use_wrap(std::_Wrap_alloc<std::allocator<Json::PathArgument> >* a, Json::PathArgument* _Ptr, Json::PathArgument const& _V0)
{
    a->construct(_Ptr, _V0);
}
