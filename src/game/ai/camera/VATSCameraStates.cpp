// Functions of game/ai/camera/VATSCameraStates in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiRefObject.h"
#include <intrin.h>
#include "NiPoint3.h"
#include "Actor.h"
#include <string.h>
#include <math.h>
#include "BSTArray.h"
#include <new>
#include <xmmintrin.h>
#include "TESForm.h"
#include "MemoryManager.h"
#include "shared/Form.h"
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "shared/RegistryHost.h"
#include "shared/RegistryKey.h"
#include "NiMatrix3.h"
#include "shared/HandleRefObject.h"
#include "NiPointer.h"
#include "NiTransform.h"
#include "BSHandleRefObject.h"
#include "types/PlayerCamera.h"
#include "NiPoint2.h"
#include "enums/BSContainer.h"

// @f4 0x14083e400  bsmain/BSQueuedResourceCollection.h:216
namespace ns_VATSCameraStates_lambda_3917b636_operator_call {
class RegistryItem;

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_BSModelDB;  // the host singleton

void BSResource_Streamer_RescheduleEntry_NiNode(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool VATSCameraStates_lambda_3917b636_operator_call(const RegistryKey* key, RegistryItem* const& aHandle)
{
    RegistryItem* entry = aHandle;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_VATSCameraStates_lambda_3917b636_operator_call

// @f4 0x14083e450  bsmain/BSQueuedResourceCollection.h:251
namespace ns_VATSCameraStates_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool VATSCameraStates_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_VATSCameraStates_lambda_4b841932_operator_call

// @f4 0x14083e830  game/ai/camera/VATSCameraStates.cpp:147
namespace ns_VATSCamera_ModFuncLookAtObject_Execute {
// src: PC_PDB_2019 0x14083e830
// VATSCamera::ModFuncLookAtObject::Execute:
// aim the camera rotation and field of view at the tracked object, then apply
// the first-person offset when the player is riding a moving object.


class NiAVObject
{
public:
    char acPad[0xa0];
    NiPoint3 kWorldTranslation;
};

class NiPointerNiAVObject
{
public:
    NiAVObject* m_pObject;
};


class StateOutput
{
public:
    NiMatrix3 kRotation;
    NiPoint3 kTranslation;
    float fFOV;
};

extern "C" const float fDefaultFOV_uValue_str;
extern "C" Actor* pPlayer_2;
extern "C" PlayerCamera* BSTSingletonSDMBase_pinstanceS_PlayerCamera;

extern "C" float MovementUtils_ComputePitchFromVector(const NiPoint3& rkVector);
extern "C" float MovementUtils_ComputeHeadingFromVector(const NiPoint3& rkVector);
extern "C" void NiMatrix3_FromEulerAnglesZXY(NiMatrix3* pkMatrix, float f0, float f1, float f2);
extern "C" bool Actor_IsOnMovingObject(Actor* pkActor, bool bCheck);
extern "C" void PlayerCamera_Get1stPersonCameraPosition(PlayerCamera* pkCamera, NiPoint3& rkPosition);


inline void ApplyMovingOffset(bool bMoving, NiPoint3& rkPosition)
{
    if (!bMoving)
        return;
    PlayerCamera_Get1stPersonCameraPosition(BSTSingletonSDMBase_pinstanceS_PlayerCamera, rkPosition);
    Actor* pkActor = pPlayer_2;
    rkPosition.x += pkActor->data.Location.x;
    rkPosition.y += pkActor->data.Location.y;
    rkPosition.z += pkActor->data.Location.z;
}

extern "C" void VATSCamera_ModFuncLookAtObject_Execute(StateOutput& arOutput, const NiPointerNiAVObject& arspInput)
{
    NiAVObject* pkObject = arspInput.m_pObject;
    if (pkObject == 0)
        return;

    float fDx = pkObject->kWorldTranslation.x - arOutput.kTranslation.x;
    float fDz = pkObject->kWorldTranslation.z - arOutput.kTranslation.z;
    float fDy = pkObject->kWorldTranslation.y - arOutput.kTranslation.y;
    NiPoint3 partDir;
    partDir.x = fDx;
    partDir.y = fDy;
    partDir.z = fDz;

    float fPitch = MovementUtils_ComputePitchFromVector(partDir);
    float fNegPitch = -fPitch;
    float fHeading = MovementUtils_ComputeHeadingFromVector(partDir);
    NiMatrix3_FromEulerAnglesZXY(&arOutput.kRotation, fHeading, fNegPitch, 0.0f);
    arOutput.fFOV = fDefaultFOV_uValue_str;

    ApplyMovingOffset(Actor_IsOnMovingObject(pPlayer_2, false), arOutput.kTranslation);
}
}   // namespace ns_VATSCamera_ModFuncLookAtObject_Execute

// @f4 0x14083e940  game/ai/camera/VATSCameraStates.cpp:168
namespace ns_VATSCamera_ModFuncLookAtEuler_Execute {

namespace VATSCamera {
    struct StateOutput {
        NiMatrix3 Rotation;
        NiPoint3 Translation;
        float fFOV;
    };

    struct ModFuncLookAtEuler {
        static void Execute(StateOutput& arOutput, const NiPoint3& arInput);
    };
}

struct MovingActor {
    char pad00[0xd0];
    float x;
    float y;
    float z;
};

void NiMatrix3_FromEulerAnglesZXY(NiMatrix3* matrix, float x, float y, float z);
bool Actor_IsOnMovingObject(MovingActor* actor, bool check);
void PlayerCamera_Get1stPersonCameraPosition(void* camera, NiPoint3* out);

extern MovingActor* pPlayer_2;
extern void* BSTSingletonSDMBase_pinstanceS_PlayerCamera;

// src: PC_PDB_2019 0x14083e940
void VATSCamera::ModFuncLookAtEuler::Execute(StateOutput& arOutput, const NiPoint3& arInput)
{
    NiMatrix3* output = &arOutput.Rotation;
    NiMatrix3_FromEulerAnglesZXY(output, arInput.z, arInput.x, arInput.y);
    if (Actor_IsOnMovingObject(pPlayer_2, false)) {
        PlayerCamera_Get1stPersonCameraPosition(BSTSingletonSDMBase_pinstanceS_PlayerCamera, (NiPoint3*)((uint8_t*)output + 0x30));
        MovingActor* actor = pPlayer_2;
        NiPoint3* translation = (NiPoint3*)((uint8_t*)output + 0x30);
        translation->x = translation->x + actor->x;
        translation->y = translation->y + actor->y;
        translation->z = translation->z + actor->z;
    }
}
}   // namespace ns_VATSCamera_ModFuncLookAtEuler_Execute

// @f4 0x14083e9d0  game/ai/camera/VATSCameraStates.cpp:180
// src: PDB 1.10.155 (names and layouts of this function and its classes)
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)



struct VATSCamera_StateOutput
{
    NiMatrix3 matrix;
};

void VATSCamera_ModFuncInputLookAt_Execute(VATSCamera_StateOutput& arOutput, const NiPoint2& arInput)
{
    NiPoint3 currentEuler;
    arOutput.matrix.ToEulerAnglesZYX(currentEuler.z, currentEuler.y, currentEuler.x);
    currentEuler.x -= arInput.y;
    currentEuler.z += arInput.x;
    arOutput.matrix.FromEulerAnglesZXY(currentEuler.z, currentEuler.x, currentEuler.y);
}

// @f4 0x14083ea70  game/ai/camera/VATSCameraStates.cpp:201
namespace ns_VATSCamera_ModFuncFOVSpring_Execute {
struct DampedPosition
{
    float position;
    float velocity;
    float stiffness;
    float timeStep;
};

struct StateOutput
{
    uint8_t controllerState[0x3c];
    float position;
};

void BSSpring_SpringState_float_Simulate(DampedPosition* spring, float timeStep, const float* target);

void VATSCamera_ModFuncFOVSpring_Execute(StateOutput* arOutput, DampedPosition* arInput)
{
    float& position = arOutput->position;
    BSSpring_SpringState_float_Simulate(arInput, arInput->timeStep, &position);
    memcpy(&position, &arInput->position, sizeof(position));
}
}   // namespace ns_VATSCamera_ModFuncFOVSpring_Execute

// @f4 0x14083eab0  game/ai/camera/VATSCameraStates.cpp:208
namespace ns_VATSCamera_ModFuncEulerAngleSpring_Execute {
class NiPoint3 {
public:
    float components[3];
};


namespace BSSpring {
template <class T> class SpringState {
public:
    void Simulate(float seconds, const T& target);

    T position;
    T velocity;
    float stiffness;
};
}

extern const NiPoint3 NiPoint3_ZERO;

class VATSCamera {
public:
    struct StateOutput {
        NiMatrix3 rotation;
    };

    template <class T> class ModFuncSpringData : public BSSpring::SpringState<T> {
    public:
        float deltaTime;
    };

    struct ModFuncEulerAngleSpring {
        static void Execute(StateOutput& output, ModFuncSpringData<NiPoint3>& spring);
    };
};

// src: PC_PDB_2019 0x14083eab0
void VATSCamera::ModFuncEulerAngleSpring::Execute(StateOutput& arOutput, ModFuncSpringData<NiPoint3>& arInput) {
    NiPoint3 eulerRotation;
    arOutput.rotation.ToEulerAnglesZYX(eulerRotation.components[2], eulerRotation.components[1], eulerRotation.components[0]);
    const float pi = 3.14159265358979323846f;
    const float negativePi = -pi;
    const float fullTurn = 2.0f * pi;
    for (unsigned int axis = 0; axis < 3; ++axis) {
        float difference = arInput.position.components[axis] - eulerRotation.components[axis];
        if (difference > pi) {
            difference = fmodf(difference - negativePi, fullTurn) - pi;
        } else if (!(difference >= negativePi)) {
            difference = fmodf(difference - negativePi, fullTurn) + pi;
        }
        arInput.position.components[axis] = difference;
    }
    arInput.Simulate(arInput.deltaTime, NiPoint3_ZERO);
    for (unsigned int axis = 0; axis < 3; ++axis) {
        eulerRotation.components[axis] += arInput.position.components[axis];
    }
    arOutput.rotation.FromEulerAnglesZXY(eulerRotation.components[2], eulerRotation.components[0], eulerRotation.components[1]);
}
}   // namespace ns_VATSCamera_ModFuncEulerAngleSpring_Execute

// @f4 0x14083ebf0  game/ai/camera/VATSCameraStates.cpp:234
namespace ns_VATSCamera_BaseState_dtor {
// The array halves' destructors.  src: BSTArray.h note
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// A BSTArray: the heap block, then the count.  src: modding community (BSTArray layout)
struct HeapArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    // Frees the block and tears both halves down.
    void Destroy()
    {
        if (heap.data) {
            heap.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&heap);
    }
};

// src: RTTI VATSCamera::BaseState
extern void* VATSCamera_BaseState_vftable[];

// src: RTTI VATSCamera::BaseState
struct BaseState {
    void** vtable;
    HeapArray array;

    void VATSCamera_BaseState_dtor();
};

// The visitor's destructor body: back to its own vtable, then the array is torn down.
void BaseState::VATSCamera_BaseState_dtor()
{
    vtable = VATSCamera_BaseState_vftable;
    array.Destroy();
}
}   // namespace ns_VATSCamera_BaseState_dtor

// @f4 0x14083ec40  game/ai/camera/VATSCameraStates.cpp:237
// Does nothing (an empty override or callback).
void VATSCamera_BaseState_PreUpdate()
{
}

// @f4 0x14083ec50  game/ai/camera/VATSCameraStates.cpp:242
namespace ns_VATSCamera_BaseState_Update {
class ModifierBase
{
public:
    virtual void Call(void* object);
};

class BaseState
{
public:
    void VATSCamera_BaseState_Update(void* object);

