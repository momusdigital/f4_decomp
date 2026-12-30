// Functions of shared/ai/Package in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include <math.h>
#include "TESForm.h"
#include <intrin.h>

// @f4 0x14071a940  shared/ai/Package.cpp:6530
namespace ns_TESPackage_GetLocationRadius {
// src: PC_PDB_2019 (NiPoint3)
struct NiPoint3
{
    NiPoint3() {}
    NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
    NiPoint3& operator-=(const NiPoint3& other) { x -= other.x; y -= other.y; z -= other.z; return *this; }
    NiPoint3 operator-(const NiPoint3& other) const { return NiPoint3(x - other.x, y - other.y, z - other.z); }

    float x, y, z;
};

class TESForm
{
public:
    virtual ~TESForm();

    uint8_t pad08[0x1a - 0x08];
    uint8_t cFormType;          // 1a
    uint8_t pad1b[0x20 - 0x1b];
};

class TESBoundObject : public TESForm
{
public:
    // src: reasoned name (TESBoundObject::GetBoundMax, out of line)
    NiPoint3 GetBoundMax() const;
    // src: reasoned name (TESBoundObject::GetBoundMin, out of line)
    NiPoint3 GetBoundMin() const;
};

class TESObjectREFR : public TESForm
{
public:
    uint8_t pad20[0xe0 - 0x20];
    TESBoundObject* pObjectReference;   // e0
};

class Actor;

// src: PC_PDB_2019 (PackageLocation)
class PackageLocation
{
public:
    TESObjectREFR* GetRunningPackageLocReference(Actor* apActor);

private:
    friend class TESPackage;
    uint32_t GetRadius() const;
};

class TESPackage : public TESForm
{
public:
    uint32_t GetLocationRadius(Actor* apActor);

    uint8_t pad20[0x38 - 0x20];
    PackageLocation* pPackLoc;          // 38
};

// src: PC_PDB_2019 0x14071a940
uint32_t TESPackage::GetLocationRadius(Actor* apActor)
{
    PackageLocation* location = pPackLoc;
    if (location) {
        TESObjectREFR* ref = location->GetRunningPackageLocReference(apActor);
        if (ref) {
            TESBoundObject* object = ref->pObjectReference;
            if (object->cFormType == 0x1b && (float)location->GetRadius() == 0.0f) {
                NiPoint3 dimensions = object->GetBoundMax();
                dimensions -= object->GetBoundMin();
                float smallest = dimensions.x;
                if (smallest >= dimensions.y)
                    smallest = dimensions.y;
                if (smallest >= dimensions.z)
                    smallest = dimensions.z;
                return (uint32_t)(smallest * 0.5f);
            }
        }
        return location->GetRadius();
    }
    return 0;
}
}   // namespace ns_TESPackage_GetLocationRadius

// @f4 0x14071b6f0  shared/ai/Package.cpp:6746
namespace ns_TESPackage_IsActorAtLocation {
class TESForm
{
public:
    virtual ~TESForm();
    virtual void GetFormComponentType(); virtual void InitializeDataComponent(); virtual void ClearDataComponent(); virtual void InitComponent(); virtual void vf05();
    virtual void vf06(); virtual void InitializeData(); virtual void ClearData(); virtual void Load(); virtual void LoadPartial();
    virtual void LoadEdit(); virtual void CreateDuplicateForm(); virtual void AddChange(); virtual void RemoveChange(); virtual void FindInFileFast();
    virtual void CheckSaveGame(); virtual void SaveGame(); virtual void LoadGame(); virtual void InitLoadGame(); virtual void FinishLoadGame();
    virtual void Revert(); virtual void InitItemImpl(); virtual void GetRevertFile(); virtual void GetDescriptionOwnerFile(); virtual void GetSavedFormType();
    virtual void GetFormDetailedString(); virtual void GetKnown(); virtual void GetRandomAnim(); virtual void GetPlayable();
    virtual bool IsHeadingMarker() const;

