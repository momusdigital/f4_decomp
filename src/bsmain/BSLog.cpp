// Functions of bsmain/BSLog in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <string.h>
#include "BSFixedString.h"
#include "BSSpinLock.h"
#include "BSTSingletonImplicit.h"
#include <windows.h>
#include <intrin.h>
#include <stdlib.h>
#include <stddef.h>
#include <stdint.h>
#include "Setting.h"
#include "shared/PoolState.h"
#include "MemoryManager.h"
#include "types/BSLog.h"

// @f4 0x141cf37d0  VC/time.inl:120
extern void (*imp_localtime64_s)(void);

void localtime_s(void)
{
    imp_localtime64_s();
    return;
}

// @f4 0x141cf37e0  VC/time.inl:132
extern void (*imp_time64)(void);

void time_BSLog(void)
{
    imp_time64();
    return;
}

// @f4 0x141cf38f0  bsmain/BSLog.cpp:317
namespace ns_BSLog_dtor {
struct BSFixedString { void* data; ~BSFixedString(); };
extern MemoryManager MemoryManager_Instance_cbuffer;
extern PoolState MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager*, PoolState*);
struct BSSystemFile { unsigned int state; void* data; void BSSystemFile_dtor(); };
struct Registry { void LogWriteThread_RemoveLog(void*); };
Registry* BSTSingletonImplicit_LogWriteThread_QInstance();
extern char str_Log_closed;
struct BSLog {
    BSFixedString sLogName;
    BSFixedString sLogPath;
    char pad[0x10];
    void* pBuffer;
    char pad2[8];
    void* pWritePos;
    void* pReadPos;
    char pad3[8];
    BSSystemFile stream;
    void BSLog_WriteEntry(const char*, bool);
    void BSLog_dtor();
};
void BSLog::BSLog_dtor() {
    if (pBuffer) BSTSingletonImplicit_LogWriteThread_QInstance()->LogWriteThread_RemoveLog(this);
    BSLog_WriteEntry(&str_Log_closed, true);
    void* p = pBuffer;
    if (MemoryManager_Instance_uiinitFence.state != 2) MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Instance_cbuffer.Deallocate(p, false);
    pBuffer = 0;
    pWritePos = 0;
    pReadPos = 0;
    stream.BSSystemFile_dtor();
    sLogPath.~BSFixedString();
    sLogName.~BSFixedString();
}
}   // namespace ns_BSLog_dtor

// @f4 0x141cf3fc0  bsmain/BSLog.cpp:451
namespace ns_BSLog_MakeLogPath {
struct FixedString;
extern char BSUtilities_pPersonalPath[];

void PathConcat(char* path, uint32_t capacity, const char* suffix);
void BSFixedString_operator_shl(FixedString* output, const char* path);

void BSLog_MakeLogPath(const char* apLogSubdir, FixedString* arOutPath)
{
    char plogPathBuffer[260];
    strcpy_s(plogPathBuffer, sizeof(plogPathBuffer), BSUtilities_pPersonalPath);
    PathConcat(plogPathBuffer, sizeof(plogPathBuffer), apLogSubdir ? apLogSubdir : "");
    for (char* cursor = plogPathBuffer; cursor != plogPathBuffer + sizeof(plogPathBuffer); ++cursor)
    {
        const char current = *cursor;
        if (!current)
            break;
        if (current == '/')
            *cursor = '\\';
    }
    BSFixedString_operator_shl(arOutPath, plogPathBuffer);
}
}   // namespace ns_BSLog_MakeLogPath

// @f4 0x141cf4060  bsmain/BSLog.cpp:475
int BSsprintf_char_uint64(char* buffer, size_t size, const char* format, ...);
BSFixedString& BSFixedString_operator_shl(BSFixedString* self, const char* text);

extern const char str_s_s_s_u_log[];

