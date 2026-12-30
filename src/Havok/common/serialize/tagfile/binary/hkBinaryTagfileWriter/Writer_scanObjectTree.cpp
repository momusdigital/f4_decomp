// `anonymous namespace'::Writer::scanObjectTree  // src: PC_PDB_2019 0x1417eb9d0
// Written after the Havok 2014.1.0 SDK: hkDataObject, hkDataObject_Value and hkDataArray are in Common/Serialize/Data/ (hkDataObject.h,
// hkDataObject.inl, hkDataObjectImpl.h), hkTypeManager is in Common/Serialize/TypeManager/; the writer class lives in
// hkBinaryTagfileWriter.cpp, which is not shipped, so the body follows the SDK's own compiled hkSerialize.lib (statement order and
// variable names of its debug build).
// Walks the to-do list of objects the writer still has to describe, starting with the top object: each one is looked up in the
// world, passed through the listener cache, skipped when it already has a place in the details table, and otherwise has its class
// written, the members worth writing flagged, a details record and the flag bytes appended, and its members scanned for the objects
// it refers to (which land on the to-do list).
#include "f4_common.h"

#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#include "hkPlanarPrelude.h"
#include "shared/hkDataObject_Handle.h"
#include "shared/hkStringMapOperations.h"
#include "types/hkStridedBasicArray.h"

// Private stand-ins until include/ has the classes (layouts from the game's offsets; the SDK's headers, trimmed to the members used).
// src: Havok 2014.1.0 SDK, Common/Serialize/TypeManager/hkTypeManager.h (the members used)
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
			hkBool isClass() const { return m_subType == SUB_TYPE_CLASS; }
			Type* findTerminal();
			hkBool isTuple() const { return m_subType == SUB_TYPE_TUPLE; }
			hkBool isVec() const
			{
				return ( isTuple() &&
				         m_parent->isReal() &&
				         ( m_size == 4 ||
				           m_size == 8 ||
				           m_size == 12 ||
				           m_size == 16 ) );
			}
			hkBool isArray() const { return m_subType == SUB_TYPE_ARRAY; }
			hkBool isReal() const { return m_subType == SUB_TYPE_REAL; }
			hkBool isVoid() const { return m_subType == SUB_TYPE_VOID; }
			Type* getParent() const { return m_parent; }
			SubType getSubType() const { return m_subType; }

			SubType m_subType;
			Type* m_parent;
			int m_size; // shares its place with the type name in the SDK (a union)
		};
};

// Callees the shared map has no name for (the PDB calls them hkTypeManager::Type::getTupleSize and hkOArchive's write8u,
// writeFloat32 and writeArrayFloat32).
int hkTypeManager_Type_getTupleSize(const hkTypeManager::Type* type);
const char* hkTypeManager_Type_getTypeName(const hkTypeManager::Type* type);

class hkOArchive;
int hkString_memCmp(const void* buf1, const void* buf2, int n); // hkString::memCmp (the prelude declares hkString as a namespace)
void hkOArchive_write8u(hkOArchive* archive, hkUchar u);
void hkOArchive_writeFloat32(hkOArchive* archive, float f);
void hkOArchive_writeArrayFloat32(hkOArchive* archive, const float* buf, int nelem);

// src: Havok 2014.1.0 SDK, Common/Serialize/Data/hkDataObjectImpl.h (the members used)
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

class hkDataWorld;
class hkDataClassImpl;
class hkDataArrayImpl;
class hkDataClass;

// src: Havok 2014.1.0 SDK, Common/Serialize/Data/hkDataObjectDeclarations.h
struct hkDataClass_MemberInfo
{
	hkDataClass_MemberInfo() : m_name(0), m_owner(0), m_type(0), m_valuePtr(0) {}
	const char* m_name;
	const hkDataClassImpl* m_owner;
	hkTypeManager::Type* m_type;
	const void *m_valuePtr;
};

// src: Havok 2014.1.0 SDK, Common/Serialize/Data/hkDataObjectImpl.h (the members used)
class hkDataClassImpl : public hkDataRefCounted
{
	public:

