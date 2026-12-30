// Functions of Havok/common/serialize/data/util/hkDataWorldCloner in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "shared/hkDataObject_Handle.h"
#include "types/hkDataWorld.h"
#include "types/hkStridedBasicArray.h"

// @f4 0x14193ce00  Havok/common/serialize/data/util/hkDataWorldCloner.cpp:71
namespace ns_hkDataWorldCloner_copyArray {
class hkDataClassImpl;

// Havok 2014.1 hkTypeManager.h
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

			protected:
			SubType m_subType;
			Type* m_parent;
		};
};

// hkTypeManager::Type::getTupleSize (not in the shared map)
extern "C" int hkTypeManager_Type_getTupleSize(const hkTypeManager::Type* type);

// Havok 2014.1 hkDataObjectDeclarations.h
typedef hkTypeManager::Type* hkDataObject_Type;

struct hkDataClass_MemberInfo
{
	hkDataClass_MemberInfo() : m_name(0), m_owner(0), m_type(0), m_valuePtr(0) {}
	const char* m_name;
	const hkDataClassImpl* m_owner;
	hkTypeManager::Type* m_type;
	const void *m_valuePtr;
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
};

class hkDataArrayImpl : public hkDataRefCounted
{
	public:
		typedef hkDataObject_Type Type;

		virtual Type getType() const = 0;
		virtual void clear() = 0;
		virtual void reserve( int n ) = 0;
		virtual void setSize(int size) = 0;
		virtual int getSize() const = 0;
		virtual const hkDataClassImpl* getClass() const = 0;
		virtual hkDataWorld* getWorld() const = 0;
		virtual hkResult asStridedBasicArray(hkStridedBasicArray& arrOut) = 0;
		virtual int getUnderlyingIntegerSize() const { return 0; }
		virtual hkDataArrayImpl* swizzleObjectMember(const char* name) const { return 0; }
		virtual const hkReal* asVec(int index) const { return 0; }
		virtual void setVec(int index, const hkReal* val) {}
		virtual const char* asString(int index) const { return 0; }
		virtual void setString(int index, const char* val) {}
		virtual hkReal asReal(int index) const { return 0; }
		virtual void setReal(int index, hkReal val) {}
		virtual int asInt(int index) const { return 0; }
		virtual void setInt(int index, int val) {}
		virtual hkInt64 asInt64(int index) const { return 0; }
		virtual void setInt64(int index, hkInt64 val) {}
		virtual hkDataObjectImpl* asObject(int index) const { return 0; }
		virtual void setObject(int index, hkDataObjectImpl* val) {}
		virtual hkDataArrayImpl* asArray(int index) const { return 0; }
		virtual void setArray(int index, hkDataArrayImpl* val) {}
};

class hkDataClassImpl : public hkDataRefCounted
{
	public:
		typedef hkDataClass_MemberInfo MemberInfo;

		virtual const hkDataWorld* getWorld() const = 0;
		virtual const char* getName() const = 0;
		virtual int getVersion() const = 0;
		virtual hkDataClassImpl* getParent() const = 0;
		virtual hkBool isSuperClass(const hkDataClassImpl* k) const = 0;
		virtual int getNumDeclaredMembers() const = 0;
		virtual void getDeclaredMemberInfo(int i, MemberInfo& info) const = 0;
		virtual int getDeclaredMemberIndexByName(const char* name) const = 0;
		virtual int getNumMembers() const = 0;
		virtual void getMemberInfo(int i, MemberInfo& info) const = 0;
		virtual int getMemberIndexByName(const char* name) const = 0;
		virtual void getAllMemberInfo(hkArrayBase<MemberInfo>& infos) const = 0;
};

// Havok 2014.1 hkDataObject.h, hkDataObject.inl
class hkDataClass
{
	public:
		typedef hkDataClass_MemberInfo MemberInfo;

		__forceinline hkDataClass( hkDataClassImpl* impl ) : m_impl(impl) {}
		__forceinline ~hkDataClass() {}
		__forceinline int getNumMembers() const { return m_impl->getNumMembers(); }
		__forceinline void getAllMemberInfo(hkArrayBase<MemberInfo>& members) const { m_impl->getAllMemberInfo(members); }

	protected:
		hkDataClassImpl* m_impl;
};

class hkDataObject
{
	public:
		typedef hkDataObject_Type Type;

		__forceinline explicit hkDataObject(hkDataObjectImpl* i) : m_impl(i)
		{
			if( m_impl )
			{
				m_impl->addExternalReference();
			}
		}
		__forceinline hkDataObject(const hkDataObject& o) : m_impl(o.m_impl)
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
		const hkDataObjectImpl* getImplementation() const { return m_impl; }

	protected:
		hkDataObjectImpl* m_impl;
};

class hkDataArray;

class hkDataArray_Value
{
	public:
		typedef hkDataObject_Type Type;

		__forceinline void operator=(int i) { m_impl->setInt(m_index, i); }
		__forceinline void operator=(hkReal r) { m_impl->setReal(m_index, r); }
		__forceinline void operator=(const hkDataObject& obj) { m_impl->setObject(m_index, const_cast<hkDataObjectImpl*>(obj.getImplementation()) ); }
		__forceinline void operator=(const char* s) { m_impl->setString(m_index, s); }

		__forceinline int asInt() const { return (int)m_impl->asInt(m_index); }
		__forceinline hkReal asReal() const { return m_impl->asReal(m_index); }
		__forceinline hkDataObject asObject() const { return hkDataObject( m_impl->asObject(m_index) ); }
		__forceinline hkDataArray asArray() const;
		__forceinline const char* asString() const { return m_impl->asString(m_index); }
		__forceinline const hkReal* asVec(int nreal) const { return m_impl->asVec(m_index); }
		__forceinline void setVec(const hkReal* ra, int nreal) { m_impl->setVec(m_index, ra); }

	private:
		friend class hkDataArray;
		hkDataArray_Value(hkDataArrayImpl* impl, int idx) : m_impl(impl), m_index(idx) {}
		hkDataArrayImpl* m_impl;
		int m_index;
};

class hkDataArray
{
	public:
		typedef hkDataObject::Type Type;
		typedef hkDataArray_Value Value;

		__forceinline explicit hkDataArray( hkDataArrayImpl* i ) : m_impl(i)
		{
			if( m_impl )
			{
				m_impl->addExternalReference();
			}
		}
		__forceinline ~hkDataArray()
		{
			if( m_impl )
			{
				m_impl->removeExternalReference();
			}
		}
		__forceinline int getSize() const { return m_impl->getSize(); }
		__forceinline void setSize(int n) { m_impl->setSize(n); }
		__forceinline Value operator[](int i) { return Value( m_impl, i ); }
		__forceinline const Value operator[](int i) const { return Value( m_impl, i ); }
		__forceinline Type getType() const { return m_impl->getType(); }
		__forceinline hkDataClass getClass() const { return const_cast<hkDataClassImpl*>(m_impl->getClass()); }
		__forceinline hkDataArray swizzleObjectMember(const char* name) const { return hkDataArray( m_impl->swizzleObjectMember( name ) ); }