    uint8_t Call[0x8];
    ModifierBase** items;
    uint8_t unknown010[0x8];
    uint32_t count;
};

void BaseState::VATSCamera_BaseState_Update(void* arCurrentData)
{
    ModifierBase** begin = count == 0 ? 0 : items;
    ModifierBase** end = count == 0 ? 0 : items + count;
    for (ModifierBase** element = begin; element != end; ++element)
    {
        ModifierBase* item = *element;
        item->Call(arCurrentData);
    }
}
}   // namespace ns_VATSCamera_BaseState_Update

// @f4 0x14083ecb0  game/ai/camera/VATSCameraStates.cpp:247
// Does nothing (an empty override or callback).
void VATSCamera_BaseState_PostUpdate()
{
}

// @f4 0x14083ecc0  game/ai/camera/VATSCameraStates.cpp:250
// Does nothing (an empty override or callback).
void VATSCamera_BaseState_Deactivate()
{
}

// @f4 0x14083ecd0  game/ai/camera/VATSCameraStates.cpp:259
namespace ns_VATSCamera_StationaryCameraState_ctor {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator*);
void BSTArrayBase_ctor(BSTArrayBase*);
bool BSTArrayBase_SetAllocSize(BSTArrayBase* apArray, const BSTArrayBase::IAllocatorFunctor& arAllocator,
                   uint32_t auiCapacity, uint32_t auiNewCapacity, uint32_t auiItemSize);

class NiPoint3 {
public:
    NiPoint3(const NiPoint3& arPoint) { x = arPoint.x; y = arPoint.y; z = arPoint.z; }
    float x, y, z;
};

class __declspec(align(16)) NiPoint4 {
public:
    float x, y, z, w;
};

class NiMatrix3 {
public:
    NiMatrix3(const NiMatrix3& arMat)
    {
        _mm_store_ps(&m_pEntry[0].x, _mm_load_ps(&arMat.m_pEntry[0].x));
        _mm_store_ps(&m_pEntry[1].x, _mm_load_ps(&arMat.m_pEntry[1].x));
        _mm_store_ps(&m_pEntry[2].x, _mm_load_ps(&arMat.m_pEntry[2].x));
    }
    NiPoint4 m_pEntry[3];
};

extern const NiMatrix3 NiMatrix3_IDENTITY;   // identity matrix
extern const NiPoint3 NiPoint3_ZERO;    // zero point

template <class T>
class BSTArray {
public:
    BSTArray() { BSTArrayHeapAllocator_ctor(&kAllocator); BSTArrayBase_ctor(&kBase); }
    // Makes room for at least auiCount items.
    bool Reserve(uint32_t auiCount)
    {
        return BSTArrayBase_SetAllocSize(&kBase, BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&kAllocator), kAllocator.capacity, auiCount, sizeof(T));
    }
    void Push(const T& arItem)
    {
        uint32_t uiIndex = kBase.AddUninitialized(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&kAllocator), kAllocator.capacity, sizeof(T));
        if (uiIndex != 0xFFFFFFFFu)
            new (static_cast<T*>(kAllocator.data) + uiIndex) T(arItem);
    }

    BSTArrayHeapAllocator kAllocator;
    BSTArrayBase kBase;
};

namespace VATSCamera {

struct ModFuncStateCopy;

struct StateOutput {
    StateOutput() : kRotate(NiMatrix3_IDENTITY), kTranslate(NiPoint3_ZERO), fFOV(0.0f) {}
    NiMatrix3 kRotate;    // field names are guesses
    NiPoint3 kTranslate;
    float fFOV;
};

struct ModifierBase {
    virtual void UnknownVirtual0();
};

template <class Func, class Output>
struct Modifier : ModifierBase {
    Modifier(Output& arOutput) : pOutput(&arOutput) {}
    Output* pOutput;
};

class BaseState {
public:
    BaseState() {}
    virtual void UnknownVirtual0();

    BSTArray<ModifierBase*> kModifiers;  // name is a guess
};

class StationaryCameraState : public BaseState {
public:
    StationaryCameraState();

