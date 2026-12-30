#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "BSFixedString.h"
#include "BSIntrusiveRefCounted.h"
#include "BSScrapArray.h"
#include "BSTSmartPointer_BipedAnim_BSTSmartPointerIntrusiveRefCount.h"
#include "MemoryManager.h"
#include "TESObjectREFR.h"
#include <new>
#include "shared/BSTObjectArenaScrapAllocBase.h"
#include "types/BSTObjectArenaScrapAlloc.h"
template <class T> class NiPointer {
public:
  NiPointer(T *apObject = 0) : m_pObject(apObject) {
    if (m_pObject)
      m_pObject->IncRefCount();
  }
  ~NiPointer() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  NiPointer &operator=(T *apObject) {
    if (m_pObject != apObject) {
      T *pOld = m_pObject;
      if (apObject)
        apObject->IncRefCount();
      m_pObject = apObject;
      if (pOld)
        pOld->DecRefCount();
    }
    return *this;
  }
  operator T *() const { return m_pObject; }
  T *operator->() const { return m_pObject; }
  T *m_pObject;
};

class NiNode;
class NiLight;
class NiAVObject : public NiRefObject {
public:
  virtual void ObjectSlot02();
  virtual void ObjectSlot03();
  virtual NiNode *IsNode();
  virtual void ObjectSlot05();
  virtual void ObjectSlot06();
  virtual void ObjectSlot07();
  virtual void ObjectSlot08();
  virtual void ObjectSlot09();
  virtual void ObjectSlot10();
  virtual void ObjectSlot11();
  virtual void ObjectSlot12();
  virtual void ObjectSlot13();
  virtual void ObjectSlot14();
  virtual void ObjectSlot15();
  virtual void ObjectSlot16();
  virtual void ObjectSlot17();
  virtual void ObjectSlot18();
  virtual void ObjectSlot19();
  virtual NiLight *IsLight();
  virtual void ObjectSlot21();
  virtual void ObjectSlot22();
  virtual void ObjectSlot23();
  virtual void ObjectSlot24();
  virtual void ObjectSlot25();
  virtual void ObjectSlot26();
  virtual void ObjectSlot27();
  virtual void ObjectSlot28();
  virtual void ObjectSlot29();
  virtual void ObjectSlot30();
  virtual void ObjectSlot31();
  virtual void ObjectSlot32();
  virtual void ObjectSlot33();
  virtual void ObjectSlot34();
  virtual void ObjectSlot35();
  virtual void ObjectSlot36();
  virtual void ObjectSlot37();
  virtual void ObjectSlot38();
  virtual void ObjectSlot39();
  virtual void ObjectSlot40();
  virtual void ObjectSlot41();
  virtual void ObjectSlot42();
  virtual void ObjectSlot43();
  virtual void ObjectSlot44();
  virtual void SetAppCulled(bool);
  BSFixedString m_name;
  char controllerState[0x28 - 0x18];
  NiNode *m_parent;
};
class NiNode : public NiAVObject {
public:
  char transformsAndProperties[0x128 - 0x30];
  NiAVObject **children;
  unsigned short capacity, freeIndex;
};
class BipedAnim : public BSIntrusiveRefCounted {
public:
  ~BipedAnim();
  static void operator delete(void *p) {
    MemoryManager::Instance().Deallocate(p, false);
  }
};
typedef BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount>
    BipedPointer;
