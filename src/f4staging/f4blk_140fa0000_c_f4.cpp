// src/f4staging/f4blk_140fa0000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSExtraData.h"
#include "MemoryManager.h"
#include <intrin.h>

// @f4 0x140faca20
namespace f4m_140faca20 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;

class BGSLoadGameBuffer;

void FUN_140d06e20(BGSLoadGameBuffer* buffer, void* dest, uint32_t size, uint32_t elementSize);
void FUN_140d06ee0(BGSLoadGameBuffer* buffer, void* dest, uint32_t size);
void FUN_140009f10(BGSLoadGameBuffer* buffer, uint32_t* formID);

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* singleton, int* state);

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

struct Shared_140699d50
{
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    long refCount;
};

Shared_140699d50* FUN_140699d50(uint32_t id);
void FUN_140699cc0(Shared_140699d50* object);

struct SharedPtr_140699d50
{
    Shared_140699d50* ptr;

    SharedPtr_140699d50& operator=(Shared_140699d50* object)
    {
        Shared_140699d50* old = ptr;
        if (object != old) {
            if (object) {
                _InterlockedIncrement(&object->refCount);
            }
            ptr = object;
            if (old) {
                FUN_140699cc0(old);
            }
        }
        return *this;
    }
};

class TESObjectREFR;

class MagicCaster
{
public:
    virtual ~MagicCaster();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void LoadGame(BGSLoadGameBuffer* buffer);

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
};

class ExtraMagicCaster : public BSExtraData, public MagicCaster
{
public:
    ExtraMagicCaster();
    virtual ~ExtraMagicCaster();
};

struct ObjectRefHandle
{
    ObjectRefHandle() : handle(0) {}
    uint32_t handle;
};

class NonActorMagicCaster : public ExtraMagicCaster
{
public:
    NonActorMagicCaster(TESObjectREFR* ref) : refr(ref) {}

    void* operator new(size_t size) { return GetMemoryManager().Allocate(size, 0, false); }
    void operator delete(void* object) { GetMemoryManager().Deallocate(object, false); }
    virtual ~NonActorMagicCaster();

    TESObjectREFR* refr;  // 60
    ObjectRefHandle blameActor;  // 68
};

struct Data_1402f8100
{
    uint64_t unk00;
    uint64_t unk08;

    void FUN_1402f8100(BGSLoadGameBuffer* buffer);
};

struct ContextScope_140faca20
{
    ContextScope_140faca20(uint32_t value) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = value; }
    ~ContextScope_140faca20() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};

struct Vector_140faca20
{
    float x;
    float y;
    float z;
    float w;
};

struct Ref_140faca20
{
    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t unk0F8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2A0;
    uint64_t unk2A8;
    uint64_t unk2B0;
    uint64_t unk2B8;
    uint64_t unk2C0;
    uint64_t unk2C8;
    uint64_t unk2D0;
    uint64_t unk2D8;
    uint64_t unk2E0;
    uint64_t unk2E8;
    uint64_t unk2F0;
    uint64_t unk2F8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    uint64_t unk328;
    uint64_t unk330;
    uint64_t unk338;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t unk350;
    uint64_t unk358;
    uint64_t unk360;
    uint64_t unk368;
    uint64_t unk370;
    uint64_t unk378;
    uint64_t unk380;
    uint64_t unk388;
    uint64_t unk390;
    uint64_t unk398;
    uint64_t unk3A0;
    uint64_t unk3A8;
    uint64_t unk3B0;
    uint64_t unk3B8;
    uint64_t unk3C0;
    uint64_t unk3C8;
    uint64_t unk3D0;
    uint64_t unk3D8;
    uint64_t unk3E0;
    uint64_t unk3E8;
    uint64_t unk3F0;
    uint64_t unk3F8;
    uint64_t unk400;
    uint64_t unk408;
    uint64_t unk410;
    uint64_t unk418;
    uint64_t unk420;
    uint64_t unk428;
    uint64_t unk430;
    uint64_t unk438;
    uint64_t unk440;
    uint64_t unk448;
    uint64_t unk450;
    uint64_t unk458;
    uint64_t unk460;
    uint64_t unk468;
    uint64_t unk470;
    uint64_t unk478;
    uint64_t unk480;
    uint64_t unk488;
    uint64_t unk490;
    uint64_t unk498;
    uint64_t unk4A0;
    uint64_t unk4A8;
    uint64_t unk4B0;
    uint64_t unk4B8;
    uint64_t unk4C0;
    uint64_t unk4C8;
    uint64_t unk4D0;
    uint64_t unk4D8;
    uint64_t unk4E0;
    uint64_t unk4E8;
    uint64_t unk4F0;
    uint64_t unk4F8;
    uint64_t unk500;
    uint64_t unk508;
    uint64_t unk510;
    uint64_t unk518;
    uint64_t unk520;
    uint32_t unk528;
    uint32_t unk52C;
    uint32_t unk530;
    uint32_t unk534;
    uint32_t unk538;
    uint32_t unk53C;
    uint32_t unk540;
    uint32_t unk544;
    uint64_t unk548;
    uint64_t unk550;
    uint64_t unk558;
    uint64_t unk560;
    uint64_t unk568;
    uint64_t unk570;
    uint64_t unk578;
    uint64_t unk580;
    uint64_t unk588;
    uint32_t unk590;
    uint32_t unk594;
    uint32_t unk598;
    uint32_t unk59C;
    SharedPtr_140699d50 unk5A0;
    NonActorMagicCaster* magicCaster;
    Data_1402f8100 unk5B0;
    int32_t unk5C0;
    uint32_t unk5C4;
    uint64_t unk5C8;
    Vector_140faca20 unk5D0;
    Vector_140faca20 unk5E0;
    uint32_t unk5F0;
    uint32_t unk5F4;
    uint32_t flags;
};

