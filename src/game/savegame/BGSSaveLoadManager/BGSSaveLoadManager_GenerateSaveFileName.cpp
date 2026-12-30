#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSFixedString.h"
#include "MemoryManager.h"
#include "TESObjectREFR.h"

#include <string.h>
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/BSTScatterTableEntry.h"

class DynamicMemoryManagementPol
{
public:
    char* pString;
    unsigned short sLen;
    unsigned short sMaxLen;
};

template <class T, int N, class Pol>
class BSStringT : public Pol
{
public:
    BSStringT()
    {
        this->pString = 0;
        this->sLen = 0;
        this->sMaxLen = 0;
    }
    ~BSStringT()
    {
        if (this->pString)
        {
            MemoryManager::Instance().Deallocate(this->pString, false);
        }
    }
    bool Set(const char* apString, uint64_t auiMinSize);
    BSStringT& operator+=(const char* string);
    const char* GetString() const { return this->pString ? this->pString : str_empty; }
};

// @f4-second-body 0x140044040
template <class T, int N, class Pol>
bool BSStringT<T, N, Pol>::Set(const char* apString, uint64_t auiMinSize)
{
    uint64_t uiLen = apString ? strlen(apString) : 0;
    uint64_t uiNeed = uiLen > auiMinSize ? uiLen : auiMinSize;
    if (uiNeed >= this->sMaxLen)
    {
        char* pNew = static_cast<char*>(MemoryManager::Instance().Allocate(uiNeed + 1, 0, false));
        if (!pNew)
            return false;
        if (apString && uiLen)
            memcpy(pNew, apString, uiLen);
        pNew[uiLen] = 0;
        if (this->pString)
            MemoryManager::Instance().Deallocate(this->pString, false);
        this->pString = pNew;
        this->sMaxLen = static_cast<unsigned short>(uiNeed + 1);
    }
    else if (this->pString)
    {
        if (apString && uiLen)
            memcpy(this->pString, apString, uiLen);
        this->pString[uiLen] = 0;
    }
    this->sLen = static_cast<unsigned short>(uiLen);
    return true;
}

// @f4-second-body 0x14006e150
template <class T, int N, class Pol>
BSStringT<T, N, Pol>& BSStringT<T, N, Pol>::operator+=(const char* string)
{
    if (!string)
        return *this;
    uint64_t uiAdd = strlen(string);
    uint64_t uiCur = this->sLen == 0xffff ? strlen(this->pString) : this->sLen;
    uint64_t uiNew = uiCur + uiAdd;
    if (uiNew >= this->sMaxLen)
    {
        Set(this->pString, uiNew);
        if (uiNew >= this->sMaxLen)
            uiNew = this->sMaxLen - 1;
        uiCur = this->sLen == 0xffff ? strlen(this->pString) : this->sLen;
        uiAdd = uiNew - uiCur;
    }
    if (!this->pString)
    {
        Set(string, 0);
        return *this;
    }
    uint64_t uiDest = this->sLen == 0xffff ? strlen(this->pString) : this->sLen;
    memcpy(this->pString + uiDest, string, uiAdd);
    this->pString[uiNew] = 0;
    this->sLen = uiNew <= 0xffff ? static_cast<unsigned short>(uiNew) : 0xffff;
    return *this;
}

template <class T, class A>
void ClearArray(BSTArray<T*, A>& array, bool clear);

struct _FILETIME
{
    unsigned long dwLowDateTime;
    unsigned long dwHighDateTime;
};

struct _SYSTEMTIME
{
    unsigned short wYear;
    unsigned short wMonth;
    unsigned short wDayOfWeek;
    unsigned short wDay;
    unsigned short wHour;
    unsigned short wMinute;
    unsigned short wSecond;
    unsigned short wMilliseconds;
};

extern "C" __declspec(dllimport) int __stdcall FileTimeToSystemTime(const _FILETIME* fileTime, _SYSTEMTIME* systemTime);

class TESWorldSpace : public TESForm {};
class TESObjectCELL : public TESForm {};

enum DifficultyLevel
{
    kDifficultySurvival = 6
};

class TESDataHandler
{
public:
    bool CheckModsLoaded(bool check);
};

class BGSSaveLoadHeader
{
public:
    static void GetFileCreationDate(_FILETIME& fileTime);
};

class BGSSaveLoadFileEntry;

namespace BSCRC32
{
    void GenerateCRC(unsigned int& crc, uint64_t value, unsigned int seed);
}



template <class K>
struct BSTScatterTableDefaultHashPolicy
{
    static unsigned int Hash(const K& key)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, key, 0);
        return hash;
    }
};

template <class E>
struct BSTScatterTableHeapAllocator
{
    uint64_t unk00;
    E* entries;
};

