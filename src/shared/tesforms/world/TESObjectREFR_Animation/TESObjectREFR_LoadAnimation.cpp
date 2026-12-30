#include "f4_common.h"
#include "IKeywordFormBase.h"
#include "ActorValueOwner.h"
#include "BSReadWriteLock.h"
#include "BSFixedString.h"
#include <intrin.h>
#include <string.h>
#include <float.h>
#include "shared/FixedLengthMemoryManagementPol.h"
#include "NiObjectNET.h"
#include "BSHandleRefObject.h"
#include "types/BGSLoadGameBuffer.h"
#include "types/BGSLoadFormBuffer.h"
#include "types/NiCamera.h"
#include "NiAVObject.h"
#include "types/BaseExtraList.h"

// src: PC_PDB_2019 0x140430040

extern unsigned int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
extern const char str_empty[];
extern float real_ff7fffff;
extern float real_7f7fffff;
extern float real_bf800000;

class MemoryManager {
public:
    void Deallocate(void* apMemory, bool abAligned);

    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *(MemoryManager*)MemoryManager_Instance_cbuffer;
    }

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apFence);
};


template <class T, int N, class Policy>
class BSStringT {
public:
    __forceinline BSStringT(const T* apString) : pString(0), sLen(0), sMaxLen(0)
    {
        size_t uiLength = strlen(apString);
        size_t uiSize = uiLength + 1;
        if (uiSize) {
            pString = aBuffer;
            sMaxLen = N;
            if (uiSize > N)
                uiSize = N;
        }
        if (uiSize <= uiLength)
            uiLength = uiSize - 1;
        if (pString) {
            if (sMaxLen >= 1) {
                size_t uiDestSize = sMaxLen < uiLength ? sMaxLen : uiLength;
                if (apString + uiLength > pString && pString + uiDestSize > apString)
                    memmove_s(pString, uiDestSize, apString, uiLength);
                else
                    memcpy_s(pString, uiDestSize, apString, uiLength);
                pString[uiLength] = 0;
                sLen = (uint16_t)(uiLength <= 0xFFFF ? uiLength : 0xFFFF);

            } else {
                sLen = 0;
            }
        }
    }

    bool Set(const T* apString, size_t auiMaxLength);

    uint32_t GetLength() const { return sLen == 0xFFFF ? (uint32_t)strlen(pString) : sLen; }
    const T* c_str() const { return pString ? pString : str_empty; }

    T aBuffer[N];
    T* pString;
    uint16_t sLen;
    uint16_t sMaxLen;
};

bool operator==(const BSFixedString& arLeft, const char* apRight);

extern BSFixedString BGSOpenCloseForm_OpenStringSC;
extern BSFixedString BGSOpenCloseForm_CloseStringSC;



class IAnimationStreamReadBase_AnimationStreamLoadGame_dtor {
public:
    ~IAnimationStreamReadBase_AnimationStreamLoadGame_dtor();

    virtual void Unk00();
    virtual void DoGetVersion();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual bool ReadBool(bool& abValue);
};

class IAnimationStreamRead : public IAnimationStreamReadBase_AnimationStreamLoadGame_dtor {
};

class AnimationStreamLoadGame : public IAnimationStreamRead {
public:
    AnimationStreamLoadGame(BGSLoadFormBuffer* apBuffer) : pBuffer(apBuffer) {}

    virtual void Unk00();
    virtual void DoGetVersion();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual bool ReadBool(bool& abValue);

    BGSLoadFormBuffer* pBuffer;
};


struct NiUpdateData {
    NiUpdateData(float afTime, uint32_t auiFlags) : fTime(afTime), pCamera(0), uiFlags(auiFlags), uiUpdateMask(0), uiRenderObjects(0) {}

    float fTime;
    NiCamera* pCamera;
    uint32_t uiFlags;
    uint32_t uiUpdateMask;
    uint32_t uiRenderObjects;
};


class NiControllerManager {
public:
    static NiControllerManager* GetNiControllerManager(const NiObjectNET* apObject);
};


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

class BSExtraData {
public:
    virtual ~BSExtraData();

    char pad08[0x20 - 0x08];
    float fValue;
    bool bFlag;
};


class ExtraDataList {
public:
    void SetLastFinishedSequence(const char* apSequence);

    long iRefCount;
    uint32_t uiPad04;
    BaseExtraList kExtraData;
    BSReadWriteLock kLock;
};

