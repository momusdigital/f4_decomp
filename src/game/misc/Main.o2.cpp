// Functions of game/misc/Main in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include <intrin.h>
#include "BSHandleRefObject.h"
#include "NiPointer.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "Setting.h"
#include "shared/FixedString.h"
#include "types/PositionPlayerEvent.h"
#include "types/TESSleepStartEvent.h"

// @f4 0x142a9f310  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_Main {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_Main();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_Main()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_Main);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_Main

// @f4 0x142a9f320  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSCombinedCellGeometryDB_Data_Main {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSCombinedCellGeometryDB_Data_Main();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BGSCombinedCellGeometryDB_Data_Main()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSCombinedCellGeometryDB_Data_Main);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSCombinedCellGeometryDB_Data_Main

// @f4 0x142a9f330  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_Main {
void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_Main();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_Main()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_Main);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_Main

// @f4 0x142a9f340  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSCombinedCellGeometryDB_ModelDB_Main {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSCombinedCellGeometryDB_ModelDB_Main();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BGSCombinedCellGeometryDB_ModelDB_Main()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSCombinedCellGeometryDB_ModelDB_Main);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSCombinedCellGeometryDB_ModelDB_Main

// @f4 0x142a9f350  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSPrecomputedVisibility_Main {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSPrecomputedVisibility_Main();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSPrecomputedVisibility_Main()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSPrecomputedVisibility_Main);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSPrecomputedVisibility_Main

// @f4 0x142a9f360  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSFaceGenDB_FG_Main {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSFaceGenDB_FG_Main();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSFaceGenDB_FG_Main()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSFaceGenDB_FG_Main);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSFaceGenDB_FG_Main

// @f4 0x142a9f370  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSFaceGenDB_TRI_Main {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSFaceGenDB_TRI_Main();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSFaceGenDB_TRI_Main()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSFaceGenDB_TRI_Main);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSFaceGenDB_TRI_Main

// @f4 0x142a9f380  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_Main {
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_Main();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_Main()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_Main);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_Main

// @f4 0x142a9f390  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_Main {
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_Main();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_Main()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_Main);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_Main

// @f4 0x142a9f3a0  shared/ai/BGSProcedure.h:361
namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_Main {
extern unsigned char BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_Main();

void init_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_Main()
{
    BSFixedString_ctor(BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes);
    atexit_atonexit(atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_Main);
}
}   // namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_Main

// @f4 0x142a9f3c0  shared/ai/BGSProcedure.h:361
namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureRangeParamTypes_Main {
extern unsigned char BGSProcedureTyped_ProcedureTypeName_kProcedureRangeParamTypes[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureRangeParamTypes_Main();

void init_BGSProcedureTyped_ProcedureTypeName_kProcedureRangeParamTypes_Main()
{
    BSFixedString_ctor(BGSProcedureTyped_ProcedureTypeName_kProcedureRangeParamTypes);
    atexit_atonexit(atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureRangeParamTypes_Main);
}
}   // namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureRangeParamTypes_Main

// @f4 0x142a9f3e0  shared/ai/BGSProcedure.h:361
namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureSandboxParamTypes_Main {
extern unsigned char BGSProcedureTyped_ProcedureTypeName_kProcedureSandboxParamTypes[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureSandboxParamTypes_Main();

void init_BGSProcedureTyped_ProcedureTypeName_kProcedureSandboxParamTypes_Main()
{
    BSFixedString_ctor(BGSProcedureTyped_ProcedureTypeName_kProcedureSandboxParamTypes);
    atexit_atonexit(atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureSandboxParamTypes_Main);
}
}   // namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureSandboxParamTypes_Main

// @f4 0x142a9f400  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_Main {
extern unsigned char BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_Main();

void init_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_Main()
{
    BSFixedString_ctor(BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_Main);
}
}   // namespace ns_init_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_Main

// @f4 0x142a9f420  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_BGSProcedureRangeExecState_IProcedureTreeExecState_TypeName_Main {
extern unsigned char BGSTypedItem_BGSProcedureRangeExecState_IProcedureTreeExecState_TypeName[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_BGSProcedureRangeExecState_IProcedureTreeExecState_TypeName_Main();

void init_BGSTypedItem_BGSProcedureRangeExecState_IProcedureTreeExecState_TypeName_Main()
{
    BSFixedString_ctor(BGSTypedItem_BGSProcedureRangeExecState_IProcedureTreeExecState_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSProcedureRangeExecState_IProcedureTreeExecState_TypeName_Main);
}
}   // namespace ns_init_BGSTypedItem_BGSProcedureRangeExecState_IProcedureTreeExecState_TypeName_Main

// @f4 0x142a9f440  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureSandboxExecState_Main {
extern unsigned char BGSTypedItem_TypeName_BGSProcedureSandboxExecState[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_TypeName_BGSProcedureSandboxExecState_Main();

void init_BGSTypedItem_TypeName_BGSProcedureSandboxExecState_Main()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_BGSProcedureSandboxExecState);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureSandboxExecState_Main);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureSandboxExecState_Main

// @f4 0x142a9f460  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_Main {
extern unsigned char BGSTypedItem_TypeName_BGSProcedureTreeProcedure[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_Main();

void init_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_Main()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_BGSProcedureTreeProcedure);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_Main);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_Main

// @f4 0x142a9f480  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_Main {
extern unsigned char BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_Main();

void init_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_Main()
{
    BSFixedString_ctor(BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_Main);
}
}   // namespace ns_init_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_Main

// @f4 0x142a9f4a0  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_Main {
// init_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_Main: runs the BSFixedString_ctor one-time setup over its singleton state at
// BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState, then forwards to atexit_atonexit whose result is the return value;
// the second singleton atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_Main travels to that callee in rcx.

extern unsigned char BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState; // singleton state consumed by BSFixedString_ctor
extern unsigned char atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_Main; // singleton forwarded to atexit_atonexit

void BSFixedString_ctor(unsigned char* state);
int atexit_atonexit(unsigned char* singleton);

int init_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_Main()
{
    BSFixedString_ctor(&BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState);
    return atexit_atonexit(&atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_Main);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_Main

// @f4 0x142a9f4c0  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_Main {
extern unsigned char BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_Main();

void init_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_Main()
{
    BSFixedString_ctor(BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_Main);
}
}   // namespace ns_init_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_Main

// @f4 0x142a9f4e0  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_Main {
extern unsigned char BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_Main();

void init_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_Main()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_Main);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_Main

// @f4 0x142a9f500  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_Main {
extern unsigned char BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_Main();

void init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_Main()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_Main);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_Main

// @f4 0x142a9f520  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_Main {
extern unsigned char BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_Main();

void init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_Main()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_Main);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_Main

// @f4 0x142a9f540  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_Main {
extern unsigned char BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_Main();

void init_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_Main()
{
    BSFixedString_ctor(BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_Main);
}
}   // namespace ns_init_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_Main

// @f4 0x142a9f560  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_Main {
extern unsigned char BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_Main();

void init_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_Main()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_Main);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_Main

// @f4 0x142a9f580  game/misc/Main.cpp:1402
extern int BSUntypedPointerHandle_21_5_hNull;
extern int Main_hDebugTextReference;

void init_Main_hDebugTextReference()
{
	Main_hDebugTextReference = BSUntypedPointerHandle_21_5_hNull;
}