		virtual const hkDataWorld* getWorld() const = 0;
		virtual const char* getName() const = 0;
		virtual int getVersion() const = 0;
		virtual hkDataClassImpl* getParent() const = 0;
		virtual hkBool isSuperClass(const hkDataClassImpl* k) const = 0;
		virtual int getNumDeclaredMembers() const = 0;
		virtual void getDeclaredMemberInfo(int i, hkDataClass_MemberInfo& info) const = 0;
		virtual int getDeclaredMemberIndexByName(const char* name) const = 0;
		virtual int getNumMembers() const = 0;
		virtual void getMemberInfo(int i, hkDataClass_MemberInfo& info) const = 0;
		virtual int getMemberIndexByName(const char* name) const = 0;
		virtual void getAllMemberInfo(hkArrayBase<hkDataClass_MemberInfo>& infos) const = 0;
};


struct _hkDataObject_MemberHandle;
typedef const _hkDataObject_MemberHandle* hkDataObject_MemberHandle;
typedef int hkDataObject_Iterator;
class hkDataObject_Value;

// src: Havok 2014.1.0 SDK, Common/Serialize/Data/hkDataObjectImpl.h (getHandle, its first virtual function)
class hkDataObjectImpl : public hkDataRefCounted
{
	public:

		virtual hkDataObject_Handle getHandle() const = 0;
		virtual const hkDataClassImpl* getClass() const = 0;
		virtual hkDataObject_Value accessByName(const char* name) = 0;
		virtual hkBool32 hasMember(const char* name) const = 0;
		virtual hkDataObject_Iterator getMemberIterator() const = 0;
		virtual hkBool32 isValid(hkDataObject_Iterator it) const = 0;
		virtual hkDataObject_Iterator getNextMember(hkDataObject_Iterator it) const = 0;
		virtual const char* getMemberName(hkDataObject_Iterator it) const = 0;
		virtual const hkDataObject_Value getMemberValue(hkDataObject_Iterator it) const = 0;
		virtual hkDataArrayImpl* asArray(hkDataObject_MemberHandle handle) = 0;
		virtual const char* asString(hkDataObject_MemberHandle handle) = 0;
		virtual hkInt64 asInt(hkDataObject_MemberHandle handle) = 0;
		virtual hkDataObjectImpl* asObject(hkDataObject_MemberHandle handle) = 0;
		virtual const hkReal* asVec(hkDataObject_MemberHandle handle, int nreal) = 0;
		virtual hkReal asReal(hkDataObject_MemberHandle handle) = 0;
};

// src: Havok 2014.1.0 SDK, Common/Serialize/Data/hkDataObject.h and hkDataObject.inl (the members used)
class hkDataObject
{
	public:

		hkDataObject( hkDataObjectImpl* i ) : m_impl(i)
		{
			if (m_impl)
			{
				m_impl->addExternalReference();
			}
		}
		hkDataObject( const hkDataObject& o ) : m_impl(o.m_impl)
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
			hkDataObject_Handle h = {0,0};
			return m_impl ? m_impl->getHandle() : h;
		}
		// src: Havok 2014.1.0 SDK, hkDataObject.inl (declared HK_FORCE_INLINE there, written __forceinline here)
		__forceinline bool operator==(const hkDataObject& o)
		{
			hkDataObject_Handle h = getHandle();
			hkDataObject_Handle oh = o.getHandle();
			return h.p0 == oh.p0 && h.p1 == oh.p1;
		}
		__forceinline bool operator!=(const hkDataObject& o)
		{
			return !(*this == o);
		}
		void* operator new(hk_size_t)
		{
			void* obj = hkMemoryRouter::getInstance().heap().blockAlloc(sizeof(hkDataObject));
			return obj;
		}
		void operator delete(void* p, hk_size_t)
		{
			if (p)
			{
				hkMemoryRouter::getInstance().heap().blockFree(p, sizeof(hkDataObject));
			}
		}
		void* operator new(hk_size_t, void* p) { return p; }
		void operator delete(void*, void*) { }
		hkDataObjectImpl* getImplementation() { return m_impl; }
		hkBool32 isNull() const { return m_impl == 0; }
		hkDataClassImpl* getClass() const;
		hkDataObject_Iterator getMemberIterator() const;
		hkBool32 isValid(hkDataObject_Iterator it) const;
		hkDataObject_Iterator getNextMember(hkDataObject_Iterator it) const;
		const char* getMemberName(hkDataObject_Iterator it) const;
		const hkDataObject_Value getMemberValue(hkDataObject_Iterator it) const;

	private:

		hkDataObjectImpl* m_impl;
};

// src: Havok 2014.1.0 SDK, Common/Serialize/Data/hkDataObject.h (the members used)
class hkDataWorld : public hkReferencedObject
{
	public:

