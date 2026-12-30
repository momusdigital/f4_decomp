// Functions of shared/tesforms/world/TESObjectREFR_Animation in the original source (src: PDB 1.10.155).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSFixedString.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include <string.h>
#include "types/NiTextKey.h"
#include "types/NiControllerManager.h"

// @f4 0x140431d00  shared/tesforms/world/TESObjectREFR_Animation.cpp:302
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
namespace ns_PlaySequenceSounds {
#define BSFIXEDSTRING_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x140431d00 (TESObjectREFR_Animation.obj)
// Pooled sentinel and globals the retail listing reads.
extern float real_ff7fffff;
extern uint64_t PlaySoundNoteLen;
extern BSFixedString FixedStrings_strAttachSound;


// src: Gamebryo 2.6 NiTextKeyExtraData (FO4 PDB offsets: m_uiNumKeys 0x18, m_pKeys 0x20)
class NiTextKeyExtraData
{
public:
    unsigned char pad_0000[0x18];
    unsigned int m_uiNumKeys;
    unsigned char pad_001c[4];
    NiTextKey* m_pkKeys;
};

class NiTimeController
{
public:
    enum CycleType
    {
        CYCLE_NONE = 0,
        CYCLE_LOOP = 1,
        CYCLE_REVERSE = 2,
        CYCLE_CLAMP = 3
    };
};

// src: PC_PDB_2019 NiControllerSequence (fields at their PDB offsets)
class NiControllerSequence
{
public:
    enum AnimState
    {
        INACTIVE = 0,
        ACTIVE = 1
    };

    unsigned char pad_0000[0x38];
    NiTextKeyExtraData* m_spTextKeys;
    NiTimeController::CycleType m_eCycleType;
    float m_fFrequency;
    float m_fBeginKeyTime;
    float m_fEndKeyTime;
    float m_fLastTime;
    float m_fWeightedLastTime;
    float m_fLastScaledTime;
    unsigned char pad_005c[4];
    NiControllerManager* m_pkOwner;
    AnimState m_eState;
    float m_fOffset;
    float m_fStartTime;
};

// src: PC_PDB_2019 NiAVObject (m_kWorld.m_Translate at 0xa0, m_uFlags.Flags at 0x108;
// GetObjectByName is virtual slot 46, as in Gamebryo 2.6 NiAVObject)
class NiAVObject
{
public:
    virtual void v000();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void v003();
    virtual void v004();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual void IsParticleSystem();
    virtual void IsLinesGeom();
    virtual void IsLight();
    virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject();
    virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint();
    virtual void IsbhkNPCollisionObject();
    virtual void CreateClone();
    virtual void LoadBinary();
    virtual void LinkObject();
    virtual void RegisterStreamables();
    virtual void SaveBinary();
    virtual void IsEqual();
    virtual void ProcessClone();
    virtual void PostLinkObject();
    virtual void StreamCanSkip();
    virtual void GetStreamableRTTI();
    virtual void GetBlockAllocationSize();
    virtual void GetGroup();
    virtual void SetGroup();
    virtual void IsNiControllerManager();
    virtual void UpdateControllers();
    virtual void PerformOp();
    virtual void AttachProperty();
    virtual void SetMaterialNeedsUpdate();
    virtual void SetDefaultMaterialNeedsUpdateFlag();
    virtual void SetAppCulled();
    virtual NiAVObject* GetObjectByName(const BSFixedString& kName);

    unsigned char pad_0008[0x98];
    NiPoint3 kWorldPosition;
    unsigned char pad_00ac[0x5c];
    unsigned long long m_uFlags;
};

class TESObjectREFR
{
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
};

class BGSSoundDescriptorForm;

class BSISoundDescriptor
{
public:
    struct ExtraResolutionData;

    virtual void d00();
    unsigned char pad_0008[0x18];
};

class TESFormBase
{
public:
    virtual void f00();
    unsigned char pad_0008[0x18];
};

class BGSSoundDescriptorForm : public TESFormBase, public BSISoundDescriptor
{
};

class BSSoundHandle
{
public:
    BSSoundHandle() : soundID(0xffffffff), assumeSuccess(false), state(0) {}

    void SetObjectToFollow(NiAVObject* object);
    bool Play();

