#include "f4_common.h"
#include "TESForm.h"
#include "OBJ_REFR.h"
#include "MemoryManager.h"
#include "shared/BGSSaveLoadBuffer.h"

class Actor;
class TES;
class TESDataHandler;
class TESObjectCELL;
class TESWorldSpace;

// A bound form. src: PC_PDB_2019 (TESForm base carries cFormType)
class TESBoundObject : public TESForm
{
};

// src: PC_PDB_2019 (TLS allocation tag)
extern __declspec(thread) int etMemContextS;
// src: PC_PDB_2019 0x140152c90 TESForm::GetFormByNumericID
TESForm* TESForm_GetFormByNumericID(unsigned int auiFormID);

// An allocation tag held for a scope: the previous tag is restored on exit.
// src: PC_PDB_2019 (TLS allocation tag at 0x146a8c9c0)
struct AllocationTagScope
{
    int previous;
    AllocationTagScope(int tag)
    {
        previous = etMemContextS;
        etMemContextS = tag;
    }
    ~AllocationTagScope() { etMemContextS = previous; }
};

// A loaded reference. src: PC_PDB_2019 class TESObjectREFR (size 0x110)
class TESObjectREFR : public TESForm
{
public:
    bool GetPermanentlyPersistent() const;
    bool MoveToEditorLocation(TESForm* apForm, bool abForce);
    const char* GetBaseFullName() const;
    char pad020[0xb8 - 0x20];
    TESObjectCELL* pParentCell;   // 0xb8
    OBJ_REFR data;                // 0xc0
};

// src: PC_PDB_2019 0x1403f4df0 TESObjectREFR::GetPermanentlyPersistent (above)
// src: PC_PDB_2019 0x1403f4da0 TESObjectREFR::GetPersistFlagValue
bool TESObjectREFR_GetRefPersists(TESObjectREFR* apRef);

// The data handler singleton. src: PC_PDB_2019 (callees)
class TESDataHandler
{
public:
    bool IsFormIDCreated(unsigned int aiFormID);
};

// The world singleton. src: PC_PDB_2019 (callees)
class TES
{
public:
    bool IsCellLoaded(TESObjectCELL* apCell, bool abUnloaded);
};

extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;
extern TES* tes_2;
extern TESForm* pPlayer_2;

// Change flags for a form. src: PC_PDB_2019 class BGSChangeFlags (size 4)
class BGSChangeFlags
{
public:
    BGSChangeFlags() : iFlags(0) {}
    BGSChangeFlags(int aiFlags) : iFlags(aiFlags) {}
    static BGSChangeFlags GetUnrevertibleChanges(BGSChangeFlags aiOldChangeFlags, BGSChangeFlags aiNewChangeFlags, unsigned int aiFormType, bool abWillLoad);
    bool ReduceToForcedChanges(TESForm* apForm);
    bool CheckFlags(int aiFlags) const
    {
        bool bSet = (iFlags & aiFlags) != 0;
        return bSet;
    }
    int iFlags;
};


// src: PC_PDB_2019 class BGSUnloadedFormBuffer (size 8)
class BGSUnloadedFormBuffer
{
public:
    BGSUnloadedFormBuffer() { Buffer.pBuffer = 0; }
    BGSSaveLoadBuffer Buffer;
};

// The changes recorded for one form. src: PC_PDB_2019 class BGSFormChanges (size 16)
class BGSFormChanges
{
public:
    BGSChangeFlags iChangeFlags;
    BGSUnloadedFormBuffer UnloadedFormBuffer;
};

// Header carried at the front of a saved form buffer. src: PC_PDB_2019 (size 1)
class BGSSaveLoadFormInfo
{
public:
    ENUM_FORM_ID GetFormType();
    unsigned char cData;
};

enum INITIAL_DATA_TYPE
{
    INITIAL_DATA_NONE = 0,
    INITIAL_DATA_EXTERIOR_CELL_CHAR = 1,
    INITIAL_DATA_EXTERIOR_CELL_SHORT = 2,
    INITIAL_DATA_INTERIOR_CELL = 3,
    INITIAL_DATA_REFERENCE_LOCATION = 4,
    INITIAL_DATA_CREATED_REFERENCE = 5,
    INITIAL_DATA_MOVED_REFERENCE = 6,
    INITIAL_DATA_TYPE_COUNT = 7
};

