// src: PC_PDB_2019 0x14018cbb0
#include "f4_common.h"
#include "BaseFormComponent.h"
#include "CHUNK_ID.h"
#include "ENUM_FORM_ID.h"
#include "TESFileContainer.h"
#include "MemoryManager.h"
#include "BSHandleRefObject.h"
#include <intrin.h>
#include "BSFixedString.h"
#include "types/BGSLoadFormBuffer.h"
#include "types/BGSPreviewTransform.h"

namespace BGSMod { namespace Template {
    class Items;
}}
template<class T0, class T1> struct BSTDefaultScatterTable;
template<class T0, class T1, template<class, class> class T2> class BSTHashMap;
class BGSSaveFormBuffer;
class BGSSoundTagComponent;
struct FORM;
struct FORM_GROUP;
class TBO_InstanceData;
class TESBoundObject;
class TESObjectREFR;
class AIProcess;
class TESDataHandler;
class ProcessLists;

// Private copies of the shared handle headers (flag-only): the game's handle has a user copy constructor.
template<int V0, int V1> class BSUntypedPointerHandle;

template<> class BSUntypedPointerHandle<21,5>
{
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aRhs) : iBits(aRhs.iBits) {}

    unsigned int iBits;   // 0x0
};

template<class T0, class T1> class BSPointerHandle : public T1
{
public:
};

// src: PC_PDB_2019 (BGSDynamicPersistenceManager.cpp)
struct UnloadedRefData
{
    unsigned int iRefID;          // 0x0
    unsigned int iParentSpaceID;  // 0x4
    unsigned int uiCellKey;       // 0x8
};

class TESFile
{
public:
    TESFile * GetThreadSafeFile(unsigned int auiFlags);   // 0x1401322b0
    bool SetOffset(unsigned int auiOffset);   // 0x140131330
    bool FindForm(TESForm * apForm);   // 0x140130a20
};

// BSStaticArray<TESFile *>  src: PC_PDB_2019 layout
class TESFileArray
{
public:
    TESFile ** pBuffer;   // 0x0
    unsigned int uiSize;   // 0x8
};

