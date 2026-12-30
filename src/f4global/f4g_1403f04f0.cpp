// Source: disassembly of 0x1403f04f0 + shared TESForm.h (vtable, iFormFlags, cFormType), TESObjectREFR.h and Actor.h base lists
// and fields, BSTArray.h; PC_PDB_2019 class layouts of BGSChangeFlags, LOADED_REF_DATA, BSModelDB::HandleListHead, NiPointer,
// BGSLoadGameSubBuffer, BGSSaveLoadBuffer, BSExtraData, ExtraDismemberedLimbs; decorated names of every callee.
#include "f4_common.h"
#include "BSExtraData.h"
#include "ActorValueOwner.h"
#include "BSHandleRefObject.h"
#include "BSTEventSink.h"
#include "BSTEventSource.h"
#include "BSTSmartPointer_ExtraDataList_BSTSmartPointerIntrusiveRefCoun_02fcbc.h"
#include "IAnimationGraphManagerHolder.h"
#include "IKeywordFormBase.h"
#include "OBJ_REFR.h"
#include "TESForm.h"
#include "MagicTarget.h"
#include "ActorState.h"
#include "IPostAnimationChannelUpdateFunctor.h"

namespace BGSInventoryListEvent {
    struct Event;
}
namespace ActorValueEvents {
    struct ActorValueChangedEvent;
}
// src: PC_PDB_2019 class BSModelDB::HandleListHead (8 bytes)
namespace BSModelDB {
    class HandleListHead {
    public:
        class HandleList;
        HandleList* pHead;
    };
}
struct ActorCPMEvent;
struct BSMovementDataChangedEvent;
struct BSSubGraphActivationUpdate;
class BSTransformDeltaEvent;
class MovementMessageUpdateRequestImmediate;
class bhkCharacterMoveFinishEvent;
class bhkCharacterStateChangeEvent;
class bhkNonSupportContactEvent;
namespace PerkValueEvents {
    struct PerkEntryUpdatedEvent;
    struct PerkValueChangedEvent;
}
struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
class TESObjectCELL;
class BGSInventoryList;
class TESWaterForm;
class NiAVObject;

// src: PC_PDB_2019 class NiPointer<NiAVObject> (8 bytes)
template<class T> class NiPointer {
public:
    T* m_pObject;
};
class DismemberedLimb;
namespace BGSBodyPartDefs {
    enum CAUSE_OF_DEATH {};
    enum LIMB_ENUM {};
}

// src: PC_PDB_2019 class BGSChangeFlags (4 bytes)
struct BGSChangeFlags {
    BGSChangeFlags(int aiFlags) : iFlags(aiFlags) {}   // src: reasoned (the flags value is passed as the 4-byte struct, disasm 0x1403f04f0+0x13)
    int iFlags;
};

// src: PC_PDB_2019 class BGSSaveLoadBuffer (8 bytes)
class BGSSaveLoadBuffer {
public:
    BGSSaveLoadBuffer() : pBuffer(0) {}   // src: reasoned (local buffer pointer zeroed before SaveHavokData, disasm 0x1403f04f0+0xa6)
    char* pBuffer;
};

// src: PC_PDB_2019 class BGSLoadGameSubBuffer (8 bytes)
class BGSLoadGameSubBuffer {
public:
    void SaveHavokData(TESForm* apForm);
    BGSSaveLoadBuffer Buffer;
};

class BGSSaveLoadGame {
public:
    bool GetChange(TESForm* apForm, BGSChangeFlags aFlags);
};

class ExtraDataList {
public:
    const BGSLoadGameSubBuffer& GetSavedHavokData() const;
    void SetSavedHavokData(const BGSLoadGameSubBuffer& arBuffer);
};

// src: PC_PDB_2019 class ExtraDismemberedLimbs
class ExtraDismemberedLimbs : public BSExtraData {
public:
    unsigned short sLimbs;
    unsigned short AppliedTo3D;
    bool bEaten;
    BSTArray<DismemberedLimb*, BSTArrayHeapAllocator> DismemberedLimbs;
};

BSExtraData* GetDismemberedLimbsExtraData(const ExtraDataList* apList);