    uint8_t pad08[0x1a - 0x08];
    uint8_t cFormType;          // 1a
    uint8_t pad1b[0x20 - 0x1b];
};

// src: reasoned name (a base object the packages give the default radius, compared by pointer)
extern TESForm* pXMarker;

class TESWorldSpace;

// src: PC_PDB_2019 (TESObjectCELL)
class TESObjectCELL : public TESForm
{
public:
    bool IsInterior() const { return (cCellFlags & 1) != 0; }

    uint8_t pad20[0x40 - 0x20];
    uint16_t cCellFlags;        // 40
};

class TESObjectREFR : public TESForm
{
public:
    virtual void vr1f();
    virtual void vr20();
    virtual void vr21();
    virtual void vr22();
    virtual void vr23();
    virtual void vr24();
    virtual void vr25();
    virtual void vr26();
    virtual void vr27();
    virtual void vr28();
    virtual void vr29();
    virtual void vr2a();
    virtual void vr2b();
    virtual void vr2c();
    virtual void vr2d();
    virtual void vr2e();
    virtual void vr2f();
    virtual void vr30();
    virtual void vr31();
    virtual void vr32();
    virtual void vr33();
    virtual void vr34();
    virtual void vr35();
    virtual void vr36();
    virtual void vr37();
    virtual void vr38();
    virtual void vr39();
    virtual void vr3a();
    virtual void vr3b();
    virtual void vr3c();
    virtual void vr3d();
    virtual void vr3e();
    virtual void vr3f();
    virtual void vr40();
    virtual void vr41();
    virtual void vr42();
    virtual void vr43();
    virtual void vr44();
    virtual void vr45();
    virtual void vr46();
    virtual void vr47();
    virtual void vr48();
    virtual void vr49();
    virtual void vr4a();
    virtual void vr4b();
    virtual void vr4c();
    virtual void vr4d();
    virtual void vr4e();
    virtual void vr4f();
    virtual void vr50();
    virtual void vr51();
    virtual void vr52();
    virtual void vr53();
    virtual void vr54();
    virtual void vr55();
    virtual void vr56();
    virtual void vr57();
    virtual void vr58();
    virtual void vr59();
    virtual void vr5a();
    virtual void vr5b();
    virtual void vr5c();
    virtual void vr5d();
    virtual void vr5e();
    virtual void vr5f();
    virtual void vr60();
    virtual void vr61();
    virtual void vr62();
    virtual void vr63();
    virtual void vr64();
    virtual void vr65();
    virtual void vr66();
    virtual void vr67();
    virtual void vr68();
    virtual void vr69();
    virtual void vr6a();
    virtual void vr6b();
    virtual void vr6c();
    virtual void vr6d();
    virtual void vr6e();
    virtual void vr6f();
    virtual void vr70();
    virtual void vr71();
    virtual void vr72();
    virtual void vr73();
    virtual void vr74();
    virtual void vr75();
    virtual void vr76();
    virtual void vr77();
    virtual void vr78();
    virtual void vr79();
    virtual void vr7a();
    virtual void vr7b();
    virtual void vr7c();
    virtual void vr7d();
    virtual void vr7e();
    virtual void vr7f();
    virtual void vr80();
    virtual void vr81();
    virtual void vr82();
    virtual void vr83();
    virtual void vr84();
    virtual void vr85();
    virtual void vr86();
    virtual void vr87();
    virtual void vr88();
    virtual void vr89();
    virtual void vr8a();
    virtual void vr8b();
    virtual void vr8c();
    virtual void vr8d();
    virtual void vr8e();
    virtual void vr8f();
    virtual void vr90();
    virtual void vr91();
    virtual void vr92();
    virtual void vr93();
    virtual void vr94();
    virtual void vr95();
    virtual void vr96();
    virtual void vr97();
    virtual void vr98();
    virtual void vr99();
    virtual void vr9a();
    virtual void vr9b();
    virtual void vr9c();
    virtual void vr9d();
    virtual void vr9e();
    virtual void vr9f();
    virtual void vra0();
    virtual void vra1();
    virtual void vra2();
    virtual void vra3();
    virtual void vra4();
    virtual void vra5();
    virtual void vra6();
    virtual void vra7();
    virtual void vra8();
    virtual void vra9();
    virtual void vraa();
    virtual void vrab();
    virtual void vrac();
    virtual void vrad();
    virtual void vrae();
    virtual void vraf();
    virtual void vrb0();
    virtual void vrb1();
    virtual void vrb2();
    virtual void vrb3();
    virtual void vrb4();
    virtual void vrb5();
    virtual void vrb6();
    virtual void vrb7();
    virtual void vrb8();
    virtual void vrb9();
    virtual void vrba();
    virtual void vrbb();
    virtual void vrbc();
    virtual void vrbd();
    virtual void vrbe();
    virtual void vrbf();
    virtual void vrc0();
    virtual void vrc1();
    virtual void vrc2();
    virtual void vrc3();
    virtual void vrc4();
    virtual void vrc5();
    virtual void vrc6();
    virtual void vrc7();
    virtual void vrc8();
    virtual void vrc9();
    virtual void vrca();
    virtual void vrcb();
    virtual void vrcc();
    virtual void vrcd();
    virtual void vrce();
    virtual void vrcf();
    virtual void vrd0();
    virtual void vrd1();
    virtual void vrd2();
    virtual void vrd3();
    virtual void vrd4();
    virtual void vrd5();
    virtual void vrd6();
    virtual void vrd7();
    virtual void vrd8();
    virtual void vrd9();
    virtual void vrda();
    virtual void vrdb();
    virtual void vrdc();
    virtual void vrdd();
    virtual void vrde();
    virtual void vrdf();
    virtual void vre0();
    virtual void vre1();
    virtual void vre2();
    virtual void vre3();
    virtual void vre4();
    virtual void vre5();
    virtual void vre6();
    virtual void vre7();
    virtual void vre8();
    virtual void vre9();
    virtual void vrea();
    virtual void vreb();
    virtual void vrec();
    virtual void vred();
    virtual void vree();
    virtual void vref();
    virtual void vrf0();
    virtual void vrf1();
    virtual void vrf2();
    virtual void vrf3();
    virtual void vrf4();
    virtual void vrf5();
    virtual void vrf6();
    virtual void vrf7();
    virtual void vrf8();
    virtual void vrf9();
    virtual void vrfa();
    virtual void vrfb();
    virtual void vrfc();
    virtual void vrfd();
    virtual void vrfe();
    virtual void vrff();
    virtual void vr100();
    virtual void vr101();
    virtual void vr102();
    virtual void vr103();
    virtual void vr104();
    virtual void vr105();
    virtual void vr106();
    virtual void vr107();
    virtual void vr108();
    // src: reasoned name (slot 265, whether the reference is within the radius of a point)
    virtual bool IsInRange(const NiPoint3& arPoint, float afRadius, bool abUseBounds, bool abUseZ);

