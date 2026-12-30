// Functions of bsscript/BSScriptTypeInfo in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include <stddef.h>
#include <intrin.h>
#include <new>
#include "BSScrapArray.h"
#include <stdlib.h>
#include "MemoryManager.h"

// @f4 0x1426fcb40  bsscript/BSScriptTypeInfo.cpp:22
namespace ns_BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo {
// src: PC_PDB_2019 0x1426fcb40
// BSScript::TypeInfo::TypeInfo(const BSTSmartPointer<ObjectTypeInfo>&, bool): stores the object type
// pointer (tagged with the array bit) or, without a type, the raw object / object-array type code.

namespace BSScript
{
	class ObjectTypeInfo;

	template <class T>
	class BSTSmartPointer
	{
	public:
		T* get() const { return pPtr; }
		T* pPtr;
	};

	class TypeInfo
	{
	public:
		enum RawType
		{
			kObject = 1,
			kObjectArray = 11
		};

		union Data
		{
			RawType eRawType;
			ObjectTypeInfo* pComplexTypeInfo;
			uintptr_t uiRawValue;
		};

		TypeInfo* BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(const BSTSmartPointer<ObjectTypeInfo>& arObjTypeInfo, bool abIsArray);

		Data kData;
	};

	TypeInfo* TypeInfo::BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(const BSTSmartPointer<ObjectTypeInfo>& arObjTypeInfo, bool abIsArray)
	{
		if (arObjTypeInfo.get())
		{
			uintptr_t uiValue = reinterpret_cast<uintptr_t>(arObjTypeInfo.get());
			if (abIsArray)
				uiValue |= 1;
			kData.uiRawValue = uiValue;
		}
		else
		{
			Data newType;
			newType.eRawType = abIsArray ? kObjectArray : kObject;
			kData = newType;
		}
		return this;
	}
}
}   // namespace ns_BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo

// @f4 0x1426fcb80  bsscript/BSScriptTypeInfo.cpp:31
namespace ns_BSScript_TypeInfo_ctor_ObjectTypeInfo {
uint64_t BSScript_TypeInfo_ctor_ObjectTypeInfo(uint64_t self, uint64_t apObjTypeInfo, uint64_t abIsArray)
{
    if (!(apObjTypeInfo == 0)) {
        if (!(static_cast<uint8_t>(abIsArray) == 0)) {
            *reinterpret_cast<uint64_t*>(self) = (apObjTypeInfo | 1);
            return self;
        }
        *reinterpret_cast<uint64_t*>(self) = apObjTypeInfo;
        return self;
    }
    *reinterpret_cast<uint32_t*>(self) = (static_cast<uint8_t>(abIsArray) != 0) ? 11 : 1;
    return self;
}
}   // namespace ns_BSScript_TypeInfo_ctor_ObjectTypeInfo

// @f4 0x1426fcbc0  bsscript/BSScriptTypeInfo.cpp:48
// Sets a tag/handle: bit 0 of an existing non-zero handle is set when asked,
// otherwise a small default code is stored. Returns the destination.
uint64_t* BSScript_TypeInfo_ctor_BSTSmartPointer_StructTypeInfo(uint64_t* out, uint64_t* handle, bool setBit)
{
    if (*handle) {
        uint64_t value = *handle;
        if (setBit) {
            value |= 1;
        }
        *out = value;
    } else {
        union {
            uint32_t code;
            uint64_t value;
        } temp;
        temp.code = setBit ? 0x11 : 7;
        *out = temp.value;
    }
    return out;
}

// @f4 0x1426fcc00  bsscript/BSScriptTypeInfo.cpp:57
uint64_t BSScript_TypeInfo_ctor_StructTypeInfo(uint64_t self, uint64_t apStructTypeInfo, uint64_t abIsArray)
{
    if (!(apStructTypeInfo == 0)) {
        if (!(static_cast<uint8_t>(abIsArray) == 0)) {
            *reinterpret_cast<uint64_t*>(self) = (apStructTypeInfo | 1);
            return self;
        }
        *reinterpret_cast<uint64_t*>(self) = apStructTypeInfo;
        return self;
    }
    *reinterpret_cast<uint32_t*>(self) = (static_cast<uint8_t>(abIsArray) != 0) ? 0x11 : 7;
    return self;
}