// @f4 0x142a9f590  game/misc/Main.cpp:1394
namespace ns_init_Main_sp3DMenuRoot {
void atexit_Main_sp3DMenuRoot();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_Main_sp3DMenuRoot()
{
    atexit_atonexit(atexit_Main_sp3DMenuRoot);
}
}   // namespace ns_init_Main_sp3DMenuRoot

// @f4 0x142a9f5a0  game/misc/Main.cpp:1400
namespace ns_init_Main_spFog {
void atexit_Main_spFog();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_Main_spFog()
{
    atexit_atonexit(atexit_Main_spFog);
}
}   // namespace ns_init_Main_spFog

// @f4 0x142a9f5b0  game/misc/Main.cpp:1393
namespace ns_init_Main_spMenuRoot {
void atexit_Main_spMenuRoot();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_Main_spMenuRoot()
{
    atexit_atonexit(atexit_Main_spMenuRoot);
}
}   // namespace ns_init_Main_spMenuRoot

// @f4 0x142a9f5c0  game/misc/Main.cpp:1395
namespace ns_init_Main_spSkyRoot {
void atexit_Main_spSkyRoot();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_Main_spSkyRoot()
{
    atexit_atonexit(atexit_Main_spSkyRoot);
}
}   // namespace ns_init_Main_spSkyRoot

// @f4 0x142a9f5d0  game/misc/Main.cpp:1396
namespace ns_init_Main_spWeatherRoot {
void atexit_Main_spWeatherRoot();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_Main_spWeatherRoot()
{
    atexit_atonexit(atexit_Main_spWeatherRoot);
}
}   // namespace ns_init_Main_spWeatherRoot

// @f4 0x142a9f5e0  game/misc/Main.cpp:1392
namespace ns_init_Main_spWorldRoot {
void atexit_Main_spWorldRoot();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_Main_spWorldRoot()
{
    atexit_atonexit(atexit_Main_spWorldRoot);
}
}   // namespace ns_init_Main_spWorldRoot

// @f4 0x142a9f5f0  bsmain/BSAttachTechniques.h:86
void atexit_BSAttachTechniques_AttachTechniqueM_Main();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSAttachTechniques_AttachTechniqueM_Main()
{
    atexit_atonexit(atexit_BSAttachTechniques_AttachTechniqueM_Main);
}

// @f4 0x142a9f600  game/misc/Main.cpp:3657
namespace ns_init_ComplexWatchRefsA {
struct StackObj20
{
    void* m0; // +0x0
    void* m8; // +0x8
};

extern unsigned char BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern unsigned char ComplexWatchRefsA[];
extern unsigned char ComplexWatchRefsA_iSize[];
void BSTArrayBase_ctor(void*);
void BSTArrayBase_InitialReserve(void*, void*, int, int);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_ComplexWatchRefsA();

void init_ComplexWatchRefsA()
{
    BSTArrayHeapAllocator_ctor(ComplexWatchRefsA);
    BSTArrayBase_ctor(ComplexWatchRefsA_iSize);
    {
        StackObj20 tmp;
        tmp.m0 = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        tmp.m8 = ComplexWatchRefsA;
        BSTArrayBase_InitialReserve(ComplexWatchRefsA_iSize, &tmp, 8 + 2, 8);
    }
    atexit_atonexit(atexit_ComplexWatchRefsA);
}
}   // namespace ns_init_ComplexWatchRefsA

// @f4 0x142a9f660  bscore/bscoremath.h:47
namespace ns_init_DEG_15_Main {
extern float DEG_1_Main;
extern float real_41700000;
extern float DEG_15_Main;

void init_DEG_15_Main()
{
	DEG_15_Main = real_41700000 * DEG_1_Main;
}
}   // namespace ns_init_DEG_15_Main

// @f4 0x142a9f680  bscore/bscoremath.h:44
namespace ns_init_DEG_1_Main {
extern float DEG_TO_RAD_Main;
extern float DEG_1_Main;

void init_DEG_1_Main()
{
    DEG_1_Main = DEG_TO_RAD_Main;
}
}   // namespace ns_init_DEG_1_Main

// @f4 0x142a9f6a0  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_Main[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_Main()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_Main, 0);
}

// @f4 0x142a9f720  gamebryo/corelibs/niparticle/niparticle.h:25
extern unsigned char NiParticleSDMObject_Main[];
void NiParticleSDM_ctor(void*);

void init_NiParticleSDMObject_Main()
{
    NiParticleSDM_ctor(NiParticleSDMObject_Main);
}

// @f4 0x142aa03f0  game/misc/Main.cpp:1432
namespace ns_init_bPauseOnAltTab {


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting bPauseOnAltTab;   // INISetting "bPauseOnAltTab:General"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_bPauseOnAltTab();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bPauseOnAltTab:General": registers it with the INISettingCollection.
// src: STRING "bPauseOnAltTab:General" (the key of the setting at bPauseOnAltTab)
void InitINISetting_bPauseOnAltTab_General()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&bPauseOnAltTab);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_bPauseOnAltTab);
}
}   // namespace ns_init_bPauseOnAltTab

// @f4 0x142aa0b10  game/misc/Main.cpp:7071
namespace ns_init_MainSinks_characterCollisionPlayerEventAdapter {
void atexit_MainSinks_characterCollisionPlayerEventAdapter();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object MainSinks_characterCollisionPlayerEventAdapter is statically initialised with the CharacterCollisionMessagePlayerAdapter vtable)
// Registers the exit-time destructor of that CharacterCollisionMessagePlayerAdapter object.
int RegisterExitDestructor_CharacterCollisionMessagePlayerAdapter()
{
    return atexit_atonexit(atexit_MainSinks_characterCollisionPlayerEventAdapter);
}
}   // namespace ns_init_MainSinks_characterCollisionPlayerEventAdapter

// @f4 0x142aa0b20  game/misc/Main.cpp:991
namespace ns_init_dataHandlerPostBuildFileListSource {
struct FileListEventQueue
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;
};

union FileListEventLock
{
    BSSpinLock fields;
    volatile uint64_t state;
};

struct FileListEventSource
{
    FileListEventLock lock;
    FileListEventQueue sinks;
    FileListEventQueue pendingRegistrations;
    FileListEventQueue pendingRemovals;
    uint8_t notifyDepth;
};

extern FileListEventSource dataHandlerPostBuildFileListSource;
extern FileListEventSource* BSTSingletonExplicit_pInstanceS_TESDataHandlerPostBuildFileListSource;

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* array);
void atexit_dataHandlerPostBuildFileListSource();
void atexit_atonexit(void (*destroy)());

// src: PC_PDB_2019 0x142aa0b20
void InitDataHandlerPostBuildFileListSource()
{
    FileListEventSource& source = dataHandlerPostBuildFileListSource;
    source.lock.fields.lockCount = 0;
    source.lock.state;
    BSTArrayHeapAllocator_ctor(&source.sinks.allocator);
    BSTArrayBase_ctor(&source.sinks.array);
    BSTArrayHeapAllocator_ctor(&source.pendingRegistrations.allocator);
    BSTArrayBase_ctor(&source.pendingRegistrations.array);
    BSTArrayHeapAllocator_ctor(&source.pendingRemovals.allocator);
    BSTArrayBase_ctor(&source.pendingRemovals.array);
    BSTSingletonExplicit_pInstanceS_TESDataHandlerPostBuildFileListSource = &source;
    source.notifyDepth = 0;
    atexit_atonexit(atexit_dataHandlerPostBuildFileListSource);
}
}   // namespace ns_init_dataHandlerPostBuildFileListSource

