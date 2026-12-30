// Functions of Havok/common/base/memory/tracker/layoutcalculator/handler/hkTrackerStringMapLayoutHandler in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "shared/hkStringMapOperations.h"

// @f4 0x141ac5000  Havok/common/base/memory/tracker/layoutcalculator/handler/hkTrackerStringMapLayoutHandler.cpp:17
struct hkSubString {
  const char *m_start;
  const char *m_end;
  hkBool operator==(const char *) const;
};
class hkTrackerTypeTreeNode {
public:
  enum Type {
    TYPE_UNKNOWN,
    TYPE_POINTER,
    TYPE_REFERENCE,
    TYPE_CLASS_TEMPLATE,
    TYPE_INT8,
    TYPE_INT16,
    TYPE_INT32,
    TYPE_INT64,
    TYPE_UINT8,
    TYPE_UINT16,
    TYPE_UINT32,
    TYPE_UINT64,
    TYPE_FLOAT32,
    TYPE_FLOAT64,
    TYPE_BOOL,
    TYPE_VOID,
    TYPE_NAMED,
    TYPE_ENUM,
    TYPE_CLASS,
    TYPE_ARRAY,
    TYPE_INT_VALUE
  };
  Type m_type;
  hkSubString m_name;
  int m_dimension;
  const hkTrackerTypeTreeNode *m_contains;
  const hkTrackerTypeTreeNode *m_next;
};

struct hkTrackerLayoutBlock {
  const hkTrackerTypeTreeNode *m_type;
  const void *m_start;
  hk_size_t m_size;
  int m_arraySize;
  hkArray<const void *> m_references;

  void *operator new(hk_size_t n) {
    return hkMemoryRouter::getInstance().heap().blockAlloc(int(n));
  }
  void operator delete(void *p) {
    hkMemoryRouter::getInstance().heap().blockFree(
        p, sizeof(hkTrackerLayoutBlock));
  }
  hkTrackerLayoutBlock(const hkTrackerTypeTreeNode *type, const void *start,
                       hk_size_t size)
      : m_type(type), m_start(start), m_size(size), m_arraySize(-1) {}
};
extern hkContainerTempAllocator::Allocator hkContainerTempAllocator_s_alloc;
typedef hkArray<const hkTrackerLayoutBlock *, hkContainerTempAllocator>
    BlockList;
class hkTrackerTypeTreeCache {
public:
  const hkTrackerTypeTreeNode *newNamedNode(hkTrackerTypeTreeNode::Type,
                                            const char *, hkBool);
};
class hkTrackerTypeLayout;
class hkTrackerLayoutCalculator : public hkReferencedObject {
public:
  hkPointerMap<const hkTrackerTypeTreeNode *, const hkTrackerTypeLayout *>
      m_layoutMap;
  hkPointerMap<const hkTrackerTypeTreeNode *, int> m_reportedType;
  hkTrackerTypeTreeCache *m_typeCache;
};
class Dummy;
template <class O, class A> class hkCachedHashMap {
public:
  struct Elem {
    hkUlong hash, key, value;
  };
  const Elem *m_elem;
  int getCapacity() const;
  Dummy *getIterator() const;
  Dummy *getNext(Dummy *) const;
  hkBool isValid(Dummy *) const;
  hkUlong getKey(Dummy *) const;
  hkUlong getValue(Dummy *) const;
};
template <class V> class hkStringMap {
public:
  typedef hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator> Map;
  Map m_map;
  int getCapacity() const { return m_map.getCapacity(); }
  Dummy *getIterator() const { return m_map.getIterator(); }
  Dummy *getNext(Dummy *i) const { return m_map.getNext(i); }
  hkBool isValid(Dummy *i) const { return m_map.isValid(i); }
  const char *getKey(Dummy *i) const {
    return reinterpret_cast<const char *>(m_map.getKey(i));
  }
  V getValue(Dummy *i) const { return reinterpret_cast<V>(m_map.getValue(i)); }
};
class hkTrackerStringMapLayoutHandler {
public:
  virtual void getReferences(hkTrackerLayoutBlock *, const void *,
                             const hkTrackerTypeTreeNode *,
                             hkTrackerLayoutCalculator *, BlockList &);
};
// src: PC_PDB_2019 0x141ac5000
void hkTrackerStringMapLayoutHandler::getReferences(
    hkTrackerLayoutBlock *curBlock, const void *curData,
    const hkTrackerTypeTreeNode *curType, hkTrackerLayoutCalculator *layoutCalc,
    BlockList &newBlocks) {
  typedef hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator> Map;
  bool storage = curType->m_name == "hkStorageStringMap";
  bool pointers =
      curType->m_contains->m_type == hkTrackerTypeTreeNode::TYPE_POINTER;
  hkTrackerTypeTreeCache *cache = layoutCalc->m_typeCache;
  const hkStringMap<const void *> &map =
      *static_cast<const hkStringMap<const void *> *>(curData);
  int capacity = map.getCapacity();
  if (capacity > 0) {
    const void *start = map.m_map.m_elem;
    const char *name =
        storage ? "buffer_hkStorageStringMap" : "buffer_hkStringMap";
    hk_size_t size = capacity * sizeof(Map::Elem);

    curBlock->m_references.pushBack(start);
    const hkTrackerTypeTreeNode *node =
        cache->newNamedNode(hkTrackerTypeTreeNode::TYPE_NAMED, name, false);
    hkTrackerLayoutBlock *block = new hkTrackerLayoutBlock(node, start, size);
    newBlocks._pushBack(hkContainerTempAllocator_s_alloc, block);
    for (Dummy *it = map.getIterator(); map.isValid(it); it = map.getNext(it)) {
      const char *key = map.getKey(it);
      block->m_references.pushBack(key);
      if (pointers)
        block->m_references.pushBack(map.getValue(it));
      if (storage) {
        const hkTrackerTypeTreeNode *keyType =
            cache->newNamedNode(hkTrackerTypeTreeNode::TYPE_NAMED,
                                "buffer_hkStorageStringMap_key", false);
        const hkTrackerLayoutBlock *keyBlock =
            new hkTrackerLayoutBlock(keyType, key, hkString::strLen(key) + 1);
        newBlocks._pushBack(hkContainerTempAllocator_s_alloc, keyBlock);
      }
    }
  }
}
