// Functions of Havok/behavior/behavior/variables/hkbVariableBindingSetUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <emmintrin.h>
#include <xmmintrin.h>
#include "shared/hkbVariableBounds.h"
#include "shared/hkbVariableValue.h"
#include "fields/hkbSyncVariableSetup.h"
#include "types/hkCriticalSection.h"
#include "types/hkbVariableValueSet.h"
#include "types/hkaMirroredSkeleton.h"

// @f4 0x1418d1690  Havok/behavior/behavior/variables/hkbVariableBindingSetUtils.cpp:24
void hkbSyncVariableSetup_setRootBehavior(uint64_t *self,int64_t rootBehavior)
{
  int64_t value1;

  *self = *(uint64_t *)(rootBehavior + 0x110);
  value1 = *(int64_t *)(rootBehavior + 200);
  if (value1 == 0) {
    self[6] = 0;
    *(uint32_t *)(self + 8) = 0;
    return;
  }
  self[6] = *(uint64_t *)(value1 + 0x50);
  *(uint32_t *)(self + 8) = *(uint32_t *)(value1 + 0x58);
  return;
}

// @f4 0x1418d16d0  Havok/behavior/behavior/variables/hkbVariableBindingSetUtils.cpp:41
void hkbSyncVariableSetup_setCurrentBehavior(int64_t self,int64_t currentBehavior)
{
  int64_t value1;

  *(uint64_t *)&((fields::hkbSyncVariableSetup *)self)->m_variableIdMap = *(uint64_t *)(currentBehavior + 0x178);
  *(uint64_t *)&((fields::hkbSyncVariableSetup *)self)->m_characterPropertyIdMap = *(uint64_t *)(currentBehavior + 0x188);
  value1 = *(int64_t *)(currentBehavior + 200);
  if (value1 == 0) {
    *(uint64_t *)&((fields::hkbSyncVariableSetup *)self)->m_variableInfos = 0;
    *(uint64_t *)&((fields::hkbSyncVariableSetup *)self)->m_characterPropertyInfos = 0;
    *(uint64_t *)(self + 0x38) = 0;
    return;
  }
  *(uint64_t *)&((fields::hkbSyncVariableSetup *)self)->m_variableInfos = *(uint64_t *)(value1 + 0x20);
  *(uint64_t *)&((fields::hkbSyncVariableSetup *)self)->m_characterPropertyInfos = *(uint64_t *)(value1 + 0x30);
  *(uint32_t *)&((fields::hkbSyncVariableSetup *)self)->m_numVariableInfos = *(uint32_t *)(value1 + 0x28);
  *(uint32_t *)&((fields::hkbSyncVariableSetup *)self)->m_numCharacterPropertyInfos = *(uint32_t *)(value1 + 0x38);
  return;
}

// @f4 0x1418d1730  Havok/behavior/behavior/variables/hkbVariableBindingSetUtils.cpp:63
namespace ns_hkbSyncVariableSetup_setCharacterSetup {
struct hkbVariableValueSet;
struct hkbVariableInfo;
class hkaSkeletonMapper;
class hkaSkeleton;
class hkbAnimationBindingSet;
class hkbSymbolIdMap;

template <typename T>
struct hkRefPtr {
    T* m_pntr;
};



class hkbCharacterData {
public:
    uint8_t pad00[0x90];
    hkbVariableValueSet* m_characterPropertyValues;
};

class hkbCharacterSetup : public hkReferencedObject {
public:
    hkArray<hkRefPtr<const hkaSkeletonMapper>> m_retargetingSkeletonMappers;
    hkRefPtr<const hkaSkeleton> m_animationSkeleton;
    hkRefPtr<const hkaSkeletonMapper> m_ragdollToAnimationSkeletonMapper;
    hkRefPtr<const hkaSkeletonMapper> m_animationToRagdollSkeletonMapper;
    hkRefPtr<hkbAnimationBindingSet> m_animationBindingSet;
    hkRefPtr<hkbCharacterData> m_data;
    hkRefPtr<const hkaSkeleton> m_unscaledAnimationSkeleton;
    hkRefPtr<hkaMirroredSkeleton> m_mirroredSkeleton;
    hkRefPtr<hkbSymbolIdMap> m_characterPropertyIdMap;
    hkCriticalSection* m_criticalSection;
};

struct hkbSyncVariableSetup {
    hkbVariableValueSet* m_variableValues;
    hkbVariableValueSet* m_characterPropertyValues;
    const int* m_variableIdMap;
    const int* m_characterPropertyIdMap;
    hkbVariableInfo* m_variableInfos;
    hkbVariableInfo* m_characterPropertyInfos;
    hkbVariableBounds* m_variableBounds;
    int m_numVariableInfos;
    int m_numCharacterPropertyInfos;
    int m_numMinMaxVariableValues;
    bool m_hasEnableChanged;

    void setCharacterSetup(hkbCharacterSetup const& characterSetup);
};

// src: PC_PDB_2019 0x1418d1730
void hkbSyncVariableSetup::setCharacterSetup(hkbCharacterSetup const& characterSetup) {
    if (!characterSetup.m_data.m_pntr) {
        m_characterPropertyValues = nullptr;
        return;
    }
    m_characterPropertyValues = characterSetup.m_data.m_pntr->m_characterPropertyValues;
}
}   // namespace ns_hkbSyncVariableSetup_setCharacterSetup

// @f4 0x1418d1750  Havok/behavior/behavior/variables/hkbVariableBindingSetUtils.cpp:72
namespace ns_hkbVariableBindingSetUtils_copyVariablesToMembersInternal {
class hkbBindable {
public:
  char m_pad[0x29];
  hkBool m_hasEnableChanged;
};

class hkbVariableValue {
public:
  int m_value;
  template <typename T> T get() const { return static_cast<T>(m_value); }
  template <typename T> void set(T v) { m_value = static_cast<int>(v); }
};

struct hkbVariableInfo {
  char m_pad[4];
  hkInt8 m_type;
  char m_pad2;
};

struct hkbVariableValueSet : public hkReferencedObject {
  hkArray<hkbVariableValue> m_wordVariableValues;
  hkArray<hkVector4f> m_quadVariableValues;
  hkArray<hkReferencedObject *> m_variantVariableValues;
  void setObject(int variableIndex, hkReferencedObject *obj) throw();
};

struct hkbSyncVariableSetup {
  hkbVariableValueSet *m_variableValues;
  hkbVariableValueSet *m_characterPropertyValues;
  const hkInt32 *m_variableIdMap;
  const hkInt32 *m_characterPropertyIdMap;
  hkbVariableInfo *m_variableInfos;
  hkbVariableInfo *m_characterPropertyInfos;
  hkbVariableBounds* m_variableBounds;
  int m_numVariableInfos;
  int m_numCharacterPropertyInfos;
  int m_numMinMaxVariableValues;
  bool m_hasEnableChanged;
};

struct hkbVariableBindingSet {
  struct Binding {
    void *m_memberPath;
    const hkClass *m_memberClass;
    hkInt32 m_offsetInObjectPlusOne;
    hkInt32 m_offsetInArrayPlusOne;
    hkInt32 m_rootVariableIndex;
    hkInt32 m_variableIndex;
    hkInt8 m_bitIndex;
    hkInt8 m_bindingType;
    hkUint8 m_memberType;
    hkInt8 m_variableType;
    hkUint8 m_flags;
  };
};

struct hkTypeInfoRegistry {
  virtual void slot0();
  virtual void slot1();
  virtual void getClassType();
  virtual void deleteThisReferencedObject();
  virtual void registerTypeInfo();
  virtual void finishLoadedObjectWithName(void *object, const char *name);
};
struct hkVtableClassRegistry {
  virtual void slot0();
  virtual void slot1();
  virtual void getClassType();
  virtual void deleteThisReferencedObject();
  virtual void registerVtable();
  virtual void getClassFromVtable();
  virtual const hkClass *getClassFromVirtualInstance(const void *object) const;
};
extern hkTypeInfoRegistry *hkSingleton_hkTypeInfoRegistry_s_instance;
extern hkVtableClassRegistry *hkSingleton_hkVtableClassRegistry_s_instance;

extern int hkClass_getObjectSize(const hkClass *self) throw();
extern const char *hkClass_getName(const hkClass *self) throw();
extern int hkString_strCmp(const char *a, const char *b) throw();
extern void hkString_memSet(void *dst, int c, int n) throw();
extern void hkReferencedObject_lockAll() throw();
extern void hkReferencedObject_unlockAll() throw();
extern bool hkbVariableBindingSetUtils_copyVariableToMemberInternal_bool(hkbSyncVariableSetup &syncVariableSetup, const hkbVariableBindingSet::Binding &b,
                          hkbVariableValue &value, int variableIndex, void *memberDataPtr, const bool reverse) throw();

class hkbVariableBindingSetUtils {
public:
  static void copyVariablesToMembersInternal(hkbSyncVariableSetup &syncVariableSetup,
                                             const hkbVariableBindingSet::Binding &b, const bool isBindingToEnable,
                                             hkbBindable *bindable, bool reverse);

private:
  static void *computeMemberDataPtr(const hkbVariableBindingSet::Binding &binding, hkbBindable *bindable) throw();
  template <typename VariableType>
  static bool copyVariableToMemberInternal(hkbSyncVariableSetup &syncVariableSetup,
                                           const hkbVariableBindingSet::Binding &b, hkbVariableValue &value,
                                           int variableIndex, void *memberDataPtr, const bool reverse) throw();
};

// src: PC_PDB_2019 0x1418d1750
void hkbVariableBindingSetUtils::copyVariablesToMembersInternal(hkbSyncVariableSetup &syncVariableSetup,
                                                                const hkbVariableBindingSet::Binding &b,
                                                                const bool isBindingToEnable, hkbBindable *bindable,
                                                                bool reverse) {
  hkbBindable *&bindableRef = bindable;

  int variableType;
  hkbVariableValueSet *variableValues;
  int variableIndex;
  if (b.m_bindingType == 0) {
    variableValues = syncVariableSetup.m_variableValues;
    variableIndex = syncVariableSetup.m_variableIdMap[b.m_variableIndex];
    variableType = syncVariableSetup.m_variableInfos[b.m_variableIndex].m_type;
  } else {
    if (reverse) {
      return;
    }
    variableIndex = syncVariableSetup.m_characterPropertyIdMap[b.m_variableIndex];
    variableValues = syncVariableSetup.m_characterPropertyValues;
    variableType = syncVariableSetup.m_characterPropertyInfos[b.m_variableIndex].m_type;
  }
  if (variableType == 5) {
    if (reverse) {
      return;
    }
  } else if (reverse != (b.m_flags & 1)) {
    return;
  }
  if (variableIndex == -1 || !variableValues) {
    return;
  }
  hkbVariableValue &value = variableValues->m_wordVariableValues[variableIndex];
  void *memberDataPtr = computeMemberDataPtr(b, bindableRef);
  bool changed = false;
  switch (variableType) {
  case 0:
    if (b.m_bitIndex == -1) {
      changed = hkbVariableBindingSetUtils_copyVariableToMemberInternal_bool(syncVariableSetup, b, value, variableIndex, memberDataPtr, reverse);
    } else {
      const int bit = 1 << b.m_bitIndex;
      const int memberType = b.m_memberType;
      int memberValue = 0;
      switch (memberType) {
      case 3: memberValue = *static_cast<hkInt8 *>(memberDataPtr); break;
      case 5: memberValue = *static_cast<hkInt16 *>(memberDataPtr); break;
      case 7: memberValue = *static_cast<hkInt32 *>(memberDataPtr); break;
      }
      if (reverse) {
        value.set<int>((memberValue & bit) != 0);
      } else {
        const bool bitValue = value.get<int>() != 0;
        const int newValue = (memberValue & ~bit) | (static_cast<int>(bitValue) << b.m_bitIndex);
        switch (memberType) {
        case 3: *static_cast<hkInt8 *>(memberDataPtr) = static_cast<hkInt8>(newValue); break;
        case 5: *static_cast<hkInt16 *>(memberDataPtr) = static_cast<hkInt16>(newValue); break;
        case 7: *static_cast<hkInt32 *>(memberDataPtr) = newValue; break;
        }
      }
    }
    break;
  case 1:
    changed = copyVariableToMemberInternal<signed char>(syncVariableSetup, b, value, variableIndex, memberDataPtr, reverse);
    break;
  case 2:
    changed = copyVariableToMemberInternal<short>(syncVariableSetup, b, value, variableIndex, memberDataPtr, reverse);
    break;
  case 3:
    changed = copyVariableToMemberInternal<int>(syncVariableSetup, b, value, variableIndex, memberDataPtr, reverse);
    break;
  case 4:
    changed = copyVariableToMemberInternal<float>(syncVariableSetup, b, value, variableIndex, memberDataPtr, reverse);
    break;
  case 5: {
    if (b.m_bindingType == 1) {
      hkReferencedObject_lockAll();
    }
    if (!variableValues->m_variantVariableValues[variableValues->m_wordVariableValues[variableIndex].m_value]) {
      const hkClass *memberClass = b.m_memberClass;
      const int size = hkClass_getObjectSize(memberClass);
      hkReferencedObject *newObject = reinterpret_cast<hkReferencedObject *>(hkMemHeapBlockAlloc<char>(size));
      hkString_memSet(newObject, 0, size);
      newObject->setMemorySizeFlagsAndReferenceCount(size, 1);
      hkTypeInfoRegistry *typeReg = hkSingleton_hkTypeInfoRegistry_s_instance;
      typeReg->finishLoadedObjectWithName(newObject, hkClass_getName(memberClass));

      variableValues->setObject(variableIndex, newObject);
      newObject->removeReference();
    }

    hkReferencedObject *object =
        variableValues->m_variantVariableValues[variableValues->m_wordVariableValues[variableIndex].m_value];
    hkVtableClassRegistry *reg = hkSingleton_hkVtableClassRegistry_s_instance;
    if (hkString_strCmp(hkClass_getName(reg->getClassFromVirtualInstance(object)), hkClass_getName(b.m_memberClass)) == 0) {

      hkReferencedObject **member = static_cast<hkReferencedObject **>(memberDataPtr);
      if (*member != object) {
        if (object) {
          object->addReference();
        }
        if (*member) {
          (*member)->removeReference();
        }
      }
      *member = object;
    }
    if (b.m_bindingType == 1) {
      hkReferencedObject_unlockAll();
    }
    break;
  }
  case 6:
  case 7:
  case 8:
    {
      if (reverse) {
        variableValues->m_quadVariableValues[value.m_value] = *static_cast<hkVector4f *>(memberDataPtr);
      } else {
        *static_cast<hkVector4f *>(memberDataPtr) = variableValues->m_quadVariableValues[value.m_value];
      }

    }
    break;
  }
  const bool enableChanged = isBindingToEnable && changed;
  bindableRef->m_hasEnableChanged = (bool)bindableRef->m_hasEnableChanged || enableChanged;
  syncVariableSetup.m_hasEnableChanged |= enableChanged;
}
}   // namespace ns_hkbVariableBindingSetUtils_copyVariablesToMembersInternal

