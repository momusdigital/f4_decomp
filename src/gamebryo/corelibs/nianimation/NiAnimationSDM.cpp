// Functions of gamebryo/corelibs/nianimation/NiAnimationSDM in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stddef.h>
#include <intrin.h>
#include <float.h>

// @f4 0x141c23d00  gamebryo/corelibs/nianimation/NiAnimationSDM.cpp:24
namespace ns_NiAnimationSDM_ctor {
extern int siCounter_NiAnimationSDM;

void NiAnimationSDM_Init();
void NiAnimationSDM_Shutdown();
void NiStaticDataManager_AddLibrary(void (*initialize)(), void (*shutdown)());

// One of the objects that share a reference count over a subsystem's start-up and shut-down routines.
struct NiAnimationSDM
{
    NiAnimationSDM* NiAnimationSDM_ctor();
};

// Registers the subsystem's routines for the first user only.
NiAnimationSDM* NiAnimationSDM::NiAnimationSDM_ctor()
{
    if (siCounter_NiAnimationSDM++ == 0)
        NiStaticDataManager_AddLibrary(NiAnimationSDM_Init, NiAnimationSDM_Shutdown);
    return this;
}
}   // namespace ns_NiAnimationSDM_ctor

// @f4 0x141c23d40  gamebryo/corelibs/nianimation/NiAnimationSDM.cpp:123
namespace ns_NiAnimationSDM_Init {
struct NiStream;
struct NiObject;
typedef NiObject* (*StreamFactory)(NiStream*);

extern bool NiAnimationSDM_ms_bInitialized;
extern void NiStream_RegisterLoader(const char* typeName, StreamFactory factory);
extern void NiStream_RegisterPostProcessFunction(void (*callback)(NiStream*));
extern void NiOldAnimationConverter_Convert(NiStream*);

extern NiObject* CreateNS_NiBlendAccumTransformInterpolator_Create(NiStream*);
extern NiObject* CreateNS_NiBlendBoolInterpolator_Create(NiStream*);
extern NiObject* CreateNS_NiBlendColorInterpolator_Create(NiStream*);
extern NiObject* CreateNS_NiBlendFloatInterpolator_Create(NiStream*);
extern NiObject* CreateNS_NiBlendPoint3Interpolator_Create(NiStream*);
extern NiObject* CreateNS_NiBlendQuaternionInterpolator_Create(NiStream*);
extern NiObject* CreateNS_NiBlendTransformInterpolator_Create(NiStream*);
extern NiObject* CreateNS_NiBoolData_Create(NiStream*);
extern NiObject* CreateNS_NiBoolInterpolator_Create(NiStream*);
extern NiObject* CreateNS_NiBoolTimelineInterpolator_Create(NiStream*);
extern NiObject* CreateNS_NiBSplineBasisData_Create(NiStream*);
extern NiObject* CreateNS_NiBSplineData_Create(NiStream*);
extern NiObject* CreateNS_NiBSplineColorInterpolator_Create(NiStream*);
extern NiObject* CreateNS_NiBSplineCompColorInterpolator_Create(NiStream*);
extern NiObject* CreateNS_NiBSplineCompFloatInterpolator_Create(NiStream*);
extern NiObject* CreateNS_NiBSplineCompPoint3Interpolator_Create(NiStream*);
extern NiObject* CreateNS_NiBSplineCompTransformInterpolator_Create(NiStream*);
extern NiObject* CreateNS_NiBSplineFloatInterpolator_Create(NiStream*);
extern NiObject* CreateNS_NiBSplinePoint3Interpolator_Create(NiStream*);
extern NiObject* CreateNS_NiBSplineTransformInterpolator_Create(NiStream*);
extern NiObject* CreateNS_NiColorData_Create(NiStream*);
extern NiObject* CreateNS_NiColorExtraDataController_Create(NiStream*);
extern NiObject* CreateNS_NiColorInterpolator_Create(NiStream*);
extern NiObject* CreateNS_NiControllerManager_Create(NiStream*);
extern NiObject* CreateNS_NiControllerSequence_Create(NiStream*);
extern NiObject* CreateNS_NiFloatData_Create(NiStream*);
extern NiObject* CreateNS_NiFloatExtraDataController_Create(NiStream*);
extern NiObject* CreateNS_NiFloatInterpolator_Create(NiStream*);
extern NiObject* CreateNS_NiFloatsExtraDataController_Create(NiStream*);
extern NiObject* CreateNS_NiFloatsExtraDataPoint3Controller_Create(NiStream*);
extern NiObject* CreateNS_NiTransformController_Create(NiStream*);
extern NiObject* CreateNS_NiTransformData_Create(NiStream*);
extern NiObject* CreateNS_NiKeyframeManager_Create(NiStream*);
extern NiObject* CreateNS_NiLightColorController_Create(NiStream*);
extern NiObject* CreateNS_NiLightDimmerController_Create(NiStream*);
extern NiObject* CreateNS_NiLightRadiusController_Create(NiStream*);
extern NiObject* CreateNS_NiLookAtController_Create(NiStream*);
extern NiObject* CreateNS_NiLookAtInterpolator_Create(NiStream*);
extern NiObject* CreateNS_NiMorphData_Create(NiStream*);
extern NiObject* CreateNS_NiMultiTargetTransformController_Create(NiStream*);
extern NiObject* CreateNS_NiPathController_Create(NiStream*);
extern NiObject* CreateNS_NiPathInterpolator_Create(NiStream*);
extern NiObject* CreateNS_NiPoint3Interpolator_Create(NiStream*);
extern NiObject* CreateNS_NiPosData_Create(NiStream*);
extern NiObject* CreateNS_NiQuaternionInterpolator_Create(NiStream*);
extern NiObject* CreateNS_NiRollController_Create(NiStream*);
extern NiObject* CreateNS_NiRotData_Create(NiStream*);
extern NiObject* CreateNS_NiSequence_Create(NiStream*);
extern NiObject* CreateNS_NiSequenceStreamHelper_Create(NiStream*);
extern NiObject* CreateNS_NiStringPalette_Create(NiStream*);
extern NiObject* CreateNS_NiTextKeyExtraData_Create(NiStream*);
extern NiObject* CreateNS_NiTransformInterpolator_Create(NiStream*);
extern NiObject* CreateNS_NiUVData_Create(NiStream*);
extern NiObject* CreateNS_NiVisController_Create(NiStream*);
extern NiObject* CreateNS_BSAnimNotes_Create(NiStream*);
extern NiObject* CreateNS_BSGrabIKNote_Create(NiStream*);
extern NiObject* CreateNS_BSLookIKNote_Create(NiStream*);
extern NiObject* CreateNS_BSRotAccumTransfInterpolator_Create(NiStream*);
extern NiObject* CreateNS_BSTreadTransfInterpolator_Create(NiStream*);
extern NiObject* CreateNS_BSBlendTreadTransfInterpolator_Create(NiStream*);
extern NiObject* CreateNS_BSMultiTargetTreadTransfController_Create(NiStream*);
extern NiObject* CreateNS_BSFrustumFOVController_Create(NiStream*);

void NiAnimationSDM_Init() {
    if (NiAnimationSDM_ms_bInitialized)
        return;
    NiAnimationSDM_ms_bInitialized = true;

    NiStream_RegisterLoader("NiBlendAccumTransformInterpolator", CreateNS_NiBlendAccumTransformInterpolator_Create);
    NiStream_RegisterLoader("NiBlendBoolInterpolator", CreateNS_NiBlendBoolInterpolator_Create);
    NiStream_RegisterLoader("NiBlendColorInterpolator", CreateNS_NiBlendColorInterpolator_Create);
    NiStream_RegisterLoader("NiBlendFloatInterpolator", CreateNS_NiBlendFloatInterpolator_Create);
    NiStream_RegisterLoader("NiBlendPoint3Interpolator", CreateNS_NiBlendPoint3Interpolator_Create);
    NiStream_RegisterLoader("NiBlendQuaternionInterpolator", CreateNS_NiBlendQuaternionInterpolator_Create);
    NiStream_RegisterLoader("NiBlendTransformInterpolator", CreateNS_NiBlendTransformInterpolator_Create);
    NiStream_RegisterLoader("NiBoolData", CreateNS_NiBoolData_Create);
    NiStream_RegisterLoader("NiBoolInterpolator", CreateNS_NiBoolInterpolator_Create);
    NiStream_RegisterLoader("NiBoolTimelineInterpolator", CreateNS_NiBoolTimelineInterpolator_Create);
    NiStream_RegisterLoader("NiBSplineBasisData", CreateNS_NiBSplineBasisData_Create);
    NiStream_RegisterLoader("NiBSplineData", CreateNS_NiBSplineData_Create);
    NiStream_RegisterLoader("NiBSplineColorInterpolator", CreateNS_NiBSplineColorInterpolator_Create);
    NiStream_RegisterLoader("NiBSplineCompColorInterpolator", CreateNS_NiBSplineCompColorInterpolator_Create);
    NiStream_RegisterLoader("NiBSplineCompFloatInterpolator", CreateNS_NiBSplineCompFloatInterpolator_Create);
    NiStream_RegisterLoader("NiBSplineCompPoint3Interpolator", CreateNS_NiBSplineCompPoint3Interpolator_Create);
    NiStream_RegisterLoader("NiBSplineCompTransformInterpolator", CreateNS_NiBSplineCompTransformInterpolator_Create);
    NiStream_RegisterLoader("NiBSplineFloatInterpolator", CreateNS_NiBSplineFloatInterpolator_Create);
    NiStream_RegisterLoader("NiBSplinePoint3Interpolator", CreateNS_NiBSplinePoint3Interpolator_Create);
    NiStream_RegisterLoader("NiBSplineTransformInterpolator", CreateNS_NiBSplineTransformInterpolator_Create);
    NiStream_RegisterLoader("NiColorData", CreateNS_NiColorData_Create);
    NiStream_RegisterLoader("NiColorExtraDataController", CreateNS_NiColorExtraDataController_Create);
    NiStream_RegisterLoader("NiColorInterpolator", CreateNS_NiColorInterpolator_Create);
    NiStream_RegisterLoader("NiControllerManager", CreateNS_NiControllerManager_Create);
    NiStream_RegisterLoader("NiControllerSequence", CreateNS_NiControllerSequence_Create);
    NiStream_RegisterLoader("NiFloatData", CreateNS_NiFloatData_Create);
    NiStream_RegisterLoader("NiFloatExtraDataController", CreateNS_NiFloatExtraDataController_Create);
    NiStream_RegisterLoader("NiFloatInterpolator", CreateNS_NiFloatInterpolator_Create);
    NiStream_RegisterLoader("NiFloatsExtraDataController", CreateNS_NiFloatsExtraDataController_Create);
    NiStream_RegisterLoader("NiFloatsExtraDataPoint3Controller", CreateNS_NiFloatsExtraDataPoint3Controller_Create);
    NiStream_RegisterLoader("NiKeyframeController", CreateNS_NiTransformController_Create);
    NiStream_RegisterLoader("NiKeyframeData", CreateNS_NiTransformData_Create);
    NiStream_RegisterLoader("NiKeyframeManager", CreateNS_NiKeyframeManager_Create);
    NiStream_RegisterLoader("NiLightColorController", CreateNS_NiLightColorController_Create);
    NiStream_RegisterLoader("NiLightDimmerController", CreateNS_NiLightDimmerController_Create);
    NiStream_RegisterLoader("NiLightRadiusController", CreateNS_NiLightRadiusController_Create);
    NiStream_RegisterLoader("NiLookAtController", CreateNS_NiLookAtController_Create);
    NiStream_RegisterLoader("NiLookAtInterpolator", CreateNS_NiLookAtInterpolator_Create);
    NiStream_RegisterLoader("NiMorphData", CreateNS_NiMorphData_Create);
    NiStream_RegisterLoader("NiMultiTargetTransformController", CreateNS_NiMultiTargetTransformController_Create);
    NiStream_RegisterLoader("NiPathController", CreateNS_NiPathController_Create);
    NiStream_RegisterLoader("NiPathInterpolator", CreateNS_NiPathInterpolator_Create);
    NiStream_RegisterLoader("NiPoint3Interpolator", CreateNS_NiPoint3Interpolator_Create);
    NiStream_RegisterLoader("NiPosData", CreateNS_NiPosData_Create);
    NiStream_RegisterLoader("NiQuaternionInterpolator", CreateNS_NiQuaternionInterpolator_Create);
    NiStream_RegisterLoader("NiRollController", CreateNS_NiRollController_Create);
    NiStream_RegisterLoader("NiRotData", CreateNS_NiRotData_Create);
    NiStream_RegisterLoader("NiSequence", CreateNS_NiSequence_Create);
    NiStream_RegisterLoader("NiSequenceStreamHelper", CreateNS_NiSequenceStreamHelper_Create);
    NiStream_RegisterLoader("NiStringPalette", CreateNS_NiStringPalette_Create);
    NiStream_RegisterLoader("NiTextKeyExtraData", CreateNS_NiTextKeyExtraData_Create);
    NiStream_RegisterLoader("NiTransformController", CreateNS_NiTransformController_Create);
    NiStream_RegisterLoader("NiTransformData", CreateNS_NiTransformData_Create);
    NiStream_RegisterLoader("NiTransformInterpolator", CreateNS_NiTransformInterpolator_Create);
    NiStream_RegisterLoader("NiUVData", CreateNS_NiUVData_Create);
    NiStream_RegisterLoader("NiVisController", CreateNS_NiVisController_Create);
    NiStream_RegisterLoader("BSAnimNotes", CreateNS_BSAnimNotes_Create);
    NiStream_RegisterLoader("BSGrabIKNote", CreateNS_BSGrabIKNote_Create);
    NiStream_RegisterLoader("BSLookIKNote", CreateNS_BSLookIKNote_Create);
    NiStream_RegisterLoader("BSRotAccumTransfInterpolator", CreateNS_BSRotAccumTransfInterpolator_Create);
    NiStream_RegisterLoader("BSTreadTransfInterpolator", CreateNS_BSTreadTransfInterpolator_Create);
    NiStream_RegisterLoader("BSBlendTreadTransfInterpolator", CreateNS_BSBlendTreadTransfInterpolator_Create);
    NiStream_RegisterLoader("BSMultiTargetTreadTransfController", CreateNS_BSMultiTargetTreadTransfController_Create);
    NiStream_RegisterLoader("BSFrustumFOVController", CreateNS_BSFrustumFOVController_Create);
    NiStream_RegisterLoader("NiVisData", CreateNS_NiBoolData_Create);
    NiStream_RegisterPostProcessFunction(NiOldAnimationConverter_Convert);
}
}   // namespace ns_NiAnimationSDM_Init

