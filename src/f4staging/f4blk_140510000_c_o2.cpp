// src/f4staging/f4blk_140510000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSExtraData.h"
#include "Actor.h"
#include "TESObjectREFR.h"
#include "TESForm.h"
#include <float.h>
#include <intrin.h>
#include "NiRefObject.h"
#include "BSFixedString.h"
#include "BSSpinLock.h"
#include "BSTArray.h"

// @f4 0x14051c3e0
namespace f4m_14051c3e0 {
// Always true (a trivial override).
bool FUN_14051c3e0()
{
    return true;
}
}   // namespace f4m_14051c3e0

// @f4 0x14051c3f0
namespace f4m_14051c3f0 {
// Always true (a trivial override).
bool FUN_14051c3f0()
{
    return true;
}
}   // namespace f4m_14051c3f0

// @f4 0x14051c400
namespace f4m_14051c400 {
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

void FUN_140dae490(Actor* actor, TESObjectREFR* target, float radius, bool unk);  // starts pathing to the target
void FUN_140daeda0(Actor* actor, float unk);                                       // stops forced pathing

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool FUN_1404e37d0(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// src: STRING "PathToRef" (short name "PTR", help "Force actor to path to reference.", reference function), opcode
// 0x1ff; this is the command's execute function, named the way the modding community names command handlers
// (Cmd_<command>_Execute).
// Makes the calling actor path to the target reference, or stops it when no target is given.
bool Cmd_PathToRef_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams, TESObjectREFR* refObject,
                           TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals, float& result,
                           uint32_t& offset)
{
    TESObjectREFR* target = NULL;
    if (!FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &target)) {
        return false;
    }
    Actor* actor = refObject->cFormType == 0x41 ? static_cast<Actor*>(refObject) : NULL;
    if (actor) {
        if (target) {
            FUN_140dae490(static_cast<Actor*>(refObject), target, -1.0f, false);
        } else {
            FUN_140daeda0(static_cast<Actor*>(refObject), 3.0f);
        }
    }
    return true;
}
}   // namespace f4m_14051c400

// @f4 0x14051c4b0
namespace f4m_14051c4b0 {
// Always true (a trivial override).
bool FUN_14051c4b0()
{
    return true;
}
}   // namespace f4m_14051c4b0

// @f4 0x14051c4c0
namespace f4m_14051c4c0 {
struct FacingPoint {
  float x, y, z;
  FacingPoint() {}
  FacingPoint(const FacingPoint &p) : x(p.x), y(p.y), z(p.z) {}
};
struct FacingReference {
  char formFields[0x1a];
  unsigned char type;
  char objectFields[0xb5];
  FacingPoint position;
  char actorFields[0x54];
  unsigned movementFlags;
  bool isMoving() const {
    unsigned state = (movementFlags >> 14) & 7;
    return state != 0 && state != 5;
  }
};
struct FacingRequest {
  unsigned mode;
  FacingPoint position;
  float roll;
  float yaw, pitch;
  FacingRequest(unsigned state, const FacingPoint &pos, float h, float v)
      : mode(state), position(pos), roll(0.f), yaw(h), pitch(v) {}
};
struct FacingInterface {
  virtual void reserved0() = 0;
  virtual void reserved1() = 0;
  virtual void apply(const FacingRequest &request) = 0;
};
struct MovementController {
  virtual ~MovementController();
  virtual void reserved1() = 0;
  virtual void reserved2() = 0;
  virtual FacingInterface *query(const void *) = 0;
  long references;
};
struct MovementOwner {
  MovementController *ptr;
  MovementOwner(const MovementOwner &other) : ptr(0) {
    if (other.ptr) {
      ptr = other.ptr;
      _InterlockedIncrement(&other.ptr->references);
    }
  }
  MovementController *get() const { return ptr; }
  void release() {
    if (ptr && _InterlockedDecrement(&ptr->references) == 0)
      delete ptr;
  }
};
extern MovementOwner *FUN_140dadbf0(FacingReference *);
extern bool FUN_1404e37d0(void *, void *, void *, FacingReference *, void *,
                          void *, void *, ...);
extern void *DAT_1458e0ae0;
extern void FUN_141262e90(void *, const char *, ...);
extern const char DAT_142c9efc8[], DAT_142c9f008[];
extern char DAT_146594888;
extern FacingPoint DAT_1438487e0;
extern float DAT_1436f1084;
// src: SetFaceTarget console diagnostics
bool SetFaceTarget_Execute(void *params, void *data, FacingReference *self,
                           void *containing, void *script, void *locals,
                           double *result, void *offset) {
  FacingReference *target = 0;
  FacingReference *actor = self->type == 65 ? self : 0;
  if (actor) {
    float yaw = 0, pitch = 0;
    if (FUN_1404e37d0(params, data, offset, self, containing, script, locals,
                      &target, &yaw, &pitch)) {
      MovementOwner owned(*FUN_140dadbf0(self));
      MovementController *controller = owned.get();
      if (controller) {
        FacingInterface *facing = controller->query(&DAT_146594888);
        if (facing) {
          if (target) {
            FacingRequest request(self->isMoving() ? 3u : 2u, target->position,
                                  yaw * DAT_1436f1084, pitch * DAT_1436f1084);
            facing->apply(request);
          } else {
            FacingRequest request(0, DAT_1438487e0, FLT_MAX, FLT_MAX);
            facing->apply(request);
          }
        } else
          FUN_141262e90(DAT_1458e0ae0, DAT_142c9efc8);
        owned.release();
      } else
        FUN_141262e90(DAT_1458e0ae0, DAT_142c9f008);
    } else
      FUN_141262e90(DAT_1458e0ae0,
                    "SetFaceTarget - Could not parse parameters");
  } else
    FUN_141262e90(DAT_1458e0ae0, "SetFaceTarget - Must be called on an actor");
  return true;
}
}   // namespace f4m_14051c4c0

