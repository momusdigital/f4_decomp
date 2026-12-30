// Functions of game/interface/hud/HUDTargetHealthModel in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include <xmmintrin.h>
#include "BSSpinLock.h"
#include <cstdint>
#include "NiPointer.h"

// @f4 0x140ada560  game/interface/hud/HUDTargetHealthModel.cpp:67
namespace ns_HUDTargetHealthModel_GetAngleDeltaToPlayer {
class NiPoint3
{
public:
    NiPoint3() {}
    NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
    float GetUnclampedZAngleFromVector() const;

    float x, y, z;
};

class NiPoint3A
{
public:
    union
    {
        __m128 m_v;
        struct { float x, y, z, w; };
    };
    NiPoint3A operator-(const NiPoint3A& arPt) const
    {
        NiPoint3A result;
        result.m_v = _mm_sub_ps(m_v, arPt.m_v);
        return result;
    }
    operator NiPoint3() const { return NiPoint3(x, y, z); }
};

class Actor
{
public:
    char pad[0xd0];
    NiPoint3A location;
};


class PlayerCamera
{
public:
    char pad[0x194];
    float fYaw;
};

extern PlayerCamera* BSTSingletonSDMBase_pinstanceS_PlayerCamera;
extern Actor* pPlayer_2;

float GetAngleDelta(float afAngle1, float afAngle2);

class HUDTargetHealthModel
{
public:
    float GetAngleDeltaToPlayer(const NiPointer<Actor>& arspActor) const;
};

// src: PC_PDB_2019 0x140ada560
float HUDTargetHealthModel::GetAngleDeltaToPlayer(const NiPointer<Actor>& arspActor) const
{
    float fResult = 0.0f;
    float fAngle = 0.0f;
    bool bHasDir = false;
    {
        NiPoint3 movedir = arspActor->location - pPlayer_2->location;
        if (movedir.x != 0.0f || movedir.y != 0.0f)
        {
            fAngle = movedir.GetUnclampedZAngleFromVector();
            bHasDir = true;
        }
    }
    if (bHasDir)
        fResult = GetAngleDelta(BSTSingletonSDMBase_pinstanceS_PlayerCamera->fYaw, fAngle);
    return fResult;
}
}   // namespace ns_HUDTargetHealthModel_GetAngleDeltaToPlayer

// @f4 0x140adb820  game/interface/hud/HUDTargetHealthModel.cpp:205
namespace ns_HUDTargetHealthModel_lambda_0369d940_operator_call {

struct __declspec(align(16)) NiPoint3A {
    float x;
    float y;
    float z;
    float w;
};

struct RefCountBase {
    void** vtable;                 // +0
    volatile long refCount;        // +8
};

struct Actor {
    uint8_t padding0[0x20];
    RefCountBase refBase;          // +0x20
    uint8_t padding30[0xd0 - 0x30];
    NiPoint3A position;            // +0xd0
};

struct PlayerCamera {
    uint8_t padding0[0x194];
    float yaw;                     // +0x194
};

struct Player {
    uint8_t padding0[0xd0];
    NiPoint3A position;            // +0xd0
};

inline __m128 positionDifference(const NiPoint3A* a, const NiPoint3A* b)
{
    return _mm_sub_ps(_mm_load_ps(reinterpret_cast<const float*>(a)),
                      _mm_load_ps(reinterpret_cast<const float*>(b)));
}

struct CachedTarget {
    Actor* actor;                  // +0
    bool resolved;                 // +8
    uint8_t padding9[7];
    void* source;                  // +0x10
};

// The target-health model's cached-target evaluator.  src: PC_PDB_2019
struct lambda_0369d9403e711b80996fe54eab096c63 {
    void* model;                   // +0
    CachedTarget* cached;          // +8

