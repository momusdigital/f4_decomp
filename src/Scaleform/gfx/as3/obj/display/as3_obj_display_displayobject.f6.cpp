// Functions of Scaleform/gfx/as3/obj/display/as3_obj_display_displayobject in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>

// @f4 0x14223fa60  Scaleform/kernel/sf_alg.h:171
namespace ns_Scaleform_Alg_QuickSortSliced_AS3 {
// src: PC_PDB_2019 0x14223fa60 (function name)
// src: PDB 1.10.155 (class, struct, union, member, method, enumerator, parameter and local names, layouts, template
// arguments)
namespace Scaleform
{
    namespace GFx
    {
        class ASStringNode;

        namespace AS3
        {
            class Object;
            class WeakProxy;

            // src: PDB 1.10.155 (class, members, the kinds and masks, the copy constructor, destructor, assignment,
            // AddRef / Release and the helpers they call): an ActionScript value; kinds above kClassTraits hold a
            // counted reference, strong or weak
            class Value
            {
            public:
                enum KindType
                {
                    kUndefined = 0,
                    kBoolean = 1,
                    kInt = 2,
                    kUInt = 3,
                    kNumber = 4,
                    kThunk = 5,
                    kMethodInd = 6,
                    kVTableInd = 7,
                    kInstanceTraits = 8,
                    kClassTraits = 9,
                    kString = 10,
                    kNamespace = 11,
                    kObject = 12,
                    kClass = 13,
                    kFunction = 14,
                    kThunkFunction = 15,
                    kThunkClosure = 0x10,
                    kVTableIndClosure = 0x11
                };

                enum
                {
                    kindMask = 0x1F,
                    weakRefMask = 0x200
                };

                union Extra
                {
                    WeakProxy* pWeakProxy;
                };

                union V1U
                {
                    ASStringNode* VStr;
                    Object* VObj;
                };

                union V2U
                {
                    Object* VObj;
                };

                struct VStruct
                {
                    V1U _1;
                    V2U _2;
                };

                union VU
                {
                    double VNumber;
                    VStruct VS;
                };

                Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value) { other.AddRef(); }
                ~Value() { Release(); }

                Value& operator=(const Value& other)
                {
                    Assign(other);
                    return *this;
                }

                void Assign(const Value& other);

                KindType GetKind() const { return static_cast<KindType>(Flags & kindMask); }
                bool IsRefCounted() const { return GetKind() > kClassTraits; }
                bool IsWeakRef() const { return (Flags & weakRefMask) != 0; }

                void AddRef() const
                {
                    if (IsRefCounted())
                    {
                        if (IsWeakRef())
                        {
                            AddRefWeakRef();
                        }
                        else
                        {
                            AddRefInternal();
                        }
                    }
                }

                void Release()
                {
                    if (IsRefCounted())
                    {
                        if (IsWeakRef())
                        {
                            ReleaseWeakRef();
                        }
                        else
                        {
                            ReleaseInternal();
                        }
                    }
                }

            private:
                void AddRefWeakRef() const;
                void AddRefInternal() const;
                void ReleaseWeakRef();
                void ReleaseInternal();

                unsigned long Flags;
                Extra Bonus;
                VU value;
            };

            namespace Instances
            {
                namespace fl_display
                {
                    // src: PDB 1.10.155 (class)
                    class MovieClip
                    {
                    public:
                        // src: PDB 1.10.155 (class)
                        class FrameScript
                        {
                        public:
                            // src: PDB 1.10.155 (struct, members, copy constructor and its parameter): a frame
                            // number and the method to run on it
                            struct Descr
                            {
                                Descr(const Descr& other) : Method(other.Method), Frame(other.Frame) {}

                                Value Method;
                                unsigned Frame;
                            };
                        };
                    };
                }
            }
        }
    }

    namespace Alg
    {
        // src: PDB 1.10.155 (function name and parameters); forced inline, as the library declares it
        template <class Element>
        __forceinline void Swap(Element& a, Element& b)
        {
            Element held(a);
            a = b;
            b = held;
        }

        template <class Sequence, class Ordering>
        void QuickSortSliced(Sequence& arr, unsigned __int64 start, unsigned __int64 end, Ordering less);

        typedef GFx::AS3::Instances::fl_display::MovieClip::FrameScript::Descr FrameDescr;

