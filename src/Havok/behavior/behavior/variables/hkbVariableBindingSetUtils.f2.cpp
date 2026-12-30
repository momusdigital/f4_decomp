// Functions of Havok/behavior/behavior/variables/hkbVariableBindingSetUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "types/hkbVariableValueSet.h"

// @f4 0x1418d2060  Havok/behavior/behavior/variables/hkbVariableBindingSetUtils.cpp:394
namespace ns_hkbVariableBindingSetUtils_copyVariableToMemberInternal_float {
// src: PC_PDB_2019 0x1418d2060

struct hkbVariableInfo;

class hkbVariableValue {
public:
    inline int getInt() const { return m_value; }
    inline void setInt(int value) { m_value = value; }

    inline hkReal getReal() const {
        union {
            int i;
            hkReal r;
        } u;
        u.i = m_value;
        return u.r;
    }

    inline void setReal(hkReal value) {
        *reinterpret_cast<hkReal*>(&m_value) = value;
    }

    int m_value;
};

struct hkbVariableBounds {
    hkbVariableValue m_min;
    hkbVariableValue m_max;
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
};

class hkbVariableBindingSet {
public:
    struct Binding {
        enum BindingType {
            BINDING_TYPE_VARIABLE = 0,
            BINDING_TYPE_CHARACTER_PROPERTY = 1
        };

        enum InternalBindingFlags {
            FLAG_NONE = 0,
            FLAG_OUTPUT = 1
        };

        hkStringPtr m_memberPath;
        const hkClass* m_memberClass;
        int m_offsetInObjectPlusOne;
        int m_offsetInArrayPlusOne;
        int m_rootVariableIndex;
        int m_variableIndex;
        char m_bitIndex;
        hkEnum<BindingType, signed char> m_bindingType;
        hkEnum<hkClassMember::Type, unsigned char> m_memberType;
        char m_variableType;
        hkFlags<InternalBindingFlags, signed char> m_flags;
    };
};

class hkbVariableBindingSetUtils {
private:
    template <typename T>
    static bool copyVariableToMemberInternal(
        hkbSyncVariableSetup& syncVariableSetup,
        const hkbVariableBindingSet::Binding& b,
        hkbVariableValue& value,
        int variableIndex,
        void* memberDataPtr,
        bool reverse);
};

template <>
bool hkbVariableBindingSetUtils::copyVariableToMemberInternal<float>(
    hkbSyncVariableSetup& syncVariableSetup,
    const hkbVariableBindingSet::Binding& b,
    hkbVariableValue& value,
    int variableIndex,
    void* memberDataPtr,
    bool reverse) {
    switch (b.m_memberType) {
        case hkClassMember::TYPE_BOOL: {
            if (reverse) {
                float v = static_cast<float>(static_cast<int>(*static_cast<hkBool*>(memberDataPtr) != false));
                value.setReal(static_cast<float>(v != 0.0f ? 1 : 0));
            } else {
                hkBool* memberBool = static_cast<hkBool*>(memberDataPtr);
                hkBool oldVal = *memberBool;
                *memberBool = (value.getReal() != 0.0f);
                return (oldVal != *memberBool) ? true : false;
            }
            break;
        }
        case hkClassMember::TYPE_INT8:
        case hkClassMember::TYPE_UINT8: {
            if (reverse) {
                float v = static_cast<float>(*static_cast<hkInt8*>(memberDataPtr));
                if (hkMath::isFinite(v)) {
                    if (syncVariableSetup.m_variableBounds != 0 &&
                        variableIndex < syncVariableSetup.m_numMinMaxVariableValues) {
                        const hkbVariableBounds& bounds = syncVariableSetup.m_variableBounds[variableIndex];
                        v = hkMath::clamp(v, bounds.m_min.getReal(), bounds.m_max.getReal());
                    }
                    value.setReal(v);
                }
            } else {
                *static_cast<hkInt8*>(memberDataPtr) = static_cast<hkInt8>(value.getReal());
            }
            break;
        }
        case hkClassMember::TYPE_INT16:
        case hkClassMember::TYPE_UINT16: {
            if (reverse) {
                float v = static_cast<float>(*static_cast<hkInt16*>(memberDataPtr));
                if (hkMath::isFinite(v)) {
                    if (syncVariableSetup.m_variableBounds != 0 &&
                        variableIndex < syncVariableSetup.m_numMinMaxVariableValues) {
                        const hkbVariableBounds& bounds = syncVariableSetup.m_variableBounds[variableIndex];
                        v = hkMath::clamp(v, bounds.m_min.getReal(), bounds.m_max.getReal());
                    }
                    value.setReal(v);
                }
            } else {
                *static_cast<hkInt16*>(memberDataPtr) = static_cast<hkInt16>(value.getReal());
            }
            break;
        }
        case hkClassMember::TYPE_INT32:
        case hkClassMember::TYPE_UINT32: {
            if (reverse) {
                float v = static_cast<float>(*static_cast<hkInt32*>(memberDataPtr));
                if (hkMath::isFinite(v)) {
                    if (syncVariableSetup.m_variableBounds != 0 &&
                        variableIndex < syncVariableSetup.m_numMinMaxVariableValues) {
                        const hkbVariableBounds& bounds = syncVariableSetup.m_variableBounds[variableIndex];
                        v = hkMath::clamp(v, bounds.m_min.getReal(), bounds.m_max.getReal());
                    }
                    value.setReal(v);
                }
            } else {
                *static_cast<hkInt32*>(memberDataPtr) = static_cast<hkInt32>(value.getReal());
            }
            break;
        }
        case hkClassMember::TYPE_REAL: {
            if (reverse) {
                float v = *static_cast<hkReal*>(memberDataPtr);
                if (hkMath::isFinite(v)) {
                    if (syncVariableSetup.m_variableBounds != 0 &&
                        variableIndex < syncVariableSetup.m_numMinMaxVariableValues) {
                        const hkbVariableBounds& bounds = syncVariableSetup.m_variableBounds[variableIndex];
                        v = hkMath::clamp(v, bounds.m_min.getReal(), bounds.m_max.getReal());
                    }
                    value.setReal(v);
                }
            } else {
                *static_cast<hkReal*>(memberDataPtr) = value.getReal();
            }
            break;
        }
        default:
            break;
    }
    return false;
}
}   // namespace ns_hkbVariableBindingSetUtils_copyVariableToMemberInternal_float