// @f4 0x1418d1b40  Havok/behavior/behavior/variables/hkbVariableBindingSetUtils.cpp:366
namespace ns_hkbVariableBindingSetUtils_computeMemberDataPtr {
// src: PC_PDB_2019 0x1418d1b40
// hkbVariableBindingSetUtils::computeMemberDataPtr

class hkbBindable;

class hkbVariableBindingSet
{
public:
    struct Binding
    {
        void* m_memberPath;                 // 0x00
        const void* m_memberClass;          // 0x08
        int m_offsetInObjectPlusOne;        // 0x10
        int m_offsetInArrayPlusOne;         // 0x14
    };
};

class hkbVariableBindingSetUtils
{
private:
    static void* computeMemberDataPtr(const hkbVariableBindingSet::Binding& binding, hkbBindable* bindable);
};

void* hkbVariableBindingSetUtils::computeMemberDataPtr(const hkbVariableBindingSet::Binding& binding, hkbBindable* bindable)
{
    const int objectOffset = binding.m_offsetInObjectPlusOne - 1;
    const int arrayOffset = binding.m_offsetInArrayPlusOne - 1;
    char* object = reinterpret_cast<char*>(bindable) + objectOffset;
    if (binding.m_offsetInArrayPlusOne > 0)
        return reinterpret_cast<char*>(*reinterpret_cast<void**>(object)) + arrayOffset;
    return object;
}
}   // namespace ns_hkbVariableBindingSetUtils_computeMemberDataPtr

// @f4 0x1418d1b70  Havok/common/base/math/functions/sse/hkssemathfuncs.inl:889
bool hkMath_clamp_bool_bool_bool(bool x, bool mi, bool ma)
{
    if (x < mi)
        return mi;
    return x > ma ? ma : x;
}

// @f4 0x1418d1ba0  Havok/common/base/math/functions/sse/hkssemathfuncs.inl:889
uint8_t hkMath_clamp_signed_char_signed_char_signed_char(int8_t first, int8_t second, int8_t third)
{
    if (first < second)
        return second;
    return first > third ? third : first;
}

// @f4 0x1418d1bd0  Havok/common/base/math/functions/sse/hkssemathfuncs.inl:889
int hkMath_clamp_short_short_short(unsigned short apArg1, unsigned short apArg2, unsigned short apArg3)
{
    if ((short)apArg1 < (short)apArg2)
    {
        return apArg2;
    }
    return ((short)apArg1 > (short)apArg3 ? apArg3 : apArg1);
}

// @f4 0x1418d1bf0  Havok/common/base/math/functions/sse/hkssemathfuncs.inl:889
int hkMath_clamp_int_int_int_hkbVariableBindingSetUtils(int apArg1, int apArg2, int apArg3)
{
    if (apArg1 < apArg2)
    {
        return apArg2;
    }
    return (apArg1 > apArg3 ? apArg3 : apArg1);
}

// @f4 0x1418d1c10  Havok/behavior/behavior/variables/hkbVariableBindingSetUtils.inl:67
bool hkbVariableBindingSetUtils_checkIsFinite_signed_char()
{
    return true;
}

// @f4 0x1418d1c20  Havok/behavior/behavior/variables/hkbVariableBindingSetUtils.inl:67
namespace ns_hkbVariableBindingSetUtils_checkIsFinite_short {
// src: PC_PDB_2019 (hkbVariableBindingSetUtils), 1 byte
class hkbVariableBindingSetUtils {
private:
    template <class T>
    static bool checkIsFinite(T value)
    {
        return true;
    }
};

// The type check accepts every value.
// src: PC_PDB_2019 0x1418d1c20
template bool hkbVariableBindingSetUtils::checkIsFinite<short>(short value);
}   // namespace ns_hkbVariableBindingSetUtils_checkIsFinite_short

// @f4 0x1418d1c30  Havok/behavior/behavior/variables/hkbVariableBindingSetUtils.inl:67
namespace ns_hkbVariableBindingSetUtils_checkIsFinite_int {
// src: PC_PDB_2019 (hkbVariableBindingSetUtils), 1 byte
class hkbVariableBindingSetUtils {
private:
    template <class T>
    static bool checkIsFinite(T value)
    {
        return true;
    }
};

// The type check accepts every value.
// src: PC_PDB_2019 0x1418d1c30
template bool hkbVariableBindingSetUtils::checkIsFinite<bool>(bool value);
}   // namespace ns_hkbVariableBindingSetUtils_checkIsFinite_int

// @f4 0x1418d1c40  Havok/behavior/behavior/variables/hkbVariableBindingSetUtils.inl:73
namespace ns_hkbVariableBindingSetUtils_checkIsFinite_float {
class hkbVariableBindingSetUtils  // src: PC_PDB_2019 0x1418d1c40
{
    template <typename T>
    static bool checkIsFinite(T value);
};

template <>
bool hkbVariableBindingSetUtils::checkIsFinite<float>(float value)  // src: PC_PDB_2019 0x1418d1c40
{
    unsigned int bits = *(const unsigned int *)&value;
    return (bits & 0x7F800000u) != 0x7F800000u;
}
}   // namespace ns_hkbVariableBindingSetUtils_checkIsFinite_float

// @f4 0x1418d1c60  Havok/behavior/behavior/variables/hkbVariableBindingSetUtils.inl:67
bool hkbVariableBindingSetUtils_checkIsFinite_bool()
{
    return true;
}

