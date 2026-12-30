// Functions of shared/extradata/MultiBoundMarkerData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include "TESForm.h"
#include <stddef.h>
#include <intrin.h>
#include <math.h>
#include "shared/HandleManager.h"

// @f4 0x1400df190  shared/extradata/MultiBoundMarkerData.cpp:203
struct __declspec(align(16)) NiPoint4 {
  float x, y, z, w;
  void Set(float newX, float newY, float newZ, float newW) {
    x = newX;
    y = newY;
    z = newZ;
    w = newW;
  }
};
struct NiMatrix3 {
  NiPoint4 row[3];
  NiMatrix3 &operator=(const NiMatrix3 &other) {
    for (int i = 0; i < 3; ++i) {
      const NiPoint4 &source = other.row[i];
      row[i].Set(source.x, source.y, source.z, source.w);
    }
    return *this;
  }
};
struct NiTransform {
  NiMatrix3 rotate;
  NiPoint3 translate;
  float scale;
  NiTransform() : scale(1.0f) {}
};
struct NiRefObject;
struct NiDispatch {
  void *destructor;
  void (*deleteThis)(NiRefObject *);
};
struct NiRefObject {
  NiDispatch *methods;
  volatile long references;
  unsigned long IncRefCount() { return _InterlockedIncrement(&references); }
  unsigned long DecRefCount() {
    unsigned long remaining = _InterlockedDecrement(&references);
    if (remaining == 0)
      methods->deleteThis(this);
    return remaining;
  }
};
template <class T> struct ShapePointer {
  T *ptr;
  ShapePointer &operator=(T &ref) {
    T *object = &ref;
    T *previous = ptr;
    if (previous != object) {
      object->IncRefCount();
      ptr = object;
      if (previous)
        previous->DecRefCount();
    }
    return *this;
  }
  ShapePointer &operator=(T *object) {
    T *previous = ptr;
    if (previous != object) {
      if (object)
        object->IncRefCount();
      ptr = object;
      if (previous)
        previous->DecRefCount();
    }
    return *this;
  }
};
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager *, int *);
struct MemoryManager {
  void *Allocate(size_t size, unsigned alignment, bool aligned);
  static MemoryManager *GetSingleton() {
    if (MemoryManager_Instance_uiinitFence != 2)
      MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return &MemoryManager_Instance_cbuffer;
  }
};
extern __declspec(thread) unsigned etMemContextS;
struct AutoMemContext {
  unsigned previous;
  explicit AutoMemContext(unsigned current) : previous(etMemContextS) {
    etMemContextS = current;
  }
  ~AutoMemContext() { etMemContextS = previous; }
};

