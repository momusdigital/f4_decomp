// Functions of game/interface/menus/VATSMenu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include <cstring>
#include "BSTArray.h"
#include "BSHandleRefObject.h"
#include "NiPointer.h"
#include <intrin.h>
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "Setting.h"

// @f4 0x142a8c5b0  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_VATSMenu {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_VATSMenu();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_VATSMenu() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_VATSMenu);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_VATSMenu

// @f4 0x142a8c5e0  bsmain/bspointerhandlemanager.h:614
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_VATSMenu()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142a8c5f0  bscore/bstsingleton.h:138
extern float Scaleform_Render_Matrix3x4_float_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Scaleform_Render_Matrix3x4_float_Identity[row][col] = 0.0f;
    Scaleform_Render_Matrix3x4_float_Identity[0][0] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity[1][1] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity[2][2] = 1.0f;
}

// @f4 0x142a8c640  bsresource/bsresourcestreamer.h:162
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_VATSMenu();

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_VATSMenu()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_VATSMenu);
}

// @f4 0x142a8c650  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_VATSMenu {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_VATSMenu();

void init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_VATSMenu()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_VATSMenu);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_VATSMenu

// @f4 0x142a8c660  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_VATSMenu {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_VATSMenu();

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_VATSMenu()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_VATSMenu);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_VATSMenu

// @f4 0x142a8c670  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_VATSMenu {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_VATSMenu();

void init_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_VATSMenu()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_VATSMenu);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_VATSMenu

// @f4 0x142a8c680  bsresource/bsresourcestreamer.h:162
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_VATSMenu();

void init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_VATSMenu()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_VATSMenu);
}

// @f4 0x142a8c690  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_VATSMenu {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_VATSMenu();

void init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_VATSMenu()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_VATSMenu);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_VATSMenu

// @f4 0x142a8c6a0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_VATSMenu {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_VATSMenu();

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_VATSMenu()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_VATSMenu);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_VATSMenu

// @f4 0x142a8c6b0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_VATSMenu {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_VATSMenu();

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_VATSMenu()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_VATSMenu);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_VATSMenu

// @f4 0x142a8c6c0  bsmain/BSAttachTechniques.h:86
void atexit_atonexit(void (*)());
void atexit_BSAttachTechniques_AttachTechniqueM_VATSMenu();

void init_BSAttachTechniques_AttachTechniqueM_VATSMenu()
{
    atexit_atonexit(atexit_BSAttachTechniques_AttachTechniqueM_VATSMenu);
}

// @f4 0x142a8c6d0  bscore/bscoremath.h:47
namespace ns_init_DEG_15_VATSMenu {
extern float DEG_1_VATSMenu;
extern float DEG_15_VATSMenu;

// Derives one global setting from another at startup.
void init_DEG_15_VATSMenu()
{
    DEG_15_VATSMenu = DEG_1_VATSMenu * 15.0f;
}
}   // namespace ns_init_DEG_15_VATSMenu

// @f4 0x142a8c6f0  bscore/bscoremath.h:44
namespace ns_init_DEG_1_VATSMenu {
extern float DEG_TO_RAD_VATSMenu;
extern float DEG_1_VATSMenu;

void init_DEG_1_VATSMenu()
{
    DEG_1_VATSMenu = DEG_TO_RAD_VATSMenu;
}
}   // namespace ns_init_DEG_1_VATSMenu

// @f4 0x142a8c710  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_VATSMenu[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_VATSMenu()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_VATSMenu, 0);
}

