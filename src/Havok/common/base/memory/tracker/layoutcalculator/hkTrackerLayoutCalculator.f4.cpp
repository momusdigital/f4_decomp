// Functions of Havok/common/base/memory/tracker/layoutcalculator/hkTrackerLayoutCalculator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>
#include "shared/hkSubString.h"
#include "shared/hkStringMapOperations.h"
#include "types/hkTrackerLayoutHandler.h"
#include "types/hkClass.h"
#include "types/hkTrackerTypeTreeNode.h"
#include "types/hkTrackerTypeTreeCache.h"
#include "types/hkTrackerLayoutBlock.h"

// @f4 0x141abce10  Havok/common/base/memory/tracker/layoutcalculator/hkTrackerLayoutCalculator.cpp:282
namespace ns_hkTrackerLayoutCalculator_getHandler {

class hkMemoryAllocator
{
public:
    virtual void v0();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void bufFree(void* p, int numBytes);    // 0x20
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

namespace hkArrayUtil
{
    hkResult _reserve(hkMemoryAllocator& alloc, void* array, int capacity, int sizeElem);   // hkArrayUtil::_reserve
}

namespace hkString
{
    void memCpy(void* dst, const void* src, int n);     // memCpy
}


template <class Ops, class Allocator>
class hkCachedHashMap
{
public:
    unsigned __int64 getWithDefault(unsigned __int64 key, unsigned __int64 def) const;
};


struct hkLocalCharArray
{
    explicit hkLocalCharArray(int n) throw()
    {
        m_data = m_storage;
        m_size = 0;
        m_capacityAndFlags = 0x80000080;
        setSize(n);
    }
    ~hkLocalCharArray() throw()
    {
        m_size = 0;
        if (m_capacityAndFlags >= 0)
            hkContainerHeapAllocator::get().bufFree(m_data, m_capacityAndFlags & 0x3fffffff);
    }
    void setSize(int n)
    {
        int cap = m_capacityAndFlags & 0x3fffffff;
        if (cap < n)
        {
            int cap2 = 2 * cap;
            int newCap = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(hkContainerHeapAllocator::get(), this, newCap, 1);
        }
        m_size = n;
    }

    char* m_data;
    int m_size;
    int m_capacityAndFlags;
    char m_storage[128];
};

class hkTrackerLayoutCalculator
{
public:
    hkTrackerLayoutHandler* getHandler(const hkSubString& name) const;

    char pad00[0x38];
    hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator> m_handlers;    // 0x38
};

// src: PC_PDB_2019 0x141abce10
hkTrackerLayoutHandler* hkTrackerLayoutCalculator::getHandler(const hkSubString& name) const
{
    int len = (int)(name.m_end - name.m_start);
    hkLocalCharArray buffer(len + 1);
    hkString::memCpy(buffer.m_data, name.m_start, len);
    buffer.m_data[len] = 0;
    return (hkTrackerLayoutHandler*)m_handlers.getWithDefault((unsigned __int64)buffer.m_data, 0);
}
}   // namespace ns_hkTrackerLayoutCalculator_getHandler

// @f4 0x141abd0f0  Havok/common/base/memory/tracker/layoutcalculator/hkTrackerLayoutCalculator.cpp:456
namespace ns_hkTrackerLayoutCalculator_getReferencesRecursive {
// src: Havok (class name)
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

// src: Havok (class name)
extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;






// src: Havok (class name)
class hkTrackerTypeTreeNode {
public:
    // src: Havok (enum name); values: src: reasoned name
    enum Type {
        TYPE_POINTER = 1,
        TYPE_REFERENCE = 2,
        TYPE_NAMED = 3,
        TYPE_VOID = 15,
        TYPE_CLASS = 16,
        TYPE_ENUM = 17,
        TYPE_CLASS_TEMPLATE = 18,
        TYPE_ARRAY = 19
    };