// Builds "<directory><separator><name>.<number>.log" into the result string, using backslash separators.
void BSLog_MakeLogFilename(const char* directory, const char* name, uint32_t number, BSFixedString* result)
{
    char buffer[0x104];
    bool endsWithSlash = true;

    if (directory && *directory) {
        const char* end = directory + strlen(directory);
        char last = end[-1];
        endsWithSlash = (last == '/' || last == '\\');
    }
    char separator[2] = { endsWithSlash ? 0 : '\\', 0 };
    BSsprintf_char_uint64(buffer, sizeof(buffer), str_s_s_s_u_log, directory, separator, name, number);
    char* cursor = buffer;
    do {
        char c = *cursor;
        if (!c)
            break;
        if (c == '/')
            *cursor = '\\';
    } while (++cursor != buffer + sizeof(buffer));
    BSFixedString_operator_shl(result, buffer);
}

// @f4 0x141cf4130  bsmain/BSLog.cpp:499
namespace ns_BSLog_WriteData {
class BSThread
{
public:
    virtual ~BSThread();

private:
    CRITICAL_SECTION kLock;
    HANDLE hThread;
    HANDLE hOwnerThread;
    DWORD uiThreadID;
    DWORD uiOwnerThreadID;
    bool bInitialized;
};

namespace {
class LogWriteThread : public BSThread
{
public:
    HANDLE hWriteEvent;
};
}

class BSSystemFile
{
public:
    enum ErrorCode : int
    {
        kError_None = 0
    };

    ErrorCode Flush()
    {
        ErrorCode error = DoFlush();
        uiFlags = (uiFlags & 0x80000000u) | error;
        return error;
    }

private:
    ErrorCode DoFlush() const;

    unsigned int uiFlags;
    HANDLE hFile;
};

namespace {
bool WriteToFile(BSSystemFile& arFile, char* apBuffer, unsigned int auiBytes);
}

class BSLog
{
    bool WriteData(char* apBuffer, unsigned int auiBytes, bool abFlush);
    bool FlushBufferToFile(unsigned int auiBytes, bool abFlush);

    unsigned int GetBufferFreeSpace() const
    {
        unsigned int freeSpace = 0;
        if (pBuffer && uiBufferSizeC > 0)
        {
            if (pReadPos != 0)
            {
                if (pWritePos != pReadPos)
                {
                    if (pWritePos > pReadPos)
                        freeSpace = uiBufferSizeC - static_cast<unsigned int>(pWritePos - pReadPos);
                    else
                        freeSpace = static_cast<unsigned int>(pReadPos - pWritePos);
                }
            }
            else
                freeSpace = uiBufferSizeC;
        }
        return freeSpace;
    }

    BSFixedString sLogName;
    BSFixedString sLogPath;
    bool bAddTimestamps;
    unsigned int uiLogsToKeep;
    BSSpinLock kBufferLock;
    char* pBuffer;
    const unsigned int uiBufferSizeC;
    char* pWritePos;
    char* pReadPos;
    bool bFolderExists;
    bool bFileOpen;
    BSSystemFile kLog;
};

// src: PC_PDB_2019 0x141cf4130
bool BSLog::WriteData(char* apBuffer, unsigned int auiBytes, bool abFlush)
{
    bool success = true;

    if (abFlush)
    {
        if (FlushBufferToFile(uiBufferSizeC, false) && WriteToFile(kLog, apBuffer, auiBytes))
        {
            if (kLog.Flush() == BSSystemFile::kError_None)
                return success;
        }
        return false;
    }

    if (uiBufferSizeC == 0)
        return WriteToFile(kLog, apBuffer, auiBytes);

    char* wrapBase = 0;

    if (auiBytes > uiBufferSizeC)
    {
        success = FlushBufferToFile(uiBufferSizeC, false);
        unsigned int excess = auiBytes - uiBufferSizeC;
        success = success && WriteToFile(kLog, apBuffer, excess);
        apBuffer += excess;
        auiBytes = uiBufferSizeC;
    }
    else
    {
        unsigned int freeSpace = GetBufferFreeSpace();
        if (freeSpace < auiBytes)
            success = FlushBufferToFile(auiBytes - freeSpace, false);
    }

    char* dest = pWritePos;
    unsigned int copyCount = auiBytes;
    unsigned int wrapCount = 0;

    if (auiBytes == uiBufferSizeC)
    {
        dest = pBuffer;
        pWritePos = dest;
        pReadPos = dest;
    }
    else
    {
        if (pReadPos == 0)
            pReadPos = dest;
        char* base = pBuffer;
        char* end = base + uiBufferSizeC;
        if (dest + auiBytes >= end)
        {
            copyCount = static_cast<unsigned int>(end - dest);
            wrapCount = auiBytes - copyCount;
            wrapBase = base;
            pWritePos = base + wrapCount;
        }
        else
            pWritePos += auiBytes;
    }

    memcpy_s(dest, uiBufferSizeC, apBuffer, copyCount);
    if (wrapBase != 0 && wrapCount != 0)
        memcpy_s(wrapBase, uiBufferSizeC, apBuffer + copyCount, wrapCount);

    SetEvent(BSTSingletonImplicit<LogWriteThread>::QInstance().hWriteEvent);
    return success;
}
}   // namespace ns_BSLog_WriteData

