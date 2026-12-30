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
            T Width() const { return this->x2 - this->x1; }
            T Height() const { return this->y2 - this->y1; }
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
            DIPixelProvider() {}
            DIPixelProvider(const void* const* vt) : vfptr(vt) {}
            const void* const* vfptr;
        };

        class DrawableImage
        {
        public:
            bool GetPixels(DIPixelProvider& provider, const Rect<long>& rect);
        };
    }

    namespace GFx
    {
        namespace AS3
        {
            class Value
            {
            public:
                static const Value& GetUndefined();
            };

            class Object;

            template <int Stat>
            class RefCountBaseGC
            {
            public:
                void Release()
                {
                    if ((RefCount & 0x3FFFFF) != 0)
                    {
                        --RefCount;
                        ReleaseInternal();
                    }
                }

                virtual ~RefCountBaseGC();

            private:
                void ReleaseInternal() const;

            public:
                void* unk08[3];
                unsigned RefCount;
            };

            // AS3 smart pointer: a set low bit marks a pointer that holds no reference
            template <class T>
            class SPtr
            {
            public:
                __forceinline SPtr& operator=(T* p)
                {
                    if (p != pObject)
                    {
                        Release();
                        pObject = p;
                    }
                    return *this;
                }
                T* operator->() const { return pObject; }
                T& operator*() const { return *pObject; }

            private:
                void Release()
                {
                    if (pObject)
                    {
                        if ((UPInt)pObject & 1)
                            pObject = (T*)((UPInt)pObject - 1);
                        else
                            pObject->Release();
                    }
                }

            public:
                T* pObject;
            };

            class CheckResult
            {
            public:
                CheckResult(bool r) : Result(r) {}
                operator bool() const { return Result; }

                bool Result;
            };

            class VM
            {
            public:
                template <class T>
                CheckResult ConstructBuiltinObject(SPtr<T>& pobj, const char* name, unsigned argc = 0, const Value* argv = 0)
                {
                    return constructBuiltinObject(reinterpret_cast<SPtr<Object>&>(pobj), name, argc, argv);
                }

            private:
                CheckResult constructBuiltinObject(SPtr<Object>& pobj, const char* name, unsigned argc, const Value* argv);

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
                    class Object : public RefCountBaseGC<328>
                    {
                    public:

                        Traits& GetTraits() const { return *pTraits; }
                        VM& GetVM() const { return GetTraits().GetVM(); }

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
                        void lengthSet(const Value& result, unsigned long value);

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
                        ByteArrayPixelProvider(fl_utils::ByteArray& ba) : DIPixelProvider(Scaleform_GFx_AS3_AS3ByteArray_DIPixelProvider_vftable), BA(ba) {}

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
                        void getPixels(SPtr<fl_utils::ByteArray>& result, fl_geom::Rectangle* rect);
                        Render::DrawableImage* getDrawableImageFromBitmapData(BitmapData* bmp);
                    };

                    // src: PC_PDB_2019 0x14225ced0
                    void BitmapData::getPixels(SPtr<fl_utils::ByteArray>& result, fl_geom::Rectangle* rect)
                    {
                        if (!rect)
                        {
                            VM& vm = GetVM();
                            return vm.ThrowArgumentError(VM::Error(VM::eNullArgumentError, vm));
                        }
                        Render::DrawableImage* image = getDrawableImageFromBitmapData(this);
                        if (!image)
                            return GetVM().ThrowArgumentError(VM::Error(VM::eInvalidBitmapData, GetVM()));
                        Render::Rect<long> r = RectangleToRect(*rect);
                        if (r.Width() == 0 || r.Height() == 0)
                            return;
                        if (!GetVM().ConstructBuiltinObject(result, "flash.utils.ByteArray"))
                        {
                            result = 0;
                            return;
                        }
                        fl_utils::ByteArray* ba = result.pObject;
                        ba->lengthSet(Value::GetUndefined(), r.Width() * r.Height() * 4);
                        ByteArrayPixelProvider provider(*result);
                        image->GetPixels(provider, r);
                    }
                }
            }
        }
    }
}