    Type m_type;                              // 00
    hkSubString m_name;                       // 08
    int m_dimension;                          // 18
    const hkTrackerTypeTreeNode* m_contains;  // 20
};

// src: Havok (class name)
class hkTrackerTypeLayout {
public:
    // src: Havok (class name)
    struct Member {
        const hkTrackerTypeTreeNode* m_type;  // 00
        uint16_t m_offset;                    // 08
        uint16_t unk0A;
        uint32_t unk0C;
        uint64_t unk10;
        uint64_t unk18;
    };

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    hkArray<Member> m_members;  // 18
};

// src: Havok (class name)
struct hkTrackerLayoutBlock {
    uint64_t m_type;
    uint64_t m_start;
    uint64_t m_size;
    uint64_t unk18;
    hkArray<const void*> m_references;  // 20
};

class hkTrackerLayoutCalculator;
class hkStatisticsCollector;

// src: Havok (class name)
class hkTrackerLayoutHandler {
public:
    virtual ~hkTrackerLayoutHandler();
    virtual void __first_virtual_table_function__();
    virtual const hkClass* getClassType() const;
    virtual void calcContentStatistics(hkStatisticsCollector* collector, const hkClass* cls) const;
    // src: Havok (member name)
    virtual void getReferences(hkTrackerLayoutBlock* curBlock, const void* curData, const hkTrackerTypeTreeNode* curType, hkTrackerLayoutCalculator* layoutCalc, hkArray<const hkTrackerLayoutBlock*, hkContainerTempAllocator>& newBlocks);
};

// src: Havok (class name)
class hkTrackerLayoutCalculator {
public:
    // src: PC_PDB_2019 0x141abce10
    hkTrackerLayoutHandler* getHandler(const hkSubString& name) const;
    // src: PC_PDB_2019 0x141abcf10
    const hkTrackerTypeLayout* getLayout(const hkTrackerTypeTreeNode* type);
    // src: PC_PDB_2019 0x141abd540
    size_t calcTypeSize(const hkTrackerTypeTreeNode* type);