	private:
		hkDataArrayImpl* m_impl;
};

__forceinline hkDataArray hkDataArray_Value::asArray() const
{
	return hkDataArray( m_impl->asArray(m_index) );
}

// Havok 2014.1 hkDataWorldCloner.h
class hkDataWorldCloner
{
	protected:
		template<typename Value>
		void copySimpleValue(Value dst, const Value& src );
		void copyArray( hkDataArray& dst, const hkDataArray& src, int arraySize);
		hkDataObject copyObject( const hkDataObject& srcObject );

	protected:
		typedef hkMap<hkDataObject_Handle, hkDataObject_Handle> Map;

		hkDataWorld& m_dstWorld;
		const hkDataWorld& m_srcWorld;
		Map m_copied;
};

// src: PC_PDB_2019 0x14193ce00
void hkDataWorldCloner::copyArray( hkDataArray& dst, const hkDataArray& src, int arraySize)
{
	hkDataObject::Type dstType = dst.getType();
	switch( dstType->getSubType() )
	{
		case hkTypeManager::SUB_TYPE_BYTE:
		case hkTypeManager::SUB_TYPE_INT:
		{
			for( int i = 0; i < arraySize; ++i )
			{
				dst[i] = src[i].asInt();
			}
			break;
		}
		case hkTypeManager::SUB_TYPE_REAL:
		{
			for( int i = 0; i < arraySize; ++i )
			{
				dst[i] = src[i].asReal();
			}
			break;
		}
		case hkTypeManager::SUB_TYPE_TUPLE:
		{
			int tupleSize = hkTypeManager_Type_getTupleSize(dstType);
			if( dstType->getParent()->getSubType() == hkTypeManager::SUB_TYPE_REAL )
			{
				for( int i = 0; i < arraySize; ++i )
				{
					dst[i].setVec( src[i].asVec(tupleSize), tupleSize );
				}
			}
			else
			{
				dst.setSize(arraySize);
				for( int i = 0; i < arraySize; ++i )
				{
					hkDataArray srcChild = src[i].asArray();
					hkDataArray da = dst[i].asArray();
					da.setSize(tupleSize);
					copyArray(da, srcChild, tupleSize);
				}
			}
			break;
		}
		case hkTypeManager::SUB_TYPE_ARRAY:
		{
			dst.setSize(arraySize);
			for( int i = 0; i < arraySize; ++i )
			{
				hkDataArray da = dst[i].asArray();
				hkDataArray srcChild = src[i].asArray();
				da.setSize(srcChild.getSize());
				copyArray(da, srcChild, srcChild.getSize());
			}
			break;
		}
		case hkTypeManager::SUB_TYPE_POINTER:
		{
			dst.setSize(arraySize);
			for( int i = 0; i < arraySize; ++i )
			{
				dst[i] = copyObject(src[i].asObject());
			}
			break;
		}
		case hkTypeManager::SUB_TYPE_CLASS:
		{
			dst.setSize(arraySize);
			hkDataClass srcClass = src.getClass();
			int numMembers = srcClass.getNumMembers();
			hkArray<hkDataClass::MemberInfo>::Temp minfos(numMembers);
			minfos.setSizeUnchecked(numMembers);
			srcClass.getAllMemberInfo(minfos);
			for( int memberIndex = 0; memberIndex < numMembers; ++memberIndex )
			{
				const hkDataClass::MemberInfo& mi = minfos[memberIndex];
				hkTypeManager::Type* mtype = mi.m_type;
				if( mtype->getSubType() == hkTypeManager::SUB_TYPE_ARRAY ||
					(mtype->getSubType() == hkTypeManager::SUB_TYPE_TUPLE && mtype->getParent()->getSubType() != hkTypeManager::SUB_TYPE_REAL) )
				{
					hkDataArray da = dst.swizzleObjectMember(mi.m_name);
					hkDataArray srcChild = src.swizzleObjectMember(mi.m_name);
					da.setSize(srcChild.getSize());
					copyArray(da, srcChild, srcChild.getSize());
				}
				else if( mtype->getSubType() != hkTypeManager::SUB_TYPE_VOID )
				{
					hkDataArray da = dst.swizzleObjectMember(mi.m_name);
					hkDataArray srcChild = src.swizzleObjectMember(mi.m_name);
					for( int i = 0; i < arraySize; ++i )
					{
						copySimpleValue(da[i], srcChild[i]);
					}
				}
			}
			break;
		}
		case hkTypeManager::SUB_TYPE_CSTRING:
		{
			for( int i = 0; i < arraySize; ++i )
			{
				dst[i] = src[i].asString();
			}
			break;
		}
		default:
		{
			break;
		}
	}
}
}   // namespace ns_hkDataWorldCloner_copyArray

// @f4 0x14193d550  Havok/common/serialize/data/util/hkDataWorldCloner.cpp:212
namespace ns_hkDataWorldCloner_copyValue {
// Source: disassembly of 0x14193d550 and 0x14193ce00 + Havok 2014.1 hkTypeManager.h, hkDataObjectDeclarations.h, hkDataObjectImpl.h, hkDataObject.h/.inl, hkDataWorldCloner.h (kit SDK copy); bodies written from the game's code

class hkDataWorld;
class hkDataClassImpl;
struct hkStridedBasicArray;

// Havok 2014.1 hkTypeManager.h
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
			__forceinline hkBool isTuple() const { return m_subType == SUB_TYPE_TUPLE; }
			__forceinline hkBool isArray() const { return m_subType == SUB_TYPE_ARRAY; }
			__forceinline hkBool isReal() const { return m_subType == SUB_TYPE_REAL; }

			protected:
			SubType m_subType;
			Type* m_parent;
			union
			{
				const char* m_name;
				int m_size;
			} m_extra;
		};
};

// hkTypeManager::Type::getTupleSize (name missing from the shared map)
int hkTypeManager_Type_getTupleSize(const hkTypeManager::Type* type);

// Havok 2014.1 hkDataObjectDeclarations.h
struct _hkDataObject_MemberHandle;
typedef const _hkDataObject_MemberHandle* hkDataObject_MemberHandle;
typedef int hkDataObject_Iterator;
class hkDataObject_Value;
class hkDataArrayImpl;

typedef hkTypeManager::Type* hkDataObject_Type;

struct hkDataClass_MemberInfo
{
	hkDataClass_MemberInfo() : m_name(0), m_owner(0), m_type(0), m_valuePtr(0) {}
	const char* m_name;
	const hkDataClassImpl* m_owner;
	hkTypeManager::Type* m_type;
	const void *m_valuePtr;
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
		virtual hkDataArrayImpl* asArray(MemberHandle handle) = 0;
};
class hkDataArrayImpl : public hkDataRefCounted
{
	public:
		typedef hkDataObject_Type Type;

