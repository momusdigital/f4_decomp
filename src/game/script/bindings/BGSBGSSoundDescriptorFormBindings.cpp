// Functions of game/script/bindings/BGSBGSSoundDescriptorFormBindings in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include <stdint.h>
#include "NiPoint3.h"
#include <stddef.h>
#include <utility>
#include <new>
#include "TESForm.h"
#include "BSFixedString.h"
#include "hkPlanarPrelude.h"
#include "shared/ManagedObject.h"
#include "shared/Sink.h"
#include "NiAVObject.h"
#include "Setting.h"

// @f4 0x14144d420  bsmain/BSModelDB.h:365
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* BGSBGSSoundDescriptorFormBindings_lambda_3763db3e_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}

// @f4 0x14144d440  bsmain/BSModelDB.h:365
// An intrusive handle whose first word holds the controlled object, or null when empty.
struct RefHandle {
    void* object;
};

struct HandleOwner {
    RefHandle* pending;   // offset 0
    RefHandle* current;   // offset 8
};

// BSTSmartPointerPrivate::IfHelperDummy — the error callback installed in handles.  src: string in executable
void BSTSmartPointerPrivate_IfHelperDummy();

typedef void (*NotifyFn)();

bool BGSBGSSoundDescriptorFormBindings_lambda_3763db3e_operator_call(HandleOwner* owner, RefHandle* other)
{
    NotifyFn otherFn = &BSTSmartPointerPrivate_IfHelperDummy;
    NotifyFn pendingFn = otherFn;
    if (!owner->pending->object)
        pendingFn = nullptr;
    if (!other->object)
        otherFn = nullptr;
    if (otherFn == pendingFn)
        owner->current->object = other;
    return owner->current->object == nullptr;
}

// @f4 0x14144d620  game/script/bindings/BGSBGSSoundDescriptorFormBindings.cpp:67
namespace ns_GameScript_latentMem_Sound_PlayAndWait {
// src: PC_PDB_2019 0x14144d620

class BSFixedString {
public:
    BSFixedString() throw();
    ~BSFixedString() throw();

    void* data;
};

class BGSSoundDescriptorForm;

class BSISoundDescriptor {
public:
    struct ExtraResolutionData;

    virtual void d00();
    uint8_t unk_0008[0x18];
};

class TESObjectREFR {
public:
    virtual void v000();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void v005();
    virtual void v006();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange();
    virtual void RemoveChange();
    virtual void FindInFileFast();
    virtual void CheckSaveGame();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void InitItemImpl();
    virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType();
    virtual void GetFormDetailedString();
    virtual void GetKnown();
    virtual void GetRandomAnim();
    virtual void GetPlayable();
    virtual void IsHeadingMarker();
    virtual void IsHeadtrackMarker();
    virtual void GetDangerous();
    virtual void QHasCurrents();
    virtual void GetObstacle();
    virtual void QIsLODLandObject();
    virtual void GetOnLocalMap();
    virtual void GetMustUpdate();
    virtual void SetOnLocalMap();
    virtual void GetIgnoredBySandbox();
    virtual void SetDelete();
    virtual void SetAltered();
    virtual void SaveObjectBound();
    virtual void LoadObjectBound();
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform();
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void v050();
    virtual void v051();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual void GetFormEditorID();
    virtual void SetFormEditorID();
    virtual void IsParentForm();
    virtual void IsParentFormTree();
    virtual void IsFormTypeChild();
    virtual void LoopingActivate();
    virtual void Activate();
    virtual void SetFormID();
    virtual void GetObjectTypeName();
    virtual void QAvailableInGame();
    virtual void GetObjectTemplate();
    virtual void GetPreviewTransform();
    virtual void GetSoundTagComponent();
    virtual void GetFilledSlots();
    virtual void GetFilledSlotsImpl();
    virtual void GetDesirability();
    virtual void Predestroy();
    virtual void PreModelLoaderQueueing();
    virtual void v076();
    virtual void v077();
    virtual void IsTalking();
    virtual void ForceEditorLocation();
    virtual void Update3DPosition();
    virtual void UpdateSoundCallBack();
    virtual void SetDialoguewithPlayer();
    virtual void AddDynamicIdleCRC();
    virtual void GetPreviousDynamicIdleCRCS();
    virtual void GetFullLODRef();
    virtual void SetFullLODRef();
    virtual void GetSequencer();
    virtual void QCanUpdateSync();
    virtual void GetAllowPromoteToPersistent();
    virtual void DoesFloat();
    virtual void CheckForCurrentAliasPackage();
    virtual void GetCurrentScene();
    virtual void SetCurrentScene();
    virtual void UpdateInDialogue();
    virtual void GetExclusiveBranch();
    virtual void SetExclusiveBranch();
    virtual void StopCurrentDialogue();
    virtual void FadeCurrentDialogue();
    virtual void PauseCurrentDialogue();
    virtual void ResumeCurrentDialogue();
    virtual void SetActorCause();
    virtual void GetActorCause();
    virtual void GetActorWidthOrRefDiameter();
    virtual void GetActorHeightOrRefBound();
    virtual void GetStartingAngle();
    virtual void GetStartingLocation();
    virtual void SetStartingPosition();
    virtual void UpdateRefLight();
    virtual void RemoveItem();
    virtual void AddWornOutfitImpl();
    virtual void AddWornItem();
    virtual void v112();
    virtual void v113();
    virtual void SetEquipStateLocked();
    virtual void SendContainerChangedEvent();
    virtual void UnequipArmorFromSlot();
    virtual void RemoveAllObjectsWorn();
    virtual void PostRemoveWornObject();
    virtual void Set3DUpdateFlag();
    virtual void ClearAll3DUpdateFlags();
    virtual void AdjustItemWeight();
    virtual void AddObjecttoContainer();
    virtual void GetLookingAtLocation();
    virtual void GetMagicCaster();
    virtual void GetMagicTarget();
    virtual void IsChild();
    virtual void GetTemplateActorBase();
    virtual void SetTemplateActorBase();
    virtual void GetFaceNodeSkinned();
    virtual void GetFaceNode();
    virtual void ClampToGround();
    virtual void DetachHavok();
    virtual void InitHavok();
    virtual void Load3D();
    virtual void Release3DRelatedData();
    virtual void Set3D();
    virtual void ShouldBackgroundClone();
    virtual void IsReadyForAttach();
    virtual void v139();
    virtual NiAVObject* Get3D() const;

    uint8_t unk_0008[0xc8];
    NiPoint3 location;
};

class BSSoundHandle {
public:
    BSSoundHandle() : soundID(0xffffffff), assumeSuccess(false), state(0) {}

    void SetObjectToFollow(NiAVObject* object) throw();
    bool Play() throw();

    uint32_t soundID;
    bool assumeSuccess;
    int8_t state;
};

class TESFormBase {
public:
    virtual void f00();
    uint8_t unk_0008[0x18];
};

class BGSSoundDescriptorForm : public TESFormBase, public BSISoundDescriptor {
public:
    uint8_t unk_0050[8];
};

class BSAudioManager {
public:
    float GetListenerDistance(const NiPoint3& position) const throw();
    bool GetSoundHandle(BSSoundHandle& handle, const BSISoundDescriptor& descriptor, float distance, unsigned int flags, BSISoundDescriptor::ExtraResolutionData* extra) throw();
};

namespace TESAudio {
bool SoundDistanceTest(const BGSSoundDescriptorForm& descriptor, const TESObjectREFR& source, const NiPoint3* position) throw();
}

namespace BSScript {

class ICachedErrorMessage {
public:
    ICachedErrorMessage() throw();
    virtual ~ICachedErrorMessage() throw();
};

namespace Internal {

template <class T>
class CachedErrorMessageImpl : public ICachedErrorMessage {
public:
    CachedErrorMessageImpl(T a_message) : message(a_message) {}

