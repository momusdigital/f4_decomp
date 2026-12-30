// Functions of game/interface/Inventory3DManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>
#include <new>
#include "Setting.h"
#include <stdlib.h>
#include "NiRefObject.h"
#include "TESForm.h"
#include <float.h>
#include "shared/InputEvent.h"
#include "types/BSDynamicTriShape.h"
#include "types/BSFadeNode.h"
#include "types/BSGeometry.h"
#include "types/BSLines.h"
#include "types/BSMultiBoundNode.h"
#include "types/BSSegmentedTriShape.h"
#include "types/BSSubIndexTriShape.h"
#include "types/BSTriShape.h"
#include "types/NiCloningProcess.h"
#include "types/NiControllerManager.h"
#include "types/NiGeometry.h"
#include "types/NiNode.h"
#include "types/NiObjectGroup.h"
#include "NiObject.h"
#include "types/NiAlphaProperty.h"
#include "NiAVObject.h"
#include "types/BGSMaterialSwap.h"
#include "types/BGSModelMaterialSwap.h"
#include "types/NiParticleSystem.h"

// @f4 0x14128b8b0  game/interface/Inventory3DManager.cpp:1120
namespace ns_Inventory3DManager_HandleEvent_ThumbstickEvent {
class IDEvent;
class ButtonEvent;
class CharacterEvent;
class MouseMoveEvent;
class CursorMoveEvent;
class DeviceConnectEvent;
class KinectEvent;

// Interned string handle; its constructor is the game's.
class BSFixedString
{
public:
    BSFixedString(const char* a_cstr);

    const void* pData;              // 0x00
};

// An event that carries the id of a device control and the name of the user event it was bound to.
class InputEvent;
class IDEvent
{
public:
    virtual ~IDEvent();
    virtual bool unresolved_vfunc_008();
    virtual const BSFixedString* GetUserEvent() const;   // 0x10, src: PC_PDB_2019 0x140b45630

    void* unk008;   // 0x008
    void* unk010;   // 0x010
    InputEvent* pNext;   // 0x018
    unsigned int uiTimeCode;            // 0x20
    unsigned int eHandled;            // 0x24
    BSFixedString userEvent;       // 0x28
    unsigned int id;               // 0x30
    unsigned int unk34;            // 0x34
};

// An event of one thumbstick of a device: its position on both axes.
class ThumbstickEvent : public IDEvent
{
public:
    float fX;                      // 0x38
    float fY;                      // 0x3C
};

// The part of a menu that the input events are sent to. The event handlers are overloads of one name,
// which the compiler lays out in the vtable in the reverse order of their declaration.
class BSInputEventUser
{
public:
    virtual ~BSInputEventUser();                                     // 0x00
    virtual bool ShouldHandleEvent(const InputEvent* apEvent);      // 0x08, src: PC_PDB_2019 0x14210f6f0
    virtual void HandleEvent(const ButtonEvent* apEvent);           // 0x40
    virtual void HandleEvent(const CharacterEvent* apEvent);        // 0x38
    virtual void HandleEvent(const MouseMoveEvent* apEvent);        // 0x30
    virtual void HandleEvent(const CursorMoveEvent* apEvent);       // 0x28
    virtual void HandleEvent(const ThumbstickEvent* apEvent);       // 0x20
    virtual void HandleEvent(const DeviceConnectEvent* apEvent);    // 0x18
    virtual void HandleEvent(const KinectEvent* apEvent);           // 0x10
};

// A point or a direction on a plane.
class NiPoint2
{
public:
    NiPoint2() {}
    NiPoint2(float a_x, float a_y)
    {
        x = a_x;
        y = a_y;
    }

    float x;   // 0x00
    float y;   // 0x04
};

// Two points are equal when both of their coordinates are.
inline bool operator==(const NiPoint2& a_lhs, const NiPoint2& a_rhs)
{
    return a_lhs.x == a_rhs.x && a_lhs.y == a_rhs.y;
}

// The 3D view of the item shown by the inventory; it takes the input events itself and can be turned.
class Inventory3DManager : public BSInputEventUser
{
public:
    void HandleEvent(const ThumbstickEvent* apEvent);   // 0x20, src: PC_PDB_2019 0x14128b8b0
    void RotateModel(const NiPoint2& a_rotate);   // src: PC_PDB_2019 0x14128bf60

