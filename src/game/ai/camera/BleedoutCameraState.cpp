// Functions of game/ai/camera/BleedoutCameraState in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "NiPoint3.h"
#include <xmmintrin.h>
#include "shared/EntryManager.h"
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiQuaternion.h"
#include "shared/NiRefObj.h"
#include "Actor.h"
#include "BSSoundHandle.h"
#include "shared/BSISoundDescriptor.h"
#include "types/BSAudioManager.h"
#include "types/HUDModeType.h"
#include "types/NiCamera.h"
#include "NiRefObject.h"
#include "NiPointer.h"
#include "types/VATS.h"

// @f4 0x1412423e0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BleedoutCameraState_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool BleedoutCameraState_lambda_3917b636_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_BleedoutCameraState_lambda_3917b636_operator_call

// @f4 0x141242430  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BleedoutCameraState_lambda_4b841932_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BSModelDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool BleedoutCameraState_lambda_4b841932_operator_call(void* context, Entry** aHandle)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    Entry* entry = *aHandle;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace ns_BleedoutCameraState_lambda_4b841932_operator_call

// @f4 0x141242480  game/ai/camera/BleedoutCameraState.cpp:35
namespace ns_BleedoutCameraState_Begin {
struct NiPoint4 {
  float x, y, z, w;
  NiPoint4 &operator=(const NiPoint4 &r) {
    set(r.x, r.y, r.z, r.w);
    return *this;
  }
  void set(float a, float b, float c, float d) {
    x = a;
    y = b;
    z = c;
    w = d;
  }
};
struct __declspec(align(16)) NiMatrix3 {
  NiPoint4 row[3];
  NiMatrix3 &operator=(const NiMatrix3 &m) {
    for (unsigned i = 0; i < 3; ++i) {
      row[i] = m.row[i];
    }
    return *this;
  }
};
extern const NiMatrix3 NiMatrix3_IDENTITY;
class NiAVObject : public NiRefObject {};

extern BSAudioManager *BSAudioManager_QInstance() throw();
extern const char *sDeathCameraEffect_uValue_str;

class PlayerCharacter : public Actor {
public:
  void Show1stPerson(bool abFirstPerson) throw();
};
extern PlayerCharacter *pPlayer_2;

namespace BGSBodyPartDefs {
enum LIMB_ENUM { LIMB_NONE = 0 };
}
namespace ActorUtils {
NiAVObject *GetBodyPart3D(const Actor &arActor, const BGSBodyPartDefs::LIMB_ENUM &arePart, bool abCheckFirst,
                          bool abTarget) throw();
}

namespace HUDMode {
const HUDModeType &QVATSPlayback() throw();
}
extern void SendHUDMessage_PushHudMode(const HUDModeType &arHUDMode) throw();

extern VATS *BSTSingletonSDMBase_pinstanceS_VATS;

namespace BSRandom {
unsigned int UnsignedInt(unsigned int aMax) throw();
}
extern float DEG_45_BleedoutCameraState;

struct TESCameraState {
  virtual ~TESCameraState();
  virtual void Begin();
  char inputAndRefs[16];
  void *camera;
  unsigned stateID;
};
struct ThirdPersonState : TESCameraState {
  NiQuaternion rotation, animationRotation;
  NiPoint3 position;
  char thirdPersonData[0x140 - 0x54];
};
struct BleedoutCameraState : ThirdPersonState {
  NiMatrix3 RotationMtx;
  float fZoom, fPitch, fYaw, fRandHeading;
  NiPointer<NiAVObject> spAnimatedBone;
  BSSoundHandle ActiveSound;
  bool bUseCurrentHeading;
  void Begin();
};

// src: PC_PDB_2019 0x141242480
void BleedoutCameraState::Begin() {
  RotationMtx = NiMatrix3_IDENTITY;
  unsigned int uiRand = BSRandom::UnsignedInt(0xffffffff);
  fRandHeading = (float)uiRand * DEG_45_BleedoutCameraState * 3.0518509e-05f;
  SendHUDMessage_PushHudMode(HUDMode::QVATSPlayback());
  BSTSingletonSDMBase_pinstanceS_VATS->SetMagicTimeSlowdown(0.8f, 0.8f);
  BSAudioManager_QInstance()->GetSoundHandleByName(ActiveSound, sDeathCameraEffect_uValue_str, 0.0f, 0x802, 0);
  ActiveSound.Play();
  pPlayer_2->Show1stPerson(false);
  BGSBodyPartDefs::LIMB_ENUM part = BGSBodyPartDefs::LIMB_NONE;
  spAnimatedBone = ActorUtils::GetBodyPart3D(*pPlayer_2, part, false, false);
}
}   // namespace ns_BleedoutCameraState_Begin

