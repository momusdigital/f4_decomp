// src: Havok 2013.2 Common/Serialize/Data/Util/hkDataObjectToNative.cpp:838-1074 (fillNativeMembers), hkDataObjectToNative.h:17-129; Havok 2014.1 Common/Serialize/Data/hkDataObject.h, hkDataObject.inl, hkDataObjectImpl.h, hkDataObjectDeclarations.h; Common/Base/Reflection/hkClass.h, hkClassMember.h (hkClassMember from hkPlanarPrelude.h); Common/Base/Container/RelArray/hkRelArrayUtil.h:41-44
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "shared/hkDataObject_Handle.h"
#include "types/hkClassNameRegistry.h"
#include "types/hkClass.h"
#include "types/hkDataWorld.h"
#include "types/hkStridedBasicArray.h"
#include "types/hkDataObjectTypeAttribute.h"

#ifndef HK_NULL
#define HK_NULL 0
#endif
#ifndef HK_ASSERT
#define HK_ASSERT(...)   // release build: compiled out
#endif
#ifndef HK_ASSERT2
#define HK_ASSERT2(...)
#endif
#ifndef HK_ASSERT3
#define HK_ASSERT3(...)
#endif
#ifndef HK_WARN
#define HK_WARN(...)
#endif
#ifndef HK_COMPILE_TIME_ASSERT
#define HK_COMPILE_TIME_ASSERT(...)
#endif
#ifndef hkSizeOf
#define hkSizeOf(A) int(sizeof(A))
#endif

struct _hkDataObject_MemberHandle;
class hkDataArrayImpl;
class hkDataObjectImpl;
class hkDataClassImpl;
class hkDataObject_Value;
class hkDataArray_Value;
class hkDataObject;
class hkDataArray;



struct hkVariantDataUtil
{
    static void convertArray(const hkStridedBasicArray& src, const hkStridedBasicArray& dst);
};

char* hkString_strDup(const char* src);                                       // hkString::strDup (0x141654fb0)
const hkVariant* hkClassMember_getAttribute(const hkClassMember* self, const char* id);  // hkClassMember::getAttribute (0x1417c4d40)
hkBool32 canFastCopy(hkClassMember::Type type);                           // canFastCopy (0x14193b3f0)

namespace hkDataObjectUtil
{
    int getExtraStorageSize(const hkClass* klass, const hkDataObject& obj);
}


