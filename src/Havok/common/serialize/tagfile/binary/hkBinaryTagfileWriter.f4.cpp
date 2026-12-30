// Functions of Havok/common/serialize/tagfile/binary/hkBinaryTagfileWriter in the original source (src: PDB 1.10.155).
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "shared/hkDataObject_Handle.h"
#include "shared/hkStringMapOperations.h"
#include "havok_base.h"
#include "shared/hkCachedHashMap.h"
#include "types/hkDataWorld.h"
#include "types/hkStridedBasicArray.h"
#include "types/hkDataRefCounted.h"

// @f4 0x1417e8790  Havok/common/serialize/tagfile/binary/hkBinaryTagfileWriter.cpp:380
namespace ns_Writer_MemberWriteFlags_ctor {
namespace
{
    struct Writer
    {
        struct MemberWriteFlags
        {
            MemberWriteFlags(int nm);

            hkArray<hkUint8>::Temp m_flags;
        };
    };
}

// src: PC_PDB_2019 0x1417e8790
Writer::MemberWriteFlags::MemberWriteFlags(int nm)
{
    m_flags.setSize((nm + 7) & ~7, 0);
    m_flags.setSize(nm);
}
}   // namespace ns_Writer_MemberWriteFlags_ctor

// @f4 0x1417e8850  Havok/common/serialize/tagfile/binary/hkBinaryTagfileWriter.cpp:110
namespace ns_Writer_ctor {
class hkTagfileWriter {
public:
  class AddDataObjectListener;
  struct Options;
};
class hkOArchive {
  char archiveState[32];

public:
  hkOArchive(hkStreamWriter *, hkBool);
};

struct StringMap;
extern void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_ctor(StringMap *, hkStringMapOperations);
struct StringMap {
  StringMap() { hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_ctor(this, hkStringMapOperations()); }
  void *m_elem;
  int m_numElems, m_hashMod;
  void *m_allocator;
};
extern void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_insert(void *, unsigned __int64, unsigned __int64);
struct ObjectMap {
  void *m_elem;
  int m_numElems, m_hashMod;
  ObjectMap() : m_elem(0), m_numElems(0), m_hashMod(-1) {}
};
extern unsigned hkMapBase_hkDataObject_Handle_int_Writer_HandleOps_insert(void *, hkMemoryAllocator &, hkDataObject_Handle,
                              int);
extern hkContainerTempAllocator::Allocator hkContainerTempAllocator_s_alloc;
struct TempMemory {
  static hkMemoryAllocator &get(const void *) { return hkContainerTempAllocator_s_alloc; }
};
struct ObjectInfo {
  hkDataObject_Handle handle;
  int classIndex, flags;
};
extern const char str_empty[];
class Writer {
  hkOArchive m_archive;
  StringMap m_classes, m_strings;
  int m_nextClass;
  ObjectMap m_objects;
  hkArray<char, TempMemory> m_buffer;
  hkArray<ObjectInfo, TempMemory> m_infos;
  hkTagfileWriter::AddDataObjectListener *m_listener;
  ObjectMap m_replacements;
  hkArray<void *, TempMemory> m_referenced;
  void *m_world;
  const hkTagfileWriter::Options &m_options;

public:
  Writer(hkStreamWriter *, hkTagfileWriter::AddDataObjectListener *,
         const hkTagfileWriter::Options &);
};
// src: PC_PDB_2019 0x1417e8850
Writer::Writer(hkStreamWriter *sw,
               hkTagfileWriter::AddDataObjectListener *listener,
               const hkTagfileWriter::Options &options)
    : m_archive(sw, false), m_nextClass(1), m_listener(listener), m_world(0),
      m_options(options) {
  hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_insert(&m_strings, reinterpret_cast<hkUlong>(str_empty), 0);
  hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_insert(&m_classes, reinterpret_cast<hkUlong>(str_empty), 0);
  hkDataObject_Handle nullObject = {0, 0};
  hkMapBase_hkDataObject_Handle_int_Writer_HandleOps_insert(&m_objects, hkContainerHeapAllocator::s_alloc, nullObject, 0);
  m_buffer.reserve(512);
  m_infos.reserve(128);
  ObjectInfo &info = m_infos.expandOne();
  info.handle = nullObject;
  info.classIndex = -1;
  info.flags = 0;
}
}   // namespace ns_Writer_ctor

// @f4 0x1417e8be0  Havok/common/serialize/tagfile/binary/hkBinaryTagfileWriter.cpp:1090
namespace ns_Writer_ListenerCache_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot of the thread's router)

// src: Havok (hkMemoryAllocator)
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator() throw();
    virtual void* blockAlloc(int numBytes) throw();
    virtual void blockFree(void* p, int numBytes) throw();
    virtual void* bufAlloc(int& reqNumBytesInOut) throw();
    virtual void bufFree(void* p, int numBytes) throw();
};

// src: Havok (hkContainerHeapAllocator::Allocator)
class hkContainerHeapAllocatorImpl : public hkMemoryAllocator
{
};

extern hkContainerHeapAllocatorImpl hkContainerTempAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // the allocator the handle map is released with

// src: Havok (hkContainerHeapAllocator)
struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get() { return hkContainerTempAllocator_s_alloc; }
};


// src: Havok (hkMemoryRouter, one per thread, found through a TLS slot)
class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance() { return *(hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter); }
    hkMemoryAllocator& heap() { return *m_heap; }

    hkLifoAllocator m_stack;        // 00
    hkMemoryAllocator* m_temp;      // 50
    hkMemoryAllocator* m_heap;      // 58
};

// src: Havok (hkDataRefCounted)
class hkDataRefCounted
{
public:
    virtual ~hkDataRefCounted() throw();

    void removeExternalReference() const { --m_externalCount; }
    void removeReference() const
    {
        if (--m_count == 0)
            delete this;
    }

    mutable unsigned short m_externalCount;   // 08
    mutable int m_count;                      // 0c
};

class hkDataObjectImpl : public hkDataRefCounted
{
};

// src: Havok (hkDataObject: a counted handle to an object implementation)
class hkDataObject
{
public:
    ~hkDataObject()
    {
        hkDataObjectImpl* impl = m_impl;
        if (impl)
        {
            impl->removeExternalReference();
            impl->removeReference();
        }
    }

    static void operator delete(void* p, size_t nbytes) { hkMemoryRouter::getInstance().heap().blockFree(p, (int)nbytes); }

    hkDataObjectImpl* m_impl;   // 00
};