    T message;
    BSFixedString string;
};

}  // namespace Internal

namespace ErrorLogger {
enum Severity {
    kInfo,
    kWarning,
    kError,
    kFatal
};
}  // namespace ErrorLogger

enum Type {
    kType_None,
    kType_Object,
    kType_String,
    kType_Int,
    kType_Float,
    kType_Bool
};

class TypeInfo {
public:
    enum RawType {
        kNone,
        kObject,
        kString,
        kInt,
        kFloat,
        kBool
    };

    explicit TypeInfo(Type code) { raw = 0; value.type = code; }

    RawType GetRawType() const throw();

    union {
        uint64_t raw;
        struct {
            uint32_t type;
            uint32_t reserved;
        } value;
    };
};

class Variable {
public:
    Variable() : type(kType_None) { data = 0; }
    ~Variable() throw() { Cleanup(); }

    TypeInfo type;
    uint64_t data;

private:
    void Cleanup() throw();
};

class IVirtualMachine {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void SetReturn(unsigned int stackId, const Variable& value);
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void ReportError(const ICachedErrorMessage& message, unsigned int stackId, ErrorLogger::Severity severity);

    template <class T>
    void PostErrorToLogger(T& message, unsigned int stackId, ErrorLogger::Severity severity) const throw();
};

}  // namespace BSScript

namespace GameScript {
class SoundCallbackMgr {
public:
    bool WaitForSoundFinished(BSSoundHandle& handle, unsigned int stackId, BSScript::IVirtualMachine* vm) throw();
};
}

extern uint8_t GameScript_mem_Sound_Play_data;
extern GameScript::SoundCallbackMgr* BSTSingletonSDMBase_pinstanceS_SoundCallbackMgr;
BSAudioManager* BSAudioManager_QInstance() throw();

namespace GameScript {
namespace {
bool latentMem_Sound_PlayAndWait(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, BGSSoundDescriptorForm* apSelf, TESObjectREFR* source) throw()
{
    if (source) {
        NiAVObject* object3D = source->Get3D();
        if (object3D) {
            if (GameScript_mem_Sound_Play_data && TESAudio::SoundDistanceTest(*apSelf, *source, 0)) {
                BSSoundHandle handle;
                float distance = BSAudioManager_QInstance()->GetListenerDistance(source->location);
                BSAudioManager_QInstance()->GetSoundHandle(handle, *apSelf, distance, 0x11, 0);
                handle.SetObjectToFollow(object3D);
                if (BSTSingletonSDMBase_pinstanceS_SoundCallbackMgr->WaitForSoundFinished(handle, auiStackID, apVM)) {
                    handle.Play();
                    return true;
                }
                apVM->PostErrorToLogger("Failed to set up sound callback", auiStackID, BSScript::ErrorLogger::kError);
            }
        } else {
            apVM->PostErrorToLogger("Object reference has no 3D", auiStackID, BSScript::ErrorLogger::kError);
        }
    } else {
        BSScript::Internal::CachedErrorMessageImpl<const char*> error("Cannot play a sound from a None object");
        apVM->ReportError(error, auiStackID, BSScript::ErrorLogger::kError);
    }
    {
        BSScript::Variable result;
        result.type = BSScript::TypeInfo(BSScript::kType_Bool);
        if (result.type.GetRawType() == BSScript::TypeInfo::kBool) {
            result.data = 0;
        }
        apVM->SetReturn(auiStackID, result);
    }
    return true;
}
}
}
}   // namespace ns_GameScript_latentMem_Sound_PlayAndWait

// @f4 0x14144d810  game/script/bindings/BGSBGSSoundDescriptorFormBindings.cpp:109
namespace ns_GameScript_st_Sound_StopInstance {
namespace BSScript {
class IVirtualMachine;
}

struct BSSoundHandle {
    uint32_t id;
    uint8_t bAssumeSuccess;
    uint8_t field04_hi;
};

struct CachedErrorMessage {
    const void* const* vtable;
    const char* text;
};

extern const void* const BSScript_Internal_CachedErrorMessageImpl_char_vftable[];
extern const char str_Attempting_to_stop_an_invalid_sound_inst[];

void BSSoundHandle_Stop(BSSoundHandle* handle);
void BSFixedString_ctor(void* string);
void BSFixedString_dtor(void* string);
void BSScript_ICachedErrorMessage_ctor(CachedErrorMessage* error);
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessage* error);

namespace GameScript {
namespace {
// src: PC_PDB_2019 0x14144d810
void st_Sound_StopInstance(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, void*, unsigned int arg1)
{
    BSSoundHandle hsoundHandle;
    CachedErrorMessage error;
    void* message;

    if (arg1 != 0) {
        hsoundHandle.id = arg1;
        hsoundHandle.bAssumeSuccess = 0x0; hsoundHandle.field04_hi = 0x0;
        BSSoundHandle_Stop(&hsoundHandle);
        return;
    }

    BSScript_ICachedErrorMessage_ctor(&error);
    error.vtable = BSScript_Internal_CachedErrorMessageImpl_char_vftable;
    error.text = str_Attempting_to_stop_an_invalid_sound_inst;
    message = reinterpret_cast<uint8_t*>(&error) + 0x10;
    BSFixedString_ctor(message);
    reinterpret_cast<void(__fastcall**)(void*, CachedErrorMessage*, unsigned int, unsigned int)>(
        *reinterpret_cast<void***>(apVM))[0x1e0 / 8](apVM, &error, auiStackID, 2);
    BSFixedString_dtor(message);
    BSScript_ICachedErrorMessage_dtor(&error);
}
}
}
}   // namespace ns_GameScript_st_Sound_StopInstance

// @f4 0x14144d8b0  game/script/bindings/BGSBGSSoundDescriptorFormBindings.cpp:126
namespace ns_GameScript_st_Sound_SetInstanceVolume {
namespace BSScript {
class IVirtualMachine {
public:
    void** vtable;
    unsigned char pad08[8];
};
}

extern "C" {

bool BSSoundHandle_SetVolume(void* handle, float volume);
void BSScript_ICachedErrorMessage_ctor(void* error);
void BSScript_ICachedErrorMessage_dtor(void* error);
void BSFixedString_ctor(void** str);
void BSFixedString_dtor(void** str);

}

extern const void* const BSScript_Internal_CachedErrorMessageImpl_char_vftable[];
extern const char str_Attempting_to_set_the_volume_of_an_inval[];

namespace GameScript {
namespace {

struct SoundHandle {
    uint32_t handle;
    uint8_t pad04;
    uint8_t pad04_hi;
};

struct ErrorMessage {
    const void* const* vtable;
    const char* text;
    void* message;
};

// src: PC_PDB_2019 0x14144d8b0
void st_Sound_SetInstanceVolume(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, void*, unsigned int arg1, float arg2)
{
    unsigned int stackId = auiStackID;
    if (arg1 != 0) {
        SoundHandle hsoundHandle;
        hsoundHandle.handle = arg1;
        hsoundHandle.pad04 = 0x0; hsoundHandle.pad04_hi = 0x0;
        BSSoundHandle_SetVolume(&hsoundHandle, arg2);
        return;
    }

    ErrorMessage error;
    BSScript_ICachedErrorMessage_ctor(&error);
    error.vtable = BSScript_Internal_CachedErrorMessageImpl_char_vftable;
    error.text = str_Attempting_to_set_the_volume_of_an_inval;
    BSFixedString_ctor(&error.message);
    reinterpret_cast<void (*)(BSScript::IVirtualMachine*, ErrorMessage*, uint32_t, uint32_t)>(apVM->vtable[60])(apVM, &error, stackId, 2);
    BSFixedString_dtor(&error.message);
    BSScript_ICachedErrorMessage_dtor(&error);
}

}
}
}   // namespace ns_GameScript_st_Sound_SetInstanceVolume

