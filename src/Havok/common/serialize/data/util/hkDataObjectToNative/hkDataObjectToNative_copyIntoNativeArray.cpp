#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "shared/hkDataObject_Handle.h"
#include "types/hkClass.h"
#include "types/hkClassNameRegistry.h"

// src: Havok 2014.1.0 SDK, Common/Serialize/Data/hkDataObjectImpl.h (hkDataRefCounted layout and reference operations)
// src: Havok 2014.1.0 SDK, Common/Serialize/Data/hkDataObject.h (hkDataObject / hkDataArray wrapper layouts)
// src: Havok 2014.1.0 SDK, Common/Serialize/Data/hkDataObject.inl (inline wrapper bodies)
// src: Havok 2014.1.0 SDK, Common/Base/Reflection/Util/hkVariantDataUtil.h (hkStridedBasicArray layout)
// src: Havok 2013.2.0 SDK, Common/Serialize/Data/Util/hkDataObjectToNative.cpp (structure of copyIntoNativeArray; the game's real-array cases copy with one memCpy)

class hkDataWorld;

class hkTypeManager
{
public:
	struct Type;
};


struct hkStridedBasicArray;

class hkDataRefCounted
{
public:
	virtual ~hkDataRefCounted() {}
	hkDataRefCounted() : m_memSizeAndExternalCount(0xffff0000), m_count(0) {}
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
		m_memSizeAndExternalCount = (m_memSizeAndExternalCount & 0xffff0000) | (((m_memSizeAndExternalCount & 0xffff) + 1) & 0xffff);
		addReference();
	}
	void removeExternalReference() const
	{
		m_memSizeAndExternalCount = (m_memSizeAndExternalCount & 0xffff0000) | (((m_memSizeAndExternalCount & 0xffff) - 1) & 0xffff);
		removeReference();
	}
	mutable hkUint32 m_memSizeAndExternalCount;
	mutable hkInt32 m_count;
};

class hkDataClassImpl : public hkDataRefCounted
{
public:
	virtual hkDataWorld* getWorld() const = 0;
	virtual const char* getName() const = 0;
};

class hkDataObjectImpl : public hkDataRefCounted
{
public:
	virtual hkDataObject_Handle getHandle() const = 0;
	virtual const hkDataClassImpl* getClass() const = 0;
};

class hkDataArrayImpl : public hkDataRefCounted
{
public:
	virtual hkTypeManager::Type* getType() const = 0;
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
	virtual void setAll(const hkBool* a, int n);
	virtual void setAll(const char* a, int n);
	virtual void setAll(const hkInt8* a, int n);
	virtual void setAll(const hkUint8* a, int n);
	virtual void setAll(const hkInt16* a, int n);
	virtual void setAll(const hkUint16* a, int n);
	virtual void setAll(const hkInt32* a, int n);
	virtual void setAll(const hkUint32* a, int n);
	virtual void setAll(const hkInt64* a, int n);
	virtual void setAll(const hkUint64* a, int n);
	virtual void setAll(const hkReal* a, int n);
	virtual void setAll(const hkHalf* a, int n);
};

struct hkStridedBasicArray
{
	hkClassMember::Type m_type;
	int m_tupleSize;
	void* m_data;
	int m_size;
	int m_stride;
};

struct hkVariantDataUtil
{
	static void convertArray(const hkStridedBasicArray& src, const hkStridedBasicArray& dst);
};



class hkDataObject
{
public:
	typedef hkDataObject_Handle Handle;
	hkDataObject();
	hkDataObject(hkDataObjectImpl* impl);
	hkDataObject(const hkDataObject& o);
	~hkDataObject();
	Handle getHandle() const;
	hkDataObjectImpl* getImplementation() { return m_impl; }
	const hkDataObjectImpl* getImplementation() const { return m_impl; }
private:
	hkDataObjectImpl* m_impl;
};