// @f4 0x141242650  game/ai/camera/BleedoutCameraState.cpp:60
namespace ns_BleedoutCameraState_End {
// src: modding community (NiRefObject: reference count at 0x08)
struct NiAVObject
{
    virtual ~NiAVObject();
    virtual void DeleteThis(); // slot 1

    volatile long refCount; // 0x08
};

extern void* BSTSingletonSDMBase_pinstanceS_VATS; // the player camera

void  VATS_SetMagicTimeSlowdown(void* camera, float x, float y);
void  BSSoundHandle_Stop(void* effect);
void* HUDMode_QVATSPlayback();
void  SendHUDMessage_PopHudMode(void* camera);

// src: RTTI
class BleedoutCameraState
{
public:
    virtual void Unk00();
    virtual void ShouldHandleEvent();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Begin();
    virtual void End(); // slot 10

    uint8_t                unk008[0x178];
    NiAVObject* target; // 0x180
    uint8_t                effect[0x10]; // 0x188
};

// Virtual slot 10: drops the target, resets the camera offset, stops the effect and resets the camera.
void BleedoutCameraState::End()
{
    NiAVObject* old = target;
    if (old)
    {
        target = NULL;
        if (_InterlockedDecrement(&old->refCount) == 0)
        {
            old->DeleteThis();
        }
    }
    if (BSTSingletonSDMBase_pinstanceS_VATS)
    {
        VATS_SetMagicTimeSlowdown(BSTSingletonSDMBase_pinstanceS_VATS, 0.0f, 0.0f);
    }
    BSSoundHandle_Stop(effect);
    SendHUDMessage_PopHudMode(HUDMode_QVATSPlayback());
}
}   // namespace ns_BleedoutCameraState_End

// @f4 0x1412426c0  game/ai/camera/BleedoutCameraState.cpp:80
namespace ns_BleedoutCameraState_Update {
struct NiPoint4 {
  float x, y, z, w;
  NiPoint4 &operator=(const NiPoint4 &r) {
    set(r.x, r.y, r.z, r.w);
    return *this;
  }
  void set(float a, float b, float c, float d) {
    x = a;
    y = b;
    z = c;
    w = d;
  }
  bool equals(const NiPoint4 &rhs) const {
    int mask =
        _mm_movemask_ps(_mm_cmpeq_ps(_mm_load_ps(&x), _mm_load_ps(&rhs.x)));
    enum { allTrue = 0x80, allFalse = 0x20 };
    unsigned result = mask == 15 ? allTrue : mask == 0 ? allFalse : 0;
    return (result & allTrue) != 0;
  }
};
struct __declspec(align(16)) NiMatrix3 {
  NiPoint4 row[3];
  bool operator==(const NiMatrix3 &other) const {
    return row[0].equals(other.row[0]) && row[1].equals(other.row[1]) &&
           row[2].equals(other.row[2]);
  }
  NiMatrix3 &operator=(const NiMatrix3 &m) {
    for (unsigned i = 0; i < 3; ++i) {
      row[i] = m.row[i];
    }
    return *this;
  }
};
extern const NiMatrix3 NiMatrix3_IDENTITY;
struct NiQuaternion {
  float w, x, y, z;
  void FromEulerAnglesXYZ(float pitch, float roll, float yaw);
  void ToRotation(NiMatrix3 &rotation) const;
};
struct NiRefObject {
  virtual ~NiRefObject();
  virtual void DeleteThis();
  long references;
  void release() {
    unsigned int uRefs = _InterlockedDecrement(&references);
    if (!uRefs)
      DeleteThis();
  }
};
struct BSHandleRefObject : NiRefObject {
  void release() {
    if (!(_InterlockedDecrement(&references) & 0x3ff))
      DeleteThis();
  }
};
struct Actor {
  struct Methods {
    void *preceding[199];
    float (*GetHeading)(const Actor *);
  } *methods;
  char objectHeader[24];
  BSHandleRefObject handle;
  void release() { handle.release(); }
};
struct NiUpdateData {
  NiUpdateData()
      : time(0), camera(0), flags(0), renderObjects(0), fadeNodeDepth(0) {}
  float time;
  NiCamera* camera;
  unsigned flags, renderObjects, fadeNodeDepth;
};
struct NiTransform {
  NiMatrix3 rotate;
  NiPoint3 translate;
  float scale;
};
struct NiNode : NiRefObject {
  char sceneData[0x20];
  NiTransform local;
  void NiAVObject_Update(NiUpdateData &);
};
template <class T> struct NiPointer {
  T *ptr;
  NiPointer() : ptr(0) {}
  T *operator->() const { return ptr; }
  void release() {
    if (ptr) {
      ptr->release();
      ptr = 0;
    }
  }
};
struct PlayerCamera {
  bool GetCameraTarget(NiPointer<Actor> &);
  bool TESCamera_GetCameraRoot(NiPointer<NiNode> &);
};
struct TESCameraState;
template <class T> class BSTSmartPointer;
struct TESCameraState {
  virtual void Update(BSTSmartPointer<TESCameraState> &);
  char inputAndRefs[16];
  PlayerCamera *camera;
  unsigned stateID;
};
struct ThirdPersonState : TESCameraState {
  NiQuaternion rotation, animationRotation;
  NiPoint3 position;
  char thirdPersonData[0xe4];
};
struct BleedoutCameraState : ThirdPersonState {