        // Sorts the elements start .. end - 1 of arr (end is exclusive) by quicksort without recursion: the larger
        // part of each split is kept on stack while the smaller is sorted, and parts of up to nine elements are
        // finished by insertion.
        template <>
        void QuickSortSliced<FrameDescr*, bool (*)(const FrameDescr&, const FrameDescr&)>(
            FrameDescr*& arr, unsigned __int64 start, unsigned __int64 end,
            bool (*less)(const FrameDescr&, const FrameDescr&))
        {
            enum
            {
                InsertionLimit = 9
            };

            if (end - start < 2)
            {
                return;
            }

            __int64 stack[80];
            __int64* pending = stack;
            __int64 low = (__int64)start;
            __int64 high = (__int64)end;

            for (;;)
            {
                __int64 span = high - low;
                __int64 left;
                __int64 right;
                __int64 centre;

                if (span > InsertionLimit)
                {
                    // the middle element is the pivot, kept at low while the part is split
                    centre = low + span / 2;
                    Swap(arr[low], arr[centre]);

                    left = low + 1;
                    right = high - 1;

                    // order the first, the pivot and the last
                    if (less(arr[right], arr[left]))
                    {
                        Swap(arr[right], arr[left]);
                    }
                    if (less(arr[low], arr[left]))
                    {
                        Swap(arr[low], arr[left]);
                    }
                    if (less(arr[right], arr[low]))
                    {
                        Swap(arr[right], arr[low]);
                    }

                    for (;;)
                    {
                        do
                        {
                            left++;
                        } while (less(arr[left], arr[low]));
                        do
                        {
                            right--;
                        } while (less(arr[low], arr[right]));

                        if (left > right)
                        {
                            break;
                        }

                        Swap(arr[left], arr[right]);
                    }

                    Swap(arr[low], arr[right]);

                    // keep the larger part for later
                    if (right - low > high - left)
                    {
                        pending[0] = low;
                        pending[1] = right;
                        low = left;
                    }
                    else
                    {
                        pending[0] = left;
                        pending[1] = high;
                        high = right;
                    }
                    pending += 2;
                }
                else
                {
                    right = low;
                    left = right + 1;

                    for (; left < high; right = left, left++)
                    {
                        for (; less(arr[right + 1], arr[right]); right--)
                        {
                            Swap(arr[right + 1], arr[right]);
                            if (right == low)
                            {
                                break;
                            }
                        }
                    }

                    if (pending > stack)
                    {
                        pending -= 2;
                        low = pending[0];
                        high = pending[1];
                    }
                    else
                    {
                        break;
                    }
                }
            }
        }
    }
}
}   // namespace ns_Scaleform_Alg_QuickSortSliced_AS3

