// Functions of game/savegame/BGSSaveLoadGame in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <string.h>
#include "shared/BGSLoadFormData.h"
#include "ENUM_FORM_ID.h"
#include "types/BGSSaveLoadFile.h"
#include "types/BGSSaveLoadFormIDMap.h"
#include "types/BGSSaveLoadHistory.h"

// @f4 0x140cdb990  game/savegame/BGSSaveLoadGame.cpp:59
namespace ns_BGSSaveLoadGame_ctor {
// The game's heap.  src: PC_PDB_2019 (class name)
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
        }
        return MemoryManager_Instance_cbuffer;
    }
    // src: PC_PDB_2019 (bound names)
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
    void Deallocate(void* block, bool aligned);
protected:
    // src: PC_PDB_2019 (bound name)
    static void UpdateInitState(char* instance, unsigned int* state);
    // The singleton and its init state (2 when ready).  src: reasoned
    static MemoryManager MemoryManager_Instance_cbuffer;
    static unsigned int MemoryManager_Instance_uiinitFence;
};

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_ctor(void* allocator);
// A BSTArray on the heap.  src: PC_PDB_2019 (class name BSTArray)
struct SaveArray {
    SaveArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};
// A hash map with open chains in one block. Each map type has its own end mark.  src: modding community (Buffout 4
// PDB, name); layout src: reasoned
template <uint32_t* Sentinel>
struct BSTHashMap {
    BSTHashMap() : capacity(0), free(0), lastFree(0), sentinel(Sentinel), entries(0) {}
    uint64_t unknown00;
    uint32_t unknown08;
    uint32_t capacity;
    uint32_t free;
    uint32_t lastFree;
    uint32_t* sentinel;
    uint64_t unknown20;
    void* entries;
};
// The end marks of the save game's maps (0xDEADBEEF).  src: reasoned
extern uint32_t BSTScatterTableKernel_deadbeef_BSTScatterTableTraits_uint_BSPointerHandle_Actor;
extern uint32_t BSTScatterTableKernel_deadbeef;

// A shared, case-insensitive string.  src: PC_PDB_2019 (class name)
class BSFixedString {
public:
    // src: PC_PDB_2019 (bound name)
    BSFixedString();
    ~BSFixedString();
    const char* data;
};
// The save game's form ID maps.  src: PC_PDB_2019 (class name); size src: reasoned
class BGSSaveLoadFormIDMap {
public:
    // src: PC_PDB_2019 (bound name)
    BGSSaveLoadFormIDMap();
    ~BGSSaveLoadFormIDMap();
    void* data00;
    uint8_t pad08[0x60];
};
// The references a save game holds.  src: PC_PDB_2019 (class name); size src: reasoned
class BGSSaveLoadReferencesMap {
public:
    // src: PC_PDB_2019 (bound name)
    BGSSaveLoadReferencesMap();
    ~BGSSaveLoadReferencesMap();
    void* data00;
    uint8_t pad08[0x90];
};
// The forms to rebuild from every file.  src: PC_PDB_2019 (class name); size src: reasoned
class BGSReconstructFormsInAllFilesMap {
public:
    // src: PC_PDB_2019 (bound name)
    BGSReconstructFormsInAllFilesMap();
    ~BGSReconstructFormsInAllFilesMap();
    void* data00;
    uint8_t pad08[0x78];
};
// The queued sub-buffers of a save.  src: PC_PDB_2019 (class name); size src: reasoned
class BGSSaveLoadQueuedSubBufferMap {
public:
    // src: PC_PDB_2019 (bound name)
    BGSSaveLoadQueuedSubBufferMap();
    ~BGSSaveLoadQueuedSubBufferMap();
    void* data00;
    uint8_t pad08[0x88];
};
// The save game's history.  src: PC_PDB_2019 (class name); size src: reasoned
class BGSSaveLoadHistory {
public:
    // src: PC_PDB_2019 (bound name)
    BGSSaveLoadHistory();
    ~BGSSaveLoadHistory();
    void* data00;
    uint8_t pad08[0x10];
};
// The changed forms of a save game.  src: PC_PDB_2019 (class name)
class BGSSaveLoadChangesMap {
public:
    // src: PC_PDB_2019 (bound name)
    BGSSaveLoadChangesMap();
    ~BGSSaveLoadChangesMap();
    static void* operator new(size_t size) { return MemoryManager::GetSingleton().Allocate(size, 0, false); }
    static void operator delete(void* block) { MemoryManager::GetSingleton().Deallocate(block, false); }
    void* data00;
    uint8_t pad08[0x30];
};

