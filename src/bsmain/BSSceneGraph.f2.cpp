// Functions of bsmain/BSSceneGraph in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiObject.h"
#include "NiRefObject.h"
#include "Setting.h"
#include <math.h>
#include "BSFixedString.h"
#include "NiAVObject.h"
#include "NiBound.h"
#include "shared/NiFrustum.h"
#include "NiObjectNET.h"
#include "shared/NiRect.h"
#include "NiPointer.h"
#include "types/BSDynamicTriShape.h"
#include "types/BSFadeNode.h"
#include "types/BSGeometry.h"
#include "types/BSLines.h"
#include "types/BSMultiBoundNode.h"
#include "types/BSSegmentedTriShape.h"
#include "types/BSSubIndexTriShape.h"
#include "types/BSTriShape.h"
#include "types/NiAlphaProperty.h"
#include "types/BSCullingProcess.h"
#include "types/NiCamera.h"
#include "types/NiCloningProcess.h"
#include "types/NiControllerManager.h"
#include "types/NiCullingProcess.h"
#include "types/NiGeometry.h"
#include "types/NiNode.h"
#include "types/NiObjectGroup.h"
#include "types/NiParticleSystem.h"
#include "types/NiParticles.h"
#include "types/NiRTTI.h"
#include "types/NiStream.h"
#include "types/NiSwitchNode.h"
#include "types/NiTriBasedGeom.h"
#include "types/NiTriShape.h"
#include "types/NiTriStrips.h"
#include "types/NiUpdateData.h"
#include "types/bhkNPCollisionObject.h"
#include "types/BSSceneGraph.h"

// @f4 0x141cde800  bsmain/BSSceneGraph.cpp:170
// src: PC_PDB_2019 0x141cde800 (function name, parameter and the locals)
// src: PDB 1.10.155 (class, member, method, parameter and enumeration names and the layouts of the stand-in types; untouched ranges are gaps named by their offset)

extern SettingT<INISettingCollection> bAutoViewDistance;
extern SettingT<INISettingCollection> iAutoViewLowFrameRate;
extern SettingT<INISettingCollection> iAutoViewHiFrameRate;
extern SettingT<INISettingCollection> iAutoViewMinDistance;

// The function-local static fcurrentDist of this function, written out as the compiler generates it (guard bit,
// construction), because the checker binds only placeholders (src: PDB 1.10.155).
extern unsigned int S19_BSSceneGraph;          // its guard bit

// src: PDB 1.10.155 (NiAbs and its parameter), as the game's copy of it (0x1400dab70) is
inline float NiAbs(float fValue)
{
    return fabsf(fValue);
}

// src: PDB 1.10.155 (class, struct, member, method, parameter and enumeration names, bases, layouts, virtual slots
// and template arguments of the stand-in types; template parameter names (T0, I0, ...) are ours; bytes no
// member names are gaps named by their offset)
class NiLight;
class NiVisibleArray;
class PerformOpFunc;
class bhkBlendCollisionObject;   // no PDB type record: the class key is not known
class bhkLimitedHingeConstraint;   // no PDB type record: the class key is not known
class bhkNiCollisionObject;   // no PDB type record: the class key is not known
class bhkRigidBody;   // no PDB type record: the class key is not known





// src: PDB 1.10.155 (base, the destructor, the constructor, the members used, at their offsets, static members, the size, 0x1a0, gaps named by their offset)





// src: PC_PDB_2019 0x141cde800 (function name, parameter and the locals)
void BSSceneGraph::SetViewDistanceBasedOnFrameRate(float afTime)
{
    if (!bAutoViewDistance.uValue.b)
        return;

    static float fcurrentDist;                 // fcurrentDist
    if ((S19_BSSceneGraph & 1) == 0)
    {
        S19_BSSceneGraph |= 1;
        fcurrentDist = GetFarDistance();
    }

    if (afTime <= 1.0f / iAutoViewLowFrameRate.uValue.i)
    {
        if (afTime >= 1.0f / iAutoViewHiFrameRate.uValue.i)
            return;
    }

    float fFarDistance = GetFarDistance();   // Q14: the far distance, kept for the bytes (the PDB lists no such local); 408 B with it, 457 B with the call spelled out in both branches
    float fTargetDistance = static_cast<float>(iAutoViewMinDistance.uValue.i);   // Q14: the target distance, kept for the bytes (the PDB lists no such local); 408 B with it, 475 B as a repeated conditional expression
    if ((1.0f / afTime - iAutoViewLowFrameRate.uValue.i) / iAutoViewHiFrameRate.uValue.i > 1.0f)
        fTargetDistance = fFarDistance;
    else if ((1.0f / afTime - iAutoViewLowFrameRate.uValue.i) / iAutoViewHiFrameRate.uValue.i > 0.0f)
        fTargetDistance = (fFarDistance - iAutoViewMinDistance.uValue.i) *
            ((1.0f / afTime - iAutoViewLowFrameRate.uValue.i) / iAutoViewHiFrameRate.uValue.i) +
            iAutoViewMinDistance.uValue.i;

    if (NiAbs(fTargetDistance - fcurrentDist) > 10.0f)
    {
        fcurrentDist += (fTargetDistance - fcurrentDist) * afTime;

        NiFrustum frustum = spCamera->m_kViewFrustum;
        frustum.m_fFar = fcurrentDist;
        spCamera->SetViewFrustum(frustum);
    }
}
