// Functions of bsgraphics/win32/directxtex/DirectXTexWIC in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <wincodec.h>
#include <dxgiformat.h>
#include <objidl.h>
#include <algorithm>
#include <xmmintrin.h>
#include <new>
#include "shared/ScopedObject.h"

// @f4 0x141d3ce10  bsgraphics/win32/directxtex/DirectXTexWIC.cpp:590
namespace ns_DirectX_GetMetadataFromWICMemory {

namespace DirectX
{
    struct TexMetadata
    {
        size_t width;
        size_t height;
        size_t depth;
        size_t arraySize;
        size_t mipLevels;
        uint32_t miscFlags;
        uint32_t miscFlags2;
        DXGI_FORMAT format;
        int dimension;
    };

    IWICImagingFactory* _GetWIC();

    // _DecodeMetadata, a static helper of DirectXTexWIC.cpp
    HRESULT DirectX_DecodeMetadata(DWORD flags, IWICBitmapDecoder* decoder, IWICBitmapFrameDecode* frame,
                          TexMetadata& metadata, DXGI_FORMAT* convertedFormat);

    //-------------------------------------------------------------------------------------
    // Obtain metadata from WIC-supported file in memory
    //-------------------------------------------------------------------------------------
    // src: PC_PDB_2019 0x141d3ce10
    HRESULT GetMetadataFromWICMemory(LPCVOID pSource, size_t size, DWORD flags, TexMetadata& metadata)
    {
        if (!pSource || size == 0)
            return E_INVALIDARG;

#ifdef _M_X64
        if (size > 0xFFFFFFFF)
            return HRESULT_FROM_WIN32(ERROR_FILE_TOO_LARGE);
#endif

        IWICImagingFactory* pWIC = _GetWIC();
        if (!pWIC)
            return E_NOINTERFACE;

        // Create input stream for memory
        ScopedObject<IWICStream> stream;
        HRESULT hr = pWIC->CreateStream(&stream);
        if (FAILED(hr))
            return hr;

        hr = stream->InitializeFromMemory(reinterpret_cast<BYTE*>(const_cast<void*>(pSource)), static_cast<UINT>(size));
        if (FAILED(hr))
            return hr;

        // Initialize WIC
        ScopedObject<IWICBitmapDecoder> decoder;
        hr = pWIC->CreateDecoderFromStream(stream.Get(), 0, WICDecodeMetadataCacheOnDemand, &decoder);
        if (FAILED(hr))
            return hr;

        ScopedObject<IWICBitmapFrameDecode> frame;
        hr = decoder->GetFrame(0, &frame);
        if (FAILED(hr))
            return hr;

        // Get metadata
        hr = DirectX_DecodeMetadata(flags, decoder.Get(), frame.Get(), metadata, 0);
        if (FAILED(hr))
            return hr;

        return S_OK;
    }
}
}   // namespace ns_DirectX_GetMetadataFromWICMemory

// @f4 0x141d3cfa0  bsgraphics/win32/directxtex/DirectXTexWIC.cpp:638
namespace ns_DirectX_GetMetadataFromWICFile {
// src: PC_PDB_2019 0x141d3cfa0 (DirectX::GetMetadataFromWICFile, DirectXTex/DirectXTexWIC.cpp), the public
// DirectXTex routine: open the file with a WIC decoder, take its first frame and read the image metadata.

// src: Windows SDK (GUID)
struct _GUID
{
    unsigned long Data1;
    unsigned short Data2;
    unsigned short Data3;
    unsigned char Data4[8];
};

// src: Windows SDK (IUnknown, reduced)
struct IUnknown
{
    virtual long __stdcall QueryInterface(const _GUID& riid, void** ppvObject) = 0;
    virtual unsigned long __stdcall AddRef() = 0;
    virtual unsigned long __stdcall Release() = 0;
};

struct IWICBitmapFrameDecode : public IUnknown
{
};

// src: Windows SDK (IWICBitmapDecoder, up to GetFrame)
struct IWICBitmapDecoder : public IUnknown
{
    virtual long __stdcall QueryCapability() = 0;
    virtual long __stdcall Initialize() = 0;
    virtual long __stdcall GetContainerFormat() = 0;
    virtual long __stdcall GetDecoderInfo() = 0;
    virtual long __stdcall CopyPalette() = 0;
    virtual long __stdcall GetMetadataQueryReader() = 0;
    virtual long __stdcall GetPreview() = 0;
    virtual long __stdcall GetColorContexts() = 0;
    virtual long __stdcall GetThumbnail() = 0;
    virtual long __stdcall GetFrameCount() = 0;
    virtual long __stdcall GetFrame(unsigned int index, IWICBitmapFrameDecode** ppIBitmapFrame) = 0;
};

// src: Windows SDK (IWICImagingFactory, first method)
struct IWICImagingFactory : public IUnknown
{
    virtual long __stdcall CreateDecoderFromFilename(const wchar_t* wzFilename, const _GUID* pguidVendor,
        unsigned long dwDesiredAccess, int metadataOptions, IWICBitmapDecoder** ppIDecoder) = 0;
};

enum DXGI_FORMAT
{
    DXGI_FORMAT_UNKNOWN = 0
};

namespace DirectX
{
    enum TEX_DIMENSION
    {
        TEX_DIMENSION_TEXTURE1D = 2,
        TEX_DIMENSION_TEXTURE2D = 3,
        TEX_DIMENSION_TEXTURE3D = 4
    };

    struct TexMetadata
    {
        size_t width;
        size_t height;
        size_t depth;
        size_t arraySize;
        size_t mipLevels;
        unsigned int miscFlags;
        DXGI_FORMAT format;
        TEX_DIMENSION dimension;
    };

    // src: DirectXTex (ScopedObject: releases the COM object it holds)
    template <class T>
    class ScopedObject
    {
    public:
        explicit ScopedObject(T* p = 0) : _pointer(p) {}
        ~ScopedObject()
        {
            if (_pointer)
            {
                _pointer->Release();
                _pointer = 0;
            }
        }

        T* Get() const { return _pointer; }
        T** operator&() { return &_pointer; }
        T* operator->() { return _pointer; }

    private:
        T* _pointer;
    };

    IWICImagingFactory* _GetWIC();

    long GetMetadataFromWICFile(const wchar_t* szFile, unsigned long flags, TexMetadata& metadata);
}

// DirectX::_DecodeMetadata (file-local in DirectXTexWIC.cpp)
long DirectX_DecodeMetadata(unsigned long flags, IWICBitmapDecoder* decoder, IWICBitmapFrameDecode* frame,
    DirectX::TexMetadata& metadata, _GUID* pConvert);

namespace DirectX
{
    // src: PC_PDB_2019 0x141d3cfa0
    long GetMetadataFromWICFile(const wchar_t* szFile, unsigned long flags, TexMetadata& metadata)
    {
        if (!szFile)
            return 0x80070057;  // E_INVALIDARG

        IWICImagingFactory* pWIC = _GetWIC();
        if (!pWIC)
            return 0x80004002;  // E_NOINTERFACE

        // Initialize WIC
        ScopedObject<IWICBitmapDecoder> decoder;
        long hr = pWIC->CreateDecoderFromFilename(szFile, 0, 0x80000000 /* GENERIC_READ */, 0 /* WICDecodeMetadataCacheOnDemand */, &decoder);
        if (hr < 0)
            return hr;

        ScopedObject<IWICBitmapFrameDecode> frame;
        hr = decoder->GetFrame(0, &frame);
        if (hr < 0)
            return hr;

        // Get metadata
        hr = DirectX_DecodeMetadata(flags, decoder.Get(), frame.Get(), metadata, 0);
        if (hr < 0)
            return hr;

        return 0;
    }
}
}   // namespace ns_DirectX_GetMetadataFromWICFile