// Private copy of the shared TESForm.h (flag-only) with the non-virtual members this function calls.
class TESForm : public BaseFormComponent
{
public:
    // virtual functions in vftable order (the overrides and new slots of this class)
    virtual ~TESForm();   // slot 0 (+0x0)
    virtual void InitializeDataComponent();   // slot 2 (+0x10)
    virtual void ClearDataComponent();   // slot 3 (+0x18)
    virtual void CopyComponent(BaseFormComponent * apCopyFC);   // slot 6 (+0x30)
    virtual void InitializeData();   // slot 7 (+0x38), named from 44 derived overrides
    virtual void ClearData();   // slot 8 (+0x40)
    virtual bool Load(TESFile * __formal);   // slot 9 (+0x48)
    virtual bool LoadPartial(TESFile * __formal);   // slot 10 (+0x50)
    virtual bool LoadEdit(TESFile * apFile);   // slot 11 (+0x58)
    virtual TESForm * CreateDuplicateForm(bool abCreateEditorID, BSTHashMap<TESForm *,TESForm *,BSTDefaultScatterTable> * apCopyMap);   // slot 12 (+0x60)
    virtual bool AddChange(int aiChangeFlags);   // slot 13 (+0x68)
    virtual void RemoveChange(int aiChangeFlags);   // slot 14 (+0x70)
    virtual bool CheckSaveGame(BGSSaveFormBuffer * __formal) const;   // slot 15 (+0x78)
    virtual void unresolved_vfunc_16();   // unresolved: slot 16 (+0x80) holds the same folded code as slot 15 in every derived class, so no override names it
    virtual void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer);   // slot 17 (+0x88)
    virtual void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);   // slot 18 (+0x90)
    virtual void InitLoadGame(BGSLoadFormBuffer * apBuffer);   // slot 19 (+0x98), named from 4 derived overrides (the rest fold it with Revert)
    virtual void FinishLoadGame(BGSLoadFormBuffer * __formal);   // slot 20 (+0xa0)
    virtual void Revert(BGSLoadFormBuffer * __formal);   // slot 21 (+0xa8), named from 70 derived overrides
    virtual void InitItemImpl();   // slot 22 (+0xb0)
    virtual TESFile * GetRevertFile() const;   // slot 23 (+0xb8)
    virtual TESFile * GetDescriptionOwnerFile() const;   // slot 24 (+0xc0)
    virtual ENUM_FORM_ID GetSavedFormType() const;   // slot 25 (+0xc8)
    virtual void GetFormDetailedString(char * apDest, unsigned int auiSize) const;   // slot 26 (+0xd0)
    virtual bool GetKnown() const;   // slot 27 (+0xd8)
    virtual bool GetRandomAnim() const;   // slot 28 (+0xe0)
    virtual bool GetPlayable(TBO_InstanceData const * __formal) const;   // slot 29 (+0xe8)
    virtual bool IsHeadingMarker() const;   // slot 30 (+0xf0)
    virtual bool IsHeadtrackMarker() const;   // slot 31 (+0xf8)
    virtual bool GetDangerous() const;   // slot 32 (+0x100)
    virtual bool QHasCurrents() const;   // slot 33 (+0x108)
    virtual bool GetObstacle() const;   // slot 34 (+0x110)
    virtual bool QIsLODLandObject() const;   // slot 35 (+0x118)
    virtual bool GetOnLocalMap() const;   // slot 36 (+0x120)
    virtual bool GetMustUpdate() const;   // slot 37 (+0x128)
    virtual void SetOnLocalMap(bool abVal);   // slot 38 (+0x130)
    virtual bool GetIgnoredBySandbox() const;   // slot 39 (+0x138)
    virtual void SetDelete(bool abDeleted);   // slot 40 (+0x140)
    virtual void SetAltered(bool abAltered);   // slot 41 (+0x148)
    virtual void SaveObjectBound();   // slot 42 (+0x150)
    virtual void LoadObjectBound(TESFile * __formal);   // slot 43 (+0x158)
    virtual void SavePreviewTransform(CHUNK_ID __formal);   // slot 44 (+0x160)
    virtual void LoadPreviewTransform(TESFile * __formal);   // slot 45 (+0x168)
    virtual bool IsBoundObject() const;   // slot 46 (+0x170)
    virtual bool IsObject() const;   // slot 47 (+0x178)
    virtual bool IsMagicItem() const;   // slot 48 (+0x180)
    virtual bool IsWater() const;   // slot 49 (+0x188)
    // MSVC places overloads in reverse declaration order: the non-const one is slot 51
    virtual TESObjectREFR * IsReference();   // slot 51 (+0x198)
    virtual TESObjectREFR const * IsReference() const;   // slot 50 (+0x190)
    virtual unsigned int GetRefCount() const;   // slot 52 (+0x1a0)
    virtual char const * GetTextForParsedSubTag(BSFixedString const & aSubTag) const;   // slot 53 (+0x1a8)
    virtual void Copy(TESForm * apCopy);   // slot 54 (+0x1b0)
    virtual bool BelongsInGroup(FORM *, bool, bool);   // slot 55 (+0x1b8)
    virtual void CreateGroupData(FORM * apOutGroupFORM, FORM_GROUP * apParentGroup);   // slot 56 (+0x1c0)
    virtual unsigned int GetFormEditorIDLength() const;   // slot 57 (+0x1c8)
    virtual char const * GetFormEditorID() const;   // slot 58 (+0x1d0)
    virtual bool SetFormEditorID(char const * __formal);   // slot 59 (+0x1d8)
    virtual bool IsParentFormTree();   // slot 60 (+0x1e0)
    virtual void unresolved_vfunc_61();   // unresolved: slot 61 (+0x1e8) holds TESForm::IsParentFormTree (folded code or pure; name and signature are not in the facts)
    virtual bool IsFormTypeChild(unsigned char __formal);   // slot 62 (+0x1f0)
    virtual bool LoopingActivate(TESObjectREFR * apItemActivated, TESObjectREFR * apActionRef);   // slot 63 (+0x1f8)
    virtual bool Activate(TESObjectREFR *, TESObjectREFR *, TESBoundObject *, int);   // slot 64 (+0x200)
    virtual void SetFormID(unsigned int aiID, bool abUpdateFile);   // slot 65 (+0x208)
    virtual char const * GetObjectTypeName() const;   // slot 66 (+0x210)
    virtual bool QAvailableInGame() const;   // slot 67 (+0x218)
    virtual BGSMod::Template::Items * GetObjectTemplate();   // slot 68 (+0x220)
    virtual BGSPreviewTransform * GetPreviewTransform();   // slot 69 (+0x228)
    virtual BGSSoundTagComponent * GetSoundTagComponent();   // slot 70 (+0x230)
    virtual unsigned int GetFilledSlots() const;   // slot 71 (+0x238)
    virtual float GetDesirability(TBO_InstanceData *, TESForm const *) const;   // slot 72 (+0x240)
    virtual void unresolved_vfunc_73();   // unresolved: slot 73 (+0x248) holds TESForm::GetDesirability (folded code or pure; name and signature are not in the facts)
    static TESForm * GetFormByNumericID(unsigned int auiFormID);   // 0x140152c90
    TESFile * GetFile(int aiIndex);   // 0x140153690
    void InitItem();   // 0x140152bc0
    TESFileContainer SourceFiles;   // 0x8
    unsigned int iFormFlags;   // 0x10
    unsigned int iFormID;   // 0x14
    unsigned short sInGameFormFlags;   // 0x18
    unsigned char cFormType;   // 0x1a
    unsigned char pad_001b[0x5];
};

class TESObjectCELL : public TESForm
{
public:
    unsigned int GetTempDataOffset(TESFile * apFile);   // 0x1403bb8f0
    static bool FindReferenceInFile(TESFile * apFile, unsigned int auiFormID);   // 0x1403bd030
};

