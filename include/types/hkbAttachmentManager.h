// hkbAttachmentManager: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class hkCriticalSection;
struct hkbAttachmentInstance;
class hkbAttachmentSetup;
struct hkbAttachmentTargets;
class hkbCharacter;
class hkbPhysicsInterface;
struct hkbSceneCharacters;

class hkbAttachmentManager
{
public:
    hkbAttachmentInstance *attach(hkbAttachmentSetup *, const hkbAttachmentTargets &);
    unsigned int detach(hkbAttachmentInstance *, bool);
    void detachCharacter(hkbCharacter *);
    void update(float, hkbSceneCharacters &, bool);
    void setPhysicsInterface(hkbPhysicsInterface *);
    void insert(hkbAttachmentInstance *);
    void updateKeyframeRigidBody(float, hkbAttachmentInstance *, hkbSceneCharacters &);
    void updateSetWorldFromModel(float, hkbAttachmentInstance *, hkbSceneCharacters &, bool);
    void addConstraint(hkbAttachmentInstance *);
    void removeConstraint(hkbAttachmentInstance *);

    __declspec(align(8)) uint8_t m_attachments[0x10];   // hkArray<hkbAttachmentInstance *,hkContainerHeapAllocator>, 0x0
    __declspec(align(8)) uint8_t m_physicsInterface[0x8];   // hkRefPtr<hkbPhysicsInterface>, 0x10
    hkCriticalSection *m_criticalSection;   // 0x18
};   // 0x20
