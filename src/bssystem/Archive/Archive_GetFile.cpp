#include "f4_common.h"
#include <new>
#include "BSTArray.h"
#include "NiRefObject.h"
#include "MemoryManager.h"
#include "shared/BSSystemFile.h"
#include "shared/BSStringT.h"
#include "shared/DynamicMemoryManagementPol.h"
#include "NiPointer.h"
#include "shared/BSTArrayConstIterator.h"
#include "shared/BSTArrayIterator.h"
#include "BSTArray_inst.h"
#include "types/BSHash.h"
#include "types/BSCriticalSection.h"

class Archive;
class BSFileEntry;


// src: PDB 1.10.155 (class, base, members and method names)
class BSFileEntry : public BSHash
{
public:
    BSFileEntry();
    bool GetCheckedFileFlag() const { return (iOffset >> 31) & 1; }
    bool GetCompressionFlag() const { return (iSize >> 30) & 1; }

    unsigned int iSize;
    unsigned int iOffset;
};

class BSDirectoryEntry;

// src: PDB 1.10.155 (class, base and members)
class BSDirectoryEntry : public BSHash
{
public:
    unsigned int uiFiles;
    unsigned int unknown00c;
    BSFileEntry* pFiles;
};

// src: PDB 1.10.155 (class, nested member, members and method names)
class BSArchiveHeader
{
public:
    class ArchiveFlag
    {
    public:
        unsigned int uiFlag;
    };

    unsigned int uiTag;
    unsigned int uiVersion;
    unsigned int uiHeaderSize;
    BSArchiveHeader::ArchiveFlag oFlags;
    unsigned int uiDirectories;
    unsigned int uiFiles;
    unsigned int uiDirectoryNamesLength;
    unsigned int uiFileNamesLength;
    unsigned short usArchiveType;
};

// src: PDB 1.10.155 (class, base, member at its offset, the size 0x30 and method name with its parameter)
class BSArchive : public BSArchiveHeader
{
public:
    bool IsFileEntryInArchive(BSFileEntry* apFileEntry) const;
    bool QCompressed() const { return (oFlags.uiFlag >> 2) & 1; }

    unsigned char unknown024[4];
    BSDirectoryEntry* pDirectories;
};





// src: PDB 1.10.155 (class, virtual slots 0 to 6, the size 0x10, gaps named by their offset)
class NiBinaryStream
{
public:
    struct BufferInfo;

    virtual ~NiBinaryStream();
    virtual operator bool() const = 0;
    virtual void Seek(__int64 aiOffset) = 0;
    virtual unsigned __int64 GetPosition() const;
    virtual void GetBufferInfo(NiBinaryStream::BufferInfo& aInfo);
    virtual unsigned __int64 DoRead(void* pBuffer, unsigned __int64 uiBytes) = 0;
    virtual unsigned __int64 DoWrite(const void* pBuffer, unsigned __int64 uiBytes) = 0;

    unsigned char unknown008[0x8];
};

// src: PDB 1.10.155 (enum OpenMode, class, base, virtual slots 7 to 8, members at their offsets, the size 0x50)
class NiFile : public NiBinaryStream
{
public:
    enum OpenMode
    {
        READ_ONLY = 0,
        WRITE_ONLY = 1,
        APPEND_ONLY = 2,
        READWRITE = 3
    };

    virtual ~NiFile();
    virtual void Seek(__int64 aiOffset, int aiWhence);
    virtual unsigned __int64 GetFileSize() const;
    virtual void Seek(__int64 iNumBytes);
    virtual unsigned __int64 DoRead(void* pBuffer, unsigned __int64 uiBytes);
    virtual unsigned __int64 DoWrite(const void* pBuffer, unsigned __int64 uiBytes);
    virtual operator bool() const;
    virtual unsigned __int64 GetPosition() const;
    virtual void GetBufferInfo(NiBinaryStream::BufferInfo& aInfo);

    bool Flush();

