// Functions of Scaleform/gfx/as3/obj/display/as3_obj_display_displayobject in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <string.h>
#include "shared/HandlerBaseA.h"
#include "shared/HandlerBaseB.h"
#include "shared/PmfBaseA.h"
#include "shared/PmfBaseB.h"
#include "shared/StaticDispatchReceiver_State.h"
#include "shared/StaticDispatchReceiver_Target.h"
#include "shared/RefObject.h"
#include "shared/RefCounted.h"
#include "shared/ASStringNode.h"
#include "enums/Scaleform_GFx_AS3.h"

// @f4 0x142256680  Scaleform/gfx/as3/obj/display/as3_obj_display_stage.cpp:646
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Stage_addChild_AS3_Obj_Display_All {
struct DisplayObject;

struct DisplayObject
{
    void* m0; // +0x0
};

void Scaleform_GFx_AS3_Instances_fl_display_DisplayObjectContainer_addChild_SPtr(void*, DisplayObject*);

void* Scaleform_GFx_AS3_Instances_fl_display_Stage_addChild_AS3_Obj_Display_All(void* apArg1, DisplayObject* apArg2)
{
    apArg2->m0 = 0;
    Scaleform_GFx_AS3_Instances_fl_display_DisplayObjectContainer_addChild_SPtr(apArg1, apArg2);
    return apArg2;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Stage_addChild_AS3_Obj_Display_All

// @f4 0x1422566a0  Scaleform/gfx/as3/obj/display/as3_obj_display_stage.cpp:526
// Same code as 0x14019c020 (matched). Original name unknown.
void Scaleform_GFx_AS3_Instances_fl_display_DisplayObjectContainer_addChild_SPtr();

void Scaleform_GFx_AS3_Instances_fl_display_Stage_addChild_SPtr(void)
{
    Scaleform_GFx_AS3_Instances_fl_display_DisplayObjectContainer_addChild_SPtr();
    return;
}

// @f4 0x1422566b0  Scaleform/gfx/as3/obj/display/as3_obj_display_displayobjectcontainer.cpp:462
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_DisplayObjectContainer_addChildAt_AS3_Obj_Display_All {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void Scaleform_GFx_AS3_Instances_fl_display_DisplayObjectContainer_addChildAt_SPtr(void*, Object*);

void* Scaleform_GFx_AS3_Instances_fl_display_DisplayObjectContainer_addChildAt_AS3_Obj_Display_All(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    Scaleform_GFx_AS3_Instances_fl_display_DisplayObjectContainer_addChildAt_SPtr(apArg1, apArg2);
    return apArg2;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_DisplayObjectContainer_addChildAt_AS3_Obj_Display_All

// @f4 0x142256850  Scaleform/gfx/as3/obj/display/as3_obj_display_stage.cpp:652
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Stage_addChildAt_AS3_Obj_Display_All {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void Scaleform_GFx_AS3_Instances_fl_display_DisplayObjectContainer_addChildAt_SPtr(void*, Object*);

void* Scaleform_GFx_AS3_Instances_fl_display_Stage_addChildAt_AS3_Obj_Display_All(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    Scaleform_GFx_AS3_Instances_fl_display_DisplayObjectContainer_addChildAt_SPtr(apArg1, apArg2);
    return apArg2;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Stage_addChildAt_AS3_Obj_Display_All

// @f4 0x142256870  Scaleform/gfx/as3/obj/display/as3_obj_display_stage.cpp:532
// Same code as 0x14019c020 (matched). Original name unknown.
void Scaleform_GFx_AS3_Instances_fl_display_DisplayObjectContainer_addChildAt_SPtr();

void Scaleform_GFx_AS3_Instances_fl_display_Stage_addChildAt_SPtr(void)
{
    Scaleform_GFx_AS3_Instances_fl_display_DisplayObjectContainer_addChildAt_SPtr();
    return;
}

// @f4 0x142256880  Scaleform/gfx/as3/obj/display/as3_obj_display_stage.cpp:538
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Stage_addEventListener {
struct Stage;
struct Traits;
struct Object3;
struct Object4;
struct ASString;
struct Object6;

struct Stage
{
    uint8_t pad0[0x28];
    Traits* m28; // +0x28
    uint8_t pad30[0x30];
    Object6* pDispObj; // +0x60
    void addEventListener(void* apArg2, ASString* apArg3, void* apArg4, bool apArg5, long apArg6, bool apArg7);
};

struct Traits
{
    uint8_t pad0[0x80];
    Object3* m80; // +0x80
};

struct Object3
{
    uint8_t pad0[0x2d0];
    Object4* m2d0; // +0x2d0
};

struct Object4
{
    uint8_t pad0[0x2d0];
    void* m2d0; // +0x2d0
};

struct ASString
{
    void* m0; // +0x0
};

struct Object6
{
    uint8_t pad0[0x128];
    int m128; // +0x128
};

void Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_addEventListener(void*, void*, void*, void*, unsigned char, int, unsigned char);

void Stage::addEventListener(void* result, ASString* type, void* listener, bool useCapture, long priority, bool useWeakReference)
{
    Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_addEventListener(this, result, type, listener, useCapture, priority, useWeakReference);
    if (type->m0 == m28->m80->m2d0->m2d0)
    {
        ++pDispObj->m128;
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Stage_addEventListener

// @f4 0x142256dd0  Scaleform/gfx/as3/obj/display/as3_obj_display_displayobject.cpp:205
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_alphaGet {
extern double real_4059000000000000;

struct DisplayObject {
    uint8_t unk00[0x60];
    void* unk60;
    void alphaGet(double* out);
};

double Scaleform_GFx_DisplayObjectBase_GetAlpha(void* obj);

void DisplayObject::alphaGet(double* result)
{
    double value = Scaleform_GFx_DisplayObjectBase_GetAlpha(unk60);
    *result = value / real_4059000000000000;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_alphaGet

// @f4 0x142256e00  Scaleform/gfx/as3/obj/display/as3_obj_display_displayobject.cpp:212
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_alphaSet {
namespace Scaleform { namespace GFx { class DisplayObjectBase { public: void SetAlpha(double); }; }}
struct Binding { unsigned char unknown[0x60]; Scaleform::GFx::DisplayObjectBase* target; };

void Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_alphaSet(Binding* self, void*, double value)
{
    self->target->SetAlpha(value * 100.0);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_alphaSet

// @f4 0x142256e20  Scaleform/gfx/as3/obj/display/as3_obj_display_loaderinfo.cpp:315
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_LoaderInfo_applicationDomainGet_AS3_Obj_Display_All {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void Scaleform_GFx_AS3_Instances_fl_display_LoaderInfo_applicationDomainGet_SPtr(void*, Object*);

void* Scaleform_GFx_AS3_Instances_fl_display_LoaderInfo_applicationDomainGet_AS3_Obj_Display_All(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    Scaleform_GFx_AS3_Instances_fl_display_LoaderInfo_applicationDomainGet_SPtr(apArg1, apArg2);
    return apArg2;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_LoaderInfo_applicationDomainGet_AS3_Obj_Display_All

// @f4 0x142256e40  Scaleform/gfx/as3/obj/display/as3_obj_display_loaderinfo.cpp:112
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_LoaderInfo_applicationDomainGet_SPtr {
struct LoaderInfo {
    uint64_t unk00[5];
    void* subObject;
};

struct SubObject {
    uint64_t unk00[16];
    void* resolverInput;
};

struct ApplicationDomain {
    uint64_t unk00[4];
    uint32_t RefCount;
    uint64_t unk24[30];
};

struct Slot {
    ApplicationDomain* object;
};

void* Scaleform_GFx_AS3_VM_GetITraitsApplicationDomain(void* argument);
void* Scaleform_GFx_AS3_Traits_Alloc(void* object);
void* Scaleform_GFx_AS3_Instances_fl_system_ApplicationDomain_ctor(void* object, void* found);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void*);
void Scaleform_GFx_AS3_Instances_fl_system_ApplicationDomain_SetAppDomain(void* object, void* value);

void Scaleform_GFx_AS3_Instances_fl_display_LoaderInfo_applicationDomainGet_SPtr(LoaderInfo* owner, Slot* result)
{
    SubObject* sub = (SubObject*)owner->subObject;
    void* input = sub->resolverInput;
    void* found = Scaleform_GFx_AS3_VM_GetITraitsApplicationDomain(input);
    ApplicationDomain* resolved = (ApplicationDomain*)Scaleform_GFx_AS3_Traits_Alloc(found);
    ApplicationDomain* replacement;
    if (resolved != 0) {
        replacement = (ApplicationDomain*)Scaleform_GFx_AS3_Instances_fl_system_ApplicationDomain_ctor(resolved, found);
    } else {
        replacement = 0;
    }

    ApplicationDomain* previous = result->object;
    if (replacement != previous) {
        if (previous != 0) {
            if (((uintptr_t)previous & 1) != 0) {
                result->object = (ApplicationDomain*)((uintptr_t)previous - 1);
            } else if ((previous->RefCount & 0x3fffff) != 0) {
                --previous->RefCount;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(previous);
            }
        }
        result->object = replacement;
    }
    Scaleform_GFx_AS3_Instances_fl_system_ApplicationDomain_SetAppDomain(result->object, (void*)owner->unk00[14]);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_LoaderInfo_applicationDomainGet_SPtr

// @f4 0x1422571a0  Scaleform/gfx/as3/obj/display/as3_obj_display_displayobjectcontainer.cpp:217
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_DisplayObjectContainer_areInaccessibleObjectsUnderPoint {
namespace Scaleform {
namespace GFx {

// The player's user interface object: takes the messages for the ActionScript programmer.
class FlashUI
{
public:
    enum OutputMessageType { Output_Message, Output_Error, Output_Warning };

    virtual ~FlashUI();
    virtual void Output(OutputMessageType type, const char* message);
};

namespace AS3 {

class VM
{
public:
    uint64_t unk00, unk08, unk10, unk18;
    FlashUI* pUI;
};

// Type information of an ActionScript object.
class Traits
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    VM* pVM;
};

namespace Instances {
namespace fl_geom { class Point; }
namespace fl_display {

class DisplayObjectContainer
{
public:
    void areInaccessibleObjectsUnderPoint(bool& result, fl_geom::Point*);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method DisplayObjectContainer::areInaccessibleObjectsUnderPoint() is not implemented"
void DisplayObjectContainer::areInaccessibleObjectsUnderPoint(bool&, fl_geom::Point*)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method DisplayObjectContainer::areInaccessibleObjectsUnderPoint() is not implemented\n");
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_DisplayObjectContainer_areInaccessibleObjectsUnderPoint

// @f4 0x1422571d0  Scaleform/gfx/as3/obj/display/as3_obj_display_stage.cpp:549
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Stage_assignFocus {
namespace Scaleform {
namespace GFx {

class ASString;

// The player's user interface object: takes the messages for the ActionScript programmer.
class FlashUI
{
public:
    enum OutputMessageType { Output_Message, Output_Error, Output_Warning };

    virtual ~FlashUI();
    virtual void Output(OutputMessageType type, const char* message);
};

namespace AS3 {

class Value;

class VM
{
public:
    uint64_t unk00, unk08, unk10, unk18;
    FlashUI* pUI;
};

// Type information of an ActionScript object.
class Traits
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    VM* pVM;
};

namespace Instances {
namespace fl_display { class InteractiveObject; }
namespace fl_display {

class Stage
{
public:
    void assignFocus(const Value& result, fl_display::InteractiveObject*, const ASString&);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method Stage::assignFocus() is not implemented"
void Stage::assignFocus(const Value&, fl_display::InteractiveObject*, const ASString&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method Stage::assignFocus() is not implemented\n");
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Stage_assignFocus

// @f4 0x142257200  Scaleform/gfx/as3/obj/display/as3_obj_display_stage.cpp:214
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Stage_autoOrientsGet {
namespace Scaleform {
namespace GFx {

// The running movie.
class MovieImpl
{
public:
    bool AutoOrients() const { return (movieFlags >> 14) & 1; }

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    uint64_t unk80, unk88, unk90, unk98, unkA0, unkA8, unkB0, unkB8;
    uint64_t unkC0, unkC8, unkD0, unkD8, unkE0, unkE8, unkF0, unkF8;
    uint64_t unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178;
    uint64_t unk180, unk188, unk190, unk198, unk1A0, unk1A8, unk1B0, unk1B8;
    uint64_t unk1C0, unk1C8, unk1D0, unk1D8, unk1E0, unk1E8, unk1F0, unk1F8;
    uint64_t unk200, unk208, unk210, unk218, unk220, unk228, unk230, unk238;
    uint64_t unk240, unk248, unk250, unk258, unk260, unk268, unk270, unk278;
    uint64_t unk280, unk288, unk290, unk298, unk2A0, unk2A8, unk2B0, unk2B8;
    uint64_t unk2C0, unk2C8, unk2D0, unk2D8, unk2E0, unk2E8, unk2F0, unk2F8;
    uint64_t unk300, unk308, unk310, unk318, unk320, unk328, unk330, unk338;
    uint64_t unk340, unk348, unk350, unk358, unk360, unk368, unk370, unk378;
    uint64_t unk380, unk388, unk390, unk398, unk3A0, unk3A8, unk3B0, unk3B8;
    uint64_t unk3C0, unk3C8, unk3D0, unk3D8, unk3E0, unk3E8, unk3F0, unk3F8;
    uint64_t unk400, unk408, unk410, unk418, unk420, unk428, unk430, unk438;
    uint64_t unk440, unk448, unk450, unk458, unk460, unk468, unk470, unk478;
    uint64_t unk480, unk488, unk490, unk498, unk4A0, unk4A8, unk4B0, unk4B8;
    uint64_t unk4C0, unk4C8, unk4D0, unk4D8, unk4E0, unk4E8, unk4F0, unk4F8;
    uint64_t unk500, unk508, unk510, unk518, unk520, unk528, unk530, unk538;
    uint64_t unk540, unk548, unk550, unk558, unk560, unk568, unk570, unk578;
    uint64_t unk580, unk588, unk590, unk598, unk5A0, unk5A8, unk5B0, unk5B8;
    uint64_t unk5C0, unk5C8, unk5D0, unk5D8, unk5E0, unk5E8, unk5F0, unk5F8;
    uint64_t unk600, unk608, unk610, unk618, unk620, unk628, unk630, unk638;
    uint64_t unk640, unk648, unk650, unk658, unk660, unk668, unk670, unk678;
    uint64_t unk680, unk688, unk690, unk698, unk6A0, unk6A8, unk6B0, unk6B8;
    uint64_t unk6C0, unk6C8, unk6D0, unk6D8, unk6E0, unk6E8, unk6F0, unk6F8;
    uint64_t unk700, unk708, unk710, unk718, unk720, unk728, unk730, unk738;
    uint64_t unk740, unk748, unk750, unk758, unk760, unk768, unk770, unk778;
    uint64_t unk780, unk788, unk790, unk798, unk7A0, unk7A8, unk7B0, unk7B8;
    uint64_t unk7C0, unk7C8, unk7D0, unk7D8, unk7E0, unk7E8, unk7F0, unk7F8;
    uint64_t unk800, unk808, unk810, unk818, unk820, unk828, unk830, unk838;
    uint64_t unk840, unk848, unk850, unk858, unk860, unk868, unk870, unk878;
    uint64_t unk880, unk888, unk890, unk898, unk8A0, unk8A8, unk8B0, unk8B8;
    uint64_t unk8C0, unk8C8, unk8D0, unk8D8, unk8E0, unk8E8, unk8F0, unk8F8;
    uint64_t unk900, unk908, unk910, unk918, unk920, unk928, unk930, unk938;
    uint64_t unk940, unk948, unk950, unk958, unk960, unk968, unk970, unk978;
    uint64_t unk980, unk988, unk990, unk998, unk9A0, unk9A8, unk9B0, unk9B8;
    uint64_t unk9C0, unk9C8, unk9D0, unk9D8, unk9E0, unk9E8, unk9F0, unk9F8;
    uint64_t unkA00, unkA08, unkA10, unkA18, unkA20, unkA28, unkA30, unkA38;
    uint64_t unkA40, unkA48, unkA50, unkA58, unkA60, unkA68, unkA70, unkA78;
    uint64_t unkA80, unkA88, unkA90, unkA98, unkAA0, unkAA8, unkAB0, unkAB8;
    uint64_t unkAC0, unkAC8, unkAD0, unkAD8, unkAE0, unkAE8, unkAF0, unkAF8;
    uint64_t unkB00, unkB08, unkB10, unkB18, unkB20, unkB28, unkB30, unkB38;
    uint64_t unkB40, unkB48, unkB50, unkB58, unkB60, unkB68, unkB70, unkB78;
    uint64_t unkB80, unkB88, unkB90, unkB98, unkBA0, unkBA8, unkBB0, unkBB8;
    uint64_t unkBC0, unkBC8, unkBD0, unkBD8, unkBE0, unkBE8, unkBF0, unkBF8;
    uint64_t unkC00, unkC08, unkC10, unkC18, unkC20, unkC28, unkC30, unkC38;
    uint64_t unkC40, unkC48, unkC50, unkC58, unkC60, unkC68, unkC70, unkC78;
    uint64_t unkC80, unkC88, unkC90, unkC98, unkCA0, unkCA8, unkCB0, unkCB8;
    uint64_t unkCC0, unkCC8, unkCD0, unkCD8, unkCE0, unkCE8, unkCF0, unkCF8;
    uint64_t unkD00, unkD08, unkD10, unkD18, unkD20, unkD28, unkD30, unkD38;
    uint64_t unkD40, unkD48, unkD50, unkD58, unkD60, unkD68, unkD70, unkD78;
    uint64_t unkD80, unkD88, unkD90, unkD98, unkDA0, unkDA8, unkDB0, unkDB8;
    uint64_t unkDC0, unkDC8, unkDD0, unkDD8, unkDE0, unkDE8, unkDF0, unkDF8;
    uint64_t unkE00, unkE08, unkE10, unkE18, unkE20, unkE28, unkE30, unkE38;
    uint64_t unkE40, unkE48, unkE50, unkE58, unkE60, unkE68, unkE70, unkE78;
    uint64_t unkE80, unkE88, unkE90, unkE98, unkEA0, unkEA8, unkEB0, unkEB8;
    uint64_t unkEC0, unkEC8, unkED0, unkED8, unkEE0, unkEE8, unkEF0, unkEF8;
    uint64_t unkF00, unkF08, unkF10, unkF18, unkF20, unkF28, unkF30, unkF38;
    uint64_t unkF40, unkF48, unkF50, unkF58, unkF60, unkF68, unkF70, unkF78;
    uint64_t unkF80, unkF88, unkF90, unkF98, unkFA0, unkFA8, unkFB0, unkFB8;
    uint64_t unkFC0, unkFC8, unkFD0, unkFD8, unkFE0, unkFE8, unkFF0, unkFF8;
    uint64_t unk1000, unk1008, unk1010, unk1018, unk1020, unk1028, unk1030, unk1038;
    uint64_t unk1040, unk1048, unk1050, unk1058, unk1060, unk1068, unk1070, unk1078;
    uint64_t unk1080, unk1088, unk1090, unk1098, unk10A0, unk10A8, unk10B0, unk10B8;
    uint64_t unk10C0, unk10C8, unk10D0, unk10D8, unk10E0, unk10E8, unk10F0, unk10F8;
    uint64_t unk1100, unk1108, unk1110, unk1118, unk1120, unk1128, unk1130, unk1138;
    uint64_t unk1140, unk1148, unk1150, unk1158, unk1160, unk1168, unk1170, unk1178;
    uint64_t unk1180, unk1188, unk1190, unk1198, unk11A0, unk11A8, unk11B0, unk11B8;
    uint64_t unk11C0, unk11C8, unk11D0, unk11D8, unk11E0, unk11E8, unk11F0, unk11F8;
    uint64_t unk1200, unk1208, unk1210, unk1218, unk1220, unk1228, unk1230, unk1238;
    uint64_t unk1240, unk1248, unk1250, unk1258, unk1260, unk1268, unk1270, unk1278;
    uint64_t unk1280, unk1288, unk1290, unk1298, unk12A0, unk12A8, unk12B0, unk12B8;
    uint64_t unk12C0, unk12C8, unk12D0, unk12D8, unk12E0, unk12E8, unk12F0, unk12F8;
    uint64_t unk1300, unk1308, unk1310, unk1318, unk1320, unk1328, unk1330, unk1338;
    uint64_t unk1340, unk1348, unk1350, unk1358, unk1360, unk1368, unk1370, unk1378;
    uint64_t unk1380, unk1388, unk1390, unk1398, unk13A0, unk13A8, unk13B0, unk13B8;
    uint64_t unk13C0, unk13C8, unk13D0, unk13D8, unk13E0, unk13E8, unk13F0, unk13F8;
    uint64_t unk1400, unk1408, unk1410, unk1418, unk1420, unk1428, unk1430, unk1438;
    uint64_t unk1440, unk1448, unk1450, unk1458, unk1460, unk1468, unk1470, unk1478;
    uint64_t unk1480, unk1488, unk1490, unk1498, unk14A0, unk14A8, unk14B0, unk14B8;
    uint64_t unk14C0, unk14C8, unk14D0, unk14D8, unk14E0, unk14E8, unk14F0, unk14F8;
    uint64_t unk1500, unk1508, unk1510, unk1518, unk1520, unk1528, unk1530, unk1538;
    uint64_t unk1540, unk1548, unk1550, unk1558, unk1560, unk1568, unk1570, unk1578;
    uint64_t unk1580, unk1588, unk1590, unk1598, unk15A0, unk15A8, unk15B0, unk15B8;
    uint64_t unk15C0, unk15C8, unk15D0, unk15D8, unk15E0, unk15E8, unk15F0, unk15F8;
    uint64_t unk1600, unk1608, unk1610, unk1618, unk1620, unk1628, unk1630, unk1638;
    uint64_t unk1640, unk1648, unk1650, unk1658, unk1660, unk1668, unk1670, unk1678;
    uint64_t unk1680, unk1688, unk1690, unk1698, unk16A0, unk16A8, unk16B0, unk16B8;
    uint64_t unk16C0, unk16C8, unk16D0, unk16D8, unk16E0, unk16E8, unk16F0, unk16F8;
    uint64_t unk1700, unk1708, unk1710, unk1718, unk1720, unk1728, unk1730, unk1738;
    uint64_t unk1740, unk1748, unk1750, unk1758, unk1760, unk1768, unk1770, unk1778;
    uint64_t unk1780, unk1788, unk1790, unk1798, unk17A0, unk17A8, unk17B0, unk17B8;
    uint64_t unk17C0, unk17C8, unk17D0, unk17D8, unk17E0, unk17E8, unk17F0, unk17F8;
    uint64_t unk1800, unk1808, unk1810, unk1818, unk1820, unk1828, unk1830, unk1838;
    uint64_t unk1840, unk1848, unk1850, unk1858, unk1860, unk1868, unk1870, unk1878;
    uint64_t unk1880, unk1888, unk1890, unk1898, unk18A0, unk18A8, unk18B0, unk18B8;
    uint64_t unk18C0, unk18C8, unk18D0, unk18D8, unk18E0, unk18E8, unk18F0, unk18F8;
    uint64_t unk1900, unk1908, unk1910, unk1918, unk1920, unk1928, unk1930, unk1938;
    uint64_t unk1940, unk1948, unk1950, unk1958, unk1960, unk1968, unk1970, unk1978;
    uint64_t unk1980, unk1988, unk1990, unk1998, unk19A0, unk19A8, unk19B0, unk19B8;
    uint64_t unk19C0, unk19C8, unk19D0, unk19D8, unk19E0, unk19E8, unk19F0, unk19F8;
    uint64_t unk1A00, unk1A08, unk1A10, unk1A18, unk1A20, unk1A28, unk1A30, unk1A38;
    uint64_t unk1A40, unk1A48, unk1A50, unk1A58, unk1A60, unk1A68, unk1A70, unk1A78;
    uint64_t unk1A80, unk1A88, unk1A90, unk1A98, unk1AA0, unk1AA8, unk1AB0, unk1AB8;
    uint64_t unk1AC0, unk1AC8, unk1AD0, unk1AD8, unk1AE0, unk1AE8, unk1AF0, unk1AF8;
    uint64_t unk1B00, unk1B08, unk1B10, unk1B18, unk1B20, unk1B28, unk1B30, unk1B38;
    uint64_t unk1B40, unk1B48, unk1B50, unk1B58, unk1B60, unk1B68, unk1B70, unk1B78;
    uint64_t unk1B80, unk1B88, unk1B90, unk1B98, unk1BA0, unk1BA8, unk1BB0, unk1BB8;
    uint64_t unk1BC0, unk1BC8, unk1BD0, unk1BD8, unk1BE0, unk1BE8, unk1BF0, unk1BF8;
    uint64_t unk1C00, unk1C08, unk1C10, unk1C18, unk1C20, unk1C28, unk1C30, unk1C38;
    uint64_t unk1C40, unk1C48, unk1C50, unk1C58, unk1C60, unk1C68, unk1C70, unk1C78;
    uint64_t unk1C80, unk1C88, unk1C90, unk1C98, unk1CA0, unk1CA8, unk1CB0, unk1CB8;
    uint64_t unk1CC0, unk1CC8, unk1CD0, unk1CD8, unk1CE0, unk1CE8, unk1CF0, unk1CF8;
    uint64_t unk1D00, unk1D08, unk1D10, unk1D18, unk1D20, unk1D28, unk1D30, unk1D38;
    uint64_t unk1D40, unk1D48, unk1D50, unk1D58, unk1D60, unk1D68, unk1D70, unk1D78;
    uint64_t unk1D80, unk1D88, unk1D90, unk1D98, unk1DA0, unk1DA8, unk1DB0, unk1DB8;
    uint64_t unk1DC0, unk1DC8, unk1DD0, unk1DD8, unk1DE0, unk1DE8, unk1DF0, unk1DF8;
    uint64_t unk1E00, unk1E08, unk1E10, unk1E18, unk1E20, unk1E28, unk1E30, unk1E38;
    uint64_t unk1E40, unk1E48, unk1E50, unk1E58, unk1E60, unk1E68, unk1E70, unk1E78;
    uint64_t unk1E80, unk1E88, unk1E90, unk1E98, unk1EA0, unk1EA8, unk1EB0, unk1EB8;
    uint64_t unk1EC0, unk1EC8, unk1ED0, unk1ED8, unk1EE0, unk1EE8, unk1EF0, unk1EF8;
    uint64_t unk1F00, unk1F08, unk1F10, unk1F18, unk1F20, unk1F28, unk1F30, unk1F38;
    uint64_t unk1F40, unk1F48, unk1F50, unk1F58, unk1F60, unk1F68, unk1F70, unk1F78;
    uint64_t unk1F80, unk1F88, unk1F90, unk1F98, unk1FA0, unk1FA8, unk1FB0, unk1FB8;
    uint64_t unk1FC0, unk1FC8, unk1FD0, unk1FD8, unk1FE0, unk1FE8, unk1FF0, unk1FF8;
    uint64_t unk2000, unk2008, unk2010, unk2018, unk2020, unk2028, unk2030, unk2038;
    uint64_t unk2040, unk2048, unk2050, unk2058, unk2060, unk2068, unk2070, unk2078;
    uint64_t unk2080, unk2088, unk2090, unk2098, unk20A0, unk20A8, unk20B0, unk20B8;
    uint64_t unk20C0, unk20C8, unk20D0, unk20D8, unk20E0, unk20E8, unk20F0, unk20F8;
    uint64_t unk2100, unk2108, unk2110, unk2118, unk2120, unk2128, unk2130, unk2138;
    uint64_t unk2140, unk2148, unk2150, unk2158, unk2160, unk2168, unk2170, unk2178;
    uint64_t unk2180, unk2188, unk2190, unk2198, unk21A0, unk21A8, unk21B0, unk21B8;
    uint64_t unk21C0, unk21C8, unk21D0, unk21D8, unk21E0, unk21E8, unk21F0, unk21F8;
    uint64_t unk2200, unk2208, unk2210, unk2218, unk2220, unk2228, unk2230, unk2238;
    uint64_t unk2240, unk2248, unk2250, unk2258, unk2260, unk2268, unk2270, unk2278;
    uint64_t unk2280, unk2288, unk2290, unk2298, unk22A0, unk22A8, unk22B0, unk22B8;
    uint64_t unk22C0, unk22C8, unk22D0, unk22D8, unk22E0, unk22E8, unk22F0, unk22F8;
    uint64_t unk2300, unk2308, unk2310, unk2318, unk2320, unk2328, unk2330, unk2338;
    uint64_t unk2340, unk2348, unk2350, unk2358, unk2360, unk2368, unk2370, unk2378;
    uint64_t unk2380, unk2388, unk2390, unk2398, unk23A0, unk23A8, unk23B0, unk23B8;
    uint64_t unk23C0, unk23C8, unk23D0, unk23D8, unk23E0, unk23E8, unk23F0, unk23F8;
    uint64_t unk2400, unk2408, unk2410, unk2418, unk2420, unk2428, unk2430, unk2438;
    uint64_t unk2440, unk2448, unk2450, unk2458, unk2460, unk2468, unk2470, unk2478;
    uint64_t unk2480, unk2488, unk2490, unk2498, unk24A0, unk24A8, unk24B0, unk24B8;
    uint64_t unk24C0, unk24C8, unk24D0, unk24D8, unk24E0, unk24E8, unk24F0, unk24F8;
    uint64_t unk2500, unk2508, unk2510, unk2518, unk2520, unk2528, unk2530, unk2538;
    uint64_t unk2540, unk2548, unk2550, unk2558, unk2560, unk2568, unk2570, unk2578;
    uint64_t unk2580, unk2588, unk2590, unk2598, unk25A0, unk25A8, unk25B0, unk25B8;
    uint64_t unk25C0, unk25C8, unk25D0, unk25D8, unk25E0, unk25E8, unk25F0, unk25F8;
    uint64_t unk2600, unk2608, unk2610, unk2618, unk2620, unk2628, unk2630, unk2638;
    uint64_t unk2640, unk2648, unk2650, unk2658, unk2660, unk2668, unk2670, unk2678;
    uint64_t unk2680, unk2688, unk2690, unk2698, unk26A0, unk26A8, unk26B0, unk26B8;
    uint64_t unk26C0, unk26C8, unk26D0, unk26D8, unk26E0, unk26E8, unk26F0, unk26F8;
    uint64_t unk2700, unk2708, unk2710, unk2718, unk2720, unk2728, unk2730, unk2738;
    uint64_t unk2740, unk2748, unk2750, unk2758, unk2760, unk2768, unk2770, unk2778;
    uint64_t unk2780, unk2788, unk2790, unk2798, unk27A0, unk27A8, unk27B0, unk27B8;
    uint64_t unk27C0, unk27C8, unk27D0, unk27D8, unk27E0, unk27E8, unk27F0, unk27F8;
    uint64_t unk2800, unk2808, unk2810, unk2818, unk2820, unk2828, unk2830, unk2838;
    uint64_t unk2840, unk2848, unk2850, unk2858, unk2860, unk2868, unk2870, unk2878;
    uint64_t unk2880, unk2888, unk2890, unk2898, unk28A0, unk28A8, unk28B0, unk28B8;
    uint64_t unk28C0, unk28C8, unk28D0, unk28D8, unk28E0, unk28E8, unk28F0, unk28F8;
    uint64_t unk2900, unk2908, unk2910, unk2918, unk2920, unk2928, unk2930, unk2938;
    uint64_t unk2940, unk2948, unk2950, unk2958, unk2960, unk2968, unk2970, unk2978;
    uint64_t unk2980, unk2988, unk2990, unk2998, unk29A0, unk29A8, unk29B0, unk29B8;
    uint64_t unk29C0, unk29C8, unk29D0, unk29D8, unk29E0, unk29E8, unk29F0, unk29F8;
    uint64_t unk2A00, unk2A08, unk2A10, unk2A18, unk2A20, unk2A28, unk2A30, unk2A38;
    uint64_t unk2A40, unk2A48, unk2A50, unk2A58, unk2A60, unk2A68, unk2A70, unk2A78;
    uint64_t unk2A80, unk2A88, unk2A90, unk2A98, unk2AA0, unk2AA8, unk2AB0, unk2AB8;
    uint64_t unk2AC0, unk2AC8, unk2AD0, unk2AD8, unk2AE0, unk2AE8, unk2AF0, unk2AF8;
    uint64_t unk2B00, unk2B08, unk2B10, unk2B18, unk2B20, unk2B28, unk2B30, unk2B38;
    uint64_t unk2B40, unk2B48, unk2B50, unk2B58, unk2B60, unk2B68, unk2B70, unk2B78;
    uint64_t unk2B80, unk2B88, unk2B90, unk2B98, unk2BA0, unk2BA8, unk2BB0, unk2BB8;
    uint64_t unk2BC0, unk2BC8, unk2BD0, unk2BD8, unk2BE0, unk2BE8, unk2BF0, unk2BF8;
    uint64_t unk2C00, unk2C08, unk2C10, unk2C18, unk2C20, unk2C28, unk2C30, unk2C38;
    uint64_t unk2C40, unk2C48, unk2C50, unk2C58, unk2C60, unk2C68, unk2C70, unk2C78;
    uint64_t unk2C80, unk2C88, unk2C90, unk2C98, unk2CA0, unk2CA8, unk2CB0, unk2CB8;
    uint64_t unk2CC0, unk2CC8, unk2CD0, unk2CD8, unk2CE0, unk2CE8, unk2CF0, unk2CF8;
    uint64_t unk2D00, unk2D08, unk2D10, unk2D18, unk2D20, unk2D28, unk2D30, unk2D38;
    uint64_t unk2D40, unk2D48, unk2D50, unk2D58, unk2D60, unk2D68, unk2D70, unk2D78;
    uint64_t unk2D80, unk2D88, unk2D90, unk2D98, unk2DA0, unk2DA8, unk2DB0, unk2DB8;
    uint64_t unk2DC0, unk2DC8, unk2DD0, unk2DD8, unk2DE0, unk2DE8, unk2DF0, unk2DF8;
    uint64_t unk2E00, unk2E08, unk2E10, unk2E18, unk2E20, unk2E28, unk2E30, unk2E38;
    uint64_t unk2E40, unk2E48, unk2E50, unk2E58, unk2E60, unk2E68, unk2E70, unk2E78;
    uint64_t unk2E80, unk2E88, unk2E90, unk2E98, unk2EA0, unk2EA8, unk2EB0, unk2EB8;
    uint64_t unk2EC0, unk2EC8, unk2ED0, unk2ED8, unk2EE0, unk2EE8, unk2EF0, unk2EF8;
    uint64_t unk2F00, unk2F08, unk2F10, unk2F18, unk2F20, unk2F28, unk2F30, unk2F38;
    uint64_t unk2F40, unk2F48, unk2F50, unk2F58, unk2F60, unk2F68, unk2F70, unk2F78;
    uint32_t movieFlags;
};

namespace AS3 {

class MovieRoot
{
public:
    uint64_t unk00, unk08;
    MovieImpl* pMovieImpl;
};

class VM
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    uint64_t unk80, unk88, unk90, unk98, unkA0, unkA8, unkB0, unkB8;
    uint64_t unkC0, unkC8, unkD0, unkD8, unkE0, unkE8, unkF0, unkF8;
    uint64_t unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178;
    uint64_t unk180, unk188, unk190, unk198, unk1A0, unk1A8, unk1B0, unk1B8;
    uint64_t unk1C0, unk1C8, unk1D0, unk1D8, unk1E0, unk1E8, unk1F0, unk1F8;
    uint64_t unk200, unk208, unk210, unk218, unk220, unk228, unk230, unk238;
    uint64_t unk240, unk248, unk250, unk258, unk260, unk268, unk270, unk278;
    uint64_t unk280, unk288, unk290, unk298, unk2A0, unk2A8, unk2B0, unk2B8;
    uint64_t unk2C0, unk2C8;
    MovieRoot* pMovieRoot;
};

class Traits
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    VM* pVM;
};

namespace Instances {
namespace fl_display {

class Stage
{
public:
    void autoOrientsGet(bool& result);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "autoOrients" (property getter of the ActionScript class flash.display.Stage)
void Stage::autoOrientsGet(bool& result)
{
    result = pTraits->pVM->pMovieRoot->pMovieImpl->AutoOrients();
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Stage_autoOrientsGet

// @f4 0x142257350  Scaleform/gfx/as3/obj/display/as3_obj_display_graphics.cpp:149
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Graphics_beginFill {
// src: PC_PDB_2019 0x142257350 (function name, class names)
// src: PDB 1.10.155 (member names, parameter names, layouts, base class, Ptr's member and operator->)
namespace Scaleform
{
    namespace GFx
    {
        class DisplayObjectBase
        {
        public:
            // src: PC_PDB_2019 0x1421e84a0
            void SetDirtyFlag();
            // src: PC_PDB_2019 0x1421e71b0
            void InvalidateHitResult() const;
        };

        class DisplayObject : public DisplayObjectBase
        {
        };

        class DrawingContext
        {
        public:
            // src: PC_PDB_2019 0x142265e10
            void BeginSolidFill(unsigned int);
            // src: PC_PDB_2019 0x1422658b0
            bool AcquirePath(bool);
        };
    }

    template <class> class Ptr;

    template <>
    class Ptr<GFx::DrawingContext>
    {
    public:
        GFx::DrawingContext* operator->() const { return pObject; }

        GFx::DrawingContext* pObject;
    };

    namespace GFx
    {
        namespace AS3
        {
            class Value;

            namespace Instances
            {
                namespace fl_display
                {
                    class Graphics
                    {
                    public:
                        void beginFill(const Value& result, unsigned long color, double alpha);

                        uint8_t unknown000[0x40];
                        Ptr<DrawingContext> pDrawing;
                        DisplayObject* pDispObj;
                    };

                    void Graphics::beginFill(const Value& result, unsigned long color, double alpha)
                    {
                        pDispObj->SetDirtyFlag();
                        pDispObj->InvalidateHitResult();
                        pDrawing->AcquirePath(true);
                        pDrawing->BeginSolidFill(((unsigned int)(alpha * 255.0) << 24) | color);
                    }
                }
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Graphics_beginFill

// @f4 0x1422573b0  Scaleform/gfx/as3/obj/display/as3_obj_display_graphics.cpp:158
extern void Scaleform_GFx_AS3_Instances_fl_display_Graphics_CreateGradientHelper(uint64_t, uint32_t, uint64_t, uint64_t);
extern void Scaleform_GFx_DrawingContext_BeginFill(uint64_t);
extern uint64_t Scaleform_GFx_DrawingContext_CreateNewComplexFill(uint64_t);

void Scaleform_GFx_AS3_Instances_fl_display_Graphics_beginGradientFill(int64_t self,uint64_t result,uint32_t argc,uint64_t argv)
{
  uint64_t createNewComplexFill;

  createNewComplexFill = Scaleform_GFx_DrawingContext_CreateNewComplexFill((uint64_t)(*(uint64_t *)(self + 0x40)));
  Scaleform_GFx_AS3_Instances_fl_display_Graphics_CreateGradientHelper((uint64_t)(self), (uint32_t)(argc), (uint64_t)(argv), (uint64_t)(createNewComplexFill));
  Scaleform_GFx_DrawingContext_BeginFill((uint64_t)(*(uint64_t *)(self + 0x40)));
  return;
}

// @f4 0x142257400  Scaleform/gfx/as3/obj/display/as3_obj_display_bitmap.cpp:120
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Bitmap_bitmapDataGet_AS3_Obj_Display_All {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void Scaleform_GFx_AS3_Instances_fl_display_Bitmap_bitmapDataGet_SPtr(void*, Object*);

void* Scaleform_GFx_AS3_Instances_fl_display_Bitmap_bitmapDataGet_AS3_Obj_Display_All(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    Scaleform_GFx_AS3_Instances_fl_display_Bitmap_bitmapDataGet_SPtr(apArg1, apArg2);
    return apArg2;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Bitmap_bitmapDataGet_AS3_Obj_Display_All

// @f4 0x142257420  Scaleform/gfx/as3/obj/display/as3_obj_display_bitmap.cpp:60
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Bitmap_bitmapDataGet_SPtr {
struct BitmapData
{
    uint64_t base0;
    uint64_t base8;
    uint64_t base10;
    uint64_t base18;
    uint32_t RefCount;
};

struct SPtr
{
    BitmapData* pObject;
};

struct DisplayObject
{
    uint64_t base0;
    uint64_t base8;
    uint64_t base10;
    uint64_t base18;
    uint64_t base20;
    uint64_t base28;
    uint64_t base30;
    uint64_t base38;
    uint64_t base40;
    uint64_t base48;
    uint64_t base50;
    uint64_t base58;
    uint64_t base60;
    uint64_t base68;
};

void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(BitmapData*);

struct Bitmap
{
    DisplayObject base;
    SPtr pBitmapData;

    void Scaleform_GFx_AS3_Instances_fl_display_Bitmap_bitmapDataGet_SPtr(SPtr& result);
};

void Bitmap::Scaleform_GFx_AS3_Instances_fl_display_Bitmap_bitmapDataGet_SPtr(SPtr& result)
{
    SPtr* source = &pBitmapData;
    if (source == &result)
        return;

    BitmapData* sourceObject = source->pObject;
    if (sourceObject != 0)
        sourceObject->RefCount = (sourceObject->RefCount + 1) & 0x8fbfffffu;

    BitmapData* resultObject = result.pObject;
    if (resultObject != 0)
    {
        if (((uintptr_t)resultObject & 1) != 0)
            result.pObject = (BitmapData*)((uintptr_t)resultObject - 1);
        else if ((resultObject->RefCount & 0x3fffffu) != 0)
        {
            resultObject->RefCount = resultObject->RefCount - 1;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(resultObject);
        }
    }

    result.pObject = source->pObject;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Bitmap_bitmapDataGet_SPtr

// @f4 0x1422574a0  Scaleform/gfx/as3/obj/display/as3_obj_display_bitmap.cpp:67
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Bitmap_bitmapDataSet {
struct Bitmap {
    uint64_t unk00;
    uint64_t _pRCC;
    uint64_t pNext;
    uint64_t pPrev;
    uint64_t unk20;
    uint64_t pTraits;
    uint64_t DynAttrs;
    uint64_t pUserDataHolder;
    uint64_t VMRef;
    uint64_t pImpl_pObject;
    uint64_t unk50;
    uint64_t pLoaderInfo;
    void* unk60;
    uint64_t pReleaseProxy;
    void* unk70;
    void bitmapDataSet(void* unused, void* arg);
};

void Scaleform_GFx_AS3_SPtr_SetPtr_BitmapData(void* target, void* arg);
void Scaleform_GFx_AS3_AvmBitmap_SetResourceMovieDef(void* a, void* b);
void Scaleform_GFx_AS3_AvmBitmap_RecreateRenderNode(void* p);

void Bitmap::bitmapDataSet(void* result, void* value)
{
    Scaleform_GFx_AS3_SPtr_SetPtr_BitmapData((char*)this + 0x70, value);

    void* p60 = unk60;
    if (p60) {
        void* p70 = unk70;
        if (p70)
            p70 = *(void**)((char*)p70 + 0x50);
        Scaleform_GFx_AS3_AvmBitmap_SetResourceMovieDef(p60, p70);
    }

    void* p60b = unk60;
    if (p60b)
        Scaleform_GFx_AS3_AvmBitmap_RecreateRenderNode(p60b);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Bitmap_bitmapDataSet

// @f4 0x1422574f0  Scaleform/gfx/as3/obj/display/as3_obj_display_displayobject.cpp:220
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_blendModeGet {
namespace Scaleform
{

typedef unsigned __int64 UPInt;
typedef unsigned int     UInt32;
typedef int              SInt32;

namespace GFx
{

struct ASStringNode;
class ASStringManager;

// One buffer of the interned string table: the node's own bookkeeping comes
// first, its reference count sits at 0x18.
struct ASStringNode
{
    char   Pad00[0x18];
    SInt32 RefCount;        // 18

    void ReleaseNode();
};

// The interned string table: hands out the node that holds a constant string's
// bytes, and keeps a reference on it.
class ASStringManager
{
public:
    ASStringNode* CreateConstStringNode(const char* pstr, UPInt size, unsigned long flags);
};

class ASStringNodeHolder
{
public:
    ASStringNode* pNode;    // 00
};

// A counted string: the node it points at is released once its last user lets go.
class ASConstString : public ASStringNodeHolder
{
};

class ASString : public ASConstString
{
public:
    // Points str at the node of the constant bytes: the table's reference and the
    // string's own are taken before the previous node is let go.
    __forceinline static void SetConstString(ASString& str, ASStringManager* pmgr,
                                             const char* text, UPInt size)
    {
        ASStringNode* pnode = pmgr->CreateConstStringNode(text, size, 0);
        pnode->RefCount += 2;
        ASStringNode* pold = str.pNode;
        if (--pold->RefCount == 0)
            pold->ReleaseNode();
        str.pNode = pnode;
        if (--pnode->RefCount == 0)
            pnode->ReleaseNode();
    }
};

template<class T>
class Ptr
{
public:
    T* pObject;             // 00

    T* operator->() const { return pObject; }
};

// The display object a movie character draws: the virtual table is the one the
// AS side reads the mode through.
class DisplayObject
{
public:
    enum BlendModeType
    {
        Blend_None = 0,
        Blend_Normal,
        Blend_Layer,
        Blend_Multiply,
        Blend_Screen,
        Blend_Lighten,
        Blend_Darken,
        Blend_Difference,
        Blend_Add,
        Blend_Subtract,
        Blend_Invert,
        Blend_Alpha,
        Blend_Erase,
        Blend_Overlay,
        Blend_HardLight
    };

    virtual void vf00(); virtual void vf08(); virtual void vf10(); virtual void vf18();
    virtual void vf20(); virtual void vf28(); virtual void vf30(); virtual void vf38();
    virtual void vf40(); virtual void vf48(); virtual void vf50(); virtual void vf58();
    virtual void vf60(); virtual void vf68(); virtual void vf70();

    virtual BlendModeType GetBlendMode() const;     // 78
};

namespace AS3
{

class VM;

// The AS3 string manager of a movie: the interned string table hangs off it.
class StringManager
{
public:
    ASStringManager* GetASStringManager() const { return pASStringManager; }

    char             Pad00[0x208];
    ASStringManager* pASStringManager;      // 208
};

// The AS3 virtual machine: keeps the string manager the movie was made with.
class VM
{
public:
    char            Pad00[0x10];
    StringManager&  StringManagerRef;       // 10
};

// The AS3 runtime of one movie: owns the VM.
class ASVM
{
public:
    char Pad00[0x80];
    VM*  pVM;                               // 80
};

namespace Instances
{
namespace fl_events
{

// Base of every AS3 object that can dispatch an event: the movie's runtime comes
// first, then the class traits.
class EventDispatcher
{
public:
    char  Pad00[0x28];
    ASVM* pASVM;                            // 28
    char  Pad30[0x28];
};

} // namespace fl_events

namespace fl_display
{

class DisplayObject : public fl_events::EventDispatcher
{
public:
    char                     Pad58[0x08];   // pLoaderInfo
    Ptr<GFx::DisplayObject>  pDispObj;      // 60
    char                     Pad68[0x08];   // pReleaseProxy

    // The string manager of the movie this object lives in.
    ASStringManager* GetStringManager() const
    {
        return pASVM->pVM->StringManagerRef.GetASStringManager();
    }

    void blendModeGet(ASString& result);
};

// src: PC_PDB_2019 0x1422574f0
// The blend mode of the character as the AS3 name of that mode. A mode outside the
// enumerated set leaves the result untouched.
void DisplayObject::blendModeGet(ASString& result)
{
    const char* text;
    UPInt       size;

    switch (pDispObj->GetBlendMode())
    {
    case GFx::DisplayObject::Blend_None:
    case GFx::DisplayObject::Blend_Normal:
        size = 6;
        text = "normal";
        break;
    case GFx::DisplayObject::Blend_Layer:
        size = 5;
        text = "layer";
        break;
    case GFx::DisplayObject::Blend_Multiply:
        size = 8;
        text = "multiply";
        break;
    case GFx::DisplayObject::Blend_Screen:
        size = 6;
        text = "screen";
        break;
    case GFx::DisplayObject::Blend_Lighten:
        size = 7;
        text = "lighten";
        break;
    case GFx::DisplayObject::Blend_Darken:
        size = 6;
        text = "darken";
        break;
    case GFx::DisplayObject::Blend_Difference:
        size = 10;
        text = "difference";
        break;
    case GFx::DisplayObject::Blend_Add:
        size = 3;
        text = "add";
        break;
    case GFx::DisplayObject::Blend_Subtract:
        size = 8;
        text = "subtract";
        break;
    case GFx::DisplayObject::Blend_Invert:
        size = 6;
        text = "invert";
        break;
    case GFx::DisplayObject::Blend_Alpha:
        size = 5;
        text = "alpha";
        break;
    case GFx::DisplayObject::Blend_Erase:
        size = 5;
        text = "erase";
        break;
    case GFx::DisplayObject::Blend_Overlay:
        size = 7;
        text = "overlay";
        break;
    case GFx::DisplayObject::Blend_HardLight:
        size = 9;
        text = "hardlight";
        break;
    default:
        return;
    }

    ASString::SetConstString(result, GetStringManager(), text, size);
}

} // namespace fl_display
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_blendModeGet

// @f4 0x1422576a0  Scaleform/gfx/as3/obj/display/as3_obj_display_displayobject.cpp:275
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_blendModeSet {
struct Table
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
    void* unk78;
    void (*unk80)(void* inner, int value);
};

struct DisplayObject
{
    Table* table;
};

struct Owner
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    DisplayObject* inner;
};

uint32_t Scaleform_GFx_AS3_Classes_fl_display_BlendMode_GetBlendMode(void* arg);

void Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_blendModeSet(Owner* owner, void* result, void* arg2)
{
    DisplayObject* inner = owner->inner;
    Table* table = inner->table;

    uint32_t value = Scaleform_GFx_AS3_Classes_fl_display_BlendMode_GetBlendMode(arg2);
    table->unk80(inner, (int)value);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_blendModeSet

// @f4 0x1422576e0  Scaleform/gfx/as3/obj/display/as3_obj_display_sprite.cpp:81
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Sprite_buttonModeGet {
namespace Scaleform {
namespace GFx {

// The ActionScript part of a sprite, stored behind the object on the stage.
class AvmSprite
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60;
    uint8_t buttonFlags;
};

// The object on the stage that belongs to the ActionScript object.
class DisplayObject
{
public:
    const AvmSprite* GetSprite() const { return reinterpret_cast<const AvmSprite*>(reinterpret_cast<const uint32_t*>(this) + avmObjectOffset); }

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60;
    uint32_t unk68;
    uint8_t unk6C;
    uint8_t avmObjectOffset;
};

namespace AS3 {

namespace Instances {
namespace fl_display {

class Sprite
{
public:
    void buttonModeGet(bool& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58;
    DisplayObject* pDispObj;
};

// src: STRING "buttonMode" (property getter of the ActionScript class flash.display.Sprite)
void Sprite::buttonModeGet(bool& result)
{
    if (!pDispObj)
    {
        result = false;
        return;
    }
    result = (pDispObj->GetSprite()->buttonFlags & 1) != 0;
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Sprite_buttonModeGet

// @f4 0x142257700  Scaleform/gfx/as3/obj/display/as3_obj_display_sprite.cpp:91
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Sprite_buttonModeSet {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

struct Sprite;
struct Object2;
struct Object3;

struct Sprite
{
    uint8_t pad0[0x60];
    Object2* m60; // +0x60
    void* buttonModeSet(void* apArg2, bool apArg3);
};

struct Object2
{
    uint8_t pad0[0x6d];
    unsigned char m6d; // +0x6d
};

struct Object3
{
    uint8_t pad0[0x68];
    unsigned char m68; // +0x68
};


void* Sprite::buttonModeSet(void* result, bool apArg3)
{
    Object3* value;
    if (m60 == 0)
    {
        value = 0;
    }
    else
    {
        value = (Object3*)((uint8_t*)m60 + ((unsigned __int64)(unsigned int)m60->m6d) * 4);
    }
    if (apArg3 != 0)
    {
        value->m68 |= 1;
        return value;
    }
    value->m68 &= -2;
    return value;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Sprite_buttonModeSet

// @f4 0x142257730  Scaleform/gfx/as3/obj/display/as3_obj_display_loaderinfo.cpp:321
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_LoaderInfo_bytesGet_AS3_Obj_Display_All {
namespace Scaleform { namespace GFx { namespace AS3 {

namespace Instances { namespace fl_utils { class ByteArray; } }

struct StringConst { char d[8]; };
extern StringConst str_The_method_LoaderInfo_bytesGet_is_not_im;

class ErrorHandler {
public:
    virtual void v0();
    virtual void ThrowError(int code, const StringConst* msg);   // src: reasoned
};

struct ErrorOwner {
    char pad[0x20];
    ErrorHandler* handler;
};

struct VMData {
    char pad[0x80];
    ErrorOwner* owner;
};

template <class T>
class SPtr {
public:
    T* pObject;
};

namespace Instances { namespace fl_display {

class LoaderInfo {
public:
    SPtr<fl_utils::ByteArray> bytesGet();

    char pad[0x28];
    VMData* vm;
};

// src: PDB
SPtr<fl_utils::ByteArray> LoaderInfo::bytesGet()
{
    SPtr<fl_utils::ByteArray> result;
    result.pObject = 0;
    vm->owner->handler->ThrowError(2, &str_The_method_LoaderInfo_bytesGet_is_not_im);
    return result;
}

}}

}}}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_LoaderInfo_bytesGet_AS3_Obj_Display_All

// @f4 0x142257770  Scaleform/gfx/as3/obj/display/as3_obj_display_loaderinfo.cpp:121
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_LoaderInfo_bytesGet_SPtr {
namespace Scaleform {
namespace GFx {

// The player's user interface object: takes the messages for the ActionScript programmer.
class FlashUI
{
public:
    enum OutputMessageType { Output_Message, Output_Error, Output_Warning };

    virtual ~FlashUI();
    virtual void Output(OutputMessageType type, const char* message);
};

namespace AS3 {

template <class T> class SPtr;

class VM
{
public:
    uint64_t unk00, unk08, unk10, unk18;
    FlashUI* pUI;
};

// Type information of an ActionScript object.
class Traits
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    VM* pVM;
};

namespace Instances {
namespace fl_utils { class ByteArray; }
namespace fl_display {

class LoaderInfo
{
public:
    void bytesGet(SPtr<fl_utils::ByteArray>& result);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method LoaderInfo::bytesGet() is not implemented"
void LoaderInfo::bytesGet(SPtr<fl_utils::ByteArray>&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method LoaderInfo::bytesGet() is not implemented\n");
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_LoaderInfo_bytesGet_SPtr

// @f4 0x1422577a0  Scaleform/gfx/as3/obj/display/as3_obj_display_loaderinfo.cpp:128
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_LoaderInfo_bytesLoadedGet {
struct SubObject
{
    uint8_t unk00[0xf4];
    uint32_t value;
};

struct DisplayObjectBase
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
    virtual void unkc0();
    virtual void unkc8();
    virtual void unkd0();
    virtual void unkd8();
    virtual void unke0();
    virtual void unke8();
    virtual void unkf0();
    virtual void unkf8();
    virtual void unk100();
    virtual void unk108();
    virtual void unk110();
    virtual void unk118();
    virtual void unk120();
    virtual void unk128();
    virtual void unk130();
    virtual void unk138();
    virtual void unk140();
    virtual void unk148();
    virtual void unk150();
    virtual void unk158();
    virtual void unk160();
    virtual void unk168();
    virtual void unk170();
    virtual void unk178();
    virtual void unk180();
    virtual void unk188();
    virtual void unk190();
    virtual void unk198();
    virtual void unk1a0();
    virtual void unk1a8();
    virtual void unk1b0();
    virtual void unk1b8();
    virtual void unk1c0();
    virtual void unk1c8();
    virtual void unk1d0();
    virtual void unk1d8();
    virtual void unk1e0();
    virtual void unk1e8();
    virtual void unk1f0();
    virtual void unk1f8();
    virtual void unk200();
    virtual void unk208();
    virtual DisplayObjectBase* unk210();

    uint8_t field08[0x30];
    SubObject* sub;
};

struct Source
{
    uint8_t unk00[0x58];
    uint32_t value;
};

void *Scaleform_GFx_AS3_Instances_fl_display_LoaderInfo_GetContentDispObj(void *arg);

void Scaleform_GFx_AS3_Instances_fl_display_LoaderInfo_bytesLoadedGet(void *arg, uint32_t *out)
{
    if (Scaleform_GFx_AS3_Instances_fl_display_LoaderInfo_GetContentDispObj(arg) != 0)
    {
        DisplayObjectBase *obj = (DisplayObjectBase *)Scaleform_GFx_AS3_Instances_fl_display_LoaderInfo_GetContentDispObj(arg);
        DisplayObjectBase *result = obj->unk210();
        *out = result->sub->value;
    }
    else
    {
        *out = ((Source *)arg)->value;
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_LoaderInfo_bytesLoadedGet

// @f4 0x142257800  Scaleform/gfx/as3/obj/display/as3_obj_display_loaderinfo.cpp:138
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_LoaderInfo_bytesTotalGet {
struct DisplayObjectBase;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct LoaderInfo;

struct DisplayObjectBase
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual Object2* vf66();
};

struct Object2
{
    uint8_t pad0[0x38];
    Object3* m38; // +0x38
};

struct Object3
{
    uint8_t pad0[0x18];
    Object4* m18; // +0x18
};

struct Object4
{
    uint8_t pad0[0x40];
    Object5* m40; // +0x40
};

struct Object5
{
    uint8_t pad0[0x50];
    int m50; // +0x50
};

struct Object6
{
    int m0; // +0x0
};

struct LoaderInfo
{
    uint8_t pad0[0x5c];
    int m5c; // +0x5c
    void bytesTotalGet(Object6* apArg2);
};

DisplayObjectBase* Scaleform_GFx_AS3_Instances_fl_display_LoaderInfo_GetContentDispObj(void*);

void LoaderInfo::bytesTotalGet(Object6* apArg2)
{
    DisplayObjectBase* result = Scaleform_GFx_AS3_Instances_fl_display_LoaderInfo_GetContentDispObj(this);
    if (result != 0)
    {
        DisplayObjectBase* result2 = Scaleform_GFx_AS3_Instances_fl_display_LoaderInfo_GetContentDispObj(this);
        Object2* result3 = result2->vf66();
        apArg2->m0 = result3->m38->m18->m40->m50;
        return;
    }
    apArg2->m0 = m5c;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_LoaderInfo_bytesTotalGet

// @f4 0x142257860  Scaleform/gfx/as3/obj/display/as3_obj_display_displayobject.cpp:285
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_cacheAsBitmapGet {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

struct DisplayObjectBase
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual void unknown0a8();
    virtual void unknown0b0();
    virtual void unknown0b8();
    virtual void unknown0c0();
    virtual void unknown0c8();
    virtual void unknown0d0();
    virtual void unknown0d8();
    virtual void unknown0e0();
    virtual void unknown0e8();
    virtual void unknown0f0();
    virtual void unknown0f8();
    virtual void unknown100();
    virtual void unknown108();
    virtual void unknown110();
    virtual void unknown118();
    virtual void unknown120();
    virtual void unknown128();
    virtual void unknown130();
    virtual void unknown138();
    virtual void unknown140();
    virtual void unknown148();
    virtual void unknown150();
    virtual void unknown158();
    virtual void unknown160();
    virtual void unknown168();
    virtual void unknown170();
    virtual void unknown178();
    virtual void unknown180();
    virtual void unknown188();
    virtual void unknown190();
    virtual void unknown198();
    virtual void unknown1a0();
    virtual void unknown1a8();
    virtual void unknown1b0();
    virtual void unknown1b8();
    virtual void unknown1c0();
    virtual void* unknown1c8();
};

struct DisplayObject
{
    uint8_t unknown000[0x60];
    DisplayObjectBase* unknown060;
    void cacheAsBitmapGet(bool& result);
};

void DisplayObject::cacheAsBitmapGet(bool& result)
{
    result = unknown060->unknown1c8() != nullptr;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_cacheAsBitmapGet

// @f4 0x142257890  Scaleform/gfx/as3/obj/display/as3_obj_display_displayobject.cpp:294
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_cacheAsBitmapSet {
namespace Scaleform {
namespace GFx {

// The object on the stage that belongs to the ActionScript object.
class DisplayObjectBase
{
public:
    virtual void unkSlot00(); virtual void unkSlot01(); virtual void unkSlot02(); virtual void unkSlot03();
    virtual void unkSlot04(); virtual void unkSlot05(); virtual void unkSlot06(); virtual void unkSlot07();
    virtual void unkSlot08(); virtual void unkSlot09(); virtual void unkSlot0A(); virtual void unkSlot0B();
    virtual void unkSlot0C(); virtual void unkSlot0D(); virtual void unkSlot0E(); virtual void unkSlot0F();
    virtual void unkSlot10(); virtual void unkSlot11(); virtual void unkSlot12(); virtual void unkSlot13();
    virtual void unkSlot14(); virtual void unkSlot15(); virtual void unkSlot16(); virtual void unkSlot17();
    virtual void unkSlot18(); virtual void unkSlot19(); virtual void unkSlot1A(); virtual void unkSlot1B();
    virtual void unkSlot1C(); virtual void unkSlot1D(); virtual void unkSlot1E(); virtual void unkSlot1F();
    virtual void unkSlot20(); virtual void unkSlot21(); virtual void unkSlot22(); virtual void unkSlot23();
    virtual void unkSlot24(); virtual void unkSlot25(); virtual void unkSlot26(); virtual void unkSlot27();
    virtual void unkSlot28(); virtual void unkSlot29(); virtual void unkSlot2A(); virtual void unkSlot2B();
    virtual void unkSlot2C(); virtual void unkSlot2D(); virtual void unkSlot2E(); virtual void unkSlot2F();
    virtual void unkSlot30(); virtual void unkSlot31(); virtual void unkSlot32(); virtual void unkSlot33();
    virtual void unkSlot34(); virtual void unkSlot35(); virtual void unkSlot36();
    virtual void SetCacheAsBitmap(bool value);
};

namespace AS3 {

class Value;

namespace Instances {
namespace fl_display {

class DisplayObject
{
public:
    void cacheAsBitmapSet(const Value& result, bool value);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58;
    DisplayObjectBase* pDispObj;
};

// src: STRING "cacheAsBitmap" (property setter of the ActionScript class flash.display.DisplayObject)
void DisplayObject::cacheAsBitmapSet(const Value&, bool value)
{
    pDispObj->SetCacheAsBitmap(value);
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_cacheAsBitmapSet

// @f4 0x1422578b0  Scaleform/gfx/as3/obj/display/as3_obj_display_loaderinfo.cpp:148
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_LoaderInfo_childAllowsParentGet {
namespace Scaleform {
namespace GFx {

// The player's user interface object: takes the messages for the ActionScript programmer.
class FlashUI
{
public:
    enum OutputMessageType { Output_Message, Output_Error, Output_Warning };

    virtual ~FlashUI();
    virtual void Output(OutputMessageType type, const char* message);
};

namespace AS3 {

class VM
{
public:
    uint64_t unk00, unk08, unk10, unk18;
    FlashUI* pUI;
};

// Type information of an ActionScript object.
class Traits
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    VM* pVM;
};

namespace Instances {
namespace fl_display {

class LoaderInfo
{
public:
    void childAllowsParentGet(bool& result);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method LoaderInfo::childAllowsParentGet() is not implemented"
void LoaderInfo::childAllowsParentGet(bool&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method LoaderInfo::childAllowsParentGet() is not implemented\n");
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_LoaderInfo_childAllowsParentGet

// @f4 0x1422578e0  Scaleform/gfx/as3/obj/display/as3_obj_display_loaderinfo.cpp:155
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_LoaderInfo_childSandboxBridgeGet {
namespace Scaleform {
namespace GFx {

// The player's user interface object: takes the messages for the ActionScript programmer.
class FlashUI
{
public:
    enum OutputMessageType { Output_Message, Output_Error, Output_Warning };

    virtual ~FlashUI();
    virtual void Output(OutputMessageType type, const char* message);
};

namespace AS3 {

template <class T> class SPtr;

class VM
{
public:
    uint64_t unk00, unk08, unk10, unk18;
    FlashUI* pUI;
};

// Type information of an ActionScript object.
class Traits
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    VM* pVM;
};

namespace Instances {
namespace fl { class Object; }
namespace fl_display {

class LoaderInfo
{
public:
    void childSandboxBridgeGet(SPtr<fl::Object>& result);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method LoaderInfo::childSandboxBridgeGet() is not implemented"
void LoaderInfo::childSandboxBridgeGet(SPtr<fl::Object>&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method LoaderInfo::childSandboxBridgeGet() is not implemented\n");
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_LoaderInfo_childSandboxBridgeGet

// @f4 0x142257910  Scaleform/gfx/as3/obj/display/as3_obj_display_loaderinfo.cpp:162
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_LoaderInfo_childSandboxBridgeSet {
namespace Scaleform {
namespace GFx {

// The player's user interface object: takes the messages for the ActionScript programmer.
class FlashUI
{
public:
    enum OutputMessageType { Output_Message, Output_Error, Output_Warning };

    virtual ~FlashUI();
    virtual void Output(OutputMessageType type, const char* message);
};

namespace AS3 {

class Value;

class VM
{
public:
    uint64_t unk00, unk08, unk10, unk18;
    FlashUI* pUI;
};

// Type information of an ActionScript object.
class Traits
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    VM* pVM;
};

namespace Instances {
namespace fl_display {

class LoaderInfo
{
public:
    void childSandboxBridgeSet(const Value& result, const Value& value);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method LoaderInfo::childSandboxBridgeSet() is not implemented"
void LoaderInfo::childSandboxBridgeSet(const Value&, const Value&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method LoaderInfo::childSandboxBridgeSet() is not implemented\n");
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_LoaderInfo_childSandboxBridgeSet

// @f4 0x142257940  Scaleform/gfx/as3/obj/display/as3_obj_display_graphics.cpp:173
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Graphics_clear {
struct Graphics;

struct Graphics
{
    uint8_t pad0[0x40];
    void* m40; // +0x40
    void* m48; // +0x48
    void clear();
};

void Scaleform_GFx_DisplayObjectBase_InvalidateHitResult(void*);
void Scaleform_GFx_DisplayObjectBase_SetDirtyFlag(void*);
void Scaleform_GFx_DrawingContext_Clear(void*);

void Graphics::clear()
{
    Scaleform_GFx_DrawingContext_Clear(m40);
    Scaleform_GFx_DisplayObjectBase_InvalidateHitResult(m48);
    Scaleform_GFx_DisplayObjectBase_SetDirtyFlag(m48);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Graphics_clear

// @f4 0x142257970  Scaleform/gfx/as3/obj/display/as3_obj_display_bitmapdata.h:275
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_BitmapData_clone_AS3_Obj_Display_All {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void Scaleform_GFx_AS3_Instances_fl_display_BitmapData_clone_SPtr(void*, Object*);

void* Scaleform_GFx_AS3_Instances_fl_display_BitmapData_clone_AS3_Obj_Display_All(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    Scaleform_GFx_AS3_Instances_fl_display_BitmapData_clone_SPtr(apArg1, apArg2);
    return apArg2;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_BitmapData_clone_AS3_Obj_Display_All

// @f4 0x142257990  Scaleform/gfx/as3/obj/display/as3_obj_display_bitmapdata.cpp:339
// src: PC_PDB_2019 0x142257990 (declaration types; members are read and written at byte offsets)

extern uint8_t Scaleform_GFx_AS3_Instances_fl_display_BitmapData_vftable[];
uint8_t* Scaleform_GFx_AS3_Traits_Alloc(uint8_t*);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(uint8_t*);
void Scaleform_GFx_AS3_Instances_fl_Object_ctor_InstanceTraits(uint8_t*, uint8_t*);

void Scaleform_GFx_AS3_Instances_fl_display_BitmapData_clone_SPtr(uint8_t* self, uint8_t* result)
{
    uint8_t* v0;
    uint8_t* v1;
    uint64_t t0;
    uint8_t* alloc;
    uint64_t t2;
    t0 = *(uint64_t*)(self + 0x28);
    alloc = Scaleform_GFx_AS3_Traits_Alloc((uint8_t*)t0);
    if (((uint64_t)alloc != (uint64_t)0)) {
        Scaleform_GFx_AS3_Instances_fl_Object_ctor_InstanceTraits(alloc, (uint8_t*)t0);
        *(uint64_t*)(alloc) = (uint64_t)Scaleform_GFx_AS3_Instances_fl_display_BitmapData_vftable;
        *(uint64_t*)(alloc + 0x40) = (uint64_t)0;
        *(uint64_t*)(alloc + 0x48) = (uint64_t)0;
        *(uint64_t*)(alloc + 0x50) = (uint64_t)0;
        *(uint64_t*)(alloc + 0x58) = (uint64_t)0;
        ((uint8_t*)(alloc + 0x60))[0] = (uint8_t)0x1;
        *(uint32_t*)(alloc + 0x64) = 0;
        v0 = 0;
        v1 = alloc;
    } else {
        v0 = 0;
        v1 = 0;
    }
    t2 = *(uint64_t*)(result);
    if (((uint64_t)v1 != t2)) {
        if ((t2 != (uint64_t)0)) {
            if (((uint8_t)((uint8_t)t2 & (uint8_t)0x1) != (uint8_t)0x0)) {
                *(uint64_t*)(result) = (t2 + 0xffffffffffffffffull);
            } else {
                if (((*(uint32_t*)((uint8_t*)(uint8_t*)t2 + 0x20) & 0x3fffff) != 0)) {
                    *(uint32_t*)((uint8_t*)(uint8_t*)t2 + 0x20) = (*(uint32_t*)((uint8_t*)(uint8_t*)t2 + 0x20) - 1);
                    Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal((uint8_t*)t2);
                }
            }
        }
        *(uint64_t*)(result) = (uint64_t)v1;
    }
    *(uint32_t*)((uint8_t*)(uint8_t*)*(uint64_t*)(result) + 0x58) = *(uint32_t*)(self + 0x58);
    *(uint32_t*)((uint8_t*)(uint8_t*)*(uint64_t*)(result) + 0x5c) = *(uint32_t*)(self + 0x5c);
    *(uint8_t*)((uint8_t*)(uint8_t*)*(uint64_t*)(result) + 0x60) = (uint8_t)*(uint8_t*)(self + 0x60);
    *(uint32_t*)((uint8_t*)(uint8_t*)*(uint64_t*)(result) + 0x64) = *(uint32_t*)(self + 0x64);
}

// @f4 0x142257a60  Scaleform/gfx/as3/obj/display/as3_obj_display_loader.cpp:96
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Loader_close {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

struct Loader;
struct Object2;
struct Object3;

struct Loader
{
    uint8_t pad0[0x28];
    Object2* m28; // +0x28
    void close();
};

struct Object2
{
    uint8_t pad0[0x80];
    Object3* m80; // +0x80
};

struct Object3
{
    uint8_t pad0[0x2d0];
    void* m2d0; // +0x2d0
};

void Scaleform_GFx_AS3_MovieRoot_UnloadMovie(void*, Loader*, int, int);

void Loader::close()
{
    Scaleform_GFx_AS3_MovieRoot_UnloadMovie(m28->m80->m2d0, this, 0, 0);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Loader_close

// @f4 0x142257e00  Scaleform/gfx/as3/obj/display/as3_obj_display_displayobjectcontainer.cpp:224
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_DisplayObjectContainer_contains {
struct Traits
{
    uint8_t unk00[0x80];
    void* unk80;
};

struct DisplayObjectContainer
{
    uint8_t unk00[0x28];
    Traits* holder;
    uint8_t unk30[0x30];
    void* unk60;
};

struct DisplayObject
{
    uint8_t unk00[0x60];
    void* unk60;
};

struct RefCounted
{
    uint8_t unk00[0x18];
    int32_t refCount;
};

struct Local
{
    uint8_t unk00[8];
    RefCounted* refCounted;
};

void* Scaleform_GFx_AS3_VM_Error_ctor(Local* local, int id, void* context);
void Scaleform_GFx_AS3_VM_ThrowTypeError(void* context, void* data);
void Scaleform_GFx_ASStringNode_ReleaseNode(RefCounted* ref);
bool Scaleform_GFx_DisplayObjContainer_Contains(void* a, void* b);

void Scaleform_GFx_AS3_Instances_fl_display_DisplayObjectContainer_contains(DisplayObjectContainer* manager, bool* result, DisplayObject* child)
{
    if (child == 0)
    {
        Local local;
        void* context = manager->holder->unk80;
        void* data = Scaleform_GFx_AS3_VM_Error_ctor(&local, 0x7d7, context);
        Scaleform_GFx_AS3_VM_ThrowTypeError(context, data);
        RefCounted* ref = local.refCounted;
        if (--ref->refCount == 0)
            Scaleform_GFx_ASStringNode_ReleaseNode(ref);
    }
    else
    {
        *result = Scaleform_GFx_DisplayObjContainer_Contains(manager->unk60, child->unk60);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_DisplayObjectContainer_contains

// @f4 0x142257e60  Scaleform/gfx/as3/obj/display/as3_obj_display_loader.cpp:189
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Loader_contentGet_AS3_Obj_Display_All {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0x60];
    Object3* m60; // +0x60
};

struct Object3
{
    uint8_t pad0[0xe0];
    unsigned int me0; // +0xe0
};

void Scaleform_GFx_AS3_Instances_fl_display_DisplayObjectContainer_getChildAt_SPtr(Object2*, Object*, int);

Object* Scaleform_GFx_AS3_Instances_fl_display_Loader_contentGet_AS3_Obj_Display_All(Object2* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    if (apArg1->m60->me0 > 0)
    {
        Scaleform_GFx_AS3_Instances_fl_display_DisplayObjectContainer_getChildAt_SPtr(apArg1, apArg2, 0);
    }
    return apArg2;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Loader_contentGet_AS3_Obj_Display_All

// @f4 0x142257e90  Scaleform/gfx/as3/obj/display/as3_obj_display_loader.cpp:79
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Loader_contentGet_SPtr {
// src: PC_PDB_2019 0x142257e90

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <unsigned int N>
class RefCountBaseGC {
    unsigned char pad_[0x20];
    unsigned int refCount_;
    void ReleaseInternal() const;
    template <class T> friend class SPtr;
};

namespace Instances {
namespace fl_display {

class DisplayObject;
class DisplayObjectContainer;
class Loader;

} // namespace fl_display
} // namespace Instances

template <class T>
class SPtr {
public:
    T* pObject;

    ~SPtr() {
        T* p = pObject;
        if (!p)
            return;
        if ((uintptr_t)p & 1) {
            pObject = (T*)((unsigned char*)p - 1);
            return;
        }
        if (p->refCount_ & 0x3fffff) {
            --p->refCount_;
            p->ReleaseInternal();
        }
    }

    void Clear() {
        if (pObject) {
            this->~SPtr();
            pObject = 0;
        }
    }
};

namespace Instances {
namespace fl_display {

class DisplayObject : public RefCountBaseGC<328> {
};

struct CharObj {
    char pad_[0xe0];
    unsigned int numChildren;
};

class DisplayObjectContainer {
public:
    char pad_[0x60];
    CharObj* pDispObj;

    void getChildAt(SPtr<DisplayObject>& result, long index);
};

class Loader : public DisplayObjectContainer {
public:
    void contentGet(SPtr<DisplayObject>& result);
};

void Loader::contentGet(SPtr<DisplayObject>& result) {
    if (pDispObj->numChildren > 0) {
        getChildAt(result, 0);
    } else {
        result.Clear();
    }
}

} // namespace fl_display
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Loader_contentGet_SPtr

// @f4 0x142257f00  Scaleform/gfx/as3/obj/display/as3_obj_display_loaderinfo.cpp:327
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_LoaderInfo_contentGet_AS3_Obj_Display_All {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void Scaleform_GFx_AS3_Instances_fl_display_LoaderInfo_contentGet_SPtr(void*, Object*);

void* Scaleform_GFx_AS3_Instances_fl_display_LoaderInfo_contentGet_AS3_Obj_Display_All(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    Scaleform_GFx_AS3_Instances_fl_display_LoaderInfo_contentGet_SPtr(apArg1, apArg2);
    return apArg2;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_LoaderInfo_contentGet_AS3_Obj_Display_All

// @f4 0x142257f20  Scaleform/gfx/as3/obj/display/as3_obj_display_loaderinfo.cpp:169
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_LoaderInfo_contentGet_SPtr {
struct DisplayObject
{
    uint64_t unk00;
    uint64_t _pRCC;
    uint64_t pNext;
    uint64_t pPrev;
    uint32_t flags;
};

struct LoaderInfo
{
    uint64_t unk00;
    uint64_t _pRCC;
    uint64_t pNext;
    uint64_t pPrev;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    DisplayObject* ptr;
    void contentGet(DisplayObject** target);
};

void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(DisplayObject* object);

void LoaderInfo::contentGet(DisplayObject** result)
{
    DisplayObject* const* slot = &ptr;
    if (slot == result)
        return;

    DisplayObject* old = ptr;
    if (old != 0)
        old->flags = (old->flags + 1) & 0x8fbfffff;

    DisplayObject* incoming = *result;
    if (incoming != 0)
    {
        if ((uintptr_t)incoming & 1)
        {
            *result = (DisplayObject*)((uintptr_t)incoming - 1);
        }
        else if ((incoming->flags & 0x3fffff) != 0)
        {
            incoming->flags = incoming->flags - 1;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(incoming);
        }
    }

    *result = ptr;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_LoaderInfo_contentGet_SPtr

// @f4 0x142257fa0  Scaleform/gfx/as3/obj/display/as3_obj_display_loader.cpp:195
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Loader_contentLoaderInfoGet_AS3_Obj_Display_All {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void Scaleform_GFx_AS3_Instances_fl_display_Loader_contentLoaderInfoGet_SPtr(void*, Object*);

void* Scaleform_GFx_AS3_Instances_fl_display_Loader_contentLoaderInfoGet_AS3_Obj_Display_All(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    Scaleform_GFx_AS3_Instances_fl_display_Loader_contentLoaderInfoGet_SPtr(apArg1, apArg2);
    return apArg2;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Loader_contentLoaderInfoGet_AS3_Obj_Display_All

// @f4 0x142257fc0  Scaleform/gfx/as3/obj/display/as3_obj_display_loader.cpp:89
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Loader_contentLoaderInfoGet_SPtr {
namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int Stat>
class RefCountBaseGC
{
public:
    void AddRef() throw()
    {
        RefCount++;
        RefCount &= 0x8fbfffff;
    }
private:
    template <class T> friend class SPtr;
    void ReleaseInternal() const throw();
public:
    char pad00[0x20];
    uint32_t RefCount;       // 0x20
};
typedef RefCountBaseGC<328> RefObject;

template <class T>
class SPtr
{
public:
    void Release() throw()
    {
        T* p = pObject;
        if (p)
        {
            if ((uintptr_t)p & 1)
                pObject = (T*)((char*)p - 1);
            else
            {
                uint32_t bits = p->RefCount;
                if (bits & 0x3fffff)
                {
                    p->RefCount = bits - 1;
                    p->ReleaseInternal();
                }
            }
        }
    }
    SPtr& operator=(const SPtr& other) throw()
    {
        if (&other != this)
        {
            if (other.pObject)
                other.pObject->AddRef();
            Release();
            pObject = other.pObject;
        }
        return *this;
    }
    T* pObject;
};

namespace Instances { namespace fl_display {

class LoaderInfo : public RefObject
{
};

class DisplayObjectContainer
{
public:
    char pad[0x78];
};

class Loader : public DisplayObjectContainer
{
public:
    void contentLoaderInfoGet(SPtr<LoaderInfo>& result);
    SPtr<LoaderInfo> pContentLoaderInfo;    // 0x78
};

// src: PC_PDB_2019 0x142257fc0
void Loader::contentLoaderInfoGet(SPtr<LoaderInfo>& result)
{
    result = pContentLoaderInfo;
}

} }

}}}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Loader_contentLoaderInfoGet_SPtr

// @f4 0x142258110  Scaleform/gfx/as3/obj/display/as3_obj_display_interactiveobject.cpp:69
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_InteractiveObject_contextMenuGet {
struct Object
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t flags;
};

struct InteractiveObject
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
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    Object* ptr;
    void contextMenuGet(Object** target);
};

void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(Object* object);

void InteractiveObject::contextMenuGet(Object** result)
{
    Object* const* slot = &ptr;
    if (slot == result)
        return;

    Object* old = ptr;
    if (old != 0)
        old->flags = (old->flags + 1) & 0x8fbfffff;

    Object* incoming = *result;
    if (incoming != 0)
    {
        if ((uintptr_t)incoming & 1)
        {
            *result = (Object*)((uintptr_t)incoming - 1);
        }
        else if ((incoming->flags & 0x3fffff) != 0)
        {
            incoming->flags = incoming->flags - 1;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(incoming);
        }
    }

    *result = ptr;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_InteractiveObject_contextMenuGet

// @f4 0x142258190  Scaleform/gfx/as3/obj/display/as3_obj_display_interactiveobject.cpp:76
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_InteractiveObject_contextMenuSet {
namespace Scaleform {
namespace GFx {

struct ASStringNode
{
    void ReleaseNode() throw();
    char pad[0x18];
    int RefCount;       // 0x18
};

namespace AS3 {

class Traits
{
public:
    char pad[0x70];
    uint8_t TraitsFlags;        // 0x70
};

class Value
{
public:
    uint32_t Flags;             // 0x00
    char pad04[0x0c];
    void* pObject;              // 0x10
    char pad18[8];
    bool IsObject() const { uint32_t kind = Flags & 0x1f; return kind >= 12 && kind <= 15; }
};

template <class T>
class SPtr
{
public:
    SPtr& SetPtr(T* p) throw();
    T* pObject;
};

class VM
{
public:
    enum ErrorID { eNullPointerError = 0x40a };

    class Error
    {
    public:
        Error(ErrorID id, VM& vm) throw();
        ~Error() throw() { ASStringNode* node = Message; if (--node->RefCount == 0) node->ReleaseNode(); }
        ErrorID Id;                 // 0x00
        ASStringNode* Message;      // 0x08
    };

    Traits& GetValueTraits(const Value& value) const throw();
    void ThrowUninitializedError(const Error& err) throw();
};

struct VMHolder
{
    char pad[0x80];
    VM* vm;                         // 0x80
};

namespace Instances {
namespace fl {
class Object
{
public:
    char pad00[0x28];
    VMHolder* pTraits;              // 0x28
    VM& GetVM() { return *pTraits->vm; }
};
}

namespace fl_display {

class DisplayObject : public fl::Object
{
public:
    char pad30[0x70 - 0x30];
};

class InteractiveObject : public DisplayObject
{
public:
    void contextMenuSet(const Value& result, const Value& value);
    SPtr<fl::Object> pContextMenu;      // 0x70
};

// src: PC_PDB_2019 0x142258190
void InteractiveObject::contextMenuSet(const Value& result, const Value& value)
{
    if (value.IsObject())
    {
        Traits& traits = GetVM().GetValueTraits(value);
        if ((uint8_t)(~(traits.TraitsFlags >> 5) & 1))
        {
            pContextMenu.SetPtr((fl::Object*)value.pObject);
            return;
        }
    }
    VM& vm = GetVM();
    vm.ThrowUninitializedError(VM::Error(VM::eNullPointerError, vm));
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_InteractiveObject_contextMenuSet

// @f4 0x1422585e0  Scaleform/gfx/as3/obj/display/as3_obj_display_graphicspath.cpp:79
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_GraphicsPath_cubicCurveTo {
// src: PC_PDB_2019 0x1422585e0 (function name, class names)
// src: PDB 1.10.155 (member names, parameter names, layouts, SPtr's member and operator->)
namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            class Value;

            namespace Instances
            {
                namespace fl_vec
                {
                    class Vector_double
                    {
                    public:
                        // src: PC_PDB_2019 0x142253fe0
                        void PushBack(double);
                    };

                    class Vector_int
                    {
                    public:
                        // src: PC_PDB_2019 0x142254070
                        void PushBack(long);
                    };
                }
            }

            template <class> class SPtr;

            template <>
            class SPtr<Instances::fl_vec::Vector_int>
            {
            public:
                Instances::fl_vec::Vector_int* operator->() const { return pObject; }

                Instances::fl_vec::Vector_int* pObject;
            };

            template <>
            class SPtr<Instances::fl_vec::Vector_double>
            {
            public:
                Instances::fl_vec::Vector_double* operator->() const { return pObject; }

                Instances::fl_vec::Vector_double* pObject;
            };

            namespace Instances
            {
                namespace fl_display
                {
                    class GraphicsPath
                    {
                    public:
                        void cubicCurveTo(const Value& result, double controlX1, double controlY1, double controlX2,
                                          double controlY2, double anchorX, double anchorY);

                        uint8_t unknown000[0x40];
                        SPtr<fl_vec::Vector_int> commands;
                        SPtr<fl_vec::Vector_double> data;
                    };

                    void GraphicsPath::cubicCurveTo(const Value& result, double controlX1, double controlY1,
                                                    double controlX2, double controlY2, double anchorX, double anchorY)
                    {
                        commands->PushBack(6);
                        data->PushBack(controlX1);
                        data->PushBack(controlX2);
                        data->PushBack(controlY1);
                        data->PushBack(controlY2);
                        data->PushBack(anchorX);
                        data->PushBack(anchorY);
                    }
                }
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_GraphicsPath_cubicCurveTo

// @f4 0x142258670  Scaleform/gfx/as3/obj/display/as3_obj_display_movieclip.cpp:117
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_MovieClip_currentFrameGet {
struct Sprite
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
    virtual void unkc0();
    virtual void unkc8();
    virtual void unkd0();
    virtual void unkd8();
    virtual void unke0();
    virtual void unke8();
    virtual void unkf0();
    virtual void unkf8();
    virtual void unk100();
    virtual void unk108();
    virtual void unk110();
    virtual void unk118();
    virtual void unk120();
    virtual void unk128();
    virtual void unk130();
    virtual void unk138();
    virtual void unk140();
    virtual void unk148();
    virtual void unk150();
    virtual void unk158();
    virtual void unk160();
    virtual void unk168();
    virtual void unk170();
    virtual void unk178();
    virtual void unk180();
    virtual void unk188();
    virtual void unk190();
    virtual void unk198();
    virtual void unk1a0();
    virtual void unk1a8();
    virtual void unk1b0();
    virtual void unk1b8();
    virtual void unk1c0();
    virtual void unk1c8();
    virtual void unk1d0();
    virtual void unk1d8();
    virtual void unk1e0();
    virtual void unk1e8();
    virtual void unk1f0();
    virtual void unk1f8();
    virtual void unk200();
    virtual void unk208();
    virtual void unk210();
    virtual void unk218();
    virtual void unk220();
    virtual void unk228();
    virtual void unk230();
    virtual void unk238();
    virtual void unk240();
    virtual void unk248();
    virtual void unk250();
    virtual void unk258();
    virtual void unk260();
    virtual void unk268();
    virtual void unk270();
    virtual void unk278();
    virtual void unk280();
    virtual void unk288();
    virtual void unk290();
    virtual void unk298();
    virtual void unk2a0();
    virtual void unk2a8();
    virtual void unk2b0();
    virtual void unk2b8();
    virtual void unk2c0();
    virtual void unk2c8();
    virtual void unk2d0();
    virtual void unk2d8();
    virtual void unk2e0();
    virtual void unk2e8();
    virtual void unk2f0();
    virtual void unk2f8();
    virtual void unk300();
    virtual void unk308();
    virtual void unk310();
    virtual void unk318();
    virtual void unk320();
    virtual void unk328();
    virtual void unk330();
    virtual void unk338();
    virtual void unk340();
    virtual void unk348();
    virtual void unk350();
    virtual int unk358();
};

struct MovieClip
{
    char unk00[0x60];
    Sprite* source;
    void currentFrameGet(int* out);
};

void MovieClip::currentFrameGet(int* result)
{
    Sprite* source = this->source;
    if (source == 0)
    {
        *result = 0;
        return;
    }
    *result = source->unk358() + 1;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_MovieClip_currentFrameGet

// @f4 0x1422586a0  Scaleform/gfx/as3/obj/display/as3_obj_display_movieclip.cpp:131
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_MovieClip_currentFrameLabelGet {
namespace Scaleform {
namespace GFx {

class ASStringManager;
class ASString;

// A reference-counted string node. The character data pointer carries flags in
// its low two bits; the text itself follows the string block header.
struct ASStringNode
{
    char* pData;                  // +0x00: character data (low 2 bits are flags)
    ASStringManager* pManager;    // +0x08: manager that owns this node
    uint8_t pad10[0x8];           // +0x10
    int RefCount;                 // +0x18

    void AddRef()
    {
        ++RefCount;
    }
    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }
    void ReleaseNode();

    const char* GetText() const
    {
        return (const char*)(((uintptr_t)pData & ~(uintptr_t)3) + 0xc);
    }
};

// The string manager keeps the shared empty string node inside itself.
class ASStringManager
{
public:
    uint8_t pad0[0x68];           // +0x00
    ASStringNode EmptyNode;       // +0x68: shared empty string node

    ASStringNode* CreateStringNode(const char* ptext);
};

// A counted string reference.
class ASString
{
public:
    ASStringNode* pNode;
};

// The AS3 instance's owner block; the AS3 state hangs off +0x80.
struct AS3OwnerBlock
{
    uint8_t pad0[0x80];
    void* pState;                 // +0x80
};

// AS3 state; the block holding the string manager is at +0x10.
struct AS3State
{
    uint8_t pad0[0x10];
    void* pStringBlock;           // +0x10
};

struct AS3StringBlock
{
    uint8_t pad0[0x208];
    ASStringManager* pStringManager;   // +0x208
};

// The display object whose current frame the label belongs to.
struct DisplayObject
{
    void** vtable;
    uint8_t pad8[0x108];
    void* pFrameState;            // +0x110
};

struct FrameState
{
    void** vtable;
};

namespace AS3 {
namespace Instances {
namespace fl_display {

class MovieClip
{
public:
    uint8_t pad0[0x28];
    AS3OwnerBlock* m28;           // +0x28
    uint8_t pad30[0x30];
    DisplayObject* m60;           // +0x60

    void currentFrameLabelGet(ASString& result);
};

// src: PC_PDB_2019 0x1422586a0
void MovieClip::currentFrameLabelGet(ASString& result)
{
    AS3OwnerBlock* pOwner = this->m28;
    DisplayObject* pDisplay = this->m60;
    void* pState = pOwner->pState;

    int frame = ((int (*)(DisplayObject*))pDisplay->vtable[0x358 / 8])(pDisplay);

    FrameState* pFrameState = (FrameState*)pDisplay->pFrameState;
    int exactFr;
    ASStringNode* pLabel = ((ASStringNode* (*)(FrameState*, int, int*))
        pFrameState->vtable[0x70 / 8])(pFrameState, frame, &exactFr);

    if (pLabel != 0 && frame == exactFr)
    {
        const char* pText = (const char*)(((uintptr_t)pLabel->pData & ~(uintptr_t)3) + 0xc);
        AS3State* pStateObj = (AS3State*)pState;
        void* pStringBlock = pStateObj->pStringBlock;
        ASStringManager* pManager = ((AS3StringBlock*)pStringBlock)->pStringManager;
        ASStringNode* pNew = pManager->CreateStringNode(pText);

        // References for the temporary string and for result; the temporary's
        // reference is dropped again below.
        pNew->RefCount += 2;

        ASStringNode* pOld = result.pNode;
        pOld->Release();

        result.pNode = pNew;

        pNew->Release();
    }
    else
    {
        ASStringNode* pOld = result.pNode;
        ASStringNode* pNew = (ASStringNode*)((char*)pOld->pManager + 0x68);
        pNew->AddRef();

        pOld = result.pNode;
        pOld->Release();

        result.pNode = pNew;
    }
}

} // namespace fl_display
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_MovieClip_currentFrameLabelGet

// @f4 0x142258770  Scaleform/gfx/as3/obj/display/as3_obj_display_movieclip.cpp:150
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_MovieClip_currentLabelGet {
struct ASStringNode {
    const char* pData;
    uint8_t* pBase;
    uint8_t pad10[0x8];
    int refCount;
};

struct ASString {
    ASStringNode* pNode;
};

struct ObjX {
    uint8_t pad0[0x10];
    void* m10;
};

struct ObjY {
    uint8_t pad0[0x208];
    void* m208;
};

struct Obj28 {
    uint8_t pad0[0x80];
    void* m80;
};

struct Obj60 {
    void** vtable;
    uint8_t pad8[0x108];
    void* m110;
};

struct Obj110 {
    void** vtable;
};

struct MovieClip {
    uint8_t pad0[0x28];
    Obj28* m28;
    uint8_t pad30[0x30];
    Obj60* m60;

    void currentLabelGet(ASString& result);
};

ASStringNode* Scaleform_GFx_ASStringManager_CreateStringNode_char(void* manager, const char* text);
void Scaleform_GFx_ASStringNode_ReleaseNode(ASStringNode* node);

// src: PC_PDB_2019 0x142258770
void MovieClip::currentLabelGet(ASString& result)
{
    Obj28* pdef = this->m28;
    Obj60* pmc = this->m60;
    void* pimpl = pdef->m80;

    int fr = ((int (*)(Obj60*))pmc->vtable[0x358 / 8])(pmc);

    Obj110* pframe = (Obj110*)pmc->m110;
    ASStringNode* pnode = ((ASStringNode* (*)(Obj110*, int, int*))pframe->vtable[0x70 / 8])(pframe, fr, &fr);

    if (pnode != nullptr)
    {
        const char* ptext = pnode->pData;
        ObjY* pholder = (ObjY*)((ObjX*)pimpl)->m10;
        void* mgr = pholder->m208;
        ASStringNode* pnew = Scaleform_GFx_ASStringManager_CreateStringNode_char(mgr, (const char*)(((uintptr_t)ptext) & ~3ULL) + 0xc);
        pnew->refCount += 2;

        ASStringNode* pold = result.pNode;
        if (--pold->refCount == 0)
            Scaleform_GFx_ASStringNode_ReleaseNode(pold);

        result.pNode = pnew;

        if (--pnew->refCount == 0)
            Scaleform_GFx_ASStringNode_ReleaseNode(pnew);
    }
    else
    {
        ASStringNode* pempty = (ASStringNode*)(result.pNode->pBase + 0x68);
        pempty->refCount++;

        ASStringNode* pold = result.pNode;
        if (--pold->refCount == 0)
            Scaleform_GFx_ASStringNode_ReleaseNode(pold);

        result.pNode = pempty;
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_MovieClip_currentLabelGet

// @f4 0x142258840  Scaleform/gfx/as3/obj/display/as3_obj_display_movieclip.cpp:609
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_MovieClip_currentLabelsGet_AS3_Obj_Display_All {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void Scaleform_GFx_AS3_Instances_fl_display_MovieClip_currentLabelsGet_SPtr(void*, Object*);

void* Scaleform_GFx_AS3_Instances_fl_display_MovieClip_currentLabelsGet_AS3_Obj_Display_All(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    Scaleform_GFx_AS3_Instances_fl_display_MovieClip_currentLabelsGet_SPtr(apArg1, apArg2);
    return apArg2;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_MovieClip_currentLabelsGet_AS3_Obj_Display_All

// @f4 0x142258860  Scaleform/gfx/as3/obj/display/as3_obj_display_movieclip.cpp:169
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_MovieClip_currentLabelsGet_SPtr {
struct Object;
struct Array;
struct Object3;

struct Object
{
    Array* m0;
};

struct Array
{
    uint8_t pad0[0x20];
    int RefCount;
};

struct Object3
{
    uint8_t pad0[0x20];
    int m20;
};

extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void*);
extern "C" void Scaleform_GFx_AS3_Instances_fl_display_MovieClip_currentSceneGet_SPtr(void*, void*);
extern "C" void Scaleform_GFx_AS3_Instances_fl_display_Scene_labelsGet_SPtr(void*, void*);

void Scaleform_GFx_AS3_Instances_fl_display_MovieClip_currentLabelsGet_SPtr(void* apArg1, Object* result)
{
    Object3* scene = 0;
    Scaleform_GFx_AS3_Instances_fl_display_MovieClip_currentSceneGet_SPtr(apArg1, &scene);
    if (scene != 0)
    {
        Scaleform_GFx_AS3_Instances_fl_display_Scene_labelsGet_SPtr(scene, result);
    }
    else
    {
        if (result->m0 == 0)
        {
            return;
        }
        if ((((unsigned __int64)result->m0) & 1) != 0)
        {
            result->m0 = (Array*)((uint8_t*)result->m0 - 1);
        }
        else
        {
            if ((result->m0->RefCount & 0x3fffff) != 0)
            {
                void* value4 = result->m0;
                auto t1 = result->m0->RefCount;
                result->m0->RefCount = t1 - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(value4);
            }
        }
        result->m0 = 0;
    }
    if (scene != 0 && (((unsigned __int64)scene) & 1) == 0 && (scene->m20 & 0x3fffff) != 0)
    {
        void* value8 = scene;
        scene->m20 = scene->m20 - 1;
        Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(value8);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_MovieClip_currentLabelsGet_SPtr

// @f4 0x142258900  Scaleform/gfx/as3/obj/display/as3_obj_display_movieclip.cpp:615
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_MovieClip_currentSceneGet_AS3_Obj_Display_All {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void Scaleform_GFx_AS3_Instances_fl_display_MovieClip_currentSceneGet_SPtr(void*, Object*);

void* Scaleform_GFx_AS3_Instances_fl_display_MovieClip_currentSceneGet_AS3_Obj_Display_All(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    Scaleform_GFx_AS3_Instances_fl_display_MovieClip_currentSceneGet_SPtr(apArg1, apArg2);
    return apArg2;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_MovieClip_currentSceneGet_AS3_Obj_Display_All

// @f4 0x142258920  Scaleform/gfx/as3/obj/display/as3_obj_display_movieclip.cpp:181
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_MovieClip_currentSceneGet_SPtr {
struct SceneInfo;

extern const char str_flash_display_Scene[]; // "flash.display.Scene"
extern void* Scaleform_GFx_AS3_VM_GetClass(void* vm, const void* name, void* domain);
extern void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void* object);
extern void Scaleform_GFx_AS3_ASVM_constructInstance(void* vm, void* result, void* cls, unsigned int flags, const void* args);
extern void Scaleform_RefCountNTSImpl_Release(void* obj);
extern SceneInfo* Scaleform_GFx_MovieDataDef_LoadTaskData_GetScenes_GFx_MovieDef(void* loadData, unsigned __int64* cnt);

// src: PDB 1.10.155 Scaleform::GFx::AS3::SPtr
template <class T>
struct SPtr
{
    T* pObject;
};

struct DisplayObject;
struct ScrollRectInfo;

// src: PDB 1.10.155 Scaleform::GFx::DisplayObject vtable slots used here
struct DisplayObjectVtbl
{
    char pad00[0x210];
    DisplayObject* (__fastcall* GetMovie)(DisplayObject* self); // +0x210
    char pad218[0x140];
    unsigned int (__fastcall* GetFrame)(DisplayObject* self);   // +0x358
};

// src: PDB 1.10.155 Scaleform::GFx::DisplayObject::ScrollRectInfo
struct ScrollRectInfoVtbl
{
    char pad00[0x20];
    unsigned int (__fastcall* GetKind)(ScrollRectInfo* self); // +0x20
};
struct ScrollRectInfo
{
    ScrollRectInfoVtbl* vftable;
};

// src: PDB 1.10.155 Scaleform::GFx::DisplayObject
struct DisplayObject
{
    DisplayObjectVtbl* vftable; // +0x00
    unsigned int RefCount;      // +0x08
    char pad0c[0x104];
    ScrollRectInfo* pScrollRect; // +0x110
};

// src: PDB 1.10.155 Scaleform::GFx::MovieDataDef::SceneInfo
struct SceneInfo
{
    char pad00[0x10];
    unsigned int Offset;    // +0x10
    unsigned int NumFrames; // +0x14
    char pad18[0x20];
};

// src: PDB 1.10.155 Scaleform::GFx::AS3::Instances::fl_display::Scene
struct Scene
{
    char pad00[0x20];
    unsigned int RefCount;         // +0x20
    char pad24[0x1c];
    SceneInfo* pSceneInfo;         // +0x40
    DisplayObject* pDisplayObject; // +0x48
};

// src: PDB 1.10.155 Scaleform::GFx::AS3::Traits
struct Traits
{
    char pad00[0x80];
    void* pVM; // +0x80
};

// src: PDB 1.10.155 Scaleform::GFx::AS3::VM
struct VM
{
    char pad00[0x1a0];
    void* CurrentDomain; // +0x1a0
};

// src: PDB 1.10.155 Scaleform::GFx::MovieDataDef::LoadTaskData
struct LoadTaskData {};
struct LoadTaskHolder
{
    char pad00[0x40];
    LoadTaskData* pLoadTaskData; // +0x40
};
struct MovieDefHolder
{
    char pad00[0x18];
    LoadTaskHolder* pHolder; // +0x18
};
struct MovieRoot
{
    char pad00[0x38];
    MovieDefHolder* pDefHolder; // +0x38
};

// src: PDB 1.10.155 Scaleform::GFx::StringDataPtr
struct StringDataPtr
{
    const char* pStr;
    unsigned __int64 Size;
};

// src: PDB 1.10.155 Scaleform::GFx::AS3::Instances::fl_display::MovieClip
struct MovieClip
{
    char pad00[0x28];
    Traits* pTraits;      // +0x28
    char pad30[0x30];
    DisplayObject* pDispObj; // +0x60
    void currentSceneGet(SPtr<Scene>& result);
};

// Scaleform_GFx_AS3_Instances_fl_display_MovieClip_currentSceneGet_SPtr: MovieClip::currentSceneGet, reads the scene at the current frame.
// src: PC_PDB_2019 0x142258920
void MovieClip::currentSceneGet(SPtr<Scene>& result)
{
    Scene* pObject = result.pObject;
    if (pObject != nullptr)
    {
        if ((reinterpret_cast<unsigned __int64>(pObject) & 1) != 0)
        {
            result.pObject = reinterpret_cast<Scene*>(reinterpret_cast<char*>(pObject) - 1);
        }
        else
        {
            unsigned int refCount = pObject->RefCount;
            if ((refCount & 0x3FFFFF) != 0)
            {
                pObject->RefCount = refCount - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(pObject);
            }
        }
        result.pObject = nullptr;
    }

    unsigned __int64 cnt;
    DisplayObject* dispObj = pDispObj;
    Traits* traits = pTraits;
    VM* vm = (VM*)traits->pVM;
    ScrollRectInfo* scrollRect = dispObj->pScrollRect;

    if (scrollRect->vftable->GetKind(scrollRect) == 2)
    {
        unsigned int frame = dispObj->vftable->GetFrame(dispObj);
        DisplayObjectVtbl* movieVtbl = dispObj->vftable;
        cnt = 0;
        MovieRoot* movie = (MovieRoot*)movieVtbl->GetMovie(dispObj);
        void* loadData = movie->pDefHolder->pHolder->pLoadTaskData;
        SceneInfo* scenes = Scaleform_GFx_MovieDataDef_LoadTaskData_GetScenes_GFx_MovieDef(loadData, &cnt);
        unsigned __int64 index = 0;
        if (cnt != 0)
        {
            unsigned int* pOffset = &scenes->Offset;
            while (frame < pOffset[0] || frame >= pOffset[0] + pOffset[1])
            {
                ++index;
                pOffset += 14;
                if (index >= cnt)
                    goto after_search;
            }
            Traits* foundTraits = pTraits;
            StringDataPtr gname;
            gname.pStr = str_flash_display_Scene;
            gname.Size = 19;
            VM* vmForClass = (VM*)foundTraits->pVM;
            void* cls = Scaleform_GFx_AS3_VM_GetClass(vmForClass, &gname, vmForClass->CurrentDomain);
            Scaleform_GFx_AS3_ASVM_constructInstance(vm, &result, cls, 0, nullptr);
            result.pObject->pSceneInfo = &scenes[index];
        }
    }
after_search:

    if (result.pObject == nullptr)
    {
        StringDataPtr gname;
        gname.pStr = str_flash_display_Scene;
        gname.Size = 19;
        VM* vm2 = (VM*)pTraits->pVM;
        void* cls = Scaleform_GFx_AS3_VM_GetClass(vm2, &gname, vm2->CurrentDomain);
        SPtr<Scene>* tmp = reinterpret_cast<SPtr<Scene>*>(&cnt);
        tmp->pObject = nullptr;
        Scaleform_GFx_AS3_ASVM_constructInstance(vm2, tmp, cls, 0, nullptr);
        DisplayObject* newDisp = pDispObj;
        Scene* newScene = tmp->pObject;
        if (newDisp != nullptr)
            ++newDisp->RefCount;
        void* oldDisp = newScene->pDisplayObject;
        if (oldDisp != nullptr)
            Scaleform_RefCountNTSImpl_Release(oldDisp);
        newScene->pDisplayObject = newDisp;

        Scene* pObject2 = tmp->pObject;
        if (tmp != &result)
        {
            if (pObject2 != nullptr)
            {
                ++pObject2->RefCount;
                pObject2->RefCount &= 0x8FBFFFFF;
            }
            Scene* oldResult = result.pObject;
            if (oldResult != nullptr)
            {
                if ((reinterpret_cast<unsigned __int64>(oldResult) & 1) != 0)
                {
                    result.pObject = reinterpret_cast<Scene*>(reinterpret_cast<char*>(oldResult) - 1);
                }
                else
                {
                    unsigned int refCount = oldResult->RefCount;
                    if ((refCount & 0x3FFFFF) != 0)
                    {
                        oldResult->RefCount = refCount - 1;
                        Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(oldResult);
                    }
                }
            }
            pObject2 = tmp->pObject;
            result.pObject = pObject2;
        }
        Scene* finalScene = pObject2;
        if (finalScene != nullptr && (reinterpret_cast<unsigned __int64>(finalScene) & 1) == 0)
        {
            unsigned int refCount = finalScene->RefCount;
            if ((refCount & 0x3FFFFF) != 0)
            {
                finalScene->RefCount = refCount - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(finalScene);
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_MovieClip_currentSceneGet_SPtr

// @f4 0x142258b70  Scaleform/gfx/as3/obj/display/as3_obj_display_graphics.cpp:183
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Graphics_curveTo_Value {
// src: PC_PDB_2019 0x142258b70 (function name, class names)
// src: PDB 1.10.155 (member names, parameter names, layouts, base class, Ptr's member and operator->)
namespace Scaleform
{
    namespace GFx
    {
        class DisplayObjectBase
        {
        public:
            // src: PC_PDB_2019 0x1421e71b0
            void InvalidateHitResult() const;
        };

        class DisplayObject : public DisplayObjectBase
        {
        };

        class DrawingContext
        {
        public:
            // src: PC_PDB_2019 0x142266710
            void CurveTo(float, float, float, float);
        };
    }

    template <class> class Ptr;

    template <>
    class Ptr<GFx::DrawingContext>
    {
    public:
        GFx::DrawingContext* operator->() const { return pObject; }

        GFx::DrawingContext* pObject;
    };

    namespace GFx
    {
        namespace AS3
        {
            class Value;

            namespace Instances
            {
                namespace fl_display
                {
                    class Graphics
                    {
                    public:
                        void curveTo(const Value& result, double controlX, double controlY, double anchorX,
                                     double anchorY);

                        uint8_t unknown000[0x40];
                        Ptr<DrawingContext> pDrawing;
                        DisplayObject* pDispObj;
                    };

                    void Graphics::curveTo(const Value& result, double controlX, double controlY, double anchorX,
                                           double anchorY)
                    {
                        pDrawing->CurveTo((float)controlX * 20.0f, (float)controlY * 20.0f, (float)anchorX * 20.0f,
                                          (float)anchorY * 20.0f);
                        pDispObj->InvalidateHitResult();
                    }
                }
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Graphics_curveTo_Value

// @f4 0x142258be0  Scaleform/gfx/as3/obj/display/as3_obj_display_graphics.h:194
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Graphics_curveTo_AS3_Obj_Display_All {
extern const float real_41a00000;

void Scaleform_GFx_AS3_Value_GetUndefined(void* self);
void Scaleform_GFx_DrawingContext_CurveTo(void* target, float x, float y, float z, float w);
void Scaleform_GFx_DisplayObjectBase_InvalidateHitResult(void* target);

struct Graphics {
    uint8_t unk00[0x40];
    void* field40;
    void* field48;
    void curveTo(double x, double y, double z, double w);
};

void Graphics::curveTo(double controlX, double controlY, double anchorX, double anchorY)
{
    Scaleform_GFx_AS3_Value_GetUndefined(this);

    float scale = real_41a00000;
    float fx = (float)controlX * scale;
    float fy = (float)controlY * scale;
    float fz = (float)anchorX * scale;
    float fw = (float)anchorY * scale;

    Scaleform_GFx_DrawingContext_CurveTo(field40, fx, fy, fz, fw);
    Scaleform_GFx_DisplayObjectBase_InvalidateHitResult(field48);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Graphics_curveTo_AS3_Obj_Display_All

// @f4 0x142258c70  Scaleform/gfx/as3/obj/display/as3_obj_display_graphicspath.cpp:92
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_GraphicsPath_curveTo {
// src: PC_PDB_2019 0x142258c70 (function name, class names)
// src: PDB 1.10.155 (member names, parameter names, layouts, SPtr's member and operator->)
namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            class Value;

            namespace Instances
            {
                namespace fl_vec
                {
                    class Vector_double
                    {
                    public:
                        // src: PC_PDB_2019 0x142253fe0
                        void PushBack(double);
                    };

                    class Vector_int
                    {
                    public:
                        // src: PC_PDB_2019 0x142254070
                        void PushBack(long);
                    };
                }
            }

            template <class> class SPtr;

            template <>
            class SPtr<Instances::fl_vec::Vector_int>
            {
            public:
                Instances::fl_vec::Vector_int* operator->() const { return pObject; }

                Instances::fl_vec::Vector_int* pObject;
            };

            template <>
            class SPtr<Instances::fl_vec::Vector_double>
            {
            public:
                Instances::fl_vec::Vector_double* operator->() const { return pObject; }

                Instances::fl_vec::Vector_double* pObject;
            };

            namespace Instances
            {
                namespace fl_display
                {
                    class GraphicsPath
                    {
                    public:
                        void curveTo(const Value& result, double controlX, double controlY, double anchorX,
                                     double anchorY);

                        uint8_t unknown000[0x40];
                        SPtr<fl_vec::Vector_int> commands;
                        SPtr<fl_vec::Vector_double> data;
                    };

                    void GraphicsPath::curveTo(const Value& result, double controlX, double controlY, double anchorX,
                                               double anchorY)
                    {
                        commands->PushBack(3);
                        data->PushBack(controlX);
                        data->PushBack(controlY);
                        data->PushBack(anchorX);
                        data->PushBack(anchorY);
                    }
                }
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_GraphicsPath_curveTo

// @f4 0x142258da0  Scaleform/gfx/as3/obj/display/as3_obj_display_stage.cpp:556
// Same code as 0x14019c020 (matched). Original name unknown.
void Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_dispatchEvent();

void Scaleform_GFx_AS3_Instances_fl_display_Stage_dispatchEvent(void)
{
    Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_dispatchEvent();
    return;
}

// @f4 0x142258db0  Scaleform/gfx/as3/obj/display/as3_obj_display_stage.cpp:239
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Stage_displayStateGet {
namespace Scaleform {
namespace GFx {

class ASString;

// The player's user interface object: takes the messages for the ActionScript programmer.
class FlashUI
{
public:
    enum OutputMessageType { Output_Message, Output_Error, Output_Warning };

    virtual ~FlashUI();
    virtual void Output(OutputMessageType type, const char* message);
};

namespace AS3 {

class VM
{
public:
    uint64_t unk00, unk08, unk10, unk18;
    FlashUI* pUI;
};

// Type information of an ActionScript object.
class Traits
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    VM* pVM;
};

namespace Instances {
namespace fl_display {

class Stage
{
public:
    void displayStateGet(ASString& result);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method Stage::displayStateGet() is not implemented"
void Stage::displayStateGet(ASString&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method Stage::displayStateGet() is not implemented\n");
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Stage_displayStateGet

// @f4 0x142258de0  Scaleform/gfx/as3/obj/display/as3_obj_display_stage.cpp:246
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Stage_displayStateSet {
namespace Scaleform {
namespace GFx {

class ASString;

// The player's user interface object: takes the messages for the ActionScript programmer.
class FlashUI
{
public:
    enum OutputMessageType { Output_Message, Output_Error, Output_Warning };

    virtual ~FlashUI();
    virtual void Output(OutputMessageType type, const char* message);
};

namespace AS3 {

class Value;

class VM
{
public:
    uint64_t unk00, unk08, unk10, unk18;
    FlashUI* pUI;
};

// Type information of an ActionScript object.
class Traits
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    VM* pVM;
};

namespace Instances {
namespace fl_display {

class Stage
{
public:
    void displayStateSet(const Value& result, const ASString& value);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method Stage::displayStateSet() is not implemented"
void Stage::displayStateSet(const Value&, const ASString&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method Stage::displayStateSet() is not implemented\n");
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Stage_displayStateSet

// @f4 0x142258e10  Scaleform/gfx/as3/obj/display/as3_obj_display_bitmapdata.cpp:466
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_BitmapData_dispose {
struct BitmapData;
struct RefCountVImpl;

struct BitmapData
{
    uint8_t pad0[0x48];
    RefCountVImpl* m48; // +0x48
    uint8_t pad50[0x8];
    void* m58; // +0x58
    int dispose();
};

struct RefCountVImpl
{
    virtual void vf0();
    virtual void AddRef();
    virtual void Release();
};


int BitmapData::dispose()
{
    if (m48 != 0)
    {
        m48->Release();
    }
    m48 = 0;
    m58 = 0;
    return 0;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_BitmapData_dispose

// @f4 0x142258e40  Scaleform/gfx/as3/obj/display/as3_obj_display_interactiveobject.cpp:91
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_InteractiveObject_doubleClickEnabledGet {
namespace Scaleform { namespace GFx {
class AvmInteractiveObjBase;
class AvmDisplayObjBase {
public:
    virtual ~AvmDisplayObjBase();
    virtual AvmInteractiveObjBase* ToAvmInteractiveObjBase();
};
class AvmInteractiveObjBase {
public:
    virtual ~AvmInteractiveObjBase();
};
class DisplayObject {
public:
    bool IsInteractiveObject() const {
        return (*reinterpret_cast<const uint16_t*>(reinterpret_cast<const char*>(this) + 0x6a) & 0x80) != 0;
    }
};
class InteractiveObject : public DisplayObject {
public:
    AvmInteractiveObjBase* GetAvmIntObj() {
        const size_t avmOffset = *(reinterpret_cast<const unsigned char*>(this) + 0x6d);
        return reinterpret_cast<AvmDisplayObjBase*>(reinterpret_cast<char*>(this) + avmOffset * 4)->ToAvmInteractiveObjBase();
    }
};
namespace AS3 {
class VMAppDomain;
namespace Instances { namespace fl_display { class DisplayObject; }}
template<class T> class SPtr {
public:
    T* pointer;
};
class AvmDisplayObj : public AvmDisplayObjBase {
protected:
    typedef Instances::fl_display::DisplayObject ASObject;
    SPtr<ASObject> collectible;
    ASObject* raw;
    GFx::DisplayObject* displayObject;
    char* className;
    VMAppDomain* appDomain;
    unsigned char flags;
};
class AvmInteractiveObj : public AvmDisplayObj, public AvmInteractiveObjBase {
public:
    bool DoubleClickEnabled() const { return (*(reinterpret_cast<const unsigned char*>(this) + 0x41) & 2) != 0; }
};
namespace Instances { namespace fl_display {
class DisplayObject {
protected:
    GFx::DisplayObject* GetDisplayObject() const {
        return *reinterpret_cast<GFx::DisplayObject* const*>(reinterpret_cast<const char*>(this) + 0x60);
    }
};
class InteractiveObject : public DisplayObject {
public:
    void doubleClickEnabledGet(bool& result);
};

// src: PC_PDB_2019 0x142258e40
void InteractiveObject::doubleClickEnabledGet(bool& result)
{
    GFx::DisplayObject* display = GetDisplayObject();
    GFx::InteractiveObject* interactive = display->IsInteractiveObject() ? static_cast<GFx::InteractiveObject*>(display) : 0;
    AvmInteractiveObj* avm = interactive ? static_cast<AvmInteractiveObj*>(interactive->GetAvmIntObj()) : 0;
    result = avm->DoubleClickEnabled();
}
}}}}}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_InteractiveObject_doubleClickEnabledGet

// @f4 0x142258ea0  Scaleform/gfx/as3/obj/display/as3_obj_display_interactiveobject.cpp:99
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_InteractiveObject_doubleClickEnabledSet {
// src: PC_PDB_2019 0x142258ea0 (declaration types; members are read and written at byte offsets)

struct Value { uint64_t Flags; void* Bonus; uint64_t v; };

struct AvmInteractiveObjBase
{
    virtual void Unk0();
};

struct AvmDisplayObjBase
{
    virtual void Unk0();
    virtual AvmInteractiveObjBase* ToAvmInteractiveObjBase();
};

struct AvmDisplayObj : AvmDisplayObjBase
{
    uint8_t pad08[0x30];
};

struct AvmInteractiveObj : AvmDisplayObj, AvmInteractiveObjBase
{
    uint8_t pad40;
    uint8_t Flags;
    void SetDoubleClickEnabled(bool v)
    {
        if (v) Flags |= 2;
        else Flags &= ~2;
    }
};

struct InteractiveObject;

struct DisplayObject
{
    uint8_t pad00[0x6a];
    uint16_t Flags;
    uint8_t pad6c;
    uint8_t AvmObjOffset;

    bool IsInteractiveObject() const { return (Flags & 0x80) != 0; }
    InteractiveObject* CharToInteractiveObject()
    {
        return IsInteractiveObject() ? (InteractiveObject*)this : 0;
    }
    AvmDisplayObjBase* GetAvmObjImpl() const
    {
        return (AvmDisplayObjBase*)((size_t)this + (size_t)AvmObjOffset * 4);
    }
};

struct InteractiveObject : DisplayObject
{
    AvmInteractiveObjBase* GetAvmIntObj() const
    {
        return GetAvmObjImpl()->ToAvmInteractiveObjBase();
    }
};

static inline AvmInteractiveObj* ToAvmInteractiveObj(InteractiveObject* po)
{
    return po ? static_cast<AvmInteractiveObj*>(po->GetAvmIntObj()) : 0;
}

class AS3InteractiveObject
{
public:
    uint8_t pad00[0x60];
    DisplayObject* pDispObj;

    InteractiveObject* GetIntObj() const { return pDispObj->CharToInteractiveObject(); }
    AvmInteractiveObj* GetAvmIntObj() const { return ToAvmInteractiveObj(GetIntObj()); }

    void Scaleform_GFx_AS3_Instances_fl_display_InteractiveObject_doubleClickEnabledSet(const Value& result, bool value);
};

void AS3InteractiveObject::Scaleform_GFx_AS3_Instances_fl_display_InteractiveObject_doubleClickEnabledSet(const Value& result, bool value)
{
    (void)result;
    GetAvmIntObj()->SetDoubleClickEnabled(value);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_InteractiveObject_doubleClickEnabledSet

// @f4 0x142258f10  Scaleform/gfx/as3/obj/display/as3_obj_display_simplebutton.cpp:205
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_SimpleButton_downStateGet_AS3_Obj_Display_All {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void Scaleform_GFx_AS3_Instances_fl_display_SimpleButton_downStateGet_SPtr(void*, Object*);

void* Scaleform_GFx_AS3_Instances_fl_display_SimpleButton_downStateGet_AS3_Obj_Display_All(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    Scaleform_GFx_AS3_Instances_fl_display_SimpleButton_downStateGet_SPtr(apArg1, apArg2);
    return apArg2;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_SimpleButton_downStateGet_AS3_Obj_Display_All

// @f4 0x142258f30  Scaleform/gfx/as3/obj/display/as3_obj_display_simplebutton.cpp:81
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_SimpleButton_downStateGet_SPtr {
namespace Scaleform { namespace GFx { namespace AS3 {

template <unsigned N> class RefCountBaseGC
{
    void ReleaseInternal() const;
public:
    void AddRef()
    {
        RefCount = (RefCount + 1) & 0x8FBFFFFF;
    }
    void Release()
    {
        if (RefCount & 0x3FFFFF) {
            --RefCount;
            ReleaseInternal();
        }
    }
    char pad00[0x20];
    uint32_t RefCount;
};

namespace Instances { namespace fl_display {

class DisplayObject : public RefCountBaseGC<328> {};
class InteractiveObject { public: char pad00[0x78]; };

} }

template <class T> struct SPtr
{
    SPtr& operator=(const SPtr& other)
    {
        if (&other != this) {
            if (other.pObject)
                other.pObject->AddRef();
            if (pObject) {
                if ((uintptr_t)pObject & 1)
                    pObject = (T*)((uintptr_t)pObject - 1);
                else
                    pObject->Release();
            }
            pObject = other.pObject;
        }
        return *this;
    }
    T* pObject;
};

namespace Instances { namespace fl_display {

class SimpleButton : public InteractiveObject
{
public:
    void downStateGet(SPtr<DisplayObject>& result);

    SPtr<DisplayObject> OverStateObject;        // 0x78
    SPtr<DisplayObject> UpStateObject;          // 0x80
    SPtr<DisplayObject> DownStateObject;        // 0x88
    SPtr<DisplayObject> HitTestStateObject;     // 0x90
};

// src: PC_PDB_2019 0x142258f30
void SimpleButton::downStateGet(SPtr<DisplayObject>& result)
{
    result = DownStateObject;
}

} }

} } }
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_SimpleButton_downStateGet_SPtr

// @f4 0x142258fb0  Scaleform/gfx/as3/obj/display/as3_obj_display_simplebutton.cpp:87
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_SimpleButton_downStateSet {
// void Scaleform::GFx::AS3::Instances::fl_display::SimpleButton::downStateSet(const Value& result, DisplayObject* value)
// src: PC_PDB_2019 0x142258fb0
namespace Scaleform { namespace GFx {

class DisplayObject
{
public:
    char pad[0x6d];
    unsigned char AvmObjOffset;
};

namespace AS3 {

class Value;

class AvmButton
{
public:
    void SetDownStateObject(GFx::DisplayObject* ch);
};

namespace Instances { namespace fl_display { class DisplayObject; } }

template <class T> class SPtr
{
public:
    SPtr& SetPtr(T* p);
    T* pObject;
};

namespace Instances { namespace fl_display {

class DisplayObject
{
public:
    char pad[0x60];
    GFx::DisplayObject* pDispObj;
    char pad2[8];
};

class SimpleButton : public DisplayObject
{
public:
    char pad3[8];
    SPtr<DisplayObject> OverStateObject;
    SPtr<DisplayObject> UpStateObject;
    SPtr<DisplayObject> DownStateObject;
    SPtr<DisplayObject> HitTestStateObject;

    AvmButton* GetAvmButton() const
    {
        GFx::DisplayObject* d = pDispObj;
        if (d == 0)
            return 0;
        return (AvmButton*)((unsigned int*)d + d->AvmObjOffset);
    }
    void downStateSet(const Value& result, DisplayObject* value);
};

// src: PC_PDB_2019 0x142258fb0
void SimpleButton::downStateSet(const Value& result, DisplayObject* value)
{
    GFx::DisplayObject* ch = value->pDispObj;
    GetAvmButton()->SetDownStateObject(ch);
    DownStateObject.SetPtr(value);
}

}}}}}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_SimpleButton_downStateSet

// @f4 0x142259410  Scaleform/gfx/as3/obj/display/as3_obj_display_graphics.cpp:196
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Graphics_drawCircle {
namespace Scaleform {
    template <class T>
    class Ptr {
    public:
        T* pObject;
    };

    namespace GFx {
        class DrawingContext {
        public:
            void MoveTo(float x, float y);
            void CurveTo(float cx, float cy, float ax, float ay);
        };

        class DisplayObjectBase {
        public:
            void InvalidateHitResult() const;
        };

        class DisplayObject : public DisplayObjectBase {
        };

        namespace AS3 {
            class Value {
            public:
                unsigned long Flags;
                uint64_t Bonus;
                uint64_t ValueLo;
                uint64_t ValueHi;
            };

            namespace Instances {
                namespace fl {
                    class Object {
                    public:
                        uint64_t vtablePtr;
                        uint64_t refCountInfo;
                        uint64_t traitsPtr;
                        uint64_t dynamicAttrs;
                        uint64_t objectData4;
                        uint64_t objectData5;
                        uint64_t objectData6;
                        uint64_t objectData7;
                    };
                }

                namespace fl_display {
                    class Graphics : public fl::Object {
                    public:
                        void drawCircle(const Value& result, double x, double y, double radius);

                        Ptr<DrawingContext> pDrawing;
                        DisplayObject* pDispObj;
                    };
                }
            }
        }
    }
}

using namespace Scaleform::GFx::AS3;
using namespace Scaleform::GFx::AS3::Instances::fl_display;

static inline float PixelsToTwips(float v) {
    return v * 20.0f;
}

// src: PC_PDB_2019 0x142259410
void Graphics::drawCircle(const Value&, double x, double y, double radius) {
    float fx = static_cast<float>(x);
    float fy = static_cast<float>(y);
    float fr = static_cast<float>(radius);

    pDrawing.pObject->MoveTo(PixelsToTwips(fx) + PixelsToTwips(fr), PixelsToTwips(fy));
    pDrawing.pObject->CurveTo(
        PixelsToTwips(fx) + PixelsToTwips(fr),
        PixelsToTwips(fy) + PixelsToTwips(fr * 0.41421356237309504880f),
        PixelsToTwips(fx) + PixelsToTwips(fr * 0.70710678118654752440f),
        PixelsToTwips(fy) + PixelsToTwips(fr * 0.70710678118654752440f));
    pDrawing.pObject->CurveTo(
        PixelsToTwips(fx) + PixelsToTwips(fr * 0.41421356237309504880f),
        PixelsToTwips(fy) + PixelsToTwips(fr),
        PixelsToTwips(fx),
        PixelsToTwips(fy) + PixelsToTwips(fr));
    pDrawing.pObject->CurveTo(
        PixelsToTwips(fx) - PixelsToTwips(fr * 0.41421356237309504880f),
        PixelsToTwips(fy) + PixelsToTwips(fr),
        PixelsToTwips(fx) - PixelsToTwips(fr * 0.70710678118654752440f),
        PixelsToTwips(fy) + PixelsToTwips(fr * 0.70710678118654752440f));
    pDrawing.pObject->CurveTo(
        PixelsToTwips(fx - fr),
        PixelsToTwips(fy) + PixelsToTwips(fr * 0.41421356237309504880f),
        PixelsToTwips(fx - fr),
        PixelsToTwips(fy));
    pDrawing.pObject->CurveTo(
        PixelsToTwips(fx - fr),
        PixelsToTwips(fy) - PixelsToTwips(fr * 0.41421356237309504880f),
        PixelsToTwips(fx) - PixelsToTwips(fr * 0.70710678118654752440f),
        PixelsToTwips(fy) - PixelsToTwips(fr * 0.70710678118654752440f));
    pDrawing.pObject->CurveTo(
        PixelsToTwips(fx) - PixelsToTwips(fr * 0.41421356237309504880f),
        PixelsToTwips(fy - fr),
        PixelsToTwips(fx),
        PixelsToTwips(fy - fr));
    pDrawing.pObject->CurveTo(
        PixelsToTwips(fx) + PixelsToTwips(fr * 0.41421356237309504880f),
        PixelsToTwips(fy - fr),
        PixelsToTwips(fx) + PixelsToTwips(fr * 0.70710678118654752440f),
        PixelsToTwips(fy) - PixelsToTwips(fr * 0.70710678118654752440f));
    pDrawing.pObject->CurveTo(
        PixelsToTwips(fx) + PixelsToTwips(fr),
        PixelsToTwips(fy) - PixelsToTwips(fr * 0.41421356237309504880f),
        PixelsToTwips(fx) + PixelsToTwips(fr),
        PixelsToTwips(fy));

    pDispObj->InvalidateHitResult();
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Graphics_drawCircle

// @f4 0x1422596c0  Scaleform/gfx/as3/obj/display/as3_obj_display_graphics.cpp:244
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Graphics_drawEllipse {
struct Graphics {
  char pad[64];
  void* pDrawing; // src: PDB 1.10.155
  void* pDispObj; // src: PDB 1.10.155
    void drawEllipse(const void* result, double x, double y, double width, double height);
};

void Scaleform_GFx_DrawingContext_MoveTo(void* pDrawing, float x1, float y1);
void Scaleform_GFx_DrawingContext_CurveTo(void* pDrawing, float x1, float y1, float x2, float y2);
void Scaleform_GFx_DisplayObjectBase_InvalidateHitResult(void* pDispObj);

void Graphics::drawEllipse(const void* result, double x, double y, double width, double height)
{
  const float tanPIover8 = 0.41421356f, sinPIover4 = 0.70710678f;
  const float twips = 20.0f;
  float fxradius = (float)width * 0.5f;
  float fx = (float)x;
  float fyradius = (float)height * 0.5f;
  float fy = (float)y;

  fx = fx + fxradius;
  fy = fy + fyradius;
  Scaleform_GFx_DrawingContext_MoveTo(pDrawing, fxradius * twips + fx * twips, fy * twips);
  Scaleform_GFx_DrawingContext_CurveTo(pDrawing,
    fxradius * twips + fx * twips,
    tanPIover8 * fyradius * twips + fy * twips,
    sinPIover4 * fxradius * twips + fx * twips,
    sinPIover4 * fyradius * twips + fy * twips);
  Scaleform_GFx_DrawingContext_CurveTo(pDrawing,
    tanPIover8 * fxradius * twips + fx * twips,
    fyradius * twips + fy * twips,
    fx * twips,
    fyradius * twips + fy * twips);
  Scaleform_GFx_DrawingContext_CurveTo(pDrawing,
    fx * twips - tanPIover8 * fxradius * twips,
    fyradius * twips + fy * twips,
    fx * twips - sinPIover4 * fxradius * twips,
    sinPIover4 * fyradius * twips + fy * twips);
  Scaleform_GFx_DrawingContext_CurveTo(pDrawing,
    (fx - fxradius) * twips,
    tanPIover8 * fyradius * twips + fy * twips,
    (fx - fxradius) * twips,
    fy * twips);
  Scaleform_GFx_DrawingContext_CurveTo(pDrawing,
    (fx - fxradius) * twips,
    fy * twips - tanPIover8 * fyradius * twips,
    fx * twips - sinPIover4 * fxradius * twips,
    fy * twips - sinPIover4 * fyradius * twips);
  Scaleform_GFx_DrawingContext_CurveTo(pDrawing,
    fx * twips - tanPIover8 * fxradius * twips,
    (fy - fyradius) * twips,
    fx * twips,
    (fy - fyradius) * twips);
  Scaleform_GFx_DrawingContext_CurveTo(pDrawing,
    tanPIover8 * fxradius * twips + fx * twips,
    (fy - fyradius) * twips,
    sinPIover4 * fxradius * twips + fx * twips,
    fy * twips - sinPIover4 * fyradius * twips);
  Scaleform_GFx_DrawingContext_CurveTo(pDrawing,
    fx * twips + fxradius * twips,
    fy * twips - tanPIover8 * fyradius * twips,
    fx * twips + fxradius * twips,
    fy * twips);

  Scaleform_GFx_DisplayObjectBase_InvalidateHitResult(pDispObj);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Graphics_drawEllipse

// @f4 0x1422599d0  Scaleform/gfx/as3/obj/display/as3_obj_display_graphics.cpp:292
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Graphics_drawGraphicsData {
namespace Scaleform {
namespace GFx {

// The player's user interface object: takes the messages for the ActionScript programmer.
class FlashUI
{
public:
    enum OutputMessageType { Output_Message, Output_Error, Output_Warning };

    virtual ~FlashUI();
    virtual void Output(OutputMessageType type, const char* message);
};

namespace AS3 {

class Value;

class VM
{
public:
    uint64_t unk00, unk08, unk10, unk18;
    FlashUI* pUI;
};

// Type information of an ActionScript object.
class Traits
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    VM* pVM;
};

namespace Instances {
namespace fl_vec { class Vector_object; }
namespace fl_display {

class Graphics
{
public:
    void drawGraphicsData(const Value& result, fl_vec::Vector_object*);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method instance::Graphics::drawGraphicsData() is not implemented"
void Graphics::drawGraphicsData(const Value&, fl_vec::Vector_object*)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method instance::Graphics::drawGraphicsData() is not implemented\n");
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Graphics_drawGraphicsData

// @f4 0x14225af10  Scaleform/gfx/as3/obj/display/as3_obj_display_sprite.cpp:316
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Sprite_dropTargetGet_AS3_Obj_Display_All {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void Scaleform_GFx_AS3_Instances_fl_display_Sprite_dropTargetGet_SPtr(void*, Object*);

void* Scaleform_GFx_AS3_Instances_fl_display_Sprite_dropTargetGet_AS3_Obj_Display_All(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    Scaleform_GFx_AS3_Instances_fl_display_Sprite_dropTargetGet_SPtr(apArg1, apArg2);
    return apArg2;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Sprite_dropTargetGet_AS3_Obj_Display_All

// @f4 0x14225af30  Scaleform/gfx/as3/obj/display/as3_obj_display_sprite.cpp:99
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Sprite_dropTargetGet_SPtr {
namespace Scaleform {
namespace Render {

template <class T>
class Point {
public:
    Point(T px, T py) : x(px), y(py) {}

    T x;
    T y;
};

}  // namespace Render

namespace GFx {

class InteractiveObject;

class MovieImpl {
public:
    InteractiveObject* GetTopMostEntity(const Render::Point<float>& pt, unsigned int flags, bool includeHidden,
                                        const InteractiveObject* exclude);
};

namespace AS3 {

template <class T>
class SPtr {
public:
    T* pObject;
    SPtr& SetPtr(T* p);
};

template <int N>
class RefCountBaseGC {
public:
    void Release() const {
        unsigned int& refCount = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(const_cast<RefCountBaseGC*>(this)) + 0x20);
        if (refCount & 0x3fffff) {
            refCount--;
            ReleaseInternal();
        }
    }

private:
    void ReleaseInternal() const;
};

namespace Instances {
namespace fl_display {

class DisplayObject;

class DisplayObjectContainer {};

class Sprite : public DisplayObjectContainer {
public:
    void dropTargetGet(SPtr<DisplayObject>& result);
};

}  // namespace fl_display
}  // namespace Instances
}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform

// src: PC_PDB_2019 0x14225af30
void Scaleform::GFx::AS3::Instances::fl_display::Sprite::dropTargetGet(SPtr<DisplayObject>& result)
{
    char* const self = reinterpret_cast<char*>(this);
    char* const renderObj = *reinterpret_cast<char**>(self + 0x60);
    char* const renderRoot = *reinterpret_cast<char**>(renderObj + 0x20);
    Scaleform::GFx::MovieImpl* const movie = *reinterpret_cast<Scaleform::GFx::MovieImpl**>(renderRoot + 0x10);

    Scaleform::Render::Point<float> mousePos(*reinterpret_cast<float*>(reinterpret_cast<char*>(movie) + 0x2208),
                                             *reinterpret_cast<float*>(reinterpret_cast<char*>(movie) + 0x220c));

    Scaleform::GFx::InteractiveObject* const top = movie->GetTopMostEntity(
        mousePos, 0, true, reinterpret_cast<const Scaleform::GFx::InteractiveObject*>(renderObj));
    if (top) {
        char* const topBytes = reinterpret_cast<char*>(top);
        char* sub = topBytes + static_cast<uintptr_t>(*reinterpret_cast<unsigned char*>(topBytes + 0x6d)) * 4;
        void** vtbl = *reinterpret_cast<void***>(sub);
        void* base = reinterpret_cast<void* (*)(void*)>(vtbl[1])(sub);
        DisplayObject* first = base ? reinterpret_cast<DisplayObject*>(reinterpret_cast<char*>(base) - 0x38) : nullptr;
        void** firstVtbl = *reinterpret_cast<void***>(first);
        reinterpret_cast<void (*)(void*, bool)>(firstVtbl[14])(first, true);

        sub = topBytes + static_cast<uintptr_t>(*reinterpret_cast<unsigned char*>(topBytes + 0x6d)) * 4;
        vtbl = *reinterpret_cast<void***>(sub);
        base = reinterpret_cast<void* (*)(void*)>(vtbl[1])(sub);
        DisplayObject* second = base ? reinterpret_cast<DisplayObject*>(reinterpret_cast<char*>(base) - 0x38) : nullptr;
        char* const secondBytes = reinterpret_cast<char*>(second);
        uintptr_t target = *reinterpret_cast<uintptr_t*>(secondBytes + 0x10);
        if (target == 0) {
            target = *reinterpret_cast<uintptr_t*>(secondBytes + 0x8);
        }
        if (target & 1) {
            target -= 1;
        }
        result.SetPtr(reinterpret_cast<DisplayObject*>(target));
    } else {
        DisplayObject* cur = result.pObject;
        if (cur != nullptr) {
            if (reinterpret_cast<uintptr_t>(cur) & 1) {
                result.pObject = reinterpret_cast<DisplayObject*>(reinterpret_cast<uintptr_t>(cur) - 1);
            } else {
                reinterpret_cast<const Scaleform::GFx::AS3::RefCountBaseGC<328>*>(cur)->Release();
            }
            result.pObject = nullptr;
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Sprite_dropTargetGet_SPtr

// @f4 0x14225b030  Scaleform/gfx/as3/obj/display/as3_obj_display_movieclip.cpp:219
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_MovieClip_enabledGet {
namespace Scaleform {
namespace GFx {

// The object on the stage that belongs to the ActionScript object.
class DisplayObjectBase
{
public:
    enum { Flag_Enabled = 0x10 };
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    uint64_t unk80, unk88, unk90, unk98, unkA0, unkA8, unkB0;
    uint32_t flags;
};

namespace AS3 {

namespace Instances {
namespace fl_display {

class MovieClip
{
public:
    void enabledGet(bool& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58;
    DisplayObjectBase* pDispObj;
};

// src: STRING "enabled" (property getter of the ActionScript class flash.display.MovieClip)
void MovieClip::enabledGet(bool& result)
{
    result = (pDispObj->flags & DisplayObjectBase::Flag_Enabled) != 0;
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_MovieClip_enabledGet

// @f4 0x14225b050  Scaleform/gfx/as3/obj/display/as3_obj_display_simplebutton.cpp:95
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_SimpleButton_enabledGet {
namespace Scaleform {
namespace GFx {

// The object on the stage that belongs to the ActionScript object.
class DisplayObjectBase
{
public:
    enum { Flag_Enabled = 0x10 };
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    uint64_t unk80, unk88, unk90, unk98, unkA0, unkA8, unkB0;
    uint32_t flags;
};

namespace AS3 {

namespace Instances {
namespace fl_display {

class SimpleButton
{
public:
    void enabledGet(bool& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58;
    DisplayObjectBase* pDispObj;
};

// src: STRING "enabled" (property getter of the ActionScript class flash.display.SimpleButton)
void SimpleButton::enabledGet(bool& result)
{
    result = (pDispObj->flags & DisplayObjectBase::Flag_Enabled) != 0;
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_SimpleButton_enabledGet

// @f4 0x14225b070  Scaleform/gfx/as3/obj/display/as3_obj_display_movieclip.cpp:226
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_MovieClip_enabledSet {
struct Flags { unsigned char unknown[0xb8]; unsigned bits; };
struct Owner { unsigned char unknown[0x60]; Flags* flags; };

void Scaleform_GFx_AS3_Instances_fl_display_MovieClip_enabledSet(Owner* self, void*, bool value)
{
    if (value)
        self->flags->bits |= 0x10u;
    else
        self->flags->bits &= ~0x10u;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_MovieClip_enabledSet

// @f4 0x14225b090  Scaleform/gfx/as3/obj/display/as3_obj_display_simplebutton.cpp:102
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_SimpleButton_enabledSet {
struct Flags { unsigned char unknown[0xb8]; unsigned bits; };
struct Owner { unsigned char unknown[0x60]; Flags* flags; };

void Scaleform_GFx_AS3_Instances_fl_display_SimpleButton_enabledSet(Owner* self, void*, bool value)
{
    if (value)
        self->flags->bits |= 0x10u;
    else
        self->flags->bits &= ~0x10u;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_SimpleButton_enabledSet

// @f4 0x14225b0b0  Scaleform/gfx/as3/obj/display/as3_obj_display_graphics.cpp:611
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Graphics_endFill {
struct Graphics;

struct Graphics
{
    uint8_t pad0[0x40];
    void* m40; // +0x40
    void* m48; // +0x48
    void endFill();
};

void Scaleform_GFx_DisplayObjectBase_InvalidateHitResult(void*);
void Scaleform_GFx_DisplayObjectBase_SetDirtyFlag(void*);
void Scaleform_GFx_DrawingContext_AcquirePath(void*, unsigned char);
void Scaleform_GFx_DrawingContext_EndFill(void*);

void Graphics::endFill()
{
    Scaleform_GFx_DisplayObjectBase_SetDirtyFlag(m48);
    Scaleform_GFx_DisplayObjectBase_InvalidateHitResult(m48);
    Scaleform_GFx_DrawingContext_AcquirePath(m40, 1);
    Scaleform_GFx_DrawingContext_EndFill(m40);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Graphics_endFill

// @f4 0x14225b210  Scaleform/gfx/as3/obj/display/as3_obj_display_displayobject.cpp:1094
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_filtersGet_AS3_Obj_Display_All {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_filtersGet_SPtr(void*, Object*);

void* Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_filtersGet_AS3_Obj_Display_All(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_filtersGet_SPtr(apArg1, apArg2);
    return apArg2;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_filtersGet_AS3_Obj_Display_All

// @f4 0x14225b6b0  Scaleform/gfx/as3/obj/display/as3_obj_display_bitmapdata.cpp:544
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_BitmapData_floodFill {
struct BitmapData;
struct Object2;
struct Object3;

struct BitmapData
{
    uint8_t pad0[0x28];
    Object2* m28;
    void floodFill(void* apArg2, long apArg3, long apArg4, unsigned long apArg5);
};

struct Object2
{
    uint8_t pad0[0x80];
    void* m80;
};

struct Object3
{
    uint8_t pad0[0x18];
    int m18;
};

struct StackObj28
{
    int m0;
    int m4;
    Object3* m8;
};

void* Scaleform_GFx_AS3_VM_Error_ctor(void*, int, void*);
void Scaleform_GFx_AS3_VM_ThrowArgumentError(void*, void*);
void Scaleform_GFx_ASStringNode_ReleaseNode(void*);
void* Scaleform_GFx_AS3_Instances_fl_display_BitmapData_getDrawableImageFromBitmapData(void*, void*);
void Scaleform_Render_DrawableImage_FloodFill(void*, void*, void*);

void BitmapData::floodFill(void* apArg2, long x, long y, unsigned long color)
{
    StackObj28 tmp;
    unsigned int tmp2;
    void* result = Scaleform_GFx_AS3_Instances_fl_display_BitmapData_getDrawableImageFromBitmapData(this, this);
    if (result == 0)
    {
        void* value2 = (&m28->m80)[0];
        void* result2 = Scaleform_GFx_AS3_VM_Error_ctor(&tmp, 0x7df, value2);
        Scaleform_GFx_AS3_VM_ThrowArgumentError(value2, result2);
        Object3* node = tmp.m8;
        if (--node->m18 == 0)
        {
            Scaleform_GFx_ASStringNode_ReleaseNode(node);
        }
        return;
    }
    tmp.m0 = x;
    tmp.m4 = y;
    tmp2 = color;
    Scaleform_Render_DrawableImage_FloodFill(result, &tmp, &tmp2);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_BitmapData_floodFill

// @f4 0x14225b750  Scaleform/gfx/as3/obj/display/as3_obj_display_stage.cpp:628
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Stage_focusGet_AS3_Obj_Display_All {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void Scaleform_GFx_AS3_Instances_fl_display_Stage_focusGet_SPtr(void*, Object*);

void* Scaleform_GFx_AS3_Instances_fl_display_Stage_focusGet_AS3_Obj_Display_All(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    Scaleform_GFx_AS3_Instances_fl_display_Stage_focusGet_SPtr(apArg1, apArg2);
    return apArg2;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Stage_focusGet_AS3_Obj_Display_All

// @f4 0x14225b8a0  Scaleform/gfx/as3/obj/display/as3_obj_display_interactiveobject.cpp:107
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_InteractiveObject_focusRectGet {
namespace Scaleform
{
namespace GFx
{
namespace AS3
{

class Value
{
public:
    enum KindType
    {
        kUndefined = 0,
        kBoolean = 1,
        kObject = 12
    };

    union VU
    {
        bool VBool;
        void* VObj;
        struct
        {
            void* V1;
            void* V2;
        } VS;

        VU(bool v) : VBool(v) {}
        VU(void* v) : VObj(v) {}
    };

    void ReleaseInternal();

private:
    void ReleaseWeakRef();

public:
    KindType GetKind() const
    {
        return static_cast<KindType>(Flags & 0x1F);
    }

    bool IsWeakRef() const
    {
        return ((Flags >> 9) & 1) != 0;
    }

    void Release()
    {
        if (GetKind() > 9)
        {
            if (IsWeakRef())
                ReleaseWeakRef();
            else
                ReleaseInternal();
        }
    }

    void SetKind(KindType k)
    {
        Flags = (Flags & ~0x1Fu) | static_cast<unsigned long>(k);
    }

    void SetBool(bool v)
    {
        Release();
        SetKind(kBoolean);
        value = VU(v);
    }

    void SetNull()
    {
        Release();
        SetKind(kObject);
        value = VU(nullptr);
    }

    unsigned long Flags;
    uint64_t Bonus;
    VU value;
};

}
}
}

extern "C" void Scaleform_GFx_AS3_Value_ReleaseInternal(Scaleform::GFx::AS3::Value* apValue);

namespace Scaleform
{
namespace GFx
{
namespace AS3
{

inline void Value::ReleaseInternal()
{
    Scaleform_GFx_AS3_Value_ReleaseInternal(this);
}

namespace Instances
{
namespace fl_display
{

struct InteractiveObjectImpl
{
    uint8_t aPad00[0xB8];
    uint32_t uiFlags;
};

class InteractiveObject
{
public:
    uint8_t aPad00[0x60];
    InteractiveObjectImpl* pDispObj;

    void focusRectGet(Value& result);
};

// src: PC_PDB_2019 0x14225b8a0
void InteractiveObject::focusRectGet(Value& result)
{
    if ((pDispObj->uiFlags & 0x60) != 0)
    {
        result.SetBool((pDispObj->uiFlags & 0x60) == 0x60);
    }
    else
    {
        result.SetNull();
    }
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_InteractiveObject_focusRectGet

// @f4 0x14225b950  Scaleform/gfx/as3/obj/display/as3_obj_display_interactiveobject.cpp:118
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_InteractiveObject_focusRectSet {
struct Target
{
    uint8_t unk00[0xb8];
    uint32_t flags;
};

struct InteractiveObject
{
    uint8_t unk00[0x60];
    Target* target;
    void focusRectSet(void* unused, uint8_t* source);
};

bool Scaleform_GFx_AS3_Value_Convert2Boolean(void* source);

void InteractiveObject::focusRectSet(void* result, uint8_t* value)
{
    if ((*value & 0x1f) != 0)
    {
        Target* target = this->target;
        if (Scaleform_GFx_AS3_Value_Convert2Boolean(value))
        {
            target->flags |= 0x180;
        }
        else
        {
            target->flags &= 0xffffff7f;
            target->flags |= 0x100;
        }
    }
    else
    {
        this->target->flags &= 0xffffff9f;
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_InteractiveObject_focusRectSet

// @f4 0x14225b9c0  Scaleform/gfx/as3/obj/display/as3_obj_display_stage.cpp:272
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Stage_focusSet {
// Scaleform::GFx::AS3::Instances::fl_display::Stage::focusSet
// src: PC_PDB_2019 0x14225b9c0

class MemoryManager {
public:
    virtual void unk00();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void unk48();
    virtual void unk50();
    virtual void Realloc();
    virtual void Free(void* block);
};


struct RefBase {
    uint64_t unk00;
    int32_t refCount;
};


struct Handle {
    int32_t refCount;
    uint32_t unk04;
    union {
        RefObject* object;
        RefObject* target;
    };
};

struct FocusSlot {
    Handle* handle;
    uint8_t pad[0x58];
};

struct Table {
    uint8_t pad0[0x2978];
    FocusSlot slots[15];
    uint8_t pad1[0x3c];
    uint8_t index;
};

struct ObjectC {
    uint8_t unk00[0x10];
    Table* table;
};

struct ObjectB {
    uint8_t unk00[0x2d0];
    ObjectC* ptr2d0;
};

struct ObjectA {
    uint8_t unk00[0x80];
    ObjectB* ptr80;
};

namespace Scaleform {
namespace GFx {
namespace AS3 {

class Value {
};

namespace Instances {
namespace fl_display {

class InteractiveObject {
public:
    uint8_t unk00[0x60];
    RefObject* focusObject;
};

class Stage {
public:
    void focusSet(const Value& result, InteractiveObject* value);

private:
    uint8_t unk00[0x28];
    ObjectA* objectA;
};

} // namespace fl_display
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

extern MemoryManager* Scaleform_Memory_pGlobalHeap;

void Scaleform_RefCountNTSImpl_Release(RefObject* object);
void Scaleform_GFx_MovieImpl_SetKeyboardFocusTo(Table* table, RefObject* object, int arg, int flags);

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Instances {
namespace fl_display {

void Stage::focusSet(const Value& result, InteractiveObject* value)
{
    RefObject* newObject = 0;
    ObjectB* holder = objectA->ptr80;

    if (value != 0) {
        newObject = value->focusObject;
        if (newObject != 0)
            ++newObject->refCount;
    }

    Table* table = holder->ptr2d0->table;
    RefObject* oldObject = 0;

    uint64_t index = table->index;
    FocusSlot* slot = &table->slots[index];
    Handle* handle = slot->handle;

    if (handle != 0) {
        RefObject* current = handle->object;
        if (current != 0) {
            oldObject = handle->target;
            int32_t count = current->refCount;
            if (count == 0) {
                oldObject = 0;
            } else {
                oldObject->refCount = ++count;
                int32_t* pBaseCount = &((RefBase*)oldObject)->refCount;
                ++*pBaseCount;
                Scaleform_RefCountNTSImpl_Release(oldObject);
            }
        } else {
            if (--handle->refCount == 0)
                Scaleform_Memory_pGlobalHeap->Free(handle);
            slot->handle = 0;
        }
    }

    if (oldObject != newObject)
        Scaleform_GFx_MovieImpl_SetKeyboardFocusTo(holder->ptr2d0->table, newObject, 0, 3);

    if (oldObject != 0)
        Scaleform_RefCountNTSImpl_Release(oldObject);
    if (newObject != 0)
        Scaleform_RefCountNTSImpl_Release(newObject);
}

} // namespace fl_display
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Stage_focusSet

// @f4 0x14225bab0  Scaleform/gfx/as3/obj/display/as3_obj_display_framelabel.cpp:50
// Same code as 0x1421a5df0 (matched). Original name unknown.

void Scaleform_GFx_AS3_Instances_fl_display_FrameLabel_frameGet(char* self, unsigned long& result)
{
    result = *reinterpret_cast<unsigned long*>(self + 0x40);
}

// @f4 0x14225bb40  Scaleform/gfx/as3/obj/display/as3_obj_display_stage.cpp:286
struct InterfaceB {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual float unk48();
};

struct InterfaceA {
    virtual void unk00();
    virtual InterfaceB* unk08();
};

struct HolderD {
    uint8_t unk00[0x10];
    InterfaceA* unk10;
};

struct HolderC {
    uint8_t unk00[0x2d0];
    HolderD* unk2d0;
};

struct HolderB {
    uint8_t unk00[0x80];
    HolderC* unk80;
};

struct HolderA {
    uint8_t unk00[0x28];
    HolderB* unk28;
};

void Scaleform_GFx_AS3_Instances_fl_display_Stage_frameRateGet(HolderA* source, double* result)
{
    HolderB* b = source->unk28;
    HolderC* c = b->unk80;
    HolderD* d = c->unk2d0;
    InterfaceA* a = d->unk10;
    InterfaceB* iface = a->unk08();
    *result = (double)iface->unk48();
}

// @f4 0x14225bb80  Scaleform/gfx/as3/obj/display/as3_obj_display_stage.cpp:295
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Stage_frameRateSet {
namespace Scaleform {
namespace GFx {

// The player's user interface object: takes the messages for the ActionScript programmer.
class FlashUI
{
public:
    enum OutputMessageType { Output_Message, Output_Error, Output_Warning };

    virtual ~FlashUI();
    virtual void Output(OutputMessageType type, const char* message);
};

namespace AS3 {

class Value;

class VM
{
public:
    uint64_t unk00, unk08, unk10, unk18;
    FlashUI* pUI;
};

// Type information of an ActionScript object.
class Traits
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    VM* pVM;
};

namespace Instances {
namespace fl_display {

class Stage
{
public:
    void frameRateSet(const Value& result, double value);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method Stage::frameRateSet() is not implemented"
void Stage::frameRateSet(const Value&, double)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method Stage::frameRateSet() is not implemented\n");
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Stage_frameRateSet

// @f4 0x14225bbb0  Scaleform/gfx/as3/obj/display/as3_obj_display_movieclip.cpp:236
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_MovieClip_framesLoadedGet {
struct MovieClip;
struct Object2;
struct Sprite;

struct MovieClip
{
    uint8_t pad0[0x60];
    Sprite* m60; // +0x60
    void framesLoadedGet(Object2* apArg2);
};

struct Object2
{
    int m0; // +0x0
};

struct Sprite
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void vf75();
    virtual void vf76();
    virtual void vf77();
    virtual void vf78();
    virtual void vf79();
    virtual void vf80();
    virtual void vf81();
    virtual void vf82();
    virtual void vf83();
    virtual void vf84();
    virtual void vf85();
    virtual void vf86();
    virtual void vf87();
    virtual void vf88();
    virtual void vf89();
    virtual void vf90();
    virtual void vf91();
    virtual void vf92();
    virtual void vf93();
    virtual void vf94();
    virtual void vf95();
    virtual void vf96();
    virtual void vf97();
    virtual void vf98();
    virtual void vf99();
    virtual void vf100();
    virtual void vf101();
    virtual void vf102();
    virtual void vf103();
    virtual void vf104();
    virtual void vf105();
    virtual void vf106();
    virtual void vf107();
    virtual void vf108();
    virtual void vf109();
    virtual void vf110();
    virtual int vf111(Object2*);
};


void MovieClip::framesLoadedGet(Object2* result)
{
    if (m60 == 0)
    {
        result->m0 = 1;
        return;
    }
    result->m0 = m60->vf111(result);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_MovieClip_framesLoadedGet

// @f4 0x14225bbe0  Scaleform/gfx/as3/obj/display/as3_obj_display_stage.cpp:303
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Stage_fullScreenHeightGet {
namespace Scaleform {
typedef unsigned long UInt32;
namespace GFx {

// The player's user interface object: takes the messages for the ActionScript programmer.
class FlashUI
{
public:
    enum OutputMessageType { Output_Message, Output_Error, Output_Warning };

    virtual ~FlashUI();
    virtual void Output(OutputMessageType type, const char* message);
};

namespace AS3 {

class VM
{
public:
    uint64_t unk00, unk08, unk10, unk18;
    FlashUI* pUI;
};

// Type information of an ActionScript object.
class Traits
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    VM* pVM;
};

namespace Instances {
namespace fl_display {

class Stage
{
public:
    void fullScreenHeightGet(UInt32& result);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method Stage::fullScreenHeightGet() is not implemented"
void Stage::fullScreenHeightGet(UInt32&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method Stage::fullScreenHeightGet() is not implemented\n");
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Stage_fullScreenHeightGet

// @f4 0x14225bc10  Scaleform/gfx/as3/obj/display/as3_obj_display_stage.cpp:634
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Stage_fullScreenSourceRectGet_AS3_Obj_Display_All {
namespace Scaleform { namespace GFx { namespace AS3 {

namespace Instances { namespace fl_geom { class Rectangle; } }

struct StringConst { char d[8]; };
extern StringConst str_The_method_Stage_fullScreenSourceRectGet;

class ErrorHandler {
public:
    virtual void v0();
    virtual void ThrowError(int code, const StringConst* msg);   // src: reasoned
};

struct ErrorOwner {
    char pad[0x20];
    ErrorHandler* handler;
};

struct VMData {
    char pad[0x80];
    ErrorOwner* owner;
};

template <class T>
class SPtr {
public:
    T* pObject;
};

namespace Instances { namespace fl_display {

class Stage {
public:
    SPtr<fl_geom::Rectangle> fullScreenSourceRectGet();

    char pad[0x28];
    VMData* vm;
};

// src: PDB
SPtr<fl_geom::Rectangle> Stage::fullScreenSourceRectGet()
{
    SPtr<fl_geom::Rectangle> result;
    result.pObject = 0;
    vm->owner->handler->ThrowError(2, &str_The_method_Stage_fullScreenSourceRectGet);
    return result;
}

}}

}}}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Stage_fullScreenSourceRectGet_AS3_Obj_Display_All

// @f4 0x14225bc50  Scaleform/gfx/as3/obj/display/as3_obj_display_stage.cpp:310
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Stage_fullScreenSourceRectGet_SPtr {
namespace Scaleform {
namespace GFx {

// The player's user interface object: takes the messages for the ActionScript programmer.
class FlashUI
{
public:
    enum OutputMessageType { Output_Message, Output_Error, Output_Warning };

    virtual ~FlashUI();
    virtual void Output(OutputMessageType type, const char* message);
};

namespace AS3 {

template <class T> class SPtr;

class VM
{
public:
    uint64_t unk00, unk08, unk10, unk18;
    FlashUI* pUI;
};

// Type information of an ActionScript object.
class Traits
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    VM* pVM;
};

namespace Instances {
namespace fl_geom { class Rectangle; }
namespace fl_display {

class Stage
{
public:
    void fullScreenSourceRectGet(SPtr<fl_geom::Rectangle>& result);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method Stage::fullScreenSourceRectGet() is not implemented"
void Stage::fullScreenSourceRectGet(SPtr<fl_geom::Rectangle>&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method Stage::fullScreenSourceRectGet() is not implemented\n");
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Stage_fullScreenSourceRectGet_SPtr

// @f4 0x14225bc80  Scaleform/gfx/as3/obj/display/as3_obj_display_stage.cpp:317
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Stage_fullScreenSourceRectSet {
namespace Scaleform {
namespace GFx {

// The player's user interface object: takes the messages for the ActionScript programmer.
class FlashUI
{
public:
    enum OutputMessageType { Output_Message, Output_Error, Output_Warning };

    virtual ~FlashUI();
    virtual void Output(OutputMessageType type, const char* message);
};

namespace AS3 {

class Value;

class VM
{
public:
    uint64_t unk00, unk08, unk10, unk18;
    FlashUI* pUI;
};

// Type information of an ActionScript object.
class Traits
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    VM* pVM;
};

namespace Instances {
namespace fl_geom { class Rectangle; }
namespace fl_display {

class Stage
{
public:
    void fullScreenSourceRectSet(const Value& result, fl_geom::Rectangle* value);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method Stage::fullScreenSourceRectSet() is not implemented"
void Stage::fullScreenSourceRectSet(const Value&, fl_geom::Rectangle*)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method Stage::fullScreenSourceRectSet() is not implemented\n");
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Stage_fullScreenSourceRectSet

// @f4 0x14225bcb0  Scaleform/gfx/as3/obj/display/as3_obj_display_stage.cpp:324
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Stage_fullScreenWidthGet {
namespace Scaleform {
typedef unsigned long UInt32;
namespace GFx {

// The player's user interface object: takes the messages for the ActionScript programmer.
class FlashUI
{
public:
    enum OutputMessageType { Output_Message, Output_Error, Output_Warning };

    virtual ~FlashUI();
    virtual void Output(OutputMessageType type, const char* message);
};

namespace AS3 {

class VM
{
public:
    uint64_t unk00, unk08, unk10, unk18;
    FlashUI* pUI;
};

// Type information of an ActionScript object.
class Traits
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    VM* pVM;
};

namespace Instances {
namespace fl_display {

class Stage
{
public:
    void fullScreenWidthGet(UInt32& result);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method Stage::fullScreenWidthGet() is not implemented"
void Stage::fullScreenWidthGet(UInt32&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method Stage::fullScreenWidthGet() is not implemented\n");
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Stage_fullScreenWidthGet

// @f4 0x14225bce0  Scaleform/gfx/as3/obj/display/as3_obj_display_bitmapdata.cpp:1097
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_BitmapData_generateFilterRect_AS3_Obj_Display_All {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void Scaleform_GFx_AS3_Instances_fl_display_BitmapData_generateFilterRect_SPtr(void*, Object*);

void* Scaleform_GFx_AS3_Instances_fl_display_BitmapData_generateFilterRect_AS3_Obj_Display_All(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    Scaleform_GFx_AS3_Instances_fl_display_BitmapData_generateFilterRect_SPtr(apArg1, apArg2);
    return apArg2;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_BitmapData_generateFilterRect_AS3_Obj_Display_All

// @f4 0x14225c020  Scaleform/gfx/as3/obj/display/as3_obj_display_displayobject.cpp:1136
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_getBounds_AS3_Obj_Display_All {
struct DisplayObject;

struct DisplayObject
{
    void* m0; // +0x0
};

void Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_getBounds_SPtr(void*, DisplayObject*);

void* Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_getBounds_AS3_Obj_Display_All(void* apArg1, DisplayObject* apArg2)
{
    apArg2->m0 = 0;
    Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_getBounds_SPtr(apArg1, apArg2);
    return apArg2;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_getBounds_AS3_Obj_Display_All

// @f4 0x14225c370  Scaleform/gfx/as3/obj/display/as3_obj_display_displayobjectcontainer.cpp:468
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_DisplayObjectContainer_getChildAt_AS3_Obj_Display_All {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void Scaleform_GFx_AS3_Instances_fl_display_DisplayObjectContainer_getChildAt_SPtr(void*, Object*);

void* Scaleform_GFx_AS3_Instances_fl_display_DisplayObjectContainer_getChildAt_AS3_Obj_Display_All(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    Scaleform_GFx_AS3_Instances_fl_display_DisplayObjectContainer_getChildAt_SPtr(apArg1, apArg2);
    return apArg2;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_DisplayObjectContainer_getChildAt_AS3_Obj_Display_All

// @f4 0x14225c390  Scaleform/gfx/as3/obj/display/as3_obj_display_displayobjectcontainer.cpp:237
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_DisplayObjectContainer_getChildAt_SPtr {
// The display object's AVM view keeps its container object one level down:
// a virtual call on the view returns an interior pointer 0x48 bytes into it.
namespace Scaleform { namespace GFx {

struct ASStringNode;
struct RefCountedObject;
struct DisplayObjContainer;
struct HostObject;

extern "C" void Scaleform_GFx_ASStringNode_ReleaseNode(ASStringNode* node);
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RefCountedObject* object);
extern "C" void* Scaleform_GFx_AS3_VM_Error_ctor(void* error, int id, void* vm);
extern "C" void Scaleform_GFx_AS3_VM_ThrowRangeError(void* vm, const void* error);

struct ASStringNode {
    unsigned char reserved[0x18];
    int refCount;
    void ReleaseNode() { Scaleform_GFx_ASStringNode_ReleaseNode(this); }
};

struct VMError {
    unsigned char reserved[8];
    ASStringNode* node;
};

struct RefCountedObject {
    unsigned char reserved[0x20];
    uint32_t refCount;
};

struct ViewBase {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void* GetContainerObject();
};

struct DisplayObjContainer {
    uint32_t slots[0x1b];
    uint8_t reserved;
    uint8_t kind;
};

struct HostObject {
    unsigned char reserved[0x80];
    void* vm;
};

namespace AS3 {

template <class T> class SPtr {
public:
    T* pObject;
    SPtr& operator=(const SPtr& other) {
        if (&other != this) {
            RefCountedObject* incoming = (RefCountedObject*)other.pObject;
            incoming->refCount++;
            incoming->refCount &= 0x8fbfffffu;
            RefCountedObject* held = (RefCountedObject*)pObject;
            if (held) {
                if ((uintptr_t)held & 1)
                    pObject = (T*)((uintptr_t)held - 1);
                else if (held->refCount & 0x3fffffu) {
                    held->refCount--;
                    Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(held);
                }
            }
            pObject = other.pObject;
        }
        return *this;
    }
};

namespace Instances { namespace fl_display {

class DisplayObject;
class InteractiveObject {};

class DisplayObjectContainer : public InteractiveObject {
public:
    void getChildAt(SPtr<DisplayObject>& result, long index);

private:
    unsigned char reserved0[0x28];
    HostObject* host;
    unsigned char reserved1[0x30];
    DisplayObjContainer* displayContainer;
};

}} // namespace Instances::fl_display

class AvmDisplayObjContainer {};
extern "C" void Scaleform_GFx_AS3_AvmDisplayObjContainer_GetAS3ChildAt(AvmDisplayObjContainer* self,
    SPtr<Instances::fl_display::DisplayObject>& result, uint32_t index);

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

static Scaleform::GFx::AS3::AvmDisplayObjContainer* GetContainer(
    Scaleform::GFx::DisplayObjContainer* display)
{
    using namespace Scaleform::GFx;
    if (!display)
        return nullptr;
    ViewBase* view = (ViewBase*)(void*)&display->slots[display->kind];
    void* inner = view->GetContainerObject();
    return inner ? (AS3::AvmDisplayObjContainer*)((unsigned char*)inner - 0x48) : nullptr;
}

// src: PC_PDB_2019 0x14225c390
void Scaleform::GFx::AS3::Instances::fl_display::DisplayObjectContainer::getChildAt(
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject>& result,
    long index)
{
    using namespace Scaleform::GFx;
    uint32_t childIndex = (uint32_t)index;
    AS3::SPtr<DisplayObject> obj;
    VMError error;
    Scaleform_GFx_AS3_AvmDisplayObjContainer_GetAS3ChildAt(GetContainer(this->displayContainer), obj, childIndex);

    RefCountedObject* incoming = (RefCountedObject*)obj.pObject;
    if (!incoming) {
        HostObject* host = this->host;
        void* vm = host->vm;
        void* thrown = Scaleform_GFx_AS3_VM_Error_ctor(&error, 0x7d6, vm);
        Scaleform_GFx_AS3_VM_ThrowRangeError(vm, thrown);
        ASStringNode* n = error.node;
        if (--n->refCount == 0)
            n->ReleaseNode();
    } else {
        result = obj;
    }

    RefCountedObject* dying = (RefCountedObject*)obj.pObject;
    if (dying && !((uintptr_t)dying & 1)) {
        if (dying->refCount & 0x3fffffu) {
            dying->refCount--;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(dying);
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_DisplayObjectContainer_getChildAt_SPtr

// @f4 0x14225c4a0  Scaleform/gfx/as3/obj/display/as3_obj_display_displayobjectcontainer.cpp:474
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_DisplayObjectContainer_getChildByName_AS3_Obj_Display_All {
struct ASString;

struct ASString
{
    void* m0; // +0x0
};

void Scaleform_GFx_AS3_Instances_fl_display_DisplayObjectContainer_getChildByName_SPtr(void*, ASString*);

void* Scaleform_GFx_AS3_Instances_fl_display_DisplayObjectContainer_getChildByName_AS3_Obj_Display_All(void* apArg1, ASString* apArg2)
{
    apArg2->m0 = 0;
    Scaleform_GFx_AS3_Instances_fl_display_DisplayObjectContainer_getChildByName_SPtr(apArg1, apArg2);
    return apArg2;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_DisplayObjectContainer_getChildByName_AS3_Obj_Display_All

// @f4 0x14225c5c0  Scaleform/gfx/as3/obj/display/as3_obj_display_displayobjectcontainer.cpp:263
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_DisplayObjectContainer_getChildIndex {
namespace Scaleform {
namespace GFx {

class DisplayObjectBase;

class DisplayList {
public:
    intptr_t FindDisplayIndex(const DisplayObjectBase* ch) const throw();
};

class DisplayObject {
public:
    uint8_t pad0[0xd8];
    DisplayList mDisplayList;
};

class ASStringNode {
public:
    uint8_t pad0[0x18];
    uint32_t RefCount;

    void ReleaseNode() throw();
};

namespace AS3 {

class VM {
public:
    enum ErrorID {
        eNullPointerError = 2007,
        eParamMustBeChildError = 2025
    };

    class Error {
    public:
        Error(ErrorID id, VM& vm) throw();
        ~Error() throw() {
            ASStringNode* node = pNode;
            if (--node->RefCount == 0) {
                node->ReleaseNode();
            }
        }
        uint64_t pad0;
        ASStringNode* pNode;
    };

    void ThrowUninitializedError(const Error& e) throw();
};

struct Traits {
    uint8_t pad0[0x80];
    VM* pVM;
};

namespace Instances {
namespace fl_display {

class DisplayObject {
public:
    uint8_t pad0[0x28];
    Traits* pTraits;
    uint8_t pad30[0x30];
    Scaleform::GFx::DisplayObject* pDispObj;
};

class DisplayObjectContainer : public DisplayObject {
public:
    void getChildIndex(long& result, DisplayObject* child);
};

} // namespace fl_display
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

extern "C" void Scaleform_GFx_AS3_VM_ThrowArgumentError(Scaleform::GFx::AS3::VM* vm, const Scaleform::GFx::AS3::VM::Error& e) throw();

// src: PC_PDB_2019 0x14225c5c0
void Scaleform::GFx::AS3::Instances::fl_display::DisplayObjectContainer::getChildIndex(
    long& result, DisplayObject* child) {
    if (!child) {
        VM* vm = pTraits->pVM;
        vm->ThrowUninitializedError(VM::Error(VM::eNullPointerError, *vm));
        return;
    }

    intptr_t idx = pDispObj->mDisplayList.FindDisplayIndex(
        reinterpret_cast<const Scaleform::GFx::DisplayObjectBase*>(child->pDispObj));
    if (idx < 0) {
        VM* vm = pTraits->pVM;
        Scaleform_GFx_AS3_VM_ThrowArgumentError(vm, VM::Error(VM::eParamMustBeChildError, *vm));
        return;
    }

    result = static_cast<long>(idx);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_DisplayObjectContainer_getChildIndex

// @f4 0x14225c670  Scaleform/gfx/as3/obj/display/as3_obj_display_bitmapdata.cpp:1103
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_BitmapData_getColorBoundsRect_AS3_Obj_Display_All {
// src: PC_PDB_2019 0x14225c670
namespace Scaleform { namespace GFx { namespace AS3 {

namespace Instances {
namespace fl_geom {
class Rectangle {
public:
    float x;
    float y;
    float width;
    float height;
};
}
namespace fl {
class Object {};
}
}

template<class T>
class SPtr {
public:
    T* pObject;
    SPtr() : pObject(0) {}
    SPtr(const SPtr& other) : pObject(other.pObject) {}
    ~SPtr() {}
};

namespace Instances {
namespace fl_display {

class BitmapData : public fl::Object {
public:
    SPtr<fl_geom::Rectangle> getColorBoundsRect(unsigned long mask, unsigned long color, bool findColor);
    void getColorBoundsRect(SPtr<fl_geom::Rectangle>& result, unsigned long mask, unsigned long color, bool findColor);
};

SPtr<fl_geom::Rectangle> BitmapData::getColorBoundsRect(unsigned long mask, unsigned long color, bool findColor)
{
    SPtr<fl_geom::Rectangle> result;
    getColorBoundsRect(result, mask, color, findColor);
    return result;
}

}
}

}}}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_BitmapData_getColorBoundsRect_AS3_Obj_Display_All

// @f4 0x14225c9a0  Scaleform/gfx/as3/obj/display/as3_obj_display_loaderinfo.cpp:524
namespace ns_Scaleform_GFx_AS3_Classes_fl_display_LoaderInfo_getLoaderInfoByDefinition {
namespace Scaleform {
namespace GFx {

// The player's user interface object: takes the messages for the ActionScript programmer.
class FlashUI
{
public:
    enum OutputMessageType { Output_Message, Output_Error, Output_Warning };

    virtual ~FlashUI();
    virtual void Output(OutputMessageType type, const char* message);
};

namespace AS3 {

class Value;
template <class T> class SPtr;

class VM
{
public:
    uint64_t unk00, unk08, unk10, unk18;
    FlashUI* pUI;
};

// Type information of an ActionScript object.
class Traits
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    VM* pVM;
};

namespace Instances {
namespace fl_display { class LoaderInfo; }
}

namespace Classes {
namespace fl_display {

class LoaderInfo
{
public:
    void getLoaderInfoByDefinition(SPtr<Instances::fl_display::LoaderInfo>& result, const Value&);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method class_::LoaderInfo::getLoaderInfoByDefinition() is not implemented"
void LoaderInfo::getLoaderInfoByDefinition(SPtr<Instances::fl_display::LoaderInfo>&, const Value&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method class_::LoaderInfo::getLoaderInfoByDefinition() is not implemented\n");
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_display_LoaderInfo_getLoaderInfoByDefinition

// @f4 0x14225c9d0  Scaleform/gfx/as3/obj/display/as3_obj_display_displayobjectcontainer.cpp:480
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_DisplayObjectContainer_getObjectsUnderPoint_AS3_Obj_Display_All {
struct Point;

struct Point
{
    void* m0; // +0x0
};

void Scaleform_GFx_AS3_Instances_fl_display_DisplayObjectContainer_getObjectsUnderPoint_SPtr(void*, Point*);

void* Scaleform_GFx_AS3_Instances_fl_display_DisplayObjectContainer_getObjectsUnderPoint_AS3_Obj_Display_All(void* apArg1, Point* apArg2)
{
    apArg2->m0 = 0;
    Scaleform_GFx_AS3_Instances_fl_display_DisplayObjectContainer_getObjectsUnderPoint_SPtr(apArg1, apArg2);
    return apArg2;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_DisplayObjectContainer_getObjectsUnderPoint_AS3_Obj_Display_All

// @f4 0x14225cd70  Scaleform/gfx/as3/obj/display/as3_obj_display_bitmapdata.cpp:606
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_BitmapData_getPixel32 {
struct BitmapData;
struct Traits;
struct Object3;
struct Object4;
struct Object5;

struct BitmapData
{
    uint8_t pad0[0x28];
    Traits* pTraits;
    void getPixel32(Object5* apArg2, long apArg3, long apArg4);
};

struct Traits
{
    uint8_t pad0[0x80];
    void* m80;
};

struct Object3
{
    uint8_t pad0[0x18];
    int m18;
};

struct Object4
{
    int m0;
};

struct Object5
{
    int m0;
};

struct StackObj28
{
    uint8_t pad0[0x8];
    Object3* m8;
};

void* Scaleform_GFx_AS3_VM_Error_ctor(void*, int, void*);
void Scaleform_GFx_AS3_VM_ThrowArgumentError(void*, void*);
void Scaleform_GFx_ASStringNode_ReleaseNode(void*);
void* Scaleform_GFx_AS3_Instances_fl_display_BitmapData_getDrawableImageFromBitmapData(void*, void*);
Object4* Scaleform_Render_DrawableImage_GetPixel32(void*, void*, int, int);

void BitmapData::getPixel32(Object5* apArg2, long x, long y)
{
    StackObj28 tmp;
    unsigned char tmp2[8];
    void* result = Scaleform_GFx_AS3_Instances_fl_display_BitmapData_getDrawableImageFromBitmapData(this, this);
    if (result == 0)
    {
        void* value2 = (&pTraits->m80)[0];
        void* result2 = Scaleform_GFx_AS3_VM_Error_ctor(&tmp, 0x7df, value2);
        Scaleform_GFx_AS3_VM_ThrowArgumentError(value2, result2);
        Object3* node = tmp.m8;
        if (--node->m18 == 0)
        {
            Scaleform_GFx_ASStringNode_ReleaseNode(node);
        }
    }
    else
    {
        Object4* result5 = (Object4*)(Scaleform_Render_DrawableImage_GetPixel32(result, tmp2, x, y));
        apArg2->m0 = result5->m0;
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_BitmapData_getPixel32

// @f4 0x14225ceb0  Scaleform/gfx/as3/obj/display/as3_obj_display_bitmapdata.cpp:1109
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_BitmapData_getPixels_AS3_Obj_Display_All {
struct Rectangle;

struct Rectangle
{
    void* m0; // +0x0
};

void Scaleform_GFx_AS3_Instances_fl_display_BitmapData_getPixels_SPtr(void*, Rectangle*);

void* Scaleform_GFx_AS3_Instances_fl_display_BitmapData_getPixels_AS3_Obj_Display_All(void* apArg1, Rectangle* apArg2)
{
    apArg2->m0 = 0;
    Scaleform_GFx_AS3_Instances_fl_display_BitmapData_getPixels_SPtr(apArg1, apArg2);
    return apArg2;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_BitmapData_getPixels_AS3_Obj_Display_All

// @f4 0x14225d0b0  Scaleform/gfx/as3/obj/display/as3_obj_display_displayobject.cpp:1142
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_getRect_AS3_Obj_Display_All {
struct DisplayObject;

struct DisplayObject
{
    void* m0; // +0x0
};

void Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_getRect_SPtr(void*, DisplayObject*);

void* Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_getRect_AS3_Obj_Display_All(void* apArg1, DisplayObject* apArg2)
{
    apArg2->m0 = 0;
    Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_getRect_SPtr(apArg1, apArg2);
    return apArg2;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_getRect_AS3_Obj_Display_All

// @f4 0x14225d400  Scaleform/gfx/as3/obj/display/as3_obj_display_bitmapdata.cpp:1115
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_BitmapData_getVector_AS3_Obj_Display_All {
struct Rectangle;

struct Rectangle
{
    void* m0; // +0x0
};

void Scaleform_GFx_AS3_Instances_fl_display_BitmapData_getVector_SPtr(void*, Rectangle*);

void* Scaleform_GFx_AS3_Instances_fl_display_BitmapData_getVector_AS3_Obj_Display_All(void* apArg1, Rectangle* apArg2)
{
    apArg2->m0 = 0;
    Scaleform_GFx_AS3_Instances_fl_display_BitmapData_getVector_SPtr(apArg1, apArg2);
    return apArg2;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_BitmapData_getVector_AS3_Obj_Display_All

// @f4 0x14225d620  Scaleform/gfx/as3/obj/display/as3_obj_display_displayobject.cpp:1154
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_globalToLocal3D_AS3_Obj_Display_All {
struct Point;

struct Point
{
    void* m0; // +0x0
};

void Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_globalToLocal3D_SPtr(void*, Point*);

void* Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_globalToLocal3D_AS3_Obj_Display_All(void* apArg1, Point* apArg2)
{
    apArg2->m0 = 0;
    Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_globalToLocal3D_SPtr(apArg1, apArg2);
    return apArg2;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_globalToLocal3D_AS3_Obj_Display_All

// @f4 0x14225d7f0  Scaleform/gfx/as3/obj/display/as3_obj_display_displayobject.cpp:1148
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_globalToLocal_AS3_Obj_Display_All {
struct Point;

struct Point
{
    void* m0; // +0x0
};

void Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_globalToLocal_SPtr(void*, Point*);

void* Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_globalToLocal_AS3_Obj_Display_All(void* apArg1, Point* apArg2)
{
    apArg2->m0 = 0;
    Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_globalToLocal_SPtr(apArg1, apArg2);
    return apArg2;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_globalToLocal_AS3_Obj_Display_All

// @f4 0x14225d970  Scaleform/gfx/as3/obj/display/as3_obj_display_movieclip.cpp:358
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_MovieClip_gotoAndPlay {
typedef uint64_t code_t(...);

uint64_t Scaleform_GFx_AS3_VM_Error_ctor(uint64_t, int, uint64_t);
uint64_t Scaleform_GFx_AS3_Value_Convert2UInt32(uint64_t, uint64_t, uint64_t);
void Scaleform_GFx_AS3_MovieRoot_ExecuteActionQueue(int64_t a1,int a2);
void Scaleform_GFx_AS3_MovieRoot_QueueFrameActions(int64_t a1);
void Scaleform_GFx_AS3_MovieRoot_RemoveActionQueueEntriesFor(int64_t a1,int a2,int64_t a3);
uint64_t Scaleform_GFx_AS3_VM_ThrowArgumentError(uint64_t, uint64_t);
void Scaleform_GFx_ASStringNode_ReleaseNode(void*);
uint64_t
Scaleform_GFx_AS3_Instances_fl_display_MovieClip_GetLabeledFrame(int64_t a1,int64_t *a2,int64_t a3,uint32_t *a4,uint32_t *a5);
int64_t Scaleform_GFx_AS3_Instances_fl_display_MovieClip_GetSceneInfo(int64_t a1,uint32_t a2);

void Scaleform_GFx_AS3_Instances_fl_display_MovieClip_gotoAndPlay(int64_t self,uint64_t result,uint32_t *frame,uint64_t scene)
{
  uint8_t *pb2;
  int64_t *pl3;
  uint64_t u4;
  int64_t l5;
  char c6;
  uint32_t u7;
  int i8;
  uint64_t u9;
  char *pc10;
  uint8_t h8 [4];
  int targetFrame [2];
  int r [2];
  struct { uint8_t m0[8]; int64_t m8; } s20;

  pl3 = *(int64_t **)(self + 0x60);
  if ((*frame & 0x1f) == 10) {
    c6 = (char)(Scaleform_GFx_AS3_Instances_fl_display_MovieClip_GetLabeledFrame(self,pl3,(int64_t)(frame),(uint32_t *)(scene),(uint32_t *)(targetFrame)));
    if (c6 == '\0') {
      u7 = (uint32_t)((**(code_t **)(*pl3 + 0x358))(pl3));
      Scaleform_GFx_AS3_Instances_fl_display_MovieClip_GetSceneInfo(self,u7);
      u4 = *(uint64_t *)(*(int64_t *)(self + 0x28) + 0x80);
      u9 = Scaleform_GFx_AS3_VM_Error_ctor((uint64_t)(s20.m0),0x83d,u4);
      Scaleform_GFx_AS3_VM_ThrowArgumentError(u4,u9);
      uint8_t* node = (uint8_t*)s20.m8;
      if (--*(int*)(node + 0x18) == 0) {
        Scaleform_GFx_ASStringNode_ReleaseNode(node);
      }
      return;
    }
  }
  else {
    pc10 = (char *)Scaleform_GFx_AS3_Value_Convert2UInt32((uint64_t)(frame),(uint64_t)(h8),(uint64_t)(r));
    if (*pc10 == '\0') {
      return;
    }
    targetFrame[0] = r[0] + -1;
  }
  l5 = *(int64_t *)(*(int64_t *)(self + 0x28) + 0x80);
  i8 = (int)((**(code_t **)(*pl3 + 0x358))(pl3));
  if (targetFrame[0] != i8) {
    Scaleform_GFx_AS3_MovieRoot_RemoveActionQueueEntriesFor(*(uint64_t *)(l5 + 0x2d0),3,*(uint64_t *)(self + 0x60));
    (**(code_t **)(*pl3 + 0x370))(pl3,targetFrame[0]);
  }
  (**(code_t **)(*pl3 + 0x390))(pl3,0);
  Scaleform_GFx_AS3_MovieRoot_QueueFrameActions(*(uint64_t *)(l5 + 0x2d0));
  if ((*(uint8_t *)(*(int64_t *)(l5 + 0x2d0) + 0x470) & 1) == 0) {
    pb2 = (uint8_t *)(*(int64_t *)(l5 + 0x2d0) + 0x470);
    *pb2 = *pb2 | 1;
    Scaleform_GFx_AS3_MovieRoot_ExecuteActionQueue(*(uint64_t *)(l5 + 0x2d0),0);
    Scaleform_GFx_AS3_MovieRoot_ExecuteActionQueue(*(uint64_t *)(l5 + 0x2d0),1);
    Scaleform_GFx_AS3_MovieRoot_ExecuteActionQueue(*(uint64_t *)(l5 + 0x2d0),3);
    pb2 = (uint8_t *)(*(int64_t *)(l5 + 0x2d0) + 0x470);
    *pb2 = *pb2 & 0xfe;
  }
  return;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_MovieClip_gotoAndPlay

// @f4 0x14225dc80  Scaleform/gfx/as3/obj/display/as3_obj_display_shape.cpp:68
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Shape_graphicsGet_AS3_Obj_Display_All {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void Scaleform_GFx_AS3_Instances_fl_display_Shape_graphicsGet_SPtr(void*, Object*);

void* Scaleform_GFx_AS3_Instances_fl_display_Shape_graphicsGet_AS3_Obj_Display_All(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    Scaleform_GFx_AS3_Instances_fl_display_Shape_graphicsGet_SPtr(apArg1, apArg2);
    return apArg2;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Shape_graphicsGet_AS3_Obj_Display_All

// @f4 0x14225dca0  Scaleform/gfx/as3/obj/display/as3_obj_display_shape.cpp:50
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Shape_graphicsGet_SPtr {
// src: PC_PDB_2019 0x14225dca0 (function name, class names)
// src: PDB 1.10.155 (members, parameter names, layouts, base classes, template arguments, virtual slots)
namespace Scaleform
{
    // src: PDB 1.10.155 (member, destructor)
    class RefCountNTSImplCore
    {
    public:
        virtual ~RefCountNTSImplCore();

        mutable int RefCount;
    };

    // src: PDB 1.10.155 (base, AddRef, Release)
    class RefCountNTSImpl : public RefCountNTSImplCore
    {
    public:
        void AddRef() const { RefCount++; }
        void Release() const;
    };

    // src: PDB 1.10.155 (base)
    template <class Type, int StatId>
    class RefCountBaseNTS : public RefCountNTSImpl
    {
    };

    // src: PDB 1.10.155 (member, operator->, conversion, assignment); the library declares the assignment forced inline (SF_INLINE)
    template <class Type>
    class Ptr
    {
    public:
        __forceinline Type* operator->() const { return pObject; }
        __forceinline operator Type*() const { return pObject; }

        __forceinline const Ptr& operator=(Type* object)
        {
            if (object)
            {
                object->AddRef();
            }
            if (pObject)
            {
                pObject->Release();
            }
            pObject = object;
            return *this;
        }

        Type* pObject;
    };

    namespace GFx
    {
        // src: PDB 1.10.155 (base)
        class DrawingContext : public RefCountBaseNTS<DrawingContext, 322>
        {
        };

        // src: PDB 1.10.155 (virtual slot 83; the rest are unnamed placeholders)
        class DisplayObject
        {
        public:
            virtual ~DisplayObject();
            virtual void unknown008();
            virtual void unknown010();
            virtual void unknown018();
            virtual void unknown020();
            virtual void unknown028();
            virtual void unknown030();
            virtual void unknown038();
            virtual void unknown040();
            virtual void unknown048();
            virtual void unknown050();
            virtual void unknown058();
            virtual void unknown060();
            virtual void unknown068();
            virtual void unknown070();
            virtual void unknown078();
            virtual void unknown080();
            virtual void unknown088();
            virtual void unknown090();
            virtual void unknown098();
            virtual void unknown0a0();
            virtual void unknown0a8();
            virtual void unknown0b0();
            virtual void unknown0b8();
            virtual void unknown0c0();
            virtual void unknown0c8();
            virtual void unknown0d0();
            virtual void unknown0d8();
            virtual void unknown0e0();
            virtual void unknown0e8();
            virtual void unknown0f0();
            virtual void unknown0f8();
            virtual void unknown100();
            virtual void unknown108();
            virtual void unknown110();
            virtual void unknown118();
            virtual void unknown120();
            virtual void unknown128();
            virtual void unknown130();
            virtual void unknown138();
            virtual void unknown140();
            virtual void unknown148();
            virtual void unknown150();
            virtual void unknown158();
            virtual void unknown160();
            virtual void unknown168();
            virtual void unknown170();
            virtual void unknown178();
            virtual void unknown180();
            virtual void unknown188();
            virtual void unknown190();
            virtual void unknown198();
            virtual void unknown1a0();
            virtual void unknown1a8();
            virtual void unknown1b0();
            virtual void unknown1b8();
            virtual void unknown1c0();
            virtual void unknown1c8();
            virtual void unknown1d0();
            virtual void unknown1d8();
            virtual void unknown1e0();
            virtual void unknown1e8();
            virtual void unknown1f0();
            virtual void unknown1f8();
            virtual void unknown200();
            virtual void unknown208();
            virtual void unknown210();
            virtual void unknown218();
            virtual void unknown220();
            virtual void unknown228();
            virtual void unknown230();
            virtual void unknown238();
            virtual void unknown240();
            virtual void unknown248();
            virtual void unknown250();
            virtual void unknown258();
            virtual void unknown260();
            virtual void unknown268();
            virtual void unknown270();
            virtual void unknown278();
            virtual void unknown280();
            virtual void unknown288();
            virtual void unknown290();
            virtual DrawingContext* GetDrawingContext();
        };

        namespace AS3
        {
            class Value;
            template <int Id> class RefCountCollector;

            // src: PDB 1.10.155 (members, AddRef, Release, ReleaseInternal)
            template <int Id>
            class RefCountBaseGC
            {
            public:
                virtual void ForEachChild_GC(RefCountCollector<Id>* collector,
                                             void (*visit)(RefCountCollector<Id>*, const RefCountBaseGC<Id>**)) const = 0;
                virtual ~RefCountBaseGC();
                virtual void Finalize_GC();

                void AddRef() const { RefCount = (RefCount + 1) & 0x8fbfffff; }
                void Release() const
                {
                    if ((RefCount & 0x3fffff) == 0)
                    {
                        return;
                    }
                    --RefCount;
                    ReleaseInternal();
                }

            private:
                void ReleaseInternal() const;

            protected:
                uint8_t unknown008[0x18];
                mutable unsigned long RefCount;
            };

            // src: PDB 1.10.155 (member, AddRef, Release, Set, operator=, operator->, GetPtr)
            template <class T>
            class SPtr
            {
            public:
                SPtr& Set(const SPtr& source)
                {
                    if (&source != this)
                    {
                        source.AddRef();
                        Release();
                        pObject = source.pObject;
                    }
                    return *this;
                }
                SPtr& operator=(const SPtr& source) { return Set(source); }
                T* operator->() const { return pObject; }
                T* GetPtr() const { return pObject; }
                operator T*() const { return pObject; }

            private:
                void AddRef() const
                {
                    if (pObject)
                    {
                        pObject->AddRef();
                    }
                }
                void Release()
                {
                    if (pObject)
                    {
                        if (reinterpret_cast<unsigned __int64>(pObject) & 1)
                        {
                            pObject = reinterpret_cast<T*>(reinterpret_cast<unsigned __int64>(pObject) - 1);
                        }
                        else
                        {
                            pObject->Release();
                        }
                    }
                }

                mutable T* pObject;
            };

            class GASRefCountBase : public RefCountBaseGC<328>
            {
            };

            class Traits;
            class VM;
            class Class;

            // src: PDB 1.10.155 (members, GetVM, virtual slots 3-19)
            class Object : public GASRefCountBase
            {
            public:
                virtual void unknownSlot018();
                virtual void unknownSlot020();
                virtual void unknownSlot028();
                virtual void unknownSlot030();
                virtual void unknownSlot038();
                virtual void unknownSlot040();
                virtual void unknownSlot048();
                virtual void unknownSlot050();
                virtual void unknownSlot058();
                virtual void unknownSlot060();
                virtual void unknownSlot068();
                virtual void unknownSlot070();
                virtual void unknownSlot078();
                virtual void unknownSlot080();
                virtual void unknownSlot088();
                virtual void unknownSlot090();
                virtual void unknownSlot098();

                VM& GetVM() const;

                SPtr<Traits> pTraits;
                uint8_t unknown030[0x10];
            };

            // src: PDB 1.10.155 (members, GetVM)
            class Traits : public GASRefCountBase
            {
            public:
                VM& GetVM() const { return *pVM; }

                uint8_t unknown028[0x58];
                VM* pVM;
            };

            inline VM& Object::GetVM() const { return pTraits.GetPtr()->GetVM(); }

            class VM
            {
            };

            // src: PDB 1.10.155 (member, ConstructInstance, _constructInstance)
            class ASVM : public VM
            {
            public:
                template <class T>
                bool ConstructInstance(SPtr<T>& object, Object* classObject, unsigned int argCount = 0,
                                       const Value* args = 0)
                {
                    return _constructInstance(reinterpret_cast<SPtr<Object>&>(object), classObject, argCount, args);
                }

                uint8_t unknown000[0x2d8];
                SPtr<Class> GraphicsClass;

            private:
                bool _constructInstance(SPtr<Object>& object, Object* classObject, unsigned int argCount,
                                        const Value* args);
            };

            class Class : public Object
            {
            };

            namespace Instances
            {
                namespace fl
                {
                    class Object : public AS3::Object
                    {
                    };
                }

                namespace fl_events
                {
                    // src: PDB 1.10.155 (size)
                    class EventDispatcher : public fl::Object
                    {
                    public:
                        uint8_t unknown040[0x18];
                    };
                }

                namespace fl_display
                {
                    class LoaderInfo;

                    // src: PDB 1.10.155 (base, members, virtual slot 20)
                    class DisplayObject : public fl_events::EventDispatcher
                    {
                    public:
                        virtual GFx::DisplayObject* CreateStageObject();

                        SPtr<LoaderInfo> pLoaderInfo;
                        Ptr<GFx::DisplayObject> pDispObj;
                        uint8_t unknown068[0x8];
                    };

                    // src: PDB 1.10.155 (base, members)
                    class Graphics : public fl::Object
                    {
                    public:
                        Ptr<GFx::DrawingContext> pDrawing;
                        GFx::DisplayObject* pDispObj;
                    };

                    // src: PDB 1.10.155 (base, member, graphicsGet)
                    class Shape : public DisplayObject
                    {
                    public:
                        virtual GFx::DisplayObject* CreateStageObject();

                        void graphicsGet(SPtr<Graphics>& result);

                        SPtr<Graphics> pGraphics;
                    };

                    // the drawing object is made on first use and tied to the stage object's drawing context
                    void Shape::graphicsGet(SPtr<Graphics>& result)
                    {
                        if (!pDispObj)
                        {
                            CreateStageObject();
                        }
                        if (!pGraphics)
                        {
                            ASVM& vm = static_cast<ASVM&>(GetVM());
                            if (vm.ConstructInstance(pGraphics, vm.GraphicsClass))
                            {
                                pGraphics->pDrawing = pDispObj->GetDrawingContext();
                                pGraphics->pDispObj = pDispObj;
                            }
                        }
                        result = pGraphics;
                    }
                }
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Shape_graphicsGet_SPtr

// @f4 0x14225ddb0  Scaleform/gfx/as3/obj/display/as3_obj_display_sprite.cpp:322
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Sprite_graphicsGet_AS3_Obj_Display_All {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void Scaleform_GFx_AS3_Instances_fl_display_Sprite_graphicsGet_SPtr(void*, Object*);

void* Scaleform_GFx_AS3_Instances_fl_display_Sprite_graphicsGet_AS3_Obj_Display_All(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    Scaleform_GFx_AS3_Instances_fl_display_Sprite_graphicsGet_SPtr(apArg1, apArg2);
    return apArg2;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Sprite_graphicsGet_AS3_Obj_Display_All

// @f4 0x14225ddd0  Scaleform/gfx/as3/obj/display/as3_obj_display_sprite.cpp:123
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Sprite_graphicsGet_SPtr {
struct Sprite;
struct Traits;
struct Object3;
struct DisplayObject;
struct Object5;
struct Object6;
struct Object7;
struct Object8;
struct Graphics;

struct Sprite
{
    uint8_t pad0[0x28];
    Traits* m28;
    uint8_t pad30[0x30];
    DisplayObject* m60;
    uint8_t pad68[0x10];
    void* m78;
    void graphicsGet(Object8* apArg2);
};

struct Traits
{
    uint8_t pad0[0x80];
    Object3* m80;
};

struct Object3
{
    uint8_t pad0[0x2d8];
    void* m2d8;
};

struct DisplayObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void vf75();
    virtual void vf76();
    virtual void vf77();
    virtual void vf78();
    virtual void vf79();
    virtual void vf80();
    virtual void vf81();
    virtual void vf82();
    virtual Object6* vf83();
};

struct Object5
{
    Object7* m0;
};

struct Object6
{
    uint8_t pad0[0x8];
    int m8;
};

struct Object7
{
    uint8_t pad0[0x20];
    int m20;
    uint8_t pad24[0x1c];
    void* m40;
    void* m48;
};

struct Object8
{
    Graphics* m0;
};

struct Graphics
{
    uint8_t pad0[0x20];
    int m20;
};

void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void*);
unsigned char Scaleform_GFx_AS3_ASVM_constructInstance(void*, void*, void*, int, __int64);
void Scaleform_RefCountNTSImpl_Release(void*);

void Sprite::graphicsGet(Object8* apArg2)
{
    Object5* value7 = (Object5*)&m78;
    if (m78 == 0)
    {
        unsigned char result = Scaleform_GFx_AS3_ASVM_constructInstance(m28->m80, &m78, m28->m80->m2d8, 0, 0);
        if (result != 0)
        {
            Object5* sub = (Object5*)&m78;
            Object7* value3 = sub->m0;
            Object6* result2 = m60->vf83();
            if (result2 != 0)
            {
                ++result2->m8;
            }
            if (value3->m40 != 0)
            {
                Scaleform_RefCountNTSImpl_Release(value3->m40);
            }
            (&value3->m40)[0] = result2;
            (&((Object5*)&m78)->m0->m48)[0] = m60;
        }
    }
    if ((void*)value7 != apArg2)
    {
        if (value7->m0 != 0)
        {
            value7->m0->m20 = (value7->m0->m20 + 1) & 0x8fbfffff;
        }
        if (apArg2->m0 != 0)
        {
            if ((((unsigned __int64)apArg2->m0) & 1) != 0)
            {
                apArg2->m0 = (Graphics*)((uint8_t*)apArg2->m0 - 1);
                apArg2->m0 = (Graphics*)value7->m0;
                return;
            }
            if ((apArg2->m0->m20 & 0x3fffff) != 0)
            {
                void* value10 = apArg2->m0;
                apArg2->m0->m20 = apArg2->m0->m20 - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(value10);
            }
        }
        apArg2->m0 = (Graphics*)value7->m0;
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Sprite_graphicsGet_SPtr

// @f4 0x14225ded0  Scaleform/gfx/as3/obj/display/as3_obj_display_stage.cpp:562
// Same code as 0x14019c020 (matched). Original name unknown.
void Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_hasEventListener();

void Scaleform_GFx_AS3_Instances_fl_display_Stage_hasEventListener(void)
{
    Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_hasEventListener();
    return;
}

// @f4 0x14225df50  Scaleform/gfx/as3/obj/display/as3_obj_display_displayobject.cpp:396
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_heightGet {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace Scaleform { namespace GFx {

class DisplayObject
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual void unknown0a8();
    virtual void unknown0b0();
    virtual void unknown0b8();
    virtual void unknown0c0();
    virtual void unknown0c8();
    virtual void unknown0d0();
    virtual void unknown0d8();
    virtual void unknown0e0();
    virtual void unknown0e8();
    virtual void unknown0f0();
    virtual void unknown0f8();
    virtual void unknown100();
    virtual void unknown108();
    virtual void unknown110();
    virtual void unknown118();
    virtual void unknown120();
    virtual void unknown128();
    virtual void unknown130();
    virtual void unknown138();
    virtual void unknown140();
    virtual void unknown148();
    virtual void unknown150();
    virtual void unknown158();
    virtual void unknown160();
    virtual void unknown168();
    virtual void unknown170();
    virtual void unknown178();
    virtual double unknown180();
};

} }

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_display {

struct DisplayObject
{
    uint8_t unknown000[0x60];
    Scaleform::GFx::DisplayObject* pDispObj;
};

} } } } }

void Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_heightGet(Scaleform::GFx::AS3::Instances::fl_display::DisplayObject* object, double& result)
{
    result = object->pDispObj->unknown180();
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_heightGet

// @f4 0x14225df70  Scaleform/gfx/as3/obj/display/as3_obj_display_loaderinfo.cpp:205
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_LoaderInfo_heightGet {
void Scaleform_RefCountNTSImpl_Release(void*);

struct ZeroSlot
{
    volatile int value;
};

void Scaleform_GFx_AS3_Instances_fl_display_LoaderInfo_heightGet(void* owner, int* result)
{
    void* content = *(void**)((uint8_t*)owner + 0x60);
    ZeroSlot slot;
    slot.value = 0;
    int* out = result;
    if (content != 0)
    {
        void* loader = *(void**)((uint8_t*)content + 0x60);
        if (loader != 0)
        {
            *(int*)((uint8_t*)loader + 8) = *(int*)((uint8_t*)loader + 8) + 1;
        }
        content = *(void**)((uint8_t*)content + 0x60);
        if (content != 0)
        {
            Scaleform_RefCountNTSImpl_Release(content);
        }
        void* vtable = *(void**)content;
        void* obj = ((void*(*)(void*))(*(void**)((uint8_t*)vtable + 0x210)))(content);
        *out = (int)(((float(*)(void*))(*(void**)((uint8_t*)(*(void**)obj) + 0x38)))(obj));
        return;
    }
    *result = 0;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_LoaderInfo_heightGet

// @f4 0x14225e060  Scaleform/gfx/as3/obj/display/as3_obj_display_displayobject.cpp:403
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_heightSet {
namespace Scaleform {
namespace GFx {

// The object on the stage that belongs to the ActionScript object.
class DisplayObjectBase
{
public:
    virtual void unkSlot00(); virtual void unkSlot01(); virtual void unkSlot02(); virtual void unkSlot03();
    virtual void unkSlot04(); virtual void unkSlot05(); virtual void unkSlot06(); virtual void unkSlot07();
    virtual void unkSlot08(); virtual void unkSlot09(); virtual void unkSlot0A(); virtual void unkSlot0B();
    virtual void unkSlot0C(); virtual void unkSlot0D(); virtual void unkSlot0E(); virtual void unkSlot0F();
    virtual void unkSlot10(); virtual void unkSlot11(); virtual void unkSlot12(); virtual void unkSlot13();
    virtual void unkSlot14(); virtual void unkSlot15(); virtual void unkSlot16(); virtual void unkSlot17();
    virtual void unkSlot18(); virtual void unkSlot19(); virtual void unkSlot1A(); virtual void unkSlot1B();
    virtual void unkSlot1C(); virtual void unkSlot1D(); virtual void unkSlot1E(); virtual void unkSlot1F();
    virtual void unkSlot20(); virtual void unkSlot21(); virtual void unkSlot22(); virtual void unkSlot23();
    virtual void unkSlot24(); virtual void unkSlot25(); virtual void unkSlot26(); virtual void unkSlot27();
    virtual void unkSlot28(); virtual void unkSlot29(); virtual void unkSlot2A(); virtual void unkSlot2B();
    virtual void unkSlot2C(); virtual void unkSlot2D(); virtual void unkSlot2E();
    virtual void SetHeight(double value);
};

namespace AS3 {

class Value;

namespace Instances {
namespace fl_display {

class DisplayObject
{
public:
    void heightSet(const Value& result, double value);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58;
    DisplayObjectBase* pDispObj;
};

// src: STRING "height" (property setter of the ActionScript class flash.display.DisplayObject)
void DisplayObject::heightSet(const Value&, double value)
{
    pDispObj->SetHeight(value);
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_heightSet

// @f4 0x14225e080  Scaleform/gfx/as3/obj/display/as3_obj_display_stage.cpp:339
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Stage_heightSet {
namespace Scaleform {
namespace GFx {

// The player's user interface object: takes the messages for the ActionScript programmer.
class FlashUI
{
public:
    enum OutputMessageType { Output_Message, Output_Error, Output_Warning };

    virtual ~FlashUI();
    virtual void Output(OutputMessageType type, const char* message);
};

namespace AS3 {

class Value;

class VM
{
public:
    uint64_t unk00, unk08, unk10, unk18;
    FlashUI* pUI;
};

// Type information of an ActionScript object.
class Traits
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    VM* pVM;
};

namespace Instances {
namespace fl_display {

class Stage
{
public:
    void heightSet(const Value& result, double value);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method Stage::heightSet() is not implemented"
void Stage::heightSet(const Value&, double)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method Stage::heightSet() is not implemented\n");
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Stage_heightSet

// @f4 0x14225e6d0  Scaleform/gfx/as3/obj/display/as3_obj_display_sprite.cpp:140
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Sprite_hitAreaGet {
// src: PC_PDB_2019 0x14225e6d0
namespace Scaleform { namespace GFx {

namespace AS3 {
template <int Stat> class RefCountBaseGC
{
public:
    void Release() const
    {
        if ((RefCount & 0x3FFFFF) != 0)
        {
            --RefCount;
            ReleaseInternal();
        }
    }
private:
    void ReleaseInternal() const;
public:
    char pad[0x20];
    mutable unsigned int RefCount; // 0x20
};

template <class T> class SPtr
{
public:
    SPtr& SetPtr(T* p);
    void SetNull()
    {
        if (pObject)
        {
            if ((unsigned __int64)pObject & 1)
                pObject = (T*)((unsigned __int64)pObject - 1);
            else
                pObject->Release();
            pObject = 0;
        }
    }
    T* pObject;
};

class Traits { public: char pad[0x78]; int TraitsType; };
namespace Instances { namespace fl_display {
class DisplayObject : public RefCountBaseGC<328>
{
public:
    char pad24[4];
    Traits* pTraits; // +0x28
    int GetTraitsType() const { return pTraits->TraitsType; }
};
class Sprite;
} }

class AvmDisplayObj
{
public:
    void* vtbl;
    Instances::fl_display::DisplayObject* pAS3Obj;     // +0x08 (SPtr)
    Instances::fl_display::DisplayObject* pAS3RawPtr;  // +0x10
    Instances::fl_display::DisplayObject* GetAS3Obj() const
    {
        Instances::fl_display::DisplayObject* p = pAS3RawPtr;
        if (!p)
            p = pAS3Obj;
        if ((unsigned __int64)p & 1)
            p = (Instances::fl_display::DisplayObject*)((unsigned __int64)p - 1);
        return p;
    }
};
}

class DisplayObject
{
public:
    char pad[0x6d];
    unsigned char AvmObjOffset; // +0x6d
    AS3::AvmDisplayObj* GetAvmObj() { return (AS3::AvmDisplayObj*)((char*)this + (unsigned __int64)AvmObjOffset * 4); }
};

class Sprite
{
public:
    virtual void V0();
    DisplayObject* GetHitArea() const;
};

struct SpriteVT { void* slots[120]; DisplayObject* (*GetHitArea)(void* self); }; // +0x3c0

namespace AS3 { namespace Instances { namespace fl_display {

class Sprite : public DisplayObject
{
public:
    char pad30[0x30];
    void* pDispObj; // +0x60
    void hitAreaGet(SPtr<Sprite>& result);
};

void Sprite::hitAreaGet(SPtr<Sprite>& result)
{
    void* sprite = pDispObj;
    if (sprite)
    {
        GFx::DisplayObject* hitArea = (*(SpriteVT**)sprite)->GetHitArea(sprite);
        if (hitArea)
        {
            DisplayObject* obj = hitArea->GetAvmObj()->GetAS3Obj();
            if (obj)
            {
                switch (obj->GetTraitsType())
                {
                case 25:
                case 26:
                    result.SetPtr((Sprite*)obj);
                    return;
                default:
                    break;
                }
            }
        }
    }
    result.SetNull();
}

} } }

} }
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Sprite_hitAreaGet

// @f4 0x14225e770  Scaleform/gfx/as3/obj/display/as3_obj_display_sprite.cpp:162
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Sprite_hitAreaSet {
struct Sprite {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();

    uint8_t field08[0x58];
    void* field60;
    void hitAreaSet(void* unused, Sprite* other);
};

void Scaleform_GFx_Sprite_SetHitArea(void* a, void* b);

void Sprite::hitAreaSet(void* result, Sprite* value)
{
    if (value != 0)
    {
        if (value->field60 == 0)
            value->unka0();
        Scaleform_GFx_Sprite_SetHitArea(field60, value->field60);
    }
    else
    {
        Scaleform_GFx_Sprite_SetHitArea(field60, 0);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Sprite_hitAreaSet

// @f4 0x14225f1a0  Scaleform/gfx/as3/obj/display/as3_obj_display_simplebutton.cpp:211
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_SimpleButton_hitTestStateGet_AS3_Obj_Display_All {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void Scaleform_GFx_AS3_Instances_fl_display_SimpleButton_hitTestStateGet_SPtr(void*, Object*);

void* Scaleform_GFx_AS3_Instances_fl_display_SimpleButton_hitTestStateGet_AS3_Obj_Display_All(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    Scaleform_GFx_AS3_Instances_fl_display_SimpleButton_hitTestStateGet_SPtr(apArg1, apArg2);
    return apArg2;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_SimpleButton_hitTestStateGet_AS3_Obj_Display_All

// @f4 0x14225f1c0  Scaleform/gfx/as3/obj/display/as3_obj_display_simplebutton.cpp:111
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_SimpleButton_hitTestStateGet_SPtr {
namespace Scaleform { namespace GFx { namespace AS3 {

template <unsigned N> class RefCountBaseGC
{
    void ReleaseInternal() const;
public:
    void AddRef()
    {
        RefCount = (RefCount + 1) & 0x8FBFFFFF;
    }
    void Release()
    {
        if (RefCount & 0x3FFFFF) {
            --RefCount;
            ReleaseInternal();
        }
    }
    char pad00[0x20];
    uint32_t RefCount;
};

namespace Instances { namespace fl_display {

class DisplayObject : public RefCountBaseGC<328> {};
class InteractiveObject { public: char pad00[0x78]; };

} }

template <class T> struct SPtr
{
    SPtr& operator=(const SPtr& other)
    {
        if (&other != this) {
            if (other.pObject)
                other.pObject->AddRef();
            if (pObject) {
                if ((uintptr_t)pObject & 1)
                    pObject = (T*)((uintptr_t)pObject - 1);
                else
                    pObject->Release();
            }
            pObject = other.pObject;
        }
        return *this;
    }
    T* pObject;
};

namespace Instances { namespace fl_display {

class SimpleButton : public InteractiveObject
{
public:
    void hitTestStateGet(SPtr<DisplayObject>& result);

    SPtr<DisplayObject> OverStateObject;        // 0x78
    SPtr<DisplayObject> UpStateObject;          // 0x80
    SPtr<DisplayObject> DownStateObject;        // 0x88
    SPtr<DisplayObject> HitTestStateObject;     // 0x90
};

// src: PC_PDB_2019 0x14225f1c0
void SimpleButton::hitTestStateGet(SPtr<DisplayObject>& result)
{
    result = HitTestStateObject;
}

} }

} } }
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_SimpleButton_hitTestStateGet_SPtr

// @f4 0x14225f240  Scaleform/gfx/as3/obj/display/as3_obj_display_simplebutton.cpp:117
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_SimpleButton_hitTestStateSet {
// void Scaleform::GFx::AS3::Instances::fl_display::SimpleButton::hitTestStateSet(const Value& result, DisplayObject* value)
// src: PC_PDB_2019 0x14225f240
namespace Scaleform { namespace GFx {

class DisplayObject
{
public:
    char pad[0x6d];
    unsigned char AvmObjOffset;
};

namespace AS3 {

class Value;

class AvmButton
{
public:
    void SetHitStateObject(GFx::DisplayObject* ch);
};

namespace Instances { namespace fl_display { class DisplayObject; } }

template <class T> class SPtr
{
public:
    SPtr& SetPtr(T* p);
    T* pObject;
};

namespace Instances { namespace fl_display {

class DisplayObject
{
public:
    char pad[0x60];
    GFx::DisplayObject* pDispObj;
    char pad2[8];
};

class SimpleButton : public DisplayObject
{
public:
    char pad3[8];
    SPtr<DisplayObject> OverStateObject;
    SPtr<DisplayObject> UpStateObject;
    SPtr<DisplayObject> DownStateObject;
    SPtr<DisplayObject> HitTestStateObject;

    AvmButton* GetAvmButton() const
    {
        GFx::DisplayObject* d = pDispObj;
        if (d == 0)
            return 0;
        return (AvmButton*)((unsigned int*)d + d->AvmObjOffset);
    }
    void hitTestStateSet(const Value& result, DisplayObject* value);
};

// src: PC_PDB_2019 0x14225f240
void SimpleButton::hitTestStateSet(const Value& result, DisplayObject* value)
{
    GFx::DisplayObject* ch = value->pDispObj;
    GetAvmButton()->SetHitStateObject(ch);
    HitTestStateObject.SetPtr(value);
}

}}}}}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_SimpleButton_hitTestStateSet

// @f4 0x14225f290  Scaleform/gfx/as3/obj/display/as3_obj_display_stage.cpp:568
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Stage_invalidate {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

struct Stage;
struct Object2;
struct Object3;
struct Object4;

struct Stage
{
    uint8_t pad0[0x28];
    Object2* m28; // +0x28
    void* invalidate();
};

struct Object2
{
    uint8_t pad0[0x80];
    Object3* m80; // +0x80
};

struct Object3
{
    uint8_t pad0[0x2d0];
    Object4* m2d0; // +0x2d0
};

struct Object4
{
    uint8_t pad0[0x460];
    unsigned char m460; // +0x460
};


void* Stage::invalidate()
{
    void* value = m28->m80->m2d0;
    m28->m80->m2d0->m460 = 1;
    return value;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Stage_invalidate

// @f4 0x14225f2b0  Scaleform/gfx/as3/obj/display/as3_obj_display_stage.cpp:576
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Stage_isFocusInaccessible {
namespace Scaleform {
namespace GFx {

// The player's user interface object: takes the messages for the ActionScript programmer.
class FlashUI
{
public:
    enum OutputMessageType { Output_Message, Output_Error, Output_Warning };

    virtual ~FlashUI();
    virtual void Output(OutputMessageType type, const char* message);
};

namespace AS3 {

class VM
{
public:
    uint64_t unk00, unk08, unk10, unk18;
    FlashUI* pUI;
};

// Type information of an ActionScript object.
class Traits
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    VM* pVM;
};

namespace Instances {
namespace fl_display {

class Stage
{
public:
    void isFocusInaccessible(bool& result);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method Stage::isFocusInaccessible() is not implemented"
void Stage::isFocusInaccessible(bool&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method Stage::isFocusInaccessible() is not implemented\n");
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Stage_isFocusInaccessible

// @f4 0x14225f2e0  Scaleform/gfx/as3/obj/display/as3_obj_display_scene.cpp:133
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Scene_labelsGet_AS3_Obj_Display_All {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void Scaleform_GFx_AS3_Instances_fl_display_Scene_labelsGet_SPtr(void*, Object*);

void* Scaleform_GFx_AS3_Instances_fl_display_Scene_labelsGet_AS3_Obj_Display_All(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    Scaleform_GFx_AS3_Instances_fl_display_Scene_labelsGet_SPtr(apArg1, apArg2);
    return apArg2;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Scene_labelsGet_AS3_Obj_Display_All

// @f4 0x14225f6e0  Scaleform/gfx/as3/obj/as3_obj_array.h:587
void Scaleform_GFx_AS3_Instances_fl_Array_lengthGet_ulong(void*, void*);

int Scaleform_GFx_AS3_Instances_fl_Array_lengthGet_AS3_Obj_Display_All(void* apArg1)
{
    int tmp;
    Scaleform_GFx_AS3_Instances_fl_Array_lengthGet_ulong(apArg1, &tmp);
    return tmp;
}

// @f4 0x14225f700  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_double.h:199
void Scaleform_GFx_AS3_Instances_fl_vec_Vector_double_lengthGet_ulong(void*, void*);

int Scaleform_GFx_AS3_Instances_fl_vec_Vector_double_lengthGet_AS3_Obj_Display_All(void* apArg1)
{
    int tmp;
    Scaleform_GFx_AS3_Instances_fl_vec_Vector_double_lengthGet_ulong(apArg1, &tmp);
    return tmp;
}

// @f4 0x14225f720  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_int.h:197
void Scaleform_GFx_AS3_Instances_fl_vec_Vector_int_lengthGet_ulong(void*, void*);

int Scaleform_GFx_AS3_Instances_fl_vec_Vector_int_lengthGet_AS3_Obj_Display_All(void* apArg1)
{
    int tmp;
    Scaleform_GFx_AS3_Instances_fl_vec_Vector_int_lengthGet_ulong(apArg1, &tmp);
    return tmp;
}

// @f4 0x14225f740  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_uint.h:197
void Scaleform_GFx_AS3_Instances_fl_vec_Vector_uint_lengthGet_ulong(void*, void*);

int Scaleform_GFx_AS3_Instances_fl_vec_Vector_uint_lengthGet_AS3_Obj_Display_All(void* apArg1)
{
    int tmp;
    Scaleform_GFx_AS3_Instances_fl_vec_Vector_uint_lengthGet_ulong(apArg1, &tmp);
    return tmp;
}

// @f4 0x14225f760  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_uint.h:203
extern uint64_t Scaleform_GFx_AS3_Value_GetUndefined(void);
extern void Scaleform_GFx_AS3_Instances_fl_vec_Vector_uint_lengthSet_Value(uint64_t, uint64_t, uint64_t);

void Scaleform_GFx_AS3_Instances_fl_vec_Vector_uint_lengthSet_AS3_Obj_Display_All(uint64_t self,uint32_t value)
{
  uint64_t undefined;

  undefined = Scaleform_GFx_AS3_Value_GetUndefined();
  Scaleform_GFx_AS3_Instances_fl_vec_Vector_uint_lengthSet_Value((uint64_t)(self), (uint64_t)(undefined), (uint64_t)(value));
  return;
}

// @f4 0x14225f790  Scaleform/gfx/as3/obj/display/as3_obj_display_graphics.cpp:620
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Graphics_lineGradientStyle {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct Graphics;

struct Graphics
{
    void lineGradientStyle(void* apArg2, unsigned int argc, void* argv);
    uint8_t pad0[0x40];
    void* m40; // +0x40
};

void Scaleform_GFx_AS3_Instances_fl_display_Graphics_CreateGradientHelper(void*, int, void*, void*);
void* Scaleform_GFx_DrawingContext_CreateLineComplexFill(void*, void*, int, void*);

// src: PC_PDB_2019 0x14225f790
void Graphics::lineGradientStyle(void* apArg2, unsigned int argc, void* argv)
{
    void* result = Scaleform_GFx_DrawingContext_CreateLineComplexFill(this->m40, apArg2, argc, argv);
    Scaleform_GFx_AS3_Instances_fl_display_Graphics_CreateGradientHelper(this, argc, argv, result);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Graphics_lineGradientStyle

// @f4 0x14225fbd0  Scaleform/gfx/as3/obj/display/as3_obj_display_graphics.cpp:716
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Graphics_lineTo_Value {
// src: PC_PDB_2019 0x14225fbd0 (function name, class names)
// src: PDB 1.10.155 (member names, parameter names, layouts, base class, Ptr's member and operator->)
namespace Scaleform
{
    namespace GFx
    {
        class DisplayObjectBase
        {
        public:
            // src: PC_PDB_2019 0x1421e71b0
            void InvalidateHitResult() const;
        };

        class DisplayObject : public DisplayObjectBase
        {
        };

        class DrawingContext
        {
        public:
            // src: PC_PDB_2019 0x142266e00
            void LineTo(float, float);
        };
    }

    template <class> class Ptr;

    template <>
    class Ptr<GFx::DrawingContext>
    {
    public:
        GFx::DrawingContext* operator->() const { return pObject; }

        GFx::DrawingContext* pObject;
    };

    namespace GFx
    {
        namespace AS3
        {
            class Value;

            namespace Instances
            {
                namespace fl_display
                {
                    class Graphics
                    {
                    public:
                        void lineTo(const Value& result, double x, double y);

                        uint8_t unknown000[0x40];
                        Ptr<DrawingContext> pDrawing;
                        DisplayObject* pDispObj;
                    };

                    void Graphics::lineTo(const Value& result, double x, double y)
                    {
                        pDrawing->LineTo((float)(x * 20.0), (float)(y * 20.0));
                        pDispObj->InvalidateHitResult();
                    }
                }
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Graphics_lineTo_Value

// @f4 0x14225fc10  Scaleform/gfx/as3/obj/display/as3_obj_display_graphics.h:226
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Graphics_lineTo_AS3_Obj_Display_All {
namespace Scaleform { namespace GFx {
class DrawingContext { public: void LineTo(float x, float y); };
class DisplayObjectBase { public: void InvalidateHitResult() const; };
namespace AS3 {
class Value { public: static const Value& GetUndefined(); };
namespace Instances { namespace fl_display {
class Graphics {
public:
    void lineTo(double x, double y);
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    DrawingContext* pDrawing;      // 40
    DisplayObjectBase* pDispObj;   // 48
};
}}
}
}}

using namespace Scaleform::GFx::AS3;

// src: PC_PDB_2019 0x14225fc10
void Instances::fl_display::Graphics::lineTo(double x, double y) {
    const Value& result = Value::GetUndefined();
    (void)result;
    pDrawing->LineTo(static_cast<float>(x * 20.0), static_cast<float>(y * 20.0));
    pDispObj->InvalidateHitResult();
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Graphics_lineTo_AS3_Obj_Display_All

// @f4 0x14225fc70  Scaleform/gfx/as3/obj/display/as3_obj_display_graphicspath.cpp:103
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_GraphicsPath_lineTo {
// src: PDB 1.10.155 (names and layouts of this function and its classes)
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_vec {

class Vector_int
{
public:
    void PushBack(long value);
};

class Vector_double
{
public:
    void PushBack(double value);
};

}}}}}

namespace Scaleform { namespace GFx { namespace AS3 {

class Value;

}}}

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_display {

class GraphicsPath
{
public:
    uint8_t unknown000[0x40];
    Scaleform::GFx::AS3::Instances::fl_vec::Vector_int* commands;
    Scaleform::GFx::AS3::Instances::fl_vec::Vector_double* data;
    uint8_t unknown050[0x8];
};

}}}}}

void Scaleform_GFx_AS3_Instances_fl_display_GraphicsPath_lineTo(Scaleform::GFx::AS3::Instances::fl_display::GraphicsPath* object, const Scaleform::GFx::AS3::Value& result, double x, double y)
{
    object->commands->PushBack(2);
    object->data->PushBack(x);
    object->data->PushBack(y);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_GraphicsPath_lineTo

// @f4 0x14225ffd0  Scaleform/gfx/as3/obj/display/as3_obj_display_loaderinfo.cpp:333
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_LoaderInfo_loaderGet_AS3_Obj_Display_All {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void Scaleform_GFx_AS3_Instances_fl_display_LoaderInfo_loaderGet_SPtr(void*, Object*);

void* Scaleform_GFx_AS3_Instances_fl_display_LoaderInfo_loaderGet_AS3_Obj_Display_All(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    Scaleform_GFx_AS3_Instances_fl_display_LoaderInfo_loaderGet_SPtr(apArg1, apArg2);
    return apArg2;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_LoaderInfo_loaderGet_AS3_Obj_Display_All

// @f4 0x14225fff0  Scaleform/gfx/as3/obj/display/as3_obj_display_loaderinfo.cpp:217
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_LoaderInfo_loaderGet_SPtr {
struct Loader
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t flags;
};

struct LoaderInfo
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t DynAttrs;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    Loader* ptr;
    void loaderGet(Loader** target);
};

void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(Loader* object);

void LoaderInfo::loaderGet(Loader** result)
{
    Loader* const* slot = &ptr;
    if (slot == result)
        return;

    Loader* old = ptr;
    if (old != 0)
        old->flags = (old->flags + 1) & 0x8fbfffff;

    Loader* incoming = *result;
    if (incoming != 0)
    {
        if ((uintptr_t)incoming & 1)
        {
            *result = (Loader*)((uintptr_t)incoming - 1);
        }
        else if ((incoming->flags & 0x3fffff) != 0)
        {
            incoming->flags = incoming->flags - 1;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(incoming);
        }
    }

    *result = ptr;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_LoaderInfo_loaderGet_SPtr

// @f4 0x142260070  Scaleform/gfx/as3/obj/display/as3_obj_display_displayobject.cpp:1100
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_loaderInfoGet_AS3_Obj_Display_All {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_loaderInfoGet_SPtr(void*, Object*);

void* Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_loaderInfoGet_AS3_Obj_Display_All(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_loaderInfoGet_SPtr(apArg1, apArg2);
    return apArg2;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_loaderInfoGet_AS3_Obj_Display_All

// @f4 0x142260090  Scaleform/gfx/as3/obj/display/as3_obj_display_displayobject.cpp:411
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_loaderInfoGet_SPtr {
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void* obj);
extern "C" void* Scaleform_GFx_AS3_AvmDisplayObj_GetRoot(void* obj);
extern "C" void Scaleform_GFx_AS3_SPtr_operator_assign_LoaderInfo(void* self, const void* src);

namespace Scaleform {
namespace GFx {
struct DisplayObject;
namespace AS3 {

template <class T> class SPtr { public: T* pObject; };

namespace Instances {
namespace fl_display {

class LoaderInfo;
class DisplayObject
{
public:
    char m_pad58[0x58];
    SPtr<LoaderInfo> pLoaderInfo;
    void* pDispObj;
    char m_pad70[8];

    void loaderInfoGet(SPtr<LoaderInfo>& result);
};

} // namespace fl_display
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

struct Node
{
    char m_pad6d[0x6d];
    unsigned char m_6d;
};

// src: PC_PDB_2019 0x142260090
void Scaleform::GFx::AS3::Instances::fl_display::DisplayObject::loaderInfoGet(
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::LoaderInfo>& result)
{
    void* ptr = result.pObject;
    if (ptr)
    {
        if ((unsigned __int64)ptr & 1)
        {
            result.pObject = (LoaderInfo*)((char*)ptr - 1);
        }
        else
        {
            unsigned int* refs = (unsigned int*)((char*)ptr + 0x20);
            if ((*refs & 0x3fffff) != 0)
            {
                --*refs;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(ptr);
            }
        }
        result.pObject = 0;
    }

    void* src;
    if (pLoaderInfo.pObject)
    {
        src = &pLoaderInfo;
    }
    else
    {
        void* owner = pDispObj;
        void* basis = 0;
        if (owner)
        {
            unsigned __int64 shift = ((Node*)owner)->m_6d;
            basis = (char*)owner + shift * 4;
        }
        void* root = Scaleform_GFx_AS3_AvmDisplayObj_GetRoot(basis);
        if (!root)
            return;
        unsigned __int64 shift2 = ((Node*)root)->m_6d;
        void* node = (char*)root + shift2 * 4;
        if (!node)
            return;
        src = *(void**)((char*)node + 0x10);
        if (!src)
            src = *(void**)((char*)node + 8);
        if ((unsigned __int64)src & 1)
            src = (void*)((unsigned __int64)src - 1);
        if (!src)
            return;
        src = (char*)src + 0x58;
    }
    Scaleform_GFx_AS3_SPtr_operator_assign_LoaderInfo(&result, src);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_loaderInfoGet_SPtr

// @f4 0x1422601e0  Scaleform/gfx/as3/obj/display/as3_obj_display_displayobject.cpp:1166
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_local3DToGlobal_AS3_Obj_Display_All {
struct Vector3D;

struct Vector3D
{
    void* m0; // +0x0
};

void Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_local3DToGlobal_SPtr(void*, Vector3D*);

void* Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_local3DToGlobal_AS3_Obj_Display_All(void* apArg1, Vector3D* apArg2)
{
    apArg2->m0 = 0;
    Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_local3DToGlobal_SPtr(apArg1, apArg2);
    return apArg2;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_local3DToGlobal_AS3_Obj_Display_All

// @f4 0x142260380  Scaleform/gfx/as3/obj/display/as3_obj_display_displayobject.cpp:1160
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_localToGlobal_AS3_Obj_Display_All {
struct Point;

struct Point
{
    void* m0; // +0x0
};

void Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_localToGlobal_SPtr(void*, Point*);

void* Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_localToGlobal_AS3_Obj_Display_All(void* apArg1, Point* apArg2)
{
    apArg2->m0 = 0;
    Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_localToGlobal_SPtr(apArg1, apArg2);
    return apArg2;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_localToGlobal_AS3_Obj_Display_All

// @f4 0x142260510  Scaleform/gfx/as3/obj/display/as3_obj_display_bitmapdata.cpp:768
// Same code as 0x140043a30 (matched). Original name unknown.

void Scaleform_GFx_AS3_Instances_fl_display_BitmapData_lock()
{
}

// @f4 0x142260520  Scaleform/gfx/as3/obj/display/as3_obj_display_displayobject.cpp:434
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_maskGet {
namespace Scaleform {
template<class T> class Ptr {
    T* pObject;
public:
    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }
};
namespace GFx {
namespace AS3 {
template<int Stat> class RefCountBaseGC {
    unsigned char gcHeader[32];
    mutable unsigned RefCount;
    void ReleaseInternal() const;
public:
    void Release() const {
        if (RefCount & 0x3fffff) {
            --RefCount;
            ReleaseInternal();
        }
    }
};
template<class T> class SPtr {
    T* pObject;
public:
    SPtr& SetPtr(T* object);
    void Clear() {
        if (pObject) {
            if (reinterpret_cast<uintptr_t>(pObject) & 1)
                pObject = reinterpret_cast<T*>(reinterpret_cast<uintptr_t>(pObject) - 1);
            else
                pObject->Release();
            pObject = 0;
        }
    }
    T* GetRawPtr() const { return pObject; }
    static T* Untag(T* object) {
        return reinterpret_cast<uintptr_t>(object) & 1
            ? reinterpret_cast<T*>(reinterpret_cast<uintptr_t>(object) - 1) : object;
    }
};
template<int Stat> class PtrReleaseProxy;
namespace Instances { namespace fl_display { class DisplayObject; } }
class AvmDisplayObj {
    void* avmInterface;
    SPtr<Instances::fl_display::DisplayObject> pAS3Obj;
    SPtr<Instances::fl_display::DisplayObject> pAS3CollectiblePtr;
public:
    Instances::fl_display::DisplayObject* GetAS3Obj() const {
        Instances::fl_display::DisplayObject* object = pAS3CollectiblePtr.GetRawPtr();
        if (!object)
            object = pAS3Obj.GetRawPtr();
        return SPtr<Instances::fl_display::DisplayObject>::Untag(object);
    }
};
}
class DisplayObject {
    unsigned char displayState[109];
    unsigned char AvmObjOffset;
public:
    // src: PC_PDB_2019 0x1421e5df0 (GetMaskOwner)
    DisplayObject* GetMask() const;
    AS3::AvmDisplayObj* GetAvmObj() {
        return reinterpret_cast<AS3::AvmDisplayObj*>(reinterpret_cast<unsigned*>(this) + AvmObjOffset);
    }
    static AS3::AvmDisplayObj* ToAvm(DisplayObject* owner) {
        if (!owner)
            return 0;
        return owner->GetAvmObj();
    }
};
namespace AS3 { namespace Instances {
namespace fl_events {
class EventDispatcher : public RefCountBaseGC<328> { unsigned char eventState[52]; };
}
namespace fl_display {
class LoaderInfo;
class DisplayObject : public fl_events::EventDispatcher {
    SPtr<LoaderInfo> pLoaderInfo;
    Ptr<GFx::DisplayObject> pDispObj;
    Ptr<PtrReleaseProxy<328> > pReleaseProxy;
public:
    void maskGet(SPtr<DisplayObject>& result);
};
// src: PC_PDB_2019 0x142260520
void DisplayObject::maskGet(SPtr<DisplayObject>& result) {
    result.Clear();
    if (pDispObj && pDispObj->GetMask()) {
        GFx::DisplayObject* owner = pDispObj->GetMask();
        AvmDisplayObj* avm = GFx::DisplayObject::ToAvm(owner);
        result.SetPtr(avm->GetAS3Obj());
    }
}
}
} }
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_maskGet

// @f4 0x1422605c0  Scaleform/gfx/as3/obj/display/as3_obj_display_displayobject.cpp:449
typedef void (*Callback1V)(uint64_t);
extern void Scaleform_GFx_DisplayObject_SetMask(uint64_t, uint64_t);

void Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_maskSet(int64_t self,uint64_t result,int64_t *value)
{
  if (value == (int64_t *)0x0) {
    Scaleform_GFx_DisplayObject_SetMask((uint64_t)(*(uint64_t *)(self + 0x60)), (uint64_t)(0));
    return;
  }
  if (value[0xc] == 0) {
    ((Callback1V)(*(uint64_t *)(*value + 0xa0)))((uint64_t)(value));
  }
  Scaleform_GFx_DisplayObject_SetMask((uint64_t)(*(uint64_t *)(self + 0x60)), (uint64_t)(value[0xc]));
  return;
}

// @f4 0x1422607d0  Scaleform/gfx/as3/obj/display/as3_obj_display_displayobjectcontainer.cpp:105
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_DisplayObjectContainer_mouseChildrenGet {
namespace Scaleform {
namespace GFx {

// The object on the stage that belongs to the ActionScript object.
class DisplayObjectBase
{
public:
    enum { Flag_NoMouseChildren = 0x2000 };
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    uint64_t unk80, unk88, unk90, unk98, unkA0, unkA8, unkB0;
    uint32_t flags;
};

namespace AS3 {

namespace Instances {
namespace fl_display {

class DisplayObjectContainer
{
public:
    void mouseChildrenGet(bool& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58;
    DisplayObjectBase* pDispObj;
};

// src: STRING "mouseChildren" (property getter of the ActionScript class flash.display.DisplayObjectContainer)
void DisplayObjectContainer::mouseChildrenGet(bool& result)
{
    result = (pDispObj->flags & DisplayObjectBase::Flag_NoMouseChildren) == 0;
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_DisplayObjectContainer_mouseChildrenGet

// @f4 0x1422607f0  Scaleform/gfx/as3/obj/display/as3_obj_display_stage.cpp:346
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Stage_mouseChildrenGet {
namespace Scaleform {
namespace GFx {

// The object on the stage that belongs to the ActionScript object.
class DisplayObjectBase
{
public:
    enum { Flag_NoMouseChildren = 0x2000 };
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    uint64_t unk80, unk88, unk90, unk98, unkA0, unkA8, unkB0;
    uint32_t flags;
};

namespace AS3 {

namespace Instances {
namespace fl_display {

class Stage
{
public:
    void mouseChildrenGet(bool& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58;
    DisplayObjectBase* pDispObj;
};

// src: STRING "mouseChildren" (property getter of the ActionScript class flash.display.Stage)
void Stage::mouseChildrenGet(bool& result)
{
    result = (pDispObj->flags & DisplayObjectBase::Flag_NoMouseChildren) == 0;
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Stage_mouseChildrenGet

// @f4 0x142260810  Scaleform/gfx/as3/obj/display/as3_obj_display_displayobjectcontainer.cpp:112
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_DisplayObjectContainer_mouseChildrenSet {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

struct DisplayObjectContainer;
struct Object2;

struct DisplayObjectContainer
{
    uint8_t pad0[0x60];
    Object2* m60; // +0x60
    void* mouseChildrenSet(void* apArg2, unsigned char apArg3);
};

struct Object2
{
    uint8_t pad0[0xb8];
    int mb8; // +0xb8
};


void* DisplayObjectContainer::mouseChildrenSet(void* result, unsigned char apArg3)
{
    if (apArg3 == 0)
    {
        void* value = m60;
        m60->mb8 |= 0x2000;
        return value;
    }
    void* value2 = m60;
    m60->mb8 &= -0x2001;
    return value2;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_DisplayObjectContainer_mouseChildrenSet

// @f4 0x142260830  Scaleform/gfx/as3/obj/display/as3_obj_display_stage.cpp:352
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Stage_mouseChildrenSet {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

struct Stage;
struct Object2;

struct Stage
{
    uint8_t pad0[0x60];
    Object2* m60; // +0x60
    void* mouseChildrenSet(void* apArg2, unsigned char apArg3);
};

struct Object2
{
    uint8_t pad0[0xb8];
    int mb8; // +0xb8
};


void* Stage::mouseChildrenSet(void* result, unsigned char apArg3)
{
    if (apArg3 == 0)
    {
        void* value = m60;
        m60->mb8 |= 0x2000;
        return value;
    }
    void* value2 = m60;
    m60->mb8 &= -0x2001;
    return value2;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Stage_mouseChildrenSet

// @f4 0x142260850  Scaleform/gfx/as3/obj/display/as3_obj_display_interactiveobject.cpp:132
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_InteractiveObject_mouseEnabledGet {
namespace Scaleform {
namespace GFx {

class InteractiveObject;

// The object on the stage that belongs to the ActionScript object.
class DisplayObject
{
public:
    bool IsInteractiveObject() const { return (objectFlags >> 7) & 1; }
    InteractiveObject* ToInteractiveObject();

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60;
    uint16_t unk68;
    uint16_t objectFlags;
    uint32_t unk6C;
};

class InteractiveObject : public DisplayObject
{
public:
    enum { Flag_MouseDisabled = 0x1000 };

    bool IsMouseDisabled() const { return (interactiveFlags >> 12) & 1; }
    void SetMouseDisabled(bool disabled)
    {
        if (disabled)
            interactiveFlags |= Flag_MouseDisabled;
        else
            interactiveFlags &= ~Flag_MouseDisabled;
    }

    uint64_t unk70, unk78, unk80, unk88, unk90, unk98, unkA0, unkA8;
    uint64_t unkB0;
    uint32_t interactiveFlags;
};

inline InteractiveObject* DisplayObject::ToInteractiveObject()
{
    return IsInteractiveObject() ? static_cast<InteractiveObject*>(this) : 0;
}

namespace AS3 {

namespace Instances {
namespace fl_display {

class InteractiveObject
{
public:
    void mouseEnabledGet(bool& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58;
    DisplayObject* pDispObj;
};

// src: STRING "mouseEnabled" (property getter of the ActionScript class flash.display.InteractiveObject)
void InteractiveObject::mouseEnabledGet(bool& result)
{
    result = !pDispObj->ToInteractiveObject()->IsMouseDisabled();
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_InteractiveObject_mouseEnabledGet

// @f4 0x142260880  Scaleform/gfx/as3/obj/display/as3_obj_display_interactiveobject.cpp:138
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_InteractiveObject_mouseEnabledSet {
template <class Enum, class Storage>
class EnumFlags
{
public:
    bool IsSet(Enum mask) const { return (Bits & mask) != 0; }

private:
    Storage Bits;
};

namespace Scaleform { namespace GFx {
class InteractiveObject;

class DisplayObjectBase
{
public:
    enum TypeMask { Mask_InteractiveObject = 0x80 };
    bool IsInteractiveObject() const { return TypeFlags.IsSet(Mask_InteractiveObject); }
    InteractiveObject* CharToInteractiveObject() { return IsInteractiveObject() ? reinterpret_cast<InteractiveObject*>(this) : 0; }

protected:
    unsigned char gap_00[0x6a];
    EnumFlags<TypeMask, unsigned short> TypeFlags;   // 0x6a
};

class InteractiveObject : public DisplayObjectBase
{
public:
    enum { Mask_MouseDisabled = 0x1000 };
    void SetMouseEnabled(bool enabled)
    {
        if (!enabled)
            Flags |= Mask_MouseDisabled;
        else
            Flags &= ~Mask_MouseDisabled;
    }

private:
    unsigned char gap_6c[0x4c];
    unsigned int Flags;   // 0xb8
};

namespace AS3 {
class Value;
namespace Instances { namespace fl_display {
class InteractiveObject
{
public:
    void mouseEnabledSet(const Value& result, bool value);

private:
    unsigned char gap_00[0x60];
    GFx::DisplayObjectBase* pDispObj;   // 0x60
};

// src: reasoned name, the setter of InteractiveObject.mouseEnabled
void InteractiveObject::mouseEnabledSet(const Value&, bool value)
{
    pDispObj->CharToInteractiveObject()->SetMouseEnabled(value);
}
}} // namespace Instances::fl_display
}}} // namespace Scaleform::GFx::AS3
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_InteractiveObject_mouseEnabledSet

// @f4 0x1422608c0  Scaleform/gfx/as3/obj/display/as3_obj_display_displayobject.cpp:467
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_mouseXGet {
class Unknown
{
public:
    virtual void unknown000();
    virtual void CreateRenderNode();
    virtual void GetMatrix();
    virtual void SetMatrix();
    virtual void GetMatrix3D();
    virtual void SetMatrix3D();
    virtual void GetProjectionMatrix3D();
    virtual void SetProjectionMatrix3D();
    virtual void ClearProjectionMatrix3D();
    virtual void GetViewMatrix3D();
    virtual void SetViewMatrix3D();
    virtual void ClearViewMatrix3D();
    virtual void UpdateViewAndPerspective();
    virtual void UpdateTransform3D();
    virtual void Has3D();
    virtual void GetBlendMode();
    virtual void SetBlendMode();
    virtual void GetRatio();
    virtual void SetRatio();
    virtual void SetScale9Grid();
    virtual void PropagateScale9GridExists();
    virtual void SetX();
    virtual void GetX();
    virtual void SetY();
    virtual void GetY();
    virtual void SetZ();
    virtual void GetZ();
    virtual void SetXScale();
    virtual void GetXScale();
    virtual void SetYScale();
    virtual void GetYScale();
    virtual void SetZScale();
    virtual void GetZScale();
    virtual void SetRotation();
    virtual void GetRotation();
    virtual void SetXRotation();
    virtual void GetXRotation();
    virtual void SetYRotation();
    virtual void GetYRotation();
    virtual void SetFOV();
    virtual void GetFOV();
    virtual void SetFocalLength();
    virtual void GetFocalLength();
    virtual void SetProjectionCenter();
    virtual void GetProjectionCenter();
    virtual void SetWidth();
    virtual void GetWidth();
    virtual void SetHeight();
    virtual void GetHeight();
    virtual double GetMouseX();
};

struct DisplayObject
{
    uint8_t unknown000[0x60];
    Unknown* object;
    void mouseXGet(double& result);
};

void DisplayObject::mouseXGet(double& result)
{
    result = object->GetMouseX();
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_mouseXGet

// @f4 0x1422608e0  Scaleform/gfx/as3/obj/display/as3_obj_display_displayobject.cpp:474
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_mouseYGet {
class Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_mouseYGet_Task
{
public:
    virtual void unknown000();
    virtual void CreateRenderNode();
    virtual void GetMatrix();
    virtual void SetMatrix();
    virtual void GetMatrix3D();
    virtual void SetMatrix3D();
    virtual void GetProjectionMatrix3D();
    virtual void SetProjectionMatrix3D();
    virtual void ClearProjectionMatrix3D();
    virtual void GetViewMatrix3D();
    virtual void SetViewMatrix3D();
    virtual void ClearViewMatrix3D();
    virtual void UpdateViewAndPerspective();
    virtual void UpdateTransform3D();
    virtual void Has3D();
    virtual void GetBlendMode();
    virtual void SetBlendMode();
    virtual void GetRatio();
    virtual void SetRatio();
    virtual void SetScale9Grid();
    virtual void PropagateScale9GridExists();
    virtual void SetX();
    virtual void GetX();
    virtual void SetY();
    virtual void GetY();
    virtual void SetZ();
    virtual void GetZ();
    virtual void SetXScale();
    virtual void GetXScale();
    virtual void SetYScale();
    virtual void GetYScale();
    virtual void SetZScale();
    virtual void GetZScale();
    virtual void SetRotation();
    virtual void GetRotation();
    virtual void SetXRotation();
    virtual void GetXRotation();
    virtual void SetYRotation();
    virtual void GetYRotation();
    virtual void SetFOV();
    virtual void GetFOV();
    virtual void SetFocalLength();
    virtual void GetFocalLength();
    virtual void SetProjectionCenter();
    virtual void GetProjectionCenter();
    virtual void SetWidth();
    virtual void GetWidth();
    virtual void SetHeight();
    virtual void GetHeight();
    virtual void GetMouseX();
    virtual double GetMouseY();
};

struct DisplayObject
{
    uint8_t unknown000[0x60];
    Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_mouseYGet_Task* task;
    void mouseYGet(double& result);
};

void DisplayObject::mouseYGet(double& result)
{
    result = task->GetMouseY();
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_mouseYGet

// @f4 0x142260900  Scaleform/gfx/as3/obj/display/as3_obj_display_graphics.cpp:728
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Graphics_moveTo_Value {
namespace Scaleform { namespace GFx {

class DisplayObjectBase
{
public:
    void SetDirtyFlag() throw();
    void InvalidateHitResult() const throw();
};

class DrawingContext
{
public:
    bool AcquirePath(bool newShapeFlag) throw();
    void MoveTo(float x, float y) throw();
};

namespace AS3 {

class Value;

namespace Instances { namespace fl_display {

class Graphics
{
public:
    void moveTo(const Value& result, double x, double y);

    char pad00[0x40];
    DrawingContext* pDrawing;       // 0x40
    DisplayObjectBase* pDispObj;    // 0x48
};

// src: PC_PDB_2019 0x142260900
void Graphics::moveTo(const Value& result, double x, double y)
{
    pDispObj->SetDirtyFlag();
    pDispObj->InvalidateHitResult();
    pDrawing->AcquirePath(false);
    pDrawing->MoveTo((float)(x * 20.0), (float)(y * 20.0));
    pDispObj->InvalidateHitResult();
}

}}

} } }
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Graphics_moveTo_Value

// @f4 0x142260980  Scaleform/gfx/as3/obj/display/as3_obj_display_graphics.h:230
void* Scaleform_GFx_AS3_Value_GetUndefined(void* self);
void Scaleform_GFx_AS3_Instances_fl_display_Graphics_moveTo_Value(void* self, void* context, float a, float b);

void Scaleform_GFx_AS3_Instances_fl_display_Graphics_moveTo_AS3_Obj_Display_All(void* self, float a, float b)
{
    void* context = Scaleform_GFx_AS3_Value_GetUndefined(self);
    Scaleform_GFx_AS3_Instances_fl_display_Graphics_moveTo_Value(self, context, a, b);
}

// @f4 0x1422609c0  Scaleform/gfx/as3/obj/display/as3_obj_display_graphicspath.cpp:112
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_GraphicsPath_moveTo {
// src: PDB 1.10.155 (names and layouts of this function and its classes)
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_vec {

class Vector_int
{
public:
    void PushBack(long value);
};

class Vector_double
{
public:
    void PushBack(double value);
};

}}}}}

namespace Scaleform { namespace GFx { namespace AS3 {

class Value;

}}}

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_display {

class GraphicsPath
{
public:
    uint8_t unknown000[0x40];
    Scaleform::GFx::AS3::Instances::fl_vec::Vector_int* commands;
    Scaleform::GFx::AS3::Instances::fl_vec::Vector_double* data;
    uint8_t unknown050[0x8];
};

}}}}}

void Scaleform_GFx_AS3_Instances_fl_display_GraphicsPath_moveTo(Scaleform::GFx::AS3::Instances::fl_display::GraphicsPath* object, const Scaleform::GFx::AS3::Value& result, double x, double y)
{
    object->commands->PushBack(2);
    object->data->PushBack(x);
    object->data->PushBack(y);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_GraphicsPath_moveTo

// @f4 0x142260a90  Scaleform/gfx/as3/obj/display/as3_obj_display_framelabel.cpp:57
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_FrameLabel_nameGet {
struct LocalRefCounted;

struct ASStringNode
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    int32_t refCount;
};

struct FrameLabel
{
    uint64_t unk00;
    uint64_t _pRCC;
    uint64_t pNext;
    uint64_t pPrev;
    uint64_t unk20;
    uint64_t pTraits;
    uint64_t DynAttrs;
    uint64_t pUserDataHolder;
    uint64_t unk40;
    ASStringNode* FrameName;
    void nameGet(ASStringNode** slot);
};
void Scaleform_GFx_ASStringNode_ReleaseNode(LocalRefCounted*);

void FrameLabel::nameGet(ASStringNode** result)
{
    ASStringNode* incoming = FrameName;
    ++incoming->refCount;

    ASStringNode* previous = *result;
    if (--previous->refCount == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode((LocalRefCounted*)previous);

    *result = incoming;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_FrameLabel_nameGet

// @f4 0x142260b40  Scaleform/gfx/as3/obj/display/as3_obj_display_displayobject.cpp:492
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_nameSet {
struct LocalRefCounted;

struct DisplayObject {
    uint8_t unk00[0x88];
    uint16_t flags;
};

struct Traits {
    uint8_t unk00[0x80];
    void* item;
};

struct RefCounted {
    uint8_t unk00[0x18];
    uint32_t refCount;
};

struct LocalResult {
    uint64_t unk00;
    RefCounted* refObj;
};

struct Self {
    uint8_t unk00[0x28];
    Traits* holder;
    uint8_t unk30[0x30];
    DisplayObject* flagObj;
};

void* Scaleform_GFx_AS3_VM_Error_ctor(LocalResult* out, uint32_t code, void* item);
void Scaleform_GFx_AS3_VM_ThrowTypeError(void* item, void* result);
void Scaleform_GFx_ASStringNode_ReleaseNode(LocalRefCounted*);
void Scaleform_GFx_DisplayObject_SetName(DisplayObject* flagObj, void* arg);

void Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_nameSet(Self* self, void* arg2, void* value)
{
    DisplayObject* flagObj = self->flagObj;
    if ((flagObj->flags & 1) != 0)
    {
        Traits* holder = self->holder;
        LocalResult local;
        void* item = holder->item;
        void* result = Scaleform_GFx_AS3_VM_Error_ctor(&local, 0x432, item);
        Scaleform_GFx_AS3_VM_ThrowTypeError(item, result);
        RefCounted* refObj = local.refObj;
        if (--refObj->refCount == 0)
            Scaleform_GFx_ASStringNode_ReleaseNode((LocalRefCounted*)refObj);
    }
    else
    {
        Scaleform_GFx_DisplayObject_SetName(flagObj, value);
        self->flagObj->flags &= 0xfffd;
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_nameSet

// @f4 0x142260bc0  Scaleform/gfx/as3/obj/display/as3_obj_display_stage.cpp:358
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Stage_nativeWindowGet {
namespace Scaleform {
namespace GFx {

// The player's user interface object: takes the messages for the ActionScript programmer.
class FlashUI
{
public:
    enum OutputMessageType { Output_Message, Output_Error, Output_Warning };

    virtual ~FlashUI();
    virtual void Output(OutputMessageType type, const char* message);
};

namespace AS3 {

class Value;
template <class T> class SPtr;

class VM
{
public:
    uint64_t unk00, unk08, unk10, unk18;
    FlashUI* pUI;
};

// Type information of an ActionScript object.
class Traits
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    VM* pVM;
};

namespace Instances {
namespace fl_display { class NativeWindow; }
namespace fl_display {

class Stage
{
public:
    void nativeWindowGet(SPtr<fl_display::NativeWindow>& result);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method instance::Stage::nativeWindowGet() is not implemented"
void Stage::nativeWindowGet(SPtr<fl_display::NativeWindow>&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method instance::Stage::nativeWindowGet() is not implemented\n");
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Stage_nativeWindowGet

// @f4 0x142260bf0  Scaleform/gfx/as3/obj/display/as3_obj_display_movieclip.cpp:486
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_MovieClip_nextFrame {
struct Sprite
{
    virtual int unk00();
    virtual int unk08();
    virtual int unk10();
    virtual int unk18();
    virtual int unk20();
    virtual int unk28();
    virtual int unk30();
    virtual int unk38();
    virtual int unk40();
    virtual int unk48();
    virtual int unk50();
    virtual int unk58();
    virtual int unk60();
    virtual int unk68();
    virtual int unk70();
    virtual int unk78();
    virtual int unk80();
    virtual int unk88();
    virtual int unk90();
    virtual int unk98();
    virtual int unka0();
    virtual int unka8();
    virtual int unkb0();
    virtual int unkb8();
    virtual int unkc0();
    virtual int unkc8();
    virtual int unkd0();
    virtual int unkd8();
    virtual int unke0();
    virtual int unke8();
    virtual int unkf0();
    virtual int unkf8();
    virtual int unk100();
    virtual int unk108();
    virtual int unk110();
    virtual int unk118();
    virtual int unk120();
    virtual int unk128();
    virtual int unk130();
    virtual int unk138();
    virtual int unk140();
    virtual int unk148();
    virtual int unk150();
    virtual int unk158();
    virtual int unk160();
    virtual int unk168();
    virtual int unk170();
    virtual int unk178();
    virtual int unk180();
    virtual int unk188();
    virtual int unk190();
    virtual int unk198();
    virtual int unk1a0();
    virtual int unk1a8();
    virtual int unk1b0();
    virtual int unk1b8();
    virtual int unk1c0();
    virtual int unk1c8();
    virtual int unk1d0();
    virtual int unk1d8();
    virtual int unk1e0();
    virtual int unk1e8();
    virtual int unk1f0();
    virtual int unk1f8();
    virtual int unk200();
    virtual int unk208();
    virtual int unk210();
    virtual int unk218();
    virtual int unk220();
    virtual int unk228();
    virtual int unk230();
    virtual int unk238();
    virtual int unk240();
    virtual int unk248();
    virtual int unk250();
    virtual int unk258();
    virtual int unk260();
    virtual int unk268();
    virtual int unk270();
    virtual int unk278();
    virtual int unk280();
    virtual int unk288();
    virtual int unk290();
    virtual int unk298();
    virtual int unk2a0();
    virtual int unk2a8();
    virtual int unk2b0();
    virtual int unk2b8();
    virtual int unk2c0();
    virtual int unk2c8();
    virtual int unk2d0();
    virtual int unk2d8();
    virtual int unk2e0();
    virtual int unk2e8();
    virtual int unk2f0();
    virtual int unk2f8();
    virtual int unk300();
    virtual int unk308();
    virtual int unk310();
    virtual int unk318();
    virtual int unk320();
    virtual int unk328();
    virtual int unk330();
    virtual int unk338();
    virtual int unk340();
    virtual int unk348();
    virtual int unk350();
    virtual int unk358();
    virtual int unk360();
    virtual int unk368();
    virtual void unk370(int value);
    virtual int unk378();
    virtual int unk380();
    virtual int unk388();
    virtual int unk390(int value);
};

struct MovieClip
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t pTraits;
    uint64_t DynAttrs;
    uint64_t pUserDataHolder;
    uint64_t VMRef;
    uint64_t pImpl_pObject;
    uint64_t unk50;
    uint64_t pLoaderInfo;
    Sprite* state;
    void nextFrame();
};

void MovieClip::nextFrame()
{
    Sprite* state = this->state;

    const int limit = state->unk378();
    const int current = state->unk358();
    if (current < limit)
        state->unk370(current + 1);

    state->unk390(1);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_MovieClip_nextFrame

// @f4 0x142260c50  Scaleform/gfx/as3/obj/display/as3_obj_display_movieclip.cpp:501
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_MovieClip_nextScene {
namespace Scaleform {
typedef size_t UPInt;

// Scaleform's reference-counting smart pointer.  src: PC_PDB_2019 (class name)
template <class C>
class Ptr {
public:
    C* operator->() const { return pObject; }
    C* GetPtr() const { return pObject; }

    C* pObject;
};

namespace GFx {
    // A scene of a movie: name, then its first frame and frame count (0x38 bytes).  src: PC_PDB_2019 (class name)
    struct SceneInfo {
        uint8_t unk00[0x10];
        unsigned Offset;
        unsigned NumFrames;
        uint8_t unk18[0x38 - 0x18];
    };

    // src: PC_PDB_2019 (class and member names)
    class MovieDataDef {
    public:
        class LoadTaskData;
    };

    // MovieDataDef::LoadTaskData::GetScenes (bound in the shared symbol map)
    const SceneInfo* Scaleform_GFx_MovieDataDef_LoadTaskData_GetScenes_GFx_MovieDef(const MovieDataDef::LoadTaskData* data, UPInt* pcount);

    // The movie definition data chain a sprite reaches its scenes through.  Reasoned layout.
    struct MovieDataDefData {
        uint8_t unk00[0x40];
        Ptr<MovieDataDef::LoadTaskData> pData;
    };
    struct MovieDefImpl {
        MovieDataDefData* GetDataDef() const { return pDataDef.GetPtr(); }

        uint8_t unk00[0x18];
        Ptr<MovieDataDefData> pDataDef;
    };
    struct DefImpl {
        uint8_t unk00[0x38];
        MovieDefImpl* pDefImpl;
    };

    // The movie root's ActionScript side.  src: PC_PDB_2019 (class name)
    class ASMovieRootBase {
    public:
        virtual void vf000();
        virtual void vf008();
        virtual void vf010();
        virtual void vf018();
        virtual int GetAVMVersion() const;
    };

    // src: PC_PDB_2019 (class name).  Virtual slots this unit does not call are placeholders.
    class Sprite {
    public:
        virtual void vf000();
        virtual void vf008();
        virtual void vf010();
        virtual void vf018();
        virtual void vf020();
        virtual void vf028();
        virtual void vf030();
        virtual void vf038();
        virtual void vf040();
        virtual void vf048();
        virtual void vf050();
        virtual void vf058();
        virtual void vf060();
        virtual void vf068();
        virtual void vf070();
        virtual void vf078();
        virtual void vf080();
        virtual void vf088();
        virtual void vf090();
        virtual void vf098();
        virtual void vf0A0();
        virtual void vf0A8();
        virtual void vf0B0();
        virtual void vf0B8();
        virtual void vf0C0();
        virtual void vf0C8();
        virtual void vf0D0();
        virtual void vf0D8();
        virtual void vf0E0();
        virtual void vf0E8();
        virtual void vf0F0();
        virtual void vf0F8();
        virtual void vf100();
        virtual void vf108();
        virtual void vf110();
        virtual void vf118();
        virtual void vf120();
        virtual void vf128();
        virtual void vf130();
        virtual void vf138();
        virtual void vf140();
        virtual void vf148();
        virtual void vf150();
        virtual void vf158();
        virtual void vf160();
        virtual void vf168();
        virtual void vf170();
        virtual void vf178();
        virtual void vf180();
        virtual void vf188();
        virtual void vf190();
        virtual void vf198();
        virtual void vf1A0();
        virtual void vf1A8();
        virtual void vf1B0();
        virtual void vf1B8();
        virtual void vf1C0();
        virtual void vf1C8();
        virtual void vf1D0();
        virtual void vf1D8();
        virtual void vf1E0();
        virtual void vf1E8();
        virtual void vf1F0();
        virtual void vf1F8();
        virtual void vf200();
        virtual void vf208();
        virtual DefImpl* GetResourceMovieDef() const;
        virtual void vf218();
        virtual void vf220();
        virtual void vf228();
        virtual void vf230();
        virtual void vf238();
        virtual void vf240();
        virtual void vf248();
        virtual void vf250();
        virtual void vf258();
        virtual void vf260();
        virtual void vf268();
        virtual void vf270();
        virtual void vf278();
        virtual void vf280();
        virtual void vf288();
        virtual void vf290();
        virtual void vf298();
        virtual void vf2A0();
        virtual void vf2A8();
        virtual void vf2B0();
        virtual void vf2B8();
        virtual void vf2C0();
        virtual void vf2C8();
        virtual void vf2D0();
        virtual void vf2D8();
        virtual void vf2E0();
        virtual void vf2E8();
        virtual void vf2F0();
        virtual void vf2F8();
        virtual void vf300();
        virtual void vf308();
        virtual void vf310();
        virtual void vf318();
        virtual void vf320();
        virtual void vf328();
        virtual void vf330();
        virtual void vf338();
        virtual void vf340();
        virtual void vf348();
        virtual void vf350();
        virtual unsigned GetCurrentFrame() const;
        virtual void vf360();
        virtual void vf368();
        virtual void GotoFrame(unsigned targetFrameNumber);
        virtual unsigned GetFrameCount() const;
        virtual void vf380();
        virtual void vf388();
        virtual void SetPlayState(int s);

        uint8_t unk008[0x110 - 0x08];
        ASMovieRootBase* pASRoot;
    };

    namespace AS3 {
        class Value;

        namespace Instances {
            namespace fl_display {
                // src: PC_PDB_2019 (class name and member)
                class MovieClip {
                public:
                    void nextScene(const Value& result);

                    uint8_t unk00[0x60];
                    Sprite* pDispObj;
                };
            }
        }
    }
}
}

// src: PC_PDB_2019 0x142260c50
void Scaleform::GFx::AS3::Instances::fl_display::MovieClip::nextScene(const Value& result)
{
    Sprite* sprite = pDispObj;
    if (sprite->pASRoot->GetAVMVersion() == 2) {
        UPInt cnt = 0;
        const SceneInfo* scenes = Scaleform_GFx_MovieDataDef_LoadTaskData_GetScenes_GFx_MovieDef(sprite->GetResourceMovieDef()->pDefImpl->GetDataDef()->pData.GetPtr(), &cnt);
        const unsigned curFrame = sprite->GetCurrentFrame();
        for (UPInt i = 0; i < cnt; ++i) {
            if (curFrame >= scenes[i].Offset && curFrame < scenes[i].Offset + scenes[i].NumFrames && i + 1 < cnt) {
                const unsigned frameCount = sprite->GetFrameCount();
                if (scenes[i + 1].Offset < frameCount) {
                    sprite->GotoFrame(scenes[i + 1].Offset);
                    sprite->SetPlayState(0);
                }
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_MovieClip_nextScene

// @f4 0x142260df0  Scaleform/gfx/as3/obj/display/as3_obj_display_displayobjectcontainer.cpp:119
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_DisplayObjectContainer_numChildrenGet {
struct Data { unsigned char unknown[0xe0]; unsigned value; };
    struct DisplayObjectContainer { unsigned char unknown[0x60]; Data* data;
    void numChildrenGet(unsigned* result) const;
};

void DisplayObjectContainer::numChildrenGet(unsigned* result) const
{
    *result = data->value;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_DisplayObjectContainer_numChildrenGet

// @f4 0x142260e00  Scaleform/gfx/as3/obj/display/as3_obj_display_stage.cpp:365
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Stage_numChildrenGet {
struct Data { unsigned char unknown[0xe0]; unsigned value; };
    struct Stage { unsigned char unknown[0x60]; Data* data;
    void numChildrenGet(unsigned* result) const;
};

void Stage::numChildrenGet(unsigned* result) const
{
    *result = data->value;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Stage_numChildrenGet

// @f4 0x142260e10  Scaleform/gfx/as3/obj/display/as3_obj_display_scene.cpp:119
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Scene_numFramesGet {
struct SceneInfo {
    uint64_t Name_pData;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t value;
};

struct TimelineDef {
    virtual void unk00();
    virtual void GetKey();
    virtual void GetResourceTypeCode();
    virtual void GetResourceReport();
    virtual void GetType();
    virtual void Display();
    virtual void DefPointTestLocal();
    virtual void GetBoundsLocal();
    virtual void GetRectBoundsLocal();
    virtual void GetVersion();
    virtual uint32_t GetFrameCount();
};

struct Holder {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    SceneInfo* inner;
    uint64_t unk48;
};

struct Scene {
    uint64_t unk00;
    uint64_t _pRCC;
    uint64_t pNext;
    uint64_t pPrev;
    uint64_t unk20;
    uint64_t pTraits;
    uint64_t DynAttrs;
    uint64_t pUserDataHolder;
    SceneInfo* inner;
    uint8_t* SpriteObj;
    void numFramesGet(uint32_t* out);
};

void Scene::numFramesGet(uint32_t* result)
{
    if (inner != 0) {
        *result = inner->value;
        return;
    }
    TimelineDef* sub = *(TimelineDef**)(SpriteObj + 0x110);
    *result = sub->GetFrameCount();
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Scene_numFramesGet

// @f4 0x142260e50  Scaleform/gfx/as3/obj/display/as3_obj_display_displayobject.cpp:509
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_opaqueBackgroundGet {
namespace Scaleform {
namespace GFx {

// The player's user interface object: takes the messages for the ActionScript programmer.
class FlashUI
{
public:
    enum OutputMessageType { Output_Message, Output_Error, Output_Warning };

    virtual ~FlashUI();
    virtual void Output(OutputMessageType type, const char* message);
};

namespace AS3 {

template <class T> class SPtr;

class VM
{
public:
    uint64_t unk00, unk08, unk10, unk18;
    FlashUI* pUI;
};

// Type information of an ActionScript object.
class Traits
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    VM* pVM;
};

namespace Instances {
namespace fl { class Object; }
namespace fl_display {

class DisplayObject
{
public:
    void opaqueBackgroundGet(SPtr<fl::Object>& result);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method DisplayObject::opaqueBackgroundGet() is not implemented"
void DisplayObject::opaqueBackgroundGet(SPtr<fl::Object>&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method DisplayObject::opaqueBackgroundGet() is not implemented\n");
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_opaqueBackgroundGet

// @f4 0x142260e80  Scaleform/gfx/as3/obj/display/as3_obj_display_displayobject.cpp:516
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_opaqueBackgroundSet {
namespace Scaleform {
namespace GFx {

// The player's user interface object: takes the messages for the ActionScript programmer.
class FlashUI
{
public:
    enum OutputMessageType { Output_Message, Output_Error, Output_Warning };

    virtual ~FlashUI();
    virtual void Output(OutputMessageType type, const char* message);
};

namespace AS3 {

class VM
{
public:
    uint64_t unk00, unk08, unk10, unk18;
    FlashUI* pUI;
};

// Type information of an ActionScript object.
class Traits
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    VM* pVM;
};

class Value
{
public:
    enum { Kind_Mask = 0x1F, Kind_Undefined = 0, Kind_Null = 10, Kind_FirstObject = 12, Kind_LastObject = 15 };

    uint32_t GetKind() const { return flags & Kind_Mask; }
    bool IsObject() const { return GetKind() >= Kind_FirstObject && GetKind() <= Kind_LastObject; }
    bool IsUndefined() const { return GetKind() == Kind_Undefined; }
    bool IsNull() const { return (IsObject() || GetKind() == Kind_Null) && !pObject; }
    bool IsNullOrUndefined() const { return IsNull() || IsUndefined(); }

    uint32_t flags;
    uint64_t unk08;
    void* pObject;          // 0x10
    uint64_t unk18;
};

namespace Instances {
namespace fl_display {

class DisplayObject
{
public:
    void opaqueBackgroundSet(const Value& result, const Value& value);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "opaqueBackground" (property setter of the ActionScript class flash.display.DisplayObject)
void DisplayObject::opaqueBackgroundSet(const Value&, const Value& value)
{
    if (!value.IsNullOrUndefined())
        pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method DisplayObject::opaqueBackgroundSet() is not implemented\n");
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_opaqueBackgroundSet

// @f4 0x142260ed0  Scaleform/gfx/as3/obj/display/as3_obj_display_stage.cpp:371
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Stage_orientationGet {
struct RefCounted
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    int32_t refCount;
};

struct Stage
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
    uint64_t unk58;
    void* unk60;
    void orientationGet(RefCounted** slot);
};

struct Context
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
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    RefCounted* unk120;
};

void Scaleform_GFx_ASStringNode_ReleaseNode(RefCounted* object);

void Stage::orientationGet(RefCounted** result)
{
    Context* context = (Context*)unk60;
    RefCounted* incoming = context->unk120;
    ++incoming->refCount;

    RefCounted* previous = *result;
    if (--previous->refCount == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode(previous);

    *result = incoming;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Stage_orientationGet

// @f4 0x142260f20  Scaleform/gfx/as3/obj/display/as3_obj_display_simplebutton.cpp:217
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_SimpleButton_overStateGet_AS3_Obj_Display_All {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void Scaleform_GFx_AS3_Instances_fl_display_SimpleButton_overStateGet_SPtr(void*, Object*);

void* Scaleform_GFx_AS3_Instances_fl_display_SimpleButton_overStateGet_AS3_Obj_Display_All(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    Scaleform_GFx_AS3_Instances_fl_display_SimpleButton_overStateGet_SPtr(apArg1, apArg2);
    return apArg2;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_SimpleButton_overStateGet_AS3_Obj_Display_All

// @f4 0x142260f40  Scaleform/gfx/as3/obj/display/as3_obj_display_simplebutton.cpp:125
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_SimpleButton_overStateGet_SPtr {

struct RefObject
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t counter;
};

struct SimpleButton
{
    uint64_t unk00;
    uint64_t _pRCC;
    uint64_t pNext;
    uint64_t pPrev;
    uint64_t unk20;
    uint64_t pTraits;
    uint64_t DynAttrs;
    uint64_t pUserDataHolder;
    uint64_t VMRef;
    uint64_t pImpl_pObject;
    uint64_t unk50;
    uint64_t pLoaderInfo;
    uint64_t pDispObj;
    uint64_t pReleaseProxy;
    uint64_t pContextMenu;
    uintptr_t boundObject;
    void overStateGet(uintptr_t* slot);
};
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RefCounted*);

void SimpleButton::overStateGet(uintptr_t* result)
{
    uintptr_t* p = result;
    uintptr_t* dest = &boundObject;
    if (dest == p)
        return;

    RefObject* current = (RefObject*)*dest;
    if (current)
        current->counter = (current->counter + 1) & 0x8fbfffff;

    uintptr_t incoming = *p;
    if (incoming) {
        if (incoming & 1) {
            *p = incoming - 1;
        } else {
            RefObject* old = (RefObject*)incoming;
            uint32_t count = old->counter;
            if (count & 0x3fffff) {
                old->counter = count - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal((RefCounted*)old);
            }
        }
    }
    *result = *dest;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_SimpleButton_overStateGet_SPtr

// @f4 0x142260fc0  Scaleform/gfx/as3/obj/display/as3_obj_display_simplebutton.cpp:132
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_SimpleButton_overStateSet {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

namespace Scaleform {
namespace GFx {
class DisplayObject
{
public:
    uint8_t pad0[0x6d];
    unsigned char AvmObjOffset;
};

namespace AS3 {
class Value;
class AvmButton;

namespace Instances {
namespace fl_display {
class DisplayObject
{
public:
    uint8_t pad0[0x58];
    void* pLoaderInfo;
    GFx::DisplayObject* pDispObj;
    void* pReleaseProxy;
};

class InteractiveObject : public DisplayObject
{
public:
    void* pad70;
};

class SimpleButton : public InteractiveObject
{
public:
    void overStateSet(const Value& result, DisplayObject* value);
    void* OverStateObject;
};
}
}
}
}
}

void Scaleform_GFx_AS3_AvmButton_SetOverStateObject(Scaleform::GFx::AS3::AvmButton*, Scaleform::GFx::DisplayObject*, Scaleform::GFx::AS3::Instances::fl_display::DisplayObject*);
void Scaleform_GFx_AS3_SPtr_SetPtr_DisplayObject(void*, Scaleform::GFx::AS3::Instances::fl_display::DisplayObject*);

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Instances {
namespace fl_display {
// src: PC_PDB_2019 0x142260fc0
void SimpleButton::overStateSet(const Value& result, DisplayObject* value)
{
    AvmButton* avm;
    if (pDispObj == 0)
    {
        avm = 0;
    }
    else
    {
        avm = (AvmButton*)((uint8_t*)pDispObj + ((unsigned __int64)(unsigned int)pDispObj->AvmObjOffset) * 4);
    }
    Scaleform_GFx_AS3_AvmButton_SetOverStateObject(avm, value->pDispObj, value);
    Scaleform_GFx_AS3_SPtr_SetPtr_DisplayObject(&OverStateObject, value);
}
}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_SimpleButton_overStateSet

// @f4 0x1422612a0  Scaleform/gfx/as3/obj/display/as3_obj_display_loaderinfo.cpp:235
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_LoaderInfo_parametersGet {
struct LoaderInfo;
struct Object2;
struct Object3;
struct Object4;
struct Object;
struct Object6;
struct FlashUI;

struct LoaderInfo
{
    uint8_t pad0[0x28];
    Object2* __restrict m28; // +0x28
    void Scaleform_GFx_AS3_Instances_fl_display_LoaderInfo_parametersGet(Object3* apArg2);
};

struct Object2
{
    uint8_t pad0[0x80];
    Object6* m80; // +0x80
};

struct Object3
{
    Object* m0; // +0x0
};

struct Object4
{
    void* m0; // +0x0
};

struct Object
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

struct Object6
{
    uint8_t pad0[0x20];
    FlashUI* m20; // +0x20
};

struct FlashUI
{
    virtual void vf0();
    virtual void vf1(int, const char*);
};

Object4* Scaleform_GFx_AS3_VM_MakeObject(void*, void*);
void* Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void*);

void LoaderInfo::Scaleform_GFx_AS3_Instances_fl_display_LoaderInfo_parametersGet(Object3* apArg2)
{
    Object4* __restrict result;
    {
        __int64 tmp;
        auto t2 = this->m28->m80;
        result = (Object4*)(Scaleform_GFx_AS3_VM_MakeObject(t2, &tmp));
    }
    void* __restrict value10 = result->m0;
    if (result->m0 != apArg2->m0)
    {
        void* value9 = (&result->m0)[0];
        if (apArg2->m0)
        {
            void* value8;
            if ((((unsigned __int64)apArg2->m0) & 1) != 0)
            {
                void* value3 = result->m0;
                (&apArg2->m0)[0] = (Object*)((uint8_t*)apArg2->m0 - 1);
                value8 = value3;
            }
            else
            {
                void* value7;
                value7 = result->m0;
                if (0 != (apArg2->m0->m20 & 0x3fffffu))
                {
                    void* __restrict value4 = apArg2->m0;
                    void* value5 = result->m0;
                    auto t1 = apArg2->m0->m20;
                    apArg2->m0->m20 = t1 - 1;
                    Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(value4);
                    value7 = value5;
                }
                value8 = value7;
            }
            value9 = value8;
        }
        apArg2->m0 = (Object*)value9;
        value10 = value9;
    }
    this->m28->m80->m20->vf1(2, "The method LoaderInfo::parametersGet() is not implemented\012");
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_LoaderInfo_parametersGet

// @f4 0x142261330  Scaleform/gfx/as3/obj/display/as3_obj_display_loaderinfo.cpp:242
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_LoaderInfo_parentAllowsChildGet {
namespace Scaleform {
namespace GFx {

// The player's user interface object: takes the messages for the ActionScript programmer.
class FlashUI
{
public:
    enum OutputMessageType { Output_Message, Output_Error, Output_Warning };

    virtual ~FlashUI();
    virtual void Output(OutputMessageType type, const char* message);
};

namespace AS3 {

class VM
{
public:
    uint64_t unk00, unk08, unk10, unk18;
    FlashUI* pUI;
};

// Type information of an ActionScript object.
class Traits
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    VM* pVM;
};

namespace Instances {
namespace fl_display {

class LoaderInfo
{
public:
    void parentAllowsChildGet(bool& result);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method LoaderInfo::parentAllowsChildGet() is not implemented"
void LoaderInfo::parentAllowsChildGet(bool&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method LoaderInfo::parentAllowsChildGet() is not implemented\n");
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_LoaderInfo_parentAllowsChildGet

// @f4 0x142261360  Scaleform/gfx/as3/obj/display/as3_obj_display_displayobject.cpp:1106
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_parentGet_AS3_Obj_Display_All {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_parentGet_SPtr(void*, Object*);

void* Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_parentGet_AS3_Obj_Display_All(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_parentGet_SPtr(apArg1, apArg2);
    return apArg2;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_parentGet_AS3_Obj_Display_All

// @f4 0x142261380  Scaleform/gfx/as3/obj/display/as3_obj_display_displayobject.cpp:524
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_parentGet_SPtr {
namespace Scaleform
{
template <typename T>
class Ptr
{
public:
    T* pObject;
};

namespace GFx
{
class DisplayObject;

class AvmDisplayObjBase
{
public:
    virtual ~AvmDisplayObjBase();
    virtual AvmDisplayObjBase* ToAvmDispObj();
};

class DisplayObjectBase
{
public:
    void* vftable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    DisplayObjectBase* pParent;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint32_t unk68;
    uint8_t unk6c;
    uint8_t AvmObjOffset;

    const AvmDisplayObjBase* GetAvmObjImpl() const
    {
        return reinterpret_cast<const AvmDisplayObjBase*>(
            reinterpret_cast<const char*>(this) + static_cast<size_t>(AvmObjOffset) * 4);
    }
};

class DisplayObject : public DisplayObjectBase
{
};

namespace AS3
{
template <int Stat>
class RefCountBaseGC
{
public:
    void* vftable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t RefCount;
    uint32_t unk24;

    void Release()
    {
        if (RefCount & 0x3fffff)
        {
            --RefCount;
            ReleaseInternal();
        }
    }

private:
    void ReleaseInternal() const;
};

template <typename T>
class SPtr
{
public:
    T* pObject;

    T* GetPtr() const
    {
        return ((uintptr_t)pObject & 1) ? (T*)((uintptr_t)pObject - 1) : pObject;
    }

    SPtr<T>& SetPtr(T* p);

    void Release()
    {
        if (pObject)
        {
            if ((uintptr_t)pObject & 1)
            {
                pObject = (T*)((uintptr_t)pObject - 1);
            }
            else
            {
                pObject->Release();
            }
            pObject = 0;
        }
    }
};

class PtrReleaseProxyBase
{
public:
    uint64_t unk00;
};

template <int Stat>
class PtrReleaseProxy : public PtrReleaseProxyBase
{
};

class Traits
{
public:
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
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    int32_t TraitsType;
};

namespace Instances
{
namespace fl_events
{
class EventDispatcher : public RefCountBaseGC<328>
{
public:
    Traits* pTraits;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
};
}  // namespace fl_events

namespace fl_display
{
class LoaderInfo;
class DisplayObjectContainer;

class DisplayObject : public fl_events::EventDispatcher
{
public:
    SPtr<LoaderInfo> pLoaderInfo;
    Ptr<GFx::DisplayObject> pDispObj;
    Ptr<PtrReleaseProxy<328> > pReleaseProxy;

    void parentGet(SPtr<DisplayObjectContainer>& result);
};

class DisplayObjectContainer : public DisplayObject
{
};
}  // namespace fl_display
}  // namespace Instances

class AvmDisplayObjBasePad
{
public:
    virtual ~AvmDisplayObjBasePad();
    Instances::fl_display::DisplayObject* pAS3RawPtr;
    SPtr<Instances::fl_display::DisplayObject> pAS3CollectiblePtr;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
};

class AvmDisplayObj : public AvmDisplayObjBasePad, public GFx::AvmDisplayObjBase
{
public:
    Instances::fl_display::DisplayObject* GetAS3Obj() const
    {
        if (pAS3CollectiblePtr.pObject)
        {
            return pAS3CollectiblePtr.GetPtr();
        }
        return ((uintptr_t)pAS3RawPtr & 1) ? (Instances::fl_display::DisplayObject*)((uintptr_t)pAS3RawPtr - 1) : pAS3RawPtr;
    }
};
}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform

// src: PC_PDB_2019 0x142261380
void Scaleform::GFx::AS3::Instances::fl_display::DisplayObject::parentGet(
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::DisplayObjectContainer>& result)
{
    GFx::DisplayObjectBase* parent = pDispObj.pObject->pParent;
    if (parent)
    {
        AS3::AvmDisplayObj* avmParent = static_cast<AS3::AvmDisplayObj*>(
            const_cast<GFx::AvmDisplayObjBase*>(parent->GetAvmObjImpl())->ToAvmDispObj());
        Instances::fl_display::DisplayObject* as3Parent = avmParent->GetAS3Obj();
        if (as3Parent && as3Parent->pTraits->TraitsType >= ::Scaleform::GFx::AS3::Traits_DisplayObjectContainer)
        {
            result.SetPtr(static_cast<DisplayObjectContainer*>(as3Parent));
            return;
        }
    }
    result.Release();
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_parentGet_SPtr

// @f4 0x142261420  Scaleform/gfx/as3/obj/display/as3_obj_display_loaderinfo.cpp:249
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_LoaderInfo_parentSandboxBridgeGet {
namespace Scaleform {
namespace GFx {

// The player's user interface object: takes the messages for the ActionScript programmer.
class FlashUI
{
public:
    enum OutputMessageType { Output_Message, Output_Error, Output_Warning };

    virtual ~FlashUI();
    virtual void Output(OutputMessageType type, const char* message);
};

namespace AS3 {

template <class T> class SPtr;

class VM
{
public:
    uint64_t unk00, unk08, unk10, unk18;
    FlashUI* pUI;
};

// Type information of an ActionScript object.
class Traits
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    VM* pVM;
};

namespace Instances {
namespace fl { class Object; }
namespace fl_display {

class LoaderInfo
{
public:
    void parentSandboxBridgeGet(SPtr<fl::Object>& result);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method LoaderInfo::parentSandboxBridgeGet() is not implemented"
void LoaderInfo::parentSandboxBridgeGet(SPtr<fl::Object>&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method LoaderInfo::parentSandboxBridgeGet() is not implemented\n");
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_LoaderInfo_parentSandboxBridgeGet

// @f4 0x142261450  Scaleform/gfx/as3/obj/display/as3_obj_display_loaderinfo.cpp:256
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_LoaderInfo_parentSandboxBridgeSet {
namespace Scaleform {
namespace GFx {

// The player's user interface object: takes the messages for the ActionScript programmer.
class FlashUI
{
public:
    enum OutputMessageType { Output_Message, Output_Error, Output_Warning };

    virtual ~FlashUI();
    virtual void Output(OutputMessageType type, const char* message);
};

namespace AS3 {

class Value;

class VM
{
public:
    uint64_t unk00, unk08, unk10, unk18;
    FlashUI* pUI;
};

// Type information of an ActionScript object.
class Traits
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    VM* pVM;
};

namespace Instances {
namespace fl_display {

class LoaderInfo
{
public:
    void parentSandboxBridgeSet(const Value& result, const Value& value);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method LoaderInfo::parentSandboxBridgeSet() is not implemented"
void LoaderInfo::parentSandboxBridgeSet(const Value&, const Value&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method LoaderInfo::parentSandboxBridgeSet() is not implemented\n");
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_LoaderInfo_parentSandboxBridgeSet

// @f4 0x142261b00  Scaleform/gfx/as3/obj/display/as3_obj_display_bitmap.cpp:83
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Bitmap_pixelSnappingGet {
namespace Scaleform {
namespace GFx {

class ASString
{
public:
    void operator=(const char* text);

    void* pNode;
};

namespace AS3 {

namespace Instances {
namespace fl_display {

class Bitmap
{
public:
    enum { Snapping_Never, Snapping_Always, Snapping_Auto };

    void pixelSnappingGet(ASString& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70;
    uint32_t pixelSnapping;
};

// src: STRING "pixelSnapping" (property getter of the ActionScript class flash.display.Bitmap)
void Bitmap::pixelSnappingGet(ASString& result)
{
    switch (pixelSnapping)
    {
    case Snapping_Never:
        result = "never";
        break;
    case Snapping_Always:
        result = "always";
        break;
    case Snapping_Auto:
        result = "auto";
        break;
    }
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Bitmap_pixelSnappingGet

// @f4 0x142261b50  Scaleform/gfx/as3/obj/display/as3_obj_display_bitmap.cpp:96
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Bitmap_pixelSnappingSet {
namespace Scaleform { namespace GFx
{
    class ASStringManager;

    class ASStringNode
    {
    public:
        void AddRef() { RefCount++; }
        void Release()
        {
            if (--RefCount == 0)
                ReleaseNode();
        }

        void ReleaseNode();

        const char*      pData;
        ASStringManager* pManager;
        ASStringNode*    pNextAlloc;
        uint32_t         RefCount;
        uint32_t         HashFlags;
        uint32_t         Size;
    };

    class ASConstString
    {
    protected:
        void AssignNode(ASStringNode* pnode) const
        {
            pnode->AddRef();
            pNode->Release();
            pNode = pnode;
        }

        mutable ASStringNode* pNode;
    };

    class ASString : public ASConstString
    {
    public:
        void operator=(const ASString& src) { AssignNode(src.pNode); }
        const char* ToCStr() const { return pNode->pData; }
    };
} }

namespace Scaleform
{
    template<class C>
    class Ptr
    {
    public:
        C* GetPtr() const { return pObject; }
        operator bool() const { return pObject != 0; }

        C* pObject;
    };

    namespace Render
    {
        class TreeNode;
    }

    namespace GFx
    {
        class DisplayObject
        {
        public:
            virtual ~DisplayObject();
        };

        namespace AS3
        {
            class Value;

            template<class T>
            class SPtr
            {
            public:
                T* pObject;
            };

            class AvmBitmap : public GFx::DisplayObject
            {
            public:
                Render::TreeNode* RecreateRenderNode() const;
            };

            namespace Instances { namespace fl_display
            {
                class BitmapData;

                class DisplayObject
                {
                public:
                    virtual ~DisplayObject();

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
                    uint64_t unk58;
                    Ptr<GFx::DisplayObject> pDispObj;
                    uint64_t                unk68;
                };

                class Bitmap : public DisplayObject
                {
                public:
                    enum PixelSnappingType
                    {
                        PixelSnapping_Never,
                        PixelSnapping_Always,
                        PixelSnapping_Auto
                    };

                    void pixelSnappingSet(const Value& result, const ASString& value);

                protected:
                    PixelSnappingType String2PixelSnapping(const char* str);

                    SPtr<BitmapData>  pBitmapData;
                    PixelSnappingType PixelSnapping;
                    bool              Smoothing;
                };

                // src: PC_PDB_2019 0x142261b50
                void Bitmap::pixelSnappingSet(const Value& result, const ASString& value)
                {
                    PixelSnapping = String2PixelSnapping(value.ToCStr());
                    if (pDispObj)
                    {
                        AvmBitmap* avmBmp = static_cast<AvmBitmap*>(pDispObj.GetPtr());
                        avmBmp->RecreateRenderNode();
                    }
                }
            } }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Bitmap_pixelSnappingSet

// @f4 0x142261b80  Scaleform/gfx/as3/obj/display/as3_obj_display_movieclip.cpp:539
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_MovieClip_play {
struct Target;
struct Operations { void* preceding[114]; void (*set)(Target*, unsigned); };
struct Target { Operations* operations; };
    struct MovieClip { unsigned char unknown[0x60]; Target* target;
    void play();
};

void MovieClip::play()
{
    target->operations->set(target, 0);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_MovieClip_play

// @f4 0x142261b90  Scaleform/gfx/as3/obj/display/as3_obj_display_movieclip.cpp:550
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_MovieClip_prevFrame {
struct Sprite
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual void unk28() = 0;
    virtual void unk30() = 0;
    virtual void unk38() = 0;
    virtual void unk40() = 0;
    virtual void unk48() = 0;
    virtual void unk50() = 0;
    virtual void unk58() = 0;
    virtual void unk60() = 0;
    virtual void unk68() = 0;
    virtual void unk70() = 0;
    virtual void unk78() = 0;
    virtual void unk80() = 0;
    virtual void unk88() = 0;
    virtual void unk90() = 0;
    virtual void unk98() = 0;
    virtual void unka0() = 0;
    virtual void unka8() = 0;
    virtual void unkb0() = 0;
    virtual void unkb8() = 0;
    virtual void unkc0() = 0;
    virtual void unkc8() = 0;
    virtual void unkd0() = 0;
    virtual void unkd8() = 0;
    virtual void unke0() = 0;
    virtual void unke8() = 0;
    virtual void unkf0() = 0;
    virtual void unkf8() = 0;
    virtual void unk100() = 0;
    virtual void unk108() = 0;
    virtual void unk110() = 0;
    virtual void unk118() = 0;
    virtual void unk120() = 0;
    virtual void unk128() = 0;
    virtual void unk130() = 0;
    virtual void unk138() = 0;
    virtual void unk140() = 0;
    virtual void unk148() = 0;
    virtual void unk150() = 0;
    virtual void unk158() = 0;
    virtual void unk160() = 0;
    virtual void unk168() = 0;
    virtual void unk170() = 0;
    virtual void unk178() = 0;
    virtual void unk180() = 0;
    virtual void unk188() = 0;
    virtual void unk190() = 0;
    virtual void unk198() = 0;
    virtual void unk1a0() = 0;
    virtual void unk1a8() = 0;
    virtual void unk1b0() = 0;
    virtual void unk1b8() = 0;
    virtual void unk1c0() = 0;
    virtual void unk1c8() = 0;
    virtual void unk1d0() = 0;
    virtual void unk1d8() = 0;
    virtual void unk1e0() = 0;
    virtual void unk1e8() = 0;
    virtual void unk1f0() = 0;
    virtual void unk1f8() = 0;
    virtual void unk200() = 0;
    virtual void unk208() = 0;
    virtual void unk210() = 0;
    virtual void unk218() = 0;
    virtual void unk220() = 0;
    virtual void unk228() = 0;
    virtual void unk230() = 0;
    virtual void unk238() = 0;
    virtual void unk240() = 0;
    virtual void unk248() = 0;
    virtual void unk250() = 0;
    virtual void unk258() = 0;
    virtual void unk260() = 0;
    virtual void unk268() = 0;
    virtual void unk270() = 0;
    virtual void unk278() = 0;
    virtual void unk280() = 0;
    virtual void unk288() = 0;
    virtual void unk290() = 0;
    virtual void unk298() = 0;
    virtual void unk2a0() = 0;
    virtual void unk2a8() = 0;
    virtual void unk2b0() = 0;
    virtual void unk2b8() = 0;
    virtual void unk2c0() = 0;
    virtual void unk2c8() = 0;
    virtual void unk2d0() = 0;
    virtual void unk2d8() = 0;
    virtual void unk2e0() = 0;
    virtual void unk2e8() = 0;
    virtual void unk2f0() = 0;
    virtual void unk2f8() = 0;
    virtual void unk300() = 0;
    virtual void unk308() = 0;
    virtual void unk310() = 0;
    virtual void unk318() = 0;
    virtual void unk320() = 0;
    virtual void unk328() = 0;
    virtual void unk330() = 0;
    virtual void unk338() = 0;
    virtual void unk340() = 0;
    virtual void unk348() = 0;
    virtual void unk350() = 0;
    virtual int unk358() = 0;
    virtual void unk360() = 0;
    virtual void unk368() = 0;
    virtual void unk370(uint32_t index) = 0;
    virtual void unk378() = 0;
    virtual void unk380() = 0;
    virtual void unk388() = 0;
    virtual void unk390(uint32_t count) = 0;
};

struct MovieClip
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
    uint64_t unk58;
    Sprite* subObject;
    void prevFrame();
};

void MovieClip::prevFrame()
{
    Sprite* sub = subObject;
    int count = sub->unk358();
    if (count > 0)
        sub->unk370((uint32_t)(count - 1));
    sub->unk390(1);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_MovieClip_prevFrame

// @f4 0x142261be0  Scaleform/gfx/as3/obj/display/as3_obj_display_movieclip.cpp:564
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_MovieClip_prevScene {
namespace Scaleform {
typedef size_t UPInt;

// Scaleform's reference-counting smart pointer.  src: PC_PDB_2019 (class name)
template <class C>
class Ptr {
public:
    C* operator->() const { return pObject; }
    C* GetPtr() const { return pObject; }

    C* pObject;
};

namespace GFx {
    // A scene of a movie: name, then its first frame and frame count (0x38 bytes).  src: PC_PDB_2019 (class name)
    struct SceneInfo {
        uint8_t unk00[0x10];
        unsigned Offset;
        unsigned NumFrames;
        uint8_t unk18[0x38 - 0x18];
    };

    // src: PC_PDB_2019 (class and member names)
    class MovieDataDef {
    public:
        class LoadTaskData;
    };

    // MovieDataDef::LoadTaskData::GetScenes (bound in the shared symbol map)
    const SceneInfo* Scaleform_GFx_MovieDataDef_LoadTaskData_GetScenes_GFx_MovieDef(const MovieDataDef::LoadTaskData* data, UPInt* pcount);

    // The movie definition data chain a sprite reaches its scenes through.  Reasoned layout.
    struct MovieDataDefData {
        uint8_t unk00[0x40];
        Ptr<MovieDataDef::LoadTaskData> pData;
    };
    struct MovieDefImpl {
        MovieDataDefData* GetDataDef() const { return pDataDef.GetPtr(); }

        uint8_t unk00[0x18];
        Ptr<MovieDataDefData> pDataDef;
    };
    struct DefImpl {
        uint8_t unk00[0x38];
        MovieDefImpl* pDefImpl;
    };

    // The movie root's ActionScript side.  src: PC_PDB_2019 (class name)
    class ASMovieRootBase {
    public:
        virtual void vf000();
        virtual void vf008();
        virtual void vf010();
        virtual void vf018();
        virtual int GetAVMVersion() const;
    };

    // src: PC_PDB_2019 (class name).  Virtual slots this unit does not call are placeholders.
    class Sprite {
    public:
        virtual void vf000();
        virtual void vf008();
        virtual void vf010();
        virtual void vf018();
        virtual void vf020();
        virtual void vf028();
        virtual void vf030();
        virtual void vf038();
        virtual void vf040();
        virtual void vf048();
        virtual void vf050();
        virtual void vf058();
        virtual void vf060();
        virtual void vf068();
        virtual void vf070();
        virtual void vf078();
        virtual void vf080();
        virtual void vf088();
        virtual void vf090();
        virtual void vf098();
        virtual void vf0A0();
        virtual void vf0A8();
        virtual void vf0B0();
        virtual void vf0B8();
        virtual void vf0C0();
        virtual void vf0C8();
        virtual void vf0D0();
        virtual void vf0D8();
        virtual void vf0E0();
        virtual void vf0E8();
        virtual void vf0F0();
        virtual void vf0F8();
        virtual void vf100();
        virtual void vf108();
        virtual void vf110();
        virtual void vf118();
        virtual void vf120();
        virtual void vf128();
        virtual void vf130();
        virtual void vf138();
        virtual void vf140();
        virtual void vf148();
        virtual void vf150();
        virtual void vf158();
        virtual void vf160();
        virtual void vf168();
        virtual void vf170();
        virtual void vf178();
        virtual void vf180();
        virtual void vf188();
        virtual void vf190();
        virtual void vf198();
        virtual void vf1A0();
        virtual void vf1A8();
        virtual void vf1B0();
        virtual void vf1B8();
        virtual void vf1C0();
        virtual void vf1C8();
        virtual void vf1D0();
        virtual void vf1D8();
        virtual void vf1E0();
        virtual void vf1E8();
        virtual void vf1F0();
        virtual void vf1F8();
        virtual void vf200();
        virtual void vf208();
        virtual DefImpl* GetResourceMovieDef() const;
        virtual void vf218();
        virtual void vf220();
        virtual void vf228();
        virtual void vf230();
        virtual void vf238();
        virtual void vf240();
        virtual void vf248();
        virtual void vf250();
        virtual void vf258();
        virtual void vf260();
        virtual void vf268();
        virtual void vf270();
        virtual void vf278();
        virtual void vf280();
        virtual void vf288();
        virtual void vf290();
        virtual void vf298();
        virtual void vf2A0();
        virtual void vf2A8();
        virtual void vf2B0();
        virtual void vf2B8();
        virtual void vf2C0();
        virtual void vf2C8();
        virtual void vf2D0();
        virtual void vf2D8();
        virtual void vf2E0();
        virtual void vf2E8();
        virtual void vf2F0();
        virtual void vf2F8();
        virtual void vf300();
        virtual void vf308();
        virtual void vf310();
        virtual void vf318();
        virtual void vf320();
        virtual void vf328();
        virtual void vf330();
        virtual void vf338();
        virtual void vf340();
        virtual void vf348();
        virtual void vf350();
        virtual unsigned GetCurrentFrame() const;
        virtual void vf360();
        virtual void vf368();
        virtual void GotoFrame(unsigned targetFrameNumber);
        virtual void vf378();
        virtual void vf380();
        virtual void vf388();
        virtual void SetPlayState(int s);

        uint8_t unk008[0x110 - 0x08];
        ASMovieRootBase* pASRoot;
    };

    namespace AS3 {
        class Value;

        namespace Instances {
            namespace fl_display {
                // src: PC_PDB_2019 (class name and member)
                class MovieClip {
                public:
                    void prevScene(const Value& result);

                    uint8_t unk00[0x60];
                    Sprite* pDispObj;
                };
            }
        }
    }
}
}

// src: PC_PDB_2019 0x142261be0
void Scaleform::GFx::AS3::Instances::fl_display::MovieClip::prevScene(const Value& result)
{
    Sprite* sprite = pDispObj;
    if (sprite->pASRoot->GetAVMVersion() == 2) {
        UPInt cnt = 0;
        const SceneInfo* scenes = Scaleform_GFx_MovieDataDef_LoadTaskData_GetScenes_GFx_MovieDef(sprite->GetResourceMovieDef()->pDefImpl->GetDataDef()->pData.GetPtr(), &cnt);
        const unsigned curFrame = sprite->GetCurrentFrame();
        for (UPInt i = 0; i < cnt; ++i) {
            if (curFrame >= scenes[i].Offset && curFrame < scenes[i].Offset + scenes[i].NumFrames && i > 0) {
                sprite->GotoFrame(scenes[i - 1].Offset);
                sprite->SetPlayState(0);
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_MovieClip_prevScene

// @f4 0x142261cb0  Scaleform/gfx/as3/obj/display/as3_obj_display_stage.cpp:379
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Stage_qualityGet {
namespace Scaleform {
namespace GFx {

class ASString;

// The player's user interface object: takes the messages for the ActionScript programmer.
class FlashUI
{
public:
    enum OutputMessageType { Output_Message, Output_Error, Output_Warning };

    virtual ~FlashUI();
    virtual void Output(OutputMessageType type, const char* message);
};

namespace AS3 {

class VM
{
public:
    uint64_t unk00, unk08, unk10, unk18;
    FlashUI* pUI;
};

// Type information of an ActionScript object.
class Traits
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    VM* pVM;
};

namespace Instances {
namespace fl_display {

class Stage
{
public:
    void qualityGet(ASString& result);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method Stage::qualityGet() is not implemented"
void Stage::qualityGet(ASString&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method Stage::qualityGet() is not implemented\n");
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Stage_qualityGet

// @f4 0x142261ce0  Scaleform/gfx/as3/obj/display/as3_obj_display_stage.cpp:386
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Stage_qualitySet {
namespace Scaleform {
namespace GFx {

class ASString;

// The player's user interface object: takes the messages for the ActionScript programmer.
class FlashUI
{
public:
    enum OutputMessageType { Output_Message, Output_Error, Output_Warning };

    virtual ~FlashUI();
    virtual void Output(OutputMessageType type, const char* message);
};

namespace AS3 {

class Value;

class VM
{
public:
    uint64_t unk00, unk08, unk10, unk18;
    FlashUI* pUI;
};

// Type information of an ActionScript object.
class Traits
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    VM* pVM;
};

namespace Instances {
namespace fl_display {

class Stage
{
public:
    void qualitySet(const Value& result, const ASString& value);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method Stage::qualitySet() is not implemented"
void Stage::qualitySet(const Value&, const ASString&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method Stage::qualitySet() is not implemented\n");
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Stage_qualitySet

// @f4 0x142261d10  Scaleform/gfx/as3/obj/utils/as3_obj_utils_bytearray.h:405
void Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_readUnsignedInt_ulong(void*, void*);

int Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_readUnsignedInt_AS3_Obj_Display_All(void* apArg1)
{
    int tmp;
    Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_readUnsignedInt_ulong(apArg1, &tmp);
    return tmp;
}

// @f4 0x142261d30  Scaleform/gfx/as3/obj/display/as3_obj_display_bitmapdata.cpp:1091
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_BitmapData_rectGet_AS3_Obj_Display_All {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void Scaleform_GFx_AS3_Instances_fl_display_BitmapData_rectGet_SPtr(void*, Object*);

void* Scaleform_GFx_AS3_Instances_fl_display_BitmapData_rectGet_AS3_Obj_Display_All(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    Scaleform_GFx_AS3_Instances_fl_display_BitmapData_rectGet_SPtr(apArg1, apArg2);
    return apArg2;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_BitmapData_rectGet_AS3_Obj_Display_All

// @f4 0x142261fe0  Scaleform/gfx/as3/obj/display/as3_obj_display_displayobjectcontainer.cpp:486
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_DisplayObjectContainer_removeChildAt_AS3_Obj_Display_All {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void Scaleform_GFx_AS3_Instances_fl_display_DisplayObjectContainer_removeChildAt_SPtr(void*, Object*);

void* Scaleform_GFx_AS3_Instances_fl_display_DisplayObjectContainer_removeChildAt_AS3_Obj_Display_All(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    Scaleform_GFx_AS3_Instances_fl_display_DisplayObjectContainer_removeChildAt_SPtr(apArg1, apArg2);
    return apArg2;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_DisplayObjectContainer_removeChildAt_AS3_Obj_Display_All

// @f4 0x142262130  Scaleform/gfx/as3/obj/display/as3_obj_display_stage.cpp:658
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Stage_removeChildAt_AS3_Obj_Display_All {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void Scaleform_GFx_AS3_Instances_fl_display_DisplayObjectContainer_removeChildAt_SPtr(void*, Object*);

void* Scaleform_GFx_AS3_Instances_fl_display_Stage_removeChildAt_AS3_Obj_Display_All(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    Scaleform_GFx_AS3_Instances_fl_display_DisplayObjectContainer_removeChildAt_SPtr(apArg1, apArg2);
    return apArg2;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Stage_removeChildAt_AS3_Obj_Display_All

// @f4 0x142262150  Scaleform/gfx/as3/obj/display/as3_obj_display_stage.cpp:583
// Same code as 0x14019c020 (matched). Original name unknown.
void Scaleform_GFx_AS3_Instances_fl_display_DisplayObjectContainer_removeChildAt_SPtr();

void Scaleform_GFx_AS3_Instances_fl_display_Stage_removeChildAt_SPtr(void)
{
    Scaleform_GFx_AS3_Instances_fl_display_DisplayObjectContainer_removeChildAt_SPtr();
    return;
}

// @f4 0x142262160  Scaleform/gfx/as3/obj/display/as3_obj_display_displayobjectcontainer.cpp:372
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_DisplayObjectContainer_removeChildren {
struct AvmDisplayObjBase {
    virtual void unk00() = 0;
    virtual void ToAvmInteractiveObjBase() = 0;
    virtual void ToAvmSpriteBase() = 0;
    virtual void ToAvmButttonBase() = 0;
    virtual void ToAvmTextFieldBase() = 0;
    virtual void* unk28() = 0;
};

struct FlashUI {
    virtual void unk00() = 0;
    virtual void unk08(int code, void* data) = 0;
};

struct Table {
    uint32_t slots[0x1b];
    uint8_t unk6c;
    uint8_t index;
    uint16_t unk6e;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    int32_t count;
};

struct VM {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t StringManagerRef;
    uint64_t GC;
    FlashUI* worker;
};

struct Traits {
    uint64_t unk00;
    uint64_t _pRCC;
    uint64_t pNext;
    uint64_t pPrev;
    uint64_t unk20;
    uint64_t FirstOwnSlotNum;
    uint64_t Parent;
    uint64_t VArray_Data_Data;
    uint64_t VArray_Data_Size;
    uint64_t VArray_Data_Policy;
    uint64_t Set;
    uint64_t FirstOwnSlotInd;
    uint64_t FixedValueSlotNumber;
    uint64_t unk68;
    uint64_t Flags;
    uint64_t unk78;
    VM* child;
};

struct DisplayObjectContainer {
    uint64_t unk00;
    uint64_t _pRCC;
    uint64_t pNext;
    uint64_t pPrev;
    uint64_t unk20;
    Traits* manager;
    uint64_t DynAttrs;
    uint64_t pUserDataHolder;
    uint64_t VMRef;
    uint64_t pImpl_pObject;
    uint64_t unk50;
    uint64_t pLoaderInfo;
    Table* table;
    void removeChildren(void* unused, long start, long end);
};

struct AllocatedItem {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
};

struct ErrorRef {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t refCount;
};

struct ErrorHolder {
    void* unk00;
    ErrorRef* ref;
};

extern "C" {
extern char str_The_method_instance_DisplayObjectContain;
void Scaleform_GFx_AS3_AvmDisplayObjContainer_RemoveChildAt(void* handler, int position);
void* Scaleform_GFx_AS3_VM_Error_ctor(ErrorHolder* holder, int code, VM* child);
void Scaleform_GFx_AS3_VM_ThrowRangeError(VM* child, void* error);
void Scaleform_GFx_ASStringNode_ReleaseNode(ErrorRef* ref);
}

void DisplayObjectContainer::removeChildren(void* result, long beginIndex, long endIndex)
{
    Table* table = this->table;
    int count = table->count;

    if (beginIndex >= 0 && beginIndex < count && endIndex >= 0) {
        AvmDisplayObjBase* provider = (AvmDisplayObjBase*)&table->slots[table->index];
        void* allocated = provider->unk28();
        AllocatedItem* item = (AllocatedItem*)allocated;
        void* handler = allocated ? (void*)(item - 1) : 0;

        for (int i = beginIndex; i < endIndex && i < count; ++i)
            Scaleform_GFx_AS3_AvmDisplayObjContainer_RemoveChildAt(handler, beginIndex);

        manager->child->worker->unk08(2, &str_The_method_instance_DisplayObjectContain);
    } else {
        VM* child = manager->child;
        ErrorHolder holder;
        void* error = Scaleform_GFx_AS3_VM_Error_ctor(&holder, 0x7d6, child);
        Scaleform_GFx_AS3_VM_ThrowRangeError(child, error);
        ErrorRef* ref = holder.ref;
        if (--ref->refCount == 0)
            Scaleform_GFx_ASStringNode_ReleaseNode(ref);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_DisplayObjectContainer_removeChildren

// @f4 0x142262250  Scaleform/gfx/as3/obj/display/as3_obj_display_stage.cpp:589
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Stage_removeEventListener {
struct WatchedValue {
    uint8_t unk00[0x2d0];
    uint64_t value;
};

struct Link {
    uint8_t unk00[0x2d0];
    WatchedValue* watched;
};

struct Traits {
    uint8_t unk00[0x80];
    Link* link;
};

struct CounterOwner {
    uint8_t unk00[0x128];
    uint32_t counter;
};

struct Stage {
    uint8_t unk00[0x28];
    Traits* holder;
    uint8_t unk30[0x30];
    CounterOwner* counterOwner;
    void removeEventListener(void* data, uint64_t* observed, void* userData, bool flag);
};

void Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_removeEventListener(Stage* context, void* data, uint64_t* observed, void* userData, bool flag);

void Stage::removeEventListener(void* result, uint64_t* type, void* listener, bool useCapture)
{
    Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_removeEventListener(this, result, type, listener, useCapture);

    if (*type == holder->link->watched->value)
        --counterOwner->counter;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Stage_removeEventListener

// @f4 0x1422622b0  Scaleform/gfx/as3/obj/display/as3_obj_display_displayobject.cpp:549
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_rootGet {
namespace Scaleform {
namespace GFx {

class DisplayObject;

namespace AS3 {

template <int Stat>
class RefCountBaseGC {
public:
    char pad00[0x20];
    mutable unsigned int RefCount;

private:
    void ReleaseInternal() const;

public:
    void Release() const {
        if (RefCount & 0x3FFFFFu) {
            --RefCount;
            ReleaseInternal();
        }
    }
};

template <class T>
class SPtr {
public:
    T* pObject;

    SPtr<T>& SetPtr(T* p);

    void Clear() {
        if (pObject) {
            if (reinterpret_cast<unsigned __int64>(pObject) & 1) {
                pObject = reinterpret_cast<T*>(reinterpret_cast<unsigned __int64>(pObject) - 1);
            } else {
                pObject->Release();
            }
            pObject = 0;
        }
    }
};

namespace Instances {
namespace fl_display {

class DisplayObject : public RefCountBaseGC<328> {};

}
}

class AvmDisplayObj {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v0a(); virtual void v0b();
    virtual void v0c(); virtual void v0d();
    virtual void CreateASInstance(bool b); // +0x70 = 0xE * 8

    Instances::fl_display::DisplayObject* f08;
    Instances::fl_display::DisplayObject* f10;

    GFx::DisplayObject* GetRoot();
};

}

class DisplayObject {
public:
    char pad00[0x6D];
    unsigned char AvmObjOffset;

    AS3::AvmDisplayObj* GetAvmObj() {
        return reinterpret_cast<AS3::AvmDisplayObj*>(reinterpret_cast<unsigned int*>(this) + AvmObjOffset);
    }
};

namespace AS3 {

struct DisplayObjInstance {
    char pad00[0x60];
    GFx::DisplayObject* pDispObj;

    void rootGet(SPtr<Instances::fl_display::DisplayObject>& result);
};

void DisplayObjInstance::rootGet(SPtr<Instances::fl_display::DisplayObject>& result) {
    AvmDisplayObj* avm = !pDispObj ? 0 : pDispObj->GetAvmObj();
    GFx::DisplayObject* root = avm->GetRoot();
    if (root) {
        AvmDisplayObj* rootAvm = root->GetAvmObj();
        if (rootAvm) {
            rootAvm->CreateASInstance(true);
            Instances::fl_display::DisplayObject* obj = rootAvm->f10;
            if (!obj)
                obj = rootAvm->f08;
            if (reinterpret_cast<unsigned __int64>(obj) & 1)
                obj = reinterpret_cast<Instances::fl_display::DisplayObject*>(reinterpret_cast<unsigned __int64>(obj) - 1);
            result.SetPtr(obj);
            return;
        }
    }
    result.Clear();
}

}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_rootGet

// @f4 0x142262370  Scaleform/gfx/as3/obj/display/as3_obj_display_displayobject.cpp:563
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_rotationGet {
struct DisplayObjectBase {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
    virtual void unkc0();
    virtual void unkc8();
    virtual void unkd0();
    virtual void unkd8();
    virtual void unke0();
    virtual void unke8();
    virtual void unkf0();
    virtual void unkf8();
    virtual void unk100();
    virtual void unk108();
    virtual double unk110();
};

struct Outer {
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
    uint64_t unk58;
    DisplayObjectBase* inner;
};

void Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_rotationGet(Outer* self, double* result)
{
    DisplayObjectBase* inner = self->inner;
    *result = inner->unk110();
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_rotationGet

// @f4 0x142262390  Scaleform/gfx/as3/obj/display/as3_obj_display_displayobject.cpp:570
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_rotationSet {
struct Object;
struct Operations
{
    void* preceding[33];
    void (*set)(Object*, double);
};
struct Object { Operations* operations; };
struct Binding { unsigned char unknown[0x60]; Object* target; };

void Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_rotationSet(Binding* self, void*, double value)
{
    Object* target = self->target;
    target->operations->set(target, value);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_rotationSet

// @f4 0x1422623b0  Scaleform/gfx/as3/obj/display/as3_obj_display_displayobject.cpp:579
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_rotationXGet {
namespace Scaleform { namespace GFx {
class DisplayObject {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual double GetXRotation() const;
};
namespace AS3 { namespace Instances { namespace fl_display {
class DisplayObject {
public:
    void rotationXGet(double& result);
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
    uint64_t unk58;
    GFx::DisplayObject* pDispObj;   // 60
};
}}}
}}

// src: PC_PDB_2019 0x1422623b0
void Scaleform::GFx::AS3::Instances::fl_display::DisplayObject::rotationXGet(double& result) {
    result = pDispObj->GetXRotation();
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_rotationXGet

// @f4 0x1422623d0  Scaleform/gfx/as3/obj/display/as3_obj_display_displayobject.cpp:586
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_rotationXSet {
struct Object;
struct Operations
{
    void* preceding[35];
    void (*set)(Object*, double);
};
struct Object { Operations* operations; };
struct Binding { unsigned char unknown[0x60]; Object* target; };

void Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_rotationXSet(Binding* self, void*, double value)
{
    Object* target = self->target;
    target->operations->set(target, value);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_rotationXSet

// @f4 0x1422623f0  Scaleform/gfx/as3/obj/display/as3_obj_display_displayobject.cpp:595
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_rotationYGet {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace Scaleform {
namespace GFx {

class DisplayObject
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual void unknown0a8();
    virtual void unknown0b0();
    virtual void unknown0b8();
    virtual void unknown0c0();
    virtual void unknown0c8();
    virtual void unknown0d0();
    virtual void unknown0d8();
    virtual void unknown0e0();
    virtual void unknown0e8();
    virtual void unknown0f0();
    virtual void unknown0f8();
    virtual void unknown100();
    virtual void unknown108();
    virtual void unknown110();
    virtual void unknown118();
    virtual void unknown120();
    virtual void unknown128();
    virtual double unknown130();
};

}
}

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Instances {
namespace fl_display {

class DisplayObject
{
    uint8_t unknown000[0x60];
    Scaleform::GFx::DisplayObject* pDispObj;
    uint8_t unknown068[0x8];

public:
    void rotationYGet(double& result);
};

}
}
}
}
}

void Scaleform::GFx::AS3::Instances::fl_display::DisplayObject::rotationYGet(double& result)
{
    result = pDispObj->unknown130();
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_rotationYGet

// @f4 0x142262410  Scaleform/gfx/as3/obj/display/as3_obj_display_displayobject.cpp:602
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_rotationYSet {
struct Object;
struct Operations
{
    void* preceding[37];
    void (*set)(Object*, double);
};
struct Object { Operations* operations; };
struct Binding { unsigned char unknown[0x60]; Object* target; };

void Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_rotationYSet(Binding* self, void*, double value)
{
    Object* target = self->target;
    target->operations->set(target, value);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_rotationYSet

// @f4 0x142262430  Scaleform/gfx/as3/obj/display/as3_obj_display_displayobject.cpp:611
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_rotationZGet {
struct DisplayObjectBase {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unkA0();
    virtual void unkA8();
    virtual void unkB0();
    virtual void unkB8();
    virtual void unkC0();
    virtual void unkC8();
    virtual void unkD0();
    virtual void unkD8();
    virtual void unkE0();
    virtual void unkE8();
    virtual void unkF0();
    virtual void unkF8();
    virtual void unk100();
    virtual void unk108();
    virtual double getValue();
};

struct Outer {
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
    uint64_t unk58;
    DisplayObjectBase* inner;
};

void Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_rotationZGet(Outer* self, double* result)
{
    DisplayObjectBase* inner = self->inner;
    *result = inner->getValue();
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_rotationZGet

// @f4 0x142262450  Scaleform/gfx/as3/obj/display/as3_obj_display_displayobject.cpp:618
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_rotationZSet {
struct Object;
struct Operations
{
    void* preceding[33];
    void (*set)(Object*, double);
};
struct Object { Operations* operations; };
struct Binding { unsigned char unknown[0x60]; Object* target; };

void Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_rotationZSet(Binding* self, void*, double value)
{
    Object* target = self->target;
    target->operations->set(target, value);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_rotationZSet

// @f4 0x142262470  Scaleform/gfx/as3/obj/display/as3_obj_display_loaderinfo.cpp:263
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_LoaderInfo_sameDomainGet {
namespace Scaleform {
namespace GFx {

// The player's user interface object: takes the messages for the ActionScript programmer.
class FlashUI
{
public:
    enum OutputMessageType { Output_Message, Output_Error, Output_Warning };

    virtual ~FlashUI();
    virtual void Output(OutputMessageType type, const char* message);
};

namespace AS3 {

class VM
{
public:
    uint64_t unk00, unk08, unk10, unk18;
    FlashUI* pUI;
};

// Type information of an ActionScript object.
class Traits
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    VM* pVM;
};

namespace Instances {
namespace fl_display {

class LoaderInfo
{
public:
    void sameDomainGet(bool& result);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method LoaderInfo::sameDomainGet() is not implemented"
void LoaderInfo::sameDomainGet(bool&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method LoaderInfo::sameDomainGet() is not implemented\n");
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_LoaderInfo_sameDomainGet

// @f4 0x1422624a0  Scaleform/gfx/as3/obj/display/as3_obj_display_displayobject.cpp:1112
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_scale9GridGet_AS3_Obj_Display_All {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_scale9GridGet_SPtr(void*, Object*);

void* Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_scale9GridGet_AS3_Obj_Display_All(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_scale9GridGet_SPtr(apArg1, apArg2);
    return apArg2;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_scale9GridGet_AS3_Obj_Display_All

// @f4 0x142262750  Scaleform/gfx/as3/obj/display/as3_obj_display_stage.cpp:393
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Stage_scaleModeGet {

struct CreatedObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t refCount;
};

struct MovieImpl {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual int unk78();
};

struct LinkedObject {
    uint64_t unk00;
    uint64_t unk08;
    MovieImpl* interface;
};

struct EObject {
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
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
    uint64_t unk200;
    void* factory;
};

struct Resource {
    uint64_t unk00;
    uint64_t unk08;
    EObject* loader;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2A0;
    uint64_t unk2A8;
    uint64_t unk2B0;
    uint64_t unk2B8;
    uint64_t unk2C0;
    uint64_t unk2C8;
    LinkedObject* linked;
};

struct Traits {
    uint64_t unk00;
    uint64_t _pRCC;
    uint64_t pNext;
    uint64_t pPrev;
    uint64_t unk20;
    uint64_t FirstOwnSlotNum;
    uint64_t Parent;
    uint64_t VArray_Data_Data;
    uint64_t VArray_Data_Size;
    uint64_t VArray_Data_Policy;
    uint64_t Set;
    uint64_t FirstOwnSlotInd;
    uint64_t FixedValueSlotNumber;
    uint64_t unk68;
    uint64_t Flags;
    uint64_t unk78;
    Resource* resource;
};

struct Stage {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    Traits* container;
    void scaleModeGet(void* target);
};

CreatedObject* Scaleform_GFx_ASStringManager_CreateConstStringNode(void* factory, const char* name, size_t length, int flags);
void Scaleform_GFx_ASString_Append(void* target, CreatedObject** object);
void Scaleform_GFx_ASStringNode_ReleaseNode(RefCounted*);

static inline void ReleaseIfUnused(CreatedObject* object)
{
    if (--object->refCount == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode((RefCounted*)object);
}

void Stage::scaleModeGet(void* result)
{
    int mode = container->resource->linked->interface->unk78();
    const char* name;
    switch (mode) {
    case 0:
        name = "noScale";
        break;
    case 2:
        name = "exactFit";
        break;
    case 3:
        name = "noBorder";
        break;
    default:
        name = "showAll";
        break;
    }

    void* factory = container->resource->loader->factory;
    size_t length = strlen(name);
    CreatedObject* created = Scaleform_GFx_ASStringManager_CreateConstStringNode(factory, name, length, 0);
    created->refCount++;
    Scaleform_GFx_ASString_Append(result, &created);
    ReleaseIfUnused(created);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Stage_scaleModeGet

// @f4 0x142262810  Scaleform/gfx/as3/obj/display/as3_obj_display_stage.cpp:409
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Stage_scaleModeSet {
struct Object;
struct Object2;
struct Stage;
struct Traits;
struct Object5;
struct Object6;
struct MovieImpl;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    int m18; // +0x18
};

struct Stage
{
    uint8_t pad0[0x28];
    Traits* m28; // +0x28
    void scaleModeSet(void* apArg2, Object* apArg3);
};

struct Traits
{
    uint8_t pad0[0x80];
    Object5* m80; // +0x80
};

struct Object5
{
    uint8_t pad0[0x2d0];
    Object6* m2d0; // +0x2d0
};

struct Object6
{
    uint8_t pad0[0x10];
    MovieImpl* m10; // +0x10
};

struct MovieImpl
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14(int);
};

int Scaleform_String_CompareNoCase_SF_String(void*, const char*);
void Scaleform_GFx_ASStringNode_ReleaseNode(void*);

void Stage::scaleModeSet(void* apArg2, Object* apArg3)
{
    Object2* value = apArg3->m0;
    ++apArg3->m0->m18;
    MovieImpl* value2 = m28->m80->m2d0->m10;
    int result = Scaleform_String_CompareNoCase_SF_String(value->m0, "noScale");
    int value9;
    if (result == 0)
    {
        value9 = 0;
    }
    else
    {
        int result2 = Scaleform_String_CompareNoCase_SF_String(value->m0, "exactFit");
        int value6;
        int value7;
        if (result2 == 0)
        {
            value6 = result2;
            value7 = result2 + 2;
        }
        else
        {
            int result3 = Scaleform_String_CompareNoCase_SF_String(value->m0, "noBorder");
            value6 = result3;
            value7 = (result3 == 0 ? 3 : 1);
        }
        value9 = value7;
    }
    if (value2 != 0)
    {
        value2->vf14(value9);
    }
    if (--value->m18 == 0)
    {
        Scaleform_GFx_ASStringNode_ReleaseNode(value);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Stage_scaleModeSet

// @f4 0x1422628b0  Scaleform/gfx/as3/obj/display/as3_obj_display_displayobject.cpp:670
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_scaleXGet {
namespace Scaleform
{
	namespace GFx
	{
		class DisplayObjectBase
		{
		public:
			virtual void Unk00();
			virtual void Unk01();
			virtual void Unk02();
			virtual void Unk03();
			virtual void Unk04();
			virtual void Unk05();
			virtual void Unk06();
			virtual void Unk07();
			virtual void Unk08();
			virtual void Unk09();
			virtual void Unk0A();
			virtual void Unk0B();
			virtual void Unk0C();
			virtual void Unk0D();
			virtual void Unk0E();
			virtual void Unk0F();
			virtual void Unk10();
			virtual void Unk11();
			virtual void Unk12();
			virtual void Unk13();
			virtual void Unk14();
			virtual void Unk15();
			virtual void Unk16();
			virtual void Unk17();
			virtual void Unk18();
			virtual void Unk19();
			virtual void Unk1A();
			virtual void Unk1B();
			virtual double GetXScale() const;  // E0
		};

		namespace AS3
		{
			namespace Instances
			{
				namespace fl_display
				{
					class DisplayObject
					{
					public:
						void scaleXGet(double& result);

						uint8_t unk00[0x60];
						DisplayObjectBase* pDispObj;  // 60
					};

					// src: PC_PDB_2019 0x1422628b0
					void DisplayObject::scaleXGet(double& result)
					{
						result = pDispObj->GetXScale() / 100.0;
					}
				}
			}
		}
	}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_scaleXGet

// @f4 0x1422628e0  Scaleform/gfx/as3/obj/display/as3_obj_display_displayobject.cpp:677
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_scaleXSet {
namespace Scaleform {
namespace GFx {

// The object on the stage that belongs to the ActionScript object.
class DisplayObjectBase
{
public:
    virtual void unkSlot00(); virtual void unkSlot01(); virtual void unkSlot02(); virtual void unkSlot03();
    virtual void unkSlot04(); virtual void unkSlot05(); virtual void unkSlot06(); virtual void unkSlot07();
    virtual void unkSlot08(); virtual void unkSlot09(); virtual void unkSlot0A(); virtual void unkSlot0B();
    virtual void unkSlot0C(); virtual void unkSlot0D(); virtual void unkSlot0E(); virtual void unkSlot0F();
    virtual void unkSlot10(); virtual void unkSlot11(); virtual void unkSlot12(); virtual void unkSlot13();
    virtual void unkSlot14(); virtual void unkSlot15(); virtual void unkSlot16(); virtual void unkSlot17();
    virtual void unkSlot18(); virtual void unkSlot19(); virtual void unkSlot1A();
    virtual void SetScaleX(double percent);
};

namespace AS3 {

class Value;

namespace Instances {
namespace fl_display {

class DisplayObject
{
public:
    void scaleXSet(const Value& result, double value);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58;
    DisplayObjectBase* pDispObj;
};

// src: STRING "scaleX" (property setter of the ActionScript class flash.display.DisplayObject)
void DisplayObject::scaleXSet(const Value&, double value)
{
    pDispObj->SetScaleX(value * 100.0);
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_scaleXSet

// @f4 0x142262900  Scaleform/gfx/as3/obj/display/as3_obj_display_displayobject.cpp:686
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_scaleYGet {
extern double real_4059000000000000;

class DisplayObjectBase
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual void unknown0a8();
    virtual void unknown0b0();
    virtual void unknown0b8();
    virtual void unknown0c0();
    virtual void unknown0c8();
    virtual void unknown0d0();
    virtual void unknown0d8();
    virtual void unknown0e0();
    virtual void unknown0e8();
    virtual double unknown0f0();
};

struct DisplayObject
{
    uint8_t unknown000[0x60];
    DisplayObjectBase* object;
    void scaleYGet(double& result);
};

void DisplayObject::scaleYGet(double& result)
{
    DisplayObjectBase* object = this->object;
    result = object->unknown0f0() / real_4059000000000000;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_scaleYGet

// @f4 0x142262930  Scaleform/gfx/as3/obj/display/as3_obj_display_displayobject.cpp:693
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_scaleYSet {
namespace Scaleform {
namespace GFx {

// The object on the stage that belongs to the ActionScript object.
class DisplayObjectBase
{
public:
    virtual void unkSlot00(); virtual void unkSlot01(); virtual void unkSlot02(); virtual void unkSlot03();
    virtual void unkSlot04(); virtual void unkSlot05(); virtual void unkSlot06(); virtual void unkSlot07();
    virtual void unkSlot08(); virtual void unkSlot09(); virtual void unkSlot0A(); virtual void unkSlot0B();
    virtual void unkSlot0C(); virtual void unkSlot0D(); virtual void unkSlot0E(); virtual void unkSlot0F();
    virtual void unkSlot10(); virtual void unkSlot11(); virtual void unkSlot12(); virtual void unkSlot13();
    virtual void unkSlot14(); virtual void unkSlot15(); virtual void unkSlot16(); virtual void unkSlot17();
    virtual void unkSlot18(); virtual void unkSlot19(); virtual void unkSlot1A(); virtual void unkSlot1B();
    virtual void unkSlot1C();
    virtual void SetScaleY(double percent);
};

namespace AS3 {

class Value;

namespace Instances {
namespace fl_display {

class DisplayObject
{
public:
    void scaleYSet(const Value& result, double value);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58;
    DisplayObjectBase* pDispObj;
};

// src: STRING "scaleY" (property setter of the ActionScript class flash.display.DisplayObject)
void DisplayObject::scaleYSet(const Value&, double value)
{
    pDispObj->SetScaleY(value * 100.0);
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_scaleYSet

// @f4 0x142262950  Scaleform/gfx/as3/obj/display/as3_obj_display_displayobject.cpp:702
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_scaleZGet {
extern double real_4059000000000000;

// Inner Scaleform display object; the getter is vtable slot 32 (byte 0x100).
class DisplayObjectBase {
public:
    virtual double v00();
    virtual double v01();
    virtual double v02();
    virtual double v03();
    virtual double v04();
    virtual double v05();
    virtual double v06();
    virtual double v07();
    virtual double v08();
    virtual double v09();
    virtual double v10();
    virtual double v11();
    virtual double v12();
    virtual double v13();
    virtual double v14();
    virtual double v15();
    virtual double v16();
    virtual double v17();
    virtual double v18();
    virtual double v19();
    virtual double v20();
    virtual double v21();
    virtual double v22();
    virtual double v23();
    virtual double v24();
    virtual double v25();
    virtual double v26();
    virtual double v27();
    virtual double v28();
    virtual double v29();
    virtual double v30();
    virtual double v31();
    virtual double v32();
};

struct DisplayObject {
    unsigned char pad00[0x60];   // +0x00 .. +0x5f
    DisplayObjectBase* m_pDispObj;  // +0x60
    void scaleZGet(double* result) const;
};

// src: PC_PDB_2019 0x142262950
void DisplayObject::scaleZGet(double* result) const
{
    *result = m_pDispObj->v32() / real_4059000000000000;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_scaleZGet

// @f4 0x142262980  Scaleform/gfx/as3/obj/display/as3_obj_display_displayobject.cpp:709
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_scaleZSet {
namespace Scaleform {
namespace GFx {

// The object on the stage that belongs to the ActionScript object.
class DisplayObjectBase
{
public:
    virtual void unkSlot00(); virtual void unkSlot01(); virtual void unkSlot02(); virtual void unkSlot03();
    virtual void unkSlot04(); virtual void unkSlot05(); virtual void unkSlot06(); virtual void unkSlot07();
    virtual void unkSlot08(); virtual void unkSlot09(); virtual void unkSlot0A(); virtual void unkSlot0B();
    virtual void unkSlot0C(); virtual void unkSlot0D(); virtual void unkSlot0E(); virtual void unkSlot0F();
    virtual void unkSlot10(); virtual void unkSlot11(); virtual void unkSlot12(); virtual void unkSlot13();
    virtual void unkSlot14(); virtual void unkSlot15(); virtual void unkSlot16(); virtual void unkSlot17();
    virtual void unkSlot18(); virtual void unkSlot19(); virtual void unkSlot1A(); virtual void unkSlot1B();
    virtual void unkSlot1C(); virtual void unkSlot1D(); virtual void unkSlot1E();
    virtual void SetScaleZ(double percent);
};

namespace AS3 {

class Value;

namespace Instances {
namespace fl_display {

class DisplayObject
{
public:
    void scaleZSet(const Value& result, double value);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58;
    DisplayObjectBase* pDispObj;
};

// src: STRING "scaleZ" (property setter of the ActionScript class flash.display.DisplayObject)
void DisplayObject::scaleZSet(const Value&, double value)
{
    pDispObj->SetScaleZ(value * 100.0);
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_scaleZSet

// @f4 0x1422629a0  Scaleform/gfx/as3/obj/display/as3_obj_display_movieclip.cpp:621
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_MovieClip_scenesGet_AS3_Obj_Display_All {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void Scaleform_GFx_AS3_Instances_fl_display_MovieClip_scenesGet_SPtr(void*, Object*);

void* Scaleform_GFx_AS3_Instances_fl_display_MovieClip_scenesGet_AS3_Obj_Display_All(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    Scaleform_GFx_AS3_Instances_fl_display_MovieClip_scenesGet_SPtr(apArg1, apArg2);
    return apArg2;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_MovieClip_scenesGet_AS3_Obj_Display_All

// @f4 0x142262ce0  Scaleform/gfx/as3/obj/display/as3_obj_display_displayobject.cpp:1118
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_scrollRectGet_AS3_Obj_Display_All {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_scrollRectGet_SPtr(void*, Object*);

void* Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_scrollRectGet_AS3_Obj_Display_All(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_scrollRectGet_SPtr(apArg1, apArg2);
    return apArg2;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_scrollRectGet_AS3_Obj_Display_All

// @f4 0x142262fb0  Scaleform/gfx/as3/obj/display/as3_obj_display_displayobjectcontainer.cpp:393
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_DisplayObjectContainer_setChildIndex {
namespace Scaleform { namespace GFx {

class ASStringNode
{
public:
    void ReleaseNode() throw();
    char pad[0x18];
    unsigned int RefCount;   // 0x18
};

class DisplayObjectBase
{
public:
    char pad00[0x60];
};

class DisplayObject : public DisplayObjectBase
{
};

class DisplayObjContainer : public DisplayObject
{
public:
    char pad60[0xd];                    // 0x60
    unsigned char AvmOffset;            // 0x6d
    char pad6e[0xe0 - 0x6e];
    int NumChildren;                    // 0xe0
};

namespace AS3 {

class VM
{
public:
    enum ErrorID { eRangeError = 2006, eNullError = 2007 };

    class Error
    {
    public:
        Error(ErrorID id, VM& vm) throw();
        ~Error() throw()
        {
            ASStringNode* node = Message;
            if (--node->RefCount == 0)
                node->ReleaseNode();
        }
        int ID;
        ASStringNode* Message;   // 0x08
    };

    void ThrowSecurityError(const Error& err) throw();
    void ThrowUninitializedError(const Error& err) throw();
};

class AvmDisplayObjBase
{
public:
    virtual void v0();
    char pad08[0x40];
};

class AvmInterface
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual AvmInterface* GetAvmObj();     // 0x28
};

class AvmDisplayObjContainer : public AvmDisplayObjBase, public AvmInterface
{
public:
    bool SetChildIndex(DisplayObjectBase* child, unsigned int index) throw();
};

class Value;

struct Traits_
{
    char pad00[0x80];
    VM* pVM;                // 0x80
};

namespace Instances { namespace fl_display {

class DisplayObject
{
public:
    char pad00[0x60];
    GFx::DisplayObject* pDispObj;   // 0x60
};

class DisplayObjectContainer
{
public:
    void setChildIndex(const Value& result, DisplayObject* child, long index);

    char pad00[0x28];
    Traits_* pTraits;                   // 0x28
    char pad30[0x30];
    GFx::DisplayObjContainer* pDispObj; // 0x60
};

// src: PC_PDB_2019 0x142262fb0
void DisplayObjectContainer::setChildIndex(const Value& result, DisplayObject* child, long index)
{
    if (!child)
    {
        VM& vm = *pTraits->pVM;
        vm.ThrowUninitializedError(VM::Error(VM::eNullError, vm));
    }
    else
    {
        GFx::DisplayObjContainer* container = pDispObj;
        if (index < 0 || index >= container->NumChildren)
        {
            VM& vm = *pTraits->pVM;
            vm.ThrowSecurityError(VM::Error(VM::eRangeError, vm));
        }
        else if (child->pDispObj)
        {
            AvmInterface* iface = reinterpret_cast<AvmInterface*>(reinterpret_cast<char*>(container) + (size_t)container->AvmOffset * 4)->GetAvmObj();
            AvmDisplayObjContainer* avm = static_cast<AvmDisplayObjContainer*>(iface);
            avm->SetChildIndex(child->pDispObj, index);
        }
    }
}

}}

} } }
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_DisplayObjectContainer_setChildIndex

// @f4 0x1422630a0  Scaleform/gfx/as3/obj/display/as3_obj_display_stage.cpp:601
// Same code as 0x14019c020 (matched). Original name unknown.
void Scaleform_GFx_AS3_Instances_fl_display_DisplayObjectContainer_setChildIndex();

void Scaleform_GFx_AS3_Instances_fl_display_Stage_setChildIndex(void)
{
    Scaleform_GFx_AS3_Instances_fl_display_DisplayObjectContainer_setChildIndex();
    return;
}

// @f4 0x1422630b0  Scaleform/gfx/as3/obj/display/as3_obj_display_stage.cpp:607
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Stage_setOrientation {
namespace Scaleform { namespace GFx { class ASString; namespace AS3 {
class Stage { public: void SetOrientation(const ASString&); };
}}}
struct StageBinding { unsigned char unknown[0x60]; Scaleform::GFx::AS3::Stage* stage; };

void Scaleform_GFx_AS3_Instances_fl_display_Stage_setOrientation(StageBinding* self, void*, const Scaleform::GFx::ASString& newOrientation)
{
    self->stage->SetOrientation(newOrientation);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Stage_setOrientation

// @f4 0x1422630c0  Scaleform/gfx/as3/obj/display/as3_obj_display_bitmapdata.cpp:977
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_BitmapData_setPixel32 {
struct RefCounted {
    uint8_t unk00[0x18];
    uint32_t refCount;
};

struct Temp {
    uint64_t unk00;
    RefCounted* object;
    uint64_t unk10;
};

struct Traits {
    uint8_t unk00[0x80];
    void* creator;
};

struct BitmapData {
    uint8_t unk00[0x28];
    Traits* pTraits;
    void setPixel32(void* context, long first, long second, unsigned long value);
};

struct DrawableImage {
    uint64_t unk00;
};

extern DrawableImage* Scaleform_GFx_AS3_Instances_fl_display_BitmapData_getDrawableImageFromBitmapData(BitmapData* container, void* context);
extern void Scaleform_Render_DrawableImage_SetPixel32(DrawableImage* found, uint32_t first, uint32_t second, uint32_t* value);
extern void* Scaleform_GFx_AS3_VM_Error_ctor(Temp* temp, uint32_t code, void* creator);
extern void Scaleform_GFx_AS3_VM_ThrowArgumentError(void* creator, void* result);
extern void Scaleform_GFx_ASStringNode_ReleaseNode(RefCounted* object);

// src: PC_PDB_2019 0x1422630c0
void BitmapData::setPixel32(void* context, long x, long y, unsigned long color)
{
    DrawableImage* found = Scaleform_GFx_AS3_Instances_fl_display_BitmapData_getDrawableImageFromBitmapData(this, this);
    if (found == 0) {
        void* creator = pTraits->creator;
        Temp temp;
        void* result = Scaleform_GFx_AS3_VM_Error_ctor(&temp, 0x7df, creator);
        Scaleform_GFx_AS3_VM_ThrowArgumentError(creator, result);
        RefCounted* object = temp.object;
        if (--object->refCount == 0)
            Scaleform_GFx_ASStringNode_ReleaseNode(object);
        return;
    }
    uint32_t localValue = color;
    Scaleform_Render_DrawableImage_SetPixel32(found, x, y, &localValue);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_BitmapData_setPixel32

// @f4 0x142263490  Scaleform/gfx/as3/obj/display/as3_obj_display_loaderinfo.cpp:339
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_LoaderInfo_sharedEventsGet_AS3_Obj_Display_All {
namespace Scaleform { namespace GFx { namespace AS3 {

// Where the VM reports messages; Output is the second virtual function.
class FlashUI {
public:
    enum OutputMessageType { Output_Message, Output_Error, Output_Warning, Output_Action };

    virtual ~FlashUI();
    virtual void Output(OutputMessageType type, const char* msg);
};

class VM {
public:
    FlashUI& GetUI() const { return *UI; }

    uint8_t unk00[0x20];
    FlashUI* UI;   // 20
};

class Traits {
public:
    VM& GetVM() const { return *pVM; }

    uint8_t unk00[0x80];
    VM* pVM;   // 80
};

// A strong reference to a collected object.
template <class T>
class SPtr {
public:
    SPtr() : pObject(0) {}

    T* pObject;
};

namespace Instances {

namespace fl {
class Object {
public:
    VM& GetVM() const { return pTraits->GetVM(); }

    uint8_t unk00[0x28];
    Traits* pTraits;   // 28
};
}

namespace fl_events {
class EventDispatcher : public fl::Object {
public:
    uint8_t unk30[0x28];
};
}

namespace fl_display {

class DisplayObject;
class Loader;

// src: PC_PDB_2019
class LoaderInfo : public fl_events::EventDispatcher {
public:
    SPtr<fl_events::EventDispatcher> sharedEventsGet();

    unsigned long BytesLoaded;   // 58
    unsigned long BytesTotal;    // 5C
    void* Content;               // 60
    void* pLoader;               // 68
    void* AppDomain;             // 70
};

} }   // namespace Instances::fl_display

} } }   // namespace Scaleform::GFx::AS3

extern const char str_The_method_LoaderInfo_sharedEventsGet_is[];   // the "not implemented" warning for this getter

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_display {

// src: PC_PDB_2019 0x142263490
SPtr<fl_events::EventDispatcher> LoaderInfo::sharedEventsGet()
{
    SPtr<fl_events::EventDispatcher> result;
    GetVM().GetUI().Output(FlashUI::Output_Warning, str_The_method_LoaderInfo_sharedEventsGet_is);
    return result;
}

} } } } }
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_LoaderInfo_sharedEventsGet_AS3_Obj_Display_All

// @f4 0x1422634d0  Scaleform/gfx/as3/obj/display/as3_obj_display_loaderinfo.cpp:270
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_LoaderInfo_sharedEventsGet_SPtr {
namespace Scaleform {
namespace GFx {

// The player's user interface object: takes the messages for the ActionScript programmer.
class FlashUI
{
public:
    enum OutputMessageType { Output_Message, Output_Error, Output_Warning };

    virtual ~FlashUI();
    virtual void Output(OutputMessageType type, const char* message);
};

namespace AS3 {

template <class T> class SPtr;

class VM
{
public:
    uint64_t unk00, unk08, unk10, unk18;
    FlashUI* pUI;
};

// Type information of an ActionScript object.
class Traits
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    VM* pVM;
};

namespace Instances {
namespace fl_events { class EventDispatcher; }
namespace fl_display {

class LoaderInfo
{
public:
    void sharedEventsGet(SPtr<fl_events::EventDispatcher>& result);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method LoaderInfo::sharedEventsGet() is not implemented"
void LoaderInfo::sharedEventsGet(SPtr<fl_events::EventDispatcher>&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method LoaderInfo::sharedEventsGet() is not implemented\n");
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_LoaderInfo_sharedEventsGet_SPtr

// @f4 0x142263500  Scaleform/gfx/as3/obj/display/as3_obj_display_stage.cpp:432
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Stage_showDefaultContextMenuGet {
namespace Scaleform {
namespace GFx {

// The player's user interface object: takes the messages for the ActionScript programmer.
class FlashUI
{
public:
    enum OutputMessageType { Output_Message, Output_Error, Output_Warning };

    virtual ~FlashUI();
    virtual void Output(OutputMessageType type, const char* message);
};

namespace AS3 {

class VM
{
public:
    uint64_t unk00, unk08, unk10, unk18;
    FlashUI* pUI;
};

// Type information of an ActionScript object.
class Traits
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    VM* pVM;
};

namespace Instances {
namespace fl_display {

class Stage
{
public:
    void showDefaultContextMenuGet(bool& result);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method Stage::showDefaultContextMenuGet() is not implemented"
void Stage::showDefaultContextMenuGet(bool&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method Stage::showDefaultContextMenuGet() is not implemented\n");
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Stage_showDefaultContextMenuGet

// @f4 0x142263530  Scaleform/gfx/as3/obj/display/as3_obj_display_stage.cpp:439
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Stage_showDefaultContextMenuSet {
namespace Scaleform {
namespace GFx {

// The player's user interface object: takes the messages for the ActionScript programmer.
class FlashUI
{
public:
    enum OutputMessageType { Output_Message, Output_Error, Output_Warning };

    virtual ~FlashUI();
    virtual void Output(OutputMessageType type, const char* message);
};

namespace AS3 {

class Value;

class VM
{
public:
    uint64_t unk00, unk08, unk10, unk18;
    FlashUI* pUI;
};

// Type information of an ActionScript object.
class Traits
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    VM* pVM;
};

namespace Instances {
namespace fl_display {

class Stage
{
public:
    void showDefaultContextMenuSet(const Value& result, bool value);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method Stage::showDefaultContextMenuSet() is not implemented"
void Stage::showDefaultContextMenuSet(const Value&, bool)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method Stage::showDefaultContextMenuSet() is not implemented\n");
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Stage_showDefaultContextMenuSet

// @f4 0x142263560  Scaleform/gfx/as3/obj/display/as3_obj_display_bitmap.cpp:104
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Bitmap_smoothingGet {
struct Bitmap
{
    unsigned char unknown[0x7c];
    unsigned char Smoothing;
    void smoothingGet(unsigned char* result) const;
};

void Bitmap::smoothingGet(unsigned char* result) const
{
    *result = Smoothing;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Bitmap_smoothingGet

// @f4 0x142263570  Scaleform/gfx/as3/obj/display/as3_obj_display_bitmap.cpp:111
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Bitmap_smoothingSet {
namespace Scaleform { namespace Render { class TreeNode; } namespace GFx { namespace AS3 {
class AvmBitmap { public: Render::TreeNode* RecreateRenderNode() const; };
}}}
struct BitmapBinding { unsigned char unknown[0x60]; Scaleform::GFx::AS3::AvmBitmap* bitmap; unsigned char gap[0x14]; bool enabled; };

void Scaleform_GFx_AS3_Instances_fl_display_Bitmap_smoothingSet(BitmapBinding* self, void*, bool value)
{
    self->enabled = value;
    if (self->bitmap)
        self->bitmap->RecreateRenderNode();
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Bitmap_smoothingSet

// @f4 0x142263590  Scaleform/gfx/as3/obj/display/as3_obj_display_simplebutton.cpp:223
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_SimpleButton_soundTransformGet_AS3_Obj_Display_All {
namespace Scaleform { namespace GFx { namespace AS3 {

namespace Instances { namespace fl_media { class SoundTransform; } }

struct StringConst { char d[8]; };
extern StringConst str_The_method_SimpleButton_soundTransformGe;

class ErrorHandler {
public:
    virtual void v0();
    virtual void ThrowError(int code, const StringConst* msg);   // src: reasoned
};

struct ErrorOwner {
    char pad[0x20];
    ErrorHandler* handler;
};

struct VMData {
    char pad[0x80];
    ErrorOwner* owner;
};

template <class T>
class SPtr {
public:
    T* pObject;
};

namespace Instances { namespace fl_display {

class SimpleButton {
public:
    SPtr<fl_media::SoundTransform> soundTransformGet();

    char pad[0x28];
    VMData* vm;
};

// src: PDB
SPtr<fl_media::SoundTransform> SimpleButton::soundTransformGet()
{
    SPtr<fl_media::SoundTransform> result;
    result.pObject = 0;
    vm->owner->handler->ThrowError(2, &str_The_method_SimpleButton_soundTransformGe);
    return result;
}

}}

}}}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_SimpleButton_soundTransformGet_AS3_Obj_Display_All

// @f4 0x1422635d0  Scaleform/gfx/as3/obj/display/as3_obj_display_simplebutton.cpp:140
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_SimpleButton_soundTransformGet_SPtr {
namespace Scaleform {
namespace GFx {

// The player's user interface object: takes the messages for the ActionScript programmer.
class FlashUI
{
public:
    enum OutputMessageType { Output_Message, Output_Error, Output_Warning };

    virtual ~FlashUI();
    virtual void Output(OutputMessageType type, const char* message);
};

namespace AS3 {

template <class T> class SPtr;

class VM
{
public:
    uint64_t unk00, unk08, unk10, unk18;
    FlashUI* pUI;
};

// Type information of an ActionScript object.
class Traits
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    VM* pVM;
};

namespace Instances {
namespace fl_media { class SoundTransform; }
namespace fl_display {

class SimpleButton
{
public:
    void soundTransformGet(SPtr<fl_media::SoundTransform>& result);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method SimpleButton::soundTransformGet() is not implemented"
void SimpleButton::soundTransformGet(SPtr<fl_media::SoundTransform>&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method SimpleButton::soundTransformGet() is not implemented\n");
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_SimpleButton_soundTransformGet_SPtr

// @f4 0x142263600  Scaleform/gfx/as3/obj/display/as3_obj_display_sprite.cpp:328
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Sprite_soundTransformGet_AS3_Obj_Display_All {
namespace Scaleform { namespace GFx { namespace AS3 {

namespace Instances { namespace fl_media { class SoundTransform; } }

struct StringConst { char d[8]; };
extern StringConst str_The_method_Sprite_soundTransformGet_is_n;

class ErrorHandler {
public:
    virtual void v0();
    virtual void ThrowError(int code, const StringConst* msg);   // src: reasoned
};

struct ErrorOwner {
    char pad[0x20];
    ErrorHandler* handler;
};

struct VMData {
    char pad[0x80];
    ErrorOwner* owner;
};

template <class T>
class SPtr {
public:
    T* pObject;
};

namespace Instances { namespace fl_display {

class Sprite {
public:
    SPtr<fl_media::SoundTransform> soundTransformGet();

    char pad[0x28];
    VMData* vm;
};

// src: PDB
SPtr<fl_media::SoundTransform> Sprite::soundTransformGet()
{
    SPtr<fl_media::SoundTransform> result;
    result.pObject = 0;
    vm->owner->handler->ThrowError(2, &str_The_method_Sprite_soundTransformGet_is_n);
    return result;
}

}}

}}}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Sprite_soundTransformGet_AS3_Obj_Display_All

// @f4 0x142263640  Scaleform/gfx/as3/obj/display/as3_obj_display_sprite.cpp:180
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Sprite_soundTransformGet_SPtr {
namespace Scaleform {
namespace GFx {

// The player's user interface object: takes the messages for the ActionScript programmer.
class FlashUI
{
public:
    enum OutputMessageType { Output_Message, Output_Error, Output_Warning };

    virtual ~FlashUI();
    virtual void Output(OutputMessageType type, const char* message);
};

namespace AS3 {

template <class T> class SPtr;

class VM
{
public:
    uint64_t unk00, unk08, unk10, unk18;
    FlashUI* pUI;
};

// Type information of an ActionScript object.
class Traits
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    VM* pVM;
};

namespace Instances {
namespace fl_media { class SoundTransform; }
namespace fl_display {

class Sprite
{
public:
    void soundTransformGet(SPtr<fl_media::SoundTransform>& result);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method Sprite::soundTransformGet() is not implemented"
void Sprite::soundTransformGet(SPtr<fl_media::SoundTransform>&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method Sprite::soundTransformGet() is not implemented\n");
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Sprite_soundTransformGet_SPtr

// @f4 0x142263670  Scaleform/gfx/as3/obj/display/as3_obj_display_simplebutton.cpp:147
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_SimpleButton_soundTransformSet {
namespace Scaleform {
namespace GFx {

// The player's user interface object: takes the messages for the ActionScript programmer.
class FlashUI
{
public:
    enum OutputMessageType { Output_Message, Output_Error, Output_Warning };

    virtual ~FlashUI();
    virtual void Output(OutputMessageType type, const char* message);
};

namespace AS3 {

class Value;

class VM
{
public:
    uint64_t unk00, unk08, unk10, unk18;
    FlashUI* pUI;
};

// Type information of an ActionScript object.
class Traits
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    VM* pVM;
};

namespace Instances {
namespace fl_media { class SoundTransform; }
namespace fl_display {

class SimpleButton
{
public:
    void soundTransformSet(const Value& result, fl_media::SoundTransform* value);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method SimpleButton::soundTransformSet() is not implemented"
void SimpleButton::soundTransformSet(const Value&, fl_media::SoundTransform*)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method SimpleButton::soundTransformSet() is not implemented\n");
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_SimpleButton_soundTransformSet

// @f4 0x1422636a0  Scaleform/gfx/as3/obj/display/as3_obj_display_sprite.cpp:187
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Sprite_soundTransformSet {
namespace Scaleform {
namespace GFx {

// The player's user interface object: takes the messages for the ActionScript programmer.
class FlashUI
{
public:
    enum OutputMessageType { Output_Message, Output_Error, Output_Warning };

    virtual ~FlashUI();
    virtual void Output(OutputMessageType type, const char* message);
};

namespace AS3 {

class Value;

class VM
{
public:
    uint64_t unk00, unk08, unk10, unk18;
    FlashUI* pUI;
};

// Type information of an ActionScript object.
class Traits
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    VM* pVM;
};

namespace Instances {
namespace fl_media { class SoundTransform; }
namespace fl_display {

class Sprite
{
public:
    void soundTransformSet(const Value& result, fl_media::SoundTransform* value);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method Sprite::soundTransformSet() is not implemented"
void Sprite::soundTransformSet(const Value&, fl_media::SoundTransform*)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method Sprite::soundTransformSet() is not implemented\n");
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Sprite_soundTransformSet

// @f4 0x1422636d0  Scaleform/gfx/as3/obj/display/as3_obj_display_stage.cpp:446
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Stage_stageFocusRectGet {
struct Stage;
struct InteractiveObject;
struct Object3;

struct Stage
{
    uint8_t pad0[0x60];
    InteractiveObject* m60; // +0x60
    void stageFocusRectGet(Object3* apArg2);
};

struct InteractiveObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void vf75();
    virtual void vf76();
    virtual void vf77();
    virtual void vf78();
    virtual void vf79();
    virtual void vf80();
    virtual void vf81();
    virtual void vf82();
    virtual void vf83();
    virtual void vf84();
    virtual void vf85();
    virtual void vf86();
    virtual void vf87();
    virtual unsigned char vf88(void*);
};

struct Object3
{
    unsigned char m0; // +0x0
};


void Stage::stageFocusRectGet(Object3* result)
{
    result->m0 = m60->vf88(result);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Stage_stageFocusRectGet

// @f4 0x1422636f0  Scaleform/gfx/as3/obj/display/as3_obj_display_stage.cpp:454
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Stage_stageFocusRectSet {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

struct Stage;
struct Object2;

struct Stage
{
    uint8_t pad0[0x60];
    Object2* m60; // +0x60
    void* stageFocusRectSet(void* apArg2, bool apArg3);
};

struct Object2
{
    uint8_t pad0[0xb8];
    int mb8; // +0xb8
};


void* Stage::stageFocusRectSet(void* result, bool apArg3)
{
    if (apArg3 != 0)
    {
        void* value = m60;
        m60->mb8 |= 0x180;
        return value;
    }
    Object2* value2 = m60;
    m60->mb8 &= -0x81;
    value2->mb8 |= 0x100;
    return value2;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Stage_stageFocusRectSet

// @f4 0x142263720  Scaleform/gfx/as3/obj/display/as3_obj_display_displayobject.cpp:1124
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_stageGet_AS3_Obj_Display_All {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_stageGet_SPtr(void*, Object*);

void* Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_stageGet_AS3_Obj_Display_All(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_stageGet_SPtr(apArg1, apArg2);
    return apArg2;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_stageGet_AS3_Obj_Display_All

// @f4 0x142263740  Scaleform/gfx/as3/obj/display/as3_obj_display_displayobject.cpp:757
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_stageGet_SPtr {
// src: PC_PDB_2019 0x142263740 (function name, parameter name)
// src: PDB 1.10.155 (class, struct, union, enumeration, member, method and enumerator names, layouts and template arguments of the stand-in types)
namespace Scaleform
{
    // src: PDB 1.10.155 (class and its first slots)
    class MemoryHeap
    {
    public:
        virtual ~MemoryHeap();
        virtual void CreateArena(size_t, void*) = 0;
        virtual void DestroyArena(size_t) = 0;
        virtual bool ArenaIsEmpty(size_t) = 0;
        virtual MemoryHeap* CreateHeap(const char*, const void*) = 0;
        virtual void SetLimitHandler(void*) = 0;
        virtual void SetLimit(size_t) = 0;
        virtual void AddRef() = 0;
        virtual void Release() = 0;
        virtual void* Alloc(size_t, const void*) = 0;
        virtual void* Alloc(size_t, size_t, const void*) = 0;
        virtual void* Realloc(void*, size_t) = 0;
        virtual void Free(void*) = 0;
    };

    extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap (src: PDB 1.10.155)

    // src: PDB 1.10.155 (Free)
    class Memory
    {
    public:
        static void Free(void* memory) { Scaleform_Memory_pGlobalHeap->Free(memory); }
    };

    // src: PDB 1.10.155 (class template and its delete operator)
    template <int Tag>
    class NewOverrideBase
    {
    public:
        static void operator delete(void* ptr) { Memory::Free(ptr); }
    };

    namespace GFx
    {
        class ASStringManager;

        // src: PDB 1.10.155 (struct, members, AddRef, Release, ReleaseNode)
        struct ASStringNode
        {
            void AddRef() { ++RefCount; }
            void Release()
            {
                if (--RefCount == 0)
                {
                    ReleaseNode();
                }
            }
            void ReleaseNode();

            const char* pData;
            ASStringManager* pManager;
            ASStringNode* pLower;
            unsigned long RefCount;
            unsigned long HashFlags;
            unsigned int Size;
        };

        // src: PDB 1.10.155 (struct, member pNode)
        struct ASStringNodeHolder
        {
            ASStringNodeHolder(ASStringNode* node = 0) : pNode(node) {}

            ASStringNode* pNode;
        };

        // src: PDB 1.10.155 (class, base, GetNode)
        class ASConstString : protected ASStringNodeHolder
        {
        public:
            explicit ASConstString(ASStringNode* node) : ASStringNodeHolder(node) {}

            ASStringNode* GetNode() const { return pNode; }
        };

        // src: PDB 1.10.155 (class, base, the constructor from a node and from another string, the destructor)
        class ASString : public ASConstString
        {
        public:
            explicit ASString(ASStringNode* node) : ASConstString(node) { pNode->AddRef(); }
            ASString(const ASString& other) : ASConstString(other.pNode) { pNode->AddRef(); }
            ~ASString() { pNode->Release(); }
        };

        class AvmInteractiveObjBase;
        class AvmSpriteBase;
        class AvmButtonBase;
        class AvmTextFieldBase;

        // src: PDB 1.10.155 (class, the destructor and the To... slots)
        class AvmDisplayObjContainerBase
        {
        public:
            virtual ~AvmDisplayObjContainerBase();
        };

        // src: PDB 1.10.155 (class, the destructor and the first five slots)
        class AvmDisplayObjBase
        {
        public:
            virtual ~AvmDisplayObjBase();
            virtual AvmInteractiveObjBase* ToAvmInteractiveObjBase() = 0;
            virtual AvmSpriteBase* ToAvmSpriteBase() = 0;
            virtual AvmButtonBase* ToAvmButttonBase() = 0;
            virtual AvmTextFieldBase* ToAvmTextFieldBase() = 0;
            virtual AvmDisplayObjContainerBase* ToAvmDispContainerBase() = 0;
        };

        // src: PDB 1.10.155 (class, member AvmObjOffset, GetAvmObjImpl): the Avm part of a display object lies that many
        // 4-byte units from its start; the members before it are one gap
        class DisplayObject
        {
        public:
            AvmDisplayObjBase* GetAvmObjImpl()
            {
                return reinterpret_cast<AvmDisplayObjBase*>(reinterpret_cast<unsigned int*>(this) + AvmObjOffset);
            }

        private:
            unsigned char unknown000[0x6d];
            unsigned char AvmObjOffset;
        };

        // src: PDB 1.10.155 (classes, bases)
        class InteractiveObject : public DisplayObject
        {
        };

        class DisplayObjContainer : public InteractiveObject
        {
        };

        // src: PDB 1.10.155 (class template, member pObject, the conversion to a pointer)
        template <class T>
        class Ptr
        {
        public:
            operator T*() const { return pObject; }

            T* pObject;
        };

        namespace AS3
        {
            class Object;
            class Traits;
            class VM;

            template <int Id>
            class RefCountCollector;

            // src: PDB 1.10.155 (class template, base, member RefCount, the first three virtual slots, Increment,
            // Decrement, SetState, IsRefCntZero, AddRef, Release, ReleaseInternal, the States enumerators); the reference
            // count is the low 22 bits, the state bits are 28 to 30 and the to-be-finalized flag is 0x400000 (literals,
            // the PDB lacks the enumerators); the collector links before it are one gap
            template <int Id>
            class RefCountBaseGC : public NewOverrideBase<Id>
            {
            public:
                enum States
                {
                    State_InUse = 0,
                    State_InCycle = 1,
                    State_Garbage = 2,
                    State_Root = 3,
                    State_Removed = 4,
                    State_TempInUse = 5
                };

                virtual void ForEachChild_GC(RefCountCollector<Id>*, void (*)(RefCountCollector<Id>*, const RefCountBaseGC<Id>**)) const = 0;
                virtual ~RefCountBaseGC();
                virtual void Finalize_GC();

                void AddRef() const
                {
                    Increment();
                    SetState(State_InUse);
                    RefCount &= ~0x400000u;
                }

                void Release() const
                {
                    if (IsRefCntZero())
                        return;

                    Decrement();
                    ReleaseInternal();
                }

            private:
                bool IsRefCntZero() const { return (RefCount & 0x3fffffu) == 0; }
                void Increment() const { ++RefCount; }
                void Decrement() const { --RefCount; }
                void SetState(States state) const { RefCount = (RefCount & ~(7u << 28)) | ((static_cast<unsigned long>(state) & 7u) << 28); }
                void ReleaseInternal() const;

                unsigned char unknown008[0x18];
                mutable unsigned long RefCount;
            };

            // src: PDB 1.10.155 (class, base)
            class GASRefCountBase : public RefCountBaseGC<328>
            {
            };

            // src: PDB 1.10.155 (class template, member pObject, the constructor from a pointer, the destructor, SetPtr,
            // the assignment from a pointer, GetPtr, the conversion to a pointer, AddRef, Release); a pointer with its
            // low bit set holds no reference
            template <class T>
            class SPtr
            {
            public:
                SPtr(T* v = 0) : pObject(v) { AddRef(); }
                ~SPtr() { Release(); }

                SPtr& SetPtr(T* object)
                {
                    if (object != pObject)
                    {
                        if (object)
                            object->AddRef();
                        Release();

                        pObject = object;
                    }
                    return *this;
                }

                SPtr& operator=(T* object) { return SetPtr(object); }

                T* GetPtr() const { return pObject; }
                operator T*() const { return pObject; }

            private:
                void AddRef() const
                {
                    if (pObject)
                        pObject->AddRef();
                }

                void Release()
                {
                    if (pObject)
                    {
                        if (reinterpret_cast<unsigned __int64>(pObject) & 1)
                            pObject = reinterpret_cast<T*>(reinterpret_cast<unsigned __int64>(pObject) - 1);
                        else
                            pObject->Release();
                    }
                }

            public:
                T* pObject;
            };

            // src: PDB 1.10.155 (class, base): the stage display object
            class Stage : public DisplayObjContainer
            {
            };

            // src: PDB 1.10.155 (class, base)
            class Object : public GASRefCountBase
            {
            public:
                unsigned char unknown028[0x8];
            };

            namespace Instances
            {
                namespace fl
                {
                    // src: PDB 1.10.155 (class, base)
                    class Object : public AS3::Object
                    {
                    public:
                        unsigned char unknown030[0x10];
                    };
                }

                namespace fl_events
                {
                    // src: PDB 1.10.155 (class, base, a gap for VMRef and pImpl)
                    class EventDispatcher : public fl::Object
                    {
                    private:
                        unsigned char unknown040[0x18];
                    };
                }

                namespace fl_display
                {
                    class Stage;

                    // src: PDB 1.10.155 (class, base, members pDispObj, stageGet)
                    class DisplayObject : public fl_events::EventDispatcher
                    {
                    public:
                        void stageGet(SPtr<Stage>& result);

                    private:
                        unsigned char unknown058[0x8];
                        Ptr<GFx::DisplayObject> pDispObj;
                        unsigned char unknown068[0x8];
                    };

                    // src: PDB 1.10.155 (class, base)
                    class Stage : public DisplayObject
                    {
                    };
                }
            }

            // src: PDB 1.10.155 (class, base, members pAS3CollectiblePtr and pAS3RawPtr, the virtual slots up to
            // CreateASInstance, IsStageAccessible, GetStage (called as GetStage), GetAS3Obj); a pointer with its
            // low bit set is read without it
            class AvmDisplayObj : public AvmDisplayObjBase
            {
            public:
                virtual ~AvmDisplayObj();
                virtual AvmInteractiveObjBase* ToAvmInteractiveObjBase();
                virtual AvmSpriteBase* ToAvmSpriteBase();
                virtual AvmButtonBase* ToAvmButttonBase();
                virtual AvmTextFieldBase* ToAvmTextFieldBase();
                virtual AvmDisplayObjContainerBase* ToAvmDispContainerBase();
                virtual const char* GetAbsolutePath(void*) const;
                virtual bool HasEventHandler(const void*) const;
                virtual bool OnEvent(const void*);
                virtual void OnEventLoad();
                virtual void OnEventUnload();
                virtual bool OnUnloading(bool);
                virtual void Bind(DisplayObject*);
                virtual void OnRemoved(bool);
                virtual unsigned int CreateASInstance(bool execute);

                bool IsStageAccessible() const;
                Stage* GetStage();

                Instances::fl_display::DisplayObject* GetAS3Obj() const
                {
                    union
                    {
                        unsigned __int64 v;
                        Instances::fl_display::DisplayObject* p;
                    } u;
                    u.p = pAS3RawPtr ? pAS3RawPtr : pAS3CollectiblePtr.GetPtr();
                    if (u.v & 1)
                        u.v -= 1;
                    return u.p;
                }

                SPtr<Instances::fl_display::DisplayObject> pAS3CollectiblePtr;
                Instances::fl_display::DisplayObject* pAS3RawPtr;
                DisplayObject* pDispObj;
                const char* pClassName;
                void* AppDomain;
                unsigned char Flags;
            };

            // src: PDB 1.10.155 (classes, bases and sizes)
            class AvmInteractiveObj : public AvmDisplayObj
            {
            private:
                unsigned char unknown038[0x10];
            };

            class AvmDisplayObjContainer : public AvmInteractiveObj, public AvmDisplayObjContainerBase
            {
            };

            // an Avm part of a display object, or nothing for no display object
            inline AvmDisplayObj* ToAvmDisplayObj(DisplayObject* po)
            {
                if (!po)
                    return 0;
                return static_cast<AvmDisplayObj*>(po->GetAvmObjImpl());
            }

            inline AvmDisplayObjContainer* ToAvmDisplayObjContainer(DisplayObjContainer* po)
            {
                if (!po)
                    return 0;
                return static_cast<AvmDisplayObjContainer*>(po->GetAvmObjImpl()->ToAvmDispContainerBase());
            }

            namespace Instances
            {
                namespace fl_display
                {
                    // written after the Scaleform GFx 4.3 source: the stage is handed out only when this display object
                    // can reach it; its ActionScript instance is made first
                    void DisplayObject::stageGet(SPtr<Stage>& result)
                    {
                        if (ToAvmDisplayObj(pDispObj)->IsStageAccessible())
                        {
                            AvmDisplayObjContainer* pcontObj = ToAvmDisplayObjContainer(ToAvmDisplayObj(pDispObj)->GetStage());

                            pcontObj->CreateASInstance(true);
                            result = static_cast<Stage*>(pcontObj->GetAS3Obj());
                        }
                        else
                        {
                            result = 0;
                        }
                    }
                }
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_stageGet_SPtr

// @f4 0x1422638a0  Scaleform/gfx/as3/obj/display/as3_obj_display_stage.cpp:469
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Stage_stageHeightSet {
namespace Scaleform {
typedef long SInt32;
namespace GFx {

// The player's user interface object: takes the messages for the ActionScript programmer.
class FlashUI
{
public:
    enum OutputMessageType { Output_Message, Output_Error, Output_Warning };

    virtual ~FlashUI();
    virtual void Output(OutputMessageType type, const char* message);
};

namespace AS3 {

class Value;

class VM
{
public:
    uint64_t unk00, unk08, unk10, unk18;
    FlashUI* pUI;
};

// Type information of an ActionScript object.
class Traits
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    VM* pVM;
};

namespace Instances {
namespace fl_display {

class Stage
{
public:
    void stageHeightSet(const Value& result, SInt32 value);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method Stage::stageHeightSet() is not implemented"
void Stage::stageHeightSet(const Value&, SInt32)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method Stage::stageHeightSet() is not implemented\n");
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Stage_stageHeightSet

// @f4 0x142263930  Scaleform/gfx/as3/obj/display/as3_obj_display_stage.cpp:483
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Stage_stageWidthSet {
namespace Scaleform {
typedef long SInt32;
namespace GFx {

// The player's user interface object: takes the messages for the ActionScript programmer.
class FlashUI
{
public:
    enum OutputMessageType { Output_Message, Output_Error, Output_Warning };

    virtual ~FlashUI();
    virtual void Output(OutputMessageType type, const char* message);
};

namespace AS3 {

class Value;

class VM
{
public:
    uint64_t unk00, unk08, unk10, unk18;
    FlashUI* pUI;
};

// Type information of an ActionScript object.
class Traits
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    VM* pVM;
};

namespace Instances {
namespace fl_display {

class Stage
{
public:
    void stageWidthSet(const Value& result, SInt32 value);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method Stage::stageWidthSet() is not implemented"
void Stage::stageWidthSet(const Value&, SInt32)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method Stage::stageWidthSet() is not implemented\n");
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Stage_stageWidthSet

// @f4 0x142263960  Scaleform/gfx/as3/obj/display/as3_obj_display_sprite.cpp:210
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Sprite_startDrag {
namespace Scaleform
{
namespace GFx
{
struct InteractiveObject;
struct MovieImpl;

struct ASMovieRootBase
{
    uint8_t pad00[0x10];
    MovieImpl* pMovieImpl; // +0x10
};

struct InteractiveObject
{
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v0a();
    virtual void v0b();
    virtual void v0c();
    virtual void v0d();
    virtual void v0e();
    virtual void v0f();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v1a();
    virtual void v1b();
    virtual void v1c();
    virtual void v1d();
    virtual void v1e();
    virtual void v1f();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v2a();
    virtual void v2b();
    virtual void v2c();
    virtual void v2d();
    virtual void v2e();
    virtual void v2f();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v3a();
    virtual void v3b();
    virtual void v3c();
    virtual void v3d();
    virtual void v3e();
    virtual void v3f();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v4a();
    virtual void v4b();
    virtual void v4c();
    virtual void v4d();
    virtual void v4e();
    virtual void v4f();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v5a();
    virtual void v5b();
    virtual void v5c();
    virtual void v5d();
    virtual void v5e();
    virtual void v5f();
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void v63();
    virtual void v64();
    virtual void v65();
    virtual void v66();
    virtual int CheckAdvanceStatus(bool playingNow); // +0x338

    uint8_t pad08[0x18];
    ASMovieRootBase* pASRoot; // +0x20
    uint8_t pad28[0x90];
    uint32_t Flags;           // +0xb8

    void AddToOptimizedPlayList(); // AddToOptimizedPlayList

    bool IsOptAdvListFlagSet() const { return (static_cast<uint8_t>(Flags >> 21) & 1) != 0; }
    bool IsNoAdvanceLocalFlagSet() const { return (static_cast<uint8_t>(Flags >> 22) & 1) != 0; }

    void ModifyOptimizedPlayListLocal()
    {
        bool playingNow = IsOptAdvListFlagSet() && !IsNoAdvanceLocalFlagSet();
        int res = CheckAdvanceStatus(playingNow);
        if (res == -1)
            Flags |= 0x400000u;
        else if (res == 1)
            AddToOptimizedPlayList();
    }
};

struct MovieImpl
{
    struct DragState
    {
        InteractiveObject* pCharacter; // +0x00
        void* pUnk08;                  // +0x08
        bool LockCenter;               // +0x10
        bool Bound;                    // +0x11
        float BoundLT_x;               // +0x14
        float BoundLT_y;               // +0x18
        float BoundRB_x;               // +0x1c
        float BoundRB_y;               // +0x20
        float CenterDelta_x;           // +0x24
        float CenterDelta_y;           // +0x28
        uint32_t MouseIndex;           // +0x2c

        DragState()
            : pUnk08(0)
            , LockCenter(false)
            , Bound(false)
            , BoundLT_x(0.0f)
            , BoundLT_y(0.0f)
            , BoundRB_x(0.0f)
            , BoundRB_y(0.0f)
            , CenterDelta_x(0.0f)
            , CenterDelta_y(0.0f)
            , MouseIndex(~0u)
        {
        }

        void InitCenterDelta(bool lockCenter, uint32_t mouseIndex); // InitCenterDelta
    };

    bool IsDragging(uint32_t mouseIndex) const; // IsDragging
    void SetDragState(const DragState& st);       // SetDragState
};

namespace AS3
{
class Value;

namespace Instances
{
namespace fl_geom
{
struct Rectangle
{
    uint8_t pad00[0x40];
    double height; // +0x40
    double width;  // +0x48
    double x;      // +0x50
    double y;      // +0x58
};
} // namespace fl_geom

namespace fl_display
{
struct Sprite
{
    uint8_t pad00[0x60];
    InteractiveObject* pDispObj; // +0x60

    void startDrag(const Value& result, bool lockCenter, fl_geom::Rectangle* bounds);
};

// src: PC_PDB_2019 0x142263960
void Sprite::startDrag(const Value&, bool lockCenter, fl_geom::Rectangle* bounds)
{
    MovieImpl* pmovie = pDispObj->pASRoot->pMovieImpl;
    if (!pmovie->IsDragging(0))
    {
        MovieImpl::DragState st;
        if (bounds)
        {
            float x = static_cast<float>(bounds->x);
            float y = static_cast<float>(bounds->y);
            st.Bound = true;
            st.BoundLT_x = x * 20.0f;
            st.BoundLT_y = y * 20.0f;
            st.BoundRB_x = static_cast<float>(x + bounds->width) * 20.0f;
            st.BoundRB_y = static_cast<float>(y + bounds->height) * 20.0f;
        }
        st.pCharacter = pDispObj;
        st.InitCenterDelta(lockCenter, 0);
        pmovie->SetDragState(st);
        InteractiveObject* obj = pDispObj;
        int res = obj->CheckAdvanceStatus(obj->IsOptAdvListFlagSet() && !obj->IsNoAdvanceLocalFlagSet());
        switch (res)
        {
        case -1:
            obj->Flags |= 0x400000u;
            break;
        case 1:
            obj->AddToOptimizedPlayList();
            break;
        }
    }
}
} // namespace fl_display
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Sprite_startDrag

// @f4 0x142263ac0  Scaleform/gfx/as3/obj/display/as3_obj_display_sprite.cpp:254
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Sprite_startTouchDrag {
namespace Scaleform {
typedef long SInt32;
namespace GFx {

// The player's user interface object: takes the messages for the ActionScript programmer.
class FlashUI
{
public:
    enum OutputMessageType { Output_Message, Output_Error, Output_Warning };

    virtual ~FlashUI();
    virtual void Output(OutputMessageType type, const char* message);
};

namespace AS3 {

class Value;

class VM
{
public:
    uint64_t unk00, unk08, unk10, unk18;
    FlashUI* pUI;
};

// Type information of an ActionScript object.
class Traits
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    VM* pVM;
};

namespace Instances {
namespace fl_geom { class Rectangle; }
namespace fl_display {

class Sprite
{
public:
    void startTouchDrag(const Value& result, SInt32, bool, fl_geom::Rectangle*);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method Sprite::startTouchDrag() - multitouch support is OFF is not implemented"
void Sprite::startTouchDrag(const Value&, SInt32, bool, fl_geom::Rectangle*)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method Sprite::startTouchDrag() - multitouch support is OFF is not implemented\n");
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Sprite_startTouchDrag

// @f4 0x142263af0  Scaleform/gfx/as3/obj/display/as3_obj_display_movieclip.cpp:597
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_MovieClip_stop {
struct Target;
struct Operations { void* preceding[114]; void (*set)(Target*, unsigned); };
struct Target { Operations* operations; };
    struct MovieClip { unsigned char unknown[0x60]; Target* target;
    void stop();
};

void MovieClip::stop()
{
    target->operations->set(target, 1);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_MovieClip_stop

// @f4 0x142263b80  Scaleform/gfx/as3/obj/display/as3_obj_display_sprite.cpp:294
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Sprite_stopTouchDrag {
namespace Scaleform {
typedef long SInt32;
namespace GFx {

// The player's user interface object: takes the messages for the ActionScript programmer.
class FlashUI
{
public:
    enum OutputMessageType { Output_Message, Output_Error, Output_Warning };

    virtual ~FlashUI();
    virtual void Output(OutputMessageType type, const char* message);
};

namespace AS3 {

class Value;

class VM
{
public:
    uint64_t unk00, unk08, unk10, unk18;
    FlashUI* pUI;
};

// Type information of an ActionScript object.
class Traits
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    VM* pVM;
};

namespace Instances {
namespace fl_display {

class Sprite
{
public:
    void stopTouchDrag(const Value& result, SInt32);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method Sprite::stopTouchDrag() - multitouch support is OFF is not implemented"
void Sprite::stopTouchDrag(const Value&, SInt32)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method Sprite::stopTouchDrag() - multitouch support is OFF is not implemented\n");
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Sprite_stopTouchDrag

// @f4 0x142263bb0  Scaleform/gfx/as3/obj/display/as3_obj_display_stage.cpp:813
// Scaleform_GFx_AS3_Classes_fl_display_Stage_supportsOrientationChangeGet: clears the byte pointed to by the second parameter.
void Scaleform_GFx_AS3_Classes_fl_display_Stage_supportsOrientationChangeGet(int unused, uint8_t* value)
{
    (void)unused;
    *value = 0;
}

// @f4 0x142263bc0  Scaleform/gfx/as3/obj/display/as3_obj_display_displayobjectcontainer.cpp:415
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_DisplayObjectContainer_swapChildren {
struct ASStringNode
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t refCount;
};

struct Error
{
    uint64_t unk00;
    ASStringNode* stringNode;
};

struct Traits
{
    uint64_t unk00;
    uint64_t _pRCC;
    uint64_t pNext;
    uint64_t pPrev;
    uint64_t unk20;
    uint64_t FirstOwnSlotNum;
    uint64_t Parent;
    uint64_t VArray_Data_Data;
    uint64_t VArray_Data_Size;
    uint64_t VArray_Data_Policy;
    uint64_t Set;
    uint64_t FirstOwnSlotInd;
    uint64_t FixedValueSlotNumber;
    uint64_t unk68;
    uint64_t Flags;
    uint64_t unk78;
    void* vm;
};

struct AvmDisplayObjBase
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void* getObject();
};

struct Thing
{
    uint32_t entries[0x1b];
    uint8_t unk6c;
    uint8_t index;
};

struct AvmContainer;

struct DisplayObject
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
    uint64_t unk58;
    void* displayObject;
};

struct DisplayObjectContainer
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    Traits* vmHolder;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    Thing* thing;
    void swapChildren(uint32_t result, DisplayObject* child1, DisplayObject* child2);
};

extern Error* Scaleform_GFx_AS3_VM_Error_ctor(Error* error, uint32_t id, void* vm);
extern void Scaleform_GFx_AS3_VM_ThrowTypeError(void* vm, Error* error);
extern void Scaleform_GFx_ASStringNode_ReleaseNode(ASStringNode* node);
extern bool Scaleform_GFx_AS3_AvmDisplayObjContainer_SwapChildren(AvmContainer* container, void* child1, void* child2);

static inline void throwUninitialized(DisplayObjectContainer* container)
{
    Traits* holder = container->vmHolder;
    void* vm = holder->vm;
    Error error;
    Error* errorPtr = Scaleform_GFx_AS3_VM_Error_ctor(&error, 0x7d7, vm);
    Scaleform_GFx_AS3_VM_ThrowTypeError(vm, errorPtr);
    ASStringNode* node = error.stringNode;
    if (--node->refCount == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode(node);
}

// src: PC_PDB_2019 0x142263bc0
void DisplayObjectContainer::swapChildren(uint32_t result, DisplayObject* child1, DisplayObject* child2)
{
    Thing* thing = this->thing;

    if (child1 == 0)
    {
        throwUninitialized(this);
        return;
    }

    if (child2 == 0)
    {
        throwUninitialized(this);
        return;
    }

    if (child1->displayObject == 0 || child2->displayObject == 0)
        return;

    AvmContainer* avm;
    if (thing != 0)
    {
        uint8_t index = thing->index;
        AvmDisplayObjBase* slot = reinterpret_cast<AvmDisplayObjBase*>(&thing->entries[index]);
        void* obj = slot->getObject();
        if (obj != 0)
            avm = reinterpret_cast<AvmContainer*>(reinterpret_cast<char*>(obj) - 0x48);
        else
            avm = 0;
    }
    else
        avm = 0;

    Scaleform_GFx_AS3_AvmDisplayObjContainer_SwapChildren(avm, child1->displayObject, child2->displayObject);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_DisplayObjectContainer_swapChildren

// @f4 0x142263c70  Scaleform/gfx/as3/obj/display/as3_obj_display_displayobjectcontainer.cpp:434
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_DisplayObjectContainer_swapChildrenAt {
// src: PC_PDB_2019 0x142263c70

namespace Scaleform {
namespace GFx {

struct ASStringNode {
    uint8_t pad00[0x18];
    uint32_t RefCount;

    void ReleaseNode() throw();
    void Release() throw() {
        if (--RefCount == 0) {
            ReleaseNode();
        }
    }
};

namespace AS3 {

class Value {
public:
    unsigned long Flags;
    uint32_t pad04;
    uint64_t Bonus;
    uint64_t value[2];
};

class VM {
public:
    enum ErrorID {
        eParamRangeError = 2006
    };

    class Error {
    public:
        uint64_t ID;
        ASStringNode* pNode;

        Error(ErrorID id, VM& vm) throw();
        ~Error() throw() {
            pNode->Release();
        }
    };

    void ThrowSecurityError(const Error& err) throw();
};

class Traits {
public:
    uint8_t pad00[0x80];
    VM* pVM;
};

class AvmDispContainerBase {
public:
    virtual ~AvmDispContainerBase();
};

class AvmDisplayObjBase {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual AvmDispContainerBase* ToAvmDispContainerBase() throw();
};

class AvmDisplayObjContainer {
public:
    uint8_t pad00[0x48];
    AvmDispContainerBase base;

    bool SwapChildrenAt(unsigned int index1, unsigned int index2) throw();
};

class DisplayObjectContainerImpl {
public:
    uint8_t pad00[0x6D];
    uint8_t AvmObjOffset;
    uint8_t pad6E[0x72];
    int32_t NumChildren;
};

namespace Instances {
namespace fl_display {

class DisplayObjectContainer {
public:
    uint8_t pad00[0x28];
    Traits* pTraits;
    uint8_t pad30[0x30];
    DisplayObjectContainerImpl* pDispObj;

    void swapChildrenAt(const Value& result, long index1, long index2);
};

void DisplayObjectContainer::swapChildrenAt(const Value& result, long index1, long index2) {
    (void)result;
    DisplayObjectContainerImpl* pObj = pDispObj;
    if (index1 < 0 || index1 >= pObj->NumChildren || index2 < 0 || index2 >= pObj->NumChildren) {
        VM* vm = pTraits->pVM;
        vm->ThrowSecurityError(VM::Error(VM::eParamRangeError, *vm));
        return;
    }

    AvmDisplayObjBase* pAvm = reinterpret_cast<AvmDisplayObjBase*>(
        reinterpret_cast<uint8_t*>(pObj) + static_cast<size_t>(pObj->AvmObjOffset) * 4);
    AvmDispContainerBase* pContBase = pAvm->ToAvmDispContainerBase();
    AvmDisplayObjContainer* pCont = pContBase
        ? reinterpret_cast<AvmDisplayObjContainer*>(reinterpret_cast<uint8_t*>(pContBase) - 0x48)
        : 0;
    pCont->SwapChildrenAt(static_cast<unsigned int>(index1), static_cast<unsigned int>(index2));
}

} // namespace fl_display
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_DisplayObjectContainer_swapChildrenAt

// @f4 0x142263d20  Scaleform/gfx/as3/obj/display/as3_obj_display_stage.cpp:615
// Same code as 0x14019c020 (matched). Original name unknown.
void Scaleform_GFx_AS3_Instances_fl_display_DisplayObjectContainer_swapChildrenAt();

void Scaleform_GFx_AS3_Instances_fl_display_Stage_swapChildrenAt(void)
{
    Scaleform_GFx_AS3_Instances_fl_display_DisplayObjectContainer_swapChildrenAt();
    return;
}

// @f4 0x142263da0  Scaleform/gfx/as3/obj/display/as3_obj_display_displayobjectcontainer.cpp:128
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_DisplayObjectContainer_tabChildrenGet {
namespace Scaleform {
namespace GFx {

// The object on the stage that belongs to the ActionScript object.
class DisplayObjectBase
{
public:
    enum { Flag_NoTabChildren = 0x8000 };
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    uint64_t unk80, unk88, unk90, unk98, unkA0, unkA8, unkB0;
    uint32_t flags;
};

namespace AS3 {

namespace Instances {
namespace fl_display {

class DisplayObjectContainer
{
public:
    void tabChildrenGet(bool& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58;
    DisplayObjectBase* pDispObj;
};

// src: STRING "tabChildren" (property getter of the ActionScript class flash.display.DisplayObjectContainer)
void DisplayObjectContainer::tabChildrenGet(bool& result)
{
    result = (pDispObj->flags & DisplayObjectBase::Flag_NoTabChildren) == 0;
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_DisplayObjectContainer_tabChildrenGet

// @f4 0x142263dc0  Scaleform/gfx/as3/obj/display/as3_obj_display_stage.cpp:490
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Stage_tabChildrenGet {
namespace Scaleform {
namespace GFx {

// The player's user interface object: takes the messages for the ActionScript programmer.
class FlashUI
{
public:
    enum OutputMessageType { Output_Message, Output_Error, Output_Warning };

    virtual ~FlashUI();
    virtual void Output(OutputMessageType type, const char* message);
};

namespace AS3 {

class VM
{
public:
    uint64_t unk00, unk08, unk10, unk18;
    FlashUI* pUI;
};

// Type information of an ActionScript object.
class Traits
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    VM* pVM;
};

namespace Instances {
namespace fl_display {

class Stage
{
public:
    void tabChildrenGet(bool& result);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method Stage::tabChildrenGet() is not implemented"
void Stage::tabChildrenGet(bool&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method Stage::tabChildrenGet() is not implemented\n");
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Stage_tabChildrenGet

// @f4 0x142263df0  Scaleform/gfx/as3/obj/display/as3_obj_display_displayobjectcontainer.cpp:135
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_DisplayObjectContainer_tabChildrenSet {
namespace Scaleform
{
namespace GFx
{

class ASStringManager;

struct ASStringNode
{
    unsigned char pad0[0x18];
    int RefCount;
};

extern "C" ASStringNode* Scaleform_GFx_ASStringManager_CreateConstStringNode(ASStringManager* manager, const char* text, uint64_t length, uint64_t flags);
extern "C" void Scaleform_GFx_ASStringNode_ReleaseNode(ASStringNode* node);

struct ASString
{
    ASStringNode* node;
};

struct StringManagerHolder
{
    unsigned char pad0[0x208];
    ASStringManager* manager;
};

struct VM
{
    unsigned char pad0[0x10];
    StringManagerHolder* holder;
};

struct ClassTraits
{
    unsigned char pad0[0x80];
    VM* vm;
};

struct DisplayObject_263df0
{
    unsigned char pad0[0xb8];
    unsigned int Flags;
};

namespace AS3
{

struct Value;

template <class T>
struct SPtr
{
    T* object;
};

struct RefCountBaseGC
{
    unsigned char pad0[0x20];
    unsigned int RefCount;
};

namespace Instances
{
namespace fl_events
{
struct Event;
}
namespace fl_display
{

class DisplayObjectContainer
{
public:
    unsigned char pad0[0x28];
    SPtr<ClassTraits> traits;
    unsigned char pad1[0x30];
    SPtr<DisplayObject_263df0> displayObject;

    void tabChildrenSet(const Value& result, bool value);
};

}
}
}
}
}

extern "C" void* Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_CreateEventObject(void* self, Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_events::Event>* event,
                               const Scaleform::GFx::ASString* name, bool suspend, bool bubbles);
extern "C" bool Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_Dispatch_fl_events(void* self, Scaleform::GFx::AS3::Instances::fl_events::Event* event, Scaleform::GFx::DisplayObject_263df0* target);
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(const Scaleform::GFx::AS3::RefCountBaseGC* object);

extern const char str_tabChildrenChange[];

// src: PC_PDB_2019 0x142263df0
void Scaleform::GFx::AS3::Instances::fl_display::DisplayObjectContainer::tabChildrenSet(const Scaleform::GFx::AS3::Value& result, bool value)
{
    Scaleform::GFx::DisplayObject_263df0* display = displayObject.object;
    if (!value)
        display->Flags |= 0x8000u;
    else
        display->Flags &= ~0x8000u;

    Scaleform::GFx::ASString name;
    Scaleform::GFx::ASStringManager* manager = traits.object->vm->holder->manager;
    name.node = Scaleform_GFx_ASStringManager_CreateConstStringNode(manager, str_tabChildrenChange, 0x11, 0);
    ++name.node->RefCount;

    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_events::Event> event;
    Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_CreateEventObject(this, &event, &name, true, false);

    Scaleform::GFx::ASStringNode* e = name.node;
    if (--e->RefCount == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode(e);

    Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_Dispatch_fl_events(this, event.object, displayObject.object);

    Scaleform::GFx::AS3::RefCountBaseGC* eventObject = reinterpret_cast<Scaleform::GFx::AS3::RefCountBaseGC*>(event.object);
    if (eventObject != 0 && (reinterpret_cast<uintptr_t>(eventObject) & 1) == 0)
    {
        unsigned int count = eventObject->RefCount;
        if ((count & 0x3fffff) != 0)
        {
            eventObject->RefCount = count - 1;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(eventObject);
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_DisplayObjectContainer_tabChildrenSet

// @f4 0x142263eb0  Scaleform/gfx/as3/obj/display/as3_obj_display_stage.cpp:497
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Stage_tabChildrenSet {
namespace Scaleform {
namespace GFx {

// The player's user interface object: takes the messages for the ActionScript programmer.
class FlashUI
{
public:
    enum OutputMessageType { Output_Message, Output_Error, Output_Warning };

    virtual ~FlashUI();
    virtual void Output(OutputMessageType type, const char* message);
};

namespace AS3 {

class Value;

class VM
{
public:
    uint64_t unk00, unk08, unk10, unk18;
    FlashUI* pUI;
};

// Type information of an ActionScript object.
class Traits
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    VM* pVM;
};

namespace Instances {
namespace fl_display {

class Stage
{
public:
    void tabChildrenSet(const Value& result, bool value);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method Stage::tabChildrenSet() is not implemented"
void Stage::tabChildrenSet(const Value&, bool)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method Stage::tabChildrenSet() is not implemented\n");
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Stage_tabChildrenSet

// @f4 0x142263ee0  Scaleform/gfx/as3/obj/display/as3_obj_display_interactiveobject.cpp:147
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_InteractiveObject_tabEnabledGet {
namespace Scaleform {
namespace GFx {

// The object on the stage that belongs to the ActionScript object.
class DisplayObjectBase
{
public:
    enum
    {
        Flag_TabEnabled = 0x20,
        Flag_TabEnabledDefined = 0x40   // the property was set by the program
    };
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    uint64_t unk80, unk88, unk90, unk98, unkA0, unkA8, unkB0;
    uint32_t flags;
};

namespace AS3 {

namespace Instances {
namespace fl_display {

class InteractiveObject
{
public:
    void tabEnabledGet(bool& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58;
    DisplayObjectBase* pDispObj;
};

// src: STRING "tabEnabled" (property getter of the ActionScript class flash.display.InteractiveObject)
void InteractiveObject::tabEnabledGet(bool& result)
{
    const unsigned int definedAndTrue = DisplayObjectBase::Flag_TabEnabled | DisplayObjectBase::Flag_TabEnabledDefined;
    result = (pDispObj->flags & definedAndTrue) == definedAndTrue;
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_InteractiveObject_tabEnabledGet

// @f4 0x142263fc0  Scaleform/gfx/as3/obj/display/as3_obj_display_interactiveobject.cpp:169
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_InteractiveObject_tabIndexGet {
struct FieldData { unsigned char unknown[0xbc]; short value; };
    struct InteractiveObject { unsigned char unknown[0x60]; FieldData* data;
    void tabIndexGet(int* result) const;
};

void InteractiveObject::tabIndexGet(int* result) const
{
    *result = data->value;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_InteractiveObject_tabIndexGet

// @f4 0x142264080  Scaleform/gfx/as3/obj/display/as3_obj_display_displayobjectcontainer.cpp:450
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_DisplayObjectContainer_textSnapshotGet_AS3_Obj_Display_All {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void Scaleform_GFx_AS3_Instances_fl_display_DisplayObjectContainer_textSnapshotGet_SPtr(void*, Object*);

void* Scaleform_GFx_AS3_Instances_fl_display_DisplayObjectContainer_textSnapshotGet_AS3_Obj_Display_All(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    Scaleform_GFx_AS3_Instances_fl_display_DisplayObjectContainer_textSnapshotGet_SPtr(apArg1, apArg2);
    return apArg2;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_DisplayObjectContainer_textSnapshotGet_AS3_Obj_Display_All

// @f4 0x1422641f0  Scaleform/gfx/as3/obj/display/as3_obj_display_stage.cpp:640
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Stage_textSnapshotGet_AS3_Obj_Display_All {
namespace Scaleform { namespace GFx { namespace AS3 {

namespace Instances { namespace fl_text { class TextSnapshot; } }

struct StringConst { char d[8]; };
extern StringConst str_The_method_Stage_textSnapshotGet_is_not;

class ErrorHandler {
public:
    virtual void v0();
    virtual void ThrowError(int code, const StringConst* msg);   // src: reasoned
};

struct ErrorOwner {
    char pad[0x20];
    ErrorHandler* handler;
};

struct VMData {
    char pad[0x80];
    ErrorOwner* owner;
};

template <class T>
class SPtr {
public:
    T* pObject;
};

namespace Instances { namespace fl_display {

class Stage {
public:
    SPtr<fl_text::TextSnapshot> textSnapshotGet();

    char pad[0x28];
    VMData* vm;
};

// src: PDB
SPtr<fl_text::TextSnapshot> Stage::textSnapshotGet()
{
    SPtr<fl_text::TextSnapshot> result;
    result.pObject = 0;
    vm->owner->handler->ThrowError(2, &str_The_method_Stage_textSnapshotGet_is_not);
    return result;
}

}}

}}}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Stage_textSnapshotGet_AS3_Obj_Display_All

// @f4 0x142264230  Scaleform/gfx/as3/obj/display/as3_obj_display_stage.cpp:504
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Stage_textSnapshotGet_SPtr {
namespace Scaleform {
namespace GFx {

// The player's user interface object: takes the messages for the ActionScript programmer.
class FlashUI
{
public:
    enum OutputMessageType { Output_Message, Output_Error, Output_Warning };

    virtual ~FlashUI();
    virtual void Output(OutputMessageType type, const char* message);
};

namespace AS3 {

template <class T> class SPtr;

class VM
{
public:
    uint64_t unk00, unk08, unk10, unk18;
    FlashUI* pUI;
};

// Type information of an ActionScript object.
class Traits
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    VM* pVM;
};

namespace Instances {
namespace fl_text { class TextSnapshot; }
namespace fl_display {

class Stage
{
public:
    void textSnapshotGet(SPtr<fl_text::TextSnapshot>& result);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method Stage::textSnapshotGet() is not implemented"
void Stage::textSnapshotGet(SPtr<fl_text::TextSnapshot>&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method Stage::textSnapshotGet() is not implemented\n");
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Stage_textSnapshotGet_SPtr

// @f4 0x142264600  Scaleform/gfx/as3/obj/display/as3_obj_display_movieclip.cpp:292
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_MovieClip_totalFramesGet {
struct MovieClip;
struct Object2;
struct TimelineDef;
struct Object4;

struct MovieClip
{
    uint8_t pad0[0x60];
    Object2* m60; // +0x60
    void totalFramesGet(Object4* apArg2);
};

struct Object2
{
    uint8_t pad0[0x110];
    TimelineDef* m110; // +0x110
};

struct TimelineDef
{
    virtual void vf0();
    virtual void GetKey();
    virtual void GetResourceTypeCode();
    virtual void GetResourceReport();
    virtual void GetType();
    virtual void Display();
    virtual void DefPointTestLocal();
    virtual void GetBoundsLocal();
    virtual void GetRectBoundsLocal();
    virtual void GetVersion();
    virtual int GetFrameCount(void*);
};

struct Object4
{
    int m0; // +0x0
};


void MovieClip::totalFramesGet(Object4* result)
{
    result->m0 = m60->m110->GetFrameCount(result);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_MovieClip_totalFramesGet

// @f4 0x142264630  Scaleform/gfx/as3/obj/display/as3_obj_display_movieclip.cpp:301
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_MovieClip_trackAsMenuGet {
namespace Scaleform {
namespace GFx {

// The object on the stage that belongs to the ActionScript object.
class DisplayObjectBase
{
public:
    enum { Flag_TrackAsMenu = 0x4000 };
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    uint64_t unk80, unk88, unk90, unk98, unkA0, unkA8, unkB0;
    uint32_t flags;
};

namespace AS3 {

namespace Instances {
namespace fl_display {

class MovieClip
{
public:
    void trackAsMenuGet(bool& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58;
    DisplayObjectBase* pDispObj;
};

// src: STRING "trackAsMenu" (property getter of the ActionScript class flash.display.MovieClip)
void MovieClip::trackAsMenuGet(bool& result)
{
    result = (pDispObj->flags & DisplayObjectBase::Flag_TrackAsMenu) != 0;
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_MovieClip_trackAsMenuGet

// @f4 0x142264650  Scaleform/gfx/as3/obj/display/as3_obj_display_simplebutton.cpp:154
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_SimpleButton_trackAsMenuGet {
namespace Scaleform {
namespace GFx {

// The object on the stage that belongs to the ActionScript object.
class DisplayObjectBase
{
public:
    enum { Flag_TrackAsMenu = 0x4000 };
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    uint64_t unk80, unk88, unk90, unk98, unkA0, unkA8, unkB0;
    uint32_t flags;
};

namespace AS3 {

namespace Instances {
namespace fl_display {

class SimpleButton
{
public:
    void trackAsMenuGet(bool& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58;
    DisplayObjectBase* pDispObj;
};

// src: STRING "trackAsMenu" (property getter of the ActionScript class flash.display.SimpleButton)
void SimpleButton::trackAsMenuGet(bool& result)
{
    result = (pDispObj->flags & DisplayObjectBase::Flag_TrackAsMenu) != 0;
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_SimpleButton_trackAsMenuGet

// @f4 0x142264670  Scaleform/gfx/as3/obj/display/as3_obj_display_movieclip.cpp:310
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_MovieClip_trackAsMenuSet {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

struct MovieClip;
struct Object2;

struct MovieClip
{
    uint8_t pad0[0x60];
    Object2* pDispObj; // +0x60
    void* trackAsMenuSet(void* apArg2, unsigned char apArg3);
};

struct Object2
{
    uint8_t pad0[0xb8];
    int mb8; // +0xb8
};


void* MovieClip::trackAsMenuSet(void* result, unsigned char apArg3)
{
    if (apArg3 != 0)
    {
        void* value = pDispObj;
        pDispObj->mb8 |= 0x4000;
        return value;
    }
    void* value2 = pDispObj;
    pDispObj->mb8 &= -0x4001;
    return value2;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_MovieClip_trackAsMenuSet

// @f4 0x142264690  Scaleform/gfx/as3/obj/display/as3_obj_display_simplebutton.cpp:164
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_SimpleButton_trackAsMenuSet {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

struct SimpleButton;
struct Object2;

struct SimpleButton
{
    uint8_t pad0[0x60];
    Object2* m60; // +0x60
    void* trackAsMenuSet(void* apArg2, unsigned char apArg3);
};

struct Object2
{
    uint8_t pad0[0xb8];
    int mb8; // +0xb8
};


void* SimpleButton::trackAsMenuSet(void* result, unsigned char apArg3)
{
    if (apArg3 != 0)
    {
        void* value = m60;
        m60->mb8 |= 0x4000;
        return value;
    }
    void* value2 = m60;
    m60->mb8 &= -0x4001;
    return value2;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_SimpleButton_trackAsMenuSet

// @f4 0x1422646b0  Scaleform/gfx/as3/obj/display/as3_obj_display_displayobject.cpp:1130
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_transformGet_AS3_Obj_Display_All {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_transformGet_SPtr(void*, Object*);

void* Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_transformGet_AS3_Obj_Display_All(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_transformGet_SPtr(apArg1, apArg2);
    return apArg2;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_transformGet_AS3_Obj_Display_All

// @f4 0x1422649a0  Scaleform/gfx/as3/obj/display/as3_obj_display_loader.cpp:158
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Loader_unload {
namespace Scaleform {
namespace GFx {

namespace AS3 {

class Value;

namespace Instances { namespace fl_display { class Loader; } }
class MovieRoot
{
public:
    void UnloadMovie(Instances::fl_display::Loader* loader, bool stop, bool collectGarbage);
};

class VM
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    uint64_t unk80, unk88, unk90, unk98, unkA0, unkA8, unkB0, unkB8;
    uint64_t unkC0, unkC8, unkD0, unkD8, unkE0, unkE8, unkF0, unkF8;
    uint64_t unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178;
    uint64_t unk180, unk188, unk190, unk198, unk1A0, unk1A8, unk1B0, unk1B8;
    uint64_t unk1C0, unk1C8, unk1D0, unk1D8, unk1E0, unk1E8, unk1F0, unk1F8;
    uint64_t unk200, unk208, unk210, unk218, unk220, unk228, unk230, unk238;
    uint64_t unk240, unk248, unk250, unk258, unk260, unk268, unk270, unk278;
    uint64_t unk280, unk288, unk290, unk298, unk2A0, unk2A8, unk2B0, unk2B8;
    uint64_t unk2C0, unk2C8;
    MovieRoot* pMovieRoot;
};

class Traits
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    VM* pVM;
};

namespace Instances {
namespace fl_display {

class Loader
{
public:
    void unload(const Value& result);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "unload" (method of the ActionScript class flash.display.Loader)
void Loader::unload(const Value&)
{
    pTraits->pVM->pMovieRoot->UnloadMovie(this, false, false);
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Loader_unload

// @f4 0x1422649c0  Scaleform/gfx/as3/obj/display/as3_obj_display_loader.cpp:168
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Loader_unloadAndStop {
namespace Scaleform {
namespace GFx {

namespace AS3 {

class Value;

namespace Instances { namespace fl_display { class Loader; } }
class MovieRoot
{
public:
    void UnloadMovie(Instances::fl_display::Loader* loader, bool stop, bool collectGarbage);
};

class VM
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    uint64_t unk80, unk88, unk90, unk98, unkA0, unkA8, unkB0, unkB8;
    uint64_t unkC0, unkC8, unkD0, unkD8, unkE0, unkE8, unkF0, unkF8;
    uint64_t unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178;
    uint64_t unk180, unk188, unk190, unk198, unk1A0, unk1A8, unk1B0, unk1B8;
    uint64_t unk1C0, unk1C8, unk1D0, unk1D8, unk1E0, unk1E8, unk1F0, unk1F8;
    uint64_t unk200, unk208, unk210, unk218, unk220, unk228, unk230, unk238;
    uint64_t unk240, unk248, unk250, unk258, unk260, unk268, unk270, unk278;
    uint64_t unk280, unk288, unk290, unk298, unk2A0, unk2A8, unk2B0, unk2B8;
    uint64_t unk2C0, unk2C8;
    MovieRoot* pMovieRoot;
};

class Traits
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    VM* pVM;
};

namespace Instances {
namespace fl_display {

class Loader
{
public:
    void unloadAndStop(const Value& result, bool collectGarbage);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "unloadAndStop" (method of the ActionScript class flash.display.Loader)
void Loader::unloadAndStop(const Value&, bool gc)
{
    pTraits->pVM->pMovieRoot->UnloadMovie(this, true, gc);
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Loader_unloadAndStop

// @f4 0x1422649f0  Scaleform/gfx/as3/obj/display/as3_obj_display_bitmapdata.cpp:1084
// Same code as 0x140043a30 (matched). Original name unknown.

void Scaleform_GFx_AS3_Instances_fl_display_BitmapData_unlock()
{
}

// @f4 0x142264a00  Scaleform/gfx/as3/obj/display/as3_obj_display_simplebutton.cpp:229
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_SimpleButton_upStateGet_AS3_Obj_Display_All {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void Scaleform_GFx_AS3_Instances_fl_display_SimpleButton_upStateGet_SPtr(void*, Object*);

void* Scaleform_GFx_AS3_Instances_fl_display_SimpleButton_upStateGet_AS3_Obj_Display_All(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    Scaleform_GFx_AS3_Instances_fl_display_SimpleButton_upStateGet_SPtr(apArg1, apArg2);
    return apArg2;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_SimpleButton_upStateGet_AS3_Obj_Display_All

// @f4 0x142264a20  Scaleform/gfx/as3/obj/display/as3_obj_display_simplebutton.cpp:174
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_SimpleButton_upStateGet_SPtr {
struct DisplayObject
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t flags;
};

struct SimpleButton
{
    uint64_t unk00;
    uint64_t _pRCC;
    uint64_t pNext;
    uint64_t pPrev;
    uint64_t unk20;
    uint64_t pTraits;
    uint64_t DynAttrs;
    uint64_t pUserDataHolder;
    uint64_t VMRef;
    uint64_t pImpl_pObject;
    uint64_t unk50;
    uint64_t pLoaderInfo;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    DisplayObject* target;
    void upStateGet(DisplayObject** source);
};

void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(DisplayObject* object);

void SimpleButton::upStateGet(DisplayObject** result)
{
    DisplayObject** slot = &target;
    if (slot != result)
    {
        DisplayObject* previous = *slot;
        if (previous != 0)
        {
            uint32_t flags = previous->flags + 1;
            previous->flags = flags & 0x8fbfffff;
        }

        DisplayObject* incoming = *result;
        if (incoming != 0)
        {
            if (((uintptr_t)incoming) & 1)
            {
                *result = (DisplayObject*)((uintptr_t)incoming - 1);
            }
            else
            {
                uint32_t flags = incoming->flags;
                if ((flags & 0x3fffff) != 0)
                {
                    incoming->flags = flags - 1;
                    Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(incoming);
                }
            }
        }

        *result = *slot;
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_SimpleButton_upStateGet_SPtr

// @f4 0x142264aa0  Scaleform/gfx/as3/obj/display/as3_obj_display_simplebutton.cpp:180
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_SimpleButton_upStateSet {
// void Scaleform::GFx::AS3::Instances::fl_display::SimpleButton::upStateSet(const Value& result, DisplayObject* value)
// src: PC_PDB_2019 0x142264aa0
namespace Scaleform { namespace GFx {

class DisplayObject
{
public:
    char pad[0x6d];
    unsigned char AvmObjOffset;
};

namespace AS3 {

class Value;

class AvmButton
{
public:
    void SetUpStateObject(GFx::DisplayObject* ch);
};

namespace Instances { namespace fl_display { class DisplayObject; } }

template <class T> class SPtr
{
public:
    SPtr& SetPtr(T* p);
    T* pObject;
};

namespace Instances { namespace fl_display {

class DisplayObject
{
public:
    char pad[0x60];
    GFx::DisplayObject* pDispObj;
    char pad2[8];
};

class SimpleButton : public DisplayObject
{
public:
    char pad3[8];
    SPtr<DisplayObject> OverStateObject;
    SPtr<DisplayObject> UpStateObject;
    SPtr<DisplayObject> DownStateObject;
    SPtr<DisplayObject> HitTestStateObject;

    AvmButton* GetAvmButton() const
    {
        GFx::DisplayObject* d = pDispObj;
        if (d == 0)
            return 0;
        return (AvmButton*)((unsigned int*)d + d->AvmObjOffset);
    }
    void upStateSet(const Value& result, DisplayObject* value);
};

// src: PC_PDB_2019 0x142264aa0
void SimpleButton::upStateSet(const Value& result, DisplayObject* value)
{
    GFx::DisplayObject* ch = value->pDispObj;
    GetAvmButton()->SetUpStateObject(ch);
    UpStateObject.SetPtr(value);
}

}}}}}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_SimpleButton_upStateSet

// @f4 0x142264bc0  Scaleform/gfx/as3/obj/display/as3_obj_display_simplebutton.cpp:188
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_SimpleButton_useHandCursorGet {
namespace Scaleform {
namespace GFx {

// The object on the stage that belongs to the ActionScript object.
class DisplayObjectBase
{
public:
    enum
    {
        Flag_UseHandCursor = 0x200,
        Flag_UseHandCursorDefined = 0x400   // the property was set by the program
    };
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    uint64_t unk80, unk88, unk90, unk98, unkA0, unkA8, unkB0;
    uint32_t flags;
};

namespace AS3 {

namespace Instances {
namespace fl_display {

class SimpleButton
{
public:
    void useHandCursorGet(bool& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58;
    DisplayObjectBase* pDispObj;
};

// src: STRING "useHandCursor" (property getter of the ActionScript class flash.display.SimpleButton)
void SimpleButton::useHandCursorGet(bool& result)
{
    const unsigned int definedAndTrue = DisplayObjectBase::Flag_UseHandCursor | DisplayObjectBase::Flag_UseHandCursorDefined;
    result = (pDispObj->flags & definedAndTrue) == definedAndTrue;
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_SimpleButton_useHandCursorGet

// @f4 0x142264be0  Scaleform/gfx/as3/obj/display/as3_obj_display_sprite.cpp:194
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Sprite_useHandCursorGet {
namespace Scaleform {
namespace GFx {

// The object on the stage that belongs to the ActionScript object.
class DisplayObjectBase
{
public:
    enum
    {
        Flag_UseHandCursor = 0x200,
        Flag_UseHandCursorDefined = 0x400   // the property was set by the program
    };
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    uint64_t unk80, unk88, unk90, unk98, unkA0, unkA8, unkB0;
    uint32_t flags;
};

namespace AS3 {

namespace Instances {
namespace fl_display {

class Sprite
{
public:
    void useHandCursorGet(bool& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58;
    DisplayObjectBase* pDispObj;
};

// src: STRING "useHandCursor" (property getter of the ActionScript class flash.display.Sprite)
void Sprite::useHandCursorGet(bool& result)
{
    const unsigned int definedAndTrue = DisplayObjectBase::Flag_UseHandCursor | DisplayObjectBase::Flag_UseHandCursorDefined;
    result = (pDispObj->flags & definedAndTrue) == definedAndTrue;
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Sprite_useHandCursorGet

// @f4 0x142264c00  Scaleform/gfx/as3/obj/display/as3_obj_display_simplebutton.cpp:196
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_SimpleButton_useHandCursorSet {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

struct SimpleButton;
struct Object2;

struct SimpleButton
{
    uint8_t pad0[0x60];
    Object2* pDispObj; // +0x60
    void* useHandCursorSet(void* apArg2, unsigned char apArg3);
};

struct Object2
{
    uint8_t pad0[0xb8];
    int mb8; // +0xb8
};


void* SimpleButton::useHandCursorSet(void* result, unsigned char apArg3)
{
    if (apArg3 != 0)
    {
        void* value = pDispObj;
        pDispObj->mb8 |= 0x600;
        return value;
    }
    Object2* value2 = pDispObj;
    pDispObj->mb8 &= -0x201;
    value2->mb8 |= 0x400;
    return value2;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_SimpleButton_useHandCursorSet

// @f4 0x142264c30  Scaleform/gfx/as3/obj/display/as3_obj_display_sprite.cpp:202
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Sprite_useHandCursorSet {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

struct Sprite;
struct Object2;

struct Sprite
{
    uint8_t pad0[0x60];
    Object2* pDispObj; // +0x60
    void* useHandCursorSet(void* apArg2, unsigned char apArg3);
};

struct Object2
{
    uint8_t pad0[0xb8];
    int mb8; // +0xb8
};


void* Sprite::useHandCursorSet(void* result, unsigned char apArg3)
{
    if (apArg3 != 0)
    {
        void* value = pDispObj;
        pDispObj->mb8 |= 0x600;
        return value;
    }
    Object2* value2 = pDispObj;
    pDispObj->mb8 &= -0x201;
    value2->mb8 |= 0x400;
    return value2;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Sprite_useHandCursorSet

// @f4 0x142264c60  Scaleform/gfx/as3/obj/display/as3_obj_display_displayobject.cpp:807
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_visibleGet {
struct DisplayObject;
struct DisplayObjectBase;
struct Object3;

struct DisplayObject
{
    uint8_t pad0[0x60];
    DisplayObjectBase* m60; // +0x60
    void visibleGet(Object3* apArg2);
};

struct DisplayObjectBase
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual unsigned char vf59(void*);
};

struct Object3
{
    unsigned char m0; // +0x0
};


void DisplayObject::visibleGet(Object3* result)
{
    result->m0 = m60->vf59(result);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_visibleGet

// @f4 0x142264c80  Scaleform/gfx/as3/obj/display/as3_obj_display_displayobject.cpp:815
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_visibleSet {
namespace Scaleform {
namespace GFx {

// The object on the stage that belongs to the ActionScript object.
class DisplayObjectBase
{
public:
    virtual void unkSlot00(); virtual void unkSlot01(); virtual void unkSlot02(); virtual void unkSlot03();
    virtual void unkSlot04(); virtual void unkSlot05(); virtual void unkSlot06(); virtual void unkSlot07();
    virtual void unkSlot08(); virtual void unkSlot09(); virtual void unkSlot0A(); virtual void unkSlot0B();
    virtual void unkSlot0C(); virtual void unkSlot0D(); virtual void unkSlot0E(); virtual void unkSlot0F();
    virtual void unkSlot10(); virtual void unkSlot11(); virtual void unkSlot12(); virtual void unkSlot13();
    virtual void unkSlot14(); virtual void unkSlot15(); virtual void unkSlot16(); virtual void unkSlot17();
    virtual void unkSlot18(); virtual void unkSlot19(); virtual void unkSlot1A(); virtual void unkSlot1B();
    virtual void unkSlot1C(); virtual void unkSlot1D(); virtual void unkSlot1E(); virtual void unkSlot1F();
    virtual void unkSlot20(); virtual void unkSlot21(); virtual void unkSlot22(); virtual void unkSlot23();
    virtual void unkSlot24(); virtual void unkSlot25(); virtual void unkSlot26(); virtual void unkSlot27();
    virtual void unkSlot28(); virtual void unkSlot29(); virtual void unkSlot2A(); virtual void unkSlot2B();
    virtual void unkSlot2C(); virtual void unkSlot2D(); virtual void unkSlot2E(); virtual void unkSlot2F();
    virtual void unkSlot30(); virtual void unkSlot31(); virtual void unkSlot32(); virtual void unkSlot33();
    virtual void unkSlot34(); virtual void unkSlot35(); virtual void unkSlot36(); virtual void unkSlot37();
    virtual void unkSlot38(); virtual void unkSlot39();
    virtual void SetVisible(bool value);
};

namespace AS3 {

class Value;

namespace Instances {
namespace fl_display {

class DisplayObject
{
public:
    void visibleSet(const Value& result, bool value);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58;
    DisplayObjectBase* pDispObj;
};

// src: STRING "visible" (property setter of the ActionScript class flash.display.DisplayObject)
void DisplayObject::visibleSet(const Value&, bool value)
{
    pDispObj->SetVisible(value);
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_visibleSet

// @f4 0x142264ca0  Scaleform/gfx/as3/obj/display/as3_obj_display_graphicspath.cpp:121
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_GraphicsPath_wideLineTo {
struct GraphicsPath {
    uint8_t unk00[0x40];
    void* commands;
    void* data;
    void wideLineTo(float a, float b, float c);
};

void Scaleform_GFx_AS3_Instances_fl_vec_Vector_int_PushBack(void* obj, int mode);
void Scaleform_GFx_AS3_Instances_fl_vec_Vector_double_PushBack(void* obj, float value);

void GraphicsPath::wideLineTo(float result, float x, float y)
{
    Scaleform_GFx_AS3_Instances_fl_vec_Vector_int_PushBack(commands, 5);
    Scaleform_GFx_AS3_Instances_fl_vec_Vector_double_PushBack(data, x);
    Scaleform_GFx_AS3_Instances_fl_vec_Vector_double_PushBack(data, y);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_GraphicsPath_wideLineTo

// @f4 0x142264cf0  Scaleform/gfx/as3/obj/display/as3_obj_display_graphicspath.cpp:130
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_GraphicsPath_wideMoveTo {
struct GraphicsPath {
    uint8_t unk00[0x40];
    void* commands;
    void* data;
    void wideMoveTo(float a, float b, float c);
};

void Scaleform_GFx_AS3_Instances_fl_vec_Vector_int_PushBack(void* target, int mode);
void Scaleform_GFx_AS3_Instances_fl_vec_Vector_double_PushBack(void* target, float value);

void GraphicsPath::wideMoveTo(float result, float x, float y)
{
    Scaleform_GFx_AS3_Instances_fl_vec_Vector_int_PushBack(commands, 4);
    Scaleform_GFx_AS3_Instances_fl_vec_Vector_double_PushBack(data, x);
    Scaleform_GFx_AS3_Instances_fl_vec_Vector_double_PushBack(data, y);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_GraphicsPath_wideMoveTo

// @f4 0x142264db0  Scaleform/gfx/as3/obj/display/as3_obj_display_displayobject.cpp:824
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_widthGet {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace Scaleform {
namespace GFx {

class DisplayObject
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual void unknown0a8();
    virtual void unknown0b0();
    virtual void unknown0b8();
    virtual void unknown0c0();
    virtual void unknown0c8();
    virtual void unknown0d0();
    virtual void unknown0d8();
    virtual void unknown0e0();
    virtual void unknown0e8();
    virtual void unknown0f0();
    virtual void unknown0f8();
    virtual void unknown100();
    virtual void unknown108();
    virtual void unknown110();
    virtual void unknown118();
    virtual void unknown120();
    virtual void unknown128();
    virtual void unknown130();
    virtual void unknown138();
    virtual void unknown140();
    virtual void unknown148();
    virtual void unknown150();
    virtual void unknown158();
    virtual void unknown160();
    virtual void unknown168();
    virtual double unknown170();
};

}
}

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Instances {
namespace fl_display {

class DisplayObject
{
public:
    uint8_t unknown000[0x60];
    Scaleform::GFx::DisplayObject* pDispObj;
};

}
}
}
}
}

void Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_widthGet(Scaleform::GFx::AS3::Instances::fl_display::DisplayObject* const object, double& result)
{
    result = object->pDispObj->unknown170();
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_widthGet

// @f4 0x142264dd0  Scaleform/gfx/as3/obj/display/as3_obj_display_loaderinfo.cpp:302
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_LoaderInfo_widthGet {
void Scaleform_RefCountNTSImpl_Release(void*);

struct ZeroSlot
{
    volatile int value; // +0x0
};

void Scaleform_GFx_AS3_Instances_fl_display_LoaderInfo_widthGet(void* owner, int* result)
{
    void* content = *(void**)((uint8_t*)owner + 0x60);
    ZeroSlot slot;
    slot.value = 0;
    int* out = result;
    if (content != 0)
    {
        void* loader = *(void**)((uint8_t*)content + 0x60);
        if (loader != 0)
        {
            *(int*)((uint8_t*)loader + 8) = *(int*)((uint8_t*)loader + 8) + 1;
        }
        content = *(void**)((uint8_t*)content + 0x60);
        if (content != 0)
        {
            Scaleform_RefCountNTSImpl_Release(content);
        }
        void* vtable = *(void**)content;
        void* obj = ((void*(*)(void*))(*(void**)((uint8_t*)vtable + 0x210)))(content);
        *out = (int)(((float(*)(void*))(*(void**)((uint8_t*)(*(void**)obj) + 0x30)))(obj));
        return;
    }
    *result = 0;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_LoaderInfo_widthGet

// @f4 0x142264ec0  Scaleform/gfx/as3/obj/display/as3_obj_display_displayobject.cpp:832
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_widthSet {
struct Object;
struct Operations
{
    void* preceding[45];
    void (*set)(Object*, double);
};
struct Object { Operations* operations; };
struct Binding { unsigned char unknown[0x60]; Object* target; };

void Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_widthSet(Binding* self, void*, double value)
{
    Object* target = self->target;
    target->operations->set(target, value);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_widthSet

// @f4 0x142264ee0  Scaleform/gfx/as3/obj/display/as3_obj_display_stage.cpp:519
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Stage_widthSet {
namespace Scaleform {
namespace GFx {

// The player's user interface object: takes the messages for the ActionScript programmer.
class FlashUI
{
public:
    enum OutputMessageType { Output_Message, Output_Error, Output_Warning };

    virtual ~FlashUI();
    virtual void Output(OutputMessageType type, const char* message);
};

namespace AS3 {

class Value;

class VM
{
public:
    uint64_t unk00, unk08, unk10, unk18;
    FlashUI* pUI;
};

// Type information of an ActionScript object.
class Traits
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    VM* pVM;
};

namespace Instances {
namespace fl_display {

class Stage
{
public:
    void widthSet(const Value& result, double value);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method Stage::widthSet() is not implemented"
void Stage::widthSet(const Value&, double)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method Stage::widthSet() is not implemented\n");
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Stage_widthSet

// @f4 0x142264f10  Scaleform/gfx/as3/obj/display/as3_obj_display_stage.cpp:621
// Same code as 0x14019c020 (matched). Original name unknown.
void Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_willTrigger();

void Scaleform_GFx_AS3_Instances_fl_display_Stage_willTrigger(void)
{
    Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_willTrigger();
    return;
}

// @f4 0x142264f20  Scaleform/gfx/as3/obj/display/as3_obj_display_graphicspath.cpp:63
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_GraphicsPath_windingGet {


struct GraphicsPath
{
    uint64_t unk00;
    uint64_t _pRCC;
    uint64_t pNext;
    uint64_t pPrev;
    uint64_t unk20;
    uint64_t pTraits;
    uint64_t DynAttrs;
    uint64_t pUserDataHolder;
    uint64_t commands;
    uint64_t data;
    ASStringNode* Winding;
    void windingGet(ASStringNode** slot);
};
void Scaleform_GFx_ASStringNode_ReleaseNode(RefCounted*);

void GraphicsPath::windingGet(ASStringNode** result)
{
    ASStringNode* incoming = Winding;
    ++incoming->RefCount;

    ASStringNode* previous = *result;
    if (--previous->RefCount == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode((RefCounted*)previous);

    *result = incoming;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_GraphicsPath_windingGet

// @f4 0x142264f60  Scaleform/gfx/as3/obj/display/as3_obj_display_graphicspath.cpp:69
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_GraphicsPath_windingSet {
struct LocalRefCounted;


struct Traits
{
    uint64_t unk00;
    uint64_t _pRCC;
    uint64_t pNext;
    uint64_t pPrev;
    uint64_t unk20;
    uint64_t FirstOwnSlotNum;
    uint64_t Parent;
    uint64_t VArray_Data_Data;
    uint64_t VArray_Data_Size;
    uint64_t VArray_Data_Policy;
    uint64_t Set;
    uint64_t FirstOwnSlotInd;
    uint64_t FixedValueSlotNumber;
    uint64_t unk68;
    uint64_t Flags;
    uint64_t unk78;
    void* pVM;
};

struct GraphicsPath
{
    uint64_t unk00;
    uint64_t _pRCC;
    uint64_t pNext;
    uint64_t pPrev;
    uint64_t unk20;
    Traits* pTraits;
    uint64_t DynAttrs;
    uint64_t pUserDataHolder;
    uint64_t commands;
    uint64_t data;
    ASStringNode* Winding;
    void windingSet(void* unused, ASStringNode** objectOut);
};

struct LookupResult
{
    void* unk00;
    ASStringNode* result;
};
void Scaleform_GFx_ASStringNode_ReleaseNode(LocalRefCounted*);
struct ErrorHolder;
struct ManagerChild;
void* Scaleform_GFx_AS3_VM_Error_ctor(ErrorHolder*, int, ManagerChild*);
void Scaleform_GFx_AS3_VM_ThrowArgumentError(void* arg, void* value);

void GraphicsPath::windingSet(void* unused, ASStringNode** objectOut)
{
    ASStringNode* object = *objectOut;
    const char* name = object->pData;

    if (strcmp(name, "evenOdd") == 0 || strcmp(name, "nonZero") == 0)
    {
        ++object->RefCount;
        ASStringNode* previous = Winding;
        if (--previous->RefCount == 0)
            Scaleform_GFx_ASStringNode_ReleaseNode((LocalRefCounted*)previous);
        Winding = object;
        return;
    }

    LookupResult result;
    void* arg = pTraits->pVM;
    void* value = Scaleform_GFx_AS3_VM_Error_ctor(reinterpret_cast<ErrorHolder*>(&result), 0x7df, reinterpret_cast<ManagerChild*>(arg));
    Scaleform_GFx_AS3_VM_ThrowArgumentError(arg, value);
    ASStringNode* released = result.result;
    if (--released->RefCount == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode((LocalRefCounted*)released);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_GraphicsPath_windingSet

// @f4 0x142265020  Scaleform/gfx/as3/obj/utils/as3_obj_utils_bytearray.h:471
extern uint64_t Scaleform_GFx_AS3_Value_GetUndefined(void);
extern void Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_writeUnsignedInt_Value(uint64_t, uint64_t, uint64_t);

void Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_writeUnsignedInt_AS3_Obj_Display_All(uint64_t self,uint32_t value)
{
  uint64_t undefined;

  undefined = Scaleform_GFx_AS3_Value_GetUndefined();
  Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_writeUnsignedInt_Value((uint64_t)(self), (uint64_t)(undefined), (uint64_t)(value));
  return;
}

// @f4 0x142265050  Scaleform/gfx/as3/obj/display/as3_obj_display_displayobject.cpp:841
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_xGet {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace Scaleform {
namespace GFx {

class DisplayObject
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual void unknown0a8();
    virtual double unknown0b0();
};

}
}

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Instances {
namespace fl_display {

class DisplayObject
{
public:
    uint8_t unknown000[0x60];
    Scaleform::GFx::DisplayObject* pDispObj;
};

}
}
}
}
}

void Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_xGet(Scaleform::GFx::AS3::Instances::fl_display::DisplayObject* const object, double& result)
{
    result = object->pDispObj->unknown0b0();
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_xGet

// @f4 0x142265070  Scaleform/gfx/as3/obj/display/as3_obj_display_displayobject.cpp:849
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_xSet {
struct Object;
struct Operations
{
    void* preceding[21];
    void (*set)(Object*, double);
};
struct Object { Operations* operations; };
struct Binding { unsigned char unknown[0x60]; Object* target; };

void Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_xSet(Binding* self, void*, double value)
{
    Object* target = self->target;
    target->operations->set(target, value);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_xSet

// @f4 0x142265090  Scaleform/gfx/as3/obj/display/as3_obj_display_displayobject.cpp:858
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_yGet {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace Scaleform {
namespace GFx {

class DisplayObject
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual void unknown0a8();
    virtual void unknown0b0();
    virtual void unknown0b8();
    virtual double unknown0c0();
};

}
}

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Instances {
namespace fl_display {

class DisplayObject
{
public:
    uint8_t unknown000[0x60];
    Scaleform::GFx::DisplayObject* pDispObj;
};

}
}
}
}
}

void Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_yGet(Scaleform::GFx::AS3::Instances::fl_display::DisplayObject* const object, double& result)
{
    result = object->pDispObj->unknown0c0();
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_yGet

// @f4 0x1422650b0  Scaleform/gfx/as3/obj/display/as3_obj_display_displayobject.cpp:866
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_ySet {
struct Object;
struct Operations
{
    void* preceding[23];
    void (*set)(Object*, double);
};
struct Object { Operations* operations; };
struct Binding { unsigned char unknown[0x60]; Object* target; };

void Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_ySet(Binding* self, void*, double value)
{
    Object* target = self->target;
    target->operations->set(target, value);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_ySet

// @f4 0x1422650d0  Scaleform/gfx/as3/obj/display/as3_obj_display_displayobject.cpp:875
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_zGet {
extern double real_3fa999999999999a;

// Interface whose slot 26 (0xd0) returns the object's z value.
class DisplayObjectBase {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual double v26();
};

// src: PC_PDB_2019 0x1422650d0 (DisplayObject::zGet)
struct LocalDisplayObject {
    unsigned char pad00[0x60];
    DisplayObjectBase* pDispObj;
};

void Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_zGet(LocalDisplayObject* self, double& result)
{
    result = self->pDispObj->v26() * real_3fa999999999999a;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_zGet

// @f4 0x142265100  Scaleform/gfx/as3/obj/display/as3_obj_display_displayobject.cpp:883
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_zSet {
namespace Scaleform {
namespace GFx {

// The object on the stage that belongs to the ActionScript object.
class DisplayObjectBase
{
public:
    virtual void unkSlot00(); virtual void unkSlot01(); virtual void unkSlot02(); virtual void unkSlot03();
    virtual void unkSlot04(); virtual void unkSlot05(); virtual void unkSlot06(); virtual void unkSlot07();
    virtual void unkSlot08(); virtual void unkSlot09(); virtual void unkSlot0A(); virtual void unkSlot0B();
    virtual void unkSlot0C(); virtual void unkSlot0D(); virtual void unkSlot0E(); virtual void unkSlot0F();
    virtual void unkSlot10(); virtual void unkSlot11(); virtual void unkSlot12(); virtual void unkSlot13();
    virtual void unkSlot14(); virtual void unkSlot15(); virtual void unkSlot16(); virtual void unkSlot17();
    virtual void unkSlot18();
    virtual void SetZ(double z);     // slot 25
};

// The renderer counts in twips, 20 to the pixel.
inline double PixelsToTwips(double pixels)
{
    return pixels * 20.0;
}

namespace AS3 {

class Value;

namespace Instances {
namespace fl_display {

class DisplayObject
{
public:
    void zSet(const Value& result, double value);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58;
    DisplayObjectBase* pDispObj;
};

// src: STRING "z" (property setter of the ActionScript class flash.display.DisplayObject)
void DisplayObject::zSet(const Value&, double value)
{
    pDispObj->SetZ(PixelsToTwips(value));
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_zSet

// @f4 0x142b1d9a0  Scaleform/kernel/sf_hash.h:1209
// A 3x3 rotation matrix stored as three padded rows.  src: modding community (NiMatrix3)
struct NiMatrix3 {
    float entry[3][4];
};

extern NiMatrix3 Scaleform_Render_Matrix3x4_float_Identity;

// Sets the global matrix to identity.
void init_Scaleform_Render_Matrix3x4_float_Identity_AS3_Obj_Display_All()
{
    memset(&Scaleform_Render_Matrix3x4_float_Identity, 0, sizeof(Scaleform_Render_Matrix3x4_float_Identity));
    Scaleform_Render_Matrix3x4_float_Identity.entry[0][0] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity.entry[1][1] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity.entry[2][2] = 1.0f;
}

// @f4 0x142b1d9e0  Scaleform/gfx/as3/obj/display/as3_obj_display_bitmap.cpp:41
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Bitmap_2 {
class Handler : public HandlerBaseA, public HandlerBaseB {
public:
    void Scaleform_GFx_AS3_Instances_fl_display_Bitmap_pixelSnappingGet();
};

extern void (Handler::*Scaleform_GFx_AS3_ThunkFunc0_Method_Bitmap_2)();

void init_Scaleform_GFx_AS3_ThunkFunc0_Method_Bitmap_2()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_Bitmap_2 = &Handler::Scaleform_GFx_AS3_Instances_fl_display_Bitmap_pixelSnappingGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Bitmap_2

// @f4 0x142b1da10  Scaleform/gfx/as3/obj/display/as3_obj_display_bitmap.cpp:43
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Bitmap_4 {
class Handler : public HandlerBaseA, public HandlerBaseB {
public:
    void Scaleform_GFx_AS3_Instances_fl_display_Bitmap_smoothingGet();
};

extern void (Handler::*Scaleform_GFx_AS3_ThunkFunc0_Method_Bitmap_4)();

void init_Scaleform_GFx_AS3_ThunkFunc0_Method_Bitmap_4()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_Bitmap_4 = &Handler::Scaleform_GFx_AS3_Instances_fl_display_Bitmap_smoothingGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Bitmap_4

// @f4 0x142b1da40  Scaleform/gfx/as3/obj/display/as3_obj_display_bitmap.cpp:39
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Bitmap_BitmapData {
// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_display_Bitmap_bitmapDataGet_SPtr();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_Bitmap_BitmapData)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_Bitmap_BitmapData()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_Bitmap_BitmapData = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_display_Bitmap_bitmapDataGet_SPtr;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Bitmap_BitmapData

// @f4 0x142b1da70  Scaleform/gfx/as3/obj/display/as3_obj_display_bitmapdata.cpp:177
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_BitmapData_Rectangle {
struct Value_Scaleform_GFx_AS3_ThunkFunc0_Method_BitmapData_Rectangle_at_8 {
    Value_Scaleform_GFx_AS3_ThunkFunc0_Method_BitmapData_Rectangle_at_8() : value(0) {}
    uint32_t value;
    uint32_t unk04;
};

struct Entry_Scaleform_GFx_AS3_ThunkFunc0_Method_BitmapData_Rectangle {
    Entry_Scaleform_GFx_AS3_ThunkFunc0_Method_BitmapData_Rectangle(void* fn) : fn(fn) {}
    void* fn;
    Value_Scaleform_GFx_AS3_ThunkFunc0_Method_BitmapData_Rectangle_at_8 v;
};

void Scaleform_GFx_AS3_Instances_fl_display_BitmapData_rectGet_SPtr();
extern Entry_Scaleform_GFx_AS3_ThunkFunc0_Method_BitmapData_Rectangle Scaleform_GFx_AS3_ThunkFunc0_Method_BitmapData_Rectangle;

void init_Scaleform_GFx_AS3_ThunkFunc0_Method_BitmapData_Rectangle()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_BitmapData_Rectangle = Entry_Scaleform_GFx_AS3_ThunkFunc0_Method_BitmapData_Rectangle((void*)&Scaleform_GFx_AS3_Instances_fl_display_BitmapData_rectGet_SPtr);
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_BitmapData_Rectangle

// @f4 0x142b1daa0  Scaleform/gfx/as3/obj/display/as3_obj_display_bitmapdata.cpp:178
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_BitmapData_2 {
// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_display_BitmapData_transparentGet();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_BitmapData_2)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_BitmapData_2()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_BitmapData_2 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_display_BitmapData_transparentGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_BitmapData_2

// @f4 0x142b1dad0  Scaleform/gfx/as3/obj/display/as3_obj_display_bitmapdata.cpp:179
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_BitmapData_3 {
// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_display_BitmapData_widthGet();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_BitmapData_3)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_BitmapData_3()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_BitmapData_3 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_display_BitmapData_widthGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_BitmapData_3

// @f4 0x142b1db00  Scaleform/gfx/as3/obj/display/as3_obj_display_bitmapdata.cpp:181
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_BitmapData_5 {
// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_display_BitmapData_clone_SPtr();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_BitmapData_5)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_BitmapData_5()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_BitmapData_5 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_display_BitmapData_clone_SPtr;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_BitmapData_5

// @f4 0x142b1db30  Scaleform/gfx/as3/obj/display/as3_obj_display_bitmapdata.cpp:186
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_BitmapData_10 {
// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_display_BitmapData_dispose();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_BitmapData_10)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_BitmapData_10()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_BitmapData_10 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_display_BitmapData_dispose;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_BitmapData_10

// @f4 0x142b1db60  Scaleform/gfx/as3/obj/display/as3_obj_display_bitmapdata.cpp:176
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_BitmapData_long {
// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_display_BitmapData_heightGet();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_BitmapData_long)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_BitmapData_long()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_BitmapData_long = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_display_BitmapData_heightGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_BitmapData_long

// @f4 0x142b1db90  Scaleform/gfx/as3/obj/display/as3_obj_display_bitmapdata.cpp:198
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_BitmapData_22 {
class Handler : public HandlerBaseA, public HandlerBaseB {
public:
    void Scaleform_GFx_AS3_Instances_fl_display_BitmapData_lock();
};

extern void (Handler::*Scaleform_GFx_AS3_ThunkFunc0_Method_BitmapData_22)();

void init_Scaleform_GFx_AS3_ThunkFunc0_Method_BitmapData_22()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_BitmapData_22 = &Handler::Scaleform_GFx_AS3_Instances_fl_display_BitmapData_lock;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_BitmapData_22

// @f4 0x142b1dbc0  Scaleform/gfx/as3/obj/display/as3_obj_display_displayobject.cpp:116
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_DisplayObject_2 {
// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_alphaGet();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_DisplayObject_2)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_DisplayObject_2()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_DisplayObject_2 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_alphaGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_DisplayObject_2

// @f4 0x142b1dbf0  Scaleform/gfx/as3/obj/display/as3_obj_display_displayobject.cpp:118
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_DisplayObject_4 {
// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_blendModeGet();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_DisplayObject_4)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_DisplayObject_4()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_DisplayObject_4 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_blendModeGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_DisplayObject_4

// @f4 0x142b1dc20  Scaleform/gfx/as3/obj/display/as3_obj_display_displayobject.cpp:120
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_DisplayObject_6 {
// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_cacheAsBitmapGet();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_DisplayObject_6)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_DisplayObject_6()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_DisplayObject_6 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_cacheAsBitmapGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_DisplayObject_6

// @f4 0x142b1dc50  Scaleform/gfx/as3/obj/display/as3_obj_display_displayobject.cpp:122
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_8_Array {
// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_filtersGet_SPtr();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_8_Array)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_8_Array()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_8_Array = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_filtersGet_SPtr;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_8_Array

// @f4 0x142b1dc80  Scaleform/gfx/as3/obj/display/as3_obj_display_displayobject.cpp:124
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_DisplayObject_10 {
// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_heightGet();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_DisplayObject_10)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_DisplayObject_10()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_DisplayObject_10 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_heightGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_DisplayObject_10

// @f4 0x142b1dcb0  Scaleform/gfx/as3/obj/display/as3_obj_display_displayobject.cpp:114
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_accessibility {
class Handler : public HandlerBaseA, public HandlerBaseB {
public:
    void Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_accessibilityPropertiesGet();
};

extern void (Handler::*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_accessibility)();

void init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_accessibility()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_fl_accessibility = &Handler::Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_accessibilityPropertiesGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_accessibility

// @f4 0x142b1dce0  Scaleform/gfx/as3/obj/display/as3_obj_display_displayobject.cpp:130
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_DisplayObject_16 {


// Handler class with two bases, so its member-function pointers carry a this adjustment.
struct DualBaseHandler : HandlerBaseA, HandlerBaseB
{
    void Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_mouseYGet();
};

typedef void (DualBaseHandler::*HandlerMethod)();

extern HandlerMethod Scaleform_GFx_AS3_ThunkFunc0_Method_DisplayObject_16;

// Dynamic initializer: points the handler method at its implementation.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_DisplayObject_16()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_DisplayObject_16 = &DualBaseHandler::Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_mouseYGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_DisplayObject_16

// @f4 0x142b1dd10  Scaleform/gfx/as3/obj/display/as3_obj_display_displayobject.cpp:131
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_DisplayObject_17 {
// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_nameGet();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_DisplayObject_17)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_DisplayObject_17()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_DisplayObject_17 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_nameGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_DisplayObject_17

// @f4 0x142b1dd40  Scaleform/gfx/as3/obj/display/as3_obj_display_displayobject.cpp:133
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_19_Object {
class Handler : public HandlerBaseA, public HandlerBaseB {
public:
    void Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_opaqueBackgroundGet();
};

extern void (Handler::*Scaleform_GFx_AS3_ThunkFunc0_Method_19_Object)();

void init_Scaleform_GFx_AS3_ThunkFunc0_Method_19_Object()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_19_Object = &Handler::Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_opaqueBackgroundGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_19_Object

// @f4 0x142b1dd70  Scaleform/gfx/as3/obj/display/as3_obj_display_displayobject.cpp:135
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_21_DisplayObjectContainer {
// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_parentGet_SPtr();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_21_DisplayObjectContainer)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_21_DisplayObjectContainer()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_21_DisplayObjectContainer = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_parentGet_SPtr;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_21_DisplayObjectContainer

// @f4 0x142b1dda0  Scaleform/gfx/as3/obj/display/as3_obj_display_displayobject.cpp:136
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_DisplayObject_22 {
// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_rootGet();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_DisplayObject_22)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_DisplayObject_22()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_DisplayObject_22 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_rootGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_DisplayObject_22

// @f4 0x142b1ddd0  Scaleform/gfx/as3/obj/display/as3_obj_display_displayobject.cpp:137
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_DisplayObject_23 {
// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_rotationGet();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_DisplayObject_23)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_DisplayObject_23()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_DisplayObject_23 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_rotationGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_DisplayObject_23

// @f4 0x142b1de00  Scaleform/gfx/as3/obj/display/as3_obj_display_displayobject.cpp:139
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_DisplayObject_25 {
// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_rotationXGet();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_DisplayObject_25)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_DisplayObject_25()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_DisplayObject_25 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_rotationXGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_DisplayObject_25

// @f4 0x142b1de30  Scaleform/gfx/as3/obj/display/as3_obj_display_displayobject.cpp:141
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_DisplayObject_27 {
// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_rotationYGet();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_DisplayObject_27)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_DisplayObject_27()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_DisplayObject_27 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_rotationYGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_DisplayObject_27

// @f4 0x142b1de60  Scaleform/gfx/as3/obj/display/as3_obj_display_displayobject.cpp:143
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_DisplayObject_29 {
// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_rotationZGet();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_DisplayObject_29)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_DisplayObject_29()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_DisplayObject_29 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_rotationZGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_DisplayObject_29

// @f4 0x142b1de90  Scaleform/gfx/as3/obj/display/as3_obj_display_displayobject.cpp:145
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_31_Rectangle {
// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_scale9GridGet_SPtr();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_31_Rectangle)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_31_Rectangle()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_31_Rectangle = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_scale9GridGet_SPtr;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_31_Rectangle

// @f4 0x142b1dec0  Scaleform/gfx/as3/obj/display/as3_obj_display_displayobject.cpp:147
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_DisplayObject_33 {
// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_scaleXGet();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_DisplayObject_33)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_DisplayObject_33()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_DisplayObject_33 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_scaleXGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_DisplayObject_33

// @f4 0x142b1def0  Scaleform/gfx/as3/obj/display/as3_obj_display_displayobject.cpp:149
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_DisplayObject_35 {
// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_scaleYGet();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_DisplayObject_35)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_DisplayObject_35()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_DisplayObject_35 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_scaleYGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_DisplayObject_35

// @f4 0x142b1df20  Scaleform/gfx/as3/obj/display/as3_obj_display_displayobject.cpp:151
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_DisplayObject_37 {
// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_scaleZGet();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_DisplayObject_37)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_DisplayObject_37()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_DisplayObject_37 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_scaleZGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_DisplayObject_37

// @f4 0x142b1df50  Scaleform/gfx/as3/obj/display/as3_obj_display_displayobject.cpp:153
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_39_Rectangle {
// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_scrollRectGet_SPtr();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_39_Rectangle)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_39_Rectangle()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_39_Rectangle = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_scrollRectGet_SPtr;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_39_Rectangle

// @f4 0x142b1df80  Scaleform/gfx/as3/obj/display/as3_obj_display_displayobject.cpp:155
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_41_Stage {
// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_stageGet_SPtr();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_41_Stage)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_41_Stage()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_41_Stage = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_stageGet_SPtr;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_41_Stage

// @f4 0x142b1dfb0  Scaleform/gfx/as3/obj/display/as3_obj_display_displayobject.cpp:156
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_42_Transform {
// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_transformGet_SPtr();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_42_Transform)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_42_Transform()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_42_Transform = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_transformGet_SPtr;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_42_Transform

// @f4 0x142b1dfe0  Scaleform/gfx/as3/obj/display/as3_obj_display_displayobject.cpp:158
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_DisplayObject_44 {
// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_visibleGet();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_DisplayObject_44)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_DisplayObject_44()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_DisplayObject_44 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_visibleGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_DisplayObject_44

// @f4 0x142b1e010  Scaleform/gfx/as3/obj/display/as3_obj_display_displayobject.cpp:160
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_DisplayObject_46 {
// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_widthGet();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_DisplayObject_46)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_DisplayObject_46()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_DisplayObject_46 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_widthGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_DisplayObject_46

// @f4 0x142b1e040  Scaleform/gfx/as3/obj/display/as3_obj_display_displayobject.cpp:162
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_DisplayObject_48 {
// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_xGet();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_DisplayObject_48)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_DisplayObject_48()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_DisplayObject_48 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_xGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_DisplayObject_48

// @f4 0x142b1e070  Scaleform/gfx/as3/obj/display/as3_obj_display_displayobject.cpp:164
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_DisplayObject_50 {
// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_yGet();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_DisplayObject_50)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_DisplayObject_50()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_DisplayObject_50 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_yGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_DisplayObject_50

// @f4 0x142b1e0a0  Scaleform/gfx/as3/obj/display/as3_obj_display_displayobject.cpp:166
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_DisplayObject_52 {
// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_zGet();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_DisplayObject_52)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_DisplayObject_52()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_DisplayObject_52 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_zGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_DisplayObject_52

// @f4 0x142b1e0d0  Scaleform/gfx/as3/obj/display/as3_obj_display_displayobject.cpp:126
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_12_LoaderInfo {
// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_loaderInfoGet_SPtr();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_12_LoaderInfo)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_12_LoaderInfo()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_12_LoaderInfo = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_loaderInfoGet_SPtr;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_12_LoaderInfo

// @f4 0x142b1e100  Scaleform/gfx/as3/obj/display/as3_obj_display_displayobject.cpp:127
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_DisplayObject_13 {
// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_maskGet();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_DisplayObject_13)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_DisplayObject_13()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_DisplayObject_13 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_maskGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_DisplayObject_13

// @f4 0x142b1e130  Scaleform/gfx/as3/obj/display/as3_obj_display_displayobject.cpp:129
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_DisplayObject_15 {
// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_mouseXGet();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_DisplayObject_15)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_DisplayObject_15()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_DisplayObject_15 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_mouseXGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_DisplayObject_15

// @f4 0x142b1e160  Scaleform/gfx/as3/obj/display/as3_obj_display_displayobjectcontainer.cpp:74
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_DisplayObjectContainer_long {
class Handler : public HandlerBaseA, public HandlerBaseB {
public:
    void Scaleform_GFx_AS3_Instances_fl_display_DisplayObjectContainer_numChildrenGet();
};

extern void (Handler::*Scaleform_GFx_AS3_ThunkFunc0_Method_DisplayObjectContainer_long)();

void init_Scaleform_GFx_AS3_ThunkFunc0_Method_DisplayObjectContainer_long()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_DisplayObjectContainer_long = &Handler::Scaleform_GFx_AS3_Instances_fl_display_DisplayObjectContainer_numChildrenGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_DisplayObjectContainer_long

// @f4 0x142b1e190  Scaleform/gfx/as3/obj/display/as3_obj_display_displayobjectcontainer.cpp:75
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_DisplayObjectContainer_3 {
class Handler : public HandlerBaseA, public HandlerBaseB {
public:
    void Scaleform_GFx_AS3_Instances_fl_display_DisplayObjectContainer_tabChildrenGet();
};

extern void (Handler::*Scaleform_GFx_AS3_ThunkFunc0_Method_DisplayObjectContainer_3)();

void init_Scaleform_GFx_AS3_ThunkFunc0_Method_DisplayObjectContainer_3()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_DisplayObjectContainer_3 = &Handler::Scaleform_GFx_AS3_Instances_fl_display_DisplayObjectContainer_tabChildrenGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_DisplayObjectContainer_3

// @f4 0x142b1e1c0  Scaleform/gfx/as3/obj/display/as3_obj_display_displayobjectcontainer.cpp:77
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_DisplayObjectContainer_TextSnapshot {
// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_display_DisplayObjectContainer_textSnapshotGet_SPtr();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_DisplayObjectContainer_TextSnapshot)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_DisplayObjectContainer_TextSnapshot()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_DisplayObjectContainer_TextSnapshot = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_display_DisplayObjectContainer_textSnapshotGet_SPtr;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_DisplayObjectContainer_TextSnapshot

// @f4 0x142b1e1f0  Scaleform/gfx/as3/obj/display/as3_obj_display_displayobjectcontainer.cpp:72
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_DisplayObjectContainer_0 {
class Handler : public HandlerBaseA, public HandlerBaseB {
public:
    void Scaleform_GFx_AS3_Instances_fl_display_DisplayObjectContainer_mouseChildrenGet();
};

extern void (Handler::*Scaleform_GFx_AS3_ThunkFunc0_Method_DisplayObjectContainer_0)();

void init_Scaleform_GFx_AS3_ThunkFunc0_Method_DisplayObjectContainer_0()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_DisplayObjectContainer_0 = &Handler::Scaleform_GFx_AS3_Instances_fl_display_DisplayObjectContainer_mouseChildrenGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_DisplayObjectContainer_0

// @f4 0x142b1e220  Scaleform/gfx/as3/obj/display/as3_obj_display_framelabel.cpp:34
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_FrameLabel_1 {
// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_display_FrameLabel_nameGet();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_FrameLabel_1)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_FrameLabel_1()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_FrameLabel_1 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_display_FrameLabel_nameGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_FrameLabel_1

// @f4 0x142b1e250  Scaleform/gfx/as3/obj/display/as3_obj_display_framelabel.cpp:33
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_FrameLabel_long {
class Handler : public HandlerBaseA, public HandlerBaseB {
public:
    void Scaleform_GFx_AS3_Instances_fl_display_FrameLabel_frameGet();
};

extern void (Handler::*Scaleform_GFx_AS3_ThunkFunc0_Method_FrameLabel_long)();

void init_Scaleform_GFx_AS3_ThunkFunc0_Method_FrameLabel_long()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_FrameLabel_long = &Handler::Scaleform_GFx_AS3_Instances_fl_display_FrameLabel_frameGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_FrameLabel_long

// @f4 0x142b1e280  Scaleform/gfx/as3/obj/display/as3_obj_display_graphics.cpp:87
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Graphics_3 {
// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_display_Graphics_clear();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_Graphics_3)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_Graphics_3()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_Graphics_3 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_display_Graphics_clear;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Graphics_3

// @f4 0x142b1e2b0  Scaleform/gfx/as3/obj/display/as3_obj_display_graphics.cpp:96
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Graphics_12 {
// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_display_Graphics_endFill();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_Graphics_12)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_Graphics_12()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_Graphics_12 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_display_Graphics_endFill;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Graphics_12

// @f4 0x142b1e2e0  Scaleform/gfx/as3/obj/display/as3_obj_display_graphicspath.cpp:39
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_GraphicsPath {
// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_display_GraphicsPath_windingGet();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_GraphicsPath)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_GraphicsPath()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_GraphicsPath = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_display_GraphicsPath_windingGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_GraphicsPath

// @f4 0x142b1e310  Scaleform/gfx/as3/obj/display/as3_obj_display_interactiveobject.cpp:46
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_InteractiveObject_2 {
// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_display_InteractiveObject_doubleClickEnabledGet();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_InteractiveObject_2)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_InteractiveObject_2()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_InteractiveObject_2 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_display_InteractiveObject_doubleClickEnabledGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_InteractiveObject_2

// @f4 0x142b1e340  Scaleform/gfx/as3/obj/display/as3_obj_display_interactiveobject.cpp:48
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_InteractiveObject_4 {
// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_display_InteractiveObject_focusRectGet();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_InteractiveObject_4)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_InteractiveObject_4()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_InteractiveObject_4 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_display_InteractiveObject_focusRectGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_InteractiveObject_4

// @f4 0x142b1e370  Scaleform/gfx/as3/obj/display/as3_obj_display_interactiveobject.cpp:50
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_InteractiveObject_6 {
class Handler : public HandlerBaseA, public HandlerBaseB {
public:
    void Scaleform_GFx_AS3_Instances_fl_display_InteractiveObject_mouseEnabledGet();
};

extern void (Handler::*Scaleform_GFx_AS3_ThunkFunc0_Method_InteractiveObject_6)();

void init_Scaleform_GFx_AS3_ThunkFunc0_Method_InteractiveObject_6()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_InteractiveObject_6 = &Handler::Scaleform_GFx_AS3_Instances_fl_display_InteractiveObject_mouseEnabledGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_InteractiveObject_6

// @f4 0x142b1e3a0  Scaleform/gfx/as3/obj/display/as3_obj_display_interactiveobject.cpp:52
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_InteractiveObject_8 {
class Handler : public HandlerBaseA, public HandlerBaseB {
public:
    void Scaleform_GFx_AS3_Instances_fl_display_InteractiveObject_tabEnabledGet();
};

extern void (Handler::*Scaleform_GFx_AS3_ThunkFunc0_Method_InteractiveObject_8)();

void init_Scaleform_GFx_AS3_ThunkFunc0_Method_InteractiveObject_8()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_InteractiveObject_8 = &Handler::Scaleform_GFx_AS3_Instances_fl_display_InteractiveObject_tabEnabledGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_InteractiveObject_8

// @f4 0x142b1e3d0  Scaleform/gfx/as3/obj/display/as3_obj_display_interactiveobject.cpp:54
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_InteractiveObject_10 {
class Handler : public HandlerBaseA, public HandlerBaseB {
public:
    void Scaleform_GFx_AS3_Instances_fl_display_InteractiveObject_tabIndexGet();
};

extern void (Handler::*Scaleform_GFx_AS3_ThunkFunc0_Method_InteractiveObject_10)();

void init_Scaleform_GFx_AS3_ThunkFunc0_Method_InteractiveObject_10()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_InteractiveObject_10 = &Handler::Scaleform_GFx_AS3_Instances_fl_display_InteractiveObject_tabIndexGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_InteractiveObject_10

// @f4 0x142b1e400  Scaleform/gfx/as3/obj/display/as3_obj_display_interactiveobject.cpp:44
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_InteractiveObject_Object {
// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_display_InteractiveObject_contextMenuGet();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_InteractiveObject_Object)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_InteractiveObject_Object()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_InteractiveObject_Object = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_display_InteractiveObject_contextMenuGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_InteractiveObject_Object

// @f4 0x142b1e430  Scaleform/gfx/as3/obj/display/as3_obj_display_loader.cpp:60
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Loader_LoaderInfo {
// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_display_Loader_contentLoaderInfoGet_SPtr();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_Loader_LoaderInfo)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_Loader_LoaderInfo()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_Loader_LoaderInfo = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_display_Loader_contentLoaderInfoGet_SPtr;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Loader_LoaderInfo

// @f4 0x142b1e460  Scaleform/gfx/as3/obj/display/as3_obj_display_loader.cpp:61
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Loader_2 {
class Handler : public HandlerBaseA, public HandlerBaseB {
public:
    void Scaleform_GFx_AS3_Instances_fl_display_Loader_close();
};

extern void (Handler::*Scaleform_GFx_AS3_ThunkFunc0_Method_Loader_2)();

void init_Scaleform_GFx_AS3_ThunkFunc0_Method_Loader_2()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_Loader_2 = &Handler::Scaleform_GFx_AS3_Instances_fl_display_Loader_close;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Loader_2

// @f4 0x142b1e490  Scaleform/gfx/as3/obj/display/as3_obj_display_loader.cpp:64
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Loader_5 {
class Handler : public HandlerBaseA, public HandlerBaseB {
public:
    void Scaleform_GFx_AS3_Instances_fl_display_Loader_unload();
};

extern void (Handler::*Scaleform_GFx_AS3_ThunkFunc0_Method_Loader_5)();

void init_Scaleform_GFx_AS3_ThunkFunc0_Method_Loader_5()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_Loader_5 = &Handler::Scaleform_GFx_AS3_Instances_fl_display_Loader_unload;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Loader_5

// @f4 0x142b1e4c0  Scaleform/gfx/as3/obj/display/as3_obj_display_loader.cpp:59
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Loader_DisplayObject {
// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_display_Loader_contentGet_SPtr();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_Loader_DisplayObject)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_Loader_DisplayObject()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_Loader_DisplayObject = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_display_Loader_contentGet_SPtr;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Loader_DisplayObject

// @f4 0x142b1e4f0  Scaleform/gfx/as3/obj/display/as3_obj_display_loaderinfo.cpp:67
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_LoaderInfo_ApplicationDomain {
// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_display_LoaderInfo_applicationDomainGet_SPtr();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_LoaderInfo_ApplicationDomain)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_LoaderInfo_ApplicationDomain()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_LoaderInfo_ApplicationDomain = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_display_LoaderInfo_applicationDomainGet_SPtr;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_LoaderInfo_ApplicationDomain

// @f4 0x142b1e520  Scaleform/gfx/as3/obj/display/as3_obj_display_loaderinfo.cpp:68
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_LoaderInfo_ByteArray {
class Handler : public HandlerBaseA, public HandlerBaseB {
public:
    void Scaleform_GFx_AS3_Instances_fl_display_LoaderInfo_bytesGet();
};

extern void (Handler::*Scaleform_GFx_AS3_ThunkFunc0_Method_LoaderInfo_ByteArray)();

void init_Scaleform_GFx_AS3_ThunkFunc0_Method_LoaderInfo_ByteArray()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_LoaderInfo_ByteArray = &Handler::Scaleform_GFx_AS3_Instances_fl_display_LoaderInfo_bytesGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_LoaderInfo_ByteArray

// @f4 0x142b1e550  Scaleform/gfx/as3/obj/display/as3_obj_display_loaderinfo.cpp:69
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_LoaderInfo_3 {
// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_display_LoaderInfo_bytesLoadedGet();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_LoaderInfo_3)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_LoaderInfo_3()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_LoaderInfo_3 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_display_LoaderInfo_bytesLoadedGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_LoaderInfo_3

// @f4 0x142b1e580  Scaleform/gfx/as3/obj/display/as3_obj_display_loaderinfo.cpp:70
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_LoaderInfo_4 {
// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_display_LoaderInfo_bytesTotalGet();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_LoaderInfo_4)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_LoaderInfo_4()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_LoaderInfo_4 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_display_LoaderInfo_bytesTotalGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_LoaderInfo_4

// @f4 0x142b1e5b0  Scaleform/gfx/as3/obj/display/as3_obj_display_loaderinfo.cpp:71
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_LoaderInfo_5 {
class Handler : public HandlerBaseA, public HandlerBaseB {
public:
    void Scaleform_GFx_AS3_Instances_fl_display_LoaderInfo_childAllowsParentGet();
};

extern void (Handler::*Scaleform_GFx_AS3_ThunkFunc0_Method_LoaderInfo_5)();

void init_Scaleform_GFx_AS3_ThunkFunc0_Method_LoaderInfo_5()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_LoaderInfo_5 = &Handler::Scaleform_GFx_AS3_Instances_fl_display_LoaderInfo_childAllowsParentGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_LoaderInfo_5

// @f4 0x142b1e5e0  Scaleform/gfx/as3/obj/display/as3_obj_display_loaderinfo.cpp:72
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_LoaderInfo_6_Object {
class Handler : public HandlerBaseA, public HandlerBaseB {
public:
    void Scaleform_GFx_AS3_Instances_fl_display_LoaderInfo_childSandboxBridgeGet();
};

extern void (Handler::*Scaleform_GFx_AS3_ThunkFunc0_Method_LoaderInfo_6_Object)();

void init_Scaleform_GFx_AS3_ThunkFunc0_Method_LoaderInfo_6_Object()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_LoaderInfo_6_Object = &Handler::Scaleform_GFx_AS3_Instances_fl_display_LoaderInfo_childSandboxBridgeGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_LoaderInfo_6_Object

// @f4 0x142b1e610  Scaleform/gfx/as3/obj/display/as3_obj_display_loaderinfo.cpp:74
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_LoaderInfo_8 {
// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_display_LoaderInfo_contentGet_SPtr();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_LoaderInfo_8)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_LoaderInfo_8()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_LoaderInfo_8 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_display_LoaderInfo_contentGet_SPtr;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_LoaderInfo_8

// @f4 0x142b1e640  Scaleform/gfx/as3/obj/display/as3_obj_display_loaderinfo.cpp:75
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_LoaderInfo_9 {
struct CallbackReceiver
{
    virtual void OnEvent();
};

struct EventSource
{
    virtual void RegisterEvents();
};

struct EventArguments;

struct EventHandler : CallbackReceiver, EventSource
{
    void Scaleform_GFx_AS3_Instances_fl_display_LoaderInfo_contentTypeGet(EventArguments& arguments);
};

typedef void (EventHandler::*EventCallback)(EventArguments&);
extern EventCallback Scaleform_GFx_AS3_ThunkFunc0_Method_LoaderInfo_9;

void init_Scaleform_GFx_AS3_ThunkFunc0_Method_LoaderInfo_9()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_LoaderInfo_9 = &EventHandler::Scaleform_GFx_AS3_Instances_fl_display_LoaderInfo_contentTypeGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_LoaderInfo_9

// @f4 0x142b1e670  Scaleform/gfx/as3/obj/display/as3_obj_display_loaderinfo.cpp:76
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_LoaderInfo_10 {
struct HandlerBase
{
    uint64_t baseData;
};

struct HandlerInterface
{
    uint64_t interfaceData;
};

// An event handler with two bases, so its member-function pointers carry a this-adjustment.
struct EventHandler : HandlerBase, HandlerInterface
{
    void Scaleform_GFx_AS3_Instances_fl_display_LoaderInfo_frameRateGet();
};

// The registered handler entry point.
extern void (EventHandler::*Scaleform_GFx_AS3_ThunkFunc0_Method_LoaderInfo_10)();

// Static initializer: binds the handler entry point.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_LoaderInfo_10()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_LoaderInfo_10 = &EventHandler::Scaleform_GFx_AS3_Instances_fl_display_LoaderInfo_frameRateGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_LoaderInfo_10

// @f4 0x142b1e6a0  Scaleform/gfx/as3/obj/display/as3_obj_display_loaderinfo.cpp:66
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_LoaderInfo_ulong {
class Handler : public HandlerBaseA, public HandlerBaseB {
public:
    void Scaleform_GFx_AS3_Instances_fl_display_LoaderInfo_actionScriptVersionGet();
};

extern void (Handler::*Scaleform_GFx_AS3_ThunkFunc0_Method_LoaderInfo_ulong)();

void init_Scaleform_GFx_AS3_ThunkFunc0_Method_LoaderInfo_ulong()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_LoaderInfo_ulong = &Handler::Scaleform_GFx_AS3_Instances_fl_display_LoaderInfo_actionScriptVersionGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_LoaderInfo_ulong

// @f4 0x142b1e6d0  Scaleform/gfx/as3/obj/display/as3_obj_display_loaderinfo.cpp:82
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_LoaderInfo_16_Object {
class Handler : public HandlerBaseA, public HandlerBaseB {
public:
    void Scaleform_GFx_AS3_Instances_fl_display_LoaderInfo_parentSandboxBridgeGet();
};

extern void (Handler::*Scaleform_GFx_AS3_ThunkFunc0_Method_LoaderInfo_16_Object)();

void init_Scaleform_GFx_AS3_ThunkFunc0_Method_LoaderInfo_16_Object()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_LoaderInfo_16_Object = &Handler::Scaleform_GFx_AS3_Instances_fl_display_LoaderInfo_parentSandboxBridgeGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_LoaderInfo_16_Object

// @f4 0x142b1e700  Scaleform/gfx/as3/obj/display/as3_obj_display_loaderinfo.cpp:84
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_LoaderInfo_18 {
class Handler : public HandlerBaseA, public HandlerBaseB {
public:
    void Scaleform_GFx_AS3_Instances_fl_display_LoaderInfo_sameDomainGet();
};

extern void (Handler::*Scaleform_GFx_AS3_ThunkFunc0_Method_LoaderInfo_18)();

void init_Scaleform_GFx_AS3_ThunkFunc0_Method_LoaderInfo_18()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_LoaderInfo_18 = &Handler::Scaleform_GFx_AS3_Instances_fl_display_LoaderInfo_sameDomainGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_LoaderInfo_18

// @f4 0x142b1e730  Scaleform/gfx/as3/obj/display/as3_obj_display_loaderinfo.cpp:85
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_EventDispatcher {
class Handler : public HandlerBaseA, public HandlerBaseB {
public:
    void Scaleform_GFx_AS3_Instances_fl_display_LoaderInfo_sharedEventsGet();
};

extern void (Handler::*Scaleform_GFx_AS3_ThunkFunc0_Method_EventDispatcher)();

void init_Scaleform_GFx_AS3_ThunkFunc0_Method_EventDispatcher()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_EventDispatcher = &Handler::Scaleform_GFx_AS3_Instances_fl_display_LoaderInfo_sharedEventsGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_EventDispatcher

// @f4 0x142b1e760  Scaleform/gfx/as3/obj/display/as3_obj_display_loaderinfo.cpp:86
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_LoaderInfo_20 {
// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_display_LoaderInfo_swfVersionGet();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_LoaderInfo_20)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_LoaderInfo_20()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_LoaderInfo_20 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_display_LoaderInfo_swfVersionGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_LoaderInfo_20

// @f4 0x142b1e790  Scaleform/gfx/as3/obj/display/as3_obj_display_loaderinfo.cpp:87
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_LoaderInfo_21 {
// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_display_LoaderInfo_urlGet();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_LoaderInfo_21)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_LoaderInfo_21()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_LoaderInfo_21 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_display_LoaderInfo_urlGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_LoaderInfo_21

// @f4 0x142b1e7c0  Scaleform/gfx/as3/obj/display/as3_obj_display_loaderinfo.cpp:88
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_LoaderInfo_22 {
// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_display_LoaderInfo_widthGet();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_LoaderInfo_22)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_LoaderInfo_22()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_LoaderInfo_22 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_display_LoaderInfo_widthGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_LoaderInfo_22

// @f4 0x142b1e7f0  Scaleform/gfx/as3/obj/display/as3_obj_display_loaderinfo.cpp:77
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_LoaderInfo_11 {
// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_display_LoaderInfo_heightGet();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_LoaderInfo_11)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_LoaderInfo_11()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_LoaderInfo_11 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_display_LoaderInfo_heightGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_LoaderInfo_11

// @f4 0x142b1e820  Scaleform/gfx/as3/obj/display/as3_obj_display_loaderinfo.cpp:78
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_LoaderInfo_Loader {
// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_display_LoaderInfo_loaderGet_SPtr();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_LoaderInfo_Loader)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_LoaderInfo_Loader()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_LoaderInfo_Loader = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_display_LoaderInfo_loaderGet_SPtr;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_LoaderInfo_Loader

// @f4 0x142b1e850  Scaleform/gfx/as3/obj/display/as3_obj_display_loaderinfo.cpp:79
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_LoaderInfo_13 {
// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_display_LoaderInfo_loaderURLGet();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_LoaderInfo_13)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_LoaderInfo_13()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_LoaderInfo_13 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_display_LoaderInfo_loaderURLGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_LoaderInfo_13

// @f4 0x142b1e880  Scaleform/gfx/as3/obj/display/as3_obj_display_loaderinfo.cpp:80
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_14_Object {
// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_display_LoaderInfo_parametersGet();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_14_Object)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_14_Object()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_14_Object = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_display_LoaderInfo_parametersGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_14_Object

// @f4 0x142b1e8b0  Scaleform/gfx/as3/obj/display/as3_obj_display_loaderinfo.cpp:81
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_LoaderInfo_15 {
class Handler : public HandlerBaseA, public HandlerBaseB {
public:
    void Scaleform_GFx_AS3_Instances_fl_display_LoaderInfo_parentAllowsChildGet();
};

extern void (Handler::*Scaleform_GFx_AS3_ThunkFunc0_Method_LoaderInfo_15)();

void init_Scaleform_GFx_AS3_ThunkFunc0_Method_LoaderInfo_15()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_LoaderInfo_15 = &Handler::Scaleform_GFx_AS3_Instances_fl_display_LoaderInfo_parentAllowsChildGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_LoaderInfo_15

// @f4 0x142b1e8e0  Scaleform/gfx/as3/obj/display/as3_obj_display_movieclip.cpp:83
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_MovieClip_1 {
// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_display_MovieClip_currentFrameLabelGet();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_MovieClip_1)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_MovieClip_1()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_MovieClip_1 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_display_MovieClip_currentFrameLabelGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_MovieClip_1

// @f4 0x142b1e910  Scaleform/gfx/as3/obj/display/as3_obj_display_movieclip.cpp:84
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_MovieClip_2 {
// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_display_MovieClip_currentLabelGet();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_MovieClip_2)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_MovieClip_2()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_MovieClip_2 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_display_MovieClip_currentLabelGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_MovieClip_2

// @f4 0x142b1e940  Scaleform/gfx/as3/obj/display/as3_obj_display_movieclip.cpp:85
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_MovieClip_3_Array {
// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_display_MovieClip_currentLabelsGet_SPtr();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_MovieClip_3_Array)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_MovieClip_3_Array()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_MovieClip_3_Array = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_display_MovieClip_currentLabelsGet_SPtr;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_MovieClip_3_Array

// @f4 0x142b1e970  Scaleform/gfx/as3/obj/display/as3_obj_display_movieclip.cpp:86
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_MovieClip_Scene {
// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_display_MovieClip_currentSceneGet_SPtr();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_MovieClip_Scene)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_MovieClip_Scene()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_MovieClip_Scene = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_display_MovieClip_currentSceneGet_SPtr;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_MovieClip_Scene

// @f4 0x142b1e9a0  Scaleform/gfx/as3/obj/display/as3_obj_display_movieclip.cpp:87
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_MovieClip_5 {
class Handler : public HandlerBaseA, public HandlerBaseB {
public:
    void Scaleform_GFx_AS3_Instances_fl_display_MovieClip_enabledGet();
};

extern void (Handler::*Scaleform_GFx_AS3_ThunkFunc0_Method_MovieClip_5)();

void init_Scaleform_GFx_AS3_ThunkFunc0_Method_MovieClip_5()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_MovieClip_5 = &Handler::Scaleform_GFx_AS3_Instances_fl_display_MovieClip_enabledGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_MovieClip_5

// @f4 0x142b1e9d0  Scaleform/gfx/as3/obj/display/as3_obj_display_movieclip.cpp:89
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_MovieClip_7 {
// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_display_MovieClip_framesLoadedGet();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_MovieClip_7)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_MovieClip_7()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_MovieClip_7 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_display_MovieClip_framesLoadedGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_MovieClip_7

// @f4 0x142b1ea00  Scaleform/gfx/as3/obj/display/as3_obj_display_movieclip.cpp:90
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_MovieClip_8_Array {
// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_display_MovieClip_scenesGet_SPtr();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_MovieClip_8_Array)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_MovieClip_8_Array()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_MovieClip_8_Array = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_display_MovieClip_scenesGet_SPtr;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_MovieClip_8_Array

// @f4 0x142b1ea30  Scaleform/gfx/as3/obj/display/as3_obj_display_movieclip.cpp:91
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_MovieClip_9 {
// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_display_MovieClip_totalFramesGet();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_MovieClip_9)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_MovieClip_9()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_MovieClip_9 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_display_MovieClip_totalFramesGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_MovieClip_9

// @f4 0x142b1ea60  Scaleform/gfx/as3/obj/display/as3_obj_display_movieclip.cpp:92
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_MovieClip_10 {
class Handler : public HandlerBaseA, public HandlerBaseB {
public:
    void Scaleform_GFx_AS3_Instances_fl_display_MovieClip_trackAsMenuGet();
};

extern void (Handler::*Scaleform_GFx_AS3_ThunkFunc0_Method_MovieClip_10)();

void init_Scaleform_GFx_AS3_ThunkFunc0_Method_MovieClip_10()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_MovieClip_10 = &Handler::Scaleform_GFx_AS3_Instances_fl_display_MovieClip_trackAsMenuGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_MovieClip_10

// @f4 0x142b1ea90  Scaleform/gfx/as3/obj/display/as3_obj_display_movieclip.cpp:82
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_MovieClip_long {
// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_display_MovieClip_currentFrameGet();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_MovieClip_long)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_MovieClip_long()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_MovieClip_long = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_display_MovieClip_currentFrameGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_MovieClip_long

// @f4 0x142b1eac0  Scaleform/gfx/as3/obj/display/as3_obj_display_movieclip.cpp:98
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_MovieClip_16 {
// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_display_MovieClip_nextScene();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_MovieClip_16)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_MovieClip_16()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_MovieClip_16 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_display_MovieClip_nextScene;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_MovieClip_16

// @f4 0x142b1eaf0  Scaleform/gfx/as3/obj/display/as3_obj_display_movieclip.cpp:99
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_MovieClip_17 {
class Handler : public HandlerBaseA, public HandlerBaseB {
public:
    void Scaleform_GFx_AS3_Instances_fl_display_MovieClip_play();
};

extern void (Handler::*Scaleform_GFx_AS3_ThunkFunc0_Method_MovieClip_17)();

void init_Scaleform_GFx_AS3_ThunkFunc0_Method_MovieClip_17()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_MovieClip_17 = &Handler::Scaleform_GFx_AS3_Instances_fl_display_MovieClip_play;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_MovieClip_17

// @f4 0x142b1eb20  Scaleform/gfx/as3/obj/display/as3_obj_display_movieclip.cpp:100
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_MovieClip_18 {
// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_display_MovieClip_prevFrame();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_MovieClip_18)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_MovieClip_18()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_MovieClip_18 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_display_MovieClip_prevFrame;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_MovieClip_18

// @f4 0x142b1eb50  Scaleform/gfx/as3/obj/display/as3_obj_display_movieclip.cpp:101
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_MovieClip_19 {
// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_display_MovieClip_prevScene();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_MovieClip_19)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_MovieClip_19()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_MovieClip_19 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_display_MovieClip_prevScene;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_MovieClip_19

// @f4 0x142b1eb80  Scaleform/gfx/as3/obj/display/as3_obj_display_movieclip.cpp:102
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_MovieClip_20 {
class Handler : public HandlerBaseA, public HandlerBaseB {
public:
    void Scaleform_GFx_AS3_Instances_fl_display_MovieClip_stop();
};

extern void (Handler::*Scaleform_GFx_AS3_ThunkFunc0_Method_MovieClip_20)();

void init_Scaleform_GFx_AS3_ThunkFunc0_Method_MovieClip_20()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_MovieClip_20 = &Handler::Scaleform_GFx_AS3_Instances_fl_display_MovieClip_stop;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_MovieClip_20

// @f4 0x142b1ebb0  Scaleform/gfx/as3/obj/display/as3_obj_display_movieclip.cpp:97
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_MovieClip_15 {
// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_display_MovieClip_nextFrame();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_MovieClip_15)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_MovieClip_15()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_MovieClip_15 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_display_MovieClip_nextFrame;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_MovieClip_15

// @f4 0x142b1ebe0  Scaleform/gfx/as3/obj/display/as3_obj_display_scene.cpp:38
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Scene_1 {
// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_display_Scene_nameGet();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_Scene_1)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_Scene_1()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_Scene_1 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_display_Scene_nameGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Scene_1

// @f4 0x142b1ec10  Scaleform/gfx/as3/obj/display/as3_obj_display_scene.cpp:39
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Scene_long {
// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_display_Scene_numFramesGet();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_Scene_long)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_Scene_long()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_Scene_long = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_display_Scene_numFramesGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Scene_long

// @f4 0x142b1ec40  Scaleform/gfx/as3/obj/display/as3_obj_display_scene.cpp:37
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Scene_Array {
// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_display_Scene_labelsGet_SPtr();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_Scene_Array)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_Scene_Array()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_Scene_Array = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_display_Scene_labelsGet_SPtr;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Scene_Array

// @f4 0x142b1ec70  Scaleform/gfx/as3/obj/display/as3_obj_display_shape.cpp:36
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Shape {
// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_display_Shape_graphicsGet_SPtr();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_Shape)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_Shape()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_Shape = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_display_Shape_graphicsGet_SPtr;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Shape

// @f4 0x142b1eca0  Scaleform/gfx/as3/obj/display/as3_obj_display_simplebutton.cpp:54
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_SimpleButton_2 {
class Handler : public HandlerBaseA, public HandlerBaseB {
public:
    void Scaleform_GFx_AS3_Instances_fl_display_SimpleButton_enabledGet();
};

extern void (Handler::*Scaleform_GFx_AS3_ThunkFunc0_Method_SimpleButton_2)();

void init_Scaleform_GFx_AS3_ThunkFunc0_Method_SimpleButton_2()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_SimpleButton_2 = &Handler::Scaleform_GFx_AS3_Instances_fl_display_SimpleButton_enabledGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_SimpleButton_2

// @f4 0x142b1ecd0  Scaleform/gfx/as3/obj/display/as3_obj_display_simplebutton.cpp:56
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_SimpleButton_4_DisplayObject {
// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_display_SimpleButton_hitTestStateGet_SPtr();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_SimpleButton_4_DisplayObject)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_SimpleButton_4_DisplayObject()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_SimpleButton_4_DisplayObject = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_display_SimpleButton_hitTestStateGet_SPtr;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_SimpleButton_4_DisplayObject

// @f4 0x142b1ed00  Scaleform/gfx/as3/obj/display/as3_obj_display_simplebutton.cpp:58
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_SimpleButton_6 {
// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_display_SimpleButton_overStateGet_SPtr();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_SimpleButton_6)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_SimpleButton_6()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_SimpleButton_6 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_display_SimpleButton_overStateGet_SPtr;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_SimpleButton_6

// @f4 0x142b1ed30  Scaleform/gfx/as3/obj/display/as3_obj_display_simplebutton.cpp:60
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_SimpleButton_SoundTransform {
class Handler : public HandlerBaseA, public HandlerBaseB {
public:
    void Scaleform_GFx_AS3_Instances_fl_display_SimpleButton_soundTransformGet();
};

extern void (Handler::*Scaleform_GFx_AS3_ThunkFunc0_Method_SimpleButton_SoundTransform)();

void init_Scaleform_GFx_AS3_ThunkFunc0_Method_SimpleButton_SoundTransform()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_SimpleButton_SoundTransform = &Handler::Scaleform_GFx_AS3_Instances_fl_display_SimpleButton_soundTransformGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_SimpleButton_SoundTransform

// @f4 0x142b1ed60  Scaleform/gfx/as3/obj/display/as3_obj_display_simplebutton.cpp:62
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_SimpleButton_10 {
class Handler : public HandlerBaseA, public HandlerBaseB {
public:
    void Scaleform_GFx_AS3_Instances_fl_display_SimpleButton_trackAsMenuGet();
};

extern void (Handler::*Scaleform_GFx_AS3_ThunkFunc0_Method_SimpleButton_10)();

void init_Scaleform_GFx_AS3_ThunkFunc0_Method_SimpleButton_10()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_SimpleButton_10 = &Handler::Scaleform_GFx_AS3_Instances_fl_display_SimpleButton_trackAsMenuGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_SimpleButton_10

// @f4 0x142b1ed90  Scaleform/gfx/as3/obj/display/as3_obj_display_simplebutton.cpp:52
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_SimpleButton_0_DisplayObject {
// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_display_SimpleButton_downStateGet_SPtr();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_SimpleButton_0_DisplayObject)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_SimpleButton_0_DisplayObject()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_SimpleButton_0_DisplayObject = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_display_SimpleButton_downStateGet_SPtr;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_SimpleButton_0_DisplayObject

// @f4 0x142b1edc0  Scaleform/gfx/as3/obj/display/as3_obj_display_simplebutton.cpp:64
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_SimpleButton_12 {
// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_display_SimpleButton_upStateGet_SPtr();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_SimpleButton_12)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_SimpleButton_12()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_SimpleButton_12 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_display_SimpleButton_upStateGet_SPtr;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_SimpleButton_12

// @f4 0x142b1edf0  Scaleform/gfx/as3/obj/display/as3_obj_display_simplebutton.cpp:66
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_SimpleButton_14 {
class Handler : public HandlerBaseA, public HandlerBaseB {
public:
    void Scaleform_GFx_AS3_Instances_fl_display_SimpleButton_useHandCursorGet();
};

extern void (Handler::*Scaleform_GFx_AS3_ThunkFunc0_Method_SimpleButton_14)();

void init_Scaleform_GFx_AS3_ThunkFunc0_Method_SimpleButton_14()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_SimpleButton_14 = &Handler::Scaleform_GFx_AS3_Instances_fl_display_SimpleButton_useHandCursorGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_SimpleButton_14

// @f4 0x142b1ee20  Scaleform/gfx/as3/obj/display/as3_obj_display_sprite.cpp:56
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Sprite_DisplayObject {
// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_display_Sprite_dropTargetGet_SPtr();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_Sprite_DisplayObject)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_Sprite_DisplayObject()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_Sprite_DisplayObject = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_display_Sprite_dropTargetGet_SPtr;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Sprite_DisplayObject

// @f4 0x142b1ee50  Scaleform/gfx/as3/obj/display/as3_obj_display_sprite.cpp:57
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Sprite_Graphics {
// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_display_Sprite_graphicsGet_SPtr();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_Sprite_Graphics)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_Sprite_Graphics()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_Sprite_Graphics = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_display_Sprite_graphicsGet_SPtr;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Sprite_Graphics

// @f4 0x142b1ee80  Scaleform/gfx/as3/obj/display/as3_obj_display_sprite.cpp:58
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Sprite_4 {
// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_display_Sprite_hitAreaGet();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_Sprite_4)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_Sprite_4()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_Sprite_4 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_display_Sprite_hitAreaGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Sprite_4

// @f4 0x142b1eeb0  Scaleform/gfx/as3/obj/display/as3_obj_display_sprite.cpp:60
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Sprite_SoundTransform {
class Handler : public HandlerBaseA, public HandlerBaseB {
public:
    void Scaleform_GFx_AS3_Instances_fl_display_Sprite_soundTransformGet();
};

extern void (Handler::*Scaleform_GFx_AS3_ThunkFunc0_Method_Sprite_SoundTransform)();

void init_Scaleform_GFx_AS3_ThunkFunc0_Method_Sprite_SoundTransform()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_Sprite_SoundTransform = &Handler::Scaleform_GFx_AS3_Instances_fl_display_Sprite_soundTransformGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Sprite_SoundTransform

// @f4 0x142b1eee0  Scaleform/gfx/as3/obj/display/as3_obj_display_sprite.cpp:62
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Sprite_8 {
class Handler : public HandlerBaseA, public HandlerBaseB {
public:
    void Scaleform_GFx_AS3_Instances_fl_display_Sprite_useHandCursorGet();
};

extern void (Handler::*Scaleform_GFx_AS3_ThunkFunc0_Method_Sprite_8)();

void init_Scaleform_GFx_AS3_ThunkFunc0_Method_Sprite_8()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_Sprite_8 = &Handler::Scaleform_GFx_AS3_Instances_fl_display_Sprite_useHandCursorGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Sprite_8

// @f4 0x142b1ef10  Scaleform/gfx/as3/obj/display/as3_obj_display_sprite.cpp:54
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Sprite_0 {
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_display_Sprite_buttonModeGet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_Sprite_0)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_Sprite_0() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_Sprite_0 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_display_Sprite_buttonModeGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Sprite_0

// @f4 0x142b1ef40  Scaleform/gfx/as3/obj/display/as3_obj_display_sprite.cpp:65
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Sprite_11 {
// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_display_Sprite_stopDrag();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_Sprite_11)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_Sprite_11()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_Sprite_11 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_display_Sprite_stopDrag;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Sprite_11

// @f4 0x142b1ef70  Scaleform/gfx/as3/obj/display/as3_obj_display_stage.cpp:831
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Classes_Stage {
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Classes_fl_display_Stage_supportsOrientationChangeGet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_Classes_Stage)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_Classes_Stage() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_Classes_Stage = &StaticDispatchReceiver::Scaleform_GFx_AS3_Classes_fl_display_Stage_supportsOrientationChangeGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Classes_Stage

// @f4 0x142b1efa0  Scaleform/gfx/as3/obj/display/as3_obj_display_stage.cpp:94
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Stage_2 {
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_display_Stage_autoOrientsGet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_Stage_2)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_Stage_2() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_Stage_2 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_display_Stage_autoOrientsGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Stage_2

// @f4 0x142b1efd0  Scaleform/gfx/as3/obj/display/as3_obj_display_stage.cpp:95
void Scaleform_GFx_AS3_Instances_fl_display_Stage_deviceOrientationGet();

// One entry of the startup handler table: a function and its argument.
struct HandlerEntry {
    void (*function)();
    uint32_t argument;
};

extern HandlerEntry Scaleform_GFx_AS3_ThunkFunc0_Method_Stage_3;

void init_Scaleform_GFx_AS3_ThunkFunc0_Method_Stage_3()
{
    HandlerEntry entry;
    entry.argument = 0;
    entry.function = &Scaleform_GFx_AS3_Instances_fl_display_Stage_deviceOrientationGet;
    Scaleform_GFx_AS3_ThunkFunc0_Method_Stage_3 = entry;
}

// @f4 0x142b1f000  Scaleform/gfx/as3/obj/display/as3_obj_display_stage.cpp:96
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Stage_4 {
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_display_Stage_displayStateGet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_Stage_4)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_Stage_4() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_Stage_4 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_display_Stage_displayStateGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Stage_4

// @f4 0x142b1f030  Scaleform/gfx/as3/obj/display/as3_obj_display_stage.cpp:98
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Stage_InteractiveObject {
// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_display_Stage_focusGet_SPtr();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_Stage_InteractiveObject)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_Stage_InteractiveObject()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_Stage_InteractiveObject = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_display_Stage_focusGet_SPtr;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Stage_InteractiveObject