// @f4 0x14144d960  game/script/bindings/BGSBGSSoundDescriptorFormBindings.cpp:141
struct Holder {
    Sink* sink;
};

// Reports entry 132 as "Sound".  src: STRING "Sound"
void GameScript_BindBGSSoundDescriptorFormTypeToScript(Holder* holder)
{
    holder->sink->Report(132, "Sound");
}

// @f4 0x14144d980  game/script/bindings/BGSBGSSoundDescriptorFormBindings.cpp:148
namespace ns_GameScript_BindBGSSoundDescriptorFormToScript {
class BGSSoundDescriptorForm;
class TESObjectREFR;
struct NativeFunctionBase;
struct NativeDispatch;
extern const NativeDispatch BSScript_NativeLatentFunction1_vftable_BGSSoundDescriptorForm, BSScript_NativeFunction1_vftable_StaticFunctionTag_uint_2, BSScript_NativeFunction2_vftable_uint_float;
extern void BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(NativeFunctionBase *, const char *, const char *,
                          bool, unsigned) throw();
struct PapyrusVM;
struct VMDispatch {
  void (*precedingMethods[27])();
  void (*bindNativeMethod)(PapyrusVM *, NativeFunctionBase *);
};
struct PapyrusVM {
  const VMDispatch *methods;
};

struct ParameterType {
  union TypeData {
    uintptr_t value;
    unsigned rawType;
  } data;

  ParameterType &operator=(const ParameterType &other) {
    data = other.data;
    return *this;
  }
  ParameterType() {}
  ParameterType(unsigned type) {
    data.value = 0;
    data.rawType = type;
  }
};
struct NativeParameter {
  const char *name;
  ParameterType type;
};

struct ParameterList {
  NativeParameter *entries;
  unsigned short parameterCount;
  unsigned short totalCount;
};

struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern __declspec(thread) int etMemContextS;
extern void MemoryManager_UpdateInitState(MemoryManager *, int *) throw();
extern void *MemoryManager_Allocate(MemoryManager *, size_t, size_t, bool) throw();

namespace BSScript {
struct StaticFunctionTag;
}
enum MemoryCategory { ScriptTypes = 18, NativeRegistration = 23 };

class MemoryContext {
  int previous;

public:
  MemoryContext(int category) : previous(etMemContextS) {
    etMemContextS = category;
  }
  void restore() const { etMemContextS = previous; }
};

struct NativeFunctionBase {
  const NativeDispatch *dispatch;
  unsigned references;
  const char *functionName;
  const char *objectName;
  const char *stateName;
  ParameterType result;
  ParameterList parameters;
  bool isStatic;
  bool callableFromTasklets, isLatent;
  unsigned userFlags;
  const char *documentation;
  NativeFunctionBase() {}
  static void *operator new(size_t size) throw() {
    if (MemoryManager_Instance_uiinitFence != 2)
      MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
  }
  static void operator delete(void *);
  NativeFunctionBase(const char *name, const char *object, bool isStatic,
                     unsigned arity) throw() {
    BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(this, name, object, isStatic, arity);
  }
};

namespace GameScript { class SoundCallbackMgr; }
extern GameScript::SoundCallbackMgr BSTSingletonSDMOpStaticBuffer_cBuffer_SoundCallbackMgr;
extern GameScript::SoundCallbackMgr* BSTSingletonSDMBase_pinstanceS_SoundCallbackMgr;
extern GameScript::SoundCallbackMgr* GameScript_SoundCallbackMgr_ctor(GameScript::SoundCallbackMgr*);
typedef unsigned (*PlayCallback)(PapyrusVM*, unsigned, BGSSoundDescriptorForm*, TESObjectREFR*);
typedef bool (*WaitCallback)(PapyrusVM*, unsigned, BGSSoundDescriptorForm*, TESObjectREFR*);
extern unsigned GameScript_mem_Sound_Play(PapyrusVM*, unsigned, BGSSoundDescriptorForm*, TESObjectREFR*);
extern bool GameScript_latentMem_Sound_PlayAndWait(PapyrusVM*, unsigned, BGSSoundDescriptorForm*, TESObjectREFR*);
extern void GameScript_st_Sound_StopInstance(PapyrusVM*, unsigned, BSScript::StaticFunctionTag*, unsigned);
extern void GameScript_st_Sound_SetInstanceVolume(PapyrusVM*, unsigned, BSScript::StaticFunctionTag*, unsigned, float);
extern NativeFunctionBase* BSScript_NativeFunction1_ctor_BGSSoundDescriptorForm(void*, const char*, const char*, PlayCallback, PapyrusVM**) throw();
extern void BSScript_NativeFunction1_BGSSoundDescriptorForm_bool_TESObjectREFR_ctor(NativeFunctionBase*, const char*, const char*, WaitCallback, PapyrusVM**) throw();

struct PlayNative : NativeFunctionBase { PlayCallback callback; };
struct WaitNative : NativeFunctionBase {
    WaitCallback callback;
    WaitNative(PapyrusVM** machine) throw() {
        BSScript_NativeFunction1_BGSSoundDescriptorForm_bool_TESObjectREFR_ctor(this, "PlayAndWait", "Sound", GameScript_latentMem_Sound_PlayAndWait, machine);
        dispatch = &BSScript_NativeLatentFunction1_vftable_BGSSoundDescriptorForm;
        result = ParameterType(5);
        isLatent = true;
    }
};

template<class Callback> struct StaticSoundNative : NativeFunctionBase {
    Callback callback;
    StaticSoundNative(const char* name, Callback cb, const NativeDispatch& table, unsigned arity) throw()
        : NativeFunctionBase(name, "Sound", true, arity) {
        dispatch = &table;
        callback = cb;
        MemoryContext context(ScriptTypes);
        result = ParameterType(0);
        parameters.entries[0].type = ParameterType(3);
        if (arity == 2) parameters.entries[1].type = ParameterType(4);
        context.restore();
    }
};

void GameScript_BindBGSSoundDescriptorFormToScript(PapyrusVM** apVM) {
    MemoryContext registration(NativeRegistration);
    if (!BSTSingletonSDMBase_pinstanceS_SoundCallbackMgr)
        BSTSingletonSDMBase_pinstanceS_SoundCallbackMgr = GameScript_SoundCallbackMgr_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_SoundCallbackMgr);
    void* storage = NativeFunctionBase::operator new(sizeof(PlayNative));
    NativeFunctionBase* play = storage ? BSScript_NativeFunction1_ctor_BGSSoundDescriptorForm(storage, "Play", "Sound", GameScript_mem_Sound_Play, apVM) : 0;
    (*apVM)->methods->bindNativeMethod(*apVM, play);
    (*apVM)->methods->bindNativeMethod(*apVM, new WaitNative(apVM));
    (*apVM)->methods->bindNativeMethod(*apVM,
        new StaticSoundNative<decltype(&GameScript_st_Sound_StopInstance)>("StopInstance", GameScript_st_Sound_StopInstance, BSScript_NativeFunction1_vftable_StaticFunctionTag_uint_2, 1));
    (*apVM)->methods->bindNativeMethod(*apVM,
        new StaticSoundNative<decltype(&GameScript_st_Sound_SetInstanceVolume)>("SetInstanceVolume", GameScript_st_Sound_SetInstanceVolume, BSScript_NativeFunction2_vftable_uint_float, 2));
    registration.restore();
}
}   // namespace ns_GameScript_BindBGSSoundDescriptorFormToScript

