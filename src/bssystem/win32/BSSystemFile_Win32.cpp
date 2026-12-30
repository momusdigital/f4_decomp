// Functions of bssystem/win32/BSSystemFile_Win32 in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include <utility>
#include <windows.h>
#include <intrin.h>
#include "shared/BSSystemFile.h"

// @f4 0x141b473a0  bssystem/win32/BSSystemFile_Win32.cpp:42
namespace ns_BSSystemFile_ctor_BSSystemFile_Win32 {
// src: reasoned
struct Entry
{
    Entry();

    uint32_t count; // 0x00
    uint32_t unk04;
    int64_t  index; // 0x08, -1 when unset
};

// Constructor.
Entry::Entry() : count(1), index(-1)
{
}
}   // namespace ns_BSSystemFile_ctor_BSSystemFile_Win32

// @f4 0x141b473c0  bssystem/win32/BSSystemFile_Win32.cpp:49
namespace ns_BSSystemFile_ctor_BSSystemFile_Win32_2 {
extern "C" {
    void BSSystemFile_Invalidate(void* param_rdx);
}

struct TargetData {
    uint32_t unk_field_0;
    uint64_t unk_field_8;
};

struct BSSystemFile {
    uint32_t unk_field_0;
    uint64_t unk_field_8;
};

TargetData* BSSystemFile_ctor_BSSystemFile_Win32_2(TargetData* self, BSSystemFile& aRhs) {
    self->unk_field_0 = aRhs.unk_field_0;
    self->unk_field_8 = aRhs.unk_field_8;
    BSSystemFile_Invalidate(&aRhs);
    return self;
}
}   // namespace ns_BSSystemFile_ctor_BSSystemFile_Win32_2

// @f4 0x141b473f0  bssystem/win32/BSSystemFile_Win32.cpp:61
namespace ns_BSSystemFile_ctor_BSSystemFile_Win32_3 {
extern "C" {
    void BSSystemFile_Invalidate(void* param_rdx);
}

struct TargetData {
    uint32_t unk_field_0;
    uint64_t unk_field_8;
};

struct BSSystemFile {
    uint32_t unk_field_0;
    uint64_t unk_field_8;
};

TargetData* BSSystemFile_ctor_BSSystemFile_Win32_3(TargetData* self, BSSystemFile* aRhs) {
    self->unk_field_0 = aRhs->unk_field_0;
    self->unk_field_8 = aRhs->unk_field_8;
    BSSystemFile_Invalidate(aRhs);
    return self;
}
}   // namespace ns_BSSystemFile_ctor_BSSystemFile_Win32_3

// @f4 0x141b47420  bssystem/win32/BSSystemFile_Win32.cpp:72
namespace ns_BSSystemFile_operator_assign_BSSystemFile_Win32 {
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* handle);
extern "C" void BSSystemFile_Invalidate(void* self);

struct Handle {
    uint32_t unk00;
    uint32_t pad04;
    void* handle;
};

extern "C" Handle* BSSystemFile_operator_assign_BSSystemFile_Win32(Handle* self, Handle* aRhs)
{
    void* handle = self->handle;
    if (handle != reinterpret_cast<void*>(-1)) {
        CloseHandle(handle);
    }
    self->unk00 = aRhs->unk00;
    self->handle = aRhs->handle;
    BSSystemFile_Invalidate(aRhs);
    return self;
}
}   // namespace ns_BSSystemFile_operator_assign_BSSystemFile_Win32

// @f4 0x141b47470  bssystem/win32/BSSystemFile_Win32.cpp:92
// Reasoned: swaps the contents with another (id, pointer); returns this.
struct BSSystemFile_operator_assign_BSSystemFile_Win32_2_Handle
{
    BSSystemFile_operator_assign_BSSystemFile_Win32_2_Handle* BSSystemFile_operator_assign_BSSystemFile_Win32_2(BSSystemFile_operator_assign_BSSystemFile_Win32_2_Handle* other);

    uint32_t id;    // 0x00
    void*    value; // 0x08
};

BSSystemFile_operator_assign_BSSystemFile_Win32_2_Handle* BSSystemFile_operator_assign_BSSystemFile_Win32_2_Handle::BSSystemFile_operator_assign_BSSystemFile_Win32_2(BSSystemFile_operator_assign_BSSystemFile_Win32_2_Handle* other)
{
    std::swap(id, other->id);
    std::swap(value, other->value);
    return this;
}

