// Functions of Havok/common/base/reflection/hkClassMember in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include <stdint.h>
#include <algorithm>
#include "shared/Scaleform_ArrayDataBase_GetCapacity_ButtonActionBase_Object.h"
#include "fields/hkClassMember.h"
#include "types/hkClass.h"
#include "types/hkClassEnum.h"
#include "types/hkCustomAttributes.h"

// @f4 0x1417c4720  Havok/common/base/reflection/hkClassMember.cpp:346
struct Record
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned char unk18;
    unsigned char value;
};
unsigned char hkClassMember_getArrayType(const Record* record)
{
    return record->value;
}

// @f4 0x1417c4c40  Havok/common/base/reflection/hkClassMember.cpp:356
namespace ns_hkClassMember_getArrayMemberSize {
// src: PC_PDB_2019 0x1417c4c40


class hkClassMember {
public:
    enum Type {
        TYPE_VOID = 0,
        TYPE_BOOL = 1,
        TYPE_CHAR = 2,
        TYPE_INT8 = 3,
        TYPE_UINT8 = 4,
        TYPE_INT16 = 5,
        TYPE_UINT16 = 6,
        TYPE_INT32 = 7,
        TYPE_UINT32 = 8,
        TYPE_INT64 = 9,
        TYPE_UINT64 = 10,
        TYPE_REAL = 11,
        TYPE_VECTOR4 = 12,
        TYPE_QUATERNION = 13,
        TYPE_MATRIX3 = 14,
        TYPE_ROTATION = 15,
        TYPE_QSTRANSFORM = 16,
        TYPE_MATRIX4 = 17,
        TYPE_TRANSFORM = 18,
        TYPE_ZERO = 19,
        TYPE_POINTER = 20,
        TYPE_FUNCTIONPOINTER = 21,
        TYPE_ARRAY = 22,
        TYPE_INPLACEARRAY = 23,
        TYPE_ENUM = 24,
        TYPE_STRUCT = 25,
        TYPE_SIMPLEARRAY = 26,
        TYPE_HOMOGENEOUSARRAY = 27,
        TYPE_VARIANT = 28,
        TYPE_CSTRING = 29,
        TYPE_ULONG = 30,
        TYPE_FLAGS = 31,
        TYPE_HALF = 32,
        TYPE_STRINGPTR = 33,
        TYPE_RELARRAY = 34,
        TYPE_MAX = 35
    };

    Type getArrayType() const;
    int getArrayMemberSize() const;
};

extern "C" const hkClass* hkClassMember_getStructClass(const hkClassMember* member);

typedef struct {
    short m_size;
    char m_pad[22];
} TypePropertyEntry;

extern "C" const TypePropertyEntry ClassMemberProperties_0_m_size[];

int hkClassMember::getArrayMemberSize() const
{
    if (getArrayType() == TYPE_ENUM || getArrayType() == TYPE_FLAGS) {
        return -1;
    }
    if (getArrayType() != TYPE_STRUCT) {
        return ClassMemberProperties_0_m_size[getArrayType()].m_size;
    }
    return hkClassMember_getStructClass(this)->getObjectSize();
}
}   // namespace ns_hkClassMember_getArrayMemberSize

// @f4 0x1417c4cb0  Havok/common/base/reflection/hkClassMember.cpp:381
namespace ns_hkClassMember_getStructClass {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *hkClassMember_getStructClass();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::hkClassMember_getStructClass()
{
    return form;
}
}   // namespace ns_hkClassMember_getStructClass

// @f4 0x1417c4cc0  Havok/common/base/reflection/hkClassMember.cpp:386
namespace ns_hkClassMember_getClass {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *hkClassMember_getClass();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::hkClassMember_getClass()
{
    return form;
}
}   // namespace ns_hkClassMember_getClass

// @f4 0x1417c4cd0  Havok/common/base/reflection/hkClassMember.cpp:391
uint64_t hkClassMember_getEnumClass(Scaleform_ArrayDataBase_GetCapacity_ButtonActionBase_Object *object)
{
    return object->unk10;
}

