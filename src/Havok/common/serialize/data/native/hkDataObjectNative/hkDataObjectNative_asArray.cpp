#include "hkPlanarPrelude.h"

#include "havok_base.h"
#include <new>
#include "types/hkClass.h"
class hkClassMemberAccessor {
public:
  hkClassMemberAccessor(void *, const hkClassMember *);
  const hkClassMember &getClassMember() const;
  void *data;
  const hkClassMember *member;
};
extern void *hkClassMemberAccessor_getAddress(const hkClassMemberAccessor *);
struct NativeArray {
  void *data;
  int size;
};
struct HomogeneousArray {
  const hkClass *klass;
  NativeArray array;
};
struct RelativeArray {
  unsigned short size, offset;
};
class hkDataWorldNative {
public:
  struct VTable {
    void *preceding[25];
    void *(*getTypeFromMemberType)(hkDataWorldNative *, int, int,
                                   const hkClass *, int);
  };
  VTable *vtable;
};
class hkDataArrayImpl {
public:
  hkDataArrayImpl() : memSizeAndFlags(0xffff0000), refCount(0) {}
  virtual ~hkDataArrayImpl();
  unsigned memSizeAndFlags, refCount;
};
class hkDataArrayNative : public hkDataArrayImpl {
public:
  hkDataWorldNative *m_world;
  void *m_address;
  int m_size, m_stride;
  hkClassMember::Type m_type, m_subType;
  const hkClass *m_class;
  void *m_itemType;
  int m_tupleSize;
  NativeArray *m_array;
  static void *operator new(size_t n) {
    return hkMemoryRouter::getInstance().heap().blockAlloc(int(n));
  }
  hkDataArrayNative(hkDataWorldNative *world, void *address, int arraySize,
                    int elementStride, hkClassMember::Type type,
                    hkClassMember::Type subType, const hkClass *c,
                    int tupleCount, NativeArray *array)
      : m_world(world), m_address(address), m_size(arraySize),
        m_stride(elementStride), m_type(type), m_subType(subType), m_class(c),
        m_tupleSize(tupleCount), m_array(array) {
    m_itemType = world->vtable->getTypeFromMemberType(world, type, subType, c,
                                                      tupleCount);
  }
  virtual ~hkDataArrayNative();
};
struct _hkDataObject_MemberHandle;
class hkDataObjectNative {
public:
  char referenceState[8];
  void *m_object;
  const hkClass *m_class;
  hkDataWorldNative *m_world;
  virtual hkDataArrayImpl *asArray(const _hkDataObject_MemberHandle *);
};
// src: PC_PDB_2019 0x1417d9fa0
hkDataArrayImpl *
hkDataObjectNative::asArray(const _hkDataObject_MemberHandle *handle) {
  typedef hkClassMember M;
  const M &member = *reinterpret_cast<const M *>(handle);
  hkClassMemberAccessor acc(m_object, &member);
  void *address;
  int count, stride;
  M::Type type;
  const hkClass *klass;
  NativeArray *array = 0;
  switch (member.getType()) {
  case M::TYPE_HOMOGENEOUSARRAY: {
    HomogeneousArray *a =
        static_cast<HomogeneousArray *>(hkClassMemberAccessor_getAddress(&acc));
    array = &a->array;
    address = array->data;
    count = array->size;
    klass = static_cast<HomogeneousArray *>(hkClassMemberAccessor_getAddress(&acc))->klass;
    if (klass) {
      stride = klass->getObjectSize();
      type = M::TYPE_STRUCT;
    } else {
      type = M::TYPE_VOID;
      stride = 0;
    }
    break;
  }
  case M::TYPE_ARRAY:
  case M::TYPE_SIMPLEARRAY: {
    array = static_cast<NativeArray *>(hkClassMemberAccessor_getAddress(&acc));
    address = array->data;
    count = array->size;
    klass = member.getClass();
    type = member.getSubType();
    stride = M::getClassMemberTypeProperties(type).m_size;
    if (type == M::TYPE_VOID)
      return new hkDataArrayNative(m_world, 0, 0, 0, M::TYPE_VOID, M::TYPE_VOID,
                                   0, 0, 0);
    if (stride == -1)
      stride = klass->getObjectSize();
    break;
  }
  case M::TYPE_RELARRAY: {
    RelativeArray *a = static_cast<RelativeArray *>(hkClassMemberAccessor_getAddress(&acc));
    address = reinterpret_cast<char *>(a) + a->offset;
    count = a->size;
    klass = member.getClass();
    type = member.getSubType();
    stride = M::getClassMemberTypeProperties(type).m_size;
    if (type == M::TYPE_VOID)
      return new hkDataArrayNative(m_world, 0, 0, 0, M::TYPE_VOID, M::TYPE_VOID,
                                   0, 0, 0);
    if (stride == -1)
      stride = klass->getObjectSize();
    break;
  }
  case M::TYPE_BOOL:
  case M::TYPE_CHAR:
  case M::TYPE_INT8:
  case M::TYPE_UINT8:
  case M::TYPE_INT16:
  case M::TYPE_UINT16:
  case M::TYPE_INT32:
  case M::TYPE_UINT32:
  case M::TYPE_INT64:
  case M::TYPE_UINT64:
  case M::TYPE_REAL:
  case M::TYPE_VECTOR4:
  case M::TYPE_QUATERNION:
  case M::TYPE_MATRIX3:
  case M::TYPE_ROTATION:
  case M::TYPE_QSTRANSFORM:
  case M::TYPE_MATRIX4:
  case M::TYPE_TRANSFORM:
  case M::TYPE_POINTER:
  case M::TYPE_STRUCT:
  case M::TYPE_ULONG:
  case M::TYPE_HALF:
    address = hkClassMemberAccessor_getAddress(&acc);
    count = acc.getClassMember().getCstyleArraySize();
    type = member.getType();
    klass = member.getClass();
    stride = type == M::TYPE_STRUCT
                 ? klass->getObjectSize()
                 : M::getClassMemberTypeProperties(type).m_size;
    break;
  default:
    address = 0;
    count = 0;
    klass = 0;
    type = M::TYPE_VOID;
    stride = 0;
    break;
  }
  return new hkDataArrayNative(m_world, address, count, stride, type,
                               M::TYPE_VOID, klass, 0, array);
}
