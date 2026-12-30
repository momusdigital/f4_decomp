// Functions of game/interface/Inventory3DManager in the original source (src: PDB 1.10.155).
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiMatrix3.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include <intrin.h>
#include "shared/IOTask.h"
#include "TESForm.h"
#include "types/NiCamera.h"

// @f4 0x14128af80  game/interface/Inventory3DManager.cpp:273
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_Inventory3DManager_UnloadInventoryItem {
#define NIPOINT3_SPECIAL_MEMBERS

class IOManager;
class NiQuaternion {
public:
    float m_fW, m_fX, m_fY, m_fZ;
    void FromRotation(const NiMatrix3&);
};
extern NiPoint3 NiPoint3_ZERO;
extern float fInventory3DItemPosZOffset_uValue_str;
inline NiPoint3 operator+(const NiPoint3& a, const NiPoint3& b) {
    return NiPoint3(a.x + b.x, a.y + b.y, a.z + b.z);
}
inline NiPoint3 operator-(const NiPoint3& a, const NiPoint3& b) {
    return NiPoint3(a.x - b.x, a.y - b.y, a.z - b.z);
}

class NiBound {
public:
    NiPoint3 m_kCenter;
    union { float m_fRadius; int m_iRadiusAsInt; };
    NiBound() : m_kCenter(NiPoint3_ZERO.x, NiPoint3_ZERO.y, NiPoint3_ZERO.z), m_iRadiusAsInt(0) {}
};
class NiAVObject;
struct ObjectMethods {
    void* earlierMethods[45];
    void (*SetAppCulled)(NiAVObject*, bool);
};
class NiAVObject {
public:
    const ObjectMethods* methods;
    char sceneState[40];
    struct LocalTransform {
        NiMatrix3 m_Rotate;
        NiPoint3 m_Translate;
        float m_fScale;
    } m_kLocal;
};
class TESBoundObject;
struct LoadedInventoryModel {
    TESForm* pItemBase;
    TESBoundObject* pModelObj;
    NiAVObject* spModel;
    char modelAndInterpolation[136];
};
struct RotationPositionInfo {
    NiPoint3 Position;
    NiQuaternion Rotation;
    RotationPositionInfo() {}
    RotationPositionInfo(const RotationPositionInfo& rhs)
        : Position(rhs.Position.x, rhs.Position.y, rhs.Position.z) {
        Rotation.m_fW = rhs.Rotation.m_fW;
        Rotation.m_fX = rhs.Rotation.m_fX;
        Rotation.m_fY = rhs.Rotation.m_fY;
        Rotation.m_fZ = rhs.Rotation.m_fZ;
    }
};
class ProcessLists {
public:
    void KillInterfaceTempEffects();
};
extern ProcessLists* BSTSingletonSDMBase_pinstanceS_ProcessLists;
extern IOManager* pIOManager_2;
extern bool IOManager_TryCancelTask(IOManager*, IOTask*, void*);
namespace nsInventory3DManager { void CalcWorldBound(NiAVObject*, NiBound&); }

class Inventory3DManager {
public:
    void UnloadInventoryItem();
protected:
    void StartItemInterpolation(LoadedInventoryModel&, RotationPositionInfo, RotationPositionInfo);
    char inputEventUser[16];
    bool bUseBoundForScale : 1, bStartedZoomThisFrame : 1, bUseStoredModelPosition : 1;
    NiPoint3 ModelPosition;
    float ModelScale;
    char beforeLoadedModels[12];
    struct ModelArray : BSTArrayHeapAllocator, BSTArrayBase {
        LoadedInventoryModel* last() const {
            if (!size) return 0;
            return static_cast<LoadedInventoryModel*>(data) + (size - 1);
        }
    } LoadedModelsA;
    char viewState[96];
    IOTask* spLoadTask;
};

// src: PC_PDB_2019 0x14128af80
void Inventory3DManager::UnloadInventoryItem()
{
    if (spLoadTask) {
        IOManager_TryCancelTask(pIOManager_2, spLoadTask, 0);
        IOTask* task = spLoadTask;
        if (task) {
            spLoadTask = 0;
            long count = _InterlockedDecrement(&task->iRefCount);
            if (count == 0)
                delete task;
        }
    } else if (LoadedModelsA.size) {
        LoadedInventoryModel& model = *LoadedModelsA.last();
        NiPoint3 offset(NiPoint3_ZERO.x, NiPoint3_ZERO.y, NiPoint3_ZERO.z);
        if (bUseBoundForScale) {
            NiBound bound;
            nsInventory3DManager::CalcWorldBound(model.spModel, bound);
            offset.x = bound.m_kCenter.x - model.spModel->m_kLocal.m_Translate.x;
            offset.y = bound.m_kCenter.y - model.spModel->m_kLocal.m_Translate.y;
            offset.z = bound.m_kCenter.z - model.spModel->m_kLocal.m_Translate.z;
        }
        RotationPositionInfo start, finish;
        NiPoint3 delta(0.0f, -fInventory3DItemPosZOffset_uValue_str, -fInventory3DItemPosZOffset_uValue_str);
        finish.Position = start.Position = delta + ModelPosition - offset;
        finish.Rotation.FromRotation(model.spModel->m_kLocal.m_Rotate);
        start.Rotation = finish.Rotation;
        StartItemInterpolation(model, start, finish);
        model.spModel->methods->SetAppCulled(model.spModel, true);
        bUseStoredModelPosition = false;
    }
    BSTSingletonSDMBase_pinstanceS_ProcessLists->KillInterfaceTempEffects();
}
}   // namespace ns_Inventory3DManager_UnloadInventoryItem
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x14128f880  game/interface/Inventory3DManager.cpp:1329
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_Inventory3DManager_lambda_971a2f08_operator_call {
#define NIPOINT3_SPECIAL_MEMBERS

static inline NiPoint3 operator+(const NiPoint3& a, const NiPoint3& b)
{
    return NiPoint3(a.x + b.x, a.y + b.y, a.z + b.z);
}


struct Inventory3DManager {
    char pad[0x30];
    float fOffset30;      // 0x30
    float fZoomOffset;     // 0x34
    float fHeightOffset;   // 0x38
};

struct lambda {
    const NiPoint3& position;
    Inventory3DManager* owner;
    NiCamera* const& camera;
    int operator()(float aDelta) const;
};

// src: PC_PDB_2019 0x14128f880
int lambda::operator()(float aDelta) const
{
    NiPoint3 worldPt = NiPoint3(aDelta - owner->fOffset30, 0.0f, 0.0f) + position;
    float screenX = 0.0f;
    float screenY = 0.0f;
    const float extentTest = 0.00001f;
    camera->WorldPtToScreenPtNoClip(worldPt, screenX, screenY, extentTest);
    if (!(screenX >= 0.7f))
        return -1;
    return screenX > 0.7f;
}
}   // namespace ns_Inventory3DManager_lambda_971a2f08_operator_call
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x14128f940  game/interface/Inventory3DManager.cpp:1337
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_Inventory3DManager_lambda_21a0c683_operator_call {
#define NIPOINT3_SPECIAL_MEMBERS

static inline NiPoint3 operator+(const NiPoint3& a, const NiPoint3& b)
{
    return NiPoint3(a.x + b.x, a.y + b.y, a.z + b.z);
}


struct Inventory3DItem {
    char pad[1];
};


struct Inventory3DOwner {
    void* vtable;
    void* parent;
    void* firstChild;
    void* secondChild;
    void* thirdChild;
    void* fourthChild;
    float offsetX;
};

struct CameraHolder {
    NiCamera* camera;
};

struct lambda {
    NiPoint3* position;
    Inventory3DOwner* owner;
    CameraHolder* holder;
    int operator()(float aDelta) const;
};

// src: PC_PDB_2019 0x14128f940
int lambda::operator()(float aDelta) const
{
    NiPoint3 worldPt = NiPoint3(aDelta + owner->offsetX, 0.0f, 0.0f) + *position;
    float screenX = 0.0f;
    float screenY = 0.0f;
    const float extentTest = 0.00001f;
    holder->camera->WorldPtToScreenPtNoClip(worldPt, screenX, screenY, extentTest);
    if (!(screenX >= 0.25f))
        return -1;
    return screenX > 0.25f;
}
}   // namespace ns_Inventory3DManager_lambda_21a0c683_operator_call
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x14128fa00  game/interface/Inventory3DManager.cpp:1345
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_Inventory3DManager_lambda_ef5de1e7_operator_call {
#define NIPOINT3_SPECIAL_MEMBERS

static inline NiPoint3 operator+(const NiPoint3& a, const NiPoint3& b)
{
    return NiPoint3(a.x + b.x, a.y + b.y, a.z + b.z);
}


struct Inventory3DManager {
    char pad[0x34];
    float fZoomOffset;     // 0x34
    float fHeightOffset;   // 0x38
};

struct OffsetLambda {
    const NiPoint3& position;
    Inventory3DManager* owner;
    NiCamera* const& camera;
    int operator()(float aDelta) const;
};

// src: PC_PDB_2019 0x14128fa00
int OffsetLambda::operator()(float aDelta) const
{
    NiPoint3 worldPt = NiPoint3(0.0f, 0.0f, aDelta - owner->fZoomOffset + owner->fHeightOffset) + position;
    float screenX = 0.0f;
    float screenY = 0.0f;
    const float extentTest = 0.00001f;
    camera->WorldPtToScreenPtNoClip(worldPt, screenX, screenY, extentTest);
    if (!(screenY >= 0.7f))
        return -1;
    return screenY > 0.7f;
}
}   // namespace ns_Inventory3DManager_lambda_ef5de1e7_operator_call
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x14128fac0  game/interface/Inventory3DManager.cpp:1353
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_Inventory3DManager_lambda_a2d81d79_operator_call {
#define NIPOINT3_SPECIAL_MEMBERS

static inline NiPoint3 operator+(const NiPoint3& a, const NiPoint3& b)
{
    return NiPoint3(a.x + b.x, a.y + b.y, a.z + b.z);
}


struct Inventory3DManager {
    char pad[0x34];
    float fZoomOffset;     // 0x34
    float fHeightOffset;   // 0x38
};

struct lambda {
    const NiPoint3& position;
    Inventory3DManager* owner;
    NiCamera* const& camera;
    int operator()(float aDelta) const;
};

// src: PC_PDB_2019 0x14128fac0
int lambda::operator()(float aDelta) const
{
    NiPoint3 worldPt = NiPoint3(0.0f, 0.0f, aDelta + owner->fZoomOffset + owner->fHeightOffset) + position;
    float screenX = 0.0f;
    float screenY = 0.0f;
    const float extentTest = 0.00001f;
    camera->WorldPtToScreenPtNoClip(worldPt, screenX, screenY, extentTest);
    if (!(screenY >= 0.25f))
        return -1;
    return screenY > 0.25f;
}
}   // namespace ns_Inventory3DManager_lambda_a2d81d79_operator_call
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x1412908f0  shared/misc/GlobalFunc.h:138
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_BinarySearch_lambda_971a2f08 {
#define NIPOINT3_SPECIAL_MEMBERS

static inline NiPoint3 operator+(const NiPoint3& a, const NiPoint3& b)
{
    return NiPoint3(a.x + b.x, a.y + b.y, a.z + b.z);
}


extern const float fInventory3DMaxScreenThreshold_uValue_str;

struct Inventory3DManager {
    char pad[0x30];
    float fOffset30;      // 0x30
};

struct XOffsetEval {
    const NiPoint3& position;
    Inventory3DManager* owner;
    NiCamera* const& camera;
    int operator()(float aDelta) const
    {
        NiPoint3 worldPt = NiPoint3(aDelta - owner->fOffset30, 0.0f, 0.0f) + position;
        float screenX = 0.0f;
        float screenY = 0.0f;
        const float extentTest = 0.00001f;
        camera->WorldPtToScreenPtNoClip(worldPt, screenX, screenY, extentTest);
        if (!(screenX >= fInventory3DMaxScreenThreshold_uValue_str))
            return -1;
        return screenX > fInventory3DMaxScreenThreshold_uValue_str;
    }
};

// src: PC_PDB_2019 0x1412908f0
float BinarySearch_lambda_971a2f08(float aMin, float aMax, float aGranularity, const XOffsetEval& arEval)
{
    while (aMax - aMin > aGranularity) {
        const float fMid = (aMin + aMax) * 0.5f;
        const int iResult = arEval(fMid);
        if (iResult < 0)
            aMin = fMid;
        else if (iResult > 0)
            aMax = fMid;
        else
            aMin = aMax = fMid;
    }
    return (aMin + aMax) * 0.5f;
}
}   // namespace ns_BinarySearch_lambda_971a2f08
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
