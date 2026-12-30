// Functions of Havok/common/serialize/tagfile/xml/hkXmlTagfileWriter in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <new>
#include <xmmintrin.h>
#include <intrin.h>
#include "shared/hkDataObject.h"
#include "shared/hkDataObject_Handle.h"
#include "shared/hkDataClass.h"
#include "shared/hkStringMapOperations.h"
#include "shared/hkCachedHashMap.h"
#include "types/hkDataObjectImpl.h"
#include "types/hkDataClassImpl.h"
#include "types/hkDataWorld.h"
#include "types/hkFloatParseUtil.h"

// @f4 0x1417f0bb0  Havok/common/serialize/tagfile/xml/hkXmlTagfileWriter.cpp:732
namespace ns_hkXmlTagfileWriter_save {
// src: PC_PDB_2019 0x1417f0bb0



class hkTagfileWriter : public hkReferencedObject
{
public:
    class AddDataObjectListener : public hkReferencedObject
    {
    };

    struct Options
    {
        hkBool m_verbose;
        hkBool m_exact;
        hkBool m_writeSerializeIgnored;
        hkArray<unsigned short, hkContainerHeapAllocator> m_truePredicates;
    };

    virtual hkResult save(hkDataObject const& obj, hkStreamWriter* stream, AddDataObjectListener* userListener, Options const& options) = 0;
};

class hkXmlTagfileWriter : public hkTagfileWriter
{
public:
    virtual hkResult save(hkDataObject const& obj, hkStreamWriter* stream, AddDataObjectListener* userListener, Options const& options);
};

namespace
{
    struct SeenObjects;
    struct Context;
}

extern "C" void SeenObjects_ctor(SeenObjects* self, hkTagfileWriter::AddDataObjectListener* userListener);
extern "C" void SeenObjects_dtor(SeenObjects* self);
extern "C" void SeenObjects_scanObject(SeenObjects* self, hkDataObject const& obj);
extern "C" void Context_writeFile(Context* self, hkDataObject const& obj, hkStreamWriter* stream);

namespace
{
    struct Indent
    {
        Indent() : m_step(2), m_char(' ')
        {
            m_buf.pushBack('\0');
            m_buf.popBack();
        }

        hkArray<char, hkContainerHeapAllocator> m_buf;
        int m_step;
        char m_char;
    };

    struct SeenObjects
    {
        SeenObjects(hkTagfileWriter::AddDataObjectListener* userListener)
        {
            SeenObjects_ctor(this, userListener);
        }
        ~SeenObjects()
        {
            SeenObjects_dtor(this);
        }

        void* m_handleElem;
        int m_handleNumElems;
        int m_handleHashMod;
        void* m_pendingData;
        int m_pendingSize;
        int m_pendingCap;
        hkTagfileWriter::AddDataObjectListener* m_userListener;
        void* m_objectsData;
        int m_objectsSize;
        int m_objectsCap;
        void* m_typesData;
        int m_typesSize;
        int m_typesCap;
        void* m_nameMapElem;
        int m_nameMapNumElems;
        int m_nameMapHashMod;
        bool m_nameMapOps;
    };

    struct Context
    {
        Context(hkTagfileWriter::AddDataObjectListener* userListener, hkTagfileWriter::Options const& options)
            : m_seen(userListener)
            , m_options(&options)
        {
        }

        void writeFile(hkDataObject const& obj, hkStreamWriter* stream)
        {
            Context_writeFile(this, obj, stream);
        }

        Indent m_indent;
        SeenObjects m_seen;
        hkTagfileWriter::Options const* m_options;
    };
}

hkResult hkXmlTagfileWriter::save(hkDataObject const& obj, hkStreamWriter* stream, hkTagfileWriter::AddDataObjectListener* userListener, hkTagfileWriter::Options const& options)
{
    Context context(userListener, options);
    SeenObjects_scanObject(&context.m_seen, obj);
    context.writeFile(obj, stream);
    stream->flush();
    return hkResult(stream->isOk() ? HK_SUCCESS : HK_FAILURE);
}
}   // namespace ns_hkXmlTagfileWriter_save

