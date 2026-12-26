// src/f4staging/f4blk_140400000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "BSFixedString.h"
#include "NiPoint3.h"
#include <intrin.h>
#include <xmmintrin.h>

// @f4 0x1404081d0
namespace f4m_1404081d0 {
// Finds the object currently tied to a reference (the thread's current one when it is the same
// reference), asks it for its target and, when that target is flagged, runs an update on it.

extern __declspec(thread) void* DAT_146a8c720;
extern __declspec(thread) void* DAT_146a8c718;

class Handle;

class Owner {
public:
    virtual void V00();
    virtual void V01();
    virtual void V02();
    virtual void V03();
    virtual Handle* GetTarget();  // +0x20
};

struct Slot {
    uint64_t unk00;
    Owner* owner;  // +0x08
};

struct Reference {
    uint8_t unk00[0xf0];
    Slot* slot;  // +0xf0
};

struct Info {
    uint8_t unk00[0x18];
    uint32_t flags;  // +0x18
};

Info* FUN_141cadef0(Owner* owner);
void FUN_140424120(Handle* target, uint8_t** result);

void FUN_1404081d0(Reference* ref)
{
    Owner* owner;
    if ((void*)ref == DAT_146a8c720) {
        owner = (Owner*)DAT_146a8c718;
    } else {
        owner = 0;
        if (ref->slot)
            owner = ref->slot->owner;
    }
    if (owner) {
        Handle* target = owner->GetTarget();
        if (target) {
            Info* info = FUN_141cadef0(owner);
            uint32_t bit = info ? (info->flags & 2) : 0;
            if (bit) {
                uint8_t flag = 0;
                uint8_t* flagPtr = &flag;
                FUN_140424120(target, &flagPtr);
            }
        }
    }
}
}   // namespace f4m_1404081d0

// @f4 0x140408270
namespace f4m_140408270 {
extern "C" void FUN_1405b93f0(void* a, void* b);

struct Cls_140408270 {
    void** vtable;
    uint8_t unk08[0xd8];
    void* unk_e0;
};

struct Cls_140408270_e0 {
    uint8_t unk00[0x1a];
    uint8_t unk1a;
};

extern "C" bool FUN_140408270(Cls_140408270* self)
{
    void** vtbl = self->vtable;
    void* rdi = self->unk_e0;
    void* rax = reinterpret_cast<void*(*)(void*)>(vtbl[0x510 / 8])(self);
    Cls_140408270_e0* rcx = static_cast<Cls_140408270_e0*>(self->unk_e0);
    if (rcx->unk1a == 0x2d) {
        if (*reinterpret_cast<void**>(rax) != nullptr) {
            FUN_1405b93f0(rdi, self);
            void** vtbl2 = self->vtable;
            reinterpret_cast<void(*)(void*)>(vtbl2[0x500 / 8])(self);
        }
        return true;
    }
    void** vtbl3 = *reinterpret_cast<void***>(rcx);
    return reinterpret_cast<bool(*)(void*)>(vtbl3[0x290 / 8])(rcx);
}
}   // namespace f4m_140408270

// @f4 0x1404082e0
namespace f4m_1404082e0 {
class DispatchInterface1404082e0_c {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual void ReservedSlot13() = 0;
    virtual void ReservedSlot14() = 0;
    virtual void ReservedSlot15() = 0;
    virtual void ReservedSlot16() = 0;
    virtual void ReservedSlot17() = 0;
    virtual void ReservedSlot18() = 0;
    virtual void ReservedSlot19() = 0;
    virtual void ReservedSlot20() = 0;
    virtual void ReservedSlot21() = 0;
    virtual void ReservedSlot22() = 0;
    virtual void ReservedSlot23() = 0;
    virtual void ReservedSlot24() = 0;
    virtual void ReservedSlot25() = 0;
    virtual void ReservedSlot26() = 0;
    virtual void ReservedSlot27() = 0;
    virtual void ReservedSlot28() = 0;
    virtual void ReservedSlot29() = 0;
    virtual void ReservedSlot30() = 0;
    virtual void ReservedSlot31() = 0;
    virtual void ReservedSlot32() = 0;
    virtual void ReservedSlot33() = 0;
    virtual void ReservedSlot34() = 0;
    virtual void ReservedSlot35() = 0;
    virtual void ReservedSlot36() = 0;
    virtual uint64_t Invoke() = 0;
};

uint8_t FUN_1404082e0(uint64_t arg1)
{
    uint8_t result;
    const uint64_t callResult121 = reinterpret_cast<DispatchInterface1404082e0_c*>(arg1)->Invoke();
    if (!(static_cast<uint8_t>(callResult121) == 0)) {
        result = 1;
    } else {
        const uint64_t value301 = *reinterpret_cast<const uint64_t*>(arg1 + 0xe0);
        const uint8_t value371 = *reinterpret_cast<const uint8_t*>(value301 + 0x1a);
        if (!(value371 != 0x20)) {
            const uint8_t value431 = *reinterpret_cast<const uint8_t*>(value301 + 0x130);
            result = ((static_cast<uint8_t>(static_cast<uint32_t>(value431)) >> 1) & 1);
        } else {
            result = 0;
        }
    }
    return result;
}
}   // namespace f4m_1404082e0

// @f4 0x140408330
namespace f4m_140408330 {
class Object;
struct Result0;

class Object
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30();
	virtual void V31();
	virtual void V32();
	virtual void V33();
	virtual void V34();
	virtual void V35();
	virtual void V36();
	virtual void V37();
	virtual void V38();
	virtual void V39();
	virtual void V40();
	virtual void V41();
	virtual void V42();
	virtual void V43();
	virtual void V44();
	virtual void V45();
	virtual void V46();
	virtual void V47();
	virtual void V48();
	virtual void V49();
	virtual void V50();
	virtual void V51();
	virtual void V52();
	virtual void V53();
	virtual void V54();
	virtual void V55();
	virtual void V56();
	virtual void V57();
	virtual void V58();
	virtual void V59();
	virtual void V60();
	virtual void V61();
	virtual void V62();
	virtual void V63();
	virtual void V64();
	virtual void V65();
	virtual void V66();
	virtual void V67();
	virtual void V68();
	virtual void V69();
	virtual void V70();
	virtual void V71();
	virtual void V72();
	virtual void V73();
	virtual void V74();
	virtual void V75();
	virtual void V76();
	virtual void V77();
	virtual void V78();
	virtual void V79();
	virtual void V80();
	virtual void V81();
	virtual void V82();
	virtual void V83();
	virtual void V84();
	virtual void V85();
	virtual void V86();
	virtual void V87();
	virtual void V88();
	virtual void V89();
	virtual void V90();
	virtual void V91();
	virtual void V92();
	virtual void V93();
	virtual void V94();
	virtual void V95();
	virtual void V96();
	virtual void V97();
	virtual void V98();
	virtual void V99();
	virtual void V100();
	virtual void V101();
	virtual void V102();
	virtual void V103();
	virtual void V104();
	virtual void V105();
	virtual void V106();
	virtual void V107();
	virtual void V108();
	virtual void V109();
	virtual void V110();
	virtual void V111();
	virtual void V112();
	virtual void V113();
	virtual void V114();
	virtual void V115();
	virtual void V116();
	virtual void V117();
	virtual void V118();
	virtual void V119();
	virtual void V120();
	virtual void V121();
	virtual void V122();
	virtual void V123();
	virtual void V124();
	virtual void V125();
	virtual void V126();
	virtual void V127();
	virtual void V128();
	virtual void V129();
	virtual void V130();
	virtual void V131();
	virtual void V132();
	virtual void V133();
	virtual void V134();
	virtual void V135();
	virtual void V136();
	virtual void V137();
	virtual void V138();
	virtual void V139();
	virtual void V140();
	virtual void V141();
	virtual void V142();
	virtual void V143();
	virtual Result0* V144();
};