    void getReferencesRecursive(hkTrackerLayoutBlock* curBlock, const void* curData, const hkTrackerTypeTreeNode* curType, hkArray<const hkTrackerLayoutBlock*, hkContainerTempAllocator>& newBlocks);
};

// src: PC_PDB_2019 0x141abd0f0
void hkTrackerLayoutCalculator::getReferencesRecursive(hkTrackerLayoutBlock* block, const void* curData, const hkTrackerTypeTreeNode* curType, hkArray<const hkTrackerLayoutBlock*, hkContainerTempAllocator>& newBlocks)
{
    switch (curType->m_type) {
        case hkTrackerTypeTreeNode::TYPE_NAMED:
        case hkTrackerTypeTreeNode::TYPE_CLASS:
        case hkTrackerTypeTreeNode::TYPE_CLASS_TEMPLATE: {
            hkTrackerLayoutHandler* handler = getHandler(curType->m_name);
            if (handler) {
                hkArray<const hkTrackerLayoutBlock*, hkContainerTempAllocator> ownedBlocks;
                handler->getReferences(block, curData, curType, this, ownedBlocks);
                newBlocks.append(ownedBlocks.begin(), ownedBlocks.getSize());
                return;
            }
            if (curType->m_type == hkTrackerTypeTreeNode::TYPE_CLASS || curType->m_type == hkTrackerTypeTreeNode::TYPE_CLASS_TEMPLATE) {
                const hkTrackerTypeLayout* layout = getLayout(curType);
                if (layout) {
                    for (int i = 0; i < layout->m_members.getSize(); i++) {
                        const hkTrackerTypeLayout::Member& member = layout->m_members[i];
                        getReferencesRecursive(block, static_cast<const char*>(curData) + member.m_offset, member.m_type, newBlocks);
                    }
                }
            }
            break;
        }
        case hkTrackerTypeTreeNode::TYPE_POINTER:
        case hkTrackerTypeTreeNode::TYPE_REFERENCE: {
            if (curType->m_contains->m_type == hkTrackerTypeTreeNode::TYPE_VOID) {
                break;
            }
            const void* ptr = *static_cast<void* const*>(curData);
            block->m_references.pushBack(ptr);
            break;
        }
        case hkTrackerTypeTreeNode::TYPE_ARRAY: {
            int numElems = curType->m_dimension;
            curType = curType->m_contains;
            size_t elemSize = calcTypeSize(curType);
            const char* cur = static_cast<const char*>(curData);
            for (int i = 0; i < numElems; i++) {
                getReferencesRecursive(block, cur, curType, newBlocks);
                cur += elemSize;
            }
            break;
        }
        default:
            break;
    }
}
}   // namespace ns_hkTrackerLayoutCalculator_getReferencesRecursive

// @f4 0x141abd960  Havok/common/base/memory/tracker/layoutcalculator/hkTrackerLayoutCalculator.cpp:839
namespace ns_hkTrackerLayoutCalculator_flattenTypes {
class hkTrackerTypeLayout : public hkReferencedObject {
public:
  struct Member {
    const hkTrackerTypeTreeNode *m_type;
    hkUint16 m_offset, m_size;
    const char *m_name;
    int m_flags;
  };
  const hkTrackerTypeTreeNode *m_type;
  hkArray<Member> m_members;
  hkArray<char> m_nameBuffer;
  hkUint8 m_alignment;
  hkUint16 m_size;
  hkBool m_isVirtual, m_fullScan;
  hkTrackerTypeLayout(const hkTrackerTypeTreeNode *type, int alignment,
                      int size)
      : m_type(type), m_alignment(static_cast<hkUint8>(alignment)),
        m_size(static_cast<hkUint16>(size)), m_isVirtual(false),
        m_fullScan(false) {}
  virtual ~hkTrackerTypeLayout();
};
class hkTrackerLayoutCalculator : public hkReferencedObject {
public:
  typedef hkPointerMap<const hkTrackerTypeTreeNode *,
                       const hkTrackerTypeLayout *>
      LayoutMap;
  LayoutMap m_layoutMap;
  void calcMembers(const hkTrackerTypeTreeNode *, hk_size_t,
                   hkArray<hkTrackerTypeLayout::Member> &, int, int);
  void calcMemberNames(const hkTrackerTypeTreeNode *, hkArray<char> &,
                       hkArray<int> &);
  void flattenTypes();
};
// src: PC_PDB_2019 0x141abd960
void hkTrackerLayoutCalculator::flattenTypes() {
  for (LayoutMap::Iterator it = m_layoutMap.getIterator();
       m_layoutMap.isValid(it); it = m_layoutMap.getNext(it)) {
    const hkTrackerTypeLayout *layout = m_layoutMap.getValue(it);
    if (layout->m_fullScan)
      continue;
    hkTrackerTypeLayout *flat = new hkTrackerTypeLayout(
        layout->m_type, layout->m_alignment, layout->m_size);
    flat->m_isVirtual = layout->m_isVirtual;
    calcMembers(layout->m_type, layout->m_size, flat->m_members, 0, 0);
    hkInplaceArray<int, 32> namesOffset;
    calcMemberNames(layout->m_type, flat->m_nameBuffer, namesOffset);
    for (int i = 0; i < namesOffset.getSize(); ++i)
      flat->m_members[i].m_name = &flat->m_nameBuffer[namesOffset[i]];
    layout->removeReference();
    m_layoutMap.setValue(it, flat);
  }
}
}   // namespace ns_hkTrackerLayoutCalculator_flattenTypes

// @f4 0x141abde70  Havok/common/base/memory/tracker/layoutcalculator/hkTrackerLayoutCalculator.cpp:29
namespace ns_hkTrackerLayoutCalculator_ctor {
// Havok 2014.1 hkTrackerTypeTreeCache.h


template <typename Operations, typename Allocator = hkContainerHeapAllocator>
class hkCachedHashMap
{
public:
    hkCachedHashMap(Operations ops = Operations());
    ~hkCachedHashMap();

protected:
    struct Elem
    {
        hkUlong hash;
        hkUlong key;
        hkUlong value;
    };
    Elem* m_elem;
    int m_numElems;
    int m_hashMod;
    Operations m_ops;
};

// Havok 2014.1 hkStringMap.h
template <typename V, typename Allocator = hkContainerHeapAllocator>
class hkStringMap
{
public:
    hkStringMap() {}

protected:
    hkCachedHashMap<hkStringMapOperations, Allocator> m_map;
};

// Havok 2014.1 hkStorageStringMap.h
template <typename V, typename Allocator = hkContainerHeapAllocator>
class hkStorageStringMap : public hkStringMap<V, Allocator>
{
public:
    ~hkStorageStringMap();
};

// Havok 2014.1 hkTrackerLayoutCalculator.h
class hkTrackerLayoutCalculator;
class hkTrackerTypeLayout;

class hkTrackerLayoutHandler : public hkReferencedObject
{
public:
    virtual void getReferences(hkTrackerLayoutBlock* curBlock, const void* curData, const hkTrackerTypeTreeNode* curType,
        hkTrackerLayoutCalculator* layoutCalc, hkArray<const hkTrackerLayoutBlock*>::Temp& newBlocks) = 0;
    virtual hk_size_t getSize(const hkTrackerTypeTreeNode* curType, hkTrackerLayoutCalculator* layoutCalc) = 0;
};

class hkTrackerLayoutCalculator : public hkReferencedObject
{
public:
    typedef hkTrackerTypeTreeNode Node;

