// hkClassMember::getSizeInBytes
// src: PC_PDB_2019 0x1417c4730
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "types/hkClass.h"

// The size, alignment and name of every member type, indexed by hkClassMember::Type.
extern const hkClassMember::TypeProperties ClassMemberProperties[];


// hkClassMember::getStructClass
const hkClass& hkClassMember_getStructClass(const hkClassMember* member);

int hkClassMember::getSizeInBytes() const
{
    int nbytes = -1;
    hkClassMember::Type type = getType();
    switch (type) {
    case TYPE_BOOL:
    case TYPE_CHAR:
    case TYPE_INT8:
    case TYPE_UINT8:
    case TYPE_INT16:
    case TYPE_UINT16:
    case TYPE_INT32:
    case TYPE_UINT32:
    case TYPE_INT64:
    case TYPE_UINT64:
    case TYPE_REAL:
    case TYPE_VECTOR4:
    case TYPE_QUATERNION:
    case TYPE_MATRIX3:
    case TYPE_ROTATION:
    case TYPE_QSTRANSFORM:
    case TYPE_MATRIX4:
    case TYPE_TRANSFORM:
    case TYPE_POINTER:
    case TYPE_FUNCTIONPOINTER:
    case TYPE_ARRAY:
    case TYPE_SIMPLEARRAY:
    case TYPE_HOMOGENEOUSARRAY:
    case TYPE_VARIANT:
    case TYPE_CSTRING:
    case TYPE_ULONG:
    case TYPE_HALF:
    case TYPE_STRINGPTR:
    case TYPE_RELARRAY: {
        int nelem = getCstyleArraySize() ? getCstyleArraySize() : 1;
        nbytes = ClassMemberProperties[type].m_size * nelem;
        break;
    }
    case TYPE_ENUM:
    case TYPE_FLAGS: {
        int nelem = getCstyleArraySize() ? getCstyleArraySize() : 1;
        nbytes = ClassMemberProperties[getSubType()].m_size * nelem;
        break;
    }
    case TYPE_STRUCT: {
        int nelem = getCstyleArraySize() ? getCstyleArraySize() : 1;
        nbytes = hkClassMember_getStructClass(this).getObjectSize() * nelem;
        break;
    }
    default:
        break;
    }
    return nbytes;
}
