#include "f4_common.h"

// src: PC_PDB_2019 0x14225bd00 (function name, parameter names, locals bounds and argv)
// src: PDB 1.10.155 (class, struct, union, enumeration, member, method and enumerator names, layouts and template arguments of the stand-in types; the gaps are named by offset)
namespace Scaleform
{
    // src: PDB 1.10.155 (the rounding helper of the algorithm namespace)
    namespace Alg
    {
        template <typename T>
        inline int IRound(const T a)
        {
            return (a > 0.0) ? static_cast<int>(a + 0.5) : static_cast<int>(a - 0.5);
        }
    }

    namespace Render
    {
        // src: PDB 1.10.155 (class template Rect, its data base, the constructors, SetRect, the conversion to another element type, Width, Height)
        template <class T>
        class RectData
        {
        public:
            T x1;
            T y1;
            T x2;
            T y2;
        };

        template <>
        class RectData<float>
        {
        public:
            __declspec(align(16)) float x1;
            float y1;
            float x2;
            float y2;
        };

        template <class T>
        class Rect : public RectData<T>
        {
        public:
            using RectData<T>::x1;
            using RectData<T>::y1;
            using RectData<T>::x2;
            using RectData<T>::y2;

            Rect() { SetRect(0, 0, 0, 0); }
            Rect(const Rect& rc) { SetRect(rc); }
            Rect(T left, T top, T right, T bottom) { SetRect(left, top, right, bottom); }

            void SetRect(T l, T t, T r, T b)
            {
                x1 = l;
                y1 = t;
                x2 = r;
                y2 = b;
            }
            void SetRect(const Rect& rc) { SetRect(rc.x1, rc.y1, rc.x2, rc.y2); }

            template <class Other>
            operator Rect<Other>() const
            {
                return Rect<Other>(static_cast<Other>(x1), static_cast<Other>(y1), static_cast<Other>(x2), static_cast<Other>(y2));
            }

            T Width() const { return x2 - x1; }
            T Height() const { return y2 - y1; }
        };

        typedef Rect<float> RectF;

        // src: PDB 1.10.155 (twips and pixels, float and rectangle forms)
        inline float TwipsToPixels(float x) { return x * 0.05f; }
        inline float PixelsToTwips(float x) { return x * 20.0f; }

        inline RectF PixelsToTwips(const RectF& x)
        {
            return RectF(PixelsToTwips(x.x1), PixelsToTwips(x.y1), PixelsToTwips(x.x2), PixelsToTwips(x.y2));
        }

        // src: PDB 1.10.155 (class, the filter data)
        class Filter;

        // src: PDB 1.10.155 (class, CalcFilterRect)
        class DrawableImage
        {
        public:
            static void CalcFilterRect(RectF* result, const Rect<long>& sourceRect, Filter* filter);
        };
    }

    namespace GFx
    {
        class ASStringManager;

        // src: PDB 1.10.155 (struct, members, AddRef, Release, ReleaseNode)
        struct ASStringNode
        {
            void AddRef() { ++RefCount; }
            void Release()
            {
                if (--RefCount == 0)
                {
                    ReleaseNode();
                }
            }
            void ReleaseNode();

            const char* pData;
            ASStringManager* pManager;
            ASStringNode* pLower;
            unsigned long RefCount;
            unsigned long HashFlags;
            unsigned int Size;
        };

        // src: PDB 1.10.155 (struct, member pNode)
        struct ASStringNodeHolder
        {
            ASStringNodeHolder(ASStringNode* node = 0) : pNode(node) {}

            ASStringNode* pNode;
        };

        // src: PDB 1.10.155 (class, base, GetNode)
        class ASConstString : protected ASStringNodeHolder
        {
        public:
            explicit ASConstString(ASStringNode* node) : ASStringNodeHolder(node) {}

            ASStringNode* GetNode() const { return pNode; }
        };

        // src: PDB 1.10.155 (class, base, the constructors from a node and from another string, the destructor)
        class ASString : public ASConstString
        {
        public:
            explicit ASString(ASStringNode* node) : ASConstString(node) { pNode->AddRef(); }
            ASString(const ASString& other) : ASConstString(other.pNode) { pNode->AddRef(); }
            ~ASString() { pNode->Release(); }
        };

        namespace AS3
        {
            class Object;
            class Traits;
            class Class;

            template <int Id>
            class RefCountCollector;