template <class K, class V, class Storage, class HashPolicy, class Allocator, unsigned int MinSize>
struct BSTScatterTableTraits
{
    typedef K Key;
    typedef V Value;
    typedef Allocator AllocatorType;
    typedef HashPolicy Hasher;
    typedef BSTScatterTableEntry<K, V, Storage> Entry;
};

template <class Traits>
class BSTScatterTableKernel
{
public:
    typedef typename Traits::Key Key;
    typedef typename Traits::Value Value;
    typedef typename Traits::Entry Entry;

    struct NoOpPreviousValueFunctor {};

    template <class F>
    bool SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor);

    uint32_t unk00;
    uint32_t size;
    uint32_t freeCount;
    uint32_t lastFree;
    Entry* sentinel;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::AllocatorType
{
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    // Q14: pass computed hash into an inline helper so it stays detached from GenerateCRC's out-parameter and spills before the retry loop
    template <class F>
    __forceinline bool SetAtImpl(unsigned int hash, const typename Kernel::Key& key, const typename Kernel::Value& value, F& functor)
    {
        while (!Kernel::SetAt(this->entries, hash, key, value, functor))
            Rehash();
        return true;
    }

    __forceinline void SetAt(const typename Kernel::Key& key, const typename Kernel::Value& value)
    {
        typename Kernel::NoOpPreviousValueFunctor functor;
        SetAtImpl(Traits::Hasher::Hash(key), key, value, functor);
    }

private:
    void Rehash();
};

template <class K, class V, template <class, class> class Table>
class BSTHashMap
{
public:
    uint64_t unk00;
    BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > table;
};

template <class K, class V>
struct BSTDefaultScatterTable {};

int BSsprintf(char* buffer, uint64_t size, const char* format, ...);

const char* TESObjectREFR_GetBaseFullName(const TESObjectREFR* refr);
TESWorldSpace* TESObjectREFR_GetWorldSpace(TESObjectREFR* refr);
DifficultyLevel PlayerCharacter_GetDifficultyLevel(const TESObjectREFR* refr);
unsigned short Actor_GetLevel(const TESObjectREFR* refr);
void TranslatePlayerIDToPlayerNameSuffix(uint64_t playerID, BSFixedString& suffix);

extern TESObjectREFR* pPlayer_2;
extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;
extern const char* sDefaultPlayerName_uValue_str;
extern char str_empty[];
extern char str_empty_38[];

class BGSSaveLoadManager
{
public:
    enum SAVEFILE_CATEGORY
    {
        kSaveFile = 0,
        kAutosaveFile = 1,
        kQuicksaveFile = 2,
        kExitSaveFile = 3
    };

    void GenerateSaveFileName(char* apSaveFileName, bool abDisplayOnly, SAVEFILE_CATEGORY aSaveCategory);
    void UpdateCurrentPlayerID(bool createNew);
    void BuildSaveGameList(uint64_t playerID);
    void GetPlayTimeStringNice(char* playTimeString);

private:
    virtual ~BGSSaveLoadManager();
    BSTArray<BGSSaveLoadFileEntry*, BSTArrayHeapAllocator> SaveGameListA;
    bool bIsSaveListBuilt;
    unsigned int iSaveGameCount;
    unsigned int iCurrentSaveGameNumber;
    uint64_t SaveGameListBuildID;
    unsigned int uiCurrentAutoSaveNumber;
    bool bSimulatedMode;
    bool bAutosaveDisabledForDiskspace;
    unsigned int uiQueuedTasks;
    unsigned int SaveOperationDelayCounter;
    BGSSaveLoadFileEntry* pQueuedEntryToLoad;
    uint64_t uiLastSaveTime;
    bool bSavingAllowed;
    char* pMostRecentSaveGame;
    int iMostRecentSaveGameDeviceID;
public:
    BSTHashMap<uint64_t, BSFixedString, BSTDefaultScatterTable> PlayerIDNameMap;
private:
    BSTHashMap<BSFixedString, BSFixedString, BSTDefaultScatterTable> EditorIdLocationMap;
public:
    uint64_t CurrentPlayerID;
private:
    uint64_t DisplayPlayerID;
    BSFixedString SavefileNameToDelete;
};