    StateOutput StateData;
    Modifier<ModFuncStateCopy, StateOutput> CopyStateMod;
};

// src: PC_PDB_2019 0x14083ecd0
StationaryCameraState::StationaryCameraState()
    : CopyStateMod(StateData)
{
    kModifiers.Reserve(1);
    kModifiers.Push(&CopyStateMod);
}

}
}   // namespace ns_VATSCamera_StationaryCameraState_ctor

// @f4 0x14083eea0  game/ai/camera/VATSCameraStates.cpp:275
// src: modding community (TESObjectREFR: its BSHandleRefObject reference count at +0x28)
struct CountedReference28 {
    char unk00[0x28];
    volatile long refCount;  // 28
};

// src: reasoned name. A held reference, an empty word and an extra value.
struct HeldReferenceEntry {
    CountedReference28* reference;  // 00
    void* unk08;                    // 08
    void* extra;                    // 10
};

// src: reasoned name. Fills the entry: takes a reference to the source's object, clears the middle word and stores
// the extra value.
HeldReferenceEntry* VATSCamera_LookAtCameraState_Data_ctor_TESObjectREFR(HeldReferenceEntry* entry, CountedReference28* const* source, void* extra)
{
    entry->reference = *source;
    CountedReference28* reference = *source;
    if (reference) {
        _InterlockedIncrement(&reference->refCount);
    }
    entry->reference = reference;
    entry->unk08 = 0;
    entry->extra = extra;
    return entry;
}

// @f4 0x14083eed0  game/ai/camera/VATSCameraStates.cpp:278
// src: reasoned name. An object with its reference count at +8.
struct CountedObject8 {
    void* unk00;
    volatile long refCount;  // 08
};

// src: reasoned name. An empty word, a held object and an extra value.
struct HeldObjectEntry {
    void* unk00;              // 00
    CountedObject8* object;   // 08
    void* extra;              // 10
};

// src: reasoned name. Fills the entry: clears the first word, takes a reference to the source's object and stores
// the extra value.
HeldObjectEntry* VATSCamera_LookAtCameraState_Data_ctor_NiAVObject(HeldObjectEntry* entry, CountedObject8* const* source, void* extra)
{
    entry->unk00 = 0;
    entry->object = *source;
    CountedObject8* object = *source;
    if (object) {
        _InterlockedIncrement(&object->refCount);
    }
    entry->object = object;
    entry->extra = extra;
    return entry;
}

// @f4 0x14083ef00  game/ai/camera/VATSCameraStates.cpp:280
namespace ns_VATSCamera_LookAtCameraState_Data_dtor {
// The handle-refcount base of a reference.  src: reasoned name
class BSHandleRefObject {
public:
    virtual void v0();
    virtual void DeleteThis();      // slot 1
    volatile long m_uiRefCount;     // +0x08
};

// A scene-graph object, released through its own refcount.  src: reasoned name
class NiAVObject {
public:
    virtual void v0();
    virtual void DeleteThis();      // slot 1
    volatile long m_uiRefCount;     // +0x08
};

// A placed reference; its handle-refcount base sits at +0x20.  src: reasoned name
class TESObjectREFR {
public:
    uint8_t m_pad000[0x20];
    BSHandleRefObject m_handleRef;  // +0x20
};

class VATSCamera {
public:
    class LookAtCameraState {
    public:
        // The look-at state's targets.  src: PC_PDB_2019 0x14083ef00
        struct Data {
            TESObjectREFR* m_pRefr;    // +0x00
            NiAVObject* m_pObj;        // +0x08
            const void* m_state;       // +0x10
            ~Data();
        };
    };
};

// Releases both targets.
VATSCamera::LookAtCameraState::Data::~Data()
{
    NiAVObject* pObj = m_pObj;
    if (pObj)
    {
        long refs = _InterlockedDecrement(&pObj->m_uiRefCount);
        if (refs == 0)
            pObj->DeleteThis();
    }

    TESObjectREFR* pRefr = m_pRefr;
    if (pRefr)
    {
        BSHandleRefObject* pRef = &pRefr->m_handleRef;
        long refs = _InterlockedDecrement(&pRef->m_uiRefCount);
        if ((refs & 0x3ff) == 0)
            pRef->DeleteThis();
    }
}
}   // namespace ns_VATSCamera_LookAtCameraState_Data_dtor

// @f4 0x14083f2f0  game/ai/camera/VATSCameraStates.cpp:304
namespace ns_VATSCamera_LookAtCameraState_dtor {
struct LookAtCameraState;
struct NiAVObject;
struct TESObjectREFR;
struct NiRefObject;

struct LookAtCameraState
{
    void* m0; // +0x0
    void* m8; // +0x8
    uint8_t pad10[0x8];
    int m18; // +0x18
    uint8_t pad1c[0x4];
    TESObjectREFR* m20; // +0x20
    NiAVObject* __restrict m28; // +0x28
};

struct NiAVObject
{
    virtual void vf0();
    virtual void* DeleteThis();
    uint32_t m_uiRefCount; // +0x8
};

struct TESObjectREFR
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct NiRefObject
{
    virtual void vf0();
    virtual void* DeleteThis();
    int m_uiRefCount; // +0x8
};


extern unsigned char VATSCamera_BaseState_vftable[];
extern unsigned char VATSCamera_LookAtCameraState_vftable[];
void* BSTArrayBase_dtor(void*);
void* BSTArrayHeapAllocator_Deallocate(void*);
void BSTArrayHeapAllocator_dtor(void*);

void VATSCamera_LookAtCameraState_dtor(LookAtCameraState* apArg1)
{
    apArg1->m0 = VATSCamera_LookAtCameraState_vftable;
    if (apArg1->m28 != 0)
    {
        NiAVObject* value;
        value = apArg1->m28;
        long count0 = _InterlockedDecrement((long*)&apArg1->m28->m_uiRefCount);
        if (count0 == 0)
        {
            value->DeleteThis();
        }
    }
    int value6 = -1;
    if (apArg1->m20 != 0)
    {
        NiRefObject* __restrict sub = (NiRefObject*)&apArg1->m20->m20;
        long result2 = _InterlockedDecrement((long*)&sub->m_uiRefCount);
        if (0 == ((result2) & 0x3ff))
        {
            sub->DeleteThis();
        }
        value6 = result2;
    }
    (&apArg1->m0)[0] = VATSCamera_BaseState_vftable;
    if (apArg1->m8 != 0)
    {
        BSTArrayHeapAllocator_Deallocate(&apArg1->m8);
        apArg1->m18 = 0;
    }
    BSTArrayBase_dtor(&apArg1->m18);
    BSTArrayHeapAllocator_dtor(&apArg1->m8);
}
}   // namespace ns_VATSCamera_LookAtCameraState_dtor

