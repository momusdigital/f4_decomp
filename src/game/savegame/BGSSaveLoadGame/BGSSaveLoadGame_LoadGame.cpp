#define BSTARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "MemoryManager.h"
#include "TESForm.h"
#include "TESObjectREFR.h"
#include "Actor.h"
#include "NiPointer.h"
#include "BSFixedString.h"
#include <new>
#include <string.h>
#include "types/ScrapHeap.h"
#include "types/BGSSaveLoadFormInfo.h"
#include "types/TESFileCollection.h"
#include "types/ShadowSceneNode.h"
#include "types/TaskQueueInterface.h"

template <class T> class BSScrapArray;

class PlayerCharacter : public Actor {};
class TESBoundObject : public TESForm {};

// Q14: the engine's global allocation operators, routed to the memory manager.
inline void* operator new(size_t uiSize) { return MemoryManager::Instance().Allocate(uiSize, 0, false); }
inline void operator delete(void* pMemory) { MemoryManager::Instance().Deallocate(pMemory, false); }

// Q14: stand-ins for the engine array's inline members this file uses (clear, clear and exact reserve, add).
template <class T, class Allocator>
inline void ArrayClear(BSTArray<T, Allocator>& arArray)
{
	if (arArray.data)
		arArray.size = 0;
}

template <class T, class Allocator>
inline void ArrayReserveExact(BSTArray<T, Allocator>& arArray, unsigned int auiCount)
{
	ArrayClear(arArray);
	arArray.SetAllocSize(BSTArrayAllocatorFunctor<Allocator>(&arArray), arArray.capacity, auiCount, sizeof(T));
}

template <class T, class Allocator>
inline void ArrayAdd(BSTArray<T, Allocator>& arArray, const T& arItem)
{
	unsigned int uiIndex = arArray.AddUninitialized(BSTArrayAllocatorFunctor<Allocator>(&arArray), arArray.capacity, sizeof(T));
	if (uiIndex != (unsigned int)-1)
		new (&static_cast<T*>(arArray.data)[uiIndex]) T(arItem);
}


class BSFile;
class BGSSaveLoadFile {
public:
	unsigned __int64 Read(void* apBuffer, unsigned __int64 auiSize);
	unsigned int GetFilePosition();
	const char* GetSaveFileName() { return pSaveFileName; }

	char pSaveFileName[260];
	BSFile* pFile;
	unsigned int iSimulatedFileSize;
	unsigned int iSimulatedFilePosition;
};

class BGSChangeFlags {
public:
	BGSChangeFlags() {}
	static BGSChangeFlags GetUnrevertibleChanges(BGSChangeFlags aOldChanges, BGSChangeFlags aNewChanges, unsigned int auiFormType, bool abRevertOnly);

	unsigned int iFlags;
};


class BGSLoadFormData {
public:
	BGSLoadFormData();
	void LoadHeader(BGSSaveLoadFile* apFile);
	void SkipData(BGSSaveLoadFile* apFile, unsigned int auiSize);
	TESForm* GetForm();

	unsigned int iFormID;
	unsigned int uiDataSize;
	unsigned int uiUncompressedSize;
	TESForm* pForm;
	BGSChangeFlags iChangeFlags;
	BGSChangeFlags iOldChangeFlags;
	unsigned short usFlags;
	BGSSaveLoadFormInfo FormInfo;
	unsigned char cVersion;
};

class BGSLoadGameBuffer {
public:
	BGSLoadGameBuffer();
	virtual ~BGSLoadGameBuffer();

	void* pBuffer;
	ScrapHeap* pScrapHeap;
	unsigned int uiAllocSize;
	unsigned int unk1c;
	unsigned int iBufferSize;
	unsigned int iBufferPosition;
};

class BGSLoadFormBuffer : public BGSLoadGameBuffer, public BGSLoadFormData {
public:
	void LoadDataFromFile(BGSSaveLoadFile* apFile);
};

class BGSUnloadedFormBuffer {
public:
	BGSUnloadedFormBuffer() : pBuffer(0) {}
	void Load(BGSSaveLoadFile* apFile);
	bool CheckBuffer() const;

	void* pBuffer;
};

class BGSFormChanges {
public:
	BGSChangeFlags iChangeFlags;
	BGSUnloadedFormBuffer UnloadedFormBuffer;
};

