// Functions of bsmain/BSLog in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include <time.h>
#include <windows.h>
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "types/BSLog.h"
#include "types/ScrapHeap.h"

// @f4 0x141cf37f0  bsmain/BSLog.cpp:298
namespace ns_BSLog_ctor {
// The game builds its lock members with BSSpinLock() : owningThread(0), lockCount(0) {}, a constructor the shared
// header does not declare yet; this member type does the same.
struct InitializedSpinLock : BSSpinLock
{
    InitializedSpinLock()
    {
        owningThread = 0;
        lockCount = 0;
    }
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned int MemoryManager_Instance_uiinitFence;
// MemoryManager::UpdateInitState (protected static in the game)
void MemoryManager_UpdateInitState(MemoryManager* apManager, unsigned int* apInitState);

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

class BSFixedString
{
public:
    BSFixedString();
    BSFixedString(const char* apString);
    ~BSFixedString();
    const char* pString;
};

// a list entry (named as in the shared symbol map)
class Entry
{
public:
    Entry();
    void* pUnk00;
    void* pUnk08;
};

class BSLog;

class BSLogManager
{
public:
    // registers a log that buffers its output
    void LogWriteThread_AddLog(BSLog* apLog);
};

// the log manager singleton
BSLogManager* BSTSingletonImplicit_LogWriteThread_QInstance();

class BSLog
{
public:
    BSLog(const char* apName, const char* apPath, bool abUnk, unsigned int auiUnk, unsigned int auiBufferSize);
    static void MakeLogPath(const char* apPath, BSFixedString& arLogPath);
    void CycleLog();