// src: Havok (hkArray<T>, reduced)
template <class T>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    ~hkArray() { releaseMemory(); }

    int getSize() const { return m_size; }
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    T& operator[](int i) { return m_data[i]; }

    void releaseMemory()
    {
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
            hkContainerHeapAllocator::get().bufFree(m_data, getCapacity() * sizeof(T));
    }

    void clearAndDeallocate()
    {
        m_size = 0;
        releaseMemory();
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    T* m_data;                  // 00
    int m_size;                 // 08
    int m_capacityAndFlags;     // 0c
};

// hkMapBase<hkDataObject_Handle, int, Writer::HandleOps>::clearAndDeallocate (its anonymous-namespace name cannot be bound)
void hkMapBase_hkDataObject_Handle_int_Writer_HandleOps_clearAndDeallocate(void* map, hkMemoryAllocator& alloc) throw();

// src: Havok (hkMapBase<K, V, Ops>, reduced)
template <class K, class V, class Ops>
class hkMapBase
{
public:
    void clearAndDeallocate(hkMemoryAllocator& alloc) { hkMapBase_hkDataObject_Handle_int_Writer_HandleOps_clearAndDeallocate(this, alloc); }

    void* m_elem;               // 00
    int m_numElems;             // 08
    int m_hashMod;              // 0c
};

// src: Havok (hkMap<K, V, Ops>)
template <class K, class V, class Ops>
class hkMap : public hkMapBase<K, V, Ops>
{
public:
    ~hkMap() { this->clearAndDeallocate(hkContainerHeapAllocator_s_alloc); }
};

namespace
{
// src: PC_PDB_2019 (Havok/Common/Serialize/Tagfile/Binary/hkBinaryTagfileWriter.cpp)
class Writer
{
public:
    struct HandleOps
    {
    };

    struct ListenerCache
    {
        ~ListenerCache();

        void* m_listener;                                       // 00
        hkMap<hkDataObject_Handle, int, HandleOps> m_cache;     // 08
        hkArray<hkDataObject*> m_objects;                       // 18
    };
};

// src: PC_PDB_2019 0x1417e8be0
Writer::ListenerCache::~ListenerCache()
{
    for (int i = 0; i < m_objects.getSize(); ++i)
    {
        delete m_objects[i];
    }
    m_objects.clearAndDeallocate();
}
}
}   // namespace ns_Writer_ListenerCache_dtor

// @f4 0x1417e9460  Havok/common/serialize/tagfile/binary/hkBinaryTagfileWriter.cpp:670
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_Writer_writeArrayItems {
// `anonymous namespace'::Writer::_writeArrayItems  // src: PC_PDB_2019 0x1417e9460
// Written after the Havok 2014.1.0 SDK: hkDataArray, hkDataArray_Value, hkDataClass and hkDataArrayImpl are in Common/Serialize/Data/
// (hkDataObject.h, hkDataObject.inl, hkDataObjectImpl.h), hkTypeManager is in Common/Serialize/TypeManager/; the writer class lives in
// hkBinaryTagfileWriter.cpp, which is not shipped, so the body follows the SDK's own compiled hkSerialize.lib (statement order and
// variable names of its debug build).
// Writes the items of an array in the tag file's binary form, chosen by the array's type: an array of arrays or non-vector tuples
// writes each item through itself, a byte array writes bytes, an integer array writes its width marker and then integers, a real
// array writes floats, a vector tuple writes its real count (3 when every fourth component is zero) and the vectors, an array of
// structs first writes a bit mask of the members worth writing and then each such member's items, an array of pointers writes
// object references, an array of strings writes strings, and an array of arrays writes each child's size and items.

#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION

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
			hkBool isReal() const { return m_subType == SUB_TYPE_REAL; }
			hkBool isVoid() const { return m_subType == SUB_TYPE_VOID; }
			SubType getSubType() const { return m_subType; }

			SubType m_subType;
			Type* m_parent;
			int m_size; // shares its place with the type name in the SDK (a union)
		};
};

// Callees the shared map has no name for (the PDB calls them hkTypeManager::Type::getTupleSize and hkOArchive's write8u,
// writeFloat32 and writeArrayFloat32).
int hkTypeManager_Type_getTupleSize(const hkTypeManager::Type* type);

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

// src: Havok 2014.1.0 SDK, Common/Serialize/Data/hkDataObjectImpl.h (getHandle, its first virtual function)
class hkDataObjectImpl : public hkDataRefCounted
{
	public:

		virtual hkDataObject_Handle getHandle() const = 0;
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
		hkDataObjectImpl* getImplementation() { return m_impl; }
		hkBool32 isNull() const { return m_impl == 0; }

	private:

		hkDataObjectImpl* m_impl;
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

		int getNumMembers() const { return m_impl->getNumMembers(); }
		void getAllMemberInfo( hkArrayBase<hkDataClass_MemberInfo>& members ) const { m_impl->getAllMemberInfo(members); }

	private:

		hkDataClassImpl* m_impl;
};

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
			char unknown0[0x14];
			hkInt32 m_objectRememberTag;
		};

		struct ListenerCache
		{
			hkDataObject getCachedDataObject(const hkDataObject& object)
			{
				if (m_listener && !object.isNull())
				{
					hkDataObject_Handle h = object.getHandle();
					int index = m_handleToIndex.getWithDefault(h, -1);
					if (index != -1)
					{
						return hkDataObject(m_objects[index]->getImplementation());
					}
				}
				return hkDataObject(object);
			}

			void* m_listener;
			hkMapBase<hkDataObject_Handle, int, HandleOps> m_handleToIndex;
			hkArrayBase<hkDataObject*> m_objects;
		};

		void writeInt(hkInt64 value);
		void writeString(const char* s);
		template <typename WrittenType>
		hkUint32 worthWriting(const WrittenType& value);
		void _writeArrayItems(const hkDataArray& arr, int asize);

		void writeFloat(hkReal r)
		{
			hkOArchive_writeFloat32(this, r);
		}
		void writeFloatArray(const hkReal* r, int n)
		{
			hkOArchive_writeArrayFloat32(this, r, n);
		}

		char unknown20[0x38];
		hkMapBase<hkDataObject_Handle, int, HandleOps> m_objectToDetail;
		char unknown68[0x10];
		hkArrayBase<ObjectDetails> m_details;
		ListenerCache m_listenerCache;
	};
}

// src: Havok 2014.1.0 SDK, hkSerialize.lib (hkBinaryTagfileWriter.obj; its symbol records): the writer's reference writer, kept at its
// own address in the game; the body is the one proven at 0x1417eca80
// @f4-second-body 0x1417eca80
void Writer_writeObjectReference(Writer* writer, const hkDataObject& obj)
{
	hkDataObject objToSave = writer->m_listenerCache.getCachedDataObject(obj);
	int detailIndex = writer->m_objectToDetail.getWithDefault(objToSave.getHandle(), -1);
	hkInt32 objectRememberTag = writer->m_details[detailIndex].m_objectRememberTag;
	writer->writeInt(objectRememberTag);
}