inline hkDataObject::Handle hkDataObject::getHandle() const
{
	Handle h;
	h.p0 = 0;
	h.p1 = 0;
	return m_impl ? m_impl->getHandle() : h;
}

inline hkDataObject::hkDataObject()
	: m_impl(0)
{
}

inline hkDataObject::hkDataObject(hkDataObjectImpl* impl)
	: m_impl(impl)
{
	if (m_impl)
	{
		m_impl->addExternalReference();
	}
}

inline hkDataObject::hkDataObject(const hkDataObject& o)
	: m_impl(o.m_impl)
{
	if (m_impl)
	{
		m_impl->addExternalReference();
	}
}

inline hkDataObject::~hkDataObject()
{
	if (m_impl)
	{
		m_impl->removeExternalReference();
	}
}

class hkDataArray_Value
{
public:
	int asInt() const;
	hkInt64 asInt64() const;
	hkReal asReal() const;
	hkDataObject asObject() const;
	const hkReal* asVec(int nreal) const;
private:
	friend class hkDataArray;
	hkDataArray_Value(hkDataArrayImpl* impl, int index) : m_impl(impl), m_index(index) {}
	hkDataArrayImpl* m_impl;
	int m_index;
};

inline int hkDataArray_Value::asInt() const
{
	return m_impl->asInt(m_index);
}

inline hkInt64 hkDataArray_Value::asInt64() const
{
	return m_impl->asInt64(m_index);
}

inline hkReal hkDataArray_Value::asReal() const
{
	return m_impl->asReal(m_index);
}

inline const hkReal* hkDataArray_Value::asVec(int nreal) const
{
	return m_impl->asVec(m_index);
}

inline hkDataObject hkDataArray_Value::asObject() const
{
	return hkDataObject(m_impl->asObject(m_index));
}

class hkDataArray
{
public:
	explicit hkDataArray(hkDataArrayImpl* impl);
	~hkDataArray();
	int getSize() const;
	hkResult asStridedBasicArray(hkStridedBasicArray& arrOut) const;
	const hkDataArray_Value operator[](int index) const;
private:
	hkDataArrayImpl* m_impl;
};

inline int hkDataArray::getSize() const
{
	return m_impl->getSize();
}

inline hkResult hkDataArray::asStridedBasicArray(hkStridedBasicArray& arrOut) const
{
	return m_impl->asStridedBasicArray(arrOut);
}

inline const hkDataArray_Value hkDataArray::operator[](int index) const
{
	return hkDataArray_Value(m_impl, index);
}

unsigned int canFastCopy(hkClassMember::Type type); // canFastCopy (src: PDB 1.10.155 0x14193b3f0)

class hkDataObjectToNative
{
public:
	struct PointerInfo
	{
		hkDataObject_Handle m_handle;
		void* m_addr;
		hkBool m_isVariant;
		hkBool m_isOwning;
	};
	struct Alloc
	{
		void set(void* address, int bytes) { m_addr = address; m_size = bytes; }
		void* m_addr;
		int m_size;
	};
	struct DummyArray
	{
		void* data;
		int size;
		int capacity;
	};
	struct CopyInfoOut
	{
		void addPointer(const hkDataObject& sourceObject, void* addr, hkBool32 isOwning);
		void addVariant(const hkDataObject& sourceObject, hkVariant* addr, hkBool32 isOwning);
		void addAlloc(void* address, int size);
		hkArray<PointerInfo, hkContainerTempAllocator> pointersOut;
		hkArray<Alloc, hkContainerTempAllocator> allocs;
	};
	hkResult fillNativeMembers(void* dst, const hkDataObject& src, CopyInfoOut& infoOut);
protected:
	const hkClassNameRegistry* m_classReg;
	hkBool32 m_allocatedOnHeap;
	const hkClass* getMemberClassAndCheck(const hkClassMember& member, const hkDataObject& obj);
	template<typename ElemValue>
	hkResult fillNativeSimpleMember(void* address, hkClassMember::Type mtype, const ElemValue& value, const hkClass* structClass, hkBool32 isOwning, CopyInfoOut& copyInfoOut);
	hkResult copyIntoNativeArray(void* address, const hkClassMember& member, const hkDataArray& srcArray, CopyInfoOut& copyInfoOut);
};

