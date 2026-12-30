// src/f4staging/f4blk_140510000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSoundHandle.h"
#include "Actor.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include "TESObjectREFR.h"
#include "TESForm.h"

// @f4 0x14051e050
namespace f4m_14051e050 {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;
class TESObjectREFR;

// stand-in: ProcessLists (only the AI processing switches are used here)
struct ProcessLists {
    uint8_t pad00[0x34];
    bool m_runMiddleHighProcess;        // 34
    bool m_runMiddleLowProcess;         // 35
    bool m_runSchedules;                // 36
};

// stand-in: the console log
class ConsoleLog {
public:
    void FUN_141262e90(const char* format, ...);    // prints a line to the console
};

extern ProcessLists* DAT_1458cee98;                 // the process lists singleton
extern ConsoleLog* DAT_1458e0ae0;                   // the console log singleton
extern __declspec(thread) bool DAT_146a8c830;       // set while a console command runs on this thread

// src: string in the executable (console command table: ToggleMiddleLowProcess)
bool Cmd_ToggleMiddleLowProcess_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    DAT_1458cee98->m_runMiddleLowProcess = !DAT_1458cee98->m_runMiddleLowProcess;
    if (DAT_146a8c830)
        DAT_1458e0ae0->FUN_141262e90("AI Processing for actors in Middle Low is  %s", DAT_1458cee98->m_runMiddleLowProcess ? "On" : "Off");
    return true;
}
}   // namespace f4m_14051e050

// @f4 0x14051e0c0
namespace f4m_14051e0c0 {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;
class TESObjectREFR;

// stand-in: ProcessLists (only the AI processing switches are used here)
struct ProcessLists {
    uint8_t pad00[0x34];
    bool m_runMiddleHighProcess;        // 34
    bool m_runMiddleLowProcess;         // 35
    bool m_runSchedules;                // 36
};

// stand-in: the console log
class ConsoleLog {
public:
    void FUN_141262e90(const char* format, ...);    // prints a line to the console
};

extern ProcessLists* DAT_1458cee98;                 // the process lists singleton
extern ConsoleLog* DAT_1458e0ae0;                   // the console log singleton
extern __declspec(thread) bool DAT_146a8c830;       // set while a console command runs on this thread

// src: string in the executable (console command table: ToggleMiddleHighProcess)
bool Cmd_ToggleMiddleHighProcess_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    DAT_1458cee98->m_runMiddleHighProcess = !DAT_1458cee98->m_runMiddleHighProcess;
    if (DAT_146a8c830)
        DAT_1458e0ae0->FUN_141262e90("AI Processing for actors in Middle High is  %s", DAT_1458cee98->m_runMiddleHighProcess ? "On" : "Off");
    return true;
}
}   // namespace f4m_14051e0c0

// @f4 0x14051e130
namespace f4m_14051e130 {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;
class TESObjectREFR;

// stand-in: ProcessLists (only the AI processing switches are used here)
struct ProcessLists {
    uint8_t pad00[0x34];
    bool m_runMiddleHighProcess;        // 34
    bool m_runMiddleLowProcess;         // 35
    bool m_runSchedules;                // 36
};

// stand-in: the console log
class ConsoleLog {
public:
    void FUN_141262e90(const char* format, ...);    // prints a line to the console
};

extern ProcessLists* DAT_1458cee98;                 // the process lists singleton
extern ConsoleLog* DAT_1458e0ae0;                   // the console log singleton
extern __declspec(thread) bool DAT_146a8c830;       // set while a console command runs on this thread

// src: string in the executable (console command table: ToggleAiSchedules)
bool Cmd_ToggleAiSchedules_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    DAT_1458cee98->m_runSchedules = !DAT_1458cee98->m_runSchedules;
    if (DAT_146a8c830)
        DAT_1458e0ae0->FUN_141262e90("AI Processing of Actor's Editor Schedules is  %s", DAT_1458cee98->m_runSchedules ? "On" : "Off");
    return true;
}
}   // namespace f4m_14051e130

// @f4 0x14051e1a0
namespace f4m_14051e1a0 {
class SCRIPT_PARAMETER;
class TESObjectREFR;
class ScriptLocals;

// src: PDB 1.10.155
struct FixedStringBuffer260
{
    char text[260];
    unsigned int pad;
    const char* pString;
    unsigned int length;
    unsigned int maxLength;
};

// src: PC_PDB_2019 0x14051e1a0
class Script
{
public:
    static bool SpeakSoundFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams,
                                   TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript,
                                   ScriptLocals* apScriptLocals, float& afReturnValue, unsigned int& auiOffset);
};

