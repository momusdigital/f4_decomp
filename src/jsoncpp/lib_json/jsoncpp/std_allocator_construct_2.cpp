#include "f4_common.h"
#include <map>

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

            bool operator<(const CZString& other) const;

            const char* cstr_;
            int index_;
        };

        Value(const Value& other);
        ~Value();

        void* value_;
        int type_;
    };
}

typedef std::pair<const Json::Value::CZString, Json::Value> JsonPair;
typedef std::_Tree_node<JsonPair, void*> JsonNode;

// src: PC_PDB_2019 0x141485bc0 (std::allocator<...>::construct, MSVC 2012 <xmemory0>)
template void std::allocator<JsonNode>::construct<JsonPair, std::pair<Json::Value::CZString, Json::Value> >(JsonPair* _Ptr, std::pair<Json::Value::CZString, Json::Value>&& _V0);