    void addHandler(const char* name, hkTrackerLayoutHandler* handler);

    hkTrackerLayoutCalculator(hkTrackerTypeTreeCache* typeCache);
    virtual ~hkTrackerLayoutCalculator();

protected:
    hkPointerMap<const Node*, const hkTrackerTypeLayout*> m_layoutMap;
    hkPointerMap<const Node*, int> m_reportedType;
    hkRefPtr<hkTrackerTypeTreeCache> m_typeCache;
    hkStorageStringMap<hkTrackerLayoutHandler*> m_handlers;
    hkPointerMap<const Node*, hk_size_t> m_sizeMap;
};

// Havok 2014.1 hkTrackerArrayLayoutHandler.h
class hkTrackerArrayLayoutHandler : public hkTrackerLayoutHandler
{
public:
    virtual void getReferences(hkTrackerLayoutBlock* curBlock, const void* curData, const hkTrackerTypeTreeNode* curType,
        hkTrackerLayoutCalculator* layoutCalc, hkArray<const hkTrackerLayoutBlock*>::Temp& newBlocks);
    virtual hk_size_t getSize(const hkTrackerTypeTreeNode* curType, hkTrackerLayoutCalculator* layoutCalc);
};

// Havok 2014.1 hkTrackerRefPtrLayoutHandler.h
class hkTrackerRefPtrLayoutHandler : public hkTrackerLayoutHandler
{
public:
    virtual void getReferences(hkTrackerLayoutBlock* curBlock, const void* curData, const hkTrackerTypeTreeNode* curType,
        hkTrackerLayoutCalculator* layoutCalc, hkArray<const hkTrackerLayoutBlock*>::Temp& newBlocks);
    virtual hk_size_t getSize(const hkTrackerTypeTreeNode* curType, hkTrackerLayoutCalculator* layoutCalc);
};

// Havok 2014.1 hkTrackerStringPtrLayoutHandler.h
class hkTrackerStringPtrLayoutHandler : public hkTrackerLayoutHandler
{
public:
    virtual void getReferences(hkTrackerLayoutBlock* curBlock, const void* curData, const hkTrackerTypeTreeNode* curType,
        hkTrackerLayoutCalculator* layoutCalc, hkArray<const hkTrackerLayoutBlock*>::Temp& newBlocks);
    virtual hk_size_t getSize(const hkTrackerTypeTreeNode* curType, hkTrackerLayoutCalculator* layoutCalc);
};

// Havok 2014.1 hkTrackerPadSpuLayoutHandler.h
class hkTrackerPadSpuLayoutHandler : public hkTrackerLayoutHandler
{
public:
    virtual void getReferences(hkTrackerLayoutBlock* curBlock, const void* curData, const hkTrackerTypeTreeNode* curType,
        hkTrackerLayoutCalculator* layoutCalc, hkArray<const hkTrackerLayoutBlock*>::Temp& newBlocks);
    virtual hk_size_t getSize(const hkTrackerTypeTreeNode* curType, hkTrackerLayoutCalculator* layoutCalc);
};

// Havok 2014.1 hkTrackerQueueLayoutHandler.h
class hkTrackerQueueLayoutHandler : public hkTrackerLayoutHandler
{
public:
    virtual void getReferences(hkTrackerLayoutBlock* curBlock, const void* curData, const hkTrackerTypeTreeNode* curType,
        hkTrackerLayoutCalculator* layoutCalc, hkArray<const hkTrackerLayoutBlock*>::Temp& newBlocks);
    virtual hk_size_t getSize(const hkTrackerTypeTreeNode* curType, hkTrackerLayoutCalculator* layoutCalc);
};

// Havok 2014.1 hkTrackerStringMapLayoutHandler.h
class hkTrackerStringMapLayoutHandler : public hkTrackerLayoutHandler
{
public:
    virtual void getReferences(hkTrackerLayoutBlock* curBlock, const void* curData, const hkTrackerTypeTreeNode* curType,
        hkTrackerLayoutCalculator* layoutCalc, hkArray<const hkTrackerLayoutBlock*>::Temp& newBlocks);
    virtual hk_size_t getSize(const hkTrackerTypeTreeNode* curType, hkTrackerLayoutCalculator* layoutCalc);
};

// Havok 2014.1 hkTrackerPointerMapLayoutHandler.h
class hkTrackerPointerMapLayoutHandler : public hkTrackerLayoutHandler
{
public:
    virtual void getReferences(hkTrackerLayoutBlock* curBlock, const void* curData, const hkTrackerTypeTreeNode* curType,
        hkTrackerLayoutCalculator* layoutCalc, hkArray<const hkTrackerLayoutBlock*>::Temp& newBlocks);
    virtual hk_size_t getSize(const hkTrackerTypeTreeNode* curType, hkTrackerLayoutCalculator* layoutCalc);
};

// Havok 2014.1 hkTrackerJobQueueLayoutHandler.h
class hkTrackerJobQueueLayoutHandler : public hkTrackerLayoutHandler
{
public:
    virtual void getReferences(hkTrackerLayoutBlock* curBlock, const void* curData, const hkTrackerTypeTreeNode* curType,
        hkTrackerLayoutCalculator* layoutCalc, hkArray<const hkTrackerLayoutBlock*>::Temp& newBlocks);
    virtual hk_size_t getSize(const hkTrackerTypeTreeNode* curType, hkTrackerLayoutCalculator* layoutCalc);
};

// Havok 2014.1 hkTrackerJobQueueLayoutHandler.h
class hkTrackerJobQueueDynamicDataLayoutHandler : public hkTrackerLayoutHandler
{
public:
    virtual void getReferences(hkTrackerLayoutBlock* curBlock, const void* curData, const hkTrackerTypeTreeNode* curType,
        hkTrackerLayoutCalculator* layoutCalc, hkArray<const hkTrackerLayoutBlock*>::Temp& newBlocks);
    virtual hk_size_t getSize(const hkTrackerTypeTreeNode* curType, hkTrackerLayoutCalculator* layoutCalc);
};

// Havok 2014.1 hkTrackerSetLayoutHandler.h
class hkTrackerSetLayoutHandler : public hkTrackerLayoutHandler
{
public:
    virtual void getReferences(hkTrackerLayoutBlock* curBlock, const void* curData, const hkTrackerTypeTreeNode* curType,
        hkTrackerLayoutCalculator* layoutCalc, hkArray<const hkTrackerLayoutBlock*>::Temp& newBlocks);
    virtual hk_size_t getSize(const hkTrackerTypeTreeNode* curType, hkTrackerLayoutCalculator* layoutCalc);
};

// Havok 2014.1 hkTrackerFlagsLayoutHandler.h
class hkTrackerFlagsLayoutHandler : public hkTrackerLayoutHandler
{
public:
    virtual void getReferences(hkTrackerLayoutBlock* curBlock, const void* curData, const hkTrackerTypeTreeNode* curType,
        hkTrackerLayoutCalculator* layoutCalc, hkArray<const hkTrackerLayoutBlock*>::Temp& newBlocks);
    virtual hk_size_t getSize(const hkTrackerTypeTreeNode* curType, hkTrackerLayoutCalculator* layoutCalc);
};

// Havok 2014.1 hkTrackerEnumLayoutHandler.h
class hkTrackerEnumLayoutHandler : public hkTrackerLayoutHandler
{
public:
    virtual void getReferences(hkTrackerLayoutBlock* curBlock, const void* curData, const hkTrackerTypeTreeNode* curType,
        hkTrackerLayoutCalculator* layoutCalc, hkArray<const hkTrackerLayoutBlock*>::Temp& newBlocks);
    virtual hk_size_t getSize(const hkTrackerTypeTreeNode* curType, hkTrackerLayoutCalculator* layoutCalc);
};

// src: PC_PDB_2019 0x141abde70
hkTrackerLayoutCalculator::hkTrackerLayoutCalculator(hkTrackerTypeTreeCache* typeCache)
    : m_typeCache(typeCache)
{
    {
        hkTrackerLayoutHandler* handler = new hkTrackerArrayLayoutHandler;
        addHandler("hkArrayBase", handler);
        addHandler("hkArray", handler);
        addHandler("hkInplaceArray", handler);
        addHandler("hkSmallArray", handler);
        handler->removeReference();
    }
    {
        hkTrackerLayoutHandler* handler = new hkTrackerRefPtrLayoutHandler;
        addHandler("hkRefPtr", handler);
        handler->removeReference();
    }
    {
        hkTrackerLayoutHandler* handler = new hkTrackerStringPtrLayoutHandler;
        addHandler("hkStringPtr", handler);
        handler->removeReference();
    }
    {
        hkTrackerLayoutHandler* handler = new hkTrackerPadSpuLayoutHandler;
        addHandler("hkPadSpu", handler);
        handler->removeReference();
    }
    {
        hkTrackerLayoutHandler* handler = new hkTrackerQueueLayoutHandler;
        addHandler("hkQueue", handler);
        handler->removeReference();
    }
    {
        hkTrackerLayoutHandler* handler = new hkTrackerStringMapLayoutHandler;
        addHandler("hkStringMap", handler);
        addHandler("hkStorageStringMap", handler);
        handler->removeReference();
    }
    {
        hkTrackerLayoutHandler* handler = new hkTrackerPointerMapLayoutHandler;
        addHandler("hkPointerMap", handler);
        addHandler("hkPointerMultiMap", handler);
        handler->removeReference();
    }
    {
        hkTrackerLayoutHandler* handler = new hkTrackerJobQueueLayoutHandler;
        addHandler("hkJobQueue", handler);
        handler->removeReference();
    }
    {
        hkTrackerLayoutHandler* handler = new hkTrackerJobQueueDynamicDataLayoutHandler;
        addHandler("hkJobQueue::DynamicData", handler);
        handler->removeReference();
    }
    {
        hkTrackerLayoutHandler* handler = new hkTrackerSetLayoutHandler;
        addHandler("hkSet", handler);
        handler->removeReference();
    }
    {
        hkTrackerLayoutHandler* handler = new hkTrackerFlagsLayoutHandler;
        addHandler("hkFlags", handler);
        handler->removeReference();
    }
    {
        hkTrackerLayoutHandler* handler = new hkTrackerEnumLayoutHandler;
        addHandler("hkEnum", handler);
        handler->removeReference();
    }
}
}   // namespace ns_hkTrackerLayoutCalculator_ctor

// @f4 0x141abe580  Havok/common/base/memory/tracker/layoutcalculator/hkTrackerLayoutCalculator.cpp:115
namespace ns_hkTrackerLayoutCalculator_dtor {
class hkMemoryAllocator;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;  // container heap allocator










template <class Ops, class Allocator>
class hkCachedHashMap
{
public:
	~hkCachedHashMap() throw();
	void* m_elem;
	int m_numElems;
	int m_hashMod;
	uint64_t unk10;
};


template <class V, class Allocator>
class hkStorageStringMap : public hkCachedHashMap<hkStringMapOperations, Allocator>
{
public:
	~hkStorageStringMap() { clear(); }
	void clear() throw();
};


class hkTrackerLayoutCalculator : public hkReferencedObject
{
public:
	virtual ~hkTrackerLayoutCalculator();
	void clear() throw();