// Q14: same-unit callee bodies, defined ahead of the target as in the original file
void hkDataObjectToNative::CopyInfoOut::addPointer(const hkDataObject& sourceObject, void* addr, hkBool32 isOwning)
{
	hkDataObject::Handle handle = sourceObject.getHandle();
	if (handle.p0 || handle.p1)
	{
		PointerInfo& info = pointersOut.expandOne();
		info.m_handle = handle;
		info.m_addr = addr;
		info.m_isVariant = false;
		info.m_isOwning = isOwning != 0;
	}
}

void hkDataObjectToNative::CopyInfoOut::addVariant(const hkDataObject& sourceObject, hkVariant* addr, hkBool32 isOwning)
{
	hkDataObject::Handle handle = sourceObject.getHandle();
	if (handle.p0 || handle.p1)
	{
		PointerInfo& info = pointersOut.expandOne();
		info.m_handle = handle;
		info.m_addr = addr;
		info.m_isVariant = true;
		info.m_isOwning = isOwning != 0;
	}
}

void hkDataObjectToNative::CopyInfoOut::addAlloc(void* address, int size)
{
	allocs.expandOne().set(address, size);
}

// Use the complete class check and member copy from their own units on Windows.
#if !defined(__clang__) || !defined(_WIN32)
// Q14: stand-in body (the declared data-object type attribute check is left out)
const hkClass* hkDataObjectToNative::getMemberClassAndCheck(const hkClassMember& member, const hkDataObject& obj)
{
	const hkDataObjectImpl* objImpl = obj.getImplementation();
	if (objImpl == nullptr)
	{
		return nullptr;
	}
	const hkClass* memberClass = member.getClass();
	const char* objClassName = objImpl->getClass()->getName();
	const hkClass* objClass = objClassName ? m_classReg->getClassByName(objClassName) : nullptr;
	if (memberClass == nullptr)
	{
		return objClass;
	}
	if (objClass == nullptr)
	{
		return nullptr;
	}
	if (hkString::strCmp(memberClass->getName(), objClassName) == 0)
	{
		return memberClass;
	}
	return memberClass->isSuperClass(*objClass) ? objClass : memberClass;
}

// Q14: stand-in body (the real one walks every member of the object's class)
hkResult hkDataObjectToNative::fillNativeMembers(void* dst, const hkDataObject& src, CopyInfoOut& infoOut)
{
	const hkDataObjectImpl* objImpl = src.getImplementation();
	if (objImpl == nullptr)
	{
		return HK_FAILURE;
	}
	const hkClass* klass = m_classReg->getClassByName(objImpl->getClass()->getName());
	if (klass == nullptr)
	{
		return HK_FAILURE;
	}
	infoOut.addAlloc(dst, klass->getObjectSize());
	return HK_SUCCESS;
}

