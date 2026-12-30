// Functions of Havok/behavior/utilities/classes/reflections/hkbVdbCommandsReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <stdint.h>
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <cstdint>
#include <windows.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/ThreadData.h"
#include "shared/hkObj.h"
#include "shared/hkRefObj.h"
#include "shared/hkTypeInfo.h"
#include "havok_base.h"

// @f4 0x141dea470  Havok/behavior/utilities/classes/reflections/hkbVdbCommandsReflection.cpp:1732
namespace ns_hkbSimulationControlCommand_staticClass {
extern unsigned char hkbSimulationControlCommandClass[];

void* hkbSimulationControlCommand_staticClass()
{
    return hkbSimulationControlCommandClass;
}
}   // namespace ns_hkbSimulationControlCommand_staticClass

// @f4 0x141dea480  Havok/behavior/utilities/classes/reflections/hkbVdbCommandsReflection.cpp:713
namespace ns_hkbCharacterControlCommand_staticClass {
extern unsigned char hkbCharacterControlCommandClass[];

void* hkbCharacterControlCommand_staticClass()
{
    return hkbCharacterControlCommandClass;
}
}   // namespace ns_hkbCharacterControlCommand_staticClass

// @f4 0x141dea490  Havok/behavior/utilities/classes/reflections/hkbVdbCommandsReflection.cpp:1222
namespace ns_hkbRaiseEventCommand_staticClass {
extern unsigned char hkbRaiseEventCommandClass[];

void* hkbRaiseEventCommand_staticClass()
{
    return hkbRaiseEventCommandClass;
}
}   // namespace ns_hkbRaiseEventCommand_staticClass

// @f4 0x141dea4a0  Havok/behavior/utilities/classes/reflections/hkbVdbCommandsReflection.cpp:1574
namespace ns_hkbSetSelectedCharacterCommand_staticClass {
extern unsigned char hkbSetSelectedCharacterCommandClass[];

void* hkbSetSelectedCharacterCommand_staticClass()
{
    return hkbSetSelectedCharacterCommandClass;
}
}   // namespace ns_hkbSetSelectedCharacterCommand_staticClass

// @f4 0x141dea4b0  Havok/behavior/utilities/classes/reflections/hkbVdbCommandsReflection.cpp:1647
namespace ns_hkbSetWordVariableCommand_staticClass {
extern unsigned char hkbSetWordVariableCommandClass[];

void* hkbSetWordVariableCommand_staticClass()
{
    return hkbSetWordVariableCommandClass;
}
}   // namespace ns_hkbSetWordVariableCommand_staticClass

// @f4 0x141dea4c0  Havok/behavior/utilities/classes/reflections/hkbVdbCommandsReflection.cpp:1434
namespace ns_hkbSetLocalTimeOfClipGeneratorCommand_staticClass {
extern unsigned char hkbSetLocalTimeOfClipGeneratorCommandClass[];

void* hkbSetLocalTimeOfClipGeneratorCommand_staticClass()
{
    return hkbSetLocalTimeOfClipGeneratorCommandClass;
}
}   // namespace ns_hkbSetLocalTimeOfClipGeneratorCommand_staticClass

// @f4 0x141dea4d0  Havok/behavior/utilities/classes/reflections/hkbVdbCommandsReflection.cpp:1364
namespace ns_hkbSetBehaviorCommand_staticClass {
extern unsigned char hkbSetBehaviorCommandClass[];

void* hkbSetBehaviorCommand_staticClass()
{
    return hkbSetBehaviorCommandClass;
}
}   // namespace ns_hkbSetBehaviorCommand_staticClass

// @f4 0x141dea4e0  Havok/behavior/utilities/classes/reflections/hkbVdbCommandsReflection.cpp:1506
namespace ns_hkbSetNodePropertyCommand_staticClass {
extern unsigned char hkbSetNodePropertyCommandClass[];

void* hkbSetNodePropertyCommand_staticClass()
{
    return hkbSetNodePropertyCommandClass;
}
}   // namespace ns_hkbSetNodePropertyCommand_staticClass

// @f4 0x141dea4f0  Havok/behavior/utilities/classes/reflections/hkbVdbCommandsReflection.cpp:1290
namespace ns_hkbRebuildScriptsCommand_staticClass {
extern unsigned char hkbRebuildScriptsCommandClass[];

void* hkbRebuildScriptsCommand_staticClass()
{
    return hkbRebuildScriptsCommandClass;
}
}   // namespace ns_hkbRebuildScriptsCommand_staticClass

// @f4 0x141dea500  Havok/behavior/utilities/classes/reflections/hkbVdbCommandsReflection.cpp:554
namespace ns_hkbCameraVariablesChangedCommand_staticClass {
extern unsigned char hkbCameraVariablesChangedCommandClass[];

void* hkbCameraVariablesChangedCommand_staticClass()
{
    return hkbCameraVariablesChangedCommandClass;
}
}   // namespace ns_hkbCameraVariablesChangedCommand_staticClass

// @f4 0x141dea510  Havok/behavior/utilities/classes/reflections/hkbVdbCommandsReflection.cpp:147
namespace ns_hkbAiControlPathToCommand_staticClass {
extern unsigned char hkbAiControlPathToCommandClass[];

void* hkbAiControlPathToCommand_staticClass()
{
    return hkbAiControlPathToCommandClass;
}
}   // namespace ns_hkbAiControlPathToCommand_staticClass

// @f4 0x141dea520  Havok/behavior/utilities/classes/reflections/hkbVdbCommandsReflection.cpp:78
namespace ns_hkbAiControlCancelPathCommand_staticClass {
extern unsigned char hkbAiControlCancelPathCommandClass[];

void* hkbAiControlCancelPathCommand_staticClass()
{
    return hkbAiControlCancelPathCommandClass;
}
}   // namespace ns_hkbAiControlCancelPathCommand_staticClass

// @f4 0x141dea530  Havok/behavior/utilities/classes/reflections/hkbVdbCommandsReflection.cpp:1883
namespace ns_hkbToolNodeType_staticClass {
extern unsigned char hkbToolNodeTypeClass[];

void* hkbToolNodeType_staticClass()
{
    return hkbToolNodeTypeClass;
}
}   // namespace ns_hkbToolNodeType_staticClass

// @f4 0x141dea540  Havok/behavior/utilities/classes/reflections/hkbVdbCommandsReflection.cpp:630
namespace ns_hkbCharacterAddedInfo_staticClass {
extern unsigned char hkbCharacterAddedInfoClass[];

void* hkbCharacterAddedInfo_staticClass()
{
    return hkbCharacterAddedInfoClass;
}
}   // namespace ns_hkbCharacterAddedInfo_staticClass

// @f4 0x141dea550  Havok/behavior/utilities/classes/reflections/hkbVdbCommandsReflection.cpp:799
namespace ns_hkbCharacterInfo_staticClass {
extern unsigned char hkbCharacterInfoClass[];

void* hkbCharacterInfo_staticClass()
{
    return hkbCharacterInfoClass;
}
}   // namespace ns_hkbCharacterInfo_staticClass

// @f4 0x141dea560  Havok/behavior/utilities/classes/reflections/hkbVdbCommandsReflection.cpp:1011
namespace ns_hkbCharacterSteppedInfo_staticClass {
extern unsigned char hkbCharacterSteppedInfoClass[];

void* hkbCharacterSteppedInfo_staticClass()
{
    return hkbCharacterSteppedInfoClass;
}
}   // namespace ns_hkbCharacterSteppedInfo_staticClass

// @f4 0x141dea570  Havok/behavior/utilities/classes/reflections/hkbVdbCommandsReflection.cpp:939
namespace ns_hkbCharacterSkinInfo_staticClass {
extern unsigned char hkbCharacterSkinInfoClass[];

void* hkbCharacterSkinInfo_staticClass()
{
    return hkbCharacterSkinInfoClass;
}
}   // namespace ns_hkbCharacterSkinInfo_staticClass

// @f4 0x141dea580  Havok/behavior/utilities/classes/reflections/hkbVdbCommandsReflection.cpp:483
namespace ns_hkbBehaviorInfo_staticClass {
extern unsigned char hkbBehaviorInfoClass[];

void* hkbBehaviorInfo_staticClass()
{
    return hkbBehaviorInfoClass;
}
}   // namespace ns_hkbBehaviorInfo_staticClass

// @f4 0x141dea590  Havok/behavior/utilities/classes/reflections/hkbVdbCommandsReflection.cpp:428
namespace ns_hkbBehaviorInfo_IdToNamePair_staticClass {
extern unsigned char hkbBehaviorInfoIdToNamePairClass[];

void* hkbBehaviorInfo_IdToNamePair_staticClass()
{
    return hkbBehaviorInfoIdToNamePairClass;
}
}   // namespace ns_hkbBehaviorInfo_IdToNamePair_staticClass

// @f4 0x141dea5a0  Havok/behavior/utilities/classes/reflections/hkbVdbCommandsReflection.cpp:287
namespace ns_hkbBehaviorEventsInfo_staticClass {
extern unsigned char hkbBehaviorEventsInfoClass[];

void* hkbBehaviorEventsInfo_staticClass()
{
    return hkbBehaviorEventsInfoClass;
}
}   // namespace ns_hkbBehaviorEventsInfo_staticClass

// @f4 0x141dea5b0  Havok/behavior/utilities/classes/reflections/hkbVdbCommandsReflection.cpp:1083
namespace ns_hkbEventRaisedInfo_staticClass {
extern unsigned char hkbEventRaisedInfoClass[];

void* hkbEventRaisedInfo_staticClass()
{
    return hkbEventRaisedInfoClass;
}
}   // namespace ns_hkbEventRaisedInfo_staticClass

// @f4 0x141dea5c0  Havok/behavior/utilities/classes/reflections/hkbVdbCommandsReflection.cpp:1800
namespace ns_hkbSimulationStateInfo_staticClass {
extern unsigned char hkbSimulationStateInfoClass[];

void* hkbSimulationStateInfo_staticClass()
{
    return hkbSimulationStateInfoClass;
}
}   // namespace ns_hkbSimulationStateInfo_staticClass

// @f4 0x141dea5d0  Havok/behavior/utilities/classes/reflections/hkbVdbCommandsReflection.cpp:1152
namespace ns_hkbLinkedSymbolInfo_staticClass {
extern unsigned char hkbLinkedSymbolInfoClass[];

void* hkbLinkedSymbolInfo_staticClass()
{
    return hkbLinkedSymbolInfoClass;
}
}   // namespace ns_hkbLinkedSymbolInfo_staticClass

// @f4 0x141dea5e0  Havok/behavior/utilities/classes/reflections/hkbVdbCommandsReflection.cpp:217
namespace ns_hkbAuxiliaryNodeInfo_staticClass {
extern unsigned char hkbAuxiliaryNodeInfoClass[];

void* hkbAuxiliaryNodeInfo_staticClass()
{
    return hkbAuxiliaryNodeInfoClass;
}
}   // namespace ns_hkbAuxiliaryNodeInfo_staticClass

// @f4 0x141dea5f0  Havok/behavior/utilities/classes/reflections/hkbVdbCommandsReflection.cpp:359
namespace ns_hkbBehaviorGraphInternalStateInfo_staticClass {
extern unsigned char hkbBehaviorGraphInternalStateInfoClass[];

void* hkbBehaviorGraphInternalStateInfo_staticClass()
{
    return hkbBehaviorGraphInternalStateInfoClass;
}
}   // namespace ns_hkbBehaviorGraphInternalStateInfo_staticClass

// @f4 0x141dea600  Havok/behavior/utilities/classes/reflections/hkbVdbCommandsReflection.cpp:869
namespace ns_hkbCharacterSelectedInfo_staticClass {
extern unsigned char hkbCharacterSelectedInfoClass[];

void* hkbCharacterSelectedInfo_staticClass()
{
    return hkbCharacterSelectedInfoClass;
}
}   // namespace ns_hkbCharacterSelectedInfo_staticClass

// @f4 0x141dea610  Havok/behavior/utilities/classes/reflections/hkbVdbCommandsReflection.cpp:85
namespace ns_finishLoadedObjecthkbAiControlCancelPathCommand {
extern uint8_t hkbAiControlCancelPathCommand_vftable;

void finishLoadedObjecthkbAiControlCancelPathCommand(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &hkbAiControlCancelPathCommand_vftable;
    }
}
}   // namespace ns_finishLoadedObjecthkbAiControlCancelPathCommand