extern const char DAT_142c4bb83[];
extern const char DAT_142c57b00[];  // "%s"
extern const char DAT_142c9db78[];  // "The NPC will speak the sound now."
extern "C" unsigned char DAT_1436cb328[];
extern "C" unsigned char DAT_1436cc750[];
extern "C" void* DAT_1458e0ae0;
extern __declspec(thread) char DAT_146a8c830;

extern bool FUN_1404e37d0(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams,
                          unsigned int* auiOffset, TESObjectREFR* apRefObject, TESObjectREFR* apContainer,
                          Script* apScript, ScriptLocals* apScriptLocals, char* input);
extern int FUN_140046b70(void* buffer, const char* format, ...);
extern "C" void* FUN_142936c62(void* object, int vfDelta, void* sourceType, void* targetType, int flags);
extern "C" int FUN_140d73dd0(Actor* actor);
extern "C" float FUN_140d92090(Actor* actor, const char* soundName, BSSoundHandle& handle,
                               void* keyword, int iArg, bool bArg1, void* soundOutput,
                               bool bArg2, bool bArg3, bool bArg4);
extern "C" void FUN_140e3b320(void* process, bool value);
extern "C" void FUN_140e3b360(void* process, float delay);
extern "C" void FUN_141262e90(void* console, const char* text, ...);

bool Script::SpeakSoundFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams,
                                TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript,
                                ScriptLocals* apScriptLocals, float& afReturnValue, unsigned int& auiOffset)
{
    BSSoundHandle handle;
    handle.iSoundID = 0xFFFFFFFF;
    handle.bAssumeSuccess = false;
    handle.eState = 0;

    FixedStringBuffer260 filename;
    filename.pString = nullptr;
    filename.length = 0;

    char input[512];
    char wavFileName[512];

    if (!FUN_1404e37d0(apParameters, apCompiledParams, &auiOffset, apRefObject, apContainer, apScript,
                       apScriptLocals, input))
        return false;

    strcpy_s(wavFileName, 0x200, input);

    if (apRefObject == nullptr)
        return false;

    Actor* actor = (Actor*)FUN_142936c62(apRefObject, 0, DAT_1436cb328, DAT_1436cc750, 0);
    if (actor == nullptr || actor->pCurrentProcess == nullptr)
        return false;

    if (FUN_140d73dd0(actor) != 0)
        return false;

    FUN_140046b70(&filename, DAT_142c57b00, input);

    const char* soundName = filename.pString != nullptr ? filename.pString : DAT_142c4bb83;
    float delay = FUN_140d92090(actor, soundName, handle, nullptr, 0, false, nullptr, false, true, false);

    FUN_140e3b320(actor->pCurrentProcess, true);
    FUN_140e3b360(actor->pCurrentProcess, delay);

    if (DAT_146a8c830 != 0)
        FUN_141262e90(DAT_1458e0ae0, DAT_142c9db78);

    return true;
}
}   // namespace f4m_14051e1a0

// @f4 0x14051e370
namespace f4m_14051e370 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// The in-game console's message log.
class ConsoleLog {
public:
    void FUN_141262e90(const char* format, ...);  // prints one formatted line to the console
};

extern ConsoleLog* DAT_1458e0ae0;  // the console log singleton

// src: reasoned name. The script virtual machine; both calls below take its lock at +0x5f8 and use the
// processing flag at +0x600.
class ScriptVirtualMachine {
public:
    bool FUN_141373470();            // reads its processing flag under its lock
    void FUN_141373230(bool value);  // sets it under its lock
};

extern ScriptVirtualMachine* DAT_1458d3308;  // the script virtual machine

bool FUN_1404e5110();            // whether script processing is enabled
void FUN_1404e5100(bool value);  // sets it

// src: STRING "ToggleScripts" (short name "TSCR", help "Turn Script processing on/off"), opcode 0x160; this is
// the command's execute function.
// Turns script processing on or off, mirrors the change in the script virtual machine and reports it.
bool FUN_14051e370(const SCRIPT_PARAMETER* parameters, const char* compiledParams, TESObjectREFR* refObject,
                   TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals, float& result,
                   uint32_t& offset)
{
    FUN_1404e5100(!FUN_1404e5110());
    ScriptVirtualMachine* vm = DAT_1458d3308;
    vm->FUN_141373230(!vm->FUN_141373470());
    ConsoleLog* console = DAT_1458e0ae0;
    console->FUN_141262e90("Script processing %s", FUN_1404e5110() ? "enabled." : "disabled.");
    return true;
}
}   // namespace f4m_14051e370