void Writer::_writeArrayItems(const hkDataArray& arr, int asize)
{
	hkTypeManager::Type* type = arr.getType();

	if (type->isTuple() && !type->isVec())
	{
		for (int i = 0; i < asize; i++)
		{
			hkDataArray a = arr[i].asArray();
			_writeArrayItems(a, a.getSize());
		}
		return;
	}

	switch (type->getSubType())
	{
		case hkTypeManager::SUB_TYPE_VOID:
		{
			return;
		}
		case hkTypeManager::SUB_TYPE_BYTE:
		{
			for (int i = 0; i < asize; i++)
			{
				hkOArchive_write8u(this, (hkUchar)arr[i].asInt());
			}
			break;
		}
		case hkTypeManager::SUB_TYPE_INT:
		{
			if (arr.getUnderlyingIntegerSize() == 4)
			{
				hkOArchive_write8u(this, 8);
				for (int i = 0; i < asize; i++)
				{
					writeInt(arr[i].asInt());
				}
			}
			else
			{
				hkOArchive_write8u(this, 0x10);
				for (int i = 0; i < asize; i++)
				{
					writeInt(arr[i].asInt64());
				}
			}
			break;
		}
		case hkTypeManager::SUB_TYPE_REAL:
		{
			for (int i = 0; i < asize; i++)
			{
				writeFloat(arr[i].asReal());
			}
			break;
		}
		case hkTypeManager::SUB_TYPE_TUPLE:
		{
			if (type->isVec())
			{
				int numReal = hkTypeManager_Type_getTupleSize(type);
				int numRealOut = numReal;

				if (numReal == 4)
				{
					numRealOut = 3;
					const hkReal realZero = 0.0f;
					for (int i = 0; i < asize; i++)
					{
						const hkReal* r = arr[i].asVec(numReal);
						if (hkString_memCmp(r + 3, &realZero, 4) != 0)
						{
							numRealOut = 4;
							break;
						}
					}
					writeInt(numRealOut);
				}
				for (int i = 0; i < asize; i++)
				{
					const hkReal* r = arr[i].asVec(numReal);
					writeFloatArray(r, numRealOut);
				}
			}
			break;
		}
		case hkTypeManager::SUB_TYPE_CLASS:
		{
			int numMembers = arr.getClass().getNumMembers();
			hkArray<hkDataClass_MemberInfo, hkContainerTempAllocator> minfos(numMembers);
			arr.getClass().getAllMemberInfo(minfos);

			MemberWriteFlags flags(numMembers);

			for (int memberIndex = 0; memberIndex < numMembers; memberIndex++)
			{
				const hkDataClass_MemberInfo& minfo = minfos[memberIndex];
				if (minfo.m_type->isVoid())
				{
					continue;
				}
				hkDataArray m = arr.swizzleObjectMember(minfo.m_name);
				for (int i = 0; i < m.getSize(); i++)
				{
					if (worthWriting(m[i]))
					{
						flags.memberInteresting(memberIndex) = 1;
						break;
					}
				}
			}
			{
				hkArray<hkUint8, hkContainerTempAllocator> buf;
				buf.setSize(flags.getNumBytes());
				flags.toBytes(buf.begin());
				writeRaw(buf.begin(), buf.getSize());
			}
			for (int memberIndex = 0; memberIndex < numMembers; memberIndex++)
			{
				if (flags.memberInteresting(memberIndex))
				{
					const hkDataClass_MemberInfo& minfo = minfos[memberIndex];
					hkDataArray m = arr.swizzleObjectMember(minfo.m_name);
					_writeArrayItems(m, asize);
				}
			}
			break;
		}
		case hkTypeManager::SUB_TYPE_POINTER:
		{
			for (int i = 0; i < asize; i++)
			{
				Writer_writeObjectReference(this, arr[i].asObject());
			}
			break;
		}
		case hkTypeManager::SUB_TYPE_CSTRING:
		{
			for (int i = 0; i < asize; i++)
			{
				const char* s = arr[i].asString();
				writeString(s);
			}
			break;
		}
		case hkTypeManager::SUB_TYPE_ARRAY:
		{
			for (int i = 0; i < asize; i++)
			{
				hkDataArray childArr = arr[i].asArray();
				int childSize = childArr.getSize();
				writeInt(childSize);
				_writeArrayItems(childArr, childSize);
			}
			break;
		}
		default:
			break;
	}
}
}   // namespace ns_Writer_writeArrayItems
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1417e9be0  Havok/common/serialize/tagfile/binary/hkBinaryTagfileWriter.cpp:984
namespace ns_Writer_writeMembersCommon {
class hkDataClassImpl;
class hkDataWorld;
class hkDataObjectImpl;
class hkTypeManager { public: struct Type; };
struct hkDataClass_MemberInfo {
    const char* m_name;
    hkDataClassImpl* m_owner;
    const hkTypeManager::Type* m_type;
    const void* m_valuePtr;
    hkDataClass_MemberInfo() : m_name(0), m_owner(0), m_type(0), m_valuePtr(0) {}
};
class hkDataObject_Value {
    hkDataObjectImpl* m_impl;
    const void* m_handle;
public:
    hkDataObject_Value(const hkDataObject_Value&);
};
class hkDataClassImpl {
public:
    virtual ~hkDataClassImpl();
    virtual const hkDataWorld* getWorld() const = 0;
    virtual const char* getName() const = 0;
    virtual int getVersion() const = 0;
    virtual hkDataClassImpl* getParent() const = 0;
    virtual bool isSuperClass(const hkDataClassImpl*) const = 0;
    virtual int getNumDeclaredMembers() const = 0;
    virtual void getDeclaredMemberInfo(int, hkDataClass_MemberInfo&) const = 0;
    virtual int getDeclaredMemberIndexByName(const char*) const = 0;
    virtual int getNumMembers() const = 0;
    virtual void getMemberInfo(int, hkDataClass_MemberInfo&) const = 0;
    virtual int getMemberIndexByName(const char*) const = 0;
    virtual void getAllMemberInfo(hkArrayBase<hkDataClass_MemberInfo>&) const = 0;
};
class hkDataObjectImpl {
public:
    virtual ~hkDataObjectImpl();
    virtual hkDataObject_Handle getHandle() const = 0;
    virtual const hkDataClassImpl* getClass() const = 0;
    virtual hkDataObject_Value accessByName(const char*) const = 0;
};
class hkDataClass { public: const hkDataClassImpl* m_impl; };
class hkDataObject { public: hkDataObjectImpl* m_impl; };
class hkOArchive { public: int writeRaw(const void*, int); };
namespace {
class Writer {
    hkOArchive m_archive;
    char writerState[0x67];
    hkArray<hkUint8> m_packedFlags;
public:
    struct ObjectDetails { char objectInfo[16]; int flagsOffset; };
    class MemberWriteFlags : public hkArray<hkUint8,hkContainerTempAllocator> {
    public:
        MemberWriteFlags(int);
        void fromBytes(const hkUint8*,int);
    };
    void writeBinaryValue(const hkDataObject_Value&,const hkDataClass_MemberInfo&);
    void _writeMembersCommon(const hkDataObject&,const ObjectDetails&);
};
// src: PC_PDB_2019 0x1417e9be0
void Writer::_writeMembersCommon(const hkDataObject& obj,const ObjectDetails& details)
{
    const hkDataClass klass = { obj.m_impl->getClass() };
    int numMembers = klass.m_impl->getNumMembers();
    MemberWriteFlags flags(numMembers);
    {
        int byteCount = ((flags.getSize() + 7) & ~7) / 8;
        hkArray<hkUint8,hkContainerTempAllocator> bytes(&m_packedFlags[details.flagsOffset], byteCount, byteCount);
        m_archive.writeRaw(bytes.begin(), bytes.getSize());
        flags.fromBytes(bytes.begin(), bytes.getSize());
    }
    hkArray<hkDataClass_MemberInfo,hkContainerTempAllocator> memberInfos(numMembers);
    klass.m_impl->getAllMemberInfo(memberInfos);
    for (hkLong i = 0; i < numMembers; ++i) {
        const hkDataClass_MemberInfo& member = memberInfos.begin()[i];
        if (flags.begin()[i]) {
            hkDataObject_Value value = obj.m_impl->accessByName(member.m_name);
            writeBinaryValue(value, member);
        }
    }
}
}
}   // namespace ns_Writer_writeMembersCommon

