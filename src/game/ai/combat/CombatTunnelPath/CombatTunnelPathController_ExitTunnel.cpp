#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSPointerHandle.h"
#include "BSUntypedPointerHandle_21_5.h"
#include "BSTSmartPointer_BSPathingCell_BSTSmartPointerIntrusiveRefCount.h"
#include "TESObjectREFR.h"
#include <math.h>
#include <float.h>
#include "NiPointer.h"
#include "shared/HandleManager.h"
#include "shared/CombatBlackboardKey.h"

extern float real_41200000;
extern float real_3eaaaa9f;
extern float AITimer_fTimer;
extern float fCombatPathingTunnelRestrictTime_uValue_str;
extern float fCombatAnticipateTime_uValue_str;

class Actor;

// The AI timer (start and target time) with a two-time constructor; the shared header carries the data members only.
// Q14: the blackboard call takes the timer as a temporary built by this constructor.
class AITimer
{
public:
    AITimer() {}
    AITimer(float afStartTime, float afTargetTime) : fStartTime(afStartTime), fTargetTime(afTargetTime) {}
    float fStartTime;    // 0x0
    float fTargetTime;   // 0x4
};
class BSPathingCell;
class BSPathingSolution;
class CombatPath;
class CombatPathingRequest;
class CombatTargetSelector;
class TES;
class CombatBlackboard;
class CombatController;

template <class Handle> class BSPointerHandleManager;
template <>
class BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >
{
public:
    class Entry
    {
    public:
        bool IsValid(unsigned int aiAge) const { return IsInUse() && QAge() == aiAge; }
        unsigned int QAge() const { return iHandleEntryBits & 0x3e00000; }
        unsigned int IsInUse() const { return iHandleEntryBits & 0x4000000; }

        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // The game's body of this look-up; a stale handle is cleared.
    // @f4-second-body 0x140023740
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arspSmartPointerOut)
    {
        if (arHandle.iBits)
        {
            const unsigned int uiEntryIndex = arHandle.iBits & 0x1fffff;
            const unsigned int uiEntryAge = arHandle.iBits & 0x3e00000;
            const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiEntryIndex];
            arspSmartPointerOut = static_cast<T*>(static_cast<BSHandleRefObject*>(rEntry.spPointer));
            if (!rEntry.IsValid(uiEntryAge) || (arspSmartPointerOut->m_uiRefCount >> 11) != uiEntryIndex)
            {
                arHandle.iBits = 0;
                arspSmartPointerOut = 0;
            }
        }
        else
        {
            arspSmartPointerOut = 0;
        }
        return arspSmartPointerOut != 0;
    }
};

// Q14: stand-in for the combat code's handle-to-smart-pointer scope object (the PDB local sptarget): it looks the handle up
// once; it is 16 bytes in the game's frame, so the object pointer is kept beside the smart pointer.
template <class T>
class CombatHandlePtr
{
public:
    CombatHandlePtr(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > aHandle)
    {
        BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(aHandle, spObject);
    }
    operator T*() const { return spObject; }
    NiPointer<T> spObject;
    T* pObject;
};

template<> class BSTSmartPointer<BSPathingSolution, ::BSTSmartPointerIntrusiveRefCount>
{
public:
    BSPathingSolution* pPtr;
    BSPathingSolution* operator->() const { return pPtr; }
    operator bool() const { return pPtr != 0; }
};

class BSPathingLocation
{
public:
    BSPathingLocation(const BSPathingLocation&);
    ~BSPathingLocation();
    bool ResolveNavMeshInfo();
    bool GetFastNavMeshTriLocation(struct BSFastNavmeshTriLocation&) const;

    NiPoint3 Location;
    const class BSNavmeshInfo* pNavMesh;
    const class BSTArray<const BSNavmeshInfo*, class BSTArrayHeapAllocator>* pNavMeshes;
    BSTSmartPointer<BSPathingCell, ::BSTSmartPointerIntrusiveRefCount> spCell;
    unsigned short usTriangle;
    unsigned char uiFlags;
    unsigned char uiClientData;
};

