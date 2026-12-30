// Functions of shared/misc/Workshop in the original source (src: PDB 1.10.155).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiExtraData.h"
#include "NiTransform.h"
#include "BSFixedString.h"
#include <new>
#include "shared/BGSObjectInstance.h"
#include "MagicTarget.h"
#include "NiPoint3.h"
#include "TESForm.h"
#include "types/ActorCause.h"
#include "types/BGSEquipSlot.h"
#include "types/BGSLoadFormBuffer.h"
#include "types/BGSLocation.h"
#include "types/BGSSaveFormBuffer.h"
#include "types/DialogueResponse.h"
#include "types/MagicCaster.h"
#include "NiAVObject.h"
#include "types/FORM.h"
#include "NiObjectNET.h"

// @f4 0x1402003e0  shared/misc/Workshop.cpp:1566
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
// src: PC_PDB_2019 0x1402003e0
#define BSFIXEDSTRING_SPECIAL_MEMBERS

extern "C" int atexit(void (*)(void));
class TESFile;
struct TESBoundObject;

class TESObjectREFR
{
public:
    virtual void TESObjectREFR_scalar_deleting_dtor();
    virtual void BaseFormComponent_GetFormComponentType();
    virtual void TESForm_InitializeDataComponent();
    virtual void TESForm_ClearDataComponent();
    virtual void BaseFormComponent_InitComponent();
    virtual void BaseFormComponent_CopyComponent_TESForm();
    virtual void TESForm_CopyComponent();
    virtual void InitializeData(void);
    virtual void ClearData(void);
    virtual bool Load(TESFile*);
    virtual void TESForm_LoadPartial();
    virtual void TESForm_LoadEdit();
    virtual void TESObjectREFR_CreateDuplicateForm();
    virtual void TESForm_AddChange();
    virtual void TESForm_RemoveChange();
    virtual void TESForm_FindInFileFast();
    virtual bool CheckSaveGame(BGSSaveFormBuffer*) const;
    virtual void SaveGame(BGSSaveFormBuffer*);
    virtual void LoadGame(BGSLoadFormBuffer*);
    virtual void InitLoadGame(BGSLoadFormBuffer*);
    virtual void FinishLoadGame(BGSLoadFormBuffer*);
    virtual void Revert(BGSLoadFormBuffer*);
    virtual void InitItemImpl(void);
    virtual void TESForm_GetRevertFile();
    virtual void TESForm_GetDescriptionOwnerFile();
    virtual void TESObjectREFR_GetSavedFormType();
    virtual void GetFormDetailedString(char*, unsigned int) const;
    virtual void TESForm_GetKnown();
    virtual void TESObjectREFR_GetRandomAnim();
    virtual void TESForm_GetPlayable();
    virtual void TESForm_IsHeadingMarker();
    virtual void TESForm_IsHeadtrackMarker();
    virtual void TESObjectREFR_GetDangerous();
    virtual void TESForm_QHasCurrents();
    virtual bool GetObstacle(void) const;
    virtual void TESForm_QIsLODLandObject();
    virtual void TESObjectREFR_GetOnLocalMap();
    virtual void TESObjectREFR_GetMustUpdate();
    virtual void SetOnLocalMap(bool);
    virtual void TESObjectREFR_GetIgnoredBySandbox();
    virtual void SetDelete(bool);
    virtual void SetAltered(bool);
    virtual void TESForm_SaveObjectBound();
    virtual void TESForm_LoadObjectBound();
    virtual void TESForm_SavePreviewTransform();
    virtual void TESForm_LoadPreviewTransform();
    virtual void TESForm_IsBoundObject();
    virtual void TESForm_IsObject();
    virtual void TESForm_IsMagicItem();
    virtual bool IsWater(void) const;
    virtual void TESObjectREFR_IsReference_2();
    virtual void TESObjectREFR_IsReference();
    virtual void TESForm_GetRefCount();
    virtual void TESForm_GetTextForParsedSubTag();
    virtual void TESForm_Copy();
    virtual bool BelongsInGroup(FORM*, bool, bool);
    virtual void TESObjectREFR_CreateGroupData();
    virtual void TESForm_GetFormEditorIDLength();
    virtual void TESObjectREFR_GetFormEditorID();
    virtual void TESForm_SetFormEditorID();
    virtual void TESForm_IsParentForm();
    virtual void TESForm_IsParentFormTree();
    virtual void TESForm_IsFormTypeChild();
    virtual void TESForm_LoopingActivate();
    virtual void TESForm_Activate();
    virtual void TESForm_SetFormID();
    virtual void TESForm_GetObjectTypeName();
    virtual void TESForm_QAvailableInGame();
    virtual void TESForm_GetObjectTemplate();
    virtual void TESForm_GetPreviewTransform();
    virtual void TESForm_GetSoundTagComponent();
    virtual void TESForm_GetFilledSlots();
    virtual void TESForm_GetFilledSlotsImpl();
    virtual void TESForm_GetDesirability();
    virtual void Predestroy(void);
    virtual void TESObjectREFR_PreModelLoaderQueueing();
    virtual BGSLocation* GetEditorLocation(void) const;
    virtual void TESObjectREFR_GetEditorLocation();
    virtual void TESObjectREFR_IsTalking();
    virtual void TESObjectREFR_ForceEditorLocation();
    virtual void Update3DPosition(bool);
    virtual void UpdateSoundCallBack(bool);
    virtual void TESObjectREFR_SetDialoguewithPlayer();
    virtual void TESObjectREFR_AddDynamicIdleCRC();
    virtual void TESObjectREFR_GetPreviousDynamicIdleCRCS();
    virtual void TESObjectREFR_GetFullLODRef();
    virtual void TESObjectREFR_SetFullLODRef();
    virtual void TESObjectREFR_GetSequencer();
    virtual void TESObjectREFR_QCanUpdateSync();
    virtual void TESObjectREFR_GetAllowPromoteToPersistent();
    virtual void TESObjectREFR_DoesFloat();
    virtual void TESObjectREFR_CheckForCurrentAliasPackage();
    virtual void TESObjectREFR_GetCurrentScene();
    virtual void TESObjectREFR_SetCurrentScene();
    virtual bool UpdateInDialogue(DialogueResponse*, bool);
    virtual void TESObjectREFR_GetExclusiveBranch();
    virtual void TESObjectREFR_SetExclusiveBranch();
    virtual void StopCurrentDialogue(bool);
    virtual void FadeCurrentDialogue(void);
    virtual void TESObjectREFR_PauseCurrentDialogue();
    virtual void TESObjectREFR_ResumeCurrentDialogue();
    virtual void SetActorCause(ActorCause*);
    virtual void TESObjectREFR_GetActorCause();
    virtual void TESObjectREFR_GetActorWidthOrRefDiameter();
    virtual float GetActorHeightOrRefBound(void) const;
    virtual void TESObjectREFR_GetStartingAngle();
    virtual void TESObjectREFR_GetStartingLocation();
    virtual void SetStartingPosition(NiPoint3 const&);
    virtual void UpdateRefLight(float);
    virtual void TESObjectREFR_RemoveItem();
    virtual void TESObjectREFR_AddWornOutfitImpl();
    virtual void TESObjectREFR_AddWornItem();
    virtual void TESObjectREFR_DoTrap_TrapData();
    virtual void TESObjectREFR_DoTrap_TrapEntry();
    virtual void TESObjectREFR_SetEquipStateLocked();
    virtual void SendContainerChangedEvent(TESObjectREFR const*, TESObjectREFR const*, TESBoundObject const*, int, unsigned int, unsigned short);
    virtual void TESObjectREFR_UnequipArmorFromSlot();
    virtual void RemoveAllObjectsWorn(void);
    virtual void PostRemoveWornObject(BGSObjectInstance const&, BGSEquipSlot const*);
    virtual void TESObjectREFR_Set3DUpdateFlag();
    virtual void TESObjectREFR_ClearAll3DUpdateFlags();
    virtual void TESObjectREFR_AdjustItemWeight();
    virtual void TESObjectREFR_AddObjecttoContainer();
    virtual NiPoint3 GetLookingAtLocation(void) const;
    virtual MagicCaster* GetMagicCaster(int);
    virtual MagicTarget* GetMagicTarget(void);
    virtual void TESObjectREFR_IsChild();
    virtual void TESObjectREFR_GetTemplateActorBase();
    virtual void TESObjectREFR_SetTemplateActorBase();
    virtual void TESObjectREFR_GetFaceNodeSkinned();
    virtual void TESObjectREFR_GetFaceNode();
    virtual void TESObjectREFR_ClampToGround();
    virtual bool DetachHavok(NiAVObject*);
    virtual void InitHavok(void);
    virtual NiAVObject* Load3D(bool);
    virtual void Release3DRelatedData(void);
    virtual void Set3D(NiAVObject*, bool);
    virtual bool ShouldBackgroundClone(void) const;
    virtual void TESObjectREFR_IsReadyForAttach();
    virtual NiAVObject* Get3D(void) const;
    virtual NiAVObject* Get3D(bool) const;
    void GetTransform(NiTransform& arTransform) const;
};



