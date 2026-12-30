// Functions of Havok/behavior/internal/hkbScriptConditionInternal in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <windows.h>
#include <new>
#include "hkbContext.h"

// @f4 0x141ef29b0  Havok/behavior/internal/hkbScriptConditionInternal.cpp:16
extern "C" DWORD hkMonitorStream_m_instance;
extern "C" const char str_Et[];

struct TimerEntry
{
    const char* m_name;
    unsigned int m_low;
    unsigned int m_pad;
};

struct TimerBuf
{
    char pad0[8];
    TimerEntry* m_cur;
    char pad1[8];
    TimerEntry* m_end;
};

static __forceinline void timer_begin(TimerBuf* tls, const char* name)
{
    TimerEntry* cur = tls->m_cur;
    if (cur < tls->m_end)
    {
        cur->m_name = name;
        unsigned long long stamp = __rdtsc();
        cur->m_low = (unsigned int)stamp;
        tls->m_cur = cur + 1;
    }
}


class hkbLuaBase
{
public:
    class LuaOptions
    {
    public:
        LuaOptions(hkbContext const*);
        const char* m_script;
        const char* m_rootPath;
        hkbContext const* m_context;
        void* m_output;
        const void* m_event;
        void* m_queryInterface;
        float m_timestep;
        int m_refId;
        unsigned int m_internalData;
        const char* m_callerName;
    };

    static int callLua(LuaOptions const*, bool, bool*);
};

class hkbScriptCondition
{
public:
    virtual bool isTrue(hkbContext const& context) const;

private:
    char base_data[8];

public:
    void* m_conditionScript;
};

// src: PC_PDB_2019 0x141ef29b0
bool hkbScriptCondition::isTrue(hkbContext const& context) const
{
    TimerBuf* tls = (TimerBuf*)TlsGetValue(hkMonitorStream_m_instance);
    timer_begin(tls, "TthkbScriptCondition::isTrue");

    bool returnValue = true;
    hkbLuaBase::LuaOptions options(&context);
    options.m_script = (const char*)((uintptr_t)m_conditionScript & ~1ull);
    options.m_output = 0;
    options.m_event = 0;
    options.m_timestep = -1.0f;
    options.m_internalData = 0x7344ee80;
    options.m_callerName = "Script Conditional";
    hkbLuaBase::callLua(&options, false, &returnValue);

    tls = (TimerBuf*)TlsGetValue(hkMonitorStream_m_instance);
    timer_begin(tls, str_Et);
    return returnValue;
}