// The files a save game was made with: full and small (light) files.  src: PC_PDB_2019 (class name); layout src:
// modding community (CommonLibF4)
struct TESFileCollection {
    SaveArray files;        // +00
    SaveArray smallFiles;   // +18
};

// A save game being written or read.  src: PC_PDB_2019 (class name and layout)
class BGSSaveLoadGame {
public:
    // src: PC_PDB_2019 (bound name)
    BGSSaveLoadGame();

    TESFileCollection SavedFiles;                                  // +000
    BGSSaveLoadFormIDMap WorldspaceFormIDMap;                      // +030
    BSTHashMap<&BSTScatterTableKernel_deadbeef_BSTScatterTableTraits_uint_BSPointerHandle_Actor> QueuedInitPackageLocationsActorMap; // +098  (uint32_t to an actor handle)
    SaveArray QueuedMoveToEditorLocationArray;                     // +0C8  (of reference handles)
    BGSSaveLoadReferencesMap ReferencesMap;                        // +0E0
    BSTHashMap<&BSTScatterTableKernel_deadbeef> ChangedFormIDMap;                   // +178  (uint32_t to uint32_t)
    BGSReconstructFormsInAllFilesMap ReconstructForms;             // +1A8
    BGSSaveLoadQueuedSubBufferMap QueuedSubBuffersMap;             // +228
    BGSSaveLoadFormIDMap FormIDMap;                                // +2B8
    BGSSaveLoadHistory History;                                    // +320
    SaveArray FormDataArray;                                       // +338  (of BGSLoadFormData pointers)
    BGSSaveLoadChangesMap* pChangesMap;                            // +350
    BGSSaveLoadChangesMap* pOldChangesMap;                         // +358
    uint32_t iGlobalFlags;                                         // +360
    uint8_t cCurrentMinorVersion;                                  // +364
    BSFixedString SavedGameVersion;                                // +368
};

// Builds an empty save game and its changed-forms map.
// src: PC_PDB_2019 0x140cdb990
BGSSaveLoadGame::BGSSaveLoadGame() : pOldChangesMap(0), iGlobalFlags(0), cCurrentMinorVersion(0xff)
{
    iGlobalFlags |= 1;
    pChangesMap = new BGSSaveLoadChangesMap;
}
}   // namespace ns_BGSSaveLoadGame_ctor

// @f4 0x140cde4f0  game/savegame/BGSSaveLoadGame.cpp:239
namespace ns_BGSSaveLoadGame_SaveGame {
extern __declspec(thread) uint32_t etMemContextS;

enum MEM_CONTEXT { MEM_CONTEXT_SAVELOAD = 0x58 };

class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT aeContext, bool abForce, const char* apFile, int aiLine)
    {
        ePrevious = (MEM_CONTEXT)etMemContextS;
        etMemContextS = aeContext;
    }
    ~AutoMemContext() { etMemContextS = ePrevious; }
    MEM_CONTEXT ePrevious;
};

class ScrapHeap;
class BSScrapArrayAllocator {
public:
    void Deallocate();

    ScrapHeap* pHeap;
    void* pBuffer;
    uint32_t uiBufferSize;
};

void BSTArrayBase_ctor(BSTArrayBase* apArray);
void BSTArrayBase_dtor(BSTArrayBase* apArray);
bool BSTArrayBase_InitialReserve(BSTArrayBase* apArray, const BSTArrayBase::IAllocatorFunctor& aFunctor, uint32_t auiCount, uint32_t auiItemSize);