// @f4 0x141cf4320  bsmain/BSLog.cpp:579
namespace ns_BSLog_FlushBufferToFile {
class BSSystemFile {
public:
  enum ErrorCode { EC_NONE = 0 };

  ErrorCode Flush() {
    ErrorCode eError = DoFlush();
    uiFlags = (uiFlags & 0x80000000) | eError;
    return eError;
  }

  unsigned int uiFlags;
  void *pFile;

private:
  ErrorCode DoFlush() const;
};

extern bool WriteToFile_BSSystemFile_char(BSSystemFile &akFile, char *pBuffer, unsigned int auiBufferLength);

class BSLog {
public:
  BSFixedString sLogName;
  BSFixedString sLogPath;
  bool bAddTimestamps;
  unsigned int uiLogsToKeep;
  BSSpinLock kBufferLock;
  char *pBuffer;
  const unsigned int uiBufferSizeC;
  char *pWritePos;
  char *pReadPos;
  bool bFolderExists;
  bool bFileOpen;
  BSSystemFile kLog;

private:
  bool FlushBufferToFile(unsigned int auiBytes, bool abFlushFile);
};

// GetBufferFreeSpace receives this in the first argument register and leaves the buffer fields unchanged.
// @f4-second-body 0x141cf4440
unsigned int BSLog_GetBufferFreeSpace(const BSLog *log) {
  unsigned int uiFree = 0;
  if (log->pBuffer && log->uiBufferSizeC > 0) {
    if (log->pReadPos) {
      if (log->pWritePos != log->pReadPos) {
        if (log->pWritePos > log->pReadPos)
          uiFree = log->uiBufferSizeC - (unsigned int)(log->pWritePos - log->pBuffer)
                   + (unsigned int)(log->pReadPos - log->pBuffer);
        else
          uiFree = (unsigned int)(log->pReadPos - log->pWritePos);
      }
    } else {
      uiFree = log->uiBufferSizeC;
    }
  }
  return uiFree;
}

// src: PC_PDB_2019 0x141cf4320
bool BSLog::FlushBufferToFile(unsigned int auiBytes, bool abFlushFile) {
  bool bResult = true;
  if (bFileOpen && uiBufferSizeC && pBuffer && pReadPos) {
    unsigned int uiUsed = uiBufferSizeC - BSLog_GetBufferFreeSpace(this);
    unsigned int uiBytes = auiBytes < uiUsed ? auiBytes : uiUsed;
    char *pStart = pReadPos;
    char *pEnd = pBuffer + uiBufferSizeC;
    char *pSecond = 0;
    unsigned int uiSecond = 0;
    unsigned int uiFirst = uiBytes;

    if (pStart + uiFirst >= pEnd) {
      uiFirst = (unsigned int)(pEnd - pReadPos);
      uiSecond = uiBytes - uiFirst;
      pSecond = pBuffer;
      pReadPos = pBuffer + uiSecond;
    } else {
      pReadPos += uiBytes;
    }
    bResult = WriteToFile_BSSystemFile_char(kLog, pStart, uiFirst);
    if (bResult && pSecond && uiSecond)
      bResult = WriteToFile_BSSystemFile_char(kLog, pSecond, uiSecond);
    if (pReadPos == pWritePos)
      pReadPos = 0;
  }
  if (bResult && abFlushFile)
    bResult = kLog.Flush() == BSSystemFile::EC_NONE;
  return bResult;
}
}   // namespace ns_BSLog_FlushBufferToFile

