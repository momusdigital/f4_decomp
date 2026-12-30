#include "f4_common.h"

namespace hkbInternal
{
    // Value slot of the Havok Script VM: type tag + payload.
    struct HksObject
    {
        unsigned int t;
        union
        {
            void* ptr;
            float number;
            int boolean;
        } v;
    };

    struct lua_State;

    namespace hks
    {
        enum
        {
            TNIL = 0
        };

        struct ActivationRecord
        {
            HksObject* m_base;
            const void* m_returnPC;
            int m_tailcallDepth;
            unsigned int m_numExpectedReturns;
        };

        class CallStack
        {
        public:
            // Moves the results of a C function call into place and pops its activation record; returns the caller's base.
            // src: PC_PDB_2019 0x141a451c0
            template<int N>
            HksObject* cFunctionReturn(lua_State* L, int nresults);

            ActivationRecord* m_records;
            ActivationRecord* m_lastrecord;
            ActivationRecord* m_current;
            const void* m_current_lua_pc;
            const void* m_hook_return_addr;
            int m_hook_level;
        };

        struct ApiStack
        {
            HksObject* top;
            HksObject* base;
            HksObject* alloc_top;
            HksObject* bottom;
        };
    }

    struct lua_State
    {
        void* m_next;
        void* m_flags;
        void* m_global;
        hks::CallStack m_callStack;
        hks::ApiStack m_apistack;
    };
}

template<int N>
hkbInternal::HksObject* hkbInternal::hks::CallStack::cFunctionReturn(lua_State* s, int numReturnValues)
{
    ActivationRecord* rec = m_current;
    const unsigned int wanted = rec->m_numExpectedReturns;
    const unsigned int numResults = numReturnValues;
    const unsigned int n = (numResults < wanted) ? numResults : wanted;
    const HksObject* src = s->m_apistack.top - numResults;
    HksObject* dst = s->m_apistack.base - 1;
    for (unsigned int i = 0; i < n; ++i)
    {
        dst[i] = src[i];
    }
    HksObject* base = rec->m_base;
    HksObject* top;
    if (wanted != static_cast<unsigned int>(-1))
    {
        HksObject* end = dst + wanted;
        for (HksObject* p = dst + n; p < end; ++p)
        {
            p->t = TNIL;
        }
        top = end;
    }
    else
    {
        top = dst + n;
    }
    s->m_apistack.top = top;
    s->m_apistack.base = base;
    m_current = rec - 1;
    return base;
}

template hkbInternal::HksObject* hkbInternal::hks::CallStack::cFunctionReturn<0>(lua_State* L, int nresults);