// @f4 0x1418d1c70  Havok/behavior/behavior/variables/hkbVariableBindingSetUtils.cpp:394
namespace ns_hkbVariableBindingSetUtils_copyVariableToMemberInternal_signed_char {
struct hkBoolLite {
	char m_bool;
	hkBoolLite(bool b) : m_bool(b) {}
	operator int() const { return m_bool != 0; }
};
struct hkbVariableValue {
	int m_word;
	template <typename T> T get() const { return static_cast<T>(m_word); }
	template <typename T> void set(T v) { m_word = static_cast<int>(v); }
};
struct hkbVariableBounds { hkbVariableValue m_min; hkbVariableValue m_max; };
struct hkbSyncVariableSetup {
	char pad[0x30];
	hkbVariableBounds* m_bounds;
	char pad1[0x40 - 0x38];
	int m_boundsSize;
};
struct hkbVariableBindingSetBinding {
	char pad[0x22];
	unsigned char m_memberType;
};
enum { TYPE_BOOL = 1, TYPE_INT8 = 3, TYPE_UINT8 = 4, TYPE_INT16 = 5, TYPE_UINT16 = 6, TYPE_INT32 = 7, TYPE_UINT32 = 8, TYPE_REAL = 11 };

struct hkbVariableBindingSetUtils {
	template <typename VariableType, typename MemberType>
	static __forceinline void copy(hkbSyncVariableSetup& s, hkbVariableValue& value, int variableIndex, MemberType* memberDataPtr, const bool reverse)
	{
		if (reverse) {
			VariableType memberValue = static_cast<VariableType>(*memberDataPtr);
			if (s.m_bounds && variableIndex < s.m_boundsSize) {
				const hkbVariableBounds& bounds = s.m_bounds[variableIndex];
				memberValue = hkMath::clamp(memberValue, bounds.m_min.get<VariableType>(), bounds.m_max.get<VariableType>());
			}
			value.set<VariableType>(memberValue);
		} else {
			*memberDataPtr = static_cast<MemberType>(value.get<VariableType>());
		}
	}
	template <typename VariableType>
	static __forceinline bool copyBool(hkbVariableValue& value, int variableIndex, hkBoolLite* memberDataPtr, const bool reverse)
	{
		if (reverse) {
			VariableType memberValue = (static_cast<VariableType>(*memberDataPtr) != 0);
			value.set<VariableType>(memberValue);
			return false;
		}
		hkBoolLite oldValue = *memberDataPtr;
		*memberDataPtr = (value.get<VariableType>() != 0);
		return (oldValue != *memberDataPtr);
	}
	template <typename VariableType>
	static bool copyVariableToMemberInternal(hkbSyncVariableSetup& syncVariableSetup, const hkbVariableBindingSetBinding& b, hkbVariableValue& value, int variableIndex, void* memberDataPtr, const bool reverse);
};

// src: PC_PDB_2019 0x1418d1c70
template <>
bool hkbVariableBindingSetUtils::copyVariableToMemberInternal<signed char>(hkbSyncVariableSetup& syncVariableSetup, const hkbVariableBindingSetBinding& b, hkbVariableValue& value, int variableIndex, void* memberDataPtr, const bool reverse)
{
	switch (b.m_memberType) {
	case TYPE_BOOL:
		return copyBool<signed char>(value, variableIndex, (hkBoolLite*)memberDataPtr, reverse);
	case TYPE_INT8:
	case TYPE_UINT8:
		copy<signed char, unsigned char>(syncVariableSetup, value, variableIndex, (unsigned char*)memberDataPtr, reverse);
		break;
	case TYPE_INT16:
	case TYPE_UINT16:
		copy<signed char, unsigned short>(syncVariableSetup, value, variableIndex, (unsigned short*)memberDataPtr, reverse);
		break;
	case TYPE_INT32:
	case TYPE_UINT32:
		copy<signed char, unsigned int>(syncVariableSetup, value, variableIndex, (unsigned int*)memberDataPtr, reverse);
		break;
	case TYPE_REAL:
		copy<signed char, float>(syncVariableSetup, value, variableIndex, (float*)memberDataPtr, reverse);
		break;
	default:
		break;
	}
	return false;
}
}   // namespace ns_hkbVariableBindingSetUtils_copyVariableToMemberInternal_signed_char

// @f4 0x1418d1dc0  Havok/behavior/behavior/variables/hkbVariableBindingSetUtils.cpp:394
namespace ns_hkbVariableBindingSetUtils_copyVariableToMemberInternal_short {
class hkbVariableValue {
public:
  int m_value;
  template <typename T> T get() const { return static_cast<T>(m_value); }
  template <typename T> void set(T v) { m_value = v; }
};
struct hkbVariableBounds { hkbVariableValue m_min, m_max; };
struct hkbSyncVariableSetup {
  char pad[0x30];
  hkbVariableBounds *m_variableBounds;
  char pad1[0x40 - 0x38];
  int m_numMinMaxVariableValues;
};
struct hkbVariableBindingSet {
  struct Binding {
    char pad[0x22];
    unsigned char m_memberType;
  };
};
class hkbVariableBindingSetUtils {
public:
  template <typename VariableType>
  static bool copyVariableToMemberInternal(hkbSyncVariableSetup &syncVariableSetup,
                                           const hkbVariableBindingSet::Binding &b, hkbVariableValue &value,
                                           int variableIndex, void *memberDataPtr, const bool reverse);

  template <typename VariableType, typename MemberType> class VariableToMemberCopier {
  public:
    static __forceinline void copy(hkbSyncVariableSetup &syncVariableSetup, hkbVariableValue &value,
                                   int variableIndex, MemberType *memberDataPtr, const bool reverse) {
      if (reverse) {
        VariableType memberValue = static_cast<VariableType>(*memberDataPtr);
        if (syncVariableSetup.m_variableBounds && variableIndex < syncVariableSetup.m_numMinMaxVariableValues) {
          const hkbVariableBounds &bounds = syncVariableSetup.m_variableBounds[variableIndex];
          memberValue = hkMath::clamp(memberValue, bounds.m_min.get<VariableType>(), bounds.m_max.get<VariableType>());
        }
        value.set<VariableType>(memberValue);
      } else {
        *memberDataPtr = static_cast<MemberType>(value.get<VariableType>());
      }
    }
  };
  template <typename VariableType> class VariableToMemberCopier<VariableType, hkBool> {
  public:
    static __forceinline bool copy(hkbVariableValue &value, int variableIndex, hkBool *memberDataPtr,
                                   const bool reverse) {
      if (reverse) {
        VariableType memberValue = (static_cast<VariableType>(*memberDataPtr) != 0);
        value.set<VariableType>(memberValue);
        return false;
      } else {
        hkBool oldValue = *memberDataPtr;
        *memberDataPtr = (value.get<VariableType>() != 0);
        return (oldValue != *memberDataPtr);
      }
    }
  };
};

// src: PC_PDB_2019 0x1418d1dc0
template <>
bool hkbVariableBindingSetUtils::copyVariableToMemberInternal<short>(hkbSyncVariableSetup &syncVariableSetup,
                                                                    const hkbVariableBindingSet::Binding &b,
                                                                    hkbVariableValue &value, int variableIndex,
                                                                    void *memberDataPtr, const bool reverse) {
  switch (b.m_memberType) {
  case 1:
    return VariableToMemberCopier<short, hkBool>::copy(value, variableIndex, static_cast<hkBool *>(memberDataPtr), reverse);
  case 3:
  case 4:
    VariableToMemberCopier<short, signed char>::copy(syncVariableSetup, value, variableIndex, static_cast<signed char *>(memberDataPtr), reverse);
    break;
  case 5:
  case 6:
    VariableToMemberCopier<short, short>::copy(syncVariableSetup, value, variableIndex, static_cast<short *>(memberDataPtr), reverse);
    break;
  case 7:
  case 8:
    VariableToMemberCopier<short, int>::copy(syncVariableSetup, value, variableIndex, static_cast<int *>(memberDataPtr), reverse);
    break;
  case 11:
    VariableToMemberCopier<short, float>::copy(syncVariableSetup, value, variableIndex, static_cast<float *>(memberDataPtr), reverse);
    break;
  default:
    break;
  }
  return false;
}
}   // namespace ns_hkbVariableBindingSetUtils_copyVariableToMemberInternal_short

// @f4 0x1418d1f20  Havok/behavior/behavior/variables/hkbVariableBindingSetUtils.cpp:394
namespace ns_hkbVariableBindingSetUtils_copyVariableToMemberInternal_int {
class hkbVariableValue {
public:
  int m_value;
  template <typename T> T get() const { return static_cast<T>(m_value); }
  template <typename T> void set(T v) { m_value = v; }
};
struct hkbVariableBounds { hkbVariableValue m_min, m_max; };
struct hkbSyncVariableSetup {
  char pad[0x30];
  hkbVariableBounds *m_variableBounds;
  char pad1[0x40 - 0x38];
  int m_numMinMaxVariableValues;
};
struct hkbVariableBindingSet {
  struct Binding {
    char pad[0x22];
    unsigned char m_memberType;
  };
};
class hkbVariableBindingSetUtils {
public:
  template <typename VariableType>
  static bool copyVariableToMemberInternal(hkbSyncVariableSetup &syncVariableSetup,
                                           const hkbVariableBindingSet::Binding &b, hkbVariableValue &value,
                                           int variableIndex, void *memberDataPtr, const bool reverse);

  template <typename VariableType, typename MemberType> class VariableToMemberCopier {
  public:
    static __forceinline void copy(hkbSyncVariableSetup &syncVariableSetup, hkbVariableValue &value,
                                   int variableIndex, MemberType *memberDataPtr, const bool reverse) {
      if (reverse) {
        VariableType memberValue = static_cast<VariableType>(*memberDataPtr);
        if (syncVariableSetup.m_variableBounds && variableIndex < syncVariableSetup.m_numMinMaxVariableValues) {
          const hkbVariableBounds &bounds = syncVariableSetup.m_variableBounds[variableIndex];
          memberValue = hkMath::clamp(memberValue, bounds.m_min.get<VariableType>(), bounds.m_max.get<VariableType>());
        }
        value.set<VariableType>(memberValue);
      } else {
        *memberDataPtr = static_cast<MemberType>(value.get<VariableType>());
      }
    }
  };
  template <typename VariableType> class VariableToMemberCopier<VariableType, hkBool> {
  public:
    static __forceinline bool copy(hkbVariableValue &value, int variableIndex, hkBool *memberDataPtr,
                                   const bool reverse) {
      if (reverse) {
        VariableType memberValue = (static_cast<VariableType>(*memberDataPtr) != 0);
        value.set<VariableType>(memberValue);
        return false;
      } else {
        hkBool oldValue = *memberDataPtr;
        *memberDataPtr = (value.get<VariableType>() != 0);
        return (oldValue != *memberDataPtr);
      }
    }
  };
};

// src: PC_PDB_2019 0x1418d1f20
template <>
bool hkbVariableBindingSetUtils::copyVariableToMemberInternal<int>(hkbSyncVariableSetup &syncVariableSetup,
                                                                    const hkbVariableBindingSet::Binding &b,
                                                                    hkbVariableValue &value, int variableIndex,
                                                                    void *memberDataPtr, const bool reverse) {
  switch (b.m_memberType) {
  case 1:
    return VariableToMemberCopier<int, hkBool>::copy(value, variableIndex, static_cast<hkBool *>(memberDataPtr), reverse);
  case 3:
  case 4:
    VariableToMemberCopier<int, signed char>::copy(syncVariableSetup, value, variableIndex, static_cast<signed char *>(memberDataPtr), reverse);
    break;
  case 5:
  case 6:
    VariableToMemberCopier<int, short>::copy(syncVariableSetup, value, variableIndex, static_cast<short *>(memberDataPtr), reverse);
    break;
  case 7:
  case 8:
    VariableToMemberCopier<int, int>::copy(syncVariableSetup, value, variableIndex, static_cast<int *>(memberDataPtr), reverse);
    break;
  case 11:
    VariableToMemberCopier<int, float>::copy(syncVariableSetup, value, variableIndex, static_cast<float *>(memberDataPtr), reverse);
    break;
  default:
    break;
  }
  return false;
}
}   // namespace ns_hkbVariableBindingSetUtils_copyVariableToMemberInternal_int