// @f4 0x1417e9f30  Havok/common/serialize/tagfile/binary/hkBinaryTagfileWriter.cpp:1112
namespace ns_Writer_ListenerCache_callListenerAndCache {
// src: PC_PDB_2019 0x1415046e0
struct hkDataObject_Handle
{
    const void* m_object;
    const void* m_type;

    bool operator==(const hkDataObject_Handle& other) const
    {
        return other.m_object == m_object && other.m_type == m_type;
    }
};

// src: RTTI
class hkDataObjectImpl
{
public:
    virtual ~hkDataObjectImpl();
    virtual hkDataObject_Handle getHandle() const = 0;

    void addReference()
    {
        ++m_externalCount;
        ++m_referenceCount;
    }

    void removeReference()
    {
        --m_externalCount;
        if (--m_referenceCount == 0)
            delete this;
    }

private:
    // src: reasoned names for the wrapper count and total reference count
    unsigned short m_externalCount;
    int m_referenceCount;
};

// src: PC_PDB_2019 0x1417e9f30
class hkDataObject
{
public:
    hkDataObject(const hkDataObject& object) : m_impl(object.m_impl)
    {
        if (m_impl)
            m_impl->addReference();
    }

    ~hkDataObject()
    {
        if (m_impl)
            m_impl->removeReference();
    }

    bool isNull() const { return m_impl == 0; }

    hkDataObject_Handle getHandle() const
    {
        hkDataObject_Handle nullHandle = {0, 0};
        return m_impl ? m_impl->getHandle() : nullHandle;
    }

    __forceinline void* operator new(size_t size)
    {
        return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(size));
    }

    __forceinline void operator delete(void* object)
    {
        hkMemoryRouter::getInstance().heap().blockFree(object, sizeof(hkDataObject));
    }

private:
    hkDataObjectImpl* m_impl;
};

// src: RTTI
class hkTagfileWriter
{
public:
    class AddDataObjectListener
    {
    public:
        virtual ~AddDataObjectListener();
        virtual void reservedSlotOne() = 0;
        virtual void reservedSlotTwo() = 0;
        virtual void reservedSlotThree() = 0;
        virtual hkDataObject addDataObjectCallback(const hkDataObject& object) = 0;
    };
};

extern hkContainerHeapAllocator::Allocator hkContainerTempAllocator_s_alloc;
extern int hkMapBase_hkDataObject_Handle_int_Writer_HandleOps_getWithDefault(const void* map, hkDataObject_Handle key, int fallback);
extern unsigned int hkMapBase_hkDataObject_Handle_int_Writer_HandleOps_insert(void* map, hkMemoryAllocator& allocator, hkDataObject_Handle key, int value);

namespace
{
    struct Writer
    {
        // src: PC_PDB_2019 0x1417eac70
        struct HandleOps;

        // src: PC_PDB_2019 0x1417e9f30
        class ListenerCache
        {
        public:
            hkDataObject callListenerAndCache(const hkDataObject& object);

        private:
            // src: reasoned names for the listener, handle lookup, and owned replacements
            hkTagfileWriter::AddDataObjectListener* m_listener;
            hkMap<hkDataObject_Handle, int, HandleOps> m_cache;
            hkArray<hkDataObject*> m_replacements;
        };
    };
}

// src: PC_PDB_2019 0x1417e9f30
hkDataObject Writer::ListenerCache::callListenerAndCache(const hkDataObject& object)
{
    if (m_listener && !object.isNull()) {
        const hkDataObject_Handle handle = object.getHandle();
        const int index = hkMapBase_hkDataObject_Handle_int_Writer_HandleOps_getWithDefault(&m_cache, handle, -1);
        if (index == -1) {
            hkDataObject newObject = m_listener->addDataObjectCallback(object);
            if (!(object.getHandle() == newObject.getHandle())) {
                hkMapBase_hkDataObject_Handle_int_Writer_HandleOps_insert(&m_cache, hkContainerHeapAllocator::s_alloc, handle, m_replacements.getSize());
                hkDataObject* replacement = new hkDataObject(newObject);
                m_replacements._expandOne(hkContainerTempAllocator_s_alloc) = replacement;
                return newObject;
            }
        } else {
            return *m_replacements[index];
        }
    }
    return object;
}
}   // namespace ns_Writer_ListenerCache_callListenerAndCache

