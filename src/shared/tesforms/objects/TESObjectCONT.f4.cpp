// Functions of shared/tesforms/objects/TESObjectCONT in the original source (src: PDB 1.10.155).
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "Actor.h"
#include "BSExtraData.h"
#include "BSIntrusiveRefCounted.h"
#include "BSTSmallArrayHeapAllocator_16.h"
#include <new>
#include "Setting.h"
#include "shared/FormFactoryBase.h"
#include "types/TESFullName.h"
#include "types/TBO_InstanceData.h"

// @f4 0x140339850  shared/tesforms/objects/TESObjectCONT.cpp:293
#pragma push_macro("BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_TESObjectCONT_Activate {
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ReferenceHandle;
class PlayerCharacter;
enum DIALOGUE_TYPE : int;
enum DIALOGUE_SUBTYPE : int;
enum PACKAGE_OBJECT_TYPE { kNoObjectType = 0 };
enum ContainerMenuMode : int;
enum ITEM_REMOVE_REASON : int;


class TESBoundObject : public TESForm {
public:
    unsigned char boundComponents[0x48];
};

class TESKey : public TESBoundObject, public TESFullName {};

class BGSOpenCloseForm {
public:
    enum OPEN_STATE { kOpen = 1 };
    virtual ~BGSOpenCloseForm();
    virtual void HandleOpenStart(TESObjectREFR*, TESObjectREFR*, bool);
    virtual void HandleCloseStart(TESObjectREFR*, TESObjectREFR*, bool);
    virtual void HandleOpenFinish(TESObjectREFR*, TESObjectREFR*);
};

struct REFR_LOCK {
    unsigned char cBaseLevel;
    TESKey* pKey;
    char cFlags;
};

class ExtraLock : public BSExtraData {
public:
    REFR_LOCK* pLock;
};

class BSTSmallArrayHeapAllocatorCore {
public:
    unsigned uiAllocSize : 31;
    unsigned uiUsingInternalBuffer : 1;
    union {
        void* heap;
        unsigned local[2];
    } Buffer;
    BSTSmallArrayHeapAllocatorCore() {
        uiAllocSize = 0;
        uiUsingInternalBuffer = 1;
    }
    void* GetBuffer() { return uiUsingInternalBuffer ? Buffer.local : Buffer.heap; }
};

extern void BSTSmallArrayHeapAllocatorCore_Deallocate(BSTSmallArrayHeapAllocatorCore* self);
extern const void* BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_16_vftable[];

// The allocator is passed through its functor and no vtable reset follows the append.
struct SmallFunctor {
    const void* const* vtable;
    BSTSmallArrayHeapAllocatorCore* allocator;
};
// The append receives the two fields of the functor by address.
extern unsigned BSTArrayBase_AddUninitialized(BSTArrayBase* self, const SmallFunctor& functor, unsigned allocSize, unsigned elemSize);

// The four stack indices use the inline storage starting at the core's Buffer.
struct ItemStackAllocator : BSTSmallArrayHeapAllocatorCore {
    unsigned extendedBuffer[2];
};

static_assert(sizeof(ItemStackAllocator) == sizeof(BSTSmallArrayHeapAllocator<16>), "stack allocator size");

struct ItemStacks : ItemStackAllocator, BSTArrayBase {
    ~ItemStacks() {
        if (GetBuffer()) {
            BSTSmallArrayHeapAllocatorCore_Deallocate(this);
            size = 0;
        }
    }
    void Push(unsigned value) {
        SmallFunctor functor = { BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_16_vftable, this };
        unsigned index = BSTArrayBase_AddUninitialized(this, functor, uiAllocSize, sizeof(unsigned));
        if (index != 0xffffffff)
            new (&static_cast<unsigned*>(GetBuffer())[index]) unsigned(value);
    }
};

struct RemoveItemData {
    ItemStacks StackDataA;
    TESBoundObject* pObject;
    int iNumber;
    ITEM_REMOVE_REASON eReason;
    TESObjectREFR* pOtherContainer;
    const NiPoint3* pDropLoc;
    const NiPoint3* pRotate;
    RemoveItemData(TESBoundObject* item, int count, ITEM_REMOVE_REASON reason, TESObjectREFR* other)
        : pObject(item), iNumber(count), eReason(reason), pOtherContainer(other), pDropLoc(0), pRotate(0) {}
};

