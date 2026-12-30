#include "f4_common.h"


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

        template <class T>
        class Point
        {
        public:
            Point(T x_, T y_) : x(x_), y(y_) {}

            T x, y;
        };

        class DrawableImage
        {
        public:
            void Merge(DrawableImage* source, const Rect<long>& sourceRect, const Point<long>& destPoint,
                       unsigned redMult, unsigned greenMult, unsigned blueMult, unsigned alphaMult);
        };
    }

    namespace GFx
    {
        namespace AS3
        {
            class Object;

            class CheckResult
            {
            public:
                CheckResult(bool r) : Result(r) {}
                operator bool() const { return Result; }

                bool Result;
            };

            class Value
            {
            public:
                CheckResult Convert2UInt32(unsigned long& result) const;
                Object* GetObject() const { return value.VObj; }

                unsigned long Flags;
                void* Bonus;
                union VU
                {
                    Object* VObj;
                    double VNumber;
                } value;
                void* value2;
            };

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

                namespace fl_geom
                {
                    class Point : public fl::Object
                    {
                    public:
                        double x;
                        double y;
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
                        void merge(Value& result, unsigned argc, const Value* const argv);
                        Render::DrawableImage* getDrawableImageFromBitmapData(BitmapData* bmp);
                    };

                    // src: PC_PDB_2019 0x142260620
                    void BitmapData::merge(Value& result, unsigned argc, const Value* const argv)
                    {
                        if (argc != 7)
                            return;
                        BitmapData* sourceBitmapData = (BitmapData*)argv[0].GetObject();
                        fl_geom::Rectangle* sourceRect = (fl_geom::Rectangle*)argv[1].GetObject();
                        fl_geom::Point* destPoint = (fl_geom::Point*)argv[2].GetObject();
                        Render::DrawableImage* dst = getDrawableImageFromBitmapData(this);
                        Render::DrawableImage* src = getDrawableImageFromBitmapData(sourceBitmapData);
                        if (!src || !dst)
                            return GetVM().ThrowArgumentError(VM::Error(VM::eInvalidBitmapData, GetVM()));
                        unsigned long multipliers[4];
                        for (unsigned i = 0; i < 4; ++i)
                            argv[i + 3].Convert2UInt32(multipliers[i]);
                        dst->Merge(src, RectangleToRect(*sourceRect), Render::Point<long>((long)destPoint->x, (long)destPoint->y),
                                   multipliers[0], multipliers[1], multipliers[2], multipliers[3]);
                    }
                }
            }
        }
    }
}
