// Functions of bssystem/BSSystemFileStorage in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <cstdint>
#include "MemoryManager.h"
#include "types/BSStorage.h"
#include "shared/BSSystemFile.h"

// @f4 0x141b62a60  bssystem/BSSystemFileStorage.cpp:31
namespace ns_BSSystemFileStorage_ctor {
// src: RTTI (BSSystemFileStorage vtable; BSStorage base). Opens the system file and records what the storage can
// do: read for access modes 0/1, write for modes 1/2, and whether the open succeeded (no error bits set).

class BSSystemFile;
BSSystemFile* BSSystemFile_ctor_char(BSSystemFile* file, const char* path, uint32_t accessMode, uint32_t openMode,
                            bool truncate, size_t bufferSize, bool unknown) throw();

class BSSystemFile
{
public:
    BSSystemFile(const char* path, uint32_t accessMode, uint32_t openMode, bool truncate, size_t bufferSize,
                 bool unknown)
    {
        BSSystemFile_ctor_char(this, path, accessMode, openMode, truncate, bufferSize, unknown);
    }

    uint32_t flags;   // 00: error code in the low 30 bits
    char unk04[0x10 - 0x04];
};

// src: RTTI (BSIntrusiveRefCounted)
struct BSIntrusiveRefCounted
{
    BSIntrusiveRefCounted() : refCount(0) {}
    uint32_t refCount;
};

class BSStreamBuffer;

template <class T>
struct BSTSmartPointer
{
    BSTSmartPointer() : ptr(0) {}
    T* ptr;
};

// src: RTTI (BSStorage)
class __declspec(novtable) BSStorage : public BSIntrusiveRefCounted
{
public:
    BSStorage() : prefersStreamBuffer(false) {}
    virtual ~BSStorage();

    BSTSmartPointer<BSStreamBuffer> streamBuffer;   // 10
    bool prefersStreamBuffer;                       // 18
};

// src: RTTI (BSSystemFileStorage)
class BSSystemFileStorage : public BSStorage
{
public:
    BSSystemFileStorage(const char* path, uint32_t accessMode, uint32_t openMode);
    virtual ~BSSystemFileStorage();

    BSSystemFile file;        // 20
    bool canRead;             // 30
    bool canWrite;            // 31
    bool opened;              // 32
};

BSSystemFileStorage::BSSystemFileStorage(const char* apFilename, uint32_t aAccessMode, uint32_t aOpenMode)
    : file(apFilename, aAccessMode, aOpenMode, false, 0, false)
{
    canRead = aAccessMode <= ::BSSystemFile::AM_RDWR;
    canWrite = aAccessMode - 1 <= 1;
    opened = (file.flags & 0x3fffffff) == 0;
}
}   // namespace ns_BSSystemFileStorage_ctor

// @f4 0x141b62ae0  bssystem/BSSystemFileStorage.cpp:39
namespace ns_BSSystemFileStorage_dtor {

struct BSSystemFileStorage
{
	void** pVtable;
	char pad08[0x18];
	BSSystemFile TheFile;
};
extern void* BSSystemFileStorage_vftable[];
void BSSystemFile_dtor(void* apThis);
void BSStorage_dtor(BSSystemFileStorage* apThis);

void BSSystemFileStorage_dtor(BSSystemFileStorage* apThis)
{
	apThis->pVtable = BSSystemFileStorage_vftable;
	BSSystemFile_dtor(&apThis->TheFile);
	BSStorage_dtor(apThis);
}
}   // namespace ns_BSSystemFileStorage_dtor

// @f4 0x141b62b10  bssystem/BSSystemFileStorage.cpp:46
// src: reasoned layout from this function
struct BSSystemFileStorage {
    char unk00[0x20];
    unsigned int TheFile_uiFlags;  // 20
    char unk24[0xe];
    bool FileIsGood;         // 32
    bool IsGood() const;
};

// src: reasoned; true when active and the 30-bit count is zero. Name unknown.
bool BSSystemFileStorage::IsGood() const
{
    return FileIsGood && (TheFile_uiFlags & 0x3fffffff) == 0;
}

// @f4 0x141b62b30  bssystem/BSSystemFileStorage.cpp:53
namespace ns_BSSystemFileStorage_GetSize {
struct BSSystemFileStorage
{
    uint8_t unknown000[0x20];
    uint32_t TheFile_uiFlags;
    uint8_t unknown024[0xe];
    uint8_t FileIsGood;
};

extern "C" uint32_t BSSystemFile_DoGetSize(uint32_t* flags, uint64_t* result);

uint64_t BSSystemFileStorage_GetSize(BSSystemFileStorage* object)
{
    uint64_t result = 0;
    if (object->FileIsGood != 0)
    {
        uint32_t value = BSSystemFile_DoGetSize(&object->TheFile_uiFlags, &result);
        object->TheFile_uiFlags &= 0x80000000;
        object->TheFile_uiFlags |= value;
        if (value == 0)
        {
            object->FileIsGood = 1;
            return result;
        }
    }
    object->FileIsGood = 0;
    return result;
}
}   // namespace ns_BSSystemFileStorage_GetSize

