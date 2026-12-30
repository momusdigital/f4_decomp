// Functions of Havok/behavior/internal/hkbScriptGeneratorInternal in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkbContext.h"
#include <new>
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include <intrin.h>
#include "havok_base.h"
#include "shared/hkbEvent.h"
#include "hkbGeneratorOutput.h"

// @f4 0x141fd3b10  Havok/behavior/internal/hkbScriptGeneratorInternal.cpp:37
namespace ns_hkbScriptGenerator_activate {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMonitorStream_m_instance;
extern const char str_Ot[];
extern const char str_Et[];

extern "C" int callLua(uint64_t generatorState, void* data, unsigned int state,
                             const hkbContext& context, uint64_t a, uint64_t b, float c);

class hkMonitorStream
{
public:
    struct TimerCommand
    {
        void setTime() { m_time0 = static_cast<uint32_t>(__rdtsc()); }
        const char* m_commandAndMonitor;
        uint32_t m_time0;
        uint32_t m_pad;
    };

    struct TimerCommandWithData
    {
        void setTime() { m_time0 = static_cast<uint32_t>(__rdtsc()); }
        const char* m_commandAndMonitor;
        uint32_t m_time0;
        uint32_t m_pad;
        void* m_data;
    };

    static hkMonitorStream& getInstance() { return *static_cast<hkMonitorStream*>(TlsGetValue(hkMonitorStream_m_instance)); }
    bool memoryAvailable() const { return m_end < m_capacityMinus16; }

    void endTimer(const char* name)
    {
        if (memoryAvailable())
        {
            TimerCommand* h = reinterpret_cast<TimerCommand*>(m_end);
            h->m_commandAndMonitor = name;
            h->setTime();
            m_end = reinterpret_cast<char*>(h + 1);
        }
    }

    char* m_start;
    char* m_end;
    char* m_capacity;
    char* m_capacityMinus16;
};

class hkbScriptGenerator
{
public:
    virtual void activate(const hkbContext& context);

    void beginMonitor(const char* name)
    {
        hkMonitorStream::TimerCommandWithData* h = reinterpret_cast<hkMonitorStream::TimerCommandWithData*>(
            hkMonitorStream::getInstance().m_end);
        h->m_commandAndMonitor = name;
        uint64_t state = *reinterpret_cast<uint64_t*>(reinterpret_cast<char*>(this) + 0x38);
        h->m_data = reinterpret_cast<void*>(state & ~1ui64);
        uint32_t stamp = static_cast<uint32_t>(__rdtsc());
        unsigned long index = hkMonitorStream_m_instance;
        h += 1;
        (h - 1)->m_time0 = stamp;
        void* tls = TlsGetValue(index);
        *reinterpret_cast<char**>(reinterpret_cast<char*>(tls) + 8) = reinterpret_cast<char*>(h);
    }
};

// src: PC_PDB_2019 0x141fd3b10
void hkbScriptGenerator::activate(const hkbContext& context)
{
    hkMonitorStream& stream = hkMonitorStream::getInstance();
    if (stream.memoryAvailable())
    {
        hkMonitorStream::TimerCommand* h = reinterpret_cast<hkMonitorStream::TimerCommand*>(stream.m_end);
        h->m_commandAndMonitor = "TthkbScriptGenerator::activate";
        h->setTime();
        stream.m_end = reinterpret_cast<char*>(h + 1);
    }

    if (hkMonitorStream::getInstance().memoryAvailable())
    {
        beginMonitor(str_Ot);
    }

    char* self = reinterpret_cast<char*>(this);
    uint64_t state = *reinterpret_cast<uint64_t*>(self + 0x38);
    unsigned int value = *reinterpret_cast<unsigned int*>(self + 0xb8);
    *reinterpret_cast<unsigned int*>(self + 0xb8) = callLua(
        state & ~1ui64, self + 0x90, value, context, 0ui64, 0ui64, 0.0f);

    hkMonitorStream::getInstance().endTimer(str_Et);
    hkMonitorStream::getInstance().endTimer(str_Et);
}
}   // namespace ns_hkbScriptGenerator_activate