// Loading of a form's initial data. src: PC_PDB_2019 (callees)
class BGSSaveLoadInitialData
{
public:
    static INITIAL_DATA_TYPE GetInitialDataType(unsigned int aiFormID, ENUM_FORM_ID aeFormType, BGSChangeFlags aiChangeFlags);
    static unsigned int LoadInitialDataStruct(const BGSUnloadedFormBuffer& aBuffer, INITIAL_DATA_TYPE aeType, void* apData);
};

// Location data saved for a reference. src: PC_PDB_2019 class ReferenceInitialData (size 48)
class ReferenceInitialData
{
public:
    bool GetOriginalLocationCellAndWorld(TESObjectCELL*& apCell, TESWorldSpace*& apWorld);
    unsigned int iLocationID;
    unsigned int iBoundID;
    unsigned int iOriginalLocationID;
    int iOriginalCellX;
    int iOriginalCellY;
    char Location[12];
    char Angle[12];
    unsigned char cCreatedReferenceFlags;
    char pad029[3];
};

// A buffer being loaded from a save file. src: PC_PDB_2019 class BGSLoadGameBuffer (size 40)
class BGSLoadGameBuffer
{
public:
    BGSLoadGameBuffer();
    virtual ~BGSLoadGameBuffer();
    char Buffer[24];
    unsigned int iBufferSize;
    unsigned int iBufferPosition;
};

// The form data carried by a load buffer. src: PC_PDB_2019 class BGSLoadFormData (size 40)
class BGSLoadFormData
{
public:
    BGSLoadFormData();
    unsigned int iFormID;
    unsigned int uiDataSize;
    unsigned int uiUncompressedSize;
    unsigned int pad00c;
    TESForm* pForm;
    BGSChangeFlags iChangeFlags;
    BGSChangeFlags iOldChangeFlags;
    unsigned short usFlags;
    BGSSaveLoadFormInfo FormInfo;
    unsigned char cVersion;
    char pad024[4];
};

// A buffer loading one form. src: PC_PDB_2019 class BGSLoadFormBuffer (size 80)
class BGSLoadFormBuffer : public BGSLoadGameBuffer, public BGSLoadFormData
{
};

// Forms to construct on load. src: PC_PDB_2019 class BGSConstructFormsInAllFilesMap (size 128)
class BGSConstructFormsInAllFilesMap
{
public:
    void AddForm(TESForm* apForm, unsigned int aiType);
    void AddReference(TESObjectCELL* apCell, unsigned int aiFormID, unsigned int aiType);
    void Clear();
    char pad000[128];
};

// src: PC_PDB_2019 class BGSReconstructFormsInAllFilesMap (size 128)
class BGSReconstructFormsInAllFilesMap : public BGSConstructFormsInAllFilesMap
{
public:
    void ReconstructForms(bool abSomething);
};

// Conversion between saved and live form IDs. src: PC_PDB_2019 class BGSSaveLoadFormIDMap (size 104)
class BGSSaveLoadFormIDMap
{
public:
    void Swap(BGSSaveLoadFormIDMap& aOther);
    char pad000[104];
};

// The recorded changes for all forms. src: PC_PDB_2019 class BGSSaveLoadChangesMap (size 56)
class BGSSaveLoadChangesMap
{
public:
    struct Entry
    {
        unsigned int key;
        unsigned int pad004;
        BGSFormChanges value;
        Entry* pNext;
    };

    BGSSaveLoadChangesMap();
    ~BGSSaveLoadChangesMap();
    static void* operator new(size_t size) { return MemoryManager::Instance().Allocate(size, 0, false); }
    static void operator delete(void* memory) { MemoryManager::Instance().Deallocate(memory, false); }
    bool RemoveChanges(unsigned int aiFormID);
    void AddChangeFlags(unsigned int aiFormID, BGSChangeFlags aiChangeFlags);
    BGSUnloadedFormBuffer GetChangeBuffer(unsigned int aiFormID) const;