		virtual Type getType() const = 0;
		virtual void clear() = 0;
		virtual void reserve( int n ) = 0;
		virtual void setSize(int size) = 0;
		virtual int getSize() const = 0;
		virtual const hkDataClassImpl* getClass() const = 0;
		virtual hkDataWorld* getWorld() const = 0;
		virtual hkResult asStridedBasicArray(hkStridedBasicArray& arrOut) = 0;
		virtual int getUnderlyingIntegerSize() const { return 0; }
		virtual hkDataArrayImpl* swizzleObjectMember(const char* name) const { return 0; }
		virtual const hkReal* asVec(int index) const { return 0; }
		virtual void setVec(int index, const hkReal* val) {}
		virtual const char* asString(int index) const { return 0; }
		virtual void setString(int index, const char* val) {}
		virtual hkReal asReal(int index) const { return 0; }
		virtual void setReal(int index, hkReal val) {}
		virtual int asInt(int index) const { return 0; }
		virtual void setInt(int index, int val) {}
		virtual hkInt64 asInt64(int index) const { return 0; }
		virtual void setInt64(int index, hkInt64 val) {}
		virtual hkDataObjectImpl* asObject(int index) const { return 0; }
		virtual void setObject(int index, hkDataObjectImpl* val) {}
		virtual hkDataArrayImpl* asArray(int index) const { return 0; }
		virtual void setArray(int index, hkDataArrayImpl* val) {}
};

class hkDataClassImpl : public hkDataRefCounted
{
	public:
		typedef hkDataClass_MemberInfo MemberInfo;

		virtual const hkDataWorld* getWorld() const = 0;
		virtual const char* getName() const = 0;
		virtual int getVersion() const = 0;
		virtual hkDataClassImpl* getParent() const = 0;
		virtual hkBool isSuperClass(const hkDataClassImpl* k) const = 0;
		virtual int getNumDeclaredMembers() const = 0;
		virtual void getDeclaredMemberInfo(int i, MemberInfo& info) const = 0;
		virtual int getDeclaredMemberIndexByName(const char* name) const = 0;
		virtual int getNumMembers() const = 0;
		virtual void getMemberInfo(int i, MemberInfo& info) const = 0;
		virtual int getMemberIndexByName(const char* name) const = 0;
		virtual void getAllMemberInfo(hkArrayBase<MemberInfo>& infos) const = 0;
};

// Havok 2014.1 hkDataObject.h, hkDataObject.inl
class hkDataClass
{
	public:
		typedef hkDataClass_MemberInfo MemberInfo;

		__forceinline hkDataClass( hkDataClassImpl* impl ) : m_impl(impl) {}
		__forceinline ~hkDataClass() {}
		__forceinline int getNumMembers() const { return m_impl->getNumMembers(); }
		__forceinline void getAllMemberInfo(hkArrayBase<MemberInfo>& members) const { m_impl->getAllMemberInfo(members); }

	protected:
		hkDataClassImpl* m_impl;
};

class hkDataArray;

class hkDataObject_Value
{
	public:
		typedef hkDataObject_MemberHandle MemberHandle;

		void operator=(const hkDataObject_Value& l);
		__forceinline hkDataArray asArray() const;

		hkDataObject_Value(hkDataObjectImpl* impl, MemberHandle handle) : m_impl(impl), m_handle(handle) {}
		hkDataObjectImpl* m_impl;
		MemberHandle m_handle;
};

class hkDataObject
{
	public:
		typedef hkDataObject_Type Type;
		typedef hkDataObject_Value Value;
		__forceinline explicit hkDataObject(hkDataObjectImpl* i) : m_impl(i)
		{
			if( m_impl )
			{
				m_impl->addExternalReference();
			}
		}
		__forceinline hkDataObject(const hkDataObject& o) : m_impl(o.m_impl)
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
		const hkDataObjectImpl* getImplementation() const { return m_impl; }
		__forceinline Value operator[](const char* name) { return m_impl->accessByName(name); }
		__forceinline const Value operator[](const char* name) const { return m_impl->accessByName(name); }

	protected:
		hkDataObjectImpl* m_impl;
};

class hkDataArray_Value
{
	public:
		typedef hkDataObject_Type Type;

		__forceinline void operator=(int i) { m_impl->setInt(m_index, i); }
		__forceinline void operator=(hkReal r) { m_impl->setReal(m_index, r); }
		__forceinline void operator=(const hkDataObject& obj) { m_impl->setObject(m_index, const_cast<hkDataObjectImpl*>(obj.getImplementation()) ); }
		__forceinline void operator=(const char* s) { m_impl->setString(m_index, s); }

		__forceinline int asInt() const { return (int)m_impl->asInt(m_index); }
		__forceinline hkReal asReal() const { return m_impl->asReal(m_index); }
		__forceinline hkDataObject asObject() const { return hkDataObject( m_impl->asObject(m_index) ); }
		__forceinline hkDataArray asArray() const;
		__forceinline const char* asString() const { return m_impl->asString(m_index); }
		__forceinline const hkReal* asVec(int nreal) const { return m_impl->asVec(m_index); }
		__forceinline void setVec(const hkReal* ra, int nreal) { m_impl->setVec(m_index, ra); }

	private:
		friend class hkDataArray;
		hkDataArray_Value(hkDataArrayImpl* impl, int idx) : m_impl(impl), m_index(idx) {}
		hkDataArrayImpl* m_impl;
		int m_index;
};

class hkDataArray
{
	public:
		typedef hkDataObject::Type Type;
		typedef hkDataArray_Value Value;

		__forceinline explicit hkDataArray( hkDataArrayImpl* i ) : m_impl(i)
		{
			if( m_impl )
			{
				m_impl->addExternalReference();
			}
		}
		__forceinline ~hkDataArray()
		{
			if( m_impl )
			{
				m_impl->removeExternalReference();
			}
		}
		__forceinline int getSize() const { return m_impl->getSize(); }
		__forceinline void setSize(int n) { m_impl->setSize(n); }
		__forceinline Value operator[](int i) { return Value( m_impl, i ); }
		__forceinline const Value operator[](int i) const { return Value( m_impl, i ); }
		__forceinline Type getType() const { return m_impl->getType(); }
		__forceinline hkDataClass getClass() const { return const_cast<hkDataClassImpl*>(m_impl->getClass()); }
		__forceinline hkDataArray swizzleObjectMember(const char* name) const { return hkDataArray( m_impl->swizzleObjectMember( name ) ); }

	private:
		hkDataArrayImpl* m_impl;
};

__forceinline hkDataArray hkDataObject_Value::asArray() const
{
	return hkDataArray(m_impl->asArray(m_handle));
}

__forceinline hkDataArray hkDataArray_Value::asArray() const
{
	return hkDataArray( m_impl->asArray(m_index) );
}

