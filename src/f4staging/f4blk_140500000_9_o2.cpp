// src/f4staging/f4blk_140500000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSExtraData.h"
#include "TESObjectREFR.h"
#include "TESForm.h"
#include "BSTArray.h"
#include <stdint.h>
#include "SCRIPT_PARAMETER.h"
#include "ScriptLocals.h"

// @f4 0x140509040
namespace f4m_140509040 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// What a condition function is evaluated against; the constructor fills in the subject and clears the rest.
struct ConditionCheckParams {
    TESObjectREFR* subject;  // 00
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    uint32_t unk60;
    bool unk64;

    ConditionCheckParams* FUN_14072a7d0(TESObjectREFR* subjectRef);  // ConditionCheckParams constructor
};

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool FUN_1404e37d0(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// The GetVATSLeftTargetVisible condition, evaluated into result with the parsed arguments as its parameters.
bool FUN_1404d1210(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "GetVATSLeftTargetVisible" (reference function), opcode 0x120b; this is the command's execute
// function, named the way the modding community
// names command handlers (Cmd_<command>_Execute).
// Reads its arguments (TESObjectREFR) and evaluates GetVATSLeftTargetVisible on the calling reference with them.
bool Cmd_GetVATSLeftTargetVisible_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                          TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                          ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    TESObjectREFR* first = NULL;
    if (!FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &first)) {
        return false;
    }
    ConditionCheckParams params;
    params.FUN_14072a7d0(refObject);
    return FUN_1404d1210(params, first, NULL, result);
}
}   // namespace f4m_140509040

// @f4 0x1405090e0
namespace f4m_1405090e0 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// What a condition function is evaluated against; the constructor fills in the subject and clears the rest.
struct ConditionCheckParams {
    TESObjectREFR* subject;  // 00
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    uint32_t unk60;
    bool unk64;

    ConditionCheckParams* FUN_14072a7d0(TESObjectREFR* subjectRef);  // ConditionCheckParams constructor
};

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool FUN_1404e37d0(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// The GetVATSFrontTargetVisible condition, evaluated into result with the parsed arguments as its parameters.
bool FUN_1404d1440(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "GetVATSFrontTargetVisible" (reference function), opcode 0x120d; this is the command's execute
// function, named the way the modding community
// names command handlers (Cmd_<command>_Execute).
// Reads its arguments (TESObjectREFR) and evaluates GetVATSFrontTargetVisible on the calling reference with them.
bool Cmd_GetVATSFrontTargetVisible_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                           TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                           ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    TESObjectREFR* first = NULL;
    if (!FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &first)) {
        return false;
    }
    ConditionCheckParams params;
    params.FUN_14072a7d0(refObject);
    return FUN_1404d1440(params, first, NULL, result);
}
}   // namespace f4m_1405090e0

// @f4 0x140509180
namespace f4m_140509180 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// What a condition function is evaluated against; the constructor fills in the subject and clears the rest.
struct ConditionCheckParams {
    TESObjectREFR* subject;  // 00
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    uint32_t unk60;
    bool unk64;

    ConditionCheckParams* FUN_14072a7d0(TESObjectREFR* subjectRef);  // ConditionCheckParams constructor
};

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool FUN_1404e37d0(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// The GetVATSBackTargetVisible condition, evaluated into result with the parsed arguments as its parameters.
bool FUN_1404d1290(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "GetVATSBackTargetVisible" (reference function), opcode 0x120c; this is the command's execute
// function, named the way the modding community
// names command handlers (Cmd_<command>_Execute).
// Reads its arguments (TESObjectREFR) and evaluates GetVATSBackTargetVisible on the calling reference with them.
bool Cmd_GetVATSBackTargetVisible_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                          TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                          ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    TESObjectREFR* first = NULL;
    if (!FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &first)) {
        return false;
    }
    ConditionCheckParams params;
    params.FUN_14072a7d0(refObject);
    return FUN_1404d1290(params, first, NULL, result);
}
}   // namespace f4m_140509180

// @f4 0x140509220
namespace f4m_140509220 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// What a condition function is evaluated against; the constructor fills in the subject and clears the rest.
struct ConditionCheckParams {
    TESObjectREFR* subject;  // 00
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    uint32_t unk60;
    bool unk64;

