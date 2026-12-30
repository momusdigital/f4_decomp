// Functions of game/interface/menus/VertibirdMenu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstring>
#include "BSTArray.h"
#include "BSHandleRefObject.h"
#include "NiPointer.h"
#include <intrin.h>
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"

// @f4 0x142a8d420  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_VertibirdMenu {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_VertibirdMenu();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_VertibirdMenu() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_VertibirdMenu);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_VertibirdMenu

// @f4 0x142a8d450  bsmain/bspointerhandlemanager.h:614
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_VertibirdMenu()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142a8d460  bscore/bstsingleton.h:138
struct FloatPair
{
    float first;
    float second;
};

extern FloatPair Scaleform_Render_Matrix3x4_float_Identity, Scaleform_Render_Matrix3x4_float_Identity_M_0_2, Scaleform_Render_Matrix3x4_float_Identity_M_1_0;
extern FloatPair Scaleform_Render_Matrix3x4_float_Identity_M_1_2, Scaleform_Render_Matrix3x4_float_Identity_M_2_0, Scaleform_Render_Matrix3x4_float_Identity_M_2_2;

void init_Scaleform_Render_Matrix3x4_float_Identity_VertibirdMenu()
{
    std::memset(&Scaleform_Render_Matrix3x4_float_Identity, 0, sizeof(FloatPair));
    std::memset(&Scaleform_Render_Matrix3x4_float_Identity_M_1_0, 0, sizeof(FloatPair));
    std::memset(&Scaleform_Render_Matrix3x4_float_Identity_M_2_2, 0, sizeof(FloatPair));

    Scaleform_Render_Matrix3x4_float_Identity.first = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity_M_1_0.second = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity_M_2_2.first = 1.0f;

    std::memset(&Scaleform_Render_Matrix3x4_float_Identity_M_0_2, 0, sizeof(FloatPair));
    std::memset(&Scaleform_Render_Matrix3x4_float_Identity_M_1_2, 0, sizeof(FloatPair));
    std::memset(&Scaleform_Render_Matrix3x4_float_Identity_M_2_0, 0, sizeof(FloatPair));
}

// @f4 0x142a8d4b0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_VertibirdMenu {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_VertibirdMenu();

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_VertibirdMenu()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_VertibirdMenu);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_VertibirdMenu

// @f4 0x142a8d4c0  bsresource/bsresourcestreamer.h:162
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_VertibirdMenu();

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_VertibirdMenu()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_VertibirdMenu);
}

// @f4 0x142a8d4d0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_VertibirdMenu {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_VertibirdMenu();

void init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_VertibirdMenu()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_VertibirdMenu);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_VertibirdMenu

// @f4 0x142a8d4e0  bsresource/bsresourcestreamer.h:162
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_VertibirdMenu();

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_VertibirdMenu()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_VertibirdMenu);
}

// @f4 0x142a8d4f0  bscore/bscoremath.h:47
namespace ns_init_DEG_15_VertibirdMenu {
extern float DEG_1_VertibirdMenu;
extern float DEG_15_VertibirdMenu;

// Derives one global setting from another at startup.
void init_DEG_15_VertibirdMenu()
{
    DEG_15_VertibirdMenu = DEG_1_VertibirdMenu * 15.0f;
}
}   // namespace ns_init_DEG_15_VertibirdMenu

// @f4 0x142a8d510  bscore/bscoremath.h:44
extern float DEG_TO_RAD_VertibirdMenu;
extern float DEG_1_VertibirdMenu;

void init_DEG_1_VertibirdMenu()
{
    DEG_1_VertibirdMenu = DEG_TO_RAD_VertibirdMenu;
}

// @f4 0x142a8d530  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_VertibirdMenu[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_VertibirdMenu()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_VertibirdMenu, 0);
}

// @f4 0x142a8d540  bshavok/bhkconvert.h:58
extern float fHk2BSScaleSC_VertibirdMenu;
extern float fBS2HkScaleSC_VertibirdMenu;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_VertibirdMenu()
{
    fBS2HkScaleSC_VertibirdMenu = 1.0f / fHk2BSScaleSC_VertibirdMenu;
}