// @f4 0x141b474a0  bssystem/win32/BSSystemFile_Win32.cpp:634
namespace ns_operator_eq_BSSystemFile {
// src: reasoned layout: a handle at +8
struct Handle {
    void* unk00;   // 00
    void* value;   // 08
};

// src: reasoned; true when both handles hold the same value. Name unknown.
bool operator_eq_BSSystemFile(const Handle* arLhs, const Handle* arRhs)
{
    return arLhs->value == arRhs->value;
}
}   // namespace ns_operator_eq_BSSystemFile

// @f4 0x141b474c0  bssystem/win32/BSSystemFile_Win32.cpp:506
extern "C" __declspec(dllimport) int __stdcall DeleteFileA(const char* fileName);

// src: Windows import (DeleteFileA); 0 when the file was deleted, else error 6. Name unknown.
int BSSystemFile_DeleteFileA(const char* fileName)
{
    return DeleteFileA(fileName) ? 0 : 6;
}

// @f4 0x141b474f0  bssystem/win32/BSSystemFile_Win32.cpp:514
extern "C" __declspec(dllimport) int __stdcall CopyFileA(const char* from, const char* to, int failIfExists);

// src: Windows import (CopyFileA); 0 when the file was copied, else error 6. Name unknown.
int BSSystemFile_CopyFileA(const char* from, const char* to, bool failIfExists)
{
    return CopyFileA(from, to, failIfExists) ? 0 : 6;
}

// @f4 0x141b47520  bssystem/win32/BSSystemFile_Win32.cpp:524
extern unsigned char imp_DeleteFileA[];
extern unsigned char imp_MoveFileA[];
extern unsigned char imp_GetLastError[];
int BSTranslateFileError_ulong(int);

int BSSystemFile_RenameFile(__int64 apcOldPath, __int64 apcNewPath, unsigned char abFailIfExists)
{
    int ret_p2;
    unsigned int v1004;
    __int64 v1005;
    __int64 v1006;
    unsigned int v1011;
    unsigned int v1020;
    unsigned int v1021;
    __int64 v1025;
    unsigned int v1030;
    unsigned int v1039;
    unsigned int v1040;
    unsigned int v1041;
    __int64 v1042;
    __int64 v1043;
    unsigned int v1048;
    unsigned int v1061;
    unsigned int v1070;
    unsigned int v1074;
    unsigned int v1080;
    int t10;
    v1004 = (unsigned int)((unsigned char)(abFailIfExists));
    v1005 = (__int64)((__int64)(apcNewPath));
    v1006 = (__int64)((__int64)(apcOldPath));
    v1011 = (int)((int (*)(void))((__int64)(*(__int64*)imp_MoveFileA)))();
    if (v1011 != (unsigned int)0) {
        v1020 = (unsigned int)((unsigned int)0);
        v1021 = (unsigned int)(v1020);
        { ret_p2 = (int)((int)(v1021)); goto exit_p2; }
    }
    if ((unsigned char)(v1004) == (unsigned char)0) {
        v1025 = (__int64)(v1005);
        v1030 = (int)((int (*)(__int64))((__int64)(*(__int64*)imp_DeleteFileA)))((__int64)(v1025));
        v1039 = (unsigned int)((unsigned int)0);
        v1040 = (unsigned int)((int)6);
        v1041 = (unsigned int)((v1030 != (unsigned int)0) ? v1039 : v1040);
        if (v1041 == (unsigned int)0) {
            v1042 = (__int64)(v1005);
            v1043 = (__int64)(v1006);
            v1048 = (int)((int (*)(__int64, __int64))((__int64)(*(__int64*)imp_MoveFileA)))((__int64)(v1043), (__int64)(v1042));
            if (v1048 == (unsigned int)0) {
                v1061 = (int)((int (*)(void))((__int64)(*(__int64*)imp_GetLastError)))();
                v1070 = (unsigned int)(v1061);
                t10 = (int)BSTranslateFileError_ulong((int)((int)(v1070)));
                { ret_p2 = (int)(t10); goto exit_p2; }
            }
        }
        v1074 = (unsigned int)(v1041);
        { ret_p2 = (int)((int)(v1074)); goto exit_p2; }
    }
    v1080 = (unsigned int)((int)6);
    ret_p2 = (int)((int)(v1080));
    exit_p2:
    return ret_p2;
}