// @f4 0x141dea630  Havok/behavior/utilities/classes/reflections/hkbVdbCommandsReflection.cpp:91
namespace ns_cleanupLoadedObjecthkbAiControlCancelPathCommand {
struct hkbAiControlCancelPathCommand;

struct hkbAiControlCancelPathCommand
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthkbAiControlCancelPathCommand(hkbAiControlCancelPathCommand* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbAiControlCancelPathCommand

// @f4 0x141dea640  Havok/behavior/utilities/classes/reflections/hkbVdbCommandsReflection.cpp:95
namespace ns_getVtablehkbAiControlCancelPathCommand {
extern unsigned char hkbAiControlCancelPathCommand_vftable[];

void* getVtablehkbAiControlCancelPathCommand()
{
    return hkbAiControlCancelPathCommand_vftable;
}
}   // namespace ns_getVtablehkbAiControlCancelPathCommand

// @f4 0x141dea650  Havok/behavior/utilities/classes/reflections/hkbVdbCommandsReflection.cpp:154
namespace ns_finishLoadedObjecthkbAiControlPathToCommand {
extern uint8_t hkbAiControlPathToCommand_vftable;

void finishLoadedObjecthkbAiControlPathToCommand(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &hkbAiControlPathToCommand_vftable;
    }
}
}   // namespace ns_finishLoadedObjecthkbAiControlPathToCommand

// @f4 0x141dea670  Havok/behavior/utilities/classes/reflections/hkbVdbCommandsReflection.cpp:160
namespace ns_cleanupLoadedObjecthkbAiControlPathToCommand {
struct hkbAiControlPathToCommand;

struct hkbAiControlPathToCommand
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthkbAiControlPathToCommand(hkbAiControlPathToCommand* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbAiControlPathToCommand

// @f4 0x141dea680  Havok/behavior/utilities/classes/reflections/hkbVdbCommandsReflection.cpp:164
namespace ns_getVtablehkbAiControlPathToCommand {
extern unsigned char hkbAiControlPathToCommand_vftable[];

void* getVtablehkbAiControlPathToCommand()
{
    return hkbAiControlPathToCommand_vftable;
}
}   // namespace ns_getVtablehkbAiControlPathToCommand

// @f4 0x141dea6c0  Havok/behavior/utilities/classes/reflections/hkbVdbCommandsReflection.cpp:230
namespace ns_cleanupLoadedObjecthkbAuxiliaryNodeInfo {
struct hkbAuxiliaryNodeInfo;

struct hkbAuxiliaryNodeInfo
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthkbAuxiliaryNodeInfo(hkbAuxiliaryNodeInfo* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbAuxiliaryNodeInfo

// @f4 0x141dea6d0  Havok/behavior/utilities/classes/reflections/hkbVdbCommandsReflection.cpp:234
namespace ns_getVtablehkbAuxiliaryNodeInfo {
// src: PC_PDB_2019 0x141dea6d0


class hkStringPtr
{
public:
    hkStringPtr(hkFinishLoadedObjectFlag flag);

private:
    char m_pad[8];
};

class hkbAuxiliaryNodeInfo
{
public:
    hkbAuxiliaryNodeInfo(hkFinishLoadedObjectFlag flag) : m_name(flag) {}

    virtual void Slot0();

private:
    char m_pad[0x10];
    hkStringPtr m_name;
    char m_rest[8];
};

const void* getVtablehkbAuxiliaryNodeInfo()
{
    hkbAuxiliaryNodeInfo u((hkFinishLoadedObjectFlag()));
    return *reinterpret_cast<void**>(&u);
}
}   // namespace ns_getVtablehkbAuxiliaryNodeInfo

// @f4 0x141dea700  Havok/behavior/utilities/classes/reflections/hkbVdbCommandsReflection.cpp:294
namespace ns_finishLoadedObjecthkbBehaviorEventsInfo {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t hkbBehaviorEventsInfo_vftable;

void finishLoadedObjecthkbBehaviorEventsInfo(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &hkbBehaviorEventsInfo_vftable;
    }
}
}   // namespace ns_finishLoadedObjecthkbBehaviorEventsInfo

// @f4 0x141dea720  Havok/behavior/utilities/classes/reflections/hkbVdbCommandsReflection.cpp:300
namespace ns_cleanupLoadedObjecthkbBehaviorEventsInfo {
// Same code as 0x14174c600 (matched). Original name unknown.

struct hkbBehaviorEventsInfo;

struct hkbBehaviorEventsInfo
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbBehaviorEventsInfo(hkbBehaviorEventsInfo* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbBehaviorEventsInfo

// @f4 0x141dea730  Havok/behavior/utilities/classes/reflections/hkbVdbCommandsReflection.cpp:304
namespace ns_getVtablehkbBehaviorEventsInfo {
extern unsigned char hkbBehaviorEventsInfo_vftable[];

void* getVtablehkbBehaviorEventsInfo()
{
    return hkbBehaviorEventsInfo_vftable;
}
}   // namespace ns_getVtablehkbBehaviorEventsInfo

// @f4 0x141dea740  Havok/behavior/utilities/classes/reflections/hkbVdbCommandsReflection.cpp:366
namespace ns_finishLoadedObjecthkbBehaviorGraphInternalStateInfo {
extern uint8_t hkbBehaviorGraphInternalStateInfo_vftable;

void finishLoadedObjecthkbBehaviorGraphInternalStateInfo(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &hkbBehaviorGraphInternalStateInfo_vftable;
    }
}
}   // namespace ns_finishLoadedObjecthkbBehaviorGraphInternalStateInfo

// @f4 0x141dea760  Havok/behavior/utilities/classes/reflections/hkbVdbCommandsReflection.cpp:372
namespace ns_cleanupLoadedObjecthkbBehaviorGraphInternalStateInfo {
struct hkbBehaviorGraphInternalStateInfo;

struct hkbBehaviorGraphInternalStateInfo
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthkbBehaviorGraphInternalStateInfo(hkbBehaviorGraphInternalStateInfo* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbBehaviorGraphInternalStateInfo

// @f4 0x141dea770  Havok/behavior/utilities/classes/reflections/hkbVdbCommandsReflection.cpp:376
namespace ns_getVtablehkbBehaviorGraphInternalStateInfo {
extern unsigned char hkbBehaviorGraphInternalStateInfo_vftable[];

void* getVtablehkbBehaviorGraphInternalStateInfo()
{
    return hkbBehaviorGraphInternalStateInfo_vftable;
}
}   // namespace ns_getVtablehkbBehaviorGraphInternalStateInfo

// @f4 0x141dea780  Havok/behavior/utilities/classes/reflections/hkbVdbCommandsReflection.cpp:435
namespace ns_finishLoadedObjecthkbBehaviorInfoIdToNamePair {
// src: PC_PDB_2019 0x141dea780

// The finish-loaded constructor of hkStringPtr. It receives the address to initialise and
// the finishing flag; an empty string pointer needs no other state.
extern "C" void hkStringPtr_ctor_hkFinishLoadedObjectFlag(void* self, int finishing);

struct IdToNamePair {
    void* a;
    void* b;
};

// The reflection finisher for hkbBehaviorInfoIdToNamePair: both string pointers in the
// pair are finish-constructed, with the null object skipped.
void finishLoadedObjecthkbBehaviorInfoIdToNamePair(IdToNamePair* p, int finishing)
{
    if (!p) return;
    hkStringPtr_ctor_hkFinishLoadedObjectFlag(p, finishing);
    hkStringPtr_ctor_hkFinishLoadedObjectFlag(&p->b, finishing);
}
}   // namespace ns_finishLoadedObjecthkbBehaviorInfoIdToNamePair

// @f4 0x141dea7c0  Havok/behavior/utilities/classes/reflections/hkbVdbCommandsReflection.cpp:441
namespace ns_cleanupLoadedObjecthkbBehaviorInfoIdToNamePair {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void hkStringPtr_dtor(void*);

void cleanupLoadedObjecthkbBehaviorInfoIdToNamePair(Object* p)
{
    hkStringPtr_dtor(&p->m8);
    hkStringPtr_dtor(p);
}
}   // namespace ns_cleanupLoadedObjecthkbBehaviorInfoIdToNamePair

// @f4 0x141dea7f0  Havok/behavior/utilities/classes/reflections/hkbVdbCommandsReflection.cpp:490
namespace ns_finishLoadedObjecthkbBehaviorInfo {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t hkbBehaviorInfo_vftable;

void finishLoadedObjecthkbBehaviorInfo(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &hkbBehaviorInfo_vftable;
    }
}
}   // namespace ns_finishLoadedObjecthkbBehaviorInfo

// @f4 0x141dea810  Havok/behavior/utilities/classes/reflections/hkbVdbCommandsReflection.cpp:496
namespace ns_cleanupLoadedObjecthkbBehaviorInfo {
// Same code as 0x14174c600 (matched). Original name unknown.

struct hkbBehaviorInfo;

struct hkbBehaviorInfo
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbBehaviorInfo(hkbBehaviorInfo* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbBehaviorInfo

// @f4 0x141dea820  Havok/behavior/utilities/classes/reflections/hkbVdbCommandsReflection.cpp:500
namespace ns_getVtablehkbBehaviorInfo {
extern unsigned char hkbBehaviorInfo_vftable[];

void* getVtablehkbBehaviorInfo()
{
    return hkbBehaviorInfo_vftable;
}
}   // namespace ns_getVtablehkbBehaviorInfo

// @f4 0x141dea830  Havok/behavior/utilities/classes/reflections/hkbVdbCommandsReflection.cpp:561
namespace ns_finishLoadedObjecthkbCameraVariablesChangedCommand {
extern uint8_t hkbCameraVariablesChangedCommand_vftable;

void finishLoadedObjecthkbCameraVariablesChangedCommand(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &hkbCameraVariablesChangedCommand_vftable;
    }
}
}   // namespace ns_finishLoadedObjecthkbCameraVariablesChangedCommand

// @f4 0x141dea850  Havok/behavior/utilities/classes/reflections/hkbVdbCommandsReflection.cpp:567
namespace ns_cleanupLoadedObjecthkbCameraVariablesChangedCommand {
struct hkbCameraVariablesChangedCommand;

struct hkbCameraVariablesChangedCommand
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthkbCameraVariablesChangedCommand(hkbCameraVariablesChangedCommand* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbCameraVariablesChangedCommand

// @f4 0x141dea860  Havok/behavior/utilities/classes/reflections/hkbVdbCommandsReflection.cpp:571
namespace ns_getVtablehkbCameraVariablesChangedCommand {
extern unsigned char hkbCameraVariablesChangedCommand_vftable[];

void* getVtablehkbCameraVariablesChangedCommand()
{
    return hkbCameraVariablesChangedCommand_vftable;
}
}   // namespace ns_getVtablehkbCameraVariablesChangedCommand

// @f4 0x141dea870  Havok/behavior/utilities/classes/reflections/hkbVdbCommandsReflection.cpp:637
namespace ns_finishLoadedObjecthkbCharacterAddedInfo {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    unsigned char m18; // +0x18
    uint8_t pad19[0x7];
    unsigned char m20; // +0x20
    uint8_t pad21[0x7];
    unsigned char m28; // +0x28
    uint8_t pad29[0x7];
    unsigned char m30; // +0x30
    uint8_t pad31[0x7];
    unsigned char m38; // +0x38
};

extern unsigned char hkbCharacterAddedInfo_vftable[];
void hkStringPtr_ctor_hkFinishLoadedObjectFlag(void*, int);

void finishLoadedObjecthkbCharacterAddedInfo(Object* p, int finishing)
{
    if (p != 0)
    {
        p->m0 = hkbCharacterAddedInfo_vftable;
        hkStringPtr_ctor_hkFinishLoadedObjectFlag(&p->m18, finishing);
        hkStringPtr_ctor_hkFinishLoadedObjectFlag(&p->m20, finishing);
        hkStringPtr_ctor_hkFinishLoadedObjectFlag(&p->m28, finishing);
        hkStringPtr_ctor_hkFinishLoadedObjectFlag(&p->m30, finishing);
        hkStringPtr_ctor_hkFinishLoadedObjectFlag(&p->m38, finishing);
    }
}
}   // namespace ns_finishLoadedObjecthkbCharacterAddedInfo

// @f4 0x141dea8e0  Havok/behavior/utilities/classes/reflections/hkbVdbCommandsReflection.cpp:643
namespace ns_cleanupLoadedObjecthkbCharacterAddedInfo {
// Same code as 0x14174c600 (matched). Original name unknown.

struct hkbCharacterAddedInfo;

struct hkbCharacterAddedInfo
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbCharacterAddedInfo(hkbCharacterAddedInfo* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbCharacterAddedInfo

// @f4 0x141dea8f0  Havok/behavior/utilities/classes/reflections/hkbVdbCommandsReflection.cpp:647
namespace ns_getVtablehkbCharacterAddedInfo {
extern "C" {
    extern uint64_t hkbCharacterAddedInfo_vftable[];
    void hkStringPtr_ctor_hkFinishLoadedObjectFlag(void* item, uint32_t value);
}

struct Item {
    uint64_t unk00;
};

struct Object {
    void* vptr;
    uint64_t unk08;
    uint64_t unk10;
    Item item0;
    Item item1;
    Item item2;
    Item item3;
    Item item4;
    uint8_t unk40[0x48];
};

void* getVtablehkbCharacterAddedInfo()
{
    Object u;
    u.vptr = hkbCharacterAddedInfo_vftable;
    hkStringPtr_ctor_hkFinishLoadedObjectFlag(&u.item0, 0);
    hkStringPtr_ctor_hkFinishLoadedObjectFlag(&u.item1, 0);
    hkStringPtr_ctor_hkFinishLoadedObjectFlag(&u.item2, 0);
    hkStringPtr_ctor_hkFinishLoadedObjectFlag(&u.item3, 0);
    hkStringPtr_ctor_hkFinishLoadedObjectFlag(&u.item4, 0);
    return u.vptr;
}
}   // namespace ns_getVtablehkbCharacterAddedInfo

// @f4 0x141dea960  Havok/behavior/utilities/classes/reflections/hkbVdbCommandsReflection.cpp:720
namespace ns_finishLoadedObjecthkbCharacterControlCommand {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t hkbCharacterControlCommand_vftable;

void finishLoadedObjecthkbCharacterControlCommand(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &hkbCharacterControlCommand_vftable;
    }
}
}   // namespace ns_finishLoadedObjecthkbCharacterControlCommand

// @f4 0x141dea980  Havok/behavior/utilities/classes/reflections/hkbVdbCommandsReflection.cpp:726
namespace ns_cleanupLoadedObjecthkbCharacterControlCommand {
// Same code as 0x14174c600 (matched). Original name unknown.

struct hkbCharacterControlCommand;

struct hkbCharacterControlCommand
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbCharacterControlCommand(hkbCharacterControlCommand* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbCharacterControlCommand

// @f4 0x141dea990  Havok/behavior/utilities/classes/reflections/hkbVdbCommandsReflection.cpp:730
namespace ns_getVtablehkbCharacterControlCommand {
extern unsigned char hkbCharacterControlCommand_vftable[];

void* getVtablehkbCharacterControlCommand()
{
    return hkbCharacterControlCommand_vftable;
}
}   // namespace ns_getVtablehkbCharacterControlCommand

// @f4 0x141dea9a0  Havok/behavior/utilities/classes/reflections/hkbVdbCommandsReflection.cpp:806
namespace ns_finishLoadedObjecthkbCharacterInfo {
extern uint8_t hkbCharacterInfo_vftable;

void finishLoadedObjecthkbCharacterInfo(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &hkbCharacterInfo_vftable;
    }
}
}   // namespace ns_finishLoadedObjecthkbCharacterInfo

// @f4 0x141dea9c0  Havok/behavior/utilities/classes/reflections/hkbVdbCommandsReflection.cpp:812
namespace ns_cleanupLoadedObjecthkbCharacterInfo {
struct hkbCharacterInfo;

struct hkbCharacterInfo
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthkbCharacterInfo(hkbCharacterInfo* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbCharacterInfo

// @f4 0x141dea9d0  Havok/behavior/utilities/classes/reflections/hkbVdbCommandsReflection.cpp:816
namespace ns_getVtablehkbCharacterInfo {
extern unsigned char hkbCharacterInfo_vftable[];

void* getVtablehkbCharacterInfo()
{
    return hkbCharacterInfo_vftable;
}
}   // namespace ns_getVtablehkbCharacterInfo

// @f4 0x141dea9e0  Havok/behavior/utilities/classes/reflections/hkbVdbCommandsReflection.cpp:876
namespace ns_finishLoadedObjecthkbCharacterSelectedInfo {
extern uint8_t hkbCharacterSelectedInfo_vftable;

void finishLoadedObjecthkbCharacterSelectedInfo(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &hkbCharacterSelectedInfo_vftable;
    }
}
}   // namespace ns_finishLoadedObjecthkbCharacterSelectedInfo

// @f4 0x141deaa00  Havok/behavior/utilities/classes/reflections/hkbVdbCommandsReflection.cpp:882
namespace ns_cleanupLoadedObjecthkbCharacterSelectedInfo {
struct hkbCharacterSelectedInfo;

struct hkbCharacterSelectedInfo
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthkbCharacterSelectedInfo(hkbCharacterSelectedInfo* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbCharacterSelectedInfo

// @f4 0x141deaa10  Havok/behavior/utilities/classes/reflections/hkbVdbCommandsReflection.cpp:886
namespace ns_getVtablehkbCharacterSelectedInfo {
extern unsigned char hkbCharacterSelectedInfo_vftable[];

void* getVtablehkbCharacterSelectedInfo()
{
    return hkbCharacterSelectedInfo_vftable;
}
}   // namespace ns_getVtablehkbCharacterSelectedInfo

// @f4 0x141deaa20  Havok/behavior/utilities/classes/reflections/hkbVdbCommandsReflection.cpp:946
namespace ns_finishLoadedObjecthkbCharacterSkinInfo {
extern uint8_t hkbCharacterSkinInfo_vftable;

void finishLoadedObjecthkbCharacterSkinInfo(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &hkbCharacterSkinInfo_vftable;
    }
}
}   // namespace ns_finishLoadedObjecthkbCharacterSkinInfo

// @f4 0x141deaa40  Havok/behavior/utilities/classes/reflections/hkbVdbCommandsReflection.cpp:952
namespace ns_cleanupLoadedObjecthkbCharacterSkinInfo {
struct hkbCharacterSkinInfo;

struct hkbCharacterSkinInfo
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthkbCharacterSkinInfo(hkbCharacterSkinInfo* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbCharacterSkinInfo

// @f4 0x141deaa50  Havok/behavior/utilities/classes/reflections/hkbVdbCommandsReflection.cpp:956
namespace ns_getVtablehkbCharacterSkinInfo {
extern unsigned char hkbCharacterSkinInfo_vftable[];

void* getVtablehkbCharacterSkinInfo()
{
    return hkbCharacterSkinInfo_vftable;
}
}   // namespace ns_getVtablehkbCharacterSkinInfo

// @f4 0x141deaa60  Havok/behavior/utilities/classes/reflections/hkbVdbCommandsReflection.cpp:1018
namespace ns_finishLoadedObjecthkbCharacterSteppedInfo {
extern uint8_t hkbCharacterSteppedInfo_vftable;

void finishLoadedObjecthkbCharacterSteppedInfo(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &hkbCharacterSteppedInfo_vftable;
    }
}
}   // namespace ns_finishLoadedObjecthkbCharacterSteppedInfo

// @f4 0x141deaa80  Havok/behavior/utilities/classes/reflections/hkbVdbCommandsReflection.cpp:1024
namespace ns_cleanupLoadedObjecthkbCharacterSteppedInfo {
struct hkbCharacterSteppedInfo;

struct hkbCharacterSteppedInfo
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthkbCharacterSteppedInfo(hkbCharacterSteppedInfo* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbCharacterSteppedInfo

// @f4 0x141deaa90  Havok/behavior/utilities/classes/reflections/hkbVdbCommandsReflection.cpp:1028
namespace ns_getVtablehkbCharacterSteppedInfo {
extern unsigned char hkbCharacterSteppedInfo_vftable[];

void* getVtablehkbCharacterSteppedInfo()
{
    return hkbCharacterSteppedInfo_vftable;
}
}   // namespace ns_getVtablehkbCharacterSteppedInfo

// @f4 0x141deaad0  Havok/behavior/utilities/classes/reflections/hkbVdbCommandsReflection.cpp:1096
namespace ns_cleanupLoadedObjecthkbEventRaisedInfo {
struct hkbEventRaisedInfo;

struct hkbEventRaisedInfo
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthkbEventRaisedInfo(hkbEventRaisedInfo* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbEventRaisedInfo

// @f4 0x141deaae0  Havok/behavior/utilities/classes/reflections/hkbVdbCommandsReflection.cpp:1100
namespace ns_getVtablehkbEventRaisedInfo {
// src: PC_PDB_2019 0x141deaae0


class hkStringPtr
{
public:
    hkStringPtr(hkFinishLoadedObjectFlag flag);

private:
    char m_pad[8];
};

class hkbEventRaisedInfo
{
public:
    hkbEventRaisedInfo(hkFinishLoadedObjectFlag flag) : m_name(flag) {}

    virtual void Slot0();

private:
    char m_pad[0x10];
    hkStringPtr m_name;
    char m_rest[8];
};

const void* getVtablehkbEventRaisedInfo()
{
    hkbEventRaisedInfo u((hkFinishLoadedObjectFlag()));
    return *reinterpret_cast<void**>(&u);
}
}   // namespace ns_getVtablehkbEventRaisedInfo

// @f4 0x141deab10  Havok/behavior/utilities/classes/reflections/hkbVdbCommandsReflection.cpp:1159
namespace ns_finishLoadedObjecthkbLinkedSymbolInfo {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t hkbLinkedSymbolInfo_vftable;

void finishLoadedObjecthkbLinkedSymbolInfo(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &hkbLinkedSymbolInfo_vftable;
    }
}
}   // namespace ns_finishLoadedObjecthkbLinkedSymbolInfo

// @f4 0x141deab30  Havok/behavior/utilities/classes/reflections/hkbVdbCommandsReflection.cpp:1165
namespace ns_cleanupLoadedObjecthkbLinkedSymbolInfo {
// Same code as 0x14174c600 (matched). Original name unknown.

struct hkbLinkedSymbolInfo;

struct hkbLinkedSymbolInfo
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbLinkedSymbolInfo(hkbLinkedSymbolInfo* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbLinkedSymbolInfo

// @f4 0x141deab40  Havok/behavior/utilities/classes/reflections/hkbVdbCommandsReflection.cpp:1169
namespace ns_getVtablehkbLinkedSymbolInfo {
extern unsigned char hkbLinkedSymbolInfo_vftable[];

void* getVtablehkbLinkedSymbolInfo()
{
    return hkbLinkedSymbolInfo_vftable;
}
}   // namespace ns_getVtablehkbLinkedSymbolInfo

// @f4 0x141deab50  Havok/behavior/utilities/classes/reflections/hkbVdbCommandsReflection.cpp:1229
namespace ns_finishLoadedObjecthkbRaiseEventCommand {
extern uint8_t hkbRaiseEventCommand_vftable;

void finishLoadedObjecthkbRaiseEventCommand(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &hkbRaiseEventCommand_vftable;
    }
}
}   // namespace ns_finishLoadedObjecthkbRaiseEventCommand

// @f4 0x141deab70  Havok/behavior/utilities/classes/reflections/hkbVdbCommandsReflection.cpp:1235
namespace ns_cleanupLoadedObjecthkbRaiseEventCommand {
struct hkbRaiseEventCommand;

struct hkbRaiseEventCommand
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthkbRaiseEventCommand(hkbRaiseEventCommand* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbRaiseEventCommand

// @f4 0x141deab80  Havok/behavior/utilities/classes/reflections/hkbVdbCommandsReflection.cpp:1239
namespace ns_getVtablehkbRaiseEventCommand {
extern unsigned char hkbRaiseEventCommand_vftable[];

void* getVtablehkbRaiseEventCommand()
{
    return hkbRaiseEventCommand_vftable;
}
}   // namespace ns_getVtablehkbRaiseEventCommand

// @f4 0x141deab90  Havok/behavior/utilities/classes/reflections/hkbVdbCommandsReflection.cpp:1297
namespace ns_finishLoadedObjecthkbRebuildScriptsCommand {
extern uint8_t hkbRebuildScriptsCommand_vftable;

void finishLoadedObjecthkbRebuildScriptsCommand(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &hkbRebuildScriptsCommand_vftable;
    }
}
}   // namespace ns_finishLoadedObjecthkbRebuildScriptsCommand

// @f4 0x141deabb0  Havok/behavior/utilities/classes/reflections/hkbVdbCommandsReflection.cpp:1303
namespace ns_cleanupLoadedObjecthkbRebuildScriptsCommand {
struct hkbRebuildScriptsCommand;

struct hkbRebuildScriptsCommand
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthkbRebuildScriptsCommand(hkbRebuildScriptsCommand* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbRebuildScriptsCommand

// @f4 0x141deabc0  Havok/behavior/utilities/classes/reflections/hkbVdbCommandsReflection.cpp:1307
namespace ns_getVtablehkbRebuildScriptsCommand {
extern unsigned char hkbRebuildScriptsCommand_vftable[];

void* getVtablehkbRebuildScriptsCommand()
{
    return hkbRebuildScriptsCommand_vftable;
}
}   // namespace ns_getVtablehkbRebuildScriptsCommand

// @f4 0x141deabd0  Havok/behavior/utilities/classes/reflections/hkbVdbCommandsReflection.cpp:1371
namespace ns_finishLoadedObjecthkbSetBehaviorCommand {
class hkFinishLoadedObjectFlag {
public:
    hkFinishLoadedObjectFlag(int finishing) : m_finishing(finishing) {}
    int m_finishing;
};

class __declspec(novtable) hkBaseObject {
public:
    hkBaseObject(hkFinishLoadedObjectFlag) {}
    virtual ~hkBaseObject() {}
};
class __declspec(novtable) hkReferencedObject : public hkBaseObject {
public:
    hkReferencedObject(hkFinishLoadedObjectFlag flag) : hkBaseObject(flag) {}
    uint16_t m_memSizeAndFlags;
    int16_t m_referenceCount;
};
class __declspec(novtable) hkbBehaviorGraphCommand : public hkReferencedObject {
public:
    hkbBehaviorGraphCommand(hkFinishLoadedObjectFlag flag) : hkReferencedObject(flag) {}
};
class hkbSetBehaviorCommand : public hkbBehaviorGraphCommand {
public:
    hkbSetBehaviorCommand(hkFinishLoadedObjectFlag flag) : hkbBehaviorGraphCommand(flag) {}
    virtual ~hkbSetBehaviorCommand();
};

// hkbSetBehaviorCommand finish-loaded-object hook: re-establishes the vtable of a loaded object.
void finishLoadedObjecthkbSetBehaviorCommand(void* p, int finishing) {
    new (p) hkbSetBehaviorCommand(hkFinishLoadedObjectFlag(finishing));
}
}   // namespace ns_finishLoadedObjecthkbSetBehaviorCommand

// @f4 0x141deabf0  Havok/behavior/utilities/classes/reflections/hkbVdbCommandsReflection.cpp:1377
namespace ns_cleanupLoadedObjecthkbSetBehaviorCommand {
struct hkbSetBehaviorCommand;

struct hkbSetBehaviorCommand
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthkbSetBehaviorCommand(hkbSetBehaviorCommand* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbSetBehaviorCommand

// @f4 0x141deac00  Havok/behavior/utilities/classes/reflections/hkbVdbCommandsReflection.cpp:1381
namespace ns_getVtablehkbSetBehaviorCommand {
extern unsigned char hkbSetBehaviorCommand_vftable[];

void* getVtablehkbSetBehaviorCommand()
{
    return hkbSetBehaviorCommand_vftable;
}
}   // namespace ns_getVtablehkbSetBehaviorCommand

// @f4 0x141deac10  Havok/behavior/utilities/classes/reflections/hkbVdbCommandsReflection.cpp:1441
namespace ns_finishLoadedObjecthkbSetLocalTimeOfClipGeneratorCommand {
extern uint8_t hkbSetLocalTimeOfClipGeneratorCommand_vftable;

void finishLoadedObjecthkbSetLocalTimeOfClipGeneratorCommand(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &hkbSetLocalTimeOfClipGeneratorCommand_vftable;
    }
}
}   // namespace ns_finishLoadedObjecthkbSetLocalTimeOfClipGeneratorCommand

// @f4 0x141deac30  Havok/behavior/utilities/classes/reflections/hkbVdbCommandsReflection.cpp:1447
namespace ns_cleanupLoadedObjecthkbSetLocalTimeOfClipGeneratorCommand {
struct hkbSetLocalTimeOfClipGeneratorCommand;

struct hkbSetLocalTimeOfClipGeneratorCommand
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthkbSetLocalTimeOfClipGeneratorCommand(hkbSetLocalTimeOfClipGeneratorCommand* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbSetLocalTimeOfClipGeneratorCommand

// @f4 0x141deac40  Havok/behavior/utilities/classes/reflections/hkbVdbCommandsReflection.cpp:1451
namespace ns_getVtablehkbSetLocalTimeOfClipGeneratorCommand {
extern unsigned char hkbSetLocalTimeOfClipGeneratorCommand_vftable[];

void* getVtablehkbSetLocalTimeOfClipGeneratorCommand()
{
    return hkbSetLocalTimeOfClipGeneratorCommand_vftable;
}
}   // namespace ns_getVtablehkbSetLocalTimeOfClipGeneratorCommand

// @f4 0x141deac50  Havok/behavior/utilities/classes/reflections/hkbVdbCommandsReflection.cpp:1513
namespace ns_finishLoadedObjecthkbSetNodePropertyCommand {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

// hkbSetNodePropertyCommand's vtable
extern unsigned char hkbSetNodePropertyCommand_vftable[];
void hkStringPtr_ctor_hkFinishLoadedObjectFlag(void*, int);

struct hkbSetNodePropertyCommand
{
    void* vtable;
    uint8_t pad8[0x10];
    void* m_nodeName; // hkStringPtr
    void* m_propertyName; // hkStringPtr
};

// src: PC_PDB_2019 0x141deac50
void finishLoadedObjecthkbSetNodePropertyCommand(void* p, int finishing)
{
    if (p != 0)
    {
        hkbSetNodePropertyCommand* command = static_cast<hkbSetNodePropertyCommand*>(p);
        command->vtable = hkbSetNodePropertyCommand_vftable;
        hkStringPtr_ctor_hkFinishLoadedObjectFlag(&command->m_nodeName, finishing);
        hkStringPtr_ctor_hkFinishLoadedObjectFlag(&command->m_propertyName, finishing);
    }
}
}   // namespace ns_finishLoadedObjecthkbSetNodePropertyCommand

// @f4 0x141deaca0  Havok/behavior/utilities/classes/reflections/hkbVdbCommandsReflection.cpp:1519
namespace ns_cleanupLoadedObjecthkbSetNodePropertyCommand {
// Same code as 0x14174c600 (matched). Original name unknown.

struct hkbSetNodePropertyCommand;

struct hkbSetNodePropertyCommand
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbSetNodePropertyCommand(hkbSetNodePropertyCommand* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbSetNodePropertyCommand

// @f4 0x141deacb0  Havok/behavior/utilities/classes/reflections/hkbVdbCommandsReflection.cpp:1523
namespace ns_getVtablehkbSetNodePropertyCommand {
// addr: 0x141deacb0
// src: reasoned

extern void* hkbSetNodePropertyCommand_vftable;
extern void hkStringPtr_ctor_hkFinishLoadedObjectFlag(void* object, uint32_t flags);

struct NodePropertyCommand
{
    void* vtable;
    uint8_t pad[0x10];
    uint8_t s1[8];
    uint8_t s2[8];
};

void* getVtablehkbSetNodePropertyCommand()
{
    NodePropertyCommand u;
    u.vtable = &hkbSetNodePropertyCommand_vftable;
    hkStringPtr_ctor_hkFinishLoadedObjectFlag(&u.s1, 0);
    hkStringPtr_ctor_hkFinishLoadedObjectFlag(&u.s2, 0);
    return u.vtable;
}
}   // namespace ns_getVtablehkbSetNodePropertyCommand

// @f4 0x141deacf0  Havok/behavior/utilities/classes/reflections/hkbVdbCommandsReflection.cpp:1581
namespace ns_finishLoadedObjecthkbSetSelectedCharacterCommand {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t hkbSetSelectedCharacterCommand_vftable;

void finishLoadedObjecthkbSetSelectedCharacterCommand(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &hkbSetSelectedCharacterCommand_vftable;
    }
}
}   // namespace ns_finishLoadedObjecthkbSetSelectedCharacterCommand

// @f4 0x141dead10  Havok/behavior/utilities/classes/reflections/hkbVdbCommandsReflection.cpp:1587
namespace ns_cleanupLoadedObjecthkbSetSelectedCharacterCommand {
// Same code as 0x14174c600 (matched). Original name unknown.

struct hkbSetSelectedCharacterCommand;

struct hkbSetSelectedCharacterCommand
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbSetSelectedCharacterCommand(hkbSetSelectedCharacterCommand* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbSetSelectedCharacterCommand

// @f4 0x141dead20  Havok/behavior/utilities/classes/reflections/hkbVdbCommandsReflection.cpp:1591
namespace ns_getVtablehkbSetSelectedCharacterCommand {
extern unsigned char hkbSetSelectedCharacterCommand_vftable[];

void* getVtablehkbSetSelectedCharacterCommand()
{
    return hkbSetSelectedCharacterCommand_vftable;
}
}   // namespace ns_getVtablehkbSetSelectedCharacterCommand

// @f4 0x141dead30  Havok/behavior/utilities/classes/reflections/hkbVdbCommandsReflection.cpp:1654
namespace ns_finishLoadedObjecthkbSetWordVariableCommand {
class hkFinishLoadedObjectFlag
{
public:
    hkFinishLoadedObjectFlag(int finishing) : m_finishing(finishing) {}
    int m_finishing;
};

class hkStringPtr
{
public:
    hkStringPtr(hkFinishLoadedObjectFlag f) throw();
    const char* m_stringAndFlag;
};

class hkbSetWordVariableCommand
{
public:
    hkbSetWordVariableCommand(hkFinishLoadedObjectFlag f) throw() : m_variableName(f) {}
    virtual ~hkbSetWordVariableCommand();

    uint64_t pad08[2];
    hkStringPtr m_variableName;     // 0x18
};

// src: PC_PDB_2019 0x141dead30
extern "C" void finishLoadedObjecthkbSetWordVariableCommand(void* p, int finishing)
{
    if (p)
        new (p) hkbSetWordVariableCommand(hkFinishLoadedObjectFlag(finishing));
}
}   // namespace ns_finishLoadedObjecthkbSetWordVariableCommand

// @f4 0x141dead60  Havok/behavior/utilities/classes/reflections/hkbVdbCommandsReflection.cpp:1660
namespace ns_cleanupLoadedObjecthkbSetWordVariableCommand {
struct hkbSetWordVariableCommand;

struct hkbSetWordVariableCommand
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthkbSetWordVariableCommand(hkbSetWordVariableCommand* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbSetWordVariableCommand

// @f4 0x141dead70  Havok/behavior/utilities/classes/reflections/hkbVdbCommandsReflection.cpp:1664
namespace ns_getVtablehkbSetWordVariableCommand {
// src: PC_PDB_2019 0x141dead70


struct hkStringPtr {
    hkStringPtr(hkFinishLoadedObjectFlag flag);
    void* m_data;
};

struct hkbSetWordVariableCommand {
    hkbSetWordVariableCommand() : m_stringPtr(hkFinishLoadedObjectFlag()) {}
    virtual void getVtable();
    int m_memSizeAndRefCount;
    int unk0C;
    int unk10;
    int unk14;
    hkStringPtr m_stringPtr;
    int m_value_m_value;
    int unk24;
    int unk28;
    int unk2C;
    int unk30;
    int unk34;
    int unk38;
    int unk3C;
    int unk40;
    int unk44;
    int unk48;
    int unk4C;
};

void* getVtablehkbSetWordVariableCommand() {
    hkbSetWordVariableCommand u;
    return *(void**)&u;
}
}   // namespace ns_getVtablehkbSetWordVariableCommand

// @f4 0x141deada0  Havok/behavior/utilities/classes/reflections/hkbVdbCommandsReflection.cpp:1739
namespace ns_finishLoadedObjecthkbSimulationControlCommand {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t hkbSimulationControlCommand_vftable;

void finishLoadedObjecthkbSimulationControlCommand(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &hkbSimulationControlCommand_vftable;
    }
}
}   // namespace ns_finishLoadedObjecthkbSimulationControlCommand

// @f4 0x141deadc0  Havok/behavior/utilities/classes/reflections/hkbVdbCommandsReflection.cpp:1745
namespace ns_cleanupLoadedObjecthkbSimulationControlCommand {
// Same code as 0x14174c600 (matched). Original name unknown.

struct hkbSimulationControlCommand;

struct hkbSimulationControlCommand
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbSimulationControlCommand(hkbSimulationControlCommand* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbSimulationControlCommand

// @f4 0x141deadd0  Havok/behavior/utilities/classes/reflections/hkbVdbCommandsReflection.cpp:1749
namespace ns_getVtablehkbSimulationControlCommand {
extern unsigned char hkbSimulationControlCommand_vftable[];

void* getVtablehkbSimulationControlCommand()
{
    return hkbSimulationControlCommand_vftable;
}
}   // namespace ns_getVtablehkbSimulationControlCommand

// @f4 0x141deade0  Havok/behavior/utilities/classes/reflections/hkbVdbCommandsReflection.cpp:1807
namespace ns_finishLoadedObjecthkbSimulationStateInfo {
extern uint8_t hkbSimulationStateInfo_vftable;

void finishLoadedObjecthkbSimulationStateInfo(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &hkbSimulationStateInfo_vftable;
    }
}
}   // namespace ns_finishLoadedObjecthkbSimulationStateInfo

// @f4 0x141deae00  Havok/behavior/utilities/classes/reflections/hkbVdbCommandsReflection.cpp:1813
namespace ns_cleanupLoadedObjecthkbSimulationStateInfo {
struct hkbSimulationStateInfo;

struct hkbSimulationStateInfo
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthkbSimulationStateInfo(hkbSimulationStateInfo* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbSimulationStateInfo

// @f4 0x141deae10  Havok/behavior/utilities/classes/reflections/hkbVdbCommandsReflection.cpp:1817
namespace ns_getVtablehkbSimulationStateInfo {
extern unsigned char hkbSimulationStateInfo_vftable[];

void* getVtablehkbSimulationStateInfo()
{
    return hkbSimulationStateInfo_vftable;
}
}   // namespace ns_getVtablehkbSimulationStateInfo

// @f4 0x141deae20  Havok/behavior/utilities/classes/reflections/hkbVdbCommandsReflection.cpp:1890
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthkbToolNodeType() {
}

// @f4 0x141deae30  Havok/common/base/container/array/hkArrayUtil.inl:66
namespace ns_hkArrayUtil_destruct_hkbBehaviorInfo_IdToNamePair {
void hkStringPtr_dtor(void* entry);

struct IdToNamePair {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

void hkArrayUtil_destruct_hkbBehaviorInfo_IdToNamePair(IdToNamePair* t, int n)
{
    for (int index = n - 1; index >= 0; --index)
    {
        IdToNamePair* entry = &t[index];
        hkStringPtr_dtor(&entry->unk08);
        hkStringPtr_dtor(entry);
    }
}
}   // namespace ns_hkArrayUtil_destruct_hkbBehaviorInfo_IdToNamePair

// @f4 0x141deae80  Havok/common/base/container/array/hkArrayUtil.inl:66
namespace ns_hkArrayUtil_destruct_hkRefPtr_hkbAuxiliaryNodeInfo {
// hkArrayUtil_destruct_hkRefPtr_hkbAuxiliaryNodeInfo: destroys a run of reference-counted object pointers from the last to the first, releasing each
// reference (the out-of-line copy of the SDK's hkArrayUtil::destruct for hkRefPtr elements).
// Written after the Havok 2014.1.0 SDK headers (hkArrayUtil, hkRefPtr, hkReferencedObject, hkBaseObject), whose
// HK_FORCE_INLINE is __forceinline on this compiler; private stand-ins of those classes until include/ has them.


// src: Havok 2014.1.0 SDK, Common/Base/Object/hkReferencedObject.h and .inl
class hkClass;



// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the class-type overload)
struct hkArrayUtil
{
    template <class T>
    static void hkArrayUtil_destruct_hkRefPtr_hkbAuxiliaryNodeInfo(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
            t[i].~T();
    }
};

template void hkArrayUtil::hkArrayUtil_destruct_hkRefPtr_hkbAuxiliaryNodeInfo<hkRefPtr<hkReferencedObject> >(hkRefPtr<hkReferencedObject>* t, int n);
}   // namespace ns_hkArrayUtil_destruct_hkRefPtr_hkbAuxiliaryNodeInfo

// @f4 0x141deaf00  Havok/common/base/container/array/hkArrayUtil.inl:66
namespace ns_hkArrayUtil_destruct_hkRefPtr_hkbBehaviorGraph {
// hkArrayUtil_destruct_hkRefPtr_hkbBehaviorGraph: destroys a run of reference-counted object pointers from the last to the first, releasing each
// reference (the out-of-line copy of the SDK's hkArrayUtil::destruct for hkRefPtr elements).
// Written after the Havok 2014.1.0 SDK headers (hkArrayUtil, hkRefPtr, hkReferencedObject, hkBaseObject), whose
// HK_FORCE_INLINE is __forceinline on this compiler; private stand-ins of those classes until include/ has them.


// src: Havok 2014.1.0 SDK, Common/Base/Object/hkReferencedObject.h and .inl
class hkClass;



// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the class-type overload)
struct hkArrayUtil
{
    template <class T>
    static void hkArrayUtil_destruct_hkRefPtr_hkbBehaviorGraph(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
            t[i].~T();
    }
};

template void hkArrayUtil::hkArrayUtil_destruct_hkRefPtr_hkbBehaviorGraph<hkRefPtr<hkReferencedObject> >(hkRefPtr<hkReferencedObject>* t, int n);
}   // namespace ns_hkArrayUtil_destruct_hkRefPtr_hkbBehaviorGraph

// @f4 0x141deb0a0  Havok/behavior/utilities/visualdebugger/hkbvdbcommands.h:511
namespace ns_hkbAuxiliaryNodeInfo_ctor {
// addr: 0x141a98a50
// src: RTTI (hkxVertexAnimation constructor)


extern const void* const hkbAuxiliaryNodeInfo_vftable[];

extern "C" void hkStringPtr_ctor_hkFinishLoadedObjectFlag(void* self, hkFinishLoadedObjectFlag flag);

struct hkbAuxiliaryNodeInfo
{
    const void* m_vtable;
    uint8_t m_pad[0x10];
    uint8_t m_vertData[0x88];
};

void* hkbAuxiliaryNodeInfo_ctor(hkbAuxiliaryNodeInfo* self, hkFinishLoadedObjectFlag flag)
{
    self->m_vtable = hkbAuxiliaryNodeInfo_vftable;
    hkStringPtr_ctor_hkFinishLoadedObjectFlag(&self->m_vertData, flag);
    return self;
}
}   // namespace ns_hkbAuxiliaryNodeInfo_ctor

// @f4 0x141deb370  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hkRefPtr_hkbAuxiliaryNodeInfo_hkContainerHeapAllocator_dtor {
// Havok array of reference-counted pointers: releases every element, newest first, then frees the
// buffer unless the array does not own it.

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

// The container heap allocator's shared instance.
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};


template <class T>
class hkRefPtr
{
public:
    ~hkRefPtr()
    {
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = 0;
    }

    T* m_pntr;
};


namespace hkArrayUtil
{
// Destroys n elements, last first.
template <class T>
__forceinline void destruct(T* ptr, int numElements)
{
    for (int i = numElements - 1; i >= 0; --i)
        ptr[i].~T();
}
}

template <class T, class Allocator>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    ~hkArray();

    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void clearAndDeallocate();

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T, class Allocator>
__forceinline void hkArray<T, Allocator>::clearAndDeallocate()
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        Allocator::get().bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(T));
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}

class hkbAuxiliaryNodeInfo : public hkReferencedObject
{
};

// src: PC_PDB_2019 0x141deb370
template <>
hkArray<hkRefPtr<hkbAuxiliaryNodeInfo>, hkContainerHeapAllocator>::~hkArray()
{
    clearAndDeallocate();
}
}   // namespace ns_hkArray_hkRefPtr_hkbAuxiliaryNodeInfo_hkContainerHeapAllocator_dtor

// @f4 0x141deb440  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hkRefPtr_hkbBehaviorGraph_hkContainerHeapAllocator_dtor {
// Havok array of reference-counted pointers: releases every element, newest first, then frees the
// buffer unless the array does not own it.

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

// The container heap allocator's shared instance.
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};


template <class T>
class hkRefPtr
{
public:
    ~hkRefPtr()
    {
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = 0;
    }

    T* m_pntr;
};


namespace hkArrayUtil
{
// Destroys n elements, last first.
template <class T>
__forceinline void destruct(T* ptr, int numElements)
{
    for (int i = numElements - 1; i >= 0; --i)
        ptr[i].~T();
}
}

template <class T, class Allocator>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    ~hkArray();

    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void clearAndDeallocate();

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T, class Allocator>
__forceinline void hkArray<T, Allocator>::clearAndDeallocate()
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        Allocator::get().bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(T));
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}

class hkbBehaviorGraph : public hkReferencedObject
{
};

// src: PC_PDB_2019 0x141deb440
template <>
hkArray<hkRefPtr<hkbBehaviorGraph>, hkContainerHeapAllocator>::~hkArray()
{
    clearAndDeallocate();
}
}   // namespace ns_hkArray_hkRefPtr_hkbBehaviorGraph_hkContainerHeapAllocator_dtor

// @f4 0x141deb540  Havok/common/base/types/hkrefptr.inl:61
namespace ns_hkRefPtr_hkbAuxiliaryNodeInfo_dtor {
struct hkReferencedObject {
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };
};

struct hkRefPtr {
    hkReferencedObject* m_pntr;
    ~hkRefPtr();
};

hkRefPtr::~hkRefPtr() {
    hkReferencedObject* ptr = m_pntr;
    if (ptr && ptr->m_memSizeAndFlags != 0) {
        long oldVal;
        long newVal;
        do {
            oldVal = ptr->m_memSizeAndRefCount;
            newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
        } while (_InterlockedCompareExchange(&ptr->m_memSizeAndRefCount, newVal, oldVal) != oldVal);
        if ((uint16_t)newVal == 0) {
            ptr->deleteObj();
        }
    }
    m_pntr = nullptr;
}
}   // namespace ns_hkRefPtr_hkbAuxiliaryNodeInfo_dtor

// @f4 0x141deb5a0  Havok/common/base/types/hkrefptr.inl:61
namespace ns_hkRefPtr_hkbBehaviorGraphInternalState_dtor {
struct hkReferencedObject {
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };
};

struct hkRefPtr {
    hkReferencedObject* m_pntr;
    ~hkRefPtr();
};

hkRefPtr::~hkRefPtr() {
    hkReferencedObject* ptr = m_pntr;
    if (ptr && ptr->m_memSizeAndFlags != 0) {
        long oldVal;
        long newVal;
        do {
            oldVal = ptr->m_memSizeAndRefCount;
            newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
        } while (_InterlockedCompareExchange(&ptr->m_memSizeAndRefCount, newVal, oldVal) != oldVal);
        if ((uint16_t)newVal == 0) {
            ptr->deleteObj();
        }
    }
    m_pntr = nullptr;
}
}   // namespace ns_hkRefPtr_hkbBehaviorGraphInternalState_dtor

// @f4 0x141deb600
namespace ns_hkbBehaviorInfo_IdToNamePair_dtor {
struct IdToNamePair;

struct IdToNamePair
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void hkStringPtr_dtor(void*);

void hkbBehaviorInfo_IdToNamePair_dtor(IdToNamePair* apArg1)
{
    hkStringPtr_dtor(&apArg1->m8);
    hkStringPtr_dtor(apArg1);
}
}   // namespace ns_hkbBehaviorInfo_IdToNamePair_dtor

// @f4 0x141deb640
namespace ns_hkbAuxiliaryNodeInfo_dtor {
class Object;
void hkStringPtr_dtor(void*);

extern Object hkContainerHeapAllocator_s_alloc;

class hkMemoryAllocator {
public:
    virtual void unk00();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void bufFree(void* block, uint32_t size);
};

static inline hkMemoryAllocator* Allocator()
{
    return reinterpret_cast<hkMemoryAllocator*>(reinterpret_cast<uint8_t*>(&hkContainerHeapAllocator_s_alloc));
}

struct hkbAuxiliaryNodeInfo
{
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t m_referenceBehaviorName;
    void** m_selfTransitionNames_m_data;
    uint32_t m_selfTransitionNames_m_size;
    uint32_t m_selfTransitionNames_m_capacityAndFlags;
};

extern char hkBaseObject_vftable;

void hkbAuxiliaryNodeInfo_dtor(hkbAuxiliaryNodeInfo* object)
{
    void** data = object->m_selfTransitionNames_m_data;
    for (int index = (int)object->m_selfTransitionNames_m_size - 1; index >= 0; --index)
        hkStringPtr_dtor(&data[index]);

    uint32_t capacity = object->m_selfTransitionNames_m_capacityAndFlags;
    object->m_selfTransitionNames_m_size = 0;
    if ((int)capacity >= 0)
        Allocator()->bufFree(object->m_selfTransitionNames_m_data, (capacity & 0x3fffffff) * 8);
    object->m_selfTransitionNames_m_data = 0;
    object->m_selfTransitionNames_m_capacityAndFlags = 0x80000000;
    hkStringPtr_dtor(&object->m_referenceBehaviorName);
    object->vtable = &hkBaseObject_vftable;
}
}   // namespace ns_hkbAuxiliaryNodeInfo_dtor

// @f4 0x141deb6d0
namespace ns_hkbBehaviorEventsInfo_dtor {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;



extern const void* hkBaseObject_vftable[];

class hkbBehaviorEventsInfo
{
public:
    void hkbBehaviorEventsInfo_dtor();

    const void* const* vtable;
    uint16_t m_referenceCount;
    uint16_t m_memSize;
    uint64_t m_characterId;
    hkArray<short, hkContainerHeapAllocator> m_externalEventIds;
    int m_padding;
};

// Destructor body: release the event id array, then fall back to the hkBaseObject vtable.
void hkbBehaviorEventsInfo::hkbBehaviorEventsInfo_dtor()
{
    m_externalEventIds.~hkArray();
    vtable = hkBaseObject_vftable;
}
}   // namespace ns_hkbBehaviorEventsInfo_dtor

// @f4 0x141deb8b0
namespace ns_hkbBehaviorInfo_dtor {
class hkbBehaviorGraphData : public hkReferencedObject
{
};

class hkbBehaviorInfo : public hkReferencedObject
{
public:
    struct IdToNamePair
    {
        hkStringPtr m_behaviorName;
        hkStringPtr m_nodeName;
        hkInt16 m_toolType;
        hkInt16 m_id;
    };

    void hkbBehaviorInfo_dtor() throw();

    hkUint64 m_characterId;
    hkRefPtr<hkbBehaviorGraphData> m_data;
    hkArray<hkbBehaviorInfo::IdToNamePair, hkContainerHeapAllocator> m_idToNamePairs;
};

// src: PC_PDB_2019 0x141deb8b0 (virtual hkbBehaviorInfo::~hkbBehaviorInfo, written as its teardown)
void hkbBehaviorInfo::hkbBehaviorInfo_dtor() throw()
{
    m_idToNamePairs.clearAndDeallocate();
    m_data.~hkRefPtr<hkbBehaviorGraphData>();
    hkReferencedObject::~hkReferencedObject();
}
}   // namespace ns_hkbBehaviorInfo_dtor

// @f4 0x141debc10
namespace ns_hkbCharacterSkinInfo_dtor {
extern char hkContainerHeapAllocator_s_alloc[];
class hkBaseObject {
public:
    virtual ~hkBaseObject();
    static void* operator new(size_t, void* p) throw() { return p; }
    static void operator delete(void*, void*) {}
    hkBaseObject() {}
};
struct hkArrayRaw { void* data; int size; int capAndFlags; };
struct hkbCharacterSkinInfo {
    void* vt; int ref; int pad; char pad2[8];
    hkArrayRaw m_deformableSkins;
    hkArrayRaw m_rigidSkins;
};
static void hkArrayClear(hkArrayRaw& a, int elemSize)
{
    a.size = 0;
    if (a.capAndFlags >= 0)
        ((hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc)->bufFree(a.data, (a.capAndFlags & 0x3fffffff) * elemSize);
    a.data = 0;
    a.capAndFlags = 0x80000000;
}
void hkbCharacterSkinInfo_dtor(hkbCharacterSkinInfo* self)
{
    hkArrayClear(self->m_rigidSkins, 8);
    hkArrayClear(self->m_deformableSkins, 8);
    new (self) hkBaseObject();
}
}   // namespace ns_hkbCharacterSkinInfo_dtor

// @f4 0x141debcb0
namespace ns_hkbCharacterSteppedInfo_dtor {
class Object;

class hkMemoryAllocator {
public:
    virtual void unk00();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void bufFree(void* block, uint32_t bytes);
};

extern Object hkContainerHeapAllocator_s_alloc;
extern char hkBaseObject_vftable;

struct DynArray {
    void* data;
    uint32_t field08;
    int32_t count;
};

struct hkbCharacterSteppedInfo {
    const void* const* vtable;
    uint8_t blockAlloc[0x48];
    DynArray m_poseModelSpace;
    DynArray m_rigidAttachmentTransforms;
};

static void FreeArray(DynArray* array)
{
    array->field08 = 0;
    if (array->count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(array->count & 0x3fffffff) * 48;
        hkMemoryAllocator* allocator = reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc);
        allocator->bufFree(array->data, bytes);
    }
    array->data = 0;
    array->count = static_cast<int32_t>(0x80000000u);
}

void hkbCharacterSteppedInfo_dtor(hkbCharacterSteppedInfo* object)
{
    FreeArray(&object->m_rigidAttachmentTransforms);
    FreeArray(&object->m_poseModelSpace);
    object->vtable = reinterpret_cast<const void* const*>(&hkBaseObject_vftable);
}
}   // namespace ns_hkbCharacterSteppedInfo_dtor

// @f4 0x141debd50
namespace ns_hkbEventRaisedInfo_dtor {
struct hkbEventRaisedInfo;

struct hkbEventRaisedInfo
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    unsigned char m18; // +0x18
};

extern unsigned char hkBaseObject_vftable[];
void hkStringPtr_dtor(void*);

void* hkbEventRaisedInfo_dtor(hkbEventRaisedInfo* apArg1)
{
    hkStringPtr_dtor(&apArg1->m18);
    apArg1->m0 = hkBaseObject_vftable;
    return hkBaseObject_vftable;
}
}   // namespace ns_hkbEventRaisedInfo_dtor

// @f4 0x141debd80
namespace ns_hkbLinkedSymbolInfo_dtor {
// src: PC_PDB_2019 0x141debd80

class __declspec(novtable) hkbLinkedSymbolInfo : public hkReferencedObject {
public:
    virtual ~hkbLinkedSymbolInfo() throw();
    hkArray<hkStringPtr> m_eventNames;     // +0x10
    hkArray<hkStringPtr> m_variableNames;  // +0x20
};

hkbLinkedSymbolInfo::~hkbLinkedSymbolInfo() throw()
{
}
}   // namespace ns_hkbLinkedSymbolInfo_dtor

// @f4 0x141dec010
namespace ns_hkbSetNodePropertyCommand_dtor {
struct hkbSetNodePropertyCommand;

struct hkbSetNodePropertyCommand
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    unsigned char m18; // +0x18
    uint8_t pad19[0x7];
    unsigned char m20; // +0x20
};

extern unsigned char hkBaseObject_vftable[];
void hkStringPtr_dtor(void*);

void* hkbSetNodePropertyCommand_dtor(hkbSetNodePropertyCommand* apArg1)
{
    hkStringPtr_dtor(&apArg1->m20);
    hkStringPtr_dtor(&apArg1->m18);
    apArg1->m0 = hkBaseObject_vftable;
    return hkBaseObject_vftable;
}
}   // namespace ns_hkbSetNodePropertyCommand_dtor

// @f4 0x141dec050
namespace ns_hkbSetWordVariableCommand_dtor {
struct hkbSetWordVariableCommand;

struct hkbSetWordVariableCommand
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    unsigned char m18; // +0x18
};

extern unsigned char hkBaseObject_vftable[];
void hkStringPtr_dtor(void*);

void* hkbSetWordVariableCommand_dtor(hkbSetWordVariableCommand* apArg1)
{
    hkStringPtr_dtor(&apArg1->m18);
    apArg1->m0 = hkBaseObject_vftable;
    return hkBaseObject_vftable;
}
}   // namespace ns_hkbSetWordVariableCommand_dtor

// @f4 0x141dec240  Havok/behavior/utilities/visualdebugger/hkbvdbcommands.h:411
namespace ns_hkbBehaviorInfo_IdToNamePair_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);



extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;


void hkbBehaviorInfo_IdToNamePair_operator_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter& router = hkMemoryRouter::getInstance();
        router.heap().blockFree(p, 0x18);
    }
}
}   // namespace ns_hkbBehaviorInfo_IdToNamePair_operator_delete

// @f4 0x141dec280  Havok/behavior/utilities/visualdebugger/hkbvdbcommands.h:253
namespace ns_hkbAiControlCancelPathCommand_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkbAiControlCancelPathCommand_operator_delete(GameObject* p, uint64_t nbytes)
{
    uint16_t stored = p->storedIndex;
    if (stored != 0xffff)
        nbytes = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(p, (unsigned int)nbytes);
}
}   // namespace ns_hkbAiControlCancelPathCommand_operator_delete

// @f4 0x141dec2d0  Havok/behavior/utilities/visualdebugger/hkbvdbcommands.h:240
namespace ns_hkbAiControlPathToCommand_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkbAiControlPathToCommand_operator_delete(GameObject* p, uint64_t nbytes)
{
    uint16_t stored = p->storedIndex;
    if (stored != 0xffff)
        nbytes = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(p, (unsigned int)nbytes);
}
}   // namespace ns_hkbAiControlPathToCommand_operator_delete

// @f4 0x141dec320  Havok/behavior/utilities/visualdebugger/hkbvdbcommands.h:508
namespace ns_hkbAuxiliaryNodeInfo_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkbAuxiliaryNodeInfo_operator_delete(GameObject* p, uint64_t nbytes)
{
    uint16_t stored = p->storedIndex;
    if (stored != 0xffff)
        nbytes = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(p, (unsigned int)nbytes);
}
}   // namespace ns_hkbAuxiliaryNodeInfo_operator_delete

// @f4 0x141dec370  Havok/behavior/utilities/visualdebugger/hkbvdbcommands.h:440
namespace ns_hkbBehaviorEventsInfo_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkbBehaviorEventsInfo_operator_delete(GameObject* p, uint64_t nbytes)
{
    uint16_t stored = p->storedIndex;
    if (stored != 0xffff)
        nbytes = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(p, (unsigned int)nbytes);
}
}   // namespace ns_hkbBehaviorEventsInfo_operator_delete

// @f4 0x141dec3c0  Havok/behavior/utilities/visualdebugger/hkbvdbcommands.h:533
namespace ns_hkbBehaviorGraphInternalStateInfo_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkbBehaviorGraphInternalStateInfo_operator_delete(GameObject* p, uint64_t nbytes)
{
    uint16_t stored = p->storedIndex;
    if (stored != 0xffff)
        nbytes = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(p, (unsigned int)nbytes);
}
}   // namespace ns_hkbBehaviorGraphInternalStateInfo_operator_delete

// @f4 0x141dec410  Havok/behavior/utilities/visualdebugger/hkbvdbcommands.h:400
namespace ns_hkbBehaviorInfo_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkbBehaviorInfo_operator_delete(GameObject* p, uint64_t nbytes)
{
    uint16_t stored = p->storedIndex;
    if (stored != 0xffff)
        nbytes = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(p, (unsigned int)nbytes);
}
}   // namespace ns_hkbBehaviorInfo_operator_delete

// @f4 0x141dec460  Havok/behavior/utilities/visualdebugger/hkbvdbcommands.h:223
namespace ns_hkbCameraVariablesChangedCommand_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkbCameraVariablesChangedCommand_operator_delete(GameObject* p, uint64_t nbytes)
{
    uint16_t stored = p->storedIndex;
    if (stored != 0xffff)
        nbytes = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(p, (unsigned int)nbytes);
}
}   // namespace ns_hkbCameraVariablesChangedCommand_operator_delete

// @f4 0x141dec4b0  Havok/behavior/utilities/visualdebugger/hkbvdbcommands.h:297
namespace ns_hkbCharacterAddedInfo_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkbCharacterAddedInfo_operator_delete(GameObject* p, uint64_t nbytes)
{
    uint16_t stored = p->storedIndex;
    if (stored != 0xffff)
        nbytes = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(p, (unsigned int)nbytes);
}
}   // namespace ns_hkbCharacterAddedInfo_operator_delete

// @f4 0x141dec500  Havok/behavior/utilities/visualdebugger/hkbvdbcommands.h:85
namespace ns_hkbCharacterControlCommand_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkbCharacterControlCommand_operator_delete(GameObject* p, uint64_t nbytes)
{
    uint16_t stored = p->storedIndex;
    if (stored != 0xffff)
        nbytes = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(p, (unsigned int)nbytes);
}
}   // namespace ns_hkbCharacterControlCommand_operator_delete

// @f4 0x141dec550  Havok/behavior/utilities/visualdebugger/hkbvdbcommands.h:337
namespace ns_hkbCharacterInfo_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkbCharacterInfo_operator_delete(GameObject* p, uint64_t nbytes)
{
    uint16_t stored = p->storedIndex;
    if (stored != 0xffff)
        nbytes = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(p, (unsigned int)nbytes);
}
}   // namespace ns_hkbCharacterInfo_operator_delete

// @f4 0x141dec5a0  Havok/behavior/utilities/visualdebugger/hkbvdbcommands.h:565
namespace ns_hkbCharacterSelectedInfo_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkbCharacterSelectedInfo_operator_delete(GameObject* p, uint64_t nbytes)
{
    uint16_t stored = p->storedIndex;
    if (stored != 0xffff)
        nbytes = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(p, (unsigned int)nbytes);
}
}   // namespace ns_hkbCharacterSelectedInfo_operator_delete

// @f4 0x141dec5f0  Havok/behavior/utilities/visualdebugger/hkbvdbcommands.h:383
namespace ns_hkbCharacterSkinInfo_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkbCharacterSkinInfo_operator_delete(GameObject* p, uint64_t nbytes)
{
    uint16_t stored = p->storedIndex;
    if (stored != 0xffff)
        nbytes = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(p, (unsigned int)nbytes);
}
}   // namespace ns_hkbCharacterSkinInfo_operator_delete

// @f4 0x141dec640  Havok/behavior/utilities/visualdebugger/hkbvdbcommands.h:363
namespace ns_hkbCharacterSteppedInfo_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkbCharacterSteppedInfo_operator_delete(GameObject* p, uint64_t nbytes)
{
    uint16_t stored = p->storedIndex;
    if (stored != 0xffff)
        nbytes = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(p, (unsigned int)nbytes);
}
}   // namespace ns_hkbCharacterSteppedInfo_operator_delete

// @f4 0x141dec690  Havok/behavior/utilities/visualdebugger/hkbvdbcommands.h:460
namespace ns_hkbEventRaisedInfo_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkbEventRaisedInfo_operator_delete(GameObject* p, uint64_t nbytes)
{
    uint16_t stored = p->storedIndex;
    if (stored != 0xffff)
        nbytes = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(p, (unsigned int)nbytes);
}
}   // namespace ns_hkbEventRaisedInfo_operator_delete