// @f4 0x142a8d560  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_VertibirdMenu {
extern float DEG_15_VertibirdMenu;
extern float fMaxAngleToConsiderForwardC_VertibirdMenu;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_VertibirdMenu()
{
    fMaxAngleToConsiderForwardC_VertibirdMenu = DEG_15_VertibirdMenu;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_VertibirdMenu

// @f4 0x142a8d580  bsanimation/AnimationSpeedInformation.h:148
extern float DEG_15_VertibirdMenu;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_VertibirdMenu;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_VertibirdMenu()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_VertibirdMenu = DEG_15_VertibirdMenu;
}

// @f4 0x142a8d5a0  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_VertibirdMenu {
extern float DEG_1_VertibirdMenu;
extern float fSmallAngleS_VertibirdMenu;

void init_Movement_Constants_fSmallAngleS_VertibirdMenu()
{
    fSmallAngleS_VertibirdMenu = DEG_1_VertibirdMenu;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_VertibirdMenu

// @f4 0x142a8d5c0  bspathfinding/MovementDefines.h:208
extern float DEG_1_VertibirdMenu;
extern float fSmallAngleSpeedS_VertibirdMenu;

void init_Movement_Constants_fSmallAngleSpeedS_VertibirdMenu()
{
    fSmallAngleSpeedS_VertibirdMenu = DEG_1_VertibirdMenu;
}

// @f4 0x142a8d5e0  game/interface/menus/VertibirdMenu.cpp:21
extern void* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
extern char BSTSingletonSDMOpStaticBuffer_UI_QBuffer_cBuffer;
void* UI_ctor(const char* registry);
uint64_t UI_RegisterMenu(void* manager, const char* name, void* callback, int flags);
void TMenuFactory_VertibirdMenu_g_pVertibirdMenuNameA_CreateMenu();

uint64_t init_g_VertibirdMenuFactory()
{
    if (!BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer)
    {
        BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer = UI_ctor(&BSTSingletonSDMOpStaticBuffer_UI_QBuffer_cBuffer);
    }

    return UI_RegisterMenu(BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer, "VertibirdMenu", (void*)&TMenuFactory_VertibirdMenu_g_pVertibirdMenuNameA_CreateMenu, 0);
}

// @f4 0x142a8d620  bshavok/bhkconvert.h:61
extern float fBS2HkScaleSC_VertibirdMenu;
extern float vBS2HkScaleSC_VertibirdMenu;
extern float vBS2HkScaleSC_m128_f32_1_VertibirdMenu;
extern float vBS2HkScaleSC_m128_f32_2_VertibirdMenu;

// Fills three global settings from one at startup.
void init_bhkConvert_vBS2HkScaleSC_VertibirdMenu()
{
    vBS2HkScaleSC_VertibirdMenu = fBS2HkScaleSC_VertibirdMenu;
    vBS2HkScaleSC_m128_f32_1_VertibirdMenu = fBS2HkScaleSC_VertibirdMenu;
    vBS2HkScaleSC_m128_f32_2_VertibirdMenu = fBS2HkScaleSC_VertibirdMenu;
}

// @f4 0x142a8d650  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_VertibirdMenu {
extern float fHk2BSScaleSC_VertibirdMenu;
extern float vHk2BSScaleSC_VertibirdMenu;
extern float vHk2BSScaleSC_m128_f32_1_VertibirdMenu;
extern float vHk2BSScaleSC_m128_f32_2_VertibirdMenu;

// Fills three global settings from one at startup.
void init_bhkConvert_vHk2BSScaleSC_VertibirdMenu()
{
    vHk2BSScaleSC_VertibirdMenu = fHk2BSScaleSC_VertibirdMenu;
    vHk2BSScaleSC_m128_f32_1_VertibirdMenu = fHk2BSScaleSC_VertibirdMenu;
    vHk2BSScaleSC_m128_f32_2_VertibirdMenu = fHk2BSScaleSC_VertibirdMenu;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_VertibirdMenu

// @f4 0x142bd1ac0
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

// @f4 0x142bd1b20
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_VertibirdMenu {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_VertibirdMenu()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_VertibirdMenu

// @f4 0x142bd1b30
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_VertibirdMenu()
{
}

// @f4 0x142bd1b40
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_VertibirdMenu {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_VertibirdMenu()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_VertibirdMenu

// @f4 0x142bd1b50
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_VertibirdMenu()
{
}
