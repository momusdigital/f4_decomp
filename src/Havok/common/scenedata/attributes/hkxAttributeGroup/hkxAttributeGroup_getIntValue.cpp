#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "types/hkxEnum.h"

class hkxSparselyAnimatedBool : public hkReferencedObject
{
public:
    hkArray<hkBool> m_bools;
    hkArray<float> m_times;
};

class hkxSparselyAnimatedInt : public hkReferencedObject
{
public:
    hkArray<int> m_ints;
    hkArray<float> m_times;
};

class hkxSparselyAnimatedEnum : public hkxSparselyAnimatedInt
{
public:
    hkRefPtr<hkxEnum> m_enum;
};

struct hkxAttribute;
struct hkxAttributeGroup
{
    hkStringPtr m_name;
    hkArray<hkxAttribute> m_attributes;

    const hkxSparselyAnimatedBool* findBoolAttributeByName(const char* name) const;
    const hkxSparselyAnimatedInt* findIntAttributeByName(const char* name) const;
    const hkxSparselyAnimatedEnum* findEnumAttributeByName(const char* name) const;
    hkResult getIntValue(const char* name, bool warnIfNotFound, int& intOut) const;
};

int hkError_messageWarning(int id, const char* message, const char* file, int line);

// src: PC_PDB_2019 0x141a99480
hkResult hkxAttributeGroup::getIntValue(const char* name, bool warnIfNotFound, int& intOut) const
{
    if (const hkxSparselyAnimatedInt* attribute = findIntAttributeByName(name)) {
        intOut = attribute->m_ints[0];
        return HK_SUCCESS;
    }

    if (const hkxSparselyAnimatedBool* attribute = findBoolAttributeByName(name)) {
        intOut = attribute->m_bools[0];
        return HK_SUCCESS;
    }

    if (const hkxSparselyAnimatedEnum* attribute = findEnumAttributeByName(name)) {
        intOut = attribute->m_ints[0];
        return HK_SUCCESS;
    }

    if (warnIfNotFound) {
        char assertBuf[512];
        hkErrStream ostr(assertBuf, sizeof(assertBuf));
        ostr << "Integer attribute " << name << " not found in " << m_name << " attribute group";
        hkError_messageWarning(static_cast<int>(0xabbaab81u), assertBuf, "Attributes\\hkxAttributeGroup.cpp", 87);
    }
    return HK_FAILURE;
}