		virtual hkDataClassImpl* newClass() = 0;
		virtual hkDataClassImpl* newObject() const = 0;
		virtual hkDataClassImpl* newArray() const = 0;
		virtual int getType() const = 0;
		virtual hkDataClassImpl* getContents() const = 0;
		virtual void findAllClasses() const = 0;
		virtual hkDataClassImpl* findClass(const char* name) const = 0;
		virtual hkDataObject findObject(const hkDataObject_Handle& handle) const = 0;
};

// src: Havok 2014.1.0 SDK, Common/Serialize/Data/hkDataObjectImpl.h (the members used)
class hkDataArrayImpl : public hkDataRefCounted
{
	public:

		virtual hkTypeManager::Type* getType() const = 0;
		virtual void clear() = 0;
		virtual void reserve( int n ) = 0;
		virtual void setSize(int size) = 0;
		virtual int getSize() const = 0;
		virtual const hkDataClassImpl* getClass() const = 0;
		virtual hkDataWorld* getWorld() const = 0;
		virtual hkResult asStridedBasicArray(hkStridedBasicArray& arrOut) = 0;
		virtual int getUnderlyingIntegerSize() const = 0;
		virtual hkDataArrayImpl* swizzleObjectMember(const char* name) const = 0;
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

// src: Havok 2014.1.0 SDK, Common/Serialize/Data/hkDataObject.h and hkDataObject.inl (the members used)
class hkDataArray_Value;

// src: Havok 2014.1.0 SDK, Common/Serialize/Data/hkDataObject.h and hkDataObject.inl (the members used)
class hkDataArray
{
	public:

		hkDataArray( hkDataArrayImpl* i ) : m_impl(i)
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

		inline const hkDataArray_Value operator[](int i) const;
		hkTypeManager::Type* getType() const
		{
			return m_impl->getType();
		}
		int getSize() const
		{
			return m_impl->getSize();
		}
		int getUnderlyingIntegerSize() const
		{
			return m_impl->getUnderlyingIntegerSize();
		}
		inline hkDataClass getClass() const;
		hkDataArray swizzleObjectMember(const char* name) const
		{
			return hkDataArray( m_impl->swizzleObjectMember( name ) );
		}

		hkDataArrayImpl* m_impl;
};

// src: Havok 2014.1.0 SDK, Common/Serialize/Data/hkDataObject.h and hkDataObject.inl (the members used)
class hkDataArray_Value
{
	public:

		hkDataArray_Value(hkDataArrayImpl* impl, int idx) : m_impl(impl), m_index(idx) {}

		int asInt() const
		{
			return m_impl->asInt(m_index);
		}
		hkInt64 asInt64() const
		{
			return m_impl->asInt64(m_index);
		}
		hkReal asReal() const
		{
			return m_impl->asReal(m_index);
		}
		const char* asString() const
		{
			return m_impl->asString(m_index);
		}
		hkDataArray asArray() const
		{
			return hkDataArray(m_impl->asArray(m_index));
		}
		hkDataObject asObject() const
		{
			return hkDataObject( m_impl->asObject(m_index) );
		}
		const hkReal* asVec(int nreal) const
		{
			return m_impl->asVec(m_index);
		}

		hkDataArrayImpl* m_impl;
		int m_index;
};

// src: Havok 2014.1.0 SDK, Common/Serialize/Data/hkDataObject.inl
inline const hkDataArray_Value hkDataArray::operator[](int i) const
{
	return hkDataArray_Value( m_impl, i );
}

// src: Havok 2014.1.0 SDK, Common/Serialize/Data/hkDataObject.h (the members used)
class hkDataClass
{
	public:

		hkDataClass( hkDataClassImpl* impl ) : m_impl(impl) {}
		~hkDataClass() {}

		const char* getName() const { return m_impl->getName(); }
		int getNumMembers() const { return m_impl->getNumMembers(); }
		void getMemberInfo( int i, hkDataClass_MemberInfo& info ) const { m_impl->getMemberInfo(i, info); }
		int getMemberIndexByName( const char* name ) const { return m_impl->getMemberIndexByName(name); }
		void getAllMemberInfo( hkArrayBase<hkDataClass_MemberInfo>& members ) const { m_impl->getAllMemberInfo(members); }

	private:

		hkDataClassImpl* m_impl;
};

// src: Havok 2014.1.0 SDK, Common/Serialize/Data/hkDataObject.h and hkDataObject.inl (the members used)
class hkDataObject_Value
{
	public:

		hkTypeManager::Type* getType() const;

