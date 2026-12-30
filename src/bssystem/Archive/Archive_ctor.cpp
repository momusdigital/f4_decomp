#include "f4_common.h"
#include <intrin.h>
#include <sys/stat.h>
#include "MemoryManager.h"
#include "types/BSCriticalSection.h"

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
inline void* HeapAllocate(size_t size)
{
    if (MemoryManager_Instance_uiinitFence != 2) MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer.Allocate(size, 0, false);
}
inline void HeapFree(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2) MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Instance_cbuffer.Deallocate(memory, false);
}
void* operator_new_array(size_t size);
inline void* operator new[](size_t size) { return operator_new_array(size); }

extern "C" __declspec(dllimport) void __stdcall InitializeCriticalSection(BSCriticalSection* section);
extern "C" __declspec(dllimport) uint64_t __stdcall GetTickCount64();

extern long NiRefObject_ms_uiObjects;
extern uint8_t ArchiveManager_bInvalidateOlderFiles;

// src: RTTI (NiRefObject)
class NiRefObject {
public:
    NiRefObject() : m_uiRefCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
    virtual ~NiRefObject();
    virtual void DeleteThis();
    long m_uiRefCount;
};

enum BSFileMode_BSFile_ctor_char { BSFILE_READ = 0 };
// src: RTTI (BSFile)
class BSFile {
public:
    BSFile(const char* name, BSFileMode_BSFile_ctor_char mode, size_t bufferSize, bool text);
    virtual ~BSFile();
    virtual void Slot1();
    virtual void Slot2();
    virtual void GetPosition();
    virtual void GetBufferInfo();
    virtual size_t DoRead(void* buffer, size_t bytes);
    virtual void DoWrite();
    virtual void Slot7();
    virtual void GetFileSize();
    virtual void Slot9();
    virtual void OpenByFilePointer();
    virtual size_t GetSize();
    void Open(bool a, bool b);
    void ChangeBufferSize(uint32_t size);
    void RefreshSize() { GetSize(); }
    void Read(void* buffer, size_t bytes) { position += DoRead(buffer, bytes); }
    uint64_t position;
    char unk10[0x3c];
    bool good;
    char unk4d[0x13];
    int32_t bufferPosition;
    char unk64[8];
    char fileName[0x114];
    uint64_t truePosition;
    char unk188[0x28];
};

struct ArchiveFile {
    uint64_t hash;
    uint32_t size;
    uint32_t offset;
    ArchiveFile() : size(0), offset(0) {}
    static void* operator new[](size_t size) { return HeapAllocate(size); }
};
struct ArchiveFolder {
    uint64_t hash;
    uint32_t fileCount;
    ArchiveFile* files;
    ArchiveFolder() : fileCount(0), files(0) {}
};
struct NameOffset {
    uint64_t value;
    static void* operator new[](size_t size) { return HeapAllocate(size); }
};
struct ArchiveHeader_BSArchiveHeader_ctor {
    ArchiveHeader_BSArchiveHeader_ctor();
    uint32_t magic;
    uint32_t version;
    uint32_t headerSize;
    uint32_t archiveFlags;
    uint32_t folderCount;
    uint32_t fileCount;
    uint32_t folderNameLength;
    uint32_t fileNameLength;
    uint16_t fileFlags;
    uint16_t pad;
};
struct ArchiveData {
    ArchiveHeader_BSArchiveHeader_ctor header;
    ArchiveFolder* folders;
    ArchiveData() : folders(0) {}
};

void ArchiveManager_InvalidateFileInArchives(ArchiveFolder* folder, ArchiveFile* file, uint32_t flags);

// src: RTTI (Archive, its BSFile and NiRefObject vtables)
class Archive : public ArchiveData, public BSFile, public NiRefObject {
public:
    Archive(char* apArchiveName, size_t auiBufferSize, bool abSecondaryArchive, bool abInvalidateOtherArchives);
    virtual ~Archive();
    virtual size_t DoRead(void* buffer, size_t bytes);
    void ReadFiles(ArchiveFile* files, uint32_t count) { Read(files, (size_t)count * sizeof(ArchiveFile)); }
    bool QLoadStrings();
    void FindNewerAndInvalidate();
    int64_t fileTime;
    int64_t namesOffset;
    int64_t cacheIndex;
    int64_t cacheOffset;
    BSCriticalSection lock;
    uint8_t status;
    char* folderNames;
    uint64_t* folderNameOffsets;
    char* fileNames;
    NameOffset** fileNameOffsets;
};