    bool IsFurniture() const;
    TESWorldSpace* GetWorldspace();
    // src: symbol map (TESObjectREFR::GetModelBoundXYSize)
    float GetModelBoundSize();

    uint8_t pad20[0xb8 - 0x20];
    TESObjectCELL* parentCell;  // b8
    NiPoint3 angle;             // c0
    uint8_t padcc[0xd0 - 0xcc];
    NiPoint3 location;          // d0
    uint8_t paddc[0xe0 - 0xdc];
    TESForm* pObjectReference;  // e0
};

// src: PC_PDB_2019 (SIT_SLEEP_STATE)
enum SIT_SLEEP_STATE
{
};

// src: symbol map (ActorState)
class ActorState
{
public:
    virtual ~ActorState();
    virtual void vs01(); virtual void vs02(); virtual void vs03(); virtual void vs04(); virtual void vs05();
    virtual void vs06(); virtual void vs07(); virtual void vs08(); virtual void vs09(); virtual void vs0a();
    virtual void vs0b(); virtual void vs0c(); virtual void vs0d(); virtual void vs0e(); virtual void vs0f();
    virtual void vs10(); virtual void vs11(); virtual void vs12(); virtual void vs13(); virtual void vs14();
    virtual void vs15(); virtual void vs16(); virtual void vs17(); virtual void vs18(); virtual void vs19();
    virtual void vs1a(); virtual void vs1b(); virtual void vs1c(); virtual void vs1d(); virtual void vs1e();
    virtual void vs1f(); virtual void vs20(); virtual void vs21(); virtual void vs22(); virtual void vs23();

