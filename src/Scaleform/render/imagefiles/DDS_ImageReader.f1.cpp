// Functions of Scaleform/render/imagefiles/DDS_ImageReader in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x142420c90  Scaleform/render/imagefiles/DDS_ImageReader.cpp:436
namespace ns_Scaleform_Render_DDS_FileReader_MatchFormat {
namespace Scaleform {

class File;

namespace Render {

class FileHeaderReaderImpl
{
public:
    FileHeaderReaderImpl(File* file, unsigned char* headerArg, unsigned __int64 headerArgSize, unsigned char* buffer, unsigned char size);
    unsigned char* pHeader;
};

namespace DDS {

class FileReader
{
public:
    virtual bool MatchFormat(File* file, unsigned char* headerArg, unsigned __int64 headerArgSize) const;
};

// src: PC_PDB_2019 0x142420c90
bool FileReader::MatchFormat(File* file, unsigned char* headerArg, unsigned __int64 headerArgSize) const
{
    unsigned char buffer[8];
    FileHeaderReaderImpl header(file, headerArg, headerArgSize, buffer, 4);
    const unsigned char* p = header.pHeader;
    return p && p[0] == 'D' && p[1] == 'D' && p[2] == 'S' && p[3] == ' ';
}

}
}
}
}   // namespace ns_Scaleform_Render_DDS_FileReader_MatchFormat

// @f4 0x142420e80  Scaleform/render/imagefiles/DDS_ImageReader.cpp:399
namespace ns_Scaleform_Render_DDS_DDSFileImageSource_ReadHeader {
// src: Scaleform GFx 4.3.28, Src/Render/ImageFiles/DDS_ImageReader.cpp, DDSFileImageSource::ReadHeader

namespace Scaleform {
namespace Render {
namespace DDS {

// src: reasoned
class File {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual long long GetModifyTime();                 // slot 5 (+0x28)
    virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual int Read(void* pbuf, int numBytes);        // slot 10 (+0x50)
    virtual void v11(); virtual void v12(); virtual void v13();
    virtual int Seek(int offset, int origin);          // slot 14 (+0x70)
    inline unsigned int ReadUInt32() { unsigned int v = 0; Read(&v, 4); return v; }
};

// src: PC_PDB_2019 0x142420e80
struct DDSDescr {
    unsigned char raw[0x1c];
};

// src: PC_PDB_2019 0x142420e80
struct DDSHeaderInfo {
    unsigned int Width;       // 0x3c
    unsigned int Height;      // 0x40
    unsigned int pad44;
    unsigned int Format;      // 0x48
    unsigned int pad4c;
    DDSDescr Descr;           // 0x50
    unsigned char flag;       // 0x6c
    unsigned char pad6d[3];
};

}}}

extern "C" void Scaleform_Render_DDS_DDSDescr_CalcShifts(void* d);
extern "C" bool Scaleform_Render_DDS_Image_ParseDDSHeader(Scaleform::Render::DDS::DDSHeaderInfo* info, void* data, int flag);

namespace Scaleform { namespace Render { namespace DDS {

// src: reasoned
class ImageSize {
public:
    unsigned int Width, Height;
    ImageSize() {}
    ImageSize& operator=(const ImageSize& o) { Width = o.Width; Height = o.Height; return *this; }
    ImageSize(unsigned int w, unsigned int h) : Width(w), Height(h) {}
};
class FileImageSource {
public:
    virtual ~FileImageSource();
    unsigned int pad8;
    unsigned int pad0c;
    unsigned int Format;      // 0x10
    ImageSize Size;           // 0x14
    unsigned int pad1c;
    File* pFile;              // 0x20
    long long ModifyTime;     // 0x28
    unsigned char pad30[8];
};

// src: PC_PDB_2019 0x142420e80
class DDSFileImageSource : public FileImageSource {
public:
    unsigned char ImageDesc[4];   // 0x38
    DDSHeaderInfo HeaderInfo;     // 0x3c
    bool ReadHeader();
};

// src: PC_PDB_2019 0x142420e80
bool DDSFileImageSource::ReadHeader() {
    unsigned int fourcc;
    unsigned char buf[0x100];
    pFile->Read(&fourcc, 4);
    if (fourcc != 0x20534444) return false;
    unsigned int sz = pFile->ReadUInt32();
    if (sz != 124) return false;
    if (pFile->Read(buf, 0x78) != 0x78) return false;
    if (!Scaleform_Render_DDS_Image_ParseDDSHeader(&HeaderInfo, buf, 0)) return false;
    if (HeaderInfo.Format == 0x35) pFile->Seek(0x14, 1);
    HeaderInfo.flag = 0;
    Scaleform_Render_DDS_DDSDescr_CalcShifts(&HeaderInfo.Descr);
    if (Format == 0) Format = HeaderInfo.Format;
    Size = ImageSize(HeaderInfo.Width, HeaderInfo.Height);
    ModifyTime = pFile->GetModifyTime();
    return true;
}

}}}
}   // namespace ns_Scaleform_Render_DDS_DDSFileImageSource_ReadHeader