struct BSPathingSolutionNode
{
    BSPathingLocation location;
    uint8_t Queue[0x18];
};

class BSPathingSolution
{
public:
    uint8_t unknown000[0x90];
    BSPathingSolutionNode* pNodes;
    uint8_t unknown098[8];
    unsigned int uiNodeCount;
    const NiPoint3* QLastLocation() const { if (!uiNodeCount) return (const NiPoint3*)0; return &pNodes[uiNodeCount - 1].location.Location; }
};

struct BSNavmeshTriangle
{
    unsigned short usIndices[3];
    uint8_t unknown006[0x12];
};

class BSNavmeshInfo
{
public:
    uint8_t unknown000[0x10];
    const NiPoint3* pVertices;
    uint8_t SaveGame[0x10];
    const BSNavmeshTriangle* pTriangles;
};

struct BSFastNavmeshTriHandle
{
    const BSNavmeshInfo* pNavMesh;
    unsigned short usTriangle;
    uint8_t unknown00a[6];
};

struct BSFastNavmeshTriLocation : BSFastNavmeshTriHandle
{
    // Q14: the triangle's centre (the mean of its three vertices), returned by value.
    NiPoint3 GetCenter() const
    {
        const BSNavmeshTriangle& triangle = pNavMesh->pTriangles[usTriangle];
        NiPoint3 center = pNavMesh->pVertices[triangle.usIndices[0]];
        center += pNavMesh->pVertices[triangle.usIndices[1]];
        center += pNavMesh->pVertices[triangle.usIndices[2]];
        center *= real_3eaaaa9f;
        return center;
    }
    NiPoint3 Location;
};

class CombatPathingRequest
{
public:
    uint8_t unknown000[0x144];
    unsigned int uiFlags;
};

class CombatPath
{
public:
    virtual ~CombatPath();
    virtual void DeleteThis();
    virtual void GetObjectType();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void Update();
    virtual void Queue();
    virtual void Start();
    virtual void unknown040();
    virtual void unknown048();
    virtual void GetPathDistance();
    virtual void CheckFinalPathSegment();
    virtual void CalculatePathLocation();
    virtual void unknown068();
    virtual void unknown070();
    virtual void SetAccelerationDecelerationMult();
    virtual void GetPathRequest();
    virtual CombatPathingRequest* GetRequest() const;
};

class BGSMaterialType
{
public:
    uint8_t unknown000[0x7c];
    unsigned int uiFlags;
    bool QCanTunnel() const { return ((uiFlags >> 2) & 1) != 0; }
};

class TES
{
public:
    BGSMaterialType* GetMaterial(const NiPoint3&);
};

extern TES* tes_2; // tes

class ActionInput
{
public:
    struct Data
    {
        Data(int aiData) : iData(aiData) {}
        Data(unsigned int auiData) : uiData(auiData) {}
        Data(float afData) : fData(afData) {}
        Data(bool abData) : iData(abData ? 1 : 0) {}
        union
        {
            float fData;
            int iData;
            unsigned int uiData;
        };
    };
};

class CombatAnimation
{
public:
    enum ANIM { ANIM_036 = 0x24 };
    static bool Execute(Actor*, ANIM, ActionInput::Data);
};


class CombatBlackboard
{
public:
    template<class T> void Set(const CombatBlackboardKey<T>&, const T&);
};

extern CombatBlackboardKey<AITimer> CombatTunnelPathRestrictTimerKey;

class CombatController
{
public:
    uint8_t unknown000[0x58];
    CombatBlackboard* pCombatBlackboard;
};

class CombatUtilities
{
public:
    static void CalculateAnticipatedLocation(TESObjectREFR*, float, NiPoint3&);
};

bool CanTunnel(const NiPoint3&); // CanTunnel

