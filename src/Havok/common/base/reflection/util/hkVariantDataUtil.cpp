// Functions of Havok/common/base/reflection/util/hkVariantDataUtil in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <windows.h>
#include <time.h>
#include <intrin.h>
#include <cstdint>
#include "havok_base.h"
#include <xmmintrin.h>
#include "types/hkClass.h"
#include "types/hkClassEnum.h"
#include "types/hkCustomAttributes.h"

// @f4 0x141932690  Havok/common/base/reflection/util/hkVariantDataUtil.cpp:28
float hkVariantDataUtil_getReal(int type, const void* data)
{
    switch (type)
    {
    case 0xb:
        return *(const float*)data;
    case 0x20:
    {
        int value = (int)(*(const int16_t*)data) << 16;
        return *(const float*)&value;
    }
    default:
        return 0.0f;
    }
}

// @f4 0x1419326c0  Havok/common/base/reflection/util/hkVariantDataUtil.cpp:41
namespace ns_hkVariantDataUtil_setReal {

struct hkVariantDataUtil
{
    static void setReal(hkClassMember::Type type, void* data, float value);
};

// src: PC_PDB_2019 0x1419326c0
void hkVariantDataUtil::setReal(hkClassMember::Type type, void* data, float value)
{
    switch (type)
    {
    case hkClassMember::TYPE_REAL:
        *(float*)data = value;
        break;
    case hkClassMember::TYPE_HALF:
    {
        union { float f; int i; } u;
        u.f = value;
        *(short*)data = (short)(u.i >> 16);
        break;
    }
    default:
        break;
    }
}
}   // namespace ns_hkVariantDataUtil_setReal

// @f4 0x1419326f0  Havok/common/base/reflection/util/hkVariantDataUtil.cpp:62
namespace ns_hkVariantDataUtil_setHalf {
class hkClassMember
{
public:
    enum Type {
        TYPE_HALF_VECTOR = 0xb,
        TYPE_HALF = 0x20
    };
};

class hkHalf
{
public:
    short m_value;
};

struct hkVariantDataUtil
{
    static void setHalf(hkClassMember::Type type, void* data, hkHalf value);
};

// src: PC_PDB_2019 0x1419326f0
void hkVariantDataUtil::setHalf(hkClassMember::Type type, void* data, hkHalf value)
{
    switch (type) {
    case hkClassMember::TYPE_HALF_VECTOR:
        *static_cast<int*>(data) = static_cast<int>(value.m_value) << 16;
        break;
    case hkClassMember::TYPE_HALF:
        *static_cast<short*>(data) = value.m_value;
        break;
    }
}
}   // namespace ns_hkVariantDataUtil_setHalf

// @f4 0x141932710  Havok/common/base/reflection/util/hkVariantDataUtil.cpp:83
namespace ns_hkVariantDataUtil_getInt {
struct hkVariantDataUtil { static __int64 getInt(hkClassMember::Type type,const void* data); };
// src: PC_PDB_2019 0x141932710
__int64 hkVariantDataUtil::getInt(hkClassMember::Type type,const void* data) {
 switch(type) {
 case hkClassMember::TYPE_BOOL:
 case hkClassMember::TYPE_CHAR:
 case hkClassMember::TYPE_INT8: return *static_cast<const signed char*>(data);
 case hkClassMember::TYPE_UINT8: return *static_cast<const unsigned char*>(data);
 case hkClassMember::TYPE_INT16: return *static_cast<const short*>(data);
 case hkClassMember::TYPE_UINT16: return *static_cast<const unsigned short*>(data);
 case hkClassMember::TYPE_INT32: return *static_cast<const int*>(data);
 case hkClassMember::TYPE_UINT32: return *static_cast<const unsigned int*>(data);
 case hkClassMember::TYPE_INT64:
 case hkClassMember::TYPE_UINT64:
 case hkClassMember::TYPE_ULONG: return *static_cast<const __int64*>(data);
 default: return 0;
 }
}
}   // namespace ns_hkVariantDataUtil_getInt

// @f4 0x1419327a0  Havok/common/base/reflection/util/hkVariantDataUtil.cpp:109
namespace ns_hkVariantDataUtil_getInt_2 {
// Havok variant-data utility types. The shared headers do not declare them.
// src: PC_PDB_2019 0x1419327a0


struct hkVariantDataUtil
{
    static __int64 getInt(hkClassMember::Type type, hkClassMember::Type subType, const void* data);
    static __int64 getInt(hkClassMember::Type type, const void* data);
};

__int64 hkVariantDataUtil::getInt(hkClassMember::Type type, hkClassMember::Type subType, const void* data)
{
    hkClassMember::Type actualType = subType;
    if (type == hkClassMember::TYPE_ENUM || type == hkClassMember::TYPE_FLAGS)
        return getInt(actualType, data);
    return getInt(type, data);
}
}   // namespace ns_hkVariantDataUtil_getInt_2

// @f4 0x1419327c0  Havok/common/base/reflection/util/hkVariantDataUtil.cpp:122
namespace ns_hkVariantDataUtil_setInt {
// Havok 2014.1 hkVariantDataUtil.h

class hkVariantDataUtil
{
	public:
		static void __cdecl setInt( hkClassMember::Type type, void* data, hkInt64 value );
};

// src: PC_PDB_2019 0x1419327c0
void __cdecl hkVariantDataUtil::setInt( hkClassMember::Type type, void* data, hkInt64 value )
{
	switch ( type )
	{
		case hkClassMember::TYPE_BOOL:
		{
			*(hkBool*)data = ( value != 0 );
			break;
		}
		case hkClassMember::TYPE_CHAR:
		case hkClassMember::TYPE_INT8:
		case hkClassMember::TYPE_UINT8:
		{
			*(hkUint8*)data = hkUint8( value );
			break;
		}
		case hkClassMember::TYPE_INT16:
		case hkClassMember::TYPE_UINT16:
		{
			*(hkUint16*)data = hkUint16( value );
			break;
		}
		case hkClassMember::TYPE_INT32:
		case hkClassMember::TYPE_UINT32:
		{
			*(hkUint32*)data = hkUint32( value );
			break;
		}
		case hkClassMember::TYPE_INT64:
		case hkClassMember::TYPE_UINT64:
		case hkClassMember::TYPE_ULONG:
		{
			*(hkInt64*)data = value;
			break;
		}
		default: break;
	}
}
}   // namespace ns_hkVariantDataUtil_setInt

// @f4 0x141932840  Havok/common/base/reflection/util/hkVariantDataUtil.cpp:185
void hkVariantDataUtil_setInt(int code, void* arg, void* arg2);

void hkVariantDataUtil_setInt_2(int code, int value, void* arg, void* arg2)
{
    if (code == 0x18 || code == 0x1f)
        hkVariantDataUtil_setInt(value, arg, arg2);
    else
        hkVariantDataUtil_setInt(code, arg, arg2);
}

// @f4 0x141932870  Havok/common/base/reflection/util/hkVariantDataUtil.cpp:203
// src: PC_PDB_2019 0x141932870
unsigned long long hkVariantDataUtil_getString(int code, void* p) {
    switch (code) { case 0x1d: return *(unsigned long long*)p; case 0x21: return *(unsigned long long*)p & 0xfffffffffffffffeULL; default: return 0; }
}