		int asInt() const
		{
			return (int)asInt64();
		}
		hkInt64 asInt64() const
		{
			return m_impl->asInt(m_handle);
		}
		hkReal asReal() const
		{
			return m_impl->asReal(m_handle);
		}
		const char* asString() const
		{
			return m_impl->asString(m_handle);
		}
		hkDataArray asArray() const
		{
			return hkDataArray(m_impl->asArray(m_handle));
		}
		hkDataObject asObject() const
		{
			return hkDataObject( m_impl->asObject(m_handle) );
		}
		const hkReal* asVec(int n) const
		{
			return m_impl->asVec(m_handle, n);
		}

		hkDataObjectImpl* m_impl;
		hkDataObject_MemberHandle m_handle;
};

// src: Havok 2014.1.0 SDK, Common/Serialize/Data/hkDataObject.inl (getClass, getMemberIterator, isValid, getNextMember, getMemberName and getMemberValue; the const_cast is the SDK's own)
inline hkDataClassImpl* hkDataObject::getClass() const { return const_cast<hkDataClassImpl*>(m_impl->getClass()); }
inline hkDataObject_Iterator hkDataObject::getMemberIterator() const { return m_impl->getMemberIterator(); }
inline hkBool32 hkDataObject::isValid(hkDataObject_Iterator it) const { return m_impl->isValid(it); }
inline hkDataObject_Iterator hkDataObject::getNextMember(hkDataObject_Iterator it) const { return m_impl->getNextMember(it); }
inline const char* hkDataObject::getMemberName(hkDataObject_Iterator it) const { return m_impl->getMemberName(it); }
inline const hkDataObject_Value hkDataObject::getMemberValue(hkDataObject_Iterator it) const { return m_impl->getMemberValue(it); }

// src: Havok 2014.1.0 SDK, Common/Serialize/Data/hkDataObject.inl (its const_cast is the SDK's own)
inline hkDataClass hkDataArray::getClass() const
{
	return const_cast<hkDataClassImpl*>(m_impl->getClass());
}

// src: Havok 2014.1.0 SDK, Common/Base/System/Io/OArchive/hkOArchive.h (the members used)
class hkStreamWriter;
class hkOArchive : public hkReferencedObject
{
	public:

		int writeRaw(const void* buf, int nbytes);

	protected:

		hkStreamWriter* m_writer;
		hkBool m_byteSwap;
};


template <typename OPS, typename ALLOC>
class hkCachedHashMap
{
	public:

		hkUlong getWithDefault( hkUlong key, hkUlong def ) const;

		void* m_elem;
		int m_numElems;
		int m_hashMod;
		OPS m_ops;
};

template <typename MapValue, typename ALLOC=hkContainerHeapAllocator>
class hkStringMap
{
	public:

		MapValue getWithDefault( const char* key, MapValue def ) const
		{
			return (MapValue)m_map.getWithDefault( hkUlong(key), hkUlong(def) );
		}

		hkCachedHashMap<hkStringMapOperations, ALLOC> m_map;
};

// src: Havok 2014.1.0 SDK, Common/Serialize/Tagfile/hkTagfileWriter.h (the members used)
class hkAddDataObjectListener : public hkReferencedObject
{
	public:

		virtual hkDataObject addDataObjectCallback(const hkDataObject& object) = 0;
};

namespace
{
	// src: Havok 2014.1.0 SDK, Common/Serialize/Tagfile/Binary/hkBinaryTagfileWriter.cpp (not shipped; the local names of the
	// function are from the compiled debug library, the member names are ours)
	struct Writer : public hkOArchive
	{
		struct MemberWriteFlags
		{
			MemberWriteFlags(int numMembers);

			hkUint8& memberInteresting(int idx)
			{
				return m_flags[idx];
			}
			int getNumBytes() const
			{
				return ((m_flags.getSize() + 7) & ~7) / 8;
			}
			void toBytes(hkUint8* out);

			hkArray<hkUint8, hkContainerTempAllocator> m_flags;
		};

		struct HandleOps
		{
		};

		struct ObjectDetails
		{
			hkDataObject_Handle m_handle;
			hkInt32 m_flagsOffset;
			hkInt32 m_objectRememberTag;
		};

		struct ListenerCache
		{
			hkDataObject callListenerAndCache(const hkDataObject& object);

			hkAddDataObjectListener* m_listener;
			hkMap<hkDataObject_Handle, int, HandleOps, hkContainerHeapAllocator> m_handleToIndex;
			hkArray<hkDataObject*, hkContainerTempAllocator> m_objects;
		};

