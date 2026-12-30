// Functions of game/magic/CommandSummonedEffect in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "TESForm.h"
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"
#include "NiPointer.h"
#include "BSPointerHandle.h"
#include "shared/HandleManager.h"
#include "shared/EffectSetting.h"

// @f4 0x140c58b80  game/magic/CommandSummonedEffect.cpp:42





// A handle: 21 bits of entry index, then 5 bits of age.  src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int I, int J>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : iBits(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aRhs) : iBits(aRhs.iBits) {}

    unsigned int iBits;
};


// The table of objects that handles point at.  src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >
template <class Handle>
class BSPointerHandleManager {
public:
    // src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::Entry
    struct Entry {
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};


// Turns handles into objects.  src: PC_PDB_2019 BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};

class Actor;

// src: PC_PDB_2019 Actor
class Actor : public TESObjectREFR {
public:
    // src: f4decomp_symbols.json (Actor::GetLevel)
    unsigned short GetLevel() const;
    // src: f4decomp_symbols.json (Actor::GetCommandingActor)
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > GetCommandingActor() const;
};


// A NiPointer that takes its object from a handle.  src: PC_PDB_2019 BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Actor,HandleManager> >
template <class Interface>
class BSPointerHandleSmartPointer;

template <class T, class Manager>
class BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<T, Manager> > : public NiPointer<T> {
public:
    explicit BSPointerHandleSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& ahHandle)
    {
        BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(ahHandle, *this);
    }
};

// Something spells can be cast at.  src: PC_PDB_2019 MagicTarget
class MagicTarget {
public:
    // src: f4decomp_symbols.json (MagicTarget::GetTargetAsActor)
    Actor* GetTargetAsActor();
};

class MagicItem;

// src: PC_PDB_2019 ActiveEffectFactory
namespace ActiveEffectFactory {

// src: PC_PDB_2019 ActiveEffectFactory::CheckTargetArgs
struct CheckTargetArgs {
    // src: PC_PDB_2019 ActiveEffectFactory::CheckTargetArgs::FailReason
    enum FailReason {
    };

    MagicTarget* pTarget;
    Actor* pCaster;
    float fMagnitude;
    EffectSetting* pEffectSetting;
    MagicItem* pSpell;
    bool bDualCast;
    FailReason eFailReason;
};

// src: f4decomp_symbols.json (ActiveEffectFactory::CheckTargetLevelMagnitude)
bool CheckTargetLevelMagnitude(int aiLevel, CheckTargetArgs& arArgs);

}

namespace {

// A command-summoned effect only takes a target that someone other than the caster commands.
// src: PC_PDB_2019 0x140c58b80
bool CheckCommandSummonedTarget(ActiveEffectFactory::CheckTargetArgs& arArgs)
{
    if (arArgs.pTarget) {
        Actor* pActor = arArgs.pTarget->GetTargetAsActor();
        if (pActor && ActiveEffectFactory::CheckTargetLevelMagnitude(pActor->GetLevel(), arArgs)) {
            BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Actor, HandleManager> > spcommander(pActor->GetCommandingActor());
            return spcommander && spcommander != arArgs.pCaster;
        }
    }
    return false;
}

}
