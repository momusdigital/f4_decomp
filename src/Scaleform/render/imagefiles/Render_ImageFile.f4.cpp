// Functions of Scaleform/render/imagefiles/Render_ImageFile in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <windows.h>

// @f4 0x1422fca40  Scaleform/render/imagefiles/Render_ImageFile.cpp:41
// src: Scaleform GFx 4.3.28, Src/Render/ImageFiles/Render_ImageFile.cpp, ImageFileWriter::writeImage
// src: Scaleform GFx 4.3.28, Src/Render/Render_Image.h (ImageData, ImageBase, Image, RawImage)
// src: PC_PDB_2019 0x1422fca40

class IMemoryHeap {
public:
    virtual void* v00(); virtual void* Size(); virtual void* GetMemoryStats(); virtual void* ContainsBlockImpl();
    virtual void* AllocateAlignImpl(); virtual void* DeallocateAlignImpl(); virtual void* TryAllocateImpl(); virtual void* GetName();
    virtual void* Allocate(); virtual void* Deallocate(); virtual void* PointerInHeap(); virtual void* TotalSize();
    virtual void Free(void* memory);
};
extern IMemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

typedef unsigned char UByte;
typedef unsigned short UInt16;
typedef unsigned long UInt32;
typedef size_t UPInt;

class MemoryHeap;
class File;

template<class T> class Ptr
{
public:
    Ptr() : pObject(0) {}
    Ptr(T& r) : pObject(&r) {}
    ~Ptr() { if (pObject) pObject->Release(); }
    T* operator -> () const { return pObject; }
    operator bool() const { return pObject != 0; }
    Ptr& operator = (T& r) { if (pObject) pObject->Release(); pObject = &r; return *this; }
    T* pObject;
};

namespace Render {

enum ImageFormat { Image_None = 0 };

template<class T>
class Size
{
public:
    T Width, Height;
    Size() : Width(0), Height(0) {}
    Size(T w, T h) : Width(w), Height(h) {}
};
typedef Size<UInt32> ImageSize;

class Palette
{
public:
    void Release()
    {
        if ((_InterlockedExchangeAdd((long*)&RefCount, -1) - 1) == 0)
            Scaleform_Memory_pGlobalHeap->Free(this);
    }
    int RefCount;
};

struct ImagePlane
{
    unsigned Width, Height;
    UPInt Pitch;
    UPInt DataSize;
    UByte* pData;
    ImagePlane() : Width(0), Height(0), Pitch(0), DataSize(0), pData(0) {}
};

class ImageData
{
public:
    ImageFormat Format;
    unsigned Use;
    UByte Flags;
    UByte LevelCount;
    UInt16 RawPlaneCount;
    ImagePlane* pPlanes;
    Ptr<Palette> pPalette;
    ImagePlane Plane0;

    ImageData()
        : Format(Image_None), Use(0), Flags(0), LevelCount(0), RawPlaneCount(1),
          pPlanes(&Plane0) {}
    ~ImageData() { freePlanes(); }
private:
    void freePlanes();
};

enum ImageUse { ImageUse_MapSimThread = 0x40 };

struct ImageWriteArgs { int FileFormat; };

class Image;
class ImageBase
{
public:
    virtual ~ImageBase();
    virtual void Slot1();
    virtual void Release();
    enum ImageType { Type_ImageBase, Type_Image, Type_RawImage };
    virtual ImageType   GetImageType() const;
    virtual ImageFormat GetFormat() const;
    virtual ImageSize   GetSize() const;
    virtual void        GetRect() const;
    virtual unsigned    GetMipmapCount() const;
    typedef void (*CopyScanlineFunc)(UByte* pd, const UByte* ps, UPInt size, Palette* psrcColorMap, void* arg);
    static void CopyScanlineDefault(UByte* pd, const UByte* ps, UPInt size, Palette*, void*);
    virtual bool        Decode(ImageData* pdest, CopyScanlineFunc copyScanline = CopyScanlineDefault, void* arg = 0) const;
    virtual Image*      GetAsImage();
    virtual bool        IsDelegate() const;
};

class ImageUpdateSync;

class Image : public ImageBase
{
public:
    virtual Image*      CreateSubImage();
    virtual unsigned    GetUse() const;
    virtual void        SetMatrix();
    virtual void        GetMatrix();
    virtual void        SetMatrixInverse();
    virtual bool        GetMatrixInverse();
    virtual bool        Map(ImageData* pdata, unsigned levelIndex = 0, unsigned levelCount = 0);
    virtual bool        Unmap();
};

class RawImage : public Image
{
public:
    static RawImage* Create(ImageFormat format, unsigned mipLevels, const ImageSize& size,
                            unsigned use, MemoryHeap* pheap = 0, ImageUpdateSync* pupdateSync = 0);
    bool hasData() const;
    bool GetImageData(ImageData* pdata);
};

class ImageFileHandler
{
public:
    virtual ~ImageFileHandler() {}
    virtual int  GetFormat() const;
    virtual bool IsReader() const;
    virtual bool IsWriter() const;
};

class ImageFileWriter : public ImageFileHandler
{
protected:
    static bool writeImage(File* file, const ImageFileWriter* writer,
                           Image* image, const ImageWriteArgs* args);
public:
    virtual bool Write(File* file, const ImageData& imageData, const ImageWriteArgs* args = 0) const = 0;
};

bool ImageFileWriter::writeImage(File* file, const ImageFileWriter* writer,
                                 Image* image, const ImageWriteArgs* args)
{
    Ptr<RawImage> tempImage;
    ImageData     idata;
    bool          needUnmap = false;

    bool dataObtained = false;
    if (image->GetImageType() == Image::Type_RawImage)
    {
        RawImage* rawImage = (RawImage*)image->GetAsImage();
        if (rawImage->hasData())
        {
            rawImage->GetImageData(&idata);
            dataObtained = true;
        }
    }
    else if (image->GetUse() & ImageUse_MapSimThread)
    {
        if (!image->Map(&idata))
        {
            return false;
        }
        needUnmap = true;
        dataObtained = true;
    }

    if (!dataObtained)
    {
        tempImage = *RawImage::Create(image->GetFormat(), 1, image->GetSize(), 0);
        if (!tempImage)
        {
            return false;
        }

        tempImage->GetImageData(&idata);
        if (!image->Decode(&idata))
        {
            return false;
        }
    }

    bool success = writer->Write(file, idata, args);
    if (needUnmap)
        image->Unmap();
    return success;
}

}}