    BSFixedString kName;
    BSFixedString kLogPath;
    bool bUnk10;
    unsigned int uiUnk14;
    InitializedSpinLock kLock;      // +0x18
    char* pBuffer;                  // +0x20
    unsigned int uiBufferSize;      // +0x28
    char* pBufferPos;               // +0x30
    void* pUnk38;
    unsigned short usUnk40;
    Entry kEntry;         // +0x48
};

// src: PC_PDB_2019 0x141cf37f0
BSLog::BSLog(const char* asLogName, const char* asLogSubdir, bool abAddTimestamps, unsigned int auiLogsToKeep, unsigned int auiBufferSize) :
    kName(asLogName),
    bUnk10(abAddTimestamps),
    uiUnk14(auiLogsToKeep ? auiLogsToKeep : 1),
    pBuffer(0),
    uiBufferSize(auiBufferSize),
    pBufferPos(0),
    pUnk38(0),
    usUnk40(0)
{
    if (auiBufferSize)
    {
        pBuffer = static_cast<char*>(GetMemoryManager().Allocate(auiBufferSize, 0, false));
        pBufferPos = pBuffer;
    }
    MakeLogPath(asLogSubdir, kLogPath);
    CycleLog();
    if (pBuffer)
        BSTSingletonImplicit_LogWriteThread_QInstance()->LogWriteThread_AddLog(this);
}
}   // namespace ns_BSLog_ctor

// @f4 0x141cf3990  bsmain/BSLog.cpp:331
namespace ns_BSLog_CycleLog {
class BSFixedString {
public:
    void *entry;
    BSFixedString();
    ~BSFixedString();
    const char *QString() const;
    BSFixedString &operator=(const char *);
    BSFixedString &operator=(const BSFixedString &);
};
class BSSystemFile {
public:
    enum AccessMode { Write = 2 };
    enum OpenMode { Create = 2 };
    unsigned uiFlags;
    void *hFile;
    BSSystemFile();
    BSSystemFile(const char *, AccessMode, OpenMode, bool, unsigned __int64, bool);
    ~BSSystemFile();
    BSSystemFile &operator=(BSSystemFile &&);
};
extern bool CreateFolderAndParents(const char *);
extern int BSSystemFile_DeleteFileA(const char *);
extern int BSSystemFile_RenameFile(const char *, const char *, bool);
extern int BSsprintf_char_uint64(char *, size_t, const char *, ...);
class BSLog {
    BSFixedString sLogName, sLogPath;
    bool bAddTimestamps;
    unsigned uiLogsToKeep;
    BSSpinLock kBufferLock;
    char *pBuffer;
    unsigned uiBufferSizeC;
    char *pWritePos, *pReadPos;
    bool bFolderExists, bFileOpen;
    BSSystemFile kLog;
public:
    static void MakeLogFilename(const char *, const char *, unsigned, BSFixedString &);
    bool WriteEntry(const char *, bool);
    void CycleLog();
};
// src: PC_PDB_2019 0x141cf3990
void BSLog::CycleLog() {
    BSAutoLock<BSSpinLock> guard(kBufferLock);
    bool cycled = false;
    if (bFileOpen) {
        WriteEntry("Log cycled closed", true);
        kLog = BSSystemFile();
        bFileOpen = false;
        cycled = true;
    }
    if (!bFolderExists) {
        CreateFolderAndParents(sLogPath.QString());
        bFolderExists = true;
    }
    BSFixedString sdestFileAndPath;
    if (uiLogsToKeep > 1) {
        BSFixedString ssourceFileAndPath;
        const char *name = sLogName.QString();
        const char *path = sLogPath.QString();
        MakeLogFilename(path, name, uiLogsToKeep - 1, sdestFileAndPath);
        BSSystemFile_DeleteFileA(sdestFileAndPath.QString());
        for (int i = uiLogsToKeep - 2; i >= 0; --i) {
            const char *name = sLogName.QString();
            const char *path = sLogPath.QString();
            bool separated = true;
            if (path && *path) {
                char last = path[strlen(path) - 1];
                separated = last == '/' || last == '\\';
            }
            char sep[2] = { separated ? '\0' : '\\', '\0' };
            char buf[260];
            BSsprintf_char_uint64(buf, sizeof buf, "%s%s%s.%u.log", path, sep, name, i);
            for (char *c = buf; c != buf + sizeof buf && *c; ++c) {
                if (*c == '/') *c = '\\';
            }
            ssourceFileAndPath = buf;
            BSSystemFile_RenameFile(ssourceFileAndPath.QString(), sdestFileAndPath.QString(), true);
            sdestFileAndPath = ssourceFileAndPath;
        }
    } else {
        MakeLogFilename(sLogPath.QString(), sLogName.QString(), 0, sdestFileAndPath);
    }
    kLog = BSSystemFile(sdestFileAndPath.QString(), BSSystemFile::Write, BSSystemFile::Create, false, 0, false);
    if (!(kLog.uiFlags & 0x3fffffff)) {
        bFileOpen = true;
        char smsg[260];
        if (cycled) BSsprintf_char_uint64(smsg, sizeof smsg, "%s log cycled open (%s)", sLogName.QString(), "PC-64");
        else BSsprintf_char_uint64(smsg, sizeof smsg, "%s log opened (%s)", sLogName.QString(), "PC-64");
        WriteEntry(smsg, false);
    } else {
        kLog = BSSystemFile();
    }
}
}   // namespace ns_BSLog_CycleLog

// @f4 0x141cf3d20  bsmain/BSLog.cpp:407
class MemoryManager;
extern unsigned MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
extern void MemoryManager_UpdateInitState(char *apInstanceBuffer, unsigned *apuiInitFence);
extern ScrapHeap *MemoryManager_GetThreadScrapHeap(MemoryManager *self);
extern void *ScrapHeap_Allocate(ScrapHeap *self, size_t aSize, size_t aAlignment);
extern int BSsprintf_char_uint64(char *apDest, size_t auiSize, const char *apFormat, ...);
extern bool BSLog_WriteData(BSLog *self, char *apBuffer, unsigned auiBytes, bool abFlush);
extern void ScrapHeap_Deallocate(ScrapHeap *self, void *apMem);

static inline ScrapHeap *GetThreadScrapHeap() {
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_GetThreadScrapHeap(reinterpret_cast<MemoryManager *>(MemoryManager_Instance_cbuffer));
}

class BSLogLock {
    BSSpinLock *lock;
public:
    explicit BSLogLock(BSSpinLock& value) : lock(&value) { lock->Lock(); }
    ~BSLogLock() { if (lock) lock->Unlock(); }
};

// src: PC_PDB_2019 0x141cf3d20
bool BSLog::WriteEntry(const char *asEntry, bool abFlush) {
    BSLogLock guard(kBufferLock);
    if (bFileOpen && asEntry) {
        unsigned length = static_cast<unsigned>(strlen(asEntry));
        bool addNewline = !length || asEntry[length - 1] != '\n';
        unsigned bytes = length + (addNewline ? 1u : 0u);
        char *buffer;
        if (bAddTimestamps) {
            time_t now;
            time(&now);
            struct tm local;
            localtime_s(&local, &now);
            char stimestamp[260];
            strftime(stimestamp, sizeof(stimestamp), "[%m/%d/%Y - %I:%M:%S%p]", &local);
            bytes += static_cast<unsigned>(strlen(stimestamp)) + 1;
            unsigned capacity = bytes + 1;
            buffer = static_cast<char *>(ScrapHeap_Allocate(GetThreadScrapHeap(), capacity, 8));
            BSsprintf_char_uint64(buffer, capacity, "%s %s%s", stimestamp, asEntry, addNewline ? "\n" : "");
        } else {
            unsigned capacity = bytes + 1;
            buffer = static_cast<char *>(ScrapHeap_Allocate(GetThreadScrapHeap(), capacity, 8));
            BSsprintf_char_uint64(buffer, capacity, "%s%s", asEntry, addNewline ? "\n" : "");
        }
        BSLog_WriteData(this, buffer, bytes, abFlush);
        ScrapHeap_Deallocate(GetThreadScrapHeap(), buffer);
    }
    return false;
}

// @f4 0x141cf4480  bsmain/BSLog.cpp:49
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_LogWriteThread_ctor {
#define BSTARRAY_SPECIAL_MEMBERS

// The game builds its lock members with BSSpinLock() : owningThread(0), lockCount(0) {}, a constructor the shared
// header does not declare yet; this member type does the same.
struct InitializedSpinLock : BSSpinLock
{
    InitializedSpinLock()
    {
        owningThread = 0;
        lockCount = 0;
    }
};


class BSThread
{
public:
    enum StackSize
    {
        STACK_16K = 0x4000
    };
    BSThread();
    virtual ~BSThread();
    bool Initialize(StackSize aeStackSize, const char* apName);
    void SetThreadPriority(int aiPriority);
    // the thread's debug name
    void SetName(const char* apName);
    // the thread's processor
    void SetThreadProcessor(int aiProcessor);
    char cUnk08[0x48];
};


struct WriteFlags
{
    WriteFlags() : bUnk00(true), bUnk01(true) {}
    bool bUnk00;
    bool bUnk01;
};

namespace
{
class LogWriteThread : public BSThread
{
public:
    LogWriteThread();
    virtual ~LogWriteThread();

    HANDLE hWriteEvent;                 // +0x50
    WriteFlags kFlags;
    InitializedSpinLock kLock;          // +0x5C
    BSTArray<BSLog*, BSTArrayHeapAllocator> kLogs;   // +0x68
};

// src: PC_PDB_2019 0x141cf4480
LogWriteThread::LogWriteThread() : hWriteEvent(CreateEventA(0, FALSE, FALSE, 0))
{
    Initialize(STACK_16K, "BSLogWriteThread");
    SetName("BSLogWriteThread");
    SetThreadProcessor(5);
    SetThreadPriority(-2);
}
}
}   // namespace ns_LogWriteThread_ctor
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x141cf45e0  bsmain/BSLog.cpp:72
namespace ns_LogWriteThread_AddLog {
class BSLog;
struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) {
        target->Lock();
    }
    ~LockGuard() {
        if (target) target->Unlock();
    }
    BSSpinLock* target;
};

struct Arr {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
};

struct LogWriteThread {
    uint8_t unk0[0x5c];
    BSSpinLock lock;
    uint32_t unk64;
    Arr kLogs;
    void AddLog(BSLog* item);
};

void LogWriteThread::AddLog(BSLog* apLog) {
    LockGuard guard(&lock);
    Arr* arr = &kLogs;
    uint32_t n = arr->base.size;
    int found = -1;
    for (uint32_t i = 0; i < n && found == -1; ++i) {
        if (reinterpret_cast<void**>(arr->alloc.data)[i] == apLog) {
            found = static_cast<int>(i);
        }
    }
    if (found == -1) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&arr->alloc);
        uint32_t idx = arr->base.AddUninitialized(functor, arr->alloc.capacity, sizeof(void*));
        if (idx != static_cast<uint32_t>(-1)) {
            void** slot = &reinterpret_cast<void**>(arr->alloc.data)[idx];
            if (slot) {
                *slot = apLog;
            }
        }
    }
}
}   // namespace ns_LogWriteThread_AddLog
