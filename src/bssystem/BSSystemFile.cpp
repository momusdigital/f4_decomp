// Functions of bssystem/BSSystemFile in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <utility>
#include <stdlib.h>
#include <stdio.h>
#include <wchar.h>
#include <math.h>
#include "MemoryManager.h"
#include <windows.h>
#include <intrin.h>
#include <new>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stdint.h>

// @f4 0x141b46f50  bssystem/BSSystemFile.cpp:63
struct Packed
{
    uint32_t flags;         // 0x00

    Packed* BSSystemFile_ctor_char(void* a, uint32_t b, uint32_t c, uint8_t hi, void* d, uint8_t lo);
};

uint32_t BSSystemFile_DoOpen(Packed* self, void* a, uint32_t b, uint32_t c, void* d);

Packed* Packed::BSSystemFile_ctor_char(void* a, uint32_t b, uint32_t c, uint8_t hi, void* d, uint8_t lo)
{
    flags = ((hi << 1) | lo) << 30;
    uint32_t value = BSSystemFile_DoOpen(this, a, b, c, d);
    flags = (flags & 0x80000000) | value;
    return this;
}

// @f4 0x141b46fa0  bssystem/BSSystemFile.cpp:71
void BSSystemFile_DoClose();

void BSSystemFile_dtor(void)
{
    BSSystemFile_DoClose();
    return;
}

// @f4 0x141b46fb0  bssystem/BSSystemFile.cpp:97
namespace ns_BSSystemFile_SetErrorCallback {
extern void* BSSystemFile_spErrorCallback;

void BSSystemFile_SetErrorCallback(void* apErrorCallback)
{
    BSSystemFile_spErrorCallback = apErrorCallback;
}
}   // namespace ns_BSSystemFile_SetErrorCallback

// @f4 0x141b46fc0  bssystem/BSSystemFile.cpp:107
namespace ns_BSSystemFile_InvokeErrorCallback {
// The process-wide critical section.  src: reasoned name
extern "C" char ErrorCallbackLock[];

// The installed dispatch handler, if any.  src: reasoned name
extern "C" bool (*BSSystemFile_spErrorCallback)(void* self, uint32_t first, uint32_t second);

extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void* lock);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void* lock);

// Runs the installed handler under the process lock; the default is success.
// src: reasoned name
bool Dispatch(void* apcMessage, uint32_t aeOperation, uint32_t aiNativeErrorCode)
{
    EnterCriticalSection(ErrorCallbackLock);

    bool handled;
    if (BSSystemFile_spErrorCallback != NULL)
        handled = BSSystemFile_spErrorCallback(apcMessage, aeOperation, aiNativeErrorCode);
    else
        handled = true;

    LeaveCriticalSection(ErrorCallbackLock);
    return handled;
}
}   // namespace ns_BSSystemFile_InvokeErrorCallback

// @f4 0x141b47030  bssystem/BSSystemFile.cpp:78
// Moves the file pointer.  src: traced callee (SetFilePointerEx wrapper)
extern "C" int32_t BSSystemFile_DoSeek(void* pFile, int64_t iDistance,
                                 uint32_t uMethod, int64_t* pNewPosition);

// Truncates the file at the current position.  src: traced callee
extern "C" int32_t BSSystemFile_DoSetEndOfFile(void* pFile);

// Seeks the given distance back from the end and truncates there.
// src: reasoned name
//
// Keeping the result in a local makes cl reuse eax across the second call:
// `test eax, eax; jne done; ... call BSSystemFile_DoSetEndOfFile; done: ret`.  The unused
// out-parameter lives in the second parameter's home slot.
int32_t BSSystemFile_DoTruncate(void* self, int64_t iDistance)
{
    int64_t iNewPosition;

    int32_t iResult = BSSystemFile_DoSeek(self, -iDistance, 2, &iNewPosition);
    if (iResult == 0)
        iResult = BSSystemFile_DoSetEndOfFile(self);

    return iResult;
}

// @f4 0x141b47070  bssystem/BSSystemFile.cpp:119
namespace ns_BSSystemFile_Invalidate {
struct BSSystemFile
{
	unsigned int uiFlags;
    void Invalidate();
};
void BSSystemFile_InvalidateFile(BSSystemFile* apThis);

void BSSystemFile::Invalidate()
{
	uiFlags = 1;
	BSSystemFile_InvalidateFile(this);
}
}   // namespace ns_BSSystemFile_Invalidate

