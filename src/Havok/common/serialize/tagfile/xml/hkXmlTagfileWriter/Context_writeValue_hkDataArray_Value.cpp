// src: PC_PDB_2019 0x1417f1320
#include "hkPlanarPrelude.h"
#include "shared/hkDataObject_Handle.h"

class hkDataObjectImpl;
class hkDataArrayImpl;

// Reference count shared by the tagfile data objects and arrays.
class hkDataRefCounted
{
public:
    virtual ~hkDataRefCounted() {}
    void addExternalReference() { ++m_externalCount; ++m_count; }
    void removeExternalReference()
    {
        --m_externalCount;
        if (--m_count == 0)
        {
            delete this;
        }
    }

    hkUint16 m_externalCount;
    hkUint16 m_memSize;
    int m_count;
};

namespace hkTypeManager
{
    enum SubType
    {
        SUB_TYPE_VOID = 0,
        SUB_TYPE_INVALID = 1,
        SUB_TYPE_BYTE = 2,
        SUB_TYPE_REAL = 3,
        SUB_TYPE_INT = 4,
        SUB_TYPE_CSTRING = 5,
        SUB_TYPE_CLASS = 6,
        SUB_TYPE_POINTER = 7,
        SUB_TYPE_ARRAY = 8,
        SUB_TYPE_TUPLE = 9
    };

    class Type
    {
    public:
        SubType getSubType() const { return m_subType; }
        Type* getParent() const { return m_parent; }
        bool isTuple() const { return m_subType == SUB_TYPE_TUPLE; }
        bool isReal() const { return m_subType == SUB_TYPE_REAL; }
        bool isClass() const { return m_subType == SUB_TYPE_CLASS; }
        int getTupleSize() const;

        SubType m_subType;
        Type* m_parent;
        int m_extra;
    };
}

int hkTypeManager_Type_getTupleSize(const hkTypeManager::Type* type);


class hkDataObjectImpl : public hkDataRefCounted
{
public:
    virtual hkDataObject_Handle getHandle() const = 0;
};

class hkDataObject
{
public:
    hkDataObject(hkDataObjectImpl* impl = 0) : m_impl(impl)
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
    hkDataObject_Handle getHandle() const
    {
        hkDataObject_Handle h = { 0, 0 };
        return m_impl ? m_impl->getHandle() : h;
    }

    hkDataObjectImpl* m_impl;
};

class hkDataArrayImpl : public hkDataRefCounted
{
public:
    virtual hkTypeManager::Type* getType() const = 0;
    virtual void clear() = 0;
    virtual void reserve(int n) = 0;
    virtual void setSize(int size) = 0;
    virtual int getSize() const = 0;
    virtual void setAll(const hkBool* v, int n) = 0;
    virtual void setAll(const char* v, int n) = 0;
    virtual void setAll(const hkInt16* v, int n) = 0;
    virtual void setAll(const int* v, int n) = 0;
    virtual void setAll(const hkReal* v, int n) = 0;
    virtual const hkReal* asVec(int index) const = 0;
    virtual void setVec(int index, const hkReal* val) = 0;
    virtual const char* asString(int index) const = 0;
    virtual void setString(int index, const char* val) = 0;
    virtual hkReal asReal(int index) const = 0;
    virtual void setReal(int index, hkReal val) = 0;
    virtual int asInt(int index) const = 0;
    virtual void setInt(int index, int val) = 0;
    virtual hkInt64 asInt64(int index) const = 0;
    virtual void setInt64(int index, hkInt64 val) = 0;
    virtual hkDataObjectImpl* asObject(int index) const = 0;
    virtual void setObject(int index, hkDataObjectImpl* val) = 0;
    virtual hkDataArrayImpl* asArray(int index) const = 0;
};

class hkDataArray_Value
{
public:
    hkTypeManager::Type* getType() const { return m_impl->getType(); }
    const hkReal* asVec() const { return m_impl->asVec(m_index); }
    const char* asString() const { return m_impl->asString(m_index); }
    hkReal asReal() const { return m_impl->asReal(m_index); }
    hkInt64 asInt() const { return m_impl->asInt64(m_index); }
    hkDataObjectImpl* asObject() const { return m_impl->asObject(m_index); }
    hkDataArrayImpl* asArray() const { return m_impl->asArray(m_index); }