    bool InputEventHandlingEnabled;                        // 0x008
    unsigned char unk09;               // 0x009
    unsigned char unk0A;               // 0x00A
    unsigned char unk0B;               // 0x00B
    unsigned char unk0C;               // 0x00C
    unsigned char unk0D;               // 0x00D
    unsigned char unk0E;               // 0x00E
    unsigned char unk0F;               // 0x00F
    unsigned char unk10;               // 0x010
    unsigned char unk11;               // 0x011
    unsigned char unk12;               // 0x012
    unsigned char unk13;               // 0x013
    float ModelPosition_x;                       // 0x014
    float ModelPosition_y;                       // 0x018
    float ModelPosition_z;                       // 0x01C
    float ModelScale;                       // 0x020
    void* unk28;                       // 0x028
    void* LoadedModelsA_pBuffer;                       // 0x030
    void* unk38;                       // 0x038
    void* unk40;                       // 0x040
    void* unk48;                       // 0x048
    void* unk50;                       // 0x050
    void* unk58;                       // 0x058
    void* unk60;                       // 0x060
    void* unk68;                       // 0x068
    void* unk70;                       // 0x070
    void* unk78;                       // 0x078
    void* unk80;                       // 0x080
    void* unk88;                       // 0x088
    void* unk90;                       // 0x090
    void* unk98;                       // 0x098
    NiPoint2 lastStick;                // 0x0A0
};

extern unsigned int UserEvents_QRightStick_local_static_guard;      // guard of RightStickStr
extern BSFixedString UserEvents_QRightStick_RightStickStr;     // RightStickStr
extern void atexit_UserEvents_QRightStick_RightStickStr();            // exit-time destructor of RightStickStr
extern NiPoint2 NiPoint2_ZERO;          // the position of a thumbstick at rest
extern SettingT<INISettingCollection> fInventory3DItemRotSpeed;   // src: PC_PDB_2019 0x143807d30
extern float appTimer_fRealTimeDelta;             // seconds of the last frame

// src: PC_PDB_2019 0x14128b8b0
void Inventory3DManager::HandleEvent(const ThumbstickEvent* apEvent)
{
    // Q14: initialisation of the local static RightStickStr, written out.
    unsigned int flags = UserEvents_QRightStick_local_static_guard;
    if ((flags & 1) == 0)
    {
        flags |= 1;
        UserEvents_QRightStick_local_static_guard = flags;
        new (&UserEvents_QRightStick_RightStickStr) BSFixedString("RightStick");
        atexit(atexit_UserEvents_QRightStick_RightStickStr);
    }

    if (apEvent->GetUserEvent()->pData == UserEvents_QRightStick_RightStickStr.pData)
    {
        NiPoint2 stick(apEvent->fX, apEvent->fY);
        if (!(stick == NiPoint2_ZERO) && lastStick == NiPoint2_ZERO)
            unk10 |= 8;
        if (!(lastStick == NiPoint2_ZERO) && stick == NiPoint2_ZERO)
            unk10 &= ~8;
        lastStick = stick;

        // The stick turns the model around the axis it is deflected from, the faster the farther it is pushed.
        const float fSpeed = fInventory3DItemRotSpeed.uValue.f * appTimer_fRealTimeDelta;
        const bool bX = fabs(apEvent->fX) > fabs(apEvent->fY);
        const float fRotateX = bX ? -(apEvent->fX * fSpeed) : 0.0f;
        const float fRotateY = bX ? 0.0f : -(apEvent->fY * fSpeed);
        RotateModel(NiPoint2(fRotateX, fRotateY));
        const_cast<ThumbstickEvent*>(apEvent)->eHandled = 2;
    }
}
}   // namespace ns_Inventory3DManager_HandleEvent_ThumbstickEvent

