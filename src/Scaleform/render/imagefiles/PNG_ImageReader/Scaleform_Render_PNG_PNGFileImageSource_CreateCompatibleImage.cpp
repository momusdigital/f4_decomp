// src: Scaleform GFx 4.3.28, Src/Render/ImageFiles/PNG_ImageReader.cpp, PNGFileImageSource::CreateCompatibleImage
// src: PC_PDB_2019 0x142421680
#include "f4_common.h"

namespace Scaleform {

typedef size_t UPInt;
typedef unsigned long UInt32;
typedef long long SInt64;
typedef unsigned long long UInt64;

class MemoryHeap
{
public:
    virtual ~MemoryHeap();
    virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Slot4();
    virtual void Slot5(); virtual void Slot6(); virtual void Slot7(); virtual void Slot8();
    virtual void Slot9();
    virtual void* Alloc(UPInt size, void* info);
};
}
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

struct StatInfo;
class File;
template<class T> class Ptr
{
public:
    T* pObject;
    inline operator T*() const { return pObject; }
};

namespace Render {

enum ImageFormat { Image_None = 0 };
template<class T> class Size { public: T Width, Height; Size(const Size& s) : Width(s.Width), Height(s.Height) {} };
typedef Size<UInt32> ImageSize;
class ImageUpdateSync { public: virtual ~ImageUpdateSync(); };
class TextureManagerBase { public: virtual ~TextureManagerBase(); UPInt pad; };
class TextureManager : public TextureManagerBase, public ImageUpdateSync {};
class ImageData;

struct ImageCreateArgs
{
    unsigned          Use;
    MemoryHeap*       pHeap;
    TextureManager*   pManager;
    ImageUpdateSync*  pUpdateSync;
    ImageFormat       Format;

    MemoryHeap*      GetHeap() const { return pHeap ? pHeap : Scaleform_Memory_pGlobalHeap; }
    ImageUpdateSync* GetUpdateSync() const { return pUpdateSync ? pUpdateSync : pManager; }
};

class Image
{
public:
    virtual ~Image();
    UPInt pad[4];
};

class MemoryBufferImage : public Image
{
public:
    MemoryBufferImage(ImageFormat format, const ImageSize& size, unsigned use,
                      ImageUpdateSync* sync, File* file, SInt64 filePos, UPInt length = 0);
    virtual bool Decode(ImageData* pdest, void* copyScanline, void* arg) const = 0;
    char pad[0x58 - 0x28];
};

class ImageSource
{
public:
    virtual ~ImageSource();
    virtual void Slot1(); virtual void Slot2(); virtual void Slot3();
    virtual ImageFormat GetFormat() const;
    virtual ImageSize   GetSize() const;
    virtual void Slot6(); virtual void Slot7(); virtual void Slot8(); virtual void Slot9(); virtual void Slot10();
    virtual bool IsDecodeOnlyImageCompatible(const ImageCreateArgs& args);
    virtual Image* CreateCompatibleImage(const ImageCreateArgs& args);
    UPInt pad;
};

class FileImageSource : public ImageSource
{
public:
    ImageFormat     Format;
    ImageSize       Size;
    unsigned        Use;
    Ptr<File>       pFile;
    SInt64          FilePos;
    UInt64          FileLen;
};

namespace PNG {

class Input;

class MemoryBufferImage : public Render::MemoryBufferImage
{
public:
    MemoryBufferImage(ImageFormat format, const ImageSize& size, unsigned use,
                      ImageUpdateSync* sync, File* file, SInt64 filePos, UPInt length = 0)
    : Render::MemoryBufferImage(format, size, use, sync, file, filePos, length)
    { }
    virtual bool Decode(ImageData* pdest, void* copyScanline, void* arg) const;
};

class PNGFileImageSource : public FileImageSource
{
    ImageFormat SourceFormat;
    Input*      pOriginalInput;
public:
    virtual Image* CreateCompatibleImage(const ImageCreateArgs& args);
};

}}}

inline void* operator new(size_t size, Scaleform::MemoryHeap* heap) { return heap->Alloc(size, 0); }
inline void operator delete(void*, Scaleform::MemoryHeap*) {}

namespace Scaleform { namespace Render { namespace PNG {

Image* PNGFileImageSource::CreateCompatibleImage(const ImageCreateArgs& args)
{
    if (IsDecodeOnlyImageCompatible(args))
    {
        return new(args.GetHeap())
            MemoryBufferImage(GetFormat(), GetSize(),
            args.Use, args.GetUpdateSync(),
            pFile, FilePos);
    }
    return Render::ImageSource::CreateCompatibleImage(args);
}

}}}