// @f4 0x142aa0bb0  game/misc/Main.cpp:7073
namespace ns_init_MainSinks_doorObstacleAdapter {
void atexit_MainSinks_doorObstacleAdapter();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object MainSinks_doorObstacleAdapter is statically initialised with the DoorObstacleAdapter vtable)
// Registers the exit-time destructor of that DoorObstacleAdapter object.
int RegisterExitDestructor_DoorObstacleAdapter()
{
    return atexit_atonexit(atexit_MainSinks_doorObstacleAdapter);
}
}   // namespace ns_init_MainSinks_doorObstacleAdapter

// @f4 0x142aa0c30  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_Main {
extern float fHk2BSScaleSC_Main;
extern float fBS2HkScaleSC_Main;

float init_bhkConvert_fBS2HkScaleSC_Main()
{
    fBS2HkScaleSC_Main = 1.0f / fHk2BSScaleSC_Main;
    return 1.0f / fHk2BSScaleSC_Main;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_Main

// @f4 0x142aa1350  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_Main {
extern float DEG_15_Main;
extern float fMaxAngleToConsiderForwardC_Main;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_Main()
{
    fMaxAngleToConsiderForwardC_Main = DEG_15_Main;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_Main

// @f4 0x142aa1370  bsanimation/AnimationSpeedInformation.h:148
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_Main {
extern float DEG_15_Main;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_Main;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_Main()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_Main = DEG_15_Main;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_Main

// @f4 0x142aa1550  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_Main {
extern float DEG_1_Main;
extern float fSmallAngleS_Main;

void init_Movement_Constants_fSmallAngleS_Main()
{
    fSmallAngleS_Main = DEG_1_Main;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_Main

// @f4 0x142aa1570  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_Main {
extern float DEG_1_Main;
extern float fSmallAngleSpeedS_Main;

void init_Movement_Constants_fSmallAngleSpeedS_Main()
{
    fSmallAngleSpeedS_Main = DEG_1_Main;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_Main

// @f4 0x142aa1930  game/misc/Main.cpp:1642
namespace ns_init_iFileLogging {


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting iFileLogging;   // INISetting "iFileLogging:MESSAGES"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_iFileLogging();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "iFileLogging:MESSAGES": registers it with the INISettingCollection.
// src: STRING "iFileLogging:MESSAGES" (the key of the setting at iFileLogging)
void InitINISetting_iFileLogging_MESSAGES()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&iFileLogging);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_iFileLogging);
}
}   // namespace ns_init_iFileLogging

// @f4 0x142aa1cf0  game/misc/Main.cpp:7069
namespace ns_init_MainSinks_movementAvoidBoxManagerEventAdapter {
void atexit_MainSinks_movementAvoidBoxManagerEventAdapter();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object MainSinks_movementAvoidBoxManagerEventAdapter is statically initialised with the MovementAvoidBoxEventAdapter vtable)
// Registers the exit-time destructor of that MovementAvoidBoxEventAdapter object.
int RegisterExitDestructor_MovementAvoidBoxEventAdapter()
{
    return atexit_atonexit(atexit_MainSinks_movementAvoidBoxManagerEventAdapter);
}
}   // namespace ns_init_MainSinks_movementAvoidBoxManagerEventAdapter

// @f4 0x142aa1ee0  game/misc/Main.cpp:1423
namespace ns_init_pPlayer {
void atexit_pPlayer();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_pPlayer()
{
    atexit_atonexit(atexit_pPlayer);
}
}   // namespace ns_init_pPlayer

// @f4 0x142aa2010  game/misc/Main.cpp:7070
namespace ns_init_MainSinks_pathManagerPositionPlayerEventAdapter {
void atexit_MainSinks_pathManagerPositionPlayerEventAdapter();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object MainSinks_pathManagerPositionPlayerEventAdapter is statically initialised with the PathManagerPositionPlayerAdapter vtable)
// Registers the exit-time destructor of that PathManagerPositionPlayerAdapter object.
int RegisterExitDestructor_PathManagerPositionPlayerAdapter()
{
    return atexit_atonexit(atexit_MainSinks_pathManagerPositionPlayerEventAdapter);
}
}   // namespace ns_init_MainSinks_pathManagerPositionPlayerEventAdapter

// @f4 0x142aa20e0  bsscript/bsscriptconstants.h:46
namespace ns_init_BSScript_Constants_sBaseObjectNameC_Main {
class BSFixedString;

extern BSFixedString sBaseObjectNameC_Main;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sBaseObjectNameC_Main();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sBaseObjectNameC_Main()
{
    BSFixedString_ctor_char(&sBaseObjectNameC_Main, "ScriptObject");
    atexit_atonexit(atexit_BSScript_Constants_sBaseObjectNameC_Main);
}
}   // namespace ns_init_BSScript_Constants_sBaseObjectNameC_Main

// @f4 0x142aa2110  game/misc/Main.cpp:1713
namespace ns_init_sBasePathS {

struct SettingCollection
{
    virtual ~SettingCollection();
    virtual void Register(Setting* setting);
};

extern __declspec(thread) int32_t etMemContextS;
extern SettingCollection* SettingT_RegSettingCollection_pCollection;
extern Setting sBasePathS;

void SettingT_RegSettingCollection_InitCollection();
void atexit_sBasePathS();
int atexit_atonexit(void (*cleanup)());

int init_sBasePathS()
{
    int32_t* context = &etMemContextS;
    const int32_t previous = etMemContextS;
    *context = 0x63;
    SettingT_RegSettingCollection_InitCollection();
    SettingT_RegSettingCollection_pCollection->Register(&sBasePathS);
    *context = previous;
    return atexit_atonexit(atexit_sBasePathS);
}
}   // namespace ns_init_sBasePathS

// @f4 0x142aa2290  game/misc/Main.cpp:1471
namespace ns_init_sCellResourceIndexFileList {


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting sCellResourceIndexFileList;   // INISetting "sCellResourceIndexFileList:Archive"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_sCellResourceIndexFileList();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "sCellResourceIndexFileList:Archive": registers it with the INISettingCollection.
// src: STRING "sCellResourceIndexFileList:Archive" (the key of the setting at sCellResourceIndexFileList)
void InitINISetting_sCellResourceIndexFileList_Archive()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&sCellResourceIndexFileList);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_sCellResourceIndexFileList);
}
}   // namespace ns_init_sCellResourceIndexFileList

// @f4 0x142aa24d0  bsscript/bsscriptconstants.h:42
namespace ns_init_BSScript_Constants_sEmptyStateNameC_Main {
extern unsigned char str_empty[];
extern unsigned char sEmptyStateNameC_Main[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sEmptyStateNameC_Main();

void init_BSScript_Constants_sEmptyStateNameC_Main()
{
    BSFixedString_ctor_char(sEmptyStateNameC_Main, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sEmptyStateNameC_Main);
}
}   // namespace ns_init_BSScript_Constants_sEmptyStateNameC_Main

// @f4 0x142aa25c0  game/misc/Main.cpp:1470
namespace ns_init_sGeometryPackageList {


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting sGeometryPackageList;   // INISetting "sGeometryPackageList:Archive"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_sGeometryPackageList();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "sGeometryPackageList:Archive": registers it with the INISettingCollection.
// src: STRING "sGeometryPackageList:Archive" (the key of the setting at sGeometryPackageList)
void InitINISetting_sGeometryPackageList_Archive()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&sGeometryPackageList);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_sGeometryPackageList);
}
}   // namespace ns_init_sGeometryPackageList