// @f4 0x14083f390  game/ai/camera/VATSCameraStates.cpp:309
namespace ns_VATSCamera_LookAtCameraState_Activate {
struct NiPoint3 {
    float x, y, z;
    NiPoint3 &operator=(const NiPoint3 &other) {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }
};
struct NiPoint4 {
    float x, y, z, w;
    void Set(float newX, float newY, float newZ, float newW) {
        x = newX;
        y = newY;
        z = newZ;
        w = newW;
    }
    NiPoint4 &operator=(const NiPoint4 &other) {
        Set(other.x, other.y, other.z, other.w);
        return *this;
    }
};
struct __declspec(align(16)) NiMatrix3 {
    NiPoint4 row[3];
    NiMatrix3 &operator=(const NiMatrix3 &other) {
        for (int i = 0; i < 3; ++i) {
            const NiPoint4 &source = other.row[i];
            row[i] = source;
        }
        return *this;
    }
};
struct NiTransform {
    NiMatrix3 rotate;
    NiPoint3 translate;
    float scale;
};
extern const NiPoint3 NiPoint3_ZERO;

struct NiAVObject {
    virtual ~NiAVObject();
    virtual void deleteThis();
    long m_uiRefCount;
    void retain() { _InterlockedIncrement(&m_uiRefCount); }
    long release() {
        const long remaining = _InterlockedDecrement(&m_uiRefCount);
        if (!remaining)
            deleteThis();
        return remaining;
    }
};
struct HandleRef : NiAVObject {
    void release() {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            deleteThis();
    }
};
struct TESObjectREFR {
    unsigned char form[32];
    HandleRef handle;
    void retain() { handle.retain(); }
    void release() { handle.release(); }
};
template <class T> struct CameraPointer {
    T *ptr;
    void set(T *value) {
        T *previous = ptr;
        if (previous != value) {
            if (value)
                value->retain();
            ptr = value;
            if (previous)
                previous->release();
        }
    }
};
bool VATSCamera_GetBoundValues(TESObjectREFR *, NiPoint3 &, float &);
struct Data {
    TESObjectREFR *target;
    NiAVObject *node;
    const NiTransform *transform;
};
template <class T> struct CameraSpring {
    T position, velocity;
    float stiffness, elapsed;
};
class VATSCamera {
  public:
    struct LookAtCameraState;
};

// src: RTTI LookAtCameraState and its camera modifier types
struct VATSCamera::LookAtCameraState {
    void Activate(const Data &input);
    unsigned char baseState[32];
    CameraPointer<TESObjectREFR> target;
    CameraPointer<NiAVObject> node;
    CameraSpring<NiPoint3> angles;
    CameraSpring<float> fov;
    unsigned char modifierData[32];
    NiTransform transform;
    NiPoint3 center, direction;
    float targetScale, radius, speed, targetWeight;
};

void VATSCamera::LookAtCameraState::Activate(const Data &arData) {
    angles.position = NiPoint3_ZERO;
    angles.velocity = NiPoint3_ZERO;
    angles.stiffness = 1;
    fov.position = 0;
    fov.velocity = 0;
    fov.stiffness = 1;
    center = NiPoint3_ZERO;
    direction = NiPoint3_ZERO;
    targetScale = 1;
    radius = 0;
    speed = 0;
    targetWeight = 1;
    node.set(0);
    target.set(0);
    transform = *arData.transform;
    if (arData.target) {
        target.set(arData.target);
        NiPoint3 targetCenter;
        float ftargetMaxExtent;
        if (VATSCamera_GetBoundValues(target.ptr, targetCenter, ftargetMaxExtent)) {
            center = targetCenter;
            radius = ftargetMaxExtent;
        }
    } else if (arData.node) {
        node.set(arData.node);
    }
}
}   // namespace ns_VATSCamera_LookAtCameraState_Activate

// @f4 0x14083f650  game/ai/camera/VATSCameraStates.cpp:342
namespace ns_VATSCamera_LookAtCameraState_PreUpdate {
struct CameraAngles {
    float first;
    float second;
    float third;
};

struct StateOutput {
    float rotation[3][4];
    float translation[3];
    float scale;
    void GetAngles(CameraAngles& output) const;
};

void NiMatrix3_ToEulerAnglesZYX(const StateOutput* transform, float& third, float& second, float& first);
inline void StateOutput::GetAngles(CameraAngles& output) const
{
    NiMatrix3_ToEulerAnglesZYX(this, output.third, output.second, output.first);
}

extern float fVATSLookAtPositionSpring_uValue_str;
extern float fVATSLookAtExtentSpring_uValue_str;
extern float fVATSRotationSpring_uValue_str;
extern float fVATSFOVSpring_uValue_str;

namespace VATSCamera {

struct LookAtCameraState {
    char unknown0[0x30];
    CameraAngles angles;
    char unknown1[0xc];
    float angleResponse;
    float angleTime;
    float scale;
    char unknown2[4];
    float positionResponse;
    float positionTime;
    char unknown3[0x18];
    float transitionTime;
    char unknown4[0x5c];
    float firstSetting;
    char unknown5[8];
    float secondSetting;

    void PreUpdate(const StateOutput* transform, float duration);
};

void LookAtCameraState::PreUpdate(const StateOutput* arPrevState, float afTimeDelta)
{
    firstSetting = fVATSLookAtPositionSpring_uValue_str;
    secondSetting = fVATSLookAtExtentSpring_uValue_str;
    transitionTime = afTimeDelta;
    angleResponse = fVATSRotationSpring_uValue_str;
    arPrevState->GetAngles(angles);
    angleTime = afTimeDelta;
    positionResponse = fVATSFOVSpring_uValue_str;
    scale = arPrevState->scale;
    positionTime = afTimeDelta;
}

}
}   // namespace ns_VATSCamera_LookAtCameraState_PreUpdate

// @f4 0x14083f8b0  game/ai/camera/VATSCameraStates.cpp:374
namespace ns_VATSCamera_ActorLookCameraState_dtor {
class BSTArrayHeapAllocator_dtor_ : public BSTArrayHeapAllocator
{
public:
    ~BSTArrayHeapAllocator_dtor_() throw();
};

struct BSTArrayBase_dtor_ : public BSTArrayBase
{
    ~BSTArrayBase_dtor_() throw();
};

class StateArray : public BSTArrayHeapAllocator_dtor_, public BSTArrayBase_dtor_
{
public:
    ~StateArray() throw()
    {
        if (data)
        {
            Deallocate();
            size = 0;
        }
    }
};


class TargetObject
{
public:
    virtual void Unknown00();
    char pad008[0x18];
    HandleRefObject handleRef;     // 0x20
};

namespace VATSCamera
{

// src: RTTI (class names)
class BaseState
{
public:
    virtual ~BaseState() throw() {}

    StateArray array;     // 0x08
};

class ActorLookCameraState : public BaseState
{
public:
    virtual ~ActorLookCameraState() throw();

    char pad20[0x70 - 0x20];
    TargetObject* target; // 0x70
};

// Destructor: releases the target reference, then runs the base destructor.
ActorLookCameraState::~ActorLookCameraState() throw()
{
    TargetObject* t = target;
    if (t)
    {
        HandleRefObject* h = &t->handleRef;
        if ((_InterlockedDecrement(&h->refCount) & 0x3ff) == 0)
            h->DeleteThis();
    }
}

}
}   // namespace ns_VATSCamera_ActorLookCameraState_dtor

// @f4 0x14083f930  game/ai/camera/VATSCameraStates.cpp:379
namespace ns_VATSCamera_ActorLookCameraState_Activate {

// A matrix row. Assignment goes through the by-value setter: the game copies the first component through a general
// register and the other three through SSE registers, which is how this forwarding compiles.
class __declspec(align(16)) NiPoint4
{
public:
    NiPoint4& operator=(const NiPoint4& src)
    {
        Set(src.x, src.y, src.z, src.w);
        return *this;
    }

    void Set(float fX, float fY, float fZ, float fW)
    {
        x = fX;
        y = fY;
        z = fZ;
        w = fW;
    }

    float x;
    float y;
    float z;
    float w;
};

class NiMatrix3
{
public:
    NiPoint4 m_pEntry[3];
};




class VATSCamera
{
public:
    struct StateOutput
    {
        NiMatrix3 Rotation;
        NiPoint3 Translation;
        float fFOV;
    };

    class BaseState
    {
    public:
        virtual ~BaseState();

        void* pCamera;
        unsigned int eStateID;
    };

    class ActorLookCameraState : public BaseState
    {
    public:
        struct Data
        {
            const NiPointer<Actor>& spActor;
            const StateOutput& State;
        };

        void Activate(const Data& arData);

        StateOutput SavedOutput;
        NiPoint3 ActorEuler;
        NiPointer<Actor> spActor;
    };
};

// src: PC_PDB_2019 0x14083f930
void VATSCamera::ActorLookCameraState::Activate(const Data& arData)
{
    spActor = arData.spActor;
    SavedOutput = arData.State;
}
}   // namespace ns_VATSCamera_ActorLookCameraState_Activate

