// Functions of game/savegame/BGSSaveLoadManager in the original source (src: PDB 1.10.155).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTEventSink.h"
#include "BSFixedString.h"
#include <functional>
#include "types/BGSSaveLoadFileEntry.h"

// @f4 0x140cf14c0  game/savegame/BGSSaveLoadManager.cpp:3839
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
#define BSFIXEDSTRING_SPECIAL_MEMBERS

class BSSaveDataSystemUtility {
public:
    char systemState[0x250];
    unsigned activeOperation;
    static BSSaveDataSystemUtility& QInstance();
};


namespace SPECIALMenuEvent { struct NameChangedEvent; }
enum SaveLoadMessageType { AUTO_SAVE, QUICK_SAVE };

class BGSSaveLoadManager : public BSTEventSink<SPECIALMenuEvent::NameChangedEvent> {
public:
    char saveListState[0x38];
    unsigned uiQueuedTasks, SaveOperationDelayCounter;
    BGSSaveLoadFileEntry* pQueuedEntryToLoad;
    char saveNameState[0xe0 - 0x50];
    BSFixedString SavefileNameToDelete;
    char AutosaveFileNames[0x30];
    BSFixedString QuicksaveFileName, ExitsaveFileName;
    enum SAVEFILE_CATEGORY { EXIT_SAVE = 3 };
    void Autosave();
    void Quicksave();
    void GenerateSaveFileName(char* apSaveFileName, bool abDisplayOnly, SAVEFILE_CATEGORY aSaveCategory);
    bool SaveGame(const char* apFileName, int aiDeviceID, unsigned auiOutputStats, bool abCompress);
    void BufferSceneScreenShot();
protected:
    void SendSaveLoadMessageEvent(SaveLoadMessageType aeSaveLoadMessageType);
public:
    bool LoadMostRecentSaveGame();
    bool Quickload();
    bool ExecuteLoadGameFromSystemUtilityData(bool abIgnoreMissingContent);
    void UpdateQueuedTasks();
private:
    __forceinline void SaveOnExit() {
        char pexitfilename[260];
        GenerateSaveFileName(pexitfilename, false, EXIT_SAVE);
        struct { BSFixedString* p; BSFixedString& get() const { return *p; } } current = { &ExitsaveFileName };
        SavefileNameToDelete = current.get();
        SaveGame(pexitfilename, -1, 0, false);
        current.get() = BSFixedString(pexitfilename);
    }
};

class Main {
public:
    char runtimeState[0x25];
    bool quitToMainMenu;
    void RequestQuitGame();
    static void ProcessWindowsMessages();
};

namespace BSJobs {
class JobList {
public:
    void AddJob(void (*aFunction)(void*), void* apData, const char* apName);
    void Submit(JobList* apWaitForJobList, bool abSingleThreaded);
    bool TryWait();
};
}
namespace LoadGameJob {
    void JobFn(void*);
    struct Data {
        BGSSaveLoadManager* manager;
        const char* filename;
        int deviceID;
        unsigned outputStats;
        bool checkForMods, ignoreMissingContent, succeeded;
    };
}
// This call passes only the utility instance. No callback argument is set.
extern bool BSSaveDataSystemUtility_GetCanSave(BSSaveDataSystemUtility*);
extern void BSJobs_JobList_Reset(BSJobs::JobList*);  // Reset the completed job list.
extern Main* appMain;
extern bool TES_bLoadingMenuOpen, Main_bGameSystemsShouldUpdate;
extern BGSSaveLoadManager* pSaveLoadManager;
extern char pLoadGameMissingContentFileName[260];
extern int iLoadGameMissingContentDeviceID;
extern unsigned uiLoadGameMissingContentOutputStats;
extern BSJobs::JobList LoadGameJob_JList;

static __forceinline void runLoadJob(bool ignoreMissingContent)
{
    LoadGameJob::Data job;
    job.manager = pSaveLoadManager;
    job.filename = pLoadGameMissingContentFileName;
    job.deviceID = iLoadGameMissingContentDeviceID;
    job.outputStats = uiLoadGameMissingContentOutputStats;
    job.checkForMods = false;
    job.ignoreMissingContent = ignoreMissingContent;
    job.succeeded = false;
    LoadGameJob_JList.AddJob(LoadGameJob::JobFn, &job, 0);
    LoadGameJob_JList.Submit(0, false);
    while (!LoadGameJob_JList.TryWait())
        Main::ProcessWindowsMessages();
    BSJobs_JobList_Reset(&LoadGameJob_JList);
}

// src: PC_PDB_2019 0x140cf14c0
void BGSSaveLoadManager::UpdateQueuedTasks()
{
    if (!uiQueuedTasks || TES_bLoadingMenuOpen ||
        BSSaveDataSystemUtility::QInstance().activeOperation ||
        !BSSaveDataSystemUtility_GetCanSave(&BSSaveDataSystemUtility::QInstance()))
        return;
    if (SaveOperationDelayCounter) {
        --SaveOperationDelayCounter;
        return;
    }

    bool clearTasks = true;
    if (uiQueuedTasks & 0x200)
        Autosave();
    if (uiQueuedTasks & 0x400)
        Quicksave();
    if (uiQueuedTasks & 0x4000) {
        SaveOnExit();
        appMain->quitToMainMenu = true;
    }
    if (uiQueuedTasks & 0x10000) {
        SaveOnExit();
        appMain->RequestQuitGame();
    }
    if (uiQueuedTasks & 1) {
        BufferSceneScreenShot();
        SaveOperationDelayCounter = 2;
        SendSaveLoadMessageEvent(AUTO_SAVE);
        uiQueuedTasks = 0x200;
        clearTasks = false;
    }
    if (uiQueuedTasks & 2)
        SaveGame(0, -1, 0, true);
    if ((uiQueuedTasks & 4) && !LoadMostRecentSaveGame()) {
        Main_bGameSystemsShouldUpdate = false;
        appMain->quitToMainMenu = true;
    }
    if (uiQueuedTasks & 8) {
        if (uiQueuedTasks & 0x2000)
            BufferSceneScreenShot();
        SaveOperationDelayCounter = 2;
        SendSaveLoadMessageEvent(QUICK_SAVE);
        uiQueuedTasks = 0x400;
        clearTasks = false;
    }
    if (uiQueuedTasks & 0x10)
        Quickload();
    if ((uiQueuedTasks & 0x40) && pQueuedEntryToLoad) {
        pQueuedEntryToLoad->LoadGame();
        pQueuedEntryToLoad = 0;
    }
    if (uiQueuedTasks & 0x80)
        ExecuteLoadGameFromSystemUtilityData(false);
    if (uiQueuedTasks & 0x8000)
        runLoadJob(false);
    if (uiQueuedTasks & 0x100)
        runLoadJob(true);

    if (clearTasks)
        uiQueuedTasks = 0;
}
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