    SIT_SLEEP_STATE GetSitSleepState() const { return DoGetSitSleepState(); }

protected:
    virtual SIT_SLEEP_STATE DoGetSitSleepState() const;   // slot 36
};

// src: PC_PDB_2019 (AIProcess)
class AIProcess
{
public:
    // src: symbol map (AIProcess::GetFurnitureEntryPosition)
    const NiPoint3* GetFurnitureEntryPosition();
    // src: symbol map (AIProcess::GetActorMountEntryPosition)
    const NiPoint3* GetActorMountEntryPosition();
};

class Actor : public TESObjectREFR
{
public:
    bool HasEditorLocation();
    // src: symbol map (Actor::GetProcessLevel)
    int GetProcessLevel();

    // src: reasoned name (bit 3 of the actor's flag word, checked before using the mount entry position)
    bool IsMountingActor() const { return (uiBoolBits >> 3) & 1; }
    // src: reasoned name (bit 1 of the actor's flag word, the actor others can mount)
    bool IsMountable() const { return (uiBoolBits >> 1) & 1; }

    uint8_t pade8[0x128 - 0xe8];
    ActorState actorState;      // 128
    uint8_t pad130[0x300 - 0x130];
    AIProcess* currentProcess;  // 300
    uint8_t pad308[0x43c - 0x308];
    uint32_t uiBoolBits;        // 43c
};

// src: PC_PDB_2019 (PACK_LOC_TYPE)
enum PACK_LOC_TYPE
{
};

// src: PC_PDB_2019 (PackageLocation)
class PackageLocation
{
public:
    PACK_LOC_TYPE GetLocType() const;
    TESObjectCELL* GetAsInteriorCell(Actor& arActor) const;
    bool IsRefAtLocationTrigger(Actor* apActor, TESObjectREFR* apRef, bool& abTriggered);

private:
    uint32_t GetRadius() const;

    friend class TESPackage;
};

class TESPackage : public TESForm
{
public:
    virtual bool IsActorAtLocation(Actor* apActor, bool bignoredistance, float afExtraRadius, bool bInfurniture);

    TESWorldSpace* GetLocationWorld(Actor* apActor);
    // src: symbol map (TESPackage::GetLocationCell; the map binds the name to 0x14071aed0)
    TESObjectCELL* GetLocationCell(Actor* apActor);
    const NiPoint3 GetLocationCoord(Actor* apActor);
    uint32_t GetLocationRadius(Actor* apActor);
    TESObjectREFR* GetLocationReference(Actor* apActor);

