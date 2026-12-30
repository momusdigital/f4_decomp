// Functions of Scaleform/render/imagefiles/Render_ImageFileUtil in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include <windows.h>

// @f4 0x142423230  Scaleform/render/imagefiles/Render_ImageFileUtil.cpp:52
namespace ns_Scaleform_Render_MemoryBufferImage_ctor_File {
// Scaleform::Render::MemoryBufferImage vftable
extern const void* const Scaleform_Render_MemoryBufferImage_vftable[];

namespace Scaleform
{
    typedef unsigned __int64 UPInt;

    class RefCountImplCore
    {
    public:
        RefCountImplCore() : RefCount(1) {}
        virtual ~RefCountImplCore();

        volatile int RefCount;
    };

    template <class T>
    class AtomicValueBase
    {
    public:
        AtomicValueBase() {}
        AtomicValueBase(T v) : Value(v) {}

        volatile T Value;
    };

    template <class C>
    class AtomicPtr : public AtomicValueBase<C*>
    {
    public:
        AtomicPtr() : AtomicValueBase<C*>(0) {}
    };

    struct ArrayDefaultPolicy
    {
        ArrayDefaultPolicy() : Capacity(0) {}

        UPInt Capacity;
    };

    template <class T, int SID>
    struct AllocatorLH
    {
    };

    template <class T, class Allocator, class SizePolicy>
    struct ArrayData
    {
        ArrayData() : Data(0), Size(0) {}

        void Resize(UPInt newSize);

        T* Data;
        UPInt Size;
        SizePolicy Policy;
    };

    template <class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
    class ArrayLH
    {
    public:
        void Resize(UPInt newSize) { Data.Resize(newSize); }
        T& operator[](UPInt index) { return Data.Data[index]; }

        ArrayData<T, AllocatorLH<T, SID>, SizePolicy> Data;
    };

    class String
    {
    public:
        void operator=(const char* str);

        void* pData;
    };

    class StringLH : public String
    {
    public:
        StringLH();

        void operator=(const char* str) { String::operator=(str); }
    };

    class File
    {
    public:
        enum SeekOrigin
        {
            Seek_Set
        };

        virtual ~File();
        virtual const char* GetFilePath();
        virtual bool IsValid();
        virtual bool IsWritable();
        virtual int Tell();
        virtual __int64 LTell();
        virtual int GetLength();
        virtual __int64 LGetLength();
        virtual int GetErrorCode();
        virtual int Write(const unsigned char* pbuffer, int numBytes);
        virtual int Read(unsigned char* pbuffer, int numBytes);
        virtual int SkipBytes(int numBytes);
        virtual int BytesAvailable();
        virtual bool Flush();
        virtual int Seek(int offset, int origin = Seek_Set);
        virtual __int64 LSeek(__int64 offset, int origin = Seek_Set);
    };

    namespace Render
    {
        class Texture;
        template <class T>
        class Matrix2x4;

        class ImageUpdateSync
        {
        public:
            virtual ~ImageUpdateSync();
        };

        enum ImageFormat
        {
            Image_None
        };

        template <class T>
        class Size
        {
        public:
            Size() {}
            Size(const Size& sz) { SetSize(sz.Width, sz.Height); }
            void SetSize(T w, T h) { Width = w; Height = h; }

            T Width, Height;
        };

        class ImageBase : public RefCountImplCore
        {
        public:
            virtual void AddRef();
            virtual void Release();
        };

        class Image : public ImageBase
        {
        public:
            Image(ImageUpdateSync* sync = 0) : pUpdateSync(sync), pInverseMatrix(0) {}
            virtual ~Image();

            AtomicPtr<Texture> pTexture;
            ImageUpdateSync* pUpdateSync;
            Matrix2x4<float>* pInverseMatrix;
        };

        // The game's MemoryBufferImage vftable (Scaleform_Render_MemoryBufferImage_vftable) has no symbol-map name,
        // so the ctor stores it by hand.
        class __declspec(novtable) MemoryBufferImage : public Image
        {
        public:
            MemoryBufferImage(ImageFormat format, const Size<unsigned long>& size, unsigned use, ImageUpdateSync* sync, File* file, __int64 filePos, UPInt length);

            ImageFormat Format;
            Size<unsigned long> Size;
            unsigned Use;
            ArrayLH<unsigned char, 2, ArrayDefaultPolicy> FileData;
            StringLH FilePath;
        };

