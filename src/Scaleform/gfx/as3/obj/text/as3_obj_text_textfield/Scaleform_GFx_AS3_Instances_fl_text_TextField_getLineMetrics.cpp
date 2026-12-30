#include "f4_common.h"
extern bool Scaleform_Render_Text_DocView_GetLineMetrics(void *, unsigned, void *);
extern void *Scaleform_GFx_AS3_VM_GetClass(void *, const void *, void *);
extern bool Scaleform_GFx_AS3_ASVM_constructInstance(void *, void *, void *, unsigned, const void *);
extern void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void *);
extern void Scaleform_GFx_AS3_Value_ReleaseWeakRef(void *);
extern void Scaleform_GFx_AS3_Value_ReleaseInternal(void *);
namespace Scaleform {
namespace GFx {
namespace AS3 {
struct NameRef {
  const char *data;
  size_t length;
  NameRef(const char *p, size_t n) : data(p), length(n) {}
};
struct VM {
  char systemState[416];
  void *CurrentDomain;
};
struct Traits {
  char traitState[128];
  VM *pVM;
};
struct GCObject {
  char objectState[32];
  unsigned RefCount;
  void retain() { RefCount = (RefCount + 1) & 0x8fbfffff; }
  void release() {
    if (!(uintptr_t(this) & 1) && (RefCount & 0x3fffff)) {
      --RefCount;
      Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(this);
    }
  }
};
template <class T> class SPtr {
public:
  T *pObject;
  SPtr(T *p) : pObject(p) {
    if (pObject)
      pObject->retain();
  }
  ~SPtr() {
    if (pObject) {
      if (uintptr_t(pObject) & 1)
        pObject = reinterpret_cast<T *>(uintptr_t(pObject) - 1);
      else
        pObject->release();
    }
  }
};
class Value {
public:
  unsigned Flags;
  void *Bonus;
  union Payload {
    double number;
    struct {
      void *object;
      void *extra;
    } pointers;
  } value;
  Value() : Flags(0), Bonus(0) {}
  void setNumber(double number) {
    Flags = 4;
    Payload data;
    data.number = number;
    value = data;
  }
  ~Value() {
    if (int(Flags & 31) > 9) {
      if (static_cast<unsigned char>(Flags >> 9) & 1)
        Scaleform_GFx_AS3_Value_ReleaseWeakRef(this);
      else
        Scaleform_GFx_AS3_Value_ReleaseInternal(this);
    }
  }
};
namespace Instances {
namespace fl_text {
class TextLineMetrics;
struct LineMetrics {
  unsigned Width, Height, Ascent, Descent;
  int FirstCharXOff, Leading;
};
struct DocView {
  bool GetLineMetrics(unsigned index, LineMetrics *m) {
    return Scaleform_Render_Text_DocView_GetLineMetrics(this, index, m);
  }
};
struct NativeTextField {
  char displayState[224];
  DocView *document;
};
class TextField {
public:
  char objectState[40];
  Traits *pTraits;
  char fieldState[48];
  NativeTextField *pDispObj;
  void getLineMetrics(SPtr<TextLineMetrics> &, long);
};
inline int pixelRound(double n) {
  if (n > 0)
    return int(n + 0.5);
  return int(n - 0.5);
}
// src: PC_PDB_2019 0x1423b4930
void TextField::getLineMetrics(SPtr<TextLineMetrics> &result, long lineIndex) {
  LineMetrics metrics;
  if (!pDispObj->document->GetLineMetrics(lineIndex, &metrics))
    return;
  Value argv[6];
  argv[0].setNumber(pixelRound(metrics.Ascent / 20));
  argv[1].setNumber(pixelRound(metrics.Descent / 20));
  argv[2].setNumber(pixelRound(metrics.Height / 20));
  argv[3].setNumber(pixelRound(metrics.Leading / 20));
  argv[4].setNumber(pixelRound(metrics.Width / 20));
  argv[5].setNumber(pixelRound(metrics.FirstCharXOff / 20));
  VM *vm = pTraits->pVM;
  GCObject *cls;
  {
    NameRef name("flash.text.TextLineMetrics", 26);
    cls = static_cast<GCObject *>(Scaleform_GFx_AS3_VM_GetClass(vm, &name, vm->CurrentDomain));
  }
  SPtr<GCObject> held(cls);
  Scaleform_GFx_AS3_ASVM_constructInstance(vm, &result, held.pObject, 6, argv);
}
}
}
}
}
}