// @f4 0x1417f1d00  Havok/common/serialize/tagfile/xml/hkXmlTagfileWriter.cpp:388
namespace ns_Context_ctor {
// src: PC_PDB_2019 0x1417f1d00
// `anonymous namespace'::Context::Context (Havok/Common/Serialize/Tagfile/Xml/hkXmlTagfileWriter.cpp): the XML tagfile
// writer's state: an empty, null-terminated indent prefix (two spaces per level), the seen-object tracker and the options.

// src: PC_PDB_2019 (hkTagfileWriter, reduced)
class hkTagfileWriter
{
public:
    class AddDataObjectListener;
    struct Options;
};

namespace
{
    // src: PC_PDB_2019 (`anonymous namespace'::SeenObjects, built by its own constructor)
    struct SeenObjects
    {
        void* m_storage[12];   // 18..78
    };
}

// `anonymous namespace'::SeenObjects::SeenObjects(hkTagfileWriter::AddDataObjectListener* listener)
void SeenObjects_ctor(SeenObjects* seen, hkTagfileWriter::AddDataObjectListener* listener);

namespace
{
    class Context
    {
    public:
        Context(hkTagfileWriter::AddDataObjectListener* listener, const hkTagfileWriter::Options& options);

        hkArray<char> m_indent;                        // 00
        int m_indentStep;                              // 10
        char m_indentChar;                             // 14
        SeenObjects m_seen;                            // 18
        const hkTagfileWriter::Options* m_options;     // 78
    };

    Context::Context(hkTagfileWriter::AddDataObjectListener* listener, const hkTagfileWriter::Options& options)
        : m_indentStep(2), m_indentChar(' ')
    {
        m_indent.pushBack(0);
        m_indent.popBack();
        SeenObjects_ctor(&m_seen, listener);
        m_options = &options;
    }
}
}   // namespace ns_Context_ctor

// @f4 0x1417f1df0  Havok/common/serialize/tagfile/xml/hkXmlTagfileWriter.cpp:189
namespace ns_SeenObjects_ctor {
class hkTagfileWriter
{
public:
    class AddDataObjectListener;
};




struct Handle
{
    void* m_p0;
    void* m_p1;
};
template <typename T> struct MapOperations {};

template <typename KEY, typename VAL, typename OPS>
class MapBase
{
public:
    MapBase() : m_elem(0), m_numElems(0), m_hashMod(-1) {}

    void* m_elem;
    int m_numElems;
    int m_hashMod;
};

unsigned int hkMapBase_hkDataObject_Handle_int_HandleOps_insert(MapBase<Handle, int, MapOperations<Handle> >*, hkMemoryAllocator&, Handle, int);

namespace
{
    struct SeenObjects
    {
        SeenObjects(hkTagfileWriter::AddDataObjectListener* listener);

        MapBase<Handle, int, MapOperations<Handle> > m_objectIndex;
        hkArray<Handle, hkContainerHeapAllocator> m_handles;
        hkTagfileWriter::AddDataObjectListener* m_listener;
        hkArray<hkDataObject*, hkContainerHeapAllocator> m_objects;
        hkArray<hkDataClass*, hkContainerHeapAllocator> m_classes;
        hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator> m_classIndex;
    };
}

// src: PC_PDB_2019 0x1417f1df0
SeenObjects::SeenObjects(hkTagfileWriter::AddDataObjectListener* listener)
    : m_listener(listener), m_classIndex(hkStringMapOperations())
{
    Handle null = { 0, 0 };
    m_handles.pushBack(null);
    hkMapBase_hkDataObject_Handle_int_HandleOps_insert(&m_objectIndex, hkContainerHeapAllocator::s_alloc, null, 0);
}
}   // namespace ns_SeenObjects_ctor

// @f4 0x1417f2570  Havok/common/serialize/tagfile/xml/hkXmlTagfileWriter.cpp:309
namespace ns_SeenObjects_addClass {

template <typename Ops, typename Alloc = hkContainerHeapAllocator>
class hkCachedHashMap {
public:
    hkUint8 m_pad[0x18];
    hkUlong getWithDefault(hkUlong key, hkUlong def) const;
    void insert(hkUlong key, hkUlong val);
};

class hkTypeManager {
public:
    struct Type {
        int m_subType;
        Type* findTerminal();
    };
};

extern "C" const char* hkTypeManager_Type_getTypeName(hkTypeManager::Type* t);

struct hkDataClass_MemberInfo {
    const char* m_name;
    const char* m_owner;
    hkTypeManager::Type* m_type;
    const void* m_defaultVal;

    hkDataClass_MemberInfo() : m_name(0), m_owner(0), m_type(0), m_defaultVal(0) {}
};




class hkDataClass {
public:
    hkDataClassImpl* m_impl;
    hkDataClass(hkDataClassImpl* impl) : m_impl(impl) {}
    void getAllDeclaredMemberInfo(hkArrayBase<hkDataClass_MemberInfo>& out) const;
};

class TagfileCollector {
public:
    hkUint8 m_pad0[0x38];
    hkArray<hkDataClass> m_classes; // +0x38
    hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator> m_classMap; // +0x48

