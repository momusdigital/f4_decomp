// Functions of Havok/common/serialize/data/util/hkDataObjectToNative in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "shared/hkDataObject_Handle.h"
#include "types/hkClassNameRegistry.h"
#include "types/hkDataClassImpl.h"

// @f4 0x14193b780  Havok/common/serialize/data/util/hkDataObjectToNative.cpp:689
namespace ns_hkDataObjectToNative_fillNativeSimpleMember_hkDataArray_Value {
class hkDataWorld;
struct hkStridedBasicArray;
class hkTypeManager { public: struct Type; };

class hkDataRefCounted {
public:
    virtual ~hkDataRefCounted();
    union {
        hkUint32 m_memSizeAndExternalCount;
        struct { hkUint16 externalReferences, memorySize; };
    };
    int m_count;
};

class hkDataObjectImpl : public hkDataRefCounted {
public:
    virtual hkDataObject_Handle getHandle() const = 0;
};
class hkDataArrayImpl : public hkDataRefCounted {
public:
    virtual hkTypeManager::Type *getType() const = 0;
    virtual void clear() = 0;
    virtual void reserve(int) = 0;
    virtual void setSize(int) = 0;
    virtual int getSize() const = 0;
    virtual hkDataClassImpl *getClass() const = 0;
    virtual hkDataWorld *getWorld() const = 0;
    virtual hkResult asStridedBasicArray(hkStridedBasicArray &) = 0;
    virtual int getUnderlyingIntegerSize() const;
    virtual hkDataArrayImpl *swizzleObjectMember(const char *) const;
    virtual const hkReal *asVec(int) const;
    virtual void setVec(int, const hkReal *);
    virtual const char *asString(int) const;
    virtual void setString(int, const char *);
    virtual hkReal asReal(int) const;
    virtual void setReal(int, hkReal);
    virtual int asInt(int) const;
    virtual void setInt(int, int);
    virtual hkInt64 asInt64(int) const;
    virtual void setInt64(int, hkInt64);
    virtual hkDataObjectImpl *asObject(int) const;
};

class hkDataObject {
public:
  hkDataObject(const hkDataObject &other) : m_impl(other.m_impl) {
    if (m_impl) {
      ++m_impl->externalReferences;
      ++m_impl->m_count;
    }
  }
  explicit hkDataObject(hkDataObjectImpl *object) : m_impl(object) {
    if (object) {
      ++object->externalReferences;
      ++object->m_count;
    }
  }
  hkDataObject_Handle getHandle() const {
    hkDataObject_Handle nullHandle = {};
    return m_impl ? m_impl->getHandle() : nullHandle;
  }
  ~hkDataObject() {
    hkDataObjectImpl *object = m_impl;
    if (object) {
      --object->externalReferences;
      if (!--object->m_count)
        delete object;
    }
  }

private:
  hkDataObjectImpl *m_impl;
};

class hkDataArray_Value {
public:
    int asInt() const { return m_impl->asInt(m_index); }
    hkInt64 asInt64() const { return m_impl->asInt64(m_index); }
    hkReal asReal() const { return m_impl->asReal(m_index); }
    const char *asString() const { return m_impl->asString(m_index); }
    const hkReal *asVec() const { return m_impl->asVec(m_index); }
    hkDataObject asObject() const { return hkDataObject(m_impl->asObject(m_index)); }
private:
    hkDataArrayImpl *m_impl;
    int m_index;
};

class hkDataObjectToNative {
public:
  struct PointerInfo {
    hkDataObject_Handle m_handle;
    void *m_addr;
    hkBool m_isVariant, m_isOwning;
  };
  struct CopyInfoOut {
    hkArray<PointerInfo, hkContainerTempAllocator> pointersOut;
    void addAlloc(void *, int);
  };
  hkResult fillNativeMembers(void *, const hkDataObject &, CopyInfoOut &);

protected:
  const hkClassNameRegistry *m_classReg;
  hkBool32 m_allocatedOnHeap;
  template <class Value>
  hkResult fillNativeSimpleMember(void *, hkClassMember::Type, const Value &,
                                  const hkClass *, hkBool32, CopyInfoOut &);
};

// The patch list is the first argument to this member call.
// @f4-second-body 0x14193c920
void hkDataObjectToNative_CopyInfoOut_addPointer(hkDataObjectToNative::CopyInfoOut *infoOut,
                   const hkDataObject &object, void *address, hkBool32 owning) {
  hkDataObject_Handle handle = object.getHandle();
  if (handle.p0 || handle.p1) {
    hkDataObjectToNative::PointerInfo &patch = infoOut->pointersOut.expandOne();
    patch.m_handle = handle;
    patch.m_addr = address;
    patch.m_isOwning = owning != 0;
    patch.m_isVariant = false;
  }
}

// The patch list is the first argument to this member call.
// @f4-second-body 0x14193c9f0
void hkDataObjectToNative_CopyInfoOut_addVariant(hkDataObjectToNative::CopyInfoOut *infoOut,
                   const hkDataObject &object, hkVariant *address,
                   hkBool32 owning) {
  hkDataObject_Handle handle = object.getHandle();
  if (handle.p0 || handle.p1) {
    hkDataObjectToNative::PointerInfo &patch = infoOut->pointersOut.expandOne();
    patch.m_handle = handle;
    patch.m_addr = address;
    patch.m_isOwning = owning != 0;
    patch.m_isVariant = true;
  }
}

extern char *hkString_strDup(const char *src);

// src: PC_PDB_2019 0x14193b780
template <>
hkResult hkDataObjectToNative::fillNativeSimpleMember(void *address, hkClassMember::Type mtype,
    const hkDataArray_Value &value, const hkClass *structClass, hkBool32 owningReference, CopyInfoOut &copyInfoOut) {
    switch (mtype) {
    case hkClassMember::TYPE_BOOL:
        *static_cast<hkBool *>(address) = static_cast<int>(value.asInt()) != 0;
        break;
    case hkClassMember::TYPE_CHAR:
    case hkClassMember::TYPE_INT8:
    case hkClassMember::TYPE_UINT8:
        *static_cast<hkUint8 *>(address) = static_cast<hkUint8>(value.asInt());
        break;
    case hkClassMember::TYPE_INT16:
    case hkClassMember::TYPE_UINT16:
        *static_cast<hkUint16 *>(address) = static_cast<hkUint16>(value.asInt());
        break;
    case hkClassMember::TYPE_INT32:
    case hkClassMember::TYPE_UINT32:
        *static_cast<hkUint32 *>(address) = static_cast<hkUint32>(value.asInt());
        break;
    case hkClassMember::TYPE_ULONG:
    case hkClassMember::TYPE_INT64:
    case hkClassMember::TYPE_UINT64:
        *static_cast<hkInt64 *>(address) = value.asInt64();
        break;
    case hkClassMember::TYPE_REAL:
        *static_cast<hkReal *>(address) = value.asReal();
        break;
    case hkClassMember::TYPE_HALF:
        static_cast<hkHalf *>(address)->set<false>(value.asReal());
        break;
    case hkClassMember::TYPE_POINTER:
        if (structClass) {
            hkDataObjectToNative_CopyInfoOut_addPointer(&copyInfoOut, value.asObject(), address, owningReference);
        }
        break;
    case hkClassMember::TYPE_STRUCT:
        if (structClass) {
            if (fillNativeMembers(address, value.asObject(), copyInfoOut) == HK_FAILURE)
                return HK_FAILURE;
        }
        break;
    case hkClassMember::TYPE_VECTOR4:
    case hkClassMember::TYPE_QUATERNION:
        *static_cast<__m128 *>(address) = *reinterpret_cast<const __m128 *>(value.asVec());
        break;
    case hkClassMember::TYPE_MATRIX3:
    case hkClassMember::TYPE_ROTATION:
    case hkClassMember::TYPE_QSTRANSFORM: {
        const __m128 *vectors = reinterpret_cast<const __m128 *>(value.asVec());
        for (int row = 0; row < 3; ++row) static_cast<__m128 *>(address)[row] = vectors[row];
        break;
    }
    case hkClassMember::TYPE_MATRIX4:
    case hkClassMember::TYPE_TRANSFORM: {
        const __m128 *vectors = reinterpret_cast<const __m128 *>(value.asVec());
        for (int row = 0; row < 4; ++row) static_cast<__m128 *>(address)[row] = vectors[row];
        break;
    }
    case hkClassMember::TYPE_CSTRING: {
        if (m_allocatedOnHeap) return HK_FAILURE;
        char *copy = value.asString() ? hkString_strDup(value.asString()) : 0;
        if (copy) copyInfoOut.addAlloc(copy, -1);
        *static_cast<char **>(address) = copy;
        break;
    }
    case hkClassMember::TYPE_STRINGPTR: {
        char *copy = value.asString() ? hkString_strDup(value.asString()) : 0;
        if (copy) {
            if (!m_allocatedOnHeap) copyInfoOut.addAlloc(copy, -1);
            else copy += hkStringPtr::OWNED_FLAG;
        }
        *static_cast<char **>(address) = copy;
        break;
    }
    case hkClassMember::TYPE_VARIANT:
        if (m_allocatedOnHeap) return HK_FAILURE;
        {
            hkDataObjectToNative_CopyInfoOut_addVariant(&copyInfoOut, value.asObject(), static_cast<hkVariant *>(address), owningReference);
        }
        break;
    default:
        return HK_FAILURE;
    }
    return HK_SUCCESS;
}
}   // namespace ns_hkDataObjectToNative_fillNativeSimpleMember_hkDataArray_Value