namespace BSCRC32 {
	void GenerateCRC(unsigned int& aruiCRC, unsigned int auiKey, unsigned int auiSeed);
}

struct FormChangeEntry {
	unsigned int uiKey;
	BGSFormChanges Value;
	FormChangeEntry* pNext;
};

class BGSSaveLoadChangesMap {
public:
	BGSSaveLoadChangesMap();
	BGSChangeFlags GetChangeFlags(unsigned int auiFormID) const;
	bool RemoveChanges(unsigned int auiFormID);
	void SetChangeFlags(unsigned int auiFormID, BGSChangeFlags aFlags);
	void SetChanges(unsigned int auiFormID, const BGSFormChanges& arChanges);

	uint64_t unk00;
	unsigned int unk08;
	unsigned int uiSize;
	unsigned int uiFree;
	unsigned int uiLastFree;
	FormChangeEntry* pTerminator;
	uint64_t unk20;
	FormChangeEntry* pTable;
	uint64_t unk30;
};

class BGSSaveLoadHistory {
public:
	BGSSaveLoadHistory();
	~BGSSaveLoadHistory();
	void Clear(bool abClearNotes);
	void AddNote(const char* apFormat, ...);
	void Load(BGSSaveLoadFile* apFile);
	void AddHistory(BGSSaveLoadHistory* apHistory);
	void Swap(BGSSaveLoadHistory& arOther);

	BSTArray<char*, BSTArrayHeapAllocator> Notes;
};

class BGSSaveLoadFormIDMap {
public:
	BGSSaveLoadFormIDMap();
	~BGSSaveLoadFormIDMap();
	void ClearMaps(bool abClearMaps);
	void Load(BGSSaveLoadFile* apFile);
	void Swap(BGSSaveLoadFormIDMap& arOther);

	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t FormIDToIndexMap_pTerminator;
	uint64_t unk20;
	uint64_t FormIDToIndexMap_pTable;
	uint64_t unk30;
	uint64_t unk38;
	uint64_t unk40;
	uint64_t IndexToFormIDMap_pTerminator;
	uint64_t unk50;
	uint64_t IndexToFormIDMap_pTable;
	uint64_t unk60;
};

// Stand-in: a hash map's 48 bytes.
struct HashMapStandIn {
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	uint64_t unk20;
	uint64_t unk28;
};

class BGSSaveLoadReferencesMap {
public:
	void Clear();
	bool RemoveMovedReference(unsigned int auiFormID);

	HashMapStandIn MovedReferences;
	HashMapStandIn CreatedReferences;
	HashMapStandIn unk60;
	uint64_t unk90;
};

class BGSConstructFormsInAllFilesMap {
public:
	void AddForm(TESForm* apForm, unsigned int auiFormID);

	HashMapStandIn unk00;
	HashMapStandIn unk30;
	uint64_t unk60;
	uint64_t unk68;
	uint64_t unk70;
	uint64_t unk78;
};

class BGSReconstructFormsInAllFilesMap : public BGSConstructFormsInAllFilesMap {};

class BGSSaveLoadQueuedSubBufferMap {
public:
	HashMapStandIn unk00;
	HashMapStandIn unk30;
	HashMapStandIn unk60;
};


class TES {
public:
	void SetMenuLoadThreadPrefs(bool abPrefs);
};

class TESDataHandler {
public:
	bool IsFormIDCreated(unsigned int auiFormID);

	char unk0000[0x1008];   // the form tables before the flags; the layout is not in a shared header yet
	bool bMasterSave;
	bool bBlockSave;
	bool bSaveLoadGame;
	bool bAutoSaving;
	bool bExportingPlugin;
	bool bClearingData;
	bool bHasDesiredFiles;
	bool bCheckingModels;
	bool bLoadingFiles;
	bool bDontRemoveIDs;
};

class BGSSaveLoadManager {
public:
	void GetFullFileName(const char* apFileName, char* apFullName);
	void GetVersionInfo(char* apVersionInfo, unsigned int auiSize);
protected:
	void StartLoadGame();
	friend class BGSSaveLoadGame;
};

class IOManager {
public:
	void Pause();
};



namespace BSPrecomputedVisibility {
	class MultiCellVisibilityData {
	public:
		void Update(bool abUpdate);
	};
}

