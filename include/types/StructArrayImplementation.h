// StructArrayImplementation: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkDataArrayImpl.h"

struct _hkDataObject_MemberHandle;
class hkDataClassImpl;
class hkDataObjectImpl;
class hkDataWorldDict;

class hkMemoryAllocator;
struct StructArrayImplementation : public hkDataArrayImpl
{
public:
    virtual ~StructArrayImplementation();
    int _find(const char *) const;
    int _find(const _hkDataObject_MemberHandle *) const;
    virtual const hkDataClassImpl *getClass() const;
    virtual hkDataObjectImpl *asObject(int) const;
    virtual int getSize() const;

    __declspec(align(8)) uint8_t m_memberData[0x10];   // hkArrayBase<StructArrayImplementation::MemberData>, 0x10
    __declspec(align(8)) uint8_t m_class[0x8];   // hkRefPtr<hkDataClassDict const >, 0x20
    void *m_type;   // hkTypeManager::Type *, 0x28
    int m_size;   // 0x30
    hkDataWorldDict *m_world;   // 0x38

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    hkMemoryAllocator &getAllocator();
    int addMember(const _hkDataObject_MemberHandle *);
};   // 0x40
