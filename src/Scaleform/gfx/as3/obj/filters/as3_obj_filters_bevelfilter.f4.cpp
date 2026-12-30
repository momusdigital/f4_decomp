// Functions of Scaleform/gfx/as3/obj/filters/as3_obj_filters_bevelfilter in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <math.h>
#include <stdint.h>
#include <string.h>
#include "shared/Subject.h"

// @f4 0x1423d78c0  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_ColorMatrixFilter {
struct Value {
    char field_00[0x10];
    int64_t base;
};

extern char Scaleform_GFx_AS3_fl_ArrayTI;
extern void (*Scaleform_GFx_AS3_ThunkFunc1_Method_ColorMatrixFilter)(int64_t key, void* argument, void* value);
extern int Scaleform_GFx_AS3_ThunkFunc1_Method_ColorMatrixFilter_at_Scaleform_GFx_AS3_ThunkFunc1_Func_ColorMatrixFilter;

struct Variant;
void Scaleform_GFx_AS3_Value_ReleaseInternal(Variant* variant);
void Scaleform_GFx_AS3_Value_ReleaseWeakRef(Variant* variant);

// Tagged value with a type code in the low bits of its flags and a release call for heavy types.
struct Variant {
    uint32_t flags;
    void* field_08;
    void* value;

    Variant() : flags(0), field_08(0) {}
    ~Variant()
    {
        uint32_t bits = flags;
        int type = bits & 0x1f;
        if (type > 9) {
            bool external = ((bits >> 9) & 1) != 0;
            if (external) {
                Scaleform_GFx_AS3_Value_ReleaseWeakRef(this);
            } else {
                Scaleform_GFx_AS3_Value_ReleaseInternal(this);
            }
        }
    }
};

void Scaleform_GFx_AS3_Impl_CoerceInternal(Subject* subject, void* table, Variant* result, void* argument);

// Optionally fetches a tagged value for the subject, then forwards it through a global callback.
void Scaleform_GFx_AS3_ThunkFunc1_Func_ColorMatrixFilter(void* unused, Subject* vm, Value* obj, void* argument, uint32_t argc, void* argv)
{
    int64_t base = obj->base;
    void* value = 0;
    if (argc > 0) {
        Variant result;
        Scaleform_GFx_AS3_Impl_CoerceInternal(vm, &Scaleform_GFx_AS3_fl_ArrayTI, &result, argv);
        value = result.value;
    }
    if (!vm->skip) {
        Scaleform_GFx_AS3_ThunkFunc1_Method_ColorMatrixFilter(Scaleform_GFx_AS3_ThunkFunc1_Method_ColorMatrixFilter_at_Scaleform_GFx_AS3_ThunkFunc1_Func_ColorMatrixFilter + base, argument, value);
    }
}

}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_ColorMatrixFilter

// @f4 0x1423d98f0  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_BevelFilter_23 {
struct Parent;

struct ASStringNode {
    char field_00[8];
    Parent* parent;
    char field_10[8];
    int count;
};

struct Parent {
    char field_00[0x68];
    ASStringNode counted;
};

struct ASStringManager {
    char field_00[0x40];
    ASStringNode counted;
};

struct VM {
    char field_00[0x10];
    struct StringManager* inner;
    char field_18[0x90];
    unsigned char suppress;
};

struct StringManager {
    char field_00[0x208];
    ASStringManager* holder;
};

struct Target {
    char field_00[0x10];
    char* base;
};

struct Value {
    unsigned int flags;
    char field_04[0xc];
    void* link;
};

void Scaleform_GFx_ASStringNode_ReleaseNode(ASStringNode* object);
void Scaleform_GFx_AS3_Value_Convert2String_ASString(Value* item, unsigned int* count, ASStringNode** target);

extern void (*Scaleform_GFx_AS3_ThunkFunc1_Method_BevelFilter_23)(char* base, void* data, ASStringNode** target);
extern int Scaleform_GFx_AS3_ThunkFunc1_Method_BevelFilter_23_at_8;

inline void Release(ASStringNode* object)
{
    if (--object->count == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode(object);
}

struct Ref {
    ASStringNode* object;
    Ref(ASStringNode* value) : object(value)
    {
        if (++object->count == 0)
            Scaleform_GFx_ASStringNode_ReleaseNode(object);
    }
    ~Ref() { Release(object); }
};

struct Frame {
    VM* source;
    void* data;
    ASStringNode* counted;
};

// Runs a handler on a shared counted object, optionally replacing it with its parent's first.
void Scaleform_GFx_AS3_ThunkFunc1_Func_BevelFilter_23(void* unused, VM* vm, Target* obj, void* result, unsigned int argc, Value* argv)
{
    char* base = obj->base;
    Ref guard(&vm->inner->holder->counted);
    Frame args = { vm, result, guard.object };
    ++args.counted->count;
    if (argc > 0) {
        unsigned int kind = argv->flags & 0x1f;
        if ((kind - 0xc <= 3 || kind == 0xa) && argv->link == 0) {
            ASStringNode* replacement = &args.counted->parent->counted;
            ++replacement->count;
            Release(args.counted);
            args.counted = replacement;
        } else {
            Scaleform_GFx_AS3_Value_Convert2String_ASString(argv, &argc, &args.counted);
        }
    }
    if (vm->suppress == 0)
        Scaleform_GFx_AS3_ThunkFunc1_Method_BevelFilter_23(base + Scaleform_GFx_AS3_ThunkFunc1_Method_BevelFilter_23_at_8, args.data, &args.counted);
    Release(args.counted);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_BevelFilter_23

// @f4 0x1423d9f60  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_DisplacementMapFilter_BitmapData {
struct Value {
    char field_00[0x10];
    int64_t base;
};

extern char Scaleform_GFx_AS3_fl_display_BitmapDataTI;
extern void (*Scaleform_GFx_AS3_ThunkFunc1_Method_DisplacementMapFilter_BitmapData)(int64_t key, void* argument, void* value);
extern int Scaleform_GFx_AS3_ThunkFunc1_Method_DisplacementMapFilter_BitmapData_at_8;

struct Variant;
void Scaleform_GFx_AS3_Value_ReleaseInternal(Variant* variant);
void Scaleform_GFx_AS3_Value_ReleaseWeakRef(Variant* variant);

// Tagged value with a type code in the low bits of its flags and a release call for heavy types.
struct Variant {
    uint32_t flags;
    void* field_08;
    void* value;

    Variant() : flags(0), field_08(0) {}
    ~Variant()
    {
        uint32_t bits = flags;
        int type = bits & 0x1f;
        if (type > 9) {
            bool external = ((bits >> 9) & 1) != 0;
            if (external) {
                Scaleform_GFx_AS3_Value_ReleaseWeakRef(this);
            } else {
                Scaleform_GFx_AS3_Value_ReleaseInternal(this);
            }
        }
    }
};

void Scaleform_GFx_AS3_Impl_CoerceInternal(Subject* subject, void* table, Variant* result, void* argument);

// Optionally fetches a tagged value for the subject, then forwards it through a global callback.
void Scaleform_GFx_AS3_ThunkFunc1_Func_DisplacementMapFilter_BitmapData(void* unused, Subject* vm, Value* obj, void* argument, uint32_t argc, void* argv)
{
    int64_t base = obj->base;
    void* value = 0;
    if (argc > 0) {
        Variant result;
        Scaleform_GFx_AS3_Impl_CoerceInternal(vm, &Scaleform_GFx_AS3_fl_display_BitmapDataTI, &result, argv);
        value = result.value;
    }
    if (!vm->skip) {
        Scaleform_GFx_AS3_ThunkFunc1_Method_DisplacementMapFilter_BitmapData(Scaleform_GFx_AS3_ThunkFunc1_Method_DisplacementMapFilter_BitmapData_at_8 + base, argument, value);
    }
}

}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_DisplacementMapFilter_BitmapData

// @f4 0x1423da2a0  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_DisplacementMapFilter_Point {
struct Value {
    char field_00[0x10];
    int64_t base;
};

extern char Scaleform_GFx_AS3_fl_geom_PointTI;
extern void (*Scaleform_GFx_AS3_ThunkFunc1_Method_DisplacementMapFilter_Point)(int64_t key, void* argument, void* value);
extern int Scaleform_GFx_AS3_ThunkFunc1_Method_DisplacementMapFilter_Point_at_8;

struct Variant;
void Scaleform_GFx_AS3_Value_ReleaseInternal(Variant* variant);
void Scaleform_GFx_AS3_Value_ReleaseWeakRef(Variant* variant);

// Tagged value with a type code in the low bits of its flags and a release call for heavy types.
struct Variant {
    uint32_t flags;
    void* field_08;
    void* value;

    Variant() : flags(0), field_08(0) {}
    ~Variant()
    {
        uint32_t bits = flags;
        int type = bits & 0x1f;
        if (type > 9) {
            bool external = ((bits >> 9) & 1) != 0;
            if (external) {
                Scaleform_GFx_AS3_Value_ReleaseWeakRef(this);
            } else {
                Scaleform_GFx_AS3_Value_ReleaseInternal(this);
            }
        }
    }
};

void Scaleform_GFx_AS3_Impl_CoerceInternal(Subject* subject, void* table, Variant* result, void* argument);

// Optionally fetches a tagged value for the subject, then forwards it through a global callback.
void Scaleform_GFx_AS3_ThunkFunc1_Func_DisplacementMapFilter_Point(void* unused, Subject* vm, Value* obj, void* argument, uint32_t argc, void* argv)
{
    int64_t base = obj->base;
    void* value = 0;
    if (argc > 0) {
        Variant result;
        Scaleform_GFx_AS3_Impl_CoerceInternal(vm, &Scaleform_GFx_AS3_fl_geom_PointTI, &result, argv);
        value = result.value;
    }
    if (!vm->skip) {
        Scaleform_GFx_AS3_ThunkFunc1_Method_DisplacementMapFilter_Point(Scaleform_GFx_AS3_ThunkFunc1_Method_DisplacementMapFilter_Point_at_8 + base, argument, value);
    }
}

}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_DisplacementMapFilter_Point

// @f4 0x1423da5e0  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_DisplacementMapFilter_13 {
struct Parent;

struct ASStringNode {
    char field_00[8];
    Parent* parent;
    char field_10[8];
    int count;
};

struct Parent {
    char field_00[0x68];
    ASStringNode counted;
};

struct ASStringManager {
    char field_00[0x40];
    ASStringNode counted;
};

struct VM {
    char field_00[0x10];
    struct StringManager* inner;
    char field_18[0x90];
    unsigned char suppress;
};

struct StringManager {
    char field_00[0x208];
    ASStringManager* holder;
};

struct Target {
    char field_00[0x10];
    char* base;
};

struct Value {
    unsigned int flags;
    char field_04[0xc];
    void* link;
};

void Scaleform_GFx_ASStringNode_ReleaseNode(ASStringNode* object);
void Scaleform_GFx_AS3_Value_Convert2String_ASString(Value* item, unsigned int* count, ASStringNode** target);

extern void (*Scaleform_GFx_AS3_ThunkFunc1_Method_DisplacementMapFilter_13)(char* base, void* data, ASStringNode** target);
extern int Scaleform_GFx_AS3_ThunkFunc1_Method_DisplacementMapFilter_13_at_8;