    ConditionCheckParams* FUN_14072a7d0(TESObjectREFR* subjectRef);  // ConditionCheckParams constructor
};

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool FUN_1404e37d0(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// The GetVATSBackRightTargetVisible condition, evaluated into result with the parsed arguments as its parameters.
bool FUN_1404d1310(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "GetVATSBackRightTargetVisible" (reference function), opcode 0x1328; this is the command's execute
// function, named the way the modding community
// names command handlers (Cmd_<command>_Execute).
// Reads its arguments (optional TESObjectREFR) and evaluates GetVATSBackRightTargetVisible on the calling reference
// with them.
bool Cmd_GetVATSBackRightTargetVisible_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                               TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                               ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    TESObjectREFR* first = NULL;
    if (!FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &first)) {
        return false;
    }
    ConditionCheckParams params;
    params.FUN_14072a7d0(refObject);
    return FUN_1404d1310(params, first, NULL, result);
}
}   // namespace f4m_140509220

// @f4 0x1405092c0
namespace f4m_1405092c0 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// What a condition function is evaluated against; the constructor fills in the subject and clears the rest.
struct ConditionCheckParams {
    TESObjectREFR* subject;  // 00
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    uint32_t unk60;
    bool unk64;

    ConditionCheckParams* FUN_14072a7d0(TESObjectREFR* subjectRef);  // ConditionCheckParams constructor
};

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool FUN_1404e37d0(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// The GetVATSBackLeftTargetVisible condition, evaluated into result with the parsed arguments as its parameters.
bool FUN_1404d13b0(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "GetVATSBackLeftTargetVisible" (reference function), opcode 0x1329; this is the command's execute
// function, named the way the modding community
// names command handlers (Cmd_<command>_Execute).
// Reads its arguments (optional TESObjectREFR) and evaluates GetVATSBackLeftTargetVisible on the calling reference
// with them.
bool Cmd_GetVATSBackLeftTargetVisible_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                              TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                              ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    TESObjectREFR* first = NULL;
    if (!FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &first)) {
        return false;
    }
    ConditionCheckParams params;
    params.FUN_14072a7d0(refObject);
    return FUN_1404d13b0(params, first, NULL, result);
}
}   // namespace f4m_1405092c0

// @f4 0x140509360
namespace f4m_140509360 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// What a condition function is evaluated against; the constructor fills in the subject and clears the rest.
struct ConditionCheckParams {
    TESObjectREFR* subject;  // 00
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    uint32_t unk60;
    bool unk64;

    ConditionCheckParams* FUN_14072a7d0(TESObjectREFR* subjectRef);  // ConditionCheckParams constructor
};

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool FUN_1404e37d0(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// The GetVATSTargetLimbVisible condition, evaluated into result with the parsed arguments as its parameters.
bool FUN_1404d14c0(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "GetVATSTargetLimbVisible" (reference function), opcode 0x132a; this is the command's execute
// function, named the way the modding community
// names command handlers (Cmd_<command>_Execute).
// Reads its arguments (optional TESObjectREFR) and evaluates GetVATSTargetLimbVisible on the calling reference with
// them.
bool Cmd_GetVATSTargetLimbVisible_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                          TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                          ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    TESObjectREFR* first = NULL;
    if (!FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &first)) {
        return false;
    }
    ConditionCheckParams params;
    params.FUN_14072a7d0(refObject);
    return FUN_1404d14c0(params, first, NULL, result);
}
}   // namespace f4m_140509360

// @f4 0x140509980
namespace f4m_140509980 {
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

class TESFaction;
class TESWeather;
class Actor;

// src: public modding-community class name. The sky, which owns the current weather.
class Sky {
public:
    void FUN_140d5be80(Actor* actor);                                 // tells the sky about the actor's new critical stage
    void FUN_140d5c8c0(TESWeather* weather, bool forceOverride);  // forces the weather without a transition
};

extern Sky* DAT_145ac64f0;  // the sky

class Actor : public TESObjectREFR {
public:
    void FUN_140d7eda0(TESFaction* faction);         // sets the actor's crime faction
    void FUN_140d8a3b0(bool commandable, bool unk);  // sets whether the actor accepts commands
};

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool FUN_1404e37d0(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

void FUN_140d98d90(Actor* actor, uint32_t stage);  // sets the actor's critical stage

// src: STRING "SetCriticalStage" (reference function), opcode 0x120f; this is the command's execute function, named the
// way the modding community names command handlers (Cmd_<command>_Execute).
// Sets the calling actor's critical stage; other references are ignored.
bool Cmd_SetCriticalStage_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                  TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                  ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    Actor* actor = NULL;
    uint32_t stage = 0;
    if (!FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &stage)) {
        return false;
    }
    if (refObject) {
        actor = refObject->cFormType == 0x41 ? static_cast<Actor*>(refObject) : NULL;
    }
    if (actor) {
        FUN_140d98d90(actor, stage);
        DAT_145ac64f0->FUN_140d5be80(actor);
    }
    return true;
}
}   // namespace f4m_140509980