// @f4 0x142aa2740  game/misc/Main.cpp:1456
namespace ns_init_sResourceArchive2List {


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting sResourceArchive2List;   // INISetting "sResourceArchive2List:Archive"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_sResourceArchive2List();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "sResourceArchive2List:Archive": registers it with the INISettingCollection.
// src: STRING "sResourceArchive2List:Archive" (the key of the setting at sResourceArchive2List)
void InitINISetting_sResourceArchive2List_Archive()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&sResourceArchive2List);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_sResourceArchive2List);
}
}   // namespace ns_init_sResourceArchive2List

// @f4 0x142aa27a0  game/misc/Main.cpp:1461
namespace ns_init_sResourceArchiveList2 {


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting sResourceArchiveList2;   // INISetting "sResourceArchiveList2:Archive"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_sResourceArchiveList2();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "sResourceArchiveList2:Archive": registers it with the INISettingCollection.
// src: STRING "sResourceArchiveList2:Archive" (the key of the setting at sResourceArchiveList2)
void InitINISetting_sResourceArchiveList2_Archive()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&sResourceArchiveList2);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_sResourceArchiveList2);
}
}   // namespace ns_init_sResourceArchiveList2

// @f4 0x142aa2800  game/misc/Main.cpp:1455
namespace ns_init_sResourceArchiveList {


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting sResourceArchiveList;   // INISetting "sResourceArchiveList:Archive"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_sResourceArchiveList();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "sResourceArchiveList:Archive": registers it with the INISettingCollection.
// src: STRING "sResourceArchiveList:Archive" (the key of the setting at sResourceArchiveList)
void InitINISetting_sResourceArchiveList_Archive()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&sResourceArchiveList);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_sResourceArchiveList);
}
}   // namespace ns_init_sResourceArchiveList

// @f4 0x142aa2860  game/misc/Main.cpp:1457
namespace ns_init_sResourceArchiveMemoryCacheList {


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting sResourceArchiveMemoryCacheList;   // INISetting "sResourceArchiveMemoryCacheList:Archive"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_sResourceArchiveMemoryCacheList();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "sResourceArchiveMemoryCacheList:Archive": registers it with the INISettingCollection.
// src: STRING "sResourceArchiveMemoryCacheList:Archive" (the key of the setting at sResourceArchiveMemoryCacheList)
void InitINISetting_sResourceArchiveMemoryCacheList_Archive()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&sResourceArchiveMemoryCacheList);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_sResourceArchiveMemoryCacheList);
}
}   // namespace ns_init_sResourceArchiveMemoryCacheList

// @f4 0x142aa28c0  game/misc/Main.cpp:1473
namespace ns_init_sResourceArchiveRetainFileNameList {


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting sResourceArchiveRetainFileNameList;   // INISetting "sResourceArchiveRetainFileNameList:Archive"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_sResourceArchiveRetainFileNameList();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "sResourceArchiveRetainFileNameList:Archive": registers it with the INISettingCollection.
// src: STRING "sResourceArchiveRetainFileNameList:Archive" (the key of the setting at sResourceArchiveRetainFileNameList)
void InitINISetting_sResourceArchiveRetainFileNameList_Archive()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&sResourceArchiveRetainFileNameList);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_sResourceArchiveRetainFileNameList);
}
}   // namespace ns_init_sResourceArchiveRetainFileNameList

// @f4 0x142aa2920  game/misc/Main.cpp:1466
namespace ns_init_sResourceDataDirsFinal {
struct Registration;
struct Registry
{
    virtual void Reset();
    virtual void Register(Registration* registration);
};

extern __declspec(thread) int32_t etMemContextS;
extern Registry* SettingT_INISettingCollection_pCollection;
extern Registration sResourceDataDirsFinal;

void SettingT_INISettingCollection_InitCollection();
void atexit_sResourceDataDirsFinal();
void atexit_atonexit(void (*cleanup)());

void init_sResourceDataDirsFinal()
{

    const int32_t previousContext = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Register(&sResourceDataDirsFinal);
    etMemContextS = previousContext;
    atexit_atonexit(atexit_sResourceDataDirsFinal);
}
}   // namespace ns_init_sResourceDataDirsFinal

// @f4 0x142aa2980  game/misc/Main.cpp:1445
namespace ns_init_sResourceIndexFileList {


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting sResourceIndexFileList;   // INISetting "sResourceIndexFileList:Archive"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_sResourceIndexFileList();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "sResourceIndexFileList:Archive": registers it with the INISettingCollection.
// src: STRING "sResourceIndexFileList:Archive" (the key of the setting at sResourceIndexFileList)
void InitINISetting_sResourceIndexFileList_Archive()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&sResourceIndexFileList);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_sResourceIndexFileList);
}
}   // namespace ns_init_sResourceIndexFileList

// @f4 0x142aa29e0  game/misc/Main.cpp:1451
namespace ns_init_sResourceStartUpArchiveList {


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting sResourceStartUpArchiveList;   // INISetting "sResourceStartUpArchiveList:Archive"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_sResourceStartUpArchiveList();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "sResourceStartUpArchiveList:Archive": registers it with the INISettingCollection.
// src: STRING "sResourceStartUpArchiveList:Archive" (the key of the setting at sResourceStartUpArchiveList)
void InitINISetting_sResourceStartUpArchiveList_Archive()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&sResourceStartUpArchiveList);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_sResourceStartUpArchiveList);
}
}   // namespace ns_init_sResourceStartUpArchiveList

// @f4 0x142aa2a40  bsscript/bsscriptconstants.h:45
namespace ns_init_BSScript_Constants_sSelfVarNameC_Main {
class BSFixedString;

extern BSFixedString sSelfVarNameC_Main;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sSelfVarNameC_Main();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sSelfVarNameC_Main()
{
    BSFixedString_ctor_char(&sSelfVarNameC_Main, "self");
    atexit_atonexit(atexit_BSScript_Constants_sSelfVarNameC_Main);
}
}   // namespace ns_init_BSScript_Constants_sSelfVarNameC_Main

// @f4 0x142aa2c50  bsscript/bsscriptconstants.h:44
namespace ns_init_BSScript_Constants_sStateVarNameC_Main {
class BSFixedString;

extern BSFixedString sStateVarNameC_Main;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sStateVarNameC_Main();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sStateVarNameC_Main()
{
    BSFixedString_ctor_char(&sStateVarNameC_Main, "::State");
    atexit_atonexit(atexit_BSScript_Constants_sStateVarNameC_Main);
}
}   // namespace ns_init_BSScript_Constants_sStateVarNameC_Main