inline void Release(ASStringNode* object)
{
    if (--object->count == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode(object);
}

struct Ref {
    ASStringNode* object;
    Ref(ASStringNode* value) : object(value)
    {
        if (++object->count == 0)
            Scaleform_GFx_ASStringNode_ReleaseNode(object);
    }
    ~Ref() { Release(object); }
};

struct Frame {
    VM* source;
    void* data;
    ASStringNode* counted;
};

// Runs a handler on a shared counted object, optionally replacing it with its parent's first.
void Scaleform_GFx_AS3_ThunkFunc1_Func_DisplacementMapFilter_13(void* unused, VM* vm, Target* obj, void* result, unsigned int argc, Value* argv)
{
    char* base = obj->base;
    Ref guard(&vm->inner->holder->counted);
    Frame args = { vm, result, guard.object };
    ++args.counted->count;
    if (argc > 0) {
        unsigned int kind = argv->flags & 0x1f;
        if ((kind - 0xc <= 3 || kind == 0xa) && argv->link == 0) {
            ASStringNode* replacement = &args.counted->parent->counted;
            ++replacement->count;
            Release(args.counted);
            args.counted = replacement;
        } else {
            Scaleform_GFx_AS3_Value_Convert2String_ASString(argv, &argc, &args.counted);
        }
    }
    if (vm->suppress == 0)
        Scaleform_GFx_AS3_ThunkFunc1_Method_DisplacementMapFilter_13(base + Scaleform_GFx_AS3_ThunkFunc1_Method_DisplacementMapFilter_13_at_8, args.data, &args.counted);
    Release(args.counted);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_DisplacementMapFilter_13

// @f4 0x1423dd4b0  Scaleform/gfx/as3/obj/filters/as3_obj_filters_bevelfilter.cpp:321
namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_BevelFilter_AS3Constructor {
namespace Scaleform
{
    typedef size_t UPInt;

    class RefCountImplCore
    {
    public:
        virtual ~RefCountImplCore();

        int RefCount;
    };

    template <class C, int Stat>
    class RefCountBase : public RefCountImplCore
    {
    };

    template <class C>
    class Ptr
    {
    public:
        C* GetPtr() const { return pObject; }

        C* pObject;
    };

    template <class T>
    inline T PixelsToTwips(T x) { return x * T(20); }
    template <class T>
    inline T TwipsToPixels(T x) { return x * T(0.05); }

    namespace Alg
    {
        template <class T>
        inline const T Min(const T a, const T b) { return (a < b) ? a : b; }
    }

    namespace Render
    {
        template <class T>
        class Point
        {
        public:
            Point() {}
            Point(T x_, T y_) : x(x_), y(y_) {}
            Point& operator=(const Point& o)
            {
                x = o.x;
                y = o.y;
                return *this;
            }

            T x;
            T y;
        };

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

            unsigned char GetAlpha() const { return Channels.Alpha; }
            void SetAlpha(unsigned char a) { Channels.Alpha = a; }
            void SetColor(unsigned long raw, unsigned char alpha)
            {
                Raw = raw;
                Channels.Alpha = alpha;
            }

            union
            {
                Rgb32 Channels;
                unsigned long Raw;
            };
        };

        enum FilterType
        {
            Filter_None
        };

        enum BlurFilterModeFlags
        {
            BlurFilterParams_Knockout = 0x10,
            BlurFilterParams_Inner = 0x20,
            BlurFilterParams_HideObject = 0x40
        };

        struct BlurFilterParams
        {
            unsigned int Mode;
            unsigned int Passes;
            float BlurX;
            float BlurY;
            Point<float> Offset;
            float Strength;
            Color Colors[2];
        };

        class Filter : public RefCountBase<Filter, 2>
        {
        public:
            FilterType Type;
            bool Frozen;
        };

        class BlurFilterImpl : public Filter
        {
        public:
            BlurFilterParams& GetParams() { return Params; }

            BlurFilterParams Params;
            float GetAngle() const { return Angle; }
            float GetDistance() const { return Distance; }
            void SetAngleDistance(float angle, float distance)
            {
                Angle = angle;
                Distance = distance;
                Params.Offset = Point<float>(cosf(angle) * distance, sinf(angle) * distance);
            }

            float Distance;
            float Angle;
        };

        class BevelFilter : public BlurFilterImpl
        {
        };
    }
    class MemoryHeap;

    namespace GFx
    {
        class ASStringManager;

        struct ASStringNode
        {
            void AddRef() { ++RefCount; }
            void Release()
            {
                if (--RefCount == 0)
                    ReleaseNode();
            }
            void ReleaseNode();

            const char* pData;
            ASStringManager* pManager;
            ASStringNode* pNextAlloc;
            unsigned int RefCount;
            unsigned int HashFlags;
            unsigned int Size;
        };

        class ASString
        {
        public:
            explicit ASString(ASStringNode* pnode) : pNode(pnode) { pNode->AddRef(); }
            ~ASString() { pNode->Release(); }

            const char* ToCStr() const { return pNode->pData; }
            void operator=(const char* str);

            ASStringNode* pNode;
        };

        class ASStringManager : public RefCountBase<ASStringManager, 324>
        {
        public:
            struct StringSetTableType;
            struct StringNodePage;
            struct TextPage;
            struct TextPageEntry;

            ASString CreateEmptyString() { return ASString(&EmptyStringNode); }

            StringSetTableType* pStringSetTable;
            MemoryHeap* pHeap;
            ASStringNode* pFreeStringNodes;
            StringNodePage* pStringNodePages;
            TextPageEntry* pFreeTextBuffers;
            TextPage* pTextBufferPages;
            ASStringNode EmptyStringNode;
            ASStringNode NullStringNode;

            ASStringNode* CreateConstStringNode(const char* pstr, UPInt length, unsigned long stringFlags);
            ASString CreateConstString(const char* pstr, UPInt length, unsigned long stringFlags = 0)
            {
                return ASString(CreateConstStringNode(pstr, length, stringFlags));
            }
            ASString CreateConstString(const char* pstr) { return CreateConstString(pstr, strlen(pstr)); }
        };

        namespace AS3
        {
            class CheckResult
            {
            public:
                CheckResult(bool result) : Result(result) {}
                ~CheckResult() {}
                operator bool() const { return Result; }

                bool Result;
            };

            template <int Stat>
            class RefCountCollector;

            template <int Stat>
            class RefCountBaseGC
            {
            public:
                enum
                {
                    Mask_RefCount = 0x3FFFFF,
                    Mask_Flags = 0x70400000
                };

                virtual void ForEachChild_GC(RefCountCollector<Stat>* prcc, void (*op)(RefCountCollector<Stat>*, const RefCountBaseGC<Stat>**)) const;
                virtual ~RefCountBaseGC();
                virtual void Finalize_GC();

                void AddRef() const
                {
                    ++RefCount;
                    RefCount &= ~Mask_Flags;
                }
                void Release() const
                {
                    if ((RefCount & Mask_RefCount) == 0)
                        return;
                    --RefCount;
                    ReleaseInternal();
                }

            private:
                void ReleaseInternal() const;

            public:
                RefCountBaseGC* pPrev;
                RefCountBaseGC* pNext;
                RefCountCollector<Stat>* pRCC;
                mutable unsigned int RefCount;
            };

            typedef RefCountBaseGC<328> GASRefCountBase;

            template <class T>
            class Pickable
            {
            public:
                explicit Pickable(T* p) : pV(p) {}
                T* GetPtr() const { return pV; }
                T* operator->() const { return pV; }

                T* pV;
            };

            template <class T>
            class SPtr
            {
            public:
                SPtr() : pObject(NULL) {}
                ~SPtr()
                {
                    if (pObject)
                    {
                        if ((UPInt)pObject & 1)
                            pObject = (T*)((UPInt)pObject - 1);
                        else
                            pObject->Release();
                    }
                }

                SPtr& operator=(const SPtr& other)
                {
                    if (&other != this)
                    {
                        if (other.pObject)
                            other.pObject->AddRef();
                        if (pObject)
                        {
                            if ((UPInt)pObject & 1)
                                pObject = (T*)((UPInt)pObject - 1);
                            else
                                pObject->Release();
                        }
                        pObject = other.pObject;
                    }
                    return *this;
                }
                SPtr& operator=(T* p) { return SetPtr(p); }
                SPtr& SetPtr(T* p);
                template <class R>
                SPtr& operator=(const Pickable<R>& other)
                {
                    if (other.GetPtr() != pObject)
                    {
                        if (pObject)
                        {
                            if ((UPInt)pObject & 1)
                                pObject = (T*)((UPInt)pObject - 1);
                            else
                                pObject->Release();
                        }
                        pObject = other.GetPtr();
                    }
                    return *this;
                }

                T* operator->() const { return pObject; }
                T* GetPtr() const { return pObject; }

                T* pObject;
            };

            class Object;

            namespace Instances
            {
                namespace fl
                {
                    class Object;

                    class Namespace : public GASRefCountBase
                    {
                    };
                }
            }

            class Value
            {
            public:
                enum KindType
                {
                    kUndefined,
                    kBoolean,
                    kInt,
                    kUInt,
                    kNumber,
                    kThunk,
                    kVTableInd,
                    kInstanceTraits,
                    kClassTraits,
                    kNamespaceSet,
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
                    kKindMask = 0x1F,
                    kWeakRef = 0x200
                };

                Value() : Flags(kUndefined), Bonus(NULL) {}
                Value(const ASString& v);
                Value(bool v) : Flags(kBoolean), Bonus(NULL) { value.VBool = v; }
                ~Value()
                {
                    if (IsRefCounted())
                    {
                        if (IsWeakRef())
                            ReleaseWeakRef();
                        else
                            ReleaseInternal();
                    }
                }

                void Assign(const Value& other);
                Value& operator=(const Value& other)
                {
                    Assign(other);
                    return *this;
                }

                KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
                bool IsRefCounted() const { return GetKind() > kNamespaceSet; }
                bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }
                bool IsObject() const { KindType k = GetKind(); return k == kObject || k == kClass || k == kFunction || k == kThunkFunction; }
                Instances::fl::Object* GetObject() const { return value.VObj; }
                unsigned int AsUInt() const { return value.VUInt; }

                CheckResult ToUInt32Value();
                CheckResult Convert2String(ASString& result) const;
                CheckResult Convert2UInt32(unsigned long& result) const;
                CheckResult Convert2Int32(long& result) const;
                CheckResult Convert2Number(double& result) const;
                bool Convert2Boolean() const;

            private:
                void ReleaseWeakRef();
                void ReleaseInternal();

            public:
                unsigned int Flags;
                void* Bonus;
                union
                {
                    bool VBool;
                    unsigned int VUInt;
                    Instances::fl::Object* VObj;
                    unsigned __int64 VU64[2];
                } value;
            };

            class Multiname
            {
            public:
                Multiname(Instances::fl::Namespace& ns, const Value& name);

                unsigned int Kind;
                SPtr<Instances::fl::Namespace> Obj;
                Value Name;
            };

            class Traits;
            class VMAbcFile;
            class VMAppDomain;
            class XMLSupport;
            class FlashUI
            {
            public:
                enum OutputMessageType
                {
                    Output_Message,
                    Output_Error,
                    Output_Warning,
                    Output_Action
                };

                virtual ~FlashUI();
                virtual void Output(OutputMessageType type, const char* msg) = 0;
            };
            class SlotInfo;
            class PropRef;

            class AbsoluteIndex
            {
            public:
                __int64 Index;
            };

            class GlobalSlotIndex
            {
            public:
                UPInt Index;
            };

            namespace Instances
            {
                namespace fl
                {
                    class XMLList;
                    class GlobalObject;
                }
            }

            namespace Abc
            {
                class MbiInd
                {
                public:
                    long Ind;
                };
            }

            struct ArrayDefaultPolicy
            {
                UPInt Capacity;
            };

            // Scaleform::ArrayLH<T,SID>: ArrayBase<ArrayData<T, AllocatorLH<T,SID> > > (Data, Size, Policy).
            template <class T, int SID>
            class ArrayLH
            {
            public:
                T* Data;
                UPInt Size;
                ArrayDefaultPolicy Policy;
            };

            // Scaleform::ArrayDH<T,SID>: ArrayBase<ArrayDataDH<T, AllocatorDH<T,SID> > > (Data, Size, Policy, pHeap).
            template <class T, int SID>
            class ArrayDH
            {
            public:
                T* Data;
                UPInt Size;
                ArrayDefaultPolicy Policy;
                MemoryHeap* pHeap;
            };

            template <class T, int SID>
            struct AllocatorPagedCC
            {
            };

            // Scaleform::ArrayPagedCC<T,PageSh,PtrPoolInc,SID> = ArrayPagedBase<T, PageSh, PtrPoolInc, AllocatorPagedCC<T,SID> >:
            // Size @8, NumPages @0x10, MaxPages @0x18, Pages @0x20 (read by its ClearAndRelease 0x142084d90), then DefaultValue.
            template <class T, int PageSh, int PtrPoolInc, int SID>
            class ArrayPagedCC
            {
            public:
                AllocatorPagedCC<T, SID> Allocator;
                UPInt Size;
                UPInt NumPages;
                UPInt MaxPages;
                T** Pages;
                T DefaultValue;
            };

            class VSBase
            {
            public:
                Value* pCurrent;
                Value* pStack;
            };

            class ValueStack : public VSBase
            {
            public:
                struct Page;

                Page* pCurrentPage;
                Page* pReserved;
            };

            class VRFBase
            {
            public:
                Value* pRF;
                UPInt ReservedNum;
            };

            class ValueRegisterFile : public VRFBase
            {
            public:
                struct Page;

                unsigned short MaxReservedPageSize;
                unsigned short MaxAllocatedPageSize;
                Page* pCurrentPage;
                Page* pReserved;
            };

            class CallFrame
            {
            public:
                bool DiscardResult;
                bool ACopy;
                unsigned __int64 ScopeStackBaseInd;
                const unsigned __int64* CP;
                ValueRegisterFile* pRegisterFile;
                MemoryHeap* pHeap;
                VMAbcFile* pFile;
                Abc::MbiInd MBIIndex;
                const ArrayDH<Value, 2>* pSavedScope;
                const Traits* OriginationTraits;
                ArrayDH<Value, 2>* pScopeStack;
                Value* PrevInitialStackPos;
                SPtr<Instances::fl::Namespace> DefXMLNamespace;
                Value* PrevFirstStackPos;
                Value Invoker;
            };

            enum BuiltinType
            {
                NumBuiltins = 65
            };

            template <class T, int Count>
            class ASStringBuiltinManagerT
            {
            public:
                ASStringNode* Builtins[Count];
                ASStringManager* pStringManager;
            };

            class StringManager : public ASStringBuiltinManagerT<BuiltinType, 65>
            {
            public:
                ASString CreateConstString(const char* pstr) { return pStringManager->CreateConstString(pstr); }
                ASString CreateEmptyString() { return pStringManager->CreateEmptyString(); }
            };

            class VM
            {
            public:
                class GCGuard
                {
                public:
                    RefCountCollector<328>* pRCC;
                };

                virtual ~VM();

                StringManager& GetStringManager() const { return StringManagerRef; }
                FlashUI& GetUI() const { return UI; }
                Instances::fl::Namespace& GetPublicNamespace() const { return *PublicNamespace.GetPtr(); }

                bool Initialized;
                bool InDestructor;
                bool LoadingAbcFile;
                StringManager& StringManagerRef;
                GCGuard GC;
                FlashUI& UI;
                int InInitializer;
                MemoryHeap* MHeap;
                SPtr<XMLSupport> XMLSupport_;
                ValueStack OpStack;
                ValueRegisterFile RegisterFile;
                ArrayDH<Value, 2> ScopeStack;
                bool HandleException;
                Value ExceptionObj;
                ArrayLH<Instances::fl::GlobalObject*, 2> GlobalObjects;
                ArrayPagedCC<CallFrame, 6, 64, 329> CallStack;
                SPtr<VMAppDomain> SystemDomain;
                SPtr<VMAppDomain> CurrentDomain;
                SPtr<Instances::fl::Namespace> PublicNamespace;
            };

            class ASVM : public VM
            {
            public:
                template <class T>
                bool ConstructInstance(SPtr<T>& result, Object* _class, unsigned argc, const Value* argv)
                {
                    return _constructInstance(reinterpret_cast<SPtr<Object>&>(result), _class, argc, argv);
                }

            private:
                bool _constructInstance(SPtr<Object>& result, Object* _class, unsigned argc, const Value* argv);
            };

            class Slots
            {
            public:
                struct Pair;
                struct SetTableType;

                unsigned __int64 FirstOwnSlotNum;
                const Slots* Parent;
                ArrayLH<Pair, 332> VArray;
                SetTableType* pSetTable;
            };

            class Traits : public GASRefCountBase, public Slots
            {
            public:
                VM& GetVM() const { return *pVM; }
                void* Alloc() const;
                bool IsUserDefined() const { return (((unsigned __int64)Flags >> 4) & 1) != 0; }

                AbsoluteIndex FirstOwnSlotInd;
                unsigned __int64 FixedValueSlotNumber;
                unsigned int MemSize;
                __int64 Flags;
                int TraitsType;
                VM* pVM;
            };

            class Object : public GASRefCountBase
            {
            public:
                enum SlotAttribute
                {
                    aDontEnum = 1
                };
                struct DynAttrsTableType;
                class UserDataHolder;

                virtual CheckResult SetProperty(const Multiname& prop_name, const Value& value);
                virtual CheckResult GetProperty(const Multiname& prop_name, Value& value);
                virtual void GetDynamicProperty(AbsoluteIndex ind, Value& value);
                virtual bool HasProperty(const Multiname& prop_name, bool check_prototype);
                virtual void GetDescendants(Instances::fl::XMLList& list, const Multiname& prop_name);
                virtual CheckResult DeleteProperty(const Multiname& prop_name);
                virtual void Call(const Value& _this, Value& result, unsigned argc, const Value* const argv);
                virtual CheckResult ExecutePropertyUnsafe(const Multiname& prop_name, Value& result, unsigned argc, const Value* argv);
                virtual void AS3Constructor(unsigned argc, const Value* argv);
                virtual void Construct(Value& _this, unsigned argc, const Value* argv, bool extCall);
                virtual void InitInstance(bool extCall);
                virtual void AddDynamicSlotValuePair(const Value& prop_name, const Value& v, SlotAttribute a);
                virtual void GetNextPropertyName(Value& name, GlobalSlotIndex ind) const;
                virtual GlobalSlotIndex GetNextDynPropIndex(GlobalSlotIndex ind) const;
                virtual void GetNextPropertyValue(Value& value, GlobalSlotIndex ind);
                virtual PropRef FindDynamicSlot(const Multiname& mn);
                virtual const SlotInfo* InitializeOnDemand(const SlotInfo* si, const ASString& name, const Instances::fl::Namespace& ns, UPInt& index);

                Traits& GetTraits() const { return *pTraits.GetPtr(); }
                VM& GetVM() const { return GetTraits().GetVM(); }

                SPtr<Traits> pTraits;
                DynAttrsTableType* pDynAttrsTable;
                UserDataHolder* pUserDataHolder;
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


                namespace fl_filters
                {
                    class BitmapFilter : public fl::Object
                    {
                    public:
                        virtual Render::Filter* GetFilterData() const;

                        Ptr<Render::Filter> FilterData;
                    };

                    class BevelFilter;
                }
            }

            namespace InstanceTraits
            {
                class Traits : public AS3::Traits
                {
                public:
                    SPtr<Instances::fl::Namespace> Ns;
                };

                namespace fl_filters
                {
                    class BevelFilter : public InstanceTraits::Traits
                    {
                    public:
                        static Pickable<Instances::fl_filters::BevelFilter> MakeInstance(BevelFilter& t);
                    };
                }
            }

            namespace Instances
            {
                namespace fl_filters
                {
                    class BevelFilter : public BitmapFilter
                    {
                        friend class InstanceTraits::fl_filters::BevelFilter;

                    protected:
                        BevelFilter(InstanceTraits::Traits& t);

                    public:
                        void angleGet(double& result) { result = GetBevelFilterData()->GetAngle() * 180.0 / 3.141592653589793; }
                        void angleSet(const Value& result, double value) { GetBevelFilterData()->SetAngleDistance((float)(((float)value * 3.141592653589793) / 180.0), GetBevelFilterData()->GetDistance()); }
                        void blurXGet(double& result) { result = TwipsToPixels(GetBevelFilterData()->GetParams().BlurX); }
                        void blurXSet(const Value& result, double value) { GetBevelFilterData()->GetParams().BlurX = PixelsToTwips((float)value); }
                        void blurYGet(double& result) { result = TwipsToPixels(GetBevelFilterData()->GetParams().BlurY); }
                        void blurYSet(const Value& result, double value) { GetBevelFilterData()->GetParams().BlurY = PixelsToTwips((float)value); }
                        void distanceGet(double& result) { result = TwipsToPixels(GetBevelFilterData()->GetDistance()); }
                        void distanceSet(const Value& result, double value) { GetBevelFilterData()->SetAngleDistance(GetBevelFilterData()->GetAngle(), PixelsToTwips((float)value)); }
                        void highlightAlphaGet(double& result) { result = GetBevelFilterData()->GetParams().Colors[1].GetAlpha() / 255.0; }
                        void highlightAlphaSet(const Value& result, double value) { GetBevelFilterData()->GetParams().Colors[1].SetAlpha((unsigned char)(unsigned long)(value * 255.0)); }
                        void highlightColorGet(unsigned long& result) { result = GetBevelFilterData()->GetParams().Colors[1].Raw & 0x00FFFFFF; }
                        void highlightColorSet(const Value& result, unsigned long value)
                        {
                            Render::Color& c = GetBevelFilterData()->GetParams().Colors[1];
                            c.SetColor(value, c.GetAlpha());
                        }
                        void knockoutGet(bool& result) { result = (GetBevelFilterData()->GetParams().Mode & Render::BlurFilterParams_Knockout) != 0; }
                        void knockoutSet(const Value& result, bool value) { GetBevelFilterData()->GetParams().Mode |= value ? Render::BlurFilterParams_Knockout : 0; }
                        void qualityGet(long& result) { result = GetBevelFilterData()->GetParams().Passes; }
                        void qualitySet(const Value& result, long value) { GetBevelFilterData()->GetParams().Passes = Alg::Min((unsigned)value, 15u); }
                        void shadowAlphaGet(double& result) { result = GetBevelFilterData()->GetParams().Colors[0].GetAlpha() / 255.0; }
                        void shadowAlphaSet(const Value& result, double value) { GetBevelFilterData()->GetParams().Colors[0].SetAlpha((unsigned char)(unsigned long)(value * 255.0)); }
                        void shadowColorGet(unsigned long& result) { result = GetBevelFilterData()->GetParams().Colors[0].Raw & 0x00FFFFFF; }
                        void shadowColorSet(const Value& result, unsigned long value)
                        {
                            Render::Color& c = GetBevelFilterData()->GetParams().Colors[0];
                            c.SetColor(value, c.GetAlpha());
                        }
                        void strengthGet(double& result) { result = GetBevelFilterData()->GetParams().Strength; }
                        void strengthSet(const Value& result, double value) { GetBevelFilterData()->GetParams().Strength = (float)value; }
                        void typeGet(ASString& result) { result = (GetBevelFilterData()->GetParams().Mode & Render::BlurFilterParams_Inner) != 0 ? "inner" : "outer"; }
                        void typeSet(const Value& result, const ASString& value)
                        {
                            if (!strcmp(value.ToCStr(), "inner"))
                                GetBevelFilterData()->GetParams().Mode |= Render::BlurFilterParams_Inner;
                            else if (!strcmp(value.ToCStr(), "outer"))
                                GetBevelFilterData()->GetParams().Mode &= ~Render::BlurFilterParams_Inner;
                            else if (!strcmp(value.ToCStr(), "full"))
                                GetVM().GetUI().Output(FlashUI::Output_Warning, "The method instance::BevelFilter::typeSet() - full is not implemented\n");
                        }
                        void clone(SPtr<BitmapFilter>& result);

                    protected:
                        virtual void AS3Constructor(unsigned argc, const Value* argv);

                    public:

                        Render::BevelFilter* GetBevelFilterData() const { return static_cast<Render::BevelFilter*>(GetFilterData()); }
                    };

                    // src: PC_PDB_2019 0x1423dd4b0
                    void BevelFilter::AS3Constructor(unsigned argc, const Value* argv)
                    {
                        double dist = 4.0;
                        double angl = 45.0;
                        unsigned long highC = 0xFFFFFF;
                        double highA = 1.0;
                        unsigned long shadowC = 0;
                        double shadowA = 1.0;
                        double blurX = 4.0;
                        double blurY = 4.0;
                        double stren = 1.0;
                        long qual = 1;
                        ASString type = GetVM().GetStringManager().CreateConstString("inner");
                        bool knockout = false;

                        if (argc >= 1 && !argv[0].Convert2Number(dist))
                            return;
                        if (argc >= 2 && !argv[1].Convert2Number(angl))
                            return;
                        if (argc >= 3 && !argv[2].Convert2UInt32(highC))
                            return;
                        if (argc >= 4 && !argv[3].Convert2Number(highA))
                            return;
                        if (argc >= 5 && !argv[4].Convert2UInt32(shadowC))
                            return;
                        if (argc >= 6 && !argv[5].Convert2Number(shadowA))
                            return;
                        if (argc >= 7 && !argv[6].Convert2Number(blurX))
                            return;
                        if (argc >= 8 && !argv[7].Convert2Number(blurY))
                            return;
                        if (argc >= 9 && !argv[8].Convert2Number(stren))
                            return;
                        if (argc >= 10 && !argv[9].Convert2Int32(qual))
                            return;
                        if (argc >= 11 && !argv[10].Convert2String(type))
                            return;
                        if (argc >= 12)
                            knockout = argv[11].Convert2Boolean();

                        Value result;
                        distanceSet(result, dist);
                        angleSet(result, angl);
                        highlightColorSet(result, highC);
                        highlightAlphaSet(result, highA);
                        shadowColorSet(result, shadowC);
                        shadowAlphaSet(result, shadowA);
                        blurXSet(result, blurX);
                        blurYSet(result, blurY);
                        strengthSet(result, stren);
                        qualitySet(result, qual);
                        typeSet(result, type);
                        knockoutSet(result, knockout);
                    }
                }
            }

            namespace InstanceTraits
            {
                namespace fl_filters
                {
                    inline Pickable<Instances::fl_filters::BevelFilter> BevelFilter::MakeInstance(BevelFilter& t)
                    {
                        return Pickable<Instances::fl_filters::BevelFilter>(new (t.Alloc()) Instances::fl_filters::BevelFilter(t));
                    }
                }
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_BevelFilter_AS3Constructor

// @f4 0x1423dd940  Scaleform/gfx/as3/obj/filters/as3_obj_filters_blurfilter.cpp:125
namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_BlurFilter_AS3Constructor {
namespace Scaleform
{
    typedef size_t UPInt;

    class RefCountImplCore
    {
    public:
        virtual ~RefCountImplCore();

        int RefCount;
    };

    template <class C, int Stat>
    class RefCountBase : public RefCountImplCore
    {
    };

    template <class C>
    class Ptr
    {
    public:
        C* GetPtr() const { return pObject; }

        C* pObject;
    };

    template <class T>
    inline T PixelsToTwips(T x) { return x * T(20); }

    namespace Alg
    {
        template <class T>
        inline const T Min(const T a, const T b) { return (a < b) ? a : b; }
    }

    namespace Render
    {
        template <class T>
        class Point
        {
        public:
            T x;
            T y;
        };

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

            unsigned char GetAlpha() const { return Channels.Alpha; }
            void SetAlpha(unsigned char a) { Channels.Alpha = a; }
            void SetColor(unsigned long raw, unsigned char alpha)
            {
                Raw = raw;
                Channels.Alpha = alpha;
            }

            union
            {
                Rgb32 Channels;
                unsigned long Raw;
            };
        };

        enum FilterType
        {
            Filter_None
        };

        enum BlurFilterModeFlags
        {
            BlurFilterParams_Knockout = 0x10,
            BlurFilterParams_Inner = 0x20
        };

        struct BlurFilterParams
        {
            unsigned int Mode;
            unsigned int Passes;
            float BlurX;
            float BlurY;
            Point<float> Offset;
            float Strength;
            Color Colors[2];
        };

        class Filter : public RefCountBase<Filter, 2>
        {
        public:
            FilterType Type;
            bool Frozen;
        };

        class BlurFilterImpl : public Filter
        {
        public:
            BlurFilterParams& GetParams() { return Params; }

            BlurFilterParams Params;
            float unk3c;
            float unk40;
        };

        class BlurFilter : public BlurFilterImpl
        {
        };
    }
    class MemoryHeap;

    namespace GFx
    {
        class ASStringManager;

        struct ASStringNode
        {
            void AddRef() { ++RefCount; }
            void Release()
            {
                if (--RefCount == 0)
                    ReleaseNode();
            }
            void ReleaseNode();

            const char* pData;
            ASStringManager* pManager;
            ASStringNode* pNextAlloc;
            unsigned int RefCount;
            unsigned int HashFlags;
            unsigned int Size;
        };

        class ASString
        {
        public:
            explicit ASString(ASStringNode* pnode) : pNode(pnode) { pNode->AddRef(); }
            ~ASString() { pNode->Release(); }

            ASStringNode* pNode;
        };

        class ASStringManager
        {
        public:
            ASStringNode* CreateConstStringNode(const char* pstr, UPInt length, unsigned long stringFlags);
            ASString CreateConstString(const char* pstr, UPInt length, unsigned long stringFlags = 0)
            {
                return ASString(CreateConstStringNode(pstr, length, stringFlags));
            }
            ASString CreateConstString(const char* pstr) { return CreateConstString(pstr, strlen(pstr)); }
        };

        namespace AS3
        {
            class CheckResult
            {
            public:
                CheckResult(bool result) : Result(result) {}
                ~CheckResult() {}
                operator bool() const { return Result; }

                bool Result;
            };

            template <int Stat>
            class RefCountCollector;

            template <int Stat>
            class RefCountBaseGC
            {
            public:
                enum
                {
                    Mask_RefCount = 0x3FFFFF,
                    Mask_Flags = 0x70400000
                };

                virtual void ForEachChild_GC(RefCountCollector<Stat>* prcc, void (*op)(RefCountCollector<Stat>*, const RefCountBaseGC<Stat>**)) const;
                virtual ~RefCountBaseGC();
                virtual void Finalize_GC();

                void AddRef() const
                {
                    ++RefCount;
                    RefCount &= ~Mask_Flags;
                }
                void Release() const
                {
                    if ((RefCount & Mask_RefCount) == 0)
                        return;
                    --RefCount;
                    ReleaseInternal();
                }

            private:
                void ReleaseInternal() const;

            public:
                RefCountBaseGC* pPrev;
                RefCountBaseGC* pNext;
                RefCountCollector<Stat>* pRCC;
                mutable unsigned int RefCount;
            };

            typedef RefCountBaseGC<328> GASRefCountBase;

            template <class T>
            class SPtr
            {
            public:
                SPtr() : pObject(NULL) {}
                ~SPtr()
                {
                    if (pObject)
                    {
                        if ((UPInt)pObject & 1)
                            pObject = (T*)((UPInt)pObject - 1);
                        else
                            pObject->Release();
                    }
                }

                SPtr& operator=(const SPtr& other)
                {
                    if (&other != this)
                    {
                        if (other.pObject)
                            other.pObject->AddRef();
                        if (pObject)
                        {
                            if ((UPInt)pObject & 1)
                                pObject = (T*)((UPInt)pObject - 1);
                            else
                                pObject->Release();
                        }
                        pObject = other.pObject;
                    }
                    return *this;
                }
                SPtr& operator=(T* p) { return SetPtr(p); }
                SPtr& SetPtr(T* p);

                T* operator->() const { return pObject; }
                T* GetPtr() const { return pObject; }

                T* pObject;
            };

            class Object;

            namespace Instances
            {
                namespace fl
                {
                    class Object;

                    class Namespace : public GASRefCountBase
                    {
                    };
                }
            }

            class Value
            {
            public:
                enum KindType
                {
                    kUndefined,
                    kBoolean,
                    kInt,
                    kUInt,
                    kNumber,
                    kThunk,
                    kVTableInd,
                    kInstanceTraits,
                    kClassTraits,
                    kNamespaceSet,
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
                    kKindMask = 0x1F,
                    kWeakRef = 0x200
                };

                Value() : Flags(kUndefined), Bonus(NULL) {}
                Value(const ASString& v);
                Value(bool v) : Flags(kBoolean), Bonus(NULL) { value.VBool = v; }
                ~Value()
                {
                    if (IsRefCounted())
                    {
                        if (IsWeakRef())
                            ReleaseWeakRef();
                        else
                            ReleaseInternal();
                    }
                }

                void Assign(const Value& other);
                Value& operator=(const Value& other)
                {
                    Assign(other);
                    return *this;
                }

                KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
                bool IsRefCounted() const { return GetKind() > kNamespaceSet; }
                bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }
                bool IsObject() const { KindType k = GetKind(); return k == kObject || k == kClass || k == kFunction || k == kThunkFunction; }
                Instances::fl::Object* GetObject() const { return value.VObj; }
                unsigned int AsUInt() const { return value.VUInt; }

                CheckResult ToUInt32Value();
                CheckResult Convert2String(ASString& result) const;
                CheckResult Convert2UInt32(unsigned long& result) const;
                CheckResult Convert2Int32(long& result) const;
                CheckResult Convert2Number(double& result) const;
                bool Convert2Boolean() const;

            private:
                void ReleaseWeakRef();
                void ReleaseInternal();

            public:
                unsigned int Flags;
                void* Bonus;
                union
                {
                    bool VBool;
                    unsigned int VUInt;
                    Instances::fl::Object* VObj;
                    unsigned __int64 VU64[2];
                } value;
            };

            class Multiname
            {
            public:
                Multiname(Instances::fl::Namespace& ns, const Value& name);

                unsigned int Kind;
                SPtr<Instances::fl::Namespace> Obj;
                Value Name;
            };

            class Traits;
            class VMAbcFile;
            class VMAppDomain;
            class XMLSupport;
            class FlashUI;
            class SlotInfo;
            class PropRef;

            class AbsoluteIndex
            {
            public:
                __int64 Index;
            };

            class GlobalSlotIndex
            {
            public:
                UPInt Index;
            };

            namespace Instances
            {
                namespace fl
                {
                    class XMLList;
                    class GlobalObject;
                }
            }

            namespace Abc
            {
                class MbiInd
                {
                public:
                    long Ind;
                };
            }

            struct ArrayDefaultPolicy
            {
                UPInt Capacity;
            };

            // Scaleform::ArrayLH<T,SID>: ArrayBase<ArrayData<T, AllocatorLH<T,SID> > > (Data, Size, Policy).
            template <class T, int SID>
            class ArrayLH
            {
            public:
                T* Data;
                UPInt Size;
                ArrayDefaultPolicy Policy;
            };

            // Scaleform::ArrayDH<T,SID>: ArrayBase<ArrayDataDH<T, AllocatorDH<T,SID> > > (Data, Size, Policy, pHeap).
            template <class T, int SID>
            class ArrayDH
            {
            public:
                T* Data;
                UPInt Size;
                ArrayDefaultPolicy Policy;
                MemoryHeap* pHeap;
            };

            template <class T, int SID>
            struct AllocatorPagedCC
            {
            };

            // Scaleform::ArrayPagedCC<T,PageSh,PtrPoolInc,SID> = ArrayPagedBase<T, PageSh, PtrPoolInc, AllocatorPagedCC<T,SID> >:
            // Size @8, NumPages @0x10, MaxPages @0x18, Pages @0x20 (read by its ClearAndRelease 0x142084d90), then DefaultValue.
            template <class T, int PageSh, int PtrPoolInc, int SID>
            class ArrayPagedCC
            {
            public:
                AllocatorPagedCC<T, SID> Allocator;
                UPInt Size;
                UPInt NumPages;
                UPInt MaxPages;
                T** Pages;
                T DefaultValue;
            };

            class VSBase
            {
            public:
                Value* pCurrent;
                Value* pStack;
            };

            class ValueStack : public VSBase
            {
            public:
                struct Page;

                Page* pCurrentPage;
                Page* pReserved;
            };

            class VRFBase
            {
            public:
                Value* pRF;
                UPInt ReservedNum;
            };

            class ValueRegisterFile : public VRFBase
            {
            public:
                struct Page;

                unsigned short MaxReservedPageSize;
                unsigned short MaxAllocatedPageSize;
                Page* pCurrentPage;
                Page* pReserved;
            };

            class CallFrame
            {
            public:
                bool DiscardResult;
                bool ACopy;
                unsigned __int64 ScopeStackBaseInd;
                const unsigned __int64* CP;
                ValueRegisterFile* pRegisterFile;
                MemoryHeap* pHeap;
                VMAbcFile* pFile;
                Abc::MbiInd MBIIndex;
                const ArrayDH<Value, 2>* pSavedScope;
                const Traits* OriginationTraits;
                ArrayDH<Value, 2>* pScopeStack;
                Value* PrevInitialStackPos;
                SPtr<Instances::fl::Namespace> DefXMLNamespace;
                Value* PrevFirstStackPos;
                Value Invoker;
            };

            enum BuiltinType
            {
                NumBuiltins = 65
            };

            template <class T, int Count>
            class ASStringBuiltinManagerT
            {
            public:
                ASStringNode* Builtins[Count];
                ASStringManager* pStringManager;
            };

            class StringManager : public ASStringBuiltinManagerT<BuiltinType, 65>
            {
            public:
                ASString CreateConstString(const char* pstr) { return pStringManager->CreateConstString(pstr); }
            };

            class VM
            {
            public:
                class GCGuard
                {
                public:
                    RefCountCollector<328>* pRCC;
                };

                virtual ~VM();

                StringManager& GetStringManager() const { return StringManagerRef; }
                Instances::fl::Namespace& GetPublicNamespace() const { return *PublicNamespace.GetPtr(); }

                bool Initialized;
                bool InDestructor;
                bool LoadingAbcFile;
                StringManager& StringManagerRef;
                GCGuard GC;
                FlashUI& UI;
                int InInitializer;
                MemoryHeap* MHeap;
                SPtr<XMLSupport> XMLSupport_;
                ValueStack OpStack;
                ValueRegisterFile RegisterFile;
                ArrayDH<Value, 2> ScopeStack;
                bool HandleException;
                Value ExceptionObj;
                ArrayLH<Instances::fl::GlobalObject*, 2> GlobalObjects;
                ArrayPagedCC<CallFrame, 6, 64, 329> CallStack;
                SPtr<VMAppDomain> SystemDomain;
                SPtr<VMAppDomain> CurrentDomain;
                SPtr<Instances::fl::Namespace> PublicNamespace;
            };

            class ASVM : public VM
            {
            public:
                template <class T>
                bool ConstructInstance(SPtr<T>& result, Object* _class, unsigned argc, const Value* argv)
                {
                    return _constructInstance(reinterpret_cast<SPtr<Object>&>(result), _class, argc, argv);
                }

            private:
                bool _constructInstance(SPtr<Object>& result, Object* _class, unsigned argc, const Value* argv);
            };

            class Slots
            {
            public:
                struct Pair;
                struct SetTableType;

                unsigned __int64 FirstOwnSlotNum;
                const Slots* Parent;
                ArrayLH<Pair, 332> VArray;
                SetTableType* pSetTable;
            };

            class Traits : public GASRefCountBase, public Slots
            {
            public:
                VM& GetVM() const { return *pVM; }
                bool IsUserDefined() const { return (((unsigned __int64)Flags >> 4) & 1) != 0; }

                AbsoluteIndex FirstOwnSlotInd;
                unsigned __int64 FixedValueSlotNumber;
                unsigned int MemSize;
                __int64 Flags;
                int TraitsType;
                VM* pVM;
            };

            class Object : public GASRefCountBase
            {
            public:
                enum SlotAttribute
                {
                    aDontEnum = 1
                };
                struct DynAttrsTableType;
                class UserDataHolder;

                virtual CheckResult SetProperty(const Multiname& prop_name, const Value& value);
                virtual CheckResult GetProperty(const Multiname& prop_name, Value& value);
                virtual void GetDynamicProperty(AbsoluteIndex ind, Value& value);
                virtual bool HasProperty(const Multiname& prop_name, bool check_prototype);
                virtual void GetDescendants(Instances::fl::XMLList& list, const Multiname& prop_name);
                virtual CheckResult DeleteProperty(const Multiname& prop_name);
                virtual void Call(const Value& _this, Value& result, unsigned argc, const Value* const argv);
                virtual CheckResult ExecutePropertyUnsafe(const Multiname& prop_name, Value& result, unsigned argc, const Value* argv);
                virtual void AS3Constructor(unsigned argc, const Value* argv);
                virtual void Construct(Value& _this, unsigned argc, const Value* argv, bool extCall);
                virtual void InitInstance(bool extCall);
                virtual void AddDynamicSlotValuePair(const Value& prop_name, const Value& v, SlotAttribute a);
                virtual void GetNextPropertyName(Value& name, GlobalSlotIndex ind) const;
                virtual GlobalSlotIndex GetNextDynPropIndex(GlobalSlotIndex ind) const;
                virtual void GetNextPropertyValue(Value& value, GlobalSlotIndex ind);
                virtual PropRef FindDynamicSlot(const Multiname& mn);
                virtual const SlotInfo* InitializeOnDemand(const SlotInfo* si, const ASString& name, const Instances::fl::Namespace& ns, UPInt& index);

                Traits& GetTraits() const { return *pTraits.GetPtr(); }
                VM& GetVM() const { return GetTraits().GetVM(); }

                SPtr<Traits> pTraits;
                DynAttrsTableType* pDynAttrsTable;
                UserDataHolder* pUserDataHolder;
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


                namespace fl_filters
                {
                    class BitmapFilter : public fl::Object
                    {
                    public:
                        Ptr<Render::Filter> FilterData;
                    };

                    class BlurFilter : public BitmapFilter
                    {
                    public:
                        void blurXSet(const Value& result, double value) { GetBlurFilterData()->GetParams().BlurX = PixelsToTwips((float)value); }
                        void blurYSet(const Value& result, double value) { GetBlurFilterData()->GetParams().BlurY = PixelsToTwips((float)value); }
                        void qualitySet(const Value& result, long value) { GetBlurFilterData()->GetParams().Passes = Alg::Min((unsigned)(short)value, 15u); }

                        Render::BlurFilter* GetBlurFilterData() const { return static_cast<Render::BlurFilter*>(FilterData.GetPtr()); }

                    protected:
                        virtual void AS3Constructor(unsigned argc, const Value* argv);
                    };

                    // src: PC_PDB_2019 0x1423dd940
                    void BlurFilter::AS3Constructor(unsigned argc, const Value* argv)
                    {
                        Value result;
                        double bx = 4.0;
                        double by = 4.0;
                        long qual = 1;

                        if (argc >= 1 && !argv[0].Convert2Number(bx))
                            return;
                        if (argc >= 2 && !argv[1].Convert2Number(by))
                            return;
                        if (argc >= 3 && !argv[2].Convert2Int32(qual))
                            return;

                        blurXSet(result, bx);
                        blurYSet(result, by);
                        qualitySet(result, qual);
                    }
                }
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_BlurFilter_AS3Constructor

// @f4 0x1423ddaf0  Scaleform/gfx/as3/obj/filters/as3_obj_filters_displacementmapfilter.cpp:301
namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_DisplacementMapFilter_AS3Constructor {
namespace Scaleform
{
    typedef size_t UPInt;

    class RefCountImplCore
    {
    public:
        virtual ~RefCountImplCore();

        int RefCount;
    };

    template <class C, int Stat>
    class RefCountBase : public RefCountImplCore
    {
    };

    template <class C>
    class Ptr
    {
    public:
        C* GetPtr() const { return pObject; }

        C* pObject;
    };

    template <class T>
    inline T PixelsToTwips(T x) { return x * T(20); }
    template <class T>
    inline T TwipsToPixels(T x) { return x * T(0.05); }

    namespace Alg
    {
        template <class T>
        inline const T Min(const T a, const T b) { return (a < b) ? a : b; }
    }

    namespace Render
    {
        template <class T>
        class Point
        {
        public:
            Point() {}
            Point(T x_, T y_) : x(x_), y(y_) {}
            Point& operator=(const Point& o)
            {
                x = o.x;
                y = o.y;
                return *this;
            }

            T x;
            T y;
        };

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

            Color() {}
            Color(unsigned long raw) { Raw = raw; }
            unsigned char GetRed() const { return Channels.Red; }
            unsigned char GetGreen() const { return Channels.Green; }
            unsigned char GetBlue() const { return Channels.Blue; }
            void SetRGB(unsigned char r, unsigned char g, unsigned char b) { Channels.Red = r; Channels.Green = g; Channels.Blue = b; }
            void SetRGB(unsigned long raw) { Channels.Red = (unsigned char)(raw >> 16); Channels.Green = (unsigned char)(raw >> 8); Channels.Blue = (unsigned char)raw; }
            void SetRGB2(unsigned long raw) { Color c(raw); Channels.Red = c.Channels.Red; Channels.Green = c.Channels.Green; Channels.Blue = c.Channels.Blue; }
            unsigned char GetAlpha() const { return Channels.Alpha; }
            void SetAlpha(unsigned char a) { Channels.Alpha = a; }
            void SetColor(unsigned long raw, unsigned char alpha)
            {
                Raw = raw;
                Channels.Alpha = alpha;
            }

            union
            {
                Rgb32 Channels;
                unsigned long Raw;
            };
        };

        enum FilterType
        {
            Filter_None
        };

        enum BlurFilterModeFlags
        {
            BlurFilterParams_Knockout = 0x10,
            BlurFilterParams_Inner = 0x20,
            BlurFilterParams_HideObject = 0x40
        };

        struct BlurFilterParams
        {
            unsigned int Mode;
            unsigned int Passes;
            float BlurX;
            float BlurY;
            Point<float> Offset;
            float Strength;
            Color Colors[2];
        };

        class Filter : public RefCountBase<Filter, 2>
        {
        public:
            FilterType Type;
            bool Frozen;
        };

        class BlurFilterImpl : public Filter
        {
        public:
            BlurFilterParams& GetParams() { return Params; }

            BlurFilterParams Params;
            float GetAngle() const { return Angle; }
            float GetDistance() const { return Distance; }
            void SetAngleDistance(float angle, float distance)
            {
                Angle = angle;
                Distance = distance;
                Params.Offset = Point<float>(cosf(angle) * distance, sinf(angle) * distance);
            }

            float Distance;
            float Angle;
        };

        class BevelFilter : public BlurFilterImpl
        {
        };

        class Image;

        enum DisplacementMode
        {
            DisplacementMode_Wrap,
            DisplacementMode_Clamp,
            DisplacementMode_Ignore,
            DisplacementMode_Color
        };

        class DisplacementMapFilter : public Filter
        {
        public:
            Ptr<Image> DisplacementMap;
            Point<float> MapPoint;
            unsigned ColorCompX;
            unsigned ColorCompY;
            DisplacementMode Mode;
            float ScaleX;
            float ScaleY;
            Color ColorValue;
        };
    }
    class MemoryHeap;

    namespace GFx
    {
        class ASStringManager;

        struct ASStringNode
        {
            void AddRef() { ++RefCount; }
            void Release()
            {
                if (--RefCount == 0)
                    ReleaseNode();
            }
            void ReleaseNode();

            const char* pData;
            ASStringManager* pManager;
            ASStringNode* pNextAlloc;
            unsigned int RefCount;
            unsigned int HashFlags;
            unsigned int Size;
        };

        class ASString
        {
        public:
            explicit ASString(ASStringNode* pnode) : pNode(pnode) { pNode->AddRef(); }
            ~ASString() { pNode->Release(); }

            const char* ToCStr() const { return pNode->pData; }
            void operator=(const char* str);

            ASStringNode* pNode;
        };

        class ASStringManager : public RefCountBase<ASStringManager, 324>
        {
        public:
            struct StringSetTableType;
            struct StringNodePage;
            struct TextPage;
            struct TextPageEntry;

            ASString CreateEmptyString() { return ASString(&EmptyStringNode); }

            StringSetTableType* pStringSetTable;
            MemoryHeap* pHeap;
            ASStringNode* pFreeStringNodes;
            StringNodePage* pStringNodePages;
            TextPageEntry* pFreeTextBuffers;
            TextPage* pTextBufferPages;
            ASStringNode EmptyStringNode;
            ASStringNode NullStringNode;

            ASStringNode* CreateConstStringNode(const char* pstr, UPInt length, unsigned long stringFlags);
            ASString CreateConstString(const char* pstr, UPInt length, unsigned long stringFlags = 0)
            {
                return ASString(CreateConstStringNode(pstr, length, stringFlags));
            }
            ASString CreateConstString(const char* pstr) { return CreateConstString(pstr, strlen(pstr)); }
        };

        namespace AS3
        {
            class CheckResult
            {
            public:
                CheckResult(bool result) : Result(result) {}
                ~CheckResult() {}
                operator bool() const { return Result; }

                bool Result;
            };

            template <int Stat>
            class RefCountCollector;

            template <int Stat>
            class RefCountBaseGC
            {
            public:
                enum
                {
                    Mask_RefCount = 0x3FFFFF,
                    Mask_Flags = 0x70400000
                };

                virtual void ForEachChild_GC(RefCountCollector<Stat>* prcc, void (*op)(RefCountCollector<Stat>*, const RefCountBaseGC<Stat>**)) const;
                virtual ~RefCountBaseGC();
                virtual void Finalize_GC();

                void AddRef() const
                {
                    ++RefCount;
                    RefCount &= ~Mask_Flags;
                }
                void Release() const
                {
                    if ((RefCount & Mask_RefCount) == 0)
                        return;
                    --RefCount;
                    ReleaseInternal();
                }

            private:
                void ReleaseInternal() const;

            public:
                RefCountBaseGC* pPrev;
                RefCountBaseGC* pNext;
                RefCountCollector<Stat>* pRCC;
                mutable unsigned int RefCount;
            };

            typedef RefCountBaseGC<328> GASRefCountBase;

            template <class T>
            class Pickable
            {
            public:
                explicit Pickable(T* p) : pV(p) {}
                T* GetPtr() const { return pV; }
                T* operator->() const { return pV; }

                T* pV;
            };

            template <class T>
            class SPtr
            {
            public:
                SPtr() : pObject(NULL) {}
                ~SPtr()
                {
                    if (pObject)
                    {
                        if ((UPInt)pObject & 1)
                            pObject = (T*)((UPInt)pObject - 1);
                        else
                            pObject->Release();
                    }
                }

                SPtr& operator=(const SPtr& other)
                {
                    if (&other != this)
                    {
                        if (other.pObject)
                            other.pObject->AddRef();
                        if (pObject)
                        {
                            if ((UPInt)pObject & 1)
                                pObject = (T*)((UPInt)pObject - 1);
                            else
                                pObject->Release();
                        }
                        pObject = other.pObject;
                    }
                    return *this;
                }
                SPtr& operator=(T* p) { return SetPtr(p); }
                SPtr& SetPtr(T* p);
                template <class R>
                SPtr& operator=(const Pickable<R>& other)
                {
                    if (other.GetPtr() != pObject)
                    {
                        if (pObject)
                        {
                            if ((UPInt)pObject & 1)
                                pObject = (T*)((UPInt)pObject - 1);
                            else
                                pObject->Release();
                        }
                        pObject = other.GetPtr();
                    }
                    return *this;
                }

                T* operator->() const { return pObject; }
                T* GetPtr() const { return pObject; }

                T* pObject;
            };

            class Object;

            namespace Instances
            {
                namespace fl
                {
                    class Object;

                    class Namespace : public GASRefCountBase
                    {
                    };
                }
            }

            class Value
            {
            public:
                enum KindType
                {
                    kUndefined,
                    kBoolean,
                    kInt,
                    kUInt,
                    kNumber,
                    kThunk,
                    kVTableInd,
                    kInstanceTraits,
                    kClassTraits,
                    kNamespaceSet,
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
                    kKindMask = 0x1F,
                    kWeakRef = 0x200
                };

                Value() : Flags(kUndefined), Bonus(NULL) {}
                Value(const ASString& v);
                Value(bool v) : Flags(kBoolean), Bonus(NULL) { value.VBool = v; }
                ~Value()
                {
                    if (IsRefCounted())
                    {
                        if (IsWeakRef())
                            ReleaseWeakRef();
                        else
                            ReleaseInternal();
                    }
                }

                void Assign(const Value& other);
                Value& operator=(const Value& other)
                {
                    Assign(other);
                    return *this;
                }

                KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
                bool IsRefCounted() const { return GetKind() > kNamespaceSet; }
                bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }
                bool IsObject() const { KindType k = GetKind(); return k == kObject || k == kClass || k == kFunction || k == kThunkFunction; }
                Instances::fl::Object* GetObject() const { return value.VObj; }
                unsigned int AsUInt() const { return value.VUInt; }

                CheckResult ToUInt32Value();
                CheckResult Convert2String(ASString& result) const;
                CheckResult Convert2UInt32(unsigned long& result) const;
                CheckResult Convert2Int32(long& result) const;
                CheckResult Convert2Number(double& result) const;
                bool Convert2Boolean() const;

            private:
                void ReleaseWeakRef();
                void ReleaseInternal();

            public:
                unsigned int Flags;
                void* Bonus;
                union
                {
                    bool VBool;
                    unsigned int VUInt;
                    Instances::fl::Object* VObj;
                    unsigned __int64 VU64[2];
                } value;
            };

            class Multiname
            {
            public:
                Multiname(Instances::fl::Namespace& ns, const Value& name);

                unsigned int Kind;
                SPtr<Instances::fl::Namespace> Obj;
                Value Name;
            };

            class Traits;
            class VMAbcFile;
            class VMAppDomain;
            class XMLSupport;
            class FlashUI
            {
            public:
                enum OutputMessageType
                {
                    Output_Message,
                    Output_Error,
                    Output_Warning,
                    Output_Action
                };

                virtual ~FlashUI();
                virtual void Output(OutputMessageType type, const char* msg) = 0;
            };
            class SlotInfo;
            class PropRef;

            class AbsoluteIndex
            {
            public:
                __int64 Index;
            };

            class GlobalSlotIndex
            {
            public:
                UPInt Index;
            };

            namespace Instances
            {
                namespace fl
                {
                    class XMLList;
                    class GlobalObject;
                }
            }

            namespace Abc
            {
                class MbiInd
                {
                public:
                    long Ind;
                };
            }

            struct ArrayDefaultPolicy
            {
                UPInt Capacity;
            };

            // Scaleform::ArrayLH<T,SID>: ArrayBase<ArrayData<T, AllocatorLH<T,SID> > > (Data, Size, Policy).
            template <class T, int SID>
            class ArrayLH
            {
            public:
                T* Data;
                UPInt Size;
                ArrayDefaultPolicy Policy;
            };

            // Scaleform::ArrayDH<T,SID>: ArrayBase<ArrayDataDH<T, AllocatorDH<T,SID> > > (Data, Size, Policy, pHeap).
            template <class T, int SID>
            class ArrayDH
            {
            public:
                T* Data;
                UPInt Size;
                ArrayDefaultPolicy Policy;
                MemoryHeap* pHeap;
            };

            template <class T, int SID>
            struct AllocatorPagedCC
            {
            };

            // Scaleform::ArrayPagedCC<T,PageSh,PtrPoolInc,SID> = ArrayPagedBase<T, PageSh, PtrPoolInc, AllocatorPagedCC<T,SID> >:
            // Size @8, NumPages @0x10, MaxPages @0x18, Pages @0x20 (read by its ClearAndRelease 0x142084d90), then DefaultValue.
            template <class T, int PageSh, int PtrPoolInc, int SID>
            class ArrayPagedCC
            {
            public:
                AllocatorPagedCC<T, SID> Allocator;
                UPInt Size;
                UPInt NumPages;
                UPInt MaxPages;
                T** Pages;
                T DefaultValue;
            };

            class VSBase
            {
            public:
                Value* pCurrent;
                Value* pStack;
            };

            class ValueStack : public VSBase
            {
            public:
                struct Page;

                Page* pCurrentPage;
                Page* pReserved;
            };

            class VRFBase
            {
            public:
                Value* pRF;
                UPInt ReservedNum;
            };

            class ValueRegisterFile : public VRFBase
            {
            public:
                struct Page;

                unsigned short MaxReservedPageSize;
                unsigned short MaxAllocatedPageSize;
                Page* pCurrentPage;
                Page* pReserved;
            };

            class CallFrame
            {
            public:
                bool DiscardResult;
                bool ACopy;
                unsigned __int64 ScopeStackBaseInd;
                const unsigned __int64* CP;
                ValueRegisterFile* pRegisterFile;
                MemoryHeap* pHeap;
                VMAbcFile* pFile;
                Abc::MbiInd MBIIndex;
                const ArrayDH<Value, 2>* pSavedScope;
                const Traits* OriginationTraits;
                ArrayDH<Value, 2>* pScopeStack;
                Value* PrevInitialStackPos;
                SPtr<Instances::fl::Namespace> DefXMLNamespace;
                Value* PrevFirstStackPos;
                Value Invoker;
            };

            enum BuiltinType
            {
                NumBuiltins = 65
            };

            template <class T, int Count>
            class ASStringBuiltinManagerT
            {
            public:
                ASStringNode* Builtins[Count];
                ASStringManager* pStringManager;
            };

            class StringManager : public ASStringBuiltinManagerT<BuiltinType, 65>
            {
            public:
                ASString CreateConstString(const char* pstr) { return pStringManager->CreateConstString(pstr); }
                ASString CreateEmptyString() { return pStringManager->CreateEmptyString(); }
            };

            class VM
            {
            public:
                class GCGuard
                {
                public:
                    RefCountCollector<328>* pRCC;
                };

                virtual ~VM();

                enum ErrorID
                {
                    eCheckTypeFailedError = 1508
                };

                class Error
                {
                public:
                    Error(ErrorID id, VM& vm);

                    ErrorID ID;
                    ASString Message;
                };

                // VM::ThrowError (unnamed in the symbol map)
                void ThrowArgumentError(const Error& e);
                void ThrowError(const Error& e) { ThrowArgumentError(e); }
                bool IsOfType(const Value& v, const char* type_name, VMAppDomain& appDomain);
                VMAppDomain& GetCurrentAppDomain() const { return *CurrentDomain.GetPtr(); }

                StringManager& GetStringManager() const { return StringManagerRef; }
                FlashUI& GetUI() const { return UI; }
                Instances::fl::Namespace& GetPublicNamespace() const { return *PublicNamespace.GetPtr(); }

                bool Initialized;
                bool InDestructor;
                bool LoadingAbcFile;
                StringManager& StringManagerRef;
                GCGuard GC;
                FlashUI& UI;
                int InInitializer;
                MemoryHeap* MHeap;
                SPtr<XMLSupport> XMLSupport_;
                ValueStack OpStack;
                ValueRegisterFile RegisterFile;
                ArrayDH<Value, 2> ScopeStack;
                bool HandleException;
                Value ExceptionObj;
                ArrayLH<Instances::fl::GlobalObject*, 2> GlobalObjects;
                ArrayPagedCC<CallFrame, 6, 64, 329> CallStack;
                SPtr<VMAppDomain> SystemDomain;
                SPtr<VMAppDomain> CurrentDomain;
                SPtr<Instances::fl::Namespace> PublicNamespace;
            };

            class ASVM : public VM
            {
            public:
                template <class T>
                bool ConstructInstance(SPtr<T>& result, Object* _class, unsigned argc, const Value* argv)
                {
                    return _constructInstance(reinterpret_cast<SPtr<Object>&>(result), _class, argc, argv);
                }

            private:
                bool _constructInstance(SPtr<Object>& result, Object* _class, unsigned argc, const Value* argv);
            };

            class Slots
            {
            public:
                struct Pair;
                struct SetTableType;

                unsigned __int64 FirstOwnSlotNum;
                const Slots* Parent;
                ArrayLH<Pair, 332> VArray;
                SetTableType* pSetTable;
            };

            class Traits : public GASRefCountBase, public Slots
            {
            public:
                VM& GetVM() const { return *pVM; }
                void* Alloc() const;
                bool IsUserDefined() const { return (((unsigned __int64)Flags >> 4) & 1) != 0; }

                AbsoluteIndex FirstOwnSlotInd;
                unsigned __int64 FixedValueSlotNumber;
                unsigned int MemSize;
                __int64 Flags;
                int TraitsType;
                VM* pVM;
            };

            class Object : public GASRefCountBase
            {
            public:
                enum SlotAttribute
                {
                    aDontEnum = 1
                };
                struct DynAttrsTableType;
                class UserDataHolder;

                virtual CheckResult SetProperty(const Multiname& prop_name, const Value& value);
                virtual CheckResult GetProperty(const Multiname& prop_name, Value& value);
                virtual void GetDynamicProperty(AbsoluteIndex ind, Value& value);
                virtual bool HasProperty(const Multiname& prop_name, bool check_prototype);
                virtual void GetDescendants(Instances::fl::XMLList& list, const Multiname& prop_name);
                virtual CheckResult DeleteProperty(const Multiname& prop_name);
                virtual void Call(const Value& _this, Value& result, unsigned argc, const Value* const argv);
                virtual CheckResult ExecutePropertyUnsafe(const Multiname& prop_name, Value& result, unsigned argc, const Value* argv);
                virtual void AS3Constructor(unsigned argc, const Value* argv);
                virtual void Construct(Value& _this, unsigned argc, const Value* argv, bool extCall);
                virtual void InitInstance(bool extCall);
                virtual void AddDynamicSlotValuePair(const Value& prop_name, const Value& v, SlotAttribute a);
                virtual void GetNextPropertyName(Value& name, GlobalSlotIndex ind) const;
                virtual GlobalSlotIndex GetNextDynPropIndex(GlobalSlotIndex ind) const;
                virtual void GetNextPropertyValue(Value& value, GlobalSlotIndex ind);
                virtual PropRef FindDynamicSlot(const Multiname& mn);
                virtual const SlotInfo* InitializeOnDemand(const SlotInfo* si, const ASString& name, const Instances::fl::Namespace& ns, UPInt& index);

                Traits& GetTraits() const { return *pTraits.GetPtr(); }
                VM& GetVM() const { return GetTraits().GetVM(); }

                SPtr<Traits> pTraits;
                DynAttrsTableType* pDynAttrsTable;
                UserDataHolder* pUserDataHolder;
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


                namespace fl_display
                {
                    class BitmapData;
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

                namespace fl_filters
                {
                    class BitmapFilter : public fl::Object
                    {
                    public:
                        virtual Render::Filter* GetFilterData() const;

                        Ptr<Render::Filter> FilterData;
                    };

                    class DisplacementMapFilter : public BitmapFilter
                    {
                    public:
                        void alphaSet(const Value& result, double value) { GetDisplacementMapFilterData()->ColorValue.SetAlpha((unsigned char)(unsigned long)((float)value * 255.0f)); }
                        void colorSet(const Value& result, unsigned long value)
                        {
                            Render::Color t(value);
 Render::Color& c = GetDisplacementMapFilterData()->ColorValue;
 c.SetRGB(t.GetRed(), t.GetGreen(), t.GetBlue());
                        }
                        void componentXSet(const Value& result, unsigned long value) { GetDisplacementMapFilterData()->ColorCompX = value; }
                        void componentYSet(const Value& result, unsigned long value) { GetDisplacementMapFilterData()->ColorCompY = value; }
                        void mapBitmapSet(const Value& result, Instances::fl_display::BitmapData* value);
                        void mapPointSet(const Value& result, Instances::fl_geom::Point* value)
                        {
                            if (value)
                                GetDisplacementMapFilterData()->MapPoint = Render::Point<float>((float)value->x, (float)value->y);
                            else
                                GetDisplacementMapFilterData()->MapPoint = Render::Point<float>(0, 0);
                        }
                        void modeSet(const Value& result, const ASString& value)
                        {
                            if (!strcmp(value.ToCStr(), "wrap"))
                                GetDisplacementMapFilterData()->Mode = Render::DisplacementMode_Wrap;
                            else if (!strcmp(value.ToCStr(), "clamp"))
                                GetDisplacementMapFilterData()->Mode = Render::DisplacementMode_Wrap;
                            else if (!strcmp(value.ToCStr(), "ignore"))
                                GetDisplacementMapFilterData()->Mode = Render::DisplacementMode_Wrap;
                            else if (!strcmp(value.ToCStr(), "color"))
                                GetDisplacementMapFilterData()->Mode = Render::DisplacementMode_Wrap;
                            else
                                GetDisplacementMapFilterData()->Mode = Render::DisplacementMode_Wrap;
                        }
                        void scaleXSet(const Value& result, double value) { GetDisplacementMapFilterData()->ScaleX = (float)value; }
                        void scaleYSet(const Value& result, double value) { GetDisplacementMapFilterData()->ScaleY = (float)value; }

                    protected:
                        virtual void AS3Constructor(unsigned argc, const Value* argv);

                    public:
                        Render::DisplacementMapFilter* GetDisplacementMapFilterData() const { return static_cast<Render::DisplacementMapFilter*>(FilterData.GetPtr()); }

                        SPtr<Instances::fl_display::BitmapData> MapBitmap;
                    };

                    // src: PC_PDB_2019 0x1423ddaf0
                    void DisplacementMapFilter::AS3Constructor(unsigned argc, const Value* argv)
                    {
                        Value tempResult;
                        Instances::fl_display::BitmapData* mapBitmap = NULL;
                        Instances::fl_geom::Point* mapPoint = NULL;
                        unsigned long componentX = 0;
                        unsigned long componentY = 0;
                        double scaleX = 0.0;
                        double scaleY = 0.0;
                        ASString mode = GetVM().GetStringManager().CreateConstString("wrap");
                        unsigned long color = 0;
                        double alpha = 0.0;

                        if (argc >= 1)
                        {
                            if (GetVM().IsOfType(argv[0], "flash.display.BitmapData", GetVM().GetCurrentAppDomain()))
                                mapBitmap = reinterpret_cast<Instances::fl_display::BitmapData*>(argv[0].GetObject());
                            else
                                return GetVM().ThrowError(VM::Error(VM::eCheckTypeFailedError, GetVM()));
                        }
                        if (argc >= 2)
                        {
                            if (!GetVM().IsOfType(argv[1], "flash.geom.Point", GetVM().GetCurrentAppDomain()))
                                return GetVM().ThrowError(VM::Error(VM::eCheckTypeFailedError, GetVM()));
                            mapPoint = static_cast<Instances::fl_geom::Point*>(argv[1].GetObject());
                        }
                        if (argc >= 3 && !argv[2].Convert2UInt32(componentX))
                            return;
                        if (argc >= 4 && !argv[3].Convert2UInt32(componentY))
                            return;
                        if (argc >= 5 && !argv[4].Convert2Number(scaleX))
                            return;
                        if (argc >= 6 && !argv[5].Convert2Number(scaleY))
                            return;
                        if (argc >= 7 && !argv[6].Convert2String(mode))
                            return;
                        if (argc >= 8 && !argv[7].Convert2UInt32(color))
                            return;
                        if (argc >= 9 && !argv[8].Convert2Number(alpha))
                            return;

                        mapBitmapSet(tempResult, mapBitmap);
                        mapPointSet(tempResult, mapPoint);
                        componentXSet(tempResult, componentX);
                        componentYSet(tempResult, componentY);
                        scaleXSet(tempResult, scaleX);
                        scaleYSet(tempResult, scaleY);
                        modeSet(tempResult, mode);
                        colorSet(tempResult, color);
                        alphaSet(tempResult, alpha);
                    }
                }
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_DisplacementMapFilter_AS3Constructor

// @f4 0x1423def40  Scaleform/gfx/as3/obj/filters/as3_obj_filters_bevelfilter.cpp:269
namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_BevelFilter_clone_SPtr {
namespace Scaleform {
namespace Render {
struct Color {
  union {
    unsigned raw;
    struct {
      unsigned char b, g, r, a;
    } channels;
  };
  void SetRGB(unsigned rgb) {
    unsigned char alpha = channels.a;
    raw = rgb;
    channels.a = alpha;
  }
};
struct BevelParams {
  char filterBase[0x18];
  unsigned mode, passes;
  float blurX, blurY;
  float offsetX, offsetY, strength;
  Color shadow, highlight;
  float distance, angle;
  void SetAngleDistance(float radians, float twips) {
    angle = radians;
    distance = twips;
    struct Offset {
      float x, y;
    };
    Offset offset = {twips * cosf(radians), twips * sinf(radians)};
    offsetX = offset.x;
    offsetY = offset.y;
  }
};
} // namespace Render
namespace GFx {
class ASStringNode {
public:
  const char *pData;
  void *pManager;
  ASStringNode *pNext;
  unsigned RefCount;
  void ReleaseNode();
  void Release() {
    if (!--RefCount)
      ReleaseNode();
  }
};
class ASString {
public:
  ASStringNode *pNode;
  explicit ASString(ASStringNode *node) : pNode(node) { ++pNode->RefCount; }
  template <size_t N> bool operator==(const char (&name)[N]) const {
    int i = 0;
    do {
      char c = pNode->pData[i++];
      if (c != name[i - 1])
        return false;
    } while (i != static_cast<int>(N));
    return true;
  }
  ~ASString() { pNode->Release(); }
  void operator=(const char *);
};
namespace AS3 {
struct StringManager {
  char stringManager[0x40];
  ASStringNode empty;
};
struct UI {
  struct Methods {
    void *destroy;
    void (*output)(UI *, int, const char *);
  } *methods;
};
struct VM {
  char state[0x10];
  struct Environment {
    char common[0x208];
    StringManager *strings;
  } *environment;
  void *runtime;
  UI *ui;
};
class Traits {
public:
  char typeData[0x80];
  VM *vm;
  void *Alloc() const;
};
namespace InstanceTraits {
class Traits : public AS3::Traits {};
} // namespace InstanceTraits
class Value {
public:
  unsigned Flags;
  void *Bonus;
  void *first;
  void *second;
  Value() : Flags(0), Bonus(0) {}

private:
  void ReleaseWeakRef();
  void ReleaseInternal();

public:
  enum Kind { Primitive, LastPrimitive = 9 };
  Kind GetKind() const { return static_cast<Kind>(Flags & 31); }
  bool IsWeak() const { return static_cast<unsigned char>(Flags >> 9) & 1; }
  ~Value() {
    if (GetKind() > LastPrimitive) {
      if (IsWeak())
        ReleaseWeakRef();
      else
        ReleaseInternal();
    }
  }
};
extern void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(const void *);
template <class T> class SPtr {
  T *pObject;

public:
  void Pick(T *object) {
    if (object != pObject) {
      if (pObject) {
        if (reinterpret_cast<uintptr_t>(pObject) & 1)
          pObject =
              reinterpret_cast<T *>(reinterpret_cast<uintptr_t>(pObject) - 1);
        else
          pObject->Release();
      }
      pObject = object;
    }
  }
};
namespace Instances {
namespace fl_filters {
class BitmapFilter {
public:
  struct Methods {
    void *objectMethods[20];
    Render::BevelParams *(*GetFilter)(const BitmapFilter *);
  } *methods;
  char objectState[24];
  unsigned RefCount;
  InstanceTraits::Traits *pTraits;
  void Release() {
    if (RefCount & 0x3fffff) {
      --RefCount;
      Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(this);
    }
  }
  char filterState[24];
  Render::BevelParams *GetFilter() const { return methods->GetFilter(this); }
};
class BevelFilter : public BitmapFilter {
protected:
  BevelFilter(InstanceTraits::Traits &);

public:
  __forceinline void distanceGet(double &result) {
    result = GetFilter()->distance * 0.05f;
  }
  __forceinline void angleGet(double &result) {
    result = GetFilter()->angle * 180.0 / 3.141592653589793;
  }
  __forceinline void highlightColorGet(unsigned long &result) {
    result = GetFilter()->highlight.raw & 0x00ffffff;
  }
  __forceinline void highlightAlphaGet(double &result) {
    result = GetFilter()->highlight.channels.a / 255.0;
  }
  __forceinline void shadowColorGet(unsigned long &result) {
    result = GetFilter()->shadow.raw & 0x00ffffff;
  }
  __forceinline void shadowAlphaGet(double &result) {
    result = GetFilter()->shadow.channels.a / 255.0;
  }
  __forceinline void blurXGet(double &result) {
    result = GetFilter()->blurX * 0.05f;
  }
  __forceinline void blurYGet(double &result) {
    result = GetFilter()->blurY * 0.05f;
  }
  __forceinline void strengthGet(double &result) {
    result = GetFilter()->strength;
  }
  __forceinline void qualityGet(long &result) { result = GetFilter()->passes; }
  __forceinline void typeGet(ASString &result) {
    if (GetFilter()->mode & 32)
      result = "inner";
    else
      result = "outer";
  }
  __forceinline void knockoutGet(bool &result) {
    result = ((GetFilter()->mode >> 4) & 1) != 0;
  }
  __forceinline void distanceSet(const Value &, double value) {
    float oldAngle = GetFilter()->angle;
    GetFilter()->SetAngleDistance(oldAngle, static_cast<float>(value) * 20.f);
  }
  __forceinline void angleSet(const Value &, double value) {
    float oldDistance = GetFilter()->distance;
    GetFilter()->SetAngleDistance(static_cast<float>(static_cast<float>(value) *
                                                     3.141592653589793 / 180.0),
                                  oldDistance);
  }
  __forceinline void highlightColorSet(const Value &, unsigned long value) {
    GetFilter()->highlight.SetRGB(value);
  }
  __forceinline void highlightAlphaSet(const Value &, double value) {
    GetFilter()->highlight.channels.a =
        static_cast<unsigned char>(static_cast<unsigned>(value * 255.0));
  }
  __forceinline void shadowColorSet(const Value &, unsigned long value) {
    GetFilter()->shadow.SetRGB(value);
  }
  __forceinline void shadowAlphaSet(const Value &, double value) {
    GetFilter()->shadow.channels.a =
        static_cast<unsigned char>(static_cast<unsigned>(value * 255.0));
  }
  __forceinline void blurXSet(const Value &, double value) {
    GetFilter()->blurX = static_cast<float>(value) * 20.f;
  }
  __forceinline void blurYSet(const Value &, double value) {
    GetFilter()->blurY = static_cast<float>(value) * 20.f;
  }
  __forceinline void strengthSet(const Value &, double value) {
    GetFilter()->strength = static_cast<float>(value);
  }
  __forceinline void qualitySet(const Value &, long value) {
    GetFilter()->passes = static_cast<unsigned>(value) < 15 ? value : 15;
  }
  __forceinline void typeSet(const Value &, const ASString &value) {
    if (value == "inner")
      GetFilter()->mode |= 32;
    else if (value == "outer")
      GetFilter()->mode &= ~32u;
    else if (value == "full") {
      UI *ui = pTraits->vm->ui;
      ui->methods->output(ui, 2,
                          "The method instance::BevelFilter::typeSet() - full "
                          "is not implemented\n");
    }
  }
  __forceinline void knockoutSet(const Value &, bool value) {
    GetFilter()->mode |= value ? 16 : 0;
  }
  void clone(SPtr<BitmapFilter> &);
};
// src: PC_PDB_2019 0x1423def40
void BevelFilter::clone(SPtr<BitmapFilter> &result) {
  InstanceTraits::Traits &traits = *pTraits;
  BevelFilter *copy = new (traits.Alloc()) BevelFilter(traits);
  ASString type(&pTraits->vm->environment->strings->empty);
  double distance;
  distanceGet(distance);
  double angle;
  angleGet(angle);
  unsigned long highlightColor;
  highlightColorGet(highlightColor);
  double highlightAlpha;
  highlightAlphaGet(highlightAlpha);
  unsigned long shadowColor;
  shadowColorGet(shadowColor);
  double shadowAlpha;
  shadowAlphaGet(shadowAlpha);
  double blurX;
  blurXGet(blurX);
  double blurY;
  blurYGet(blurY);
  double strength;
  strengthGet(strength);
  long quality;
  qualityGet(quality);
  typeGet(type);
  bool knockout;
  knockoutGet(knockout);
  Value tempResult;
  copy->distanceSet(tempResult, distance);
  copy->angleSet(tempResult, angle);
  copy->highlightColorSet(tempResult, highlightColor);
  copy->highlightAlphaSet(tempResult, highlightAlpha);
  copy->shadowColorSet(tempResult, shadowColor);
  copy->shadowAlphaSet(tempResult, shadowAlpha);
  copy->blurXSet(tempResult, blurX);
  copy->blurYSet(tempResult, blurY);
  copy->strengthSet(tempResult, strength);
  copy->qualitySet(tempResult, quality);
  copy->typeSet(tempResult, type);
  copy->knockoutSet(tempResult, knockout);
  result.Pick(copy);
}
} // namespace fl_filters
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_BevelFilter_clone_SPtr

// @f4 0x1423dfab0  Scaleform/gfx/as3/obj/filters/as3_obj_filters_dropshadowfilter.cpp:236
namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_DropShadowFilter_clone_SPtr {
namespace Scaleform
{
    typedef size_t UPInt;

    class RefCountImplCore
    {
    public:
        virtual ~RefCountImplCore();

        int RefCount;
    };

    template <class C, int Stat>
    class RefCountBase : public RefCountImplCore
    {
    };

    template <class C>
    class Ptr
    {
    public:
        C* GetPtr() const { return pObject; }

        C* pObject;
    };

    template <class T>
    inline T PixelsToTwips(T x) { return x * T(20); }
    template <class T>
    inline T TwipsToPixels(T x) { return x * T(0.05); }

    namespace Alg
    {
        template <class T>
        inline const T Min(const T a, const T b) { return (a < b) ? a : b; }
    }

    namespace Render
    {
        template <class T>
        class Point
        {
        public:
            Point() {}
            Point(T x_, T y_) : x(x_), y(y_) {}
            Point& operator=(const Point& o)
            {
                x = o.x;
                y = o.y;
                return *this;
            }

            T x;
            T y;
        };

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

            unsigned char GetAlpha() const { return Channels.Alpha; }
            void SetAlpha(unsigned char a) { Channels.Alpha = a; }
            void SetColor(unsigned long raw, unsigned char alpha)
            {
                Raw = raw;
                Channels.Alpha = alpha;
            }

            union
            {
                Rgb32 Channels;
                unsigned long Raw;
            };
        };

        enum FilterType
        {
            Filter_None
        };

        enum BlurFilterModeFlags
        {
            BlurFilterParams_Knockout = 0x10,
            BlurFilterParams_Inner = 0x20,
            BlurFilterParams_HideObject = 0x40
        };

        struct BlurFilterParams
        {
            unsigned int Mode;
            unsigned int Passes;
            float BlurX;
            float BlurY;
            Point<float> Offset;
            float Strength;
            Color Colors[2];
        };

        class Filter : public RefCountBase<Filter, 2>
        {
        public:
            FilterType Type;
            bool Frozen;
        };

        class BlurFilterImpl : public Filter
        {
        public:
            BlurFilterParams& GetParams() { return Params; }

            BlurFilterParams Params;
            float GetAngle() const { return Angle; }
            float GetDistance() const { return Distance; }
            void SetAngleDistance(float angle, float distance)
            {
                Angle = angle;
                Distance = distance;
                Params.Offset = Point<float>(cosf(angle) * distance, sinf(angle) * distance);
            }

            float Distance;
            float Angle;
        };

        class ShadowFilter : public BlurFilterImpl
        {
        };
    }
    class MemoryHeap;

    namespace GFx
    {
        class ASStringManager;

        struct ASStringNode
        {
            void AddRef() { ++RefCount; }
            void Release()
            {
                if (--RefCount == 0)
                    ReleaseNode();
            }
            void ReleaseNode();

            const char* pData;
            ASStringManager* pManager;
            ASStringNode* pNextAlloc;
            unsigned int RefCount;
            unsigned int HashFlags;
            unsigned int Size;
        };

        class ASString
        {
        public:
            explicit ASString(ASStringNode* pnode) : pNode(pnode) { pNode->AddRef(); }
            ~ASString() { pNode->Release(); }

            ASStringNode* pNode;
        };

        class ASStringManager
        {
        public:
            ASStringNode* CreateConstStringNode(const char* pstr, UPInt length, unsigned long stringFlags);
            ASString CreateConstString(const char* pstr, UPInt length, unsigned long stringFlags = 0)
            {
                return ASString(CreateConstStringNode(pstr, length, stringFlags));
            }
            ASString CreateConstString(const char* pstr) { return CreateConstString(pstr, strlen(pstr)); }
        };

        namespace AS3
        {
            class CheckResult
            {
            public:
                CheckResult(bool result) : Result(result) {}
                ~CheckResult() {}
                operator bool() const { return Result; }

                bool Result;
            };

            template <int Stat>
            class RefCountCollector;

            template <int Stat>
            class RefCountBaseGC
            {
            public:
                enum
                {
                    Mask_RefCount = 0x3FFFFF,
                    Mask_Flags = 0x70400000
                };

                virtual void ForEachChild_GC(RefCountCollector<Stat>* prcc, void (*op)(RefCountCollector<Stat>*, const RefCountBaseGC<Stat>**)) const;
                virtual ~RefCountBaseGC();
                virtual void Finalize_GC();

                void AddRef() const
                {
                    ++RefCount;
                    RefCount &= ~Mask_Flags;
                }
                void Release() const
                {
                    if ((RefCount & Mask_RefCount) == 0)
                        return;
                    --RefCount;
                    ReleaseInternal();
                }

            private:
                void ReleaseInternal() const;

            public:
                RefCountBaseGC* pPrev;
                RefCountBaseGC* pNext;
                RefCountCollector<Stat>* pRCC;
                mutable unsigned int RefCount;
            };

            typedef RefCountBaseGC<328> GASRefCountBase;

            template <class T>
            class Pickable
            {
            public:
                explicit Pickable(T* p) : pV(p) {}
                T* GetPtr() const { return pV; }
                T* operator->() const { return pV; }

                T* pV;
            };

            template <class T>
            class SPtr
            {
            public:
                SPtr() : pObject(NULL) {}
                ~SPtr()
                {
                    if (pObject)
                    {
                        if ((UPInt)pObject & 1)
                            pObject = (T*)((UPInt)pObject - 1);
                        else
                            pObject->Release();
                    }
                }

                SPtr& operator=(const SPtr& other)
                {
                    if (&other != this)
                    {
                        if (other.pObject)
                            other.pObject->AddRef();
                        if (pObject)
                        {
                            if ((UPInt)pObject & 1)
                                pObject = (T*)((UPInt)pObject - 1);
                            else
                                pObject->Release();
                        }
                        pObject = other.pObject;
                    }
                    return *this;
                }
                SPtr& operator=(T* p) { return SetPtr(p); }
                SPtr& SetPtr(T* p);
                template <class R>
                SPtr& operator=(const Pickable<R>& other)
                {
                    if (other.GetPtr() != pObject)
                    {
                        if (pObject)
                        {
                            if ((UPInt)pObject & 1)
                                pObject = (T*)((UPInt)pObject - 1);
                            else
                                pObject->Release();
                        }
                        pObject = other.GetPtr();
                    }
                    return *this;
                }

                T* operator->() const { return pObject; }
                T* GetPtr() const { return pObject; }

                T* pObject;
            };

            class Object;

            namespace Instances
            {
                namespace fl
                {
                    class Object;

                    class Namespace : public GASRefCountBase
                    {
                    };
                }
            }

            class Value
            {
            public:
                enum KindType
                {
                    kUndefined,
                    kBoolean,
                    kInt,
                    kUInt,
                    kNumber,
                    kThunk,
                    kVTableInd,
                    kInstanceTraits,
                    kClassTraits,
                    kNamespaceSet,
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
                    kKindMask = 0x1F,
                    kWeakRef = 0x200
                };

                Value() : Flags(kUndefined), Bonus(NULL) {}
                Value(const ASString& v);
                Value(bool v) : Flags(kBoolean), Bonus(NULL) { value.VBool = v; }
                ~Value()
                {
                    if (IsRefCounted())
                    {
                        if (IsWeakRef())
                            ReleaseWeakRef();
                        else
                            ReleaseInternal();
                    }
                }

                void Assign(const Value& other);
                Value& operator=(const Value& other)
                {
                    Assign(other);
                    return *this;
                }

                KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
                bool IsRefCounted() const { return GetKind() > kNamespaceSet; }
                bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }
                bool IsObject() const { KindType k = GetKind(); return k == kObject || k == kClass || k == kFunction || k == kThunkFunction; }
                Instances::fl::Object* GetObject() const { return value.VObj; }
                unsigned int AsUInt() const { return value.VUInt; }

                CheckResult ToUInt32Value();
                CheckResult Convert2String(ASString& result) const;
                CheckResult Convert2UInt32(unsigned long& result) const;
                CheckResult Convert2Int32(long& result) const;
                CheckResult Convert2Number(double& result) const;
                bool Convert2Boolean() const;

            private:
                void ReleaseWeakRef();
                void ReleaseInternal();

            public:
                unsigned int Flags;
                void* Bonus;
                union
                {
                    bool VBool;
                    unsigned int VUInt;
                    Instances::fl::Object* VObj;
                    unsigned __int64 VU64[2];
                } value;
            };

            class Multiname
            {
            public:
                Multiname(Instances::fl::Namespace& ns, const Value& name);

                unsigned int Kind;
                SPtr<Instances::fl::Namespace> Obj;
                Value Name;
            };

            class Traits;
            class VMAbcFile;
            class VMAppDomain;
            class XMLSupport;
            class FlashUI;
            class SlotInfo;
            class PropRef;

            class AbsoluteIndex
            {
            public:
                __int64 Index;
            };

            class GlobalSlotIndex
            {
            public:
                UPInt Index;
            };

            namespace Instances
            {
                namespace fl
                {
                    class XMLList;
                    class GlobalObject;
                }
            }

            namespace Abc
            {
                class MbiInd
                {
                public:
                    long Ind;
                };
            }

            struct ArrayDefaultPolicy
            {
                UPInt Capacity;
            };

            // Scaleform::ArrayLH<T,SID>: ArrayBase<ArrayData<T, AllocatorLH<T,SID> > > (Data, Size, Policy).
            template <class T, int SID>
            class ArrayLH
            {
            public:
                T* Data;
                UPInt Size;
                ArrayDefaultPolicy Policy;
            };

            // Scaleform::ArrayDH<T,SID>: ArrayBase<ArrayDataDH<T, AllocatorDH<T,SID> > > (Data, Size, Policy, pHeap).
            template <class T, int SID>
            class ArrayDH
            {
            public:
                T* Data;
                UPInt Size;
                ArrayDefaultPolicy Policy;
                MemoryHeap* pHeap;
            };

            template <class T, int SID>
            struct AllocatorPagedCC
            {
            };

            // Scaleform::ArrayPagedCC<T,PageSh,PtrPoolInc,SID> = ArrayPagedBase<T, PageSh, PtrPoolInc, AllocatorPagedCC<T,SID> >:
            // Size @8, NumPages @0x10, MaxPages @0x18, Pages @0x20 (read by its ClearAndRelease 0x142084d90), then DefaultValue.
            template <class T, int PageSh, int PtrPoolInc, int SID>
            class ArrayPagedCC
            {
            public:
                AllocatorPagedCC<T, SID> Allocator;
                UPInt Size;
                UPInt NumPages;
                UPInt MaxPages;
                T** Pages;
                T DefaultValue;
            };

            class VSBase
            {
            public:
                Value* pCurrent;
                Value* pStack;
            };

            class ValueStack : public VSBase
            {
            public:
                struct Page;

                Page* pCurrentPage;
                Page* pReserved;
            };

            class VRFBase
            {
            public:
                Value* pRF;
                UPInt ReservedNum;
            };

            class ValueRegisterFile : public VRFBase
            {
            public:
                struct Page;

                unsigned short MaxReservedPageSize;
                unsigned short MaxAllocatedPageSize;
                Page* pCurrentPage;
                Page* pReserved;
            };

            class CallFrame
            {
            public:
                bool DiscardResult;
                bool ACopy;
                unsigned __int64 ScopeStackBaseInd;
                const unsigned __int64* CP;
                ValueRegisterFile* pRegisterFile;
                MemoryHeap* pHeap;
                VMAbcFile* pFile;
                Abc::MbiInd MBIIndex;
                const ArrayDH<Value, 2>* pSavedScope;
                const Traits* OriginationTraits;
                ArrayDH<Value, 2>* pScopeStack;
                Value* PrevInitialStackPos;
                SPtr<Instances::fl::Namespace> DefXMLNamespace;
                Value* PrevFirstStackPos;
                Value Invoker;
            };

            enum BuiltinType
            {
                NumBuiltins = 65
            };

            template <class T, int Count>
            class ASStringBuiltinManagerT
            {
            public:
                ASStringNode* Builtins[Count];
                ASStringManager* pStringManager;
            };

            class StringManager : public ASStringBuiltinManagerT<BuiltinType, 65>
            {
            public:
                ASString CreateConstString(const char* pstr) { return pStringManager->CreateConstString(pstr); }
            };

            class VM
            {
            public:
                class GCGuard
                {
                public:
                    RefCountCollector<328>* pRCC;
                };

                virtual ~VM();

                StringManager& GetStringManager() const { return StringManagerRef; }
                Instances::fl::Namespace& GetPublicNamespace() const { return *PublicNamespace.GetPtr(); }

                bool Initialized;
                bool InDestructor;
                bool LoadingAbcFile;
                StringManager& StringManagerRef;
                GCGuard GC;
                FlashUI& UI;
                int InInitializer;
                MemoryHeap* MHeap;
                SPtr<XMLSupport> XMLSupport_;
                ValueStack OpStack;
                ValueRegisterFile RegisterFile;
                ArrayDH<Value, 2> ScopeStack;
                bool HandleException;
                Value ExceptionObj;
                ArrayLH<Instances::fl::GlobalObject*, 2> GlobalObjects;
                ArrayPagedCC<CallFrame, 6, 64, 329> CallStack;
                SPtr<VMAppDomain> SystemDomain;
                SPtr<VMAppDomain> CurrentDomain;
                SPtr<Instances::fl::Namespace> PublicNamespace;
            };

            class ASVM : public VM
            {
            public:
                template <class T>
                bool ConstructInstance(SPtr<T>& result, Object* _class, unsigned argc, const Value* argv)
                {
                    return _constructInstance(reinterpret_cast<SPtr<Object>&>(result), _class, argc, argv);
                }

            private:
                bool _constructInstance(SPtr<Object>& result, Object* _class, unsigned argc, const Value* argv);
            };

            class Slots
            {
            public:
                struct Pair;
                struct SetTableType;

                unsigned __int64 FirstOwnSlotNum;
                const Slots* Parent;
                ArrayLH<Pair, 332> VArray;
                SetTableType* pSetTable;
            };

            class Traits : public GASRefCountBase, public Slots
            {
            public:
                VM& GetVM() const { return *pVM; }
                void* Alloc() const;
                bool IsUserDefined() const { return (((unsigned __int64)Flags >> 4) & 1) != 0; }

                AbsoluteIndex FirstOwnSlotInd;
                unsigned __int64 FixedValueSlotNumber;
                unsigned int MemSize;
                __int64 Flags;
                int TraitsType;
                VM* pVM;
            };

            class Object : public GASRefCountBase
            {
            public:
                enum SlotAttribute
                {
                    aDontEnum = 1
                };
                struct DynAttrsTableType;
                class UserDataHolder;

                virtual CheckResult SetProperty(const Multiname& prop_name, const Value& value);
                virtual CheckResult GetProperty(const Multiname& prop_name, Value& value);
                virtual void GetDynamicProperty(AbsoluteIndex ind, Value& value);
                virtual bool HasProperty(const Multiname& prop_name, bool check_prototype);
                virtual void GetDescendants(Instances::fl::XMLList& list, const Multiname& prop_name);
                virtual CheckResult DeleteProperty(const Multiname& prop_name);
                virtual void Call(const Value& _this, Value& result, unsigned argc, const Value* const argv);
                virtual CheckResult ExecutePropertyUnsafe(const Multiname& prop_name, Value& result, unsigned argc, const Value* argv);
                virtual void AS3Constructor(unsigned argc, const Value* argv);
                virtual void Construct(Value& _this, unsigned argc, const Value* argv, bool extCall);
                virtual void InitInstance(bool extCall);
                virtual void AddDynamicSlotValuePair(const Value& prop_name, const Value& v, SlotAttribute a);
                virtual void GetNextPropertyName(Value& name, GlobalSlotIndex ind) const;
                virtual GlobalSlotIndex GetNextDynPropIndex(GlobalSlotIndex ind) const;
                virtual void GetNextPropertyValue(Value& value, GlobalSlotIndex ind);
                virtual PropRef FindDynamicSlot(const Multiname& mn);
                virtual const SlotInfo* InitializeOnDemand(const SlotInfo* si, const ASString& name, const Instances::fl::Namespace& ns, UPInt& index);

                Traits& GetTraits() const { return *pTraits.GetPtr(); }
                VM& GetVM() const { return GetTraits().GetVM(); }

                SPtr<Traits> pTraits;
                DynAttrsTableType* pDynAttrsTable;
                UserDataHolder* pUserDataHolder;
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


                namespace fl_filters
                {
                    class BitmapFilter : public fl::Object
                    {
                    public:
                        Ptr<Render::Filter> FilterData;
                    };

                    class DropShadowFilter;
                }
            }

            namespace InstanceTraits
            {
                class Traits : public AS3::Traits
                {
                public:
                    SPtr<Instances::fl::Namespace> Ns;
                };

                namespace fl_filters
                {
                    class DropShadowFilter : public InstanceTraits::Traits
                    {
                    public:
                        static Pickable<Instances::fl_filters::DropShadowFilter> MakeInstance(DropShadowFilter& t);
                    };
                }
            }

            namespace Instances
            {
                namespace fl_filters
                {
                    class DropShadowFilter : public BitmapFilter
                    {
                        friend class InstanceTraits::fl_filters::DropShadowFilter;

                    protected:
                        DropShadowFilter(InstanceTraits::Traits& t);

                    public:
                        void alphaGet(double& result) { result = GetShadowFilterData()->GetParams().Colors[0].GetAlpha() / 255.0; }
                        void alphaSet(const Value& result, double value) { GetShadowFilterData()->GetParams().Colors[0].SetAlpha((unsigned char)(unsigned long)(value * 255.0)); }
                        void blurXGet(double& result) { result = TwipsToPixels(GetShadowFilterData()->GetParams().BlurX); }
                        void blurXSet(const Value& result, double value) { GetShadowFilterData()->GetParams().BlurX = PixelsToTwips((float)value); }
                        void blurYGet(double& result) { result = TwipsToPixels(GetShadowFilterData()->GetParams().BlurY); }
                        void blurYSet(const Value& result, double value) { GetShadowFilterData()->GetParams().BlurY = PixelsToTwips((float)value); }
                        void colorGet(unsigned long& result) { result = GetShadowFilterData()->GetParams().Colors[0].Raw & 0x00FFFFFF; }
                        void colorSet(const Value& result, unsigned long value)
                        {
                            Render::Color& c = GetShadowFilterData()->GetParams().Colors[0];
                            c.SetColor(value, c.GetAlpha());
                        }
                        void angleGet(double& result) { result = GetShadowFilterData()->GetAngle() * 180.0 / 3.141592653589793; }
                        void angleSet(const Value& result, double value) { GetShadowFilterData()->SetAngleDistance((float)(((float)value * 3.141592653589793) / 180.0), GetShadowFilterData()->GetDistance()); }
                        void distanceGet(double& result) { result = TwipsToPixels(GetShadowFilterData()->GetDistance()); }
                        void distanceSet(const Value& result, double value) { GetShadowFilterData()->SetAngleDistance(GetShadowFilterData()->GetAngle(), PixelsToTwips((float)value)); }
                        void hideObjectGet(bool& result) { result = (GetShadowFilterData()->GetParams().Mode & Render::BlurFilterParams_HideObject) != 0; }
                        void hideObjectSet(const Value& result, bool value) { GetShadowFilterData()->GetParams().Mode |= value ? Render::BlurFilterParams_HideObject : 0; }
                        void innerGet(bool& result) { result = (GetShadowFilterData()->GetParams().Mode & Render::BlurFilterParams_Inner) != 0; }
                        void innerSet(const Value& result, bool value) { GetShadowFilterData()->GetParams().Mode |= value ? Render::BlurFilterParams_Inner : 0; }
                        void knockoutGet(bool& result) { result = (GetShadowFilterData()->GetParams().Mode & Render::BlurFilterParams_Knockout) != 0; }
                        void knockoutSet(const Value& result, bool value) { GetShadowFilterData()->GetParams().Mode |= value ? Render::BlurFilterParams_Knockout : 0; }
                        void qualityGet(long& result) { result = GetShadowFilterData()->GetParams().Passes; }
                        void qualitySet(const Value& result, long value) { GetShadowFilterData()->GetParams().Passes = Alg::Min((unsigned)value, 15u); }
                        void strengthGet(double& result) { result = GetShadowFilterData()->GetParams().Strength; }
                        void strengthSet(const Value& result, double value) { GetShadowFilterData()->GetParams().Strength = (float)value; }
                        void clone(SPtr<BitmapFilter>& result);

                        Render::ShadowFilter* GetShadowFilterData() const { return static_cast<Render::ShadowFilter*>(FilterData.GetPtr()); }
                    };

                    // src: PC_PDB_2019 0x1423dfab0
                    void DropShadowFilter::clone(SPtr<BitmapFilter>& result)
                    {
                        InstanceTraits::fl_filters::DropShadowFilter& itr = static_cast<InstanceTraits::fl_filters::DropShadowFilter&>(GetTraits());
                        Pickable<DropShadowFilter> r = itr.MakeInstance(itr);

                        double dist, angl, alpha, blurX, blurY, stren;
                        unsigned long color;
                        long qual;
                        bool inner, knockout, hide;
                        distanceGet(dist);
                        angleGet(angl);
                        colorGet(color);
                        alphaGet(alpha);
                        blurXGet(blurX);
                        blurYGet(blurY);
                        strengthGet(stren);
                        qualityGet(qual);
                        innerGet(inner);
                        knockoutGet(knockout);
                        hideObjectGet(hide);

                        Value tempResult;
                        r->distanceSet(tempResult, dist);
                        r->angleSet(tempResult, angl);
                        r->colorSet(tempResult, color);
                        r->alphaSet(tempResult, alpha);
                        r->blurXSet(tempResult, blurX);
                        r->blurYSet(tempResult, blurY);
                        r->strengthSet(tempResult, stren);
                        r->qualitySet(tempResult, qual);
                        r->innerSet(tempResult, inner);
                        r->knockoutSet(tempResult, knockout);
                        r->hideObjectSet(tempResult, hide);
                        result = r;
                    }
                }
            }

            namespace InstanceTraits
            {
                namespace fl_filters
                {
                    inline Pickable<Instances::fl_filters::DropShadowFilter> DropShadowFilter::MakeInstance(DropShadowFilter& t)
                    {
                        return Pickable<Instances::fl_filters::DropShadowFilter>(new (t.Alloc()) Instances::fl_filters::DropShadowFilter(t));
                    }
                }
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_DropShadowFilter_clone_SPtr

// @f4 0x1423dfdc0  Scaleform/gfx/as3/obj/filters/as3_obj_filters_glowfilter.cpp:185
namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_GlowFilter_clone_SPtr {
namespace Scaleform
{
    typedef size_t UPInt;

    class RefCountImplCore
    {
    public:
        virtual ~RefCountImplCore();

        int RefCount;
    };

    template <class C, int Stat>
    class RefCountBase : public RefCountImplCore
    {
    };

    template <class C>
    class Ptr
    {
    public:
        C* GetPtr() const { return pObject; }

        C* pObject;
    };

    template <class T>
    inline T PixelsToTwips(T x) { return x * T(20); }
    template <class T>
    inline T TwipsToPixels(T x) { return x * T(0.05); }

    namespace Alg
    {
        template <class T>
        inline const T Min(const T a, const T b) { return (a < b) ? a : b; }
    }

    namespace Render
    {
        template <class T>
        class Point
        {
        public:
            T x;
            T y;
        };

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

            unsigned char GetAlpha() const { return Channels.Alpha; }
            void SetAlpha(unsigned char a) { Channels.Alpha = a; }
            void SetColor(unsigned long raw, unsigned char alpha)
            {
                Raw = raw;
                Channels.Alpha = alpha;
            }

            union
            {
                Rgb32 Channels;
                unsigned long Raw;
            };
        };

        enum FilterType
        {
            Filter_None
        };

        enum BlurFilterModeFlags
        {
            BlurFilterParams_Knockout = 0x10,
            BlurFilterParams_Inner = 0x20
        };

        struct BlurFilterParams
        {
            unsigned int Mode;
            unsigned int Passes;
            float BlurX;
            float BlurY;
            Point<float> Offset;
            float Strength;
            Color Colors[2];
        };

        class Filter : public RefCountBase<Filter, 2>
        {
        public:
            FilterType Type;
            bool Frozen;
        };

        class BlurFilterImpl : public Filter
        {
        public:
            BlurFilterParams& GetParams() { return Params; }

            BlurFilterParams Params;
            float unk3c;
            float unk40;
        };

        class GlowFilter : public BlurFilterImpl
        {
        };
    }
    class MemoryHeap;

    namespace GFx
    {
        class ASStringManager;

        struct ASStringNode
        {
            void AddRef() { ++RefCount; }
            void Release()
            {
                if (--RefCount == 0)
                    ReleaseNode();
            }
            void ReleaseNode();

            const char* pData;
            ASStringManager* pManager;
            ASStringNode* pNextAlloc;
            unsigned int RefCount;
            unsigned int HashFlags;
            unsigned int Size;
        };

        class ASString
        {
        public:
            explicit ASString(ASStringNode* pnode) : pNode(pnode) { pNode->AddRef(); }
            ~ASString() { pNode->Release(); }

            ASStringNode* pNode;
        };

        class ASStringManager
        {
        public:
            ASStringNode* CreateConstStringNode(const char* pstr, UPInt length, unsigned long stringFlags);
            ASString CreateConstString(const char* pstr, UPInt length, unsigned long stringFlags = 0)
            {
                return ASString(CreateConstStringNode(pstr, length, stringFlags));
            }
            ASString CreateConstString(const char* pstr) { return CreateConstString(pstr, strlen(pstr)); }
        };

        namespace AS3
        {
            class CheckResult
            {
            public:
                CheckResult(bool result) : Result(result) {}
                ~CheckResult() {}
                operator bool() const { return Result; }

                bool Result;
            };

            template <int Stat>
            class RefCountCollector;

            template <int Stat>
            class RefCountBaseGC
            {
            public:
                enum
                {
                    Mask_RefCount = 0x3FFFFF,
                    Mask_Flags = 0x70400000
                };

                virtual void ForEachChild_GC(RefCountCollector<Stat>* prcc, void (*op)(RefCountCollector<Stat>*, const RefCountBaseGC<Stat>**)) const;
                virtual ~RefCountBaseGC();
                virtual void Finalize_GC();

                void AddRef() const
                {
                    ++RefCount;
                    RefCount &= ~Mask_Flags;
                }
                void Release() const
                {
                    if ((RefCount & Mask_RefCount) == 0)
                        return;
                    --RefCount;
                    ReleaseInternal();
                }

            private:
                void ReleaseInternal() const;

            public:
                RefCountBaseGC* pPrev;
                RefCountBaseGC* pNext;
                RefCountCollector<Stat>* pRCC;
                mutable unsigned int RefCount;
            };

            typedef RefCountBaseGC<328> GASRefCountBase;

            template <class T>
            class Pickable
            {
            public:
                explicit Pickable(T* p) : pV(p) {}
                T* GetPtr() const { return pV; }
                T* operator->() const { return pV; }

                T* pV;
            };

            template <class T>
            class SPtr
            {
            public:
                SPtr() : pObject(NULL) {}
                ~SPtr()
                {
                    if (pObject)
                    {
                        if ((UPInt)pObject & 1)
                            pObject = (T*)((UPInt)pObject - 1);
                        else
                            pObject->Release();
                    }
                }

                SPtr& operator=(const SPtr& other)
                {
                    if (&other != this)
                    {
                        if (other.pObject)
                            other.pObject->AddRef();
                        if (pObject)
                        {
                            if ((UPInt)pObject & 1)
                                pObject = (T*)((UPInt)pObject - 1);
                            else
                                pObject->Release();
                        }
                        pObject = other.pObject;
                    }
                    return *this;
                }
                SPtr& operator=(T* p) { return SetPtr(p); }
                SPtr& SetPtr(T* p);
                template <class R>
                SPtr& operator=(const Pickable<R>& other)
                {
                    if (other.GetPtr() != pObject)
                    {
                        if (pObject)
                        {
                            if ((UPInt)pObject & 1)
                                pObject = (T*)((UPInt)pObject - 1);
                            else
                                pObject->Release();
                        }
                        pObject = other.GetPtr();
                    }
                    return *this;
                }

                T* operator->() const { return pObject; }
                T* GetPtr() const { return pObject; }

                T* pObject;
            };

            class Object;

            namespace Instances
            {
                namespace fl
                {
                    class Object;

                    class Namespace : public GASRefCountBase
                    {
                    };
                }
            }

            class Value
            {
            public:
                enum KindType
                {
                    kUndefined,
                    kBoolean,
                    kInt,
                    kUInt,
                    kNumber,
                    kThunk,
                    kVTableInd,
                    kInstanceTraits,
                    kClassTraits,
                    kNamespaceSet,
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
                    kKindMask = 0x1F,
                    kWeakRef = 0x200
                };

                Value() : Flags(kUndefined), Bonus(NULL) {}
                Value(const ASString& v);
                Value(bool v) : Flags(kBoolean), Bonus(NULL) { value.VBool = v; }
                ~Value()
                {
                    if (IsRefCounted())
                    {
                        if (IsWeakRef())
                            ReleaseWeakRef();
                        else
                            ReleaseInternal();
                    }
                }

                void Assign(const Value& other);
                Value& operator=(const Value& other)
                {
                    Assign(other);
                    return *this;
                }

                KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
                bool IsRefCounted() const { return GetKind() > kNamespaceSet; }
                bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }
                bool IsObject() const { KindType k = GetKind(); return k == kObject || k == kClass || k == kFunction || k == kThunkFunction; }
                Instances::fl::Object* GetObject() const { return value.VObj; }
                unsigned int AsUInt() const { return value.VUInt; }

                CheckResult ToUInt32Value();
                CheckResult Convert2String(ASString& result) const;
                CheckResult Convert2UInt32(unsigned long& result) const;
                CheckResult Convert2Int32(long& result) const;
                CheckResult Convert2Number(double& result) const;
                bool Convert2Boolean() const;

            private:
                void ReleaseWeakRef();
                void ReleaseInternal();

            public:
                unsigned int Flags;
                void* Bonus;
                union
                {
                    bool VBool;
                    unsigned int VUInt;
                    Instances::fl::Object* VObj;
                    unsigned __int64 VU64[2];
                } value;
            };

            class Multiname
            {
            public:
                Multiname(Instances::fl::Namespace& ns, const Value& name);

                unsigned int Kind;
                SPtr<Instances::fl::Namespace> Obj;
                Value Name;
            };

            class Traits;
            class VMAbcFile;
            class VMAppDomain;
            class XMLSupport;
            class FlashUI;
            class SlotInfo;
            class PropRef;

            class AbsoluteIndex
            {
            public:
                __int64 Index;
            };

            class GlobalSlotIndex
            {
            public:
                UPInt Index;
            };

            namespace Instances
            {
                namespace fl
                {
                    class XMLList;
                    class GlobalObject;
                }
            }

            namespace Abc
            {
                class MbiInd
                {
                public:
                    long Ind;
                };
            }

            struct ArrayDefaultPolicy
            {
                UPInt Capacity;
            };

            // Scaleform::ArrayLH<T,SID>: ArrayBase<ArrayData<T, AllocatorLH<T,SID> > > (Data, Size, Policy).
            template <class T, int SID>
            class ArrayLH
            {
            public:
                T* Data;
                UPInt Size;
                ArrayDefaultPolicy Policy;
            };

            // Scaleform::ArrayDH<T,SID>: ArrayBase<ArrayDataDH<T, AllocatorDH<T,SID> > > (Data, Size, Policy, pHeap).
            template <class T, int SID>
            class ArrayDH
            {
            public:
                T* Data;
                UPInt Size;
                ArrayDefaultPolicy Policy;
                MemoryHeap* pHeap;
            };

            template <class T, int SID>
            struct AllocatorPagedCC
            {
            };

            // Scaleform::ArrayPagedCC<T,PageSh,PtrPoolInc,SID> = ArrayPagedBase<T, PageSh, PtrPoolInc, AllocatorPagedCC<T,SID> >:
            // Size @8, NumPages @0x10, MaxPages @0x18, Pages @0x20 (read by its ClearAndRelease 0x142084d90), then DefaultValue.
            template <class T, int PageSh, int PtrPoolInc, int SID>
            class ArrayPagedCC
            {
            public:
                AllocatorPagedCC<T, SID> Allocator;
                UPInt Size;
                UPInt NumPages;
                UPInt MaxPages;
                T** Pages;
                T DefaultValue;
            };

            class VSBase
            {
            public:
                Value* pCurrent;
                Value* pStack;
            };

            class ValueStack : public VSBase
            {
            public:
                struct Page;

                Page* pCurrentPage;
                Page* pReserved;
            };

            class VRFBase
            {
            public:
                Value* pRF;
                UPInt ReservedNum;
            };

            class ValueRegisterFile : public VRFBase
            {
            public:
                struct Page;

                unsigned short MaxReservedPageSize;
                unsigned short MaxAllocatedPageSize;
                Page* pCurrentPage;
                Page* pReserved;
            };

            class CallFrame
            {
            public:
                bool DiscardResult;
                bool ACopy;
                unsigned __int64 ScopeStackBaseInd;
                const unsigned __int64* CP;
                ValueRegisterFile* pRegisterFile;
                MemoryHeap* pHeap;
                VMAbcFile* pFile;
                Abc::MbiInd MBIIndex;
                const ArrayDH<Value, 2>* pSavedScope;
                const Traits* OriginationTraits;
                ArrayDH<Value, 2>* pScopeStack;
                Value* PrevInitialStackPos;
                SPtr<Instances::fl::Namespace> DefXMLNamespace;
                Value* PrevFirstStackPos;
                Value Invoker;
            };

            enum BuiltinType
            {
                NumBuiltins = 65
            };

            template <class T, int Count>
            class ASStringBuiltinManagerT
            {
            public:
                ASStringNode* Builtins[Count];
                ASStringManager* pStringManager;
            };

            class StringManager : public ASStringBuiltinManagerT<BuiltinType, 65>
            {
            public:
                ASString CreateConstString(const char* pstr) { return pStringManager->CreateConstString(pstr); }
            };

            class VM
            {
            public:
                class GCGuard
                {
                public:
                    RefCountCollector<328>* pRCC;
                };

                virtual ~VM();

                StringManager& GetStringManager() const { return StringManagerRef; }
                Instances::fl::Namespace& GetPublicNamespace() const { return *PublicNamespace.GetPtr(); }

                bool Initialized;
                bool InDestructor;
                bool LoadingAbcFile;
                StringManager& StringManagerRef;
                GCGuard GC;
                FlashUI& UI;
                int InInitializer;
                MemoryHeap* MHeap;
                SPtr<XMLSupport> XMLSupport_;
                ValueStack OpStack;
                ValueRegisterFile RegisterFile;
                ArrayDH<Value, 2> ScopeStack;
                bool HandleException;
                Value ExceptionObj;
                ArrayLH<Instances::fl::GlobalObject*, 2> GlobalObjects;
                ArrayPagedCC<CallFrame, 6, 64, 329> CallStack;
                SPtr<VMAppDomain> SystemDomain;
                SPtr<VMAppDomain> CurrentDomain;
                SPtr<Instances::fl::Namespace> PublicNamespace;
            };

            class ASVM : public VM
            {
            public:
                template <class T>
                bool ConstructInstance(SPtr<T>& result, Object* _class, unsigned argc, const Value* argv)
                {
                    return _constructInstance(reinterpret_cast<SPtr<Object>&>(result), _class, argc, argv);
                }

            private:
                bool _constructInstance(SPtr<Object>& result, Object* _class, unsigned argc, const Value* argv);
            };

            class Slots
            {
            public:
                struct Pair;
                struct SetTableType;

                unsigned __int64 FirstOwnSlotNum;
                const Slots* Parent;
                ArrayLH<Pair, 332> VArray;
                SetTableType* pSetTable;
            };

            class Traits : public GASRefCountBase, public Slots
            {
            public:
                VM& GetVM() const { return *pVM; }
                void* Alloc() const;
                bool IsUserDefined() const { return (((unsigned __int64)Flags >> 4) & 1) != 0; }

                AbsoluteIndex FirstOwnSlotInd;
                unsigned __int64 FixedValueSlotNumber;
                unsigned int MemSize;
                __int64 Flags;
                int TraitsType;
                VM* pVM;
            };

            class Object : public GASRefCountBase
            {
            public:
                enum SlotAttribute
                {
                    aDontEnum = 1
                };
                struct DynAttrsTableType;
                class UserDataHolder;

                virtual CheckResult SetProperty(const Multiname& prop_name, const Value& value);
                virtual CheckResult GetProperty(const Multiname& prop_name, Value& value);
                virtual void GetDynamicProperty(AbsoluteIndex ind, Value& value);
                virtual bool HasProperty(const Multiname& prop_name, bool check_prototype);
                virtual void GetDescendants(Instances::fl::XMLList& list, const Multiname& prop_name);
                virtual CheckResult DeleteProperty(const Multiname& prop_name);
                virtual void Call(const Value& _this, Value& result, unsigned argc, const Value* const argv);
                virtual CheckResult ExecutePropertyUnsafe(const Multiname& prop_name, Value& result, unsigned argc, const Value* argv);
                virtual void AS3Constructor(unsigned argc, const Value* argv);
                virtual void Construct(Value& _this, unsigned argc, const Value* argv, bool extCall);
                virtual void InitInstance(bool extCall);
                virtual void AddDynamicSlotValuePair(const Value& prop_name, const Value& v, SlotAttribute a);
                virtual void GetNextPropertyName(Value& name, GlobalSlotIndex ind) const;
                virtual GlobalSlotIndex GetNextDynPropIndex(GlobalSlotIndex ind) const;
                virtual void GetNextPropertyValue(Value& value, GlobalSlotIndex ind);
                virtual PropRef FindDynamicSlot(const Multiname& mn);
                virtual const SlotInfo* InitializeOnDemand(const SlotInfo* si, const ASString& name, const Instances::fl::Namespace& ns, UPInt& index);

                Traits& GetTraits() const { return *pTraits.GetPtr(); }
                VM& GetVM() const { return GetTraits().GetVM(); }

                SPtr<Traits> pTraits;
                DynAttrsTableType* pDynAttrsTable;
                UserDataHolder* pUserDataHolder;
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


                namespace fl_filters
                {
                    class BitmapFilter : public fl::Object
                    {
                    public:
                        Ptr<Render::Filter> FilterData;
                    };

                    class GlowFilter;
                }
            }

            namespace InstanceTraits
            {
                class Traits : public AS3::Traits
                {
                public:
                    SPtr<Instances::fl::Namespace> Ns;
                };

                namespace fl_filters
                {
                    class GlowFilter : public InstanceTraits::Traits
                    {
                    public:
                        static Pickable<Instances::fl_filters::GlowFilter> MakeInstance(GlowFilter& t);
                    };
                }
            }

            namespace Instances
            {
                namespace fl_filters
                {
                    class GlowFilter : public BitmapFilter
                    {
                        friend class InstanceTraits::fl_filters::GlowFilter;

                    protected:
                        GlowFilter(InstanceTraits::Traits& t);

                    public:
                        void alphaGet(double& result) { result = GetGlowFilterData()->GetParams().Colors[0].GetAlpha() / 255.0; }
                        void alphaSet(const Value& result, double value) { GetGlowFilterData()->GetParams().Colors[0].SetAlpha((unsigned char)(unsigned long)(value * 255.0)); }
                        void blurXGet(double& result) { result = TwipsToPixels(GetGlowFilterData()->GetParams().BlurX); }
                        void blurXSet(const Value& result, double value) { GetGlowFilterData()->GetParams().BlurX = PixelsToTwips((float)value); }
                        void blurYGet(double& result) { result = TwipsToPixels(GetGlowFilterData()->GetParams().BlurY); }
                        void blurYSet(const Value& result, double value) { GetGlowFilterData()->GetParams().BlurY = PixelsToTwips((float)value); }
                        void colorGet(unsigned long& result) { result = GetGlowFilterData()->GetParams().Colors[0].Raw & 0x00FFFFFF; }
                        void colorSet(const Value& result, unsigned long value)
                        {
                            Render::Color& c = GetGlowFilterData()->GetParams().Colors[0];
                            c.SetColor(value, c.GetAlpha());
                        }
                        void innerGet(bool& result) { result = (GetGlowFilterData()->GetParams().Mode & Render::BlurFilterParams_Inner) != 0; }
                        void innerSet(const Value& result, bool value) { GetGlowFilterData()->GetParams().Mode |= value ? Render::BlurFilterParams_Inner : 0; }
                        void knockoutGet(bool& result) { result = (GetGlowFilterData()->GetParams().Mode & Render::BlurFilterParams_Knockout) != 0; }
                        void knockoutSet(const Value& result, bool value) { GetGlowFilterData()->GetParams().Mode |= value ? Render::BlurFilterParams_Knockout : 0; }
                        void qualityGet(long& result) { result = GetGlowFilterData()->GetParams().Passes; }
                        void qualitySet(const Value& result, long value) { GetGlowFilterData()->GetParams().Passes = Alg::Min((unsigned)value, 15u); }
                        void strengthGet(double& result) { result = GetGlowFilterData()->GetParams().Strength; }
                        void strengthSet(const Value& result, double value) { GetGlowFilterData()->GetParams().Strength = (float)value; }
                        void clone(SPtr<BitmapFilter>& result);

                        Render::GlowFilter* GetGlowFilterData() const { return static_cast<Render::GlowFilter*>(FilterData.GetPtr()); }
                    };

                    // src: PC_PDB_2019 0x1423dfdc0
                    void GlowFilter::clone(SPtr<BitmapFilter>& result)
                    {
                        InstanceTraits::fl_filters::GlowFilter& itr = static_cast<InstanceTraits::fl_filters::GlowFilter&>(GetTraits());
                        Pickable<GlowFilter> r = itr.MakeInstance(itr);

                        double alpha, blurX, blurY, stren;
                        unsigned long color;
                        long qual;
                        bool inner, knockout;
                        colorGet(color);
                        alphaGet(alpha);
                        blurXGet(blurX);
                        blurYGet(blurY);
                        strengthGet(stren);
                        qualityGet(qual);
                        innerGet(inner);
                        knockoutGet(knockout);

                        Value tempResult;
                        r->colorSet(tempResult, color);
                        r->alphaSet(tempResult, alpha);
                        r->blurXSet(tempResult, blurX);
                        r->blurYSet(tempResult, blurY);
                        r->strengthSet(tempResult, stren);
                        r->qualitySet(tempResult, qual);
                        r->innerSet(tempResult, inner);
                        r->knockoutSet(tempResult, knockout);
                        result = r;
                    }
                }
            }

            namespace InstanceTraits
            {
                namespace fl_filters
                {
                    inline Pickable<Instances::fl_filters::GlowFilter> GlowFilter::MakeInstance(GlowFilter& t)
                    {
                        return Pickable<Instances::fl_filters::GlowFilter>(new (t.Alloc()) Instances::fl_filters::GlowFilter(t));
                    }
                }
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_GlowFilter_clone_SPtr

// @f4 0x1423e0550  Scaleform/gfx/as3/obj/filters/as3_obj_filters_colormatrixfilter.cpp:52
namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_ColorMatrixFilter_matrixGet_SPtr {
// src: PC_PDB_2019 0x1423e0550 (function name, class names)
// src: PDB 1.10.155 (members, parameter, local and helper names, layouts, base classes, template arguments, virtual slots, enum values)
namespace Scaleform
{
    // src: PDB 1.10.155 (member, constructor, GetPtr)
    template <class T>
    class Pickable
    {
    public:
        explicit Pickable(T* p) : pV(p) {}

        T* GetPtr() const { return pV; }

        T* pV;
    };

    namespace Render
    {
        // src: PDB 1.10.155 (base)
        class RefCountImpl
        {
        public:
            virtual ~RefCountImpl();

            uint8_t unknown008[0x8];
        };

        class Filter : public RefCountImpl
        {
            uint8_t unknown010[0x8];
        };

        // src: PDB 1.10.155 (base, member, operator[])
        class ColorMatrixFilter : public Filter
        {
        public:
            // an index past the matrix reads as zero
            float operator[](unsigned int i) const { return i < 20 ? MatrixData[i] : 0.0f; }

            float MatrixData[20];
        };
    }

    // src: PDB 1.10.155 (member, GetPtr)
    template <class T>
    class Ptr
    {
    public:
        T* GetPtr() const { return pObject; }

        T* pObject;
    };

    namespace GFx
    {
        namespace AS3
        {
            class WeakProxy;

            template <int Id> class RefCountBaseGC;

            // src: PDB 1.10.155 (slots, member, AddRef, IsRefCntZero, Decrement, Release, ReleaseInternal)
            template <>
            class RefCountBaseGC<328>
            {
            public:
                virtual void unknown000();
                virtual ~RefCountBaseGC();
                virtual void unknown010();

                // a new strong reference: one more count, and the collector's state and finalize bits are cleared
                void AddRef() const { RefCount = (RefCount + 1) & ~0x70400000ul; }

                bool IsRefCntZero() const { return (RefCount & 0x3fffff) == 0; }
                unsigned int Decrement() const { return --RefCount; }

                void Release() const
                {
                    if (IsRefCntZero())
                    {
                        return;
                    }
                    Decrement();
                    ReleaseInternal();
                }

                uint8_t unknown008[0x18];
                mutable unsigned long RefCount;

            private:
                void ReleaseInternal() const;
            };

            class GASRefCountBase : public RefCountBaseGC<328>
            {
            };

            // src: PDB 1.10.155 (member, constructor from Pickable, destructor, operator=, operator*, operator->, Release)
            template <class T>
            class SPtr
            {
            public:
                SPtr(Pickable<T> v) : pObject(v.GetPtr()) {}
                ~SPtr() { Release(); }

                SPtr& operator=(const SPtr& other)
                {
                    if (&other != this)
                    {
                        if (other.pObject)
                        {
                            other.pObject->AddRef();
                        }
                        Release();
                        pObject = other.pObject;
                    }
                    return *this;
                }

                T& operator*() const { return *pObject; }
                T* operator->() const { return pObject; }

                // a pointer with its lowest bit set is not counted
                void Release()
                {
                    if (pObject)
                    {
                        if (reinterpret_cast<unsigned __int64>(pObject) & 1)
                        {
                            pObject = reinterpret_cast<T*>(reinterpret_cast<unsigned __int64>(pObject) - 1);
                        }
                        else
                        {
                            pObject->Release();
                        }
                    }
                }

                T* pObject;
            };

            // src: PDB 1.10.155 (members, KindType, unions, constructor, destructor, kind helpers, SetNumber, release helpers)
            class Value
            {
            public:
                enum KindType
                {
                    kUndefined = 0,
                    kNumber = 4,
                    kClassTraits = 9
                };

                union Extra
                {
                    Extra() : pWeakProxy(0) {}

                    WeakProxy* pWeakProxy;
                };

                union VU
                {
                    VU() {}
                    VU(double v) : VNumber(v) {}

                    double VNumber;
                    uint8_t unknown000[0x10];
                };

                Value() : Flags(kUndefined) {}
                ~Value() { Release(); }

                KindType GetKind() const { return KindType(Flags & 0x1f); }
                void SetKind(KindType kind) { Flags = (Flags & ~0x1ful) | kind; }
                bool IsWeakRef() const { return (Flags & 0x200) != 0; }
                bool IsRefCounted() const { return GetKind() > kClassTraits; }

                void SetNumber(double number)
                {
                    Release();
                    SetKind(kNumber);
                    value = number;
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

                void ReleaseInternal();   // Value::ReleaseInternal (src: PDB 1.10.155)

                unsigned long Flags;
                Extra Bonus;
                VU value;

            private:
                void ReleaseWeakRef();
            };

            namespace Instances
            {
                namespace fl
                {
                    class Array;
                }
            }

            // src: PDB 1.10.155 (MakeArray)
            class VM
            {
            public:
                Pickable<Instances::fl::Array> MakeArray() const;
            };

            // src: PDB 1.10.155 (base, members, GetVM)
            class Traits : public GASRefCountBase
            {
            public:
                VM& GetVM() const { return *pVM; }

                uint8_t unknown028[0x58];
                VM* pVM;
            };

            // src: PDB 1.10.155 (base, member, GetTraits, GetVM)
            class Object : public GASRefCountBase
            {
            public:
                Traits& GetTraits() const { return *pTraits; }
                VM& GetVM() const { return GetTraits().GetVM(); }

                SPtr<Traits> pTraits;
                uint8_t unknown030[0x10];
            };

            namespace Impl
            {
                // src: PDB 1.10.155 (Resize, Set)
                class SparseArray
                {
                public:
                    void Resize(unsigned __int64 count);
                    void Set(unsigned __int64 pos, const Value& item);

                    uint8_t unknown000[0x68];
                };
            }

            namespace Instances
            {
                namespace fl
                {
                    class Object : public AS3::Object
                    {
                    };

                    // src: PDB 1.10.155 (base, member, Resize, Set)
                    class Array : public Object
                    {
                    public:
                        void Resize(unsigned __int64 count) { SA.Resize(count); }
                        void Set(unsigned __int64 pos, const Value& item) { SA.Set(pos, item); }

                        Impl::SparseArray SA;
                    };
                }

                namespace fl_filters
                {
                    // src: PDB 1.10.155 (base, member, GetFilterData)
                    class BitmapFilter : public fl::Object
                    {
                    public:
                        Render::Filter* GetFilterData() const { return FilterData.GetPtr(); }

                        Ptr<Render::Filter> FilterData;
                    };

                    // src: PDB 1.10.155 (base, GetColorMatrixFilterData, matrixGet)
                    class ColorMatrixFilter : public BitmapFilter
                    {
                    public:
                        Render::ColorMatrixFilter* GetColorMatrixFilterData() const
                        {
                            return static_cast<Render::ColorMatrixFilter*>(GetFilterData());
                        }

                        void matrixGet(SPtr<fl::Array>& result);
                    };

                    void ColorMatrixFilter::matrixGet(SPtr<fl::Array>& result)
                    {
                        SPtr<fl::Array> asArray = GetVM().MakeArray();
                        asArray->Resize(20);
                        const Render::ColorMatrixFilter* data = GetColorMatrixFilterData();
                        // entries 5, 10 and 15 come from the values stored after the 4x4 block (16 + i / 5), the rest from the block
                        for (unsigned int i = 0; i < 20; i++)
                        {
                            Value v;
                            if (i % 5 == 0 && i != 0)
                            {
                                v.SetNumber((double)(*data)[16 + i / 5]);
                            }
                            else
                            {
                                v.SetNumber((double)(*data)[i / 5 * 4 + i % 5]);
                            }
                            asArray->Set(i, v);
                        }
                        result = asArray;
                    }
                }
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_ColorMatrixFilter_matrixGet_SPtr