class hkTypeManager
{
public:
    enum SubType { SUB_TYPE_INVALID, SUB_TYPE_VOID, SUB_TYPE_BYTE, SUB_TYPE_REAL, SUB_TYPE_INT, SUB_TYPE_CSTRING, SUB_TYPE_CLASS, SUB_TYPE_POINTER, SUB_TYPE_ARRAY, SUB_TYPE_TUPLE, SUB_TYPE_COUNT_OF };
    struct Type
    {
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
    hkDataClass_MemberInfo() : m_name(HK_NULL), m_owner(HK_NULL), m_type(HK_NULL), m_valuePtr(HK_NULL) {}
    const char* m_name;
    const hkDataClassImpl* m_owner;
    hkTypeManager::Type* m_type;
    const void* m_valuePtr;
};


class hkDataRefCounted
{
public:
    virtual ~hkDataRefCounted();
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
    mutable unsigned short m_externalCount;     // 0x8
    mutable unsigned short m_memSizeAndFlags;   // 0xa
    mutable int m_count;                        // 0xc
};

class hkDataClassImpl : public hkDataRefCounted
{
public:
    virtual const hkDataWorld* getWorld() const = 0;    // slot 1
    virtual const char* getName() const = 0;            // slot 2 (+0x10)
    virtual int getVersion() const = 0;                 // slot 3 (+0x18)
};

class hkDataClass
{
public:
    typedef hkDataClass_MemberInfo MemberInfo;
    explicit hkDataClass(hkDataClassImpl* impl) : m_impl(impl) {}
    ~hkDataClass() {}
    hkBool32 isNull() const { return m_impl == HK_NULL; }
    const char* getName() const { return m_impl->getName(); }
    int getVersion() const { return m_impl->getVersion(); }
    hkDataClassImpl* m_impl;
};

class hkDataObject_Value
{
public:
    typedef const _hkDataObject_MemberHandle* MemberHandle;
    typedef hkTypeManager::Type* Type;
    hkDataObject_Value(hkDataObjectImpl* impl, MemberHandle handle) : m_impl(impl), m_handle(handle) {}
    int asInt() const;
    hkInt64 asInt64() const;
    hkReal asReal() const;
    const char* asString() const;
    hkDataArray asArray() const;
    hkDataObject asObject() const;
    const hkReal* asVec(int n) const;
    inline hkBool32 isSet() const;
    inline hkBool32 isValid() const { return m_impl != HK_NULL; }
    inline void getMemberInfo(hkDataClass_MemberInfo& infoOut) const;
    const hkVector4& asVector4() const { return *reinterpret_cast<const hkVector4*>(asVec(sizeof(hkVector4) / sizeof(hkReal))); }
    const hkQuaternion& asQuaternion() const { return *reinterpret_cast<const hkQuaternion*>(asVec(sizeof(hkQuaternion) / sizeof(hkReal))); }
    const hkMatrix3& asMatrix3() const { return *reinterpret_cast<const hkMatrix3*>(asVec(sizeof(hkMatrix3) / sizeof(hkReal))); }
    const hkRotation& asRotation() const { return *reinterpret_cast<const hkRotation*>(asVec(sizeof(hkRotation) / sizeof(hkReal))); }
    const hkQsTransform& asQsTransform() const { return *reinterpret_cast<const hkQsTransform*>(asVec(sizeof(hkQsTransform) / sizeof(hkReal))); }
    const hkMatrix4& asMatrix4() const { return *reinterpret_cast<const hkMatrix4*>(asVec(sizeof(hkMatrix4) / sizeof(hkReal))); }
    const hkTransform& asTransform() const { return *reinterpret_cast<const hkTransform*>(asVec(sizeof(hkTransform) / sizeof(hkReal))); }
    hkDataObjectImpl* m_impl;
    MemberHandle m_handle;
};

class hkDataArray_Value
{
public:
    typedef hkTypeManager::Type* Type;
    int asInt() const;
    hkInt64 asInt64() const;
    hkReal asReal() const;
    hkDataObject asObject() const;
    const char* asString() const;
    const hkReal* asVec(int n) const;
    const hkVector4& asVector4() const { return *reinterpret_cast<const hkVector4*>(asVec(sizeof(hkVector4) / sizeof(hkReal))); }
    const hkQuaternion& asQuaternion() const { return *reinterpret_cast<const hkQuaternion*>(asVec(sizeof(hkQuaternion) / sizeof(hkReal))); }
    const hkMatrix3& asMatrix3() const { return *reinterpret_cast<const hkMatrix3*>(asVec(sizeof(hkMatrix3) / sizeof(hkReal))); }
    const hkRotation& asRotation() const { return *reinterpret_cast<const hkRotation*>(asVec(sizeof(hkRotation) / sizeof(hkReal))); }
    const hkQsTransform& asQsTransform() const { return *reinterpret_cast<const hkQsTransform*>(asVec(sizeof(hkQsTransform) / sizeof(hkReal))); }
    const hkMatrix4& asMatrix4() const { return *reinterpret_cast<const hkMatrix4*>(asVec(sizeof(hkMatrix4) / sizeof(hkReal))); }
    const hkTransform& asTransform() const { return *reinterpret_cast<const hkTransform*>(asVec(sizeof(hkTransform) / sizeof(hkReal))); }
private:
    friend class hkDataArray;
    hkDataArray_Value(hkDataArrayImpl* impl, int index) : m_impl(impl), m_index(index) {}
    hkDataArrayImpl* m_impl;
    int m_index;
};

class hkDataArrayImpl : public hkDataRefCounted
{
public:
    typedef hkTypeManager::Type* Type;
    virtual Type getType() const = 0;
    virtual void clear() = 0;
    virtual void reserve(int n) = 0;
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
    virtual void setArray(int index, hkDataArrayImpl* val) = 0;
};

class hkDataObjectImpl : public hkDataRefCounted
{
public:
    typedef hkDataObject_Handle Handle;
    typedef const _hkDataObject_MemberHandle* MemberHandle;
    typedef int Iterator;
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
    virtual const char* asString(MemberHandle handle) = 0;
    virtual hkInt64 asInt(MemberHandle handle) = 0;
    virtual hkDataObjectImpl* asObject(MemberHandle handle) = 0;
    virtual const hkReal* asVec(MemberHandle handle, int nreal) = 0;
    virtual hkReal asReal(MemberHandle handle) = 0;
    virtual void assign(MemberHandle handle, const Value& valueIn) = 0;
    virtual void assign(MemberHandle handle, hkDataObjectImpl* value) = 0;
    virtual void assign(MemberHandle handle, hkDataArrayImpl* value) = 0;
    virtual void assign(MemberHandle handle, const char* value) = 0;
    virtual void assign(MemberHandle handle, hkReal r) = 0;
    virtual void assign(MemberHandle handle, hkHalf r) = 0;
    virtual void assign(MemberHandle handle, const hkReal* r, int nreal) = 0;
    virtual void assign(MemberHandle handle, int valueIn) = 0;
    virtual void assign(MemberHandle handle, hkInt64 valueIn) = 0;
    virtual void getMemberInfo(MemberHandle handle, hkDataClass_MemberInfo& infoOut) = 0;
    virtual hkBool32 isSet(MemberHandle handle) = 0;
    virtual hkBool32 createdDuringPatching() const = 0;
    virtual void destroy() = 0;
    virtual void getAllMemberHandles(hkArrayBase<MemberHandle>& handles) const = 0;
};

class hkDataObject
{
public:
    typedef hkDataObject_Handle Handle;
    typedef const _hkDataObject_MemberHandle* MemberHandle;
    typedef hkDataObject_Value Value;
    inline hkDataObject() : m_impl(HK_NULL) {}
    inline hkDataObject(const hkDataObject& o) : m_impl(o.m_impl)
    {
        if (m_impl)
        {
            m_impl->addExternalReference();
        }
    }
    inline void operator=(const hkDataObject& o)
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
    inline explicit hkDataObject(hkDataObjectImpl* i) : m_impl(i)
    {
        if (m_impl)
        {
            m_impl->addExternalReference();
        }
    }
    inline ~hkDataObject()
    {
        if (m_impl)
        {
            m_impl->removeExternalReference();
        }
    }
    inline Handle getHandle() const
    {
        Handle h = { 0, 0 };
        return m_impl ? m_impl->getHandle() : h;
    }
    inline const hkDataClass getClass() const
    {
        return hkDataClass(const_cast<hkDataClassImpl*>(m_impl->getClass()));
    }
    inline hkBool32 isNull() const { return m_impl == HK_NULL; }
    Value operator[](const char* name);
    const Value operator[](const char* name) const;
    inline hkDataObjectImpl* getImplementation() { return m_impl; }
    inline const hkDataObjectImpl* getImplementation() const { return m_impl; }
private:
    hkDataObjectImpl* m_impl;
};

class hkDataArray
{
public:
    typedef hkTypeManager::Type* Type;
    typedef hkDataArray_Value Value;
    inline hkDataArray() : m_impl(HK_NULL) {}
    inline hkDataArray(const hkDataArray& a) : m_impl(a.m_impl)
    {
        if (m_impl)
        {
            m_impl->addExternalReference();
        }
    }
    inline void operator=(const hkDataArray& a)
    {
        if (a.m_impl)
        {
            a.m_impl->addExternalReference();
        }
        if (m_impl)
        {
            m_impl->removeExternalReference();
        }
        m_impl = a.m_impl;
    }
    inline explicit hkDataArray(hkDataArrayImpl* i) : m_impl(i)
    {
        if (m_impl)
        {
            m_impl->addExternalReference();
        }
    }
    inline ~hkDataArray()
    {
        if (m_impl)
        {
            m_impl->removeExternalReference();
        }
    }
    inline int getSize() const { return m_impl->getSize(); }
    hkResult asStridedBasicArray(hkStridedBasicArray& arrOut) const { return m_impl->asStridedBasicArray(arrOut); }
    hkDataArray_Value operator[](int i);
    const hkDataArray_Value operator[](int i) const;
    hkDataArrayImpl* getImplementation() { return m_impl; }
private:
    hkDataArrayImpl* m_impl;
};

inline hkInt64 hkDataObject_Value::asInt64() const { return m_impl->asInt(m_handle); }
inline int hkDataObject_Value::asInt() const { return (int)asInt64(); }
inline hkDataArray hkDataObject_Value::asArray() const { return hkDataArray(m_impl->asArray(m_handle)); }
inline const hkReal* hkDataObject_Value::asVec(int n) const { return m_impl->asVec(m_handle, n); }
inline const char* hkDataObject_Value::asString() const { return m_impl->asString(m_handle); }
inline hkDataObject hkDataObject_Value::asObject() const { return hkDataObject(m_impl->asObject(m_handle)); }
inline hkReal hkDataObject_Value::asReal() const { return m_impl->asReal(m_handle); }
inline hkBool32 hkDataObject_Value::isSet() const { return m_impl && m_impl->isSet(m_handle); }
inline void hkDataObject_Value::getMemberInfo(hkDataClass_MemberInfo& infoOut) const { m_impl->getMemberInfo(m_handle, infoOut); }

inline const hkReal* hkDataArray_Value::asVec(int) const { return m_impl->asVec(m_index); }
inline const char* hkDataArray_Value::asString() const { return m_impl->asString(m_index); }
inline hkReal hkDataArray_Value::asReal() const { return m_impl->asReal(m_index); }
inline int hkDataArray_Value::asInt() const { return (int)m_impl->asInt(m_index); }
inline hkInt64 hkDataArray_Value::asInt64() const { return m_impl->asInt64(m_index); }
inline hkDataObject hkDataArray_Value::asObject() const { return hkDataObject(m_impl->asObject(m_index)); }

inline hkDataObject_Value hkDataObject::operator[](const char* name) { return m_impl->accessByName(name); }
inline const hkDataObject_Value hkDataObject::operator[](const char* name) const { return m_impl->accessByName(name); }
inline hkDataArray_Value hkDataArray::operator[](int i) { return hkDataArray_Value(m_impl, i); }
inline const hkDataArray_Value hkDataArray::operator[](int i) const { return hkDataArray_Value(m_impl, i); }


int hkClass_getNumDeclaredMembers(const hkClass* klass);              // hkClass::getNumDeclaredMembers (0x1414ffa70)
const hkClass* hkClass_getParent(const hkClass* klass);   // hkClass::getParent (0x1414ff420)

class hkRelArrayUtil
{
public:
    enum
    {
        RELARRAY_ALIGNMENT = 16
    };
};

class hkDataObjectToNative
{
public:
    struct PointerInfo
    {
        hkDataObject::Handle m_handle;
        void* m_addr;
        hkBool m_isVariant;
        hkBool m_isOwning;
    };
    struct Alloc
    {
        void set(void* addr, int size) { m_addr = addr; m_size = size; }
        void* m_addr;
        int m_size;
    };
    struct DummyArray
    {
        void* data;
        int size;
        int capacity;
    };
    struct DummyRelArray
    {
        hkUint16 size;
        hkUint16 offset;
    };
    struct CopyInfoOut
    {
        void addPointer(const hkDataObject& obj, void* addr, hkBool32 isOwning)
        {
            hkDataObject::Handle handle = obj.getHandle();
            if (handle.p0 || handle.p1)
            {
                PointerInfo& info = pointersOut.expandOne();
                info.m_handle = handle;
                info.m_addr = addr;
                info.m_isOwning = isOwning;
                info.m_isVariant = false;
            }
        }
        void addVariant(const hkDataObject& obj, hkVariant* addr, hkBool32 isOwning)
        {
            hkDataObject::Handle handle = obj.getHandle();
            if (handle.p0 || handle.p1)
            {
                PointerInfo& info = pointersOut.expandOne();
                info.m_handle = handle;
                info.m_addr = addr;
                info.m_isOwning = isOwning;
                info.m_isVariant = true;
            }
        }
        void addAlloc(void* p, int size)
        {
            allocs.expandOne().set(p, size);
        }
        hkArray<PointerInfo>::Temp pointersOut;
        hkArray<Alloc>::Temp allocs;
    };
    hkVariant allocateObject(const hkDataObject& obj, CopyInfoOut& infoOut);
    hkResult fillNativeMembers(void* dstObject, const hkDataObject& srcObj, CopyInfoOut& copyInfoOut);

protected:
    const hkClassNameRegistry* m_classReg;
    hkBool32 m_allocatedOnHeap;