class TESFileArray;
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
    virtual void Unk050();
    virtual void Unk051();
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
    virtual void Unk076();
    virtual void Unk077();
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
    virtual void Unk112();
    virtual void Unk113();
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
    virtual void Unk139();
    virtual NiAVObject* GetCurrent3D() const;

    TESFileArray* pSourceFiles;
    uint32_t uiFormFlags;
    uint32_t uiFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
    uint8_t cPad1B;
    uint32_t uiPad1C;
};

class TESBoundObject : public TESForm {
};

class BGSOpenCloseForm {
public:
    static bool IsOpenCloseForm(TESForm* apForm);
};

namespace BSPrecomputedVisibility {
namespace DoorStateData {
void SetDoorIDOpen(uint32_t auiDoorID, bool abOpen);
}
}

class BipedAnim;
struct LoadBipedObjectsFunctor {
    LoadBipedObjectsFunctor(IAnimationStreamRead& arStream) : pStream(&arStream) {}

    IAnimationStreamRead* pStream;
};

class BipedAnim {
public:
    ~BipedAnim();

    void ForEachBipedObject(LoadBipedObjectsFunctor& arFunctor);

    __forceinline void operator delete(void* apMemory) { MemoryManager::GetSingleton().Deallocate(apMemory, false); }

    long iRefCount;
};

class BipedPointer {
public:
    BipedPointer(const BipedPointer& arPointer) : pBiped(arPointer.pBiped)
    {
        if (pBiped)
            _InterlockedIncrement(&pBiped->iRefCount);
    }
    ~BipedPointer()
    {
        BipedAnim* pOld = pBiped;
        if (pOld && _InterlockedDecrement(&pOld->iRefCount) == 0)
            delete pOld;
    }

    BipedAnim* operator->() const { return pBiped; }
    operator BipedAnim*() const { return pBiped; }

    BipedAnim* pBiped;
};


class BSTEventSink_FUN_A {
public:
    virtual ~BSTEventSink_FUN_A();
};
class BSTEventSink_FUN_B {
public:
    virtual ~BSTEventSink_FUN_B();
};
class BSTEventSink_FUN_C {
public:
    virtual ~BSTEventSink_FUN_C();
};

class IAnimationGraphManagerHolder {
public:
    virtual ~IAnimationGraphManagerHolder();

    bool LoadAnimationGraphManager(IAnimationStreamRead& arStream);
};



struct ActorValueEventSource {
    char pad00[0x58];
};

class TESObjectCELL;
class TESObjectREFR;

class TESObjectCELL {
public:
    static void QueueAnimatedRefOperation(TESObjectREFR* apRef, bool abAdd);
};

struct OBJ_REFR {
    float afAngle[4];
    float afLocation[4];
    TESBoundObject* pObjectReference;
    uint64_t uiPad28;
};

struct LOADED_REF_DATA {
    char pad00[0x20];
    uint16_t usFlags;
    bool GetQueued() const { return (usFlags >> 10) & 1; }
    bool GetAdded() const { return (usFlags >> 9) & 1; }
};

class BGSInventoryList;
class TESObjectREFR : public TESForm, public BSHandleRefObject, public BSTEventSink_FUN_A, public BSTEventSink_FUN_B, public BSTEventSink_FUN_C, public IAnimationGraphManagerHolder, public IKeywordFormBase, public ActorValueOwner, public ActorValueEventSource {
public:
    virtual void Unk141();
    virtual void Unk142();
    virtual void Unk143();
    virtual void Unk144();
    virtual void Unk145();
    virtual void Unk146();
    virtual void Unk147();
    virtual void Unk148();
    virtual void Unk149();
    virtual void Unk150();
    virtual void Unk151();
    virtual void Unk152();
    virtual void Unk153();
    virtual void Unk154();
    virtual void Unk155();
    virtual void Unk156();
    virtual void Unk157();
    virtual void Unk158();
    virtual void Unk159();
    virtual void Unk160();
    virtual const BipedPointer& GetBiped(bool abFirstPerson) const;

    virtual NiAVObject* Get3D() const;

    static bool LoadControllerManager(NiControllerManager* apManager, BGSLoadFormBuffer* apBuffer, float afTime);
    bool SetSequencePosition(NiControllerManager* apManager, const char* apSequence, float afPosition);
    bool LoadAnimation(BGSLoadFormBuffer* apLoadGameBuffer);