// @f4 0x141dec6e0  Havok/behavior/utilities/visualdebugger/hkbvdbcommands.h:492
namespace ns_hkbLinkedSymbolInfo_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkbLinkedSymbolInfo_operator_delete(GameObject* p, uint64_t nbytes)
{
    uint16_t stored = p->storedIndex;
    if (stored != 0xffff)
        nbytes = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(p, (unsigned int)nbytes);
}
}   // namespace ns_hkbLinkedSymbolInfo_operator_delete

// @f4 0x141dec730  Havok/behavior/utilities/visualdebugger/hkbvdbcommands.h:107
namespace ns_hkbRaiseEventCommand_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkbRaiseEventCommand_operator_delete(GameObject* p, uint64_t nbytes)
{
    uint16_t stored = p->storedIndex;
    if (stored != 0xffff)
        nbytes = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(p, (unsigned int)nbytes);
}
}   // namespace ns_hkbRaiseEventCommand_operator_delete

// @f4 0x141dec780  Havok/behavior/utilities/visualdebugger/hkbvdbcommands.h:210
namespace ns_hkbRebuildScriptsCommand_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkbRebuildScriptsCommand_operator_delete(GameObject* p, uint64_t nbytes)
{
    uint16_t stored = p->storedIndex;
    if (stored != 0xffff)
        nbytes = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(p, (unsigned int)nbytes);
}
}   // namespace ns_hkbRebuildScriptsCommand_operator_delete

