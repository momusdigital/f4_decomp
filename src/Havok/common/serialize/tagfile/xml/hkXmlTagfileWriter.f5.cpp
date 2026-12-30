// Functions of Havok/common/serialize/tagfile/xml/hkXmlTagfileWriter in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "types/hkDataClassImpl.h"

// @f4 0x1417f0e40  Havok/common/serialize/tagfile/xml/hkXmlTagfileWriter.cpp:23
namespace ns_worthPrinting_hkDataObject_Value {
typedef int hkBool32;
typedef float hkReal;
typedef int64_t hkInt64;

// src: Havok SDK (hkTypeManager)
class hkTypeManager {
public:
    enum SubType {
        SUB_TYPE_INVALID,
        SUB_TYPE_VOID,
        SUB_TYPE_BYTE,
        SUB_TYPE_REAL,
        SUB_TYPE_INT,
        SUB_TYPE_CSTRING,
        SUB_TYPE_POINTER,
        SUB_TYPE_CLASS,
        SUB_TYPE_ARRAY,
        SUB_TYPE_TUPLE,
    };

    struct Type {
        SubType getSubType() const { return m_subType; }
        Type* getParent() const { return m_parent; }
        int getTupleSize() const { return m_extra.m_size; }
        bool isArray() const { return m_subType == SUB_TYPE_ARRAY; }
        bool isTuple() const { return m_subType == SUB_TYPE_TUPLE; }
        bool isReal() const { return m_subType == SUB_TYPE_REAL; }

        SubType m_subType;
        Type* m_parent;
        union {
            const char* m_name;
            int m_size;
        } m_extra;
    };
};

// src: Havok SDK (hkDataObjectImpl.h): the reference counts of the tagfile data objects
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

class hkDataArrayImpl;
class hkDataObjectImpl;
typedef const void* hkDataMemberHandle;

// src: Havok SDK (hkDataObject.h)
class hkDataArrayImpl : public hkDataRefCounted {
public:
    virtual void getType();
    virtual void clear();
    virtual void reserve();
    virtual void setSize();
    virtual int getSize() const = 0;
};

class hkDataObjectImpl : public hkDataRefCounted {
public:
    virtual void getHandle();
    virtual void getClass();
    virtual void accessByName();
    virtual void hasMember();
    virtual void getMemberIterator();
    virtual void isValid();
    virtual void getNextMember();
    virtual void getMemberName();
    virtual void getMemberValue();
    virtual hkDataArrayImpl* asArray(hkDataMemberHandle handle) = 0;
    virtual const char* asString(hkDataMemberHandle handle) = 0;
    virtual hkInt64 asInt(hkDataMemberHandle handle) = 0;
    virtual hkDataObjectImpl* asObject(hkDataMemberHandle handle) = 0;
    virtual const hkReal* asVec(hkDataMemberHandle handle, int nreal) = 0;
    virtual hkReal asReal(hkDataMemberHandle handle) = 0;
};

class hkDataArray_Value {
public:
    hkDataArrayImpl* m_impl;
    int m_index;
};

class hkDataArray {
public:
    hkDataArray(hkDataArrayImpl* impl) : m_impl(impl)
    {
        if (m_impl)
            m_impl->addExternalReference();
    }
    ~hkDataArray()
    {
        if (m_impl)
            m_impl->removeExternalReference();
    }
    int getSize() const { return m_impl->getSize(); }
    hkDataArray_Value operator[](int index) const
    {
        hkDataArray_Value value = { m_impl, index };
        return value;
    }

    hkDataArrayImpl* m_impl;
};

class hkDataObject {
public:
    hkDataObject(hkDataObjectImpl* impl) : m_impl(impl)
    {
        if (m_impl)
            m_impl->addExternalReference();
    }
    ~hkDataObject()
    {
        if (m_impl)
            m_impl->removeExternalReference();
    }
    hkBool32 isNull() const { return m_impl == 0; }

    hkDataObjectImpl* m_impl;
};

class hkDataObject_Value {
public:
    hkTypeManager::Type* getType() const;
    hkDataArray asArray() const { return m_impl->asArray(m_handle); }
    const char* asString() const { return m_impl->asString(m_handle); }
    hkInt64 asInt() const { return m_impl->asInt(m_handle); }
    hkDataObject asObject() const { return m_impl->asObject(m_handle); }
    hkReal asReal() const { return m_impl->asReal(m_handle); }