// @f4 0x14193bc10  Havok/common/serialize/data/util/hkDataObjectToNative.cpp:689
namespace ns_hkDataObjectToNative_fillNativeSimpleMember_hkDataObject_Value {
class hkDataObjectImpl;
class hkDataClassImpl;
class hkClassNameRegistry;
class hkDataArrayImpl;
class hkDataObject_Value;
struct hkDataObject_MemberHandle;

class hkDataObjectImpl {
public:
  virtual ~hkDataObjectImpl();
  virtual hkDataObject_Handle getHandle() const = 0;
  virtual const hkDataClassImpl *getClass() const = 0;
  virtual hkDataObject_Value accessByName(const char *) = 0;
  virtual hkBool32 hasMember(const char *) const = 0;
  virtual int getMemberIterator() const = 0;
  virtual hkBool32 isValid(int) const = 0;
  virtual int getNextMember(int) const = 0;
  virtual const char *getMemberName(int) const = 0;
  virtual hkDataObject_Value getMemberValue(int) const = 0;
  virtual hkDataArrayImpl *asArray(const hkDataObject_MemberHandle *) = 0;
  virtual const char *asString(const hkDataObject_MemberHandle *) = 0;
  virtual hkInt64 asInt(const hkDataObject_MemberHandle *) = 0;
  virtual hkDataObjectImpl *asObject(const hkDataObject_MemberHandle *) = 0;
  virtual const hkReal *asVec(const hkDataObject_MemberHandle *, int) = 0;
  virtual hkReal asReal(const hkDataObject_MemberHandle *) = 0;
  hkUint16 externalReferences;
  hkUint16 memorySize;
  int m_count;
};

class hkDataObject {
public:
  hkDataObject(const hkDataObject &other) : m_impl(other.m_impl) {
    if (m_impl) {
      ++m_impl->externalReferences;
      ++m_impl->m_count;
    }
  }
  explicit hkDataObject(hkDataObjectImpl *object) : m_impl(object) {
    if (object) {
      ++object->externalReferences;
      ++object->m_count;
    }
  }
  hkDataObject_Handle getHandle() const {
    hkDataObject_Handle nullHandle = {};
    return m_impl ? m_impl->getHandle() : nullHandle;
  }
  ~hkDataObject() {
    hkDataObjectImpl *object = m_impl;
    if (object) {
      --object->externalReferences;
      if (!--object->m_count)
        delete object;
    }
  }

private:
  hkDataObjectImpl *m_impl;
};

class hkDataObject_Value {
public:
  hkInt64 asInt64() const { return m_impl->asInt(m_handle); }
  hkReal asReal() const { return m_impl->asReal(m_handle); }
  const char *asString() const { return m_impl->asString(m_handle); }
  const hkReal *asVec(int count) const {
    return m_impl->asVec(m_handle, count);
  }
  hkDataObject asObject() const {
    return hkDataObject(m_impl->asObject(m_handle));
  }

private:
  hkDataObjectImpl *m_impl;
  const hkDataObject_MemberHandle *m_handle;
};

class hkDataObjectToNative {
public:
  struct PointerInfo {
    hkDataObject_Handle m_handle;
    void *m_addr;
    hkBool m_isVariant, m_isOwning;
  };
  struct CopyInfoOut {
    hkArray<PointerInfo, hkContainerTempAllocator> pointersOut;
    void addAlloc(void *, int);
  };
  hkResult fillNativeMembers(void *, const hkDataObject &, CopyInfoOut &);

protected:
  const hkClassNameRegistry *m_classReg;
  hkBool32 m_allocatedOnHeap;
  template <class Value>
  hkResult fillNativeSimpleMember(void *, hkClassMember::Type, const Value &,
                                  const hkClass *, hkBool32, CopyInfoOut &);
};

// The patch list is the first argument to this member call.
// @f4-second-body 0x14193c920
void hkDataObjectToNative_CopyInfoOut_addPointer(hkDataObjectToNative::CopyInfoOut *infoOut,
                   const hkDataObject &object, void *address, hkBool32 owning) {
  hkDataObject_Handle handle = object.getHandle();
  if (handle.p0 || handle.p1) {
    hkDataObjectToNative::PointerInfo &patch = infoOut->pointersOut.expandOne();
    patch.m_handle = handle;
    patch.m_addr = address;
    patch.m_isOwning = owning != 0;
    patch.m_isVariant = false;
  }
}

// The patch list is the first argument to this member call.
// @f4-second-body 0x14193c9f0
void hkDataObjectToNative_CopyInfoOut_addVariant(hkDataObjectToNative::CopyInfoOut *infoOut,
                   const hkDataObject &object, hkVariant *address,
                   hkBool32 owning) {
  hkDataObject_Handle handle = object.getHandle();
  if (handle.p0 || handle.p1) {
    hkDataObjectToNative::PointerInfo &patch = infoOut->pointersOut.expandOne();
    patch.m_handle = handle;
    patch.m_addr = address;
    patch.m_isOwning = owning != 0;
    patch.m_isVariant = true;
  }
}

extern char *hkString_strDup(const char *src);

template <>
hkResult hkDataObjectToNative::fillNativeSimpleMember(
    void *address, hkClassMember::Type mtype,
    const hkDataObject_Value &value, const hkClass *structClass,
    hkBool32 owningReference, CopyInfoOut &copyInfoOut) {
  switch (mtype) {
  case hkClassMember::TYPE_BOOL:
    *static_cast<hkBool *>(address) = static_cast<int>(value.asInt64()) != 0;
    break;
  case hkClassMember::TYPE_CHAR:
  case hkClassMember::TYPE_INT8:
  case hkClassMember::TYPE_UINT8:
    *static_cast<hkUint8 *>(address) = static_cast<hkUint8>(value.asInt64());
    break;
  case hkClassMember::TYPE_INT16:
  case hkClassMember::TYPE_UINT16:
    *static_cast<hkUint16 *>(address) =
        static_cast<hkUint16>(value.asInt64());
    break;
  case hkClassMember::TYPE_INT32:
  case hkClassMember::TYPE_UINT32:
    *static_cast<hkUint32 *>(address) =
        static_cast<hkUint32>(value.asInt64());
    break;
  case hkClassMember::TYPE_ULONG:
  case hkClassMember::TYPE_INT64:
  case hkClassMember::TYPE_UINT64:
    *static_cast<hkInt64 *>(address) = value.asInt64();
    break;
  case hkClassMember::TYPE_REAL:
    *static_cast<hkReal *>(address) = value.asReal();
    break;
  case hkClassMember::TYPE_HALF:
    static_cast<hkHalf *>(address)->set<false>(value.asReal());
    break;
  case hkClassMember::TYPE_POINTER:
    if (structClass) {
      hkDataObjectToNative_CopyInfoOut_addPointer(&copyInfoOut, value.asObject(), address, owningReference);
    }
    break;
  case hkClassMember::TYPE_STRUCT:
    if (structClass) {
      if (fillNativeMembers(address, value.asObject(), copyInfoOut) ==
          HK_FAILURE)
        return HK_FAILURE;
    }
    break;
  case hkClassMember::TYPE_VECTOR4:
  case hkClassMember::TYPE_QUATERNION:
    *static_cast<__m128 *>(address) =
        *reinterpret_cast<const __m128 *>(value.asVec(4));
    break;
  case hkClassMember::TYPE_MATRIX3:
  case hkClassMember::TYPE_ROTATION:
  case hkClassMember::TYPE_QSTRANSFORM: {
    const __m128 *vectors =
        reinterpret_cast<const __m128 *>(value.asVec(12));
    for (int row = 0; row < 3; ++row)
      static_cast<__m128 *>(address)[row] = vectors[row];
    break;
  }
  case hkClassMember::TYPE_MATRIX4:
  case hkClassMember::TYPE_TRANSFORM: {
    const __m128 *vectors =
        reinterpret_cast<const __m128 *>(value.asVec(16));
    for (int row = 0; row < 4; ++row)
      static_cast<__m128 *>(address)[row] = vectors[row];
    break;
  }
  case hkClassMember::TYPE_CSTRING: {
    if (m_allocatedOnHeap)
      return HK_FAILURE;
    char *copy = value.asString() ? hkString_strDup(value.asString()) : 0;
    if (copy)
      copyInfoOut.addAlloc(copy, -1);
    *static_cast<char **>(address) = copy;
    break;
  }
  case hkClassMember::TYPE_STRINGPTR: {
    char *copy = value.asString() ? hkString_strDup(value.asString()) : 0;
    if (copy) {
      if (!m_allocatedOnHeap)
        copyInfoOut.addAlloc(copy, -1);
      else
        copy += hkStringPtr::OWNED_FLAG;
    }
    *static_cast<char **>(address) = copy;
    break;
  }
  case hkClassMember::TYPE_VARIANT:
    if (m_allocatedOnHeap)
      return HK_FAILURE;
    {
      hkDataObjectToNative_CopyInfoOut_addVariant(&copyInfoOut, value.asObject(),
                    static_cast<hkVariant *>(address), owningReference);
    }
    break;
  default:
    return HK_FAILURE;
  }
  return HK_SUCCESS;
}
}   // namespace ns_hkDataObjectToNative_fillNativeSimpleMember_hkDataObject_Value