// @f4 0x141932890  Havok/common/base/reflection/util/hkVariantDataUtil.cpp:217
namespace ns_hkVariantDataUtil_setString {
// src: PC_PDB_2019 0x141932890



struct hkVariantDataUtil
{
    static void setString(hkClassMember::Type type, void* data, const char* value);
};

void hkVariantDataUtil::setString(hkClassMember::Type type, void* data, const char* value)
{
    switch (type)
    {
    case hkClassMember::TYPE_CSTRING:
        *(const char**)data = value;
        break;
    case hkClassMember::TYPE_STRINGPTR:
        *(hkStringPtr*)data = value;
        break;
    }
}
}   // namespace ns_hkVariantDataUtil_setString

// @f4 0x1419328c0  Havok/common/base/reflection/util/hkVariantDataUtil.cpp:238
namespace ns_hkVariantDataUtil_needsConstruction {
typedef uint8_t hkUint8;
typedef uint32_t hkUint32;


template<typename ENUM, typename STORAGE>
class hkEnum
{
public:
    ENUM get() const { return static_cast<ENUM>(m_storage); }

    STORAGE m_storage;
};

class hkClass
{
public:
    const char* getName() const;
};

class hkClassEnum;
class hkClassMember
{
public:
    enum Type
    {
        TYPE_POINTER = 20,
        TYPE_ARRAY = 22,
        TYPE_STRUCT = 25,
        TYPE_VARIANT = 28,
        TYPE_STRINGPTR = 33
    };

    Type getType() const { return m_type.get(); }
    const hkClass* getClass() const;

    const char* m_name;
    const hkClass* m_class;
    const hkClassEnum* m_enum;
    hkEnum<Type, hkUint8> m_type;
    hkEnum<Type, hkUint8> m_subtype;
};

class hkTypeInfo
{
public:
    typedef void (*FinishLoadedObjectFunction)(void*, int);
    typedef void (*CleanupLoadedObjectFunction)(void*);

    const char* m_typeName;
    const char* m_scopedName;
    FinishLoadedObjectFunction m_finishLoadedObjectFunction;
    CleanupLoadedObjectFunction m_cleanupLoadedObjectFunction;
};


class hkTypeInfoRegistry : public hkReferencedObject
{
public:
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual const hkTypeInfo* getTypeInfo(const char* typeName) const;
};

class hkVariantDataUtil
{
public:
    static hkBool needsConstruction(const hkTypeInfoRegistry* infoReg, hkClassMember& mem);
};

// Whether a member must be constructed in place: pointers, arrays, variants and string pointers always; structs only
// when their registered type has finish/cleanup functions.
// src: PC_PDB_2019 0x1419328c0
hkBool hkVariantDataUtil::needsConstruction(const hkTypeInfoRegistry* infoReg, hkClassMember& mem)
{
    switch (mem.getType())
    {
    case hkClassMember::TYPE_POINTER:
    case hkClassMember::TYPE_ARRAY:
    case hkClassMember::TYPE_VARIANT:
    case hkClassMember::TYPE_STRINGPTR:
        return true;
    case hkClassMember::TYPE_STRUCT:
    {
        const hkTypeInfo* info = infoReg->getTypeInfo(mem.getClass()->getName());
        return info && (info->m_cleanupLoadedObjectFunction || info->m_finishLoadedObjectFunction);
    }
    default:
        return false;
    }
}
}   // namespace ns_hkVariantDataUtil_needsConstruction

// @f4 0x141932980  Havok/common/base/reflection/util/hkVariantDataUtil.cpp:262
namespace ns_hkVariantDataUtil_newInstance {
// src: PC_PDB_2019 0x141932980
// Original: Havok/Common/Base/Reflection/Util/hkVariantDataUtil.cpp
// static void hkVariantDataUtil::newInstance(hkClass const& cls, void* data)

class hkBool { public: bool m_value; };

class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;
struct hkClass
{
    const char*      m_name;                     // +0x00
    const hkClass*   m_parent;                   // +0x08
    int              m_objectSize;               // +0x10
    int              m_numImplementedInterfaces; // +0x14
    const hkClassEnum*      m_declaredEnums;            // +0x18
    int              m_numDeclaredEnums;         // +0x20
    const hkClassMember*      m_declaredMembers;          // +0x28
    int              m_numDeclaredMembers;       // +0x30
    const void*      m_defaults;                 // +0x38
    const hkCustomAttributes*      m_attributes;               // +0x40
    unsigned int     m_flags;                    // +0x48
    int              m_describedVersion;         // +0x4c

    hkBool hasVtable() const;                    // 0x1414ffaa0 (by value, thiscall)
};

extern int hkClass_getObjectSize(const hkClass* cls);        // hkClass::getObjectSize() const -> size_t
extern int hkString_memSet(void* p, int c, int n);     // hkString::memCmp (result unused here)

struct VariantData                                    // the freshly-allocated object that `data` points at
{
    void*        vtable;      // +0x00
    unsigned int header;      // +0x08  word written as (objectSize << 16) | 1
};

// src: PC_PDB_2019 0x141932980
// Original: static void hkVariantDataUtil::newInstance(hkClass const& cls, void* data)
class hkVariantDataUtil                                   // PDB: size-1 utility class owning static newInstance
{
public:
    static void newInstance(const hkClass& cls, void* data);   // 0x141932980
};

// src: PC_PDB_2019 0x141932980
void hkVariantDataUtil::newInstance(const hkClass& cls, void* data)
{
    hkString_memSet(data, 0, hkClass_getObjectSize(&cls));

    if (cls.hasVtable().m_value)
    {
        unsigned int header = ((unsigned int)hkClass_getObjectSize(&cls) << 16) | 1u;
        long* pw = (long*)&((VariantData*)data)->header;
        for (;;) {
            long cur = *pw;
            if (_InterlockedCompareExchange(pw, (long)header, cur) != cur) continue;   // retry while exchange failed (folds to the cmpxchg ZF)
            break;
        }
    }
}
}   // namespace ns_hkVariantDataUtil_newInstance

// @f4 0x1419329f0  Havok/common/base/reflection/util/hkVariantDataUtil.cpp:305
namespace ns_hkVariantDataUtil_deleteInstance {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
extern uint64_t hkClass_getName(uint64_t);
extern void hkTypeInfo_cleanupLoadedObject(uint64_t, uint64_t);

void hkVariantDataUtil_deleteInstance(int64_t *infoReg,uint64_t cls,uint64_t data)
{
  uint64_t name;
  int64_t value2;

  value2 = *infoReg;
  name = hkClass_getName((uint64_t)(cls));
  value2 = ((Callback2R)(*(uint64_t *)(value2 + 0x40)))((uint64_t)(infoReg), (uint64_t)(name));
  if ((value2 != 0) && (*(int64_t *)(value2 + 0x10) != 0)) {
    hkTypeInfo_cleanupLoadedObject((uint64_t)(value2), (uint64_t)(data));
  }
  return;
}
}   // namespace ns_hkVariantDataUtil_deleteInstance

// @f4 0x141932a50  Havok/common/base/reflection/util/hkVariantDataUtil.cpp:279
namespace ns_hkVariantDataUtil_finishObject {
class hkTypeInfo;

class hkClassMember;

class hkTypeInfoRegistry {
public:
    virtual ~hkTypeInfoRegistry();
    virtual void registerTypeInfo(const hkTypeInfo* typeInfo);
    virtual void merge(const hkTypeInfoRegistry& other);
    virtual const hkTypeInfo* cleanupLoadedObject(void* obj, const char* className) const;
    virtual const hkTypeInfo* finishLoadedObject(void* obj, const char* className) const;
    virtual void vtableSlot5();
    virtual void vtableSlot6();
    virtual void vtableSlot7();
    virtual const hkTypeInfo* getTypeInfo(const char* name) const;
};


class hkTypeInfo : public hkReferencedObject {
public:
    void* m_finishData;
};

void hkTypeInfo_finishLoadedObject(const hkTypeInfo* typeInfo, void* data, int flag);

class hkVariantDataUtil {
public:
    static void finishObject(const hkTypeInfoRegistry* infoReg, const hkClass& cls, void* data);
};

// src: PC_PDB_2019 0x141932a50
void hkVariantDataUtil::finishObject(const hkTypeInfoRegistry* infoReg, const hkClass& cls, void* data)
{
    const hkTypeInfo* typeInfo = infoReg->getTypeInfo(cls.getName());
    if (typeInfo && typeInfo->m_finishData) {
        hkTypeInfo_finishLoadedObject(typeInfo, data, 1);
    }
}
}   // namespace ns_hkVariantDataUtil_finishObject

