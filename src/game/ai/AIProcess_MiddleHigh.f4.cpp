// Functions of game/ai/AIProcess_MiddleHigh in the original source (src: PDB 1.10.155).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSSIMPLELIST_SPECIAL_MEMBERS
#define BSSPINLOCK_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS
#define HKVOLATILE_SPECIAL_MEMBERS
#define HK_DISABLE_MATH_CONSTRUCTORS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "MagicTarget.h"
#include "ActorValueOwner.h"
#include "AITimer.h"
#include "BSReadWriteLock.h"
#include <intrin.h>
#include "TESForm.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include "NiPoint3.h"
#include "NiMatrix3.h"
#include "NiTransform.h"
#include "BSFixedString.h"
#include "BSIntrusiveRefCounted.h"
#include <stddef.h>
#include "NiRefObject.h"
#include "BSSpinLock.h"
#include <new>
#include "BSScrapArray.h"
#include "BSFaceGenAnimationData.h"
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"
#include <DirectXMath.h>
#include "BSPointerHandle.h"
#include <math.h>
#include <xmmintrin.h>
#include "NiPointer.h"
#include "Actor.h"
#include "NiExtraData.h"
#include "BSSimpleList.h"
#include "ActorPackage.h"
#include "Setting.h"
#include "BaseFormComponent.h"
#include "NiPoint3A.h"
#include "IMovementState.h"
#include "OBJ_REFR.h"
#include <float.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "BSTEventSource.h"
#include "AITimeStamp.h"
#include "BSTSmartPointer_ActiveEffect_BSTSmartPointerIntrusiveRefCount.h"
#include <string.h>
#include "shared/BGSEquipIndex.h"
#include "shared/SubgraphIdentifier.h"
#include "BSTArray_inst.h"
#include "shared/HandleManager.h"
#include "shared/SubgraphHandle.h"
#include "NiAVObject.h"
#include "shared/TESObjectWEAP.h"
#include "ENUM_FORM_ID.h"
#include "shared/BSTArrayConstIterator.h"
#include "shared/BSPointerHandleManagerInterface.h"
#include "shared/BGSObjectInstance.h"
#include "shared/BSTObjectArenaScrapAllocBase.h"
#include "BSTSingletonImplicit.h"
#include "BSTEventSink.h"
#include "types/BGSEquipSlot.h"
#include "types/TESContainer.h"
#include "types/ScrapHeap.h"
#include "types/EquippedItem.h"
#include "types/EquippedWeapon.h"
#include "types/RACE_DATA.h"
#include "types/TBO_InstanceData.h"
#include "types/EquippedItemData.h"
#include "types/MiddleLowProcessData.h"
#include "types/MuzzleFlash.h"
#include "types/BGSKeyword.h"
#include "types/BSLightingShaderProperty.h"
#include "types/BSClothExtraData.h"
#include "NiObjectNET.h"
#include "types/BSTObjectArenaScrapAlloc.h"
#include "types/Calendar.h"
#include "types/PackageTarget.h"
#include "types/ObjectstoAcquire.h"
#include "types/HighProcessData.h"
#include "types/MiddleHighProcessData.h"
#include "types/BGSLocation.h"
#include "types/BGSScene.h"
#include "types/AimModel.h"
#include "types/TESPackage.h"
#include "types/ActorPackageData.h"
#include "types/CachedValues.h"
#include "types/PlayerCamera.h"
#include "types/ExtraDataList.h"
#include "types/BSAnimationGraphEvent.h"
#include "types/BipedAnim.h"
#include "types/TESObjectCELL.h"
#include "types/IAnimationStanceData.h"
#include "types/NiNode.h"
#include "types/bhkNPCollisionObject.h"
#include "types/Crime.h"
#include "types/TESRace.h"
#include "types/RagdollFurnitureModifier.h"
#include "enums/BSCRC32.h"
#include "enums/BSContainer.h"
#include "enums/NV_COOLER_ACTIVITY_LEVEL.h"
#include "enums/SIT_SLEEP_STATE.h"

// @f4 0x140e6e8c0  game/ai/AIProcess_MiddleHigh.cpp:677
namespace ns_EquippedItem_LoadGame {
extern int MemoryManager_Instance_uiinitFence;struct Allocator{void MemoryManager_UpdateInitState(int*);void* MemoryManager_Allocate(size_t,unsigned,bool);};extern Allocator MemoryManager_Instance_cbuffer;
inline void* Allocate(size_t n){if(MemoryManager_Instance_uiinitFence!=2)MemoryManager_Instance_cbuffer.MemoryManager_UpdateInitState(&MemoryManager_Instance_uiinitFence);return MemoryManager_Instance_cbuffer.MemoryManager_Allocate(n,0,false);}
TESForm* TESForm_GetFormByNumericID(unsigned);
class BGSLoadFormBuffer{public:void BGSLoadGameBuffer_LoadFormID(unsigned*);void BGSLoadGameBuffer_LoadDataEndian(void*,unsigned,unsigned);};class EquippedItem;
struct Instance{void* base;void* extra;void BGSObjectInstance_LoadGame_BGSLoadFormBuffer(BGSLoadFormBuffer*);};struct Index{unsigned value;void BGSEquipIndex_LoadGame(BGSLoadFormBuffer*);};
class EquippedWeaponData{public:virtual void Delete();virtual void Release();virtual void Save();virtual void Load(BGSLoadFormBuffer*,EquippedItem*);long count;unsigned unk0c;
unsigned long long unk10;unsigned long long unk18;unsigned long long unk20;unsigned long long unk28;unsigned long long unk30;unsigned long long unk38;unsigned long long unk40;unsigned long long unk48;unsigned long long unk50;unsigned long long unk58;unsigned long long unk60;unsigned long long unk68;unsigned long long unk70;unsigned long long unk78;unsigned long long unk80;unsigned long long unk88;unsigned long long unk90;unsigned long long unk98;unsigned long long unka0;EquippedWeaponData();static void* operator new(size_t n){return Allocate(n);}};
extern unsigned EquippedWeaponData_GetClassType_local_static_guard,EquippedWeaponData_GetClassType_uitype;extern char str_EquippedWeaponData[];void BSCRC32_GenerateCRC_char_ForceCaseMode(unsigned*,const char*,unsigned,bool);
class EquippedItem{public:Instance item;BGSEquipSlot* slot;Index index;EquippedWeaponData* data;void LoadGame(BGSLoadFormBuffer*);};
// src: PC_PDB_2019 0x140e6e8c0
void EquippedItem::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer){item.BGSObjectInstance_LoadGame_BGSLoadFormBuffer(apLoadGameBuffer);unsigned formid=0;apLoadGameBuffer->BGSLoadGameBuffer_LoadFormID(&formid);slot=dynamic_cast<BGSEquipSlot*>(TESForm_GetFormByNumericID(formid));index.BGSEquipIndex_LoadGame(apLoadGameBuffer);unsigned uidataType=0;apLoadGameBuffer->BGSLoadGameBuffer_LoadDataEndian(&uidataType,4,4);if(uidataType){unsigned crc;if(!(EquippedWeaponData_GetClassType_local_static_guard&1)){EquippedWeaponData_GetClassType_local_static_guard|=1;unsigned generated;BSCRC32_GenerateCRC_char_ForceCaseMode(&generated,str_EquippedWeaponData,BSCRC32::FORCE_CASE_NONE,false);crc=generated;EquippedWeaponData_GetClassType_uitype=crc;}else crc=EquippedWeaponData_GetClassType_uitype;EquippedWeaponData* created=0;if(uidataType==crc)created=new EquippedWeaponData;EquippedWeaponData* old=data;if(old!=created){if(created)_InterlockedIncrement(&created->count);data=created;if(old&&!_InterlockedDecrement(&old->count))old->Release();}data->Load(apLoadGameBuffer,this);}}
}   // namespace ns_EquippedItem_LoadGame

// @f4 0x140e6ee50  game/ai/AIProcess_MiddleHigh.cpp:751
#pragma push_macro("BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_EquippedWeaponData_GenerateFireLocationData {
// src: PC_PDB_2019 0x140e6ee50
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS

template <class T>
struct BSTSmartPointerIntrusiveRefCount {
    static void Acquire(T* apObject) {
        if (apObject) {
            _InterlockedIncrement(reinterpret_cast<long*>(&apObject->uiRefCount));
        }
    }
    static void Release(T* apObject) {
        if (apObject && apObject->DecRef() == 0) {
            delete apObject;
        }
    }
};

template <class T, template <class> class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& arOther) : pPtr(arOther.pPtr) {
        RefCountPolicy<T>::Acquire(pPtr);
    }
    ~BSTSmartPointer() {
        RefCountPolicy<T>::Release(pPtr);
    }
    BSTSmartPointer& operator=(BSTSmartPointer&& arOther) {
        if (pPtr != arOther.pPtr) {
            T* pTemp = pPtr;
            pPtr = arOther.pPtr;
            arOther.pPtr = pTemp;
        }
        return *this;
    }
    T* operator->() const { return pPtr; }
    operator bool() const { return pPtr != 0; }

    T* pPtr;
};

template <class T1, class T2>
struct BSTTuple {
    T1 first;
    T2 second;
};

template <class T>
class AnimationStanceFireLocationData {
public:
    unsigned long long unk000;
    unsigned long long unk008;
    unsigned long long unk010;
    unsigned long long unk018;
    unsigned long long unk020;
    void AnimationStanceFireLocationData_NiPoint3_dtor();
    ~AnimationStanceFireLocationData() {
        AnimationStanceFireLocationData_NiPoint3_dtor();
    }
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    void DestructItems(unsigned int auiStart, unsigned int auiCount) {
        T* pItems = static_cast<T*>(data) + auiStart;
        for (unsigned int i = 0; i < auiCount; ++i) {
            pItems[i].~T();
        }
    }
    void Clear() {
        if (data) {
            DestructItems(0, size);
            Deallocate();
            size = 0;
        }
    }
};

class NiAVObject {
public:
    unsigned long long unk000;
    unsigned long long unk008;
    unsigned long long unk010;
    unsigned long long unk018;
    unsigned long long unk020;
    unsigned long long unk028;
    unsigned long long unk030;
    unsigned long long unk038;
    unsigned long long unk040;
    unsigned long long unk048;
    unsigned long long unk050;
    unsigned long long unk058;
    unsigned long long unk060;
    unsigned long long unk068;
    NiTransform m_World;
};

class IAnimationStanceData : public BSIntrusiveRefCounted {
public:
    virtual ~IAnimationStanceData();
    virtual void AddNodeLocationData();
    virtual void vfunc2();
    virtual void vfunc3();
    virtual void GenerateNodeLocationDataArray();
    virtual void GenerateFireLocationDataArray(
        unsigned int auiKey,
        const NiAVObject* apRoot,
        const NiPoint3& arFireLocationOffset,
        BSTArray<BSTTuple<unsigned int, AnimationStanceFireLocationData<NiPoint3> >, BSTArrayHeapAllocator>& arOutArray);
};

struct MiddleHighProcessData {
    unsigned long long unk000;
    unsigned long long unk008;
    unsigned long long unk010;
    unsigned long long unk018;
    unsigned long long unk020;
    unsigned long long unk028;
    unsigned long long unk030;
    unsigned long long unk038;
    unsigned long long unk040;
    unsigned long long unk048;
    unsigned long long unk050;
    unsigned long long unk058;
    unsigned long long unk060;
    unsigned long long unk068;
    unsigned long long unk070;
    unsigned long long unk078;
    unsigned long long unk080;
    unsigned long long unk088;
    unsigned long long unk090;
    unsigned long long unk098;
    unsigned long long unk0a0;
    unsigned long long unk0a8;
    unsigned long long unk0b0;
    unsigned long long unk0b8;
    unsigned long long unk0c0;
    unsigned long long unk0c8;
    unsigned long long unk0d0;
    unsigned long long unk0d8;
    unsigned long long unk0e0;
    unsigned long long unk0e8;
    unsigned long long unk0f0;
    unsigned long long unk0f8;
    unsigned long long unk100;
    unsigned long long unk108;
    unsigned long long unk110;
    unsigned long long unk118;
    unsigned long long unk120;
    unsigned long long unk128;
    unsigned long long unk130;
    unsigned long long unk138;
    unsigned long long unk140;
    unsigned long long unk148;
    unsigned long long unk150;
    unsigned long long unk158;
    unsigned long long unk160;
    unsigned long long unk168;
    unsigned long long unk170;
    unsigned long long unk178;
    unsigned long long unk180;
    unsigned long long unk188;
    unsigned long long unk190;
    unsigned long long unk198;
    unsigned long long unk1a0;
    unsigned long long unk1a8;
    unsigned long long unk1b0;
    unsigned long long unk1b8;
    unsigned long long unk1c0;
    unsigned long long unk1c8;
    unsigned long long unk1d0;
    unsigned long long unk1d8;
    unsigned long long unk1e0;
    unsigned long long unk1e8;
    unsigned long long unk1f0;
    unsigned long long unk1f8;
    unsigned long long unk200;
    unsigned long long unk208;
    unsigned long long unk210;
    unsigned long long unk218;
    unsigned long long unk220;
    unsigned long long unk228;
    unsigned long long unk230;
    unsigned long long unk238;
    unsigned long long unk240;
    unsigned long long unk248;
    unsigned long long unk250;
    unsigned long long unk258;
    unsigned long long unk260;
    unsigned long long unk268;
    unsigned long long unk270;
    unsigned long long unk278;
    unsigned long long unk280;
    unsigned long long unk288;
    unsigned long long unk290;
    unsigned long long unk298;
    unsigned long long unk2a0;
    unsigned long long unk2a8;
    unsigned long long unk2b0;
    unsigned long long unk2b8;
    unsigned long long unk2c0;
    unsigned long long unk2c8;
    unsigned long long unk2d0;
    unsigned long long unk2d8;
    unsigned long long unk2e0;
    unsigned long long unk2e8;
    unsigned long long unk2f0;
    unsigned long long unk2f8;
    unsigned long long unk300;
    unsigned long long unk308;
    unsigned long long unk310;
    unsigned long long unk318;
    unsigned long long unk320;
    unsigned long long unk328;
    unsigned long long unk330;
    unsigned long long unk338;
    unsigned long long unk340;
    unsigned long long unk348;
    BSTSmartPointer<IAnimationStanceData, BSTSmartPointerIntrusiveRefCount> spStanceData;
};

class AIProcess {
public:
    MiddleLowProcessData* pMiddleLow;
    MiddleHighProcessData* pMiddleHigh;

    bool GetStanceData(BSTSmartPointer<IAnimationStanceData, BSTSmartPointerIntrusiveRefCount>& arOutData) const;
};


namespace ActorUtils {
    const BSFixedString& GetWeaponBoneName(const TESRace& arRace, BGSEquipIndex aEquipIndex);
}

class BSUtilities {
public:
    static NiAVObject* GetObjectByName(NiAVObject* apRoot, const BSFixedString& arName, bool abTestFirst, bool abRecursive);
};

class BipedAnim {
public:
    unsigned long long unk000;
    NiAVObject* pRoot;
};

class Actor {
public:
    virtual void vfunc000(); virtual void GetFormComponentType(); virtual void InitializeDataComponent(); virtual void ClearDataComponent();
    virtual void InitComponent(); virtual void vfunc028(); virtual void vfunc030(); virtual void InitializeData();
    virtual void ClearData(); virtual void Load(); virtual void LoadPartial(); virtual void LoadEdit();
    virtual void CreateDuplicateForm(); virtual void AddChange(); virtual void RemoveChange(); virtual void FindInFileFast();
    virtual void CheckSaveGame(); virtual void SaveGame(); virtual void LoadGame(); virtual void InitLoadGame();
    virtual void FinishLoadGame(); virtual void Revert(); virtual void InitItemImpl(); virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile(); virtual void GetSavedFormType(); virtual void GetFormDetailedString(); virtual void GetKnown();
    virtual void GetRandomAnim(); virtual void GetPlayable(); virtual void IsHeadingMarker(); virtual void IsHeadtrackMarker();
    virtual void GetDangerous(); virtual void QHasCurrents(); virtual void GetObstacle(); virtual void QIsLODLandObject();
    virtual void GetOnLocalMap(); virtual void GetMustUpdate(); virtual void SetOnLocalMap(); virtual void GetIgnoredBySandbox();
    virtual void SetDelete(); virtual void SetAltered(); virtual void SaveObjectBound(); virtual void LoadObjectBound();
    virtual void SavePreviewTransform(); virtual void LoadPreviewTransform(); virtual void IsBoundObject(); virtual void IsObject();
    virtual void IsMagicItem(); virtual void IsWater(); virtual void vfunc190(); virtual void vfunc198();
    virtual void GetRefCount(); virtual void GetTextForParsedSubTag(); virtual void Copy(); virtual void BelongsInGroup();
    virtual void CreateGroupData(); virtual void GetFormEditorIDLength(); virtual void GetFormEditorID(); virtual void SetFormEditorID();
    virtual void IsParentForm(); virtual void IsParentFormTree(); virtual void IsFormTypeChild(); virtual void LoopingActivate();
    virtual void Activate(); virtual void SetFormID(); virtual void GetObjectTypeName(); virtual void QAvailableInGame();
    virtual void GetObjectTemplate(); virtual void GetPreviewTransform(); virtual void GetSoundTagComponent(); virtual void GetFilledSlots();
    virtual void GetFilledSlotsImpl(); virtual void GetDesirability(); virtual void Predestroy(); virtual void PreModelLoaderQueueing();
    virtual void vfunc260(); virtual void vfunc268(); virtual void IsTalking(); virtual void ForceEditorLocation();
    virtual void Update3DPosition(); virtual void UpdateSoundCallBack(); virtual void SetDialoguewithPlayer(); virtual void AddDynamicIdleCRC();
    virtual void GetPreviousDynamicIdleCRCS(); virtual void GetFullLODRef(); virtual void SetFullLODRef(); virtual void GetSequencer();
    virtual void QCanUpdateSync(); virtual void GetAllowPromoteToPersistent(); virtual void DoesFloat(); virtual void CheckForCurrentAliasPackage();
    virtual void GetCurrentScene(); virtual void SetCurrentScene(); virtual void UpdateInDialogue(); virtual void GetExclusiveBranch();
    virtual void SetExclusiveBranch(); virtual void StopCurrentDialogue(); virtual void FadeCurrentDialogue(); virtual void PauseCurrentDialogue();
    virtual void ResumeCurrentDialogue(); virtual void SetActorCause(); virtual void GetActorCause(); virtual void GetActorWidthOrRefDiameter();
    virtual void GetActorHeightOrRefBound(); virtual void GetStartingAngle(); virtual void GetStartingLocation(); virtual void SetStartingPosition();
    virtual void UpdateRefLight(); virtual void RemoveItem(); virtual void AddWornOutfitImpl(); virtual void AddWornItem();
    virtual void vfunc380(); virtual void vfunc388(); virtual void SetEquipStateLocked(); virtual void SendContainerChangedEvent();
    virtual void UnequipArmorFromSlot(); virtual void RemoveAllObjectsWorn(); virtual void PostRemoveWornObject(); virtual void Set3DUpdateFlag();
    virtual void ClearAll3DUpdateFlags(); virtual void AdjustItemWeight(); virtual void AddObjecttoContainer(); virtual void GetLookingAtLocation();
    virtual void GetMagicCaster(); virtual void GetMagicTarget(); virtual void IsChild(); virtual void GetTemplateActorBase();
    virtual void SetTemplateActorBase(); virtual void GetFaceNodeSkinned(); virtual void GetFaceNode(); virtual void ClampToGround();
    virtual void DetachHavok(); virtual void InitHavok(); virtual void Load3D(); virtual void Release3DRelatedData();
    virtual void Set3D(); virtual void ShouldBackgroundClone(); virtual void IsReadyForAttach();
    virtual NiAVObject* Get3D() const;
    virtual NiAVObject* Get3D(bool abFirstPerson) const;
    virtual void GetFullyLoaded3D(); virtual void Is3rdPersonVisible(); virtual void PopulateGraphProjectsToLoad(); virtual void GetTESModel();
    virtual TESRace* GetRace() const;
    virtual void GetPhysicsTransform(); virtual void GetBoundMin(); virtual void GetBoundMax(); virtual void GetBehaviorRootNameOverrides();
    virtual void GetBehaviorRootNameReplacement(); virtual void GetBehaviorRootData(); virtual void OnHeadInitialized(); virtual void InitNonNPCAnimation();
    virtual void CheckAndFixSkinAndBoneOrder(); virtual void ModifyAnimationUpdateData(); virtual void ShouldSaveAnimationOnUnloading(); virtual void ShouldSaveAnimationOnSaving();
    virtual void ShouldPerformRevert(); virtual void UpdateAnimation(); virtual void CollectPickNodes(); virtual void vfunc508();
    virtual const BSTSmartPointer<BipedAnim>& GetCurrentBiped() const;

    unsigned long long unk008;
    unsigned long long unk010;
    unsigned long long unk018;
    unsigned long long unk020;
    unsigned long long unk028;
    unsigned long long unk030;
    unsigned long long unk038;
    unsigned long long unk040;
    unsigned long long unk048;
    unsigned long long unk050;
    unsigned long long unk058;
    unsigned long long unk060;
    unsigned long long unk068;
    unsigned long long unk070;
    unsigned long long unk078;
    unsigned long long unk080;
    unsigned long long unk088;
    unsigned long long unk090;
    unsigned long long unk098;
    unsigned long long unk0a0;
    unsigned long long unk0a8;
    unsigned long long unk0b0;
    unsigned long long unk0b8;
    unsigned long long unk0c0;
    unsigned long long unk0c8;
    unsigned long long unk0d0;
    unsigned long long unk0d8;
    unsigned long long unk0e0;
    unsigned long long unk0e8;
    unsigned long long unk0f0;
    unsigned long long unk0f8;
    unsigned long long unk100;
    unsigned long long unk108;
    unsigned long long unk110;
    unsigned long long unk118;
    unsigned long long unk120;
    unsigned long long unk128;
    unsigned long long unk130;
    unsigned long long unk138;
    unsigned long long unk140;
    unsigned long long unk148;
    unsigned long long unk150;
    unsigned long long unk158;
    unsigned long long unk160;
    unsigned long long unk168;
    unsigned long long unk170;
    unsigned long long unk178;
    unsigned long long unk180;
    unsigned long long unk188;
    unsigned long long unk190;
    unsigned long long unk198;
    unsigned long long unk1a0;
    unsigned long long unk1a8;
    unsigned long long unk1b0;
    unsigned long long unk1b8;
    unsigned long long unk1c0;
    unsigned long long unk1c8;
    unsigned long long unk1d0;
    unsigned long long unk1d8;
    unsigned long long unk1e0;
    unsigned long long unk1e8;
    unsigned long long unk1f0;
    unsigned long long unk1f8;
    unsigned long long unk200;
    unsigned long long unk208;
    unsigned long long unk210;
    unsigned long long unk218;
    unsigned long long unk220;
    unsigned long long unk228;
    unsigned long long unk230;
    unsigned long long unk238;
    unsigned long long unk240;
    unsigned long long unk248;
    unsigned long long unk250;
    unsigned long long unk258;
    unsigned long long unk260;
    unsigned long long unk268;
    unsigned long long unk270;
    unsigned long long unk278;
    unsigned long long unk280;
    unsigned long long unk288;
    unsigned long long unk290;
    unsigned long long unk298;
    unsigned long long unk2a0;
    unsigned long long unk2a8;
    unsigned long long unk2b0;
    unsigned long long unk2b8;
    unsigned long long unk2c0;
    unsigned long long unk2c8;
    unsigned long long unk2d0;
    unsigned long long unk2d8;
    unsigned long long unk2e0;
    unsigned long long unk2e8;
    unsigned long long unk2f0;
    unsigned long long unk2f8;
    AIProcess* pCurrentProcess;
};

enum WEAPON_ATTACK_TYPE {
    WEAPON_ATTACK_TYPE_NONE = 0
};

class TESObjectWEAP {
public:
    struct InstanceData;
    unsigned long long unk000;
    unsigned long long unk008;
    unsigned long long unk010;
    unsigned long long unk018;
    unsigned long long unk020;
    unsigned long long unk028;
    unsigned long long unk030;
    unsigned long long unk038;
    unsigned long long unk040;
    unsigned long long unk048;
    unsigned long long unk050;
    unsigned long long unk058;
    unsigned long long unk060;
    unsigned long long unk068;
    unsigned long long unk070;
    unsigned long long unk078;
    unsigned long long unk080;
    unsigned long long unk088;
    unsigned long long unk090;
    unsigned long long unk098;
    unsigned long long unk0a0;
    unsigned long long unk0a8;
    unsigned long long unk0b0;
    unsigned long long unk0b8;
    unsigned long long unk0c0;
    unsigned long long unk0c8;
    unsigned long long unk0d0;
    unsigned long long unk0d8;
    unsigned long long unk0e0;
    unsigned long long unk0e8;
    unsigned long long unk0f0;
    unsigned long long unk0f8;
    unsigned long long unk100;
    unsigned long long unk108;
    unsigned long long unk110;
    unsigned long long unk118;
    unsigned long long unk120;
    unsigned long long unk128;
    unsigned long long unk130;
    unsigned long long unk138;
    unsigned long long unk140;
    unsigned long long unk148;
    unsigned long long unk150;
    unsigned long long unk158;
    unsigned long long unk160;
    unsigned long long unk168;
    unsigned long long unk170;
    unsigned long long unk178;
    unsigned long long unk180;
    unsigned long long unk188;
    unsigned long long unk190;
    unsigned long long unk198;
    unsigned long long unk1a0;
    unsigned long long unk1a8;
    unsigned long long unk1b0;
    unsigned long long unk1b8;
    unsigned long long unk1c0;
    unsigned long long unk1c8;
    unsigned long long unk1d0;
    unsigned long long unk1d8;
    unsigned long long unk1e0;
    unsigned long long unk1e8;
    unsigned long long unk1f0;
    unsigned long long unk1f8;
    unsigned long long unk200;
    unsigned long long unk208;
    unsigned long long unk210;
    unsigned long long unk218;
    unsigned long long unk220;
    unsigned long long unk228;
    unsigned long long unk230;
    unsigned long long unk238;
    unsigned long long unk240;
    unsigned long long unk248;
    unsigned long long unk250;
    unsigned long long unk258;
    unsigned long long unk260;
    unsigned long long unk268;
    unsigned long long unk270;
    unsigned long long unk278;
    unsigned long long unk280;
    unsigned long long unk288;
    unsigned long long unk290;
    unsigned long long unk298;
    unsigned long long unk2a0;
    unsigned long long unk2a8;
    unsigned long long unk2b0;
    unsigned long long unk2b8;
    unsigned long long unk2c0;
    unsigned int unk2c8;
    unsigned short WeaponData_usRank;
    unsigned char WeaponData_cAccuracyBonus;
    signed char eWeaponType;

    bool IsRangedWeapon() const {
        int iType = eWeaponType;
        return iType < -1 || iType > 6;
    }

    NiAVObject* GetFireNode(NiAVObject* apRoot, NiAVObject* apWeaponNode, bool abFirstPerson) const;
    WEAPON_ATTACK_TYPE GetWeaponAttackType(const InstanceData* apInstanceData) const;
};

template <class T>
class BGSObjectInstanceT {
public:
    T* pObject;
    const typename T::InstanceData* pInstanceData;
};

unsigned int GetStanceFireLocationKey(unsigned int auiStance, unsigned int auiAttackType, unsigned int auiEquipIndex);

class TESAmmo;

class EquippedWeaponData {
public:
    unsigned long long unk000;
    unsigned long long unk008;
    TESAmmo* pAmmo;
    unsigned int uiAmmoCount;
    unsigned int unk01c;
    AimModel* pAimModel;
    MuzzleFlash* pMuzzleFlash;
    NiAVObject* pFireNode;
    unsigned int eAttackState;
    unsigned int unk03c;
    BSTArray<BSTTuple<unsigned int, AnimationStanceFireLocationData<NiPoint3> >, BSTArrayHeapAllocator> FireLocationArray;

    void GenerateFireLocationData(const Actor& arActor, const BGSObjectInstanceT<TESObjectWEAP>& arWeapon, BGSEquipIndex aEquipIndex);
};

// Transforms a world-space offset into the weapon bone local frame via rotation transpose.
static inline NiPoint3 MultiplyTranspose(const NiMatrix3& arMat, const NiPoint3& arPt) {
    NiPoint3 kResult;
    // Q14: component assignment order matches original SSE scheduling
    kResult.y = arPt.x * arMat.m_pEntry[1].v.x + arPt.y * arMat.m_pEntry[1].v.y + arPt.z * arMat.m_pEntry[1].v.z;
    kResult.z = arPt.x * arMat.m_pEntry[2].v.x + arPt.y * arMat.m_pEntry[2].v.y + arPt.z * arMat.m_pEntry[2].v.z;
    kResult.x = arPt.x * arMat.m_pEntry[0].v.x + arPt.y * arMat.m_pEntry[0].v.y + arPt.z * arMat.m_pEntry[0].v.z;
    return kResult;
}

void EquippedWeaponData::GenerateFireLocationData(
    const Actor& arActor,
    const BGSObjectInstanceT<TESObjectWEAP>& arWeapon,
    BGSEquipIndex aEquipIndex)
{
    BSTSmartPointer<IAnimationStanceData> spstanceData;
    AIProcess* pProcess = arActor.pCurrentProcess;
    if (pProcess->GetStanceData(spstanceData) &&
        arWeapon.pObject->IsRangedWeapon())
    {
        NiPoint3 fireLocationOffset = NiPoint3::ZERO;
        BGSEquipIndex equipIdx = aEquipIndex; // Q14: local copy keeps equip index in register across GetCurrentBiped/GetRace
        const BSTSmartPointer<BipedAnim>& spBiped = arActor.GetCurrentBiped();
        const BSFixedString& weaponBoneName = ActorUtils::GetWeaponBoneName(*arActor.GetRace(), equipIdx);
        NiAVObject* pWeaponNode = spBiped ? BSUtilities::GetObjectByName(spBiped->pRoot, weaponBoneName, true, true) : 0;
        NiAVObject* pFire = pFireNode;
        if (!pFire) {
            if (pWeaponNode) {
                TESObjectWEAP* pWeap = arWeapon.pObject;
                pFire = pWeap->GetFireNode(arActor.Get3D(), pWeaponNode, true);
            } else {
                pFire = 0;
            }
        }
        pFireNode = pFire;
        if (pWeaponNode && pFireNode) {
            NiPoint3 kDelta = pFireNode->m_World.m_Translate - pWeaponNode->m_World.m_Translate;
            fireLocationOffset = MultiplyTranspose(pWeaponNode->m_World.m_Rotate, kDelta);
        }
        WEAPON_ATTACK_TYPE eAttackType = arWeapon.pObject->GetWeaponAttackType(arWeapon.pInstanceData);
        unsigned int uiKey = GetStanceFireLocationKey(0, eAttackType, aEquipIndex.uiIndex);
        spstanceData->GenerateFireLocationDataArray(uiKey, arActor.Get3D(false), fireLocationOffset, FireLocationArray);
    } else {
        FireLocationArray.Clear();
    }
}

// @f4-second-body 0x140e72820
bool AIProcess::GetStanceData(BSTSmartPointer<IAnimationStanceData, BSTSmartPointerIntrusiveRefCount>& arOutData) const {
    arOutData = pMiddleHigh ? pMiddleHigh->spStanceData : BSTSmartPointer<IAnimationStanceData, BSTSmartPointerIntrusiveRefCount>();
    return arOutData != 0;
}

static_assert(offsetof(Actor, pCurrentProcess) == 0x300, "Actor::pCurrentProcess");
static_assert(offsetof(TESObjectWEAP, eWeaponType) == 0x2cf, "TESObjectWEAP::eWeaponType");
static_assert(offsetof(NiAVObject, m_World) == 0x70, "NiAVObject::m_World");
static_assert(offsetof(EquippedWeaponData, pFireNode) == 0x30, "EquippedWeaponData::pFireNode");
static_assert(offsetof(EquippedWeaponData, FireLocationArray) == 0x40, "EquippedWeaponData::FireLocationArray");
static_assert(offsetof(MiddleHighProcessData, spStanceData) == 0x350, "MiddleHighProcessData::spStanceData");
static_assert(sizeof(BSTTuple<unsigned int, AnimationStanceFireLocationData<NiPoint3> >) == 0x30, "FireLocationArray entry size");
}   // namespace ns_EquippedWeaponData_GenerateFireLocationData
#pragma pop_macro("BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x140e6f170  game/ai/AIProcess_MiddleHigh.cpp:793
namespace ns_EquippedWeaponData_PreloadWeapon {
enum IO_TASK_PRIORITY { IO_TASK_PRIORITY_HIGH = 0, IO_TASK_PRIORITY_DEFAULT = 3 };

extern char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(char *, unsigned *);
extern void *MemoryManager_Allocate(void *, size_t, unsigned, bool);

class QueuedFile {
public:
  QueuedFile(IO_TASK_PRIORITY, QueuedFile *, bool);
  virtual ~QueuedFile();
  static void *operator new(size_t size) throw() {
    if (MemoryManager_Instance_uiinitFence != 2)
      MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, size, 0, false);
  }
  void QueueMe();

  char queueState[0x28];
  volatile long refCount;
  char queueTail[0x2c];
};

struct BSTSmartPointerGamebryoRefCount;
template <class T, class Policy> class BSTSmartPointer {
public:
  BSTSmartPointer() : ptr(0) {}
  ~BSTSmartPointer() {
    T *p = ptr;
    if (p) {
      unsigned remaining = _InterlockedDecrement(&p->refCount);
      if (!remaining)
        delete p;
    }
  }
  BSTSmartPointer &operator=(T *file) {
    T *old = ptr;
    if (old != file) {
      if (file)
        _InterlockedIncrement(&file->refCount);
      ptr = file;
      if (old && !_InterlockedDecrement(&old->refCount))
        delete old;
    }
    return *this;
  }
  T *ptr;
};

template <class T> class BSAutoQueuedResourceCollection {
public:
  BSAutoQueuedResourceCollection(IO_TASK_PRIORITY aePriority, QueuedFile *apParent)
      : spCollection(), pParent(apParent), ePriority(aePriority) {}
  virtual ~BSAutoQueuedResourceCollection() {
    if (spCollection.ptr)
      spCollection.ptr->QueueMe();
  }
  BSTSmartPointer<T, BSTSmartPointerGamebryoRefCount> spCollection;
  QueuedFile *pParent;
  IO_TASK_PRIORITY ePriority;
};

namespace AnimationSystemUtils {
class TESModelAndAnimationHandles : public QueuedFile {};
} // namespace AnimationSystemUtils


class BGSPreloadable {
public:
  virtual ~BGSPreloadable();
  virtual unsigned GetFormComponentType() const;
  virtual void InitializeDataComponent();
  virtual void ClearDataComponent();
  virtual void InitComponent();
  virtual void Vf05();
  virtual void Vf06();
  virtual void QueueModelsImpl(BSAutoQueuedResourceCollection<AnimationSystemUtils::TESModelAndAnimationHandles> &arQueue,
                               IO_TASK_PRIORITY aePriority, QueuedFile *apParent,
                               const TBO_InstanceData *apInstanceData) const;
};

class TESObjectWEAP {
public:
  char formData[0x100];
  BGSPreloadable preloadable;
};

extern Actor *TESObjectREFR_pPlayerRefr;

template <class T> class BGSObjectInstanceT {
public:
  T *pObject;
  const TBO_InstanceData *spInstanceData;
};

class EquippedWeaponData {
public:
  char base[0x58];
  BSTSmartPointer<QueuedFile, BSTSmartPointerGamebryoRefCount> spWeaponPreload;
  void PreloadWeapon(Actor *apActor, const BGSObjectInstanceT<TESObjectWEAP> &arWeapon);
};

// src: PC_PDB_2019 0x140e6f170
void EquippedWeaponData::PreloadWeapon(Actor *apActor, const BGSObjectInstanceT<TESObjectWEAP> &arWeapon) {
  if (arWeapon.pObject) {
    IO_TASK_PRIORITY ePriority = apActor == TESObjectREFR_pPlayerRefr ? IO_TASK_PRIORITY_HIGH : IO_TASK_PRIORITY_DEFAULT;
    spWeaponPreload = new QueuedFile(ePriority, 0, true);
    BSAutoQueuedResourceCollection<AnimationSystemUtils::TESModelAndAnimationHandles> queued(ePriority, spWeaponPreload.ptr);
    arWeapon.pObject->preloadable.QueueModelsImpl(queued, ePriority, spWeaponPreload.ptr, arWeapon.spInstanceData);
  }
}
}   // namespace ns_EquippedWeaponData_PreloadWeapon

// @f4 0x140e6fbc0  game/ai/AIProcess_MiddleHigh.cpp:1265
namespace ns_AIProcess_ClearFurniture {
// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>, BSPointerHandle)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    unsigned int uiBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    // Makes the handle invalid.
    void reset() { kHandle.uiBits = 0; }

    Handle kHandle;
};



class Actor;

// src: PC_PDB_2019 (TESObjectREFR: its BSHandleRefObject at 0x20)
class TESObjectREFR
{
public:
    bool SetMarkerReserved(unsigned int auiMarker, Actor* apActor, bool abReserved, bool abForce);
    void DecRefCount() { kHandleRefObject.DecRefCount(); }

    char cFormData[0x20];
    BSHandleRefObject kHandleRefObject;   // 0x20
};

enum SIT_SLEEP_STATE
{
    SIT_SLEEP_STATE_NORMAL = 0,
    SIT_SLEEP_STATE_COUNT = 9,
};

// src: PC_PDB_2019 (ActorState: SetSitSleepState in vtable slot 35)
class ActorState
{
public:
    virtual ~ActorState();
    virtual void unresolved_vfunc_1();   // slot 1 (+0x8)
    virtual void unresolved_vfunc_2();   // slot 2 (+0x10)
    virtual void unresolved_vfunc_3();   // slot 3 (+0x18)
    virtual void unresolved_vfunc_4();   // slot 4 (+0x20)
    virtual void unresolved_vfunc_5();   // slot 5 (+0x28)
    virtual void unresolved_vfunc_6();   // slot 6 (+0x30)
    virtual void unresolved_vfunc_7();   // slot 7 (+0x38)
    virtual void unresolved_vfunc_8();   // slot 8 (+0x40)
    virtual void unresolved_vfunc_9();   // slot 9 (+0x48)
    virtual void unresolved_vfunc_10();   // slot 10 (+0x50)
    virtual void unresolved_vfunc_11();   // slot 11 (+0x58)
    virtual void unresolved_vfunc_12();   // slot 12 (+0x60)
    virtual void unresolved_vfunc_13();   // slot 13 (+0x68)
    virtual void unresolved_vfunc_14();   // slot 14 (+0x70)
    virtual void unresolved_vfunc_15();   // slot 15 (+0x78)
    virtual void unresolved_vfunc_16();   // slot 16 (+0x80)
    virtual void unresolved_vfunc_17();   // slot 17 (+0x88)
    virtual void unresolved_vfunc_18();   // slot 18 (+0x90)
    virtual void unresolved_vfunc_19();   // slot 19 (+0x98)
    virtual void unresolved_vfunc_20();   // slot 20 (+0xa0)
    virtual void unresolved_vfunc_21();   // slot 21 (+0xa8)
    virtual void unresolved_vfunc_22();   // slot 22 (+0xb0)
    virtual void unresolved_vfunc_23();   // slot 23 (+0xb8)
    virtual void unresolved_vfunc_24();   // slot 24 (+0xc0)
    virtual void unresolved_vfunc_25();   // slot 25 (+0xc8)
    virtual void unresolved_vfunc_26();   // slot 26 (+0xd0)
    virtual void unresolved_vfunc_27();   // slot 27 (+0xd8)
    virtual void unresolved_vfunc_28();   // slot 28 (+0xe0)
    virtual void unresolved_vfunc_29();   // slot 29 (+0xe8)
    virtual void unresolved_vfunc_30();   // slot 30 (+0xf0)
    virtual void unresolved_vfunc_31();   // slot 31 (+0xf8)
    virtual void unresolved_vfunc_32();   // slot 32 (+0x100)
    virtual void unresolved_vfunc_33();   // slot 33 (+0x108)
    virtual void unresolved_vfunc_34();   // slot 34 (+0x110)
    virtual void SetSitSleepState(SIT_SLEEP_STATE aNewState);   // slot 35 (+0x118)

    // Whether the actor sits or sleeps in furniture (flags 18-19 of the second flags).
    bool IsInFurniture() const { return (uiFlags2 & 0xc0000) != 0; }

    unsigned int uiFlags1;   // 0x08
    unsigned int uiFlags2;   // 0x0c
};

// src: PC_PDB_2019 (Actor: ActorState at 0x128, the interaction flags at 0x134)
class Actor
{
public:
    void StopInteractingQuick(bool abAllowMovement, bool abExitImmediately, bool abResetSitSleepState);

    char cData000[0x128];
    ActorState kActorState;   // 0x128
};

template <class T, int N>
class BSTSmallArray;

namespace BGSAnimationSystemUtils
{
    void ReleaseSubGraph(const Actor& arActor, BSTSmallArray<SubgraphHandle, 2>& arHandles, bool abImmediate);
}

// The subgraph handle lists of a process (the furniture's at 0xc0).
struct ProcessSubGraphs
{
    char cData00[0xc0];
    char cFurnitureHandles[0x60];   // 0xc0
};

// src: PC_PDB_2019 (MiddleHighProcessData)
class TESIdleForm;
struct MiddleHighProcessData
{
    char cData000[0xdc];
    NiPoint3 kFurnitureOffset;                          // 0xdc
    char cData0E8[0x1d0];
    ProcessSubGraphs* pSubGraphs;                       // 0x2b8
    char cData2C0[0xe4];
    BSPointerHandle<TESObjectREFR> hOccupiedFurniture;  // 0x3a4
    char cData3A8[0x18];
    TESIdleForm* pFurnitureData;                               // 0x3c0
    char cData3C8[0x50];
    int iFurnitureEntry;                                // 0x418
    float fFurnitureAngle;                              // 0x41c
    char cData420[0x50];
    void* pFurnitureMarkerData;                         // 0x470
    unsigned int uiOccupiedMarker;                      // 0x478
};

extern const NiPoint3 NiPoint3_ZERO;   // NiPoint3::ZERO


// src: PC_PDB_2019 (BSPointerHandleManagerInterface)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    __declspec(noalias) static bool GetSmartPointer(BSPointerHandle<T>& arHandle, NiPointer<T>& arspObject) throw();
};

// src: PC_PDB_2019 (AIProcess: middleHigh at 0x08)
class AIProcess
{
public:
    void ClearFurniture(Actor& arActor, SIT_SLEEP_STATE aNewState);
    void ClearOccupiedFurniture(Actor& arActor, SIT_SLEEP_STATE aNewState);

    char cData00[0x08];
    MiddleHighProcessData* middleHigh;   // 0x08
};

// Leaves the occupied furniture: frees its marker, stops the interaction and clears the furniture data.
// src: PC_PDB_2019 0x140e6fbc0
void AIProcess::ClearFurniture(Actor& arActor, SIT_SLEEP_STATE aNewState)
{
    if (!middleHigh)
        return;
    NiPointer<TESObjectREFR> spcurrentFurniture;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(middleHigh->hOccupiedFurniture, spcurrentFurniture);
    if (spcurrentFurniture)
        spcurrentFurniture->SetMarkerReserved(middleHigh->uiOccupiedMarker, &arActor, false, false);
    if (!arActor.kActorState.IsInFurniture())
        ClearOccupiedFurniture(arActor, aNewState);
    else if (aNewState == SIT_SLEEP_STATE_NORMAL)
        arActor.StopInteractingQuick(true, false, true);
    middleHigh->pFurnitureData = 0;
    NiPoint3& rOffset = middleHigh->kFurnitureOffset;
    rOffset.x = NiPoint3_ZERO.x;
    rOffset.y = NiPoint3_ZERO.y;
    rOffset.z = NiPoint3_ZERO.z;
    middleHigh->iFurnitureEntry = 0;
    middleHigh->fFurnitureAngle = -1.0f;
    middleHigh->pFurnitureMarkerData = 0;
    middleHigh->uiOccupiedMarker = 0xffffffff;
    middleHigh->hOccupiedFurniture.reset();
    if (aNewState != SIT_SLEEP_STATE_COUNT)
        arActor.kActorState.SetSitSleepState(aNewState);
    BGSAnimationSystemUtils::ReleaseSubGraph(arActor, *reinterpret_cast<BSTSmallArray<SubgraphHandle, 2>*>(middleHigh->pSubGraphs->cFurnitureHandles), true);
}
}   // namespace ns_AIProcess_ClearFurniture

// @f4 0x140e6fd50  game/ai/AIProcess_MiddleHigh.cpp:1306
namespace ns_AIProcess_ClearOccupiedFurniture {
// src: PC_PDB_2019 0x140e6fd50

class Actor;
class TESObjectREFR;

enum SIT_SLEEP_STATE {
    SIT_SLEEP_STATE_NONE = 0,
    SIT_SLEEP_STATE_SIT = 1,
    SIT_SLEEP_STATE_SLEEP = 9
};

template <int Bits, int Base>
class BSUntypedPointerHandle {};

template <class T, class H>
class BSPointerHandle {
public:
    uint32_t handle;
};

class NiRefObject {
public:
    virtual void unkVirtual0();
    virtual void releaseAtZero();

    void DecRef() {
        const long previous = _InterlockedExchangeAdd(&refCount, -1L);
        if (((previous - 1) & 0x3ff) == 0)
            releaseAtZero();
    }

    volatile long refCount;   // +0x08
};

class TESObjectREFR {
public:
    unsigned __int64 unk00, DoGetRotationSpeed, DoGetLookingHeight, unk18;
    NiRefObject handleRef;    // +0x20

    __declspec(noalias) bool SetMarkerUsed(unsigned int marker, Actor& actor, bool flag1, bool flag2);
};

template <class T>
class NiPointer {
public:
    NiPointer() : ptr(0) {}
    ~NiPointer() { if (ptr) ptr->handleRef.DecRef(); }
    operator T*() const { return ptr; }

    T* ptr;
};

template <class T, class M>
class BSPointerHandleManagerInterface {
public:
    __declspec(noalias) static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& handle, NiPointer<T>& out);
};

template <class T, unsigned int N>
class BSTSmallArray {};

namespace BGSAnimationSystemUtils {
    __declspec(noalias) void ReleaseSubGraph(const Actor& actor, BSTSmallArray<SubgraphHandle, 2>& subgraphs, bool release);
}

struct AnimSubGraphHolder {
    char pad0[0xa0];
    BSTSmallArray<SubgraphHandle, 2> subgraphs;   // +0xa0
};

struct MiddleHighProcessData {
    char pad0[0x2b8];
    AnimSubGraphHolder* pAnim;                    // +0x2b8
    char pad1[0x3a8 - 0x2c0];
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > occupiedFurniture; // +0x3a8
    char pad2[0x47c - 0x3ac];
    unsigned int markerValue;                     // +0x47c
    char pad3[0x4b7 - 0x480];
    bool bFurnitureOccupied;                      // +0x4b7
};

struct ActorState {
    virtual void unk00();
    virtual void DoGetNumericID();
    virtual void DoGetPathingLocation();
    virtual void DoGetLocation();
    virtual void DoGetEulerAngles();
    virtual void DoGetMovementSpeed();
    virtual void DoGetAnimationSpeed();
    virtual void DoGetCurrentSpeed();
    virtual void DoGetRotationSpeed();
    virtual void DoGetMovementRotation();
    virtual void DoGetCurrentMaxSpeeds();
    virtual void DoGetMovementRadius();
    virtual void DoGetMovementWidth();
    virtual void DoGetMovementLength();
    virtual void DoGetMovementHeight();
    virtual void DoGetMovementPitch();
    virtual void DoGetLookingHeight();
    virtual void DoGetPathingRadius();
    virtual void DoMakeDefaultMovementParameters();
    virtual void DoGetDefaultMovementParameters();
    virtual void DoGetFlightAngleGain();
    virtual void DoGetCharacterState();
    virtual void DoGetUseVelocityObstacles();
    virtual void DoGetCollisionFilter();
    virtual void DoCanRotate();
    virtual void DoUpdatePathingRequest();
    virtual void DoGetFaceTargetSource();
    virtual void DoGetFaceTargetAllowRoll();
    virtual void DoShouldDecelerateToStop();
    virtual void DoGetMaxAngles();
    virtual void DoGetLookingLocation();
    virtual void DoGetSprinting();
    virtual void DoIsHovering();
    virtual void SetWeaponMagicDrawn();
    virtual void SetWeaponState();
    virtual void SetSleepState(SIT_SLEEP_STATE state);
};

class Actor {
public:
    char pad0[0x128];
    ActorState actorState;                        // +0x128
    char pad1[0xbc0 - 0x148];
};

class PlayerCharacter {
public:
    char pad0[0xbc0];
    int playerField;                              // +0xbc0
};

extern PlayerCharacter* pPlayer_2;

class AIProcess {
public:
    void ClearOccupiedFurniture(Actor& arActor, SIT_SLEEP_STATE aNewState);
    // src: PC_PDB_2019 0x140e6fd50

    char pad0[8];
    MiddleHighProcessData* pMiddleHigh;           // +0x08
};

void AIProcess::ClearOccupiedFurniture(Actor& arActor, SIT_SLEEP_STATE aNewState)
{
    if (!pMiddleHigh)
        return;

    NiPointer<TESObjectREFR> spoccupiedFurniture;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(pMiddleHigh->occupiedFurniture, spoccupiedFurniture);
    if (TESObjectREFR* pFurniture = spoccupiedFurniture)
        pFurniture->SetMarkerUsed(pMiddleHigh->markerValue, arActor, false, true);

    if (reinterpret_cast<PlayerCharacter*>(&arActor) == pPlayer_2)
        pPlayer_2->playerField = 0;

    pMiddleHigh->bFurnitureOccupied = false;
    pMiddleHigh->occupiedFurniture.handle = 0;
    pMiddleHigh->markerValue = static_cast<unsigned int>(-1);

    if (aNewState != SIT_SLEEP_STATE_SLEEP)
        arActor.actorState.SetSleepState(aNewState);

    BGSAnimationSystemUtils::ReleaseSubGraph(arActor, pMiddleHigh->pAnim->subgraphs, true);
}
}   // namespace ns_AIProcess_ClearOccupiedFurniture

// @f4 0x140e701e0  game/ai/AIProcess_MiddleHigh.cpp:2379
namespace ns_AIProcess_SetTarget_MiddleHigh {


template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arOther) : uiHandle(arOther.uiHandle) {}
    BSUntypedPointerHandle& operator=(const BSUntypedPointerHandle& arOther)
    {
        uiHandle = arOther.uiHandle;
        return *this;
    }
    bool operator==(const BSUntypedPointerHandle& arOther) const { return uiHandle == arOther.uiHandle; }
    bool operator!=(const BSUntypedPointerHandle& arOther) const { return uiHandle != arOther.uiHandle; }

    uint32_t uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle(const BSPointerHandle& arOther) : Handle(arOther) {}
};





template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
        {
            m_pObject->DecRefCount();
        }
    }
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            if (apObject)
            {
                apObject->IncRefCount();
            }
            T* pOld = m_pObject;
            m_pObject = apObject;
            if (pOld)
            {
                pOld->DecRefCount();
            }
        }
        return *this;
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// One slot of the global handle table.
struct HandleEntry
{
    uint32_t uiFlags;
    uint32_t uiPad;
    BSHandleRefObject* pObject;
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer)
    {
        uint32_t uiHandle = arHandle.uiHandle;
        if (uiHandle != 0)
        {
            uint32_t uiIndex = uiHandle & 0x1FFFFF;
            uint32_t uiAge = uiHandle & 0x3E00000;
            HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            BSHandleRefObject* pObj = rEntry.pObject;
            arSmartPointer = pObj ? static_cast<T*>(pObj) : 0;
            uint32_t uiEntryFlags = rEntry.uiFlags;
            if ((uiEntryFlags & 0x04000000) && (uiEntryFlags & 0x3E00000) == uiAge)
            {
                if ((static_cast<uint32_t>(arSmartPointer.m_pObject->m_uiRefCount) >> 11) == uiIndex)
                {
                    return arSmartPointer != 0;
                }
            }
            arHandle.uiHandle = 0;
            arSmartPointer = 0;
            return arSmartPointer != 0;
        }
        arSmartPointer = 0;
        return arSmartPointer != 0;
    }};

typedef BSPointerHandle<TESObjectREFR> RefHandle;

// The package an actor is running and the reference it is aimed at.
struct ActorPackage
{
    void SetTarget(RefHandle ahTarget) { hTarget = ahTarget; }

    uint64_t uiPackageLock;  // +0x00
    TESPackage* pPackage;    // +0x08
    ActorPackageData* pPackageData;      // +0x10
    RefHandle hTarget;       // +0x18
    int32_t iCurrentProcedureIndex;  // +0x1c
    float fPackageStartTime;         // +0x20
    uint32_t uiModifiedFlags;        // +0x24
    uint64_t uiPackageState;         // +0x28
};

struct MiddleHighProcessData;
class AIProcess;

namespace MiddleHighUtil
{
    void ClearReservation(AIProcess& arProcess, MiddleHighProcessData& arData);
}

struct MiddleHighProcessData
{
    uint8_t aDataBeforeRunOncePackage[0x60];  // +0x00, not used here
    ActorPackage RunOncePackage;            // +0x60
    uint8_t aDataBeforeMarkerIndex[0x3dc];  // +0x90, not used here
    unsigned int uiReservedMarkerIndex;     // +0x46c
};

class TESBoundObject;
class AIProcess
{
public:
    ActorPackage* GetRunningPackage()
    {
        if (pMiddleHigh && pMiddleHigh->RunOncePackage.pPackage)
        {
            return &pMiddleHigh->RunOncePackage;
        }
        return &CurrentPackage;
    }

    void SetTarget_MiddleHigh(Actor* apActor, RefHandle ahRef);

    MiddleLowProcessData* pMiddleLow;                    // +0x00
    MiddleHighProcessData* pMiddleHigh;  // +0x08
    HighProcessData* pHigh;                         // +0x10
    ActorPackage CurrentPackage;         // +0x18
    float fHourLastProcessed;            // +0x48
    float fTimeAdjustmentsMade;          // +0x4c
    unsigned int iDateLastProcessed;     // +0x50
    CachedValues* pCachedValues;                 // +0x58
    int iNumberItemsActivate;            // +0x60
    ObjectstoAcquire* pObjectListItem;               // +0x68 ObjectList
    void* pObjectListNext;
    TESObjectREFR* pGenericLocationsItem;         // +0x78 GenericLocationsList
    void* pGenericLocationsNext;
    ObjectstoAcquire* pAcquireObject;                // +0x88
    ObjectstoAcquire* pSavedAcquireObject;           // +0x90
    float fEssentialDownTimer;           // +0x98
    float fDeathTime;                    // +0x9c
    float fTrackedDamage;                // +0xa0
    TESBoundObject* pItemBeingUsed;                // +0xa8
    float fCombatDelayTimerStart;        // +0xb0 fCombatDelayTimer
    float fCombatDelayTimerDuration;     // +0xb4
    RefHandle hFollowTarget;             // +0xb8
    RefHandle hTarget;                   // +0xbc
};

// src: PC_PDB_2019 0x140e701e0
void AIProcess::SetTarget_MiddleHigh(Actor* apActor, RefHandle ahRef)
{
    if (ahRef != hTarget)
    {
        NiPointer<TESObjectREFR> sptarget;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hTarget, sptarget);
        NiPointer<TESObjectREFR> spref;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(ahRef, spref);

        if (sptarget)
        {
            MiddleHighUtil::ClearReservation(*this, *pMiddleHigh);
        }

        GetRunningPackage()->SetTarget(ahRef);
        hTarget = ahRef;

        if (spref)
        {
            if (CurrentPackage.pPackage && CurrentPackage.pPackage->GetShouldReserveTarget())
            {
                pMiddleHigh->uiReservedMarkerIndex = spref->SetFirstFreeMarkerReserved(apActor, true);
            }
        }
    }
}
}   // namespace ns_AIProcess_SetTarget_MiddleHigh

// @f4 0x140e70310  game/ai/AIProcess_MiddleHigh.cpp:2411
namespace ns_AIProcess_ClearTarget_MiddleHigh {

// An object that handles can point at; the low 10 bits of its count are references.  src: PC_PDB_2019 (BSHandleRefObject)
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)) & 0x3ff) == 0) {
            DeleteThis();
        }
    }

    uint32_t uiRefCount;
};

// A placed reference.  src: PC_PDB_2019 (TESObjectREFR bases)
class TESObjectREFR : public TESForm, public BSHandleRefObject {
};


// A smart pointer that holds a reference.  src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(nullptr) {}
    NiPointer(const NiPointer& aRhs) : m_pObject(aRhs.m_pObject)
    {
        if (m_pObject) {
            m_pObject->IncRefCount();
        }
    }
    ~NiPointer()
    {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject) {
            if (apObject) {
                apObject->IncRefCount();
            }
            m_pObject = apObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// A handle: 21 bits of entry index, then 5 bits of age.  src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int I, int J>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : iBits(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aRhs) : iBits(aRhs.iBits) {}

    unsigned int iBits;
};


// The table of objects that handles point at.  src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >
template <class Handle>
class BSPointerHandleManager {
public:
    // src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::Entry
    struct Entry {
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};


// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries.  src: PC_PDB_2019 (static member)
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// Turns handles into objects.  src: PC_PDB_2019 BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};

// Points the smart pointer at the handle's object; clears a stale handle and the pointer.
// src: PC_PDB_2019 0x14000ab60
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
            aHandle.iBits = 0;
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

// Points the smart pointer at the handle's object, or at nothing when the handle is null or stale.
// src: PC_PDB_2019 0x14000ac90
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = rEntry.spPointer.m_pObject;
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}


// The null handle.  Read by AIProcess::ClearTarget (PC_PDB_2019 0x140e2a310).
extern "C" const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > BSUntypedPointerHandle_21_5_hNull;

class TESPackage;

// A package an actor runs.  src: PC_PDB_2019 ActorPackage
class ActorPackage {
public:
    BSSpinLock PackageLock;
    TESPackage* pPackage;
    ActorPackageData* pData;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hTarget;
    int iCurrentProcedureIndex;
    float fPackageStartTime;
    unsigned int iModifiedPackageFlag;
    unsigned short iModifiedInterruptFlag;
    unsigned char ucActorPackageFlags;
    unsigned char ucPreferredSpeed;
};

// A BSTArray of event sinks on the heap allocator.
struct UnknownE70310SinkArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};


struct ActorInventoryEvent;
class bhkNPCollisionObject;

// Process data of actors in the middle-high and high process levels.  src: PC_PDB_2019 MiddleHighProcessData
struct MiddleHighProcessData {
    BSTEventSource<ActorInventoryEvent> InventoryEventSource;
    NiPointer<bhkNPCollisionObject> spPoseBound;
    ActorPackage RunOncePackage;
};

struct MiddleLowProcessData;
struct HighProcessData;
class CachedValues;
class ObjectstoAcquire;
class TESBoundObject;



// The process data of an actor.  src: PC_PDB_2019 AIProcess
class AIProcess {
public:
    // src: PC_PDB_2019 0x140e72d30
    ActorPackage* GetActorPackageThatIsRunning()
    {
        if (pMiddleHigh && pMiddleHigh->RunOncePackage.pPackage) {
            return &pMiddleHigh->RunOncePackage;
        }
        return &CurrentPackage;
    }

    void ClearTarget_MiddleHigh();

    MiddleLowProcessData* pMiddleLow;
    MiddleHighProcessData* pMiddleHigh;
    HighProcessData* pHigh;
    ActorPackage CurrentPackage;
    float fHourLastProcessed;
    float fTimeAdjustmentsMade;
    unsigned int iDateLastProcessed;
    CachedValues* pCachedValues;
    int iNumberItemsActivate;
    BSSimpleList<ObjectstoAcquire*> ObjectList;
    BSSimpleList<TESObjectREFR*> GenericLocationsList;
    ObjectstoAcquire* pAcquireObject;
    ObjectstoAcquire* pSavedAcquireObject;
    float fEssentialDownTimer;
    float fDeathTime;
    float fTrackedDamage;
    TESBoundObject* pItemBeingUsed;
    AITimer fCombatDelayTimer;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hFollowTarget;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hTarget;
};

// src: PC_PDB_2019 MiddleHighUtil
namespace MiddleHighUtil {
// src: PC_PDB_2019 ClearReservation
void ClearReservation(AIProcess& arProcess, MiddleHighProcessData& arData);
}

// Clears the target of the process and of the running package.
// src: PC_PDB_2019 0x140e70310
void AIProcess::ClearTarget_MiddleHigh()
{
    NiPointer<TESObjectREFR> sptarget;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hTarget, sptarget);
    if (sptarget) {
        MiddleHighUtil::ClearReservation(*this, *pMiddleHigh);
    }
    GetActorPackageThatIsRunning()->hTarget = BSUntypedPointerHandle_21_5_hNull;
    hTarget = BSUntypedPointerHandle_21_5_hNull;
}
}   // namespace ns_AIProcess_ClearTarget_MiddleHigh

// @f4 0x140e708a0  game/ai/AIProcess_MiddleHigh.cpp:1653
namespace ns_AIProcess_ResolveEquipmentQueue {
// Runs the queued equip and unequip requests of an actor whose files have finished loading.

// The engine heap.  src: PC_PDB_2019 (MemoryManager)
class MemoryManager {
public:
    // src: PC_PDB_2019 0x1400048a0
    static MemoryManager& Instance();

    // src: PC_PDB_2019 0x141b0f2e0
    void Deallocate(void* memory, bool aligned);

protected:
    // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(char* manager, uint32_t* state);
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& MemoryManager::Instance()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}



// An object form together with its instance data.  src: PC_PDB_2019 (class name)
class BGSObjectInstance {
public:
    // src: PC_PDB_2019 0x1402f7b50
    BGSObjectInstance(TESForm* object, TBO_InstanceData* instanceData);

    ~BGSObjectInstance()
    {
        TBO_InstanceData* data = instanceData;
        if (data && data->DecRef() == 0) {
            delete data;
        }
    }

    TESForm* object;
    TBO_InstanceData* instanceData;
};

// A file being loaded in the background.  src: PC_PDB_2019 (class name)
class QueuedFile {
public:
    virtual ~QueuedFile();

    // src: PC_PDB_2019 0x141ca7d20
    bool GetAllChildrenFinished() const;

    uint32_t DecRef()
    {
        uint32_t newRefCount = _InterlockedDecrement(&refCount);
        return newRefCount;
    }

    uint64_t iKey;
    uint64_t pLeft;
    uint64_t pRight;
    uint64_t ppRoot;
    uint64_t uiParentAndBlack;
    long refCount;
};

// src: PC_PDB_2019 (class name)
class ActorEquipManager {
public:
    // src: PC_PDB_2019 0x140e1bcd0
    bool EquipObject(Actor* actor, const BGSObjectInstance& object, uint32_t stackID, uint32_t number, const BGSEquipSlot* slot, bool queueEquip, bool forceEquip, bool playSounds, bool applyNow, bool locked);
    // src: PC_PDB_2019 0x140e1c0b0
    bool UnequipObject(Actor* actor, const BGSObjectInstance& object, uint32_t number, const BGSEquipSlot* slot, uint32_t stackID, bool queueEquip, bool forceEquip, bool playSounds, bool applyNow, const BGSEquipSlot* slotBeingReplaced);
};

extern ActorEquipManager* BSTSingletonSDMBase_pinstanceS_ActorEquipManager;

// One queued equip or unequip request.
struct QueuedItem {
    ~QueuedItem()
    {
        QueuedFile* loadingFile = file;
        if (loadingFile && loadingFile->DecRef() == 0) {
            delete loadingFile;
        }
    }

    static void operator delete(void* memory) { MemoryManager::Instance().Deallocate(memory, false); }

    QueuedItem* pNext;
    TESForm* pObject;
    uint32_t EquipParams_uiStackID;
    uint32_t EquipParams_uiNumber;
    const BGSEquipSlot* EquipParams_pEquipSlot;
    const BGSEquipSlot* EquipParams_pSlotBeingReplaced;
    uint8_t EquipParams_bQueueEquip;
    bool EquipParams_bForceEquip;
    bool EquipParams_bPlayEquipSounds;
    bool EquipParams_bApplyNow;
    bool EquipParams_bLocked;
    QueuedFile* file;
    bool bEquip;
};

struct MiddleHighProcessData {
    uint64_t unk00;
    uint64_t InventoryEventSource_pSinksA_pBuffer;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t InventoryEventSource_pPendingRegistersA_pBuffer;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t InventoryEventSource_pPendingUnregistersA_pBuffer;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t spPoseBound_m_pObject;
    uint64_t unk60;
    uint64_t RunOncePackage_pPackage;
    uint64_t RunOncePackage_pData;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t DeadDetectList_pBuffer;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t RefListChairBed_m_item;
    uint64_t RefListChairBed_m_pkNext;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t spAnimResponse_pPtr;
    uint64_t CommandedActorsA_pBuffer;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t pWeaponBone;
    uint64_t pHeadNode;
    uint64_t pTorsoNode;
    uint64_t pFaceTargetSourceNode;
    uint64_t pFaceNodeSkinned;
    uint64_t pLightingProperty_m_pObject;
    QueuedItem* equipmentQueue;
};

// src: PC_PDB_2019 (class name)
class AIProcess {
public:
    void ResolveEquipmentQueue(Actor* actor);

    uint64_t pMiddleLow;
    MiddleHighProcessData* middleHigh;
};

// src: PC_PDB_2019 0x140e708a0
void AIProcess::ResolveEquipmentQueue(Actor* apActor)
{
    if (!middleHigh || !middleHigh->equipmentQueue) {
        return;
    }
    QueuedItem** link = &middleHigh->equipmentQueue;
    for (QueuedItem* entry = *link; entry; entry = *link) {
        if (entry->file && !entry->file->GetAllChildrenFinished()) {
            link = &entry->pNext;
            continue;
        }
        *link = entry->pNext;
        if (entry->bEquip) {
            BGSObjectInstance instance(entry->pObject, 0);
            BSTSingletonSDMBase_pinstanceS_ActorEquipManager->EquipObject(apActor, instance, entry->EquipParams_uiStackID, entry->EquipParams_uiNumber, entry->EquipParams_pEquipSlot, false, entry->EquipParams_bForceEquip, entry->EquipParams_bPlayEquipSounds, entry->EquipParams_bApplyNow, entry->EquipParams_bLocked);
        } else {
            BGSObjectInstance instance(entry->pObject, 0);
            BSTSingletonSDMBase_pinstanceS_ActorEquipManager->UnequipObject(apActor, instance, entry->EquipParams_uiNumber, entry->EquipParams_pEquipSlot, 0xFFFFFFFF, false, entry->EquipParams_bForceEquip, entry->EquipParams_bPlayEquipSounds, entry->EquipParams_bApplyNow, entry->EquipParams_pSlotBeingReplaced);
        }
        delete entry;
    }
}
}   // namespace ns_AIProcess_ResolveEquipmentQueue

// @f4 0x140e71920  game/ai/AIProcess_MiddleHigh.cpp:2024
namespace ns_AIProcess_GetSubGraphIdleManagerRoots_BSScrapArray {

namespace BehaviorNameRemappingSingleton {
    bool GetRemappedBehaviorName(BSFixedString& arRootBehaviorName) throw();
}


struct SubGraphIdleRootData {
    SubgraphIdentifier subGraphID;
    BSFixedString idleRootName;
    unsigned char count;
    unsigned char activeCount;
    bool forFirstPerson;
};

extern bool BSTArrayBase_SetAllocSize(BSTArrayBase* self, void* arFunctor, unsigned int auiAllocSize,
                          unsigned int auiNewAllocSize, unsigned int auiElemSize) throw();


// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.
extern const void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

struct ScrapArrayFunctor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    T* Data() { return static_cast<T*>(data); }
    void Push(const T& aItem) {
        ScrapArrayFunctor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.allocator = this;
        unsigned int index = AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff)
            new (&Data()[index]) T(aItem);
    }
    void ReserveExtra(unsigned int auiCount) {
        if (size + auiCount > capacity) {
            ScrapArrayFunctor functor;
            functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
            functor.allocator = this;
            BSTArrayBase_SetAllocSize(this, &functor, capacity, size + auiCount, sizeof(T));
        }
    }
};

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    T& operator[](unsigned int i) { return static_cast<T*>(data)[i]; }
};

struct MiddleHighProcessData {
    char pad000[0x268];
    BSTArray<SubGraphIdleRootData> subGraphIdleManagerRoots;
};

class AIProcess {
public:
    bool GetSubGraphIdleManagerRoots(bool abForFirst, BSScrapArray<BSFixedString>& arBehaviorRootA) const;

    MiddleLowProcessData* pMiddleLow;
    MiddleHighProcessData* pMiddleHigh;
};

// src: PC_PDB_2019 0x140e71920
bool AIProcess::GetSubGraphIdleManagerRoots(bool abForFirst, BSScrapArray<BSFixedString>& arBehaviorRootA) const
{
    bool result = false;
    if (pMiddleHigh) {
        arBehaviorRootA.ReserveExtra(pMiddleHigh->subGraphIdleManagerRoots.size);

        for (int i = pMiddleHigh->subGraphIdleManagerRoots.size - 1; i >= 0; --i) {
            if (pMiddleHigh->subGraphIdleManagerRoots[i].forFirstPerson == abForFirst
                && pMiddleHigh->subGraphIdleManagerRoots[i].count > 0) {
                BSFixedString idleRootName(pMiddleHigh->subGraphIdleManagerRoots[i].idleRootName);
                BehaviorNameRemappingSingleton::GetRemappedBehaviorName(idleRootName);
                arBehaviorRootA.Push(idleRootName);
                result = true;
            }
        }
    }
    return result;
}
}   // namespace ns_AIProcess_GetSubGraphIdleManagerRoots_BSScrapArray

// @f4 0x140e71aa0  game/ai/AIProcess_MiddleHigh.cpp:2045
namespace ns_AIProcess_GetSubGraphRootData {

namespace BehaviorNameRemappingSingleton {
    bool GetRemappedBehaviorName(BSFixedString& arRootBehaviorName) throw();
}


struct SubGraphIdleRootData {
    SubgraphIdentifier subGraphID;
    BSFixedString idleRootName;
    unsigned char count;
    unsigned char activeCount;
    bool forFirstPerson;
};

struct BGSBehaviorRootData {
    BGSBehaviorRootData(const BSFixedString& idleManagerRoot, const BSFixedString& behaviorRoot,
                        const SubgraphIdentifier& id, bool firstPerson) throw();

    BSFixedString idleManagerRootToUse;
    BSFixedString behaviorRootFilename;
    SubgraphIdentifier identifier;
    bool firstPerson;
};

extern bool BSTArrayBase_SetAllocSize(BSTArrayBase* self, void* arFunctor, unsigned int auiAllocSize,
                          unsigned int auiNewAllocSize, unsigned int auiElemSize) throw();



// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.
extern const void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

struct ScrapArrayFunctor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    T* Data() { return static_cast<T*>(data); }
    void Emplace(const BSFixedString& aP0, const BSFixedString& aP1, const SubgraphIdentifier& aP2, bool aP3) {
        ScrapArrayFunctor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.allocator = this;
        unsigned int index = AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff)
            new (&Data()[index]) T(aP0, aP1, aP2, aP3);
    }
    void ReserveExtra(unsigned int auiCount) {
        if (size + auiCount > capacity) {
            ScrapArrayFunctor functor;
            functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
            functor.allocator = this;
            BSTArrayBase_SetAllocSize(this, &functor, capacity, size + auiCount, sizeof(T));
        }
    }
};

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    T& operator[](unsigned int i) { return static_cast<T*>(data)[i]; }
};

struct MiddleHighProcessData {
    char pad000[0x268];
    BSTArray<SubGraphIdleRootData> subGraphIdleManagerRoots;
};

class AIProcess {
public:
    bool GetSubGraphRootData(bool abOnlyCollectActiveRoots, BSScrapArray<BGSBehaviorRootData>& arBehaviorRootA,
                             bool abAllowReleasedRoots) const;

    MiddleLowProcessData* pMiddleLow;
    MiddleHighProcessData* pMiddleHigh;
};

// src: PC_PDB_2019 0x140e71aa0
bool AIProcess::GetSubGraphRootData(bool abOnlyCollectActiveRoots, BSScrapArray<BGSBehaviorRootData>& arBehaviorRootA,
                                    bool abAllowReleasedRoots) const
{
    if (pMiddleHigh) {
        arBehaviorRootA.ReserveExtra(pMiddleHigh->subGraphIdleManagerRoots.size);

        for (unsigned int i = 0; i < pMiddleHigh->subGraphIdleManagerRoots.size; ++i) {
            if (abOnlyCollectActiveRoots && pMiddleHigh->subGraphIdleManagerRoots[i].activeCount <= 0)
                continue;
            if (!abAllowReleasedRoots && pMiddleHigh->subGraphIdleManagerRoots[i].count <= 0)
                continue;

            BSFixedString idleRootName(pMiddleHigh->subGraphIdleManagerRoots[i].idleRootName);
            BehaviorNameRemappingSingleton::GetRemappedBehaviorName(idleRootName);

            SubGraphIdleRootData& root = pMiddleHigh->subGraphIdleManagerRoots[i];
            arBehaviorRootA.Emplace(idleRootName, root.idleRootName, root.subGraphID, root.forFirstPerson);
        }
        return true;
    }
    return false;
}
}   // namespace ns_AIProcess_GetSubGraphRootData

// @f4 0x140e71c50  game/ai/AIProcess_MiddleHigh.cpp:2065
namespace ns_AIProcess_GetActiveButReleasedRootData {


namespace BehaviorNameRemappingSingleton {
bool GetRemappedBehaviorName(BSFixedString& name);
}


struct BGSBehaviorRootData {
    BGSBehaviorRootData(const BSFixedString& rootName, const BSFixedString& behaviorName,
                        const SubgraphIdentifier& identifier, bool isIdle);
};

class AIProcess;

template <class T, class Allocator, uint32_t PageSize>
class BSTObjectArena {
private:
    void* Reserve();
    friend class AIProcess;
};

// One animation-graph root recorded by the middle-high process.
struct BehaviorRootRecord {
    SubgraphIdentifier identifier;  // +0x00
    BSFixedString behaviorName;     // +0x08
    uint8_t released;               // +0x10
    uint8_t active;                 // +0x11
    bool idle;                      // +0x12
};

struct MiddleHighProcessData {
    unsigned char reserved[0x268];
    BehaviorRootRecord* rootData;  // +0x268
    uint64_t reserved270;          // +0x270
    uint32_t rootDataCount;        // +0x278
};

class AIProcess {
public:
    bool GetActiveButReleasedRootData(
        BSTObjectArena<BGSBehaviorRootData, BSTObjectArenaScrapAlloc, 32>& arBehaviorRootA) const;

    MiddleLowProcessData* pMiddleLow;                   // +0x00
    MiddleHighProcessData* pMiddleHigh;  // +0x08
};

// src: PC_PDB_2019 0x140e71c50
bool AIProcess::GetActiveButReleasedRootData(
    BSTObjectArena<BGSBehaviorRootData, BSTObjectArenaScrapAlloc, 32>& arBehaviorRootA) const
{
    bool found = false;
    if (pMiddleHigh)
    {
        for (uint32_t i = 0; i < pMiddleHigh->rootDataCount; ++i)
        {
            BehaviorRootRecord& record = pMiddleHigh->rootData[i];
            if (record.active > NVAPI_INACTIVE && record.released == 0)
            {
                BSFixedString idleRootName(pMiddleHigh->rootData[i].behaviorName);
                BehaviorNameRemappingSingleton::GetRemappedBehaviorName(idleRootName);

                BehaviorRootRecord& remappedRecord = pMiddleHigh->rootData[i];
                const bool isIdle = pMiddleHigh->rootData[i].idle;
                void* storage = arBehaviorRootA.Reserve();
                if (storage)
                {
                    new (storage) BGSBehaviorRootData(idleRootName, remappedRecord.behaviorName,
                                                      remappedRecord.identifier, isIdle);
                }
                found = true;
            }
        }
    }
    return found;
}
}   // namespace ns_AIProcess_GetActiveButReleasedRootData

// @f4 0x140e72e30  game/ai/AIProcess_MiddleHigh.cpp:2519
namespace ns_AIProcess_GetRagdollPenetrationUtil {
struct BSTSmartPointerIntrusiveRefCount
{
    template <class T>
    static void Acquire(T* ptr)
    {
        ptr->IncRef();
    }
    template <class T>
    static void Release(T* ptr)
    {
        if (ptr->DecRef() == 0) {
            delete ptr;
        }
    }
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : ptr(nullptr) {}
    ~BSTSmartPointer()
    {
        if (ptr) {
            RefManager::Release(ptr);
        }
    }
    BSTSmartPointer& operator=(const BSTSmartPointer& rhs)
    {
        T* newPtr = rhs.ptr;
        T* oldPtr = ptr;
        if (newPtr != oldPtr) {
            if (newPtr) {
                RefManager::Acquire(newPtr);
            }
            ptr = newPtr;
            if (oldPtr) {
                RefManager::Release(oldPtr);
            }
        }
        return *this;
    }
    T* get() const { return ptr; }

    T* ptr;
};

class bhkRagdollPenetrationUtil
{
public:
    virtual ~bhkRagdollPenetrationUtil();

    void IncRef() { _InterlockedIncrement(&refCount); }
    long DecRef() { return _InterlockedDecrement(&refCount); }

    volatile long refCount;  // 08
};

class MiddleHighProcessData
{
public:
    char pad000[0x3E8];
    BSTSmartPointer<bhkRagdollPenetrationUtil> spRagdollPenetrationUtil;  // 3E8
};

class AIProcess
{
public:
    bool GetRagdollPenetrationUtil(BSTSmartPointer<bhkRagdollPenetrationUtil>& util) const;

    char pad00[0x8];
    MiddleHighProcessData* middleHigh;  // 08
};

// src: PC_PDB_2019 0x140e72e30
bool AIProcess::GetRagdollPenetrationUtil(BSTSmartPointer<bhkRagdollPenetrationUtil>& arRagdollPen) const
{
    BSTSmartPointer<bhkRagdollPenetrationUtil> spempty;
    arRagdollPen = middleHigh ? middleHigh->spRagdollPenetrationUtil : spempty;
    return arRagdollPen.get() != nullptr;
}
}   // namespace ns_AIProcess_GetRagdollPenetrationUtil

// @f4 0x140e72ed0  game/ai/AIProcess_MiddleHigh.cpp:2964
namespace ns_AIProcess_SitOrSleep {
class AIProcess;
class Actor;
class BGSDefaultObjectManager;
class TES;
class TESFurniture;
class TESIdleForm;
class TESObjectCELL;
class TESObjectREFR;
class TESPackage;

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis() throw();
    long refCount;

    void Delete() throw() { DeleteThis(); }
    void IncRefCount() throw() { _InterlockedIncrement(&refCount); }
    void DecRefCount() throw()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
            Delete();
    }
};

class NiAVObject;

template <unsigned IndexBits, unsigned AgeBits>
class BSUntypedPointerHandle {
public:
    unsigned handle;
};


class NiAVObject {
public:
    char properties[0x6c];
    float scale;
};
class KeywordBase {
public:
    virtual ~KeywordBase();
    bool Has(const BGSKeyword* k) const { return HasKeyword(k, 0); }
    virtual bool HasKeyword(const BGSKeyword*, unsigned int) const;
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,5> > RefHandle;
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21,5> > ActorHandle;
class TESFurniture { public: char formData[0x17c]; unsigned iFurnFlags; };
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    char graphData[0x20];
    KeywordBase keywords;
    char referenceState[0x60];
    TESObjectCELL* pParentCell;
    char transform[0x20];
    TESFurniture* objectReference;
    char refData[0x18];
    ExtraDataList* spExtraList;
    unsigned short usRefScale;
    NiAVObject* Get3D() const { return (*(NiAVObject* (***)(const TESObjectREFR*))this)[0x8c](this); }
    ActorHandle GetMarkerUser(unsigned int, bool) const;
};
class ActorState {
public:
    void** table;
    unsigned movement, weapon;
    int sitSleepState() const { return reinterpret_cast<int (*)(const ActorState*)>(table[0x24])(this); }
};
class Actor : public TESObjectREFR {
public:
    char magicTarget[0x18];
    ActorState state;
    void draw(bool value) { (*(void (***)(Actor*,bool))this)[0xc9](this,value); }
    bool AddChange(unsigned flag) { return (*(bool (***)(Actor*,unsigned))this)[13](this,flag); }
};
template <class T>
class NiPointer {
public:
    T* ptr;
    NiPointer() throw() : ptr(0) {}
    NiPointer(const NiPointer& o) throw() : ptr(o.ptr)
    {
        if (ptr)
            ptr->IncRefCount();
    }
    ~NiPointer() throw()
    {
        if (ptr)
            ptr->DecRefCount();
    }
    void Set(T* value) throw()
    {
        T* old = ptr;
        if (old != value) {
            if (value)
                value->IncRefCount();
            ptr = value;
            if (old)
                old->DecRefCount();
        }
    }
};

// One slot of the handle manager's table.
struct HandleEntry {
    unsigned state;
    BSHandleRefObject* object;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    typedef T Object;
    // Resolves a handle; a stale handle is cleared.
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut) throw()
    {
        unsigned value = aHandle.handle;
        if (!value) {
            spSmartPointerOut.Set(0);
        } else {
            unsigned index = value & 0x1fffff;
            HandleEntry& entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
            spSmartPointerOut.Set(static_cast<T*>(entry.object));
            if (!(entry.state & 0x4000000) || ((entry.state ^ value) & 0x3e00000) != 0 ||
                (static_cast<unsigned>(spSmartPointerOut.ptr->refCount) >> 11) != index) {
                aHandle.handle = 0;
                spSmartPointerOut.Set(0);
            }
        }
        return spSmartPointerOut.ptr != 0;
    }

    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut) throw()
    {
        unsigned value = aHandle.handle;
        if (!value) {
            spSmartPointerOut.Set(0);
        } else {
            unsigned index = value & 0x1fffff;
            HandleEntry& entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
            spSmartPointerOut.Set(static_cast<T*>(entry.object));
            if (!(entry.state & 0x4000000) || ((entry.state ^ value) & 0x3e00000) != 0 ||
                (static_cast<unsigned>(spSmartPointerOut.ptr->refCount) >> 11) != index) {
                spSmartPointerOut.Set(0);
            }
        }
        return spSmartPointerOut.ptr != 0;
    }
};

class MarkerUserPointer : public NiPointer<Actor> {
public:
    MarkerUserPointer(const ActorHandle& handle) {
        BSPointerHandleManagerInterface<Actor,HandleManager>::GetSmartPointer(handle, *this);
    }
};
class TESPackage { public: char info[0x24]; unsigned char type; };
class GraphContainer { public: char data[0x20]; };
struct MiddleHighProcessData {
    char state[0xdc];
    NiPoint3 FurniturePathPoint;
    char animState[0x2b8-0xe8];
    GraphContainer* SubGraphHandleA;
    char furnitureState[0x3a4-0x2c0];
    RefHandle hCurrentFurniture;
    char handles[0x18];
    TESIdleForm* pFurnitureIdle;
    char animation[0x50];
    float fFurnitureAngle;
    char locations[0x54];
    SubgraphIdentifier CurrentFurnitureSubgraphID;
    unsigned iCurrentFurnitureMarkerId;
};
class MiddleLowProcessData;
class AIProcess {
public:
    MiddleLowProcessData* pMiddleLow;
    MiddleHighProcessData* pMiddleHigh;
    char packageState[0xb0];
    RefHandle hGenericLocation;
    bool SitOrSleep(Actor& arActor);
};
class BGSDefaultObjectManager {
public:
    char objects[0x8a8];
    BGSKeyword* scaleKeyword;
};
extern RefHandle BSUntypedPointerHandle_21_5_hNull;
extern TES* tes_2;
extern Actor* TESObjectREFR_pPlayerRefr;
extern bool AIProcess_QAggroRadiusStarted(const AIProcess*);
extern class TESPackage * AIProcess_GetPackageThatIsRunning_2(AIProcess *self);
extern bool TESObjectREFR_IsPerch(TESObjectREFR const *self);
extern bool AIProcess_GetAlert(AIProcess const *self);
extern bool Actor_IsInActiveCombat(Actor const *self);
extern void Actor_HideShield(Actor *self, bool abHide);
extern bool AIProcess_GetIsFurnitureForSleeping(AIProcess const *self, bool bCheckOccupied);
extern void Actor_StopSneaking(Actor *self);
extern void AIProcess_SetSitSleepState(AIProcess *self, class Actor * apActor, int aeState);
extern void BGSAnimationSystemUtils_SwapSubGraphContainers(void * arFirstContainer, void * arSecondContainer);
extern void BGSAnimationSystemUtils_ReleaseSubGraph(class Actor const & arActorC, void * arSubGraphHandleA, bool abShouldPerformRelinkC);
extern bool TESObjectREFR_SetMarkerUsed(TESObjectREFR *self, unsigned int aiMarkerIndex, class Actor & arActor, bool abVal, bool abIgnoreReservations);
extern void Actor_ClearPath(Actor *self);
extern int TES_GetCellPriority(TES *self, class TESObjectCELL const * apCell, class NiPoint3 * apPos);
extern bool BGSAnimationSystemUtils_IsAnimationSubGraphLoaded(class Actor const & arActorC, void * arSubGraphHandleAC, void * arePriorityC);
extern bool PlayFurnitureAnimation(class AIProcess & arProcess, class Actor & arActor, class TESObjectREFR const & arFurnitureRef, class NiPoint3 const & arEntryPoint, float afEntryHeading, class TESIdleForm const * apFurnitureIdle, struct SubgraphIdentifier const & arSubGraphID);
extern bool TESObjectREFR_IsFurniture(TESObjectREFR const *self);
extern bool TESFurniture_IsWorkbench(TESFurniture const *self, class TESObjectREFR const * apRef);
extern void UIUtils_ShowCraftingMenu(class TESObjectREFR * apFurniture);
extern class BGSDefaultObjectManager & BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();
extern void Actor_StartFurnitureScaleAnim(Actor *self, float afNewScale);
extern void ExtraDataList_SetCachedScale(ExtraDataList *self, float af3DScale, float afRefScale);
extern class BGSKeyword * PowerArmor_GetFurnitureKeyword();
extern void PowerArmor_InitiatePowerArmorEnter(class Actor & arWearer, class TESObjectREFR & arArmorFurniture, bool abInstant);

// src: PC_PDB_2019 0x140e72ed0
bool AIProcess::SitOrSleep(Actor& arActor) {
    if (pMiddleHigh && !AIProcess_QAggroRadiusStarted(this)) {
        TESPackage* package = AIProcess_GetPackageThatIsRunning_2(this);
        NiPointer<TESObjectREFR> spcurrentFurniture;
        BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>::GetSmartPointer(pMiddleHigh->hCurrentFurniture, spcurrentFurniture);
        TESObjectREFR* furniture = spcurrentFurniture.ptr;
        if (!furniture || (!furniture->Get3D() && !TESObjectREFR_IsPerch(furniture) && (!package || package->type != 0x25)))
            return false;
        bool allowWeapon = ((furniture->objectReference->iFurnFlags >> 23) & 1) != 0;
        if ((arActor.state.weapon & 0xe) && !AIProcess_GetAlert(this) && !Actor_IsInActiveCombat(&arActor) && !allowWeapon) {
            arActor.draw(false);
            return true;
        }
        Actor_HideShield(&arActor, true);
        hGenericLocation = BSUntypedPointerHandle_21_5_hNull;
        bool sleep = AIProcess_GetIsFurnitureForSleeping(this, false);
        if (!arActor.state.sitSleepState()) {
            Actor_StopSneaking(&arActor);
            if (!package || package->type != 0x25) {
                MarkerUserPointer spactor(furniture->GetMarkerUser(pMiddleHigh->iCurrentFurnitureMarkerId, true));
                if (spactor.ptr && spactor.ptr != &arActor) {
                    AIProcess_SetSitSleepState(this, &arActor, SIT_SLEEP_NORMAL);
                    return true;
                }
            }
            if (pMiddleHigh->pFurnitureIdle) {
                BGSAnimationSystemUtils_SwapSubGraphContainers(pMiddleHigh->SubGraphHandleA + 5, pMiddleHigh->SubGraphHandleA + 6);
                BGSAnimationSystemUtils_ReleaseSubGraph(arActor, pMiddleHigh->SubGraphHandleA + 6, true);
            }
            AIProcess_SetSitSleepState(this, &arActor, sleep ? 5 : 1);
            TESObjectREFR_SetMarkerUsed(furniture, pMiddleHigh->iCurrentFurnitureMarkerId, arActor, true, true);
        }
        switch (arActor.state.sitSleepState()) {
        case 1:
        case 5: {
            Actor_ClearPath(&arActor);
            int epriority = TES_GetCellPriority(tes_2, arActor.pParentCell, 0);
            if (BGSAnimationSystemUtils_IsAnimationSubGraphLoaded(arActor, pMiddleHigh->SubGraphHandleA + 5, &epriority) &&
                PlayFurnitureAnimation(*this, arActor, *furniture, pMiddleHigh->FurniturePathPoint,
                              pMiddleHigh->fFurnitureAngle, pMiddleHigh->pFurnitureIdle, pMiddleHigh->CurrentFurnitureSubgraphID)) {
                AIProcess_SetSitSleepState(this, &arActor, sleep ? 6 : 2);
                if (&arActor == TESObjectREFR_pPlayerRefr && TESObjectREFR_IsFurniture(furniture) &&
                    TESFurniture_IsWorkbench(furniture->objectReference, furniture))
                    UIUtils_ShowCraftingMenu(furniture);
                BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();
                BGSDefaultObjectManager& defaults = BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();
                if (furniture->keywords.HasKeyword(defaults.scaleKeyword, 0)) {
                    Actor_StartFurnitureScaleAnim(&arActor, 1.0f);
                    arActor.AddChange(0x80000000u);
                    float scale = arActor.Get3D() ? arActor.Get3D()->scale : 1.0f;
                    ExtraDataList_SetCachedScale(arActor.spExtraList, scale, arActor.usRefScale * 0.01f);
                }
                if (furniture->keywords.Has(PowerArmor_GetFurnitureKeyword()))
                    PowerArmor_InitiatePowerArmorEnter(arActor, *furniture, false);
            }
            break;
        }
        }
    }
    return true;
}
}   // namespace ns_AIProcess_SitOrSleep

// @f4 0x140e743e0  game/ai/AIProcess_MiddleHigh.cpp:4349
#pragma push_macro("VSLOT")
namespace ns_AIProcess_ClearKnockState {
#define VSLOT(n) virtual void VirtualSlot##n();

class NiAVObject
{
public:
    VSLOT(0) VSLOT(1) VSLOT(2) VSLOT(3) VSLOT(4) VSLOT(5) VSLOT(6) VSLOT(7) VSLOT(8) VSLOT(9)
    VSLOT(10) VSLOT(11) VSLOT(12) VSLOT(13) VSLOT(14) VSLOT(15) VSLOT(16) VSLOT(17) VSLOT(18) VSLOT(19)
    VSLOT(20) VSLOT(21) VSLOT(22) VSLOT(23) VSLOT(24) VSLOT(25) VSLOT(26) VSLOT(27) VSLOT(28) VSLOT(29)
    VSLOT(30) VSLOT(31) VSLOT(32) VSLOT(33) VSLOT(34) VSLOT(35) VSLOT(36) VSLOT(37) VSLOT(38) VSLOT(39)
    VSLOT(40) VSLOT(41) VSLOT(42) VSLOT(43) VSLOT(44)
};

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
    uint8_t pad00[0x60];
    hknpBSWorld* pWorld;   // 60
};

extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;

// stand-in for the scoped hknpBSWorld access lock (same form as verified 0x141dcb240)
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
    bhkWorld* GetHavokWorld();
};


class BipedAnim
{
public:
    ~BipedAnim();
    void ClearDroppedWeapons();
    void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }

    uint32_t uiRefCount;   // 00 (BSIntrusiveRefCounted)
};

class BSAnimationGraphManager
{
public:
    virtual ~BSAnimationGraphManager();

    template <class F>
    void ForEachAnimationGraph(F& arFunctor);

    uint32_t uiRefCount;   // 08 (BSIntrusiveRefCounted)
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static void Acquire(T* apObject) { _InterlockedIncrement(reinterpret_cast<long*>(&apObject->uiRefCount)); }
    static void Release(T* apObject)
    {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&apObject->uiRefCount)) == 0)
        {
            __assume(apObject != 0);   // __assume (project rules allow it): the game deletes with no second null test
            delete apObject;
        }
    }
};

template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pObject(0) {}
    BSTSmartPointer(const BSTSmartPointer& arRhs) : pObject(arRhs.pObject)
    {
        if (arRhs.pObject)
            RefManager<T>::Acquire(arRhs.pObject);
    }
    ~BSTSmartPointer()
    {
        if (pObject)
            RefManager<T>::Release(pObject);
    }
    T* operator->() const { return pObject; }
    operator bool() const { return pObject != 0; }

    T* pObject;
};

namespace RagdollSystemUtils
{
    struct RemoveRagdollFromWorldFunctor
    {
        RemoveRagdollFromWorldFunctor() : bRemoved(false) {}
        bool bRemoved;
    };

    struct UpdateRagdollConstraints
    {
        UpdateRagdollConstraints() : bUpdated(false) {}
        bool bUpdated;
    };
}

namespace BSVisit
{
    enum BSVisitControl
    {
        BSVISIT_CONTINUE = 0,
        BSVISIT_STOP = 1
    };
}


// stand-in for the closure of the lambda in AIProcess::ClearKnockState
struct ClearKnockStateVisitor
{
    BSVisit::BSVisitControl operator()(bhkNPCollisionObject* apObject) const;
};

// BSVisit::TraverseScenegraphNPCollision<lambda> (the lambda's mangled name cannot be reproduced)
BSVisit::BSVisitControl BSVisit_TraverseScenegraphNPCollision_lambda_2811bfb7(NiAVObject* apObject, const ClearKnockStateVisitor& arFunctor);

class IAnimationGraphManagerHolder
{
public:
    VSLOT(0) VSLOT(1) VSLOT(2) VSLOT(3)
    virtual bool GetAnimationGraphManagerImpl(BSTSmartPointer<BSAnimationGraphManager>& arspManager) const;   // +0x20

    bool GetAnimationGraphManager(BSTSmartPointer<BSAnimationGraphManager>& arspManager) const
    {
        return GetAnimationGraphManagerImpl(arspManager);
    }
};

class TESObjectREFR;

class ExtraDataList
{
public:
    void SetRagDollData(TESObjectREFR* apRef);
};

struct LOADED_REF_DATA
{
    uint8_t pad00[0x20];
    uint8_t ucFlags;   // 20
};

// stand-in for NiTFlags<unsigned int, Actor>
template <class T, class OWNER>
class NiTFlags
{
public:
    bool GetBit31() const { return (m_uFlags >> 31) & 1; }

    T m_uFlags;
};

enum WEAPON_STATE
{
    WEAPON_STATE_SHEATHED = 0,
    WEAPON_STATE_WANT_TO_DRAW = 1,
    WEAPON_STATE_DRAWING = 2,
    WEAPON_STATE_DRAWN = 3,
    WEAPON_STATE_WANT_TO_SHEATHE = 4,
    WEAPON_STATE_SHEATHING = 5
};

enum KNOCK_STATE_ENUM
{
    KNOCK_STATE_NORMAL = 0,
    KNOCK_STATE_QUEUED = 7
};

class ActorState
{
public:
    VSLOT(0) VSLOT(1) VSLOT(2) VSLOT(3) VSLOT(4) VSLOT(5) VSLOT(6) VSLOT(7) VSLOT(8) VSLOT(9)
    VSLOT(10) VSLOT(11) VSLOT(12) VSLOT(13) VSLOT(14) VSLOT(15) VSLOT(16) VSLOT(17) VSLOT(18) VSLOT(19)
    VSLOT(20) VSLOT(21) VSLOT(22) VSLOT(23) VSLOT(24) VSLOT(25) VSLOT(26) VSLOT(27) VSLOT(28) VSLOT(29)
    VSLOT(30) VSLOT(31) VSLOT(32) VSLOT(33)
    virtual bool SetWeaponState(WEAPON_STATE aeState);   // +0x110

    KNOCK_STATE_ENUM GetKnockState() const { return static_cast<KNOCK_STATE_ENUM>((uiFlags1 >> 21) & 0xf); }
    void SetKnockState(KNOCK_STATE_ENUM aeState)
    {
        uiFlags1 &= ~0x1e00000;
        uiFlags1 |= (aeState & 0xf) << 21;
    }
    WEAPON_STATE GetWeaponState() const { return static_cast<WEAPON_STATE>((uiFlags2 >> 1) & 7); }

    uint32_t uiFlags1;   // 08
    uint32_t uiFlags2;   // 0C
};

class TESObjectREFRBase
{
public:
    VSLOT(0) VSLOT(1) VSLOT(2) VSLOT(3) VSLOT(4) VSLOT(5) VSLOT(6) VSLOT(7) VSLOT(8) VSLOT(9)
    VSLOT(10) VSLOT(11) VSLOT(12) VSLOT(13)
    virtual void AddChange(uint32_t auiChangeFlags);   // +0x70
    VSLOT(15) VSLOT(16) VSLOT(17) VSLOT(18) VSLOT(19)
    VSLOT(20) VSLOT(21) VSLOT(22) VSLOT(23) VSLOT(24) VSLOT(25) VSLOT(26) VSLOT(27) VSLOT(28) VSLOT(29)
    VSLOT(30) VSLOT(31) VSLOT(32) VSLOT(33) VSLOT(34) VSLOT(35) VSLOT(36) VSLOT(37) VSLOT(38) VSLOT(39)
    VSLOT(40) VSLOT(41) VSLOT(42) VSLOT(43) VSLOT(44) VSLOT(45) VSLOT(46) VSLOT(47) VSLOT(48) VSLOT(49)
    VSLOT(50) VSLOT(51) VSLOT(52) VSLOT(53) VSLOT(54) VSLOT(55) VSLOT(56) VSLOT(57) VSLOT(58) VSLOT(59)
    VSLOT(60) VSLOT(61) VSLOT(62) VSLOT(63) VSLOT(64) VSLOT(65) VSLOT(66) VSLOT(67) VSLOT(68) VSLOT(69)
    VSLOT(70) VSLOT(71) VSLOT(72) VSLOT(73) VSLOT(74) VSLOT(75) VSLOT(76) VSLOT(77) VSLOT(78) VSLOT(79)
    VSLOT(80) VSLOT(81) VSLOT(82) VSLOT(83) VSLOT(84) VSLOT(85) VSLOT(86) VSLOT(87) VSLOT(88) VSLOT(89)
    VSLOT(90) VSLOT(91) VSLOT(92) VSLOT(93) VSLOT(94) VSLOT(95) VSLOT(96) VSLOT(97) VSLOT(98) VSLOT(99)
    VSLOT(100) VSLOT(101) VSLOT(102) VSLOT(103) VSLOT(104) VSLOT(105) VSLOT(106) VSLOT(107) VSLOT(108) VSLOT(109)
    VSLOT(110) VSLOT(111) VSLOT(112) VSLOT(113) VSLOT(114) VSLOT(115) VSLOT(116) VSLOT(117) VSLOT(118) VSLOT(119)
    VSLOT(120) VSLOT(121) VSLOT(122) VSLOT(123) VSLOT(124) VSLOT(125) VSLOT(126) VSLOT(127) VSLOT(128) VSLOT(129)
    VSLOT(130) VSLOT(131) VSLOT(132) VSLOT(133) VSLOT(134) VSLOT(135) VSLOT(136) VSLOT(137) VSLOT(138) VSLOT(139)
    VSLOT(140) VSLOT(141) VSLOT(142) VSLOT(143) VSLOT(144) VSLOT(145) VSLOT(146) VSLOT(147) VSLOT(148) VSLOT(149)
    VSLOT(150) VSLOT(151) VSLOT(152) VSLOT(153) VSLOT(154) VSLOT(155) VSLOT(156) VSLOT(157) VSLOT(158) VSLOT(159)
    VSLOT(160)
    virtual const BSTSmartPointer<BipedAnim>& GetBiped(bool abFirstPerson) const;   // +0x508
    VSLOT(162) VSLOT(163) VSLOT(164) VSLOT(165) VSLOT(166) VSLOT(167) VSLOT(168) VSLOT(169)
    VSLOT(170) VSLOT(171) VSLOT(172) VSLOT(173) VSLOT(174) VSLOT(175) VSLOT(176) VSLOT(177) VSLOT(178) VSLOT(179)
    VSLOT(180) VSLOT(181) VSLOT(182) VSLOT(183) VSLOT(184) VSLOT(185) VSLOT(186) VSLOT(187) VSLOT(188) VSLOT(189)
    VSLOT(190) VSLOT(191)
    virtual bool QKnockStateBlocked(bool abCheck);   // +0x600 (stand-in name)

    uint8_t pad008[0x48 - 0x8];
};

class TESObjectREFR : public TESObjectREFRBase, public IAnimationGraphManagerHolder
{
public:
    uint8_t pad050[0xb8 - 0x50];
    TESObjectCELL* pParentCell;          // B8
    uint8_t pad0c0[0xf0 - 0xc0];
    LOADED_REF_DATA* pLoadedData;        // F0
    bool IsLoadedFlag0() const { if (pLoadedData) return (pLoadedData->ucFlags & 1) != 0; return false; }
    uint8_t pad0f8[0x100 - 0xf8];
    ExtraDataList* pExtraList;           // 100
    uint8_t pad108[0x110 - 0x108];
};


class Actor : public TESObjectREFR, public MagicTarget, public ActorState
{
public:
    NiAVObject* GetRoot3D() const;
    unsigned char GetMobilityCrippled() const;
    void UpdateWeaponState();

    uint8_t pad138[0x2d0 - 0x138];
    NiTFlags<unsigned int, Actor> m_uFlags;   // 2D0
};

class PlayerCharacter : public Actor
{
};

extern PlayerCharacter* TESObjectREFR_pPlayerRefr;   // PlayerCharacter singleton


extern PlayerCamera* BSTSingletonSDMBase_pinstanceS_PlayerCamera;   // PlayerCamera::pinstanceS


class AIProcess
{
public:
    void ClearKnockState(Actor& arActor, bool aQueryMobilityForKnockState);
    BSFaceGenAnimationData* GetFaceAnimationData(Actor& arActor);

    MiddleLowProcessData* pMiddleLow;                    // 00
    MiddleHighProcessData* pMiddleHigh;  // 08
};

// Uses __assume in BSTSmartPointerIntrusiveRefCount::Release (no null test before the delete, as in the game).
// src: PC_PDB_2019 0x140e743e0
void AIProcess::ClearKnockState(Actor& arActor, bool aQueryMobilityForKnockState)
{
    if (!pMiddleHigh || !arActor.GetKnockState() || arActor.m_uFlags.GetBit31())
        return;
    if (arActor.QKnockStateBlocked(true))
    {
        arActor.SetKnockState(KNOCK_STATE_NORMAL);
        return;
    }
    if (arActor.IsLoadedFlag0())
    {
        NiAVObject* pRoot = arActor.GetRoot3D();
        RagdollSystemUtils::RemoveRagdollFromWorldFunctor remRagdollFunc;
        {
            BSTSmartPointer<BSAnimationGraphManager> spManager;
            if (arActor.GetAnimationGraphManager(spManager))
                spManager->ForEachAnimationGraph(remRagdollFunc);
        }
        if (remRagdollFunc.bRemoved)
        {
            bhkWorld* pWorld = arActor.pParentCell ? arActor.pParentCell->GetHavokWorld() : 0;
            bhkWorldLock lock(pWorld, bhkWorldLock::kWrite);
            BSVisit_TraverseScenegraphNPCollision_lambda_2811bfb7(pRoot, ClearKnockStateVisitor());
        }
        else
        {
            RagdollSystemUtils::UpdateRagdollConstraints updateRagdollConstraintsFunc;
            BSTSmartPointer<BSAnimationGraphManager> spManager;
            if (arActor.GetAnimationGraphManager(spManager))
                spManager->ForEachAnimationGraph(updateRagdollConstraintsFunc);
        }
    }
    BSTSmartPointer<BipedAnim> spBiped(arActor.GetBiped(false));
    if (spBiped)
        spBiped->ClearDroppedWeapons();
    arActor.pExtraList->SetRagDollData(0);
    arActor.AddChange(4);
    BSFaceGenAnimationData* pFaceData = GetFaceAnimationData(arActor);
    if (pFaceData && pFaceData->bDead)
        pFaceData->SetDead(false, false);
    KNOCK_STATE_ENUM eKnockState;
    if (aQueryMobilityForKnockState && &arActor != TESObjectREFR_pPlayerRefr && arActor.GetMobilityCrippled() == 2)
        eKnockState = KNOCK_STATE_QUEUED;
    else
        eKnockState = KNOCK_STATE_NORMAL;
    arActor.SetKnockState(eKnockState);
    if (&arActor == TESObjectREFR_pPlayerRefr)
        BSTSingletonSDMBase_pinstanceS_PlayerCamera->StopBleedoutMode(true);
    if (arActor.GetWeaponState() == WEAPON_STATE_DRAWING)
        arActor.SetWeaponState(WEAPON_STATE_WANT_TO_DRAW);
    else if (arActor.GetWeaponState() == WEAPON_STATE_SHEATHING)
        arActor.SetWeaponState(WEAPON_STATE_WANT_TO_SHEATHE);
    arActor.UpdateWeaponState();
}
}   // namespace ns_AIProcess_ClearKnockState
#pragma pop_macro("VSLOT")

// @f4 0x140e74780  game/ai/AIProcess_MiddleHigh.cpp:1610
namespace ns_AIProcess_QueueBodyPartData {
enum IO_TASK_PRIORITY { IO_TASK_PRIORITY_DEFAULT = 3 };

extern char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(char *, unsigned *);
extern void *MemoryManager_Allocate(void *, size_t, unsigned, bool);

class QueuedFile {
public:
  QueuedFile(IO_TASK_PRIORITY, QueuedFile *, bool);
  virtual ~QueuedFile();
  static void *operator new(size_t size) throw() {
    if (MemoryManager_Instance_uiinitFence != 2)
      MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, size, 0, false);
  }
  void QueueMe();

  char queueState[0x28];
  volatile long refCount;
  char queueTail[0x2c];
};

struct BSTSmartPointerGamebryoRefCount;
template <class T, class Policy> class BSTSmartPointer {
public:
  BSTSmartPointer() : ptr(0) {}
  ~BSTSmartPointer() {
    T *p = ptr;
    if (p) {
      unsigned remaining = _InterlockedDecrement(&p->refCount);
      if (!remaining)
        delete p;
    }
  }
  BSTSmartPointer &operator=(T *file) {
    T *old = ptr;
    if (old != file) {
      if (file)
        _InterlockedIncrement(&file->refCount);
      ptr = file;
      if (old && !_InterlockedDecrement(&old->refCount))
        delete old;
    }
    return *this;
  }
  T *ptr;
};

template <class T> class BSAutoQueuedResourceCollection {
public:
  BSAutoQueuedResourceCollection(IO_TASK_PRIORITY aePriority, QueuedFile *apParent)
      : spCollection(), pParent(apParent), ePriority(aePriority) {}
  virtual ~BSAutoQueuedResourceCollection() {
    if (spCollection.ptr)
      spCollection.ptr->QueueMe();
  }
  BSTSmartPointer<T, BSTSmartPointerGamebryoRefCount> spCollection;
  QueuedFile *pParent;
  IO_TASK_PRIORITY ePriority;
};

namespace AnimationSystemUtils {
class TESModelAndAnimationHandles : public QueuedFile {};
} // namespace AnimationSystemUtils


class BGSPreloadable {
public:
  virtual ~BGSPreloadable();
  virtual unsigned GetFormComponentType() const;
  virtual void InitializeDataComponent();
  virtual void ClearDataComponent();
  virtual void InitComponent();
  virtual void Vf05();
  virtual void Vf06();
  virtual void QueueModelsImpl(BSAutoQueuedResourceCollection<AnimationSystemUtils::TESModelAndAnimationHandles> &arQueue,
                               IO_TASK_PRIORITY aePriority, QueuedFile *apParent,
                               const TBO_InstanceData *apInstanceData) const;
};

class BGSBodyPartData {
public:
  char formAndModel[0x50];
  BGSPreloadable preloadable;
};

class TESRace {
public:
  char raceData[0xb8];
  BGSPreloadable preloadable;
};

class TESObjectREFR {
public:
  bool GetEditorDead() const;
};

class Actor : public TESObjectREFR {
public:
  char actorData[0x418];
  TESRace *pRace;
  BGSBodyPartData *GetBodyPartData() const;
};

class MiddleHighProcessData {
public:
  char data[0x3f0];
  BSTSmartPointer<QueuedFile, BSTSmartPointerGamebryoRefCount> spBodyPartPreload;
};

class AIProcess {
public:
  MiddleLowProcessData* pMiddleLow;
  MiddleHighProcessData *pMiddleHigh;
  void QueueBodyPartData(const Actor &arActor, IO_TASK_PRIORITY aePriority);
};

// src: PC_PDB_2019 0x140e74780
void AIProcess::QueueBodyPartData(const Actor &arActor, IO_TASK_PRIORITY aePriority) {
  if (pMiddleHigh) {
    BGSBodyPartData *pBodyPartData = arActor.GetBodyPartData();
    if (pBodyPartData) {
      pMiddleHigh->spBodyPartPreload = new QueuedFile(aePriority, 0, true);
      BSAutoQueuedResourceCollection<AnimationSystemUtils::TESModelAndAnimationHandles> autoq(
          aePriority, pMiddleHigh->spBodyPartPreload.ptr);
      pBodyPartData->preloadable.QueueModelsImpl(autoq, aePriority, pMiddleHigh->spBodyPartPreload.ptr, 0);
      if (arActor.pRace)
        arActor.pRace->preloadable.QueueModelsImpl(autoq, aePriority, pMiddleHigh->spBodyPartPreload.ptr, 0);
    }
  } else {
    arActor.GetEditorDead();
  }
}
}   // namespace ns_AIProcess_QueueBodyPartData

// @f4 0x140e749c0  game/ai/AIProcess_MiddleHigh.cpp:4463
namespace ns_AIProcess_SetSitSleepState {
class Actor;
class BGSKeyword;
class BSAnimationGraphManager;
class RefrInteraction;
class SpellItem;
class TESBoundObject;
class TESObjectCELL;
class TESObjectREFR;
class bhkWorld;

namespace RagdollSystemUtils {
struct ResetRagdollFunctor {
    bool preserveVelocity;
};
struct SetPhysicsWorldFunctor {
    bhkWorld* world;
    bool addToWorld;
};
}


class TESFileArray;
class TESForm : public BaseFormComponent {
public:
    enum FormType { kSpell = 0x19, kActor = 0x41 };
    uint8_t GetFormType() const { return formType; }

private:
    const TESFileArray* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};

class BGSKeyword : public TESForm {};
class TESBoundObject : public TESForm {};
class SpellItem : public TESForm {};



template <class T> class NiPointer {
public:
    NiPointer() : pointer(0) {}
    explicit NiPointer(T* object) : pointer(object)
    {
        if (pointer)
            pointer->IncRefCount();
    }
    ~NiPointer()
    {
        if (pointer)
            pointer->DecRefCount();
    }
    T* get() const { return pointer; }
    T* operator->() const { return pointer; }

private:
    T* pointer;
};

class BSIntrusiveRefCounted {
public:
    long DecRefCount() const { return _InterlockedDecrement(&refCount); }

private:
    mutable volatile long refCount;
};

struct BSTSmartPointerIntrusiveRefCount {
    template <class T> static void Release(T* object)
    {
        if (object && object->DecRefCount() == 0)
            delete object;
    }
};

template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pointer(0) {}
    ~BSTSmartPointer()
    {
        RefCount::Release(pointer);
    }
    T* operator->() const { return pointer; }

private:
    T* pointer;
};

class BSAnimationGraphManager : public BSIntrusiveRefCounted {
public:
    virtual ~BSAnimationGraphManager();
    bool RemoveDependentManager(const BSTSmartPointer<BSAnimationGraphManager>&);
    template <class Functor> void ForEachAnimationGraph(Functor&);
};

class SyncQueueObj : public BSIntrusiveRefCounted {
public:
    virtual ~SyncQueueObj();
};

class RefrInteraction : public SyncQueueObj {
public:
    bool GetActor(NiPointer<Actor>&) const;
    bool GetTargetAsActor(NiPointer<Actor>&) const;
};

template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& other) : value(other.value) {}
    bool operator==(const BSUntypedPointerHandle& other) const { return value == other.value; }

private:
    uint32_t value;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {};
typedef BSPointerHandle<TESObjectREFR> ObjectRefHandle;

template <class T, class Manager = HandleManager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T>&, NiPointer<T>&);
};

extern "C" const ObjectRefHandle BSUntypedPointerHandle_21_5_hNull;
extern "C" bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const ObjectRefHandle*, NiPointer<TESObjectREFR>&);

class ObjectRefHandleSmartPointer : public NiPointer<TESObjectREFR> {
public:
    explicit ObjectRefHandleSmartPointer(const ObjectRefHandle& handle)
    {
        BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(&handle, *this);
    }
};

class TESFurniture : public TESBoundObject {
public:
    bool UsesAllMarkers() const { return (furnitureFlags & 0x01000000) != 0; }
    void HandleMultiActorFurniture(TESObjectREFR&, TESObjectREFR&, bool) const;

private:
    char furnitureData[0x17c - sizeof(TESBoundObject)];
    uint32_t furnitureFlags;

public:
    TESForm* interactionSpell;
};

struct BSActiveGraphIfInactiveEvent;
namespace BGSInventoryListEvent { struct Event; }

class IAnimationGraphManagerHolder {
public:
    bool GetAnimationGraphManager(BSTSmartPointer<BSAnimationGraphManager>& manager) const
    {
        return DoGetAnimationGraphManager(manager);
    }

protected:
    virtual ~IAnimationGraphManagerHolder();
    virtual bool NotifyAnimationGraphImpl(const BSFixedString&);
    virtual void EventSuccessfullyProcessed();
    virtual void UpdateAnimationGraph(float);
    virtual bool DoGetAnimationGraphManager(BSTSmartPointer<BSAnimationGraphManager>&) const;
};

class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword*, const TBO_InstanceData*) const;
};



class TESObjectREFR : public TESForm, public BSHandleRefObject,
    public BSTEventSink<BSActiveGraphIfInactiveEvent>, public BSTEventSink<BSAnimationGraphEvent>,
    public BSTEventSink<BGSInventoryListEvent::Event>, public IAnimationGraphManagerHolder,
    public IKeywordFormBase, public ActorValueOwner {
public:
    virtual NiAVObject* Get3D() const;
    ObjectRefHandle GetHandle();
    bool IsFurniture() const;
    bool AllMarkerUsersInteracting();
    bool HasExtraDataA9();
    bool GetInteraction(BSTSmartPointer<RefrInteraction>&) const;
    bool SetMarkerUsed(unsigned, Actor&, bool, bool);

    template <class T> T* As()
    {
        return GetFormType() == T::FORM_TYPE ? static_cast<T*>(this) : 0;
    }

    TESObjectCELL* GetParentCell() const { return pParentCell; }
    TESBoundObject* GetObjectReference() const { return objectReference; }
    ExtraDataList* GetExtraList() const { return spExtraList; }
    void SetRawScale(uint16_t scale) { refScale = scale; }

private:
    char referenceEvents[0x58];
    TESObjectCELL* pParentCell;
    char transform[0x20];
    TESBoundObject* objectReference;
    char referenceData[0x18];
    ExtraDataList* spExtraList;
    uint16_t refScale;
    char remainingReferenceData[6];
};

enum SIT_SLEEP_STATE {
    kNormal,
    kWantToSit,
    kWaitingForSitAnimation,
    kSitting,
    kWantToStand,
    kWantToSleep,
    kWaitingForSleepAnimation,
    kSleeping,
    kWantToWake
};


class ActorState {
public:
    SIT_SLEEP_STATE GetSitSleepState() const { return dispatch->getSitSleepState(this); }
    bool SetSitSleepState(SIT_SLEEP_STATE state) { return dispatch->setSitSleepState(this, state); }

private:
    struct VTable {
        const void* earlierMethods[35];
        bool (*setSitSleepState)(ActorState*, SIT_SLEEP_STATE);
        SIT_SLEEP_STATE (*getSitSleepState)(const ActorState*);
    };
    const VTable* dispatch;
    unsigned stateFlags[2];
};

class TESRace {
public:
    bool UsesBipedCollisionWithoutController() const { return ((raceFlags >> 18) & 1) != 0; }

private:
    char raceData[0x1a0];
    unsigned raceFlags;
};

enum COL_LAYER { kLayerBiped = 8, kLayerCharController = 30, kLayerBipedNoCC = 33 };
enum BIPED_PART { kNoBipedPart = 32 };

class CFilter {
public:
    unsigned GetLayer() const { return filterInfo & 0x7f; }
    unsigned GetGroup() const { return filterInfo >> 16; }
    void EnableCharacterCollision() { filterInfo &= ~(1u << 15); }
    unsigned GetFilterInfo() const { return filterInfo; }

private:
    unsigned filterInfo;
};

class bhkNPCollisionObject {
public:
    CFilter GetCollisionFilterInfo() const;
};

class bhkCharacterController : public bhkNPCollisionObject {
    char controllerData[0x328];

public:
    float fFallStartHeight;
};

class TESObjectCELL {
public:
    bhkWorld* GetHavokWorld();
};

class Actor : public TESObjectREFR, public MagicTarget, public ActorState {
public:
    enum { FORM_TYPE = kActor };
    bool IsMount() const { return ((uiFlags >> 1) & 1) != 0; }
    void UseGraphTransform() { uiFlags |= 0x100; }
    void HideShield(bool);
    void ApplySpell(SpellItem*, Actor*, TESBoundObject*);
    void StartFurnitureScaleAnim(float);
    bool ShouldBeRagdolled() const;
    CFilter GetCollisionFilter() const;
    TESRace* GetRace() const { return pRace; }

private:
    char actorData[0x418 - 0x138];
    TESRace* pRace;
    char raceAndActorFlags[0x43c - 0x420];
    unsigned uiFlags;
};

extern "C" void Actor_SetMountDismount(Actor* actor, bool isMounting);

class PlayerCharacter : public Actor {
public:
    bool AllowsFurnitureEvents() const { return (furnitureEventFlags & 2) != 0; }

private:
    char playerData[0xdfe - 0x440];
    uint8_t furnitureEventFlags;
};

extern "C" Actor* TESObjectREFR_pPlayerRefr;
extern "C" PlayerCharacter* pPlayer_2;
extern "C" bool bhkWorld_bAddBipedWhenKeyframed;

namespace TESFurnitureEvent {
enum FurnitureEventType { kEnter, kExit };
}

namespace TESObjectREFR_Events {
void SendFurniture(const NiPointer<TESObjectREFR>&, const NiPointer<TESObjectREFR>&,
                   TESFurnitureEvent::FurnitureEventType);
void SendExitFurniture(const NiPointer<TESObjectREFR>&, const NiPointer<TESObjectREFR>&);
void SendActivate(const NiPointer<TESObjectREFR>&, const NiPointer<TESObjectREFR>&);
}

namespace ActorSounds {
void UpdateAwakeSound(Actor&);
}

class BGSDefaultObjectManager;

class BGSDefaultObjectManager : public BSTSingletonImplicit<BGSDefaultObjectManager> {
public:
    const BGSKeyword* GetFurnitureScaleKeyword() const
    {
        return static_cast<const BGSKeyword*>(QInstance().objects[0x8a8 / sizeof(TESForm*)]);
    }

private:
    TESForm* objects[0x8a8 / sizeof(TESForm*) + 1];
};

class TaskQueueInterface {
public:
    void QueueHavokCollisionFilterChange(bhkNPCollisionObject*, unsigned);
    void QueueHavokRemove(NiAVObject* __restrict);
    void QueueHavokCollisionLayerGroupChange(NiAVObject* __restrict, COL_LAYER, unsigned);
    void QueueHavokAdd(NiAVObject* __restrict, bhkWorld*, unsigned, BIPED_PART);
};
extern "C" TaskQueueInterface* TaskQueueInterface_pInstance;

extern "C" RagdollFurnitureModifier* BSTSingletonSDMBase_pinstanceS_RagdollFurnitureModifier;

extern "C" float fFurnitureAnimationStartTimeout_uValue_str;
extern "C" float fFurnitureAnimationTimeout_uValue_str;

struct MiddleHighProcessData {
    char beforeFurnitureHandles[0x3a4];
    ObjectRefHandle reservedFurniture;
    ObjectRefHandle occupiedFurniture;
    char beforeCharacterController[0x3e0 - 0x3ac];
    bhkCharacterController* characterController;
    char beforeFurnitureTimers[0x440 - 0x3e8];
    float furnitureTimer;
    char beforeSleepTimer[0x450 - 0x444];
    float sleepTimer;
    char beforeFurnitureMarkers[0x478 - 0x454];
    unsigned reservedFurnitureMarker;
    unsigned occupiedFurnitureMarker;
};

class AIProcess {
public:
    void SetSitSleepState(Actor* actor, SIT_SLEEP_STATE state);
    void SetupAnimationForSitSleep(Actor&, TESObjectREFR*);
    void SetupCharacterControllerForSitSleep(Actor&, TESObjectREFR*, unsigned);
    void ClearFurniture(Actor&, SIT_SLEEP_STATE);
    void ClearOccupiedFurniture(Actor&, SIT_SLEEP_STATE);

private:
    ObjectRefHandle GetFurnitureHandle() const
    {
        return pMiddleHigh ? pMiddleHigh->reservedFurniture : BSUntypedPointerHandle_21_5_hNull;
    }
    ObjectRefHandle GetOccupiedFurnitureHandle() const
    {
        return pMiddleHigh ? pMiddleHigh->occupiedFurniture : BSUntypedPointerHandle_21_5_hNull;
    }

    MiddleLowProcessData* pMiddleLow;
    MiddleHighProcessData* pMiddleHigh;
};

// src: PC_PDB_2019 0x140e749c0
void AIProcess::SetSitSleepState(Actor* actor, SIT_SLEEP_STATE state)
{
    if (!pMiddleHigh || !actor)
        return;

    const SIT_SLEEP_STATE oldState = actor->GetSitSleepState();
    const bool wasOccupied = oldState == kSitting || oldState == kSleeping;
    const bool nowOccupied = state == kSitting || state == kSleeping;
    if ((state == kWantToSit || state == kWantToSleep || (oldState == kNormal && nowOccupied)) && pMiddleHigh) {
        pMiddleHigh->occupiedFurniture = pMiddleHigh->reservedFurniture;
        pMiddleHigh->occupiedFurnitureMarker = pMiddleHigh->reservedFurnitureMarker;
    }

    NiPointer<TESObjectREFR> furniture;
    BSPointerHandleManagerInterface<TESObjectREFR>::GetSmartPointer(pMiddleHigh->occupiedFurniture, furniture);
    const unsigned marker = pMiddleHigh->occupiedFurnitureMarker;
    const bool isMount = (furniture.get() && furniture->As<Actor>()) ? furniture->As<Actor>()->IsMount() : false;
    TESFurniture* furnitureBase = furniture.get() && furniture->IsFurniture()
        ? static_cast<TESFurniture*>(furniture->GetObjectReference()) : 0;
    const bool wasFull = furnitureBase && furnitureBase->UsesAllMarkers() && furniture->AllMarkerUsersInteracting();
    NiAVObject* actor3D = actor->TESObjectREFR::Get3D();
    if (actor3D && actor != TESObjectREFR_pPlayerRefr && nowOccupied && !wasOccupied && furniture.get() && !isMount)
        furniture->SetMarkerUsed(marker, *actor, true, true);

    if (state != oldState) {
        switch (state) {
        case kWantToSit:
        case kWantToSleep:
            pMiddleHigh->furnitureTimer = fFurnitureAnimationStartTimeout_uValue_str;
            break;
        case kWaitingForSitAnimation:
        case kWantToStand:
        case kWaitingForSleepAnimation:
        case kWantToWake:
            pMiddleHigh->furnitureTimer = fFurnitureAnimationTimeout_uValue_str;
            break;
        case kSleeping:
            if (pMiddleHigh)
                pMiddleHigh->sleepTimer = 5.0f;
            // Fall through to the effects common to sitting and sleeping.
        case kSitting:
            actor->HideShield(true);
            if (furniture.get() && !isMount) {
                ObjectRefHandleSmartPointer actorRef(actor->GetHandle());
                TESObjectREFR_Events::SendFurniture(actorRef, furniture, TESFurnitureEvent::kEnter);
            }
            if (furnitureBase && furnitureBase->interactionSpell && furnitureBase->interactionSpell->GetFormType() == TESForm::kSpell) {
                SpellItem* spell = static_cast<SpellItem*>(furnitureBase->interactionSpell);
                actor->ApplySpell(spell, actor, furnitureBase);
            }
            pMiddleHigh->furnitureTimer = 0.0f;
            break;
        case kNormal:
            if (furniture.get()) {
                ObjectRefHandleSmartPointer actorRef(actor->GetHandle());
                TESObjectREFR_Events::SendFurniture(actorRef, furniture, TESFurnitureEvent::kExit);
            }
            actor->HideShield(false);
            if (furniture.get()) {
                const BGSKeyword* scaleKeyword = BGSDefaultObjectManager::QInstance().GetFurnitureScaleKeyword();
                if (furniture->HasKeyword(scaleKeyword, 0)) {
                    actor->StartFurnitureScaleAnim(actor->GetExtraList()->GetCached3DScale());
                    const float percent = actor->GetExtraList()->GetCachedRefScale() * 100.0f;
                    const int whole = static_cast<int>(percent);
                    actor->SetRawScale(static_cast<uint16_t>(whole + (percent - static_cast<float>(whole) >= 0.5f)));
                    actor->GetExtraList()->SetCachedScale(0.0f, 0.0f);
                }
            }
            pMiddleHigh->furnitureTimer = 0.0f;
            break;
        default:
            break;
        }

        if (state == kWantToSit || state == kWantToSleep || (oldState == kNormal && nowOccupied))
            SetupAnimationForSitSleep(*actor, furniture.get());

        if (!isMount && state == kNormal) {
            BSTSmartPointer<BSAnimationGraphManager> furnitureManager;
            BSTSmartPointer<BSAnimationGraphManager> actorManager;
            if (furniture.get() && furniture->GetAnimationGraphManager(furnitureManager) && actor->GetAnimationGraphManager(actorManager))
                actorManager->RemoveDependentManager(furnitureManager);
        }

        BSTSmartPointer<RefrInteraction> interaction;
        if (actor->HasExtraDataA9() && (state == kNormal || state == kSitting) && actor->GetInteraction(interaction)) {
            NiPointer<Actor> interactingActor;
            NiPointer<Actor> targetActor;
            if (interaction->GetActor(interactingActor) && interaction->GetTargetAsActor(targetActor)) {
                Actor_SetMountDismount(interactingActor.get(), false);
                Actor_SetMountDismount(targetActor.get(), false);
            }
        }
        if (oldState == kSleeping)
            actor->UseGraphTransform();
    }

    bhkCharacterController* controller = pMiddleHigh->characterController;
    if (controller) {
        bhkWorld* world = actor->GetParentCell() ? actor->GetParentCell()->GetHavokWorld() : 0;
        if (state == kWantToSit || state == kWantToSleep) {
            SetupCharacterControllerForSitSleep(*actor, furniture.get(), marker);
        } else if (state == kNormal && oldState != state) {
            CFilter filter = controller->GetCollisionFilterInfo();
            if (filter.GetLayer() == kLayerCharController)
                filter.EnableCharacterCollision();
            TaskQueueInterface_pInstance->QueueHavokCollisionFilterChange(controller, filter.GetFilterInfo());
            if (actor3D)
                BSTSingletonSDMBase_pinstanceS_RagdollFurnitureModifier->SetRagdollInFurnitureForScene(*actor3D, false);
            if (!actor->ShouldBeRagdolled()) {
                controller->fFallStartHeight = 0.0f;
                const COL_LAYER layer = actor->GetRace() && actor->GetRace()->UsesBipedCollisionWithoutController()
                    ? kLayerBipedNoCC : kLayerBiped;
                if (!bhkWorld_bAddBipedWhenKeyframed && layer != kLayerBipedNoCC)
                    TaskQueueInterface_pInstance->QueueHavokRemove(actor3D);
                TaskQueueInterface_pInstance->QueueHavokCollisionLayerGroupChange(actor3D, layer, actor->GetCollisionFilter().GetGroup());
                if (layer == kLayerBipedNoCC)
                    TaskQueueInterface_pInstance->QueueHavokAdd(actor3D, world, 0, kNoBipedPart);
                RagdollSystemUtils::ResetRagdollFunctor resetRagdoll = { false };
                BSTSmartPointer<BSAnimationGraphManager> animationManager;
                if (actor->GetAnimationGraphManager(animationManager))
                    animationManager->ForEachAnimationGraph(resetRagdoll);
            }
            RagdollSystemUtils::SetPhysicsWorldFunctor setPhysicsWorld = { world, false };
            BSTSmartPointer<BSAnimationGraphManager> animationManager;
            if (actor->GetAnimationGraphManager(animationManager))
                animationManager->ForEachAnimationGraph(setPhysicsWorld);
        }
    }

    actor->ActorState::SetSitSleepState(state);
    if (state == kNormal && oldState != kNormal) {
        if (GetOccupiedFurnitureHandle() == GetFurnitureHandle())
            ClearFurniture(*actor, kNormal);
        ClearOccupiedFurniture(*actor, kNormal);
    }
    ActorSounds::UpdateAwakeSound(*actor);

    const bool exitingFurniture = wasOccupied && !nowOccupied;
    if (furniture.get() && ((oldState == kNormal && state != kNormal) || exitingFurniture)) {
        if (actor != TESObjectREFR_pPlayerRefr || pPlayer_2->AllowsFurnitureEvents()) {
            if (exitingFurniture)
                TESObjectREFR_Events::SendExitFurniture(furniture, NiPointer<TESObjectREFR>(actor));
            else
                TESObjectREFR_Events::SendActivate(furniture, NiPointer<TESObjectREFR>(actor));
        }
    }

    if (!((nowOccupied && !wasOccupied) || (!nowOccupied && wasOccupied)))
        return;
    const bool entering = nowOccupied && !wasOccupied;
    if (furnitureBase && furnitureBase->UsesAllMarkers() &&
        ((entering && furniture->AllMarkerUsersInteracting()) || (wasFull && !entering)))
        furnitureBase->HandleMultiActorFurniture(*furniture.get(), *actor, entering);
}
}   // namespace ns_AIProcess_SetSitSleepState

// @f4 0x140e753d0  game/ai/AIProcess_MiddleHigh.cpp:4729
namespace ns_AIProcess_GetIsFurnitureForSleeping {
template <int INDEX_BITS, int AGE_SHIFT>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : m_uiHandle(arHandle.m_uiHandle) {}

    bool operator!=(const BSUntypedPointerHandle& arHandle) const { return m_uiHandle != arHandle.m_uiHandle; }

    uint32_t m_uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
};

class TESObjectREFR;
typedef BSPointerHandle<TESObjectREFR> ObjectRefHandle;

// The null handle (bss).
extern const ObjectRefHandle BSUntypedPointerHandle_21_5_hNull;




template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    // Declared noalias: the game's callers treat this call as keeping no pointer to its arguments (the smart pointer
    // stays in a register across later calls instead of being re-read from the stack); noalias makes callers here
    // assume the same.
    __declspec(noalias) static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& arsmartPointerOut);
};

enum ENUM_FORM_ID {
    FORM_TYPE_ACHR = 0x41
};

class TESFileArray;
class TESForm {
public:
    virtual ~TESForm();

    ENUM_FORM_ID GetFormType() const { return static_cast<ENUM_FORM_ID>(cFormType); }

    TESFileArray* pUnknown08;
    uint32_t iFormFlags;                  // +0x10
    uint32_t iFormID;                     // +0x14
    uint16_t sInGameFormFlags;            // +0x18
    uint8_t cFormType;                    // +0x1a
};

class TESBoundObject : public TESForm {
};

class TESFurniture : public TESBoundObject {
public:
    bool CanSleepOn();
};

class TESObjectCELL;
class LOADED_REF_DATA;
class BGSInventoryList;
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    bool IsFurniture() const;
    TESBoundObject* GetObjectReference() const { return pObjectReference; }

    void* pUnknown030;
    void* pUnknown038;
    void* pUnknown040;
    void* pUnknown048;
    void* pUnknown050;
    void* pUnknown058;
    void* pUnknown060;
    void* pUnknown068;
    void* pUnknown070;
    void* pUnknown078;
    void* pUnknown080;
    void* pUnknown088;
    void* pUnknown090;
    void* pUnknown098;
    void* pUnknown0A0;
    void* pUnknown0A8;
    void* pUnknown0B0;
    TESObjectCELL* pUnknown0B8;
    float Angle[4];                       // +0xc0, data.Angle (NiPoint3A)
    float Location[4];                    // +0xd0, data.Location (NiPoint3A)
    TESBoundObject* pObjectReference;     // +0xe0, data.pObjectReference
    void* pUnknown0E8;
    LOADED_REF_DATA* pUnknown0F0;
    BGSInventoryList* pUnknown0F8;
    ExtraDataList* pUnknown100;
    void* pUnknown108;
};

struct UnknownBlock100 {
    void* pUnknown00;
    void* pUnknown08;
    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
    void* pUnknown28;
    void* pUnknown30;
    void* pUnknown38;
    void* pUnknown40;
    void* pUnknown48;
    void* pUnknown50;
    void* pUnknown58;
    void* pUnknown60;
    void* pUnknown68;
    void* pUnknown70;
    void* pUnknown78;
    void* pUnknown80;
    void* pUnknown88;
    void* pUnknown90;
    void* pUnknown98;
    void* pUnknownA0;
    void* pUnknownA8;
    void* pUnknownB0;
    void* pUnknownB8;
    void* pUnknownC0;
    void* pUnknownC8;
    void* pUnknownD0;
    void* pUnknownD8;
    void* pUnknownE0;
    void* pUnknownE8;
    void* pUnknownF0;
    void* pUnknownF8;
};

class TESRace;
class Perks;
class Actor : public TESObjectREFR {
public:
    bool IsAMount() const { return (uiFlags & 2) != 0; }

    UnknownBlock100 Unknown110[3];
    TESForm* pUnknown410;
    TESRace* pUnknown418;
    Perks* pUnknown420;
    BipedAnim* pUnknown428;
    uint32_t AddingToOrRemovingFromScene;    // +0x430
    uint32_t uiUnknown434;
    uint32_t uiUnknown438;
    uint32_t uiFlags;                        // +0x43c
};

// Reference cast by form type (null when the reference is not an actor).
inline Actor* AsActor(TESObjectREFR* pRef)
{
    return pRef->GetFormType() == FORM_TYPE_ACHR ? static_cast<Actor*>(pRef) : nullptr;
}

class IAnimationStanceData;
class MiddleHighProcessData {
public:
    UnknownBlock100 Unknown000[3];
    void* pUnknown300;
    void* pUnknown308;
    void* pUnknown310;
    void* pUnknown318;
    void* pUnknown320;
    void* pUnknown328;
    void* pUnknown330;
    void* pUnknown338;
    void* pUnknown340;
    void* pUnknown348;
    IAnimationStanceData* pUnknown350;
    void* pUnknown358;
    void* pUnknown360;
    void* pUnknown368;
    void* pUnknown370;
    void* pUnknown378;
    void* pUnknown380;
    void* pUnknown388;
    void* pUnknown390;
    void* pUnknown398;
    uint32_t uiUnknown3A0;
    ObjectRefHandle hCurrentFurniture;    // +0x3a4
    ObjectRefHandle hOccupiedFurniture;   // +0x3a8
};

class MiddleLowProcessData;
class AIProcess {
public:
    bool GetIsFurnitureForSleeping(bool bCheckOccupied) const;

    ObjectRefHandle GetOccupiedFurniture() const { return pMiddleHigh ? pMiddleHigh->hOccupiedFurniture : BSUntypedPointerHandle_21_5_hNull; }
    ObjectRefHandle GetCurrentFurniture() const { return pMiddleHigh ? pMiddleHigh->hCurrentFurniture : BSUntypedPointerHandle_21_5_hNull; }

    MiddleLowProcessData* pMiddleLow;                     // +0x00
    MiddleHighProcessData* pMiddleHigh;   // +0x08
};

// src: PC_PDB_2019 0x140e753d0
bool AIProcess::GetIsFurnitureForSleeping(bool bCheckOccupied) const
{
    ObjectRefHandle furnHandle = bCheckOccupied ? GetOccupiedFurniture() : GetCurrentFurniture();
    const bool bHasFurniture = furnHandle != BSUntypedPointerHandle_21_5_hNull;
    NiPointer<TESObjectREFR> spfurn;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(furnHandle, spfurn);
    TESFurniture* pFurniture = (spfurn && spfurn->IsFurniture()) ? static_cast<TESFurniture*>(spfurn->GetObjectReference()) : nullptr;
    return (pFurniture && pFurniture->CanSleepOn()) ||
           (!pFurniture && bHasFurniture && !(spfurn && AsActor(spfurn) && AsActor(spfurn)->IsAMount()));
}
}   // namespace ns_AIProcess_GetIsFurnitureForSleeping

// @f4 0x140e754f0  game/ai/AIProcess_MiddleHigh.cpp:4743
namespace ns_AIProcess_GetIsFurnitureForSitting {
template <int INDEX_BITS, int AGE_SHIFT>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : m_uiHandle(arHandle.m_uiHandle) {}

    bool operator!=(const BSUntypedPointerHandle& arHandle) const { return m_uiHandle != arHandle.m_uiHandle; }

    uint32_t m_uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
};

class TESObjectREFR;
typedef BSPointerHandle<TESObjectREFR> ObjectRefHandle;

// The null handle (bss).
extern const ObjectRefHandle BSUntypedPointerHandle_21_5_hNull;




template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    // Declared noalias: the game's callers treat this call as keeping no pointer to its arguments (the smart pointer
    // stays in a register across later calls instead of being re-read from the stack); noalias makes callers here
    // assume the same.
    __declspec(noalias) static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& arsmartPointerOut);
};


class TESBoundObject : public TESForm {
};

class TESFurniture : public TESBoundObject {
public:
    bool CanSitOn();
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    bool IsFurniture() const;
    TESBoundObject* GetObjectReference() const { return pObjectReference; }

    void* pUnknown030;
    void* pUnknown038;
    void* pUnknown040;
    void* pUnknown048;
    void* pUnknown050;
    void* pUnknown058;
    void* pUnknown060;
    void* pUnknown068;
    void* pUnknown070;
    void* pUnknown078;
    void* pUnknown080;
    void* pUnknown088;
    void* pUnknown090;
    void* pUnknown098;
    void* pUnknown0A0;
    void* pUnknown0A8;
    void* pUnknown0B0;
    TESObjectCELL* pUnknown0B8;
    float Angle[4];                       // +0xc0, data.Angle (NiPoint3A)
    float Location[4];                    // +0xd0, data.Location (NiPoint3A)
    TESBoundObject* pObjectReference;     // +0xe0, data.pObjectReference
};

struct UnknownBlock100 {
    void* pUnknown00;
    void* pUnknown08;
    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
    void* pUnknown28;
    void* pUnknown30;
    void* pUnknown38;
    void* pUnknown40;
    void* pUnknown48;
    void* pUnknown50;
    void* pUnknown58;
    void* pUnknown60;
    void* pUnknown68;
    void* pUnknown70;
    void* pUnknown78;
    void* pUnknown80;
    void* pUnknown88;
    void* pUnknown90;
    void* pUnknown98;
    void* pUnknownA0;
    void* pUnknownA8;
    void* pUnknownB0;
    void* pUnknownB8;
    void* pUnknownC0;
    void* pUnknownC8;
    void* pUnknownD0;
    void* pUnknownD8;
    void* pUnknownE0;
    void* pUnknownE8;
    void* pUnknownF0;
    void* pUnknownF8;
};

class MiddleHighProcessData {
public:
    UnknownBlock100 Unknown000[3];
    void* pUnknown300;
    void* pUnknown308;
    void* pUnknown310;
    void* pUnknown318;
    void* pUnknown320;
    void* pUnknown328;
    void* pUnknown330;
    void* pUnknown338;
    void* pUnknown340;
    void* pUnknown348;
    IAnimationStanceData* pUnknown350;
    void* pUnknown358;
    void* pUnknown360;
    void* pUnknown368;
    void* pUnknown370;
    void* pUnknown378;
    void* pUnknown380;
    void* pUnknown388;
    void* pUnknown390;
    void* pUnknown398;
    uint32_t uiUnknown3A0;
    ObjectRefHandle hCurrentFurniture;    // +0x3a4
    ObjectRefHandle hOccupiedFurniture;   // +0x3a8
};

class AIProcess {
public:
    bool GetIsFurnitureForSitting(bool bCheckOccupied) const;

    ObjectRefHandle GetOccupiedFurniture() const { return pMiddleHigh ? pMiddleHigh->hOccupiedFurniture : BSUntypedPointerHandle_21_5_hNull; }
    ObjectRefHandle GetCurrentFurniture() const { return pMiddleHigh ? pMiddleHigh->hCurrentFurniture : BSUntypedPointerHandle_21_5_hNull; }

    MiddleLowProcessData* pMiddleLow;                     // +0x00
    MiddleHighProcessData* pMiddleHigh;   // +0x08
};

// src: PC_PDB_2019 0x140e754f0
bool AIProcess::GetIsFurnitureForSitting(bool bCheckOccupied) const
{
    ObjectRefHandle furnHandle = bCheckOccupied ? GetOccupiedFurniture() : GetCurrentFurniture();
    const bool bHasFurniture = furnHandle != BSUntypedPointerHandle_21_5_hNull;
    NiPointer<TESObjectREFR> spfurn;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(furnHandle, spfurn);
    TESFurniture* pFurniture = (spfurn && spfurn->IsFurniture()) ? static_cast<TESFurniture*>(spfurn->GetObjectReference()) : nullptr;
    return (pFurniture && pFurniture->CanSitOn()) || (!pFurniture && bHasFurniture);
}
}   // namespace ns_AIProcess_GetIsFurnitureForSitting

// @f4 0x140e75ff0  game/ai/AIProcess_MiddleHigh.cpp:5074
namespace ns_AIProcess_IsInCombatFurniture {
// src: PC_PDB_2019 TESFurniture
class TESFurniture {
public:
    // src: PC_PDB_2019 0x140315370
    static bool CanUseForCombat(const TESObjectREFR& arRef);
};


// A smart pointer that holds a reference.  src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(nullptr) {}
    NiPointer(const NiPointer& aRhs) : m_pObject(aRhs.m_pObject)
    {
        if (m_pObject) {
            m_pObject->IncRefCount();
        }
    }
    ~NiPointer()
    {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject) {
            if (apObject) {
                apObject->IncRefCount();
            }
            m_pObject = apObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// A handle: 21 bits of entry index, then 5 bits of age.  src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int I, int J>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aRhs) : iBits(aRhs.iBits) {}

    unsigned int iBits;
};


// The table of objects that handles point at.  src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >
template <class Handle>
class BSPointerHandleManager {
public:
    // src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::Entry
    struct Entry {
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};


// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries.  src: PC_PDB_2019 (static member)
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// Turns handles into objects.  src: PC_PDB_2019 BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};

// Points the smart pointer at the handle's object; clears a stale handle and the pointer.
// src: PC_PDB_2019 0x14000ab60
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = rEntry.spPointer.m_pObject;
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
            aHandle.iBits = 0;
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

// Points the smart pointer at the handle's object, or at nothing when the handle is null or stale.
// src: PC_PDB_2019 0x14000ac90
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

// A smart pointer filled from a handle.  src: PC_PDB_2019 BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR,HandleManager> >
template <class Interface>
class BSPointerHandleSmartPointer;

template <class T, class Manager>
class BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<T, Manager> > : public NiPointer<T> {
public:
    explicit BSPointerHandleSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& ahHandle)
    {
        BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(ahHandle, *this);
    }
};

// The null handle, returned when there is no process data.  Read by AIProcess::GetOccupiedFurniture (PC_PDB_2019 0x140e753a0).
extern "C" const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > BSUntypedPointerHandle_21_5_hNull;

// Process data of actors in the middle-high and high process levels.  src: PC_PDB_2019 MiddleHighProcessData
struct MiddleHighProcessData {
    // Fields before 0x3a0 are not used here.
    uint64_t unk000;
    uint64_t InventoryEventSource_pSinksA_pBuffer;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t InventoryEventSource_pPendingRegistersA_pBuffer;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t InventoryEventSource_pPendingUnregistersA_pBuffer;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t spPoseBound_m_pObject;
    uint64_t unk060;
    uint64_t RunOncePackage_pPackage;
    uint64_t RunOncePackage_pData;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t DeadDetectList_pBuffer;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t RefListChairBed_m_item;
    uint64_t RefListChairBed_m_pkNext;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t unk0F8;
    uint64_t spAnimResponse_pPtr;
    uint64_t CommandedActorsA_pBuffer;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t pWeaponBone;
    uint64_t pHeadNode;
    uint64_t pTorsoNode;
    uint64_t pFaceTargetSourceNode;
    uint64_t pFaceNodeSkinned;
    uint64_t pLightingProperty_m_pObject;
    uint64_t pListItemstoEquipUnequip;
    uint64_t pLastHitData;
    uint64_t pHeadDeferredHideLimb;
    uint64_t ActiveEffects_DataA_pBuffer;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t spAnimationGraphManager_pPtr;
    uint64_t pAnimationVariableCache;
    uint64_t SubGraphIdleManagerRootA_pBuffer;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t EquippedItems_pBuffer;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t ClothExtraDataCacheA_pBuffer;
    uint64_t unk2A8;
    uint64_t unk2B0;
    uint64_t SubGraphHandleA_pBuffer;
    uint64_t unk2C0;
    uint64_t unk2C8;
    uint64_t unk2D0;
    uint64_t unk2D8;
    uint64_t unk2E0;
    uint64_t unk2E8;
    uint64_t unk2F0;
    uint64_t unk2F8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    uint64_t unk328;
    uint64_t unk330;
    uint64_t unk338;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t spStanceData_pPtr;
    uint64_t NodeLocationArray_pBuffer;
    uint64_t unk360;
    uint64_t unk368;
    uint64_t unk370;
    uint64_t unk378;
    uint64_t unk380;
    uint64_t unk388;
    uint64_t unk390;
    uint64_t unk398;
    float fHeadHeightOffset;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hCurrentFurniture;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hOccupiedFurniture;
};


// The process data of an actor.  src: PC_PDB_2019 AIProcess
class AIProcess {
public:
    // src: PC_PDB_2019 0x140e753a0
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetOccupiedFurniture() const
    {
        return pMiddleHigh ? pMiddleHigh->hOccupiedFurniture : BSUntypedPointerHandle_21_5_hNull;
    }

    bool IsInCombatFurniture() const;

    MiddleLowProcessData* pMiddleLow;
    MiddleHighProcessData* pMiddleHigh;
};

// Whether the actor sits in furniture it can use in combat.
// src: PC_PDB_2019 0x140e75ff0
bool AIProcess::IsInCombatFurniture() const
{
    BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spfurniture(GetOccupiedFurniture());
    return spfurniture && TESFurniture::CanUseForCombat(*spfurniture);
}
}   // namespace ns_AIProcess_IsInCombatFurniture

// @f4 0x140e76110  game/ai/AIProcess_MiddleHigh.cpp:5135
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_AIProcess_CalculateMountPosition {
// src: PC_PDB_2019 0x140e76110 (function name, parameter and the locals)
// src: PDB 1.10.155 (class, struct, member, method, enumeration, virtual slot and parameter names and layouts of the stand-in types; untouched ranges are gaps named by their offset)
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

class TESPackage;
class TESObjectCELL;
class TESWorldSpace;
class Actor;
class AIProcess;
class TESRace;
class NiAVObject;
class NiNode;
class bhkCharacterController;
struct PACKAGE_DATA;
class TESPackageData;
template <class T, int I> class BSTSmallArray;

// src: PDB 1.10.155 (enumeration)
enum SEX
{
    SEX_NONE = -1,
    SEX_MALE = 0,
    SEX_FEMALE = 1,
    SEX_COUNT = 2
};


// src: PDB 1.10.155 (the enumerator used here)
enum PTYPE
{
    PTYPE_FOLLOW = 1
};


// src: PDB 1.10.155 (Acquire and Release with their parameters)
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static T* Acquire(T* apPtr)
    {
        if (apPtr) static_cast<BSIntrusiveRefCounted*>(static_cast<T*>(apPtr))->IncRef();
        return apPtr;
    }

    static void Release(T* apPtr)
    {
        if (apPtr && static_cast<BSIntrusiveRefCounted*>(static_cast<T*>(apPtr))->DecRef() == 0)
            delete apPtr;
    }
};

// src: PDB 1.10.155 (member, the constructors, the destructor and the assignment)
template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& arspOther) : pPtr(arspOther.pPtr) { RefCountPolicy<T>::Acquire(arspOther.pPtr); }
    ~BSTSmartPointer() { RefCountPolicy<T>::Release(pPtr); }

    const BSTSmartPointer& operator=(const BSTSmartPointer& arspOther)
    {
        if (arspOther.pPtr != pPtr)
        {
            T* pOldPtr = pPtr;
            pPtr = arspOther.pPtr;
            RefCountPolicy<T>::Acquire(pPtr);
            RefCountPolicy<T>::Release(pOldPtr);
        }
        return *this;
    }

    T* pPtr;
};

class TBO_InstanceData;

// src: PDB 1.10.155 (base, virtual slots 0 to 18, the size)
class TBO_InstanceData : public BSIntrusiveRefCounted
{
public:
    virtual ~TBO_InstanceData();
    virtual void GetKeywordData();
    virtual void DeleteKeywordData();
    virtual void CreateKeywordData();
    virtual void GetBlockBashData();
    virtual void DeleteBlockBashData();
    virtual void CreateBlockBashData();
    virtual void GetEnchantmentArray();
    virtual void DeleteEnchantmentArray();
    virtual void CreateEnchantmentArray();
    virtual void GetMaterialSwapArray();
    virtual void DeleteMaterialSwapArray();
    virtual void CreateMaterialSwapArray();
    virtual void GetWeight();
    virtual void GetValue();
    virtual void GetHealth();
    virtual void GetColorRemappingIndex();
    virtual void PostAttach3D();
    virtual void PostApplyMods();

    unsigned char unknown00c[0x4];
};

// src: PDB 1.10.155 (class, base, virtual slots 0 to 73, members, GetFormType and its return, the size, 0x20)
class TESForm
{
public:
    virtual ~TESForm();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void unknown28();
    virtual void unknown30();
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
    virtual bool IsHeadingMarker() const;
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
    virtual void unknown190();
    virtual void unknown198();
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

    ENUM_FORM_ID GetFormType() const { return static_cast<ENUM_FORM_ID>(cFormType); }

    unsigned char GetKeywordData[0x8];
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
    unsigned char unknown01b[0x5];
};

// src: PDB 1.10.155 (base, the size, 0x68)
class TESBoundObject : public TESForm
{
public:
    unsigned char GetBlockBashData[0x48];
};

// src: PDB 1.10.155 (the class, the size, 0xe8)
class TESObjectSTAT : public TESBoundObject
{
public:
    unsigned char GetWeight[0x80];
};

// src: PC_PDB_2019 (NiPoint3A, 16 bytes). A private stand-in: the shared header's class is not 16-byte aligned, and this
// function's point locals sit on 16-byte boundaries and are read with aligned moves. The member bodies are the shared
// header's (each the body of its kept copy); the addition has no kept copy; it loads both
// operands (with the subtraction's form the compiler folds the left operand into the add, which the game does not).
class __declspec(align(16)) NiPoint3A : public NiPoint3
{
public:
    NiPoint3A() {}
    NiPoint3A(const NiPoint3& pt) { x = pt.x; y = pt.y; z = pt.z; }                                    // proven body, kept copy 0x14000a1b0
    NiPoint3A(const __m128& kV) { *reinterpret_cast<__m128*>(this) = kV; }                             // proven body, kept copy 0x14000a190
    operator __m128() const { return *reinterpret_cast<const __m128*>(this); }
    NiPoint3A operator-(const NiPoint3A& pt) const { return NiPoint3A(_mm_sub_ps(*this, pt)); }        // proven body, kept copy 0x140010ea0
    NiPoint3A operator+(const NiPoint3A& pt) const { return NiPoint3A(_mm_add_ps(_mm_load_ps(&x), _mm_load_ps(&pt.x))); }

    unsigned char pad_000c[0x4];
};

// src: PDB 1.10.155 (members, the size, 0x30)
struct OBJ_REFR
{
    NiPoint3A Angle;
    NiPoint3A Location;
    TESBoundObject* pObjectReference;
    unsigned char DeleteBlockBashData[0x8];
};

class TESContainer;

// src: PDB 1.10.155 (class template, nested Entry: members, IsValid, QAge and IsInUse)
template <class TUntyped>
class BSPointerHandleManager
{
public:
    class Entry
    {
    public:
        bool IsValid(unsigned int aiAge) const { return IsInUse() && QAge() == aiAge; }
        unsigned int QAge() const { return iHandleEntryBits & 0x3e00000; }
        unsigned int IsInUse() const { return iHandleEntryBits & 0x4000000; }

        unsigned int iHandleEntryBits;
        unsigned char unknown004[0x4];
        NiPointer<BSHandleRefObject> spPointer;
    };
};


// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries (src: PDB 1.10.155): the handle table, one instance of a class-template static the shared map does not name, read through its placeholder
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];


// src: PDB 1.10.155 (base, the constructor with the handle)
template <class Manager>
class BSPointerHandleSmartPointer : public NiPointer<class TESObjectREFR>
{
public:
    BSPointerHandleSmartPointer(BSPointerHandle<class TESObjectREFR, BSUntypedPointerHandle<21, 5> >& arHandle)
    {
        Manager::GetSmartPointer(arHandle, *this);
    }
};


// src: PDB 1.10.155 (class, virtual slots 0 to 2, the size)
class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apInstanceData) const;
    virtual void CollectAllKeywords();
};

// src: PDB 1.10.155 (the event sink bases occupy the range)
class TESObjectREFRBases01
{
public:
    virtual ~TESObjectREFRBases01();

    unsigned char GetKeywordData[0x18];
};

// src: PDB 1.10.155 (class, base, virtual slots 74 to 197, members, the size, 0x110)
class TESObjectREFR : public TESForm, public BSHandleRefObject, public TESObjectREFRBases01, public IKeywordFormBase
{
public:
    virtual ~TESObjectREFR();
    virtual void unknown250();
    virtual void unknown258();
    virtual void unknown260();
    virtual void unknown268();
    virtual void unknown270();
    virtual void unknown278();
    virtual void unknown280();
    virtual void unknown288();
    virtual void unknown290();
    virtual void unknown298();
    virtual void unknown2a0();
    virtual void unknown2a8();
    virtual void unknown2b0();
    virtual void unknown2b8();
    virtual void unknown2c0();
    virtual void unknown2c8();
    virtual void unknown2d0();
    virtual void unknown2d8();
    virtual void unknown2e0();
    virtual void unknown2e8();
    virtual void unknown2f0();
    virtual void unknown2f8();
    virtual void unknown300();
    virtual void unknown308();
    virtual void unknown310();
    virtual void unknown318();
    virtual void unknown320();
    virtual void unknown328();
    virtual void unknown330();
    virtual void unknown338();
    virtual void unknown340();
    virtual void unknown348();
    virtual void unknown350();
    virtual void unknown358();
    virtual void unknown360();
    virtual void unknown368();
    virtual void unknown370();
    virtual void unknown378();
    virtual void unknown380();
    virtual void unknown388();
    virtual void unknown390();
    virtual void unknown398();
    virtual void unknown3a0();
    virtual void unknown3a8();
    virtual void unknown3b0();
    virtual void unknown3b8();
    virtual void unknown3c0();
    virtual void unknown3c8();
    virtual void unknown3d0();
    virtual void unknown3d8();
    virtual void unknown3e0();
    virtual void unknown3e8();
    virtual void unknown3f0();
    virtual void unknown3f8();
    virtual void unknown400();
    virtual void unknown408();
    virtual void unknown410();
    virtual void unknown418();
    virtual void unknown420();
    virtual void unknown428();
    virtual void unknown430();
    virtual void unknown438();
    virtual void unknown440();
    virtual void unknown448();
    virtual void unknown450();
    virtual void unknown458();
    virtual NiAVObject* Get3D() const;
    virtual void unknown468();
    virtual void unknown470();
    virtual void unknown478();
    virtual void unknown480();
    virtual TESRace* GetVisualsRace() const;
    virtual void unknown490();
    virtual void unknown498();
    virtual void unknown4a0();
    virtual void unknown4a8();
    virtual void unknown4b0();
    virtual void unknown4b8();
    virtual void unknown4c0();
    virtual void unknown4c8();
    virtual void unknown4d0();
    virtual void unknown4d8();
    virtual void unknown4e0();
    virtual void unknown4e8();
    virtual void unknown4f0();
    virtual void unknown4f8();
    virtual void unknown500();
    virtual void unknown508();
    virtual void unknown510();
    virtual void unknown518();
    virtual void unknown520();
    virtual void unknown528();
    virtual void unknown530();
    virtual void unknown538();
    virtual void unknown540();
    virtual void unknown548();
    virtual void unknown550();
    virtual void unknown558();
    virtual void unknown560();
    virtual void unknown568();
    virtual void unknown570();
    virtual void unknown578();
    virtual void unknown580();
    virtual void unknown588();
    virtual void unknown590();
    virtual void unknown598();
    virtual void unknown5a0();
    virtual void unknown5a8();
    virtual void unknown5b0();
    virtual void unknown5b8();
    virtual void unknown5c0();
    virtual void unknown5c8();
    virtual void unknown5d0();
    virtual void unknown5d8();
    virtual void unknown5e0();
    virtual void unknown5e8();
    virtual void unknown5f0();
    virtual void unknown5f8();
    virtual void unknown600();
    virtual void unknown608();
    virtual void unknown610();
    virtual void unknown618();
    virtual void unknown620();
    virtual void unknown628();

private:
    static TESObjectREFR* pPlayerRefr;
public:
    static TESObjectREFR* GetPlayerReference() { return pPlayerRefr; }
    bool HasObjectId(unsigned int aId, bool abSkipRefHandleCheck) const;
    float GetScale() const;
    bool WornHasKeyword(BGSKeyword* apKeyword) const;
    // TESObjectREFR::HasContainer (src: PDB 1.10.155): the shared map has no name at this address.
    TESContainer* TESObjectREFR_HasContainer() const;

    unsigned char DeleteMaterialSwapArray[0x60];
    TESObjectCELL* pParentCell;
    OBJ_REFR data;
    unsigned char unknown0f0[0x20];
};

// src: PDB 1.10.155 (class, bases, virtual slots 198 to 235, members, the size, 0x490)
class Actor : public TESObjectREFR
{
public:
    virtual ~Actor();
    virtual void unknown630();
    virtual float GetHeading() const;
    virtual void unknown640();
    virtual void unknown648();
    virtual void unknown650();
    virtual void unknown658();
    virtual void unknown660();
    virtual void unknown668();
    virtual void unknown670();
    virtual void unknown678();
    virtual void unknown680();
    virtual void unknown688();
    virtual void unknown690();
    virtual void unknown698();
    virtual void unknown6a0();
    virtual void unknown6a8();
    virtual void unknown6b0();
    virtual void unknown6b8();
    virtual void unknown6c0();
    virtual void unknown6c8();
    virtual void unknown6d0();
    virtual void unknown6d8();
    virtual void unknown6e0();
    virtual void unknown6e8();
    virtual void unknown6f0();
    virtual void unknown6f8();
    virtual void unknown700();
    virtual void unknown708();
    virtual void unknown710();
    virtual void unknown718();
    virtual void unknown720();
    virtual void unknown728();
    virtual void unknown730();
    virtual void unknown738();
    virtual void unknown740();
    virtual void unknown748();
    virtual void unknown750();

    virtual BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > DropObject(const BGSObjectInstance& arObject, BSTSmallArray<unsigned int, 4>* apArray, int aiNumber, const NiPoint3* apPoint, const NiPoint3* apRotate);

    TESBoundObject* GetObjectBeingEscorted(unsigned int* apuiRefID);
    // Actor::IsPathingComplete (src: PDB 1.10.155): the shared map has no name at this address.
    bool Actor_IsPathingComplete() const;
    TESPackage* GetCurrentPackage() const;
    SEX GetAnimationSex() const;
    bhkCharacterController* GetCharController() const;
    void InitiateClearPowerArmorExit();
    void PutItemInReference(TESBoundObject* apObject, TESObjectREFR* apRef, int aiNumber, unsigned int auiID);

    unsigned char GetObstacle[0x1f0];
    AIProcess* pCurrentProcess;
    unsigned char unknown308[0x110];
    TESRace* pRace;
};

// src: PDB 1.10.155 (class, base, member, the size, 0xf0)
class TESObjectCELL : public TESForm
{
public:
    unsigned char GetBlockBashData[0x20];
    unsigned short sCellFlags;
    unsigned char unknown042[0xae];
};

// src: PDB 1.10.155 (members, the size, 0xc)
struct PACKAGE_DATA
{
    unsigned int iPackFlags;
    char cPackType;
    char cInterruptOverrideType;
    unsigned char ucMaxSpeed;
    unsigned short iFOBehaviorFlags;
    unsigned short iPackageSpecificFlags;
};

// src: PDB 1.10.155 (members, GetLocReference and its return)
class PackageLocation
{
public:
    TESObjectREFR* GetLocReference() const;

    unsigned char unknown000[0x20];
};

// src: PDB 1.10.155 (members, GetTargValue and its return, the size, 0x18)
class PackageTarget
{
public:
    int GetTargValue() const;

    unsigned char unknown000[0x18];
};

// src: PDB 1.10.155 (class, base, virtual slots 74 to 78, members, the size, 0xc8)
class TESPackage : public TESForm
{
public:
    virtual ~TESPackage();
    virtual bool IsActorAtLocation(Actor* apActor, bool bignoredistance, float afExtraRadius, bool bInfurniture);
    virtual bool IsActorAtSecondLocation(Actor* apMobileObject, Actor* apPackageowner, bool bignoredistance, float afOtherRadius, bool bInfurniture);
    virtual bool IsActorAtRefTarget(Actor* apMobileObject, int aiExtraRadius);
    virtual bool IsTargetAtLocation(Actor* apActor, int aiExtraRadius);
    virtual bool IsPackageOwner(Actor* apActor);

    bool GetIsCreated() const;
    PTYPE GetPackType() const { return static_cast<PTYPE>(PackData.cPackType); }
    int GetInitialTargetCount();
    bool IsInterruptPackage();
    const NiPoint3 GetLocationCoord(Actor* apActor);
    TESWorldSpace* GetLocationWorld(Actor* apActor);
    // TESPackage::GetLocationCell (src: PDB 1.10.155): the shared map has no name at this address.
    TESObjectCELL* TESPackage_GetLocationCell(Actor* apActor);

    PACKAGE_DATA PackData;
    unsigned char unknown02c[0x4];
    TESPackageData* pPackData;
    PackageLocation* pPackLoc;
    PackageTarget* pPackTarg;
    unsigned char CreateEnchantmentArray[0x80];
};


class MiddleLowProcessData;
class MiddleHighProcessData;
class HighProcessData;

// src: PDB 1.10.155 (class, members, the size, 0xe8)
class AIProcess
{
public:
    // AIProcess::GetPackageThatIsRunning (src: PDB 1.10.155): the shared map has no name at this address.
    TESPackage* AIProcess_GetPackageThatIsRunning_2();
    bool SetTargetForPackage(Actor* apActor);
    void AddToProcedureIndexRunning(Actor* apActor, int ainumb);
    void SetProcedureIndexRunning(int ainumb);
    void ClearCurrentPackage(Actor& arActor);
    bool CheckforNewPackage(Actor* apActor, bool abFlag);
    bool SetupPathFinding(Actor* apActor, const NiPoint3& arCoord, TESObjectCELL* apCell, TESWorldSpace* apWorldSpace);
    void ProcessEscort_MiddleHigh(Actor* apActor);
    bool CalculateMountPosition(Actor& arRider, Actor& arMount, float fXOffset, float fYOffset, float fZOffset);

    MiddleLowProcessData* pMiddleLow;
    MiddleHighProcessData* pMiddleHigh;
    HighProcessData* pHigh;
    ActorPackage CurrentPackage;
    unsigned char CreateEnchantmentArray[0x74];
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hTarget;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hGenericLocation;
    unsigned char unknown0c4[0x24];
};

// src: PDB 1.10.155 (members, the size, 0x100)
struct RACE_DATA
{
    unsigned char unknown000[0x5c];
    NiPoint3 MountOffset;
    unsigned char GetWeight[0x98];
};

// src: PDB 1.10.155 (class, base, members, the size, 0x6d8)
class TESRace : public TESForm
{
public:
    unsigned char GetBlockBashData[0x160];
    RACE_DATA Data;
    unsigned char unknown280[0x458];
};

// src: PDB 1.10.155 (class, members fPitchAngle and fRollAngle, the size, 0x450)
class bhkCharacterController
{
public:
    unsigned char unknown000[0x334];
    float fPitchAngle;
    float fRollAngle;
    unsigned char unknown33c[0x114];
};

// src: PC_PDB_2019 (NiPoint4 layout and its vector accessors; a private stand-in because the shared header has no accessors)
class __declspec(align(16)) NiPoint4
{
public:
    struct NiPoint4Struct { float x, y, z, w; };
    union
    {
        NiPoint4Struct v;
        float m_pt[4];
    };
    __m128 QXMVector() const { return _mm_load_ps(m_pt); }   // proven body, kept copy 0x14000b0a0
    void SetXMVector(const __m128& arVector) { _mm_store_ps(m_pt, arVector); }   // proven body, kept copy 0x14000b180
};

class NiMatrix3;
inline __m128 NiMatrix3ApplyToV4(const NiMatrix3& arM, const __m128& aV);

// src: PDB 1.10.155 (members, the constructors, FromEulerAnglesZXY and ToEulerAnglesZXY with their parameters, the size, 0x30)
class NiMatrix3
{
public:
    NiMatrix3() {}

    __m128 QXMCol(unsigned int auiIndex) const { return m_pEntry[auiIndex].QXMVector(); }   // proven body, kept copy 0x14000b080
    void SetXMCol(unsigned int auiIndex, const __m128& arRow) { m_pEntry[auiIndex].SetXMVector(arRow); }   // proven body, kept copy 0x14000b170
    void XMStore(const DirectX::XMMATRIX& arSource)   // proven body, kept copy 0x14018a2e0
    {
        SetXMCol(0, arSource.r[0]);
        SetXMCol(1, arSource.r[1]);
        SetXMCol(2, arSource.r[2]);
    }
    void FromEulerAnglesZXY(float fZAngle, float fXAngle, float fYAngle);
    NiPoint3A operator*(const NiPoint3A& pt) const { return NiPoint3A(NiMatrix3ApplyToV4(*this, pt)); }   // proven body, kept copy 0x1402a06b0
    bool ToEulerAnglesZXY(float& rfZAngle, float& rfXAngle, float& rfYAngle) const;

    NiPoint4 m_pEntry[3];
};

// proven body, kept copy 0x1402a1820
inline __m128 NiMatrix3ApplyToV4(const NiMatrix3& arM, const __m128& aV)
{
    using namespace DirectX;
    return _mm_add_ps(_mm_add_ps(_mm_mul_ps(XMVectorSplatX(aV), arM.QXMCol(0)), _mm_mul_ps(XMVectorSplatY(aV), arM.QXMCol(1))),
                      _mm_mul_ps(XMVectorSplatZ(aV), arM.QXMCol(2)));
}

// src: PDB 1.10.155 (members, the constructors, FromEulerAnglesXYZ and ToRotation with their parameters, the size, 0x10)
class NiQuaternion
{
public:
    NiQuaternion() {}
    NiQuaternion(float fW, float fX, float fY, float fZ) : m_fW(fW), m_fX(fX), m_fY(fY), m_fZ(fZ) {}

    void FromEulerAnglesXYZ(float fXAngle, float fYAngle, float fZAngle);
    void ToRotation(NiMatrix3& arRotation) const;

    float m_fW;
    float m_fX;
    float m_fY;
    float m_fZ;
};

// src: PDB 1.10.155 (class, members, Invert, the multiplication and the size, 0x40)
class NiTransform
{
public:
    NiTransform() : m_fScale(1.0f) {}

    __m128 QTranslateScale() const { return _mm_load_ps(&m_Translate.x); }   // proven body, kept copy 0x14000b060
    void SetTranslateScale(const __m128& aXM) { _mm_store_ps(&m_Translate.x, aXM); }   // proven body, kept copy 0x14000b160
    // Q14: writes the three rows, then scale 1.0f as the default constructor does, then
    // one 16-byte translate-and-scale move. With the constant store anywhere else the last move takes another register.
    NiTransform(const NiTransform& arOther) : m_Rotate(arOther.m_Rotate), m_fScale(1.0f) { SetTranslateScale(arOther.QTranslateScale()); }
    NiTransform operator*(const NiTransform& arOther) const;
    // Q14: matches kept copy 0x14000ae10; translate-and-scale load placed inside transpose
    void Invert(NiTransform& arDest) const
    {
    using namespace DirectX;
    XMMATRIX kM;
    kM.r[0] = m_Rotate.QXMCol(0);
    kM.r[1] = m_Rotate.QXMCol(1);
    kM.r[2] = m_Rotate.QXMCol(2);
    kM.r[3] = g_XMIdentityR3;
    __m128 kT0 = _mm_shuffle_ps(kM.r[0], kM.r[1], 0x44);
    __m128 kT2 = _mm_shuffle_ps(kM.r[0], kM.r[1], 0xEE);
    __m128 kT1 = _mm_shuffle_ps(kM.r[2], kM.r[3], 0x44);
    __m128 kTS = QTranslateScale();
    __m128 kT3 = _mm_shuffle_ps(kM.r[2], kM.r[3], 0xEE);
    kM.r[0] = _mm_shuffle_ps(kT0, kT1, 0x88);
    kM.r[1] = _mm_shuffle_ps(kT0, kT1, 0xDD);
    kM.r[2] = _mm_shuffle_ps(kT2, kT3, 0x88);
    __m128 kInvScale = XMVectorReciprocal(XMVectorSplatW(kTS));
    __m128 kNeg = XMVectorNegate(kTS);
    __m128 kT = _mm_add_ps(_mm_add_ps(_mm_mul_ps(XMVectorSplatX(kNeg), kM.r[0]), _mm_mul_ps(XMVectorSplatY(kNeg), kM.r[1])), _mm_mul_ps(XMVectorSplatZ(kNeg), kM.r[2]));
    kT = _mm_mul_ps(kT, kInvScale);
    kT = _mm_shuffle_ps(kT, kT, 0x27); kT = _mm_move_ss(kT, kInvScale); kT = _mm_shuffle_ps(kT, kT, 0x27);
    arDest.m_Rotate.XMStore(kM);
    arDest.SetTranslateScale(kT);
    }

    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

// src: PC_PDB_2019 (NiTransform::operator*, out of line at 0x1401a0d00; the PDB files that copy under BGSInteractionUtils.obj,
// a COMDAT, so it is an inline function of the engine's NiTransform header and its body is visible in this unit too).
// Q14: the body is here only because the engine header has it: with the body in the unit the compiler knows the call reads and
// writes only through its arguments, so the loads of idleXForm in the inlined Invert get no dependence on the call, and the
// rows are loaded in the original's order (the third row before the first). The call stays out of line. The body computes the
// product as 0x1401a0d00 does (rows, then translate-and-scale with the mask and the scale lane) but is not byte-proven against
// that copy (327 bytes against 328); only what it reads and writes matters to this function.
inline NiTransform NiTransform::operator*(const NiTransform& xform) const
{
    using namespace DirectX;
    NiTransform kRes;
    __m128 o0 = _mm_add_ps(_mm_add_ps(_mm_mul_ps(XMVectorSplatY(xform.m_Rotate.QXMCol(0)), m_Rotate.QXMCol(1)), _mm_mul_ps(XMVectorSplatX(xform.m_Rotate.QXMCol(0)), m_Rotate.QXMCol(0))), _mm_mul_ps(XMVectorSplatZ(xform.m_Rotate.QXMCol(0)), m_Rotate.QXMCol(2)));
    __m128 o1 = _mm_add_ps(_mm_add_ps(_mm_mul_ps(XMVectorSplatY(xform.m_Rotate.QXMCol(1)), m_Rotate.QXMCol(1)), _mm_mul_ps(XMVectorSplatX(xform.m_Rotate.QXMCol(1)), m_Rotate.QXMCol(0))), _mm_mul_ps(XMVectorSplatZ(xform.m_Rotate.QXMCol(1)), m_Rotate.QXMCol(2)));
    __m128 o2 = _mm_add_ps(_mm_add_ps(_mm_mul_ps(XMVectorSplatY(xform.m_Rotate.QXMCol(2)), m_Rotate.QXMCol(1)), _mm_mul_ps(XMVectorSplatX(xform.m_Rotate.QXMCol(2)), m_Rotate.QXMCol(0))), _mm_mul_ps(XMVectorSplatZ(xform.m_Rotate.QXMCol(2)), m_Rotate.QXMCol(2)));
    const __m128 xt = xform.QTranslateScale();
    __m128 ot = _mm_or_ps(_mm_and_ps(_mm_add_ps(_mm_add_ps(_mm_mul_ps(XMVectorSplatY(xt), m_Rotate.QXMCol(1)), _mm_mul_ps(XMVectorSplatX(xt), m_Rotate.QXMCol(0))), _mm_mul_ps(XMVectorSplatZ(xt), m_Rotate.QXMCol(2))), g_XMMask3), _mm_and_ps(xt, g_XMMaskW));
    ot = _mm_add_ps(_mm_mul_ps(ot, XMVectorSplatW(QTranslateScale())), _mm_and_ps(QTranslateScale(), g_XMMask3));
    kRes.m_Rotate.SetXMCol(0, o0);
    kRes.m_Rotate.SetXMCol(1, o1);
    kRes.m_Rotate.SetXMCol(2, o2);
    kRes.SetTranslateScale(ot);
    return kRes;
}

// src: PDB 1.10.155 (class, base, member m_kLocal, the size, 0x120)
class NiAVObject
{
public:
    virtual ~NiAVObject();

    unsigned char GetKeywordData[0x68];
    NiTransform m_kLocal;
    unsigned char unknown0b0[0x70];
};

// src: PDB 1.10.155 (class, base, the size, 0x140)
class NiNode : public NiAVObject
{
public:
    unsigned char GetOnLocalMap[0x20];
};

// src: PDB 1.10.155 (class, members ActorMountPosition at 0xd0 and fFurnitureAngle at 0x418, the size, 0x4c0)
class MiddleHighProcessData
{
public:
    unsigned char unknown000[0xd0];
    NiPoint3 ActorMountPosition;
    unsigned char unknown0dc[0x33c];
    float fFurnitureAngle;
    unsigned char unknown41c[0xa4];
};

// src: PDB 1.10.155 (namespace, member ClipData, the size, 0x20)
namespace AnimationSystemUtils
{
    struct UtilsClipData
    {
        UtilsClipData(const UtilsClipData& arOther);
        ~UtilsClipData();

        unsigned char unknown000[0x20];
    };
}

class PlayerCharacter : public Actor
{
};

class TESRace;
class NiAVObject;
class NiNode;
class bhkCharacterController;

// The player reference (src: PDB 1.10.155): a .data global the shared map does not name.
extern NiPointer<PlayerCharacter> pPlayer_2;
// The escort wait distances (src: PDB 1.10.155): the interior and exterior settings' values, .data globals the shared map does not name.
extern float fAIEscortWaitDistanceInterior_uValue_str;
// The x-marker form (src: PDB 1.10.155): a .data global the shared map does not name.
extern TESObjectSTAT* pXMarker;

// src: PDB 1.10.155 (class templates over the kit bases: the constructors, the destructor and Clear; the array with a reserve size, the size, 0x20)
template <class T, class BlockAllocator>
class BSTArray : protected BlockAllocator, public BSTArrayBase
{
public:
    BSTArray(unsigned int aiReserveSize) { InitialReserve(aiReserveSize); }
    ~BSTArray() { Clear(true); }

    void Clear(bool abFreeMemory)
    {
        T* item = static_cast<T*>(this->QBuffer());
        if (item)
        {
            unsigned int count = size;
            for (unsigned int i = 0; i < count; ++i)
            {
                item->~T();
                ++item;
            }
            if (abFreeMemory)
                this->Deallocate();
            size = 0;
        }
    }

    T& operator[](unsigned int auiIndex) { return static_cast<T*>(this->QBuffer())[auiIndex]; }
    unsigned int QSize() const { return size; }

private:
    bool InitialReserve(unsigned int aiReserveSize)
    {
        return BSTArrayBase::InitialReserve(BSTArrayAllocatorFunctor<BlockAllocator>(this), aiReserveSize, sizeof(T));
    }
};

// src: PDB 1.10.155 (base, the constructor with a reserve size)
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
public:
    BSScrapArray(unsigned int auiReserveSize = 0) : BSTArray<T, BSScrapArrayAllocator>(auiReserveSize) {}
};

class TESIdleForm;

namespace InteractionUtils
{
    // src: PDB 1.10.155 (struct, members, the size, 0x38)
    struct InteractionData
    {
        BSScrapArray<AnimationSystemUtils::UtilsClipData> ClipData;
        SubgraphIdentifier Identifier;
        const BSFixedString DynamicAnimationFilename;
        const TESIdleForm& rIdleToPlay;
    };
}

// src: PDB 1.10.155 (struct, members, the constructors, the size)
struct EVENT_COLLECT_FILTER
{
    EVENT_COLLECT_FILTER();
    EVENT_COLLECT_FILTER(unsigned int aiFilter);

    unsigned int AnimationFilter;
    bool bDefaultCheckConditions;
    unsigned char unknown005[0x3];
};

namespace BGSAnimationSubGraphDataSingleton
{
    // src: PDB 1.10.155 (enumeration, the enumerator used here)
    enum Role
    {
        SGR_FURNITURE = 2
    };
}

namespace PowerArmor
{
    // src: PC_PDB_2019 0x1401e2c10
    TESRace* GetPowerArmorRace();
    // PowerArmor::GetPreventCoreStealingKeyword (src: PDB 1.10.155): the shared map has no name at this address.
    BGSKeyword* GetPreventCoreStealingKeyword();
    // src: PC_PDB_2019 0x1409ccb90
    bool IsExitLocationClear(const Actor& arActor, TESObjectREFR** apppExitRef);
    // src: PC_PDB_2019 0x1409cee60
    void SwitchFromPowerArmorStart(Actor& arActor);
}

namespace InteractionUtils
{
    // src: PC_PDB_2019 0x14019bee0 (the shared map's name for the passenger seat keyword)
    const BGSKeyword* GetPassengerSeatKeyword();
    // src: PC_PDB_2019 0x140199140
    bool CollectInteractionData(const TESRace& arRaceC, const SEX aeSexC, const bool abFirstC,
                                const BGSAnimationSubGraphDataSingleton::Role aeRoleC, const unsigned int auiActionC,
                                const TESObjectREFR* apActionRefrC, const TESObjectREFR& arInteractionRefrC,
                                const EVENT_COLLECT_FILTER* apFilterC, BSScrapArray<InteractionData>& arEntryDataA);
}

namespace AnimationSystemUtils
{
    // src: PC_PDB_2019 0x140801a40
    bool GetAnimationEndpoint(float afScale, const BSScrapArray<UtilsClipData>& arClipData, NiPoint3& arEndPoint,
                              NiPoint3& arEndRotation, float& arfEndTime, NiPoint3& arStartVelocity,
                              NiPoint3& arEndVelocity, NiPoint3& arStartRotationSpeed, NiPoint3& arEndRotationSpeed);
}

// src: PDB 1.10.155 (class, static members with their parameters)
class PassengerInteraction
{
public:
    // src: PC_PDB_2019 0x1409c58e0
    static BGSKeyword* DetermineSeatKeyword(const TESObjectREFR& arRider, const TESObjectREFR& arMount);
    // src: PC_PDB_2019 0x1409c5870
    static BGSKeyword* GetFirstUnoccupiedSeatKeyword(const TESObjectREFR& arMount);
    // src: PC_PDB_2019 0x1409c57b0
    static NiNode* GetAttachNode(NiAVObject* apObject, const BGSKeyword* apKeyword);
};

// src: PDB 1.10.155 (class, static member with its parameter)
class TESFurniture
{
public:
    // src: PC_PDB_2019 0x1403152e0 (the shared map also gives this address another name)
    static bool IsFirstOnly(const TESObjectREFR& arRef);
};

// The mount interaction's spin lock (src: PDB 1.10.155): a .data global the shared map does not name.
extern BSSpinLock MountNodeCreateLock;
// The zero point (src: PDB 1.10.155): the game's NiPoint3 zero constant, a .data global the shared map does not name.
extern NiPoint3 NiPoint3_ZERO;

// src: PC_PDB_2019 0x140e76110
static_assert(sizeof(NiPoint3A)==16, "aligned point");
static_assert(offsetof(AIProcess,pMiddleHigh)==8, "middle high");
static_assert(offsetof(MiddleHighProcessData,ActorMountPosition)==0xd0, "mount position");
static_assert(offsetof(MiddleHighProcessData,fFurnitureAngle)==0x418, "angle");
static_assert(offsetof(Actor,pRace)==0x418, "race");
static_assert(offsetof(TESRace,Data)+offsetof(RACE_DATA,MountOffset)==0x1dc, "mount offset");
static_assert(offsetof(bhkCharacterController,fPitchAngle)==0x334, "pitch");
static_assert(offsetof(bhkCharacterController,fRollAngle)==0x338, "roll");
static_assert(sizeof(NiTransform)==64, "transform");
bool AIProcess::CalculateMountPosition(Actor& arRider, Actor& arMount, float fXOffset, float fYOffset, float fZOffset)
{
    bool bResult = false;
    if (pMiddleHigh)
    {
        const BGSKeyword* passengerKeyword = InteractionUtils::GetPassengerSeatKeyword();
        if (arMount.HasKeyword(passengerKeyword, 0))
        {
            BGSKeyword* pSeatKeyword = PassengerInteraction::DetermineSeatKeyword(arRider, arMount);
            if (!pSeatKeyword)
                pSeatKeyword = PassengerInteraction::GetFirstUnoccupiedSeatKeyword(arMount);

            NiNode* pAttachNode = 0;
            MountNodeCreateLock.Lock();
            pAttachNode = PassengerInteraction::GetAttachNode(arMount.Get3D(), pSeatKeyword);
            MountNodeCreateLock.Unlock();
            if (pAttachNode)
            {
                BSScrapArray<InteractionUtils::InteractionData> entryData(9);
                EVENT_COLLECT_FILTER filter;
                TESRace* pRace = arRider.GetVisualsRace();
                if (pRace)
                {
                    InteractionUtils::CollectInteractionData(*pRace, arRider.GetAnimationSex(),
                                                             &arRider == TESObjectREFR::GetPlayerReference() && TESFurniture::IsFirstOnly(arMount),
                                                             BGSAnimationSubGraphDataSingleton::SGR_FURNITURE, 0x8a,
                                                             &arRider, arMount, &filter, entryData);
                }

                if (entryData.QSize() > 0)
                {
                    NiPoint3A endPoint(NiPoint3::ZERO);
                    NiPoint3A endRotation(NiPoint3::ZERO);
                    NiPoint3A startVelocity(NiPoint3::ZERO);
                    NiPoint3A endVelocity(NiPoint3::ZERO);
                    NiPoint3A startRotationSpeed(NiPoint3::ZERO);
                    NiPoint3A endRotationSpeed(NiPoint3::ZERO);
                    float fendTime = 0.0f;
                    if (AnimationSystemUtils::GetAnimationEndpoint(arRider.GetScale(), entryData[0].ClipData, endPoint, endRotation,
                                                                   fendTime, startVelocity, endVelocity, startRotationSpeed, endRotationSpeed))
                    {
                        NiTransform idleXForm;
                        idleXForm.m_Translate = endPoint;
                        NiQuaternion quat;
                        quat.FromEulerAnglesXYZ(endRotation.x, endRotation.y, endRotation.z);
                        quat.ToRotation(idleXForm.m_Rotate);
                        idleXForm.m_fScale = 1.0f;
                        NiTransform invIdleXForm;
                        idleXForm.Invert(invIdleXForm);
                        NiTransform attachpoint(pAttachNode->m_kLocal);
                        NiTransform startPointXForm = attachpoint * invIdleXForm;
                        float fangleZ;
                        float fangleX;
                        float fangleY;
                        startPointXForm.m_Rotate.ToEulerAnglesZXY(fangleZ, fangleX, fangleY);
                        pMiddleHigh->ActorMountPosition = startPointXForm.m_Translate;
                        pMiddleHigh->fFurnitureAngle = fangleZ;
                        bResult = true;
                    }
                }
                else if (&arRider != TESObjectREFR::GetPlayerReference())
                {
                    TESRace* pRiderRace = arRider.GetVisualsRace();
                    if (pRiderRace == PowerArmor::GetPowerArmorRace())
                        pRiderRace = arRider.pRace;
                    else
                        pRiderRace = PowerArmor::GetPowerArmorRace();
                    entryData.Clear(true);
                    if (pRiderRace)
                    {
                        InteractionUtils::CollectInteractionData(*pRiderRace, arRider.GetAnimationSex(), false,
                                                                 BGSAnimationSubGraphDataSingleton::SGR_FURNITURE, 0x8a,
                                                                 &arRider, arMount, &filter, entryData);
                    }
                    if (entryData.QSize() > 0 && pRiderRace != PowerArmor::GetPowerArmorRace() &&
                        !arRider.WornHasKeyword(PowerArmor::GetPreventCoreStealingKeyword()))
                    {
                        if (PowerArmor::IsExitLocationClear(arRider, 0))
                            PowerArmor::SwitchFromPowerArmorStart(arRider);
                        else
                            arRider.InitiateClearPowerArmorExit();
                    }
                }
            }
        }
        else
        {
            NiPoint3A endpoint;
            endpoint.x = fXOffset + arMount.pRace->Data.MountOffset.x;
            endpoint.y = fYOffset + arMount.pRace->Data.MountOffset.y;
            endpoint.z = fZOffset + arMount.pRace->Data.MountOffset.z;
            bhkCharacterController* pController = arMount.GetCharController();
            NiMatrix3 rot;
            rot.FromEulerAnglesZXY(arMount.GetHeading(), pController ? pController->fPitchAngle : 0.0f, pController ? pController->fRollAngle : 0.0f);
            pMiddleHigh->ActorMountPosition = arMount.data.Location + rot * endpoint;
            bResult = true;
        }
    }

    return bResult;
}
}   // namespace ns_AIProcess_CalculateMountPosition
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x140e76980  game/ai/AIProcess_MiddleHigh.cpp:5309
namespace ns_AIProcess_GetLightingShaderProperty {
// src: PDB 1.10.155




template <class T>
class NiPointer
{
public:
    NiPointer() : pointer(0) {}
    NiPointer(T* a_pointer)
    {
        if (a_pointer) {
            a_pointer->IncRefCount();
        }
        pointer = a_pointer;
    }
    NiPointer(const NiPointer& a_rhs) : pointer(a_rhs.pointer)
    {
        if (pointer) {
            pointer->IncRefCount();
        }
    }
    ~NiPointer()
    {
        if (pointer) {
            pointer->DecRefCount();
        }
    }
    operator T*() const { return Get(); }
    T* Get() const { return pointer; }
    T* operator->() const { return pointer; }

private:
    T* pointer;
};

// Stand-in for the AI process's shader data; the lighting property lives at +0x218.
class BSShaderData
{
public:
    NiPointer<BSLightingShaderProperty> GetLightingShaderProperty() const
    {
        return lightingShaderProperty;
    }

    char unk000[0x218];
    BSLightingShaderProperty* lightingShaderProperty;   // +0x218
};

class AIProcess
{
public:
    char unk000[0x08u];
    BSShaderData* __restrict shaderData;   // +0x08

    BSLightingShaderProperty* GetLightingShaderProperty();
};

BSLightingShaderProperty* AIProcess::GetLightingShaderProperty()
{
    BSShaderData* sd = this->shaderData;
    return sd ? NiPointer<BSLightingShaderProperty>(sd->lightingShaderProperty) : NiPointer<BSLightingShaderProperty>();
}
}   // namespace ns_AIProcess_GetLightingShaderProperty

// @f4 0x140e76f60  game/ai/AIProcess_MiddleHigh.cpp:5437
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_AIProcess_ComputeShouldUseTorch {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
enum MyWS { MWS_0 = 0, MWS_1 = 1, MWS_2 = 2, MWS_3 = 3 };
static __forceinline MyWS GetWS(const Actor* a) { return static_cast<MyWS>(a->nWeaponState); }

struct BGSEquipTypeAccess {
    struct Methods {
        void* baseSlots[7];
        const BGSEquipSlot* (*GetEquipSlot)(const BGSEquipTypeAccess*, const void*);
    };
    const Methods* methods;
};
class TESObjectLIGH : public TESForm {
public:
    char boundObjectData[0xe0];
    BGSEquipTypeAccess equipType;
};

class TBO_InstanceData {
public:
    virtual ~TBO_InstanceData();
    long count;

};
class BGSObjectInstance {
public:
    BGSObjectInstance(TESForm*, TBO_InstanceData*);
    ~BGSObjectInstance() {
        TBO_InstanceData* data = instanceData;
        if (data && _InterlockedDecrement(&data->count) == 0)
            delete data;
    }
    TESForm* object;
    TBO_InstanceData* instanceData;
};
class EquippedItem {
public:
    BGSObjectInstance item;
    char slotData[16];
    NiRefObject* equippedData;
    ~EquippedItem() {
        NiRefObject* data = equippedData;
        if (data)
            data->DecRefCount();
    }
};
namespace BSContainer { enum ForEachResult { Stop = 0, Continue = 1 }; }

template<class T> class ItemIterator {
public:
    explicit ItemIterator(T* p) : current(p) {}
    T& operator*() const { return *current; }
    ItemIterator& operator++() { ++current; return *this; }
    bool operator!=(const ItemIterator& other) const { return current != other.current; }
private:
    T* current;
};
template<class T> class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
public:
    ~BSScrapArray() { Clear(); }
    void Clear() {
        T* element = static_cast<T*>(this->data);
        if (element) {
            DestroyElements(element, this->size);
            this->Deallocate();
            this->size = 0;
        }
    }
    static __forceinline void DestroyElements(T* element, unsigned int count) {
        for (unsigned int i = 0; i < count; ++i)
            element[i].~T();
    }
    ItemIterator<T> begin() { return ItemIterator<T>(!this->size ? 0 : this->data); }
    ItemIterator<T> end() { return ItemIterator<T>(!this->size ? 0 : this->data + this->size); }

    template<class F> BSContainer::ForEachResult ForEach(F& visit) {
        BSContainer::ForEachResult result = BSContainer::Continue;
        T* pCur = !this->size ? 0 : static_cast<T*>(this->data);
        T* pSpill;
        T** apSpill[1] = { &pSpill };
        *apSpill[0] = pCur;
        T* pEnd = !this->size ? 0 : static_cast<T*>(this->data) + this->size;
        for (; pCur != pEnd; ++pCur, *apSpill[0] = pCur) {
            result = visit(*pCur);
            if (result != BSContainer::Continue)
                break;
        }
        return result;
    }
};
class ActorEquipManager {
public:
    bool EquipObject(Actor*, const BGSObjectInstance&, unsigned int, unsigned int, const BGSEquipSlot*, bool, bool, bool, bool, bool);
    void UnequipItems(Actor*, const BSScrapArray<EquippedItem>&, bool);
};
extern ActorEquipManager* BSTSingletonSDMBase_pinstanceS_ActorEquipManager;
extern Actor* pPlayer_2;
extern bool bAllowShadowcasterNPCLights_uValue_str;
extern float appTimer_fDelta;

class TESIdleForm;
struct MiddleHighProcessData {
    char pad0[0x3c0];
    TESIdleForm* torchBlocker;
    char pad3c8[0x7c];
    float torchTimer;
};
class AIProcess {
public:
    void ComputeShouldUseTorch(Actor* apActor);
    BGSObjectInstance GetEquippedItem(const BGSEquipSlot*) const;
    MiddleLowProcessData* pMiddleLow;
    MiddleHighProcessData* pMiddleHigh;
};

bool Actor_IsInSittingSleepingState(Actor*, bool);
bool Actor_IsSneaking(const Actor*);
bool Actor_IsFollowing_2(Actor*, Actor*);
bool Actor_IsOnMount(const Actor*);
bool Actor_CalculateDarkEnoughForTorch(Actor*);
bool ActorState_DoGetMoveModeBits(const ActorState*, unsigned short);
TESObjectLIGH* TESObjectREFR_GetBestLight(const TESObjectREFR*);
void TESObjectREFR_ShowDefaultOffAddonLights(NiNode*, bool, bool);
namespace PowerArmor { bool QActorInPowerArmor(const Actor&); }

struct TorchCollector { BSScrapArray<EquippedItem>& items; };
void AIProcess_ForEachEquippedItem_lambda_18ba0da5(AIProcess*, unsigned char, const TorchCollector&);
class lambda_e232aac21399607187c788e62a77e6da {
public:
    Actor*& actor;
    BSContainer::ForEachResult operator()(const EquippedItem&) const;
};
struct UnequipTorch {
    Actor*& actor;
    BSContainer::ForEachResult operator()(const EquippedItem&) const;
};
BSContainer::ForEachResult AIProcess_MiddleHigh_lambda_026f3c46_operator_call(const UnequipTorch*, const EquippedItem&);
inline BSContainer::ForEachResult UnequipTorch::operator()(const EquippedItem& item) const {
    return AIProcess_MiddleHigh_lambda_026f3c46_operator_call(this, item);
}

struct SceneObjectAccess {
    struct Methods {
        void* baseSlots[4];
        NiNode* (*AsNode)(SceneObjectAccess*);
    };
    Methods* methods;
    NiNode* AsNode() { return methods->AsNode(this); }
};
struct ActorSceneAccess {
    struct Methods {
        void* prefix[140];
        SceneObjectAccess* (*Get3D)(const Actor*);
        void* actorSlots[113];
        bool (*CheckTorchState)(Actor*);
    };
    Methods* methods;
};
inline SceneObjectAccess* GetActor3D(const Actor* actor) {
    return reinterpret_cast<const ActorSceneAccess*>(actor)->methods->Get3D(actor);
}
// src: PC_PDB_2019 0x140e76f60
void AIProcess::ComputeShouldUseTorch(Actor* apActor) {
    if (!pMiddleHigh)
        return;

    if (!Actor_IsInSittingSleepingState(apActor, false) && !(pMiddleHigh && pMiddleHigh->torchBlocker) &&
        (!Actor_IsSneaking(pPlayer_2) || !Actor_IsFollowing_2(apActor, pPlayer_2))) {
        if (reinterpret_cast<ActorSceneAccess*>(apActor)->methods->CheckTorchState(apActor) ||
            Actor_IsInSittingSleepingState(apActor, false))
            return;

        BSScrapArray<EquippedItem> torchArray;
        TorchCollector collect = {torchArray};
        AIProcess_ForEachEquippedItem_lambda_18ba0da5(this, 0x22, collect);
        lambda_e232aac21399607187c788e62a77e6da visitor = {apActor};
        if (torchArray.ForEach(visitor) == BSContainer::Stop)
            return;
        if (pMiddleHigh && !(pMiddleHigh->torchTimer >= 0.0f)) {

            bool useTorch = Actor_CalculateDarkEnoughForTorch(apActor);
            TESObjectLIGH* light = 0;
            if (useTorch && !torchArray.size && GetWS(apActor) >= MWS_3) {
                light = TESObjectREFR_GetBestLight(apActor);
                if (light && GetEquippedItem(light->equipType.methods->GetEquipSlot(&light->equipType, 0)).object)
                    useTorch = false;
            }
            if (useTorch) {
                if (!torchArray.size) {
                    if (!light)
                        light = TESObjectREFR_GetBestLight(apActor);
                    if (light)
                        { BGSObjectInstance inst(light, 0); BSTSingletonSDMBase_pinstanceS_ActorEquipManager->EquipObject(apActor, inst, 0, 1, 0, true, false, true, false, false); }
                }
                TESObjectREFR_ShowDefaultOffAddonLights(GetActor3D(apActor) ? GetActor3D(apActor)->AsNode() : 0, true, !bAllowShadowcasterNPCLights_uValue_str);
            } else {
                if (torchArray.size)
                    BSTSingletonSDMBase_pinstanceS_ActorEquipManager->UnequipItems(apActor, torchArray, false);
                TESObjectREFR_ShowDefaultOffAddonLights(GetActor3D(apActor) ? GetActor3D(apActor)->AsNode() : 0, false, false);
            }
        } else if (pMiddleHigh) {
            pMiddleHigh->torchTimer -= appTimer_fDelta;
        }
    } else {
        BSScrapArray<EquippedItem> torchArray;
        TorchCollector collect = {torchArray};
        AIProcess_ForEachEquippedItem_lambda_18ba0da5(this, 0x22, collect);
        UnequipTorch visitor = {apActor};
        torchArray.ForEach(visitor);

        Actor* player = pPlayer_2;
        if (player->nStance == 1 &&
            (!ActorState_DoGetMoveModeBits(player, 0x400) || PowerArmor::QActorInPowerArmor(*player)) &&
            !Actor_IsOnMount(player) && Actor_IsFollowing_2(apActor, pPlayer_2))
            TESObjectREFR_ShowDefaultOffAddonLights(GetActor3D(apActor) ? GetActor3D(apActor)->AsNode() : 0, false, false);
    }
}
}   // namespace ns_AIProcess_ComputeShouldUseTorch
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x140e78250  game/ai/AIProcess_MiddleHigh.cpp:9994
namespace ns_AIProcess_GetCurrentMuzzleFlash {
// A reference-counted object (count at 8; slot 1 destroys it).
struct RefCounted
{
    virtual void unk00();
    virtual void DeleteThis(); // slot 1

    volatile long refCount; // 0x08
    uint8_t       unk0C[0x28 - 0xc];
    void*         value;    // 0x28
};

// A smart pointer released on destruction.
struct Pointer
{
    Pointer() : object(NULL) {}
    ~Pointer()
    {
        if (object && _InterlockedDecrement(&object->refCount) == 0)
        {
            object->DeleteThis();
        }
    }

    RefCounted* object;
};

struct AIProcess;
bool AIProcess_GetEquippedWeaponData(AIProcess* object, void* key, Pointer* result);

struct AIProcess
{
    void* AIProcess_GetCurrentMuzzleFlash(void* key, void* unused);
};

void* AIProcess::AIProcess_GetCurrentMuzzleFlash(void* aEquipIndex, void* unused)
{
    void* value = NULL;
    Pointer spequippedWeaponData;
    if (AIProcess_GetEquippedWeaponData(this, aEquipIndex, &spequippedWeaponData))
    {
        value = spequippedWeaponData.object->value;
    }
    return value;
}
}   // namespace ns_AIProcess_GetCurrentMuzzleFlash

// @f4 0x140e78370  game/ai/AIProcess_MiddleHigh.cpp:10003
namespace ns_AIProcess_GetAimModel {
// A reference-counted object (count at 8; slot 1 destroys it).
struct RefCounted
{
    virtual void unk00();
    virtual void DeleteThis(); // slot 1

    volatile long refCount; // 0x08
    uint8_t       unk0C[0x20 - 0xc];
    void*         value;    // 0x20
};

// A smart pointer released on destruction.
struct Pointer
{
    Pointer() : object(NULL) {}
    ~Pointer()
    {
        if (object && _InterlockedDecrement(&object->refCount) == 0)
        {
            object->DeleteThis();
        }
    }

    RefCounted* object;
};

struct AIProcess;
bool AIProcess_GetEquippedWeaponData(AIProcess* object, void* key, Pointer* result);

struct AIProcess
{
    void* AIProcess_GetAimModel(void* key, void* unused);
};

void* AIProcess::AIProcess_GetAimModel(void* aEquipIndex, void* unused)
{
    void* value = NULL;
    Pointer spequippedWeaponData;
    if (AIProcess_GetEquippedWeaponData(this, aEquipIndex, &spequippedWeaponData))
    {
        value = spequippedWeaponData.object->value;
    }
    return value;
}
}   // namespace ns_AIProcess_GetAimModel

// @f4 0x140e78a30  game/ai/AIProcess_MiddleHigh.cpp:6100
namespace ns_AIProcess_SetFaceSkinnedNode {
// src: PC_PDB_2019 0x140e78a30 (function name)
// src: PDB 1.10.155 (class, base, member, method, parameter names, layouts)

// Private stand-ins until include/ has the types.


// src: PDB 1.10.155 (the base chain, shortened to NiRefObject, which holds the reference count; the size, 0x2e8)
class BSFaceGenAnimationData : public NiRefObject
{
    uint8_t unknown010[0x2d8];
};

// src: PDB 1.10.155 (member; the size, 0x190)
class BSFaceGenNiNode
{
public:
    uint8_t unknown000[0x170];
    NiPointer<BSFaceGenAnimationData> spAnimationData;
    uint8_t unknown178[0x18];
};

// src: PDB 1.10.155 (members; the size, 0x4c0)
class MiddleHighProcessData
{
public:
    uint8_t unknown000[0x210];
    BSFaceGenNiNode* pFaceNodeSkinned;
    uint8_t unknown218[0x1b0];
    BSFaceGenAnimationData* pFaceAnimationData;
    uint8_t unknown3d0[0xf0];
};

class MiddleLowProcessData;

// src: PDB 1.10.155 (members, SetFaceSkinnedNode and its parameter; the size, 0xe8)
class AIProcess
{
public:
    void SetFaceSkinnedNode(BSFaceGenNiNode* apNode);

private:
    MiddleLowProcessData* pMiddleLow;
    MiddleHighProcessData* pMiddleHigh;
    uint8_t unknown010[0xd8];
};

// Sets the actor's skinned face node and the face animation data it carries (none without a node).
void AIProcess::SetFaceSkinnedNode(BSFaceGenNiNode* apNode)
{
    if (pMiddleHigh)
    {
        pMiddleHigh->pFaceNodeSkinned = apNode;
        pMiddleHigh->pFaceAnimationData = apNode ? apNode->spAnimationData : NiPointer<BSFaceGenAnimationData>();
    }
}
}   // namespace ns_AIProcess_SetFaceSkinnedNode

// @f4 0x140e78eb0  game/ai/AIProcess_MiddleHigh.cpp:9774
namespace ns_AIProcess_GetPoseBound {
// src: PC_PDB_2019 0x140e78eb0 (function name)
// src: PDB 1.10.155 (class, base, member, method names, layouts)

// Private stand-ins until include/ has the types.




// src: PDB 1.10.155 (members; the size, 0x4c0)
class MiddleHighProcessData
{
public:
    uint8_t unknown000[0x58];
    NiPointer<bhkNPCollisionObject> spPoseBound;
    uint8_t unknown060[0x460];
};

// src: PDB 1.10.155 (members, GetPoseBound; the size, 0xe8)
class AIProcess
{
public:
    bhkNPCollisionObject* GetPoseBound() const;

private:
    MiddleLowProcessData* pMiddleLow;
    MiddleHighProcessData* pMiddleHigh;
    uint8_t unknown010[0xd8];
};

// The pose bound of the actor's middle-high process data (none without the data).
bhkNPCollisionObject* AIProcess::GetPoseBound() const
{
    return pMiddleHigh ? pMiddleHigh->spPoseBound : NiPointer<bhkNPCollisionObject>();
}
}   // namespace ns_AIProcess_GetPoseBound

// @f4 0x140e78fb0  game/ai/AIProcess_MiddleHigh.cpp:10077
namespace ns_AIProcess_RefreshClothExtraDataCache {
class Actor;

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    void Clear() {
        if (data) {
            this->Deallocate();
            size = 0;
        }
    }
};

typedef BSTArray<BSClothExtraData*> ClothCache;
class EditorDeadClothCacheExtraData : public NiExtraData {
public:
    ClothCache cache;
};

void* AllocateDefaultAlignedBytes(size_t size);
extern "C" EditorDeadClothCacheExtraData* EditorDeadClothCacheExtraData_ctor(EditorDeadClothCacheExtraData* data);


template <class T, class Allocator, unsigned int BlockSize>
class BSTObjectArena : public Allocator {
public:
    BSTObjectArena() : firstBlock(0), tailLink(&firstBlock), lastBlock(0), freeBlock(0), write(0), read(0), size(0) {}
    ~BSTObjectArena();
    template <class ArrayAllocator> bool CopyTo(BSTArray<T, ArrayAllocator>& destination) const;
    bool Empty() const { return size == 0; }
private:
    struct Block;
    Block* firstBlock;
    Block** tailLink;
    Block* lastBlock;
    Block* freeBlock;
    T* write;
    T* read;
    unsigned int size;
};

typedef BSTObjectArena<BSClothExtraData*, BSTObjectArenaScrapAlloc, 32> ClothArena;
class AIProcess {
public:
    void RefreshClothExtraDataCache(const Actor& actor);
private:
    ClothCache* AccessClothExtraDataCache(const Actor& actor) const;
};

struct CollectRootCloth {
    AIProcess& process;
    ClothArena& cloth;
};
struct CollectBipedCloth {
    ClothArena& cloth;
};
extern "C" void BSVisit_TraverseScenegraphAVObjects_lambda_c0f2f1cc(NiAVObject* root, const CollectRootCloth& visitor);
extern "C" void BSVisit_TraverseScenegraphAVObjects_lambda_6edc2712(NiAVObject* part, const CollectBipedCloth& visitor);

struct BIPOBJECT {
    unsigned char beforePartClone[0x30];
    NiAVObject* partClone;
    unsigned char afterPartClone[0x20];
};
class BipedAnim {
    unsigned char beforeObjects[0x10];
public:
    BIPOBJECT objects[44];
};

template <class T> class BSTSmartPointer {
public:
    T* get() const { return pointer; }
private:
    T* pointer;
};

class TESObjectREFR {
public:
    bool GetEditorDead() const;
    NiAVObject* Get3D(bool firstPerson) const { return vtable->get3D(this, firstPerson); }
    const BSTSmartPointer<BipedAnim>& GetBiped(bool firstPerson) const { return vtable->getBiped(this, firstPerson); }
private:
    struct VTable {
        void* beforeGet3D[0x458 / sizeof(void*)];
        NiAVObject* (*get3D)(const TESObjectREFR*, bool);
        void* beforeGetBiped[(0x508 - 0x460) / sizeof(void*)];
        const BSTSmartPointer<BipedAnim>& (*getBiped)(const TESObjectREFR*, bool);
    };
    const VTable* vtable;
};
class Actor : public TESObjectREFR {};

// src: PC_PDB_2019 0x140e78fb0
void AIProcess::RefreshClothExtraDataCache(const Actor& actor) {
    if (ClothCache* cache = AccessClothExtraDataCache(actor))
        cache->Clear();

    ClothArena localClothCache;
    NiAVObject* root = actor.Get3D(false);
    if (root) {
        CollectRootCloth visitor = {*this, localClothCache};
        BSVisit_TraverseScenegraphAVObjects_lambda_c0f2f1cc(root, visitor);
    }
    if (BipedAnim* biped = actor.GetBiped(false).get()) {
        for (unsigned int slot = 0; slot < 44; ++slot) {
            CollectBipedCloth visitor = {localClothCache};
            BSVisit_TraverseScenegraphAVObjects_lambda_6edc2712(biped->objects[slot].partClone, visitor);
        }
    }
    if (!localClothCache.Empty()) {
        ClothCache* cache = AccessClothExtraDataCache(actor);
        if (!cache && actor.GetEditorDead() && root) {
            EditorDeadClothCacheExtraData* extra = 0;
            if (void* memory = AllocateDefaultAlignedBytes(sizeof(EditorDeadClothCacheExtraData)))
                extra = EditorDeadClothCacheExtraData_ctor(static_cast<EditorDeadClothCacheExtraData*>(memory));
            root->AddExtraData(extra);
            cache = &extra->cache;
        }
        if (cache)
            localClothCache.CopyTo(*cache);
    }
}
}   // namespace ns_AIProcess_RefreshClothExtraDataCache

// @f4 0x140e797c0  game/ai/AIProcess_MiddleHigh.cpp:6305
namespace ns_AIProcess_AddPerkEntry {
extern "C" char MemoryManager_Instance_cbuffer[];
extern "C" unsigned int MemoryManager_Instance_uiinitFence;

class MemoryManager {
protected:
    static void UpdateInitState(char*, unsigned int*);

public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }
    void* Allocate(size_t size, unsigned int alignment, bool aligned);
};

class BGSPerkEntry {
public:
    enum PERK_ENTRY_TYPE { kQuest, kAbility, kEntryPoint };
    virtual bool CheckConditionFilters();
    virtual void GetFunctionData();
    virtual void SetFunctionData();
    virtual void SetRank();
    virtual PERK_ENTRY_TYPE GetType() const;
};

class BGSEntryPointPerkEntry : public BGSPerkEntry {
public:
    unsigned char GetEntryPoint() const { return entryPoint; }

private:
    char precedingFields[8];
    unsigned char entryPoint;
};

extern "C" bool BSTArrayBase_InsertUninitialized(BSTArrayBase&, const BSTArrayBase::IAllocatorFunctor&, void*, unsigned int,
                               unsigned int, unsigned int);
extern "C" int BGSPerk_PerkEntryPrioritySortFunction(BGSPerkEntry*, BGSPerkEntry*);

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray {
public:
    Allocator allocator;
    BSTArrayBase array;
};

template <class T, class Compare, class Allocator, class Key>
unsigned int FindFirstGreaterEqualSorted(const BSTArray<T, Allocator>&, const Key&, Compare&);

class AIPerkData {
public:
    AIPerkData();
    static void* operator new(size_t size) throw()
    {
        return MemoryManager::GetSingleton().Allocate(size, 0, false);
    }
    enum { kEntryPointCount = 158 };
    BSTArray<BGSPerkEntry*> entries[kEntryPointCount];
};

class MiddleLowProcessData {
public:
    char precedingFields[0x400];
    AIPerkData* perkData;
};

class AIProcess {
public:
    void AddPerkEntry(BGSPerkEntry* entry);

private:
    char precedingFields[8];
    MiddleLowProcessData* middleLow;
};

// src: PC_PDB_2019 0x140e797c0
void AIProcess::AddPerkEntry(BGSPerkEntry* apPerkEntry)
{
    BGSPerkEntry* const perkEntry = apPerkEntry;
    if (middleLow) {
        if (!middleLow->perkData)
            middleLow->perkData = new AIPerkData;
        if (perkEntry && perkEntry->GetType() == BGSPerkEntry::kEntryPoint) {
            const unsigned char point = static_cast<BGSEntryPointPerkEntry*>(perkEntry)->GetEntryPoint();
            if (point < AIPerkData::kEntryPointCount) {
                BSTArray<BGSPerkEntry*>& entries = middleLow->perkData->entries[point];
                const unsigned int index = FindFirstGreaterEqualSorted(entries, apPerkEntry, BGSPerk_PerkEntryPrioritySortFunction);
                if (index != static_cast<unsigned int>(-1)) {
                    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&entries.allocator);
                    if (BSTArrayBase_InsertUninitialized(entries.array, allocator, entries.allocator.data,
                                     entries.allocator.capacity, index, sizeof(perkEntry)))
                        new (static_cast<BGSPerkEntry**>(entries.allocator.data) + index) BGSPerkEntry*(perkEntry);
                }
            }
        }
    }
}
}   // namespace ns_AIProcess_AddPerkEntry

// @f4 0x140e7bea0  game/ai/AIProcess_MiddleHigh.cpp:5640
namespace ns_AIProcess_AddCommandedActor {

class ActiveEffect {
public:
    void Dispel(bool force);
    char beforeMagicItem[0x48];
    TESForm* magicItem;
};

struct CommandedActorData {
    uint32_t actorHandle;
    ActiveEffect* effect;
};

template<class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t Add(const T& item);
};

struct CommandedActorSearch {
    CommandedActorData* weakest;
    const CommandedActorData& candidate;
    bool alreadyCommanded;
};

extern "C" void BSTArray_ForEach_CommandedActorData(BSTArray<CommandedActorData>*, CommandedActorSearch*);

class TBO_InstanceData {
public:
    virtual ~TBO_InstanceData();
    long DecRef() { return _InterlockedDecrement(&refCount); }
private:
    volatile long refCount;
};

class BGSObjectInstance {
public:
    BGSObjectInstance(TESForm*, TBO_InstanceData*);
    ~BGSObjectInstance()
    {
        TBO_InstanceData* data = instanceData;
        if (data && data->DecRef() == 0)
            delete data;
    }
private:
    TESForm* object;
    TBO_InstanceData* instanceData;
};

class BGSEntryPoint {
public:
    enum ENTRY_POINT { kModMaxCommandedActors = 0x44 };
    static bool HandleEntryPoint(ENTRY_POINT, Actor*, ...);
};

class BGSSaveLoadGame {
public:
    bool IsLoading() const { return ((flags >> 1) & 1) != 0; }
private:
    char beforeFlags[0x360];
    uint32_t flags;
};

extern BGSSaveLoadGame* pSaveLoadGame;
extern "C" const uint32_t iMaxSummonedCreatures_uValue_str;
extern "C" const float real_3f000000;

class MiddleHighProcessData {
public:
    char beforeCommandedActors[0x108];
    BSTArray<CommandedActorData> commandedActors;
};

class AIProcess {
    void AddCommandedActor(CommandedActorData&, Actor*);
    void RemoveCommandedActor(CommandedActorData&);
    char beforeMiddleHigh[8];
    MiddleHighProcessData* middleHigh;
};

// src: PC_PDB_2019 0x140e7bea0
void AIProcess::AddCommandedActor(CommandedActorData& arCommandedActorData, Actor* apProcessOwner)
{
    if (!middleHigh)
        return;

    CommandedActorSearch searchFunctor = { nullptr, arCommandedActorData, false };
    BSTArray_ForEach_CommandedActorData(&middleHigh->commandedActors, &searchFunctor);
    if (searchFunctor.alreadyCommanded)
        return;

    if (!pSaveLoadGame->IsLoading()) {
        float fmaxCommandedCreatures = static_cast<float>(iMaxSummonedCreatures_uValue_str);
        BGSObjectInstance spellInstance(arCommandedActorData.effect ? arCommandedActorData.effect->magicItem : nullptr, nullptr);
        BGSEntryPoint::HandleEntryPoint(BGSEntryPoint::kModMaxCommandedActors, apProcessOwner, &spellInstance, &fmaxCommandedCreatures);
        const int whole = static_cast<int>(fmaxCommandedCreatures);
        const float roundedMaximum = static_cast<float>(whole + (fmaxCommandedCreatures - static_cast<float>(whole) >= real_3f000000));
        int excess = middleHigh->commandedActors.size - static_cast<int>(roundedMaximum) + 1;
        if (excess > 0) {
            CommandedActorData* weakest = searchFunctor.weakest;
            do {
                if (weakest) {
                    if (weakest->effect)
                        weakest->effect->Dispel(false);
                    RemoveCommandedActor(*weakest);
                }
                if (--excess) {
                    searchFunctor.weakest = nullptr;
                    searchFunctor.alreadyCommanded = false;
                    BSTArray_ForEach_CommandedActorData(&middleHigh->commandedActors, &searchFunctor);
                    weakest = searchFunctor.weakest;
                }
            } while (excess > 0);
        }
    }
    middleHigh->commandedActors.Add(arCommandedActorData);
}
}   // namespace ns_AIProcess_AddCommandedActor

// @f4 0x140e7d130  game/ai/AIProcess_MiddleHigh.cpp:7527
namespace ns_AIProcess_UpdateMiddleHigh_AIProcess_MiddleHigh {
class Actor;
class AIProcess;
class TESObjectREFR;
class TESPackage;
class TESWorldSpace;
struct Owner;

enum IO_TASK_PRIORITY : int;
enum SIT_SLEEP_STATE { kNotSittingOrSleeping = 0 };

class TESObjectCELL {
public:
    enum LoadState { kAttached = 4 };

    bool IsInterior() const { return (cellFlags & 1) != 0; }

    char cellData[0x40];
    unsigned short cellFlags;
    char cellStateData[2];
    unsigned char loadState;
};



class TESFileArray;
class TESObjectREFR {
public:
    enum { kActor = 0x41 };

    NiAVObject* Get3D() const { return dispatch->get3D(this); }
    void Set3D(NiAVObject* object, bool update) { dispatch->set3D(this, object, update); }
    bool IsDeleted() const { return deleted; }
    bool IsDisabled() const { return disabled; }
    void DecRefCount() { handleRef.DecRefCount(); }

    TESWorldSpace* GetWorldspace();
    float GetDistanceSqFromReference(const TESObjectREFR*, bool, bool, bool) const;
    static void MoveRefToNewSpace(TESObjectREFR*, TESObjectCELL*, TESWorldSpace*);

protected:
    struct Dispatch {
        void* beforeSet3D[0x440 / sizeof(void*)];
        void (*set3D)(TESObjectREFR*, NiAVObject*, bool);
        void* beforeGet3D[(0x460 - 0x448) / sizeof(void*)];
        NiAVObject* (*get3D)(const TESObjectREFR*);
        void* beforeSetPosition[(0x650 - 0x468) / sizeof(void*)];
        void (*setPosition)(TESObjectREFR*, const NiPoint3&, bool);
        void* killDying;
        void (*resurrect)(Actor*, bool, bool);
    };

    const Dispatch* dispatch;
    const TESFileArray* sourceFiles;
    unsigned int : 5;
    unsigned int deleted : 1;
    unsigned int : 5;
    unsigned int disabled : 1;
    unsigned int : 20;
    char formIdentity[0xc];
    BSHandleRefObject handleRef;
    char referenceData[0x88];

public:
    TESObjectCELL* parentCell;
    NiPoint3 rotation;
    float rotationAlignment;
    NiPoint3 position;
    char referenceTail[0x34];
};

static_assert(sizeof(TESObjectREFR) == 0x110, "Reference layout");

// The handle manager writes one owning pointer into its output slot.
template <class T>
class NiPointer {
public:
    NiPointer() : pointer(nullptr) {}
    T* get() const { return pointer; }

private:
    NiPointer(const NiPointer&);
    NiPointer& operator=(const NiPointer&);
    T* pointer;
};

class ResolvedReference {
public:
    explicit ResolvedReference(TESObjectREFR* value) : pointer(value) {}
    ~ResolvedReference() { if (pointer) pointer->DecRefCount(); }

    TESObjectREFR* get() const { return pointer; }
    TESObjectREFR* operator->() const { return pointer; }

private:
    ResolvedReference(const ResolvedReference&);
    ResolvedReference& operator=(const ResolvedReference&);

    TESObjectREFR* pointer;
};

template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle {
protected:
    unsigned int bits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    bool HasValue() const { return this->bits != 0; }
    const unsigned int* GetUntypedHandle() const { return &this->bits; }
};

typedef BSPointerHandle<TESObjectREFR> ObjectRefHandle;
struct SmartPtr {
    TESObjectREFR* pointer;
};
bool ResolveHandle(const unsigned int*, SmartPtr&);

inline void ResolveCurrentTarget(const ObjectRefHandle& handle, SmartPtr& result)
{
    result.pointer = nullptr;
    ResolveHandle(handle.GetUntypedHandle(), result);
}

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& result);
};

typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> RefrHandleManager;

class ActorState {
public:
    enum LifeState { kUnconscious = 3, kRecycle = 5 };

    LifeState GetLifeState() const { return static_cast<LifeState>(lifeState); }
    SIT_SLEEP_STATE GetSitSleepState() const { return dispatch->getSitSleepState(this); }

private:
    struct Dispatch {
        void* beforeGetSitSleepState[0x120 / sizeof(void*)];
        SIT_SLEEP_STATE (*getSitSleepState)(const ActorState*);
    };

    const Dispatch* dispatch;
    unsigned int : 17;
    unsigned int lifeState : 4;
    unsigned int : 11;
    unsigned int actionFlags;
};

class Actor : public TESObjectREFR {
public:
    ObjectRefHandle GetCurrentTarget();
    void SetCurrentTarget(TESObjectREFR*);
    void AlertAccompanyToPackageChange();
    TESPackage* GetCurrentPackage() const;
    void SetRunOnceExtraPackage(TESPackage*, char);

    void SetPosition(const NiPoint3& point, bool update) { dispatch->setPosition(this, point, update); }
    void Resurrect(bool resetInventory, bool attach3D) { dispatch->resurrect(this, resetInventory, attach3D); }

    char magicTargetData[0x18];
    ActorState actorState;
    char actorData[0x1c8];
    AIProcess* currentProcess;
};

class TES {
public:
    bool IsCellLoaded(TESObjectCELL*, bool);
    IO_TASK_PRIORITY GetCellPriority(const TESObjectCELL*, NiPoint3*);
};

class ModelLoader {
public:
    void QueueReference(TESObjectREFR*, IO_TASK_PRIORITY, bool);
};

class PlayerCharacter : public Actor {
public:
    bool IsPlayerFollower(Actor*);
    int GetNumberOfFollowers();
};


struct PackageSchedule {
    char dateAndTime[8];
    int duration;
};

class TESUseWeaponPackageData {
public:
    void* dispatch;
    bool repeat;
};

enum PROCEDURE {
    kTravel = 0,
    kActivate = 2,
    kAcquire = 3,
    kEat = 5,
    kFollow = 6,
    kEscort = 7,
    kAlarm = 8,
    kFlee = 9,
    kDialogue = 11,
    kTravelToTarget = 12,
    kActivateTarget = 13,
    kPursue = 14,
    kStartEscort = 16,
    kGetUp = 21,
    kNotify = 25,
    kFollowWithoutAdvance = 26,
    kUseItem = 27,
    kAmbushWait = 29,
    kFleeNonCombat = 33,
    kRemoveWorn = 34,
    kAvoidArea = 38,
    kAdvanceTwice = 40,
    kDialogueActivate = 48,
    kUseItemAtTarget = 49,
    kMovementBlocked = 50,
    kCustom = 52,
    kLand = 53,
    kDone = 55,
};

enum PACKAGE_PROCEDURE_TYPE {
    kNoProcedureType = -1,
    kCustomProcedureType = 33,
    kUseWeaponProcedureType = 36,
    kCustomInterruptProcedureType = 46,
    kCustomProcedureType48 = 48,
    kCustomProcedureType49 = 49,
};

class TESPackage {
public:
    enum PackageType { kFollowPackage = 1, kEatPackage = 3, kSleepPackage = 4, kTravelPackage = 6 };
    enum PackageFlag { kWaiting = 1 << 16 };

    bool IsWaiting() const { return (packageFlags & kWaiting) != 0; }
    const PackageTarget* GetPackageTarget() const { return target; }
    PackageSchedule* GetSchedule() { return &schedule; }
    bool IsActorAtLocation(Actor* actor, bool testFullDistance, float radius, bool checkCell)
    {
        return dispatch->isActorAtLocation(this, actor, testFullDistance, radius, checkCell);
    }

    bool GetIsCreated();
    bool IsInterruptPackage();
    bool GetOncePerDay();
    void SetWaiting(bool);

    struct Dispatch {
        void* beforeIsActorAtLocation[0x250 / sizeof(void*)];
        bool (*isActorAtLocation)(TESPackage*, Actor*, bool, float, bool);
    };

    const Dispatch* dispatch;
    char formData[0x18];
    unsigned int packageFlags;
    unsigned char packageType;
    char packageData[0x1b];
    PackageTarget* target;
    char beforeSchedule[8];
    PackageSchedule schedule;
    char procedureData[0x64];
    PACKAGE_PROCEDURE_TYPE procedureType;
};

class ActorPackage {
public:
    void Clear(Actor&);
    TESPackage* GetPackage() const { return package; }

    BSSpinLock lock;
    TESPackage* package;
    char runtimeState[0x38];
};

struct MiddleHighProcessData {
    char beforeInterruptPackage[0x60];
    ActorPackage interruptPackage;
    char beforeFurnitureState[0x496 - 0xa8];
    unsigned short furnitureState;
};

extern "C" char MemoryManager_Instance_cbuffer[];
extern "C" unsigned int MemoryManager_Instance_uiinitFence;

class MemoryManager {
    friend class AIProcess;

protected:
    static void UpdateInitState(char*, unsigned int*);

public:
    void Deallocate(void*, bool);
};

extern TES* tes_2;
extern ModelLoader* BSTSingletonSDMBase_pinstanceS_ModelLoader;
extern PlayerCharacter* pPlayer_2;
extern Calendar* BSTSingletonSDMBase_pinstanceS_Calendar;
extern float appTimer_fDelta;
extern "C" const float real_bf800000;
extern const PROCEDURE* const Procedure_Action[];
extern SettingT<GameSettingCollection> fAIEscortWaitDistanceInterior;
extern SettingT<GameSettingCollection> fAIEscortWaitDistanceExterior;
extern SettingT<GameSettingCollection> iNumberActorsAllowedToFollowPlayer;

extern "C" TESPackage* AIProcess_GetPackageThatIsRunning_2(AIProcess*); // Get the effective package, including an interrupt package.
extern "C" bool Actor_IsPathingComplete(const Actor*); // Query whether the actor's pathing is complete.
extern "C" bool Actor_IsWaitingOnPath(const Actor*); // Query the actor mover's active path state.
extern "C" TESUseWeaponPackageData* TESPackage_GetPatrolPackageData(TESPackage*); // Get existing use-weapon package data.
extern "C" char Calendar_GetDay(const Calendar*); // Day of the month.
extern "C" void BSSimpleList_ObjectstoAcquire_Remove(BSSimpleList<ObjectstoAcquire*>*, ObjectstoAcquire* const&,
                             void (*)(BSSimpleList<ObjectstoAcquire*>*, void*), void*); // BSSimpleList::Remove
extern "C" void BSSimpleList_TESObjectREFR_RemoveAll(BSSimpleList<TESObjectREFR*>*,
                             void (*)(BSSimpleList<TESObjectREFR*>*, void*), void*); // BSSimpleList::RemoveAll
Owner* ReleaseOwner(Owner*, unsigned int);
void SetByteBitAtDEMask20(unsigned char*, bool);

class AIProcess {
public:
    bool CheckforNewPackage(Actor*, bool);
    void ClearCurrentDataforProcess(Actor*);
    TESObjectREFR* SetLocationForPackage(Actor*, bool);
    void ResetTarget(Actor*);
    void UpdateTimers(Actor&, float);
    bool CanProcessPackage(Actor*, TESPackage*) const;
    int GetProcedureIndexRunning() const;
    void ProcessTravel(Actor*, bool, bool, int, bool);
    void AddToProcedureIndexRunning(Actor*, int);
    void ProcessRemoveWorn(Actor*, bool);
    bool SetTargetForPackage(Actor*);
    void CreateFollowforEscort(Actor*, TESPackage*);
    bool ProcessGetUp(Actor*);
    void ProcessFollow(Actor*, bool, int, bool);
    void ProcessPursue(Actor*, int);
    void ProcessFlee(Actor*);
    bool IsPackageDoneOnce() const;
    void PackageDone(Actor*, TESPackage*);
    void SetCurrentActionComplete(bool);
    void ClearCurrentPackage(Actor&);
    void ClearTarget();
    void SetEvalTimer(float);
    void SetProcedureEvalTimer(float);
    void SetupNewPackage();
    void ComputeLastTimeProcessed();
    void HandleExtraArrow3DUpdate(Actor*, bool);

private:
    void UpdateMiddleHigh(Actor*);
    void UpdateAnimGraphEventTimeout(Actor&, float);
    void ProcessAvoidArea_Low(Actor*);
    bool ProcessActivate_MiddleHigh(Actor*, bool);
    void ProcessLand_Low(Actor*);
    void ProcessAmbushWait_Low(Actor*);
    void ProcessNotify(Actor*);
    void ProcessFleeNonCombat_MiddleHigh(Actor*);
    void ProcessAcquire_MiddleHigh(Actor*);
    bool ProcessUseItem_Low_Generic(Actor*);
    void ProcessFollow_MiddleHigh(Actor*, bool, int);
    void ProcessEat_MiddleHigh(Actor&);
    void ProcessEscort_MiddleHigh(Actor*);
    void ProcessDialogue_MiddleHigh(Actor*);
    bool ProcessDialogueActivate_MiddleHigh(Actor*);
    void ProcessAlarm_MiddleHigh(Actor*);
    void ProcessCustom(Actor*, bool, bool, float);
    void ProcessMovementBlocked(Actor*);

    MiddleLowProcessData* middleLow;
    MiddleHighProcessData* middleHigh;
    HighProcessData* high;
    ActorPackage currentPackage;
    char packageData[8];
    BSSimpleList<ObjectstoAcquire*> objectsToAcquire;
    BSSimpleList<TESObjectREFR*> acquiredReferences;
    Owner* activationData;
    char processData[0x2c];
    ObjectRefHandle packageTarget;
};

// src: PC_PDB_2019 0x140e7d130
void AIProcess::UpdateMiddleHigh(Actor* apActor)
{
    if (!apActor)
        return;
    if (!apActor->Get3D() || apActor->IsDeleted() || apActor->IsDisabled() || !apActor->parentCell ||
        apActor->parentCell->loadState != TESObjectCELL::kAttached || apActor->actorState.GetLifeState() == ActorState::kUnconscious) {
        ComputeLastTimeProcessed();
        return;
    }

    if (apActor->actorState.GetLifeState() == ActorState::kRecycle) {
        SmartPtr resolvedTarget;
        ResolveCurrentTarget(apActor->GetCurrentTarget(), resolvedTarget);
        apActor->SetCurrentTarget(nullptr);
        const ResolvedReference target(resolvedTarget.pointer);
        if (target.get()) {
            apActor->SetPosition(target->position, true);
            TESObjectCELL* targetCell = target->parentCell;
            TESWorldSpace* targetWorld = target->GetWorldspace();
            TESObjectREFR::MoveRefToNewSpace(apActor, targetCell, targetWorld);
        }
        apActor->Resurrect(true, true);
        if (middleHigh)
            middleHigh->furnitureState = 0;
        TESObjectCELL* cell = apActor->parentCell;
        if (cell && tes_2->IsCellLoaded(cell, false)) {
            apActor->Set3D(nullptr, true);
            ModelLoader* loader = BSTSingletonSDMBase_pinstanceS_ModelLoader;
            loader->QueueReference(apActor, tes_2->GetCellPriority(cell, nullptr), false);
        }
        return;
    }

    const bool changedPackage = CheckforNewPackage(apActor, false);
    TESPackage* package = AIProcess_GetPackageThatIsRunning_2(this);
    if (changedPackage || (!package && !Actor_IsPathingComplete(apActor)))
        ClearCurrentDataforProcess(apActor);
    package = AIProcess_GetPackageThatIsRunning_2(this);
    ResetTarget(apActor);
    if (changedPackage) {
        apActor->AlertAccompanyToPackageChange();
        SetLocationForPackage(apActor, false);
    }
    UpdateTimers(*apActor, appTimer_fDelta);
    UpdateAnimGraphEventTimeout(*apActor, appTimer_fDelta);

    if (package && package->procedureType != kNoProcedureType && !package->IsWaiting() && CanProcessPackage(apActor, package)) {
        const PACKAGE_PROCEDURE_TYPE procedureType = package->procedureType;
        const int procedureIndex = GetProcedureIndexRunning();
        switch (Procedure_Action[procedureType][procedureIndex]) {
        case kTravel:
            ProcessTravel(apActor, changedPackage, true, TESObjectREFR::kActor, false);
            break;
        case kAvoidArea:
            ProcessAvoidArea_Low(apActor);
            break;
        case kActivate:
            ProcessActivate_MiddleHigh(apActor, true);
            break;
        case kAdvanceTwice:
            AddToProcedureIndexRunning(apActor, 2);
            break;
        case kLand:
            ProcessLand_Low(apActor);
            break;
        case kAmbushWait:
            ProcessAmbushWait_Low(apActor);
            break;
        case kNotify:
            ProcessNotify(apActor);
            break;
        case kRemoveWorn:
            ProcessRemoveWorn(apActor, true);
            break;
        case kFleeNonCombat:
            ProcessFleeNonCombat_MiddleHigh(apActor);
            break;
        case kAcquire:
            ProcessAcquire_MiddleHigh(apActor);
            break;
        case kUseItem:
        case kUseItemAtTarget:
            ProcessUseItem_Low_Generic(apActor);
            break;
        case kFollowWithoutAdvance:
            ProcessFollow_MiddleHigh(apActor, true, -1);
            break;
        case kStartEscort: {
            if (!packageTarget.HasValue()) {
                SetTargetForPackage(apActor);
                if (!packageTarget.HasValue()) {
                    AddToProcedureIndexRunning(apActor, 1);
                    Actor_IsPathingComplete(apActor);
                }
            }
            NiPointer<TESObjectREFR> resolvedTarget;
            RefrHandleManager::GetSmartPointer(packageTarget, resolvedTarget);
            const ResolvedReference target(resolvedTarget.get());
            if (target.get() != pPlayer_2)
                CreateFollowforEscort(apActor, package);
            AddToProcedureIndexRunning(apActor, 1);
            break;
        }
        case kTravelToTarget: {
            NiPointer<TESObjectREFR> resolvedTarget;
            RefrHandleManager::GetSmartPointer(packageTarget, resolvedTarget);
            TESObjectREFR* targetRef = resolvedTarget.get();
            if (!targetRef) {
                SetTargetForPackage(apActor);
                RefrHandleManager::GetSmartPointer(packageTarget, resolvedTarget);
                targetRef = resolvedTarget.get();
            }
            const ResolvedReference target(targetRef);
            if (!target.get() || target->IsDeleted())
                AddToProcedureIndexRunning(apActor, 1);
            if (!package->IsWaiting()) {
                if (apActor->GetCurrentPackage()->packageType == TESPackage::kFollowPackage) {
                    const PackageTarget* followTarget = currentPackage.GetPackage()->GetPackageTarget();
                    const float radius = static_cast<float>(followTarget->GetTargValue());
                    const float distanceSquared = apActor->GetDistanceSqFromReference(target.get(), false, false, true);
                    if (!(distanceSquared > radius * radius))
                        AddToProcedureIndexRunning(apActor, 1);
                } else {
                    int targetDistance = package->target->GetTargValue();
                    if (targetDistance <= 0)
                        targetDistance = 200;
                    const float radius = apActor->parentCell->IsInterior() ? fAIEscortWaitDistanceInterior.uValue.f :
                        static_cast<float>(targetDistance) * fAIEscortWaitDistanceExterior.uValue.f;
                    const float distanceSquared = apActor->GetDistanceSqFromReference(target.get(), false, false, true);
                    if (!(distanceSquared > radius * radius * 0.25f))
                        AddToProcedureIndexRunning(apActor, 1);
                }
            } else if (!pPlayer_2->IsPlayerFollower(apActor)) {
                const int followerLimit = iNumberActorsAllowedToFollowPlayer.uValue.i;
                if (pPlayer_2->GetNumberOfFollowers() < followerLimit)
                    package->SetWaiting(false);
            }
            break;
        }
        case kGetUp:
            ProcessGetUp(apActor);
            if (apActor->actorState.GetSitSleepState() == kNotSittingOrSleeping)
                AddToProcedureIndexRunning(apActor, 1);
            break;
        case kActivateTarget:
            ProcessActivate_MiddleHigh(apActor, false);
            break;
        case kEat:
            ProcessEat_MiddleHigh(*apActor);
            break;
        case kFollow:
            ProcessFollow(apActor, true, -1, false);
            break;
        case kEscort:
            ProcessEscort_MiddleHigh(apActor);
            break;
        case kDialogue:
            ProcessDialogue_MiddleHigh(apActor);
            break;
        case kDialogueActivate:
            ProcessDialogueActivate_MiddleHigh(apActor);
            break;
        case kAlarm:
            ProcessAlarm_MiddleHigh(apActor);
            break;
        case kPursue:
            ProcessPursue(apActor, 0);
            break;
        case kFlee:
            ProcessFlee(apActor);
            break;
        case kCustom:
            ProcessCustom(apActor, changedPackage, false, appTimer_fDelta);
            break;
        case kMovementBlocked:
            ProcessMovementBlocked(apActor);
            break;
        case kDone: {
            if (!IsPackageDoneOnce() && !package->GetIsCreated() && package->IsInterruptPackage()) {
                PackageDone(apActor, package);
                SetByteBitAtDEMask20(reinterpret_cast<unsigned char*>(this), true);
            }
            if (package->procedureType == kUseWeaponProcedureType) {
                const PackageSchedule* schedule = package->GetSchedule();
                if (schedule && static_cast<float>(schedule->duration) > 0.0f)
                    return;
                const TESUseWeaponPackageData* weaponData = TESPackage_GetPatrolPackageData(package);
                if (weaponData && !weaponData->repeat) {
                    SetCurrentActionComplete(true);
                    ClearCurrentDataforProcess(apActor);
                    ClearCurrentPackage(*apActor);
                    CheckforNewPackage(apActor, true);
                }
                return;
            }
            const unsigned char packageType = package->packageType;
            if (packageType == TESPackage::kEatPackage || packageType == TESPackage::kSleepPackage ||
                (packageType == TESPackage::kTravelPackage && !package->IsActorAtLocation(apActor, false, real_bf800000, false))) {
                AddToProcedureIndexRunning(apActor, -1);
                return;
            }
            switch (package->procedureType) {
            case kCustomProcedureType:
            case kCustomInterruptProcedureType:
            case kCustomProcedureType48:
            case kCustomProcedureType49:
                ProcessCustom(apActor, changedPackage, true, appTimer_fDelta);
                break;
            default:
                break;
            }
            if (package->GetOncePerDay())
                apActor->SetRunOnceExtraPackage(package, Calendar_GetDay(BSTSingletonSDMBase_pinstanceS_Calendar));
            if (package->schedule.duration != 0)
                break;

            ClearTarget();
            if (middleHigh && middleHigh->interruptPackage.package) {
                TESPackage* interrupt = middleHigh->interruptPackage.package;
                middleHigh->interruptPackage.Clear(*apActor);
                SetEvalTimer(0.0f);
                SetProcedureEvalTimer(0.0f);
                if (interrupt)
                    SetupNewPackage();
            } else if (currentPackage.package->GetIsCreated()) {
                ClearCurrentPackage(*apActor);
                Actor_IsPathingComplete(apActor);
            }
            if (activationData)
                ReleaseOwner(activationData, 1);
            activationData = nullptr;
            while (objectsToAcquire.m_pkNext || objectsToAcquire.m_item) {
                ObjectstoAcquire* pobj = objectsToAcquire.m_item;
                if (pobj)
                    ReleaseOwner(reinterpret_cast<Owner*>(pobj), 1);
                BSSimpleList_ObjectstoAcquire_Remove(&objectsToAcquire, pobj, nullptr, nullptr);
            }
            while (acquiredReferences.m_pkNext) {
                BSSimpleList<TESObjectREFR*>* next = acquiredReferences.m_pkNext->m_pkNext;
                acquiredReferences.m_pkNext->m_pkNext = nullptr;
                BSSimpleList<TESObjectREFR*>* entry = acquiredReferences.m_pkNext;
                if (entry) {
                    BSSimpleList_TESObjectREFR_RemoveAll(entry, nullptr, nullptr);
                    if (MemoryManager_Instance_uiinitFence != 2)
                        MemoryManager::UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                    reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer)->Deallocate(entry, false);
                }
                acquiredReferences.m_pkNext = next;
            }
            acquiredReferences.m_item = nullptr;
            break;
        }
        }
    }

    if (!Actor_IsWaitingOnPath(apActor))
        apActor->currentProcess->ComputeLastTimeProcessed();
    HandleExtraArrow3DUpdate(apActor, false);
}
}   // namespace ns_AIProcess_UpdateMiddleHigh_AIProcess_MiddleHigh

// @f4 0x140e7dbd0  game/ai/AIProcess_MiddleHigh.cpp:9097
namespace ns_AIProcess_UpdateMiddleHigh_float {
class Actor;
class TESPackage;
class TESFileArray;
struct Owner;

class TESForm {
public:
    virtual ~TESForm();

    bool IsDeleted() const { return ((formFlags >> 5) & 1) != 0; }
    uint8_t GetFormType() const { return formType; }

    enum { kActor = 0x41 };

private:
    const TESFileArray* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
    uint8_t formPadding[5];
};



class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    bool IsFurniture() const;
    Actor* AsActor();

private:
    uint8_t referenceData[0x110 - 0x30];
};


enum SIT_SLEEP_STATE { kNotSittingOrSleeping = 0 };
enum PROCESS_TYPE { kMiddleHighProcess = 1 };

class ActorState {
public:
    SIT_SLEEP_STATE GetSitSleepState() const { return methods->getSitSleepState(this); }

private:
    struct Methods {
        void* beforeGetSitSleepState[0x120 / sizeof(void*)];
        SIT_SLEEP_STATE (*getSitSleepState)(const ActorState*);
    };
    const Methods* methods;
    uint32_t movementFlags;
    uint32_t actionFlags;
};

class AIProcess;

class Actor : public TESObjectREFR, public MagicTarget {
public:
    TESPackage* GetCurrentPackage() const;
    PROCESS_TYPE GetCurrentProcessType() const;
    void StopInteractingQuick(bool, bool, bool);
    void SetRunOnceExtraPackage(TESPackage*, char);
    void RemoveExtraArrows3D();

    SIT_SLEEP_STATE GetSitSleepState() const { return actorState.GetSitSleepState(); }
    AIProcess* GetCurrentProcess() const { return currentProcess; }

    ActorState actorState;

private:
    uint8_t beforeCurrentProcess[0x300 - 0x138];
    AIProcess* currentProcess;
};

inline Actor* TESObjectREFR::AsActor()
{
    return GetFormType() == kActor ? static_cast<Actor*>(this) : nullptr;
}

// GetSmartPointer writes a retained reference into this ABI output slot.
// RetainedReference owns the resolved pointer for the rest of the procedure.
template <class T>
class NiPointer {
public:
    NiPointer() : ptr(nullptr) {}
    T* get() const { return ptr; }

private:
    NiPointer(const NiPointer&);
    NiPointer& operator=(const NiPointer&);
    T* ptr;
};

class RetainedReference {
public:
    explicit RetainedReference(TESObjectREFR* reference) : reference(reference) {}
    ~RetainedReference()
    {
        if (reference)
            reference->DecRefCount();
    }

private:
    RetainedReference(const RetainedReference&);
    RetainedReference& operator=(const RetainedReference&);
    TESObjectREFR* reference;
};

template <unsigned IndexBits, unsigned AgeBits>
class BSUntypedPointerHandle {
    uint32_t value;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5>>
class BSPointerHandle : public Handle {};


template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T>&, NiPointer<T>&);
};

typedef BSPointerHandle<TESObjectREFR> ObjectRefHandle;
typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> ObjectRefHandleManager;

class PackageLocation {
public:
    TESObjectREFR* GetLocReference() const;
};

enum PROCEDURE {
    kTravel = 0,
    kWander = 1,
    kActivate = 2,
    kSleep = 4,
    kEat = 5,
    kFollow = 6,
    kEscort = 7,
    kAlarm = 8,
    kFlee = 9,
    kDialogue = 11,
    kTravelToTarget = 12,
    kActivateTarget = 13,
    kPursue = 14,
    kSkipToCustom = 17,
    kGetUp = 21,
    kAdvance = 22,
    kNotify = 25,
    kFollowWithoutAdvance = 26,
    kUseItem = 27,
    kWaitWithoutProcessing = 32,
    kRemoveWorn = 34,
    kAvoidArea = 38,
    kAdvanceTwice = 40,
    kGuard = 46,
    kUseItemAtTarget = 49,
    kMovementBlocked = 50,
    kCustom = 52,
    kLand = 53,
    kDone = 55
};

enum PACKAGE_PROCEDURE_TYPE {
    kNoProcedureList = -1,
    kTravelOnly = 0,
    kTravelThenAcquire = 3
};

class TESPackage : public TESForm {
public:
    enum PackageType { kEscortPackage = 2, kEatPackage = 3, kSleepPackage = 4, kTravelPackage = 6 };

    bool GetOncePerDay();
    bool GetIsCreated();
    bool IsInterruptPackage();
    unsigned int GetLocationRadius(Actor*);

    bool IsActorAtLocation(Actor* actor, bool fullTest, float radius, bool useLinkedLocation)
    {
        return GetPackageMethods().isActorAtLocation(this, actor, fullTest, radius, useLinkedLocation);
    }
    bool IsActorAtRefTarget(Actor* actor, int radius)
    {
        return GetPackageMethods().isActorAtRefTarget(this, actor, radius);
    }
    bool IsWaiting() const { return (packageFlags & (1u << 16)) != 0; }

    uint32_t packageFlags;
    uint8_t packageType;
    uint8_t beforeLocation[0x38 - 0x25];
    PackageLocation* location;
    uint8_t beforeDuration[0x58 - 0x40];
    int duration;
    uint8_t beforeProcedureType[0xc0 - 0x5c];
    PACKAGE_PROCEDURE_TYPE procedureType;

private:
    struct PackageMethods {
        void* beforeIsActorAtLocation[0x250 / sizeof(void*)];
        bool (*isActorAtLocation)(TESPackage*, Actor*, bool, float, bool);
        void* betweenLocationAndTarget;
        bool (*isActorAtRefTarget)(TESPackage*, Actor*, int);
    };
    const PackageMethods& GetPackageMethods() const { return **reinterpret_cast<const PackageMethods* const*>(this); }
};

extern "C" char MemoryManager_Instance_cbuffer[];
extern "C" unsigned int MemoryManager_Instance_uiinitFence;

class MemoryManager {
    friend class AIProcess;

protected:
    static void UpdateInitState(char*, unsigned int*);

public:
    void Deallocate(void*, bool);
};

typedef BSSimpleList<ObjectstoAcquire*> AcquireList;
typedef BSSimpleList<TESObjectREFR*> ReferenceList;

// The shared list layout does not declare Remove or RemoveAll.
extern "C" void BSSimpleList_ObjectstoAcquire_Remove(AcquireList*, ObjectstoAcquire* const&, void (*)(AcquireList*, void*), void*);
extern "C" void BSSimpleList_TESObjectREFR_RemoveAll(ReferenceList*, void (*)(ReferenceList*, void*), void*);
Owner* ReleaseOwner(Owner*, unsigned int);
bool HasOptionalByteAt10Offset577(const uint8_t* const*);

class AIProcess {
public:
    bool CheckforNewPackage(Actor*, bool);
    void ResetTarget(Actor*);
    bool CanProcessPackage(Actor*, TESPackage*) const;
    int GetProcedureIndexRunning() const;
    void ProcessTravel(Actor*, bool, bool, int, bool);
    bool ProcessActivateOneHour(Actor*);
    void AddToProcedureIndexRunning(Actor*, int);
    void ProcessRemoveWorn(Actor*, bool);
    bool SetTargetForPackage(Actor*);
    void CreateFollowforEscort(Actor*, TESPackage*);
    void ProcessPursue(Actor*, int);
    void ProcessFlee(Actor*);
    void ClearTarget();
    void ClearRunOncePackage(Actor&);
    void LoadPackageFromExtraData(Actor*);
    void ClearCurrentPackage(Actor&);
    void ComputeLastTimeProcessed();

private:
    void UpdateMiddleHigh(Actor*, float);
    void ProcessAvoidArea_Low(Actor*);
    void ProcessDialogue_MiddleHigh(Actor*);
    void ProcessNotify(Actor*);
    void ProcessMovementBlocked(Actor*);
    bool ProcessFollowOneHour_MiddleHigh(Actor*, bool);
    void ProcessLand_Low(Actor*);
    bool ProcessUseItem_Low_Generic(Actor*);
    bool ProcessEatOneHour_MiddleHigh(Actor*);
    bool ProcessEscortOneHour_MiddleHigh(Actor*);
    void ProcessAlarm_MiddleHigh(Actor*);
    void ProcessCustom(Actor*, bool, bool, float);

    MiddleLowProcessData* middleLow;
    MiddleHighProcessData* middleHigh;
    uint8_t beforeCurrentPackage[0x20 - 0x10];
    TESPackage* currentPackage;
    uint8_t beforeAcquireList[0x68 - 0x28];
    AcquireList objectsToAcquire;
    ReferenceList acquiredReferences;
    Owner* activationData;
    uint8_t beforeActivationTarget[0xa8 - 0x90];
    TESObjectREFR* activationTarget;
    uint8_t beforeTargetHandle[0xbc - 0xb0];
    ObjectRefHandle targetHandle;
    ObjectRefHandle locationHandle;
};

extern "C" const PROCEDURE* const Procedure_Action[];
extern "C" Actor* pPlayer_2;
extern "C" Calendar* BSTSingletonSDMBase_pinstanceS_Calendar;
extern "C" bool TESObjectREFR_GetRefPersists(const TESForm* form);
extern "C" TESPackage* AIProcess_GetPackageThatIsRunning_2(AIProcess* process);
extern "C" TESPackage* AIProcess_GetRunOncePackage_AIProcess_MiddleHigh_2(AIProcess* process);
extern "C" PROCESS_TYPE Actor_GetProcessLevel(const Actor* actor);
extern "C" char Calendar_GetDay(const Calendar* calendar);
extern "C" bool Actor_IsPathingComplete(const Actor* actor);
extern "C" bool Actor_IsWaitingOnPath(const Actor* actor);

// src: PC_PDB_2019 0x140e7dbd0
void AIProcess::UpdateMiddleHigh(Actor* apActor, float afTimeDelta)
{
    bool advance = true;
    if (TESObjectREFR_GetRefPersists(apActor)) {
        CheckforNewPackage(apActor, true);
        TESPackage* package = AIProcess_GetPackageThatIsRunning_2(this);
        ResetTarget(apActor);
        if (package && package->procedureType != kNoProcedureList && !package->IsWaiting() &&
            CanProcessPackage(apActor, package)) {
            while (advance) {
                const PACKAGE_PROCEDURE_TYPE procedureType = package->procedureType;
                const int procedureIndex = GetProcedureIndexRunning();
                switch (Procedure_Action[procedureType][procedureIndex]) {
                case kTravel: {
                    TESObjectREFR* location = nullptr;
                    NiPointer<TESObjectREFR> spgeneric;
                    ObjectRefHandleManager::GetSmartPointer(locationHandle, spgeneric);
                    if (package->location)
                        location = package->location->GetLocReference();
                    TESObjectREFR* resolvedLocation = spgeneric.get();
                    const RetainedReference retainedLocation(resolvedLocation);
                    if (resolvedLocation && !AIProcess_GetRunOncePackage_AIProcess_MiddleHigh_2(this))
                        location = resolvedLocation;
                    const ActorState& state = apActor->actorState;
                    if (state.GetSitSleepState() != kNotSittingOrSleeping &&
                        !apActor->GetCurrentPackage()->IsActorAtLocation(apActor, false, -1.0f, false) && middleHigh)
                        apActor->StopInteractingQuick(true, true, true);
                    ProcessTravel(apActor, true, true, -1, false);
                    advance = state.GetSitSleepState() == kNotSittingOrSleeping && apActor->GetCurrentPackage() &&
                              apActor->GetCurrentPackage()->packageType != TESPackage::kTravelPackage &&
                              apActor->GetCurrentPackage()->IsActorAtLocation(apActor, false, -1.0f, false) &&
                              Actor_GetProcessLevel(apActor) == kMiddleHighProcess && (!location || !location->IsFurniture());
                    break;
                }
                case kActivate:
                    advance = ProcessActivateOneHour(apActor);
                    break;
                case kAvoidArea:
                    ProcessAvoidArea_Low(apActor);
                    advance = false;
                    break;
                case kDialogue:
                    ProcessDialogue_MiddleHigh(apActor);
                    advance = false;
                    break;
                case kAdvanceTwice:
                    AddToProcedureIndexRunning(apActor, 2);
                    break;
                case kGetUp:
                    if (middleHigh)
                        apActor->StopInteractingQuick(true, true, true);
                    AddToProcedureIndexRunning(apActor, 1);
                    break;
                case kAdvance:
                    AddToProcedureIndexRunning(apActor, 1);
                    advance = false;
                    break;
                case kNotify:
                    ProcessNotify(apActor);
                    advance = false;
                    break;
                case kMovementBlocked:
                    ProcessMovementBlocked(apActor);
                    advance = false;
                    break;
                case kRemoveWorn:
                    ProcessRemoveWorn(apActor, true);
                    advance = false;
                    break;
                case kFollowWithoutAdvance:
                    ProcessFollowOneHour_MiddleHigh(apActor, true);
                    advance = false;
                    break;
                case kLand:
                    ProcessLand_Low(apActor);
                    advance = false;
                    break;
                case kUseItem:
                case kUseItemAtTarget:
                    ProcessUseItem_Low_Generic(apActor);
                    advance = false;
                    break;
                case kTravelToTarget: {
                    NiPointer<TESObjectREFR> sptarget;
                    ObjectRefHandleManager::GetSmartPointer(targetHandle, sptarget);
                    TESObjectREFR* reference = sptarget.get();
                    if (!reference) {
                        SetTargetForPackage(apActor);
                        ObjectRefHandleManager::GetSmartPointer(targetHandle, sptarget);
                        reference = sptarget.get();
                    }
                    const RetainedReference retainedTarget(reference);
                    if (!reference || reference->IsDeleted()) {
                        AddToProcedureIndexRunning(apActor, 1);
                    } else {
                        const unsigned int locationRadius = currentPackage->GetLocationRadius(apActor);
                        const int targetRadius = locationRadius >= 1 ? 0 : 400;
                        if (package->IsActorAtRefTarget(apActor, targetRadius))
                            AddToProcedureIndexRunning(apActor, 1);
                    }
                    advance = false;
                    break;
                }
                case kActivateTarget: {
                    NiPointer<TESObjectREFR> sptarget;
                    ObjectRefHandleManager::GetSmartPointer(targetHandle, sptarget);
                    TESObjectREFR* reference = sptarget.get();
                    if (!reference) {
                        SetTargetForPackage(apActor);
                        ObjectRefHandleManager::GetSmartPointer(targetHandle, sptarget);
                        reference = sptarget.get();
                    }
                    const RetainedReference retainedTarget(reference);
                    if (!reference) {
                        AddToProcedureIndexRunning(apActor, 1);
                    } else {
                        if (reference->AsActor() && reference != pPlayer_2 && package->packageType == TESPackage::kEscortPackage)
                            CreateFollowforEscort(apActor, currentPackage);
                    }
                    ProcessActivateOneHour(apActor);
                    advance = apActor->GetCurrentPackage() && apActor->GetCurrentPackage()->IsActorAtRefTarget(apActor, 0) &&
                              Actor_GetProcessLevel(apActor) == kMiddleHighProcess;
                    break;
                }
                case kEat:
                    advance = ProcessEatOneHour_MiddleHigh(apActor);
                    break;
                case kFollow:
                    if (apActor->GetSitSleepState() != kNotSittingOrSleeping && middleHigh)
                        apActor->StopInteractingQuick(true, true, true);
                    advance = ProcessFollowOneHour_MiddleHigh(apActor, true);
                    break;
                case kEscort:
                    if (apActor->GetSitSleepState() != kNotSittingOrSleeping && middleHigh)
                        apActor->StopInteractingQuick(true, true, true);
                    advance = ProcessEscortOneHour_MiddleHigh(apActor);
                    break;
                case kAlarm:
                    if (apActor->GetSitSleepState() != kNotSittingOrSleeping && middleHigh)
                        apActor->StopInteractingQuick(true, true, true);
                    ProcessAlarm_MiddleHigh(apActor);
                    advance = false;
                    break;
                case kPursue:
                    if (apActor->GetSitSleepState() != kNotSittingOrSleeping && middleHigh)
                        apActor->StopInteractingQuick(true, true, true);
                    ProcessPursue(apActor, 0);
                    advance = false;
                    break;
                case kFlee:
                    if (apActor->GetSitSleepState() != kNotSittingOrSleeping && middleHigh)
                        apActor->StopInteractingQuick(true, true, true);
                    ProcessFlee(apActor);
                    advance = false;
                    break;
                case kSkipToCustom:
                    AddToProcedureIndexRunning(apActor, 1);
                    // Fall through to update the next procedure.
                case kCustom:
                    ProcessCustom(apActor, true, false, afTimeDelta);
                    advance = false;
                    break;
                case kDone:
                    ProcessCustom(apActor, true, true, afTimeDelta);
                    advance = false;
                    break;
                case kWander:
                case kSleep:
                case kWaitWithoutProcessing:
                case kGuard:
                    advance = false;
                    break;
                default:
                    advance = false;
                    break;
                }

                if (apActor->GetCurrentProcessType() == kMiddleHighProcess) {
                    const PACKAGE_PROCEDURE_TYPE finishedType = package->procedureType;
                    const int finishedIndex = GetProcedureIndexRunning();
                    if (Procedure_Action[finishedType][finishedIndex] != kDone)
                        goto refreshPackage;
                    if (package->procedureType == kTravelOnly) {
                        package = AIProcess_GetPackageThatIsRunning_2(this);
                        if (!package->IsActorAtLocation(apActor, false, -1.0f, false)) {
                            AddToProcedureIndexRunning(apActor, -1);
                            return;
                        }
                    } else if (package->procedureType == kTravelThenAcquire || package->packageType == TESPackage::kEatPackage ||
                               package->packageType == TESPackage::kSleepPackage) {
                        AddToProcedureIndexRunning(apActor, -1);
                        return;
                    }
                    if (package->GetOncePerDay())
                        apActor->SetRunOnceExtraPackage(package, Calendar_GetDay(BSTSingletonSDMBase_pinstanceS_Calendar));
                    if (!package->duration) {
                        ClearTarget();
                        if (AIProcess_GetRunOncePackage_AIProcess_MiddleHigh_2(this) && !HasOptionalByteAt10Offset577(reinterpret_cast<const uint8_t* const*>(this))) {
                            ClearRunOncePackage(*apActor);
                        } else if (currentPackage->GetIsCreated()) {
                            if (currentPackage->IsInterruptPackage())
                                LoadPackageFromExtraData(apActor);
                            else
                                ClearCurrentPackage(*apActor);
                            Actor_IsPathingComplete(apActor);
                        }

                        if (activationData)
                            ReleaseOwner(activationData, 1);
                        activationData = nullptr;
                        activationTarget = nullptr;
                        while (objectsToAcquire.m_pkNext || objectsToAcquire.m_item) {
                            ObjectstoAcquire* pobj = objectsToAcquire.m_item;
                            if (pobj)
                                ReleaseOwner(reinterpret_cast<Owner*>(pobj), 1);
                            BSSimpleList_ObjectstoAcquire_Remove(&objectsToAcquire, pobj, nullptr, nullptr);
                        }
                        while (acquiredReferences.m_pkNext) {
                            ReferenceList* next = acquiredReferences.m_pkNext->m_pkNext;
                            acquiredReferences.m_pkNext->m_pkNext = nullptr;
                            ReferenceList* removed = acquiredReferences.m_pkNext;
                            if (removed) {
                                BSSimpleList_TESObjectREFR_RemoveAll(removed, nullptr, nullptr);
                                if (MemoryManager_Instance_uiinitFence != 2)
                                    MemoryManager::UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                                reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer)->Deallocate(removed, false);
                            }
                            acquiredReferences.m_pkNext = next;
                        }
                        acquiredReferences.m_item = nullptr;
                    }
                }
            refreshPackage:
                package = AIProcess_GetPackageThatIsRunning_2(this);
            }
        }
    }

    if (!Actor_IsWaitingOnPath(apActor))
        apActor->GetCurrentProcess()->ComputeLastTimeProcessed();
    apActor->RemoveExtraArrows3D();
}
}   // namespace ns_AIProcess_UpdateMiddleHigh_float

// @f4 0x140e7ec20  game/ai/AIProcess_MiddleHigh.cpp:2625
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace ns_AIProcess_ProcessPursue_MiddleHigh {
#define NIPOINT3COPY_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x140e7ec20 (function name, parameter names and the locals sptarget and arrestevent)
// src: PDB 1.10.155 (class, member, method, enumeration and layout names of the stand-in types; untouched
// ranges are gaps named by their offset; members the kit headers lack are in private stand-ins of the
// flag-only kit classes TESForm, TESObjectREFR, Actor, ActorState and AIProcess)

// src: PDB 1.10.155 (the enumerator used here)
enum ENUM_FORM_ID
{
    ACHR_ID = 0x41
};

namespace PackageNS
{
    // src: PDB 1.10.155 (enumerators)
    enum CRIME_TYPE
    {
        CRIME_TYPE_NONE = -1,
        CRIME_TYPE_STEAL = 0,
        CRIME_TYPE_PICKPOCKET = 1,
        CRIME_TYPE_TRESPASS = 2,
        CRIME_TYPE_ATTACK = 3,
        CRIME_TYPE_MURDER = 4,
        CRIME_TYPE_ESCAPE = 5,
        CRIME_TYPE_UNUSED = 6,
        CRIME_TYPE_COUNT = 7
    };
}

// src: PDB 1.10.155 (enumerators)
enum DETECTION_PRIORITY
{
    DETECTION_PRIORITY_NONE = 0,
    DETECTION_PRIORITY_VERY_LOW = 1,
    DETECTION_PRIORITY_LOW = 2,
    DETECTION_PRIORITY_NORMAL = 3,
    DETECTION_PRIORITY_HIGH = 4,
    DETECTION_PRIORITY_CRITICAL = 5,
    DETECTION_PRIORITY_COUNT = 6
};

// src: PDB 1.10.155 (enumerators)
enum SIT_SLEEP_STATE
{
    SIT_SLEEP_NORMAL = 0,
    SIT_SLEEP_WANT_TO_SIT = 1,
    SIT_SLEEP_WAITING_FOR_SIT_ANIM = 2,
    SIT_SLEEP_IS_SITTING = 3,
    SIT_SLEEP_WANT_TO_STAND = 4,
    SIT_SLEEP_WANT_TO_SLEEP = 5,
    SIT_SLEEP_WAITING_FOR_SLEEP_ANIM = 6,
    SIT_SLEEP_IS_SLEEPING = 7,
    SIT_SLEEP_WANT_TO_WAKE = 8,
    SIT_SLEEP_COUNT = 9
};

class Actor;
class TESObjectCELL;
class TESObjectREFR;
class TESBoundObject;
class TESWorldSpace;
class TESForm;
class TESTopicInfo;

// src: PDB 1.10.155 (base, virtual slots 7 to 73, IsActor, members; the size, 0x20)
class TESForm : public BaseFormComponent
{
public:
    virtual ~TESForm();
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
    virtual void unknown190();
    virtual void unknown198();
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

    Actor* IsActor();
    const Actor* IsActor() const;

    uint8_t AddTarget[0x8];
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
    uint8_t unknown01b[0x5];
};

// src: PDB 1.10.155 (base over the shared NiRefObject, IncRefCount, DecRefCount and QHandleEntryIndex): the
// low ten bits of the count are the references, the bits from eleven up the object's handle entry; a private
// stand-in because the shared header declares no QHandleEntryIndex
class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
    unsigned int QHandleEntryIndex() const { return m_uiRefCount >> 11; }
};

// src: PDB 1.10.155 (member, the default and copy constructors, the destructor, the assignment from a pointer,
// the dereference, getPtr, the conversion, Acquire and Release); the bodies as the game's own copies of the
// reference instance have them
template <class TObject>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(const NiPointer& arPtr) : m_pObject(arPtr.m_pObject) { m_pObject = Acquire(arPtr.m_pObject); }
    ~NiPointer() { Release(m_pObject); }

    NiPointer& operator=(TObject* apObject)
    {
        if (m_pObject != apObject)
        {
            TObject* pOldObject = m_pObject;
            m_pObject = Acquire(apObject);
            Release(pOldObject);
        }
        return *this;
    }

    operator TObject*() const { return m_pObject; }
    TObject* operator->() const { return m_pObject; }
    TObject* getPtr() const { return m_pObject; }

protected:
    TObject* Acquire(TObject* apObject)
    {
        if (apObject)
            apObject->IncRefCount();
        return apObject;
    }

    void Release(TObject* apObject)
    {
        if (apObject)
            apObject->DecRefCount();
    }

    TObject* m_pObject;
};

// src: PDB 1.10.155 (the class template, its member, IsBitwiseNull, QIndex and QAge); the bodies as the
// game's own copies of the 21 / 5 instance have them; a private stand-in because the shared header declares
// none of the three
template <int iIndexBits, int iAgeBits>
class BSUntypedPointerHandle
{
public:
    bool IsBitwiseNull() const { return iBits == 0; }
    unsigned int QIndex() const { return iBits & ((1 << iIndexBits) - 1); }
    unsigned int QAge() const { return iBits & (((1 << iAgeBits) - 1) << iIndexBits); }

    unsigned int iBits;
};

// src: PDB 1.10.155 (base, the copy constructor)
template <class T, class Handle>
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle(const BSPointerHandle& arOther) : Handle(arOther) {}
    BSPointerHandle& operator=(unsigned int aiBits)
    {
        this->iBits = aiBits;
        return *this;
    }
};

// src: PDB 1.10.155 (the class template, its nested class Entry: the members, IsValid, QAge and IsInUse); the
// bodies as the game's own copies of the 21 / 5 instance have them
template <class TUntyped>
class BSPointerHandleManager
{
public:
    class Entry
    {
    public:
        bool IsValid(unsigned int aiAge) const { return IsInUse() && QAge() == aiAge; }
        unsigned int QAge() const { return iHandleEntryBits & 0x3e00000; }
        unsigned int IsInUse() const { return iHandleEntryBits & 0x4000000; }

        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};

// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries (src: PDB 1.10.155), the handle table:
// one instance of a class-template static the shared map does not name, read through its placeholder
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

class HandleManager;

// src: PDB 1.10.155 (the interface: GetSmartPointer and its parameters); GetSmartPointer as the engine's header
// defines it, with the bodies of the game's own copies of this instance: the handle's entry gives the object,
// kept only while the entry is in use, of the handle's age, and still names that entry; the non-const form
// also clears a stale handle
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    typedef T ObjectType;

    static bool GetSmartPointer(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& aHandle,
                                NiPointer<TESObjectREFR>& spSmartPointerOut)
    {
        if (!aHandle.IsBitwiseNull())
        {
            const unsigned int uiEntryIndex = aHandle.QIndex();
            const unsigned int uiEntryAge = aHandle.QAge();
            const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rentry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiEntryIndex];
            spSmartPointerOut = static_cast<TESObjectREFR*>(rentry.spPointer.getPtr());
            if (!rentry.IsValid(uiEntryAge) || spSmartPointerOut->QHandleEntryIndex() != uiEntryIndex)
            {
                aHandle = 0;
                spSmartPointerOut = 0;
            }
        }
        else
        {
            spSmartPointerOut = 0;
        }
        return spSmartPointerOut != 0;
    }

    static bool GetSmartPointer(const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& aHandle,
                                NiPointer<TESObjectREFR>& spSmartPointerOut)
    {
        if (!aHandle.IsBitwiseNull())
        {
            const unsigned int uiEntryIndex = aHandle.QIndex();
            const unsigned int uiEntryAge = aHandle.QAge();
            const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rentry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiEntryIndex];
            spSmartPointerOut = rentry.spPointer.getPtr();
            if (!rentry.IsValid(uiEntryAge) || spSmartPointerOut->QHandleEntryIndex() != uiEntryIndex)
                spSmartPointerOut = 0;
        }
        else
        {
            spSmartPointerOut = 0;
        }
        return spSmartPointerOut != 0;
    }
};

// src: PDB 1.10.155 (the base, the handle constructor)
template <class Manager>
class BSPointerHandleSmartPointer : public NiPointer<TESObjectREFR>
{
public:
    BSPointerHandleSmartPointer(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& arHandle)
    {
        Manager::GetSmartPointer(arHandle, *this);
    }
    BSPointerHandleSmartPointer(const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& arHandle)
    {
        Manager::GetSmartPointer(arHandle, *this);
    }
};

class MagicCaster;

namespace MagicSystem
{
    // src: PDB 1.10.155 (enumerators)
    enum CastingSource
    {
        LEFT_HAND = 0,
        RIGHT_HAND = 1,
        OTHER = 2,
        INSTANT = 3,
        CASTING_SOURCE_COUNT = 4
    };
}

// src: PDB 1.10.155 (class, virtual slots 74 to 197, members, the size, 0x110)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    virtual ~TESObjectREFR();
    virtual void unknown250();
    virtual void unknown258();
    virtual void unknown260();
    virtual void unknown268();
    virtual void unknown270();
    virtual void unknown278();
    virtual void unknown280();
    virtual void unknown288();
    virtual bool SetDialoguewithPlayer(bool abDialogue, bool abForce, TESTopicInfo* apTopicInfo);
    virtual void unknown298();
    virtual void unknown2a0();
    virtual void unknown2a8();
    virtual void unknown2b0();
    virtual void unknown2b8();
    virtual void unknown2c0();
    virtual void unknown2c8();
    virtual void unknown2d0();
    virtual void unknown2d8();
    virtual BGSScene* GetCurrentScene() const;
    virtual void unknown2e8();
    virtual void unknown2f0();
    virtual void unknown2f8();
    virtual void unknown300();
    virtual void StopCurrentDialogue(bool abStop);
    virtual void unknown310();
    virtual void unknown318();
    virtual void unknown320();
    virtual void unknown328();
    virtual void unknown330();
    virtual void unknown338();
    virtual void unknown340();
    virtual void unknown348();
    virtual void unknown350();
    virtual void unknown358();
    virtual void unknown360();
    virtual void unknown368();
    virtual void unknown370();
    virtual void unknown378();
    virtual void unknown380();
    virtual void unknown388();
    virtual void unknown390();
    virtual void unknown398();
    virtual void unknown3a0();
    virtual void unknown3a8();
    virtual void unknown3b0();
    virtual void unknown3b8();
    virtual void unknown3c0();
    virtual void unknown3c8();
    virtual void unknown3d0();
    virtual void unknown3d8();
    virtual MagicCaster* GetMagicCaster(MagicSystem::CastingSource aeSource);
    virtual void unknown3e8();
    virtual void unknown3f0();
    virtual void unknown3f8();
    virtual void unknown400();
    virtual void unknown408();
    virtual void unknown410();
    virtual void unknown418();
    virtual void unknown420();
    virtual void unknown428();
    virtual void unknown430();
    virtual void unknown438();
    virtual void unknown440();
    virtual void unknown448();
    virtual void unknown450();
    virtual void unknown458();
    virtual void unknown460();
    virtual void unknown468();
    virtual void unknown470();
    virtual void unknown478();
    virtual void unknown480();
    virtual void unknown488();
    virtual void unknown490();
    virtual void unknown498();
    virtual void unknown4a0();
    virtual void unknown4a8();
    virtual void unknown4b0();
    virtual void unknown4b8();
    virtual void unknown4c0();
    virtual void unknown4c8();
    virtual void unknown4d0();
    virtual void unknown4d8();
    virtual void unknown4e0();
    virtual void unknown4e8();
    virtual void unknown4f0();
    virtual void unknown4f8();
    virtual void unknown500();
    virtual void unknown508();
    virtual void unknown510();
    virtual void unknown518();
    virtual void unknown520();
    virtual void unknown528();
    virtual void unknown530();
    virtual void unknown538();
    virtual void unknown540();
    virtual void unknown548();
    virtual void unknown550();
    virtual void unknown558();
    virtual void unknown560();
    virtual void unknown568();
    virtual void unknown570();
    virtual void unknown578();
    virtual void unknown580();
    virtual void unknown588();
    virtual void unknown590();
    virtual void unknown598();
    virtual void unknown5a0();
    virtual void unknown5a8();
    virtual void unknown5b0();
    virtual void unknown5b8();
    virtual void unknown5c0();
    virtual void unknown5c8();
    virtual void unknown5d0();
    virtual void unknown5d8();
    virtual void unknown5e0();
    virtual void unknown5e8();
    virtual void unknown5f0();
    virtual void unknown5f8();
    virtual void unknown600();
    virtual void unknown608();
    virtual void unknown610();
    virtual void unknown618();
    virtual void unknown620();
    virtual void unknown628();

    float GetDistanceSqFromReference(const TESObjectREFR* apRef, bool abPersp, bool abAirPassenger, bool abUse3D) const;
    BGSLocation* GetCurrentLocation() const;
    TESWorldSpace* GetWorldSpace() const;

    uint8_t CanAddActiveEffect[0x88];
    TESObjectCELL* pParentCell;
    OBJ_REFR data;
    uint8_t IsHeadingMarker[0x20];
};

// src: PDB 1.10.155 (class, virtual slots, the size, 0x18)
class MagicTarget
{
public:
    virtual ~MagicTarget();
    virtual void AddTarget();
    virtual void GetTargetStatsObject();
    virtual void MagicTargetIsActor();
    virtual void IsInvulnerable();
    virtual void InvalidateCommandedActorEffect();
    virtual void CanAddActiveEffect();
    virtual void GetActiveEffectList();
    virtual void CheckResistance();
    virtual void EffectAdded();
    virtual void EffectRemoved();
    virtual void EffectActiveStatusChanged();
    virtual void CheckAbsorb();

private:
    void* pPostUpdateDispelList;
    unsigned char ucFlags;
    uint8_t unknown011[0x7];
};

// src: PDB 1.10.155 (the flag word)
template <class T, class TOwner>
class NiTFlags
{
public:
    bool GetBit(unsigned int aMask) const { return (Flags & aMask) != 0; }

    unsigned int Flags;
};

// src: PDB 1.10.155 (base, DoGetSitSleepState, GetSitSleepState, members; the size, 0x10)
class ActorState : public IMovementState
{
public:
    virtual ~ActorState();
    virtual bool SetWeaponMagicDrawn(bool abTF);
    virtual bool SetWeaponState(unsigned int aeState);
    virtual void DoSetSitSleepState();
    virtual SIT_SLEEP_STATE DoGetSitSleepState() const;
    virtual void SetInIronSightsImpl();
    virtual void SetReloadingImpl(bool abReloading);

    SIT_SLEEP_STATE GetSitSleepState() const { return DoGetSitSleepState(); }

    unsigned int nMoveMode : 14;
    unsigned int nFlyState : 3;
    unsigned int nLifeState : 4;
    unsigned int nKnockState : 4;
    unsigned int nMeleeAttackState : 3;
    unsigned int bTalkingToPlayer : 1;
    unsigned int bForceRun : 1;
    unsigned int bForceSneak : 1;
    unsigned int bHeadTracking : 1;
    unsigned int bReanimating : 1;
    unsigned int nWeaponState : 3;
    unsigned int bWantBlocking : 1;
    unsigned int bFlightBlocked : 1;
    unsigned int nRecoil : 2;
    unsigned int bAllowFlying : 1;
    unsigned int bStaggered : 1;
    unsigned int bInWrongProcessLevel : 1;
    unsigned int nStance : 3;
    unsigned int nGunState : 4;
    unsigned int nInteractingState : 2;
    unsigned int bHeadTrackRotation : 1;
    unsigned int bInSyncAnim : 1;
};

class AIProcess;
class TESFaction;
class TESPackage;

// src: PDB 1.10.155 (class, virtual slots 198 to 249, members, the size, 0x490)
class Actor : public TESObjectREFR, public MagicTarget, public ActorState
{
public:
    virtual ~Actor();
    virtual void unknown630();
    virtual float GetHeading() const;
    virtual void unknown640();
    virtual void unknown648();
    virtual void unknown650();
    virtual void unknown658();
    virtual void unknown660();
    virtual void unknown668();
    virtual void unknown670();
    virtual void unknown678();
    virtual void unknown680();
    virtual void unknown688();
    virtual void unknown690();
    virtual void unknown698();
    virtual void unknown6a0();
    virtual void unknown6a8();
    virtual void unknown6b0();
    virtual void unknown6b8();
    virtual void unknown6c0();
    virtual unsigned int GetCrimeGoldValue(const TESFaction* apFaction) const;
    virtual void unknown6d0();
    virtual void unknown6d8();
    virtual void unknown6e0();
    virtual void unknown6e8();
    virtual void unknown6f0();
    virtual void unknown6f8();
    virtual void unknown700();
    virtual void unknown708();
    virtual void unknown710();
    virtual void unknown718();
    virtual void unknown720();
    virtual void unknown728();
    virtual void unknown730();
    virtual void unknown738();
    virtual void unknown740();
    virtual void unknown748();
    virtual void unknown750();
    virtual void unknown758();
    virtual void unknown760();
    virtual void unknown768();
    virtual void unknown770();
    virtual void unknown778();
    virtual void unknown780();
    virtual void unknown788();
    virtual void unknown790();
    virtual void unknown798();
    virtual void unknown7a0();
    virtual void unknown7a8();
    virtual void unknown7b0();
    virtual void unknown7b8();
    virtual void unknown7c0();
    virtual void InitiateGetUpPackage();

    bool IsProcessingTresPassAlarm();
    bool IsAlarmed();
    void StopAlarmOnActor();
    // Actor::IsPathingComplete (src: PDB 1.10.155): the shared map has no name at this address.
    bool IsPathingComplete() const;
    bool RequestRotate(NiPoint3 aRotateTarget, float afSpeed);
    void ForceDetect(Actor* apTarget, bool abGlobal, float afCrime);
    void TrespassAlarm(TESObjectREFR* apOther, TESForm* apOwner, int aiCrimeNumber);
    TESFaction* GetCrimeTrackingFaction() const;
    void EndInterruptPackage(bool abInterrupt);
    bool IsPlayerResistingArrest();
    bool Request360LOS(Actor* apTarget, DETECTION_PRIORITY aePriority);

    uint8_t GetIgnoredBySandbox[0x198];
    NiTFlags<unsigned int, Actor> m_uFlags;
    uint8_t unknown2d4[0x2c];
    AIProcess* pCurrentProcess;
    uint8_t unknown308[0x134];
    unsigned int uiFlags;
    unsigned int uiMoreFlags;
    uint8_t unknown444[0x4c];
};

// src: PDB 1.10.155 (class, IsSleepingorResting, InterruptSleep, members, the size, 0xe10)
class PlayerCharacter : public Actor
{
public:
    bool IsSleepingorResting();
    void InterruptSleep();

    uint8_t unknown490[0x96c];
    bool bInsideMemoryHUDMode : 1;
    bool bXPSyncedWithHUDNotification : 1;
    bool bTravelUseDoor : 1;
    bool bTransporting : 1;
    bool bOverAutoAimTarget : 1;
    bool bShowQuestItemsInInventory : 1;
    bool bHostileDetection : 1;
    bool bEscaping : 1;
    uint8_t unknown0dfe[0x112];
};

// src: PDB 1.10.155 (class, GetOffLimits)
class TESObjectCELL
{
public:
    bool GetOffLimits();
};

// src: PDB 1.10.155 (class)
class TESWorldSpace
{
};

// src: PDB 1.10.155 (class, SetPCAnEnemy)
class TESFaction
{
public:
    void SetPCAnEnemy(bool abPCEnemy, bool abGuard);
};

// src: PDB 1.10.155 (base, virtual slots 74 to 78, the size, 0xc8)
class TESPackage : public TESForm
{
public:
    virtual ~TESPackage();
    virtual bool IsActorAtLocation(Actor* apActor, bool abIgnoreDistance, float afExtraRadius, bool abInFurniture);
    virtual bool IsActorAtSecondLocation(Actor* apMobileObject, Actor* apPackageOwner, bool abIgnoreDistance,
                                         float afOtherRadius, bool abInFurniture);
    virtual bool IsActorAtRefTarget(Actor* apMobileObject, int aiExtraRadius);
    virtual bool IsTargetAtLocation(Actor* apActor, int aiExtraRadius);
    virtual bool IsPackageOwner(Actor* apActor);

    uint8_t IsInvulnerable[0xa8];
};

// src: PDB 1.10.155 (class, members, the size, 0xe8)
class TrespassPackage : public TESPackage
{
public:
    void ModWarningTimer(float aftime) { fwarningtimer += aftime; }

    float fwarningtimer;
    int iwarning;
    TESForm* pOwner;
    int iCrimeNumber;
    int iwarninglevel;
    int iNumberActors;
};

// src: PDB 1.10.155 (class, members, the size, 0xe0)
class AlarmPackage : public TESPackage
{
public:
    BSSimpleList<Crime*>* GetCrimeList() { return &Crimes; }

    BSSimpleList<Crime*> Crimes;
    bool bForceGreet;
    uint8_t unknown0d9[0x7];
};


// src: PDB 1.10.155 (class, GetCrimeinGlobalCrimeList)
class ProcessLists
{
public:
    Crime* GetCrimeinGlobalCrimeList(PackageNS::CRIME_TYPE aeCrimeType, unsigned int auiCrimeNumber);
};

// src: PDB 1.10.155 (class, the constructor, members, the size, 0x18)
class BGSArrestEvent
{
public:
    BGSArrestEvent(TESObjectREFR* apArrestingGuard, TESObjectREFR* apCriminal, BGSLocation* apLocation,
                   unsigned int aiCrimeType);

    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hArrestingGuard;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hCriminal;
    BGSLocation* pLocation;
    unsigned int iCrimeType;
};


// src: PDB 1.10.155 (class, AddEvent and its parameters)
class BGSStoryEventManager : public BSTSingletonImplicit<BGSStoryEventManager>
{
public:
    uint8_t unknown000[0x68];

protected:
    unsigned int AddEvent(unsigned int auiEventIndex, const void* apEventData);

    friend class AIProcess;
};

// src: PDB 1.10.155 (class, GetActorIsInDialogue, SpeakerShutMenu, members, the size, 0x60)
class MenuTopicManager
{
public:
    TESObjectREFR* GetActorIsInDialogue();
    void SpeakerShutMenu(TESObjectREFR* apSpeaker, BGSScene* apScene, bool abShut);

    uint8_t unknown000[0x4c];
    bool bMenuOpen;
    uint8_t unknown04d[0x13];
};

// src: PDB 1.10.155 (class, StopCombatWithActor)
class CombatManager
{
public:
    void StopCombatWithActor(Actor* apActor);
};

struct MiddleHighProcessData;
struct MiddleLowProcessData;
struct HighProcessData;

// src: PDB 1.10.155 (class, members, the size, 0xe8)
class AIProcess
{
public:
    void ProcessPursue_MiddleHigh(Actor* apActor, int emovemode);
    void ProcessFlee_MiddleHigh(Actor* apActor);

    bool SetTargetForPackage(Actor* apActor);
    bool GetEndAlarm() const;
    void SetEndAlarm(bool abEndAlarm);
    bool QTalkingtoPC() const;
    void ProcessFollow(Actor* apActor, bool abPersist, int aiCSpeed, bool abUsePleading);
    void AddToProcedureIndexRunning(Actor* apActor, int aiIndex);
    bool EnterCombat(Actor* apActor, Actor* apTarget, Actor* apTeammate);
    // AIProcess::GetPackageThatIsRunning (src: PDB 1.10.155): the shared map has no name at this address.
    TESPackage* GetPackageThatIsRunning();
    bool SetupPathFinding(Actor* apActor, const NiPoint3& arDestination, TESObjectCELL* apCell, TESWorldSpace* apWorldSpace);

    MiddleLowProcessData* pMiddleLow;
    MiddleHighProcessData* pMiddleHigh;
    uint8_t GetTargetStatsObject[0xac];
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hTarget;
    uint8_t GetDescriptionOwnerFile[0x28];
};

// src: PDB 1.10.155 (IsActor)
inline Actor* TESForm::IsActor()
{
    return cFormType == ACHR_ID ? static_cast<Actor*>(this) : 0;
}

// src: PDB 1.10.155 (IsActor)
inline const Actor* TESForm::IsActor() const
{
    return cFormType == ACHR_ID ? static_cast<const Actor*>(this) : 0;
}

// The singleton instance pointers (src: PDB 1.10.155), read at each use through their placeholders.
extern ProcessLists* BSTSingletonSDMBase_pinstanceS_ProcessLists;
extern MenuTopicManager* BSTSingletonSDMBase_pinstanceS_MenuTopicManager;
extern CombatManager* BSTSingletonSDMBase_pinstanceS_CombatManager;
extern NiPointer<PlayerCharacter> pPlayer_2;
// The frame-time delta (src: PDB 1.10.155: the delta of the global timer at 0x145b5b6c0) and the trespass
// warning timer setting's value (src: PDB 1.10.155: fAITrespassWarningTimer at 0x14371b490, its float value).
extern float appTimer_fDelta;
extern float fAITrespassWarningTimer_uValue_str;
// BGSArrestEvent::uiIndex (src: PDB 1.10.155), the arrest event's index for AddEvent.
extern unsigned int BGSArrestEvent_uiIndex;

// src: PC_PDB_2019 0x140e7ec20
void AIProcess::ProcessPursue_MiddleHigh(Actor* apActor, int emovemode)
{
    BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > sptarget(hTarget);
    if (!sptarget)
    {
        SetTargetForPackage(apActor);
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hTarget, sptarget);
        if (!sptarget)
            return;
    }

    TrespassPackage* pTrespassPackage = 0;
    AlarmPackage* pAlarmPackage = 0;
    if (apActor->IsProcessingTresPassAlarm())
        pTrespassPackage = static_cast<TrespassPackage*>(GetPackageThatIsRunning());
    else if (apActor->IsAlarmed())
        pAlarmPackage = static_cast<AlarmPackage*>(GetPackageThatIsRunning());

    Actor* pTargetActor = sptarget->IsActor();
    if (pTargetActor && pTargetActor->pCurrentProcess)
    {
        if (pTargetActor->pCurrentProcess->GetEndAlarm())
        {
            apActor->StopAlarmOnActor();
            return;
        }
    }

    if (apActor->GetDistanceSqFromReference(sptarget, false, false, true) > 250000.0f)
    {
        ProcessFollow(apActor, false, 128, true);
        return;
    }

    apActor->IsPathingComplete();
    if (apActor->GetSitSleepState() == SIT_SLEEP_NORMAL)
        apActor->RequestRotate(sptarget->data.Location, FLT_MIN);

    if (pTrespassPackage && pTargetActor)
    {
        if (apActor->pParentCell->GetOffLimits() || pTrespassPackage->iwarninglevel == 0 ||
            (pTrespassPackage->iwarning > pTrespassPackage->iwarninglevel && pTrespassPackage->fwarningtimer <= 0.0f))
        {
            apActor->ForceDetect(pTargetActor, false, -1.0f);
            if (pTrespassPackage->iCrimeNumber > -1)
            {
                Crime* pCrime = BSTSingletonSDMBase_pinstanceS_ProcessLists->GetCrimeinGlobalCrimeList(PackageNS::CRIME_TYPE_TRESPASS,
                                                                           (unsigned int)pTrespassPackage->iCrimeNumber);
                if (!pCrime || !pCrime->bguardrespond)
                    EnterCombat(apActor, pTargetActor, 0);
            }
            else
            {
                pTargetActor->TrespassAlarm(apActor, pTrespassPackage->pOwner, pTrespassPackage->iCrimeNumber);
            }
            pTrespassPackage->fwarningtimer += fAITrespassWarningTimer_uValue_str;
            return;
        }

        if (!(pTrespassPackage->fwarningtimer > 0.0f))
        {
            AddToProcedureIndexRunning(apActor, 1);
            return;
        }
        pTrespassPackage->fwarningtimer -= appTimer_fDelta;
        if (pTrespassPackage->fwarningtimer > fAITrespassWarningTimer_uValue_str)
            pTrespassPackage->ModWarningTimer(pTrespassPackage->fwarningtimer * -1.0f);
        bool bTargetFlag = (pTargetActor->uiFlags >> 12) & 1; // Q14: bit 12 of the target actor's flags, kept for the bytes (the PDB lists no such local); 1409 B with it, 1408 B without
        if (!bTargetFlag)
        {
            AddToProcedureIndexRunning(pTargetActor, 2);
            return;
        }
    }

    if (!pAlarmPackage || !pTargetActor)
        return;

    BGSLocation* pLocation = pTargetActor->GetCurrentLocation();
    BSSimpleList<Crime*>* pCrimeList = pAlarmPackage->GetCrimeList();
    Crime* pCrime = 0;
    if (pCrimeList)
        pCrime = pCrimeList->m_item;
    unsigned int uiCrimeType = 0;
    if (pCrime)
        uiCrimeType = (unsigned int)pCrime->ecrime;
    BGSArrestEvent arrestevent(apActor, pTargetActor, pLocation, uiCrimeType);
    BSTSingletonImplicit<BGSStoryEventManager>::QInstance().AddEvent(BGSArrestEvent_uiIndex, &arrestevent);

    if (pTargetActor == pPlayer_2)
    {
        if (pPlayer_2->GetCrimeGoldValue(apActor->GetCrimeTrackingFaction()) == 0)
        {
            apActor->EndInterruptPackage(false);
            return;
        }
    }
    else
    {
        TESFaction* pFaction = apActor->GetCrimeTrackingFaction();
        if (pFaction)
            pFaction->SetPCAnEnemy(true, true);
        EnterCombat(apActor, pTargetActor, 0);
        return;
    }

    if (pTargetActor == pPlayer_2 && pPlayer_2->IsSleepingorResting() &&
        !pPlayer_2->bTransporting)
    {
        pPlayer_2->InterruptSleep();
        return;
    }

    if (apActor->IsPlayerResistingArrest())
    {
        TESFaction* pFaction = apActor->GetCrimeTrackingFaction();
        if (pFaction)
            pFaction->SetPCAnEnemy(true, true);
        EnterCombat(apActor, pPlayer_2, 0);
        return;
    }

    if (!apActor->Request360LOS(pPlayer_2, DETECTION_PRIORITY_NORMAL))
        return;

    if (pAlarmPackage->bForceGreet || QTalkingtoPC())
    {
        pAlarmPackage->bForceGreet = BSTSingletonSDMBase_pinstanceS_MenuTopicManager->bMenuOpen != false;
        return;
    }

    TESObjectREFR* pActorInDialogue = BSTSingletonSDMBase_pinstanceS_MenuTopicManager->GetActorIsInDialogue();
    if (pActorInDialogue)
    {
        Actor* pDialogueActor = pActorInDialogue->IsActor();
        if (!pDialogueActor || pDialogueActor->m_uFlags.GetBit(1u << 30))
        {
            pAlarmPackage->bForceGreet = true;
            return;
        }
        MenuTopicManager* pMenuTopicManager = BSTSingletonSDMBase_pinstanceS_MenuTopicManager; // Q14: the menu topic manager, kept for the bytes (the PDB lists no such local); 1409 B with it, 1406 B without
        pMenuTopicManager->SpeakerShutMenu(pActorInDialogue, pPlayer_2->GetCurrentScene(), true);
        return;
    }

    if (BSTSingletonSDMBase_pinstanceS_MenuTopicManager->bMenuOpen)
        return;

    apActor->StopCurrentDialogue(false);
    if (!apActor->SetDialoguewithPlayer(true, true, 0))
        return;
    bool bMoreFlag = (apActor->uiMoreFlags >> 3) & 1; // Q14: bit 3 of the actor's more flags, kept for the bytes (the PDB lists no such local); 1409 B with it, 1405 B without
    if (!bMoreFlag)
        return;
    apActor->GetCrimeTrackingFaction()->SetPCAnEnemy(false, false);
    pPlayer_2->pCurrentProcess->SetEndAlarm(true);
    BSTSingletonSDMBase_pinstanceS_CombatManager->StopCombatWithActor(pPlayer_2);
    pAlarmPackage->bForceGreet = true;
}
}   // namespace ns_AIProcess_ProcessPursue_MiddleHigh
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")

// @f4 0x140e83600  game/ai/AIProcess_MiddleHigh.cpp:7489
namespace ns_AIProcess_CheckIfHasObject_LowOrMiddleHigh {

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>, BSPointerHandle)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : uiBits(arHandle.uiBits) {}

    unsigned int uiBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle(const BSPointerHandle& arHandle) : kHandle(arHandle.kHandle) {}
    bool operator==(const BSPointerHandle& arOther) const { return kHandle.uiBits == arOther.kHandle.uiBits; }

    Handle kHandle;
};




class TESBoundObject;

// src: PC_PDB_2019 (TESObjectREFR: its BSHandleRefObject at 0x20, its base object at 0xe0)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    char cData030[0xb0];
    TESBoundObject* pObjectReference;   // 0xe0
};

enum PACKAGE_OBJECT_TYPE
{
    PACKAGE_OBJECT_TYPE_NONE = 0,
};

enum PACK_TARG_TYPE
{
    PACK_TARG_TYPE_REF = 0,
    PACK_TARG_TYPE_OBJECT = 1,
    PACK_TARG_TYPE_OBJECT_TYPE = 2,
    PACK_TARG_TYPE_ALIAS = 3,
};

// src: PC_PDB_2019 (Actor)
class Actor : public TESObjectREFR
{
public:
    bool HasObjects(TESBoundObject* apObject, PACKAGE_OBJECT_TYPE aeObjectType, int aiCount, unsigned int auiRefID, PACKAGE_OBJECT_TYPE& areFoundType) const;
};


// src: PC_PDB_2019 (BSPointerHandleManagerInterface)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    __declspec(noalias) static bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arspObject) throw();
};

// src: PC_PDB_2019 (PackageTarget)
class PackageTarget
{
public:
    PACK_TARG_TYPE GetTargType() const;
    PACKAGE_OBJECT_TYPE GetTargObjectType() const;
};

TESBoundObject* PackageTarget_GetTargObject(const PackageTarget* apTarget);   // PackageTarget::GetTargObject

// src: PC_PDB_2019 (TESPackage: its target at 0x40)
class TESPackage
{
public:
    char cData00[0x40];
    PackageTarget* pPackTarg;   // 0x40
};

// src: PC_PDB_2019 (MiddleHighProcessData: the object type found at 0x490)
struct MiddleHighProcessData
{
    char cData000[0x490];
    PACKAGE_OBJECT_TYPE eFoundObjectType;   // 0x490
};

// src: PC_PDB_2019 (AIProcess: middleHigh at 0x08, the current package at 0x20, its target reference at 0x30)
class AIProcess
{
public:
    char cData00[0x08];
    MiddleHighProcessData* middleHigh;   // 0x08
    char cData10[0x10];
    TESPackage* pCurrentPackage;         // 0x20
    char cData28[0x08];
    BSPointerHandle<TESObjectREFR> hTarget;   // 0x30

private:
    bool CheckIfHasObject_LowOrMiddleHigh(Actor* apActor, int aiCount);
};

// Whether the actor has what its package targets (aiCount of an object or of an object type, or the target reference).
// src: PC_PDB_2019 0x140e83600
bool AIProcess::CheckIfHasObject_LowOrMiddleHigh(Actor* apActor, int ainumb)
{
    bool bResult = false;
    PackageTarget* pTarget = pCurrentPackage->pPackTarg;
    if (pTarget)
    {
        const PACK_TARG_TYPE eType = pTarget->GetTargType();
        PACKAGE_OBJECT_TYPE aeUseItemIgnored = PACKAGE_OBJECT_TYPE_NONE;
        PACKAGE_OBJECT_TYPE& reFoundType = middleHigh ? middleHigh->eFoundObjectType : aeUseItemIgnored;
        switch (eType)
        {
        case PACK_TARG_TYPE_REF:
        case PACK_TARG_TYPE_ALIAS:
        {
            BSPointerHandle<TESObjectREFR> hRef = hTarget;
            NiPointer<TESObjectREFR> spref;
            BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hRef, spref);
            if (spref)
                bResult = apActor->HasObjects(spref->pObjectReference, PACKAGE_OBJECT_TYPE_NONE, 1, spref->iFormID, reFoundType);
            break;
        }
        case PACK_TARG_TYPE_OBJECT:
            bResult = apActor->HasObjects(PackageTarget_GetTargObject(pTarget), PACKAGE_OBJECT_TYPE_NONE, ainumb, 0, reFoundType);
            break;
        case PACK_TARG_TYPE_OBJECT_TYPE:
            bResult = apActor->HasObjects(0, pTarget->GetTargObjectType(), ainumb, 0, reFoundType);
            break;
        }
    }
    return bResult;
}
}   // namespace ns_AIProcess_CheckIfHasObject_LowOrMiddleHigh

// @f4 0x140e83fb0  game/ai/AIProcess_MiddleHigh.cpp:1111
#pragma push_macro("BSSIMPLELIST_SPECIAL_MEMBERS")
#pragma push_macro("BSSPINLOCK_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("HKVOLATILE_SPECIAL_MEMBERS")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace ns_MiddleHighProcessData_ctor {
#define BSSIMPLELIST_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSPINLOCK_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HKVOLATILE_SPECIAL_MEMBERS

class hknpShape : public hkReferencedObject {
public:
    enum ScaleMode { DEFAULT_SCALE = 0 };
};

class hknpConvexShape : public hknpShape {
public:
    struct BuildConfig {
        BuildConfig();
        float m_simplificationTolerance;
        hkBool m_shrinkByRadius;
        float m_featurePreservationFactor;
        bool m_buildFaces;
        bool m_buildMassProperties;
        unsigned int m_massConfig[4];
        hkTransformf* m_extraTransform;
        unsigned int m_sizeOfBaseClass, m_maxNumVertices;
        hkBool m_checkForDegenerateFaces, m_verbose;
    };
    static hknpConvexShape* createFromHalfExtents(const hkVector4f&, float, const BuildConfig&);
};

class hknpScaledConvexShape : public hknpConvexShape {
public:
    hknpScaledConvexShape(const hknpConvexShape*, const hkVector4f&, ScaleMode);
    unsigned char scaleData[0x60];
};

struct hknpBodyCinfo {
    hknpBodyCinfo();
    const hknpShape* m_shape;
    unsigned int m_reservedBodyId, m_motionId;
    unsigned short m_qualityId, m_materialId;
    unsigned int m_collisionFilterInfo;
    enum Flag : unsigned int;
    hkFlags<Flag, unsigned int> m_flags;
    unsigned char transformAndProperties[0x44];
};

class hknpMaterial {
public:
    hknpMaterial();
    unsigned char nameAndFlags[0x10];
    unsigned char m_triggerType;
    unsigned char surfaceProperties[0x3f];
};

class hknpMotionCinfo {
public:
    hknpMotionCinfo();
    void initializeAsKeyFramed(const hknpBodyCinfo*, int);
    unsigned short m_motionPropertiesId;
    unsigned char motionParameters[0x6e];
};

class hknpPhysicsSystemData : public hkReferencedObject {
public:
    hknpPhysicsSystemData();
    hkArray<hknpMaterial> m_materials;
    hkArray<class hknpMotionProperties> m_motionProperties;
    hkArray<hknpMotionCinfo> m_motionCinfos;
    hkArray<hknpBodyCinfo> m_bodyCinfos;
    hkArray<struct hknpConstraintCinfo> m_constraintCinfos;
    hkArray<hkRefPtr<const hkReferencedObject> > m_referencedObjects;
    const char* m_name;
};

class bhkPhysicsSystem {
public:
    explicit bhkPhysicsSystem(hknpPhysicsSystemData&);
    void* operator new(size_t size) { return MemoryManager::Instance().Allocate(size, 0, false); }
    void operator delete(void* p) { MemoryManager::Instance().Deallocate(p, false); }
    unsigned char systemData[0x28];
};

class bhkNPCollisionObject : public NiRefObject {};
class bhkNPCollisionObjectUnlinked : public bhkNPCollisionObject {
public:
    bhkNPCollisionObjectUnlinked(unsigned int, bhkPhysicsSystem&);
    void* operator new(size_t size) { return MemoryManager::Instance().Allocate(size, 0, false); }
    void operator delete(void* p) { MemoryManager::Instance().Deallocate(p, false); }
    unsigned char collisionData[0x20];
};

extern hkRefPtr<hknpConvexShape> spPoseBoundUnitBoxShape;
extern __declspec(thread) unsigned int etMemContextS;
extern const unsigned int BSUntypedPointerHandle_21_5_hNull;

struct MemoryContextScope {
    unsigned int saved;
    explicit MemoryContextScope(unsigned int context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
};

struct ActorInventoryEvent;
struct InventorySource : BSTEventSource<ActorInventoryEvent> {
    InventorySource() { cNotifying = 0; }
};

struct ActiveEffectList {
    BSTArray<BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> DataA;
    unsigned char ucIterating;
    ActiveEffectList() : ucIterating(0) {}
};

extern ActorPackage* ActorPackage_ctor(ActorPackage*);
extern void ActorPackage_NullOut(ActorPackage*);

// The package constructor runs out of line and initializes its own lock.
struct PackageStorage {
    __declspec(align(8)) unsigned char storage[sizeof(ActorPackage)];
    ActorPackage* get() { return reinterpret_cast<ActorPackage*>(storage); }
    PackageStorage() { ActorPackage_ctor(get()); }
};

// The identifier initializer is a separate call with the destination as its sole argument.
struct SubgraphIdentifier;
extern void SubgraphIdentifier_ctor_BSSubGraphDataTypes(SubgraphIdentifier*);
struct SubgraphIdentifier {
    uint64_t ulIdentifier;
    SubgraphIdentifier() { SubgraphIdentifier_ctor_BSSubGraphDataTypes(this); }
};

struct SubgraphStorage : BSTSmallArrayHeapAllocator<16> {
    SubgraphStorage() { *reinterpret_cast<unsigned int*>(ExtendedBuffer) = 0x80000000; }
};
template<class T> struct SubgraphList : BSTArray<T, SubgraphStorage> {};

extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];
// InitialReserve borrows the heap allocator and leaves the base dispatch table on return.
struct ReserveFunctor {
    const void** vtable;
    BSTArrayHeapAllocator* allocator;
};

struct SubgraphHandles : BSTArray<SubgraphList<SubgraphHandle>, BSTArrayHeapAllocator> {
    __forceinline explicit SubgraphHandles(unsigned int count) {
        typedef SubgraphList<SubgraphHandle> List;
        size = 0;
        ReserveFunctor reserve = { BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable, this };
        bool allocated = InitialReserve(reinterpret_cast<const BSTArrayBase::IAllocatorFunctor&>(reserve), count, sizeof(List));
        reserve.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (allocated) {
            List* next = static_cast<List*>(data);
            for (size_t i = count; i; --i, ++next)
                new (next) List;
            size = count;
        }
    }
};

class NiNode;
class BSFaceGenNiNode;
class BSLightingShaderProperty : public NiRefObject {};
struct QueuedItem;
struct HitData;
struct DeferredHideLimb;
struct CommandedActorData;
struct SubGraphIdleRootData;
struct EquippedItem;
class BSClothExtraData;
class BSAnimationGraphManager;
class BSAnimationGraphVariableCache;
class IAnimationStanceData;
class TESIdleForm;
class MagicItem;
class bhkCharacterController : public bhkNPCollisionObjectUnlinked {};
class bhkRagdollPenetrationUtil;
class QueuedFile {
public:
    void DecRefCount();
};
struct AIPerkData;

struct AnimationResponse;
struct StanceNodeEntry;

template<class T> struct ProcessHandle : BSPointerHandle<T, BSUntypedPointerHandle<21,5> > {
    explicit ProcessHandle(unsigned int bits) { iBits = bits; }
};
struct ProcessTime : AITimeStamp {
    explicit ProcessTime(float time) { fTimeStamp = time; }
};

struct MiddleHighProcessData {
    MiddleHighProcessData();
    InventorySource InventoryEventSource;
    NiPointer<bhkNPCollisionObject> spPoseBound;
    PackageStorage RunOncePackage;
    BSTArray<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,BSTArrayHeapAllocator> DeadDetectList;
    BSSimpleList<TESObjectREFR *> RefListChairBed;
    NiPoint3 Rotation;
    NiPoint3 RotationSpeed;
    NiPoint3 ActorMountPosition;
    NiPoint3 FurniturePathPoint;
    NiPoint3 lastSeenPosition;
    ProcessHandle<Actor> hBleedoutAttacker;
    unsigned int eWardState;
    AnimationResponse* spAnimResponse;
    BSTArray<CommandedActorData,BSTArrayHeapAllocator> CommandedActorsA;
    NiNode* pDamageRootNode[26];
    NiNode* pWeaponBone;
    NiAVObject* pHeadNode;
    NiAVObject* pTorsoNode;
    NiAVObject* pFaceTargetSourceNode;
    BSFaceGenNiNode* pFaceNodeSkinned;
    NiPointer<BSLightingShaderProperty> pLightingProperty;
    QueuedItem* pListItemstoEquipUnequip;
    HitData* pLastHitData;
    DeferredHideLimb* pHeadDeferredHideLimb;
    ActiveEffectList ActiveEffects;
    BSAnimationGraphManager* spAnimationGraphManager;
    BSAnimationGraphVariableCache* pAnimationVariableCache;
    BSTArray<SubGraphIdleRootData,BSTArrayHeapAllocator> SubGraphIdleManagerRootA;
    BSSpinLock EquippedItemsLock;
    BSTArray<EquippedItem,BSTArrayHeapAllocator> EquippedItems;
    BSTArray<BSClothExtraData *,BSTArrayHeapAllocator> ClothExtraDataCacheA;
    SubgraphHandles SubGraphHandleA;
    SubgraphList<SubgraphIdentifier> CurrentDefaultSubGraphID;
    SubgraphList<SubgraphIdentifier> RequestedDefaultSubGraphID;
    SubgraphList<SubgraphIdentifier> CurrentWeaponSubGraphID;
    SubgraphList<SubgraphIdentifier> RequestedWeaponSubGraphID;
    IAnimationStanceData* spStanceData;
    BSTArray<StanceNodeEntry, BSTArrayHeapAllocator> NodeLocationArray;
    float fStanceHeightArray[6][2];
    float fHeadHeightOffset;
    ProcessHandle<TESObjectREFR> hCurrentFurniture;
    ProcessHandle<TESObjectREFR> hOccupiedFurniture;
    TESIdleForm* pCurrentIdle;
    ProcessHandle<Actor> hCommandingActor;
    const TESIdleForm* pFurnitureIdle;
    BSFaceGenAnimationData* pFaceAnimationData;
    MagicItem* pCurrentPackageSpell;
    TESObjectWEAP* pLastBoundWeapon;
    NiPointer<bhkCharacterController> spCharController;
    bhkRagdollPenetrationUtil* spPenetrationDetectUtil;
    NiPointer<QueuedFile> spBodyPartPreload;
    TESIdleForm* pLastIdlePlayed;
    AIPerkData* pPerkData;
    NiPoint3 LookAtLocation;
    float fPursueTimer;
    float fFurnitureAngle;
    float fFurnitureEntryFootstepDeltaTarget;
    float fPackageIdleTimer;
    float fEquippedWeight;
    float fDesiredSpeed;
    float fAnimationSpeed;
    float fBleedoutTimer;
    float fBleedoutRate;
    float fBleedoutMaxHealth;
    float fMaxWardPower;
    float fAnimGraphEventTimeout;
    float fTorchEvalTimer;
    float fAlphaMult;
    float fScriptRefractPower;
    float fSleepingTimer;
    float fDeferredKillTimer;
    float fKillMoveTimer;
    float fStaggerTimer;
    float fMountDismountSafetyTimer;
    ProcessTime RangeWaypointIdleTimer;
    int iPackageIdleNumber;
    int iReservationSlot;
    SubgraphIdentifier CurrentFurnitureSubgraphID;
    unsigned int iCurrentFurnitureMarkerId;
    unsigned int iOccupiedFurnitureMarkerId;
    unsigned __int64 uiNextExtraArrow3DUpdate;
    unsigned int uiDeferredKill;
    unsigned int uiFlareFlags;
    unsigned int eUseItem;
    short iAnimActionSuccess;
    unsigned short usUpdate3DModel;
    unsigned char ucWeaponCullCounter;
    unsigned char eArchetypeChangeType;
    bool bAnimWeaponCull;
    bool bAimingTarget;
    bool bDoneClothesChange;
    bool bPickPackIdle;
    bool bDoneOnce;
    bool bRefreshFlareFlags;
    bool bPickPocketed;
    bool bSummonedCreature;
    bool bForceNextUpdate;
    bool bPlayedBeginIdles;
    bool bPlayedEndIdles;
    bool bQuickPlacement;
    bool bBeenAttacked;
    bool bAlwaysHit;
    bool bDoNoDamage;
    bool bSoulTrapped;
    bool bLookAt;
    bool bEating;
    bool bCalcLight;
    bool bPreventCombat;
    bool bDyingFromBleedout;
    bool bFleeing;
    bool bInstantGetOut;
    bool bHostileGuard;
    bool bStopIdleFailed;
    bool bKillQueued;
    bool bRagdollInstant;
    bool bScriptDeferredKill;
    bool bFurnitureEntryLeftFootFirst;
    bool bFurnitureAnimationPlayed;
    bool bQueuedInstantInteractionAnimation;
    bool bQueuedModifyInitialAnimationPose;
    bool bAvoidPlayer;
    bool bUsingPathingFaceTargetWhileTrackingOutOfRange;
};
static_assert(sizeof(MiddleHighProcessData) == 0x4c0, "Process data size");

// src: PC_PDB_2019 0x140e83fb0
MiddleHighProcessData::MiddleHighProcessData()
    : RefListChairBed(0),
      Rotation(NiPoint3::ZERO),
      RotationSpeed(NiPoint3::ZERO),
      ActorMountPosition(NiPoint3::ZERO),
      FurniturePathPoint(NiPoint3::ZERO),
      lastSeenPosition(NiPoint3::ZERO),
      hBleedoutAttacker(BSUntypedPointerHandle_21_5_hNull),
      eWardState(0),
      spAnimResponse(0),
      pWeaponBone(0),
      pHeadNode(0),
      pTorsoNode(0),
      pFaceTargetSourceNode(0),
      pFaceNodeSkinned(0),
      pListItemstoEquipUnequip(0),
      pLastHitData(0),
      pHeadDeferredHideLimb(0),
      spAnimationGraphManager(0),
      pAnimationVariableCache(0),
      SubGraphHandleA(7),
      spStanceData(0),
      fHeadHeightOffset(0.0f),
      hCurrentFurniture(BSUntypedPointerHandle_21_5_hNull),
      hOccupiedFurniture(0),
      pCurrentIdle(0),
      hCommandingActor(BSUntypedPointerHandle_21_5_hNull),
      pFurnitureIdle(0),
      pFaceAnimationData(0),
      pCurrentPackageSpell(0),
      pLastBoundWeapon(0),
      spPenetrationDetectUtil(0),
      pLastIdlePlayed(0),
      pPerkData(0),
      LookAtLocation(NiPoint3::ZERO),
      fPursueTimer(0.0f),
      fFurnitureAngle(0.0f),
      fFurnitureEntryFootstepDeltaTarget(-1.0f),
      fPackageIdleTimer(-1.0f),
      fEquippedWeight(0.0f),
      fDesiredSpeed(0.0f),
      fAnimationSpeed(0.0f),
      fBleedoutTimer(0.0f),
      fBleedoutRate(0.0f),
      fBleedoutMaxHealth(0.0f),
      fMaxWardPower(-1.0f),
      fAnimGraphEventTimeout(0.0f),
      fTorchEvalTimer(0.0f),
      fAlphaMult(1.0f),
      fScriptRefractPower(0.0f),
      fSleepingTimer(0.0f),
      fDeferredKillTimer(0.0f),
      fKillMoveTimer(0.0f),
      fStaggerTimer(0.0f),
      fMountDismountSafetyTimer(-FLT_MAX),
      RangeWaypointIdleTimer(-FLT_MAX),
      iPackageIdleNumber(-1),
      iReservationSlot(-1),
      iCurrentFurnitureMarkerId(0xffffffff),
      iOccupiedFurnitureMarkerId(0xffffffff),
      uiNextExtraArrow3DUpdate(0),
      uiDeferredKill(0),
      uiFlareFlags(0),
      eUseItem(0),
      iAnimActionSuccess(2),
      usUpdate3DModel(0),
      ucWeaponCullCounter(2),
      eArchetypeChangeType(0),
      bAnimWeaponCull(false),
      bAimingTarget(false),
      bDoneClothesChange(false),
      bPickPackIdle(false),
      bDoneOnce(false),
      bRefreshFlareFlags(false),
      bPickPocketed(false),
      bSummonedCreature(false),
      bForceNextUpdate(false),
      bPlayedBeginIdles(false),
      bPlayedEndIdles(false),
      bQuickPlacement(false),
      bBeenAttacked(false),
      bAlwaysHit(false),
      bDoNoDamage(false),
      bSoulTrapped(false),
      bLookAt(false),
      bEating(false),
      bCalcLight(false),
      bPreventCombat(false),
      bDyingFromBleedout(false),
      bFleeing(false),
      bInstantGetOut(false),
      bHostileGuard(false),
      bStopIdleFailed(false),
      bKillQueued(false),
      bRagdollInstant(false),
      bScriptDeferredKill(false),
      bFurnitureEntryLeftFootFirst(false),
      bFurnitureAnimationPlayed(false),
      bQueuedInstantInteractionAnimation(false),
      bQueuedModifyInitialAnimationPose(false),
      bAvoidPlayer(true),
      bUsingPathingFaceTargetWhileTrackingOutOfRange(false)
{
    ActorPackage_NullOut(RunOncePackage.get());
    memset(pDamageRootNode, 0, sizeof(pDamageRootNode));
    memset(static_cast<void*>(fStanceHeightArray), 0, sizeof(fStanceHeightArray));

    const hkVector4f& unit = hkVector4f::getConstant<HK_QUADREAL_1>();
    if (!spPoseBoundUnitBoxShape) {
        hknpConvexShape::BuildConfig shapeBuildConfig;
        shapeBuildConfig.m_buildFaces = true;
        shapeBuildConfig.m_buildMassProperties = false;
        spPoseBoundUnitBoxShape.setAndDontIncrementRefCount(
            hknpConvexShape::createFromHalfExtents(unit, 0.01f, shapeBuildConfig));
    }
    hknpScaledConvexShape* shape = new hknpScaledConvexShape(spPoseBoundUnitBoxShape, unit, hknpShape::DEFAULT_SCALE);
    hknpPhysicsSystemData* system = new hknpPhysicsSystemData;
    hknpBodyCinfo& body = system->m_bodyCinfos.expandOne();
    body.m_collisionFilterInfo = 0x50008;
    body.m_flags.orWith(0x80100);
    body.m_shape = shape;
    body.m_materialId = static_cast<unsigned short>(system->m_materials.getSize());
    system->m_materials.expandOne().m_triggerType = 2;
    body.m_motionId = system->m_motionCinfos.getSize();
    hknpMotionCinfo& motion = system->m_motionCinfos.expandOne();
    motion.initializeAsKeyFramed(&body, 1);
    motion.m_motionPropertiesId = 0xffff;
    system->m_referencedObjects.pushBack(shape);
    shape->removeReference();

    bhkPhysicsSystem* physics = new bhkPhysicsSystem(*system);
    system->removeReference();

    MemoryContextScope context(0x41);
    spPoseBound = new bhkNPCollisionObjectUnlinked(0, *physics);
}
}   // namespace ns_MiddleHighProcessData_ctor
#pragma pop_macro("BSSIMPLELIST_SPECIAL_MEMBERS")
#pragma pop_macro("BSSPINLOCK_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("HKVOLATILE_SPECIAL_MEMBERS")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")

// @f4 0x140e863f0  game/ai/AIProcess_MiddleHigh.cpp:3628
namespace ns_AIProcess_MiddleHigh_lambda_e7e5ec99_operator_call {

class Actor {
public:
    uint8_t _pad[0x20];
    BSHandleRefObject refCount;
};

template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(nullptr) {}

    NiPointer(const NiPointer& rhs) : m_pObject(rhs.m_pObject) {
        T* p = rhs.m_pObject;
        if (p) {
            p->refCount.IncRefCount();
        }
        m_pObject = p;
    }

    ~NiPointer() {
        if (m_pObject) {
            m_pObject->refCount.DecRefCount();
        }
    }

    T* m_pObject;
};

struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    static void Acquire(T* p) {
        if (p) {
            _InterlockedIncrement(&p->uiRefCount);
        }
    }

    template <class T>
    static void Release(T* p) {
        if (p && _InterlockedDecrement(&p->uiRefCount) == 0) {
            delete p;
        }
    }
};

template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer(const BSTSmartPointer& rhs) : m_pObject(rhs.m_pObject) {
        RefCount::Acquire(m_pObject);
    }

    ~BSTSmartPointer() {
        RefCount::Release(m_pObject);
    }

    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

class RefrInteraction {
public:
    virtual ~RefrInteraction();
    volatile long uiRefCount;

    bool GetActor(NiPointer<Actor>& outActor) const;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    unsigned int Add(const T& item) {
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        unsigned int idx = AddUninitialized(functor, capacity, sizeof(T));
        if (idx != 0xFFFFFFFFu) {
            ::new (static_cast<T*>(data) + idx) T(item);
        }
        return idx;
    }
};

extern "C" {
extern Actor* TESObjectREFR_pPlayerRefr;
}

struct CollectRidersFunctor {
    BSTArray<NiPointer<Actor>, BSScrapArrayAllocator>* riders;

    uint32_t operator()(BSTSmartPointer<RefrInteraction> arspInteraction) const;
};

// src: PC_PDB_2019 0x140e863f0
uint32_t CollectRidersFunctor::operator()(BSTSmartPointer<RefrInteraction> arspInteraction) const {
    NiPointer<Actor> sprider;
    arspInteraction->GetActor(sprider);
    if (sprider.m_pObject && sprider.m_pObject != TESObjectREFR_pPlayerRefr) {
        riders->Add(sprider);
    }
    return 1;
}
}   // namespace ns_AIProcess_MiddleHigh_lambda_e7e5ec99_operator_call

// @f4 0x140e87120  game/ai/AIProcess_MiddleHigh.cpp:5448
namespace ns_AIProcess_MiddleHigh_lambda_026f3c46_operator_call {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}


// Scoped read lock.  src: PC_PDB_2019 (BSAutoReadLock)
class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock& arLock) : pLock(&arLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;
};

// src: modding community (BSTArray over the shared allocator and base)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(const T* apItem) : pItem(apItem) {}
        bool operator!=(const const_iterator& arRhs) const { return pItem != arRhs.pItem; }
        const_iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        const T& operator*() const { return *pItem; }
        const T* operator->() const { return pItem; }

        const T* pItem;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }

    // Visits the elements until the functor stops.
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor) const
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it)
        {
            eResult = functor(*it);
            if (eResult != BSContainer::Continue)
                break;
        }
        return eResult;
    }
};

class TESBoundObject;


class TBO_InstanceData
{
public:
    virtual ~TBO_InstanceData();

    long iRefCount;   // BSIntrusiveRefCounted
};

// src: PC_PDB_2019 (BGSObjectInstance: the object and its instance data)
class BGSObjectInstance
{
public:
    BGSObjectInstance(const BGSObjectInstance& arRhs);
    ~BGSObjectInstance()
    {
        TBO_InstanceData* pData = spInstanceData;
        if (pData && _InterlockedDecrement(&pData->iRefCount) == 0)
            delete pData;
    }

    TESForm* pObject;
    TBO_InstanceData* spInstanceData;
};

// src: PC_PDB_2019 (BGSEquipType::GetEquipSlotIndex)
class BGSEquipType
{
public:
    static unsigned int GetEquipSlotIndex(const BGSObjectInstance& arObject, const BGSEquipSlot* apSlot);
};

// src: PC_PDB_2019 (EquippedItem: the object instance, then its slot)
class EquippedItem : public BGSObjectInstance
{
public:
    const BGSEquipSlot* pEquipSlot;
};

// src: PC_PDB_2019 (BGSInventoryItem, 16 bytes)
class BGSInventoryItem
{
public:
    struct Stack;

    static BGSInventoryItem& GetScratchItem();

    TESBoundObject* pObject;
    Stack* pStackData;
};

// src: PC_PDB_2019 (BGSInventoryList: its items at 0x58, its lock at 0x78)
class BGSInventoryList
{
public:
    // Finds whether the object in the given slot can be unequipped.
    struct CanUnequipObjectFunctor
    {
        CanUnequipObjectFunctor(const BGSObjectInstance& arObject, unsigned int auiSlotIndex)
            : kObject(arObject), uiSlotIndex(auiSlotIndex), bCanUnequip(true)
        {
        }
        BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem);

        BGSObjectInstance kObject;
        unsigned int uiSlotIndex;
        bool bCanUnequip;
    };

    char cEventSource[0x58];
    BSTArray<BGSInventoryItem> data;
    unsigned int uiPad70;
    float fCachedWeight;
    BSReadWriteLock rwLock;
};


// src: PC_PDB_2019 (TESObjectREFR::pInventoryList at 0xf8)
class Actor
{
public:
    char cTESObjectREFR[0xf8];
    BGSInventoryList* pInventoryList;
};

TESContainer* TESObjectREFR_HasContainer(Actor* apRef);   // TESObjectREFR::HasContainer

// The container lambda: visits the base container's objects through the scratch item.
struct ContainerObjectVisitor
{
    BGSInventoryItem& rScratchItem;
    BGSInventoryList::CanUnequipObjectFunctor& rFunctor;
};

void TESContainer_ForEachContainerObject_lambda_07aa5aec(TESContainer* apContainer, const ContainerObjectVisitor& arFunctor);   // TESContainer::ForEachContainerObject<lambda>

// src: PC_PDB_2019 (ActorEquipManager)
class ActorEquipManager
{
public:
    bool UnequipObject(Actor* apActor, const BGSObjectInstance& arObject, unsigned int auiNumber, const BGSEquipSlot* apSlot, unsigned int auiStackID,
                       bool abPreventEquip, bool abForceUnequip, bool abPlaySound, bool abApplyNow, const BGSEquipSlot* apSlotBeingReplaced);
};

extern ActorEquipManager* BSTSingletonSDMBase_pinstanceS_ActorEquipManager;   // ActorEquipManager::pinstanceS

// A lambda in AIProcess_MiddleHigh.cpp that unequips an equipped item when the inventory allows it: what it captures.
class UnequipEquippedItemFunctor
{
public:
    BSContainer::ForEachResult AIProcess_MiddleHigh_lambda_026f3c46_operator_call(const EquippedItem& arEquippedItem) const;

    Actor*& rpActor;
};

// Unequips one equipped item of the actor, unless something in the inventory keeps it equipped.
BSContainer::ForEachResult UnequipEquippedItemFunctor::AIProcess_MiddleHigh_lambda_026f3c46_operator_call(const EquippedItem& arEquippedItem) const
{
    BGSInventoryList::CanUnequipObjectFunctor checkCanUnequip(arEquippedItem, BGSEquipType::GetEquipSlotIndex(arEquippedItem, arEquippedItem.pEquipSlot));
    BGSInventoryList* pList = rpActor->pInventoryList;
    if (pList)
    {
        BSAutoReadLock kLock(pList->rwLock);
        pList->data.ForEach(checkCanUnequip);
    }
    else
    {
        TESContainer* pContainer = TESObjectREFR_HasContainer(rpActor);
        if (pContainer)
        {
            ContainerObjectVisitor kVisitor = { BGSInventoryItem::GetScratchItem(), checkCanUnequip };
            TESContainer_ForEachContainerObject_lambda_07aa5aec(pContainer, kVisitor);
        }
    }
    if (checkCanUnequip.bCanUnequip)
        BSTSingletonSDMBase_pinstanceS_ActorEquipManager->UnequipObject(rpActor, arEquippedItem, 1, 0, 0xffffffff, false, false, true, false, 0);
    return BSContainer::Continue;
}
}   // namespace ns_AIProcess_MiddleHigh_lambda_026f3c46_operator_call

// @f4 0x140e872e0  game/ai/AIProcess_MiddleHigh.cpp:5465
namespace ns_AIProcess_MiddleHigh_lambda_e232aac2_operator_call {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}


// Scoped read lock.  src: PC_PDB_2019 (BSAutoReadLock)
class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock& arLock) : pLock(&arLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;
};

// src: modding community (BSTArray over the shared allocator and base)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(const T* apItem) : pItem(apItem) {}
        bool operator!=(const const_iterator& arRhs) const { return pItem != arRhs.pItem; }
        const_iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        const T& operator*() const { return *pItem; }
        const T* operator->() const { return pItem; }

        const T* pItem;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }
};

class TESBoundObject;


class TBO_InstanceData
{
public:
    virtual ~TBO_InstanceData();

    long iRefCount;   // BSIntrusiveRefCounted
};

// src: PC_PDB_2019 (BGSObjectInstance: the object and its instance data)
class BGSObjectInstance
{
public:
    BGSObjectInstance(const BGSObjectInstance& arRhs);
    ~BGSObjectInstance()
    {
        TBO_InstanceData* pData = spInstanceData;
        if (pData && _InterlockedDecrement(&pData->iRefCount) == 0)
            delete pData;
    }

    TESForm* pObject;
    TBO_InstanceData* spInstanceData;
};

// src: PC_PDB_2019 (BGSEquipType::GetEquipSlotIndex)
class BGSEquipType
{
public:
    static unsigned int GetEquipSlotIndex(const BGSObjectInstance& arObject, const BGSEquipSlot* apSlot);
};

// src: PC_PDB_2019 (EquippedItem: the object instance, then its slot)
class EquippedItem : public BGSObjectInstance
{
public:
    const BGSEquipSlot* pEquipSlot;
};

// src: PC_PDB_2019 (BGSInventoryItem, 16 bytes)
class BGSInventoryItem
{
public:
    struct Stack;

    static BGSInventoryItem& GetScratchItem();

    TESBoundObject* pObject;
    Stack* pStackData;
};

// src: PC_PDB_2019 (BGSInventoryList: its items at 0x58, its lock at 0x78)
class BGSInventoryList
{
public:
    // Finds whether the object in the given slot can be unequipped.
    struct CanUnequipObjectFunctor
    {
        CanUnequipObjectFunctor(const BGSObjectInstance& arObject, unsigned int auiSlotIndex)
            : kObject(arObject), uiSlotIndex(auiSlotIndex), bCanUnequip(true)
        {
        }
        BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem);

        BGSObjectInstance kObject;
        unsigned int uiSlotIndex;
        bool bCanUnequip;
    };

    char cEventSource[0x58];
    BSTArray<BGSInventoryItem> data;
    unsigned int uiPad70;
    float fCachedWeight;
    BSReadWriteLock rwLock;
};


// src: PC_PDB_2019 (TESObjectREFR::pInventoryList at 0xf8)
class Actor
{
public:
    char cTESObjectREFR[0xf8];
    BGSInventoryList* pInventoryList;
};

TESContainer* TESObjectREFR_HasContainer(Actor* apRef);   // TESObjectREFR::HasContainer

// The container lambda: visits the base container's objects through the scratch item.
struct ContainerObjectVisitor
{
    BGSInventoryItem& rScratchItem;
    BGSInventoryList::CanUnequipObjectFunctor& rFunctor;
};

void TESContainer_ForEachContainerObject_lambda_07aa5aec(TESContainer* apContainer, const ContainerObjectVisitor& arFunctor);   // TESContainer::ForEachContainerObject<lambda>

// The lambda in AIProcess_MiddleHigh.cpp that checks an equipped item can be unequipped: what it captures, in order.
class lambda_e232aac21399607187c788e62a77e6da
{
public:
    BSContainer::ForEachResult operator()(const EquippedItem& arEquippedItem) const;

    Actor*& rpActor;
};

// src: PC_PDB_2019 0x140e872e0
BSContainer::ForEachResult lambda_e232aac21399607187c788e62a77e6da::operator()(const EquippedItem& arEquippedItem) const
{
    BGSInventoryList::CanUnequipObjectFunctor checkCanUnequip(arEquippedItem, BGSEquipType::GetEquipSlotIndex(arEquippedItem, arEquippedItem.pEquipSlot));
    Actor* pActor = rpActor;
    BGSInventoryList* pList = pActor->pInventoryList;
    if (pList)
    {
        BSAutoReadLock kLock(pList->rwLock);
        for (BSTArray<BGSInventoryItem>::const_iterator it = pList->data.begin(), itEnd = pList->data.end(); it != itEnd; ++it)
        {
            if (checkCanUnequip(*it) != BSContainer::Continue)
                break;
        }
    }
    else
    {
        TESContainer* pContainer = TESObjectREFR_HasContainer(pActor);
        if (pContainer)
        {
            ContainerObjectVisitor kVisitor = { BGSInventoryItem::GetScratchItem(), checkCanUnequip };
            TESContainer_ForEachContainerObject_lambda_07aa5aec(pContainer, kVisitor);
        }
    }
    return checkCanUnequip.bCanUnequip ? BSContainer::Continue : BSContainer::Stop;
}
}   // namespace ns_AIProcess_MiddleHigh_lambda_e232aac2_operator_call

// @f4 0x140e87450  game/ai/AIProcess_MiddleHigh.cpp:5969
namespace ns_AIProcess_MiddleHigh_lambda_fe7b3b38_operator_call {
inline long AtomicDecrement(volatile long* v)
{
    long count = _InterlockedDecrement(v);
    return count;
}

struct NiRefObject {
    virtual void v0() = 0;
    virtual void Release() = 0;
    volatile long refCount;
};

struct Ref {
    Ref() throw() : ptr(0) {}
    ~Ref() throw() {
        NiRefObject* p = ptr;
        if (p && AtomicDecrement(&p->refCount) == 0)
            p->Release();
    }
    NiRefObject* ptr;
};

struct TESModel {
    virtual void v0();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void v5();
    virtual void v6();
    virtual void* Get();
};

struct Target {
    char pad[0x78];
    TESModel provider;
};

struct Owner {
    char pad[0x10];
    void* key;
    char pad2[0x40];
    void* source;
    char pad3[8];
    void* slot;
};

struct Args {
    void* first;
    void* second;
    char pad[0x10];
    Owner* owner;
};

void* ResolveOverrideWithFallbacks(const void*, const void*, const void*) throw();
void* AllocateDefaultAlignedBytes(uint64_t size) throw();
bool QueuedFile_GetAllChildrenFinished(void*) throw();
uint32_t BGSProjectile_GetPreCloneCount(void*, Args*) throw();
bool BSModelDB_FindModel(void*, Ref*) throw();
void* BSCloneReserver_ctor(void*, NiRefObject*, uint32_t) throw();
void NiPointer_BSCloneReserver_operator_assign_AIProcess_MiddleHigh(void** slot, void* value) throw();

int AIProcess_MiddleHigh_lambda_fe7b3b38_operator_call(void* unused, Args* arEquippedWeapon)
{
    Owner* owner = arEquippedWeapon->owner;
    if (arEquippedWeapon->first) {
        void* r = ResolveOverrideWithFallbacks(arEquippedWeapon->first, owner->key, arEquippedWeapon->second);
        if (r) {
            if (!owner->slot && owner->source && QueuedFile_GetAllChildrenFinished(owner->source)) {
                uint32_t n = BGSProjectile_GetPreCloneCount(r, arEquippedWeapon);
                if (n) {
                    Ref spnode;
                    Target* t = (Target*)r;
                    void* p = t->provider.Get();
                    if (BSModelDB_FindModel(p, &spnode) && spnode.ptr) {
                        void* obj = 0;
                        void* mem = AllocateDefaultAlignedBytes(0x20);
                        if (mem)
                            obj = BSCloneReserver_ctor(mem, spnode.ptr, n);
                        NiPointer_BSCloneReserver_operator_assign_AIProcess_MiddleHigh(&owner->slot, obj);
                    }
                }
            }
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_AIProcess_MiddleHigh_lambda_fe7b3b38_operator_call

// @f4 0x140e87780  game/ai/AIProcess_MiddleHigh.cpp:9857
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_SetWeaponBonesCulledHelper {
// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// The shared header's own switch: it declares the array base's constructor and destructor and the allocator
// functor's virtual destructor and const members, which the game's code uses.
#define BSTARRAY_SPECIAL_MEMBERS



// src: PDB 1.10.155 (the array over the shared BSTArray.h base types: the constructor with a reserve size, the
// destructor, Clear and InitialReserve with their parameters); the inline members with their bodies as the template
// defines them, the constructor after its copy 0x140820180
template <class T, class BlockAllocator>
class BSTArray : protected BlockAllocator, public BSTArrayBase
{
public:
    BSTArray(unsigned int aiReserveSize) { InitialReserve(aiReserveSize); }
    ~BSTArray() { Clear(true); }

    void Clear(bool abFreeMemory)
    {
        T* item = static_cast<T*>(this->QBuffer());
        if (item)
        {
            unsigned int count = size;
            for (unsigned int i = 0; i < count; ++i)
            {
                item->~T();
                ++item;
            }
            if (abFreeMemory)
                this->Deallocate();
            size = 0;
        }
    }

private:
    bool InitialReserve(unsigned int aiReserveSize)
    {
        return BSTArrayBase::InitialReserve(BSTArrayAllocatorFunctor<BlockAllocator>(this), aiReserveSize, sizeof(T));
    }
};

// src: PDB 1.10.155 (base, the constructor with a reserve size and its parameter, after its copy 0x1408200a0)
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
public:
    BSScrapArray(unsigned int auiReserveSize) : BSTArray<T, BSScrapArrayAllocator>(auiReserveSize) {}
};

// src: PDB 1.10.155 (enumerators)
namespace BSContainer
{
enum ForEachResult
{
    Stop = 0,
    Continue = 1,
    SkipChildren = 2
};
}

// src: PDB 1.10.155 (the enumerator used here)
enum ENUM_FORM_ID
{
    WEAP_ID = 0x2B
};



class TESRace
{
public:
    bool QDisableWeaponCulling() const { return (Data.uiFlags2 & 0x10000) != 0; }

private:
    uint8_t unknown000[0x180];
    RACE_DATA Data;
};


// src: PDB 1.10.155 (Get3D with the array; the size, 0x110)
class TESObjectREFR : public TESForm
{
public:
    bool Get3D(BSScrapArray<NiAVObject*>& ar3DA) const;

private:
    uint8_t unknown020[0xF0];
};

class AIProcess;

// src: PDB 1.10.155 (members); a private stand-in until include/ has it
class Actor : public TESObjectREFR
{
public:
    uint8_t unknown110[0x1F0];
    AIProcess* pCurrentProcess;
    uint8_t unknown308[0x110];
    TESRace* pRace;
};

// src: PDB 1.10.155 (the closure's members in its order and kind, its constructor and call operator; the closure's
// name is ours): SetWeaponBonesCulledHelper's lambda; its call operator is the game's 0x140e87890, declared here
struct WeaponBonesCuller
{
    WeaponBonesCuller(BSScrapArray<NiAVObject*>& actor3DA, const Actor& arActor, bool& abCullStateToSet, bool& breturnVal)
        : actor3DA(actor3DA), arActor(arActor), abCullStateToSet(abCullStateToSet), breturnVal(breturnVal)
    {
    }

    BSContainer::ForEachResult operator()(const EquippedWeapon& arEquippedWeapon) const;

    BSScrapArray<NiAVObject*>& actor3DA;
    const Actor& arActor;
    bool& abCullStateToSet;
    bool& breturnVal;
};

// src: f4decomp shared symbol map (the name: the map's placeholder for the unnamed lambda type of
// AIProcess::ForEachEquippedWeapon, of which it gives this instance's ForEachEquippedItem); PDB 1.10.155 (the closure's
// member, its constructor and call operator): the lambda ForEachEquippedWeapon wraps the given functor in, for the
// equipped items of the weapon form type
struct EquippedItemFormTypeFilter
{
    EquippedItemFormTypeFilter(const WeaponBonesCuller& arFunctor) : arFunctor(arFunctor) {}

    BSContainer::ForEachResult operator()(const EquippedItem& arItem) const;

    const WeaponBonesCuller& arFunctor;
};

// src: PDB 1.10.155 (the member templates ForEachEquippedItem and ForEachEquippedWeapon with their parameters);
// ForEachEquippedWeapon with the template's body, its lambda written out as the closure above (this instance's, the
// only one this unit makes); a private stand-in until include/ has it
class AIProcess
{
public:
    template <class Filter>
    BSContainer::ForEachResult ForEachEquippedItem(unsigned char aeFormType, const Filter& arFunctor) const;

    template <class WeaponFunctor>
    BSContainer::ForEachResult ForEachEquippedWeapon(const WeaponFunctor& arFunctor) const
    {
        return ForEachEquippedItem(WEAP_ID, EquippedItemFormTypeFilter(arFunctor));
    }
};

// `anonymous namespace'::SetWeaponBonesCulledHelper (src: PC_PDB_2019 0x140e87780, function and parameter names; PDB
// 1.10.155, local names), under its placeholder because the anonymous namespace's name cannot be bound. Culls or
// shows the bones of the actor's equipped weapons in all of its 3D; true when any bone changed.
bool SetWeaponBonesCulledHelper(const Actor& arActor, bool abCullStateToSet)
{
    bool breturnVal = false;
    if (!arActor.pRace->QDisableWeaponCulling())
    {
        BSScrapArray<NiAVObject*> actor3DA(2);
        arActor.Get3D(actor3DA);
        if (actor3DA.size != 0)
            arActor.pCurrentProcess->ForEachEquippedWeapon(
                WeaponBonesCuller(actor3DA, arActor, abCullStateToSet, breturnVal));
    }
    return breturnVal;
}
}   // namespace ns_SetWeaponBonesCulledHelper
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x140e885b0  bscore/BSTArray.inl:653
namespace ns_BSTArray_Add_SubGraphIdleRootData {

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};


// src: PC_PDB_2019 SubGraphIdleRootData
struct SubGraphIdleRootData {
    SubGraphIdleRootData(const SubgraphIdentifier& aSubGraphID, const BSFixedString& aIdleRootName, bool abForFirstPerson)
        : SubGraphID(aSubGraphID), IdleRootName(aIdleRootName), cCount(0), cActiveCount(0), bForFirstPerson(abForFirstPerson)
    {
    }

    SubgraphIdentifier SubGraphID;
    BSFixedString IdleRootName;
    uint8_t cCount;
    uint8_t cActiveCount;
    bool bForFirstPerson;
};

// A BSTArray<SubGraphIdleRootData, BSTArrayHeapAllocator>.  src: PC_PDB_2019 0x140e885b0
class Unknown_Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    // Builds a SubGraphIdleRootData at the end; returns its index.  src: PC_PDB_2019 0x140e885b0
    uint32_t BSTArray_Add_SubGraphIdleRootData(const SubgraphIdentifier& aP0, const BSFixedString& aP1, bool aP2);
};

uint32_t Unknown_Array::BSTArray_Add_SubGraphIdleRootData(const SubgraphIdentifier& aP0, const BSFixedString& aP1, bool aP2)
{
    Unknown_Functor functor;
    functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
    functor.allocator = this;
    uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(SubGraphIdleRootData));
    functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    if (index != 0xffffffff) {
        new (static_cast<SubGraphIdleRootData*>(data) + index) SubGraphIdleRootData(aP0, aP1, aP2);
    }
    return index;
}
}   // namespace ns_BSTArray_Add_SubGraphIdleRootData

// @f4 0x140e88660  bscore/BSTArray.inl:629
namespace ns_BSTArray_BSFixedString_BSScrapArrayAllocator_Add_BSFixedString {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct ArrayAllocatorFunctor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// The engine's dynamic array.  src: PC_PDB_2019
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    template <class A1>
    uint32_t Add(A1 first);
};


// src: PC_PDB_2019 0x140e88660
template <>
template <>
uint32_t BSTArray<BSFixedString, BSScrapArrayAllocator>::Add<const BSFixedString&>(const BSFixedString& first)
{
    ArrayAllocatorFunctor functor;
    functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
    functor.allocator = this;
    uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(BSFixedString));
    functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    if (index != 0xFFFFFFFF) {
        new (static_cast<BSFixedString*>(data) + index) BSFixedString(first);
    }
    return index;
}
}   // namespace ns_BSTArray_BSFixedString_BSScrapArrayAllocator_Add_BSFixedString

// @f4 0x140e88790  bscore/BSTArray.h:614
namespace ns_BSTArray_ConditionalRemove_SubGraphIdleRootData {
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

    // Removes elements and fills the gap with the last ones.
    void RemoveFast(uint32_t auiIndex, uint32_t auiCount)
    {
        const uint32_t uiTail = size - auiIndex - auiCount;
        const uint32_t uiMoveCount = uiTail < auiCount ? uiTail : auiCount;
        for (uint32_t i = 0; i < auiCount; ++i)
            static_cast<T*>(Allocator::data)[auiIndex + i].~T();
        MoveItems(Allocator::data, auiIndex, size - uiMoveCount, uiMoveCount, sizeof(T));
        size -= auiCount;
    }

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

namespace BSStringPool
{
    class Entry;
}


// src: PC_PDB_2019 (SubGraphIdleRootData, 24 bytes: the root's name at 0x8, two flags at 0x10 and 0x11; names assumed)
struct SubGraphIdleRootData
{
    void* pRoot;
    BSFixedString strName;              // 0x08
    unsigned char ucLoading;            // 0x10
    unsigned char ucReferenceCount;     // 0x11
};

// The lambda in AIProcess_MiddleHigh.cpp that marks the roots that are referenced and no longer loading.
class lambda_405b5eaf775c73550d65684c6abb5d81
{
public:
    BSContainer::ForEachResult operator()(const SubGraphIdleRootData& arData, bool& rbRemove) const
    {
        if (arData.ucReferenceCount > 0 && !arData.ucLoading)
            rbRemove = true;
        return BSContainer::Continue;
    }
};

// Removes the elements the functor marks, until the functor stops.
// src: PC_PDB_2019 0x140e88790
template <class T, class Allocator>
template <class F>
void BSTArray<T, Allocator>::ConditionalRemove(const F& aFunctor, bool abRemoveFast)
{
    BSTArrayIterator<T> it = begin();
    BSContainer::ForEachResult eResult = BSContainer::Continue;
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

template void BSTArray<SubGraphIdleRootData>::ConditionalRemove<lambda_405b5eaf775c73550d65684c6abb5d81>(
    const lambda_405b5eaf775c73550d65684c6abb5d81& aFunctor, bool abRemoveFast);
}   // namespace ns_BSTArray_ConditionalRemove_SubGraphIdleRootData

// @f4 0x140e89ee0  bsanimation/BSAnimationGraphManager.h:157
namespace ns_BSAnimationGraphManager_ForEachAnimationGraph_ResetRagdollFunctor {
struct Element { void* item; };

struct ElementList {
    uint32_t capacityFlags;
    Element* heapData;
    BSTArrayBase base;

    Element* begin() { return (capacityFlags & 0x80000000) ? reinterpret_cast<Element*>(&heapData) : heapData; }
};

struct BSAnimationGraphManager {
    char field_00[0x40];
    ElementList spGraphA;
    char field_58[0x70];
    BSSpinLock lock;
    void ForEachAnimationGraph(void* context);
};

extern __declspec(thread) uint32_t etMemContextS;

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t spins);
uint32_t RagdollSystemUtils_ResetRagdollFunctor_operator_call(void* context, Element* element);

struct AutoLock {
    BSSpinLock* lock;

    AutoLock(BSSpinLock* target) : lock(target) { BSSpinLock_Lock(lock, 0); }
    ~AutoLock()
    {
        if (lock) {
            lock->Unlock();
        }
    }
};

struct TagScope {
    uint32_t previous;
    TagScope(uint32_t value) { previous = etMemContextS; etMemContextS = value; }
    ~TagScope() { etMemContextS = previous; }
};

// Visits each element of a locked list until a visit reports failure.
void BSAnimationGraphManager::ForEachAnimationGraph(void* arFunctor)
{
    TagScope tag(0x73);
    {
        AutoLock guard(&lock);
        uint32_t result = 1;
        for (uint32_t index = 0; index < spGraphA.base.size && result == 1; ++index)
            result = RagdollSystemUtils_ResetRagdollFunctor_operator_call(arFunctor, &spGraphA.begin()[index]);
    }
}
}   // namespace ns_BSAnimationGraphManager_ForEachAnimationGraph_ResetRagdollFunctor

// @f4 0x140e8a010  bsanimation/BSAnimationGraphManager.h:157
namespace ns_BSAnimationGraphManager_ForEachAnimationGraph_RestoreOriginalMassInRagdollFunctor {
struct Element { void* item; };

struct ElementList {
    uint32_t capacityFlags;
    Element* heapData;
    BSTArrayBase base;

    Element* begin() { return (capacityFlags & 0x80000000) ? reinterpret_cast<Element*>(&heapData) : heapData; }
};

struct BSAnimationGraphManager {
    char field_00[0x40];
    ElementList spGraphA;
    char field_58[0x70];
    BSSpinLock lock;
    void ForEachAnimationGraph(void* context);
};

extern __declspec(thread) uint32_t etMemContextS;

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t spins);
uint32_t RagdollSystemUtils_RestoreOriginalMassInRagdollFunctor_operator_call(void* context, Element* element);

struct AutoLock {
    BSSpinLock* lock;

    AutoLock(BSSpinLock* target) : lock(target) { BSSpinLock_Lock(lock, 0); }
    ~AutoLock()
    {
        if (lock) {
            lock->Unlock();
        }
    }
};

struct TagScope {
    uint32_t previous;
    TagScope(uint32_t value) { previous = etMemContextS; etMemContextS = value; }
    ~TagScope() { etMemContextS = previous; }
};

// Visits each element of a locked list until a visit reports failure.
void BSAnimationGraphManager::ForEachAnimationGraph(void* arFunctor)
{
    TagScope tag(0x73);
    {
        AutoLock guard(&lock);
        uint32_t result = 1;
        for (uint32_t index = 0; index < spGraphA.base.size && result == 1; ++index)
            result = RagdollSystemUtils_RestoreOriginalMassInRagdollFunctor_operator_call(arFunctor, &spGraphA.begin()[index]);
    }
}
}   // namespace ns_BSAnimationGraphManager_ForEachAnimationGraph_RestoreOriginalMassInRagdollFunctor

// @f4 0x140e8a3a0  game/ai/AIProcess.h:1438
namespace ns_AIProcess_ForEachEquippedItem_lambda_0d0b60ed {
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* apCurrent) : pCurrent(apCurrent) {}

    bool operator!=(const BSTArrayIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    T& operator*() const { return *pCurrent; }
    BSTArrayIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }

private:
    T* pCurrent;
};

namespace BSContainer {
    enum ForEachResult { Stop, Continue };
}

// src: PC_PDB_2019 (class and member names)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin() const { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data)); }
    BSTArrayIterator<T> end() const { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data) + size); }
};


// An equipped item: the object, its instance data, the slot and the equip index.  src: PC_PDB_2019 (struct name).
// Reasoned layout.
struct EquippedItem {
    TESForm* pObject;
    TBO_InstanceData* pInstanceData;
    const BGSEquipSlot* pEquipSlot;
    unsigned int uiEquipIndex;   // +0x18
    EquippedItemData* pData;
};


struct MiddleHighProcessData {
    unsigned char pad00[0x280];
    BSSpinLock equippedItemsLock;
    BSTArray<EquippedItem, BSTArrayHeapAllocator> equippedItems;
};

struct lambda_fe7b3b3829f707ab73188aed2d03b59b;
BSContainer::ForEachResult AIProcess_MiddleHigh_lambda_fe7b3b38_operator_call(const lambda_fe7b3b3829f707ab73188aed2d03b59b*, const EquippedItem&);

struct lambda_0d0b60ed39e666b5abc2ea85ed77d604 {
    const lambda_fe7b3b3829f707ab73188aed2d03b59b& visitor;
    BSContainer::ForEachResult operator()(const EquippedItem& item) const
    {
        return AIProcess_MiddleHigh_lambda_fe7b3b38_operator_call(&visitor, item);
    }
};

class AIProcess {
public:
    template<class F>
    BSContainer::ForEachResult ForEachEquippedItem(unsigned char aeFormType, const F& arFunctor) const;
    MiddleLowProcessData* pMiddleLow;
    MiddleHighProcessData* pMiddleHigh;
};

// src: PC_PDB_2019 0x140e8a3a0
template<>
BSContainer::ForEachResult AIProcess::ForEachEquippedItem<lambda_0d0b60ed39e666b5abc2ea85ed77d604>(unsigned char aeFormType, const lambda_0d0b60ed39e666b5abc2ea85ed77d604& arFunctor) const
{
    BSAutoLock<BSSpinLock> locker(pMiddleHigh ? &pMiddleHigh->equippedItemsLock : 0);
    const BSTArray<EquippedItem, BSTArrayHeapAllocator>* items = pMiddleHigh ? &pMiddleHigh->equippedItems : 0;
    if (items) {
        BSContainer::ForEachResult result = BSContainer::Continue;
        for (auto iter = items->begin(), last = items->end(); iter != last; ++iter) {
            const EquippedItem& item = *iter;
            result = item.pObject->cFormType == aeFormType ? arFunctor(item) : BSContainer::Continue;
            if (result != BSContainer::Continue)
                break;
        }
        return result;
    }
    return BSContainer::Continue;
}
}   // namespace ns_AIProcess_ForEachEquippedItem_lambda_0d0b60ed

// @f4 0x140e8a590  game/ai/AIProcess.h:1438
namespace ns_AIProcess_ForEachEquippedItem_lambda_813b97e1 {
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* apCurrent) : pCurrent(apCurrent) {}

    bool operator!=(const BSTArrayIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    T& operator*() const { return *pCurrent; }
    BSTArrayIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }

private:
    T* pCurrent;
};

namespace BSContainer {
    enum ForEachResult { Stop, Continue };
}

// src: PC_PDB_2019 (class and member names)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin() const { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data)); }
    BSTArrayIterator<T> end() const { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data) + size); }
};


// An equipped item: the object, its instance data, the slot and the equip index.  src: PC_PDB_2019 (struct name).
// Reasoned layout.
struct EquippedItem {
    TESForm* pObject;
    TBO_InstanceData* pInstanceData;
    const BGSEquipSlot* pEquipSlot;
    unsigned int uiEquipIndex;   // +0x18
    EquippedItemData* pData;
};


struct MiddleHighProcessData {
    unsigned char pad00[0x280];
    BSSpinLock equippedItemsLock;
    BSTArray<EquippedItem, BSTArrayHeapAllocator> equippedItems;
};

struct lambda_de09f20b3a8c66d354a03e02ae7fb9c6;
BSContainer::ForEachResult AIProcess_MiddleHigh_lambda_de09f20b_operator_call(const lambda_de09f20b3a8c66d354a03e02ae7fb9c6*, const EquippedItem&);

struct lambda_39f31f38ffbfe5e9c158b3603e0842b4 {
    const lambda_de09f20b3a8c66d354a03e02ae7fb9c6& visitor;
    BSContainer::ForEachResult operator()(const EquippedItem& item) const
    {
        return AIProcess_MiddleHigh_lambda_de09f20b_operator_call(&visitor, item);
    }
};

class AIProcess {
public:
    template<class F>
    BSContainer::ForEachResult ForEachEquippedItem(unsigned char aeFormType, const F& arFunctor) const;
    MiddleLowProcessData* pMiddleLow;
    MiddleHighProcessData* pMiddleHigh;
};

// src: PC_PDB_2019 0x140e8a590
template<>
BSContainer::ForEachResult AIProcess::ForEachEquippedItem<lambda_39f31f38ffbfe5e9c158b3603e0842b4>(unsigned char aeFormType, const lambda_39f31f38ffbfe5e9c158b3603e0842b4& arFunctor) const
{
    BSAutoLock<BSSpinLock> locker(pMiddleHigh ? &pMiddleHigh->equippedItemsLock : 0);
    const BSTArray<EquippedItem, BSTArrayHeapAllocator>* items = pMiddleHigh ? &pMiddleHigh->equippedItems : 0;
    if (items) {
        BSContainer::ForEachResult result = BSContainer::Continue;
        for (auto iter = items->begin(), last = items->end(); iter != last; ++iter) {
            const EquippedItem& item = *iter;
            result = item.pObject->cFormType == aeFormType ? arFunctor(item) : BSContainer::Continue;
            if (result != BSContainer::Continue)
                break;
        }
        return result;
    }
    return BSContainer::Continue;
}
}   // namespace ns_AIProcess_ForEachEquippedItem_lambda_813b97e1

// @f4 0x140e8a690  game/ai/AIProcess.h:1438
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace ns_AIProcess_ForEachEquippedItem_lambda_88b1d2a3 {
#define BSTARRAYHEAP_SPECIAL_MEMBERS
// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// The lambdas are the one AIProcess::ForEachEquippedWeapon wraps its functor in and AIProcess::GenerateStanceData's.

// src: PDB 1.10.155 (function name; class, base, member, method, parameter and enumerator names, the closures' members,
// layouts)

// The heap allocator's accessor, which BSTArray.h declares, with the body of the game's own copy (0x1400248f0); the
// game's code inlines it.// src: PDB 1.10.155 (enumerators)
namespace BSContainer
{
enum ForEachResult
{
    Stop = 0,
    Continue = 1,
    SkipChildren = 2
};
}


// src: PDB 1.10.155 (the virtual destructor, the form type member and GetFormType; the size, 0x20); a private stand-in
// until include/ has it
class TESForm
{
public:
    virtual ~TESForm();

    ENUM_FORM_ID GetFormType() const { return static_cast<ENUM_FORM_ID>(cFormType); }

private:
    uint8_t unknown008[0x12];
    unsigned char cFormType;
    uint8_t unknown01b[0x5];
};


// src: PDB 1.10.155 (members, QObject); a private stand-in until include/ has it
class BGSObjectInstance
{
public:
    TESForm* QObject() const { return pObject; }

    TESForm* pObject;

private:
    uint8_t unknown008[0x8];
};

// src: PDB 1.10.155 (base)
template <class T>
class BGSObjectInstanceT : public BGSObjectInstance
{
};



// src: PDB 1.10.155 (base, GenerateFireLocationData and its parameters); a private stand-in until include/ has it
class EquippedWeaponData : public EquippedItemData
{
public:
    void GenerateFireLocationData(const Actor& arActor, const BGSObjectInstanceT<TESObjectWEAP>& arWeapon,
                                  BGSEquipIndex aEquipIndex);
};

// src: PDB 1.10.155 (members, QItem, QEquipIndex and QData, with the bodies of their copies 0x140012220, 0x1406636d0,
// 0x140663670); a private stand-in until include/ has it
class EquippedItem
{
public:
    const BGSObjectInstance& QItem() const { return Item; }
    BGSEquipIndex QEquipIndex() const { return EquipIndex; }
    EquippedItemData* QData() const { return spData; }

    BGSObjectInstance Item;
    const BGSEquipSlot* pEquipSlot;
    BGSEquipIndex EquipIndex;
    NiPointer<EquippedItemData> spData;
};

// src: PDB 1.10.155 (base, QWeapon and QData, with the bodies of their copies 0x140170550, 0x140663680); a private
// stand-in until include/ has it
class EquippedWeapon : public EquippedItem
{
public:
    const BGSObjectInstanceT<TESObjectWEAP>& QWeapon() const
    {
        return static_cast<const BGSObjectInstanceT<TESObjectWEAP>&>(QItem());
    }
    EquippedWeaponData* QData() const { return static_cast<EquippedWeaponData*>(EquippedItem::QData()); }
};


// src: PDB 1.10.155 (the array over the shared BSTArray.h base types: QEmpty, begin and end); the inline members with
// their bodies as the template defines them; an empty array gives null iterators, as the game's own copies of begin and
// end do
template <class T, class BlockAllocator>
class BSTArray : public BlockAllocator, public BSTArrayBase
{
public:
    // BSTArrayBase's QEmpty in the PDB, which the shared header does not declare, with the body of its copy 0x140014810
    bool QEmpty() const { return size == 0; }

    BSTArrayConstIterator<T> begin() const
    {
        return BSTArrayConstIterator<T>(QEmpty() ? 0 : static_cast<const T*>(this->QBuffer()));
    }
    BSTArrayConstIterator<T> end() const
    {
        return BSTArrayConstIterator<T>(QEmpty() ? 0 : static_cast<const T*>(this->QBuffer()) + size);
    }
};

// src: PDB 1.10.155 (members); a private stand-in until include/ has it
class MiddleHighProcessData
{
public:
    uint8_t unknown000[0x280];
    BSSpinLock EquippedItemsLock;
    BSTArray<EquippedItem, BSTArrayHeapAllocator> EquippedItems;
};


// src: PDB 1.10.155 (members, GetEquippedItemArrayLock and GetEquippedItemArray with the bodies of their copies
// 0x140e7ace0 and 0x140e7ad00, the member template ForEachEquippedItem and its parameters); a private stand-in until
// include/ has it
class AIProcess
{
public:
    BSSpinLock* GetEquippedItemArrayLock() const { return pMiddleHigh ? &pMiddleHigh->EquippedItemsLock : 0; }
    const BSTArray<EquippedItem, BSTArrayHeapAllocator>* GetEquippedItemArray() const
    {
        return pMiddleHigh ? &pMiddleHigh->EquippedItems : 0;
    }

    template <class Filter>
    BSContainer::ForEachResult ForEachEquippedItem(unsigned char aeFormType, const Filter& arFunctor) const;

    MiddleLowProcessData* pMiddleLow;
    MiddleHighProcessData* pMiddleHigh;
};

// src: PDB 1.10.155 (the closure's member in its order and kind, its constructor, its call operator with its parameter;
// the closure's name is ours): GenerateStanceData's lambda, which has each equipped weapon's data generate its fire
// location for the actor
struct FireLocationGenerator
{
    FireLocationGenerator(const Actor& arActor) : arActor(arActor) {}

    BSContainer::ForEachResult operator()(const EquippedWeapon& arEquippedWeapon) const
    {
        arEquippedWeapon.QData()->GenerateFireLocationData(arActor, arEquippedWeapon.QWeapon(),
                                                           arEquippedWeapon.QEquipIndex());
        return BSContainer::Continue;
    }

    const Actor& arActor;
};

// src: PDB 1.10.155 (the closure's member in its order and kind, its constructor, its call operator with its parameter;
// the closure's name is ours): the lambda AIProcess::ForEachEquippedWeapon wraps the given functor in, which passes each
// equipped item of the weapon form type on as an equipped weapon
struct EquippedWeaponForwarder
{
    EquippedWeaponForwarder(const FireLocationGenerator& arFunctor) : arFunctor(arFunctor) {}

    BSContainer::ForEachResult operator()(const EquippedItem& arEquippedItem) const
    {
        return arFunctor(static_cast<const EquippedWeapon&>(arEquippedItem));
    }

    const FireLocationGenerator& arFunctor;
};

// The instance is written as its explicit specialization; the body is the template's. Under the equipped item array's
// lock, each equipped item of the given form type is passed to the functor while it answers Continue.
template <>
BSContainer::ForEachResult AIProcess::ForEachEquippedItem<EquippedWeaponForwarder>(
    unsigned char aeFormType, const EquippedWeaponForwarder& arFunctor) const
{
    BSContainer::ForEachResult result = BSContainer::Continue;
    BSAutoLock<BSSpinLock> locker(GetEquippedItemArrayLock());
    const BSTArray<EquippedItem, BSTArrayHeapAllocator>* pitems = GetEquippedItemArray();
    if (pitems)
    {
        for (const EquippedItem& item : *pitems)
        {
            if (item.QItem().QObject()->GetFormType() == aeFormType)
            {
                result = arFunctor(item);
                if (result != BSContainer::Continue)
                    break;
            }
        }
    }
    return result;
}
}   // namespace ns_AIProcess_ForEachEquippedItem_lambda_88b1d2a3
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")

// @f4 0x140e8a790  game/ai/AIProcess.h:1438
namespace ns_AIProcess_ForEachEquippedItem_lambda_8f8fe562 {
// src: PC_PDB_2019 0x140e8a790


namespace DeferredDeleter
{
    void Add(const MuzzleFlash* apMuzzleFlash);
}

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}


// The per-item equip data; only the muzzle flash is touched here.
struct EquippedItemData
{
    uint8_t pad00[0x28];
    MuzzleFlash* pMuzzleFlash;      // 28
};

// One entry of the equipped item list (40 bytes).
struct EquippedItem
{
    TESForm* pObject;        // 00
    uint8_t pad08[0x18];
    EquippedItemData* pData;        // 20
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        const_iterator(const T* apEntry) : pEntry(apEntry) {}
        const T& operator*() const { return *pEntry; }
        const_iterator& operator++() { ++pEntry; return *this; }
        bool operator!=(const const_iterator& arOther) const { return pEntry != arOther.pEntry; }

    private:
        const T* pEntry;
    };

    const_iterator begin() const { return size == 0 ? 0 : static_cast<const T*>(data); }
    const_iterator end() const { return size == 0 ? 0 : static_cast<const T*>(data) + size; }

    template <class F>
    BSContainer::ForEachResult ForEach(const F& arFunctor) const
    {
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (const T& item : *this)
        {
            eResult = arFunctor(item);
            if (eResult != BSContainer::kContinue)
                break;
        }
        return eResult;
    }
};

struct MiddleHighProcessData
{
    uint8_t pad000[0x280];
    BSSpinLock EquippedItemsLock;                                   // 280
    BSTArray<EquippedItem, BSTArrayHeapAllocator> EquippedItems;    // 288
};

// Releases the muzzle flash of every equipped weapon.
struct ReleaseMuzzleFlashFunctor
{
    BSContainer::ForEachResult operator()(const EquippedItem& arItem) const
    {
        EquippedItemData* pData = arItem.pData;
        DeferredDeleter::Add(pData->pMuzzleFlash);
        pData->pMuzzleFlash = 0;
        return BSContainer::kContinue;
    }
};

class AIProcess
{
public:
    template <class F>
    BSContainer::ForEachResult ForEachEquippedItem(unsigned char aeFormType, const F& arFunctor) const;

    MiddleLowProcessData* pMiddleLow;                       // 00
    MiddleHighProcessData* pMiddleHigh;     // 08
};

template <>
BSContainer::ForEachResult AIProcess::ForEachEquippedItem<ReleaseMuzzleFlashFunctor>(unsigned char aeFormType, const ReleaseMuzzleFlashFunctor& arFunctor) const
{
    BSAutoLock<BSSpinLock> kLock(pMiddleHigh ? &pMiddleHigh->EquippedItemsLock : 0);
    const BSTArray<EquippedItem, BSTArrayHeapAllocator>* pItems = pMiddleHigh ? &pMiddleHigh->EquippedItems : 0;
    if (!pItems)
        return BSContainer::kContinue;

    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    for (BSTArray<EquippedItem, BSTArrayHeapAllocator>::const_iterator it = pItems->begin(), end = pItems->end(); it != end; ++it)
    {
        if ((*it).pObject->cFormType == aeFormType)
        {
            eResult = arFunctor(*it);
            if (eResult != BSContainer::kContinue)
                break;
        }
    }
    return eResult;
}
}   // namespace ns_AIProcess_ForEachEquippedItem_lambda_8f8fe562

// @f4 0x140e8a880  game/ai/AIProcess.h:1438
struct LocalS {
    uint64_t m_o0;
    void* m_o8;
};

struct Pair16 {
    bool* m_o0;
    void* m_o8;
};

struct BSSpinLockGuard {
    BSSpinLock* m_target;
    BSSpinLockGuard(BSSpinLock* target) : m_target(target) {
        if (m_target) {
            m_target->Lock(0);
        }
    }
    ~BSSpinLockGuard() {
        if (m_target) {
            m_target->Unlock();
        }
    }
};

extern uint32_t BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_e3b6c30c(void* a1, Pair16* a2);

uint32_t AIProcess_ForEachEquippedItem_lambda_92ca0823(LocalS* self, bool aeFormType, void* arFunctor) {
    BSSpinLock* lock = self->m_o8 ? reinterpret_cast<BSSpinLock*>(reinterpret_cast<uint8_t*>(self->m_o8) + 0x280) : NULL;
    BSSpinLockGuard guard(lock);
    void* inner = self->m_o8 ? (reinterpret_cast<uint8_t*>(self->m_o8) + 0x288) : NULL;
    uint32_t res;
    if (inner) {
        Pair16 pair;
        pair.m_o0 = &aeFormType;
        pair.m_o8 = arFunctor;
        res = BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_e3b6c30c(inner, &pair);
    } else {
        res = 1;
    }
    return res;
}

// @f4 0x140e8a9d0  game/ai/AIProcess.h:1438
namespace ns_AIProcess_ForEachEquippedItem_lambda_39f31f38 {
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* apCurrent) : pCurrent(apCurrent) {}

    bool operator!=(const BSTArrayIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    T& operator*() const { return *pCurrent; }
    BSTArrayIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }

private:
    T* pCurrent;
};

namespace BSContainer {
    enum ForEachResult { Stop, Continue };
}

// src: PC_PDB_2019 (class and member names)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin() const { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data)); }
    BSTArrayIterator<T> end() const { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data) + size); }
};


// An equipped item: the object, its instance data, the slot and the equip index.  src: PC_PDB_2019 (struct name).
// Reasoned layout.
struct EquippedItem {
    TESForm* pObject;
    TBO_InstanceData* pInstanceData;
    const BGSEquipSlot* pEquipSlot;
    unsigned int uiEquipIndex;   // +0x18
    EquippedItemData* pData;
};


struct MiddleHighProcessData {
    unsigned char pad00[0x280];
    BSSpinLock equippedItemsLock;
    BSTArray<EquippedItem, BSTArrayHeapAllocator> equippedItems;
};

struct lambda_98c64b435ef062dc6877ba5f1b28b06c;
BSContainer::ForEachResult AIProcess_MiddleHigh_lambda_98c64b43_operator_call(const lambda_98c64b435ef062dc6877ba5f1b28b06c*, const EquippedItem&);

// The closure that filters by form type (its compiler name is not in the symbols; reasoned stand-in).
struct EquippedItemFormTypeFilter {
    const lambda_98c64b435ef062dc6877ba5f1b28b06c& visitor;
    BSContainer::ForEachResult operator()(const EquippedItem& item) const
    {
        return AIProcess_MiddleHigh_lambda_98c64b43_operator_call(&visitor, item);
    }
};

class AIProcess {
public:
    template<class F>
    BSContainer::ForEachResult ForEachEquippedItem(unsigned char aeFormType, const F& arFunctor) const;
    MiddleLowProcessData* pMiddleLow;
    MiddleHighProcessData* pMiddleHigh;
};

// src: PC_PDB_2019 0x140e8a9d0
template<>
BSContainer::ForEachResult AIProcess::ForEachEquippedItem<EquippedItemFormTypeFilter>(unsigned char aeFormType, const EquippedItemFormTypeFilter& arFunctor) const
{
    BSAutoLock<BSSpinLock> locker(pMiddleHigh ? &pMiddleHigh->equippedItemsLock : 0);
    const BSTArray<EquippedItem, BSTArrayHeapAllocator>* items = pMiddleHigh ? &pMiddleHigh->equippedItems : 0;
    if (items) {
        BSContainer::ForEachResult result = BSContainer::Continue;
        for (auto iter = items->begin(), last = items->end(); iter != last; ++iter) {
            const EquippedItem& item = *iter;
            result = item.pObject->cFormType == aeFormType ? arFunctor(item) : BSContainer::Continue;
            if (result != BSContainer::Continue)
                break;
        }
        return result;
    }
    return BSContainer::Continue;
}
}   // namespace ns_AIProcess_ForEachEquippedItem_lambda_39f31f38

// @f4 0x140e8ac30  shared/tesforms/world/TESObjectREFR.h:1004
namespace ns_TESObjectREFR_ForEachInventoryItem_BGSInventoryList {
struct Manager;
struct Inner {
    char pad_00[0x20];
};
struct BGSInventoryList {
    char pad_00[0x58];
    Inner DataA;
    BSReadWriteLock RWLock;
};
struct Pair {
    void* first;
    void* second;
};
struct TESObjectREFR {
    char pad_00[0xf8];
    BGSInventoryList* pInventoryList;
    void ForEachInventoryItem(void* value, bool skip);
};

void BSReadWriteLock_LockForRead(BSReadWriteLock* lock);
void BSReadWriteLock_UnlockRead(BSReadWriteLock* lock);
void BSTArray_ForEach_CanUnequipObjectFunctor(Inner* target, void* value);
Manager* TESObjectREFR_HasContainer();
void* BGSInventoryItem_GetScratchItem();
void TESContainer_ForEachContainerObject_lambda_07aa5aec(Manager* manager, Pair* pair);

// Scoped hold of a lock for the duration of a block.
struct LockHold {
    BSReadWriteLock* lock;
    LockHold(BSReadWriteLock* target) {
        lock = target;
        BSReadWriteLock_LockForRead(lock);
    }
    ~LockHold() {
        if (lock) BSReadWriteLock_UnlockRead(lock);
    }
};

// Applies a value to the owner's sub-object under its lock, or forwards it to a manager.
void TESObjectREFR::ForEachInventoryItem(void* arFunctor, bool abSkipIfOriginalContainer) {
    BGSInventoryList* owner = pInventoryList;
    if (owner) {
        LockHold hold(&owner->RWLock);
        BSTArray_ForEach_CanUnequipObjectFunctor(&owner->DataA, arFunctor);
    } else if (!abSkipIfOriginalContainer) {
        Manager* manager = TESObjectREFR_HasContainer();
        if (manager) {
            Pair pair;
            pair.first = BGSInventoryItem_GetScratchItem();
            pair.second = arFunctor;
            TESContainer_ForEachContainerObject_lambda_07aa5aec(manager, &pair);
        }
    }
}
}   // namespace ns_TESObjectREFR_ForEachInventoryItem_BGSInventoryList

// @f4 0x140e8acc0  shared/tesforms/world/TESObjectREFR.h:1004
namespace ns_TESObjectREFR_ForEachInventoryItem_SetAmmoItemInfoFunctor {
struct Manager;
struct Inner {
    char pad_00[0x20];
};
struct BGSInventoryList {
    char pad_00[0x58];
    Inner DataA;
    BSReadWriteLock RWLock;
};
struct Pair {
    void* first;
    void* second;
};
struct TESObjectREFR {
    char pad_00[0xf8];
    BGSInventoryList* pInventoryList;
    void ForEachInventoryItem(void* value, bool skip);
};

void BSReadWriteLock_LockForRead(BSReadWriteLock* lock);
void BSReadWriteLock_UnlockRead(BSReadWriteLock* lock);
void BSTArray_ForEach_SetAmmoItemInfoFunctor(Inner* target, void* value);
Manager* TESObjectREFR_HasContainer();
void* BGSInventoryItem_GetScratchItem();
void TESContainer_ForEachContainerObject_lambda_b0ccfa3f(Manager* manager, Pair* pair);

// Scoped hold of a lock for the duration of a block.
struct LockHold {
    BSReadWriteLock* lock;
    LockHold(BSReadWriteLock* target) {
        lock = target;
        BSReadWriteLock_LockForRead(lock);
    }
    ~LockHold() {
        if (lock) BSReadWriteLock_UnlockRead(lock);
    }
};

// Applies a value to the owner's sub-object under its lock, or forwards it to a manager.
void TESObjectREFR::ForEachInventoryItem(void* arFunctor, bool abSkipIfOriginalContainer) {
    BGSInventoryList* owner = pInventoryList;
    if (owner) {
        LockHold hold(&owner->RWLock);
        BSTArray_ForEach_SetAmmoItemInfoFunctor(&owner->DataA, arFunctor);
    } else if (!abSkipIfOriginalContainer) {
        Manager* manager = TESObjectREFR_HasContainer();
        if (manager) {
            Pair pair;
            pair.first = BGSInventoryItem_GetScratchItem();
            pair.second = arFunctor;
            TESContainer_ForEachContainerObject_lambda_b0ccfa3f(manager, &pair);
        }
    }
}
}   // namespace ns_TESObjectREFR_ForEachInventoryItem_SetAmmoItemInfoFunctor

// @f4 0x140e8d8b0  game/ai/AIProcess.h:1409
namespace ns_AIProcess_GetEquippedWeaponData {
namespace BSCRC32
{
enum ForceCaseMode
{
    FORCE_NONE = 0
};
unsigned int GenerateCRC(unsigned int& auiCRC, const char* __restrict apData, ForceCaseMode aeMode, unsigned int auiLength);   // the map spells the pointer __restrict
}


// src: PC_PDB_2019 (TBO_InstanceData: intrusively counted, count at +8, virtual destructor in slot 0)
class TBO_InstanceData
{
public:
    virtual ~TBO_InstanceData();

    long uiRefCount;   // 0x08
};

// src: PC_PDB_2019 (BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>)
template <class T>
class BSTSmartPointer
{
public:
    ~BSTSmartPointer()
    {
        T* pObject = pPtr;
        if (pObject && _InterlockedDecrement(&pObject->uiRefCount) == 0)
            delete pObject;
    }

    T* pPtr;
};

// src: PC_PDB_2019 (BGSObjectInstance: the object and its instance data; the constructor is bound in the map)
class BGSObjectInstance
{
public:
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData);

    TESForm* pObject;                                // 0x00
    BSTSmartPointer<TBO_InstanceData> spInstanceData;   // 0x08
};

// src: PC_PDB_2019 (BGSEquipIndex: one index, -1 when unset)
class BGSEquipIndex
{
public:
    BGSEquipIndex() : uiIndex(0xFFFFFFFF) {}

    unsigned int uiIndex;
};



// src: PC_PDB_2019 (EquippedItemData: NiRefObject-counted, its type CRC in slot 4 (+0x20); slots 2-3 not used here)
class EquippedItemData : public NiRefObject
{
public:
    virtual void SaveGame();
    virtual void LoadGame();
    virtual unsigned int GetTypeCRC() const;
};

extern unsigned int EquippedWeaponData_GetClassType_uitype;   // the EquippedWeaponData type CRC (function-local static, no map name)
extern unsigned int EquippedWeaponData_GetClassType_local_static_guard;   // its guard

// src: PC_PDB_2019 (EquippedWeaponData)
class EquippedWeaponData : public EquippedItemData
{
public:
    // src: the body of the kept copy 0x140e6f8b0 (?GetTypeCRC@LocalEquippedWeaponData@@QEBAIXZ: the class's type
    // CRC of "EquippedWeaponData", computed once); reasoned name for the static form; its function-local static and guard
    // are written with the game's addresses
    static unsigned int GetStaticTypeCRC()
    {
        if (!(EquippedWeaponData_GetClassType_local_static_guard & 1)) {
            EquippedWeaponData_GetClassType_local_static_guard |= 1;
            unsigned int uiCRC;
            BSCRC32::GenerateCRC(uiCRC, "EquippedWeaponData", BSCRC32::FORCE_NONE, 0);
            EquippedWeaponData_GetClassType_uitype = uiCRC;
        }
        return EquippedWeaponData_GetClassType_uitype;
    }
};

// src: PC_PDB_2019 (EquippedItem: the instance, its slot, the equip index, the item data)
class EquippedItem
{
public:
    EquippedItem() : kItem(0, 0), pEquipSlot(0) {}

    BGSObjectInstance kItem;            // 0x00
    const BGSEquipSlot* pEquipSlot;     // 0x10
    BGSEquipIndex kEquipIndex;          // 0x18
    NiPointer<EquippedItemData> spData; // 0x20
};

// src: PC_PDB_2019 (AIProcess; only the equipped-item query is used here)
class AIProcess
{
public:
    bool GetEquippedItem(BGSEquipIndex aEquipIndex, EquippedItem& arItem) const;
    bool GetEquippedWeaponData(BGSEquipIndex aEquipIndex, NiPointer<EquippedWeaponData>& aspData) const;
};

// src: PC_PDB_2019 0x140e8d8b0
bool AIProcess::GetEquippedWeaponData(BGSEquipIndex aEquipIndex, NiPointer<EquippedWeaponData>& aspData) const
{
    EquippedItem item;
    // Q14: the result written as one conditional assignment (an if/else pair is 58 rows, a pData local 43)
    aspData = (GetEquippedItem(aEquipIndex, item) && item.spData && item.spData->GetTypeCRC() == EquippedWeaponData::GetStaticTypeCRC())
        ? static_cast<EquippedWeaponData*>(static_cast<EquippedItemData*>(item.spData)) : 0;
    return aspData != 0;
}
}   // namespace ns_AIProcess_GetEquippedWeaponData

// @f4 0x142aa8c90  game/ai/AIProcess_MiddleHigh.cpp:191
namespace ns_init_fAimChaseLookingMult {
// src: PC_PDB_2019 0x142aa8c90: fAimChaseLookingMult. One definition, two functions: its dynamic initializer 0x142aa8c90 and its atexit
// destructor 0x142bdfbd0.
SettingT<INISettingCollection> fAimChaseLookingMult("fAimChaseLookingMult:Combat", 3.0f);
}   // namespace ns_init_fAimChaseLookingMult

// @f4 0x142aa8d70  game/ai/AIProcess_MiddleHigh.cpp:189
namespace ns_init_fAimUpDegrees {
// src: PC_PDB_2019 0x142aa8d70: fAimUpDegrees. One definition, two functions: its dynamic initializer 0x142aa8d70 and its atexit
// destructor 0x142bdfc50.
SettingT<INISettingCollection> fAimUpDegrees("fAimUpDegrees:Combat", 90.0f);
}   // namespace ns_init_fAimUpDegrees

// @f4 0x142aa8de0  game/ai/AIProcess_MiddleHigh.cpp:195
namespace ns_init_fApproximateDistanceToWalkSpeedFromStanding {
// src: PC_PDB_2019 0x142aa8de0: fApproximateDistanceToWalkSpeedFromStanding. One definition, two functions: its dynamic initializer 0x142aa8de0 and its atexit
// destructor 0x142bdfc90.
SettingT<INISettingCollection> fApproximateDistanceToWalkSpeedFromStanding("fApproximateDistanceToWalkSpeedFromStanding:Animation", 25.0f);
}   // namespace ns_init_fApproximateDistanceToWalkSpeedFromStanding

// @f4 0x142aa8e70  game/ai/AIProcess_MiddleHigh.cpp:6509
// src: PC_PDB_2019 0x142aa8e70: fBetaDeferredKillTimer. One definition, two functions: its dynamic initializer 0x142aa8e70 and its atexit
// destructor 0x142bdfcd0.
SettingT<INISettingCollection> fBetaDeferredKillTimer("fBetaDeferredKillTimer:General", 15.0f);

// @f4 0x142aa8ee0  game/ai/AIProcess_MiddleHigh.cpp:196
namespace ns_init_fFurnitureAnimationStartTimeout {
// src: PC_PDB_2019 0x142aa8ee0: fFurnitureAnimationStartTimeout. One definition, two functions: its dynamic initializer 0x142aa8ee0 and its atexit
// destructor 0x142bdfd10.
SettingT<INISettingCollection> fFurnitureAnimationStartTimeout("fFurnitureAnimationStartTimeout:Animation", 10.0f);
}   // namespace ns_init_fFurnitureAnimationStartTimeout

// @f4 0x142bdfbd0
namespace ns_atexit_fAimChaseLookingMult {
// src: PC_PDB_2019 0x142aa8c90: fAimChaseLookingMult. One definition, two functions: its dynamic initializer 0x142aa8c90 and its atexit
// destructor 0x142bdfbd0.
SettingT<INISettingCollection> fAimChaseLookingMult("fAimChaseLookingMult:Combat", 3.0f);
}   // namespace ns_atexit_fAimChaseLookingMult

// @f4 0x142bdfc10
// src: PC_PDB_2019 0x142aa8d00: fAimDownDegrees. One definition, two functions: its dynamic initializer 0x142aa8d00 and its atexit
// destructor 0x142bdfc10.
SettingT<INISettingCollection> fAimDownDegrees("fAimDownDegrees:Combat", 90.0f);

// @f4 0x142bdfc50
// src: PC_PDB_2019 0x142aa8d70: fAimUpDegrees. One definition, two functions: its dynamic initializer 0x142aa8d70 and its atexit
// destructor 0x142bdfc50.
SettingT<INISettingCollection> fAimUpDegrees("fAimUpDegrees:Combat", 90.0f);

// @f4 0x142bdfc90
namespace ns_atexit_fApproximateDistanceToWalkSpeedFromStanding {
// src: PC_PDB_2019 0x142aa8de0: fApproximateDistanceToWalkSpeedFromStanding. One definition, two functions: its dynamic initializer 0x142aa8de0 and its atexit
// destructor 0x142bdfc90.
SettingT<INISettingCollection> fApproximateDistanceToWalkSpeedFromStanding("fApproximateDistanceToWalkSpeedFromStanding:Animation", 25.0f);
}   // namespace ns_atexit_fApproximateDistanceToWalkSpeedFromStanding

// @f4 0x142bdfcd0
namespace ns_atexit_fBetaDeferredKillTimer {
// src: PC_PDB_2019 0x142aa8e70: fBetaDeferredKillTimer. One definition, two functions: its dynamic initializer 0x142aa8e70 and its atexit
// destructor 0x142bdfcd0.
SettingT<INISettingCollection> fBetaDeferredKillTimer("fBetaDeferredKillTimer:General", 15.0f);
}   // namespace ns_atexit_fBetaDeferredKillTimer

// @f4 0x142bdfd10
namespace ns_atexit_fFurnitureAnimationStartTimeout {
// src: PC_PDB_2019 0x142aa8ee0: fFurnitureAnimationStartTimeout. One definition, two functions: its dynamic initializer 0x142aa8ee0 and its atexit
// destructor 0x142bdfd10.
SettingT<INISettingCollection> fFurnitureAnimationStartTimeout("fFurnitureAnimationStartTimeout:Animation", 10.0f);
}   // namespace ns_atexit_fFurnitureAnimationStartTimeout

// @f4 0x142bdfd50
// src: PC_PDB_2019 0x142aa8f50: fFurnitureAnimationTimeout. One definition, two functions: its dynamic initializer 0x142aa8f50 and its atexit
// destructor 0x142bdfd50.
SettingT<INISettingCollection> fFurnitureAnimationTimeout("fFurnitureAnimationTimeout:Animation", 24.0f);

// @f4 0x142bdfd90
// src: PC_PDB_2019 0x142aa8fc0: fFurnitureWalkingEntryMinAcceptableDistance. One definition, two functions: its dynamic initializer 0x142aa8fc0 and its atexit
// destructor 0x142bdfd90.
SettingT<INISettingCollection> fFurnitureWalkingEntryMinAcceptableDistance("fFurnitureWalkingEntryMinAcceptableDistanceSq:Animation", 60.0f);

// @f4 0x142bdfdd0
// src: PC_PDB_2019 0x142aa9070: fMountDismountTimeoutG. One definition, two functions: its dynamic initializer 0x142aa9070 and its atexit
// destructor 0x142bdfdd0.
SettingT<INISettingCollection> fMountDismountTimeoutG("fMountDismountTimeout:Animation", 8.0f);

// @f4 0x142bdfe10
// src: PC_PDB_2019 0x142aa90e0: fMovementBlockedTimer. One definition, two functions: its dynamic initializer 0x142aa90e0 and its atexit
// destructor 0x142bdfe10.
SettingT<INISettingCollection> fMovementBlockedTimer("fMovementBlockedTimer:Pathfinding", 0.02f);