extern const void *BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern const void *BSTArrayBase_IAllocatorFunctor_vftable[];
struct ScrapFunctor {
  const void **table;
  BSScrapArrayAllocator *allocator;
};
struct BipedList : BSScrapArrayAllocator, BSTArrayBase {
  explicit BipedList(unsigned reserve) {
    ScrapFunctor allocator = {BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable, this};
    InitialReserve(reinterpret_cast<const IAllocatorFunctor &>(allocator),
                   reserve, sizeof(BipedPointer));
  }
  ~BipedList() {
    if (data) {
      BipedPointer *item = static_cast<BipedPointer *>(data);
      if (size) {
        size_t n = size;
        do {
          BipedAnim *biped = item->pPtr;
          if (biped && !_InterlockedDecrement(
                           reinterpret_cast<long *>(&biped->uiRefCount)))
            delete biped;
          ++item;
        } while (--n);
      }
      Deallocate();
      size = 0;
    }
  }
  void ConstructAt(unsigned index, const BipedPointer &biped) {
    if (index != ~0u) {
      BipedPointer *ptr = static_cast<BipedPointer *>(data) + index;
      if (ptr) {
        new (ptr) BipedPointer(biped);
        if (biped.pPtr)
          _InterlockedIncrement(
              reinterpret_cast<long *>(&biped.pPtr->uiRefCount));
      }
    }
  }
  void Add(const BipedPointer &biped) {
    ScrapFunctor allocator = {BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable, this};
    unsigned index =
        AddUninitialized(reinterpret_cast<IAllocatorFunctor &>(allocator),
                         capacity, sizeof(BipedPointer));
    ConstructAt(index, biped);
  }
  void AddUnique(const BipedPointer &biped) {
    if (Find(biped) != -1)
      return;
    ScrapFunctor allocator = {BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable, this};
    unsigned index =
        AddUninitialized(reinterpret_cast<IAllocatorFunctor &>(allocator),
                         capacity, sizeof(BipedPointer));
    // The unique append restores the base functor before constructing the slot.
    allocator.table = BSTArrayBase_IAllocatorFunctor_vftable;
    ConstructAt(index, biped);
  }
  int Find(const BipedPointer &biped) {
    int found = -1;
    unsigned i = 0;
    if (size) {
      BipedPointer *item = static_cast<BipedPointer *>(data);
      do {
        if (found != -1)
          break;
        if (item->pPtr == biped.pPtr)
          found = i;
        ++item;
      } while (++i < size);
    }
    return found;
  }
  struct IteratorBase {
    ~IteratorBase() {}
  };
  class iterator : public IteratorBase {
  public:
    iterator(BipedPointer *apItem) : pItem(apItem) {}
    BipedPointer &operator*() const { return *pItem; }
    iterator &operator++() {
      ++pItem;
      return *this;
    }
    bool operator!=(const iterator &arRhs) const {
      return pItem != arRhs.pItem;
    }
    BipedPointer *pItem;
  };
  iterator begin() {
    BipedPointer *pItem = static_cast<BipedPointer *>(data);
    if (!size)
      pItem = 0;
    return iterator(pItem);
  }
  iterator end() {
    BipedPointer *pItem = 0;
    if (size)
      pItem = static_cast<BipedPointer *>(data) + size;
    return iterator(pItem);
  }
};
struct SkeletonRoots : BSScrapArrayAllocator, BSTArrayBase {
  ~SkeletonRoots() {
    if (data) {
      Deallocate();
      size = 0;
    }
  }
  NiAVObject *&operator[](unsigned index) {
    return static_cast<NiAVObject **>(QBuffer())[index];
  }
};
// The primary table returns a reference to the selected biped. The secondary
// table fills the roots array.
struct BipedMethods {
  void *preceding[161];
  const BipedPointer &(*GetBiped)(TESObjectREFR *, bool);
};
struct SkeletonMethods {
  void *preceding[6];
  void (*GetSkeletonRoots)(IAnimationGraphManagerHolder *, SkeletonRoots &);
};
inline const BipedPointer &GetBiped(TESObjectREFR &ref, bool firstPerson) {
  return (*reinterpret_cast<const BipedMethods *const *>(&ref))
      ->GetBiped(&ref, firstPerson);
}
inline void GetSkeletonRoots(IAnimationGraphManagerHolder &holder,
                             SkeletonRoots &roots) {
  (*reinterpret_cast<const SkeletonMethods *const *>(&holder))
      ->GetSkeletonRoots(&holder, roots);
}