// Havok 2014.1 hkDataWorldCloner.h
class hkDataWorldCloner
{
	protected:
		template<typename Value>
		void copySimpleValue(Value dst, const Value& src );
		void copyArray( hkDataArray& dst, const hkDataArray& src, int arraySize);
		void copyValue( hkDataObject& dstObj, const hkDataObject& srcObj, const hkDataClass_MemberInfo& minfo );
		hkDataObject copyObject( const hkDataObject& srcObject );

	protected:
		typedef hkMap<hkDataObject_Handle, hkDataObject_Handle> Map;

		hkDataWorld& m_dstWorld;
		const hkDataWorld& m_srcWorld;
		Map m_copied;
};

// hkDataWorldCloner.cpp: copyArray comes first in the unit
// @f4-second-body 0x14193ce00
void hkDataWorldCloner::copyArray( hkDataArray& dst, const hkDataArray& src, int arraySize)
{
	hkDataObject::Type dstType = dst.getType();
	switch( dstType->getSubType() )
	{
		case hkTypeManager::SUB_TYPE_BYTE:
		case hkTypeManager::SUB_TYPE_INT:
		{
			for( int i = 0; i < arraySize; ++i )
			{
				dst[i] = src[i].asInt();
			}
			break;
		}
		case hkTypeManager::SUB_TYPE_REAL:
		{
			for( int i = 0; i < arraySize; ++i )
			{
				dst[i] = src[i].asReal();
			}
			break;
		}
		case hkTypeManager::SUB_TYPE_TUPLE:
		{
			int tupleSize = hkTypeManager_Type_getTupleSize(dstType);
			if( dstType->getParent()->getSubType() == hkTypeManager::SUB_TYPE_REAL )
			{
				for( int i = 0; i < arraySize; ++i )
				{
					dst[i].setVec( src[i].asVec(tupleSize), tupleSize );
				}
			}
			else
			{
				dst.setSize(arraySize);
				for( int i = 0; i < arraySize; ++i )
				{
					hkDataArray srcChild = src[i].asArray();
					hkDataArray dstChild = dst[i].asArray();
					dstChild.setSize(tupleSize);
					copyArray(dstChild, srcChild, tupleSize);
				}
			}
			break;
		}
		case hkTypeManager::SUB_TYPE_ARRAY:
		{
			dst.setSize(arraySize);
			for( int i = 0; i < arraySize; ++i )
			{
				hkDataArray dstChild = dst[i].asArray();
				hkDataArray srcChild = src[i].asArray();
				dstChild.setSize(srcChild.getSize());
				copyArray(dstChild, srcChild, srcChild.getSize());
			}
			break;
		}
		case hkTypeManager::SUB_TYPE_POINTER:
		{
			dst.setSize(arraySize);
			for( int i = 0; i < arraySize; ++i )
			{
				dst[i] = copyObject(src[i].asObject());
			}
			break;
		}
		case hkTypeManager::SUB_TYPE_CLASS:
		{
			dst.setSize(arraySize);
			hkDataClass srcClass = src.getClass();
			int numMembers = srcClass.getNumMembers();
			hkArray<hkDataClass::MemberInfo>::Temp minfos(numMembers);
			minfos.setSizeUnchecked(numMembers);
			srcClass.getAllMemberInfo(minfos);
			for( int memberIndex = 0; memberIndex < numMembers; ++memberIndex )
			{
				const hkDataClass::MemberInfo& mi = minfos[memberIndex];
				hkTypeManager::Type* mtype = mi.m_type;
				if( mtype->getSubType() == hkTypeManager::SUB_TYPE_ARRAY ||
					(mtype->getSubType() == hkTypeManager::SUB_TYPE_TUPLE && mtype->getParent()->getSubType() != hkTypeManager::SUB_TYPE_REAL) )
				{
					hkDataArray dstChild = dst.swizzleObjectMember(mi.m_name);
					hkDataArray srcChild = src.swizzleObjectMember(mi.m_name);
					dstChild.setSize(srcChild.getSize());
					copyArray(dstChild, srcChild, srcChild.getSize());
				}
				else if( mtype->getSubType() != hkTypeManager::SUB_TYPE_VOID )
				{
					hkDataArray dstChild = dst.swizzleObjectMember(mi.m_name);
					hkDataArray srcChild = src.swizzleObjectMember(mi.m_name);
					for( int i = 0; i < arraySize; ++i )
					{
						copySimpleValue(dstChild[i], srcChild[i]);
					}
				}
			}
			break;
		}
		case hkTypeManager::SUB_TYPE_CSTRING:
		{
			for( int i = 0; i < arraySize; ++i )
			{
				dst[i] = src[i].asString();
			}
			break;
		}
		default:
		{
			break;
		}
	}
}

// src: PC_PDB_2019 0x14193d550
void hkDataWorldCloner::copyValue(hkDataObject& dstObj, const hkDataObject& srcObj, const hkDataClass_MemberInfo& minfo)
{
	hkTypeManager::Type* type = minfo.m_type;
	if (type->isTuple() && !type->getParent()->isReal())
	{
		hkDataArray src = srcObj[minfo.m_name].asArray();
		hkDataArray dst = dstObj[minfo.m_name].asArray();
		dst.setSize(hkTypeManager_Type_getTupleSize(minfo.m_type));
		copyArray(dst, src, hkTypeManager_Type_getTupleSize(minfo.m_type));
	}
	else if (type->isArray())
	{
		hkDataArray src = srcObj[minfo.m_name].asArray();
		hkDataArray dst = dstObj[minfo.m_name].asArray();
		dst.setSize(src.getSize());
		copyArray(dst, src, src.getSize());
	}
	else
	{
		copySimpleValue(dstObj[minfo.m_name], srcObj[minfo.m_name]);
	}
}
}   // namespace ns_hkDataWorldCloner_copyValue