// src: PC_PDB_2019 0x141b5cbe0
Archive::Archive(char* apArchiveName, size_t auiBufferSize, bool abSecondaryArchive, bool abInvalidateOtherArchives)
    : BSFile(apArchiveName, BSFILE_READ, auiBufferSize, false)
{
    InitializeCriticalSection(&lock);
    cacheIndex = -1;
    cacheOffset = -1;
    folders = 0;
    folderNames = 0;
    folderNameOffsets = 0;
    fileNames = 0;
    fileNameOffsets = 0;
    status = 0;
    namesOffset = 0;
    Open(false, false);
    if (!good) return;
    if (abSecondaryArchive) status |= 8;
    Read(&header, 0x24);
    if (header.magic != 0x415342 || header.version > 0x68) {
        status |= 1;
        return;
    }
    if (header.version < 0x68) header.archiveFlags &= ~0x100;
    if (!(status & 8)) {
        GetTickCount64();
        uint64_t* diskFolders = new uint64_t[header.folderCount];
        folders = new ArchiveFolder[header.folderCount];
        Read(diskFolders, (size_t)header.folderCount * 8);
        if (MemoryManager_Instance_uiinitFence != 2) MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Instance_cbuffer.Deallocate(diskFolders, false);
        if ((header.archiveFlags & 1) && QLoadStrings()) {
            status |= 0x10;
            folderNames = new char[header.folderNameLength];
            folderNameOffsets = new uint64_t[header.folderCount];
        }
        if ((bool)((header.archiveFlags >> 1) & 1) && QLoadStrings()) {
            status |= 0x20;
            fileNames = new char[header.fileNameLength];
            fileNameOffsets = new NameOffset*[header.folderCount];
        }
        uint32_t folderNameOffset = 0;
        for (uint32_t i = 0; i < header.folderCount; ++i) {
            if (header.archiveFlags & 1) {
                uint8_t clength;
                Read(&clength, 1);
                if (QLoadStrings()) {
                    Read(folderNames + folderNameOffset, clength);
                    folderNameOffsets[i] = folderNameOffset;
                    folderNameOffset += clength;
                } else {
                    char ptempBuffer[256];
                    Read(ptempBuffer, clength);
                }
            }
            ArchiveFile* files = new ArchiveFile[folders[i].fileCount];
            ReadFiles(files, folders[i].fileCount);
            folders[i].files = files;
        }
        uint64_t fileNameOffset = 0;
        if ((bool)((header.archiveFlags >> 1) & 1)) {
            namesOffset = bufferPosition != -1 ? bufferPosition : truePosition;
            if (QLoadStrings()) {
                Read(fileNames, header.fileNameLength);
                for (uint64_t i = 0; i < header.folderCount; ++i) {
                    fileNameOffsets[i] = new NameOffset[folders[i].fileCount];
                    for (uint64_t j = 0; j < folders[i].fileCount; ++j) {
                        fileNameOffsets[i][j].value = fileNameOffset;
                        fileNameOffset += (uint32_t)strlen(fileNames + fileNameOffset) + 1;
                    }
                }
            }
        }
        GetTickCount64();
    }
    struct _stat64i32 stats;
    _stat64i32(fileName, &stats);
    fileTime = stats.st_mtime;
    if (!(status & 8)) {
        if (ArchiveManager_bInvalidateOlderFiles) {
            GetTickCount64();
            FindNewerAndInvalidate();
            GetTickCount64();
        }
        if (abInvalidateOtherArchives) {
            for (uint32_t i = 0; i < header.folderCount; ++i) {
                uint32_t folder = i;
                for (uint32_t j = 0; j < folders[folder].fileCount; ++j)
                    ArchiveManager_InvalidateFileInArchives(&folders[folder], &folders[folder].files[j], header.fileFlags);
            }
        }
    }
    ChangeBufferSize(0x2800);
    RefreshSize();
}
