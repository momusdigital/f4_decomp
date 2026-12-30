#include "f4_common.h"
#include "MemoryManager.h"
#include <string.h>
#include "types/_FILETIME.h"
#include "types/ScrapHeap.h"



class BSSystemFileAsyncFunctor {
public:
    BSSystemFileAsyncFunctor()
        : uiState(0)
    {
        memset(Data, 0, sizeof(Data));
    }

    virtual ~BSSystemFileAsyncFunctor() {}

    bool Wait(bool abBlock);

    // Cross-thread async completion state polled in BSSystemFileAsyncFunctor::Wait (0x141b47dc0).
    volatile uint32_t uiState;
    uint32_t uiRequestingThread;
    uint64_t Data[4];
};

class BSSystemFile {
public:
    enum ErrorCode {
        kErrorNone = 0,
    };

    enum AccessMode {
        kAccessReadWrite = 1,
    };

    enum OpenMode {
        kOpenCreateAlways = 2,
    };

    struct Info {
        _FILETIME AccessTime;
        _FILETIME ModifyTime;
        _FILETIME CreateTime;
        uint64_t uiFileSize;
    };

    BSSystemFile();
    BSSystemFile(const char* apName, AccessMode aeAccess, OpenMode aeOpen, bool abAsync, uint64_t auiBufferSize = 0)
    {
        uiFlags = abAsync ? 0x80000000u : 0u;
        SetLastError(DoOpen(apName, aeAccess, aeOpen, auiBufferSize));
    }

    ~BSSystemFile()
    {
        DoClose();
    }

    BSSystemFile& operator=(BSSystemFile&& arOther);

    void WriteAsync(const void* apBuffer, uint64_t auiBytes, uint64_t auiOffset, BSSystemFileAsyncFunctor& arFunctor)
    {
        SetLastError(DoWriteAsync(apBuffer, auiBytes, auiOffset, arFunctor));
    }

    void ReadAsync(void* apBuffer, uint64_t auiBytes, uint64_t auiOffset, BSSystemFileAsyncFunctor& arFunctor)
    {
        SetLastError(DoReadAsync(apBuffer, auiBytes, auiOffset, arFunctor));
    }

    void GetInfo(Info& arInfo)
    {
        SetLastError(DoGetInfo(arInfo));
    }

    void SetLastError(ErrorCode aeError)
    {
        uiFlags &= 0x80000000u;
        uiFlags |= static_cast<uint32_t>(aeError);
    }

    static ErrorCode SetTime(const char* apName, const _FILETIME* apCreate, const _FILETIME* apAccess, const _FILETIME* apModify);
    static ErrorCode DeleteFileA(const char* apName);

private:
    ErrorCode DoOpen(const char* apName, AccessMode aeAccess, OpenMode aeOpen, uint64_t auiBufferSize);
    ErrorCode DoReadAsync(void* apBuffer, uint64_t auiBytes, uint64_t auiOffset, BSSystemFileAsyncFunctor& arFunctor) const;
    ErrorCode DoWriteAsync(const void* apBuffer, uint64_t auiBytes, uint64_t auiOffset, BSSystemFileAsyncFunctor& arFunctor) const;
    ErrorCode DoGetInfo(Info& arInfo) const;
    void DoClose();

    uint32_t uiFlags;
    void* hFile;
};

// src: PC_PDB_2019 0x141b470c0
void UnitTestBSSystemFile()
{
    void* buffer = MemoryManager::Instance().GetThreadScrapHeap()->Allocate(0x800, 0x800);
    strcpy_s(static_cast<char*>(buffer), 0x800, "This is a test string!");

    BSSystemFile testfile("testfile.txt", BSSystemFile::kAccessReadWrite, BSSystemFile::kOpenCreateAlways, true);
    BSSystemFileAsyncFunctor functor;

    testfile.WriteAsync(buffer, 0x800, 0, functor);
    functor.Wait(true);

    memset(buffer, 0xba, 0x800);

    testfile.ReadAsync(buffer, 0x800, 0, functor);
    functor.Wait(true);

    MemoryManager::Instance().GetThreadScrapHeap()->Deallocate(buffer);

    BSSystemFile::Info info;
    testfile.GetInfo(info);
    testfile = BSSystemFile();

    BSSystemFile::SetTime("testfile.txt", &info.CreateTime, &info.AccessTime, &info.ModifyTime);
    BSSystemFile::DeleteFileA("testfile.txt");
}