    void collectClass(const hkDataClass& klass);
};

void TagfileCollector::collectClass(const hkDataClass& k) {
    if ((int)m_classMap.getWithDefault((hkUlong)k.m_impl->getName(), (hkUlong)-1) != -1) {
        return;
    }

    if (k.m_impl->getParent()) {
        hkDataClass parent(k.m_impl->getParent());
        collectClass(parent);
    }

    m_classMap.insert((hkUlong)k.m_impl->getName(), (hkUlong)m_classes.getSize());
    m_classes.pushBack(k);

    hkArray<hkDataClass_MemberInfo, hkContainerTempAllocator> minfos;
    minfos.setSize(k.m_impl->getNumDeclaredMembers());
    k.getAllDeclaredMemberInfo(minfos);

    for (int i = 0; i < minfos.getSize(); ++i) {
        hkTypeManager::Type* term = minfos[i].m_type->findTerminal();
        if (term->m_subType == 6) {
            hkDataClass c(k.m_impl->getWorld()->findClass(hkTypeManager_Type_getTypeName(term)));
            collectClass(c);
        }
    }
}
}   // namespace ns_SeenObjects_addClass

// @f4 0x1417f27a0  Havok/common/serialize/tagfile/xml/hkXmlTagfileWriter.cpp:293
namespace ns_SeenObjects_callListenerAndCache {
// src: Havok SDK (hkDataObject.h): identifies a data object
struct hkDataObject_Handle {
    hkDataObject_Handle() : p0(0), p1(0) {}
    bool operator==(const hkDataObject_Handle& o) const { return o.p0 == p0 && o.p1 == p1; }
    bool operator!=(const hkDataObject_Handle& o) const { return !(*this == o); }

    void* p0;
    void* p1;
};


class hkDataClass {
public:
    hkDataClass(hkDataClassImpl* impl) : m_impl(impl) {}

    hkDataClassImpl* m_impl;
};

// src: Havok SDK (hkDataObjectImpl.h)
class hkDataRefCounted {
public:
    virtual ~hkDataRefCounted() {}

    void addReference() const { ++m_count; }
    void removeReference() const
    {
        if (--m_count == 0)
            delete this;
    }
    void addExternalReference() const
    {
        ++m_externalCount;
        addReference();
    }
    void removeExternalReference() const
    {
        --m_externalCount;
        removeReference();
    }

    mutable uint16_t m_externalCount;
    uint16_t m_memSize;
    mutable int m_count;
};

class hkDataObjectImpl : public hkDataRefCounted {
public:
    virtual hkDataObject_Handle getHandle() const = 0;
    virtual hkDataClassImpl* getClass() const = 0;
};

class hkDataObject {
public:
    hkDataObject(hkDataObjectImpl* impl = 0) : m_impl(impl)
    {
        if (m_impl)
            m_impl->addExternalReference();
    }
    hkDataObject(const hkDataObject& o) : m_impl(o.m_impl)
    {
        if (m_impl)
            m_impl->addExternalReference();
    }
    ~hkDataObject()
    {
        if (m_impl)
            m_impl->removeExternalReference();
    }
    hkDataObject& operator=(const hkDataObject& o)
    {
        if (o.m_impl)
            o.m_impl->addExternalReference();
        if (m_impl)
            m_impl->removeExternalReference();
        m_impl = o.m_impl;
        return *this;
    }
    bool isNull() const { return m_impl == 0; }
    hkDataObject_Handle getHandle() const
    {
        hkDataObject_Handle h;
        return m_impl ? m_impl->getHandle() : h;
    }
    hkDataObjectImpl* getImplementation() const { return m_impl; }
    hkDataClass getClass() const { return m_impl->getClass(); }

    hkDataObjectImpl* m_impl;
};

namespace {

struct HandleOps;

// src: Havok SDK (hkMapBase<hkDataObject_Handle, int, HandleOps>), the members this function needs
class HandleIndexMap {
public:
    void* m_elem;
    int m_numElems;
    int m_hashMod;
};

class SeenObjects;

}  // namespace

// src: Havok SDK (hkTagfileWriter::AddDataObjectListener): lets the caller replace objects as they are written
class AddDataObjectListener {
public:
    virtual ~AddDataObjectListener();
    virtual void Unknown01();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual hkDataObject addDataObjectCallback(const hkDataObject& object) = 0;
};

namespace {

// Collects every object reachable from the root, with its index, before the XML is written.
class SeenObjects {
public:
    hkDataObject callListenerAndCache(const hkDataObject& object);

