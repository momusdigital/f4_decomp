// Functions of Scaleform/render/Render_Gradients in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>

// @f4 0x142366890  Scaleform/render/Render_Gradients.cpp:412
// Scaleform::Render::GradientImage vftable
extern const void* const Scaleform_Render_GradientImage_vftable[];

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

    class RefCountVImpl : public RefCountImplCore
    {
    public:
        void AddRef();
        void Release();
    };

    template <class C>
    class Ptr
    {
    public:
        Ptr(C* p) { if (p) p->AddRef(); pObject = p; }

        C* pObject;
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
            Size(T w, T h) : Width(w), Height(h) {}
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

        class PrimitiveFillManager;
        struct GradientRecord;

        enum GradientType
        {
            GradientLinear,
            GradientRadial,
            GradientFocalPoint
        };

        class GradientData : public RefCountVImpl
        {
        public:
            GradientType GetType() const { return (GradientType)Type; }
            unsigned CalcImageSize() const;

            bool LinearRGB;
            unsigned char Type;
            unsigned short RecordCount;
            GradientRecord* pRecords;
            float FocalRatio;
            const GradientData* pMorphTo;
        };

        // The game's GradientImage vftable (Scaleform_Render_GradientImage_vftable) has no symbol-map name,
        // so the ctor stores it by hand.
        class __declspec(novtable) GradientImage : public Image
        {
        public:
            GradientImage(PrimitiveFillManager* mng, GradientData* data, float morphRatio);

            PrimitiveFillManager* pManager;
            Ptr<GradientData> pData;
            Render::Size<unsigned long> Size;
            float MorphRatio;
        };

        // src: PC_PDB_2019 0x142366890
        GradientImage::GradientImage(PrimitiveFillManager* mng, GradientData* data, float morphRatio)
            : pManager(mng), pData((*reinterpret_cast<const void* const**>(this) = Scaleform_Render_GradientImage_vftable, data)), Size(1, 1), MorphRatio(morphRatio)
        {
            if (data)
            {
                if (data->GetType() == GradientLinear)
                    Size.SetSize(256, 1);
                else
                    Size.Width = Size.Height = data->CalcImageSize();
            }
        }    }
}
