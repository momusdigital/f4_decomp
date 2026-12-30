// Console: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPointer.h"
#include "TESObjectREFR.h"
#include "types/GameMenuBase.h"

class BSFixedString;
class NiAVObject;
class TESQuest;
class UIMessage;

class Console : public GameMenuBase
{
public:
    virtual ~Console();
    virtual int ProcessMessage(UIMessage &);
    virtual bool OnButtonEventRelease(const BSFixedString &);
    virtual void MapCodeObjectFunctions();
    static void ExecuteCommand(const char *);
    static void ExecuteQueuedCommand();
    static void SetTargetNonRef3D(NiAVObject *);
    static void SetScopeQuest(TESQuest *);
    static TESQuest *QScopeQuest();
    static void ToggleOpenConsole();
    static void CreateConsoleMenu();
    static void ToggleOpenConsoleToggles();
    static void InitSDM();
    static void KillSDM();
    static void ProcessHotkeyManagerInput();
    static void *GetVMBridge(bool);
    static void CalculateConsolePickRefs();
    void DisplayRef(NiPointer<TESObjectREFR> &);
    void ProcessConsoleLog();

    void *pRumbleLock;   // Rumble::AutoRumblePause *, 0xe0
    bool bMinimized;   // 0xe8
};   // 0xf0