// @f4 0x14128bb50  game/interface/Inventory3DManager.cpp:1149
namespace ns_Inventory3DManager_HandleEvent_ButtonEvent {
class BSFixedString
{
public:
    BSFixedString(const char* text);

    const char* data;
};

extern BSFixedString UserEvents_QClick_ClickStr;
extern unsigned int UserEvents_QClick_local_static_guard;
void atexit_UserEvents_QClick_ClickStr();

class ButtonEvent
{
public:
    virtual ~ButtonEvent();
    virtual bool HasIDCode() const;
    virtual const BSFixedString& QUserEvent() const;

    enum EventType { Button = 1 };
    enum Handling { Consumed = 2 };

    EventType eventType;
    unsigned char eventData[0x18];
    mutable Handling handling;
    unsigned char idEventData[0x10];
    float fValue;
    float fHeldDownSecs;
};

class Inventory3DManager
{
public:
    virtual void HandleEvent(const ButtonEvent* apEvent);

private:
    unsigned char managerData[0x131];
    bool bMouseRotation;
};

// src: PC_PDB_2019 0x14128bb50
void Inventory3DManager::HandleEvent(const ButtonEvent* apEvent)
{
    if (apEvent->eventType == ButtonEvent::Button) {
        const unsigned int initialized = UserEvents_QClick_local_static_guard;
        if (!(initialized & 1)) {
            UserEvents_QClick_local_static_guard = initialized | 1;
            new (&UserEvents_QClick_ClickStr) BSFixedString("Click");
            atexit(atexit_UserEvents_QClick_ClickStr);
        }

        if (UserEvents_QClick_ClickStr.data == apEvent->QUserEvent().data &&
            apEvent->handling != ButtonEvent::Consumed) {
            if (apEvent->fValue != 0.0f && apEvent->fHeldDownSecs == 0.0f) {
                bMouseRotation = true;
                apEvent->handling = ButtonEvent::Consumed;
            }
            if (apEvent->fValue == 0.0f && apEvent->fHeldDownSecs >= 0.0f) {
                bMouseRotation = false;
                apEvent->handling = ButtonEvent::Consumed;
            }
        }
    }
}
}   // namespace ns_Inventory3DManager_HandleEvent_ButtonEvent