// @f4 0x141b475d0  bssystem/win32/BSSystemFile_Win32.cpp:553
namespace ns_BSSystemFile_SetTime {
struct _FILETIME {
    unsigned long dwLowDateTime;
    unsigned long dwHighDateTime;
};


extern "C" __declspec(dllimport) int __stdcall SetFileTime(void* file, const _FILETIME* created, const _FILETIME* accessed, const _FILETIME* written);
extern "C" __declspec(dllimport) unsigned long __stdcall GetLastError(void);

void BSSystemFile_ctor_char(BSSystemFile* out, const char* path, int create, int share, bool a, void* b, bool c);
void BSSystemFile_dtor(BSSystemFile* file);
unsigned int BSTranslateFileError_ulong(unsigned long err);

unsigned int BSSystemFile_SetTime(const char* apcPath, const _FILETIME* apCreateTime, const _FILETIME* apAccessTime, const _FILETIME* apWriteTime)
{
    BSSystemFile file;
    BSSystemFile_ctor_char(&file, apcPath, BSSystemFile::AM_RDWR, BSSystemFile::OM_NONE, false, 0, false);
    unsigned int result = file.uiFlags & 0x3fffffff;
    if (result == 0) {
        if (!SetFileTime(file.hFile, apCreateTime, apAccessTime, apWriteTime)) {
            result = BSTranslateFileError_ulong(GetLastError());
        }
    }
    BSSystemFile_dtor(&file);
    return result;
}
}   // namespace ns_BSSystemFile_SetTime

// @f4 0x141b47670  bssystem/win32/BSSystemFile_Win32.cpp:104
namespace ns_BSSystemFile_DoOpen {
class BSSystemFile
{
public:
    // enum value names are reasoned from the Win32 values DoOpen maps them to
    enum ErrorCode { kSuccess };
    enum AccessMode { kRead, kReadWrite, kWrite };
    enum OpenMode { kOpenExisting, kAppend, kCreateAlways, kTruncate, kCreateNew };
private:
    ErrorCode DoOpen(const char* apcPath, AccessMode aeAccessMode, OpenMode aeOpenMode,
                     unsigned __int64 auiInitialSizeHint);

    unsigned int uiFlags;
    void* hFile;
};

BSSystemFile::ErrorCode BSTranslateFileError(unsigned long error);

// src: PC_PDB_2019 0x141b47670
BSSystemFile::ErrorCode BSSystemFile::DoOpen(const char* apcPath, AccessMode aeAccessMode,
                                             OpenMode aeOpenMode, unsigned __int64 auiInitialSizeHint)
{
    DWORD access = 0;
    DWORD disposition = 0;
    switch (aeAccessMode)
    {
    case kRead:      access = GENERIC_READ; break;
    case kReadWrite: access = GENERIC_READ | GENERIC_WRITE; break;
    case kWrite:     access = GENERIC_WRITE; break;
    }

    switch (aeOpenMode)
    {
    case kOpenExisting: disposition = OPEN_EXISTING; break;
    case kAppend:       disposition = OPEN_EXISTING; break;
    case kCreateAlways: disposition = CREATE_ALWAYS; break;
    case kTruncate:     disposition = TRUNCATE_EXISTING; break;
    case kCreateNew:    disposition = CREATE_NEW; break;
    }

    DWORD attributes = FILE_FLAG_SEQUENTIAL_SCAN;
    if (uiFlags & 0x80000000)
        attributes |= FILE_FLAG_OVERLAPPED | FILE_FLAG_NO_BUFFERING;
    else if (uiFlags & 0x40000000)
        attributes |= FILE_FLAG_NO_BUFFERING;

    hFile = CreateFileA(apcPath, access, FILE_SHARE_READ, NULL, disposition, attributes, NULL);
    if (hFile == INVALID_HANDLE_VALUE && aeOpenMode == kAppend)
        hFile = CreateFileA(apcPath, access, FILE_SHARE_READ, NULL, CREATE_ALWAYS, attributes, NULL);

    ErrorCode result = hFile == INVALID_HANDLE_VALUE ? BSTranslateFileError(GetLastError()) : kSuccess;
    if (result == kSuccess && aeOpenMode == kAppend && !(uiFlags & 0x80000000))
    {
        LARGE_INTEGER position;
        position.QuadPart = 0;
        ErrorCode seekError = kSuccess;
        if (!SetFilePointerEx(hFile, position, &position, FILE_END))
            seekError = BSTranslateFileError(GetLastError());
        result = seekError;
    }
    return result;
}
}   // namespace ns_BSSystemFile_DoOpen