// @f4 0x141932ab0  Havok/common/base/reflection/util/hkVariantDataUtil.cpp:292
namespace ns_hkVariantDataUtil_finishObjectWithoutTracker {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
extern uint64_t hkClass_getName(uint64_t);
extern void hkTypeInfo_finishLoadedObjectWithoutTracker(uint64_t, uint64_t, uint64_t);

void hkVariantDataUtil_finishObjectWithoutTracker(int64_t *infoReg,uint64_t cls,uint64_t data)
{
  uint64_t name;
  int64_t value2;

  value2 = *infoReg;
  name = hkClass_getName((uint64_t)(cls));
  value2 = ((Callback2R)(*(uint64_t *)(value2 + 0x40)))((uint64_t)(infoReg), (uint64_t)(name));
  if ((value2 != 0) && (*(int64_t *)(value2 + 0x10) != 0)) {
    hkTypeInfo_finishLoadedObjectWithoutTracker((uint64_t)(value2), (uint64_t)(data), (uint64_t)(1));
  }
  return;
}
}   // namespace ns_hkVariantDataUtil_finishObjectWithoutTracker

// @f4 0x141932b10  Havok/common/base/reflection/util/hkVariantDataUtil.cpp:315
namespace ns_hkVariantDataUtil_newArray {

class hkTypeInfo
{
public:
    char pad00[0x10];
    void* m_finishLoadedObjectFunction;     // 0x10
};

class hkTypeInfoRegistry
{
public:
    virtual void Slot0(); virtual void Slot1(); virtual void getClassType(); virtual void deleteThisReferencedObject();
    virtual void registerTypeInfo(); virtual void finishLoadedObject(); virtual void cleanupLoadedObject(); virtual void merge();
    virtual const hkTypeInfo* getTypeInfo(const char* name) const;
};

void hkString_memSet(void* dst, int value, int size);
void hkTypeInfo_finishLoadedObjectWithoutTracker(const hkTypeInfo* info, void* object, int finishFlag);

struct hkVariantDataUtil
{
    static void newArray(const hkTypeInfoRegistry* infoReg, const hkClass& cls, void* array, int size, int stride);
};

// src: PC_PDB_2019 0x141932b10
void hkVariantDataUtil::newArray(const hkTypeInfoRegistry* infoReg, const hkClass& cls, void* array, int size, int stride)
{
    const hkTypeInfo* typeInfo = infoReg->getTypeInfo(cls.getName());
    if (typeInfo)
    {
        char* p = (char*)array;
        for (int i = 0; i < size; i++)
        {
            hkString_memSet(p, 0, cls.getObjectSize());
            if (typeInfo->m_finishLoadedObjectFunction)
                hkTypeInfo_finishLoadedObjectWithoutTracker(typeInfo, p, 1);
            p += stride;
        }
    }
}
}   // namespace ns_hkVariantDataUtil_newArray

// @f4 0x141932ca0  Havok/common/base/reflection/util/hkVariantDataUtil.cpp:337
namespace ns_hkVariantDataUtil_finishObjectArray {
class hkTypeInfo
{
public:
    void finishLoadedObjectWithoutTracker(void* obj, int finishFlag) const;

    char pad00[0x10];
    void* m_finishLoadedObjectFunction;     // 0x10
};

class hkClass
{
public:
    const char* getName() const;
};

class hkTypeInfoRegistry
{
public:
    virtual void Unknown00();
    virtual void Unknown08();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void registerTypeInfo();
    virtual void finishLoadedObject();
    virtual void cleanupLoadedObject();
    virtual void merge();
    virtual const hkTypeInfo* getTypeInfo(const char* name) const;     // 0x40
};

struct hkVariantDataUtil
{
    // src: PC_PDB_2019 0x141932ca0
    static void finishObjectArray(const hkTypeInfoRegistry* infoReg, const hkClass& cls, void* array, int size, int stride);
};

void hkVariantDataUtil::finishObjectArray(const hkTypeInfoRegistry* infoReg, const hkClass& cls, void* array, int size, int stride)
{
    const hkTypeInfo* info = infoReg->getTypeInfo(cls.getName());
    if (info && info->m_finishLoadedObjectFunction && 0 < size)
    {
        for (int i = 0; i < size; i++)
        {
            info->finishLoadedObjectWithoutTracker(array, 1);
            array = (char*)array + stride;
        }
    }
}
}   // namespace ns_hkVariantDataUtil_finishObjectArray

// @f4 0x141932d30  Havok/common/base/reflection/util/hkVariantDataUtil.cpp:401
namespace ns_hkVariantDataUtil_deleteArray {
class hkTypeInfo
{
public:
    void cleanupLoadedObject(void* obj) const;

    char pad00[0x10];
    void* m_cleanupFunction;        // 0x10
};

class hkClass
{
public:
    const char* getName() const;
};

class hkTypeInfoRegistry
{
public:
    virtual void Unknown00();
    virtual void Unknown08();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void registerTypeInfo();
    virtual void finishLoadedObject();
    virtual void cleanupLoadedObject();
    virtual void merge();
    virtual const hkTypeInfo* finishLoadedObjectInfo(const char* name) const;     // 0x40
};

struct hkVariantDataUtil
{
    // src: PC_PDB_2019 0x141932d30
    static void deleteArray(const hkTypeInfoRegistry* infoReg, const hkClass& cls, void* array, int size, int stride);
};

void hkVariantDataUtil::deleteArray(const hkTypeInfoRegistry* infoReg, const hkClass& cls, void* array, int size, int stride)
{
    const hkTypeInfo* info = infoReg->finishLoadedObjectInfo(cls.getName());
    if (info && info->m_cleanupFunction && 0 < size)
    {
        for (int i = 0; i < size; i++)
        {
            info->cleanupLoadedObject(array);
            array = (char*)array + stride;
        }
    }
}
}   // namespace ns_hkVariantDataUtil_deleteArray

// @f4 0x141932dc0  Havok/common/base/reflection/util/hkVariantDataUtil.cpp:418
namespace ns_hkVariantDataUtil_deleteArray_hkClassMember {
// src: PC_PDB_2019 0x141932dc0

class hkTypeInfoRegistry;
class hkClass;



class hkVariantDataUtil {
public:
    static void deleteArray(hkTypeInfoRegistry const* infoReg, hkClass const& cls, void* array, int size, int stride);
    static void deleteArray(hkTypeInfoRegistry const* infoReg, hkClassMember::Type type, hkClass const* cls, void* array, int size, int stride);
};

void hkVariantDataUtil::deleteArray(hkTypeInfoRegistry const* infoReg, hkClassMember::Type type, hkClass const* cls, void* array, int size, int stride)
{
    switch (type)
    {
    case hkClassMember::TYPE_STRUCT:
        deleteArray(infoReg, *cls, array, size, stride);
        break;

    case hkClassMember::TYPE_STRINGPTR:
    {
        char* cur = (char*)array;
        for (int i = 0; i < size; ++i)
        {
            ((hkStringPtr*)cur)->~hkStringPtr();
            cur += stride;
        }
        break;
    }

    default:
        break;
    }
}
}   // namespace ns_hkVariantDataUtil_deleteArray_hkClassMember