// @f4 0x142a8c720  game/interface/menus/VATSMenu.cpp:329
extern unsigned char VATSMenuPrivate_PotentialTargets[];
extern unsigned char VATSMenuPrivate_PotentialTargets_iSize[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_VATSMenuPrivate_PotentialTargets();

void init_VATSMenuPrivate_PotentialTargets()
{
    BSTArrayHeapAllocator_ctor(VATSMenuPrivate_PotentialTargets);
    BSTArrayBase_ctor(VATSMenuPrivate_PotentialTargets_iSize);
    atexit_atonexit(atexit_VATSMenuPrivate_PotentialTargets);
}

// @f4 0x142a8c750  game/interface/menus/VATSMenu.cpp:236
extern unsigned char VATSMenuPrivate_VATSMenuName[];
extern void* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
extern unsigned char BSTSingletonSDMOpStaticBuffer_UI_QBuffer_cBuffer[];

void VATSMenuPrivate_StaticUpdate();
void TMenuFactory_VATSMenu_VATSMenuPrivate_VATSMenuName_CreateMenu();
void* UI_ctor(void*);
void UI_RegisterMenu(void*, void*, void (*)(), void (*)());

void init_VATSMenuPrivate_VATSMenuFactory()
{
    if (BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer == 0) {
        BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer = UI_ctor(BSTSingletonSDMOpStaticBuffer_UI_QBuffer_cBuffer);
    }
    UI_RegisterMenu(BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer, VATSMenuPrivate_VATSMenuName, TMenuFactory_VATSMenu_VATSMenuPrivate_VATSMenuName_CreateMenu, VATSMenuPrivate_StaticUpdate);
}

// @f4 0x142a8c7a0  game/interface/menus/VATSMenu.cpp:121
namespace ns_init_bVATSMovementEvents {


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting bVATSMovementEvents;   // INISetting "bVATSMovementEvents:VATS"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_bVATSMovementEvents();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bVATSMovementEvents:VATS": registers it with the INISettingCollection.
// src: STRING "bVATSMovementEvents:VATS" (the key of the setting at bVATSMovementEvents)
void InitINISetting_bVATSMovementEvents_VATS()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&bVATSMovementEvents);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_bVATSMovementEvents);
}
}   // namespace ns_init_bVATSMovementEvents