// @f4 0x14193d770  Havok/common/serialize/data/util/hkDataWorldCloner.cpp:236
namespace ns_hkDataWorldCloner_findDestClass {
extern hkContainerTempAllocator::Allocator hkContainerTempAllocator_s_alloc;
class hkTypeManager {
public:
    struct Type { int m_subType; Type* findTerminal(); };
    Type* copyType(Type*);
};
extern const char* hkTypeManager_Type_getTypeName(hkTypeManager::Type*);
class hkDataClassImpl;
struct hkDataClass_MemberInfo {
    const char* m_name;
    hkDataClassImpl* m_owner;
    hkTypeManager::Type* m_type;
    const void* m_valuePtr;
    hkDataClass_MemberInfo() : m_name(0), m_owner(0), m_type(0), m_valuePtr(0) {}
};
class hkDataClass {
public:
    struct Cinfo {
        struct Member { const char* name; hkTypeManager::Type* type; const void* valuePtr; };
        const char* name;
        int version;
        const char* parent;
        hkArray<Member> members;
    };
    hkDataClassImpl* m_impl;
    hkDataClass(hkDataClassImpl* impl) : m_impl(impl) {}
    ~hkDataClass() {}
    hkDataClass getParent() const;
    void getCinfo(Cinfo&) const;
};
class hkDataWorld;
class hkDataClassImpl {
public:
    virtual ~hkDataClassImpl();
    virtual const hkDataWorld* getWorld() const = 0;
    virtual const char* getName() const = 0;
    virtual int getVersion() const = 0;
    virtual hkDataClassImpl* getParent() const = 0;
    virtual bool isSuperClass(const hkDataClassImpl*) const = 0;
    virtual int getNumDeclaredMembers() const = 0;
    virtual void getDeclaredMemberInfo(int,hkDataClass_MemberInfo&) const = 0;
    virtual int getDeclaredMemberIndexByName(const char*) const = 0;
    virtual int getNumMembers() const = 0;
    virtual void getMemberInfo(int,hkDataClass_MemberInfo&) const = 0;
};
inline hkDataClass hkDataClass::getParent() const { return m_impl->getParent(); }
class hkDataWorld {
public:
    struct Operations {
        void* beforeNewClass[4];
        hkDataClassImpl* (*newClass)(hkDataWorld*, const hkDataClass::Cinfo&);
        void* objectOperations[5];
        hkDataClassImpl* (*findClass)(const hkDataWorld*, const char*);
        void* findObject;
        hkTypeManager& (*getTypeManager)(hkDataWorld*);
    } *ops;
};
struct CinfoTempAllocator {
    hkMemoryAllocator& get(const void*) const { return hkContainerTempAllocator_s_alloc; }
};
class hkDataWorldCloner {
    hkDataWorld& m_dstWorld;
    const hkDataWorld& m_srcWorld;
protected:
    hkDataClassImpl* findDestClass(const char* classname);
};
// src: PC_PDB_2019 0x14193d770
hkDataClassImpl* hkDataWorldCloner::findDestClass(const char* classname) {
    hkDataClassImpl* existing = m_dstWorld.ops->findClass(&m_dstWorld,classname);
    if (existing) return existing;
    hkArray<hkDataClass::Cinfo,CinfoTempAllocator> cinfos;
    cinfos.reserve(10);
    for (const char* name = classname; name && !m_dstWorld.ops->findClass(&m_dstWorld,name); ) {
        hkDataClass sc(m_srcWorld.ops->findClass(&m_srcWorld,name));
        sc.getCinfo(cinfos.expandOne());
        name = sc.getParent().m_impl ? sc.getParent().m_impl->getName() : 0;
    }
    for (int i = cinfos.getSize() - 1; i >= 0; --i) {
        hkDataClass::Cinfo dstInfo;
        const hkDataClass::Cinfo& info = cinfos[i];
        dstInfo.name = info.name;
        dstInfo.version = info.version;
        dstInfo.parent = info.parent;
        const int count = info.members.getSize();
        dstInfo.members.setSize(count);
        for (int m = 0; m < count; ++m) {
            const hkDataClass::Cinfo::Member& source = info.members[m];
            hkDataClass::Cinfo::Member& member = dstInfo.members[m];
            member = source;
            member.type = m_dstWorld.ops->getTypeManager(&m_dstWorld).copyType(source.type);
        }
        m_dstWorld.ops->newClass(&m_dstWorld,dstInfo);
    }
    hkDataClassImpl* sc = m_srcWorld.ops->findClass(&m_srcWorld,classname);
    for (int i = 0; i < sc->getNumMembers(); ++i) {
        hkDataClass_MemberInfo minfo;
        sc->getMemberInfo(i,minfo);
        hkTypeManager::Type* t = minfo.m_type->findTerminal();
        if (t->m_subType == 6) findDestClass(hkTypeManager_Type_getTypeName(t));
    }
    return m_dstWorld.ops->findClass(&m_dstWorld,classname);
}
}   // namespace ns_hkDataWorldCloner_findDestClass

// @f4 0x14193dd40  Havok/common/serialize/data/util/hkDataWorldCloner.cpp:316
namespace ns_hkDataWorldCloner_copyObjectMembers {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void bufFree(void* p, int numBytes);    // 0x20
};

extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;

struct hkContainerTempAllocator
{
    static hkMemoryAllocator& get() { return hkContainerTempAllocator_s_alloc; }
};

struct hkDataClass_MemberInfo
{
    char data[32];
};

template <class T, class A>
class hkArray
{
public:
    hkArray() throw() : m_data(0), m_size(0), m_capacityAndFlags((int)0x80000000) {}
    ~hkArray() throw()
    {
        m_size = 0;
        if (m_capacityAndFlags >= 0)
            A::get().bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
    }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkDataClassImpl;

class hkDataClass
{
public:
    hkDataClass(hkDataClassImpl* impl) throw() : m_impl(impl) {}
    hkDataClassImpl* m_impl;
};

class hkDataObjectImpl
{
public:
    virtual ~hkDataObjectImpl();
    virtual void getHandle();
    virtual hkDataClassImpl* getClass() const;   // 0x10
};

class hkDataObject
{
public:
    hkDataClass getClass() const { return hkDataClass(m_impl->getClass()); }
    hkDataObjectImpl* m_impl;
};

class hkDataWorldCloner
{
protected:
    void copyObjectMembers(hkDataObject& dstObject, const hkDataObject& srcObject);
    void copyValue(hkDataObject& dstObject, const hkDataObject& srcObject, const hkDataClass_MemberInfo& info);
    void getClassMemberInfos(hkArray<hkDataClass_MemberInfo, hkContainerTempAllocator>& out, const hkDataClass& dstClass, const hkDataClass& srcClass);
};

// src: PC_PDB_2019 0x14193dd40
void hkDataWorldCloner::copyObjectMembers(hkDataObject& dstObject, const hkDataObject& srcObject)
{
    hkDataClass dstClass = dstObject.getClass();
    hkArray<hkDataClass_MemberInfo, hkContainerTempAllocator> minfos;
    hkDataClass srcClass = srcObject.getClass();
    getClassMemberInfos(minfos, dstClass, srcClass);
    for (int i = 0; i < minfos.m_size; ++i)
        copyValue(dstObject, srcObject, minfos.m_data[i]);
}
}   // namespace ns_hkDataWorldCloner_copyObjectMembers

// @f4 0x14193de20  Havok/common/serialize/data/util/hkDataWorldCloner.cpp:327
#pragma push_macro("HK_ASSERT")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_NULL")
namespace ns_hkDataWorldCloner_copyObject {
// src: Havok 2013.2 Common/Serialize/Data/Util/hkDataWorldCloner.cpp:326-346, hkDataWorldCloner.h:33-41; Common/Serialize/Data/hkDataObject.h:102-172,514-533, hkDataObject.inl:80-192, hkDataObjectImpl.h (2014.1 text for the combined refcount word), hkDataObjectDeclarations.h:47-56
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif

#ifndef HK_NULL
#define HK_NULL 0
#endif
#ifndef HK_ASSERT
#define HK_ASSERT(...)   // release build: compiled out
#endif

struct _hkDataObject_MemberHandle;
class hkDataArrayImpl;
class hkDataObjectImpl;
class hkDataClassImpl;
class hkDataObject_Value;
class hkDataArray;
struct hkDataClass_MemberInfo;

// src: Havok 2013.2 Common/Serialize/TypeManager/hkTypeManager.h:124-180
class hkTypeManager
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
        __forceinline hkBool isClass() const { return m_subType == SUB_TYPE_CLASS; }
        __forceinline hkBool isTuple() const { return m_subType == SUB_TYPE_TUPLE; }
        __forceinline hkBool isArray() const { return m_subType == SUB_TYPE_ARRAY; }
        __forceinline hkBool isReal() const { return m_subType == SUB_TYPE_REAL; }
        __forceinline Type* getParent() const { return m_parent; }
        Type* findTerminal();
        int getTupleSize() const;
        const char* getTypeName() const;
        SubType m_subType;
        Type* m_parent;
        union
        {
            const char* m_name;
            int m_size;
        } m_extra;
    };
};

