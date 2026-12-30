#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "types/hkxEnum.h"



class hkxSparselyAnimatedString : public hkReferencedObject
{
public:
    hkArray<hkStringPtr> m_strings;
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

    const hkxSparselyAnimatedEnum* findEnumAttributeByName(const char* name) const;
    const hkxSparselyAnimatedString* findStringAttributeByName(const char* name) const;
    hkResult getStringValue(const char* name, bool warnIfNotFound, const char*& stringOut) const;
};

int hkError_messageWarning(int id, const char* message, const char* file, int line);

// src: PC_PDB_2019 0x141a995f0
hkResult hkxAttributeGroup::getStringValue(const char* name, bool warnIfNotFound, const char*& stringOut) const
{
    if (const hkxSparselyAnimatedString* attribute = findStringAttributeByName(name)) {
        stringOut = attribute->m_strings[0].cString();
        return HK_SUCCESS;
    }

    if (const hkxSparselyAnimatedEnum* attribute = findEnumAttributeByName(name)) {
        attribute->m_enum->getNameOfValue(attribute->m_ints[0], &stringOut);
        return HK_SUCCESS;
    }

    if (warnIfNotFound) {
        char assertBuf[512];
        hkErrStream ostr(assertBuf, sizeof(assertBuf));
        ostr << "String attribute " << name << " not found in " << m_name << " attribute group";
        hkError_messageWarning(static_cast<int>(0xabbaab81u), assertBuf, "Attributes\\hkxAttributeGroup.cpp", 125);
    }
    return HK_FAILURE;
}
