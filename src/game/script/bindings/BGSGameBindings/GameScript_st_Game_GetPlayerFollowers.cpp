#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#include "Actor.h"
#include "BSReadWriteLock.h"
#include "BSScrapArray.h"
#include <new>
#include "shared/HandleManager.h"
extern const char BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[], BSTArrayBase_IAllocatorFunctor_vftable[];
class PlayerCharacter : public Actor {
public:
  ExtraDataList *GetExtraList() const { return spExtraList.pPtr; }
};
extern PlayerCharacter *pPlayer_2;
struct ExtraFollower;
class ExtraDataList {
public:
  char extraData[32];
  BSReadWriteLock lock;
};
#include "BSPointerHandle.h"
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
struct Follower {
  ActorHandle handle;
  unsigned flags;
};
struct FollowerArray : BSTArrayHeapAllocator {
  unsigned size;
};
struct ExtraFollower {
  char baseAndState[24];
  FollowerArray followers;
  struct IteratorBase {
    ~IteratorBase() {}
  };
  struct Iterator : IteratorBase {
    Follower *p;
    Iterator(Follower *item) : p(item) {}

    bool operator!=(const Iterator &rhs) const { return p != rhs.p; }
    Follower &operator*() const { return *p; }
    void operator++() { ++p; }
  };
  Follower *beginPtr() const {
    Follower *first = 0;
    if (followers.size)
      first = static_cast<Follower *>(followers.data);
    return first;
  }
  Follower *endPtr() const {
    Follower *p;
    if (!followers.size)
      p = 0;
    else
      p = static_cast<Follower *>(followers.data) + followers.size;
    return p;
  }
};
extern ExtraFollower *ExtraDataList_GetFollowerExtra(ExtraDataList *);
extern bool Actor_IsFollowing_2(Actor *, Actor *);
extern void BSReadWriteLock_LockForRead(BSReadWriteLock *);
extern void BSReadWriteLock_UnlockRead(BSReadWriteLock *);
struct ReadLock {
  BSReadWriteLock *lock;
  ReadLock(BSReadWriteLock &l) : lock(&l) { BSReadWriteLock_LockForRead(lock); }
  ~ReadLock() {
    if (lock)
      BSReadWriteLock_UnlockRead(lock);
  }
};
template <class T> class NiPointer {
public:
  T *m_pObject;
  explicit NiPointer(const ActorHandle &handle) throw();
  ~NiPointer() throw() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  NiPointer &operator=(T *obj) throw() {
    if (m_pObject != obj) {
      T *old = m_pObject;
      if (obj)
        obj->IncRefCount();
      m_pObject = obj;
      if (old)
        old->DecRefCount();
    }
    return *this;
  }
};
struct HandleEntry {
  unsigned iHandleEntryBits;
  BSHandleRefObject *pObject;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  typedef BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> HandleType;
  static bool GetSmartPointer(const HandleType &aHandle,
                              NiPointer<T> &spSmartPointerOut) throw();
};

template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    const HandleType &aHandle, NiPointer<T> &spSmartPointerOut) throw() {
  const unsigned iBits = aHandle.iBits;
  if (iBits) {
    const unsigned iIndex = iBits & 0x1fffff;
    const unsigned iAge = iBits & 0x3e00000;
    HandleEntry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) ||
        (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        ((unsigned)spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex)
      spSmartPointerOut = 0;
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}

template <class T>
inline NiPointer<T>::NiPointer(const ActorHandle &handle) throw()
    : m_pObject(0) {
  BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(handle,
                                                                     *this);
}
struct ActorArray : BSScrapArrayAllocator, BSTArrayBase {
  struct Functor {
    const void *vtable;
    BSScrapArrayAllocator *allocator;
  };
  ActorArray() {
    Functor f = {BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable, this};
    InitialReserve(reinterpret_cast<const IAllocatorFunctor &>(f), 8,
                   sizeof(Actor *));
  }
  ~ActorArray() {
    if (data) {
      Deallocate();
      size = 0;
    }
  }
  void AddUnique(Actor *actor) {
    unsigned found = ~0u;
    unsigned count = size;
    for (unsigned i = 0; i < count && found == ~0u; ++i)
      if (static_cast<Actor **>(data)[(size_t)i] == actor)
        found = i;
    if (found == ~0u) {
      unsigned cap = capacity;
      Functor f = {BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable, this};
      unsigned i = AddUninitialized(reinterpret_cast<IAllocatorFunctor &>(f),
                                    cap, sizeof(Actor *));
      f.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
      if (i != ~0u)
        new (static_cast<Actor **>(data) + i) Actor *(actor);
    }
  }
};
namespace BSScript {
class IVirtualMachine;
class TypeInfo {
public:
  union {
    void *complex;
    unsigned raw;
  } type;
  TypeInfo() { type.complex = 0; }
};
class Variable {
public:
  TypeInfo type;
  unsigned __int64 value;
  Variable() {
    type.type.raw = 0;
    value = 0;
  }
  explicit Variable(TypeInfo t) : type(t), value(0) {}
  ~Variable() { Cleanup(); }
  Variable &operator=(Variable &&rhs) {
    TypeInfo old = type;
    type = rhs.type;
    rhs.type = old;
    unsigned __int64 v = value;
    value = rhs.value;
    rhs.value = v;
    return *this;
  }
  void Cleanup();
};
template <class T> class ArrayWrapper {
public:
  Variable kArrayVar;
  static TypeInfo QTypeInfo(IVirtualMachine &);
  explicit ArrayWrapper(IVirtualMachine &vm) {
    kArrayVar = Variable(QTypeInfo(vm));
  }
};
} // namespace BSScript
extern void BSScript_ArrayWrapper_Actor_ReplaceArray_BSScrapArrayAllocator(BSScript::ArrayWrapper<Actor *> *, const ActorArray &,
                          BSScript::IVirtualMachine &);
namespace GameScript {
// src: PC_PDB_2019 0x1413c1260
BSScript::ArrayWrapper<Actor *>
st_Game_GetPlayerFollowers(BSScript::IVirtualMachine *apVM, unsigned auiStackID,
                           void *) throw() {
  BSScript::ArrayWrapper<Actor *> result(*apVM);
  ActorArray temparray;
  ReadLock lock(pPlayer_2->GetExtraList()->lock);
  ExtraFollower *followers = ExtraDataList_GetFollowerExtra(pPlayer_2->GetExtraList());
  if (followers) {
    ExtraFollower::Iterator it(followers->beginPtr());
    const ExtraFollower::Iterator last(followers->endPtr());
    for (; it != last; ++it) {
      const Follower &f = *it;
      NiPointer<Actor> spactor(f.handle);
      if (spactor.m_pObject && Actor_IsFollowing_2(spactor.m_pObject, pPlayer_2))
        temparray.AddUnique(spactor.m_pObject);
    }
  }
  BSScript_ArrayWrapper_Actor_ReplaceArray_BSScrapArrayAllocator(&result, temparray, *apVM);
  return result;
}
} // namespace GameScript