// @f4 0x141b477e0  bssystem/win32/BSSystemFile_Win32.cpp:188
namespace ns_BSSystemFile_DoRead {
extern "C" __declspec(dllimport) int __stdcall ReadFile(void* file, void* buffer, uint32_t size, uint32_t* read, void* overlapped);
extern "C" __declspec(dllimport) uint32_t __stdcall GetLastError(void);

int BSTranslateFileError_ulong(uint32_t error);

struct BSSystemFile
{
	uint32_t uiFlags;
	void* hFile;
    int DoRead(void* buffer, uint32_t size, uint64_t* bytesRead);
};

int BSSystemFile::DoRead(void* apvBuffer, uint32_t auiBytes, uint64_t* auiRead)
{
	int result = 6;
	*auiRead = 0;
	if (!(uiFlags & 0x80000000)) {
		uint32_t dwBytesRead = 0;
		if (!ReadFile(hFile, apvBuffer, auiBytes, &dwBytesRead, 0)) {
			result = BSTranslateFileError_ulong(GetLastError());
		} else {
			*auiRead = dwBytesRead;
			result = 0;
		}
	}
	return result;
}
}   // namespace ns_BSSystemFile_DoRead

// @f4 0x141b47850  bssystem/win32/BSSystemFile_Win32.cpp:213
namespace ns_BSSystemFile_DoReadAt {
class BSSystemFile
{
public:
	enum ErrorCode
	{
		BSSF_NONE = 0
	};

	unsigned int uiFlags;
	void* hFile;

private:
	ErrorCode DoReadAt(void* apvBuffer, unsigned __int64 auiBytes, unsigned __int64 auiPos, unsigned __int64& auiRead) const;
};

BSSystemFile::ErrorCode BSTranslateFileError(unsigned long error);

// src: PC_PDB_2019 0x141b47850
BSSystemFile::ErrorCode BSSystemFile::DoReadAt(void* apvBuffer, unsigned __int64 auiBytes, unsigned __int64 auiPos, unsigned __int64& auiRead) const
{
	DWORD dwBytesRead = 0;
	OVERLAPPED ol;
	ol.Offset = (DWORD)auiPos;
	ol.OffsetHigh = (DWORD)(auiPos >> 32);
	auiRead = 0;
	ol.hEvent = 0;
	ErrorCode eResult = BSSF_NONE;
	if (!ReadFile(hFile, apvBuffer, (DWORD)auiBytes, &dwBytesRead, &ol))
	{
		DWORD error = GetLastError();
		if (error == ERROR_IO_PENDING && GetOverlappedResult(hFile, &ol, &dwBytesRead, TRUE))
		{
			auiRead = dwBytesRead;
		}
		else
		{
			if (error == ERROR_IO_PENDING)
				error = GetLastError();
			if (error == ERROR_HANDLE_EOF)
				auiRead = dwBytesRead;
			else
				eResult = BSTranslateFileError(error);
		}
	}
	else
	{
		auiRead = dwBytesRead;
	}
	return eResult;
}
}   // namespace ns_BSSystemFile_DoReadAt

// @f4 0x141b47920  bssystem/win32/BSSystemFile_Win32.cpp:273
namespace ns_BSSystemFile_DoWrite {
extern "C" __declspec(dllimport) int __stdcall WriteFile(void* file, const void* buffer, uint32_t size, uint32_t* written, void* overlapped);
extern "C" __declspec(dllimport) uint32_t __stdcall GetLastError(void);

class BSSystemFile
{
public:
	enum ErrorCode { kNone = 0, kUnknown = 6 };
	uint32_t flags;
	void* handle;
	ErrorCode DoWrite(const void* apvBuffer, unsigned __int64 auiBytes, unsigned __int64& auiWrite) const;
};

BSSystemFile::ErrorCode BSTranslateFileError(unsigned long adwError);

// src: PC_PDB_2019 0x141b47920
BSSystemFile::ErrorCode BSSystemFile::DoWrite(const void* apvBuffer, unsigned __int64 auiBytes, unsigned __int64& auiWrite) const
{
	ErrorCode result = kUnknown;
	auiWrite = 0;
	if (!(flags & 0x80000000)) {
		uint32_t dwBytesWrite = 0;
		if (!WriteFile(handle, apvBuffer, (uint32_t)auiBytes, &dwBytesWrite, 0)) {
			result = BSTranslateFileError(GetLastError());
		} else {
			auiWrite = dwBytesWrite;
			result = kNone;
		}
	}
	return result;
}
}   // namespace ns_BSSystemFile_DoWrite

