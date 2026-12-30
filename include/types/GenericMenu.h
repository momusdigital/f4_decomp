// GenericMenu: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/GameMenuBase.h"

class BSFixedString;
class ScriptCompiler;
class TESObjectREFR;
class UIMessage;

class GenericMenu : public GameMenuBase
{
public:
    virtual ~GenericMenu();
    virtual void HideGenericMenu();
    virtual int ProcessMessage(UIMessage &);
    virtual void MapCodeObjectFunctions();
    virtual void PreDisplay();
    static void ShowGenericMenu(const char *, const char *);
    static void ShowGenericMenu(const char *, const char *, const char *, unsigned int, unsigned int, TESObjectREFR *, const char *, bool, bool);
    static void ShowPipboyPlugin();
    static void ShowPipboyBootSequence(const BSFixedString &);
    static void ProcessConsoleLog();
    void ExecuteCommand(const char *);

    ScriptCompiler *pCompiler;   // 0xe0
    bool bInitGeometry;   // 0xe8
};   // 0xf0
