// Functions of Havok/physics/physics/base/threadsafetycheck/hknpThreadSafetyCheck in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <windows.h>
#include <xmmintrin.h>
#include "shared/CriticalSection.h"

// @f4 0x1414b2500  Havok/physics/physics/base/threadsafetycheck/hknpThreadSafetyCheck.cpp:33
namespace ns_hknpThreadSafetyCheck_acquireReadAccess {
class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    unsigned int m_state;
    unsigned char pad04[0x4];
    CRITICAL_SECTION m_criticalSection;
    unsigned char m_enabled;
    unsigned char pad31[0x7];
};

extern char str_Base_ThreadSafetyCheck_hknpThreadSafetyC[];
extern char str_Cannot_acquire_read_access_while_a_diffe[];
extern char str_Reader_overflow_Too_many_concurrent_recu[];
extern void* imp_EnterCriticalSection;
unsigned int hkThread_getMyThreadId();
void hkErrStream_ctor(void* context, void* buffer, unsigned int size);
void hkOstream_operator_shl_char_2(void* context, const char* message);
int hkError_messageError(unsigned int code, void* buffer, const void* tag, unsigned int line);
void hkErrStream_dtor(void* context);

// src: PC_PDB_2019 0x1414b2500
void hknpThreadSafetyCheck::acquireReadAccess()
{
    unsigned char buffer2[0x200];
    unsigned char buffer1[0x200];
    unsigned char context1[0x18];
    unsigned char context2[0x18];

    if (m_enabled == 0)
        return;
    EnterCriticalSection(&m_criticalSection);

    struct StateVal { unsigned int v; } oldState = { m_state };
    unsigned int shifted = oldState.v >> 8;
    if (shifted != 0xffffff && shifted != (hkThread_getMyThreadId() & 0xffffff))
    {
        hkErrStream_ctor(context1, buffer1, 0x200);
        hkOstream_operator_shl_char_2(context1, str_Cannot_acquire_read_access_while_a_diffe);
        if (hkError_messageError(0x7dfc5de7, buffer1, str_Base_ThreadSafetyCheck_hknpThreadSafetyC, 0x2e) != 0)
            __debugbreak();
        hkErrStream_dtor(context1);
    }

    m_state = (m_state & ~0x1fu) | ((m_state + 1) & 0x1fu);
    if ((m_state & 0x1fu) <= (oldState.v & 0x1fu))
    {
        hkErrStream_ctor(context2, buffer2, 0x200);
        hkOstream_operator_shl_char_2(context2, str_Reader_overflow_Too_many_concurrent_recu);
        if (hkError_messageError(0x5aa5c7a4, buffer2, str_Base_ThreadSafetyCheck_hknpThreadSafetyC, 0x34) != 0)
            __debugbreak();
        hkErrStream_dtor(context2);
    }

    LeaveCriticalSection(&m_criticalSection);
}
}   // namespace ns_hknpThreadSafetyCheck_acquireReadAccess

// @f4 0x1414b2700  Havok/physics/physics/base/threadsafetycheck/hknpThreadSafetyCheck.cpp:83
namespace ns_hknpThreadSafetyCheck_acquireWriteAccess {
// src: PC_PDB_2019 0x1414b2700
class hknpThreadSafetyCheck
{
public:
    class State
    {
    public:
        State() {}
        explicit State(unsigned int v) : m_all(v) {}
        operator unsigned int() const { return m_all; }
        unsigned int getNumReaders() const { return m_numReaders; }
        unsigned int getNumWriters() const { return m_numWriters; }
        unsigned int getWriterThreadId() const { return m_writerThreadId; }
        void incNumWriters() { ++m_numWriters; }
    private:
        union
        {
            unsigned int m_all;
            struct
            {
                unsigned int m_numReaders : 5;
                unsigned int m_numWriters : 3;
                unsigned int m_writerThreadId : 24;
            };
        };
    };