// @f4 0x141cf4440  bsmain/BSLog.cpp:623
namespace ns_BSLog_GetBufferFreeSpace {
class BSLog {
    struct RingBuffer {
        char* buffer;
        unsigned int capacity;
        char* write;
        char* read;
    };

    const RingBuffer& Ring() const {
        return *reinterpret_cast<const RingBuffer*>(reinterpret_cast<const char*>(this) + 0x20);
    }

    unsigned int GetBufferFreeSpace() const;
};

// src: PC_PDB_2019 0x141cf4440
unsigned int BSLog::GetBufferFreeSpace() const {
    const RingBuffer& ring = Ring();
    if (!ring.buffer || !ring.capacity)
        return 0;
    if (!ring.read)
        return ring.capacity;
    if (ring.write == ring.read)
        return 0;
    if (ring.write > ring.read)
        return ring.capacity - static_cast<unsigned int>(ring.write - ring.read);
    return static_cast<unsigned int>(reinterpret_cast<uintptr_t>(ring.read)) -
           static_cast<unsigned int>(reinterpret_cast<uintptr_t>(ring.write));
}
}   // namespace ns_BSLog_GetBufferFreeSpace

// @f4 0x141cf4530  bsmain/BSLog.cpp:57
namespace ns_LogWriteThread_dtor {
extern uint8_t LogWriteThread_vftable[];
extern "C" __declspec(dllimport) void __stdcall Sleep(uint32_t);
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void *);
extern "C" __declspec(dllimport) int __stdcall SetEvent(void *);
extern void BSTArrayBase_dtor(uint64_t);
extern void BSTArrayHeapAllocator_Deallocate(uint64_t);
extern void BSTArrayHeapAllocator_dtor(uint64_t);
extern void BSThread_dtor(uint64_t);

void LogWriteThread_dtor(uint64_t *self)
{
  char value1;

  *(uint8_t *)(self + 0xb) = 0;
  *self = reinterpret_cast<uint64_t>(LogWriteThread_vftable);
  SetEvent((void *)(self[10]));
  value1 = *(char *)((int64_t)self + 0x59);
  while (value1 != '\0') {
    Sleep((uint32_t)(0x14));
    value1 = *(char *)((int64_t)self + 0x59);
  }
  if (self[0xd] != 0) {
    BSTArrayHeapAllocator_Deallocate((uint64_t)(self + 0xd));
    *(uint32_t *)(self + 0xf) = 0;
    if (self[0xd] != 0) {
      BSTArrayHeapAllocator_Deallocate((uint64_t)(self + 0xd));
      *(uint32_t *)(self + 0xf) = 0;
    }
  }
  BSTArrayBase_dtor((uint64_t)(self + 0xf));
  BSTArrayHeapAllocator_dtor((uint64_t)(self + 0xd));
  CloseHandle((void *)(self[10]));
  BSThread_dtor((uint64_t)(self));
  return;
}
}   // namespace ns_LogWriteThread_dtor

// @f4 0x141cf46c0  bsmain/BSLog.cpp:82
namespace ns_LogWriteThread_RemoveLog {
struct BSLog;

void BSSpinLock_Lock(BSSpinLock* apLock, const char* apName);  // BSSpinLock::Lock  // src: PDB 1.10.155
void BSTArrayBase_MoveItems(void* apBase, void* apBuffer, uint32_t aFrom, uint32_t aTo, uint32_t aCount, uint32_t aElemSize);  // BSTArrayBase::MoveItems  // src: PDB 1.10.155

// BSTArray<BSLog*, BSTArrayHeapAllocator>  // src: PDB 1.10.155
struct LogArray : BSTArrayHeapAllocator, BSTArrayBase
{
};

// LogWriteThread  // src: PDB 1.10.155
struct LogWriteThread
{
    char reserved[0x5c];
    BSSpinLock kArrayLock;
    char gap[4];
    LogArray kLogs;
    void RemoveLog(BSLog* apLog);
};

// Removes a log from the writer's queue.  // src: PDB 1.10.155
void LogWriteThread::RemoveLog(BSLog* apLog)
{
    BSSpinLock* pLock = &kArrayLock;
    BSSpinLock_Lock(pLock, nullptr);

    uint32_t iSize = kLogs.size;
    uint32_t found = 0xFFFFFFFFu;
    uint32_t i = 0;
    if (iSize != 0)
    {
        do
        {
            if (found != 0xFFFFFFFFu)
                break;
            if (((BSLog**)kLogs.data)[i] == apLog)
                found = i;
            ++i;
        } while (i < iSize);
        if (found == 0xFFFFFFFFu)
            goto unlock;
        if (iSize == 1)
        {
            if (kLogs.data != nullptr)
                kLogs.size = 0;
        }
        else
        {
            BSTArrayBase_MoveItems(&kLogs.size, kLogs.data, found, found + 1u,
                          iSize - found - 1u, sizeof(BSLog*));
            --kLogs.size;
        }
    }

unlock:
    if (pLock != nullptr)
    {
        uint32_t uiLockCount = pLock->lockCount;
        uint32_t uiDecremented = uiLockCount - 1;
        if (uiDecremented == 0)
        {
            pLock->owningThread = uiDecremented;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&pLock->lockCount, uiDecremented, uiLockCount);
        }
        else
        {
            _InterlockedDecrement((long*)&pLock->lockCount);
        }
    }
}
}   // namespace ns_LogWriteThread_RemoveLog