	hkMap<unsigned __int64, unsigned __int64> m_map10;                                   // 10
	hkMap<unsigned __int64, unsigned __int64> m_map20;                                   // 20
	hkRefPtr<hkTrackerTypeTreeCache> m_typeCache;                                         // 30
	hkStorageStringMap<hkTrackerLayoutHandler*, hkContainerHeapAllocator> m_handlers;    // 38
	hkMap<unsigned __int64, unsigned __int64> m_map50;                                   // 50
};

// src: PC_PDB_2019 0x141abe580
hkTrackerLayoutCalculator::~hkTrackerLayoutCalculator()
{
	clear();
}
}   // namespace ns_hkTrackerLayoutCalculator_dtor

// @f4 0x141abe760  Havok/common/base/memory/tracker/layoutcalculator/hkTrackerLayoutCalculator.cpp:149
namespace ns_hkTrackerLayoutCalculator_createClassLayout {
class hkTrackerTypeTreeNode {
public:
    int m_type;          // +0x00
    hkSubString m_name;  // +0x08

    static void dumpType(const hkTrackerTypeTreeNode* node, hkOstream& os);
};

class hkTrackerTypeTreeCache {};

class hkTrackerTypeTreeParser {
public:
    static const hkTrackerTypeTreeNode* parseType(const char* name, hkTrackerTypeTreeCache& cache);
};

class hkMemoryTracker {
public:
    struct TypeDefinition {
        hkUint8 m_pad0[0x10];
        hkUint16 m_size;      // +0x10
        hkUint8 m_alignment;  // +0x12
        hkUint8 m_type;       // +0x13
    };

