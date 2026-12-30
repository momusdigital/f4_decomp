// Functions of Havok/common/serialize/data/hkDataObjectImpl in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "shared/hkDataObject_Handle.h"

// @f4 0x1419381b0  Havok/common/serialize/data/hkDataObjectImpl.cpp:70
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkDataArrayImpl_set {
// src: PC_PDB_2019 0x1419381b0
// src: rebuilt from the listing and PDB layouts; virtual names/order from Havok 2014 SDK Common/Serialize/Data/hkDataObjectImpl.h:23-72 (hkDataRefCounted), :88-121 (hkDataArrayImpl), :180-235 (hkDataObjectImpl); SubType enum and Type helpers from Common/Serialize/TypeManager/hkTypeManager.h

#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif

struct _hkDataObject_MemberHandle;
class hkDataArrayImpl;
class hkDataObjectImpl;
class hkDataObject_Value;
class hkDataClassImpl;

class hkTypeManager
{
public:
    enum SubType { SUB_TYPE_INVALID, SUB_TYPE_VOID, SUB_TYPE_BYTE, SUB_TYPE_REAL, SUB_TYPE_INT, SUB_TYPE_CSTRING, SUB_TYPE_CLASS, SUB_TYPE_POINTER, SUB_TYPE_ARRAY, SUB_TYPE_TUPLE, SUB_TYPE_COUNT_OF };
    struct Type
    {
        hkTypeManager::SubType m_subType;   // 0x0
        hkTypeManager::Type* m_parent;   // 0x8
        const char* m_extra;   // 0x10
        hkBool isTuple() const { return m_subType == SUB_TYPE_TUPLE; }
        hkBool isReal() const { return m_subType == SUB_TYPE_REAL; }
        Type* getParent() const { return m_parent; }
        SubType getSubType() const { return m_subType; }

    };
};

extern "C" int hkTypeManager_Type_getTupleSize(const hkTypeManager::Type* self);
class hkDataRefCounted
{
public:
    virtual ~hkDataRefCounted();   // slot 0 (+0x0)
    void addReference() const { ++m_count; }
    void removeReference() const { if (--m_count == 0) delete this; }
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
    mutable unsigned short m_externalCount;   // 0x8
    mutable unsigned short m_memSizeAndFlags;   // 0xa
    mutable int m_count;   // 0xc
};

class hkDataObject;
class hkDataArray;

class hkDataObject_Value
{
public:
    hkInt64 asInt() const;
    hkReal asReal() const;
    hkDataObject asObject() const;
    const char* asString() const;
    hkDataArray asArray() const;
    const hkReal* asVec(int nreal) const;
    hkDataObjectImpl* m_impl;   // 0x0
    const _hkDataObject_MemberHandle* m_handle;   // 0x8
};

class hkDataObjectImpl : public hkDataRefCounted
{
public:
    typedef const _hkDataObject_MemberHandle* MemberHandle;
    typedef int Iterator;
    typedef hkDataObject_Value Value;
    virtual hkDataObject_Handle getHandle() const = 0;
    virtual const hkDataClassImpl* getClass() const = 0;
    virtual Value accessByName(const char* name) = 0;
    virtual hkBool32 hasMember(const char* name) const = 0;
    virtual Iterator getMemberIterator() const = 0;
    virtual hkBool32 isValid(Iterator it) const = 0;
    virtual Iterator getNextMember(Iterator it) const = 0;
    virtual const char* getMemberName(Iterator it) const = 0;
    virtual const Value getMemberValue(Iterator it) const = 0;
    virtual hkDataArrayImpl* asArray( MemberHandle handle ) = 0;
    virtual const char* asString( MemberHandle handle ) = 0;
    virtual hkInt64 asInt( MemberHandle handle ) = 0;
    virtual hkDataObjectImpl* asObject( MemberHandle handle ) = 0;
    virtual const hkReal* asVec( MemberHandle handle, int nreal ) = 0;
    virtual hkReal asReal( MemberHandle handle ) = 0;
};

class hkDataArrayImpl : public hkDataRefCounted
{
public:
    typedef hkTypeManager::Type* Type;
    virtual Type getType() const = 0;
    virtual void clear() = 0;
    virtual void reserve( int n ) = 0;
    virtual void setSize(int size) = 0;
    virtual int getSize() const = 0;
    virtual const hkDataClassImpl* getClass() const = 0;
    virtual void* getWorld() const = 0;
    virtual int asStridedBasicArray(void* arrOut) = 0;
    virtual int getUnderlyingIntegerSize() const;
    virtual hkDataArrayImpl* swizzleObjectMember(const char* name) const;
    virtual const hkReal* asVec(int index) const;
    virtual void setVec(int index, const hkReal* val);
    virtual const char* asString(int index) const;
    virtual void setString(int index, const char* val);
    virtual hkReal asReal(int index) const;
    virtual void setReal(int index, hkReal val);
    virtual int asInt(int index) const;
    virtual void setInt(int index, int val);
    virtual hkInt64 asInt64(int index) const;
    virtual void setInt64(int index, hkInt64 val);
    virtual hkDataObjectImpl* asObject(int index) const;
    virtual void setObject(int index, hkDataObjectImpl* val);
    virtual hkDataArrayImpl* asArray(int index) const;
    virtual void setArray(int index, hkDataArrayImpl* val);
    void set(int index, const hkDataObject_Value& val);
};

class hkDataObject
{
public:
    // src: Havok 2014 SDK Common/Serialize/Data/hkDataObject.inl:85-92 (ctor), :128-134 (dtor), hkDataObject.h:141 (getImplementation)
    __forceinline hkDataObject(hkDataObjectImpl* i) : m_impl(i) { if (m_impl) m_impl->addExternalReference(); }
    ~hkDataObject() { if (m_impl) m_impl->removeExternalReference(); }
    hkDataObjectImpl* getImplementation() { return m_impl; }
    hkDataObjectImpl* m_impl;
};

class hkDataArray
{
public:
    // src: Havok 2014 SDK Common/Serialize/Data/hkDataObject.inl:310-325
    __forceinline hkDataArray(hkDataArrayImpl* i) : m_impl(i) { if (m_impl) m_impl->addExternalReference(); }
    ~hkDataArray() { if (m_impl) m_impl->removeExternalReference(); }
    hkDataArrayImpl* getImplementation() { return m_impl; }
    hkDataArrayImpl* m_impl;
};

inline hkInt64 hkDataObject_Value::asInt() const
{
    return m_impl->asInt(m_handle);
}

inline hkReal hkDataObject_Value::asReal() const
{
    return m_impl->asReal(m_handle);
}

inline hkDataObject hkDataObject_Value::asObject() const
{
    return hkDataObject(m_impl->asObject(m_handle));
}

inline const char* hkDataObject_Value::asString() const
{
    return m_impl->asString(m_handle);
}

inline hkDataArray hkDataObject_Value::asArray() const
{
    return hkDataArray(m_impl->asArray(m_handle));
}

inline const hkReal* hkDataObject_Value::asVec(int nreal) const
{
    return m_impl->asVec(m_handle, nreal);
}

// src: ext\havok_2013_2\2013_2_0 (64bit)\havok2013\Source\Common\Serialize\Data\hkDataObjectImpl.cpp:69
void hkDataArrayImpl::set(int index, const hkDataObject_Value& val)
{
    Type type = getType();
    if (type->isTuple() && !type->getParent()->isReal())
    {
        setArray(index, val.asArray().getImplementation());
        return;
    }
    switch (getType()->getSubType())
    {
    case hkTypeManager::SUB_TYPE_BYTE:
    case hkTypeManager::SUB_TYPE_INT:
        setInt(index, (int)val.asInt());
        break;
    case hkTypeManager::SUB_TYPE_REAL:
        setReal(index, val.asReal());
        break;
    case hkTypeManager::SUB_TYPE_CLASS:
    case hkTypeManager::SUB_TYPE_POINTER:
        setObject(index, val.asObject().getImplementation());
        break;
    case hkTypeManager::SUB_TYPE_CSTRING:
        setString(index, val.asString());
        break;
    case hkTypeManager::SUB_TYPE_ARRAY:
        setArray(index, val.asArray().getImplementation());
        break;
    case hkTypeManager::SUB_TYPE_TUPLE:
        if (type->getParent()->isReal())
        {
            setVec(index, val.asVec(hkTypeManager_Type_getTupleSize(type)));
            break;
        }
    default:
        break;
    }
}
}   // namespace ns_hkDataArrayImpl_set
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141938370  Havok/common/serialize/data/hkDataObjectImpl.cpp:18
namespace ns_hkDataObjectImpl_assignValueImpl {
class hkDataArrayImpl;
class hkDataClassImpl;
class hkDataObject_Value;

// Havok 2014.1 hkTypeManager.h, only what this function uses.
class hkTypeManager : public hkReferencedObject
{
	public:
		enum SubType
		{
			SUB_TYPE_INVALID,
			SUB_TYPE_VOID,
			SUB_TYPE_BYTE,
			SUB_TYPE_REAL,
			SUB_TYPE_INT,
			SUB_TYPE_CSTRING,
			SUB_TYPE_CLASS,
			SUB_TYPE_POINTER,
			SUB_TYPE_ARRAY,
			SUB_TYPE_TUPLE,
			SUB_TYPE_COUNT_OF
		};

