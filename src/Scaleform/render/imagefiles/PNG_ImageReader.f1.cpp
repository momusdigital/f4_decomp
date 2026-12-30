// Functions of Scaleform/render/imagefiles/PNG_ImageReader in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x1424210b0  Scaleform/render/imagefiles/PNG_ImageReader.cpp:183
namespace ns_Scaleform_Render_PNG_LibPNGInput_ctor {
struct LibPNGInput;
struct File;

struct LibPNGInput
{
    void* m0; // +0x0
    unsigned char m8; // +0x8
    uint8_t pad9[0x8b];
    unsigned char m94; // +0x94
    uint8_t pad95[0x103];
    void* pFile; // +0x198
    unsigned char IsInitialized; // +0x1a0
};

struct File
{
    virtual void vf0();
    virtual void* GetFilePath();
    virtual unsigned char IsValid();
    virtual void IsWritable();
    virtual void Tell();
    virtual void LTell();
    virtual void GetLength();
    virtual void LGetLength();
    virtual void GetErrorCode();
    virtual void Write();
    virtual int Read(void*, int);
};

extern unsigned char Scaleform_Render_PNG_LibPNGInput_vftable[];
void* Scaleform_RefCountImpl_AddRef(void*);
void* Scaleform_Render_PNG_LibPNGInput_StartImage(void*);
int png_sig_cmp(void*, int, int);
void* strcpy_s_2(void*, int, void*);
void* memset_2(void*, int, int);

void* Scaleform_Render_PNG_LibPNGInput_ctor(LibPNGInput* apArg1, File* pin)
{
    // /GS: the game's function checks a stack cookie at [rsp + 0x28]: a local array sits below it
    unsigned char pbSig[8];
    apArg1->m0 = Scaleform_Render_PNG_LibPNGInput_vftable;
    if (pin != 0)
    {
        Scaleform_RefCountImpl_AddRef(pin);
    }
    apArg1->pFile = pin;
    apArg1->IsInitialized = 0;
    if (pin != 0)
    {
        unsigned char result2 = pin->IsValid();
        if (result2 != 0)
        {
            memset_2(&apArg1->m8, 0, 0x190);
            void* result4 = pin->GetFilePath();
            strcpy_s_2(&apArg1->m94, 0x100, result4);
            int result6 = pin->Read(pbSig, 8);
            if (result6 == 8)
            {
                int result7 = png_sig_cmp(pbSig, 0, result6);
                if (result7 == 0)
                {
                    Scaleform_Render_PNG_LibPNGInput_StartImage(apArg1);
                }
            }
        }
    }
    return apArg1;
}
}   // namespace ns_Scaleform_Render_PNG_LibPNGInput_ctor

// @f4 0x1424220f0  Scaleform/render/imagefiles/PNG_ImageReader.cpp:491
namespace Scaleform {

class File;

namespace Render {

class FileHeaderReaderImpl
{
public:
    FileHeaderReaderImpl(File* file, unsigned char* headerArg, unsigned __int64 headerArgSize, unsigned char* buffer, unsigned char size);
    unsigned char* pHeader;
};

int png_sig_cmp(unsigned char* sig, unsigned __int64 start, unsigned __int64 num);    // png_sig_cmp

namespace PNG {

class FileReader
{
public:
    virtual bool MatchFormat(File* file, unsigned char* headerArg, unsigned __int64 headerArgSize) const;
};

// src: PC_PDB_2019 0x1424220f0
bool FileReader::MatchFormat(File* file, unsigned char* headerArg, unsigned __int64 headerArgSize) const
{
    unsigned char buffer[8];
    FileHeaderReaderImpl header(file, headerArg, headerArgSize, buffer, 8);
    if (!header.pHeader)
        return false;
    return png_sig_cmp(header.pHeader, 0, 8) == 0;
}

}
}
}