// @f4 0x141d3d090  bsgraphics/win32/directxtex/DirectXTexWIC.cpp:670
namespace ns_DirectX_LoadFromWICMemory {
// src: PC_PDB_2019 0x141d3d090 DirectX::LoadFromWICMemory (BSGraphics/Win32/DirectXTex/DirectXTexWIC.cpp)

struct _GUID { uint32_t Data1; uint16_t Data2; uint16_t Data3; uint8_t Data4[8]; };
typedef _GUID GUID;
enum DXGI_FORMAT { DXGI_FORMAT_UNKNOWN = 0 };

struct IUnknown {  // src: reasoned
  virtual long QueryInterface(const GUID& riid, void** ppv) = 0;
  virtual unsigned long AddRef() = 0;
  virtual unsigned long Release() = 0;
};
struct IWICBitmapFrameDecode : public IUnknown {};
struct IWICStream : public IUnknown {
  virtual long Read() = 0;
  virtual long Write() = 0;
  virtual long Seek() = 0;
  virtual long SetSize() = 0;
  virtual long CopyTo() = 0;
  virtual long Commit() = 0;
  virtual long Revert() = 0;
  virtual long LockRegion() = 0;
  virtual long UnlockRegion() = 0;
  virtual long Stat() = 0;
  virtual long Clone() = 0;
  virtual long InitializeFromIStream() = 0;
  virtual long InitializeFromFilename() = 0;
  virtual long InitializeFromMemory(uint8_t* buffer, unsigned int size) = 0;
};
struct IWICBitmapDecoder : public IUnknown {
  virtual long QueryCapability() = 0;
  virtual long Initialize() = 0;
  virtual long GetContainerFormat() = 0;
  virtual long GetDecoderInfo() = 0;
  virtual long CopyPalette() = 0;
  virtual long GetMetadataQueryReader() = 0;
  virtual long GetPreview() = 0;
  virtual long GetColorContexts() = 0;
  virtual long GetThumbnail() = 0;
  virtual long GetFrameCount() = 0;
  virtual long GetFrame(unsigned int index, IWICBitmapFrameDecode** frame) = 0;
};
struct IWICImagingFactory : public IUnknown {
  virtual long CreateDecoderFromFilename() = 0;
  virtual long CreateDecoderFromStream(IWICStream* stream, const GUID* vendor, int options,
                                       IWICBitmapDecoder** decoder) = 0;
  virtual long CreateDecoderFromFileHandle() = 0;
  virtual long CreateComponentInfo() = 0;
  virtual long CreateDecoder() = 0;
  virtual long CreateEncoder() = 0;
  virtual long CreatePalette() = 0;
  virtual long CreateFormatConverter() = 0;
  virtual long CreateBitmapScaler() = 0;
  virtual long CreateBitmapClipper() = 0;
  virtual long CreateBitmapFlipRotator() = 0;
  virtual long CreateStream(IWICStream** stream) = 0;
};

namespace DirectX {
enum TEX_DIMENSION { TEX_DIMENSION_TEXTURE2D = 3 };
struct TexMetadata {
  size_t width;
  size_t height;
  size_t depth;
  size_t arraySize;
  size_t mipLevels;
  uint32_t miscFlags;
  DXGI_FORMAT format;
  TEX_DIMENSION dimension;
};

class ScratchImage {
public:
  void Release();
private:
  size_t _nimages;
  size_t _size;
  TexMetadata _metadata;
  void* _image;
  uint8_t* _memory;
};

IWICImagingFactory* _GetWIC();
}

// _DecodeMetadata / _DecodeSingleFrame / _DecodeMultiframe (file-static)
long DirectX_DecodeMetadata(unsigned long flags, IWICBitmapDecoder* decoder, IWICBitmapFrameDecode* frame,
                   DirectX::TexMetadata& metadata, GUID& convertGUID);
long DirectX_DecodeSingleFrame(unsigned long flags, const DirectX::TexMetadata& metadata, const GUID& convertGUID,
                   IWICBitmapFrameDecode* frame, DirectX::ScratchImage& image);
long DirectX_DecodeMultiframe(unsigned long flags, const DirectX::TexMetadata& metadata, IWICBitmapDecoder* decoder,
                   DirectX::ScratchImage& image);


long DirectX_LoadFromWICMemory(const void* pSource, size_t size, unsigned long flags, DirectX::TexMetadata* metadata,
                   DirectX::ScratchImage& image)
{
  if (!pSource || size == 0) return (long)0x80070057;
  if (size > 0xFFFFFFFF) return (long)0x800700DF;

  IWICImagingFactory* pWIC = DirectX::_GetWIC();
  if (!pWIC) return (long)0x80004002;

  image.Release();

  ScopedObject<IWICStream> stream;
  long hr = pWIC->CreateStream(&stream);
  if (hr < 0) return hr;

  hr = stream->InitializeFromMemory((uint8_t*)pSource, (unsigned int)size);
  if (hr < 0) return hr;

  ScopedObject<IWICBitmapDecoder> decoder;
  hr = pWIC->CreateDecoderFromStream(stream.Get(), 0, 0, &decoder);
  if (hr < 0) return hr;

  ScopedObject<IWICBitmapFrameDecode> frame;
  hr = decoder->GetFrame(0, &frame);
  if (hr < 0) return hr;

  DirectX::TexMetadata mdata;
  GUID convertGUID = {0};
  hr = DirectX_DecodeMetadata(flags, decoder.Get(), frame.Get(), mdata, convertGUID);
  if (hr < 0) return hr;

  size_t arraySize = mdata.arraySize;
  if (arraySize > 1 && (flags & 0x10))
    hr = DirectX_DecodeMultiframe(flags, mdata, decoder.Get(), image);
  else
    hr = DirectX_DecodeSingleFrame(flags, mdata, convertGUID, frame.Get(), image);

  if (hr < 0) {
    image.Release();
    return hr;
  }

  if (metadata) {
    // the decode helpers never change mdata, so the array size read above is reused // src: reasoned
    metadata->width = mdata.width;
    metadata->height = mdata.height;
    metadata->depth = mdata.depth;
    metadata->arraySize = arraySize;
    metadata->mipLevels = mdata.mipLevels;
    *(uint64_t*)&metadata->miscFlags = *(const uint64_t*)&mdata.miscFlags;
    *(uint64_t*)&metadata->dimension = *(const uint64_t*)&mdata.dimension;
  }

  return 0;
}
}   // namespace ns_DirectX_LoadFromWICMemory

// @f4 0x141d3d2c0  bsgraphics/win32/directxtex/DirectXTexWIC.cpp:739
namespace ns_DirectX_LoadFromWICFile {
// src: PC_PDB_2019 0x141d3d2c0 DirectX::LoadFromWICFile (BSGraphics/Win32/DirectXTex/DirectXTexWIC.cpp)

struct _GUID { uint32_t Data1; uint16_t Data2; uint16_t Data3; uint8_t Data4[8]; };
typedef _GUID GUID;
enum DXGI_FORMAT { DXGI_FORMAT_UNKNOWN = 0 };

struct IUnknown {  // src: reasoned
  virtual long QueryInterface(const GUID& riid, void** ppv) = 0;
  virtual unsigned long AddRef() = 0;
  virtual unsigned long Release() = 0;
};
struct IWICBitmapFrameDecode : public IUnknown {};
struct IWICStream : public IUnknown {
  virtual long Read() = 0;
  virtual long Write() = 0;
  virtual long Seek() = 0;
  virtual long SetSize() = 0;
  virtual long CopyTo() = 0;
  virtual long Commit() = 0;
  virtual long Revert() = 0;
  virtual long LockRegion() = 0;
  virtual long UnlockRegion() = 0;
  virtual long Stat() = 0;
  virtual long Clone() = 0;
  virtual long InitializeFromIStream() = 0;
  virtual long InitializeFromFilename() = 0;
  virtual long InitializeFromMemory(uint8_t* buffer, unsigned int size) = 0;
};
struct IWICBitmapDecoder : public IUnknown {
  virtual long QueryCapability() = 0;
  virtual long Initialize() = 0;
  virtual long GetContainerFormat() = 0;
  virtual long GetDecoderInfo() = 0;
  virtual long CopyPalette() = 0;
  virtual long GetMetadataQueryReader() = 0;
  virtual long GetPreview() = 0;
  virtual long GetColorContexts() = 0;
  virtual long GetThumbnail() = 0;
  virtual long GetFrameCount() = 0;
  virtual long GetFrame(unsigned int index, IWICBitmapFrameDecode** frame) = 0;
};
struct IWICImagingFactory : public IUnknown {
  virtual long CreateDecoderFromFilename(const wchar_t* filename, const GUID* vendor, unsigned long access,
                                         int options, IWICBitmapDecoder** decoder) = 0;
  virtual long CreateDecoderFromStream(IWICStream* stream, const GUID* vendor, int options,
                                       IWICBitmapDecoder** decoder) = 0;
  virtual long CreateDecoderFromFileHandle() = 0;
  virtual long CreateComponentInfo() = 0;
  virtual long CreateDecoder() = 0;
  virtual long CreateEncoder() = 0;
  virtual long CreatePalette() = 0;
  virtual long CreateFormatConverter() = 0;
  virtual long CreateBitmapScaler() = 0;
  virtual long CreateBitmapClipper() = 0;
  virtual long CreateBitmapFlipRotator() = 0;
  virtual long CreateStream(IWICStream** stream) = 0;
};

namespace DirectX {
enum TEX_DIMENSION { TEX_DIMENSION_TEXTURE2D = 3 };
struct TexMetadata {
  size_t width;
  size_t height;
  size_t depth;
  size_t arraySize;
  size_t mipLevels;
  uint32_t miscFlags;
  DXGI_FORMAT format;
  TEX_DIMENSION dimension;
};

class ScratchImage {
public:
  void Release();
private:
  size_t _nimages;
  size_t _size;
  TexMetadata _metadata;
  void* _image;
  uint8_t* _memory;
};

IWICImagingFactory* _GetWIC();
}

// _DecodeMetadata / _DecodeSingleFrame / _DecodeMultiframe (file-static)
long DirectX_DecodeMetadata(unsigned long flags, IWICBitmapDecoder* decoder, IWICBitmapFrameDecode* frame,
                   DirectX::TexMetadata& metadata, GUID& convertGUID);
long DirectX_DecodeSingleFrame(unsigned long flags, const DirectX::TexMetadata& metadata, const GUID& convertGUID,
                   IWICBitmapFrameDecode* frame, DirectX::ScratchImage& image);
long DirectX_DecodeMultiframe(unsigned long flags, const DirectX::TexMetadata& metadata, IWICBitmapDecoder* decoder,
                   DirectX::ScratchImage& image);


long DirectX_LoadFromWICFile(const wchar_t* szFile, unsigned long flags, DirectX::TexMetadata* metadata,
                   DirectX::ScratchImage& image)
{
  if (!szFile) return (long)0x80070057;

  IWICImagingFactory* pWIC = DirectX::_GetWIC();
  if (!pWIC) return (long)0x80004002;

  image.Release();

  ScopedObject<IWICBitmapDecoder> decoder;
  long hr = pWIC->CreateDecoderFromFilename(szFile, 0, 0x80000000, 0, &decoder);
  if (hr < 0) return hr;

  ScopedObject<IWICBitmapFrameDecode> frame;
  hr = decoder->GetFrame(0, &frame);
  if (hr < 0) return hr;

  DirectX::TexMetadata mdata;
  GUID convertGUID = {0};
  hr = DirectX_DecodeMetadata(flags, decoder.Get(), frame.Get(), mdata, convertGUID);
  if (hr < 0) return hr;

  size_t arraySize = mdata.arraySize;
  if (arraySize > 1 && (flags & 0x10))
    hr = DirectX_DecodeMultiframe(flags, mdata, decoder.Get(), image);
  else
    hr = DirectX_DecodeSingleFrame(flags, mdata, convertGUID, frame.Get(), image);

  if (hr < 0) {
    image.Release();
    return hr;
  }

  if (metadata) {
    // the decode helpers never change mdata, so the array size read above is reused // src: reasoned
    metadata->width = mdata.width;
    metadata->height = mdata.height;
    metadata->depth = mdata.depth;
    metadata->arraySize = arraySize;
    metadata->mipLevels = mdata.mipLevels;
    *(uint64_t*)&metadata->miscFlags = *(const uint64_t*)&mdata.miscFlags;
    *(uint64_t*)&metadata->dimension = *(const uint64_t*)&mdata.dimension;
  }

  return 0;
}
}   // namespace ns_DirectX_LoadFromWICFile

// @f4 0x141d3d470  bsgraphics/win32/directxtex/DirectXTexWIC.cpp:793
namespace ns_DirectX_SaveToWICMemory_DirectXTexWIC {

namespace DirectX
{
    struct Image
    {
        size_t width;
        size_t height;
        DXGI_FORMAT format;
        size_t rowPitch;
        size_t slicePitch;
        uint8_t* pixels;
    };

    class Blob
    {
    public:
        HRESULT Initialize(size_t size);
        void Release();

        void* GetBufferPointer() const { return _buffer; }
        size_t GetBufferSize() const { return _size; }