// @f4 0x142aa30a0  bsscript/bsscriptconstants.h:43
namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_Main {

extern FixedString sUngroupedPropertyGroupNameC_Main;

void BSFixedString_ctor_char(FixedString* string, const char* text);
int atexit_atonexit(void (*cleanup)());
void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_Main();

int init_BSScript_Constants_sUngroupedPropertyGroupNameC_Main()
{
    BSFixedString_ctor_char(&sUngroupedPropertyGroupNameC_Main, "");
    return atexit_atonexit(atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_Main);
}
}   // namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_Main

// @f4 0x142aa30d0  game/misc/Main.cpp:7072
namespace ns_init_MainSinks_sleepWaitMovementAdapter {
void atexit_MainSinks_sleepWaitMovementAdapter();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object MainSinks_sleepWaitMovementAdapter is statically initialised with the PlayerSleepWaitMovementControllerAdapter vtable)
// Registers the exit-time destructor of that PlayerSleepWaitMovementControllerAdapter object.
int RegisterExitDestructor_PlayerSleepWaitMovementControllerAdapter()
{
    return atexit_atonexit(atexit_MainSinks_sleepWaitMovementAdapter);
}
}   // namespace ns_init_MainSinks_sleepWaitMovementAdapter

// @f4 0x142aa30e0  game/misc/Main.cpp:1609
void atexit_spcameraPath();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_spcameraPath()
{
    atexit_atonexit(atexit_spcameraPath);
}

// @f4 0x142aa3330  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_Main {
extern float fBS2HkScaleSC_Main;
extern float vBS2HkScaleSC_Main;
extern float vBS2HkScaleSC_m128_f32_1_Main;
extern float vBS2HkScaleSC_m128_f32_2_Main;

void init_bhkConvert_vBS2HkScaleSC_Main()
{
	vBS2HkScaleSC_Main = fBS2HkScaleSC_Main;
	vBS2HkScaleSC_m128_f32_1_Main = fBS2HkScaleSC_Main;
	vBS2HkScaleSC_m128_f32_2_Main = fBS2HkScaleSC_Main;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_Main

// @f4 0x142aa3360  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_Main {
extern float fHk2BSScaleSC_Main;
extern float vHk2BSScaleSC_Main;
extern float vHk2BSScaleSC_m128_f32_1_Main;
extern float vHk2BSScaleSC_m128_f32_2_Main;

void init_bhkConvert_vHk2BSScaleSC_Main()
{
	vHk2BSScaleSC_Main = fHk2BSScaleSC_Main;
	vHk2BSScaleSC_m128_f32_1_Main = fHk2BSScaleSC_Main;
	vHk2BSScaleSC_m128_f32_2_Main = fHk2BSScaleSC_Main;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_Main

// @f4 0x142bd96b0
extern "C" extern NiPtrElem BSTSingletonSDMBase_pinstanceS_Pathing[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray() {
    int i = 0x1fffff;
    NiPtrElem* p = BSTSingletonSDMBase_pinstanceS_Pathing;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}

// @f4 0x142bd9710
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_Main()
{
}

// @f4 0x142bd9720
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSDistantObjectBlock_Main()
{
}

// @f4 0x142bd9730
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSDistantTreeBlock_Main()
{
}

// @f4 0x142bd9740
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainChunk_Main()
{
}

// @f4 0x142bd9750
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_Main()
{
}

// @f4 0x142bd9760
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_Main()
{
}

// @f4 0x142bd9770
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_Main {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_Main()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_Main

// @f4 0x142bd9780
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSCombinedCellGeometryDB_Data_Main {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSCombinedCellGeometryDB_Data_Main()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSCombinedCellGeometryDB_Data_Main

// @f4 0x142bd9790
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_Main {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_Main()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_Main

// @f4 0x142bd97a0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSCombinedCellGeometryDB_ModelDB_Main {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSCombinedCellGeometryDB_ModelDB_Main()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSCombinedCellGeometryDB_ModelDB_Main

// @f4 0x142bd97b0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSPrecomputedVisibility_Main {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSPrecomputedVisibility_Main()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSPrecomputedVisibility_Main

// @f4 0x142bd97c0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSFaceGenDB_FG_Main {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSFaceGenDB_FG_Main()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSFaceGenDB_FG_Main

// @f4 0x142bd97d0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSFaceGenDB_TRI_Main {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSFaceGenDB_TRI_Main()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSFaceGenDB_TRI_Main

// @f4 0x142bd97e0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_Main {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_Main()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_Main

// @f4 0x142bd97f0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_Main {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_Main()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_Main

// @f4 0x142bd9800
namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_Main {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes;
void BSFixedString_dtor(void *object);

void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_Main() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes); }
}   // namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_Main

// @f4 0x142bd9810
namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureRangeParamTypes_Main {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_kProcedureRangeParamTypes;
void BSFixedString_dtor(void *object);

void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureRangeParamTypes_Main() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_kProcedureRangeParamTypes); }
}   // namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureRangeParamTypes_Main

// @f4 0x142bd9820
namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureSandboxParamTypes_Main {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_kProcedureSandboxParamTypes;
void BSFixedString_dtor(void *object);

void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureSandboxParamTypes_Main() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_kProcedureSandboxParamTypes); }
}   // namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureSandboxParamTypes_Main