    void acquireWriteAccess();

private:
    State m_state;                    // 00
    __declspec(align(8)) unsigned char m_criticalSection[40];   // 08: hkCriticalSection
    hkBool m_enabled;                 // 30
};

extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void*);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void*);
extern char str_Cannot_acquire_write_access_while_any_th[];
extern char str_Base_ThreadSafetyCheck_hknpThreadSafetyC[];
extern char str_Cannot_acquire_write_access_while_a_diff[];

extern "C" void hkErrStream_ctor(hkErrStream*, void*, int);
extern "C" void hkErrStream_dtor(hkErrStream*);
extern "C" hkErrStream& hkOstream_operator_shl_char_2(hkErrStream&, const char*);
extern "C" uint64_t hkThread_getMyThreadId(void);
extern "C" int hkError_messageError(int, const char*, const char*, int);

void hknpThreadSafetyCheck::acquireWriteAccess()
{
    if (!m_enabled)
        return;

    EnterCriticalSection(m_criticalSection);

    char b1[0x200];
    char b2[0x200];
    char b3[0x200];
    unsigned char os1[0x18];
    unsigned char os2[0x18];
    unsigned char os3[0x18];

    State state = m_state;
    if (state.getNumReaders() != 0)
    {
        hkErrStream* ostr = (hkErrStream*)os3;
        hkErrStream_ctor(ostr, b1, 0x200);
        hkOstream_operator_shl_char_2(*ostr, str_Cannot_acquire_write_access_while_any_th);
        if (hkError_messageError(0x34bea5d5, b1, str_Base_ThreadSafetyCheck_hknpThreadSafetyC, 0x60))
            __debugbreak();
        hkErrStream_dtor(ostr);
    }

    unsigned int writer = state.getWriterThreadId();
    if (writer != 0xffffff)
    {
        if (writer != ((unsigned int)hkThread_getMyThreadId() & 0xffffff))
        {
            hkErrStream* ostr = (hkErrStream*)os2;
            hkErrStream_ctor(ostr, b2, 0x200);
            hkOstream_operator_shl_char_2(*ostr, str_Cannot_acquire_write_access_while_a_diff);
            if (hkError_messageError(0x1ef3f6c, b2, str_Base_ThreadSafetyCheck_hknpThreadSafetyC, 0x64))
                __debugbreak();
            hkErrStream_dtor(ostr);
        }
    }

    unsigned int oldNumWriters = state.getNumWriters();
    m_state.incNumWriters();
    if (!(m_state.getNumWriters() > oldNumWriters))
    {
        hkErrStream* ostr = (hkErrStream*)os1;
        hkErrStream_ctor(ostr, b3, 0x200);
        hkOstream_operator_shl_char_2(*ostr, "Writer overflow. Too many recursive writes?");
        if (hkError_messageError(0x189408ef, b3, str_Base_ThreadSafetyCheck_hknpThreadSafetyC, 0x6a))
            __debugbreak();
        hkErrStream_dtor(ostr);
    }

    unsigned int threadId = (unsigned int)hkThread_getMyThreadId();
    m_state = State((threadId << 8) | (unsigned char)m_state);
    LeaveCriticalSection(m_criticalSection);
}
}   // namespace ns_hknpThreadSafetyCheck_acquireWriteAccess

// @f4 0x1414b28c0  Havok/physics/physics/base/threadsafetycheck/hknpThreadSafetyCheck.cpp:115
namespace ns_hknpThreadSafetyCheck_releaseWriteAccess {
extern const char str_Base_ThreadSafetyCheck_hknpThreadSafetyC[];
extern const char str_Cannot_release_write_access_from_a_diffe[];
extern const char str_Writer_underflow_Mismatched_acquireWrite[];

extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void*);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void*);

uint64_t hkThread_getMyThreadId();
extern "C" void hkErrStream_ctor(void*, void*, int);
void hkOstream_operator_shl_char_2(void*, const char*);
extern "C" int hkError_messageError(int, void*, const char*, int);
extern "C" void hkErrStream_dtor(void*);

class hknpThreadSafetyCheck
{
public:
    void releaseWriteAccess();

private:
    struct State
    {
        uint32_t readers : 5;
        uint32_t writers : 3;
        uint32_t threadId : 24;
    };

