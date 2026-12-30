#include "f4_common.h"
#define BSTARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "BSFixedString.h"
#include "BSTArray_inst.h"
#include "MemoryManager.h"
#include "BSIntrusiveRefCounted.h"
#include <new>
#include <string.h>
#include <stdlib.h>

class BSFixedStringCS {
public:
    BSFixedStringCS();
    BSFixedStringCS(const char*);
    ~BSFixedStringCS();
    BSFixedStringCS& operator=(const BSFixedStringCS&);
    BSFixedStringCS& operator<<(const char*);
    static const BSFixedStringCS& QEmptyString();

    BSStringPool::Entry* pData;
};

extern "C" unsigned int BSFixedStringCS_QEmptyString_local_static_guard;
extern "C" BSFixedStringCS BSFixedStringCS_QEmptyString_empty;
extern "C" void atexit_BSFixedStringCS_QEmptyString_empty();

inline const BSFixedStringCS& BSFixedStringCS::QEmptyString()
{
    // Q14: The empty string and its initialization flag are shared by all callers.
    if (!(BSFixedStringCS_QEmptyString_local_static_guard & 1)) {
        BSFixedStringCS_QEmptyString_local_static_guard |= 1;
        new (&BSFixedStringCS_QEmptyString_empty) BSFixedStringCS("");
        atexit(atexit_BSFixedStringCS_QEmptyString_empty);
    }
    return BSFixedStringCS_QEmptyString_empty;
}

namespace BSStorageDefs {
enum ErrorCode { kNone = 0 };
enum SeekMode { kStart, kCurrent, kEnd };
}

class BSStorage : public BSIntrusiveRefCounted {
public:
    typedef BSStorageDefs::ErrorCode ErrorCode;

    virtual ~BSStorage();
    virtual uint64_t GetSize() const = 0;
    virtual uint64_t GetPosition() const = 0;
    virtual ErrorCode Seek(int64_t offset, BSStorageDefs::SeekMode origin) const = 0;
    virtual ErrorCode Read(uint64_t size, void* data) const = 0;

    template <class T>
    ErrorCode Read(T& out) const
    {
        // Commit the new value only when the full read succeeds.
        unsigned char value[sizeof(T)];
        ErrorCode status = Read(sizeof(T), value);
        if (!status)
            memcpy(&out, value, sizeof(T));
        return status;
    }

    ErrorCode ReadString(BSFixedStringCS& out, bool shortLength) const
    {
        unsigned int length = 0;
        ErrorCode status;
        if (shortLength) {
            unsigned short shortSize = 0;
            status = Read(shortSize);
            length = shortSize;
        } else {
            status = Read(length);
        }
        if (!status) {
            if (length) {
                MemoryManager::AutoScrapBuffer buffer(length + 1, 8);
                char* text = static_cast<char*>(buffer.pPtr);
                status = Read(length, text);
                text[length] = '\0';
                out << text;
            } else {
                out = BSFixedStringCS::QEmptyString();
            }
        }
        return status;
    }

    ErrorCode ReadString(BSFixedString& out, bool shortLength) const
    {
        BSFixedStringCS text;
        ErrorCode status = ReadString(text, shortLength);
        out = BSFixedString(text);
        return status;
    }
};

namespace BTar {
enum Result { kSuccess = 0, kInvalidArchive = 1, kReadError = 3 };

struct ArchiveInfo {
    struct FileInfo {
        FileInfo(const BSFixedString& path, uint64_t size) : name(path), size(size) {}
        BSFixedString name;
        uint64_t size;
    };

    BSTArray<FileInfo, BSTArrayHeapAllocator> Files;
    unsigned short Version;

    static void DestructItems(FileInfo* data, uint32_t count)
    {
        for (uint32_t i = 0; i < count; ++i)
            data[i].~FileInfo();
    }

    void Add(const FileInfo& file)
    {
        unsigned int index = Files.AddUninitialized(
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&Files), Files.QAllocSize(), sizeof(FileInfo));
        new (static_cast<FileInfo*>(Files.QBuffer()) + index) FileInfo(file);
    }
};

} // namespace BTar

namespace {
using namespace BTar;

Result ReadHeader(const BSStorage& storage, unsigned short& version, unsigned short& count)
{
    unsigned int signature = 0;
    Result status = storage.Read(signature) ? kReadError : kSuccess;
    if (status == kSuccess) {
        if (signature != 'RATB')
            status = kInvalidArchive;
        else if (storage.Read(version))
            status = kReadError;
        else if (version != 1)
            status = kInvalidArchive;
        else if (storage.Read(count))
            status = kReadError;
    }
    return status;
}
}

namespace BTar {
// src: PC_PDB_2019 0x141b61950
Result ReadInfo(const BSStorage& aSource, ArchiveInfo& arOutInfo)
{
    unsigned short version, fileCount;
    Result status = ReadHeader(aSource, version, fileCount);
    arOutInfo.Version = version;

    // Q14: Keep a reference to the array while discarding the previous entries.
    BSTArray<ArchiveInfo::FileInfo, BSTArrayHeapAllocator>& files = arOutInfo.Files;
    ArchiveInfo::FileInfo* data = static_cast<ArchiveInfo::FileInfo*>(files.QBuffer());
    if (data) {
        ArchiveInfo::DestructItems(data, files.size);
        files.Deallocate();
        files.size = 0;
    }

    for (int i = 0; i < fileCount && !status; ++i) {
        BSFixedString relativeFilename;
        status = aSource.ReadString(relativeFilename, true) ? kReadError : kSuccess;
        if (!status) {
            uint64_t size;
            if (aSource.Read(size)) {
                status = kReadError;
            } else {
                arOutInfo.Add(ArchiveInfo::FileInfo(relativeFilename, size));
                if (size)
                    status = aSource.Seek(size, BSStorageDefs::kCurrent) ? kReadError : kSuccess;
            }
        }
    }
    return status;
}
}
