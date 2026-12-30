#include "f4_common.h"
#include <memory>
#include <new>
#include <string>

// src: PC_PDB_2019 0x1414868b0
// std::_Wrap_alloc<std::allocator<Json::PathArgument> >::construct<Json::PathArgument,Json::PathArgument&>

namespace Json
{

class PathArgument
{
public:
    enum Kind
    {
        nullValue,
        arrayIndex,
        key
    };

    std::string key_;
    unsigned int index_;
    Kind kind_;
};

} // namespace Json

namespace std {

// Explicit specialization giving the allocator wrapper a simple construct member template.
template<>
struct _Wrap_alloc<allocator<Json::PathArgument> >
{
    template<class U, class V>
    void construct(U* _Ptr, V& _V0)
    {
        new (_Ptr) U(_V0);
    }
};

} // namespace std

template void std::_Wrap_alloc<std::allocator<Json::PathArgument> >::construct<Json::PathArgument, Json::PathArgument&>(Json::PathArgument* _Ptr, Json::PathArgument& _V0);