    bool IsAnimationQueued() const { return pLoadedData ? pLoadedData->GetQueued() : false; }
    bool IsAnimationAdded() const { return pLoadedData ? pLoadedData->GetAdded() : false; }
    void ClearAnimationAdded()
    {
        if (pLoadedData)
            pLoadedData->usFlags &= ~0x200;
    }

    TESObjectCELL* pParentCell;
    OBJ_REFR data;
    LOADED_REF_DATA* pLoadedData;
    BGSInventoryList* pInventoryList;
    ExtraDataList* spExtraList;
    uint16_t usRefScale;
    uint8_t eModelState;
    bool bPredestroyed;
};

bool TESObjectREFR::LoadAnimation(BGSLoadFormBuffer* apLoadGameBuffer)
{
    if (apLoadGameBuffer) {
        AnimationStreamLoadGame loadStream(apLoadGameBuffer);
        if (!LoadAnimationGraphManager(loadStream)) {
            NiControllerManager* pmanager = NiControllerManager::GetNiControllerManager(TESObjectREFR::Get3D());
            char acBuffer[260];
            apLoadGameBuffer->LoadStringA(acBuffer);
            BSStringT<char, 260, FixedLengthMemoryManagementPol> strlastFinishedSequence(acBuffer);
            if (strlastFinishedSequence.GetLength()) {
                spExtraList->SetLastFinishedSequence(strlastFinishedSequence.c_str());
                float fposition;
                if (BGSOpenCloseForm::IsOpenCloseForm(data.pObjectReference)) {
                    if (BGSOpenCloseForm_OpenStringSC == strlastFinishedSequence.c_str()) {
                        strlastFinishedSequence.Set(BGSOpenCloseForm_CloseStringSC.QString(), 0);
                        if (data.pObjectReference->cFormType == 0x20)
                            BSPrecomputedVisibility::DoorStateData::SetDoorIDOpen(uiFormID, true);
                        fposition = real_ff7fffff;
                    } else if (BGSOpenCloseForm_CloseStringSC == strlastFinishedSequence.c_str()) {
                        strlastFinishedSequence.Set(BGSOpenCloseForm_OpenStringSC.QString(), 0);
                        if (data.pObjectReference->cFormType == 0x20)
                            BSPrecomputedVisibility::DoorStateData::SetDoorIDOpen(uiFormID, false);
                        fposition = real_ff7fffff;
                    } else {
                        fposition = real_7f7fffff;
                    }
                } else {
                    fposition = real_7f7fffff;
                }
                SetSequencePosition(pmanager, strlastFinishedSequence.c_str(), fposition);
            }
            if (LoadControllerManager(pmanager, apLoadGameBuffer, real_bf800000))
                TESObjectCELL::QueueAnimatedRefOperation(this, true);
        }
        if (IsAnimationQueued()) {
            ExtraDataList* pList = spExtraList;
            BSExtraData* pdataA;
            {
                BSAutoReadLock lock(&pList->kLock);
                pdataA = pList->kExtraData.GetExtraData(0x10);
            }
            if (pdataA) {
                pdataA->fValue = 1.0f;
                pdataA->bFlag = false;
                if (IsAnimationAdded()) {
                    TESObjectCELL::QueueAnimatedRefOperation(this, true);
                    ClearAnimationAdded();
                }
            }
        }
        LoadBipedObjectsFunctor loadObjectsFunctor(loadStream);
        BipedPointer spbiped3rd(GetBiped(false));
        bool bshouldload3rd = true;
        static_cast<IAnimationStreamRead&>(loadStream).ReadBool(bshouldload3rd);
        if (bshouldload3rd && spbiped3rd)
            spbiped3rd->ForEachBipedObject(loadObjectsFunctor);
        bool bshouldLoad1st = false;
        static_cast<IAnimationStreamRead&>(loadStream).ReadBool(bshouldLoad1st);
        BipedPointer spbiped1st(GetBiped(true));
        if (bshouldLoad1st && spbiped1st && spbiped1st != spbiped3rd)
            spbiped1st->ForEachBipedObject(loadObjectsFunctor);
        NiAVObject* p3D = GetCurrent3D();
        if (p3D) {
            NiUpdateData updateData(0.0f, 3);
            p3D->UpdateSelected(updateData);
        }
    }
    return true;
}
