#include "f4_common.h"
#include "MemoryManager.h"
#include <stdio.h>
#include <string>
#include <vector>

// Q14: the game inlines these std::vector members in the form VS2012 gives without its try/catch blocks.
namespace std
{
template <>
inline char* _Uninit_copy<vector<char>::const_iterator, char*, allocator<char> >(
    vector<char>::const_iterator _First, vector<char>::const_iterator _Last, char* _Dest,
    _Wrap_alloc<allocator<char> >& _Al, _Nonscalar_ptr_iterator_tag)
{
    for (; _First != _Last; ++_Dest, ++_First)
        _Al.construct(_Dest, *_First);
    return _Dest;
}

template <>
inline vector<char>::vector(const vector<char>& _Right)
    : _Mybase(_Right._Getal().select_on_container_copy_construction())
{
    if (_Buy(_Right.size()))
        this->_Mylast = _Ucopy(_Right.begin(), _Right.end(), this->_Myfirst);
}
}

inline void* operator new(size_t auiSize)
{
    return MemoryManager::Instance().Allocate(auiSize, 0, false);
}

inline void operator delete(void* apMemory)
{
    MemoryManager::Instance().Deallocate(apMemory, false);
}

// src: reasoned (values from the calls in the FutBinaryFileC open functions)
enum FutErrorCodeE {
    FUT_ERR_BAD_FILE_TYPE = 2,
    FUT_ERR_FILE_OPEN = 4
};

void futSetLastError(FutErrorCodeE aeCode, std::string aMessage);

// src: PC_PDB_2019 (FutBinaryFileC, 0x50 bytes)
class FutBinaryFileC {
public:
    virtual ~FutBinaryFileC();
    virtual void openForRead();
    virtual void openForOverwrite();
    virtual bool openForUpdate(const std::string& fname);
    virtual void openForAppend();
    virtual void writeHeader();
    virtual bool read(void* apData, unsigned int auiSize, unsigned int auiNum);
    virtual void write();
    virtual void Unk40();
    virtual void seek();
    virtual void close();

    std::string m_fname;   // 08
    std::string fileId;    // 28
    FILE* fptr;            // 48
};

// src: PC_PDB_2019 0x14292e590
bool FutBinaryFileC::openForUpdate(const std::string& fname)
{
    close();
    fptr = fopen(fname.c_str(), "r+b");
    if (!fptr) {
        futSetLastError(FUT_ERR_FILE_OPEN, fname);
        return false;
    }
    std::vector<char> buff(fileId.size() + 1);
    if (!read(&buff[0], (unsigned int)fileId.size(), 1))
        return false;
    std::vector<char> buff2(buff);
    buff2[5] = fileId[5];
    if (fileId.compare(&buff2[0]) != 0) {
        futSetLastError(FUT_ERR_BAD_FILE_TYPE, fname);
        close();
        return false;
    }
    fileId[5] = '0';
    m_fname = fname;
    return true;
}
