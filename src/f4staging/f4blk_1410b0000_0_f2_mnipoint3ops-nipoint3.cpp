// src/f4staging/f4blk_1410b0000_0_f2_mnipoint3ops-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSFixedString.h"
#include "NiPoint3.h"
#include <intrin.h>
#include <math.h>

// @f4 0x1410b0570
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_1410b0570 {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

class NiAVObject;
class Projectile;
class SpellItem;
class BGSKeyword;
class Actor;

// src: PC_PDB_2019 0x140db8e40
class ActorStance
{
public:
    ActorStance();

private:
    unsigned short stance;
};

// src: PC_PDB_2019 0x1410b0570
class TESForm
{
    // src: reasoned names for the unneeded virtual slots
    virtual void ReservedFormSlot00();
    virtual void ReservedFormSlot01();
    virtual void ReservedFormSlot02();
    virtual void ReservedFormSlot03();
    virtual void ReservedFormSlot04();
    virtual void ReservedFormSlot05();
    virtual void ReservedFormSlot06();
    virtual void ReservedFormSlot07();
    virtual void ReservedFormSlot08();
    virtual void ReservedFormSlot09();
    virtual void ReservedFormSlot0A();
    virtual void ReservedFormSlot0B();
    virtual void ReservedFormSlot0C();
    virtual void ReservedFormSlot0D();
    virtual void ReservedFormSlot0E();
    virtual void ReservedFormSlot0F();
    virtual void ReservedFormSlot10();
    virtual void ReservedFormSlot11();
    virtual void ReservedFormSlot12();
    virtual void ReservedFormSlot13();
    virtual void ReservedFormSlot14();
    virtual void ReservedFormSlot15();
    virtual void ReservedFormSlot16();
    virtual void ReservedFormSlot17();
    virtual void ReservedFormSlot18();
    virtual void ReservedFormSlot19();
    virtual void ReservedFormSlot1A();
    virtual void ReservedFormSlot1B();
    virtual void ReservedFormSlot1C();
    virtual void ReservedFormSlot1D();
    virtual void ReservedFormSlot1E();
    virtual void ReservedFormSlot1F();
    virtual void ReservedFormSlot20();
    virtual void ReservedFormSlot21();
    virtual void ReservedFormSlot22();
    virtual void ReservedFormSlot23();
    virtual void ReservedFormSlot24();
    virtual void ReservedFormSlot25();
    virtual void ReservedFormSlot26();
    virtual void ReservedFormSlot27();
    virtual void ReservedFormSlot28();
    virtual void ReservedFormSlot29();
    virtual void ReservedFormSlot2A();
    virtual void ReservedFormSlot2B();
    virtual void ReservedFormSlot2C();
    virtual void ReservedFormSlot2D();
    virtual void ReservedFormSlot2E();
    virtual void ReservedFormSlot2F();
    virtual void ReservedFormSlot30();
    virtual void ReservedFormSlot31();
    virtual void ReservedFormSlot32();
    virtual void ReservedFormSlot33();
    virtual void ReservedFormSlot34();
    virtual void ReservedFormSlot35();
    virtual void ReservedFormSlot36();
    virtual void ReservedFormSlot37();
    virtual void ReservedFormSlot38();
    virtual void ReservedFormSlot39();
    virtual void ReservedFormSlot3A();
    virtual void ReservedFormSlot3B();
    virtual void ReservedFormSlot3C();
    virtual void ReservedFormSlot3D();
    virtual void ReservedFormSlot3E();
    virtual void ReservedFormSlot3F();
    virtual void ReservedFormSlot40();
    virtual void ReservedFormSlot41();
    virtual void ReservedFormSlot42();
    virtual void ReservedFormSlot43();
    virtual void ReservedFormSlot44();
    virtual void ReservedFormSlot45();
    virtual void ReservedFormSlot46();
    virtual void ReservedFormSlot47();
    virtual void ReservedFormSlot48();
    virtual void ReservedFormSlot49();

public:
    enum FormType
    {
        kActorReference = 0x41
    };

    bool IsActor() const { return formType == kActorReference; }

private:
    const void* sourceFiles;
    unsigned int formFlags;
    unsigned int formID;
    unsigned short inGameFormFlags;
    unsigned char formType;
};

// src: modding community
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
            DeleteThis();
    }

