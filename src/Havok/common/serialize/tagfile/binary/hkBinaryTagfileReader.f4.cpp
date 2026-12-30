// Functions of Havok/common/serialize/tagfile/binary/hkBinaryTagfileReader in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "shared/hkDataObject.h"
#include "shared/hkDataObject_Handle.h"
#include "types/hkDataArray_Value.h"
#include "types/hkDataClassImpl.h"
#include "types/hkStreamReader.h"
#include "types/hkDataArrayImpl.h"
#include "types/hkDataArray.h"
#include "types/hkDataObjectImpl.h"
#include "types/hkDataWorld.h"
#include "types/hkStridedBasicArray.h"
#include "types/hkDataRefCounted.h"
#include "types/hkDataClass_MemberInfo.h"

// @f4 0x1417e32b0  Havok/common/serialize/tagfile/binary/hkBinaryTagfileReader.cpp:639
namespace ns_Reader_readObjectIntoValue_hkDataObject_Value {
// Twin of 0x1417e3080 (Reader::readObjectIntoValue<hkDataArray::Value>, same unit): this address has no PDB name;
// it is the hkDataObject::Value instantiation of the same template (the value is an object member handle and the
// pending reference goes to the second array).
class hkDataObjectImpl {
public:
    virtual ~hkDataObjectImpl();
    // vtable slots 1-22: not used here, names unknown (no Havok 2014 serialize headers)
    virtual void getHandle(); virtual void getClass(); virtual void accessByName(); virtual void hasMember();
    virtual void getMemberIterator(); virtual void isValid(); virtual void getNextMember(); virtual void getMemberName();
    virtual void getMemberValue(); virtual void asArray(); virtual void asString(); virtual void asInt();
    virtual void asObject(); virtual void asVec(); virtual void asReal(); virtual void reserved16();
    virtual void reserved17(); virtual void reserved18(); virtual void reserved19(); virtual void reserved20();
    virtual void reserved21(); virtual void reserved22();
    // slot 23 (+0xb8): store an object into the member named by the handle
    virtual void assign(const void* handle, hkDataObjectImpl* value);
    unsigned short m_externalCount, m_memSize;
    int m_count;
    void removeExternalReference() {
        --m_externalCount;
        if (!--m_count) delete this;
    }
};
class hkDataObject {
public:
    hkDataObjectImpl* m_impl;
    ~hkDataObject() { if (m_impl) m_impl->removeExternalReference(); }
};
class hkDataObject_Value {
public:
    hkDataObjectImpl* m_impl;
    const void* m_handle;
    void operator=(const hkDataObject& obj) const { m_impl->assign(m_handle, obj.m_impl); }
};
class hkIArchive {
public:
    void readArrayGeneric(void*, int, int);
    unsigned char read8() {
        unsigned char byte;
        readArrayGeneric(&byte, 1, 1);
        return byte;
    }
    void* m_stream;
    char archiveState[0x10];
};
namespace {
struct PendingReferences {
    hkArray<hkDataArray_Value> m_arrayValues;
    hkArray<hkDataObject_Value> m_objectValues;
    void add(hkDataObject_Value value) { m_objectValues.pushBack(value); }
    static void* operator new(size_t size) {
        return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(size));
    }
};
class Reader {
public:
    int m_version;
    hkIArchive m_archive;
    char stringAndClassTables[0x60 - 0x20];
    hkArray<hkDataObject> m_rememberedObjects;
    hkPointerMap<int,PendingReferences*> m_pending;
    hkDataObject readObjectTopLevel(int, const hkDataClassImpl*);
    // __forceinline: the game inlines this packed-int reader into each readObjectIntoValue (as in the matched twin 0x1417e3080)
    __forceinline int readInt() {
        unsigned byte = m_archive.read8();
        int negative = byte & 1;
        unsigned magnitude = (byte & ~128u) >> 1;
        int shift = 6;
        while (byte & 128) {
            byte = m_archive.read8();
            magnitude |= (byte & ~128u) << shift;
            shift += 7;
        }
        return negative ? -static_cast<int>(magnitude) : static_cast<int>(magnitude);
    }
    template<class Value> void readObjectIntoValue(Value value);
};
// src: inferred (no PDB name at 0x1417e32b0), twin of PC_PDB_2019 0x1417e3080
template<> void Reader::readObjectIntoValue<hkDataObject_Value>(hkDataObject_Value value) {
    if (m_version >= 2) {
        int id = readInt();
        if (id < m_rememberedObjects.getSize()) {
            value = m_rememberedObjects[id];
        } else {
            hkPointerMap<int, PendingReferences*>::Iterator where = m_pending.findOrInsertKey(id, 0);
            PendingReferences* pending = m_pending.getValue(where);
            if (!pending) {
                pending = new PendingReferences;
                m_pending.setValue(where, pending);
            }
            pending->add(value);
        }
    } else {
        hkDataObject obj = readObjectTopLevel(0, 0);
        value = obj;
    }
}
}
}   // namespace ns_Reader_readObjectIntoValue_hkDataObject_Value

// @f4 0x1417e3720  Havok/common/base/container/localarray/hklocalarray.h:35
namespace ns_hkLocalArray_hkDataObject_MemberHandle_ctor {
// Havok array with an initial buffer taken from the thread's stack allocator: construction takes room for
// the requested capacity from the stack allocator (none for a capacity of zero).

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

// The container heap allocator's shared instance.
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;



// The thread-local memory router index.
extern unsigned long hkMemoryRouter_s_memoryRouter;


// Takes room for n elements from the thread's stack allocator.
template <class T>
inline T* hkAllocateStack(int n)
{
    hkLifoAllocator& stack = hkMemoryRouter::getInstance().stack();
    return static_cast<T*>(stack.fastBlockAlloc((sizeof(T) * n + 127) & ~127));
}

// Returns a buffer of n elements to the thread's stack allocator.
template <class T>
inline void hkDeallocateStack(T* p, int n)
{
    hkMemoryRouter::getInstance().stack().fastBlockFree(p, (sizeof(T) * n + 127) & ~127);
}


template <class T>
class hkLocalArray : public hkArray<T, hkContainerHeapAllocator>
{
public:
    hkLocalArray(int capacity);
    ~hkLocalArray();

    T* m_localMemory;
    int m_initialCapacity;
};

struct _hkDataObject_MemberHandle;

// src: PC_PDB_2019 0x1417e3720
template <>
hkLocalArray<const _hkDataObject_MemberHandle*>::hkLocalArray(int capacity) : m_initialCapacity(capacity)
{
    m_data = capacity ? hkAllocateStack<const _hkDataObject_MemberHandle*>(capacity) : 0;
    m_capacityAndFlags = capacity | DONT_DEALLOCATE_FLAG;
    m_localMemory = m_data;
}
}   // namespace ns_hkLocalArray_hkDataObject_MemberHandle_ctor

// @f4 0x1417e3880  Havok/common/serialize/tagfile/binary/hkBinaryTagfileReader.cpp:56
namespace ns_IntReader_ctor {
// src: PC_PDB_2019 0x1417e3880

class hkIArchive;

namespace
{
struct IntReader
{
    IntReader(hkIArchive* archive, int size);

