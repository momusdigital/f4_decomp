#define _HAS_EXCEPTIONS 0
#include "f4_common.h"

#include <new>
#include <stdio.h>
#include <string>
#include <vector>

// src: PC_PDB_2019 0x141b0efd0
class MemoryManager
{
public:
    void* Allocate(size_t size, unsigned alignment, bool aligned);
    void Deallocate(void* memory, bool aligned);
    static MemoryManager& Instance();

protected:
    static void UpdateInitState(char* buffer, unsigned* initFence);
};

extern char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;

inline MemoryManager& MemoryManager::Instance()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
}

inline void* operator new(size_t size)
{
    return MemoryManager::Instance().Allocate(size, 0, false);
}

inline void operator delete(void* memory) throw()
{
    MemoryManager::Instance().Deallocate(memory, false);
}

// src: reasoned names for file ID and file access errors
enum FutErrorCodeE
{
    WrongFileId = 2,
    FileError = 4
};

// src: PC_PDB_2019 0x14292da50
void futSetLastError(FutErrorCodeE error, std::string fileName);

// src: PC_PDB_2019 0x14292e150
class FutBinaryFileC
{
public:
    virtual ~FutBinaryFileC();
    virtual bool openForRead(const std::string& a_fname);
    virtual bool openForOverwrite(const std::string& fileName);
    virtual bool openForUpdate(const std::string& fileName);
    virtual bool openForAppend(const std::string& fileName);
    virtual bool Write(const void* data, unsigned size, unsigned count);
    virtual bool readHeader(void* data, unsigned size, unsigned count);
    // src: reasoned names for file operations
    virtual bool Read(void* data, unsigned size, unsigned count);
    virtual bool writeHeader(const void* data, unsigned size, unsigned count);
    virtual bool flush();
    virtual void close();

private:
    std::string m_fname;
    std::string fileId;
    FILE* fptr;
};

// src: PC_PDB_2019 0x14292e150
bool FutBinaryFileC::openForRead(const std::string& a_fname)
{
    close();
    fptr = fopen(a_fname.c_str(), "rb");
    if (!fptr)
    {
        futSetLastError(FileError, a_fname);
        return false;
    }

    std::vector<char> buff(fileId.size() + 1);
    if (!readHeader(&buff[0], static_cast<unsigned>(fileId.size()), 1))
        return false;

    std::vector<char> buff2(buff);
    buff2[5] = fileId[5];
    if (fileId != &buff2[0])
    {
        futSetLastError(WrongFileId, a_fname);
        close();
        return false;
    }
    if (buff[5] > '0' && fileId[5] != buff[5])
    {
        futSetLastError(FileError, a_fname);
        close();
        return false;
    }

    fileId[5] = buff[5];
    m_fname = a_fname;
    return true;
}