// @f4 0x14051e3e0
namespace f4m_14051e3e0 {
// An intrusive smart pointer.  src: PC_PDB_2019 NiPointer
template <class T>
class NiPointer {
public:
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// One row of a rotation matrix (padded to 16 bytes).
struct Unknown14051e3e0MatrixRow {
    float x;
    float y;
    float z;
    float w;
};

// src: PC_PDB_2019 NiMatrix3
struct NiMatrix3 {
    Unknown14051e3e0MatrixRow entry0;
    Unknown14051e3e0MatrixRow entry1;
    Unknown14051e3e0MatrixRow entry2;
};

// src: PC_PDB_2019 NiTransform
struct NiTransform {
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

// src: PC_PDB_2019 NiBound
struct NiBound {
    NiPoint3 m_kCenter;
    float m_fRadius;
};

class NiNode;
class NiTimeController;
class NiExtraDataContainer;
class NiCollisionObject;

// src: PC_PDB_2019 NiObject
class NiObject {
public:
    virtual ~NiObject();
    virtual void Unk008();
    virtual void Unk010();
    virtual void Unk018();
    virtual void Unk020();
    virtual void Unk028();
    virtual void Unk030();
    virtual void Unk038();
    virtual void Unk040();
    virtual void Unk048();
    virtual void Unk050();
    virtual void Unk058();
    virtual void Unk060();
    virtual void Unk068();
    virtual void Unk070();
    virtual void Unk078();
    virtual void Unk080();
    virtual void Unk088();
    virtual void Unk090();
    virtual void Unk098();
    virtual void Unk0a0();
    virtual void Unk0a8();
    virtual void Unk0b0();
    virtual void Unk0b8();
    virtual void Unk0c0();
    virtual void Unk0c8();
    virtual void Unk0d0();
    virtual void Unk0d8();
    virtual void Unk0e0();
    virtual void Unk0e8();
    virtual void Unk0f0();
    virtual void Unk0f8();
    virtual void Unk100();
    virtual void Unk108();
    virtual void Unk110();
    virtual void Unk118();
    virtual void Unk120();
    virtual void Unk128();
    virtual void Unk130();
    virtual void Unk138();
    virtual void Unk140();
    virtual void Unk148();
    virtual void Unk150();
    virtual void Unk158();
    virtual void Unk160();
    virtual void Unk168(bool abCulled);

    uint32_t m_uiRefCount;
};

// src: PC_PDB_2019 NiObjectNET
class NiObjectNET : public NiObject {
public:
    const char* m_kName;
    NiPointer<NiTimeController> m_spControllers;
    NiExtraDataContainer* pExtra;
};

// src: PC_PDB_2019 NiAVObject
class NiAVObject : public NiObjectNET {
public:
    bool GetAppCulled() const { return (m_uFlags & 1) != 0; }

    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
    NiBound m_kWorldBound;
    NiTransform m_kPreviousWorld;
    NiPointer<NiCollisionObject> m_spCollisionObject;
    uint64_t m_uFlags;
};

// src: PC_PDB_2019 NiNode
class NiNode : public NiAVObject {
};

// BSTHashMap<uint64_t, GrassType*> (not used here).
struct Unknown14051e3e0GrassTypeMap {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

// BSTArray<NiPointer<BSInstanceTriShape>, BSTArrayHeapAllocator> (not used here).
class Unknown14051e3e0AttachQueue : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: PC_PDB_2019 BGSGrassManager (the members this function uses)
class BGSGrassManager {
public:
    static BGSGrassManager* GetSingleton();
    void SetEnabled(bool abEnabled);