    int m_size;
    hkIArchive* m_archive;
    const hkUint8* m_cur;
    const hkUint8* m_end;
    hkArray<hkUint8, hkContainerTempAllocator> m_buf;
};
}

IntReader::IntReader(hkIArchive* archive, int size)
    : m_size(size)
    , m_archive(archive)
{
    m_buf.setSize(size);
    m_buf.clear();
    m_cur = m_buf.begin();
    m_end = m_buf.end();

}
}   // namespace ns_IntReader_ctor

// @f4 0x1417e3910  Havok/common/serialize/tagfile/binary/hkBinaryTagfileReader.cpp:133
namespace ns_Reader_ctor_hkBinaryTagfileReader {
extern "C" const char str_empty[];


class hkIArchive {
public:
    char pad[0x20];
    hkIArchive(hkStreamReader* sr, hkBool byteSwap);
};

struct Obj {
    int m_0;
    int m_pad4;
    hkIArchive m_archive;
    void* m_28;
    void* m_30;
    hkArray<void*> m_38;
    hkArray<const char*> m_48;
    int m_58;
    int m_pad5c;
    hkArray<void*> m_60;
    hkPointerMap<const void*, int> m_70;

    Obj(hkStreamReader* sr, void* p);
};

Obj::Obj(hkStreamReader* sr, void* cont)
    : m_0(-1)
    , m_archive(sr, false)
    , m_28(cont)
    , m_30(0)
    , m_58(0)
{
    m_38.pushBack(0);
    m_48.pushBack(str_empty);
    m_48.pushBack(0);
    m_58 = 2;
}
}   // namespace ns_Reader_ctor_hkBinaryTagfileReader

// @f4 0x1417e3d80  Havok/common/base/container/localarray/hklocalarray.h:54
namespace ns_hkLocalArray_hkDataObject_MemberHandle_dtor {
// Havok array with an initial buffer taken from the thread's stack allocator: on destruction the local
// buffer goes back to the stack allocator, then the heap buffer (if the array grew) is freed.

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

// The container heap allocator's shared instance.
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;



// The thread-local memory router index.
extern unsigned long hkMemoryRouter_s_memoryRouter;


// Returns a buffer of n elements to the thread's stack allocator.
template <class T>
inline void hkDeallocateStack(T* p, int n)
{
    hkMemoryRouter::getInstance().stack().fastBlockFree(p, (sizeof(T) * n + 127) & ~127);
}


template <class T>
class hkLocalArray : public hkArray<T, hkContainerHeapAllocator>
{
public:
    ~hkLocalArray();

    T* m_localMemory;
    int m_initialCapacity;
};

struct _hkDataObject_MemberHandle;

// src: PC_PDB_2019 0x1417e3d80
template <>
hkLocalArray<const _hkDataObject_MemberHandle*>::~hkLocalArray()
{
    if (m_localMemory == m_data)
        m_size = 0;
    hkDeallocateStack(m_localMemory, m_initialCapacity);
}
}   // namespace ns_hkLocalArray_hkDataObject_MemberHandle_dtor

// @f4 0x1417e4020  Havok/common/serialize/tagfile/binary/hkBinaryTagfileReader.cpp:144
namespace ns_Reader_dtor_hkBinaryTagfileReader {
// src: PC_PDB_2019 0x1417e4020


// Reads primitive values from a stream.
class hkIArchive : public hkReferencedObject
{
public:
    virtual ~hkIArchive();

    hkStreamReader* m_streamReader;
};

namespace
{
    class Reader
    {
    public:
        ~Reader();

        void* m_layout;
        hkIArchive m_archive;
        void* m_stringStart;
        int m_stringCount;
        int m_version;
        void* m_reserved30;
        hkArray<char*> m_strings;
        hkArray<char*> m_allocations;
        int m_numPreallocated;
        hkArray<void*> m_classes;
        hkMap<hkUint64, hkUint64> m_remap;
    };

    Reader::~Reader()
    {
        for (int i = m_numPreallocated; i < m_allocations.getSize(); ++i)
        {
            hkDeallocate(m_allocations[i]);
        }
    }
}
}   // namespace ns_Reader_dtor_hkBinaryTagfileReader

// @f4 0x1417e4740  Havok/common/serialize/tagfile/binary/hkBinaryTagfileReader.cpp:323
namespace ns_Reader_readArrayInts {
class hkIArchive
{
public:
    virtual ~hkIArchive();
};


namespace {

class IntReader
{
public:
    IntReader(hkIArchive* pArchive, int iSize)
        : m_iSize(iSize), m_pArchive(pArchive)
    {
        m_aBuffer.reserveExactly(iSize);
        m_aBuffer.clear();
        m_pCur = m_aBuffer.begin();
        m_pEnd = m_aBuffer.begin();
    }

    int m_iSize;
    hkIArchive* m_pArchive;
    hkUint8* m_pCur;
    hkUint8* m_pEnd;
    hkArray<hkUint8, hkContainerTempAllocator> m_aBuffer;
};

}

// `anonymous namespace'::IntReader::readArray, src: PC_PDB_2019 0x1417e5ca0
void IntReader_readArray(IntReader* pReader, hkDataArray& arr);

namespace {

class Reader
{
public:
    void _readArrayInts(hkDataArray& arr, int size);

    void* m_pUnknown00;   // meaning unknown
    hkIArchive m_archive;
};

// src: PC_PDB_2019 0x1417e4740
void Reader::_readArrayInts(hkDataArray& arr, int size)
{
    if (size > 0)
    {
        IntReader reader(&m_archive, size);
        IntReader_readArray(&reader, arr);
    }
}

}
}   // namespace ns_Reader_readArrayInts