// @f4 0x1426fcc40  bsscript/BSScriptTypeInfo.cpp:73
namespace ns_BSScript_TypeInfo_GetObjectTypeInfo {
namespace BSScript
{
class ObjectTypeInfo;
class IComplexType;

class TypeInfo
{
public:
    enum RawType : unsigned int
    {
        kNone,
        kObject,
        kString,
        kInt,
        kFloat,
        kBool,
        kVar,
        kStruct,
        kObjectArray = 11,
        kStructArray = 17,
        kArrayEnd
    };

    ObjectTypeInfo* GetObjectTypeInfo() const;

private:
    bool IsArray() const
    {
        return (rawType >= kObjectArray && rawType <= kStructArray) ||
               (rawType >= kArrayEnd && (bits & 1) != 0);
    }

    IComplexType* QComplexTypePtr() const;

    union
    {
        RawType rawType;
        uintptr_t bits;
        IComplexType* complexType;
    };
};

class IComplexType
{
public:
    virtual ~IComplexType();
    virtual TypeInfo::RawType GetRawType() const = 0;
};

class ObjectTypeInfo : public IComplexType
{};

inline IComplexType* TypeInfo::QComplexTypePtr() const
{
    if (rawType < kArrayEnd)
        return nullptr;
    if (IsArray())
        return reinterpret_cast<IComplexType*>(bits & ~uintptr_t(1));
    return complexType;
}

// src: PC_PDB_2019 0x1426fcc40
ObjectTypeInfo* TypeInfo::GetObjectTypeInfo() const
{
    if (IsArray())
        return nullptr;
    IComplexType* type = QComplexTypePtr();
    if (type && type->GetRawType() == kObject)
        return static_cast<ObjectTypeInfo*>(type);
    return nullptr;
}
} // namespace BSScript
}   // namespace ns_BSScript_TypeInfo_GetObjectTypeInfo

// @f4 0x1426fcca0  bsscript/BSScriptTypeInfo.cpp:80
namespace ns_BSScript_TypeInfo_GetStructTypeInfo {
class IComplexType
{
public:
    virtual ~IComplexType();
    virtual uint32_t GetType() const;
};

class StructTypeInfo;

// Script type id: a raw type below 0x12, otherwise a complex type pointer whose low bit marks an array.
class TypeInfo
{
public:
    union
    {
        uint64_t raw;
        uint32_t rawType;
        IComplexType* complexType;
    };

    bool IsArrayRawType() const { return rawType - 11 <= 6; }
    bool IsArrayRawTypeRange() const { return rawType >= 11 && rawType <= 17; }
    bool IsComplex() const { return rawType >= 0x12; }

    StructTypeInfo* GetStructTypeInfo() const;
};

// Returns the struct type described by this type, or null when it is not a single struct.
StructTypeInfo* TypeInfo::GetStructTypeInfo() const
{
    if (!IsArrayRawType() && IsComplex())
    {
        uint64_t value = raw;
        if (!(raw & 1))
        {
            // Strip the array flag from the complex type pointer.
            if (IsArrayRawTypeRange() || (value & 1))
                value &= ~static_cast<uint64_t>(1);
            IComplexType* type = reinterpret_cast<IComplexType*>(value);
            if (type && type->GetType() == 7)
                return reinterpret_cast<StructTypeInfo*>(type);
        }
    }
    return 0;
}
}   // namespace ns_BSScript_TypeInfo_GetStructTypeInfo

// @f4 0x1426fcd00  bsscript/BSScriptTypeInfo.cpp:87
struct Castable
{
    virtual void unk00();
    virtual uint32_t unk08();
};

struct TaggedValue
{
    uint64_t value;
};

Castable* BSScript_TypeInfo_GetArrayObjectTypeInfo(TaggedValue* obj)
{
    uint32_t type = (uint32_t)obj->value;

    if ((type >= 0xb && type <= 0x11) || (type >= 0x12 && (type & 1) != 0))
    {
        if (type >= 0x12)
        {
            uint64_t ptr;
            if ((type >= 0xb && type <= 0x11) || (obj->value & 1) != 0)
                ptr = obj->value & ~(uint64_t)1;
            else
                ptr = obj->value;

            if (ptr != 0)
            {
                if (((Castable*)ptr)->unk08() == 1)
                    return (Castable*)ptr;
            }
        }
    }
    return 0;
}