		int writeClass(const hkDataClass& k);
		template <typename WrittenType>
		hkUint32 worthWriting(const WrittenType& value);
		struct TodoItem
		{
			void set(const hkDataObject_Handle& h, unsigned int mode)
			{
				m_handle = h;
				m_mode = mode;
			}

			hkDataObject_Handle m_handle;
			unsigned int m_mode;
		};

		bool mayContainPointers(hkTypeManager::Type* t)
		{
			return t->findTerminal()->isClass();
		}

		void scanObjectTree(const hkDataWorld* world, const hkDataObject& topObj, unsigned int topIsStruct);

		hkStringMap<int, hkContainerHeapAllocator> m_stringMap;
		hkStringMap<int, hkContainerHeapAllocator> m_classMap;
		hkInt32 m_nextRememberTag;
		char unknown54[0x4];
		hkMap<hkDataObject_Handle, int, HandleOps, hkContainerHeapAllocator> m_objectToDetail;
		hkArray<hkUint8, hkContainerTempAllocator> m_flagBytes;
		hkArray<ObjectDetails, hkContainerTempAllocator> m_details;
		ListenerCache m_listenerCache;
	};
}

// The object scanner and the array scanner, kept at their own addresses in the game (bodies below).
void Writer_scanObjectForPointers(Writer* writer, const hkDataObject& objToScan, hkArray<Writer::TodoItem, hkContainerTempAllocator>& objsTodo, unsigned int immediate);
void Writer_scanArray(Writer* writer, hkDataArray& arrToScan, hkArray<Writer::TodoItem, hkContainerTempAllocator>& objsTodo, unsigned int immediate);

void Writer::scanObjectTree(const hkDataWorld* world, const hkDataObject& topObj, unsigned int topIsStruct)
{
	hkArray<TodoItem, hkContainerTempAllocator> objsTodo;
	objsTodo.reserve(0x80);
	objsTodo.expandOne().set(topObj.getHandle(), topIsStruct);

	while (objsTodo.getSize())
	{
		TodoItem curTodo = objsTodo.back();
		objsTodo.popBack(1);
		if (curTodo.m_handle.p0 == 0 && curTodo.m_handle.p1 == 0)
		{
			continue;
		}

		hkDataObject objSupplied = world->findObject(curTodo.m_handle);
		hkDataObject objToScan = m_listenerCache.callListenerAndCache(objSupplied);
		if (objToScan.isNull())
		{
			continue;
		}
		if (m_objectToDetail.getWithDefault(objToScan.getHandle(), -1) != -1)
		{
			continue;
		}

		hkDataClass klass = objToScan.getClass();
		writeClass(klass);

		MemberWriteFlags memberFlags(klass.getNumMembers());
		for (hkDataObject_Iterator memIt = objToScan.getMemberIterator(); objToScan.isValid(memIt); memIt = objToScan.getNextMember(memIt))
		{
			hkDataObject_Value value = objToScan.getMemberValue(memIt);
			if (!worthWriting(value))
			{
				continue;
			}
			const char* memName = objToScan.getMemberName(memIt);
			int memIndex = klass.getMemberIndexByName(memName);
			memberFlags.memberInteresting(memIndex) = 1;
		}

		int objectDetailsIndex = m_objectToDetail.getSize();
		m_objectToDetail.insert(objToScan.getHandle(), objectDetailsIndex);
		ObjectDetails& details = m_details.expandOne();
		details.m_handle = objToScan.getHandle();
		details.m_flagsOffset = m_flagBytes.getSize();
		details.m_objectRememberTag = curTodo.m_mode ? -1 : m_nextRememberTag++;
		hkUint8* bf = m_flagBytes.expandBy(memberFlags.getNumBytes());
		memberFlags.toBytes(bf);

		Writer_scanObjectForPointers(this, objToScan, objsTodo, 0);
	}
}

// @f4-second-body 0x1417eb6d0
void Writer_scanObjectForPointers(Writer* writer, const hkDataObject& objToScan, hkArray<Writer::TodoItem, hkContainerTempAllocator>& objsTodo, unsigned int immediate)
{
	hkDataClassImpl* klass = objToScan.getClass();
	for (hkDataObject_Iterator memIt = objToScan.getMemberIterator(); objToScan.isValid(memIt); memIt = objToScan.getNextMember(memIt))
	{
		hkDataObject_Value value = objToScan.getMemberValue(memIt);
		hkTypeManager::Type* type = value.getType();
		if (writer->mayContainPointers(type))
		{
			switch (type->getSubType())
			{
				case hkTypeManager::SUB_TYPE_ARRAY:
				case hkTypeManager::SUB_TYPE_TUPLE:
				{
					hkDataArray childArray = value.asArray();
					Writer_scanArray(writer, childArray, objsTodo, immediate);
					break;
				}
				case hkTypeManager::SUB_TYPE_POINTER:
				{
					objsTodo.expandOne().set(value.asObject().getHandle(), 0);
					break;
				}
				case hkTypeManager::SUB_TYPE_CLASS:
				{
					if (immediate == 0)
					{
						objsTodo.expandOne().set(value.asObject().getHandle(), 1);
					}
					else
					{
						Writer_scanObjectForPointers(writer, value.asObject(), objsTodo, 1);
					}
					break;
				}
				default:
					break;
			}
		}
	}
}

// src: Havok 2014.1.0 SDK, hkSerialize.lib (hkBinaryTagfileWriter.obj; its symbol records): the writer's array scanner, kept at its
// own address in the game; the body is the one proven at 0x1417eb1f0
// @f4-second-body 0x1417eb1f0
void Writer_scanArray(Writer* writer, hkDataArray& arrToScan, hkArray<Writer::TodoItem, hkContainerTempAllocator>& objsTodo, unsigned int immediate)
{
	hkTypeManager::Type* type = arrToScan.getType();

	switch (type->getSubType())
	{
		case hkTypeManager::SUB_TYPE_POINTER:
		{
			int asize = arrToScan.getSize();
			for (int i = 0; i < asize; ++i)
			{
				objsTodo.expandOne().set(arrToScan[i].asObject().getHandle(), 0);
			}
			break;
		}
		case hkTypeManager::SUB_TYPE_CLASS:
		{
			hkDataClass k = arrToScan.getClass();
			writer->writeClass(k);

			for (int memberIndex = 0; memberIndex < k.getNumMembers(); ++memberIndex)
			{
				hkDataClass_MemberInfo minfo;
				k.getMemberInfo(memberIndex, minfo);

				hkTypeManager::Type* memType = minfo.m_type;
				switch (memType->getSubType())
				{
					case hkTypeManager::SUB_TYPE_POINTER:
					{
						hkDataArray objs = arrToScan.swizzleObjectMember(minfo.m_name);
						int asize = objs.getSize();
						for (int i = 0; i < asize; ++i)
						{
							objsTodo.expandOne().set(objs[i].asObject().getHandle(), 0);
						}
						break;
					}
					case hkTypeManager::SUB_TYPE_CLASS:
					{
						hkDataArray objs = arrToScan.swizzleObjectMember(minfo.m_name);
						int asize = objs.getSize();
						for (int i = 0; i < asize; ++i)
						{
							Writer_scanObjectForPointers(writer, objs[i].asObject(), objsTodo, 1);
						}
						break;
					}
					case hkTypeManager::SUB_TYPE_ARRAY:
					{
						hkDataArray childArray = arrToScan.swizzleObjectMember(minfo.m_name);
						Writer_scanArray(writer, childArray, objsTodo, immediate);
						break;
					}
					default:
						break;
				}
			}
			break;
		}
		case hkTypeManager::SUB_TYPE_ARRAY:
		case hkTypeManager::SUB_TYPE_TUPLE:
		{
			int size = arrToScan.getSize();
			for (int i = 0; i < size; ++i)
			{
				hkDataArray arr = arrToScan[i].asArray();
				Writer_scanArray(writer, arr, objsTodo, immediate);
			}
			break;
		}
		default:
			break;
	}
}

// The listener cache's lookup, kept at its own address in the game: asks the listener about an object once and remembers the
// answer when it names a different object.
// @f4-second-body 0x1417e9f30
hkDataObject Writer::ListenerCache::callListenerAndCache(const hkDataObject& object)
{
	if (m_listener && !object.isNull())
	{
		hkDataObject_Handle h = object.getHandle();
		int index = m_handleToIndex.getWithDefault(h, -1);
		if (index == -1)
		{
			hkDataObject newObject = m_listener->addDataObjectCallback(object);
			if (newObject != object)
			{
				m_handleToIndex.insert(h, m_objects.getSize());
				m_objects.expandOne() = new hkDataObject(newObject);
				return hkDataObject(newObject);
			}
		}
		else
		{
			return hkDataObject(m_objects[index]->getImplementation());
		}
	}
	return hkDataObject(object);
}