// @f4 0x14051c6f0
namespace f4m_14051c6f0 {
struct SCRIPT_PARAMETER;
class ScriptLocals;
class TESObjectCELL;
class NiNode;
class NiTimeController;
struct NiExtraDataContainer;

class NiAVObject : public NiRefObject {
public:
    BSFixedString m_kName;
    NiTimeController* m_spControllers;
    NiExtraDataContainer* pExtra;
    NiNode* m_pkParent;
};
class NiNode : public NiAVObject {};

template<class T> class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {};
template<class Event> class BSTEventSink {
public:
    virtual ~BSTEventSink();
};
template<class Event> struct BSTEventSource {
    BSSpinLock mLock;
    BSTArray<BSTEventSink<Event>*> pSinksA, pPendingRegistersA, pPendingUnregistersA;
    unsigned char cNotifying;
};
struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
namespace BGSInventoryListEvent { struct Event; }
namespace ActorValueEvents { struct ActorValueChangedEvent; }
class IAnimationGraphManagerHolder { public: virtual ~IAnimationGraphManagerHolder(); };
class IKeywordFormBase { public: virtual ~IKeywordFormBase(); };
class ActorValueOwner { public: virtual ~ActorValueOwner(); };
class BSHandleRefObject : public NiRefObject {};
template<unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
    unsigned value;
};
template<class T, class Base> class BSPointerHandle : public Base {
public:
    BSPointerHandle(unsigned id) { value = id; }
    BSPointerHandle(const BSPointerHandle& handle) { value = handle.value; }
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,5> > RefHandle;
class TESObjectREFR : public TESForm, public BSHandleRefObject,
    public BSTEventSink<BSActiveGraphIfInactiveEvent>, public BSTEventSink<BSAnimationGraphEvent>,
    public BSTEventSink<BGSInventoryListEvent::Event>, public IAnimationGraphManagerHolder,
    public IKeywordFormBase, public ActorValueOwner, public BSTEventSource<ActorValueEvents::ActorValueChangedEvent> {
public:
    TESObjectCELL* pParentCell;
    static bool IsReferenceFormType(ENUM_FORM_ID aeFormType) {
        return aeFormType >= 64 && aeFormType <= 73;
    }
    RefHandle GetHandle();
};

class ExtraDataList {
public:
    BSExtraData* GetByType(unsigned char);
};
struct CombinedEntry {
    unsigned key, value;
    CombinedEntry* next;
};
struct ScatterTableLayout {
    struct Traits {} traits;
    struct Kernel {
        struct HashPolicy {} policy;
        unsigned uiSize, uiFree, uiLastFree;
        CombinedEntry* pTerminator;
    } kernel;
    struct HeapAllocator {
        struct Policy {} policy;
        CombinedEntry* pEntries;
    } allocator;
};
class ExtraCombinedRefs : public BSExtraData {
public:
    ScatterTableLayout CombinedRefIDMap;
};
struct LOADED_CELL_DATA {
    ScatterTableLayout EmittanceSourceRefMap, EmittanceLightRefMap, MultiboundRefMap, RefMultiboundMap;
    BSTArray<NiNode*> PreCombinedA;
};
class TESFullName : public BaseFormComponent {
public:
    BSFixedString strFullName;
};
class TESObjectCELL : public TESForm, public TESFullName {
public:
    BSSpinLock GrassCreateLock, GrassTaskLock;
    unsigned short sCellFlags, sCellGameFlags;
    unsigned char cCellState;
    bool bAutoWaterLoaded, bCellDetached;
    ExtraDataList* spExtraList;
    void* pCellData;
    void* pCellLand;
    float fWaterHeight;
    void* pNavMeshes;
    BSTArray<TESObjectREFR*> ReferencesA;
    void* spAutoWater;
    ScatterTableLayout WaterSet;
    BSSpinLock kSpinLock;
    void* pWorldSpace;
    LOADED_CELL_DATA* pLoadedData;
    bool IsCombinedObjectRef(const TESObjectREFR&) const;
    bool HasAttachedCombinedObjects() const;
};
class Script : public TESForm {
public:
    static bool PickRefByIDFunction(const SCRIPT_PARAMETER*, const char*, TESObjectREFR*, TESObjectREFR*,
                                    Script*, ScriptLocals*, float&, unsigned&);
    static bool ParseParameters(const SCRIPT_PARAMETER*, const char*, unsigned&, TESObjectREFR*, TESObjectREFR*,
                                Script*, ScriptLocals*, ...);
};
class Console {
public:
    static void SetTargetREFR(RefHandle);
    static void SetTargetNonRef3D(NiAVObject*);
};
class ConsoleLog {
public:
    void PrintLine(const char*, ...);
};
namespace BSCRC32 { void GenerateCRC(unsigned&, unsigned, unsigned); }
int BSsprintf(char*, size_t, const char*, ...);
struct FindCombinedNode {
    char (&key)[13];
    NiNode*& found;
};
extern "C" {
    extern __declspec(thread) TESObjectREFR* DAT_146a8c878;
    extern unsigned DAT_1438cce04;
    extern NiAVObject* DAT_145adb4a0;
    extern const char DAT_142c9de40[], DAT_142c9ddf0[], DAT_142c9de30[];
    extern ConsoleLog* DAT_1458e0ae0;
    void FUN_1404e4400(const unsigned&, float&);
    void FUN_14053e230(BSTArray<NiNode*>*, const FindCombinedNode&);
}

// src: PC_PDB_2019 0x14051c6f0
bool Script::PickRefByIDFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams,
    TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript,
    ScriptLocals* apScriptLocals, float& afReturnValue, unsigned& auiOffset)
{
    TESObjectREFR* ppickref = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer,
                         apScript, apScriptLocals, &ppickref))
        return false;

    if (!ppickref) {
        DAT_146a8c878 = 0;
        Console::SetTargetREFR(RefHandle(DAT_1438cce04));
        NiAVObject* previous = DAT_145adb4a0;
        if (previous) {
            DAT_145adb4a0 = 0;
            previous->DecRefCount();
        }
    } else if (TESObjectREFR::IsReferenceFormType(static_cast<ENUM_FORM_ID>(ppickref->cFormType))) {
        DAT_146a8c878 = ppickref;
        Console::SetTargetREFR(ppickref->GetHandle());
        unsigned refID = ppickref->iFormID;
        FUN_1404e4400(refID, afReturnValue);
        TESObjectCELL* cell = ppickref->pParentCell;
        if (cell && cell->IsCombinedObjectRef(*ppickref)) {
            ExtraCombinedRefs* extra = static_cast<ExtraCombinedRefs*>(cell->spExtraList->GetByType(197));
            const CombinedEntry* match = 0;
            if (extra) {
                unsigned key = ppickref->iFormID;
                unsigned hash;
                BSCRC32::GenerateCRC(hash, key, 0);
                const ScatterTableLayout& map = extra->CombinedRefIDMap;
                if (map.allocator.pEntries) {
                    CombinedEntry* entry = &map.allocator.pEntries[hash & (map.kernel.uiSize - 1)];
                    if (entry && entry->next) {
                        do {
                            if (entry->key == key)
                                break;
                            entry = entry->next;
                            if (!entry)
                                break;
                            if (entry == map.kernel.pTerminator)
                                entry = 0;
                        } while (entry);
                        match = entry;
                    }
                }
            }
            unsigned combinedID = match ? match->value : 0;
            if (combinedID) {
                DAT_1458e0ae0->PrintLine(DAT_142c9ddf0,
                                          ppickref->iFormID, combinedID);
                if (cell->HasAttachedCombinedObjects()) {
                    char pkeystring[13];
                    BSsprintf(pkeystring, sizeof(pkeystring), DAT_142c9de30, combinedID);
                    NiNode* pfound = 0;
                    FindCombinedNode find = {pkeystring, pfound};
                    if (cell->pLoadedData)
                        FUN_14053e230(&cell->pLoadedData->PreCombinedA, find);
                    if (pfound) {
                        pfound = pfound->m_pkParent ? pfound->m_pkParent : pfound;
                        Console::SetTargetNonRef3D(pfound);
                    }
                }
            } else {
                DAT_1458e0ae0->PrintLine(DAT_142c9de40, ppickref->iFormID);
            }
        }
    }
    return true;
}
}   // namespace f4m_14051c6f0

