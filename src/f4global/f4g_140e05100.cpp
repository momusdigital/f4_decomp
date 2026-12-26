// Actor::ChangeGunState, real layouts from the PDB facts; see PROOF.txt
#include "f4_common.h"
#include "ActorValueOwner.h"
#include "BSHandleRefObject.h"
#include "BSTEventSink.h"
#include "BSTEventSource.h"
#include "BSTSmartPointer_ExtraDataList_BSTSmartPointerIntrusiveRefCoun_02fcbc.h"
#include "IKeywordFormBase.h"
#include "OBJ_REFR.h"
#include "TESForm.h"
#include "MagicTarget.h"
#include "IMovementState.h"
#include "WEAPON_STATE.h"

namespace ActorValueEvents {
    struct ActorValueChangedEvent;
}
class BGSInventoryList;
struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
class ExtraDataList;
struct LOADED_REF_DATA;
class TESObjectCELL;
namespace BGSInventoryListEvent {
    struct Event;
}
class BSFixedString;
class BGSAction;

enum GUN_STATE { };   // enumerator names are not in the PDB facts: values below are the game's numbers

// src: PC_PDB_2019 BGSEquipIndex (shared/tesforms/character/bgsequipindex.h:22)
class BGSEquipIndex
{
public:
    unsigned int uiIndex;
};

// src: PC_PDB_2019 BSTSingletonImplicit<BGSDefaultObjectManager> (bscore/bstsingleton.h:390)
template<class T> class BSTSingletonImplicit
{
public:
    static T& QInstance();
};
// src: PC_PDB_2019 BGSDefaultObjectManager (shared/tesforms/gameplay/bgsdefaultobjectmanager.h:529), size 0xe00
class BGSDefaultObjectManager : public TESForm, public BSTSingletonImplicit<BGSDefaultObjectManager>
{
public:
    TESForm* pObjectArray[394];   // 0x20
    bool pObjectInitArray[394];   // 0xc70
};

// IAnimationGraphManagerHolder.h copy (shared header text), slot 18 corrected
class BSAnimationGraphChannel;
class BSAnimationGraphManager;
class BSFixedString;
class BShkbAnimationGraph;
template<class T0> class BSScrapArray;
template<class T0, template<class> class T1> class BSTSmartPointer;
template<class T0> struct BSTSmartPointerIntrusiveRefCount;