template <class T, class Alloc, unsigned N>
class BSTObjectArena : private Alloc {
public:
  struct Page {
    T entries[N];
    Page *next;
  };
  Page *head;
  Page **next;
  Page *tail;
  Page *freePages;
  T *endPos;
  T *beginPos;
  unsigned size;
  BSTObjectArena()
      : head(0), next(&head), tail(0), freePages(0), endPos(0), beginPos(0),
        size(0) {}
  ~BSTObjectArena();
  struct Iterator {
    T *value;
    Page *page;
    Iterator(T *value, Page *page) : value(value), page(page) {}
    Iterator(const Iterator &other) : value(other.value), page(other.page) {}
    void advance() {
      ++value;
      if (value >= page->entries + N) {
        page = page->next;
        if (page)
          value = page->entries;
      }
    }
  };
  Iterator end() const {
    T *current = endPos;
    if (tail && current >= tail->entries + N && tail->next)
      current = tail->next->entries;
    return Iterator(current, 0);
  }
  Iterator begin() const {
    return beginPos == endPos ? end() : Iterator(head ? beginPos : 0, head);
  }
  bool empty() const { return size == 0; }
  bool IsInArray(const T &item) const {
    Iterator it = begin();
    Iterator last = end();
    for (; it.value != last.value; it.advance()) {
      if (it.value->m_pObject == item.m_pObject)
        return true;
    }
    return false;
  }
};

typedef BSTObjectArena<NiPointer<NiAVObject>, BSTObjectArenaScrapAlloc, 32>
    BoneArena;
struct BoneCollector {
  BoneArena &bones;
};
extern void BipedAnim_ForEachBipedObject_lambda_5e79b155(BipedAnim *, const BoneCollector &);
class BSFlattenedBoneRef {
public:
  NiPointer<NiAVObject> spObject;
  int iIndex;
  BSFlattenedBoneRef() : iIndex(-1) {}
};
class BSFlattenedBoneTree {
public:
  static bool GetBoneByName(NiAVObject *, const BSFixedString &,
                            BSFlattenedBoneRef &);
};
extern const char str_empty[];
inline const BSFixedString &BSShaderDataEmptyPath() {
  static BSFixedString empty(str_empty);
  return empty;
}
namespace AnimationUtils {
// src: SYMBOL_MAP 0x140412770
bool CullBoneHelper(TESObjectREFR &arRefrToCullFor, const BSFixedString &arBoneName,
                    bool abCull, BSFixedString &arParentBoneName) {
  bool culled = false;
  BipedList bipedAnimA(2);
  bipedAnimA.Add(GetBiped(arRefrToCullFor, false));
  const BipedPointer &firstPerson = GetBiped(arRefrToCullFor, true);
  bipedAnimA.AddUnique(firstPerson);
  BoneArena parentBoneA;
  for (const auto &biped : bipedAnimA) {
    if (biped.pPtr) {
      BoneCollector collect = {parentBoneA};
      BipedAnim_ForEachBipedObject_lambda_5e79b155(biped.pPtr, collect);
    }
  }
  arParentBoneName = BSShaderDataEmptyPath();
  SkeletonRoots refr3DA;
  GetSkeletonRoots(arRefrToCullFor, refr3DA);
  for (unsigned i = 0; i < refr3DA.size; ++i) {
    BSFlattenedBoneRef boneRef;
    if (BSFlattenedBoneTree::GetBoneByName(refr3DA[i], arBoneName, boneRef) &&
        boneRef.iIndex < 0) {
      NiAVObject *object = boneRef.spObject;
      NiPointer<NiAVObject> parent(object->m_parent);
      bool found = false;
      while (parent && !found) {
        found |= parentBoneA.IsInArray(parent);
        if (found)
          arParentBoneName = parent->m_name;
        parent = parent->m_parent;
      }
      object->SetAppCulled(abCull);
      culled = true;
      if (object->IsNode()) {
        NiNode *node = object->IsNode();
        if (node->freeIndex > 0) {
          NiAVObject *child = node->children[0];
          if (child && child->IsLight())
            child->SetAppCulled(abCull);
        }
      }
    }
  }
  return culled;
}
} // namespace AnimationUtils