class Actor : public TESObjectREFR
{
public:
    virtual void unknown250();
    virtual void unknown258();
    virtual void unknown260();
    virtual void unknown268();
    virtual void unknown270();
    virtual void unknown278();
    virtual void unknown280();
    virtual void unknown288();
    virtual void unknown290();
    virtual void unknown298();
    virtual void unknown2a0();
    virtual void unknown2a8();
    virtual void unknown2b0();
    virtual void unknown2b8();
    virtual void unknown2c0();
    virtual void unknown2c8();
    virtual void unknown2d0();
    virtual void unknown2d8();
    virtual void unknown2e0();
    virtual void unknown2e8();
    virtual void unknown2f0();
    virtual void unknown2f8();
    virtual void unknown300();
    virtual void unknown308();
    virtual void unknown310();
    virtual void unknown318();
    virtual void unknown320();
    virtual void unknown328();
    virtual void unknown330();
    virtual void unknown338();
    virtual void unknown340();
    virtual void unknown348();
    virtual void unknown350();
    virtual void unknown358();
    virtual void unknown360();
    virtual void unknown368();
    virtual void unknown370();
    virtual void unknown378();
    virtual void unknown380();
    virtual void unknown388();
    virtual void unknown390();
    virtual void unknown398();
    virtual void unknown3a0();
    virtual void unknown3a8();
    virtual void unknown3b0();
    virtual void unknown3b8();
    virtual void unknown3c0();
    virtual void unknown3c8();
    virtual void unknown3d0();
    virtual void unknown3d8();
    virtual void unknown3e0();
    virtual void unknown3e8();
    virtual void unknown3f0();
    virtual void unknown3f8();
    virtual void unknown400();
    virtual void unknown408();
    virtual void unknown410();
    virtual void unknown418();
    virtual void unknown420();
    virtual void unknown428();
    virtual void unknown430();
    virtual void unknown438();
    virtual void unknown440();
    virtual void unknown448();
    virtual void unknown450();
    virtual void unknown458();
    virtual void unknown460();
    virtual void unknown468();
    virtual void unknown470();
    virtual void unknown478();
    virtual void unknown480();
    virtual void unknown488();
    virtual void unknown490();
    virtual void unknown498();
    virtual void unknown4a0();
    virtual void unknown4a8();
    virtual void unknown4b0();
    virtual void unknown4b8();
    virtual void unknown4c0();
    virtual void unknown4c8();
    virtual void unknown4d0();
    virtual void unknown4d8();
    virtual void unknown4e0();
    virtual void unknown4e8();
    virtual void unknown4f0();
    virtual void unknown4f8();
    virtual void unknown500();
    virtual void unknown508();
    virtual void unknown510();
    virtual void unknown518();
    virtual void unknown520();
    virtual void unknown528();
    virtual void unknown530();
    virtual void unknown538();
    virtual void unknown540();
    virtual void unknown548();
    virtual void unknown550();
    virtual void unknown558();
    virtual void unknown560();
    virtual void unknown568();
    virtual void unknown570();
    virtual void unknown578();
    virtual void unknown580();
    virtual void unknown588();
    virtual void unknown590();
    virtual void unknown598();
    virtual void unknown5a0();
    virtual void unknown5a8();
    virtual void unknown5b0();
    virtual void unknown5b8();
    virtual void unknown5c0();
    virtual void unknown5c8();
    virtual void unknown5d0();
    virtual void unknown5d8();
    virtual void unknown5e0();
    virtual void unknown5e8();
    virtual void unknown5f0();
    virtual void unknown5f8();
    virtual bool IsDead(bool abDead) const;
    virtual void unknown608();
    virtual void unknown610();
    virtual void unknown618();
    virtual void unknown620();
    virtual void unknown628();
    virtual void unknown630();
    virtual float GetHeading() const;
    virtual void unknown640();
    virtual void unknown648();
    virtual void SetPosition(const NiPoint3& kLocation, bool abForce);
    void SetHeading(float fHeading);

    uint8_t unknown110[0x218];
    CombatController* pCombatController;
    uint8_t unknown330Bytes[0x50];
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hCurrentCombatTarget;
};

class CombatTunnelPathController
{
protected:
    void ExitTunnel(Actor* apActor, CombatPath* apPath); // src: PC_PDB_2019 0x1409ba4d0
public:
    uint8_t unknown000[0x18];
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActor;
    BSTSmartPointer<BSPathingSolution, ::BSTSmartPointerIntrusiveRefCount> spPath;
    NiPointer<CombatTargetSelector> spTargetSelector;
    AITimer TunnelTimer;
    AITimer UpdateTimer;
    uint8_t unknown040[8];
};

