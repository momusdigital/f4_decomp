#include "f4_common.h"
#include "BSReadWriteLock.h"
#include "BSTArray.h"
#include <intrin.h>
#include "BSExtraData.h"
#include "BSHandleRefObject.h"
#include "NiPointer.h"
#include "shared/HandleManager.h"

template <uint32_t INDEX_BITS, uint32_t AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : iHandle(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : iHandle(arHandle.iHandle) {}
    bool operator!=(const BSUntypedPointerHandle& arRHS) const { return iHandle != arRHS.iHandle; }

    uint32_t iHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& arHandle) : Handle(arHandle) {}
};

class ExtraDataList;
BSExtraData* GetTextDisplayDataExtraData(const ExtraDataList* list);

class TESForm
{
public:
    virtual ~TESForm();

    uint64_t SourceFiles_pArray;
    uint32_t iFormFlags;
    uint32_t formID;
    uint16_t sInGameFormFlags;
    uint8_t formType;
    uint8_t unk1b[5];
};


class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    const char* GetDisplayFullName();

    char pad30[0x100 - 0x30];
    ExtraDataList* pExtraList;
};

class TESActorBase;
class TESNPC;
class Actor;
inline Actor* AsActor(TESObjectREFR* apRef) { return apRef->formType == 0x41 ? (Actor*)apRef : 0; }

class Actor : public TESObjectREFR
{
public:
    TESActorBase* GetActorBase() const;
};

class TESFullName
{
public:
    virtual ~TESFullName();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Slot5();
    virtual void Slot6();
    virtual void GetFullNameLength();
    virtual const char* GetFullName() const;
};

class TESNPC
{
public:
    const char* GetShortName() const;

    char pad00[0x120];
    TESFullName fullName;
};

class TESTopicInfo
{
public:
    TESNPC* GetSpeaker() const;
};



template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    __declspec(noalias) static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& aspObject);
};

class BSFixedStringCS
{
public:
    BSFixedStringCS(const char* apString);
    BSFixedStringCS(const BSFixedStringCS& arRHS);
    ~BSFixedStringCS();

    const char* data;
};


class BSAutoWriteLock
{
public:
    BSAutoWriteLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForWrite(); }
    ~BSAutoWriteLock() { pLock->UnlockWrite(); }

    BSReadWriteLock* pLock;
};

struct HUDSubtitleDisplayData
{
    HUDSubtitleDisplayData(const char* apSpeakerName, const BSFixedStringCS& arSubtitle) : strSpeakerName(apSpeakerName), strSubtitle(arSubtitle) {}

    BSFixedStringCS strSpeakerName;
    BSFixedStringCS strSubtitle;
};

class HUDSubtitleDisplayEvent;

template <class T>
class BSTValueEventSource
{
public:
    bool SetValueIfDifferent(HUDSubtitleDisplayData& arValue);

    void* pEventSource;
};

struct SubtitleInfo
{
    BSPointerHandle<TESObjectREFR> hSpeaker;
    BSFixedStringCS strSubtitle;
    TESTopicInfo* pTopicInfo;
    int iPriority;
    float fDistanceSq;
};

extern bool bGeneralSubtitles_G_uValue_str;
extern bool bDialogueSubtitles_G_uValue_str;
inline bool ShowSubtitles(bool abDialogue)
{
    return (abDialogue && bDialogueSubtitles_G_uValue_str) || (!abDialogue && bGeneralSubtitles_G_uValue_str);
}

class MenuTopicManager
{
public:
    bool ShowSubtitles() const { return ::ShowSubtitles(bDialogueOpen); }
    char pad00[0x4c];
    bool bDialogueOpen;
};


extern BSReadWriteLock nsSubtitleMgr_SubtitleLock;
extern BSPointerHandle<TESObjectREFR> BSUntypedPointerHandle_21_5_hNull;
extern bool bGeneralSubtitles_G_uValue_str;
extern bool bDialogueSubtitles_G_uValue_str;
extern float fMaxSubtitleDistance_G_uValue_str;

extern MenuTopicManager* BSTSingletonSDMBase_pinstanceS_MenuTopicManager;
class SubtitleManager
{
protected:
    bool DisplayNextSubtitle();

    char pad00[8];
    struct SubtitleArray : BSTArrayHeapAllocator, BSTArrayBase {
        SubtitleInfo& operator[](uint32_t i) { return ((SubtitleInfo*)data)[i]; }
    } SubtitlePriorityArray;
    BSPointerHandle<TESObjectREFR> hCurrentSpeaker;
    BSTValueEventSource<HUDSubtitleDisplayEvent> SubtitleDisplayData;
};

bool SubtitleManager::DisplayNextSubtitle()
{
    BSAutoWriteLock lock(&nsSubtitleMgr_SubtitleLock);
    bool bResult = true;
    if (SubtitlePriorityArray.size) {
        bool bFound = false;
        for (uint32_t i = 0; !bFound && i < SubtitlePriorityArray.size; ++i) {
            SubtitleInfo& info = SubtitlePriorityArray[i];
            NiPointer<TESObjectREFR> spspeaker;
            BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(info.hSpeaker, spspeaker);
            if (spspeaker) {
                if (info.iPriority == 3 || info.fDistanceSq <= fMaxSubtitleDistance_G_uValue_str * fMaxSubtitleDistance_G_uValue_str) {
                    bFound = true;
                    if (SubtitlePriorityArray[i].hSpeaker != hCurrentSpeaker) {
                        if ((BSTSingletonSDMBase_pinstanceS_MenuTopicManager->bDialogueOpen && bDialogueSubtitles_G_uValue_str) || (!BSTSingletonSDMBase_pinstanceS_MenuTopicManager->bDialogueOpen && bGeneralSubtitles_G_uValue_str)) {

                            const char* pName;
                            if (info.pTopicInfo && info.pTopicInfo->GetSpeaker()) {
                                pName = info.pTopicInfo->GetSpeaker()->fullName.GetFullName();
                            } else if (AsActor(spspeaker) && !GetTextDisplayDataExtraData(spspeaker->pExtraList)) {
                                TESNPC* pNPC = (TESNPC*)AsActor(spspeaker)->GetActorBase();
                                pName = pNPC ? pNPC->GetShortName() : 0;
                            } else {
                                pName = spspeaker->GetDisplayFullName();
                            }
                            HUDSubtitleDisplayData newSubtitleDisplayData(pName, info.strSubtitle);
                            SubtitleDisplayData.SetValueIfDifferent(newSubtitleDisplayData);
                        }
                        hCurrentSpeaker = info.hSpeaker;
                    }
                }
            }
        }
        if (!bFound) {
            hCurrentSpeaker = BSUntypedPointerHandle_21_5_hNull;
            bResult = false;
        }
    }
    return bResult;
}
