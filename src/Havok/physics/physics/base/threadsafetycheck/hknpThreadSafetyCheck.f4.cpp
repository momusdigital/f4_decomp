// Functions of Havok/physics/physics/base/threadsafetycheck/hknpThreadSafetyCheck in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include "hkPlanarPrelude.h"
#include <windows.h>

// @f4 0x1414b2460  Havok/physics/physics/base/threadsafetycheck/hknpThreadSafetyCheck.cpp:21
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpThreadSafetyCheck_ctor {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// target: ??0hknpThreadSafetyCheck@@QEAA@XZ
// unit:   -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuPhysics/Physics/hknpPhysics.h -Gd -TP
// source: Havok/Physics/Physics/Base/ThreadSafetyCheck/hknpThreadSafetyCheck.cpp (submit form: comments, line map and layout checks left out; full header: hklayout.h)
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif
extern const char str_Base_ThreadSafetyCheck_hknpThreadSafetyC[];
struct _LIST_ENTRY;
struct _RTL_CRITICAL_SECTION;
struct _RTL_CRITICAL_SECTION_DEBUG;
class hkCriticalSection;
class hknpThreadSafetyCheck;
struct _RTL_CRITICAL_SECTION
{
	_RTL_CRITICAL_SECTION_DEBUG* DebugInfo;
	long LockCount;
	long RecursionCount;
	void* OwningThread;
	void* LockSemaphore;
	unsigned __int64 SpinCount;
};
class hkCriticalSection
{
public:
	hkCriticalSection(int spinCount);
	_RTL_CRITICAL_SECTION m_section;
};
class hknpThreadSafetyCheck
{
public:
	struct State;
	struct State
	{
		unsigned int m_numReaders : 5;
		unsigned int m_numWriters : 3;
		unsigned int m_writerThreadId : 24;
	};
	hknpThreadSafetyCheck();
	hknpThreadSafetyCheck::State m_state;
	hkCriticalSection m_criticalSection;
	hkBool m_enabled;
};
hknpThreadSafetyCheck::hknpThreadSafetyCheck()
:	m_criticalSection(0)
{
	(void)sizeof(hkCriticalSection);
	m_enabled = true;
	m_state.m_numReaders = 0; m_state.m_numWriters = 0; m_state.m_writerThreadId = 0xffffff;
	if (((*(unsigned int*)&m_state) & 0xffffff00) != 0xffffff00)
	{
		char assertBuf[512];
		hkErrStream ostr(assertBuf, sizeof(assertBuf));
		ostr << "Thread safety check packing error.";
		if (hkError::messageError(0x3abd4369, assertBuf, str_Base_ThreadSafetyCheck_hknpThreadSafetyC, 28))
		{
			__debugbreak();
		}
	}
}
}   // namespace ns_hknpThreadSafetyCheck_ctor
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1414b2640  Havok/physics/physics/base/threadsafetycheck/hknpThreadSafetyCheck.cpp:60
class hkCriticalSection
{
public:
    CRITICAL_SECTION section;               // the Windows lock (name is a guess)
};

class hknpThreadSafetyCheck
{
public:
    struct State
    {
        union
        {
            struct
            {
                hkUint32 numReaders : 5;    // read locks held (name is a guess)
                hkUint32 uiUnknownBits : 3; // meaning unknown
                hkUint32 threadId : 24;     // thread id checked by acquireReadAccess (name is a guess)
            };
            hkUint32 uiValue;               // the whole state word (name is a guess)
        };

        // the game's own State::operator=, a single word copy
        State& operator=(const volatile State& other) { uiValue = other.uiValue; return *this; }
    };

    State m_state;
    hkCriticalSection m_criticalSection;
    hkBool m_enabled;

    void releaseReadAccess();
};

// src: PC_PDB_2019 0x1414b2640
void hknpThreadSafetyCheck::releaseReadAccess()
{
    if (m_enabled)
    {
        EnterCriticalSection(&m_criticalSection.section);
        State oldState;
        oldState = m_state;
        m_state.numReaders--;
        if (m_state.numReaders >= oldState.numReaders)
        {
            char assertBuf[512];            // message buffer the error stream writes into
            hkErrStream ostr(assertBuf, sizeof(assertBuf));
            ostr << "Reader underflow. Mismatched acquireReadAccess()/releaseReadAccess()?";
            if (hkError::messageError(0x731c1473, assertBuf, "Base\\ThreadSafetyCheck\\hknpThreadSafetyCheck.cpp", 75))
            {
                __debugbreak();
            }
        }
        LeaveCriticalSection(&m_criticalSection.section);
    }
}