void CombatTunnelPathController::ExitTunnel(Actor* apActor, CombatPath* apPath)
{
    if (apActor->IsDead(false))
        return;

    unsigned int exitIndex;
    unsigned int pathIndex;
    exitIndex = pathIndex = -1;
    for (int i = spPath ? (int)spPath->uiNodeCount - 1 : -1; i >= 0 && exitIndex == -1; --i) // stop once the exit point is found
    {
        if ((spPath->pNodes[i].location.uiClientData & 8) != 0)
            exitIndex = i;
    }
    if (exitIndex != -1)
    {
        BSPathingLocation exitLocation(spPath->pNodes[exitIndex].location);
        pathIndex = exitIndex + 1;

        BGSMaterialType* material = tes_2->GetMaterial(*spPath->QLastLocation());
        if (material != 0 && material->QCanTunnel())
        {
            apActor->SetPosition(*spPath->QLastLocation(), true);
            pathIndex = -1;
        }
        else
        {
            const NiPoint3* lastLocation = spPath->QLastLocation();
            if (!(fabsf(lastLocation->x - exitLocation.Location.x) < real_41200000 &&
                  fabsf(lastLocation->y - exitLocation.Location.y) < real_41200000) &&
                CanTunnel(exitLocation.Location))
            {
                apActor->SetPosition(exitLocation.Location, true);
            }
            else if (exitLocation.ResolveNavMeshInfo())
            {
                BSFastNavmeshTriLocation exitTriangleLocation;
                if (exitLocation.GetFastNavMeshTriLocation(exitTriangleLocation))
                {
                    apActor->SetPosition(exitTriangleLocation.GetCenter(), true);
                }
                else
                    pathIndex = -1;
            }
            else
                pathIndex = -1;
        }

        BSPathingSolution* solution = spPath.pPtr; // Q14: the pathing solution read once for the forward scan (the PDB lists no such local)
        while (pathIndex < solution->uiNodeCount &&
               fabsf(solution->pNodes[pathIndex].location.Location.x - exitLocation.Location.x) < real_41200000 &&
               fabsf(solution->pNodes[pathIndex].location.Location.y - exitLocation.Location.y) < real_41200000)
            ++pathIndex;
    }

    if (CombatAnimation::Execute(apActor, CombatAnimation::ANIM_036, 0) && apPath)
    {
        CombatPathingRequest* request = apPath->GetRequest();
        request->uiFlags &= 0x3fffffff;
        request->uiFlags |= 0x80000000;
        if (apActor->pCombatController)
        {
            CombatBlackboard* blackboard = apActor->pCombatController->pCombatBlackboard; // Q14: the combat blackboard pointer, kept for the bytes (the PDB lists no such local)
            blackboard->Set<AITimer>(CombatTunnelPathRestrictTimerKey, AITimer(AITimer_fTimer, fCombatPathingTunnelRestrictTime_uValue_str));
        }
        TunnelTimer.fStartTime = -FLT_MAX;
        TunnelTimer.fTargetTime = -FLT_MAX;
    }

    if (spPath && pathIndex < spPath->uiNodeCount)
    {
        NiPoint3 vec;
        vec = spPath->pNodes[pathIndex].location.Location - apActor->data.Location;
        apActor->SetHeading(vec.GetZAngleFromVector());
    }
    else
    {
        CombatHandlePtr<Actor> sptarget(apActor->hCurrentCombatTarget);
        if (sptarget)
        {
            NiPoint3 targetLocation;
            NiPoint3 vec;
            CombatUtilities::CalculateAnticipatedLocation(sptarget, fCombatAnticipateTime_uValue_str, targetLocation);
            vec = targetLocation - apActor->data.Location;
            float heading;
            if (vec.x == 0.0f && vec.y == 0.0f)
                heading = apActor->GetHeading();
            else
                heading = vec.GetZAngleFromVector();
            apActor->SetHeading(heading);
        }
    }
}