    State m_state;
    CriticalSection m_criticalSection;
    uint8_t m_enabled;
};

void hknpThreadSafetyCheck::releaseWriteAccess()
{
    unsigned char assertBuf[512];
    unsigned char ostr[24];
    unsigned char countAssertBuf[512];
    unsigned char countOstr[24];

    if (m_enabled != 0)
    {
        EnterCriticalSection(&m_criticalSection);
        const State oldState = m_state;
        const uint32_t threadId = static_cast<uint32_t>(hkThread_getMyThreadId()) & 0xffffffu;
        if (oldState.threadId != threadId)
        {
            hkErrStream_ctor(ostr, assertBuf, 0x200);
            hkOstream_operator_shl_char_2(ostr, str_Cannot_release_write_access_from_a_diffe);
            if (hkError_messageError(0x4d7aa6c0, assertBuf, str_Base_ThreadSafetyCheck_hknpThreadSafetyC, 0x80) != 0)
                __debugbreak();
            hkErrStream_dtor(ostr);
        }

        --m_state.writers;
        if (m_state.writers >= oldState.writers)
        {
            hkErrStream_ctor(countOstr, countAssertBuf, 0x200);
            hkOstream_operator_shl_char_2(countOstr, str_Writer_underflow_Mismatched_acquireWrite);
            if (hkError_messageError(0x263a518c, countAssertBuf, str_Base_ThreadSafetyCheck_hknpThreadSafetyC, 0x86) != 0)
                __debugbreak();
            hkErrStream_dtor(countOstr);
        }

        if (m_state.writers == 0)
            m_state.threadId = 0xffffffu;
        LeaveCriticalSection(&m_criticalSection);
    }
}
}   // namespace ns_hknpThreadSafetyCheck_releaseWriteAccess

// @f4 0x1414b2a10  Havok/physics/physics/base/threadsafetycheck/hknpThreadSafetyCheck.cpp:146
// src: PC_PDB_2019 0x1414b2a10  hknpThreadSafetyCheck::setEnabled
struct hknpThreadSafetyCheck
{
    uint8_t pad0[0x30];      // 0x00
    uint8_t enabled;          // 0x30
    void setEnabled(bool enabled);
};

void hknpThreadSafetyCheck::setEnabled(bool enabled)
{
    this->enabled = enabled;
}

// @f4 0x1414b2a20  Havok/common/base/thread/criticalsection/win32/hkWin32CriticalSection.inl:17
extern void (*imp_DeleteCriticalSection)(void);

void hkCriticalSection_dtor(void)
{
    imp_DeleteCriticalSection();
    return;
}

// @f4 0x1414b2a30  Havok/physics/physics/base/threadsafetycheck/hknpThreadSafetyCheck.h:91
struct Object;
struct Object2;

struct Object
{
    int m0; // +0x0
};

struct Object2
{
    int m0; // +0x0
};


Object2* hknpThreadSafetyCheck_State_operator_assign(Object2* apArg1, Object* apArg2)
{
    apArg1->m0 = apArg2->m0;
    return apArg1;
}

// @f4 0x1414b2a40  Havok/common/base/types/hkbasedefs.h:303
namespace BSHavokErrorStuff {
bool BSHavokErrorIsTrue();

// src: PC_PDB_2019 0x1414b2a40
bool BSHavokErrorIsTrue()
{
    return true;
}
}

// @f4 0x1414b2a50  Havok/common/base/thread/criticalsection/win32/hkWin32CriticalSection.inl:36
extern void (*imp_EnterCriticalSection)(void);

void hkCriticalSection_enter(void)
{
    imp_EnterCriticalSection();
    return;
}

// @f4 0x1414b2a60  Havok/physics/physics/base/threadsafetycheck/hknpThreadSafetyCheck.h:79
extern uint64_t hkThread_getMyThreadId(void);

uint32_t hknpThreadSafetyCheck_getThreadId(void)
{
  uint32_t myThreadId;

  myThreadId = (uint32_t)hkThread_getMyThreadId();
  return myThreadId & 0xffffff;
}