// @f4 0x1426fcd60  bsscript/BSScriptTypeInfo.cpp:94
namespace ns_BSScript_TypeInfo_GetArrayStructTypeInfo {
typedef int64_t code_t(...);

int64_t * BSScript_TypeInfo_GetArrayStructTypeInfo(uint64_t * __restrict self)
{
  int64_t *pl3;
  int i2;
  uint32_t u1;

  u1 = (int32_t)*self;
  if (((u1 - 0xb <= 6) || ((u1 >= 0x12 && ((u1 & 1) != 0)))) && (u1 >= 0x12)) {
    if (((unsigned int)((unsigned int)*self) - 0xb <= 6) || (pl3 = (int64_t *)*self, 0 != ((uint64_t)pl3 & 1))) {
      pl3 = (int64_t *)(*self & 0xfffffffffffffffe);
    }
    if ((int64_t *)0x0 != pl3) {
      i2 = (unsigned int)((**(code_t **)(*pl3 + 8))(pl3));
      if (i2 == 7) {
        return pl3;
      }
    }
  }
  return (int64_t *)0x0;
}
}   // namespace ns_BSScript_TypeInfo_GetArrayStructTypeInfo

// @f4 0x1426fcdc0  bsscript/BSScriptTypeInfo.cpp:99
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char BSScript_IComplexType_vftable[];
}

void BSScript_IComplexType_dtor(void* self)
{
    *(void**)self = BSScript_IComplexType_vftable;
}

// @f4 0x1426fcdd0  bscore/BSCoreUtils.h:112
// src: REASONED exchanges the selected fields after reading both values.
void ExchangeQwordFieldsAt0And0(uint64_t* a, uint64_t* b) {
    const uint64_t first = a[0];
    const uint64_t second = b[0];
    b[0] = first;
    a[0] = second;
}

// @f4 0x1426fcde0  VC/type_traits:1790
// Returns the object it is handed unchanged.
void* std_move_BSScript_IComplexType(void* object)
{
    return object;
}