        // src: PC_PDB_2019 0x142423230
        MemoryBufferImage::MemoryBufferImage(ImageFormat format, const Render::Size<unsigned long>& size, unsigned use, ImageUpdateSync* sync, File* file, __int64 filePos, UPInt length)
            : Image(sync), Format(format), Size((*reinterpret_cast<const void* const**>(this) = Scaleform_Render_MemoryBufferImage_vftable, size)), Use(use)
        {
            if (!file)
            {
                Format = Image_None;
                return;
            }
            if (!length)
                length = (UPInt)(file->LGetLength() - filePos);
            FileData.Resize(length);
            if (FileData.Data.Size != length)
            {
                Format = Image_None;
                return;
            }
            file->LSeek(filePos);
            if (file->Read(&FileData[0], (int)length) < (int)length)
            {
                Format = Image_None;
                return;
            }
            FilePath = file->GetFilePath();
        }
    }
}
}   // namespace ns_Scaleform_Render_MemoryBufferImage_ctor_File

// @f4 0x142423350  Scaleform/render/imagefiles/Render_ImageFileUtil.cpp:81
namespace ns_Scaleform_Render_MemoryBufferImage_ctor_uchar {
// Scaleform::Render::MemoryBufferImage vftable
extern const void* const Scaleform_Render_MemoryBufferImage_vftable[];

namespace Scaleform
{
    typedef unsigned __int64 UPInt;

    class RefCountImplCore
    {
    public:
        RefCountImplCore() : RefCount(1) {}
        virtual ~RefCountImplCore();

        volatile int RefCount;
    };

    template <class T>
    class AtomicValueBase
    {
    public:
        AtomicValueBase() {}
        AtomicValueBase(T v) : Value(v) {}

        volatile T Value;
    };

    template <class C>
    class AtomicPtr : public AtomicValueBase<C*>
    {
    public:
        AtomicPtr() : AtomicValueBase<C*>(0) {}
    };

    struct ArrayDefaultPolicy
    {
        ArrayDefaultPolicy() : Capacity(0) {}

        UPInt Capacity;
    };

    template <class T, int SID>
    struct AllocatorLH
    {
    };

    template <class T, class Allocator, class SizePolicy>
    struct ArrayData
    {
        ArrayData() : Data(0), Size(0) {}

        void Resize(UPInt newSize);

        T* Data;
        UPInt Size;
        SizePolicy Policy;
    };

    template <class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
    class ArrayLH
    {
    public:
        void Resize(UPInt newSize) { Data.Resize(newSize); }
        T& operator[](UPInt index) { return Data.Data[index]; }

        ArrayData<T, AllocatorLH<T, SID>, SizePolicy> Data;
    };

    class StringLH
    {
    public:
        StringLH();

        void* pData;
    };

    namespace Render
    {
        class Texture;
        template <class T>
        class Matrix2x4;

        class ImageUpdateSync
        {
        public:
            virtual ~ImageUpdateSync();
        };

        enum ImageFormat
        {
            Image_None
        };

        template <class T>
        class Size
        {
        public:
            Size() {}
            Size(const Size& sz) { SetSize(sz.Width, sz.Height); }
            void SetSize(T w, T h) { Width = w; Height = h; }

            T Width, Height;
        };

        class ImageBase : public RefCountImplCore
        {
        public:
            virtual void AddRef();
            virtual void Release();
        };

        class Image : public ImageBase
        {
        public:
            Image(ImageUpdateSync* sync = 0) : pUpdateSync(sync), pInverseMatrix(0) {}
            virtual ~Image();

            AtomicPtr<Texture> pTexture;
            ImageUpdateSync* pUpdateSync;
            Matrix2x4<float>* pInverseMatrix;
        };

        // The game's MemoryBufferImage vftable (Scaleform_Render_MemoryBufferImage_vftable) has no symbol-map name,
        // so the ctor stores it by hand.
        class __declspec(novtable) MemoryBufferImage : public Image
        {
        public:
            MemoryBufferImage(ImageFormat format, const Size<unsigned long>& size, unsigned use, ImageUpdateSync* sync, const unsigned char* data, UPInt dataSize);

            ImageFormat Format;
            Size<unsigned long> Size;
            unsigned Use;
            ArrayLH<unsigned char, 2, ArrayDefaultPolicy> FileData;
            StringLH FilePath;
        };

        // src: PC_PDB_2019 0x142423350
        MemoryBufferImage::MemoryBufferImage(ImageFormat format, const Render::Size<unsigned long>& size, unsigned use, ImageUpdateSync* sync, const unsigned char* data, UPInt dataSize)
            : Image(sync), Format(format), Size((*reinterpret_cast<const void* const**>(this) = Scaleform_Render_MemoryBufferImage_vftable, size)), Use(use)
        {
            FileData.Resize(dataSize);
            memcpy(&FileData[0], data, dataSize);
        }
    }
}
}   // namespace ns_Scaleform_Render_MemoryBufferImage_ctor_uchar