// @f4 0x141fd3c70  Havok/behavior/internal/hkbScriptGeneratorInternal.cpp:49
namespace ns_hkbScriptGenerator_deactivate {
class hkMonitorStream;
extern hkThreadLocalData<hkMonitorStream *> hkMonitorStream_m_instance;
extern const char str_Et[];
class hkMonitorStream {
public:
    struct Command { const char *m_command; };
    struct TimerCommand : Command {
        unsigned m_time0, m_time1;
    };
    struct TimerBeginObjectNameCommand : TimerCommand { const char *m_objectName; };
    hkPadSpu<char *> m_start, m_end, m_capacity, m_capacityMinus16;
    hkBool m_isBufferAllocatedOnTheHeap;
    static hkMonitorStream &getInstance() {
        return *hkMonitorStream_m_instance.getData();
    }
    void timer(const char *label) {
        if (m_end < m_capacityMinus16) {
            TimerCommand *command = reinterpret_cast<TimerCommand *>(m_end.val());
            command->m_command = label;
            command->m_time0 = static_cast<unsigned>(__rdtsc());
            m_end = reinterpret_cast<char *>(command + 1);
        }
    }
};


extern const char str_Ot[];
class hkbLuaBase {
public:
    class LuaOptions {
    public:
        const char *m_script, *m_rootPath;
        const hkbContext *m_context;
        hkbGeneratorOutput *m_output;
        const hkbEvent *m_event;
        void *m_queryInterface;
        float m_timestep;
        int m_refId;
        unsigned m_internalData;
        const char *m_callerName;
        LuaOptions(const hkbContext *);
    };
    static int unloadScript(const LuaOptions *);
};
int callLua(const char *, const hkStringPtr &, int, const hkbContext &, hkbGeneratorOutput *, const hkbEvent *, float);
class hkbGenerator;
class hkbScriptGenerator {
    char m_nodeState[0x30];
    hkStringPtr m_name;
    char m_generatorState[0x48];
    hkbGenerator* m_child;
    hkStringPtr m_onActivateScript;
    hkStringPtr m_onPreUpdateScript;
    hkStringPtr m_onGenerateScript;
    hkStringPtr m_onHandleEventScript;
    hkStringPtr m_onDeactivateScript;
    int m_refOnActivate;
    int m_refOnPreUpdate;
    int m_refOnGenerate;
    int m_refOnHandleEvent;
    int m_refOnDeactivate;
    float m_timeStep;
public:
    virtual void deactivate(const hkbContext &);
};

// src: PC_PDB_2019 0x141fd3c70
void hkbScriptGenerator::deactivate(const hkbContext &context) {
    hkMonitorStream::getInstance().timer("TthkbScriptGenerator::deactivate");
    hkMonitorStream &monitor = hkMonitorStream::getInstance();
    if (monitor.m_end < monitor.m_capacityMinus16) {
        hkMonitorStream::TimerBeginObjectNameCommand *cmd = reinterpret_cast<hkMonitorStream::TimerBeginObjectNameCommand *>(hkMonitorStream::getInstance().m_end.val());
        cmd->m_command = str_Ot;
        cmd->m_objectName = m_name.cString();
        unsigned time = static_cast<unsigned>(__rdtsc());
        const unsigned long slot = hkMonitorStream_m_instance.m_slotID;
        cmd->m_time0 = time;
        static_cast<hkMonitorStream *>(TlsGetValue(slot))->m_end = reinterpret_cast<char *>(cmd + 1);
    }
    m_refOnDeactivate = callLua(m_name.cString(), m_onDeactivateScript, m_refOnDeactivate, context, 0, 0, 0.0f);
    hkbLuaBase::LuaOptions options(&context);
    options.m_internalData = 0x7344ee80;
    options.m_script = m_onActivateScript.cString();
    options.m_refId = m_refOnActivate;
    m_refOnActivate = hkbLuaBase::unloadScript(&options);
    options.m_script = m_onPreUpdateScript.cString();
    options.m_refId = m_refOnPreUpdate;
    m_refOnPreUpdate = hkbLuaBase::unloadScript(&options);
    options.m_script = m_onGenerateScript.cString();
    options.m_refId = m_refOnGenerate;
    m_refOnGenerate = hkbLuaBase::unloadScript(&options);
    options.m_script = m_onHandleEventScript.cString();
    options.m_refId = m_refOnHandleEvent;
    m_refOnHandleEvent = hkbLuaBase::unloadScript(&options);
    options.m_script = m_onDeactivateScript.cString();
    options.m_refId = m_refOnDeactivate;
    m_refOnDeactivate = hkbLuaBase::unloadScript(&options);
    hkMonitorStream::getInstance().timer(str_Et);
    hkMonitorStream::getInstance().timer(str_Et);
}
}   // namespace ns_hkbScriptGenerator_deactivate