    hkDataObjectImpl* m_impl;
    hkDataMemberHandle m_handle;
};

hkBool32 worthPrinting_hkDataArray_Value(const hkDataArray_Value& value);   // worthPrinting<hkDataArray_Value>

namespace {

template <typename Value>
hkBool32 worthPrinting(const Value& value);

// Whether a member's value differs from its default and so is written to the XML tagfile.
// src: PC_PDB_2019 0x1417f0e40
template <>
hkBool32 worthPrinting<hkDataObject_Value>(const hkDataObject_Value& value)
{
    hkTypeManager::Type* type = value.getType();
    if (type->isArray()) {
        hkDataArray a = value.asArray();
        return a.getSize();
    }
    if (type->isTuple()) {
        if (type->getParent()->isReal()) {
            if (type->getTupleSize() == 4 || type->getTupleSize() == 8 || type->getTupleSize() == 12 || type->getTupleSize() == 16)
                return true;
        }
        hkDataArray a = value.asArray();
        int n = a.getSize();
        hkBool32 worth = false;
        for (int i = 0; i < n; ++i) {
            if (worthPrinting_hkDataArray_Value(a[i])) {
                worth = true;
                break;
            }
        }
        return worth;
    }
    switch (type->getSubType()) {
    case hkTypeManager::SUB_TYPE_VOID:
        return false;
    case hkTypeManager::SUB_TYPE_BYTE:
    case hkTypeManager::SUB_TYPE_INT:
        return value.asInt() != 0;
    case hkTypeManager::SUB_TYPE_REAL:
        return value.asReal() != 0.0f;
    case hkTypeManager::SUB_TYPE_POINTER:
    case hkTypeManager::SUB_TYPE_CLASS: {
        hkDataObject o = value.asObject();
        return !o.isNull();
    }
    case hkTypeManager::SUB_TYPE_CSTRING:
        return value.asString() != 0;
    default:
        return false;
    }
}

}  // namespace
}   // namespace ns_worthPrinting_hkDataObject_Value

// @f4 0x1417f1080  Havok/common/serialize/tagfile/xml/hkXmlTagfileWriter.cpp:23
namespace ns_worthPrinting_hkDataArray_Value {
typedef int hkBool32;
typedef float hkReal;
typedef int64_t hkInt64;

// src: Havok SDK (hkTypeManager)
class hkTypeManager {
public:
    enum SubType {
        SUB_TYPE_INVALID,
        SUB_TYPE_VOID,
        SUB_TYPE_BYTE,
        SUB_TYPE_REAL,
        SUB_TYPE_INT,
        SUB_TYPE_CSTRING,
        SUB_TYPE_POINTER,
        SUB_TYPE_CLASS,
        SUB_TYPE_ARRAY,
        SUB_TYPE_TUPLE,
    };

    struct Type {
        SubType getSubType() const { return m_subType; }
        Type* getParent() const { return m_parent; }
        int getTupleSize() const { return m_extra.m_size; }
        bool isArray() const { return m_subType == SUB_TYPE_ARRAY; }
        bool isTuple() const { return m_subType == SUB_TYPE_TUPLE; }
        bool isReal() const { return m_subType == SUB_TYPE_REAL; }

        SubType m_subType;
        Type* m_parent;
        union {
            const char* m_name;
            int m_size;
        } m_extra;
    };
};

// src: Havok SDK (hkDataObjectImpl.h): the reference counts of the tagfile data objects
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

class hkDataArrayImpl;
class hkDataObjectImpl;
typedef const void* hkDataMemberHandle;

// src: Havok SDK (hkDataObject.h)
class hkDataArrayImpl : public hkDataRefCounted {
public:
    virtual hkTypeManager::Type* getType() const = 0;
    virtual void clear();
    virtual void reserve();
    virtual void setSize();
    virtual int getSize() const = 0;
    virtual void getClass();
    virtual void getWorld();
    virtual void asStridedBasicArray();
    virtual void getUnderlyingIntegerSize();
    virtual void swizzleObjectMember();
    virtual void asVec();
    virtual void setVec();
    virtual const char* asString(int index) = 0;
    virtual void setString();
    virtual hkReal asReal(int index) = 0;
    virtual void setReal();
    virtual void Unknown11();
    virtual void setInt();
    virtual hkInt64 asInt(int index) = 0;
    virtual void setInt64();
    virtual hkDataObjectImpl* asObject(int index) = 0;
    virtual void setObject();
    virtual hkDataArrayImpl* asArray(int index) = 0;
};

class hkDataObjectImpl : public hkDataRefCounted {
public:
    virtual void getHandle();
    virtual void getClass();
    virtual void accessByName();
    virtual void hasMember();
    virtual void getMemberIterator();
    virtual void isValid();
    virtual void getNextMember();
    virtual void getMemberName();
    virtual void getMemberValue();
    virtual hkDataArrayImpl* asArray(hkDataMemberHandle handle) = 0;
    virtual const char* asString(hkDataMemberHandle handle) = 0;
    virtual hkInt64 asInt(hkDataMemberHandle handle) = 0;
    virtual hkDataObjectImpl* asObject(hkDataMemberHandle handle) = 0;
    virtual const hkReal* asVec(hkDataMemberHandle handle, int nreal) = 0;
    virtual hkReal asReal(hkDataMemberHandle handle) = 0;
};

class hkDataArray_Value {
public:
    hkTypeManager::Type* getType() const { return m_impl->getType(); }
    inline class hkDataArray asArray() const;
    const char* asString() const { return m_impl->asString(m_index); }
    hkInt64 asInt() const { return m_impl->asInt(m_index); }
    inline class hkDataObject asObject() const;
    hkReal asReal() const { return m_impl->asReal(m_index); }

