#include "f4_common.h"

extern void Scaleform_GFx_AS3_Value_ReleaseInternal(void*);
extern void Scaleform_GFx_AS3_Value_ReleaseWeakRef(void*);
extern void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void*);
namespace Scaleform { namespace GFx { namespace AS3 {
class Value {
    unsigned Flags;
    void *Bonus;
    union NumberData { double number; void* objectAndClosure[2]; } data;
    void release() {
        if (static_cast<int>(Flags & 31) > 9) {
            if (static_cast<unsigned char>(Flags >> 9) & 1)
                Scaleform_GFx_AS3_Value_ReleaseWeakRef(this);
            else
                Scaleform_GFx_AS3_Value_ReleaseInternal(this);
        }
    }
public:
    Value() : Flags(0), Bonus(0) {}
    ~Value() { release(); }
    void setNumber(const double& n) {
        release();
        NumberData value;
        value.number = n;
        Flags = (Flags & ~31u) | 4;
        data = value;
    }
};
class Object {
public:
    char gcState[32];
    unsigned RefCount;
    void addRef() { ++RefCount; RefCount &= 0x8fbfffff; }
    void release() {
        if (RefCount & 0x3fffff) {
            --RefCount;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(this);
        }
    }
};
template<class T> class SPtr {
public:
    T* pObject;
    SPtr() : pObject(0) {}
    void release() {
        if (pObject) {
            if (reinterpret_cast<uintptr_t>(pObject) & 1)
                pObject = reinterpret_cast<T*>(reinterpret_cast<uintptr_t>(pObject)-1);
            else
                pObject->release();
        }
    }
    ~SPtr() { release(); }
    void assign(const SPtr& rhs) {
        if (&rhs != this) {
            if (rhs.pObject) rhs.pObject->addRef();
            release();
            pObject = rhs.pObject;
        }
    }
};
extern bool Scaleform_GFx_AS3_ASVM_constructInstance(void*, void*, void*,unsigned,const void*);
class ASVM {
public:
    char vmState[920];
    Object *rectangleClass;
};
struct Traits { char state[128]; ASVM* pVM; };

struct RectD { double x1,y1,x2,y2; };
struct MovieDisplayObject { char state[128]; RectD* scrollRect; };
namespace Instances {
namespace fl_geom { class Rectangle : public Object {}; }
namespace fl_display {
class DisplayObject {
    char objectState[40];
    Traits* pTraits;
    char eventState[48];
    MovieDisplayObject* pDispObj;
public:
    void scrollRectGet(SPtr<fl_geom::Rectangle>&);
};
inline int pixels(double twips) {
    double value = twips * 0.05;
    return value > 0 ? int(value + 0.5) : int(value - 0.5);
}
// src: PC_PDB_2019 0x142262d00
void DisplayObject::scrollRectGet(SPtr<fl_geom::Rectangle>& result) {
    const RectD* r = pDispObj->scrollRect;
    if (r) {
        Value argv[4];
        argv[0].setNumber(pixels(r->x1));
        argv[1].setNumber(pixels(r->y1));
        argv[2].setNumber(pixels(r->x2-r->x1));
        argv[3].setNumber(pixels(r->y2-r->y1));
        ASVM* vm = pTraits->pVM;
        Scaleform_GFx_AS3_ASVM_constructInstance(vm, &result, vm->rectangleClass, 4, argv);
    } else if (result.pObject) {
        result.release();
        result.pObject = 0;
    }
}
}}}}}