// @f4 0x142bd9830
namespace ns_atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_Main {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_Main() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_Main

// @f4 0x142bd9840
namespace ns_atexit_BGSTypedItem_BGSProcedureRangeExecState_IProcedureTreeExecState_TypeName_Main {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSProcedureRangeExecState_IProcedureTreeExecState_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureRangeExecState_IProcedureTreeExecState_TypeName_Main() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureRangeExecState_IProcedureTreeExecState_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSProcedureRangeExecState_IProcedureTreeExecState_TypeName_Main

// @f4 0x142bd9850
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureSandboxExecState_Main {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureSandboxExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureSandboxExecState_Main() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureSandboxExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureSandboxExecState_Main

// @f4 0x142bd9860
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_Main {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeProcedure;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_Main() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeProcedure); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_Main

// @f4 0x142bd9870
namespace ns_atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_Main {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_Main() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_Main

// @f4 0x142bd9880
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_Main {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_Main() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_Main

// @f4 0x142bd9890
namespace ns_atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_Main {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_Main() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_Main

// @f4 0x142bd98a0
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_Main {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_Main() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_Main

// @f4 0x142bd98b0
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_Main {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_Main() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_Main

// @f4 0x142bd98c0
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_Main {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_Main() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_Main

// @f4 0x142bd98d0
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_Main() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName); }

// @f4 0x142bd98e0
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_Main {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_Main() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_Main

// @f4 0x142bd98f0
namespace ns_atexit_Main_sp3DMenuRoot {
struct NiRefObject
{
    virtual ~NiRefObject();
    virtual void DeleteThis();
    volatile long refs;
};
extern NiRefObject* Main_sp3DMenuRoot;

void atexit_Main_sp3DMenuRoot()
{
    NiRefObject* object = Main_sp3DMenuRoot;
    if (object && _InterlockedDecrement(&object->refs) == 0)
        object->DeleteThis();
}
}   // namespace ns_atexit_Main_sp3DMenuRoot

// @f4 0x142bd9910
namespace ns_atexit_Main_spFog {
struct NiRefObject
{
    virtual ~NiRefObject();
    virtual void DeleteThis();
    volatile long refs;
};
extern NiRefObject* Main_spFog;

void atexit_Main_spFog()
{
    NiRefObject* object = Main_spFog;
    if (object && _InterlockedDecrement(&object->refs) == 0)
        object->DeleteThis();
}
}   // namespace ns_atexit_Main_spFog

// @f4 0x142bd9930
namespace ns_atexit_Main_spMenuRoot {
struct NiRefObject
{
    virtual ~NiRefObject();
    virtual void DeleteThis();
    volatile long refs;
};
extern NiRefObject* Main_spMenuRoot;

void atexit_Main_spMenuRoot()
{
    NiRefObject* object = Main_spMenuRoot;
    if (object && _InterlockedDecrement(&object->refs) == 0)
        object->DeleteThis();
}
}   // namespace ns_atexit_Main_spMenuRoot

// @f4 0x142bd9950
namespace ns_atexit_Main_spSkyRoot {
struct NiRefObject
{
    virtual ~NiRefObject();
    virtual void DeleteThis();
    volatile long refs;
};
extern NiRefObject* Main_spSkyRoot;

void atexit_Main_spSkyRoot()
{
    NiRefObject* object = Main_spSkyRoot;
    if (object && _InterlockedDecrement(&object->refs) == 0)
        object->DeleteThis();
}
}   // namespace ns_atexit_Main_spSkyRoot

// @f4 0x142bd9970
namespace ns_atexit_Main_spWeatherRoot {
struct NiRefObject
{
    virtual ~NiRefObject();
    virtual void DeleteThis();
    volatile long refs;
};
extern NiRefObject* Main_spWeatherRoot;

void atexit_Main_spWeatherRoot()
{
    NiRefObject* object = Main_spWeatherRoot;
    if (object && _InterlockedDecrement(&object->refs) == 0)
        object->DeleteThis();
}
}   // namespace ns_atexit_Main_spWeatherRoot

// @f4 0x142bd9990
namespace ns_atexit_Main_spWorldRoot {
struct NiRefObject
{
    virtual ~NiRefObject();
    virtual void DeleteThis();
    volatile long refs;
};
extern NiRefObject* Main_spWorldRoot;

void atexit_Main_spWorldRoot()
{
    NiRefObject* object = Main_spWorldRoot;
    if (object && _InterlockedDecrement(&object->refs) == 0)
        object->DeleteThis();
}
}   // namespace ns_atexit_Main_spWorldRoot

// @f4 0x142bd99b0
namespace ns_atexit_BSAttachTechniques_AttachTechniqueM_Main {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char AttachTechniqueM_at_8_Main;
void BSTScatterTableBase_dtor_BSAttachTechniques(void *object);

void atexit_BSAttachTechniques_AttachTechniqueM_Main() { BSTScatterTableBase_dtor_BSAttachTechniques(&AttachTechniqueM_at_8_Main); }
}   // namespace ns_atexit_BSAttachTechniques_AttachTechniqueM_Main

// @f4 0x142bd99c0
namespace ns_atexit_ComplexWatchRefsA {
struct NiRefObject
{
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long refCount;
};

struct WatchedReference
{
    unsigned char precedingBases[0x20];
    NiRefObject handleRef;
};

extern BSTArrayHeapAllocator ComplexWatchRefsA;
extern BSTArrayBase ComplexWatchRefsA_iSize;

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// src: PC_PDB_2019 0x142bd99c0
void DestroyComplexWatchRefsA()
{
    WatchedReference** entry = static_cast<WatchedReference**>(ComplexWatchRefsA.data);
    if (entry != nullptr)
    {
        const uint32_t count = ComplexWatchRefsA_iSize.size;
        if (count != 0)
        {
            size_t remaining = count;
            do
            {
                WatchedReference* reference = *entry;
                if (reference != nullptr)
                {
                    NiRefObject* handle = &reference->handleRef;
                    if ((_InterlockedDecrement(&handle->refCount) & 0x3ff) == 0)
                        handle->DeleteThis();
                }
                ++entry;
            } while (--remaining != 0);
        }
        ComplexWatchRefsA.Deallocate();
        ComplexWatchRefsA_iSize.size = 0;
    }
    BSTArrayBase_dtor(&ComplexWatchRefsA_iSize);
    BSTArrayHeapAllocator_dtor(&ComplexWatchRefsA);
}
}   // namespace ns_atexit_ComplexWatchRefsA

// @f4 0x142bd9a50
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PositionPlayerJob_JList;
void BSJobs_JobList_dtor(void *object);

void atexit_PositionPlayerJob_JList() { BSJobs_JobList_dtor(&PositionPlayerJob_JList); }

// @f4 0x142bda2e0
namespace ns_atexit_bPauseOnAltTab {


extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* bPauseOnAltTab;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "bPauseOnAltTab:General" (the key of the setting at bPauseOnAltTab)
void DestroyINISetting_bPauseOnAltTab_General()
{
	bPauseOnAltTab = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&bPauseOnAltTab));
	Setting_dtor(&bPauseOnAltTab);
}
}   // namespace ns_atexit_bPauseOnAltTab

// @f4 0x142bda7a0
namespace ns_atexit_MainSinks_characterCollisionPlayerEventAdapter {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char BSTEventSink_PositionPlayerEvent_vftable;
extern void* MainSinks_characterCollisionPlayerEventAdapter;

void atexit_MainSinks_characterCollisionPlayerEventAdapter()
{
    MainSinks_characterCollisionPlayerEventAdapter = &BSTEventSink_PositionPlayerEvent_vftable;
}
}   // namespace ns_atexit_MainSinks_characterCollisionPlayerEventAdapter

// @f4 0x142bda7b0
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char cullHA;
void HighActorCuller_dtor(void *object);

void atexit_Main_Swap_cullHA() { HighActorCuller_dtor(&cullHA); }

// @f4 0x142bda7c0
namespace ns_atexit_dataHandlerPostBuildFileListSource {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

extern unsigned char dataHandlerPostBuildFileListSource[];
extern void* BSTSingletonExplicit_pInstanceS_TESDataHandlerPostBuildFileListSource;
void BSTEventSource_TESDataHandlerPostBuildFileListEvent_dtor(void*);

void atexit_dataHandlerPostBuildFileListSource()
{
    BSTSingletonExplicit_pInstanceS_TESDataHandlerPostBuildFileListSource = 0;
    BSTEventSource_TESDataHandlerPostBuildFileListEvent_dtor(dataHandlerPostBuildFileListSource);
}
}   // namespace ns_atexit_dataHandlerPostBuildFileListSource

// @f4 0x142bda7e0
namespace ns_atexit_MainSinks_doorObstacleAdapter {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char BSTEventSink_TESOpenCloseEvent_vftable;
extern void* MainSinks_doorObstacleAdapter;

void atexit_MainSinks_doorObstacleAdapter()
{
    MainSinks_doorObstacleAdapter = &BSTEventSink_TESOpenCloseEvent_vftable;
}
}   // namespace ns_atexit_MainSinks_doorObstacleAdapter

// @f4 0x142bda7f0
namespace ns_atexit_fAudioRumblePowerAttackAdj {


extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* fAudioRumblePowerAttackAdj;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fAudioRumblePowerAttackAdj:audio" (the key of the setting at fAudioRumblePowerAttackAdj)
void DestroyINISetting_fAudioRumblePowerAttackAdj_audio()
{
	fAudioRumblePowerAttackAdj = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&fAudioRumblePowerAttackAdj));
	Setting_dtor(&fAudioRumblePowerAttackAdj);
}
}   // namespace ns_atexit_fAudioRumblePowerAttackAdj

// @f4 0x142bda870
namespace ns_atexit_fHavokTauRatio {
class Setting;

void SettingT_GameSettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection game settings register with.  src: RTTI; virtual order: modding community
class GameSettingCollection {
public:
    virtual ~GameSettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern GameSettingCollection* SettingT_GameSettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_GameSettingCollection_InitCollection();
        SettingT_GameSettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The game setting "fHavokTauRatio".
extern SettingT<GameSettingCollection> fHavokTauRatio;

// Exit-time destructor of the game setting "fHavokTauRatio".  src: STRING "fHavokTauRatio" (the setting's key)
void DestroyGameSetting_fHavokTauRatio()
{
    fHavokTauRatio.~SettingT();
}
}   // namespace ns_atexit_fHavokTauRatio

// @f4 0x142bdabf0
namespace ns_atexit_fMaxActorVegetationCollisionDistance {


extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* fMaxActorVegetationCollisionDistance;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fMaxActorVegetationCollisionDistance:General" (the key of the setting at fMaxActorVegetationCollisionDistance)
void DestroyINISetting_fMaxActorVegetationCollisionDistance_General()
{
	fMaxActorVegetationCollisionDistance = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&fMaxActorVegetationCollisionDistance));
	Setting_dtor(&fMaxActorVegetationCollisionDistance);
}
}   // namespace ns_atexit_fMaxActorVegetationCollisionDistance

// @f4 0x142bdaf70
namespace ns_atexit_iFileLogging {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "iFileLogging:MESSAGES".
extern SettingT<INISettingCollection> iFileLogging;

// Exit-time destructor of the INI setting "iFileLogging:MESSAGES".  src: STRING "iFileLogging:MESSAGES" (the setting's key)
void DestroyINISetting_iFileLogging_MESSAGES()
{
    iFileLogging.~SettingT();
}
}   // namespace ns_atexit_iFileLogging

// @f4 0x142bdb1f0
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BSTSingletonImplicit_StageEventSource_QInstance_instance;
void BSTEventSource_MainStatus_StageEvent_dtor(void *object);

void atexit_BSTSingletonImplicit_instance_StageEventSource() { BSTEventSource_MainStatus_StageEvent_dtor(&BSTSingletonImplicit_StageEventSource_QInstance_instance); }

// @f4 0x142bdb200
namespace ns_atexit_MainSinks_movementAvoidBoxManagerEventAdapter {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char BSTEventSink_PositionPlayerEvent_vftable;
extern void* MainSinks_movementAvoidBoxManagerEventAdapter;

void atexit_MainSinks_movementAvoidBoxManagerEventAdapter()
{
    MainSinks_movementAvoidBoxManagerEventAdapter = &BSTEventSink_PositionPlayerEvent_vftable;
}
}   // namespace ns_atexit_MainSinks_movementAvoidBoxManagerEventAdapter

// @f4 0x142bdb350
namespace ns_atexit_pPlayer {
// The form part of a game object, in front of its reference count.
class FormPart
{
public:
    virtual ~FormPart();

    uint64_t unk08, unk10, unk18;
};

class PlayerCharacter : public FormPart, public BSHandleRefObject
{
};
extern NiPointer<PlayerCharacter> pPlayer;

// Exit-time destructor of the global counted pointer: gives back the reference it holds.
void atexit_pPlayer()
{
    pPlayer.~NiPointer<PlayerCharacter>();
}
}   // namespace ns_atexit_pPlayer

// @f4 0x142bdb440
namespace ns_atexit_MainSinks_pathManagerPositionPlayerEventAdapter {
struct TESSleepStopEvent;
struct TESWaitStartEvent;
struct TESWaitStopEvent;

// Receiver of one kind of game event.
template <class T>
class BSTEventSink
{
public:
    virtual ~BSTEventSink() {}
};

class PathManagerPositionPlayerAdapter :
    public BSTEventSink<PositionPlayerEvent>,
    public BSTEventSink<TESSleepStartEvent>,
    public BSTEventSink<TESSleepStopEvent>,
    public BSTEventSink<TESWaitStartEvent>,
    public BSTEventSink<TESWaitStopEvent>
{
};
extern PathManagerPositionPlayerAdapter MainSinks_pathManagerPositionPlayerEventAdapter;

// Exit-time destructor of the global object: every base class is destroyed, the last one first.
void atexit_MainSinks_pathManagerPositionPlayerEventAdapter()
{
    MainSinks_pathManagerPositionPlayerEventAdapter.PathManagerPositionPlayerAdapter::~PathManagerPositionPlayerAdapter();
}
}   // namespace ns_atexit_MainSinks_pathManagerPositionPlayerEventAdapter

// @f4 0x142bdb510
namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_Main {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_Main;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sBaseObjectNameC_Main() { BSFixedString_dtor(&sBaseObjectNameC_Main); }
}   // namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_Main

// @f4 0x142bdb520
namespace ns_atexit_sBasePathS {


extern RegSettingCollection* SettingT_RegSettingCollection_pCollection;
extern void* sBasePathS;
extern unsigned char SettingT_RegSettingCollection_vftable[];
void SettingT_RegSettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "sBasePath" (the key of the setting at sBasePathS)
void DestroyRegSetting_sBasePath()
{
	sBasePathS = SettingT_RegSettingCollection_vftable;
	SettingT_RegSettingCollection_InitCollection();
	SettingT_RegSettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&sBasePathS));
	Setting_dtor(&sBasePathS);
}
}   // namespace ns_atexit_sBasePathS

// @f4 0x142bdb620
namespace ns_atexit_sCellResourceIndexFileList {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "sCellResourceIndexFileList:Archive".
extern SettingT<INISettingCollection> sCellResourceIndexFileList;

// Exit-time destructor of the INI setting "sCellResourceIndexFileList:Archive".  src: STRING "sCellResourceIndexFileList:Archive" (the setting's key)
void DestroyINISetting_sCellResourceIndexFileList_Archive()
{
    sCellResourceIndexFileList.~SettingT();
}
}   // namespace ns_atexit_sCellResourceIndexFileList

// @f4 0x142bdb7a0
namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_Main {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_Main;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sEmptyStateNameC_Main() { BSFixedString_dtor(&sEmptyStateNameC_Main); }
}   // namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_Main

// @f4 0x142bdb830
namespace ns_atexit_sGeometryPackageList {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "sGeometryPackageList:Archive".
extern SettingT<INISettingCollection> sGeometryPackageList;

// Exit-time destructor of the INI setting "sGeometryPackageList:Archive".  src: STRING "sGeometryPackageList:Archive" (the setting's key)
void DestroyINISetting_sGeometryPackageList_Archive()
{
    sGeometryPackageList.~SettingT();
}
}   // namespace ns_atexit_sGeometryPackageList

// @f4 0x142bdb930
namespace ns_atexit_sResourceArchive2List {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "sResourceArchive2List:Archive".
extern SettingT<INISettingCollection> sResourceArchive2List;

// Exit-time destructor of the INI setting "sResourceArchive2List:Archive".  src: STRING "sResourceArchive2List:Archive" (the setting's key)
void DestroyINISetting_sResourceArchive2List_Archive()
{
    sResourceArchive2List.~SettingT();
}
}   // namespace ns_atexit_sResourceArchive2List

// @f4 0x142bdb970
namespace ns_atexit_sResourceArchiveList2 {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "sResourceArchiveList2:Archive".
extern SettingT<INISettingCollection> sResourceArchiveList2;

// Exit-time destructor of the INI setting "sResourceArchiveList2:Archive".  src: STRING "sResourceArchiveList2:Archive" (the setting's key)
void DestroyINISetting_sResourceArchiveList2_Archive()
{
    sResourceArchiveList2.~SettingT();
}
}   // namespace ns_atexit_sResourceArchiveList2

// @f4 0x142bdb9b0
namespace ns_atexit_sResourceArchiveList {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "sResourceArchiveList:Archive".
extern SettingT<INISettingCollection> sResourceArchiveList;

// Exit-time destructor of the INI setting "sResourceArchiveList:Archive".  src: STRING "sResourceArchiveList:Archive" (the setting's key)
void DestroyINISetting_sResourceArchiveList_Archive()
{
    sResourceArchiveList.~SettingT();
}
}   // namespace ns_atexit_sResourceArchiveList

// @f4 0x142bdb9f0
namespace ns_atexit_sResourceArchiveMemoryCacheList {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "sResourceArchiveMemoryCacheList:Archive".
extern SettingT<INISettingCollection> sResourceArchiveMemoryCacheList;

// Exit-time destructor of the INI setting "sResourceArchiveMemoryCacheList:Archive".  src: STRING "sResourceArchiveMemoryCacheList:Archive" (the setting's key)
void DestroyINISetting_sResourceArchiveMemoryCacheList_Archive()
{
    sResourceArchiveMemoryCacheList.~SettingT();
}
}   // namespace ns_atexit_sResourceArchiveMemoryCacheList

// @f4 0x142bdba30
namespace ns_atexit_sResourceArchiveRetainFileNameList {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "sResourceArchiveRetainFileNameList:Archive".
extern SettingT<INISettingCollection> sResourceArchiveRetainFileNameList;

// Exit-time destructor of the INI setting "sResourceArchiveRetainFileNameList:Archive".  src: STRING "sResourceArchiveRetainFileNameList:Archive" (the setting's key)
void DestroyINISetting_sResourceArchiveRetainFileNameList_Archive()
{
    sResourceArchiveRetainFileNameList.~SettingT();
}
}   // namespace ns_atexit_sResourceArchiveRetainFileNameList

// @f4 0x142bdba70
namespace ns_atexit_sResourceDataDirsFinal {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "sResourceDataDirsFinal:Archive".
extern SettingT<INISettingCollection> sResourceDataDirsFinal;

// Exit-time destructor of the INI setting "sResourceDataDirsFinal:Archive".  src: STRING "sResourceDataDirsFinal:Archive" (the setting's key)
void DestroyINISetting_sResourceDataDirsFinal_Archive()
{
    sResourceDataDirsFinal.~SettingT();
}
}   // namespace ns_atexit_sResourceDataDirsFinal

// @f4 0x142bdbab0
namespace ns_atexit_sResourceIndexFileList {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "sResourceIndexFileList:Archive".
extern SettingT<INISettingCollection> sResourceIndexFileList;

// Exit-time destructor of the INI setting "sResourceIndexFileList:Archive".  src: STRING "sResourceIndexFileList:Archive" (the setting's key)
void DestroyINISetting_sResourceIndexFileList_Archive()
{
    sResourceIndexFileList.~SettingT();
}
}   // namespace ns_atexit_sResourceIndexFileList

// @f4 0x142bdbaf0
namespace ns_atexit_sResourceStartUpArchiveList {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "sResourceStartUpArchiveList:Archive".
extern SettingT<INISettingCollection> sResourceStartUpArchiveList;

// Exit-time destructor of the INI setting "sResourceStartUpArchiveList:Archive".  src: STRING "sResourceStartUpArchiveList:Archive" (the setting's key)
void DestroyINISetting_sResourceStartUpArchiveList_Archive()
{
    sResourceStartUpArchiveList.~SettingT();
}
}   // namespace ns_atexit_sResourceStartUpArchiveList

// @f4 0x142bdbb30
namespace ns_atexit_BSScript_Constants_sSelfVarNameC_Main {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_Main;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sSelfVarNameC_Main() { BSFixedString_dtor(&sSelfVarNameC_Main); }
}   // namespace ns_atexit_BSScript_Constants_sSelfVarNameC_Main

// @f4 0x142bdbc80
namespace ns_atexit_BSScript_Constants_sStateVarNameC_Main {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_Main;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sStateVarNameC_Main() { BSFixedString_dtor(&sStateVarNameC_Main); }
}   // namespace ns_atexit_BSScript_Constants_sStateVarNameC_Main

// @f4 0x142bdbf50
namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_Main {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_Main;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_Main() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_Main); }
}   // namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_Main

