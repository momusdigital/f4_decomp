// hkbAttachmentModifier: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/hkbEventProperty.h"
#include "types/hkbModifier.h"

struct hkbAttachmentInstance;
class hkbAttachmentSetup;
class hkbContext;
class hkbHandle;

class hkClass;
class hkbCharacter;
class hkbEventProperty;
class hkbSymbolIdMap;
class hkbAttachmentModifier : public hkbModifier
{
public:
    virtual ~hkbAttachmentModifier();
    virtual void deactivate(const hkbContext &);
    virtual void update(const hkbContext &, float);
    void setAttachmentSetup(hkbAttachmentSetup *);
    void attach(const hkbContext &);
    void detach(const hkbContext &);

    hkbEventProperty m_sendToAttacherOnAttach;   // 0x58
    hkbEventProperty m_sendToAttacheeOnAttach;   // 0x68
    hkbEventProperty m_sendToAttacherOnDetach;   // 0x78
    hkbEventProperty m_sendToAttacheeOnDetach;   // 0x88
    __declspec(align(8)) uint8_t m_attachmentSetup[0x8];   // hkRefPtr<hkbAttachmentSetup>, 0x98
    hkbHandle *m_attacherHandle;   // 0xa0
    hkbHandle *m_attacheeHandle;   // 0xa8
    int m_attacheeLayer;   // 0xb0
    __declspec(align(8)) uint8_t m_attacheeRB[0x8];   // hkRefPtr<hkReferencedObject>, 0xb8
    uint8_t m_oldMotionType[0x1];   // hkEnum<enum hkbRigidBodySetup::Type,unsigned char>, 0xc0
    int m_oldFilterInfo;   // 0xc4
    hkbAttachmentInstance *m_attachment;   // 0xc8

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static const hkClass &staticClass();
    void sendEventToCharacter(const hkbContext &, const hkbEventProperty &, hkbSymbolIdMap *, hkbCharacter *);
};   // 0xd0