// @f4 0x1417e47f0  Havok/common/serialize/tagfile/binary/hkBinaryTagfileReader.cpp:333
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_Reader_readArrayItems {
// src: Havok 2013.2 Common/Serialize/Tagfile/Binary/hkBinaryTagfileReader.cpp:317 + Havok 2014.1.0 Common/Serialize/Data/hkDataObject.h, hkDataObject.inl, hkDataObjectImpl.h, hkDataObjectDeclarations.h, TypeManager/hkTypeManager.h, Base/Container/LocalArray/hkLocalArray.h, Base/System/Io/IArchive/hkIArchive.inl + PC_PDB_2019 0x1417e47f0
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif

class hkDataClassImpl;
class hkOstreamLogger;

// src: Havok 2013.2 Common/Base/System/Io/IArchive/hkIArchive.h + Havok 2014.1.0 hkIArchive.inl
class hkIArchive : public hkReferencedObject
{
public:
	virtual ~hkIArchive();

	__forceinline hkUchar read8u()
	{
		hkUchar t;
		readArrayGeneric(&t, sizeof(hkUchar), 1);
		return t;
	}

	__forceinline void readArray8u(hkUint8* buf, int nelem)
	{
		readArrayGeneric(buf, sizeof(hkUint8), nelem);
	}

	__forceinline void readArrayFloat32(hkFloat32* buf, int nelem)
	{
		readArrayGeneric(buf, sizeof(hkFloat32), nelem);
	}

	void readArrayGeneric(void* buf, int sizeelem, int nelem);

protected:
	hkRefPtr<hkStreamReader> m_streamReader;   // 0x10
	hkBool m_byteSwap;                         // 0x18
};

// src: Havok 2014.1.0 Common/Base/Container/LocalArray/hkLocalArray.h
template <typename T>
class hkLocalArray : public hkArray<T>
{
public:
	__forceinline hkLocalArray(int capacity)
		: m_initialCapacity(capacity)
	{
		this->m_data = (capacity ? hkAllocateStack<T>(capacity) : 0);
		this->m_capacityAndFlags = capacity | hkArray<T>::DONT_DEALLOCATE_FLAG;
		m_localMemory = this->m_data;
	}

	__forceinline hkBool wasReallocated() const
	{
		return m_localMemory != this->m_data;
	}

	__forceinline ~hkLocalArray()
	{
		if (wasReallocated() != true)
		{
			hkArray<T>::clear();
		}
		hkDeallocateStack<T>(m_localMemory, m_initialCapacity);
	}

	T* m_localMemory;
	int m_initialCapacity;
};

// src: Havok 2014.1.0 Common/Serialize/TypeManager/hkTypeManager.h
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
		__forceinline hkBool isTuple() const { return m_subType == SUB_TYPE_TUPLE; }
		__forceinline hkBool isReal() const { return m_subType == SUB_TYPE_REAL; }
		__forceinline hkBool isVec() const
		{
			return (isTuple() &&
					m_parent->isReal() &&
					(m_size == 4 ||
					 m_size == 8 ||
					 m_size == 12 ||
					 m_size == 16));
		}
		__forceinline int getTupleSize() const;
		__forceinline SubType getSubType() const { return m_subType; }

		SubType m_subType;   // 0x0
		Type* m_parent;      // 0x8
		int m_size;          // 0x10 (tuple size in hkTypeManager::Type::m_extra)
	};
};

extern "C" int __cdecl hkTypeManager_Type_getTupleSize(const hkTypeManager::Type*); // src: PC_PDB_1.10.155 0x141935b60 (hkTypeManager::Type::getTupleSize, out of line)
__forceinline int hkTypeManager::Type::getTupleSize() const { return hkTypeManager_Type_getTupleSize(this); }


// src: Havok 2014.1.0 Common/Serialize/Data/hkDataObjectDeclarations.h
typedef hkTypeManager::Type* hkDataObject_Type;

struct hkDataClass_MemberInfo
{
	hkDataClass_MemberInfo() : m_name(0), m_owner(0), m_type(0), m_valuePtr(0) {}
	const char* m_name;
	const hkDataClassImpl* m_owner;
	hkTypeManager::Type* m_type;
	const void* m_valuePtr;
};

// src: Havok 2014.1.0 Common/Serialize/Data/hkDataObjectImpl.h
class hkDataRefCounted
{
public:
	virtual ~hkDataRefCounted();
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
	mutable hkUint32 m_memSizeAndExternalCount;   // 0x8
	mutable hkInt32 m_count;                      // 0xc
};

class hkDataArrayImpl : public hkDataRefCounted
{
public:
	typedef hkDataObject_Type Type;

	virtual Type getType() const = 0;
	virtual void clear() = 0;
	virtual void reserve(int n) = 0;
	virtual void setSize(int size) = 0;
	virtual int getSize() const = 0;
	virtual const hkDataClassImpl* getClass() const = 0;
	virtual hkDataWorld* getWorld() const = 0;
	virtual hkResult asStridedBasicArray(hkStridedBasicArray& arrOut) = 0;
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
	virtual hkHalf asHalf(int index) const;
	virtual void setHalf(int index, hkHalf val);
	virtual void setAll(const hkBool*, int n);
	virtual void setAll(const char*, int n);
	virtual void setAll(const hkInt8*, int n);
	virtual void setAll(const hkUint8*, int n);
	virtual void setAll(const hkInt16*, int n);
	virtual void setAll(const hkUint16*, int n);
	virtual void setAll(const hkInt32*, int n);
	virtual void setAll(const hkUint32*, int n);
	virtual void setAll(const hkInt64*, int n);
	virtual void setAll(const hkUint64*, int n);
	virtual void setAll(const hkReal*, int n);
	virtual void setAll(const hkHalf*, int n);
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

// src: Havok 2014.1.0 Common/Serialize/Data/hkDataObject.h + hkDataObject.inl
class hkDataClass
{
public:
	typedef hkDataClass_MemberInfo MemberInfo;

	__forceinline hkDataClass(hkDataClassImpl* impl) : m_impl(impl) {}
	__forceinline ~hkDataClass() {}

	__forceinline int getNumMembers() const { return m_impl->getNumMembers(); }
	__forceinline void getAllMemberInfo(hkArrayBase<MemberInfo>& members) const { m_impl->getAllMemberInfo(members); }

private:
	hkDataClassImpl* m_impl;
};

class hkDataArray;

class hkDataArray_Value
{
public:
	typedef hkDataObject_Type Type;

	__forceinline hkDataArray asArray() const;
	__forceinline void setVec(const hkReal* ra, int nreal)
	{
		m_impl->setVec(m_index, ra);
	}
	__forceinline void operator=(hkInt64 i)
	{
		m_impl->setInt64(m_index, i);
	}
	__forceinline void operator=(const char* s)
	{
		m_impl->setString(m_index, s);
	}

private:
	friend class hkDataArray;
	hkDataArray_Value(hkDataArrayImpl* impl, int idx) : m_impl(impl), m_index(idx) {}
	hkDataArrayImpl* m_impl;
	int m_index;
};

class hkDataArray
{
public:
	typedef hkDataObject_Type Type;
	typedef hkDataArray_Value Value;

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

	__forceinline Value operator[](int i)
	{
		return Value(m_impl, i);
	}
	__forceinline void setSize(int n)
	{
		m_impl->setSize(n);
	}
	__forceinline Type getType() const
	{
		return m_impl->getType();
	}
	__forceinline hkDataClass getClass() const
	{
		return const_cast<hkDataClassImpl*>(m_impl->getClass());
	}
	__forceinline void setAll(const hkUint8* t, int n)
	{
		m_impl->setAll(t, n);
	}
	__forceinline void setAll(const hkReal* t, int n)
	{
		m_impl->setAll(t, n);
	}
	__forceinline hkDataArray swizzleObjectMember(const char* name) const
	{
		return hkDataArray(m_impl->swizzleObjectMember(name));
	}
	__forceinline hkResult asStridedBasicArray(hkStridedBasicArray& arrOut) const
	{
		return m_impl->asStridedBasicArray(arrOut);
	}

private:
	hkDataArrayImpl* m_impl;
};

__forceinline hkDataArray hkDataArray_Value::asArray() const
{
	return hkDataArray(m_impl->asArray(m_index));
}

namespace
{
	// src: Havok 2013.2 Common/Serialize/Tagfile/Binary/hkBinaryTagfileReader.cpp:120
	struct Reader
	{
		typedef hkDataObjectImpl ObjectImpl;
		typedef hkDataClassImpl ClassImpl;
		typedef hkArray<ClassImpl*> ReadClasses;