    private:
        void* _buffer;
        size_t _size;
    };

    // _EncodeSingleFrame, a static helper of DirectXTexWIC.cpp
    HRESULT DirectX_EncodeSingleFrame(const Image& image, DWORD flags, REFGUID containerFormat, IStream* stream);

    //-------------------------------------------------------------------------------------
    // Save a WIC-supported file to memory
    //-------------------------------------------------------------------------------------
    // src: PC_PDB_2019 0x141d3d470
    HRESULT SaveToWICMemory(const Image& image, DWORD flags, REFGUID guidContainerFormat, Blob& blob)
    {
        if (!image.pixels)
            return E_POINTER;

        blob.Release();

        ScopedObject<IStream> stream;
        HRESULT hr = CreateStreamOnHGlobal(0, TRUE, &stream);
        if (FAILED(hr))
            return hr;

        hr = DirectX_EncodeSingleFrame(image, flags, guidContainerFormat, stream.Get());
        if (FAILED(hr))
            return hr;

        // Copy stream data into blob
        STATSTG stat;
        hr = stream->Stat(&stat, STATFLAG_NONAME);
        if (FAILED(hr))
            return hr;

        if (stat.cbSize.HighPart > 0)
            return HRESULT_FROM_WIN32(ERROR_FILE_TOO_LARGE);

        hr = blob.Initialize(stat.cbSize.LowPart);
        if (FAILED(hr))
            return hr;

        LARGE_INTEGER li = { 0 };
        hr = stream->Seek(li, STREAM_SEEK_SET, 0);
        if (FAILED(hr))
            return hr;

        DWORD bytesRead;
        hr = stream->Read(blob.GetBufferPointer(), static_cast<ULONG>(blob.GetBufferSize()), &bytesRead);
        if (FAILED(hr))
            return hr;

        if (bytesRead != blob.GetBufferSize())
            return E_FAIL;

        return S_OK;
    }
}
}   // namespace ns_DirectX_SaveToWICMemory_DirectXTexWIC

// @f4 0x141d3d5b0  bsgraphics/win32/directxtex/DirectXTexWIC.cpp:838
namespace ns_DirectX_SaveToWICMemory_uint64 {
struct _GUID {
    uint32_t Data1;
    uint16_t Data2;
    uint16_t Data3;
    unsigned char Data4[8];
};

union _LARGE_INTEGER {
    struct {
        unsigned long LowPart;
        long HighPart;
    } u;
    __int64 QuadPart;
};

union _ULARGE_INTEGER {
    struct {
        unsigned long LowPart;
        unsigned long HighPart;
    } u;
    unsigned __int64 QuadPart;
};

struct _FILETIME {
    unsigned long dwLowDateTime;
    unsigned long dwHighDateTime;
};

struct tagSTATSTG {
    wchar_t* pwcsName;
    unsigned long type;
    _ULARGE_INTEGER cbSize;
    _FILETIME mtime;
    _FILETIME ctime;
    _FILETIME atime;
    unsigned long grfMode;
    unsigned long grfLocksSupported;
    _GUID clsid;
    unsigned long grfStateBits;
    unsigned long reserved;
};

struct IUnknown {
    virtual long __stdcall QueryInterface(const _GUID& riid, void** ppvObject) = 0;
    virtual unsigned long __stdcall AddRef() = 0;
    virtual unsigned long __stdcall Release() = 0;
};

struct ISequentialStream : public IUnknown {
    virtual long __stdcall Read(void* pv, unsigned long cb, unsigned long* pcbRead) = 0;
    virtual long __stdcall Write(const void* pv, unsigned long cb, unsigned long* pcbWritten) = 0;
};

struct IStream : public ISequentialStream {
    virtual long __stdcall Seek(_LARGE_INTEGER dlibMove, unsigned long dwOrigin, _ULARGE_INTEGER* plibNewPosition) = 0;
    virtual long __stdcall SetSize(_ULARGE_INTEGER libNewSize) = 0;
    virtual long __stdcall CopyTo(IStream* pstm, _ULARGE_INTEGER cb, _ULARGE_INTEGER* pcbRead, _ULARGE_INTEGER* pcbWritten) = 0;
    virtual long __stdcall Commit(unsigned long grfCommitFlags) = 0;
    virtual long __stdcall Revert() = 0;
    virtual long __stdcall LockRegion(_ULARGE_INTEGER libOffset, _ULARGE_INTEGER cb, unsigned long dwLockType) = 0;
    virtual long __stdcall UnlockRegion(_ULARGE_INTEGER libOffset, _ULARGE_INTEGER cb, unsigned long dwLockType) = 0;
    virtual long __stdcall Stat(tagSTATSTG* pstatstg, unsigned long grfStatFlag) = 0;
    virtual long __stdcall Clone(IStream** ppstm) = 0;
};

extern "C" __declspec(dllimport) long __stdcall CreateStreamOnHGlobal(void* hGlobal, int fDeleteOnRelease, IStream** ppstm);

namespace DirectX {

enum DXGI_FORMAT { DXGI_FORMAT_UNKNOWN = 0 };

struct Image {
    uint64_t width;
    uint64_t height;
    DXGI_FORMAT format;
    uint64_t rowPitch;
    uint64_t slicePitch;
    unsigned char* pixels;
};

class Blob {
public:
    long Initialize(uint64_t size);
    void Release();
    void* GetBufferPointer() const { return _buffer; }
    uint64_t GetBufferSize() const { return _size; }

    void* _buffer;
    uint64_t _size;
};

// Releases the held COM interface when it goes out of scope.
template<class T> class ScopedObject {
public:
    ScopedObject() : _pointer(nullptr) {}
    ~ScopedObject() { if (_pointer) _pointer->Release(); }
    T* operator->() const { return _pointer; }
    T** operator&() { return &_pointer; }
    T* Get() const { return _pointer; }

    T* _pointer;
};

long DirectX_EncodeSingleFrame(const Image& image, unsigned long flags, const _GUID& guidContainerFormat, IStream* stream); // DirectX::_EncodeSingleFrame
long DirectX_EncodeMultiframe(const Image* images, uint64_t nimages, unsigned long flags, const _GUID& guidContainerFormat, IStream* stream); // DirectX::_EncodeMultiframe

// src: PC_PDB_2019 0x141d3d5b0
long SaveToWICMemory(const Image* images, uint64_t nimages, unsigned long flags, const _GUID& guidContainerFormat, Blob& blob)
{
    if (!images || nimages == 0)
        return 0x80070057L; // E_INVALIDARG

    blob.Release();

    ScopedObject<IStream> stream;
    long hr = CreateStreamOnHGlobal(0, 1, &stream);
    if (hr < 0)
        return hr;

    if (nimages > 1)
        hr = DirectX_EncodeMultiframe(images, nimages, flags, guidContainerFormat, stream.Get());
    else
        hr = DirectX_EncodeSingleFrame(images[0], flags, guidContainerFormat, stream.Get());

    if (hr < 0)
        return hr;

    // Copy stream data into blob
    tagSTATSTG stat;
    hr = stream->Stat(&stat, 1); // STATFLAG_NONAME
    if (hr < 0)
        return hr;

    if (stat.cbSize.u.HighPart > 0)
        return 0x800700DFL; // HRESULT_FROM_WIN32(ERROR_FILE_TOO_LARGE)

    hr = blob.Initialize(stat.cbSize.u.LowPart);
    if (hr < 0)
        return hr;

    _LARGE_INTEGER li = { 0 };
    hr = stream->Seek(li, 0, 0); // STREAM_SEEK_SET
    if (hr < 0)
        return hr;

    unsigned long bytesRead;
    hr = stream->Read(blob.GetBufferPointer(), static_cast<unsigned long>(blob.GetBufferSize()), &bytesRead);
    if (hr < 0)
        return hr;

    if (bytesRead != blob.GetBufferSize())
        return 0x80004005L; // E_FAIL

    return 0;
}

}
}   // namespace ns_DirectX_SaveToWICMemory_uint64

// @f4 0x141d3d720  bsgraphics/win32/directxtex/DirectXTexWIC.cpp:891
namespace ns_DirectX_SaveToWICFile_DirectXTexWIC {
// src: Windows SDK (GUID)
struct _GUID
{
    unsigned long Data1;
    unsigned short Data2;
    unsigned short Data3;
    unsigned char Data4[8];
};

// src: Windows SDK (IUnknown, reduced)
struct IUnknown
{
    virtual long __stdcall QueryInterface(const _GUID& riid, void** ppvObject) = 0;
    virtual unsigned long __stdcall AddRef() = 0;
    virtual unsigned long __stdcall Release() = 0;
};

// src: Windows SDK (IWICStream: IStream methods first, then the WIC ones)
struct IWICStream : public IUnknown
{
    virtual long __stdcall Read() = 0;
    virtual long __stdcall Write() = 0;
    virtual long __stdcall Seek() = 0;
    virtual long __stdcall SetSize() = 0;
    virtual long __stdcall CopyTo() = 0;
    virtual long __stdcall Commit() = 0;
    virtual long __stdcall Revert() = 0;
    virtual long __stdcall LockRegion() = 0;
    virtual long __stdcall UnlockRegion() = 0;
    virtual long __stdcall Stat() = 0;
    virtual long __stdcall Clone() = 0;
    virtual long __stdcall InitializeFromIStream() = 0;
    virtual long __stdcall InitializeFromFilename(const wchar_t* wzFileName, unsigned long dwDesiredAccess) = 0;
};

// src: Windows SDK (IWICImagingFactory, up to CreateStream)
struct IWICImagingFactory : public IUnknown
{
    virtual long __stdcall CreateDecoderFromFilename() = 0;
    virtual long __stdcall CreateDecoderFromStream() = 0;
    virtual long __stdcall CreateDecoderFromFileHandle() = 0;
    virtual long __stdcall CreateComponentInfo() = 0;
    virtual long __stdcall CreateDecoder() = 0;
    virtual long __stdcall CreateEncoder() = 0;
    virtual long __stdcall CreatePalette() = 0;
    virtual long __stdcall CreateFormatConverter() = 0;
    virtual long __stdcall CreateBitmapScaler() = 0;
    virtual long __stdcall CreateBitmapClipper() = 0;
    virtual long __stdcall CreateBitmapFlipRotator() = 0;
    virtual long __stdcall CreateStream(IWICStream** ppIWICStream) = 0;
};

enum DXGI_FORMAT
{
    DXGI_FORMAT_UNKNOWN = 0
};

namespace DirectX
{
    // src: DirectXTex (Image)
    struct Image
    {
        size_t width;
        size_t height;
        DXGI_FORMAT format;
        size_t rowPitch;
        size_t slicePitch;
        unsigned char* pixels;
    };

