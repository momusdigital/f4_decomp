// src/f4staging/f4blk_1403e0000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSExtraData.h"


// @f4 0x1403ec0c0
namespace f4m_1403ec0c0 {
// src: RTTI (TESObjectREFR, Extra* data types). Takes the linking extra data
// off the reference, makes a copy of it without its base object, then puts
// the extra data back and sets up the copy.

void FUN_141b10930(void* lock);
void FUN_141b10bf0(void* lock);
void FUN_141b109b0(void* lock);

class BSReadWriteLock
{
public:
    void UnlockWrite();
    uint64_t unk00;
};

class ExtraTeleport : public BSExtraData {};
class ExtraEnableStateParent : public BSExtraData {};
class ExtraRandomTeleportMarker : public BSExtraData {};
class ExtraLinkedRef : public BSExtraData {};
class ExtraActivateRef : public BSExtraData {};
class ExtraMultiBoundRef : public BSExtraData {};

struct BaseExtraList
{
    BSExtraData* head;
    BSExtraData* FUN_140080680(uint8_t type) throw();
    void FUN_140080480(BSExtraData* data, bool free) throw();
    void FUN_140080410(BSExtraData* data) throw();
};

struct ReadLocker
{
    ReadLocker(BSReadWriteLock* l) : lock(l) { FUN_141b10930(lock); }
    ~ReadLocker() { if (lock) FUN_141b10bf0(lock); }
    BSReadWriteLock* lock;
};

struct WriteLocker
{
    WriteLocker(BSReadWriteLock* l) : lock(l) { FUN_141b109b0(lock); }
    ~WriteLocker() { if (lock) lock->UnlockWrite(); }
    BSReadWriteLock* lock;
};

struct ExtraDataList
{
    BSExtraData* GetByType(uint8_t type)
    {
        ReadLocker locker(&lock);
        return list.FUN_140080680(type);
    }

    void Remove(BSExtraData* data)
    {
        WriteLocker locker(&lock);
        list.FUN_140080480(data, false);
    }

    void Add(BSExtraData* data)
    {
        WriteLocker locker(&lock);
        list.FUN_140080410(data);
    }

    void* unk00;
    BaseExtraList list;
    uint64_t pad10[2];
    BSReadWriteLock lock;
};

class TESObjectREFR;

class TESForm
{
public:
    virtual ~TESForm();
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
    virtual TESObjectREFR* FUN_1403ec0c0(void* unused, void* source);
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
    virtual void SetDelete(bool value);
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
    virtual void Unk136(void* a, bool b);
    virtual void V137();
    virtual void V138();
    virtual void V139();
    virtual void V140();
    virtual void V141();
    virtual void V142();
    virtual void V143();
    virtual void V144();
    virtual void V145();
    virtual void V146();
    virtual void V147();
    virtual void V148();
    virtual void V149();
    virtual void V150();
    virtual void V151();
    virtual void V152();
    virtual void V153();
    virtual void V154();
    virtual void V155();
    virtual void V156();
    virtual void V157();
    virtual void V158();
    virtual void V159();
    virtual void V160();
    virtual void V161();
    virtual void V162();
    virtual void V163();
    virtual void V164();
    virtual void V165();
    virtual void V166();
    virtual void V167();
    virtual void V168();
    virtual void V169();
    virtual void V170();
    virtual void V171();
    virtual void V172();
    virtual void V173();
    virtual void V174();
    virtual void V175();
    virtual void V176();
    virtual void V177();
    virtual void V178();
    virtual void V179();
    virtual void V180();
    virtual void V181();
    virtual void V182();
    virtual void V183();
    virtual void V184();
    virtual void V185();
    virtual void V186();
    virtual void V187();
    virtual void V188();
    virtual void V189();
    virtual TESForm* GetUnk190();
    virtual void SetObjectReference(TESForm* object);
    uint64_t unk08[3];
};

struct RefCell
{
    uint64_t unk00[8];
    uint8_t  flags;              // +0x40
    uint8_t  pad41[0x87];
    void*    unkc8;              // +0xc8
};

class TESObjectREFR : public TESForm
{
public:
    uint64_t unk20[19];
    TESForm* objectReference;    // +0xb8
    uint64_t unkc0[8];
    ExtraDataList* extraList;    // +0x100

    virtual TESObjectREFR* FUN_1403ec0c0(void* unused, void* source);
};

TESForm* FUN_140152600(TESForm* form, void* unused, void* source);
void     FUN_140154060(TESForm* form, uint32_t value);
bool     FUN_1403af4a0(TESForm* cell);
void     FUN_1404959e0(void* owner, TESObjectREFR* ref);

TESObjectREFR* TESObjectREFR::FUN_1403ec0c0(void* unused, void* source)
{
    ExtraTeleport* teleport = dynamic_cast<ExtraTeleport*>(extraList->GetByType(0x2b));
    if (teleport)
        extraList->Remove(teleport);
    ExtraEnableStateParent* enableParent = dynamic_cast<ExtraEnableStateParent*>(extraList->GetByType(0x36));
    if (enableParent)
        extraList->Remove(enableParent);
    ExtraRandomTeleportMarker* randomTeleport = dynamic_cast<ExtraRandomTeleportMarker*>(extraList->GetByType(0x3a));
    if (randomTeleport)
        extraList->Remove(randomTeleport);
    ExtraLinkedRef* linkedRef = dynamic_cast<ExtraLinkedRef*>(extraList->GetByType(0x50));
    if (linkedRef)
        extraList->Remove(linkedRef);
    ExtraActivateRef* activateRef = dynamic_cast<ExtraActivateRef*>(extraList->GetByType(0x50));
    if (activateRef)
        extraList->Remove(activateRef);
    ExtraMultiBoundRef* multiBound = dynamic_cast<ExtraMultiBoundRef*>(extraList->GetByType(0x60));
    if (multiBound)
        extraList->Remove(multiBound);

    TESForm* object = objectReference;
    SetObjectReference(0);
    TESObjectREFR* copy = dynamic_cast<TESObjectREFR*>(FUN_140152600(this, 0, source));

    if (teleport)
        extraList->Add(teleport);
    if (enableParent)
        extraList->Add(enableParent);
    if (randomTeleport)
        extraList->Add(randomTeleport);
    if (linkedRef)
        extraList->Add(linkedRef);
    if (activateRef)
        extraList->Add(activateRef);
    if (multiBound)
        extraList->Add(multiBound);

    SetObjectReference(object);
    copy->Unk136(0, true);
    TESForm* cell = copy->GetUnk190();
    FUN_140154060(copy, 0);
    if (cell && FUN_1403af4a0(cell)) {
        void* owner = 0;
        RefCell* c = (RefCell*)cell;
        if (!(c->flags & 1))
            owner = c->unkc8;
        FUN_1404959e0(owner, copy);
        copy->SetDelete(true);
    }
    return copy;
}
}   // namespace f4m_1403ec0c0