    const hkClass* findClassOf(const hkDataObject& obj);
    template<typename Value>
    hkResult fillNativeSimpleMember(void* address, hkClassMember::Type mtype, const Value& value, const hkClass* structClass, hkBool32 owningReference, CopyInfoOut& copyInfoOut);
    hkResult copyIntoNativeArray(void* address, const hkClassMember& member, const hkDataArray& srcArray, CopyInfoOut& copyInfoOut);
    hkResult copyIntoRelArray(void* address, const hkClassMember& member, const hkDataArray& srcArray, CopyInfoOut& copyInfoOut, void*& relArrayAddress, void* objectStart);
    hkResult fillNativeEnumMember(void* address, const hkClassMember& member, const hkDataObject_Value& value, const hkClass& klass);
    const hkClass* getMemberClassAndCheck(const hkClassMember& member, const hkDataObject& obj);
};
// @f4-second-body 0x1419398b0
hkResult hkDataObjectToNative::copyIntoNativeArray
	( void* address
	, const hkClassMember& member
	, const hkDataArray& srcArray
	, CopyInfoOut& copyInfoOut )
{
	HK_ASSERT( 0x302c7fc9, !m_allocatedOnHeap || member.getType() != hkClassMember::TYPE_SIMPLEARRAY ); // packfile data support only
	HK_ASSERT(0x2343243a, member.getCstyleArraySize() <= 1);

	DummyArray dstArray = { HK_NULL, -1, -1 };
	if( srcArray.getSize() == 0 )
	{
		if( member.getType() == hkClassMember::TYPE_ARRAY ) // init the array capacity
		{
			dstArray.capacity = hkArray<char>::DONT_DEALLOCATE_FLAG;
		}
		return HK_SUCCESS;
	}

	const hkClassMember::Type dstType = member.getSubType();
	const hkClassMember::TypeProperties& dstProps = hkClassMember::getClassMemberTypeProperties(dstType);

	{
		hkStridedBasicArray srcStrided;
		if (dstProps.m_size > 0 && canFastCopy(dstType) && srcArray.asStridedBasicArray(srcStrided) == HK_SUCCESS)
		{

			const int dstElemSize = dstProps.m_size;

			dstArray.size = srcStrided.m_size;

			// Allocate
			int n = srcStrided.m_size * dstElemSize;
			dstArray.data = hkMemoryRouter::getInstance().heap().bufAlloc(n);
			dstArray.capacity = n / dstElemSize;

			// Set up the dst strided structure
			hkStridedBasicArray dstStrided;
			dstStrided.m_type = dstType;
			dstStrided.m_size = srcStrided.m_size;
			dstStrided.m_stride = dstElemSize;
			dstStrided.m_tupleSize = 1;
			dstStrided.m_data = dstArray.data;

			switch (dstType)
			{
				case hkClassMember::TYPE_QUATERNION:
				case hkClassMember::TYPE_VECTOR4:
				{
					dstStrided.m_type = hkClassMember::TYPE_REAL;
					dstStrided.m_tupleSize = 4;
					break;
				}
				case hkClassMember::TYPE_QSTRANSFORM:
				case hkClassMember::TYPE_ROTATION:
				case hkClassMember::TYPE_MATRIX3:
				{
					dstStrided.m_type = hkClassMember::TYPE_REAL;
					dstStrided.m_tupleSize = 12;
					break;
				}
				case hkClassMember::TYPE_TRANSFORM:
				case hkClassMember::TYPE_MATRIX4:
				{
					dstStrided.m_type = hkClassMember::TYPE_REAL;
					dstStrided.m_tupleSize = 16;
					break;
				}
				default: break;
			}

			hkVariantDataUtil::convertArray(srcStrided, dstStrided);

			HK_ASSERT2(0x667acc1d, (dstElemSize > 0) == (dstArray.data!=HK_NULL), "internal consistency error" );

			if( dstElemSize > 0 )
			{
				DummyArray& dst = *static_cast<DummyArray*>(address);
				dst.data = dstArray.data;
				dst.size = dstArray.size;
				copyInfoOut.addAlloc( dstArray.data, dstElemSize * dstArray.size );
				// LOG(("0x%p Allocate hkArray/hkSimpleArray %i elems, %i bytes", dstArray.data, dstArray.size, dstElemSize * dstArray.size));
			}
			// Not required for hkRelArray as there is no extra allocation
			if( member.getType() == hkClassMember::TYPE_ARRAY )
			{
				if( !m_allocatedOnHeap )
				{
					dstArray.capacity |= hkArray<char>::DONT_DEALLOCATE_FLAG;
				}
				DummyArray& dst = *static_cast<DummyArray*>(address);
				dst.capacity = dstArray.capacity;
			}
			return HK_SUCCESS;
		}
	}

	int sizeofElem = 0;

	hkResult result = HK_SUCCESS;
	hkBool32 owningReference = member.getFlags().get(hkClassMember::NOT_OWNED) == 0;

	const int size = srcArray.getSize();

	switch( member.getSubType() )
	{
		case hkClassMember::TYPE_BOOL:
		{
			dstArray.size = size;
			dstArray.capacity = dstArray.size;
			dstArray.data = hkMemHeapBufAlloc<hkBool>(dstArray.capacity);
			sizeofElem = sizeof(hkBool);

			for( int i = 0; i < size; ++i )
			{
				int val = srcArray[i].asInt();
				static_cast<hkBool*>(dstArray.data)[i] = (val != 0);
			}
			break;
		}
#define CASE_INTEGER(ENUM, TYPE)  case hkClassMember::ENUM:  {  dstArray.size = size;  dstArray.capacity = dstArray.size;  dstArray.data = hkMemHeapBufAlloc<TYPE>(dstArray.capacity);  sizeofElem = sizeof(TYPE);  for( int i = 0; i < size; ++i )  {  static_cast<TYPE*>(dstArray.data)[i] = static_cast<TYPE>(srcArray[i].asInt());  }  }  break

#define CASE_64BIT_INTEGER(ENUM, TYPE)  case hkClassMember::ENUM:  {  dstArray.size = size;  dstArray.capacity = dstArray.size;  dstArray.data = hkMemHeapBufAlloc<TYPE>(dstArray.capacity);  sizeofElem = sizeof(TYPE);  for( int i = 0; i < size; ++i )  {  static_cast<TYPE*>(dstArray.data)[i] = static_cast<TYPE>(srcArray[i].asInt64());  }  }  break


		CASE_INTEGER(TYPE_CHAR, char);
		CASE_INTEGER(TYPE_INT8, hkInt8);
		CASE_INTEGER(TYPE_UINT8, hkUint8);
		CASE_INTEGER(TYPE_INT16, hkInt16);
		CASE_INTEGER(TYPE_UINT16, hkUint16);
		CASE_INTEGER(TYPE_INT32, hkInt32);
		CASE_INTEGER(TYPE_UINT32, hkUint32);

		CASE_64BIT_INTEGER(TYPE_INT64, hkInt64);
		CASE_64BIT_INTEGER(TYPE_UINT64, hkUint64);
		CASE_64BIT_INTEGER(TYPE_ULONG, hkUlong);
#undef CASE_INTEGER
#undef CASE_64BIT_INTEGER

		case hkClassMember::TYPE_REAL:
		{
			dstArray.size = size;
			dstArray.capacity = dstArray.size;
			dstArray.data = hkMemHeapBufAlloc<hkReal>(dstArray.capacity);
			sizeofElem = sizeof(hkReal);
			for( int i = 0; i < size; ++i )
			{
				static_cast<hkReal*>(dstArray.data)[i] = srcArray[i].asReal();
			}
			break;
		}

		case hkClassMember::TYPE_HALF:
		{
			dstArray.size = size;
			dstArray.capacity = dstArray.size;
			dstArray.data = hkMemHeapBufAlloc<hkHalf>(dstArray.capacity);
			sizeofElem = sizeof(hkHalf);
			for( int i = 0; i < size; ++i )
			{
				static_cast<hkHalf*>(dstArray.data)[i].setReal<false>(srcArray[i].asReal());
			}
			break;
		}

#define CASE_REAL_ARRAY(ENUM, TYPE)  case hkClassMember::ENUM:  {  dstArray.size = size;  dstArray.capacity = dstArray.size;  dstArray.data = hkMemHeapBufAlloc<hk##TYPE>(dstArray.capacity);  sizeofElem = sizeof( hk##TYPE );  hkString::memCpy(dstArray.data, &srcArray[0].as##TYPE(), dstArray.size * sizeofElem);  }  break

		CASE_REAL_ARRAY(TYPE_VECTOR4, Vector4);
		CASE_REAL_ARRAY(TYPE_QUATERNION, Quaternion);
		CASE_REAL_ARRAY(TYPE_MATRIX3, Matrix3);
		CASE_REAL_ARRAY(TYPE_ROTATION, Rotation);
		CASE_REAL_ARRAY(TYPE_QSTRANSFORM, QsTransform);
		CASE_REAL_ARRAY(TYPE_MATRIX4, Matrix4);
		CASE_REAL_ARRAY(TYPE_TRANSFORM, Transform);

#undef CASE_REAL_ARRAY

		case hkClassMember::TYPE_STRUCT:
		{
			if( const hkClass* klass = getMemberClassAndCheck(member, srcArray[0].asObject() ) )
			{
				dstArray.size = size;
				int totalSizeInBytes = dstArray.size*klass->getObjectSize();
				dstArray.data = hkMemHeapBufAlloc<char>(totalSizeInBytes);
				dstArray.capacity = totalSizeInBytes / klass->getObjectSize();
				sizeofElem = klass->getObjectSize();
				hkString::memSet(dstArray.data, 0, srcArray.getSize()*klass->getObjectSize());
				for( int i = 0; i < size && result == HK_SUCCESS; ++i )
				{
					HK_ASSERT(0x1cae34b5, hkString::strCmp(member.getClass()->getName(), srcArray[i].asObject().getClass().getName()) == 0);
					void* ptr = hkAddByteOffset( dstArray.data, i*klass->getObjectSize() );
					result = fillNativeMembers( ptr, srcArray[i].asObject(), copyInfoOut );
				}
			}
			break;
		}
		case hkClassMember::TYPE_POINTER:
		{
			//if( const hkClass* klass = getMemberClassAndCheck(member, srcArray[0].asObject() ) )
			{
				dstArray.size = size;
				dstArray.capacity = dstArray.size;
				dstArray.data = hkMemHeapBufAlloc<void*>(dstArray.capacity);
				sizeofElem = hkSizeOf(void*);
				hkString::memSet(dstArray.data, 0, dstArray.size*sizeofElem);
				for( int i = 0; i < size; ++i )
				{
					hkDataObject o = srcArray[i].asObject();
					copyInfoOut.addPointer( o, static_cast<void**>(dstArray.data)+i, owningReference );
				}
			}
			break;
		}
		case hkClassMember::TYPE_VARIANT:
		{
			HK_ASSERT(0x58b5a9b9, !m_allocatedOnHeap);
			dstArray.size = size;
			dstArray.capacity = dstArray.size;
			dstArray.data = hkMemHeapBufAlloc<hkVariant>(dstArray.capacity);
			sizeofElem = hkSizeOf(hkVariant);
			hkString::memSet(dstArray.data, 0, dstArray.size*sizeofElem);
			for( int i = 0; i < size; ++i )
			{
				hkDataObject o = srcArray[i].asObject();
				copyInfoOut.addVariant( o, static_cast<hkVariant*>(dstArray.data)+i, owningReference );
			}
			break;
		}
		case hkClassMember::TYPE_CSTRING:
		{
			HK_ASSERT(0x36696467, !m_allocatedOnHeap);
			dstArray.size = size;
			dstArray.capacity = dstArray.size;
			dstArray.data = hkMemHeapBufAlloc<char*>(dstArray.capacity);
			sizeofElem = hkSizeOf(char*);
			for( int i = 0; i < size && result == HK_SUCCESS; ++i )
			{
				result = fillNativeSimpleMember(hkAddByteOffset(dstArray.data, sizeofElem*i), member.getSubType(), srcArray[i], HK_NULL, owningReference, copyInfoOut );
			}
			break;
		}
		case hkClassMember::TYPE_STRINGPTR:
		{
			dstArray.size = size;
			dstArray.capacity = dstArray.size;
			dstArray.data = hkMemHeapBufAlloc<hkStringPtr>(dstArray.capacity);
			sizeofElem = hkSizeOf(hkStringPtr);
			for( int i = 0; i < size && result == HK_SUCCESS; ++i )
			{
				result = fillNativeSimpleMember(hkAddByteOffset(dstArray.data, sizeofElem*i), member.getSubType(), srcArray[i], HK_NULL, owningReference, copyInfoOut );
			}
			break;
		}
		case hkClassMember::TYPE_VOID:
		{
			break;
		}
		default:
		{
			HK_ASSERT3(0x72c24629, false, "Unexpected type " << member.getSubType() << " found.");
			return HK_FAILURE;
		}
	}

	HK_ASSERT2(0x667acc1d, (sizeofElem > 0) == (dstArray.data!=HK_NULL), "internal consistency error" );

	if( sizeofElem > 0 )
	{
		DummyArray& dst = *static_cast<DummyArray*>(address);
		dst.data = dstArray.data;
		dst.size = dstArray.size;
		copyInfoOut.addAlloc( dstArray.data, sizeofElem * dstArray.size );
		// LOG(("0x%p Allocate hkArray/hkSimpleArray %i elems, %i bytes", dstArray.data, dstArray.size, sizeofElem * dstArray.size));
	}
	// Not required for hkRelArray as there is no extra allocation
	if( member.getType() == hkClassMember::TYPE_ARRAY )
	{
		if( !m_allocatedOnHeap )
		{
			dstArray.capacity |= hkArray<char>::DONT_DEALLOCATE_FLAG;
		}
		DummyArray& dst = *static_cast<DummyArray*>(address);
		dst.capacity = dstArray.capacity;
	}
	return result;
}
// @f4-second-body 0x14193a770
hkResult hkDataObjectToNative::copyIntoRelArray(void* address, const hkClassMember& member, const hkDataArray& srcArray, CopyInfoOut& copyInfoOut, void*& relArrayAddress, void* objectStart)
{
    DummyRelArray dstArray = { 0, 0 };
    if (srcArray.getSize() == 0)
    {
        *static_cast<DummyRelArray*>(address) = dstArray;
        return HK_SUCCESS;
    }

    hkResult result = HK_SUCCESS;
    int sizeofElem = 0;
    hkBool32 owningReference = member.getFlags().get(hkClassMember::NOT_OWNED) == 0;

    switch (member.getSubType())
    {
    case hkClassMember::TYPE_BOOL:
    {
        dstArray.size = hkUint16(srcArray.getSize());
        sizeofElem = sizeof(hkBool);
        for (int i = 0; i < srcArray.getSize(); ++i)
        {
            int val = srcArray[i].asInt();
            static_cast<hkBool*>(relArrayAddress)[i] = (val != 0);
        }
        break;
    }
    case hkClassMember::TYPE_CHAR:
    {
        dstArray.size = hkUint16(srcArray.getSize());
        sizeofElem = sizeof(char);
        for (int i = 0; i < srcArray.getSize(); ++i)
        {
            static_cast<char*>(relArrayAddress)[i] = static_cast<char>(srcArray[i].asInt());
        }
        break;
    }
    case hkClassMember::TYPE_INT8:
    {
        dstArray.size = hkUint16(srcArray.getSize());
        sizeofElem = sizeof(hkInt8);
        for (int i = 0; i < srcArray.getSize(); ++i)
        {
            static_cast<hkInt8*>(relArrayAddress)[i] = static_cast<hkInt8>(srcArray[i].asInt());
        }
        break;
    }
    case hkClassMember::TYPE_UINT8:
    {
        dstArray.size = hkUint16(srcArray.getSize());
        sizeofElem = sizeof(hkUint8);
        for (int i = 0; i < srcArray.getSize(); ++i)
        {
            static_cast<hkUint8*>(relArrayAddress)[i] = static_cast<hkUint8>(srcArray[i].asInt());
        }
        break;
    }
    case hkClassMember::TYPE_INT16:
    {
        dstArray.size = hkUint16(srcArray.getSize());
        sizeofElem = sizeof(hkInt16);
        for (int i = 0; i < srcArray.getSize(); ++i)
        {
            static_cast<hkInt16*>(relArrayAddress)[i] = static_cast<hkInt16>(srcArray[i].asInt());
        }
        break;
    }
    case hkClassMember::TYPE_UINT16:
    {
        dstArray.size = hkUint16(srcArray.getSize());
        sizeofElem = sizeof(hkUint16);
        for (int i = 0; i < srcArray.getSize(); ++i)
        {
            static_cast<hkUint16*>(relArrayAddress)[i] = static_cast<hkUint16>(srcArray[i].asInt());
        }
        break;
    }
    case hkClassMember::TYPE_INT32:
    {
        dstArray.size = hkUint16(srcArray.getSize());
        sizeofElem = sizeof(hkInt32);
        for (int i = 0; i < srcArray.getSize(); ++i)
        {
            static_cast<hkInt32*>(relArrayAddress)[i] = static_cast<hkInt32>(srcArray[i].asInt());
        }
        break;
    }
    case hkClassMember::TYPE_UINT32:
    {
        dstArray.size = hkUint16(srcArray.getSize());
        sizeofElem = sizeof(hkUint32);
        for (int i = 0; i < srcArray.getSize(); ++i)
        {
            static_cast<hkUint32*>(relArrayAddress)[i] = static_cast<hkUint32>(srcArray[i].asInt());
        }
        break;
    }
    case hkClassMember::TYPE_INT64:
    {
        dstArray.size = hkUint16(srcArray.getSize());
        sizeofElem = sizeof(hkInt64);
        for (int i = 0; i < srcArray.getSize(); ++i)
        {
            static_cast<hkInt64*>(relArrayAddress)[i] = static_cast<hkInt64>(srcArray[i].asInt64());
        }
        break;
    }
    case hkClassMember::TYPE_UINT64:
    {
        dstArray.size = hkUint16(srcArray.getSize());
        sizeofElem = sizeof(hkUint64);
        for (int i = 0; i < srcArray.getSize(); ++i)
        {
            static_cast<hkUint64*>(relArrayAddress)[i] = static_cast<hkUint64>(srcArray[i].asInt64());
        }
        break;
    }
    case hkClassMember::TYPE_ULONG:
    {
        dstArray.size = hkUint16(srcArray.getSize());
        sizeofElem = sizeof(hkUlong);
        for (int i = 0; i < srcArray.getSize(); ++i)
        {
            static_cast<hkUlong*>(relArrayAddress)[i] = static_cast<hkUlong>(srcArray[i].asInt64());
        }
        break;
    }
    case hkClassMember::TYPE_REAL:
    {
        dstArray.size = hkUint16(srcArray.getSize());
        sizeofElem = sizeof(hkReal);
        for (int i = 0; i < srcArray.getSize(); ++i)
        {
            static_cast<hkReal*>(relArrayAddress)[i] = srcArray[i].asReal();
        }
        break;
    }
    case hkClassMember::TYPE_HALF:
    {
        dstArray.size = hkUint16(srcArray.getSize());
        sizeofElem = sizeof(hkHalf);
        for (int i = 0; i < srcArray.getSize(); ++i)
        {
            static_cast<hkHalf*>(relArrayAddress)[i].setReal<false>(srcArray[i].asReal());
        }
        break;
    }
    case hkClassMember::TYPE_VECTOR4:
    {
        dstArray.size = hkUint16(srcArray.getSize());
        sizeofElem = sizeof(hkVector4);
        hkString::memCpy(relArrayAddress, &srcArray[0].asVector4(), dstArray.size * sizeofElem);
        break;
    }
    case hkClassMember::TYPE_QUATERNION:
    {
        dstArray.size = hkUint16(srcArray.getSize());
        sizeofElem = sizeof(hkQuaternion);
        hkString::memCpy(relArrayAddress, &srcArray[0].asQuaternion(), dstArray.size * sizeofElem);
        break;
    }
    case hkClassMember::TYPE_MATRIX3:
    {
        dstArray.size = hkUint16(srcArray.getSize());
        sizeofElem = sizeof(hkMatrix3);
        hkString::memCpy(relArrayAddress, &srcArray[0].asMatrix3(), dstArray.size * sizeofElem);
        break;
    }
    case hkClassMember::TYPE_ROTATION:
    {
        dstArray.size = hkUint16(srcArray.getSize());
        sizeofElem = sizeof(hkRotation);
        hkString::memCpy(relArrayAddress, &srcArray[0].asRotation(), dstArray.size * sizeofElem);
        break;
    }
    case hkClassMember::TYPE_QSTRANSFORM:
    {
        dstArray.size = hkUint16(srcArray.getSize());
        sizeofElem = sizeof(hkQsTransform);
        hkString::memCpy(relArrayAddress, &srcArray[0].asQsTransform(), dstArray.size * sizeofElem);
        break;
    }
    case hkClassMember::TYPE_MATRIX4:
    {
        dstArray.size = hkUint16(srcArray.getSize());
        sizeofElem = sizeof(hkMatrix4);
        hkString::memCpy(relArrayAddress, &srcArray[0].asMatrix4(), dstArray.size * sizeofElem);
        break;
    }
    case hkClassMember::TYPE_TRANSFORM:
    {
        dstArray.size = hkUint16(srcArray.getSize());
        sizeofElem = sizeof(hkTransform);
        hkString::memCpy(relArrayAddress, &srcArray[0].asTransform(), dstArray.size * sizeofElem);
        break;
    }
    case hkClassMember::TYPE_STRUCT:
    {
        if (const hkClass* klass = getMemberClassAndCheck(member, srcArray[0].asObject()))
        {
            dstArray.size = hkUint16(srcArray.getSize());
            sizeofElem = klass->getObjectSize();
            hkString::memSet(relArrayAddress, 0, srcArray.getSize() * klass->getObjectSize());
            for (int i = 0; i < srcArray.getSize() && result == HK_SUCCESS; ++i)
            {
                void* ptr = hkAddByteOffset(relArrayAddress, i * klass->getObjectSize());
                result = fillNativeMembers(ptr, srcArray[i].asObject(), copyInfoOut);
            }
        }
        break;
    }
    case hkClassMember::TYPE_POINTER:
    {
        dstArray.size = hkUint16(srcArray.getSize());
        sizeofElem = hkSizeOf(void*);
        hkString::memSet(relArrayAddress, 0, dstArray.size * sizeofElem);
        for (int i = 0; i < srcArray.getSize(); ++i)
        {
            hkDataObject o = srcArray[i].asObject();
            copyInfoOut.addPointer(o, static_cast<void**>(relArrayAddress) + i, owningReference);
        }
        break;
    }
    case hkClassMember::TYPE_VARIANT:
    {
        dstArray.size = hkUint16(srcArray.getSize());
        sizeofElem = hkSizeOf(hkVariant);
        hkString::memSet(relArrayAddress, 0, dstArray.size * sizeofElem);
        for (int i = 0; i < srcArray.getSize(); ++i)
        {
            hkDataObject o = srcArray[i].asObject();
            copyInfoOut.addVariant(o, static_cast<hkVariant*>(relArrayAddress) + i, owningReference);
        }
        break;
    }
    case hkClassMember::TYPE_CSTRING:
    {
        dstArray.size = hkUint16(srcArray.getSize());
        sizeofElem = hkSizeOf(char*);
        for (int i = 0; i < srcArray.getSize() && result == HK_SUCCESS; ++i)
        {
            result = fillNativeSimpleMember(hkAddByteOffset(relArrayAddress, sizeofElem * i), member.getSubType(), srcArray[i], HK_NULL, owningReference, copyInfoOut);
        }
        break;
    }
    case hkClassMember::TYPE_STRINGPTR:
    {
        dstArray.size = hkUint16(srcArray.getSize());
        sizeofElem = hkSizeOf(hkStringPtr);
        for (int i = 0; i < srcArray.getSize() && result == HK_SUCCESS; ++i)
        {
            result = fillNativeSimpleMember(hkAddByteOffset(relArrayAddress, sizeofElem * i), member.getSubType(), srcArray[i], HK_NULL, owningReference, copyInfoOut);
        }
        break;
    }
    case hkClassMember::TYPE_VOID:
    {
        break;
    }
    default:
    {
        return HK_FAILURE;
    }
    }

    if (sizeofElem > 0)
    {
        DummyRelArray& dst = *static_cast<DummyRelArray*>(address);
        dst.offset = hkUint16(static_cast<char*>(relArrayAddress) - static_cast<char*>(address));
        relArrayAddress = hkAddByteOffset(relArrayAddress, HK_NEXT_MULTIPLE_OF(hkRelArrayUtil::RELARRAY_ALIGNMENT, dstArray.size * sizeofElem));
        dst.size = dstArray.size;
    }
    (void)objectStart;
    return result;
}
template< typename Value >
hkResult hkDataObjectToNative::fillNativeSimpleMember
	( void* address
	, hkClassMember::Type mtype
	, const Value& value
	, const hkClass* structClass
	, hkBool32 owningReference
	, CopyInfoOut& copyInfoOut )
{
	switch( mtype )
	{
		case hkClassMember::TYPE_BOOL:
		{
			*static_cast<hkBool*>( address ) = (value.asInt() != 0);
			break;
		}
#define CASE_INTEGER(ENUM, TYPE)  case hkClassMember::ENUM: *static_cast<TYPE*>( address ) = static_cast<TYPE>( value.asInt() );  break

		CASE_INTEGER(TYPE_CHAR, char);
		CASE_INTEGER(TYPE_INT8, hkInt8);
		CASE_INTEGER(TYPE_UINT8, hkUint8);
		CASE_INTEGER(TYPE_INT16, hkInt16);
		CASE_INTEGER(TYPE_UINT16, hkUint16);
		CASE_INTEGER(TYPE_INT32, hkInt32);
		CASE_INTEGER(TYPE_UINT32, hkUint32);

#undef CASE_INTEGER

#define CASE_64BIT_INTEGER(ENUM, TYPE)  case hkClassMember::ENUM:  {  *static_cast<TYPE*>( address ) = static_cast<TYPE>( value.asInt64() );  break;  }

		CASE_64BIT_INTEGER(TYPE_INT64, hkInt64);
		CASE_64BIT_INTEGER(TYPE_UINT64, hkUint64);
		CASE_64BIT_INTEGER(TYPE_ULONG, hkUlong);
#undef CASE_64BIT_INTEGER

		case hkClassMember::TYPE_REAL:
		{
			*static_cast<hkReal*>( address ) = value.asReal();
			break;
		}
		case hkClassMember::TYPE_HALF:
		{
			static_cast<hkHalf*>( address )->setReal<false>(value.asReal());
			break;
		}
		case hkClassMember::TYPE_POINTER:
		{
			if( structClass ) //const hkClass* klass = getMemberClassAndCheck(member, srcValue.asObject(), classReg)
			{
				hkDataObject o = value.asObject();
				copyInfoOut.addPointer( o, address, owningReference);
			}
			break;
		}
		case hkClassMember::TYPE_STRUCT:
		{
			if( structClass )
			{
				if( fillNativeMembers( address, value.asObject(), copyInfoOut ) == HK_FAILURE )
				{
					return HK_FAILURE;
				}
			}
			break;
		}

#define CASE_REAL_ARRAY(ENUM, TYPE)  case hkClassMember::ENUM:  {  *static_cast<hk##TYPE*>(address) = value.as##TYPE();  break;  }

		CASE_REAL_ARRAY(TYPE_VECTOR4, Vector4);
		CASE_REAL_ARRAY(TYPE_QUATERNION, Quaternion);
		CASE_REAL_ARRAY(TYPE_MATRIX3, Matrix3);
		CASE_REAL_ARRAY(TYPE_ROTATION, Rotation);
		CASE_REAL_ARRAY(TYPE_QSTRANSFORM, QsTransform);
		CASE_REAL_ARRAY(TYPE_MATRIX4, Matrix4);
		CASE_REAL_ARRAY(TYPE_TRANSFORM, Transform);

#undef CASE_REAL_ARRAY

		case hkClassMember::TYPE_CSTRING:
		{
			if( m_allocatedOnHeap ) // packfile data support only
			{
				return HK_FAILURE;
			}
			char* s = value.asString() ? hkString_strDup(value.asString()) : HK_NULL;
			if( s )
			{
				// LOG(("0x%p Allocate string \"%s\"", s, s));
				copyInfoOut.addAlloc( s, -1 );
			}
			*static_cast<const char**>(address) = s;
			break;
		}
		case hkClassMember::TYPE_STRINGPTR:
		{
			HK_COMPILE_TIME_ASSERT(hkSizeOf(hkStringPtr) == hkSizeOf(char*));
			char* s = value.asString() ? hkString_strDup(value.asString()) : HK_NULL;
			if( s )
			{
				// LOG(("0x%p Allocate string \"%s\"", s, s));
				if( m_allocatedOnHeap ) // stringptr destructor takes care of it
				{
					HK_COMPILE_TIME_ASSERT( hkStringPtr::OWNED_FLAG == 1 );
					s += 1;
				}
				else // packfiledata is responsible for it
				{
					copyInfoOut.addAlloc(s, -1);
				}
			}
			*static_cast<const char**>(address) = s;
			break;
		}
		case hkClassMember::TYPE_VARIANT:
		{
			if( m_allocatedOnHeap ) // packfile data support only
			{
				return HK_FAILURE;
			}
			hkDataObject o = value.asObject();
			copyInfoOut.addVariant( o, static_cast<hkVariant*>(address), owningReference);
			break;
		}
		case hkClassMember::TYPE_ENUM:
		case hkClassMember::TYPE_FLAGS:
		case hkClassMember::TYPE_ARRAY:
		case hkClassMember::TYPE_SIMPLEARRAY:
		case hkClassMember::TYPE_HOMOGENEOUSARRAY:
		case hkClassMember::TYPE_FUNCTIONPOINTER:
		case hkClassMember::TYPE_INPLACEARRAY:
		default:
		{
			HK_ASSERT3(0x178f953c, false, "Unexpected type " << mtype << " found.");
			return HK_FAILURE;
		}
	}
	return HK_SUCCESS;
}
hkResult hkDataObjectToNative::fillNativeMembers(void* dstObject, const hkDataObject& srcObj, CopyInfoOut& copyInfoOut)
{
    HK_ASSERT(0x44b6ca12, srcObj.getImplementation() != HK_NULL);
    hkResult result = HK_SUCCESS;
    const hkClass* curClass = findClassOf(srcObj);

    void* relArrayAddress = hkAddByteOffset(dstObject, HK_NEXT_MULTIPLE_OF(hkRelArrayUtil::RELARRAY_ALIGNMENT, curClass->getObjectSize()));
    while (curClass)
    {
        for (int memberIndex = 0; memberIndex < hkClass_getNumDeclaredMembers(curClass); ++memberIndex)
        {
            const hkClassMember& member = curClass->getDeclaredMember(memberIndex);
            void* address = hkAddByteOffset(dstObject, member.getOffset());

            hkClassMember::Type dstType = member.getType();

            const hkDataObject::Value srcValue = srcObj[member.getName()];

            if (!srcValue.isSet())
            {
                hkDataClass::MemberInfo mInfo;

                if (srcValue.isValid())
                {
                    srcValue.getMemberInfo(mInfo);
                }
                if (member.getType() == hkClassMember::TYPE_ARRAY)
                {
                    static_cast<DummyArray*>(address)->capacity = hkArray<char>::DONT_DEALLOCATE_FLAG;
                }

                if (curClass->hasDeclaredDefault(memberIndex) && srcObj.getImplementation()->createdDuringPatching())
                {
                    hkString::memCpy(address, curClass->getDeclaredDefault(memberIndex), member.getSizeInBytes());
                    continue;
                }

                if (srcValue.isValid() && mInfo.m_valuePtr)
                {
                }
                else if ((dstType != hkClassMember::TYPE_STRUCT) || (member.getFlags().get(hkClassMember::SERIALIZE_IGNORED)))
                {
                    continue;
                }
            }

            int numelem;
            int elemsize;
            if (member.getCstyleArraySize())
            {
                numelem = member.getCstyleArraySize();
                elemsize = member.getSizeInBytes() / numelem;
            }
            else
            {
                numelem = 1;
                elemsize = member.getSizeInBytes();
            }

            hkBool32 owningReference = member.getFlags().get(hkClassMember::NOT_OWNED) == 0;

            switch (dstType)
            {
                case hkClassMember::TYPE_BOOL:
                case hkClassMember::TYPE_CHAR:
                case hkClassMember::TYPE_INT8:
                case hkClassMember::TYPE_UINT8:
                case hkClassMember::TYPE_INT16:
                case hkClassMember::TYPE_UINT16:
                case hkClassMember::TYPE_INT32:
                case hkClassMember::TYPE_UINT32:
                case hkClassMember::TYPE_INT64:
                case hkClassMember::TYPE_UINT64:
                case hkClassMember::TYPE_ULONG:
                case hkClassMember::TYPE_REAL:
                case hkClassMember::TYPE_HALF:
                case hkClassMember::TYPE_VECTOR4:
                case hkClassMember::TYPE_QUATERNION:
                case hkClassMember::TYPE_MATRIX3:
                case hkClassMember::TYPE_ROTATION:
                case hkClassMember::TYPE_QSTRANSFORM:
                case hkClassMember::TYPE_MATRIX4:
                case hkClassMember::TYPE_TRANSFORM:
                case hkClassMember::TYPE_CSTRING:
                case hkClassMember::TYPE_STRINGPTR:
                case hkClassMember::TYPE_STRUCT:
                case hkClassMember::TYPE_VARIANT:
                {
                    if (numelem == 1)
                    {
                        result = fillNativeSimpleMember(address, dstType, srcValue, member.getClass(), owningReference, copyInfoOut);
                    }
                    else
                    {
                        hkDataArray a = srcValue.asArray();
                        for (int i = 0; i < a.getSize() && result == HK_SUCCESS; ++i)
                        {
                            result = fillNativeSimpleMember(hkAddByteOffset(address, i * elemsize), dstType, a[i], member.getClass(), owningReference, copyInfoOut);
                        }
                    }
                    break;
                }
                case hkClassMember::TYPE_ARRAY:
                case hkClassMember::TYPE_SIMPLEARRAY:
                {
                    if (m_allocatedOnHeap &&
                        (member.getType() == hkClassMember::TYPE_SIMPLEARRAY
                        || member.getSubType() == hkClassMember::TYPE_VARIANT
                        || member.getSubType() == hkClassMember::TYPE_CSTRING))
                    {
                        result = HK_FAILURE;
                    }
                    else
                    {
                        result = copyIntoNativeArray(address, member, srcValue.asArray(), copyInfoOut);
                    }
                    break;
                }
                case hkClassMember::TYPE_RELARRAY:
                {
                    if (m_allocatedOnHeap &&
                        (member.getType() == hkClassMember::TYPE_SIMPLEARRAY
                        || member.getSubType() == hkClassMember::TYPE_VARIANT
                        || member.getSubType() == hkClassMember::TYPE_CSTRING))
                    {
                        result = HK_FAILURE;
                    }
                    else
                    {
                        result = copyIntoRelArray(address, member, srcValue.asArray(), copyInfoOut, relArrayAddress, dstObject);
                    }
                    break;
                }
                case hkClassMember::TYPE_POINTER:
                {
                    if (member.getSubType() == hkClassMember::TYPE_CHAR)
                    {
                        if (numelem == 1)
                        {
                            result = fillNativeSimpleMember(address, hkClassMember::TYPE_CSTRING, srcValue, HK_NULL, owningReference, copyInfoOut);
                        }
                        else
                        {
                            hkDataArray a = srcValue.asArray();
                            for (int i = 0; i < a.getSize() && result == HK_SUCCESS; ++i)
                            {
                                result = fillNativeSimpleMember(hkAddByteOffset(address, i * elemsize), hkClassMember::TYPE_CSTRING, a[i], HK_NULL, owningReference, copyInfoOut);
                            }
                        }
                    }
                    else if (member.getSubType() == hkClassMember::TYPE_STRUCT)
                    {
                        if (numelem == 1)
                        {
                            result = fillNativeSimpleMember(address, dstType, srcValue, getMemberClassAndCheck(member, srcValue.asObject()), owningReference, copyInfoOut);
                        }
                        else
                        {
                            hkDataArray a = srcValue.asArray();
                            for (int i = 0; i < a.getSize() && result == HK_SUCCESS; ++i)
                            {
                                result = fillNativeSimpleMember(hkAddByteOffset(address, i * elemsize), dstType, a[i], getMemberClassAndCheck(member, a[i].asObject()), owningReference, copyInfoOut);
                            }
                        }
                    }
                    break;
                }
                case hkClassMember::TYPE_ENUM:
                case hkClassMember::TYPE_FLAGS:
                {
                    result = fillNativeEnumMember(address, member, srcValue, *curClass);
                    break;
                }
                case hkClassMember::TYPE_HOMOGENEOUSARRAY:
                {
                    if (m_allocatedOnHeap)
                    {
                        result = HK_FAILURE;
                    }
                    else
                    {
                        struct DummyHomogeneousArray
                        {
                            const hkClass* klass;
                            void* data;
                            int size;
                        };
                        DummyHomogeneousArray& dstArray = *static_cast<DummyHomogeneousArray*>(address);
                        hkDataArray srcArray = srcValue.asArray();
                        dstArray.klass = getMemberClassAndCheck(member, srcArray[0].asObject());
                        dstArray.size = srcArray.getSize();
                        int objectSize = dstArray.klass->getObjectSize();
                        int totalSizeInBytes = objectSize * dstArray.size;
                        dstArray.data = hkMemHeapBufAlloc<char>(totalSizeInBytes);
                        hkString::memSet(dstArray.data, 0, totalSizeInBytes);
                        copyInfoOut.addAlloc(dstArray.data, objectSize * dstArray.size);
                        for (int i = 0; i < dstArray.size && result == HK_SUCCESS; ++i)
                        {
                            result = fillNativeMembers(hkAddByteOffset(dstArray.data, objectSize * i), srcArray[i].asObject(), copyInfoOut);
                        }
                    }
                    break;
                }
                case hkClassMember::TYPE_FUNCTIONPOINTER:
                case hkClassMember::TYPE_INPLACEARRAY:
                default:
                {
                    result = HK_FAILURE;
                }
            }
            if (result == HK_FAILURE)
            {
                return HK_FAILURE;
            }
        }
        curClass = hkClass_getParent(curClass);
    }
    return result;
}
// @f4-second-body 0x14193b2f0
const hkClass* hkDataObjectToNative::getMemberClassAndCheck(const hkClassMember& member, const hkDataObject& obj )
{
	if( obj.isNull() )
	{
		return HK_NULL;
	}
	const hkClass* expectedClass = member.getClass();
	const char* actualClassName = obj.getClass().getName();
	const hkClass* actualClass = actualClassName ? m_classReg->getClassByName(actualClassName) : HK_NULL;
	if( expectedClass == HK_NULL ) // native is void*, so it's compatible
	{
		return actualClass;
	}
	else if( actualClass == HK_NULL ) // don't know about this class
	{
		return HK_NULL;
	}
	if( hkString::strCmp(expectedClass->getName(), actualClassName) != 0 )
	{
		// didn't match exactly, so check if the actualClass is derived from what we expect
		if( expectedClass->isSuperClass(*actualClass) )
		{
			return actualClass;
		}
		else if( const hkVariant* override = hkClassMember_getAttribute(&member, "hk.DataObjectType") )
		{
			// Find if it has a override type to handle strange pseudo-unions like hkpEntity::m_motion
			// whose hkClass is hkpMaxSizeMotion but is actually a hkpMotion.
			const char* expectedName = static_cast<const hkDataObjectTypeAttribute*>(override->m_object)->m_typeName;
			expectedClass = m_classReg->getClassByName(expectedName);
			if( expectedClass->isSuperClass(*actualClass) )
			{
				return actualClass;
			}
		}
		HK_ASSERT3(0x431c29ce, false, "The Data object " << actualClassName << " differs from hkClass " << expectedClass->getName());
	}
	return expectedClass;
}