// @f4 0x141932e40  Havok/common/base/reflection/util/hkVariantDataUtil.cpp:443
namespace ns_hkVariantDataUtil_clearArray {
class hkClass;
class hkTypeInfoRegistry;
struct PendingState {
    uint32_t* data;
    uint32_t count;
};

int hkVariantDataUtil_calcElementSize(uint32_t count, void* ptr);
void hkVariantDataUtil_deleteArray(void* target, uint32_t count, void* ptr, uint32_t* data, uint32_t count2, int result);

void hkVariantDataUtil_clearArray(void* infoReg, PendingState* arrayIn, uint32_t type, void* cls)
{
    if (arrayIn->count != 0)
    {
        int result = hkVariantDataUtil_calcElementSize(type, cls);
        hkVariantDataUtil_deleteArray(infoReg, type, cls, arrayIn->data, arrayIn->count, result);
        arrayIn->count = 0;
    }
}
}   // namespace ns_hkVariantDataUtil_clearArray

// @f4 0x141932eb0  Havok/common/base/reflection/util/hkVariantDataUtil.cpp:459
namespace ns_hkVariantDataUtil_setArraySize {
class hkMemoryAllocator;

struct hkContainerHeapAllocator
{
    // hkContainerHeapAllocator::s_alloc
    static hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
};


class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int elemSize);
};


class hkClass;
class hkTypeInfoRegistry;


class hkVariantDataUtil
{
public:
    static int calcElementSize(hkClassMember::Type type, const hkClass* cls);
    static void newArray(const hkTypeInfoRegistry* infoReg, hkClassMember::Type type, const hkClass* cls, void* array, int size, int stride);
    static void deleteArray(const hkTypeInfoRegistry* infoReg, hkClassMember::Type type, const hkClass* cls, void* array, int size, int stride);
    static void* setArraySize(const hkTypeInfoRegistry* infoReg, void* arrayIn, hkClassMember::Type type, const hkClass* cls, int size);
};

// Resizes a reflected hkArray of the given member type: destroys the dropped elements or constructs the new ones.
// Returns the data pointer.
// src: PC_PDB_2019 0x141932eb0
void* hkVariantDataUtil::setArraySize(const hkTypeInfoRegistry* infoReg, void* arrayIn, hkClassMember::Type type, const hkClass* cls, int size)
{
    hkArray<char, hkContainerHeapAllocator>& array = *static_cast<hkArray<char, hkContainerHeapAllocator>*>(arrayIn);
    const int oldSize = array.getSize();
    if (oldSize == size)
        return array.begin();

    const int eleSize = calcElementSize(type, cls);
    if (size < array.getSize())
    {
        deleteArray(infoReg, type, cls, array.begin() + eleSize * size, oldSize - size, eleSize);
    }
    else
    {
        if (array.getCapacity() < size)
            hkArrayUtil::_reserve(hkContainerHeapAllocator::hkContainerHeapAllocator_s_alloc, &array, size, eleSize);
        newArray(infoReg, type, cls, array.begin() + eleSize * oldSize, size - oldSize, eleSize);
    }
    array.setSizeUnchecked(size);
    return array.begin();
}
}   // namespace ns_hkVariantDataUtil_setArraySize

// @f4 0x141932fa0  Havok/common/base/reflection/util/hkVariantDataUtil.cpp:491
namespace ns_hkVariantDataUtil_getArraySize {
// src: PC_PDB_2019 0x141932fa0  static int hkVariantDataUtil::getArraySize(void* arrayIn)
struct hkArrayBase
{
    void** vtbl;              // 0x00
    int size;                 // 0x08
    int hkVariantDataUtil_getArraySize() const;
};

int hkArrayBase::hkVariantDataUtil_getArraySize() const
{
    return size;
}
}   // namespace ns_hkVariantDataUtil_getArraySize

// @f4 0x141932fb0  Havok/common/base/reflection/util/hkVariantDataUtil.cpp:497
// addr: 0x141932fb0
// src: reasoned


extern uint8_t hkContainerHeapAllocator_s_alloc;

int hkVariantDataUtil_calcElementSize(int type, const void* klass);
hkResult hkArrayUtil_reserve(uint8_t& alloc, void* array, int numElem, int sizeElem);

void* hkVariantDataUtil_reserveArray(void* array, int type, const void* klass, int numElem)
{
    int elemSize = hkVariantDataUtil_calcElementSize(type, klass);
    hkArrayUtil_reserve(hkContainerHeapAllocator_s_alloc, array, numElem, elemSize);
    return *(void**)array;
}

// @f4 0x141933000  Havok/common/base/reflection/util/hkVariantDataUtil.cpp:23
extern uint64_t hkClass_getObjectSize(uint64_t);
extern uint64_t hkClassMember_getClassMemberTypeProperties(void);

uint64_t hkVariantDataUtil_calcElementSize(int type,uint64_t cls)
{
  uint64_t objectSize;
  int64_t classMemberTypeProperties;

  if (type == 0x19) {
    objectSize = hkClass_getObjectSize((uint64_t)(cls));
    return objectSize;
  }
  classMemberTypeProperties = hkClassMember_getClassMemberTypeProperties();
  return (uint64_t)(uint32_t)(int)*(short *)(classMemberTypeProperties + 0x10);
}

// @f4 0x141933030  Havok/common/base/reflection/util/hkVariantDataUtil.cpp:507
namespace ns_hkVariantDataUtil_calcNumReals {

class hkVariantDataUtil
{
public:
    static int calcNumReals(hkClassMember::Type type, int tupleSize);
};

// src: PC_PDB_2019 0x141933030
int hkVariantDataUtil::calcNumReals(hkClassMember::Type type, int tupleSize)
{
    if (tupleSize <= 0)
    {
        tupleSize = 1;
    }
    switch (type)
    {
        case hkClassMember::TYPE_REAL:
        case hkClassMember::TYPE_HALF:
            return tupleSize;
        case hkClassMember::TYPE_VECTOR4:
        case hkClassMember::TYPE_QUATERNION:
            return tupleSize * 4;
        case hkClassMember::TYPE_MATRIX3:
        case hkClassMember::TYPE_ROTATION:
        case hkClassMember::TYPE_QSTRANSFORM:
            return tupleSize * 12;
        case hkClassMember::TYPE_MATRIX4:
        case hkClassMember::TYPE_TRANSFORM:
            return tupleSize * 16;
        default:
            return 0;
    }
}
}   // namespace ns_hkVariantDataUtil_calcNumReals

// @f4 0x1419330b0  Havok/common/base/reflection/util/hkVariantDataUtil.cpp:544
namespace ns_hkVariantDataUtil_setReals {
typedef int16_t hkInt16;
typedef float hkReal;



class hkVariantDataUtil
{
public:
    static int calcNumReals(hkClassMember::Type type, int tupleSize);
    static void setReals(hkClassMember::Type type, int tupleSize, const hkReal* src, void* data, int numRealsIn);
};

// Stores floats into a real or half-float member (all of its values when numRealsIn is negative).
// src: PC_PDB_2019 0x1419330b0
void hkVariantDataUtil::setReals(hkClassMember::Type type, int tupleSize, const hkReal* src, void* data, int numRealsIn)
{
    const int numReals = calcNumReals(type, tupleSize);
    numRealsIn = (numRealsIn < 0) ? numReals : numRealsIn;
    if (numRealsIn > numReals)
        return;

    if (type == hkClassMember::TYPE_HALF)
    {
        hkHalf* dst = static_cast<hkHalf*>(data);
        for (int i = 0; i < numRealsIn; i++)
            dst[i] = src[i];
    }
    else
    {
        hkReal* dst = static_cast<hkReal*>(data);
        for (int i = 0; i < numRealsIn; i++)
            dst[i] = src[i];
    }
}
}   // namespace ns_hkVariantDataUtil_setReals

