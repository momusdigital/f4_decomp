// Script::PlaceThereFunction: places a form at the point under the crosshair.
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "NiPointer.h"
#include "TESForm.h"
#include "TESObjectREFR.h"
#include "Actor.h"
#include "BSPointerHandle.h"
#include "SCRIPT_PARAMETER.h"
#include "ScriptLocals.h"
#define HKMASKALIGN_SPECIAL_MEMBERS
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_TESScriptFunctions
#include "hkPlanarPrelude.h"
#include "hkcdRay.h"
#include "NiAVObject.h"
#include "shared/hknpQueryFilterData.h"
#include "shared/HandleManager.h"
#include "types/NiCamera.h"
#include "types/hknpBodyIdBaseDiscriminant.h"
#include "types/TESObject.h"

// Stand-ins for types the shared headers do not carry yet (layouts from PC_PDB_2019, Havok 2014.1 and the code).


// Havok's collision filter as the game passes it around by value (4 bytes): two 16-bit halves that are also read
// and written as one value.
class CFilter
{
public:
    CFilter(unsigned int auiFilter = 0) : m_uiFilter(auiFilter) {}
    union
    {
        unsigned int m_uiFilter;
        struct
        {
            unsigned short m_collisionFilterInfo;   // 0x0
            unsigned short m_filterInfo;            // 0x2
        };
    };
};

class PlayerCharacter : public Actor
{
public:
    // Actor::GetCollisionFilter  // src: PC_PDB_2019 0x140d961b0 (the shared Actor.h does not declare it yet)
    CFilter Actor_GetCollisionFilter() const;
};

// The singleton holder whose camera supplies the crosshair ray; the camera pointer sits at +0x140.
class NiCameraHolder
{
public:
    unsigned char pad_0000[0x140];
    NiCamera* m_spCamera;   // 0x140
};
extern NiCameraHolder* Main_spWorldRoot;

class ConsoleLog
{
public:
    void PrintLine(const char* apFormat, ...);
};
extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;   // ConsoleLog::pinstanceS

class hknpBSWorld : public hkReferencedObject
{
};

class hknpCollisionQueryCollector;
class hknpMaterialIdBaseDiscriminant;

typedef hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant> hknpBodyId;
typedef hkHandle<unsigned short, 65535, hknpMaterialIdBaseDiscriminant> hknpMaterialId;


struct hknpCollisionQuery
{
    hkPadSpu<hknpBSWorld*> m_filter;   // 0x00
    hknpQueryFilterData m_filterData;  // 0x08
    unsigned char m_levelOfDetail;     // 0x18
};

struct hknpRayCastQuery : public hknpCollisionQuery
{
    hkcdRay m_ray;                  // 0x20
    hkPadSpu<unsigned int> m_flags; // 0x50
};

struct hknpCollisionResult
{
    hkVector4f m_position;              // 0x00
    hkVector4f m_normal;                // 0x10
    hkPadSpu<float> m_fraction;         // 0x20
    hkUint32 m_queryBodyInfo[6];        // 0x28
    hkUint32 m_hitBodyInfo[6];          // 0x40
    int m_queryType;                    // 0x58
    hkPadSpu<unsigned int> m_hitResult; // 0x5c
};

struct hknpRayCastQueryResult : public hknpCollisionResult
{
};

class bhkPickData
{
public:
    bhkPickData(CFilter aiFilter, const NiPoint3& arFrom, const NiPoint3& arTo, float afRadius);

    hknpRayCastQuery npCastQuery;                   // 0x00
    hknpRayCastQueryResult npResult;                // 0x60
    hkRefPtr<const hknpBSWorld> spCastWorld;        // 0xc0
    unsigned __int64 CustomCollideLayers;           // 0xc8
    hknpCollisionQueryCollector* pnpCollector;      // 0xd0
    int eCollectorType;                             // 0xd8
    bool IncrementPickTime;                         // 0xdc
    bool AllowFailedPicks;                          // 0xdd
    bool bPickFailed;                               // 0xde
};

class TESObjectCELL : public TESObjectREFR
{
public:
    NiAVObject* Pick(bhkPickData& apickData);
};