template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    BSScrapArray(uint32_t auiCount)
    {
        pHeap = 0;
        pBuffer = 0;
        uiBufferSize = 0;
        BSTArrayBase_ctor(this);
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
        BSTArrayBase_InitialReserve(this, functor, auiCount, sizeof(T));
    }
    ~BSScrapArray()
    {
        if (pBuffer) {
            BSScrapArrayAllocator::Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }
    T& operator[](uint32_t auiIndex) { return ((T*)pBuffer)[auiIndex]; }
};

class TESForm;
class BGSSaveFormBuffer;

class BGSChangeFlags {
public:
    uint32_t uiFlags;
};

class BGSUnloadedFormBuffer {
public:
    void Save(BGSSaveLoadFile* apFile, uint32_t auiFormID, BGSChangeFlags aFlags);

    void* pBuffer;
};

class BGSFormChanges {
public:
    BGSFormChanges() { ChangeFlags.uiFlags = 0; UnloadedBuffer.pBuffer = 0; }

    BGSChangeFlags ChangeFlags;
    BGSUnloadedFormBuffer UnloadedBuffer;
};

class TESForm {
public:
    virtual void Unk00();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Unk05();
    virtual void Unk06();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange();
    virtual void RemoveChange();
    virtual void Unk0F();
    virtual bool FindInFileFast(BGSSaveFormBuffer* apBuffer);
    virtual void SaveGame(BGSSaveFormBuffer* apBuffer);

    static TESForm* GetFormByNumericID(uint32_t auiFormID);

    char pad008[0x12];
    uint8_t cFormType;
};


class BGSSaveGameBuffer {
public:
    virtual ~BGSSaveGameBuffer();

    char* pBuffer;
    uint32_t uiBufferSize;
    uint32_t uiBufferPosition;
};

#pragma pack(push, 1)
class BGSSaveLoadFormHeader {
public:
    uint8_t cRefID[3];
    BGSChangeFlags ChangeFlags;
    uint8_t FormInfo;
    uint8_t cVersion;
};
#pragma pack(pop)

class BGSSaveFormBuffer : public BGSSaveGameBuffer {
public:
    BGSSaveFormBuffer();

    void Save(BGSSaveLoadFile* apFile, bool abCompress);
    void SetHeader(uint32_t auiFormID, BGSChangeFlags aFlags, ENUM_FORM_ID aeFormType, uint8_t acVersion);

    BGSSaveLoadFormHeader Header;
    char pad023[5];
    TESForm* pForm;
    char pad030[8];
};


void SaveGameDataToFileFunction(BGSSaveLoadFile* apFile, void* apData, uint32_t auiSize);
void BGSSaveLoadFile_SeekSet(BGSSaveLoadFile* apFile, uint32_t auiPosition);
const char* GetBuildVersion();
void SaveGameStringToFile(BGSSaveLoadFile* apFile, const char* apString);
void SaveGameWarning(const char* apFormat, ...);

class BGSSaveLoadManager {
public:
    void GetFullFileName(const char* apFileName, char* apFullName);
    uint8_t GetMinorVersion();
    void GetVersionInfo(char* apBuffer, uint32_t auiSize);
};

extern BGSSaveLoadManager* pSaveLoadManager;

class BGSSaveLoadGlobalData {
public:
    static uint32_t SaveGlobalDataRange(BGSSaveLoadFile* apFile, uint32_t auiFirst, uint32_t auiLast);
};

enum INITIAL_DATA_TYPE {};

class BGSSaveLoadInitialData {
public:
    static INITIAL_DATA_TYPE SaveInitialData(BGSSaveFormBuffer* apBuffer, TESForm* apForm, BGSChangeFlags aFlags);
};



class Main {
public:
    static bool CheckForExit();
};

struct SaveForm {
    uint32_t uiChangeFlags;
    uint32_t uiFormID;
};

struct GatherSaveFormsFunctor {
    GatherSaveFormsFunctor(uint32_t auiCount) : SaveForms(auiCount) {}

    BSScrapArray<SaveForm> SaveForms;
};