// @f4 0x1418d2460  Havok/behavior/behavior/variables/hkbVariableValue.inl:11
namespace ns_hkbVariableValue_get_signed_char {
// src: PC_PDB_2019 0x1418d2460  hkbVariableValue::get<short>
struct hkbVariableValue
{
    uint8_t value;            // 0x00
    unsigned short get() const;
};

unsigned short hkbVariableValue::get() const
{
    return value;
}
}   // namespace ns_hkbVariableValue_get_signed_char

// @f4 0x1418d2470  Havok/behavior/behavior/variables/hkbVariableValue.inl:11
namespace ns_hkbVariableValue_get_short {
// src: PC_PDB_2019 0x1418d2470  hkbVariableValue::get<short>
struct hkbVariableValue
{
    uint16_t value;           // 0x00
    unsigned short get() const;
};

unsigned short hkbVariableValue::get() const
{
    return value;
}
}   // namespace ns_hkbVariableValue_get_short

// @f4 0x1418d2480  Havok/behavior/behavior/variables/hkbVariableValue.inl:57
namespace ns_hkbVariableValue_set_signed_char {
class hkbVariableValue { public: int value; template<class T> void set(T input); };
// src: PC_PDB_2019 0x1418d2480
template<> void hkbVariableValue::set<short>(short input) { value = static_cast<signed char>(input); }
}   // namespace ns_hkbVariableValue_set_signed_char

// @f4 0x1418d2490  Havok/behavior/behavior/variables/hkbVariableValue.inl:57
struct Obj { int f; void hkbVariableValue_set_short(short v); };
void Obj::hkbVariableValue_set_short(short v) { f = v; }

// @f4 0x1418d24a0  Havok/behavior/behavior/variables/hkbVariableValueSet.inl:85
namespace ns_hkbVariableValueSet_accessObject {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)


struct hkbVariableValueSet
{
    uint8_t unknown000[0x10];
    int32_t* m_wordVariableValues_m_data;
    uint8_t unknown018[0x18];
    hkRefVariant* m_variantVariableValues_m_data;
    hkRefVariant& accessObject(int index);
};

hkRefVariant& hkbVariableValueSet::accessObject(int variableIndex)
{
    int32_t* values = m_wordVariableValues_m_data;
    uint64_t offset = (uint64_t)(int64_t)values[variableIndex];
    return m_variantVariableValues_m_data[offset];
}
}   // namespace ns_hkbVariableValueSet_accessObject

// @f4 0x1418d24c0  Havok/common/base/types/hkBaseTypes.h:806
namespace ns_hkFlags_anyIsSet {
// Havok flag word over an enum, stored in a storage type.
template <class BITS, class STORAGE>
class hkFlags
{
public:
    unsigned int anyIsSet(STORAGE mask) const;

    STORAGE m_storage;
};

class hkbVariableBindingSet
{
public:
    struct Binding
    {
        enum InternalBindingFlags
        {
            FLAG_NONE = 0
        };
    };
};

// src: PC_PDB_2019 0x1418d24c0
// Nonzero when any bit of mask is set.
template <>
unsigned int hkFlags<hkbVariableBindingSet::Binding::InternalBindingFlags, signed char>::anyIsSet(signed char mask) const
{
    return m_storage & mask;
}
}   // namespace ns_hkFlags_anyIsSet

// @f4 0x1418d24d0  Havok/common/base/container/array/hkarray.inl:468
namespace ns_hkArrayBase_hkbVariableBounds_begin {
// src: PC_PDB_2019 0x1418d24d0  hkbVariableBindingSetUtils::MemberTypeToVariableTypeConverter
struct hkbVariableBindingSetUtils
{
    void* ptr;                // 0x00
    void* getPtr() const;
};

void* hkbVariableBindingSetUtils::getPtr() const
{
    return ptr;
}
}   // namespace ns_hkArrayBase_hkbVariableBounds_begin

// @f4 0x1418d24e0  Havok/common/base/container/array/hkarray.inl:468
namespace ns_hkArrayBase_hkbVariableInfo_begin {
// src: PC_PDB_2019 0x1418d24e0  hkbVariableInfo* hkArrayBase<hkbVariableInfo>::begin()
struct hkArrayBase_hkbVariableInfo_begin
{
    void* ptr;                // 0x00
    void* getPtr() const;
};

void* hkArrayBase_hkbVariableInfo_begin::getPtr() const
{
    return ptr;
}
}   // namespace ns_hkArrayBase_hkbVariableInfo_begin

// @f4 0x1418d24f0  Havok/behavior/behavior/variables/hkbVariableBindingSetUtils.inl:79
namespace ns_hkbVariableBindingSetUtils_MemberTypeToVariableTypeConverter_convert_signed {
// src: PC_PDB_2019 0x1418d24f0  static signed char hkbVariableBindingSetUtils::MemberTypeToVariableTypeConverter<signed char,int>::convert(int* member)
struct hkbVariableBindingSetUtils_MemberTypeToVariableTypeConverter_convert_signed
{
    uint8_t value;            // 0x00
    unsigned int get() const;
};

unsigned int hkbVariableBindingSetUtils_MemberTypeToVariableTypeConverter_convert_signed::get() const
{
    return value;
}
}   // namespace ns_hkbVariableBindingSetUtils_MemberTypeToVariableTypeConverter_convert_signed

// @f4 0x1418d2500  Havok/behavior/behavior/variables/hkbVariableBindingSetUtils.inl:79
namespace ns_hkbVariableBindingSetUtils_MemberTypeToVariableTypeConverter_convert_signed_char_short {
// src: PC_PDB_2019 0x1418d2500  static signed char hkbVariableBindingSetUtils::MemberTypeToVariableTypeConverter<signed char,short>::convert(short* member)
struct hkbVariableBindingSetUtils_MemberTypeToVariableTypeConverter_convert_signed_char_short
{
    uint8_t value;            // 0x00
    unsigned int get() const;
};

unsigned int hkbVariableBindingSetUtils_MemberTypeToVariableTypeConverter_convert_signed_char_short::get() const
{
    return value;
}
}   // namespace ns_hkbVariableBindingSetUtils_MemberTypeToVariableTypeConverter_convert_signed_char_short

// @f4 0x1418d2510  Havok/behavior/behavior/variables/hkbVariableBindingSetUtils.inl:79
namespace ns_hkbVariableBindingSetUtils_MemberTypeToVariableTypeConverter_convert_signed_char_int {
// src: PC_PDB_2019 0x1418d2510  static short hkbVariableBindingSetUtils::MemberTypeToVariableTypeConverter<short,signed char>::convert(signed char* member)
struct hkbVariableBindingSetUtils_MemberTypeToVariableTypeConverter_convert_signed_int
{
    uint8_t value;            // 0x00
    unsigned int get() const;
};

unsigned int hkbVariableBindingSetUtils_MemberTypeToVariableTypeConverter_convert_signed_int::get() const
{
    return value;
}
}   // namespace ns_hkbVariableBindingSetUtils_MemberTypeToVariableTypeConverter_convert_signed_char_int

// @f4 0x1418d2520  Havok/behavior/behavior/variables/hkbVariableBindingSetUtils.inl:79
signed char hkbVariableBindingSetUtils_MemberTypeToVariableTypeConverter_convert_signed_char_float(float* m) { return (signed char)*m; }

// @f4 0x1418d2530  Havok/behavior/behavior/variables/hkbVariableBindingSetUtils.inl:79
namespace ns_hkbVariableBindingSetUtils_MemberTypeToVariableTypeConverter_convert_short_signed {
// src: PC_PDB_2019 0x1418d2530  static short hkbVariableBindingSetUtils::MemberTypeToVariableTypeConverter<short,int>::convert(int* member)
struct hkbVariableBindingSetUtils_MemberTypeToVariableTypeConverter_convert_short_signed
{
    int8_t value;             // 0x00
    int get() const;
};

int hkbVariableBindingSetUtils_MemberTypeToVariableTypeConverter_convert_short_signed::get() const
{
    return value;
}
}   // namespace ns_hkbVariableBindingSetUtils_MemberTypeToVariableTypeConverter_convert_short_signed

// @f4 0x1418d2540  Havok/behavior/behavior/variables/hkbVariableBindingSetUtils.inl:79
namespace ns_hkbVariableBindingSetUtils_MemberTypeToVariableTypeConverter_convert_short {
// src: PC_PDB_2019 0x1418d2540  static short hkbVariableBindingSetUtils::MemberTypeToVariableTypeConverter<short,short>::convert(short* member)
struct hkbVariableBindingSetUtils_MemberTypeToVariableTypeConverter_convert_short
{
    uint16_t value;           // 0x00
    unsigned int get() const;
};

unsigned int hkbVariableBindingSetUtils_MemberTypeToVariableTypeConverter_convert_short::get() const
{
    return value;
}
}   // namespace ns_hkbVariableBindingSetUtils_MemberTypeToVariableTypeConverter_convert_short

// @f4 0x1418d2550  Havok/behavior/behavior/variables/hkbVariableBindingSetUtils.inl:79
namespace ns_hkbVariableBindingSetUtils_MemberTypeToVariableTypeConverter_convert_short_int {
// src: PC_PDB_2019 0x1418d2550  static int hkbVariableBindingSetUtils::MemberTypeToVariableTypeConverter<int,signed char>::convert(signed char* member)
struct hkbVariableBindingSetUtils_MemberTypeToVariableTypeConverter_convert_short_int
{
    uint16_t value;           // 0x00
    unsigned int get() const;
};

unsigned int hkbVariableBindingSetUtils_MemberTypeToVariableTypeConverter_convert_short_int::get() const
{
    return value;
}
}   // namespace ns_hkbVariableBindingSetUtils_MemberTypeToVariableTypeConverter_convert_short_int