    bool bSingletonBase;
    bool bSavingData;
    Unknown14051e3e0GrassTypeMap GrassTypeMap;
    uint32_t GrassTypeMapLock;
    uint32_t AttachQueueLock;
    Unknown14051e3e0AttachQueue AttachQueue;
    float fGrassRadius;
    NiPointer<NiNode> spGrassNode;
};

extern BGSGrassManager* DAT_1458d0a98;

inline BGSGrassManager* BGSGrassManager::GetSingleton()
{
    return DAT_1458d0a98;
}

// src: PC_PDB_2019 TES
class TES {
public:
    static TES* GetSingleton();
    void LoadAllGrass();
    void RemoveAllGrass();
};

extern TES* DAT_145aa4288;

inline TES* TES::GetSingleton()
{
    return DAT_145aa4288;
}

// The console's text log.  src: f4decomp_symbols.json (ConsoleLog::PrintLine)
class ConsoleLog {
public:
    static ConsoleLog* GetSingleton();
    void PrintLine(const char* apFormat, ...);
};

extern ConsoleLog* DAT_1458e0ae0;

inline ConsoleLog* ConsoleLog::GetSingleton()
{
    return DAT_1458e0ae0;
}

struct SCRIPT_PARAMETER;
class TESObjectREFR;
class ScriptLocals;

// A script.  src: PC_PDB_2019 Script
class Script {
public:
    static bool ToggleGrassFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, uint32_t& auiOffset);
};

// src: PC_PDB_2019 0x14051e3e0
bool Script::ToggleGrassFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, uint32_t& auiOffset)
{
    BGSGrassManager* pManager = BGSGrassManager::GetSingleton();
    NiNode* pGrassNode = pManager->spGrassNode;
    if (pGrassNode) {
        bool bHide = !pGrassNode->GetAppCulled();
        pManager->SetEnabled(!bHide);
        pGrassNode->Unk168(bHide);
        if (bHide) {
            TES::GetSingleton()->RemoveAllGrass();
        } else {
            TES::GetSingleton()->LoadAllGrass();
        }
        ConsoleLog::GetSingleton()->PrintLine("Grass Display %s", !bHide ? "Enabled." : "Disabled.");
    }
    return true;
}
}   // namespace f4m_14051e3e0

// @f4 0x14051e6e0
namespace f4m_14051e6e0 {
extern char* DAT_1458d0880;
extern void* DAT_1458e0ae0;

void FUN_141262e90(void* log, const char* format, ...);

// The face generator's "use emotions" switch (BSFaceGenManager singleton, byte at 0x34a4).
inline bool& UseFacialEmotions()
{
    return *reinterpret_cast<bool*>(DAT_1458d0880 + 0x34a4);
}

// Toggles NPC facial emotions and reports the new state on the console.
// src: New Vegas twin (Cmd_ToggleEmotions_Execute, 0x005b7420)
bool Cmd_ToggleEmotions_Execute()
{
    UseFacialEmotions() = !UseFacialEmotions();
    FUN_141262e90(DAT_1458e0ae0, "NPC Facial Emotions %s", UseFacialEmotions() ? "Enabled." : "Disabled.");
    return true;
}
}   // namespace f4m_14051e6e0

// @f4 0x14051e740
namespace f4m_14051e740 {
// Always true (a trivial override).
bool FUN_14051e740()
{
    return true;
}
}   // namespace f4m_14051e740

// @f4 0x14051e750
namespace f4m_14051e750 {
// Always true (a trivial override).
bool FUN_14051e750()
{
    return true;
}
}   // namespace f4m_14051e750

// @f4 0x14051e760
namespace f4m_14051e760 {
// Always true (a trivial override).
bool FUN_14051e760()
{
    return true;
}
}   // namespace f4m_14051e760

// @f4 0x14051e770
namespace f4m_14051e770 {
extern void* DAT_1458cee98;

void FUN_140f0e650(void* manager, void* const& item);

// Hands the item to the global manager (the first argument is not used); always returns true.
bool FUN_14051e770(void* context, void* const& item)
{
    FUN_140f0e650(DAT_1458cee98, item);
    return true;
}
}   // namespace f4m_14051e770

// @f4 0x14051e790
namespace f4m_14051e790 {
struct ScriptCommand;
struct ScriptTarget;
struct Script;
struct ScriptLocals;
struct ScriptOutput;
struct Actor;

struct CommandBuffer
{
    char inlineText[512];
    char* text;
    uint16_t length;
    uint16_t capacity;
};

struct Console
{
    virtual void SetExecuting(bool executing) = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void Execute(const char* text) = 0;
};

extern Actor* DAT_145aa4388;

bool FUN_1404e37d0(const ScriptCommand* command, const uint8_t* data, uint32_t* offset,
                  ScriptTarget* target, ScriptTarget* caller, Script* script, ScriptLocals* locals,
                  char* destination);
void FUN_140e9a990(Actor* actor, const char* destination, bool immediate);
Console* FUN_14125bfb0(bool create);
void FUN_140550bd0(CommandBuffer* buffer, const char* text, size_t length);
void FUN_14054c2f0(CommandBuffer* buffer, const char* text);

bool FUN_14051e790(const ScriptCommand* command, const uint8_t* data, ScriptTarget* target,
                  ScriptTarget* caller, Script* script, ScriptLocals* locals, ScriptOutput* output, uint32_t* offset)
{
    char destination[512] = { 0 };
    if (!FUN_1404e37d0(command, data, offset, target, caller, script, locals, destination))
        return false;

    if (destination[0] && destination[1])
    {
        FUN_140e9a990(DAT_145aa4388, destination, false);
    }
    else
    {
        Console* console = FUN_14125bfb0(true);
        if (console)
        {
            CommandBuffer buffer;
            buffer.text = 0;
            buffer.length = 0;
            buffer.capacity = 0;
            FUN_140550bd0(&buffer, "go(\"", 0);
            FUN_14054c2f0(&buffer, destination);
            FUN_14054c2f0(&buffer, "\")");
            console->SetExecuting(true);
            const char* commandText = "";
            if (buffer.text)
                commandText = buffer.text;
            console->Execute(commandText);
            console->SetExecuting(false);
        }
    }
    return true;
}
}   // namespace f4m_14051e790

// @f4 0x14051e8f0
namespace f4m_14051e8f0 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// The in-game console's message log.
class ConsoleLog {
public:
    void FUN_141262e90(const char* format, ...);  // prints one formatted line to the console
};

extern ConsoleLog* DAT_1458e0ae0;  // the console log singleton
extern __declspec(thread) bool DAT_146a8c830;  // whether this thread echoes condition results to the console

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool FUN_1404e37d0(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

class PlayerCharacter;
class TES;
class TESDataHandler;
class TESWorldSpace;
class TESObjectCELL;

extern PlayerCharacter* DAT_145aa4388;  // the player
extern TES* DAT_145aa4288;              // the world/cell manager
extern TESDataHandler* DAT_1458cf080;   // the data handler

TESWorldSpace* FUN_1400f7a80(TES* tes);                                        // the current worldspace
TESWorldSpace* FUN_140112760(TESDataHandler* dataHandler, uint8_t formType, uint32_t index);  // a form of a type
void FUN_1400f9310(TES* tes);                                                  // locks the loaded cells
void FUN_1400f9340(TES* tes);                                                  // unlocks them
TESObjectCELL* FUN_140066950(TESWorldSpace* world, int32_t key);               // a loaded cell by packed coordinates
TESObjectCELL* FUN_140492560(TESWorldSpace* world, int32_t x, int32_t y);      // a cached cell by coordinates
// Finds or creates the exterior cell at the coordinates of a worldspace.
TESObjectCELL* FUN_140112a80(TESDataHandler* dataHandler, void* unk, int32_t x, int32_t y, TESWorldSpace* world);
void FUN_140e9a990(PlayerCharacter* player, void* unk, TESObjectCELL* cell);   // moves the player to a cell

// src: STRING "CenterOnExterior" in the console command table (its execute slot points here); named the way the
// modding community names command handlers (Cmd_<command>_Execute).
// Moves the player to the exterior cell at the given coordinates of the current worldspace (or the first worldspace,
// form type 0x4A, when there is none).
bool Cmd_CenterOnExterior_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                  TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                  ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    int32_t x = 0;
    int32_t y = 0;
    if (!FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &x, &y)) {
        return false;
    }
    TESWorldSpace* world = FUN_1400f7a80(DAT_145aa4288);
    if (!world) {
        world = FUN_140112760(DAT_1458cf080, 0x4A, 0);
        if (!world) {
            return false;
        }
    }
    FUN_1400f9310(DAT_145aa4288);
    TESObjectCELL* cell = FUN_140066950(world, (static_cast<int16_t>(x) << 16) | static_cast<uint16_t>(y));
    if (!cell) {
        cell = FUN_140492560(world, x, y);
        if (!cell) {
            cell = FUN_140112a80(DAT_1458cf080, NULL, x, y, world);
        }
    }
    FUN_1400f9340(DAT_145aa4288);
    if (cell) {
        FUN_140e9a990(DAT_145aa4388, NULL, cell);
    }
    return true;
}
}   // namespace f4m_14051e8f0