    hkDataArrayImpl* m_impl;
    int m_index;
};

class hkDataArray {
public:
    hkDataArray(hkDataArrayImpl* impl) : m_impl(impl)
    {
        if (m_impl)
            m_impl->addExternalReference();
    }
    ~hkDataArray()
    {
        if (m_impl)
            m_impl->removeExternalReference();
    }
    int getSize() const { return m_impl->getSize(); }
    hkDataArray_Value operator[](int index) const
    {
        hkDataArray_Value value = { m_impl, index };
        return value;
    }

    hkDataArrayImpl* m_impl;
};

class hkDataObject {
public:
    hkDataObject(hkDataObjectImpl* impl) : m_impl(impl)
    {
        if (m_impl)
            m_impl->addExternalReference();
    }
    ~hkDataObject()
    {
        if (m_impl)
            m_impl->removeExternalReference();
    }
    hkBool32 isNull() const { return m_impl == 0; }

    hkDataObjectImpl* m_impl;
};

hkDataArray hkDataArray_Value::asArray() const { return m_impl->asArray(m_index); }
hkDataObject hkDataArray_Value::asObject() const { return m_impl->asObject(m_index); }

class hkDataObject_Value {
public:
    hkTypeManager::Type* getType() const;
    hkDataArray asArray() const { return m_impl->asArray(m_handle); }
    const char* asString() const { return m_impl->asString(m_handle); }
    hkInt64 asInt() const { return m_impl->asInt(m_handle); }
    hkDataObject asObject() const { return m_impl->asObject(m_handle); }
    hkReal asReal() const { return m_impl->asReal(m_handle); }

    hkDataObjectImpl* m_impl;
    hkDataMemberHandle m_handle;
};

namespace {

// Whether a member's value differs from its default and so is written to the XML tagfile.
// src: PC_PDB_2019 0x1417f1080
template <typename Value>
hkBool32 worthPrinting(const Value& value)
{
    hkTypeManager::Type* type = value.getType();
    if (type->isArray()) {
        hkDataArray a = value.asArray();
        return a.getSize();
    }
    if (type->isTuple()) {
        if (type->getParent()->isReal()) {
            if (type->getTupleSize() == 4 || type->getTupleSize() == 8 || type->getTupleSize() == 12 || type->getTupleSize() == 16)
                return true;
        }
        hkDataArray a = value.asArray();
        int n = a.getSize();
        hkBool32 worth = false;
        for (int i = 0; i < n; ++i) {
            if (worthPrinting(a[i])) {
                worth = true;
                break;
            }
        }
        return worth;
    }
    switch (type->getSubType()) {
    case hkTypeManager::SUB_TYPE_VOID:
        return false;
    case hkTypeManager::SUB_TYPE_BYTE:
    case hkTypeManager::SUB_TYPE_INT:
        return value.asInt() != 0;
    case hkTypeManager::SUB_TYPE_REAL:
        return value.asReal() != 0.0f;
    case hkTypeManager::SUB_TYPE_POINTER:
    case hkTypeManager::SUB_TYPE_CLASS: {
        hkDataObject o = value.asObject();
        return !o.isNull();
    }
    case hkTypeManager::SUB_TYPE_CSTRING:
        return value.asString() != 0;
    default:
        return false;
    }
}

template hkBool32 worthPrinting<hkDataArray_Value>(const hkDataArray_Value& value);

}  // namespace
}   // namespace ns_worthPrinting_hkDataArray_Value