// @f4 0x1418d2560  Havok/behavior/behavior/variables/hkbVariableBindingSetUtils.inl:79
signed char hkbVariableBindingSetUtils_MemberTypeToVariableTypeConverter_convert_short_float(float* m) { return (signed char)*m; }

// @f4 0x1418d2570  Havok/behavior/behavior/variables/hkbVariableBindingSetUtils.inl:79
namespace ns_hkbVariableBindingSetUtils_MemberTypeToVariableTypeConverter_convert_int_signed {
// src: PC_PDB_2019 0x1418d2570  static int hkbVariableBindingSetUtils::MemberTypeToVariableTypeConverter<int,short>::convert(short* member)
struct hkbVariableBindingSetUtils_MemberTypeToVariableTypeConverter_convert_int_signed
{
    int8_t value;             // 0x00
    int get() const;
};

int hkbVariableBindingSetUtils_MemberTypeToVariableTypeConverter_convert_int_signed::get() const
{
    return value;
}
}   // namespace ns_hkbVariableBindingSetUtils_MemberTypeToVariableTypeConverter_convert_int_signed

// @f4 0x1418d2580  Havok/behavior/behavior/variables/hkbVariableBindingSetUtils.inl:79
namespace ns_hkbVariableBindingSetUtils_MemberTypeToVariableTypeConverter_convert_int_short {
// src: PC_PDB_2019 0x1418d2580  static int hkbVariableBindingSetUtils::MemberTypeToVariableTypeConverter<int,short>::convert(short* member)
struct hkbVariableBindingSetUtils_MemberTypeToVariableTypeConverter_convert_int_short
{
    int16_t value;            // 0x00
    int get() const;
};

int hkbVariableBindingSetUtils_MemberTypeToVariableTypeConverter_convert_int_short::get() const
{
    return value;
}
}   // namespace ns_hkbVariableBindingSetUtils_MemberTypeToVariableTypeConverter_convert_int_short

// @f4 0x1418d2590  Havok/behavior/behavior/variables/hkbVariableBindingSetUtils.inl:79
namespace ns_hkbVariableBindingSetUtils_MemberTypeToVariableTypeConverter_convert_int {
// src: PC_PDB_2019 (hkbVariableBindingSetUtils), 1 byte
class hkbVariableBindingSetUtils {
public:
    // src: PC_PDB_2019 (MemberTypeToVariableTypeConverter<MemberType,VariableType>)
    template <class MemberType, class VariableType>
    class MemberTypeToVariableTypeConverter {
    public:
        static VariableType convert(MemberType* member)
        {
            return *member;
        }
    };
};

typedef hkbVariableBindingSetUtils::MemberTypeToVariableTypeConverter<int, int> IntToIntConverter;

// Taking the address emits the conversion out of line.
// src: PC_PDB_2019 0x1418d2590
int (*g_pfnConvertIntToInt)(int*) = &IntToIntConverter::convert;
}   // namespace ns_hkbVariableBindingSetUtils_MemberTypeToVariableTypeConverter_convert_int

// @f4 0x1418d25a0  Havok/behavior/behavior/variables/hkbVariableBindingSetUtils.inl:79
signed char hkbVariableBindingSetUtils_MemberTypeToVariableTypeConverter_convert_int_float(float* m) { return (signed char)*m; }

// @f4 0x1418d25b0  Havok/behavior/behavior/variables/hkbVariableBindingSetUtils.inl:79
float hkbVariableBindingSetUtils_MemberTypeToVariableTypeConverter_convert_float_signed(const int8_t* value)
{
    return (float)*value;
}

// @f4 0x1418d25c0  Havok/behavior/behavior/variables/hkbVariableBindingSetUtils.inl:79
float hkbVariableBindingSetUtils_MemberTypeToVariableTypeConverter_convert_float_short(const int16_t* value)
{
    return (float)*value;
}

// @f4 0x1418d25d0  Havok/behavior/behavior/variables/hkbVariableBindingSetUtils.inl:79
// Converts the int the pointer refers to into the low lane of a float vector.
__m128 hkbVariableBindingSetUtils_MemberTypeToVariableTypeConverter_convert_float_int(const int* value)
{
    return _mm_cvtepi32_ps(_mm_cvtsi32_si128(*value));
}

// @f4 0x1418d25e0  Havok/behavior/behavior/variables/hkbVariableBindingSetUtils.inl:79
// Returns the float stored at the start of the given object.
float hkbVariableBindingSetUtils_MemberTypeToVariableTypeConverter_convert_float(const float* value)
{
    return *value;
}

// @f4 0x1418d25f0  Havok/behavior/behavior/variables/hkbVariableBindingSetUtils.inl:85
namespace ns_hkbVariableBindingSetUtils_MemberTypeToVariableTypeConverter_convert_bool_signed {
struct Object;

struct Object
{
    unsigned char m0; // +0x0
};


bool hkbVariableBindingSetUtils_MemberTypeToVariableTypeConverter_convert_bool_signed(Object* member)
{
    return (member->m0 != 0);
}
}   // namespace ns_hkbVariableBindingSetUtils_MemberTypeToVariableTypeConverter_convert_bool_signed

// @f4 0x1418d2600  Havok/behavior/behavior/variables/hkbVariableBindingSetUtils.inl:85
namespace ns_hkbVariableBindingSetUtils_MemberTypeToVariableTypeConverter_convert_bool_short {
struct Object;

struct Object
{
    unsigned short m0; // +0x0
};


bool hkbVariableBindingSetUtils_MemberTypeToVariableTypeConverter_convert_bool_short(Object* member)
{
    return (member->m0 != 0);
}
}   // namespace ns_hkbVariableBindingSetUtils_MemberTypeToVariableTypeConverter_convert_bool_short

// @f4 0x1418d2610  Havok/behavior/behavior/variables/hkbVariableBindingSetUtils.inl:85
namespace ns_hkbVariableBindingSetUtils_MemberTypeToVariableTypeConverter_convert_bool_int {
struct Object;

struct Object
{
    int m0; // +0x0
};


bool hkbVariableBindingSetUtils_MemberTypeToVariableTypeConverter_convert_bool_int(Object* member)
{
    return (member->m0 != 0);
}
}   // namespace ns_hkbVariableBindingSetUtils_MemberTypeToVariableTypeConverter_convert_bool_int

// @f4 0x1418d2630  Havok/behavior/behavior/variables/hkbVariableBindingSetUtils.inl:15
namespace ns_hkbVariableBindingSetUtils_VariableToMemberCopier_copy_hkbSyncVariableSetup {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

struct hkbVariableBounds
{
    signed char variableIndex;
    uint8_t unknown001[0x3];
    signed char memberValue;
    uint8_t unknown005[0x3];
};

struct hkbSyncVariableSetup
{
    uint8_t unknown000[0x30];
    hkbVariableBounds* bindings;
    uint8_t unknown038[0x8];
    int32_t bindingCount;
};

struct hkbVariableValue
{
    uint32_t memberValue;
};

void hkbVariableBindingSetUtils_VariableToMemberCopier_copy(hkbSyncVariableSetup& syncVariableSetup, hkbVariableValue& value, int variableIndex, signed char* memberDataPtr, const bool reverse)
{
    if (reverse)
    {
        hkbVariableBounds* bindings = syncVariableSetup.bindings;
        signed char result = *memberDataPtr;
        if (bindings != NULL && variableIndex < syncVariableSetup.bindingCount)
        {
            hkbVariableBounds& binding = bindings[variableIndex];
            signed char lower = binding.variableIndex;
            signed char upper = binding.memberValue;
            if (result < lower)
                result = lower;
            else if (result > upper)
                result = upper;
        }
        value.memberValue = result;
    }
    else
    {
        *memberDataPtr = static_cast<signed char>(value.memberValue);
    }
}
}   // namespace ns_hkbVariableBindingSetUtils_VariableToMemberCopier_copy_hkbSyncVariableSetup

// @f4 0x1418d2680  Havok/behavior/behavior/variables/hkbVariableBindingSetUtils.inl:15
namespace ns_hkbVariableBindingSetUtils_VariableToMemberCopier_signed_char_short_copy {
struct hkbVariableBounds
{
    uint8_t minValue;
    uint8_t unk01;
    uint8_t unk02;
    uint8_t unk03;
    uint8_t maxValue;
    uint8_t unk05;
    uint8_t unk06;
    uint8_t unk07;
};

struct hkbSyncVariableSetup
{
    uint8_t unk00[0x30];
    hkbVariableBounds* m_variableBounds;
    uint64_t unk38;
    int32_t m_numMinMaxVariableValues;
};

void hkbVariableBindingSetUtils_VariableToMemberCopier_signed_char_short_copy(hkbSyncVariableSetup* syncVariableSetup, int32_t* out, int32_t variableIndex, int16_t* memberDataPtr, bool reverse)
{
    if (reverse)
    {
        hkbVariableBounds* entries = syncVariableSetup->m_variableBounds;
        int8_t value = (int8_t)*memberDataPtr;
        if (entries != 0 && variableIndex < syncVariableSetup->m_numMinMaxVariableValues)
        {
            int8_t minValue = (int8_t)entries[variableIndex].minValue;
            int8_t maxValue = (int8_t)entries[variableIndex].maxValue;
            if (value < minValue)
                value = minValue;
            else if (value > maxValue)
                value = maxValue;
        }
        *out = value;
    }
    else
    {
        *memberDataPtr = (int16_t)*(int8_t*)out;
    }
}
}   // namespace ns_hkbVariableBindingSetUtils_VariableToMemberCopier_signed_char_short_copy

