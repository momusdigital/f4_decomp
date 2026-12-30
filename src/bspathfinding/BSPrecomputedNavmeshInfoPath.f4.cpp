// Functions of bspathfinding/BSPrecomputedNavmeshInfoPath in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include <new>
#include <intrin.h>
#include "types/BSNavmeshInfo.h"

// @f4 0x1425158c0  bspathfinding/BSPrecomputedNavmeshInfoPath.cpp:321
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSPrecomputedNavmeshInfoPathUtils_ReversePath {
// src: PC_PDB_2019 (declaration, layout of BSScrapNavmeshInfoPath, local names)
#define BSTARRAY_SPECIAL_MEMBERS

class BSNavmeshInfo;
template <class T> class BSTSmartPointer;

class BSPathingDoor {
public:
    virtual ~BSPathingDoor();
    virtual void GetType();
    virtual void GetNumericID();
    virtual void Write();
    virtual void Read();
    virtual void FixupNumericID();
    virtual void IsOpen();
    virtual void IsClosed();
    virtual void IsOpening();
    virtual void IsClosing();
    virtual void GetThisSideDoorLoc();
    virtual void GetOtherSideDoorLoc();
    virtual void GetThisSideHeading();
    virtual void GetOtherSideHeading();
    virtual void GetApproachDistance();
    virtual void GetAdditionalPathingCost();
    virtual void GetOtherDoor(BSTSmartPointer<BSPathingDoor>& arOtherDoor) const;

    void IncRef() { _InterlockedIncrement(&iRefCount); }
    uint32_t DecRef() { return _InterlockedDecrement(&iRefCount); }

    volatile long iRefCount;
};

template <class T>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(T* apPtr) : pPtr(apPtr)
    {
        if (pPtr)
            pPtr->IncRef();
    }
    BSTSmartPointer(const BSTSmartPointer& arPtr) : pPtr(arPtr.pPtr)
    {
        if (arPtr.pPtr)
            arPtr.pPtr->IncRef();
    }
    ~BSTSmartPointer()
    {
        T* p = pPtr;
        if (p)
            Release(p);
    }
    static __forceinline void Release(T* apPtr)
    {
        if (apPtr->DecRef() == 0)
            delete apPtr;
    }
    operator T*() const { return pPtr; }
    T* operator->() const { return pPtr; }

    T* pPtr;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* QData() const { return (T*)this->data; }
    uint32_t QCapacity() const { return this->capacity; }
    const T& operator[](uint32_t auiIndex) const { return QData()[auiIndex]; }

    void SetAllocSize(uint32_t auiCount)
    {
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        BSTArrayBase::SetAllocSize(functor, QCapacity(), auiCount, sizeof(T));
    }
    uint32_t AddUninitialized()
    {
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        return BSTArrayBase::AddUninitialized(functor, QCapacity(), sizeof(T));
    }
    void push_back(const T& arItem)
    {
        uint32_t uiIndex = AddUninitialized();
        if (uiIndex != (uint32_t)-1) {
            T* pItem = &QData()[uiIndex];
            new (pItem) T(arItem);
        }
    }
    __forceinline void clear()
    {
        if (QData()) {
            T* pItems = QData();
            uint32_t uiCount = size;
            for (uint32_t i = 0; i < uiCount; ++i)
                pItems[i].~T();
            size = 0;
        }
    }
};

template <class Allocator>
struct BSNavmeshInfoPathBase {
    BSTArray<const BSNavmeshInfo*, Allocator> kInfos;
    BSTArray<BSTSmartPointer<BSPathingDoor>, Allocator> kDoors;

    __forceinline void Clear()
    {
        if (kInfos.QData())
            kInfos.size = 0;
        kDoors.clear();
    }
};

struct BSScrapNavmeshInfoPath : BSNavmeshInfoPathBase<BSScrapArrayAllocator> {
};