// @f4 0x141b47990  bssystem/win32/BSSystemFile_Win32.cpp:298
namespace ns_BSSystemFile_DoWriteAt {
class BSSystemFile
{
public:
	enum ErrorCode
	{
		BSSF_NONE = 0
	};

	unsigned int uiFlags;
	void* hFile;

private:
	ErrorCode DoWriteAt(const void* apvBuffer, unsigned __int64 auiBytes, unsigned __int64 auiPos, unsigned __int64& auiWrite) const;
};

BSSystemFile::ErrorCode BSTranslateFileError(unsigned long error);

// src: PC_PDB_2019 0x141b47990
BSSystemFile::ErrorCode BSSystemFile::DoWriteAt(const void* apvBuffer, unsigned __int64 auiBytes, unsigned __int64 auiPos, unsigned __int64& auiWrite) const
{
	OVERLAPPED ol;
	ol.Offset = (DWORD)auiPos;
	ol.OffsetHigh = (DWORD)(auiPos >> 32);
	DWORD dwBytesWrite = 0;
	auiWrite = 0;
	ol.hEvent = 0;
	ErrorCode eResult = BSSF_NONE;
	if (!WriteFile(hFile, apvBuffer, (DWORD)auiBytes, &dwBytesWrite, &ol))
	{
		DWORD error = GetLastError();
		if (error == ERROR_IO_PENDING && GetOverlappedResult(hFile, &ol, &dwBytesWrite, TRUE))
		{
			auiWrite = dwBytesWrite;
		}
		else
		{
			if (error == ERROR_IO_PENDING)
				error = GetLastError();
			eResult = BSTranslateFileError(error);
		}
	}
	else
	{
		auiWrite = dwBytesWrite;
	}
	return eResult;
}
}   // namespace ns_BSSystemFile_DoWriteAt

// @f4 0x141b47a60  bssystem/win32/BSSystemFile_Win32.cpp:353
namespace ns_BSSystemFile_DoSeek {
// A file stream: the high bit of the status word marks a closed stream, and the
// Windows file handle lives at offset 8.
struct BSSystemFile {
    uint32_t uiFlags;
    uint32_t unk04;
    void* hFile;
    int DoSeek(int64_t distance, unsigned long method, int64_t* outPos);
};

extern "C" __declspec(dllimport) int SetFilePointerEx(void* hFile, int64_t distance, int64_t* newPos, unsigned long method);
extern "C" __declspec(dllimport) unsigned long GetLastError();

int BSTranslateFileError_ulong(unsigned long error);

// Moves the stream's file position and reports the resulting offset.
// src: reasoned name from the routine's behaviour (SetFilePointerEx wrapper).
int BSSystemFile::DoSeek(int64_t aiOffset, unsigned long aeWhence, int64_t* auiPos)
{
    if (!(uiFlags & 0x80000000u)) {
        int64_t lPos = 0;
        if (!SetFilePointerEx(hFile, aiOffset, &lPos, aeWhence))
            return BSTranslateFileError_ulong(GetLastError());

        *auiPos = lPos;
        return ::BSSystemFile::EC_NONE;
    }
    return ::BSSystemFile::EC_FAILED;
}
}   // namespace ns_BSSystemFile_DoSeek

// @f4 0x141b47ad0  bssystem/win32/BSSystemFile_Win32.cpp:379
namespace ns_BSSystemFile_DoSetEndOfFile {
extern "C" __declspec(dllimport) int __stdcall SetEndOfFile(void* file);
extern "C" __declspec(dllimport) unsigned long __stdcall GetLastError();

int BSTranslateFileError_ulong(unsigned long error);

struct BSSystemFile {
    void* unk00;   // 00
    void* hFile;  // 08
    int DoSetEndOfFile() const;
};

// src: Windows import (SetEndOfFile, GetLastError); 0 on success, else the translated error (BSTranslateFileError_ulong). Name unknown.
int BSSystemFile::DoSetEndOfFile() const
{
    if (SetEndOfFile(hFile)) {
        return ::BSSystemFile::EC_NONE;
    }
    return BSTranslateFileError_ulong(GetLastError());
}
}   // namespace ns_BSSystemFile_DoSetEndOfFile