// @f4 0x1418d22d0  Havok/behavior/behavior/variables/hkbVariableBindingSetUtils.cpp:394
namespace ns_hkbVariableBindingSetUtils_copyVariableToMemberInternal_bool {
// Private stand-ins (Q5 flag): hkbVariableValue, hkbVariableBounds, hkbSyncVariableSetup and the binding (only the
// fields the listing touches, at the listing's offsets).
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
	// __forceinline: the game inlines every per-member-type copy into the one jump-table function.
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
	// __forceinline: same reason as copy.
	template <typename VariableType>
	static __forceinline bool copyBool(hkbVariableValue& value, int variableIndex, hkBool* memberDataPtr, const bool reverse)
	{
		if (reverse) {
			VariableType memberValue = (static_cast<VariableType>(*memberDataPtr) != 0);
			value.set<VariableType>(memberValue);
			return false;
		}
		hkBool oldValue = *memberDataPtr;
		*memberDataPtr = (value.get<VariableType>() != 0);
		return (oldValue != *memberDataPtr);
	}
	template <typename VariableType>
	static bool copyVariableToMemberInternal(hkbSyncVariableSetup& syncVariableSetup, const hkbVariableBindingSetBinding& b, hkbVariableValue& value, int variableIndex, void* memberDataPtr, const bool reverse);
};

// src: PC_PDB_2019 0x1418d22d0 (no pdb.json in the folder: name and template argument read from the listing and the sibling 0x1418d1c70)
template <>
bool hkbVariableBindingSetUtils::copyVariableToMemberInternal<bool>(hkbSyncVariableSetup& syncVariableSetup, const hkbVariableBindingSetBinding& b, hkbVariableValue& value, int variableIndex, void* memberDataPtr, const bool reverse)
{
	switch (b.m_memberType) {
	case TYPE_BOOL:
		return copyBool<bool>(value, variableIndex, (hkBool*)memberDataPtr, reverse);
	case TYPE_INT8:
	case TYPE_UINT8:
		copy<bool, unsigned char>(syncVariableSetup, value, variableIndex, (unsigned char*)memberDataPtr, reverse);
		break;
	case TYPE_INT16:
	case TYPE_UINT16:
		copy<bool, unsigned short>(syncVariableSetup, value, variableIndex, (unsigned short*)memberDataPtr, reverse);
		break;
	case TYPE_INT32:
	case TYPE_UINT32:
		copy<bool, unsigned int>(syncVariableSetup, value, variableIndex, (unsigned int*)memberDataPtr, reverse);
		break;
	case TYPE_REAL:
		copy<bool, float>(syncVariableSetup, value, variableIndex, (float*)memberDataPtr, reverse);
		break;
	default:
		break;
	}
	return false;
}
}   // namespace ns_hkbVariableBindingSetUtils_copyVariableToMemberInternal_bool

// @f4 0x1418d2620  Havok/behavior/behavior/variables/hkbVariableBindingSetUtils.inl:85
bool hkbVariableBindingSetUtils_MemberTypeToVariableTypeConverter_convert_bool_float(const float* value)
{
    return 0.0f != *value;
}