int SortSaveForms(const SaveForm& aLeft, const SaveForm& aRight);
uint32_t ArrayPartitionRecursive_SaveForm(BSScrapArray<SaveForm>& aArray, int (*apCompare)(const SaveForm&, const SaveForm&), uint32_t auiLow, uint32_t auiHigh);
void ArrayQuickSortRecursive_SaveForm(BSScrapArray<SaveForm>& aArray, int (*apCompare)(const SaveForm&, const SaveForm&), uint32_t auiLow, uint32_t auiHigh);

class BGSSaveLoadChangesMap {
public:
    bool GetChanges(uint32_t auiFormID, BGSFormChanges& aChanges);
    void SetChangeFlags(uint32_t auiFormID, BGSChangeFlags aFlags);
    bool RemoveChanges(uint32_t auiFormID);
    bool RemoveChangeFlags(uint32_t auiFormID, BGSChangeFlags aFlags);

    uint32_t GetCount() const { return uiCapacity - uiFree; }

    void* pVtable;
    uint32_t uiPad08;
    uint32_t uiCapacity;
    uint32_t uiFree;
};

void BSTScatterTableBase_ForEachImpl_GatherSaveFormsFunctor(void* apTable, GatherSaveFormsFunctor& aFunctor);

struct SaveFileInfo {
    uint32_t uiFormIDArrayCountOffset;
    uint32_t uiUnknownTable3Offset;
    uint32_t uiGlobalDataTable1Offset;
    uint32_t uiGlobalDataTable2Offset;
    uint32_t uiChangedFormsOffset;
    uint32_t uiGlobalDataTable3Offset;
    uint32_t uiGlobalDataTable1Count;
    uint32_t uiGlobalDataTable2Count;
    uint32_t uiGlobalDataTable3Count;
    uint32_t uiChangedFormCount;
    uint32_t uiUnused[15];
};

class BGSSaveLoadGame {
protected:
    void SavePluginList(BGSSaveLoadFile* apFile);
    void SaveGame(BGSSaveLoadFile* apFile, bool aCompress);

public:
    char pad000[0x30];
    BGSSaveLoadFormIDMap WorldspaceFormIDMap;
    char pad098[0x220];
    BGSSaveLoadFormIDMap FormIDMap;
    BGSSaveLoadHistory History;
    char pad338[0x18];
    BGSSaveLoadChangesMap* pChangesMap;
    BGSSaveLoadChangesMap* pOldChangesMap;
    uint32_t iGlobalFlags;
};