		struct Type
		{
			__forceinline Type* getParent() const { return m_parent; }
			__forceinline SubType getSubType() const { return m_subType; }
			__forceinline hkBool isReal() const { return m_subType == SUB_TYPE_REAL; }

			protected:
			SubType m_subType;
			Type* m_parent;
		};
};

// hkTypeManager::Type::getTupleSize (name missing from the shared map)
int hkTypeManager_Type_getTupleSize(const hkTypeManager::Type* type);

// Havok 2014.1 hkDataObjectDeclarations.h
struct _hkDataObject_MemberHandle;
typedef const _hkDataObject_MemberHandle* hkDataObject_MemberHandle;
typedef int hkDataObject_Iterator;
typedef hkTypeManager::Type* hkDataObject_Type;

struct hkDataClass_MemberInfo
{
	const char* m_name;
	const hkDataClassImpl* m_owner;
	hkTypeManager::Type* m_type;
	const void* m_valuePtr;
};

// Havok 2014.1 hkDataObjectImpl.h
class hkDataRefCounted
{
	public:
		virtual ~hkDataRefCounted() {}

		void addReference() const
		{
			++m_count;
		}

		void removeReference() const
		{
			if (--m_count == 0)
			{
				delete this;
			}
		}

		void addExternalReference() const
		{
			m_memSizeAndExternalCount = (m_memSizeAndExternalCount & 0xFFFF0000) | (((m_memSizeAndExternalCount & 0xFFFF) + 1) & 0xFFFF);
			addReference();
		}