		__forceinline hkUint64 readInt64()
		{
			hkUint64 b = m_ia.read8u();
			hkUint64 u = (b & ~0x80) >> 1;
			hkBool32 neg = unsigned(b) & 1;
			unsigned shift = 6;
			while (b & 0x80)
			{
				b = m_ia.read8u();
				u |= (b & ~0x80) << shift;
				shift += 7;
			}
			return neg ? -hkInt64(u) : hkInt64(u);
		}

		template<typename T>
		__forceinline T readInt()
		{
			hkUint32 b = m_ia.read8u();
			hkUint32 u = (b & ~0x80) >> 1;
			hkBool32 neg = unsigned(b) & 1;
			unsigned shift = 6;
			while (b & 0x80)
			{
				b = m_ia.read8u();
				u |= (b & ~0x80) << shift;
				shift += 7;
			}
			hkInt32 s = neg ? -hkInt32(u) : hkInt32(u);
			return T(s);
		}

		const char* readString();
		void readBitfield(int numMembers, hkLocalArray<hkUint8>& bout);
		void _readArrayInts(hkDataArray& arr, int size);
		void _readArrayItems(hkDataArray& arr, int nelem);
		template<typename Value>
		void readObjectIntoValue(Value value);

		int m_tagfileVersion;                           // 0x00
		hkIArchive m_ia;                                // 0x08
		hkDataWorld* m_world;                           // 0x28
		hkOstreamLogger* m_log;                         // 0x30
		ReadClasses m_classes;                          // 0x38
		hkArray<char*> m_prevStrings;                   // 0x48
		int m_numPrevStringsStatic;                     // 0x58
		hkArray<hkDataObjectImpl*> m_rememberedObjects; // 0x60
	};

	// src: Havok 2013.2 Common/Serialize/Tagfile/Binary/hkBinaryTagfileReader.cpp:317 + PC_PDB_2019 0x1417e47f0
	void Reader::_readArrayItems(hkDataArray& arr, int nelem)
	{
		hkDataObject_Type type = arr.getType();
		switch (type->getSubType())
		{
			case hkTypeManager::SUB_TYPE_BYTE:
			{
				hkArray<hkUint8>::Temp buf(nelem); buf.reserve(nelem);
				m_ia.readArray8u(buf.begin(), nelem);
				arr.setAll(buf.begin(), nelem);
				break;
			}
			case hkTypeManager::SUB_TYPE_INT:
			{
				int sizeHint = int(sizeof(hkInt32));
				if (m_tagfileVersion >= 3)
				{
					sizeHint = readInt<int>();
				}

				if (sizeHint == int(sizeof(hkInt32)))
				{
					_readArrayInts(arr, nelem);
				}
				else
				{
					for (int i = 0; i < nelem; ++i)
					{
						hkInt64 val = readInt64();
						arr[i] = val;
					}
				}
				break;
			}
			case hkTypeManager::SUB_TYPE_REAL:
			{
				hkArray<hkReal>::Temp tmp(nelem); tmp.setSize(nelem);
				m_ia.readArrayFloat32(tmp.begin(), tmp.getSize());
				arr.setAll(tmp.begin(), tmp.getSize());
				break;
			}
			case hkTypeManager::SUB_TYPE_TUPLE:
			{
				if (type->isVec())
				{
					hkStridedBasicArray stridedArray;
					hkBool canfastRead = (arr.asStridedBasicArray(stridedArray) == HK_SUCCESS);

					if (canfastRead)
					{
						const int numReal = type->getTupleSize();

						int numReadReal = numReal;
						if (numReal == 4)
						{
							numReadReal = readInt<int>();
						}

						hkArray<hkReal>::Temp buffer;
						buffer.setSize(nelem * numReal);
						m_ia.readArrayFloat32(buffer.begin(), nelem * numReadReal);

						if (numReal != numReadReal)
						{
							const hkReal* src = buffer.begin() + (numReadReal * (nelem - 1));
							hkReal* dst = buffer.begin() + (numReal * (nelem - 1));
							for (int i = 0; i < nelem; i++)
							{
								dst[3] = 0.0f;
								dst[2] = src[2];
								dst[1] = src[1];
								dst[0] = src[0];

								src -= 3;
								dst -= 4;
							}
						}
						arr.setAll(buffer.begin(), nelem);
					}
					else
					{
						const int numReal = type->getTupleSize();
						hkReal r[16];

						int numReadReal = numReal;
						if (numReal == 4)
						{
							r[3] = 0.0f;
							numReadReal = readInt<int>();
						}

						for (int item = 0; item < nelem; ++item)
						{
							m_ia.readArrayFloat32(r, numReadReal);
							arr[item].setVec(r, numReal);
						}
					}
					break;
				}
				break;
			}
			case hkTypeManager::SUB_TYPE_POINTER:
			{
				for (int i = 0; i < nelem; ++i)
				{
					readObjectIntoValue(arr[i]);
				}
				break;
			}
			case hkTypeManager::SUB_TYPE_CSTRING:
			{
				for (int i = 0; i < nelem; ++i)
				{
					const char* s = readString();
					arr[i] = s;
				}
				break;
			}
			case hkTypeManager::SUB_TYPE_CLASS:
			{
				arr.setSize(nelem);
				hkDataClass sclass = arr.getClass();
				int numMembers = sclass.getNumMembers();
				hkLocalArray<hkUint8> membersPresent(128);
				readBitfield(numMembers, membersPresent);
				hkLocalArray<hkDataClass::MemberInfo> minfos(numMembers); minfos.setSizeUnchecked(numMembers);
				sclass.getAllMemberInfo(minfos);

				for (int memberIndex = 0; memberIndex < numMembers; ++memberIndex)
				{
					const hkDataClass::MemberInfo& mi = minfos[memberIndex];
					if (membersPresent[memberIndex])
					{
						hkDataArray d = arr.swizzleObjectMember(mi.m_name);
						hkDataObject_Type memType = mi.m_type;

						if (memType->isTuple() && !memType->isVec())
						{
							for (int i = 0; i < nelem; ++i)
							{
								hkDataArray t = d[i].asArray();
								_readArrayItems(t, memType->getTupleSize());
							}
						}
						else
						{
							_readArrayItems(d, nelem);
						}
					}
				}
				break;
			}
			case hkTypeManager::SUB_TYPE_ARRAY:
			{
				arr.setSize(nelem);

				for (int i = 0; i < nelem; i++)
				{
					const int childSize = readInt<int>();

					hkDataArray childArr = arr[i].asArray();
					childArr.setSize(childSize);

					_readArrayItems(childArr, childSize);
				}

				break;
			}
			default:
			{
			}
		}
	}
}
}   // namespace ns_Reader_readArrayItems
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1417e5ca0  Havok/common/serialize/tagfile/binary/hkBinaryTagfileReader.cpp:94
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_IntReader_readArray {
#define HK_DISABLE_MATH_CONSTRUCTORS

// src: Havok 2014.1.0 SDK, hkDataObjectImpl.h / hkDataObject.inl
// src: Havok 2013.2.0 SDK, hkBinaryTagfileReader.cpp

// src: PDB 1.10.155 (class hkIArchive: m_byteSwap at 0x18; the base and the stream reader before it are a gap named by its offset, so the size here is not the PDB's 0x20)
class hkIArchive
{
public:
    uint8_t unknown000[0x18];
    uint8_t m_byteSwap;

    void readArrayGeneric(void* data, int elementSize, int count);

    __forceinline void readArray8u(unsigned char* buf, int nelem)
    {
        readArrayGeneric(buf, 1, nelem);
    }
};



// src: PDB 1.10.155 (class hkDataArray: m_impl at 0x00, the size 0x8)
class hkDataArray
{
public:
    hkDataArrayImpl* m_impl;

    __forceinline void setAll(const int* t, int n)
    {
        m_impl->setAll(t, n);
    }
};

namespace
{

struct IntReader
{
    IntReader(hkIArchive* archive, int size) :
        m_remaining(size),
        m_archive(archive)
    {
        m_buffer.setSize(size);
        m_buffer.setSizeUnchecked(0);
        m_cur = m_buffer.begin();
        m_end = m_buffer.end();
    }

    unsigned char _fillBuffer()
    {
        m_buffer.setSizeUnchecked(m_remaining);
        m_archive->readArray8u(m_buffer.begin(), m_remaining);

        m_cur = m_buffer.begin();
        m_end = m_buffer.end();
        return *m_cur++;
    }

    __forceinline unsigned char readUint8()
    {
        return (m_cur < m_end) ? *m_cur++ : _fillBuffer();
    }

    __forceinline int readInt()
    {
        unsigned int b = readUint8();
        unsigned int u = (b & ~0x80) >> 1;
        unsigned int neg = b & 1;
        unsigned shift = 6;
        while (b & 0x80)
        {
            b = readUint8();
            u |= (b & ~0x80) << shift;
            shift += 7;
        }
        m_remaining--;
        return neg ? -int(u) : int(u);
    }

    // src: PC_PDB_2019 0x1417e5ca0
    void readArray(hkDataArray& arr);

    int m_remaining;
    int unknown004;
    hkIArchive* m_archive;
    const unsigned char* m_cur;
    const unsigned char* m_end;
    hkArray<unsigned char, hkContainerTempAllocator> m_buffer;
};

void IntReader::readArray(hkDataArray& arr)
{
    hkArray<int>::Temp intArray;
    const int size = m_remaining;

    intArray.setSize(size);
    for (int i = 0; i < size; i++)
    {
        intArray[i] = readInt();
    }
    arr.setAll(intArray.begin(), size);
}

}
}   // namespace ns_IntReader_readArray
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1417e6520  Havok/common/serialize/tagfile/binary/hkBinaryTagfileReader.cpp:749
namespace ns_Reader_readClass {
struct hkLegacyType {
    // Relevant numeric codes are inferred from the serialized member dispatch.
    enum Type { TYPE_CLASS = 8, TYPE_STRUCT = 9, TYPE_TUPLE = 32 };
};
class hkTypeManager {
  public:
    struct Type;
    Type *getType(hkLegacyType::Type type, const char *className, int tupleSize);
};
class hkDataWorld;
struct _hkDataObject_MemberHandle;

// src: PC_PDB_2019 hkDataClass::Cinfo
class hkDataClass {
  public:
    struct Cinfo {
        struct Member {
            const char *name;
            hkTypeManager::Type *type;
            const void *valuePtr;
        };
        const char *name;
        int version;
        const char *parent;
        hkArray<Member> members;
    };
};
// src: PC_PDB_2019 hkDataWorld
// The virtual prefix is corroborated by the dictionary world's table.
class hkDataWorld : public hkReferencedObject {
  public:
    enum DataWorldType { WORLD_NATIVE = 0, WORLD_DICTIONARY = 1 };
    virtual hkDataClassImpl *newClass(const hkDataClass::Cinfo &cinfo) = 0;
    virtual hkDataObjectImpl *newObject(const hkDataClass &klass,
                                        bool createdDuringPatching) const = 0;
    virtual hkDataArrayImpl *newArray(hkDataObject &owner, const _hkDataObject_MemberHandle *handle,
                                      const hkDataClass_MemberInfo &info) const = 0;
    virtual hkEnum<DataWorldType, int> getType() const = 0;
    virtual hkDataObject getContents() const = 0;
    virtual void
    findAllClasses(hkArray<hkDataClassImpl *, hkContainerTempAllocator> &classes) const = 0;
    virtual hkDataClassImpl *findClass(const char *name) const = 0;
    virtual hkDataObject findObject(const hkDataObject_Handle &handle) const = 0;
    virtual hkTypeManager &getTypeManager() = 0;
};
// src: PC_PDB_2019 hkIArchive
class hkIArchive : public hkReferencedObject {
    hkRefPtr<hkStreamReader> m_streamReader;
    hkBool m_byteSwap;