    unsigned __int64 m_uiBufferAllocSize;
    unsigned __int64 m_uiBufferReadSize;
    unsigned __int64 m_uiPos;
    unsigned __int64 m_uiCurrentFilePos;
    char* m_pBuffer;
    unsigned char unknown038[0x10];
    NiFile::OpenMode m_eMode;
    bool m_bGood;
};

// src: PDB 1.10.155 (class, base, virtual slots 9 to 17 with overload groups in descending slot order,
// members at their offsets, the size 0x1b0)
class BSFile : public NiFile
{
public:
    virtual ~BSFile();
    virtual bool Open(bool abOpen, bool abTextMode);
    virtual bool OpenByFilePointer(BSSystemFile* apFile);
    virtual unsigned __int64 GetSize();
    virtual unsigned __int64 ReadString(BSStringT<wchar_t, -1, DynamicMemoryManagementPol>& arString, unsigned __int64 auiMaxLength);
    virtual unsigned __int64 ReadString(BSStringT<char, -1, DynamicMemoryManagementPol>& arString, unsigned __int64 auiMaxLength);
    virtual unsigned __int64 GetLine(char* pBuffer, unsigned __int64 uiMaxBytes, wchar_t cMark);
    virtual unsigned __int64 WriteString(const BSStringT<wchar_t, -1, DynamicMemoryManagementPol>& arString, bool abBinary);
    virtual unsigned __int64 WriteString(const BSStringT<char, -1, DynamicMemoryManagementPol>& arString, bool abBinary);
    virtual bool Exist();
    virtual void Seek(__int64 aiOffset, int aiWhence);
    virtual unsigned __int64 GetFileSize() const;
    virtual unsigned __int64 DoRead(void* pBuffer, unsigned __int64 uiBytes);
    virtual unsigned __int64 DoWrite(const void* pBuffer, unsigned __int64 uiBytes);
    virtual operator bool() const;
    virtual void Seek(__int64 iNumBytes);
    virtual unsigned __int64 GetPosition() const;
    virtual void GetBufferInfo(NiBinaryStream::BufferInfo& aInfo);

    bool bUseAuxBuffer;
    unsigned char unknown051[7];
    char* m_pAuxBuffer;
    int iAuxTrueFilePos;
    unsigned int iAuxBufferMinIndex;
    unsigned int iAuxBufferMaxIndex;
    char pFileName[260];
    unsigned __int64 uiResult;
    unsigned __int64 uiIOSize;
    unsigned __int64 uiTrueFilePos;
    unsigned __int64 uiFileSize;
    bool bVirtualAlloc;
    unsigned char unknown191[7];
    unsigned char unknown198[0x18];
};


// src: PDB 1.10.155 (class, bases, the destructor, the constructor, members at their offsets, the size 0x260 and
// method names with their parameters)
class Archive : public BSFile, public NiRefObject, public BSArchive
{
public:
    Archive(char* apArchiveName, unsigned __int64 auiBufferSize, bool abSecondaryArchive, bool abInvalidateOtherArchives);
    virtual ~Archive();

    bool FindDirectory(BSHash& arDirectoryHash, unsigned __int64& aruiDirectoryIndex, const char* apFileName);
    bool FindFileInDirectory(unsigned __int64 aiDirectoryIndex, BSHash& arFileNameHash, unsigned __int64& aruiFileIndex, const char* apFileName, bool abSkipSecondaryArchiveCheck);
    class ArchiveFile* GetFile(unsigned __int64 auiDirectoryIndex, unsigned __int64 auiFileIndex, unsigned __int64 auiBufferSize, const char* apFileName);

    __int64 ArchiveFileTime;
    unsigned __int64 uiFileNameArrayOffset;
    unsigned __int64 uiLastDirectoryIndex;
    unsigned __int64 uiLastFileIndex;
    BSCriticalSection ArchiveCriticalSection;
    unsigned char cArchiveFlags;
    unsigned char unknown239[7];
    char* pDirectoryStringArray;
    unsigned __int64* pDirectoryStringOffsets;
    char* pFileNameStringArray;
    unsigned __int64** pFileNameStringOffsets;
};