// @f4 0x140509a20
namespace f4m_140509a20 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;
class TESForm;


// What a condition function is evaluated against; the constructor fills in the subject and clears the rest.
struct ConditionCheckParams {
    TESObjectREFR* subject;  // 00
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    uint32_t unk60;
    bool unk64;

    ConditionCheckParams* FUN_14072a7d0(TESObjectREFR* subjectRef);  // ConditionCheckParams constructor
};

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool FUN_1404e37d0(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// The IsInCriticalStage condition, evaluated into result with the parsed arguments as its parameters.
bool FUN_1404c6dc0(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "IsInCriticalStage" (reference function), opcode 0x1210; this is the command's execute function, named
// the way the modding community
// names command handlers (Cmd_<command>_Execute).
// Reads its arguments (CriticalStage) and evaluates IsInCriticalStage on the calling reference with them.
bool Cmd_IsInCriticalStage_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                   ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    int32_t first = 0;
    if (!FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &first)) {
        return false;
    }
    ConditionCheckParams params;
    params.FUN_14072a7d0(refObject);
    return FUN_1404c6dc0(params, reinterpret_cast<void*>(static_cast<intptr_t>(first)), NULL, result);
}
}   // namespace f4m_140509a20

// @f4 0x140509ab0
namespace f4m_140509ab0 {
class TESFaction;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;
struct FACTION_RANK;
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {};
typedef BSTArray<FACTION_RANK, BSTArrayHeapAllocator> FactionRanks;

void FUN_141b10d00(BSTArrayBase *) throw();
void FUN_141b10fc0(BSTArrayBase *) throw();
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
void FUN_140148010(FactionArray &, const FactionRanks &) throw();

class TESActorBaseData {
public:
  bool GetUsesLeveledTemplate(unsigned int aCheckFlags) const throw();
  void SetFactionRank(TESFaction *apFaction, char acRank) throw();
  bool GetUnique() const { return ((uiFlags >> 5) & 1) != 0; }

  void *vtable;
  unsigned int uiFlags;
  char pad[0x44];
  FactionRanks FactionsA;
};
class TESActorBase {
public:
  char formData[0x68];
  TESActorBaseData actorData;
};
class TESNPC : public TESActorBase {};

class ExtraDataList {
public:
  void AddFactionChangesExtra() throw();
};
class ExtraFactionChanges : public BSExtraData {
public:
  void ExpelFromAllFactions(TESActorBase *apActorBase) throw();
};
BSExtraData *GetFactionChangesExtraData(const ExtraDataList *) throw();

class TESForm {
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
  virtual void V12();
  virtual void AddChange(unsigned int auiChangeFlags);
  char pad[0x12];
  unsigned char formType;
};
class TESObjectREFR : public TESForm {
public:
  char pad2[0x100 - 0x20];
  ExtraDataList *pExtraList;
};
class Actor : public TESObjectREFR {
public:
  TESNPC *GetNPC() const throw();
  TESActorBase *GetActorBase() const throw();
  void UpdateCachedFactionData() throw();
};

class Script {
public:
  static bool RemoveFromAllFactionsFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                            TESObjectREFR *apRefObject, TESObjectREFR *apContainer,
                                            Script *apScript, ScriptLocals *apScriptLocals,
                                            float &afReturnValue, unsigned int &auiOffset);
};

// src: PC_PDB_2019 0x140509ab0
bool Script::RemoveFromAllFactionsFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                           TESObjectREFR *apRefObject, TESObjectREFR *apContainer,
                                           Script *apScript, ScriptLocals *apScriptLocals,
                                           float &afReturnValue, unsigned int &auiOffset) {
  if (apRefObject) {
    Actor *pActor = apRefObject->formType == 0x41 ? static_cast<Actor *>(apRefObject) : 0;
    if (pActor) {
      pActor->AddChange(0x80000000);
      TESNPC *pNPC = pActor->GetNPC();
      if (pNPC && pNPC->actorData.GetUnique() && !pNPC->actorData.GetUsesLeveledTemplate(0xffffffff)) {
        TESActorBase *pBase = pActor->GetActorBase();
        FactionArray myfactionsA;
        FUN_140148010(myfactionsA, pBase->actorData.FactionsA);
        for (TESFaction *pFaction : myfactionsA)
          pNPC->actorData.SetFactionRank(pFaction, -1);
      } else {
        ExtraFactionChanges *pChanges =
            static_cast<ExtraFactionChanges *>(GetFactionChangesExtraData(pActor->pExtraList));
        if (!pChanges) {
          pActor->pExtraList->AddFactionChangesExtra();
          pChanges = static_cast<ExtraFactionChanges *>(GetFactionChangesExtraData(pActor->pExtraList));
        }
        pChanges->ExpelFromAllFactions(pActor->GetActorBase());
      }
      pActor->UpdateCachedFactionData();
    }
  }
  return true;
}
}   // namespace f4m_140509ab0

