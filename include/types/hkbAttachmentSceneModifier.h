// hkbAttachmentSceneModifier: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkbSceneModifier.h"

class hkbAttachmentManager;
struct hkbSceneCharacters;

class hkbAttachmentSceneModifier : public hkbSceneModifier
{
public:
    virtual ~hkbAttachmentSceneModifier();
    virtual void modify(hkbSceneCharacters &, float);

    hkbAttachmentManager *m_attachmentManager;   // 0x10
};   // 0x18