  NiMatrix3 cameraRotation;
  float distance, pitch, headingOffset, startHeading;
  NiNode *targetNode;
  char blendState[8];
  bool useActor;
  void Update(BSTSmartPointer<TESCameraState> &);
  bool UpdateTranslation(NiPoint3 &position, const NiMatrix3 &rotation);
};
// src: RTTI BleedoutCameraState, TESCameraState virtual Update.
void BleedoutCameraState::Update(BSTSmartPointer<TESCameraState> &) {
  bool found = false;
  for (unsigned i = 0; !found && i < 4; ++i) {
    if (i || cameraRotation == NiMatrix3_IDENTITY) {
      NiQuaternion newRotation;
      if (!useActor) {
        newRotation.FromEulerAnglesXYZ(pitch, 0.0f, startHeading + 90.0f * i);
      } else {
        NiPointer<Actor> actor;
        float actorHeading = camera->GetCameraTarget(actor)
                                 ? actor->methods->GetHeading(actor.ptr)
                                 : 0.0f;
        newRotation.FromEulerAnglesXYZ(pitch, 0.0f, actorHeading + headingOffset);
        actor.release();
      }
      newRotation.ToRotation(cameraRotation);
    }
    found = UpdateTranslation(position, cameraRotation);
  }
  if (found) {
    NiPointer<NiNode> spcameraRoot;
    if (camera->TESCamera_GetCameraRoot(spcameraRoot)) {
      spcameraRoot->local.rotate = cameraRotation;
      spcameraRoot->local.translate = position;
      NiUpdateData update;
      spcameraRoot->NiAVObject_Update(update);
    }
    spcameraRoot.release();
  }
}
}   // namespace ns_BleedoutCameraState_Update

// @f4 0x141242b20  game/ai/camera/BleedoutCameraState.cpp:119
namespace ns_BleedoutCameraState_UpdateRotation {

class Actor;

struct ActorVtable {
    void* unused[0x638 / 8];
    float (__fastcall* getAngle)(Actor* self);
};

class Actor {
public:
    ActorVtable* vtable;
};

struct RefVtable {
    void* unused;
    void (__fastcall* destroy)(void* self);
};

struct RefCount {
    RefVtable* vtable;
    long count;
};

template <class T> class NiPointer {
public:
    T* ptr;
};

class PlayerCamera {
public:
    bool GetCameraTarget(NiPointer<Actor>& target) const;
};

class BleedoutCameraState {
public:
    void UpdateRotation(NiQuaternion& out, float angle) const;
};

namespace {

inline void releaseActor(NiPointer<Actor>& p)
{
    Actor* actor = p.ptr;
    if (!actor)
        return;
    RefCount* rc = (RefCount*)((char*)actor + 0x20);
    long prev = _InterlockedExchangeAdd(&rc->count, -1L);
    if (((prev - 1) & 0x3ff) == 0)
        rc->vtable->destroy(rc);
}

}

// src: PC_PDB_2019 0x141242b20
void BleedoutCameraState::UpdateRotation(NiQuaternion& arRotation, float afHeadingOffset) const
{
    const char* self = (const char*)this;
    if (!*(const bool*)(self + 0x190))
    {
        float a = afHeadingOffset + *(const float*)(self + 0x17c);
        arRotation.FromEulerAnglesXYZ(*(const float*)(self + 0x174), 0.0f, a);
    }
    else
    {
        PlayerCamera* cam = *(PlayerCamera**)(self + 0x18);
        NiPointer<Actor> spTarget;
        spTarget.ptr = 0;
        float y = cam->GetCameraTarget(spTarget) ? spTarget.ptr->vtable->getAngle(spTarget.ptr) : 0.0f;
        float a = y + *(const float*)(self + 0x178);
        arRotation.FromEulerAnglesXYZ(*(const float*)(self + 0x174), 0.0f, a);
        releaseActor(spTarget);
    }
}
}   // namespace ns_BleedoutCameraState_UpdateRotation

