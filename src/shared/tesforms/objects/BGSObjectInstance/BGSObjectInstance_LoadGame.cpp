// BGSObjectInstance::LoadGame(BGSLoadGameBuffer*, TESObjectREFR*): reads the object form ID and the inventory stack ID,
// then finds the instance data on the ref's inventory item for that stack.
// Source: disassembly of 0x1402f7f00; PDB function facts (param and local names); PDB class layouts of BGSObjectInstance,
// TBO_InstanceData and BSIntrusiveRefCounted; TESForm virtual list copied from TESForm.h (flag-only, Q5 debt); exe strings.
#include "f4_common.h"
#include "BSIntrusiveRefCounted.h"
#include "BaseFormComponent.h"
#include "CHUNK_ID.h"
#include "ENUM_FORM_ID.h"
#include "TESFileContainer.h"
#include <intrin.h>
#include "BSFixedString.h"
#include "types/BGSLoadFormBuffer.h"
#include "types/BGSPreviewTransform.h"
#include "types/BGSSaveFormBuffer.h"
#include "types/BGSSoundTagComponent.h"
#include "types/FORM.h"
#include "types/FORM_GROUP.h"
#include "types/TBO_InstanceData.h"
#include "types/BGSInventoryItem.h"
#include "types/BGSLoadGameBuffer.h"

class TESBoundObject;
class TESFile;
class TESObjectREFR;
namespace BGSMod { namespace Template {
    class Items;
}}
template<class T0, class T1> struct BSTDefaultScatterTable;
template<class T0, class T1, template<class, class> class T2> class BSTHashMap;

// shared/formcomponents/tesform.h:263 (flag-only copy of TESForm.h, virtuals up to slot 58 and fields up to iFormID)
class TESForm : public BaseFormComponent
{
public:
    static TESForm* GetFormByNumericID(unsigned int auiFormID);   // src: PC_PDB_2019 (map ?GetFormByNumericID@TESForm@@SAPEAV1@I@Z)   // src: reasoned (parameter name)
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
    virtual TESObjectREFR const * IsReference() const;   // slot 50 (+0x190)
    virtual TESObjectREFR * IsReference();   // slot 51 (+0x198)
    virtual unsigned int GetRefCount() const;   // slot 52 (+0x1a0)
    virtual char const * GetTextForParsedSubTag(BSFixedString const & aSubTag) const;   // slot 53 (+0x1a8)
    virtual void Copy(TESForm * apCopy);   // slot 54 (+0x1b0)
    virtual bool BelongsInGroup(FORM *, bool, bool);   // slot 55 (+0x1b8)
    virtual void CreateGroupData(FORM * apOutGroupFORM, FORM_GROUP * apParentGroup);   // slot 56 (+0x1c0)
    virtual unsigned int GetFormEditorIDLength() const;   // slot 57 (+0x1c8)
    virtual char const * GetFormEditorID() const;   // slot 58 (+0x1d0)


    unsigned int GetFormID() const { return iFormID; }   // src: reasoned (inline form ID accessor)

    TESFileContainer SourceFiles;   // 0x8
    unsigned int iFormFlags;   // 0x10
    unsigned int iFormID;   // 0x14
};

// shared/tesforms/world/tesobjectrefr.h:367 (flag-only copy of TESObjectREFR.h, primary base only)
class TESObjectREFR : public TESForm
{
public:
    const BGSInventoryItem* GetInventoryItem(const TESBoundObject* apObject) const;   // src: PC_PDB_2019 (map)   // src: reasoned (parameter name)
};




template<class T0> struct BSTSmartPointerIntrusiveRefCount;

template<class T0, template<class> class T1> class BSTSmartPointer;

// src: PC_PDB_2019 BSTSmartPointer<TBO_InstanceData,BSTSmartPointerIntrusiveRefCount> (bssystem/bstsmartpointer.h:66, size 0x8)
template<> class BSTSmartPointer<TBO_InstanceData, ::BSTSmartPointerIntrusiveRefCount>
{
public:
    BSTSmartPointer(TBO_InstanceData* apPtr) : pPtr(apPtr) { if (pPtr) _InterlockedIncrement(reinterpret_cast<long*>(&pPtr->uiRefCount)); }   // src: reasoned (takes a reference)
    ~BSTSmartPointer() { if (pPtr && _InterlockedDecrement(reinterpret_cast<long*>(&pPtr->uiRefCount)) == 0) delete pPtr; }   // src: reasoned (drops the reference)
    // Q14: __forceinline, as the game inlines the assignment here (a plain inline member is left as a call)
    __forceinline BSTSmartPointer& operator=(TBO_InstanceData* apPtr)   // src: reasoned (copy then swap, as the disassembly shows)
    {
        BSTSmartPointer kTemp(apPtr);   // src: reasoned (local name)
        TBO_InstanceData* pOld = pPtr;
        if (pOld != kTemp.pPtr) {
            pPtr = kTemp.pPtr;
            kTemp.pPtr = pOld;
        }
        return *this;
    }
    TBO_InstanceData* pPtr;   // 0x0
};


void SaveGameWarning(const char* apFormat, ...);   // src: PC_PDB_2019 (map ?SaveGameWarning@@YAXPEBDZZ)   // src: reasoned (parameter name)

// src: PC_PDB_2019 BGSObjectInstance (shared/tesforms/objects/bgsobjectinstance.h:25, size 0x10)
class BGSObjectInstance
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer, TESObjectREFR* apRef);
    TESForm* pObject;   // 0x0
    BSTSmartPointer<TBO_InstanceData, BSTSmartPointerIntrusiveRefCount> spInstanceData;   // 0x8
};

// src: PC_PDB_2019 0x1402f7f00
void BGSObjectInstance::LoadGame(BGSLoadGameBuffer* apLoadGameBuffer, TESObjectREFR* apRef)
{
    unsigned int uiFormID = 0;   // src: reasoned (local name)
    apLoadGameBuffer->LoadFormID(uiFormID);
    pObject = TESForm::GetFormByNumericID(uiFormID);
    unsigned int uistackID = 0xFFFFFFFF;
    apLoadGameBuffer->LoadDataEndian(&uistackID, sizeof(uistackID), sizeof(uistackID));
    if (uistackID != 0xFFFFFFFF && pObject) {
        TESBoundObject* pBound = pObject->IsBoundObject() ? reinterpret_cast<TESBoundObject*>(pObject) : 0;   // src: reasoned (local name)
        if (apRef && pBound) {
            const BGSInventoryItem* pItem = apRef->GetInventoryItem(pBound);   // src: reasoned (local name)
            TBO_InstanceData* pData = 0;   // src: reasoned (local name)
            if (pItem)
                pData = pItem->GetInstanceData(uistackID);
            spInstanceData = pData;
            if (!spInstanceData.pPtr)
                SaveGameWarning("Stack or inventory item not found when loading object instance '%s' (%08X): Ref: '%s' (%08X) Item: %p Stack: %08X",
                    pObject->GetFormEditorID(), pObject->GetFormID(), apRef->GetFormEditorID(), apRef->GetFormID(), pItem, uistackID);
        } else {
            SaveGameWarning("Ref or bound object not found when loading object instance '%s' (%08X): Ref: '%s' (%08X) Bound Object: %p",
                pObject->GetFormEditorID(), pObject->GetFormID(), apRef ? apRef->GetFormEditorID() : "Not Found", apRef ? apRef->GetFormID() : 0, pBound);
        }
    }
}
