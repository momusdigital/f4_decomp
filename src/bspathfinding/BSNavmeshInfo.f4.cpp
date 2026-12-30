// Functions of bspathfinding/BSNavmeshInfo in the original source (src: PDB 1.10.155).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "NiPoint3.h"
#include <new>
#include <intrin.h>
#include "types/BSNavmeshBounds.h"

// @f4 0x14250e890  bspathfinding/BSNavmeshInfo.cpp:200
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSNavmeshInfo_Write {
// src: PC_PDB_2019 0x14250e890
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

class BSPathingStreamWrite {
public:
  virtual void v0();
  virtual void WriteFloat(float afValue);
  virtual void v2();
  virtual void v3();
  virtual void Write(uint32_t auiValue);
  virtual void v5();
  virtual void v6();
  virtual void v7();
  virtual void v8();
  virtual void v9();
  virtual void WriteBool(bool abValue);
  virtual void WriteNavmeshID(uint32_t auiID);
};

class BSIntrusiveRefCountedObject {
public:
  virtual void DeleteThis(int aiFlags);
  void IncRefCount() { _InterlockedIncrement(&iRefCount); }
  void DecRefCount() {
    if (_InterlockedDecrement(&iRefCount) == 0)
      DeleteThis(1);
  }
  volatile long iRefCount;  // 0x08
};

class BSPathingDoor : public BSIntrusiveRefCountedObject {
public:
  virtual uint32_t QType() const;
  virtual void GetNumericID();
  virtual void Write(BSPathingStreamWrite& arStream) const;
};

class BSPathingCell : public BSIntrusiveRefCountedObject {
public:
  virtual uint32_t QType() const;
  virtual void Write(BSPathingStreamWrite& arStream) const;
};

template <class T>
class BSTSmartPointer {
public:
  BSTSmartPointer() : pPtr(0) {}
  ~BSTSmartPointer() {
    if (pPtr)
      pPtr->DecRefCount();
  }
  // Q14: compare the incoming pointer first, then read both: orders the source load ahead of the target's buffer
  BSTSmartPointer& operator=(const BSTSmartPointer& aOther) {
    if (aOther.pPtr != pPtr) {
      T* pNew = aOther.pPtr;
      T* pOld = pPtr;
      if (pNew)
        pNew->IncRefCount();
      pPtr = pNew;
      if (pOld)
        pOld->DecRefCount();
    }
    return *this;
  }
  T* operator->() const { return pPtr; }
  operator bool() const { return pPtr != 0; }

  T* pPtr;
};

template <class TElement, class TAllocator> class BSTArray;

template <class TElement>
class BSTArray<TElement, BSScrapArrayAllocator> : public BSScrapArrayAllocator, public BSTArrayBase {
public:
  BSTArray() {}
  BSTArray(uint32_t auiSize, uint32_t auiReserve) {
    // Q14: count cleared and the functor named here, as the original's stores show
    size = 0;
    uint32_t uiReserve = auiReserve > auiSize ? auiReserve : auiSize;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    if (BSTArrayBase::InitialReserve(functor, uiReserve, sizeof(TElement)) && auiSize) {
      TElement* pItem = static_cast<TElement*>(QBuffer());
      for (uint32_t i = 0; i < auiSize; ++i) {
        new (pItem) TElement();
        ++pItem;
      }
      size = auiSize;
    }
  }
  ~BSTArray() { Clear(true); }

  void DestructItems(uint32_t auiStartIndex, uint32_t auiCount) {
    TElement* pItems = static_cast<TElement*>(QBuffer()) + auiStartIndex;
    for (uint32_t i = 0; i < auiCount; ++i)
      pItems[i].~TElement();
  }

  void Clear(bool abFreeMemory) {
    if (QBuffer()) {
      DestructItems(0, size);
      if (abFreeMemory)
        Deallocate();
      size = 0;
    }
  }

  void InitialReserve(uint32_t auiCount) {
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase::InitialReserve(functor, auiCount, sizeof(TElement));
  }

  uint32_t AddUninitialized() {
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    return BSTArrayBase::AddUninitialized(functor, QAllocSize(), sizeof(TElement));
  }

  uint32_t Add(const TElement& arItem) {
    uint32_t uiIndex = AddUninitialized();
    if (uiIndex != (uint32_t)-1)
      new (static_cast<TElement*>(QBuffer()) + uiIndex) TElement(arItem);
    return uiIndex;
  }

  uint32_t GetSize() const { return size; }
  TElement& operator[](uint32_t auiIndex) { return static_cast<TElement*>(QBuffer())[auiIndex]; }
};

template <class TElement>
class BSScrapArray : public BSTArray<TElement, BSScrapArrayAllocator> {
public:
  BSScrapArray() {}
  explicit BSScrapArray(uint32_t auiReserveSize) { this->InitialReserve(auiReserveSize); }
  BSScrapArray(uint32_t auiSize, uint32_t auiReserve) : BSTArray<TElement, BSScrapArrayAllocator>(auiSize, auiReserve) {}
};

class BSNavmeshBounds {
public:
  BSNavmeshBounds();
  ~BSNavmeshBounds();
  void Write(BSPathingStreamWrite& arStream);

  float fMin[3];
  float fMax[3];
  float fA[3];
  float fB[3];
};

class BSCompressedNavmeshBounds {
public:
  void ToBSNavmeshBounds(BSNavmeshBounds& arBounds);
};

template <class T>
class BSTHeapArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

class BSNavmesh;

class BSNavmeshInfo {
public:
  void Write(BSPathingStreamWrite& arStream);
  unsigned short QAdjacentMeshCount() const { return usAdjacentMeshCount + static_cast<unsigned short>(AdjacentDynamicMeshesA.size); }

  uint32_t NavMeshID;                                  // 0x00
  NiPoint3 ApproxLocation;                             // 0x04
  BSTSmartPointer<BSPathingDoor>* pConnectedDoorsA;    // 0x10
  uint32_t* pAdjacentMeshesA;                          // 0x18
  BSTHeapArray<uint32_t> AdjacentDynamicMeshesA;       // 0x20
  uint16_t usConnectedDoorCount;                       // 0x38
  uint16_t usAdjacentMeshCount;                        // 0x3A
  float fPreferredPercent;                             // 0x3C
  BSNavmesh* pNavMesh;                                 // 0x40
  BSCompressedNavmeshBounds* pBounds;                  // 0x48
  BSTSmartPointer<BSPathingCell> spCell;               // 0x50
  uint16_t usPreferredStartIndex;                      // 0x58
  uint8_t uiFlags;                                     // 0x5A
};

void BSNavmeshInfo::Write(BSPathingStreamWrite& arStream) {
  arStream.WriteNavmeshID(NavMeshID);
  arStream.Write(uiFlags);
  arStream.WriteFloat(ApproxLocation.x);
  arStream.WriteFloat(ApproxLocation.y);
  arStream.WriteFloat(ApproxLocation.z);
  arStream.WriteFloat(fPreferredPercent);

  BSScrapArray<uint32_t> towrite(QAdjacentMeshCount());
  for (uint32_t i = 0; i < usPreferredStartIndex; ++i)
    towrite.Add(pAdjacentMeshesA[i]);

  {
    uint32_t uiCount = towrite.GetSize();
    arStream.Write(uiCount);
    for (uint32_t i = 0; i < uiCount; ++i)
      arStream.WriteNavmeshID(towrite[i]);
  }
  towrite.Clear(false);

  for (uint32_t i = usPreferredStartIndex; i < QAdjacentMeshCount(); ++i)
    towrite.Add(pAdjacentMeshesA[i]);

  {
    uint32_t uiCount = towrite.GetSize();
    arStream.Write(uiCount);
    for (uint32_t i = 0; i < uiCount; ++i)
      arStream.WriteNavmeshID(towrite[i]);
  }

  BSScrapArray<BSTSmartPointer<BSPathingDoor> > connectedDoorsA(usConnectedDoorCount, usConnectedDoorCount);
  for (uint16_t i = 0; i < usConnectedDoorCount; ++i)
    connectedDoorsA[i] = pConnectedDoorsA[i];

  uint32_t uiDoorCount = connectedDoorsA.GetSize();
  arStream.Write(uiDoorCount);
  for (uint32_t i = 0; i < uiDoorCount; ++i) {
    BSTSmartPointer<BSPathingDoor>& spDoor = static_cast<BSTSmartPointer<BSPathingDoor>*>(connectedDoorsA.data)[i];
    if (spDoor) {
      // Q14: the type is read into a local before the stream call
      uint32_t uiType = spDoor->QType();
      arStream.Write(uiType);
      spDoor->Write(arStream);
    } else {
      arStream.Write(0);
    }
  }

  bool bHasBounds = pBounds != 0;
  arStream.WriteBool(bHasBounds);
  if (bHasBounds) {
    BSNavmeshBounds bounds;
    pBounds->ToBSNavmeshBounds(bounds);
    bounds.Write(arStream);
  }

  if (spCell) {
    uint32_t uiType = spCell->QType();
    arStream.Write(uiType);
    spCell->Write(arStream);
  } else {
    arStream.Write(0);
  }
}

}   // namespace ns_BSNavmeshInfo_Write
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x14250ee60  bspathfinding/BSNavmeshInfo.cpp:75
namespace ns_BSNavmeshInfo_SetBounds {
extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

class MemoryManager
{
public:
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
    void Deallocate(void* ptr, bool aligned);
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

protected:
    static void UpdateInitState(char* storage, unsigned int* state);
};


class BSCompressedNavmeshBounds
{
public:
    BSCompressedNavmeshBounds();
    ~BSCompressedNavmeshBounds();
    void FromBSNavmeshBounds(const BSNavmeshBounds& bounds);