// @f4 0x142a8c800  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_VATSMenu {
extern float fHk2BSScaleSC_VATSMenu;
extern float fBS2HkScaleSC_VATSMenu;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_VATSMenu()
{
    fBS2HkScaleSC_VATSMenu = 1.0f / fHk2BSScaleSC_VATSMenu;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_VATSMenu

// @f4 0x142a8c820  bspathfinding/MovementDefines.h:247
extern float DEG_15_VATSMenu;
extern float fMaxAngleToConsiderForwardC_VATSMenu;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_VATSMenu()
{
    fMaxAngleToConsiderForwardC_VATSMenu = DEG_15_VATSMenu;
}

// @f4 0x142a8c840  bsanimation/AnimationSpeedInformation.h:148
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_VATSMenu {
extern float DEG_15_VATSMenu;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_VATSMenu;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_VATSMenu()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_VATSMenu = DEG_15_VATSMenu;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_VATSMenu

// @f4 0x142a8c860  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_VATSMenu {
extern float DEG_1_VATSMenu;
extern float fSmallAngleS_VATSMenu;

void init_Movement_Constants_fSmallAngleS_VATSMenu()
{
    fSmallAngleS_VATSMenu = DEG_1_VATSMenu;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_VATSMenu

// @f4 0x142a8c880  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_VATSMenu {
extern float DEG_1_VATSMenu;
extern float fSmallAngleSpeedS_VATSMenu;

void init_Movement_Constants_fSmallAngleSpeedS_VATSMenu()
{
    fSmallAngleSpeedS_VATSMenu = DEG_1_VATSMenu;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_VATSMenu

// @f4 0x142a8d3c0  bshavok/bhkconvert.h:61
extern float fBS2HkScaleSC_VATSMenu;
extern float vBS2HkScaleSC_VATSMenu;
extern float vBS2HkScaleSC_m128_f32_1_VATSMenu;
extern float vBS2HkScaleSC_m128_f32_2_VATSMenu;

// Fills three global settings from one at startup.
void init_bhkConvert_vBS2HkScaleSC_VATSMenu()
{
    vBS2HkScaleSC_VATSMenu = fBS2HkScaleSC_VATSMenu;
    vBS2HkScaleSC_m128_f32_1_VATSMenu = fBS2HkScaleSC_VATSMenu;
    vBS2HkScaleSC_m128_f32_2_VATSMenu = fBS2HkScaleSC_VATSMenu;
}

// @f4 0x142a8d3f0  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_VATSMenu {
extern float fHk2BSScaleSC_VATSMenu;
extern float vHk2BSScaleSC_VATSMenu;
extern float vHk2BSScaleSC_m128_f32_1_VATSMenu;
extern float vHk2BSScaleSC_m128_f32_2_VATSMenu;

// Fills three global settings from one at startup.
void init_bhkConvert_vHk2BSScaleSC_VATSMenu()
{
    vHk2BSScaleSC_VATSMenu = fHk2BSScaleSC_VATSMenu;
    vHk2BSScaleSC_m128_f32_1_VATSMenu = fHk2BSScaleSC_VATSMenu;
    vHk2BSScaleSC_m128_f32_2_VATSMenu = fHk2BSScaleSC_VATSMenu;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_VATSMenu

// @f4 0x142bd11c0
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

// @f4 0x142bd1220
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_VATSMenu {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_VATSMenu()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_VATSMenu

// @f4 0x142bd1230
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_VATSMenu()
{
}

// @f4 0x142bd1240
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_VATSMenu {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_VATSMenu()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_VATSMenu

// @f4 0x142bd1250
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_VATSMenu {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_VATSMenu()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_VATSMenu

// @f4 0x142bd1260
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_VATSMenu {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_VATSMenu()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_VATSMenu

// @f4 0x142bd1270
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_VATSMenu()
{
}

// @f4 0x142bd1280
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_VATSMenu {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_VATSMenu()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_VATSMenu

// @f4 0x142bd1290
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_VATSMenu {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_VATSMenu()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_VATSMenu

// @f4 0x142bd12a0
namespace ns_atexit_UserEvents_QApplyCritical_ApplyCriticalStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char UserEvents_QApplyCritical_ApplyCriticalStr;
void BSFixedString_dtor(void *object);

void atexit_UserEvents_QApplyCritical_ApplyCriticalStr() { BSFixedString_dtor(&UserEvents_QApplyCritical_ApplyCriticalStr); }
}   // namespace ns_atexit_UserEvents_QApplyCritical_ApplyCriticalStr

// @f4 0x142bd12b0
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char AttachTechniqueM_at_8_VATSMenu;
void BSTScatterTableBase_dtor_BSAttachTechniques(void *object);

void atexit_BSAttachTechniques_AttachTechniqueM_VATSMenu() { BSTScatterTableBase_dtor_BSAttachTechniques(&AttachTechniqueM_at_8_VATSMenu); }

// @f4 0x142bd12c0
namespace ns_atexit_UserEvents_QChangePart_ChangePartStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char UserEvents_QChangePart_ChangePartStr;
void BSFixedString_dtor(void *object);

void atexit_UserEvents_QChangePart_ChangePartStr() { BSFixedString_dtor(&UserEvents_QChangePart_ChangePartStr); }
}   // namespace ns_atexit_UserEvents_QChangePart_ChangePartStr

// @f4 0x142bd12d0
namespace ns_atexit_UserEvents_QClick_ClickStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char UserEvents_QClick_ClickStr;
void BSFixedString_dtor(void *object);

void atexit_UserEvents_QClick_ClickStr() { BSFixedString_dtor(&UserEvents_QClick_ClickStr); }
}   // namespace ns_atexit_UserEvents_QClick_ClickStr

// @f4 0x142bd12e0
namespace ns_atexit_UserEvents_QCursor_CursorStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char UserEvents_QCursor_CursorStr;
void BSFixedString_dtor(void *object);

void atexit_UserEvents_QCursor_CursorStr() { BSFixedString_dtor(&UserEvents_QCursor_CursorStr); }
}   // namespace ns_atexit_UserEvents_QCursor_CursorStr

// @f4 0x142bd12f0
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char UserEvents_QNextPart_NextPartStr;
void BSFixedString_dtor(void *object);

void atexit_UserEvents_QNextPart_NextPartStr() { BSFixedString_dtor(&UserEvents_QNextPart_NextPartStr); }

// @f4 0x142bd1300
namespace ns_atexit_UserEvents_QNextTarget_NextTargetStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char UserEvents_QNextTarget_NextTargetStr;
void BSFixedString_dtor(void *object);

void atexit_UserEvents_QNextTarget_NextTargetStr() { BSFixedString_dtor(&UserEvents_QNextTarget_NextTargetStr); }
}   // namespace ns_atexit_UserEvents_QNextTarget_NextTargetStr

// @f4 0x142bd1310
namespace ns_atexit_UserEvents_QPick_PickStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char UserEvents_QPick_PickStr;
void BSFixedString_dtor(void *object);

void atexit_UserEvents_QPick_PickStr() { BSFixedString_dtor(&UserEvents_QPick_PickStr); }
}   // namespace ns_atexit_UserEvents_QPick_PickStr

// @f4 0x142bd1320
namespace ns_atexit_VATSMenuPrivate_PotentialTargets {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

struct Object2
{
    Object3* m0; // +0x0
};

struct Object3
{
    int m0; // +0x0
};


extern Object* VATSMenuPrivate_PotentialTargets;
extern int MemoryManager_Instance_uiinitFence;
extern int VATSMenuPrivate_PotentialTargets_iSize;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* VatsEffectTarget_dtor(void*);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSTArrayBase_dtor(void*);
void* BSTArrayHeapAllocator_Deallocate(void*);
void BSTArrayHeapAllocator_dtor(void*);

void atexit_VATSMenuPrivate_PotentialTargets()
{
    Object2* value11 = (Object2*)VATSMenuPrivate_PotentialTargets;
    if (VATSMenuPrivate_PotentialTargets != 0)
    {
        Object2* value9 = (Object2*)VATSMenuPrivate_PotentialTargets;
        if (VATSMenuPrivate_PotentialTargets_iSize != 0)
        {
            int value = VATSMenuPrivate_PotentialTargets_iSize;
            Object2* cur = (Object2*)&VATSMenuPrivate_PotentialTargets->m10;
            unsigned __int64 cur2 = (unsigned int)value;
            void* value8;
            do
            {
                value8 = cur->m0;
                if (cur->m0 != 0)
                {
                    void* value4 = cur->m0;
                    if (_InterlockedDecrement((long*)&cur->m0->m0) == 0)
                    {
                        VatsEffectTarget_dtor(value4);
                        if (MemoryManager_Instance_uiinitFence != 2)
                        {
                            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                        }
                        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, value4, 0);
                    }
                    value8 = value4;
                }
                cur = (Object2*)((uint8_t*)cur + 0x20);
                cur2 = cur2 - 1;
            } while ((cur2) != 0);
            value9 = cur;
        }
        BSTArrayHeapAllocator_Deallocate(&VATSMenuPrivate_PotentialTargets);
        VATSMenuPrivate_PotentialTargets_iSize = 0;
        value11 = value9;
    }
    BSTArrayBase_dtor(&VATSMenuPrivate_PotentialTargets_iSize);
    BSTArrayHeapAllocator_dtor(&VATSMenuPrivate_PotentialTargets);
}
}   // namespace ns_atexit_VATSMenuPrivate_PotentialTargets

// @f4 0x142bd13e0
namespace ns_atexit_UserEvents_QPrevPart_PrevPartStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char UserEvents_QPrevPart_PrevPartStr;
void BSFixedString_dtor(void *object);

void atexit_UserEvents_QPrevPart_PrevPartStr() { BSFixedString_dtor(&UserEvents_QPrevPart_PrevPartStr); }
}   // namespace ns_atexit_UserEvents_QPrevPart_PrevPartStr

// @f4 0x142bd13f0
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char UserEvents_QPrevTarget_PrevTargetStr;
void BSFixedString_dtor(void *object);

void atexit_UserEvents_QPrevTarget_PrevTargetStr() { BSFixedString_dtor(&UserEvents_QPrevTarget_PrevTargetStr); }

// @f4 0x142bd1400
namespace ns_atexit_bVATSMovementEvents {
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

// The INI setting "bVATSMovementEvents:VATS".
extern SettingT<INISettingCollection> bVATSMovementEvents;

// Exit-time destructor of the INI setting "bVATSMovementEvents:VATS".  src: STRING "bVATSMovementEvents:VATS" (the setting's key)
void DestroyINISetting_bVATSMovementEvents_VATS()
{
    bVATSMovementEvents.~SettingT();
}
}   // namespace ns_atexit_bVATSMovementEvents

// @f4 0x142bd1480
namespace ns_atexit_fVATSAPCostWeaponThrown {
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

// The game setting "fVATSAPCostWeaponThrown".
extern SettingT<GameSettingCollection> fVATSAPCostWeaponThrown;

// Exit-time destructor of the game setting "fVATSAPCostWeaponThrown".  src: STRING "fVATSAPCostWeaponThrown" (the setting's key)
void DestroyGameSetting_fVATSAPCostWeaponThrown()
{
    fVATSAPCostWeaponThrown.~SettingT();
}
}   // namespace ns_atexit_fVATSAPCostWeaponThrown