struct Member8_Result0
{
	char data[0x8];
};

struct Result0
{
	char pad00[0x8];
	Member8_Result0 k8;
};

void FUN_141b42170(void*);

void FUN_140408330(Object* apThis)
{
	Result0* r0 = apThis->V144();
	Result0* v0 = r0;
	if (v0)
	{
	FUN_141b42170(&v0->k8);
	return;
	}
}
}   // namespace f4m_140408330

// @f4 0x140408360
namespace f4m_140408360 {
struct B {
    virtual void b0();
    virtual void b1();
    virtual void b2();
    virtual void b3();
    virtual void b4();
    virtual void b5();
    virtual void b6();
    virtual void* target();
};

struct A {
    virtual void d0();
    virtual void d1();
    virtual void d2();
    virtual void d3();
    virtual void d4();
    virtual void d5();
    virtual void d6();
    virtual void d7();
    virtual void d8();
    virtual void d9();
    virtual void d10();
    virtual void d11();
    virtual void d12();
    virtual void d13();
    virtual void d14();
    virtual void d15();
    virtual void d16();
    virtual void d17();
    virtual void d18();
    virtual void d19();
    virtual void d20();
    virtual void d21();
    virtual void d22();
    virtual void d23();
    virtual void d24();
    virtual void d25();
    virtual void d26();
    virtual void d27();
    virtual void d28();
    virtual void d29();
    virtual void d30();
    virtual void d31();
    virtual void d32();
    virtual void d33();
    virtual void d34();
    virtual void d35();
    virtual void d36();
    virtual void d37();
    virtual void d38();
    virtual void d39();
    virtual void d40();
    virtual void d41();
    virtual void d42();
    virtual void d43();
    virtual void d44();
    virtual void d45();
    virtual void d46();
    virtual void d47();
    virtual void d48();
    virtual void d49();
    virtual void d50();
    virtual void d51();
    virtual void d52();
    virtual void d53();
    virtual void d54();
    virtual void d55();
    virtual void d56();
    virtual void d57();
    virtual void d58();
    virtual void d59();
    virtual void d60();
    virtual void d61();
    virtual void d62();
    virtual void d63();
    virtual void d64();
    virtual void d65();
    virtual void d66();
    virtual void d67();
    virtual void d68();
    virtual void d69();
    virtual void d70();
    virtual void d71();
    virtual void d72();
    virtual void d73();
    virtual void d74();
    virtual void d75();
    virtual void d76();
    virtual void d77();
    virtual void d78();
    virtual void d79();
    virtual void d80();
    virtual void d81();
    virtual void d82();
    virtual void d83();
    virtual void d84();
    virtual void d85();
    virtual void d86();
    virtual void d87();
    virtual void d88();
    virtual void d89();
    virtual void d90();
    virtual void d91();
    virtual void d92();
    virtual void d93();
    virtual void d94();
    virtual void d95();
    virtual void d96();
    virtual void d97();
    virtual void d98();
    virtual void d99();
    virtual void d100();
    virtual void d101();
    virtual void d102();
    virtual void d103();
    virtual void d104();
    virtual void d105();
    virtual void d106();
    virtual void d107();
    virtual void d108();
    virtual void d109();
    virtual void d110();
    virtual void d111();
    virtual void d112();
    virtual void d113();
    virtual void d114();
    virtual void d115();
    virtual void d116();
    virtual void d117();
    virtual void d118();
    virtual void d119();
    virtual void d120();
    virtual void d121();
    virtual void d122();
    virtual void d123();
    virtual void d124();
    virtual void d125();
    virtual void d126();
    virtual void d127();
    virtual void d128();
    virtual void d129();
    virtual void d130();
    virtual void d131();
    virtual void d132();
    virtual void d133();
    virtual void d134();
    virtual void d135();
    virtual void d136();
    virtual void d137();
    virtual void d138();
    virtual void d139();
    virtual void d140();
    virtual void d141();
    virtual void d142();
    virtual void d143();
    virtual B* getB();
};

void* FUN_140408360(A* self) {
    void* r = 0;
    B* p = self->getB();
    if (p) r = p->target();
    return r;
}
}   // namespace f4m_140408360

// @f4 0x140408390
namespace f4m_140408390 {
extern "C" float FUN_140325170(void* rcx);

extern "C" {
    extern float DAT_142c48d60;
}

struct Obj_140408390 {
    uint8_t unk00[0xe0];
    void* unk_e0;
};

extern "C" float FUN_140408390(Obj_140408390* self)
{
    void* ptr = self->unk_e0;
    if (ptr != nullptr)
    {
        return FUN_140325170(ptr);
    }
    return DAT_142c48d60;
}
}   // namespace f4m_140408390

// @f4 0x1404083b0
namespace f4m_1404083b0 {
extern "C" float FUN_1403251c0(void* rcx);

extern "C" {
    extern float DAT_142c48d60;
}

struct Obj_1404083b0 {
    uint8_t unk00[0xe0];
    void* unkE0;
};

extern "C" float FUN_1404083b0(Obj_1404083b0* self)
{
    void* ptr = self->unkE0;
    if (ptr != nullptr)
    {
        return FUN_1403251c0(ptr);
    }
    return DAT_142c48d60;
}
}   // namespace f4m_1404083b0

// @f4 0x1404083d0
namespace f4m_1404083d0 {
class Bound_1404083d0
{
public:
    NiPoint3 FUN_140325130() const;     // maximum corner
    NiPoint3 FUN_1403250f0() const;     // minimum corner
};

extern float DAT_142c48d60;             // 1.0

class Reference_1404083d0
{
public:
    float FUN_1404083d0() const;

    char pad000[0xE0];
    Bound_1404083d0* bound;             // 0xE0
};

// Height of the bound (max z - min z), 1.0 without one.
float Reference_1404083d0::FUN_1404083d0() const
{
    Bound_1404083d0* box = bound;
    if (box)
        return box->FUN_140325130().z - box->FUN_1403250f0().z;
    return DAT_142c48d60;
}
}   // namespace f4m_1404083d0

// @f4 0x140408430
namespace f4m_140408430 {
class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
};

class TESFileArray;

class TESForm : public BaseFormComponent {
public:
    enum FormType { kNPC = 0x2d };
    FormType GetFormType() const { return static_cast<FormType>(cFormType); }

private:
    const TESFileArray* sourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
};

class TESBoundObject : public TESForm {};

namespace BSResource {
struct ID;
}

class TESModel : public BaseFormComponent {
public:
    bool HasModel() const { return model.QLength() != 0; }

private:
    BSFixedString model;
    BSResource::ID* textures;
    BSResource::ID* materials;
    uint32_t* addons;
    uint8_t textureCount, alternateTextureCount, addonCount, materialCount;
    uint8_t flags;
};

class BGSMaterialSwap;
class BGSModelMaterialSwap : public TESModel {
    BGSMaterialSwap* materialSwap;
    float colorRemappingIndex;
};

enum SEX { kMale, kFemale };

class TESNPC : public TESBoundObject {
public:
    SEX GetSex();
};

class TESRace : public TESForm {
public:
    char raceComponents[0xa0];
    TESModel pSkeletonModel[2];
};

class ExtraDataList {
public:
    TESModel* GetModelSwap() const;
};

class TESBipedModelForm {
public:
    BGSModelMaterialSwap* GetWorldTESModel(SEX sex);
};