		void removeExternalReference() const
		{
			m_memSizeAndExternalCount = (m_memSizeAndExternalCount & 0xFFFF0000) | (((m_memSizeAndExternalCount & 0xFFFF) - 1) & 0xFFFF);
			removeReference();
		}

		mutable hkUint32 m_memSizeAndExternalCount;
		mutable hkInt32 m_count;
};

class hkDataObjectImpl : public hkDataRefCounted
{
	public:
		typedef hkDataObject_Iterator Iterator;
		typedef hkDataObject_MemberHandle MemberHandle;
		typedef hkDataObject_Handle Handle;
		typedef hkDataObject_Value Value;

		virtual Handle getHandle() const = 0;
		virtual const hkDataClassImpl* getClass() const = 0;
		virtual Value accessByName(const char* name) = 0;
		virtual hkBool32 hasMember(const char* name) const = 0;
		virtual Iterator getMemberIterator() const = 0;
		virtual hkBool32 isValid(Iterator it) const = 0;
		virtual Iterator getNextMember(Iterator it) const = 0;
		virtual const char* getMemberName(Iterator it) const = 0;
		virtual const Value getMemberValue(Iterator it) const = 0;
		virtual hkDataArrayImpl* asArray( MemberHandle handle ) = 0;
		virtual const char* asString( MemberHandle handle ) = 0;
		virtual hkInt64 asInt( MemberHandle handle ) = 0;
		virtual hkDataObjectImpl* asObject( MemberHandle handle ) = 0;
		virtual const hkReal* asVec( MemberHandle handle, int nreal ) = 0;
		virtual hkReal asReal( MemberHandle handle ) = 0;
		virtual void assign( MemberHandle handle, const Value& valueIn ) = 0;
		virtual void assign( MemberHandle handle, hkDataObjectImpl* value ) = 0;
		virtual void assign( MemberHandle handle, hkDataArrayImpl* value ) = 0;
		virtual void assign( MemberHandle handle, const char* value ) = 0;
		virtual void assign( MemberHandle handle, hkReal r ) = 0;
		virtual void assign( MemberHandle handle, hkHalf r ) = 0;
		virtual void assign( MemberHandle handle, const hkReal* r, int nreal ) = 0;
		virtual void assign( MemberHandle handle, int valueIn ) = 0;
		virtual void assign( MemberHandle handle, hkInt64 valueIn ) = 0;
		virtual void getMemberInfo(MemberHandle handle, hkDataClass_MemberInfo& infoOut) = 0;
		virtual hkBool32 isSet(MemberHandle handle) = 0;
		virtual hkBool32 createdDuringPatching() const = 0;
		virtual void destroy() = 0;
		virtual void destroyMember( const char* name ) = 0;
		virtual void getAllMemberHandles(hkArrayBase<MemberHandle>& handles) const = 0;