// @f4 0x140509ca0
namespace f4m_140509ca0 {
struct CallFrame140509ca0 { uintptr_t storage[14]; };
void FUN_14072a7d0(CallFrame140509ca0* control, const void* input);
uintptr_t FUN_1404d1550(CallFrame140509ca0* control, uint32_t flags, uint32_t mode, void* extra);

uintptr_t FUN_140509ca0(void*, void*, const void* input, void*, void*, void*, void* extra)
{
    CallFrame140509ca0 control;
    FUN_14072a7d0(&control, input);
    return FUN_1404d1550(&control, 0, 0, extra);
}
}   // namespace f4m_140509ca0

// @f4 0x140509ce0
namespace f4m_140509ce0 {
// src: F03 script command ABI; target base-form type0x20 flag8 update.
struct BaseFormView{void* field0;void* field8;void* field10;unsigned short field18;unsigned char formType,field1b;unsigned field1c;void* field20;void* field28;void* field30;void* field38;void* field40;void* field48;void* field50;void* field58;void* field60;void* field68;void* field70;void* field78;void* field80;void* field88;void* field90;void* field98;void* fielda0;void* fielda8;void* fieldb0;void* fieldb8;void* fieldc0;void* fieldc8;void* fieldd0;void* fieldd8;void* fielde0;void* fielde8;void* fieldf0;void* fieldf8;void* field100;void* field108;void* field110;void* field118;void* field120;void* field128;unsigned char flags;};
struct ReferenceView{void* field0;void* field8;void* field10;void* field18;void* field20;void* field28;void* field30;void* field38;void* field40;void* field48;void* field50;void* field58;void* field60;void* field68;void* field70;void* field78;void* field80;void* field88;void* field90;void* field98;void* fielda0;void* fielda8;void* fieldb0;void* fieldb8;void* fieldc0;void* fieldc8;void* fieldd0;void* fieldd8;BaseFormView* base;};
extern bool FUN_1404e37d0(void*,void*,unsigned*,ReferenceView*,void*,void*,void*,...);extern void* DAT_145aa4388;void FUN_140ea4b10(void*,void*);
bool FUN_140509ce0(void* params,void* data,ReferenceView* object,void* containing,void* script,void* events,double* result,unsigned* offset){unsigned value=0;if(!FUN_1404e37d0(params,data,offset,object,containing,script,events,&value))return false;if(object){BaseFormView* form=object->base;if(form && form->formType==0x20){if(value)form->flags|=8;else form->flags&=~8;FUN_140ea4b10(DAT_145aa4388,DAT_145aa4388);}}return true;}
}   // namespace f4m_140509ce0

// @f4 0x140509d80
namespace f4m_140509d80 {
class TESObjectREFR;
class Script;
class TESQuestStage;
class QueuedPromoteQuestTask;

// src: PDB 1.10.155
template <class T>
struct NiPointer
{
    T* m_pObject;
};

extern void FUN_141b0f2e0(void* apCbuffer, void* apBlock, bool abAligned);  // MemoryManager::Deallocate
extern void FUN_141b0f450(void* apCbuffer, unsigned int* apuiInitFence);    // MemoryManager::UpdateInitState

// ConsoleLog singleton.
extern void* DAT_1458e0ae0;

// Per-thread switch that mirrors script output to the console.
extern __declspec(thread) char DAT_146a8c830;

extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

// src: PDB 1.10.155
struct QUEST_DATA
{
    float fQuestDelayTime;
    unsigned short usFlags;
    unsigned char ucPriority;
    unsigned char ucQuestType;
};

// BSTArray<TESQuestStage*, BSTArrayHeapAllocator>  // src: PDB 1.10.155
template <class T, class Allocator>
class QuestStageArray : public Allocator, public BSTArrayBase
{
public:
    T* begin() const
    {
        T* p = nullptr;
        if (size != 0)
            p = (T*)data;
        return p;
    }

