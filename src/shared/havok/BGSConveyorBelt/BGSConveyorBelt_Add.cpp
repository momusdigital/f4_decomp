#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "MemoryManager.h"
#include "TESObjectREFR.h"
#include <memory>

class NiAVObject;

class TESWaterForm;
struct LOADED_REF_DATA
{
    bool GetFlag(unsigned int aiFlag) { return (iFlags & aiFlag) != 0; }   // src: PC_PDB_2019 0x140058c00

    void* HandleList;
    NiAVObject* m_spData3D;
    TESWaterForm* pCurrentWaterType;
    float fRelevantWaterHeight;
    float fCachedRadius;
    unsigned short iFlags;
    short iUnderwaterCount;
};

namespace BSStringPool { class Entry; }
class BSFixedString
{
public:
    BSFixedString(const BSFixedString&);
    BSStringPool::Entry* pData;
};

class InitActionI
{
public:
    virtual ~InitActionI();
    virtual unsigned OnAttach(TESObjectREFR&); // inferred from adjacent OnDetach
    std::unique_ptr<InitActionI> upNext; // inferred
};

class ExtraInitActions
{
public:
    static ExtraInitActions* GetOrCreate(TESObjectREFR&);
    InitActionI* Find(unsigned) const;
    void Append(std::unique_ptr<InitActionI>);
};

// These properties are read by calcSurfaceVelocity.
class hknpSurfaceVelocity : public hkReferencedObject {};
class hknpLinearSurfaceVelocity : public hknpSurfaceVelocity
{
public:
    unsigned char uiUnknown10; // meaning unknown
    unsigned char uiUnknown11; // meaning unknown
    float fUnknown14; // meaning unknown
    hkVector4f direction; // inferred
    hkVector4f velocity; // inferred
};

namespace BGSConveyorBelt
{
enum Errors { kAdded = 0, kAlreadyAdded = 4 }; // names inferred

class ConveyorBelt : public InitActionI
{
public:
    ConveyorBelt(const BSFixedString& target, const hkVector4f& velocity, bool on, bool reverse)
        : Target(target), LinVelLS(velocity), On(on), Reverse(reverse) {}
    virtual ~ConveyorBelt();
    virtual unsigned OnAttach(TESObjectREFR&);
    void SetOn(const TESObjectREFR&, bool);

    static void* operator new(size_t size)
    {
        return MemoryManager::Instance().Allocate(size, 16, true);
    }

    void UpdateVelocity(const hkVector4f& velocity) // inferred
    {
        if (spSurfVel)
            spSurfVel->velocity.setMul(Reverse ? hkVector4f::getConstant<HK_QUADREAL_MINUS1>()
                                              : hkVector4f::getConstant<HK_QUADREAL_1>(), velocity);
    }

    hkRefPtr<hknpLinearSurfaceVelocity> spSurfVel;
    BSFixedString Target;
    hkVector4f LinVelLS;
    bool On;
    bool Reverse;
};
Errors Add(TESObjectREFR&, const BSFixedString&, const hkVector4f&, bool, bool);
}

// src: PC_PDB_2019 0x140056ef0
BGSConveyorBelt::Errors BGSConveyorBelt::Add(TESObjectREFR& arReference, const BSFixedString& arTarget,
           const hkVector4f& arLinearVelocityLS, bool aOn, bool aReverse)
{
    Errors eResult;
    ExtraInitActions* actions = ExtraInitActions::GetOrCreate(arReference);
    ConveyorBelt* belt = static_cast<ConveyorBelt*>(actions->Find(2));
    if (!belt) {
        InitActionI* action = new ConveyorBelt(arTarget, arLinearVelocityLS, aOn, aReverse);
        const bool attached = arReference.pLoadedData ? arReference.pLoadedData->GetFlag(1) : false;
        if (attached)
            action->OnAttach(arReference);
        actions->Append(std::unique_ptr<InitActionI>(action));
        eResult = kAdded;
    } else {
        belt->LinVelLS = arLinearVelocityLS;
        belt->UpdateVelocity(belt->LinVelLS);
        belt->SetOn(arReference, aOn);
        if (belt->Reverse != aReverse) {
            belt->Reverse = aReverse;
            belt->UpdateVelocity(belt->LinVelLS);
        }
        eResult = kAlreadyAdded;
    }
    return eResult;
}
