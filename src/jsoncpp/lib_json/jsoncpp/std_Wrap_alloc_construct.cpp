#include "f4_common.h"
#include <string>
#include <new>

namespace Json
{
    class Value
    {
    public:
        class CZString
        {
        public:
            CZString(const CZString& other);
            ~CZString();
            char data[16];
        };
        Value(const Value& other);
        char data[40];
    };
}

namespace std
{
    template <class T, class P> struct _Tree_node;

    template <class Allocator>
    struct _Wrap_alloc;

    template <>
    struct _Wrap_alloc<allocator<_Tree_node<pair<const Json::Value::CZString, Json::Value>, void*> > >
        : allocator<_Tree_node<pair<const Json::Value::CZString, Json::Value>, void*> >
    {
        template <class U, class V>
        void construct(U* _Ptr, V&& _V0);
    };

    // src: PC_PDB_2019 0x141485b70
    template <>
    void _Wrap_alloc<allocator<_Tree_node<pair<const Json::Value::CZString, Json::Value>, void*> > >::construct<pair<const Json::Value::CZString, Json::Value>, pair<Json::Value::CZString, Json::Value> >(
        pair<const Json::Value::CZString, Json::Value>* _Ptr, pair<Json::Value::CZString, Json::Value>&& _V0)
    {
        ::new (_Ptr) pair<const Json::Value::CZString, Json::Value>(_V0);
    }
}