// @f4 0x141c24250  gamebryo/corelibs/nianimation/NiAnimationSDM.cpp:214
extern bool NiAnimationSDM_ms_bInitialized;
extern void NiStream_UnregisterLoader(const char* typeName);
extern void NiOldAnimationConverter_Convert();
extern void NiStream_UnregisterPostProcessFunction(void (*callback)());
extern unsigned NiBezFloatKeyautoloaderresult;
extern unsigned NiBezPosKeyautoloaderresult;
extern unsigned NiBezRotKeyautoloaderresult;
extern unsigned NiBoolKeyautoloaderresult;
extern unsigned NiColorKeyautoloaderresult;
extern unsigned NiEulerRotKeyautoloaderresult;
extern unsigned NiFloatKeyautoloaderresult;
extern unsigned NiLinColorKeyautoloaderresult;
extern unsigned NiLinFloatKeyautoloaderresult;
extern unsigned NiLinPosKeyautoloaderresult;
extern unsigned NiLinRotKeyautoloaderresult;
extern unsigned NiPosKeyautoloaderresult;
extern unsigned NiRotKeyautoloaderresult;
extern unsigned NiStepBoolKeyautoloaderresult;
extern unsigned NiStepColorKeyautoloaderresult;
extern unsigned NiStepFloatKeyautoloaderresult;
extern unsigned NiStepPosKeyautoloaderresult;
extern unsigned NiStepRotKeyautoloaderresult;
extern unsigned NiTCBFloatKeyautoloaderresult;
extern unsigned NiTCBPosKeyautoloaderresult;
extern unsigned NiTCBRotKeyautoloaderresult;