    struct Member {
        hkUint16 m_offset;     // +0x00
        hkUint16 m_dimension;  // +0x02
        hkUint8 m_pad0[4];
        const char* m_typeName;// +0x08
        const char* m_name;    // +0x10
        hkUint8 m_flags;       // +0x18
        hkUint8 m_pad1[7];
    };

    struct ClassDefinition : public TypeDefinition {
        hkUint8 m_pad1[4];
        const Member* m_members;      // +0x18
        const char* m_parentTypeName; // +0x20
        hkUint16 m_numMembers;        // +0x28
        hkUint8 m_isVirtual;          // +0x2a
        signed char m_parentOffset;   // +0x2b
    };

    static hkMemoryTracker& getInstance();
    const TypeDefinition* findTypeDefinition(const hkSubString& name);
    const ClassDefinition* findClassDefinition(const char* name);
};

class hkTrackerTypeLayout : public hkReferencedObject {
public:
    struct Member {
        const hkTrackerTypeTreeNode* m_type; // +0x00
        hkUint16 m_offset;                   // +0x08
        hkUint16 m_dimension;                // +0x0a
        const char* m_name;                  // +0x10
        int m_flags;                         // +0x18
        int m_pad;
    };

    const hkTrackerTypeTreeNode* m_type; // +0x10
    hkArray<Member> m_members;           // +0x18
    hkArray<void*> m_other;              // +0x28
    hkUint8 m_alignment;                 // +0x38
    hkUint16 m_size;                     // +0x3a
    hkUint8 m_isVirtual;                 // +0x3c
    hkUint8 m_isBasic;                   // +0x3d