namespace BSConnectPoint
{
    class Parents
    {
    public:
        virtual ~Parents();
    };
}

class BSConnectPointExtraData : public NiExtraData
{
public:
    BSConnectPoint::Parents ConnectPoints;   // 0x18
};

void BSTArray_ForEach_lambda_09da1860(BSConnectPoint::Parents* apParents, void* apVisitor);

namespace SplineUtils
{
    bool GetClosestConnectionType(TESObjectREFR* apRef, const NiPoint3& arContactPoint, unsigned int aPreviousLinkType, unsigned int& arLinkType, bool& arHasLinks);
}

// Stand-in for the closure of the connection visitor lambda (nine captures by reference).
// Q14: the closure of the original lambda sits 8-byte aligned in the frame; the explicit alignment keeps it there.
struct __declspec(align(8)) VisitClosure
{
    bool* pHasLinks;
    NiAVObject** pp3d;
    TESObjectREFR** ppRef;
    NiTransform* pTransf;
    const NiPoint3* pContact;
    float* pClosestDist;
    unsigned int* pPrevious;
    bool* pFound;
    unsigned int* pLinkType;
    void operator()(void* apParent) const {}
};

extern BSFixedString BSConnectPoint_Parents_TagS;
extern unsigned int anonymous_namespace_ForEachConnectPoint_local_static_guard_lambda_7cb17451;      // guard of parentNameStr
extern BSFixedString anonymous_namespace_ForEachConnectPoint_lambda_7cb17451_parentNameStr;     // parentNameStr
extern void atexit_anonymous_namespace_ForEachConnectPoint_parentNameStr_lambda_7cb17451();            // destructor of parentNameStr