class BGSSaveLoadGlobalData {
public:
	static void RevertGlobalData(bool abRevert);
	static void LoadGlobalData(BGSSaveLoadFile* apFile, unsigned int auiCount);
	static void InitGlobalDataRange(unsigned int auiFirst, unsigned int auiLast);
	static void FinishLoadGlobalDataRange(unsigned int auiFirst, unsigned int auiLast);
};

enum INITIAL_DATA_TYPE {};

class BGSSaveLoadInitialData {
public:
	static INITIAL_DATA_TYPE LoadInitialData(BGSLoadFormBuffer* apBuffer, TESForm* apForm, BGSChangeFlags aChangeFlags);
};

// The save file's location table.
struct SaveGameFormInfo {
	unsigned int uiFormIDArrayOffset;
	unsigned int uiUnknownTableOffset;
	unsigned int uiGlobalDataTable1Offset;
	unsigned int uiGlobalDataTable2Offset;
	unsigned int uiChangeFormsOffset;
	unsigned int uiGlobalDataTable3Offset;
	unsigned int uiGlobalDataTable1Count;
	unsigned int uiGlobalDataTable2Count;
	unsigned int uiGlobalDataTable3Count;
	unsigned int uiChangeFormCount;
	unsigned int uiSecondaryDataSize;
	unsigned int uiUnused00;
	unsigned int uiUnused01;
	unsigned int uiUnused02;
	unsigned int uiUnused03;
	unsigned int uiUnused04;
	unsigned int uiUnused05;
	unsigned int uiUnused06;
	unsigned int uiUnused07;
	unsigned int uiUnused08;
	unsigned int uiUnused09;
	unsigned int uiUnused10;
	unsigned int uiUnused11;
	unsigned int uiUnused12;
	unsigned int uiUnused13;
};

struct FormTypeNameEntry {
	void* pUnknown;
	const char* pName;
	void* pSignature;
};

enum MEM_CONTEXT {
	MC_SAVE_GAME = 0x58
};

extern __declspec(thread) uint32_t etMemContextS;
extern __declspec(thread) uint32_t BGSSaveLoadGame_iThreadSpecificFlags;

// Q14: stand-in scope object for the thread's memory context.
class AutoMemContext {
public:
	AutoMemContext(MEM_CONTEXT aeMemContext, bool abOverridable)
	{
		iOldMemContext = static_cast<MEM_CONTEXT>(etMemContextS);
		if (abOverridable)
			etMemContextS = static_cast<uint32_t>(aeMemContext);
	}
	~AutoMemContext() { etMemContextS = static_cast<uint32_t>(iOldMemContext); }

	MEM_CONTEXT iOldMemContext;
};

class BGSSaveLoadGame {
public:
	void ClearForm(TESForm* apForm);
	void DeleteForm(TESForm* apForm);
	void RevertCurrentChanges(BGSSaveLoadChangesMap* apChangesMap, BGSSaveLoadFormIDMap* apFormIDMap);
	void InitForms(bool abInitForms);

	TESFileCollection SavedFiles;
	BGSSaveLoadFormIDMap WorldspaceFormIDMap;
	HashMapStandIn QueuedInitPackageLocationsActorMap;
	BSTArray<unsigned int, BSTArrayHeapAllocator> QueuedMoveToEditorLocationArray;
	BGSSaveLoadReferencesMap ReferencesMap;
	HashMapStandIn ChangedFormIDMap;
	BGSReconstructFormsInAllFilesMap ReconstructForms;
	BGSSaveLoadQueuedSubBufferMap QueuedSubBuffersMap;
	BGSSaveLoadFormIDMap FormIDMap;
	BGSSaveLoadHistory History;
	BSTArray<BGSLoadFormData*, BSTArrayHeapAllocator> FormDataArray;
	BGSSaveLoadChangesMap* pChangesMap;
	BGSSaveLoadChangesMap* pOldChangesMap;
	unsigned int iGlobalFlags;
	unsigned char cCurrentMinorVersion;
	BSFixedString SavedGameVersion;

protected:
	bool LoadGame(BGSSaveLoadFile* apFile, bool abIgnoreMissingContent, BSScrapArray<BSFixedString>& arMissingFilesA);
	bool LoadPluginList(BGSSaveLoadFile* apFile, BSScrapArray<BSFixedString>& arMissingFilesA);
	unsigned int CheckInitialData(BGSSaveLoadFile* apFile, BGSLoadFormData* apFormData, BGSSaveLoadFormIDMap* apFormIDMap);
	bool HandleUnrevertibleChanges(TESForm*& arpForm, BGSChangeFlags aUnrevertibleChanges, bool abRemoveChanges);
	void PerformQueuedInitPackageLocations();
	void QueueInitPackageLocations(Actor* apActor);