private:
    long refCount;
};

// src: PC_PDB_2019 0x1410b0570
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
    // src: reasoned names for the unneeded virtual slots
    virtual void ReservedReferenceSlot4A();
    virtual void ReservedReferenceSlot4B();
    virtual void ReservedReferenceSlot4C();
    virtual void ReservedReferenceSlot4D();
    virtual void ReservedReferenceSlot4E();
    virtual void ReservedReferenceSlot4F();
    virtual void ReservedReferenceSlot50();
    virtual void ReservedReferenceSlot51();
    virtual void ReservedReferenceSlot52();
    virtual void ReservedReferenceSlot53();
    virtual void ReservedReferenceSlot54();
    virtual void ReservedReferenceSlot55();
    virtual void ReservedReferenceSlot56();
    virtual void ReservedReferenceSlot57();
    virtual void ReservedReferenceSlot58();
    virtual void ReservedReferenceSlot59();
    virtual void ReservedReferenceSlot5A();
    virtual void ReservedReferenceSlot5B();
    virtual void ReservedReferenceSlot5C();
    virtual void ReservedReferenceSlot5D();
    virtual void ReservedReferenceSlot5E();
    virtual void ReservedReferenceSlot5F();
    virtual void ReservedReferenceSlot60();
    virtual void ReservedReferenceSlot61();
    virtual void ReservedReferenceSlot62();
    virtual void ReservedReferenceSlot63();
    virtual void ReservedReferenceSlot64();
    virtual void ReservedReferenceSlot65();
    virtual void ReservedReferenceSlot66();
    virtual void ReservedReferenceSlot67();
    virtual void ReservedReferenceSlot68();
    virtual void ReservedReferenceSlot69();
    virtual void ReservedReferenceSlot6A();
    virtual void ReservedReferenceSlot6B();
    virtual void ReservedReferenceSlot6C();
    virtual void ReservedReferenceSlot6D();
    virtual void ReservedReferenceSlot6E();
    virtual void ReservedReferenceSlot6F();
    virtual void ReservedReferenceSlot70();
    virtual void ReservedReferenceSlot71();
    virtual void ReservedReferenceSlot72();
    virtual void ReservedReferenceSlot73();
    virtual void ReservedReferenceSlot74();
    virtual void ReservedReferenceSlot75();
    virtual void ReservedReferenceSlot76();
    virtual void ReservedReferenceSlot77();
    virtual void ReservedReferenceSlot78();
    virtual void ReservedReferenceSlot79();
    virtual void ReservedReferenceSlot7A();
    virtual void ReservedReferenceSlot7B();
    virtual void ReservedReferenceSlot7C();
    virtual void ReservedReferenceSlot7D();
    virtual void ReservedReferenceSlot7E();
    virtual void ReservedReferenceSlot7F();
    virtual void ReservedReferenceSlot80();
    virtual void ReservedReferenceSlot81();
    virtual void ReservedReferenceSlot82();
    virtual void ReservedReferenceSlot83();
    virtual void ReservedReferenceSlot84();
    virtual void ReservedReferenceSlot85();
    virtual void ReservedReferenceSlot86();
    virtual void ReservedReferenceSlot87();
    virtual void ReservedReferenceSlot88();
    virtual void ReservedReferenceSlot89();
    virtual void ReservedReferenceSlot8A();

