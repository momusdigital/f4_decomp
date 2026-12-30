// Functions of Havok/common/base/thread/semaphore/win32/hkWin32Semaphore in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <algorithm>
#include <windows.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include "hkPlanarPrelude.h"
#include "types/hkSemaphore.h"

// @f4 0x1418e7290  Havok/common/base/thread/semaphore/win32/hkWin32Semaphore.cpp:83
namespace ns_hkSemaphore_ctor {
// src: PC_PDB_2019 0x1418e7290
//
// hkSemaphore::hkSemaphore: a spin-counted semaphore is a Win32 semaphore with
// the requested counts and no name, so the handle is all it keeps.

extern "C" __declspec(dllimport) void* __stdcall CreateSemaphoreW(void* lpSemaphoreAttributes, long lInitialCount,
                                                               long lMaximumCount, const wchar_t* lpName);

class hkSemaphore
{
public:
	hkSemaphore(int initialCount, int maxCount, int numSpinIterations);

	void* m_semaphore;   // +0
};

hkSemaphore::hkSemaphore(int initialCount, int maxCount, int numSpinIterations)
{
	m_semaphore = CreateSemaphoreW(NULL, initialCount, maxCount, NULL);
}
}   // namespace ns_hkSemaphore_ctor

// @f4 0x1418e72c0  Havok/common/base/thread/semaphore/win32/hkWin32Semaphore.cpp:103
namespace ns_hkSemaphore_dtor {
// src: PC_PDB_2019 0x1418e72c0

extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* hObject);

class hkSemaphore
{
public:
    ~hkSemaphore();

private:
    void* m_handle;
};

hkSemaphore::~hkSemaphore()
{
    CloseHandle(m_handle);
}
}   // namespace ns_hkSemaphore_dtor

// @f4 0x1418e72d0  Havok/common/base/thread/semaphore/win32/hkWin32Semaphore.cpp:108
void hkSemaphore_acquire_hkWin32Semaphore(void** handleHolder)
{
    WaitForSingleObject(*handleHolder, INFINITE);
}

// @f4 0x1418e72f0  Havok/common/base/thread/semaphore/win32/hkWin32Semaphore.cpp:119
// src: PC_PDB_2019 0x1418e72f0
// hkSemaphore::release

extern "C" __declspec(dllimport) int __stdcall ReleaseSemaphore(void* semaphore, long releaseCount, long* previousCount);


void hkSemaphore::release(int count)
{
    ReleaseSemaphore(m_semaphore, count, 0);
}

// @f4 0x1418e7310  Havok/common/base/thread/semaphore/win32/hkWin32Semaphore.cpp:128
void hkSemaphore_acquire_hkWin32Semaphore();

void hkSemaphore_acquire_hkWin32Semaphore_2(void)
{
    hkSemaphore_acquire_hkWin32Semaphore();
    return;
}

// @f4 0x1418e7320  Havok/common/base/thread/semaphore/win32/hkWin32Semaphore.cpp:134
void hkSemaphore_release_hkWin32Semaphore();

void hkSemaphore_release_hkWin32Semaphore_2(void)
{
    hkSemaphore_release_hkWin32Semaphore();
    return;
}
