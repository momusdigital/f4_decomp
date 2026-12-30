#include "f4_common.h"

namespace hkbInternal {

struct HksObject
{
    uint32_t t;
    uint64_t v;
};

struct hksInstruction
{
    uint32_t code;
};

struct lua_State;

namespace hks {

class CallStack
{
public:
    struct ActivationRecord
    {
        HksObject* m_base;              // 0x00
        const hksInstruction* retaddr;  // 0x08
        int16_t m_tailCallDepth;        // 0x10 (HKS ActivationRecord layout, community headers)
        int16_t m_numVarargs;           // 0x12
        int numExpectedReturns;         // 0x14
    };

    template <int N>
    HksObject* functionCall(lua_State* s, int numExpectedReturns, HksObject* function, HksObject* arg_end, const hksInstruction* retaddr);

    void growApiStack(lua_State* s, int n);

private:
    void grow(lua_State* s);

    ActivationRecord* m_records;
    ActivationRecord* m_lastrecord;
    ActivationRecord* m_current;
};

}

struct lua_State
{
    char header[0x18];
    hks::CallStack m_callStack;     // 0x18
    char pad[0x48 - 0x18 - sizeof(hks::CallStack)];
    HksObject* m_base;              // 0x48
    HksObject* m_top;               // 0x50
    HksObject* m_last;              // 0x58
};

namespace hks {

// src: PC_PDB_2019 0x141a45500
template <>
HksObject* CallStack::functionCall<0>(lua_State* s, int numExpectedReturns, HksObject* function, HksObject* arg_end, const hksInstruction* retaddr)
{
    ActivationRecord* rec = m_current + 1;
    if (rec == m_lastrecord)
    {
        grow(s);
        rec = m_current + 1;
    }
    m_current = rec;
    rec->m_base = s->m_top;
    rec->numExpectedReturns = numExpectedReturns;
    rec->m_tailCallDepth = 0;
    rec->m_numVarargs = 0;
    rec->retaddr = retaddr;
    s->m_top = function + 1;
    s->m_base = arg_end;
    if ((int)(s->m_last - arg_end) < 20)
    {
        s->m_callStack.growApiStack(s, 20);
        return s->m_top;
    }
    return function + 1;
}


}
}