// @f4 0x14083fa20  game/ai/camera/VATSCameraStates.cpp:386
namespace ns_VATSCamera_ActorLookCameraState_PreUpdate {
class Actor {
public:
    virtual void Slot0();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Slot5();
    virtual void Slot6();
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
    virtual void Slot50();
    virtual void Slot51();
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
    virtual void Slot76();
    virtual void Slot77();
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
    virtual void Slot112();
    virtual void Slot113();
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
    virtual void Slot139();
    virtual void Slot140();
    virtual void GetFullyLoaded3D();
    virtual void Is3rdPersonVisible();
    virtual void PopulateGraphProjectsToLoad();
    virtual void GetTESModel();
    virtual void GetVisualsRace();
    virtual void GetPhysicsTransform();
    virtual void GetBoundMin();
    virtual void GetBoundMax();
    virtual void GetBehaviorRootNameOverrides();
    virtual void GetBehaviorRootNameReplacement();
    virtual void GetBehaviorRootData();
    virtual void OnHeadInitialized();
    virtual void InitNonNPCAnimation();
    virtual void CheckAndFixSkinAndBoneOrder();
    virtual void ModifyAnimationUpdateData();
    virtual void ShouldSaveAnimationOnUnloading();
    virtual void ShouldSaveAnimationOnSaving();
    virtual void ShouldPerformRevert();
    virtual void UpdateAnimation();
    virtual void CollectPickNodes();
    virtual void Slot161();
    virtual void Slot162();
    virtual void GetCurrentBiped();
    virtual void SetBiped();
    virtual void AttachWeapon();
    virtual void RemoveWeapon();
    virtual void CreateInventoryList();
    virtual void DestroyInventoryList();
    virtual void SetRunsInLow();
    virtual void SetObjectReference();
    virtual void MoveHavok();
    virtual void GetLinearVelocity();
    virtual void ApplyMovementDelta();
    virtual void SetActionComplete();
    virtual void SetMovementComplete();
    virtual void Disable();
    virtual void ResetInventory();
    virtual void GetCurrent3D();
    virtual void Slot179();
    virtual void Slot180();
    virtual void Slot181();
    virtual void Slot182();
    virtual void OnAddCellPerformQueueReference();
    virtual void DoMoveToHigh();
    virtual void TryMoveToMiddleLow();
    virtual void TryChangeSkyCellActorsProcessLevel();
    virtual void SetDisplayGeometry();
    virtual void TryUpdateActorLastSeenTime();
    virtual void SaveGameTest();
    virtual void GetSaveParentCell();
    virtual void SetParentCell();
    virtual void IsDead();
    virtual void ProcessInWater();
    virtual void ApplyCurrent();
    virtual void GetDecalGroup();
    virtual void InitDefaultWornImpl();
    virtual void HasKeywordHelper();
    virtual void PlayPickUpSound();
    virtual float LookPitch();
};

struct ActorLookCameraState {
    char base[0x60];
    float heading;
    char reserved[4];
    float pitch;
    Actor* actor;
};

extern float Actor_GetLooking(Actor*);

void VATSCamera_ActorLookCameraState_PreUpdate(ActorLookCameraState* state)
{
    state->pitch = state->actor->LookPitch();
    state->heading = Actor_GetLooking(state->actor);
}
}   // namespace ns_VATSCamera_ActorLookCameraState_PreUpdate

// @f4 0x14083fa70  game/ai/AIProcess.h:1380
namespace ns_VATSCameraStates_lambda_d690fc33_operator_call {
class VisitedItem;

void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(VisitedItem* item);  // handles one item

// src: reasoned name (one instance of a visitor template). Hands the item to its handler and asks for the next.
uint32_t VATSCameraStates_lambda_d690fc33_operator_call(VisitedItem* const& item)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(item);
    return BSContainer::Continue;
}
}   // namespace ns_VATSCameraStates_lambda_d690fc33_operator_call

// @f4 0x14083faa0  game/ai/AIProcess.h:1395
namespace ns_VATSCameraStates_lambda_a233cf68_operator_call {
class VisitedItem;

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(VisitedItem* item);  // handles one item

// src: reasoned name (one instance of a visitor template). Hands the item to its handler and asks for the next.
uint32_t VATSCameraStates_lambda_a233cf68_operator_call(VisitedItem* const& item)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(item);
    return BSContainer::Continue;
}
}   // namespace ns_VATSCameraStates_lambda_a233cf68_operator_call

// @f4 0x14083fd10  game/ai/camera/VATSCameraStates.cpp:243
// Object whose first member is the value handed to the callback.
struct CallbackSource {
    void* value;
};

// Interface invoked through the vtable's first slot.
struct Invokable {
    virtual void invoke(void* value) = 0;
};

int VATSCameraStates_lambda_0a09fba7_operator_call(CallbackSource* source, Invokable* target)
{
    target->invoke(source->value);
    return true;
}

// @f4 0x14083fd50  bsmain/BSQueuedResourceCollection.h:216
class RegistryItem;

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;  // the host singleton

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool VATSCameraStates_lambda_d4a0b0e0_operator_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->table, entry, key->id);
    }
    return false;
}

// @f4 0x14083fdd0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_VATSCameraStates_lambda_6dbd5aa8_operator_call {
class RegistryItem;

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;  // the host singleton

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool VATSCameraStates_lambda_6dbd5aa8_operator_call(const RegistryKey* key, RegistryItem* const& aHandle)
{
    RegistryItem* entry = aHandle;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_VATSCameraStates_lambda_6dbd5aa8_operator_call

// @f4 0x14083fe60  bsmain/BSQueuedResourceCollection.h:251
namespace ns_VATSCameraStates_lambda_c83b6890_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool VATSCameraStates_lambda_c83b6890_operator_call(void*, void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_VATSCameraStates_lambda_c83b6890_operator_call

// @f4 0x14083fe80  bsmain/BSQueuedResourceCollection.h:251
namespace ns_VATSCameraStates_lambda_c83b6890_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool VATSCameraStates_lambda_c83b6890_helper_func_cdecl(void* const& aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_VATSCameraStates_lambda_c83b6890_helper_func_cdecl

// @f4 0x14083fed0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_VATSCameraStates_lambda_537940fc_operator_call {
struct ResourceQueue;
struct ResourceManager;

struct ResourceEntry
{
    void* resource;
    uint32_t referenceCount;
    volatile uint32_t flags;
};

extern ResourceManager* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(ResourceQueue* queue, ResourceEntry* entry);

bool VATSCameraStates_lambda_537940fc_operator_call(void*, ResourceEntry* const* aHandle)
{
    ResourceEntry* entry = *aHandle;
    ResourceManager* manager = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    const uint32_t state = entry->flags & 0x70000000u;
    if (state == 0x10000000u || state == 0x20000000u)
    {
        ResourceQueue* queue = reinterpret_cast<ResourceQueue*>(
            reinterpret_cast<unsigned char*>(manager) + 0x100);
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(queue, entry);
        static_cast<void>(entry->flags);
    }
    return true;
}
}   // namespace ns_VATSCameraStates_lambda_537940fc_operator_call

// @f4 0x14083ff20  bsmain/BSQueuedResourceCollection.h:251
namespace ns_VATSCameraStates_lambda_537940fc_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool VATSCameraStates_lambda_537940fc_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_VATSCameraStates_lambda_537940fc_helper_func_cdecl

// @f4 0x14083ffc0  game/ai/AIProcess.h:1441
namespace ns_VATSCameraStates_lambda_45775258_operator_call {
struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target** target;
};

void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int VATSCameraStates_lambda_45775258_operator_call(TypeMatcher* matcher, Form** arEquippedItem)
{
    if ((*arEquippedItem)->formType == *matcher->type)
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*matcher->target, arEquippedItem);
    return BSContainer::Continue;
}
}   // namespace ns_VATSCameraStates_lambda_45775258_operator_call

// @f4 0x140840000  game/ai/AIProcess.h:1453
namespace ns_VATSCameraStates_lambda_6872bdec_operator_call {
class VisitedItem;

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(VisitedItem* item);  // handles one item

// src: reasoned name (one instance of a visitor template). Hands the item its holder points at to the handler and
// asks for the next.
uint32_t VATSCameraStates_lambda_6872bdec_operator_call(VisitedItem* const* const& holder)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*holder);
    return BSContainer::Continue;
}
}   // namespace ns_VATSCameraStates_lambda_6872bdec_operator_call

