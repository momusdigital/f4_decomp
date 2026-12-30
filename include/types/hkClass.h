// hkClass: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class hkBool;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;
struct hkResult;
class hkStreamWriter;
class hkTypedUnion;
struct hkVariant;

class hkClass
{
public:
    const char *getName() const;
    bool equals(const hkClass *) const;
    hkBool isSuperClass(const hkClass &) const;
    int getNumInterfaces() const;
    int getNumDeclaredInterfaces() const;
    const hkClassEnum &getEnum(int) const;
    int getNumEnums() const;
    hkClassMember &getMember(int);
    const hkClassMember &getMember(int) const;
    const hkClassMember *getMemberByName(const char *) const;
    int getNumMembers() const;
    const hkClassMember &getDeclaredMember(int) const;
    int getObjectSize() const;
    hkBool hasVtable() const;
    unsigned int hasDeclaredDefault(int) const;
    hkResult getDefault(int, hkTypedUnion &) const;
    const void *getDefault(int) const;
    hkResult getDefault(int, hkStreamWriter *) const;
    hkResult getDeclaredDefault(int, hkTypedUnion &) const;
    const void *getDeclaredDefault(int) const;
    hkResult getDeclaredDefault(int, hkStreamWriter *) const;
    unsigned int getSignature(int) const;
    int getDescribedVersion() const;
    void writeSignature(hkStreamWriter *) const;
    const hkVariant *getAttribute(const char *) const;
    static void updateMetadataInplace(hkClass **, int);
    hkResult retrieveMember(int, const void *&, const hkClassMember *&) const;

    const char *m_name;   // 0x0
    const hkClass *m_parent;   // 0x8
    int m_objectSize;   // 0x10
    int m_numImplementedInterfaces;   // 0x14
    const hkClassEnum *m_declaredEnums;   // 0x18
    int m_numDeclaredEnums;   // 0x20
    const hkClassMember *m_declaredMembers;   // 0x28
    int m_numDeclaredMembers;   // 0x30
    const void *m_defaults;   // 0x38
    const hkCustomAttributes *m_attributes;   // 0x40
    __declspec(align(4)) uint8_t m_flags[0x4];   // hkFlags<enum hkClass::FlagValues,unsigned int>, 0x48
    int m_describedVersion;   // 0x4c

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static const hkClass &staticClass();
    hkClass *getParent();
    const hkClass *getParent() const;
    int getInheritanceDepth() const;
    const hkClass *getDeclaredInterface(int) const;
    const hkClassEnum *getEnumByName(const char *) const;
    const hkClassEnum &getDeclaredEnum(int) const;
    const hkClassEnum *getDeclaredEnumByName(const char *) const;
    int getNumDeclaredEnums() const;
    int getMemberIndexByName(const char *) const;
    int getMemberIndexByNameCaseInsensitive(const char *) const;
    const hkClassMember *getDeclaredMemberByName(const char *) const;
    int getDeclaredMemberIndexByName(const char *) const;
    int getNumDeclaredMembers() const;
    void setObjectSize(int);
    unsigned int hasDefault(int) const;
};   // 0x50