// @f4 0x141b47090  bssystem/BSSystemFile.cpp:20
namespace ns_BSSystemFileAsyncFunctor_dtor {
// The destructor of BSSystemFileAsyncFunctor: an empty body, so it only sets the class's own vtable.  src: RTTI (the vtable it stores)

// src: RTTI
class BSSystemFileAsyncFunctor {
public:
    virtual ~BSSystemFileAsyncFunctor();
};

BSSystemFileAsyncFunctor::~BSSystemFileAsyncFunctor()
{
}
}   // namespace ns_BSSystemFileAsyncFunctor_dtor

// @f4 0x141b470b0  bssystem/BSSystemFile.cpp:25
namespace ns_BSSystemFileAsyncFunctor_operator_call {
class BSSystemFileAsyncFunctor;

void BSSystemFileAsyncFunctor_operator_call(BSSystemFileAsyncFunctor*)
{
}
}   // namespace ns_BSSystemFileAsyncFunctor_operator_call

// @f4 0x141b472f0
namespace ns_BSSystemFileAsyncFunctor_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

// src: RTTI (.?AVBSSystemFileAsyncFunctor@@)
class BSSystemFileAsyncFunctor {
public:
    virtual ~BSSystemFileAsyncFunctor() {}
};

// src: RTTI (slot 0 of BSSystemFileAsyncFunctor's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSSystemFileAsyncFunctor* object, unsigned int flags)
{
    object->BSSystemFileAsyncFunctor::~BSSystemFileAsyncFunctor();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSSystemFileAsyncFunctor_scalar_deleting_dtor

// @f4 0x141b47340  bssystem/BSSystemFile.h:144
// Async file-read request object.  The high bit of status marks a usable handle,
// the remaining bits carry the result of the most recent read.  src: reasoned name
// from the ReadFileEx call in the callee at 0x141b47b80.
struct AsyncFileRead {
    uint32_t status;      // +0x00
    uint32_t reserved;    // +0x04
    void* handle;         // +0x08
};

// Overlapped I/O block used with ReadFileEx; the extra tail fields are request
// bookkeeping written by the callee.  src: reasoned name from the ReadFileEx call.
struct ReadOverlapped {
    uintptr_t internal;        // +0x00
    uintptr_t internalHigh;    // +0x08
    uint32_t offset;           // +0x10
    uint32_t offsetHigh;       // +0x14
    void* hEvent;              // +0x18
    uint32_t bytesTransferred; // +0x20
    uint32_t offsetTail;       // +0x24
    ReadOverlapped* self;      // +0x28
};

uint32_t BSSystemFile_DoReadAsync(AsyncFileRead* request, void* buffer, uint32_t bytes, uint64_t offset, ReadOverlapped* overlapped);

uint32_t BSSystemFile_ReadAsync(AsyncFileRead* request, void* buffer, uint32_t bytes, uint64_t offset, ReadOverlapped* overlapped) {
    uint32_t result = BSSystemFile_DoReadAsync(request, buffer, bytes, offset, overlapped);
    request->status = (request->status & 0x80000000u) | result;
    return result;
}

// @f4 0x141b47370  bssystem/BSSystemFile.h:146
struct BSSystemFile;

struct BSSystemFile
{
	unsigned int uiFlags;
    void WriteAsync(unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3, unsigned __int64 auiArg4);
};

unsigned __int64 BSSystemFile_DoWriteAsync(BSSystemFile*, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64);

void BSSystemFile::WriteAsync(unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3, unsigned __int64 auiArg4)
{
	unsigned __int64 doWriteAsync = BSSystemFile_DoWriteAsync(this, auiArg1, auiArg2, auiArg3, auiArg4);
	unsigned __int64 v0 = doWriteAsync;
	uiFlags = uiFlags & 0x80000000;
	uiFlags = uiFlags | (unsigned int)v0;
}

// @f4 0x142aee050  bssystem/BSSystemFile.cpp:15
namespace ns_init_ErrorCallbackLock {
extern unsigned char ErrorCallbackLock[];
extern unsigned char atexit_ErrorCallbackLock[];
extern "C" __declspec(dllimport) void __stdcall InitializeCriticalSection(void*);

void atexit_atonexit(void (*)());

void init_ErrorCallbackLock()
{
    InitializeCriticalSection(&ErrorCallbackLock);
    atexit_atonexit((void (*)())&atexit_ErrorCallbackLock);
}
}   // namespace ns_init_ErrorCallbackLock

// @f4 0x142bfdd50
namespace ns_atexit_ErrorCallbackLock {
struct _RTL_CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(_RTL_CRITICAL_SECTION*);
extern _RTL_CRITICAL_SECTION ErrorCallbackLock;

void atexit_ErrorCallbackLock()
{
    DeleteCriticalSection(&ErrorCallbackLock);
}
}   // namespace ns_atexit_ErrorCallbackLock