// @f4 0x141dec7d0  Havok/behavior/utilities/visualdebugger/hkbvdbcommands.h:174
namespace ns_hkbSetBehaviorCommand_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkbSetBehaviorCommand_operator_delete(GameObject* p, uint64_t nbytes)
{
    uint16_t stored = p->storedIndex;
    if (stored != 0xffff)
        nbytes = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(p, (unsigned int)nbytes);
}
}   // namespace ns_hkbSetBehaviorCommand_operator_delete

// @f4 0x141dec820  Havok/behavior/utilities/visualdebugger/hkbvdbcommands.h:158
namespace ns_hkbSetLocalTimeOfClipGeneratorCommand_operator_delete {

struct hkMemoryRouter
{
	uint64_t unk00[11];
	hkMemoryAllocator* heap;  // 58
};

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long a_index);
extern unsigned long hkMemoryRouter_s_memoryRouter;

class hkReferencedObject
{
public:
	virtual void Unk00();
	uint16_t m_referenceCount;   // 08
	uint16_t m_memSizeAndFlags;  // 0A
};

class hkbSetLocalTimeOfClipGeneratorCommand : public hkReferencedObject
{
public:
	static void operator delete(void* p, size_t nbytes);
};

// src: PC_PDB_2019 0x141dec820
void hkbSetLocalTimeOfClipGeneratorCommand::operator delete(void* p, size_t nbytes)
{
	hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
	const int numBytes = (b->m_memSizeAndFlags == 0xFFFF) ? static_cast<int>(nbytes) : b->m_memSizeAndFlags;
	hkMemoryRouter* router = static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
	router->heap->blockFree(p, numBytes);
}
}   // namespace ns_hkbSetLocalTimeOfClipGeneratorCommand_operator_delete

// @f4 0x141dec870  Havok/behavior/utilities/visualdebugger/hkbvdbcommands.h:193
namespace ns_hkbSetNodePropertyCommand_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkbSetNodePropertyCommand_operator_delete(GameObject* p, uint64_t nbytes)
{
    uint16_t stored = p->storedIndex;
    if (stored != 0xffff)
        nbytes = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(p, (unsigned int)nbytes);
}
}   // namespace ns_hkbSetNodePropertyCommand_operator_delete

// @f4 0x141dec8c0  Havok/behavior/utilities/visualdebugger/hkbvdbcommands.h:123
namespace ns_hkbSetSelectedCharacterCommand_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkbSetSelectedCharacterCommand_operator_delete(GameObject* p, uint64_t nbytes)
{
    uint16_t stored = p->storedIndex;
    if (stored != 0xffff)
        nbytes = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(p, (unsigned int)nbytes);
}
}   // namespace ns_hkbSetSelectedCharacterCommand_operator_delete

// @f4 0x141dec910  Havok/behavior/utilities/visualdebugger/hkbvdbcommands.h:137
namespace ns_hkbSetWordVariableCommand_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkbSetWordVariableCommand_operator_delete(GameObject* p, uint64_t nbytes)
{
    uint16_t stored = p->storedIndex;
    if (stored != 0xffff)
        nbytes = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(p, (unsigned int)nbytes);
}
}   // namespace ns_hkbSetWordVariableCommand_operator_delete

// @f4 0x141dec960  Havok/behavior/utilities/visualdebugger/hkbvdbcommands.h:61
namespace ns_hkbSimulationControlCommand_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkbSimulationControlCommand_operator_delete(GameObject* p, uint64_t nbytes)
{
    uint16_t stored = p->storedIndex;
    if (stored != 0xffff)
        nbytes = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(p, (unsigned int)nbytes);
}
}   // namespace ns_hkbSimulationControlCommand_operator_delete

// @f4 0x141dec9b0  Havok/behavior/utilities/visualdebugger/hkbvdbcommands.h:478
namespace ns_hkbSimulationStateInfo_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkbSimulationStateInfo_operator_delete(GameObject* p, uint64_t nbytes)
{
    uint16_t stored = p->storedIndex;
    if (stored != 0xffff)
        nbytes = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(p, (unsigned int)nbytes);
}
}   // namespace ns_hkbSimulationStateInfo_operator_delete

// @f4 0x141deca00
namespace ns_hkRefPtr_hkbAuxiliaryNodeInfo_scalar_deleting_dtor {
// src: PC_PDB_2019 0x141deca00

struct hkRefPtr {
    hkRefObj* m_pntr;
};

hkRefPtr* target(hkRefPtr* self) {
    if (self->m_pntr) {
        self->m_pntr->removeReference();
    }
    self->m_pntr = nullptr;
    return self;
}
}   // namespace ns_hkRefPtr_hkbAuxiliaryNodeInfo_scalar_deleting_dtor

// @f4 0x141deca70
namespace ns_hkbBehaviorInfo_IdToNamePair_scalar_deleting_dtor {
extern uint32_t hkMemoryRouter_s_memoryRouter;

void hkStringPtr_dtor(void* object);

struct ThreadData
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    void* allocator;
};

struct AllocatorVtable
{
    void* unk00;
    void* unk08;
    void (*free)(void* allocator, void* object, uint32_t size);
};

void* hkbBehaviorInfo_IdToNamePair_scalar_deleting_dtor(void* object, uint32_t flags)
{
    hkStringPtr_dtor((uint8_t*)object + 8);
    hkStringPtr_dtor(object);

    if ((flags & 1) != 0 && object != 0)
    {
        void* threadData = TlsGetValue(hkMemoryRouter_s_memoryRouter);
        void* allocator = ((ThreadData*)threadData)->allocator;
        AllocatorVtable* vtable = *(AllocatorVtable**)allocator;
        vtable->free(allocator, object, 0x18);
    }

    return object;
}
}   // namespace ns_hkbBehaviorInfo_IdToNamePair_scalar_deleting_dtor

// @f4 0x141decad0
namespace ns_hkbAiControlCancelPathCommand_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* hkBaseObject_vftable;

struct hkMemoryAllocator {
    virtual void v0();
    virtual void blockAlloc();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    hkMemoryAllocator* alloc58;
};