struct hkDataClass_MemberInfo
{
    hkDataClass_MemberInfo() : m_name(0), m_owner(0), m_type(0), m_valuePtr(0) {}
    const char* m_name;
    const hkDataClassImpl* m_owner;
    hkTypeManager::Type* m_type;
    const void* m_valuePtr;
};


// src: Havok 2014.1 Common/Serialize/Data/hkDataObjectImpl.h:23-72 (hkDataRefCounted)
class hkDataRefCounted
{
public:
    virtual ~hkDataRefCounted() {}
    hkDataRefCounted() : m_memSizeAndExternalCount(0xffff0000), m_count(0) {}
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
        m_memSizeAndExternalCount = (m_memSizeAndExternalCount & 0xFFFF0000) | (((m_memSizeAndExternalCount & 0xFFFF) + 1) & 0xFFFF);
        addReference();
    }
    void removeExternalReference() const
    {
        m_memSizeAndExternalCount = (m_memSizeAndExternalCount & 0xFFFF0000) | (((m_memSizeAndExternalCount & 0xFFFF) - 1) & 0xFFFF);
        removeReference();
    }
    mutable hkUint32 m_memSizeAndExternalCount;   // 0x8
    mutable hkInt32 m_count;                       // 0xc
};

// src: Havok 2013.2 Common/Serialize/Data/hkDataObjectImpl.h:170-194
class hkDataClassImpl : public hkDataRefCounted
{
public:
    typedef hkDataClass_MemberInfo MemberInfo;
    virtual const class hkDataWorld* getWorld() const = 0;   // slot 1
    virtual const char* getName() const = 0;                  // slot 2 (+0x10)
    virtual int getVersion() const = 0;                       // slot 3
    virtual hkDataClassImpl* getParent() const = 0;
    virtual hkBool isSuperClass(const hkDataClassImpl* k) const = 0;
    virtual int getNumDeclaredMembers() const = 0;
    virtual void getDeclaredMemberInfo(int i, MemberInfo& info) const = 0;
    virtual int getDeclaredMemberIndexByName(const char* name) const = 0;
    virtual int getNumMembers() const = 0;                    // slot 9
    virtual void getMemberInfo(int i, MemberInfo& info) const = 0;
    virtual int getMemberIndexByName(const char* name) const = 0;
    virtual void getAllMemberInfo(hkArrayBase<MemberInfo>& infos) const = 0;   // slot 12
};

// src: Havok 2013.2 Common/Serialize/Data/hkDataObjectImpl.h:109-161 (first slots), :203-248 (first slots)
class hkDataArrayImpl : public hkDataRefCounted
{
public:
    typedef hkTypeManager::Type* Type;
    virtual Type getType() const = 0;     // slot 1
    virtual void clear() = 0;
    virtual void reserve(int n) = 0;
    virtual void setSize(int size) = 0;   // slot 4
    virtual int getSize() const = 0;      // slot 5
};

class hkDataObjectImpl : public hkDataRefCounted
{
public:
    typedef hkDataObject_Handle Handle;
    typedef const _hkDataObject_MemberHandle* MemberHandle;
    typedef int Iterator;
    typedef hkDataObject_Value Value;
    virtual Handle getHandle() const = 0;                     // slot 1 (+0x8)
    virtual const hkDataClassImpl* getClass() const = 0;      // slot 2 (+0x10)
    virtual Value accessByName(const char* name) = 0;         // slot 3
    virtual hkBool32 hasMember(const char* name) const = 0;
    virtual Iterator getMemberIterator() const = 0;
    virtual hkBool32 isValid(Iterator it) const = 0;
    virtual Iterator getNextMember(Iterator it) const = 0;
    virtual const char* getMemberName(Iterator it) const = 0;
    virtual const Value getMemberValue(Iterator it) const = 0;
    virtual hkDataArrayImpl* asArray(MemberHandle handle) = 0;   // slot 10
};

class hkDataClass;

// src: Havok 2013.2 Common/Serialize/Data/hkDataObject.h:343-426 and hkDataObject.inl:9-75
class hkDataClass
{
public:
    struct Cinfo;
    typedef hkDataClass_MemberInfo MemberInfo;
    __forceinline hkDataClass(hkDataClassImpl* impl) : m_impl(impl) {}
    __forceinline ~hkDataClass() {}
    __forceinline hkBool32 isNull() const { return m_impl == HK_NULL; }
    __forceinline const char* getName() const { return m_impl->getName(); }
    __forceinline int getNumMembers() const { return m_impl->getNumMembers(); }
    __forceinline void getAllMemberInfo(hkArrayBase<MemberInfo>& minfo) const { m_impl->getAllMemberInfo(minfo); }

private:
    hkDataClassImpl* m_impl;
};

// src: Havok 2013.2 Common/Serialize/Data/hkDataObject.h:18-96 and hkDataObject.inl:232-236 (asArray)
class hkDataObject_Value
{
public:
    typedef const _hkDataObject_MemberHandle* MemberHandle;
    typedef hkTypeManager::Type* Type;
    hkDataObject_Value(hkDataObjectImpl* impl, MemberHandle handle) : m_impl(impl), m_handle(handle) {}
    hkDataArray asArray() const;
    hkDataObjectImpl* m_impl;
    MemberHandle m_handle;
};

// src: Havok 2013.2 Common/Serialize/Data/hkDataObject.h:258-339 and hkDataObject.inl:310-360
class hkDataArray
{
public:
    typedef hkTypeManager::Type* Type;
    __forceinline hkDataArray(hkDataArrayImpl* i) : m_impl(i)
    {
        if (m_impl)
        {
            m_impl->addExternalReference();
        }
    }
    __forceinline ~hkDataArray()
    {
        if (m_impl)
        {
            m_impl->removeExternalReference();
        }
    }
    __forceinline void setSize(int n) { m_impl->setSize(n); }
    __forceinline int getSize() const { return m_impl->getSize(); }
    hkDataArrayImpl* getImplementation() { return m_impl; }

private:
    hkDataArrayImpl* m_impl;
};

__forceinline hkDataArray hkDataObject_Value::asArray() const
{
    return hkDataArray(m_impl->asArray(m_handle));
}