// @f4 0x142257bb0  Scaleform/gfx/as3/obj/display/as3_obj_display_bitmapdata.cpp:373
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_BitmapData_compare {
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

        class ImageBase
        {
        public:
            virtual void vf00();
            virtual void vf08();
            virtual void vf10();
            virtual void vf18();
            virtual void vf20();
            virtual void vf28();
            virtual Rect<long> GetRect() const;
        };

        class DrawableImage
        {
        public:
            void Compare(DrawableImage* i0, DrawableImage* i1);
        };
    }

    namespace GFx
    {
        namespace AS3
        {
            class Object;

            class Value
            {
            public:
                enum KindType
                {
                    kUndefined = 0,
                    kInt = 2
                };

                KindType GetKind() const { return static_cast<KindType>(Flags & 0x1F); }
                void SetKind(KindType k) { Flags = (Flags & ~0x1F) | k; }
                bool IsRefCounted() const { return GetKind() > 9; }
                bool IsWeakRef() const { return (Flags & 0x200) != 0; }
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
                void SetSInt32Unsafe(long v)
                {
                    SetKind(kInt);
                    value = VU(v);
                }
                void SetSInt32(long v);
                void Assign(Object* v);
                Value& operator=(Object* v)
                {
                    Assign(v);
                    return *this;
                }

            private:
                void ReleaseWeakRef();
                void ReleaseInternal();

            public:
                unsigned long Flags;
                void* Bonus;
                union VU
                {
                    VU() {}
                    VU(long v) : VInt(v) {}

                    struct
                    {
                        void* p1;
                        void* p2;
                    } VS;
                    long VInt;
                };

                VU value;
            };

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
                SPtr() : pObject(0) {}
                ~SPtr() { Release(); }
                operator T*() const { return pObject; }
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

            class Object : public RefCountBaseGC<328>
            {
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
                void* Alloc() const;

                char unk00[0x80];
                VM* pVM;
            };

            namespace Instances
            {
                namespace fl
                {
                    class Object : public AS3::Object
                    {
                    public:
                        Object(Traits& t);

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

                namespace fl_display
                {
                    class BitmapData : public fl::Object
                    {
                    public:
                        void compare(Value& result, BitmapData* otherBitmapData);
                        BitmapData(Traits& t)
                            : fl::Object(t), pImageResource(0), pImage(0), pDefImpl(0), Width(0), Height(0), Transparent(true), ClearColor(0)
                        {
                        }

                        void clone(SPtr<BitmapData>& result)
                        {
                            Traits& itr = GetTraits();
                            result = new (itr.Alloc()) BitmapData(itr);
                            result->Width = Width;
                            result->Height = Height;
                            result->Transparent = Transparent;
                            result->ClearColor = ClearColor;
                        }
                        Render::DrawableImage* getDrawableImageFromBitmapData(BitmapData* bmp);

                        unsigned getWidth() const { return pImage ? pImage->GetRect().Width() : Width; }
                        unsigned getHeight() const { return pImage ? pImage->GetRect().Height() : Height; }

                        void* pImageResource;
                        Render::ImageBase* pImage;
                        void* pDefImpl;
                        unsigned Width;
                        unsigned Height;
                        bool Transparent;
                        unsigned ClearColor;
                    };

                    // src: PC_PDB_2019 0x142257bb0
                    void BitmapData::compare(Value& result, BitmapData* otherBitmapData)
                    {
                        if (!otherBitmapData)
                        {
                            VM& vm = GetVM();
                            return vm.ThrowArgumentError(VM::Error(VM::eNullArgumentError, vm));
                        }
                        unsigned ow = otherBitmapData->getWidth();
                        unsigned oh = otherBitmapData->getHeight();
                        unsigned w = getWidth();
                        unsigned h = getHeight();
                        if (w != ow)
                        {
                            result.Release();
                            result.SetSInt32Unsafe(-3);
                            return;
                        }
                        if (h != oh)
                            return result.SetSInt32(-4);
                        Render::DrawableImage* otherImage = getDrawableImageFromBitmapData(otherBitmapData);
                        SPtr<BitmapData> bitmapResult;
                        clone(bitmapResult);
                        BitmapData* bd = bitmapResult;
                        Render::DrawableImage* resultImage = getDrawableImageFromBitmapData(bd);
                        Render::DrawableImage* thisImage = getDrawableImageFromBitmapData(this);
                        if (!otherImage || !resultImage || !thisImage)
                            return GetVM().ThrowArgumentError(VM::Error(VM::eInvalidBitmapData, GetVM()));
                        resultImage->Compare(thisImage, otherImage);
                        result = bd;
                    }
                }
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_BitmapData_compare

// @f4 0x1422583e0  Scaleform/gfx/as3/obj/display/as3_obj_display_bitmapdata.cpp:436
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_BitmapData_copyPixels {
// src: PC_PDB_2019 0x1422583e0
// Scaleform/GFx/AS3/Obj/Display/AS3_Obj_Display_All.cpp

namespace Scaleform {

namespace Render {

template<class T> class Point
{
public:
    T x, y;
    Point() {}
    Point(T x0, T y0) : x(x0), y(y0) {}
    void SetPoint(T x0, T y0) { x = x0; y = y0; }
};

template<class T> class Rect
{
public:
    T v[4];  // x1, y1, x2, y2
    Rect(T l, T t, T r, T b) { v[0] = l; v[1] = t; v[2] = r; v[3] = b; }
};

class DrawableImage
{
public:
    void CopyPixels(DrawableImage* source, const Rect<long>& sourceRect, const Point<long>& destPoint,
                    DrawableImage* alphaSource, const Point<long>* alphaPoint, bool mergeAlpha);
};

} // namespace Render

namespace GFx {

class ASStringNode
{
public:
    void ReleaseNode();

    const char*   pData;      // 0x00
    void*         pManager;   // 0x08
    ASStringNode* pNextAlloc; // 0x10
    unsigned int  RefCount;   // 0x18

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

namespace AS3 {

class Value;

class VM
{
public:
    enum ErrorID
    {
        eNullPointerError    = 2007,
        eInvalidBitmapData   = 2015
    };

    class Error
    {
    public:
        Error(ErrorID id, VM& vm);

        int      ID;       // 0x00
        ASString Message;  // 0x08
    };

};

// Unbound in the symbol set: Scaleform::GFx::AS3::VM::ThrowError.
void Scaleform_GFx_AS3_VM_ThrowArgumentError(VM* vm, const VM::Error& e);

class Traits
{
public:
    void* pUnknown00;
    void* pUnknown08;
    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
    void* pUnknown28;
    void* pUnknown30;
    void* pUnknown38;
    void* pUnknown40;
    void* pUnknown48;
    void* pUnknown50;
    void* pUnknown58;
    void* pUnknown60;
    void* pUnknown68;
    void* pUnknown70;
    void* pUnknown78;
    VM*   pVM;             // 0x80
};

namespace Instances {

namespace fl {

class Object
{
public:
    void*   pVTable;     // 0x00
    void*   pRCC;        // 0x08
    void*   pNext;       // 0x10
    void*   pPrev;       // 0x18
    unsigned int RefCount; // 0x20
    Traits* pTraits;     // 0x28
    void*   pUnknown30;  // 0x30
    void*   pUnknown38;  // 0x38

    VM& GetVM() const { return *pTraits->pVM; }
};

} // namespace fl

namespace fl_geom {

class Rectangle : public fl::Object
{
public:
    double height;  // 0x40
    double width;   // 0x48
    double x;       // 0x50
    double y;       // 0x58
};

class Point : public fl::Object
{
public:
    double x;  // 0x40
    double y;  // 0x48
};

} // namespace fl_geom

namespace fl_display {

class BitmapData : public fl::Object
{
public:
    Render::DrawableImage* getDrawableImageFromBitmapData(BitmapData* bmp);

    void copyPixels(const Value& result, BitmapData* sourceBitmapData, fl_geom::Rectangle* sourceRect,
                    fl_geom::Point* destPoint, BitmapData* alphaBitmapData, fl_geom::Point* alphaPoint,
                    bool mergeAlpha);

    void* pImageResource;  // 0x40
    void* pImage;          // 0x48
    void* pDefImpl;        // 0x50
    unsigned int Width;    // 0x58
    unsigned int Height;   // 0x5C
    bool Transparent;      // 0x60
    unsigned int ClearColor; // 0x64
};

void BitmapData::copyPixels(const Value& result, BitmapData* sourceBitmapData, fl_geom::Rectangle* sourceRect,
                            fl_geom::Point* destPoint, BitmapData* alphaBitmapData, fl_geom::Point* alphaPoint,
                            bool mergeAlpha)
{
    if (!sourceBitmapData)
    {
        VM& vm = GetVM();
        Scaleform_GFx_AS3_VM_ThrowArgumentError(&vm, VM::Error(VM::eNullPointerError, vm));
        return;
    }
    if (!sourceRect)
    {
        VM& vm = GetVM();
        Scaleform_GFx_AS3_VM_ThrowArgumentError(&vm, VM::Error(VM::eNullPointerError, vm));
        return;
    }
    if (!destPoint)
    {
        VM& vm = GetVM();
        Scaleform_GFx_AS3_VM_ThrowArgumentError(&vm, VM::Error(VM::eNullPointerError, vm));
        return;
    }

    Render::DrawableImage* dest = getDrawableImageFromBitmapData(this);
    Render::DrawableImage* alpha = getDrawableImageFromBitmapData(alphaBitmapData);
    Render::DrawableImage* source = getDrawableImageFromBitmapData(sourceBitmapData);
    if (!source || !dest)
    {
        VM& vm = GetVM();
        Scaleform_GFx_AS3_VM_ThrowArgumentError(&vm, VM::Error(VM::eInvalidBitmapData, vm));
        return;
    }

    Render::Point<long> alphaPt;
    if (alphaPoint)
        alphaPt.SetPoint((long)alphaPoint->x, (long)alphaPoint->y);

    dest->CopyPixels(source,
                     Render::Rect<long>((long)sourceRect->x, (long)sourceRect->y,
                                        (long)(sourceRect->x + sourceRect->width),
                                        (long)(sourceRect->y + sourceRect->height)),
                     Render::Point<long>((long)destPoint->x, (long)destPoint->y),
                     alpha, &alphaPt, mergeAlpha);
}

} // namespace fl_display
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_BitmapData_copyPixels

// @f4 0x14225e0b0  Scaleform/gfx/as3/obj/display/as3_obj_display_bitmapdata.cpp:726
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_BitmapData_histogram {
// src: scaleform_gfx_4328/Src/GFx/AS3/Obj/Display/AS3_Obj_Display_BitmapData.cpp:723-764
// src: PC_PDB_2019 0x14225e0b0 (Scaleform::GFx::AS3::Instances::fl_display::BitmapData::histogram)

namespace Scaleform
{
    typedef long SInt32;
    typedef unsigned long UInt32;
    typedef size_t UPInt;
    typedef double Double;

    namespace Render
    {
        template <typename T>
        class RectData
        {
        public:
            T x1, y1, x2, y2;
        };

        template <typename T>
        class Rect : public RectData<T>
        {
        public:
            inline Rect() { SetRect(0, 0, 0, 0); }
            inline Rect(T left, T top, T right, T bottom) { SetRect(left, top, right, bottom); }
            inline void SetRect(T l, T t, T r, T b)
            {
                this->x1 = l;
                this->y1 = t;
                this->x2 = r;
                this->y2 = b;
            }
            inline const Rect<T>& operator=(const Rect<T>& r)
            {
                SetRect(r.x1, r.y1, r.x2, r.y2);
                return *this;
            }
        };

        class DrawableImage
        {
        public:
            void Histogram(Rect<SInt32>* rect, unsigned colors[4][256]);
        };
    }

    namespace GFx
    {
        class ASStringManager;

        struct ASStringNode
        {
            const char* pData;
            ASStringManager* pManager;
            union
            {
                ASStringNode* pLower;
                ASStringNode* pNextAlloc;
            };
            UInt32 RefCount;
            UInt32 HashFlags;
            unsigned Size;

            void AddRef() { RefCount++; }
            void Release()
            {
                if (--RefCount == 0)
                    ReleaseNode();
            }
            void ReleaseNode();
        };

        struct ASStringNodeHolder
        {
            ASStringNodeHolder(ASStringNode* pnode = NULL) : pNode(pnode) {}
            ASStringNodeHolder(const ASStringNodeHolder& other) : pNode(other.pNode) {}

            ASStringNode* pNode;
        };

        class ASConstString : protected ASStringNodeHolder
        {
        public:
            explicit ASConstString(ASStringNode* pnode) : ASStringNodeHolder(pnode) {}
        };

        class ASString : public ASConstString
        {
        public:
            explicit ASString(ASStringNode* pnode) : ASConstString(pnode) { pNode->AddRef(); }
            ~ASString() { pNode->Release(); }
        };

        namespace AS3
        {
            enum { Mem_Stat = 0x148 };

            class VM;
            class VMAppDomain;
            class Object;
            class Traits;
            class WeakProxy;
            class GASRefCountBase;
            class Multiname;

            namespace Instances
            {
                namespace fl
                {
                    class Object;
                    class Namespace;
                }
                namespace fl_geom
                {
                    class Rectangle;
                }
                namespace fl_vec
                {
                    class Vector_double;
                }
                namespace fl_display
                {
                    class BitmapData;
                }
            }

            template <int Stat>
            class RefCountCollector;

            template <int Stat = Mem_Stat>
            class RefCountBaseGC
            {
            public:
                typedef class RefCountCollector<Stat> Collector;
                typedef void (*GcOp)(Collector* prcc, const RefCountBaseGC<Stat>** pchild);

            private:
                enum
                {
                    Mask_RefCount = 0x03FFFFF,
                    Shift_State = 28,
                    Mask_State = 0x7,
                    Flag_ToBeFinalized = 0x0400000
                };

                enum States
                {
                    State_InUse = 0
                };

                union
                {
                    mutable Collector* _pRCC;
                    mutable UPInt pRCCRaw;
                };
                mutable const RefCountBaseGC* pNext;
                mutable const RefCountBaseGC* pPrev;
                mutable UInt32 RefCount;

                void Increment() const { ++RefCount; }
                unsigned Decrement() const { return ((--RefCount) & Mask_RefCount); }
                bool IsRefCntZero() const { return (RefCount & Mask_RefCount) == 0; }
                void SetState(States c) const
                {
                    RefCount = (RefCount & ~(Mask_State << Shift_State)) | (((UInt32)c & Mask_State) << Shift_State);
                }

                virtual void ForEachChild_GC(Collector* prcc, GcOp op) const = 0;

                void ReleaseInternal() const;

            protected:
                virtual ~RefCountBaseGC() {}
                virtual void Finalize_GC() {}

            public:
                void AddRef() const
                {
                    Increment();
                    SetState(State_InUse);
                    RefCount &= ~Flag_ToBeFinalized;
                }

                void Release() const
                {
                    if (IsRefCntZero())
                        return;
                    Decrement();
                    ReleaseInternal();
                }
            };

            class GASRefCountBase : public RefCountBaseGC<Mem_Stat>
            {
            };

            template <typename T>
            class SPtr
            {
            public:
                typedef T ObjType;
                typedef SPtr<T> SelfType;

                SPtr(ObjType* v = NULL) : pObject(v) { AddRef(); }
                SPtr(const SPtr<ObjType>& other) : pObject(other.pObject) { AddRef(); }
                ~SPtr() { Release(); }

                SelfType& operator=(ObjType* p) { return SetPtr(p); }
                SelfType& SetPtr(ObjType* p);

                ObjType* operator->() const { return pObject; }
                ObjType& operator*() const { return *pObject; }
                ObjType* GetPtr() const { return pObject; }
                operator ObjType*() const { return pObject; }

            private:
                void AddRef() const
                {
                    if (pObject)
                        pObject->AddRef();
                }
                void Release()
                {
                    if (pObject)
                    {
                        if ((Scaleform::UPInt)pObject & 1)
                            pObject = (ObjType*)((Scaleform::UPInt)pObject - 1);
                        else
                            pObject->Release();
                    }
                }

                mutable ObjType* pObject;
            };

            class CheckResult
            {
            public:
                CheckResult(bool r) : Result(r) {}
                CheckResult(const CheckResult& other) : Result(other.Result) {}
                ~CheckResult() {}

                operator bool() const { return Result; }
                bool operator!() const { return !Result; }

            private:
                CheckResult& operator=(const CheckResult& other);
                bool Result;
            };

            class Value
            {
            public:
                typedef Double Number;

                enum KindType
                {
                    kUndefined = 0,
                    kBoolean,
                    kInt,
                    kUInt,
                    kNumber,
                    kThunk,
                    kMethodInd,
                    kVTableInd,
                    kInstanceTraits,
                    kClassTraits,
                    kString,
                    kNamespace,
                    kObject,
                    kClass,
                    kFunction,
                    kThunkFunction,
                    kThunkClosure,
                    kVTableIndClosure
                };

                enum
                {
                    kindMask = 0x1F,
                    weakRefMask = 0x200
                };

                Value() : Flags(kUndefined) {}
                explicit Value(UInt32 v) : Flags(kUInt), value(v) {}

                template <typename OT>
                explicit Value(const SPtr<OT>& v) : Flags(kUndefined)
                {
                    AssignUnsafe(v);
                }

                ~Value() { Release(); }

                template <typename OT>
                void AssignUnsafe(const SPtr<OT>& v)
                {
                    AssignUnsafe(v.GetPtr());
                }
                void AssignUnsafe(Object* v);

                Object* GetObject() const { return value.VS._1.VObj; }

                bool IsWeakRef() const { return (Flags & weakRefMask) != 0; }
                KindType GetKind() const { return static_cast<KindType>(Flags & kindMask); }

                static bool IsString(const KindType k) { return k == kString; }
                static bool IsUndefined(const KindType k) { return k == kUndefined; }
                static bool IsObject(const KindType k) { return k > kNamespace && k < kThunkClosure; }
                static bool IsRefCounted(const KindType k) { return k > kClassTraits; }
                bool IsRefCounted() const { return IsRefCounted(GetKind()); }

                bool IsNull() const
                {
                    const KindType k = GetKind();
                    return (IsObject(k) || IsString(k)) && value.VS._1.VObj == NULL;
                }
                bool IsNullOrUndefined() const { return IsUndefined(GetKind()) || IsNull(); }

            private:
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

                union Extra
                {
                    Extra() : pWeakProxy(NULL) {}
                    WeakProxy* pWeakProxy;
                };

                union V1U
                {
                    bool VBool;
                    SInt32 VInt;
                    UInt32 VUInt;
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
                    VU(UInt32 v) { VS._1.VUInt = v; }
                    double VNumber;
                    VStruct VS;
                };

                UInt32 Flags;
                Extra Bonus;
                VU value;
            };

            namespace Abc
            {
                enum MultinameKind
                {
                    MN_Invalid = 0
                };
            }

            class Multiname
            {
            public:
                Multiname(Instances::fl::Namespace& ns, const Value& name);

            private:
                Abc::MultinameKind Kind;
                SPtr<GASRefCountBase> Obj;
                Value Name;
            };

            class Traits : public GASRefCountBase
            {
            public:
                VM& GetVM() const { return *pVM; }

            private:
                uint8_t traitsData[0x58];
                VM* pVM;
            };

            class Object : public GASRefCountBase
            {
            public:
                virtual CheckResult SetProperty(const Multiname& prop_name, const Value& value);

                const Traits& GetTraits() const { return *pTraits; }
                VM& GetVM() const { return GetTraits().GetVM(); }

            private:
                SPtr<Traits> pTraits;
                uint8_t dynAttrsAndUserData[0x10];
            };

            class Instance : public Object
            {
            };

            namespace Instances
            {
                namespace fl
                {
                    class Object : public Instance
                    {
                    };
                }

                namespace fl_geom
                {
                    class Rectangle : public Instances::fl::Object
                    {
                    public:
                        Value::Number GetX() const { return x; }
                        Value::Number GetY() const { return y; }
                        Value::Number GetWidth() const { return width; }
                        Value::Number GetHeight() const { return height; }

                        Value::Number height;
                        Value::Number width;
                        Value::Number x;
                        Value::Number y;
                    };
                }

                namespace fl_vec
                {
                    class Vector_double : public Instances::fl::Object
                    {
                    };
                }

                namespace fl_display
                {
                    class BitmapData : public Instances::fl::Object
                    {
                    public:
                        // Q14: listing-verified SDK inline helper from AS3_Obj_Display_BitmapData.cpp (0 calls in disasm)
                        Render::Rect<SInt32> RectangleToRect(const Instances::fl_geom::Rectangle& rect)
                        {
                            return Render::Rect<SInt32>(
                                (SInt32)rect.GetX(), (SInt32)rect.GetY(),
                                (SInt32)(rect.GetX() + rect.GetWidth()),
                                (SInt32)(rect.GetY() + rect.GetHeight()));
                        }

                        Render::DrawableImage* getDrawableImageFromBitmapData(Instances::fl_display::BitmapData* sourceBitmapData);
                        void histogram(SPtr<Instances::fl::Object>& result, Instances::fl_geom::Rectangle* hRect);
                    };
                }
            }
        }
    }
}

extern void Scaleform_GFx_AS3_VM_ThrowArgumentError(Scaleform::GFx::AS3::VM*, const void*); // src: PC_PDB_2019 0x1420d83e0 (Scaleform::GFx::AS3::VM::ThrowArgumentError)

namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            class VM
            {
            public:
                enum ErrorID
                {
                    eArgumentError = 2015
                };

                class Error
                {
                public:
                    Error(VM::ErrorID id, VM& vm);

                private:
                    VM::ErrorID ID;
                    ASString Message;
                };

                void ThrowArgumentError(const Error& e)
                {
                    Scaleform_GFx_AS3_VM_ThrowArgumentError(this, &e);
                }

                bool IsException() const { return HandleException; }

                Instances::fl::Namespace& GetPublicNamespace() const { return *PublicNamespace; }

                VMAppDomain& GetCurrentAppDomain() const { return *CurrentDomain; }

                template <class C>
                CheckResult ConstructBuiltinObject(SPtr<C>& pobj, const char* gname,
                                                   unsigned argc = 0, const Value* argv = NULL)
                {
                    return constructBuiltinObject(reinterpret_cast<SPtr<Object>&>(pobj), gname, argc, argv);
                }

                CheckResult ConstructBuiltinValue(Value& v, const char* gname,
                                                  unsigned argc = 0, const Value* argv = NULL)
                {
                    Construct(gname, GetCurrentAppDomain(), v, argc, argv);
                    return (!IsException() && !v.IsNullOrUndefined());
                }

            private:
                bool Construct(const char* gname, VMAppDomain& appDomain, Value& result,
                               unsigned argc = 0, const Value* argv = NULL, bool extCall = true);
                CheckResult constructBuiltinObject(SPtr<Object>& pobj, const char* gname,
                                                   unsigned argc, const Value* argv);

                uint8_t vmPrefix[0xA8];
                bool HandleException;
                uint8_t vmMid[0xF7];
                SPtr<VMAppDomain> CurrentDomain;
                SPtr<Instances::fl::Namespace> PublicNamespace;
            };

            namespace Instances
            {
                namespace fl_display
                {
                    void BitmapData::histogram(SPtr<Instances::fl::Object>& result, Instances::fl_geom::Rectangle* hRect)
                    {
                        Render::Rect<SInt32> hr;
                        Render::Rect<SInt32>* rect = 0;
                        if (hRect)
                        {
                            hr = RectangleToRect(*hRect);
                            rect = &hr;
                        }
                        Render::DrawableImage* image = getDrawableImageFromBitmapData(this);
                        if (!image)
                            return GetVM().ThrowArgumentError(VM::Error(VM::eArgumentError, GetVM()));

                        unsigned colors[4][256];
                        image->Histogram(rect, colors);

                        // Now make the return value.
                        Value topargs[] = {Value((UInt32)4)};
                        Value resVal;
                        if (!GetVM().ConstructBuiltinValue(resVal, "Vector.<Vector.<Number>>", 1, topargs))
                            return;
                        result = (Instances::fl::Object*)resVal.GetObject();

                        SPtr<Instances::fl_vec::Vector_double> vectors[4];
                        for (unsigned i = 0; i < 4; ++i)
                        {
                            Value args[] = {Value((UInt32)256)};
                            if (!GetVM().ConstructBuiltinObject(vectors[i], "Vector.<Number>", 1, args))
                                return;
                            for (unsigned j = 0; j < 256; ++j)
                            {
                                Multiname mn(GetVM().GetPublicNamespace(), Value((UInt32)j));
                                if (!vectors[i]->SetProperty(mn, Value((UInt32)colors[i][j])))
                                    return;
                            }
                            Multiname topmn(GetVM().GetPublicNamespace(), Value((UInt32)i));
                            if (!result->SetProperty(topmn, Value(vectors[i])))
                                return;
                        }
                    }
                }
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_BitmapData_histogram

// @f4 0x14225e7d0  Scaleform/gfx/as3/obj/display/as3_obj_display_bitmapdata.cpp:669
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_BitmapData_hitTest {
// src: PC_PDB_2019 0x14225e7d0 (function name, parameter names)
// src: PDB 1.10.155 (class, struct, union, enumeration, member, method and enumerator names, layouts and template arguments of the stand-in types; the gaps are named by offset)
namespace Scaleform
{
    namespace Alg
    {
        // src: PDB 1.10.155 (Max)
        template <class T>
        inline T Max(T a, T b)
        {
            return (a > b) ? a : b;
        }
    }

    namespace Render
    {
        // src: PDB 1.10.155 (class template, members x and y, the constructors, SetPoint, the assignment)
        template <class T>
        class Point
        {
        public:
            Point(T x2, T y2) { SetPoint(x2, y2); }
            Point(const Point& pt) { SetPoint(pt); }

            void SetPoint(T x2, T y2)
            {
                x = x2;
                y = y2;
            }
            void SetPoint(const Point& pt) { SetPoint(pt.x, pt.y); }

            const Point& operator=(const Point& pt)
            {
                SetPoint(pt);
                return *this;
            }

            T x;
            T y;
        };

        // src: PDB 1.10.155 (class template, members Width and Height, the constructors, SetSize)
        template <class T>
        class Size
        {
        public:
            Size(T w, T h) { SetSize(w, h); }
            Size(const Size& sz) { SetSize(sz.Width, sz.Height); }

            void SetSize(T w, T h)
            {
                Width = w;
                Height = h;
            }

            T Width;
            T Height;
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

        // src: PDB 1.10.155 (class template, base, the constructors, SetRect)
        template <class T>
        class Rect : public RectData<T>
        {
        public:
            Rect(T left, T top, T right, T bottom) { SetRect(left, top, right, bottom); }
            Rect(const Point<T>& tl, const Size<T>& sz) { SetRect(tl, sz); }
            Rect(const Rect& rc) { SetRect(rc); }

            void SetRect(T left, T top, T right, T bottom)
            {
                this->x1 = left;
                this->y1 = top;
                this->x2 = right;
                this->y2 = bottom;
            }
            void SetRect(T left, T top, const Size<T>& sz) { SetRect(left, top, left + sz.Width, top + sz.Height); }
            void SetRect(const Rect& rc) { SetRect(rc.x1, rc.y1, rc.x2, rc.y2); }
            void SetRect(const Point<T>& tl, const Size<T>& sz) { SetRect(tl.x, tl.y, sz); }
        };

        // src: PDB 1.10.155 (class, the base of the images)
        class ImageBase
        {
        };

        // src: PDB 1.10.155 (class, base, both HitTest forms)
        class DrawableImage : public ImageBase
        {
        public:
            bool HitTest(const Point<long>& firstPoint, Rect<long>& rect, unsigned int alphaThreshold);
            bool HitTest(ImageBase* secondImage, const Point<long>& firstPoint, const Point<long>& secondPoint,
                         unsigned int firstAlphaThreshold, unsigned int secondAlphaThreshold);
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

        // src: PDB 1.10.155 (class, member pImage, GetImage); the members before it are one gap
        class ImageResource
        {
        public:
            Render::ImageBase* GetImage() { return pImage; }

        private:
            unsigned char unknown000[0x18];
            Render::ImageBase* pImage;
        };

        namespace AS3
        {
            class Object;
            class Traits;
            class VMAppDomain;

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

            // src: PDB 1.10.155 (class template, member pObject, GetPtr, the conversion to the pointer)
            template <class T>
            class SPtr
            {
            public:
                T* GetPtr() const { return pObject; }
                operator T*() const { return pObject; }
                T* operator->() const { return pObject; }

                T* pObject;
            };

            // src: PDB 1.10.155 (class, members Flags, Bonus and value, GetObject)
            class Value
            {
            public:
                Object* GetObject() const { return value.VS._1.VObj; }

            private:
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
                    double VNumber;
                    VStruct VS;
                };

                unsigned long Flags;
                void* Bonus;
                VU value;
            };

            // src: PDB 1.10.155 (class, IsOfType with a class name, GetCurrentAppDomain, ThrowArgumentError (called as Scaleform_GFx_AS3_VM_ThrowArgumentError, the map has no name for it));
            // the members before the current domain are one gap, those after it another
            class VM
            {
            public:
                // src: PDB 1.10.155 (enumeration, the argument errors)
                enum ErrorID
                {
                    eInvalidArgumentError = 0x5e4,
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

                bool IsOfType(const Value& v, const char* className, VMAppDomain& appDomain);
                VMAppDomain& GetCurrentAppDomain() const { return *CurrentDomain.GetPtr(); }
                void Scaleform_GFx_AS3_VM_ThrowArgumentError(const Error& e);

            private:
                unsigned char unknown000[0x1a0];
                SPtr<VMAppDomain> CurrentDomain;
                unsigned char unknown1a8[0x128];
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
                    // src: PDB 1.10.155 (class, base, members x and y, GetX, GetY): the ActionScript Point
                    class Point : public Object
                    {
                    public:
                        double GetX() const { return x; }
                        double GetY() const { return y; }

                        double x;
                        double y;
                    };

                    // src: PDB 1.10.155 (class, base, members height, width, x and y, the getters): the ActionScript Rectangle
                    class Rectangle : public Object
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

                namespace fl_display
                {
                    class BitmapData;

                    // src: PDB 1.10.155 (class, base, member pBitmapData, GetImageResource); the members of the display object between are one gap
                    class Bitmap : public Object
                    {
                    public:
                        ImageResource* GetImageResource() const;

                    private:
                        unsigned char unknown040[0x30];
                        SPtr<BitmapData> pBitmapData;
                    };

                    // src: PDB 1.10.155 (class, base, the members after the object are one gap, RectangleToRect, PointToPoint,
                    // getDrawableImageFromBitmapData, GetImageResource, hitTest)
                    class BitmapData : public Object
                    {
                    public:
                        Render::Rect<long> RectangleToRect(const fl_geom::Rectangle& rect)
                        {
                            return Render::Rect<long>(static_cast<long>(rect.GetX()), static_cast<long>(rect.GetY()),
                                                      static_cast<long>(rect.GetX() + rect.GetWidth()),
                                                      static_cast<long>(rect.GetY() + rect.GetHeight()));
                        }

                        Render::Point<long> PointToPoint(const fl_geom::Point& pt)
                        {
                            return Render::Point<long>(static_cast<long>(pt.GetX()), static_cast<long>(pt.GetY()));
                        }

                        Render::DrawableImage* getDrawableImageFromBitmapData(BitmapData* bitmapData);
                        ImageResource* GetImageResource();

                        void hitTest(bool& result, fl_geom::Point* firstPoint, unsigned long firstAlphaThreshold, const Value& secondObject,
                                     fl_geom::Point* secondBitmapDataPoint, unsigned long secondAlphaThreshold);

                    private:
                        unsigned char unknown040[0x28];
                    };

                    inline ImageResource* Bitmap::GetImageResource() const
                    {
                        return pBitmapData ? pBitmapData->GetImageResource() : 0;
                    }

                    // written after the Scaleform GFx 4.3 source: the first bitmap's image is hit-tested at the first point against
                    // the second object, which may be a rectangle, a point (a one-pixel rectangle, with the alpha threshold at least 1),
                    // a bitmap (its image resource's image) or a bitmap data (its drawable image, at the second point); a bitmap
                    // without an image leaves the result alone and any other kind throws the invalid-argument error
                    void BitmapData::hitTest(bool& result, fl_geom::Point* firstPoint, unsigned long firstAlphaThreshold, const Value& secondObject,
                                             fl_geom::Point* secondBitmapDataPoint, unsigned long secondAlphaThreshold)
                    {
                        Render::DrawableImage* image = getDrawableImageFromBitmapData(this);
                        if (!image)
                            return GetVM().Scaleform_GFx_AS3_VM_ThrowArgumentError(VM::Error(VM::eArgumentError, GetVM()));

                        Render::Point<long> fp = PointToPoint(*firstPoint);

                        if (GetVM().IsOfType(secondObject, "flash.geom.Rectangle", GetVM().GetCurrentAppDomain()))
                        {
                            fl_geom::Rectangle* r = static_cast<fl_geom::Rectangle*>(secondObject.GetObject());
                            Render::Rect<long> rect = RectangleToRect(*r);
                            result = image->HitTest(fp, rect, firstAlphaThreshold);
                            return;
                        }
                        else if (GetVM().IsOfType(secondObject, "flash.geom.Point", GetVM().GetCurrentAppDomain()))
                        {
                            fl_geom::Point* pt = static_cast<fl_geom::Point*>(secondObject.GetObject());
                            Render::Rect<long> rect = Render::Rect<long>(PointToPoint(*pt), Render::Size<long>(1, 1));
                            // flash does not respect an alpha threshold of 0 for a point alone, so it is raised to 1
                            result = image->HitTest(fp, rect, Alg::Max<unsigned int>(1, firstAlphaThreshold));
                            return;
                        }

                        Render::ImageBase* secondImage = 0;
                        Render::Point<long> sp(0, 0);

                        if (GetVM().IsOfType(secondObject, "flash.display.Bitmap", GetVM().GetCurrentAppDomain()))
                        {
                            Bitmap* bitmap = static_cast<Bitmap*>(secondObject.GetObject());
                            ImageResource* imgres = bitmap->GetImageResource();
                            if (!imgres)
                                return;
                            secondImage = imgres->GetImage();
                            if (!secondImage)
                                return;
                        }
                        else if (GetVM().IsOfType(secondObject, "flash.display.BitmapData", GetVM().GetCurrentAppDomain()))
                        {
                            if (secondBitmapDataPoint)
                                sp = PointToPoint(*secondBitmapDataPoint);
                            BitmapData* secondBitmapData = static_cast<BitmapData*>(secondObject.GetObject());
                            secondImage = getDrawableImageFromBitmapData(secondBitmapData);
                        }
                        else
                        {
                            GetVM().Scaleform_GFx_AS3_VM_ThrowArgumentError(VM::Error(VM::eInvalidArgumentError, GetVM()));
                            return;
                        }

                        result = image->HitTest(secondImage, fp, sp, firstAlphaThreshold, secondAlphaThreshold);
                    }
                }
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_BitmapData_hitTest
