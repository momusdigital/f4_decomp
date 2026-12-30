// src: PC_PDB_2019 0x14250e3a0
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include <new>
#include <string.h>
#include <intrin.h>
#include "BSTArray_inst.h"
#include "types/BSPathingCell.h"
#include "types/BSNavmesh.h"

// src: PC_PDB_2019 0x140042ee0 (operator new[])
inline void* __cdecl operator new[](unsigned __int64 aSize)
{
  return MemoryManager::Instance().Allocate(aSize, 0, false);
}

class BSPathingStreamRead {
public:
  virtual void v0();
  virtual void ReadFloat(float& arValue);
  virtual void v2();
  virtual void v3();
  virtual void ReadUInt32(uint32_t& arValue);
  virtual void v5();
  virtual void v6();
  virtual void v7();
  virtual void v8();
  virtual void v9();
  virtual void ReadBool(bool& arValue);
  virtual void v11();
  virtual void ReadNavmeshID(uint32_t& arID);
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
};


template <class T> struct BSTSmartPointerIntrusiveRefCount;

template <class T, template <class> class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
  BSTSmartPointer() : pPtr(0) {}
  ~BSTSmartPointer() {
    if (pPtr)
      pPtr->DecRefCount();
  }
  // Q14: compare the incoming pointer first, then read both (same form as the matched Write)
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

  T* pPtr;
};


template <class TElement>
class BSTArray<TElement, BSScrapArrayAllocator> : public BSScrapArrayAllocator, public BSTArrayBase {
public:
  BSTArray() {}
  ~BSTArray() { Clear(true); }

  void ConstructItems(uint32_t auiStartIndex, uint32_t auiCount) {
    TElement* pItem = static_cast<TElement*>(QBuffer()) + auiStartIndex;
    for (uint32_t i = 0; i < auiCount; ++i) {
      new (pItem) TElement;
      ++pItem;
    }
  }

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

  bool SetSize(uint32_t auiNewSize) {
    if (auiNewSize == 0) {
      Clear(false);
    } else if (auiNewSize != size) {
      if (auiNewSize > QAllocSize()) {
        bool bResult = QAllocSize() == 0 ? Allocate(auiNewSize, sizeof(TElement))
                                         : Reallocate(auiNewSize, size, 0, 0, sizeof(TElement));
        if (!bResult)
          return false;
        ConstructItems(size, auiNewSize - size);
      } else if (auiNewSize < size) {
        DestructItems(auiNewSize, size - auiNewSize);
      } else {
        ConstructItems(size, auiNewSize - size);
      }
    }
    size = auiNewSize;
    return true;
  }

  uint32_t GetSize() const { return size; }
  TElement& operator[](uint32_t auiIndex) { return static_cast<TElement*>(QBuffer())[auiIndex]; }
};

template <class TElement>
class BSScrapArray : public BSTArray<TElement, BSScrapArrayAllocator> {
public:
  BSScrapArray() {}
};

// the door array's SetSize is the game's out-of-line copy
template <>
bool BSTArray<BSTSmartPointer<BSPathingDoor>, BSScrapArrayAllocator>::SetSize(uint32_t auiNewSize);

extern "C" bool BSTPathingFactoryManager_Read_BSPathingDoor(BSPathingStreamRead& arStream, BSTSmartPointer<BSPathingDoor>& arDoor);
extern "C" bool BSTPathingFactoryManager_Read_BSPathingCell(BSPathingStreamRead& arStream, BSTSmartPointer<BSPathingCell>& arCell);

class BSNavmeshBounds {
public:
  BSNavmeshBounds();
  ~BSNavmeshBounds();
  void Read(BSPathingStreamRead& arStream);

  NiPoint3 Min;
  NiPoint3 Max;
  NiPoint3 A;
  NiPoint3 B;
};