class TESWorldSpace : public TESForm
{
public:
    bool FindCellInFile(TESFile * apFile, int aiCellX, int aiCellY);   // 0x140491ef0
};

class TESDataHandler
{
public:
    bool ConstructObject(TESFile * apFile, bool abQueued, TESForm * apForm, bool abCheck);   // 0x140118c50
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

enum PROCESS_TYPE
{
};

class Actor : public TESObjectREFR
{
public:
    PROCESS_TYPE GetCurrentProcessType() const;   // 0x140d73dd0
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > GetActorHandle();   // 0x140d89690

    char pad_0030[0x2d0];
    AIProcess * pCurrentProcess;   // 0x300
};

class AIProcess
{
public:
    ~AIProcess();   // 0x140e34b00
};

class ProcessLists
{
public:
    void RemoveReference(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahActor, PROCESS_TYPE aeType);   // 0x140f03950
};

template <class T>
class NiPointer
{
public:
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

    T* m_pObject;   // 0x0
};

extern TESObjectCELL* pLastLoadedCell;   // the cell being searched for an unloaded reference
extern TESWorldSpace* pLastLoadedWorld;   // the worldspace being searched for an unloaded reference
extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;   // TESDataHandler::pinstance
extern ProcessLists* BSTSingletonSDMBase_pinstanceS_ProcessLists;   // ProcessLists::pinstance
extern __declspec(thread) unsigned int BGSSaveLoadGame_iThreadSpecificFlags;
extern __declspec(thread) bool TESDataHandler_bSaveLoad;

namespace {

// src: PC_PDB_2019 0x14018cbb0
void ConstructUnloadedRef(const UnloadedRefData& arData, NiPointer<TESObjectREFR>& arspOutRef)
{
    arspOutRef = 0;
    pLastLoadedCell = 0;
    pLastLoadedWorld = 0;
    TESFile* pFoundFile = 0;
    TESForm* pParentSpace = TESForm::GetFormByNumericID(arData.iParentSpaceID);
    if (pParentSpace)
    {
        const TESFileArray* pArray = pParentSpace->SourceFiles.pArray;
        int iFile = (pArray ? pArray->uiSize : 0) - 1;
        for (; iFile >= 0 && !pFoundFile; --iFile)
        {
            TESFile* pFile = pParentSpace->GetFile(iFile)->GetThreadSafeFile(0x4000);
            int iFormType = pParentSpace->cFormType;
            switch (iFormType)
            {
            case 63:   // a cell
            {
                TESObjectCELL* pCell = static_cast<TESObjectCELL*>(pParentSpace);
                unsigned int uiOffset = pCell->GetTempDataOffset(pFile);
                bool bFound;
                if (uiOffset)
                    bFound = pFile->SetOffset(uiOffset);
                else
                    bFound = pFile->FindForm(pCell);
                if (bFound && TESObjectCELL::FindReferenceInFile(pFile, arData.iRefID))
                {
                    pLastLoadedCell = pCell;
                    pFoundFile = pFile;
                }
                break;
            }
            case 74:   // a worldspace
            {
                TESWorldSpace* pWorld = static_cast<TESWorldSpace*>(pParentSpace);
                unsigned int uiCellKey = arData.uiCellKey;
                if (pWorld->FindCellInFile(pFile, (short)(uiCellKey >> 16), (short)uiCellKey)
                    && TESObjectCELL::FindReferenceInFile(pFile, arData.iRefID))
                {
                    pLastLoadedWorld = pWorld;
                    pFoundFile = pFile;
                }
                break;
            }
            }
        }
    }
    BGSSaveLoadGame_iThreadSpecificFlags |= 1;
    TESDataHandler_bSaveLoad = true;
    if (pFoundFile && BSTSingletonSDMBase_pinstanceS_TESDataHandler->ConstructObject(pFoundFile, false, 0, true))
    {
        TESForm* pForm = TESForm::GetFormByNumericID(arData.iRefID);
        arspOutRef = pForm ? pForm->IsReference() : 0;
    }
    if (arspOutRef.m_pObject)
    {
        arspOutRef.m_pObject->InitItem();
        TESForm* pForm = arspOutRef.m_pObject;
        Actor* pActor = pForm->cFormType == 65 ? static_cast<Actor*>(pForm) : 0;
        if (pActor)
        {
            const bool bDisabled = (pActor->iFormFlags & 0x800) != 0;
            if (bDisabled)
            {
                ProcessLists* pProcessLists = BSTSingletonSDMBase_pinstanceS_ProcessLists;
                pProcessLists->RemoveReference(pActor->GetActorHandle(), pActor->GetCurrentProcessType());
                AIProcess* pProcess = pActor->pCurrentProcess;
                pActor->pCurrentProcess = 0;
                if (pProcess)
                {
                    pProcess->~AIProcess();
                    MemoryManager::Instance().Deallocate(pProcess, false);
                }
            }
        }
    }
    BGSSaveLoadGame_iThreadSpecificFlags &= ~1u;
    TESDataHandler_bSaveLoad = false;
    pLastLoadedCell = 0;
    pLastLoadedWorld = 0;
}

}
