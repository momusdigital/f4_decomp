// Functions of facegen/binaryFile in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdio.h>
#include <sstream>

// @f4 0x14292e470  facegen/binaryFile.cpp:155
// src: PC_PDB_2019 0x14292e470
// FutBinaryFileC::openForOverwrite -- reopen the file, discarding its previous contents.

extern char str_wb[];

enum FutErrorCodeE {
    FutErrorNone = 0,
    FutErrorOpenFailed = 5
};

void futSetLastError(FutErrorCodeE a_code, std::string a_message);

static std::string duplicateName(const std::string& a_fname)
{
    std::string copy;
    copy.assign(a_fname);
    return copy;
}

class FutBinaryFileC {
public:
    virtual void slot0();
    virtual void openForRead();
    virtual void slot2();
    virtual void openForUpdate();
    virtual void openForAppend();
    virtual bool writeHeader(const char* a_data, unsigned int a_length, int a_flag);
    virtual void readHeader();
    virtual void write();
    virtual void read();
    virtual void seek();
    virtual void close();
    virtual bool openForOverwrite(const std::string& a_fname);

private:
    std::string m_fname;
    std::string fileId;
    FILE* fptr;
};

bool FutBinaryFileC::openForOverwrite(const std::string& a_fname)
{
    close();

    fptr = fopen(a_fname.c_str(), str_wb);
    if (!fptr) {
        futSetLastError(FutErrorOpenFailed, duplicateName(a_fname));
        return false;
    }

    if (!writeHeader(fileId.c_str(), (unsigned int)fileId.size(), 1)) {
        futSetLastError(FutErrorOpenFailed, duplicateName(a_fname));
        close();
        return false;
    }

    if (&m_fname != &a_fname)
        m_fname.assign(a_fname);
    return true;
}