    IWICImagingFactory* _GetWIC();

    // src: DirectXTex (ScopedObject)
    template <class T>
    class ScopedObject
    {
    public:
        explicit ScopedObject(T* p = 0) : _pointer(p) {}
        ~ScopedObject()
        {
            if (_pointer)
            {
                _pointer->Release();
                _pointer = 0;
            }
        }

        T* Get() const { return _pointer; }
        T** operator&() { return &_pointer; }
        T* operator->() { return _pointer; }

    private:
        T* _pointer;
    };

    long SaveToWICFile(const Image& image, unsigned long flags, const _GUID& guidContainerFormat, const wchar_t* szFile);
}

// DirectXTexWIC.cpp's file-local _EncodeSingleFrame (src: DirectXTex)
long DirectX_EncodeSingleFrame(const DirectX::Image& image, unsigned long flags, const _GUID& guidContainerFormat, IWICStream* stream);

// src: PC_PDB_2019 0x141d3d720 (DirectXTex)
long DirectX::SaveToWICFile(const Image& image, unsigned long flags, const _GUID& guidContainerFormat, const wchar_t* szFile)
{
    if (!szFile)
        return 0x80070057;  // E_INVALIDARG

    if (!image.pixels)
        return 0x80004003;  // E_POINTER

    IWICImagingFactory* pWIC = _GetWIC();
    if (!pWIC)
        return 0x80004002;  // E_NOINTERFACE

    ScopedObject<IWICStream> stream;
    long hr = pWIC->CreateStream(&stream);
    if (hr < 0)
        return hr;

    hr = stream->InitializeFromFilename(szFile, 0x40000000);  // GENERIC_WRITE
    if (hr < 0)
        return hr;

    hr = DirectX_EncodeSingleFrame(image, flags, guidContainerFormat, stream.Get());
    if (hr < 0)
        return hr;

    return 0;
}
}   // namespace ns_DirectX_SaveToWICFile_DirectXTexWIC

// @f4 0x141d3d7f0  bsgraphics/win32/directxtex/DirectXTexWIC.cpp:919
namespace ns_DirectX_SaveToWICFile_uint64 {
struct _GUID {
    unsigned long Data1;
    unsigned short Data2;
    unsigned short Data3;
    unsigned char Data4[8];
};

struct IWICStream {
    virtual long QueryInterface(const _GUID&, void**) = 0;
    virtual unsigned long AddRef() = 0;
    virtual unsigned long Release() = 0;
    virtual long Read(void*, unsigned long, unsigned long*) = 0;
    virtual long Write(const void*, unsigned long, unsigned long*) = 0;
    virtual long Seek(long long, unsigned long, unsigned long long*) = 0;
    virtual long SetSize(unsigned long long) = 0;
    virtual long CopyTo(IWICStream*, unsigned long long, unsigned long long*, unsigned long long*) = 0;
    virtual long Commit(unsigned long) = 0;
    virtual long Revert() = 0;
    virtual long LockRegion(unsigned long long, unsigned long long, unsigned long) = 0;
    virtual long UnlockRegion(unsigned long long, unsigned long long, unsigned long) = 0;
    virtual long Stat(void*, unsigned long) = 0;
    virtual long Clone(IWICStream**) = 0;
    virtual long InitializeFromIStream(IWICStream*) = 0;
    virtual long InitializeFromFilename(const wchar_t*, unsigned long) = 0;
};

struct IWICImagingFactory {
    virtual long QueryInterface(const _GUID&, void**) = 0;
    virtual unsigned long AddRef() = 0;
    virtual unsigned long Release() = 0;
    virtual long CreateDecoderFromFilename(const wchar_t*, const _GUID*, unsigned long, unsigned long, void**) = 0;
    virtual long CreateDecoderFromStream(void*, const _GUID*, unsigned long, void**) = 0;
    virtual long CreateDecoderFromFileHandle(unsigned long long, const _GUID*, unsigned long, void**) = 0;
    virtual long CreateComponentInfo(const _GUID&, void**) = 0;
    virtual long CreateDecoder(const _GUID&, void**) = 0;
    virtual long CreateEncoder(const _GUID&, void**) = 0;
    virtual long CreatePalette(void**) = 0;
    virtual long CreateFormatConverter(void**) = 0;
    virtual long CreateBitmapScaler(void**) = 0;
    virtual long CreateBitmapClipper(void**) = 0;
    virtual long CreateBitmapFlipRotator(void**) = 0;
    virtual long CreateStream(IWICStream**) = 0;
};

namespace DirectX {
struct Image {
    unsigned __int64 width;
    unsigned __int64 height;
    unsigned int format;
    unsigned __int64 rowPitch;
    unsigned __int64 slicePitch;
    unsigned char* pixels;
};

IWICImagingFactory* _GetWIC();
}

long DirectX_EncodeSingleFrame(const DirectX::Image*, unsigned long, const _GUID&, IWICStream*);
long DirectX_EncodeMultiframe(const DirectX::Image*, unsigned __int64, unsigned long, const _GUID&, IWICStream*);

template <class T>
class ComPtr {
public:
    ComPtr() : ptr(0) {}
    ~ComPtr() { if (ptr) ptr->Release(); }
    T** operator&() { return &ptr; }
    T* Get() const { return ptr; }
private:
    T* ptr;
};

namespace DirectX {

// src: PC_PDB_2019 0x141d3d7f0
long SaveToWICFile(const Image* images, unsigned __int64 nimages, unsigned long flags,
                   const _GUID& guidContainerFormat, const wchar_t* szFile)
{
    if (!szFile || !images || !nimages)
        return 0x80070057L;

    IWICImagingFactory* pWIC = _GetWIC();
    if (!pWIC)
        return 0x80004002L;

    long hr = 0;
    ComPtr<IWICStream> stream;
    long res = pWIC->CreateStream(&stream);
    if (res < 0) return res;
    res = stream.Get()->InitializeFromFilename(szFile, 0x40000000L);
    if (res < 0) return res;
    if (nimages > 1)
        res = DirectX_EncodeMultiframe(images, nimages, flags, guidContainerFormat, stream.Get());
    else
        res = DirectX_EncodeSingleFrame(images, flags, guidContainerFormat, stream.Get());
    if (res < 0) return res;
    return hr;
}

} // namespace DirectX
}   // namespace ns_DirectX_SaveToWICFile_uint64

// @f4 0x141d3d900  bsgraphics/win32/directxtex/DirectXTexWIC.cpp:100
namespace ns_DirectX_DetermineFormat {
// src: PC_PDB_2019 0x141d3d900 DirectX::_DetermineFormat (BSGraphics/Win32/DirectXTex/DirectXTexWIC.cpp), body from open-source DirectXTex (2012)

struct _GUID { uint32_t Data1; uint16_t Data2; uint16_t Data3; uint8_t Data4[8]; };
typedef _GUID GUID;
enum DXGI_FORMAT { DXGI_FORMAT_UNKNOWN = 0 };

namespace DirectX {
DXGI_FORMAT _WICToDXGI(const GUID& guid);
}

struct GUID8 { uint64_t lo; uint64_t hi; };  // src: reasoned (16-byte copy helper)

struct WICConvert {  // src: reasoned (g_WICConvert entry)
  GUID source;
  GUID target;
};

extern const WICConvert g_WICConvert[35];  // g_WICConvert // src: reasoned
extern const GUID8 g_WICConvert_0_target_Data1[];  // &g_WICConvert[0].target (entries 32 bytes apart) // src: reasoned
extern const GUID8 GUID_WICPixelFormat32bppRGBA_2;  // GUID_WICPixelFormat32bppRGBA // src: reasoned
extern const GUID8 GUID_WICPixelFormat32bppRGBA1010102_2;  // GUID_WICPixelFormat32bppRGBA1010102 // src: reasoned
extern const GUID8 GUID_WICPixelFormat8bppGray_2;  // GUID_WICPixelFormat8bppGray // src: reasoned

DXGI_FORMAT DirectX_DetermineFormat(const GUID& pixelFormat, unsigned long flags, GUID* pConvert)
{
  if (pConvert)
    memset(pConvert, 0, sizeof(GUID));

  DXGI_FORMAT format = DirectX::_WICToDXGI(pixelFormat);

  if (format == DXGI_FORMAT_UNKNOWN) {
    for (size_t i = 0; i < 35; ++i) {
      if (memcmp(&g_WICConvert[i].source, &pixelFormat, sizeof(GUID)) == 0) {
        if (pConvert)
          *(GUID8*)pConvert = g_WICConvert_0_target_Data1[i * 2];
        format = DirectX::_WICToDXGI(*(const GUID*)&g_WICConvert_0_target_Data1[i * 2]);
        break;
      }
    }
  }

  switch ((int)format) {
  case 87:  // DXGI_FORMAT_B8G8R8A8_UNORM
  case 88:  // DXGI_FORMAT_B8G8R8X8_UNORM
    if (flags & 1) {
      format = (DXGI_FORMAT)28;
      if (pConvert)
        *(GUID8*)pConvert = GUID_WICPixelFormat32bppRGBA_2;
    }
    break;

  case 89:  // DXGI_FORMAT_R10G10B10_XR_BIAS_A2_UNORM
    if (flags & 2) {
      format = (DXGI_FORMAT)24;
      if (pConvert)
        *(GUID8*)pConvert = GUID_WICPixelFormat32bppRGBA1010102_2;
    }
    break;

  case 85:  // DXGI_FORMAT_B5G6R5_UNORM
  case 86:  // DXGI_FORMAT_B5G5R5A1_UNORM
    if (flags & 4) {
      format = (DXGI_FORMAT)28;
      if (pConvert)
        *(GUID8*)pConvert = GUID_WICPixelFormat32bppRGBA_2;
    }
    break;

  case 66:  // DXGI_FORMAT_R1_UNORM
    if (!(flags & 8)) {
      format = (DXGI_FORMAT)61;
      if (pConvert)
        *(GUID8*)pConvert = GUID_WICPixelFormat8bppGray_2;
    }
  }

  return format;
}
}   // namespace ns_DirectX_DetermineFormat