// @f4 0x140840040  game/ai/AIProcess.h:1441
namespace ns_VATSCameraStates_lambda_87a5a5aa_operator_call {
struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target*** target;
};

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int VATSCameraStates_lambda_87a5a5aa_operator_call(TypeMatcher* matcher, Form** arEquippedItem)
{
    if ((*arEquippedItem)->formType == *matcher->type)
        BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(**matcher->target, arEquippedItem);
    return BSContainer::Continue;
}
}   // namespace ns_VATSCameraStates_lambda_87a5a5aa_operator_call

// @f4 0x140840070  bscore/BSTArray.inl:629
namespace ns_BSTArray_Add_ModFuncEulerAngleSpring {
// An array of pointers grown on demand: the element count lives in its base.
class PointerArray : public BSTArrayHeapAllocator
{
public:
    BSTArrayBase base;  // 0x10
};

// Appends the pointer, growing the block when it is full, and returns its index.
uint32_t BSTArray_Add_ModFuncEulerAngleSpring(PointerArray* array, void* aP0)
{
    const uint32_t available = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    const uint32_t index = array->base.AddUninitialized(allocator, available, sizeof(void*));
    if (index != uint32_t(-1))
        new (static_cast<void**>(array->data) + index) void*(aP0);
    return index;
}
}   // namespace ns_BSTArray_Add_ModFuncEulerAngleSpring

// @f4 0x1408400d0  bscore/BSTArray.inl:629
namespace ns_BSTArray_Add_ModFuncFOVSpring {
// An array of pointers grown on demand: the element count lives in its base.
class PointerArray : public BSTArrayHeapAllocator
{
public:
    BSTArrayBase base;  // 0x10
};

// Appends the pointer, growing the block when it is full, and returns its index.
uint32_t BSTArray_Add_ModFuncFOVSpring(PointerArray* array, void* aP0)
{
    const uint32_t available = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    const uint32_t index = array->base.AddUninitialized(allocator, available, sizeof(void*));
    if (index != uint32_t(-1))
        new (static_cast<void**>(array->data) + index) void*(aP0);
    return index;
}
}   // namespace ns_BSTArray_Add_ModFuncFOVSpring

// @f4 0x140840130  bscore/BSTArray.inl:629
namespace ns_BSTArray_Add_ModFuncLookAtEuler {
// An array of pointers grown on demand: the element count lives in its base.
class PointerArray : public BSTArrayHeapAllocator
{
public:
    BSTArrayBase base;  // 0x10
};

// Appends the pointer, growing the block when it is full, and returns its index.
uint32_t BSTArray_Add_ModFuncLookAtEuler(PointerArray* array, void* aP0)
{
    const uint32_t available = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    const uint32_t index = array->base.AddUninitialized(allocator, available, sizeof(void*));
    if (index != uint32_t(-1))
        new (static_cast<void**>(array->data) + index) void*(aP0);
    return index;
}
}   // namespace ns_BSTArray_Add_ModFuncLookAtEuler

// @f4 0x140840190  bscore/BSTArray.inl:629
namespace ns_BSTArray_Add_ModFuncLookAtObject {
// An array of pointers grown on demand: the element count lives in its base.
class PointerArray : public BSTArrayHeapAllocator
{
public:
    BSTArrayBase base;  // 0x10
};

// Appends the pointer, growing the block when it is full, and returns its index.
uint32_t BSTArray_Add_ModFuncLookAtObject(PointerArray* array, void* aP0)
{
    const uint32_t available = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    const uint32_t index = array->base.AddUninitialized(allocator, available, sizeof(void*));
    if (index != uint32_t(-1))
        new (static_cast<void**>(array->data) + index) void*(aP0);
    return index;
}
}   // namespace ns_BSTArray_Add_ModFuncLookAtObject

// @f4 0x1408401f0  bscore/BSTArray.inl:629
namespace ns_BSTArray_Add_ModFuncLookAtRefr {
// An array of pointers grown on demand: the element count lives in its base.
class PointerArray : public BSTArrayHeapAllocator
{
public:
    BSTArrayBase base;  // 0x10
};

// Appends the pointer, growing the block when it is full, and returns its index.
uint32_t BSTArray_Add_ModFuncLookAtRefr(PointerArray* array, void* aP0)
{
    const uint32_t available = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    const uint32_t index = array->base.AddUninitialized(allocator, available, sizeof(void*));
    if (index != uint32_t(-1))
        new (static_cast<void**>(array->data) + index) void*(aP0);
    return index;
}
}   // namespace ns_BSTArray_Add_ModFuncLookAtRefr

// @f4 0x140840250  bscore/BSTArray.inl:629
namespace ns_BSTArray_Add_ModFuncStateCopy {
// An array of pointers grown on demand: the element count lives in its base.
class PointerArray : public BSTArrayHeapAllocator
{
public:
    BSTArrayBase base;  // 0x10
};

// Appends the pointer, growing the block when it is full, and returns its index.
uint32_t BSTArray_Add_ModFuncStateCopy(PointerArray* array, void* aP0)
{
    const uint32_t available = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    const uint32_t index = array->base.AddUninitialized(allocator, available, sizeof(void*));
    if (index != uint32_t(-1))
        new (static_cast<void**>(array->data) + index) void*(aP0);
    return index;
}
}   // namespace ns_BSTArray_Add_ModFuncStateCopy

// @f4 0x1408403d0  bscore/BSTArray.h:700
namespace ns_BSTArray_ForEach_VATSCamera {
class Element;

class ModifierBase
{
public:
    virtual void unknown000(Element* element);
};

class ElementArray
{
public:
    uint32_t BSTArray_ForEach_VATSCamera(Element** source);

