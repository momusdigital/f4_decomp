#include "f4_common.h"

// ByteArrayPixelProvider vftable (no symbol-map name)
extern const void* const Scaleform_GFx_AS3_AS3ByteArray_DIPixelProvider_vftable[];

namespace Scaleform
{
    typedef unsigned __int64 UPInt;

    namespace GFx
    {
        struct ASStringNode
        {
            void ReleaseNode();

            void* pData;
            void* pManager;
            ASStringNode* pNextAlloc;
            unsigned RefCount;
            unsigned HashFlags;
            unsigned Size;

            void Release()
            {
                if (--RefCount == 0)
                    ReleaseNode();
            }
        };

        class ASString
        {
        public:
            ~ASString() { pNode->Release(); }

            ASStringNode* pNode;
        };
    }

    namespace Render
    {
        template <class T>
        struct RectData
        {
            T x1, y1, x2, y2;
        };

        template <class T>
        class Rect : public RectData<T>
        {
        public:
            Rect(T left, T top, T right, T bottom)
            {
                this->x1 = left;
                this->y1 = top;
                this->x2 = right;
                this->y2 = bottom;
            }
        };

        class Color
        {
        public:
            Color(unsigned raw) : Raw(raw) {}
            Color(const Color& c) : Raw(c.Raw) {}

            unsigned Raw;
        };

        class DIPixelProvider
        {
        public:
            const void* const* vfptr;
        };

        class DrawableImage
        {
        public:
            bool SetPixels(const Rect<long>& rect, DIPixelProvider& provider);
        };
    }

    namespace GFx
    {
        namespace AS3
        {
            class Value;

            class VM
            {
            public:
                enum ErrorID
                {
                    eNullArgumentError = 2007,
                    eInvalidBitmapData = 2015,
                    eEOFError = 2030
                };

                class Error
                {
                public:
                    Error(ErrorID id, VM& vm);

                    int ID;
                    ASString Message;
                };

                // VM::ThrowError (no symbol-map name)
                void ThrowArgumentError(const Error& e);
                void ThrowEOFError(const Error& e);
            };

            void Scaleform_GFx_AS3_VM_ThrowArgumentError(VM* vm, const VM::Error& e);
            void Scaleform_GFx_AS3_VM_ThrowError(VM* vm, const VM::Error& e);
            inline void VM::ThrowArgumentError(const Error& e) { Scaleform_GFx_AS3_VM_ThrowArgumentError(this, e); }
            inline void VM::ThrowEOFError(const Error& e) { Scaleform_GFx_AS3_VM_ThrowError(this, e); }

            class Traits
            {
            public:
                VM& GetVM() const { return *pVM; }

                char unk00[0x80];
                VM* pVM;
            };

            namespace Instances
            {
                namespace fl
                {
                    class Object
                    {
                    public:
                        virtual ~Object();

                        Traits& GetTraits() const { return *pTraits; }
                        VM& GetVM() const { return GetTraits().GetVM(); }

                        void* unk08[4];
                        Traits* pTraits;
                        void* unk30[2];
                    };
                }

                namespace fl_geom
                {
                    class Rectangle : public fl::Object
                    {
                    public:
                        double height;
                        double width;
                        double x;
                        double y;
                    };
                }

                namespace fl_utils
                {
                    class ByteArray : public fl::Object
                    {
                    public:
                        unsigned GetLength() const { return Length; }

                        unsigned Flags40;
                        unsigned long Position;
                        unsigned long Length;
                        void* Data[3];
                    };
                }

                namespace fl_display
                {
                    class ByteArrayPixelProvider : public Render::DIPixelProvider
                    {
                    public:
                        ByteArrayPixelProvider(fl_utils::ByteArray& ba) : BA(ba) { vfptr = Scaleform_GFx_AS3_AS3ByteArray_DIPixelProvider_vftable; }

                        fl_utils::ByteArray& GetByteArray() const { return BA; }

                        fl_utils::ByteArray& BA;
                    };
                }

                namespace fl_display
                {
                    inline Render::Rect<long> RectangleToRect(const fl_geom::Rectangle& r)
                    {
                        return Render::Rect<long>((long)r.x, (long)r.y, (long)(r.x + r.width), (long)(r.y + r.height));
                    }

                    class BitmapData : public fl::Object
                    {
                    public:
                        void setPixels(const Value& result, fl_geom::Rectangle* rect, fl_utils::ByteArray* inputByteArray);
                        Render::DrawableImage* getDrawableImageFromBitmapData(BitmapData* bmp);
                    };

                    // src: PC_PDB_2019 0x142263200
                    void BitmapData::setPixels(const Value& result, fl_geom::Rectangle* rect, fl_utils::ByteArray* inputByteArray)
                    {
                        if (!rect)
                        {
                            VM& vm = GetVM();
                            return vm.ThrowArgumentError(VM::Error(VM::eNullArgumentError, vm));
                        }
                        if (!inputByteArray)
                        {
                            VM& vm = GetVM();
                            return vm.ThrowArgumentError(VM::Error(VM::eNullArgumentError, vm));
                        }
                        ByteArrayPixelProvider pixelProvider(*inputByteArray);
                        Render::DrawableImage* image = getDrawableImageFromBitmapData(this);
                        if (!image)
                            return GetVM().ThrowArgumentError(VM::Error(VM::eInvalidBitmapData, GetVM()));
                        if (!image->SetPixels(RectangleToRect(*rect), pixelProvider) && inputByteArray->GetLength() < pixelProvider.GetByteArray().GetLength())
                            return GetVM().ThrowEOFError(VM::Error(VM::eEOFError, GetVM()));
                    }
                }
            }
        }
    }
}