    struct Iterator
    {
        Iterator() : pos(0), end(0) {}
        Iterator(Entry* pCur, Entry* pEnd) : pos(pCur), end(pEnd) {}
        bool AtEmpty() const { return pos < end && pos->pNext == 0; }
        Iterator& operator++()
        {
            do
            {
                ++pos;
            } while (pos < end && pos->pNext == 0);
            return *this;
        }
        bool operator!=(const Iterator& kOther) const { return pos != kOther.pos; }
        Entry* pos;
        Entry* end;
    };

    Iterator begin() const
    {
        Iterator it;
        if (pTable)
        {
            it.end = pTable + uiSize;
            it.pos = pTable;
            while (it.AtEmpty())
                ++it.pos;
        }
        return it;
    }
    Iterator end() const
    {
        if (pTable)
        {
            Entry* pEnd = pTable + uiSize;
            return Iterator(pEnd, pEnd);
        }
        return Iterator(0, 0);
    }
    void GetNextPos(Iterator& it, unsigned int& aiFormID, BGSFormChanges& aChanges)
    {
        if (it.pos)
        {
            aiFormID = it.pos->key;
            aChanges = it.pos->value;
        }
        ++it;
    }

    char pad000[0xc];
    unsigned int uiSize;
    char pad010[0x18];
    Entry* pTable;
    char pad030[8];
};

struct FormTypeNameEntry
{
    const char* pcName;
    unsigned __int64 pad008;
    unsigned __int64 uiFormType;
};
extern FormTypeNameEntry formEnumString_0_pFormString[];

void SaveGameWarning(const char* apFormat, ...);

// Reverting and reconstructing changed forms on load. src: PC_PDB_2019 class BGSSaveLoadGame (size 880)
class BGSSaveLoadGame
{
public:
    void RevertCurrentChanges(BGSSaveLoadChangesMap* apNewChangesMap, BGSSaveLoadFormIDMap* apOldFormIDMap);
    void ClearForm(TESForm* apForm);
    void DeleteForm(TESForm* apForm);

protected:
    __forceinline bool HandleUnrevertibleChanges(TESForm*& arpForm, BGSChangeFlags aiUnrevertibleChanges, bool abRevertOnly)
    {
        if (arpForm == pPlayer_2)
            return true;
        TESObjectREFR* pRef = arpForm->IsReference();
        if (pRef && (aiUnrevertibleChanges.iFlags & 0xe) != 0)
        {
            if (BSTSingletonSDMBase_pinstanceS_TESDataHandler->IsFormIDCreated(arpForm->GetFormID()) || pRef->MoveToEditorLocation(0, false))
            {
                aiUnrevertibleChanges.iFlags &= 0xfffffff1;
                Actor* pActor = (pRef->cFormType == 0x41) ? (Actor*)pRef : 0;
                if (aiUnrevertibleChanges.iFlags == 0 && pActor)
                    QueueInitPackageLocations(pActor);
            }
            else if (abRevertOnly && !TESObjectREFR_GetRefPersists(pRef))
            {
                DeleteForm(pRef);
                arpForm = 0;
            }
            else
            {
                const char* pcName = pRef->GetFormEditorIDLength() ? pRef->GetFormEditorID() : pRef->GetBaseFullName();
                SaveGameWarning("Reference %s %08X with type %s and with changes %08X could not revert its changed location", pcName, pRef->GetFormID(), formEnumString_0_pFormString[pRef->data.pObjectReference->cFormType].pcName, aiUnrevertibleChanges.iFlags);
            }
        }
        if (aiUnrevertibleChanges.iFlags == 0)
            return true;
        return false;
    }
    void QueueInitPackageLocations(Actor* apActor);

public:
    char pad000[424];
    BGSReconstructFormsInAllFilesMap ReconstructForms;
    char pad228[696 - 552];
    BGSSaveLoadFormIDMap FormIDMap;
    char pad328[848 - 800];
    BGSSaveLoadChangesMap* pChangesMap;
    BGSSaveLoadChangesMap* pOldChangesMap;
};