    hkDataArrayImpl* m_impl;
    int m_index;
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
    int getSize() const { return m_impl->getSize(); }
    hkDataObjectImpl* asObjectAt(int i) const { return m_impl->asObject(i); }

    hkDataArrayImpl* m_impl;
};

namespace
{
    struct HandleOps
    {
    };

    class Indenter
    {
    public:
        void push();
        void pop();
        const char* cString() const { return m_indent.begin(); }

        hkArray<char> m_indent;
        int m_step;
        char m_char;
    };

    class Context
    {
    public:
        void writeFloat(hkOstream& os, float f);
        void writeObjectMembers(const hkDataObject& obj, hkOstream& os);
        void writeArray(const hkDataArray& arr, hkOstream& os);
        void writeReals(hkOstream& os, const hkReal* r, int numReals);
        template <typename Value> void writeValue(const Value& value, hkOstream& os);

        Indenter m_indenter;
        hkMapBase<hkDataObject_Handle, int, HandleOps> m_indexFromHandle;
    };
}

template <typename Value>
void Context::writeValue(const Value& value, hkOstream& os)
{
    hkTypeManager::Type* t = value.getType();
    switch (t->getSubType())
    {
        case hkTypeManager::SUB_TYPE_BYTE:
        case hkTypeManager::SUB_TYPE_INT:
        {
            os.printf("%I64i", value.asInt());
            break;
        }
        case hkTypeManager::SUB_TYPE_REAL:
        {
            writeFloat(os, value.asReal());
            break;
        }
        case hkTypeManager::SUB_TYPE_POINTER:
        {
            hkDataObject obj = value.asObject();
            hkDataObject_Handle h = { 0, 0 };
            os.printf("#%04i", m_indexFromHandle.getWithDefault(obj.m_impl ? obj.m_impl->getHandle() : h, -1));
            break;
        }
        case hkTypeManager::SUB_TYPE_CLASS:
        {
            // Q14: the conditional temporary is shaped for the bytes; the game keeps its constructed-flag store at entry.
            writeObjectMembers(t ? hkDataObject(value.asObject()) : hkDataObject(), os);
            os.printf("\n%s", m_indenter.cString());
            break;
        }
        case hkTypeManager::SUB_TYPE_CSTRING:
        {
            if (const char* s = value.asString())
            {
                hkStringBuf sb(s);
                sb.replace("&", "&amp;", hkStringBuf::REPLACE_ALL);
                sb.replace("<", "&lt;", hkStringBuf::REPLACE_ALL);
                sb.replace(">", "&gt;", hkStringBuf::REPLACE_ALL);
                os.write(sb.cString(), sb.getLength());
            }
            else
            {
                os.printf("<null/>");
            }
            break;
        }
        case hkTypeManager::SUB_TYPE_TUPLE:
        {
            if (t->isTuple() && t->getParent()->isReal() &&
                (t->m_extra == 4 || t->m_extra == 8 || t->m_extra == 12 || t->m_extra == 16))
            {
                int numReals = hkTypeManager_Type_getTupleSize(t);
                writeReals(os, value.asVec(), numReals);
                break;
            }
            // fall through
        }
        case hkTypeManager::SUB_TYPE_ARRAY:
        {
            if (t->getParent()->isClass())
            {
                hkDataArray a = value.asArray();
                m_indenter.push();
                for (int i = 0; i < a.getSize(); ++i)
                {
                    os.printf("\n%s<struct>", m_indenter.cString());
                    writeObjectMembers(a.asObjectAt(i), os);
                    os.printf("\n%s</struct>", m_indenter.cString());
                }
                m_indenter.pop();
                os.printf("\n%s", m_indenter.cString());
            }
            else
            {
                m_indenter.push();
                writeArray(value.asArray(), os);
                m_indenter.pop();
                os.printf("\n%s", m_indenter.cString());
            }
            break;
        }
        default:
        {
            break;
        }
    }
}

template void Context::writeValue<hkDataArray_Value>(const hkDataArray_Value& value, hkOstream& os);