// @f4 0x141fd3ec0  Havok/behavior/internal/hkbScriptGeneratorInternal.cpp:103
namespace ns_hkbScriptGenerator_handleEvent {
class hkMonitorStream;
extern hkThreadLocalData<hkMonitorStream *> hkMonitorStream_m_instance;
extern const char str_Et[];
class hkMonitorStream {
public:
    struct Command { const char *m_command; };
    struct TimerCommand : Command {
        unsigned m_time0, m_time1;
    };
    struct TimerBeginObjectNameCommand : TimerCommand { const char *m_objectName; };
    hkPadSpu<char *> m_start, m_end, m_capacity, m_capacityMinus16;
    hkBool m_isBufferAllocatedOnTheHeap;
    static hkMonitorStream &getInstance() {
        return *hkMonitorStream_m_instance.getData();
    }
    void timer(const char *label) {
        if (m_end < m_capacityMinus16) {
            TimerCommand *command = reinterpret_cast<TimerCommand *>(m_end.val());
            command->m_command = label;
            command->m_time0 = static_cast<unsigned>(__rdtsc());
            m_end = reinterpret_cast<char *>(command + 1);
        }
    }
};


extern const char str_Ot[];
class hkbLuaBase {
public:
    class LuaOptions {
    public:
        const char *m_script, *m_rootPath;
        const hkbContext *m_context;
        hkbGeneratorOutput *m_output;
        const hkbEvent *m_event;
        void *m_queryInterface;
        float m_timestep;
        int m_refId;
        unsigned m_internalData;
        const char *m_callerName;
        LuaOptions(const hkbContext *);
    };
    static int unloadScript(const LuaOptions *);
};
int callLua(const char *, const hkStringPtr &, int, const hkbContext &, hkbGeneratorOutput *, const hkbEvent *, float);
class hkbGenerator;
class hkbScriptGenerator {
    char m_nodeState[0x30];
    hkStringPtr m_name;
    char m_generatorState[0x48];
    hkbGenerator* m_child;
    hkStringPtr m_onActivateScript;
    hkStringPtr m_onPreUpdateScript;
    hkStringPtr m_onGenerateScript;
    hkStringPtr m_onHandleEventScript;
    hkStringPtr m_onDeactivateScript;
    int m_refOnActivate;
    int m_refOnPreUpdate;
    int m_refOnGenerate;
    int m_refOnHandleEvent;
    int m_refOnDeactivate;
    float m_timeStep;
public:
    virtual void handleEvent(const hkbContext &, hkbEvent);
};

// src: PC_PDB_2019 0x141fd3ec0
void hkbScriptGenerator::handleEvent(const hkbContext &context, hkbEvent e) {
    hkMonitorStream::getInstance().timer("TthkbScriptGenerator::preUpdate");
    hkMonitorStream &monitor = hkMonitorStream::getInstance();
    if (monitor.m_end < monitor.m_capacityMinus16) {
        hkMonitorStream::TimerBeginObjectNameCommand *cmd = reinterpret_cast<hkMonitorStream::TimerBeginObjectNameCommand *>(hkMonitorStream::getInstance().m_end.val());
        cmd->m_command = str_Ot;
        cmd->m_objectName = m_name.cString();
        unsigned time = static_cast<unsigned>(__rdtsc());
        const unsigned long slot = hkMonitorStream_m_instance.m_slotID;
        cmd->m_time0 = time;
        static_cast<hkMonitorStream *>(TlsGetValue(slot))->m_end = reinterpret_cast<char *>(cmd + 1);
    }
    m_refOnHandleEvent = callLua(m_name.cString(), m_onHandleEventScript, m_refOnHandleEvent, context, 0, &e, 0.0f);
    hkMonitorStream::getInstance().timer(str_Et);
    hkMonitorStream::getInstance().timer(str_Et);
}
}   // namespace ns_hkbScriptGenerator_handleEvent

