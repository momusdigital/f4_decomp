#include "f4_common.h"

// VectorUIntPixelProvider vftable (no symbol-map name)
extern const void* const Scaleform_GFx_AS3_AS3Vectoruint_DIPixelProvider_vftable[];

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
                    eRangeError = 1506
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
                void ThrowRangeError(const Error& e);
            };

            void Scaleform_GFx_AS3_VM_ThrowArgumentError(VM* vm, const VM::Error& e);
            void Scaleform_GFx_AS3_VM_ThrowError(VM* vm, const VM::Error& e);
            inline void VM::ThrowArgumentError(const Error& e) { Scaleform_GFx_AS3_VM_ThrowArgumentError(this, e); }
            inline void VM::ThrowRangeError(const Error& e) { Scaleform_GFx_AS3_VM_ThrowError(this, e); }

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

                namespace fl_vec
                {
                    class Vector_uint : public fl::Object
                    {
                    public:
                        unsigned long GetLength();
                    };
                }

                namespace fl_vec
                {
                    // the game calls the Vector length getter at this (unnamed) address
                    void Scaleform_GFx_AS3_Instances_fl_vec_Vector_uint_lengthGet_ulong(Vector_uint* self, unsigned long& result);
                    inline unsigned long Vector_uint::GetLength() { unsigned long r; Scaleform_GFx_AS3_Instances_fl_vec_Vector_uint_lengthGet_ulong(this, r); return r; }
                }

                namespace fl_display
                {
                    class VectorUIntPixelProvider : public Render::DIPixelProvider
                    {
                    public:
                        VectorUIntPixelProvider(fl_vec::Vector_uint& v) : Position(0), Vec(v) { vfptr = Scaleform_GFx_AS3_AS3Vectoruint_DIPixelProvider_vftable; }

                        fl_vec::Vector_uint& GetVector() const { return Vec; }

                        unsigned Position;
                        fl_vec::Vector_uint& Vec;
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
                        void setVector(const Value& result, fl_geom::Rectangle* rect, fl_vec::Vector_uint* inputVector);
                        Render::DrawableImage* getDrawableImageFromBitmapData(BitmapData* bmp);
                    };

                    // src: PC_PDB_2019 0x142263340
                    void BitmapData::setVector(const Value& result, fl_geom::Rectangle* rect, fl_vec::Vector_uint* inputVector)
                    {
                        if (!rect)
                        {
                            VM& vm = GetVM();
                            return vm.ThrowArgumentError(VM::Error(VM::eNullArgumentError, vm));
                        }
                        if (!inputVector)
                        {
                            VM& vm = GetVM();
                            return vm.ThrowArgumentError(VM::Error(VM::eNullArgumentError, vm));
                        }
                        VectorUIntPixelProvider pixelProvider(*inputVector);
                        Render::DrawableImage* image = getDrawableImageFromBitmapData(this);
                        if (!image)
                            return GetVM().ThrowArgumentError(VM::Error(VM::eInvalidBitmapData, GetVM()));
                        if (!image->SetPixels(RectangleToRect(*rect), pixelProvider))
                        {
                            if (inputVector->GetLength() < pixelProvider.GetVector().GetLength())
                                return GetVM().ThrowRangeError(VM::Error(VM::eRangeError, GetVM()));
                        }
                    }
                }
            }
        }
    }
}
