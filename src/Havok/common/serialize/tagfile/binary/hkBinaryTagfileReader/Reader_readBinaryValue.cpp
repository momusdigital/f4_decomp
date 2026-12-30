#include "f4_common.h"
#include "types/hkStreamReader.h"

class hkDataClassImpl;
struct _hkDataObject_MemberHandle;

int hkTypeManager_Type_getTupleSize(const void* type);
const char* hkTypeManager_Type_getTypeName(const void* type);

struct hkTypeManager
{
    enum SubType
    {
        SUB_TYPE_VOID,
        SUB_TYPE_INVALID,
        SUB_TYPE_BYTE,
        SUB_TYPE_REAL,
        SUB_TYPE_INT,
        SUB_TYPE_CSTRING,
        SUB_TYPE_CLASS,
        SUB_TYPE_POINTER,
        SUB_TYPE_ARRAY,
        SUB_TYPE_TUPLE
    };

    struct Type
    {
        SubType m_subType;
        Type* m_parent;
        int m_size;

        SubType getSubType() const { return m_subType; }
        Type* getParent() const { return m_parent; }
        bool isTuple() const { return m_subType == SUB_TYPE_TUPLE; }
        bool isArray() const { return m_subType == SUB_TYPE_ARRAY; }
        bool isClass() const { return m_subType == SUB_TYPE_CLASS; }
        bool isVec() const
        {
            return m_subType == SUB_TYPE_TUPLE && m_parent->m_subType == SUB_TYPE_REAL &&
                   ((m_size - 4) & ~0xc) == 0;
        }
    };

    Type* addClass(const char* name);
    Type* makeArray(Type* parent);
};

struct hkBinaryTagfile
{
    enum TagType
    {
        TAG_NONE,
        TAG_FILE_INFO,
        TAG_METADATA,
        TAG_OBJECT
    };
};

struct hkIArchive
{
    void* m_vtable;
    unsigned short m_memSizeAndFlags;
    short m_referenceCount;
    hkStreamReader* m_streamReader;
    bool m_byteSwap;

    void readArrayGeneric(void* buf, int elemSize, int numElems);

    unsigned char read8u()
    {
        unsigned char u;
        readArrayGeneric(&u, 1, 1);
        return u;
    }

    float readFloat32()
    {
        float f;
        readArrayGeneric(&f, 4, 1);
        return f;
    }
};

class hkDataRefCounted
{
public:
    virtual ~hkDataRefCounted() {}

    void addExternalReference()
    {
        ++m_count;
        ++m_externalCount;
    }

    void removeExternalReference()
    {
        --m_count;
        if (--m_externalCount == 0)
        {
            delete this;
        }
    }

    unsigned short m_count;
    int m_externalCount;
};

class hkDataArrayImpl : public hkDataRefCounted
{
public:
    virtual void getType() = 0;
    virtual void clear() = 0;
    virtual void reserve() = 0;
    virtual void setSize(int size) = 0;
};

class hkDataClassImpl : public hkDataRefCounted
{
public:
    virtual void getWorld() = 0;
    virtual const char* getName() const = 0;
};

class hkDataObjectImpl : public hkDataRefCounted
{
public:
    virtual void getHandle() = 0;
    virtual void getClass() = 0;
    virtual void accessByName() = 0;
    virtual void hasMember() = 0;
    virtual void getMemberIterator() = 0;
    virtual void isValid() = 0;
    virtual void getNextMember() = 0;
    virtual void getMemberName() = 0;
    virtual void getMemberValue() = 0;
    virtual hkDataArrayImpl* asArray(const _hkDataObject_MemberHandle* handle) = 0;
    virtual void asString() = 0;
    virtual void asInt() = 0;
    virtual void asObject() = 0;
    virtual void asVec() = 0;
    virtual void asReal() = 0;
    virtual void assignInt64(const _hkDataObject_MemberHandle* handle, __int64 valueIn) = 0;
    virtual void assignInt(const _hkDataObject_MemberHandle* handle, int valueIn) = 0;
    virtual void assignVec(const _hkDataObject_MemberHandle* handle, const float* r, int nreal) = 0;
    virtual void unk98() = 0;
    virtual void assignReal(const _hkDataObject_MemberHandle* handle, float r) = 0;
    virtual void assignString(const _hkDataObject_MemberHandle* handle, const char* s) = 0;
    virtual void unkB0() = 0;
    virtual void assignObject(const _hkDataObject_MemberHandle* handle, hkDataObjectImpl* obj) = 0;
};

class hkDataObject
{
public:
    hkDataObject(hkDataObjectImpl* impl) : m_impl(impl)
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

    hkDataObjectImpl* m_impl;
};

class hkDataArray
{
public:
    hkDataArray(hkDataArrayImpl* impl) : m_impl(impl)
    {
        if (m_impl)
        {
            m_impl->addExternalReference();
        }
    }
    ~hkDataArray()
    {
        if (m_impl)
        {
            m_impl->removeExternalReference();
        }
    }

    void setSize(int size) { m_impl->setSize(size); }

    hkDataArrayImpl* m_impl;
};

struct hkDataClass_MemberInfo
{
    const char* m_name;
    const hkDataClassImpl* m_owner;
    hkTypeManager::Type* m_type;
    const void* m_valuePtr;
};

class hkDataObject_Value
{
public:
    hkDataArray asArray() const { return m_impl->asArray(m_handle); }
    hkTypeManager::Type* getType() const;