// The virtual call at slot 109 writes a handle through its second argument.
struct ReferenceMethods {
    void* precedingSlots[109];
    ReferenceHandle* (*RemoveItem)(TESObjectREFR*, ReferenceHandle*, RemoveItemData*);
};


class BGSObjectInstance {
public:
    TESForm* pObject;
    TBO_InstanceData* spInstanceData;
    BGSObjectInstance(TESForm* form, TBO_InstanceData* instanceData);
    ~BGSObjectInstance() {
        TBO_InstanceData* data = spInstanceData;
        if (data && !data->DecRef())
            delete data;
    }
};

// The intervening form components put the open and close interface at offset 0xf0.
class ContainerComponents : public TESBoundObject {
    unsigned char components[0x88];
};

class TESObjectCONT : public ContainerComponents, public BGSOpenCloseForm {
public:
    virtual bool Activate(TESObjectREFR* apItemActivated, TESObjectREFR* apActionRef,
                          TESBoundObject* apObjecttoGet, int aicount);
};

extern TESObjectREFR* TESObjectREFR_pPlayerRefr;
extern PlayerCharacter* pPlayer_2;
extern const char* sOpenWithKey_uValue_str;

extern bool TESObjectREFR_IsAnOwner(TESObjectREFR const* self, Actor const* apTestOwner, bool abUseFaction, bool abRequiresOwner);
extern bool AIProcess_ProcessGreet_DIALOGUE_TYPE(AIProcess* self, Actor* apActor, DIALOGUE_TYPE aeType, DIALOGUE_SUBTYPE aeSubtype,
                          TESObjectREFR* apTarget, BGSDialogueBranch* apBranch, bool abForceSub,
                          bool abStop, bool abQue, bool abSayCallBack);
extern REFR_LOCK* TESObjectREFR_GetLock(TESObjectREFR const* self);
extern ExtraLock* TESObjectREFR_GetExtraLock_TESObjectREFR_ExtraData(TESObjectREFR* self);
extern bool Actor_HasObjects(Actor const* self, TESBoundObject* apObj, PACKAGE_OBJECT_TYPE aeFormID, int ainumber,
                          unsigned int aId, PACKAGE_OBJECT_TYPE& aeMatchId);
extern void REFR_LOCK_SetLocked(REFR_LOCK* self, bool abLocked);
extern void TESObjectREFR_AddLockChange(TESObjectREFR* self);
extern int BSsprintf_char_uint64(char* apDest, unsigned __int64 auiSize, char const* apFormat, ...);
extern void SendHUDMessage_ShowHUDMessage(char const* apcMessageA, char const* apcSoundA, bool abThrottle, bool abWarning);
extern bool TESObjectREFR_ActivateRef(TESObjectREFR* self, TESObjectREFR* apActionRef, TESBoundObject* apObjecttoGet, int aiCount,
                          bool abDefaultProcessingOnly, bool abFromScript, bool abLooping);
extern bool PlayerCharacter_TryUnlockObject(PlayerCharacter* self, TESObjectREFR* apLockedRef, bool abAutoAttempt);
extern BGSOpenCloseForm::OPEN_STATE BGSOpenCloseForm_GetOpenState(TESObjectREFR const* apRef);
extern void ContainerMenu_OpenContainerMenu(TESObjectREFR& arContainer, ContainerMenuMode aeMode, bool aContainerAnimatingOpen);
extern void BGSOpenCloseForm_HandleActivate(TESObjectREFR* apItemActivated, TESObjectREFR* apActionRef);
extern bool BGSOpenCloseForm_SetOpenState(TESObjectREFR* apRef, bool abOpen, bool abSnap);
// GetHandle writes through a result pointer after the receiver.
extern ReferenceHandle& TESObjectREFR_GetHandle(TESObjectREFR* self, ReferenceHandle* result);
// The setter receives the address returned by GetHandle.
extern void ExtraDataList_SetOpenCloseActivateRef(ExtraDataList* self, const ReferenceHandle& ahRef);
extern bool ExtraDataList_GetOwnedNoCrime(ExtraDataList const* self);
extern void Actor_StealAlarm(Actor* self, TESObjectREFR* apRef, BGSObjectInstance* apObj, int ainumb,
                          int aiTotal, TESForm* apowner, bool abAllowWarning);

