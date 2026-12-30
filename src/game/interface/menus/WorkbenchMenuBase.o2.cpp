// Functions of game/interface/menus/WorkbenchMenuBase in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstring>
#include "BSTArray.h"
#include "BSHandleRefObject.h"
#include "NiPointer.h"
#include <intrin.h>
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"

// @f4 0x142a8d810  bscore/bscoremath.h:47
namespace ns_init_DEG_15_WorkbenchMenuBase {
extern float DEG_1_WorkbenchMenuBase;
extern float DEG_15_WorkbenchMenuBase;

// Derives one global setting from another at startup.
void init_DEG_15_WorkbenchMenuBase()
{
    DEG_15_WorkbenchMenuBase = DEG_1_WorkbenchMenuBase * 15.0f;
}
}   // namespace ns_init_DEG_15_WorkbenchMenuBase

// @f4 0x142a8d830  bscore/bscoremath.h:44
namespace ns_init_DEG_1_WorkbenchMenuBase {
extern float DEG_TO_RAD_WorkbenchMenuBase;
extern float DEG_1_WorkbenchMenuBase;

void init_DEG_1_WorkbenchMenuBase()
{
    DEG_1_WorkbenchMenuBase = DEG_TO_RAD_WorkbenchMenuBase;
}
}   // namespace ns_init_DEG_1_WorkbenchMenuBase

// @f4 0x142a8d850  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_WorkbenchMenuBase[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_WorkbenchMenuBase()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_WorkbenchMenuBase, 0);
}

// @f4 0x142a8d860  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_WorkbenchMenuBase {
extern float fHk2BSScaleSC_WorkbenchMenuBase;
extern float fBS2HkScaleSC_WorkbenchMenuBase;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_WorkbenchMenuBase()
{
    fBS2HkScaleSC_WorkbenchMenuBase = 1.0f / fHk2BSScaleSC_WorkbenchMenuBase;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_WorkbenchMenuBase

// @f4 0x142a8d9d0  bspathfinding/MovementDefines.h:247
extern float DEG_15_WorkbenchMenuBase;
extern float fMaxAngleToConsiderForwardC_WorkbenchMenuBase;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_WorkbenchMenuBase()
{
    fMaxAngleToConsiderForwardC_WorkbenchMenuBase = DEG_15_WorkbenchMenuBase;
}

// @f4 0x142a8d9f0  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_WorkbenchMenuBase {
extern float DEG_1_WorkbenchMenuBase;
extern float fSmallAngleS_WorkbenchMenuBase;

void init_Movement_Constants_fSmallAngleS_WorkbenchMenuBase()
{
    fSmallAngleS_WorkbenchMenuBase = DEG_1_WorkbenchMenuBase;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_WorkbenchMenuBase

// @f4 0x142a8da10  bspathfinding/MovementDefines.h:208
extern float DEG_1_WorkbenchMenuBase;
extern float fSmallAngleSpeedS_WorkbenchMenuBase;

void init_Movement_Constants_fSmallAngleSpeedS_WorkbenchMenuBase()
{
    fSmallAngleSpeedS_WorkbenchMenuBase = DEG_1_WorkbenchMenuBase;
}

// @f4 0x142a8daa0  game/interface/menus/WorkbenchMenuBase.cpp:90
namespace ns_init_strWorkbenchItem3D {
class BSFixedString;

extern BSFixedString strWorkbenchItem3D;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_strWorkbenchItem3D();

// src: The initializer's string literal supplies the name.
void InitializeWorkbenchItem3DFixedString()
{
    BSFixedString_ctor_char(&strWorkbenchItem3D, "WorkbenchItem3D");
    atexit_atonexit(atexit_strWorkbenchItem3D);
}
}   // namespace ns_init_strWorkbenchItem3D

// @f4 0x142a8db30  bshavok/bhkconvert.h:61
extern float fBS2HkScaleSC_WorkbenchMenuBase;
extern float vBS2HkScaleSC_WorkbenchMenuBase;
extern float vBS2HkScaleSC_m128_f32_1_WorkbenchMenuBase;
extern float vBS2HkScaleSC_m128_f32_2_WorkbenchMenuBase;

// Fills three global settings from one at startup.
void init_bhkConvert_vBS2HkScaleSC_WorkbenchMenuBase()
{
    vBS2HkScaleSC_WorkbenchMenuBase = fBS2HkScaleSC_WorkbenchMenuBase;
    vBS2HkScaleSC_m128_f32_1_WorkbenchMenuBase = fBS2HkScaleSC_WorkbenchMenuBase;
    vBS2HkScaleSC_m128_f32_2_WorkbenchMenuBase = fBS2HkScaleSC_WorkbenchMenuBase;
}

// @f4 0x142a8db60  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_WorkbenchMenuBase {
extern float fHk2BSScaleSC_WorkbenchMenuBase;
extern float vHk2BSScaleSC_WorkbenchMenuBase;
extern float vHk2BSScaleSC_m128_f32_1_WorkbenchMenuBase;
extern float vHk2BSScaleSC_m128_f32_2_WorkbenchMenuBase;

// Fills three global settings from one at startup.
void init_bhkConvert_vHk2BSScaleSC_WorkbenchMenuBase()
{
    vHk2BSScaleSC_WorkbenchMenuBase = fHk2BSScaleSC_WorkbenchMenuBase;
    vHk2BSScaleSC_m128_f32_1_WorkbenchMenuBase = fHk2BSScaleSC_WorkbenchMenuBase;
    vHk2BSScaleSC_m128_f32_2_WorkbenchMenuBase = fHk2BSScaleSC_WorkbenchMenuBase;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_WorkbenchMenuBase

// @f4 0x142bd1b60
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

// @f4 0x142bd1c30
namespace ns_atexit_InterfaceStrings_QRobotModMenu_RobotModMenuStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char InterfaceStrings_QRobotModMenu_RobotModMenuStr;
void BSFixedString_dtor(void *object);

void atexit_InterfaceStrings_QRobotModMenu_RobotModMenuStr() { BSFixedString_dtor(&InterfaceStrings_QRobotModMenu_RobotModMenuStr); }
}   // namespace ns_atexit_InterfaceStrings_QRobotModMenu_RobotModMenuStr

// @f4 0x142bd1d40
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char strWorkbenchItem3D;
void BSFixedString_dtor(void *object);

void atexit_strWorkbenchItem3D() { BSFixedString_dtor(&strWorkbenchItem3D); }
