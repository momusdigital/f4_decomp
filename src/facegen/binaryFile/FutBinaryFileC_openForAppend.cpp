#include "f4_common.h"
#include <stdio.h>
#include <string>
#include <vector>
#include "MemoryManager.h"

inline void __cdecl operator delete(void* pointer) throw()
{
    if (pointer)
        MemoryManager::Instance().Deallocate(pointer, false);
}

enum FutErrorCodeE
{
    FUTERR_FILE_INCORRECT_TYPE = 2,
    FUTERR_FILE_NOT_READABLE = 4
};

void futSetLastError(FutErrorCodeE code, std::string message);

class FutBinaryFileC
{
public:
    virtual ~FutBinaryFileC();
    virtual bool openForRead(const std::string& fname);
    virtual bool openForOverwrite(const std::string& fname);
    virtual bool openForUpdate(const std::string& fname);
    virtual bool openForAppend(const std::string& fname);
    virtual bool Write(const void* buffer, unsigned int size, unsigned int count);
    virtual bool readHeader(void* buffer, unsigned int size, unsigned int flag);
    virtual void UnresolvedVirtual7();
    virtual void UnresolvedVirtual8();
    virtual void UnresolvedVirtual9();
    virtual void close();

    std::string m_fname;
    std::string fileId;
    FILE* fptr;
};

bool FutBinaryFileC::openForAppend(const std::string& fname)
{
    close();
    fptr = fopen(fname.c_str(), "a+b");
    if (!fptr)
    {
        futSetLastError(FUTERR_FILE_NOT_READABLE, fname);
        return false;
    }
    std::vector<char> buff(fileId.size() + 1);
    char* data = &buff[0];
    if (readHeader(data, static_cast<unsigned int>(fileId.size()), 1))
    {
        data[5] = fileId[5];
        if (fileId != data)
        {
            futSetLastError(FUTERR_FILE_INCORRECT_TYPE, fname);
            close();
            return false;
        }
        m_fname = fname;
        return true;
    }
    return false;
}