// @f4 0x142bdbf60
namespace ns_atexit_MainSinks_sleepWaitMovementAdapter {
struct TESSleepStopEvent;
struct TESWaitStartEvent;
struct TESWaitStopEvent;

// Receiver of one kind of game event.
template <class T>
class BSTEventSink
{
public:
    virtual ~BSTEventSink() {}
};

class PlayerSleepWaitMovementControllerAdapter :
    public BSTEventSink<TESSleepStartEvent>,
    public BSTEventSink<TESSleepStopEvent>,
    public BSTEventSink<TESWaitStartEvent>,
    public BSTEventSink<TESWaitStopEvent>,
    public BSTEventSink<PositionPlayerEvent>
{
};
extern PlayerSleepWaitMovementControllerAdapter MainSinks_sleepWaitMovementAdapter;

// Exit-time destructor of the global object: every base class is destroyed, the last one first.
void atexit_MainSinks_sleepWaitMovementAdapter()
{
    MainSinks_sleepWaitMovementAdapter.PlayerSleepWaitMovementControllerAdapter::~PlayerSleepWaitMovementControllerAdapter();
}
}   // namespace ns_atexit_MainSinks_sleepWaitMovementAdapter

// @f4 0x142bdbfb0
namespace ns_atexit_Main_RunCameraPath_spcameraOffsetRef {
// The form part of a game object, in front of its reference count.
class FormPart
{
public:
    virtual ~FormPart();

    uint64_t unk08, unk10, unk18;
};

class ReferenceObject : public FormPart, public BSHandleRefObject
{
};
extern NiPointer<ReferenceObject> spcameraOffsetRef;

// Exit-time destructor of the global counted pointer: gives back the reference it holds.
void atexit_Main_RunCameraPath_spcameraOffsetRef()
{
    spcameraOffsetRef.~NiPointer<ReferenceObject>();
}
}   // namespace ns_atexit_Main_RunCameraPath_spcameraOffsetRef

// @f4 0x142bdbfe0
namespace ns_atexit_spcameraPath {
struct NiRefObject
{
    virtual ~NiRefObject();
    virtual void DeleteThis();
    volatile long refs;
};
extern NiRefObject* spcameraPath;

void atexit_spcameraPath()
{
    NiRefObject* object = spcameraPath;
    if (object && _InterlockedDecrement(&object->refs) == 0)
        object->DeleteThis();
}
}   // namespace ns_atexit_spcameraPath