// src: PC_PDB_2019 0x140339850
bool TESObjectCONT::Activate(TESObjectREFR* apItemActivated, TESObjectREFR* apActionRef,
                             TESBoundObject* apObjecttoGet, int aicount) {
    Actor* actor = apActionRef
        ? (apActionRef->cFormType == 0x41 ? static_cast<Actor*>(apActionRef) : 0)
        : 0;
    PACKAGE_OBJECT_TYPE eUseItem = kNoObjectType;
    if (actor) {
        bool owner = false;
        if (apActionRef != TESObjectREFR_pPlayerRefr) {
            owner = TESObjectREFR_IsAnOwner(apItemActivated, actor, true, false);
        } else {
            AIProcess_ProcessGreet_DIALOGUE_TYPE(actor->pCurrentProcess, actor, DIALOGUE_TYPE(7), DIALOGUE_SUBTYPE(0x77),
                          apItemActivated, 0, false, false, false, false);
        }

        REFR_LOCK* lock = TESObjectREFR_GetLock(apItemActivated);
        ExtraLock* extraLock = TESObjectREFR_GetExtraLock_TESObjectREFR_ExtraData(apItemActivated);
        if (lock && (lock->cFlags & 1) && !owner) {
            if (lock->pKey && Actor_HasObjects(actor, lock->pKey, kNoObjectType, 1, 0, eUseItem)) {
                if (actor == TESObjectREFR_pPlayerRefr) {
                    if (extraLock) {
                        REFR_LOCK_SetLocked(extraLock->pLock, false);
                        TESObjectREFR_AddLockChange(apItemActivated);
                    }
                    const char* fmt = sOpenWithKey_uValue_str;
                    char pkeymessage[0xff];
                    BSsprintf_char_uint64(pkeymessage, sizeof(pkeymessage), fmt, lock->pKey->GetFullName());
                    SendHUDMessage_ShowHUDMessage(pkeymessage, "UILockpickingUnlock", true, true);
                    TESObjectREFR_ActivateRef(apItemActivated, actor, 0, 1, false, false, false);
                    return true;
                }
            } else if (actor == TESObjectREFR_pPlayerRefr) {
                if (!PlayerCharacter_TryUnlockObject(pPlayer_2, apItemActivated, false))
                    return false;
            } else if (extraLock) {
                REFR_LOCK_SetLocked(extraLock->pLock, false);
                TESObjectREFR_AddLockChange(apItemActivated);
            }
        }

        if (actor == TESObjectREFR_pPlayerRefr) {
            bool opened = BGSOpenCloseForm_GetOpenState(apItemActivated) == BGSOpenCloseForm::kOpen;
            ContainerMenu_OpenContainerMenu(*apItemActivated, ContainerMenuMode(0), !opened);
            if (opened)
                HandleOpenFinish(apItemActivated, actor);
            else
                BGSOpenCloseForm_HandleActivate(apItemActivated, actor);
            return true;
        }

        BGSOpenCloseForm_SetOpenState(apItemActivated, true, false);
        ExtraDataList* extra = apItemActivated->spExtraList.pPtr;
        ReferenceHandle handle;
        const ReferenceHandle& active = TESObjectREFR_GetHandle(apItemActivated, &handle);
        ExtraDataList_SetOpenCloseActivateRef(extra, active);

        if (apObjecttoGet) {
            RemoveItemData data(apObjecttoGet, aicount, ITEM_REMOVE_REASON(4), actor);
            data.StackDataA.Push(0);
            ReferenceHandle dropped;
            const ReferenceMethods* methods = *reinterpret_cast<const ReferenceMethods* const*>(apItemActivated);
            methods->RemoveItem(apItemActivated, &dropped, &data);
        }

        BGSObjectInstance objInstance(apObjecttoGet, 0);
        if (!TESObjectREFR_IsAnOwner(apItemActivated, actor, true, false) &&
            !ExtraDataList_GetOwnedNoCrime(apItemActivated->spExtraList.pPtr)) {
            Actor_StealAlarm(actor, apItemActivated, &objInstance, aicount, 1, 0, true);
        }
        return true;
    }
    return false;
}
}   // namespace ns_TESObjectCONT_Activate
#pragma pop_macro("BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x14033a8e0  shared/formcomponents/TESForm.h:231
namespace ns_ConcreteObjectFormFactory_TESObjectCONT_31_3_3_ctor {
// The constructor of ConcreteObjectFormFactory<TESObjectCONT, 31, 3, 3>: its ConcreteFormFactory part stores the name
// and registers the factory for form type 31 (0x1f); then it sets its own vtable.  src: RTTI (the vtables it stores)

class TESObjectCONT;  // src: RTTI

// The base of every form factory: holds the factory's name.  src: RTTI (IFormFactory)
class __declspec(novtable) LocalIFormFactory {
public:
    LocalIFormFactory(const char* a_name) : name(a_name) {}
    virtual ~LocalIFormFactory();

