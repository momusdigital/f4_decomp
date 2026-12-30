// Functions of game/ai/combat/Projectile in the original source (src: PDB 1.10.155).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "IKeywordFormBase.h"
#include "ActorValueOwner.h"
#include "NiMatrix3.h"
#include "BaseFormComponent.h"
#include "BSSoundHandle.h"
#include "NiBound.h"
#include "BSIntrusiveRefCounted.h"
#include "NiTransform.h"
#include "BSReadWriteLock.h"
#include "NiPoint3.h"
#include "TESForm.h"
#include "BSHandleRefObject.h"
#include "BSPointerHandle.h"
#include "NiRefObject.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "Setting.h"
#include <float.h>
#include <new>
#include "MemoryManager.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "NiPoint3A.h"
#include "BSScrapArray.h"
#include "TESObjectREFR.h"
#include "Actor.h"
#include "NiPointer.h"
#include "BSTArray_inst.h"
#include "NiObject.h"
#include "OBJ_REFR.h"
#include <math.h>
#include "hkcdRay.h"
#include "hkAabb16.h"
#include "BSTEventSource.h"
#include "shared/BGSEquipIndex.h"
#include "shared/BSPointerHandleManagerInterface.h"
#include "shared/BSTIteratorBase.h"
#include "BSFixedString.h"
#include "shared/HandleManager.h"
#include "hknpCollisionTypes.h"
#include "NiAVObject.h"
#include "shared/hknpThreadSafetyCheck.h"
#include "shared/EffectSetting.h"
#include "BSTEventSink.h"
#include "shared/BGSObjectInstanceT.h"
#include "TESFileContainer.h"
#include "IAnimationGraphManagerHolder.h"
#include "shared/BGSObjectInstance.h"
#include "BSTSingletonSDM.h"
#include "shared/TESObjectWEAP.h"
#include "shared/hknpMaterialIdDiscriminant.h"
#include "shared/QueuedFile.h"
#include "shared/CFilter.h"
#include "types/TESObjectCELL.h"
#include "types/RunAnimationsParams.h"
#include "types/BGSMaterialType.h"
#include "types/bhkNPCollisionObject.h"
#include "types/NiNode.h"
#include "types/BGSLoadFormBuffer.h"
#include "types/bhkCollisionQueryResultHandle.h"
#include "types/CombatController.h"
#include "types/TBO_InstanceData.h"
#include "types/ActorCause.h"
#include "types/BSMagicShaderParticles.h"
#include "types/LOADED_REF_DATA.h"
#include "types/ExtraDataList.h"
#include "types/BSAnimationGraphEvent.h"
#include "types/BGSLocation.h"
#include "types/BGSAnimationSequencer.h"
#include "types/BGSDialogueBranch.h"
#include "types/NiCamera.h"
#include "types/BGSLoadGameBuffer.h"
#include "types/TESFaction.h"
#include "types/MagicCaster.h"
#include "types/NiExtraDataContainer.h"
#include "types/TESContainer.h"
#include "types/bhkPhysicsSystem.h"
#include "types/TaskQueueInterface.h"
#include "types/BSAnimationGraphManager.h"
#include "types/BGSProjectileData.h"
#include "types/NiTimeController.h"
#include "types/BGSSaveLoadFormHeader.h"
#include "enums/COL_LAYER.h"

// @f4 0x140fc8380  game/ai/combat/Projectile.cpp:4972
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace ns_Projectile_ImpactData_SaveGame {
#define NIPOINT3COPY_SPECIAL_MEMBERS


// src: RTTI (TESObjectREFR); only the slots this function needs
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    virtual void vf04a();
    virtual void vf04b();
    virtual void vf04c();
    virtual void vf04d();
    virtual void vf04e();
    virtual void vf04f();
    virtual void vf050();
    virtual void vf051();
    virtual void vf052();
    virtual void vf053();
    virtual void vf054();
    virtual void vf055();
    virtual void vf056();
    virtual void vf057();
    virtual void vf058();
    virtual void vf059();
    virtual void vf05a();
    virtual void vf05b();
    virtual void vf05c();
    virtual void vf05d();
    virtual void vf05e();
    virtual void vf05f();
    virtual void vf060();
    virtual void vf061();
    virtual void vf062();
    virtual void vf063();
    virtual void vf064();
    virtual void vf065();
    virtual void vf066();
    virtual void vf067();
    virtual void vf068();
    virtual void vf069();
    virtual void vf06a();
    virtual void vf06b();
    virtual void vf06c();
    virtual void vf06d();
    virtual void vf06e();
    virtual void vf06f();
    virtual void vf070();
    virtual void vf071();
    virtual void vf072();
    virtual void vf073();
    virtual void vf074();
    virtual void vf075();
    virtual void vf076();
    virtual void vf077();
    virtual void vf078();
    virtual void vf079();
    virtual void vf07a();
    virtual void vf07b();
    virtual void vf07c();
    virtual void vf07d();
    virtual void vf07e();
    virtual void vf07f();
    virtual void vf080();
    virtual void vf081();
    virtual void vf082();
    virtual void vf083();
    virtual void vf084();
    virtual void vf085();
    virtual void vf086();
    virtual void vf087();
    virtual void vf088();
    virtual void vf089();
    virtual void vf08a();
    virtual void vf08b();
    // src: reasoned name (slot 140, the reference's loaded 3D root)
    virtual NiAVObject* Get3D() const;
};



struct HandleEntry
{
    uint32_t uiBits;             // age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];   // the handle table of the handle manager

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // @f4-second-body 0x14000ab60
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& ahHandle, NiPointer<T>& aspObject)
    {
        uint32_t uiHandle = ahHandle.iBits;
        if (uiHandle)
        {
            uint32_t uiIndex = uiHandle & 0x1fffff;
            uint32_t uiAge = uiHandle & 0x3e00000;
            HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            aspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.uiBits & 0x4000000) || (rEntry.uiBits & 0x3e00000) != uiAge
                || (static_cast<uint32_t>(aspObject->m_uiRefCount) >> 11) != uiIndex)
            {
                ahHandle.iBits = 0;
                aspObject = 0;
            }
        }
        else
        {
            aspObject = 0;
        }
        return aspObject != 0;
    }
};

// src: PC_PDB_2019 (BGSSaveGameBuffer)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();
    void SaveFormID(const TESForm* apForm, unsigned int auiVersion);
    void SaveDataEndian(const void* apData, unsigned int auiLength, unsigned int auiSize, unsigned int auiVersion);
    template <class T>
    void SaveData(const T* apValues, unsigned int auiSize, unsigned int auiVersion)
    {
        if (auiSize == sizeof(T))
            SaveValue(*apValues);
        else
            SaveDataEndian(apValues, auiSize, sizeof(T), auiVersion);
    }
    // src: reasoned name (writes one value of the buffer's own size in place; takes it by value)
    template <class T>
    void SaveValue(T value)
    {
        unsigned int uiEnd = iBufferPosition + sizeof(T);
        if (uiEnd > iBufferSize)
            ExpandBuffer(uiEnd);
        *reinterpret_cast<T*>(pBuffer + iBufferPosition) = value;
        iBufferPosition = uiEnd;
    }

protected:
    void ExpandBuffer(unsigned int auiSize);

public:
    char* pBuffer;                  // 08
    unsigned int iBufferSize;       // 10
    unsigned int iBufferPosition;   // 14
};

// src: PC_PDB_2019 (BGSSaveFormBuffer)
class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
public:
    BGSSaveLoadFormHeader Header;   // 18
    TESForm* pForm;                 // 28
};


namespace BGSBodyPartDefs
{
    enum LIMB_ENUM
    {
    };
}

enum COL_LAYER
{
};

enum ImpactResult
{
};

// src: PC_PDB_2019 (Projectile)
class Projectile
{
public:
    // src: PC_PDB_2019 (Projectile::ImpactData)
    struct ImpactData
    {
        void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);

        NiPoint3 kLocation;                                                         // 00
        NiPoint3 kNormal;                                                           // 0c
        bhkCollisionQueryResultHandle hImpactDecalQuery;                            // 18
        BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hCollidee;   // 20
        NiPointer<bhkNPCollisionObject> spColObj;                                   // 28
        BGSMaterialType* pMaterialType;                                             // 30
        BGSBodyPartDefs::LIMB_ENUM eDamageLimb;                                     // 38
        COL_LAYER eCollisionLayer;                                                  // 3c
        NiPointer<NiNode> spClosestBone;                                            // 40
        ImpactResult eResultOverride;                                               // 48
        float fDecalSize;                                                           // 4c
        unsigned int iCollisionShapeKey;                                            // 50
        short sTargetWorldObjectCount;                                              // 54
        short sTargetWorldObjectIndex;                                              // 56
        bool bProcessed;                                                            // 58
        bool bSpellCast;                                                            // 59
        bool bEffectSpawned;                                                        // 5a
        bool bBackface;                                                             // 5b
    };
};

// src: symbol map (the lambda passed to BSVisit::TraverseScenegraphNPCollision in ImpactData::SaveGame; captures this)
struct lambda_515f487838d9bf3d9c19022d0b1ea5cd
{
    Projectile::ImpactData* pThis;
};

// src: symbol map (BSVisit::TraverseScenegraphNPCollision<lambda_515f487838d9bf3d9c19022d0b1ea5cd>)
unsigned int BSVisit_TraverseScenegraphNPCollision_lambda_515f4878(NiAVObject* apRoot, lambda_515f487838d9bf3d9c19022d0b1ea5cd& arFunctor);

// src: PC_PDB_2019 0x140fc8380
void Projectile::ImpactData::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer)
{
    apSaveGameBuffer->SaveData(&kLocation, sizeof(kLocation), 0);
    apSaveGameBuffer->SaveData(&kNormal, sizeof(kNormal), 0);
    apSaveGameBuffer->SaveFormID(pMaterialType, 0);
    apSaveGameBuffer->SaveDataEndian(&eDamageLimb, 4, 4, 0);
    apSaveGameBuffer->SaveData(&bProcessed, sizeof(bProcessed), 0);
    sTargetWorldObjectCount = 0;
    sTargetWorldObjectIndex = 0;
    NiPointer<TESObjectREFR> spcollidee;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hCollidee, spcollidee);
    if (spcollidee && spColObj) {
        lambda_515f487838d9bf3d9c19022d0b1ea5cd kFunctor = { this };
        BSVisit_TraverseScenegraphNPCollision_lambda_515f4878(spcollidee->Get3D(), kFunctor);
    }
    apSaveGameBuffer->SaveData(&sTargetWorldObjectCount, sizeof(sTargetWorldObjectCount), 0);
    apSaveGameBuffer->SaveData(&sTargetWorldObjectIndex, sizeof(sTargetWorldObjectIndex), 0);
    apSaveGameBuffer->SaveFormID(spcollidee, 0);
    apSaveGameBuffer->SaveDataEndian(&eCollisionLayer, 4, 4, 0);
    apSaveGameBuffer->SaveDataEndian(&eResultOverride, 4, 4, 0);
    apSaveGameBuffer->SaveData(&bSpellCast, sizeof(bSpellCast), 0);
    apSaveGameBuffer->SaveData(&fDecalSize, sizeof(fDecalSize), 0);
    apSaveGameBuffer->SaveData(&bEffectSpawned, sizeof(bEffectSpawned), 0);
    apSaveGameBuffer->SaveData(&bBackface, sizeof(bBackface), 0);
    apSaveGameBuffer->SaveData(&iCollisionShapeKey, sizeof(iCollisionShapeKey), 0);
}
}   // namespace ns_Projectile_ImpactData_SaveGame
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")

// @f4 0x140fc8800  game/ai/combat/Projectile.cpp:5043
namespace ns_Projectile_ImpactData_FinishLoadGame {


class TESObjectREFR
{
public:
    virtual void Vf000();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Vf005();
    virtual void Vf006();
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
    virtual void Vf050();
    virtual void Vf051();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual const char* GetFormEditorID() const;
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
    virtual void Vf076();
    virtual void Vf077();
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
    virtual void Vf112();
    virtual void Vf113();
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
    virtual void Vf139();
    virtual NiAVObject* GetCurrent3D() const;
    uint8_t pad08[0xc];
    uint32_t formID;
    uint8_t pad18[0x8];
    BSHandleRefObject kHandle;
    void IncRefCount() { kHandle.IncRefCount(); }
    void DecRefCount() { kHandle.DecRefCount(); }
};



template <int A, int B> class BSUntypedPointerHandle { public: uint32_t iHandle; };
template <class T, class M> class BSPointerHandleManagerInterface
{
public:
    __declspec(noalias) static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21,5> >& ahHandle, NiPointer<T>& aspSmartPointerOut);
};


struct TraverseLambda
{
    void* pThis;
    short* pCount;
    NiPointer<bhkNPCollisionObject>* pFound;
};
void BSVisit_TraverseScenegraphNPCollision_lambda_198dabe5(NiAVObject* apObj, TraverseLambda& arFunctor);
void SaveGameWarning(const char* apFormat, ...);
extern const char str_World_object_count_has_changed_on_object[];

class Projectile
{
public:
    class ImpactData
    {
    public:
        NiPoint3 kLocation;
        NiPoint3 kNormal;
        bhkCollisionQueryResultHandle hImpactDecalQuery;
        BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,5> > hCollidee;
        uint32_t pad24;
        NiPointer<bhkNPCollisionObject> spColObj;
        BGSMaterialType* pMaterialType;
        int eDamageLimb;
        int eCollisionLayer;
        NiPointer<NiNode> spClosestBone;
        int eResultOverride;
        float fDecalSize;
        unsigned int iCollisionShapeKey;
        short sTargetWorldObjectCount;
        short sTargetWorldObjectIndex;
        bool bProcessed;
        bool bSpellCast;
        bool bEffectSpawned;
        bool bBackface;
        void FinishLoadGame(BGSLoadFormBuffer* __formal);
    };
};

// src: PC_PDB_2019 0x140fc8800
void Projectile::ImpactData::FinishLoadGame(BGSLoadFormBuffer* __formal)
{
    if (sTargetWorldObjectCount != 0 && sTargetWorldObjectIndex != -1)
    {
        NiPointer<TESObjectREFR> spcollidee;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hCollidee, spcollidee);
        if (spcollidee)
        {
            short scurrentWorldObjectCount = 0;
            NiPointer<bhkNPCollisionObject> spcolObjFound;
            TraverseLambda kFn = { this, &scurrentWorldObjectCount, &spcolObjFound };
            BSVisit_TraverseScenegraphNPCollision_lambda_198dabe5(spcollidee->GetCurrent3D(), kFn);
            if (sTargetWorldObjectCount != scurrentWorldObjectCount)
            {
            {
                uint32_t uiFormID = spcollidee->formID;
                SaveGameWarning(str_World_object_count_has_changed_on_object, spcollidee->GetFormEditorID(), uiFormID, sTargetWorldObjectCount, scurrentWorldObjectCount);
            }
            }
            else
            {
                spColObj = spcolObjFound;
            }
        }
    }
}
}   // namespace ns_Projectile_ImpactData_FinishLoadGame

// @f4 0x140fc8980  game/ai/combat/Projectile.cpp:5080
namespace ns_Projectile_ImpactData_FindClosestBone {
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    enum
    {
        INDEX_MASK = (1u << INDEX_BITS) - 1,
        AGE_MASK = ((1u << AGE_BITS) - 1) << INDEX_BITS,
        IN_USE_BIT = 1u << (INDEX_BITS + AGE_BITS)
    };

    uint32_t uiHandle;   // name is a guess
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};




class TESFile;




class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    virtual NiAVObject* Get3D() const;
};

class Actor : public TESObjectREFR
{
public:
    NiNode* GetClosestBone(NiPoint3& location, const NiPoint3& direction);
};

// One slot of the global reference handle table (names are guesses).
struct HandleEntry
{
    unsigned int iBits;          // +00 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;  // +08
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];  // the handle table of HandleManager

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Inline in the engine header; the game keeps one out-of-line copy of it (0x14000ab60).
    static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& arspObject)
    {
        typedef BSUntypedPointerHandle<21, 5> Handle;
        unsigned int iHandle = ahHandle.uiHandle;
        if (iHandle)
        {
            unsigned int uiIndex = iHandle & Handle::INDEX_MASK;
            unsigned int uiAge = iHandle & Handle::AGE_MASK;
            HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            arspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.iBits & Handle::IN_USE_BIT) || (rEntry.iBits & Handle::AGE_MASK) != uiAge
                || (static_cast<uint32_t>(arspObject->m_uiRefCount) >> 11) != uiIndex)
            {
                ahHandle.uiHandle = 0;
                arspObject = 0;
            }
        }
        else
        {
            arspObject = 0;
        }
        return arspObject != 0;
    }
};


namespace BGSBodyPartDefs { enum LIMB_ENUM : int; }
enum COL_LAYER : int;

class Projectile
{
public:
    class ImpactData
    {
    public:
        NiPoint3 kLocation;
        NiPoint3 kNormal;
        bhkCollisionQueryResultHandle hImpactDecalQuery;
        BSPointerHandle<TESObjectREFR> hCollidee;
        NiPointer<bhkNPCollisionObject> spColObj;
        BGSMaterialType* pMaterialType;
        BGSBodyPartDefs::LIMB_ENUM eDamageLimb;
        COL_LAYER eCollisionLayer;
        NiPointer<NiNode> spClosestBone;

        void FindClosestBone();
    };
};

// src: PC_PDB_2019 0x140fc8980
void Projectile::ImpactData::FindClosestBone()
{
    NiPointer<TESObjectREFR> spcollidee;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hCollidee, spcollidee);
    if (spcollidee)
    {
        Actor* actor = spcollidee->cFormType == 0x41 ? static_cast<Actor*>(static_cast<TESObjectREFR*>(spcollidee)) : 0;
        if (actor && actor->TESObjectREFR::Get3D())
            spClosestBone = actor->GetClosestBone(kLocation, -kNormal);
    }
}
}   // namespace ns_Projectile_ImpactData_FindClosestBone

// @f4 0x140fc8aa0  game/ai/combat/Projectile.cpp:248
namespace ns_Projectile_FindMatchingProjectileFunctor_operator_call {
// Reference handles and smart pointers, with BSPointerHandleManagerInterface::GetSmartPointer's body visible as in the
// game's headers (its callers are compiled knowing it does not keep the pointer it fills).

template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    unsigned int uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& ahHandle) : kHandle(ahHandle.kHandle) {}

    BSPointerHandle& operator=(const BSPointerHandle& ahHandle)
    {
        kHandle = ahHandle.kHandle;
        return *this;
    }

    bool operator==(const BSPointerHandle& ahHandle) const { return kHandle.uiHandle == ahHandle.kHandle.uiHandle; }

    Handle kHandle;
};


template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            if (apObject)
                apObject->IncRefCount();
            T* pOld = m_pObject;
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    T* get() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

class HandleManager
{
public:
    // One entry per handle index: the age (bits 21-25) and in-use flag (bit 26) of the handle using it, and the object.
    struct Entry
    {
        unsigned int uiBits;
        BSHandleRefObject* pObject;
    };
};

extern HandleManager::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[]; // the handle table

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static BSPointerHandle<T> CreateHandle(T* apObject);
    static bool GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& arspPointer);
    static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& arspPointer);
};

template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& arspPointer)
{
    unsigned int uiHandle = ahHandle.kHandle.uiHandle;
    if (uiHandle)
    {
        unsigned int uiIndex = uiHandle & 0x1FFFFF;
        unsigned int uiAge = uiHandle & 0x3E00000;
        HandleManager::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
        arspPointer = static_cast<T*>(rEntry.pObject);
        if (!(rEntry.uiBits & 0x4000000) || (rEntry.uiBits & 0x3E00000) != uiAge ||
            (static_cast<unsigned int>(static_cast<BSHandleRefObject*>(arspPointer.get())->m_uiRefCount) >> 11) != uiIndex)
            arspPointer = 0;
    }
    else
    {
        arspPointer = 0;
    }
    return arspPointer.get() != 0;
}

// The same, and a handle that no longer names its object is cleared.
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& arspPointer)
{
    unsigned int uiHandle = ahHandle.kHandle.uiHandle;
    if (uiHandle)
    {
        unsigned int uiIndex = uiHandle & 0x1FFFFF;
        unsigned int uiAge = uiHandle & 0x3E00000;
        HandleManager::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
        arspPointer = static_cast<T*>(rEntry.pObject);
        if (!(rEntry.uiBits & 0x4000000) || (rEntry.uiBits & 0x3E00000) != uiAge ||
            (static_cast<unsigned int>(static_cast<BSHandleRefObject*>(arspPointer.get())->m_uiRefCount) >> 11) != uiIndex)
        {
            ahHandle.kHandle.uiHandle = 0;
            arspPointer = 0;
        }
    }
    else
    {
        arspPointer = 0;
    }
    return arspPointer.get() != 0;
}

template <class T_INTERFACE>
class BSPointerHandleSmartPointer;

template <class T, class Manager>
class BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<T, Manager> >
{
public:
    T* get() const { return m_pObject; }

    T* m_pObject;
};

class TESBoundObject;

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    // data.objectReference (offset 0xe0) is not in the shared headers yet.
    TESBoundObject* QBaseObject() const { return *reinterpret_cast<TESBoundObject* const*>(reinterpret_cast<const char*>(this) + 0xe0); }
};

// The reference a handle names, or none.
inline NiPointer<TESObjectREFR> GetReference(const BSPointerHandle<TESObjectREFR>& ahHandle)
{
    NiPointer<TESObjectREFR> spReference;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(ahHandle, spReference);
    return spReference;
}

class TESAmmo;
class MagicItem;
class ProjectileLaunchData
{
public:
    void* unk00;
    void* unk08;
    void* unk10;
    TESBoundObject* pProjectileBase;
    TESObjectREFR* pShooter;
    CombatController* pShooterCombatController;
    TESForm* FromWeapon_pObject;
    TBO_InstanceData* FromWeapon_spInstanceData_pPtr;
    TESAmmo* pFromAmmo;
    void* unk48;
    void* unk50;
    TESObjectREFR* pHomingTarget;
    TESObjectCELL* pParentCell;
    MagicItem* pSpell;
    int eCastingSource;
};

class Projectile : public TESObjectREFR
{
public:
    class FindMatchingProjectileFunctor
    {
    public:
        bool operator()(const BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile, HandleManager> >& aspProjectile,
                        const ProjectileLaunchData& arLaunchData) const;
    };

    // The shooter's handle (offset 0x1a8) and the casting source (offset 0x1d0) are not in the shared headers yet.
    BSPointerHandle<TESObjectREFR> QShooter() const { return *reinterpret_cast<const BSPointerHandle<TESObjectREFR>*>(reinterpret_cast<const char*>(this) + 0x1a8); }
    int QCastingSource() const { return *reinterpret_cast<const int*>(reinterpret_cast<const char*>(this) + 0x1d0); }
};

// src: PC_PDB_2019 0x140fc8aa0
bool Projectile::FindMatchingProjectileFunctor::operator()(
    const BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile, HandleManager> >& aspProjectile,
    const ProjectileLaunchData& arLaunchData) const
{
    bool bMatch = false;
    if (aspProjectile.get())
    {
        NiPointer<TESObjectREFR> spshooter = GetReference(aspProjectile.get()->QShooter());
        bMatch = aspProjectile.get()->QBaseObject() == arLaunchData.pProjectileBase && spshooter == arLaunchData.pShooter &&
                 (arLaunchData.eCastingSource == 4 || aspProjectile.get()->QCastingSource() == arLaunchData.eCastingSource);
    }
    return bMatch;
}
}   // namespace ns_Projectile_FindMatchingProjectileFunctor_operator_call

// @f4 0x140fc91f0  game/ai/combat/Projectile.cpp:354
namespace ns_Projectile_Manager_Add {
class NiLight;
class BGSExplosion;
class MagicItem;
class TESBoundObject;
class TESAmmo;
class BGSInventoryList;






template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t iHandle; // name is a guess
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle(const BSPointerHandle& rhs) : Handle(rhs) {}
};

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static BSPointerHandle<T> CreateHandle(T*);
};

template <class Interface> class BSPointerHandleSmartPointer;

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    template <class U> unsigned int Add(U);
};

class TESFile;




template <class Event>
class BSTEventSource
{
public:
    void Notify(const Event&);
    BSSpinLock mLock;                                    // +00
    BSTArray<BSTEventSink<Event>*> pSinksA;              // +08
    BSTArray<BSTEventSink<Event>*> pPendingRegistersA;   // +20
    BSTArray<BSTEventSink<Event>*> pPendingUnregistersA; // +38
    unsigned char cNotifying;                            // +50
};




class BSActiveGraphIfInactiveEvent;
namespace BGSInventoryListEvent { class Event; }
namespace ActorValueEvents { class ActorValueChangedEvent; }


class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase,
                      public ActorValueOwner,
                      public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
public:
    TESObjectCELL* pParentCell;                  // +B8
    OBJ_REFR data;                               // +C0
    LOADED_REF_DATA* pLoadedData;                // +F0
    BGSInventoryList* pInventoryList;            // +F8
    ExtraDataList* spExtraList;                  // +100 (a BSTSmartPointer in the source)
    unsigned short usRefScale;                   // +108
    unsigned char eModelState;                   // +10A
    bool bPredestroyed;                          // +10B
};

namespace BGSBodyPartDefs
{
    enum LIMB_ENUM
    {
        LIMB_NONE = -1  // guess
    };
}

namespace MagicSystem
{
    enum CastingSource
    {
        CASTING_SOURCE_LEFT_HAND = 0  // guess
    };
}




class Projectile : public TESObjectREFR
{
public:
    class Manager;
    struct ImpactData;
    class WobbleControl;
    BSTArray<ImpactData> ImpactsA;                     // +110
    NiTransform kFollowOffset;                         // +130
    NiPointer<bhkNPCollisionObject> spCollisionObject; // +170
    NiPointer<TESObjectREFR> spDroppedRefr;            // +178
    NiPoint3 MovementDirection;                        // +180
    NiPoint3 Velocity;                                 // +18C
    NiPointer<NiLight> spLight;                        // +198
    NiPointer<ActorCause> spActorCause;                // +1A0
    BSPointerHandle<TESObjectREFR> hShooter;           // +1A8
    BSPointerHandle<TESObjectREFR> hDesiredTarget;     // +1AC
    BSSoundHandle hSndHandle;                          // +1B0
    BSSoundHandle hSndCountdown;                       // +1B8
    BGSExplosion* pExplosion;                          // +1C0
    MagicItem* pSpell;                                 // +1C8
    MagicSystem::CastingSource eCastingSource;         // +1D0
    EffectSetting* pAVEffect;                          // +1D8
    NiPointer<QueuedFile> spProjectileDBFiles;         // +1E0
    void* hMuzzleFlashDBHandle;                        // +1E8 (a model database handle in the source)
    NiPointer<NiNode> spMuzzleFlashArt;                // +1F0
    BSMagicShaderParticles* pParticles;                // +1F8
    BGSBodyPartDefs::LIMB_ENUM eTargetLimb;            // +200
    NiPointer<NiAVObject> spTargetLimbObj;             // +208
    NiAVObject* pClonePoolKey;                         // +210
    float fPower;                                      // +218
    float fSpeedMult;                                  // +21C
    float fRange;                                      // +220
    float fAge;                                        // +224
    float fDamage;                                     // +228
    float fAlpha;                                      // +22C
    float fExplosionTimer;                             // +230
    float fBlinkTimer;                                 // +234
    BGSObjectInstanceT<TESObjectWEAP> WeaponSource;    // +238
    TESAmmo* pAmmoSource;                              // +248
    BGSEquipIndex EquipIndex;                          // +250
    float fDistanceMoved;                              // +254
    float fMovementDelta;                              // +258
    float fScale;                                      // +25C
    unsigned __int64 uiFlags;                          // +260
};

class ProjectileBeginUpdateEvent
{
public:
    Projectile* pProjectile; // name is a guess
};

template <class Traits> struct BSTSingletonSDMBase : Traits, Traits::Allocator {};
typedef BSPointerHandleManagerInterface<Projectile, HandleManager> ProjectileHandleInterface;
typedef BSPointerHandleSmartPointer<ProjectileHandleInterface> ProjectileSmartPointer;

class Projectile::Manager : public BSTSingletonSDM<Projectile::Manager, BSTSingletonSDMOpStaticBuffer>
{
public:
    void Add(Projectile* apProjectile);

    BSTArray<ProjectileSmartPointer> UnlimitedA;
    BSTArray<ProjectileSmartPointer> LimitedA;
    BSTArray<ProjectileSmartPointer> PendingA;
    BSSpinLock ProjectileLock;
    BSTArray<WobbleControl> WobbleA;
    BSTEventSource<ProjectileBeginUpdateEvent> ProjectileCreatedSource;
};

extern uint32_t BSUntypedPointerHandle_21_5_hNull;

// The thread's memory-context guard (the name is a guess): files the allocations made in its scope under one context.
class MemoryContextScope
{
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }

    uint32_t uiPrevious;
};

// src: PC_PDB_2019 0x140fc91f0
void Projectile::Manager::Add(Projectile* apProjectile)
{
    MemoryContextScope kContext(0x6A);
    if (!apProjectile || !(apProjectile->m_uiRefCount & 0x3FF))
        return;

    BSPointerHandle<Projectile> created = ProjectileHandleInterface::CreateHandle(apProjectile);
    BSPointerHandle<Projectile> handle(created);
    if (handle.iHandle == BSUntypedPointerHandle_21_5_hNull)
        return;

    BSAutoLock<BSSpinLock> lock(ProjectileLock);
    if (static_cast<bool>((apProjectile->uiFlags >> 8) & 1))
    {
        UnlimitedA.Add(handle);
        ProjectileBeginUpdateEvent event = { apProjectile };
        ProjectileCreatedSource.Notify(event);
    }
    else
    {
        PendingA.Add(handle);
    }
}
}   // namespace ns_Projectile_Manager_Add

// @f4 0x140fc9330  game/ai/combat/Projectile.cpp:423
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_Projectile_Manager_Update_RunAnimationsParams {
#define BSTARRAY_SPECIAL_MEMBERS

extern __declspec(thread) uint32_t etMemContextS;   // the thread's memory context

// Files the allocations of a scope under one memory context.
struct MemoryContextScope
{
    explicit MemoryContextScope(uint32_t auiContext) : uiPreviousContext(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPreviousContext; }

    uint32_t uiPreviousContext;
};

namespace BSContainer
{
// src: PC_PDB_2019 (BSContainer::ForEachResult)
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}

template <class T>
class BSTArrayIterator : public BSTIteratorBase
{
public:
    explicit BSTArrayIterator(T* apEntry) : pEntry(apEntry) {}
    // The iterator to an index (null in an empty array).
    template <class Array>
    BSTArrayIterator(Array& arArray, uint32_t auiIndex)
    {
        if (!arArray.size)
            pEntry = 0;
        else
            pEntry = static_cast<T*>(arArray.data) + auiIndex;
    }
    T& operator*() const { return *pEntry; }
    T* operator->() const { return pEntry; }
    BSTArrayIterator& operator++()
    {
        ++pEntry;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& arOther) const { return pEntry != arOther.pEntry; }

    T* pEntry;
};

// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;

    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(this->data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(this->data) + size); }

    T& operator[](uint32_t auiIndex) { return static_cast<T*>(this->data)[auiIndex]; }

    uint32_t Add(const T& arItem)
    {
        const uint32_t uiIndex = AddUninitialized(BSTArrayAllocatorFunctor<Allocator>(this), this->capacity, sizeof(T));
        if (uiIndex != static_cast<uint32_t>(-1))
            ::new (static_cast<T*>(this->data) + uiIndex) T(arItem);
        return uiIndex;
    }

    void Remove(uint32_t auiIndex, uint32_t auiCount);

    // Removes items by moving the last ones into their place.
    void RemoveFast(uint32_t auiIndex, uint32_t auiCount)
    {
        const uint32_t uiAfter = size - auiIndex - auiCount;
        const uint32_t uiMove = uiAfter < auiCount ? uiAfter : auiCount;
        MoveItems(this->data, auiIndex, size - uiMove, uiMove, sizeof(T));
        size -= auiCount;
    }

    // Removes the item at the iterator by moving the last item into its place.
    iterator RemoveFast(iterator aIter)
    {
        const uint32_t uiIndex = static_cast<uint32_t>(aIter.pEntry - static_cast<T*>(this->data));
        RemoveFast(uiIndex, 1);
        return iterator(*this, uiIndex);
    }

    // Removes every item the functor marks, until it says stop (the verified body of 0x140fc9740's unit).
    template <class F>
    void ConditionalRemove(const F& aFunctor, bool abRemoveFast)
    {
        iterator it = begin();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        while (it != end() && eResult == BSContainer::kContinue)
        {
            bool bshouldDelete = false;
            eResult = aFunctor(*it, bshouldDelete);
            if (bshouldDelete)
            {
                if (abRemoveFast)
                    it = RemoveFast(it);
                else
                    it = RemoveAt(it);
            }
            else
            {
                ++it;
            }
        }
    }

    // Removes the item at the iterator, keeping the order; gives the iterator to the item now at its place.
    iterator RemoveAt(iterator aIter)
    {
        const uint32_t uiIndex = static_cast<uint32_t>(aIter.pEntry - static_cast<T*>(this->data));
        Remove(uiIndex, 1);
        return iterator(*this, uiIndex);
    }
};

class TESObjectCELL;

// src: PC_PDB_2019 (TESObjectREFR: TESForm, BSHandleRefObject at 0x20; the virtual functions after TESForm's are
// numbered up to the one this function calls)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    virtual void Virtual074();   // slot 74
    virtual void Virtual075();   // slot 75
    virtual void Virtual076();   // slot 76
    virtual void Virtual077();   // slot 77
    virtual void Virtual078();   // slot 78
    virtual void Virtual079();   // slot 79
    virtual void Virtual080();   // slot 80
    virtual void Virtual081();   // slot 81
    virtual void Virtual082();   // slot 82
    virtual void Virtual083();   // slot 83
    virtual void Virtual084();   // slot 84
    virtual void Virtual085();   // slot 85
    virtual void Virtual086();   // slot 86
    virtual void Virtual087();   // slot 87
    virtual void Virtual088();   // slot 88
    virtual void Virtual089();   // slot 89
    virtual void Virtual090();   // slot 90
    virtual void Virtual091();   // slot 91
    virtual void Virtual092();   // slot 92
    virtual void Virtual093();   // slot 93
    virtual void Virtual094();   // slot 94
    virtual void Virtual095();   // slot 95
    virtual void Virtual096();   // slot 96
    virtual void Virtual097();   // slot 97
    virtual void Virtual098();   // slot 98
    virtual void Virtual099();   // slot 99
    virtual void Virtual100();   // slot 100
    virtual void Virtual101();   // slot 101
    virtual void Virtual102();   // slot 102
    virtual void Virtual103();   // slot 103
    virtual void Virtual104();   // slot 104
    virtual void Virtual105();   // slot 105
    virtual void Virtual106();   // slot 106
    virtual void Virtual107();   // slot 107
    virtual void Virtual108();   // slot 108
    virtual void Virtual109();   // slot 109
    virtual void Virtual110();   // slot 110
    virtual void Virtual111();   // slot 111
    virtual void Virtual112();   // slot 112
    virtual void Virtual113();   // slot 113
    virtual void Virtual114();   // slot 114
    virtual void Virtual115();   // slot 115
    virtual void Virtual116();   // slot 116
    virtual void Virtual117();   // slot 117
    virtual void Virtual118();   // slot 118
    virtual void Virtual119();   // slot 119
    virtual void Virtual120();   // slot 120
    virtual void Virtual121();   // slot 121
    virtual void Virtual122();   // slot 122
    virtual void Virtual123();   // slot 123
    virtual void Virtual124();   // slot 124
    virtual void Virtual125();   // slot 125
    virtual void Virtual126();   // slot 126
    virtual void Virtual127();   // slot 127
    virtual void Virtual128();   // slot 128
    virtual void Virtual129();   // slot 129
    virtual void Virtual130();   // slot 130
    virtual void Virtual131();   // slot 131
    virtual void Virtual132();   // slot 132
    virtual void Virtual133();   // slot 133
    virtual void Virtual134();   // slot 134
    virtual void Virtual135();   // slot 135
    virtual void Virtual136();   // slot 136
    virtual void Virtual137();   // slot 137
    virtual void Virtual138();   // slot 138
    virtual void Virtual139();   // slot 139
    virtual void Virtual140();   // slot 140
    virtual void Virtual141();   // slot 141
    virtual void Virtual142();   // slot 142
    virtual void Virtual143();   // slot 143
    virtual void Virtual144();   // slot 144
    virtual void Virtual145();   // slot 145
    virtual void Virtual146();   // slot 146
    virtual void Virtual147();   // slot 147
    virtual void Virtual148();   // slot 148
    virtual void Virtual149();   // slot 149
    virtual void Virtual150();   // slot 150
    virtual void Virtual151();   // slot 151
    virtual void Virtual152();   // slot 152
    virtual void Virtual153();   // slot 153
    virtual void Virtual154();   // slot 154
    virtual void Virtual155();   // slot 155
    virtual void Virtual156();   // slot 156
    virtual void Virtual157();   // slot 157
    virtual void Virtual158();   // slot 158
    virtual void Virtual159();   // slot 159
    virtual void Virtual160();   // slot 160
    virtual void Virtual161();   // slot 161
    virtual void Virtual162();   // slot 162
    virtual void Virtual163();   // slot 163
    virtual void Virtual164();   // slot 164
    virtual void Virtual165();   // slot 165
    virtual void Virtual166();   // slot 166
    virtual void Virtual167();   // slot 167
    virtual void Virtual168();   // slot 168
    virtual void Virtual169();   // slot 169
    virtual void Virtual170();   // slot 170
    virtual void Virtual171();   // slot 171
    virtual void Virtual172();   // slot 172
    virtual void Virtual173();   // slot 173
    virtual void Virtual174();   // slot 174
    virtual void Virtual175();   // slot 175
    virtual void Virtual176();   // slot 176
    virtual void Virtual177();   // slot 177
    virtual void Virtual178();   // slot 178
    virtual void Virtual179();   // slot 179
    virtual void Virtual180();   // slot 180
    virtual void Virtual181();   // slot 181
    virtual void Virtual182();   // slot 182
    virtual void Virtual183();   // slot 183
    virtual void Virtual184();   // slot 184
    virtual void Virtual185();   // slot 185
    virtual void Virtual186();   // slot 186
    virtual void Virtual187();   // slot 187
    virtual void Virtual188();   // slot 188
    virtual void Virtual189();   // slot 189
    virtual void Virtual190();   // slot 190
    virtual void Virtual191();   // slot 191
    virtual void Virtual192();   // slot 192
    virtual void Virtual193();   // slot 193
    virtual void Virtual194();   // slot 194
    virtual void Virtual195();   // slot 195
    virtual void Virtual196();   // slot 196
    virtual void Virtual197();   // slot 197
    virtual void Virtual198();   // slot 198
    virtual void Virtual199();   // slot 199
    virtual void Virtual200();   // slot 200
    virtual void Virtual201();   // slot 201
    virtual void Virtual202();   // slot 202
    virtual void Virtual203();   // slot 203
    virtual void Virtual204();   // slot 204
    virtual void Virtual205();   // slot 205
    virtual void Virtual206();   // slot 206
    virtual void Virtual207();   // slot 207
    virtual void Virtual208();   // slot 208
    virtual void Virtual209();   // slot 209
    virtual void Virtual210();   // slot 210
    virtual void Virtual211();   // slot 211
    virtual void Virtual212();   // slot 212
    virtual void Virtual213();   // slot 213
    virtual void Virtual214();   // slot 214
    virtual void Virtual215();   // slot 215
    virtual void Virtual216();   // slot 216
    virtual void Virtual217();   // slot 217
    virtual void Virtual218();   // slot 218
    virtual void Virtual219();   // slot 219
    virtual void Virtual220();   // slot 220
    virtual bool IsLimitedProjectile() const;   // slot 221 (+0x6e8)  src: reasoned name (the manager keeps such projectiles in its limited list)

    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetHandle();
    bool GetRefPersists() const;   // src: PC_PDB_2019 (TESObjectREFR::GetPersistFlagValue; no map name)

    char cPad030[0xb8 - 0x30];
    TESObjectCELL* pParentCell;     // 0xb8
    char cPad0c0[0x110 - 0xc0];
};

// src: PC_PDB_2019 (TESObjectCELL)
class TESObjectCELL
{
public:
    void RemoveReference(TESObjectREFR* apRef);
};

// src: PC_PDB_2019 (TESDataHandler)
class TESDataHandler
{
public:
    bool IsFormIDCreated(unsigned int auiFormID);
};

// src: PC_PDB_2019 (TaskQueueInterface)
class TaskQueueInterface
{
public:
    void QueueSet3DNull(TESObjectREFR* apRef);
};

namespace DeferredDeleter
{
void Add(const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& arHandle);
}

extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;        // TESDataHandler's singleton
extern TaskQueueInterface* TaskQueueInterface_pInstance;    // TaskQueueInterface's singleton
extern const unsigned int iProjectileMaxRefCount_uValue_str;     // the most limited projectiles kept (a setting's value; no map name)


// src: PC_PDB_2019 (Projectile; the impacts array and the flags)
class Projectile : public TESObjectREFR
{
public:
    class Manager;

    // src: PC_PDB_2019 (Projectile::WobbleControl, 0x40 bytes)
    class WobbleControl
    {
    public:
        bool Update();

        char cData[0x40];
    };

    void Kill();

    BSTArray<unsigned char, BSTArrayHeapAllocator> ImpactsA;   // 0x110
    char cPad128[0x260 - 0x128];
    unsigned __int64 uiFlags;                                  // 0x260
};


// src: PC_PDB_2019 (BSPointerHandleSmartPointer: the object, kept alive while the handle is valid)
template <class Interface>
class BSPointerHandleSmartPointer;
template <>
class BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile, HandleManager> >
{
public:
    // Q14: the initializer's store is repeated after the count, as in the game's copies (verified form of 0x14075fae0)
    BSPointerHandleSmartPointer(const BSPointerHandleSmartPointer& arOther) : pObject(arOther.pObject)
    {
        Projectile* p = arOther.pObject;
        if (p)
            p->IncRefCount();
        pObject = p;
    }
    ~BSPointerHandleSmartPointer()
    {
        if (pObject)
            pObject->DecRefCount();
    }
    Projectile* get() const { return pObject; }
    Projectile* operator->() const { return pObject; }
    operator Projectile*() const { return pObject; }

    Projectile* pObject;
};
typedef BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile, HandleManager> > ProjectilePtr;

// Kept out of line for this element type in the game (its own entry in the map).
template <>
void BSTArray<ProjectilePtr, BSTArrayHeapAllocator>::RemoveFast(uint32_t auiIndex, uint32_t auiCount);

namespace
{
void DoUpdate(Projectile* apProjectile, RunAnimationsParams& arParams);
}



// src: PC_PDB_2019 (Projectile::Manager)
class Projectile::Manager : public BSTSingletonSDM<Projectile::Manager, BSTSingletonSDMOpStaticBuffer>
{
public:
    void Update(RunAnimationsParams& arParams);

    BSTArray<ProjectilePtr, BSTArrayHeapAllocator> UnlimitedA;  // 0x08
    BSTArray<ProjectilePtr, BSTArrayHeapAllocator> LimitedA;    // 0x20
    BSTArray<ProjectilePtr, BSTArrayHeapAllocator> PendingA;    // 0x38
    BSSpinLock ProjectileLock;                                  // 0x50
    BSTArray<WobbleControl, BSTArrayHeapAllocator> WobbleA;     // 0x58
};

// src: PC_PDB_2019 (<lambda_18394d3d1f885d14bf03714a86260bdf>: the pending-list functor; captures this)
class lambda_18394d3d1f885d14bf03714a86260bdf
{
public:
    Projectile::Manager* pThis;
};

// src: PC_PDB_2019 (<lambda_d5e3f59cd69cc32662d089f97067228f>: the limited-list functor; captures this and the parameters)
struct lambda_d5e3f59cd69cc32662d089f97067228f
{
    Projectile::Manager* pThis;
    RunAnimationsParams& rParams;
};

// src: reasoned name (the test the pending-list functor makes too): gone from its cell, or finished
inline bool IsFinished(const Projectile* apProjectile)
{
    return !apProjectile->pParentCell
           || (static_cast<bool>((apProjectile->uiFlags >> 25) & 1)
               && (apProjectile->ImpactsA.size == 0 || static_cast<bool>((apProjectile->uiFlags >> 22) & 1)));
}

// The two list functors' instances are kept out of line in the game (their own entries in the map).
template <>
template <>
void BSTArray<ProjectilePtr, BSTArrayHeapAllocator>::ConditionalRemove<lambda_18394d3d1f885d14bf03714a86260bdf>(
    const lambda_18394d3d1f885d14bf03714a86260bdf& aFunctor, bool abRemoveFast);
template <>
template <>
void BSTArray<ProjectilePtr, BSTArrayHeapAllocator>::ConditionalRemove<const lambda_d5e3f59cd69cc32662d089f97067228f>(
    const lambda_d5e3f59cd69cc32662d089f97067228f& aFunctor, bool abRemoveFast);

// src: PC_PDB_2019 0x140fc9330
void Projectile::Manager::Update(RunAnimationsParams& arParams)
{
    MemoryContextScope kContext(0x6a);
    BSAutoLock<BSSpinLock> kLock(ProjectileLock);
    const lambda_18394d3d1f885d14bf03714a86260bdf kPendingFunctor = { this };
    PendingA.ConditionalRemove(kPendingFunctor, true);
    const lambda_d5e3f59cd69cc32662d089f97067228f kLimitedFunctor = { this, arParams };
    LimitedA.ConditionalRemove<const lambda_d5e3f59cd69cc32662d089f97067228f>(kLimitedFunctor, false);
    // Q14: the unlimited list's ConditionalRemove (the body above) with its lambda written out in place, the lambda's
    // kContinue result kept in eResult: VS2012 will not inline the lambda's call operator here (the game does; with
    // __forceinline on the call operator and on ConditionalRemove the bytes are the same)
    BSTArray<ProjectilePtr, BSTArrayHeapAllocator>::iterator it = UnlimitedA.begin();
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    while (it != UnlimitedA.end() && eResult == BSContainer::kContinue)
    {
        bool bshouldDelete = false;
        Projectile* pProjectile = it->get();
        if (!pProjectile)
        {
            bshouldDelete = true;
        }
        else if (IsFinished(pProjectile))
        {
            if (BSTSingletonSDMBase_pinstanceS_TESDataHandler->IsFormIDCreated(pProjectile->iFormID) && !pProjectile->GetRefPersists())
            {
                if (pProjectile->pParentCell)
                    pProjectile->pParentCell->RemoveReference(pProjectile);
                TaskQueueInterface_pInstance->QueueSet3DNull(pProjectile);
                DeferredDeleter::Add(pProjectile->GetHandle());
            }
            bshouldDelete = true;
        }
        else if (pProjectile->IsLimitedProjectile())
        {
            LimitedA.Add(*it);
            if (LimitedA.size > iProjectileMaxRefCount_uValue_str)
            {
                ProjectilePtr spOldest(LimitedA[0]);
                if (spOldest.get())
                {
                    spOldest->Kill();
                    LimitedA.Remove(0, 1);
                }
            }
            bshouldDelete = true;
        }
        else
        {
            DoUpdate(*it, arParams);
        }
        eResult = BSContainer::kContinue;
        if (bshouldDelete)
            it = UnlimitedA.RemoveFast(it);
        else
            ++it;
    }
    WobbleA.ConditionalRemove(
        [](Projectile::WobbleControl& arWobble, bool& abShouldDelete) -> BSContainer::ForEachResult
        {
            abShouldDelete = !arWobble.Update();
            return BSContainer::kContinue;
        },
        true);
}
}   // namespace ns_Projectile_Manager_Update_RunAnimationsParams
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x140fc9740  game/ai/combat/Projectile.cpp:545
namespace ns_Projectile_Manager_ForceCleanup {
namespace BSContainer
{
// src: PC_PDB_2019 (BSContainer::ForEachResult)
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}

template <class T>
class BSTArrayIterator : public BSTIteratorBase
{
public:
    explicit BSTArrayIterator(T* apEntry) : pEntry(apEntry) {}
    // The iterator to an index (null in an empty array).
    template <class Array>
    BSTArrayIterator(Array& arArray, uint32_t auiIndex)
    {
        if (!arArray.size)
            pEntry = 0;
        else
            pEntry = static_cast<T*>(arArray.data) + auiIndex;
    }
    T& operator*() const { return *pEntry; }
    BSTArrayIterator& operator++()
    {
        ++pEntry;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& arOther) const { return pEntry != arOther.pEntry; }

    T* pEntry;
};

struct lambda_b505f105c4c5b4c01c8fd5c41f7cca49;

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;

    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(this->data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(this->data) + size); }

    void Remove(uint32_t auiIndex, uint32_t auiCount);       // out of line for this element type
    void RemoveFast(uint32_t auiIndex, uint32_t auiCount);   // out of line for this element type

    // Removes the item at the iterator, keeping the order; gives the iterator to the item now at its place.
    iterator RemoveAt(iterator aIter)
    {
        const uint32_t uiIndex = static_cast<uint32_t>(aIter.pEntry - static_cast<T*>(this->data));
        Remove(uiIndex, 1);
        return iterator(*this, uiIndex);
    }

    // Removes the item at the iterator by moving the last item into its place.
    iterator RemoveFast(iterator aIter)
    {
        const uint32_t uiIndex = static_cast<uint32_t>(aIter.pEntry - static_cast<T*>(this->data));
        RemoveFast(uiIndex, 1);
        return iterator(*this, uiIndex);
    }

    // Removes every item the functor marks, until it says stop.
    template <class F>
    void ConditionalRemove(F& aFunctor, bool abRemoveFast)
    {
        iterator it = begin();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        while (it != end() && eResult == BSContainer::kContinue)
        {
            bool bshouldDelete = false;
            eResult = aFunctor(*it, bshouldDelete);
            if (bshouldDelete)
            {
                if (abRemoveFast)
                    it = RemoveFast(it);
                else
                    it = RemoveAt(it);
            }
            else
            {
                ++it;
            }
        }
    }

    // ConditionalRemove<lambda_b505f105c4c5b4c01c8fd5c41f7cca49>, kept out of line (no spellable name in the map)
    void BSTArray_ConditionalRemove_BSPointerHandleSmartPointer(const lambda_b505f105c4c5b4c01c8fd5c41f7cca49& aFunctor, bool abRemoveFast);
};

class TESObjectCELL;


// src: PC_PDB_2019 (Projectile; the impacts array and the flags)
class Projectile : public TESObjectREFR
{
public:
    class Manager;

    BSTArray<unsigned char, BSTArrayHeapAllocator> ImpactsA;   // 0x110
    char cPad128[0x260 - 0x128];
    unsigned __int64 uiFlags;                                  // 0x260
};


// src: PC_PDB_2019 (BSPointerHandleSmartPointer: the object, kept alive while the handle is valid)
template <class Interface>
class BSPointerHandleSmartPointer;
template <>
class BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile, HandleManager> >
{
public:
    Projectile* get() const { return pObject; }

    Projectile* pObject;
};
typedef BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile, HandleManager> > ProjectilePtr;



// src: PC_PDB_2019 (Projectile::Manager)
class Projectile::Manager : public BSTSingletonSDM<Projectile::Manager, BSTSingletonSDMOpStaticBuffer>
{
public:
    void ForceCleanup();

    BSTArray<ProjectilePtr, BSTArrayHeapAllocator> UnlimitedA;  // 0x08
    BSTArray<ProjectilePtr, BSTArrayHeapAllocator> LimitedA;    // 0x20
    BSTArray<ProjectilePtr, BSTArrayHeapAllocator> PendingA;    // 0x38
    BSSpinLock ProjectileLock;                                  // 0x50
};

// The closure of the delete-and-remove lambda: captures this.  src: PC_PDB_2019 (<lambda_b505f105c4c5b4c01c8fd5c41f7cca49>)
struct lambda_b505f105c4c5b4c01c8fd5c41f7cca49
{
    Projectile::Manager* pThis;
};

// The closure of the pending-list lambda (no captures): marks projectiles that are gone or finished.
struct ShouldRemovePending
{
    BSContainer::ForEachResult operator()(ProjectilePtr& aspProjectile, bool& abShouldDelete) const
    {
        Projectile* pProjectile = aspProjectile.get();
        abShouldDelete = !pProjectile || !pProjectile->pParentCell
                         || (static_cast<bool>((pProjectile->uiFlags >> 25) & 1)
                             && (pProjectile->ImpactsA.size == 0 || static_cast<bool>((pProjectile->uiFlags >> 22) & 1)));
        return BSContainer::kContinue;
    }
};

// src: PC_PDB_2019 0x140fc9740
void Projectile::Manager::ForceCleanup()
{
    BSAutoLock<BSSpinLock> kLock(ProjectileLock);
    ShouldRemovePending shouldRemove;
    PendingA.ConditionalRemove(shouldRemove, true);
    lambda_b505f105c4c5b4c01c8fd5c41f7cca49 deleteProjectileAndRemove = { this };
    LimitedA.BSTArray_ConditionalRemove_BSPointerHandleSmartPointer(deleteProjectileAndRemove, false);
    UnlimitedA.BSTArray_ConditionalRemove_BSPointerHandleSmartPointer(deleteProjectileAndRemove, true);
}
}   // namespace ns_Projectile_Manager_ForceCleanup

// @f4 0x140fcab40  game/ai/combat/Projectile.cpp:1230
namespace ns_Projectile_SpawnProjectileInInventory {
class BGSExplosion;
class TESObjectCELL;
class Actor;
class ActorCause;
class TESTopicInfo;
class TESPackage;
class BGSScene;
class DialogueResponse;

extern __declspec(thread) unsigned etMemContextS;
struct MemoryContext {
  unsigned previous;
  explicit MemoryContext(unsigned context) : previous(etMemContextS) {
    etMemContextS = context;
  }
  ~MemoryContext() { etMemContextS = previous; }
};
template <class T> inline T *AllocateObject(size_t alignment) {
  return static_cast<T *>(MemoryManager::Instance().Allocate(
      sizeof(T), static_cast<unsigned>(alignment), alignment != 0));
}
class TBO_InstanceData {
public:
  virtual ~TBO_InstanceData();
  long uiRefCount;
};
class BGSObjectInstance {
public:
  TESForm *pObject;
  TBO_InstanceData *pInstanceData;
  BGSObjectInstance &operator=(const BGSObjectInstance &) throw();
  ~BGSObjectInstance() {
    TBO_InstanceData *instance = pInstanceData;
    if (instance && !_InterlockedDecrement(&instance->uiRefCount))
      delete instance;
  }
};
template <class T> class BGSObjectInstanceT : public BGSObjectInstance {};
struct BGSProjectileData {
  unsigned iFlags;
  char projectileProperties[0x24];
  BGSExplosion *pExplosionType;
};
class BGSProjectile : public TESForm {
public:
  char modelAndComponents[0xc0 - 0x20];
  BGSProjectileData Data;
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  virtual void Predestroy();
  virtual void PreModelLoaderQueueing();
  virtual BGSLocation *GetEditorLocation() const;
  virtual bool GetEditorLocation(NiPoint3 &a_originalLocation,
                                 NiPoint3 &a_originalAngle,
                                 TESForm *&a_locationFormOut,
                                 TESForm *a_locationForm);
  virtual bool IsTalking() const;
  virtual void ForceEditorLocation(BGSLocation *a_location);
  virtual void Update3DPosition(bool a_warp);
  virtual void UpdateSoundCallBack(bool a_endSceneAction);
  virtual bool SetDialoguewithPlayer(bool a_flag, bool a_forceGreet,
                                     TESTopicInfo *a_topicInfo);
  virtual void AddDynamicIdleCRC(unsigned a_crc);
  virtual void GetPreviousDynamicIdleCRCS(unsigned *a_crcs,
                                          unsigned a_requestSize) const;
  virtual bool GetFullLODRef() const;
  virtual void SetFullLODRef(bool a_val);
  virtual BGSAnimationSequencer *GetSequencer() const;
  virtual bool QCanUpdateSync() const;
  virtual bool GetAllowPromoteToPersistent() const;
  virtual bool DoesFloat() const;
  virtual TESPackage *CheckForCurrentAliasPackage();
  virtual BGSScene *GetCurrentScene() const;
  virtual void SetCurrentScene(BGSScene *a_scene);
  virtual bool UpdateInDialogue(DialogueResponse *a_response, bool);
  virtual BGSDialogueBranch *GetExclusiveBranch() const;
  virtual void SetExclusiveBranch(BGSDialogueBranch *a_exclusiveBranch);
  virtual void StopCurrentDialogue(bool a_force);
  virtual void FadeCurrentDialogue();
  virtual void PauseCurrentDialogue();
  virtual void ResumeCurrentDialogue();
  virtual void SetActorCause(ActorCause *) throw();
  char referenceState[0xb8 - 0x30];
  TESObjectCELL *parentCell;
  char rotation[0x10];
  NiPoint3 location;
  void SetLocationOnReference(const NiPoint3 &) throw();
};
class Actor : public TESObjectREFR {};
class ActorCause {
public:
  ActorCause(Actor *) throw();
  char causeData[0x18];
};
class TESObjectCELL {
public:
  void AddReference(TESObjectREFR *, bool) throw();
};
struct ObjectRefHandle {
  unsigned value;
  ObjectRefHandle(const ObjectRefHandle &other) : value(other.value) {}
};
extern ObjectRefHandle BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(TESObjectREFR *) throw();
extern ObjectRefHandle BSUntypedPointerHandle_21_5_hNull;
extern NiPoint3 NiPoint3_ZERO;
extern float fProjectileInventoryGrenadeTimer_uValue_str;
class ProjectileLaunchData {
public:
  ProjectileLaunchData() throw();
  NiPoint3 origin, contactNormal;
  BGSProjectile *projectileBase;
  TESObjectREFR *shooter;
  class CombatController *shooterCombatController;
  BGSObjectInstanceT<TESObjectWEAP> fromWeapon;
  class TESAmmo *fromAmmo;
  unsigned equipIndex;
  float zAngle, xAngle, yAngle;
  TESObjectREFR *homingTarget;
  TESObjectCELL *parentCell;
  class MagicItem *spell;
  int castingSource;
  class AlchemyItem *poison;
  int area;
  float power, scale, coneOfFireRadiusMult;
  int targetLimb;
  bool alwaysHit, noDamageOutsideCombat, autoAim, useOrigin,
      deferInitialization, tracer, forceConeOfFire, intentionalMiss, allow3D,
      penetrates, ignoreNearCollisions;
};

class Projectile : public TESObjectREFR {
public:
  char projectileState[0x1ac - 0xe0];
  ObjectRefHandle hDesiredTarget;
  char sound[0x10];
  BGSExplosion *pExplosion;
  char ballistics[0x230 - 0x1c8];
  float fExplosionTimer;
  char impactState[0x260 - 0x234];
  unsigned __int64 uiFlags;
  void Initialize() throw();
  static Projectile *
  SpawnProjectileInInventory(BGSProjectile *, TESObjectREFR *, TESObjectREFR *,
                             const BGSObjectInstanceT<TESObjectWEAP> &);
};
class GrenadeProjectile : public Projectile {
public:
  char grenadeState[0x280 - 0x268];
  GrenadeProjectile(const ProjectileLaunchData &) throw();
};

// src: PC_PDB_2019 0x140fcab40
Projectile *Projectile::SpawnProjectileInInventory(
    BGSProjectile *apProjectileBase, TESObjectREFR *apShooter,
    TESObjectREFR *apTarget,
    const BGSObjectInstanceT<TESObjectWEAP> &arFromWeapon) {
  MemoryContext context(0x6a);
  Projectile *projectile = 0;
  if (apProjectileBase &&
      (apProjectileBase->Data.iFlags & 0x7f0000) == 0x20000) {
    {
      ProjectileLaunchData data;
      data.projectileBase = apProjectileBase;
      data.shooter = apShooter;
      data.fromWeapon = arFromWeapon;
      data.origin.x = NiPoint3_ZERO.x;
      data.origin.y = NiPoint3_ZERO.y;
      data.origin.z = NiPoint3_ZERO.z;
      data.zAngle = data.xAngle = 0.0f;
      void *memory = AllocateObject<GrenadeProjectile>(16);
      projectile = memory ? ::new (memory) GrenadeProjectile(data) : 0;
    }
    if (projectile) {
      if (apShooter) {
        Actor *actor =
            apShooter->cFormType == 0x41 ? static_cast<Actor *>(apShooter) : 0;
        if (actor) {
          void *memory = AllocateObject<ActorCause>(0);
          projectile->SetActorCause(memory ? ::new (memory) ActorCause(actor)
                                           : 0);
        }
      }
      projectile->uiFlags |= 0x8502;
      if (apTarget && !(apTarget->m_uiRefCount & 0x3ff))
        projectile->hDesiredTarget = BSUntypedPointerHandle_21_5_hNull;
      else {
        ObjectRefHandle target = BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(apTarget);
        projectile->hDesiredTarget = target;
      }
      projectile->Initialize();
      projectile->pExplosion = apProjectileBase->Data.pExplosionType;
      apTarget->parentCell->AddReference(projectile, false);
      projectile->SetLocationOnReference(apTarget->location);
      projectile->fExplosionTimer = fProjectileInventoryGrenadeTimer_uValue_str;
    }
  }
  return projectile;
}
}   // namespace ns_Projectile_SpawnProjectileInInventory

// @f4 0x140fcb6d0  game/ai/combat/Projectile.cpp:1375
namespace ns_Projectile_Initialize {
class IntrusiveSharedObject : public NiRefObject {};

class NiAVObject : public IntrusiveSharedObject {};

class BSUtilities {
public:
    static NiAVObject* GetObjectByName(NiAVObject* apScene, const BSFixedString& aName, bool abTestScenegraph, bool abDefer);
};

class IntrusiveObjectPtr {
public:
    IntrusiveObjectPtr& operator=(IntrusiveSharedObject* apObject);
    IntrusiveSharedObject* pObject;
};

class BGSBodyPart {
public:
    char data[8];
    BSFixedString targetName;
};

class BGSBodyPartDefs {
public:
    enum LIMB_ENUM { LIMB_NONE = -1 };
};

class BGSBodyPartData {
public:
    BGSBodyPart* GetBodyPart(BGSBodyPartDefs::LIMB_ENUM aType) const;
};

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();
    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&refCount)); }
    void DecRefCount() {
        unsigned newRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&refCount));
        if ((newRefCount & 0x3ff) == 0)
            DeleteThis();
    }
    unsigned refCount;
};

class TESForm {
public:
    virtual ~TESForm();
    char formData[0x12];
    unsigned char formType;
    char formData2[5];
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    virtual void RefMethod1();
    virtual void RefMethod2();
    virtual void RefMethod3();
    virtual void RefMethod4();
    virtual void RefMethod5();
    virtual void RefMethod6();
    virtual void RefMethod7();
    virtual void RefMethod8();
    virtual void RefMethod9();
    virtual void RefMethod10();
    virtual void RefMethod11();
    virtual void RefMethod12();
    virtual void RefMethod13();
    virtual void RefMethod14();
    virtual void RefMethod15();
    virtual void RefMethod16();
    virtual void RefMethod17();
    virtual void RefMethod18();
    virtual void RefMethod19();
    virtual void RefMethod20();
    virtual void RefMethod21();
    virtual void RefMethod22();
    virtual void RefMethod23();
    virtual void RefMethod24();
    virtual void RefMethod25();
    virtual void RefMethod26();
    virtual void RefMethod27();
    virtual void RefMethod28();
    virtual void RefMethod29();
    virtual void RefMethod30();
    virtual void RefMethod31();
    virtual void RefMethod32();
    virtual void RefMethod33();
    virtual void RefMethod34();
    virtual void RefMethod35();
    virtual void RefMethod36();
    virtual void RefMethod37();
    virtual void RefMethod38();
    virtual void RefMethod39();
    virtual void RefMethod40();
    virtual void RefMethod41();
    virtual void RefMethod42();
    virtual void RefMethod43();
    virtual void RefMethod44();
    virtual void RefMethod45();
    virtual void RefMethod46();
    virtual void RefMethod47();
    virtual void RefMethod48();
    virtual void RefMethod49();
    virtual void RefMethod50();
    virtual void RefMethod51();
    virtual void RefMethod52();
    virtual void RefMethod53();
    virtual void RefMethod54();
    virtual void RefMethod55();
    virtual void RefMethod56();
    virtual void RefMethod57();
    virtual void RefMethod58();
    virtual void RefMethod59();
    virtual void RefMethod60();
    virtual void RefMethod61();
    virtual void RefMethod62();
    virtual void RefMethod63();
    virtual void RefMethod64();
    virtual void RefMethod65();
    virtual void RefMethod66();
    virtual void RefMethod67();
    virtual void RefMethod68();
    virtual void RefMethod69();
    virtual void RefMethod70();
    virtual void RefMethod71();
    virtual void RefMethod72();
    virtual void RefMethod73();
    virtual void RefMethod74();
    virtual void RefMethod75();
    virtual void RefMethod76();
    virtual void RefMethod77();
    virtual void RefMethod78();
    virtual void RefMethod79();
    virtual void RefMethod80();
    virtual void RefMethod81();
    virtual void RefMethod82();
    virtual void RefMethod83();
    virtual void RefMethod84();
    virtual void RefMethod85();
    virtual void RefMethod86();
    virtual void RefMethod87();
    virtual void RefMethod88();
    virtual void RefMethod89();
    virtual void RefMethod90();
    virtual void RefMethod91();
    virtual void RefMethod92();
    virtual void RefMethod93();
    virtual void RefMethod94();
    virtual void RefMethod95();
    virtual void RefMethod96();
    virtual void RefMethod97();
    virtual void RefMethod98();
    virtual void RefMethod99();
    virtual void RefMethod100();
    virtual void RefMethod101();
    virtual void RefMethod102();
    virtual void RefMethod103();
    virtual void RefMethod104();
    virtual void RefMethod105();
    virtual void RefMethod106();
    virtual void RefMethod107();
    virtual void RefMethod108();
    virtual void RefMethod109();
    virtual void RefMethod110();
    virtual void RefMethod111();
    virtual void RefMethod112();
    virtual void RefMethod113();
    virtual void RefMethod114();
    virtual void RefMethod115();
    virtual void RefMethod116();
    virtual void RefMethod117();
    virtual void RefMethod118();
    virtual void RefMethod119();
    virtual void RefMethod120();
    virtual void RefMethod121();
    virtual void RefMethod122();
    virtual void RefMethod123();
    virtual void RefMethod124();
    virtual void RefMethod125();
    virtual void RefMethod126();
    virtual void RefMethod127();
    virtual void RefMethod128();
    virtual void RefMethod129();
    virtual void RefMethod130();
    virtual void RefMethod131();
    virtual void RefMethod132();
    virtual void RefMethod133();
    virtual void RefMethod134();
    virtual void RefMethod135();
    virtual void RefMethod136();
    virtual void RefMethod137();
    virtual void RefMethod138();
    virtual void RefMethod139();
    virtual NiAVObject* Get3D() const;
    char refData[0x110 - 0x30];
};

class Actor : public TESObjectREFR {
public:
    BGSBodyPartData* GetBodyPartData() const;
};

struct HandleEntry {
    unsigned state;
    BSHandleRefObject* object;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

struct SmartPtr;
bool ResolveHandle(const unsigned*, SmartPtr&);
struct SmartPtr {
    TESObjectREFR* p;
    __forceinline SmartPtr(unsigned ahHandle) : p(0) { ResolveHandle(&ahHandle, *this); }
    ~SmartPtr() { if (p) p->DecRefCount(); }
    void Set(TESObjectREFR* value) {
        TESObjectREFR* old = p;
        if (old != value) {
            if (value)
                value->IncRefCount();
            p = value;
            if (old)
                old->DecRefCount();
        }
    }
};

inline bool ResolveHandle(const unsigned* ahHandle, SmartPtr& out)
{
    if (*ahHandle) {
        unsigned index = *ahHandle & 0x1fffff;
        unsigned age = *ahHandle & 0x3e00000;
        HandleEntry& entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
        out.Set(static_cast<TESObjectREFR*>(entry.object));
        if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age || (out.p->refCount >> 11) != index)
            out.Set(0);
    } else
        out.Set(0);
    return out.p != 0;
}

class Projectile : public TESObjectREFR {
public:
    class Manager {
    public:
        void Add(Projectile* apProjectile);
    };
    virtual void ProjMethod141();
    virtual void ProjMethod142();
    virtual void ProjMethod143();
    virtual void ProjMethod144();
    virtual void ProjMethod145();
    virtual void ProjMethod146();
    virtual void ProjMethod147();
    virtual void ProjMethod148();
    virtual void ProjMethod149();
    virtual void ProjMethod150();
    virtual void ProjMethod151();
    virtual void ProjMethod152();
    virtual void ProjMethod153();
    virtual void ProjMethod154();
    virtual void ProjMethod155();
    virtual void ProjMethod156();
    virtual void ProjMethod157();
    virtual void ProjMethod158();
    virtual void ProjMethod159();
    virtual void ProjMethod160();
    virtual void ProjMethod161();
    virtual void ProjMethod162();
    virtual void ProjMethod163();
    virtual void ProjMethod164();
    virtual void ProjMethod165();
    virtual void ProjMethod166();
    virtual void ProjMethod167();
    virtual void ProjMethod168();
    virtual void ProjMethod169();
    virtual void ProjMethod170();
    virtual void ProjMethod171();
    virtual void ProjMethod172();
    virtual void ProjMethod173();
    virtual void ProjMethod174();
    virtual void ProjMethod175();
    virtual void ProjMethod176();
    virtual void ProjMethod177();
    virtual void ProjMethod178();
    virtual void ProjMethod179();
    virtual void ProjMethod180();
    virtual void ProjMethod181();
    virtual void ProjMethod182();
    virtual void ProjMethod183();
    virtual void ProjMethod184();
    virtual void ProjMethod185();
    virtual void ProjMethod186();
    virtual void ProjMethod187();
    virtual void ProjMethod188();
    virtual void ProjMethod189();
    virtual void ProjMethod190();
    virtual void ProjMethod191();
    virtual void ProjMethod192();
    virtual void ProjMethod193();
    virtual void ProjMethod194();
    virtual void ProjMethod195();
    virtual void ProjMethod196();
    virtual void ProjMethod197();
    virtual void ProjMethod198();
    virtual void ProjMethod199();
    virtual void ProjMethod200();
    virtual void ProjMethod201();
    virtual void ProjMethod202();
    virtual void ProjMethod203();
    virtual void ProjMethod204();
    virtual void ProjMethod205();
    virtual void ProjMethod206();
    virtual void ProjMethod207();
    virtual void ProjMethod208();
    virtual void ProjMethod209();
    virtual void ProjMethod210();
    virtual void ProjMethod211();
    virtual void ProjMethod212();
    virtual void ProjMethod213();
    virtual void ProjMethod214();
    virtual void ProjMethod215();
    virtual void ProjMethod216();
    virtual void ProjMethod217();
    virtual void ProjMethod218();
    virtual void ProjMethod219();
    virtual void ProjMethod220();
    virtual void ProjMethod221();
    virtual void ProjMethod222();
    virtual void ProjMethod223();
    virtual void ProjMethod224();
    virtual void ProjMethod225();
    virtual void ProjMethod226();
    char projData1[0x1ac - 0x110];
    unsigned hDesiredTarget;
    char projData2[0x200 - 0x1b0];
    BGSBodyPartDefs::LIMB_ENUM eTargetLimb;
    char projData3[4];
    IntrusiveObjectPtr spTargetLimbObj;
    char projData4[0x260 - 0x210];
    unsigned long long uiFlags;
    bool flag(unsigned n) const { return static_cast<unsigned char>(uiFlags >> n) & 1; }
    void Initialize();
private:
    void RequestArt();
protected:
    bool Check3DLoaded();
};

extern Projectile::Manager* BSTSingletonSDMBase_pinstanceS_Projectile;

// src: PC_PDB_2019 0x140fcb6d0
void Projectile::Initialize()
{
    SmartPtr sptarget(hDesiredTarget);
    if (sptarget.p && eTargetLimb != BGSBodyPartDefs::LIMB_NONE) {
        Actor* pActor = sptarget.p->formType == 0x41 ? static_cast<Actor*>(sptarget.p) : 0;
        BGSBodyPartData* pData = pActor ? pActor->GetBodyPartData() : 0;
        NiAVObject* sp3D = sptarget.p->Get3D();
        if (sp3D)
            sp3D->IncRefCount();
        if (pActor && pData && sp3D) {
            BGSBodyPart* pPart = pData->GetBodyPart(eTargetLimb);
            if (pPart)
                spTargetLimbObj = BSUtilities::GetObjectByName(sp3D, pPart->targetName, true, true);
        }
        if (sp3D)
            sp3D->DecRefCount();
    }
    ProjMethod226();
    if (!flag(16)) {
        RequestArt();
        if (flag(0))
            Check3DLoaded();
        BSTSingletonSDMBase_pinstanceS_Projectile->Add(this);
        uiFlags |= 0x10000;
    }
}
}   // namespace ns_Projectile_Initialize

// @f4 0x140fcba30  game/ai/combat/Projectile.cpp:1728
namespace ns_Projectile_InitHavok {
extern __declspec(thread) unsigned etMemContextS; // thread memory context

struct MemoryContextScope {
  unsigned previous;
  MemoryContextScope(unsigned current) : previous(etMemContextS) {
    etMemContextS = current;
  }
  ~MemoryContextScope() { etMemContextS = previous; }
};

struct hknpBodyQualityIdDiscriminant;
struct hknpMotionIdDiscriminant;

enum hknpBodyFlags { PROJECTILE_BODY_FLAG = 0x100 };

struct hknpBodyCinfo {
  hknpBodyCinfo();

  const hknpShape *m_shape;
  hkUint32 m_reservedBodyId;
  hknpMotionId m_motionId;
  hknpBodyQualityId m_qualityId;
  hknpMaterialId m_materialId;
  hkUint32 m_collisionFilterInfo;
  hkFlags<hknpBodyFlags, hkUint32> m_flags;
  hkReal m_collisionLookAheadDistance;
  const char *m_name;
  hkUlong m_userData;
  hkVector4f m_position;
  hkVector4f m_orientation;
  hkUlong m_spuFlags;
  hkReferencedObject *m_localFrame;
};


class hknpMotionCinfo {
public:
  unsigned short m_motionPropertiesId;
  hkBool m_enableDeactivation;
  float m_inverseMass, m_massFactor, m_maxLinearAccelerationDistancePerStep,
      m_maxRotationToPreventTunneling;
  hkVector4f m_inverseInertiaLocal, m_centerOfMassWorld;
  hkQuaternionf m_orientation;
  hkVector4f m_linearVelocity, m_angularVelocity;
  hknpMotionCinfo();
  void initializeAsKeyFramed(const hknpBodyCinfo *, int);
};
extern void *operator_new(size_t) throw();
class hknpPhysicsSystemData : public hkReferencedObject {
public:
  hknpPhysicsSystemData();

  hkArray<hknpMaterial> m_materials;
  hkArray<char> m_motionProperties;
  hkArray<hknpMotionCinfo> m_motionCinfos;
  hkArray<hknpBodyCinfo> m_bodyCinfos;
  hkArray<char> m_constraintCinfos;
  hkArray<hkRefPtr<const hkReferencedObject>> m_referencedObjects;
  const char *m_name;
};

class bhkPhysicsSystem {
public:
  void *operator new(size_t size) throw() { return operator_new(size); }
  bhkPhysicsSystem(hknpPhysicsSystemData &data);
  char systemState[0x28];
};

class bhkWorld;
class TESObjectCELL;
class BGSProjectile;
class bhkNPCollisionObject {
public:
  struct Methods {
    void *destroy;
    void (*DeleteThis)(bhkNPCollisionObject *);
    void *objectMethods[38];
    void (*SetSceneObject)(bhkNPCollisionObject *, NiAVObject *);
    void *bodyMethods[4];
    void (*CreateInstance)(bhkNPCollisionObject *, bhkWorld *);
    void (*SetWorld)(bhkNPCollisionObject *, bhkWorld *);
  } *methods;
  long refCount;
  NiAVObject *sceneObject;
  char collisionState[0x30 - 0x18];
};
class bhkNPCollisionObjectUnlinked : public bhkNPCollisionObject {
public:
  static void *operator new(size_t n) throw() { return operator_new(n); }
  bhkNPCollisionObjectUnlinked(unsigned, bhkPhysicsSystem &);
};
class Projectile;
struct ProjectileMethods {
  void *baseMethods[140];
  NiAVObject *(*Get3D)(Projectile *);
  void *referenceMethods[60];
  bool (*IsBeamProjectile)(Projectile *);
  void *projectileMethods[22];
  unsigned (*GetCollisionGroup)(Projectile *);
  hknpShape *(*GetCollisionShape)(Projectile *);
};
struct LOADED_REF_DATA {
  char data[0x20];
  unsigned short iFlags;
};
class Projectile {
public:
  ProjectileMethods *methods;
  char referenceState[0xb8 - 8];
  TESObjectCELL *parentCell;
  char transform[0x10];
  NiPoint3 location;
  BGSProjectile *objectReference;
  void *extraData;
  LOADED_REF_DATA *loadedData;
  char runtimeState[0x170 - 0xf8];
  bhkNPCollisionObject *spCollisionObject;
  bool PhysicsInitialized() const {
    if (!loadedData)
      return false;
    return (loadedData->iFlags & 1) != 0;
  }
  void InitHavok();
};
extern bhkWorld *TESObjectCELL_GetbhkWorld(const TESObjectCELL *);
extern void bhkUtilFunctions_RemoveHavokFromSceneGraph(NiAVObject *);
extern int BGSProjectile_GetCollisionLayer(const BGSProjectile *);
extern void hkReferencedObject_removeReference(const hkReferencedObject *);
extern void *NiPointer_bhkNPCollisionObject_operator_assign_FOCollisionListener(void *, bhkNPCollisionObject *);
extern void Projectile_HandleNew3D(Projectile *, NiAVObject *);
struct bhkIAddToWorld;
extern bool bhkWorld_AddObjects(bhkWorld *, NiAVObject *, bool, bool, unsigned, bool,
                          const bhkIAddToWorld *);
extern bool bhkNPCollisionObject_HasInstance(const bhkNPCollisionObject *);
extern void Projectile_Kill(Projectile *);
extern void Projectile_SetPosition(Projectile *, const NiPoint3 &);
// src: PC_PDB_2019 0x140fcba30
void Projectile::InitHavok() {
  if (PhysicsInitialized() || !parentCell)
    return;
  bhkWorld *world = TESObjectCELL_GetbhkWorld(parentCell);
  if (!world || methods->IsBeamProjectile(this))
    return;
  NiAVObject *object = methods->Get3D(this);
  unsigned group = methods->GetCollisionGroup(this);
  if (!spCollisionObject) {
    bhkUtilFunctions_RemoveHavokFromSceneGraph(object);
    hknpShape *shape = methods->GetCollisionShape(this);
    hknpPhysicsSystemData *data = new hknpPhysicsSystemData;
    hknpBodyCinfo &body = data->m_bodyCinfos.expandOne();
    body.m_collisionFilterInfo = BGSProjectile_GetCollisionLayer(objectReference) | (group << 16);
    body.m_shape = shape;
    body.m_motionId = hknpMotionId(data->m_motionCinfos.getSize());
    body.m_flags.orWith(PROJECTILE_BODY_FLAG);
    hknpMotionCinfo &motion = data->m_motionCinfos.expandOne();
    motion.initializeAsKeyFramed(&body, 1);
    motion.m_motionPropertiesId = 0xffff;
    body.m_materialId = hknpMaterialId(data->m_materials.getSize());
    data->m_materials.expandOne();
    data->m_referencedObjects.pushBack(shape);
    bhkPhysicsSystem *system = new bhkPhysicsSystem(*data);
    hkReferencedObject_removeReference(data);
    {
      MemoryContextScope context(65);
      NiPointer_bhkNPCollisionObject_operator_assign_FOCollisionListener(&spCollisionObject,
                    new bhkNPCollisionObjectUnlinked(0, *system));
      spCollisionObject->methods->SetSceneObject(spCollisionObject, object);
      spCollisionObject->methods->CreateInstance(spCollisionObject, world);
      spCollisionObject->methods->SetWorld(spCollisionObject, world);
    }
    Projectile_HandleNew3D(this, object);
  }
  if (object != spCollisionObject->sceneObject) {
    Projectile_HandleNew3D(this, object);
    bhkWorld_AddObjects(world, object, true, false, group, false, 0);
  }
  if (!bhkNPCollisionObject_HasInstance(spCollisionObject)) {
    bhkNPCollisionObject *old = spCollisionObject;
    if (old) {
      spCollisionObject = 0;
      if (!_InterlockedDecrement(&old->refCount))
        old->methods->DeleteThis(old);
    }
    Projectile_Kill(this);
  }
  Projectile_SetPosition(this, location);
  if (loadedData)
    loadedData->iFlags |= 1;
}
}   // namespace ns_Projectile_InitHavok

// @f4 0x140fcbf00  game/ai/combat/Projectile.cpp:5214
#pragma push_macro("VSLOT")
namespace ns_Projectile_Load3D {
class NiAVObject;

class NiUpdateData
{
public:
    NiUpdateData() : fTime(0.0f), pCamera(0), uiFlags(0), uiRenderObjects(0), uiFadeNodeDepth(0) {}
    float fTime;                // 00
    NiCamera* pCamera;              // 08 NiCamera*
    uint32_t uiFlags;           // 10
    uint32_t uiRenderObjects;   // 14
    uint32_t uiFadeNodeDepth;   // 18
};

class NiAVObject
{
public:
    void Update(NiUpdateData& arData);   // NiAVObject::Update
};

struct hknpMotionPropertiesId
{
    enum Preset
    {
        STATIC = 0,
        DYNAMIC,
        KEYFRAMED,
        FROZEN,
        DEBRIS,
        NUM_PRESETS
    };
};

// stand-in for the Bethesda hknpWorld subclass (only the members used here)
class hknpBSWorld
{
public:
    void markForWrite();   // markForWrite
    void hknpBSWorld_markForRead();   // markForRead
    void unmarkForWrite();   // unmarkForWrite
    void unmarkForRead();   // unmarkForRead
};

class bhkWorld
{
public:
    static bool SetMotion(NiAVObject* apObject, hknpMotionPropertiesId::Preset aePreset, bool abRecurse, bool abForce, bool abAllowActivate);

    uint8_t pad00[0x60];
    hknpBSWorld* pWorld;   // 60
};

extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;

// stand-in for the scoped hknpBSWorld access lock (same form as verified 0x141dc7b90 / 0x141dcb240)
class bhkWorldLock
{
public:
    enum LockType
    {
        kRead = 0,
        kWrite = 1,
        kNone = 2
    };

    void Lock()
    {
        if (eType == kRead)
            pWorld->hknpBSWorld_markForRead();
        else
            pWorld->markForWrite();
    }

    bhkWorldLock(bhkWorld* apWorld, LockType aeType) : eType(aeType)
    {
        if (!bhkAutoWorldMark_UseEmptyMarks)
        {
            if (apWorld)
            {
                pWorld = apWorld->pWorld;
                if (pWorld)
                    Lock();
            }
            else
                pWorld = 0;
        }
        else
        {
            pWorld = 0;
            eType = kNone;
        }
    }

    ~bhkWorldLock()
    {
        if (pWorld)
        {
            if (eType == kRead)
                pWorld->unmarkForRead();
            else
                pWorld->unmarkForWrite();
        }
    }

    hknpBSWorld* pWorld;
    LockType eType;
};

class TESObjectCELL
{
public:
    bhkWorld* TESObjectCELL_GetbhkWorld();   // TESObjectCELL::GetbhkWorld
};

#define VSLOT(n) virtual void VirtualSlot##n();

class TESObjectREFR
{
public:
    VSLOT(000) VSLOT(001) VSLOT(002) VSLOT(003) VSLOT(004) VSLOT(005) VSLOT(006) VSLOT(007) VSLOT(008) VSLOT(009)
    VSLOT(010) VSLOT(011) VSLOT(012) VSLOT(013) VSLOT(014) VSLOT(015) VSLOT(016) VSLOT(017) VSLOT(018) VSLOT(019)
    VSLOT(020) VSLOT(021) VSLOT(022) VSLOT(023) VSLOT(024) VSLOT(025) VSLOT(026) VSLOT(027) VSLOT(028) VSLOT(029)
    VSLOT(030) VSLOT(031) VSLOT(032) VSLOT(033) VSLOT(034) VSLOT(035) VSLOT(036) VSLOT(037) VSLOT(038) VSLOT(039)
    VSLOT(040) VSLOT(041) VSLOT(042) VSLOT(043) VSLOT(044) VSLOT(045) VSLOT(046) VSLOT(047) VSLOT(048) VSLOT(049)
    VSLOT(050) VSLOT(051) VSLOT(052) VSLOT(053) VSLOT(054) VSLOT(055) VSLOT(056) VSLOT(057) VSLOT(058) VSLOT(059)
    VSLOT(060) VSLOT(061) VSLOT(062) VSLOT(063) VSLOT(064) VSLOT(065) VSLOT(066) VSLOT(067) VSLOT(068) VSLOT(069)
    VSLOT(070) VSLOT(071) VSLOT(072) VSLOT(073) VSLOT(074) VSLOT(075) VSLOT(076) VSLOT(077) VSLOT(078) VSLOT(079)
    VSLOT(080) VSLOT(081) VSLOT(082) VSLOT(083) VSLOT(084) VSLOT(085) VSLOT(086) VSLOT(087) VSLOT(088) VSLOT(089)
    VSLOT(090) VSLOT(091) VSLOT(092) VSLOT(093) VSLOT(094) VSLOT(095) VSLOT(096) VSLOT(097) VSLOT(098) VSLOT(099)
    VSLOT(100) VSLOT(101) VSLOT(102) VSLOT(103) VSLOT(104) VSLOT(105) VSLOT(106) VSLOT(107) VSLOT(108) VSLOT(109)
    VSLOT(110) VSLOT(111) VSLOT(112) VSLOT(113) VSLOT(114) VSLOT(115) VSLOT(116) VSLOT(117) VSLOT(118) VSLOT(119)
    VSLOT(120) VSLOT(121) VSLOT(122) VSLOT(123) VSLOT(124) VSLOT(125) VSLOT(126) VSLOT(127) VSLOT(128) VSLOT(129)
    VSLOT(130) VSLOT(131) VSLOT(132) VSLOT(133) VSLOT(134) VSLOT(135) VSLOT(136) VSLOT(137) VSLOT(138) VSLOT(139)
    VSLOT(140) VSLOT(141) VSLOT(142) VSLOT(143) VSLOT(144) VSLOT(145) VSLOT(146) VSLOT(147) VSLOT(148) VSLOT(149)
    VSLOT(150) VSLOT(151) VSLOT(152) VSLOT(153) VSLOT(154) VSLOT(155) VSLOT(156) VSLOT(157) VSLOT(158) VSLOT(159)
    VSLOT(160) VSLOT(161) VSLOT(162) VSLOT(163) VSLOT(164) VSLOT(165) VSLOT(166) VSLOT(167) VSLOT(168) VSLOT(169)
    VSLOT(170) VSLOT(171) VSLOT(172) VSLOT(173) VSLOT(174) VSLOT(175) VSLOT(176) VSLOT(177) VSLOT(178) VSLOT(179)
    VSLOT(180) VSLOT(181) VSLOT(182) VSLOT(183) VSLOT(184) VSLOT(185) VSLOT(186) VSLOT(187) VSLOT(188) VSLOT(189)
    VSLOT(190) VSLOT(191) VSLOT(192) VSLOT(193) VSLOT(194) VSLOT(195) VSLOT(196) VSLOT(197) VSLOT(198) VSLOT(199)
    VSLOT(200) VSLOT(201) VSLOT(202) VSLOT(203) VSLOT(204) VSLOT(205)
    virtual void VirtualSlot206(NiAVObject* apObject3D);   // slot 206 (+0x670)
    virtual NiAVObject* Load3D(bool abBackgroundLoading);

    uint8_t pad008[0xb8 - 0x8];
    TESObjectCELL* parentCell;   // B8
};

class Projectile : public TESObjectREFR
{
public:
    virtual NiAVObject* Load3D(bool abBackgroundLoading);
};

// src: PC_PDB_2019 0x140fcbf00
NiAVObject* Projectile::Load3D(bool abBackgroundLoading)
{
    NiAVObject* p3D = TESObjectREFR::Load3D(abBackgroundLoading);
    if (p3D)
    {
        VirtualSlot206(p3D);
        if (parentCell)
        {
            bhkWorldLock lock(parentCell->TESObjectCELL_GetbhkWorld(), bhkWorldLock::kWrite);
            bhkWorld::SetMotion(p3D, hknpMotionPropertiesId::KEYFRAMED, true, false, true);
        }
        NiUpdateData data;
        p3D->Update(data);
    }
    return p3D;
}
}   // namespace ns_Projectile_Load3D
#pragma pop_macro("VSLOT")

// @f4 0x140fcc010  game/ai/combat/Projectile.cpp:5239
namespace ns_Projectile_Set3D {
class NiNode;


class NiAVObject : public NiRefObject {
public:
    NiNode* GetParent() const { return m_pkParent; }

    char pad10[0x18];
    NiNode* m_pkParent;   // 0x28
};

class NiNode : public NiAVObject {
public:
    virtual void GetRTTI(); virtual void V18(); virtual void V20(); virtual void IsSwitchNode(); virtual void IsFadeNode();
    virtual void IsMultiBoundNode(); virtual void IsGeometry(); virtual void IsTriStrips(); virtual void IsTriShape(); virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape(); virtual void IsSubIndexTriShape(); virtual void IsNiGeometry(); virtual void IsNiTriBasedGeom(); virtual void IsNiTriShape();
    virtual void IsParticlesGeom(); virtual void IsParticleSystem(); virtual void IsLinesGeom(); virtual void IsLight(); virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject(); virtual void IsBhkRigidBody(); virtual void IsBhkLimitedHingeConstraint(); virtual void IsbhkNPCollisionObject(); virtual void CreateClone();
    virtual void LoadBinary(); virtual void LinkObject(); virtual void RegisterStreamables(); virtual void SaveBinary(); virtual void IsEqual();
    virtual void ProcessClone(); virtual void PostLinkObject(); virtual void StreamCanSkip(); virtual void GetStreamableRTTI(); virtual void GetBlockAllocationSize();
    virtual void GetGroup(); virtual void SetGroup(); virtual void IsNiControllerManager(); virtual void UpdateControllers(); virtual void PerformOp();
    virtual void AttachProperty(); virtual void SetMaterialNeedsUpdate(); virtual void SetDefaultMaterialNeedsUpdateFlag(); virtual void SetAppCulled(); virtual void GetObjectByName();
    virtual void SetSelectiveUpdateFlags(); virtual void UpdateDownwardPass(); virtual void UpdateSelectedDownwardPass(); virtual void UpdateRigidDownwardPass(); virtual void UpdateWorldBound();
    virtual void UpdateWorldData(); virtual void UpdateTransformAndBounds(); virtual void UpdateTransforms(); virtual void PreAttachUpdate(); virtual void PostAttachUpdate();
    virtual void OnVisible(); virtual void AttachChild(); virtual void InsertChildAt(); virtual void V1E0();
    virtual void DetachChild(NiAVObject* apChild);   // 0x1e8
};

class NiLight : public NiAVObject {};


class BSClonePools {
public:
    void ReleaseClone(NiAVObject* apKey, NiAVObject* apClone);
};

extern BSClonePools* BSTSingletonSDMBase_pinstanceS_BSClonePools;

class TESObjectREFR {
public:
    virtual void Vf000();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Vf005();
    virtual void Vf006();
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
    virtual void Vf050();
    virtual void Vf051();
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
    virtual void Vf076();
    virtual void Vf077();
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
    virtual void Vf112();
    virtual void Vf113();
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
    virtual void Vf136();
    virtual void ShouldBackgroundClone();
    virtual void IsReadyForAttach();
    virtual void Vf139();
    virtual NiAVObject* Get3D() const;   // 0x460
    virtual void Set3D(NiAVObject* apObject, bool abQueue3DTasks);
    void ResetAnimation();
};

class Projectile : public TESObjectREFR {
public:
    virtual void Set3D(NiAVObject* apObject, bool abQueue3DTasks);

    char pad08[0x198 - 8];
    NiPointer<NiLight> spLight;          // 0x198
    char pad1a0[0x210 - 0x1a0];
    NiAVObject* pClonePoolKey;           // 0x210
    char pad218[0x260 - 0x218];
    uint64_t uiFlags;                    // 0x260
};

// src: PC_PDB_2019 0x140fcc010
void Projectile::Set3D(NiAVObject* apObject, bool abQueue3DTasks)
{
    NiPointer<NiAVObject> spOld3D = Get3D();
    if (pClonePoolKey && spOld3D) {
        ResetAnimation();
        NiNode* pParent = spLight ? spLight->GetParent() : 0;
        if (pParent)
            pParent->DetachChild(spLight);
    }
    if (!apObject)
        uiFlags &= ~0x100ui64;
    TESObjectREFR::Set3D(apObject, abQueue3DTasks);
    if (pClonePoolKey && spOld3D && BSTSingletonSDMBase_pinstanceS_BSClonePools) {
        BSTSingletonSDMBase_pinstanceS_BSClonePools->ReleaseClone(pClonePoolKey, spOld3D);
        pClonePoolKey = 0;
    }
}
}   // namespace ns_Projectile_Set3D

// @f4 0x140fcdaa0  game/ai/combat/Projectile.cpp:4364
namespace ns_Projectile_LoadGame {

class TESForm {
public:
  virtual ~TESForm();
  virtual void GetFormComponentType();
  virtual void InitializeDataComponent();
  virtual void ClearDataComponent();
  virtual void InitComponent();
  virtual void Reserved5();
  virtual void Reserved6();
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
  virtual void LoadGame(BGSLoadFormBuffer *);
  char formData[24];
};
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long refCount;
};
struct BSActiveGraphIfInactiveEvent;
namespace BGSInventoryListEvent {
struct Event;
}
class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase,
                      public ActorValueOwner {
public:
  virtual void Reserved19();
  virtual void Reserved20();
  virtual void Reserved21();
  virtual void Reserved22();
  virtual void Reserved23();
  virtual void Reserved24();
  virtual void Reserved25();
  virtual void Reserved26();
  virtual void Reserved27();
  virtual void Reserved28();
  virtual void Reserved29();
  virtual void Reserved30();
  virtual void Reserved31();
  virtual void Reserved32();
  virtual void Reserved33();
  virtual void Reserved34();
  virtual void Reserved35();
  virtual void Reserved36();
  virtual void Reserved37();
  virtual void Reserved38();
  virtual void Reserved39();
  virtual void Reserved40();
  virtual void Reserved41();
  virtual void Reserved42();
  virtual void Reserved43();
  virtual void Reserved44();
  virtual void Reserved45();
  virtual void Reserved46();
  virtual void Reserved47();
  virtual void Reserved48();
  virtual void Reserved49();
  virtual void Reserved50();
  virtual void Reserved51();
  virtual void Reserved52();
  virtual void Reserved53();
  virtual void Reserved54();
  virtual void Reserved55();
  virtual void Reserved56();
  virtual void Reserved57();
  virtual void Reserved58();
  virtual void Reserved59();
  virtual void Reserved60();
  virtual void Reserved61();
  virtual void Reserved62();
  virtual void Reserved63();
  virtual void Reserved64();
  virtual void Reserved65();
  virtual void Reserved66();
  virtual void Reserved67();
  virtual void Reserved68();
  virtual void Reserved69();
  virtual void Reserved70();
  virtual void Reserved71();
  virtual void Reserved72();
  virtual void Reserved73();
  virtual void Reserved74();
  virtual void Reserved75();
  virtual void Reserved76();
  virtual void Reserved77();
  virtual void Reserved78();
  virtual void Reserved79();
  virtual void Reserved80();
  virtual void Reserved81();
  virtual void Reserved82();
  virtual void Reserved83();
  virtual void Reserved84();
  virtual void Reserved85();
  virtual void Reserved86();
  virtual void Reserved87();
  virtual void Reserved88();
  virtual void Reserved89();
  virtual void Reserved90();
  virtual void Reserved91();
  virtual void Reserved92();
  virtual void Reserved93();
  virtual void Reserved94();
  virtual void Reserved95();
  virtual void Reserved96();
  virtual void Reserved97();
  virtual void Reserved98();
  virtual void Reserved99();
  virtual void Reserved100();
  virtual void Reserved101();
  virtual void Reserved102();
  virtual void Reserved103();
  virtual void Reserved104();
  virtual void Reserved105();
  virtual void Reserved106();
  virtual void Reserved107();
  virtual void Reserved108();
  virtual void Reserved109();
  virtual void Reserved110();
  virtual void Reserved111();
  virtual void Reserved112();
  virtual void Reserved113();
  virtual void Reserved114();
  virtual void Reserved115();
  virtual void Reserved116();
  virtual void Reserved117();
  virtual void Reserved118();
  virtual void Reserved119();
  virtual void Reserved120();
  virtual void Reserved121();
  virtual void Reserved122();
  virtual void Reserved123();
  virtual void Reserved124();
  virtual void Reserved125();
  virtual void Reserved126();
  virtual void Reserved127();
  virtual void Reserved128();
  virtual void Reserved129();
  virtual void Reserved130();
  virtual void Reserved131();
  virtual void Reserved132();
  virtual void Reserved133();
  virtual void Reserved134();
  virtual void Reserved135();
  virtual void Reserved136();
  virtual void Reserved137();
  virtual void Reserved138();
  virtual void Reserved139();
  virtual NiAVObject *Get3D() const;
  char referenceData[0xb0];
};
template <class T> struct BSTArray {
  BSTArrayHeapAllocator allocator;
  BSTArrayBase count;
};
class __declspec(align(16)) NiTransform {
public:
  NiMatrix3 rotation;
  NiPoint3 translation;
  float scale;
};
template <class T> struct NiPointer {
  T *ptr;
};
template <class T> struct BGSObjectInstanceT : BGSObjectInstance {
};
class NiLight;
class ActorCause { public: char causeData[20]; long refCount; };
class BGSExplosion : public TESForm {};
class MagicItem : public TESForm {};
class TESAmmo : public TESForm {};
class Projectile : public TESObjectREFR {
  class ImpactData {
  public:
    NiPoint3 location, normal;
    void *impactDecalQuery;
    unsigned collidee;
    void *colObj, *materialType;
    int damageLimb, collisionLayer;
    void *closestBone;
    int resultOverride;
    float decalSize;
    unsigned collisionShapeKey;
    short targetWorldObjectCount, targetWorldObjectIndex;
    bool processed, spellCast, effectSpawned, backface;
  };
  BSTArray<ImpactData> ImpactsA;
  NiTransform kFollowOffset;
  NiPointer<bhkNPCollisionObject> spCollisionObject;
  NiPointer<TESObjectREFR> spDroppedRefr;
  NiPoint3 MovementDirection, Velocity;
  NiPointer<NiLight> spLight;
  NiPointer<ActorCause> spActorCause;
  unsigned hShooter, hDesiredTarget;
  BSSoundHandle hSndHandle, hSndCountdown;
  BGSExplosion *pExplosion;
  MagicItem *pSpell;
  int eCastingSource;
  EffectSetting *pAVEffect;
  NiPointer<QueuedFile> spProjectileDBFiles;
  void *hMuzzleFlashDBHandle;
  NiPointer<NiNode> spMuzzleFlashArt;
  BSMagicShaderParticles *pParticles;
  int eTargetLimb;
  NiPointer<NiAVObject> spTargetLimbObj;
  NiAVObject *pClonePoolKey;
  float fPower, fSpeedMult, fRange, fAge, fDamage, fAlpha, fExplosionTimer,
      fBlinkTimer;
  BGSObjectInstanceT<TESObjectWEAP> WeaponSource;
  TESAmmo *pAmmoSource;
  BGSEquipIndex EquipIndex;
  float fDistanceMoved, fMovementDelta, fScale;
  unsigned __int64 uiFlags;
  bool bArtRequested, bAnimationsLoaded;

public:
  virtual void LoadGame(BGSLoadFormBuffer *apLoadGameBuffer);
  virtual ~Projectile();
};
extern void TESObjectREFR_LoadGame(TESObjectREFR *self, class BGSLoadFormBuffer * apLoadGameBuffer);
extern void BGSLoadGameBuffer_LoadDataEndian(BGSLoadGameBuffer *self, void * apData, unsigned int auiSize, unsigned int auiElementSize);
extern void BGSObjectInstance_LoadGame_BGSLoadFormBuffer(BGSObjectInstance *self, class BGSLoadFormBuffer * apLoadGameBuffer);
extern bool BGSLoadGameBuffer_LoadFormID(BGSLoadGameBuffer *self, unsigned int & aiFormID);
extern class TESForm * TESForm_GetFormByNumericID(unsigned int aiSearchID);
extern void BGSEquipIndex_LoadGame(BGSEquipIndex *self, class BGSLoadGameBuffer * apLoadGameBuffer);
extern bool BGSLoadGameBuffer_LoadFormID_TESObjectREFR_BSUntypedPointerHandle_21_5(BGSLoadGameBuffer *self, void * arhHandle);
extern void BGSLoadGameBuffer_LoadData_NiMatrix3(BGSLoadGameBuffer *self, class NiMatrix3 * apData, unsigned int auiSize);
extern class ActorCause * ActorCause_GetActorCauseByID(int aiActorCauseID);
extern void ActorCause_DecRefCount(ActorCause *self);
extern unsigned int BGSLoadGameBuffer_LoadVariableSizedValue(BGSLoadGameBuffer *self);
extern bool BSTArray_Projectile_ImpactData_BSTArrayHeapAllocator_SetSize(void *self, unsigned int aiNewSize);
extern void Projectile_ImpactData_LoadGame(void *self, class BGSLoadFormBuffer * apLoadGameBuffer);

extern __declspec(thread) unsigned etMemContextS;
struct MemoryContext {
    unsigned previous;
    explicit MemoryContext(unsigned context) : previous(etMemContextS) { etMemContextS = context; }
    ~MemoryContext() { etMemContextS = previous; }
};
template<class T> inline void ReadScalar(BGSLoadGameBuffer *buffer, T &value) {
    BGSLoadGameBuffer_LoadDataEndian(buffer, &value, sizeof(value), sizeof(value));
}
template<class T> inline T *ReadForm(BGSLoadGameBuffer *buffer) {
    unsigned id = 0;
    BGSLoadGameBuffer_LoadFormID(buffer, id);
    return dynamic_cast<T *>(TESForm_GetFormByNumericID(id));
}

// src: PC_PDB_2019 0x140fcdaa0
void Projectile::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    MemoryContext context(0x6a);
    TESObjectREFR_LoadGame(this, apLoadGameBuffer);
    ReadScalar(apLoadGameBuffer, uiFlags);
    ReadScalar(apLoadGameBuffer, fPower);
    ReadScalar(apLoadGameBuffer, fRange);
    ReadScalar(apLoadGameBuffer, fSpeedMult);
    ReadScalar(apLoadGameBuffer, fAge);
    ReadScalar(apLoadGameBuffer, fDamage);
    ReadScalar(apLoadGameBuffer, fAlpha);
    ReadScalar(apLoadGameBuffer, fExplosionTimer);
    ReadScalar(apLoadGameBuffer, fBlinkTimer);

    BGSObjectInstance_LoadGame_BGSLoadFormBuffer(&WeaponSource, apLoadGameBuffer);
    pAmmoSource = ReadForm<TESAmmo>(apLoadGameBuffer);
    BGSEquipIndex_LoadGame(&EquipIndex, apLoadGameBuffer);
    BGSLoadGameBuffer_LoadFormID_TESObjectREFR_BSUntypedPointerHandle_21_5(apLoadGameBuffer, &hShooter);
    BGSLoadGameBuffer_LoadFormID_TESObjectREFR_BSUntypedPointerHandle_21_5(apLoadGameBuffer, &hDesiredTarget);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &MovementDirection, sizeof(MovementDirection), sizeof(float));
    ReadScalar(apLoadGameBuffer, fDistanceMoved);
    BGSLoadGameBuffer_LoadData_NiMatrix3(apLoadGameBuffer, &kFollowOffset.rotation, sizeof(NiMatrix3));
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &kFollowOffset.translation, sizeof(NiPoint3), sizeof(float));
    ReadScalar(apLoadGameBuffer, kFollowOffset.scale);
    int iactorCauseID = -1;
    ReadScalar(apLoadGameBuffer, iactorCauseID);
    ActorCause *cause = ActorCause_GetActorCauseByID(iactorCauseID);
    ActorCause *previous = spActorCause.ptr;
    if (previous != cause) {
        if (cause) _InterlockedIncrement(&cause->refCount);
        spActorCause.ptr = cause;
        if (previous) ActorCause_DecRefCount(previous);
    }
    bool resetProcessed = !Get3D();
    unsigned count = BGSLoadGameBuffer_LoadVariableSizedValue(apLoadGameBuffer);
    BSTArray_Projectile_ImpactData_BSTArrayHeapAllocator_SetSize(&ImpactsA, count);
    for (unsigned i = 0; i < count; ++i) {
        ImpactData &impact = static_cast<ImpactData *>(ImpactsA.allocator.data)[i];
        Projectile_ImpactData_LoadGame(&impact, apLoadGameBuffer);
        if (resetProcessed) impact.processed = false;
    }
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &Velocity, sizeof(Velocity), sizeof(float));
    pExplosion = ReadForm<BGSExplosion>(apLoadGameBuffer);
    ReadScalar(apLoadGameBuffer, fScale);
    pSpell = ReadForm<MagicItem>(apLoadGameBuffer);
    ReadScalar(apLoadGameBuffer, eCastingSource);
    ReadScalar(apLoadGameBuffer, eTargetLimb);
    TESObjectREFR *dropped = ReadForm<TESObjectREFR>(apLoadGameBuffer);
    TESObjectREFR *old = spDroppedRefr.ptr;
    if (old != dropped) {
        if (dropped) _InterlockedIncrement(&dropped->refCount);
        spDroppedRefr.ptr = dropped;
        if (old) {
            BSHandleRefObject *ref = old;
            unsigned remaining = _InterlockedExchangeAdd(&ref->refCount, -1) - 1;
            if (!(remaining & 0x3ff)) ref->DeleteThis();
        }
    }
}
}   // namespace ns_Projectile_LoadGame

// @f4 0x140fce030  game/ai/combat/Projectile.cpp:4455
namespace ns_Projectile_Revert {
extern "C" __declspec(thread) int etMemContextS;
extern const NiPoint3 NiPoint3_ZERO;

inline NiPoint3& Assign(NiPoint3& arDst, const NiPoint3& arSrc)
{
    arDst.x = arSrc.x;
    arDst.y = arSrc.y;
    arDst.z = arSrc.z;
    return arDst;
}

class MemoryContextScope
{
public:
    explicit MemoryContextScope(int context) : previous(etMemContextS)
    {
        etMemContextS = context;
    }

    ~MemoryContextScope()
    {
        etMemContextS = previous;
    }

private:
    int previous;
};



template <class T>
class NiPointer
{
public:
    void Reset()
    {
        T* object = m_pObject;
        if (object)
        {
            m_pObject = nullptr;
            object->DecRefCount();
        }
    }

private:
    T* m_pObject;
};

class NiLight : public NiRefObject {};


class NiTransform
{
public:
    void MakeIdentity();

private:
    float rotation[3][3];
    NiPoint3 translation;
    float scale;
};

class TBO_InstanceData
{
public:
    virtual ~TBO_InstanceData();
    long refCount;
};

class BGSObjectInstance
{
public:
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData);
    BGSObjectInstance& operator=(const BGSObjectInstance& source);
    ~BGSObjectInstance()
    {
        TBO_InstanceData* instance = pInstanceData;
        if (instance && _InterlockedDecrement(&instance->refCount) == 0)
            delete instance;
    }

private:
    TESForm* pObject;
    TBO_InstanceData* pInstanceData;
};

template <class T>
class BGSObjectInstanceT : public BGSObjectInstance
{
public:
    BGSObjectInstanceT(TESForm* apObject, TBO_InstanceData* apInstanceData)
        : BGSObjectInstance(apObject, apInstanceData) {}
};

template <class T>
struct BSPointerHandle
{
    uint32_t handle;
};

extern "C" const BSPointerHandle<TESObjectREFR> BSUntypedPointerHandle_21_5_hNull;

class BSMagicShaderParticles
{
public:
    ~BSMagicShaderParticles();

    static void operator delete(void* memory)
    {
        MemoryManager::Instance().Deallocate(memory, false);
    }
};

class BGSExplosion;
class MagicItem;
class TESAmmo;

namespace MagicSystem
{
    enum CastingSource { kOther = 4 };
}

class Projectile : public TESObjectREFR
{
public:
    virtual void Revert(BGSLoadFormBuffer* apLoadGameBuffer);
    void RemoveImpacts();

private:
    char impactData[0x20];
    NiTransform kFollowOffset;
    char followData[0x14];
    NiPointer<TESObjectREFR> spDroppedRefr;
    NiPoint3 MovementDirection;
    NiPoint3 Velocity;
    NiPointer<NiLight> spLight;
    NiPointer<ActorCause> spActorCause;
    BSPointerHandle<TESObjectREFR> hShooter;
    BSPointerHandle<TESObjectREFR> hDesiredTarget;
    char soundHandles[0x10];
    BGSExplosion* pExplosion;
    MagicItem* pSpell;
    MagicSystem::CastingSource eCastingSource;
    EffectSetting* pAVEffect;
    char projectileArt[0x18];
    BSMagicShaderParticles* pParticles;
    char targetLimb[0x10];
    NiAVObject* pClonePoolKey;
    float fPower;
    float fSpeedMult;
    float fRange;
    float fAge;
    float fDamage;
    float fAlpha;
    float fExplosionTimer;
    float fBlinkTimer;
    BGSObjectInstanceT<TESObjectWEAP> WeaponSource;
    TESAmmo* pAmmoSource;
    char equipIndex[4];
    float fDistanceMoved;
    float fMovementDelta;
    float fScale;
    uint64_t uiFlags;
};

// src: PC_PDB_2019 0x140fce030
void Projectile::Revert(BGSLoadFormBuffer* apLoadGameBuffer)
{
    MemoryContextScope context(0x6a);

    TESObjectREFR::Revert(apLoadGameBuffer);
    RemoveImpacts();

    fPower = 1.0f;
    fSpeedMult = 1.0f;
    fRange = 0.0f;
    fAlpha = 1.0f;
    uiFlags = 0;
    fAge = 0.0f;
    fDamage = 0.0f;
    fDistanceMoved = 0.0f;
    Velocity.x = NiPoint3_ZERO.x;
    Velocity.y = NiPoint3_ZERO.y;
    Velocity.z = NiPoint3_ZERO.z;
    Assign(MovementDirection, Velocity);

    WeaponSource = BGSObjectInstanceT<TESObjectWEAP>(nullptr, nullptr);
    pAmmoSource = nullptr;
    hShooter = BSUntypedPointerHandle_21_5_hNull;
    hDesiredTarget = BSUntypedPointerHandle_21_5_hNull;
    spLight.Reset();
    spActorCause.Reset();

    fExplosionTimer = FLT_MAX;
    fBlinkTimer = 0.0f;
    kFollowOffset.MakeIdentity();

    pSpell = nullptr;
    eCastingSource = MagicSystem::kOther;
    pExplosion = nullptr;
    pAVEffect = nullptr;
    if (pParticles)
    {
        delete pParticles;
        pParticles = nullptr;
    }

    fScale = 1.0f;
    spDroppedRefr.Reset();
    pClonePoolKey = nullptr;
}
}   // namespace ns_Projectile_Revert

// @f4 0x140fcef60  game/ai/combat/Projectile.cpp:4567
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_Projectile_PickSceneGraph_NiPoint3 {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
extern const hkSimdFloat32 g_vectorfConstants_34_m128_f32_0;
struct hknpCollisionResult {
  struct BodyInfo {
    hknpBodyId m_bodyId;
    hknpMaterialId m_shapeMaterialId;
    hkPadSpu<unsigned> m_shapeKey;
    hkPadSpu<unsigned> m_shapeCollisionFilterInfo;
    hkPadSpu<hkUlong> m_shapeUserData;
    void reset() { m_bodyId = m_bodyId.invalid(); m_shapeKey = ~0u; m_shapeMaterialId = m_shapeMaterialId.invalid(); m_shapeCollisionFilterInfo = 0; m_shapeUserData = 0; }
    BodyInfo() {}
  };
  hkVector4f m_position;
  hkVector4f m_normal;
  hkPadSpu<float> m_fraction;
  BodyInfo m_queryBodyInfo;
  BodyInfo m_hitBodyInfo;
  unsigned m_queryType;
  hkPadSpu<unsigned> m_hitResult;
  hknpCollisionResult() { m_queryType = 0; m_position.setZero(); m_normal.setZero(); m_hitResult = 0; m_fraction = 3.40282e38f; m_queryBodyInfo.m_bodyId = hknpBodyId::invalid(); m_queryBodyInfo.m_shapeKey = ~0u; m_queryBodyInfo.m_shapeMaterialId = hknpMaterialId::invalid(); m_queryBodyInfo.m_shapeCollisionFilterInfo = 0; m_queryBodyInfo.m_shapeUserData = 0; m_hitBodyInfo.m_bodyId = hknpBodyId::invalid(); m_hitBodyInfo.m_shapeKey = ~0u; m_hitBodyInfo.m_shapeMaterialId = hknpMaterialId::invalid(); m_hitBodyInfo.m_shapeCollisionFilterInfo = 0; m_hitBodyInfo.m_shapeUserData = 0;  }
};

class hknpCollisionQueryCollector : public hkBaseObject {
public:
  hknpCollisionQueryCollector() : m_hints(0) {}
  int m_hints;
  hkSimdFloat32 m_earlyOutThreshold;
  virtual void reset() = 0;
};
class hknpAllHitsCollector : public hknpCollisionQueryCollector {
public:
  hkInplaceArray<hknpCollisionResult, 10> m_hits;

  ~hknpAllHitsCollector() { reset(); }
  void reset() {
    m_hits.clear();
    m_earlyOutThreshold = g_vectorfConstants_34_m128_f32_0;
  }
};

struct hknpRayCastQueryResult : public hknpCollisionResult {};
class bhkPickData {
public:
  struct RayQueryStorage {
    hkVector4f query[6];
  };
  RayQueryStorage npCastQuery;
  hknpRayCastQueryResult npResult;
  hkRefPtr<hkReferencedObject> spCastWorld;
  unsigned __int64 CustomCollideLayers;
  hknpCollisionQueryCollector *pnpCollector;
  unsigned eCollectorType;
  bool IncrementPickTime, AllowFailedPicks, bPickFailed;
  bhkPickData(CFilter, const NiPoint3 &, const NiPoint3 &);
  void SortAllCollectorHits();
  float GetHitFraction(const hknpRayCastQueryResult &) const;
};
struct PickVisitor {
  bool *ignoreHead;
  bhkPickData *pickData;
  bool *finished;
};
extern void BSVisit_TraverseScenegraphNPCollision_lambda_3951ba7e(NiAVObject *, PickVisitor *);
class hknpMaterial {
public:
  char materialHeader[20];
  unsigned flags;
};
class bhkPhysicsSystem;
extern const hknpMaterial &bhkPhysicsSystem_GetBodyCinfo(const bhkPhysicsSystem *, unsigned);
struct bhkNPCollisionObject {
  char objectState[16];
  NiAVObject *sceneObject;
  void *shape;
  bhkPhysicsSystem *system;
  unsigned bodyIndex;
};
class Projectile {
public:
  static NiAVObject *PickSceneGraph(NiAVObject *, const NiPoint3 &,
                                    const NiPoint3 &, float &, bool);
};
// src: PC_PDB_2019 0x140fcef60
NiAVObject *Projectile::PickSceneGraph(NiAVObject *apObject,
                                       const NiPoint3 &arPickFrom,
                                       const NiPoint3 &arDirection,
                                       float &arfPickLength,
                                       bool abIgnoreHead) {
  NiAVObject *result = 0;
  NiPoint3 to = arPickFrom + arDirection * arfPickLength;
  CFilter filter = {0};
  bhkPickData pickData(filter, arPickFrom, to);
  hknpAllHitsCollector collector;
  collector.reset();
  pickData.pnpCollector = &collector;
  pickData.eCollectorType = 0;
  {
    bool ignoreHead = abIgnoreHead;
    bool finished = false;
    PickVisitor visitor = {&ignoreHead, &pickData, &finished};
    BSVisit_TraverseScenegraphNPCollision_lambda_3951ba7e(apObject, &visitor);
  }
  pickData.SortAllCollectorHits();
  for (int i = 0; i < collector.m_hits.getSize() && !result; ++i) {
    bhkNPCollisionObject *object =
        reinterpret_cast<bhkNPCollisionObject *>(static_cast<hkUlong>(
            collector.m_hits[i].m_queryBodyInfo.m_shapeUserData));
    if (object && object->system &&
        (bhkPhysicsSystem_GetBodyCinfo(object->system, object->bodyIndex).flags & 127) != 5) {
      result = object->sceneObject;
      arfPickLength *= pickData.GetHitFraction(
          reinterpret_cast<const hknpRayCastQueryResult &>(
              collector.m_hits[i]));
    }
  }
  return result;
}
}   // namespace ns_Projectile_PickSceneGraph_NiPoint3
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x140fcf690  game/ai/combat/Projectile.cpp:4019
namespace ns_Projectile_GetMineReactsToTarget {

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    // An empty handle; with a constructor of its own the handle is returned through memory, as the game does.
    BSPointerHandle() {}
    // src: reasoned name (the same handle seen as a handle of a related class)
    template <class U>
    explicit BSPointerHandle(const BSPointerHandle<U, Handle>& arHandle) : m_handle(arHandle.m_handle) {}

    template <class U>
    bool operator==(const BSPointerHandle<U, Handle>& arHandle) const
    {
        return m_handle.m_handle == arHandle.m_handle.m_handle;
    }
    template <class U>
    bool operator!=(const BSPointerHandle<U, Handle>& arHandle) const
    {
        return m_handle.m_handle != arHandle.m_handle.m_handle;
    }

    Handle m_handle;
};

// src: RTTI (BSHandleRefObject; its NiRefObject base, which owns the virtual functions and the count, is folded in)
// src: modding-community layout (DeleteThis in virtual slot 1, the count at 08)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    // src: reasoned name (the number of references, held in the low 10 bits of the count)
    uint32_t QRefCount() const { return m_uiRefCount & 0x3ff; }

    // src: reasoned name (drops one reference; the low 10 bits of the count hold the references)
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long m_uiRefCount;          // 08
};


// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20, then the base sub-objects listed below)
// src: modding-community layout (its own virtual functions fill slots 4a to c5 of the primary virtual table;
// only IsDead in slot c0 is used here, the others carry their slot numbers)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    virtual void Virtual4a(); virtual void Virtual4b(); virtual void Virtual4c(); virtual void Virtual4d();
    virtual void Virtual4e(); virtual void Virtual4f(); virtual void Virtual50(); virtual void Virtual51();
    virtual void Virtual52(); virtual void Virtual53(); virtual void Virtual54(); virtual void Virtual55();
    virtual void Virtual56(); virtual void Virtual57(); virtual void Virtual58(); virtual void Virtual59();
    virtual void Virtual5a(); virtual void Virtual5b(); virtual void Virtual5c(); virtual void Virtual5d();
    virtual void Virtual5e(); virtual void Virtual5f(); virtual void Virtual60(); virtual void Virtual61();
    virtual void Virtual62(); virtual void Virtual63(); virtual void Virtual64(); virtual void Virtual65();
    virtual void Virtual66(); virtual void Virtual67(); virtual void Virtual68(); virtual void Virtual69();
    virtual void Virtual6a(); virtual void Virtual6b(); virtual void Virtual6c(); virtual void Virtual6d();
    virtual void Virtual6e(); virtual void Virtual6f(); virtual void Virtual70(); virtual void Virtual71();
    virtual void Virtual72(); virtual void Virtual73(); virtual void Virtual74(); virtual void Virtual75();
    virtual void Virtual76(); virtual void Virtual77(); virtual void Virtual78(); virtual void Virtual79();
    virtual void Virtual7a(); virtual void Virtual7b(); virtual void Virtual7c(); virtual void Virtual7d();
    virtual void Virtual7e(); virtual void Virtual7f(); virtual void Virtual80(); virtual void Virtual81();
    virtual void Virtual82(); virtual void Virtual83(); virtual void Virtual84(); virtual void Virtual85();
    virtual void Virtual86(); virtual void Virtual87(); virtual void Virtual88(); virtual void Virtual89();
    virtual void Virtual8a(); virtual void Virtual8b(); virtual void Virtual8c(); virtual void Virtual8d();
    virtual void Virtual8e(); virtual void Virtual8f(); virtual void Virtual90(); virtual void Virtual91();
    virtual void Virtual92(); virtual void Virtual93(); virtual void Virtual94(); virtual void Virtual95();
    virtual void Virtual96(); virtual void Virtual97(); virtual void Virtual98(); virtual void Virtual99();
    virtual void Virtual9a(); virtual void Virtual9b(); virtual void Virtual9c(); virtual void Virtual9d();
    virtual void Virtual9e(); virtual void Virtual9f(); virtual void Virtuala0(); virtual void Virtuala1();
    virtual void Virtuala2(); virtual void Virtuala3(); virtual void Virtuala4(); virtual void Virtuala5();
    virtual void Virtuala6(); virtual void Virtuala7(); virtual void Virtuala8(); virtual void Virtuala9();
    virtual void Virtualaa(); virtual void Virtualab(); virtual void Virtualac(); virtual void Virtualad();
    virtual void Virtualae(); virtual void Virtualaf(); virtual void Virtualb0(); virtual void Virtualb1();
    virtual void Virtualb2(); virtual void Virtualb3(); virtual void Virtualb4(); virtual void Virtualb5();
    virtual void Virtualb6(); virtual void Virtualb7(); virtual void Virtualb8(); virtual void Virtualb9();
    virtual void Virtualba(); virtual void Virtualbb(); virtual void Virtualbc(); virtual void Virtualbd();
    virtual void Virtualbe(); virtual void Virtualbf();
    // src: PC_PDB_2019 0x14040f520 (slot c0)
    virtual bool IsDead(bool abNotEssential) const;
    virtual void Virtualc1(); virtual void Virtualc2(); virtual void Virtualc3(); virtual void Virtualc4();
    virtual void Virtualc5();

    // src: RTTI (further base sub-objects, each one virtual table pointer)
    void* activeGraphIfInactiveEventSink;   // 30  BSTEventSink<BSActiveGraphIfInactiveEvent>
    void* animationGraphEventSink;          // 38  BSTEventSink<BSAnimationGraphEvent>
    void* inventoryListEventSink;           // 40  BSTEventSink<BGSInventoryListEvent::Event>
    void* animationGraphManagerHolder;      // 48  IAnimationGraphManagerHolder
    void* keywordFormBase;                  // 50  IKeywordFormBase
    void* actorValueOwner;                  // 58  ActorValueOwner
    // src: RTTI (BSTEventSource<ActorValueEvents::ActorValueChangedEvent> base sub-object, 60 to b8)
    uint64_t unk60;                         // 60
    uint64_t pSinksA_pBuffer;                         // 68
    uint64_t unk70;                         // 70
    uint64_t unk78;                         // 78
    uint64_t pPendingRegistersA_pBuffer;                         // 80
    uint64_t unk88;                         // 88
    uint64_t unk90;                         // 90
    uint64_t pPendingUnregistersA_pBuffer;                         // 98
    uint64_t unka0;                         // a0
    uint64_t unka8;                         // a8
    uint64_t unkb0;                         // b0
    // src: modding-community layout (the parent cell, then a 16-byte rotation and a 16-byte position)
    TESObjectCELL* parentCell;              // b8
    uint64_t unkc0;                         // c0
    uint64_t unkc8;                         // c8
    uint64_t unkd0;                         // d0
    uint64_t unkd8;                         // d8
    // src: PC_PDB_2019 (TESObjectREFR is 0x110 bytes)
    uint64_t data_pObjectReference;                         // e0
    uint64_t unke8;                         // e8
    uint64_t pLoadedData;                         // f0
    uint64_t pInventoryList;                         // f8
    uint64_t spExtraList_pPtr;                        // 100
    uint64_t unk108;                        // 108
};

// src: PC_PDB_2019 (FIGHT_REACTION)
enum FIGHT_REACTION
{
    FIGHT_REACTION_NEUTRAL = 0,
    FIGHT_REACTION_ENEMY = 1,
    FIGHT_REACTION_ALLY = 2,
    FIGHT_REACTION_FRIEND = 3
};

// src: RTTI (Actor: its TESObjectREFR base is at 0; its own members are not used here)
class Actor : public TESObjectREFR
{
public:
    // src: PC_PDB_2019 0x140da3a30
    int GetFactionRank(const TESFaction* apFaction, bool abIsPlayer) const;
    // src: PC_PDB_2019 0x140da2fb0
    FIGHT_REACTION GetFactionFightReaction(Actor* apOther);
    // src: PC_PDB_2019 0x140da2610
    BSPointerHandle<Actor> GetCommandingActor() const;
};

// src: RTTI (Projectile: its TESObjectREFR base is at 0)
// src: PC_PDB_2019 (Projectile: the handle of the shooter at 1a8)
class Projectile : public TESObjectREFR
{
public:
    bool GetMineReactsToTarget(Actor* apTarget, Actor* apShooterActor, TESFaction* apOwnerFaction);

    // src: reasoned name (the handle of the reference that fired the projectile, handed out as a copy)
    BSPointerHandle<TESObjectREFR> GetShooterHandle() const { return hShooter; }

    uint64_t ImpactsA_pBuffer;                        // 110
    uint64_t unk118;                        // 118
    uint64_t unk120;                        // 120
    uint64_t unk128;                        // 128
    uint64_t unk130;                        // 130
    uint64_t unk138;                        // 138
    uint64_t unk140;                        // 140
    uint64_t unk148;                        // 148
    uint64_t unk150;                        // 150
    uint64_t unk158;                        // 158
    uint64_t unk160;                        // 160
    uint64_t unk168;                        // 168
    uint64_t spCollisionObject_m_pObject;                        // 170
    uint64_t spDroppedRefr_m_pObject;                        // 178
    uint64_t unk180;                        // 180
    uint64_t unk188;                        // 188
    uint64_t unk190;                        // 190
    uint64_t spLight_m_pObject;                        // 198
    uint64_t spActorCause_m_pObject;                        // 1a0
    BSPointerHandle<TESObjectREFR> hShooter;        // 1a8
};

// src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
// Holds the pointer only: the reference it stands for is dropped by BSScopedHandleRef below.
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x1400229c0 (for Actor)
    // Makes a handle for the object, registering it with the handle manager when it has none yet.
    static BSPointerHandle<T> CreateHandle(T* apObject);
    // src: PC_PDB_2019 0x14000ac90
    // Looks the object up by handle. The pointer comes back holding one reference.
    static bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer);
};

// src: reasoned name (the null handle)
extern BSPointerHandle<TESObjectREFR> BSUntypedPointerHandle_21_5_hNull;

// src: reasoned name (a test switch: above zero, a mine also reacts to the reference that placed it)
extern int iProjectileMineShooterCanTrigger_uValue_str;

// src: reasoned name (looks a reference up by its handle; the pointer comes back holding one reference)
inline NiPointer<TESObjectREFR> LookupRefByHandle(const BSPointerHandle<TESObjectREFR>& handle)
{
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(handle, spref);
    return spref;
}

// src: reasoned name (takes over the reference a handle lookup added and drops it when it goes out of scope)
template <class T>
class BSScopedHandleRef : public NiPointer<T>
{
public:
    explicit BSScopedHandleRef(const NiPointer<T>& arPointer) : NiPointer<T>(arPointer) {}
    ~BSScopedHandleRef()
    {
        if (this->m_pObject)
            this->m_pObject->DecRefCount();
    }

private:
    BSScopedHandleRef(const BSScopedHandleRef&);
    BSScopedHandleRef& operator=(const BSScopedHandleRef&);
};

// src: reasoned name (the handle of an actor; an actor nobody holds yet gets the null handle)
inline BSPointerHandle<Actor> GetActorHandle(Actor* apActor)
{
    if (apActor && apActor->QRefCount() == 0)
        return BSPointerHandle<Actor>(BSUntypedPointerHandle_21_5_hNull);
    return BSPointerHandleManagerInterface<Actor, HandleManager>::CreateHandle(apActor);
}

// src: reasoned name (the reaction is neither ally nor friend)
inline bool IsUnfriendly(FIGHT_REACTION aeReaction)
{
    return aeReaction == FIGHT_REACTION_NEUTRAL || aeReaction == FIGHT_REACTION_ENEMY;
}

// src: PC_PDB_2019 0x140fcf690
bool Projectile::GetMineReactsToTarget(Actor* apTarget, Actor* apShooterActor, TESFaction* apOwnerFaction)
{
    // Q14: the test switch is read into a local first; reading the global where it is tested compiles to
    // different code (the read moves after the lookup and the saved registers change).
    int iDebugSetting = iProjectileMineShooterCanTrigger_uValue_str;
    bool bReacts = false;
    if (apTarget) {
        // Look the shooter up by its handle; the holder drops the reference at the end of the block.
        // Q14: the handle is handed over as a copy from the getter; passing the member itself compiles to
        // different code.
        BSScopedHandleRef<TESObjectREFR> spshooter(LookupRefByHandle(GetShooterHandle()));
        // The mine reacts to a living target other than its shooter, that is not in the owner's faction and that
        // the shooter is not allied or friendly with.
        // Q14: the reaction is tested through a helper comparing it with neutral and enemy; a plain
        // less-than-ally compare compiles to a signed compare where the game has an unsigned one.
        if ((iDebugSetting > 0 || apTarget != spshooter) && !apTarget->IsDead(false)
            && !(apOwnerFaction && apTarget->GetFactionRank(apOwnerFaction, true) > -1)
            && (!apShooterActor || IsUnfriendly(apShooterActor->GetFactionFightReaction(apTarget))))
            bReacts = true;

        // It does not react to a target commanded by the shooter.
        // Q14: the result is assigned once and returned at the end; returning it from inside the block gives the
        // early exit an epilogue of its own.
        BSPointerHandle<Actor> htargetCommander = apTarget->GetCommandingActor();
        bReacts = bReacts && (htargetCommander == BSUntypedPointerHandle_21_5_hNull || htargetCommander != GetActorHandle(apShooterActor));
    }
    return bReacts;
}
}   // namespace ns_Projectile_GetMineReactsToTarget

// @f4 0x140fcf860  game/ai/combat/Projectile.cpp:2633
namespace ns_Projectile_RunTargetPick {
extern const hkSimdFloat32 g_vectorfConstants_34_m128_f32_0;
struct hknpCollisionResult {
  struct BodyInfo {
    hkHandle<unsigned, 0x7fffffff, struct BodyTag> m_bodyId;
    hkHandle<unsigned short, 0xffff, struct MaterialTag> m_shapeMaterialId;
    hkPadSpu<unsigned> m_shapeKey;
    hkPadSpu<unsigned> m_shapeCollisionFilterInfo;
    hkPadSpu<hkUlong> m_shapeUserData;
  };
  hkVector4f m_position;
  hkVector4f m_normal;
  hkPadSpu<float> m_fraction;
  BodyInfo m_queryBodyInfo;
  BodyInfo m_hitBodyInfo;
  unsigned m_queryType;
  hkPadSpu<unsigned> m_hitResult;
  hknpCollisionResult() { reset(); }
  void reset() {
    m_queryType = 0;
    m_position.setZero();
    m_normal.setZero();
    m_fraction = 3.40282e38f;
    m_queryBodyInfo.m_bodyId = m_queryBodyInfo.m_bodyId.invalid();
    m_queryBodyInfo.m_shapeKey = ~0u;
    m_queryBodyInfo.m_shapeMaterialId = m_queryBodyInfo.m_shapeMaterialId.invalid();
    m_queryBodyInfo.m_shapeCollisionFilterInfo = 0;
    m_queryBodyInfo.m_shapeUserData = 0;
    m_hitBodyInfo.m_bodyId = m_hitBodyInfo.m_bodyId.invalid();
    m_hitBodyInfo.m_shapeKey = ~0u;
    m_hitBodyInfo.m_shapeMaterialId = m_hitBodyInfo.m_shapeMaterialId.invalid();
    m_hitBodyInfo.m_shapeCollisionFilterInfo = 0;
    m_hitBodyInfo.m_shapeUserData = 0;
    m_hitResult = 0;
  }
};

class hknpCollisionQueryCollector : public hkBaseObject {
public:
  hknpCollisionQueryCollector() : m_hints(0) {}
  virtual void reset() = 0;
  virtual void addHit(const hknpCollisionResult &) = 0;
  virtual bool hasHit() const = 0;
  virtual int getNumHits() const = 0;
  virtual const hknpCollisionResult *getHits() const = 0;
  unsigned m_hints;
  hkSimdFloat32 m_earlyOutThreshold;
};
class hknpAllHitsCollector : public hknpCollisionQueryCollector {
public:
  void addHit(const hknpCollisionResult &);
  bool hasHit() const;
  int getNumHits() const;
  const hknpCollisionResult *getHits() const;
  hkInplaceArray<hknpCollisionResult, 10> m_hits;

  __forceinline hknpAllHitsCollector() { reset(); }
  ~hknpAllHitsCollector() { reset(); }
  void reset() {
    m_hits.clear();
    m_earlyOutThreshold = g_vectorfConstants_34_m128_f32_0;
  }
};

class CFilter {
public:
  unsigned value;
  CFilter() : value(0) {}
};
class bhkPickData {
public:
  hkVector4f npCastQuery[6];
  hknpCollisionResult npResult;
  hkRefPtr<hkReferencedObject> spCastWorld;
  unsigned __int64 CustomCollideLayers;
  hknpCollisionQueryCollector *pnpCollector;
  unsigned eCollectorType;
  bool IncrementPickTime, AllowFailedPicks, bPickFailed;
  bhkPickData(CFilter filter, const NiPoint3 &origin, const NiPoint3 &dir, float length);
};
class bhkWorld;
class TESObjectREFR {
public:
  virtual ~TESObjectREFR();
  char referenceState[176];
  TESObjectCELL *parentCell;
  TESObjectCELL *GetParentCell() const { return parentCell; }
};
class Projectile : public TESObjectREFR {
public:
  virtual bool RunTargetPick();
};
extern TESObjectREFR *pPlayer_2;
extern const __m128 DirectX_g_XMInfinity;
extern bhkWorld *TESObjectCELL_GetbhkWorld(const TESObjectCELL *);
extern void Projectile_ComputeCastInfo(const Projectile *, const bhkWorld &, NiPoint3A &, NiPoint3A &, CFilter &);
extern bool bhkWorld_PickObject(bhkWorld *, bhkPickData &);
extern bool Projectile_ProcessTargetPick(bhkPickData &, Projectile *);
extern void Projectile_Kill(Projectile *);

// DirectXMath-style 3-component normalize that also returns the length
static __forceinline float UnitizeWithLength(NiPoint3A &arResult, const NiPoint3A &arVector) {
  __m128 v = _mm_load_ps(&arVector.x);
  __m128 vLengthSq = _mm_mul_ps(v, v);
  __m128 vTemp = _mm_shuffle_ps(vLengthSq, vLengthSq, 0x99);
  vLengthSq = _mm_add_ss(vLengthSq, vTemp);
  vTemp = _mm_shuffle_ps(vTemp, vTemp, 0x55);
  vLengthSq = _mm_add_ss(vLengthSq, vTemp);
  vLengthSq = _mm_shuffle_ps(vLengthSq, vLengthSq, 0);
  __m128 vLength = _mm_sqrt_ps(vLengthSq);
  __m128 vZeroMask = _mm_setzero_ps();
  vZeroMask = _mm_cmpneq_ps(vZeroMask, vLength);
  vLengthSq = DirectX_g_XMInfinity;
  vLengthSq = _mm_cmpneq_ps(vLengthSq, vLength);
  __m128 vResult = _mm_div_ps(v, vLength);
  vResult = _mm_and_ps(vResult, vZeroMask);
  vLength = _mm_and_ps(vLength, vLengthSq);
  vResult = _mm_and_ps(vResult, vLengthSq);
  _mm_store_ps(&arResult.x, vResult);
  return _mm_cvtss_f32(vLength);
}

// src: PC_PDB_2019 0x140fcf860
bool Projectile::RunTargetPick() {
  bool hit = false;
  if (parentCell) {
    bhkWorld *world = TESObjectCELL_GetbhkWorld(parentCell);
    if (world) {
      // NiPoint3A is 16-byte aligned; the kit header does not declare it yet
      __declspec(align(16)) NiPoint3A origin, dir;
      CFilter filter;
      Projectile_ComputeCastInfo(this, *world, origin, dir, filter);
      __declspec(align(16)) NiPoint3A direction;
      float klength = UnitizeWithLength(direction, dir);
      bhkPickData pd(filter, origin, direction, klength);
      hknpAllHitsCollector collector;
      pd.pnpCollector = &collector;
      pd.eCollectorType = 0;
      hit = bhkWorld_PickObject(TESObjectCELL_GetbhkWorld(pPlayer_2->GetParentCell()), pd);
      if (hit)
        hit = Projectile_ProcessTargetPick(pd, this);
      if (pd.bPickFailed)
        Projectile_Kill(this);
    }
  }
  return hit;
}
}   // namespace ns_Projectile_RunTargetPick

// @f4 0x140fd0850  game/ai/combat/Projectile.cpp:5368
namespace ns_Projectile_DetermineMagicCaster {
class MagicItem;

namespace MagicSystem
{
    // src: PC_PDB_2019 (MagicSystem::CastingSource)
    // which hand or source a spell is cast from; its values are not used here
    enum CastingSource
    {
    };
}

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};



// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20, then the base sub-objects listed below)
// src: modding-community layout (its own virtual functions fill slots 4a to c5 of the primary virtual table;
// none of them is used here, each carries its slot number)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    virtual void Virtual4a(); virtual void Virtual4b(); virtual void Virtual4c(); virtual void Virtual4d();
    virtual void Virtual4e(); virtual void Virtual4f(); virtual void Virtual50(); virtual void Virtual51();
    virtual void Virtual52(); virtual void Virtual53(); virtual void Virtual54(); virtual void Virtual55();
    virtual void Virtual56(); virtual void Virtual57(); virtual void Virtual58(); virtual void Virtual59();
    virtual void Virtual5a(); virtual void Virtual5b(); virtual void Virtual5c(); virtual void Virtual5d();
    virtual void Virtual5e(); virtual void Virtual5f(); virtual void Virtual60(); virtual void Virtual61();
    virtual void Virtual62(); virtual void Virtual63(); virtual void Virtual64(); virtual void Virtual65();
    virtual void Virtual66(); virtual void Virtual67(); virtual void Virtual68(); virtual void Virtual69();
    virtual void Virtual6a(); virtual void Virtual6b(); virtual void Virtual6c(); virtual void Virtual6d();
    virtual void Virtual6e(); virtual void Virtual6f(); virtual void Virtual70(); virtual void Virtual71();
    virtual void Virtual72(); virtual void Virtual73(); virtual void Virtual74(); virtual void Virtual75();
    virtual void Virtual76(); virtual void Virtual77(); virtual void Virtual78(); virtual void Virtual79();
    virtual void Virtual7a(); virtual void Virtual7b();
    // src: PC_PDB_2019 0x140401f90 (slot 7c)
    virtual MagicCaster* GetMagicCaster(MagicSystem::CastingSource aeSource);
    virtual void Virtual7d();
    virtual void Virtual7e(); virtual void Virtual7f(); virtual void Virtual80(); virtual void Virtual81();
    virtual void Virtual82(); virtual void Virtual83(); virtual void Virtual84(); virtual void Virtual85();
    virtual void Virtual86(); virtual void Virtual87(); virtual void Virtual88(); virtual void Virtual89();
    virtual void Virtual8a(); virtual void Virtual8b(); virtual void Virtual8c(); virtual void Virtual8d();
    virtual void Virtual8e(); virtual void Virtual8f(); virtual void Virtual90(); virtual void Virtual91();
    virtual void Virtual92(); virtual void Virtual93(); virtual void Virtual94(); virtual void Virtual95();
    virtual void Virtual96(); virtual void Virtual97(); virtual void Virtual98(); virtual void Virtual99();
    virtual void Virtual9a(); virtual void Virtual9b(); virtual void Virtual9c(); virtual void Virtual9d();
    virtual void Virtual9e(); virtual void Virtual9f(); virtual void Virtuala0(); virtual void Virtuala1();
    virtual void Virtuala2(); virtual void Virtuala3(); virtual void Virtuala4(); virtual void Virtuala5();
    virtual void Virtuala6(); virtual void Virtuala7(); virtual void Virtuala8(); virtual void Virtuala9();
    virtual void Virtualaa(); virtual void Virtualab(); virtual void Virtualac(); virtual void Virtualad();
    virtual void Virtualae(); virtual void Virtualaf(); virtual void Virtualb0(); virtual void Virtualb1();
    virtual void Virtualb2(); virtual void Virtualb3(); virtual void Virtualb4(); virtual void Virtualb5();
    virtual void Virtualb6(); virtual void Virtualb7(); virtual void Virtualb8(); virtual void Virtualb9();
    virtual void Virtualba(); virtual void Virtualbb(); virtual void Virtualbc(); virtual void Virtualbd();
    virtual void Virtualbe(); virtual void Virtualbf(); virtual void Virtualc0(); virtual void Virtualc1();
    virtual void Virtualc2(); virtual void Virtualc3(); virtual void Virtualc4(); virtual void Virtualc5();

    // src: RTTI (further base sub-objects, each one virtual table pointer)
    void* activeGraphIfInactiveEventSink;   // 30  BSTEventSink<BSActiveGraphIfInactiveEvent>
    void* animationGraphEventSink;          // 38  BSTEventSink<BSAnimationGraphEvent>
    void* inventoryListEventSink;           // 40  BSTEventSink<BGSInventoryListEvent::Event>
    void* animationGraphManagerHolder;      // 48  IAnimationGraphManagerHolder
    void* keywordFormBase;                  // 50  IKeywordFormBase
    void* actorValueOwner;                  // 58  ActorValueOwner
    // src: RTTI (BSTEventSource<ActorValueEvents::ActorValueChangedEvent> base sub-object, 60 to b8)
    uint64_t unk60;                         // 60
    uint64_t pSinksA_pBuffer;                         // 68
    uint64_t unk70;                         // 70
    uint64_t unk78;                         // 78
    uint64_t pPendingRegistersA_pBuffer;                         // 80
    uint64_t unk88;                         // 88
    uint64_t unk90;                         // 90
    uint64_t pPendingUnregistersA_pBuffer;                         // 98
    uint64_t unka0;                         // a0
    uint64_t unka8;                         // a8
    uint64_t unkb0;                         // b0
    // src: modding-community layout (the parent cell, then a 16-byte rotation and a 16-byte position)
    TESObjectCELL* parentCell;              // b8
    uint64_t unkc0;                         // c0
    uint64_t unkc8;                         // c8
    uint64_t unkd0;                         // d0
    uint64_t unkd8;                         // d8
    // src: PC_PDB_2019 (TESObjectREFR is 0x110 bytes)
    uint64_t data_pObjectReference;                         // e0
    uint64_t unke8;                         // e8
    uint64_t pLoadedData;                         // f0
    uint64_t pInventoryList;                         // f8
    uint64_t spExtraList_pPtr;                        // 100
    uint64_t unk108;                        // 108
};

// src: RTTI (Projectile: its TESObjectREFR base is at 0)
// src: PC_PDB_2019 (Projectile: the handle of the shooter at 1a8, the spell at 1c8, the casting source at 1d0)
class BGSExplosion;
class Projectile : public TESObjectREFR
{
public:
    MagicCaster* DetermineMagicCaster() const;

    // src: reasoned name (the handle of the reference that fired the projectile, handed out as a copy)
    BSPointerHandle<TESObjectREFR> GetShooterHandle() const { return hShooter; }

    uint64_t ImpactsA_pBuffer;                        // 110
    uint64_t unk118;                        // 118
    uint64_t unk120;                        // 120
    uint64_t unk128;                        // 128
    uint64_t unk130;                        // 130
    uint64_t unk138;                        // 138
    uint64_t unk140;                        // 140
    uint64_t unk148;                        // 148
    uint64_t unk150;                        // 150
    uint64_t unk158;                        // 158
    uint64_t unk160;                        // 160
    uint64_t unk168;                        // 168
    uint64_t spCollisionObject_m_pObject;                        // 170
    uint64_t spDroppedRefr_m_pObject;                        // 178
    uint64_t unk180;                        // 180
    uint64_t unk188;                        // 188
    uint64_t unk190;                        // 190
    uint64_t spLight_m_pObject;                        // 198
    uint64_t spActorCause_m_pObject;                        // 1a0
    BSPointerHandle<TESObjectREFR> hShooter;        // 1a8
    BSPointerHandle<TESObjectREFR> hDesiredTarget;  // 1ac
    uint64_t hSndHandle;                    // 1b0
    uint64_t hSndCountdown;                 // 1b8
    BGSExplosion* pExplosion;                       // 1c0
    MagicItem* pSpell;                      // 1c8
    MagicSystem::CastingSource eCastingSource;      // 1d0
};

// src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
// Holds the pointer only: the reference it stands for is dropped by BSScopedHandleRef below.
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& pointer);   // src: PC_PDB_2019 0x14000ac90
};

// src: reasoned name (looks a reference up by handle; a pointer that is not null carries one added reference)
inline NiPointer<TESObjectREFR> LookupRefByHandle(const BSPointerHandle<TESObjectREFR>& handle)
{
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(handle, spref);
    return spref;
}

// src: reasoned name (takes over the reference a handle lookup added and drops it when it goes out of scope)
template <class T>
class BSScopedHandleRef : public NiPointer<T>
{
public:
    explicit BSScopedHandleRef(const NiPointer<T>& arPointer) : NiPointer<T>(arPointer) {}
    ~BSScopedHandleRef()
    {
        if (this->m_pObject)
            this->m_pObject->DecRefCount();
    }

private:
    BSScopedHandleRef(const BSScopedHandleRef&);
    BSScopedHandleRef& operator=(const BSScopedHandleRef&);
};

// src: PC_PDB_2019 0x140fd0850
MagicCaster* Projectile::DetermineMagicCaster() const
{
    // Only a projectile cast as a spell has a caster: the shooter's caster for the projectile's casting source.
    // Q14: the answer goes through a local set in the branch; returning it from inside the branch compiles to
    // different code (the saved register is stored at the top and the two empty exits share one block).
    MagicCaster* pCaster = 0;
    if (pSpell) {
        // Q14: the looked-up pointer is copied into a second holder that owns the release; a single holder with a
        // destructor compiles to different code. The handle is handed over as a copy from the getter; passing the
        // member itself also compiles to different code.
        BSScopedHandleRef<TESObjectREFR> spshooter(LookupRefByHandle(GetShooterHandle()));
        if (spshooter)
            pCaster = spshooter->GetMagicCaster(eCastingSource);
    }
    return pCaster;
}
}   // namespace ns_Projectile_DetermineMagicCaster

// @f4 0x140fd08f0  game/ai/combat/Projectile.cpp:4785
namespace ns_Projectile_SetPosition {

struct hknpBodyIdBaseDiscriminant;


struct hknpActivationBehavior
{
    enum Enum
    {
        MANUAL = 0,
        ACTIVATE = 1
    };
};

// stand-in for the Bethesda hknpWorld subclass
class hknpBSWorld
{
public:
    void setBodyPosition(hknpBodyId bodyId, const hkVector4f& position, hknpActivationBehavior::Enum activationBehavior = hknpActivationBehavior::ACTIVATE);

    void markForWrite();   // markForWrite
    void hknpBSWorld_markForRead();   // markForRead
    void unmarkForWrite();   // unmarkForWrite
    void unmarkForRead();   // unmarkForRead
};

extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;

// stand-in for the scoped hknpBSWorld access lock (same form as verified 0x141d993f0)
class bhkWorldLock
{
public:
    enum LockType
    {
        kRead = 0,
        kWrite = 1,
        kNone = 2
    };

    void Lock()
    {
        if (eType == kRead)
            pWorld->hknpBSWorld_markForRead();
        else
            pWorld->markForWrite();
    }

    bhkWorldLock(hknpBSWorld* apWorld, LockType aeType) : pWorld(apWorld), eType(aeType)
    {
        if (!bhkAutoWorldMark_UseEmptyMarks)
        {
            if (pWorld)
                Lock();
        }
        else
        {
            pWorld = 0;
            eType = kNone;
        }
    }

    ~bhkWorldLock()
    {
        if (pWorld)
        {
            if (eType == kRead)
                pWorld->unmarkForRead();
            else
                pWorld->unmarkForWrite();
        }
    }

    hknpBSWorld* pWorld;
    LockType eType;
};

class bhkNPCollisionObject
{
public:
    const hknpBody* GetBody() const;
    hknpBodyId GetBodyId() const;
    hknpBSWorld* AccessWorld() const;   // AccessWorld
};

extern float fBS2HkScaleSC_Projectile;   // havok world scale

class Projectile
{
public:
    void SetPosition(const NiPoint3& arLoc);

    hkUint8 pad000[0x170];
    NiPointer<bhkNPCollisionObject> spCollisionObject;   // 170
};


__forceinline void NiPoint3ToHkVector4(const NiPoint3& arPoint, hkVector4f& arVector)
{
    arVector(0) = fBS2HkScaleSC_Projectile * arPoint.x;
    arVector(1) = fBS2HkScaleSC_Projectile * arPoint.y;
    arVector(2) = fBS2HkScaleSC_Projectile * arPoint.z;
    arVector(3) = 0.0f;
}

__forceinline hkVector4f NiPoint3ToHkVector4(const NiPoint3& arPoint)
{
    hkVector4f kVector;
    kVector(0) = fBS2HkScaleSC_Projectile * arPoint.x;
    kVector(1) = fBS2HkScaleSC_Projectile * arPoint.y;
    kVector(2) = fBS2HkScaleSC_Projectile * arPoint.z;
    kVector(3) = 0.0f;
    return kVector;
}

// src: PC_PDB_2019 0x140fd08f0
void Projectile::SetPosition(const NiPoint3& arLoc)
{
    if (spCollisionObject && spCollisionObject->GetBody())
    {
        hkVector4f transl;
        transl(0) = fBS2HkScaleSC_Projectile * arLoc.x;
        transl(1) = fBS2HkScaleSC_Projectile * arLoc.y;
        transl(2) = fBS2HkScaleSC_Projectile * arLoc.z;
        transl(3) = 0.0f;
        bhkWorldLock lock(spCollisionObject->AccessWorld(), bhkWorldLock::kWrite);
        spCollisionObject->AccessWorld()->setBodyPosition(spCollisionObject->GetBodyId(), transl);
    }
}
}   // namespace ns_Projectile_SetPosition

// @f4 0x140fd0e20  game/ai/combat/Projectile.cpp:4922
namespace ns_Projectile_GetFireNode {
class MagicItem;

namespace MagicSystem
{
    // src: PC_PDB_2019 (MagicSystem::CastingSource)
    // which hand or source a spell is cast from; its values are not used here
    enum CastingSource
    {
    };
}



// src: PC_PDB_2019 (TESObjectWEAP)
class TESObjectWEAP
{
public:
    // src: PC_PDB_2019 0x14034cf40
    NiAVObject* GetFireNode(NiAVObject* apRoot, NiAVObject* apWeaponRoot, bool abFirstPerson) const;
};

// src: PC_PDB_2019 (BGSObjectInstanceT<TESObjectWEAP>: the object, then its instance data)
struct BGSObjectInstanceWEAP
{
    TESObjectWEAP* pObject;
    void* spInstanceData;
};

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};


// src: PC_PDB_2019 (TESForm; 0x20 bytes)
// src: modding-community layout (the members; 4a virtual functions, none of them used here, each carries its
// slot number)
class TESForm
{
public:
    virtual ~TESForm();                     // 00
    virtual void GetFormComponentType(); virtual void InitializeDataComponent(); virtual void ClearDataComponent(); virtual void InitComponent();
    virtual void Virtual05(); virtual void Virtual06(); virtual void InitializeData(); virtual void ClearData();
    virtual void Load(); virtual void Virtual0a(); virtual void Virtual0b(); virtual void Virtual0c();
    virtual void Virtual0d(); virtual void Virtual0e(); virtual void Virtual0f(); virtual void CheckSaveGame();
    virtual void SaveGame(); virtual void LoadGame(); virtual void InitLoadGame(); virtual void FinishLoadGame();
    virtual void Revert(); virtual void InitItemImpl(); virtual void GetRevertFile(); virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType(); virtual void Virtual1a(); virtual void Virtual1b(); virtual void Virtual1c();
    virtual void Virtual1d(); virtual void Virtual1e(); virtual void Virtual1f(); virtual void GetDangerous();
    virtual void QHasCurrents(); virtual void GetObstacle(); virtual void QIsLODLandObject(); virtual void GetOnLocalMap();
    virtual void GetMustUpdate(); virtual void SetOnLocalMap(); virtual void GetIgnoredBySandbox(); virtual void SetDelete();
    virtual void SetAltered(); virtual void Virtual2a(); virtual void Virtual2b(); virtual void Virtual2c();
    virtual void Virtual2d(); virtual void Virtual2e(); virtual void Virtual2f(); virtual void IsMagicItem();
    virtual void IsWater(); virtual void Virtual32(); virtual void Virtual33(); virtual void GetRefCount();
    virtual void GetTextForParsedSubTag(); virtual void Copy(); virtual void BelongsInGroup(); virtual void CreateGroupData();
    virtual void GetFormEditorIDLength(); virtual void Virtual3a(); virtual void Virtual3b(); virtual void Virtual3c();
    virtual void Virtual3d(); virtual void Virtual3e(); virtual void Virtual3f(); virtual void Activate();
    virtual void SetFormID(); virtual void GetObjectTypeName(); virtual void QAvailableInGame(); virtual void GetObjectTemplate();
    virtual void GetPreviewTransform(); virtual void GetSoundTagComponent(); virtual void GetFilledSlots(); virtual void GetFilledSlotsImpl();
    virtual void GetDesirability();

    void* sourceFiles;          // 08  container of the files that define or change the form
    uint32_t formFlags;         // 10
    uint32_t formID;            // 14
    uint16_t inGameFormFlags;   // 18
    uint8_t formType;           // 1a
};

// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20, then the base sub-objects listed below)
// src: modding-community layout (its own virtual functions fill slots 4a to c5 of the primary virtual table;
// none of them is used here, each carries its slot number)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    virtual void Virtual4a(); virtual void Virtual4b(); virtual void Virtual4c(); virtual void Virtual4d();
    virtual void Virtual4e(); virtual void Virtual4f(); virtual void Virtual50(); virtual void Virtual51();
    virtual void Virtual52(); virtual void Virtual53(); virtual void Virtual54(); virtual void Virtual55();
    virtual void Virtual56(); virtual void Virtual57(); virtual void Virtual58(); virtual void Virtual59();
    virtual void Virtual5a(); virtual void Virtual5b(); virtual void Virtual5c(); virtual void Virtual5d();
    virtual void Virtual5e(); virtual void Virtual5f(); virtual void Virtual60(); virtual void Virtual61();
    virtual void Virtual62(); virtual void Virtual63(); virtual void Virtual64(); virtual void Virtual65();
    virtual void Virtual66(); virtual void Virtual67(); virtual void Virtual68(); virtual void Virtual69();
    virtual void Virtual6a(); virtual void Virtual6b(); virtual void Virtual6c(); virtual void Virtual6d();
    virtual void Virtual6e(); virtual void Virtual6f(); virtual void Virtual70(); virtual void Virtual71();
    virtual void Virtual72(); virtual void Virtual73(); virtual void Virtual74(); virtual void Virtual75();
    virtual void Virtual76(); virtual void Virtual77(); virtual void Virtual78(); virtual void Virtual79();
    virtual void Virtual7a(); virtual void Virtual7b();
    virtual void Virtual7c();
    virtual void Virtual7d();
    virtual void Virtual7e(); virtual void Virtual7f(); virtual void Virtual80(); virtual void Virtual81();
    virtual void Virtual82(); virtual void Virtual83(); virtual void Virtual84(); virtual void Virtual85();
    virtual void Virtual86(); virtual void Virtual87(); virtual void Virtual88(); virtual void Virtual89();
    virtual void Virtual8a(); virtual void Virtual8b();
    // src: PC_PDB_2019 0x140405e50 (slot 8c)
    virtual NiAVObject* Get3D() const;
    virtual void Virtual8d();
    virtual void Virtual8e(); virtual void Virtual8f(); virtual void Virtual90(); virtual void Virtual91();
    virtual void Virtual92(); virtual void Virtual93(); virtual void Virtual94(); virtual void Virtual95();
    virtual void Virtual96(); virtual void Virtual97(); virtual void Virtual98(); virtual void Virtual99();
    virtual void Virtual9a(); virtual void Virtual9b(); virtual void Virtual9c(); virtual void Virtual9d();
    virtual void Virtual9e(); virtual void Virtual9f(); virtual void Virtuala0(); virtual void Virtuala1();
    virtual void Virtuala2(); virtual void Virtuala3(); virtual void Virtuala4(); virtual void Virtuala5();
    virtual void Virtuala6(); virtual void Virtuala7(); virtual void Virtuala8(); virtual void Virtuala9();
    virtual void Virtualaa(); virtual void Virtualab(); virtual void Virtualac(); virtual void Virtualad();
    virtual void Virtualae(); virtual void Virtualaf(); virtual void Virtualb0(); virtual void Virtualb1();
    virtual void Virtualb2(); virtual void Virtualb3(); virtual void Virtualb4(); virtual void Virtualb5();
    virtual void Virtualb6(); virtual void Virtualb7(); virtual void Virtualb8(); virtual void Virtualb9();
    virtual void Virtualba(); virtual void Virtualbb(); virtual void Virtualbc(); virtual void Virtualbd();
    virtual void Virtualbe(); virtual void Virtualbf(); virtual void Virtualc0(); virtual void Virtualc1();
    virtual void Virtualc2(); virtual void Virtualc3(); virtual void Virtualc4(); virtual void Virtualc5();

    // src: RTTI (further base sub-objects, each one virtual table pointer)
    void* activeGraphIfInactiveEventSink;   // 30  BSTEventSink<BSActiveGraphIfInactiveEvent>
    void* animationGraphEventSink;          // 38  BSTEventSink<BSAnimationGraphEvent>
    void* inventoryListEventSink;           // 40  BSTEventSink<BGSInventoryListEvent::Event>
    void* animationGraphManagerHolder;      // 48  IAnimationGraphManagerHolder
    void* keywordFormBase;                  // 50  IKeywordFormBase
    void* actorValueOwner;                  // 58  ActorValueOwner
    // src: RTTI (BSTEventSource<ActorValueEvents::ActorValueChangedEvent> base sub-object, 60 to b8)
    uint64_t unk60;                         // 60
    uint64_t pSinksA_pBuffer;                         // 68
    uint64_t unk70;                         // 70
    uint64_t unk78;                         // 78
    uint64_t pPendingRegistersA_pBuffer;                         // 80
    uint64_t unk88;                         // 88
    uint64_t unk90;                         // 90
    uint64_t pPendingUnregistersA_pBuffer;                         // 98
    uint64_t unka0;                         // a0
    uint64_t unka8;                         // a8
    uint64_t unkb0;                         // b0
    // src: modding-community layout (the parent cell, then a 16-byte rotation and a 16-byte position)
    TESObjectCELL* parentCell;              // b8
    uint64_t unkc0;                         // c0
    uint64_t unkc8;                         // c8
    uint64_t unkd0;                         // d0
    uint64_t unkd8;                         // d8
    // src: PC_PDB_2019 (TESObjectREFR is 0x110 bytes)
    uint64_t data_pObjectReference;                         // e0
    uint64_t unke8;                         // e8
    uint64_t pLoadedData;                         // f0
    uint64_t pInventoryList;                         // f8
    uint64_t spExtraList_pPtr;                        // 100
    uint64_t unk108;                        // 108
};

// src: RTTI (Projectile: its TESObjectREFR base is at 0)
// src: PC_PDB_2019 (Projectile: the handle of the shooter at 1a8, the spell at 1c8, the casting source at 1d0)
class Projectile : public TESObjectREFR
{
public:
    // src: PC_PDB_2019 0x140fd0850
    MagicCaster* DetermineMagicCaster() const;
    NiAVObject* GetFireNode() const;

    // src: reasoned name (the handle of the reference that fired the projectile, handed out as a copy)
    BSPointerHandle<TESObjectREFR> GetShooterHandle() const { return hShooter; }

    uint64_t ImpactsA_pBuffer;                        // 110
    uint64_t unk118;                        // 118
    uint64_t unk120;                        // 120
    uint64_t unk128;                        // 128
    uint64_t unk130;                        // 130
    uint64_t unk138;                        // 138
    uint64_t unk140;                        // 140
    uint64_t unk148;                        // 148
    uint64_t unk150;                        // 150
    uint64_t unk158;                        // 158
    uint64_t unk160;                        // 160
    uint64_t unk168;                        // 168
    uint64_t spCollisionObject_m_pObject;                        // 170
    uint64_t spDroppedRefr_m_pObject;                        // 178
    uint64_t unk180;                        // 180
    uint64_t unk188;                        // 188
    uint64_t unk190;                        // 190
    uint64_t spLight_m_pObject;                        // 198
    uint64_t spActorCause_m_pObject;                        // 1a0
    BSPointerHandle<TESObjectREFR> hShooter;        // 1a8
    BSPointerHandle<TESObjectREFR> hDesiredTarget;  // 1ac
    uint64_t hSndHandle;                    // 1b0
    uint64_t hSndCountdown;                 // 1b8
    void* pExplosion;                       // 1c0
    MagicItem* pSpell;                      // 1c8
    MagicSystem::CastingSource eCastingSource;      // 1d0
    void* pAVEffect;                        // 1d8
    void* spProjectileDBFiles;              // 1e0
    void* hMuzzleFlashDBHandle;             // 1e8
    void* spMuzzleFlashArt;                 // 1f0
    void* pParticles;                       // 1f8
    uint32_t eTargetLimb;                   // 200
    void* spTargetLimbObj;                  // 208
    NiAVObject* pClonePoolKey;              // 210
    float fPower;                           // 218
    float fSpeedMult;                       // 21c
    float fRange;                           // 220
    float fAge;                             // 224
    float fDamage;                          // 228
    float fAlpha;                           // 22c
    float fExplosionTimer;                  // 230
    float fBlinkTimer;                      // 234
    BGSObjectInstanceWEAP WeaponSource;     // 238
    void* pAmmoSource;                      // 248
    BGSEquipIndex EquipIndex;               // 250
};

// src: RTTI (Actor: its TESObjectREFR base is at 0)
class Actor : public TESObjectREFR
{
public:
    // src: PC_PDB_2019 0x140d979b0
    NiAVObject* GetFireNode(BGSEquipIndex aEquipIndex) const;
};

// src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
// Holds the pointer only: the reference it stands for is dropped by BSScopedHandleRef below.
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& pointer);   // src: PC_PDB_2019 0x14000ac90
};

// src: reasoned name (looks a reference up by handle; a pointer that is not null carries one added reference)
inline NiPointer<TESObjectREFR> LookupRefByHandle(const BSPointerHandle<TESObjectREFR>& handle)
{
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(handle, spref);
    return spref;
}

// src: reasoned name (takes over the reference a handle lookup added and drops it when it goes out of scope)
template <class T>
class BSScopedHandleRef : public NiPointer<T>
{
public:
    explicit BSScopedHandleRef(const NiPointer<T>& arPointer) : NiPointer<T>(arPointer) {}
    ~BSScopedHandleRef()
    {
        if (this->m_pObject)
            this->m_pObject->DecRefCount();
    }

private:
    BSScopedHandleRef(const BSScopedHandleRef&);
    BSScopedHandleRef& operator=(const BSScopedHandleRef&);
};

// src: PC_PDB_2019 0x140fd0e20
NiAVObject* Projectile::GetFireNode() const
{
    // A projectile cast as a spell leaves from the magic node of its caster.
    MagicCaster* pCaster = DetermineMagicCaster();
    NiAVObject* pFireNode = pCaster ? pCaster->GetMagicNode() : 0;
    // Q14: the caster is tested again with the node; testing the node alone compiles to different code (the
    // node is known to be null below, so its register and the separate early exit are dropped).
    if (pCaster && pFireNode)
        return pFireNode;

    // Otherwise the shooter decides: an actor fires from its equipped item, any other reference from the fire
    // node of the projectile's weapon on its 3D.
    // Q14: the holder lives in a block of its own that returns its own result; one result variable for the
    // whole function, or the holder in the function scope, compiles to different code (the result and the
    // zero trade registers and the exit without a shooter shares the last epilogue).
    {
        // Q14: the looked-up pointer is copied into a second holder that owns the release; a single holder
        // with a destructor compiles to different code. The handle is handed over as a copy from the getter.
        BSScopedHandleRef<TESObjectREFR> spshooter(LookupRefByHandle(GetShooterHandle()));
        if (spshooter) {
            NiAVObject* pNode = 0;
            Actor* pActor = spshooter->formType == 0x41 ? static_cast<Actor*>(spshooter.m_pObject) : 0;
            if (pActor) {
                pNode = pActor->GetFireNode(EquipIndex);
            } else {
                TESObjectWEAP* pWeapon = WeaponSource.pObject;
                if (pWeapon)
                    pNode = pWeapon->GetFireNode(spshooter->Get3D(), 0, true);
            }
            return pNode;
        }
    }
    return pFireNode;
}
}   // namespace ns_Projectile_GetFireNode

// @f4 0x140fd0f10  game/ai/combat/Projectile.cpp:4945
namespace ns_Projectile_GetFireNodePos {




// src: RTTI (NiAVObject)
// src: modding-community layout (parent at 10, local transform at 30, world transform at 70)

// src: reasoned name (holds one counted reference to a scene object and drops it when it goes out of scope)
class NiAVObjectRef
{
public:
    explicit NiAVObjectRef(NiAVObject* apObject) : m_pObject(apObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiAVObjectRef()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    operator NiAVObject*() const { return m_pObject; }
    NiAVObject* operator->() const { return m_pObject; }

private:
    NiAVObjectRef(const NiAVObjectRef&);
    NiAVObjectRef& operator=(const NiAVObjectRef&);

    NiAVObject* m_pObject;
};


// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};


// src: PC_PDB_2019 (TESForm; 0x20 bytes)
// src: modding-community layout (the members; 4a virtual functions, none of them used here, each carries its
// slot number)
class TESFileArray;

// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20, then the base sub-objects listed below)
// src: modding-community layout (its own virtual functions fill slots 4a to c5 of the primary virtual table;
// none of them is used here, each carries its slot number)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    virtual void Virtual4a(); virtual void Virtual4b(); virtual void Virtual4c(); virtual void Virtual4d();
    virtual void Virtual4e(); virtual void Virtual4f(); virtual void Virtual50(); virtual void Virtual51();
    virtual void Virtual52(); virtual void Virtual53(); virtual void Virtual54(); virtual void Virtual55();
    virtual void Virtual56(); virtual void Virtual57(); virtual void Virtual58(); virtual void Virtual59();
    virtual void Virtual5a(); virtual void Virtual5b(); virtual void Virtual5c(); virtual void Virtual5d();
    virtual void Virtual5e(); virtual void Virtual5f(); virtual void Virtual60(); virtual void Virtual61();
    virtual void Virtual62(); virtual void Virtual63(); virtual void Virtual64(); virtual void Virtual65();
    virtual void Virtual66(); virtual void Virtual67(); virtual void Virtual68(); virtual void Virtual69();
    virtual void Virtual6a(); virtual void Virtual6b(); virtual void Virtual6c(); virtual void Virtual6d();
    virtual void Virtual6e(); virtual void Virtual6f(); virtual void Virtual70(); virtual void Virtual71();
    virtual void Virtual72(); virtual void Virtual73(); virtual void Virtual74(); virtual void Virtual75();
    virtual void Virtual76(); virtual void Virtual77(); virtual void Virtual78(); virtual void Virtual79();
    virtual void Virtual7a(); virtual void Virtual7b();
    virtual void Virtual7c();
    virtual void Virtual7d();
    virtual void Virtual7e(); virtual void Virtual7f(); virtual void Virtual80(); virtual void Virtual81();
    virtual void Virtual82(); virtual void Virtual83(); virtual void Virtual84(); virtual void Virtual85();
    virtual void Virtual86(); virtual void Virtual87(); virtual void Virtual88(); virtual void Virtual89();
    virtual void Virtual8a(); virtual void Virtual8b();
    // src: PC_PDB_2019 0x140405e50 (slot 8c)
    virtual NiAVObject* Get3D() const;
    virtual void Virtual8d();
    // src: reasoned name (slot 8e answers a yes/no question about the reference; nothing bound to the slot names
    // it, and the player's position is added to the fire node only when it says no)
    virtual bool Virtual8e() const;
    virtual void Virtual8f(); virtual void Virtual90(); virtual void Virtual91();
    virtual void Virtual92(); virtual void Virtual93(); virtual void Virtual94(); virtual void Virtual95();
    virtual void Virtual96(); virtual void Virtual97(); virtual void Virtual98(); virtual void Virtual99();
    virtual void Virtual9a(); virtual void Virtual9b(); virtual void Virtual9c(); virtual void Virtual9d();
    virtual void Virtual9e(); virtual void Virtual9f(); virtual void Virtuala0(); virtual void Virtuala1();
    virtual void Virtuala2(); virtual void Virtuala3(); virtual void Virtuala4(); virtual void Virtuala5();
    virtual void Virtuala6(); virtual void Virtuala7(); virtual void Virtuala8(); virtual void Virtuala9();
    virtual void Virtualaa(); virtual void Virtualab(); virtual void Virtualac(); virtual void Virtualad();
    virtual void Virtualae(); virtual void Virtualaf(); virtual void Virtualb0(); virtual void Virtualb1();
    virtual void Virtualb2(); virtual void Virtualb3(); virtual void Virtualb4(); virtual void Virtualb5();
    virtual void Virtualb6(); virtual void Virtualb7(); virtual void Virtualb8(); virtual void Virtualb9();
    virtual void Virtualba(); virtual void Virtualbb(); virtual void Virtualbc(); virtual void Virtualbd();
    virtual void Virtualbe(); virtual void Virtualbf(); virtual void Virtualc0(); virtual void Virtualc1();
    virtual void Virtualc2(); virtual void Virtualc3(); virtual void Virtualc4(); virtual void Virtualc5();

    // src: RTTI (further base sub-objects, each one virtual table pointer)
    void* activeGraphIfInactiveEventSink;   // 30  BSTEventSink<BSActiveGraphIfInactiveEvent>
    void* animationGraphEventSink;          // 38  BSTEventSink<BSAnimationGraphEvent>
    void* inventoryListEventSink;           // 40  BSTEventSink<BGSInventoryListEvent::Event>
    void* animationGraphManagerHolder;      // 48  IAnimationGraphManagerHolder
    void* keywordFormBase;                  // 50  IKeywordFormBase
    void* actorValueOwner;                  // 58  ActorValueOwner
    // src: RTTI (BSTEventSource<ActorValueEvents::ActorValueChangedEvent> base sub-object, 60 to b8)
    uint64_t unk60;                         // 60
    uint64_t pSinksA_pBuffer;                         // 68
    uint64_t unk70;                         // 70
    uint64_t unk78;                         // 78
    uint64_t pPendingRegistersA_pBuffer;                         // 80
    uint64_t unk88;                         // 88
    uint64_t unk90;                         // 90
    uint64_t pPendingUnregistersA_pBuffer;                         // 98
    uint64_t unka0;                         // a0
    uint64_t unka8;                         // a8
    uint64_t unkb0;                         // b0
    // src: modding-community layout (the parent cell, then a 16-byte rotation and a 16-byte position)
    TESObjectCELL* parentCell;              // b8
    NiPoint3 angle;                         // c0
    float angleW;                           // cc
    NiPoint3 location;                      // d0
    float locationW;                        // dc
    // src: PC_PDB_2019 (TESObjectREFR is 0x110 bytes)
    uint64_t data_pObjectReference;                         // e0
    uint64_t unke8;                         // e8
    uint64_t pLoadedData;                         // f0
    uint64_t pInventoryList;                         // f8
    uint64_t spExtraList_pPtr;                        // 100
    uint64_t unk108;                        // 108
};

// src: RTTI (PlayerCharacter: its TESObjectREFR base is at 0)
class PlayerCharacter : public TESObjectREFR
{
};

// src: RTTI (Projectile: its TESObjectREFR base is at 0)
// src: PC_PDB_2019 (Projectile: the handle of the shooter at 1a8)
class Projectile : public TESObjectREFR
{
public:
    // src: PC_PDB_2019 0x140fd0e20
    NiAVObject* GetFireNode() const;
    bool GetFireNodePos(NiPoint3& arPos) const;

    // src: reasoned name (the handle of the reference that fired the projectile, handed out as a copy)
    BSPointerHandle<TESObjectREFR> GetShooterHandle() const { return hShooter; }

    uint64_t ImpactsA_pBuffer;                        // 110
    uint64_t unk118;                        // 118
    uint64_t unk120;                        // 120
    uint64_t unk128;                        // 128
    uint64_t unk130;                        // 130
    uint64_t unk138;                        // 138
    uint64_t unk140;                        // 140
    uint64_t unk148;                        // 148
    uint64_t unk150;                        // 150
    uint64_t unk158;                        // 158
    uint64_t unk160;                        // 160
    uint64_t unk168;                        // 168
    uint64_t spCollisionObject_m_pObject;                        // 170
    uint64_t spDroppedRefr_m_pObject;                        // 178
    uint64_t unk180;                        // 180
    uint64_t unk188;                        // 188
    uint64_t unk190;                        // 190
    uint64_t spLight_m_pObject;                        // 198
    uint64_t spActorCause_m_pObject;                        // 1a0
    BSPointerHandle<TESObjectREFR> hShooter;        // 1a8
    BSPointerHandle<TESObjectREFR> hDesiredTarget;  // 1ac
};


// src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
// Holds the pointer only: the reference it stands for is dropped by BSScopedHandleRef below.
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& pointer);   // src: PC_PDB_2019 0x14000ac90
};

// src: reasoned name (looks a reference up by handle; a pointer that is not null carries one added reference)
inline NiPointer<TESObjectREFR> LookupRefByHandle(const BSPointerHandle<TESObjectREFR>& handle)
{
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(handle, spref);
    return spref;
}

// src: reasoned name (takes over the reference a handle lookup added and drops it when it goes out of scope)
template <class T>
class BSScopedHandleRef : public NiPointer<T>
{
public:
    explicit BSScopedHandleRef(const NiPointer<T>& arPointer) : NiPointer<T>(arPointer) {}
    ~BSScopedHandleRef()
    {
        if (this->m_pObject)
            this->m_pObject->DecRefCount();
    }

private:
    BSScopedHandleRef(const BSScopedHandleRef&);
    BSScopedHandleRef& operator=(const BSScopedHandleRef&);
};

// src: modding-community layout (the player as a reference, the player character)
extern TESObjectREFR* TESObjectREFR_pPlayerRefr;
extern PlayerCharacter* pPlayer_2;

// src: PC_PDB_2019 0x140fd0f10
bool Projectile::GetFireNodePos(NiPoint3& arPos) const
{
    // The position starts at the world position of the projectile's fire node, held for the whole function.
    // Q14: the node is kept in a named pointer and the test is made on it, not on the holder; testing the holder
    // (or building the holder straight from the call) makes the projectile and the node trade registers and the
    // node is read again for each member of the copy.
    NiAVObject* pFireNode = GetFireNode();
    NiAVObjectRef spfirenode(pFireNode);
    if (pFireNode)
        arPos = spfirenode->m_kWorld.m_Translate;

    // When the player fired it and slot 8e says no, the player's own position is added.
    // Q14: the looked-up pointer is copied into a second holder that owns the release; a single holder with a
    // destructor compiles to different code. The handle is handed over as a copy from the getter.
    BSScopedHandleRef<TESObjectREFR> spshooter(LookupRefByHandle(GetShooterHandle()));
    if (spshooter && spshooter == TESObjectREFR_pPlayerRefr && !pPlayer_2->Virtual8e())
        arPos += spshooter->location;

    return spfirenode != 0;
}
}   // namespace ns_Projectile_GetFireNodePos

// @f4 0x140fd2080  game/ai/combat/Projectile.cpp:5279
namespace ns_Projectile_FreeCachedCollisionShapes {
// src: PC_PDB_2019 0x140fd2080

struct hkReferencedObject {
    virtual void Delete(unsigned);
    virtual void slot1();
    virtual void getClassType();
    virtual void Release() throw();
    union {
        long m_memSizeAndRefCount;
        struct {
            unsigned short count;
            unsigned short flags;
        };
    };
    void Drop() {
        if (flags) {
            long old, next;
            do {
                old = m_memSizeAndRefCount;
                next = (old & 0xffff0000) | ((old - 1) & 0xffff);
            } while (_InterlockedCompareExchange(&m_memSizeAndRefCount, next, old) != old);
            if ((unsigned short)next == 0)
                Release();
        }
    }
};

inline void Reset(hkReferencedObject*& ptr) {
    if (ptr)
        ptr->Drop();
    ptr = 0;
}

extern __declspec(thread) int etMemContextS;
extern hkReferencedObject* Projectile_spPreCachedShape1S;
extern hkReferencedObject* Projectile_spPreCachedShape2S;
extern hkReferencedObject* Projectile_spPreCachedShape3S;
extern hkReferencedObject* Projectile_spAtLargeCachedShapeS;

class Projectile {
public:
    static void FreeCachedCollisionShapes();
};

void Projectile::FreeCachedCollisionShapes() {
    struct ScopedCtx {
        int prev;
        ScopedCtx(int v) : prev(etMemContextS) { etMemContextS = v; }
        ~ScopedCtx() { etMemContextS = prev; }
    } ctx(0x37);
    Reset(Projectile_spPreCachedShape1S);
    Reset(Projectile_spPreCachedShape2S);
    Reset(Projectile_spPreCachedShape3S);
    Reset(Projectile_spAtLargeCachedShapeS);
}
}   // namespace ns_Projectile_FreeCachedCollisionShapes

// @f4 0x140fd22b0  game/ai/combat/Projectile.cpp:1691
namespace ns_Projectile_GetCollisionGroup {
class bhkNPCollisionObject;

class CFilter {
public:
    uint16_t flagsAndLayer;
    uint16_t systemGroup;

    CFilter() : flagsAndLayer(0), systemGroup(0) {}
    uint16_t GetSystemGroup() const { return systemGroup; }
};

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    volatile long uiRefCount;
};

class BSHandleRefObject : public NiRefObject {
public:
    void DecRefCount() {
        if ((_InterlockedDecrement(&uiRefCount) & 0x3FF) == 0) {
            DeleteThis();
        }
    }
};

class TESForm {
public:
    virtual ~TESForm();
    uint64_t SourceFiles_pArray;
    uint64_t unk10;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
    uint8_t pad1B[5];
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    virtual void VSlot01();
    virtual void VSlot02();
    virtual void VSlot03();
    virtual void VSlot04();
    virtual void VSlot05();
    virtual void VSlot06();
    virtual void VSlot07();
    virtual void VSlot08();
    virtual void VSlot09();
    virtual void VSlot0A();
    virtual void VSlot0B();
    virtual void VSlot0C();
    virtual void VSlot0D();
    virtual void VSlot0E();
    virtual void VSlot0F();
    virtual void VSlot10();
    virtual void VSlot11();
    virtual void VSlot12();
    virtual void VSlot13();
    virtual void VSlot14();
    virtual void VSlot15();
    virtual void VSlot16();
    virtual void VSlot17();
    virtual void VSlot18();
    virtual void VSlot19();
    virtual void VSlot1A();
    virtual void VSlot1B();
    virtual void VSlot1C();
    virtual void VSlot1D();
    virtual void VSlot1E();
    virtual void VSlot1F();
    virtual void VSlot20();
    virtual void VSlot21();
    virtual void VSlot22();
    virtual void VSlot23();
    virtual void VSlot24();
    virtual void VSlot25();
    virtual void VSlot26();
    virtual void VSlot27();
    virtual void VSlot28();
    virtual void VSlot29();
    virtual void VSlot2A();
    virtual void VSlot2B();
    virtual void VSlot2C();
    virtual void VSlot2D();
    virtual void VSlot2E();
    virtual void VSlot2F();
    virtual void VSlot30();
    virtual void VSlot31();
    virtual void VSlot32();
    virtual void VSlot33();
    virtual void VSlot34();
    virtual void VSlot35();
    virtual void VSlot36();
    virtual void VSlot37();
    virtual void VSlot38();
    virtual void VSlot39();
    virtual void VSlot3A();
    virtual void VSlot3B();
    virtual void VSlot3C();
    virtual void VSlot3D();
    virtual void VSlot3E();
    virtual void VSlot3F();
    virtual void VSlot40();
    virtual void VSlot41();
    virtual void VSlot42();
    virtual void VSlot43();
    virtual void VSlot44();
    virtual void VSlot45();
    virtual void VSlot46();
    virtual void VSlot47();
    virtual void VSlot48();
    virtual void VSlot49();
    virtual void VSlot4A();
    virtual void VSlot4B();
    virtual void VSlot4C();
    virtual void VSlot4D();
    virtual void VSlot4E();
    virtual void VSlot4F();
    virtual void VSlot50();
    virtual void VSlot51();
    virtual void VSlot52();
    virtual void VSlot53();
    virtual void VSlot54();
    virtual void VSlot55();
    virtual void VSlot56();
    virtual void VSlot57();
    virtual void VSlot58();
    virtual void VSlot59();
    virtual void VSlot5A();
    virtual void VSlot5B();
    virtual void VSlot5C();
    virtual void VSlot5D();
    virtual void VSlot5E();
    virtual void VSlot5F();
    virtual void VSlot60();
    virtual void VSlot61();
    virtual void VSlot62();
    virtual void VSlot63();
    virtual void VSlot64();
    virtual void VSlot65();
    virtual void VSlot66();
    virtual void VSlot67();
    virtual void VSlot68();
    virtual void VSlot69();
    virtual void VSlot6A();
    virtual void VSlot6B();
    virtual void VSlot6C();
    virtual void VSlot6D();
    virtual void VSlot6E();
    virtual void VSlot6F();
    virtual void VSlot70();
    virtual void VSlot71();
    virtual void VSlot72();
    virtual void VSlot73();
    virtual void VSlot74();
    virtual void VSlot75();
    virtual void VSlot76();
    virtual void VSlot77();
    virtual void VSlot78();
    virtual void VSlot79();
    virtual void VSlot7A();
    virtual void VSlot7B();
    virtual void VSlot7C();
    virtual void VSlot7D();
    virtual void VSlot7E();
    virtual void VSlot7F();
    virtual void VSlot80();
    virtual void VSlot81();
    virtual void VSlot82();
    virtual void VSlot83();
    virtual void VSlot84();
    virtual void VSlot85();
    virtual void VSlot86();
    virtual void VSlot87();
    virtual void VSlot88();
    virtual void VSlot89();
    virtual void VSlot8A();
    virtual void VSlot8B();
    virtual NiAVObject* Get3D() const;
};

class Actor : public TESObjectREFR {
public:
    bool IsOnMount() const;
    CFilter GetCollisionFilter() const;
};

class bhkNPCollisionObject {
public:
    CFilter GetCollisionFilterInfo() const;
};

namespace bhkUtilFunctions {
    bhkNPCollisionObject* FindFirstCollisionObject(NiAVObject* apObject);
}

struct bhkCollisionFilter {
    uint32_t pad00[7];
    uint32_t uiNextSystemGroup;

    uint32_t GetNewSystemGroup() {
        uiNextSystemGroup = (uiNextSystemGroup + 1) & 0xFFFF;
        if (uiNextSystemGroup == 0) {
            uiNextSystemGroup = 10;
        }
        return uiNextSystemGroup;
    }
};

extern bhkCollisionFilter* BSTSingletonSDMBase_pinstanceS_bhkCollisionFilter;

struct SmartPtr {
    TESObjectREFR* pObject;

    SmartPtr() : pObject(nullptr) {}
    ~SmartPtr() {
        if (pObject) {
            pObject->DecRefCount();
        }
    }
};

extern TESObjectREFR* g_handleLookupTable[];
extern uint32_t g_handleAgeTable[];
extern volatile long g_handleSpinLock;
extern void HandleManagerLock();
extern void HandleManagerUnlock();
extern void HandleManagerYield(uint32_t uiSpin);

inline bool ResolveHandle(const unsigned int* apHandle, SmartPtr& arOut) {
    if (!apHandle) {
        return false;
    }
    unsigned int h = *apHandle;
    if (h == 0) {
        if (arOut.pObject) {
            arOut.pObject->DecRefCount();
            arOut.pObject = nullptr;
        }
        return false;
    }
    uint32_t uiSpins = 0;
    while (_InterlockedCompareExchange(&g_handleSpinLock, 1, 0) != 0) {
        HandleManagerYield(++uiSpins);
    }
    HandleManagerLock();
    uint32_t uiIndex = h & 0x1FFFFF;
    uint32_t uiAge = (h >> 21) & 0x1F;
    TESObjectREFR* pFound = nullptr;
    if (g_handleAgeTable[uiIndex] == uiAge) {
        TESObjectREFR* pCandidate = g_handleLookupTable[uiIndex];
        if (pCandidate && (pCandidate->uiRefCount & 0x3FF) != 0) {
            _InterlockedIncrement(&pCandidate->uiRefCount);
            pFound = pCandidate;
        }
    }
    HandleManagerUnlock();
    _InterlockedExchange(&g_handleSpinLock, 0);
    if (pFound != arOut.pObject) {
        TESObjectREFR* pOld = arOut.pObject;
        arOut.pObject = pFound;
        if (pOld) {
            pOld->DecRefCount();
        }
    } else if (pFound) {
        pFound->DecRefCount();
    }
    return arOut.pObject != nullptr;
}

class Projectile {
public:
    virtual ~Projectile();
    uint64_t SourceFiles_pArray[52];
    uint32_t hShooter;

    // src: PC_PDB_2019 0x140fd22b0
    virtual unsigned int GetCollisionGroup() const;
};

unsigned int Projectile::GetCollisionGroup() const {
    uint32_t uiGroup = 0;
    SmartPtr spshooter;
    uint32_t handle = hShooter;
    ResolveHandle(&handle, spshooter);

    TESObjectREFR* pShooter = spshooter.pObject;
    if (pShooter) {
        NiAVObject* p3D = pShooter->Get3D();
        Actor* pActor = (pShooter->cFormType == 0x41) ? static_cast<Actor*>(pShooter) : nullptr;
        if (pActor && !pActor->IsOnMount()) {
            uiGroup = static_cast<Actor*>(pShooter)->GetCollisionFilter().GetSystemGroup();
        } else if (p3D) {
            bhkNPCollisionObject* pCol = bhkUtilFunctions::FindFirstCollisionObject(p3D);
            if (pCol) {
                uiGroup = pCol->GetCollisionFilterInfo().GetSystemGroup();
            }
        }
    }

    if (uiGroup == 0) {
        uiGroup = BSTSingletonSDMBase_pinstanceS_bhkCollisionFilter->GetNewSystemGroup();
    }

    return uiGroup;
}
}   // namespace ns_Projectile_GetCollisionGroup

// @f4 0x140fd2690  game/ai/combat/Projectile.cpp:2066
#pragma push_macro("REFR_VIRTUAL_1")
#pragma push_macro("REFR_VIRTUAL_10")
namespace ns_Projectile_Move_NiPoint3_2 {
// Havok Physics (hknp) types used by the projectile sweep (hknpAllHitsCollector's out-of-line destructor is
// 0x140065550, its reset 0x140069620).
class hknpCollisionFilter;

struct hknpCollisionResult
{
    struct BodyInfo
    {
        hkUint32 m_bodyId;
        hkUint16 m_shapeMaterialId;
        hkUint32 m_shapeKey;
        hkUint32 m_shapeCollisionFilterInfo;
        hkUint64 m_shapeUserData;
    };

    __forceinline hknpCollisionResult()
    {
        m_hitResult = 0;
        m_position.setZero();
        m_normal.setZero();
        m_fraction = 3.40282e+38f;
        m_queryBodyInfo.m_bodyId = 0x7fffffff;
        m_queryBodyInfo.m_shapeKey = 0xffffffff;
        m_queryBodyInfo.m_shapeMaterialId = 0xffff;
        m_queryBodyInfo.m_shapeCollisionFilterInfo = 0;
        m_queryBodyInfo.m_shapeUserData = 0;
        m_hitBodyInfo.m_bodyId = 0x7fffffff;
        m_hitBodyInfo.m_shapeKey = 0xffffffff;
        m_hitBodyInfo.m_shapeMaterialId = 0xffff;
        m_hitBodyInfo.m_shapeCollisionFilterInfo = 0;
        m_hitBodyInfo.m_shapeUserData = 0;
    }

    hkVector4f m_position;
    hkVector4f m_normal;
    hkPadSpu<float> m_fraction;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    hkUint64 m_hitResult;
};

class hknpCollisionQueryCollector : public hkBaseObject
{
public:
    hknpCollisionQueryCollector() : m_hints(0)
    {
        m_earlyOutHitFraction = hkSimdFloat32::getConstant<HK_QUADREAL_HIGH>();
    }

    virtual ~hknpCollisionQueryCollector() {}
    virtual void reset() = 0;
    virtual void addHit(const hknpCollisionResult& hit) = 0;
    virtual bool hasHit() const = 0;
    virtual int getNumHits() const = 0;
    virtual const hknpCollisionResult* getHits() const = 0;

    unsigned int m_hints;
    hkSimdFloat32 m_earlyOutHitFraction;
};

class hknpAllHitsCollector : public hknpCollisionQueryCollector
{
public:
    __forceinline hknpAllHitsCollector() { reset(); }
    __forceinline virtual ~hknpAllHitsCollector() { reset(); }

    virtual void reset()
    {
        m_hits.clear();
        m_earlyOutHitFraction = hkSimdFloat32::getConstant<HK_QUADREAL_HIGH>();
    }
    virtual void addHit(const hknpCollisionResult& hit);
    virtual bool hasHit() const { return m_hits.getSize() != 0; }
    virtual int getNumHits() const { return m_hits.getSize(); }
    virtual const hknpCollisionResult* getHits() const { return m_hits.begin(); }

    void sortHits();

    hkInplaceArray<hknpCollisionResult, 10> m_hits;
};

struct hknpQueryFilterData
{
    hknpQueryFilterData() : m_materialId(0xffff), m_collisionFilterInfo(0), m_userData(0) {}

    hkUint16 m_materialId;
    hkPadSpu<hkUint32> m_collisionFilterInfo;
    hkPadSpu<hkUint64> m_userData;
};

class hknpBody
{
public:
    const hkTransformf& getTransform() const { return m_transform; }

    hkTransformf m_transform;
    hkUint32 m_flags;
    hkUint32 m_collisionFilterInfo;
    const hknpShape* m_shape;
    hkUint8 m_aabb[0x10];
    hkUint32 m_id;
    hkUint32 m_nextAttachedBodyId;
    hkUint32 m_motionId;
    hkUint32 m_broadPhaseId;
    hkUint16 m_materialId;
    hkUint8 m_qualityId;
    hkUint8 m_timAngle;
    hkUint16 m_maxTimDistance;
    hkUint16 m_maxContactDistance;
    hkUint32 m_indexIntoActiveListOrDeactivatedIslandId;
    hkUint16 m_radiusOfComInWorld;
    hkUint8 m_spuFlags;
    hkUint8 m_shapeSizeDiv16;
    hkInt16 m_motionToBodyRotation[4];
    hkUint64 m_userData;
};

struct hknpCollisionQuery
{
    hknpCollisionQuery()
    {
        m_filter = 0;
        m_levelOfDetail = 0;
    }

    hkPadSpu<const hknpCollisionFilter*> m_filter;
    hknpQueryFilterData m_filterData;
    hkPadSpu<hkUint8> m_levelOfDetail;
};

struct hkcdRay
{
    void setEndPoints(hkVector4fParameter start, hkVector4fParameter end)
    {
        hkVector4f direction;
        direction.setSub(end, start);
        hkVector4f dir;
        dir.setXYZ_W(direction, hkVector4f::getConstant<HK_QUADREAL_1>());
        dir.zeroIfTrue(dir.equalZero());
        m_direction = dir;
        hkVector4f invDir;
        invDir.setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_MAX>(dir);
        invDir.setInt24W(dir.greaterEqualZero().getMask(hkVector4ComparisonMask::MASK_XYZ));
        m_invDirection = invDir;
        m_origin = start;
    }

    hkVector4f m_origin;
    hkVector4f m_direction;
    hkVector4f m_invDirection;
};

struct hknpShapeCastQuery : hknpCollisionQuery
{
    hknpShapeCastQuery(const hknpBody& body, hkVector4fParameter target)
    {
        m_filterData.m_materialId = body.m_materialId;
        m_filterData.m_collisionFilterInfo = body.m_collisionFilterInfo;
        m_filterData.m_userData = body.m_userData;
        m_shape = body.m_shape;
        m_body = &body;
        m_accuracy = 0.001f;
        m_startTolerance = 0.0f;
        m_hitTolerance = 0.0f;
        m_ray.setEndPoints(body.getTransform().getTranslation(), target);
    }

    hkPadSpu<const hknpShape*> m_shape;
    hkcdRay m_ray;
    hkPadSpu<float> m_accuracy;
    hkPadSpu<float> m_startTolerance;
    hkPadSpu<float> m_hitTolerance;
    hkPadSpu<const hknpBody*> m_body;
};


// Holds read access to a world's thread-safety check for the lifetime of the scope.
struct hknpReadScope
{
    __forceinline hknpReadScope(hknpThreadSafetyCheck& check) : m_check(&check) { m_check->acquireReadAccess(); }
    __forceinline ~hknpReadScope() { m_check->releaseReadAccess(); }
    hknpThreadSafetyCheck* m_check;
};

class hknpModifierManager
{
public:
    hkUint8 m_modifiers[0x5e8];
    hknpCollisionFilter* m_collisionFilter;
};

class hknpWorld
{
public:
    __forceinline hknpCollisionFilter* getCollisionFilter() const
    {
        hknpReadScope scope(m_threadSafetyCheck);
        return m_modifierManager->m_collisionFilter;
    }

    void castShape(const hknpShapeCastQuery& query, const hkRotationf& queryShapeOrientation,
                   hknpCollisionQueryCollector* collector, hknpCollisionQueryCollector* startPointCollector) const;

    hkUint8 m_header[0x150];
    hknpModifierManager* m_modifierManager;
    hkUint8 m_data[0x538];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;
};

// Bethesda's Havok wrappers.
class bhkWorld
{
public:
    hkUint8 m_object[0x60];
    hknpWorld* pWorld;
};

class bhkNPCollisionObject
{
public:
    const hknpBody* GetBody() const;
};


class TESObjectCELL
{
public:
    bhkWorld* GetbhkWorld() const;
};

class hknpAllHitsCollector;

#define REFR_VIRTUAL_1(n) virtual void VirtualSlot##n();
#define REFR_VIRTUAL_10(n) REFR_VIRTUAL_1(n##0) REFR_VIRTUAL_1(n##1) REFR_VIRTUAL_1(n##2) REFR_VIRTUAL_1(n##3) REFR_VIRTUAL_1(n##4) REFR_VIRTUAL_1(n##5) REFR_VIRTUAL_1(n##6) REFR_VIRTUAL_1(n##7) REFR_VIRTUAL_1(n##8) REFR_VIRTUAL_1(n##9)

// TESObjectREFR: the vftable of its TESForm base (slots 0-197 are not named here) and the parent cell.
class TESObjectREFR
{
public:
    REFR_VIRTUAL_10(00) REFR_VIRTUAL_10(01) REFR_VIRTUAL_10(02) REFR_VIRTUAL_10(03) REFR_VIRTUAL_10(04)
    REFR_VIRTUAL_10(05) REFR_VIRTUAL_10(06) REFR_VIRTUAL_10(07) REFR_VIRTUAL_10(08) REFR_VIRTUAL_10(09)
    REFR_VIRTUAL_10(10) REFR_VIRTUAL_10(11) REFR_VIRTUAL_10(12) REFR_VIRTUAL_10(13) REFR_VIRTUAL_10(14)
    REFR_VIRTUAL_10(15) REFR_VIRTUAL_10(16) REFR_VIRTUAL_10(17) REFR_VIRTUAL_10(18)
    REFR_VIRTUAL_1(190) REFR_VIRTUAL_1(191) REFR_VIRTUAL_1(192) REFR_VIRTUAL_1(193)
    REFR_VIRTUAL_1(194) REFR_VIRTUAL_1(195) REFR_VIRTUAL_1(196) REFR_VIRTUAL_1(197)

    void SetLocationOnReference(const NiPoint3& arPos);

    hkUint8 pFormData[0xb0];
    TESObjectCELL* pParentCell;
    hkUint8 kData[0xb0];
};

class Projectile : public TESObjectREFR
{
public:
    virtual bool IsMissileProjectile() const;
    virtual bool IsGrenadeProjectile() const;
    REFR_VIRTUAL_10(20) REFR_VIRTUAL_10(21)
    REFR_VIRTUAL_1(220) REFR_VIRTUAL_1(221) REFR_VIRTUAL_1(222) REFR_VIRTUAL_1(223) REFR_VIRTUAL_1(224)
    REFR_VIRTUAL_1(225) REFR_VIRTUAL_1(226) REFR_VIRTUAL_1(227) REFR_VIRTUAL_1(228)

    void Move(const NiPoint3& arFrom, const NiPoint3& arTo);
    void SetPosition(const NiPoint3& arPos);
    void Kill();

protected:
    virtual bool HandleHits(const hknpAllHitsCollector& arCollector, const NiPoint3& arFrom, const NiPoint3& arTo);

public:
    NiPointer<bhkNPCollisionObject> spCollisionObject;
    TESObjectREFR* spDroppedRefr;
    NiPoint3 MovementDirection;
    NiPoint3 Velocity;
    hkUint8 kProjectileData[0xbc];
    float fDistanceMoved;
    float fMovementDelta;
    float fScale;
};

float NiPoint3_UnitizeGetLength(NiPoint3* apVector);

extern const float fBS2HkScaleSC_Projectile;
extern const __m128 vHk2BSScaleSC_Projectile;
extern NiPoint3 LoadedAreaBound_MaxExtent;
extern NiPoint3 LoadedAreaBound_MinExtent;

// src: PC_PDB_2019 0x140fd2690
void Projectile::Move(const NiPoint3& arFrom, const NiPoint3& arTo)
{
    hknpAllHitsCollector col;
    if (spCollisionObject)
    {
        SetPosition(arFrom);
        if (pParentCell)
        {
            bhkWorld* pWorld = pParentCell->GetbhkWorld();
            if (pWorld)
            {
                hkRotationf rot;
                rot.setIdentity();
                hkVector4f toHk;
                toHk(0) = arTo.x * fBS2HkScaleSC_Projectile;
                toHk(1) = arTo.y * fBS2HkScaleSC_Projectile;
                toHk(2) = arTo.z * fBS2HkScaleSC_Projectile;
                toHk(3) = 0.0f;
                const hknpBody* pBody = spCollisionObject->GetBody();
                hknpShapeCastQuery query(*pBody, toHk);
                query.m_filter = pWorld->pWorld->getCollisionFilter();
                pWorld->pWorld->castShape(query, rot, &col, 0);
            }
        }
    }

    NiPoint3 kDirection;
    kDirection.x = arTo.x - arFrom.x;
    kDirection.y = arTo.y - arFrom.y;
    kDirection.z = arTo.z - arFrom.z;
    MovementDirection = kDirection;
    fMovementDelta = NiPoint3_UnitizeGetLength(&MovementDirection);
    fDistanceMoved += fMovementDelta;

    if (col.hasHit())
    {
        col.sortHits();
        if (!HandleHits(col, arFrom, arTo))
        {
            return;
        }
    }

    if (IsMissileProjectile() || IsGrenadeProjectile())
    {
        if (LoadedAreaBound_MaxExtent.x > LoadedAreaBound_MinExtent.x)
        {
            if (!(arTo.x <= LoadedAreaBound_MaxExtent.x && arTo.y <= LoadedAreaBound_MaxExtent.y && arTo.z <= LoadedAreaBound_MaxExtent.z &&
                  !(arTo.x < LoadedAreaBound_MinExtent.x) && !(arTo.y < LoadedAreaBound_MinExtent.y) && !(arTo.z < LoadedAreaBound_MinExtent.z)))
            {
                Kill();
                return;
            }
        }
    }

    SetPosition(arTo);
    {
        hkVector4f ptpos;
        if (spCollisionObject && spCollisionObject->GetBody())
        {
            ptpos.m_quad = _mm_mul_ps(spCollisionObject->GetBody()->getTransform().getTranslation().m_quad, vHk2BSScaleSC_Projectile);
        }
        SetLocationOnReference(reinterpret_cast<const NiPoint3&>(ptpos));
    }
}
}   // namespace ns_Projectile_Move_NiPoint3_2
#pragma pop_macro("REFR_VIRTUAL_1")
#pragma pop_macro("REFR_VIRTUAL_10")

// @f4 0x140fd2b20  game/ai/combat/Projectile.cpp:1289
namespace ns_Projectile_AimProjectile {
struct __declspec(align(16)) NiPoint4 {
  float x, y, z, w;
  void Set(float a, float b, float c, float d) {
    x = a;
    y = b;
    z = c;
    w = d;
  }
  NiPoint4 &operator=(const NiPoint4 &p) {
    Set(p.x, p.y, p.z, p.w);
    return *this;
  }
};
class NiMatrix3 {
public:
  NiPoint4 entry[3];
};
struct NiTransform {
  NiMatrix3 rotate;
  NiPoint3 translate;
};
class NiAVObject {
public:
  char objectData[0x30];
  NiTransform local;
};
class Actor;
class Projectile;
class PlayerCharacter;
class Actor {
public:
  struct Methods {
    void *preceding[199];
    float (*heading)(Actor *);
  };
  Methods *methods;
};
class PlayerCharacter : public Actor {};
extern PlayerCharacter *pPlayer_2;
extern unsigned hPlayer_2;
struct Camera {
  char state[64];
  int mode;
};
extern Camera *BSTSingletonSDMBase_pinstanceS_VATS;
extern __declspec(thread) unsigned etMemContextS;
struct HeapScope {
  unsigned previous;
  HeapScope() : previous(etMemContextS) { etMemContextS = 106; }
  ~HeapScope() { etMemContextS = previous; }
};
extern NiAVObject *Projectile_GetFireNode(const Projectile *);
extern float Actor_GetLooking(const Actor *);
extern bool Actor_IsOnMount(const Actor *);
extern float Actor_GetAimHeading(const Actor *);
extern void PlayerCharacter_ApplyAutoAimActor(PlayerCharacter *, Projectile *, NiAVObject *,
                          float &, float &, NiPoint3 *, float, float);
extern void NiMatrix3_FromEulerAnglesZXY(NiMatrix3 *, float, float, float);
class Projectile {
public:
  struct Methods {
    void *preceding[140];
    NiAVObject *(*get3D)(Projectile *);
  };
  Methods *methods;
  char reference[184];
  NiPoint3 angle;
  float angleAlign;
  NiPoint3 position;
  char runtime[204];
  unsigned hShooter;
  char motion[180];
  unsigned __int64 uiFlags;
  bool flag(unsigned __int64 n) const {
    return static_cast<unsigned char>(uiFlags >> n) & 1;
  }
  void AimProjectile();
};
// src: PC_PDB_2019 0x140fd2b20
void Projectile::AimProjectile() {
  HeapScope scope;
  if (flag(2) && !flag(3) && BSTSingletonSDMBase_pinstanceS_VATS->mode != 1 && !flag(17))
    return;
  NiAVObject *fire = Projectile_GetFireNode(this);
  if (fire) {
    if (flag(21) && hShooter == hPlayer_2) {
      float looking = Actor_GetLooking(pPlayer_2);
      float heading = Actor_IsOnMount(pPlayer_2)
                          ? Actor_GetAimHeading(pPlayer_2)
                          : pPlayer_2->methods->heading(pPlayer_2);
      PlayerCharacter_ApplyAutoAimActor(pPlayer_2, this, fire, angle.z, angle.x, &position,
                    heading, looking);
    }
    if (!flag(17)) {
      NiAVObject *obj = methods->get3D(this);
      if (obj) {
        obj->local.translate = position;
        NiMatrix3 rot;
        NiMatrix3_FromEulerAnglesZXY(&rot, angle.z, angle.x, angle.y);
        obj->local.rotate = rot;
      }
    }
  }
}
}   // namespace ns_Projectile_AimProjectile

// @f4 0x140fd3680  game/ai/combat/Projectile.cpp:902
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_Projectile_HandleAmmoRefLaunch {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    explicit BSScrapArray(uint32_t auiCount)
    {
        InitialReserve(BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(this), auiCount, sizeof(T));
    }
    ~BSScrapArray()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
    }
    void push_back(const T& aValue)
    {
        uint32_t uiIndex = AddUninitialized(BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(this), capacity, sizeof(T));
        data[uiIndex] = aValue;
    }
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(data)[auiIndex]; }
};

class BSTSmallArrayHeapAllocatorCore {
public:
    void Deallocate();
};

template <uint32_t BufferSize>
class BSTSmallArrayHeapAllocator {
public:
    BSTSmallArrayHeapAllocator()
    {
        uiAllocSize = 0;
        uiUsingInternalBuffer = 1;
    }

    uint32_t uiAllocSize : 31;
    uint32_t uiUsingInternalBuffer : 1;
    union {
        void* pHeap;
        char cBuffer[BufferSize];
    } Data;
};

template <class T, uint32_t N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>, public BSTArrayBase {
public:
    BSTSmallArray() {}
    ~BSTSmallArray()
    {
        if (this->uiUsingInternalBuffer || this->Data.pHeap) {
            reinterpret_cast<BSTSmallArrayHeapAllocatorCore*>(this)->Deallocate();
            size = 0;
        }
    }
};


// Holds a read lock for its scope.
class BSAutoReadLock {
public:
    BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;
};

// Holds a write lock for its scope.
class BSAutoWriteLock {
public:
    BSAutoWriteLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForWrite(); }
    ~BSAutoWriteLock()
    {
        if (pLock)
            pLock->UnlockWrite();
    }

    BSReadWriteLock* pLock;
};

namespace BSRandom {
    uint32_t UnsignedInt(uint32_t auiMax);
}



class BSPointerHandle {
public:
    BSPointerHandle() : uiHandle(0) {}
    BSPointerHandle(const BSPointerHandle& arHandle) : uiHandle(arHandle.uiHandle) {}
    uint32_t uiHandle;
};

class TESBoundObject;
class TESAmmo;
class TESObjectREFR;

class BGSInventoryItem {
public:
    static BGSInventoryItem& GetScratchItem();

    TESBoundObject* pObject;
    void* pStackData;
};

struct InventoryItemArray {
    BGSInventoryItem* pItems;
    uint32_t uiCapacity;
    uint32_t uiSize;
    uint8_t unk10[0x8];
};

struct BGSInventoryList {
    uint8_t unk00[0x58];
    InventoryItemArray data;
    uint8_t unk70[0x8];
    BSReadWriteLock rwLock;
};

struct RemoveItemData {
    RemoveItemData(TESBoundObject* apObject, int aiCount, int aeReason = 0)
        : pObject(apObject), iCount(aiCount), eReason(aeReason), pOtherContainer(0), pDropLoc(0), pRotate(0)
    {
    }

    BSTSmallArray<uint32_t, 4> stackData;
    TESBoundObject* pObject;
    int iCount;
    int eReason;
    TESObjectREFR* pOtherContainer;
    const NiPoint3* pDropLoc;
    const NiPoint3* pRotate;
};

class TESForm {
public:
    virtual void Unk000();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Unk005();
    virtual void Unk006();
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
    virtual void Unk032();
    virtual void Unk033();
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
    virtual void Unk04c();
    virtual void Unk04d();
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
    virtual BSPointerHandle RemoveItem(const RemoveItemData& arData);   // +0x368
    virtual void AddWornOutfitImpl();
    virtual void AddWornItem();
    virtual void Unk070();
    virtual void Unk071();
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
    virtual void Unk085();
    virtual void Load3D();
    virtual void Release3DRelatedData();
    virtual void Set3D();
    virtual void ShouldBackgroundClone();
    virtual void IsReadyForAttach();
    virtual void Unk08b();
    virtual void Unk08c();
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
    virtual void Unk0a1();
    virtual void Unk0a2();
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
    virtual void InitHavok();   // +0x580
    virtual void ResetInventory();
    virtual void GetCurrent3D();
    virtual void Unk0b3();
    virtual void Unk0b4();
    virtual void Unk0b5();
    virtual void Unk0b6();
    virtual void OnAddCellPerformQueueReference();
    virtual void DoMoveToHigh();
    virtual void TryMoveToMiddleLow();
    virtual void TryChangeSkyCellActorsProcessLevel();
    virtual void SetDisplayGeometry();
    virtual void TryUpdateActorLastSeenTime();
    virtual void SaveGameTest();
    virtual void GetSaveParentCell();
    virtual void SetParentCell(TESObjectCELL* apCell);   // +0x5f8
    uint8_t unk08[0x18];
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    uint32_t GetInventoryItemCount() const;
    const BGSInventoryItem* GetInventoryItemAt(uint32_t auiIndex) const;

    uint8_t unk30[0xc8];
    BGSInventoryList* pInventoryList;
};

class BSMagicShaderParticles {
public:
    BSMagicShaderParticles();
    uint8_t unk00[0x13];
    bool bEnabled;
    uint8_t unk14[0xc];
};

inline TESBoundObject* GetItemObject(const BGSInventoryItem* apItem)
{
    return apItem ? apItem->pObject : 0;
}

struct ProcessLists {
    uint8_t unk000[0xd80];
    TESObjectREFR* pAmmoContainer;
};

extern ProcessLists* pPlayer_2;
extern TESAmmo* AmmoJunkJet_DO_pForm;

bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const BSPointerHandle& arHandle, NiPointer<TESObjectREFR>& arSmartPointer);
TESContainer* TESObjectREFR_HasContainer(TESObjectREFR* apRef);
bool BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_e1a4d50e(InventoryItemArray* apItems, void* apFunctor);
bool TESContainer_ForEachContainerObject_lambda_b4aa06fd(TESContainer* apContainer, void* apFunctor);

// Collects the indices of the inventory items of one form type.
struct CollectMiscItems {
    CollectMiscItems(uint32_t& arFormType, BSScrapArray<uint32_t>& arIndices, uint32_t& arItemIndex)
        : rFormType(arFormType), rIndices(arIndices), rItemIndex(arItemIndex)
    {
    }
    bool operator()(BGSInventoryItem& arItem) const;

    uint32_t& rFormType;
    BSScrapArray<uint32_t>& rIndices;
    uint32_t& rItemIndex;
};

// Passes each container object through the scratch inventory item.
struct VisitContainerObject {
    VisitContainerObject(BGSInventoryItem& arScratch, CollectMiscItems& arCollect) : rScratch(arScratch), rCollect(arCollect) {}
    bool operator()(TESBoundObject* apObject) const;

    BGSInventoryItem& rScratch;
    CollectMiscItems& rCollect;
};

class BGSProjectile;
class ProjectileLaunchData {
public:
    NiPoint3 Origin;
    NiPoint3 ContactNormal;
    BGSProjectile* pProjectileBase;
    TESObjectREFR* pShooter;
    CombatController* pShooterCombatController;
    void* FromWeapon[2];
    TESAmmo* pFromAmmo;
    uint32_t EquipIndex;
    float fZAngle;
    float fXAngle;
    float fYAngle;
    TESObjectREFR* pHomingTarget;
    TESObjectCELL* pParentCell;
};

class Projectile : public TESObjectREFR {
protected:
    TESBoundObject* HandleAmmoRefLaunch(const ProjectileLaunchData& arData);
public:
    uint8_t unk100[0x78];
    NiPointer<TESObjectREFR> spDroppedRefr;
    uint8_t unk180[0x78];
    BSMagicShaderParticles* pParticles;
};

// src: PC_PDB_2019 0x140fd3680 (Game/Ai/Combat/Projectile.cpp)
TESBoundObject* Projectile::HandleAmmoRefLaunch(const ProjectileLaunchData& arData)
{
    TESBoundObject* pAmmoObject = 0;
    TESObjectREFR* pContainerRef = pPlayer_2->pAmmoContainer;
    if (pContainerRef && arData.pFromAmmo) {
        BSScrapArray<uint32_t> miscItemIndices(pContainerRef->GetInventoryItemCount());
        BGSInventoryList* pList = pContainerRef->pInventoryList;
        uint32_t eformType = (arData.pFromAmmo == AmmoJunkJet_DO_pForm) ? 0x23 : 0x30;
        uint32_t uiitemIndex = 0;
        CollectMiscItems collect(eformType, miscItemIndices, uiitemIndex);
        if (pList) {
            BSAutoReadLock locker(&pList->rwLock);
            BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_e1a4d50e(&pList->data, &collect);
        } else {
            TESContainer* pContainer = TESObjectREFR_HasContainer(pContainerRef);
            if (pContainer) {
                BGSInventoryItem& scratch = BGSInventoryItem::GetScratchItem();
                VisitContainerObject visit(scratch, collect);
                TESContainer_ForEachContainerObject_lambda_b4aa06fd(pContainer, &visit);
            }
        }
        if (miscItemIndices.size) {
            BSAutoWriteLock locker(&pContainerRef->pInventoryList->rwLock);
            const BGSInventoryItem* pItem = pContainerRef->GetInventoryItemAt(miscItemIndices[BSRandom::UnsignedInt(miscItemIndices.size)]);
            TESBoundObject* pObject = 0;
            if (pItem)
                pObject = pItem->pObject;
            pAmmoObject = pObject;
            if (pAmmoObject) {
                if (arData.pFromAmmo == AmmoJunkJet_DO_pForm) {
                    pContainerRef->SetParentCell(arData.pParentCell);
                    NiPoint3 dropPos;
                    dropPos.x = arData.Origin.x;
                    dropPos.y = arData.Origin.y;
                    dropPos.z = arData.Origin.z;
                    RemoveItemData removeData(pAmmoObject, 1, 3);
                    removeData.pDropLoc = &dropPos;
                    spDroppedRefr = 0;
                    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(pContainerRef->RemoveItem(removeData), spDroppedRefr);
                    if (spDroppedRefr) {
                        spDroppedRefr->InitHavok();
                        pParticles = new BSMagicShaderParticles();
                        pParticles->bEnabled = false;
                    }
                    pContainerRef->SetParentCell(0);
                } else {
                    RemoveItemData removeData(pAmmoObject, 1);
                    pContainerRef->RemoveItem(removeData);
                }
            }
        }
    }
    return pAmmoObject;
}
}   // namespace ns_Projectile_HandleAmmoRefLaunch
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x140fd3be0  game/ai/combat/Projectile.cpp:3672
namespace ns_Projectile_IsValidImpact {
class TESObjectREFR;
class Actor;
class BGSProjectile;
class bhkWorld;
class CFilter {
public:
    unsigned uiFilter;
    unsigned Layer() const { return uiFilter & 0x7f; }
};
struct BodyCinfo { char bodyData[0x14]; CFilter collisionFilter; };
template<int IndexBits, int AgeBits> class BSUntypedPointerHandle {
public:
    unsigned iBits;
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectHandle;
extern const ObjectHandle BSUntypedPointerHandle_21_5_hNull;
class BSHandleRefObject : public NiRefObject {
public:
    void Release() {
        if (!(_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff))
            DeleteThis();
    }
};
struct Explosion;
struct ReferenceMethods {
    void* beforeExplosion[0xb4];
    Explosion* (*IsExplosion)(TESObjectREFR*);
    void* beforeDead[11];
    bool (*IsDead)(const TESObjectREFR*, bool);
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    ReferenceMethods* Methods() const { return *reinterpret_cast<ReferenceMethods* const*>(this); }
    ObjectHandle GetHandle();
    char referenceData[0xb8 - 0x30];
    TESObjectCELL* pParentCell;
    char transform[0x20];
    BGSProjectile* pObjectReference;
};
class Actor : public TESObjectREFR {};
struct Explosion { char explosionData[0x590]; ObjectHandle hOwner; };
class Projectile : public TESObjectREFR {
public:
    char projectileData[0x1a8 - 0xe8];
    ObjectHandle hShooter;
    ObjectHandle hDesiredTarget;
    char flightData[0x260 - 0x1b0];
    unsigned long long uiFlags;
    bool HasFlag(unsigned bit) const { return ((uiFlags >> bit) & 1) != 0; }
    __forceinline bool RejectsOtherTarget(TESObjectREFR* collidee) const {
        ObjectHandle target = hDesiredTarget;
        return HasFlag(35) && target.iBits != BSUntypedPointerHandle_21_5_hNull.iBits && collidee->GetHandle().iBits != target.iBits;
    }
protected:
    static bool IsValidImpact(TESObjectREFR*, CFilter, Projectile*, hknpBodyId);
};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer &operator=(T *obj) {
    T *old = ptr;
    if (old != obj) {
      if (obj)
        obj->IncRefCount();
      ptr = obj;
      if (old)
        old->Release();
    }
    return *this;
  }
  NiPointer() : ptr(0) {}
  ~NiPointer() throw() { Release(); }
  T *operator->() const { return ptr; }
  void reset() {
    if (ptr) {
      NiPointer<T> previous;
      previous.ptr = ptr;
      ptr = 0;
    }
  }
  void Release() throw() {
    if (ptr)
      ptr->Release();
  }
};
struct HandleEntry {
  uint32_t iHandleEntryBits;
  NiPointer<BSHandleRefObject> spPointer;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool
  GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
                  NiPointer<T> &spSmartPointerOut) throw();
  static bool GetSmartPointer(
      BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> const &aHandle,
      NiPointer<T> &spSmartPointerOut) throw();
};

// @f4-second-body 0x14000ac90
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> const &aHandle,
    NiPointer<T> &spSmartPointerOut) throw() {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    HandleEntry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.ptr);
    if (!(rEntry.iHandleEntryBits & 0x4000000) ||
        (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut.ptr->m_uiRefCount >> 11) != iIndex) {
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut.reset();
  }
  return spSmartPointerOut.ptr != 0;
}
typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>
    RefHandles;
extern bhkWorld* TESObjectCELL_GetbhkWorld(const TESObjectCELL*);
extern bhkNPCollisionObject* bhkNPCollisionObject_Getbhk_bhkWorld(const bhkWorld*, const hknpBodyId&);
extern bool bhkNPCollisionObject_IsTrigger(const bhkNPCollisionObject*);
extern bool BGSProjectile_CollidesWithSmallTransparentLayer(const BGSProjectile*);
extern const BodyCinfo& bhkPhysicsSystem_GetBodyCinfo(const bhkPhysicsSystem*, unsigned);

extern bool Actor_GetGhost(const Actor*);
extern bool Actor_IsBeingRiddenBy(const Actor*, Actor*);

static inline Actor* AsActor(TESObjectREFR* ref)
{
    if (!ref) return 0;
    return ref->cFormType == 0x41 ? static_cast<Actor*>(ref) : 0;
}

// src: PC_PDB_2019 0x140fd3be0
bool Projectile::IsValidImpact(TESObjectREFR* apCollidee, CFilter aiFilter, Projectile* apProjectile, hknpBodyId aHitBodyId)
{
    bool valid = true;
    bhkNPCollisionObject* collision = 0;
    if (apProjectile) {
        if (apProjectile->pParentCell) {
            collision = bhkNPCollisionObject_Getbhk_bhkWorld(TESObjectCELL_GetbhkWorld(apProjectile->pParentCell), aHitBodyId);
            valid = !collision || !bhkNPCollisionObject_IsTrigger(collision);
        }
        const BGSProjectile* base = apProjectile->pObjectReference;
        if (valid && base && (aiFilter.Layer() == 26 || aiFilter.Layer() == 28) && !BGSProjectile_CollidesWithSmallTransparentLayer(base))
            valid = false;
    }
    if (valid) {
        Actor* actor = AsActor(apCollidee);
        if (actor) {
            if (apProjectile && apProjectile->RejectsOtherTarget(apCollidee))
                valid = false;
            else if (collision && collision->spSystem &&
                bhkPhysicsSystem_GetBodyCinfo(collision->spSystem, collision->uiSystemBodyIdx).collisionFilter.Layer() == 5 &&
                !actor->Methods()->IsDead(actor, false))
                valid = false;

            const ObjectHandle desired = apProjectile ? apProjectile->hDesiredTarget : BSUntypedPointerHandle_21_5_hNull;
            NiPointer<TESObjectREFR> spdesiredTarget;
            RefHandles::GetSmartPointer(desired, spdesiredTarget);
            if (valid) {
                if (Actor_GetGhost(actor) || (spdesiredTarget.ptr && spdesiredTarget.ptr == actor &&
                    apProjectile && apProjectile->HasFlag(34))) {
                    valid = false;
                } else if (apProjectile) {
                    const ObjectHandle shooter = apProjectile->hShooter;
                    NiPointer<TESObjectREFR> spshooter;
                    RefHandles::GetSmartPointer(shooter, spshooter);
                    Actor* rider = AsActor(spshooter.ptr);
                    if (rider == actor || Actor_IsBeingRiddenBy(actor, rider))
                        valid = false;
                }
            }
        } else if (apProjectile && apCollidee) {
            Explosion* explosion = apCollidee->Methods()->IsExplosion(apCollidee);
            if (explosion && explosion->hOwner.iBits != BSUntypedPointerHandle_21_5_hNull.iBits &&
                explosion->hOwner.iBits == apProjectile->hShooter.iBits)
                valid = false;
        }
    }
    return valid;
}
}   // namespace ns_Projectile_IsValidImpact

// @f4 0x140fd4370  game/ai/combat/Projectile.cpp:2231
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_Projectile_HandleHits {
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS
extern const hkSimdFloat32 g_vectorfConstants_34_m128_f32_0;
struct hknpCollisionResult {
  struct BodyInfo {
    hknpBodyId m_bodyId;
    hknpMaterialId m_shapeMaterialId;
    hkPadSpu<unsigned> m_shapeKey;
    hkPadSpu<unsigned> m_shapeCollisionFilterInfo;
    hkPadSpu<hkUlong> m_shapeUserData;
  };
  hkVector4f m_position;
  hkVector4f m_normal;
  hkPadSpu<float> m_fraction;
  BodyInfo m_queryBodyInfo;
  BodyInfo m_hitBodyInfo;
  unsigned m_queryType;
  hkPadSpu<unsigned> m_hitResult;
  hknpCollisionResult() { reset(); }
  void reset() {
    m_queryType = 0;
    m_position.setZero();
    m_normal.setZero();
    m_fraction = 3.40282e38f;
    m_queryBodyInfo.m_bodyId = hknpBodyId::invalid();
    m_queryBodyInfo.m_shapeKey = ~0u;
    m_queryBodyInfo.m_shapeMaterialId = hknpMaterialId::invalid();
    m_queryBodyInfo.m_shapeCollisionFilterInfo = 0;
    m_queryBodyInfo.m_shapeUserData = 0;
    m_hitBodyInfo.m_bodyId = hknpBodyId::invalid();
    m_hitBodyInfo.m_shapeKey = ~0u;
    m_hitBodyInfo.m_shapeMaterialId = hknpMaterialId::invalid();
    m_hitBodyInfo.m_shapeCollisionFilterInfo = 0;
    m_hitBodyInfo.m_shapeUserData = 0;
    m_hitResult = 0;
  }
};

class hknpCollisionQueryCollector : public hkBaseObject {
public:
  hknpCollisionQueryCollector() : m_hints(0) {}
  virtual void reset() = 0;
  virtual void addHit(const hknpCollisionResult &) = 0;
  virtual bool hasHit() const = 0;
  virtual int getNumHits() const = 0;
  virtual const hknpCollisionResult *getHits() const = 0;
  unsigned m_hints;
  hkSimdFloat32 m_earlyOutThreshold;
};
class hknpAllHitsCollector : public hknpCollisionQueryCollector {
public:
  void addHit(const hknpCollisionResult &);
  bool hasHit() const;
  int getNumHits() const;
  const hknpCollisionResult *getHits() const;
  hkInplaceArray<hknpCollisionResult, 10> m_hits;

  __forceinline hknpAllHitsCollector() { reset(); }
  ~hknpAllHitsCollector() { reset(); }
  void reset() {
    m_hits.clear();
    m_earlyOutThreshold = g_vectorfConstants_34_m128_f32_0;
  }
};
class NiAVObject;
class CFilter {
public:
  unsigned value;
};
struct hknpRayCastQueryResult : public hknpCollisionResult {};
class hknpBSWorld;
class bhkPickData {
public:
  struct RayQueryStorage {
    hkVector4f query[6];
  };
  RayQueryStorage npCastQuery;
  hknpRayCastQueryResult npResult;
  hkRefPtr<const hknpBSWorld> spCastWorld;
  unsigned __int64 CustomCollideLayers;
  hknpCollisionQueryCollector *pnpCollector;
  unsigned eCollectorType;
  bool IncrementPickTime, AllowFailedPicks, bPickFailed;
  bhkPickData(CFilter, const NiPoint3 &, const NiPoint3 &);
  void SortAllCollectorHits();
  float GetHitFraction(const hknpRayCastQueryResult &) const;
};
struct PickVisitor {
  bool *ignoreHead;
  bhkPickData *pickData;
  bool *finished;
};
extern unsigned BSVisit_TraverseScenegraphNPCollision_lambda_3951ba7e(NiAVObject *, PickVisitor *);
struct hknpShapeCastQueryResult : hknpCollisionResult {};
struct SurfaceMaterial {
  char properties[16];
  bool useRaycast;
  char response[63];
};
struct hknpMaterialLibrary {
  char settings[40];
  SurfaceMaterial *materials;
};
class hknpBSWorld : public hkReferencedObject {
public:
  char simulation[0x5b8];
  hknpMaterialLibrary *materials;
  char managers[0xc0];
  hknpThreadSafetyCheck check;
  hknpMaterialLibrary *GetMaterialLibrary() {
    struct Scope {
      hknpThreadSafetyCheck &check;
      Scope(hknpThreadSafetyCheck &c) : check(c) { check.acquireReadAccess(); }
      ~Scope() { check.releaseReadAccess(); }
    } guard(check);
    return materials;
  }
  bool needsRaycast(hknpMaterialId material) {
    return GetMaterialLibrary()->materials[material.value()].useRaycast;
  }
};
class bhkWorld {
public:
  char worldState[0x60];
  hknpBSWorld *spWorldNP;
};

class BGSProjectile;
class NiNode;
class NiAVObject {
public:
  struct Methods {
    void *objectMethods[4];
    NiNode *(*asNode)(NiAVObject *);
  } *methods;
};
class bhkNPCollisionObject {
public:
  char objectState[16];
  NiAVObject *sceneObject;
  NiNode *AsNode() { return sceneObject ? sceneObject->methods->asNode(sceneObject) : 0; }
};
struct ReferenceMethods {
  void *formMethods[0x8b];
  NiAVObject *(*get3D)(TESObjectREFR *, bool);
};
class BGSMaterialType {
public:
  char form[0x68];
  unsigned materialID;
};
class Projectile : public TESObjectREFR {
public:
  // Two aligned contact vectors give each record a 64-byte stride.
  struct __declspec(align(16)) ImpactCreation {
    NiPoint3A ContactPoint, ContactNormal;
    TESObjectREFR *pCollidee;
    CFilter CollisionFilter;
    hknpBodyId CollisionBodyId;
    unsigned iCollisionShapeKey;
    bool bSpellCast, bBackface, bTrigger;
  };
  struct Methods {
    void *referenceMethods[0xdc];
    bool (*getKillOnCollision)(Projectile *);
    void *projectileQueries[2];
    bool (*getAllowMovement)(Projectile *);
    unsigned (*getCollisionGroup)(Projectile *);
    void *projectileActions[3];
    unsigned (*addImpact)(Projectile *, const ImpactCreation &);
  };
  const Methods *dispatch() const { return *reinterpret_cast<const Methods *const *>(this); }
  char projectileState[0x150];
  unsigned __int64 uiFlags;

protected:
  virtual bool HandleHits(const hknpAllHitsCollector &, const NiPoint3 &, const NiPoint3 &);
};
extern float fProjectileDefaultWaterSplashSize_uValue_str;
extern TaskQueueInterface *TaskQueueInterface_pInstance;
extern const __m128 vHk2BSScaleSC_Projectile, xmm_bf800000bf800000bf800000bf800000;
extern void Projectile_ImpactCreation_ctor(Projectile::ImpactCreation *, TESObjectREFR *, const hknpCollisionResult &,
                          bool);
extern class bhkWorld *TESObjectCELL_GetbhkWorld(TESObjectCELL const *self);
// The layer query returns the 32-bit collision layer enum.
extern int BGSProjectile_GetCollisionLayer(BGSProjectile const *self);
extern class TESObjectREFR *TESHavokUtilities_FindBodyIdRef(class hknpBSWorld const &arWorld, struct hknpBodyId aBodyId);
extern bool Projectile_IsValidImpact(class TESObjectREFR *apCollidee, class CFilter aiFilter,
                          class Projectile *apProjectile, struct hknpBodyId aHitBodyId);
extern class bhkNPCollisionObject *bhkNPCollisionObject_Getbhk_bhkWorld(class bhkWorld const *apWorld,
                                                 struct hknpBodyId const &aBodyId);
extern bool bhkUtilFunctions_IsShapecastResultBackfaceHit(struct hknpShapeCastQueryResult const &arResult,
                          class bhkWorld const &arWorld);
// The limb enum occupies a 32-bit argument slot and receives the sentinel -1.
extern class BGSMaterialType *Projectile_GetMaterialAtImpact_CFilter(Projectile *self, class TESObjectREFR *apTargetRef,
                                            class NiPoint3 const &arHitLocation,
                                            class CFilter aCollisionFilter, struct hknpBodyId aBodyId,
                                            unsigned int aShapeKey, class NiNode *apClosestBone,
                                            int aeDamagedLimb);
// Both calls take the low seven filter bits as a 32-bit layer enum.
extern bool Projectile_HandleSpellCollision(Projectile *self, class TESObjectREFR *apTargetRef,
                          class NiPoint3 const &arHitLocation, class NiPoint3 const &arHitNormal,
                          int aeCollisionLayer, unsigned int auiMaterial);
extern void TaskQueueInterface_QueueWaterSplashEffects(TaskQueueInterface *self, float afSplashingBodySize,
                          class NiPoint3 const &aSplashLocation);
extern bool Projectile_CheckTriggerBox(Projectile *self, class TESObjectREFR *apTarget, int aeCollisionLayer);
extern void Projectile_Kill(Projectile *self);

static __forceinline bool PickActor(TESObjectREFR *actor, bhkPickData &actorPick, bool ignoreHead) {
  NiAVObject *root = (*reinterpret_cast<ReferenceMethods **>(actor))->get3D(actor, false);
  bool finished = false;
  PickVisitor visitor = {&ignoreHead, &actorPick, &finished};
  BSVisit_TraverseScenegraphNPCollision_lambda_3951ba7e(root, &visitor);
  actorPick.SortAllCollectorHits();
  return finished;
}
// src: PC_PDB_2019 0x140fd4370
bool Projectile::HandleHits(const hknpAllHitsCollector &arCollector, const NiPoint3 &arFrom,
                            const NiPoint3 &arTo) {
  bool allowMovement = true;
  bhkWorld *world = pParentCell ? TESObjectCELL_GetbhkWorld(pParentCell) : 0;
  for (int i = 0; allowMovement && i < arCollector.getNumHits(); ++i) {
    const hknpCollisionResult *hit = &arCollector.getHits()[i];
    unsigned filter = hit->m_hitBodyInfo.m_shapeCollisionFilterInfo;
    if ((filter >> 16) == dispatch()->getCollisionGroup(this))
      continue;
    bool useRaycast =
        (filter & 127) == 8 && world->spWorldNP->needsRaycast(hit->m_hitBodyInfo.m_shapeMaterialId);
    hknpRayCastQueryResult raycastHit;
    // Both contact vectors use aligned full-width stores.
    __declspec(align(16)) NiPoint3A impactHitLocation, impactHitNormal;
    NiNode *bone = 0;
    if (useRaycast) {
      unsigned layer = BGSProjectile_GetCollisionLayer(reinterpret_cast<const BGSProjectile *>(data.pObjectReference));
      CFilter pickFilter = {(layer & 127) | (dispatch()->getCollisionGroup(this) << 16)};
      bhkPickData actorPick(pickFilter, arFrom, arTo);
      hknpAllHitsCollector rayCollector;
      actorPick.pnpCollector = &rayCollector;
      actorPick.eCollectorType = 0;
      TESObjectREFR *actor = TESHavokUtilities_FindBodyIdRef(*world->spWorldNP, hit->m_hitBodyInfo.m_bodyId);
      if (actor) {
        if (PickActor(actor, actorPick, false)) {
          for (int j = 0; j < rayCollector.m_hits.getSize(); ++j) {
            hknpRayCastQueryResult currHit =
                static_cast<const hknpRayCastQueryResult &>(rayCollector.m_hits[j]);
            CFilter impactFilter = {currHit.m_hitBodyInfo.m_shapeCollisionFilterInfo};
            if (!Projectile_IsValidImpact(actor, impactFilter, this, currHit.m_hitBodyInfo.m_bodyId))
              continue;
            bhkNPCollisionObject *object =
                bhkNPCollisionObject_Getbhk_bhkWorld(world, hknpBodyId(currHit.m_hitBodyInfo.m_bodyId));
            bone = object ? object->AsNode() : 0;
            raycastHit = currHit;
            NiPoint3 delta = arTo - arFrom;
            impactHitLocation = arFrom + delta * actorPick.GetHitFraction(raycastHit);
            impactHitNormal = raycastHit.m_normal.m_quad;
            break;
          }
        }
      }
    } else {
      const hknpShapeCastQueryResult *__restrict result =
          static_cast<const hknpShapeCastQueryResult *>(hit);
      const __m128 position = _mm_mul_ps(vHk2BSScaleSC_Projectile, result->m_position.m_quad);
      const __m128 normal = result->m_normal.m_quad;
      impactHitLocation = position;
      impactHitNormal = normal;
      if (bhkUtilFunctions_IsShapecastResultBackfaceHit(*result, *world))
        impactHitNormal = _mm_mul_ps(normal, xmm_bf800000bf800000bf800000bf800000);
    }
    if (raycastHit.m_hitBodyInfo.m_bodyId.isValid())
      hit = &raycastHit;
    else if (useRaycast)
      continue;
    if (!hit->m_hitBodyInfo.m_bodyId.isValid())
      continue;
    TESObjectREFR *target = TESHavokUtilities_FindBodyIdRef(*world->spWorldNP, hit->m_hitBodyInfo.m_bodyId);
    CFilter impactFilter = {hit->m_hitBodyInfo.m_shapeCollisionFilterInfo};
    BGSMaterialType *material =
        Projectile_GetMaterialAtImpact_CFilter(this, target, impactHitLocation, impactFilter, hit->m_hitBodyInfo.m_bodyId,
                      hit->m_hitBodyInfo.m_shapeKey, bone, -1);
    unsigned materialID = material ? material->materialID : 0;
    unsigned layer = impactFilter.value & 127;
    bool spell = Projectile_HandleSpellCollision(this, target, impactHitLocation, impactHitNormal, layer, materialID);
    ImpactCreation impactCData;
    Projectile_ImpactCreation_ctor(&impactCData, target, *hit, spell);
    bool added = dispatch()->addImpact(this, impactCData) != ~0u;
    if (!added && layer == 11 && !(static_cast<unsigned char>(uiFlags >> 40) & 1)) {
      uiFlags |= 1ull << 40;
      TaskQueueInterface_QueueWaterSplashEffects(TaskQueueInterface_pInstance, fProjectileDefaultWaterSplashSize_uValue_str, impactHitLocation);
    }
    if (!added && target) {
      Projectile_CheckTriggerBox(this, target, layer);
    } else {
      allowMovement = dispatch()->getAllowMovement(this);
      if (dispatch()->getKillOnCollision(this))
        Projectile_Kill(this);
    }
  }
  return allowMovement;
}
}   // namespace ns_Projectile_HandleHits
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x140fd4ad0  game/ai/combat/Projectile.cpp:2138
namespace ns_Projectile_HandleSpellCollision {
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> ObjectRefHandle;
struct HandleEntry {
  unsigned iHandleEntryBits;
  NiPointer<BSHandleRefObject> spPointer;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// The handle lookup takes the input handle and output reference without a manager object.
// @f4-second-body 0x14000ac90
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const ObjectRefHandle &aHandle, NiPointer<TESObjectREFR> &spSmartPointerOut) {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
      const unsigned int iIndex = iBits & 0x1fffff;
      const unsigned int iAge = iBits & 0x3e00000;
      HandleEntry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
      spSmartPointerOut = static_cast<TESObjectREFR *>(static_cast<BSHandleRefObject *>(rEntry.spPointer));
      if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
          (spSmartPointerOut->m_uiRefCount >> 11) != iIndex)
          spSmartPointerOut = nullptr;
  } else {
      spSmartPointerOut = nullptr;
  }
  return spSmartPointerOut != nullptr;
}

class TESAmmo;
class EnchantmentItem;
class MagicCaster;
struct CasterMethods {
  void *lifetime[2];
  void (*CastSpellImmediate)(MagicCaster *, EnchantmentItem *, bool, Actor *,
                             float, bool, float, TESObjectREFR *);
};
class MagicCaster {
public:
  CasterMethods *methods;
};
struct MagicMethods {
  void *formMethods[105];
  int (*GetCastingType)(const EnchantmentItem *);
  void *SetCastingType;
  int (*GetDelivery)(const EnchantmentItem *);
};
class EnchantmentItem {
public:
  MagicMethods *methods;
};
// The actor dispatch table extends the form slots through GetMagicCaster.
struct RefMethods {
  void *referenceMethods[124];
  MagicCaster *(*GetMagicCaster)(TESObjectREFR *, int);
};
inline MagicCaster *GetMagicCaster(Actor *actor, int source) {
  return (*reinterpret_cast<RefMethods **>(actor))->GetMagicCaster(actor, source);
}
inline Actor *AsActor(TESObjectREFR *obj) {
  return obj ? (obj->cFormType == 65 ? static_cast<Actor *>(obj) : 0) : 0;
}

struct ApplyEnchantment {
  Actor *const &target;
  __forceinline void operator()(EnchantmentItem *item) const {
    if (item && item->methods->GetCastingType(item) == 1 &&
        item->methods->GetDelivery(item) == 1) {
      MagicCaster *caster = GetMagicCaster(target, 3);
      caster->methods->CastSpellImmediate(caster, item, false, target,
                                          1.0f, false, 0.0f, 0);
    }
  }
};

class TESEnchantableForm {
public:
  virtual ~TESEnchantableForm();
  EnchantmentItem *formEnchanting;
};
struct EnchantmentArray : BSTArray<EnchantmentItem *, BSTArrayHeapAllocator> {
  struct Iterator {
    EnchantmentItem **current;
    Iterator(EnchantmentItem **first) : current(first) {}
    EnchantmentItem *operator*() const { return *current; }
    void operator++() { ++current; }
    bool operator!=(const Iterator &other) const { return current != other.current; }
  };
  bool empty() const { return size == 0; }
  Iterator begin() const {
    return empty() ? 0 : static_cast<EnchantmentItem **>(data);
  }
  Iterator end() const {
    return empty() ? 0 : static_cast<EnchantmentItem **>(data) + size;
  }
};
class InstanceData;
struct InstanceMethods {
  void *dataMethods[7];
  EnchantmentArray *(*GetEnchantments)(InstanceData *);
};
class InstanceData {
public:
  InstanceMethods *methods;
};
struct WeaponMethods {
  void *formMethods[87];
  InstanceData *(*GetBaseInstanceData)(TESForm *);
};
class BGSExplosion {
public:
  char formAndData[0x134];
  unsigned flags;
  bool ignoreArea() const { return ((flags >> 7) & 1) != 0; }
};
class TESObjectWEAP : public TESForm {
public:
  InstanceData *GetBaseInstanceData() {
    return (*reinterpret_cast<WeaponMethods **>(this))->GetBaseInstanceData(this);
  }
};
template<class T> class BGSObjectInstanceT {
public:
  T *pObject;
  InstanceData *spInstanceData;
};
enum COL_LAYER : int;
class Projectile : public TESObjectREFR {
public:
  class ImpactData;
  char impactsAndMovement[0x98];
  ObjectRefHandle hShooter, hDesiredTarget;
  char hSndHandle[8];
  char hSndCountdown[8];
  BGSExplosion *pExplosion;
  MagicItem *pSpell;
  char effectAndArt[0x48];
  float fPower, fSpeedMult, fRange, fAge;
  float fDamage, fAlpha, fExplosionTimer, fBlinkTimer;
  BGSObjectInstanceT<TESObjectWEAP> WeaponSource;
  TESAmmo *pAmmoSource;
  unsigned EquipIndex;
  float fDistanceMoved, fMovementDelta, fScale;
  uint64_t uiFlags;
  bool ignoreSpellCollision() const { return ((uiFlags >> 17) & 1) != 0; }

protected:
  bool HandleSpellCollision(TESObjectREFR *, const NiPoint3 &, const NiPoint3 &,
                            COL_LAYER, unsigned);
  void CastSpell(TESObjectREFR *, const NiPoint3 &, float, float);
  void SpawnCollisionEffects(TESObjectREFR *, const NiPoint3 &,
                             const NiPoint3 &, unsigned, bool, ImpactData *);
};
// src: PC_PDB_2019 0x140fd4ad0
bool Projectile::HandleSpellCollision(TESObjectREFR *apTargetRef,
                                      const NiPoint3 &arHitLocation,
                                      const NiPoint3 &arHitNormal,
                                      COL_LAYER aeCollisionLayer,
                                      unsigned auiMaterial) {
  bool handled = false;
  if (!ignoreSpellCollision()) {
    Actor *ptargetActor = AsActor(apTargetRef);

    NiPointer<TESObjectREFR> spshooter;
    ObjectRefHandle shooterHandle = hShooter;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(shooterHandle, spshooter);
    Actor *shooterActor = AsActor(spshooter);
    if (pSpell) {
      float area = -1.0f;
      if (pExplosion && pExplosion->ignoreArea())
        area = 0.0f;
      handled = true;
      CastSpell(apTargetRef, arHitLocation, -1.0f, area);
      if (aeCollisionLayer != L_TRIGGER && aeCollisionLayer != L_PROJECTILEZONE &&
          aeCollisionLayer != L_GASTRAP)
        SpawnCollisionEffects(apTargetRef, arHitLocation, arHitNormal,
                              auiMaterial, false, 0);
    } else if (WeaponSource.pObject && spshooter && !shooterActor &&
               ptargetActor) {
      InstanceData *data = WeaponSource.spInstanceData;
      if (!data)
        data = WeaponSource.pObject->GetBaseInstanceData();
      TESForm *source = WeaponSource.pObject;
      TESEnchantableForm *enchanted = dynamic_cast<TESEnchantableForm *>(source);
      if (enchanted) {
        ApplyEnchantment apply = { ptargetActor };
        EnchantmentArray *items =
            data ? data->methods->GetEnchantments(data) : 0;
        if (items) {
          for (EnchantmentItem *item : *items)
            apply(item);
        }
        apply(enchanted->formEnchanting);
      }
    }
  }
  return handled;
}
}   // namespace ns_Projectile_HandleSpellCollision

// @f4 0x140fd5070  game/ai/combat/Projectile.cpp:5164
namespace ns_Projectile_CheckTriggerBox {
class HandleManager;
class TESFileArray;
class TESObjectCELL;
class bhkNPCollisionObject;
class NiLight;
class NiNode;
class NiAVObject;
class QueuedFile;
class BGSExplosion;
class EffectSetting;
class BSMagicShaderParticles;
class TESAmmo;
class TBO_InstanceData;
class Projectile;
class TESObjectREFR;

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteObject();  // name is a guess (slot 1, called when the count reaches zero)

    unsigned int uiRefCount;    // +08 name is a guess
};

// The low 10 bits of the count are references, the rest are handle data.
class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement((long*)&uiRefCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement((long*)&uiRefCount) & 0x3FF) == 0)
            DeleteObject();
    }
};

template <class T>
class NiPointer
{
public:
    T* m_pObject;

    NiPointer() : m_pObject(0) {}
    NiPointer(T* apObject) : m_pObject(apObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        T* pObject = m_pObject;
        if (pObject)
            pObject->DecRefCount();
    }
    NiPointer& operator=(T* const& apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOld = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }
};

class __declspec(align(16)) NiPoint3A : public NiPoint3
{
};

class __declspec(align(16)) NiPoint4
{
public:
    float x;
    float y;
    float z;
    float w;
};



template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    enum
    {
        INDEX_MASK = (1u << INDEX_BITS) - 1,
        AGE_MASK = ((1u << AGE_BITS) - 1) << INDEX_BITS,
        IN_USE_BIT = 1u << (INDEX_BITS + AGE_BITS)
    };

    uint32_t uiHandle;   // name is a guess
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
public:
    template <class U>
    BSPointerHandle(const BSPointerHandle<U, Handle>& arHandle) : Handle(arHandle) {}
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
};

template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

template <class Event>
class BSTEventSource
{
public:
    BSSpinLock mLock;
    BSTArray<BSTEventSink<Event>*> pSinksA;
    BSTArray<BSTEventSink<Event>*> pPendingRegistersA;
    BSTArray<BSTEventSink<Event>*> pPendingUnregistersA;
    unsigned char cNotifying;
};

class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
};



class BSActiveGraphIfInactiveEvent;
class BSAnimationGraphEvent;
namespace BGSInventoryListEvent { class Event; }
namespace ActorValueEvents { class ActorValueChangedEvent; }

struct TESFileContainer { const TESFileArray* pSourceFiles; };  // member name inferred

class TESForm
{
public:
    virtual ~TESForm();
    // Placeholders for TESForm virtual slots this function does not use (keep the slot offsets).
    virtual void UnknownVirtual008(), UnknownVirtual010(), UnknownVirtual018(), UnknownVirtual020(), UnknownVirtual028(), UnknownVirtual030();
    virtual void UnknownVirtual038(), UnknownVirtual040(), UnknownVirtual048(), UnknownVirtual050(), UnknownVirtual058(), UnknownVirtual060();
    virtual void UnknownVirtual068(), UnknownVirtual070(), UnknownVirtual078(), UnknownVirtual080(), UnknownVirtual088(), UnknownVirtual090();
    virtual void UnknownVirtual098(), UnknownVirtual0A0(), UnknownVirtual0A8(), UnknownVirtual0B0(), UnknownVirtual0B8(), UnknownVirtual0C0();
    virtual void UnknownVirtual0C8(), UnknownVirtual0D0(), UnknownVirtual0D8(), UnknownVirtual0E0(), UnknownVirtual0E8(), UnknownVirtual0F0();
    virtual void UnknownVirtual0F8(), UnknownVirtual100(), UnknownVirtual108(), UnknownVirtual110(), UnknownVirtual118(), UnknownVirtual120();
    virtual void UnknownVirtual128(), UnknownVirtual130(), UnknownVirtual138(), UnknownVirtual140(), UnknownVirtual148(), UnknownVirtual150();
    virtual void UnknownVirtual158(), UnknownVirtual160(), UnknownVirtual168(), UnknownVirtual170(), UnknownVirtual178(), UnknownVirtual180();
    virtual void UnknownVirtual188(), UnknownVirtual190(), UnknownVirtual198(), UnknownVirtual1A0(), UnknownVirtual1A8(), UnknownVirtual1B0();
    virtual void UnknownVirtual1B8(), UnknownVirtual1C0(), UnknownVirtual1C8(), UnknownVirtual1D0(), UnknownVirtual1D8(), UnknownVirtual1E0();
    virtual void UnknownVirtual1E8(), UnknownVirtual1F0(), UnknownVirtual1F8(), UnknownVirtual200(), UnknownVirtual208(), UnknownVirtual210();
    virtual void UnknownVirtual218(), UnknownVirtual220(), UnknownVirtual228(), UnknownVirtual230(), UnknownVirtual238(), UnknownVirtual240();
    virtual void UnknownVirtual248();

    TESFileContainer SourceFiles;     // +08
    unsigned int iFormFlags;          // +10
    unsigned int iFormID;             // +14
    unsigned short sInGameFormFlags;  // +18
    unsigned char cFormType;          // +1A

    unsigned int GetFormID() const { return iFormID; }
};

class TESBoundObject : public TESForm {};

// Collision layer indices; the names are the game's own layer name strings, in their order.
enum COL_LAYER
{
    L_TRIGGER = 12,
    L_PROJECTILEZONE = 23,
    L_GASTRAP = 24
};

class TESDescription
{
public:
    virtual ~TESDescription();

    unsigned int uiFileOffset;        // +08
    unsigned int uiChunkOffset;       // +0C
    uint64_t DescriptionText;         // +10 BGSLocalizedStringDL, not used here
};

// Layout from the constructor and Load (0x1404a6c00, 0x1404a6d00).
class BGSCollisionLayer : public TESForm, public TESDescription
{
public:
    COL_LAYER eCollisionIdx;          // +38 read by BGSProjectile::GetCollisionLayer
    unsigned int uiUnknown3C;         // meaning unknown
    unsigned int uiFlags;             // +40 name is a guess
};

// Only the member this function reads. +138 is the layer that BGSProjectile::GetCollisionLayer reads.
class BGSProjectile : public TESBoundObject
{
public:
    uint64_t uiUnknown020;            // meaning unknown
    uint64_t uiUnknown028;            // meaning unknown
    uint64_t uiUnknown030;            // meaning unknown
    uint64_t uiUnknown038;            // meaning unknown
    uint64_t uiUnknown040;            // meaning unknown
    uint64_t uiUnknown048;            // meaning unknown
    uint64_t uiUnknown050;            // meaning unknown
    uint64_t uiUnknown058;            // meaning unknown
    uint64_t uiUnknown060;            // meaning unknown
    uint64_t uiUnknown068;            // meaning unknown
    uint64_t uiUnknown070;            // meaning unknown
    uint64_t uiUnknown078;            // meaning unknown
    uint64_t uiUnknown080;            // meaning unknown
    uint64_t uiUnknown088;            // meaning unknown
    uint64_t uiUnknown090;            // meaning unknown
    uint64_t uiUnknown098;            // meaning unknown
    uint64_t uiUnknown0A0;            // meaning unknown
    uint64_t uiUnknown0A8;            // meaning unknown
    uint64_t uiUnknown0B0;            // meaning unknown
    uint64_t uiUnknown0B8;            // meaning unknown
    uint64_t uiUnknown0C0;            // meaning unknown
    uint64_t uiUnknown0C8;            // meaning unknown
    uint64_t uiUnknown0D0;            // meaning unknown
    uint64_t uiUnknown0D8;            // meaning unknown
    uint64_t uiUnknown0E0;            // meaning unknown
    uint64_t uiUnknown0E8;            // meaning unknown
    uint64_t uiUnknown0F0;            // meaning unknown
    uint64_t uiUnknown0F8;            // meaning unknown
    uint64_t uiUnknown100;            // meaning unknown
    uint64_t uiUnknown108;            // meaning unknown
    uint64_t uiUnknown110;            // meaning unknown
    uint64_t uiUnknown118;            // meaning unknown
    uint64_t uiUnknown120;            // meaning unknown
    uint64_t uiUnknown128;            // meaning unknown
    uint64_t uiUnknown130;            // meaning unknown
    BGSCollisionLayer* pCollisionLayer;  // +138 name is a guess
};

class TESObjectWEAP : public TESForm {};
class MagicItem : public TESForm {};

struct OBJ_REFR
{
    NiPoint3A Angle;                  // +00 guess
    NiPoint3A Location;               // +10 guess
    TESBoundObject* pObjectReference; // +20 name is a guess (the base object)
};

class ActorCause
{
public:
    BSPointerHandle<Actor> hActor;
    NiPoint3 kOrigin;
    int iActorCauseID;
    int iRefCount;
};

class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase,
                      public ActorValueOwner,
                      public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
public:
    // Placeholders for TESObjectREFR virtual slots this function does not use (keep the slot offsets).
    virtual void UnknownVirtual250(), UnknownVirtual258(), UnknownVirtual260(), UnknownVirtual268(), UnknownVirtual270(), UnknownVirtual278();
    virtual void UnknownVirtual280(), UnknownVirtual288(), UnknownVirtual290(), UnknownVirtual298(), UnknownVirtual2A0(), UnknownVirtual2A8();
    virtual void UnknownVirtual2B0(), UnknownVirtual2B8(), UnknownVirtual2C0(), UnknownVirtual2C8(), UnknownVirtual2D0(), UnknownVirtual2D8();
    virtual void UnknownVirtual2E0(), UnknownVirtual2E8(), UnknownVirtual2F0(), UnknownVirtual2F8(), UnknownVirtual300(), UnknownVirtual308();
    virtual void UnknownVirtual310(), UnknownVirtual318(), UnknownVirtual320(), UnknownVirtual328();
    virtual ActorCause* GetActorCause() const;  // name is a guess (returns spActorCause in Projectile)
    virtual void UnknownVirtual338(), UnknownVirtual340(), UnknownVirtual348(), UnknownVirtual350(), UnknownVirtual358(), UnknownVirtual360();
    virtual void UnknownVirtual368(), UnknownVirtual370(), UnknownVirtual378(), UnknownVirtual380(), UnknownVirtual388(), UnknownVirtual390();
    virtual void UnknownVirtual398(), UnknownVirtual3A0(), UnknownVirtual3A8(), UnknownVirtual3B0(), UnknownVirtual3B8(), UnknownVirtual3C0();
    virtual void UnknownVirtual3C8(), UnknownVirtual3D0(), UnknownVirtual3D8(), UnknownVirtual3E0(), UnknownVirtual3E8(), UnknownVirtual3F0();
    virtual void UnknownVirtual3F8(), UnknownVirtual400(), UnknownVirtual408(), UnknownVirtual410(), UnknownVirtual418(), UnknownVirtual420();
    virtual void UnknownVirtual428(), UnknownVirtual430(), UnknownVirtual438(), UnknownVirtual440(), UnknownVirtual448(), UnknownVirtual450();
    virtual void UnknownVirtual458(), UnknownVirtual460(), UnknownVirtual468(), UnknownVirtual470(), UnknownVirtual478(), UnknownVirtual480();
    virtual void UnknownVirtual488(), UnknownVirtual490(), UnknownVirtual498(), UnknownVirtual4A0(), UnknownVirtual4A8(), UnknownVirtual4B0();
    virtual void UnknownVirtual4B8(), UnknownVirtual4C0(), UnknownVirtual4C8(), UnknownVirtual4D0(), UnknownVirtual4D8(), UnknownVirtual4E0();
    virtual void UnknownVirtual4E8(), UnknownVirtual4F0(), UnknownVirtual4F8(), UnknownVirtual500(), UnknownVirtual508(), UnknownVirtual510();
    virtual void UnknownVirtual518(), UnknownVirtual520(), UnknownVirtual528(), UnknownVirtual530(), UnknownVirtual538(), UnknownVirtual540();
    virtual void UnknownVirtual548(), UnknownVirtual550(), UnknownVirtual558(), UnknownVirtual560(), UnknownVirtual568(), UnknownVirtual570();
    virtual void UnknownVirtual578(), UnknownVirtual580(), UnknownVirtual588(), UnknownVirtual590(), UnknownVirtual598(), UnknownVirtual5A0();
    virtual void UnknownVirtual5A8();
    virtual Projectile* IsProjectile();  // name is a guess (null here, this in Projectile)
    virtual void UnknownVirtual5B8(), UnknownVirtual5C0(), UnknownVirtual5C8(), UnknownVirtual5D0(), UnknownVirtual5D8(), UnknownVirtual5E0();
    virtual void UnknownVirtual5E8(), UnknownVirtual5F0(), UnknownVirtual5F8(), UnknownVirtual600(), UnknownVirtual608(), UnknownVirtual610();
    virtual void UnknownVirtual618(), UnknownVirtual620(), UnknownVirtual628();

    TESObjectCELL* pParentCell;       // +B8
    OBJ_REFR data;                    // +C0
    uint64_t pLoadedData;             // +F0 LOADED_REF_DATA*, not used here
    uint64_t pInventoryList;          // +F8 BGSInventoryList*, not used here
    uint64_t spExtraList;             // +100 BSTSmartPointer<ExtraDataList>, not used here
    unsigned short usRefScale;        // +108
    unsigned char eModelState;        // +10A
    bool bPredestroyed;               // +10B
};

// One slot of the global reference handle table (names are guesses).
struct HandleEntry
{
    uint32_t uiBits;             // +0x00 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;  // +0x08
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];  // the handle table of HandleManager

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Inline in the engine header; the game keeps an out-of-line copy of it per type.
    static bool GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& aspObject)
    {
        typedef BSUntypedPointerHandle<21, 5> Handle;
        uint32_t uiHandle = ahHandle.uiHandle;
        if (uiHandle)
        {
            uint32_t uiIndex = uiHandle & Handle::INDEX_MASK;
            uint32_t uiAge = uiHandle & Handle::AGE_MASK;
            HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            aspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.uiBits & Handle::IN_USE_BIT) || (rEntry.uiBits & Handle::AGE_MASK) != uiAge
                || (static_cast<uint32_t>(aspObject->uiRefCount) >> 11) != uiIndex)
                aspObject = 0;
        }
        else
        {
            aspObject = 0;
        }
        return aspObject != 0;
    }
};

extern const BSPointerHandle<TESObjectREFR> BSUntypedPointerHandle_21_5_hNull;   // the invalid reference handle

class BSFixedString
{
public:
    static const BSFixedString& QEmptyString();

    const char* pData;  // name is a guess
};

namespace TESObjectREFR_Events
{
void SendHit(const NiPointer<TESObjectREFR>& arspTarget, const NiPointer<TESObjectREFR>& arspCause,
             unsigned int auiSourceFormID, unsigned int auiProjectileFormID, const BSFixedString& arMaterialName);
}

class TESTrapListener
{
public:
    static bool CheckTargetValid(TESObjectREFR* apTarget, TESObjectREFR* apTrap);
};


namespace MagicSystem { enum CastingSource { CS_LEFT_HAND = 0 }; }      // enumerator name is a guess
namespace BGSBodyPartDefs { enum LIMB_ENUM { LIMB_NONE = -1 }; }        // enumerator name is a guess

class BGSObjectInstance
{
public:
    TESForm* pObject;                 // +00
    uint64_t spInstanceData;          // +08 BSTSmartPointer<TBO_InstanceData>, not used here
};

template <class T>
class BGSObjectInstanceT : public BGSObjectInstance
{
};

class Projectile : public TESObjectREFR
{
public:
    struct ImpactData;

    // Placeholders for Projectile virtual slots this function does not use (keep the slot offsets).
    virtual void UnknownVirtual630(), UnknownVirtual638(), UnknownVirtual640(), UnknownVirtual648(), UnknownVirtual650(), UnknownVirtual658();
    virtual void UnknownVirtual660(), UnknownVirtual668(), UnknownVirtual670(), UnknownVirtual678(), UnknownVirtual680(), UnknownVirtual688();
    virtual void UnknownVirtual690(), UnknownVirtual698(), UnknownVirtual6A0(), UnknownVirtual6A8(), UnknownVirtual6B0(), UnknownVirtual6B8();
    virtual void UnknownVirtual6C0(), UnknownVirtual6C8(), UnknownVirtual6D0(), UnknownVirtual6D8(), UnknownVirtual6E0(), UnknownVirtual6E8();
    virtual void UnknownVirtual6F0(), UnknownVirtual6F8(), UnknownVirtual700(), UnknownVirtual708(), UnknownVirtual710(), UnknownVirtual718();
    virtual void UnknownVirtual720(), UnknownVirtual728();
    virtual void OnEnterTrigger();  // name from the GrenadeProjectile override

    BGSProjectile* GetProjectileBase() const { return static_cast<BGSProjectile*>(data.pObjectReference); }

protected:
    bool CheckTriggerBox(TESObjectREFR* apTarget, COL_LAYER aeCollisionLayer);

public:
    BSTArray<ImpactData> ImpactsA;                     // +110
    NiTransform kFollowOffset;                         // +130
    NiPointer<bhkNPCollisionObject> spCollisionObject; // +170
    NiPointer<TESObjectREFR> spDroppedRefr;            // +178
    NiPoint3 MovementDirection;                        // +180
    NiPoint3 Velocity;                                 // +18C
    NiPointer<NiLight> spLight;                        // +198
    NiPointer<ActorCause> spActorCause;                // +1A0
    BSPointerHandle<TESObjectREFR> hShooter;           // +1A8
    BSPointerHandle<TESObjectREFR> hDesiredTarget;     // +1AC
    BSSoundHandle hSndHandle;                          // +1B0
    BSSoundHandle hSndCountdown;                       // +1B8
    BGSExplosion* pExplosion;                          // +1C0
    MagicItem* pSpell;                                 // +1C8
    MagicSystem::CastingSource eCastingSource;         // +1D0
    EffectSetting* pAVEffect;                          // +1D8
    NiPointer<QueuedFile> spProjectileDBFiles;         // +1E0
    uint64_t hMuzzleFlashDBHandle;                     // +1E8 BSResource::RHandleType<...>, not used here
    NiPointer<NiNode> spMuzzleFlashArt;                // +1F0
    BSMagicShaderParticles* pParticles;                // +1F8
    BGSBodyPartDefs::LIMB_ENUM eTargetLimb;            // +200
    NiPointer<NiAVObject> spTargetLimbObj;             // +208
    NiAVObject* pClonePoolKey;                         // +210
    float fPower;                                      // +218
    float fSpeedMult;                                  // +21C
    float fRange;                                      // +220
    float fAge;                                        // +224
    float fDamage;                                     // +228
    float fAlpha;                                      // +22C
    float fExplosionTimer;                             // +230
    float fBlinkTimer;                                 // +234
    BGSObjectInstanceT<TESObjectWEAP> WeaponSource;    // +238
};

// src: PC_PDB_2019 0x140fd5070
bool Projectile::CheckTriggerBox(TESObjectREFR* apTarget, COL_LAYER aeCollisionLayer)
{
    bool bHit = false;
    if (apTarget)
    {
        // A projectile whose collision layer has flag bit 0 set always counts; other references only on
        // the trigger, projectile zone and gas trap layers.
        bool bCheck = false;
        Projectile* pProjectile = apTarget->IsProjectile();
        if (pProjectile && pProjectile->GetProjectileBase()->pCollisionLayer
            && (pProjectile->GetProjectileBase()->pCollisionLayer->uiFlags & 1))
        {
            pProjectile->OnEnterTrigger();
            bCheck = true;
        }
        else if (aeCollisionLayer == L_TRIGGER || aeCollisionLayer == L_PROJECTILEZONE || aeCollisionLayer == L_GASTRAP)
        {
            bCheck = true;
        }

        if (bCheck)
        {
            unsigned int uiSourceFormID = 0;
            if (TESTrapListener::CheckTargetValid(apTarget, this))
            {
                TESForm* pSource = WeaponSource.pObject ? WeaponSource.pObject : pSpell;
                if (pSource)
                    uiSourceFormID = pSource->GetFormID();

                ActorCause* pCause = GetActorCause();
                BSPointerHandle<TESObjectREFR> hrefrCause = pCause ? BSPointerHandle<TESObjectREFR>(pCause->hActor) : BSPointerHandle<TESObjectREFR>(BSUntypedPointerHandle_21_5_hNull);
                NiPointer<TESObjectREFR> spref;
                BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hrefrCause, spref);
                TESObjectREFR_Events::SendHit(apTarget, spref, uiSourceFormID, GetProjectileBase()->GetFormID(),
                                              BSFixedString::QEmptyString());
                bHit = true;
            }
        }
    }
    return bHit;
}
}   // namespace ns_Projectile_CheckTriggerBox

// @f4 0x140fd55f0  game/ai/combat/Projectile.cpp:5386
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace ns_Projectile_GetRotation {
#define NIPOINT3COPY_SPECIAL_MEMBERS

class NiNode;
class NiRTTI;
class NiExtraDataContainer;
class NiCollisionObject;
class TESObjectCELL;
class TESBoundObject;
class LOADED_REF_DATA;
class BGSInventoryList;
class bhkNPCollisionObject;
class NiLight;
class BGSExplosion;
class MagicItem;
class QueuedFile;
class TESObjectWEAP;
class TESAmmo;
class TBO_InstanceData;
class BSActiveGraphIfInactiveEvent;
namespace BGSInventoryListEvent { class Event; }
namespace ActorValueEvents { class ActorValueChangedEvent; }


class NiPoint4
{
public:
    NiPoint4& operator=(const NiPoint4& kPt)
    {
        Set(kPt.x, kPt.y, kPt.z, kPt.w);
        return *this;
    }
    void Set(float fX, float fY, float fZ, float fW)
    {
        x = fX;
        y = fY;
        z = fZ;
        w = fW;
    }

    float x, y, z, w;
};

class __declspec(align(16)) NiMatrix3
{
public:
    NiMatrix3& operator=(const NiMatrix3& arMat)
    {
        for (int i = 0; i < 3; ++i)
            entry[i] = arMat.entry[i];
        return *this;
    }
    void FromEulerAnglesZXY(float fZ, float fX, float fY);

    NiPoint4 entry[3];
};

struct NiTransform
{
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};



class NiTimeController;

class NiObjectNET : public NiObject
{
public:
    const char* m_kName;
    NiTimeController* m_spControllers;
    NiExtraDataContainer* m_pExtraData;
};

template <class T, class Owner>
struct NiTFlags
{
    T flags;
};

class NiAVObject : public NiObjectNET
{
public:
    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
    NiBound m_kWorldBound;
    NiTransform m_kPreviousWorld;
    NiCollisionObject* m_spCollisionObject;
    NiTFlags<uint64_t, NiAVObject> m_uFlags;
};

class NiTimeController
{
public:
    static void StartAnimations(NiObjectNET* apObj);
};

template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOld = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};


struct BSTSmartPointerIntrusiveRefCount
{
    template <class T>
    static void Release(T* apObject)
    {
        if (_InterlockedDecrement((long*)&apObject->uiRefCount) == 0)
            delete apObject;
    }
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer()
    {
        T* pObject = pPtr;
        if (pObject)
            RefManager::Release(pObject);
    }

    T* pPtr;
};


class TESFileArray;
struct TESFileContainer { const TESFileArray* pSourceFiles; };

class TESForm
{
public:
    virtual ~TESForm();
    // Placeholders for virtual slots this function does not use (keep the slot offsets).
    virtual void UnknownVirtual008();
    virtual void UnknownVirtual010();
    virtual void UnknownVirtual018();
    virtual void UnknownVirtual020();
    virtual void UnknownVirtual028();
    virtual void UnknownVirtual030();
    virtual void UnknownVirtual038();
    virtual void UnknownVirtual040();
    virtual void UnknownVirtual048();
    virtual void UnknownVirtual050();
    virtual void UnknownVirtual058();
    virtual void UnknownVirtual060();
    virtual void UnknownVirtual068();
    virtual void UnknownVirtual070();
    virtual void UnknownVirtual078();
    virtual void UnknownVirtual080();
    virtual void UnknownVirtual088();
    virtual void UnknownVirtual090();
    virtual void UnknownVirtual098();
    virtual void UnknownVirtual0A0();
    virtual void UnknownVirtual0A8();
    virtual void UnknownVirtual0B0();
    virtual void UnknownVirtual0B8();
    virtual void UnknownVirtual0C0();
    virtual void UnknownVirtual0C8();
    virtual void UnknownVirtual0D0();
    virtual void UnknownVirtual0D8();
    virtual void UnknownVirtual0E0();
    virtual void UnknownVirtual0E8();
    virtual void UnknownVirtual0F0();
    virtual void UnknownVirtual0F8();
    virtual void UnknownVirtual100();
    virtual void UnknownVirtual108();
    virtual void UnknownVirtual110();
    virtual void UnknownVirtual118();
    virtual void UnknownVirtual120();
    virtual void UnknownVirtual128();
    virtual void UnknownVirtual130();
    virtual void UnknownVirtual138();
    virtual void UnknownVirtual140();
    virtual void UnknownVirtual148();
    virtual void UnknownVirtual150();
    virtual void UnknownVirtual158();
    virtual void UnknownVirtual160();
    virtual void UnknownVirtual168();
    virtual void UnknownVirtual170();
    virtual void UnknownVirtual178();
    virtual void UnknownVirtual180();
    virtual void UnknownVirtual188();
    virtual void UnknownVirtual190();
    virtual void UnknownVirtual198();
    virtual void UnknownVirtual1A0();
    virtual void UnknownVirtual1A8();
    virtual void UnknownVirtual1B0();
    virtual void UnknownVirtual1B8();
    virtual void UnknownVirtual1C0();
    virtual void UnknownVirtual1C8();
    virtual void UnknownVirtual1D0();
    virtual void UnknownVirtual1D8();
    virtual void UnknownVirtual1E0();
    virtual void UnknownVirtual1E8();
    virtual void UnknownVirtual1F0();
    virtual void UnknownVirtual1F8();
    virtual void UnknownVirtual200();
    virtual void UnknownVirtual208();
    virtual void UnknownVirtual210();
    virtual void UnknownVirtual218();
    virtual void UnknownVirtual220();
    virtual void UnknownVirtual228();
    virtual void UnknownVirtual230();
    virtual void UnknownVirtual238();
    virtual void UnknownVirtual240();
    virtual void UnknownVirtual248();
    virtual void UnknownVirtual250();
    virtual void UnknownVirtual258();
    virtual void UnknownVirtual260();
    virtual void UnknownVirtual268();
    virtual void UnknownVirtual270();
    virtual void UnknownVirtual278();
    virtual void UnknownVirtual280();
    virtual void UnknownVirtual288();
    virtual void UnknownVirtual290();
    virtual void UnknownVirtual298();
    virtual void UnknownVirtual2A0();
    virtual void UnknownVirtual2A8();
    virtual void UnknownVirtual2B0();
    virtual void UnknownVirtual2B8();
    virtual void UnknownVirtual2C0();
    virtual void UnknownVirtual2C8();
    virtual void UnknownVirtual2D0();
    virtual void UnknownVirtual2D8();
    virtual void UnknownVirtual2E0();
    virtual void UnknownVirtual2E8();
    virtual void UnknownVirtual2F0();
    virtual void UnknownVirtual2F8();
    virtual void UnknownVirtual300();
    virtual void UnknownVirtual308();
    virtual void UnknownVirtual310();
    virtual void UnknownVirtual318();
    virtual void UnknownVirtual320();
    virtual void UnknownVirtual328();
    virtual void UnknownVirtual330();
    virtual void UnknownVirtual338();
    virtual void UnknownVirtual340();
    virtual void UnknownVirtual348();
    virtual void UnknownVirtual350();
    virtual void UnknownVirtual358();
    virtual void UnknownVirtual360();
    virtual void UnknownVirtual368();
    virtual void UnknownVirtual370();
    virtual void UnknownVirtual378();
    virtual void UnknownVirtual380();
    virtual void UnknownVirtual388();
    virtual void UnknownVirtual390();
    virtual void UnknownVirtual398();
    virtual void UnknownVirtual3A0();
    virtual void UnknownVirtual3A8();
    virtual void UnknownVirtual3B0();
    virtual void UnknownVirtual3B8();
    virtual void UnknownVirtual3C0();
    virtual void UnknownVirtual3C8();
    virtual void UnknownVirtual3D0();
    virtual void UnknownVirtual3D8();
    virtual void UnknownVirtual3E0();
    virtual void UnknownVirtual3E8();
    virtual void UnknownVirtual3F0();
    virtual void UnknownVirtual3F8();
    virtual void UnknownVirtual400();
    virtual void UnknownVirtual408();
    virtual void UnknownVirtual410();
    virtual void UnknownVirtual418();
    virtual void UnknownVirtual420();
    virtual void UnknownVirtual428();
    virtual void UnknownVirtual430();
    virtual void UnknownVirtual438();
    virtual void UnknownVirtual440();
    virtual void UnknownVirtual448();
    virtual void UnknownVirtual450();
    virtual void UnknownVirtual458();
    virtual NiAVObject* Get3D() const;

    TESFileContainer SourceFiles;     // +08
    unsigned int iFormFlags;          // +10
    unsigned int iFormID;             // +14
    unsigned short sInGameFormFlags;  // +18
    unsigned char cFormType;          // +1A
};



template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
};


class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
    virtual bool NotifyAnimationGraphImpl(const BSFixedString& arEventName);
    virtual void EventSuccessfullyProcessed();
    virtual void SetNotifyOnLoad(bool abValue);
    virtual bool GetAnimationGraphManagerImpl(BSTSmartPointer<BSAnimationGraphManager>& arspGraphManager) const;
};




class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase,
                      public ActorValueOwner,
                      public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
public:
    static bool HasAddonFlags(NiNode* apNode);
    static bool AddMasterParticleAddonNodes(NiNode* apNode, bool abForce);

    TESObjectCELL* pParentCell;                                          // +B8
    OBJ_REFR data;                                                       // +C0
    LOADED_REF_DATA* pLoadedData;                                        // +F0
    BGSInventoryList* pInventoryList;                                    // +F8
    BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> spExtraList;  // +100
    unsigned short usRefScale;                                           // +108
    unsigned char eModelState;                                           // +10A
    bool bPredestroyed;                                                  // +10B
};

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    unsigned int uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};



namespace MagicSystem { enum CastingSource { kLeftHand }; }
namespace BGSBodyPartDefs { enum LIMB_ENUM { kTorso }; }



// Only the projectile data block is needed here; its base forms fill the first 0xC0 bytes.
class BGSProjectile
{
public:
    char BaseForms[0xC0];
    BGSProjectileData data;  // +C0
};

enum ACTOR_LOS_LOCATION
{
    LOS_LOCATION_EYE,
    LOS_LOCATION_HEAD,
    LOS_LOCATION_TORSO,
    LOS_LOCATION_FEET,
};

struct HandleEntry
{
    unsigned int uiBits;         // age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];  // the handle table of the handle manager

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // @f4-second-body 0x14000ac90
    static bool GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& aspObject)
    {
        unsigned int uiHandle = ahHandle.uiHandle;
        if (uiHandle)
        {
            unsigned int uiIndex = uiHandle & 0x1fffff;
            unsigned int uiAge = uiHandle & 0x3e00000;
            HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            aspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.uiBits & 0x4000000) || (rEntry.uiBits & 0x3e00000) != uiAge
                || (aspObject.m_pObject->m_uiRefCount >> 11) != uiIndex)
                aspObject = 0;
        }
        else
        {
            aspObject = 0;
        }
        return aspObject != 0;
    }
};


class CombatUtilities
{
public:
    static NiPoint3 GetAngleToProjectedTarget(NiPoint3 aStartPos, TESObjectREFR* apTarget, float afSpeed, float afGravity, ACTOR_LOS_LOCATION aeLocation);
};

extern const NiMatrix3 NiMatrix3_IDENTITY;  // NiMatrix3::IDENTITY
extern const BSPointerHandle<TESObjectREFR> BSUntypedPointerHandle_21_5_hNull;  // the null handle

class Projectile : public TESObjectREFR
{
public:
    struct ImpactData;

    // Placeholders for virtual slots this function does not use (keep the slot offsets).
    virtual void UnknownVirtual468();
    virtual void UnknownVirtual470();
    virtual void UnknownVirtual478();
    virtual void UnknownVirtual480();
    virtual void UnknownVirtual488();
    virtual void UnknownVirtual490();
    virtual void UnknownVirtual498();
    virtual void UnknownVirtual4A0();
    virtual void UnknownVirtual4A8();
    virtual void UnknownVirtual4B0();
    virtual void UnknownVirtual4B8();
    virtual void UnknownVirtual4C0();
    virtual void UnknownVirtual4C8();
    virtual void UnknownVirtual4D0();
    virtual void UnknownVirtual4D8();
    virtual void UnknownVirtual4E0();
    virtual void UnknownVirtual4E8();
    virtual void UnknownVirtual4F0();
    virtual void UnknownVirtual4F8();
    virtual void UnknownVirtual500();
    virtual void UnknownVirtual508();
    virtual void UnknownVirtual510();
    virtual void UnknownVirtual518();
    virtual void UnknownVirtual520();
    virtual void UnknownVirtual528();
    virtual void UnknownVirtual530();
    virtual void UnknownVirtual538();
    virtual void UnknownVirtual540();
    virtual void UnknownVirtual548();
    virtual void UnknownVirtual550();
    virtual void UnknownVirtual558();
    virtual void UnknownVirtual560();
    virtual void UnknownVirtual568();
    virtual void UnknownVirtual570();
    virtual void UnknownVirtual578();
    virtual void UnknownVirtual580();
    virtual void UnknownVirtual588();
    virtual void UnknownVirtual590();
    virtual void UnknownVirtual598();
    virtual void UnknownVirtual5A0();
    virtual void UnknownVirtual5A8();
    virtual void UnknownVirtual5B0();
    virtual void UnknownVirtual5B8();
    virtual void UnknownVirtual5C0();
    virtual void UnknownVirtual5C8();
    virtual void UnknownVirtual5D0();
    virtual void UnknownVirtual5D8();
    virtual void UnknownVirtual5E0();
    virtual void UnknownVirtual5E8();
    virtual void UnknownVirtual5F0();
    virtual void UnknownVirtual5F8();
    virtual void UnknownVirtual600();
    virtual void UnknownVirtual608();
    virtual void UnknownVirtual610();
    virtual void UnknownVirtual618();
    virtual void UnknownVirtual620();
    virtual void UnknownVirtual628();
    virtual void UnknownVirtual630();
    virtual void UnknownVirtual638();
    virtual void UnknownVirtual640();
    virtual void UnknownVirtual648();
    virtual void UnknownVirtual650();
    virtual void UnknownVirtual658();
    virtual void UnknownVirtual660();
    virtual void UnknownVirtual668();
    virtual void UnknownVirtual670();
    virtual void UnknownVirtual678();
    virtual void UnknownVirtual680();
    virtual void UnknownVirtual688();
    virtual void UnknownVirtual690();
    virtual void UnknownVirtual698();
    virtual float GetPowerSpeedMult() const;  // src: reasoned
    virtual void UnknownVirtual6A8();
    virtual void UnknownVirtual6B0();
    virtual void UnknownVirtual6B8();
    virtual void UnknownVirtual6C0();
    virtual float GetGravity() const;  // src: reasoned
    virtual void UnknownVirtual6D0();
    virtual void UnknownVirtual6D8();
    virtual void UnknownVirtual6E0();
    virtual void UnknownVirtual6E8();
    virtual void UnknownVirtual6F0();
    virtual void UnknownVirtual6F8();
    virtual void UnknownVirtual700();
    virtual void UnknownVirtual708();
    virtual void UnknownVirtual710();
    virtual void UnknownVirtual718();
    virtual void UnknownVirtual720();
    virtual void UnknownVirtual728();
    virtual void UnknownVirtual730();
    virtual void UnknownVirtual738();
    virtual void UnknownVirtual740();
    virtual bool ShouldUseDesiredTarget();  // src: reasoned

    NiAVObject* GetFireNode() const;
    void GetRotation(NiMatrix3& arRotation, NiAVObject* apFireNode);

    BSTArray<ImpactData> ImpactsA;                          // +110
    NiTransform kFollowOffset;                              // +130
    NiPointer<bhkNPCollisionObject> spCollisionObject;      // +170
    NiPointer<TESObjectREFR> spDroppedRefr;                 // +178
    NiPoint3 MovementDirection;                             // +180
    NiPoint3 Velocity;                                      // +18C
    NiPointer<NiLight> spLight;                             // +198
    NiPointer<ActorCause> spActorCause;                     // +1A0
    BSPointerHandle<TESObjectREFR> hShooter;                // +1A8
    BSPointerHandle<TESObjectREFR> hDesiredTarget;          // +1AC
    BSSoundHandle hSndHandle;                               // +1B0
    BSSoundHandle hSndCountdown;                            // +1B8
    BGSExplosion* pExplosion;                               // +1C0
    MagicItem* pSpell;                                      // +1C8
    MagicSystem::CastingSource eCastingSource;              // +1D0
    EffectSetting* pAVEffect;                               // +1D8
    NiPointer<QueuedFile> spProjectileDBFiles;              // +1E0
    void* hMuzzleFlashDBHandle;                             // +1E8 a model resource handle in the pdb
    NiPointer<NiNode> spMuzzleFlashArt;                     // +1F0
    BSMagicShaderParticles* pParticles;                     // +1F8
    BGSBodyPartDefs::LIMB_ENUM eTargetLimb;                 // +200
    NiPointer<NiAVObject> spTargetLimbObj;                  // +208
    NiAVObject* pClonePoolKey;                              // +210
    float fPower;                                           // +218
    float fSpeedMult;                                       // +21C
    float fRange;                                           // +220
    float fAge;                                             // +224
    float fDamage;                                          // +228
    float fAlpha;                                           // +22C
    float fExplosionTimer;                                  // +230
    float fBlinkTimer;                                      // +234
    BGSObjectInstanceT<TESObjectWEAP> WeaponSource;         // +238
    TESAmmo* pAmmoSource;                                   // +248
    BGSEquipIndex EquipIndex;                               // +250
    float fDistanceMoved;                                   // +254
    float fMovementDelta;                                   // +258
    float fScale;                                           // +25C
};

// src: PC_PDB_2019 0x140fd55f0
void Projectile::GetRotation(NiMatrix3& arRotation, NiAVObject* apFireNode)
{
    arRotation = NiMatrix3_IDENTITY;

    if (hDesiredTarget.uiHandle != BSUntypedPointerHandle_21_5_hNull.uiHandle && ShouldUseDesiredTarget())
    {
        NiPointer<TESObjectREFR> sptarget;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(BSPointerHandle<TESObjectREFR>(hDesiredTarget), sptarget);
        BGSProjectile* pProjectile = static_cast<BGSProjectile*>(static_cast<void*>(data.pObjectReference));
        float fSpeed = pProjectile->data.fSpeed;
        fSpeed = GetPowerSpeedMult() * fSpeed * fSpeedMult;
        NiPoint3 angle = CombatUtilities::GetAngleToProjectedTarget(data.Location, sptarget, fSpeed, GetGravity(), LOS_LOCATION_FEET);
        arRotation.FromEulerAnglesZXY(angle.z, angle.x, angle.y);
    }
    else
    {
        if (!apFireNode)
            apFireNode = GetFireNode();
        if (apFireNode)
            arRotation = apFireNode->m_kWorld.m_Rotate;
    }
}
}   // namespace ns_Projectile_GetRotation
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")

// @f4 0x140fd7470  game/ai/combat/Projectile.cpp:4285
namespace ns_Projectile_StartCountdownSound {
class BGSProjectile;
class TESObjectCELL;



// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};



// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20, then the base sub-objects listed below)
// src: modding-community layout (its own virtual functions fill slots 4a to c5 of the primary virtual table;
// none of them is used here, each carries its slot number)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    virtual void Virtual4a(); virtual void Virtual4b(); virtual void Virtual4c(); virtual void Virtual4d();
    virtual void Virtual4e(); virtual void Virtual4f(); virtual void Virtual50(); virtual void Virtual51();
    virtual void Virtual52(); virtual void Virtual53(); virtual void Virtual54(); virtual void Virtual55();
    virtual void Virtual56(); virtual void Virtual57(); virtual void Virtual58(); virtual void Virtual59();
    virtual void Virtual5a(); virtual void Virtual5b(); virtual void Virtual5c(); virtual void Virtual5d();
    virtual void Virtual5e(); virtual void Virtual5f(); virtual void Virtual60(); virtual void Virtual61();
    virtual void Virtual62(); virtual void Virtual63(); virtual void Virtual64(); virtual void Virtual65();
    virtual void Virtual66(); virtual void Virtual67(); virtual void Virtual68(); virtual void Virtual69();
    virtual void Virtual6a(); virtual void Virtual6b(); virtual void Virtual6c(); virtual void Virtual6d();
    virtual void Virtual6e(); virtual void Virtual6f(); virtual void Virtual70(); virtual void Virtual71();
    virtual void Virtual72(); virtual void Virtual73(); virtual void Virtual74(); virtual void Virtual75();
    virtual void Virtual76(); virtual void Virtual77(); virtual void Virtual78(); virtual void Virtual79();
    virtual void Virtual7a(); virtual void Virtual7b();
    virtual void Virtual7c();
    virtual void Virtual7d();
    virtual void Virtual7e(); virtual void Virtual7f(); virtual void Virtual80(); virtual void Virtual81();
    virtual void Virtual82(); virtual void Virtual83(); virtual void Virtual84(); virtual void Virtual85();
    virtual void Virtual86(); virtual void Virtual87(); virtual void Virtual88(); virtual void Virtual89();
    virtual void Virtual8a(); virtual void Virtual8b();
    // src: PC_PDB_2019 0x140405e50 (slot 8c)
    virtual NiAVObject* Get3D() const;
    virtual void Virtual8d();
    virtual void Virtual8e(); virtual void Virtual8f(); virtual void Virtual90(); virtual void Virtual91();
    virtual void Virtual92(); virtual void Virtual93(); virtual void Virtual94(); virtual void Virtual95();
    virtual void Virtual96(); virtual void Virtual97(); virtual void Virtual98(); virtual void Virtual99();
    virtual void Virtual9a(); virtual void Virtual9b(); virtual void Virtual9c(); virtual void Virtual9d();
    virtual void Virtual9e(); virtual void Virtual9f(); virtual void Virtuala0(); virtual void Virtuala1();
    virtual void Virtuala2(); virtual void Virtuala3(); virtual void Virtuala4(); virtual void Virtuala5();
    virtual void Virtuala6(); virtual void Virtuala7(); virtual void Virtuala8(); virtual void Virtuala9();
    virtual void Virtualaa(); virtual void Virtualab(); virtual void Virtualac(); virtual void Virtualad();
    virtual void Virtualae(); virtual void Virtualaf(); virtual void Virtualb0(); virtual void Virtualb1();
    virtual void Virtualb2(); virtual void Virtualb3(); virtual void Virtualb4(); virtual void Virtualb5();
    virtual void Virtualb6(); virtual void Virtualb7(); virtual void Virtualb8(); virtual void Virtualb9();
    virtual void Virtualba(); virtual void Virtualbb(); virtual void Virtualbc(); virtual void Virtualbd();
    virtual void Virtualbe(); virtual void Virtualbf(); virtual void Virtualc0(); virtual void Virtualc1();
    virtual void Virtualc2(); virtual void Virtualc3(); virtual void Virtualc4(); virtual void Virtualc5();

    // src: RTTI (further base sub-objects, each one virtual table pointer)
    void* activeGraphIfInactiveEventSink;   // 30  BSTEventSink<BSActiveGraphIfInactiveEvent>
    void* animationGraphEventSink;          // 38  BSTEventSink<BSAnimationGraphEvent>
    void* inventoryListEventSink;           // 40  BSTEventSink<BGSInventoryListEvent::Event>
    void* animationGraphManagerHolder;      // 48  IAnimationGraphManagerHolder
    void* keywordFormBase;                  // 50  IKeywordFormBase
    void* actorValueOwner;                  // 58  ActorValueOwner
    // src: RTTI (BSTEventSource<ActorValueEvents::ActorValueChangedEvent> base sub-object, 60 to b8)
    uint64_t unk60;                         // 60
    uint64_t pSinksA_pBuffer;                         // 68
    uint64_t unk70;                         // 70
    uint64_t unk78;                         // 78
    uint64_t pPendingRegistersA_pBuffer;                         // 80
    uint64_t unk88;                         // 88
    uint64_t unk90;                         // 90
    uint64_t pPendingUnregistersA_pBuffer;                         // 98
    uint64_t unka0;                         // a0
    uint64_t unka8;                         // a8
    uint64_t unkb0;                         // b0
    // src: modding-community layout (the parent cell, then a 16-byte rotation and a 16-byte position)
    TESObjectCELL* parentCell;              // b8
    uint64_t unkc0;                         // c0
    uint64_t unkc8;                         // c8
    uint64_t unkd0;                         // d0
    uint64_t unkd8;                         // d8
    // src: PC_PDB_2019 (TESObjectREFR is 0x110 bytes)
    BGSProjectile* data_objectReference;    // e0  the base object
    uint64_t unke8;                         // e8
    uint64_t pLoadedData;                         // f0
    uint64_t pInventoryList;                         // f8
    uint64_t spExtraList_pPtr;                        // 100
    uint64_t unk108;                        // 108
};

// src: RTTI (BSISoundDescriptor)
class BSISoundDescriptor
{
public:
    struct ExtraResolutionData;

    virtual ~BSISoundDescriptor();
};

// src: RTTI (BGSSoundDescriptorForm: TESForm at 0, BSISoundDescriptor at 20)
class BGSSoundDescriptorForm : public TESForm, public BSISoundDescriptor
{
};

// src: RTTI (BGSProjectile: TESForm at 0 through its TESBoundObject base)
// src: modding-community layout (the base sub-objects and the projectile data up to the countdown sound at 108;
// only the sound is used here)
class BGSProjectile : public TESForm
{
public:
    uint64_t unk20;                 // 20
    uint64_t unk28;                 // 28
    uint64_t unk30;                 // 30
    uint64_t ObjectTemplate_ItemA_pBuffer;                 // 38
    uint64_t unk40;                 // 40
    uint64_t unk48;                 // 48
    uint64_t unk50;                 // 50
    uint64_t PreviewTransform_pTransform;                 // 58
    uint64_t SoundTagComponent;                 // 60
    uint64_t unk68;                 // 68
    uint64_t strFullName_StringData_pData;                 // 70
    uint64_t unk78;                 // 78
    uint64_t cModel_pData;                 // 80
    uint64_t pTexturesA;                 // 88
    uint64_t pMaterialsA;                 // 90
    uint64_t pAddonsA;                 // 98
    uint64_t unka0;                 // a0
    uint64_t unka8;                 // a8
    uint64_t unkb0;                 // b0
    uint64_t pData;                 // b8
    uint64_t unkc0;                 // c0
    uint64_t unkc8;                 // c8
    uint64_t Data_pLight;                 // d0
    uint64_t Data_pMuzzleFlashLight;                 // d8
    uint64_t unke0;                 // e0
    uint64_t Data_pExplosionType;                 // e8
    uint64_t Data_pActiveSoundLoop;                 // f0
    uint64_t unkf8;                 // f8
    uint64_t unk100;                // 100
    BGSSoundDescriptorForm* pCountdownSound;    // 108
};

// src: PC_PDB_2019 (BSSoundHandle)
// src: modding-community layout (the sound id, then two flags)
class BSSoundHandle
{
public:
    void SetObjectToFollow(NiAVObject* apObject);   // src: PC_PDB_2019 0x141ac8720
    bool Play();                                    // src: PC_PDB_2019 0x141ac8040

    uint32_t uiSoundID;
    bool bAssumeSuccess;
    uint8_t eState;
};

// src: PC_PDB_2019 (BSAudioManager; no members are used here)
class BSAudioManager
{
public:
    float GetListenerDistance(const NiPoint3& arPoint) const;   // src: PC_PDB_2019 0x141accf10
    bool GetSoundHandle(BSSoundHandle& arHandle, const BSISoundDescriptor& arDescriptor, float afDistance,
        uint32_t auiFlags, BSISoundDescriptor::ExtraResolutionData* apExtra);         // src: PC_PDB_2019 0x141aca5d0
};

// src: PC_PDB_2019 0x141ac9a70 (BSAudioManager::QPlatformInstance)
BSAudioManager* BSAudioManager_QInstance();

// src: RTTI (Projectile: its TESObjectREFR base is at 0)
// src: PC_PDB_2019 (Projectile: the target handle at 1ac, the countdown sound handle at 1b8, the flags at 260)
class Projectile : public TESObjectREFR
{
protected:
    // src: PC_PDB_2019 0x140fd7470
    void StartCountdownSound();

public:

    uint64_t ImpactsA_pBuffer;                        // 110
    uint64_t unk118;                        // 118
    uint64_t unk120;                        // 120
    uint64_t unk128;                        // 128
    uint64_t unk130;                        // 130
    uint64_t unk138;                        // 138
    uint64_t unk140;                        // 140
    uint64_t unk148;                        // 148
    uint64_t unk150;                        // 150
    uint64_t unk158;                        // 158
    uint64_t unk160;                        // 160
    uint64_t unk168;                        // 168
    uint64_t spCollisionObject_m_pObject;                        // 170
    uint64_t spDroppedRefr_m_pObject;                        // 178
    uint64_t unk180;                        // 180
    uint64_t unk188;                        // 188
    uint64_t unk190;                        // 190
    uint64_t spLight_m_pObject;                        // 198
    uint64_t spActorCause_m_pObject;                        // 1a0
    BSPointerHandle<TESObjectREFR> hShooter;        // 1a8
    BSPointerHandle<TESObjectREFR> hDesiredTarget;  // 1ac
    BSSoundHandle hSndHandle;               // 1b0
    BSSoundHandle hSndCountdown;            // 1b8
    void* pExplosion;                       // 1c0
    void* pSpell;                           // 1c8
    uint32_t eCastingSource;                // 1d0
    void* pAVEffect;                        // 1d8
    void* spProjectileDBFiles;              // 1e0
    void* hMuzzleFlashDBHandle;             // 1e8
    void* spMuzzleFlashArt;                 // 1f0
    void* pParticles;                       // 1f8
    uint32_t eTargetLimb;                   // 200
    void* spTargetLimbObj;                  // 208
    NiAVObject* pClonePoolKey;              // 210
    float fPower;                           // 218
    float fSpeedMult;                       // 21c
    float fRange;                           // 220
    float fAge;                             // 224
    float fDamage;                          // 228
    float fAlpha;                           // 22c
    float fExplosionTimer;                  // 230
    float fBlinkTimer;                      // 234
    void* pWeaponObject;                    // 238
    void* spWeaponInstanceData;             // 240
    void* pAmmoSource;                      // 248
    uint32_t EquipIndex;                    // 250
    float fDistanceMoved;                   // 254
    float fMovementDelta;                   // 258
    float fScale;                           // 25c
    uint64_t uiFlags;                       // 260
};

// src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
// Holds the pointer only: the reference it stands for is dropped by BSScopedHandleRef below.
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& pointer);   // src: PC_PDB_2019 0x14000ac90
};

// src: reasoned name (looks a reference up by handle; a pointer that is not null carries one added reference)
inline NiPointer<TESObjectREFR> LookupRefByHandle(const BSPointerHandle<TESObjectREFR>& handle)
{
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(handle, spref);
    return spref;
}

// src: reasoned name (takes over the reference a handle lookup added and drops it when it goes out of scope)
template <class T>
class BSScopedHandleRef : public NiPointer<T>
{
public:
    explicit BSScopedHandleRef(const NiPointer<T>& arPointer) : NiPointer<T>(arPointer) {}
    ~BSScopedHandleRef()
    {
        if (this->m_pObject)
            this->m_pObject->DecRefCount();
    }

private:
    BSScopedHandleRef(const BSScopedHandleRef&);
    BSScopedHandleRef& operator=(const BSScopedHandleRef&);
};

// src: PC_PDB_2019 0x140fd7470
void Projectile::StartCountdownSound()
{
    // Nothing to play when the projectile's base object has no countdown sound.
    BGSSoundDescriptorForm* pSound = data_objectReference->pCountdownSound;
    if (!pSound)
        return;

    // The sound follows the projectile's own 3D; a projectile without 3D that is flagged to follow its desired
    // target uses the target's 3D instead.
    NiAVObject* p3D = TESObjectREFR::Get3D();
    // Q14: the flag bit is tested on the byte of the shifted flags; testing it on the full 64-bit value
    // compiles to a bit test and turns the registers of this and the 3D round.
    if (!p3D && ((uint8_t)(uiFlags >> 10) & 1)) {
        // Q14: the handle is looked up through a local copy, and the looked-up pointer is copied into a second
        // holder that owns the release; passing the member itself, or a single holder with a destructor handed
        // straight to the lookup, compiles to different code.
        BSPointerHandle<TESObjectREFR> hTarget = hDesiredTarget;
        BSScopedHandleRef<TESObjectREFR> sptarget(LookupRefByHandle(hTarget));
        p3D = sptarget ? sptarget->Get3D() : 0;
    }

    // Start the countdown sound at the listener's distance from the 3D and attach it to the 3D.
    float fDistance = p3D ? BSAudioManager_QInstance()->GetListenerDistance(p3D->m_kWorld.m_Translate) : 0.0f;
    // Q14: the sound is read from the base object again; using the pointer tested above compiles to different
    // code (18 bytes shorter).
    BSISoundDescriptor* pDescriptor = data_objectReference->pCountdownSound;
    if (BSAudioManager_QInstance()->GetSoundHandle(hSndCountdown, *pDescriptor, fDistance, 0x10, 0)) {
        hSndCountdown.SetObjectToFollow(p3D);
        hSndCountdown.Play();
    }
}
}   // namespace ns_Projectile_StartCountdownSound

// @f4 0x140fd7850  game/ai/combat/Projectile.cpp:1326
namespace ns_Projectile_RequestArt {
extern __declspec(thread) uint32_t etMemContextS;

class MemoryContextScope
{
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }
    uint32_t uiPrevious;
};

class TESModel
{
public:
    virtual void Unk00();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Unk28();
    virtual void Unk30();
    virtual const char* GetModel();
    BSFixedString cModel;
};

struct TESBoundObject_140fd7850
{
    uint8_t unk00[0x78];
    TESModel model;
    uint8_t unk88[0x38];
    uint32_t uiFlags;
    uint8_t unkc4[0x8c];
    TESModel muzzleFlashModel;
};

enum IO_TASK_PRIORITY { IO_TASK_PRIORITY_CRITICAL };

class QueuedFile
{
public:
    QueuedFile(IO_TASK_PRIORITY aePriority, QueuedFile* apParent, bool abFlag);
    void QueueMe();
    virtual void DeleteThis(uint32_t auiFlags);
    uint8_t unk08[0x28];
    uint32_t DecRefCount()
    {
        uint32_t count = _InterlockedDecrement(&iRefCount);
        if (count == 0)
            DeleteThis(1);
        return count;
    }
    volatile long iRefCount;
    uint8_t unk34[0x2c];
};

template<class T> class NiPointer
{
public:
    NiPointer& operator=(T* apObject);
    T* pObject;
};

namespace BSModelDB
{
    struct DBTraits
    {
        struct ArgsType
        {
            ArgsType() : uiUnk(0)
            {
                b0 = 1;
                b1 = 0;
                b2 = 1;
                b3 = 1;
                b4 = 1;
                b5 = 1;
            }
            uint64_t uiUnk;
            uint8_t b0 : 1;
            uint8_t b1 : 1;
            uint8_t b2 : 1;
            uint8_t b3 : 1;
            uint8_t b4 : 1;
            uint8_t b5 : 1;
            uint8_t b6 : 1;
            uint8_t b7 : 1;
        };
    };
    struct ModelHandle
    {
        void* pEntry;
    };
    int BSModelDB_Request(const char* apFilename, ModelHandle& arHandle, const DBTraits::ArgsType& arArgs, uint32_t auiFlags);
    inline int Request(const char* apFilename, ModelHandle& arHandle, const DBTraits::ArgsType& arArgs, uint32_t auiFlags)
    {
        return BSModelDB_Request(apFilename, arHandle, arArgs, auiFlags);
    }
}


namespace TESModelDB
{
    class TESQueuedHandles
    {
    public:
        void AddRequest(TESModel* apModel, const BSModelDB::DBTraits::ArgsType& arArgs);
    };
}

namespace AnimationSystemUtils
{
    class TESModelAndAnimationHandles : public TESModelDB::TESQueuedHandles
    {
    public:
        uint8_t unk00[0xd0];
        void SetCallback(void* apCallback, void* apData) { pCallback = apCallback; pCallbackData = apData; }
        void* pCallbackData;
        void* pCallback;
    };
}

struct BSTSmartPointerGamebryoRefCount;

template<class T, class RC = BSTSmartPointerGamebryoRefCount> class BSTSmartPointer
{
public:
    T* operator->() const { return pPtr; }
    T* pPtr;
};

template<class T> class BSAutoQueuedResourceCollection
{
public:
    BSAutoQueuedResourceCollection(QueuedFile* apParent) : pItem(0), pParent(apParent), uiUnk(0) {}
    virtual ~BSAutoQueuedResourceCollection()
    {
        if (pItem)
        {
            pItem->QueueMe();
            QueuedFile* p = pItem;
            if (p)
                p->DecRefCount();
        }
    }
    const BSTSmartPointer<T>& operator->();
    QueuedFile* pItem;
    QueuedFile* pParent;
    uint32_t uiUnk;
};

extern uint8_t Projectile_AnimationsLoadedCallback;

inline bool Bit_140fd7850(uint64_t f, int n) { return (f >> n) & 1; }

class Projectile
{
private:
    void RequestArt();
public:
    virtual void Unk000();
    uint8_t unk008[0xb0];
    TESObjectCELL* pLoadedData;
    uint8_t unkc0[0x20];
    TESBoundObject_140fd7850* pObjectReference;
    uint8_t unke8[0x38];
    uint32_t uiImpactCount;
    uint8_t unk124[0xbc];
    NiPointer<QueuedFile> spProjectileDBFiles;
    BSModelDB::ModelHandle hMuzzleFlashDBHandle;
    uint8_t unk1f0[8];
    BSMagicShaderParticles* pParticles;
    uint8_t unk200[0x60];
    uint64_t uiFlags;
    bool bArtRequested;
    bool bAnimationsLoaded;
};

typedef TESModel* (*GetModelFn_140fd7850)(Projectile*);

// src: PC_PDB_2019 0x140fd7850 (Game/Ai/Combat/Projectile.cpp)
void Projectile::RequestArt()
{
    if (bArtRequested)
        return;
    if (!pObjectReference)
        return;
    if (!pLoadedData)
        return;
    if (Bit_140fd7850(uiFlags, 25))
    {
        if (!uiImpactCount)
            return;
        if (Bit_140fd7850(uiFlags, 22))
            return;
    }
    MemoryContextScope scope(0x6a);
    if (pObjectReference->model.cModel.QLength() && !Bit_140fd7850(uiFlags, 1))
    {
        bAnimationsLoaded = false;
        spProjectileDBFiles = new QueuedFile(IO_TASK_PRIORITY_CRITICAL, 0, true);
        BSAutoQueuedResourceCollection<AnimationSystemUtils::TESModelAndAnimationHandles> queuedWithAnim(spProjectileDBFiles.pObject);
        queuedWithAnim->SetCallback(&Projectile_AnimationsLoadedCallback, this);
        BSModelDB::DBTraits::ArgsType args;
        queuedWithAnim->AddRequest(
            reinterpret_cast<GetModelFn_140fd7850>((*reinterpret_cast<void***>(this))[0x480 / 8])(this), args);
        if (pParticles)
            pParticles->Load(pObjectReference->model.GetModel(), false);
    }
    if (Bit_140fd7850(pObjectReference->uiFlags, 3) && pObjectReference->muzzleFlashModel.cModel.QLength())
    {
        BSModelDB::DBTraits::ArgsType argstype;
        BSModelDB::BSModelDB_Request(pObjectReference->muzzleFlashModel.GetModel(), hMuzzleFlashDBHandle, argstype, 0);
    }
    bArtRequested = true;
}
}   // namespace ns_Projectile_RequestArt

// @f4 0x140fda430  game/ai/combat/Projectile.cpp:4507
namespace ns_Projectile_lambda_3951ba7e_operator_call {
enum COL_LAYER
{
    L_UNIDENTIFIED = 0x00,
    L_BIPED = 0x08,
    L_DEADBIP = 0x20,
    L_BIPED_NO_CC = 0x21
};

enum BIPED_PART
{
    P_OTHER = 0x00,
    P_HEAD = 0x01
};

namespace BSVisit
{
    enum BSVisitControl
    {
        Continue = 0,
        Stop = 1,
        SkipChildren = 2
    };
}

class CFilter
{
public:
    unsigned int uiFilter;

    CFilter(unsigned int aFilter) : uiFilter(aFilter) {}

    COL_LAYER GetLayer() const { return static_cast<COL_LAYER>(uiFilter & 0x7fu); }
    BIPED_PART GetBipedPart() const { return static_cast<BIPED_PART>((uiFilter >> 8) & 0x1fu); }
    bool QNoCollision() const { return ((uiFilter >> 14) & 1u) != 0; }
    bool QBipLayer() const
    {
        COL_LAYER layer = GetLayer();
        return layer == L_BIPED || layer == L_DEADBIP || layer == L_BIPED_NO_CC;
    }
};



namespace hkcdRayQueryFlags
{
    enum Enum
    {
        NO_FLAGS = 0x0,
        DISABLE_BACK_FACING_TRIANGLE_HITS = 0x1,
        DISABLE_FRONT_FACING_TRIANGLE_HITS = 0x2,
        ENABLE_INSIDE_HITS = 0x4,
        ENABLE_EXTRA_TRIANGLE_BEVELPLANES = 0x8
    };
}

namespace hknpCollisionQueryType
{
    enum Enum
    {
        UNDEFINED = 0,
        RAY_CAST = 1,
        SHAPE_CAST = 2,
        POINT_QUERY = 3,
        GET_CLOSEST_POINTS = 4,
        QUERY_AABB = 5
    };
}

class hknpCollisionFilter;
class hknpCollisionQueryDispatcherBase;
class hknpShapeTagCodec;
class hknpShapeKeyMask;
class hknpShape;
class hknpTriangleShape;
class hknpBody;
struct hknpCollisionQueryContext;
struct hknpRayCastQuery;
struct hknpQueryFilterData;
struct hknpShapeQueryInfo;
class hknpCollisionQueryCollector;

class hkMonitorStream
{
public:
    struct Command
    {
        const char* m_commandAndMonitor;
    };

    struct TimerCommand : public Command
    {
        hkUint32 m_time0;
        hkUint32 m_time1;

        __forceinline void setTime()
        {
            m_time0 = static_cast<hkUint32>(__rdtsc());
        }
    };

    __forceinline char* getEnd() const { return m_end; }
    __forceinline char* getCapacityMinus16() const { return m_capacityMinus16; }
    __forceinline hkBool memoryAvailable() const { return getEnd() < getCapacityMinus16(); }
    __forceinline void setEnd(char* ptr) { m_end = ptr; }

    static inline hkMonitorStream* getInstancePtr();

    hkPadSpu<char*> m_start;
    hkPadSpu<char*> m_end;
    hkPadSpu<char*> m_capacity;
    hkPadSpu<char*> m_capacityMinus16;
    hkBool m_isBufferAllocatedOnTheHeap;
};

extern hkThreadLocalData<hkMonitorStream*> hkMonitorStream__m_instance;

inline hkMonitorStream* hkMonitorStream::getInstancePtr()
{
    return hkMonitorStream__m_instance.getData();
}

struct hkTimeFunctionHelper
{
    hkMonitorStream* m_streamPtr;

    __forceinline hkTimeFunctionHelper(hkMonitorStream* streamPtr) : m_streamPtr(streamPtr) {}
    __forceinline ~hkTimeFunctionHelper()
    {
        hkMonitorStream& stream = *m_streamPtr;
        if (stream.memoryAvailable())
        {
            hkMonitorStream::TimerCommand* __restrict h = reinterpret_cast<hkMonitorStream::TimerCommand*>(stream.getEnd());
            h->m_commandAndMonitor = "Et";
            h->setTime();
            stream.setEnd(reinterpret_cast<char*>(h + 1));
        }
    }
};

struct hknpQueryFilterData
{
    hknpMaterialId m_materialId;
    hkPadSpu<unsigned int> m_collisionFilterInfo;
    hkPadSpu<unsigned __int64> m_userData;

    __forceinline hknpQueryFilterData()
        : m_materialId(0xffffu)
        , m_collisionFilterInfo(0u)
        , m_userData(0ull)
    {
    }
};

struct hknpCollisionQuery
{
    hkPadSpu<hknpCollisionFilter*> m_filter;
    hknpQueryFilterData m_filterData;
    unsigned char m_levelOfDetail;

    __forceinline hknpCollisionQuery()
    {
        m_filter = 0;
        m_levelOfDetail = 0;
    }
};

__forceinline void hkcdRay_getEndPoint(const hkcdRay& ray, hkVector4f& endOut)
{
    endOut.setAddMul(ray.m_origin, ray.m_direction, ray.m_direction.getComponent<3>());
}

__forceinline void hkcdRay_setOriginDirection(hkcdRay& ray, hkVector4fParameter origin, hkVector4fParameter direction, hkSimdFloat32Parameter fraction)
{
    hkVector4f d = direction;
    d.setComponent<3>(fraction);
    d.zeroIfTrue(d.equalZero());
    ray.m_direction = d;

    hkVector4f invD;
    invD.setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_MAX>(d);
    invD.setInt24W(d.greaterEqualZero().getMask<hkVector4ComparisonMask::MASK_XYZ>());
    ray.m_invDirection = invD;
    ray.m_origin = origin;
}

__forceinline void hkcdRay_setEndPoints(hkcdRay& ray, hkVector4fParameter start, hkVector4fParameter end)
{
    hkVector4f d;
    d.setSub(end, start);
    hkcdRay_setOriginDirection(ray, start, d, hkSimdFloat32::getConstant<HK_QUADREAL_1>());
}

struct hknpRayCastQuery : public hknpCollisionQuery
{
    hkcdRay m_ray;
    hkFlags<hkcdRayQueryFlags::Enum, unsigned int> m_flags;

    __forceinline hknpRayCastQuery(hkVector4fParameter from, hkVector4fParameter to)
        : m_flags(hkcdRayQueryFlags::ENABLE_INSIDE_HITS)
    {
        hkcdRay_setEndPoints(m_ray, from, to);
    }
};

struct hknpShapeKeyPath
{
    unsigned int m_key;
    int m_size;

    __forceinline hknpShapeKeyPath()
        : m_key(0xffffffffu)
        , m_size(0)
    {
    }
};

struct hknpShapeQueryInfo
{
    hkPadSpu<const hknpBody*> m_body;
    hkPadSpu<const hknpShape*> m_rootShape;
    hkPadSpu<const hknpShape*> m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    hkPadSpu<const hkTransformf*> m_shapeToWorld;
    hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<unsigned int> m_shapeIsScaled;
    hkPadSpu<unsigned int> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;

    __forceinline hknpShapeQueryInfo()
    {
        m_body = 0;
        m_rootShape = 0;
        m_parentShape = 0;
        m_shapeToWorld = 0;
        m_shapeKeyMask = 0;
        m_shapeIsScaled = 0u;
        m_shapeScaleMode = 0u;
        m_shapeConvexRadius = 0.0f;
        m_shapeScale.setAll(1.0f);
        m_shapeScaleOffset.setZero();
    }
};

class hkRefCountedProperties;
class hknpShape : public hkReferencedObject
{
public:
    unsigned short m_flags;
    unsigned char m_numShapeKeyBits;
    unsigned char m_dispatchType;
    float m_convexRadius;
    unsigned __int64 m_userData;
    hkRefCountedProperties* m_properties;

    virtual void getType() const;
    virtual void calcSize() const;
    virtual void calcAabb() const;
    virtual void getMutationSignals() const;
    virtual void getNumberOfSupportVertices() const;
    virtual void getSupportVertices() const;
    virtual void getSupportingVertex() const;
    virtual void convertVertexIdsToVertices() const;
    virtual void getNumberOfFaces() const;
    virtual void getFaceInfo() const;
    virtual void getFaceVertices() const;
    virtual void getSupportingFace() const;
    virtual void calcMinAngleBetweenFaces() const;
    virtual void getSignedDistances() const;
    virtual void getSignedDistanceContacts() const;
    virtual void createShapeKeyMask() const;
    virtual void getShapeKeys() const;
    virtual void getLeafShapes() const;
    virtual void castRayImpl(
        hknpCollisionQueryContext* queryContext,
        const hknpRayCastQuery& query,
        const hknpQueryFilterData& targetShapeFilterData,
        const hknpShapeQueryInfo& targetShapeInfo,
        hknpCollisionQueryCollector* collector) const;
};

class hknpTriangleShape : public hknpShape
{
};

class hknpInplaceTriangleShape
{
public:
    hknpInplaceTriangleShape(float convexRadius);

    __forceinline hknpTriangleShape* getTriangleShape() const
    {
        return reinterpret_cast<hknpTriangleShape*>(const_cast<unsigned char*>(m_buffer));
    }

protected:
    __declspec(align(16)) unsigned char m_buffer[240];
};

struct hknpCollisionQueryContext
{
    const hknpCollisionQueryDispatcherBase* m_dispatcher;
    const hknpShapeTagCodec* m_shapeTagCodec;
    hknpTriangleShape* m_queryTriangle;
    hknpTriangleShape* m_targetTriangle;
    unsigned int m_externallyAllocatedTriangles;

    __forceinline hknpCollisionQueryContext(hknpTriangleShape* queryTriangle, hknpTriangleShape* targetTriangle)
        : m_dispatcher(0)
        , m_shapeTagCodec(0)
        , m_queryTriangle(queryTriangle)
        , m_targetTriangle(targetTriangle)
        , m_externallyAllocatedTriangles(1u)
    {
    }

    __forceinline ~hknpCollisionQueryContext()
    {
        if (!m_externallyAllocatedTriangles)
        {
            m_queryTriangle->removeReference();
            m_targetTriangle->removeReference();
        }
    }
};

struct hknpCollisionResult
{
    struct BodyInfo
    {
        hknpBodyId m_bodyId;
        hknpMaterialId m_shapeMaterialId;
        hkPadSpu<unsigned int> m_shapeKey;
        hkPadSpu<unsigned int> m_shapeCollisionFilterInfo;
        hkPadSpu<unsigned __int64> m_shapeUserData;

        __forceinline BodyInfo()
        {
            reset();
        }

        __forceinline void reset()
        {
            m_bodyId = hknpBodyId(0x7fffffffu);
            m_shapeKey = 0xffffffffu;
            m_shapeMaterialId = hknpMaterialId(0xffffu);
            m_shapeCollisionFilterInfo = 0u;
            m_shapeUserData = 0ull;
        }
    };

    hkVector4f m_position;
    hkVector4f m_normal;
    hkPadSpu<float> m_fraction;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    hknpCollisionQueryType::Enum m_queryType;
    hkPadSpu<unsigned int> m_hitResult;

    __forceinline hknpCollisionResult()
    {
        clear();
    }

    __forceinline void clear()
    {
        m_queryType = hknpCollisionQueryType::UNDEFINED;
        m_hitResult = 0u;
        m_position.setZero();
        m_fraction = 3.40282e+38f;
        m_normal.setZero();
        m_queryBodyInfo.reset();
        m_hitBodyInfo.reset();
    }
};

class hknpCollisionQueryCollector : public hkBaseObject
{
public:
    int m_hints;
    hkSimdFloat32 m_earlyOutThreshold;

    __forceinline hknpCollisionQueryCollector()
        : m_hints(0)
        , m_earlyOutThreshold(hkSimdFloat32::getConstant<HK_QUADREAL_HIGH>())
    {
    }

    virtual ~hknpCollisionQueryCollector() {}
    virtual void reset() = 0;
    virtual void addHit(const hknpCollisionResult& hit) = 0;
    virtual bool hasHit() const = 0;
    virtual int getNumHits() const = 0;
    virtual const hknpCollisionResult* getHits() const = 0;
};

class hknpClosestHitCollector : public hknpCollisionQueryCollector
{
public:
    hknpCollisionResult m_hit;
    hkBool m_hasHit;

    __forceinline hknpClosestHitCollector()
    {
        m_earlyOutThreshold = hkSimdFloat32::getConstant<HK_QUADREAL_HIGH>();
        m_hit.clear();
        m_hasHit = false;
    }

    virtual ~hknpClosestHitCollector() {}
    virtual void reset();
    virtual void addHit(const hknpCollisionResult& hit);
    virtual bool hasHit() const;
    virtual int getNumHits() const;
    virtual const hknpCollisionResult* getHits() const;
};

class hknpBody
{
public:
    hkTransformf m_transform;
    int m_flags;
    unsigned int m_collisionFilterInfo;
    const hknpShape* m_shape;
    hkAabb16 m_aabb;
    hknpBodyId m_id;
    hknpBodyId m_nextAttachedBodyId;
    unsigned int m_motionId;
    unsigned int m_broadPhaseId;
    hknpMaterialId m_materialId;
    unsigned char m_pad72[0x1e];

    __forceinline const hkTransformf& getTransform() const { return m_transform; }
};

class bhkNPCollisionObject
{
public:
    bool HasInstance() const;
    const hknpBody* GetBody() const;
};

class bhkPickData
{
public:
    hknpRayCastQuery npCastQuery;

    __forceinline const hknpRayCastQuery& QQuery() const { return npCastQuery; }
    void AddAllCollectorRayHit(const hknpCollisionResult& arResult);
};

class hknpShapeQueryInterface
{
public:
    static __forceinline void castRay(
        const hknpRayCastQuery& query,
        const hknpShape& shape,
        const hkTransformf& shapeToWorld,
        hknpCollisionQueryCollector* collector)
    {
        hkMonitorStream* streamPtr = hkMonitorStream::getInstancePtr();
        if (streamPtr->memoryAvailable())
        {
            hkMonitorStream::TimerCommand* __restrict h = reinterpret_cast<hkMonitorStream::TimerCommand*>(streamPtr->getEnd());
            h->m_commandAndMonitor = "TtCastRay";
            h->setTime();
            streamPtr->setEnd(reinterpret_cast<char*>(h + 1));
        }
        hkTimeFunctionHelper timerHelper(streamPtr);

        hknpInplaceTriangleShape triangleShape(0.0f);
        hknpCollisionQueryContext queryContext(0, triangleShape.getTriangleShape());
        hknpQueryFilterData targetShapeFilterData;
        hknpShapeQueryInfo targetShapeInfo;
        targetShapeInfo.m_shapeToWorld = &shapeToWorld;

        collector->m_earlyOutThreshold.setMin(collector->m_earlyOutThreshold, query.m_ray.m_direction.getComponent<3>());
        shape.castRayImpl(&queryContext, query, targetShapeFilterData, targetShapeInfo, collector);
    }
};

// src: PC_PDB_2019 0x140fda430  Projectile::PickSceneGraph::__l15::<lambda_3951ba7e7d986ceb1a09e2341f400625>::operator()
struct lambda_3951ba7e7d986ceb1a09e2341f400625
{
    bool& abIgnoreHead;
    bhkPickData& arPickData;
    bool& bhit;

    BSVisit::BSVisitControl operator()(bhkNPCollisionObject* apColObj) const;
};

BSVisit::BSVisitControl lambda_3951ba7e7d986ceb1a09e2341f400625::operator()(bhkNPCollisionObject* apColObj) const
{
    if (apColObj && apColObj->HasInstance())
    {
        const hknpBody* pBody = apColObj->GetBody();
        if (pBody)
        {
            CFilter filter(pBody->m_collisionFilterInfo);
            if (filter.QBipLayer() && !filter.QNoCollision() && (!abIgnoreHead || filter.GetBipedPart() != P_HEAD))
            {
                hkVector4f localStart;
                localStart.setTransformedInversePos(pBody->getTransform(), arPickData.QQuery().m_ray.m_origin);

                hkVector4f worldEnd;
                hkcdRay_getEndPoint(arPickData.QQuery().m_ray, worldEnd);
                hkVector4f localEnd;
                localEnd.setTransformedInversePos(pBody->getTransform(), worldEnd);

                hknpRayCastQuery query(localStart, localEnd);
                hknpClosestHitCollector collector;
                hknpShapeQueryInterface::castRay(query, *pBody->m_shape, pBody->getTransform(), &collector);

                if (collector.m_hasHit)
                {
                    hknpCollisionResult result = collector.m_hit;
                    result.m_hitBodyInfo.m_bodyId = pBody->m_id;
                    result.m_hitBodyInfo.m_shapeMaterialId = pBody->m_materialId;
                    result.m_hitBodyInfo.m_shapeCollisionFilterInfo = pBody->m_collisionFilterInfo;
                    result.m_hitBodyInfo.m_shapeUserData = pBody->m_shape->m_userData;
                    result.m_queryBodyInfo.m_shapeUserData = reinterpret_cast<unsigned __int64>(apColObj);
                    arPickData.AddAllCollectorRayHit(result);
                    bhit = true;
                }
            }
        }
    }
    return BSVisit::Continue;
}
}   // namespace ns_Projectile_lambda_3951ba7e_operator_call

// @f4 0x140fdb070  bscore/BSTArray.h:614
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSTArray_ConditionalRemove_lambda_18394d3d {
#define BSTARRAY_SPECIAL_MEMBERS

// Private stand-ins (Q5 debt): the kit has no Projectile or handle smart pointer header.
class Projectile {
public:
  char form[0x10];
  unsigned formFlags;
  char pad14[0x20 - 0x14];
  BSHandleRefObject handleRef;
  char pad30[0xb8 - 0x30];
  TESObjectCELL* pParentCell;
  char padC0[0x120 - 0xc0];
  unsigned ImpactsA_iSize;
  char pad128[0x260 - 0x128];
  unsigned long long stateFlags;
};

// FUN_ stand-in: Projectile::Check3DLoaded is protected in the game and this code calls it from a Projectile member
// (the lambda lives in one); a free function declaration binds to the same address.
extern bool Projectile_Check3DLoaded(Projectile *self);

template <class H> class BSPointerHandleSmartPointer {
public:
  Projectile *ptr;
  // Copy: the listing stores the pointer, then takes the reference and stores it again (an inline Set-style helper
  // after a member copy; the exact original spelling is unknown, this shape reproduces the bytes).
  BSPointerHandleSmartPointer(const BSPointerHandleSmartPointer &rhs) : ptr(rhs.ptr) { Set(rhs.ptr); }
  void Set(Projectile *object) {
    if (object)
      object->handleRef.IncRefCount();
    ptr = object;
  }
};
typedef BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile, HandleManager> > ProjectileHandle;

class ProjectileBeginUpdateEvent {
public:
  Projectile *projectile;
};
extern void BSTEventSource_ProjectileBeginUpdateEvent_Notify(BSTEventSource<ProjectileBeginUpdateEvent> *self, const ProjectileBeginUpdateEvent &arEvent);

template <class T, class Allocator> class BSTArray;
template <>
class BSTArray<ProjectileHandle, BSTArrayHeapAllocator> : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
  ProjectileHandle *entries() const { return static_cast<ProjectileHandle *>(data); }
  void Remove(unsigned int aiIndex, unsigned int aiHowMany);
  void RemoveFast(unsigned int aiIndex, unsigned int aiHowMany);
  // The game inlines the append here; the temporary functor is destroyed (vtable reset) right after AddUninitialized.
  void Push(const ProjectileHandle &item) {
    unsigned index = AddUninitialized(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(this), capacity, sizeof(ProjectileHandle));
    if (index != 0xffffffff)
      new (&entries()[index]) ProjectileHandle(item);
  }
  template <class F> void ConditionalRemove(const F &aFunctor, bool abRemoveFast);
};
typedef BSTArray<ProjectileHandle, BSTArrayHeapAllocator> ProjectileHandleList;

struct HandleIterator {
  ProjectileHandle *entry;
  HandleIterator(ProjectileHandleList &list, unsigned index) {
    entry = !list.size ? 0 : list.entries() + index;
  }
  HandleIterator(const HandleIterator &other) : entry(other.entry) {}
  ~HandleIterator() {}
  HandleIterator &operator=(const HandleIterator &rhs) {
    if (this != &rhs)
      entry = rhs.entry;
    return *this;
  }
  bool operator!=(const HandleIterator &other) const { return entry != other.entry; }
};

enum VisitAction { Stop, Continue };

// The object the lambda captures by reference: a pending list at +8 and an event source at +0x70.
struct ProjectileUpdateState {
  char pad00[8];
  BSTArray<ProjectileHandle, BSTArrayHeapAllocator> beginUpdate;
  char pad20[0x70 - 0x20];
  BSTEventSource<ProjectileBeginUpdateEvent> beginUpdateEvent;
};

class lambda_18394d3d1f885d14bf03714a86260bdf {
public:
  ProjectileUpdateState &state;
  // __forceinline: the game inlines the lambda body into ConditionalRemove (no separate operator() in the listing).
  __forceinline VisitAction operator()(ProjectileHandle &handle, bool &remove) const {
    Projectile *projectile = handle.ptr;
    if (!projectile) {
      remove = true;
    } else if (!static_cast<bool>((projectile->formFlags >> 21) & 1) && Projectile_Check3DLoaded(projectile)) {
      state.beginUpdate.Push(handle);
      ProjectileBeginUpdateEvent event;
      event.projectile = handle.ptr;
      BSTEventSource_ProjectileBeginUpdateEvent_Notify(&state.beginUpdateEvent, event);
      remove = true;
    } else {
      projectile = handle.ptr;
      remove = !projectile->pParentCell ||
               (static_cast<bool>((projectile->stateFlags >> 25) & 1) &&
                (!projectile->ImpactsA_iSize || static_cast<bool>((projectile->stateFlags >> 22) & 1)));
    }
    return Continue;
  }
};

// src: PC_PDB_2019 0x140fdb070
template <>
void ProjectileHandleList::ConditionalRemove<lambda_18394d3d1f885d14bf03714a86260bdf>(
    const lambda_18394d3d1f885d14bf03714a86260bdf &aFunctor, bool abRemoveFast) {
  ProjectileHandleList &list = *this;
  VisitAction action = Continue;
  HandleIterator curr(list, 0u);
  while (curr != HandleIterator(list, list.size) && action == Continue) {
    bool remove;
    action = aFunctor(*curr.entry, remove);
    if (remove) {
      if (abRemoveFast) {
        unsigned index = static_cast<unsigned>(curr.entry - list.entries());
        list.RemoveFast(index, 1);
        curr = HandleIterator(list, index);
      } else {
        unsigned index = static_cast<unsigned>(curr.entry - list.entries());
        list.Remove(index, 1);
        curr = HandleIterator(list, index);
      }
    } else {
      ++curr.entry;
    }
  }
}
}   // namespace ns_BSTArray_ConditionalRemove_lambda_18394d3d
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x140fdb250  bscore/BSTArray.h:614
namespace ns_BSTArray_ConditionalRemove_lambda_5c3f1ea4 {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// src: PC_PDB_2019 (BSTArrayIterator<T>: a pointer to the element)
template <class T>
class BSTArrayIterator
{
public:
    explicit BSTArrayIterator(T* apItem) : pItem(apItem) {}
    ~BSTArrayIterator() {}
    bool operator!=(const BSTArrayIterator& arRhs) const { return pItem != arRhs.pItem; }
    BSTArrayIterator& operator++()
    {
        ++pItem;
        return *this;
    }
    T& operator*() const { return *pItem; }

    T* pItem;
};

// src: modding community (BSTArray over the shared allocator and base)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data)); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + size); }

    void Remove(uint32_t auiIndex, uint32_t auiCount);
    void RemoveFast(uint32_t auiIndex, uint32_t auiCount);

    // The iterator forms: remove the element and return an iterator to the element now in its place.
    BSTArrayIterator<T> RemoveAt(const BSTArrayIterator<T>& arIter)
    {
        const uint32_t uiIndex = (uint32_t)(arIter.pItem - static_cast<T*>(Allocator::data));
        Remove(uiIndex, 1);
        return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + uiIndex);
    }
    BSTArrayIterator<T> RemoveFastAt(const BSTArrayIterator<T>& arIter)
    {
        const uint32_t uiIndex = (uint32_t)(arIter.pItem - static_cast<T*>(Allocator::data));
        RemoveFast(uiIndex, 1);
        return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + uiIndex);
    }

    template <class F>
    void ConditionalRemove(const F& aFunctor, bool abRemoveFast);
};

// Projectile: only the fields read here (a cell pointer at 0xb8, a count at 0x120, flags at 0x260; names assumed)
class TESObjectCELL;
class Projectile
{
public:
    char cData[0xb8];
    TESObjectCELL* pParentCell;          // 0xb8
    char cData2[0x60];
    unsigned int uiCount120;    // 0x120
    char cData3[0x13c];
    unsigned __int64 uiFlags;   // 0x260

    bool IsFlagSet(unsigned int auiBit) const { return ((uiFlags >> auiBit) & 1) != 0; }
};

class HandleManager;
template <class T, class Manager>
class BSPointerHandleManagerInterface;

// src: PC_PDB_2019 (BSPointerHandleSmartPointer: the object it keeps alive)
template <class Interface>
class BSPointerHandleSmartPointer
{
public:
    Projectile* get() const { return pObject; }

    Projectile* pObject;
};

typedef BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile, HandleManager> > ProjectileHandle;

// The lambda that marks projectiles to drop: gone, without a cell, or finished.
class lambda_5c3f1ea466157aee1d324f1da157560e
{
public:
    BSContainer::ForEachResult operator()(const ProjectileHandle& arspProjectile, bool& rbRemove) const
    {
        Projectile* pProjectile = arspProjectile.get();
        if (!pProjectile || !pProjectile->pParentCell)
            rbRemove = true;
        else if (pProjectile->IsFlagSet(25) && (pProjectile->uiCount120 == 0 || pProjectile->IsFlagSet(22)))
            rbRemove = true;
        return BSContainer::Continue;
    }
};

// Removes the elements the functor marks, until the functor stops.
// src: PC_PDB_2019 0x140fdb250
template <class T, class Allocator>
template <class F>
void BSTArray<T, Allocator>::ConditionalRemove(const F& aFunctor, bool abRemoveFast)
{
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    BSTArrayIterator<T> it = begin();
    while (it != end() && eResult == BSContainer::Continue)
    {
        bool bRemove = false;
        eResult = aFunctor(*it, bRemove);
        if (bRemove)
        {
            if (abRemoveFast)
                it = RemoveFastAt(it);
            else
                it = RemoveAt(it);
        }
        else
            ++it;
    }
}

template void BSTArray<ProjectileHandle>::ConditionalRemove<lambda_5c3f1ea466157aee1d324f1da157560e>(
    const lambda_5c3f1ea466157aee1d324f1da157560e& aFunctor, bool abRemoveFast);
}   // namespace ns_BSTArray_ConditionalRemove_lambda_5c3f1ea4

// @f4 0x140fdb340  bscore/BSTArray.h:614
namespace ns_BSTArray_ConditionalRemove_lambda_8640bcf2 {
// src: PC_PDB_2019 0x1403cd810
// BSTArray<BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile, HandleManager> >,BSTArrayHeapAllocator>::ConditionalRemove<lambda> (Shared/TESForms/World/TESObjectCELL.cpp):
// walks the references, asks the functor about each one and takes out every one it marks for deletion.


class Projectile;

// src: PC_PDB_2019 (BSPointerHandleSmartPointer<T>, reduced)
template <class T>
class BSPointerHandleSmartPointer
{
public:
    T* m_pObject;
};

namespace BSContainer
{
    // src: PC_PDB_2019
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

struct CellReferenceRemoveFunctor;

// src: PC_PDB_2019 (<lambda_0a52b60d259b96c7ed2f6c50156a8cdb>::operator(), TESObjectCELL.cpp)
BSContainer::ForEachResult Projectile_lambda_8640bcf2_operator_call(const CellReferenceRemoveFunctor* apFunctor, BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile, HandleManager> >& arRef,
                                         bool& abShouldDelete);

// The lambda of TESObjectCELL.cpp handed to ConditionalRemove.
struct CellReferenceRemoveFunctor
{
    BSContainer::ForEachResult operator()(BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile, HandleManager> >& arRef, bool& abShouldDelete) const
    {
        return Projectile_lambda_8640bcf2_operator_call(this, arRef, abShouldDelete);
    }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class iterator
    {
    public:
        iterator(T* apItem) : pItem(apItem) {}
        ~iterator() {}

        bool operator!=(const iterator& arRHS) const { return pItem != arRHS.pItem; }
        T& operator*() const { return *pItem; }
        iterator& operator++()
        {
            ++pItem;
            return *this;
        }

        T* pItem;
    };

    iterator begin() { return iterator(this->size == 0 ? 0 : (T*)this->data); }
    iterator end() { return iterator(this->size == 0 ? 0 : (T*)this->data + this->size); }
    iterator at(unsigned int auiIndex) { return iterator(this->size == 0 ? 0 : (T*)this->data + auiIndex); }

    void Remove(unsigned int auiIndex, unsigned int auiCount);
    void RemoveFast(unsigned int auiIndex, unsigned int auiCount);

    template <class F>
    void ConditionalRemove(const F& aFunctor, bool abRemoveFast)
    {
        iterator it = begin();
        BSContainer::ForEachResult result = BSContainer::kContinue;
        while (it != end() && result == BSContainer::kContinue) {
            bool bshouldDelete = false;
            result = aFunctor(*it, bshouldDelete);
            if (bshouldDelete) {
                unsigned int index = (unsigned int)(it.pItem - (T*)this->data);
                if (abRemoveFast) {
                    RemoveFast(index, 1);
                    it = at(index);
                } else {
                    Remove(index, 1);
                    it = at(index);
                }
            } else {
                ++it;
            }
        }
    }
};

template void BSTArray<BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile, HandleManager> >, BSTArrayHeapAllocator>::ConditionalRemove<CellReferenceRemoveFunctor>(
    const CellReferenceRemoveFunctor& aFunctor, bool abRemoveFast);
}   // namespace ns_BSTArray_ConditionalRemove_lambda_8640bcf2

// @f4 0x140fdb440  bscore/BSTArray.h:648
namespace ns_BSTArray_ConditionalRemove_lambda_b505f105 {
// src: PC_PDB_2019 0x140fdb440
// BSTArray<BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile,HandleManager> >,
// BSTArrayHeapAllocator>::ConditionalRemove<lambda> (Game/Ai/Combat/Projectile.cpp): drops the handles of projectiles
// that are gone or finished; a finished projectile that still exists is taken out of its cell, its 3D is released and
// it is queued for deferred deletion. Its lambda's type name cannot be written in source, so it is a FUN_ member here.

class TESObjectREFR;

// src: PC_PDB_2019 (BSUntypedPointerHandle<21, 5>, BSPointerHandle<T>)
template <int FREE_LIST_BITS, int AGE_SHIFT>
class BSUntypedPointerHandle {
public:
    uint32_t iBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
};

// src: PC_PDB_2019 (TESForm, TESObjectREFR, Projectile: only the fields read here)
class TESObjectCELL {
public:
    void RemoveReference(TESObjectREFR* apRef);
};

class TESObjectREFR {
public:
    BSPointerHandle<TESObjectREFR> GetHandle();

    char unk000[0x14];
    uint32_t formID;                // 014
    char unk018[0xb8 - 0x18];
    TESObjectCELL* parentCell;      // 0b8
};

bool TESObjectREFR_GetRefPersists(TESObjectREFR* apRef);  // TESObjectREFR::GetPersistFlagValue

class Projectile : public TESObjectREFR {
public:
    char unk0c0[0x120 - 0xc0];
    uint32_t uiImpacts;             // 120 (reasoned name)
    char unk124[0x260 - 0x124];
    uint64_t uiFlags;               // 260

    bool GetFlag22() const { return ((uiFlags >> 22) & 1) != 0; }
    bool GetFlag25() const { return ((uiFlags >> 25) & 1) != 0; }
};

class TESDataHandler {
public:
    bool IsFormIDCreated(uint32_t auiFormID);
};
extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;   // TESDataHandler::pinstanceS

class TaskQueueInterface {
public:
    void QueueSet3DNull(TESObjectREFR* apRef);
};
extern TaskQueueInterface* TaskQueueInterface_pInstance;   // TaskQueueInterface singleton

namespace DeferredDeleter {
    void Add(const BSPointerHandle<TESObjectREFR>& arHandle);
}


// src: PC_PDB_2019 (BSPointerHandleSmartPointer<Interface>, reduced)
template <class Interface>
class BSPointerHandleSmartPointer {
public:
    Projectile* pObject;
};

typedef BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile, HandleManager> > ProjectileHandle;

namespace BSContainer {
    enum ForEachResult {
        kStop = 0,
        kContinue = 1
    };
}

// The lambda of Projectile.cpp handed to ConditionalRemove.
struct ProjectileCleanupFunctor {
    BSContainer::ForEachResult operator()(ProjectileHandle& arHandle, bool& abShouldDelete) const
    {
        Projectile* pProjectile = arHandle.pObject;
        if (!pProjectile) {
            abShouldDelete = true;
        } else if (!pProjectile->parentCell ||
                   (pProjectile->GetFlag25() && (!pProjectile->uiImpacts || pProjectile->GetFlag22()))) {
            if (BSTSingletonSDMBase_pinstanceS_TESDataHandler->IsFormIDCreated(pProjectile->formID) && !TESObjectREFR_GetRefPersists(pProjectile)) {
                if (pProjectile->parentCell)
                    pProjectile->parentCell->RemoveReference(pProjectile);
                TaskQueueInterface_pInstance->QueueSet3DNull(pProjectile);
                DeferredDeleter::Add(pProjectile->GetHandle());
            }
            abShouldDelete = true;
        }
        return BSContainer::kContinue;
    }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    class iterator {
    public:
        iterator(T* apItem) : pItem(apItem) {}
        ~iterator() {}

        bool operator!=(const iterator& arRHS) const { return pItem != arRHS.pItem; }
        T& operator*() const { return *pItem; }
        iterator& operator++()
        {
            ++pItem;
            return *this;
        }

        T* pItem;
    };

    __forceinline iterator begin() { return iterator(this->size == 0 ? 0 : (T*)this->data); }
    __forceinline iterator end() { return iterator(this->size == 0 ? 0 : (T*)this->data + this->size); }
    __forceinline iterator at(unsigned int auiIndex) { return iterator(this->size == 0 ? 0 : (T*)this->data + auiIndex); }

    void Remove(unsigned int auiIndex, unsigned int auiCount);
    void RemoveFast(unsigned int auiIndex, unsigned int auiCount);

    // ConditionalRemove<lambda>
    void ConditionalRemove(ProjectileCleanupFunctor& aFunctor, bool abRemoveFast)
    {
        iterator it = begin();
        BSContainer::ForEachResult result = BSContainer::kContinue;
        while (it != end() && result == BSContainer::kContinue) {
            bool bShouldDelete = false;
            result = aFunctor(*it, bShouldDelete);
            if (bShouldDelete) {
                unsigned int index = (unsigned int)(it.pItem - (T*)this->data);
                if (abRemoveFast) {
                    RemoveFast(index, 1);
                    it = at(index);
                } else {
                    Remove(index, 1);
                    it = at(index);
                }
            } else {
                ++it;
            }
        }
    }
};

template void BSTArray<ProjectileHandle, BSTArrayHeapAllocator>::ConditionalRemove(ProjectileCleanupFunctor& aFunctor,
                                                                                bool abRemoveFast);
}   // namespace ns_BSTArray_ConditionalRemove_lambda_b505f105

// @f4 0x140fdb5a0  bscore/BSTArray.h:614
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace ns_BSTArray_ConditionalRemove_lambda_d5e3f59c {
#define BSTARRAYHEAP_SPECIAL_MEMBERS

namespace BSContainer
{
// src: PC_PDB_2019 (BSContainer::ForEachResult)
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}

template <class T>
class BSTArrayIterator : public BSTIteratorBase
{
public:
    explicit BSTArrayIterator(T* apEntry) : pEntry(apEntry) {}
    // The iterator to an index (null in an empty array).
    template <class Array>
    BSTArrayIterator(Array& arArray, uint32_t auiIndex)
    {
        if (!arArray.size)
            pEntry = 0;
        else
            pEntry = static_cast<T*>(arArray.data) + auiIndex;
    }
    T& operator*() const { return *pEntry; }
    BSTArrayIterator& operator++()
    {
        ++pEntry;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& arOther) const { return pEntry != arOther.pEntry; }

    T* pEntry;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;

    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(this->data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(this->data) + size); }

    void Remove(uint32_t auiIndex, uint32_t auiCount);       // out of line for this element type
    void RemoveFast(uint32_t auiIndex, uint32_t auiCount);   // out of line for this element type

    // Removes the item at the iterator, keeping the order; gives the iterator to the item now at its place.
    iterator RemoveAt(iterator aIter)
    {
        const uint32_t uiIndex = static_cast<uint32_t>(aIter.pEntry - static_cast<T*>(this->data));
        Remove(uiIndex, 1);
        return iterator(*this, uiIndex);
    }

    // Removes the item at the iterator by moving the last item into its place.
    iterator RemoveFast(iterator aIter)
    {
        const uint32_t uiIndex = static_cast<uint32_t>(aIter.pEntry - static_cast<T*>(this->data));
        RemoveFast(uiIndex, 1);
        return iterator(*this, uiIndex);
    }

    // Removes every item the functor marks, until it says stop.
    template <class F>
    void ConditionalRemove(F& aFunctor, bool abRemoveFast)
    {
        iterator it = begin();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        while (it != end() && eResult == BSContainer::kContinue)
        {
            bool bshouldDelete = false;
            eResult = aFunctor(*it, bshouldDelete);
            if (bshouldDelete)
            {
                if (abRemoveFast)
                    it = RemoveFast(it);
                else
                    it = RemoveAt(it);
            }
            else
            {
                ++it;
            }
        }
    }
};

template <class T, class Unused>
class BSPointerHandle
{
public:
    unsigned int iBits;
};
template <int A, int B>
class BSUntypedPointerHandle;
class TESObjectREFR;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

class TESObjectCELL
{
public:
    void RemoveReference(TESObjectREFR* apRef);   // 0x1403b6420
};

// src: PC_PDB_2019 (TESObjectREFR; only what is used here)
class TESObjectREFR
{
public:
    ObjectRefHandle GetHandle();    // 0x140411410
    bool GetRefPersists();           // TESObjectREFR::GetPersistFlagValue (no map name)

    char cPad000[0x14];
    unsigned int iFormID;           // 0x14
    char cPad018[0xb8 - 0x18];
    TESObjectCELL* pParentCell;     // 0xb8
    char cPad0c0[0x110 - 0xc0];
};

// src: PC_PDB_2019 (Projectile; the impacts array and the flags)
class Projectile : public TESObjectREFR
{
public:
    BSTArray<unsigned char, BSTArrayHeapAllocator> ImpactsA;   // 0x110
    char cPad128[0x260 - 0x128];
    unsigned __int64 uiFlags;                                  // 0x260
};

class TESDataHandler
{
public:
    bool IsFormIDCreated(unsigned int auiFormID);   // 0x14011b060
};
extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;   // the TESDataHandler singleton

class TaskQueueInterface
{
public:
    void QueueSet3DNull(TESObjectREFR* apRef);   // 0x140d5b420
};
extern TaskQueueInterface* TaskQueueInterface_pInstance;   // the TaskQueueInterface singleton

namespace DeferredDeleter
{
void Add(const ObjectRefHandle& arHandle);   // 0x140d241c0
}


// src: PC_PDB_2019 (BSPointerHandleSmartPointer: the object, kept alive while the handle is valid)
template <class Interface>
class BSPointerHandleSmartPointer;
template <>
class BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile, HandleManager> >
{
public:
    Projectile* get() const { return pObject; }

    Projectile* pObject;
};
typedef BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile, HandleManager> > ProjectilePtr;

class ProjectileManager;

void DoUpdate_Projectile(Projectile* apProjectile, RunAnimationsParams& arParams);   // `anonymous namespace'::DoUpdate (no spellable name)

// The closure of the projectile update lambda (<lambda_d5e3f59cd69cc32662d089f97067228f>): captures this and the
// animation parameters by reference.
struct lambda_d5e3f59cd69cc32662d089f97067228f
{
    ProjectileManager* pThis;
    RunAnimationsParams& rParams;

    BSContainer::ForEachResult operator()(ProjectilePtr& aspProjectile, bool& abShouldDelete) const
    {
        Projectile* pProjectile = aspProjectile.get();
        if (!pProjectile) {
            abShouldDelete = true;
        } else if (!pProjectile->pParentCell
                   || (static_cast<bool>((pProjectile->uiFlags >> 25) & 1)
                       && (pProjectile->ImpactsA.size == 0 || static_cast<bool>((pProjectile->uiFlags >> 22) & 1)))) {
            if (BSTSingletonSDMBase_pinstanceS_TESDataHandler->IsFormIDCreated(pProjectile->iFormID) && !pProjectile->GetRefPersists()) {
                TESObjectCELL* pCell = pProjectile->pParentCell;
                if (pCell)
                    pCell->RemoveReference(pProjectile);
                TaskQueueInterface_pInstance->QueueSet3DNull(pProjectile);
                DeferredDeleter::Add(pProjectile->GetHandle());
            }
            abShouldDelete = true;
        } else {
            DoUpdate_Projectile(pProjectile, rParams);
        }
        return BSContainer::kContinue;
    }
};

// src: PC_PDB_2019 0x140fdb5a0
template void BSTArray<ProjectilePtr, BSTArrayHeapAllocator>::ConditionalRemove<const lambda_d5e3f59cd69cc32662d089f97067228f>(
    const lambda_d5e3f59cd69cc32662d089f97067228f& aFunctor, bool abRemoveFast);
}   // namespace ns_BSTArray_ConditionalRemove_lambda_d5e3f59c
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")

// @f4 0x140fdb900  bscore/BSTArray.inl:1352
namespace ns_BSTArray_ConstructItems_WobbleControl {
struct __declspec(align(16)) NiPoint4 {
    float x, y, z, w;
    void Set(float newX, float newY, float newZ, float newW) {
        x = newX;
        y = newY;
        z = newZ;
        w = newW;
    }
};
struct NiMatrix3 {
    NiPoint4 row[3];
    NiMatrix3& operator=(const NiMatrix3& other) {
        for (int i = 0; i < 3; ++i) {
            const NiPoint4& source = other.row[i];
            row[i].Set(source.x, source.y, source.z, source.w);
        }
        return *this;
    }
};

class NiAVObject {
public:
    unsigned char objectState[0x30];
    NiMatrix3 localRotation;
};

class Projectile;
struct ProjectileVTable {
    void* precedingMethods[0x8c];
    NiAVObject* (*Get3D)(const Projectile*);
};
template<unsigned IndexBits, unsigned AgeBits>
class BSUntypedPointerHandle {
public:
    unsigned value;
};
template<class T, class Handle>
class BSPointerHandle : public Handle {
public:
    BSPointerHandle() { value = 0; }
    BSPointerHandle(const BSPointerHandle& other) { value = other.value; }
};
typedef BSPointerHandle<Projectile, BSUntypedPointerHandle<21,5> > ProjectileHandle;
extern ProjectileHandle BSUntypedPointerHandle_21_5_hNull;
extern ProjectileHandle BSPointerHandleManagerInterface_Projectile_HandleManager_CreateHandle(Projectile* apPtr);

template<class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static BSPointerHandle<T, BSUntypedPointerHandle<21,5> > GetHandle(T* ptr) {
        if (ptr && !(ptr->refCount & 0x3ff))
            return BSUntypedPointerHandle_21_5_hNull;
        return BSPointerHandleManagerInterface_Projectile_HandleManager_CreateHandle(ptr);
    }
};

class Projectile {
public:
    const ProjectileVTable* methods;
    unsigned char referenceState[0x20];
    long refCount;
    class WobbleControl {
        NiMatrix3 OriginalRotation;
        ProjectileHandle hProjectile;
        float fElapsedTime;
    public:
        WobbleControl(Projectile* projectile) : fElapsedTime(0.0f) {
            hProjectile = BSPointerHandleManagerInterface<Projectile, HandleManager>::GetHandle(projectile);
            NiAVObject* object = projectile->methods->Get3D(projectile);
            if (object)
                OriginalRotation = object->localRotation;
        }
    };
};

template<class T, class A>
class BSTArray : public A, public BSTArrayBase {
    template<class P> void ConstructItems(unsigned aiStartIndex, unsigned aiCount, P aP0);
};

template<> template<>
// src: PC_PDB_2019 0x140fdb900
void BSTArray<Projectile::WobbleControl, BSTArrayHeapAllocator>::ConstructItems<Projectile*>(
    unsigned aiStartIndex, unsigned aiCount, Projectile* aP0)
{
    Projectile::WobbleControl* next = static_cast<Projectile::WobbleControl*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) Projectile::WobbleControl(aP0);
}
}   // namespace ns_BSTArray_ConstructItems_WobbleControl

// @f4 0x142ab5e80  game/ai/combat/Projectile.cpp:120
namespace ns_init_bProjectileDebug {
// src: PC_PDB_2019 0x142ab5e80: bProjectileDebug. One definition, two functions: its dynamic initializer 0x142ab5e80 and its atexit
// destructor 0x142be8ed0.
SettingT<INISettingCollection> bProjectileDebug("bProjectileDebug:Combat", false);
}   // namespace ns_init_bProjectileDebug

// @f4 0x142ab5ee0  game/ai/combat/Projectile.cpp:122
namespace ns_init_bVATSProjectileDebug {
// src: PC_PDB_2019 0x142ab5ee0: bVATSProjectileDebug. One definition, two functions: its dynamic initializer 0x142ab5ee0 and its atexit
// destructor 0x142be8f10.
SettingT<INISettingCollection> bVATSProjectileDebug("bVATSProjectileDebug:Combat", false);
}   // namespace ns_init_bVATSProjectileDebug

// @f4 0x142be8ed0
namespace ns_atexit_bProjectileDebug {
// src: PC_PDB_2019 0x142ab5e80: bProjectileDebug. One definition, two functions: its dynamic initializer 0x142ab5e80 and its atexit
// destructor 0x142be8ed0.
SettingT<INISettingCollection> bProjectileDebug("bProjectileDebug:Combat", false);
}   // namespace ns_atexit_bProjectileDebug

// @f4 0x142be8f10
// src: PC_PDB_2019 0x142ab5ee0: bVATSProjectileDebug. One definition, two functions: its dynamic initializer 0x142ab5ee0 and its atexit
// destructor 0x142be8f10.
SettingT<INISettingCollection> bVATSProjectileDebug("bVATSProjectileDebug:Combat", false);

// @f4 0x142be9080
// src: PC_PDB_2019 0x142ab6000: fProjectileDebugDuration. One definition, two functions: its dynamic initializer 0x142ab6000 and its atexit
// destructor 0x142be9080.
SettingT<INISettingCollection> fProjectileDebugDuration("fProjectileDebugDuration:Combat", 5.0f);

// @f4 0x142be90c0
// src: PC_PDB_2019 0x142ab6070: fProjectileDefaultWaterSplashSize. One definition, two functions: its dynamic initializer 0x142ab6070 and its atexit
// destructor 0x142be90c0.
SettingT<INISettingCollection> fProjectileDefaultWaterSplashSize("fProjectileDefaultWaterSplashSize:Combat", 10.0f);

// @f4 0x142be9100
// src: PC_PDB_2019 0x142ab60e0: fProjectileMaxPenetration. One definition, two functions: its dynamic initializer 0x142ab60e0 and its atexit
// destructor 0x142be9100.
SettingT<INISettingCollection> fProjectileMaxPenetration("fProjectileMaxPenetration:Combat", 120.0f);

// @f4 0x142be9140
// src: PC_PDB_2019 0x142ab6150: fProjectileNearMissDist. One definition, two functions: its dynamic initializer 0x142ab6150 and its atexit
// destructor 0x142be9140.
SettingT<INISettingCollection> fProjectileNearMissDist("fProjectileNearMissDist:Combat", 400.0f);