// @f4 0x141242d50  bsmain/BSQueuedResourceCollection.h:216
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool BleedoutCameraState_lambda_c62d7731_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *appObject, *apValue);
	return false;
}

// @f4 0x141242dd0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BleedoutCameraState_lambda_8d940afe_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool BleedoutCameraState_lambda_8d940afe_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_BleedoutCameraState_lambda_8d940afe_operator_call

// @f4 0x141242e60  bsmain/BSQueuedResourceCollection.h:251
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool BleedoutCameraState_lambda_bc19f360_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, handle);
    return true;
}

// @f4 0x141242e80  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BleedoutCameraState_lambda_bc19f360_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* owner, void* entry);

bool BleedoutCameraState_lambda_bc19f360_helper_func_cdecl(void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BleedoutCameraState_lambda_bc19f360_helper_func_cdecl

// @f4 0x141242ed0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BleedoutCameraState_lambda_59ffb4d4_operator_call {
extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

// src: PDB 1.10.155 - BSResource::Entry ref-count control word
struct ResourceEntryCtrl {
    volatile unsigned int Value;  // offset 0x0c in ResourceEntry
};

// src: PDB 1.10.155 - BSResource::Entry<...>
struct ResourceEntry {
    char pad0[0x0c];
    ResourceEntryCtrl Ctrl;
};

// src: PDB 1.10.155 - BSResource::EntryDBBase<...>::ForceLoadEntry
extern "C" void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* dbBase, ResourceEntry* entry);

// src: PDB 1.10.155 - <lambda_59ffb4d4bcb008064cf6b854ab424193>::operator()
char BleedoutCameraState_lambda_59ffb4d4_operator_call(void* aHandle, ResourceEntry** a2)
{
    ResourceEntry* entry = *a2;
    unsigned __int64 instance = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    unsigned int state = entry->Ctrl.Value & 0x70000000u;
    state += 0xF0000000u;
    if ((state & 0xEFFFFFFFu) == 0) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB((void*)(instance + 0x100), entry);
        (void)entry->Ctrl.Value;
    }
    return 1;
}
}   // namespace ns_BleedoutCameraState_lambda_59ffb4d4_operator_call

// @f4 0x141242f20  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BleedoutCameraState_lambda_59ffb4d4_helper_func_cdecl(ManagedObject* const& object)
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

// @f4 0x142ac2940  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BleedoutCameraState {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BleedoutCameraState();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BleedoutCameraState() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BleedoutCameraState);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BleedoutCameraState

// @f4 0x142ac2970  bsmain/bspointerhandlemanager.h:614
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BleedoutCameraState()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142ac2980  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BleedoutCameraState {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BleedoutCameraState();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BleedoutCameraState()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BleedoutCameraState);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BleedoutCameraState

// @f4 0x142ac2990  bsresource/bsresourcestreamer.h:162
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BleedoutCameraState();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BleedoutCameraState()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BleedoutCameraState);
}

// @f4 0x142ac29a0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BleedoutCameraState {
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BleedoutCameraState();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BleedoutCameraState()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BleedoutCameraState);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BleedoutCameraState

// @f4 0x142ac29b0  bscore/bscoremath.h:47
extern float DEG_1_BleedoutCameraState;
extern float real_41700000;
extern float DEG_15_BleedoutCameraState;

void init_DEG_15_BleedoutCameraState()
{
	DEG_15_BleedoutCameraState = real_41700000 * DEG_1_BleedoutCameraState;
}

// @f4 0x142ac29d0  bscore/bscoremath.h:44
namespace ns_init_DEG_1_BleedoutCameraState {
extern float DEG_TO_RAD_BleedoutCameraState;
extern float DEG_1_BleedoutCameraState;

void init_DEG_1_BleedoutCameraState()
{
    DEG_1_BleedoutCameraState = DEG_TO_RAD_BleedoutCameraState;
}
}   // namespace ns_init_DEG_1_BleedoutCameraState