    const char* name;  // 08
};

void IFormFactory_RegisterFormFactory(uint8_t a_formType, LocalIFormFactory* a_factory);  // registers the factory for a form type

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public LocalIFormFactory {
public:
    ConcreteFormFactory(const char* a_name) : LocalIFormFactory(a_name) { IFormFactory_RegisterFormFactory(FORM_TYPE, this); }
    virtual ~ConcreteFormFactory();
};

// A form factory for object forms.  src: RTTI
template <class T, uint32_t FORM_TYPE, uint32_t A, uint32_t B>
class ConcreteObjectFormFactory : public ConcreteFormFactory<T, FORM_TYPE> {
public:
    ConcreteObjectFormFactory(const char* a_name);
    virtual ~ConcreteObjectFormFactory();
};

template <class T, uint32_t FORM_TYPE, uint32_t A, uint32_t B>
ConcreteObjectFormFactory<T, FORM_TYPE, A, B>::ConcreteObjectFormFactory(const char* a_name)
    : ConcreteFormFactory<T, FORM_TYPE>(a_name)
{
}

template ConcreteObjectFormFactory<TESObjectCONT, 31, 3, 3>::ConcreteObjectFormFactory(const char* a_name);
}   // namespace ns_ConcreteObjectFormFactory_TESObjectCONT_31_3_3_ctor

// @f4 0x14033a950
namespace ns_ConcreteObjectFormFactory_TESObjectCONT_31_3_3_dtor {
// The destructor of ConcreteFormFactory<TESObjectCONT, 31>: clears the factory slot of form type 31 (0x1f), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

class TESObjectCONT;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase {
public:
    void ConcreteObjectFormFactory_TESObjectCONT_31_3_3_dtor();
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(FORM_TYPE);
}

// The same code as the destructor, under its own address (the destructor's name belongs to another copy of it).
template <class T, uint32_t FORM_TYPE>
void ConcreteFormFactory<T, FORM_TYPE>::ConcreteObjectFormFactory_TESObjectCONT_31_3_3_dtor()
{
    this->ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory();
}

template void ConcreteFormFactory<TESObjectCONT, 31>::ConcreteObjectFormFactory_TESObjectCONT_31_3_3_dtor();
}   // namespace ns_ConcreteObjectFormFactory_TESObjectCONT_31_3_3_dtor

// @f4 0x142b65120
namespace ns_atexit_sContainerFactory {
// Destroys the global ConcreteFormFactory<TESObjectCONT, 31>: clears the factory slot of form type 31 (0x1f), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

class TESObjectCONT;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase {
public:
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(FORM_TYPE);
}

// The global factory for TESObjectCONT (form type 31).
extern ConcreteFormFactory<TESObjectCONT, 31> sContainerFactory;

// Destroys the global factory at shutdown.
void atexit_sContainerFactory()
{
    sContainerFactory.ConcreteFormFactory<TESObjectCONT, 31>::~ConcreteFormFactory();
}
}   // namespace ns_atexit_sContainerFactory
