// Functions of bssteam/BSSteamAwardsSystemUtility in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include "shared/ConstructedObject.h"

// @f4 0x141482080  bssteam/BSSteamAwardsSystemUtility.cpp:23
// Base constructor of the object.
void BSAwardsSystemUtility_ctor(ConstructedObject* object);

extern const char BSSteamAwardsSystemUtility_vftable;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* BSSteamAwardsSystemUtility_ctor(ConstructedObject* object)
{
    BSAwardsSystemUtility_ctor(object);
    object->vtable = &BSSteamAwardsSystemUtility_vftable;
    return object;
}

// @f4 0x1414820b0  bssteam/BSSteamAwardsSystemUtility.cpp:30
class BSSteamAwardsSystemUtility;

void BSSteamAwardsSystemUtility_DoInitialize(BSSteamAwardsSystemUtility*)
{
}

// @f4 0x1414820c0  bssteam/BSSteamAwardsSystemUtility.cpp:45
namespace ns_BSSteamAwardsSystemUtility_DoClearAward {
int FormatTextBuffer(char* buffer, unsigned __int64 size, const char* format, ...);

// Steam's statistics and achievements interface.  src: Steamworks SDK (public header; order of the functions used)
class ISteamUserStats {
public:
    virtual bool RequestCurrentStats() = 0;
    virtual bool GetStat(const char* name, int32_t* data) = 0;
    virtual bool GetStat(const char* name, float* data) = 0;
    virtual bool SetStat(const char* name, int32_t data) = 0;
    virtual bool SetStat(const char* name, float data) = 0;
    virtual bool UpdateAvgRateStat(const char* name, float countThisSession, double sessionLength) = 0;
    virtual bool GetAchievement(const char* name, bool* achieved) = 0;
    virtual bool SetAchievement(const char* name) = 0;
    virtual bool ClearAchievement(const char* name) = 0;
    virtual bool GetAchievementAndUnlockTime(const char* name, bool* achieved, uint32_t* unlockTime) = 0;
    virtual bool StoreStats() = 0;
};

extern "C" __declspec(dllimport) ISteamUserStats* __cdecl SteamUserStats();

// The Steam side of the awards system.  src: RTTI (the class owning this virtual function)
class BSSteamAwardsSystemUtility {
public:
    void DoClearAward(int award);
};

// Clears the Steam achievement that belongs to the award number and, when that worked, stores the change.
void BSSteamAwardsSystemUtility::DoClearAward(int aiID)
{
    if (SteamUserStats()) {
        char buf[32];
        FormatTextBuffer(buf, sizeof(buf), "NEW_ACHIEVEMENT_%d_0", aiID);
        if (SteamUserStats()->ClearAchievement(buf)) {
            SteamUserStats()->StoreStats();
        }
    }
}
}   // namespace ns_BSSteamAwardsSystemUtility_DoClearAward

// @f4 0x141482120  bssteam/BSSteamAwardsSystemUtility.cpp:38
class BSSteamAwardsSystemUtility;

void BSSteamAwardsSystemUtility_DoDestroy(BSSteamAwardsSystemUtility*)
{
}

// @f4 0x141482130  bssteam/BSSteamAwardsSystemUtility.cpp:70
struct SteamUserStatsInterface {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual bool unk38(const char* name);
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
};

typedef SteamUserStatsInterface* (__cdecl* SteamUserStatsFn)();

extern SteamUserStatsFn imp_SteamUserStats;

int BSsprintf_char_uint64(char* buffer, size_t size, const char* format, ...);

extern const char str_NEW_ACHIEVEMENT_d_0[];

void BSSteamAwardsSystemUtility_DoUnlockAward(int unused, int achievementIndex)
{
    char name[0x20];

    if (imp_SteamUserStats() != 0) {
        BSsprintf_char_uint64(name, 0x20, str_NEW_ACHIEVEMENT_d_0, achievementIndex);
        SteamUserStatsInterface* stats = imp_SteamUserStats();
        if (stats->unk38(name)) {
            imp_SteamUserStats()->unk50();
        }
    }
}

// @f4 0x141482190  bssteam/BSSteamAwardsSystemUtility.cpp:94
class BSSteamAwardsSystemUtility;

bool BSSteamAwardsSystemUtility_DoGetUltimateAwardEarned(const BSSteamAwardsSystemUtility*)
{
    return false;
}

// @f4 0x1414821a0
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSAwardsSystemUtility_dtor(void*, int);

void* BSSteamAwardsSystemUtility_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSAwardsSystemUtility_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
