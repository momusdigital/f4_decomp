// Functions of bsscript/BSScriptInternalVirtualMachine in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <intrin.h>

// @f4 0x14274baa0  bsscript/BSScriptInternalVirtualMachine.cpp:1349
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#define BSTARRAY_SPECIAL_MEMBERS

namespace BSCRC32 {
void GenerateCRC(unsigned &, unsigned __int64, unsigned);
}
template <class T> struct BSTSmartPointerIntrusiveRefCount;
template <class T, template <class> class Policy = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer {
public:
  T *ptr;
  BSTSmartPointer() : ptr(0) {}
  ~BSTSmartPointer() {
    T *owned = ptr;
    if (owned) {
      if (_InterlockedDecrement(&owned->refCount) == 0)
        owned->destroy();
    }
  }
  void assign(T *value) {
    if (value != ptr) {
      T *old = ptr;
      ptr = value;
      if (value)
        _InterlockedIncrement(&value->refCount);
      if (old && _InterlockedDecrement(&old->refCount) == 0)
        old->destroy();
    }
  }
  void acquire(T *value) {
    if (value) {
      ptr = value;
      _InterlockedIncrement(&value->refCount);
    }
  }
};
namespace BSScript {
class ObjectTypeInfo {
public:
  virtual ~ObjectTypeInfo();
  long refCount;
  BSFixedString sName;
  BSTSmartPointer<ObjectTypeInfo> pParentTypeInfo;
  void destroy() { delete this; }
};
namespace Internal {
namespace {
class ScriptNode;
extern void BSScript_Internal_ScriptNode_dtor(ScriptNode *);
struct ChildArray : BSTArrayHeapAllocator, BSTArrayBase {};
class ScriptNode {
public:
  long refCount;
  BSFixedString name;
  ChildArray children;
  void destroy() {
    BSScript_Internal_ScriptNode_dtor(this);
    MemoryManager::Instance().Deallocate(this, false);
  }
};
typedef BSTSmartPointer<ScriptNode> NodePtr;
struct ScriptTable {
  struct Entry {
    BSFixedString key;
    NodePtr value;
    Entry *next;
  };
  unsigned flags, capacity, freeCount, lastFree;
  Entry *sentinel;
  void *allocation;
  Entry *entries;
  __forceinline Entry *find(const BSFixedString &key) const {
    unsigned crc;
    BSCRC32::GenerateCRC(crc, reinterpret_cast<uintptr_t>(key.pData), 0);
    Entry *result = 0;
    if (entries) {
      Entry *e = &entries[(capacity - 1) & crc];
      if (e && e->next) {
        do {
          if (e->key.pData == key.pData) {
            result = e;
            break;
          }
          e = e->next;
        } while (e && e != sentinel);
      }
    }
    return result;
  }
  __forceinline bool get(const BSFixedString &key, ScriptNode *&out) const {
    Entry *e = find(key);
    bool found = e != 0;
    if (found)
      out = e->value.ptr;
    return found;
  }
};

struct TypeSource;
struct TypeMethods {
  void *precedingMethods[10];
  bool (*getType)(TypeSource *, const BSFixedString &, BSTSmartPointer<ObjectTypeInfo> &);
};
struct TypeSource {
  TypeMethods *methods;
  bool GetType(const BSFixedString &key, BSTSmartPointer<ObjectTypeInfo> &out) {
    return methods->getType(this, key, out);
  }
};
struct VisitedSearch {};
extern bool BSTBTreePolicy_Search_BSFixedString_BSTScrapSet(const void *, const BSFixedString &, VisitedSearch &);
extern bool BSTSetBase_GetIsElement_BSFixedString(const void *, const BSFixedString &);
class BuildReloadListFunctor {
public:
  TypeSource *source;
  void *reloadTypes;
  char visitedStorage[0x18];
  void *visitedRoot;
  char nodeStorage[0x10];
  ScriptTable nodes;

private:
  void AddScriptToList(const BSFixedString &);
  void AddNodeAndChildrenToList(const NodePtr &);
  void ProcessType(const BSFixedString &akScriptName) throw();
};
// src: PC_PDB_2019 0x14274baa0
void BuildReloadListFunctor::ProcessType(const BSFixedString &akScriptName) throw() {
  VisitedSearch noOp;
  if (visitedRoot && BSTBTreePolicy_Search_BSFixedString_BSTScrapSet(visitedRoot, akScriptName, noOp))
    return;
  BSTSmartPointer<ObjectTypeInfo> pscriptType;
  if (source->GetType(akScriptName, pscriptType)) {
    BSTSmartPointer<ObjectTypeInfo> parent;
    parent.acquire(pscriptType.ptr->pParentTypeInfo.ptr);
    bool foundParent = false;
    while (parent.ptr && !foundParent) {
      if (BSTSetBase_GetIsElement_BSFixedString(reloadTypes, parent.ptr->sName)) {
        ProcessType(parent.ptr->sName);
        foundParent = true;
      } else {
        parent.assign(parent.ptr->pParentTypeInfo.ptr);
      }
    }
    if (!foundParent) {
      ScriptNode *found;
      if (nodes.get(akScriptName, found) && found) {
        NodePtr node;
        node.acquire(found);
        AddScriptToList(node.ptr->name);
        for (unsigned i = 0; i < node.ptr->children.size; ++i)
          AddNodeAndChildrenToList(static_cast<const NodePtr *>(node.ptr->children.data)[i]);
      }
    }
  }
}
}
}
}
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
