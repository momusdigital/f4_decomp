#include "f4_common.h"
#include <stack>

namespace Json
{
    class Value;
}

namespace std
{
    // src: PC_PDB_2019 0x1401d1410
    template <>
    deque<Json::Value*>::~deque();

    // src: PC_PDB_2019 0x1401d14f0
    template <>
    class stack<Json::Value*>
    {
    public:
        ~stack();

    protected:
        deque<Json::Value*> c;
    };

    stack<Json::Value*>::~stack()
    {
    }
}