// @f4 0x141b47b00  bssystem/win32/BSSystemFile_Win32.cpp:386
namespace ns_BSSystemFile_DoGetSize {
extern "C" __declspec(dllimport) int __stdcall GetFileSizeEx(void* handle, void* size);

struct BSSystemFile {
    uint64_t unk00;
    void* hFile;
};

extern "C" int BSSystemFile_DoGetSize(const BSSystemFile* self, uint64_t* auiSize)
{
    int64_t size;
    if (GetFileSizeEx(self->hFile, &size)) {
        *auiSize = static_cast<uint64_t>(size);
        return ::BSSystemFile::EC_NONE;
    }
    *auiSize = 0;
    return ::BSSystemFile::EC_FAILED;
}
}   // namespace ns_BSSystemFile_DoGetSize

// @f4 0x141b47b50  bssystem/win32/BSSystemFile_Win32.cpp:416
extern "C" __declspec(dllimport) int __stdcall FlushFileBuffers(void* file);


// src: Windows import (FlushFileBuffers); 0 when the buffers were flushed, else error 6. Name unknown.
int BSSystemFile::DoFlush() const
{
    return FlushFileBuffers(hFile) ? 0 : 6;
}

// @f4 0x141b47b80  bssystem/win32/BSSystemFile_Win32.cpp:432
namespace ns_BSSystemFile_DoReadAsync {
typedef unsigned long DWORD;
typedef void* HANDLE;

struct _OVERLAPPED
{
    uintptr_t internal;
    uintptr_t internalHigh;
    DWORD Offset;
    DWORD OffsetHigh;
    HANDLE hEvent;
};

typedef void (__stdcall *ReadCompletion)(DWORD, DWORD, _OVERLAPPED*);

extern "C" __declspec(dllimport) DWORD __stdcall GetCurrentThreadId();
extern "C" __declspec(dllimport) DWORD __stdcall GetLastError();
extern "C" __declspec(dllimport) int __stdcall ReadFileEx(
    HANDLE file, void* buffer, DWORD bytes, _OVERLAPPED* operation, ReadCompletion callback);

struct BSSystemFileAsyncFunctor
{
    const void* dispatch;
    volatile int32_t status;
    DWORD issuingThread;
    _OVERLAPPED Data;
};

struct BSSystemFile
{
    uint32_t uiFlags;
    HANDLE file;

    int32_t BSSystemFile_DoReadAsync(void* destination, size_t length, uint64_t offset, BSSystemFileAsyncFunctor& request);
};

void __stdcall BSSystemFileIOCompletionRoutine(DWORD error, DWORD bytesRead, _OVERLAPPED* operation);
int32_t BSTranslateFileError_ulong(DWORD error);

int32_t BSSystemFile::BSSystemFile_DoReadAsync(void* apvBuffer, size_t auiBytes, uint64_t auiPos, BSSystemFileAsyncFunctor& arFunctor)
{
    const uint32_t asyncFlag = 0x80000000;
    if (uiFlags & asyncFlag)
    {
        arFunctor.Data.Offset = static_cast<DWORD>(auiPos);
        arFunctor.Data.hEvent = &arFunctor;
        arFunctor.Data.OffsetHigh = static_cast<DWORD>(auiPos >> 32);
        arFunctor.issuingThread = GetCurrentThreadId();
        arFunctor.status = -1;

        if (!ReadFileEx(file, apvBuffer, static_cast<DWORD>(auiBytes), &arFunctor.Data, BSSystemFileIOCompletionRoutine))
        {
            const DWORD error = GetLastError();
            arFunctor.status = 0;
            const DWORD endOfFile = 38;
            if (error != endOfFile)
                return BSTranslateFileError_ulong(error);
        }
        return ::BSSystemFile::EC_NONE;
    }
    return ::BSSystemFile::EC_FAILED;
}
}   // namespace ns_BSSystemFile_DoReadAsync

