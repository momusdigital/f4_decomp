#include "f4_common.h"
#include <stdio.h>
#include <string>
#include <vector>

enum FutErrorCodeE { FileReadError = 1, FileOpenError = 4 };
void futSetLastError(FutErrorCodeE, std::string);

class FutBinaryFileC {
    virtual ~FutBinaryFileC();
    std::string m_fname, fileId;
    FILE* fptr;
public:
    bool isCorrectFileId(const std::string& fname);
};

struct FutFileHandle {
    FILE* file;
    void close() { fclose(file); file = 0; }
    ~FutFileHandle() { if (file) fclose(file); }
};

extern "C" char MemoryManager_Instance_cbuffer[];
extern "C" unsigned int MemoryManager_Instance_uiinitFence;
extern "C" void MemoryManager_UpdateInitState(char* cbuffer, unsigned int* fence);
extern "C" void MemoryManager_Deallocate(char* cbuffer, void* ptr, bool aligned);

inline void operator delete(void* ptr) throw()
{
    if (ptr) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, false);
    }
}

// src: PC_PDB_2019 0x14292df80
bool FutBinaryFileC::isCorrectFileId(const std::string& fname) {
    FutFileHandle fp = { fopen(fname.c_str(), "rb") };
    if (!fp.file) {
        futSetLastError(FileOpenError, fname);
        return false;
    }
    std::vector<char> buff(fileId.size() + 1);
    if (fread(&buff[0], fileId.size(), 1, fp.file) != 1) {
        fp.close();
        futSetLastError(FileReadError, fname);
        return false;
    }
    buff[fileId.size()] = 0;
    fp.close();
    buff[5] = fileId[5];
    if (fileId == &buff[0]) return true;
    return false;
}