// @f4 0x14051c9b0
namespace f4m_14051c9b0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    int m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0x14];
    int m14; // +0x14
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void* vf58();
    uint8_t pad8[0xc];
    int m14; // +0x14
    uint8_t pad18[0x8];
    unsigned char m20; // +0x20
};

struct Object4
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};


extern __declspec(thread) unsigned char DAT_146a8c830;
extern __declspec(thread) void* DAT_146a8c878;
extern int DAT_1459da0d0;
extern unsigned char DAT_1438cce04[];
extern void* DAT_1458e0ae0;
extern void* DAT_1459da0c0;
void* FUN_14000ac90(void*, void*);
void* FUN_140411410(void*, void*);
void* FUN_1404e4400(void*, void*);
void* FUN_14125bb30(void*);
void* FUN_141262e90(void*, const char*, void*, int);

bool FUN_14051c9b0(void* apParameters, void* apCompiledParams, void* apRefObject, void* apContainer, void* apScript, void* apScriptLocals, void* afReturnValue)
{
    int tmp;
    void* tmp2;
    unsigned char tmp3[4];
    int tmp4;
    Object* value2;
    if (DAT_1459da0d0 != 0)
    {
        value2 = (Object*)((uint8_t*)DAT_1459da0c0 + ((unsigned __int64)(unsigned int)(DAT_1459da0d0 - 1)) * 4);
    }
    else
    {
        value2 = (Object*)DAT_1438cce04;
    }
    tmp = value2->m0;
    tmp2 = 0;
    FUN_14000ac90(&tmp, &tmp2);
    Object3* value9 = (Object3*)tmp2;
    if (tmp2 != 0)
    {
        DAT_146a8c878 = tmp2;
        Object2* value5 = (Object2*)tmp2;
        void* result2 = FUN_140411410(tmp2, tmp3);
        FUN_14125bb30(result2);
        tmp4 = value5->m14;
        FUN_1404e4400(&tmp4, afReturnValue);
        value9 = (Object3*)value5;
    }
    int value15 = 0;
    if (DAT_146a8c830 != 0)
    {
        void* value12;
        int value13;
        if (value9 != 0)
        {
            int value10 = value9->m14;
            void* result5 = value9->vf58();
            value12 = result5;
            value13 = value10;
        }
        else
        {
            value12 = "Not Found";
            value13 = 0;
        }
        FUN_141262e90(DAT_1458e0ae0, "PickLastRef: %s (%08X)", value12, value13);
        value15 = value13;
    }
    if (value9 != 0)
    {
        Object4* sub = (Object4*)&value9->m20;
        long result7 = _InterlockedExchangeAdd((long*)&sub->m8, -1);
        if (((result7 - 1) & 0x3ff) == 0)
        {
            sub->vf1();
        }
    }
    return true;
}
}   // namespace f4m_14051c9b0