// @f4 0x141b47c40  bssystem/win32/BSSystemFile_Win32.cpp:477
namespace ns_BSSystemFile_DoWriteAsync {
// src: PDB 1.10.155
struct _OVERLAPPED {
    unsigned __int64 Internal;      // 0x00
    unsigned __int64 InternalHigh;  // 0x08
    unsigned long Offset;           // 0x10
    unsigned long OffsetHigh;       // 0x14
    void* hEvent;                   // 0x18
};


// src: PDB 1.10.155
struct BSSystemFileAsyncFunctor {
    unsigned char pad0[8];            // 0x00
    unsigned int uiState;             // 0x08
    unsigned int RequestingThread;    // 0x0c
    _OVERLAPPED Data;              // 0x10
};

extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId(void);
extern "C" __declspec(dllimport) unsigned long __stdcall GetLastError(void);
extern "C" __declspec(dllimport) int __stdcall WriteFileEx(
    void* hFile,
    const void* lpBuffer,
    unsigned long nNumberOfBytesToWrite,
    void* lpOverlapped,
    void (__stdcall* lpCompletionRoutine)(unsigned long, unsigned long, void*));

extern "C" int BSTranslateFileError_ulong(unsigned long error);
extern "C" void __stdcall BSSystemFileIOCompletionRoutine(unsigned long, unsigned long, void*);

// BSSystemFile::DoWriteAsync  // src: PDB 1.10.155
int BSSystemFile_DoWriteAsync(BSSystemFile* pThis, const void* apvBuffer,
                  unsigned __int64 auiBytes, unsigned __int64 auiPos,
                  BSSystemFileAsyncFunctor* arFunctor)
{
    if ((pThis->uiFlags & 0x80000000u) != 0)
    {
        arFunctor->Data.Offset = (unsigned long)auiPos;
        arFunctor->Data.hEvent = arFunctor;
        arFunctor->Data.OffsetHigh = (unsigned long)(auiPos >> 32);
        arFunctor->RequestingThread = GetCurrentThreadId();

        if (!WriteFileEx(pThis->hFile, apvBuffer, (unsigned long)auiBytes,
                         &arFunctor->Data, BSSystemFileIOCompletionRoutine))
        {
            return BSTranslateFileError_ulong(GetLastError());
        }
        arFunctor->uiState = 0xFFFFFFFFu;
        return BSSystemFile::EC_NONE;
    }
    return BSSystemFile::EC_FAILED;
}
}   // namespace ns_BSSystemFile_DoWriteAsync

// @f4 0x141b47cf0  bssystem/win32/BSSystemFile_Win32.cpp:405
namespace ns_BSSystemFile_DoGetInfo {
struct _FILETIME
{
	unsigned long dwLowDateTime;
	unsigned long dwHighDateTime;
};

union _LARGE_INTEGER
{
	struct
	{
		unsigned long LowPart;
		long HighPart;
	};
	__int64 QuadPart;
};

extern "C" __declspec(dllimport) int __stdcall GetFileTime(void* hFile, _FILETIME* lpCreationTime, _FILETIME* lpLastAccessTime, _FILETIME* lpLastWriteTime);
extern "C" __declspec(dllimport) int __stdcall GetFileSizeEx(void* hFile, _LARGE_INTEGER* lpFileSize);

class BSSystemFile
{
public:
	enum ErrorCode
	{
		kSuccess = 0,
		kGetInfoFailed = 6
	};

	struct Info
	{
		_FILETIME AccessTime;          // 00
		_FILETIME ModifyTime;          // 08
		_FILETIME CreateTime;          // 10
		unsigned __int64 uiFileSize;   // 18
	};

private:
	// Same steps as DoGetSize: the file size, or zero when the query fails.
	ErrorCode QueryFileSize(unsigned __int64& aruiSize) const
	{
		_LARGE_INTEGER size;
		if (GetFileSizeEx(hFile, &size))
		{
			aruiSize = size.QuadPart;
			return kSuccess;
		}
		aruiSize = 0;
		return kGetInfoFailed;
	}
	ErrorCode DoGetInfo(Info& arInfo) const;

	unsigned int uiFlags;   // 00
	void* hFile;            // 08
};

// src: PC_PDB_2019 0x141b47cf0
BSSystemFile::ErrorCode BSSystemFile::DoGetInfo(BSSystemFile::Info& arInfo) const
{
	if (GetFileTime(hFile, &arInfo.CreateTime, &arInfo.AccessTime, &arInfo.ModifyTime))
		return QueryFileSize(arInfo.uiFileSize);
	return kGetInfoFailed;
}
}   // namespace ns_BSSystemFile_DoGetInfo

// @f4 0x141b47d60  bssystem/win32/BSSystemFile_Win32.cpp:421
namespace ns_BSSystemFile_DoClose {
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* handle);

// src: reasoned layout: an OS handle at +8
struct BSSystemFile {
    void* unk00;   // 00
    void* hFile;  // 08
    int DoClose() const;
};

// src: Windows import (CloseHandle); closes the file handle. Name unknown.
int BSSystemFile::DoClose() const
{
    return CloseHandle(hFile);
}
}   // namespace ns_BSSystemFile_DoClose