// @f4 0x14144dc90  game/script/bindings/BGSBGSSoundDescriptorFormBindings.cpp:160
namespace ns_GameScript_CleanupBGSSoundDescriptorFormBindings {
// The thread's current allocation context id.  src: reasoned name
extern __declspec(thread) uint32_t etMemContextS;

// Switches the thread's allocation context until Restore.  src: reasoned name
struct AllocationContext {
    uint32_t saved;

    AllocationContext(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    void Restore() { etMemContextS = saved; }
};

// A singleton destroyed at shutdown.  src: reasoned name
struct SoundCallbackMgr {
    virtual ~SoundCallbackMgr();
};

extern SoundCallbackMgr* BSTSingletonSDMBase_pinstanceS_SoundCallbackMgr;

// Destroys the singleton (without freeing it) in allocation context 0x17 and clears the pointer.
void GameScript_CleanupBGSSoundDescriptorFormBindings()
{
    AllocationContext context(0x17);
    if (BSTSingletonSDMBase_pinstanceS_SoundCallbackMgr) {
        BSTSingletonSDMBase_pinstanceS_SoundCallbackMgr->~SoundCallbackMgr();
        BSTSingletonSDMBase_pinstanceS_SoundCallbackMgr = 0;
    }
    context.Restore();
}
}   // namespace ns_GameScript_CleanupBGSSoundDescriptorFormBindings

// @f4 0x14144dd00  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSBGSSoundDescriptorFormBindings_lambda_07344c47_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool BGSBGSSoundDescriptorFormBindings_lambda_07344c47_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_BGSBGSSoundDescriptorFormBindings_lambda_07344c47_operator_call

// @f4 0x14144dd80  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSBGSSoundDescriptorFormBindings_lambda_3a6ba85f_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool BGSBGSSoundDescriptorFormBindings_lambda_3a6ba85f_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_BGSBGSSoundDescriptorFormBindings_lambda_3a6ba85f_operator_call

// @f4 0x14144de10  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSBGSSoundDescriptorFormBindings_lambda_2a0b12d4_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSBGSSoundDescriptorFormBindings_lambda_2a0b12d4_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_BGSBGSSoundDescriptorFormBindings_lambda_2a0b12d4_operator_call

// @f4 0x14144de60  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSBGSSoundDescriptorFormBindings_lambda_2a0b12d4_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}

// @f4 0x14144dee0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSBGSSoundDescriptorFormBindings_lambda_1265a8ba_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool BGSBGSSoundDescriptorFormBindings_lambda_1265a8ba_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSBGSSoundDescriptorFormBindings_lambda_1265a8ba_operator_call

// @f4 0x14144df00  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSBGSSoundDescriptorFormBindings_lambda_1265a8ba_helper_func_cdecl {
// The engine-wide object the registration is sent to.
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* registry, void* item);

// Registers the caller's object with the engine-wide registry and reports success.
bool BGSBGSSoundDescriptorFormBindings_lambda_1265a8ba_helper_func_cdecl(void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSBGSSoundDescriptorFormBindings_lambda_1265a8ba_helper_func_cdecl

// @f4 0x14144e130  bsscript/bsscriptnativefunctionimpl.inl:56
namespace ns_BSScript_NativeFunction2_ctor_BGSBGSSoundDescriptorFormBindings {
extern __declspec(thread) unsigned int etMemContextS;
void BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* BSScript_NativeFunction2_vftable_uint_float[];
struct TypeInfo
{
	unsigned __int64 uiRaw;
	TypeInfo(unsigned int auiType) : uiRaw(0) { *reinterpret_cast<unsigned int*>(&uiRaw) = auiType; }
};
struct Param
{
	void* pName;
	TypeInfo kType;
};
struct ContextScope
{
	unsigned int uiSaved;
	ContextScope(unsigned int auiContext) { uiSaved = etMemContextS; etMemContextS = auiContext; }
	~ContextScope() { etMemContextS = uiSaved; }
};
struct VDescTable
{
	Param* pEntries;
	Param& operator[](unsigned int i) { return pEntries[i]; }
};
struct NativeFunction
{
	void** vptr;
	char pad08[0x20];
	TypeInfo kReturn;
	VDescTable kParams;
	char pad38[0x18];
	void* pCallback;
};

NativeFunction* BSScript_NativeFunction2_ctor_BGSBGSSoundDescriptorFormBindings(NativeFunction* apThis, const char* asName, const char* asObjName, void* apStub)
{
	BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(apThis, asName, asObjName, true, 2);
	apThis->pCallback = apStub;
	apThis->vptr = BSScript_NativeFunction2_vftable_uint_float;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(0);
		VDescTable& kArray = apThis->kParams;
		kArray[0].kType = TypeInfo(3);
		kArray[1].kType = TypeInfo(4);
	}
	return apThis;
}
}   // namespace ns_BSScript_NativeFunction2_ctor_BGSBGSSoundDescriptorFormBindings

// @f4 0x14144e1e0  bsscript/bsscriptnativelatentfunctionimpl.inl:59
namespace ns_BSScript_NativeLatentFunction1_ctor_BGSSoundDescriptorForm {
extern const void* const BSScript_NativeLatentFunction1_vftable_BGSSoundDescriptorForm; // BSScript::NativeLatentFunction1<BGSSoundDescriptorForm, bool, TESObjectREFR*> vtable

namespace BSScript {

// A script variable type; the raw value holds either a basic type id or a class pointer.
struct TypeInfo {
    TypeInfo() {}
    explicit TypeInfo(uint32_t type)
    {
        raw = 0;
        basicType = type;
    }
    TypeInfo& operator=(const TypeInfo& other)
    {
        raw = other.raw;
        return *this;
    }
    union {
        uint64_t raw;
        uint32_t basicType;
    };
};

// NativeLatentFunction1<BGSSoundDescriptorForm, bool, TESObjectREFR*>: a latent native member function of BGSSoundDescriptorForm.
class BGSSoundDescriptorFormLatentNativeFunction1
{
public: // members
    typedef void* Callback;