// @f4 0x141d3da80  bsgraphics/win32/directxtex/DirectXTexWIC.cpp:174
namespace ns_DirectX_DecodeMetadata {
// DirectXTex (DirectXTexWIC.cpp, the version bundled with the engine): TexMetadata has no miscFlags2.
namespace DirectX
{
	enum TEX_DIMENSION
	{
		TEX_DIMENSION_TEXTURE1D = 2,
		TEX_DIMENSION_TEXTURE2D = 3,
		TEX_DIMENSION_TEXTURE3D = 4
	};

	struct TexMetadata
	{
		size_t width;
		size_t height;
		size_t depth;
		size_t arraySize;
		size_t mipLevels;
		uint32_t miscFlags;
		DXGI_FORMAT format;
		TEX_DIMENSION dimension;
	};

	enum WIC_FLAGS
	{
		WIC_FLAGS_ALL_FRAMES = 0x10
	};
}

using namespace DirectX;

// _DetermineFormat (static in DirectXTexWIC.cpp)
DXGI_FORMAT DirectX_DetermineFormat(const WICPixelFormatGUID& pixelFormat, DWORD flags, WICPixelFormatGUID* pConvert);

// src: DirectXTex DirectXTexWIC.cpp (_DecodeMetadata, static)
HRESULT DirectX_DecodeMetadata(DWORD flags, IWICBitmapDecoder* decoder, IWICBitmapFrameDecode* frame, TexMetadata& metadata,
                      WICPixelFormatGUID* pConvert)
{
	if (!decoder || !frame)
		return E_POINTER;

	memset(&metadata, 0, sizeof(TexMetadata));
	metadata.depth = 1;
	metadata.mipLevels = 1;
	metadata.dimension = TEX_DIMENSION_TEXTURE2D;

	UINT w, h;
	HRESULT hr = frame->GetSize(&w, &h);
	if (FAILED(hr))
		return hr;

	metadata.width = w;
	metadata.height = h;

	if (flags & WIC_FLAGS_ALL_FRAMES)
	{
		UINT fcount;
		hr = decoder->GetFrameCount(&fcount);
		if (FAILED(hr))
			return hr;

		metadata.arraySize = fcount;
	}
	else
		metadata.arraySize = 1;

	WICPixelFormatGUID pixelFormat;
	hr = frame->GetPixelFormat(&pixelFormat);
	if (FAILED(hr))
		return hr;

	metadata.format = DirectX_DetermineFormat(pixelFormat, flags, pConvert);
	if (metadata.format == DXGI_FORMAT_UNKNOWN)
		return HRESULT_FROM_WIN32(ERROR_NOT_SUPPORTED);

	return S_OK;
}
}   // namespace ns_DirectX_DecodeMetadata

// @f4 0x141d3db90  bsgraphics/win32/directxtex/DirectXTexWIC.cpp:221
namespace ns_DirectX_DecodeSingleFrame {
// src: PC_PDB_2019 0x141d3db90 DirectX::_DecodeSingleFrame (BSGraphics/Win32/DirectXTex/DirectXTexWIC.cpp)

struct _GUID { uint32_t Data1; uint16_t Data2; uint16_t Data3; uint8_t Data4[8]; };
typedef _GUID GUID;
enum DXGI_FORMAT { DXGI_FORMAT_UNKNOWN = 0 };
enum WICBitmapDitherType { WICBitmapDitherTypeNone = 0 };
enum WICBitmapInterpolationMode { WICBitmapInterpolationModeNearestNeighbor = 0 };

struct IWICBitmapSource {
  virtual long QueryInterface(const GUID& riid, void** ppv) = 0;
  virtual unsigned long AddRef() = 0;
  virtual unsigned long Release() = 0;
  virtual long GetSize(unsigned int* w, unsigned int* h) = 0;
  virtual long GetPixelFormat(GUID* fmt) = 0;
  virtual long GetResolution(double* x, double* y) = 0;
  virtual long CopyPalette(void* palette) = 0;
  virtual long CopyPixels(const void* rect, unsigned int stride, unsigned int bufferSize, uint8_t* buffer) = 0;
};
struct IWICBitmapFrameDecode : public IWICBitmapSource {};
struct IWICBitmapScaler : public IWICBitmapSource {
  virtual long Initialize(IWICBitmapSource* source, unsigned int width, unsigned int height,
                          WICBitmapInterpolationMode mode) = 0;
};
struct IWICFormatConverter : public IWICBitmapSource {
  virtual long Initialize(IWICBitmapSource* source, const GUID& dstFormat, WICBitmapDitherType dither, void* palette,
                          double alphaThresholdPercent, int paletteTranslate) = 0;
};
struct IWICBitmapDecoder {
  virtual long QueryInterface(const GUID& riid, void** ppv) = 0;
  virtual unsigned long AddRef() = 0;
  virtual unsigned long Release() = 0;
  virtual long QueryCapability() = 0;
  virtual long Initialize() = 0;
  virtual long GetContainerFormat() = 0;
  virtual long GetDecoderInfo() = 0;
  virtual long CopyPalette() = 0;
  virtual long GetMetadataQueryReader() = 0;
  virtual long GetPreview() = 0;
  virtual long GetColorContexts() = 0;
  virtual long GetThumbnail() = 0;
  virtual long GetFrameCount() = 0;
  virtual long GetFrame(unsigned int index, IWICBitmapFrameDecode** frame) = 0;
};
struct IWICImagingFactory {
  virtual long QueryInterface(const GUID& riid, void** ppv) = 0;
  virtual unsigned long AddRef() = 0;
  virtual unsigned long Release() = 0;
  virtual long CreateDecoderFromFilename() = 0;
  virtual long CreateDecoderFromStream() = 0;
  virtual long CreateDecoderFromFileHandle() = 0;
  virtual long CreateComponentInfo() = 0;
  virtual long CreateDecoder() = 0;
  virtual long CreateEncoder() = 0;
  virtual long CreatePalette() = 0;
  virtual long CreateFormatConverter(IWICFormatConverter** converter) = 0;
  virtual long CreateBitmapScaler(IWICBitmapScaler** scaler) = 0;
};

extern const GUID GUID_NULL_2;  // GUID_NULL // src: reasoned

namespace DirectX {
enum TEX_DIMENSION { TEX_DIMENSION_TEXTURE2D = 3 };
struct TexMetadata {
  size_t width;
  size_t height;
  size_t depth;
  size_t arraySize;
  size_t mipLevels;
  uint32_t miscFlags;
  DXGI_FORMAT format;
  TEX_DIMENSION dimension;
};
struct Image {
  size_t width;
  size_t height;
  DXGI_FORMAT format;
  size_t rowPitch;
  size_t slicePitch;
  uint8_t* pixels;
};
class ScratchImage {
public:
  long Initialize2D(DXGI_FORMAT fmt, size_t width, size_t height, size_t arraySize, size_t mipLevels);
  const Image* GetImage(size_t mip, size_t item, size_t slice) const;
private:
  size_t _nimages;
  size_t _size;
  TexMetadata _metadata;
  Image* _image;
  uint8_t* _memory;
};

IWICImagingFactory* _GetWIC();
bool _DXGIToWIC(DXGI_FORMAT format, GUID& guid);
WICBitmapDitherType _GetWICDither(unsigned long flags);
WICBitmapInterpolationMode _GetWICInterp(unsigned long flags);
}

inline WICBitmapDitherType GetWICDither(unsigned long flags)  // src: reasoned
{
  switch (flags & 0xF0000) {
    case 0x10000: return (WICBitmapDitherType)1;
    case 0x20000: return (WICBitmapDitherType)8;
    default: return WICBitmapDitherTypeNone;
  }
}

long DirectX_DecodeSingleFrame(unsigned long flags, const DirectX::TexMetadata& metadata, const GUID& convertGUID,
                   IWICBitmapFrameDecode* frame, DirectX::ScratchImage& image)
{
  if (!frame) return (long)0x80004003;

  long hr = image.Initialize2D(metadata.format, metadata.width, metadata.height, 1, 1);
  if (hr < 0) return hr;

  const DirectX::Image* img = image.GetImage(0, 0, 0);
  if (!img) return (long)0x80004003;

  IWICImagingFactory* pWIC = DirectX::_GetWIC();
  if (!pWIC) return (long)0x80004002;

  if (memcmp(&convertGUID, &GUID_NULL_2, sizeof(GUID)) == 0) {
    hr = frame->CopyPixels(0, (unsigned int)img->rowPitch, (unsigned int)img->slicePitch, img->pixels);
    if (hr < 0) return hr;
  } else {
    ScopedObject<IWICFormatConverter> FC;
    hr = pWIC->CreateFormatConverter(&FC);
    if (hr < 0) return hr;

    hr = FC->Initialize(frame, convertGUID, GetWICDither(flags), 0, 0, 0);
    if (hr < 0) return hr;

    hr = FC->CopyPixels(0, (unsigned int)img->rowPitch, (unsigned int)img->slicePitch, img->pixels);
    if (hr < 0) return hr;
  }

  return 0;
}
}   // namespace ns_DirectX_DecodeSingleFrame