void FUN_1403ef5b0(Ref_140faca20* self, BGSLoadGameBuffer* buffer);

void FUN_140faca20(Ref_140faca20* self, BGSLoadGameBuffer* buffer)
{
    ContextScope_140faca20 context(0x5d);
    FUN_1403ef5b0(self, buffer);
    FUN_140d06e20(buffer, &self->unk528, 4, 4);
    FUN_140d06e20(buffer, &self->unk52C, 4, 4);
    FUN_140d06e20(buffer, &self->unk538, 4, 4);
    FUN_140d06e20(buffer, &self->unk53C, 4, 4);
    FUN_140d06e20(buffer, &self->unk540, 4, 4);
    FUN_140d06e20(buffer, &self->flags, 4, 4);
    self->flags &= ~0x40u;
    FUN_140d06e20(buffer, &self->unk5C0, 4, 4);
    FUN_140d06e20(buffer, &self->unk534, 4, 4);
    FUN_140d06e20(buffer, &self->unk544, 4, 4);
    FUN_140d06ee0(buffer, &self->unk5D0, 0x10);
    FUN_140d06ee0(buffer, &self->unk5E0, 0x10);
    FUN_140d06e20(buffer, &self->unk5F0, 4, 4);
    FUN_140009f10(buffer, &self->unk590);
    FUN_140009f10(buffer, &self->unk594);
    FUN_140009f10(buffer, &self->unk598);
    self->unk5B0.FUN_1402f8100(buffer);
    FUN_140d06e20(buffer, &self->unk5F4, 4, 4);

    uint32_t id = 0xFFFFFFFF;
    FUN_140d06e20(buffer, &id, 4, 4);
    self->unk5A0 = FUN_140699d50(id);

    bool hasCaster = true;
    FUN_140d06e20(buffer, &hasCaster, 1, 1);
    if (hasCaster) {
        if (!self->magicCaster) {
            self->magicCaster = new NonActorMagicCaster((TESObjectREFR*)self);
        }
        self->magicCaster->LoadGame(buffer);
    }

    if (self->unk5C0 > 0) {
        self->flags |= 0xE;
    }
}
}   // namespace f4m_140faca20

// @f4 0x140facf90
namespace f4m_140facf90 {
class ActorValueInfo {
public:
    uint8_t pad000[0x170];
    int32_t eType;   // +0x170
};

class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo& info) const;
};

class ActorBase {
public:
    virtual ~ActorBase();
    uint8_t pad008[0x50];
};

class Actor : public ActorBase, public ActorValueOwner {
};

class CombatFormulas {
public:
    static float GetDamageSkillMultiplier(const ActorValueOwner* owner, float skill);
};

// Instance data of a form; reference counted.
class TBO_InstanceData {
public:
    virtual ~TBO_InstanceData();
    volatile long uiRefCount;   // +0x08
};

class WeaponInstanceData : public TBO_InstanceData {
public:
    uint8_t pad010[0x110];
    ActorValueInfo* pSkill;   // +0x120
};

class TESForm;

class TESObjectWEAP {
public:
    uint8_t pad000[0x198];
    WeaponInstanceData WeaponData;   // +0x198
};

class BGSObjectInstance {
public:
    BGSObjectInstance(const BGSObjectInstance& other);
    ~BGSObjectInstance()
    {
        TBO_InstanceData* pOld = pInstanceData;
        if (pOld && _InterlockedDecrement(&pOld->uiRefCount) == 0)
            delete pOld;
    }
    TESForm* pObject;                  // +0x00
    TBO_InstanceData* pInstanceData;   // +0x08
};

template <class T>
class BGSObjectInstanceT : public BGSObjectInstance {
public:
    BGSObjectInstanceT(const BGSObjectInstance& other) : BGSObjectInstance(other) {}
    const ActorValueInfo* GetSkill() const
    {
        return pInstanceData ? ((const WeaponInstanceData*)pInstanceData)->pSkill : ((T*)pObject)->WeaponData.pSkill;
    }
};

class BGSExplosion {
public:
    uint8_t pad000[0x120];
    float fDamage;   // +0x120
};

class Explosion {
public:
    float GetDamage();
    Actor* GetOwnerActor() const;

    uint8_t pad000[0xE0];
    BGSExplosion* pExplosion;         // +0x0E0
    uint8_t pad0E8[0x45C];
    float fDamageMult;                // +0x544
    uint8_t pad548[0x68];
    BGSObjectInstance WeaponSource;   // +0x5B0
    uint8_t pad5C0[0x30];
    float fDamage;                    // +0x5F0
};

float Explosion::GetDamage()
{
    if (fDamage >= 0.0f)
        return fDamage;
    {
        float damage = 0.0f;
        if (pExplosion)
            damage = pExplosion->fDamage;
        fDamage = damage * fDamageMult;
        TESForm* pWeapon;
        {
            BGSObjectInstance source(WeaponSource);
            pWeapon = source.pObject;
        }
        if (pWeapon) {
            Actor* pOwner = GetOwnerActor();
            if (pOwner) {
                BGSObjectInstanceT<TESObjectWEAP> weapon(WeaponSource);
                const ActorValueInfo* pSkill = weapon.GetSkill();
                if (pSkill && pSkill->eType == 2) {
                    fDamage *= CombatFormulas::GetDamageSkillMultiplier(pOwner, pOwner->GetActorValue(*pSkill));
                }
            }
        }
    }
    return fDamage;
}
}   // namespace f4m_140facf90
