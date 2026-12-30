// hkObjectCopier: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"
#include "types/hkBool.h"
#include "types/hkStructureLayout.h"

class hkClass;
class hkClassMember;
class hkRelocationInfo;
struct hkResult;
class hkStreamWriter;
class hkStructureLayout;

class hkObjectCopier : public hkReferencedObject
{
public:
    virtual ~hkObjectCopier();
    virtual hkResult copyObject(const void *, const hkClass &, hkStreamWriter *, const hkClass &, hkRelocationInfo &);
    virtual unsigned int areMembersCompatible(const hkClassMember &, const hkClassMember &);
    virtual const hkClass *lookupClass(const hkClass &);
    const hkStructureLayout &getLayoutOut() const;
    const hkStructureLayout &getLayoutIn() const;

    hkStructureLayout m_layoutIn;   // 0x10
    hkStructureLayout m_layoutOut;   // 0x14
    __declspec(align(4)) uint8_t m_flags[0x4];   // hkFlags<enum hkObjectCopier::ObjectCopierFlagBits,unsigned int>, 0x18
    hkBool m_byteSwap;   // 0x1c
};   // 0x20