// @f4 0x141d3dd50  bsgraphics/win32/directxtex/DirectXTexWIC.cpp:268
namespace ns_DirectX_DecodeMultiframe {
// src: PC_PDB_2019 0x141d3dd50
// src: DirectXTex (MIT, Microsoft) DirectXTexWIC.cpp, 2012 release: _DecodeMultiframe

namespace DirectX {

struct TexMetadata {
  size_t width;
  size_t height;
  size_t depth;
  size_t arraySize;
  size_t mipLevels;
  uint32_t miscFlags;
  DXGI_FORMAT format;
  int dimension;
};

struct Image {
  size_t width;
  size_t height;
  DXGI_FORMAT format;
  size_t rowPitch;
  size_t slicePitch;
  uint8_t* pixels;
};

class ScratchImage {
public:
  HRESULT Initialize2D(DXGI_FORMAT fmt, size_t width, size_t height, size_t arraySize, size_t mipLevels);
  const Image* GetImage(size_t mip, size_t item, size_t slice) const;
  uint8_t* GetPixels() const { return _memory; }

private:
  size_t _nimages;
  size_t _size;
  TexMetadata _metadata;
  Image* _image;
  uint8_t* _memory;
};

template <class T>
class ScopedObject {
public:
  explicit ScopedObject(T* p = 0) : _pointer(p) {}
  ~ScopedObject() {
    if (_pointer) {
      _pointer->Release();
      _pointer = nullptr;
    }
  }
  T* operator->() { return _pointer; }
  T** operator&() { return &_pointer; }
  T* Get() const { return _pointer; }

private:
  ScopedObject(const ScopedObject&);
  ScopedObject& operator=(const ScopedObject&);
  T* _pointer;
};

enum TEX_FILTER_FLAGS { TEX_FILTER_SEPARATE_ALPHA = 0x100 };

IWICImagingFactory* _GetWIC();
bool _DXGIToWIC(DXGI_FORMAT format, GUID& guid);
inline WICBitmapDitherType _GetWICDither(DWORD flags) {
  switch (flags & 0xF0000) {
  case 0x10000:
    return WICBitmapDitherTypeOrdered4x4;
  case 0x20000:
    return WICBitmapDitherTypeErrorDiffusion;
  default:
    return WICBitmapDitherTypeNone;
  }
}

inline WICBitmapInterpolationMode _GetWICInterp(DWORD flags) {
  switch (flags & 0xF00000) {
  case 0x100000:
    return WICBitmapInterpolationModeNearestNeighbor;
  case 0x200000:
    return WICBitmapInterpolationModeLinear;
  case 0x300000:
    return WICBitmapInterpolationModeCubic;
  case 0x400000:
  default:
    return WICBitmapInterpolationModeFant;
  }
}
HRESULT _ResizeSeparateColorAndAlpha(IWICImagingFactory* pWIC, IWICBitmap* original, size_t newWidth, size_t newHeight, DWORD filter, const Image* img);

HRESULT _DecodeMultiframe( DWORD flags, const TexMetadata& metadata,
                                  IWICBitmapDecoder *decoder, ScratchImage& image )
{
    if ( !decoder )
        return E_POINTER;

    HRESULT hr = image.Initialize2D( metadata.format, metadata.width, metadata.height, metadata.arraySize, 1 );
    if ( FAILED(hr) )
        return hr;

    IWICImagingFactory* pWIC = _GetWIC();
    if ( !pWIC )
        return E_NOINTERFACE;

    WICPixelFormatGUID sourceGUID;
    if ( !_DXGIToWIC( metadata.format, sourceGUID ) )
        return E_FAIL;

    for( size_t index = 0; index < metadata.arraySize; ++index )
    {
        const Image* img = image.GetImage( 0, index, 0 );
        if ( !img )
            return E_POINTER;

        ScopedObject<IWICBitmapFrameDecode> frame;
        hr = decoder->GetFrame( static_cast<UINT>( index ), &frame );
        if ( FAILED(hr) )
            return hr;

        WICPixelFormatGUID pfGuid;
        hr = frame->GetPixelFormat( &pfGuid );
        if ( FAILED(hr) )
            return hr;

        UINT w, h;
        hr = frame->GetSize( &w, &h );
        if ( FAILED(hr) )
            return hr;

        if ( memcmp( &pfGuid, &sourceGUID, sizeof(WICPixelFormatGUID) ) == 0 )
        {
            if ( w == metadata.width && h == metadata.height )
            {
                // This frame does not need resized or format converted, just copy...
                hr = frame->CopyPixels( 0, static_cast<UINT>( img->rowPitch ), static_cast<UINT>( img->slicePitch ), img->pixels );
                if ( FAILED(hr) )
                    return hr;
            }
            else
            {
                // This frame needs resizing, but not format converted
                ScopedObject<IWICBitmapScaler> scaler;
                hr = pWIC->CreateBitmapScaler( &scaler );
                if ( FAILED(hr) )
                    return hr;

                hr = scaler->Initialize( frame.Get(), static_cast<UINT>( metadata.width ), static_cast<UINT>( metadata.height ), _GetWICInterp( flags ) );
                if ( FAILED(hr) )
                    return hr;

                hr = scaler->CopyPixels( 0, static_cast<UINT>( img->rowPitch ), static_cast<UINT>( img->slicePitch ), img->pixels );
                if ( FAILED(hr) )
                    return hr;
            }
        }
        else
        {
            // This frame required format conversion
            ScopedObject<IWICFormatConverter> FC;
            hr = pWIC->CreateFormatConverter( &FC );
            if ( FAILED(hr) )
                return hr;

            hr = FC->Initialize( frame.Get(), pfGuid, _GetWICDither( flags ), 0, 0, WICBitmapPaletteTypeCustom );
            if ( FAILED(hr) )
                return hr;

            if ( w == metadata.width && h == metadata.height )
            {
                // This frame is the same size, no need to scale
                hr = FC->CopyPixels( 0, static_cast<UINT>( img->rowPitch ), static_cast<UINT>( img->slicePitch ), img->pixels );
                if ( FAILED(hr) )
                    return hr;
            }
            else
            {
                // This frame needs resizing and format converted
                ScopedObject<IWICBitmapScaler> scaler;
                hr = pWIC->CreateBitmapScaler( &scaler );
                if ( FAILED(hr) )
                    return hr;

                hr = scaler->Initialize( FC.Get(), static_cast<UINT>( metadata.width ), static_cast<UINT>( metadata.height ), _GetWICInterp( flags ) );
                if ( FAILED(hr) )
                    return hr;

                hr = scaler->CopyPixels( 0, static_cast<UINT>( img->rowPitch ), static_cast<UINT>( img->slicePitch ), img->pixels );
                if ( FAILED(hr) )
                    return hr;
            }
        }
    }

    return S_OK;
}

}
}   // namespace ns_DirectX_DecodeMultiframe

// @f4 0x141d3e150  bsgraphics/win32/directxtex/DirectXTexWIC.cpp:377
namespace ns_DirectX_EncodeImage {
// src: PC_PDB_2019 0x141d3e150 DirectX::_EncodeImage (BSGraphics/Win32/DirectXTex/DirectXTexWIC.cpp)
// src: DirectXTex apr2014 DirectXTexWIC.cpp, _EncodeImage (MIT, Copyright (c) Microsoft Corporation); starting point: earlier contributor attempt in packet best_attempts

struct _GUID { uint32_t Data1; uint16_t Data2; uint16_t Data3; uint8_t Data4[8]; };
typedef _GUID GUID;
enum DXGI_FORMAT { DXGI_FORMAT_UNKNOWN = 0, DXGI_FORMAT_R32G32B32A32_FLOAT = 2 };

struct IWICBitmapSource {
  virtual long QueryInterface(const GUID& riid, void** ppv) = 0;
  virtual unsigned long AddRef() = 0;
  virtual unsigned long Release() = 0;
  virtual long GetSize(unsigned int* w, unsigned int* h) = 0;
  virtual long GetPixelFormat(GUID* fmt) = 0;
  virtual long GetResolution(double* x, double* y) = 0;
  virtual long CopyPalette(void* palette) = 0;
  virtual long CopyPixels(const void* rect, unsigned int stride, unsigned int bufferSize, uint8_t* buffer) = 0;
};
struct IWICBitmap : public IWICBitmapSource {};
struct IWICFormatConverter : public IWICBitmapSource {
  virtual long Initialize(IWICBitmapSource* source, const GUID& dstFormat, int dither, void* palette,
                          double alphaThresholdPercent, int paletteTranslate) = 0;
  virtual long CanConvert(const GUID& srcFormat, const GUID& dstFormat, int* canConvert) = 0;
};
struct IWICImagingFactory {
  virtual long QueryInterface(const GUID& riid, void** ppv) = 0;
  virtual unsigned long AddRef() = 0;
  virtual unsigned long Release() = 0;
  virtual long CreateDecoderFromFilename() = 0;
  virtual long CreateDecoderFromStream() = 0;
  virtual long CreateDecoderFromFileHandle() = 0;
  virtual long CreateComponentInfo() = 0;
  virtual long CreateDecoder() = 0;
  virtual long CreateEncoder() = 0;
  virtual long CreatePalette() = 0;
  virtual long CreateFormatConverter(IWICFormatConverter** converter) = 0;
  virtual long CreateBitmapScaler() = 0;
  virtual long CreateBitmapClipper() = 0;
  virtual long CreateBitmapFlipRotator() = 0;
  virtual long CreateStream() = 0;
  virtual long CreateColorContext() = 0;
  virtual long CreateColorTransformer() = 0;
  virtual long CreateBitmap() = 0;
  virtual long CreateBitmapFromSource() = 0;
  virtual long CreateBitmapFromSourceRect() = 0;
  virtual long CreateBitmapFromMemory(unsigned int w, unsigned int h, const GUID& fmt, unsigned int stride,
                                      unsigned int bufferSize, uint8_t* buffer, IWICBitmap** bitmap) = 0;
};

struct IPropertyBag2 { virtual long QueryInterface(const GUID& riid, void** ppv) = 0; };
struct IWICBitmapFrameEncode {
  virtual long QueryInterface(const GUID& riid, void** ppv) = 0;
  virtual unsigned long AddRef() = 0;
  virtual unsigned long Release() = 0;
  virtual long Initialize(IPropertyBag2* options) = 0;
  virtual long SetSize(unsigned int width, unsigned int height) = 0;
  virtual long SetResolution(double dpiX, double dpiY) = 0;
  virtual long SetPixelFormat(GUID* pixelFormat) = 0;
  virtual long SetColorContexts() = 0;
  virtual long SetPalette() = 0;
  virtual long SetThumbnail() = 0;
  virtual long WritePixels(unsigned int lineCount, unsigned int stride, unsigned int bufferSize, uint8_t* pixels) = 0;
  virtual long WriteSource() = 0;
  virtual long Commit() = 0;
};

extern char MemoryManager_Instance_cbuffer;
extern unsigned int MemoryManager_Instance_uiinitFence;
class MemoryManager {
public:
  static MemoryManager& GetSingleton()
  {
    if (MemoryManager_Instance_uiinitFence != 2) UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return *(MemoryManager*)&MemoryManager_Instance_cbuffer;
  }
  void* Allocate(unsigned long long size, unsigned int align, bool aligned);
  void Deallocate(void* p, bool aligned);
protected:
  static void UpdateInitState(char* mm, unsigned int* state);
};

namespace DirectX {
typedef __m128 XMVECTOR;

struct Image {
  size_t width;
  size_t height;
  DXGI_FORMAT format;
  size_t rowPitch;
  size_t slicePitch;
  uint8_t* pixels;
};

struct TexMetadata {
  size_t width, height, depth, arraySize, mipLevels;
  uint32_t miscFlags, miscFlags2;
  DXGI_FORMAT format;
  int dimension;
};

class ScratchImage {
public:
  ScratchImage() : _nimages(0), _size(0), _image(0), _memory(0) {}
  ~ScratchImage() { Release(); }
  long Initialize2D(DXGI_FORMAT fmt, size_t width, size_t height, size_t arraySize, size_t mipLevels);
  void Release();
  const Image* GetImage(size_t mip, size_t item, size_t slice) const;
private:
  size_t _nimages;
  size_t _size;
  TexMetadata _metadata;
  Image* _image;
  uint8_t* _memory;
};

IWICImagingFactory* _GetWIC();
bool _DXGIToWIC(DXGI_FORMAT format, GUID& guid);
size_t _WICBitsPerPixel(const GUID& targetGuid);
void _ConvertScanline(XMVECTOR* pBuffer, size_t count, DXGI_FORMAT outFormat, DXGI_FORMAT inFormat, unsigned long flags);
bool _StoreScanline(void* pDestination, size_t size, DXGI_FORMAT format, const XMVECTOR* pSource, size_t count);
}

inline int GetWICDither(unsigned long flags)  // src: reasoned
{
  switch (flags & 0xF0000) {
    case 0x10000: return 1;
    case 0x20000: return 8;
    default: return 0;
  }
}

class ScopedByteArray {  // src: reasoned
public:
  explicit ScopedByteArray(uint8_t* p) : _pointer(p) {}
  ~ScopedByteArray() { MemoryManager::GetSingleton().Deallocate(_pointer, false); }
  uint8_t* get() const { return _pointer; }
  bool operator!() const { return _pointer == 0; }
private:
  uint8_t* _pointer;
};

void* operator_new_array(size_t size);  // game operator new[]
long DirectX_EncodeImage(const DirectX::Image& image, unsigned long flags, IWICBitmapFrameEncode* frame,
                   IPropertyBag2* props)
{
  if (!frame) return (long)0x80070057;
  if (!image.pixels) return (long)0x80004003;

  GUID pfGuid;
  if (!DirectX::_DXGIToWIC(image.format, pfGuid)) return (long)0x80070032;

  long hr = frame->Initialize(props);
  if (hr < 0) return hr;

  if (image.width > 0xFFFFFFFF || image.height > 0xFFFFFFFF) return (long)0x80070057;

  hr = frame->SetSize((unsigned int)image.width, (unsigned int)image.height);
  if (hr < 0) return hr;

  hr = frame->SetResolution(72, 72);
  if (hr < 0) return hr;

  GUID targetGuid = pfGuid;
  hr = frame->SetPixelFormat(&targetGuid);
  if (hr < 0) return hr;

  if (memcmp(&targetGuid, &pfGuid, sizeof(GUID)) != 0) {
    IWICImagingFactory* pWIC = DirectX::_GetWIC();
    if (!pWIC) return (long)0x80004002;

    ScopedObject<IWICBitmap> source;
    hr = pWIC->CreateBitmapFromMemory((unsigned int)image.width, (unsigned int)image.height, pfGuid,
                                      (unsigned int)image.rowPitch, (unsigned int)image.slicePitch,
                                      image.pixels, &source);
    if (hr < 0) return hr;

    ScopedObject<IWICFormatConverter> FC;
    hr = pWIC->CreateFormatConverter(&FC);
    if (hr < 0) return hr;

    hr = FC->Initialize(source.Get(), targetGuid, GetWICDither(flags), 0, 0, 0);
    if (hr < 0) return hr;

    size_t bpp = DirectX::_WICBitsPerPixel(targetGuid);
    if (!bpp) return (long)0x80004005;

    size_t rowPitch = (image.width * bpp + 7) / 8;
    size_t slicePitch = rowPitch * image.height;

    ScopedByteArray temp((uint8_t*)operator_new_array(slicePitch));
    if (!temp) return (long)0x8007000E;

    hr = FC->CopyPixels(0, (unsigned int)rowPitch, (unsigned int)slicePitch, temp.get());
    if (hr < 0) return hr;

    hr = frame->WritePixels((unsigned int)image.height, (unsigned int)rowPitch, (unsigned int)slicePitch, temp.get());
    if (hr < 0) return hr;
  } else {
    hr = frame->WritePixels((unsigned int)image.height, (unsigned int)image.rowPitch, (unsigned int)image.slicePitch,
                            image.pixels);
    if (hr < 0) return hr;
  }

  hr = frame->Commit();
  if (hr < 0) return hr;

  return 0;
}
}   // namespace ns_DirectX_EncodeImage