// @f4 0x1417f3690  Havok/common/serialize/tagfile/xml/hkXmlTagfileWriter.cpp:197
namespace ns_SeenObjects_scanObject {
// src: Havok SDK (hkDataObject.h): identifies a data object
struct hkDataObject_Handle
{
    void* p0;
    void* p1;

    bool operator==(const hkDataObject_Handle& o) const { return p0 == o.p0 && p1 == o.p1; }
    bool operator!=(const hkDataObject_Handle& o) const { return !(*this == o); }
};


class hkDataClass
{
public:
    hkDataClass(hkDataClassImpl* impl) : m_impl(impl) {}

    hkDataClassImpl* m_impl;
};

// src: Havok SDK (hkDataObjectImpl.h)
class hkDataRefCounted
{
public:
    virtual ~hkDataRefCounted();

    void addReference() const { ++m_count; }
    void removeReference() const
    {
        if (--m_count == 0)
        {
            delete this;
        }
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

    mutable hkUint16 m_externalCount;
    hkUint16 m_memSize;
    mutable int m_count;
};

class hkDataObjectImpl : public hkDataRefCounted
{
public:
    virtual hkDataObject_Handle getHandle() const = 0;
    virtual hkDataClassImpl* getClass() const = 0;
};

// src: Havok SDK (hkDataObject.h): a counted handle to an object of a data world; it may be null
class hkDataObject
{
public:
    typedef hkDataObject_Handle Handle;

    hkDataObject(const hkDataObject& o) : m_impl(o.m_impl)
    {
        if (m_impl)
        {
            m_impl->addExternalReference();
        }
    }
    ~hkDataObject()
    {
        if (m_impl)
        {
            m_impl->removeExternalReference();
        }
    }
    hkBool32 isNull() const { return m_impl == 0; }
    Handle getHandle() const
    {
        Handle h;
        h.p0 = 0;
        h.p1 = 0;
        return m_impl ? m_impl->getHandle() : h;
    }
    const hkDataClass getClass() const { return m_impl->getClass(); }

    hkDataObjectImpl* m_impl;
};

namespace
{
struct HandleOps;

// Collects every object reachable from the root, with its index, before the XML is written.
class SeenObjects
{
public:
    void scanObject(const hkDataObject& objIn);
    void addClass(const hkDataClass& klass);
    hkDataObject callListenerAndCache(const hkDataObject& object); // callListenerAndCache
    void scanObjectMembers(const hkDataObject& object);         // scanObjectMembers

    hkMap<hkDataObject::Handle, int, HandleOps> m_indexFromHandle;
    hkArray<hkDataObject::Handle> m_objects;
};

// Q14: the two bodies below are stand-ins, not the game's code. In the game's file callListenerAndCache and
// scanObjectMembers are defined next to scanObject, and the compiler used what it saw in them: neither keeps a pointer
// to obj, so scanObject holds obj's implementation in a register across its calls and drops the null tests after the
// first use. With only their declarations it reloads obj from the stack each time. The unit's own definitions of these
// two functions replace the stand-ins.

// Stand-in for callListenerAndCache: its path without a listener, which hands back the object it was given.
hkDataObject SeenObjects::callListenerAndCache(const hkDataObject& object)
{
    return object;
}

// Stand-in for scanObjectMembers: it only reads the object; the game walks the object's members here.
void SeenObjects::scanObjectMembers(const hkDataObject& object)
{
    addClass(object.getClass());
}

// src: PC_PDB_2019 0x1417f3690
void SeenObjects::scanObject(const hkDataObject& objIn)
{
    if (objIn.isNull())
    {
        return;
    }
    if (m_indexFromHandle.getWithDefault(objIn.getHandle(), -1) == -1)
    {
        hkDataObject obj = callListenerAndCache(objIn);
        if (objIn.isNull())
        {
            return;
        }
        addClass(obj.getClass());
        int index = m_objects.getSize();
        m_objects.pushBack(obj.getHandle());
        m_indexFromHandle.insert(objIn.getHandle(), index);
        if (obj.getHandle() != objIn.getHandle())
        {
            m_indexFromHandle.insert(obj.getHandle(), index);
        }
        scanObjectMembers(obj);
    }
}
}
}   // namespace ns_SeenObjects_scanObject