    uint8_t pad20[0x38 - 0x20];
    PackageLocation* pPackLoc;  // 38
};

// src: PC_PDB_2019 0x14071b6f0
bool TESPackage::IsActorAtLocation(Actor* apActor, bool bignoredistance, float afExtraRadius, bool bInfurniture)
{
    bool bResult = false;
    if (pPackLoc && apActor) {
        const SIT_SLEEP_STATE eState = apActor->actorState.GetSitSleepState();
        if (!bInfurniture && (eState == 3 || eState == 7))
            bInfurniture = true;
        if (pPackLoc->GetLocType() == 3 && !apActor->HasEditorLocation()) {
            bResult = true;
        } else {
            TESWorldSpace* pWorld = GetLocationWorld(apActor);
            TESObjectCELL* pCell = GetLocationCell(apActor);
            if (pCell && !pCell->IsInterior())
                pCell = 0;
            TESWorldSpace* pActorWorld = apActor->GetWorldspace();
            TESObjectCELL* pActorCell = apActor->parentCell;
            bool bSameArea = false;
            bool bInteriorHit = false;
            if (pActorCell && pActorCell->IsInterior()) {
                if (pActorCell == pCell) {
                    if (pPackLoc && pPackLoc->GetAsInteriorCell(*apActor))
                        bInteriorHit = true;
                    else
                        bSameArea = true;
                }
            } else if (!pCell) {
                bSameArea = pActorWorld == pWorld;
            }
            if (bInteriorHit) {
                bResult = true;
            } else if (!bSameArea) {
                bResult = false;
            } else {
                bool btriggered = false;
                if (pPackLoc && (float)pPackLoc->GetRadius() == 0.0f && pPackLoc->IsRefAtLocationTrigger(apActor, apActor, btriggered)) {
                    bResult = btriggered;
                } else {
                    int iRadius = GetLocationRadius(apActor);
                    if (bignoredistance) {
                        iRadius = 0;
                    } else {
                        if (afExtraRadius != -1.0f)
                            iRadius += (int)afExtraRadius;
                        if (iRadius > 0)
                            bInfurniture = false;
                    }
                    bool bExactRadius = false;
                    NiPoint3 loccoord = GetLocationCoord(apActor);
                    TESObjectREFR* pRef = 0;
                    if (pPackLoc)
                        pRef = GetLocationReference(apActor);
                    if (!iRadius && pPackLoc) {
                        if (pRef) {
                            if (pRef->IsFurniture() && pRef->pObjectReference && apActor->currentProcess) {
                                if (apActor->GetProcessLevel() == 0)
                                    loccoord = *apActor->currentProcess->GetFurnitureEntryPosition();
                                iRadius = 20;
                                bExactRadius = true;
                            } else if (pRef->pObjectReference->IsHeadingMarker() || pRef->pObjectReference == pXMarker) {
                                iRadius = 20;
                                bExactRadius = true;
                            } else {
                                Actor* pRefActor = pRef->cFormType == 0x41 ? static_cast<Actor*>(pRef) : 0;
                                if (pRefActor) {
                                    if (apActor->GetProcessLevel() == 0 && apActor->IsMountingActor() && pRefActor->IsMountable()) {
                                        loccoord = *apActor->currentProcess->GetActorMountEntryPosition();
                                        iRadius = 20;
                                        bExactRadius = true;
                                    } else if (pRefActor->actorState.GetSitSleepState() == 7) {
                                        iRadius = 90;
                                        bExactRadius = true;
                                    } else {
                                        iRadius = (int)pRef->GetModelBoundSize() + 20;
                                    }
                                } else {
                                    iRadius = (int)pRef->GetModelBoundSize();
                                    const int type = pRef->pObjectReference->cFormType;
                                    if (type != 0x1b && type != 0x1f && type != 0x24 && type != 0x25)
                                        iRadius += 20;
                                    if (iRadius < 0)
                                        iRadius = 0;
                                }
                            }
                        } else if (pPackLoc->GetLocType() == 3) {
                            iRadius = 10;
                            bExactRadius = true;
                        }
                    }
                    if (GetLocationRadius(apActor) <= 20 && pRef && (pRef->pObjectReference->IsHeadingMarker() || pRef->pObjectReference == pXMarker))
                        bExactRadius = true;
                    float fRadius;
                    if (iRadius)
                        fRadius = (float)iRadius;
                    else
                        fRadius = 100.0f;
                    if (bInfurniture && pRef && pRef->IsFurniture() && apActor->currentProcess) {
                        const float fDX = loccoord.x - apActor->location.x;
                        const float fDY = loccoord.y - apActor->location.y;
                        if (!(sqrtf(fDX * fDX + fDY * fDY) >= 100.0f) && (eState == 3 || eState == 7))
                            bResult = true;
                    } else {
                        bResult = apActor->IsInRange(loccoord, fRadius, !bExactRadius, true);
                    }
                }
            }
        }
    }
    return bResult;
}
}   // namespace ns_TESPackage_IsActorAtLocation

// @f4 0x14071c330  shared/ai/Package.cpp:7078
namespace ns_TESPackage_IsTargetAtLocation {
class Actor;
class TESWorldSpace;

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject() throw();
    virtual void DeleteThis() throw();
    void IncRefCount() throw() { _InterlockedIncrement(reinterpret_cast<long*>(&refCount)); }
    void DecRefCount() throw() {
        unsigned newRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&refCount));
        if ((newRefCount & 0x3ff) == 0)
            DeleteThis();
    }
    unsigned refCount;
};

class TESObjectCELL : public TESForm {
public:
    char pad20[0x40 - 0x20];
    unsigned char cellFlags;
};