void NiAnimationSDM_Shutdown()
{
    if (!NiAnimationSDM_ms_bInitialized)
        return;

    NiAnimationSDM_ms_bInitialized = false;
    NiStream_UnregisterLoader("NiAlphaController");
    NiStream_UnregisterLoader("NiBlendAccumTransformInterpolator");
    NiStream_UnregisterLoader("NiBlendBoolInterpolator");
    NiStream_UnregisterLoader("NiBlendColorInterpolator");
    NiStream_UnregisterLoader("NiBlendFloatInterpolator");
    NiStream_UnregisterLoader("NiBlendPoint3Interpolator");
    NiStream_UnregisterLoader("NiBlendQuaternionInterpolator");
    NiStream_UnregisterLoader("NiBlendTransformInterpolator");
    NiStream_UnregisterLoader("NiBoolData");
    NiStream_UnregisterLoader("NiBoolInterpolator");
    NiStream_UnregisterLoader("NiBoolTimelineInterpolator");
    NiStream_UnregisterLoader("NiBSplineBasisData");
    NiStream_UnregisterLoader("NiBSplineData");
    NiStream_UnregisterLoader("NiBSplineColorInterpolator");
    NiStream_UnregisterLoader("NiBSplineCompColorInterpolator");
    NiStream_UnregisterLoader("NiBSplineCompFloatInterpolator");
    NiStream_UnregisterLoader("NiBSplineCompPoint3Interpolator");
    NiStream_UnregisterLoader("NiBSplineCompTransformInterpolator");
    NiStream_UnregisterLoader("NiBSplineFloatInterpolator");
    NiStream_UnregisterLoader("NiBSplinePoint3Interpolator");
    NiStream_UnregisterLoader("NiBSplineTransformInterpolator");
    NiStream_UnregisterLoader("NiColorData");
    NiStream_UnregisterLoader("NiColorExtraDataController");
    NiStream_UnregisterLoader("NiColorInterpolator");
    NiStream_UnregisterLoader("NiControllerManager");
    NiStream_UnregisterLoader("NiControllerSequence");
    NiStream_UnregisterLoader("NiFloatData");
    NiStream_UnregisterLoader("NiFloatExtraDataController");
    NiStream_UnregisterLoader("NiFloatInterpolator");
    NiStream_UnregisterLoader("NiFloatsExtraDataController");
    NiStream_UnregisterLoader("NiFloatsExtraDataPoint3Controller");
    NiStream_UnregisterLoader("NiKeyframeController");
    NiStream_UnregisterLoader("NiKeyframeData");
    NiStream_UnregisterLoader("NiKeyframeManager");
    NiStream_UnregisterLoader("NiLightColorController");
    NiStream_UnregisterLoader("NiLightDimmerController");
    NiStream_UnregisterLoader("NiLightRadiusController");
    NiStream_UnregisterLoader("NiLookAtController");
    NiStream_UnregisterLoader("NiLookAtInterpolator");
    NiStream_UnregisterLoader("NiMaterialColorController");
    NiStream_UnregisterLoader("NiMorphData");
    NiStream_UnregisterLoader("NiMultiTargetTransformController");
    NiStream_UnregisterLoader("NiPathController");
    NiStream_UnregisterLoader("NiPathInterpolator");
    NiStream_UnregisterLoader("NiPoint3Interpolator");
    NiStream_UnregisterLoader("NiPosData");
    NiStream_UnregisterLoader("NiQuaternionInterpolator");
    NiStream_UnregisterLoader("NiRollController");
    NiStream_UnregisterLoader("NiRotData");
    NiStream_UnregisterLoader("NiSequence");
    NiStream_UnregisterLoader("NiSequenceStreamHelper");
    NiStream_UnregisterLoader("NiStringPalette");
    NiStream_UnregisterLoader("NiTextKeyExtraData");
    NiStream_UnregisterLoader("NiTransformController");
    NiStream_UnregisterLoader("NiTransformData");
    NiStream_UnregisterLoader("NiTransformInterpolator");
    NiStream_UnregisterLoader("NiUVData");
    NiStream_UnregisterLoader("NiVisController");
    NiStream_UnregisterLoader("BSAnimNotes");
    NiStream_UnregisterLoader("BSGrabIKNote");
    NiStream_UnregisterLoader("BSLookIKNote");
    NiStream_UnregisterLoader("BSRotAccumTransfInterpolator");
    NiStream_UnregisterLoader("BSTreadTransfInterpolator");
    NiStream_UnregisterLoader("BSBlendTreadTransfInterpolator");
    NiStream_UnregisterLoader("BSMultiTargetTreadTransfController");
    NiStream_UnregisterLoader("BSFrustumFOVController");
    NiStream_UnregisterLoader("NiVisData");
    NiStream_UnregisterPostProcessFunction(NiOldAnimationConverter_Convert);

    ++NiBezFloatKeyautoloaderresult;
    ++NiBezPosKeyautoloaderresult;
    ++NiBezRotKeyautoloaderresult;
    ++NiBoolKeyautoloaderresult;
    ++NiColorKeyautoloaderresult;
    ++NiEulerRotKeyautoloaderresult;
    ++NiFloatKeyautoloaderresult;
    ++NiLinColorKeyautoloaderresult;
    ++NiLinFloatKeyautoloaderresult;
    ++NiLinPosKeyautoloaderresult;
    ++NiLinRotKeyautoloaderresult;
    ++NiPosKeyautoloaderresult;
    ++NiRotKeyautoloaderresult;
    ++NiStepBoolKeyautoloaderresult;
    ++NiStepColorKeyautoloaderresult;
    ++NiStepFloatKeyautoloaderresult;
    ++NiStepPosKeyautoloaderresult;
    ++NiStepRotKeyautoloaderresult;
    ++NiTCBFloatKeyautoloaderresult;
    ++NiTCBPosKeyautoloaderresult;
    ++NiTCBRotKeyautoloaderresult;
}