// @f4 0x141d3e4c0  bsgraphics/win32/directxtex/DirectXTexWIC.cpp:470
namespace ns_DirectX_EncodeSingleFrame {
struct IStream;
extern uint64_t GUID_ContainerFormatBmp_2;
extern uint8_t str_EnableV5Header32bppBGRA;

struct WicObject
{
    virtual int32_t unk00() = 0;
    virtual int32_t unk08() = 0;
    virtual void Release() = 0;
    virtual int32_t unk18(void* stream, uint32_t mode) = 0;
    virtual int32_t unk20(uint32_t index, void* properties, void* values) = 0;
    virtual int32_t unk28() = 0;
    virtual int32_t unk30() = 0;
    virtual int32_t unk38() = 0;
    virtual int32_t unk40(const uint64_t* guid, void* stream, WicObject** out) = 0;
    virtual int32_t unk48() = 0;
    virtual int32_t unk50(WicObject** first, WicObject** second) = 0;
    virtual int32_t unk58() = 0;
};

WicObject* DirectX_GetWIC();
int32_t DirectX_EncodeImage(void* context, uint32_t flags, WicObject* first, WicObject* second);

static inline bool failed(int32_t result) { return result < 0; }

struct EncoderPtr
{
    WicObject* object;
    EncoderPtr() : object(0) {}
    ~EncoderPtr() { if (object) object->Release(); }
};

template <int kPart>
struct ClearingPtr
{
    WicObject* object;
    ClearingPtr() : object(0) {}
    ~ClearingPtr() { if (object) { object->Release(); object = 0; } }
};

static inline void clear(WicObject*& object)
{
    if (object)
        object->Release();
    object = 0;
}

struct PropertyBlock
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

struct ValueBlock
{
    uint16_t unk00;
    uint16_t unk02;
    uint16_t unk04;
    uint16_t unk06;
    int16_t unk08;
    uint16_t unk0a;
    uint16_t unk0c;
    uint16_t unk0e;
    uint16_t unk10;
    uint16_t unk12;
    uint16_t unk14;
    uint16_t unk16;
};

int32_t DirectX_EncodeSingleFrame(void* image, unsigned long flags, const uint64_t* guidContainerFormat, IStream* stream)
{
    if (!stream)
        return 0x80070057;

    WicObject* factory = DirectX_GetWIC();
    if (!factory)
        return 0x80004002;

    int32_t result;
    EncoderPtr encoder;
    result = factory->unk40(guidContainerFormat, 0, &encoder.object);
    if (failed(result))
        return result;

    result = encoder.object->unk18(stream, 2);
    if (failed(result))
        return result;

    ClearingPtr<0> frame;
    ClearingPtr<1> props;
    result = encoder.object->unk50(&frame.object, &props.object);
    if (failed(result))
        return result;

    if (memcmp(guidContainerFormat, &GUID_ContainerFormatBmp_2, 16) == 0)
    {
        PropertyBlock option;
        option.unk00 = 0;
        memset((char*)&option + 8, 0, 32);
        ValueBlock varValue;
        option.unk10 = (uint64_t)&str_EnableV5Header32bppBGRA;
        varValue.unk00 = 11;
        varValue.unk08 = -1;
        result = props.object->unk20(1, &option, &varValue);
        if (failed(result))
            clear(props.object);
    }

    int32_t zero = 0;
    result = DirectX_EncodeImage(image, flags, frame.object, props.object);
    if (failed(result))
        return result;
    result = encoder.object->unk58();
    if (failed(result))
        return result;
    result = zero;
    return result;
}
}   // namespace ns_DirectX_EncodeSingleFrame

// @f4 0x141d3e680  bsgraphics/win32/directxtex/DirectXTexWIC.cpp:528
namespace ns_DirectX_EncodeMultiframe {
// src: PC_PDB_2019 0x141d3e680 DirectX::_EncodeMultiframe (BSGraphics/Win32/DirectXTex/DirectXTexWIC.cpp)

struct _GUID { uint32_t Data1; uint16_t Data2; uint16_t Data3; uint8_t Data4[8]; };
typedef _GUID GUID;
enum DXGI_FORMAT { DXGI_FORMAT_UNKNOWN = 0 };

struct IUnknown {  // src: reasoned
  virtual long QueryInterface(const GUID& riid, void** ppv) = 0;
  virtual unsigned long AddRef() = 0;
  virtual unsigned long Release() = 0;
};
struct IStream : public IUnknown {};
struct IPropertyBag2 : public IUnknown {};
struct IWICBitmapFrameEncode : public IUnknown {};
struct IWICBitmapEncoderInfo : public IUnknown {
  virtual long GetComponentType() = 0;
  virtual long GetCLSID() = 0;
  virtual long GetSigningStatus() = 0;
  virtual long GetAuthor() = 0;
  virtual long GetVendorGUID() = 0;
  virtual long GetVersion() = 0;
  virtual long GetSpecVersion() = 0;
  virtual long GetFriendlyName() = 0;
  virtual long GetContainerFormat() = 0;
  virtual long GetPixelFormats() = 0;
  virtual long GetColorManagementVersion() = 0;
  virtual long GetDeviceManufacturer() = 0;
  virtual long GetDeviceModels() = 0;
  virtual long GetMimeTypes() = 0;
  virtual long GetFileExtensions() = 0;
  virtual long DoesSupportAnimation() = 0;
  virtual long DoesSupportChromakey() = 0;
  virtual long DoesSupportLossless() = 0;
  virtual long DoesSupportMultiframe(int* supportsMultiframe) = 0;
};
struct IWICBitmapEncoder : public IUnknown {
  virtual long Initialize(IStream* stream, int cacheOption) = 0;
  virtual long GetContainerFormat() = 0;
  virtual long GetEncoderInfo(IWICBitmapEncoderInfo** info) = 0;
  virtual long SetColorContexts() = 0;
  virtual long SetPalette() = 0;
  virtual long SetThumbnail() = 0;
  virtual long SetPreview() = 0;
  virtual long CreateNewFrame(IWICBitmapFrameEncode** frame, IPropertyBag2** options) = 0;
  virtual long Commit() = 0;
};
struct IWICImagingFactory : public IUnknown {
  virtual long CreateDecoderFromFilename() = 0;
  virtual long CreateDecoderFromStream() = 0;
  virtual long CreateDecoderFromFileHandle() = 0;
  virtual long CreateComponentInfo() = 0;
  virtual long CreateDecoder() = 0;
  virtual long CreateEncoder(const GUID& containerFormat, const GUID* vendor, IWICBitmapEncoder** encoder) = 0;
};

namespace DirectX {
struct Image {
  size_t width;
  size_t height;
  DXGI_FORMAT format;
  size_t rowPitch;
  size_t slicePitch;
  uint8_t* pixels;
};
IWICImagingFactory* _GetWIC();
}

// _EncodeImage (file-static)
long DirectX_EncodeImage(const DirectX::Image& image, unsigned long flags, IWICBitmapFrameEncode* frame,
                   IPropertyBag2* props);

long DirectX_EncodeMultiframe(const DirectX::Image* images, size_t nimages, unsigned long flags, const GUID& guidContainerFormat,
                   IStream* stream)
{
  if (!stream || nimages < 2) return (long)0x80070057;
  if (!images) return (long)0x80004003;

  IWICImagingFactory* pWIC = DirectX::_GetWIC();
  if (!pWIC) return (long)0x80004002;

  ScopedObject<IWICBitmapEncoder> encoder;
  long hr = pWIC->CreateEncoder(guidContainerFormat, 0, &encoder);
  if (hr < 0) return hr;

  ScopedObject<IWICBitmapEncoderInfo> einfo;
  hr = encoder->GetEncoderInfo(&einfo);
  if (hr < 0) return hr;

  int mframe = 0;
  hr = einfo->DoesSupportMultiframe(&mframe);
  if (hr < 0) return hr;
  if (!mframe) return (long)0x80070032;

  hr = encoder->Initialize(stream, 2);
  if (hr < 0) return hr;

  for (size_t index = 0; index < nimages; ++index) {
    ScopedObject<IWICBitmapFrameEncode> frame;
    hr = encoder->CreateNewFrame(&frame, 0);
    if (hr < 0) return hr;

    hr = DirectX_EncodeImage(images[index], flags, frame.Get(), 0);
    if (hr < 0) return hr;
  }

  hr = encoder->Commit();
  if (hr < 0) return hr;

  return 0;
}
}   // namespace ns_DirectX_EncodeMultiframe