	// Q14: stand-in setter for the thread's loading-save-data flag.
	static void SetLoadingSaveData(bool abLoading)
	{
		if (abLoading)
			BGSSaveLoadGame_iThreadSpecificFlags |= 8;
		else
			BGSSaveLoadGame_iThreadSpecificFlags &= ~8u;
	}
};

extern TES* tes_2;
extern BGSSaveLoadManager* pSaveLoadManager;
extern IOManager* pIOManager_2;
extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;
extern ShadowSceneNode* BSShaderManager_St;
extern TaskQueueInterface* TaskQueueInterface_pInstance;
extern BSPrecomputedVisibility::MultiCellVisibilityData* BSTSingletonSDMBase_pinstanceS_MultiCellVisibilityData;
extern BSFixedString UnknownGameVersionC;
extern const char str_Loading_game_s_s[];
extern const char str_Form_s_08X_was_saved_with_form_type_s_bu[];
extern const char str_Finished_loading_game_s[];
extern const char str_empty[];
extern FormTypeNameEntry formEnumString[];
extern NiPointer<PlayerCharacter> pPlayer;
extern const char str_Reference_s_08X_with_type_s_and_with_cha[];
bool TESObjectREFR_GetRefPersists(TESObjectREFR* apRef);
bool TESObjectREFR_MoveToEditorLocation(TESObjectREFR* apRef, TESForm* apForm, bool abFlag);   // TESObjectREFR::MoveToEditorLocation
const char* TESObjectREFR_GetBaseFullName(const TESObjectREFR* apRef);   // TESObjectREFR::GetBaseFullName

bool LoadGameStringFromFile(BGSSaveLoadFile* apFile, BSFixedString& arString);
void SaveGameWarning(const char* apFormat, ...);
TESForm* TESForm_GetFormByNumericID(unsigned int auiFormID);
unsigned __int64 LoadGameDataFromFileFunction(BGSSaveLoadFile* apFile, void* apData, unsigned __int64 auiSize);
void BGSSaveLoadFile_SeekSet(BGSSaveLoadFile* apFile, int aiPosition);
void BGSSaveLoadFile_SeekCurrent(BGSSaveLoadFile* apFile, int aiOffset);

// @f4-second-body 0x140ce0020
// src: PC_PDB_2019 0x140ce0020
bool BGSSaveLoadGame::HandleUnrevertibleChanges(TESForm*& arpForm, BGSChangeFlags aUnrevertibleChanges, bool abRemoveChanges)
{
	if (arpForm == pPlayer)
		return true;
	TESObjectREFR* pref = arpForm->IsReference();
	if (pref && (aUnrevertibleChanges.iFlags & 0xe))
	{
		if (BSTSingletonSDMBase_pinstanceS_TESDataHandler->IsFormIDCreated(arpForm->iFormID) || TESObjectREFR_MoveToEditorLocation(pref, 0, false))
		{
			aUnrevertibleChanges.iFlags &= ~0xeu;
			Actor* pactor = pref->cFormType == 0x41 ? static_cast<Actor*>(pref) : 0;
			if (aUnrevertibleChanges.iFlags == 0 && pactor != 0)
				QueueInitPackageLocations(pactor);
		}
		else if (abRemoveChanges && !TESObjectREFR_GetRefPersists(pref))
		{
			DeleteForm(pref);
			arpForm = 0;
		}
		else
		{
			SaveGameWarning(str_Reference_s_08X_with_type_s_and_with_cha, pref->GetFormEditorIDLength() ? pref->GetFormEditorID() : TESObjectREFR_GetBaseFullName(pref), pref->iFormID,
				formEnumString[pref->data.pObjectReference->cFormType].pName, aUnrevertibleChanges.iFlags);
		}
	}
	if (!aUnrevertibleChanges.iFlags)
		return true;
	return false;
}