  public:
    void readArrayGeneric(void *buffer, int elementSize, int count);
    char read8() {
        char value;
        readArrayGeneric(&value, 1, 1);
        return value;
    }
};

// The original Reader has translation-unit-local linkage. Its string reader's address is stable.
extern "C" const char *Reader_readString(void *reader);
namespace {
// src: PC_PDB_2019 0x1417e6520
class Reader {
    // Field names are inferred where the anonymous class has no recorded layout.
    void *m_readerState;
    hkIArchive m_archive;
    hkDataWorld *m_world;
    void *m_unmodeledState;
    hkArray<hkDataClassImpl *> m_classes;

  public:
    hkResult readClass();
};

// src: PC_PDB_2019 0x1417e6520
hkResult Reader::readClass() {
    hkDataClass::Cinfo cinfo;
    cinfo.name = Reader_readString(this);
    {
        unsigned char firstByte;
        unsigned char nextByte;
        m_archive.readArrayGeneric(&firstByte, 1, 1);
        unsigned char byte = firstByte;
        int negative = byte & 1;
        unsigned int value = (byte & ~0x80U) >> 1;
        int shift = 6;
        while (byte & 0x80U) {
            m_archive.readArrayGeneric(&nextByte, 1, 1);
            byte = nextByte;
            value |= (byte & ~0x80U) << shift;
            shift += 7;
        }
        cinfo.version =
            static_cast<int>(negative ? -static_cast<int>(value) : static_cast<int>(value));
    }
    if (m_world->getType() == hkDataWorld::WORLD_NATIVE)
        return HK_FAILURE;

    int parentIndex;
    {
        unsigned char byte = static_cast<unsigned char>(m_archive.read8());
        int negative = byte & 1;
        unsigned int value = (byte & ~0x80U) >> 1;
        int shift = 6;
        while (byte & 0x80U) {
            byte = static_cast<unsigned char>(m_archive.read8());
            value |= (byte & ~0x80U) << shift;
            shift += 7;
        }
        parentIndex =
            static_cast<int>(negative ? -static_cast<int>(value) : static_cast<int>(value));
    }
    cinfo.parent =
        parentIndex >= 0 && m_classes[parentIndex] ? m_classes[parentIndex]->getName() : 0;
    int memberCount;
    {
        unsigned char firstByte;
        unsigned char nextByte;
        m_archive.readArrayGeneric(&firstByte, 1, 1);
        unsigned char byte = firstByte;
        int negative = byte & 1;
        unsigned int value = (byte & ~0x80U) >> 1;
        int shift = 6;
        while (byte & 0x80U) {
            m_archive.readArrayGeneric(&nextByte, 1, 1);
            byte = nextByte;
            value |= (byte & ~0x80U) << shift;
            shift += 7;
        }
        memberCount =
            static_cast<int>(negative ? -static_cast<int>(value) : static_cast<int>(value));
        cinfo.members.setSize(memberCount);
    }
    for (int i = 0; i < cinfo.members.getSize(); ++i) {
        hkDataClass::Cinfo::Member &member = cinfo.members[i];
        member.name = Reader_readString(this);
        hkLegacyType::Type type;
        {
            unsigned char byte = static_cast<unsigned char>(m_archive.read8());
            int negative = byte & 1;
            unsigned int value = (byte & ~0x80U) >> 1;
            int shift = 6;
            while (byte & 0x80U) {
                byte = static_cast<unsigned char>(m_archive.read8());
                value |= (byte & ~0x80U) << shift;
                shift += 7;
            }
            type = static_cast<hkLegacyType::Type>(negative ? -static_cast<int>(value)
                                                            : static_cast<int>(value));
        }
        int tupleSize;
        if (type & hkLegacyType::TYPE_TUPLE) {
            unsigned char byte = static_cast<unsigned char>(m_archive.read8());
            int negative = byte & 1;
            unsigned int value = (byte & ~0x80U) >> 1;
            int shift = 6;
            while (byte & 0x80U) {
                byte = static_cast<unsigned char>(m_archive.read8());
                value |= (byte & ~0x80U) << shift;
                shift += 7;
            }
            if (negative)
                value = static_cast<unsigned int>(-static_cast<int>(value));
            tupleSize = static_cast<int>(value);
        } else
            tupleSize = 0;
        const char *className;
        int baseType = type & 15;
        if (baseType == hkLegacyType::TYPE_CLASS || baseType == hkLegacyType::TYPE_STRUCT) {
            className = Reader_readString(this);
            if (className)
                m_world->findClass(className);
        } else {
            className = 0;
        }
        member.type = m_world->getTypeManager().getType(type, className, tupleSize);
    }
    m_classes.pushBack(m_world->newClass(cinfo));
    return HK_SUCCESS;
}
} // namespace
static_assert(sizeof(hkIArchive) == 32, "archive layout");
static_assert(sizeof(hkDataClass::Cinfo) == 40, "class description layout");
static_assert(sizeof(hkDataClass::Cinfo::Member) == 24, "member layout");
}   // namespace ns_Reader_readClass

