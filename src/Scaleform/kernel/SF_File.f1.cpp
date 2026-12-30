// Functions of Scaleform/kernel/SF_File in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x14239db40  Scaleform/kernel/SF_File.cpp:559
namespace Scaleform {

class File
{
public:
    virtual ~File();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual int Write(const unsigned char* pbuffer, int numBytes);
    virtual int Read(unsigned char* pbuffer, int numBytes);
    virtual int CopyFromStream(File* pstream, int byteSize);
};

class BufferedFile : public File
{
public:
    virtual int CopyFromStream(File* pstream, int byteSize);
};

// src: PC_PDB_2019 0x14239db40
int BufferedFile::CopyFromStream(File* pstream, int byteSize)
{
    unsigned char buff[0x4000];
    int copiedBytes = 0;
    while (byteSize) {
        int sz = byteSize > 0x4000 ? 0x4000 : byteSize;
        int sz2 = pstream->Read(buff, sz);
        int sz3 = 0;
        if (sz2 > 0)
            sz3 = Write(buff, sz2);
        copiedBytes += sz3;
        byteSize -= sz3;
        if (sz3 < sz)
            break;
    }
    return copiedBytes;
}

}