// @f4 0x14051ea30
namespace f4m_14051ea30 {
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

class TESWorldSpace : public TESForm {
public:
    TESObjectCELL* FUN_140066950(uint32_t cellKey);         // a loaded cell by packed coordinates
    TESObjectCELL* FUN_140492560(int32_t x, int32_t y);     // a cell by coordinates
};

// src: reasoned name (public name of the game's world manager singleton).
class TES {
public:
    void FUN_1400f9310();                      // locks the cell grid
    void FUN_1400f9340();                      // unlocks it
    void FUN_1400f9840(const char* fileName);  // saves the current Havok world to a file
};

// The game's form data handler; it can create a cell of a worldspace.
class TESDataHandler {
public:
    TESObjectCELL* FUN_140112a80(void* unk, int32_t x, int32_t y, TESWorldSpace* world);
};

class PlayerCharacter {
public:
    void FUN_140e9a990(void* unk, TESObjectCELL* cell);  // moves the player to the cell
};

extern TES* DAT_145aa4288;              // the world manager
extern TESDataHandler* DAT_1458cf080;   // the data handler
extern PlayerCharacter* DAT_145aa4388;  // the player

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool FUN_1404e37d0(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// src: STRING "CenterOnWorld" (short name "COW", help "[COW worldname -10 5]"), opcode 0x168; this is the command's
// execute function, named the way the modding community names command handlers (Cmd_<command>_Execute).
// Moves the player to cell (x, y) of the given worldspace, creating the cell when it is not loaded.
bool Cmd_CenterOnWorld_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams, TESObjectREFR* refObject,
                               TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals, float& result,
                               uint32_t& offset)
{
    TESWorldSpace* world = NULL;
    int32_t x = 0;
    int32_t y = 0;
    if (FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &world, &x, &y) &&
        world && world->cFormType == 0x4A) {
        DAT_145aa4288->FUN_1400f9310();
        TESObjectCELL* cell = world->FUN_140066950((static_cast<int16_t>(x) << 16) | static_cast<uint16_t>(y));
        if (!cell) {
            cell = world->FUN_140492560(x, y);
            if (!cell) {
                cell = DAT_1458cf080->FUN_140112a80(NULL, x, y, world);
            }
        }
        DAT_145aa4288->FUN_1400f9340();
        if (cell) {
            DAT_145aa4388->FUN_140e9a990(NULL, cell);
        }
        return true;
    }
    return false;
}
}   // namespace f4m_14051ea30