// @f4 0x141d3e920  bsgraphics/win32/directxtex/scoped.h:48
namespace ns_ScopedObject_IPropertyBag2_dtor {
struct IUnknown
{
	virtual void QueryInterface();
	virtual void AddRef();
	virtual void Release();
};

void ScopedObject_IPropertyBag2_dtor(IUnknown** apObject)
{
	if (*apObject)
	{
		(*apObject)->Release();
		*apObject = 0;
	}
}
}   // namespace ns_ScopedObject_IPropertyBag2_dtor

// @f4 0x141d3e950  bsgraphics/win32/directxtex/scoped.h:48
namespace ns_ScopedObject_IStream_dtor {
struct IUnknown
{
	virtual void QueryInterface();
	virtual void AddRef();
	virtual void Release();
};

void ScopedObject_IStream_dtor(IUnknown** apObject)
{
	if (*apObject)
	{
		(*apObject)->Release();
		*apObject = 0;
	}
}
}   // namespace ns_ScopedObject_IStream_dtor

// @f4 0x141d3e980  bsgraphics/win32/directxtex/scoped.h:48
namespace ns_ScopedObject_IWICBitmap_dtor {
struct IUnknown
{
	virtual void QueryInterface();
	virtual void AddRef();
	virtual void Release();
};

void ScopedObject_IWICBitmap_dtor(IUnknown** apObject)
{
	if (*apObject)
	{
		(*apObject)->Release();
		*apObject = 0;
	}
}
}   // namespace ns_ScopedObject_IWICBitmap_dtor

// @f4 0x141d3e9b0  bsgraphics/win32/directxtex/scoped.h:48
class Resource
{
public:
    virtual ~Resource();
    virtual void Reset();
    virtual void Release();
};

struct ResourceOwner
{
    Resource* resource;
};

void ScopedObject_IWICBitmapDecoder_dtor(ResourceOwner* owner)
{
    if (Resource* resource = owner->resource) {
        resource->Release();
        owner->resource = 0;
    }
}

// @f4 0x141d3e9e0  bsgraphics/win32/directxtex/scoped.h:48
// A reference-counted object whose third virtual slot drops a reference.
struct RefCounted {
    virtual void AddRef() = 0;
    virtual void DecRef() = 0;
    virtual void Release() = 0;
};

// Owner of a single strong reference at offset zero.
struct RefOwner {
    RefCounted* ref;

    void ScopedObject_IWICBitmapEncoder_dtor();
};

void RefOwner::ScopedObject_IWICBitmapEncoder_dtor() {
    if (ref) {
        ref->Release();
        ref = 0;
    }
}

// @f4 0x141d3ea10  bsgraphics/win32/directxtex/scoped.h:48
namespace ns_ScopedObject_IWICBitmapEncoderInfo_dtor {
struct IUnknown
{
	virtual void QueryInterface();
	virtual void AddRef();
	virtual void Release();
};

void ScopedObject_IWICBitmapEncoderInfo_dtor(IUnknown** apObject)
{
	if (*apObject)
	{
		(*apObject)->Release();
		*apObject = 0;
	}
}
}   // namespace ns_ScopedObject_IWICBitmapEncoderInfo_dtor

// @f4 0x141d3ea40  bsgraphics/win32/directxtex/scoped.h:48
namespace ns_ScopedObject_IWICBitmapFrameDecode_dtor {
struct IUnknown
{
	virtual void QueryInterface();
	virtual void AddRef();
	virtual void Release();
};

void ScopedObject_IWICBitmapFrameDecode_dtor(IUnknown** apObject)
{
	if (*apObject)
	{
		(*apObject)->Release();
		*apObject = 0;
	}
}
}   // namespace ns_ScopedObject_IWICBitmapFrameDecode_dtor

// @f4 0x141d3ea70  bsgraphics/win32/directxtex/scoped.h:48
namespace ns_ScopedObject_IWICBitmapFrameEncode_dtor {
struct IUnknown
{
	virtual void QueryInterface();
	virtual void AddRef();
	virtual void Release();
};

void ScopedObject_IWICBitmapFrameEncode_dtor(IUnknown** apObject)
{
	if (*apObject)
	{
		(*apObject)->Release();
		*apObject = 0;
	}
}
}   // namespace ns_ScopedObject_IWICBitmapFrameEncode_dtor

// @f4 0x141d3eaa0  bsgraphics/win32/directxtex/scoped.h:48
namespace ns_ScopedObject_IWICBitmapScaler_dtor {
struct IUnknown
{
	virtual void QueryInterface();
	virtual void AddRef();
	virtual void Release();
};

void ScopedObject_IWICBitmapScaler_dtor(IUnknown** apObject)
{
	if (*apObject)
	{
		(*apObject)->Release();
		*apObject = 0;
	}
}
}   // namespace ns_ScopedObject_IWICBitmapScaler_dtor

// @f4 0x141d3ead0  bsgraphics/win32/directxtex/scoped.h:48
namespace ns_ScopedObject_IWICFormatConverter_dtor {
struct IUnknown
{
	virtual void QueryInterface();
	virtual void AddRef();
	virtual void Release();
};

void ScopedObject_IWICFormatConverter_dtor(IUnknown** apObject)
{
	if (*apObject)
	{
		(*apObject)->Release();
		*apObject = 0;
	}
}
}   // namespace ns_ScopedObject_IWICFormatConverter_dtor

// @f4 0x141d3eb00  bsgraphics/win32/directxtex/scoped.h:48
// COM-style interface released through its third virtual.
class ComInterface
{
public:
    virtual long QueryInterface(const void* id, void** object);
    virtual unsigned long AddRef();
    virtual unsigned long Release();
};

// Owning pointer to a COM-style interface.
struct ComPointer
{
    ComInterface* object;

    void ScopedObject_IWICStream_dtor();
};

// Releases the interface and clears the pointer.
void ComPointer::ScopedObject_IWICStream_dtor()
{
    if (object)
    {
        object->Release();
        object = 0;
    }
}

// @f4 0x141d3ecf0  bsgraphics/win32/directxtex/scoped.h:62
namespace ns_ScopedObject_IPropertyBag2_Reset {
// src: DirectXTex (MIT License, Copyright (c) Microsoft Corporation), ScopedObject reset in
// scoped.h: releases the held COM object and takes the new pointer.

struct IPropertyBag2
{
    virtual long QueryInterface(const void* riid, void** object) = 0;
    virtual unsigned long AddRef() = 0;
    virtual unsigned long Release() = 0;
};

struct ScopedObject
{
    IPropertyBag2* _pointer;
};

void ScopedObject_IPropertyBag2_Reset(ScopedObject* self, IPropertyBag2* p)
{
    if (self->_pointer)
        self->_pointer->Release();
    self->_pointer = p;
}
}   // namespace ns_ScopedObject_IPropertyBag2_Reset

// @f4 0x141d3ed30  bsgraphics/win32/directxtex/directxtexp.h:78
namespace ns_DirectX_GetWICDither {
// src: DirectXTex (MIT License, Copyright (c) Microsoft Corporation), _GetWICDither
// in DirectXTexP.h: maps the dither filter flags to a WIC dither type.

enum WICBitmapDitherType
{
    WICBitmapDitherTypeNone           = 0,
    WICBitmapDitherTypeOrdered4x4     = 1,
    WICBitmapDitherTypeErrorDiffusion = 8,
};

WICBitmapDitherType DirectX_GetWICDither(unsigned long flags)
{
    switch (flags & 0xF0000)
    {
    case 0x10000: // TEX_FILTER_DITHER
        return WICBitmapDitherTypeOrdered4x4;

    case 0x20000: // TEX_FILTER_DITHER_DIFFUSION
        return WICBitmapDitherTypeErrorDiffusion;

    default:
        return WICBitmapDitherTypeNone;
    }
}
}   // namespace ns_DirectX_GetWICDither

// @f4 0x141d3ed60  bsgraphics/win32/directxtex/directxtexp.h:98
uint32_t DirectX_GetWICInterp(uint32_t value)
{
    if ((value & 0xf00000) != 0x100000) {
        if ((value & 0xf00000) != 0x200000) {
            return ((value & 0xf00000) != 0x300000) + 2;
        }
        return 1;
    }
    return 0;
}
