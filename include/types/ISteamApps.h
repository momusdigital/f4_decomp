// ISteamApps: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class CSteamID;

class ISteamApps
{
public:
    virtual bool BIsSubscribed();
    virtual bool BIsLowViolence();
    virtual bool BIsCybercafe();
    virtual bool BIsVACBanned();
    virtual const char *GetCurrentGameLanguage();
    virtual const char *GetAvailableGameLanguages();
    virtual bool BIsSubscribedApp(unsigned int);
    virtual bool BIsDlcInstalled(unsigned int);
    virtual unsigned int GetEarliestPurchaseUnixTime(unsigned int);
    virtual bool BIsSubscribedFromFreeWeekend();
    virtual int GetDLCCount();
    virtual bool BGetDLCDataByIndex(int, unsigned int *, bool *, char *, int);
    virtual void InstallDLC(unsigned int);
    virtual void UninstallDLC(unsigned int);
    virtual void RequestAppProofOfPurchaseKey(unsigned int);
    virtual bool GetCurrentBetaName(char *, int);
    virtual bool MarkContentCorrupt(bool);
    virtual unsigned int GetInstalledDepots(unsigned int, unsigned int *, unsigned int);
    virtual unsigned int GetAppInstallDir(unsigned int, char *, unsigned int);
    virtual bool BIsAppInstalled(unsigned int);
    virtual CSteamID GetAppOwner();
    virtual const char *GetLaunchQueryParam(const char *);
    virtual bool GetDlcDownloadProgress(unsigned int, unsigned __int64 *, unsigned __int64 *);
    virtual int GetAppBuildId();
};   // 0x8