            // src: PDB 1.10.155 (class template, base, member RefCount, the first three virtual slots); the collector links before the count are one gap
            template <int Id>
            class RefCountBaseGC
            {
            public:
                virtual void ForEachChild_GC(RefCountCollector<Id>*, void (*)(RefCountCollector<Id>*, const RefCountBaseGC<Id>**)) const = 0;
                virtual ~RefCountBaseGC();
                virtual void Finalize_GC();

            private:
                unsigned char unknown008[0x18];
                mutable unsigned long RefCount;
            };

            // src: PDB 1.10.155 (class, base)
            class GASRefCountBase : public RefCountBaseGC<328>
            {
            };

            // src: PDB 1.10.155 (class template, member pObject, GetPtr, the pointer access, the conversion to the pointer)
            template <class T>
            class SPtr
            {
            public:
                T* GetPtr() const { return pObject; }
                operator T*() const { return pObject; }
                T* operator->() const { return pObject; }

                T* pObject;
            };

            // src: PDB 1.10.155 (class, members Flags, Bonus and value, the constructor from nothing, the destructor, the kind
            // enumerators, GetKind, the weak-reference and kind helpers, Release, ReleaseInternal, ReleaseWeakRef, SetNumber)
            class Value
            {
            public:
                enum KindType
                {
                    kUndefined = 0,
                    kNumber = 4,
                    kClassTraits = 9
                };

                Value() : Flags(0), Bonus() {}
                ~Value() { Release(); }

                // the kind lives in the low five flag bits (a literal, the PDB lacks the mask enumerator)
                KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }

                void SetNumber(double v);

            private:
                // src: PDB 1.10.155 (union Extra, member pWeakProxy)
                union Extra
                {
                    Extra() : pWeakProxy(0) {}
                    void* pWeakProxy;
                };

                // src: PDB 1.10.155 (unions V1U and V2U, struct VStruct, union VU)
                union V1U
                {
                    ASStringNode* VStr;
                    Object* VObj;
                };

                union V2U
                {
                    Object* VObj;
                    const Traits* pTraits;
                };

                struct VStruct
                {
                    V1U _1;
                    V2U _2;
                };

                union VU
                {
                    VU() {}

                    double VNumber;
                    VStruct VS;
                };

                bool IsRefCounted() const { return GetKind() > kClassTraits; }
                bool IsWeakRef() const { return (Flags & 0x200) != 0; }

                void ReleaseInternal();
                void ReleaseWeakRef();

                void Release()
                {
                    if (IsRefCounted())
                    {
                        if (IsWeakRef())
                            ReleaseWeakRef();
                        else
                            ReleaseInternal();
                    }
                }

                unsigned long Flags;
                Extra Bonus;
                VU value;
            };

            // src: PDB 1.10.155 (class, ThrowArgumentError (called as ThrowArgumentError, the map has no name for it)); the members are gaps
            class VM
            {
            public:
                // src: PDB 1.10.155 (enumeration, the null pointer and invalid argument errors)
                enum ErrorID
                {
                    eNullPointerError = 0x7d7,
                    eArgumentError = 0x7df
                };

                // src: PDB 1.10.155 (class, members ID and Message, the constructor)
                class Error
                {
                public:
                    Error(ErrorID id, VM& vm);

                    ErrorID ID;
                    ASString Message;
                };

                void ThrowArgumentError(const Error& e);

            private:
                unsigned char unknown000[0x2d0];
            };

            // src: PDB 1.10.155 (class, base, member pVM, GetVM); the members before it are one gap
            class Traits : public GASRefCountBase
            {
            public:
                VM& GetVM() const { return *pVM; }

            private:
                unsigned char unknown028[0x58];
                VM* pVM;
            };

            // src: PDB 1.10.155 (class, base, member pTraits, GetVM); the dynamic attributes and the user data pointer are one gap
            class Object : public GASRefCountBase
            {
            public:
                VM& GetVM() const { return pTraits.GetPtr()->GetVM(); }

                SPtr<Traits> pTraits;

            private:
                unsigned char unknown030[0x10];
            };

            // src: PDB 1.10.155 (class, base, the members after the base are one gap)
            class Class : public Object
            {
            private:
                unsigned char unknown040[0x10];
            };