// @f4 0x1418d26d0  Havok/behavior/behavior/variables/hkbVariableBindingSetUtils.inl:15
namespace ns_hkbVariableBindingSetUtils_VariableToMemberCopier_signed_char_int_copy {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

struct hkbVariableBounds
{
    uint8_t minValue;
    uint8_t unknown001[3];
    uint8_t maxValue;
    uint8_t unknown005[3];
};

struct hkbSyncVariableSetup
{
    uint8_t unknown000[0x30];
    hkbVariableBounds* ranges;
    uint8_t unknown038[0x8];
    int32_t rangeCount;
};

struct hkbVariableValue
{
    int32_t value;
};

void hkbVariableBindingSetUtils_VariableToMemberCopier_signed_char_int_copy(hkbSyncVariableSetup& syncVariableSetup, hkbVariableValue& value, int variableIndex, int* memberDataPtr, bool reverse)
{
    if (reverse)
    {
        hkbVariableBounds* ranges = syncVariableSetup.ranges;
        uint8_t member = (uint8_t)*memberDataPtr;
        if (ranges && variableIndex < syncVariableSetup.rangeCount)
        {
            hkbVariableBounds& range = ranges[variableIndex];
            uint8_t minValue = range.minValue;
            uint8_t maxValue = range.maxValue;
            if ((int8_t)member < (int8_t)minValue)
            {
                member = minValue;
            }
            else
            {
                member = ((int8_t)member > (int8_t)maxValue) ? maxValue : member;
            }
        }
        value.value = (int8_t)member;
    }
    else
    {
        *memberDataPtr = (int8_t)value.value;
    }
}
}   // namespace ns_hkbVariableBindingSetUtils_VariableToMemberCopier_signed_char_int_copy

// @f4 0x1418d2720  Havok/behavior/behavior/variables/hkbVariableBindingSetUtils.inl:15
namespace ns_hkbVariableBindingSetUtils_VariableToMemberCopier_signed_char_float_copy {
// src: PC_PDB_2019 0x1418d2720
class hkbVariableValue
{
public:
    template <typename T> T get() const { return *(const T*)&m_value; }
    template <typename T> void set(T v) { m_value = v; }
    int m_value;
};

struct hkbVariableBounds
{
    hkbVariableValue m_min;
    hkbVariableValue m_max;
};

class hkbVariableValueSet;
class hkbVariableInfo;
struct hkbSyncVariableSetup
{
    hkbVariableValueSet* m_variableValues;
    hkbVariableValueSet* m_characterPropertyValues;
    const int* m_variableIdMap;
    const int* m_characterPropertyIdMap;
    hkbVariableInfo* m_variableInfos;
    hkbVariableInfo* m_characterPropertyInfos;
    hkbVariableBounds* m_variableBounds;
    int m_numVariableInfos;
    int m_numCharacterPropertyInfos;
    int m_numMinMaxVariableValues;
    bool m_hasEnableChanged;
};

class hkbVariableBindingSetUtils
{
public:
    template <typename VAR_TYPE, typename MEMBER_TYPE> class VariableToMemberCopier
    {
    public:
        static void copy(hkbSyncVariableSetup& syncVariableSetup, hkbVariableValue& value, int variableIndex, MEMBER_TYPE* memberDataPtr, bool reverse);
    };
};

template <typename VAR_TYPE, typename MEMBER_TYPE>
void hkbVariableBindingSetUtils::VariableToMemberCopier<VAR_TYPE, MEMBER_TYPE>::copy(hkbSyncVariableSetup& syncVariableSetup, hkbVariableValue& value, int variableIndex, MEMBER_TYPE* memberDataPtr, bool reverse)
{
    if (reverse)
    {
        VAR_TYPE v = (VAR_TYPE)*memberDataPtr;
        if (syncVariableSetup.m_variableBounds && variableIndex < syncVariableSetup.m_numMinMaxVariableValues)
        {
            VAR_TYPE lo = syncVariableSetup.m_variableBounds[variableIndex].m_min.get<VAR_TYPE>();
            VAR_TYPE hi = syncVariableSetup.m_variableBounds[variableIndex].m_max.get<VAR_TYPE>();
            if (v < lo)
                v = lo;
            else if (v > hi)
                v = hi;
        }
        value.set<VAR_TYPE>(v);
    }
    else
    {
        *memberDataPtr = (MEMBER_TYPE)value.get<VAR_TYPE>();
    }
}

template void hkbVariableBindingSetUtils::VariableToMemberCopier<signed char, float>::copy(hkbSyncVariableSetup&, hkbVariableValue&, int, float*, bool);
}   // namespace ns_hkbVariableBindingSetUtils_VariableToMemberCopier_signed_char_float_copy

// @f4 0x1418d27c0  Havok/behavior/behavior/variables/hkbVariableBindingSetUtils.inl:15
namespace ns_hkbVariableBindingSetUtils_VariableToMemberCopier_short_signed_char_copy {
// src: PC_PDB_2019 0x1418d27c0

struct hkbVariableBounds
{
    hkbVariableValue m_min;
    hkbVariableValue m_max;
};

class hkbVariableInfo;
struct hkbSyncVariableSetup
{
    hkbVariableValueSet* m_variableValues;                 // +0x00
    hkbVariableValueSet* m_characterPropertyValues;        // +0x08
    const int* m_variableIdMap;             // +0x10
    const int* m_characterPropertyIdMap;    // +0x18
    hkbVariableInfo* m_variableInfos;                  // +0x20
    hkbVariableInfo* m_characterPropertyInfos;         // +0x28
    hkbVariableBounds* m_variableBounds;    // +0x30
    void* m_variableBoundsArray;            // +0x38
    int m_numVariableBounds;                // +0x40
};

namespace hkbVariableBindingSetUtils {

template<typename VariableType, typename MemberType>
class VariableToMemberCopier
{
public:
    static void copy(hkbSyncVariableSetup& syncVariableSetup, hkbVariableValue& value, int variableIndex,
        MemberType* memberDataPtr, bool reverse);
};

template<typename VariableType, typename MemberType>
void VariableToMemberCopier<VariableType, MemberType>::copy(hkbSyncVariableSetup& syncVariableSetup,
    hkbVariableValue& value, int variableIndex, MemberType* memberDataPtr, bool reverse)
{
    if (reverse)
    {
        VariableType v = static_cast<VariableType>(*memberDataPtr);
        if (syncVariableSetup.m_variableBounds && variableIndex < syncVariableSetup.m_numVariableBounds)
        {
            const VariableType minValue = static_cast<VariableType>(syncVariableSetup.m_variableBounds[variableIndex].m_min.m_value);
            const VariableType maxValue = static_cast<VariableType>(syncVariableSetup.m_variableBounds[variableIndex].m_max.m_value);
            if (v < minValue)
                v = minValue;
            else if (v > maxValue)
                v = maxValue;
        }
        value.m_value = v;
    }
    else
    {
        *memberDataPtr = static_cast<MemberType>(value.m_value);
    }
}

template void VariableToMemberCopier<short, signed char>::copy(hkbSyncVariableSetup&, hkbVariableValue&, int, signed char*, bool);

}
}   // namespace ns_hkbVariableBindingSetUtils_VariableToMemberCopier_short_signed_char_copy

// @f4 0x1418d2810  Havok/behavior/behavior/variables/hkbVariableBindingSetUtils.inl:15
struct hkbVariableBindingSetUtils_VariableToMemberCopier_short_short_copy_Entry {
    uint16_t value;
    uint16_t pad02;
    uint16_t limit;
    uint16_t pad06;
};

struct hkbVariableBindingSetUtils_VariableToMemberCopier_short_short_copy_Object {
    char pad00[0x30];
    hkbVariableBindingSetUtils_VariableToMemberCopier_short_short_copy_Entry* entries;
    char pad38[8];
    int count;
};

void hkbVariableBindingSetUtils_VariableToMemberCopier_short_short_copy(hkbVariableBindingSetUtils_VariableToMemberCopier_short_short_copy_Object* obj, int* out, int index, uint16_t* value, bool flag)
{
    if (flag) {
        hkbVariableBindingSetUtils_VariableToMemberCopier_short_short_copy_Entry* entries = obj->entries;
        uint16_t selected = *value;
        if (entries && index < obj->count) {
            hkbVariableBindingSetUtils_VariableToMemberCopier_short_short_copy_Entry* entry = &entries[index];
            uint16_t low = entry->value;
            uint16_t high = entry->limit;
            if ((int16_t)selected < (int16_t)low)
                selected = low;
            else if ((int16_t)selected > (int16_t)high)
                selected = high;
        }
        *out = (int16_t)selected;
        return;
    }
    *value = (uint16_t)*out;
}

// @f4 0x1418d2860  Havok/behavior/behavior/variables/hkbVariableBindingSetUtils.inl:15
namespace ns_hkbVariableBindingSetUtils_VariableToMemberCopier_short_int_copy {
struct hkbVariableBounds
{
    uint16_t unknown000;
    uint8_t unknown002[2];
    uint16_t unknown004;
    uint8_t unknown006[2];
};

struct hkbSyncVariableSetup
{
    uint8_t unknown000[0x30];
    hkbVariableBounds* m_variableBounds;
    uint8_t unknown038[8];
    int32_t m_numMinMaxVariableValues;
};

void hkbVariableBindingSetUtils_VariableToMemberCopier_short_int_copy(hkbSyncVariableSetup* syncVariableSetup, int32_t* out, int32_t variableIndex, int32_t* memberDataPtr, bool reverse)
{
    if (reverse)
    {
        hkbVariableBounds* entries = syncVariableSetup->m_variableBounds;
        uint16_t value = (uint16_t)*memberDataPtr;
        if (entries != NULL && variableIndex < syncVariableSetup->m_numMinMaxVariableValues)
        {
            uint16_t low = entries[variableIndex].unknown000;
            uint16_t high = entries[variableIndex].unknown004;
            if ((int16_t)value < (int16_t)low)
                value = low;
            else if ((int16_t)value > (int16_t)high)
                value = high;
        }
        *out = (int16_t)value;
    }
    else
    {
        *memberDataPtr = (int16_t)*out;
    }
}
}   // namespace ns_hkbVariableBindingSetUtils_VariableToMemberCopier_short_int_copy

