#include "f4_common.h"
#include <string>
#include <new>

namespace Json
{
    class PathArgument
    {
    public:
        enum Kind
        {
            kindNone = 0,
            kindIndex,
            kindKey
        };

        std::string key_;       // 0x00
        unsigned int index_;    // 0x20
        Kind kind_;             // 0x24
    };
}

namespace std
{
    template <class Allocator>
    struct _Wrap_alloc;

    template <>
    struct _Wrap_alloc<allocator<Json::PathArgument> > : allocator<Json::PathArgument>
    {
        template <class U, class V>
        void construct(Json::PathArgument* _Ptr, V&& _V0);
    };

    // src: PC_PDB_2019 0x141486ae0
    template <>
    void _Wrap_alloc<allocator<Json::PathArgument> >::construct<Json::PathArgument, Json::PathArgument>(
        Json::PathArgument* _Ptr, Json::PathArgument&& _V0)
    {
        ::new (_Ptr) Json::PathArgument(_V0);
    }
}