		static void __cdecl assignValueImpl( hkDataObjectImpl* dstObj, MemberHandle handle, const Value& valueIn );
};

// Havok 2014.1 hkDataObject.h, hkDataObject.inl, only what this function uses.
class hkDataObject
{
	public:
		__forceinline hkDataObject(hkDataObjectImpl* i)
			: m_impl(i)
		{
			if( m_impl )
			{
				m_impl->addExternalReference();
			}
		}

		__forceinline ~hkDataObject()
		{
			if( m_impl )
			{
				m_impl->removeExternalReference();
			}
		}

		hkDataObjectImpl* getImplementation() { return m_impl; }

	protected:
		hkDataObjectImpl* m_impl;
};

class hkDataObject_Value
{
	public:
		typedef hkDataObject_MemberHandle MemberHandle;
		typedef hkDataObject_Type Type;

		Type getType() const;

		__forceinline hkInt64 asInt64() const
		{
			return m_impl->asInt(m_handle);
		}

		__forceinline int asInt() const
		{
			return (int)asInt64();
		}

		__forceinline const hkReal* asVec(int n) const
		{
			return m_impl->asVec(m_handle, n);
		}

		__forceinline const char* asString() const
		{
			return m_impl->asString(m_handle);
		}

		__forceinline hkDataObject asObject() const
		{
			return hkDataObject( m_impl->asObject(m_handle) );
		}

		__forceinline hkReal asReal() const
		{
			return m_impl->asReal(m_handle);
		}

		hkDataObjectImpl* m_impl;
		MemberHandle m_handle;
};

// src: PC_PDB_2019 0x141938370
void hkDataObjectImpl::assignValueImpl( hkDataObjectImpl* dstObj, MemberHandle handle, const Value& valueIn )
{
	hkDataObject_Type type = valueIn.getType();
	switch( type->getSubType() )
	{
		case hkTypeManager::SUB_TYPE_CLASS:
		case hkTypeManager::SUB_TYPE_POINTER:
		{
			dstObj->assign( handle, valueIn.asObject().getImplementation() );
			break;
		}
		case hkTypeManager::SUB_TYPE_BYTE:
		case hkTypeManager::SUB_TYPE_INT:
		{
			dstObj->assign( handle, valueIn.asInt() );
			break;
		}
		case hkTypeManager::SUB_TYPE_REAL:
		{
			dstObj->assign( handle, valueIn.asReal() );
			break;
		}
		case hkTypeManager::SUB_TYPE_TUPLE:
		{
			if( type->getParent()->isReal() )
			{
				const int numReals = hkTypeManager_Type_getTupleSize(type);
				dstObj->assign( handle, valueIn.asVec(numReals), numReals );
			}
			break;
		}
		case hkTypeManager::SUB_TYPE_CSTRING:
		{
			dstObj->assign( handle, valueIn.asString() );
			break;
		}
		case hkTypeManager::SUB_TYPE_ARRAY:
		default:
		{
			break;
		}
	}
}
}   // namespace ns_hkDataObjectImpl_assignValueImpl
