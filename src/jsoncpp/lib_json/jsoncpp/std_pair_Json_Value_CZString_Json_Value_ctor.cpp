#include "f4_common.h"
#include <utility>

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
            const char* cstr_;
            unsigned int index_;
        };
        Value(const Value& other);
        ~Value();
        char data[0x28];
    };
}

// src: PC_PDB_2019 0x1414822c0
template std::pair<Json::Value::CZString, Json::Value>::pair(Json::Value::CZString const& _Val1, Json::Value&& _Val2, void**);