    hkTrackerTypeLayout(const hkTrackerTypeTreeNode* type, hkUint8 alignment, hkUint16 size)
        : m_type(type), m_alignment(alignment), m_size(size), m_isVirtual(0), m_isBasic(0) {}

    virtual ~hkTrackerTypeLayout();

    void* operator new(size_t sz) {
        return hkMemoryRouter::getInstance().heap().blockAlloc((int)sz);
    }
    void operator delete(void* p) {}
};

class hkTrackerLayoutCalculator {
public:
    hkUint8 m_pad0[0x20];
    hkMapBase<hkUlong, hkUlong> m_missingTypes; // +0x20
    hkTrackerTypeTreeCache* m_typeCache;        // +0x30

    hkTrackerTypeLayout* createClassLayout(const hkTrackerTypeTreeNode* type);
};

hkTrackerTypeLayout* hkTrackerLayoutCalculator::createClassLayout(const hkTrackerTypeTreeNode* type) {
    if (type->m_type != ::hkTrackerTypeTreeNode::TYPE_NAMED && type->m_type != ::hkTrackerTypeTreeNode::TYPE_CLASS) {
        return 0;
    }

    hkMemoryTracker& tracker = hkMemoryTracker::getInstance();
    const hkMemoryTracker::TypeDefinition* def = tracker.findTypeDefinition(type->m_name);
    if (!def) {
        if (!m_missingTypes.isValid(m_missingTypes.findKey((hkUlong)type))) {
            char buffer[256];
            hkOstream stream(buffer, 256, true);
            hkTrackerTypeTreeNode::dumpType(type, stream);
            m_missingTypes.insert(hkContainerHeapAllocator::s_alloc, (hkUlong)type, 1);
        }
        return 0;
    }

    if (def->m_type == 0) {
        return 0;
    }

    hkTrackerTypeLayout* layout = new hkTrackerTypeLayout(type, def->m_alignment, def->m_size);
    if (def->m_type == 2) {
        layout->m_isBasic = 1;
        return layout;
    }

    const hkMemoryTracker::ClassDefinition* cls = (const hkMemoryTracker::ClassDefinition*)def;
    layout->m_isVirtual = (cls->m_isVirtual != 0);

    int baseOffset = 0;
    while (cls) {
        for (int i = 0; i < cls->m_numMembers; ++i) {
            const hkMemoryTracker::Member& m = cls->m_members[i];
            int offset = m.m_offset + baseOffset;
            const hkTrackerTypeTreeNode* mType = hkTrackerTypeTreeParser::parseType(m.m_typeName, *m_typeCache);
            if (mType) {
                hkTrackerTypeLayout::Member& lm = layout->m_members.expandOne();
                int flags = 0;
                if (m.m_flags & 1) {
                    flags |= 1;
                }
                lm.m_type = mType;
                lm.m_name = m.m_name;
                lm.m_offset = (hkUint16)offset;
                lm.m_dimension = m.m_dimension;
                lm.m_flags = flags;
            }
        }
        if (!cls->m_parentTypeName) {
            break;
        }
        baseOffset += cls->m_parentOffset;
        cls = tracker.findClassDefinition(cls->m_parentTypeName);
    }

    return layout;
}
}   // namespace ns_hkTrackerLayoutCalculator_createClassLayout

// @f4 0x141abf710
namespace ns_hkTrackerTypeLayout_dtor {
// src: PC_PDB_2019 0x141abf710



extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;





// One member of a tracked type layout.
class hkTrackerTypeLayout : public hkReferencedObject
{
public:
    struct Member
    {
        const hkTrackerTypeTreeNode* m_type;   // 0x00
        int m_offset;                          // 0x08
        int m_size;                            // 0x0c
        int m_alignment;                       // 0x10
        int m_pad14;                           // 0x14
        const char* m_name;                    // 0x18
    };

    const hkTrackerTypeTreeNode* m_type;      // 0x10
    hkArray<Member> m_members;                // 0x18
    hkArray<char> m_nameBuffer;               // 0x28
    unsigned char m_alignment;                // 0x38
    unsigned short m_size;                    // 0x3a
    bool m_isVirtual;                         // 0x3c
    bool m_fullScan;                          // 0x3d
};

// The calculator keeps its layouts; the object here emits the class's destructor.
static hkTrackerTypeLayout s_layout;
}   // namespace ns_hkTrackerTypeLayout_dtor
