// hkClassMember: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class hkClass;
class hkClassEnum;
class hkCustomAttributes;

struct hkVariant;
class hkClassMember
{
public:
    // src: PC_PDB_2019
    enum Type
    {
        TYPE_VOID,
        TYPE_BOOL,
        TYPE_CHAR,
        TYPE_INT8,
        TYPE_UINT8,
        TYPE_INT16,
        TYPE_UINT16,
        TYPE_INT32,
        TYPE_UINT32,
        TYPE_INT64,
        TYPE_UINT64,
        TYPE_REAL,
        TYPE_VECTOR4,
        TYPE_QUATERNION,
        TYPE_MATRIX3,
        TYPE_ROTATION,
        TYPE_QSTRANSFORM,
        TYPE_MATRIX4,
        TYPE_TRANSFORM,
        TYPE_ZERO,
        TYPE_POINTER,
        TYPE_FUNCTIONPOINTER,
        TYPE_ARRAY,
        TYPE_INPLACEARRAY,
        TYPE_ENUM,
        TYPE_STRUCT,
        TYPE_SIMPLEARRAY,
        TYPE_HOMOGENEOUSARRAY,
        TYPE_VARIANT,
        TYPE_CSTRING,
        TYPE_ULONG,
        TYPE_FLAGS,
        TYPE_HALF,
        TYPE_STRINGPTR,
        TYPE_RELARRAY,
        TYPE_MAX,
    };

    int getType() const;
    int getArrayType() const;
    int getArrayMemberSize() const;
    const hkClass *getClass() const;
    int getCstyleArraySize() const;
    int getOffset() const;

    const char *m_name;   // 0x0
    const hkClass *m_class;   // 0x8
    const hkClassEnum *m_enum;   // 0x10
    uint8_t m_type[0x1];   // hkEnum<enum hkClassMember::Type,unsigned char>, 0x18
    uint8_t m_subtype[0x1];   // hkEnum<enum hkClassMember::Type,unsigned char>, 0x19
    short m_cArraySize;   // 0x1a
    uint8_t m_flags[0x2];   // hkFlags<enum hkClassMember::FlagValues,unsigned short>, 0x1c
    unsigned short m_offset;   // 0x1e
    const hkCustomAttributes *m_attributes;   // 0x20

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    int getSizeInBytes() const;
    int getAlignment() const;
    int getTypeName(char *, int) const;
    const hkClass &getStructClass() const;
    const hkClassEnum &getEnumClass() const;
    const hkClassEnum &getEnumType() const;
    int getEnumValue(const void *) const;
    void setEnumValue(void *, int) const;
    const hkVariant *getAttribute(const char *) const;
    static int getTypeOf(const char *);
    static int getSubtypeOf(const char *);
};   // 0x28