// @f4 0x141cf47b0  bsmain/BSLog.cpp:92
namespace ns_LogWriteThread_ThreadProc {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObjectEx(void*, unsigned long, int);

// The game writes BSSpinLock::Lock out in this function (owner-thread test, Sleep(0)/Sleep(1) backoff), as in the
// matched siblings submitted/0x140758740 and 0x140695940. The kit's BSSpinLock::Lock is a call, so the body is spelled here.
struct SafeSleep {
    unsigned spins;
    SafeSleep() : spins(0) {}
    void Wait() {
        if (spins < 10000) {
            ++spins;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
};

inline void LockInline(BSSpinLock& lock) {
    unsigned thread = GetCurrentThreadId();
    long* count = reinterpret_cast<long*>(const_cast<uint32_t*>(&lock.lockCount));
    if (lock.owningThread == thread) {
        _InterlockedIncrement(count);
    } else {
        SafeSleep backoff;
        while (_InterlockedCompareExchange(count, 1, 0)) {
            backoff.Wait();
        }
        lock.owningThread = thread;
        _mm_mfence();
    }
}


// BSLog::FlushBufferToFile is private in the PDB (decorated ...AEAA...), so it is bound by address here.
extern bool BSLog_FlushBufferToFile(BSLog* self, unsigned auiBytes, bool abFlushFile);

namespace {
class LogWriteThread {
public:
    virtual unsigned ThreadProc();
    char threadState[0x48];            // 0x8
    void* hWriteEvent;                 // 0x50
    bool bRunning;                     // 0x58
    bool bFinished;                    // 0x59
    BSSpinLock kLock;                  // 0x5c
    char pad[4];
    BSLog** pLogs;                     // 0x68
    char pad2[8];
    unsigned uiLogCount;               // 0x78
};
}

// src: PC_PDB_2019 0x141cf47b0
unsigned LogWriteThread::ThreadProc() {
    while (bRunning) {
        WaitForSingleObjectEx(hWriteEvent, 0xffffffff, 0);
        LockInline(kLock);
        for (unsigned i = 0; i < uiLogCount; ++i) {
            BSLog* pLog = pLogs[i];
            if (pLog) {
                // the listing reads the buffer size into a callee-saved register before the lock is taken
                unsigned bytes = pLog->uiBufferSizeC;
                LockInline(pLog->kBufferLock);
                BSLog_FlushBufferToFile(pLog, bytes, false);
                pLog->kBufferLock.Unlock();
            }
        }
        kLock.Unlock();
    }
    bFinished = false;
    return 0;
}
}   // namespace ns_LogWriteThread_ThreadProc

// @f4 0x141cf4960  bsmain/BSLog.cpp:118
extern "C" __declspec(dllimport) int64_t __cdecl _time64(int64_t* destTime);
extern "C" __declspec(dllimport) int __cdecl _localtime64_s(void* tm, const int64_t* time);
extern "C" __declspec(dllimport) size_t __cdecl strftime(char* dest, size_t count, const char* format, const void* tm);
extern "C" char str_m_d_Y_I_M_S_p;

extern "C" size_t GenerateTimestamp(char* dest, uint32_t count)
{
    int64_t t;
    _time64(&t);
    uint8_t tm[0x30];
    _localtime64_s(tm, &t);
    return strftime(dest, count, &str_m_d_Y_I_M_S_p, tm);
}

// @f4 0x141cf49c0  bsmain/BSLog.cpp:148
namespace ns_PathConcat {
// src: PC_PDB_2019 0x1400431d0
int BSsprintf(char* apBuffer, unsigned __int64 auiBufferSize, const char* apFormat, ...);

namespace {
    inline bool IsPathSeparator(char acChar) { return acChar == '\\' || acChar == '/'; }