    HandleIndexMap m_indexFromHandle;
    hkArray<hkDataObject_Handle> m_objects;
    AddDataObjectListener* m_listener;
    hkArray<hkDataObject> m_cachedObjects;
};

// Lets the listener replace an object; a replacement is kept alive in m_cachedObjects.
// src: PC_PDB_2019 0x1417f27a0
hkDataObject SeenObjects::callListenerAndCache(const hkDataObject& object)
{
    if (m_listener) {
        hkDataObject newObject = m_listener->addDataObjectCallback(object);
        if (object.getHandle() != newObject.getHandle()) {
            m_cachedObjects.expandOne() = newObject;
            return newObject;
        }
    }
    return object;
}

}  // namespace
}   // namespace ns_SeenObjects_callListenerAndCache

// @f4 0x1417f38b0  Havok/common/serialize/tagfile/xml/hkXmlTagfileWriter.cpp:231
namespace ns_SeenObjects_scanObjectMembers {
class hkTypeManager {
public:
    struct Type {
        int m_subType;
        int m_pad4;
        Type* m_parent;

        Type* findTerminal();
    };
};

class hkDataRefCounted {
public:
    virtual ~hkDataRefCounted();
    hkUint16 m_externalCount;
    hkUint16 m_padA;
    int m_count;

    __forceinline void addExternalReference() {
        ++m_externalCount;
        ++m_count;
    }

    __forceinline void removeExternalReference() {
        --m_externalCount;
        if (--m_count == 0) {
            delete this;
        }
    }
};

class hkDataObjectImpl;

class hkDataArrayImpl : public hkDataRefCounted {
public:
    virtual void getType();
    virtual void clear();
    virtual void reserve();
    virtual void setSize();
    virtual int getSize() const;
    virtual void getClass();
    virtual void getWorld();
    virtual void asStridedBasicArray();
    virtual void getUnderlyingIntegerSize();
    virtual void swizzleObjectMember();
    virtual void asVec();
    virtual void setVec();
    virtual void asString();
    virtual void setString();
    virtual void asReal();
    virtual void setReal();
    virtual void asInt();
    virtual void setInt();
    virtual void asInt64();
    virtual void setInt64();
    virtual hkDataObjectImpl* asObject(int idx) const;
};

class hkDataObject_Value;

class hkDataObjectImpl : public hkDataRefCounted {
public:
    virtual void getHandle();
    virtual void getClass();
    virtual void accessByName();
    virtual void hasMember();
    virtual int getMemberIterator() const;
    virtual int isValid(int it) const;
    virtual int getNextMember(int it) const;
    virtual void getMemberName();
    virtual void getMemberValue(hkDataObject_Value& out, int it) const;
    virtual hkDataArrayImpl* asArray(void* handle) const;
    virtual void asString();
    virtual void asInt();
    virtual hkDataObjectImpl* asObject(void* handle) const;
};

class hkDataObject_Value {
public:
    hkDataObjectImpl* m_impl;
    void* m_handle;

    hkTypeManager::Type* getType() const;
};

class hkDataObject {
public:
    hkDataObjectImpl* m_impl;

    __forceinline hkDataObject(hkDataObjectImpl* impl) : m_impl(impl) {
        if (m_impl) {
            m_impl->addExternalReference();
        }
    }
    __forceinline ~hkDataObject() {
        if (m_impl) {
            m_impl->removeExternalReference();
        }
    }
};

class hkDataArray {
public:
    hkDataArrayImpl* m_impl;

    __forceinline hkDataArray(hkDataArrayImpl* impl) : m_impl(impl) {
        if (m_impl) {
            m_impl->addExternalReference();
        }
    }
    __forceinline ~hkDataArray() {
        if (m_impl) {
            m_impl->removeExternalReference();
        }
    }
};

extern "C" void SeenObjects_scanObject(void* self, const hkDataObject& obj);

struct XmlCollector {
    void collect(const hkDataObject& obj);
};

void XmlCollector::collect(const hkDataObject& obj) {
    for (int it = obj.m_impl->getMemberIterator();
         obj.m_impl->isValid(it);
         it = obj.m_impl->getNextMember(it))
    {
        hkDataObject_Value value;
        obj.m_impl->getMemberValue(value, it);
        hkTypeManager::Type* t = value.getType();
        if (t->findTerminal()->m_subType == 6) {
            switch (t->m_subType) {
                case 8:
                case 9: {
                    hkTypeManager::Type* elem = t->m_parent;
                    if (elem->m_subType == 7 && elem->m_parent->m_subType == 6) {
                        hkDataArray arr(value.m_impl->asArray(value.m_handle));
                        int n = arr.m_impl->getSize();
                        for (int i = 0; i < n; ++i) {
                            hkDataObject elemObj(arr.m_impl->asObject(i));
                            SeenObjects_scanObject(this, elemObj);
                        }
                    } else if (elem->m_subType == 6) {
                        hkDataArray arr(value.m_impl->asArray(value.m_handle));
                        int n = arr.m_impl->getSize();
                        for (int i = 0; i < n; ++i) {
                            hkDataObject elemObj(arr.m_impl->asObject(i));
                            collect(elemObj);
                        }
                    }
                    break;
                }
                case 7: {
                    hkDataObject subObj(value.m_impl->asObject(value.m_handle));
                    SeenObjects_scanObject(this, subObj);
                    break;
                }
                case 6: {
                    hkDataObject subObj(value.m_impl->asObject(value.m_handle));
                    collect(subObj);
                    break;
                }
            }
        }
    }
}
}   // namespace ns_SeenObjects_scanObjectMembers

