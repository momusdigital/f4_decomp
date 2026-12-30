#define BSTARRAY_SPECIAL_MEMBERS
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "BSFixedString.h"
#include "BSIntrusiveRefCounted.h"
#include "BSScript_TypeInfo.h"
#include "BSTArray_inst.h"
#include <new>
#include <utility>

// SetAt receives the kernel, entry storage and previous-value handler by
// address.
extern bool
BSTScatterTableKernel_SetAt_BSScriptStructTypeInfo(void *self, void *apTable, unsigned int auiHashValue,
              const BSFixedString &aKey, const unsigned int &aValue,
              void *arPreviousValueHandler); // BSTScatterTableKernel::SetAt
// Rehash receives the same kernel by address.
extern void BSTScatterTableBase_Rehash_BSFixedString_uint(void *self); // BSTScatterTableBase::Rehash

namespace BSCRC32 {
void GenerateCRC(unsigned int &aiCRC, unsigned __int64 auiData,
                 unsigned int aInitialValue);
}

namespace BSScript {

class ObjectTypeInfo;

class Variable {
public:
  union {
    TypeInfo VarType;
    TypeInfo::RawType eRawType;
  };
  unsigned __int64 uiValue;

private:
  void Assign(const Variable &arOther);
  void Cleanup();
  void ClearType() {
    TypeInfo::RawType &rawType = eRawType;
    VarType.uData = 0;
    rawType = TypeInfo::RawType(0);
  }

public:
  Variable(const Variable &arOther) {
    ClearType();
    uiValue = 0;
    Assign(arOther);
  }
  Variable(Variable &&arOther) {
    ClearType();
    TypeInfo oldType = arOther.VarType;
    arOther.VarType = VarType;
    VarType = oldType;
    uiValue = arOther.uiValue;
    arOther.uiValue = 0;
  }
  ~Variable() { Cleanup(); }
  Variable &operator=(const Variable &arOther) {
    Assign(arOther);
    return *this;
  }
};

class IComplexType : public BSIntrusiveRefCounted {
public:
  virtual ~IComplexType();
};

class StructTypeInfo : public IComplexType {
public:
  struct StructVar {
    Variable InitialValue;
    TypeInfo VarType;
    BSFixedString sDocString;
    unsigned int uiUserFlags;
    bool bIsConst;

    StructVar(TypeInfo aType, unsigned int auiUserFlags, bool abIsConst,
              Variable aInitialValue, const BSFixedString &asDocString)
        : InitialValue(aInitialValue), VarType(aType), sDocString(asDocString),
          uiUserFlags(auiUserFlags), bIsConst(abIsConst) {}
  };

  // The scatter table of BSTHashMap<BSFixedString, unsigned int>.
  struct Slot {
    BSFixedString key;
    unsigned int value;
    Slot *next;
  };
  struct NoOpPreviousValueFunctor {};
  struct Kernel {
    unsigned int hashPolicy;
    unsigned int capacity, freeCount, lastFree;
    Slot *sentinel;
    void *storagePolicy;
    Slot *entries;

    static unsigned int GetHash(const BSFixedString &key) {
      unsigned int crc;
      BSCRC32::GenerateCRC(crc, reinterpret_cast<unsigned __int64>(key.pData),
                           0);
      return crc;
    }
    struct ConstIterator {
      const Slot *pEntry;
      ConstIterator(const Slot *p = 0) : pEntry(p) {}
      bool operator!=(const ConstIterator &rhs) const {
        return pEntry != rhs.pEntry;
      }
    };
    __forceinline ConstIterator find(const BSFixedString &key) const {
      const unsigned int hash = GetHash(key);
      const Slot *found = 0;
      if (entries) {
        const Slot *slot = &entries[(capacity - 1) & hash];
        if (slot && slot->next) {
          do {
            if (slot->key.pData == key.pData) {
              found = slot;
              break;
            }
            slot = slot->next;
          } while (slot && slot != sentinel);
        }
      }
      return ConstIterator(found);
    }
    __forceinline ConstIterator end() const { return ConstIterator(0); }
    __forceinline bool GetAt(const BSFixedString &key, unsigned *out) const {
      if (!out)
        return false;
      ConstIterator it = find(key);
      bool bFound = it != end();
      if (bFound)
        *out = it.pEntry->value;
      return bFound;
    }
    __forceinline void SetAt(const BSFixedString &key,
                             const unsigned int &value) {
      const unsigned int hash = GetHash(key);
      NoOpPreviousValueFunctor kPrevious;
      while (!BSTScatterTableKernel_SetAt_BSScriptStructTypeInfo(this, entries, hash, key, value, &kPrevious))
        BSTScatterTableBase_Rehash_BSFixedString_uint(this);
    }
  };

  struct NameIndexMap {
    void *allocator;
    Kernel kernel;
  };
  static __forceinline void
  Add(BSTArray<StructVar, BSTArrayHeapAllocator> &VariablesA,
      const StructVar &kVar) {
    unsigned int uiCapacity = VariablesA.capacity;
    unsigned int uiSlot = VariablesA.AddUninitialized(
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&VariablesA),
        uiCapacity, sizeof(StructVar));
    new (&static_cast<StructVar *>(VariablesA.data)[uiSlot]) StructVar(kVar);
  }

private:
  // The caller passes the nontrivial type copy by address. The shared layout
  // has a trivial copy, so take a reference here.
  void SetVar(const BSFixedString &asName, const TypeInfo &aType,
              unsigned int uiUserFlags, bool abIsConst, Variable aInitialValue,
              const BSFixedString &asDocString);

  BSFixedString sName;
  ObjectTypeInfo *pContainingObjTypeInfo;
  BSTArray<StructVar, BSTArrayHeapAllocator> VariablesA;
  NameIndexMap VarNameIndexMap;
  unsigned int eLinkedValid;
};

} // namespace BSScript

// src: PC_PDB_2019 0x14271a500
void BSScript::StructTypeInfo::SetVar(const BSFixedString &asName,
                                      const TypeInfo &aType,
                                      unsigned int uiUserFlags, bool abIsConst,
                                      Variable aInitialValue,
                                      const BSFixedString &asDocString) {
  unsigned int uiIndex;
  bool bFound = VarNameIndexMap.kernel.GetAt(asName, &uiIndex);
  if (bFound && uiIndex < VariablesA.size) {
    static_cast<StructVar *>(VariablesA.data)[uiIndex] = StructVar(
        aType, uiUserFlags, abIsConst, std::move(aInitialValue), asDocString);
  } else {
    unsigned int uiNewIndex = VariablesA.size;
    VarNameIndexMap.kernel.SetAt(asName, uiNewIndex);
    Add(VariablesA, StructVar(aType, uiUserFlags, abIsConst,
                              std::move(aInitialValue), asDocString));
  }
}
