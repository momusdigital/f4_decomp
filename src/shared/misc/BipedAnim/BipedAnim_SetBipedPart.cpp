#include "f4_common.h"
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#include "BSIntrusiveRefCounted.h"
#include "TESObjectREFR.h"
#include "BSPointerHandle.h"
#include "NiPointer.h"
#include "MemoryManager.h"
#include <stddef.h>
#include "shared/TESModel.h"
#include "NiAVObject.h"
#include "types/BGSObjectInstanceExtra.h"
#include "types/ModelReferenceEffect.h"
#include "types/NiNode.h"
#include "types/TBO_InstanceData.h"
#include "types/TESObject.h"
#include "types/WeaponAnimationGraphManagerHolder.h"

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

// BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_(ObjectRefHandle& handle, TESObjectREFR*& reference);

// Intrusive smart pointer: the constructor retains, the destructor releases and deletes at zero.
template<class T> struct BSTSmartPointerIntrusiveRefCount;
template<class T, template<class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer(T* target) : pPtr(target)
    {
        if (pPtr)
            _InterlockedIncrement(reinterpret_cast<long*>(&pPtr->uiRefCount));
    }
    ~BSTSmartPointer()
    {
        T* target = pPtr;
        if (target && !target->DecRef())
            delete target;
    }

    T* pPtr;
};

enum SEX { kMale, kFemale };
enum BIPED_OBJECT { kSlotCount = 32 };
enum FormType { kArmor = 0x1d, kLight = 0x22, kArmorAddon = 0x69 };


class BGSObjectInstance {
public:
    BGSObjectInstance(TESForm* base, TBO_InstanceData* data);
    ~BGSObjectInstance()
    {
        TBO_InstanceData* data = instanceData;
        if (data && !data->DecRef())
            delete data;
    }
    BGSObjectInstance& operator=(const BGSObjectInstance& other);
    bool operator==(const BGSObjectInstance& other) const
    {
        return object == other.object && instanceData == other.instanceData;
    }

    TESForm* object;
    TBO_InstanceData* instanceData;
};

template<class T>
class BGSObjectInstanceT : public BGSObjectInstance {
public:
    T* operator->() const { return static_cast<T*>(object); }
};

class BGSBipedObjectForm : public BaseFormComponent {
public:
    virtual bool HasPart(BIPED_OBJECT slot) const;
    unsigned int slots;
};

class TESBoundObject : public TESForm {};

class TESRace;
class TESRaceForm : public BaseFormComponent {
public:
    TESRace* pFormRace;
};

// Only the biped component is named; the components before it are not used here.
class TESObjectARMO : public TESBoundObject {
public:
    char otherComponents[0x1e0 - sizeof(TESBoundObject)];
    BGSBipedObjectForm bipedForm;
};


class TESObjectARMA : public TESObject, public TESRaceForm, public BGSBipedObjectForm {
public:
    unsigned int GetTextureCount(SEX sex) const;
    struct OBJ_ARMA {
        unsigned char cPriorityA[2];
        unsigned char cModelRange[2];
        unsigned char cUnused[2];
        unsigned char cSoundValue;
        float fWeaponAdjust;
    } data;
    unsigned char GetPriority(SEX sex) const { return data.cPriorityA[sex]; }
};

class TESRace : public TESForm {
public:
    char otherComponents[0x68 - sizeof(TESForm)];
    BGSBipedObjectForm firstPersonParts;
};

class TESNPC : public TESBoundObject {
public:
    SEX GetSex();

    char otherComponents[0x1b0 - sizeof(TESBoundObject)];
    TESRaceForm raceForm;
};

class BipedAnim;
typedef BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount> BipedPointer;
class PlayerCharacter {
public:
    bool Is1stPersonBiped(const BipedPointer& biped);
};

extern NiPointer<PlayerCharacter> pPlayer;
extern "C" bool bSkipRemovePart;

class BGSTextureSet;
struct BIPOBJECT {
    BGSObjectInstance Parent;
    BGSObjectInstanceExtra* pModExtra;
    TESObjectARMA* pArmorAddon;
    TESModel* pPart;
    BGSTextureSet* pSkinTexture;
    NiAVObject* spPartClone;
    void* HandleList;
    WeaponAnimationGraphManagerHolder* spObjectGraphManager;
    ModelReferenceEffect* spHitEffect;
    bool bSkinned;
};


class BipedAnim : public BSIntrusiveRefCounted {
public:
    ~BipedAnim();
    static void operator delete(void* address) { MemoryManager::Instance().Deallocate(address, false); }

    void RemovePart(BIPOBJECT* part, bool immediate);
    void RemovePart(TESModel* model, bool immediate);
    void RemovePart(BIPED_OBJECT slot, bool immediate)
    {
        if (!bSkipRemovePart)
            RemovePart(&object[slot], immediate);
    }
    void SetBipedPart(const BGSObjectInstanceT<TESObjectARMO>& arArmor, TESObjectARMA* apArma,
                      TESModel* apModel, BGSTextureSet* apSkinTexture);

