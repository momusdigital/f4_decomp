// Functions of Havok/common/serialize/util/hkStructureLayout in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "types/hkClass.h"

// @f4 0x1417fa130  Havok/common/serialize/util/hkStructureLayout.cpp:127
// Havok: the size in bytes of one class member under a target platform's layout rules.



// The struct class of a struct member (hkClassMember::getStructClass in the Havok SDK).
const hkClass& hkClassMember_getStructClass(const hkClassMember* member);

// src: PC_PDB_2019 (class name)
class hkStructureLayout {
public:
    // src: Havok SDK
    struct LayoutRules {
        uint8_t m_bytesInPointer;
        uint8_t m_littleEndian;
        uint8_t m_reusePaddingOptimization;
        uint8_t m_emptyBaseClassOptimization;
    };
};






// src: a string in the executable ("structureLayout::getMemberSize()")
int getMemberSize(const hkClassMember& member, const hkStructureLayout::LayoutRules& rules, hkClassMember::Type type)
{
    int size = 0;
    switch (type) {
        case hkClassMember::TYPE_BOOL:
        case hkClassMember::TYPE_CHAR:
        case hkClassMember::TYPE_INT8:
        case hkClassMember::TYPE_UINT8:
        case hkClassMember::TYPE_INT16:
        case hkClassMember::TYPE_UINT16:
        case hkClassMember::TYPE_INT32:
        case hkClassMember::TYPE_UINT32:
        case hkClassMember::TYPE_INT64:
        case hkClassMember::TYPE_UINT64:
        case hkClassMember::TYPE_REAL:
        case hkClassMember::TYPE_VECTOR4:
        case hkClassMember::TYPE_QUATERNION:
        case hkClassMember::TYPE_MATRIX3:
        case hkClassMember::TYPE_ROTATION:
        case hkClassMember::TYPE_QSTRANSFORM:
        case hkClassMember::TYPE_MATRIX4:
        case hkClassMember::TYPE_TRANSFORM:
        case hkClassMember::TYPE_ENUM:
        case hkClassMember::TYPE_FLAGS:
        case hkClassMember::TYPE_HALF:
            size = member.getSizeInBytes();
            break;
        case hkClassMember::TYPE_POINTER:
        case hkClassMember::TYPE_FUNCTIONPOINTER:
        case hkClassMember::TYPE_CSTRING:
        case hkClassMember::TYPE_ULONG:
        case hkClassMember::TYPE_STRINGPTR:
            size = rules.m_bytesInPointer;
            size *= member.getCstyleArraySize() ? member.getCstyleArraySize() : 1;
            break;
        case hkClassMember::TYPE_VARIANT:
            size = 2 * rules.m_bytesInPointer;
            break;
        case hkClassMember::TYPE_RELARRAY:
            size = sizeof(int);
            break;
        case hkClassMember::TYPE_ARRAY:
            size = sizeof(int);
            // the capacity, then the pointer and size of a simple array
        case hkClassMember::TYPE_SIMPLEARRAY:
            size += rules.m_bytesInPointer + sizeof(int);
            break;
        case hkClassMember::TYPE_STRUCT:
            size = hkClassMember_getStructClass(&member).getObjectSize();
            size *= member.getCstyleArraySize() ? member.getCstyleArraySize() : 1;
            break;
        case hkClassMember::TYPE_ZERO:
            size = getMemberSize(member, rules, member.getSubType());
            break;
        case hkClassMember::TYPE_HOMOGENEOUSARRAY:
            size = 2 * rules.m_bytesInPointer + sizeof(int);
            break;
        case hkClassMember::TYPE_INPLACEARRAY:
            break;
        default: {
            char assertBuf[512];
            hkErrStream ostr(assertBuf, sizeof(assertBuf));
            ostr << "Unknown class member type in structureLayout::getMemberSize().";
            if (hkError::messageError(0x50a18b58, assertBuf, "Util\\hkStructureLayout.cpp", 211)) {
                __debugbreak();
            }
            break;
        }
    }
    return size;
}
