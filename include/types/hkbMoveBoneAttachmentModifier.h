// hkbMoveBoneAttachmentModifier: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkStringPtr.h"
#include "types/hkbModifier.h"

class hkbContext;
class hkbEvent;

class hkbMoveBoneAttachmentModifier : public hkbModifier
{
public:
    virtual ~hkbMoveBoneAttachmentModifier();
    virtual void handleEvent(const hkbContext &, const hkbEvent);

    int m_activateEventId;   // 0x58
    hkStringPtr m_attachment;   // 0x60
    hkStringPtr m_localFrame;   // 0x68
};   // 0x70
