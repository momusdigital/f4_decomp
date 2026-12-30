// Functions of bssystem/Archive in the original source (src: PDB 1.10.155).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray_inst.h"
#include "NiRefObject.h"
#include "shared/BSSystemFile.h"
#include "shared/BSStringT.h"
#include "shared/DynamicMemoryManagementPol.h"
#include "shared/BSTArrayConstIterator.h"
#include "shared/BSTArrayIterator.h"
#include "types/BSFileEntry.h"
#include "types/BSHash.h"
#include "types/BSDirectoryEntry.h"
#include "types/BSArchiveHeader.h"
#include "types/BSArchive.h"
#include "types/BSCriticalSection.h"

// @f4 0x141b5b550  bssystem/Archive.cpp:991
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#define BSTARRAYHEAP_SPECIAL_MEMBERS

class Archive;




// src: PDB 1.10.155 (class template, member and method names with their parameters)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(T* apObject) : m_pObject(apObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    NiPointer(const NiPointer& arPtr) : m_pObject(arPtr.m_pObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    NiPointer& operator=(T* apObject)
    {
        T* pObject = m_pObject;
        if (pObject != apObject)
        {
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pObject)
                pObject->DecRefCount();
        }
        return *this;
    }
    NiPointer& operator=(const NiPointer& arPtr)
    {
        if (m_pObject != arPtr.m_pObject)
        {
            if (arPtr.m_pObject)
                arPtr.m_pObject->IncRefCount();
            T* pObject = m_pObject;
            m_pObject = arPtr.m_pObject;
            if (pObject)
                pObject->DecRefCount();
        }
        return *this;
    }

    operator T*() const { return m_pObject; }
    T& operator*() const { return *m_pObject; }
    T* operator->() const { return m_pObject; }
    bool operator==(T* apObject) const { return m_pObject == apObject; }
    bool operator!=(T* apObject) const { return m_pObject != apObject; }
    T* getPtr() const { return m_pObject; }

    T* m_pObject;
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

// src: PC_PDB_2019 0x141b5b550
Archive* ArchiveManager::GetArchiveForFileEntry(BSFileEntry* apFileEntry)
{
    // Keep the cached archive alive while falling back to the loaded archives.
    Archive* pCachedArchive = ArchiveManager_spLastArchive.getPtr();
    Archive* pResult = nullptr;
    if (pCachedArchive)
        ArchiveManager_spLastArchive->IncRefCount();
    if (pCachedArchive && pCachedArchive->IsFileEntryInArchive(apFileEntry))
        pResult = pCachedArchive;
    else
    {
        auto* pArchives = ArchiveManager_pArchiveList;
        typedef BSTArrayIterator<NiPointer<Archive> > Iterator;
        Iterator it(pArchives->size == 0 ? nullptr : static_cast<NiPointer<Archive>*>(pArchives->QBuffer()));
        Iterator itEnd(pArchives->size == 0 ? nullptr : static_cast<NiPointer<Archive>*>(pArchives->QBuffer()) + pArchives->size);
        for (; it != itEnd; ++it)
        {
            Archive* pArchive = *it;
            if (pArchive)
            {
                pArchive->IncRefCount();
                // The cached archive was already checked.
                if (pArchive != pCachedArchive && pArchive->IsFileEntryInArchive(apFileEntry))
                {
                    ArchiveManager_spLastArchive = pArchive;
                    pResult = pArchive;
                    pArchive->DecRefCount();
                    break;
                }
                pArchive->DecRefCount();
            }
        }
    }
    if (pCachedArchive)
        pCachedArchive->DecRefCount();
    return pResult;
}


#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