// src: Havok 2013.2 Common/Serialize/Data/hkDataObject.h:102-172 and hkDataObject.inl:80-192
class hkDataObject
{
public:
    typedef hkDataObject_Handle Handle;
    typedef const _hkDataObject_MemberHandle* MemberHandle;
    typedef hkDataObject_Value Value;
    typedef hkTypeManager::Type* Type;

    __forceinline hkDataObject() : m_impl(HK_NULL) {}
    __forceinline hkDataObject(hkDataObjectImpl* i) : m_impl(i)
    {
        if (m_impl)
        {
            m_impl->addExternalReference();
        }
    }
    __forceinline hkDataObject(const hkDataObject& o) : m_impl(o.m_impl)
    {
        if (m_impl)
        {
            m_impl->addExternalReference();
        }
    }
    __forceinline void operator=(const hkDataObject& o)
    {
        if (o.m_impl)
        {
            o.m_impl->addExternalReference();
        }
        if (m_impl)
        {
            m_impl->removeExternalReference();
        }
        m_impl = o.m_impl;
    }
    __forceinline ~hkDataObject()
    {
        if (m_impl)
        {
            m_impl->removeExternalReference();
        }
    }
    __forceinline Handle getHandle() const
    {
        Handle h = { 0, 0 };
        return m_impl ? m_impl->getHandle() : h;
    }
    __forceinline const hkDataClass getClass() const
    {
        return hkDataClass(const_cast<hkDataClassImpl*>(m_impl->getClass()));
    }
    __forceinline Value operator[](const char* name) { return m_impl->accessByName(name); }
    __forceinline const Value operator[](const char* name) const { return m_impl->accessByName(name); }
    __forceinline hkBool32 isNull() const { return m_impl == HK_NULL; }

private:
    hkDataObjectImpl* m_impl;
};

// src: Havok 2013.2 Common/Serialize/Data/hkDataObject.h:514-533
template <>
struct hkMapOperations<hkDataObject::Handle>
{
    inline static unsigned hash(const hkDataObject::Handle& key, unsigned mod)
    {
        return unsigned((hkUlong(key.p0) >> 4) * 2654435761U) & mod;
    }
    inline static void invalidate(hkDataObject::Handle& key)
    {
        key.p0 = (void*)hkUlong(-1);
    }
    inline static hkBool32 isValid(hkDataObject::Handle& key)
    {
        return key.p0 != (void*)hkUlong(-1);
    }
    inline static hkBool32 equal(const hkDataObject::Handle& key0, const hkDataObject::Handle& key1)
    {
        return key0.p0 == key1.p0 && key0.p1 == key1.p1;
    }
};

// src: Havok 2013.2 Common/Serialize/Data/hkDataObject.h:432-512
class hkDataWorld : public hkReferencedObject
{
public:
    enum DataWorldType
    {
        TYPE_NATIVE,
        TYPE_DICTIONARY
    };
    virtual hkDataClassImpl* newClass(const hkDataClass::Cinfo& cinfo) = 0;                                  // slot 4
    virtual hkDataObjectImpl* newObject(const hkDataClass& klass, bool createdDuringPatching = false) const = 0;   // slot 5 (+0x28)
    virtual hkDataArrayImpl* newArray(hkDataObject& obj, hkDataObject::MemberHandle handle, const hkDataClass::MemberInfo& minfo) const = 0;
    virtual hkEnum<DataWorldType, hkInt32> getType() const = 0;
    virtual hkDataObject getContents() const = 0;
    virtual void findAllClasses(hkArray<hkDataClassImpl*>::Temp& classesOut) const = 0;
    virtual hkDataClassImpl* findClass(const char* name) const = 0;
    virtual hkDataObject findObject(const hkDataObject::Handle& handle) const = 0;   // slot 11 (+0x58)
    virtual hkTypeManager& getTypeManager() = 0;
};

// src: Havok 2013.2 Common/Serialize/Data/Util/hkDataWorldCloner.h:14-42
class hkDataWorldCloner
{
public:
    hkDataWorldCloner(hkDataWorld& dstWorld, const hkDataWorld& srcWorld);
    hkResult clone();

protected:
    template<typename Value>
    void copySimpleValue(Value dst, const Value& src);
    void copyArray(hkDataArray& dst, const hkDataArray& src, int arraySize);
    void copyValue(hkDataObject& dstObj, const hkDataObject& srcObj, const hkDataClass::MemberInfo& minfo);
    hkDataClassImpl* findDestClass(const char* classname);
    void getClassMemberInfos(hkArray<hkDataClass::MemberInfo>::Temp& dstInfos, const hkDataClass& dstClass, const hkDataClass& srcClass);
    void copyObjectMembers(hkDataObject& dstObject, const hkDataObject& srcObject);
    hkDataObject copyObject(const hkDataObject& srcObject);

protected:
    typedef hkMap<hkDataObject::Handle, hkDataObject::Handle> Map;

    hkDataWorld& m_dstWorld;
    const hkDataWorld& m_srcWorld;
    Map m_copied;
};

// src: Havok 2013.2 Common/Serialize/Data/Util/hkDataWorldCloner.cpp:294-313
void hkDataWorldCloner::getClassMemberInfos(hkArray<hkDataClass::MemberInfo>::Temp& dstInfos, const hkDataClass& dstClass, const hkDataClass& srcClass)
{
    HK_ASSERT(0x7d8b0fe4, srcClass.getNumMembers() == dstClass.getNumMembers());
    dstInfos.setSize(dstClass.getNumMembers());
    dstClass.getAllMemberInfo(dstInfos);

    hkArray<hkDataClass::MemberInfo>::Temp srcInfos;
    srcInfos.setSize(srcClass.getNumMembers());
    srcClass.getAllMemberInfo(srcInfos);

    for (int i = 0; i < srcClass.getNumMembers(); ++i)
    {
        hkDataObject::Type term = srcInfos[i].m_type->findTerminal();

        if (term->isClass())
        {
            findDestClass(term->getTypeName());
        }
    }
}

// src: Havok 2013.2 Common/Serialize/Data/Util/hkDataWorldCloner.cpp:211-233
void hkDataWorldCloner::copyValue(hkDataObject& dstObj, const hkDataObject& srcObj, const hkDataClass::MemberInfo& minfo)
{
    hkDataObject::Type type = minfo.m_type;
    if (type->isTuple() && !type->getParent()->isReal())
    {
        hkDataArray src = srcObj[minfo.m_name].asArray();
        hkDataArray dst = dstObj[minfo.m_name].asArray();
        dst.setSize(minfo.m_type->getTupleSize());
        copyArray(dst, src, minfo.m_type->getTupleSize());
    }
    else if (type->isArray())
    {
        hkDataArray src = srcObj[minfo.m_name].asArray();
        hkDataArray dst = dstObj[minfo.m_name].asArray();
        dst.setSize(src.getSize());
        copyArray(dst, src, src.getSize());
    }
    else
    {
        hkDataObject::Value d = dstObj[minfo.m_name];
        copySimpleValue(d, srcObj[minfo.m_name]);
    }
}