public:
    // src: PC_PDB_2019 0x14042ad90
    virtual NiAVObject* Get3D(bool firstPerson) const;
    virtual void ReservedReferenceSlot8C();
    virtual void ReservedReferenceSlot8D();
    virtual void ReservedReferenceSlot8E();
    virtual void ReservedReferenceSlot8F();
    virtual void ReservedReferenceSlot90();
    virtual void ReservedReferenceSlot91();
    virtual void ReservedReferenceSlot92();
    virtual void ReservedReferenceSlot93();
    virtual void ReservedReferenceSlot94();
    virtual void ReservedReferenceSlot95();
    virtual void ReservedReferenceSlot96();
    virtual void ReservedReferenceSlot97();
    virtual void ReservedReferenceSlot98();
    virtual void ReservedReferenceSlot99();
    virtual void ReservedReferenceSlot9A();
    virtual void ReservedReferenceSlot9B();
    virtual void ReservedReferenceSlot9C();
    virtual void ReservedReferenceSlot9D();
    virtual void ReservedReferenceSlot9E();
    virtual void ReservedReferenceSlot9F();
    virtual void ReservedReferenceSlotA0();
    virtual void ReservedReferenceSlotA1();
    virtual void ReservedReferenceSlotA2();
    virtual void ReservedReferenceSlotA3();
    virtual void ReservedReferenceSlotA4();
    virtual void ReservedReferenceSlotA5();
    virtual void ReservedReferenceSlotA6();
    virtual void ReservedReferenceSlotA7();
    virtual void ReservedReferenceSlotA8();
    virtual void ReservedReferenceSlotA9();
    virtual void ReservedReferenceSlotAA();
    virtual void ReservedReferenceSlotAB();
    virtual void ReservedReferenceSlotAC();
    virtual void ReservedReferenceSlotAD();
    virtual void ReservedReferenceSlotAE();
    virtual void ReservedReferenceSlotAF();
    virtual void ReservedReferenceSlotB0();
    virtual void ReservedReferenceSlotB1();
    virtual void ReservedReferenceSlotB2();
    virtual void ReservedReferenceSlotB3();
    virtual void ReservedReferenceSlotB4();
    virtual void ReservedReferenceSlotB5();
    virtual void ReservedReferenceSlotB6();
    virtual void ReservedReferenceSlotB7();
    virtual void ReservedReferenceSlotB8();
    virtual void ReservedReferenceSlotB9();
    virtual void ReservedReferenceSlotBA();
    virtual void ReservedReferenceSlotBB();
    virtual void ReservedReferenceSlotBC();
    virtual void ReservedReferenceSlotBD();
    virtual void ReservedReferenceSlotBE();
    virtual void ReservedReferenceSlotBF();

public:
    // src: PC_PDB_2019 0x14040f520
    virtual bool IsDead(bool notEssential) const;
};

// src: PC_PDB_2019 0x1410b0570
class Actor : public TESObjectREFR
{
public:

    bool IsOnMount() const;
    ActorStance GetFullStance() const;
    void GetStanceLookingLocation(const ActorStance& stance, const NiPoint3& location,
                                  const NiPoint3& rotation, NiPoint3& lookingLocation) const;
};

// src: modding community
template <class T>
class NiPointer
{
public:
    NiPointer() : pointer(nullptr) {}

    ~NiPointer()
    {
        if (pointer)
            pointer->DecRefCount();
    }

    operator T*() const { return pointer; }

private:
    T* pointer;
};

// src: PC_PDB_2019 0x140efe680
class PlayerCharacter : public Actor
{
public:
    void GetAutoAimActor(NiPointer<Actor>& actor) const throw();
    void ApplyAutoAimActor(Projectile* projectile, NiAVObject* fireNode, float& heading,
                           float& pitch, NiPoint3* aimPoint, float headingLimit, float pitchLimit);
};

// src: modding community
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

private:
    unsigned int refCount;
};

// src: modding community
struct AttackData
{
    enum AttackFlag
    {
        kRotatingAttack = 1 << 4
    };

    float damageMult;
    float attackChance;
    SpellItem* attackSpell;
    unsigned int flags;

    bool IsRotatingAttack() const { return ((flags >> 4) & 1) != 0; }
    float attackAngle;
    float strikeAngle;
    float stagger;
    BGSKeyword* attackType;
    float knockDown;
    float recoveryTime;
    float staminaMult;
};

// src: PC_PDB_2019 0x1410b0570
class BGSAttackData : public NiRefObject
{
public:
    BSFixedString Event;
    AttackData Data;
};

// src: PC_PDB_2019 0x141c93980
class BSUtilities
{
public:
    static NiAVObject* GetObjectByName(NiAVObject* root, const BSFixedString& name,
                                       bool recurse, bool compareInterned);
};