// @f4 0x141fd4030  Havok/behavior/internal/hkbScriptGeneratorInternal.cpp:118
namespace ns_hkbScriptGenerator_generate {
class hkMonitorStream;
// hkMonitorStream::m_instance
extern hkThreadLocalData<hkMonitorStream*> hkMonitorStream_m_instance;

// src: Havok (hkMonitorStream)
class hkMonitorStream
{
public:
    struct Command
    {
        const char* m_commandAndMonitor;
    };

    struct TimerCommand : public Command
    {
        void setTime() { m_time0 = (unsigned int)__rdtsc(); }

        unsigned int m_time0;
    };

    struct TimerBeginObjectNameCommand : public TimerCommand
    {
        const char* m_objectName;
    };

    static hkMonitorStream& getInstance() { return *hkMonitorStream_m_instance.getData(); }

    char* getEnd() { return m_end; }
    void setEnd(char* ptr) { m_end = ptr; }
    bool memoryAvailable() const { return m_end < m_capacityMinus16; }

    // HK_TIMER_BEGIN / HK_TIMER_END
    void timerCommand(const char* name)
    {
        if (memoryAvailable())
        {
            TimerCommand* h = reinterpret_cast<TimerCommand*>(m_end);
            h->m_commandAndMonitor = name;
            h->setTime();
            m_end = (char*)(h + 1);
        }
    }

    char* m_start;              // 00
    char* m_end;                // 08
    char* m_capacity;           // 10
    char* m_capacityMinus16;    // 18
};



// src: PC_PDB_2019 (hkbGeneratorOutputUtils)
class hkbGeneratorOutputUtils
{
public:
    static void copyGeneratorOutput(const hkbGeneratorOutput& from, hkbGeneratorOutput& to);
};

// src: Havok (hkbBindable)
class hkbVariableBindingSet;
class hkbBindable : public hkReferencedObject
{
public:
    hkbVariableBindingSet* m_variableBindingSet;         // 10
    void* m_cachedBindables;            // 18
    int m_cachedBindablesSize;          // 20
    int m_cachedBindablesCapacity;      // 24
    bool m_areBindablesCached;          // 28
    bool m_hasEnableChanged;            // 29
};

// src: Havok (hkbNode, reduced)
class hkbNode : public hkbBindable
{
public:
    // hkStringPtr::cString(): the name pointer without the ownership flag in bit 0
    const char* getName() const { return reinterpret_cast<const char*>(m_name & ~hkUlong(1)); }

