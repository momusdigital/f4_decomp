// hkbHandle: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"

class hkLocalFrame;
class hkTransformf;
class hkbCharacter;
class hkbPhysicsInterface;

class hkbHandle : public hkReferencedObject
{
public:
    virtual ~hkbHandle();
    void clear();
    bool isValid() const;
    void getWorldFromHandleTransform(hkbPhysicsInterface *, hkTransformf &, void *) const;
    void getExtrapolatedWorldFromHandle(hkbPhysicsInterface *, hkTransformf &, float) const;
    static bool areHandlesSame(const hkbHandle &, const hkbHandle &);

    const hkLocalFrame *m_frame;   // 0x10
    __declspec(align(8)) uint8_t m_rigidBody[0x8];   // hkRefPtr<hkReferencedObject>, 0x18
    hkbCharacter *m_character;   // 0x20
    short m_animationBoneIndex;   // 0x28
};   // 0x30
