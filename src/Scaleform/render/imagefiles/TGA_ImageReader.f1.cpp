// Functions of Scaleform/render/imagefiles/TGA_ImageReader in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x14241ffe0  Scaleform/render/imagefiles/TGA_ImageReader.cpp:198
namespace Scaleform
{
    typedef unsigned char UByte;
    typedef unsigned short UInt16;
    typedef size_t UPInt;

    class File
    {
    public:
        virtual ~File();
        virtual const char* GetFilePath();
        virtual bool IsValid();
        virtual bool IsWritable();
        virtual int Tell();
        virtual __int64 LTell();
        virtual int GetLength();
    };

    namespace Render
    {
        class FileHeaderReaderImpl
        {
        public:
            FileHeaderReaderImpl(File* file, UByte* headerArg, UPInt headerArgSize, UByte* buffer, UByte bufferSize);

            bool operator!() const { return pHeader == 0; }
            UByte operator[](unsigned i) const { return pHeader[i]; }

            const UByte* pHeader;
        };

        template<unsigned N>
        class FileHeaderReader : public FileHeaderReaderImpl
        {
        public:
            FileHeaderReader(File* file, UByte* headerArg, UPInt headerArgSize)
                : FileHeaderReaderImpl(file, headerArg, headerArgSize, Buffer, N)
            {
            }

            UByte Buffer[N];
        };

        class ImageFileReader
        {
        public:
            virtual ~ImageFileReader() {}
        };

        namespace TGA
        {
            class FileReader : public ImageFileReader
            {
            public:
                virtual bool MatchFormat(File* file, UByte* headerArg, UPInt headerArgSize) const;
            };
        }
    }
}

// Accepts an uncompressed true-colour (type 2) or colour-mapped (type 1) TGA with 8, 24 or 32 bits per pixel whose
// file is long enough for its pixels.
// src: PC_PDB_2019 0x14241ffe0
bool Scaleform::Render::TGA::FileReader::MatchFormat(File* file, UByte* headerArg, UPInt headerArgSize) const
{
    FileHeaderReader<18> header(file, headerArg, headerArgSize);
    if (!header)
        return false;

    int colorMapType = header[1];
    int imageType = header[2];
    UByte colorMapEntrySize = header[7];
    int width = header[12] | (header[13] << 8);
    int height = header[14] | (header[15] << 8);
    UByte bpp = header[16];

    if (colorMapType == 0)
    {
        if (imageType != 2)
            return false;
    }
    else if (colorMapType == 1)
    {
        if (imageType != 1)
            return false;
    }
    else
        return false;

    if (colorMapEntrySize != 0 && colorMapEntrySize != 24 && colorMapEntrySize != 32)
        return false;
    if (bpp != 8 && bpp != 24 && bpp != 32)
        return false;
    if (header[17] & 0xC0)
        return false;

    if (file->GetLength() < 18 + width * height * (bpp >> 3))
        return false;
    return true;
}
