// Functions of Havok/common/serialize/util/xml/hkXmlParser in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include <intrin.h>
#include <new>
#include "havok_base.h"
#include "shared/hkTypeIsClass.h"
#include "shared/hkTypeIsPod.h"
#include "shared/hknpConstraintIdDiscriminant.h"
#include "shared/hknpBodyIdDiscriminant.h"
#include "hknpCollisionTypes.h"

// @f4 0x141943d50  Havok/common/serialize/util/xml/hkXmlParser.cpp:27
namespace ns_hkXmlParser_Characters_canonicalize {
// hkXmlParser::Characters::canonicalize
// src: PC_PDB_2019 0x141943d50

class hkXmlParser {
public:
    enum NodeType { START_ELEMENT, END_ELEMENT, CHARACTERS };

    struct Node : public hkReferencedObject {
        NodeType type;  // 10
    };

    struct Characters : public Node {
        hkResult canonicalize(const char* killChars = 0);

        hkStringPtr text;  // 18
    };

    // Collapses whitespace from src into dst and returns the new length, or -1 on failure.
    static int __cdecl canonicalize(char* dst, const char* src, const char* killChars);
};

hkResult hkXmlParser::Characters::canonicalize(const char* spaceChars)
{
    hkArray<char>::Temp buf;
    buf.setSize(text.getLength() + 1);
    int n = hkXmlParser::canonicalize(buf.begin(), text.cString(), spaceChars);
    if (n != -1) {
        text = buf.begin();
        return HK_SUCCESS;
    }
    return HK_FAILURE;
}
}   // namespace ns_hkXmlParser_Characters_canonicalize

// @f4 0x141943e90  Havok/common/serialize/util/xml/hkXmlParser.cpp:250
#pragma push_macro("HK_FORCE_INLINE")
namespace ns_hkXmlParser_dtor {
// Havok's forced inlining.  src: modding community (Havok headers)
#define HK_FORCE_INLINE __forceinline

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's allocator interface.  src: modding community (Buffout 4 PDB)
class hkMemoryAllocator {
public:
    // Slot order: src: reasoned (blockAlloc is slot 1)
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* block, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* buffer, int numBytes);
};
// hkContainerHeapAllocator::s_alloc  // src: reasoned (the allocator hkArray grows through)
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
// The thread-local slot of the thread's memory router.  src: reasoned
extern unsigned long hkMemoryRouter_s_memoryRouter;
// Stack blocks for n elements, in 128-byte steps.  src: modding community (Havok headers)
template <class T>
HK_FORCE_INLINE T* hkAllocateStack(int n)
{
    return (hkMemoryRouter::getInstance().stack().fastBlockAlloc((n * (int)sizeof(T) + 127) & ~127));
}
template <class T>
HK_FORCE_INLINE void hkDeallocateStack(T* p, int n)
{
    hkMemoryRouter::getInstance().stack().fastBlockFree(p, (n * (int)sizeof(T) + 127) & ~127);
}




template <class T> struct hkIsPodType { typedef hkTypeIsClass type; };

template <typename TYPE, TYPE INVALID_VALUE, typename DISCRIMINANT>
struct hkIsPodType<hkHandle<TYPE, INVALID_VALUE, DISCRIMINANT> > { typedef hkTypeIsPod type; };

// src: modding community (Havok headers)
typedef hkHandle<unsigned int, 0x7fffffff, hknpConstraintIdDiscriminant> hknpConstraintId;






// Reads XML.  src: PC_PDB_2019 0x141943e90 (class, field names and types)
class hkXmlParser : public hkReferencedObject {
public:
    // src: PC_PDB_2019 (bound name)
    virtual ~hkXmlParser();

    // One parsed node.  src: modding community (Buffout 4 PDB); fields not needed here
    struct Node {
        virtual ~Node();
    };

    hkArray<Node*> m_pendingNodes;    // +10
    hkStringPtr m_lastError;          // +20
};

// Deletes the nodes not yet handed out.  src: PC_PDB_2019 0x141943e90
hkXmlParser::~hkXmlParser()
{
    for (int i = 0; i < m_pendingNodes.getSize(); i++) {
        delete m_pendingNodes[i];
    }
}
}   // namespace ns_hkXmlParser_dtor
#pragma pop_macro("HK_FORCE_INLINE")

