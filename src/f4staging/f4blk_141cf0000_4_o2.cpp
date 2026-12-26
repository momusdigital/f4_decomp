// src/f4staging/f4blk_141cf0000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSSpinLock.h"
#include "BSTSingletonImplicit.h"
#include <windows.h>
#include "BSTArray.h"
#include <intrin.h>
#include <string.h>
#include <stdlib.h>
#include <new>

// @f4 0x141cf4060
namespace f4m_141cf4060 {
int FUN_1400431d0(char* buffer, size_t size, const char* format, ...);
BSFixedString& FUN_141b41e70(BSFixedString* self, const char* text);

extern const char DAT_142e33780[];

// Builds "<directory><separator><name>.<number>.log" into the result string, using backslash separators.
void FUN_141cf4060(const char* directory, const char* name, uint32_t number, BSFixedString* result)
{
    char buffer[0x104];
    bool endsWithSlash = true;

    if (directory && *directory) {
        const char* end = directory + strlen(directory);
        char last = end[-1];
        endsWithSlash = (last == '/' || last == '\\');
    }
    char separator[2] = { endsWithSlash ? 0 : '\\', 0 };
    FUN_1400431d0(buffer, sizeof(buffer), DAT_142e33780, directory, separator, name, number);
    char* cursor = buffer;
    do {
        char c = *cursor;
        if (!c)
            break;
        if (c == '/')
            *cursor = '\\';
    } while (++cursor != buffer + sizeof(buffer));
    FUN_141b41e70(result, buffer);
}
}   // namespace f4m_141cf4060

// @f4 0x141cf4130
namespace f4m_141cf4130 {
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
}   // namespace f4m_141cf4130

// @f4 0x141cf4320
namespace f4m_141cf4320 {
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

extern bool FUN_141cf4c40(BSSystemFile &akFile, char *pBuffer, unsigned int auiBufferLength);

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
unsigned int FUN_141cf4440(const BSLog *log) {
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
    unsigned int uiUsed = uiBufferSizeC - FUN_141cf4440(this);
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
    bResult = FUN_141cf4c40(kLog, pStart, uiFirst);
    if (bResult && pSecond && uiSecond)
      bResult = FUN_141cf4c40(kLog, pSecond, uiSecond);
    if (pReadPos == pWritePos)
      pReadPos = 0;
  }
  if (bResult && abFlushFile)
    bResult = kLog.Flush() == BSSystemFile::EC_NONE;
  return bResult;
}
}   // namespace f4m_141cf4320

// @f4 0x141cf4440
namespace f4m_141cf4440 {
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
}   // namespace f4m_141cf4440

// @f4 0x141cf4530
namespace f4m_141cf4530 {
extern uint8_t DAT_142e336d0[];
extern "C" __declspec(dllimport) void __stdcall Sleep(uint32_t);
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void *);
extern "C" __declspec(dllimport) int __stdcall SetEvent(void *);
extern void FUN_141b10fc0(uint64_t);
extern void FUN_141b111f0(uint64_t);
extern void FUN_141b11250(uint64_t);
extern void FUN_141b159c0(uint64_t);

void FUN_141cf4530(uint64_t *argument1)
{
  char value1;

  *(uint8_t *)(argument1 + 0xb) = 0;
  *argument1 = reinterpret_cast<uint64_t>(DAT_142e336d0);
  SetEvent((void *)(argument1[10]));
  value1 = *(char *)((int64_t)argument1 + 0x59);
  while (value1 != '\0') {
    Sleep((uint32_t)(0x14));
    value1 = *(char *)((int64_t)argument1 + 0x59);
  }
  if (argument1[0xd] != 0) {
    FUN_141b111f0((uint64_t)(argument1 + 0xd));
    *(uint32_t *)(argument1 + 0xf) = 0;
    if (argument1[0xd] != 0) {
      FUN_141b111f0((uint64_t)(argument1 + 0xd));
      *(uint32_t *)(argument1 + 0xf) = 0;
    }
  }
  FUN_141b10fc0((uint64_t)(argument1 + 0xf));
  FUN_141b11250((uint64_t)(argument1 + 0xd));
  CloseHandle((void *)(argument1[10]));
  FUN_141b159c0((uint64_t)(argument1));
  return;
}
}   // namespace f4m_141cf4530

// @f4 0x141cf46c0
namespace f4m_141cf46c0 {
struct BSLog;

void FUN_1400244d0(BSSpinLock* apLock, const char* apName);  // BSSpinLock::Lock  // src: PDB 1.10.155
void FUN_141b10d10(void* apBase, void* apBuffer, uint32_t aFrom, uint32_t aTo, uint32_t aCount, uint32_t aElemSize);  // BSTArrayBase::MoveItems  // src: PDB 1.10.155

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
};