// @f4 0x1417f3eb0  Havok/common/serialize/tagfile/xml/hkXmlTagfileWriter.cpp:392
namespace ns_Context_writeClass {
struct Type {
  int subType;
  Type *parent;
  int tupleSize;
  bool isVector() const {
    return parent->subType == 3 && (tupleSize == 4 || tupleSize == 8 ||
                                    tupleSize == 12 || tupleSize == 16);
  }
  int getTupleSize();
  Type *findTerminal();
  const char *getTypeName();
};
extern const char *nameFromType(Type *);
struct MemberInfo {
  const char *name;
  void *owner;
  Type *type;
  const void *value;
  MemberInfo() : name(0), owner(0), type(0), value(0) {}
};
class hkDataClass {
public:
  struct Impl {
    virtual ~Impl();
    virtual void removeReference();
    virtual const char *getName() const;
    virtual int getVersion() const;
    virtual Impl *getParent() const;
    virtual void getWorld() const;
    virtual int getNumDeclaredMembers() const;
  } *impl;
  void getAllDeclaredMemberInfo(hkArrayBase<MemberInfo> &) const;
};
struct Context {
  hkArray<char> text;
  int spaces;
  void push();
  void pop() {
    text[text.getSize() - spaces] = 0;
    text.setSize(text.getSize() - spaces);
  }
};
extern const char str_empty_56[], str_empty_57[], str_s_class[];
void Context_writeClass(Context &indent, const hkDataClass &k,
                   hkOstream &os) {
  k.impl->getVersion();
  int version = k.impl->getVersion();
  const char *name = k.impl->getName();
  os.printf("%s<class name=\"%s\" version=\"%i\"", indent.text.begin(),
                name, version);
  if (k.impl->getParent())
    os.printf(" parent=\"%s\"", k.impl->getParent()->getName());
  os.printf(str_empty_56);
  indent.push();
  hkArray<MemberInfo, hkContainerTempAllocator> minfos;
  minfos.setSize(k.impl->getNumDeclaredMembers());
  k.getAllDeclaredMemberInfo(minfos);
  for (int i = 0; i < minfos.getSize(); ++i) {
    const MemberInfo &member = minfos[i];
    Type *type = member.type;
    hkBool array = false;
    int count = 0;
    if (type->subType == 8) {
      array = true;
      type = type->parent;
    } else if (type->subType == 9 && !type->isVector()) {
      count = type->getTupleSize();
      type = type->parent;
    }
    const char *prefix = indent.text.begin();
    const char *name = nameFromType(type);
    os.printf("%s<member name=\"%s\" type=\"%s\"", prefix, member.name,
                  name);
    if (array)
      os.printf(" array=\"true\"");
    if (count)
      os.printf(" count=\"%i\"", count);
    Type *terminal = type->findTerminal();
    if (terminal->subType == 6)
      os.printf(" class=\"%s\"", terminal->getTypeName());
    os.printf(str_empty_57);
  }
  indent.pop();
  os.printf(str_s_class, indent.text.begin());
}
}   // namespace ns_Context_writeClass

// @f4 0x1417f41e0  Havok/common/serialize/tagfile/xml/hkXmlTagfileWriter.cpp:684
namespace ns_Context_writeFile {
class hkDataWorld;


class hkDataRefCounted
{
public:
    virtual ~hkDataRefCounted();
    // @f4-second-body 0x141504b20
    void removeReference() const
    {
        if (--uiUnknown0C == 0)
        {
            delete this;
        }
    }

    // @f4-second-body 0x141504b00
    void removeExternalReference() const
    {
        --uiUnknown08;
        removeReference();
    }