extern NiMatrix3 NiMatrix3_IDENTITY;
struct BSMultiBoundAABB : NiRefObject {
  char shape[0x30 - sizeof(NiRefObject)];
  NiPoint3 halfExtent;
  float alignment;
  void setCenter(const NiPoint3 &p) {
    struct Methods {
      void *object[48];
      void (*center)(BSMultiBoundAABB *, const NiPoint3 &);
    };
    reinterpret_cast<Methods *>(methods)->center(this, p);
  }
  static void *operator new(size_t);
  BSMultiBoundAABB();
};
struct BSMultiBoundOBB : BSMultiBoundAABB {
  NiMatrix3 rotation;
  static void *operator new(size_t s) {
    return MemoryManager::GetSingleton()->Allocate(s, 16, true);
  }
  BSMultiBoundOBB();
  void setTransform(const NiTransform &t) {
    struct Methods {
      void *object[49];
      void (*transform)(BSMultiBoundOBB *, const NiTransform &);
    };
    reinterpret_cast<Methods *>(methods)->transform(this, t);
  }
};
struct BSMultiBound : NiRefObject {
  unsigned visitState;
  ShapePointer<BSMultiBoundAABB> shape;
  BSMultiBound();
  static void *operator new(size_t s) {
    return MemoryManager::GetSingleton()->Allocate(s, 0, false);
  }
};
class BSMultiBoundRoom : public NiRefObject {
public:
  char node[0x140 - sizeof(NiRefObject)];
  ShapePointer<BSMultiBound> bound;
  char room[0x68];
  BSMultiBoundRoom();
  static void *operator new(size_t s) {
    return MemoryManager::GetSingleton()->Allocate(s, 16, true);
  }
};
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis() throw();
  long refCount;
  void Release() {
    unsigned remaining = _InterlockedExchangeAdd(&refCount, -1) - 1;
    if (!(remaining & 0x3ff))
      DeleteThis();
  }
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char referenceData[0xc0 - 0x30];
  NiPoint3 rotation;
  float alignment;
  NiPoint3 position;
};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
  ~NiPointer() {
    if (ptr)
      ptr->Release();
  }
  void Set(T *value) {
    T *old = ptr;
    if (old != value) {
      if (value)
        _InterlockedIncrement(&value->refCount);
      ptr = value;
      if (old)
        old->Release();
    }
  }
};
template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
};
template <class T, class Handle> class BSPointerHandle : public Handle {
public:
  BSPointerHandle() { value = 0; }

  BSPointerHandle(const BSPointerHandle &h) { value = h.value; }
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> RefHandle;
struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool
  GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &handle,
                  NiPointer<T> &out) throw() {
    if (handle.value) {
      unsigned index = handle.value & 0x1fffff;
      unsigned age = handle.value & 0x3e00000;
      HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
      out.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (static_cast<unsigned>(out.ptr->refCount) >> 11) != index) {
        handle.value = 0;
        out.Set(0);
      }
    } else
      out.Set(0);
    return out.ptr != 0;
  }
  static bool GetSmartPointer(
      BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> const &handle,
      NiPointer<T> &out) throw() {
    if (handle.value) {
      unsigned index = handle.value & 0x1fffff;
      unsigned age = handle.value & 0x3e00000;
      HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
      out.Set(entry.object);
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (static_cast<unsigned>(out.ptr->refCount) >> 11) != index) {
        out.Set(0);
      }
    } else
      out.Set(0);
    return out.ptr != 0;
  }
};
typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>
    RefManager;

extern const NiPoint3 &TESObjectREFR_GetMultiBoundHalfExtent(TESObjectREFR *);
extern void TESObjectREFR_GetTransform(const TESObjectREFR *, NiTransform &);
class MultiBoundMarkerData {
public:
  static BSMultiBoundRoom *CreateRoomForRef(RefHandle);
};
// src: PC_PDB_2019 0x1400df190
BSMultiBoundRoom *MultiBoundMarkerData::CreateRoomForRef(RefHandle ahRef) {
  AutoMemContext context(0x68);
  NiPointer<TESObjectREFR> spref;
  RefManager::GetSmartPointer(ahRef, spref);

  BSMultiBoundRoom *room = 0;
  if (spref.ptr) {
    BSMultiBoundAABB *shape;
    if (fabsf(spref.ptr->rotation.x) < 0.01f &&
        fabsf(spref.ptr->rotation.y) < 0.01f &&
        fabsf(spref.ptr->rotation.z) < 0.01f) {
      shape = new BSMultiBoundAABB;
      shape->halfExtent = TESObjectREFR_GetMultiBoundHalfExtent(spref.ptr);
      shape->setCenter(spref.ptr->position);
    } else {
      BSMultiBoundOBB *oriented = new BSMultiBoundOBB;
      oriented->halfExtent = TESObjectREFR_GetMultiBoundHalfExtent(spref.ptr);
      oriented->rotation = NiMatrix3_IDENTITY;
      NiTransform ktransf;
      TESObjectREFR_GetTransform(spref.ptr, ktransf);
      oriented->setTransform(ktransf);
      shape = oriented;
    }
    room = new BSMultiBoundRoom;
    BSMultiBound *bound = new BSMultiBound;
    bound->shape = *shape;
    room->bound = bound;
  }
  return room;
}