inline bool HasDismemberedLimbs(const ExtraDataList* apList)   // src: reasoned (dismembered-limb count test, disasm 0x1403f04f0+0x82)
{
    const ExtraDismemberedLimbs* pLimbs = static_cast<const ExtraDismemberedLimbs*>(GetDismemberedLimbsExtraData(apList));
    if (!pLimbs)   // Q14: early return keeps the game's setne/test
        return false;
    return pLimbs->DismemberedLimbs.size != 0;
}

// src: PC_PDB_2019 struct LOADED_REF_DATA (40 bytes)
struct LOADED_REF_DATA {
    BSModelDB::HandleListHead HandleList;
    NiPointer<NiAVObject> m_spData3D;
    TESWaterForm* pCurrentWaterType;
    float fRelevantWaterHeight;
    float fCachedRadius;
    unsigned short iFlags;
    short iUnderwaterCount;
};

// Base list and fields as in the shared TESObjectREFR.h (shared/tesforms/world/tesobjectrefr.h)
class TESObjectREFR : public TESForm, public BSHandleRefObject, public BSTEventSink<BSActiveGraphIfInactiveEvent>, public BSTEventSink<BSAnimationGraphEvent>, public BSTEventSink<BGSInventoryListEvent::Event>, public IAnimationGraphManagerHolder, public IKeywordFormBase, public ActorValueOwner, public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
public:
    bool GeneratePhysicsSaveExtra();
    bool TestFormFlag(unsigned int auiBit) const { return ((iFormFlags >> auiBit) & 1) != 0; }   // src: reasoned (flag bit test, disasm 0x1403f04f0+0x22)
    bool Is3DLoaded() const {
        if (!pLoadedData)   // Q14: early return keeps the game's movzx/and test
            return false;
        return (pLoadedData->iFlags & 1) != 0;
    }   // src: reasoned (loaded-data flag bit 0, disasm 0x1403f04f0+0x44)

    TESObjectCELL* pParentCell;   // 0xb8
    OBJ_REFR data;   // 0xc0
    LOADED_REF_DATA* pLoadedData;   // 0xf0
    BGSInventoryList* pInventoryList;   // 0xf8
    BSTSmartPointer<ExtraDataList, ::BSTSmartPointerIntrusiveRefCount> spExtraList;   // 0x100
};

// Base list as in the shared Actor.h (game/ai/actor.h); no fields needed here
class Actor : public TESObjectREFR, public MagicTarget, public ActorState, public BSTEventSink<BSMovementDataChangedEvent>, public BSTEventSink<BSTransformDeltaEvent>, public BSTEventSink<BSSubGraphActivationUpdate>, public BSTEventSink<bhkCharacterMoveFinishEvent>, public BSTEventSink<bhkNonSupportContactEvent>, public BSTEventSink<bhkCharacterStateChangeEvent>, public IPostAnimationChannelUpdateFunctor, public BSTEventSource<MovementMessageUpdateRequestImmediate>, public BSTEventSource<PerkValueEvents::PerkValueChangedEvent>, public BSTEventSource<PerkValueEvents::PerkEntryUpdatedEvent>, public BSTEventSource<ActorCPMEvent>
{
public:
    bool ShouldBeRagdolled() const;
};

extern "C" BGSSaveLoadGame* DAT_145a73360;   // src: reasoned (BGSSaveLoadGame instance: GetChange is called on it, disasm 0x1403f04f0+0xc)

// src: PC_PDB_2019 0x1403f04f0
bool TESObjectREFR::GeneratePhysicsSaveExtra()
{
    bool bResult = false;   // Q14: one result variable for the whole function (the game shares one RemoveChange block)
    if (DAT_145a73360->GetChange(this, BGSChangeFlags(4))) {
        if (TestFormFlag(5)) {
            RemoveChange(4);
        } else if (Is3DLoaded() && !spExtraList.pPtr->GetSavedHavokData().Buffer.pBuffer) {
            Actor* pActor = cFormType == 0x41 ? static_cast<Actor*>(this) : 0;
            bResult = !pActor || pActor->ShouldBeRagdolled() || HasDismemberedLimbs(spExtraList.pPtr);
            if (bResult) {
                BGSLoadGameSubBuffer savedHavokData;
                savedHavokData.SaveHavokData(this);
                spExtraList.pPtr->SetSavedHavokData(savedHavokData);
            } else {
                RemoveChange(4);
            }
        }
    }
    return bResult;
}