// @f4 0x1417e6990  Havok/common/serialize/tagfile/binary/hkBinaryTagfileReader.cpp:154
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_Reader_readHeader_hkBinaryTagfile {
// src: Havok 2013.2 Common/Serialize/Tagfile/Binary/hkBinaryTagfileReader.cpp + Havok 2014.1.0 Common/Serialize/Tagfile/Binary/hkBinaryTagfileCommon.h + PC_PDB_2019 0x1417e6990
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif

int __cdecl hkError_messageWarning(int id, const char* description, const char* file, int line); // src: PC_PDB_2019 0x1416ddfb0 (hkError::messageWarning)


class hkOstreamLogger;

// src: Havok 2013.2 Common/Base/System/Io/IArchive/hkIArchive.h + hkIArchive.inl
class hkIArchive : public hkReferencedObject
{
public:
	virtual ~hkIArchive();

	__forceinline hkUchar read8u()
	{
		hkUchar t;
		readArrayGeneric(&t, sizeof(hkUchar), 1);
		return t;
	}

	__forceinline hkUint16 read16u()
	{
		hkUint16 t;
		readArrayGeneric(&t, sizeof(hkUint16), 1);
		return t;
	}

	__forceinline hkInt32 read32()
	{
		hkInt32 t;
		readArrayGeneric(&t, sizeof(hkInt32), 1);
		return t;
	}

	void readArrayGeneric(void* buf, int sizeelem, int nelem);
	hkBool isOk() const;

protected:
	hkRefPtr<hkStreamReader> m_streamReader;   // 0x10
	hkBool m_byteSwap;                         // 0x18
};

// src: Havok 2014.1.0 Common/Serialize/Tagfile/Binary/hkBinaryTagfileCommon.h
namespace hkBinaryTagfile
{
	enum
	{
		BINARY_MAGIC_0 = 0xCAB00D1E,
		BINARY_MAGIC_1 = 0xD011FACE,
	};

	struct Header
	{
		hkUint32 m_magic1;                     // 0x00
		hkUint32 m_magic2;                     // 0x04
		int m_fileInfo;                        // 0x08
		int m_version;                         // 0x0c
		hkStringPtr m_sdk;                     // 0x10
		hkUint16 m_numPredicates;              // 0x18

		bool supportsPredicates() const { return m_version >= 5; }
		hkUint16 m_maxpredicate;               // 0x1a
		hkArray<hkUint16> m_truePredicates;    // 0x20
	};

	inline hkUint32 __cdecl convertEndianU32(hkUint32 n)
	{
		hkUint8 b[4];
		b[0] = hkUint8(n >> 24);
		b[1] = hkUint8(n >> 16);
		b[2] = hkUint8(n >> 8);
		b[3] = hkUint8(n);
		return *reinterpret_cast<const hkUint32*>(b);
	}

	inline hkBool __cdecl isBinaryMagic(hkUint32 number0, hkUint32 number1)
	{
		return (((number0 == hkBinaryTagfile::BINARY_MAGIC_0) && (number1 == hkBinaryTagfile::BINARY_MAGIC_1))
			|| ((convertEndianU32(number0) == hkUint32(hkBinaryTagfile::BINARY_MAGIC_0)) && (convertEndianU32(number1) == hkUint32(hkBinaryTagfile::BINARY_MAGIC_1))));
	}
}

namespace
{
	struct Reader
	{
		typedef hkDataObjectImpl ObjectImpl;
		typedef hkDataClassImpl ClassImpl;
		typedef hkArray<ClassImpl*> ReadClasses;

		hkResult readHeader(hkBinaryTagfile::Header& out);
		const char* readString();

		template<typename T>
		__forceinline T readInt()
		{
			hkUint32 b = m_ia.read8u();
			hkUint32 u = (b & ~0x80) >> 1;
			hkBool32 neg = unsigned(b) & 1;
			unsigned shift = 6;
			while (b & 0x80)
			{
				b = m_ia.read8u();
				u |= (b & ~0x80) << shift;
				shift += 7;
			}
			hkInt32 s = neg ? -hkInt32(u) : hkInt32(u);
			return T(s);
		}

		int m_tagfileVersion;                          // 0x00
		hkIArchive m_ia;                               // 0x08
		hkDataWorld* m_world;                          // 0x28
		hkOstreamLogger* m_log;                        // 0x30
		ReadClasses m_classes;                         // 0x38
		hkArray<char*> m_prevStrings;                  // 0x48
		int m_numPrevStringsStatic;                    // 0x58
		hkArray<hkDataObjectImpl*> m_rememberedObjects; // 0x60
	};

	// src: Havok 2013.2 Common/Serialize/Tagfile/Binary/hkBinaryTagfileReader.cpp:153 + Havok 2014.1.0 + PC_PDB_2019 0x1417e6990
	hkResult Reader::readHeader(hkBinaryTagfile::Header& out)
	{
		const hkInt32 magic1 = m_ia.read32();
		if (!m_ia.isOk()) { return HK_FAILURE; }
		const hkInt32 magic2 = m_ia.read32();
		if (!m_ia.isOk()) { return HK_FAILURE; }

		if (hkBinaryTagfile::isBinaryMagic(magic1, magic2))
		{
			out.m_magic1 = magic1;
			out.m_magic2 = magic2;
			out.m_fileInfo = readInt<int>();
			if (!m_ia.isOk()) { return HK_FAILURE; }

			out.m_version = readInt<int>();
			if (!m_ia.isOk()) { return HK_FAILURE; }

			switch (out.m_version)
			{
				case 0:
				case 1:
				case 2:
				case 3:
				{
					break;
				}

				case 4:
				case 5:
				{
					m_rememberedObjects.pushBack(0);
					out.m_sdk = readString();
					if (out.m_version == 4)
					{
						break;
					}
					out.m_maxpredicate = m_ia.read16u();
					out.m_numPredicates = m_ia.read16u();
					if (!m_ia.isOk())
					{
						return HK_FAILURE;
					}
					for (int i = 0; i < out.m_numPredicates; ++i)
					{
						out.m_truePredicates.pushBack(m_ia.read16u());
						if (!m_ia.isOk())
						{
							return HK_FAILURE;
						}
					}
					break;
				}

				default:
				{
					{
						char assertBuf[512];
						hkErrStream ostr(assertBuf, sizeof(assertBuf));
						ostr << "Unrecognised tagfile version " << m_tagfileVersion;
						hkError_messageWarning(0x2ab6036f, assertBuf, "Tagfile\\Binary\\hkBinaryTagfileReader.cpp", 208);
					}
					return HK_FAILURE;
				}
			}

			return HK_SUCCESS;
		}

		return HK_FAILURE;
	}
}
}   // namespace ns_Reader_readHeader_hkBinaryTagfile
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1417e6fa0  Havok/common/serialize/tagfile/binary/hkBinaryTagfileReader.cpp:673
namespace ns_Reader_readObjectTopLevel {
template <class T> class hkLocalArray : public hkArray<T> {
  T *m_localMemory;
  int m_initialCapacity;

public:
  explicit __forceinline hkLocalArray(int capacity) : m_initialCapacity(capacity) {
    this->m_data = capacity ? hkAllocateStack<T>(capacity) : 0;
    this->m_capacityAndFlags = capacity | hkArray<T>::DONT_DEALLOCATE_FLAG;
    m_localMemory = this->m_data;
  }
  __forceinline ~hkLocalArray() {
    if (m_localMemory == this->m_data)
      this->clear();
    hkDeallocateStack(m_localMemory, m_initialCapacity);
  }
};

class hkDataClassImpl;
class hkDataRefCounted {
  public:
    virtual ~hkDataRefCounted();
    union {
        mutable hkUint32 m_memSizeAndExternalCount;
        struct {
            mutable hkUint16 m_externalCount, m_memSize;
        };
    };
    mutable int m_count;
    void addReference() const { ++m_count; }
    void removeReference() const {
        if (!--m_count)
            delete this;
    }
    void addExternalReference() const {
        ++m_externalCount;
        addReference();
    }
    void removeExternalReference() const {
        --m_externalCount;
        removeReference();
    }
};
class hkDataClass {
public:
    struct Cinfo;
    const hkDataClassImpl* m_impl;
};
class hkTypeManager {
public:
    struct Type;
};
struct hkDataClass_MemberInfo {
    const char* m_name;
    hkDataClassImpl* m_owner;
    const hkTypeManager::Type* m_type;
    const void* m_valuePtr;