    hkUlong m_userData;         // 30
    hkUlong m_name;             // 38 hkStringPtr (string pointer, ownership flag in bit 0)
    char m_nodeData[0x48];      // 40
};

// src: Havok (hkbGenerator)
class hkbGenerator : public hkbNode
{
};

// file-local Lua call helper of hkbScriptGeneratorInternal.cpp
int callLua(const char* nodeName, const hkUlong& script, int scriptRef, const hkbContext& context,
                  const hkbGeneratorOutput* output, const hkbEvent* evt, float timeStep);

// src: PC_PDB_2019 (hkbScriptGenerator)
class hkbScriptGenerator : public hkbGenerator
{
public:
    virtual void generate(const hkbContext& context, const hkbGeneratorOutput** activeChildrenOutput, hkbGeneratorOutput& output,
                          float timeOffset) const;

    hkbGenerator* m_child;                          // 88
    hkUlong m_onActivateScript;               // 90
    hkUlong m_onPreUpdateScript;              // 98
    hkUlong m_onGenerateScript;               // a0
    hkUlong m_onHandleEventScript;            // a8
    hkUlong m_onDeactivateScript;             // b0
    int m_refOnActivate;                    // b8
    int m_refOnPreUpdate;                   // bc
    mutable int m_refOnGenerate;            // c0
    int m_refOnHandleEvent;                 // c4
    int m_refOnDeactivate;                  // c8
    float m_timeStep;                       // cc
};

// src: PC_PDB_2019 0x141fd4030
void hkbScriptGenerator::generate(const hkbContext& context, const hkbGeneratorOutput** activeChildrenOutput,
                                  hkbGeneratorOutput& output, float timeOffset) const
{
    hkMonitorStream::getInstance().timerCommand("TthkbScriptGenerator::generate");
    if (hkMonitorStream::getInstance().memoryAvailable())
    {
        hkMonitorStream::TimerBeginObjectNameCommand* __restrict h =
            reinterpret_cast<hkMonitorStream::TimerBeginObjectNameCommand*>(hkMonitorStream::getInstance().getEnd());
        h->m_commandAndMonitor = "Ot";
        h->m_objectName = getName();
        h->setTime();
        hkMonitorStream::getInstance().setEnd(reinterpret_cast<char*>(h + 1));
    }

    if (&output != activeChildrenOutput[0])
        hkbGeneratorOutputUtils::copyGeneratorOutput(*activeChildrenOutput[0], output);

    m_refOnGenerate = callLua(getName(), m_onGenerateScript, m_refOnGenerate, context, &output, 0, m_timeStep);

    hkMonitorStream::getInstance().timerCommand("Et");
    hkMonitorStream::getInstance().timerCommand("Et");
}
}   // namespace ns_hkbScriptGenerator_generate