struct ArmorFormView14014d840;
void* GetArmorComponentFromForm(ArmorFormView14014d840* form);

class TESObjectREFR : public TESForm {
public:
    virtual TESModel* GetTESModel() const;
    TESForm* GetOwner() const;

private:
    TESRace* GetRace() const
    {
        struct RaceVTable {
            const void* precedingMethods[145];
            TESRace* (*getRace)(const TESObjectREFR*);
        };
        return (*reinterpret_cast<const RaceVTable* const*>(this))->getRace(this);
    }

    char referenceFields[0xc0];
    TESBoundObject* objectReference;
    char beforeExtraList[0x18];
    ExtraDataList* spExtraList;
};

// src: PC_PDB_2019 0x140408430
TESModel* TESObjectREFR::GetTESModel() const
{
    TESModel* model = spExtraList->GetModelSwap();
    if (model)
        return model;

    TESBoundObject* base = objectReference;
    SEX sex = kMale;
    if (base) {
        if (base->GetFormType() != TESForm::kNPC) {
            model = dynamic_cast<TESModel*>(base);
        } else if (TESRace* race = GetRace()) {
            model = &race->pSkeletonModel[static_cast<TESNPC*>(base)->GetSex()];
            if (!model->HasModel())
                model = &race->pSkeletonModel[kMale];
        } else {
            model = nullptr;
        }
        if (model)
            return model;
    }
    TESBipedModelForm* armorModel = static_cast<TESBipedModelForm*>(
        GetArmorComponentFromForm(reinterpret_cast<ArmorFormView14014d840*>(objectReference)));
    if (armorModel) {
        TESForm* owner = GetOwner();
        if (owner && owner->GetFormType() == TESForm::kNPC)
            sex = static_cast<TESNPC*>(owner)->GetSex();
        return armorModel->GetWorldTESModel(sex);
    }
    return model;
}
}   // namespace f4m_140408430

// @f4 0x140408550
namespace f4m_140408550 {
uint64_t FUN_140408550(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0xe0);
    if (!(value1 == 0)) {
        const uint8_t value2 = *reinterpret_cast<const uint8_t*>(value1 + 0x1a);
        if (!(value2 != 0x2d)) {
            const uint64_t value3 = *reinterpret_cast<const uint64_t*>(value1 + 0x1b8);
            return value3;
        }
        return static_cast<uint64_t>(0);
    }
    return static_cast<uint64_t>(0);
}
}   // namespace f4m_140408550

// @f4 0x140408580
namespace f4m_140408580 {
struct TESObjectREFR;
struct ProcessLists;

class ProcessListsVT {
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();
    virtual void Unk007();
    virtual void Unk008();
    virtual void Unk009();
    virtual void Unk00a();
    virtual void Unk00b();
    virtual void Unk00c();
    virtual void Unk00d();
    virtual void Unk00e();
    virtual void Unk00f();
    virtual void Unk010();
    virtual void Unk011();
    virtual void Unk012();
    virtual void Unk013();
    virtual void Unk014();
    virtual void Unk015();
    virtual void Unk016();
    virtual void Unk017();
    virtual void Unk018();
    virtual void Unk019();
    virtual void Unk01a();
    virtual void Unk01b();
    virtual void Unk01c();
    virtual void Unk01d();
    virtual void Unk01e();
    virtual void Unk01f();
    virtual void Unk020();
    virtual void Unk021();
    virtual void Unk022();
    virtual void Unk023();
    virtual void Unk024();
    virtual void Unk025();
    virtual void Unk026();
    virtual void Unk027();
    virtual void Unk028();
    virtual void Unk029();
    virtual void Unk02a();
    virtual void Unk02b();
    virtual void Unk02c();
    virtual void Unk02d();
    virtual void Unk02e();
    virtual void Unk02f();
    virtual void Unk030();
    virtual void Unk031();
    virtual void Unk032();
    virtual void Unk033();
    virtual void Unk034();
    virtual void Unk035();
    virtual void Unk036();
    virtual void Unk037();
    virtual void Unk038();
    virtual void Unk039();
    virtual void Unk03a();
    virtual void Unk03b();
    virtual void Unk03c();
    virtual void Unk03d();
    virtual void Unk03e();
    virtual void Unk03f();
    virtual void Unk040();
    virtual void Unk041();
    virtual void Unk042();
    virtual void Unk043();
    virtual void Unk044();
    virtual void Unk045();
    virtual void Unk046();
    virtual void Unk047();
    virtual void Unk048();
    virtual void Unk049();
    virtual void Unk04a();
    virtual void Unk04b();
    virtual void Unk04c();
    virtual void Unk04d();
    virtual void Unk04e();
    virtual void Unk04f();
    virtual void Unk050();
    virtual void Unk051();
    virtual void Unk052();
    virtual void Unk053();
    virtual void Unk054();
    virtual void Unk055();
    virtual void Unk056();
    virtual void Unk057();
    virtual void Unk058();
    virtual void Unk059();
    virtual void Unk05a();
    virtual void Unk05b();
    virtual void Unk05c();
    virtual void Unk05d();
    virtual void Unk05e();
    virtual void Unk05f();
    virtual void Unk060();
    virtual void Unk061();
    virtual void Unk062();
    virtual void Unk063();
    virtual void Unk064();
    virtual void Unk065();
    virtual void Unk066();
    virtual void Unk067();
    virtual void Unk068();
    virtual void Unk069();
    virtual void Unk06a();
    virtual void Unk06b();
    virtual void Unk06c();
    virtual void Unk06d();
    virtual void Unk06e();
    virtual void Unk06f();
    virtual void Unk070();
    virtual void Unk071();
    virtual void Unk072();
    virtual void Unk073();
    virtual void Unk074();
    virtual void Unk075();
    virtual void Unk076();
    virtual void Unk077();
    virtual void Unk078();
    virtual void Unk079();
    virtual void Unk07a();
    virtual void Unk07b();
    virtual void Unk07c();
    virtual void Unk07d();
    virtual void Unk07e();
    virtual void Unk07f();
    virtual void Unk080();
    virtual void Unk081();
    virtual void Unk082();
    virtual void Unk083();
    virtual void Unk084();
    virtual void Unk085();
    virtual void Unk086();
    virtual void Unk087();
    virtual void Unk088();
    virtual void Unk089();
    virtual void Unk08a();
    virtual TESObjectREFR* GetPlayer(bool full);
};

extern ProcessListsVT* DAT_145aa4388;

struct TESForm {
    uint8_t unk00[0x1a];
    uint8_t formType;
};

struct OwnerData {
    uint8_t unk000[0xe0];
    TESForm* baseForm;
};

struct OwnerInfo {
    uint8_t unk000[0x110];
    OwnerData* owner;
};

class SceneNode {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual OwnerInfo* GetOwnerInfo();

    bool HasOwner() const { return (flags >> 14) & 1; }