namespace BSPrecomputedNavmeshInfoPathUtils {

bool ReversePath(const BSScrapNavmeshInfoPath& arPath, BSScrapNavmeshInfoPath& arOutReversePath)
{
    bool bresult = true;
    arOutReversePath.Clear();
    arOutReversePath.kInfos.SetAllocSize(arPath.kInfos.size);
    for (uint32_t i = arPath.kInfos.size - 1; i != (uint32_t)-1; --i)
        arOutReversePath.kInfos.push_back(arPath.kInfos[i]);
    arOutReversePath.kDoors.SetAllocSize(arPath.kDoors.size);
    for (uint32_t i = arPath.kDoors.size - 1; i != (uint32_t)-1 && bresult; --i) {
        BSTSmartPointer<BSPathingDoor> spdoor(arPath.kDoors[i]);
        BSTSmartPointer<BSPathingDoor> spotherDoor;
        if (spdoor) {
            spdoor->GetOtherDoor(spotherDoor);
            bresult = spotherDoor != 0;
        }
        arOutReversePath.kDoors.push_back(spotherDoor);
    }
    return bresult;
}

}
}   // namespace ns_BSPrecomputedNavmeshInfoPathUtils_ReversePath
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x142515b20  bspathfinding/BSPrecomputedNavmeshInfoPath.cpp:360
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSPrecomputedNavmeshInfoPathUtils_MergePaths {
#define BSTARRAY_SPECIAL_MEMBERS

class BSPathingDoor {
public:
  virtual ~BSPathingDoor();
  long refs;
};
template <class T> struct BSTSmartPointer {
  T *ptr;
  BSTSmartPointer(const BSTSmartPointer &other) : ptr(other.ptr) {
    if (other.ptr)
      _InterlockedIncrement(&other.ptr->refs);
  }
  ~BSTSmartPointer() throw() {
    T *door = ptr;
    if (door && !_InterlockedDecrement(&door->refs))
      delete door;
  }
};
template <class T, class A> class BSTArray : public A, public BSTArrayBase {
public:
  T *Data() const { return static_cast<T *>(this->data); }
  const T &operator[](unsigned i) const { return Data()[i]; }
  inline unsigned Grow() {
    unsigned cap = this->capacity;
    BSTArrayAllocatorFunctor<A> f(this);
    return AddUninitialized(f, cap, sizeof(T));
  }
  inline void Add(const T &value) {
    unsigned i = Grow();
    if (i != ~0u)
      new (Data() + i) T(value);
  }
  inline ~BSTArray() throw() {
    T *p = Data();
    if (p) {
      for (unsigned i = 0, n = size; i < n; ++i, ++p)
        p->~T();
      this->Deallocate();
      size = 0;
    }
  }
};
struct BSScrapNavmeshInfoPath {
  BSTArray<const BSNavmeshInfo *, BSScrapArrayAllocator> NavmeshInfoArray;
  BSTArray<BSTSmartPointer<BSPathingDoor>, BSScrapArrayAllocator> DoorArray;
  BSScrapNavmeshInfoPath();
};

namespace BSPrecomputedNavmeshInfoPathUtils {
bool ReversePath(const BSScrapNavmeshInfoPath &, BSScrapNavmeshInfoPath &);
// src: PC_PDB_2019 0x142515b20
bool MergePaths(const BSScrapNavmeshInfoPath &arPathFromStart,
                const BSScrapNavmeshInfoPath &arPathFromGoal,
                BSScrapNavmeshInfoPath &arOutPath) {
  BSScrapNavmeshInfoPath pathToGoal;
  bool success = ReversePath(arPathFromGoal, pathToGoal);
  if (success) {
    unsigned startEnd = arPathFromStart.NavmeshInfoArray.size;
    unsigned goalBegin = 0, goalEnd = pathToGoal.NavmeshInfoArray.size;
    const auto &goalMeshes = pathToGoal.NavmeshInfoArray;
    const auto &startMeshes = arPathFromStart.NavmeshInfoArray;
    while (goalBegin < goalEnd && startEnd &&
           goalMeshes[goalBegin] == startMeshes[startEnd - 1]) {
      ++goalBegin;
      --startEnd;
    }
    --goalBegin;
    for (unsigned i = 0; i < startEnd; ++i) {
      arOutPath.NavmeshInfoArray.Add(startMeshes[i]);
      arOutPath.DoorArray.Add(arPathFromStart.DoorArray[i]);
    }
    for (unsigned i = goalBegin; i < goalEnd - 1; ++i) {
      arOutPath.NavmeshInfoArray.Add(goalMeshes[i]);
      arOutPath.DoorArray.Add(pathToGoal.DoorArray[i]);
    }
    arOutPath.NavmeshInfoArray.Add(goalMeshes[goalEnd - 1]);
  }
  return success;
}
} // namespace BSPrecomputedNavmeshInfoPathUtils
}   // namespace ns_BSPrecomputedNavmeshInfoPathUtils_MergePaths
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
