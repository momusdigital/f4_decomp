// src/f4staging/f4blk_140da0000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSExtraData.h"
#include <stdint.h>
#include "BSTArray.h"

// @f4 0x140da36e0
namespace f4m_140da36e0 {
extern "C" void* FUN_140e46370(void* self);
extern "C" void FUN_140e3ce50(void* self);
extern "C" float DAT_142c4b1f4;

struct Cls_140da36e0 {
    uint8_t unk00[0x300];
    void* ptr300;
};

extern "C" void FUN_140da36e0(Cls_140da36e0* self)
{
    void* p = self->ptr300;
    if (p == nullptr) {
        return;
    }
    void* result = FUN_140e46370(p);
    if (result == nullptr) {
        return;
    }
    float value = DAT_142c4b1f4;
    *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(result) + 0x18) = 4;
    *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(result) + 0x1c) = *reinterpret_cast<uint32_t*>(&value);
    FUN_140e3ce50(self->ptr300);
}
}   // namespace f4m_140da36e0

// @f4 0x140da3740
namespace f4m_140da3740 {
// Refreshes the object (FUN_140da35a0 with true), then sets flag bit 30 (+0x2d0) when the singleton's (FUN_14006b2a0)
// object at +0x58 passes the virtual check (slot 266) and FUN_140d7ed10 found something, and finally clears bit 27
// (+0x2c) on the object behind +0x300 -> +0x58. Real names unknown.

struct Singleton140da3740
{
    char unk00[0x58];
    void* object;   // 58
};

Singleton140da3740* FUN_14006b2a0();

struct Node140da3740
{
    char unk00[0x2c];
    uint32_t flags;   // 2c
};

struct Link140da3740
{
    char unk00[0x58];
    Node140da3740* node;   // 58
};

class Object140da3740
{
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
    virtual void Unk090();
    virtual void Unk091();
    virtual void Unk092();
    virtual void Unk093();
    virtual void Unk094();
    virtual void Unk095();
    virtual void Unk096();
    virtual void Unk097();
    virtual void Unk098();
    virtual void Unk099();
    virtual void Unk100();
    virtual void Unk101();
    virtual void Unk102();
    virtual void Unk103();
    virtual void Unk104();
    virtual void Unk105();
    virtual void Unk106();
    virtual void Unk107();
    virtual void Unk108();
    virtual void Unk109();
    virtual void Unk110();
    virtual void Unk111();
    virtual void Unk112();
    virtual void Unk113();
    virtual void Unk114();
    virtual void Unk115();
    virtual void Unk116();
    virtual void Unk117();
    virtual void Unk118();
    virtual void Unk119();
    virtual void Unk120();
    virtual void Unk121();
    virtual void Unk122();
    virtual void Unk123();
    virtual void Unk124();
    virtual void Unk125();
    virtual void Unk126();
    virtual void Unk127();
    virtual void Unk128();
    virtual void Unk129();
    virtual void Unk130();
    virtual void Unk131();
    virtual void Unk132();
    virtual void Unk133();
    virtual void Unk134();
    virtual void Unk135();
    virtual void Unk136();
    virtual void Unk137();
    virtual void Unk138();
    virtual void Unk139();
    virtual void Unk140();
    virtual void Unk141();
    virtual void Unk142();
    virtual void Unk143();
    virtual void Unk144();
    virtual void Unk145();
    virtual void Unk146();
    virtual void Unk147();
    virtual void Unk148();
    virtual void Unk149();
    virtual void Unk150();
    virtual void Unk151();
    virtual void Unk152();
    virtual void Unk153();
    virtual void Unk154();
    virtual void Unk155();
    virtual void Unk156();
    virtual void Unk157();
    virtual void Unk158();
    virtual void Unk159();
    virtual void Unk160();
    virtual void Unk161();
    virtual void Unk162();
    virtual void Unk163();
    virtual void Unk164();
    virtual void Unk165();
    virtual void Unk166();
    virtual void Unk167();
    virtual void Unk168();
    virtual void Unk169();
    virtual void Unk170();
    virtual void Unk171();
    virtual void Unk172();
    virtual void Unk173();
    virtual void Unk174();
    virtual void Unk175();
    virtual void Unk176();
    virtual void Unk177();
    virtual void Unk178();
    virtual void Unk179();
    virtual void Unk180();
    virtual void Unk181();
    virtual void Unk182();
    virtual void Unk183();
    virtual void Unk184();
    virtual void Unk185();
    virtual void Unk186();
    virtual void Unk187();
    virtual void Unk188();
    virtual void Unk189();
    virtual void Unk190();
    virtual void Unk191();
    virtual void Unk192();
    virtual void Unk193();
    virtual void Unk194();
    virtual void Unk195();
    virtual void Unk196();
    virtual void Unk197();
    virtual void Unk198();
    virtual void Unk199();
    virtual void Unk200();
    virtual void Unk201();
    virtual void Unk202();
    virtual void Unk203();
    virtual void Unk204();
    virtual void Unk205();
    virtual void Unk206();
    virtual void Unk207();
    virtual void Unk208();
    virtual void Unk209();
    virtual void Unk210();
    virtual void Unk211();
    virtual void Unk212();
    virtual void Unk213();
    virtual void Unk214();
    virtual void Unk215();
    virtual void Unk216();
    virtual void Unk217();
    virtual void Unk218();
    virtual void Unk219();
    virtual void Unk220();
    virtual void Unk221();
    virtual void Unk222();
    virtual void Unk223();
    virtual void Unk224();
    virtual void Unk225();
    virtual void Unk226();
    virtual void Unk227();
    virtual void Unk228();
    virtual void Unk229();
    virtual void Unk230();
    virtual void Unk231();
    virtual void Unk232();
    virtual void Unk233();
    virtual void Unk234();
    virtual void Unk235();
    virtual void Unk236();
    virtual void Unk237();
    virtual void Unk238();
    virtual void Unk239();
    virtual void Unk240();
    virtual void Unk241();
    virtual void Unk242();
    virtual void Unk243();
    virtual void Unk244();
    virtual void Unk245();
    virtual void Unk246();
    virtual void Unk247();
    virtual void Unk248();
    virtual void Unk249();
    virtual void Unk250();
    virtual void Unk251();
    virtual void Unk252();
    virtual void Unk253();
    virtual void Unk254();
    virtual void Unk255();
    virtual void Unk256();
    virtual void Unk257();
    virtual void Unk258();
    virtual void Unk259();
    virtual void Unk260();
    virtual void Unk261();
    virtual void Unk262();
    virtual void Unk263();
    virtual void Unk264();
    virtual void Unk265();
    virtual bool CheckObject(void* object);   // slot 266