// @f4 0x141933250  Havok/common/base/reflection/util/hkVariantDataUtil.cpp:571
namespace ns_hkVariantDataUtil_getReals {
typedef uint8_t hkUint8;
typedef int16_t hkInt16;
typedef float hkReal;








class hkVariantDataUtil
{
public:
    static int calcNumReals(hkClassMember::Type type, int tupleSize);
    static const hkReal* getReals(hkClassMember::Type type, int tupleSize, const void* data, hkArray<hkUint8, hkContainerHeapAllocator>& buffer);
};

// The member's values as floats: half floats are expanded into buffer, real members are returned in place. Null for a
// non-real member.
// src: PC_PDB_2019 0x141933250
const hkReal* hkVariantDataUtil::getReals(hkClassMember::Type type, int tupleSize, const void* data, hkArray<hkUint8, hkContainerHeapAllocator>& buffer)
{
    const int numReals = calcNumReals(type, tupleSize);
    if (numReals <= 0)
        return 0;

    if (type == hkClassMember::TYPE_HALF)
    {
        buffer.setSize(numReals * int(sizeof(hkReal)));
        hkReal* dst = reinterpret_cast<hkReal*>(buffer.begin());
        const hkHalf* src = static_cast<const hkHalf*>(data);
        for (int i = 0; i < numReals; i++)
            dst[i] = src[i];
        return dst;
    }
    return static_cast<const hkReal*>(data);
}
}   // namespace ns_hkVariantDataUtil_getReals

// @f4 0x1419333a0  Havok/common/base/reflection/util/hkVariantDataUtil.cpp:665
namespace ns_hkVariantDataUtil_getObject {
class hkClass;
class hkVtableClassRegistry;
class hkClassNameRegistry;



class hkVariantDataUtil
{
public:
    static hkVariant getObject(hkClassMember::Type type, const hkClass* klass, const hkVtableClassRegistry* vtableReg, const hkClassNameRegistry* classReg, const void* data);
    static hkVariant getVariantWithMostDerivedClass(const hkClass* klass, const void* obj, const hkVtableClassRegistry* vtableReg, const hkClassNameRegistry* classReg);
};

// src: PC_PDB_2019 0x1419333a0
hkVariant hkVariantDataUtil::getObject(hkClassMember::Type type, const hkClass* cls, const hkVtableClassRegistry* vtableReg, const hkClassNameRegistry* classReg, const void* data)
{
    switch (type)
    {
    case hkClassMember::TYPE_POINTER:
        return getVariantWithMostDerivedClass(cls, *static_cast<void* const*>(data), vtableReg, classReg);
    case hkClassMember::TYPE_STRUCT:
        return getVariantWithMostDerivedClass(cls, data, vtableReg, classReg);
    case hkClassMember::TYPE_VARIANT:
        return *static_cast<const hkVariant*>(data);
    default:
        {
            hkVariant v;
            v.m_object = 0;
            v.m_class = 0;
            return v;
        }
    }
}
}   // namespace ns_hkVariantDataUtil_getObject

// @f4 0x141933440  Havok/common/base/reflection/util/hkVariantDataUtil.cpp:624
namespace ns_hkVariantDataUtil_findMostDerivedClass {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint64_t hkClass_getName(uint64_t);

void hkVariantDataUtil_findMostDerivedClass(uint64_t object,int64_t *vtable,int64_t *classReg)
{
  int64_t value1;
  int64_t value2;
  uint64_t name;

  value2 = ((Callback2R)(*(uint64_t *)(*vtable + 0x30)))((uint64_t)(vtable), (uint64_t)(object));
  if (value2 != 0) {
    value1 = *classReg;
    name = hkClass_getName((uint64_t)(value2));
    ((Callback2V)(*(uint64_t *)(value1 + 0x28)))((uint64_t)(classReg), (uint64_t)(name));
  }
  return;
}
}   // namespace ns_hkVariantDataUtil_findMostDerivedClass

// @f4 0x1419335d0  Havok/common/base/reflection/util/hkVariantDataUtil.cpp:692
namespace ns_hkVariantDataUtil_setPointer {
class hkBool {
public:
    hkBool(bool b) : m_bool(b ? 1 : 0) {}
    operator bool() const { return m_bool != 0; }
    char m_bool;
};

class hkClass {
public:
    hkBool hasVtable() const;
};


struct hkVariantDataUtil {
    static void setPointer(const hkClass& cls, void* obj, void** dst, hkBool isReferenced);
};

// src: PC_PDB_2019 0x1419335d0
void hkVariantDataUtil::setPointer(const hkClass& cls, void* obj, void** dst, hkBool isReferenced)
{
    if (cls.hasVtable().m_bool && isReferenced.m_bool)
    {
        hkReferencedObject* n = (hkReferencedObject*)obj;
        if (n)
            n->addReference();
        hkReferencedObject* o = (hkReferencedObject*)*dst;
        if (o)
            o->removeReference();
    }
    *dst = obj;
}
}   // namespace ns_hkVariantDataUtil_setPointer

// @f4 0x141933680  Havok/common/base/reflection/util/hkVariantDataUtil.cpp:712
namespace ns_hkVariantDataUtil_calcBasicElementSize {
class hkClass;
struct Form {
    uint64_t unk00;
    uint64_t unk08;
    int16_t unk10;
};

void* hkClassMember_getClassMemberTypeProperties(int type);
int hkClass_getObjectSize(void* arg);

int64_t hkVariantDataUtil_calcBasicElementSize(int type, void* klass)
{
    if (type != 0x19) {
        Form* form = (Form*)hkClassMember_getClassMemberTypeProperties(type);
        return form->unk10;
    }
    return hkClass_getObjectSize(klass);
}
}   // namespace ns_hkVariantDataUtil_calcBasicElementSize

// @f4 0x1419336b0  Havok/common/base/reflection/util/hkVariantDataUtil.cpp:729
namespace ns_hkVariantDataUtil_calcElementSize_int {
typedef size_t hk_size_t;

class hkClass;


class hkVariantDataUtil
{
public:
    static hk_size_t calcBasicElementSize(hkClassMember::Type type, const hkClass* klass);
    static hk_size_t calcElementSize(hkClassMember::Type type, hkClassMember::Type subType, const hkClass* klass, int tupleSize);
};

// Size of one member of this type: an array member is the hkArray itself; enums and flags use their storage type.
// src: PC_PDB_2019 0x1419336b0
hk_size_t hkVariantDataUtil::calcElementSize(hkClassMember::Type type, hkClassMember::Type subType, const hkClass* klass, int tupleSize)
{
    hk_size_t size;
    switch (type)
    {
    case hkClassMember::TYPE_ARRAY:
        return 16;  // sizeof(hkArray<char>)
    case hkClassMember::TYPE_ENUM:
    case hkClassMember::TYPE_FLAGS:
        size = calcBasicElementSize(subType, klass);
        break;
    default:
        size = calcBasicElementSize(type, klass);
        break;
    }
    if (tupleSize > 0)
        size *= tupleSize;
    return size;
}
}   // namespace ns_hkVariantDataUtil_calcElementSize_int