// @f4 0x1426fcdf0
namespace ns_BSScript_IComplexType_scalar_deleting_dtor {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t BSScript_IComplexType_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSScript_IComplexType_scalar_deleting_dtor(void** self, uint32_t flags) {
    *self = BSScript_IComplexType_vftable;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSScript_IComplexType_scalar_deleting_dtor

// @f4 0x1426fce40  bsscript/BSScriptObjectTypeInfo.h:78
namespace ns_BSScript_ObjectTypeInfo_AsThisType {
class IComplexType {
public:
    virtual void Unk00();
    virtual int32_t GetType();  // slot 1
};

// The value when it has type 1, otherwise null.
IComplexType* BSScript_ObjectTypeInfo_AsThisType(IComplexType* apComplexType)
{
    if (apComplexType && apComplexType->GetType() == 1) {
        return apComplexType;
    }
    return 0;
}
}   // namespace ns_BSScript_ObjectTypeInfo_AsThisType

// @f4 0x1426fce70  bsscript/BSScriptStructTypeInfo.h:61
namespace ns_BSScript_StructTypeInfo_AsThisType {
class IComplexType {
public:
    virtual void Unk00();
    virtual int32_t GetType();  // slot 1
};

// The value when it has type 7, otherwise null.
IComplexType* BSScript_StructTypeInfo_AsThisType(IComplexType* apComplexType)
{
    if (apComplexType && apComplexType->GetType() == 7) {
        return apComplexType;
    }
    return 0;
}
}   // namespace ns_BSScript_StructTypeInfo_AsThisType

// @f4 0x142b47900  bsscript/bsscriptconstants.h:46
class BSFixedString;

extern BSFixedString sBaseObjectNameC_BSScriptTypeInfo;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sBaseObjectNameC_BSScriptTypeInfo();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sBaseObjectNameC_BSScriptTypeInfo()
{
    BSFixedString_ctor_char(&sBaseObjectNameC_BSScriptTypeInfo, "ScriptObject");
    atexit_atonexit(atexit_BSScript_Constants_sBaseObjectNameC_BSScriptTypeInfo);
}

// @f4 0x142b47930  bsscript/bsscriptconstants.h:42
namespace ns_init_BSScript_Constants_sEmptyStateNameC_BSScriptTypeInfo {
extern unsigned char str_empty[];
extern unsigned char sEmptyStateNameC_BSScriptTypeInfo[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sEmptyStateNameC_BSScriptTypeInfo();

void init_BSScript_Constants_sEmptyStateNameC_BSScriptTypeInfo()
{
    BSFixedString_ctor_char(sEmptyStateNameC_BSScriptTypeInfo, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sEmptyStateNameC_BSScriptTypeInfo);
}
}   // namespace ns_init_BSScript_Constants_sEmptyStateNameC_BSScriptTypeInfo

// @f4 0x142b47960  bsscript/bsscriptconstants.h:45
namespace ns_init_BSScript_Constants_sSelfVarNameC_BSScriptTypeInfo {
class BSFixedString;

extern BSFixedString sSelfVarNameC_BSScriptTypeInfo;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sSelfVarNameC_BSScriptTypeInfo();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sSelfVarNameC_BSScriptTypeInfo()
{
    BSFixedString_ctor_char(&sSelfVarNameC_BSScriptTypeInfo, "self");
    atexit_atonexit(atexit_BSScript_Constants_sSelfVarNameC_BSScriptTypeInfo);
}
}   // namespace ns_init_BSScript_Constants_sSelfVarNameC_BSScriptTypeInfo

// @f4 0x142b47990  bsscript/bsscriptconstants.h:44
namespace ns_init_BSScript_Constants_sStateVarNameC_BSScriptTypeInfo {
class BSFixedString;

extern BSFixedString sStateVarNameC_BSScriptTypeInfo;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sStateVarNameC_BSScriptTypeInfo();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sStateVarNameC_BSScriptTypeInfo()
{
    BSFixedString_ctor_char(&sStateVarNameC_BSScriptTypeInfo, "::State");
    atexit_atonexit(atexit_BSScript_Constants_sStateVarNameC_BSScriptTypeInfo);
}
}   // namespace ns_init_BSScript_Constants_sStateVarNameC_BSScriptTypeInfo

// @f4 0x142b479c0  bsscript/bsscriptconstants.h:43
namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BSScriptTypeInfo {
extern unsigned char str_empty[];
extern unsigned char sUngroupedPropertyGroupNameC_BSScriptTypeInfo[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BSScriptTypeInfo();

void init_BSScript_Constants_sUngroupedPropertyGroupNameC_BSScriptTypeInfo()
{
    BSFixedString_ctor_char(sUngroupedPropertyGroupNameC_BSScriptTypeInfo, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BSScriptTypeInfo);
}
}   // namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BSScriptTypeInfo

// @f4 0x142c073f0
namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BSScriptTypeInfo {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_BSScriptTypeInfo;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sBaseObjectNameC_BSScriptTypeInfo() { BSFixedString_dtor(&sBaseObjectNameC_BSScriptTypeInfo); }
}   // namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BSScriptTypeInfo

// @f4 0x142c07400
namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BSScriptTypeInfo {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_BSScriptTypeInfo;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sEmptyStateNameC_BSScriptTypeInfo() { BSFixedString_dtor(&sEmptyStateNameC_BSScriptTypeInfo); }
}   // namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BSScriptTypeInfo

// @f4 0x142c07410
namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BSScriptTypeInfo {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_BSScriptTypeInfo;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sSelfVarNameC_BSScriptTypeInfo() { BSFixedString_dtor(&sSelfVarNameC_BSScriptTypeInfo); }
}   // namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BSScriptTypeInfo

// @f4 0x142c07420
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_BSScriptTypeInfo;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sStateVarNameC_BSScriptTypeInfo() { BSFixedString_dtor(&sStateVarNameC_BSScriptTypeInfo); }

// @f4 0x142c07430
namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BSScriptTypeInfo {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_BSScriptTypeInfo;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BSScriptTypeInfo() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_BSScriptTypeInfo); }
}   // namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BSScriptTypeInfo