            // src: PDB 1.10.155 (class, base, members RectangleClass, _constructInstance, ConstructInstance); the members between the base and
            // RectangleClass are one gap (ConstructInstance is the library's template wrapper, the PDB lists _constructInstance)
            class ASVM : public VM
            {
            public:
                template <class T>
                bool ConstructInstance(SPtr<T>& pobj, Object* classObj, unsigned argc = 0, const Value* argv = 0)
                {
                    return _constructInstance(reinterpret_cast<SPtr<Object>&>(pobj), classObj, argc, argv);
                }

                unsigned char unknown2d0[0xc8];
                SPtr<Class> RectangleClass;

            private:
                bool _constructInstance(SPtr<Object>& pobj, Object* classObj, unsigned argc, const Value* argv);
            };

            namespace Instances
            {
                namespace fl
                {
                    // src: PDB 1.10.155 (class, base)
                    class Object : public AS3::Object
                    {
                    };
                }

                namespace fl_geom
                {
                    // src: PDB 1.10.155 (class, base, members height, width, x, y, GetX, GetY, GetWidth, GetHeight)
                    class Rectangle : public fl::Object
                    {
                    public:
                        double GetX() const { return x; }
                        double GetY() const { return y; }
                        double GetWidth() const { return width; }
                        double GetHeight() const { return height; }

                        double height;
                        double width;
                        double x;
                        double y;
                    };
                }

                namespace fl_filters
                {
                    // src: PDB 1.10.155 (class, base, member FilterData, GetFilterData)
                    class BitmapFilter : public fl::Object
                    {
                    public:
                        Render::Filter* GetFilterData() const { return FilterData; }

                        Render::Filter* FilterData;
                    };
                }

                namespace fl_display
                {
                    // src: PDB 1.10.155 (class, base, RectangleToRect, getDrawableImageFromBitmapData, generateFilterRect)
                    class BitmapData : public fl::Object
                    {
                    public:
                        Render::Rect<long> RectangleToRect(const fl_geom::Rectangle& rect)
                        {
                            return Render::Rect<long>(static_cast<long>(rect.GetX()), static_cast<long>(rect.GetY()),
                                                      static_cast<long>(rect.GetX() + rect.GetWidth()),
                                                      static_cast<long>(rect.GetY() + rect.GetHeight()));
                        }

                        Render::DrawableImage* getDrawableImageFromBitmapData(BitmapData* bitmapData);
                        void generateFilterRect(SPtr<fl_geom::Rectangle>& result, fl_geom::Rectangle* sourceRect, fl_filters::BitmapFilter* filter);
                    };

                    // written after the Scaleform GFx 4.3 source: a missing source rectangle, filter or drawable image is an argument error; the
                    // source rectangle (whole pixels) is taken in twips to the drawable image's filter-rectangle calculation, and the resulting
                    // rectangle comes back in rounded pixels as x, y, width and height into a new flash.geom.Rectangle built through the
                    // VM's Rectangle class
                    void BitmapData::generateFilterRect(SPtr<fl_geom::Rectangle>& result, fl_geom::Rectangle* sourceRect, fl_filters::BitmapFilter* filter)
                    {
                        if (!sourceRect)
                            return GetVM().ThrowArgumentError(VM::Error(VM::eNullPointerError, GetVM()));

                        if (!filter)
                            return GetVM().ThrowArgumentError(VM::Error(VM::eNullPointerError, GetVM()));

                        Render::DrawableImage* image = getDrawableImageFromBitmapData(this);
                        if (!image)
                            return GetVM().ThrowArgumentError(VM::Error(VM::eArgumentError, GetVM()));

                        Render::RectF bounds;
                        Render::RectF inputBounds = RectangleToRect(*sourceRect);
                        image->CalcFilterRect(&bounds, Render::PixelsToTwips(inputBounds), filter->GetFilterData());

                        Value argv[4];
                        argv[0].SetNumber(Alg::IRound(Render::TwipsToPixels(bounds.x1)));
                        argv[1].SetNumber(Alg::IRound(Render::TwipsToPixels(bounds.y1)));
                        argv[2].SetNumber(Alg::IRound(Render::TwipsToPixels(bounds.Width())));
                        argv[3].SetNumber(Alg::IRound(Render::TwipsToPixels(bounds.Height())));

                        ASVM& asvm = static_cast<ASVM&>(GetVM());
                        asvm.ConstructInstance(result, asvm.RectangleClass, 4, argv);
                    }
                }
            }
        }
    }
}