// shared/animation/ianimationgraphmanagerholder.h:40  (size 0x8)
class IAnimationGraphManagerHolder
{
public:
    // virtual functions in vftable order (the overrides and new slots of this class)
    virtual ~IAnimationGraphManagerHolder();   // slot 0 (+0x0)
protected:
    virtual bool NotifyAnimationGraphImpl(BSFixedString const & arEventName);   // slot 1 (+0x8)
private:
    virtual void ModifyInitialAnimationStateImpl(bool __formal);   // slot 2 (+0x10)
public:
    virtual void unresolved_vfunc_3();   // unresolved: slot 3 (+0x18) holds IAnimationGraphManagerHolder::ModifyInitialAnimati (folded code or pure; name and signature are not in the facts)
    virtual void unresolved_vfunc_4();   // unresolved: slot 4 (+0x20) holds _purecall (folded code or pure; name and signature are not in the facts)
    virtual void unresolved_vfunc_5();   // unresolved: slot 5 (+0x28) holds _purecall (folded code or pure; name and signature are not in the facts)
private:
    virtual bool SetupAnimEventSinks(BSTSmartPointer<BShkbAnimationGraph,BSTSmartPointerIntrusiveRefCount> const & __formal);   // slot 6 (+0x30)
public:
    virtual void unresolved_vfunc_7();   // unresolved: slot 7 (+0x38) holds _purecall (folded code or pure; name and signature are not in the facts)
private:
    virtual bool InitializeAnimationGraphVariables(BSTSmartPointer<BShkbAnimationGraph,BSTSmartPointerIntrusiveRefCount> const & __formal) const;   // slot 8 (+0x40)
    virtual bool CreateAnimationChannels(BSScrapArray<BSTSmartPointer<BSAnimationGraphChannel,BSTSmartPointerIntrusiveRefCount> > & __formal);   // slot 9 (+0x48)
    virtual void DoFailedToLoadGraph() const;   // slot 10 (+0x50)
    virtual void PostCreateAnimationGraphManager(BSTSmartPointer<BSAnimationGraphManager,BSTSmartPointerIntrusiveRefCount> & __formal);   // slot 11 (+0x58)
    virtual bool ShouldUpdateAnimation() const;   // slot 12 (+0x60)
    virtual void PostChangeAnimationManager(BSTSmartPointer<BSAnimationGraphManager,BSTSmartPointerIntrusiveRefCount> const &, BSTSmartPointer<BSAnimationGraphManager,BSTSmartPointerIntrusiveRefCount> const &);   // slot 13 (+0x68)
    virtual unsigned int GetGraphVariableCacheSize() const;   // slot 14 (+0x70)
public:
    virtual void unresolved_vfunc_15();   // unresolved: slot 15 (+0x78) holds IAnimationGraphManagerHolder::GetGraphVariableCach (folded code or pure; name and signature are not in the facts)
private:
    virtual void PostUpdateAnimationGraphManager(BSTSmartPointer<BSAnimationGraphManager,BSTSmartPointerIntrusiveRefCount> const & __formal) const;   // slot 16 (+0x80)
    // MSVC puts overloaded virtuals together in reverse declaration order: declared 20, 19, 18, 17 to land in slots 17-20
    virtual bool GetGraphVariableImpl(BSFixedString const & arVariable, int & ariOut) const;   // slot 20 (+0xa0)
    virtual bool GetGraphVariableImpl(BSFixedString const & arVariable, float & arfOut) const;   // slot 19 (+0x98)
    virtual bool GetGraphVariableImpl(unsigned int aGraphVarId, int & arOut) const;   // slot 18 (+0x90): Actor's vftable slot 18 = 0x140dc4400 ?GetGraphVariableImpl@Actor@@MEBA_NIAEAH@Z (int&)
    virtual bool GetGraphVariableImpl(unsigned int aGraphVarId, bool & arOut) const;   // slot 17 (+0x88)
public:
    virtual void unresolved_vfunc_21();   // unresolved: slot 21 (+0xa8) holds IAnimationGraphManagerHolder::GetGraphVariableImpl (folded code or pure; name and signature are not in the facts)
private:
    virtual void PreUpdateAnimationGraphManager(BSTSmartPointer<BSAnimationGraphManager,BSTSmartPointerIntrusiveRefCount> const & __formal) const;   // slot 22 (+0xb0)
    virtual void PostLoadAnimationGraphManager(BSTSmartPointer<BSAnimationGraphManager,BSTSmartPointerIntrusiveRefCount> const & __formal);   // slot 23 (+0xb8)
    virtual void PreLoadAnimationGraphManager(BSTSmartPointer<BSAnimationGraphManager,BSTSmartPointerIntrusiveRefCount> const & __formal);   // slot 24 (+0xc0)
public:
    virtual void unresolved_vfunc_25();   // unresolved: slot 25 (+0xc8) holds IAnimationGraphManagerHolder::PostLoadAnimationGra (folded code or pure; name and signature are not in the facts)
    bool GetGraphVariable(unsigned int aGraphVarId, int & arOut) const { return GetGraphVariableImpl(aGraphVarId, arOut); }
    // IAnimationGraphManagerHolder::SetGraphVariable (bool overload) at 0x14081d3d0: its body stores a byte and calls
    // SetGraphVariableHelper<bool>; the map binds that address to the int overload's name, so it is called by address
    bool FUN_14081d3d0(BSFixedString const & arVariable, bool);
};

// TESObjectREFR.h layout (with the IAnimationGraphManagerHolder above)
class TESObjectREFR : public TESForm, public BSHandleRefObject, public BSTEventSink<BSActiveGraphIfInactiveEvent>, public BSTEventSink<BSAnimationGraphEvent>, public BSTEventSink<BGSInventoryListEvent::Event>, public IAnimationGraphManagerHolder, public IKeywordFormBase, public ActorValueOwner, public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
public:
    TESObjectCELL* pParentCell;   // 0xb8
    OBJ_REFR data;   // 0xc0
    LOADED_REF_DATA* pLoadedData;   // 0xf0
    BGSInventoryList* pInventoryList;   // 0xf8
    BSTSmartPointer<ExtraDataList, ::BSTSmartPointerIntrusiveRefCount> spExtraList;   // 0x100
    unsigned short usRefScale;   // 0x108
    unsigned char eModelState;   // 0x10a
    bool bPredestroyed;   // 0x10b
};