// @f4 0x1417eb1f0  Havok/common/serialize/tagfile/binary/hkBinaryTagfileWriter.cpp:466
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_Writer_scanArray {
// `anonymous namespace'::Writer::scanArray  // src: PC_PDB_2019 0x1417eb1f0
// Written after the Havok 2014.1.0 SDK: hkDataArray, hkDataArray_Value, hkDataClass and hkDataObject are in Common/Serialize/Data/
// (hkDataObject.h, hkDataObject.inl, hkDataObjectImpl.h), hkTypeManager is in Common/Serialize/TypeManager/; the writer class lives in
// hkBinaryTagfileWriter.cpp, which is not shipped, so the body follows the SDK's own compiled hkSerialize.lib (statement order and
// variable names of its debug build).
// Walks an array to find the objects it refers to, queuing them on the to-do list: an array of pointers queues each pointee for
// writing (mode 0); an array of structs first writes the struct's class and then, member by member, queues the pointers, scans the
// embedded structs for pointers at once, and recurses into member arrays; an array of arrays or tuples recurses into each child.

#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION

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
		hkDataObjectImpl* getImplementation() { return m_impl; }
		hkBool32 isNull() const { return m_impl == 0; }

	private:

		hkDataObjectImpl* m_impl;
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

namespace
{
	struct Writer;
}

// Callee the shared map has no name for (the PDB calls it Writer::writeClass).
void Writer_writeClass(Writer* writer, const hkDataClass& k);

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
			char unknown0[0x14];
			hkInt32 m_objectRememberTag;
		};

		struct ListenerCache
		{
			hkDataObject getCachedDataObject(const hkDataObject& object)
			{
				if (m_listener && !object.isNull())
				{
					hkDataObject_Handle h = object.getHandle();
					int index = m_handleToIndex.getWithDefault(h, -1);
					if (index != -1)
					{
						return hkDataObject(m_objects[index]->getImplementation());
					}
				}
				return hkDataObject(object);
			}

			void* m_listener;
			hkMapBase<hkDataObject_Handle, int, HandleOps> m_handleToIndex;
			hkArrayBase<hkDataObject*> m_objects;
		};

		void writeInt(hkInt64 value);
		void writeString(const char* s);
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

		void scanArray(hkDataArray& arrToScan, hkArray<TodoItem, hkContainerTempAllocator>& objsTodo, unsigned int immediate);
		void scanObjectForPointers(const hkDataObject& objToScan, hkArray<TodoItem, hkContainerTempAllocator>& objsTodo, unsigned int immediate);

		void writeFloat(hkReal r)
		{
			hkOArchive_writeFloat32(this, r);
		}
		void writeFloatArray(const hkReal* r, int n)
		{
			hkOArchive_writeArrayFloat32(this, r, n);
		}

		hkStringMap<int, hkContainerHeapAllocator> m_stringMap;
		hkStringMap<int, hkContainerHeapAllocator> m_classMap;
		char unknown50[0x8];
		hkMapBase<hkDataObject_Handle, int, HandleOps> m_objectToDetail;
		char unknown68[0x10];
		hkArrayBase<ObjectDetails> m_details;
		ListenerCache m_listenerCache;
	};
}

void Writer::scanArray(hkDataArray& arrToScan, hkArray<TodoItem, hkContainerTempAllocator>& objsTodo, unsigned int immediate)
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
			Writer_writeClass(this, k);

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
							scanObjectForPointers(objs[i].asObject(), objsTodo, 1);
						}
						break;
					}
					case hkTypeManager::SUB_TYPE_ARRAY:
					{
						hkDataArray childArray = arrToScan.swizzleObjectMember(minfo.m_name);
						scanArray(childArray, objsTodo, immediate);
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
				scanArray(arr, objsTodo, immediate);
			}
			break;
		}
		default:
			break;
	}
}
}   // namespace ns_Writer_scanArray
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1417eb6d0  Havok/common/serialize/tagfile/binary/hkBinaryTagfileWriter.cpp:556
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_Writer_scanObjectForPointers {
// Writer_scanObjectForPointers  // src: PC_PDB_2019 0x1417eb6d0
// Written after the Havok 2014.1.0 SDK: hkDataObject, hkDataObject_Value and hkDataArray are in Common/Serialize/Data/ (hkDataObject.h,
// hkDataObject.inl, hkDataObjectImpl.h), hkTypeManager is in Common/Serialize/TypeManager/; the writer class lives in
// hkBinaryTagfileWriter.cpp, which is not shipped, so the body follows the SDK's own compiled hkSerialize.lib (statement order and
// variable names of its debug build).
// Goes through the members of an object to find the objects it refers to: a member whose type can reach a struct is looked at by
// kind; a pointer is queued on the to-do list (mode 0), a struct is queued (mode 1) or, when asked to scan at once, scanned
// recursively, and an array or tuple is scanned through the array scanner.

#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION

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

// @f4-second-body 0x1417eb9d0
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
}   // namespace ns_Writer_scanObjectForPointers
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1417ec160  Havok/common/serialize/tagfile/binary/hkBinaryTagfileWriter.cpp:845
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_Writer_writeBinaryValue {
// `anonymous namespace'::Writer::writeBinaryValue  // src: PC_PDB_2019 0x1417ec160
// Written after the Havok 2014.1.0 SDK: hkDataObject_Value, hkDataArray, hkDataClass and hkDataWorld are in Common/Serialize/Data/
// (hkDataObject.h, hkDataObject.inl, hkDataObjectImpl.h), hkTypeManager is in Common/Serialize/TypeManager/; the writer class lives in
// hkBinaryTagfileWriter.cpp, which is not shipped, so the body follows the SDK's own compiled hkSerialize.lib (statement order and
// variable names of its debug build).
// Writes the value of one member in the tag file's binary form: a tuple that is not a vector, and an array, go through
// _writeArrayItems (an array first writes its size and, for an array of classes with an unnamed element type, the index of the
// element class); every other value is written by its type: a byte, an integer, a real, a vector of reals, an object reference,
// a struct or a string.

#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION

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
		hkDataObjectImpl* getImplementation() { return m_impl; }
		hkBool32 isNull() const { return m_impl == 0; }

	private:

		hkDataObjectImpl* m_impl;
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
			char unknown0[0x14];
			hkInt32 m_objectRememberTag;
		};

		struct ListenerCache
		{
			hkDataObject getCachedDataObject(const hkDataObject& object)
			{
				if (m_listener && !object.isNull())
				{
					hkDataObject_Handle h = object.getHandle();
					int index = m_handleToIndex.getWithDefault(h, -1);
					if (index != -1)
					{
						return hkDataObject(m_objects[index]->getImplementation());
					}
				}
				return hkDataObject(object);
			}

			void* m_listener;
			hkMapBase<hkDataObject_Handle, int, HandleOps> m_handleToIndex;
			hkArrayBase<hkDataObject*> m_objects;
		};

		void writeInt(hkInt64 value);
		void writeString(const char* s);
		template <typename WrittenType>
		hkUint32 worthWriting(const WrittenType& value);
		void _writeArrayItems(const hkDataArray& arr, int asize);
		void _writeMembersCommon(const hkDataObject& obj, const ObjectDetails& details);
		void writeBinaryValue(const hkDataObject_Value& value, const hkDataClass_MemberInfo& minfo);

		void writeFloat(hkReal r)
		{
			hkOArchive_writeFloat32(this, r);
		}
		void writeFloatArray(const hkReal* r, int n)
		{
			hkOArchive_writeArrayFloat32(this, r, n);
		}

		hkStringMap<int, hkContainerHeapAllocator> m_stringMap;
		hkStringMap<int, hkContainerHeapAllocator> m_classMap;
		char unknown50[0x8];
		hkMapBase<hkDataObject_Handle, int, HandleOps> m_objectToDetail;
		char unknown68[0x10];
		hkArrayBase<ObjectDetails> m_details;
		ListenerCache m_listenerCache;
	};
}