// Removes a log from the writer's queue.  // src: PDB 1.10.155
void FUN_141cf46c0(LogWriteThread* this_, BSLog* apLog)
{
    BSSpinLock* pLock = &this_->kArrayLock;
    FUN_1400244d0(pLock, nullptr);

    uint32_t iSize = this_->kLogs.size;
    uint32_t found = 0xFFFFFFFFu;
    uint32_t i = 0;
    if (iSize != 0)
    {
        do
        {
            if (found != 0xFFFFFFFFu)
                break;
            if (((BSLog**)this_->kLogs.data)[i] == apLog)
                found = i;
            ++i;
        } while (i < iSize);
        if (found == 0xFFFFFFFFu)
            goto unlock;
        if (iSize == 1)
        {
            if (this_->kLogs.data != nullptr)
                this_->kLogs.size = 0;
        }
        else
        {
            FUN_141b10d10(&this_->kLogs.size, this_->kLogs.data, found, found + 1u,
                          iSize - found - 1u, sizeof(BSLog*));
            --this_->kLogs.size;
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
}   // namespace f4m_141cf46c0

// @f4 0x141cf47b0
namespace f4m_141cf47b0 {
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

class BSLog {
public:
    char logState[0x18];                                            // 0x0
    BSSpinLock kBufferLock;                                         // 0x18
    char* pBuffer;                                                  // 0x20
    const unsigned uiBufferSizeC;                                   // 0x28 (const in the PDB, as in submitted/0x141cf3d20)
};

// BSLog::FlushBufferToFile is private in the PDB (decorated ...AEAA...), so it is bound by address here.
extern bool FUN_141cf4320(BSLog* self, unsigned auiBytes, bool abFlushFile);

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
                FUN_141cf4320(pLog, bytes, false);
                pLog->kBufferLock.Unlock();
            }
        }
        kLock.Unlock();
    }
    bFinished = false;
    return 0;
}
}   // namespace f4m_141cf47b0

// @f4 0x141cf4960
namespace f4m_141cf4960 {
extern "C" __declspec(dllimport) int64_t __cdecl _time64(int64_t* destTime);
extern "C" __declspec(dllimport) int __cdecl _localtime64_s(void* tm, const int64_t* time);
extern "C" __declspec(dllimport) size_t __cdecl strftime(char* dest, size_t count, const char* format, const void* tm);
extern "C" char DAT_142c17a10;
extern "C" char DAT_142c17c30;
extern "C" char DAT_142c17c18;
extern "C" char DAT_142e336f8;

extern "C" size_t FUN_141cf4960(char* dest, uint32_t count)
{
    int64_t t;
    _time64(&t);
    uint8_t tm[0x30];
    _localtime64_s(tm, &t);
    return strftime(dest, count, &DAT_142e336f8, tm);
}
}   // namespace f4m_141cf4960

// @f4 0x141cf49c0
namespace f4m_141cf49c0 {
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
}   // namespace f4m_141cf49c0

// @f4 0x141cf4ac0
namespace f4m_141cf4ac0 {
extern "C" {
    typedef errno_t (*StrcpyS)(char *, size_t, const char *);
    typedef errno_t (*SplitpathS)(const char *, char *, size_t, char *, size_t, char *, size_t, char *, size_t);
    typedef errno_t (*MakepathS)(char *, size_t, const char *, const char *, const char *, const char *);
    extern StrcpyS __imp_strcpy_s;
    extern SplitpathS __imp__splitpath_s;
    extern MakepathS __imp__makepath_s;
    int FUN_141b56bd0(const char *);
    bool FUN_141cf4ac0(const char *);
}

bool FUN_141cf4ac0(const char *path)
{
    char buf[260];
    __imp_strcpy_s(buf, sizeof(buf), path);
    size_t len = strlen(path);
    if (buf[len - 1] == '/' || buf[len - 1] == '\\')
        buf[len - 1] = 0;
    int err = FUN_141b56bd0(buf);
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
    bool r = FUN_141cf4ac0(parent);
    if (r) {
        int e2 = FUN_141b56bd0(buf);
        r = (e2 == 0 || e2 == 3);
    }
    return r;
}
}   // namespace f4m_141cf4ac0

