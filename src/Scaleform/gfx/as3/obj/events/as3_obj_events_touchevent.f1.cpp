// Functions of Scaleform/gfx/as3/obj/events/as3_obj_events_touchevent in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>

// @f4 0x14221f0a0  Scaleform/gfx/as3/obj/events/as3_obj_events_eventdispatcher.cpp:1211
namespace ns_Scaleform_GFx_AS3_Classes_fl_events_EventDispatcher_CreateEventObject {
struct ReleaseRecord14221F0A0
{
    uint32_t flags;
    uint32_t unk04;
    uint64_t unk08;
    uint8_t unk10[0x10];
};

struct TargetObject14221F0A0
{
    uint8_t unk000[0x308];
    void* target;
};

struct OwnerObject14221F0A0
{
    uint8_t unk000[0x80];
    TargetObject14221F0A0* target;
};

struct FunctionContext14221F0A0
{
    uint8_t unk000[0x28];
    OwnerObject14221F0A0* owner;
};

void Scaleform_GFx_AS3_Value_ctor_ASString(ReleaseRecord14221F0A0* records, void* source);
void Scaleform_GFx_AS3_ASVM_constructInstance(void* object, uint64_t* result, void* target, uint32_t count, ReleaseRecord14221F0A0* records);
void Scaleform_GFx_AS3_Value_ReleaseWeakRef(ReleaseRecord14221F0A0* record);
void Scaleform_GFx_AS3_Value_ReleaseInternal(ReleaseRecord14221F0A0* record);

uint64_t* Scaleform_GFx_AS3_Classes_fl_events_EventDispatcher_CreateEventObject(FunctionContext14221F0A0* context, uint64_t* result, void* type, bool bubbles, bool cancelable)
{
    *result = 0;

    ReleaseRecord14221F0A0 params[3];
    Scaleform_GFx_AS3_Value_ctor_ASString(params, type);

    uint8_t extraByte = cancelable;
    params[1].flags = 1;
    params[2].unk10[0] = extraByte;
    OwnerObject14221F0A0* owner = context->owner;
    params[1].unk08 = 0;
    params[1].unk10[0] = bubbles;
    params[2].flags = 1;
    params[2].unk08 = 0;

    TargetObject14221F0A0* targetObject = owner->target;
    Scaleform_GFx_AS3_ASVM_constructInstance(targetObject, result, targetObject->target, 3, params);

    ReleaseRecord14221F0A0* record = params + 3;
    for (int index = 2; index >= 0; --index)
    {
        --record;
        uint32_t flags = record->flags;
        if ((int32_t)(flags & 0x1f) > 9)
        {
            uint8_t shifted = (uint8_t)(flags >> 9);
            if ((shifted & 1) != 0)
                Scaleform_GFx_AS3_Value_ReleaseWeakRef(record);
            else
                Scaleform_GFx_AS3_Value_ReleaseInternal(record);
        }
    }

    return result;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_events_EventDispatcher_CreateEventObject

// @f4 0x14221fe80  Scaleform/gfx/as3/obj/events/as3_obj_events_eventdispatcher.cpp:1521
namespace ns_Scaleform_GFx_AS3_Classes_fl_events_EventDispatcher_CreateProgressEventObject {
struct VM;
struct Traits;
struct EventDispatcher;

void Scaleform_GFx_AS3_Value_ctor_ASString(void*, void*) throw();
void Scaleform_GFx_AS3_Value_ReleaseInternal(void*) throw();
extern "C" void Scaleform_GFx_AS3_Value_ReleaseWeakRef(void*) throw();

struct Value
{
    uint32_t Flags;
    uint32_t pad04;
    void* Bonus;
    uint8_t VBool;
    uint8_t pad11[7];
    void* Obj;

    Value(void* type) throw()
    {
        Scaleform_GFx_AS3_Value_ctor_ASString(this, type);
    }
    Value(bool v) throw()
    {
        Flags = 1;
        Bonus = 0;
        VBool = v;
    }
    inline void Release()
    {
        if ((int)(Flags & 0x1f) > 9)
        {
            if (((uint8_t)(Flags >> 9) & 1) != 0)
                Scaleform_GFx_AS3_Value_ReleaseWeakRef(this);
            else
                Scaleform_GFx_AS3_Value_ReleaseInternal(this);
        }
    }
};

bool Scaleform_GFx_AS3_ASVM_constructInstance(void*, void*, void*, uint32_t, const Value*) throw();

struct VM
{
    uint8_t pad0[0x360];
    void* ProgressEventTraits;
};

struct Traits
{
    uint8_t pad0[0x80];
    VM* pVM;
};

struct EventDispatcher
{
    uint8_t pad0[0x28];
    Traits* pTraits;
    void* CreateProgressEventObject(void** result, void* type);
};

void* EventDispatcher::CreateProgressEventObject(void** result, void* type)
{
    VM* vm = pTraits->pVM;
    *result = 0;
    Value params[3] = {
        Value(type),
        Value(false),
        Value(false)
    };
    Scaleform_GFx_AS3_ASVM_constructInstance(vm, result, vm->ProgressEventTraits, 3, params);
    Value* p = params + 3;
    int i = 2;
    do
    {
        --p;
        p->Release();
        --i;
    } while (i >= 0);
    return result;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_events_EventDispatcher_CreateProgressEventObject

// @f4 0x1422213c0  Scaleform/gfx/as3/obj/events/as3_obj_events_eventdispatcher.cpp:729
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_DoDispatchEvent {
namespace Scaleform {
namespace GFx {

struct DisplayObject {
    unsigned char pad0[8];
    unsigned int RefCount;
    unsigned char pad1[0x7c];
    unsigned short Flags;
};

namespace AS3 {
namespace Instances {
namespace fl_events {

struct Event {
    unsigned char pad0[0x58];
    unsigned int Phase;
    unsigned char Flags;
    unsigned char pad1[3];
};

struct EventDispatcher {
    unsigned char pad0[0x20];
    unsigned int RefCount;
    unsigned char pad1[4];
    void* pTraitsObj;
protected:
    void DoDispatchEvent(Event* evt, DisplayObject* dispObject);  // src: PC_PDB_2019 0x1422213c0
};

} // namespace fl_events
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

namespace {

struct SPtr {
    void* pObject;
};

struct StaticBuff {
    void* pHeap;
    unsigned __int64 Size;
    unsigned __int64 Reserved;
    SPtr Static[32];
    SPtr* Data;
};

struct TraitsObj {
    unsigned char pad0[0x80];
    void* pVM;
};

struct VmObj {
    unsigned char pad0[0x30];
    void* MHeap;
};

struct RefCounted {
    unsigned char pad0[0x20];
    unsigned int RefCount;
};

struct DispObjHolder {
    unsigned char pad0[0x60];
    SPtr pDispObj;
};

} // namespace

extern "C" {
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void* p);
void Scaleform_RefCountNTSImpl_Release(void* p);
void Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_CaptureEventFlow(void* pThis, Scaleform::GFx::DisplayObject* pObj, StaticBuff* pBuff);
void Scaleform_ArrayStaticBuff_Clear(StaticBuff* pBuff);
bool Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_DispatchSingleEvent(void* pTarget, Scaleform::GFx::AS3::Instances::fl_events::Event* pEvent, bool bCapture);
bool Scaleform_GFx_AS3_Instances_fl_events_Event_IsPropagationStopped(Scaleform::GFx::AS3::Instances::fl_events::Event* pEvent);

__forceinline void MarkDirty(DispObjHolder* obj)
{
    Scaleform::GFx::DisplayObject* po = (Scaleform::GFx::DisplayObject*)obj->pDispObj.pObject;
    if (po != nullptr)
        po->Flags |= 0x20;
}
}

void Scaleform::GFx::AS3::Instances::fl_events::EventDispatcher::DoDispatchEvent(Event* evt, DisplayObject* dispObject)
{
    evt->Flags |= 0x20;
    if (dispObject != nullptr) {
    if (this != nullptr)
        this->RefCount = (this->RefCount + 1) & 0x8fbfffff;
    ++dispObject->RefCount;

    TraitsObj* traitsObj = (TraitsObj*)this->pTraitsObj;
    VmObj* vm = (VmObj*)traitsObj->pVM;
    void* mheap = vm->MHeap;

    StaticBuff captureArray;
    captureArray.Size = 0;
    captureArray.Reserved = 32;
    captureArray.pHeap = mheap;
    for (unsigned n = 0; n < 32; ++n)
        captureArray.Static[n].pObject = nullptr;
    captureArray.Data = captureArray.Static;

    Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_CaptureEventFlow(this, dispObject, &captureArray);

    unsigned __int64 size = captureArray.Size;
    evt->Phase = 1;
    __int64 i = (__int64)size - 1;
    if (i >= 0) {
        do {
            void* target = captureArray.Data[i].pObject;
            if (Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_DispatchSingleEvent(target, evt, true) == 0) {
                MarkDirty((DispObjHolder*)captureArray.Data[i].pObject);
                goto done;
            }
            if (Scaleform_GFx_AS3_Instances_fl_events_Event_IsPropagationStopped(evt) != 0)
                goto done;
        } while (--i >= 0);
    }
    evt->Phase = 2;
    if (Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_DispatchSingleEvent(this, evt, false) == 0) {
        dispObject->Flags |= 0x20;
        goto done;
    }
    if ((evt->Flags & 8) == 0 && (evt->Flags & 0x10) == 0 && (evt->Flags & 1) != 0) {
        unsigned __int64 count = captureArray.Size;
        evt->Phase = 3;
        if (count != 0) {
            unsigned __int64 j = 0;
            do {
                void* target = captureArray.Data[j].pObject;
                if (Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_DispatchSingleEvent(target, evt, false) == 0) {
                    MarkDirty((DispObjHolder*)captureArray.Data[j].pObject);
                    goto done;
                }
                if (Scaleform_GFx_AS3_Instances_fl_events_Event_IsPropagationStopped(evt) != 0)
                    goto done;
            } while (++j < count);
        }
    }
    goto done;
done:
    Scaleform_ArrayStaticBuff_Clear(&captureArray);
    SPtr* slot = (SPtr*)&captureArray.Data;
    for (int k = 31; k >= 0; --k) {
        SPtr* item = --slot;
        void* obj = item->pObject;
        if (obj == nullptr)
            continue;
        if (((uintptr_t)obj & 1) != 0) {
            item->pObject = (void*)((char*)obj - 1);
        } else {
            RefCounted* rc = (RefCounted*)obj;
            unsigned int ref = rc->RefCount;
            if (ref & 0x3fffff) {
                rc->RefCount = ref - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(obj);
            }
        }
    }
    Scaleform_RefCountNTSImpl_Release(dispObject);
    if (((uintptr_t)this & 1) == 0) {
        RefCounted* rc = (RefCounted*)this;
        unsigned int ref = rc->RefCount;
        if (ref & 0x3fffff) {
            rc->RefCount = ref - 1;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(this);
        }
    }
    } else {
        Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_DispatchSingleEvent(this, evt, false);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_DoDispatchEvent

// @f4 0x1422254d0  Scaleform/gfx/as3/obj/events/as3_obj_events_mouseevent.cpp:436
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_MouseEvent_SetStageCoords {
// src: PC_PDB_2019 0x1422254d0
// Scaleform/GFx/AS3/Obj/Events/AS3_Obj_Events_All.cpp: stores the stage point as the event's local coordinates
// (in the target display object's space), or zero when the target is not a display object.

// Matrix2x4<float> identity rows ({1,0,0,0} and {0,1,0,0}).
extern const __m128 xmm_0000000000000000000000003f800000;
extern const __m128 xmm_00000000000000003f80000000000000;

namespace Scaleform
{
namespace Render
{
    // src: PC_PDB_2019 (Scaleform::Render::Point<float>)
    template <typename T>
    class Point
    {
    public:
        Point() { }

        T x;   // 00
        T y;   // 04
    };
    typedef Point<float> PointF;

    template <typename T>
    class Matrix2x4Data
    {
    public:
        __declspec(align(16)) T M[2][4];
    };

    // src: PC_PDB_2019 (Scaleform::Render::Matrix2x4<float>)
    template <typename T>
    class Matrix2x4 : public Matrix2x4Data<T>
    {
    public:
        Matrix2x4()
        {
            SetIdentity();
        }

        void SetIdentity()
        {
            _mm_store_ps(this->M[0], xmm_0000000000000000000000003f800000);
            _mm_store_ps(this->M[1], xmm_00000000000000003f80000000000000);
        }

        void TransformByInverse(Point<T>* result, const Point<T>& p) const;
    };
    typedef Matrix2x4<float> Matrix2F;
}

namespace GFx
{
    typedef Render::Matrix2F Matrix;

    class DisplayObjectBase
    {
    public:
        void GetWorldMatrix(Matrix* pmat) const;
    };

    class DisplayObject : public DisplayObjectBase
    {
    };

namespace AS3
{
    class Object;
    class VMAppDomain;

    // src: PC_PDB_2019 (Scaleform::GFx::AS3::Value, reduced)
    class Value
    {
    public:
        enum KindType
        {
            kUndefined = 0,
            kKindMask = 0x1f,
            kWeakRef = 0x200
        };

        Value(Object* v) : Flags(0), Bonus(0)
        {
            AssignUnsafe(v);
        }

        ~Value()
        {
            if (IsRefCounted())
                Release();
        }

        KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
        bool IsRefCounted() const { return GetKind() > 9; }
        bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }

        void Release()
        {
            if (IsWeakRef())
                ReleaseWeakRef();
            else
                ReleaseInternal(this);
        }

        void AssignUnsafe(Object* v) throw();

        static void ReleaseInternal(Value* v);   // ReleaseInternal

    private:
        void ReleaseWeakRef();

        unsigned int Flags;   // 00
        void* Bonus;          // 08
        void* value[2];       // 10
    };

    // src: PC_PDB_2019 (Scaleform::GFx::AS3::VM, reduced)
    class VM
    {
    public:
        VMAppDomain& GetCurrentAppDomain() const { return *CurrentDomain; }
        bool IsOfType(const Value& v, const char* type_name, VMAppDomain& appDomain);

        char pad000[0x1a0];
        VMAppDomain* CurrentDomain;   // 1a0
    };

    class Traits
    {
    public:
        VM& GetVM() const { return *pVM; }

        char pad00[0x80];
        VM* pVM;   // 80
    };

    // src: PC_PDB_2019 (Scaleform::GFx::AS3::Object, reduced)
    class Object
    {
    public:
        VM& GetVM() const { return pTraits->GetVM(); }

        char pad00[0x28];
        Traits* pTraits;   // 28
    };

namespace Instances
{
namespace fl_display
{
    class DisplayObject : public Object
    {
    public:
        char pad30[0x60 - 0x30];
        GFx::DisplayObject* pDispObj;   // 60
    };
}

namespace fl_events
{
    class Event : public Object
    {
    public:
        char pad30[0x50 - 0x30];
        Object* Target;          // 50
        Object* CurrentTarget;   // 58
    };

    class MouseEvent : public Event
    {
    public:
        void SetStageCoords(const Render::PointF& p) throw();

        int Delta;           // 60
        Object* RelatedObj;  // 68
        double LocalX;       // 70
        double LocalY;       // 78
    };

    void MouseEvent::SetStageCoords(const Render::PointF& p) throw()
    {
        Render::PointF loc;
        if (Target && GetVM().IsOfType(Value(Target), "flash.display.DisplayObject", GetVM().GetCurrentAppDomain()))
        {
            GFx::DisplayObject* pdispObj = static_cast<fl_display::DisplayObject*>(Target)->pDispObj;
            Matrix m;
            pdispObj->GetWorldMatrix(&m);
            m.TransformByInverse(&loc, p);
            LocalX = loc.x;
            LocalY = loc.y;
        }
        else
        {
            LocalX = LocalY = 0;
        }
    }
}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_MouseEvent_SetStageCoords

// @f4 0x142228c00  Scaleform/gfx/as3/obj/events/as3_obj_events_mouseevent.cpp:251
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_MouseEvent_stageXGet {
// src: PC_PDB_2019 0x142228c00
// Scaleform/GFx/AS3/Obj/Events/AS3_Obj_Events_All.cpp: the stageX getter: the event's local point taken to stage
// space through the target display object's world matrix, in pixels (0 when the target is not a display object).

// Matrix2x4<float> identity rows ({1,0,0,0} and {0,1,0,0}).
extern const __m128 xmm_0000000000000000000000003f800000;
extern const __m128 xmm_00000000000000003f80000000000000;

namespace Scaleform
{
namespace Render
{
    // src: PC_PDB_2019 (Scaleform::Render::Point<float>)
    template <typename T>
    class Point
    {
    public:
        Point() { }
        Point(T x0, T y0) : x(x0), y(y0) { }

        T x;   // 00
        T y;   // 04
    };
    typedef Point<float> PointF;

    template <typename T>
    class Matrix2x4Data
    {
    public:
        __declspec(align(16)) T M[2][4];
    };

    // src: PC_PDB_2019 (Scaleform::Render::Matrix2x4<float>)
    template <typename T>
    class Matrix2x4 : public Matrix2x4Data<T>
    {
    public:
        Matrix2x4()
        {
            SetIdentity();
        }

        void SetIdentity()
        {
            _mm_store_ps(this->M[0], xmm_0000000000000000000000003f800000);
            _mm_store_ps(this->M[1], xmm_00000000000000003f80000000000000);
        }

        Point<T> Transform(const Point<T>& p) const
        {
            return Point<T>(this->M[0][0] * p.x + this->M[0][1] * p.y + this->M[0][3],
                            this->M[1][0] * p.x + this->M[1][1] * p.y + this->M[1][3]);
        }
    };
    typedef Matrix2x4<float> Matrix2F;

    inline float TwipsToPixels(float x) { return x * 0.05f; }
}

namespace GFx
{
    typedef Render::Matrix2F Matrix;

    class DisplayObjectBase
    {
    public:
        void GetWorldMatrix(Matrix* pmat) const;
    };

    class DisplayObject : public DisplayObjectBase
    {
    };

namespace AS3
{
    class Object;
    class VMAppDomain;

    // src: PC_PDB_2019 (Scaleform::GFx::AS3::Value, reduced)
    class Value
    {
    public:
        enum KindType
        {
            kUndefined = 0,
            kKindMask = 0x1f,
            kWeakRef = 0x200
        };

        Value(Object* v) : Flags(0), Bonus(0)
        {
            AssignUnsafe(v);
        }

        ~Value()
        {
            if (IsRefCounted())
                Release();
        }

        KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
        bool IsRefCounted() const { return GetKind() > 9; }
        bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }

        void Release()
        {
            if (IsWeakRef())
                ReleaseWeakRef();
            else
                ReleaseInternal(this);
        }

        void AssignUnsafe(Object* v) throw();

        static void ReleaseInternal(Value* v);   // ReleaseInternal

    private:
        void ReleaseWeakRef();

        unsigned int Flags;   // 00
        void* Bonus;          // 08
        void* value[2];       // 10
    };

    // src: PC_PDB_2019 (Scaleform::GFx::AS3::VM, reduced)
    class VM
    {
    public:
        VMAppDomain& GetCurrentAppDomain() const { return *CurrentDomain; }
        bool IsOfType(const Value& v, const char* type_name, VMAppDomain& appDomain);

        char pad000[0x1a0];
        VMAppDomain* CurrentDomain;   // 1a0
    };

    class Traits
    {
    public:
        VM& GetVM() const { return *pVM; }

        char pad00[0x80];
        VM* pVM;   // 80
    };

    // src: PC_PDB_2019 (Scaleform::GFx::AS3::Object, reduced)
    class Object
    {
    public:
        VM& GetVM() const { return pTraits->GetVM(); }

        char pad00[0x28];
        Traits* pTraits;   // 28
    };

namespace Instances
{
namespace fl_display
{
    class DisplayObject : public Object
    {
    public:
        char pad30[0x60 - 0x30];
        GFx::DisplayObject* pDispObj;   // 60
    };
}

namespace fl_events
{
    class Event : public Object
    {
    public:
        char pad30[0x50 - 0x30];
        Object* Target;          // 50
        Object* CurrentTarget;   // 58
    };

    class MouseEvent : public Event
    {
    public:
        void stageXGet(double& result) throw();

        int Delta;           // 60
        Object* RelatedObj;  // 68
        double LocalX;       // 70
        double LocalY;       // 78
    };

    void MouseEvent::stageXGet(double& result) throw()
    {
        if (Target && GetVM().IsOfType(Value(Target), "flash.display.DisplayObject", GetVM().GetCurrentAppDomain()))
        {
            GFx::DisplayObject* pdispObj = static_cast<fl_display::DisplayObject*>(Target)->pDispObj;
            Matrix m;
            pdispObj->GetWorldMatrix(&m);
            result = Render::TwipsToPixels(m.Transform(Render::PointF((float)LocalX, (float)LocalY)).x);
        }
        else
        {
            result = 0;
        }
    }
}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_MouseEvent_stageXGet

// @f4 0x142228d90  Scaleform/gfx/as3/obj/events/as3_obj_events_mouseevent.cpp:273
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_MouseEvent_stageYGet {
// src: PC_PDB_2019 0x142228d90
// Scaleform/GFx/AS3/Obj/Events/AS3_Obj_Events_All.cpp: the stageY getter: the event's local point taken to stage
// space through the target display object's world matrix, in pixels (0 when the target is not a display object).

// Matrix2x4<float> identity rows ({1,0,0,0} and {0,1,0,0}).
extern const __m128 xmm_0000000000000000000000003f800000;
extern const __m128 xmm_00000000000000003f80000000000000;

namespace Scaleform
{
namespace Render
{
    // src: PC_PDB_2019 (Scaleform::Render::Point<float>)
    template <typename T>
    class Point
    {
    public:
        Point() { }
        Point(T x0, T y0) : x(x0), y(y0) { }

        T x;   // 00
        T y;   // 04
    };
    typedef Point<float> PointF;

    template <typename T>
    class Matrix2x4Data
    {
    public:
        __declspec(align(16)) T M[2][4];
    };

    // src: PC_PDB_2019 (Scaleform::Render::Matrix2x4<float>)
    template <typename T>
    class Matrix2x4 : public Matrix2x4Data<T>
    {
    public:
        Matrix2x4()
        {
            SetIdentity();
        }

        void SetIdentity()
        {
            _mm_store_ps(this->M[0], xmm_0000000000000000000000003f800000);
            _mm_store_ps(this->M[1], xmm_00000000000000003f80000000000000);
        }

        Point<T> Transform(const Point<T>& p) const
        {
            return Point<T>(this->M[0][0] * p.x + this->M[0][1] * p.y + this->M[0][3],
                            this->M[1][0] * p.x + this->M[1][1] * p.y + this->M[1][3]);
        }
    };
    typedef Matrix2x4<float> Matrix2F;

    inline float TwipsToPixels(float x) { return x * 0.05f; }
}

namespace GFx
{
    typedef Render::Matrix2F Matrix;

    class DisplayObjectBase
    {
    public:
        void GetWorldMatrix(Matrix* pmat) const;
    };

    class DisplayObject : public DisplayObjectBase
    {
    };

namespace AS3
{
    class Object;
    class VMAppDomain;

    // src: PC_PDB_2019 (Scaleform::GFx::AS3::Value, reduced)
    class Value
    {
    public:
        enum KindType
        {
            kUndefined = 0,
            kKindMask = 0x1f,
            kWeakRef = 0x200
        };

        Value(Object* v) : Flags(0), Bonus(0)
        {
            AssignUnsafe(v);
        }

        ~Value()
        {
            if (IsRefCounted())
                Release();
        }

        KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
        bool IsRefCounted() const { return GetKind() > 9; }
        bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }

        void Release()
        {
            if (IsWeakRef())
                ReleaseWeakRef();
            else
                ReleaseInternal(this);
        }

        void AssignUnsafe(Object* v) throw();

        static void ReleaseInternal(Value* v);   // ReleaseInternal

    private:
        void ReleaseWeakRef();

        unsigned int Flags;   // 00
        void* Bonus;          // 08
        void* value[2];       // 10
    };

    // src: PC_PDB_2019 (Scaleform::GFx::AS3::VM, reduced)
    class VM
    {
    public:
        VMAppDomain& GetCurrentAppDomain() const { return *CurrentDomain; }
        bool IsOfType(const Value& v, const char* type_name, VMAppDomain& appDomain);

        char pad000[0x1a0];
        VMAppDomain* CurrentDomain;   // 1a0
    };

    class Traits
    {
    public:
        VM& GetVM() const { return *pVM; }

        char pad00[0x80];
        VM* pVM;   // 80
    };

    // src: PC_PDB_2019 (Scaleform::GFx::AS3::Object, reduced)
    class Object
    {
    public:
        VM& GetVM() const { return pTraits->GetVM(); }

        char pad00[0x28];
        Traits* pTraits;   // 28
    };

namespace Instances
{
namespace fl_display
{
    class DisplayObject : public Object
    {
    public:
        char pad30[0x60 - 0x30];
        GFx::DisplayObject* pDispObj;   // 60
    };
}

namespace fl_events
{
    class Event : public Object
    {
    public:
        char pad30[0x50 - 0x30];
        Object* Target;          // 50
        Object* CurrentTarget;   // 58
    };

    class MouseEvent : public Event
    {
    public:
        void stageYGet(double& result) throw();

        int Delta;           // 60
        Object* RelatedObj;  // 68
        double LocalX;       // 70
        double LocalY;       // 78
    };

    void MouseEvent::stageYGet(double& result) throw()
    {
        if (Target && GetVM().IsOfType(Value(Target), "flash.display.DisplayObject", GetVM().GetCurrentAppDomain()))
        {
            GFx::DisplayObject* pdispObj = static_cast<fl_display::DisplayObject*>(Target)->pDispObj;
            Matrix m;
            pdispObj->GetWorldMatrix(&m);
            Render::PointF p = m.Transform(Render::PointF((float)LocalX, (float)LocalY));
            result = Render::TwipsToPixels(p.y);
        }
        else
        {
            result = 0;
        }
    }
}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_MouseEvent_stageYGet
