#include <xmmintrin.h>
extern const __m128 xmm_3f800000000000000000000000000000;
#include "f4_common.h"

extern void Scaleform_GFx_AS3_Value_ReleaseInternal(void *);
extern void Scaleform_GFx_AS3_Value_ReleaseWeakRef(void *);
extern void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void *);
namespace Scaleform {
namespace GFx {
namespace AS3 {
class Value {
  unsigned Flags;
  void *Bonus;
  union NumberData {
    double number;
    void *objectAndClosure[2];
  } data;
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
  void setNumber(const float &n) {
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
  void addRef() {
    ++RefCount;
    RefCount &= 0x8fbfffff;
  }
  void release() {
    if (RefCount & 0x3fffff) {
      --RefCount;
      Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(this);
    }
  }
};
template <class T> class SPtr {
public:
  T *pObject;
  SPtr() : pObject(0) {}
  void release() {
    if (pObject) {
      if (reinterpret_cast<uintptr_t>(pObject) & 1)
        pObject =
            reinterpret_cast<T *>(reinterpret_cast<uintptr_t>(pObject) - 1);
      else
        pObject->release();
    }
  }
  ~SPtr() { release(); }
  void assign(const SPtr &rhs) {
    if (&rhs != this) {
      if (rhs.pObject)
        rhs.pObject->addRef();
      release();
      pObject = rhs.pObject;
    }
  }
};
extern bool Scaleform_GFx_AS3_ASVM_constructInstance(void *, void *, void *, unsigned, const void *);
class ASVM {
public:
  char vmState[752];
  Object *matrixClass;
};
struct Traits {
  char state[128];
  ASVM *pVM;
};
struct Matrix3F {
  float M[3][4];
  Matrix3F(const Matrix3F &rhs) { memcpy(M, rhs.M, sizeof(M)); }
};
struct Matrix4F {
  float elements[16];
  Matrix4F(float a0, float a1, float a2, float a3, float a4, float a5, float a6,
           float a7, float a8, float a9, float a10, float a11) {
    elements[0] = a0;
    elements[1] = a1;
    elements[2] = a2;
    elements[3] = a3;
    elements[4] = a4;
    elements[5] = a5;
    elements[6] = a6;
    elements[7] = a7;
    elements[8] = a8;
    elements[9] = a9;
    elements[10] = a10;
    elements[11] = a11;
    memcpy(elements + 12, &xmm_3f800000000000000000000000000000, 16);
  }
};
class DisplayObject {
public:
  virtual ~DisplayObject();
  virtual void reserved();
  virtual void getMatrix();
  virtual void setMatrix();
  virtual const Matrix3F &getMatrix3D() const;
};
namespace Instances {
namespace fl_geom {
class Matrix3D : public Object {
public:
  char matrixState[156];
  DisplayObject *pDispObj;
};
class Transform {
  char objectState[40];
  Traits *pTraits;
  char transformState[16];
  DisplayObject *pDispObj;

public:
  void matrix3DGet(SPtr<Matrix3D> &result);
};
// src: PC_PDB_2019 0x1423d08f0
void Transform::matrix3DGet(SPtr<Matrix3D> &result) {
  if (!pDispObj)
    return;
  ASVM *vm = pTraits->pVM;
  SPtr<Matrix3D> pmatrix3D;
  Value argv[16];
  const Matrix3F source = pDispObj->getMatrix3D();
  Matrix4F mat4(source.M[0][0], source.M[0][1], source.M[0][2], source.M[0][3],
                source.M[1][0], source.M[1][1], source.M[1][2], source.M[1][3],
                source.M[2][0], source.M[2][1], source.M[2][2], source.M[2][3]);
  for (int i = 0; i < 16; ++i)
    argv[i].setNumber(mat4.elements[i]);
  if (Scaleform_GFx_AS3_ASVM_constructInstance(vm, &pmatrix3D, vm->matrixClass, 16, argv))
    pmatrix3D.pObject->pDispObj = pDispObj;
  result.assign(pmatrix3D);
}
} // namespace fl_geom
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
