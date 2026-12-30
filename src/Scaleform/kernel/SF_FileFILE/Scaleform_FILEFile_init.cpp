#include "f4_common.h"
#include <stdio.h>
#include <errno.h>

extern "C" __declspec(dllimport) unsigned int __stdcall SetErrorMode(unsigned int uMode);

// open-mode strings
extern const char str_rb[]; // "rb"
extern const char str_wb[]; // "wb"
extern const char str_w_b[]; // "w+b"
extern const char str_a_b[]; // "a+b"
extern const char str_ab[]; // "ab"
extern const char str_r_b[]; // "r+b"

namespace Scaleform
{
    typedef unsigned __int64 UPInt;
    typedef __int64 SPInt;

    class MemoryHeap
    {
    public:
        virtual void vf00();
        virtual void vf08();
        virtual void vf10();
        virtual void vf18();
        virtual void vf20();
        virtual void vf28();
        virtual void vf30();
        virtual void vf38();
        virtual void vf40();
        virtual void vf48();
        virtual void* Alloc(UPInt size, unsigned flags);
        virtual void vf58();
        virtual void Free(void* p);
    };
}

// Scaleform::Memory::pGlobalHeap
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform
{
    class Memory
    {
    public:
        static void* Alloc(UPInt size) { return Scaleform_Memory_pGlobalHeap->Alloc(size, 0); }
        static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
    };

    namespace UTF8Util
    {
        SPInt GetLength(const char* putf8str, SPInt length = -1);
        UPInt DecodeString(wchar_t* pbuff, const char* putf8str, SPInt bytesLen = -1);
    }

    class String
    {
    public:
        struct DataDesc
        {
            UPInt Size;
            volatile int RefCount;
            char Data[1];
        };

        DataDesc* GetData() const { return (DataDesc*)((UPInt)pData & ~(UPInt)3); }
        const char* ToCStr() const { return GetData()->Data; }

        DataDesc* pData;
    };

    class FileConstants
    {
    public:
        enum OpenFlags
        {
            Open_Read = 1,
            Open_Write = 2,
            Open_ReadWrite = 3,
            Open_Truncate = 4,
            Open_Create = 8
        };

        enum Errors
        {
            Error_FileNotFound = 0x1001,
            Error_Access = 0x1002,
            Error_IOError = 0x1003,
            Error_DiskFull = 0x1004
        };
    };

    class File : public FileConstants
    {
    public:
        virtual ~File();

        volatile int RefCount;
    };

    class SysErrorModeDisabler
    {
        int Disabled;
        unsigned int OldMode;

    public:
        SysErrorModeDisabler(const char* pfileName)
        {
            if (pfileName && (pfileName[0] != 0) && pfileName[1] == ':')
            {
                Disabled = 1;
                OldMode = ::SetErrorMode(1);
            }
            else
                Disabled = 0;
        }

        ~SysErrorModeDisabler()
        {
            if (Disabled)
                ::SetErrorMode(OldMode);
        }
    };

    static inline int SFerror()
    {
        if (errno == ENOENT)
            return FileConstants::Error_FileNotFound;
        else if (errno == EACCES || errno == EPERM)
            return FileConstants::Error_Access;
        else if (errno == ENOSPC)
            return FileConstants::Error_DiskFull;
        else
            return FileConstants::Error_IOError;
    }

    class FILEFile : public File
    {
    private:
        void init();

    public:
        String FileName;
        bool Opened;
        FILE* fs;
        int OpenFlags;
        int ErrorCode;
        int LastOp;
    };

    // src: PC_PDB_2019 0x14241caa0
    void FILEFile::init()
    {
        const char* omode = str_rb;
        if (OpenFlags & Open_Truncate)
        {
            if (OpenFlags & Open_Read)
                omode = str_w_b;
            else
                omode = str_wb;
        }
        else if (OpenFlags & Open_Create)
        {
            if (OpenFlags & Open_Read)
                omode = str_a_b;
            else
                omode = str_ab;
        }
        else if (OpenFlags & Open_Write)
            omode = str_r_b;

        SysErrorModeDisabler disabler(FileName.ToCStr());

        wchar_t womode[16];
        wchar_t* pwFileName = (wchar_t*)Memory::Alloc((UTF8Util::GetLength(FileName.ToCStr()) + 1) * sizeof(wchar_t));
        UTF8Util::DecodeString(pwFileName, FileName.ToCStr());
        UTF8Util::DecodeString(womode, omode);
        _wfopen_s(&fs, pwFileName, womode);
        Memory::Free(pwFileName);

        if (fs)
            rewind(fs);
        Opened = (fs != NULL);
        if (!Opened)
            ErrorCode = SFerror();
        else
            ErrorCode = 0;
        LastOp = 0;
    }
}