// @f4 0x1417c4ce0  Havok/common/base/reflection/hkClassMember.cpp:396
namespace ns_hkClassMember_getCstyleArraySize {

// Layout from the PDB: hkClassMember, 40 bytes.
class hkClassMember {
public:
    // src: PC_PDB_2019 0x1417c4ce0
    int getCstyleArraySize() const;

    const char* m_name;                      // 0x00
    const hkClass* m_class;                  // 0x08
    const hkClassEnum* m_enum;               // 0x10
    unsigned char m_type;                    // 0x18
    unsigned char m_subtype;                 // 0x19
    short m_cArraySize;                      // 0x1a
    unsigned short m_flags;                  // 0x1c
    unsigned short m_offset;                 // 0x1e
    const hkCustomAttributes* m_attributes;  // 0x20
};

int hkClassMember::getCstyleArraySize() const { return m_cArraySize; }
}   // namespace ns_hkClassMember_getCstyleArraySize

// @f4 0x1417c4cf0  Havok/common/base/reflection/hkClassMember.cpp:401
uint64_t hkClassMember_getEnumType(Scaleform_ArrayDataBase_GetCapacity_ButtonActionBase_Object *object)
{
    return object->unk10;
}

// @f4 0x1417c4d00  Havok/common/base/reflection/hkClassMember.cpp:407
struct FlagPair
{
    uint8_t unk00;
    uint8_t unk01;
    uint8_t unk02;
    uint8_t unk03;
    uint8_t unk04;
    uint8_t unk05;
    uint8_t unk06;
    uint8_t unk07;
    uint8_t unk08;
    uint8_t unk09;
    uint8_t unk0a;
    uint8_t unk0b;
    uint8_t unk0c;
    uint8_t unk0d;
    uint8_t unk0e;
    uint8_t unk0f;
    uint8_t unk10;
    uint8_t unk11;
    uint8_t unk12;
    uint8_t unk13;
    uint8_t unk14;
    uint8_t unk15;
    uint8_t unk16;
    uint8_t unk17;
    uint8_t first;
    uint8_t second;
};

void hkVariantDataUtil_getInt(uint8_t first, uint8_t second, void* arg);

void hkClassMember_getEnumValue(FlagPair* self, void* arg)
{
    hkVariantDataUtil_getInt(self->first, self->second, arg);
}

// @f4 0x1417c4d20  Havok/common/base/reflection/hkClassMember.cpp:412
extern void hkVariantDataUtil_setInt_2(uint64_t, uint64_t, uint64_t, uint64_t);

void hkClassMember_setEnumValue(int64_t self,uint64_t memberAddress,int value)
{
  hkVariantDataUtil_setInt_2((uint64_t)(((fields::hkClassMember *)self)->m_type_m_storage), (uint64_t)(((fields::hkClassMember *)self)->m_subtype_m_storage), (uint64_t)(memberAddress), (uint64_t)((int64_t)value));
  return;
}

// @f4 0x1417c4d40  Havok/common/base/reflection/hkClassMember.cpp:417
struct Holder
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* target;
};

#ifdef __clang__
const void* hkCustomAttributes_getAttribute(void*, const char*)
    __asm__("?hkCustomAttributes_getAttribute@ns_hkClassMember_getAttribute@@YAHPEAX@Z");
const void* hkClassMember_getAttribute(Holder*, const char*)
    __asm__("?hkClassMember_getAttribute@@YAHPEAUHolder@@@Z");
const void* hkClassMember_getAttribute(Holder* holder, const char* name)
{
    return holder->target ? hkCustomAttributes_getAttribute(holder->target, name) : nullptr;
}
#else
int hkCustomAttributes_getAttribute(void* target);

int hkClassMember_getAttribute(Holder* holder)
{
    void* target = holder->target;
    if (target != 0)
        return hkCustomAttributes_getAttribute(target);
    return 0;
}
#endif

// @f4 0x1417c5180  Havok/common/base/reflection/hkClassMember.cpp:130
namespace ns_hkClassMember_getClassMemberTypeProperties {
// src: PC_PDB_2019 0x1417c5180

class hkClassMember {
public:
    enum Type {
        TYPE_VOID = 0
    };