    // Joins asDirectory onto the path in asBuffer, in place. The two parts are formatted back into the buffer
    // with a separator between them unless one of them already supplies it (a leading separator of the
    // directory is skipped when the buffer already ends with one), and a trailing separator is added wherever
    // the chosen format carries one. An empty directory only appends "/" when the buffer does not already
    // end with a separator.
    // src: PC_PDB_2019 0x141cf49c0
    void PathConcat(char* asBuffer, unsigned int auiBufferSize, const char* asDirectory)
    {
        size_t uiBufferLength = strlen(asBuffer);
        bool bBufferEndsWithSeparator = false;
        if (uiBufferLength)
            bBufferEndsWithSeparator = IsPathSeparator(asBuffer[uiBufferLength - 1]);
        unsigned int uiDirectoryLength = static_cast<unsigned int>(strlen(asDirectory));
        const char* pDirectoryEnd = asDirectory + uiDirectoryLength;
        if (uiDirectoryLength) {
            bool bDirectoryStartsWithSeparator = IsPathSeparator(*asDirectory);
            bool bDirectoryEndsWithSeparator = IsPathSeparator(pDirectoryEnd[-1]);
            const char* pFormat = "%s%s";
            if (bDirectoryStartsWithSeparator) {
                if (bBufferEndsWithSeparator)
                    ++asDirectory;
            } else if (!bBufferEndsWithSeparator) {
                if (bDirectoryEndsWithSeparator)
                    pFormat = "%s/%s/";
                else
                    pFormat = "%s/%s";
            } else if (!bDirectoryEndsWithSeparator) {
                pFormat = "%s%s/";
            }
            BSsprintf(asBuffer, auiBufferSize, pFormat, asBuffer, asDirectory);
        } else if (!bBufferEndsWithSeparator) {
            strcat_s(asBuffer, auiBufferSize, "/");
        }
    }
}
}   // namespace ns_PathConcat

// @f4 0x141cf4ac0  bsmain/BSLog.cpp:192
extern "C" {
    typedef errno_t (*StrcpyS)(char *, size_t, const char *);
    typedef errno_t (*SplitpathS)(const char *, char *, size_t, char *, size_t, char *, size_t, char *, size_t);
    typedef errno_t (*MakepathS)(char *, size_t, const char *, const char *, const char *, const char *);
    extern StrcpyS __imp_strcpy_s;
    extern SplitpathS __imp__splitpath_s;
    extern MakepathS __imp__makepath_s;
    int BSSystemDir_MakeDir(const char *);
    bool CreateFolderAndParents(const char *);
}

bool CreateFolderAndParents(const char *path)
{
    char buf[260];
    __imp_strcpy_s(buf, sizeof(buf), path);
    size_t len = strlen(path);
    if (buf[len - 1] == '/' || buf[len - 1] == '\\')
        buf[len - 1] = 0;
    int err = BSSystemDir_MakeDir(buf);
    if (err == 0 || err == 3)
        return true;
    size_t z = 0;
    char dir[260];
    char drive[260];
    *(unsigned short *)dir = (unsigned short)z;
    memset(dir + 2, 0, 258);
    *(unsigned short *)drive = (unsigned short)z;
    memset(drive + 2, 0, 258);
    __imp__splitpath_s(buf, drive, sizeof(drive), dir, sizeof(dir), (char *)z, z, (char *)z, z);
    size_t dirLen = strlen(dir);
    if (dirLen == 0)
        return true;
    char parent[260];
    __imp__makepath_s(parent, sizeof(parent), drive, dir, (const char *)z, (const char *)z);
    bool r = CreateFolderAndParents(parent);
    if (r) {
        int e2 = BSSystemDir_MakeDir(buf);
        r = (e2 == 0 || e2 == 3);
    }
    return r;
}

// @f4 0x141cf4c40  bsmain/BSLog.cpp:239
namespace ns_WriteToFile {
int BSSystemFile_DoWrite(__int64, __int64, __int64, __int64);

int WriteToFile_BSSystemFile_char(__int64 akFile, __int64 value, int auiBufferLength)
{
    __int64 value3;
    __int64 value4;
    __int64 value5;
    unsigned char flag;
    unsigned int doWrite;
    value3 = value;
    value4 = (unsigned int)auiBufferLength;
    value5 = 0;
    flag = 1;
    if (auiBufferLength != (unsigned int)0) {
        again:
        if (flag != 0) {
            doWrite = BSSystemFile_DoWrite(akFile, value3, value4, (__int64)&value5);
            *(int*)akFile &= -2147483647 - 1;
            *(int*)akFile |= (int)doWrite;
            if (doWrite != 0) {
                flag = 0;
            } else {
                value4 -= value5;
                value3 += value5;
            }
            if (value4 != 0) goto again;
        }
    }
    return (unsigned int)flag;
}
}   // namespace ns_WriteToFile

// @f4 0x141cf4d30  bscore/bstarrayalg.h:197
namespace ns_Find_BSLog_ArrayEqualFunctor_BSLog_BSLog_BSTArrayHeapAllocator_BSLog {
struct ArrayItem;

struct PointerArray
{
    ArrayItem** entries;
    uint32_t capacity;
    uint32_t growthCount;
    uint32_t count;