// src: Havok 2013.2 Common/Serialize/Data/Util/hkDataWorldCloner.cpp:315-324
void hkDataWorldCloner::copyObjectMembers(hkDataObject& dstObject, const hkDataObject& srcObject)
{
    hkDataClass dstClass = dstObject.getClass();
    hkArray<hkDataClass::MemberInfo>::Temp minfos;
    getClassMemberInfos(minfos, dstClass, srcObject.getClass());
    for (int memIndex = 0; memIndex < minfos.getSize(); ++memIndex)
    {
        copyValue(dstObject, srcObject, minfos[memIndex]);
    }
}

// src: Havok 2013.2 Common/Serialize/Data/Util/hkDataWorldCloner.cpp:326-346
hkDataObject hkDataWorldCloner::copyObject(const hkDataObject& srcObject)
{
    if (srcObject.isNull() == hkFalse32)
    {
        hkDataObject::Handle dstHandle;
        if (m_copied.get(srcObject.getHandle(), &dstHandle) == HK_SUCCESS)
        {
            return m_dstWorld.findObject(dstHandle);
        }
        else
        {
            hkDataClass dstClass = findDestClass(srcObject.getClass().getName());
            HK_ASSERT(0x2518e100, dstClass.isNull() == hkFalse32);
            hkDataObject dstObject = m_dstWorld.newObject(dstClass);
            m_copied.insert(srcObject.getHandle(), dstObject.getHandle());
            copyObjectMembers(dstObject, srcObject);
            return dstObject;
        }
    }
    return HK_NULL;
}
}   // namespace ns_hkDataWorldCloner_copyObject
#pragma pop_macro("HK_ASSERT")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_NULL")

// @f4 0x14193e020  Havok/common/serialize/data/util/hkDataWorldCloner.cpp:20
namespace ns_hkDataWorldCloner_copySimpleValue_hkDataArray_Value {
typedef float hkReal;

class hkTypeManager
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
        int getTupleSize() const;      // getTupleSize
        Type* getParent() const { return m_parent; }
        bool isReal() const { return m_subType == SUB_TYPE_REAL; }

        SubType m_subType;      // 0x00
        Type* m_parent;         // 0x08
        void* m_extra;          // 0x10
    };
};

class hkDataRefCounted
{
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
        m_memSizeAndExternalCount = (m_memSizeAndExternalCount & 0xffff0000) | ((m_memSizeAndExternalCount + 1) & 0xffff);
        addReference();
    }
    void removeExternalReference() const
    {
        m_memSizeAndExternalCount = (m_memSizeAndExternalCount & 0xffff0000) | ((m_memSizeAndExternalCount - 1) & 0xffff);
        removeReference();
    }

    mutable unsigned int m_memSizeAndExternalCount;     // 0x08
    mutable int m_count;                                // 0x0c
};

class hkDataObjectImpl : public hkDataRefCounted
{
};

class hkDataObject
{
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

    hkDataObjectImpl* getImplementation() const { return m_impl; }

    hkDataObjectImpl* m_impl;
};

class hkDataArrayImpl : public hkDataRefCounted
{
public:
    virtual const hkTypeManager::Type* getType() const = 0;        // 0x08
    virtual void clear() = 0;                                       // 0x10
    virtual void reserve(int n) = 0;                                // 0x18
    virtual void setSize(int size) = 0;                             // 0x20
    virtual int getSize() const = 0;                                // 0x28
    virtual void getClass();
    virtual void getWorld();
    virtual void asStridedBasicArray();
    virtual void getUnderlyingIntegerSize();
    virtual void swizzleObjectMember();
    virtual const hkReal* asVec(int index) const;                   // 0x58
    virtual void setVec(int index, const hkReal* val);              // 0x60
    virtual const char* asString(int index) const;                  // 0x68
    virtual void setString(int index, const char* val);             // 0x70
    virtual hkReal asReal(int index) const;                         // 0x78
    virtual void setReal(int index, hkReal val);                    // 0x80
    virtual int asInt(int index) const;                             // 0x88
    virtual void setInt(int index, int val);                        // 0x90
    virtual void asInt64();
    virtual void setInt64();
    virtual hkDataObjectImpl* asObject(int index) const;           // 0xa8
    virtual void setObject(int index, hkDataObjectImpl* val);      // 0xb0
};

class hkDataArray_Value
{
public:
    const hkTypeManager::Type* getType() const { return m_impl->getType(); }

    void operator=(int i) { m_impl->setInt(m_index, i); }
    void operator=(hkReal r) { m_impl->setReal(m_index, r); }
    void operator=(const char* s) { m_impl->setString(m_index, s); }
    void operator=(const hkDataObject& o) { m_impl->setObject(m_index, o.getImplementation()); }
    void setVec(const hkReal* v, int nreal) { m_impl->setVec(m_index, v); }

    int asInt() const { return m_impl->asInt(m_index); }
    hkReal asReal() const { return m_impl->asReal(m_index); }
    const char* asString() const { return m_impl->asString(m_index); }
    hkDataObject asObject() const { return hkDataObject(m_impl->asObject(m_index)); }
    const hkReal* asVec(int nreal) const { return m_impl->asVec(m_index); }

    hkDataArrayImpl* m_impl;    // 0x00
    int m_index;                // 0x08
};


class hkDataWorldCloner
{
protected:
    hkDataObject copyObject(const hkDataObject& obj);

    template <typename Value>
    void copySimpleValue(Value dst, const Value& src);

    hkDataWorld& m_dstWorld;            // 0x00
    const hkDataWorld& m_srcWorld;      // 0x08
};

// src: PC_PDB_2019 0x14193e020
template <>
void hkDataWorldCloner::copySimpleValue<hkDataArray_Value>(hkDataArray_Value dst, const hkDataArray_Value& src)
{
    const hkTypeManager::Type* type = src.getType();
    switch (type->m_subType)
    {
    case hkTypeManager::SUB_TYPE_BYTE:
    case hkTypeManager::SUB_TYPE_INT:
        dst = src.asInt();
        break;
    case hkTypeManager::SUB_TYPE_REAL:
        dst = src.asReal();
        break;
    case hkTypeManager::SUB_TYPE_TUPLE:
        if (type->getParent()->isReal())
        {
            const hkReal* v = src.asVec(type->getTupleSize());
            dst.setVec(v, type->getTupleSize());
        }
        break;
    case hkTypeManager::SUB_TYPE_CLASS:
    case hkTypeManager::SUB_TYPE_POINTER:
    {
        hkDataObject obj = src.asObject();
        dst = copyObject(obj);
        break;
    }
    case hkTypeManager::SUB_TYPE_CSTRING:
        dst = src.asString();
        break;
    default:
        break;
    }
}
}   // namespace ns_hkDataWorldCloner_copySimpleValue_hkDataArray_Value
