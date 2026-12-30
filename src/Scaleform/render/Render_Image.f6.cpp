// Functions of Scaleform/render/Render_Image in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x14213ca30  Scaleform/render/Render_Image.cpp:1899
struct _RTL_CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall
EnterCriticalSection(_RTL_CRITICAL_SECTION *);
extern "C" __declspec(dllimport) void __stdcall
LeaveCriticalSection(_RTL_CRITICAL_SECTION *);

namespace Scaleform {
class MemoryHeap {
public:
  struct Methods {
    void *heapOperations[12];
    void (*Free)(MemoryHeap *, void *);
  } *methods;
  void Free(void *p) { methods->Free(this, p); }
};
extern MemoryHeap *Scaleform_Memory_pGlobalHeap;

class Lock {
public:
  _RTL_CRITICAL_SECTION *section() {
    return reinterpret_cast<_RTL_CRITICAL_SECTION *>(this);
  }
  struct Locker {
    Lock *pLock;
    Locker(Lock *lock) : pLock(lock) { EnterCriticalSection(pLock->section()); }
    ~Locker() { LeaveCriticalSection(pLock->section()); }
  };
};

template <class T> class Ptr {
  T *pObject;

public:
  Ptr() : pObject(0) {}
  ~Ptr() {
    if (pObject)
      pObject->Release();
  }
  void Pick(T *p) {
    if (pObject)
      pObject->Release();
    pObject = p;
  }
  T *operator->() const { return pObject; }
  operator T *() const { return pObject; }
};
namespace Render {
template <class T> class Matrix2x4;
struct ImageFillMode;
class Texture;
class ImageUpdateSync;
class Image;
class Palette {
public:
  volatile long RefCount;
  void Release() {
    if (!_InterlockedDecrement(&RefCount))
      Scaleform_Memory_pGlobalHeap->Free(this);
  }
};
enum ImageFormat {
  Image_None = 0,
  Image_YUV420 = 200,
  Image_YUVA420 = 201,
  Image_Convertible = 0x100000
};
enum ResizeImageType { Resize_None = 0 };
template <class T> class Size {
public:
  T Width, Height;
};
template <class T> class RectData {
public:
  T x1, y1, x2, y2;
};
template <class T> class Rect : public RectData<T> {
public:
  Rect() {
    x1 = 0;
    y1 = 0;
    x2 = 0;
    y2 = 0;
  }
};
struct ImagePlane {
  unsigned long Width, Height;
  size_t Pitch, DataSize;
  unsigned char *pData;
  ImagePlane() : Width(0), Height(0), Pitch(0), DataSize(0), pData(0) {}
  ImagePlane(const ImagePlane &p) { *this = p; }
  void GetMipLevel(ImageFormat, unsigned, ImagePlane *, unsigned) const;
  void operator=(const ImagePlane &p) {
    Width = p.Width;
    Height = p.Height;
    Pitch = p.Pitch;
    DataSize = p.DataSize;
    pData = p.pData;
  }
};
class ImageData {
public:
  ImageFormat Format;
  unsigned Use;
  unsigned char Flags, LevelCount;
  unsigned short RawPlaneCount;
  ImagePlane *pPlanes;
  Ptr<Palette> pPalette;
  ImagePlane Plane0;
  ImageData()
      : Format(Image_None), Use(0), Flags(0), LevelCount(0), RawPlaneCount(1),
        pPlanes(&Plane0) {}
  ~ImageData() {
    if (Flags & 2) {
      Flags &= ~2;
      Scaleform_Memory_pGlobalHeap->Free(pPlanes);
    }
    pPlanes = &Plane0;
  }
  ImageData &operator=(const ImageData &);
  static unsigned GetFormatPlaneCount(ImageFormat format) {
    switch (format & 0xfff) {
    case Image_None:
      return 0;
    case Image_YUV420:
      return 3;
    case Image_YUVA420:
      return 4;
    default:
      return 1;
    }
  }
  void GetPlane(unsigned index, ImagePlane *p) const {
    if (index < RawPlaneCount)
      *p = pPlanes[index];
    else {
      unsigned plane = index % RawPlaneCount;
      pPlanes[plane].GetMipLevel(Format, index / RawPlaneCount, p, plane);
    }
  }
  void GetPlane(unsigned level, unsigned index, ImagePlane *p) const {
    GetPlane(level * GetFormatPlaneCount(Format) + index, p);
  }
};
typedef void (*ScanlineCopy)(unsigned char *, const unsigned char *, size_t,
                             Palette *, void *);
class ImageBase {
public:
  enum ImageType { Type_RawImage = 2 };
  virtual ~ImageBase();
  virtual void AddRef();
  virtual void Release();
  virtual ImageType GetImageType() const;
  virtual ImageFormat GetFormat() const;
  virtual Size<unsigned long> GetSize() const;
  virtual Rect<unsigned long> GetRect() const;
  virtual unsigned GetMipmapCount() const;
  virtual bool Decode(ImageData *, ScanlineCopy, void *) const;
  virtual Image *GetAsImage();
  static void CopyScanlineDefault(unsigned char *, const unsigned char *,
                                  size_t, Palette *, void *);
  long RefCount;
};
class Image : public ImageBase {
  Texture *pTexture;
  ImageUpdateSync *pUpdateSync;
  void *pInverseMatrix;
};
class RawImage : public Image {
public:
  ImageData Data;
  static RawImage *Create(ImageFormat, unsigned, const Size<unsigned long> &,
                          unsigned = 0, MemoryHeap * = 0,
                          ImageUpdateSync * = 0);
};
struct TextureFormat {
  virtual ~TextureFormat();
  virtual ImageFormat GetImageFormat() const;
  virtual ScanlineCopy GetScanlineCopyFn() const;
};
class MappedTextureBase {
public:
  virtual ~MappedTextureBase();
  Texture *pTexture;
  unsigned StartMipLevel;
  int LevelCount;
  ImageData Data;
};
class TextureManager {
public:
  struct Methods {
    void *managerOperations[19];
    bool (*isScanlineCompatible)(TextureManager *, const TextureFormat *);
    MappedTextureBase *(*mapTexture)(TextureManager *, Texture *);
    void *mapTextureRange;
    void (*unmapTexture)(TextureManager *, Texture *, bool);
  } *methods;
  bool isScanlineCompatible(const TextureFormat *format) {
    return methods->isScanlineCompatible(this, format);
  }
  MappedTextureBase *mapTexture(Texture *tex) {
    return methods->mapTexture(this, tex);
  }
  void unmapTexture(Texture *tex, bool update) {
    methods->unmapTexture(this, tex, update);
  }
};
class TextureManagerLocks {
public:
  virtual ~TextureManagerLocks();
  long RefCount;
  TextureManager *pManager;
  Lock ImageLock;
};
ResizeImageType GetImageFormatRescaleType(ImageFormat);
void RescaleImageData(ImageData &, ImageData &, ResizeImageType);
void ConvertImageData(ImageData &, ImageData &, ScanlineCopy, void *);
void GenerateMipLevel(ImagePlane &, ImagePlane &, ImageFormat, unsigned);
void ConvertImagePlane(const ImagePlane &, const ImagePlane &, ImageFormat,
                       unsigned, ScanlineCopy, Palette *, void *);
class Texture {
public:
  struct UpdateDesc {
    ImagePlane SourcePlane;
    Rect<unsigned long> DestRect;
    unsigned PlaneIndex;
  };
  virtual ~Texture();
  virtual void AddRef();
  virtual void Release();
  virtual bool Initialize();
  virtual void ReleaseHWTextures(bool);
  virtual ImageFormat GetImageFormat() const;
  virtual Size<unsigned long> GetTextureSize(unsigned) const;
  virtual void GetUVGenMatrix(Matrix2x4<float> *);
  virtual void ApplyTexture(unsigned, const ImageFillMode &);
  virtual size_t GetBytes(int *) const;
  virtual void LoseManager();
  virtual void LoseTextureData();
  virtual void ImageLost();
  virtual bool Map(ImageData *, unsigned, unsigned);
  virtual bool Unmap();
  virtual void unresolved_vfunc_15();
  virtual void unresolved_vfunc_16();
  virtual void unresolved_vfunc_17();
  virtual bool Update();
  virtual bool Update(const UpdateDesc *, unsigned, unsigned);
  virtual void computeUpdateConvertRescaleFlags(bool, bool, ImageFormat,
                                                ResizeImageType *,
                                                ImageFormat *, bool *);
  virtual void uploadImage(ImageData *);
  long RefCount;
  Texture *pPrev, *pNext;
  TextureManagerLocks *pManagerLocks;
  ImageBase *pImage;
  Size<unsigned long> ImgSize;
  int State;
  unsigned char MipLevels, TextureCount;
  unsigned short Use;
  unsigned char TextureFlags;
  MappedTextureBase *pMap;
  const TextureFormat *pFormat;
  unsigned long textureID;
  TextureManager *GetTextureManager() const {
    return pManagerLocks ? pManagerLocks->pManager : 0;
  }
};

// src: PC_PDB_2019 0x14213ca30
bool Texture::Update() {
  ImageFormat format = GetImageFormat();
  TextureManager *manager = GetTextureManager();
  bool rescale = (TextureFlags & 1) != 0;
  bool mipmap = (TextureFlags & 2) != 0;
  bool convert = false;
  ImageData *source = 0, *dest = 0;
  ImageData imageData1, imageData2;
  Ptr<RawImage> image1, image2;
  unsigned levels = (Use & 2) ? 1 : MipLevels;
  ImageFormat rescaleBuffFromat = GetImageFormat();
  ResizeImageType rescaleType = Resize_None;
  computeUpdateConvertRescaleFlags(rescale, mipmap, format, &rescaleType,
                                   &rescaleBuffFromat, &convert);
  Lock::Locker locker(&pManagerLocks->ImageLock);
  if (!pImage || (TextureFlags & 4))
    return false;
  if (pImage->GetImageType() == ImageBase::Type_RawImage && rescale) {
    imageData1 = static_cast<RawImage *>(pImage->GetAsImage())->Data;
    source = &imageData1;
  } else {
    if (!rescale && !convert && manager->isScanlineCompatible(pFormat) &&
        manager->mapTexture(this))
      source = &pMap->Data;
    else {
      image1.Pick(RawImage::Create(rescaleBuffFromat, levels, ImgSize));
      if (!image1)
        return false;
      imageData1 = image1->Data;
      imageData1.Format = ImageFormat(format | Image_Convertible);
      source = &imageData1;
    }
    if (!pImage->Decode(source,
                        convert ? ImageBase::CopyScanlineDefault
                                : pFormat->GetScanlineCopyFn(),
                        0)) {
      if (source == &pMap->Data)
        manager->unmapTexture(this, false);
      return true;
    }
  }
  if (rescale) {
    if (!convert && manager->isScanlineCompatible(pFormat) &&
        manager->mapTexture(this))
      dest = &pMap->Data;
    else {
      image2.Pick(
          RawImage::Create(rescaleBuffFromat, levels, GetTextureSize(0)));
      if (!image2)
        return false;
      imageData2 = image2->Data;
      dest = &imageData2;
    }
    if (rescaleType == Resize_None)
      rescaleType = GetImageFormatRescaleType(format);
    RescaleImageData(*dest, *source, rescaleType);
    source = dest;
  }
  unsigned planeCount = ImageData::GetFormatPlaneCount(format);
  if (convert || !manager->isScanlineCompatible(pFormat)) {
    if (manager->isScanlineCompatible(pFormat)) {
      if (manager->mapTexture(this))
        dest = &pMap->Data;
      else if (!dest) {
        image2.Pick(
            RawImage::Create(rescaleBuffFromat, levels, GetTextureSize(0)));
        if (!image2)
          return false;
        imageData2 = image2->Data;
        dest = &imageData2;
      }
      ConvertImageData(*dest, *source, pFormat->GetScanlineCopyFn(), 0);
    } else {
      for (unsigned i = 0; i < planeCount; ++i) {
        ImagePlane splane;
        UpdateDesc desc;
        unsigned index = i;
        if (index < source->RawPlaneCount) {
          const ImagePlane srcPlane(source->pPlanes[index]);
          splane = srcPlane;
        } else {
          unsigned raw = index % source->RawPlaneCount;
          source->pPlanes[raw].GetMipLevel(
              source->Format, index / source->RawPlaneCount, &splane, raw);
        }
        desc.SourcePlane = splane;
        desc.DestRect.x1 = desc.DestRect.y1 = 0;
        desc.DestRect.x2 = splane.Width;
        desc.DestRect.y2 = splane.Height;
        desc.PlaneIndex = i;
        Update(&desc, 1, 0);
      }
    }
  }
  if (mipmap) {
    for (unsigned plane = 0; plane < planeCount; ++plane) {
      ImagePlane splane, tplane;
      source->GetPlane(0, plane, &splane);
      unsigned long width = splane.Width, height = splane.Height;
      for (unsigned level = 1; level < MipLevels; ++level) {
        pMap->Data.GetPlane(level, plane, &tplane);
        if (!convert) {
          GenerateMipLevel(tplane, splane, format, plane);
          splane = tplane;

        } else {
          ImagePlane dplane = splane;
          dplane.Width = (width >> 1) < 1 ? 1 : width >> 1;
          dplane.Height = (height >> 1) < 1 ? 1 : height >> 1;
          GenerateMipLevel(dplane, splane, format, plane);
          ConvertImagePlane(tplane, dplane, format, plane,
                            pFormat->GetScanlineCopyFn(), source->pPalette, 0);
          splane.Width = dplane.Width;
          splane.Height = dplane.Height;
        }
        width = splane.Width;
        height = splane.Height;
      }
    }
  }
  if (source == &pMap->Data)
    manager->unmapTexture(this, true);
  else
    uploadImage(source);
  return true;
}
} // namespace Render
} // namespace Scaleform