// src: Havok 2014.1.0 SDK, hkSerialize.lib (hkBinaryTagfileWriter.obj; its symbol records): the writer's reference writer, kept at its
// own address in the game; the body is the one proven at 0x1417eca80
// @f4-second-body 0x1417eca80
void Writer_writeObjectReference(Writer* writer, const hkDataObject& obj)
{
	hkDataObject objToSave = writer->m_listenerCache.getCachedDataObject(obj);
	int detailIndex = writer->m_objectToDetail.getWithDefault(objToSave.getHandle(), -1);
	hkInt32 objectRememberTag = writer->m_details[detailIndex].m_objectRememberTag;
	writer->writeInt(objectRememberTag);
}

// src: Havok 2014.1.0 SDK, hkSerialize.lib (hkBinaryTagfileWriter.obj; its symbol records): the writer's struct writer, kept at its
// own address in the game; the body is the one proven at 0x1417ecd30
// @f4-second-body 0x1417ecd30
void Writer_writeStructReal(Writer* writer, const hkDataObject& obj)
{
	int detailIndex = writer->m_objectToDetail.getWithDefault(obj.getHandle(), -1);
	const Writer::ObjectDetails& details = writer->m_details[detailIndex];
	writer->_writeMembersCommon(obj, details);
}

// src: Havok 2014.1.0 SDK, hkSerialize.lib (hkBinaryTagfileWriter.obj; its symbol records): the writer's array writer, kept at its
// own address in the game; the body is the one proven at 0x1417e9460
// @f4-second-body 0x1417e9460
void Writer::_writeArrayItems(const hkDataArray& arr, int asize)
{
	hkTypeManager::Type* type = arr.getType();

	if (type->isTuple() && !type->isVec())
	{
		for (int i = 0; i < asize; i++)
		{
			hkDataArray a = arr[i].asArray();
			_writeArrayItems(a, a.getSize());
		}
		return;
	}

	switch (type->getSubType())
	{
		case hkTypeManager::SUB_TYPE_VOID:
		{
			return;
		}
		case hkTypeManager::SUB_TYPE_BYTE:
		{
			for (int i = 0; i < asize; i++)
			{
				hkOArchive_write8u(this, (hkUchar)arr[i].asInt());
			}
			break;
		}
		case hkTypeManager::SUB_TYPE_INT:
		{
			if (arr.getUnderlyingIntegerSize() == 4)
			{
				hkOArchive_write8u(this, 8);
				for (int i = 0; i < asize; i++)
				{
					writeInt(arr[i].asInt());
				}
			}
			else
			{
				hkOArchive_write8u(this, 0x10);
				for (int i = 0; i < asize; i++)
				{
					writeInt(arr[i].asInt64());
				}
			}
			break;
		}
		case hkTypeManager::SUB_TYPE_REAL:
		{
			for (int i = 0; i < asize; i++)
			{
				writeFloat(arr[i].asReal());
			}
			break;
		}
		case hkTypeManager::SUB_TYPE_TUPLE:
		{
			if (type->isVec())
			{
				int numReal = hkTypeManager_Type_getTupleSize(type);
				int numRealOut = numReal;

				if (numReal == 4)
				{
					numRealOut = 3;
					const hkReal realZero = 0.0f;
					for (int i = 0; i < asize; i++)
					{
						const hkReal* r = arr[i].asVec(numReal);
						if (hkString_memCmp(r + 3, &realZero, 4) != 0)
						{
							numRealOut = 4;
							break;
						}
					}
					writeInt(numRealOut);
				}
				for (int i = 0; i < asize; i++)
				{
					const hkReal* r = arr[i].asVec(numReal);
					writeFloatArray(r, numRealOut);
				}
			}
			break;
		}
		case hkTypeManager::SUB_TYPE_CLASS:
		{
			int numMembers = arr.getClass().getNumMembers();
			hkArray<hkDataClass_MemberInfo, hkContainerTempAllocator> minfos(numMembers);
			arr.getClass().getAllMemberInfo(minfos);

			MemberWriteFlags flags(numMembers);

			for (int memberIndex = 0; memberIndex < numMembers; memberIndex++)
			{
				const hkDataClass_MemberInfo& minfo = minfos[memberIndex];
				if (minfo.m_type->isVoid())
				{
					continue;
				}
				hkDataArray m = arr.swizzleObjectMember(minfo.m_name);
				for (int i = 0; i < m.getSize(); i++)
				{
					if (worthWriting(m[i]))
					{
						flags.memberInteresting(memberIndex) = 1;
						break;
					}
				}
			}
			{
				hkArray<hkUint8, hkContainerTempAllocator> buf;
				buf.setSize(flags.getNumBytes());
				flags.toBytes(buf.begin());
				writeRaw(buf.begin(), buf.getSize());
			}
			for (int memberIndex = 0; memberIndex < numMembers; memberIndex++)
			{
				if (flags.memberInteresting(memberIndex))
				{
					const hkDataClass_MemberInfo& minfo = minfos[memberIndex];
					hkDataArray m = arr.swizzleObjectMember(minfo.m_name);
					_writeArrayItems(m, asize);
				}
			}
			break;
		}
		case hkTypeManager::SUB_TYPE_POINTER:
		{
			for (int i = 0; i < asize; i++)
			{
				Writer_writeObjectReference(this, arr[i].asObject());
			}
			break;
		}
		case hkTypeManager::SUB_TYPE_CSTRING:
		{
			for (int i = 0; i < asize; i++)
			{
				const char* s = arr[i].asString();
				writeString(s);
			}
			break;
		}
		case hkTypeManager::SUB_TYPE_ARRAY:
		{
			for (int i = 0; i < asize; i++)
			{
				hkDataArray childArr = arr[i].asArray();
				int childSize = childArr.getSize();
				writeInt(childSize);
				_writeArrayItems(childArr, childSize);
			}
			break;
		}
		default:
			break;
	}
}