hkObj* target(hkObj* self, uint32_t flags) {
    self->vtbl = &hkBaseObject_vftable;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x18 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkbAiControlCancelPathCommand_scalar_deleting_dtor

// @f4 0x141decb30
namespace ns_hkbAiControlPathToCommand_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* hkBaseObject_vftable;

struct hkMemoryAllocator {
    virtual void v0();
    virtual void blockAlloc();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    hkMemoryAllocator* alloc58;
};

hkObj* target(hkObj* self, uint32_t flags) {
    self->vtbl = &hkBaseObject_vftable;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x30 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkbAiControlPathToCommand_scalar_deleting_dtor

// @f4 0x141decb90
namespace ns_hkbAuxiliaryNodeInfo_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkbAuxiliaryNodeInfo_dtor(void* self);

struct hkMemoryAllocator {
    virtual void v0();
    virtual void blockAlloc();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    hkMemoryAllocator* alloc58;
};

hkObj* target(hkObj* self, uint32_t flags) {
    hkbAuxiliaryNodeInfo_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x30 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkbAuxiliaryNodeInfo_scalar_deleting_dtor

// @f4 0x141decc90
namespace ns_hkbBehaviorGraphInternalStateInfo_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkbBehaviorGraphInternalStateInfo_dtor(void* self);

struct hkMemoryAllocator {
    virtual void v0();
    virtual void blockAlloc();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    hkMemoryAllocator* alloc58;
};

hkObj* target(hkObj* self, uint32_t flags) {
    hkbBehaviorGraphInternalStateInfo_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x50 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkbBehaviorGraphInternalStateInfo_scalar_deleting_dtor

// @f4 0x141deccf0
namespace ns_hkbBehaviorInfo_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkbBehaviorInfo_dtor(void* self);

struct hkMemoryAllocator {
    virtual void v0();
    virtual void blockAlloc();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    hkMemoryAllocator* alloc58;
};

hkObj* target(hkObj* self, uint32_t flags) {
    hkbBehaviorInfo_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x30 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkbBehaviorInfo_scalar_deleting_dtor

// @f4 0x141decd50
namespace ns_hkbCameraVariablesChangedCommand_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkbCameraVariablesChangedCommand_dtor(void* self);

struct hkMemoryAllocator {
    virtual void v0();
    virtual void blockAlloc();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    hkMemoryAllocator* alloc58;
};

hkObj* target(hkObj* self, uint32_t flags) {
    hkbCameraVariablesChangedCommand_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x50 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkbCameraVariablesChangedCommand_scalar_deleting_dtor

// @f4 0x141decdb0
namespace ns_hkbCharacterAddedInfo_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkbCharacterAddedInfo_dtor(void* self);

struct hkMemoryAllocator {
    virtual void v0();
    virtual void blockAlloc();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    hkMemoryAllocator* alloc58;
};

hkObj* target(hkObj* self, uint32_t flags) {
    hkbCharacterAddedInfo_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x90 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkbCharacterAddedInfo_scalar_deleting_dtor

// @f4 0x141dece10
namespace ns_hkbCharacterControlCommand_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* hkBaseObject_vftable;

struct hkMemoryAllocator {
    virtual void v0();
    virtual void blockAlloc();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    hkMemoryAllocator* alloc58;
};

hkObj* target(hkObj* self, uint32_t flags) {
    self->vtbl = &hkBaseObject_vftable;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x20 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkbCharacterControlCommand_scalar_deleting_dtor

// @f4 0x141dece70
namespace ns_hkbCharacterInfo_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* hkBaseObject_vftable;

struct hkMemoryAllocator {
    virtual void v0();
    virtual void blockAlloc();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    hkMemoryAllocator* alloc58;
};

hkObj* target(hkObj* self, uint32_t flags) {
    self->vtbl = &hkBaseObject_vftable;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x20 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkbCharacterInfo_scalar_deleting_dtor

// @f4 0x141deced0
namespace ns_hkbCharacterSelectedInfo_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* hkBaseObject_vftable;

struct hkMemoryAllocator {
    virtual void v0();
    virtual void blockAlloc();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    hkMemoryAllocator* alloc58;
};

hkObj* target(hkObj* self, uint32_t flags) {
    self->vtbl = &hkBaseObject_vftable;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x20 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkbCharacterSelectedInfo_scalar_deleting_dtor

// @f4 0x141decf30
namespace ns_hkbCharacterSkinInfo_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkbCharacterSkinInfo_dtor(void* self);

struct hkMemoryAllocator {
    virtual void v0();
    virtual void blockAlloc();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    hkMemoryAllocator* alloc58;
};

hkObj* target(hkObj* self, uint32_t flags) {
    hkbCharacterSkinInfo_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x38 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkbCharacterSkinInfo_scalar_deleting_dtor

// @f4 0x141decf90
namespace ns_hkbCharacterSteppedInfo_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkbCharacterSteppedInfo_dtor(void* self);

struct hkMemoryAllocator {
    virtual void v0();
    virtual void blockAlloc();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    hkMemoryAllocator* alloc58;
};

hkObj* target(hkObj* self, uint32_t flags) {
    hkbCharacterSteppedInfo_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x70 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkbCharacterSteppedInfo_scalar_deleting_dtor

// @f4 0x141ded060
namespace ns_hkbLinkedSymbolInfo_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkbLinkedSymbolInfo_dtor(void* self);

struct hkMemoryAllocator {
    virtual void v0();
    virtual void blockAlloc();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    hkMemoryAllocator* alloc58;
};

hkObj* target(hkObj* self, uint32_t flags) {
    hkbLinkedSymbolInfo_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x30 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkbLinkedSymbolInfo_scalar_deleting_dtor

// @f4 0x141ded0c0
namespace ns_hkbRaiseEventCommand_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* hkBaseObject_vftable;

struct hkMemoryAllocator {
    virtual void v0();
    virtual void blockAlloc();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    hkMemoryAllocator* alloc58;
};

hkObj* target(hkObj* self, uint32_t flags) {
    self->vtbl = &hkBaseObject_vftable;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x20 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkbRaiseEventCommand_scalar_deleting_dtor

// @f4 0x141ded120
namespace ns_hkbRebuildScriptsCommand_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* hkBaseObject_vftable;

struct hkMemoryAllocator {
    virtual void v0();
    virtual void blockAlloc();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    hkMemoryAllocator* alloc58;
};

hkObj* target(hkObj* self, uint32_t flags) {
    self->vtbl = &hkBaseObject_vftable;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x18 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkbRebuildScriptsCommand_scalar_deleting_dtor

// @f4 0x141ded180
namespace ns_hkbSetBehaviorCommand_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkbSetBehaviorCommand_dtor(void* self);

struct hkMemoryAllocator {
    virtual void v0();
    virtual void blockAlloc();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    hkMemoryAllocator* alloc58;
};

hkObj* target(hkObj* self, uint32_t flags) {
    hkbSetBehaviorCommand_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x48 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkbSetBehaviorCommand_scalar_deleting_dtor

// @f4 0x141ded1e0
namespace ns_hkbSetLocalTimeOfClipGeneratorCommand_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* hkBaseObject_vftable;

struct hkMemoryAllocator {
    virtual void v0();
    virtual void blockAlloc();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    hkMemoryAllocator* alloc58;
};

hkObj* target(hkObj* self, uint32_t flags) {
    self->vtbl = &hkBaseObject_vftable;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x20 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkbSetLocalTimeOfClipGeneratorCommand_scalar_deleting_dtor

// @f4 0x141ded240
namespace ns_hkbSetNodePropertyCommand_scalar_deleting_dtor {
struct hkbSetNodePropertyCommand
{
    void* vtable;
    uint8_t unk08[2];
    uint16_t sizeField;
    uint8_t unk0c[0xc];
    uint64_t m_nodeName;
    uint64_t m_propertyName;
};

extern uint32_t hkMemoryRouter_s_memoryRouter;
extern char hkBaseObject_vftable;
extern void* imp_TlsGetValue;

void hkStringPtr_dtor(void* member);

hkbSetNodePropertyCommand* hkbSetNodePropertyCommand_scalar_deleting_dtor(hkbSetNodePropertyCommand* object, unsigned int deleteFlags)
{
    hkStringPtr_dtor(&object->m_propertyName);
    hkStringPtr_dtor(&object->m_nodeName);
    object->vtable = &hkBaseObject_vftable;
    if (deleteFlags & 1)
    {
        uint16_t size = object->sizeField;
        uint32_t allocSize = 0x30;
        if (size != 0xffff)
            allocSize = size;
        void* tls = ((void*(__stdcall*)(uint32_t))imp_TlsGetValue)(hkMemoryRouter_s_memoryRouter);
        void* manager = *(void**)((uint8_t*)tls + 0x58);
        reinterpret_cast<hkMemoryAllocator*>(manager)->blockFree(object, allocSize);
    }
    return object;
}
}   // namespace ns_hkbSetNodePropertyCommand_scalar_deleting_dtor

// @f4 0x141ded2b0
namespace ns_hkbSetSelectedCharacterCommand_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* hkBaseObject_vftable;

struct hkMemoryAllocator {
    virtual void v0();
    virtual void blockAlloc();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    hkMemoryAllocator* alloc58;
};

hkObj* target(hkObj* self, uint32_t flags) {
    self->vtbl = &hkBaseObject_vftable;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x18 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkbSetSelectedCharacterCommand_scalar_deleting_dtor

// @f4 0x141ded310
namespace ns_hkbSetWordVariableCommand_scalar_deleting_dtor {
void hkStringPtr_dtor(void* self);

extern uint32_t hkMemoryRouter_s_memoryRouter;
extern char hkBaseObject_vftable;

struct hkMemoryAllocator
{
    virtual void unk00();
    virtual void blockAlloc();
    virtual void blockFree(void* object, uint32_t size);
};

struct TlsData
{
    char pad00[0x58];
    hkMemoryAllocator* allocator;
};

struct hkbSetWordVariableCommand
{
    void* vtable;
    uint16_t unk08;
    uint16_t size0a;
};

hkbSetWordVariableCommand* hkbSetWordVariableCommand_scalar_deleting_dtor(hkbSetWordVariableCommand* self, int flags)
{
    hkStringPtr_dtor((char*)self + 0x18);
    self->vtable = &hkBaseObject_vftable;

    if (flags & 1)
    {
        uint32_t size = 0x50;
        if (self->size0a != 0xffff)
            size = self->size0a;

        TlsData* tls = (TlsData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        hkMemoryAllocator* allocator = tls->allocator;
        allocator->blockFree(self, size);
    }

    return self;
}
}   // namespace ns_hkbSetWordVariableCommand_scalar_deleting_dtor

// @f4 0x141ded380
namespace ns_hkbSimulationControlCommand_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* hkBaseObject_vftable;

struct hkMemoryAllocator {
    virtual void v0();
    virtual void blockAlloc();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    hkMemoryAllocator* alloc58;
};

hkObj* target(hkObj* self, uint32_t flags) {
    self->vtbl = &hkBaseObject_vftable;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x18 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkbSimulationControlCommand_scalar_deleting_dtor

// @f4 0x141ded3e0
namespace ns_hkbSimulationStateInfo_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* hkBaseObject_vftable;

struct hkMemoryAllocator {
    virtual void v0();
    virtual void blockAlloc();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    hkMemoryAllocator* alloc58;
};

hkObj* target(hkObj* self, uint32_t flags) {
    self->vtbl = &hkBaseObject_vftable;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x18 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkbSimulationStateInfo_scalar_deleting_dtor

// @f4 0x141ded4d0  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkRefPtr_hkbAuxiliaryNodeInfo_clearAndDeallocate {
struct hkReferencedObject {
    virtual void dtor() = 0;
    virtual void f08() = 0;
    virtual void getClassType() = 0;
    virtual void deleteThis() const = 0;
    union {
        long m_refCountAndSize;
        struct {
            unsigned short m_referenceCount;
            unsigned short m_memSizeAndFlags;
        };
    };
};

struct hkRefPtr {
    const hkReferencedObject* m_pntr;
    ~hkRefPtr() {
        const hkReferencedObject* p = m_pntr;
        if (p && p->m_memSizeAndFlags != 0) {
            long oldVal;
            long nextVal;
            do {
                oldVal = p->m_refCountAndSize;
                nextVal = oldVal ^ (((oldVal - 1) ^ oldVal) & 0xFFFF);
            } while (_InterlockedCompareExchange((long*)&p->m_refCountAndSize, nextVal, oldVal) != oldVal);
            if ((short)nextVal == 0) {
                p->deleteThis();
            }
        }
        m_pntr = 0;
    }
};

struct hkMemoryAllocator {
    virtual void f00() = 0;
    virtual void blockAlloc() = 0;
    virtual void blockFree() = 0;
    virtual void bufAlloc() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct hkArrayBase {
    hkRefPtr* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator& alloc);
};

// src: PC_PDB_2019 0x141ded4d0
void hkArrayBase::_clearAndDeallocate(hkMemoryAllocator& alloc) {
    hkRefPtr* p = m_data;
    for (int i = m_size - 1; i >= 0; --i) {
        p[i].~hkRefPtr();
    }
    m_size = 0;
    if (m_capacityAndFlags >= 0) {
        alloc.bufFree(m_data, (m_capacityAndFlags & 0x3fffffff) * (int)sizeof(hkRefPtr));
    }
    m_data = 0;
    m_capacityAndFlags = (int)0x80000000;
}
}   // namespace ns_hkArrayBase_hkRefPtr_hkbAuxiliaryNodeInfo_clearAndDeallocate

// @f4 0x141ded5a0  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkRefPtr_hkbBehaviorGraph_clearAndDeallocate {
struct hkReferencedObject {
    virtual void dtor() = 0;
    virtual void f08() = 0;
    virtual void getClassType() = 0;
    virtual void deleteThis() const = 0;
    union {
        long m_refCountAndSize;
        struct {
            unsigned short m_referenceCount;
            unsigned short m_memSizeAndFlags;
        };
    };
};

struct hkRefPtr {
    const hkReferencedObject* m_pntr;
    ~hkRefPtr() {
        const hkReferencedObject* p = m_pntr;
        if (p && p->m_memSizeAndFlags != 0) {
            long oldVal;
            long nextVal;
            do {
                oldVal = p->m_refCountAndSize;
                nextVal = oldVal ^ (((oldVal - 1) ^ oldVal) & 0xFFFF);
            } while (_InterlockedCompareExchange((long*)&p->m_refCountAndSize, nextVal, oldVal) != oldVal);
            if ((short)nextVal == 0) {
                p->deleteThis();
            }
        }
        m_pntr = 0;
    }
};

struct hkMemoryAllocator {
    virtual void f00() = 0;
    virtual void blockAlloc() = 0;
    virtual void blockFree() = 0;
    virtual void bufAlloc() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct hkArrayBase {
    hkRefPtr* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator& alloc);
};

// src: PC_PDB_2019 0x141ded5a0
void hkArrayBase::_clearAndDeallocate(hkMemoryAllocator& alloc) {
    hkRefPtr* p = m_data;
    for (int i = m_size - 1; i >= 0; --i) {
        p[i].~hkRefPtr();
    }
    m_size = 0;
    if (m_capacityAndFlags >= 0) {
        alloc.bufFree(m_data, (m_capacityAndFlags & 0x3fffffff) * (int)sizeof(hkRefPtr));
    }
    m_data = 0;
    m_capacityAndFlags = (int)0x80000000;
}
}   // namespace ns_hkArrayBase_hkRefPtr_hkbBehaviorGraph_clearAndDeallocate

// @f4 0x141ded6d0  Havok/common/base/container/array/hkarray.inl:90
namespace ns_hkArrayBase_hkRefPtr_hkbAuxiliaryNodeInfo_clear {
struct hkReferencedObject {
    virtual void dtor() = 0;
    virtual void f08() = 0;
    virtual void getClassType() = 0;
    virtual void deleteThis() const = 0;
    union {
        long m_refCountAndSize;
        struct {
            unsigned short m_referenceCount;
            unsigned short m_memSizeAndFlags;
        };
    };
};

struct hkRefPtr {
    const hkReferencedObject* m_pntr;
    ~hkRefPtr() {
        const hkReferencedObject* p = m_pntr;
        if (p && p->m_memSizeAndFlags != 0) {
            long oldVal;
            long nextVal;
            do {
                oldVal = p->m_refCountAndSize;
                nextVal = oldVal ^ (((oldVal - 1) ^ oldVal) & 0xFFFF);
            } while (_InterlockedCompareExchange((long*)&p->m_refCountAndSize, nextVal, oldVal) != oldVal);
            if ((short)nextVal == 0) {
                p->deleteThis();
            }
        }
        m_pntr = 0;
    }
};

struct hkArrayBase {
    hkRefPtr* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clear();
};

// src: PC_PDB_2019 0x141ded6d0
void hkArrayBase::clear() {
    hkRefPtr* p = m_data;
    for (int i = m_size - 1; i >= 0; --i) {
        p[i].~hkRefPtr();
    }
    m_size = 0;
}
}   // namespace ns_hkArrayBase_hkRefPtr_hkbAuxiliaryNodeInfo_clear

// @f4 0x141ded780  Havok/common/base/container/array/hkarray.inl:90
namespace ns_hkArrayBase_hkRefPtr_hkbBehaviorGraph_clear {
struct hkReferencedObject {
    virtual void dtor() = 0;
    virtual void f08() = 0;
    virtual void getClassType() = 0;
    virtual void deleteThis() const = 0;
    union {
        long m_refCountAndSize;
        struct {
            unsigned short m_referenceCount;
            unsigned short m_memSizeAndFlags;
        };
    };
};

struct hkRefPtr {
    const hkReferencedObject* m_pntr;
    ~hkRefPtr() {
        const hkReferencedObject* p = m_pntr;
        if (p && p->m_memSizeAndFlags != 0) {
            long oldVal;
            long nextVal;
            do {
                oldVal = p->m_refCountAndSize;
                nextVal = oldVal ^ (((oldVal - 1) ^ oldVal) & 0xFFFF);
            } while (_InterlockedCompareExchange((long*)&p->m_refCountAndSize, nextVal, oldVal) != oldVal);
            if ((short)nextVal == 0) {
                p->deleteThis();
            }
        }
        m_pntr = 0;
    }
};

struct hkArrayBase {
    hkRefPtr* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clear();
};

// src: PC_PDB_2019 0x141ded780
void hkArrayBase::clear() {
    hkRefPtr* p = m_data;
    for (int i = m_size - 1; i >= 0; --i) {
        p[i].~hkRefPtr();
    }
    m_size = 0;
}
}   // namespace ns_hkArrayBase_hkRefPtr_hkbBehaviorGraph_clear

// @f4 0x141ded8c0  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hkbAuxiliaryNodeInfo {
// Havok array of reference-counted pointers: releases every element, newest first, then frees the
// buffer unless the array does not own it.

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

// The container heap allocator's shared instance.
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void unk08();
    virtual void getClassType();
    virtual void deleteThisReferencedObject() const;

    void removeReference() const
    {
        if ((m_memSizeAndRefCount >> 16) & 0xffff)
        {
            long expected;
            long desired;
            do
            {
                expected = m_memSizeAndRefCount;
                desired = (expected & ~0xffff) | ((expected - 1) & 0xffff);
            } while (_InterlockedCompareExchange(&m_memSizeAndRefCount, desired, expected) != expected);
            if ((desired & 0xffff) == 0)
                deleteThisReferencedObject();
        }
    }

    mutable long m_memSizeAndRefCount;
};

template <class T>
class hkRefPtr
{
public:
    ~hkRefPtr()
    {
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = 0;
    }

    T* m_pntr;
};

// A reference to any referenced object (it also keeps its class, not used here).
class hkRefVariant : public hkRefPtr<hkReferencedObject>
{
};

namespace hkArrayUtil
{
// Destroys n elements, last first.
template <class T>
__forceinline void destruct(T* ptr, int numElements)
{
    for (int i = numElements - 1; i >= 0; --i)
        ptr[i].~T();
}
}

template <class T, class Allocator>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    ~hkArray();

    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void clearAndDeallocate();

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T, class Allocator>
__forceinline void hkArray<T, Allocator>::clearAndDeallocate()
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        Allocator::get().bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(T));
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}

class hkbAuxiliaryNodeInfo : public hkReferencedObject
{
};

// src: PC_PDB_2019 0x141ded8c0
template <>
void hkArray<hkRefPtr<hkbAuxiliaryNodeInfo>, hkContainerHeapAllocator>::clearAndDeallocate()
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        hkContainerHeapAllocator::get().bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(hkRefPtr<hkbAuxiliaryNodeInfo>));
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace ns_hkArray_clearAndDeallocate_hkbAuxiliaryNodeInfo

// @f4 0x141ded990  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hkRefPtr_hkbBehaviorGraph {
// Havok array of reference-counted pointers: releases every element, newest first, then frees the
// buffer unless the array does not own it.

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

// The container heap allocator's shared instance.
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void unk08();
    virtual void getClassType();
    virtual void deleteThisReferencedObject() const;

    void removeReference() const
    {
        if ((m_memSizeAndRefCount >> 16) & 0xffff)
        {
            long expected;
            long desired;
            do
            {
                expected = m_memSizeAndRefCount;
                desired = (expected & ~0xffff) | ((expected - 1) & 0xffff);
            } while (_InterlockedCompareExchange(&m_memSizeAndRefCount, desired, expected) != expected);
            if ((desired & 0xffff) == 0)
                deleteThisReferencedObject();
        }
    }

    mutable long m_memSizeAndRefCount;
};

template <class T>
class hkRefPtr
{
public:
    ~hkRefPtr()
    {
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = 0;
    }

    T* m_pntr;
};

// A reference to any referenced object (it also keeps its class, not used here).
class hkRefVariant : public hkRefPtr<hkReferencedObject>
{
};

namespace hkArrayUtil
{
// Destroys n elements, last first.
template <class T>
__forceinline void destruct(T* ptr, int numElements)
{
    for (int i = numElements - 1; i >= 0; --i)
        ptr[i].~T();
}
}

template <class T, class Allocator>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    ~hkArray();

    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void clearAndDeallocate();

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T, class Allocator>
__forceinline void hkArray<T, Allocator>::clearAndDeallocate()
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        Allocator::get().bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(T));
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}

class hkbBehaviorGraph : public hkReferencedObject
{
};

// src: PC_PDB_2019 0x141ded990
template <>
void hkArray<hkRefPtr<hkbBehaviorGraph>, hkContainerHeapAllocator>::clearAndDeallocate()
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        hkContainerHeapAllocator::get().bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(hkRefPtr<hkbBehaviorGraph>));
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace ns_hkArray_clearAndDeallocate_hkRefPtr_hkbBehaviorGraph

// @f4 0x142b024b0  Havok/behavior/utilities/classes/reflections/hkbVdbCommandsReflection.cpp:75
namespace ns_init_hkbAiControlCancelPathCommandClass {
extern unsigned char hkbAiControlCancelPathCommandClass_Members[];
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hkbAiControlCancelPathCommandClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkbAiControlCancelPathCommandClass()
{
    hkClass_ctor(hkbAiControlCancelPathCommandClass, "hkbAiControlCancelPathCommand", hkReferencedObjectClass_2, 24, 0, 0, 0, 0, hkbAiControlCancelPathCommandClass_Members, 1, 0, 0, 0, 0);
}
}   // namespace ns_init_hkbAiControlCancelPathCommandClass

// @f4 0x142b02520  Havok/behavior/utilities/classes/reflections/hkbVdbCommandsReflection.cpp:117
namespace ns_init_hkbAiControlCancelPathCommandTypeInfo {
extern const char* hkbAiControlCancelPathCommandTypeInfo;
extern const char* hkbAiControlCancelPathCommandTypeInfo_m_scopedName;
extern void* hkbAiControlCancelPathCommandTypeInfo_m_finishLoadedObjectFunction;
extern void* hkbAiControlCancelPathCommandTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hkbAiControlCancelPathCommandTypeInfo_m_vtable;
extern unsigned __int64 hkbAiControlCancelPathCommandTypeInfo_m_size;
void* getVtablehkbAiControlCancelPathCommand();
void finishLoadedObjecthkbAiControlCancelPathCommand(void* apObject);
void cleanupLoadedObjecthkbAiControlCancelPathCommand(void* apObject);

void init_hkbAiControlCancelPathCommandTypeInfo()
{
	void* pType = getVtablehkbAiControlCancelPathCommand();
	hkbAiControlCancelPathCommandTypeInfo = "hkbAiControlCancelPathCommand";
	hkbAiControlCancelPathCommandTypeInfo_m_scopedName = "!hkbAiControlCancelPathCommand";
	hkbAiControlCancelPathCommandTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbAiControlCancelPathCommand;
	hkbAiControlCancelPathCommandTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbAiControlCancelPathCommand;
	hkbAiControlCancelPathCommandTypeInfo_m_vtable = pType;
	hkbAiControlCancelPathCommandTypeInfo_m_size = 0x18;
}
}   // namespace ns_init_hkbAiControlCancelPathCommandTypeInfo

// @f4 0x142b02580  Havok/behavior/utilities/classes/reflections/hkbVdbCommandsReflection.cpp:144
namespace ns_init_hkbAiControlPathToCommandClass {
extern unsigned char hkbAiControlPathToCommandClass_Members[];
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hkbAiControlPathToCommandClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkbAiControlPathToCommandClass()
{
    hkClass_ctor(hkbAiControlPathToCommandClass, "hkbAiControlPathToCommand", hkReferencedObjectClass_2, 48, 0, 0, 0, 0, hkbAiControlPathToCommandClass_Members, 2, 0, 0, 0, 0);
}
}   // namespace ns_init_hkbAiControlPathToCommandClass

// @f4 0x142b025f0  Havok/behavior/utilities/classes/reflections/hkbVdbCommandsReflection.cpp:186
namespace ns_init_hkbAiControlPathToCommandTypeInfo {
extern const char* hkbAiControlPathToCommandTypeInfo;
extern const char* hkbAiControlPathToCommandTypeInfo_m_scopedName;
extern void* hkbAiControlPathToCommandTypeInfo_m_finishLoadedObjectFunction;
extern void* hkbAiControlPathToCommandTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hkbAiControlPathToCommandTypeInfo_m_vtable;
extern unsigned __int64 hkbAiControlPathToCommandTypeInfo_m_size;
void* getVtablehkbAiControlPathToCommand();
void finishLoadedObjecthkbAiControlPathToCommand(void* apObject);
void cleanupLoadedObjecthkbAiControlPathToCommand(void* apObject);

void init_hkbAiControlPathToCommandTypeInfo()
{
	void* pType = getVtablehkbAiControlPathToCommand();
	hkbAiControlPathToCommandTypeInfo = "hkbAiControlPathToCommand";
	hkbAiControlPathToCommandTypeInfo_m_scopedName = "!hkbAiControlPathToCommand";
	hkbAiControlPathToCommandTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbAiControlPathToCommand;
	hkbAiControlPathToCommandTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbAiControlPathToCommand;
	hkbAiControlPathToCommandTypeInfo_m_vtable = pType;
	hkbAiControlPathToCommandTypeInfo_m_size = 0x30;
}
}   // namespace ns_init_hkbAiControlPathToCommandTypeInfo

// @f4 0x142b02650  Havok/behavior/utilities/classes/reflections/hkbVdbCommandsReflection.cpp:214
namespace ns_init_hkbAuxiliaryNodeInfoClass {
extern unsigned char hkbAuxiliaryNodeInfoClass_Members[];
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hkbAuxiliaryNodeInfoClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkbAuxiliaryNodeInfoClass()
{
    hkClass_ctor(hkbAuxiliaryNodeInfoClass, "hkbAuxiliaryNodeInfo", hkReferencedObjectClass_2, 48, 0, 0, 0, 0, hkbAuxiliaryNodeInfoClass_Members, 4, 0, 0, 0, 2);
}
}   // namespace ns_init_hkbAuxiliaryNodeInfoClass

// @f4 0x142b026c0  Havok/behavior/utilities/classes/reflections/hkbVdbCommandsReflection.cpp:195
namespace ns_init_hkbAuxiliaryNodeInfoClass_Members {
extern void* hkbToolNodeTypeNodeTypeEnum;
extern void* hkbAuxiliaryNodeInfoClass_Members_0_m_enum;

void* init_hkbAuxiliaryNodeInfoClass_Members()
{
    hkbAuxiliaryNodeInfoClass_Members_0_m_enum = hkbToolNodeTypeNodeTypeEnum;
    return hkbToolNodeTypeNodeTypeEnum;
}
}   // namespace ns_init_hkbAuxiliaryNodeInfoClass_Members

// @f4 0x142b026d0  Havok/behavior/utilities/classes/reflections/hkbVdbCommandsReflection.cpp:256
namespace ns_init_hkbAuxiliaryNodeInfoTypeInfo {
extern const char* hkbAuxiliaryNodeInfoTypeInfo;
extern const char* hkbAuxiliaryNodeInfoTypeInfo_m_scopedName;
extern void* hkbAuxiliaryNodeInfoTypeInfo_m_finishLoadedObjectFunction;
extern void* hkbAuxiliaryNodeInfoTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hkbAuxiliaryNodeInfoTypeInfo_m_vtable;
extern unsigned __int64 hkbAuxiliaryNodeInfoTypeInfo_m_size;
void* getVtablehkbAuxiliaryNodeInfo();
void finishLoadedObjecthkbAuxiliaryNodeInfo(void* apObject);
void cleanupLoadedObjecthkbAuxiliaryNodeInfo(void* apObject);

void init_hkbAuxiliaryNodeInfoTypeInfo()
{
	void* pType = getVtablehkbAuxiliaryNodeInfo();
	hkbAuxiliaryNodeInfoTypeInfo = "hkbAuxiliaryNodeInfo";
	hkbAuxiliaryNodeInfoTypeInfo_m_scopedName = "!hkbAuxiliaryNodeInfo";
	hkbAuxiliaryNodeInfoTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbAuxiliaryNodeInfo;
	hkbAuxiliaryNodeInfoTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbAuxiliaryNodeInfo;
	hkbAuxiliaryNodeInfoTypeInfo_m_vtable = pType;
	hkbAuxiliaryNodeInfoTypeInfo_m_size = 0x30;
}
}   // namespace ns_init_hkbAuxiliaryNodeInfoTypeInfo

// @f4 0x142b02730  Havok/behavior/utilities/classes/reflections/hkbVdbCommandsReflection.cpp:284
namespace ns_init_hkbBehaviorEventsInfoClass {
extern unsigned char hkbBehaviorEventsInfoClass_Members[];
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hkbBehaviorEventsInfoClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkbBehaviorEventsInfoClass()
{
    hkClass_ctor(hkbBehaviorEventsInfoClass, "hkbBehaviorEventsInfo", hkReferencedObjectClass_2, 48, 0, 0, 0, 0, hkbBehaviorEventsInfoClass_Members, 3, 0, 0, 0, 1);
}
}   // namespace ns_init_hkbBehaviorEventsInfoClass

// @f4 0x142b027a0  Havok/behavior/utilities/classes/reflections/hkbVdbCommandsReflection.cpp:326
namespace ns_init_hkbBehaviorEventsInfoTypeInfo {
extern const char* hkbBehaviorEventsInfoTypeInfo;
extern const char* hkbBehaviorEventsInfoTypeInfo_m_scopedName;
extern void* hkbBehaviorEventsInfoTypeInfo_m_finishLoadedObjectFunction;
extern void* hkbBehaviorEventsInfoTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hkbBehaviorEventsInfoTypeInfo_m_vtable;
extern unsigned __int64 hkbBehaviorEventsInfoTypeInfo_m_size;
void* getVtablehkbBehaviorEventsInfo();
void finishLoadedObjecthkbBehaviorEventsInfo(void* apObject);
void cleanupLoadedObjecthkbBehaviorEventsInfo(void* apObject);

void init_hkbBehaviorEventsInfoTypeInfo()
{
	void* pType = getVtablehkbBehaviorEventsInfo();
	hkbBehaviorEventsInfoTypeInfo = "hkbBehaviorEventsInfo";
	hkbBehaviorEventsInfoTypeInfo_m_scopedName = "!hkbBehaviorEventsInfo";
	hkbBehaviorEventsInfoTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbBehaviorEventsInfo;
	hkbBehaviorEventsInfoTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbBehaviorEventsInfo;
	hkbBehaviorEventsInfoTypeInfo_m_vtable = pType;
	hkbBehaviorEventsInfoTypeInfo_m_size = 0x30;
}
}   // namespace ns_init_hkbBehaviorEventsInfoTypeInfo

// @f4 0x142b02800  Havok/behavior/utilities/classes/reflections/hkbVdbCommandsReflection.cpp:356
namespace ns_init_hkbBehaviorGraphInternalStateInfoClass {
extern unsigned char hkbBehaviorGraphInternalStateInfoClass_Members[];
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hkbBehaviorGraphInternalStateInfoClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkbBehaviorGraphInternalStateInfoClass()
{
    hkClass_ctor(hkbBehaviorGraphInternalStateInfoClass, "hkbBehaviorGraphInternalStateInfo", hkReferencedObjectClass_2, 80, 0, 0, 0, 0, hkbBehaviorGraphInternalStateInfoClass_Members, 5, 0, 0, 0, 1);
}
}   // namespace ns_init_hkbBehaviorGraphInternalStateInfoClass

// @f4 0x142b02870  Havok/behavior/utilities/classes/reflections/hkbVdbCommandsReflection.cpp:398
namespace ns_init_hkbBehaviorGraphInternalStateInfoTypeInfo {
void finishLoadedObjecthkbBehaviorGraphInternalStateInfo(void* object);
void cleanupLoadedObjecthkbBehaviorGraphInternalStateInfo(void* object);
void* getVtablehkbBehaviorGraphInternalStateInfo();

struct TypeInfo
{
    const char* name;                     // 0x00
    const char* scopedName;               // 0x08
    void (*finishLoaded)(void* object);   // 0x10
    void (*cleanupLoaded)(void* object);  // 0x18
    void* classInfo;                      // 0x20
    uint64_t size;                        // 0x28
};

extern TypeInfo hkbBehaviorGraphInternalStateInfoTypeInfo;

// Registers the Havok type info for hkbBehaviorGraphInternalStateInfo.
void init_hkbBehaviorGraphInternalStateInfoTypeInfo()
{
    void* classInfo = getVtablehkbBehaviorGraphInternalStateInfo();
    hkbBehaviorGraphInternalStateInfoTypeInfo.name = "hkbBehaviorGraphInternalStateInfo";
    hkbBehaviorGraphInternalStateInfoTypeInfo.scopedName = "!hkbBehaviorGraphInternalStateInfo";
    hkbBehaviorGraphInternalStateInfoTypeInfo.finishLoaded = finishLoadedObjecthkbBehaviorGraphInternalStateInfo;
    hkbBehaviorGraphInternalStateInfoTypeInfo.cleanupLoaded = cleanupLoadedObjecthkbBehaviorGraphInternalStateInfo;
    hkbBehaviorGraphInternalStateInfoTypeInfo.classInfo = classInfo;
    hkbBehaviorGraphInternalStateInfoTypeInfo.size = 0x50;
}
}   // namespace ns_init_hkbBehaviorGraphInternalStateInfoTypeInfo

// @f4 0x142b028d0  Havok/behavior/utilities/classes/reflections/hkbVdbCommandsReflection.cpp:480
namespace ns_init_hkbBehaviorInfoClass {
extern unsigned char hkbBehaviorInfoClass_Members[];
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hkbBehaviorInfoClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkbBehaviorInfoClass()
{
    hkClass_ctor(hkbBehaviorInfoClass, "hkbBehaviorInfo", hkReferencedObjectClass_2, 48, 0, 0, 0, 0, hkbBehaviorInfoClass_Members, 3, 0, 0, 0, 1);
}
}   // namespace ns_init_hkbBehaviorInfoClass

// @f4 0x142b02940  Havok/behavior/utilities/classes/reflections/hkbVdbCommandsReflection.cpp:425
namespace ns_init_hkbBehaviorInfoIdToNamePairClass {
extern unsigned char hkbBehaviorInfo_IdToNamePairClass_Members[];
extern unsigned char hkbBehaviorInfoIdToNamePairClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkbBehaviorInfoIdToNamePairClass()
{
    hkClass_ctor(hkbBehaviorInfoIdToNamePairClass, "hkbBehaviorInfoIdToNamePair", 0, 24, 0, 0, 0, 0, hkbBehaviorInfo_IdToNamePairClass_Members, 4, 0, 0, 0, 1);
}
}   // namespace ns_init_hkbBehaviorInfoIdToNamePairClass

// @f4 0x142b029b0  Havok/behavior/utilities/classes/reflections/hkbVdbCommandsReflection.cpp:522
namespace ns_init_hkbBehaviorInfoTypeInfo {
extern const char* hkbBehaviorInfoTypeInfo;
extern const char* hkbBehaviorInfoTypeInfo_m_scopedName;
extern void* hkbBehaviorInfoTypeInfo_m_finishLoadedObjectFunction;
extern void* hkbBehaviorInfoTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hkbBehaviorInfoTypeInfo_m_vtable;
extern unsigned __int64 hkbBehaviorInfoTypeInfo_m_size;
void* getVtablehkbBehaviorInfo();
void finishLoadedObjecthkbBehaviorInfo(void* apObject);
void cleanupLoadedObjecthkbBehaviorInfo(void* apObject);

void init_hkbBehaviorInfoTypeInfo()
{
	void* pType = getVtablehkbBehaviorInfo();
	hkbBehaviorInfoTypeInfo = "hkbBehaviorInfo";
	hkbBehaviorInfoTypeInfo_m_scopedName = "!hkbBehaviorInfo";
	hkbBehaviorInfoTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbBehaviorInfo;
	hkbBehaviorInfoTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbBehaviorInfo;
	hkbBehaviorInfoTypeInfo_m_vtable = pType;
	hkbBehaviorInfoTypeInfo_m_size = 0x30;
}
}   // namespace ns_init_hkbBehaviorInfoTypeInfo

// @f4 0x142b02a10  Havok/behavior/utilities/classes/reflections/hkbVdbCommandsReflection.cpp:408
namespace ns_init_hkbBehaviorInfo_IdToNamePairClass_Members {
extern void* hkbToolNodeTypeNodeTypeEnum;
extern void* hkbBehaviorInfo_IdToNamePairClass_Members_2_m_enum;

void* init_hkbBehaviorInfo_IdToNamePairClass_Members()
{
    hkbBehaviorInfo_IdToNamePairClass_Members_2_m_enum = hkbToolNodeTypeNodeTypeEnum;
    return hkbToolNodeTypeNodeTypeEnum;
}
}   // namespace ns_init_hkbBehaviorInfo_IdToNamePairClass_Members

// @f4 0x142b02a20  Havok/behavior/utilities/classes/reflections/hkbVdbCommandsReflection.cpp:551
namespace ns_init_hkbCameraVariablesChangedCommandClass {
extern unsigned char hkbCameraVariablesChangedCommandClass_Members[];
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hkbCameraVariablesChangedCommandClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkbCameraVariablesChangedCommandClass()
{
    hkClass_ctor(hkbCameraVariablesChangedCommandClass, "hkbCameraVariablesChangedCommand", hkReferencedObjectClass_2, 80, 0, 0, 0, 0, hkbCameraVariablesChangedCommandClass_Members, 4, 0, 0, 0, 0);
}
}   // namespace ns_init_hkbCameraVariablesChangedCommandClass

// @f4 0x142b02a90  Havok/behavior/utilities/classes/reflections/hkbVdbCommandsReflection.cpp:593
namespace ns_init_hkbCameraVariablesChangedCommandTypeInfo {
extern const void* hkbCameraVariablesChangedCommandTypeInfo;
extern const void* hkbCameraVariablesChangedCommandTypeInfo_m_scopedName;
extern void (*hkbCameraVariablesChangedCommandTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hkbCameraVariablesChangedCommandTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* hkbCameraVariablesChangedCommandTypeInfo_m_vtable;
extern unsigned __int64 hkbCameraVariablesChangedCommandTypeInfo_m_size;
extern char str_hkbCameraVariablesChangedCommand[];
extern char str_hkbCameraVariablesChangedCommand_2[];
void* getVtablehkbCameraVariablesChangedCommand();
void finishLoadedObjecthkbCameraVariablesChangedCommand();
void cleanupLoadedObjecthkbCameraVariablesChangedCommand();

void init_hkbCameraVariablesChangedCommandTypeInfo()
{
	void* pResult = getVtablehkbCameraVariablesChangedCommand();
	hkbCameraVariablesChangedCommandTypeInfo = str_hkbCameraVariablesChangedCommand;
	hkbCameraVariablesChangedCommandTypeInfo_m_scopedName = str_hkbCameraVariablesChangedCommand_2;
	hkbCameraVariablesChangedCommandTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbCameraVariablesChangedCommand;
	hkbCameraVariablesChangedCommandTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbCameraVariablesChangedCommand;
	hkbCameraVariablesChangedCommandTypeInfo_m_vtable = pResult;
	hkbCameraVariablesChangedCommandTypeInfo_m_size = 0x50;
}
}   // namespace ns_init_hkbCameraVariablesChangedCommandTypeInfo

// @f4 0x142b02af0  Havok/behavior/utilities/classes/reflections/hkbVdbCommandsReflection.cpp:627
namespace ns_init_hkbCharacterAddedInfoClass {
extern unsigned char hkbCharacterAddedInfoClass_Members[];
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hkbCharacterAddedInfoClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkbCharacterAddedInfoClass()
{
    hkClass_ctor(hkbCharacterAddedInfoClass, "hkbCharacterAddedInfo", hkReferencedObjectClass_2, 144, 0, 0, 0, 0, hkbCharacterAddedInfoClass_Members, 9, 0, 0, 0, 1);
}
}   // namespace ns_init_hkbCharacterAddedInfoClass

// @f4 0x142b02b60  Havok/behavior/utilities/classes/reflections/hkbVdbCommandsReflection.cpp:669
namespace ns_init_hkbCharacterAddedInfoTypeInfo {
extern const void* hkbCharacterAddedInfoTypeInfo;
extern const void* hkbCharacterAddedInfoTypeInfo_m_scopedName;
extern void (*hkbCharacterAddedInfoTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hkbCharacterAddedInfoTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* hkbCharacterAddedInfoTypeInfo_m_vtable;
extern unsigned __int64 hkbCharacterAddedInfoTypeInfo_m_size;
extern char str_hkbCharacterAddedInfo[];
extern char str_hkbCharacterAddedInfo_2[];
void* getVtablehkbCharacterAddedInfo();
void finishLoadedObjecthkbCharacterAddedInfo();
void cleanupLoadedObjecthkbCharacterAddedInfo();

void init_hkbCharacterAddedInfoTypeInfo()
{
	void* pResult = getVtablehkbCharacterAddedInfo();
	hkbCharacterAddedInfoTypeInfo = str_hkbCharacterAddedInfo;
	hkbCharacterAddedInfoTypeInfo_m_scopedName = str_hkbCharacterAddedInfo_2;
	hkbCharacterAddedInfoTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbCharacterAddedInfo;
	hkbCharacterAddedInfoTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbCharacterAddedInfo;
	hkbCharacterAddedInfoTypeInfo_m_vtable = pResult;
	hkbCharacterAddedInfoTypeInfo_m_size = 0x90;
}
}   // namespace ns_init_hkbCharacterAddedInfoTypeInfo

// @f4 0x142b02bc0  Havok/behavior/utilities/classes/reflections/hkbVdbCommandsReflection.cpp:710
namespace ns_init_hkbCharacterControlCommandClass {
extern unsigned char hkbCharacterControlCommandEnums[];
extern unsigned char hkbCharacterControlCommandClass_Members[];
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hkbCharacterControlCommandClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkbCharacterControlCommandClass()
{
    hkClass_ctor(hkbCharacterControlCommandClass, "hkbCharacterControlCommand", hkReferencedObjectClass_2, 32, 0, 0, hkbCharacterControlCommandEnums, 1, hkbCharacterControlCommandClass_Members, 3, 0, 0, 0, 1);
}
}   // namespace ns_init_hkbCharacterControlCommandClass

// @f4 0x142b02c30  Havok/behavior/utilities/classes/reflections/hkbVdbCommandsReflection.cpp:692
extern void* hkbCharacterControlCommandCharacterControlCommandEnum;
extern void* hkbCharacterControlCommandClass_Members_1_m_enum;

void* init_hkbCharacterControlCommandClass_Members()
{
    hkbCharacterControlCommandClass_Members_1_m_enum = hkbCharacterControlCommandCharacterControlCommandEnum;
    return hkbCharacterControlCommandCharacterControlCommandEnum;
}

// @f4 0x142b02c40  Havok/behavior/utilities/classes/reflections/hkbVdbCommandsReflection.cpp:752
namespace ns_init_hkbCharacterControlCommandTypeInfo {
extern const char* hkbCharacterControlCommandTypeInfo;
extern const char* hkbCharacterControlCommandTypeInfo_m_scopedName;
extern void* hkbCharacterControlCommandTypeInfo_m_finishLoadedObjectFunction;
extern void* hkbCharacterControlCommandTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hkbCharacterControlCommandTypeInfo_m_vtable;
extern unsigned __int64 hkbCharacterControlCommandTypeInfo_m_size;
void* getVtablehkbCharacterControlCommand();
void finishLoadedObjecthkbCharacterControlCommand(void* apObject);
void cleanupLoadedObjecthkbCharacterControlCommand(void* apObject);

void init_hkbCharacterControlCommandTypeInfo()
{
	void* pType = getVtablehkbCharacterControlCommand();
	hkbCharacterControlCommandTypeInfo = "hkbCharacterControlCommand";
	hkbCharacterControlCommandTypeInfo_m_scopedName = "!hkbCharacterControlCommand";
	hkbCharacterControlCommandTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbCharacterControlCommand;
	hkbCharacterControlCommandTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbCharacterControlCommand;
	hkbCharacterControlCommandTypeInfo_m_vtable = pType;
	hkbCharacterControlCommandTypeInfo_m_size = 0x20;
}
}   // namespace ns_init_hkbCharacterControlCommandTypeInfo

// @f4 0x142b02ca0  Havok/behavior/utilities/classes/reflections/hkbVdbCommandsReflection.cpp:796
namespace ns_init_hkbCharacterInfoClass {
extern unsigned char hkbCharacterInfoEnums[];
extern unsigned char hkbCharacterInfoClass_Members[];
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hkbCharacterInfoClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkbCharacterInfoClass()
{
    hkClass_ctor(hkbCharacterInfoClass, "hkbCharacterInfo", hkReferencedObjectClass_2, 32, 0, 0, hkbCharacterInfoEnums, 1, hkbCharacterInfoClass_Members, 3, 0, 0, 0, 2);
}
}   // namespace ns_init_hkbCharacterInfoClass

// @f4 0x142b02d10  Havok/behavior/utilities/classes/reflections/hkbVdbCommandsReflection.cpp:778
extern void* hkbCharacterInfoEventEnum;
extern void* hkbCharacterInfoClass_Members_1_m_enum;

void* init_hkbCharacterInfoClass_Members()
{
    hkbCharacterInfoClass_Members_1_m_enum = hkbCharacterInfoEventEnum;
    return hkbCharacterInfoEventEnum;
}

// @f4 0x142b02d20  Havok/behavior/utilities/classes/reflections/hkbVdbCommandsReflection.cpp:838
namespace ns_init_hkbCharacterInfoTypeInfo {
extern const char* hkbCharacterInfoTypeInfo;
extern const char* hkbCharacterInfoTypeInfo_m_scopedName;
extern void* hkbCharacterInfoTypeInfo_m_finishLoadedObjectFunction;
extern void* hkbCharacterInfoTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hkbCharacterInfoTypeInfo_m_vtable;
extern unsigned __int64 hkbCharacterInfoTypeInfo_m_size;
void* getVtablehkbCharacterInfo();
void finishLoadedObjecthkbCharacterInfo(void* apObject);
void cleanupLoadedObjecthkbCharacterInfo(void* apObject);

void init_hkbCharacterInfoTypeInfo()
{
	void* pType = getVtablehkbCharacterInfo();
	hkbCharacterInfoTypeInfo = "hkbCharacterInfo";
	hkbCharacterInfoTypeInfo_m_scopedName = "!hkbCharacterInfo";
	hkbCharacterInfoTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbCharacterInfo;
	hkbCharacterInfoTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbCharacterInfo;
	hkbCharacterInfoTypeInfo_m_vtable = pType;
	hkbCharacterInfoTypeInfo_m_size = 0x20;
}
}   // namespace ns_init_hkbCharacterInfoTypeInfo

// @f4 0x142b02d80  Havok/behavior/utilities/classes/reflections/hkbVdbCommandsReflection.cpp:866
namespace ns_init_hkbCharacterSelectedInfoClass {
extern unsigned char hkbCharacterSelectedInfoClass_Members[];
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hkbCharacterSelectedInfoClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkbCharacterSelectedInfoClass()
{
    hkClass_ctor(hkbCharacterSelectedInfoClass, "hkbCharacterSelectedInfo", hkReferencedObjectClass_2, 32, 0, 0, 0, 0, hkbCharacterSelectedInfoClass_Members, 3, 0, 0, 0, 0);
}
}   // namespace ns_init_hkbCharacterSelectedInfoClass

// @f4 0x142b02df0  Havok/behavior/utilities/classes/reflections/hkbVdbCommandsReflection.cpp:908
namespace ns_init_hkbCharacterSelectedInfoTypeInfo {
extern const char* hkbCharacterSelectedInfoTypeInfo;
extern const char* hkbCharacterSelectedInfoTypeInfo_m_scopedName;
extern void* hkbCharacterSelectedInfoTypeInfo_m_finishLoadedObjectFunction;
extern void* hkbCharacterSelectedInfoTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hkbCharacterSelectedInfoTypeInfo_m_vtable;
extern unsigned __int64 hkbCharacterSelectedInfoTypeInfo_m_size;
void* getVtablehkbCharacterSelectedInfo();
void finishLoadedObjecthkbCharacterSelectedInfo(void* apObject);
void cleanupLoadedObjecthkbCharacterSelectedInfo(void* apObject);

void init_hkbCharacterSelectedInfoTypeInfo()
{
	void* pType = getVtablehkbCharacterSelectedInfo();
	hkbCharacterSelectedInfoTypeInfo = "hkbCharacterSelectedInfo";
	hkbCharacterSelectedInfoTypeInfo_m_scopedName = "!hkbCharacterSelectedInfo";
	hkbCharacterSelectedInfoTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbCharacterSelectedInfo;
	hkbCharacterSelectedInfoTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbCharacterSelectedInfo;
	hkbCharacterSelectedInfoTypeInfo_m_vtable = pType;
	hkbCharacterSelectedInfoTypeInfo_m_size = 0x20;
}
}   // namespace ns_init_hkbCharacterSelectedInfoTypeInfo

// @f4 0x142b02e50  Havok/behavior/utilities/classes/reflections/hkbVdbCommandsReflection.cpp:936
namespace ns_init_hkbCharacterSkinInfoClass {
extern unsigned char hkbCharacterSkinInfoClass_Members[];
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hkbCharacterSkinInfoClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkbCharacterSkinInfoClass()
{
    hkClass_ctor(hkbCharacterSkinInfoClass, "hkbCharacterSkinInfo", hkReferencedObjectClass_2, 56, 0, 0, 0, 0, hkbCharacterSkinInfoClass_Members, 3, 0, 0, 0, 2);
}
}   // namespace ns_init_hkbCharacterSkinInfoClass

// @f4 0x142b02ec0  Havok/behavior/utilities/classes/reflections/hkbVdbCommandsReflection.cpp:978
namespace ns_init_hkbCharacterSkinInfoTypeInfo {
extern const void* hkbCharacterSkinInfoTypeInfo;
extern const void* hkbCharacterSkinInfoTypeInfo_m_scopedName;
extern void (*hkbCharacterSkinInfoTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hkbCharacterSkinInfoTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* hkbCharacterSkinInfoTypeInfo_m_vtable;
extern unsigned __int64 hkbCharacterSkinInfoTypeInfo_m_size;
extern char str_hkbCharacterSkinInfo[];
extern char str_hkbCharacterSkinInfo_2[];
void* getVtablehkbCharacterSkinInfo();
void finishLoadedObjecthkbCharacterSkinInfo();
void cleanupLoadedObjecthkbCharacterSkinInfo();

void init_hkbCharacterSkinInfoTypeInfo()
{
	void* pResult = getVtablehkbCharacterSkinInfo();
	hkbCharacterSkinInfoTypeInfo = str_hkbCharacterSkinInfo;
	hkbCharacterSkinInfoTypeInfo_m_scopedName = str_hkbCharacterSkinInfo_2;
	hkbCharacterSkinInfoTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbCharacterSkinInfo;
	hkbCharacterSkinInfoTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbCharacterSkinInfo;
	hkbCharacterSkinInfoTypeInfo_m_vtable = pResult;
	hkbCharacterSkinInfoTypeInfo_m_size = 0x38;
}
}   // namespace ns_init_hkbCharacterSkinInfoTypeInfo

// @f4 0x142b02f20  Havok/behavior/utilities/classes/reflections/hkbVdbCommandsReflection.cpp:1008
namespace ns_init_hkbCharacterSteppedInfoClass {
extern unsigned char hkbCharacterSteppedInfoClass_Members[];
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hkbCharacterSteppedInfoClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkbCharacterSteppedInfoClass()
{
    hkClass_ctor(hkbCharacterSteppedInfoClass, "hkbCharacterSteppedInfo", hkReferencedObjectClass_2, 112, 0, 0, 0, 0, hkbCharacterSteppedInfoClass_Members, 5, 0, 0, 0, 2);
}
}   // namespace ns_init_hkbCharacterSteppedInfoClass

// @f4 0x142b02f90  Havok/behavior/utilities/classes/reflections/hkbVdbCommandsReflection.cpp:1050
namespace ns_init_hkbCharacterSteppedInfoTypeInfo {
extern hkTypeInfo hkbCharacterSteppedInfoTypeInfo;
const void* getVtablehkbCharacterSteppedInfo();
void finishLoadedObjecthkbCharacterSteppedInfo(void* object, int finishing);
void cleanupLoadedObjecthkbCharacterSteppedInfo(void* object);

// src: string ("hkbCharacterSteppedInfo" type info registration)
void InitTypeInfo_hkbCharacterSteppedInfo()
{
    const void* vtable = getVtablehkbCharacterSteppedInfo();
    hkbCharacterSteppedInfoTypeInfo.typeName = "hkbCharacterSteppedInfo";
    hkbCharacterSteppedInfoTypeInfo.scopedName = "!hkbCharacterSteppedInfo";
    hkbCharacterSteppedInfoTypeInfo.finishLoadedObject = finishLoadedObjecthkbCharacterSteppedInfo;
    hkbCharacterSteppedInfoTypeInfo.cleanupLoadedObject = cleanupLoadedObjecthkbCharacterSteppedInfo;
    hkbCharacterSteppedInfoTypeInfo.vtable = vtable;
    hkbCharacterSteppedInfoTypeInfo.size = 0x70;
}
}   // namespace ns_init_hkbCharacterSteppedInfoTypeInfo

// @f4 0x142b02ff0  Havok/behavior/utilities/classes/reflections/hkbVdbCommandsReflection.cpp:1080
namespace ns_init_hkbEventRaisedInfoClass {
extern unsigned char hkbEventRaisedInfoClass_Members[];
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hkbEventRaisedInfoClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkbEventRaisedInfoClass()
{
    hkClass_ctor(hkbEventRaisedInfoClass, "hkbEventRaisedInfo", hkReferencedObjectClass_2, 48, 0, 0, 0, 0, hkbEventRaisedInfoClass_Members, 5, 0, 0, 0, 2);
}
}   // namespace ns_init_hkbEventRaisedInfoClass

// @f4 0x142b03060  Havok/behavior/utilities/classes/reflections/hkbVdbCommandsReflection.cpp:1122
namespace ns_init_hkbEventRaisedInfoTypeInfo {
extern const char* hkbEventRaisedInfoTypeInfo;
extern const char* hkbEventRaisedInfoTypeInfo_m_scopedName;
extern void* hkbEventRaisedInfoTypeInfo_m_finishLoadedObjectFunction;
extern void* hkbEventRaisedInfoTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hkbEventRaisedInfoTypeInfo_m_vtable;
extern unsigned __int64 hkbEventRaisedInfoTypeInfo_m_size;
void* getVtablehkbEventRaisedInfo();
void finishLoadedObjecthkbEventRaisedInfo(void* apObject);
void cleanupLoadedObjecthkbEventRaisedInfo(void* apObject);

void init_hkbEventRaisedInfoTypeInfo()
{
	void* pType = getVtablehkbEventRaisedInfo();
	hkbEventRaisedInfoTypeInfo = "hkbEventRaisedInfo";
	hkbEventRaisedInfoTypeInfo_m_scopedName = "!hkbEventRaisedInfo";
	hkbEventRaisedInfoTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbEventRaisedInfo;
	hkbEventRaisedInfoTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbEventRaisedInfo;
	hkbEventRaisedInfoTypeInfo_m_vtable = pType;
	hkbEventRaisedInfoTypeInfo_m_size = 0x30;
}
}   // namespace ns_init_hkbEventRaisedInfoTypeInfo

// @f4 0x142b030c0  Havok/behavior/utilities/classes/reflections/hkbVdbCommandsReflection.cpp:1149
namespace ns_init_hkbLinkedSymbolInfoClass {
extern unsigned char hkbLinkedSymbolInfoClass_Members[];
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hkbLinkedSymbolInfoClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkbLinkedSymbolInfoClass()
{
    hkClass_ctor(hkbLinkedSymbolInfoClass, "hkbLinkedSymbolInfo", hkReferencedObjectClass_2, 48, 0, 0, 0, 0, hkbLinkedSymbolInfoClass_Members, 2, 0, 0, 0, 0);
}
}   // namespace ns_init_hkbLinkedSymbolInfoClass

// @f4 0x142b03130  Havok/behavior/utilities/classes/reflections/hkbVdbCommandsReflection.cpp:1191
namespace ns_init_hkbLinkedSymbolInfoTypeInfo {
extern const char* hkbLinkedSymbolInfoTypeInfo;
extern const char* hkbLinkedSymbolInfoTypeInfo_m_scopedName;
extern void* hkbLinkedSymbolInfoTypeInfo_m_finishLoadedObjectFunction;
extern void* hkbLinkedSymbolInfoTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hkbLinkedSymbolInfoTypeInfo_m_vtable;
extern unsigned __int64 hkbLinkedSymbolInfoTypeInfo_m_size;
void* getVtablehkbLinkedSymbolInfo();
void finishLoadedObjecthkbLinkedSymbolInfo(void* apObject);
void cleanupLoadedObjecthkbLinkedSymbolInfo(void* apObject);

void init_hkbLinkedSymbolInfoTypeInfo()
{
	void* pType = getVtablehkbLinkedSymbolInfo();
	hkbLinkedSymbolInfoTypeInfo = "hkbLinkedSymbolInfo";
	hkbLinkedSymbolInfoTypeInfo_m_scopedName = "!hkbLinkedSymbolInfo";
	hkbLinkedSymbolInfoTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbLinkedSymbolInfo;
	hkbLinkedSymbolInfoTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbLinkedSymbolInfo;
	hkbLinkedSymbolInfoTypeInfo_m_vtable = pType;
	hkbLinkedSymbolInfoTypeInfo_m_size = 0x30;
}
}   // namespace ns_init_hkbLinkedSymbolInfoTypeInfo

// @f4 0x142b03190  Havok/behavior/utilities/classes/reflections/hkbVdbCommandsReflection.cpp:1219
namespace ns_init_hkbRaiseEventCommandClass {
struct hkClass
{
    void hkClass_ctor(const char* name, const hkClass* parent, int objectSize,
                       const void* interfaces, int numInterfaces, const void* enums, int numEnums,
                       const void* members, int numMembers, const void* defaults,
                       const void* attributes, uint32_t flags, int version);
};

extern hkClass hkbRaiseEventCommandClass;
extern hkClass hkReferencedObjectClass_2;
extern char hkbRaiseEventCommandClass_Members;

void init_hkbRaiseEventCommandClass()
{
    hkbRaiseEventCommandClass.hkClass_ctor("hkbRaiseEventCommand", &hkReferencedObjectClass_2, 0x20,
                                0, 0, 0, 0, &hkbRaiseEventCommandClass_Members, 3, 0, 0, 0, 0);
}
}   // namespace ns_init_hkbRaiseEventCommandClass

// @f4 0x142b03200  Havok/behavior/utilities/classes/reflections/hkbVdbCommandsReflection.cpp:1261
namespace ns_init_hkbRaiseEventCommandTypeInfo {
extern const char* hkbRaiseEventCommandTypeInfo;
extern const char* hkbRaiseEventCommandTypeInfo_m_scopedName;
extern void* hkbRaiseEventCommandTypeInfo_m_finishLoadedObjectFunction;
extern void* hkbRaiseEventCommandTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hkbRaiseEventCommandTypeInfo_m_vtable;
extern unsigned __int64 hkbRaiseEventCommandTypeInfo_m_size;
void* getVtablehkbRaiseEventCommand();
void finishLoadedObjecthkbRaiseEventCommand(void* apObject);
void cleanupLoadedObjecthkbRaiseEventCommand(void* apObject);

void init_hkbRaiseEventCommandTypeInfo()
{
	void* pType = getVtablehkbRaiseEventCommand();
	hkbRaiseEventCommandTypeInfo = "hkbRaiseEventCommand";
	hkbRaiseEventCommandTypeInfo_m_scopedName = "!hkbRaiseEventCommand";
	hkbRaiseEventCommandTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbRaiseEventCommand;
	hkbRaiseEventCommandTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbRaiseEventCommand;
	hkbRaiseEventCommandTypeInfo_m_vtable = pType;
	hkbRaiseEventCommandTypeInfo_m_size = 0x20;
}
}   // namespace ns_init_hkbRaiseEventCommandTypeInfo

// @f4 0x142b03260  Havok/behavior/utilities/classes/reflections/hkbVdbCommandsReflection.cpp:1287
namespace ns_init_hkbRebuildScriptsCommandClass {
extern unsigned char hkbRebuildScriptsCommandClass_Members[];
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hkbRebuildScriptsCommandClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkbRebuildScriptsCommandClass()
{
    hkClass_ctor(hkbRebuildScriptsCommandClass, "hkbRebuildScriptsCommand", hkReferencedObjectClass_2, 24, 0, 0, 0, 0, hkbRebuildScriptsCommandClass_Members, 1, 0, 0, 0, 0);
}
}   // namespace ns_init_hkbRebuildScriptsCommandClass

// @f4 0x142b032d0  Havok/behavior/utilities/classes/reflections/hkbVdbCommandsReflection.cpp:1329
namespace ns_init_hkbRebuildScriptsCommandTypeInfo {
extern const char* hkbRebuildScriptsCommandTypeInfo;
extern const char* hkbRebuildScriptsCommandTypeInfo_m_scopedName;
extern void* hkbRebuildScriptsCommandTypeInfo_m_finishLoadedObjectFunction;
extern void* hkbRebuildScriptsCommandTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hkbRebuildScriptsCommandTypeInfo_m_vtable;
extern unsigned __int64 hkbRebuildScriptsCommandTypeInfo_m_size;
void* getVtablehkbRebuildScriptsCommand();
void finishLoadedObjecthkbRebuildScriptsCommand(void* apObject);
void cleanupLoadedObjecthkbRebuildScriptsCommand(void* apObject);

void init_hkbRebuildScriptsCommandTypeInfo()
{
	void* pType = getVtablehkbRebuildScriptsCommand();
	hkbRebuildScriptsCommandTypeInfo = "hkbRebuildScriptsCommand";
	hkbRebuildScriptsCommandTypeInfo_m_scopedName = "!hkbRebuildScriptsCommand";
	hkbRebuildScriptsCommandTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbRebuildScriptsCommand;
	hkbRebuildScriptsCommandTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbRebuildScriptsCommand;
	hkbRebuildScriptsCommandTypeInfo_m_vtable = pType;
	hkbRebuildScriptsCommandTypeInfo_m_size = 0x18;
}
}   // namespace ns_init_hkbRebuildScriptsCommandTypeInfo

// @f4 0x142b03330  Havok/behavior/utilities/classes/reflections/hkbVdbCommandsReflection.cpp:1361
namespace ns_init_hkbSetBehaviorCommandClass {
extern unsigned char hkbSetBehaviorCommandClass_Members[];
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hkbSetBehaviorCommandClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkbSetBehaviorCommandClass()
{
    hkClass_ctor(hkbSetBehaviorCommandClass, "hkbSetBehaviorCommand", hkReferencedObjectClass_2, 72, 0, 0, 0, 0, hkbSetBehaviorCommandClass_Members, 7, 0, 0, 0, 1);
}
}   // namespace ns_init_hkbSetBehaviorCommandClass

// @f4 0x142b033a0  Havok/behavior/utilities/classes/reflections/hkbVdbCommandsReflection.cpp:1403
namespace ns_init_hkbSetBehaviorCommandTypeInfo {
extern const char* hkbSetBehaviorCommandTypeInfo;
extern const char* hkbSetBehaviorCommandTypeInfo_m_scopedName;
extern void* hkbSetBehaviorCommandTypeInfo_m_finishLoadedObjectFunction;
extern void* hkbSetBehaviorCommandTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hkbSetBehaviorCommandTypeInfo_m_vtable;
extern unsigned __int64 hkbSetBehaviorCommandTypeInfo_m_size;
void* getVtablehkbSetBehaviorCommand();
void finishLoadedObjecthkbSetBehaviorCommand(void* apObject);
void cleanupLoadedObjecthkbSetBehaviorCommand(void* apObject);

void init_hkbSetBehaviorCommandTypeInfo()
{
	void* pType = getVtablehkbSetBehaviorCommand();
	hkbSetBehaviorCommandTypeInfo = "hkbSetBehaviorCommand";
	hkbSetBehaviorCommandTypeInfo_m_scopedName = "!hkbSetBehaviorCommand";
	hkbSetBehaviorCommandTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbSetBehaviorCommand;
	hkbSetBehaviorCommandTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbSetBehaviorCommand;
	hkbSetBehaviorCommandTypeInfo_m_vtable = pType;
	hkbSetBehaviorCommandTypeInfo_m_size = 0x48;
}
}   // namespace ns_init_hkbSetBehaviorCommandTypeInfo

// @f4 0x142b03400  Havok/behavior/utilities/classes/reflections/hkbVdbCommandsReflection.cpp:1431
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;
struct hkClassInterface;

extern hkClass hkbSetLocalTimeOfClipGeneratorCommandClass;
extern const hkClass hkReferencedObjectClass_2;
extern const hkClassMember hkbSetLocalTimeOfClipGeneratorCommandClass_Members[];

hkClass* hkClass_ctor(hkClass* type, const char* name, const hkClass* parent, int32_t objectSize,
                      const hkClassInterface* interfaces, int32_t interfaceCount,
                      const hkClassEnum* enums, int32_t enumCount,
                      const hkClassMember* members, int32_t memberCount,
                      const void* defaults, const hkCustomAttributes* attributes,
                      uint32_t flags, int32_t version);

void init_hkbSetLocalTimeOfClipGeneratorCommandClass()
{
    hkClass_ctor(&hkbSetLocalTimeOfClipGeneratorCommandClass, "hkbSetLocalTimeOfClipGeneratorCommand", &hkReferencedObjectClass_2, 0x20,
                  0, 0, 0, 0, hkbSetLocalTimeOfClipGeneratorCommandClass_Members, 3, 0, 0, 0, 0);
}

// @f4 0x142b03470  Havok/behavior/utilities/classes/reflections/hkbVdbCommandsReflection.cpp:1473
namespace ns_init_hkbSetLocalTimeOfClipGeneratorCommandTypeInfo {
extern const char* hkbSetLocalTimeOfClipGeneratorCommandTypeInfo;
extern const char* hkbSetLocalTimeOfClipGeneratorCommandTypeInfo_m_scopedName;
extern void* hkbSetLocalTimeOfClipGeneratorCommandTypeInfo_m_finishLoadedObjectFunction;
extern void* hkbSetLocalTimeOfClipGeneratorCommandTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hkbSetLocalTimeOfClipGeneratorCommandTypeInfo_m_vtable;
extern unsigned __int64 hkbSetLocalTimeOfClipGeneratorCommandTypeInfo_m_size;
void* getVtablehkbSetLocalTimeOfClipGeneratorCommand();
void finishLoadedObjecthkbSetLocalTimeOfClipGeneratorCommand(void* apObject);
void cleanupLoadedObjecthkbSetLocalTimeOfClipGeneratorCommand(void* apObject);

void init_hkbSetLocalTimeOfClipGeneratorCommandTypeInfo()
{
	void* pType = getVtablehkbSetLocalTimeOfClipGeneratorCommand();
	hkbSetLocalTimeOfClipGeneratorCommandTypeInfo = "hkbSetLocalTimeOfClipGeneratorCommand";
	hkbSetLocalTimeOfClipGeneratorCommandTypeInfo_m_scopedName = "!hkbSetLocalTimeOfClipGeneratorCommand";
	hkbSetLocalTimeOfClipGeneratorCommandTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbSetLocalTimeOfClipGeneratorCommand;
	hkbSetLocalTimeOfClipGeneratorCommandTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbSetLocalTimeOfClipGeneratorCommand;
	hkbSetLocalTimeOfClipGeneratorCommandTypeInfo_m_vtable = pType;
	hkbSetLocalTimeOfClipGeneratorCommandTypeInfo_m_size = 0x20;
}
}   // namespace ns_init_hkbSetLocalTimeOfClipGeneratorCommandTypeInfo

// @f4 0x142b034d0  Havok/behavior/utilities/classes/reflections/hkbVdbCommandsReflection.cpp:1503
namespace ns_init_hkbSetNodePropertyCommandClass {
extern unsigned char hkbSetNodePropertyCommandClass_Members[];
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hkbSetNodePropertyCommandClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkbSetNodePropertyCommandClass()
{
    hkClass_ctor(hkbSetNodePropertyCommandClass, "hkbSetNodePropertyCommand", hkReferencedObjectClass_2, 48, 0, 0, 0, 0, hkbSetNodePropertyCommandClass_Members, 5, 0, 0, 0, 1);
}
}   // namespace ns_init_hkbSetNodePropertyCommandClass

// @f4 0x142b03540  Havok/behavior/utilities/classes/reflections/hkbVdbCommandsReflection.cpp:1545
namespace ns_init_hkbSetNodePropertyCommandTypeInfo {
extern const char* hkbSetNodePropertyCommandTypeInfo;
extern const char* hkbSetNodePropertyCommandTypeInfo_m_scopedName;
extern void* hkbSetNodePropertyCommandTypeInfo_m_finishLoadedObjectFunction;
extern void* hkbSetNodePropertyCommandTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hkbSetNodePropertyCommandTypeInfo_m_vtable;
extern unsigned __int64 hkbSetNodePropertyCommandTypeInfo_m_size;
void* getVtablehkbSetNodePropertyCommand();
void finishLoadedObjecthkbSetNodePropertyCommand(void* apObject);
void cleanupLoadedObjecthkbSetNodePropertyCommand(void* apObject);

void init_hkbSetNodePropertyCommandTypeInfo()
{
	void* pType = getVtablehkbSetNodePropertyCommand();
	hkbSetNodePropertyCommandTypeInfo = "hkbSetNodePropertyCommand";
	hkbSetNodePropertyCommandTypeInfo_m_scopedName = "!hkbSetNodePropertyCommand";
	hkbSetNodePropertyCommandTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbSetNodePropertyCommand;
	hkbSetNodePropertyCommandTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbSetNodePropertyCommand;
	hkbSetNodePropertyCommandTypeInfo_m_vtable = pType;
	hkbSetNodePropertyCommandTypeInfo_m_size = 0x30;
}
}   // namespace ns_init_hkbSetNodePropertyCommandTypeInfo

// @f4 0x142b035a0  Havok/behavior/utilities/classes/reflections/hkbVdbCommandsReflection.cpp:1571
namespace ns_init_hkbSetSelectedCharacterCommandClass {
class hkClass;
class hkClassMember;

extern hkClass hkbSetSelectedCharacterCommandClass;                 // hkbSetSelectedCharacterCommand's class
extern hkClass hkReferencedObjectClass_2;                 // its parent class
extern const hkClassMember hkbSetSelectedCharacterCommandClass_Members[];   // its declared members
// hkClass constructor
void hkClass_ctor(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass** implementedInterfaces, int numImplementedInterfaces, const void* declaredEnums,
                   int numDeclaredEnums, const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const void* attributes, uint32_t flags, uint32_t describedVersion);

// src: STRING "hkbSetSelectedCharacterCommand" (dynamic initializer of the class's reflection data)
void InitHkbSetSelectedCharacterCommandClass()
{
    hkClass_ctor(&hkbSetSelectedCharacterCommandClass, "hkbSetSelectedCharacterCommand", &hkReferencedObjectClass_2, 0x18, nullptr, 0, nullptr, 0,
                  hkbSetSelectedCharacterCommandClass_Members, 1, nullptr, nullptr, 0, 0);
}
}   // namespace ns_init_hkbSetSelectedCharacterCommandClass

// @f4 0x142b03610  Havok/behavior/utilities/classes/reflections/hkbVdbCommandsReflection.cpp:1613
namespace ns_init_hkbSetSelectedCharacterCommandTypeInfo {
extern const char* hkbSetSelectedCharacterCommandTypeInfo;
extern const char* hkbSetSelectedCharacterCommandTypeInfo_m_scopedName;
extern void* hkbSetSelectedCharacterCommandTypeInfo_m_finishLoadedObjectFunction;
extern void* hkbSetSelectedCharacterCommandTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hkbSetSelectedCharacterCommandTypeInfo_m_vtable;
extern unsigned __int64 hkbSetSelectedCharacterCommandTypeInfo_m_size;
void* getVtablehkbSetSelectedCharacterCommand();
void finishLoadedObjecthkbSetSelectedCharacterCommand(void* apObject);
void cleanupLoadedObjecthkbSetSelectedCharacterCommand(void* apObject);

void init_hkbSetSelectedCharacterCommandTypeInfo()
{
	void* pType = getVtablehkbSetSelectedCharacterCommand();
	hkbSetSelectedCharacterCommandTypeInfo = "hkbSetSelectedCharacterCommand";
	hkbSetSelectedCharacterCommandTypeInfo_m_scopedName = "!hkbSetSelectedCharacterCommand";
	hkbSetSelectedCharacterCommandTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbSetSelectedCharacterCommand;
	hkbSetSelectedCharacterCommandTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbSetSelectedCharacterCommand;
	hkbSetSelectedCharacterCommandTypeInfo_m_vtable = pType;
	hkbSetSelectedCharacterCommandTypeInfo_m_size = 0x18;
}
}   // namespace ns_init_hkbSetSelectedCharacterCommandTypeInfo

// @f4 0x142b03670  Havok/behavior/utilities/classes/reflections/hkbVdbCommandsReflection.cpp:1644
namespace ns_init_hkbSetWordVariableCommandClass {
extern unsigned char hkbSetWordVariableCommandClass_Members[];
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hkbSetWordVariableCommandClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkbSetWordVariableCommandClass()
{
    hkClass_ctor(hkbSetWordVariableCommandClass, "hkbSetWordVariableCommand", hkReferencedObjectClass_2, 80, 0, 0, 0, 0, hkbSetWordVariableCommandClass_Members, 6, 0, 0, 0, 0);
}
}   // namespace ns_init_hkbSetWordVariableCommandClass

// @f4 0x142b036e0  Havok/behavior/utilities/classes/reflections/hkbVdbCommandsReflection.cpp:1626
extern void* hkbVariableInfoVariableTypeEnum;
extern void* hkbSetWordVariableCommandClass_Members_4_m_enum;

void* init_hkbSetWordVariableCommandClass_Members()
{
    hkbSetWordVariableCommandClass_Members_4_m_enum = hkbVariableInfoVariableTypeEnum;
    return hkbVariableInfoVariableTypeEnum;
}

// @f4 0x142b036f0  Havok/behavior/utilities/classes/reflections/hkbVdbCommandsReflection.cpp:1686
namespace ns_init_hkbSetWordVariableCommandTypeInfo {
extern const void* hkbSetWordVariableCommandTypeInfo;
extern const void* hkbSetWordVariableCommandTypeInfo_m_scopedName;
extern void (*hkbSetWordVariableCommandTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hkbSetWordVariableCommandTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* hkbSetWordVariableCommandTypeInfo_m_vtable;
extern unsigned __int64 hkbSetWordVariableCommandTypeInfo_m_size;
extern char str_hkbSetWordVariableCommand[];
extern char str_hkbSetWordVariableCommand_2[];
void* getVtablehkbSetWordVariableCommand();
void finishLoadedObjecthkbSetWordVariableCommand();
void cleanupLoadedObjecthkbSetWordVariableCommand();

void init_hkbSetWordVariableCommandTypeInfo()
{
	void* pResult = getVtablehkbSetWordVariableCommand();
	hkbSetWordVariableCommandTypeInfo = str_hkbSetWordVariableCommand;
	hkbSetWordVariableCommandTypeInfo_m_scopedName = str_hkbSetWordVariableCommand_2;
	hkbSetWordVariableCommandTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbSetWordVariableCommand;
	hkbSetWordVariableCommandTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbSetWordVariableCommand;
	hkbSetWordVariableCommandTypeInfo_m_vtable = pResult;
	hkbSetWordVariableCommandTypeInfo_m_size = 0x50;
}
}   // namespace ns_init_hkbSetWordVariableCommandTypeInfo

// @f4 0x142b03750  Havok/behavior/utilities/classes/reflections/hkbVdbCommandsReflection.cpp:1729
namespace ns_init_hkbSimulationControlCommandClass {
extern unsigned char hkbSimulationControlCommandEnums[];
extern unsigned char hkbSimulationControlCommandClass_Members[];
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hkbSimulationControlCommandClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkbSimulationControlCommandClass()
{
    hkClass_ctor(hkbSimulationControlCommandClass, "hkbSimulationControlCommand", hkReferencedObjectClass_2, 24, 0, 0, hkbSimulationControlCommandEnums, 1, hkbSimulationControlCommandClass_Members, 1, 0, 0, 0, 0);
}
}   // namespace ns_init_hkbSimulationControlCommandClass

// @f4 0x142b037c0  Havok/behavior/utilities/classes/reflections/hkbVdbCommandsReflection.cpp:1712
extern void* hkbSimulationControlCommandSimulationControlCommandEnum;
extern void* hkbSimulationControlCommandClass_Members_0_m_enum;

void* init_hkbSimulationControlCommandClass_Members()
{
    hkbSimulationControlCommandClass_Members_0_m_enum = hkbSimulationControlCommandSimulationControlCommandEnum;
    return hkbSimulationControlCommandSimulationControlCommandEnum;
}

// @f4 0x142b037d0  Havok/behavior/utilities/classes/reflections/hkbVdbCommandsReflection.cpp:1771
namespace ns_init_hkbSimulationControlCommandTypeInfo {
void finishLoadedObjecthkbSimulationControlCommand(void* object);
void cleanupLoadedObjecthkbSimulationControlCommand(void* object);
void* getVtablehkbSimulationControlCommand();

struct TypeInfo
{
    const char* name;                     // 0x00
    const char* scopedName;               // 0x08
    void (*finishLoaded)(void* object);   // 0x10
    void (*cleanupLoaded)(void* object);  // 0x18
    void* classInfo;                      // 0x20
    uint64_t size;                        // 0x28
};

extern TypeInfo hkbSimulationControlCommandTypeInfo;

// Registers the Havok type info for hkbSimulationControlCommand (src: STRING "hkbSimulationControlCommand").
void init_hkbSimulationControlCommandTypeInfo()
{
    void* classInfo = getVtablehkbSimulationControlCommand();
    hkbSimulationControlCommandTypeInfo.name = "hkbSimulationControlCommand";
    hkbSimulationControlCommandTypeInfo.scopedName = "!hkbSimulationControlCommand";
    hkbSimulationControlCommandTypeInfo.finishLoaded = finishLoadedObjecthkbSimulationControlCommand;
    hkbSimulationControlCommandTypeInfo.cleanupLoaded = cleanupLoadedObjecthkbSimulationControlCommand;
    hkbSimulationControlCommandTypeInfo.classInfo = classInfo;
    hkbSimulationControlCommandTypeInfo.size = 0x18;
}
}   // namespace ns_init_hkbSimulationControlCommandTypeInfo

// @f4 0x142b03830  Havok/behavior/utilities/classes/reflections/hkbVdbCommandsReflection.cpp:1797
namespace ns_init_hkbSimulationStateInfoClass {
extern unsigned char hkbSimulationStateInfoClass_Members[];
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hkbSimulationStateInfoClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkbSimulationStateInfoClass()
{
    hkClass_ctor(hkbSimulationStateInfoClass, "hkbSimulationStateInfo", hkReferencedObjectClass_2, 24, 0, 0, 0, 0, hkbSimulationStateInfoClass_Members, 1, 0, 0, 0, 0);
}
}   // namespace ns_init_hkbSimulationStateInfoClass

// @f4 0x142b038a0  Havok/behavior/utilities/classes/reflections/hkbVdbCommandsReflection.cpp:1780
extern void* hkbWorldEnumsSimulationStateEnum;
extern void* hkbSimulationStateInfoClass_Members_0_m_enum;

void* init_hkbSimulationStateInfoClass_Members()
{
    hkbSimulationStateInfoClass_Members_0_m_enum = hkbWorldEnumsSimulationStateEnum;
    return hkbWorldEnumsSimulationStateEnum;
}

// @f4 0x142b038b0  Havok/behavior/utilities/classes/reflections/hkbVdbCommandsReflection.cpp:1839
namespace ns_init_hkbSimulationStateInfoTypeInfo {
// src: Havok 2014.1.0 SDK (hkTypeInfo)
struct hkTypeInfo {
    const char* m_typeName;
    const char* m_scopedName;
    void (*m_finishLoadedObjectFunction)(void*, int);
    void (*m_cleanupLoadedObjectFunction)(void*);
    const void* m_vtable;
    uint64_t m_size;
};

extern hkTypeInfo hkbSimulationStateInfoTypeInfo;

void finishLoadedObjecthkbSimulationStateInfo(void* object, int finishing);
void cleanupLoadedObjecthkbSimulationStateInfo(void* object);
const void* getVtablehkbSimulationStateInfo();

// Fills in the type information record for hkbSimulationStateInfo at start-up.
void init_hkbSimulationStateInfoTypeInfo()
{
    const void* vtable = getVtablehkbSimulationStateInfo();
    hkbSimulationStateInfoTypeInfo.m_typeName = "hkbSimulationStateInfo";
    hkbSimulationStateInfoTypeInfo.m_scopedName = "!hkbSimulationStateInfo";
    hkbSimulationStateInfoTypeInfo.m_finishLoadedObjectFunction = finishLoadedObjecthkbSimulationStateInfo;
    hkbSimulationStateInfoTypeInfo.m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbSimulationStateInfo;
    hkbSimulationStateInfoTypeInfo.m_vtable = vtable;
    hkbSimulationStateInfoTypeInfo.m_size = 0x18;
}
}   // namespace ns_init_hkbSimulationStateInfoTypeInfo

// @f4 0x142b03910  Havok/behavior/utilities/classes/reflections/hkbVdbCommandsReflection.cpp:1880
namespace ns_init_hkbToolNodeTypeClass {
extern char hkbToolNodeTypeEnums[];
extern char hkbToolNodeTypeClass[];
void hkClass_ctor(void* klass, const char* name, void* parent, int size, void* interfaces, int numInterfaces, void* enums, int numEnums, void* members, int numMembers, void* defaults, void* attributes, uint32_t flags, uint32_t version);

// Registers the reflection class hkbToolNodeType (hkClass_ctor).
void init_hkbToolNodeTypeClass()
{
    hkClass_ctor(hkbToolNodeTypeClass, "hkbToolNodeType", 0, 1, 0, 0, hkbToolNodeTypeEnums, 1, 0, 0, 0, 0, 0, 0);
}
}   // namespace ns_init_hkbToolNodeTypeClass
