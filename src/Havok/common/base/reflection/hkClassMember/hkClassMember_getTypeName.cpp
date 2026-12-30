#include "hkPlanarPrelude.h"
#include "types/hkClass.h"
#include "types/hkClassEnum.h"

extern void getSimpleTypeName(hkClassMember::Type type, int arraySize, hkStringBuf &name);
extern const hkClassMember::TypeProperties ClassMemberProperties[];

// src: PC_PDB_2019 0x1417c4980
int hkClassMember::getTypeName(char *buf, int bufLen) const {
    const Type type = getType();
    const char *className = m_class ? m_class->getName() : "unknown";
    const char *enumName = m_enum ? m_enum->m_name : "unknown";
    hkStringBuf ret;
    if (type == TYPE_VOID || type == TYPE_BOOL || type == TYPE_CHAR ||
            type == TYPE_INT8 || type == TYPE_UINT8 || type == TYPE_INT16 ||
            type == TYPE_UINT16 || type == TYPE_INT32 || type == TYPE_UINT32 ||
            type == TYPE_INT64 || type == TYPE_UINT64 || type == TYPE_REAL ||
            type == TYPE_VECTOR4 || type == TYPE_QUATERNION || type == TYPE_MATRIX3 ||
            type == TYPE_ROTATION || type == TYPE_QSTRANSFORM || type == TYPE_MATRIX4 ||
            type == TYPE_TRANSFORM || type == TYPE_ZERO || type == TYPE_HOMOGENEOUSARRAY ||
            type == TYPE_VARIANT || type == TYPE_CSTRING || type == TYPE_ULONG ||
            type == TYPE_HALF || type == TYPE_STRINGPTR) {
        getSimpleTypeName(type, m_cArraySize, ret);
    } else if (type == TYPE_POINTER) {
        if (m_class) ret.printf("struct %s*", m_class->getName());
        else if (getSubType() == TYPE_CHAR) ret = "char*";
        else ret = "void*";
    } else if (type == TYPE_ARRAY || type == TYPE_SIMPLEARRAY || type == TYPE_RELARRAY) {
        Type element = getArrayType();
        const char *container = type == TYPE_ARRAY ? "hkArray" : type == TYPE_SIMPLEARRAY ? "hkSimpleArray" : "hkRelArray";
        if (element == TYPE_VOID || element == TYPE_BOOL || element == TYPE_CHAR ||
            element == TYPE_INT8 || element == TYPE_UINT8 || element == TYPE_INT16 ||
            element == TYPE_UINT16 || element == TYPE_INT32 || element == TYPE_UINT32 ||
            element == TYPE_INT64 || element == TYPE_UINT64 || element == TYPE_REAL ||
            element == TYPE_VECTOR4 || element == TYPE_QUATERNION || element == TYPE_MATRIX3 ||
            element == TYPE_ROTATION || element == TYPE_QSTRANSFORM || element == TYPE_MATRIX4 ||
            element == TYPE_TRANSFORM || element == TYPE_ZERO || element == TYPE_VARIANT ||
            element == TYPE_CSTRING || element == TYPE_ULONG || element == TYPE_HALF ||
            element == TYPE_STRINGPTR) {
            ret.printf("%s&lt;%s&gt;", container, ClassMemberProperties[element].m_name);
        } else if (element == TYPE_POINTER) {
            if (m_class) ret.printf("%s&lt;%s*&gt;", container, className);
            else ret.printf("%s&lt;void*&gt;", container);
        } else if (element == TYPE_STRUCT) ret.printf("%s&lt;struct %s&gt;", container, className);
    } else if (type == TYPE_ENUM) ret.printf("enum %s", enumName);
    else if (type == TYPE_FLAGS) ret.printf("flags %s", enumName);
    else if (type == TYPE_STRUCT) {
        if (m_cArraySize == 0) ret.printf("struct %s", className);
        else ret.printf("struct %s[%i]", className, m_cArraySize);
    }
    hkString::strNcpy(buf, ret.cString(), bufLen);
    return ret.getLength();
}