    T* end() const
    {
        T* p = nullptr;
        if (size != 0)
            p = (T*)data + size;
        return p;
    }
};

// src: PDB 1.10.155, fields placed at the offsets the disassembly reads
class TESQuest : public TESForm
{
public:
    unsigned char pad_0020[0xd0];
    QUEST_DATA data;                                                    // 0xf0
    unsigned int uiEventID;                                             // 0xf8
    QuestStageArray<TESQuestStage*, BSTArrayHeapAllocator> m_listStages;   // 0x100
    unsigned char pad_0118[0x1b8];
    NiPointer<QueuedPromoteQuestTask> spPromoteTask;                    // 0x2d0
};

// The dynamic string the script functions build their console lines in.
// src: PDB 1.10.155
struct BSStringT
{
    char* pString;
    unsigned short sLen;
    unsigned short sMaxLen;

    BSStringT() : pString(nullptr), sLen(0), sMaxLen(0) {}

    // Hands the buffer back to the game's memory manager.
    void Release()
    {
        char* pText = pString;
        if (pText != nullptr)
        {
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(DAT_1438cc980, pText, false);
        }
    }
};

// Capture block of the callable that prints one stage and its log entries.
struct QuestStagePrinter
{
    BSStringT* pLine;
    char* pBuffer;
    TESQuest* pQuest;
};

extern const char DAT_142c4bb83[];
extern const char DAT_142c9b408[];   // "Quest: %s - Running - Current Stage: %u"
extern const char DAT_142c9b430[];   // "Quest: %s - Stopped"

extern bool FUN_1404e37d0(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams,
    unsigned int& auiOffset, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript,
    ScriptLocals* apScriptLocals, TESQuest** appQuest);                 // Script::ParseParameters
extern void FUN_14006e490(BSStringT* apString, const char* apFormat, ...);  // BSStringT::SPrintF
extern unsigned int FUN_1405d76d0(TESQuest* apQuest);                   // TESQuest::GetCurrentStage
// Q14: noalias models the same-TU lambda body's non-aliasing of pquest->m_listStages.
extern __declspec(noalias) int FUN_140513190(QuestStagePrinter* apPrinter, TESQuestStage* apStage);
extern void FUN_141262e90(void* apLog, const char* apText);             // ConsoleLog::PrintLine

class Script
{
public:
    static bool ShowQuestStagesFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams,
        TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals,
        float& afReturnValue, unsigned int& auiOffset);
};

// src: PC_PDB_2019 0x140509d80
bool Script::ShowQuestStagesFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams,
    TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals,
    float& afReturnValue, unsigned int& auiOffset)
{
    TESQuest* pquest = nullptr;
    if (!FUN_1404e37d0(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript,
            apScriptLocals, &pquest))
    {
        return false;
    }

    BSStringT line;
    if (DAT_146a8c830 != 0 && pquest != nullptr)
    {
        if (((unsigned char)pquest->data.usFlags & 1) == 0 || ((unsigned char)(pquest->data.usFlags >> 7) & 1) != 0
            || pquest->spPromoteTask.m_pObject != nullptr)
        {
            FUN_14006e490(&line, DAT_142c9b430, pquest->GetFormEditorID());
        }
        else
        {
            unsigned int uiCurrentStage = FUN_1405d76d0(pquest);
            FUN_14006e490(&line, DAT_142c9b408, pquest->GetFormEditorID(), uiCurrentStage);
        }

        const char* pText = line.pString != nullptr ? line.pString : DAT_142c4bb83;
        FUN_141262e90(DAT_1458e0ae0, pText);

        char buf[260];
        QuestStagePrinter printer;
        printer.pLine = &line;
        printer.pBuffer = buf;
        printer.pQuest = pquest;

        QuestStageArray<TESQuestStage*, BSTArrayHeapAllocator>& stages = pquest->m_listStages;
        TESQuestStage** pStage = stages.begin();
        TESQuestStage** pStageEnd = stages.end();
        for (; pStage != pStageEnd; ++pStage)
        {
            if (FUN_140513190(&printer, *pStage) != 1)
                break;
        }

        line.Release();
    }

    return true;
}
}   // namespace f4m_140509d80

// @f4 0x140509f50
namespace f4m_140509f50 {
// Always true (a trivial override).
bool FUN_140509f50()
{
    return true;
}
}   // namespace f4m_140509f50

// @f4 0x140509f60
namespace f4m_140509f60 {
// Always true (a trivial override).
bool FUN_140509f60()
{
    return true;
}
}   // namespace f4m_140509f60