    BGSSoundDescriptorFormLatentNativeFunction1(const char* name, const char* className, Callback callback, TypeInfo extra);

    const void* vtable;
    char header[0x20];
    TypeInfo latentReturnType;
    char unk30[0x12];
    bool isLatent;
};
}

void BSScript_NativeFunction1_BGSSoundDescriptorForm_bool_TESObjectREFR_ctor(BSScript::BGSSoundDescriptorFormLatentNativeFunction1* function, const char* name, const char* className,
                   BSScript::BGSSoundDescriptorFormLatentNativeFunction1::Callback callback, BSScript::TypeInfo extra);

namespace BSScript {

// src: RTTI (BSScript::NativeLatentFunction1<BGSSoundDescriptorForm, bool, TESObjectREFR*> vtable); bool is script type 5
BGSSoundDescriptorFormLatentNativeFunction1::BGSSoundDescriptorFormLatentNativeFunction1(const char* asName, const char* asObjName, Callback apStub, TypeInfo apVM)
{
    BSScript_NativeFunction1_BGSSoundDescriptorForm_bool_TESObjectREFR_ctor(this, asName, asObjName, apStub, apVM);
    vtable = &BSScript_NativeLatentFunction1_vftable_BGSSoundDescriptorForm;
    apVM = TypeInfo(5); // the forwarded argument is dead here and holds the latent return type
    latentReturnType = apVM;
    isLatent = true;
}
}
}   // namespace ns_BSScript_NativeLatentFunction1_ctor_BGSSoundDescriptorForm