    int operator()() const;
};

extern PlayerCamera* BSTSingletonSDMBase_pinstanceS_PlayerCamera;
extern Player* volatile pPlayer_2;
extern const float RAD_TO_DEG_HUDTargetHealthModel;
extern const float real_3f800000;

extern Actor* GetAsActor_TESForm(void* reference);
extern void** BSTCachedCalculation_lambda_bf069a7c_operator_call(void* source);
float GetAngleDelta(float cameraYaw, float targetAngle);

// src: PC_PDB_2019 0x140adb820
int lambda_0369d9403e711b80996fe54eab096c63::operator()() const
{
    CachedTarget* cached = this->cached;
    if (!cached->resolved)
    {
        cached->actor = GetAsActor_TESForm(*BSTCachedCalculation_lambda_bf069a7c_operator_call(cached->source));
        if (!cached->resolved)
            cached->resolved = true;
    }

    Actor* actor = cached->actor;
    if (actor)
        _InterlockedIncrement(&actor->refBase.refCount);

    float angle = 0.0f;
    __m128 diff = positionDifference(&actor->position, &pPlayer_2->position);
    NiPoint3A delta;
    _mm_store_ps(reinterpret_cast<float*>(&delta), diff);
    NiPoint3 direction;
    direction.x = _mm_cvtss_f32(diff);
    direction.y = _mm_cvtss_f32(_mm_shuffle_ps(diff, diff, 0x55));
    direction.z = _mm_cvtss_f32(_mm_shuffle_ps(diff, diff, 0xaa));
    if (direction.x != 0.0f || direction.y != 0.0f)
    {
        angle = direction.GetUnclampedZAngleFromVector();
        angle = GetAngleDelta(BSTSingletonSDMBase_pinstanceS_PlayerCamera->yaw, angle);
    }

    float degrees = angle * RAD_TO_DEG_HUDTargetHealthModel;
    float rounded = static_cast<float>(static_cast<int>(degrees));
    if (rounded - degrees < 0.0f)
        rounded = rounded + real_3f800000;
    int heading = static_cast<int>(rounded);
    (void)delta;

    if (actor)
    {
        RefCountBase* refBase = &actor->refBase;
        const long count = _InterlockedDecrement(&refBase->refCount);
        if ((count & 0x3ff) == 0)
        {
            typedef void (__fastcall *DestroyFn)(RefCountBase*);
            reinterpret_cast<DestroyFn>(refBase->vtable[1])(refBase);
        }
    }
    return heading;
}
}   // namespace ns_HUDTargetHealthModel_lambda_0369d940_operator_call

// @f4 0x140adc170  game/interface/hud/HUDTargetHealthModel.cpp:233
namespace ns_HUDTargetHealthModel_lambda_41816e3c_operator_call {
struct Closure
{
    float operator()() const;
};

struct CachedPercentFloat
{
    float value;
    uint8_t initialized;
    uint8_t pad05[3];
    Closure evaluator;

    float Get()
    {
        if (!initialized)
        {
            value = evaluator();
            if (!initialized)
                initialized = 1;
        }
        return value;
    }
};

// src: PC_PDB_2019 0x140adc170 (<lambda_41816e3cf5b4b1ecf322eecf32d58851>::operator())
struct ClampedPercentLambda
{
    CachedPercentFloat* cachedValue;

    float operator()() const;
};

// src: PC_PDB_2019 0x140adc170
float ClampedPercentLambda::operator()() const
{
    if (0.0f == cachedValue->Get())
        return 0.0f;
    float result = cachedValue->Get() * 100.0f;
    if (result > 100.0f)
        return 100.0f;
    return result >= 1.0f ? result : 1.0f;
}
}   // namespace ns_HUDTargetHealthModel_lambda_41816e3c_operator_call

// @f4 0x140adfe90  bscore/BSTOptional.h:275
// BSTOptional<HUDEnemyHealthDisplayData>::SetValueIfDifferent
// src: PC_PDB_2019 0x140adfe90
// Original unit: Game/Interface/HUD/HUDTargetHealthModel.cpp (HUDTargetHealthModel.obj)

// ---------------------------------------------------------------------------
// Support types.  None of these live in the shared include/ headers yet, so they are
// declared here with the layouts the 2019-10-20 PC development build reports.
// ---------------------------------------------------------------------------

// A reference-counted, interned string handle.  src: PC_PDB_2019 (class BSFixedString, 8 bytes)
class BSFixedString {
public:
    // Two handles compare by their interned pointer, not by the characters they spell.
    bool operator==(const BSFixedString& arOther) const { return m_psz == arOther.m_psz; }

    const char* m_psz;
};

// The payload the enemy health bar displays.  src: PC_PDB_2019 (struct HUDEnemyHealthDisplayData, 24 bytes)
struct HUDEnemyHealthDisplayData {
    // Field-by-field equality, in the order the engine weighs them: the warning colour
    // decides the bar's look, the two health values drive its fill, and the three
    // icons sit on top of it.
    int operator==(const HUDEnemyHealthDisplayData& arOther) const
    {
        return UseHUDWarningColor == arOther.UseHUDWarningColor &&
               BackgroundHealth == arOther.BackgroundHealth &&
               EnemyHealth == arOther.EnemyHealth &&
               TargetName == arOther.TargetName &&
               ShowLegendaryIcon == arOther.ShowLegendaryIcon &&
               ShowSkullIcon == arOther.ShowSkullIcon;
    }

    BSFixedString TargetName;
    float EnemyHealth;
    float BackgroundHealth;
    bool UseHUDWarningColor;
    bool ShowLegendaryIcon;
    bool ShowSkullIcon;
};

// A value that may or may not be present.  src: PC_PDB_2019 (class BSTOptional<T>, 32 bytes:
// the aligned value storage at +0, the presence flag at +24)
template <class T>
class BSTOptional {
public:
    void SetValue(const T& arValue);  // 0x140a2dc30

    bool SetValueIfDifferent(const T& arValue);

    T value;
    bool hasValue;
};

// ---------------------------------------------------------------------------

// Publish the payload only when it actually changed, so the HUD is not rebuilt on every
// frame that reports the same enemy.  Returns whether a new value was stored.
bool BSTOptional<HUDEnemyHealthDisplayData>::SetValueIfDifferent(const HUDEnemyHealthDisplayData& arValue)
{
    // An absent value never matches, so the first report always publishes.
    const int nSame = hasValue && (value == arValue);
    const unsigned char cSame = static_cast<unsigned char>(nSame);
    const bool bDifferent = (cSame == 0);
    if (bDifferent) {
        SetValue(arValue);
    }
    return bDifferent;
}

// @f4 0x140adff50  bscore/BSTValueEvent.h:353
struct Data_adff50 {
    uint64_t q00;
    float f08;
    float f0c;
    uint8_t b10;
    uint8_t b11;
    uint8_t b12;
    uint8_t unk13[5];
    uint8_t b18;
    uint8_t unk19[7];

    bool Equals(const Data_adff50* rhs) const {
        return b18 &&
               b10 == rhs->b10 &&
               f0c == rhs->f0c &&
               f08 == rhs->f08 &&
               q00 == rhs->q00 &&
               b11 == rhs->b11 &&
               b12 == rhs->b12;
    }
};

struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) { target->Lock(); }
    ~LockGuard() { if (target) target->Unlock(); }
    BSSpinLock* target;
};

struct Obj {
    uint8_t unk00[0x8];
    Data_adff50 opt8;
    BSSpinLock lock28;

    bool TargetFunc(const Data_adff50* rhs);
};

extern "C" void BSTOptional_HUDEnemyHealthDisplayData_SetValue(Data_adff50*, const Data_adff50*);
extern "C" void BSTValueEventSource_HUDEnemyHealthDisplayEvent_BroadcastEvent(void*);

bool Obj::TargetFunc(const Data_adff50* rhs) {
    LockGuard guard(&lock28);
    bool diff = !opt8.Equals(rhs);
    if (diff) {
        BSTOptional_HUDEnemyHealthDisplayData_SetValue(&opt8, rhs);
        BSTValueEventSource_HUDEnemyHealthDisplayEvent_BroadcastEvent(this);
    }
    return diff;
}