    mutable hkUint16 uiUnknown08; // meaning unknown
    mutable int uiUnknown0C; // meaning unknown
};

class hkDataClassImpl : public hkDataRefCounted
{
public:
    virtual hkDataWorld* UnknownVirtual08() const;
    virtual const char* getName() const;
};

class hkDataObjectImpl : public hkDataRefCounted
{
public:
    virtual hkDataObject_Handle getHandle() const;
    virtual const hkDataClassImpl* getClass() const;
};


class hkDataObject
{
public:
    ~hkDataObject()
    {
        if (m_impl)
        {
            m_impl->removeExternalReference();
        }
    }

    // @f4-second-body 0x1415046e0
    const hkDataObject_Handle getHandle() const
    {
        const hkDataObject_Handle empty = { 0, 0 };
        return m_impl ? m_impl->getHandle() : empty;
    }

    hkDataObjectImpl* m_impl;
};

class hkDataWorld : public hkBaseObject
{
public:
    virtual void UnknownVirtual10();
    virtual void UnknownVirtual18();
    virtual void UnknownVirtual20();
    virtual void UnknownVirtual28();
    virtual void UnknownVirtual30();
    virtual void UnknownVirtual38();
    virtual void UnknownVirtual40();
    virtual void UnknownVirtual48();
    virtual void UnknownVirtual50();
    virtual hkDataObject findObject(const hkDataObject_Handle& handle) const;
};

class hkContentPredicate
{
public:
    enum PredicateIdEnum {};

    static hkContentPredicate* findPredicate(hkEnum<PredicateIdEnum, hkUint16> id);

    hkEnum<PredicateIdEnum, hkUint16> uiUnknown00; // meaning unknown

    const char* uiUnknown08; // meaning unknown
};

class hkTagfileWriter
{
public:
    class AddDataObjectListener;
    struct Options
    {
        hkBool uiUnknown00; // meaning unknown
        hkBool uiUnknown01; // meaning unknown
        hkArray<hkEnum<hkContentPredicate::PredicateIdEnum, hkUint16>> uiUnknown08; // meaning unknown
    };
};


template <typename Operations, typename Allocator>
class hkCachedHashMap
{
    void* uiUnknown00; // meaning unknown
    int uiUnknown08; // meaning unknown
    int uiUnknown0C; // meaning unknown
    Operations uiUnknown10; // meaning unknown
};

namespace
{
    struct HandleOps;

    struct Indenter
    {
        void push();
        // @f4-second-body 0x1417f31d0
        void pop()
        {
            m_buf[m_buf.getSize() - uiUnknown10] = 0;
            m_buf.setSize(m_buf.getSize() - uiUnknown10);
        }

        hkArray<char> m_buf; // meaning unknown
        int uiUnknown10; // meaning unknown
        char uiUnknown14; // meaning unknown
    };

    struct SeenObjects
    {
        hkMap<hkDataObject_Handle, int, HandleOps> uiUnknown00; // meaning unknown
        hkArray<hkDataObject_Handle> uiUnknown10; // meaning unknown
        hkTagfileWriter::AddDataObjectListener* uiUnknown20; // meaning unknown
        hkArray<hkDataObject> uiUnknown28; // meaning unknown
        hkArray<hkDataClass> uiUnknown38; // meaning unknown
        hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator> uiUnknown48; // meaning unknown
    };

    class Context : public Indenter
    {
    public:
        void writeClass(const hkDataClass& klass, hkOstream& os);
        void writeObjectMembers(const hkDataObject& obj, hkOstream& os);
        void writeFile(const hkDataObject& topObj, hkStreamWriter* stream);

        SeenObjects uiUnknown18; // meaning unknown
        const hkTagfileWriter::Options* uiUnknown78; // meaning unknown
    };
}

// src: PC_PDB_2019 0x1417f41e0
void Context::writeFile(const hkDataObject& topObj, hkStreamWriter* stream)
{
    hkOstream os(stream);
    os.printf("<?xml version=\"1.0\" encoding=\"ascii\"?>");
    os.printf("\n<hktagfile version=\"%d\" sdkversion=\"%s\" maxpredicate=\"%d\" predicates=\"", 2, "hk_2014.1.0-r1", 21);
    for (const hkEnum<hkContentPredicate::PredicateIdEnum, hkUint16>* it = uiUnknown78->uiUnknown08.begin();
         it != uiUnknown78->uiUnknown08.end(); ++it)
    {
        os.printf("%d%s", int(*it), (it + 1 != uiUnknown78->uiUnknown08.end()) ? "," : "");
    }
    os.printf("\">\n");
    os.printf("<!-- ");
    for (const hkEnum<hkContentPredicate::PredicateIdEnum, hkUint16>* it = uiUnknown78->uiUnknown08.begin();
         it != uiUnknown78->uiUnknown08.end(); ++it)
    {
        os.printf("%s, ", hkContentPredicate::findPredicate(*it)->uiUnknown08);
    }
    os.printf("-->\n");

    push();
    for (int i = 0; i < uiUnknown18.uiUnknown38.getSize(); ++i)
    {
        writeClass(uiUnknown18.uiUnknown38[i], os);
    }

    hkDataWorld* world = topObj.m_impl->getClass()->UnknownVirtual08();
    for (int i = 1; i < uiUnknown18.uiUnknown10.getSize(); ++i)
    {
        hkDataObject obj = world->findObject(uiUnknown18.uiUnknown10[i]);
        const hkDataObject_Handle handle = obj.getHandle();
        struct ImplWrap { hkDataObjectImpl* p; } impl = { obj.m_impl };
        const int id = uiUnknown18.uiUnknown00.getWithDefault(handle, -1);
        const char* const className = impl.p->getClass()->getName();
        os.printf("\n%s<object id=\"#%04i\" type=\"%s\">", m_buf.begin(), id, className);
        writeObjectMembers(obj, os);
        os.printf("\n%s</object>", m_buf.begin());
    }
    pop();
    os.printf("\n</hktagfile>\n");
}
}   // namespace ns_Context_writeFile