void BGSSaveLoadGame::SaveGame(BGSSaveLoadFile* apFile, bool aCompress)
{
    AutoMemContext context(MEM_CONTEXT_SAVELOAD, false, 0, 0);
    iGlobalFlags |= 4;

    char psaveFileName[260];
    char pversionInfo[260];
    pSaveLoadManager->GetFullFileName(apFile->pSaveFileName, psaveFileName);
    pSaveLoadManager->GetVersionInfo(pversionInfo, 260);
    History.AddNote("***Saving game: %s (%s)", psaveFileName, pversionInfo);

    uint8_t cminorVersion = pSaveLoadManager->GetMinorVersion();
    SaveGameDataToFileFunction(apFile, &cminorVersion, 1);
    SaveGameStringToFile(apFile, GetBuildVersion());
    SavePluginList(apFile);

    uint32_t uiInfoPosition = apFile->GetFilePosition();
    SaveFileInfo formInfo;
    memset(&formInfo, 0, sizeof(formInfo));
    apFile->Write(&formInfo, sizeof(formInfo));

    formInfo.uiGlobalDataTable1Offset = apFile->GetFilePosition();
    formInfo.uiGlobalDataTable1Count = BGSSaveLoadGlobalData::SaveGlobalDataRange(apFile, 0, 12);
    formInfo.uiGlobalDataTable2Offset = apFile->GetFilePosition();
    formInfo.uiGlobalDataTable2Count = BGSSaveLoadGlobalData::SaveGlobalDataRange(apFile, 100, 118);
    formInfo.uiChangedFormsOffset = apFile->GetFilePosition();

    BGSSaveFormBuffer saveFormBuffer;
    GatherSaveFormsFunctor saveFormsFunctor(pChangesMap->GetCount());
    BSTScatterTableBase_ForEachImpl_GatherSaveFormsFunctor(&pChangesMap->uiPad08, saveFormsFunctor);

    BSScrapArray<SaveForm>& forms = saveFormsFunctor.SaveForms;
    if (forms.size > 1) {
        uint32_t uiLast = forms.size - 1;
        if (uiLast != 0) {
            uint32_t uiPivot = ArrayPartitionRecursive_SaveForm(forms, SortSaveForms, 0, uiLast);
            if (uiPivot != 0)
                ArrayQuickSortRecursive_SaveForm(forms, SortSaveForms, 0, uiPivot - 1);
            if (uiPivot < forms.size - 1)
                ArrayQuickSortRecursive_SaveForm(forms, SortSaveForms, uiPivot + 1, uiLast);
        }
    }

    for (uint32_t i = 0; i < forms.size; ++i) {
        Main::CheckForExit();
        uint32_t uiFormID = forms[i].uiFormID;
        BGSFormChanges changes;
        pChangesMap->GetChanges(uiFormID, changes);
        if (changes.UnloadedBuffer.pBuffer) {
            changes.UnloadedBuffer.Save(apFile, uiFormID, changes.ChangeFlags);
            ++formInfo.uiChangedFormCount;
        } else {
            TESForm* pForm = TESForm::GetFormByNumericID(uiFormID);
            if (pForm) {
                saveFormBuffer.uiBufferPosition = 0;
                ENUM_FORM_ID eFormType = (ENUM_FORM_ID)pForm->cFormType;
                saveFormBuffer.SetHeader(uiFormID, changes.ChangeFlags, eFormType, pSaveLoadManager->GetMinorVersion());
                saveFormBuffer.pForm = pForm;
                if (!pForm->FindInFileFast(&saveFormBuffer)) {
                    pChangesMap->RemoveChanges(uiFormID);
                } else {
                    uint32_t uiAdded = saveFormBuffer.Header.ChangeFlags.uiFlags & ~changes.ChangeFlags.uiFlags;
                    if (uiAdded) {
                        changes.ChangeFlags.uiFlags |= uiAdded;
                        pChangesMap->SetChangeFlags(uiFormID, changes.ChangeFlags);
                    }
                    BGSChangeFlags removed;
                    removed.uiFlags = changes.ChangeFlags.uiFlags & ~saveFormBuffer.Header.ChangeFlags.uiFlags;
                    if (removed.uiFlags && pChangesMap->RemoveChangeFlags(uiFormID, removed))
                        continue;
                    BGSSaveLoadInitialData::SaveInitialData(&saveFormBuffer, pForm, changes.ChangeFlags);
                    pForm->SaveGame(&saveFormBuffer);
                    saveFormBuffer.Save(apFile, aCompress);
                    ++formInfo.uiChangedFormCount;
                }
            } else {
                SaveGameWarning("Could not find form %08X with change flags %08X during BGSSaveLoadGame::SaveGame()", uiFormID, changes.ChangeFlags.uiFlags);
            }
        }
    }

    formInfo.uiGlobalDataTable3Offset = apFile->GetFilePosition();
    formInfo.uiGlobalDataTable3Count = BGSSaveLoadGlobalData::SaveGlobalDataRange(apFile, 1000, 1008);
    formInfo.uiFormIDArrayCountOffset = apFile->GetFilePosition();
    FormIDMap.Save(apFile);
    WorldspaceFormIDMap.Save(apFile);
    formInfo.uiUnknownTable3Offset = apFile->GetFilePosition();
    History.AddNote("---Finished saving game: %s", psaveFileName);
    History.Save(apFile);
    BGSSaveLoadFile_SeekSet(apFile, uiInfoPosition);
    apFile->Write(&formInfo, sizeof(formInfo));
    iGlobalFlags &= ~4;
}
}   // namespace ns_BGSSaveLoadGame_SaveGame