class NiPoint3 {
public:
    float x, y, z;
    bool IsWithinXY(const NiPoint3& arPoint, float afRadius) const throw() {
        return fabsf(x - arPoint.x) < afRadius && fabsf(y - arPoint.y) < afRadius;
    }
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    TESWorldSpace* GetWorldspace() throw();
    char pad30[0xb8 - 0x30];
    TESObjectCELL* parentCell;
    char padc0[0xd0 - 0xc0];
    NiPoint3 location;
};

class BSPointerHandle {
public:
    BSPointerHandle(unsigned h = 0) : handle(h) {}
    const unsigned* Raw() const { return &handle; }
    unsigned handle;
};

class Actor : public TESObjectREFR {
public:
    BSPointerHandle GetCurrentTarget() throw();
};

struct HandleEntry {
    unsigned state;
    BSHandleRefObject* object;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

struct SmartPtr;
bool ResolveHandle(const unsigned*, SmartPtr&) throw();
struct SmartPtr {
    TESObjectREFR* p;
    __forceinline SmartPtr(const unsigned* ahHandle) throw() : p(0) { ResolveHandle(ahHandle, *this); }
    ~SmartPtr() throw() { if (p) p->DecRefCount(); }
    void Set(TESObjectREFR* value) throw() {
        TESObjectREFR* old = p;
        if (old != value) {
            if (value)
                value->IncRefCount();
            p = value;
            if (old)
                old->DecRefCount();
        }
    }
};

inline bool ResolveHandle(const unsigned* ahHandle, SmartPtr& out) throw()
{
    if (*ahHandle) {
        unsigned index = *ahHandle & 0x1fffff;
        unsigned age = *ahHandle & 0x3e00000;
        HandleEntry& entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
        out.Set(static_cast<TESObjectREFR*>(entry.object));
        if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age || (out.p->refCount >> 11) != index)
            out.Set(0);
    } else
        out.Set(0);
    return out.p != 0;
}

class PackageLocation {
public:
    bool IsRefAtLocationTrigger(Actor* apPackOwner, TESObjectREFR* apRef, bool& abRefInsideTriggerOut) throw();
};

class TESPackage : public TESForm {
public:
    virtual bool IsTargetAtLocation(Actor* apActor, int aiExtraRadius);
    TESWorldSpace* GetLocationWorld(Actor* apActor) throw();
    unsigned GetLocationRadius(Actor* apActor) throw();
    TESObjectREFR* GetLocationReference(Actor* apActor) throw();
    const NiPoint3 GetLocationCoord(Actor* apActor) throw();

    char pad20[0x38 - 0x20];
    PackageLocation* pPackLoc;
};

extern TESObjectCELL* TESPackage_GetLocationCell(TESPackage* self, Actor* apActor) throw();  // TESPackage::GetLocationCell
extern float TESObjectREFR_GetModelBoundSize(const TESObjectREFR* self) throw();  // TESObjectREFR::GetModelBoundXYSize
extern float fAIDistanceRadiusMinLocation_uValue_str;

// src: PC_PDB_2019 0x14071c330
bool TESPackage::IsTargetAtLocation(Actor* apActor, int aiExtraRadius)
{
    if (!apActor)
        return false;
    SmartPtr sptargref(apActor->GetCurrentTarget().Raw());
    TESObjectREFR* ptarget = sptargref.p;
    if (!ptarget)
        return false;
    TESWorldSpace* ptargetWorld = ptarget->GetWorldspace();
    TESObjectCELL* ptargetCell = ptarget->parentCell;
    if (ptargetCell && !(ptargetCell->cellFlags & 1))
        ptargetCell = 0;
    TESWorldSpace* plocWorld = GetLocationWorld(apActor);
    TESObjectCELL* plocCell = TESPackage_GetLocationCell(this, apActor);
    if (plocCell && !(plocCell->cellFlags & 1))
        plocCell = 0;
    if (plocCell) {
        if (plocCell != ptargetCell)
            return false;
    } else if (ptargetCell || plocWorld != ptargetWorld) {
        return false;
    }
    PackageLocation* ploc = pPackLoc;
    bool btriggered = false;
    if (ploc && ploc->IsRefAtLocationTrigger(apActor, ptarget, btriggered))
        return btriggered;
    int iradius = GetLocationRadius(apActor);
    if (!iradius && ploc) {
        TESObjectREFR* plocRef = GetLocationReference(apActor);
        if (plocRef)
            iradius = static_cast<int>(TESObjectREFR_GetModelBoundSize(plocRef));
    }
    float fradius = iradius > 0 ? static_cast<float>(iradius) : fAIDistanceRadiusMinLocation_uValue_str;
    bool bresult = false;
    if (GetLocationCoord(apActor).IsWithinXY(ptarget->location, fradius))
        bresult = true;
    return bresult;
}
}   // namespace ns_TESPackage_IsTargetAtLocation