void Writer::writeBinaryValue(const hkDataObject_Value& value, const hkDataClass_MemberInfo& minfo)
{
	hkTypeManager::Type* type = value.getType();

	if (type->isTuple() && !type->isVec())
	{
		hkDataArray a = value.asArray();
		_writeArrayItems(a, a.getSize());
	}
	else if (type->isArray())
	{
		hkDataArray a = value.asArray();
		int asize = a.getSize();
		writeInt(asize);

		hkTypeManager::Type* memParentType = minfo.m_type->getParent();
		if (memParentType->isClass() && hkTypeManager_Type_getTypeName(memParentType) == 0)
		{
			hkTypeManager::Type* arrParentType = type->getParent();
			const hkDataWorld* world = value.m_impl->getClass()->getWorld();
			hkDataClassImpl* clsImpl = world->findClass(hkTypeManager_Type_getTypeName(arrParentType));
			hkDataClass k(clsImpl);
			int clsId = m_classMap.getWithDefault(k.getName(), 0);
			writeInt(clsId);
		}
		_writeArrayItems(a, asize);
	}
	else
	{
		switch (type->getSubType())
		{
			case hkTypeManager::SUB_TYPE_BYTE:
			{
				hkUchar v = (hkUchar)value.asInt();
				hkOArchive_write8u(this, v);
				break;
			}
			case hkTypeManager::SUB_TYPE_INT:
			{
				hkInt64 v = value.asInt64();
				writeInt(v);
				break;
			}
			case hkTypeManager::SUB_TYPE_REAL:
			{
				hkReal r = value.asReal();
				writeFloat(r);
				break;
			}
			case hkTypeManager::SUB_TYPE_TUPLE:
			{
				if (type->isVec())
				{
					int numReal = hkTypeManager_Type_getTupleSize(type);
					writeFloatArray(value.asVec(numReal), numReal);
				}
				break;
			}
			case hkTypeManager::SUB_TYPE_POINTER:
			{
				Writer_writeObjectReference(this, value.asObject());
				break;
			}
			case hkTypeManager::SUB_TYPE_CLASS:
			{
				Writer_writeStructReal(this, value.asObject());
				break;
			}
			case hkTypeManager::SUB_TYPE_CSTRING:
			{
				writeString(value.asString());
				break;
			}
			default:
				break;
		}
	}
}
}   // namespace ns_Writer_writeBinaryValue
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1417ec490  Havok/common/serialize/tagfile/binary/hkBinaryTagfileWriter.cpp:227
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_Writer_writeClass {
// `anonymous namespace'::Writer::writeClass  // src: PC_PDB_2019 0x1417ec490
// Written after the Havok 2014.1.0 SDK: hkDataClass, hkDataClassImpl and hkDataWorld are in Common/Serialize/Data/
// (hkDataObject.h, hkDataObjectImpl.h), hkStringMap in Common/Base/Container/StringMap/, hkTypeManager in
// Common/Serialize/TypeManager/; the writer class lives in hkBinaryTagfileWriter.cpp, which is not shipped, so the body
// follows the SDK's own compiled hkSerialize.lib (statement order and variable names of its debug build).
// Writes the description of a class into the tag file once: the parent class first, then the class name, version,
// parent index and member count, then every declared member (name, legacy type, tuple size, class name), and finally
// the classes the members refer to. A class that was written before is only looked up and its index returned.

#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION

// Private stand-ins until include/ has the classes (layouts from the game's offsets; the SDK's headers, trimmed to the members used).
// src: Havok 2014.1.0 SDK, Common/Serialize/TypeManager/hkTypeManager.h (the members used)
struct hkLegacyType
{
	enum Type
	{
		TYPE_VOID = 0,
		TYPE_BYTE,
		TYPE_INT,
		TYPE_REAL,
		TYPE_VEC_4,
		TYPE_VEC_8,
		TYPE_VEC_12,
		TYPE_VEC_16,
		TYPE_OBJECT,
		TYPE_STRUCT,
		TYPE_CSTRING,
		TYPE_NUM_BASIC_TYPES,
		TYPE_MASK_BASIC_TYPES = 0xf,
		TYPE_TUPLE = 0x20
	};
};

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

			SubType m_subType;
		};

		static hkLegacyType::Type getLegacyType(Type* type, const char** className, int& numTupleOut);
};

class hkDataClassImpl;

// Callees the shared map has no name for (the PDB calls them hkTypeManager::Type::getTypeName and hkOArchive::write8u).
const char* hkTypeManager_Type_getTypeName(const hkTypeManager::Type* type);

// src: Havok 2014.1.0 SDK, Common/Serialize/Data/hkDataObjectDeclarations.h
struct hkDataClass_MemberInfo
{
	hkDataClass_MemberInfo() : m_name(0), m_owner(0), m_type(0), m_valuePtr(0) {}
	const char* m_name;
	const hkDataClassImpl* m_owner;
	hkTypeManager::Type* m_type;
	const void *m_valuePtr;
};


class hkDataWorld;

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
};

// src: Havok 2014.1.0 SDK, Common/Serialize/Data/hkDataObject.h (the members used)
class hkDataClass
{
	public:

		typedef hkDataClass_MemberInfo MemberInfo;

		hkDataClass( hkDataClassImpl* impl ) : m_impl(impl) {}
		~hkDataClass() {}

		const char* getName() const { return m_impl->getName(); }
		int getVersion() const { return m_impl->getVersion(); }
		hkDataClass getParent() const { return hkDataClass(m_impl->getParent()); }
		const hkDataWorld* getWorld() const { return m_impl->getWorld(); }
		int getNumDeclaredMembers() const { return m_impl->getNumDeclaredMembers(); }
		void getAllDeclaredMemberInfo( hkArrayBase<MemberInfo>& minfo ) const;
		const hkDataClassImpl* getImplementation() const { return m_impl; }

	private:

		hkDataClassImpl* m_impl;
};

// src: Havok 2014.1.0 SDK, Common/Base/System/Io/OArchive/hkOArchive.h (the members used)
class hkOArchive;
void hkOArchive_write8u(hkOArchive* archive, hkUchar u);

// src: Havok 2014.1.0 SDK, Common/Base/System/Io/OArchive/hkOArchive.h (the members used)
class hkStreamWriter;
class hkOArchive : public hkReferencedObject
{
	public:

	protected:

		hkStreamWriter* m_writer;
		hkBool m_byteSwap;
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/StringMap/hkCachedHashMap.h (the members used)
template <typename OPS, typename ALLOC>
class hkCachedHashMap
{
	public:

		void insert( hkUlong key, hkUlong val );
		hkUlong getWithDefault( hkUlong key, hkUlong def ) const;
		int getSize() const { return m_numElems; }

		void* m_elem;
		int m_numElems;
		int m_hashMod;
		OPS m_ops;
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/StringMap/hkStringMap.h (the members used)
template <typename MapValue, typename ALLOC=hkContainerHeapAllocator>
class hkStringMap
{
	public:

		void insert( const char* key, MapValue val )
		{
			m_map.insert( hkUlong(key), hkUlong(val) );
		}
		MapValue getWithDefault( const char* key, MapValue def ) const
		{
			return (MapValue)m_map.getWithDefault( hkUlong(key), hkUlong(def) );
		}
		int getSize() const
		{
			return m_map.getSize();
		}

		hkCachedHashMap<hkStringMapOperations, ALLOC> m_map;
};

namespace
{
	// src: Havok 2014.1.0 SDK, Common/Serialize/Tagfile/Binary/hkBinaryTagfileWriter.cpp (not shipped; the local names of the
	// function are from the compiled debug library, the member names are ours)
	struct Writer : public hkOArchive
	{
		void writeInt(hkInt64 value);
		void writeString(const char* s);
		int writeClass(const hkDataClass& klass);

		hkStringMap<int, hkContainerHeapAllocator> m_stringMap;
		hkStringMap<int, hkContainerHeapAllocator> m_classMap;
	};
}

int Writer::writeClass(const hkDataClass& klass)
{
	if (klass.getImplementation() == 0)
	{
		return 0;
	}

	int clsId = m_classMap.getWithDefault(klass.getName(), -1);
	if (clsId >= 0)
	{
		return clsId;
	}

	int parId = writeClass(klass.getParent());

	clsId = m_classMap.getWithDefault(klass.getName(), -1);
	if (clsId == -1)
	{
		clsId = m_classMap.getSize();
		m_classMap.insert(klass.getName(), clsId);

		int numMembers = klass.getNumDeclaredMembers();
		hkArray<hkDataClass_MemberInfo, hkContainerTempAllocator> minfos(numMembers);
		klass.getAllDeclaredMemberInfo(minfos);

		hkOArchive_write8u(this, 4);
		writeString(klass.getName());
		writeInt(klass.getVersion());
		if (klass.getVersion() < 0)
		{
			// the SDK warns here in its debug build (hkBinaryTagfileWriter.cpp line 260); the call stays in the game (kept for the bytes:
			// without this test the function differs)
		}
		writeInt(parId);
		writeInt(numMembers);

		for (int memberIndex = 0; memberIndex < numMembers; memberIndex++)
		{
			const hkDataClass_MemberInfo& mi = minfos[memberIndex];
			writeString(mi.m_name);

			const char* className;
			int tupleCount;
			hkLegacyType::Type type = hkTypeManager::getLegacyType(mi.m_type, &className, tupleCount);
			writeInt(type);
			if (type & hkLegacyType::TYPE_TUPLE)
			{
				writeInt(tupleCount);
			}

			int bt = type & hkLegacyType::TYPE_MASK_BASIC_TYPES;
			if (bt == hkLegacyType::TYPE_STRUCT || bt == hkLegacyType::TYPE_OBJECT)
			{
				if (className)
				{
					hkDataClassImpl* clsImpl = klass.getWorld()->findClass(className);
					hkDataClass cls(clsImpl);
					writeString(cls.getName());
				}
				else
				{
					hkOArchive_write8u(this, 3);
				}
			}
		}

		for (int memberIndex = 0; memberIndex < numMembers; memberIndex++)
		{
			hkTypeManager::Type* term = minfos[memberIndex].m_type->findTerminal();
			if (term->isClass())
			{
				hkDataClassImpl* clsImpl = klass.getWorld()->findClass(hkTypeManager_Type_getTypeName(term));
				hkDataClass cls(clsImpl);
				writeClass(cls);
			}
		}
	}
	return clsId;
}
}   // namespace ns_Writer_writeClass
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1417eca80  Havok/common/serialize/tagfile/binary/hkBinaryTagfileWriter.cpp:947
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_Writer_writeObjectReference {
// `anonymous namespace'::Writer::writeObjectReference  // src: PC_PDB_2019 0x1417eca80
// Written after the Havok 2014.1.0 SDK: hkDataObject and hkDataObjectImpl are in Common/Serialize/Data/ (hkDataObject.h,
// .inl, hkDataObjectImpl.h); the writer class lives in hkBinaryTagfileWriter.cpp, which is not shipped, so the body
// follows the SDK's own compiled hkSerialize.lib (statement order and variable names of its debug build).
// Writes a reference to an object as the index it was remembered under: the object is first replaced by its cached
// stand-in when the listener cache knows it, then looked up in the handle map, and the remembered tag of that entry is
// written as an integer.

#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION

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

// src: Havok 2014.1.0 SDK, Common/Serialize/Data/hkDataObjectImpl.h (getHandle, its first virtual function)
class hkDataObjectImpl : public hkDataRefCounted
{
	public:

		virtual hkDataObject_Handle getHandle() const = 0;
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
		hkDataObjectImpl* getImplementation() { return m_impl; }
		hkBool32 isNull() const { return m_impl == 0; }

	private:

		hkDataObjectImpl* m_impl;
};

namespace
{
	// src: Havok 2014.1.0 SDK, Common/Serialize/Tagfile/Binary/hkBinaryTagfileWriter.cpp (not shipped; the local names of the
	// function are from the compiled debug library, the member names are ours)
	struct Writer
	{
		struct HandleOps
		{
		};

		// src: Havok 2014.1.0 SDK, hkBinaryTagfileWriter.cpp (not shipped; the member name is ours)
		struct ObjectDetails
		{
			char unknown0[0x14];
			hkInt32 m_objectRememberTag;
		};

		void writeInt(hkInt64 value);
		void writeObjectReference(const hkDataObject& obj);

		struct ListenerCache
		{
			hkDataObject getCachedDataObject(const hkDataObject& object)
			{
				if (m_listener && !object.isNull())
				{
					hkDataObject_Handle h = object.getHandle();
					int index = m_handleToIndex.getWithDefault(h, -1);
					if (index != -1)
					{
						return hkDataObject(m_objects[index]->getImplementation());
					}
				}
				return hkDataObject(object);
			}

			void* m_listener;
			hkMapBase<hkDataObject_Handle, int, HandleOps> m_handleToIndex;
			hkArrayBase<hkDataObject*> m_objects;
		};

		char unknown0[0x58];
		hkMapBase<hkDataObject_Handle, int, HandleOps> m_objectToDetail;
		char unknown68[0x10];
		hkArrayBase<ObjectDetails> m_details;
		ListenerCache m_listenerCache;
	};
}

void Writer::writeObjectReference(const hkDataObject& obj)
{
	hkDataObject objToSave = m_listenerCache.getCachedDataObject(obj);
	int detailIndex = m_objectToDetail.getWithDefault(objToSave.getHandle(), -1);
	hkInt32 objectRememberTag = m_details[detailIndex].m_objectRememberTag;
	writeInt(objectRememberTag);
}
}   // namespace ns_Writer_writeObjectReference
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