// @f4 0x141b47d80  bssystem/win32/BSSystemFile_Win32.cpp:32
// src: REASONED sets the field to the observed constant.
void SetQwordAt8ToFFFFFFFFFFFFFFFF(uint64_t* fields) {
    fields[1] = 0xffffffffffffffff;
}

// @f4 0x141b47d90  bssystem/win32/BSSystemFile_Win32.cpp:566
class Object {
public:
    virtual void Slot00();
    virtual void Slot01();
    unsigned int state;  // 08
};

// src: reasoned; vtable slot 1, then state 1. Name unknown.
void BSSystemFileAsyncFunctor_ExecuteUserCB(Object* object)
{
    object->Slot01();
    object->state = 1;
}

// @f4 0x141b47dc0  bssystem/win32/BSSystemFile_Win32.cpp:574
namespace ns_BSSystemFileAsyncFunctor_Wait {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
extern "C" __declspec(dllimport) unsigned long __stdcall SleepEx(unsigned long dwMilliseconds, int bAlertable);

// src: PC_PDB_2019 0x141b47dc0
struct SpinCount { unsigned int count; };

class BSSystemFileAsyncFunctor
{
public:
    virtual ~BSSystemFileAsyncFunctor();

    bool Wait(bool abBlock);

    volatile unsigned int uiState;
    unsigned int RequestingThread;
};

bool BSSystemFileAsyncFunctor::Wait(bool abBlock)
{
    bool result = uiState == 0;
    if (!result)
    {
        if (abBlock)
        {
            if (GetCurrentThreadId() == RequestingThread)
            {
                while (uiState != 1)
                    SleepEx(0xffffffff, 1);
                uiState = 0;
                return true;
            }
            SpinCount spins = { 0 };
            bool done;
            do
            {
                if (spins.count < 10000)
                {
                    ++spins.count;
                    Sleep(0);
                }
                else
                    Sleep(1);
                done = uiState == 1;
            } while (!done);
            uiState = 0;
            return done;
        }
        if (GetCurrentThreadId() == RequestingThread)
        {
            SleepEx(1, 1);
            if (uiState == 1)
            {
                uiState = 0;
                return true;
            }
        }
    }
    return result;
}
}   // namespace ns_BSSystemFileAsyncFunctor_Wait

// @f4 0x141b47ea0  bssystem/win32/BSSystemFile_Win32.cpp:621
namespace ns_BSSystemFileAsyncFunctor_Test {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

// src: PC_PDB_2019 0x141b47ea0 (BSSystemFileAsyncFunctor, fields read only)
struct BSSystemFileAsyncFunctor {
    uint32_t pad00[2];                 // src: reasoned
    volatile uint32_t uiState;         // src: PC_PDB_2019 0x141b47ea0
    uint32_t RequestingThread;         // src: PC_PDB_2019 0x141b47ea0
    bool BSSystemFileAsyncFunctor_Test();
};

// src: PC_PDB_2019 0x141b47ea0 (BSSystemFileAsyncFunctor::Test)
bool BSSystemFileAsyncFunctor::BSSystemFileAsyncFunctor_Test() {
    bool bResult = (uiState == 0);
    if (!bResult) {
        if (GetCurrentThreadId() == RequestingThread && uiState == 1) {
            uiState = 0;
            bResult = true;
        }
    }
    return bResult;
}
}   // namespace ns_BSSystemFileAsyncFunctor_Test

// @f4 0x141b47f00  bssystem/win32/BSSystemFile_Win32.cpp:23
namespace ns_BSSystemFileIOCompletionRoutine {
extern "C" uint32_t BSTranslateFileError_ulong(void* self);

struct Cls {
    uint8_t unk00[0x18];
    void* ptr18;
};

extern "C" void BSSystemFileIOCompletionRoutine(Cls* dwErrorCode, uint32_t dwTransferred, Cls* lpOverlapped)
{
    if (lpOverlapped->ptr18 != nullptr) {
        uint32_t r = BSTranslateFileError_ulong(dwErrorCode);
        void* obj = lpOverlapped->ptr18;
        void** vt = *reinterpret_cast<void***>(obj);
        typedef void (*Fn)(void*, uint32_t, uint32_t);
        Fn fn = reinterpret_cast<Fn>(vt[1]);
        fn(obj, r, dwTransferred);
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 8) = 1;
    }
}
}   // namespace ns_BSSystemFileIOCompletionRoutine