    int32_t Find_BSLog_ArrayEqualFunctor_BSLog_BSLog_BSTArrayHeapAllocator_BSLog(ArrayItem* const& item, uint32_t start) const;
};

int32_t PointerArray::Find_BSLog_ArrayEqualFunctor_BSLog_BSLog_BSTArrayHeapAllocator_BSLog(ArrayItem* const& arValue, uint32_t aiStartIndex) const
{
    int32_t found = -1;
    const uint32_t entryCount = count;
    for (uint32_t index = aiStartIndex; index < entryCount && found == -1; ++index)
    {
        if (entries[index] == arValue)
            found = index;
    }
    return found;
}
}   // namespace ns_Find_BSLog_ArrayEqualFunctor_BSLog_BSLog_BSTArrayHeapAllocator_BSLog

// @f4 0x141cf4d80  bscore/bstarrayalg.h:220
namespace ns_Find_BSLog_BSTArrayHeapAllocator_BSLog {
struct BSLog;  // BSLog

// BSTArray<BSLog*, BSTArrayHeapAllocator>
struct BSLogPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find(BSLogPtrArray& arArray, BSLog*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSLog**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSLog_BSTArrayHeapAllocator_BSLog

// @f4 0x141cf4dd0  bscore/BSTArray.inl:43
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_BSLog_BSTArrayHeapAllocator_ctor: construct the array allocator and base, then return it.
void* BSTArray_BSLog_BSTArrayHeapAllocator_ctor(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}

// @f4 0x141cf4e00  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSLog_BSTArrayHeapAllocator_dtor {
struct BSLog;  // BSLog
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSLog*, BSTArrayHeapAllocator>
struct BSLogPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSLog_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSLogPtrArray::BSTArray_BSLog_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSLog_BSTArrayHeapAllocator_dtor

// @f4 0x141cf4e80
namespace ns_LogWriteThread_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void LogWriteThread_dtor(void*, int);

void* LogWriteThread_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    LogWriteThread_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_LogWriteThread_scalar_deleting_dtor

// @f4 0x141cf4ee0  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSLog_BSTArrayHeapAllocator_Add {
// BSTArray<void*> on the heap allocator.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    uint32_t push_back(void* const& item);
};

// src: reasoned name (BSTArray push_back: appends one slot, copies the pointer into it and returns its index)
uint32_t PointerArray::push_back(void* const& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(void*));
    if (index != 0xFFFFFFFF) {
        new (static_cast<void**>(allocator.data) + index) void*(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_BSLog_BSTArrayHeapAllocator_Add

// @f4 0x141cf4f40  bscore/BSTArray.inl:731
namespace ns_BSTArray_BSLog_BSTArrayHeapAllocator_AddUninitialized {
struct BSLog;  // BSLog

// BSTArray<BSLog*, BSTArrayHeapAllocator>
struct BSLogPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSLogPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSLog*));
}
}   // namespace ns_BSTArray_BSLog_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x141cf4f80  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSLog_BSTArrayHeapAllocator_Clear {
struct BSLog;  // BSLog

// BSTArray<BSLog*, BSTArrayHeapAllocator>
struct BSLogPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSLogPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSLog_BSTArrayHeapAllocator_Clear

// @f4 0x141cf4fc0  bscore/BSTArray.inl:1478
namespace ns_BSTArray_BSLog_BSTArrayHeapAllocator_MoveItems {
struct BSLog;  // BSLog

// BSTArray<BSLog*, BSTArrayHeapAllocator>
struct BSLogPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSLogPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSLog*));
}
}   // namespace ns_BSTArray_BSLog_BSTArrayHeapAllocator_MoveItems