    void Refresh();
    void FUN_140da35a0(bool force);
    void* FUN_140d7ed10();

    char unk008[0x2d0 - 0x008];
    uint32_t flags;          // 2d0
    char unk2d4[0x300 - 0x2d4];
    Link140da3740* link;     // 300
};

void Object140da3740::Refresh()
{
    FUN_140da35a0(true);
    void* found = FUN_140d7ed10();
    void* object = FUN_14006b2a0()->object;
    if (object && CheckObject(object) && found)
        flags |= 0x40000000;
    if (link && link->node)
        link->node->flags &= ~0x08000000;
}
}   // namespace f4m_140da3740

// @f4 0x140da37c0
namespace f4m_140da37c0 {
struct SingletonData
{
    void* unk00;
    void* unk08;
    void* unk10;
};

SingletonData* FUN_14006b1f0();

struct ValueSource
{
    virtual ~ValueSource();
    virtual float GetValue(void* context);
};

struct ValueOwner
{
    ValueSource& GetSource() { return *reinterpret_cast<ValueSource*>(reinterpret_cast<uint8_t*>(this) + 0x58); }

    int FUN_140da37c0();
};

int ValueOwner::FUN_140da37c0()
{
    SingletonData* data = FUN_14006b1f0();
    return static_cast<int>(GetSource().GetValue(data->unk10));
}
}   // namespace f4m_140da37c0

