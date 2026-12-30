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
    char vmState[744];
    Object *matrixClass;
};
struct Traits { char state[128]; ASVM* pVM; };
struct Matrix2F { float M[2][4]; };
class DisplayObject {
public:
    virtual ~DisplayObject();
    virtual void reserved();
    virtual const Matrix2F& getMatrix() const;
};
namespace Instances { namespace fl_geom {
class Matrix : public Object {};
class Transform {
    char objectState[40];
    Traits* pTraits;
    char transformState[16];
    DisplayObject* pDispObj;
public:
    void matrixGet(SPtr<Matrix>& result);
};
// src: PC_PDB_2019 0x1423d0ec0
void Transform::matrixGet(SPtr<Matrix>& result) {
    ASVM* vm = pTraits->pVM;
    SPtr<Matrix> instance;
    Value argv[6];
    const Matrix2F& pmatrix = pDispObj->getMatrix();
    const float a = pmatrix.M[0][0], c = pmatrix.M[0][1], tx = pmatrix.M[0][3];
    const float b = pmatrix.M[1][0], d = pmatrix.M[1][1], ty = pmatrix.M[1][3];
    argv[0].setNumber(a);
    argv[1].setNumber(b);
    argv[2].setNumber(c);
    argv[3].setNumber(d);
    argv[4].setNumber(tx * 0.05f);
    argv[5].setNumber(ty * 0.05f);
    Scaleform_GFx_AS3_ASVM_constructInstance(vm,&instance,vm->matrixClass,6,argv);
    result.assign(instance);
}
} } } } }