// @f4 0x14051eb60
namespace f4m_14051eb60 {
// Always true (a trivial override).
bool FUN_14051eb60()
{
    return true;
}
}   // namespace f4m_14051eb60

// @f4 0x14051eb70
namespace f4m_14051eb70 {
extern void* DAT_1458e0ae0;
extern const char DAT_142c9ea18[];
void FUN_141262e90(void*, const char*);

bool FUN_14051eb70()
{
    FUN_141262e90(DAT_1458e0ae0, DAT_142c9ea18);
    return true;
}
}   // namespace f4m_14051eb70

// @f4 0x14051eba0
namespace f4m_14051eba0 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// The in-game console's message log.
class ConsoleLog {
public:
    void FUN_141262e90(const char* format, ...);  // prints one formatted line to the console
};

extern ConsoleLog* DAT_1458e0ae0;  // the console log singleton
extern bool DAT_146721aca;         // whether geometry occlusion queries are enabled

// src: STRING "ToggleOcclusion" (short name "tocc", help "toggle occlusion query for geometry"), opcode 0x185;
// this is the command's execute function.
// Turns occlusion queries for geometry on or off and reports the new state on the console.
bool FUN_14051eba0(const SCRIPT_PARAMETER* parameters, const char* compiledParams, TESObjectREFR* refObject,
                   TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals, float& result,
                   uint32_t& offset)
{
    DAT_146721aca = !DAT_146721aca;
    DAT_1458e0ae0->FUN_141262e90("Occlusion Query : %s", DAT_146721aca ? "on" : "off");
    return true;
}
}   // namespace f4m_14051eba0

// @f4 0x14051ebf0
namespace f4m_14051ebf0 {
extern void* DAT_1458e0ae0;
extern const char DAT_142c9ea50[];
void FUN_141262e90(void*, const char*);

bool FUN_14051ebf0()
{
    FUN_141262e90(DAT_1458e0ae0, DAT_142c9ea50);
    return true;
}
}   // namespace f4m_14051ebf0

// @f4 0x14051ec20
namespace f4m_14051ec20 {
extern void* DAT_1458e0ae0;
extern const char DAT_142c9eab0[];
void FUN_141262e90(void*, const char*);

bool FUN_14051ec20()
{
    FUN_141262e90(DAT_1458e0ae0, DAT_142c9eab0);
    return true;
}
}   // namespace f4m_14051ec20