    unsigned int soundID;
    bool assumeSuccess;
    signed char state;
};

class BSAudioManager
{
public:
    float GetListenerDistance(const NiPoint3& location) const;
    bool GetSoundHandle(BSSoundHandle& handle, const BSISoundDescriptor& descriptor, float distance, unsigned int flags, BSISoundDescriptor::ExtraResolutionData* extra);
};

BSAudioManager* BSAudioManager_QInstance();

namespace BGSAudio
{
BGSSoundDescriptorForm* GetSoundDescriptor(const char* name);
}

namespace TESAudio
{
bool SoundDistanceTest(const BGSSoundDescriptorForm& descriptor, const TESObjectREFR& source, const NiPoint3* position);
}

namespace
{

// Plays the sounds named by a sequence's text keys whose times were crossed
// since the last scaled time, and reports whether the sequence has finished.
bool PlaySequenceSounds(NiControllerSequence* apSeq, TESObjectREFR* apRef)
{
    bool bDone = false;
    bool bReverse = false;

    if (apSeq != nullptr && apSeq->m_eState == NiControllerSequence::ACTIVE)
    {
        NiAVObject* pkObject = apRef != nullptr ? apRef->Get3D() : nullptr;
        float fStartTime = apSeq->m_fStartTime;
        float fInvalidTime = real_ff7fffff;
        float fLastScaledTime = apSeq->m_fLastScaledTime;

        if (fStartTime != fInvalidTime && fLastScaledTime != fInvalidTime && fStartTime != fLastScaledTime && pkObject != nullptr)
        {
            bReverse = fStartTime > fLastScaledTime;

            NiTextKeyExtraData* pkTextKeys = apSeq->m_spTextKeys;
            unsigned int uiNumKeys = 0;
            NiTextKey* pkKeys;
            if (pkTextKeys != nullptr)
            {
                uiNumKeys = pkTextKeys->m_uiNumKeys;
                pkKeys = pkTextKeys->m_pkKeys;
            }
            else
            {
                pkKeys = nullptr;
            }
            for (unsigned int uiKey = 0; uiKey < uiNumKeys; ++uiKey)
            {
                float fKeyTime = pkKeys[uiKey].m_fTime;
                const BSFixedString& kText = pkKeys[uiKey].m_kText;

                if (bReverse)
                {
                    if (fKeyTime <= fStartTime && fKeyTime > fLastScaledTime)
                        continue;
                }
                else
                {
                    if (fKeyTime < fStartTime || fKeyTime >= fLastScaledTime)
                        continue;
                }

                if (kText.QLength() <= PlaySoundNoteLen)
                    continue;
                if (_strnicmp(kText.QString(), "Sound: ", PlaySoundNoteLen) != 0)
                    continue;

                uint64_t uiBufferSize = kText.QLength() + 1 - PlaySoundNoteLen;
                MemoryManager::AutoScrapBuffer tempBuf(uiBufferSize, 8);
                char* pcBuffer = static_cast<char*>(tempBuf.pPtr);
                const char* pcText = kText.QString();
                strcpy_s(pcBuffer, uiBufferSize, pcText + PlaySoundNoteLen);

                char* ptokContext = nullptr;
                char* pcSoundName = strtok_s(pcBuffer, " \t\r\n", &ptokContext);
                char* pcNodeName;
                if (pcSoundName != nullptr)
                    pcNodeName = strtok_s(nullptr, " \t\r\n", &ptokContext);
                else
                    pcNodeName = nullptr;

                BGSSoundDescriptorForm* pkDescriptor = BGSAudio::GetSoundDescriptor(pcSoundName);
                if (pkDescriptor != nullptr)
                {
                    NiAVObject* pkFoundObject = pcNodeName != nullptr ? pkObject->GetObjectByName(BSFixedString(pcNodeName)) : pkObject->GetObjectByName(FixedStrings_strAttachSound);

                    if (pkFoundObject == nullptr)
                        pkFoundObject = pkObject;

                    if (TESAudio::SoundDistanceTest(*pkDescriptor, *apRef, &pkFoundObject->kWorldPosition))
                    {
                        pkFoundObject->m_uFlags |= 0x2000000000000ULL;
                        if (pkFoundObject != pkObject)
                            pkObject->m_uFlags |= 0x2000000000000ULL;

                        BSSoundHandle soundHand;
                        float fDistance = BSAudioManager_QInstance()->GetListenerDistance(pkFoundObject->kWorldPosition);
                        BSAudioManager_QInstance()->GetSoundHandle(soundHand, *pkDescriptor, fDistance, 0x10, nullptr);
                        soundHand.SetObjectToFollow(pkFoundObject);
                        soundHand.Play();
                    }
                }
            }
        }

        if (apSeq->m_eCycleType != NiTimeController::CYCLE_NONE)
        {
            bDone = true;
            if (fInvalidTime == apSeq->m_fOffset)
                bDone = false;
            else if (apSeq->m_fLastScaledTime < apSeq->m_fEndKeyTime)
                bDone = false;
        }
    }
    return bDone;
}

} // namespace
}   // namespace ns_PlaySequenceSounds
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