// @f4 0x141cf4c40
namespace f4m_141cf4c40 {
int FUN_141b47920(__int64, __int64, __int64, __int64);

int FUN_141cf4c40(__int64 obj, __int64 value, int value2)
{
    __int64 value3;
    __int64 value4;
    __int64 value5;
    unsigned char flag;
    unsigned int value6;
    value3 = value;
    value4 = (unsigned int)value2;
    value5 = 0;
    flag = 1;
    if (value2 != (unsigned int)0) {
        again:
        if (flag != 0) {
            value6 = FUN_141b47920(obj, value3, value4, (__int64)&value5);
            *(int*)obj &= -2147483647 - 1;
            *(int*)obj |= (int)value6;
            if (value6 != 0) {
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
}   // namespace f4m_141cf4c40

// @f4 0x141cf4d30
namespace f4m_141cf4d30 {
struct ArrayItem;

struct PointerArray
{
    ArrayItem** entries;
    uint32_t capacity;
    uint32_t growthCount;
    uint32_t count;

    int32_t FUN_141cf4d30(ArrayItem* const& item, uint32_t start) const;
};

int32_t PointerArray::FUN_141cf4d30(ArrayItem* const& item, uint32_t start) const
{
    int32_t found = -1;
    const uint32_t entryCount = count;
    for (uint32_t index = start; index < entryCount && found == -1; ++index)
    {
        if (entries[index] == item)
            found = index;
    }
    return found;
}
}   // namespace f4m_141cf4d30

// @f4 0x141cf4d80
namespace f4m_141cf4d80 {
struct BSLog;  // BSLog

// BSTArray<BSLog*, BSTArrayHeapAllocator>
struct BSLogPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find(BSLogPtrArray& array, BSLog*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSLog**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_141cf4d80

// @f4 0x141cf4dd0
namespace f4m_141cf4dd0 {
extern "C" {
void FUN_141b10fd0(void* self);
void FUN_141b10d00(void* self);
}

// FUN_141cf4dd0: construct the array allocator and base, then return it.
void* FUN_141cf4dd0(void* array)
{
    FUN_141b10fd0(array);
    FUN_141b10d00((char*)array + 0x10);
    return array;
}
}   // namespace f4m_141cf4dd0

// @f4 0x141cf4e00
namespace f4m_141cf4e00 {
struct BSLog;  // BSLog
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSLog*, BSTArrayHeapAllocator>
struct BSLogPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_141cf4e00();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSLogPtrArray::FUN_141cf4e00()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_141cf4e00

// @f4 0x141cf4e80
namespace f4m_141cf4e80 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141cf4530(void*, int);

void* FUN_141cf4e80(void* apArg1, int apArg2)
{
    FUN_141cf4530(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_141cf4e80

// @f4 0x141cf4ee0
namespace f4m_141cf4ee0 {
// BSTArray<void*> on the heap allocator.
struct PointerArray141cf4ee0 {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    uint32_t push_back(void* const& item);
};

// src: reasoned name (BSTArray push_back: appends one slot, copies the pointer into it and returns its index)
uint32_t PointerArray141cf4ee0::push_back(void* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(void*));
    if (index != 0xFFFFFFFF) {
        new (static_cast<void**>(allocator.data) + index) void*(item);
    }
    return index;
}
}   // namespace f4m_141cf4ee0

// @f4 0x141cf4f40
namespace f4m_141cf4f40 {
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
}   // namespace f4m_141cf4f40

// @f4 0x141cf4f80
namespace f4m_141cf4f80 {
struct BSLog;  // BSLog

// BSTArray<BSLog*, BSTArrayHeapAllocator>
struct BSLogPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSLogPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_141cf4f80

// @f4 0x141cf4fc0
namespace f4m_141cf4fc0 {
struct BSLog;  // BSLog

// BSTArray<BSLog*, BSTArrayHeapAllocator>
struct BSLogPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSLogPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSLog*));
}
}   // namespace f4m_141cf4fc0

// @f4 0x141cf4ff0
namespace f4m_141cf4ff0 {
struct LS { volatile long v; };
extern LS DAT_14609bca0;
extern "C" {
    extern int DAT_14609bd30;
    extern char DAT_14609bcb0;
    extern char DAT_142bfebc0;
    void FUN_141cf4480(void*);
    void FUN_142936bcc(void*);
    __declspec(dllimport) void __stdcall Sleep(uint32_t);
}

class Factory {
public:
    void* FUN_141cf4ff0();
};

void* Factory::FUN_141cf4ff0()
{
    long state = DAT_14609bca0.v;
    if (state != 2) {
        long old = _InterlockedCompareExchange(&DAT_14609bca0.v, 1, 0);
        state = old;
        if (old == 1) {
            for (uint32_t i = 0; ; ) {
                if (i < 10000) { ++i; Sleep(0); }
                else Sleep(1);
                state = DAT_14609bca0.v;
                if (state != 1) break;
            }
        }
    }
    int flags = DAT_14609bd30;
    void* obj = &DAT_14609bcb0;
    if (!(flags & 1)) {
        flags |= 1;
        DAT_14609bd30 = flags;
        FUN_141cf4480(obj);
        FUN_142936bcc(&DAT_142bfebc0);
    }
    if (state == 0) {
        _mm_mfence();
        DAT_14609bca0.v = 2;
    }
    return obj;
}
}   // namespace f4m_141cf4ff0