// src: PC_PDB_2019 0x140cef520
void BGSSaveLoadManager::GenerateSaveFileName(char* apSaveFileName, bool abDisplayOnly, SAVEFILE_CATEGORY aSaveCategory)
{
    UpdateCurrentPlayerID(false);

    if (CurrentPlayerID != SaveGameListBuildID || iCurrentSaveGameNumber == 0)
    {
        BuildSaveGameList(CurrentPlayerID);
        ClearArray(SaveGameListA, true);
        bIsSaveListBuilt = false;
        iSaveGameCount = 0;
    }

    const char* playerName = TESObjectREFR_GetBaseFullName(pPlayer_2);

    const char* baseName = "Save";
    unsigned int categoryNumber = iCurrentSaveGameNumber;
    if (aSaveCategory == kAutosaveFile)
    {
        baseName = "Autosave";
        categoryNumber = uiCurrentAutoSaveNumber;
    }
    else if (aSaveCategory == kQuicksaveFile)
    {
        baseName = "Quicksave";
        categoryNumber = 0;
    }
    else if (aSaveCategory == kExitSaveFile)
    {
        baseName = "Exitsave";
        categoryNumber = 0;
    }

    if (CurrentPlayerID != 0)
    {
        BSFixedString playername(playerName);
        if (playername.QLength() != 0 && playername.pData != BSFixedString(sDefaultPlayerName_uValue_str).pData)
        {
            BSFixedString suffix;
            TranslatePlayerIDToPlayerNameSuffix(CurrentPlayerID, suffix);
            if (suffix.QLength() != 0)
            {
                char ptemp[260] = "\0";
                strcpy_s(ptemp, sizeof(ptemp), playername.QString());
                size_t suffixLen = strlen(suffix.QString());
                if (playername.QLength() + suffixLen > 0x19)
                {
                    // Q14: 1-byte memset matches the game's zeroing sequence at the truncation point
                    memset(&ptemp[0x19 - strlen(suffix.QString())], 0, 1);
                }
                strcat_s(ptemp, sizeof(ptemp), suffix.QString());
                playername = ptemp;
            }

            PlayerIDNameMap.table.SetAt(CurrentPlayerID, playername);
        }
    }

    BSStringT<char, -1, DynamicMemoryManagementPol> encodedPlayerName;
    const char* letter = playerName;
    while (*letter != 0)
    {
        char encodedByte[9];
        BSsprintf(encodedByte, sizeof(encodedByte), "%.2X", (unsigned int)(unsigned char)*letter);
        encodedPlayerName += encodedByte;
        ++letter;
    }

    TESWorldSpace* worldSpace = TESObjectREFR_GetWorldSpace(pPlayer_2);
    TESForm* form = worldSpace ? worldSpace : static_cast<TESForm*>(pPlayer_2->pParentCell);
    const char* editorID = form->GetFormEditorID();

    char pplayTimeString[260];
    GetPlayTimeStringNice(pplayTimeString);

    char pcreationTimeString[260];
    // Q14: inner scope matches the game's stack-slot layout for fileTime, editorID, and encodedPlayerName
    {
        _FILETIME fileTime;
        BGSSaveLoadHeader::GetFileCreationDate(fileTime);
        _SYSTEMTIME systemTime;
        FileTimeToSystemTime(&fileTime, &systemTime);
        BSsprintf(pcreationTimeString, sizeof(pcreationTimeString), "%u%02u%02u%02u%02u%02u",
                  (unsigned int)systemTime.wYear, (unsigned int)systemTime.wMonth, (unsigned int)systemTime.wDay,
                  (unsigned int)systemTime.wHour, (unsigned int)systemTime.wMinute, (unsigned int)systemTime.wSecond);
    }

    char pplayerID[10] = {};
    BSsprintf(pplayerID, sizeof(pplayerID), "%08X", CurrentPlayerID);

    char psuffix[4] = {};
    unsigned int suffixLength = 0;
    if (PlayerCharacter_GetDifficultyLevel(pPlayer_2) == kDifficultySurvival)
    {
        psuffix[suffixLength++] = 'S';
    }
    if (BSTSingletonSDMBase_pinstanceS_TESDataHandler->CheckModsLoaded(true))
    {
        psuffix[suffixLength++] = 'M';
    }
    if (suffixLength == 0)
    {
        psuffix[0] = '_';
    }

    BSsprintf(apSaveFileName, 0x104, "%s%u_%s%s%s_%s_%s_%s_%u_%u",
              baseName, categoryNumber, pplayerID, psuffix,
              encodedPlayerName.GetString(),
              editorID, pplayTimeString, pcreationTimeString, (unsigned int)Actor_GetLevel(pPlayer_2), 2);

    if (!abDisplayOnly)
    {
        if (strlen(apSaveFileName) > 0xff)
        {
            apSaveFileName[0xff] = 0;
        }
        size_t uiLen = strlen(apSaveFileName);
        for (unsigned int i = 0; i < uiLen; ++i)
        {
            if (apSaveFileName[i] < 0)
            {
                apSaveFileName[i] = ' ';
            }
            else if (strchr(str_empty_38, apSaveFileName[i]) != 0)
            {
                apSaveFileName[i] = apSaveFileName[i] == '"' ? '\'' : ' ';
            }
        }
    }
}