// @f4 0x141933700  Havok/common/base/reflection/util/hkVariantDataUtil.cpp:759
namespace ns_hkVariantDataUtil_convertTypeToInt32Array {
// src: PC_PDB_2019 0x141933700
// src: PC_PDB_2019 0x141933700


extern "C" void __cdecl hkString_memCpy(void* dst, const void* src, int numBytes);

struct hkVariantDataUtil {
    static void __cdecl convertBoolToTypeArray(const hkBool* src, hkClassMember::Type dstType, void* dst, int numElements);
    static void __cdecl convertInt64ToTypeArray(const int64_t* src, hkClassMember::Type dstType, void* dst, int numElements);
    static void __cdecl convertTypeToInt32Array(hkClassMember::Type type, const void* src, void* dst, int numElements);
};

void __cdecl hkVariantDataUtil::convertTypeToInt32Array(hkClassMember::Type srcType, const void* srcIn, void* dst, int size) {
    int32_t* out = (int32_t*)dst;
    switch (srcType) {
        case hkClassMember::TYPE_BOOL:
            convertBoolToTypeArray((const hkBool*)srcIn, hkClassMember::TYPE_INT32, dst, size);
            break;
        case hkClassMember::TYPE_INT32:
        case hkClassMember::TYPE_UINT32:
            hkString_memCpy(dst, srcIn, size * 4);
            break;
        case hkClassMember::TYPE_INT64:
        case hkClassMember::TYPE_UINT64:
            convertInt64ToTypeArray((const int64_t*)srcIn, hkClassMember::TYPE_INT32, dst, size);
            break;
        case hkClassMember::TYPE_CHAR:
            for (int i = 0; i < size; ++i) out[i] = ((const int8_t*)srcIn)[i];
            break;
        case hkClassMember::TYPE_INT8:
            for (int i = 0; i < size; ++i) out[i] = ((const int8_t*)srcIn)[i];
            break;
        case hkClassMember::TYPE_UINT8:
            for (int i = 0; i < size; ++i) out[i] = ((const uint8_t*)srcIn)[i];
            break;
        case hkClassMember::TYPE_INT16:
            for (int i = 0; i < size; ++i) out[i] = ((const int16_t*)srcIn)[i];
            break;
        case hkClassMember::TYPE_UINT16:
            for (int i = 0; i < size; ++i) out[i] = ((const uint16_t*)srcIn)[i];
            break;
        default:
            break;
    }
}
}   // namespace ns_hkVariantDataUtil_convertTypeToInt32Array

// @f4 0x141933850  Havok/common/base/reflection/util/hkVariantDataUtil.cpp:803
extern "C" {
    void hkVariantDataUtil_convertTypeToBoolArray(int mode, const void* src, void* dst, int count);
    void hkString_memCpy(void* dst, const void* src, int bytes);
}

// src: PC_PDB_2019 0x141933850
void LocalFn(const int* src, int type, void* dst, int count) {
    switch (type) {
    case 1:
        hkVariantDataUtil_convertTypeToBoolArray(7, src, dst, count);
        break;
    case 7:
    case 8:
        hkString_memCpy(dst, src, count * 4);
        break;
    case 2:
        for (int i = 0; i < count; ++i) ((unsigned char*)dst)[i] = (unsigned char)src[i];
        break;
    case 3:
        for (int i = 0; i < count; ++i) ((unsigned char*)dst)[i] = (unsigned char)src[i];
        break;
    case 4:
        for (int i = 0; i < count; ++i) ((unsigned char*)dst)[i] = (unsigned char)src[i];
        break;
    case 5:
        for (int i = 0; i < count; ++i) ((unsigned short*)dst)[i] = (unsigned short)src[i];
        break;
    case 6:
        for (int i = 0; i < count; ++i) ((unsigned short*)dst)[i] = (unsigned short)src[i];
        break;
    case 9:
        for (int i = 0; i < count; ++i) ((long long*)dst)[i] = (long long)src[i];
        break;
    case 10:
        for (int i = 0; i < count; ++i) ((long long*)dst)[i] = (long long)src[i];
        break;
    default:
        break;
    }
}

// @f4 0x1419339f0  Havok/common/base/reflection/util/hkVariantDataUtil.cpp:843
extern "C" {
    void hkVariantDataUtil_convertTypeToBoolArray(int mode, const void* src, void* dst, int count);
    void hkString_memCpy(void* dst, const void* src, int bytes);
}

// src: PC_PDB_2019 0x1419339f0
void LocalFn(const unsigned int* src, int type, void* dst, int count) {
    switch (type) {
    case 1:
        hkVariantDataUtil_convertTypeToBoolArray(8, src, dst, count);
        break;
    case 7:
    case 8:
        hkString_memCpy(dst, src, count * 4);
        break;
    case 2:
        for (int i = 0; i < count; ++i) ((unsigned char*)dst)[i] = (unsigned char)src[i];
        break;
    case 3:
        for (int i = 0; i < count; ++i) ((unsigned char*)dst)[i] = (unsigned char)src[i];
        break;
    case 4:
        for (int i = 0; i < count; ++i) ((unsigned char*)dst)[i] = (unsigned char)src[i];
        break;
    case 5:
        for (int i = 0; i < count; ++i) ((unsigned short*)dst)[i] = (unsigned short)src[i];
        break;
    case 6:
        for (int i = 0; i < count; ++i) ((unsigned short*)dst)[i] = (unsigned short)src[i];
        break;
    case 9:
        for (int i = 0; i < count; ++i) ((unsigned long long*)dst)[i] = (unsigned long long)src[i];
        break;
    case 10:
        for (int i = 0; i < count; ++i) ((unsigned long long*)dst)[i] = (unsigned long long)src[i];
        break;
    default:
        break;
    }
}

// @f4 0x141933b90  Havok/common/base/reflection/util/hkVariantDataUtil.cpp:992
extern "C" {
    void hkVariantDataUtil_convertTypeToBoolArray(int mode, const void* src, void* dst, int count);
    void hkString_memCpy(void* dst, const void* src, int bytes);
}

// src: PC_PDB_2019 0x141933b90
void LocalFn(const unsigned long long* src, int type, void* dst, int count) {
    switch (type) {
    case 1:
        hkVariantDataUtil_convertTypeToBoolArray(9, src, dst, count);
        break;
    case 9:
    case 10:
        hkString_memCpy(dst, src, count * 8);
        break;
    case 2:
        for (int i = 0; i < count; ++i) ((unsigned char*)dst)[i] = (unsigned char)src[i];
        break;
    case 3:
        for (int i = 0; i < count; ++i) ((unsigned char*)dst)[i] = (unsigned char)src[i];
        break;
    case 4:
        for (int i = 0; i < count; ++i) ((unsigned char*)dst)[i] = (unsigned char)src[i];
        break;
    case 5:
        for (int i = 0; i < count; ++i) ((unsigned short*)dst)[i] = (unsigned short)src[i];
        break;
    case 6:
        for (int i = 0; i < count; ++i) ((unsigned short*)dst)[i] = (unsigned short)src[i];
        break;
    case 7:
        for (int i = 0; i < count; ++i) ((unsigned int*)dst)[i] = (unsigned int)src[i];
        break;
    case 8:
        for (int i = 0; i < count; ++i) ((unsigned int*)dst)[i] = (unsigned int)src[i];
        break;
    default:
        break;
    }
}