    struct TypeProperties {
        unsigned char m_type;
        char m_pad[7];
        const char* m_name;
        short m_size;
        short m_align;
    };

    static TypeProperties const& getClassMemberTypeProperties(Type type);
};

extern hkClassMember::TypeProperties ClassMemberProperties[];

hkClassMember::TypeProperties const& hkClassMember::getClassMemberTypeProperties(Type type) {
    return ClassMemberProperties[type];
}
}   // namespace ns_hkClassMember_getClassMemberTypeProperties

// @f4 0x1417c51a0  Havok/common/base/reflection/hkClassMember.cpp:242
// src: PC_PDB_2019 0x1417c51a0
bool isSimpleType(int type)
{
    return type == 0 || type == 1 || type == 2 || type == 3 || type == 4 ||
           type == 5 || type == 6 || type == 7 || type == 8 || type == 9 ||
           type == 10 || type == 11 || type == 12 || type == 13 || type == 14 ||
           type == 15 || type == 16 || type == 17 || type == 18 || type == 19 ||
           type == 28 || type == 29 || type == 30 || type == 32 || type == 33;
}

// @f4 0x1417c51d0  Havok/common/base/reflection/hkClassMember.cpp:251
extern void* ClassMemberProperties;
void hkStringBuf_operator_assign_char(void* buffer, void* name);
void hkStringBuf_printf(void* buffer, const char* format, void* name, int index);

void getSimpleTypeName(int index, int kind, void* buffer)
{
    if (kind == 0)
    {
        void* name = ((void**)&ClassMemberProperties)[index * 3 + 1];
        return hkStringBuf_operator_assign_char(buffer, name);
    }

    void* name = ((void**)&ClassMemberProperties)[index * 3 + 1];
    return hkStringBuf_printf(buffer, "%s[%i]", name, kind);
}

// @f4 0x1417c5220  Havok/common/base/types/hkBaseTypes.h:753
namespace ns_hkEnum_hkClassMember_Type_unsigned_char_ctor {
namespace hkClassMember {
enum Type : int {
    TYPE_VOID,
    TYPE_BOOL,
    TYPE_CHAR,
    TYPE_INT
};
}

// src: PC_PDB_2019 0x1417c5220
struct hkEnumByte {
    unsigned char m_storage;
};

// hkEnum<hkClassMember::Type, unsigned char>::hkEnum(hkClassMember::Type e)
hkEnumByte* hkEnum_hkClassMember_Type_unsigned_char_ctor(hkEnumByte* self, hkClassMember::Type e) {
    self->m_storage = static_cast<unsigned char>(e);
    return self;
}
}   // namespace ns_hkEnum_hkClassMember_Type_unsigned_char_ctor

// @f4 0x1417c5230  Havok/common/base/types/hkBaseTypes.h:808
// src: PDB 1.10.155 (names and layouts of this function and its classes)

struct Flags {
    uint16_t unknown000;
};

bool hkFlags_hkClassMember_FlagValues_unsigned_short_allAreSet(const Flags* object, uint16_t mask)
{
    return (object->unknown000 & mask) == mask;
}

// @f4 0x1417c5240  Havok/common/base/types/hkBaseTypes.h:806
// Tests a 16-bit flag word against a mask: returns the bits of aMask that are set.
uint32_t hkFlags_hkClassMember_FlagValues_unsigned_short_anyIsSet(const uint16_t* apFlags, uint16_t aMask)
{
    return *apFlags & aMask;
}

// @f4 0x1417c5250  Havok/common/base/reflection/hkClassMember.inl:45
namespace ns_hkClassMember_getFlags {
class hkClassMember { public:
 enum FlagValues { FLAG_NONE = 0 };
 const char* m_name; const void* m_class; const void* m_enum;
 unsigned char m_type, m_subtype; short m_cArraySize;
 hkFlags<FlagValues,unsigned short> m_flags; unsigned short m_offset;
 const hkFlags<FlagValues,unsigned short>& getFlags() const;
};
// src: PC_PDB_2019 0x1417c5250
const hkFlags<hkClassMember::FlagValues,unsigned short>& hkClassMember::getFlags() const { return m_flags; }
}   // namespace ns_hkClassMember_getFlags