// @f4 0x141944610  Havok/common/serialize/util/xml/hkXmlParser.cpp:505
namespace ns_hkXmlParser_expandNode {
class hkStreamReader;
class hkIstream : public hkReferencedObject {
public:
  hkIstream(hkStreamReader *);
  virtual ~hkIstream();
  hkStreamReader *m_reader;
  char m_readState[8];
};
template <class T> class hkTree {
public:
  struct Node {
    Node *firstChild, *nextSibling, *parent;
    T value;
    Node(const T &v) : firstChild(0), nextSibling(0), parent(0), value(v) {}
  };
  Node *root;
  void remove(Node *);
  Node *appendChild(Node *parent, const T &v) {
    void *memory =
        hkMemoryRouter::getInstance().heap().blockAlloc(sizeof(Node));
    Node *child = new (memory) Node(v);
    child->parent = parent;
    if (parent) {
      if (parent->firstChild) {
        Node *last = parent->firstChild;
        while (last->nextSibling)
          last = last->nextSibling;
        last->nextSibling = child;
      } else
        parent->firstChild = child;
    } else {
      if (root) {
        Node *last = root;
        while (last->nextSibling)
          last = last->nextSibling;
        last->nextSibling = child;
      } else
        root = child;
    }
    return child;
  }
  void clear() {
    if (root) {
      remove(root);
      root = 0;
    }
  }
};
class hkXmlParser : public hkReferencedObject {
public:
  struct Node : hkReferencedObject {
    enum Type { START = 1, END = 2, TEXT = 3 };
    Type type;
  };
  struct StartElement : Node {
    hkStringPtr name;
  };
  struct EndElement : Node {
    hkStringPtr name;
  };
  typedef hkTree<hkRefPtr<Node>> Tree;
  virtual hkResult nextNode(Node **, hkStreamReader *);
  virtual hkResult expandNode(StartElement *, Tree &, hkStreamReader *);
  char parserState[0x10];
  hkStringPtr error;
};
// src: PC_PDB_2019 0x141944610
hkResult hkXmlParser::expandNode(StartElement *start, Tree &tree,
                                 hkStreamReader *reader) {
  hkIstream is(reader);
  tree.clear();
  Tree::Node *parent = tree.appendChild(0, start);
  Node *node = 0;
  while (nextNode(&node, reader) == HK_SUCCESS) {
    if (!node)
      return HK_SUCCESS;
    switch (node->type) {
    case Node::START:
      parent = tree.appendChild(parent, node);
      node->removeReference();
      node = 0;
      break;
    case Node::END: {
      Node *opening = parent->value.val();
      EndElement *closing = static_cast<EndElement *>(node);
      if (opening->type == Node::START) {
        StartElement *element = static_cast<StartElement *>(opening);
        if (element->name != closing->name.cString()) {
          error.printf("Expected tag to end '%s' but got '%s'",
                       element->name.cString(), closing->name.cString());
          return HK_FAILURE;
        }
      }
      if (opening->type != Node::START) {
        error.printf("Unexpected end tag '%s'", closing->name.cString());
        return HK_FAILURE;
      }
      parent = parent->parent;
      delete node;
      if (!parent)
        return HK_SUCCESS;
      break;
    }
    case Node::TEXT:
      tree.appendChild(parent, node);
      node->removeReference();
      node = 0;
      break;
    }
  }
  if (parent) {
    Node *opening = parent->value.val();
    StartElement *element =
        opening->type == Node::START ? static_cast<StartElement *>(opening) : 0;
    error.printf("Missing closing tag of '%s'", element->name.cString());
  }
  return HK_FAILURE;
}
}   // namespace ns_hkXmlParser_expandNode

// @f4 0x141944d80  Havok/common/serialize/util/xml/hkXmlParser.cpp:198
const char* eatWhite(const char* s);

struct AttrPair {
    hkStringPtr m_name;
    hkStringPtr m_value;
};

static inline bool isWhite(char c) {
    return (c == ' ') || (c == '\t') || (c == '\n') || (c == '\r');
}

hkResult parseAttributes(const char* s, hkArray<AttrPair>& attrs) {
    for (s = eatWhite(s); *s != '\0'; s = eatWhite(s + 1)) {
        AttrPair attr;
        const char* nameStart = s;
        while (!isWhite(*s) && *s != '=') {
            if (*s++ == '\0') {
                return HK_FAILURE;
            }
        }
        attr.m_name.set(nameStart, (int)(s - nameStart));
        s = eatWhite(s);
        if (*s != '=') {
            return HK_FAILURE;
        }
        s = eatWhite(s + 1);
        if (*s != '"') {
            return HK_FAILURE;
        }
        s++;
        const char* valStart = s;
        while (*s != '"') {
            if (*s++ == '\0') {
                return HK_FAILURE;
            }
        }
        attr.m_value.set(valStart, (int)(s - valStart));
        attrs.pushBack(attr);
    }
    return HK_SUCCESS;
}

