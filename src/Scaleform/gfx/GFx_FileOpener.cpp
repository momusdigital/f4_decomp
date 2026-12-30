// Functions of Scaleform/gfx/GFx_FileOpener in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x1422f01d0  Scaleform/gfx/GFx_FileOpener.cpp:34
namespace Scaleform {

class MemoryHeap
{
public:
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual void Unknown09();
    virtual void Unknown10();
    virtual void Unknown11();
    virtual void Free(void* ptr);
};

// Scaleform::Memory::pGlobalHeap
extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

class String
{
public:
    struct DataDesc
    {
        unsigned __int64 Size;
        volatile long RefCount;

        void Release()
        {
            if (_InterlockedDecrement(&RefCount) == 0)
            {
                Scaleform_Memory_pGlobalHeap->Free(this);
            }
        }
    };

    String(const char* data);
    ~String() { GetData()->Release(); }

    DataDesc* GetData() const { return (DataDesc*)(pData & ~(unsigned __int64)3); }

    unsigned __int64 pData;
};

struct FileStat
{
    __int64 ModifyTime;
    __int64 AccessTime;
    __int64 FileSize;
};

class SysFile
{
public:
    static bool GetFileStat(FileStat* pfileStats, const String& path);
};

namespace GFx {

class FileOpenerBase
{
public:
    virtual ~FileOpenerBase();
    virtual void* OpenFile(const char* purl, int flags, int mode);
    virtual __int64 GetFileModifyTime(const char* purl) = 0;
};

class FileOpener : public FileOpenerBase
{
public:
    virtual __int64 GetFileModifyTime(const char* purl);
};

// src: PC_PDB_2019 0x1422f01d0
__int64 FileOpener::GetFileModifyTime(const char* purl)
{
    FileStat fileStat;
    if (SysFile::GetFileStat(&fileStat, purl))
    {
        return fileStat.ModifyTime;
    }
    return -1;
}

}  // namespace GFx
}  // namespace Scaleform