// @f4 0x141fd41d0  Havok/behavior/internal/hkbScriptGeneratorInternal.cpp:89
namespace ns_hkbScriptGenerator_preUpdate {
class hkMonitorStream;
extern hkThreadLocalData<hkMonitorStream *> hkMonitorStream_m_instance;
extern const char str_Et[];
class hkMonitorStream {
public:
    struct Command { const char *m_command; };
    struct TimerCommand : Command {
        unsigned m_time0, m_time1;
    };
    struct TimerBeginObjectNameCommand : TimerCommand { const char *m_objectName; };
    hkPadSpu<char *> m_start, m_end, m_capacity, m_capacityMinus16;
    hkBool m_isBufferAllocatedOnTheHeap;
    static hkMonitorStream &getInstance() {
        return *hkMonitorStream_m_instance.getData();
    }
    void timer(const char *label) {
        if (m_end < m_capacityMinus16) {
            TimerCommand *command = reinterpret_cast<TimerCommand *>(m_end.val());
            command->m_command = label;
            command->m_time0 = static_cast<unsigned>(__rdtsc());
            m_end = reinterpret_cast<char *>(command + 1);
        }
    }
};


extern const char str_Ot[];
class hkbLuaBase {
public:
    class LuaOptions {
    public:
        const char *m_script, *m_rootPath;
        const hkbContext *m_context;
        hkbGeneratorOutput *m_output;
        const hkbEvent *m_event;
        void *m_queryInterface;
        float m_timestep;
        int m_refId;
        unsigned m_internalData;
        const char *m_callerName;
        LuaOptions(const hkbContext *);
    };
    static int unloadScript(const LuaOptions *);
};
int callLua(const char *, const hkStringPtr &, int, const hkbContext &, hkbGeneratorOutput *, const hkbEvent *, float);
class hkbGenerator;
class hkbScriptGenerator {
    char m_nodeState[0x30];
    hkStringPtr m_name;
    char m_generatorState[0x48];
    hkbGenerator* m_child;
    hkStringPtr m_onActivateScript;
    hkStringPtr m_onPreUpdateScript;
    hkStringPtr m_onGenerateScript;
    hkStringPtr m_onHandleEventScript;
    hkStringPtr m_onDeactivateScript;
    int m_refOnActivate;
    int m_refOnPreUpdate;
    int m_refOnGenerate;
    int m_refOnHandleEvent;
    int m_refOnDeactivate;
    float m_timeStep;
public:
    virtual void preUpdate(const hkbContext &, float);
};

// src: PC_PDB_2019 0x141fd41d0
void hkbScriptGenerator::preUpdate(const hkbContext &context, float timestep) {
    hkMonitorStream::getInstance().timer("TthkbScriptGenerator::preUpdate");
    hkMonitorStream &monitor = hkMonitorStream::getInstance();
    if (monitor.m_end < monitor.m_capacityMinus16) {
        hkMonitorStream::TimerBeginObjectNameCommand *cmd = reinterpret_cast<hkMonitorStream::TimerBeginObjectNameCommand *>(hkMonitorStream::getInstance().m_end.val());
        cmd->m_command = str_Ot;
        cmd->m_objectName = m_name.cString();
        unsigned time = static_cast<unsigned>(__rdtsc());
        const unsigned long slot = hkMonitorStream_m_instance.m_slotID;
        cmd->m_time0 = time;
        static_cast<hkMonitorStream *>(TlsGetValue(slot))->m_end = reinterpret_cast<char *>(cmd + 1);
    }
    m_timeStep = timestep;
    m_refOnPreUpdate = callLua(m_name.cString(), m_onPreUpdateScript, m_refOnPreUpdate, context, 0, 0, timestep);
    hkMonitorStream::getInstance().timer(str_Et);
    hkMonitorStream::getInstance().timer(str_Et);
}
}   // namespace ns_hkbScriptGenerator_preUpdate

// @f4 0x141fd4340  Havok/behavior/internal/hkbScriptGeneratorInternal.cpp:21
namespace ns_callLua {
class hkbContext;
// src: PC_PDB_2019 0x141fd4340
extern "C" void hkbLuaBase_LuaOptions_ctor(void* self, void* context);
extern "C" int hkbLuaBase_callLua(void* options, bool a, bool b);
struct Options {
    uint64_t flags;   // +0
    uint8_t pad[0x10];
    uint64_t p5;      // +0x18
    uint64_t p6;      // +0x20
    uint8_t pad2[8];
    float f7;         // +0x30
    uint32_t n3;      // +0x34
    uint32_t pConst;  // +0x38
    void* self;       // +0x40
};
uint32_t callLua(void* callerName, uint64_t* script, int refId, void* context, uint64_t output, uint64_t event, float timestep)
{
    Options options;
    hkbLuaBase_LuaOptions_ctor(&options, context);
    options.flags = *script & ~1ULL;
    options.p5 = output;
    options.p6 = event;
    options.f7 = timestep;
    options.n3 = refId;
    options.pConst = 0x7344ee80u;
    options.self = callerName;
    return hkbLuaBase_callLua(&options, true, false);
}
}   // namespace ns_callLua
