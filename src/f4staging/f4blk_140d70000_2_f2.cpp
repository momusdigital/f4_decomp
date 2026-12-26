// src/f4staging/f4blk_140d70000_2_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include <math.h>
#include <xmmintrin.h>

// @f4 0x140d720c0
namespace f4m_140d720c0 {
// src: PC_PDB_2019 0x140d720c0
// Actor::SetHeading: gives the actor a new heading. The heading is accepted only
// when the actor's animation state allows a free turn and the movement
// controller is not already running an animation on the actor. The requested
// angle is wrapped into one full turn before it is handed to the reference.

// A node of the animation graph.
class AnimNode
{
public:
    virtual ~AnimNode();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual bool IsPlaying();   // 0x20
};

// The movement of one actor: the animation graph node and the path it walks.
class MovementControllerNPC
{
public:
    virtual ~MovementControllerNPC();
    virtual void vf01();
    virtual void vf02();
    virtual AnimNode* GetNode(const BSFixedString& arName);   // 0x18
};

// The animation state of an actor. The state word packs the animation stage and
// the movement stage, four bits each.
class ActorState
{
public:
    virtual ~ActorState();
    virtual void vf01(); virtual void vf02(); virtual void vf03(); virtual void vf04(); virtual void vf05();
    virtual void vf06(); virtual void vf07(); virtual void vf08(); virtual void vf09(); virtual void vf10();
    virtual void vf11(); virtual void vf12(); virtual void vf13(); virtual void vf14(); virtual void vf15();
    virtual void vf16(); virtual void vf17(); virtual void vf18(); virtual void vf19(); virtual void vf20();
    virtual void vf21(); virtual void vf22(); virtual void vf23(); virtual void vf24(); virtual void vf25();
    virtual void vf26(); virtual void vf27(); virtual void vf28(); virtual void vf29(); virtual void vf30();
    virtual void vf31(); virtual void vf32(); virtual void vf33(); virtual void vf34(); virtual void vf35();
    virtual int IsStateLocked();    // 0x120

    uint32_t m_uiState;             // 0x08 (0x130 in an Actor): packed stage words
};

// Every reference in the world: the placement and the rotation.
class TESObjectREFR
{
public:
    virtual ~TESObjectREFR();
    virtual void vf01();

    void SetAngleOnReferenceZ(float afAngle);

    char m_kReference[0x108];       // 0x08
};

// The target of the magic effects of a reference.
class MagicTarget
{
public:
    virtual ~MagicTarget();

    char m_kMagicTarget[0x10];      // 0x08
};

// A set of flags held in one word, read one bit at a time.
class ActorFlags
{
public:
    bool IsSet(uint32_t auiBit) const { return ((m_uiFlags >> auiBit) & 1) != 0; }

    uint32_t m_uiFlags;     // 0x00
};

// A creature or a person in the world.
class Actor : public TESObjectREFR, public MagicTarget, public ActorState
{
public:
    void SetHeading(float afAngle);

    char m_kActor[0x198];                           // 0x138
    ActorFlags m_uFlags;                            // 0x2d0
    char m_kActorTwo[0x44];                         // 0x2d4
    MovementControllerNPC* spMovementController;    // 0x318
};

extern "C" const float DAT_145ac6788;               // one full turn, in degrees
extern "C" BSFixedString DAT_1465946b8;             // the name of the idle animation

void Actor::SetHeading(float afAngle)
{
    uint32_t uiStage = (m_uiState >> 17) & 0xF;

    // Only the free standing stages take a new heading directly; the other
    // stages need the animation state to release the actor first.
    if (!(uiStage == 0 || uiStage == 4 || uiStage == 7 || uiStage == 8))
    {
        if (uiStage != 6)
            return;
        if (IsStateLocked() == 0)
            return;
    }

    // While the movement controller is running an animation of its own, the
    // heading belongs to that animation.
    if (m_uFlags.IsSet(4)
        || (((m_uiState >> 21) & 0xF) != 0 && ((m_uiState >> 21) & 0xF) != 7))
    {
        MovementControllerNPC* pController = spMovementController;
        if (!pController)
            return;

        AnimNode* pNode = pController->GetNode(DAT_1465946b8);
        if (!pNode)
            return;

        if (pNode->IsPlaying())
            return;
    }

    float fAngle = fmodf(afAngle, DAT_145ac6788);
    if (fAngle < 0.0f)
        fAngle += DAT_145ac6788;

    SetAngleOnReferenceZ(fAngle);
}
}   // namespace f4m_140d720c0

// @f4 0x140d72190
namespace f4m_140d72190 {
// FUN_140d72190: turns the actor to face the target: takes the offset to the target and, when
// it is not straight up or down, sets the heading computed from it.

struct HeadingVector
{
    float x;
    float y;
    float z;
};

float FUN_141b8f780(HeadingVector* a_vector);

struct FacingActor
{
    void FUN_140d72190(const FacingActor* a_target);
    void FUN_140d720c0(float a_heading);

    unsigned char pad00[0xd0];
    __m128 position;
};

void FacingActor::FUN_140d72190(const FacingActor* a_target)
{
    __m128 offset = _mm_sub_ps(a_target->position, position);
    HeadingVector vector;
    vector.x = _mm_cvtss_f32(offset);
    vector.y = _mm_cvtss_f32(_mm_shuffle_ps(offset, offset, 0x55));
    vector.z = _mm_cvtss_f32(_mm_shuffle_ps(offset, offset, 0xaa));
    if (vector.x != 0.0f || vector.y != 0.0f) {
        FUN_140d720c0(FUN_141b8f780(&vector));
    }
}
}   // namespace f4m_140d72190
