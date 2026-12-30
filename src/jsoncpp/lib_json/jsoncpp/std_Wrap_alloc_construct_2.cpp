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

namespace std
{
    template <class Allocator>
    struct _Wrap_alloc;

    template <>
    struct _Wrap_alloc<allocator<Json::Reader::StructuredError> > : allocator<Json::Reader::StructuredError>
    {
        template <class U, class V>
        void construct(Json::Reader::StructuredError* _Ptr, V&& _V0);
    };

    template <>
    void _Wrap_alloc<allocator<Json::Reader::StructuredError> >::construct<Json::Reader::StructuredError, Json::Reader::StructuredError>(
        Json::Reader::StructuredError* _Ptr, Json::Reader::StructuredError&& _V0)
    {
        ::new (_Ptr) Json::Reader::StructuredError(_V0);
    }
}