// @f4 0x1417f4540  Havok/common/serialize/tagfile/xml/hkXmlTagfileWriter.cpp:457
struct XmlWriterOptions { bool verbose,writeFloatsAsHex; };
class Context { public: void writeFloat(hkOstream&,float); };
// src: PC_PDB_2019 0x1417f4540
void Context::writeFloat(hkOstream& os,float r) {
    hkStringBuf s;
    const XmlWriterOptions*const* options=reinterpret_cast<const XmlWriterOptions*const*>(reinterpret_cast<const char*>(this)+0x78);
    if ((*options)->writeFloatsAsHex) {
        unsigned bits;
        memcpy(&bits,&r,sizeof(bits));
        s.printf("x%08x",bits);
        if ((*options)->verbose) {
            hkStringBuf b;
            hkFloatParseUtil::calcFloatTextWithPoint(r,b);
            s.append(" <!-- ");
            s.append(b.cString());
            s.append(" -->");
        }
    } else hkFloatParseUtil::calcFloatTextWithPoint(r,s);
    os.write(s.cString(),s.getLength());
}

// @f4 0x1417f4790  Havok/common/serialize/tagfile/xml/hkXmlTagfileWriter.cpp:632
namespace ns_Context_writeObjectMembers {
class hkTypeManager {
public:
    struct Type {
        int m_subType;      // +0x00
        int m_pad4;
        Type* m_parent;     // +0x08
        int m_extra;        // +0x10
    };
};

class hkDataArrayImpl {
public:
    virtual ~hkDataArrayImpl();
    virtual void getType();
    virtual void clear();
    virtual void reserve();
    virtual void setSize();
    virtual int getSize() const; // +0x28

    hkUint16 m_externalCount; // +0x08
    hkUint16 m_padA;
    int m_count;              // +0x0c

    void addReference() { ++m_externalCount; ++m_count; }
    void removeReference() {
        --m_externalCount;
        if (--m_count == 0) {
            delete this;
        }
    }
};

class hkDataArray {
public:
    hkDataArrayImpl* m_impl;
    hkDataArray(hkDataArrayImpl* impl) : m_impl(impl) {
        if (m_impl) {
            m_impl->addReference();
        }
    }
    ~hkDataArray() {
        if (m_impl) {
            m_impl->removeReference();
        }
    }
    int getSize() const { return m_impl->getSize(); }
};

class hkDataObject_Value;

class hkDataObjectImpl {
public:
    virtual ~hkDataObjectImpl();
    virtual void getHandle();
    virtual void getClass();
    virtual void accessByName();
    virtual void hasMember();
    virtual int getIterator() const;                  // +0x28
    virtual int isValid(int it) const;                // +0x30
    virtual int getNext(int it) const;                // +0x38
    virtual const char* getName(int it) const;        // +0x40
    virtual void getValue(hkDataObject_Value& out, int it) const; // +0x48
    virtual hkDataArrayImpl* asArray(void* handle) const; // +0x50
    virtual void* asObject(void* handle) const;       // +0x58
};

class hkDataObject {
public:
    hkDataObjectImpl* m_impl;
};

class hkDataObject_Value {
public:
    hkDataObjectImpl* m_impl;
    void* m_handle;