// @f4 0x14128d6b0  game/interface/Inventory3DManager.cpp:527
namespace ns_Inventory3DManager_FinishItemLoadTask {
class NiLight;
class NiParticles;
class NiRTTI;
class NiStream;
class NiSwitchNode;
class NiTriBasedGeom;
class NiTriShape;
class NiTriStrips;
struct bhkBlendCollisionObject;
struct bhkLimitedHingeConstraint;
class bhkNPCollisionObject;
struct bhkNiCollisionObject;
struct bhkRigidBody;

class NiUpdateData;
class PerformOpFunc;
template<class T> class NiPointer {
public:
    T* m_pObject;
    NiPointer() : m_pObject(0) {}
    NiPointer(const NiPointer& other) {
        T* value = other.m_pObject;
        if (value) value->IncRefCount();
        m_pObject = value;
    }
    ~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }
    NiPointer& operator=(T* value) {
        T* old = m_pObject;
        if (old != value) {
            if (value) value->IncRefCount();
            m_pObject = value;
            if (old) old->DecRefCount();
        }
        return *this;
    }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }
};
class TESBoundObject {
public:
    struct Methods { void *objectMethods[94]; void (*Clone3D)(TESBoundObject*, TESObjectREFR*, NiPointer<NiAVObject>&); } *methods;
};
class TESObjectLIGH : public TESBoundObject {
public:
    char formComponents[0x140];
    struct { int time; unsigned radius, color, flags; } data;
};
class TESModel {
public:
    struct Methods { void *modelMethods[9]; BGSModelMaterialSwap *(*GetAsModelMaterialSwap)(TESModel*); } *methods;
};
class TESObjectREFR {
public:
    struct Methods {
        void *referenceMethods[134];
        NiAVObject *(*Load3D)(TESObjectREFR*, bool);
        void *modelQueries[9];
        TESModel *(*GetTESModel)(TESObjectREFR*);
    } *methods;
};
class TaskQueueInterface {
public:
    void QueueApplyMaterialSwap(NiAVObject*, BGSMaterialSwap*, float, bool, bool);
};
extern TaskQueueInterface *TaskQueueInterface_pInstance;
namespace nsInventory3DManager {
class NewInventoryMenuItemLoadTask {
public:
    virtual ~NewInventoryMenuItemLoadTask();
    char taskState[0x28]; long refCount;
    char queueState[0x54];
    struct ModelEntry { char resourceData[0x20]; NiPointer<NiAVObject> model; };
    struct HandleEntry { ModelEntry *handle; char requestData[16]; };
    struct {
        unsigned capacity;
        union { HandleEntry local[1]; HandleEntry* heap; };
        unsigned size;
        HandleEntry *buffer() { return capacity & 0x80000000 ? local : heap; }
    } HandlesA;
    unsigned BusyList;
    unsigned __int64 ItemHash;
    void *spMaterialSwapMaterialTask, *spMaterialSwapTextureTask;
    TESForm *pFormToLoad;
    TESBoundObject *pBound;
    void IncRefCount() { _InterlockedIncrement(&refCount); }
    void DecRefCount() { if (!_InterlockedDecrement(&refCount)) delete this; }
};
}
class Inventory3DManager {
    char modelDisplayState[0xa8];
    NiPointer<nsInventory3DManager::NewInventoryMenuItemLoadTask> spLoadTask;
    TESObjectREFR* pTempRef;
protected:
    void FinishItemLoadTask();
    void AddLoadedModel(TESForm*, TESBoundObject*, NiPointer<NiAVObject>, unsigned __int64);
    void SetupItemForDisplay(TESForm*);
};
enum { MagicEffect = 0x15, Spell = 0x19, Book = 0x1e, Light = 0x22, Shout = 0x7b };
// src: PC_PDB_2019 0x14128d6b0
void Inventory3DManager::FinishItemLoadTask() {
    NiPointer<NiAVObject> spnewModel;
    TESForm* form = spLoadTask->pFormToLoad;
    TESBoundObject* bound = spLoadTask->pBound;
    if (bound) {
        unsigned type = form->cFormType;
        if (type == Spell || type == Shout || type == MagicEffect) {
            bound->methods->Clone3D(bound, 0, spnewModel);
        } else if (type == Book) {
            if (spLoadTask->HandlesA.size)
                spnewModel = static_cast<NiAVObject*>(spLoadTask->HandlesA.buffer()->handle->model->Clone());
        } else if (pTempRef) {
            bool wasSet = false;
            TESObjectLIGH *light = static_cast<TESObjectLIGH*>(bound);
            if (type == Light) {
                wasSet = ((light->data.flags >> 5) & 1) != 0;
                light->data.flags |= 0x20;
            }
            spnewModel = pTempRef->methods->Load3D(pTempRef, false);
            if (type == Light) {
                if (wasSet) light->data.flags |= 0x20;
                else light->data.flags &= ~0x20u;
            }
        }
        TESModel *model = pTempRef ? pTempRef->methods->GetTESModel(pTempRef) : 0;
        if (spnewModel) {
            if (model) {
                BGSModelMaterialSwap *swap = model->methods->GetAsModelMaterialSwap(model);
                if (swap && (swap->pSwapForm || swap->fColorRemappingIndex != FLT_MAX)) {
                    spnewModel->SetAppCulled(true);
                    TaskQueueInterface_pInstance->QueueApplyMaterialSwap(spnewModel, swap->pSwapForm, swap->fColorRemappingIndex, true, true);
                }
            }
            const unsigned __int64& itemHash = spLoadTask->ItemHash;
            AddLoadedModel(form, bound, spnewModel, itemHash);
            SetupItemForDisplay(form);
        }
    }
    spLoadTask = 0;
}
}   // namespace ns_Inventory3DManager_FinishItemLoadTask