class Script : public TESForm
{
public:
    static bool ParseParameters(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, unsigned int& auiOffset, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, ...);
    static bool PlaceThereFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, unsigned int& auiOffset);
};

namespace ScriptUtil
{
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > PlaceAtMeFunctionBase(TESObjectREFR* apRefObject, TESObject* apItem, unsigned int auiCount, const NiPoint3& akPosition, const NiPoint3& akRotation, float afDistance, bool abForcePersist, bool abInitiallyDisabled);
}

template <class T, class M> class BSPointerHandleManagerInterface
{
public:
    typedef T ObjectType;
    typedef BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > H;
    static bool GetSmartPointer(const H& arHandle, NiPointer<T>& arPtr);
};

template <class HandleManagerInterface>
class BSPointerHandleSmartPointer : public NiPointer<typename HandleManagerInterface::ObjectType>
{
public:
    BSPointerHandleSmartPointer(const typename HandleManagerInterface::H& arHandle)
    {
        HandleManagerInterface::GetSmartPointer(arHandle, *this);
    }
};

// Copies the id of a form into a script function's float return value, bit for bit.
// Q14: the game's build saw this helper's body (it stores through its second argument only), which lets the
// caller keep the placed reference's pointer across the call; noalias states the same for this build.
void __declspec(noalias) Script_PutNumericIDInFloat(const unsigned int& auiFormID, float& afReturnValue);

extern NiPointer<PlayerCharacter> pPlayer;

extern const float fHk2BSScaleSC_TESScriptFunctions;   // bhkConvert::fHk2BSScaleSC
extern const float DEG_180_TESScriptFunctions;   // DEG_180


// Returns a placement orientation facing opposite the ray direction on Z.
static inline NiPoint3 MakePlacedRotation(const NiPoint3& arDirection)
{
    NiPoint3 kRotation;
    kRotation.x = 0.0f;
    kRotation.y = 0.0f;
    kRotation.z = arDirection.GetZAngleFromVector() - DEG_180_TESScriptFunctions;
    return kRotation;
}

// src: PC_PDB_2019 0x1404f6d30
bool Script::PlaceThereFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, unsigned int& auiOffset)
{
    afReturnValue = 0.0f;
    TESObject* pitem = NULL;
    int icount = 1;
    int idistance = 0;
    int idirection = 0;
    int iforcepersist = 0;
    NiPoint3 location;
    NiPoint3 direction;

    if (!Script::ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pitem, &icount, &idistance, &idirection, &iforcepersist))
        return false;

    Main_spWorldRoot->m_spCamera->ViewPointToRay(0.0f, 0.0f, location, direction);
    // The crosshair pick uses the player's own collision filter with its filter info replaced.
    bhkPickData pickData(CFilter((pPlayer->Actor_GetCollisionFilter().m_filterInfo << 16) | 0x29), location, direction, 65536.0f);

    TESObjectCELL* pCell = pPlayer->pParentCell;
    NiAVObject* pHit = pCell->Pick(pickData);
    if (pHit)
    {
        const hkVector4f& hit = pickData.npResult.m_position;
        location.x = hit.getComponent(0).getReal() * fHk2BSScaleSC_TESScriptFunctions;
        TESObjectREFR* pRef = apRefObject;
        if (!pRef)
            pRef = pPlayer;
        location.y = hit.getComponent(1).getReal() * fHk2BSScaleSC_TESScriptFunctions;
        location.z = hit.getComponent(2).getReal() * fHk2BSScaleSC_TESScriptFunctions;
        BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spplacedref(
            ScriptUtil::PlaceAtMeFunctionBase(pRef, pitem, icount, location, MakePlacedRotation(direction), 1.0f, iforcepersist != 0, false));

        TESObjectREFR* pplaced = spplacedref;
        if (pplaced)
        {
            unsigned int iid = pplaced->iFormID;
            Script_PutNumericIDInFloat(iid, afReturnValue);
        }
    }
    else
    {
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("PlaceThereFunction: Failed to hit anything");
    }
    return true;
}