    hkDataClass_MemberInfo() : m_name(0), m_owner(0), m_type(0), m_valuePtr(0) {}
};

class hkDataObjectImpl;
class hkDataArrayImpl;
class hkDataWorld : public hkReferencedObject {
public:
    virtual hkDataClassImpl* newClass(const hkDataClass::Cinfo&);
    virtual hkDataObjectImpl* newObject(const hkDataClass&, bool) const;
};
class hkDataClassImpl : public hkDataRefCounted {
public:
    typedef hkDataClass_MemberInfo MemberInfo;
    virtual hkDataWorld* getWorld() const;
    virtual const char* getName() const;
    virtual int getVersion() const;
    virtual hkDataClassImpl* getParent() const;
    virtual hkBool isSuperClass(const hkDataClassImpl*) const;
    virtual int getNumDeclaredMembers() const;
    virtual void getDeclaredMemberInfo(int, MemberInfo&) const;
    virtual int getDeclaredMemberIndexByName(const char*) const;
    virtual int getNumMembers() const;
    virtual void getMemberInfo(int, MemberInfo&) const;
    virtual int getMemberIndexByName(const char*) const;
    virtual void getAllMemberInfo(hkArrayBase<MemberInfo>&) const;
};
struct _hkDataObject_MemberHandle;
typedef const _hkDataObject_MemberHandle* MemberHandle;

class hkDataObject_Value {
public:
    hkDataObjectImpl* m_impl;
    MemberHandle m_handle;
    hkDataObject_Value(hkDataObjectImpl* impl, MemberHandle handle)
        : m_impl(impl), m_handle(handle) {}
};
class hkDataObjectImpl : public hkDataRefCounted {
public:
  virtual ~hkDataObjectImpl();
  virtual hkDataObject_Handle getHandle() const;
  virtual const hkDataClassImpl *getClass() const = 0;
  virtual hkDataObject_Value accessByName(const char *);
  virtual unsigned hasMember(const char *) const;
  virtual int getMemberIterator() const;
  virtual unsigned isValid(int) const;
  virtual int getNextMember(int) const;
  virtual const char *getMemberName(int) const;
  virtual const hkDataObject_Value getMemberValue(int) const;
  virtual hkDataArrayImpl *asArray(MemberHandle) = 0;
  virtual const char *asString(MemberHandle) = 0;
  virtual hkInt64 asInt(MemberHandle) = 0;
  virtual hkDataObjectImpl *asObject(MemberHandle) = 0;
  virtual const float *asVec(MemberHandle, int) = 0;
  virtual float asReal(MemberHandle) = 0;
  virtual void assign(MemberHandle, const hkDataObject_Value&);
  virtual void assign(MemberHandle, hkDataObjectImpl *);
  virtual void assign(MemberHandle, hkDataArrayImpl *);
  virtual void assign(MemberHandle, const char *);
  virtual void assign(MemberHandle, float);
  virtual void assign(MemberHandle, hkHalf);
  virtual void assign(MemberHandle, const float *, int);
  virtual void assign(MemberHandle, int);
  virtual void assign(MemberHandle, hkInt64);
  virtual void getMemberInfo(MemberHandle, hkDataClass_MemberInfo&);
  virtual hkBool32 isSet(MemberHandle);
  virtual hkBool32 createdDuringPatching() const;
  virtual void destroy();
  virtual void destroyMember(const char*);
  virtual void getAllMemberHandles(hkArrayBase<MemberHandle>&) const;
};
class hkDataObject {
  public:
    hkDataObjectImpl *m_impl;
    hkDataObject(hkDataObjectImpl *impl = 0) : m_impl(impl) {
        if (impl)
            impl->addExternalReference();
    }
    hkDataObject(const hkDataObject &obj) : m_impl(obj.m_impl) {
        if (m_impl)
            m_impl->addExternalReference();
    }
    ~hkDataObject() {
        if (m_impl)
            m_impl->removeExternalReference();
    }
};

class hkStreamReader;
class hkIArchive : public hkReferencedObject {
  hkStreamReader *m_streamReader;
  hkBool m_byteSwap;

public:
  void readArrayGeneric(void *, int, int);
  unsigned char read8() {
    unsigned char byte;
    readArrayGeneric(&byte, 1, 1);
    return byte;
  }
};
namespace hkBinaryTagfile {
enum TagType {
    TAG_INVALID = -1,
    TAG_FILE_INFO = 1,
    TAG_METADATA,
    TAG_OBJECT,
    TAG_OBJECT_REMEMBER,
    TAG_OBJECT_BACKREF,
    TAG_OBJECT_NULL,
    TAG_FILE_END
};
}

class hkStridedBasicArray;
class hkDataArrayImpl : public hkDataRefCounted {
public:
    virtual const hkTypeManager::Type* getType() const;
    virtual void clear();
    virtual void reserve(int);
    virtual void setSize(int);
    virtual int getSize() const;
    virtual const hkDataClassImpl* getClass() const;
    virtual hkDataWorld* getWorld() const;
    virtual hkResult asStridedBasicArray(hkStridedBasicArray&);
    virtual int getUnderlyingIntegerSize() const;
    virtual hkDataArrayImpl* swizzleObjectMember(const char*) const;
    virtual const float* asVec(int) const;
    virtual void setVec(int, const float*);
    virtual const char* asString(int) const;
    virtual void setString(int, const char*);
    virtual float asReal(int) const;
    virtual void setReal(int, float);
    virtual int asInt(int) const;
    virtual void setInt(int, int);
    virtual hkInt64 asInt64(int) const;
    virtual void setInt64(int, hkInt64);
    virtual hkDataObjectImpl* asObject(int) const;
    virtual void setObject(int, hkDataObjectImpl*);
};
class hkDataArray_Value {
public:
    hkDataArrayImpl* m_impl;
    int m_index;
};
extern const char str_Tagfile_Binary_hkBinaryTagfileReader_cpp[], str_corrupt_file[];
namespace {
class Reader {
public:
    class ForwardReferences {
    public:
        hkArray<hkDataArray_Value> m_arrayValues;
        hkArray<hkDataObject_Value> m_objectValues;
        ~ForwardReferences();
        static __forceinline void operator delete(void* memory) {
            hkMemoryRouter::getInstance().heap().blockFree(memory, sizeof(ForwardReferences));
        }
    };