// @f4 0x141933d30  Havok/common/base/reflection/util/hkVariantDataUtil.cpp:883
namespace ns_hkVariantDataUtil_convertTypeToBoolArray {
typedef uint8_t hkUint8;
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;
typedef uint64_t hkUint64;



class hkString
{
public:
    // hkString::memCpy (identical-code folded; the symbol map names it memSet)
    static void hkString_memCpy(void* dst, const void* src, int n);
};


class hkVariantDataUtil
{
public:
    static void convertTypeToBoolArray(hkClassMember::Type srcType, const void* srcIn, hkBool* dst, int size);
};

// Reads an array of the source type's size as bools (non-zero = true).
// src: PC_PDB_2019 0x141933d30
void hkVariantDataUtil::convertTypeToBoolArray(hkClassMember::Type srcType, const void* srcIn, hkBool* dst, int size)
{
    if (srcType == hkClassMember::TYPE_BOOL)
    {
        hkString::hkString_memCpy(dst, srcIn, size);
        return;
    }

    const hkClassMember::TypeProperties& props = hkClassMember::getClassMemberTypeProperties(srcType);
    switch (props.m_size)
    {
    case 1:
    {
        const hkUint8* src = static_cast<const hkUint8*>(srcIn);
        for (int i = 0; i < size; i++)
            dst[i] = (src[i] != 0);
        break;
    }
    case 2:
    {
        const hkUint16* src = static_cast<const hkUint16*>(srcIn);
        for (int i = 0; i < size; i++)
            dst[i] = (src[i] != 0);
        break;
    }
    case 4:
    {
        const hkUint32* src = static_cast<const hkUint32*>(srcIn);
        for (int i = 0; i < size; i++)
            dst[i] = (src[i] != 0);
        break;
    }
    case 8:
    {
        const hkUint64* src = static_cast<const hkUint64*>(srcIn);
        for (int i = 0; i < size; i++)
            dst[i] = (src[i] != 0);
        break;
    }
    default:
        break;
    }
}
}   // namespace ns_hkVariantDataUtil_convertTypeToBoolArray

// @f4 0x141933e60  Havok/common/base/reflection/util/hkVariantDataUtil.cpp:938
namespace ns_hkVariantDataUtil_convertBoolToTypeArray {
typedef uint8_t hkUint8;
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;
typedef uint64_t hkUint64;



class hkString
{
public:
    // hkString::memCpy (identical-code folded; the symbol map names it memSet)
    static void hkString_memCpy(void* dst, const void* src, int n);
};


class hkVariantDataUtil
{
public:
    static void convertBoolToTypeArray(const hkBool* src, hkClassMember::Type dstType, void* dstIn, int size);
};

// Writes each bool as 0/1 into an array of the destination type's size.
// src: PC_PDB_2019 0x141933e60
void hkVariantDataUtil::convertBoolToTypeArray(const hkBool* src, hkClassMember::Type dstType, void* dstIn, int size)
{
    if (dstType == hkClassMember::TYPE_BOOL)
    {
        hkString::hkString_memCpy(dstIn, src, size);
        return;
    }

    const hkClassMember::TypeProperties& props = hkClassMember::getClassMemberTypeProperties(dstType);
    switch (props.m_size)
    {
    case 1:
    {
        hkUint8* dst = static_cast<hkUint8*>(dstIn);
        for (int i = 0; i < size; i++)
            dst[i] = src[i] ? 1 : 0;
        break;
    }
    case 2:
    {
        hkUint16* dst = static_cast<hkUint16*>(dstIn);
        for (int i = 0; i < size; i++)
            dst[i] = src[i] ? 1 : 0;
        break;
    }
    case 4:
    {
        hkUint32* dst = static_cast<hkUint32*>(dstIn);
        for (int i = 0; i < size; i++)
            dst[i] = src[i] ? 1 : 0;
        break;
    }
    case 8:
    {
        hkUint64* dst = static_cast<hkUint64*>(dstIn);
        for (int i = 0; i < size; i++)
            dst[i] = src[i] ? 1 : 0;
        break;
    }
    default:
        break;
    }
}
}   // namespace ns_hkVariantDataUtil_convertBoolToTypeArray

// @f4 0x141933f90  Havok/common/base/reflection/util/hkVariantDataUtil.cpp:1032
namespace ns_hkVariantDataUtil_convertTypeToTypeArray {
extern void hkString_memCpy(void *dst, const void *src, int bytes);

class hkVariantDataUtil {
public:
    typedef hkClassMember::Type Type;
    static void convertBoolToTypeArray(const hkBool *, Type, void *, int);
    static void convertInt64ToTypeArray(const __int64 *, Type, void *, int);
    static void convertUint32ToTypeArray(const unsigned *, Type, void *, int);
    static void convertInt32ToTypeArray(const int *, Type, void *, int);
    static void convertTypeToBoolArray(Type, const void *, hkBool *, int);
    static void convertTypeToInt32Array(Type, const void *, int *, int);
    static void convertTypeToTypeArray(Type srcType, const void *src, Type dstType, void *dst, int size);
};

// src: PC_PDB_2019 0x141933f90
void hkVariantDataUtil::convertTypeToTypeArray(Type srcType, const void *src, Type dstType, void *dst, int size)
{
    if (srcType == dstType) {
        hkString_memCpy(dst, src, hkClassMember::getClassMemberTypeProperties(srcType).m_size * size);
        return;
    }
    switch (srcType) {
    case hkClassMember::TYPE_BOOL:
        convertBoolToTypeArray(static_cast<const hkBool *>(src), dstType, dst, size);
        break;
    case hkClassMember::TYPE_INT64:
    case hkClassMember::TYPE_UINT64:
        convertInt64ToTypeArray(static_cast<const __int64 *>(src), dstType, dst, size);
        break;
    case hkClassMember::TYPE_UINT32:
        convertUint32ToTypeArray(static_cast<const unsigned *>(src), dstType, dst, size);
        break;
    case hkClassMember::TYPE_INT32:
        convertInt32ToTypeArray(static_cast<const int *>(src), dstType, dst, size);
        break;
    case hkClassMember::TYPE_CHAR:
    case hkClassMember::TYPE_INT8:
    case hkClassMember::TYPE_UINT8:
    case hkClassMember::TYPE_INT16:
    case hkClassMember::TYPE_UINT16: {
        if (dstType == hkClassMember::TYPE_BOOL) {
            convertTypeToBoolArray(srcType, src, static_cast<hkBool *>(dst), size);
            break;
        }
        const hkClassMember::TypeProperties &source = hkClassMember::getClassMemberTypeProperties(srcType);
        const hkClassMember::TypeProperties &dest = hkClassMember::getClassMemberTypeProperties(dstType);
        if (source.m_size == dest.m_size) {
            hkString_memCpy(dst, src, source.m_size * size);
            break;
        }
        const int srcStride = 64 * source.m_size;
        const int dstStride = 64 * dest.m_size;
        int buffer[64];
        while (size > 0) {
            const int count = size <= 64 ? size : 64;
            convertTypeToInt32Array(srcType, src, buffer, count);
            convertInt32ToTypeArray(buffer, dstType, dst, count);
            size -= count;
            src = static_cast<const char *>(src) + srcStride;
            dst = static_cast<char *>(dst) + dstStride;
        }
        break;
    }
    case hkClassMember::TYPE_HALF:
        if (dstType == hkClassMember::TYPE_REAL)
            for (int i = 0; i < size; ++i)
                static_cast<float *>(dst)[i] = static_cast<const hkHalf *>(src)[i].getReal();
        break;
    case hkClassMember::TYPE_REAL:
        if (dstType == hkClassMember::TYPE_HALF)
            for (int i = 0; i < size; ++i)
                static_cast<hkHalf *>(dst)[i].setReal<false>(static_cast<const float *>(src)[i]);
        break;
    }
}
}   // namespace ns_hkVariantDataUtil_convertTypeToTypeArray

