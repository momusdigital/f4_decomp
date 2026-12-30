#include "f4_common.h"
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "hkbContext.h"
#include "shared/hkbEventBase.h"
#include "types/hkLocalFrameCollector.h"

// Havok behavior types used by hkbMoveBoneAttachmentModifier::handleEvent.
// hkbContext comes from the shared header; the others are declared here because
// include/ does not carry them yet.

class hkbNode;
class hkbEventPayload;


// src: PDB 1.10.155
class hkbEvent : public hkbEventBase
{
public:
    hkbNode* m_sender;             // 0x10
};

// src: PDB 1.10.155
class hkLocalFrame : public hkReferencedObject
{
public:
    virtual void getLocalTransform(hkTransformf* transform) = 0;                                  // slot 4
    virtual void setLocalTransform(const hkTransformf* transform) = 0;                            // slot 5
    virtual void getLocalPosition(hkVector4f* position) = 0;                                      // slot 6
    virtual void getNearbyFrames(const hkVector4f* position, float radius, hkLocalFrameCollector* collector) = 0;  // slot 7
    virtual const char* getName() = 0;                                                             // slot 8
};

// src: PDB 1.10.155
class hkaSkeleton : public hkReferencedObject
{
public:
    struct LocalFrameOnBone
    {
        hkRefPtr<hkLocalFrame> m_localFrame;   // 0x00
        hkInt16 m_boneIndex;                   // 0x08
    };

    hkStringPtr m_name;                         // 0x10
    char m_preLocalFrames[0x50];                // 0x18: parent indices, bones, reference pose, floats, float slots
    hkArray<LocalFrameOnBone, hkContainerHeapAllocator> m_localFrames;   // 0x68
};

// src: PDB 1.10.155
class hkbCharacterSetup : public hkReferencedObject
{
public:
    char m_preAnimationSkeleton[0x10];         // 0x10: retargeting skeleton mappers
    hkRefPtr<const hkaSkeleton> m_animationSkeleton;   // 0x20
};

// src: PDB 1.10.155
class __declspec(align(16)) hkaBoneAttachment : public hkReferencedObject
{
public:
    hkStringPtr m_originalSkeletonName;        // 0x10
    hkMatrix4f m_boneFromAttachment;            // 0x20
    hkRefVariant m_attachment;                  // 0x60
    hkStringPtr m_name;                        // 0x68
    hkInt16 m_boneIndex;                       // 0x70
};

// src: PDB 1.10.155
class hkbCharacter : public hkReferencedObject
{
public:
    char m_preSetup[0x68];                     // 0x10
    hkRefPtr<hkbCharacterSetup> m_setup;       // 0x78
    char m_preBoneAttachments[0x28];            // 0x80
    hkArray<hkaBoneAttachment*, hkContainerHeapAllocator> m_boneAttachments;   // 0xa8
};

// src: PDB 1.10.155
class hkbModifier : public hkReferencedObject
{
public:
    char m_baseFields[0x48];                   // 0x10 .. 0x58
};

// src: PC_PDB_2019 0x141ef12a0
class hkbMoveBoneAttachmentModifier : public hkbModifier
{
public:
    virtual void handleEvent(const hkbContext& context, hkbEvent e);   // slot 9 in the game's table
private:
    int m_activateEventId;                     // 0x58
    hkStringPtr m_attachment;                  // 0x60
    hkStringPtr m_localFrame;                  // 0x68
};


// Q14: the bone update is an inline step of its own; written inline in the loop, the compiler reloads the
// matrix columns it has just stored instead of keeping them in registers as the game does.
static __forceinline void moveBoneAttachment( hkaBoneAttachment* boneAttachment, const hkaSkeleton::LocalFrameOnBone& localFrameOnBone )
{
    boneAttachment->m_boneIndex = localFrameOnBone.m_boneIndex;
    hkTransformf transform;
    localFrameOnBone.m_localFrame->getLocalTransform( &transform );
    boneAttachment->m_boneFromAttachment.set( transform );
}

// src: PC_PDB_2019 0x141ef12a0
void hkbMoveBoneAttachmentModifier::handleEvent(const hkbContext& context, hkbEvent e)
{
    if ( m_activateEventId != -1 && m_activateEventId == e.m_id )
    {
        hkbCharacter* character = context.m_character;
        const hkaSkeleton* animationSkeleton = character->m_setup->m_animationSkeleton;
        if ( animationSkeleton )
        {
            for ( int i = 0; i < animationSkeleton->m_localFrames.getSize(); ++i )
            {
                if ( m_localFrame == animationSkeleton->m_localFrames[i].m_localFrame->getName() )
                {
                    const hkaSkeleton::LocalFrameOnBone* localFrameOnBone = &animationSkeleton->m_localFrames[i];
                    if ( localFrameOnBone != nullptr && localFrameOnBone->m_localFrame != nullptr )
                    {
                        for ( int j = 0; j < character->m_boneAttachments.getSize(); ++j )
                        {
                            if ( character->m_boneAttachments[j]->m_name == m_attachment )
                            {
                                moveBoneAttachment( character->m_boneAttachments[j], *localFrameOnBone );
                            }
                        }
                    }
                    return;
                }
            }
        }
    }
}