// @f4 0x141945570  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hkXmlParser_Attribute_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x141945570
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void blockAlloc();
	virtual void blockFree();
	virtual void bufAlloc();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;


namespace hkXmlParser
{
	struct Attribute
	{
	public:
		hkStringPtr m_name;
		hkStringPtr m_value;

		~Attribute() {}
	};
}

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray();
	void clearAndDeallocate();
};

// src: PC_PDB_2019 0x141945570
template <typename T, typename A>
hkArray<T, A>::~hkArray()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

// src: PC_PDB_2019 0x141945570
template <typename T, typename A>
void hkArray<T, A>::clearAndDeallocate()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

template hkArray<hkXmlParser::Attribute, hkContainerHeapAllocator>::~hkArray();
}   // namespace ns_hkArray_hkXmlParser_Attribute_hkContainerHeapAllocator_dtor

// @f4 0x141945e80  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkXmlParser_Attribute_clearAndDeallocate {
// src: PC_PDB_2019 0x141945e80
class hkMemoryAllocator
{
public:
	virtual void Unknown00();
	virtual void blockAlloc();
	virtual void blockFree();
	virtual void bufAlloc();
	virtual void Free(void* p, int numBytes);
};


namespace hkXmlParser
{
	struct Attribute
	{
		hkStringPtr m_name;
		hkStringPtr m_value;

		~Attribute() {}
	};
}

template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void _clearAndDeallocate(hkMemoryAllocator& alloc);
};

// src: PC_PDB_2019 0x141945e80
template <typename T>
void hkArrayBase<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

template class hkArrayBase<hkXmlParser::Attribute>;
}   // namespace ns_hkArrayBase_hkXmlParser_Attribute_clearAndDeallocate

// @f4 0x141946120  Havok/common/base/container/array/hkarray.inl:90
namespace ns_hkArrayBase_hkXmlParser_Attribute_clear {

namespace hkArrayUtil
{
    template<typename T>
    inline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
        {
            t[i].~T();
        }
    }
}

template<typename T>
class hkArrayBase
{
public:
    // src: PC_PDB_2019 0x141946120
    void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

namespace hkXmlParser { struct Attribute
{
    hkStringPtr m_string00;
    hkStringPtr m_string08;
};
}

template void hkArrayBase<hkXmlParser::Attribute>::clear();
}   // namespace ns_hkArrayBase_hkXmlParser_Attribute_clear

// @f4 0x141946210  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hkXmlParser {
// src: PC_PDB_2019 0x141946210
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void blockAlloc();
	virtual void blockFree();
	virtual void bufAlloc();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;


namespace hkXmlParser
{
	struct Attribute
	{
	public:
		hkStringPtr m_name;
		hkStringPtr m_value;

		~Attribute() {}
	};
}

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray();
	void clearAndDeallocate();
};

// src: PC_PDB_2019 0x141946210
template <typename T, typename A>
hkArray<T, A>::~hkArray()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

// src: PC_PDB_2019 0x141946210
template <typename T, typename A>
void hkArray<T, A>::clearAndDeallocate()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

template void hkArray<hkXmlParser::Attribute, hkContainerHeapAllocator>::clearAndDeallocate();
}   // namespace ns_hkArray_clearAndDeallocate_hkXmlParser

// @f4 0x141946390  Havok/common/base/container/array/hkarray.h:345
namespace ns_hkArray_hkXmlParser_Attribute_hkContainerHeapAllocator_pushBack {
class hkMemoryAllocator { public: virtual ~hkMemoryAllocator(); };
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

class hkArrayUtil {
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* arr, int elemSize);
};



struct hkXmlParser {
    struct Attribute {
        static void* operator new(size_t, void* p) { return p; }
        static void operator delete(void*, void*) {}
        Attribute(const Attribute& o) : name(o.name), value(o.value) {}
        hkStringPtr name;
        hkStringPtr value;
    };
};


template <typename T, typename A>
class hkArray : public hkArrayBase<T> {
public:
    void pushBack(const T& e);
};

// src: PC_PDB_2019 0x141946390
template <>
void hkArray<hkXmlParser::Attribute, hkContainerHeapAllocator>::pushBack(const hkXmlParser::Attribute& e)
{
    if (m_size == (m_capacityAndFlags & 0x3fffffff))
        hkArrayUtil::_reserveMore(hkContainerHeapAllocator_s_alloc, this, sizeof(hkXmlParser::Attribute));
    new (m_data + m_size) hkXmlParser::Attribute(e);
    m_size++;
}
}   // namespace ns_hkArray_hkXmlParser_Attribute_hkContainerHeapAllocator_pushBack