// @f4 0x141934310  Havok/common/base/reflection/util/hkVariantDataUtil.cpp:1138
namespace ns_hkVariantDataUtil_stridedCopy {
typedef uint8_t hkUint8;
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;
typedef uint64_t hkUint64;
typedef size_t hk_size_t;

class hkString
{
public:
    // hkString::memCpy (identical-code folded; the symbol map names it memSet)
    static void memCpy(void* dst, const void* src, int n);
};

class hkVector4f
{
public:
    __m128 m_quad;
};

class hkVariantDataUtil
{
public:
    static void stridedCopy(const void* src, int srcStride, void* dst, int dstStride, int eleSize, int size);
};

template<typename T>
static inline void _stridedCopy(const void* srcIn, int srcStride, void* dstIn, int dstStride, int size)
{
    const hkUint8* src = static_cast<const hkUint8*>(srcIn);
    hkUint8* dst = static_cast<hkUint8*>(dstIn);
    for (int i = 0; i < size; i++)
    {
        *reinterpret_cast<T*>(dst) = *reinterpret_cast<const T*>(src);
        src += srcStride;
        dst += dstStride;
    }
}

// Copies size elements of eleSize bytes between strided buffers: one block copy when both are packed, typed copies
// for aligned 1/2/4/8/16-byte elements, otherwise element by element.
// src: PC_PDB_2019 0x141934310
void hkVariantDataUtil::stridedCopy(const void* src, int srcStride, void* dst, int dstStride, int eleSize, int size)
{
    if (eleSize == srcStride && eleSize == dstStride)
    {
        hkString::memCpy(dst, src, eleSize * size);
        return;
    }

    switch (eleSize)
    {
    case 1:
        _stridedCopy<hkUint8>(src, srcStride, dst, dstStride, size);
        return;
    case 2:
        if ((hk_size_t(src) | hk_size_t(dst) | srcStride | dstStride) & 1)
            break;
        _stridedCopy<hkUint16>(src, srcStride, dst, dstStride, size);
        return;
    case 4:
        if ((hk_size_t(src) | hk_size_t(dst) | srcStride | dstStride) & 3)
            break;
        _stridedCopy<hkUint32>(src, srcStride, dst, dstStride, size);
        return;
    case 8:
        if ((hk_size_t(src) | hk_size_t(dst) | srcStride | dstStride) & 7)
            break;
        _stridedCopy<hkUint64>(src, srcStride, dst, dstStride, size);
        return;
    case 16:
        if ((hk_size_t(src) | hk_size_t(dst) | srcStride | dstStride) & 15)
            break;
        _stridedCopy<hkVector4f>(src, srcStride, dst, dstStride, size);
        return;
    default:
        break;
    }

    const hkUint8* srcCur = static_cast<const hkUint8*>(src);
    hkUint8* dstCur = static_cast<hkUint8*>(dst);
    for (int i = 0; i < size; i++)
    {
        hkString::memCpy(dstCur, srcCur, eleSize);
        srcCur += srcStride;
        dstCur += dstStride;
    }
}
}   // namespace ns_hkVariantDataUtil_stridedCopy

// @f4 0x141934500  Havok/common/base/reflection/util/hkVariantDataUtil.cpp:1250
namespace ns_hkVariantDataUtil_convertArray {
// src: PC_PDB_2019 0x141934500


struct hkStridedBasicArray
{
    hkClassMember::Type m_type;
    int m_tupleSize;
    void* m_data;
    int m_size;
    int m_stride;
};



extern "C" char hkContainerTempAllocator_s_alloc[];

struct AllocVTable
{
    void* m_entries[4];
    void (*m_deallocate)(void* self, void* block, int size);
};

struct AllocHeader
{
    AllocVTable* m_vtable;
};


struct TempBuffer
{
    void* m_data;
    int m_size;
    int m_capacity;
};

struct hkVariantDataUtil
{
    static void convertArray(hkStridedBasicArray const& src, hkStridedBasicArray const& dst);
    static void convertTypeToTypeArray(hkClassMember::Type srcType, void const* srcData,
                                       hkClassMember::Type dstType, void* dstData, int count);
    static void stridedCopy(void const* src, int srcStride, void* dst, int dstStride, int elemSize, int count);
};

void hkVariantDataUtil::convertArray(hkStridedBasicArray const& src, hkStridedBasicArray const& dst)
{
    if (src.m_size <= 0)
        return;

    if (src.m_type == dst.m_type && src.m_tupleSize == dst.m_tupleSize)
    {
        hkClassMember::TypeProperties const& props = hkClassMember::getClassMemberTypeProperties(src.m_type);
        stridedCopy(src.m_data, src.m_stride, dst.m_data, dst.m_stride,
                    props.m_size * src.m_tupleSize, src.m_size);
        return;
    }

    hkClassMember::TypeProperties const& srcProps = hkClassMember::getClassMemberTypeProperties(src.m_type);
    hkClassMember::TypeProperties const& dstProps = hkClassMember::getClassMemberTypeProperties(dst.m_type);
    int srcElemSize = srcProps.m_size * src.m_tupleSize;
    int dstElemSize = dstProps.m_size * dst.m_tupleSize;

    if (srcElemSize == src.m_stride && dstElemSize == dst.m_stride)
    {
        convertTypeToTypeArray(src.m_type, src.m_data, dst.m_type, dst.m_data,
                               src.m_tupleSize * src.m_size);
        return;
    }

    TempBuffer buffer;
    uintptr_t zero = 0;
    buffer.m_data = reinterpret_cast<void*>(zero);
    buffer.m_size = static_cast<int>(zero);
    buffer.m_capacity = -2147483647 - 1;

    if (srcElemSize == src.m_stride)
    {
        int n = dstElemSize * src.m_size;
        int reserveCount = n < 0 ? static_cast<int>(zero) : n;
        if (0 < n)
            hkArrayUtil::_reserve(*reinterpret_cast<hkMemoryAllocator*>(hkContainerTempAllocator_s_alloc), &buffer, reserveCount, 1);
        buffer.m_size = n;
        convertTypeToTypeArray(src.m_type, src.m_data, dst.m_type, buffer.m_data,
                               src.m_tupleSize * src.m_size);
        stridedCopy(buffer.m_data, dstElemSize, dst.m_data, dst.m_stride, dstElemSize, src.m_size);
    }
    else
    {
        int n = srcElemSize * src.m_size;
        int reserveCount = n < 0 ? static_cast<int>(zero) : n;
        if (0 < n)
            hkArrayUtil::_reserve(*reinterpret_cast<hkMemoryAllocator*>(hkContainerTempAllocator_s_alloc), &buffer, reserveCount, 1);
        buffer.m_size = n;
        stridedCopy(src.m_data, src.m_stride, buffer.m_data, srcElemSize, srcElemSize, src.m_size);
        convertTypeToTypeArray(src.m_type, buffer.m_data, dst.m_type, dst.m_data,
                               src.m_tupleSize * src.m_size);
    }

    int capacity = buffer.m_capacity;
    buffer.m_size = static_cast<int>(zero);
    if (capacity >= 0)
    {
        AllocHeader* alloc = reinterpret_cast<AllocHeader*>(hkContainerTempAllocator_s_alloc);
        alloc->m_vtable->m_deallocate(alloc, buffer.m_data, capacity & 0x3fffffff);
    }
}
}   // namespace ns_hkVariantDataUtil_convertArray