// @f4 0x142ac29f0  bscore/bscoremath.h:49
extern float DEG_1_BleedoutCameraState;
extern float real_42340000;
extern float DEG_45_BleedoutCameraState;

void init_DEG_45_BleedoutCameraState()
{
	DEG_45_BleedoutCameraState = real_42340000 * DEG_1_BleedoutCameraState;
}

// @f4 0x142ac2a10  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_BleedoutCameraState[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BleedoutCameraState()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BleedoutCameraState, 0);
}

// @f4 0x142ac2a20  bshavok/bhkconvert.h:58
extern float fHk2BSScaleSC_BleedoutCameraState;
extern float fBS2HkScaleSC_BleedoutCameraState;

float init_bhkConvert_fBS2HkScaleSC_BleedoutCameraState()
{
    fBS2HkScaleSC_BleedoutCameraState = 1.0f / fHk2BSScaleSC_BleedoutCameraState;
    return 1.0f / fHk2BSScaleSC_BleedoutCameraState;
}

// @f4 0x142ac2a40  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BleedoutCameraState {
extern float DEG_15_BleedoutCameraState;
extern float fMaxAngleToConsiderForwardC_BleedoutCameraState;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_BleedoutCameraState()
{
    fMaxAngleToConsiderForwardC_BleedoutCameraState = DEG_15_BleedoutCameraState;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BleedoutCameraState

// @f4 0x142ac2a60  bspathfinding/MovementDefines.h:205
extern float DEG_1_BleedoutCameraState;
extern float fSmallAngleS_BleedoutCameraState;

void init_Movement_Constants_fSmallAngleS_BleedoutCameraState()
{
    fSmallAngleS_BleedoutCameraState = DEG_1_BleedoutCameraState;
}

// @f4 0x142ac2a80  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BleedoutCameraState {
extern float DEG_1_BleedoutCameraState;
extern float fSmallAngleSpeedS_BleedoutCameraState;

void init_Movement_Constants_fSmallAngleSpeedS_BleedoutCameraState()
{
    fSmallAngleSpeedS_BleedoutCameraState = DEG_1_BleedoutCameraState;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BleedoutCameraState

// @f4 0x142ac2b00  bshavok/bhkconvert.h:61
extern float fBS2HkScaleSC_BleedoutCameraState;
extern float vBS2HkScaleSC_BleedoutCameraState;
extern float vBS2HkScaleSC_m128_f32_1_BleedoutCameraState;
extern float vBS2HkScaleSC_m128_f32_2_BleedoutCameraState;

void init_bhkConvert_vBS2HkScaleSC_BleedoutCameraState()
{
	vBS2HkScaleSC_BleedoutCameraState = fBS2HkScaleSC_BleedoutCameraState;
	vBS2HkScaleSC_m128_f32_1_BleedoutCameraState = fBS2HkScaleSC_BleedoutCameraState;
	vBS2HkScaleSC_m128_f32_2_BleedoutCameraState = fBS2HkScaleSC_BleedoutCameraState;
}

// @f4 0x142ac2b30  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_BleedoutCameraState {
extern float fHk2BSScaleSC_BleedoutCameraState;
extern float vHk2BSScaleSC_BleedoutCameraState;
extern float vHk2BSScaleSC_m128_f32_1_BleedoutCameraState;
extern float vHk2BSScaleSC_m128_f32_2_BleedoutCameraState;

void init_bhkConvert_vHk2BSScaleSC_BleedoutCameraState()
{
	vHk2BSScaleSC_BleedoutCameraState = fHk2BSScaleSC_BleedoutCameraState;
	vHk2BSScaleSC_m128_f32_1_BleedoutCameraState = fHk2BSScaleSC_BleedoutCameraState;
	vHk2BSScaleSC_m128_f32_2_BleedoutCameraState = fHk2BSScaleSC_BleedoutCameraState;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_BleedoutCameraState

// @f4 0x142bee5a0
extern "C" extern NiPtrElem BSTSingletonSDMBase_pinstanceS_Pathing[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray() {
    int i = 0x1fffff;
    NiPtrElem* p = BSTSingletonSDMBase_pinstanceS_Pathing;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}

// @f4 0x142bee600
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BleedoutCameraState {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BleedoutCameraState()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BleedoutCameraState

// @f4 0x142bee610
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BleedoutCameraState()
{
}

// @f4 0x142bee620
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BleedoutCameraState {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BleedoutCameraState()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BleedoutCameraState