// @f4 0x1418d28b0  Havok/behavior/behavior/variables/hkbVariableBindingSetUtils.inl:15
namespace ns_hkbVariableBindingSetUtils_VariableToMemberCopier_short_float_copy {
// src: PC_PDB_2019 0x1418d28b0
class hkbVariableValue
{
public:
    template <typename T> T get() const { return *(const T*)&m_value; }
    template <typename T> void set(T v) { m_value = v; }
    int m_value;
};

struct hkbVariableBounds
{
    hkbVariableValue m_min;
    hkbVariableValue m_max;
};

class hkbVariableValueSet;
class hkbVariableInfo;
struct hkbSyncVariableSetup
{
    hkbVariableValueSet* m_variableValues;
    hkbVariableValueSet* m_characterPropertyValues;
    const int* m_variableIdMap;
    const int* m_characterPropertyIdMap;
    hkbVariableInfo* m_variableInfos;
    hkbVariableInfo* m_characterPropertyInfos;
    hkbVariableBounds* m_variableBounds;
    int m_numVariableInfos;
    int m_numCharacterPropertyInfos;
    int m_numMinMaxVariableValues;
    bool m_hasEnableChanged;
};

class hkbVariableBindingSetUtils
{
public:
    template <typename VAR_TYPE, typename MEMBER_TYPE> class VariableToMemberCopier
    {
    public:
        static void copy(hkbSyncVariableSetup& syncVariableSetup, hkbVariableValue& value, int variableIndex, MEMBER_TYPE* memberDataPtr, bool reverse);
    };
};

template <typename VAR_TYPE, typename MEMBER_TYPE>
void hkbVariableBindingSetUtils::VariableToMemberCopier<VAR_TYPE, MEMBER_TYPE>::copy(hkbSyncVariableSetup& syncVariableSetup, hkbVariableValue& value, int variableIndex, MEMBER_TYPE* memberDataPtr, bool reverse)
{
    if (reverse)
    {
        VAR_TYPE v = (VAR_TYPE)*memberDataPtr;
        if (syncVariableSetup.m_variableBounds && variableIndex < syncVariableSetup.m_numMinMaxVariableValues)
        {
            VAR_TYPE lo = syncVariableSetup.m_variableBounds[variableIndex].m_min.get<VAR_TYPE>();
            VAR_TYPE hi = syncVariableSetup.m_variableBounds[variableIndex].m_max.get<VAR_TYPE>();
            if (v < lo)
                v = lo;
            else if (v > hi)
                v = hi;
        }
        value.set<VAR_TYPE>(v);
    }
    else
    {
        *memberDataPtr = (MEMBER_TYPE)value.get<VAR_TYPE>();
    }
}

template void hkbVariableBindingSetUtils::VariableToMemberCopier<short, float>::copy(hkbSyncVariableSetup&, hkbVariableValue&, int, float*, bool);
}   // namespace ns_hkbVariableBindingSetUtils_VariableToMemberCopier_short_float_copy

// @f4 0x1418d2950  Havok/behavior/behavior/variables/hkbVariableBindingSetUtils.inl:15
namespace ns_hkbVariableBindingSetUtils_VariableToMemberCopier_int_signed_char_copy {
struct hkbVariableInfo;
struct hkbVariableValueSet;

struct hkbSyncVariableSetup
{
    hkbVariableValueSet* m_variableValues;          // 0x00
    hkbVariableValueSet* m_characterPropertyValues; // 0x08
    const int* m_variableIdMap;                     // 0x10
    const int* m_characterPropertyIdMap;            // 0x18
    hkbVariableInfo* m_variableInfos;               // 0x20
    hkbVariableInfo* m_characterPropertyInfos;      // 0x28
    hkbVariableBounds* m_variableBounds;            // 0x30
    int m_numVariableInfos;                         // 0x38
    int m_numCharacterPropertyInfos;                // 0x3c
    int m_numMinMaxVariableValues;                  // 0x40
    bool m_hasEnableChanged;                        // 0x44
};

namespace hkbVariableBindingSetUtils
{
    template <typename M, typename V>
    struct VariableToMemberCopier
    {
        static void copy(hkbSyncVariableSetup& syncVariableSetup, hkbVariableValue& value, int variableIndex, V* memberDataPtr, bool reverse);
    };
}

// src: PC_PDB_2019 0x1418d2950
template <>
void hkbVariableBindingSetUtils::VariableToMemberCopier<int, signed char>::copy(hkbSyncVariableSetup& syncVariableSetup, hkbVariableValue& value, int variableIndex, signed char* memberDataPtr, bool reverse)
{
    if (reverse)
    {
        int v = *memberDataPtr;
        const hkbVariableBounds* bounds = syncVariableSetup.m_variableBounds;
        if (bounds && variableIndex < syncVariableSetup.m_numMinMaxVariableValues)
        {
            int mn = bounds[variableIndex].m_min;
            int mx = bounds[variableIndex].m_max;
            if (v < mn)
                v = mn;
            else if (v > mx)
                v = mx;
        }
        value.m_value = v;
    }
    else
    {
        *memberDataPtr = (signed char)value.m_value;
    }
}
}   // namespace ns_hkbVariableBindingSetUtils_VariableToMemberCopier_int_signed_char_copy

// @f4 0x1418d29a0  Havok/behavior/behavior/variables/hkbVariableBindingSetUtils.inl:15
namespace ns_hkbVariableBindingSetUtils_VariableToMemberCopier_int_short_copy {
class hkbVariableValue
{
public:
    template <class T>
    T get() const
    {
        return *&m_value;
    }

    int m_value;
};

struct hkbVariableBounds
{
    hkbVariableValue m_min;
    hkbVariableValue m_max;
};

struct hkbVariableInfo;

struct __declspec(align(16)) hkbSyncVariableSetup
{
    hkbVariableValueSet* m_variableValues;
    hkbVariableValueSet* m_characterPropertyValues;
    const int* m_variableIdMap;
    const int* m_characterPropertyIdMap;
    hkbVariableInfo* m_variableInfos;
    hkbVariableInfo* m_characterPropertyInfos;
    hkbVariableBounds* m_variableBounds;
    int m_numVariableInfos;
    int m_numCharacterPropertyInfos;
    int m_numMinMaxVariableValues;
    bool m_hasEnableChanged;
};

class hkbVariableBindingSetUtils
{
public:
    template <class Variable, class Member>
    class VariableToMemberCopier;
};

template <>
class hkbVariableBindingSetUtils::VariableToMemberCopier<int, short>
{
public:
    static void copy(hkbSyncVariableSetup& syncVariableSetup, hkbVariableValue& value,
        int variableIndex, short* memberDataPtr, bool reverse);
};

// src: PC_PDB_2019 0x1418d29a0
void hkbVariableBindingSetUtils::VariableToMemberCopier<int, short>::copy(
    hkbSyncVariableSetup& syncVariableSetup, hkbVariableValue& value,
    int variableIndex, short* memberDataPtr, bool reverse)
{
    if (reverse)
    {
        int memberValue = *memberDataPtr;
        if (syncVariableSetup.m_variableBounds && variableIndex < syncVariableSetup.m_numMinMaxVariableValues)
        {
            const hkbVariableBounds& bounds = syncVariableSetup.m_variableBounds[variableIndex];
            const int minimum = bounds.m_min.get<int>();
            const int maximum = bounds.m_max.get<int>();
            if (memberValue < minimum)
                memberValue = minimum;
            else if (memberValue > maximum)
                memberValue = maximum;
        }
        value.m_value = memberValue;
    }
    else
    {
        *memberDataPtr = static_cast<short>(value.get<int>());
    }
}
}   // namespace ns_hkbVariableBindingSetUtils_VariableToMemberCopier_int_short_copy

// @f4 0x1418d29f0  Havok/behavior/behavior/variables/hkbVariableBindingSetUtils.inl:15
namespace ns_hkbVariableBindingSetUtils_VariableToMemberCopier_int_int_copy {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

struct hkbVariableValue
{
    int value;
};


struct hkbSyncVariableSetup
{
    uint8_t unknown000[0x30];
    hkbVariableBounds* m_variableBounds;
    uint8_t unknown038[0x8];
    int m_numMinMaxVariableValues;
};

void hkbVariableBindingSetUtils_VariableToMemberCopier_int_int_copy(hkbSyncVariableSetup& syncVariableSetup, hkbVariableValue& value, int variableIndex, int* memberDataPtr, const bool reverse)
{
    if (reverse)
    {
        hkbVariableBounds* range = syncVariableSetup.m_variableBounds;
        int memberValue = *memberDataPtr;
        if (range != nullptr && variableIndex < syncVariableSetup.m_numMinMaxVariableValues)
        {
            int lower = range[variableIndex].m_min;
            int upper = range[variableIndex].m_max;
            if (memberValue < lower)
                memberValue = lower;
            else if (memberValue > upper)
                memberValue = upper;
        }
        value.value = memberValue;
    }
    else
    {
        *memberDataPtr = value.value;
    }
}
}   // namespace ns_hkbVariableBindingSetUtils_VariableToMemberCopier_int_int_copy

// @f4 0x1418d2a40  Havok/behavior/behavior/variables/hkbVariableBindingSetUtils.inl:15
namespace ns_hkbVariableBindingSetUtils_VariableToMemberCopier_int_float_copy {
struct hkbVariableInfo;
struct hkbVariableValueSet;

struct hkbSyncVariableSetup
{
    hkbVariableValueSet* m_variableValues;          // 0x00
    hkbVariableValueSet* m_characterPropertyValues; // 0x08
    const int* m_variableIdMap;                     // 0x10
    const int* m_characterPropertyIdMap;            // 0x18
    hkbVariableInfo* m_variableInfos;               // 0x20
    hkbVariableInfo* m_characterPropertyInfos;      // 0x28
    hkbVariableBounds* m_variableBounds;            // 0x30
    int m_numVariableInfos;                         // 0x38
    int m_numCharacterPropertyInfos;                // 0x3c
    int m_numMinMaxVariableValues;                  // 0x40
    bool m_hasEnableChanged;                        // 0x44
};

namespace hkbVariableBindingSetUtils
{
    template <typename M, typename V>
    struct VariableToMemberCopier
    {
        static void copy(hkbSyncVariableSetup& syncVariableSetup, hkbVariableValue& value, int variableIndex, V* memberDataPtr, bool reverse);
    };
}

// src: PC_PDB_2019 0x1418d2a40
template <>
void hkbVariableBindingSetUtils::VariableToMemberCopier<int, float>::copy(hkbSyncVariableSetup& syncVariableSetup, hkbVariableValue& value, int variableIndex, float* memberDataPtr, bool reverse)
{
    if (reverse)
    {
        int v = (int)*memberDataPtr;
        const hkbVariableBounds* bounds = syncVariableSetup.m_variableBounds;
        if (bounds && variableIndex < syncVariableSetup.m_numMinMaxVariableValues)
        {
            int mn = bounds[variableIndex].m_min;
            int mx = bounds[variableIndex].m_max;
            if (v < mn)
                v = mn;
            else if (v > mx)
                v = mx;
        }
        value.m_value = v;
    }
    else
    {
        *memberDataPtr = (float)value.m_value;
    }
}
}   // namespace ns_hkbVariableBindingSetUtils_VariableToMemberCopier_int_float_copy

// @f4 0x1418d2ad0  Havok/behavior/behavior/variables/hkbVariableBindingSetUtils.inl:15
namespace ns_hkbVariableBindingSetUtils_VariableToMemberCopier_float_signed_char_copy {
struct hkbVariableValue {
	int m_word;
	float getFloat() const { union { int i; float f; } u; u.i = m_word; return u.f; }
	void setFloat(float f) { union { int i; float f; } u; u.f = f; m_word = u.i; }
};
struct hkbVariableBounds { hkbVariableValue m_min; hkbVariableValue m_max; };
struct hkbSyncVariableSetup {
	char pad[0x30];
	hkbVariableBounds* m_bounds;
	char pad1[0x40 - 0x38];
	int m_boundsSize;
};
struct hkbVariableBindingSetUtils {
	template <typename VariableType, typename MemberType>
	struct VariableToMemberCopier {
		static void copy(hkbSyncVariableSetup& syncVariableSetup, hkbVariableValue& value, int variableIndex, MemberType* memberDataPtr, const bool reverse);
	};
};

// src: PC_PDB_2019 0x1418d2ad0
template <>
void hkbVariableBindingSetUtils::VariableToMemberCopier<float, signed char>::copy(hkbSyncVariableSetup& syncVariableSetup, hkbVariableValue& value, int variableIndex, signed char* memberDataPtr, const bool reverse)
{
	if (reverse) {
		float memberValue = static_cast<float>(*memberDataPtr);
		if (hkMath::isFinite(memberValue)) {
			if (syncVariableSetup.m_bounds && variableIndex < syncVariableSetup.m_boundsSize) {
				const hkbVariableBounds& bounds = syncVariableSetup.m_bounds[variableIndex];
				memberValue = hkMath::clamp(memberValue, bounds.m_min.getFloat(), bounds.m_max.getFloat());
			}
			value.setFloat(memberValue);
		}
	} else {
		*memberDataPtr = static_cast<signed char>(value.getFloat());
	}
}
}   // namespace ns_hkbVariableBindingSetUtils_VariableToMemberCopier_float_signed_char_copy

// @f4 0x1418d2b70  Havok/behavior/behavior/variables/hkbVariableBindingSetUtils.inl:15
namespace ns_hkbVariableBindingSetUtils_VariableToMemberCopier_float_short_copy {
// src: PC_PDB_2019 0x1418d2b70
namespace hkMath {
inline bool isFinite(float r)
{
    union { float f; unsigned int i; } u;
    u.f = r;
    return (u.i & 0x7f800000) != 0x7f800000;
}
inline float clamp(float x, float mi, float ma)
{
    __m128 r = _mm_max_ss(_mm_load_ss(&x), _mm_load_ss(&mi));
    r = _mm_min_ss(r, _mm_load_ss(&ma));
    return _mm_cvtss_f32(r);
}
}

class hkbVariableValue
{
public:
    float getReal() const
    {
        union { int i; float f; } u;
        u.i = m_value;
        return u.f;
    }
    void setReal(float v)
    {
        union { int i; float f; } u;
        u.f = v;
        m_value = u.i;
    }
    int m_value;
};

struct hkbVariableBounds
{
    hkbVariableValue m_min;
    hkbVariableValue m_max;
};

class hkbVariableInfo;
struct hkbSyncVariableSetup
{
    hkbVariableValueSet* m_variableValues;
    hkbVariableValueSet* m_characterPropertyValues;
    const int* m_variableIdMap;
    const int* m_characterPropertyIdMap;
    hkbVariableInfo* m_variableInfos;
    hkbVariableInfo* m_characterPropertyInfos;
    hkbVariableBounds* m_variableBounds;
    int m_numVariableInfos;
    int m_numCharacterPropertyInfos;
    int m_numMinMaxVariableValues;
    bool m_hasEnableChanged;
};

class hkbVariableBindingSetUtils
{
public:
    template <typename VAR_TYPE, typename MEMBER_TYPE> class VariableToMemberCopier;
};

template <typename MEMBER_TYPE>
class hkbVariableBindingSetUtils::VariableToMemberCopier<float, MEMBER_TYPE>
{
public:
    static void copy(hkbSyncVariableSetup& syncVariableSetup, hkbVariableValue& value, int variableIndex, MEMBER_TYPE* memberDataPtr, bool reverse)
    {
        if (reverse)
        {
            float v = (float)*memberDataPtr;
            if (hkMath::isFinite(v))
            {
                if (syncVariableSetup.m_variableBounds && variableIndex < syncVariableSetup.m_numMinMaxVariableValues)
                {
                    v = hkMath::clamp(v, syncVariableSetup.m_variableBounds[variableIndex].m_min.getReal(),
                                      syncVariableSetup.m_variableBounds[variableIndex].m_max.getReal());
                }
                value.setReal(v);
            }
        }
        else
        {
            *memberDataPtr = (MEMBER_TYPE)value.getReal();
        }
    }
};

template class hkbVariableBindingSetUtils::VariableToMemberCopier<float, short>;
}   // namespace ns_hkbVariableBindingSetUtils_VariableToMemberCopier_float_short_copy

// @f4 0x1418d2c10  Havok/behavior/behavior/variables/hkbVariableBindingSetUtils.inl:15
namespace ns_hkbVariableBindingSetUtils_VariableToMemberCopier_float_int_copy {
typedef float hkReal;
typedef unsigned int hkUint32;

namespace hkMath
{
	inline bool isFinite(hkReal r)
	{
		union
		{
			hkReal f;
			hkUint32 i;
		} u;
		u.f = r;
		return (u.i & 0x7f800000) != 0x7f800000;
	}

	template <typename T>
	inline T max2(T x, T y) { return x > y ? x : y; }
	template <typename T>
	inline T min2(T x, T y) { return x < y ? x : y; }

	template <typename T>
	inline T clamp(T x, T mi, T ma) { return min2(max2(x, mi), ma); }

	template <>
	inline hkReal clamp<hkReal>(hkReal x, hkReal mi, hkReal ma) { return _mm_cvtss_f32(_mm_min_ss(_mm_max_ss(_mm_load_ss(&x), _mm_load_ss(&mi)), _mm_load_ss(&ma))); }
}

class hkbVariableValue
{
public:
	template <typename T>
	T get() const;
	template <typename T>
	void set(T value);

	int m_value;
};

template <>
inline hkReal hkbVariableValue::get<hkReal>() const
{
	union
	{
		int i;
		hkReal f;
	} u;
	u.i = m_value;
	return u.f;
}

template <>
inline void hkbVariableValue::set<hkReal>(hkReal value)
{
	union
	{
		hkReal f;
		int i;
	} u;
	u.f = value;
	m_value = u.i;
}

struct hkbVariableBounds
{
	hkbVariableValue m_min;
	hkbVariableValue m_max;
};

class hkbVariableValueSet;
class hkbVariableInfo;

struct hkbSyncVariableSetup
{
	hkbVariableValueSet* m_variableValues;
	hkbVariableValueSet* m_characterPropertyValues;
	const int* m_variableIdMap;
	const int* m_characterPropertyIdMap;
	hkbVariableInfo* m_variableInfos;
	hkbVariableInfo* m_characterPropertyInfos;
	hkbVariableBounds* m_variableBounds;
	int m_numVariableInfos;
	int m_numCharacterPropertyInfos;
	int m_numMinMaxVariableValues;
	bool m_hasEnableChanged;
};

namespace hkbVariableBindingSetUtils
{
	template <typename VT, typename MT>
	struct VariableToMemberCopier
	{
		static void copy(hkbSyncVariableSetup& syncVariableSetup, hkbVariableValue& value, int variableIndex, MT* memberDataPtr, bool reverse);
	};
}

// src: PC_PDB_2019 0x1418d2c10
template <typename VT, typename MT>
void hkbVariableBindingSetUtils::VariableToMemberCopier<VT, MT>::copy(hkbSyncVariableSetup& syncVariableSetup, hkbVariableValue& value, int variableIndex, MT* memberDataPtr, bool reverse)
{
	if (reverse)
	{
		VT newValue = VT(*memberDataPtr);
		if (hkMath::isFinite(newValue))
		{
			if (syncVariableSetup.m_variableBounds && variableIndex < syncVariableSetup.m_numMinMaxVariableValues)
			{
				const hkbVariableBounds& bounds = syncVariableSetup.m_variableBounds[variableIndex];
				newValue = hkMath::clamp(newValue, bounds.m_min.get<VT>(), bounds.m_max.get<VT>());
			}
			value.set<VT>(newValue);
		}
	}
	else
	{
		*memberDataPtr = MT(value.get<VT>());
	}
}

template struct hkbVariableBindingSetUtils::VariableToMemberCopier<float, int>;
}   // namespace ns_hkbVariableBindingSetUtils_VariableToMemberCopier_float_int_copy

// @f4 0x1418d2cb0  Havok/behavior/behavior/variables/hkbVariableBindingSetUtils.inl:15
namespace ns_hkbVariableBindingSetUtils_VariableToMemberCopier_float_float_copy {
struct hkbVariableValue { int m_value; template<typename T> T get() const { union { int i; T t; } u; u.i = m_value; return u.t; } template<typename T> void set(T v) { union { int i; T t; } u; u.t = v; m_value = u.i; } };
struct hkbVariableBounds { hkbVariableValue m_min, m_max; };
struct hkbSyncVariableSetup {
    char pad[0x30];
    hkbVariableBounds* m_data;
    int m_size;
    int m_cap;
    int m_count;
};
class hkbVariableBindingSetUtils {
public:
    template<typename V, typename M>
    class VariableToMemberCopier {
    public:
        static void copy(hkbSyncVariableSetup& setup, hkbVariableValue& value, int variableIndex, M* memberDataPtr, const bool reverse);
    };
};


// src: PC_PDB_2019 0x1418d2cb0
template<>
void hkbVariableBindingSetUtils::VariableToMemberCopier<float, float>::copy(hkbSyncVariableSetup& syncVariableSetup, hkbVariableValue& value, int variableIndex, float* memberDataPtr, const bool reverse)
{
    if (reverse) {
        float memberValue = *memberDataPtr;
        if (hkMath::isFinite(memberValue)) {
            if (syncVariableSetup.m_data && variableIndex < syncVariableSetup.m_count) {
                const hkbVariableBounds& b = syncVariableSetup.m_data[variableIndex];
                memberValue = hkMath::clamp(memberValue, b.m_min.get<float>(), b.m_max.get<float>());
            }
            value.set<float>(memberValue);
        }
    } else {
        *memberDataPtr = value.get<float>();
    }
}
}   // namespace ns_hkbVariableBindingSetUtils_VariableToMemberCopier_float_float_copy