    int m_version;
    hkIArchive m_archive;
    hkDataWorld* m_world;
    int m_headerFlags;
    hkArray<hkDataClassImpl*> m_classes;
    hkArray<char*> m_strings;
    int m_numPreviousStrings;
    hkArray<hkDataObjectImpl*> m_rememberedObjects;
    hkPointerMap<int, ForwardReferences*> m_pending;

    void readBitfield(int, hkLocalArray<hkUint8>&);
    void readBinaryValue(hkDataObject_Value, const hkDataClass_MemberInfo&);
    hkDataObject readObjectTopLevel(hkBinaryTagfile::TagType, const hkDataClassImpl*);

    __forceinline int readInt() {
        unsigned byte = m_archive.read8();
        int negative = byte & 1;
        unsigned magnitude = (byte & ~128u) >> 1;
        int shift = 6;
        while (byte & 128) {
            byte = m_archive.read8();
            magnitude |= (byte & ~128u) << shift;
            shift += 7;
        }
        if (negative)
            magnitude = 0u - magnitude;
        return static_cast<int>(magnitude);
    }
};

}

// The pending list and the object arrive as separate pointers, with the list first.
// @f4-second-body 0x1417e5560
void Reader_ForwardReferences_assign(Reader::ForwardReferences* pending, hkDataObject& object) {
    for (int i = 0; i < pending->m_arrayValues.getSize(); ++i) {
        hkDataArray_Value& entry = pending->m_arrayValues[i];
        entry.m_impl->setObject(entry.m_index, object.m_impl);
    }
    for (int i = 0; i < pending->m_objectValues.getSize(); ++i) {
        hkDataObject_Value& entry = pending->m_objectValues[i];
        entry.m_impl->assign(entry.m_handle, object.m_impl);
    }
}

namespace {
// src: PC_PDB_2019 0x1417e6fa0
hkDataObject Reader::readObjectTopLevel(hkBinaryTagfile::TagType objectTag,
                                        const hkDataClassImpl* klassImpl) {
    using namespace hkBinaryTagfile;
    if (!objectTag)
        objectTag = static_cast<TagType>(readInt());
    if (objectTag == TAG_OBJECT_BACKREF)
        return m_rememberedObjects[readInt()];
    if (objectTag == TAG_OBJECT_NULL)
        return hkDataObject();

    if (!klassImpl)
        klassImpl = m_classes[readInt()];
    hkDataClass klass = {klassImpl};
    int numMembers = klassImpl->getNumMembers();
    // The table stores a borrowed reference. The returned object owns the external reference.
    struct ObjectRef { hkDataObjectImpl* m_impl; };
    const ObjectRef created = {m_world->newObject(klass, false)};
    hkDataObject object(created.m_impl);
    switch (objectTag) {
    case TAG_OBJECT:
        break;
    case TAG_OBJECT_REMEMBER: {
        int index = m_rememberedObjects.getSize();
        m_rememberedObjects.pushBack(created.m_impl);
        hkPointerMap<int, ForwardReferences*>::Iterator it = m_pending.findKey(index);
        if (m_pending.isValid(it)) {
            ForwardReferences* pending = m_pending.getValue(it);
            Reader_ForwardReferences_assign(pending, object);
            delete pending;
            m_pending.remove(it);
        }
        break;
    }
    default: {
        char assertBuf[512];
        hkErrStream ostr(assertBuf, sizeof(assertBuf));
        ostr << str_corrupt_file;
        if (hkError::messageError(0x484994d5, assertBuf, str_Tagfile_Binary_hkBinaryTagfileReader_cpp, 716))
            __debugbreak();
        break;
    }
    }

    hkLocalArray<hkUint8> membersPresent(128);
    readBitfield(numMembers, membersPresent);
    hkLocalArray<hkDataClass_MemberInfo> minfos(numMembers);
    minfos.setSizeUnchecked(numMembers);
    klass.m_impl->getAllMemberInfo(minfos);
    hkLocalArray<MemberHandle> memHandles(numMembers);
    memHandles.setSizeUnchecked(numMembers);
    object.m_impl->getAllMemberHandles(memHandles);
    for (int i = 0; i < numMembers; ++i) {
        if (membersPresent[i])
            readBinaryValue(hkDataObject_Value(object.m_impl, memHandles[i]), minfos[i]);
    }
    return object;
}
}
}   // namespace ns_Reader_readObjectTopLevel