    NiNode* pRoot;
    BIPOBJECT object[44];
    BIPOBJECT bufferedObjects[44];
    ObjectRefHandle hActorRef;
};

static_assert(offsetof(BipedAnim, object) == 0x10, "current equipment");
static_assert(offsetof(BipedAnim, bufferedObjects) == 0xf30, "buffered equipment");
static_assert(offsetof(BipedAnim, hActorRef) == 0x1e50, "actor handle");
static_assert(offsetof(BIPOBJECT, pArmorAddon) == 0x18, "armor add-on");
static_assert(offsetof(BIPOBJECT, pPart) == 0x20, "part");
static_assert(offsetof(BIPOBJECT, pSkinTexture) == 0x28, "skin");
static_assert(offsetof(TESObjectARMA, data) == 0x40, "priorities");
static_assert(offsetof(TESObjectARMO, bipedForm) == 0x1e0, "armor biped slots");
static_assert(offsetof(TESRace, firstPersonParts) == 0x68, "first person slots");
static_assert(offsetof(TESNPC, raceForm) == 0x1b0, "race component");
static_assert(sizeof(BipedAnim) == 0x1e58, "Biped layout");
static_assert(sizeof(BIPOBJECT) == 0x58, "Equipment slot size");

// src: PC_PDB_2019 0x1401be950
void BipedAnim::SetBipedPart(const BGSObjectInstanceT<TESObjectARMO>& arArmor, TESObjectARMA* apArma,
                             TESModel* apModel, BGSTextureSet* apSkinTexture)
{
    TESObjectREFR* spactorRef = nullptr;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_(hActorRef, spactorRef);
    if (!spactorRef)
        return;

    {
        bool firstPerson = false;
        BipedPointer spthis(this);
        TESObjectREFR* actor = spactorRef;
        if (apModel && pPlayer->Is1stPersonBiped(spthis))
            firstPerson = true;
        TESNPC* npc = static_cast<TESNPC*>(actor->data.pObjectReference);
        SEX sex = npc->GetSex();

        // Remove any conflicting pieces before attaching the new models.
        for (unsigned int i = 0; i < kSlotCount; ++i) {
            BIPED_OBJECT slot = static_cast<BIPED_OBJECT>(i);
            if (!arArmor->bipedForm.HasPart(slot) || !object[i].Parent.object ||
                object[i].Parent == arArmor || apArma == object[i].Parent.object)
                continue;
            if (object[i].Parent.object->cFormType == kArmor || object[i].Parent.object->cFormType == kLight)
                RemovePart(object[i].pPart, true);
            else if (!object[i].pArmorAddon || apArma->GetPriority(sex) > object[i].pArmorAddon->GetPriority(npc->GetSex()))
                RemovePart(slot, true);
        }

        // Only one slot should carry the armor instance. Other slots refer to the add-on.
        bool assignedArmor = false;
        for (unsigned int i = 0; i < kSlotCount; ++i) {
            BIPED_OBJECT slot = static_cast<BIPED_OBJECT>(i);
            if (!apArma->HasPart(slot) || (firstPerson && !npc->raceForm.pFormRace->firstPersonParts.HasPart(slot)))
                continue;
            if (object[i].Parent.object && (object[i].Parent.object->cFormType == kArmorAddon || assignedArmor) &&
                object[i].pArmorAddon->GetPriority(npc->GetSex()) > apArma->GetPriority(sex))
                continue;
            // A priority tie queries texture set zero even when the NPC uses the other priority.
            if (object[i].pArmorAddon && object[i].pArmorAddon != apArma &&
                object[i].pArmorAddon->GetPriority(sex) == apArma->GetPriority(sex) &&
                !object[i].pArmorAddon->GetTextureCount(kMale))
                continue;
            // Each arm sets the parent instance together with its add-on.
            // The game tests the slot index against the slot count here although the loop bound
            // already limits it; the compare is kept as the game has it.
            if (i > kSlotCount || (!assignedArmor && arArmor->bipedForm.HasPart(slot))) {
                object[i].Parent = arArmor;
                object[i].pArmorAddon = apArma;
                assignedArmor = true;
            } else {
                {
                    BGSObjectInstance instance(apArma, 0);
                    object[i].Parent = instance;
                }
                object[i].pArmorAddon = apArma;
            }
            object[i].pPart = apModel;
            // Preserve an existing skin if no override was supplied.
            if (apSkinTexture)
                object[i].pSkinTexture = apSkinTexture;
        }
    }

    // The lookup hands back a counted reference; it was checked non-null above.
    spactorRef->DecRefCount();
}