    uint64_t data[6];
};

class BSNavmeshInfo
{
public:
    void SetBounds(BSNavmeshBounds* bounds);

private:
    uint64_t field00, field08, field10, field18, field20, field28, field30, field38, field40;
    BSCompressedNavmeshBounds* compressedBounds; // +0x48
    uint64_t spCell_pPtr;
    uint16_t usPreferredStartIndex;
    uint8_t flags; // +0x5a
};

// src: PC_PDB_2019 0x14250ee60
void BSNavmeshInfo::SetBounds(BSNavmeshBounds* apBounds)
{
    BSCompressedNavmeshBounds* oldBounds = compressedBounds;
    BSNavmeshBounds* newBounds = apBounds;
    if (oldBounds)
    {
        oldBounds->~BSCompressedNavmeshBounds();
        MemoryManager::GetSingleton().Deallocate(oldBounds, false);
    }
    if (newBounds)
    {
        void* mem = MemoryManager::GetSingleton().Allocate(0x30, 0, false);
        BSCompressedNavmeshBounds* p = new (mem) BSCompressedNavmeshBounds;
        compressedBounds = p;
        p->FromBSNavmeshBounds(*newBounds);
        flags |= 0x20;
    }
    else
    {
        compressedBounds = 0;
        flags &= ~0x20;
    }
}
}   // namespace ns_BSNavmeshInfo_SetBounds