bool SplineUtils::GetClosestConnectionType(TESObjectREFR* apRef, const NiPoint3& arContactPoint, unsigned int aPreviousLinkType, unsigned int& arLinkType, bool& arHasLinks)
{
    bool found = false;
    if (apRef)
    {
        NiAVObject* p3d = apRef->Get3D();
        if (p3d)
        {
            NiTransform transf;
            // Q14: the kit's NiTransform has no default constructor yet; the game's inline one sets the scale to 1.0f.
            transf.m_fScale = 1.0f;
            apRef->GetTransform(transf);
            float closestDist = 3.402823466e+38f;
            VisitClosure visit = { &arHasLinks, &p3d, &apRef, &transf, &arContactPoint, &closestDist, &aPreviousLinkType, &found, &arLinkType };
            const void* closest = NULL;
            if (apRef)
            {
                NiAVObject* node = apRef->Get3D();
                if (node)
                {
                    NiExtraData* extra = node->GetExtraData(BSConnectPoint_Parents_TagS);
                    if (extra)
                    {
                        // Q14: the compiler's initialisation of the function-local static, written by hand.
                        unsigned int uiFlags = anonymous_namespace_ForEachConnectPoint_local_static_guard_lambda_7cb17451;
                        if ((uiFlags & 1) == 0)
                        {
                            uiFlags |= 1;
                            anonymous_namespace_ForEachConnectPoint_local_static_guard_lambda_7cb17451 = uiFlags;
                            new (&anonymous_namespace_ForEachConnectPoint_lambda_7cb17451_parentNameStr) BSFixedString("WorkshopConnectPoints");
                            atexit(atexit_anonymous_namespace_ForEachConnectPoint_parentNameStr_lambda_7cb17451);
                        }
                        auto visitAll = [&](void* apParent) { const void* pkClosest = closest; visit(apParent); (void)pkClosest; };
                        BSTArray_ForEach_lambda_09da1860(&static_cast<BSConnectPointExtraData*>(extra)->ConnectPoints, &visitAll);
                    }
                }
            }
        }
    }
    return found;
}
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
