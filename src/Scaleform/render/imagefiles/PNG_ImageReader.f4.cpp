// Functions of Scaleform/render/imagefiles/PNG_ImageReader in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x142421d40  Scaleform/render/imagefiles/PNG_ImageReader.cpp:423
namespace ns_Scaleform_Render_PNG_MemoryBufferImage_Decode {
// src: PC_PDB_2019 0x142421d40
// virtual bool Scaleform::Render::PNG::MemoryBufferImage::Decode(Scaleform::Render::ImageData* pdest,
//     CopyScanlineFunc copyScanline, void* arg) const (Scaleform/Render/ImageFiles/PNG_ImageReader.cpp):
// wraps the image's PNG bytes in a memory file and decodes them into pdest through libpng.

namespace Scaleform {

typedef unsigned char UByte;
typedef unsigned __int64 UPInt;

// RefCountImplCore::~RefCountImplCore (not bound yet).
class RefCountImplCore;
void Scaleform_RefCountImplCore_dtor(RefCountImplCore* apThis);

// src: Scaleform SDK (MemoryHeap)
class MemoryHeap {
public:
    struct AllocInfo;

    virtual void VSlot00();
    virtual void VSlot01();
    virtual void VSlot02();
    virtual void VSlot03();
    virtual void VSlot04();
    virtual void VSlot05();
    virtual void VSlot06();
    virtual void VSlot07();
    virtual void VSlot08();
    virtual void VSlot09();
    virtual void* Alloc(UPInt size, const AllocInfo* info = 0);   // 50
    virtual void VSlot11();
    virtual void Free(void* p);                                    // 60
};

}

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Scaleform::Memory::pGlobalHeap

namespace Scaleform {

// src: Scaleform SDK (RefCountImplCore)
class RefCountImplCore {
public:
    RefCountImplCore() : RefCount(1) {}
    virtual ~RefCountImplCore();

    volatile long RefCount;   // 08
};

// src: Scaleform SDK (RefCountImpl)
class __declspec(novtable) RefCountImpl : public RefCountImplCore {
};

// src: Scaleform SDK (String: the data pointer's low two bits are flags)
class String {
public:
    struct DataDesc {
        UPInt Size;              // 00 (top bit: a flag)
        volatile long RefCount;   // 08

        void Release()
        {
            if (_InterlockedDecrement(&RefCount) == 0)
                Scaleform_Memory_pGlobalHeap->Free(this);
        }
    };

    String(const String& src);
    ~String() { GetData()->Release(); }

    DataDesc* GetData() const { return (DataDesc*)(HeapTypeBits & ~UPInt(3)); }
    UPInt GetSize() const { return GetData()->Size & 0x7fffffffffffffffULL; }
    bool IsEmpty() const { return GetSize() == 0; }

    union {
        DataDesc* pData;
        UPInt HeapTypeBits;
    };
};

// src: Scaleform SDK (File)
class __declspec(novtable) File : public RefCountImpl {
public:
    virtual const char* GetFilePath();
    virtual bool IsValid();
};

// src: Scaleform SDK (MemoryFile)
class MemoryFile : public File {
public:
    MemoryFile(const String& fileName, const UByte* pBuffer, UPInt buffSize) : FilePath(fileName)
    {
        pFileData = pBuffer;
        FileDataSize = (int)buffSize;
        FileIndex = 0;
        Valid = !fileName.IsEmpty() && pBuffer && FileDataSize > 0;
    }

    virtual const char* GetFilePath();
    virtual bool IsValid();

    String FilePath;          // 10
    const UByte* pFileData;   // 18
    int FileDataSize;         // 20
    int FileIndex;            // 24
    bool Valid;               // 28
};

namespace Render {

enum ImageFormat {
};

class Palette;
class ImageData;

typedef void (*CopyScanlineFunc)(UByte* pd, const UByte* ps, UPInt size, Palette* pal, void* arg);

namespace PNG {

// src: Scaleform SDK (PNG::LibPNGInput)
class LibPNGInput {
public:
    void* operator new(size_t size) { return Scaleform_Memory_pGlobalHeap->Alloc(size); }
    void operator delete(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }

    LibPNGInput(File* pin);
    virtual ~LibPNGInput();
    virtual void VSlot01();
    virtual void VSlot02();
    virtual bool Decode(ImageFormat format, ImageData* pdest, CopyScanlineFunc copyScanline, void* arg);   // 18

    bool IsValid() const { return Valid; }