    ModifierBase** items;
    uint8_t unknown008[0x8];
    uint32_t count;
};

uint32_t ElementArray::BSTArray_ForEach_VATSCamera(Element** functor)
{
    ModifierBase** current = count == 0 ? 0 : items;
    ModifierBase** end = count == 0 ? 0 : items + count;
    for (; current != end; ++current)
    {
        ModifierBase* item = *current;
        Element* element = *functor;
        item->unknown000(element);
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSTArray_ForEach_VATSCamera

// @f4 0x140840460  bscore/BSTArray.inl:43
namespace ns_BSTArray_VATSCamera_ModifierBase_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_VATSCamera_ModifierBase_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_VATSCamera_ModifierBase_BSTArrayHeapAllocator_ctor

// @f4 0x1408405e0
namespace ns_VATSCamera_BaseState_ctor {
// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_ctor(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

namespace VATSCamera {
// The base of the VATS camera states.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class BaseState {
public:
    BaseState();
    virtual ~BaseState();

    BSTArray targets;
};

// src: modding community (Buffout 4 PDB)
BaseState::BaseState()
{
}
}
}   // namespace ns_VATSCamera_BaseState_ctor

// @f4 0x140840630  bscore/BSTArray.inl:155
namespace ns_BSTArray_VATSCamera_ModifierBase_BSTArrayHeapAllocator_dtor {
struct VATSCamera_ModifierBase;  // VATSCamera::ModifierBase
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<VATSCamera::ModifierBase*, BSTArrayHeapAllocator>
struct VATSCamera_ModifierBasePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_VATSCamera_ModifierBase_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void VATSCamera_ModifierBasePtrArray::BSTArray_VATSCamera_ModifierBase_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_VATSCamera_ModifierBase_BSTArrayHeapAllocator_dtor

// @f4 0x1408406c0
namespace ns_VATSCamera_ActorLookCameraState_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void VATSCamera_ActorLookCameraState_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* VATSCamera_ActorLookCameraState_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    VATSCamera_ActorLookCameraState_dtor(apArg1, apArg2);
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
}   // namespace ns_VATSCamera_ActorLookCameraState_scalar_deleting_dtor

// @f4 0x140840720
namespace ns_VATSCamera_BaseState_scalar_deleting_dtor {
struct BaseState;

struct BaseState
{
    void* m0; // +0x0
    void* Mods_pBuffer; // +0x8
    uint8_t pad10[0x8];
    int Mods_iSize; // +0x18
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char VATSCamera_BaseState_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSTArrayBase_dtor(void*);
void* BSTArrayHeapAllocator_Deallocate(void*, int);
void* BSTArrayHeapAllocator_dtor(void*);

void* VATSCamera_BaseState_scalar_deleting_dtor(BaseState* apArg1, int apArg2)
{
    apArg1->m0 = VATSCamera_BaseState_vftable;
    if ((&apArg1->Mods_pBuffer)[0] != 0)
    {
        BSTArrayHeapAllocator_Deallocate(&apArg1->Mods_pBuffer, apArg2);
        apArg1->Mods_iSize = 0;
    }
    BSTArrayBase_dtor(&apArg1->Mods_iSize);
    BSTArrayHeapAllocator_dtor(&apArg1->Mods_pBuffer);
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
}   // namespace ns_VATSCamera_BaseState_scalar_deleting_dtor

// @f4 0x1408407b0
namespace ns_VATSCamera_LookAtCameraState_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void VATSCamera_LookAtCameraState_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* VATSCamera_LookAtCameraState_scalar_deleting_dtor(void* object, uint32_t flags)
{
    VATSCamera_LookAtCameraState_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_VATSCamera_LookAtCameraState_scalar_deleting_dtor

// @f4 0x140840810
namespace ns_VATSCamera_StationaryCameraState_scalar_deleting_dtor {
extern "C" {
    void BSTArrayBase_dtor(void* base);
    void BSTArrayHeapAllocator_dtor(void* allocator);
    void MemoryManager_UpdateInitState(uint64_t* manager, int* state);
    extern uint64_t MemoryManager_Instance_cbuffer;
    extern int MemoryManager_Instance_uiinitFence;
    extern void* VATSCamera_BaseState_vftable[];
}

struct ItemArray : BSTArrayHeapAllocator {
    BSTArrayBase items;

    void Destroy()
    {
        if (data) {
            Deallocate();
            items.size = 0;
        }
        BSTArrayBase_dtor(&items);
        BSTArrayHeapAllocator_dtor(this);
    }
};

struct StationaryCameraState {
    void* vtable;
    ItemArray items;
};

StationaryCameraState* VATSCamera_StationaryCameraState_scalar_deleting_dtor(StationaryCameraState* object, int flags)
{
    object->vtable = VATSCamera_BaseState_vftable;
    object->items.Destroy();

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

        ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Deallocate(object, false);
    }

    return object;
}
}   // namespace ns_VATSCamera_StationaryCameraState_scalar_deleting_dtor

// @f4 0x1408408a0  bscore/BSTArray.inl:731
namespace ns_BSTArray_VATSCamera_ModifierBase_BSTArrayHeapAllocator_AddUninitialized {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::AddUninitialized, one instance of the template). Makes room for one more item
// through the heap allocator's functor and returns its index, or -1.
uint32_t BSTArray_VATSCamera_ModifierBase_BSTArrayHeapAllocator_AddUninitialized(PointerArray* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    return array->AddUninitialized(functor, capacity, sizeof(void*));
}
}   // namespace ns_BSTArray_VATSCamera_ModifierBase_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x1408408e0  game/ai/camera/VATSCameraStates.h:124
namespace ns_VATSCamera_Modifier_Call_ModFuncEulerAngleSpring {
struct Obj {
    char m_pad_0[0x8];
    void* m_v;
};

extern "C" void VATSCamera_ModFuncEulerAngleSpring_Execute(unsigned __int64, void*);
void VATSCamera_Modifier_Call_ModFuncEulerAngleSpring(Obj* self, unsigned __int64 arOutput) { VATSCamera_ModFuncEulerAngleSpring_Execute(arOutput, self->m_v); }
}   // namespace ns_VATSCamera_Modifier_Call_ModFuncEulerAngleSpring

// @f4 0x1408408f0  game/ai/camera/VATSCameraStates.h:124
namespace ns_VATSCamera_Modifier_Call_ModFuncFOVSpring {
// Spring state of the FOV modifier: the current value and the target it is driven toward.
struct FOVSpringState {
    float current;
    float unknown4;
    float unknown8;
    float target;
};

// The modifier holds its spring state through a pointer at +8.
struct FOVSpringModifier {
    void* vtable;
    FOVSpringState* spring;
};

// The object whose field receives the spring output.
struct StateOutput {
    char unknown[0x3c];
    float fFOV;
};

void BSSpring_SpringState_float_Simulate(FOVSpringState* spring, float target, float* out);

// Advances the spring toward its target and copies the current value into the output field.
void VATSCamera_Modifier_Call_ModFuncFOVSpring(FOVSpringModifier* self, StateOutput* arOutput) {
    FOVSpringState* spring = self->spring;
    BSSpring_SpringState_float_Simulate(spring, spring->target, &arOutput->fFOV);
    arOutput->fFOV = spring->current;
}
}   // namespace ns_VATSCamera_Modifier_Call_ModFuncFOVSpring

// @f4 0x140840930  game/ai/camera/VATSCameraStates.h:124
namespace ns_VATSCamera_Modifier_VATSCamera_ModFuncLookAtEuler_NiPoint3_Call {
struct Obj {
    char m_pad_0[0x8];
    void* m_v;
};

extern "C" void VATSCamera_ModFuncLookAtEuler_Execute(unsigned __int64, void*);
void VATSCamera_Modifier_VATSCamera_ModFuncLookAtEuler_NiPoint3_Call(Obj* self, unsigned __int64 arOutput) { VATSCamera_ModFuncLookAtEuler_Execute(arOutput, self->m_v); }
}   // namespace ns_VATSCamera_Modifier_VATSCamera_ModFuncLookAtEuler_NiPoint3_Call

// @f4 0x140840940  game/ai/camera/VATSCameraStates.h:124
namespace ns_VATSCamera_Modifier_Call_ModFuncLookAtObject {
struct Obj {
    char m_pad_0[0x8];
    void* m_v;
};

extern "C" void VATSCamera_ModFuncLookAtObject_Execute(unsigned __int64, void*);
void VATSCamera_Modifier_Call_ModFuncLookAtObject(Obj* self, unsigned __int64 arOutput) { VATSCamera_ModFuncLookAtObject_Execute(arOutput, self->m_v); }
}   // namespace ns_VATSCamera_Modifier_Call_ModFuncLookAtObject

// @f4 0x140840950  game/ai/camera/VATSCameraStates.h:124
namespace ns_VATSCamera_Modifier_Call_ModFuncLookAtRefr {
struct Obj {
    char m_pad_0[0x8];
    void* m_v;
};

extern "C" void VATSCamera_ModFuncLookAtRefr_Execute(unsigned __int64, void*);
void VATSCamera_Modifier_Call_ModFuncLookAtRefr(Obj* self, unsigned __int64 arOutput) { VATSCamera_ModFuncLookAtRefr_Execute(arOutput, self->m_v); }
}   // namespace ns_VATSCamera_Modifier_Call_ModFuncLookAtRefr

// @f4 0x140840960  game/ai/camera/VATSCameraStates.h:124
namespace ns_VATSCamera_Modifier_Call_ModFuncStateCopy {
// addr: 0x140840960
// src: public symbol VATSCamera Modifier ModFuncStateCopy StateOutput Call, PC_PDB_2019 0x140840960

namespace VATSCamera
{
    struct NiPoint4
    {
        float x;
        float y;
        float z;
        float w;

        NiPoint4& operator=(const NiPoint4& arOther)
        {
            float fX = arOther.x;
            float fW = arOther.w;
            float fZ = arOther.z;
            float fY = arOther.y;
            x = fX;
            y = fY;
            z = fZ;
            w = fW;
            return *this;
        }
    };

    struct NiMatrix3
    {
        NiPoint4 entry[3];
    };

    struct NiPoint3
    {
        float x;
        float y;
        float z;
    };

    struct LocalStateOutput
    {
        NiMatrix3 Rotation;
        NiPoint3 Translation;
        float fFOV;
    };

    struct LocalModFuncStateCopy
    {
    };

    class ModifierBase
    {
    public:
        virtual ~ModifierBase();
    };

    template <typename T, typename U>
    class LocalModifier : public ModifierBase
    {
    public:
        U& rData;

        virtual void VATSCamera_Modifier_Call_ModFuncStateCopy(U& arOutput);
    };

    void LocalModifier<LocalModFuncStateCopy, LocalStateOutput>::VATSCamera_Modifier_Call_ModFuncStateCopy(LocalStateOutput& arOutput)
    {
        arOutput = rData;
    }
}
}   // namespace ns_VATSCamera_Modifier_Call_ModFuncStateCopy

// @f4 0x140840a00  bscore/BSTArray.inl:1188
namespace ns_BSTArray_VATSCamera_ModifierBase_BSTArrayHeapAllocator_Clear {
struct VATSCamera_ModifierBase;  // VATSCamera::ModifierBase

// BSTArray<VATSCamera::ModifierBase*, BSTArrayHeapAllocator>
struct VATSCamera_ModifierBasePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void VATSCamera_ModifierBasePtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_VATSCamera_ModifierBase_BSTArrayHeapAllocator_Clear

// @f4 0x140840a60  bscore/BSTArray.inl:451
namespace ns_BSTArray_VATSCamera_ModifierBase_BSTArrayHeapAllocator_SetAllocSize {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_VATSCamera_ModifierBase_BSTArrayHeapAllocator_SetAllocSize(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_VATSCamera_ModifierBase_BSTArrayHeapAllocator_SetAllocSize(uint32_t aiAllocSize)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, aiAllocSize, 8);
}
}   // namespace ns_BSTArray_VATSCamera_ModifierBase_BSTArrayHeapAllocator_SetAllocSize

// @f4 0x142a6f720  bsmain/bspointerhandlemanager.h:615
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_VATSCameraStates();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_VATSCameraStates() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_VATSCameraStates);
}

// @f4 0x142a6f750  bsmain/bspointerhandlemanager.h:614
void BSReadWriteLock_ctor(void* object);
extern char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_VATSCameraStates()
{
    BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142a6f760  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_VATSCameraStates {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_VATSCameraStates();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_VATSCameraStates()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_VATSCameraStates);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_VATSCameraStates

// @f4 0x142a6f770  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_VATSCameraStates {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_VATSCameraStates();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_VATSCameraStates()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_VATSCameraStates);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_VATSCameraStates

// @f4 0x142a6f780  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_VATSCameraStates {
void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_VATSCameraStates();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_VATSCameraStates()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_VATSCameraStates);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_VATSCameraStates

// @f4 0x142a6f790  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_VATSCameraStates {
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_VATSCameraStates();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_VATSCameraStates()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_VATSCameraStates);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_VATSCameraStates