class BSCompressedNavmeshBounds {
public:
  BSCompressedNavmeshBounds();
  void FromBSNavmeshBounds(const BSNavmeshBounds& arBounds);
  static void* operator new(size_t auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0, false); }

  uint64_t unk00;
  uint64_t unk08;
  uint64_t unk10;
  uint64_t pTriangles;
  uint64_t pVertices;
  uint64_t unk28;
};

template <class T>
class BSTHeapArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};


class BSNavmeshInfo {
public:
  void Read(BSPathingStreamRead& arStream);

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

// src: PC_PDB_2019 0x14250e3a0
void BSNavmeshInfo::Read(BSPathingStreamRead& arStream) {
  arStream.ReadNavmeshID(NavMeshID);

  uint32_t uiflags = 0;
  arStream.ReadUInt32(uiflags);
  uiFlags = static_cast<uint8_t>(uiflags);

  arStream.ReadFloat(ApproxLocation.x);
  arStream.ReadFloat(ApproxLocation.y);
  arStream.ReadFloat(ApproxLocation.z);

  float fpreferredPercent = 0.0f;
  arStream.ReadFloat(fpreferredPercent);
  fPreferredPercent = fpreferredPercent;

  BSScrapArray<uint32_t> adjacents;
  {
    uint32_t uiCount;
    arStream.ReadUInt32(uiCount);
    adjacents.SetSize(uiCount);
    for (uint32_t i = 0; i < uiCount; ++i)
      arStream.ReadNavmeshID(adjacents[i]);
  }

  BSScrapArray<uint32_t> preferreds;
  {
    uint32_t uiCount;
    arStream.ReadUInt32(uiCount);
    preferreds.SetSize(uiCount);
    for (uint32_t i = 0; i < uiCount; ++i)
      arStream.ReadNavmeshID(preferreds[i]);
  }

  // Q14: the total is assigned before the start index, which puts the sum's operands in the original's order
  usAdjacentMeshCount = static_cast<uint16_t>(adjacents.GetSize() + preferreds.GetSize());
  usPreferredStartIndex = static_cast<uint16_t>(adjacents.GetSize());
  if (usAdjacentMeshCount) {
    pAdjacentMeshesA = new uint32_t[usAdjacentMeshCount];
    if (adjacents.GetSize())
      memcpy_s(pAdjacentMeshesA, usAdjacentMeshCount * sizeof(uint32_t), adjacents.QBuffer(), adjacents.GetSize() * sizeof(uint32_t));
    if (preferreds.GetSize())
      memcpy_s(&pAdjacentMeshesA[usPreferredStartIndex], (usAdjacentMeshCount - usPreferredStartIndex) * sizeof(uint32_t), preferreds.QBuffer(), preferreds.GetSize() * sizeof(uint32_t));
  }

  BSScrapArray<BSTSmartPointer<BSPathingDoor> > connectedDoors;
  {
    uint32_t uiCount;
    arStream.ReadUInt32(uiCount);
    connectedDoors.SetSize(uiCount);
    for (uint32_t i = 0; i < uiCount; ++i)
      BSTPathingFactoryManager_Read_BSPathingDoor(arStream, connectedDoors[i]);
  }

  usConnectedDoorCount = static_cast<uint16_t>(connectedDoors.GetSize());
  if (usConnectedDoorCount) {
    pConnectedDoorsA = new BSTSmartPointer<BSPathingDoor>[connectedDoors.GetSize()];
    for (uint32_t i = 0; i < connectedDoors.GetSize(); ++i)
      pConnectedDoorsA[i] = connectedDoors[i];
  }

  bool bBounds = false;
  arStream.ReadBool(bBounds);
  if (bBounds) {
    BSNavmeshBounds bounds;
    bounds.Read(arStream);
    pBounds = new BSCompressedNavmeshBounds;
    pBounds->FromBSNavmeshBounds(bounds);
  } else {
    pBounds = 0;
  }

  BSTPathingFactoryManager_Read_BSPathingCell(arStream, spCell);
}