    hkTypeManager::Type* getType() const;
    hkDataArray asArray() const { return hkDataArray(m_impl->asArray(m_handle)); }
    void* asObject() const { return m_impl->asObject(m_handle); }
};

extern "C" void Indenter_push(void* writer);
extern "C" int worthPrinting_hkDataObject_Value(const hkDataObject_Value* val);
extern "C" const char* nameFromType(const hkTypeManager::Type* t);
extern "C" int hkTypeManager_Type_getTupleSize(const hkTypeManager::Type* t);
extern "C" void Context_writeValue_hkDataObject_Value(void* writer, const hkDataObject_Value* val, hkOstream* os);

class XmlWriter {
public:
    hkArray<char> m_indent; // +0x00
    int m_indentStep;       // +0x10

    void writeObjectFields(const hkDataObject& obj, hkOstream& os);
};

void XmlWriter::writeObjectFields(const hkDataObject& obj, hkOstream& os) {
    Indenter_push(this);

    int it = obj.m_impl->getIterator();
    while (obj.m_impl->isValid(it)) {
        hkDataObject_Value value;
        obj.m_impl->getValue(value, it);
        hkTypeManager::Type* type = value.getType();
        if (worthPrinting_hkDataObject_Value(&value)) {
            int subType = type->m_subType;
            bool isArrayOrTuple = (subType == 8) || (subType == 9 && (type->m_parent->m_subType != 3 || ((type->m_extra - 4) & 0xfffffff3) != 0));
            if (isArrayOrTuple) {
                const char* tagName = (subType == 9) ? "tuple" : "array";
                int size = (subType == 9) ? hkTypeManager_Type_getTupleSize(type) : value.asArray().getSize();
                const char* fieldName = obj.m_impl->getName(it);
                os.printf("\n%s<%s name=\"%s\" size=\"%i\">", m_indent.begin(), tagName, fieldName, size);
                Context_writeValue_hkDataObject_Value(this, &value, &os);
                os.printf("</%s>", tagName);
            } else {
                const char* tagName = nameFromType(type);
                if (type->m_subType == 5 && value.asObject() == 0) {
                    const char* fieldName = obj.m_impl->getName(it);
                    os.printf("\n%s<null name=\"%s\"/>", m_indent.begin(), fieldName);
                } else {
                    const char* fieldName = obj.m_impl->getName(it);
                    os.printf("\n%s<%s name=\"%s\">", m_indent.begin(), tagName, fieldName);
                    Context_writeValue_hkDataObject_Value(this, &value, &os);
                    os.printf("</%s>", tagName);
                }
            }
        }
        it = obj.m_impl->getNext(it);
    }

    m_indent[m_indent.getSize() - m_indentStep] = 0;
    m_indent.setSize(m_indent.getSize() - m_indentStep);
}
}   // namespace ns_Context_writeObjectMembers

// @f4 0x1417f4a30  Havok/common/serialize/tagfile/xml/hkXmlTagfileWriter.cpp:487
namespace ns_Context_writeReals {

class hkTagfileWriter
{
public:
    class AddDataObjectListener;
    struct Options
    {
        hkBool m_useVerboseMode;
        hkBool m_writeFloatBits;
    };
};


template <typename Operations, typename Allocator>
class hkCachedHashMap
{
    struct Elem;
    Elem* m_elem;
    int m_numElems;
    int m_hashMod;
    Operations m_operations;
};

namespace
{
    struct HandleOps;
    struct Context
    {
        void writeReals(hkOstream& os, const float* ra, int nreal);

        // Member names inferred from indentation, object collection, and class lookup.
        hkArray<char> m_indent;
        int m_indentStep;
        char m_indentChar;
        hkMap<hkDataObject_Handle, int, HandleOps> m_objectIndex;
        hkArray<hkDataObject_Handle> m_handles;
        hkTagfileWriter::AddDataObjectListener* m_listener;
        hkArray<hkDataObject> m_objects;
        hkArray<hkDataClass> m_classes;
        hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator> m_classIndex;
        const hkTagfileWriter::Options* m_options;
    };
}

// src: PC_PDB_2019 0x1417f4a30
void Context::writeReals(hkOstream& os, const float* ra, int nreal)
{
    for (int i = 0; i < nreal; ++i)
    {
        if (i)
            os.printf(" ");

        float value = ra[i];
        hkStringBuf text;
        if (m_options->m_writeFloatBits)
        {
            text.printf("x%08x", reinterpret_cast<const hkUint32&>(value));
            if (m_options->m_useVerboseMode)
            {
                hkStringBuf comment;
                hkFloatParseUtil::calcFloatTextWithPoint(value, comment);
                text.append(" <!-- ");
                text.append(comment);
                text.append(" -->");
            }
        }
        else
        {
            hkFloatParseUtil::calcFloatTextWithPoint(value, text);
        }
        os.write(text.cString(), text.getLength());
    }
}
}   // namespace ns_Context_writeReals