// @f4 0x140da37f0
namespace f4m_140da37f0 {
// Returns the object owning the argument.  src: reasoned name
extern "C" void* FUN_14006b1f0(void* aSelf);

// The part of the inner object's virtual table this routine reaches.  src: reasoned name
struct InnerVtbl
{
    char pad000[0x08];
    float (*m_pfn8)(void* aSelf, void* aArg);  // 0x08
};

// The inner object at 0x58.  src: reasoned name
struct Inner
{
    InnerVtbl* m_pVtbl;  // 0x00
};

// The object holding the inner object.  src: reasoned name
struct Self
{
    char pad000[0x58];
    Inner m_inner;  // 0x58
};

// The object returned by the lookup.  src: reasoned name
struct Object
{
    char pad000[0x40];
    void* m_p40;  // 0x40
};

// Computes the inner object's value for the looked-up argument.
// src: reasoned name
int FUN_140da37f0(Self* self)
{
    Object* obj = (Object*)FUN_14006b1f0(self);
    float value = self->m_inner.m_pVtbl->m_pfn8(&self->m_inner, obj->m_p40);
    return (int)value;
}
}   // namespace f4m_140da37f0

// @f4 0x140da3820
namespace f4m_140da3820 {
// The sub-object's vtable: slot 1 returns a float.  src: reasoned name
struct SubVtbl {
    void* m_pad00;                                    // +0x00
    float (*slot1)(void* self, void* pPayload);       // +0x08
};

// The sub-object at +0x58.  src: reasoned name
struct SubObject {
    SubVtbl* m_pVtable;   // +0x00
};

// The object that owns the sub-object.  src: reasoned name
struct Self {
    uint8_t m_pad00[0x58];
    SubObject m_kSub58;   // +0x58
};

// The world object returned by the lookup.  src: reasoned name
struct Target {
    uint8_t m_pad000[0x98];
    void* m_pField98;     // +0x98
};

// Looks the world object up.  src: traced callee
extern "C" Target* FUN_14006b1f0(void* self);

// Returns the sub-object's float value as an integer.  src: reasoned name
int FUN_140da3820(Self* self)
{
    Target* pTarget = FUN_14006b1f0(self);

    SubObject* pSub = &self->m_kSub58;
    float fValue = pSub->m_pVtable->slot1(pSub, pTarget->m_pField98);

    return (int)fValue;
}
}   // namespace f4m_140da3820

// @f4 0x140da39b0
namespace f4m_140da39b0 {
struct Object_140da39b0 {
    uint8_t unk00[0x100];       
    void* listRoot;              
    uint8_t unk108[0x334];      
    uint32_t flags;              
};

struct Data_140da39b0 {
    uint8_t unk00[0x60];        
    void* unk60;                
};

struct Node_140da39b0 {
    Data_140da39b0* data;       
    Node_140da39b0* next;       
};

extern void* DAT_145aa4388;

Node_140da39b0* FUN_14008b7d0(void* arg);
void FUN_1405a55c0(void* p, uint32_t a, uint32_t b);
void FUN_140da35a0(void* arg, bool flag);

void FUN_140da39b0(Object_140da39b0* object)
{
    Node_140da39b0* node = FUN_14008b7d0(object->listRoot);
    while (node != 0) {
        Data_140da39b0* data = node->data;
        if (data == 0)
            break;
        void* p = data->unk60;
        if (p != 0)
            FUN_1405a55c0(p, 0, 0);
        node = node->next;
    }
    uint32_t flags = object->flags;
    if (((uint8_t)(flags >> 11) & 1) != 0)
        FUN_140da35a0(DAT_145aa4388, true);
    object->flags &= 0xfffff7ff;
}
}   // namespace f4m_140da39b0

// @f4 0x140da3a30
namespace f4m_140da3a30 {
uint64_t FUN_140096db0(uint64_t);
uint64_t FUN_1400bd6e0(uint64_t, uint64_t, uint64_t);
uint64_t FUN_140149a80(uint64_t, uint64_t, uint64_t);

int FUN_140da3a30(int64_t argument1,uint64_t argument2,uint8_t argument3)

{
  char value1;
  int64_t value2;
  int aiStackX_8 [2];
  
  aiStackX_8[0] = -1;
  value2 = FUN_140096db0((uint64_t)(*(uint64_t *)(argument1 + 0x100)));
  if (value2 != 0) {
    value1 = (char)(FUN_1400bd6e0((uint64_t)(value2),(uint64_t)(argument2),(uint64_t)(aiStackX_8)));
    if (value1 != '\0') {
      return aiStackX_8[0];
    }
  }
  value1 = (char)(FUN_140149a80((uint64_t)(*(int64_t *)(argument1 + 0xe0) + 0x68),(uint64_t)(argument2),(uint64_t)(argument3)));
  return (int)value1;
}
}   // namespace f4m_140da3a30