// @f4 0x14144e280
namespace ns_BSScript_NativeFunction1_scalar_deleting_dtor_BGSSoundDescriptorForm_TESObjectREFR {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction1_scalar_deleting_dtor_BGSSoundDescriptorForm_TESObjectREFR(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSScript_NativeFunction1_scalar_deleting_dtor_BGSSoundDescriptorForm_TESObjectREFR

// @f4 0x14144e2e0
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction1_scalar_deleting_dtor_BGSSoundDescriptorForm_bool(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}

// @f4 0x14144e340
namespace ns_BSScript_NativeFunction2_scalar_deleting_dtor_BGSBGSSoundDescriptorFormBindings {
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

struct NativeFunction;
void BSScript_NF_util_NativeFunctionBase_dtor(NativeFunction* function);

struct NativeFunction
{
    NativeFunction* BSScript_NativeFunction2_scalar_deleting_dtor_BGSBGSSoundDescriptorFormBindings(uint32_t deletionFlags);
};

NativeFunction* NativeFunction::BSScript_NativeFunction2_scalar_deleting_dtor_BGSBGSSoundDescriptorFormBindings(uint32_t deletionFlags)
{
    BSScript_NF_util_NativeFunctionBase_dtor(this);
    if (deletionFlags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSScript_NativeFunction2_scalar_deleting_dtor_BGSBGSSoundDescriptorFormBindings

// @f4 0x14144e3a0
namespace ns_BSScript_NativeLatentFunction1_scalar_deleting_dtor_BGSSoundDescriptorForm {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeLatentFunction1_scalar_deleting_dtor_BGSSoundDescriptorForm(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSScript_NativeLatentFunction1_scalar_deleting_dtor_BGSSoundDescriptorForm

// @f4 0x14144e4c0  bsscript/bsscriptnativefunctionimpl.inl:130
namespace ns_BSScript_NativeFunction2_StubHandler_CallStub_BGSBGSSoundDescriptorFormBindings {
union NodeHead {
    uint64_t whole;
    uint32_t low;
};

struct SwapNode {
    NodeHead head;
    uint64_t tail;
};

extern SwapNode BSScript_Variable_QNoneValue_noneVar;
extern uint32_t BSScript_Variable_QNoneValue_local_static_guard;
extern void BSScript_Variable_Assign(SwapNode* destination, SwapNode* source);
extern void BSScript_Variable_Cleanup(SwapNode* node);
extern void atexit_atonexit(void* cleanup);
extern void atexit_BSScript_Variable_QNoneValue_noneVar_address();

bool BSScript_NativeFunction2_StubHandler_CallStub_BGSBGSSoundDescriptorFormBindings(void* arg1, void (*apStub)(void*, int, int, int, float),
                   int p1, float p2, void* apVM, int auiStackID, SwapNode* arRetValue)
{
    apStub(apVM, auiStackID, 0, p1, p2);

    if (!(BSScript_Variable_QNoneValue_local_static_guard & 1)) {
        BSScript_Variable_QNoneValue_noneVar.head.whole = 0;
        BSScript_Variable_QNoneValue_noneVar.head.low = 0;
        BSScript_Variable_QNoneValue_noneVar.tail = 0;
        BSScript_Variable_QNoneValue_local_static_guard |= 1;
        atexit_atonexit(&atexit_BSScript_Variable_QNoneValue_noneVar_address);
    }

    SwapNode local;
    local.head.whole = 0;
    local.head.low = 0;
    local.tail = 0;
    BSScript_Variable_Assign(&local, &BSScript_Variable_QNoneValue_noneVar);

    uint64_t oldFirst = arRetValue->head.whole;
    arRetValue->head.whole = local.head.whole;
    local.head.whole = oldFirst;

    uint64_t incoming = arRetValue->tail;
    uint64_t outgoing = local.tail;
    local.tail = incoming;
    arRetValue->tail = outgoing;

    BSScript_Variable_Cleanup(&local);
    return true;
}
}   // namespace ns_BSScript_NativeFunction2_StubHandler_CallStub_BGSBGSSoundDescriptorFormBindings

// @f4 0x14144e570  bsscript/bsscriptnativefunctionimpl.inl:83
namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_BGSSoundDescriptorForm_bool_TESObjectREFR {
// The object the native function is bound to.
struct Self;
// The native function's one argument; only passed on by reference here.
struct Param;
// The virtual machine as the native stubs see it; only passed on here.
struct IVirtualMachine;
struct VirtualMachine;

// The unit's script variable type; only passed on by address here.
struct Variable;

// Releases whatever the script variable holds and resets it to none.
void BSScript_Variable_Cleanup(Variable* variable);

// A script variable's type word: a raw type code in the low half.
struct TypeInfo
{
	TypeInfo() {}
	explicit TypeInfo(uint32_t aeType) : uData(0) { eRawType = aeType; }

	// Returns the raw type code.
	uint32_t BSScript_TypeInfo_GetRawType() const;

	union
	{
		uint32_t eRawType;
		uint64_t uData;
	};
};

// A script variable: a type word and a value word. Releases its contents when it goes out of scope.
struct LocalVariable
{
	enum { kRawTypeBool = 5 };

	// Builds a boolean variable.
	explicit LocalVariable(int abValue)
	{
		uiValue = 0;
		kType = TypeInfo(kRawTypeBool);
		SetBool(static_cast<uint8_t>(abValue));
	}

	~LocalVariable() { BSScript_Variable_Cleanup(reinterpret_cast<Variable*>(this)); }

	// Stores a boolean when the variable has the boolean type.
	void SetBool(uint8_t abValue)
	{
		if (kType.BSScript_TypeInfo_GetRawType() == kRawTypeBool)
			uiValue = abValue != 0;
	}

	// Takes over the other variable's contents by exchanging them with its own.
	LocalVariable& operator=(LocalVariable&& arOther)
	{
		std::swap(arOther.kType, kType);
		std::swap(arOther.uiValue, uiValue);
		return *this;
	}

	TypeInfo kType;  // 00
	uint64_t uiValue;          // 08
};

// Resolves the script variable holding the bound object to the native object, or null.
void* BSScript_TypeTraits_BGSSoundDescriptorForm_ExtractFromVariable(const void* apVariable, void* apVM);

// Resolves the bound object, calls the native stub on it with the one argument and stores the boolean
// result in arRetValue. Returns false when the object cannot be resolved.
bool BSScript_NativeFunction1_StubHandler_CallStub_BGSSoundDescriptorForm_bool_TESObjectREFR(LocalVariable& arSelf,
	bool (*apStub)(IVirtualMachine*, unsigned int, Self*, const Param&), const Param& p1,
	VirtualMachine* apVM, unsigned int auiStackID, LocalVariable& arRetValue)
{
	Self* pSelf = static_cast<Self*>(BSScript_TypeTraits_BGSSoundDescriptorForm_ExtractFromVariable(&arSelf, apVM));
	bool bSuccess = false;
	if (pSelf) {
		bSuccess = true;
		LocalVariable kResult(apStub(reinterpret_cast<IVirtualMachine*>(apVM), auiStackID, pSelf, p1));
		arRetValue = std::move(kResult);
	}
	return bSuccess;
}
}   // namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_BGSSoundDescriptorForm_bool_TESObjectREFR

// @f4 0x14144e660  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction1_HasStub_BGSSoundDescriptorForm_TESObjectREFR {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction1_HasStub_BGSSoundDescriptorForm_TESObjectREFR(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction1_HasStub_BGSSoundDescriptorForm_TESObjectREFR

// @f4 0x14144e670  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction1_HasStub_BGSSoundDescriptorForm_bool {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction1_HasStub_BGSSoundDescriptorForm_bool(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction1_HasStub_BGSSoundDescriptorForm_bool

// @f4 0x14144e680  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction2_HasStub_uint_float {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction2_HasStub_uint_float(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction2_HasStub_uint_float

// @f4 0x14144e690  bscore/bstsingleton.h:184
namespace ns_BSTSingletonSDM_InitSDM_SoundCallbackMgr {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_SoundCallbackMgr;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_cBuffer_SoundCallbackMgr;
Singleton* GameScript_SoundCallbackMgr_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_SoundCallbackMgr()
{
    if (!BSTSingletonSDMBase_pinstanceS_SoundCallbackMgr)
        BSTSingletonSDMBase_pinstanceS_SoundCallbackMgr = GameScript_SoundCallbackMgr_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_SoundCallbackMgr);
}
}   // namespace ns_BSTSingletonSDM_InitSDM_SoundCallbackMgr

// @f4 0x14144e6c0  bscore/bstsingleton.h:101
namespace ns_BSTSingletonSDMBase_InitSDM_SoundCallbackMgr {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_SoundCallbackMgr;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_cBuffer_SoundCallbackMgr;
Singleton* GameScript_SoundCallbackMgr_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_SoundCallbackMgr()
{
    if (!BSTSingletonSDMBase_pinstanceS_SoundCallbackMgr)
        BSTSingletonSDMBase_pinstanceS_SoundCallbackMgr = GameScript_SoundCallbackMgr_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_SoundCallbackMgr);
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_SoundCallbackMgr

// @f4 0x14144e700  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_SoundCallbackMgr {
// GameScript::SoundCallbackMgr: the singleton object (destroyed through its virtual destructor).
class SoundCallbackMgr {
public:
    virtual ~SoundCallbackMgr();
};

extern SoundCallbackMgr* BSTSingletonSDMBase_pinstanceS_SoundCallbackMgr_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<GameScript::SoundCallbackMgr,BSTSingletonSDMOpStaticBuffer>
struct GameScript_SoundCallbackMgrSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void GameScript_SoundCallbackMgrSDM::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_SoundCallbackMgr_global) {
        BSTSingletonSDMBase_pinstanceS_SoundCallbackMgr_global->~SoundCallbackMgr();
        BSTSingletonSDMBase_pinstanceS_SoundCallbackMgr_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_SoundCallbackMgr

// @f4 0x14144e730  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_SoundCallbackMgr {
// GameScript::SoundCallbackMgr: the singleton object (destroyed through its virtual destructor).
class SoundCallbackMgr {
public:
    virtual ~SoundCallbackMgr();
};

extern SoundCallbackMgr* BSTSingletonSDMBase_pinstanceS_SoundCallbackMgr_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<GameScript::SoundCallbackMgr,BSTSingletonSDMOpStaticBuffer<GameScript::SoundCallbackMgr>>>
struct GameScript_SoundCallbackMgrSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void GameScript_SoundCallbackMgrSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_SoundCallbackMgr_global) {
        BSTSingletonSDMBase_pinstanceS_SoundCallbackMgr_global->~SoundCallbackMgr();
        BSTSingletonSDMBase_pinstanceS_SoundCallbackMgr_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_SoundCallbackMgr

// @f4 0x14144e760  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction1_MarshallAndDispatch_BGSSoundDescriptorForm_TESObjectREFR {
class BGSSoundDescriptorForm;
class TESObjectREFR;

namespace BSScript {

class Variable;
class IVirtualMachine;
class Stack;

// One call's frame on a script stack.  src: modding community (CommonLibF4 BSScript::StackFrame layout)
struct StackFrame {
    Stack* parent;
    StackFrame* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    uint32_t ip;
    uint64_t selfType;
    uint64_t selfValue;
    uint32_t size;
};

// A native Papyrus function with one argument.  src: RTTI (BSScript::NativeFunction1<Base, R, A1>)
template <class Base, class R, class A1>
class NativeFunction1 {
public:
    typedef R (*Callback)(IVirtualMachine&, uint32_t, Base*, A1);

    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result,
                             const StackFrame& frame) const;

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    Callback callback;
};

}  // namespace BSScript

uint32_t BSScript_Stack_GetPageForFrame(BSScript::Stack* stack, const BSScript::StackFrame* frame);
BSScript::Variable* BSScript_Stack_GetStackFrameVariable(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
TESObjectREFR* BSScript_TypeTraits_TESObjectREFR_ExtractFromVariable(BSScript::Variable* variable, BSScript::IVirtualMachine& vm);
bool BSScript_NativeFunction1_StubHandler_CallStub_BGSSoundDescriptorForm_TESObjectREFR_0(BSScript::Variable& baseValue, BSScript::NativeFunction1<BGSSoundDescriptorForm, unsigned int, TESObjectREFR*>::Callback callback, TESObjectREFR* arg1,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Reads the argument from the caller's stack frame and calls the native function with it.  src: modding community
template <class Base, class R, class A1>
bool NativeFunction1<Base, R, A1>::MarshallAndDispatch(Variable& arSelf, IVirtualMachine& arVM, uint32_t auiStackID,
                                                       Variable& arRetVal, const StackFrame& arStackFrame) const
{
    uint32_t page = BSScript_Stack_GetPageForFrame(arStackFrame.parent, &arStackFrame);
    A1 arg1 = 0 < arStackFrame.size ? BSScript_TypeTraits_TESObjectREFR_ExtractFromVariable(BSScript_Stack_GetStackFrameVariable(arStackFrame.parent, &arStackFrame, 0, page), arVM) : A1();
    return BSScript_NativeFunction1_StubHandler_CallStub_BGSSoundDescriptorForm_TESObjectREFR_0(arSelf, callback, arg1, arVM, auiStackID, arRetVal);
}

template bool NativeFunction1<BGSSoundDescriptorForm, unsigned int, TESObjectREFR*>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace ns_BSScript_NativeFunction1_MarshallAndDispatch_BGSSoundDescriptorForm_TESObjectREFR

// @f4 0x14144e800  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction1_MarshallAndDispatch_BGSSoundDescriptorForm_bool {
// BSScript::TypeTraits<TESObjectREFR *>::ExtractFromVariable  // src: PDB 1.10.155
__int64 BSScript_TypeTraits_TESObjectREFR_ExtractFromVariable(__int64 aVariable, __int64 aVM);

// BSScript::NativeFunction1<BGSSoundDescriptorForm,bool,TESObjectREFR *>::CallStub  // src: PDB 1.10.155
bool BSScript_NativeFunction1_StubHandler_CallStub_BGSSoundDescriptorForm_bool_TESObjectREFR(__int64 aSelf, __int64 pStub, __int64 aArg, __int64 aVM, unsigned int aStackID, __int64 aRetVal);

// BSScript::Stack::GetPageForFrame  // src: PDB 1.10.155
int BSScript_Stack_GetPageForFrame(__int64 aStack, const struct StackFrame *aFrame);

// BSScript::Stack::GetStackFrameVariable  // src: PDB 1.10.155
__int64 BSScript_Stack_GetStackFrameVariable(__int64 aStack, const struct StackFrame *aFrame, int aIndex, int aPage);

struct StackFrame
{
    __int64 rkParent;      // src: PDB 1.10.155
    __int64 pPreviousFrame;
    __int64 pOwningFunction;
    __int64 pOwningObjectType;
    unsigned int uiIP;
    unsigned int unk24;
    unsigned int unk28;
    unsigned int unk2c;
    unsigned int unk30;
    unsigned int unk34;
    unsigned int uiSize;
};

struct NativeFunction
{
    __int64 vftable;
    unsigned int uiRefCount;
    unsigned int unk0c;
    __int64 sName;
    __int64 sObjName;
    __int64 sStateName;
    unsigned int kRetType0;
    unsigned int kRetType1;
    unsigned int kRetType2;
    unsigned int unk34;
    unsigned int unk38;
    unsigned int unk3c;
    unsigned int unk40;
    unsigned int unk44;
    unsigned int unk48;
    unsigned int unk4c;
    __int64 pStub;         // src: PDB 1.10.155
};

// MarshallAndDispatch  // src: PDB 1.10.155
bool BSScript_NativeFunction1_MarshallAndDispatch_BGSSoundDescriptorForm(NativeFunction *self, __int64 arSelf, __int64 arVM,
                   unsigned int auiStackID, __int64 arRetVal, const StackFrame *arStackFrame)
{
    int page = BSScript_Stack_GetPageForFrame(arStackFrame->rkParent, arStackFrame);
    __int64 refr;
    if (arStackFrame->uiSize > 0)
    {
        __int64 variable = BSScript_Stack_GetStackFrameVariable(arStackFrame->rkParent, arStackFrame, 0, page);
        refr = BSScript_TypeTraits_TESObjectREFR_ExtractFromVariable(variable, arVM);
    }
    else
    {
        refr = 0;
    }
    return BSScript_NativeFunction1_StubHandler_CallStub_BGSSoundDescriptorForm_bool_TESObjectREFR(arSelf, self->pStub, refr, arVM, auiStackID, arRetVal);
}
}   // namespace ns_BSScript_NativeFunction1_MarshallAndDispatch_BGSSoundDescriptorForm_bool

// @f4 0x14144e8a0  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction2_MarshallAndDispatch_BGSBGSSoundDescriptorFormBindings {
namespace BSScript {

struct StaticFunctionTag;
class IVirtualMachine;
class Stack;

class Variable {
public:
    uint64_t type;
    union {
        int32_t i;
        uint32_t u;
        float f;
        bool b;
        void* p;
        uint64_t raw;
    } value;
};

class StackFrame {
public:
    Stack* parent;
    void* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    void* instructions;
    uint32_t instructionCount;
    uint32_t ip;
    uint64_t extra;
    uint32_t size;
};

} // namespace BSScript

extern "C" {
uint32_t BSScript_Stack_GetPageForFrame(BSScript::Stack* stack, const BSScript::StackFrame* frame);
BSScript::Variable* BSScript_Stack_GetStackFrameVariable(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
int32_t BSScript_TypeInfo_GetRawType(const BSScript::Variable* var);
bool BSScript_NativeFunction2_StubHandler_CallStub_BGSBGSSoundDescriptorFormBindings(BSScript::Variable& baseValue, void* callback, unsigned int arg1, float arg2, BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);
}

static inline float UnpackFloat(const BSScript::Variable* v) {
    return BSScript_TypeInfo_GetRawType(v) == 4 ? v->value.f : 0.0f;
}

static inline uint32_t UnpackUInt(const BSScript::Variable* v) {
    return BSScript_TypeInfo_GetRawType(v) == 3 ? (v->value.i < 0 ? 0 : v->value.i) : 0;
}

namespace BSScript {

template <class Base, class R, class A1, class A2>
class NativeFunction2 {
public:
    virtual ~NativeFunction2() {}
    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

    uint64_t vtable_placeholder[9];
    void* callback;
};

} // namespace BSScript

// src: RTTI
bool BSScript::NativeFunction2<BSScript::StaticFunctionTag, void, unsigned int, float>::MarshallAndDispatch(
    BSScript::Variable& arSelf,
    BSScript::IVirtualMachine& arVM,
    uint32_t auiStackID,
    BSScript::Variable& arRetVal,
    const BSScript::StackFrame& arStackFrame) const
{
    uint32_t page = BSScript_Stack_GetPageForFrame(arStackFrame.parent, &arStackFrame);
    uint32_t arg1 = 0 < arStackFrame.size ? UnpackUInt(BSScript_Stack_GetStackFrameVariable(arStackFrame.parent, &arStackFrame, 0, page)) : 0u;
    float arg2 = 1 < arStackFrame.size ? UnpackFloat(BSScript_Stack_GetStackFrameVariable(arStackFrame.parent, &arStackFrame, 1, page)) : 0.0f;
    return BSScript_NativeFunction2_StubHandler_CallStub_BGSBGSSoundDescriptorFormBindings(arSelf, callback, arg1, arg2, arVM, auiStackID, arRetVal);
}
}   // namespace ns_BSScript_NativeFunction2_MarshallAndDispatch_BGSBGSSoundDescriptorFormBindings

// @f4 0x142adcfb0  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_BGSBGSSoundDescriptorFormBindings[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSBGSSoundDescriptorFormBindings()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BGSBGSSoundDescriptorFormBindings, 0);
}

// @f4 0x142adcfc0  game/script/bindings/BGSBGSSoundDescriptorFormBindings.cpp:24
namespace ns_init_GameScript_bScriptSoundsEnabled {


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting GameScript_bScriptSoundsEnabled;   // INISetting "bScriptSoundsEnabled:Audio"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_GameScript_bScriptSoundsEnabled();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bScriptSoundsEnabled:Audio": registers it with the INISettingCollection.
// src: STRING "bScriptSoundsEnabled:Audio" (the key of the setting at GameScript_bScriptSoundsEnabled)
void InitINISetting_bScriptSoundsEnabled_Audio()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&GameScript_bScriptSoundsEnabled);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_GameScript_bScriptSoundsEnabled);
}
}   // namespace ns_init_GameScript_bScriptSoundsEnabled

// @f4 0x142add020  bsscript/bsscriptconstants.h:46
namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSBGSSoundDescriptorFormBindings {
class BSFixedString;

extern BSFixedString sBaseObjectNameC_BGSBGSSoundDescriptorFormBindings;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sBaseObjectNameC_BGSBGSSoundDescriptorFormBindings();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sBaseObjectNameC_BGSBGSSoundDescriptorFormBindings()
{
    BSFixedString_ctor_char(&sBaseObjectNameC_BGSBGSSoundDescriptorFormBindings, "ScriptObject");
    atexit_atonexit(atexit_BSScript_Constants_sBaseObjectNameC_BGSBGSSoundDescriptorFormBindings);
}
}   // namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSBGSSoundDescriptorFormBindings

// @f4 0x142add050  bsscript/bsscriptconstants.h:42
namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSBGSSoundDescriptorFormBindings {
extern unsigned char str_empty[];
extern unsigned char sEmptyStateNameC_BGSBGSSoundDescriptorFormBindings[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sEmptyStateNameC_BGSBGSSoundDescriptorFormBindings();

void init_BSScript_Constants_sEmptyStateNameC_BGSBGSSoundDescriptorFormBindings()
{
    BSFixedString_ctor_char(sEmptyStateNameC_BGSBGSSoundDescriptorFormBindings, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sEmptyStateNameC_BGSBGSSoundDescriptorFormBindings);
}
}   // namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSBGSSoundDescriptorFormBindings

// @f4 0x142add080  bsscript/bsscriptconstants.h:45
class BSFixedString;

extern BSFixedString sSelfVarNameC_BGSBGSSoundDescriptorFormBindings;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sSelfVarNameC_BGSBGSSoundDescriptorFormBindings();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sSelfVarNameC_BGSBGSSoundDescriptorFormBindings()
{
    BSFixedString_ctor_char(&sSelfVarNameC_BGSBGSSoundDescriptorFormBindings, "self");
    atexit_atonexit(atexit_BSScript_Constants_sSelfVarNameC_BGSBGSSoundDescriptorFormBindings);
}

// @f4 0x142add0b0  bsscript/bsscriptconstants.h:44
namespace ns_init_BSScript_Constants_sStateVarNameC_BGSBGSSoundDescriptorFormBindings {
class BSFixedString;

extern BSFixedString sStateVarNameC_BGSBGSSoundDescriptorFormBindings;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sStateVarNameC_BGSBGSSoundDescriptorFormBindings();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sStateVarNameC_BGSBGSSoundDescriptorFormBindings()
{
    BSFixedString_ctor_char(&sStateVarNameC_BGSBGSSoundDescriptorFormBindings, "::State");
    atexit_atonexit(atexit_BSScript_Constants_sStateVarNameC_BGSBGSSoundDescriptorFormBindings);
}
}   // namespace ns_init_BSScript_Constants_sStateVarNameC_BGSBGSSoundDescriptorFormBindings

// @f4 0x142add0e0  bsscript/bsscriptconstants.h:43
namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSSoundDescriptorFormBindings {
extern unsigned char str_empty[];
extern unsigned char sUngroupedPropertyGroupNameC_BGSBGSSoundDescriptorFormBindings[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSSoundDescriptorFormBindings();

void init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSSoundDescriptorFormBindings()
{
    BSFixedString_ctor_char(sUngroupedPropertyGroupNameC_BGSBGSSoundDescriptorFormBindings, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSSoundDescriptorFormBindings);
}
}   // namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSSoundDescriptorFormBindings

// @f4 0x142bfb0c0
namespace ns_atexit_GameScript_bScriptSoundsEnabled {
// Vftable of SettingT<INISettingCollection>.  // src: PDB 1.10.155
extern const unsigned char SettingT_INISettingCollection_vftable[];

struct Setting
{
    const unsigned char* vftable; // 0x00
};

// GameScript::anonymous namespace::bScriptSoundsEnabled  // src: PDB 1.10.155
extern Setting GameScript_bScriptSoundsEnabled;

// SettingT<INISettingCollection>::InitCollection  // src: PDB 1.10.155
extern void SettingT_INISettingCollection_InitCollection(void);
// Setting::~Setting  // src: PDB 1.10.155
extern void Setting_dtor(Setting* setting);

struct Collection
{
    virtual void unk0() = 0;                   // 0x00
    virtual void Add() = 0;                   // 0x08
    virtual void Remove(Setting* setting) = 0; // 0x10
};

// SettingT<INISettingCollection>::pCollection  // src: PDB 1.10.155
extern Collection* SettingT_INISettingCollection_pCollection;

// GameScript::anonymous namespace::dynamic atexit destructor for
// 'bScriptSoundsEnabled'  // src: PDB 1.10.155
void atexit_GameScript_bScriptSoundsEnabled(void)
{
    GameScript_bScriptSoundsEnabled.vftable = SettingT_INISettingCollection_vftable;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Remove(&GameScript_bScriptSoundsEnabled);
    Setting_dtor(&GameScript_bScriptSoundsEnabled);
}
}   // namespace ns_atexit_GameScript_bScriptSoundsEnabled

// @f4 0x142bfb100
namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSBGSSoundDescriptorFormBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_BGSBGSSoundDescriptorFormBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sBaseObjectNameC_BGSBGSSoundDescriptorFormBindings() { BSFixedString_dtor(&sBaseObjectNameC_BGSBGSSoundDescriptorFormBindings); }
}   // namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSBGSSoundDescriptorFormBindings

// @f4 0x142bfb110
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_BGSBGSSoundDescriptorFormBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sEmptyStateNameC_BGSBGSSoundDescriptorFormBindings() { BSFixedString_dtor(&sEmptyStateNameC_BGSBGSSoundDescriptorFormBindings); }

// @f4 0x142bfb120
namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BGSBGSSoundDescriptorFormBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_BGSBGSSoundDescriptorFormBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sSelfVarNameC_BGSBGSSoundDescriptorFormBindings() { BSFixedString_dtor(&sSelfVarNameC_BGSBGSSoundDescriptorFormBindings); }
}   // namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BGSBGSSoundDescriptorFormBindings

// @f4 0x142bfb130
namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSBGSSoundDescriptorFormBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_BGSBGSSoundDescriptorFormBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sStateVarNameC_BGSBGSSoundDescriptorFormBindings() { BSFixedString_dtor(&sStateVarNameC_BGSBGSSoundDescriptorFormBindings); }
}   // namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSBGSSoundDescriptorFormBindings

// @f4 0x142bfb140
namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSSoundDescriptorFormBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_BGSBGSSoundDescriptorFormBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSSoundDescriptorFormBindings() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_BGSBGSSoundDescriptorFormBindings); }
}   // namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSSoundDescriptorFormBindings
