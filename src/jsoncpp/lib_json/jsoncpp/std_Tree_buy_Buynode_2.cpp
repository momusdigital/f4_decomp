// src: PC_PDB_2019 0x141482f60
#include "f4_common.h"
#include <xtree>

namespace Json {
class Value {
public:
    class CZString {
    public:
        void* _p;
        size_t _n;
        CZString(const CZString&);
        ~CZString();
    };
    void* _p;
    char _pad[32];
    Value(const Value&);
    ~Value();
};
}

typedef std::pair<const Json::Value::CZString, Json::Value> MyVal;
typedef std::pair<Json::Value::CZString, Json::Value> MyValArg;
typedef std::_Tree_buy<MyVal, std::allocator<MyVal> > Buy;

template<>
Buy::_Nodeptr Buy::_Buynode0();

template Buy::_Nodeptr Buy::_Buynode<MyValArg>(MyValArg&&);