// src: PC_PDB_2019 0x140cde9f0
bool BGSSaveLoadGame::LoadGame(BGSSaveLoadFile* apFile, bool abIgnoreMissingContent, BSScrapArray<BSFixedString>& arMissingFilesA)
{
	bool bResult = true;

	tes_2->SetMenuLoadThreadPrefs(true);
	AutoMemContext memContext(MC_SAVE_GAME, true);
	BGSSaveLoadHistory oldHistory;
	char psaveFileName[260];
	char pversionInfo[260];
	History.Swap(oldHistory);

	pSaveLoadManager->GetFullFileName(apFile->GetSaveFileName(), psaveFileName);
	pSaveLoadManager->GetVersionInfo(pversionInfo, 0x104);
	History.AddNote(str_Loading_game_s_s, psaveFileName, pversionInfo);

	LoadGameDataFromFileFunction(apFile, &cCurrentMinorVersion, 1);
	LoadGameStringFromFile(apFile, SavedGameVersion);

	if (!LoadPluginList(apFile, arMissingFilesA) && !abIgnoreMissingContent)
	{
		History.Swap(oldHistory);
		cCurrentMinorVersion = 0xff;
		bResult = false;
	}
	else
	{
		oldHistory.Clear(true);
		pSaveLoadManager->StartLoadGame();
		pIOManager_2->Pause();
		ReferencesMap.Clear();
		iGlobalFlags |= 2;
		SetLoadingSaveData(true);

		SaveGameFormInfo formInfo;
		memset(&formInfo, 0, sizeof(formInfo));
		apFile->Read(&formInfo, sizeof(formInfo));
		unsigned int uiFilePosition = apFile->GetFilePosition();
		BGSSaveLoadFile_SeekSet(apFile, formInfo.uiFormIDArrayOffset);

		BGSSaveLoadFormIDMap oldFormIDMap;
		oldFormIDMap.Swap(FormIDMap);
		FormIDMap.Load(apFile);
		WorldspaceFormIDMap.Load(apFile);

		BGSSaveLoadHistory tempHistory;
		History.Swap(tempHistory);
		History.Load(apFile);
		History.AddHistory(&tempHistory);
		tempHistory.Clear(true);

		BGSSaveLoadFile_SeekSet(apFile, uiFilePosition);

		pOldChangesMap = pChangesMap;
		BGSSaveLoadChangesMap* pchangesMap = static_cast<BGSSaveLoadChangesMap*>(MemoryManager::Instance().Allocate(sizeof(BGSSaveLoadChangesMap), 0, false));
		if (pchangesMap)
			pchangesMap = new (pchangesMap) BGSSaveLoadChangesMap;
		pChangesMap = pchangesMap;

		BGSSaveLoadGlobalData::RevertGlobalData(false);
		BSTSingletonSDMBase_pinstanceS_TESDataHandler->bDontRemoveIDs = true;
		BGSSaveLoadGlobalData::LoadGlobalData(apFile, formInfo.uiGlobalDataTable1Count);
		BGSSaveLoadFile_SeekSet(apFile, formInfo.uiChangeFormsOffset);

		BGSSaveLoadChangesMap* pnewChangesMap = pChangesMap;
		pChangesMap = pOldChangesMap;
		pOldChangesMap = 0;

		ArrayReserveExact(FormDataArray, formInfo.uiChangeFormCount);
		iGlobalFlags |= 1;

		BGSLoadFormBuffer lfb;
		for (unsigned int i = 0; i < formInfo.uiChangeFormCount; ++i)
		{
			BGSLoadFormData* pformData = static_cast<BGSLoadFormData*>(MemoryManager::Instance().Allocate(sizeof(BGSLoadFormData), 0, false));
			pformData = pformData ? new (pformData) BGSLoadFormData : 0;
			pformData->LoadHeader(apFile);
			ENUM_FORM_ID eFormType = pformData->FormInfo.GetFormType();
			unsigned int uiFormID = pformData->iFormID;
			bool bSkip;   // Q14: set on both paths, tested after the change removal
			if (uiFormID)
			{
				BGSChangeFlags savedFlags = pformData->iChangeFlags;
				BGSChangeFlags ioldChangeFlags = pChangesMap->GetChangeFlags(uiFormID);
				BGSChangeFlags inewChangeFlags = pnewChangesMap->GetChangeFlags(uiFormID);
				if (inewChangeFlags.iFlags)
				{
					ioldChangeFlags.iFlags |= inewChangeFlags.iFlags;
					pnewChangesMap->RemoveChanges(uiFormID);
				}
				pnewChangesMap->SetChangeFlags(uiFormID, savedFlags);
				pformData->iOldChangeFlags = ioldChangeFlags;
				pformData->pForm = TESForm_GetFormByNumericID(uiFormID);
				pformData->SkipData(apFile, CheckInitialData(apFile, pformData, &oldFormIDMap));
				TESForm* pform = pformData->GetForm();
				ioldChangeFlags = pformData->iOldChangeFlags;
				bSkip = false;
				if (pform)
				{
					if (pform->cFormType != eFormType)
					{
						if (BSTSingletonSDMBase_pinstanceS_TESDataHandler->IsFormIDCreated(uiFormID))
						{
							pform->iFormFlags &= ~0x200000u;
							ClearForm(pform);
							pformData->pForm = 0;
							pformData->iOldChangeFlags.iFlags = 0;
						}
						else
						{
							const char* pcurrentTypeName = formEnumString[pform->cFormType].pName;
							const char* psavedTypeName = eFormType < 0x9f ? formEnumString[eFormType].pName : str_empty;
							SaveGameWarning(str_Form_s_08X_was_saved_with_form_type_s_bu, pform->GetFormEditorID(), uiFormID, psavedTypeName, pcurrentTypeName);
							bSkip = true;
							pformData->usFlags |= 1;
						}
					}
					else
					{
						static_cast<BGSLoadFormData&>(lfb) = *pformData;
						lfb.iBufferPosition = 0;
						pform->Revert(&lfb);
						BGSChangeFlags iunrevertibleChanges = BGSChangeFlags::GetUnrevertibleChanges(ioldChangeFlags, savedFlags, eFormType, true);
						if (iunrevertibleChanges.iFlags && !HandleUnrevertibleChanges(pform, iunrevertibleChanges, false))
						{
							ReconstructForms.AddForm(pform, 0);
							pformData->usFlags |= 8;
						}
					}
				}
				if (!bSkip)
					pChangesMap->RemoveChanges(uiFormID);
			}
			else
			{
				pformData->SkipData(apFile, 0);
				pformData->usFlags |= 1;
			}
			ArrayAdd(FormDataArray, pformData);
		}

		RevertCurrentChanges(pnewChangesMap, &oldFormIDMap);
		oldFormIDMap.ClearMaps(true);
		BSShaderManager_St->ProcessQueuedRemovals();
		TaskQueueInterface_pInstance->ForceFlushQueues();
		BGSSaveLoadFile_SeekSet(apFile, formInfo.uiGlobalDataTable2Offset);
		BGSSaveLoadGlobalData::LoadGlobalData(apFile, formInfo.uiGlobalDataTable2Count);
		BSTSingletonSDMBase_pinstanceS_TESDataHandler->bDontRemoveIDs = false;
		PerformQueuedInitPackageLocations();

		for (unsigned int i = 0; i < FormDataArray.size; ++i)
		{
			BGSLoadFormData* pformData = static_cast<BGSLoadFormData**>(FormDataArray.data)[i];
			if (pformData->usFlags & 1)
			{
				pChangesMap->RemoveChanges(pformData->iFormID);
				pformData->LoadHeader(apFile);
				pformData->SkipData(apFile, 0);
				delete pformData;
				static_cast<BGSLoadFormData**>(FormDataArray.data)[i] = 0;
				continue;
			}
			unsigned int uiFormID = pformData->iFormID;
			TESForm* pform = pformData->GetForm();
			if (pform)
			{
				pformData->LoadHeader(apFile);
				ENUM_FORM_ID eFormType = pformData->FormInfo.GetFormType();
				if (pform->cFormType != eFormType)
				{
					const char* pcurrentTypeName = formEnumString[pform->cFormType].pName;
					const char* psavedTypeName = eFormType < 0x9f ? formEnumString[eFormType].pName : str_empty;
					SaveGameWarning(str_Form_s_08X_was_saved_with_form_type_s_bu, pform->GetFormEditorID(), uiFormID, psavedTypeName, pcurrentTypeName);
					pChangesMap->RemoveChanges(pformData->iFormID);
					pformData->SkipData(apFile, 0);
					delete pformData;
					static_cast<BGSLoadFormData**>(FormDataArray.data)[i] = 0;
				}
				else
				{
					static_cast<BGSLoadFormData&>(lfb) = *pformData;
					lfb.iBufferPosition = 0;
					lfb.LoadDataFromFile(apFile);
					BGSSaveLoadInitialData::LoadInitialData(&lfb, pform, pformData->iChangeFlags);
					if (lfb.GetForm())
					{
						pform->iFormFlags |= 0x200000u;
						pform->LoadGame(&lfb);
					}
					else
					{
						pformData->pForm = 0;
					}
				}
			}
			else
			{
				BGSUnloadedFormBuffer unloadedFormBuffer;
				unloadedFormBuffer.Load(apFile);
				if (!unloadedFormBuffer.CheckBuffer())
				{
					BGSSaveLoadChangesMap* pchanges = pChangesMap;
					unsigned int uiCRC;
					BSCRC32::GenerateCRC(uiCRC, uiFormID, 0);
					if (pchanges->pTable)
					{
						FormChangeEntry* pentry = &pchanges->pTable[(pchanges->uiSize - 1) & uiCRC];
						if (pentry->pNext)
						{
							FormChangeEntry* pprevious = 0;
							do
							{
								if (pentry->uiKey == uiFormID)
								{
									FormChangeEntry* pnext = pentry->pNext;
									FormChangeEntry* pend = pchanges->pTerminator;
									if (pnext == pend)
									{
										if (pprevious)
											pprevious->pNext = pend;
										pentry->pNext = 0;
									}
									else
									{
										pentry->pNext = 0;
										memcpy_s(pentry, sizeof(*pentry), pnext, sizeof(*pnext));
										pnext->pNext = 0;
									}
									++pchanges->uiFree;
									break;
								}
								pprevious = pentry;
								pentry = pentry->pNext;
							} while (pentry != pchanges->pTerminator);
						}
					}
					ReferencesMap.RemoveMovedReference(uiFormID);
					delete pformData;
					static_cast<BGSLoadFormData**>(FormDataArray.data)[i] = 0;
					operator delete(unloadedFormBuffer.pBuffer);   // Q14: the buffer is read before the manager's set-up check
				}
				else
				{
					BGSFormChanges formChanges;
					formChanges.iChangeFlags = pformData->iChangeFlags;
					formChanges.UnloadedFormBuffer = unloadedFormBuffer;
					pChangesMap->SetChanges(uiFormID, formChanges);
				}
			}
		}

		lfb.pScrapHeap->Deallocate(lfb.pBuffer);
		lfb.pBuffer = 0;
		lfb.pScrapHeap = 0;
		lfb.uiAllocSize = 0;
		lfb.iBufferSize = 0;
		lfb.iBufferPosition = 0;
		BGSSaveLoadFile_SeekCurrent(apFile, formInfo.uiSecondaryDataSize);
		BGSSaveLoadGlobalData::InitGlobalDataRange(0, 0xc);
		BGSSaveLoadGlobalData::InitGlobalDataRange(0x64, 0x76);
		InitForms(true);
		BGSSaveLoadGlobalData::FinishLoadGlobalDataRange(0, 0xc);
		BGSSaveLoadGlobalData::FinishLoadGlobalDataRange(0x64, 0x76);
		BGSSaveLoadGlobalData::LoadGlobalData(apFile, formInfo.uiGlobalDataTable3Count);
		BGSSaveLoadGlobalData::FinishLoadGlobalDataRange(0x3e8, 0x3f0);

		cCurrentMinorVersion = 0xff;
		SavedGameVersion = UnknownGameVersionC;
		History.AddNote(str_Finished_loading_game_s, psaveFileName);
		iGlobalFlags &= ~1u;
		SetLoadingSaveData(false);
		iGlobalFlags &= ~2u;
		BSTSingletonSDMBase_pinstanceS_MultiCellVisibilityData->Update(true);
	}

	tes_2->SetMenuLoadThreadPrefs(false);
	return bResult;
}