    char unk08[0x1a0 - 0x08];
    bool Valid;   // 1a0
};

}

// src: Scaleform SDK (Render::MemoryBufferImage, reduced)
class MemoryBufferImage {
public:
    virtual ~MemoryBufferImage();
    virtual bool Decode(ImageData* pdest, CopyScanlineFunc copyScanline, void* arg) const;

    char unk08[0x28 - 0x08];
    ImageFormat Format;       // 28
    char unk2c[0x38 - 0x2c];
    const UByte* pFileData;   // 38
    UPInt FileSize;           // 40
    char unk48[0x50 - 0x48];
};

namespace PNG {

class MemoryBufferImage : public Render::MemoryBufferImage {
public:
    virtual bool Decode(ImageData* pdest, CopyScanlineFunc copyScanline, void* arg) const;

    String FilePath;   // 50
};

bool MemoryBufferImage::Decode(ImageData* pdest, CopyScanlineFunc copyScanline, void* arg) const
{
    MemoryFile file(FilePath, pFileData, FileSize);
    File* pin = &file;
    if (pin->IsValid()) {
        LibPNGInput* input = new LibPNGInput(pin);
        if (input) {
            if (!input->IsValid()) {
                delete input;
                return false;
            }
            bool result = input->Decode(Format, pdest, copyScanline, arg);
            delete input;
            return result;
        }
    }
    return false;
}

}
}
}
}   // namespace ns_Scaleform_Render_PNG_MemoryBufferImage_Decode

// @f4 0x142422180  Scaleform/render/imagefiles/PNG_ImageReader.cpp:466
namespace ns_Scaleform_Render_PNG_PNGFileImageSource_ReadHeader {
namespace Scaleform
{
    class MemoryHeap;
}

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform
{
    class MemoryHeap
    {
    public:
        virtual ~MemoryHeap();
        virtual void Unk_01();
        virtual void Unk_02();
        virtual void Unk_03();
        virtual void Unk_04();
        virtual void Unk_05();
        virtual void Unk_06();
        virtual void Unk_07();
        virtual void Unk_08();
        virtual void Unk_09();
        virtual void* Alloc(size_t size, const void* pinfo);
    };

    class File
    {
    public:
        virtual ~File();
        virtual const char* GetFilePath();
        virtual bool IsValid();
    };

    namespace Render
    {
        struct ImageSize
        {
            void SetSize(unsigned w, unsigned h) { Width = w; Height = h; }
            ImageSize& operator=(const ImageSize& sz) { SetSize(sz.Width, sz.Height); return *this; }
            unsigned Width;
            unsigned Height;
        };

        enum ImageFormat
        {
        };

        class FileImageSource
        {
        public:
            virtual ~FileImageSource();

            int RefCount;
            unsigned unk0C;
            unsigned Use;
            ImageSize Size;
            File* pFile;
            uint64_t FilePos;
            uint64_t unk30;
        };

        namespace PNG
        {
            class Input
            {
            public:
                virtual ~Input();
                virtual void Unk_01();
                virtual void Unk_02();
                virtual void Unk_03();
                virtual ImageSize GetSize() const;
            };

            class LibPNGInput : public Input
            {
            public:
                LibPNGInput(File* pfile);

                bool IsValid() const { return Valid; }

                static void* operator new(size_t size, MemoryHeap* pheap) { return pheap->Alloc(size, 0); }
                static void operator delete(void* p, MemoryHeap* pheap);
                static void operator delete(void* p);

                uint8_t unk008;
                uint8_t unk009[0x197];
                bool Valid;
            };

            class PNGFileImageSource : public FileImageSource
            {
            public:
                bool ReadHeader();

                ImageFormat SourceFormat;
                Input* pOriginalInput;
            };
        }
    }
}

namespace Scaleform
{
    namespace Render
    {
        namespace PNG
        {
            static Input* CreateInput(File* pfile)
            {
                if (!pfile || !pfile->IsValid())
                    return 0;
                LibPNGInput* pinput = new (Scaleform_Memory_pGlobalHeap) LibPNGInput(pfile);
                if (!pinput)
                    return 0;
                if (!pinput->IsValid())
                {
                    delete pinput;
                    return 0;
                }
                return pinput;
            }

            // Opens the PNG decoder over the file and takes the image size from it.
            // src: PC_PDB_2019 0x142422180
            bool PNGFileImageSource::ReadHeader()
            {
                pOriginalInput = CreateInput(pFile);
                if (!pOriginalInput)
                    return false;

                Size = pOriginalInput->GetSize();
                if (Use == 0)
                    Use = 1;
                return true;
            }
        }
    }
}
}   // namespace ns_Scaleform_Render_PNG_PNGFileImageSource_ReadHeader