// @f4 0x14071e0c0  shared/ai/Package.cpp:8496
namespace ns_TESPackage_FormMatchesPackageObjectType {
// src: STRING, package object category names
enum PackageObjectType : unsigned {
    None = 0,
    Activators = 1,
    Armor = 2,
    Books = 3,
    Containers = 4,
    Doors = 5,
    Ingredients = 6,
    Lights = 7,
    Miscellaneous = 8,
    Flora = 9,
    Furniture = 10,
    AnyWeapon = 11,
    Ammo = 12,
    Keys = 13,
    Alchemy = 14,
    Food = 15,
    Clothing = 16,
    Wearable = 17,
    NoWeapon = 18,
    MeleeWeapons = 19,
    RangedWeapons = 20,
    AnySpell = 21,
    TargetSpells = 22,
    TouchSpells = 23,
    SelfSpells = 24,
    Actors = 25,
    Beds = 26,
    Chairs = 27,
    Shouts = 28,
    HeadtrackMarkers = 29
};

// src: modding community
enum class FormType : unsigned char {
    Activator = 27,
    Armor = 29,
    Book = 30,
    Container = 31,
    Door = 32,
    Ingredient = 33,
    Light = 34,
    MiscItem = 35,
    Static = 36,
    Tree = 40,
    Flora = 41,
    Furniture = 42,
    Weapon = 43,
    Ammo = 44,
    NPC = 45,
    Key = 47,
    Alchemy = 48,
    Terminal = 55,
    Shout = 123,
    ConstructibleObject = 143
};

struct TESForm;
struct FormMethods {
    void *baseOperations[31];
    bool (*IsHeadtrackMarker)(const TESForm *);
    void *formOperations[75];
    int (*GetDelivery)(const TESForm *);
    void *itemOperations[5];
    bool (*IsFood)(const TESForm *);
};
class TESFileArray;
struct TESForm {
    FormMethods *methods;
    TESFileArray* sourceFiles;
    unsigned flags;
    unsigned formID;
    unsigned short gameFlags;
    FormType formType;
};
struct TESObjectTREE : TESForm {
    char objectData[0xc8 - sizeof(TESForm)];
    TESForm *produceItem;
};
struct TESObjectARMO : TESForm {
    char armorData[0x2a4 - sizeof(TESForm)];
    unsigned short rating;
};
struct TESObjectWEAP : TESForm {
    char weaponData[0x2cf - sizeof(TESForm)];
    enum Kind : signed char {
        None = -1,
        HandToHand,
        OneHandSword,
        OneHandDagger,
        OneHandAxe,
        OneHandMace,
        TwoHandSword,
        TwoHandAxe,
        Bow,
        Staff,
        Gun
    };
    Kind weaponType;
};
extern bool TESFormUtils_IsSpellForm(const TESForm *);
extern bool TESFurniture_CanSleepOn(const TESForm *);
extern bool TESFurniture_CanSitOn(const TESForm *);

bool TESPackage_FormMatchesPackageObjectType(TESForm* apForm, PackageObjectType aeType) {
    bool matches = false;
    if (apForm && aeType != None) {
        bool matchesActivator = false;
        switch (apForm->formType) {
        case FormType::Activator:
            if (aeType == Activators ||
                (aeType == HeadtrackMarkers && apForm->methods->IsHeadtrackMarker(apForm)))
                matchesActivator = true;
            break;
        case FormType::Static:
            if (aeType == HeadtrackMarkers && apForm->methods->IsHeadtrackMarker(apForm))
                matches = true;
            break;
        case FormType::Book:
            if (aeType == Books)
                matches = true;
            break;
        case FormType::Container:
            if (aeType == Containers)
                matches = true;
            break;
        case FormType::Door:
            if (aeType == Doors)
                matches = true;
            break;
        case FormType::Light:
            if (aeType == Lights)
                matches = true;
            break;
        case FormType::MiscItem:
        case FormType::ConstructibleObject:
            if (aeType == Miscellaneous)
                matches = true;
            break;
        case FormType::Tree:
            if (static_cast<const TESObjectTREE *>(apForm)->produceItem && aeType == Flora)
                matches = true;
            break;
        case FormType::Flora:
            if (aeType == Flora)
                matches = true;
            break;
        case FormType::Furniture:
        case FormType::Terminal:
            if (aeType == Furniture || (aeType == Beds && TESFurniture_CanSleepOn(apForm)) ||
                (aeType == Chairs && TESFurniture_CanSitOn(apForm)))
                matches = true;
            break;
        case FormType::NPC:
            if (aeType == Actors)
                matches = true;
            break;
        case FormType::Key:
            if (aeType == Keys)
                matches = true;
            break;
        case FormType::Alchemy:
            if (aeType == Alchemy || (aeType == Food && apForm->methods->IsFood(apForm)))
                matches = true;
            break;
        case FormType::Ingredient:
            if (aeType == Ingredients || (aeType == Food && apForm->methods->IsFood(apForm)))
                matches = true;
            break;
        case FormType::Armor:
            switch (aeType) {
            case Armor:
                matches =
                    static_cast<float>(static_cast<const TESObjectARMO *>(apForm)->rating) > 0.0f;
                break;
            case Clothing:
                matches =
                    static_cast<float>(static_cast<const TESObjectARMO *>(apForm)->rating) == 0.0f;
                break;
            case Wearable:
                matches = true;
                break;
            }
            break;
        case FormType::Weapon:
            if (aeType == AnyWeapon || aeType == Wearable)
                matches = true;
            else if (aeType == MeleeWeapons || aeType == RangedWeapons) {
                const TESObjectWEAP *weapon = static_cast<const TESObjectWEAP *>(apForm);
                int type = weapon->weaponType;
                if (type >= TESObjectWEAP::None && type <= TESObjectWEAP::TwoHandAxe &&
                    aeType == MeleeWeapons)
                    matches = true;
                else {
                    switch (weapon->weaponType) {
                    case TESObjectWEAP::Bow:
                    case TESObjectWEAP::Staff:
                    case TESObjectWEAP::Gun:
                        if (aeType == RangedWeapons)
                            matches = true;
                        break;
                    }
                }
            }
            break;
        case FormType::Ammo:
            if (aeType == Ammo || aeType == Wearable)
                matches = true;
            break;
        case FormType::Shout:
            matches = aeType == Shouts;
            break;
        default:
            if (TESFormUtils_IsSpellForm(apForm)) {
                if (aeType == AnySpell)
                    matches = true;
                else if (aeType >= TargetSpells && aeType <= SelfSpells) {
                    switch (aeType) {
                    case TargetSpells:
                        if (apForm->methods->GetDelivery(apForm) == 2)
                            matches = true;
                        break;
                    case TouchSpells:
                        if (apForm->methods->GetDelivery(apForm) == 1)
                            matches = true;
                        break;
                    case SelfSpells:
                        if (apForm->methods->GetDelivery(apForm) == 0)
                            matches = true;
                        break;
                    }
                }
            }
            break;
        }
        if (matchesActivator)
            matches = true;
    }
    return matches;
}
}   // namespace ns_TESPackage_FormMatchesPackageObjectType

// @f4 0x14071ec30  shared/ai/Package.cpp:8249
// src: PC_PDB_2019 0x14071ec30
bool TestHour(float startHour, int durationMinutes, float currentHour)
{
    const float endHour = startHour + durationMinutes * (1.0f / 60.0f);
    if (currentHour == startHour)
        return true;
    if (endHour >= 24.0f) {
        if (currentHour > startHour || currentHour < endHour - 24.0f) {
            if (currentHour < endHour)
                return true;
        }
    } else if (currentHour > startHour && currentHour < endHour) {
        return true;
    }
    return false;
}