// @f4 0x140da3ac0
namespace f4m_140da3ac0 {
class TESFaction;
struct FACTION_RANK;
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {};
typedef BSTArray<FACTION_RANK, BSTArrayHeapAllocator> FactionRanks;
class ExtraDataList {
public:
  void AddFactionChangesExtra() throw();
};
class ExtraFactionChanges : public BSExtraData {
public:
  void AddToFaction(TESFaction *, int) throw();
  void ExpelFromFaction(TESFaction *) throw();
  bool SetFactionRank(TESFaction *, int) throw();
  bool bRemoveCrimeFaction;
  FactionRanks FactionChangesA;
  TESFaction *pCrimeFaction;
};
BSExtraData *GetFactionChangesExtraData(const ExtraDataList *) throw();
struct TESActorBaseData {
  void *vtable;
  unsigned flags;
  char data[0x44];
  bool TestFlag(unsigned bit) const { return ((flags >> bit) & 1) != 0; }
  bool GetUsesLeveledTemplate(unsigned) const;
  void SetFactionRank(TESFaction *, char);
};
struct ActorBase {
  char form[0x68];
  TESActorBaseData actorData;
  FactionRanks FactionsA;
  char npcState[0x2c8 - 0xb8 - sizeof(FactionRanks)];
  TESFaction *pCrimeFaction;
};
template <class T, unsigned N> class BSTSmallArrayHeapAllocator {
  unsigned capacity : 31;
  unsigned local : 1;
  union {
    T storage[N];
    T *heap;
  };

public:
  BSTSmallArrayHeapAllocator() {
    capacity = 0;
    local = 1;
  }
  T *data() { return local ? storage : heap; }
  void FUN_141b11be0() throw();
};
void FUN_141b10d00(BSTArrayBase *) throw();
void FUN_141b10fc0(BSTArrayBase *) throw();
template <class T, unsigned N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<T, N>,
                      public BSTArrayBase {
public:
  BSTSmallArray() { FUN_141b10d00(this); }
  ~BSTSmallArray() {
    if (this->data()) {
      this->FUN_141b11be0();
      size = 0;
    }
    FUN_141b10fc0(this);
  }
  class iterator {
    T *item;

  public:
    iterator(T *p) : item(p) {}
    bool operator!=(const iterator &other) const { return item != other.item; }
    iterator &operator++() {
      ++item;
      return *this;
    }
    T &operator*() const { return *item; }
  };
  iterator begin() { return size == 0 ? 0 : this->data(); }
  iterator end() { return size == 0 ? 0 : this->data() + size; }
};
typedef BSTSmallArray<TESFaction *, 128> FactionArray;
void FUN_140147ea0(FactionArray &, const FactionRanks &,
                   const FactionRanks &) throw();

struct MiddleHighProcessData {
  char processData[0x2c];
  unsigned flags;
};
struct AIProcess {
  char processData[0x58];
  MiddleHighProcessData *middleHigh;
};
class Actor;
class TESObjectREFR {
public:
  struct Dispatch {
    void *formMethods[13];
    bool (*AddChange)(Actor *, unsigned);
    void *actorMethods[0x850 / 8 - 14];
    bool (*IsInFaction)(Actor *, TESFaction *);
  } *table;
  char formState[0x12];
  unsigned char formType;
};
class Actor : public TESObjectREFR {
  char formAndComponents[0xe0 - sizeof(TESObjectREFR)];
  ActorBase *objectReference;
  char referenceState[0x18];
  ExtraDataList *spExtraList;
  char actorState[0x2d0 - 0x108];
  unsigned m_uFlags;
  char runtimeData[0x300 - 0x2d4];
  AIProcess *currentProcess;
  char runtimeTimers[0x43c - 0x308];
  union {
    unsigned uiFlags;
    unsigned char flagBytes[4];
  };

public:
  void ClearCachedFactionFightReaction(bool);
  int GetFactionRank(const TESFaction *, bool) const;
  void SetFactionRank(TESFaction *, char);
  TESFaction *GetCrimeFaction() {
    TESFaction *f = 0;
    if (!(flagBytes[2] & 1)) {
      ExtraFactionChanges *changes = static_cast<ExtraFactionChanges *>(
          GetFactionChangesExtraData(spExtraList));
      if (changes)
        f = changes->pCrimeFaction;
      if (!f && (!changes || !changes->bRemoveCrimeFaction) && objectReference)
        f = objectReference->pCrimeFaction;
      if (f && GetFactionRank(f, false) < 0)
        f = 0;
    }
    return f;
  }
};

extern Actor *DAT_1459d6fd0;
struct BGSDefaultObjectManager {
  char formAndObjects[0x58];
  TESFaction *playerFaction;
};
extern BGSDefaultObjectManager &FUN_14006b2a0();
namespace FactionRankChange {
struct Event {
  Actor *actor;
  TESFaction *faction;
  char rank;
};
} // namespace FactionRankChange
extern void *FUN_140dc61c0() throw();
extern void FUN_140ded780(void *, const FactionRankChange::Event &) throw();

// src: PC_PDB_2019 0x140da3ac0
void Actor::SetFactionRank(TESFaction *apFaction, char acRank) {
  if (!apFaction)
    return;
  ActorBase *base = objectReference;
  if (base->actorData.TestFlag(5) &&
      !base->actorData.GetUsesLeveledTemplate(~0u)) {
    base->actorData.SetFactionRank(apFaction, acRank);
  } else {
    table->AddChange(this, 0x80000000u);
    FactionArray factionsA;
    ExtraFactionChanges *changes = static_cast<ExtraFactionChanges *>(
        GetFactionChangesExtraData(spExtraList));
    if (changes) {
      FUN_140147ea0(factionsA, base->FactionsA, changes->FactionChangesA);
    } else {
      spExtraList->AddFactionChangesExtra();
      changes = static_cast<ExtraFactionChanges *>(
          GetFactionChangesExtraData(spExtraList));
    }
    bool found = false;
    for (TESFaction *faction : factionsA) {
      found = faction == apFaction;
      if (found)
        break;
    }
    if (found) {
      if (acRank == -1)
        changes->ExpelFromFaction(apFaction);
      else
        changes->SetFactionRank(apFaction, acRank);
    } else {
      changes->AddToFaction(apFaction, acRank);
    }
    if (this == DAT_1459d6fd0) {
      FactionRankChange::Event event = {this, apFaction, acRank};
      FUN_140ded780(FUN_140dc61c0(), event);
    }
  }
  ClearCachedFactionFightReaction(true);
  TESFaction *crime = GetCrimeFaction();
  TESFaction *playerFaction = FUN_14006b2a0().playerFaction;
  if (playerFaction && table->IsInFaction(this, playerFaction) && crime)
    m_uFlags |= 0x40000000;
  if (currentProcess && currentProcess->middleHigh)
    currentProcess->middleHigh->flags &= ~0x08000000u;
}
}   // namespace f4m_140da3ac0

// @f4 0x140da3d60
namespace f4m_140da3d60 {
extern uint32_t FUN_140da3a30(uint64_t, uint64_t, uint64_t);
extern void FUN_140da3ac0(uint64_t, uint64_t, uint32_t);

void FUN_140da3d60(uint64_t argument1,int64_t argument2,char argument3,uint8_t argument4)
{
  int value1;

  if ((argument2 != 0) && (value1 = FUN_140da3a30((uint64_t)(argument1), (uint64_t)(argument2), (uint64_t)(argument4)), -1 < value1)) {
    value1 = value1 + argument3;
    if (value1 < 0) {
      value1 = 0;
    }
    FUN_140da3ac0((uint64_t)(argument1), (uint64_t)(argument2), (uint32_t)(value1));
  }
  return;
}
}   // namespace f4m_140da3d60