extern PlayerCharacter* DAT_145aa4388;
extern const BSFixedString DAT_1458d4f88;
extern const float DAT_142c9bdc0;
extern const float DAT_145ad87c4;
extern const float DAT_1437cd11c;
extern const float DAT_143727320;
extern const float DAT_143727338;

// src: reasoned name for the target-actor holder used by the strike-angle check
class TargetActor
{
public:
    TargetActor() : m_pActor(nullptr) {}
    TargetActor(Actor* pActor) : m_pActor(pActor) {}
    operator Actor*() const { return m_pActor; }
    Actor* operator->() const { return m_pActor; }
private:
    Actor* m_pActor;
};

class CombatUtilities
{
public:
    static bool IsTargetWithinStrikeAngle(Actor* apAttacker, TESObjectREFR* apTarget,
                                          const NiPoint3& arAttackerLocation,
                                          const NiPoint3& arAttackerRotation,
                                          const NiPoint3& arTargetLocation,
                                          BGSAttackData* apAttackData, float afAngleMult,
                                          float* afDelta, bool abStriking);
};

// src: PC_PDB_2019 0x1410b0570
bool CombatUtilities::IsTargetWithinStrikeAngle(Actor* apAttacker, TESObjectREFR* apTarget,
                                              const NiPoint3& arAttackerLocation,
                                              const NiPoint3& arAttackerRotation,
                                              const NiPoint3& arTargetLocation,
                                              BGSAttackData* apAttackData, float afAngleMult,
                                              float* afDelta, bool abStriking)
{
    NiPoint3 attackerLookingLocation;
    NiPoint3 movedir;
    float fdeltaHeading = 0.0f;
    bool withinStrikeAngle = false;
    TargetActor targetActor;

    if (apAttacker == DAT_145aa4388 && !apAttacker->IsOnMount())
    {
        float heading = 0.0f;
        float pitch = 0.0f;
        NiAVObject* fireNode = BSUtilities::GetObjectByName(DAT_145aa4388->Get3D(false),
                                                            DAT_1458d4f88, true, true);
        DAT_145aa4388->ApplyAutoAimActor(nullptr, fireNode, heading, pitch, nullptr,
                                         DAT_142c9bdc0, DAT_142c9bdc0);
        NiPointer<Actor> spautoAimActor;
        DAT_145aa4388->GetAutoAimActor(spautoAimActor);
        if (spautoAimActor)
            fdeltaHeading = heading;
    }

    if (apAttackData && (!abStriking || !apAttackData->Data.IsRotatingAttack()))
        fdeltaHeading += DAT_145ad87c4 * apAttackData->Data.attackAngle;

    apAttacker->GetStanceLookingLocation(apAttacker->GetFullStance(), arAttackerLocation,
                                         arAttackerRotation, attackerLookingLocation);
    fdeltaHeading += arAttackerRotation.z;
    movedir = arTargetLocation - attackerLookingLocation;
    float fdeltaLooking = movedir.x == 0.0f && movedir.y == 0.0f
                              ? fdeltaHeading
                              : movedir.GetUnclampedZAngleFromVector();
    fdeltaHeading = fabsf(fdeltaHeading - fdeltaLooking) * DAT_1437cd11c;
    if (fdeltaHeading > 180.0f)
        fdeltaHeading = fabsf(fdeltaHeading - 360.0f);

    float strikeAngle = DAT_143727320;
    if (apAttackData)
        strikeAngle = apAttackData->Data.strikeAngle;
    strikeAngle *= afAngleMult;

    if (apTarget && apTarget->IsActor())
        targetActor = static_cast<Actor*>(apTarget);
    if (!(fdeltaHeading > strikeAngle))
        withinStrikeAngle = true;
    else if (targetActor && targetActor->IsDead(false))
    {
        if (DAT_143727338 * strikeAngle >= fdeltaHeading)
            withinStrikeAngle = true;
    }

    if (afDelta)
        *afDelta = fdeltaHeading;
    return withinStrikeAngle;
}
}   // namespace f4m_1410b0570
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