// @f4 0x141cf4ff0  bscore/bstsingleton.h:412
namespace ns_BSTSingletonImplicit_LogWriteThread_QInstance {
struct LS { volatile long v; };
extern LS BSTSingletonImplicit_LogWriteThread_QInstance_initBarrier;
extern "C" {
    extern int BSTSingletonImplicit_LogWriteThread_QInstance_local_static_guard;
    extern char BSTSingletonImplicit_LogWriteThread_QInstance_instance;
    extern char atexit_BSTSingletonImplicit_instance_LogWriteThread;
    void LogWriteThread_ctor(void*);
    void atexit_atonexit(void*);
    __declspec(dllimport) void __stdcall Sleep(uint32_t);
}

class Factory {
public:
    void* BSTSingletonImplicit_LogWriteThread_QInstance();
};

void* Factory::BSTSingletonImplicit_LogWriteThread_QInstance()
{
    long state = BSTSingletonImplicit_LogWriteThread_QInstance_initBarrier.v;
    if (state != 2) {
        long old = _InterlockedCompareExchange(&BSTSingletonImplicit_LogWriteThread_QInstance_initBarrier.v, 1, 0);
        state = old;
        if (old == 1) {
            for (uint32_t i = 0; ; ) {
                if (i < 10000) { ++i; Sleep(0); }
                else Sleep(1);
                state = BSTSingletonImplicit_LogWriteThread_QInstance_initBarrier.v;
                if (state != 1) break;
            }
        }
    }
    int flags = BSTSingletonImplicit_LogWriteThread_QInstance_local_static_guard;
    void* obj = &BSTSingletonImplicit_LogWriteThread_QInstance_instance;
    if (!(flags & 1)) {
        flags |= 1;
        BSTSingletonImplicit_LogWriteThread_QInstance_local_static_guard = flags;
        LogWriteThread_ctor(obj);
        atexit_atonexit(&atexit_BSTSingletonImplicit_instance_LogWriteThread);
    }
    if (state == 0) {
        _mm_mfence();
        BSTSingletonImplicit_LogWriteThread_QInstance_initBarrier.v = 2;
    }
    return obj;
}
}   // namespace ns_BSTSingletonImplicit_LogWriteThread_QInstance

// @f4 0x141cf50a0  bscore/BSTArray.inl:1040
void BSTArray_BSLog_BSTArrayHeapAllocator_Remove(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);

    if (count == array->elements.size) {
        if (array->allocator.data)
            array->elements.size = 0;
    } else {
        array->elements.MoveItems(array->allocator.data, first, first + count,
                                  array->elements.size - first - count, 8);
        array->elements.size -= count;
    }
}

// @f4 0x142bfebc0
namespace ns_atexit_BSTSingletonImplicit_instance_LogWriteThread {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BSTSingletonImplicit_LogWriteThread_QInstance_instance;
void LogWriteThread_dtor(void *object);

void atexit_BSTSingletonImplicit_instance_LogWriteThread() { LogWriteThread_dtor(&BSTSingletonImplicit_LogWriteThread_QInstance_instance); }
}   // namespace ns_atexit_BSTSingletonImplicit_instance_LogWriteThread