#endif
// src: PC_PDB_2019 0x1419398b0
hkResult hkDataObjectToNative::copyIntoNativeArray(void* address, const hkClassMember& member, const hkDataArray& srcArray, CopyInfoOut& copyInfoOut)
{
	DummyArray nativeArray = { 0, -1, -1 };
	if (srcArray.getSize() == 0)
	{
		if (member.getType() == hkClassMember::TYPE_ARRAY)
		{
			nativeArray.capacity = hkArray<char>::DONT_DEALLOCATE_FLAG;
		}
		return HK_SUCCESS;
	}

	const hkClassMember::Type elementType = member.getSubType();
	const hkClassMember::TypeProperties& elementProps = hkClassMember::getClassMemberTypeProperties(elementType);

	{
		hkStridedBasicArray srcStrided;
		if (elementProps.m_size > 0 && canFastCopy(elementType) && srcArray.asStridedBasicArray(srcStrided) == HK_SUCCESS)
		{
			const int dstElemBytes = elementProps.m_size;

			nativeArray.size = srcStrided.m_size;

			int n = srcStrided.m_size * dstElemBytes;
			nativeArray.data = hkMemoryRouter::getInstance().heap().bufAlloc(n);
			nativeArray.capacity = n / dstElemBytes;

			hkStridedBasicArray dstStrided;
			dstStrided.m_type = elementType;
			dstStrided.m_size = srcStrided.m_size;
			dstStrided.m_stride = dstElemBytes;
			dstStrided.m_tupleSize = 1;
			dstStrided.m_data = nativeArray.data;

			switch (elementType)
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

			if (dstElemBytes > 0)
			{
				DummyArray& destArray = *static_cast<DummyArray*>(address);
				destArray.data = nativeArray.data;
				destArray.size = nativeArray.size;
				copyInfoOut.addAlloc(nativeArray.data, dstElemBytes * nativeArray.size);
			}
			if (member.getType() == hkClassMember::TYPE_ARRAY)
			{
				if (!m_allocatedOnHeap)
				{
					nativeArray.capacity |= hkArray<char>::DONT_DEALLOCATE_FLAG;
				}
				DummyArray& destArray = *static_cast<DummyArray*>(address);
				destArray.capacity = nativeArray.capacity;
			}
			return HK_SUCCESS;
		}
	}

	int elemBytes = 0;

	hkResult outcome = HK_SUCCESS;
	hkBool32 isOwning = member.getFlags().get(hkClassMember::NOT_OWNED) == 0;

	const int elemCount = srcArray.getSize();

	switch (member.getSubType())
	{
		case hkClassMember::TYPE_BOOL:
		{
			nativeArray.size = elemCount;
			nativeArray.capacity = nativeArray.size;
			nativeArray.data = hkMemHeapBufAlloc<hkBool>(nativeArray.capacity);
			elemBytes = sizeof(hkBool);

			for (int index = 0; index < elemCount; ++index)
			{
				int boolValue = srcArray[index].asInt();
				static_cast<hkBool*>(nativeArray.data)[index] = (boolValue != 0);
			}
			break;
		}
		case hkClassMember::TYPE_CHAR:
		{
			nativeArray.size = elemCount;
			nativeArray.capacity = nativeArray.size;
			nativeArray.data = hkMemHeapBufAlloc<char>(nativeArray.capacity);
			elemBytes = sizeof(char);
			for (int index = 0; index < elemCount; ++index)
			{
				static_cast<char*>(nativeArray.data)[index] = static_cast<char>(srcArray[index].asInt());
			}
			break;
		}
		case hkClassMember::TYPE_INT8:
		{
			nativeArray.size = elemCount;
			nativeArray.capacity = nativeArray.size;
			nativeArray.data = hkMemHeapBufAlloc<hkInt8>(nativeArray.capacity);
			elemBytes = sizeof(hkInt8);
			for (int index = 0; index < elemCount; ++index)
			{
				static_cast<hkInt8*>(nativeArray.data)[index] = static_cast<hkInt8>(srcArray[index].asInt());
			}
			break;
		}
		case hkClassMember::TYPE_UINT8:
		{
			nativeArray.size = elemCount;
			nativeArray.capacity = nativeArray.size;
			nativeArray.data = hkMemHeapBufAlloc<hkUint8>(nativeArray.capacity);
			elemBytes = sizeof(hkUint8);
			for (int index = 0; index < elemCount; ++index)
			{
				static_cast<hkUint8*>(nativeArray.data)[index] = static_cast<hkUint8>(srcArray[index].asInt());
			}
			break;
		}
		case hkClassMember::TYPE_INT16:
		{
			nativeArray.size = elemCount;
			nativeArray.capacity = nativeArray.size;
			nativeArray.data = hkMemHeapBufAlloc<hkInt16>(nativeArray.capacity);
			elemBytes = sizeof(hkInt16);
			for (int index = 0; index < elemCount; ++index)
			{
				static_cast<hkInt16*>(nativeArray.data)[index] = static_cast<hkInt16>(srcArray[index].asInt());
			}
			break;
		}
		case hkClassMember::TYPE_UINT16:
		{
			nativeArray.size = elemCount;
			nativeArray.capacity = nativeArray.size;
			nativeArray.data = hkMemHeapBufAlloc<hkUint16>(nativeArray.capacity);
			elemBytes = sizeof(hkUint16);
			for (int index = 0; index < elemCount; ++index)
			{
				static_cast<hkUint16*>(nativeArray.data)[index] = static_cast<hkUint16>(srcArray[index].asInt());
			}
			break;
		}
		case hkClassMember::TYPE_INT32:
		{
			nativeArray.size = elemCount;
			nativeArray.capacity = nativeArray.size;
			nativeArray.data = hkMemHeapBufAlloc<hkInt32>(nativeArray.capacity);
			elemBytes = sizeof(hkInt32);
			for (int index = 0; index < elemCount; ++index)
			{
				static_cast<hkInt32*>(nativeArray.data)[index] = static_cast<hkInt32>(srcArray[index].asInt());
			}
			break;
		}
		case hkClassMember::TYPE_UINT32:
		{
			nativeArray.size = elemCount;
			nativeArray.capacity = nativeArray.size;
			nativeArray.data = hkMemHeapBufAlloc<hkUint32>(nativeArray.capacity);
			elemBytes = sizeof(hkUint32);
			for (int index = 0; index < elemCount; ++index)
			{
				static_cast<hkUint32*>(nativeArray.data)[index] = static_cast<hkUint32>(srcArray[index].asInt());
			}
			break;
		}
		case hkClassMember::TYPE_INT64:
		{
			nativeArray.size = elemCount;
			nativeArray.capacity = nativeArray.size;
			nativeArray.data = hkMemHeapBufAlloc<hkInt64>(nativeArray.capacity);
			elemBytes = sizeof(hkInt64);
			for (int index = 0; index < elemCount; ++index)
			{
				static_cast<hkInt64*>(nativeArray.data)[index] = static_cast<hkInt64>(srcArray[index].asInt64());
			}
			break;
		}
		case hkClassMember::TYPE_UINT64:
		{
			nativeArray.size = elemCount;
			nativeArray.capacity = nativeArray.size;
			nativeArray.data = hkMemHeapBufAlloc<hkUint64>(nativeArray.capacity);
			elemBytes = sizeof(hkUint64);
			for (int index = 0; index < elemCount; ++index)
			{
				static_cast<hkUint64*>(nativeArray.data)[index] = static_cast<hkUint64>(srcArray[index].asInt64());
			}
			break;
		}
		case hkClassMember::TYPE_ULONG:
		{
			nativeArray.size = elemCount;
			nativeArray.capacity = nativeArray.size;
			nativeArray.data = hkMemHeapBufAlloc<hkUlong>(nativeArray.capacity);
			elemBytes = sizeof(hkUlong);
			for (int index = 0; index < elemCount; ++index)
			{
				static_cast<hkUlong*>(nativeArray.data)[index] = static_cast<hkUlong>(srcArray[index].asInt64());
			}
			break;
		}
		case hkClassMember::TYPE_REAL:
		{
			nativeArray.size = elemCount;
			nativeArray.capacity = nativeArray.size;
			nativeArray.data = hkMemHeapBufAlloc<hkReal>(nativeArray.capacity);
			elemBytes = sizeof(hkReal);
			for (int index = 0; index < elemCount; ++index)
			{
				static_cast<hkReal*>(nativeArray.data)[index] = srcArray[index].asReal();
			}
			break;
		}
		case hkClassMember::TYPE_HALF:
		{
			nativeArray.size = elemCount;
			nativeArray.capacity = nativeArray.size;
			nativeArray.data = hkMemHeapBufAlloc<hkHalf>(nativeArray.capacity);
			elemBytes = sizeof(hkHalf);
			for (int index = 0; index < elemCount; ++index)
			{
				static_cast<hkHalf*>(nativeArray.data)[index].setReal<false>(srcArray[index].asReal());
			}
			break;
		}
		case hkClassMember::TYPE_VECTOR4:
		{
			nativeArray.size = elemCount;
			nativeArray.capacity = nativeArray.size;
			nativeArray.data = hkMemHeapBufAlloc<hkVector4f>(nativeArray.capacity);
			elemBytes = sizeof(hkVector4f);
			hkString::memCpy(nativeArray.data, srcArray[0].asVec(4), nativeArray.size * elemBytes);
			break;
		}
		case hkClassMember::TYPE_QUATERNION:
		{
			nativeArray.size = elemCount;
			nativeArray.capacity = nativeArray.size;
			nativeArray.data = hkMemHeapBufAlloc<hkQuaternionf>(nativeArray.capacity);
			elemBytes = sizeof(hkQuaternionf);
			hkString::memCpy(nativeArray.data, srcArray[0].asVec(4), nativeArray.size * elemBytes);
			break;
		}
		case hkClassMember::TYPE_MATRIX3:
		{
			nativeArray.size = elemCount;
			nativeArray.capacity = nativeArray.size;
			nativeArray.data = hkMemHeapBufAlloc<hkMatrix3f>(nativeArray.capacity);
			elemBytes = sizeof(hkMatrix3f);
			hkString::memCpy(nativeArray.data, srcArray[0].asVec(12), nativeArray.size * elemBytes);
			break;
		}
		case hkClassMember::TYPE_ROTATION:
		{
			nativeArray.size = elemCount;
			nativeArray.capacity = nativeArray.size;
			nativeArray.data = hkMemHeapBufAlloc<hkRotationf>(nativeArray.capacity);
			elemBytes = sizeof(hkRotationf);
			hkString::memCpy(nativeArray.data, srcArray[0].asVec(12), nativeArray.size * elemBytes);
			break;
		}
		case hkClassMember::TYPE_QSTRANSFORM:
		{
			nativeArray.size = elemCount;
			nativeArray.capacity = nativeArray.size;
			nativeArray.data = hkMemHeapBufAlloc<hkQsTransformf>(nativeArray.capacity);
			elemBytes = sizeof(hkQsTransformf);
			hkString::memCpy(nativeArray.data, srcArray[0].asVec(12), nativeArray.size * elemBytes);
			break;
		}
		case hkClassMember::TYPE_MATRIX4:
		{
			nativeArray.size = elemCount;
			nativeArray.capacity = nativeArray.size;
			nativeArray.data = hkMemHeapBufAlloc<hkMatrix4f>(nativeArray.capacity);
			elemBytes = sizeof(hkMatrix4f);
			hkString::memCpy(nativeArray.data, srcArray[0].asVec(16), nativeArray.size * elemBytes);
			break;
		}
		case hkClassMember::TYPE_TRANSFORM:
		{
			nativeArray.size = elemCount;
			nativeArray.capacity = nativeArray.size;
			nativeArray.data = hkMemHeapBufAlloc<hkTransformf>(nativeArray.capacity);
			elemBytes = sizeof(hkTransformf);
			hkString::memCpy(nativeArray.data, srcArray[0].asVec(16), nativeArray.size * elemBytes);
			break;
		}
		case hkClassMember::TYPE_STRUCT:
		{
			if (const hkClass* elemClass = getMemberClassAndCheck(member, srcArray[0].asObject()))
			{
				nativeArray.size = elemCount;
				int totalBytes = nativeArray.size * elemClass->getObjectSize();
				nativeArray.data = hkMemHeapBufAlloc<char>(totalBytes);
				nativeArray.capacity = totalBytes / elemClass->getObjectSize();
				elemBytes = elemClass->getObjectSize();
				hkString::memSet(nativeArray.data, 0, srcArray.getSize() * elemClass->getObjectSize());
				for (int index = 0; index < elemCount && outcome == HK_SUCCESS; ++index)
				{
					void* elemAddress = hkAddByteOffset(nativeArray.data, index * elemClass->getObjectSize());
					outcome = fillNativeMembers(elemAddress, srcArray[index].asObject(), copyInfoOut);
				}
			}
			break;
		}
		case hkClassMember::TYPE_POINTER:
		{
			nativeArray.size = elemCount;
			nativeArray.capacity = nativeArray.size;
			nativeArray.data = hkMemHeapBufAlloc<void*>(nativeArray.capacity);
			elemBytes = sizeof(void*);
			hkString::memSet(nativeArray.data, 0, nativeArray.size * elemBytes);
			for (int index = 0; index < elemCount; ++index)
			{
				hkDataObject o = srcArray[index].asObject();
				copyInfoOut.addPointer(o, static_cast<void**>(nativeArray.data) + index, isOwning);
			}
			break;
		}
		case hkClassMember::TYPE_VARIANT:
		{
			nativeArray.size = elemCount;
			nativeArray.capacity = nativeArray.size;
			nativeArray.data = hkMemHeapBufAlloc<hkVariant>(nativeArray.capacity);
			elemBytes = sizeof(hkVariant);
			hkString::memSet(nativeArray.data, 0, nativeArray.size * elemBytes);
			for (int index = 0; index < elemCount; ++index)
			{
				hkDataObject o = srcArray[index].asObject();
				copyInfoOut.addVariant(o, static_cast<hkVariant*>(nativeArray.data) + index, isOwning);
			}
			break;
		}
		case hkClassMember::TYPE_CSTRING:
		{
			nativeArray.size = elemCount;
			nativeArray.capacity = nativeArray.size;
			nativeArray.data = hkMemHeapBufAlloc<char*>(nativeArray.capacity);
			elemBytes = sizeof(char*);
			for (int index = 0; index < elemCount && outcome == HK_SUCCESS; ++index)
			{
				// Q14: a named element value here (a temporary in the string-pointer loop) decides the frame slots
				const hkDataArray_Value value = srcArray[index];
				outcome = fillNativeSimpleMember(hkAddByteOffset(nativeArray.data, elemBytes * index), member.getSubType(), value, 0, isOwning, copyInfoOut);
			}
			break;
		}
		case hkClassMember::TYPE_STRINGPTR:
		{
			nativeArray.size = elemCount;
			nativeArray.capacity = nativeArray.size;
			nativeArray.data = hkMemHeapBufAlloc<hkStringPtr>(nativeArray.capacity);
			elemBytes = sizeof(hkStringPtr);
			for (int index = 0; index < elemCount && outcome == HK_SUCCESS; ++index)
			{
				outcome = fillNativeSimpleMember(hkAddByteOffset(nativeArray.data, elemBytes * index), member.getSubType(), srcArray[index], 0, isOwning, copyInfoOut);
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

	if (elemBytes > 0)
	{
		DummyArray& destArray = *static_cast<DummyArray*>(address);
		destArray.data = nativeArray.data;
		destArray.size = nativeArray.size;
		copyInfoOut.addAlloc(nativeArray.data, elemBytes * nativeArray.size);
	}
	if (member.getType() == hkClassMember::TYPE_ARRAY)
	{
		if (!m_allocatedOnHeap)
		{
			nativeArray.capacity |= hkArray<char>::DONT_DEALLOCATE_FLAG;
		}
		DummyArray& destArray = *static_cast<DummyArray*>(address);
		destArray.capacity = nativeArray.capacity;
	}
	return outcome;
}