// src: PDB 1.10.155 (class, base, members, the constructor with its parameters and ReadFromArchive with its parameters)
class ArchiveFile : public BSFile
{
    friend class Archive;
protected:
    ArchiveFile(const char* apFileName, Archive* apArchive, __int64 aiOffset, unsigned __int64 auiSize, unsigned __int64 auiBufferSize);
public:
    unsigned __int64 ReadFromArchive(void* apReadBuffer, unsigned __int64 auiByteCount, __int64 aiOffset);

    NiPointer<Archive> spArchive;
    __int64 iArchiveOffset;
};

// src: PDB 1.10.155 (class, base, members and the constructor with its parameters)
class CompressedArchiveFile : public ArchiveFile
{
    friend class Archive;
protected:
    CompressedArchiveFile(const char* apFileName, Archive* apArchive, __int64 aiOffset, unsigned __int64 auiSize, unsigned __int64 auiBufferSize);
public:
    unsigned __int64 StandardReadF(void* apReadBuffer, unsigned __int64 auiByteCount);

    void* pZStream;
    char* pUncompressedBuffer;
    unsigned __int64 uiUncompressedFileSize;
    unsigned __int64 uiUncompressedBufferSize;
    unsigned __int64 uiUncompressedBufferPos;
    unsigned __int64 uiUncompressedBufferReadSize;
};

// src: PDB 1.10.155 (class, members, the static member and their parameters)
class ArchiveManager
{
public:
    static void InvalidateFileInArchives(BSHash& arDirectoryHash, BSHash& arFileHash, unsigned int aiArchiveTypes);
    static class Archive* GetArchiveForFileEntry(class BSFileEntry* apFileEntry);

    static BSTArray<NiPointer<Archive>, BSTArrayHeapAllocator>* pArchiveList;
    static NiPointer<Archive> spLastArchive;
};

extern BSTArray<NiPointer<Archive>, BSTArrayHeapAllocator>* ArchiveManager_pArchiveList;   // ArchiveManager::pArchiveList
extern NiPointer<Archive> ArchiveManager_spLastArchive;                                     // ArchiveManager::spLastArchive

// forced inline: a plain inline measured 280 B against 355 B for the target (the operator stays out of line)
__forceinline void* operator new(size_t aSize) { return MemoryManager::Instance().Allocate(aSize, 0, false); }    // src: PC_PDB_2019 0x1400030d0
inline void operator delete(void* apPtr) { MemoryManager::Instance().Deallocate(apPtr, false); }          // src: PC_PDB_2019 0x140003110

// src: PC_PDB_2019 0x141b5dad0
ArchiveFile* Archive::GetFile(unsigned __int64 auiDirectoryIndex, unsigned __int64 auiFileIndex, unsigned __int64 auiBufferSize, const char* apFileName)
{
    ArchiveFile* pArchiveFile = 0;   // Q14: result file pointer, the single-result form, kept for the bytes (the PDB lists no such local); the early-return form measured 337 B against 355 B
    BSFileEntry* pFileEntry = &pDirectories[auiDirectoryIndex].pFiles[auiFileIndex];    // the directory/file entry, read again after the allocation (written at each use it is 413 B against 355 B)
    if (pFileEntry && !(pFileEntry->GetCheckedFileFlag() ^ ((cArchiveFlags >> 3) & 1)))
    {
        unsigned int uiOffset = pFileEntry->iOffset & 0x7fffffff;    // the masked offset, used in the test and in both constructor calls (written at each use it is 372 B against 355 B)
        if (uiOffset)
        {
            if (pFileEntry->GetCompressionFlag() == QCompressed())
                pArchiveFile = new ArchiveFile(apFileName, this, uiOffset, pFileEntry->iSize & 0x3fffffff, auiBufferSize);
            else
                pArchiveFile = new CompressedArchiveFile(apFileName, this, uiOffset, pFileEntry->iSize & 0x3fffffff, auiBufferSize);
        }
    }
    return pArchiveFile;
}