    void operator=(int i) { m_impl->assignInt(m_handle, i); }
    void operator=(__int64 i) { m_impl->assignInt64(m_handle, i); }
    void operator=(float r) { m_impl->assignReal(m_handle, r); }
    void operator=(const char* s) { m_impl->assignString(m_handle, s); }
    void operator=(const hkDataObject& o) { m_impl->assignObject(m_handle, o.m_impl); }
    void setVec(const float* r, int nreal) { m_impl->assignVec(m_handle, r, nreal); }

    hkDataObjectImpl* m_impl;
    const _hkDataObject_MemberHandle* m_handle;
};

class hkDataWorld
{
public:
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void getClassType() = 0;
    virtual void deleteThisReferencedObject() = 0;
    virtual void newClass() = 0;
    virtual void newObject() = 0;
    virtual hkDataArrayImpl* newArray(hkDataObject& obj, const _hkDataObject_MemberHandle* handle,
                                      const hkDataClass_MemberInfo& minfo) = 0;
    virtual void getType() = 0;
    virtual void getContents() = 0;
    virtual void findAllClasses() = 0;
    virtual hkDataClassImpl* findClass(const char* name) = 0;
    virtual void findObject() = 0;
    virtual hkTypeManager& getTypeManager() = 0;
};

namespace
{
class Reader
{
public:
    __forceinline int readInt()
    {
        unsigned char b = m_ar.read8u();
        int neg = b & 1;
        unsigned int u = (b >> 1) & ~0x40;
        int shift = 6;
        while (b & 0x80)
        {
            b = m_ar.read8u();
            u |= (b & ~0x80) << shift;
            shift += 7;
        }
        return neg ? -int(u) : int(u);
    }

    __forceinline __int64 readInt64()
    {
        unsigned char b = m_ar.read8u();
        int neg = b & 1;
        unsigned __int64 u = (unsigned __int64(b) >> 1) & ~0x40ULL;
        int shift = 6;
        while (b & 0x80)
        {
            b = m_ar.read8u();
            u |= (unsigned __int64(b) & ~0x80ULL) << shift;
            shift += 7;
        }
        return neg ? -__int64(u) : __int64(u);
    }

    float readFloat();
    const char* readString();
    void _readArrayItems(hkDataArray& arr, int nelem);
    hkDataObject readObjectTopLevel(hkBinaryTagfile::TagType tag, const hkDataClassImpl* klass);
    template <typename Value> void readObjectIntoValue(Value value);
    void readBinaryValue(hkDataObject_Value value, const hkDataClass_MemberInfo& minfo);

    int m_fileVersion;
    hkIArchive m_ar;
    hkDataWorld* m_world;
    void* m_unk30;
    hkDataClassImpl** m_classes;
};
}

// Windows Clang links the type-aware reader at 0x1417e47f0. Consuming
// each element as a size loses the stream position for nested arrays.
#if !defined(__clang__) || !defined(_WIN32)
// Q14: stand-in body; it only reads the array handle, like the original.
void Reader::_readArrayItems(hkDataArray& arr, int nelem)
{
    for (int i = 0; i < nelem; i++)
    {
        arr.m_impl->setSize(readInt());
    }
}

#endif
// src: PC_PDB_2019 0x1417e5e90
void Reader::readBinaryValue(hkDataObject_Value value, const hkDataClass_MemberInfo& minfo)
{
    hkDataObject obj(value.m_impl);
    hkTypeManager::Type* type = minfo.m_type;

    if (type->isTuple() && !type->isVec())
    {
        hkDataArray arr = value.asArray();
        _readArrayItems(arr, hkTypeManager_Type_getTupleSize(type));
    }
    else if (type->isArray())
    {
        hkTypeManager& typeManager = m_world->getTypeManager();
        hkDataClass_MemberInfo _minfo = minfo;
        int asize = readInt();
        hkTypeManager::Type* valueType = value.getType();
        if (valueType->getParent()->isClass() && hkTypeManager_Type_getTypeName(valueType->getParent()) == 0)
        {
            int classIndex = readInt();
            _minfo.m_type = typeManager.makeArray(typeManager.addClass(m_classes[classIndex]->getName()));
        }
        hkDataArray arr = m_world->newArray(obj, value.m_handle, _minfo);
        arr.setSize(asize);
        _readArrayItems(arr, asize);
    }
    else
    {
        switch (type->getSubType())
        {
            case hkTypeManager::SUB_TYPE_BYTE:
            {
                value = int(m_ar.read8u());
                break;
            }
            case hkTypeManager::SUB_TYPE_INT:
            {
                value = readInt64();
                break;
            }
            case hkTypeManager::SUB_TYPE_REAL:
            {
                value = readFloat();
                break;
            }
            case hkTypeManager::SUB_TYPE_TUPLE:
            {
                if (type->isVec())
                {
                    float r[16];
                    int nreal = hkTypeManager_Type_getTupleSize(type);
                    for (int i = 0; i < nreal; i++)
                    {
                        r[i] = m_ar.readFloat32();
                    }
                    value.setVec(r, nreal);
                }
                break;
            }
            case hkTypeManager::SUB_TYPE_CLASS:
            {
                if (m_fileVersion >= 2)
                {
                    value = readObjectTopLevel(hkBinaryTagfile::TAG_OBJECT,
                                               m_world->findClass(hkTypeManager_Type_getTypeName(type)));
                    break;
                }
            }
            case hkTypeManager::SUB_TYPE_POINTER:
            {
                readObjectIntoValue(value);
                break;
            }
            case hkTypeManager::SUB_TYPE_CSTRING:
            {
                value = readString();
                break;
            }
            default:
            {
                break;
            }
        }
    }
}

