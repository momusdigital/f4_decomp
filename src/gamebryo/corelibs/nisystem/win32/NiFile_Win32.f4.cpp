// Functions of gamebryo/corelibs/nisystem/win32/NiFile_Win32 in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x141b3e7e0  gamebryo/corelibs/nisystem/win32/NiFile_Win32.cpp:53
void* NiMalloc(size_t size);

// Stand-in for NiBinaryStream: the base constructor is NiBinaryStream_ctor.
class NiBinaryStream_ctor_
{
public:
    NiBinaryStream_ctor_() throw();
    virtual ~NiBinaryStream_ctor_();

    void* pad08;
};

// src: PC_PDB_2019 (BSSystemFile, 16 bytes)
class BSSystemFile
{
public:
    enum AccessMode
    {
        ACCESS_READ = 0,
        ACCESS_WRITE = 1,
        ACCESS_READ_WRITE = 2
    };

    enum OpenMode
    {
        OPEN_EXISTING = 0,
        OPEN_ALWAYS = 1,
        OPEN_CREATE = 2
    };

    BSSystemFile() throw();
    BSSystemFile(const char* apFileName, AccessMode aeAccess, OpenMode aeMode, bool abAsync, uint64_t aSize,
                 bool abCache) throw();
    ~BSSystemFile() throw();
    BSSystemFile& operator=(BSSystemFile& arOther) throw();

    uint32_t uiFlags;
    void* hFile;
};

// src: RTTI (vtable ??_7NiFile@@6B@)
class NiFile : public NiBinaryStream_ctor_
{
public:
    enum OpenMode
    {
        READ_ONLY = 0,
        WRITE_ONLY = 1,
        APPEND_ONLY = 2,
        READ_WRITE = 3
    };

    NiFile(const char* pcName, OpenMode eMode, size_t auiBufferSize);
    virtual ~NiFile();

    size_t m_uiBufferAllocSize;     // 0x10
    size_t m_uiBufferReadSize;      // 0x18
    size_t m_uiPos;                 // 0x20
    size_t m_uiCurrentFilePos;      // 0x28
    char* m_pBuffer;                // 0x30
    BSSystemFile m_kSystemFile;     // 0x38
    OpenMode m_eMode;               // 0x48
    bool m_bGood;                   // 0x4c
};

// src: PC_PDB_2019 0x141b3e7e0
NiFile::NiFile(const char* pcName, OpenMode eMode, size_t auiBufferSize)
{
    m_eMode = eMode;
    m_uiCurrentFilePos = 0;

    BSSystemFile::AccessMode access;
    BSSystemFile::OpenMode open;
    switch (eMode)
    {
    case READ_ONLY:
        access = BSSystemFile::ACCESS_READ;
        open = BSSystemFile::OPEN_EXISTING;
        break;
    case WRITE_ONLY:
        access = BSSystemFile::ACCESS_READ_WRITE;
        open = BSSystemFile::OPEN_CREATE;
        break;
    case READ_WRITE:
        access = BSSystemFile::ACCESS_WRITE;
        open = BSSystemFile::OPEN_EXISTING;
        break;
    default:
        access = BSSystemFile::ACCESS_WRITE;
        open = BSSystemFile::OPEN_CREATE;
        break;
    }

    BSSystemFile newfile(pcName, access, open, false, 0, false);
    if (!(newfile.uiFlags & 0x3fffffff))
    {
        m_kSystemFile = newfile;
        m_bGood = true;
    }
    else
    {
        m_bGood = false;
    }

    m_uiBufferAllocSize = auiBufferSize;
    m_uiBufferReadSize = 0;
    m_uiPos = 0;
    if (m_bGood && auiBufferSize)
        m_pBuffer = (char*)NiMalloc(auiBufferSize);
    else
        m_pBuffer = 0;
}
