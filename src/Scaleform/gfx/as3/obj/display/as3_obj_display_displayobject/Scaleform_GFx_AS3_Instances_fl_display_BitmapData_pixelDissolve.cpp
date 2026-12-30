#include "f4_common.h"

// src: PC_PDB_2019 0x1422618d0 (function name, parameter names)
// src: PDB 1.10.155 (class, struct, union, enumeration, member, method and enumerator names, layouts and template arguments of the stand-in types; the gaps are named by offset)
namespace Scaleform
{
    namespace Render
    {
        // src: PDB 1.10.155 (class template, members x and y, the constructor)
        template <class T>
        class Point
        {
        public:
            Point(T px, T py) : x(px), y(py) {}

            T x;
            T y;
        };

        // src: PDB 1.10.155 (struct template, members x1, y1, x2, y2)
        template <class T>
        struct RectData
        {
            T x1;
            T y1;
            T x2;
            T y2;
        };

        // src: PDB 1.10.155 (class template, base, the constructor from four values)
        template <class T>
        class Rect : public RectData<T>
        {
        public:
            Rect(T ax1, T ay1, T ax2, T ay2)
            {
                this->x1 = ax1;
                this->y1 = ay1;
                this->x2 = ax2;
                this->y2 = ay2;
            }
        };

        // src: PDB 1.10.155 (class, struct Rgb32, members Channels and Raw (one union), the constructors from a raw value and from another color)
        class Color
        {
        public:
            struct Rgb32
            {
                unsigned char Blue;
                unsigned char Green;
                unsigned char Red;
                unsigned char Alpha;
            };

            Color(unsigned long raw) : Raw(raw) {}
            Color(const Color& other) : Raw(other.Raw) {}

            union
            {
                Rgb32 Channels;
                unsigned long Raw;
            };
        };

        // src: PDB 1.10.155 (class, PixelDissolve)
        class DrawableImage
        {
        public:
            unsigned int PixelDissolve(DrawableImage* sourceImage, const Rect<long>& sourceRect, const Point<long>& destPoint,
                                       unsigned int randomSeed, unsigned int numPixels, Color fillColor);
        };
    }

    namespace GFx
    {
        class ASStringManager;
        class ASString;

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

            // src: PDB 1.10.155 (class template, member pObject, GetPtr)
            template <class T>
            class SPtr
            {
            public:
                T* GetPtr() const { return pObject; }

                T* pObject;
            };

            // src: PDB 1.10.155 (class, ThrowArgumentError (called as ThrowArgumentError, the map has no name for it)); the members are gaps
            class VM
            {
            public:
                // src: PDB 1.10.155 (enumeration, the argument errors)
                enum ErrorID
                {
                    eNullPointerError = 0x7d7,
                    eArgumentError = 0x7df,
                    eMustBeNonNegative = 0x7eb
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

            namespace Instances
            {
                namespace fl_geom
                {
                    // src: PDB 1.10.155 (class, base, members x and y): the ActionScript Point
                    class Point : public Object
                    {
                    public:
                        double x;
                        double y;
                    };

                    // src: PDB 1.10.155 (class, base, members height, width, x and y): the ActionScript Rectangle
                    class Rectangle : public Object
                    {
                    public:
                        double height;
                        double width;
                        double x;
                        double y;
                    };
                }

                namespace fl_display
                {
                    // src: PDB 1.10.155 (class, base, the members after the object are one gap, RectangleToRect, PointToPoint,
                    // getDrawableImageFromBitmapData, pixelDissolve)
                    class BitmapData : public Object
                    {
                    public:
                        Render::Rect<long> RectangleToRect(const fl_geom::Rectangle& rect)
                        {
                            return Render::Rect<long>(static_cast<long>(rect.x), static_cast<long>(rect.y),
                                                      static_cast<long>(rect.x + rect.width), static_cast<long>(rect.y + rect.height));
                        }

                        Render::Point<long> PointToPoint(const fl_geom::Point& pt)
                        {
                            return Render::Point<long>(static_cast<long>(pt.x), static_cast<long>(pt.y));
                        }

                        Render::DrawableImage* getDrawableImageFromBitmapData(BitmapData* bitmapData);

                        void pixelDissolve(long& result, BitmapData* sourceBitmapData, fl_geom::Rectangle* sourceRect,
                                           fl_geom::Point* destPoint, long randomSeed, long numPixels, unsigned long fillColor);

                    private:
                        unsigned char unknown040[0x28];
                    };

                    // written after the Scaleform GFx 4.3 source: the three object arguments must not be null and the pixel count
                    // must not be negative; both bitmaps must have a drawable image; then the dissolve runs from the source image's
                    // rectangle to the destination point and its count of changed pixels is the result
                    void BitmapData::pixelDissolve(long& result, BitmapData* sourceBitmapData, fl_geom::Rectangle* sourceRect,
                                                   fl_geom::Point* destPoint, long randomSeed, long numPixels, unsigned long fillColor)
                    {
                        if (!sourceBitmapData)
                            return GetVM().ThrowArgumentError(VM::Error(VM::eNullPointerError, GetVM()));

                        if (!sourceRect)
                            return GetVM().ThrowArgumentError(VM::Error(VM::eNullPointerError, GetVM()));

                        if (!destPoint)
                            return GetVM().ThrowArgumentError(VM::Error(VM::eNullPointerError, GetVM()));

                        if (numPixels < 0)
                            return GetVM().ThrowArgumentError(VM::Error(VM::eMustBeNonNegative, GetVM()));

                        Render::DrawableImage* image = getDrawableImageFromBitmapData(this);
                        Render::DrawableImage* sourceImage = getDrawableImageFromBitmapData(sourceBitmapData);
                        if (!image || !sourceImage)
                            return GetVM().ThrowArgumentError(VM::Error(VM::eArgumentError, GetVM()));

                        result = image->PixelDissolve(sourceImage, RectangleToRect(*sourceRect), PointToPoint(*destPoint),
                                                      static_cast<unsigned int>(randomSeed), static_cast<unsigned int>(numPixels),
                                                      Render::Color(fillColor));
                    }
                }
            }
        }
    }
}