// src: PC_PDB_2019 0x140cdbd30 BGSSaveLoadGame::RevertCurrentChanges; twin: Fallout New Vegas BGSSaveLoadGame.cpp RevertCurrentChanges
void BGSSaveLoadGame::RevertCurrentChanges(BGSSaveLoadChangesMap* apNewChangesMap, BGSSaveLoadFormIDMap* apOldFormIDMap)
{
    AllocationTagScope tagScope(0x58);
    pOldChangesMap = pChangesMap;
    if (!apNewChangesMap)
        apNewChangesMap = new BGSSaveLoadChangesMap;
    pChangesMap = apNewChangesMap;
    if (pOldChangesMap)
    {
        BGSSaveLoadChangesMap::Iterator it = pOldChangesMap->begin();
        BGSSaveLoadChangesMap::Iterator end = pOldChangesMap->end();
        BGSLoadFormBuffer loadFormBuffer;
        while (it != end)
        {
            unsigned int iformID = 0;
            BGSFormChanges changes;
            pOldChangesMap->GetNextPos(it, iformID, changes);
            TESForm* pform = TESForm_GetFormByNumericID(iformID);
            if (pform)
            {
                if (BSTSingletonSDMBase_pinstanceS_TESDataHandler->IsFormIDCreated(iformID))
                {
                    ClearForm(pform);
                    pChangesMap->RemoveChanges(iformID);
                    continue;
                }
                TESObjectREFR* pRef = pform->IsReference();
                if (pRef && !pRef->GetPermanentlyPersistent() && changes.iChangeFlags.CheckFlags(0x2000000))
                {
                    TESObjectCELL* pParentCell = pRef->pParentCell;
                    if (!pParentCell || !tes_2->IsCellLoaded(pParentCell, false))
                    {
                        DeleteForm(pRef);
                        pChangesMap->RemoveChanges(iformID);
                        continue;
                    }
                }
                loadFormBuffer.usFlags |= 4;
                loadFormBuffer.iOldChangeFlags = changes.iChangeFlags;
                loadFormBuffer.pForm = pform;
                pform->Revert(&loadFormBuffer);
                BGSChangeFlags iunrevertibleChanges = BGSChangeFlags::GetUnrevertibleChanges(changes.iChangeFlags, BGSChangeFlags(0), pform->cFormType, false);
                if (iunrevertibleChanges.iFlags != 0)
                {
                    if (!HandleUnrevertibleChanges(pform, iunrevertibleChanges, true))
                    {
                        if (!pform)
                            continue;
                        ReconstructForms.AddForm(pform, 0x10000);
                    }
                }
                if (!pform)
                    continue;
                if (changes.iChangeFlags.ReduceToForcedChanges(pform))
                    pChangesMap->AddChangeFlags(iformID, changes.iChangeFlags);
            }
            else if (apOldFormIDMap)
            {
                BGSSaveLoadFormInfo* pFormInfo = (BGSSaveLoadFormInfo*)changes.UnloadedFormBuffer.Buffer.pBuffer;
                if (pFormInfo)
                {
                    ENUM_FORM_ID eformType = pFormInfo->GetFormType();
                    INITIAL_DATA_TYPE einitialDataType = BGSSaveLoadInitialData::GetInitialDataType(iformID, eformType, changes.iChangeFlags);
                    if (einitialDataType == INITIAL_DATA_MOVED_REFERENCE)
                    {
                        apOldFormIDMap->Swap(FormIDMap);
                        BGSUnloadedFormBuffer oldUnloadedFormBuffer = pOldChangesMap->GetChangeBuffer(iformID);
                        ReferenceInitialData refData;
                        BGSSaveLoadInitialData::LoadInitialDataStruct(oldUnloadedFormBuffer, einitialDataType, &refData);
                        TESObjectCELL* pcell = 0;
                        TESWorldSpace* pworld = 0;
                        refData.GetOriginalLocationCellAndWorld(pcell, pworld);
                        if (pcell && tes_2->IsCellLoaded(pcell, false))
                            ReconstructForms.AddReference(pcell, iformID, 0x10000);
                        apOldFormIDMap->Swap(FormIDMap);
                    }
                }
            }
        }
    }
    ReconstructForms.ReconstructForms(false);
    ReconstructForms.Clear();
    delete pOldChangesMap;
    pOldChangesMap = 0;
}