// @f4 0x142a6f7a0  bscore/bscoremath.h:47
namespace ns_init_DEG_15_VATSCameraStates {
extern float DEG_1_VATSCameraStates;
extern float DEG_15_VATSCameraStates;

// Derives one global setting from another at startup.
void init_DEG_15_VATSCameraStates()
{
    DEG_15_VATSCameraStates = DEG_1_VATSCameraStates * 15.0f;
}
}   // namespace ns_init_DEG_15_VATSCameraStates

// @f4 0x142a6f7c0  bscore/bscoremath.h:44
namespace ns_init_DEG_1_VATSCameraStates {
extern float DEG_TO_RAD_VATSCameraStates;
extern float DEG_1_VATSCameraStates;

void init_DEG_1_VATSCameraStates()
{
    DEG_1_VATSCameraStates = DEG_TO_RAD_VATSCameraStates;
}
}   // namespace ns_init_DEG_1_VATSCameraStates

// @f4 0x142a6f7e0  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_VATSCameraStates[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_VATSCameraStates()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_VATSCameraStates, 0);
}

// @f4 0x142a6f7f0  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_VATSCameraStates {
extern float fHk2BSScaleSC_VATSCameraStates;
extern float fBS2HkScaleSC_VATSCameraStates;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_VATSCameraStates()
{
    fBS2HkScaleSC_VATSCameraStates = 1.0f / fHk2BSScaleSC_VATSCameraStates;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_VATSCameraStates

// @f4 0x142a6f810  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_VATSCameraStates {
extern float DEG_15_VATSCameraStates;
extern float fMaxAngleToConsiderForwardC_VATSCameraStates;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_VATSCameraStates()
{
    fMaxAngleToConsiderForwardC_VATSCameraStates = DEG_15_VATSCameraStates;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_VATSCameraStates

// @f4 0x142a6f830  bsanimation/AnimationSpeedInformation.h:148
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_VATSCameraStates {
extern float DEG_15_VATSCameraStates;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_VATSCameraStates;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_VATSCameraStates()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_VATSCameraStates = DEG_15_VATSCameraStates;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_VATSCameraStates

// @f4 0x142a6f850  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_VATSCameraStates {
extern float DEG_1_VATSCameraStates;
extern float fSmallAngleS_VATSCameraStates;

void init_Movement_Constants_fSmallAngleS_VATSCameraStates()
{
    fSmallAngleS_VATSCameraStates = DEG_1_VATSCameraStates;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_VATSCameraStates

// @f4 0x142a6f870  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_VATSCameraStates {
extern float DEG_1_VATSCameraStates;
extern float fSmallAngleSpeedS_VATSCameraStates;

void init_Movement_Constants_fSmallAngleSpeedS_VATSCameraStates()
{
    const float currentValue = DEG_1_VATSCameraStates;
    fSmallAngleSpeedS_VATSCameraStates = currentValue;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_VATSCameraStates

// @f4 0x142a6fb30  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_VATSCameraStates {
extern float fBS2HkScaleSC_VATSCameraStates;
extern float vBS2HkScaleSC_VATSCameraStates;
extern float vBS2HkScaleSC_m128_f32_1_VATSCameraStates;
extern float vBS2HkScaleSC_m128_f32_2_VATSCameraStates;

// Fills three global settings from one at startup.
void init_bhkConvert_vBS2HkScaleSC_VATSCameraStates()
{
    vBS2HkScaleSC_VATSCameraStates = fBS2HkScaleSC_VATSCameraStates;
    vBS2HkScaleSC_m128_f32_1_VATSCameraStates = fBS2HkScaleSC_VATSCameraStates;
    vBS2HkScaleSC_m128_f32_2_VATSCameraStates = fBS2HkScaleSC_VATSCameraStates;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_VATSCameraStates

// @f4 0x142a6fb60  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_VATSCameraStates {
extern float fHk2BSScaleSC_VATSCameraStates;
extern float vHk2BSScaleSC_VATSCameraStates;
extern float vHk2BSScaleSC_m128_f32_1_VATSCameraStates;
extern float vHk2BSScaleSC_m128_f32_2_VATSCameraStates;

// Fills three global settings from one at startup.
void init_bhkConvert_vHk2BSScaleSC_VATSCameraStates()
{
    vHk2BSScaleSC_VATSCameraStates = fHk2BSScaleSC_VATSCameraStates;
    vHk2BSScaleSC_m128_f32_1_VATSCameraStates = fHk2BSScaleSC_VATSCameraStates;
    vHk2BSScaleSC_m128_f32_2_VATSCameraStates = fHk2BSScaleSC_VATSCameraStates;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_VATSCameraStates

// @f4 0x142bc4090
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

// @f4 0x142bc40f0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_VATSCameraStates {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_VATSCameraStates()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_VATSCameraStates

// @f4 0x142bc4100
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_VATSCameraStates {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_VATSCameraStates()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_VATSCameraStates

// @f4 0x142bc4110
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_VATSCameraStates {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_VATSCameraStates()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_VATSCameraStates

// @f4 0x142bc4120
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_VATSCameraStates {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_VATSCameraStates()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_VATSCameraStates