// @f4 0x141b62b90  bssystem/BSSystemFileStorage.cpp:62
namespace ns_BSSystemFileStorage_GetPosition {
enum { DONT_DEALLOCATE_FLAG = 0x80000000 };

struct BSSystemFile {
    int capacityAndFlags;
};

struct BSSystemFileStorage {
    char pad0[0x20];
    BSSystemFile TheFile;
    char pad[0xe];
    bool FileIsGood;

    void* BSSystemFileStorage_GetPosition();
};

uint32_t BSSystemFile_DoSeek(BSSystemFile* array, int a, int b, void** out);

void* BSSystemFileStorage::BSSystemFileStorage_GetPosition()
{
    void* filePosition = 0;
    if (FileIsGood) {
        uint32_t n = BSSystemFile_DoSeek(&TheFile, 0, ::BSSystemFile::SM_CUR, &filePosition);
        TheFile.capacityAndFlags &= DONT_DEALLOCATE_FLAG;
        TheFile.capacityAndFlags |= n;
        if (n == 0) {
            FileIsGood = true;
            return filePosition;
        }
    }
    FileIsGood = false;
    return filePosition;
}
}   // namespace ns_BSSystemFileStorage_GetPosition

// @f4 0x141b62bf0  bssystem/BSSystemFileStorage.cpp:73
namespace ns_BSSystemFileStorage_Seek {
namespace BSStorageDefs
{
    enum ErrorCode { ERROR_NONE = 0, ERROR_FAILED = 1 };
    enum SeekMode { SEEK_BEGIN = 0, SEEK_CURRENT = 1, SEEK_END = 2 };
}


class BSSystemFile
{
public:
    enum ErrorCode { ERR_NONE = 0 };
    enum SeekMode { FROM_BEGIN = 0, FROM_CURRENT = 1, FROM_END = 2 };

    ErrorCode Seek(__int64 aOffset, SeekMode aMode, unsigned __int64& arNewPosition) const throw()
    {
        ErrorCode err = DoSeek(aOffset, aMode, arNewPosition);
        uiFlags = (uiFlags & 0x80000000) | err;
        return err;
    }

    mutable uint32_t uiFlags;
    void* hFile;

private:
    ErrorCode DoSeek(__int64 aOffset, SeekMode aMode, unsigned __int64& arNewPosition) const throw();
};

class BSSystemFileStorage : public BSStorage
{
public:
    virtual BSStorageDefs::ErrorCode Seek(__int64 aOffset, BSStorageDefs::SeekMode aSeekMode) const;

    BSSystemFile TheFile;               // 0x20
    const bool ReadSupported;           // 0x30
    const bool WriteSupported;          // 0x31
    mutable bool FileIsGood;            // 0x32
};

// src: PC_PDB_2019 0x141b62bf0
BSStorageDefs::ErrorCode BSSystemFileStorage::Seek(__int64 aOffset, BSStorageDefs::SeekMode aSeekMode) const
{
    BSSystemFile::SeekMode mode = BSSystemFile::FROM_BEGIN;
    switch (aSeekMode)
    {
    case BSStorageDefs::SEEK_BEGIN:
        mode = BSSystemFile::FROM_BEGIN;
        break;
    case BSStorageDefs::SEEK_CURRENT:
        mode = BSSystemFile::FROM_CURRENT;
        break;
    case BSStorageDefs::SEEK_END:
        mode = BSSystemFile::FROM_END;
        break;
    }
    unsigned __int64 newPosition = 0;
    BSSystemFile::ErrorCode err = TheFile.Seek(aOffset, mode, newPosition);
    FileIsGood = FileIsGood && err == BSSystemFile::ERR_NONE;
    return FileIsGood ? BSStorageDefs::ERROR_NONE : BSStorageDefs::ERROR_FAILED;
}
}   // namespace ns_BSSystemFileStorage_Seek

// @f4 0x141b62c80  bssystem/BSSystemFileStorage.cpp:101
struct FileStorage {
    char pad0[0x18];
    uint32_t flags;
    char pad24[0xc];
    uint8_t enabled;
    uint8_t pad31;
    uint8_t ok;

    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual uint32_t Write(uint64_t size, const void* buf);
};

uint32_t BSSystemFile_DoRead(uint32_t* flags, const void* buf, uint64_t size, uint64_t* done);

uint32_t FileStorage::Write(uint64_t size, const void* buf)
{
    if (enabled) {
        uint8_t stop = 0;
        uint64_t done = 0;
        while (size != 0) {
            if (!ok || stop)
                break;
            uint32_t r = BSSystemFile_DoRead(&flags, (const char*)buf + done, size, &done);
            flags = (flags & 0x80000000) | r;
            ok = r == 0;
            if (done == 0)
                stop = 1;
            size -= done;
        }
        if (!ok || stop)
            return 1;
        return 0;
    }
    return 2;
}

// @f4 0x141b62df0
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t BSSystemFileStorage_vftable[];
void BSSystemFile_dtor(void* ptr);
void BSStorage_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSSystemFileStorage_scalar_deleting_dtor(void** self, uint32_t flags) {
    self[0] = BSSystemFileStorage_vftable;
    BSSystemFile_dtor(reinterpret_cast<uint8_t*>(self) + 32);
    BSStorage_dtor(self);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