// ActorState.h layout (shared header copy) with the PDB inline getters QGunState (0x1404de8b0) and QGunSighted (0x1404de890)
class ActorState : public IMovementState
{
public:
    virtual ~ActorState();
protected:
    virtual bool DoGetSprinting() const;
public:
    virtual bool SetWeaponMagicDrawn(bool abTF);
    virtual bool SetWeaponState(WEAPON_STATE aeState);
    virtual void unresolved_vfunc_35();
    virtual void unresolved_vfunc_36();
    virtual void unresolved_vfunc_37();
protected:
    virtual void SetReloadingImpl(bool __formal);
public:
    unsigned int nMoveMode : 14;
    unsigned int nFlyState : 3;
    unsigned int nLifeState : 4;
    unsigned int nKnockState : 4;
    unsigned int nMeleeAttackState : 3;
    unsigned int bTalkingToPlayer : 1;
    unsigned int bForceRun : 1;
    unsigned int bForceSneak : 1;
    unsigned int bHeadTracking : 1;
    unsigned int bReanimating : 1;
    unsigned int nWeaponState : 3;
    unsigned int bWantBlocking : 1;
    unsigned int bFlightBlocked : 1;
    unsigned int nRecoil : 2;
    unsigned int bAllowFlying : 1;
    unsigned int bStaggered : 1;
    unsigned int bInWrongProcessLevel : 1;
    unsigned int nStance : 3;
    unsigned int nGunState : 4;
    unsigned int nInteractingState : 2;
    unsigned int bHeadTrackRotation : 1;
    unsigned int bInSyncAnim : 1;

    GUN_STATE QGunState() const { return (GUN_STATE)nGunState; }
    bool QGunSighted() const { return nGunState == 6 || nGunState == 8; }
};

// Actor.h bases up to ActorState
class Actor : public TESObjectREFR, public MagicTarget, public ActorState
{
public:
    bool ChangeGunState(GUN_STATE aeNewState);
    bool PerformAction(BGSAction* apAction, TESObjectREFR* apTarget);
    void StopAttack(BGSEquipIndex aEquipIndex);
};


extern Actor* DAT_1459d6fd0;
extern BGSEquipIndex DAT_1436e000c;
extern BSFixedString DAT_1458d53b8;

// src: PC_PDB_2019 0x140e05100
bool Actor::ChangeGunState(GUN_STATE aeGunState)
{
    bool bResult = true;
    int isyncGunDown = 0;
    int isyncReadyAlertRelaxed = 0;
    GUN_STATE eCurrent;
    if (QGunSighted()) {
        eCurrent = (GUN_STATE)6;
    } else if (GetGraphVariable(0x18, isyncGunDown) && isyncGunDown != 0) {
        eCurrent = (GUN_STATE)2;
    } else if (GetGraphVariable(0x19, isyncReadyAlertRelaxed) && isyncReadyAlertRelaxed == 2) {
        eCurrent = (GUN_STATE)1;
    } else if (isyncReadyAlertRelaxed == 1) {
        eCurrent = (GUN_STATE)3;
    } else {
        eCurrent = (GUN_STATE)5;
    }
    if (aeGunState != eCurrent) {
        switch (aeGunState) {
        case 6:
            bResult = PerformAction((BGSAction*)BGSDefaultObjectManager::QInstance().pObjectArray[0x6e], 0);
            break;
        case 2:
            if (this != DAT_1459d6fd0)
                StopAttack(DAT_1436e000c);
            bResult = PerformAction((BGSAction*)BGSDefaultObjectManager::QInstance().pObjectArray[0x90], 0);
            break;
        case 1:
        case 3:
        case 5:
            {
            int iAction = aeGunState == 5 ? 0x93 : (aeGunState == 3 ? 0x92 : 0x91);
            BGSAction* pAction = (BGSAction*)BGSDefaultObjectManager::QInstance().pObjectArray[iAction];
            bResult = PerformAction(pAction, 0);
            }
        case 0:
            if (QGunSighted() || QGunState() == 2) {
                bResult = PerformAction((BGSAction*)BGSDefaultObjectManager::QInstance().pObjectArray[QGunSighted() ? 0x6f : 0x90], 0);
            }
            break;
        }
        if (eCurrent == 2 || aeGunState == 2)
            FUN_14081d3d0(DAT_1458d53b8, aeGunState == 2);
    }
    return bResult;
}