    uint8_t unk008[0x20];
    SceneNode* parent;
    uint8_t unk030[0xd8];
    uint64_t flags;
};

// Finds the owner of the node's branch (the outermost one of type 0x2c).
OwnerData* FUN_140408580(SceneNode* node) {
    OwnerData* result = 0;
    TESObjectREFR* player = 0;
    if (DAT_145aa4388) {
        player = DAT_145aa4388->GetPlayer(true);
    }
    for (; node && !result; node = node->parent) {
        if (reinterpret_cast<TESObjectREFR*>(node) == player) {
            return reinterpret_cast<OwnerData*>(DAT_145aa4388);
        }
        if (node->HasOwner()) {
            OwnerInfo* info = node->GetOwnerInfo();
            if (info) {
                result = info->owner;
                if (result) {
                    if (result->baseForm && result->baseForm->formType == 0x2c) {
                        OwnerData* outer = FUN_140408580(node->parent);
                        if (outer) {
                            result = outer;
                        }
                    }
                    return result;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140408580

// @f4 0x140408660
namespace f4m_140408660 {
extern "C" void* FUN_140408580();
extern "C" bool FUN_1400f73a0(void* a, void* b, bool c);
extern "C" void* DAT_145aa4288;

struct Cls_140408660 {
    uint8_t unk00[0x20];
    uint8_t unk20[8];
    volatile long refCount;
    uint8_t unk2c[0x8c];
    void* unk_b8;
    uint8_t unk_c0[0x30];
    void* unk_f0;
};

struct RefCounted_140408660 {
    uint8_t unk00[8];
    volatile long refCount;
};

extern "C" bool FUN_140408660()
{
    bool result = false;
    void* ptr = FUN_140408580();
    if (ptr != nullptr) {
        Cls_140408660* obj = static_cast<Cls_140408660*>(ptr);
        _InterlockedIncrement(&obj->refCount);
        void** vtbl = *reinterpret_cast<void***>(obj);
        void* r = reinterpret_cast<void*(*)(void*)>(vtbl[0x8c])(obj);
        if (r != nullptr) {
            void* rdx = obj->unk_b8;
            if (rdx != nullptr) {
                if (FUN_1400f73a0(DAT_145aa4288, rdx, true)) {
                    result = true;
                } else {
                    void* rax = obj->unk_f0;
                    if (rax != nullptr) {
                        *reinterpret_cast<uint16_t*>(reinterpret_cast<uint8_t*>(rax) + 0x20) |= 0x4000;
                    }
                }
            } else {
                void* rax = obj->unk_f0;
                if (rax != nullptr) {
                    *reinterpret_cast<uint16_t*>(reinterpret_cast<uint8_t*>(rax) + 0x20) |= 0x4000;
                }
            }
        }
        RefCounted_140408660* rc = reinterpret_cast<RefCounted_140408660*>(reinterpret_cast<uint8_t*>(obj) + 0x20);
        long old = _InterlockedExchangeAdd(&rc->refCount, -1);
        long val = old - 1;
        if ((val & 0x3ff) == 0) {
            void** vtbl2 = *reinterpret_cast<void***>(rc);
            reinterpret_cast<void(*)(void*)>(vtbl2[1])(rc);
        }
    }
    return result;
}
}   // namespace f4m_140408660

// @f4 0x140408700
namespace f4m_140408700 {
struct NiMatrix3
{
    void FUN_141b926f0(float& z, float& x, float& y) const;
    void FUN_141b906a0(float& x, float& y, float& z) const;
};

// Reference with its rotation angles at +0xC0; actors (form type 0x41) use the ZXY order.
struct TESObjectREFR
{
    uint8_t unk00[0x1a];
    uint8_t formType;
    uint8_t unk1b[0xc0 - 0x1b];
    NiPoint3 angle;

    TESObjectREFR* AsActor() { return formType == 0x41 ? this : 0; }
    void FUN_140408700(const NiMatrix3& rotation);
};

void TESObjectREFR::FUN_140408700(const NiMatrix3& rotation)
{
    if (AsActor())
        rotation.FUN_141b926f0(angle.z, angle.x, angle.y);
    else
        rotation.FUN_141b906a0(angle.x, angle.y, angle.z);
}
}   // namespace f4m_140408700

// @f4 0x140408760
namespace f4m_140408760 {
class NiMatrix3;

struct RefrAngle {
    float x, y, z;
};

// The reference fields used here: the form type byte and the rotation angles.
struct RotatedReference {
    char formHeader[0x1a];
    uint8_t formType;
    char refrData[0xc0 - 0x1b];
    RefrAngle angle;
};

// Matrix to Euler angles, in the actor's rotation order and in the general one.
void FUN_141b90cb0(const NiMatrix3* rotation, RefrAngle* angle);
void FUN_141b90bc0(const NiMatrix3* rotation, RefrAngle* angle);

// src: reasoned name (actors, form type 0x41, convert the rotation in their own axis order)
void RotatedReference_SetAngleFromMatrix(RotatedReference* ref, const NiMatrix3* rotation)
{
    RotatedReference* actor = ref->formType == 0x41 ? ref : 0;
    if (actor) {
        FUN_141b90cb0(rotation, &ref->angle);
    } else {
        FUN_141b90bc0(rotation, &ref->angle);
    }
}
}   // namespace f4m_140408760

// @f4 0x140408790
namespace f4m_140408790 {
struct NiPoint4
{
    float x;
    float y;
    float z;
    float w;
};

// src: PC_PDB_2019 (NiMatrix3)
class NiMatrix3
{
public:
    void FromEulerAnglesXYZ(float fXAngle, float fYAngle, float fZAngle);
    void FromEulerAnglesZXY(float fZAngle, float fXAngle, float fYAngle);

    NiPoint4 m_pEntry[3];
};

struct OBJ_REFR
{
    NiPoint3 angle;
    NiPoint3 location;
    void* pObjectReference;
    uint64_t unk20;
    uint64_t unk28;
};

// src: PC_PDB_2019 (TESForm, reduced)
class TESForm
{
public:
    virtual ~TESForm();

    uint32_t unk08;
    uint32_t unk0C;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t unk18;
    uint8_t formType;
    uint8_t unk1B;
    uint32_t unk1C;

    bool IsDead() const { return (formFlags >> 9) & 1; }
};

class Actor;

// src: PC_PDB_2019 (TESObjectREFR, reduced)
class TESObjectREFR : public TESForm
{
public:
    NiMatrix3& GetOrientation(NiMatrix3& arRot) const;

    const Actor* AsActor() const
    {
        return (formType == 0x41) ? reinterpret_cast<const Actor*>(this) : 0;
    }

    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    OBJ_REFR data;
};

namespace ActorUtils
{
bool IsImmobile(const TESObjectREFR& arRef);
}

// src: PC_PDB_2019 0x140408790
NiMatrix3& TESObjectREFR::GetOrientation(NiMatrix3& arRot) const
{
    if (AsActor())
    {
        bool bUseFull = ActorUtils::IsImmobile(*this);
        if (!bUseFull)
        {
            const Actor* pActor = AsActor();
            if (pActor)
                bUseFull = IsDead();
        }
        if (bUseFull)
        {
            arRot.FromEulerAnglesZXY(data.angle.z, data.angle.x, data.angle.y);
        }
        else
        {
            arRot.FromEulerAnglesZXY(data.angle.z, 0.0f, 0.0f);
        }
    }
    else
    {
        arRot.FromEulerAnglesXYZ(data.angle.x, data.angle.y, data.angle.z);
    }
    return arRot;
}
}   // namespace f4m_140408790

// @f4 0x140408850
namespace f4m_140408850 {
uint64_t FUN_140408790();
float FUN_1403f8540(uint64_t);

float FUN_140408850(uint64_t arg1, uint64_t arg2)
{
    FUN_140408790();
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arg1 + 0xd0);
    *reinterpret_cast<uint32_t*>(arg2 + 0x30) = value2;
    const uint32_t value4 = *reinterpret_cast<const uint32_t*>(arg1 + 0xd4);
    *reinterpret_cast<uint32_t*>(arg2 + 0x34) = value4;
    const uint32_t value6 = *reinterpret_cast<const uint32_t*>(arg1 + 0xd8);
    *reinterpret_cast<uint32_t*>(arg2 + 0x38) = value6;
    const float callResult2 = FUN_1403f8540(arg1);
    *reinterpret_cast<float*>(arg2 + 0x3c) = callResult2;
    return callResult2;
}
}   // namespace f4m_140408850

// @f4 0x1404088a0
namespace f4m_1404088a0 {
extern "C" void FUN_140408790(void* self);
extern "C" float FUN_1403f8540(void* self);

struct Target_140408850 {
    uint8_t unk00[0x30];
    uint32_t unk30;
    uint32_t unk34;
    uint32_t unk38;
    float unk3c;
};

struct Source_140408850 {
    uint8_t unk00[0xd0];
    uint32_t unkD0;
    uint32_t unkD4;
    uint32_t unkD8;
};

extern "C" void FUN_1404088a0(Source_140408850* self, Target_140408850* out)
{
    FUN_140408790(self);
    out->unk30 = self->unkD0;
    out->unk34 = self->unkD4;
    out->unk38 = self->unkD8;
    out->unk3c = FUN_1403f8540(self);
}
}   // namespace f4m_1404088a0

// @f4 0x1404088f0
namespace f4m_1404088f0 {
class BSFixedString_1404089d0;
class NiExtraData_1404089d0;

class NiPoint3_1404089d0
{
public:
    NiPoint3_1404089d0() {}
    NiPoint3_1404089d0(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}
    NiPoint3_1404089d0(const NiPoint3_1404089d0& kPt) : x(kPt.x), y(kPt.y), z(kPt.z) {}

    NiPoint3_1404089d0 operator-(const NiPoint3_1404089d0& kPt) const
    {
        NiPoint3_1404089d0 kDiff(*this);
        kDiff.x -= kPt.x;
        kDiff.y -= kPt.y;
        kDiff.z -= kPt.z;
        return kDiff;
    }

    float x;
    float y;
    float z;
};

class NiObjectNET_1404089d0
{
public:
    virtual ~NiObjectNET_1404089d0();
    virtual void DeleteThis();

    NiExtraData_1404089d0* FUN_141b97a10(const BSFixedString_1404089d0& kKey) const;

    long m_uiRefCount;
};

class NiAVObject_1404089d0 : public NiObjectNET_1404089d0
{
};

class BSBound_1404089d0
{
public:
    char pad00[0x18];
    NiPoint3_1404089d0 kCenter;
    NiPoint3_1404089d0 kExtents;
};

template <class T>
class NiPointer_1404089d0
{
public:
    NiPointer_1404089d0(T* apObject) : m_pObject(apObject)
    {
        if (m_pObject)
            _InterlockedIncrement(&m_pObject->m_uiRefCount);
    }
    ~NiPointer_1404089d0()
    {
        if (m_pObject) {
            long lCount = _InterlockedDecrement(&m_pObject->m_uiRefCount);
            if (lCount == 0)
                m_pObject->DeleteThis();
        }
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

class TESBoundObject_1404089d0
{
public:
    NiPoint3_1404089d0 FUN_1403250f0() const;
};

class TESObjectREFR_1404089d0;

struct LOADED_REF_DATA_1404089d0
{
    char pad00[0x8];
    NiAVObject_1404089d0* data3D;
};

extern __declspec(thread) NiAVObject_1404089d0* DAT_146a8c718;
extern __declspec(thread) TESObjectREFR_1404089d0* DAT_146a8c720;

extern BSFixedString_1404089d0 DAT_14609a058;

class TESObjectREFR_1404089d0
{
public:
    virtual NiPoint3_1404089d0 FUN_1404088f0() const throw();

    NiAVObject_1404089d0* Get3D() const
    {
        NiAVObject_1404089d0* p3D = 0;
        if (this == DAT_146a8c720)
            p3D = DAT_146a8c718;
        else if (loadedData)
            p3D = loadedData->data3D;
        return p3D;
    }

    char pad008[0xd8];
    TESBoundObject_1404089d0* pObjectReference;
    char pad0E8[0x8];
    LOADED_REF_DATA_1404089d0* loadedData;
};

NiPoint3_1404089d0 TESObjectREFR_1404089d0::FUN_1404088f0() const throw()
{
    NiPointer_1404089d0<NiAVObject_1404089d0> sp3D(Get3D());
    if (sp3D) {
        BSBound_1404089d0* pBound = (BSBound_1404089d0*)sp3D->FUN_141b97a10(DAT_14609a058);
        if (pBound) {
            NiPoint3_1404089d0 kMin = pBound->kCenter - pBound->kExtents;
            return kMin;
        }
    }
    return pObjectReference->FUN_1403250f0();
}
}   // namespace f4m_1404088f0

// @f4 0x1404089d0
namespace f4m_1404089d0 {
// addr: 0x1404089d0
// src: PC_PDB_2019 0x1404089d0
// src: reasoned from the reference layout and bound extra data
// TESObjectREFR::GetBoundMax: the maximum corner of the reference's bounds, from the loaded 3D's bound extra data
// (center + extents) when there is one, else from the base object.

class BSFixedString_1404089d0;
class NiExtraData_1404089d0;

// src: PC_PDB_2019 (NiPoint3_1404089d0)
class NiPoint3_1404089d0
{
public:
    NiPoint3_1404089d0() {}
    NiPoint3_1404089d0(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}

    NiPoint3_1404089d0 operator+(const NiPoint3_1404089d0& kPt) const
    {
        NiPoint3_1404089d0 kSum(*this);
        kSum.x += kPt.x;
        kSum.y += kPt.y;
        kSum.z += kPt.z;
        return kSum;
    }
    NiPoint3_1404089d0(const NiPoint3_1404089d0& kPt) : x(kPt.x), y(kPt.y), z(kPt.z) {}

    float x;
    float y;
    float z;
};

// src: PC_PDB_2019 (NiRefObject + NiObjectNET_1404089d0, only what this function uses)
class NiObjectNET_1404089d0
{
public:
    virtual ~NiObjectNET_1404089d0();
    virtual void DeleteThis();

    // NiObjectNET::GetExtraData
    NiExtraData_1404089d0* FUN_141b97a10(const BSFixedString_1404089d0& kKey) const;

    long m_uiRefCount;  // 08
};

class NiAVObject_1404089d0 : public NiObjectNET_1404089d0
{
};

// src: PC_PDB_2019 (BSBound_1404089d0 extra data: a box as center + half extents)
class BSBound_1404089d0
{
public:
    char pad00[0x18];
    NiPoint3_1404089d0 kCenter;   // 18
    NiPoint3_1404089d0 kExtents;  // 24
};

// src: Gamebryo NiPointer_1404089d0
template <class T>
class NiPointer_1404089d0
{
public:
    NiPointer_1404089d0(T* apObject) : m_pObject(apObject)
    {
        if (m_pObject)
            _InterlockedIncrement(&m_pObject->m_uiRefCount);
    }
    ~NiPointer_1404089d0()
    {
        if (m_pObject) {
            long lCount = _InterlockedDecrement(&m_pObject->m_uiRefCount);
            if (lCount == 0)
                m_pObject->DeleteThis();
        }
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};


// src: PC_PDB_2019
class TESBoundObject_1404089d0
{
public:
    NiPoint3_1404089d0 FUN_140325130() const;  // TESBoundObject_1404089d0::GetBoundMax (not in the symbol map yet)
};

class TESObjectREFR_1404089d0;

// src: PC_PDB_2019 (TESObjectREFR_1404089d0::LoadedData, only what this function uses)
struct LOADED_REF_DATA_1404089d0
{
    char pad00[0x8];
    NiAVObject_1404089d0* data3D;  // 08
};

extern __declspec(thread) TESObjectREFR_1404089d0* DAT_146a8c720;  // this thread's player-in-first-person reference
extern __declspec(thread) NiAVObject_1404089d0* DAT_146a8c718;     // its first-person 3D
extern BSFixedString_1404089d0 DAT_14609a058;                      // "BBX" (the bound extra data's name)

// src: PC_PDB_2019 (TESObjectREFR_1404089d0, only what this function uses)
class TESObjectREFR_1404089d0
{
public:
    virtual NiPoint3_1404089d0 FUN_1404089d0() const throw();

    NiAVObject_1404089d0* Get3D() const
    {
        NiAVObject_1404089d0* p3D = 0;
        if (this == DAT_146a8c720)
            p3D = DAT_146a8c718;
        else if (loadedData)
            p3D = loadedData->data3D;
        return p3D;
    }

    char pad008[0xd8];
    TESBoundObject_1404089d0* pObjectReference;  // 0e0
    char pad0E8[0x8];
    LOADED_REF_DATA_1404089d0* loadedData;       // 0f0
};

NiPoint3_1404089d0 TESObjectREFR_1404089d0::FUN_1404089d0() const throw()
{
    NiPointer_1404089d0<NiAVObject_1404089d0> sp3D(Get3D());
    if (sp3D) {
        BSBound_1404089d0* pBound = (BSBound_1404089d0*)sp3D->FUN_141b97a10(DAT_14609a058);
        if (pBound) {
            NiPoint3_1404089d0 kMax = pBound->kCenter + pBound->kExtents;
            return kMax;
        }
    }
    return pObjectReference->FUN_140325130();
}
}   // namespace f4m_1404089d0

// @f4 0x140408ab0
namespace f4m_140408ab0 {
// Type descriptor passed to the cast/lookup FUN_141b97a10.
extern char DAT_14609a058;
// Default position (three consecutive floats), also used by FUN_14253cd90.
extern const float DAT_145c08da0;
extern const float DAT_145c08da4;
extern const float DAT_145c08da8;

struct Vec3_140408ab0
{
    float x, y, z;

    Vec3_140408ab0() {}
    Vec3_140408ab0(float px, float py, float pz) : x(px), y(py), z(pz) {}

    Vec3_140408ab0 operator+(const Vec3_140408ab0& other) const
    {
        Vec3_140408ab0 sum;
        sum.x = x + other.x;
        sum.y = y + other.y;
        sum.z = z + other.z;
        return sum;
    }
};

struct Bound_140408ab0
{
    char pad00[0x18];
    Vec3_140408ab0 origin;   // 0x18
    Vec3_140408ab0 offset;   // 0x24
};

Bound_140408ab0* FUN_141b97a10(void* object, void* type) throw();

// Returns origin + offset of the object's bound, or the default position when the object has none.
Vec3_140408ab0 FUN_140408ab0(void* object)
{
    Bound_140408ab0* bound = object ? FUN_141b97a10(object, &DAT_14609a058) : 0;
    if (bound)
    {
        Vec3_140408ab0 origin = bound->origin;
        return origin + bound->offset;
    }
    return Vec3_140408ab0(DAT_145c08da0, DAT_145c08da4, DAT_145c08da8);
}
}   // namespace f4m_140408ab0

// @f4 0x140408b40
namespace f4m_140408b40 {
struct NiPoint3 {
    float x, y, z;
    NiPoint3() {}
    NiPoint3& operator=(const NiPoint3& o) { y = o.y; z = o.z; x = o.x; return *this; }
    NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    NiPoint3 operator+(const NiPoint3& o) const { return NiPoint3(x + o.x, y + o.y, z + o.z); }
    NiPoint3 operator*(float s) const { return NiPoint3(x * s, y * s, z * s); }
};

class TESObjectREFR {
public:
    virtual void vfn0();
    virtual void vfn1();
    virtual void vfn2();
    virtual void vfn3();
    virtual void vfn4();
    virtual void vfn5();
    virtual void vfn6();
    virtual void vfn7();
    virtual void vfn8();
    virtual void vfn9();
    virtual void vfn10();
    virtual void vfn11();
    virtual void vfn12();
    virtual void vfn13();
    virtual void vfn14();
    virtual void vfn15();
    virtual void vfn16();
    virtual void vfn17();
    virtual void vfn18();
    virtual void vfn19();
    virtual void vfn20();
    virtual void vfn21();
    virtual void vfn22();
    virtual void vfn23();
    virtual void vfn24();
    virtual void vfn25();
    virtual void vfn26();
    virtual void vfn27();
    virtual void vfn28();
    virtual void vfn29();
    virtual void vfn30();
    virtual void vfn31();
    virtual void vfn32();
    virtual void vfn33();
    virtual void vfn34();
    virtual void vfn35();
    virtual void vfn36();
    virtual void vfn37();
    virtual void vfn38();
    virtual void vfn39();
    virtual void vfn40();
    virtual void vfn41();
    virtual void vfn42();
    virtual void vfn43();
    virtual void vfn44();
    virtual void vfn45();
    virtual void vfn46();
    virtual void vfn47();
    virtual void vfn48();
    virtual void vfn49();
    virtual void vfn50();
    virtual void vfn51();
    virtual void vfn52();
    virtual void vfn53();
    virtual void vfn54();
    virtual void vfn55();
    virtual void vfn56();
    virtual void vfn57();
    virtual void vfn58();
    virtual void vfn59();
    virtual void vfn60();
    virtual void vfn61();
    virtual void vfn62();
    virtual void vfn63();
    virtual void vfn64();
    virtual void vfn65();
    virtual void vfn66();
    virtual void vfn67();
    virtual void vfn68();
    virtual void vfn69();
    virtual void vfn70();
    virtual void vfn71();
    virtual void vfn72();
    virtual void vfn73();
    virtual void vfn74();
    virtual void vfn75();
    virtual void vfn76();
    virtual void vfn77();
    virtual void vfn78();
    virtual void vfn79();
    virtual void vfn80();
    virtual void vfn81();
    virtual void vfn82();
    virtual void vfn83();
    virtual void vfn84();
    virtual void vfn85();
    virtual void vfn86();
    virtual void vfn87();
    virtual void vfn88();
    virtual void vfn89();
    virtual void vfn90();
    virtual void vfn91();
    virtual void vfn92();
    virtual void vfn93();
    virtual void vfn94();
    virtual void vfn95();
    virtual void vfn96();
    virtual void vfn97();
    virtual void vfn98();
    virtual void vfn99();
    virtual void vfn100();
    virtual void vfn101();
    virtual void vfn102();
    virtual void vfn103();
    virtual void vfn104();
    virtual void vfn105();
    virtual void vfn106();
    virtual void vfn107();
    virtual void vfn108();
    virtual void vfn109();
    virtual void vfn110();
    virtual void vfn111();
    virtual void vfn112();
    virtual void vfn113();
    virtual void vfn114();
    virtual void vfn115();
    virtual void vfn116();
    virtual void vfn117();
    virtual void vfn118();
    virtual void vfn119();
    virtual void vfn120();
    virtual void vfn121();
    virtual void vfn122();
    virtual void vfn123();
    virtual void vfn124();
    virtual void vfn125();
    virtual void vfn126();
    virtual void vfn127();
    virtual void vfn128();
    virtual void vfn129();
    virtual void vfn130();
    virtual void vfn131();
    virtual void vfn132();
    virtual void vfn133();
    virtual void vfn134();
    virtual void vfn135();
    virtual void vfn136();
    virtual void vfn137();
    virtual void vfn138();
    virtual void vfn139();
    virtual void vfn140();
    virtual void vfn141();
    virtual void vfn142();
    virtual void vfn143();
    virtual void vfn144();
    virtual void vfn145();
    virtual void vfn146();
    virtual NiPoint3& GetBoundMax(NiPoint3& r) const;
    virtual NiPoint3& GetBoundMin(NiPoint3& r) const;
    NiPoint3& GetBoundCenter(NiPoint3& arBoundCenter) const;
};

// src: PC_PDB_2019 0x140408b40
NiPoint3& TESObjectREFR::GetBoundCenter(NiPoint3& arBoundCenter) const
{
    NiPoint3 pts[2];
    arBoundCenter = (GetBoundMin(pts[1]) + GetBoundMax(pts[0])) * 0.5f;
    return arBoundCenter;
}
}   // namespace f4m_140408b40

// @f4 0x140408bd0
namespace f4m_140408bd0 {
// src: PC_PDB_2019 0x140408bd0 (function name, parameter name, local name)
// src: PDB 1.10.155 (class, member, method and parameter names, layouts; NiPoint3A and NiMatrix3::operator* as brief
//      023's proven forms have them)


// Private stand-ins until include/ has the types.

// src: PDB 1.10.155 (members, constructors, assignment, operator+, operator*)
class NiPoint3
{
public:
    NiPoint3() {}
    NiPoint3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}
    NiPoint3(const NiPoint3& arOther) : x(arOther.x), y(arOther.y), z(arOther.z) {}

    NiPoint3& operator=(const NiPoint3& arOther)
    {
        x = arOther.x;
        y = arOther.y;
        z = arOther.z;
        return *this;
    }

    NiPoint3 operator+(const NiPoint3& pt) const { return NiPoint3(x + pt.x, y + pt.y, z + pt.z); }
    NiPoint3 operator*(float fScalar) const { return NiPoint3(x * fScalar, y * fScalar, z * fScalar); }

    float x;
    float y;
    float z;
};

// src: PDB 1.10.155 (base, constructors, the conversion to __m128, operator+); a point held in one SSE
// register, 16-byte aligned, as its size and the game's aligned copies show
class __declspec(align(16)) NiPoint3A : public NiPoint3
{
public:
    NiPoint3A(float fX, float fY, float fZ) : NiPoint3(fX, fY, fZ) {}
    NiPoint3A(const NiPoint3& arRhs) : NiPoint3(arRhs) {}
    NiPoint3A(const __m128& aRhs) { _mm_store_ps(&x, aRhs); }

    operator __m128() const { return _mm_load_ps(&x); }

    NiPoint3A operator+(const NiPoint3A& pt) const { return NiPoint3A(_mm_add_ps(pt, *this)); }
};

// src: PDB 1.10.155 (members)
class NiPoint4
{
public:
    float m_pt[4];
};

// src: PDB 1.10.155 (member, operator*); column i is entry i
class NiMatrix3
{
public:
    NiPoint3A operator*(const NiPoint3& pt) const
    {
        return NiPoint3A(m_pEntry[0].m_pt[0] * pt.x + m_pEntry[1].m_pt[0] * pt.y + m_pEntry[2].m_pt[0] * pt.z,
                         m_pEntry[0].m_pt[1] * pt.x + m_pEntry[1].m_pt[1] * pt.y + m_pEntry[2].m_pt[1] * pt.z,
                         m_pEntry[0].m_pt[2] * pt.x + m_pEntry[1].m_pt[2] * pt.y + m_pEntry[2].m_pt[2] * pt.z);
    }

    NiPoint4 m_pEntry[3];
};

// src: PDB 1.10.155 (members)
struct OBJ_REFR
{
    NiPoint3A Angle;     // 00
    NiPoint3A Location;  // 10
    uint8_t unknown020[0x10];
};

// src: PDB 1.10.155 (the destructor in slot 0, GetBoundMin / GetBoundMax in slots 147 / 148, GetOrientation,
// GetObjectCenter, member); the other slots by their offset
class TESObjectREFR
{
public:
    virtual ~TESObjectREFR();
    virtual void unknownVirtual008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual void unknown0a8();
    virtual void unknown0b0();
    virtual void unknown0b8();
    virtual void unknown0c0();
    virtual void unknown0c8();
    virtual void unknown0d0();
    virtual void unknown0d8();
    virtual void unknown0e0();
    virtual void unknown0e8();
    virtual void unknown0f0();
    virtual void unknown0f8();
    virtual void unknown100();
    virtual void unknown108();
    virtual void unknown110();
    virtual void unknown118();
    virtual void unknown120();
    virtual void unknown128();
    virtual void unknown130();
    virtual void unknown138();
    virtual void unknown140();
    virtual void unknown148();
    virtual void unknown150();
    virtual void unknown158();
    virtual void unknown160();
    virtual void unknown168();
    virtual void unknown170();
    virtual void unknown178();
    virtual void unknown180();
    virtual void unknown188();
    virtual void unknown190();
    virtual void unknown198();
    virtual void unknown1a0();
    virtual void unknown1a8();
    virtual void unknown1b0();
    virtual void unknown1b8();
    virtual void unknown1c0();
    virtual void unknown1c8();
    virtual void unknown1d0();
    virtual void unknown1d8();
    virtual void unknown1e0();
    virtual void unknown1e8();
    virtual void unknown1f0();
    virtual void unknown1f8();
    virtual void unknown200();
    virtual void unknown208();
    virtual void unknown210();
    virtual void unknown218();
    virtual void unknown220();
    virtual void unknown228();
    virtual void unknown230();
    virtual void unknown238();
    virtual void unknown240();
    virtual void unknown248();
    virtual void unknown250();
    virtual void unknown258();
    virtual void unknown260();
    virtual void unknown268();
    virtual void unknown270();
    virtual void unknown278();
    virtual void unknown280();
    virtual void unknown288();
    virtual void unknown290();
    virtual void unknown298();
    virtual void unknown2a0();
    virtual void unknown2a8();
    virtual void unknown2b0();
    virtual void unknown2b8();
    virtual void unknown2c0();
    virtual void unknown2c8();
    virtual void unknown2d0();
    virtual void unknown2d8();
    virtual void unknown2e0();
    virtual void unknown2e8();
    virtual void unknown2f0();
    virtual void unknown2f8();
    virtual void unknown300();
    virtual void unknown308();
    virtual void unknown310();
    virtual void unknown318();
    virtual void unknown320();
    virtual void unknown328();
    virtual void unknown330();
    virtual void unknown338();
    virtual void unknown340();
    virtual void unknown348();
    virtual void unknown350();
    virtual void unknown358();
    virtual void unknown360();
    virtual void unknown368();
    virtual void unknown370();
    virtual void unknown378();
    virtual void unknown380();
    virtual void unknown388();
    virtual void unknown390();
    virtual void unknown398();
    virtual void unknown3a0();
    virtual void unknown3a8();
    virtual void unknown3b0();
    virtual void unknown3b8();
    virtual void unknown3c0();
    virtual void unknown3c8();
    virtual void unknown3d0();
    virtual void unknown3d8();
    virtual void unknown3e0();
    virtual void unknown3e8();
    virtual void unknown3f0();
    virtual void unknown3f8();
    virtual void unknown400();
    virtual void unknown408();
    virtual void unknown410();
    virtual void unknown418();
    virtual void unknown420();
    virtual void unknown428();
    virtual void unknown430();
    virtual void unknown438();
    virtual void unknown440();
    virtual void unknown448();
    virtual void unknown450();
    virtual void unknown458();
    virtual void unknown460();
    virtual void unknown468();
    virtual void unknown470();
    virtual void unknown478();
    virtual void unknown480();
    virtual void unknown488();
    virtual void unknown490();
    virtual NiPoint3 GetBoundMin() const;
    virtual NiPoint3 GetBoundMax() const;

    NiMatrix3& GetOrientation(NiMatrix3& arRot) const;
    NiPoint3& GetObjectCenter(NiPoint3& arObjectCenter) const;

    uint8_t unknown008[0xB8];
    OBJ_REFR data;  // C0
};

// The centre of the reference's bound box in the world: the box's middle, turned by the reference's orientation and
// moved to its location.
NiPoint3& TESObjectREFR::GetObjectCenter(NiPoint3& arObjectCenter) const
{
    NiMatrix3 orientation;
    arObjectCenter = data.Location + GetOrientation(orientation) * ((GetBoundMax() + GetBoundMin()) * 0.5f);
    return arObjectCenter;
}
}   // namespace f4m_140408bd0

// @f4 0x140408d20
namespace f4m_140408d20 {
// An inventory object as far as this handler looks at it.
struct BoundObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
    uint8_t unk1B;
    uint32_t unk1C;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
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
    void* unk2E0;
};

// What changed in an inventory: the kind of change and the object it affected.
struct InventoryEvent {
    uint16_t changeType;
    BoundObject* object;
};

struct Biped;

// The part of a reference that comes before its inventory event sink.
class ReferenceBase {
public:
    virtual void Unknown000();
    virtual void Unknown001();
    virtual void Unknown002();
    virtual void Unknown003();
    virtual void Unknown004();
    virtual void Unknown005();
    virtual void Unknown006();
    virtual void Unknown007();
    virtual void Unknown008();
    virtual void Unknown009();
    virtual void Unknown010();
    virtual void Unknown011();
    virtual void Unknown012();
    virtual void Unknown013();
    virtual void Unknown014();
    virtual void Unknown015();
    virtual void Unknown016();
    virtual void Unknown017();
    virtual void Unknown018();
    virtual void Unknown019();
    virtual void Unknown020();
    virtual void Unknown021();
    virtual void Unknown022();
    virtual void Unknown023();
    virtual void Unknown024();
    virtual void Unknown025();
    virtual void Unknown026();
    virtual void Unknown027();
    virtual void Unknown028();
    virtual void Unknown029();
    virtual void Unknown030();
    virtual void Unknown031();
    virtual void Unknown032();
    virtual void Unknown033();
    virtual void Unknown034();
    virtual void Unknown035();
    virtual void Unknown036();
    virtual void Unknown037();
    virtual void Unknown038();
    virtual void Unknown039();
    virtual void Unknown040();
    virtual void Unknown041();
    virtual void Unknown042();
    virtual void Unknown043();
    virtual void Unknown044();
    virtual void Unknown045();
    virtual void Unknown046();
    virtual void Unknown047();
    virtual void Unknown048();
    virtual void Unknown049();
    virtual void Unknown050();
    virtual void Unknown051();
    virtual void Unknown052();
    virtual void Unknown053();
    virtual void Unknown054();
    virtual void Unknown055();
    virtual void Unknown056();
    virtual void Unknown057();
    virtual void Unknown058();
    virtual void Unknown059();
    virtual void Unknown060();
    virtual void Unknown061();
    virtual void Unknown062();
    virtual void Unknown063();
    virtual void Unknown064();
    virtual void Unknown065();
    virtual void Unknown066();
    virtual void Unknown067();
    virtual void Unknown068();
    virtual void Unknown069();
    virtual void Unknown070();
    virtual void Unknown071();
    virtual void Unknown072();
    virtual void Unknown073();
    virtual void Unknown074();
    virtual void Unknown075();
    virtual void Unknown076();
    virtual void Unknown077();
    virtual void Unknown078();
    virtual void Unknown079();
    virtual void Unknown080();
    virtual void Unknown081();
    virtual void Unknown082();
    virtual void Unknown083();
    virtual void Unknown084();
    virtual void Unknown085();
    virtual void Unknown086();
    virtual void Unknown087();
    virtual void Unknown088();
    virtual void Unknown089();
    virtual void Unknown090();
    virtual void Unknown091();
    virtual void Unknown092();
    virtual void Unknown093();
    virtual void Unknown094();
    virtual void Unknown095();
    virtual void Unknown096();
    virtual void Unknown097();
    virtual void Unknown098();
    virtual void Unknown099();
    virtual void Unknown100();
    virtual void Unknown101();
    virtual void Unknown102();
    virtual void Unknown103();
    virtual void Unknown104();
    virtual void Unknown105();
    virtual void Unknown106();
    virtual void Unknown107();
    virtual void Unknown108();
    virtual void Unknown109();
    virtual void Unknown110();
    virtual void Unknown111();
    virtual void Unknown112();
    virtual void Unknown113();
    virtual void Unknown114();
    virtual void Unknown115();
    virtual void Unknown116();
    virtual void Unknown117();
    virtual void Unknown118();
    virtual void Unknown119();
    virtual void Unknown120();
    virtual void Unknown121();
    virtual void Unknown122();
    virtual void Unknown123();
    virtual void Unknown124();
    virtual void Unknown125();
    virtual void Unknown126();
    virtual void Unknown127();
    virtual void Unknown128();
    virtual void Unknown129();
    virtual void Unknown130();
    virtual void Unknown131();
    virtual void Unknown132();
    virtual void Unknown133();
    virtual void Unknown134();
    virtual void Unknown135();
    virtual void Unknown136();
    virtual void Unknown137();
    virtual void Unknown138();
    virtual void Unknown139();
    virtual Biped* GetBiped();

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
};

// Receives inventory events.  src: modding community (BSTEventSink, ProcessEvent in slot 1)
class InventoryEventSink {
public:
    virtual void Unknown0();
    virtual uint32_t ProcessEvent(const InventoryEvent& event, void* source);
};

class TESObjectREFR;
void FUN_1404044f0(TESObjectREFR* reference, BoundObject* object, Biped* biped);
void FUN_140404600(TESObjectREFR* reference, BoundObject* object, Biped* biped);

// A placed object in the world.  src: RTTI (the class owning this virtual function)
class TESObjectREFR : public ReferenceBase, public InventoryEventSink {
public:
    virtual uint32_t ProcessEvent(const InventoryEvent& event, void* source);

    // Reacts to a change of kind 2 to an object.
    void OnObjectChange2(BoundObject* object)
    {
        if (ShowsObject(object)) {
            FUN_1404044f0(this, object, GetBiped());
        }
    }

    // Reacts to a change of kind 3 to an object.
    void OnObjectChange3(BoundObject* object)
    {
        if (ShowsObject(object)) {
            FUN_140404600(this, object, GetBiped());
        }
    }

    // Whether a change to the object concerns what this reference shows: a weapon (form type 0x2B) with data at
    // 0x2E0, while the reference has data at 0xF0.
    bool ShowsObject(const BoundObject* object) const { return object->formType == 0x2B && object->unk2E0 && unkF0; }

    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    void* unkF0;
};

// Handles an inventory event: changes of kind 2 and 3 to a shown weapon update the reference through the two
// routines. Always lets the event continue (0).
// src: modding community (BSTEventSink virtual function 1, ProcessEvent)
uint32_t TESObjectREFR::ProcessEvent(const InventoryEvent& event, void* source)
{
    if (event.changeType == 2) {
        OnObjectChange2(event.object);
    } else if (event.changeType == 3) {
        OnObjectChange3(event.object);
    }
    return 0;
}
}   // namespace f4m_140408d20
