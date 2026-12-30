// Functions of Havok/common/base/debugutil/multithreadcheck/hkMultiThreadCheck in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include "types/_RTL_CRITICAL_SECTION_DEBUG.h"
#include "types/_RTL_CRITICAL_SECTION.h"

// @f4 0x14175b1d0  Havok/common/base/debugutil/multithreadcheck/hkMultiThreadCheck.cpp:115
namespace ns_hkMultiThreadCheck_markForWriteImpl {
// Windows critical section (the kit has no windows.h)
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(_RTL_CRITICAL_SECTION* section);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(_RTL_CRITICAL_SECTION* section);

// Havok 2014.1 hkCriticalSection.h, hkWin32CriticalSection.inl
class hkCriticalSection
{
public:
    inline void enter()
    {
        EnterCriticalSection(&m_section);
    }
    inline void leave()
    {
        LeaveCriticalSection(&m_section);
    }

protected:
    _RTL_CRITICAL_SECTION m_section;
};

// Havok 2014.1 hkCriticalSection.h
class hkCriticalSectionLock
{
public:
    inline hkCriticalSectionLock(hkCriticalSection* section)
    {
        m_section = section;
        section->enter();
    }
    inline ~hkCriticalSectionLock()
    {
        m_section->leave();
    }

protected:
    hkCriticalSection* m_section;
};

// hkMultiThreadCheck::m_criticalSection (not bound in the shared map)
extern "C" hkCriticalSection* hkMultiThreadCheck_m_criticalSection;

// Havok 2014.1 hkThread.h
class hkThread
{
public:
    static hkUint64 getMyThreadId();
};

// Havok 2014.1 hkMultiThreadCheck.h
class hkMultiThreadCheck
{
public:
    inline bool isCheckingEnabled() const
    {
        return ((0x8000 & m_markCount) == 0 && hkMultiThreadCheck_m_criticalSection);
    }

protected:
    void markForWriteImpl();

public:
    enum
    {
        MARKED_RO = 0xffffffe1,
        MARKED_RO_SELF_ONLY = 0xffffffc1,
        UNMARKED = 0xfffffff1
    };

    hkUint32 m_threadId;
    int m_stackTraceId;
    hkUint16 m_markCount;

protected:
    hkUint16 m_markBitStack;

};


// src: PC_PDB_2019 0x14175b1d0
void hkMultiThreadCheck::markForWriteImpl()
{
    if (!isCheckingEnabled())
    {
        return;
    }
    hkCriticalSectionLock lock(hkMultiThreadCheck_m_criticalSection);

    hkUint32 threadId = hkUint32(hkThread::getMyThreadId());

    // a write mark pushes a one bit
    m_markCount++;
    m_markBitStack = hkUint16((m_markBitStack << 1) | 1);
    if (m_threadId == hkUint32(UNMARKED))
    {
        m_threadId = threadId;
    }
}
}   // namespace ns_hkMultiThreadCheck_markForWriteImpl

// @f4 0x14175b240  Havok/common/base/debugutil/multithreadcheck/hkMultiThreadCheck.cpp:166
namespace ns_hkMultiThreadCheck_isMarkedForWriteImpl {

// Windows critical section (the kit has no windows.h)
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(_RTL_CRITICAL_SECTION* section);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(_RTL_CRITICAL_SECTION* section);

// Havok 2014.1 hkCriticalSection.h, hkWin32CriticalSection.inl
class hkCriticalSection
{
public:
    inline void enter()
    {
        EnterCriticalSection(&m_section);
    }
    inline void leave()
    {
        LeaveCriticalSection(&m_section);
    }

protected:
    _RTL_CRITICAL_SECTION m_section;
};

// Havok 2014.1 hkCriticalSection.h
class hkCriticalSectionLock
{
public:
    inline hkCriticalSectionLock(hkCriticalSection* section)
    {
        m_section = section;
        section->enter();
    }
    inline ~hkCriticalSectionLock()
    {
        m_section->leave();
    }

protected:
    hkCriticalSection* m_section;
};

// hkMultiThreadCheck::m_criticalSection (not bound in the shared map)
extern "C" hkCriticalSection* hkMultiThreadCheck_m_criticalSection;

// Havok 2014.1 hkThread.h
class hkThread
{
public:
    static hkUint64 getMyThreadId();
};

// Havok 2014.1 hkMultiThreadCheck.h
class hkMultiThreadCheck
{
public:
    inline bool isCheckingEnabled() const
    {
        return ((0x8000 & m_markCount) == 0 && hkMultiThreadCheck_m_criticalSection);
    }

protected:
    bool isMarkedForWriteImpl();

public:
    enum
    {
        MARKED_RO = 0xffffffe1,
        MARKED_RO_SELF_ONLY = 0xffffffc1,
        UNMARKED = 0xfffffff1
    };

    hkUint32 m_threadId;
    int m_stackTraceId;
    hkUint16 m_markCount;

protected:
    hkUint16 m_markBitStack;

};


// src: PC_PDB_2019 0x14175b240
bool hkMultiThreadCheck::isMarkedForWriteImpl()
{
    if (!isCheckingEnabled())
    {
        return true;
    }
    hkCriticalSectionLock lock(hkMultiThreadCheck_m_criticalSection);
    hkUint32 threadId = hkUint32(hkThread::getMyThreadId());
    if (m_threadId == threadId)
    {
        return true;
    }
    return false;
}
}   // namespace ns_hkMultiThreadCheck_isMarkedForWriteImpl

// @f4 0x14175b3b0  Havok/common/base/debugutil/multithreadcheck/hkMultiThreadCheck.cpp:46
namespace ns_printStackTrace {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};
extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;   // hkContainerTempAllocator::s_alloc
extern const char str_empty_3[];   // path separator string
void _printStackTrace(const char* text, void* context);

// src: PC_PDB_2019 0x14175b3b0
void _printStackTrace(const char* text, void* context) {
    hkStringBuf& out = *static_cast<hkStringBuf*>(context);
    hkStringBuf tempBuf(text);
    if (tempBuf.indexOf("Cannot find symbol") == -1) {
        int i = tempBuf.lastIndexOf(str_empty_3);
        if (i != -1)
            tempBuf.chompStart(i + 1);
        out += tempBuf.cString();
    }
}
}   // namespace ns_printStackTrace
