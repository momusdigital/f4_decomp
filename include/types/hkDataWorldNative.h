// hkDataWorldNative: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkBool.h"
#include "types/hkDataWorld.h"
#include "types/hkTypeManager.h"
#include "types/hkVariant.h"

struct _hkDataObject_MemberHandle;
class hkClass;
class hkClassNameRegistry;
class hkDataArrayImpl;
class hkDataClass;
class hkDataClassImpl;
struct hkDataClass_MemberInfo;
class hkDataObject;
class hkDataObjectImpl;
class hkTypeManager;

class hkVtableClassRegistry;
class hkDataWorldNative : public hkDataWorld
{
public:
    virtual ~hkDataWorldNative();
    virtual void *getTypeFromMemberType(int, int, const hkClass *, int);
    virtual hkDataObject getContents() const;
    virtual hkDataObjectImpl *newObject(const hkDataClass &, bool) const;
    virtual hkDataArrayImpl *newArray(hkDataObject &, const _hkDataObject_MemberHandle *, const hkDataClass_MemberInfo &) const;
    virtual hkDataClassImpl *findClass(const char *) const;
    hkDataObjectImpl *wrapObject(void *, const hkClass &) const;
    virtual hkTypeManager &getTypeManager();
    void setContents(void *, const hkClass &);
    void setClassRegistry(const hkClassNameRegistry *);

    __declspec(align(8)) uint8_t m_reg[0x8];   // hkRefPtr<hkClassNameRegistry const >, 0x10
    __declspec(align(8)) uint8_t m_vtable[0x8];   // hkRefPtr<hkVtableClassRegistry const >, 0x18
    __declspec(align(8)) uint8_t m_infoReg[0x8];   // hkRefPtr<hkTypeInfoRegistry const >, 0x20
    __declspec(align(8)) uint8_t m_classes[0x18];   // hkStringMap<hkDataClassNative *,hkContainerHeapAllocator>, 0x28
    hkVariant m_contents;   // 0x40
    hkBool m_accessSerializeIgnored;   // 0x50
    hkTypeManager m_typeManager;   // 0x58
    __declspec(align(8)) uint8_t m_buffer[0x10];   // hkArray<unsigned char,hkContainerHeapAllocator>, 0x158

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void setVtableRegistry(const hkVtableClassRegistry *);
};   // 0x168
