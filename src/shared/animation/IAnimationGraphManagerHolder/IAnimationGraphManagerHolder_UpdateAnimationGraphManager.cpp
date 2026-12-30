#include "f4_common.h"
#include <intrin.h>
#include "BSFixedString.h"
#include "NiPoint3.h"
#include "IPostAnimationChannelUpdateFunctor.h"

// src: PC_PDB_2019 0x14081ce90 (function name, parameter and local names)
// src: PDB 1.10.155 (class, member, method and parameter names, slots, layouts)


// src: PDB 1.10.155 (members, the one-argument constructor and its parameter; the defaults as the game's own copy of
// it, 0x140433000, stores them)
struct BSAnimationUpdateData
{
    BSAnimationUpdateData(float afDeltaTime)
        : fDeltaTime(afDeltaTime),
          pOptionalEyePosition(0),
          pUpdateFunctor(0),
          usMinUpdateBones(0),
          bForceUpdate(false),
          bCanInterpolate(true),
          bVisible(true),
          bEnableFootIK(true)
    {
    }

    float fDeltaTime;
    const NiPoint3* pOptionalEyePosition;
    IPostAnimationChannelUpdateFunctor* pUpdateFunctor;
    unsigned short usMinUpdateBones;
    bool bForceUpdate;
    bool bCanInterpolate;
    bool bVisible;
    bool bEnableFootIK;
};

// src: PDB 1.10.155 (member, DecRef)
struct BSIntrusiveRefCounted
{
    unsigned int DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }

    unsigned int uiRefCount;
};

// src: PDB 1.10.155 (bases, Update); a private stand-in until include/ has it
class BSAnimationGraphManager : public BSIntrusiveRefCounted
{
public:
    virtual ~BSAnimationGraphManager();

    void Update(const BSAnimationUpdateData& arUpdateData);
};

// src: PDB 1.10.155 (member, constructor, destructor, operator->); the intrusive count is let go at the end, and the
// object deleted with the last reference
struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefCountPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer()
    {
        T* object = pPtr;
        if (object && object->DecRef() == 0)
            delete object;
    }

    T* operator->() const { return pPtr; }

private:
    T* pPtr;
};

typedef BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount> GraphManagerPointer;

// src: PDB 1.10.155 (slots 0-24 up to the update hooks, UpdateAnimationGraphManager)
class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
    virtual bool NotifyAnimationGraphImpl(const BSFixedString&);
    virtual void EventSuccessfullyProcessed();
    virtual void ModifyInitialAnimationStateImpl(const bool);
    virtual bool GetAnimationGraphManagerImpl(GraphManagerPointer&) const = 0;
    virtual void SetAnimationGraphManagerImpl();
    virtual void PopulateGraphNodesToTarget();
    virtual void ConstructAnimationGraph();
    virtual void InitializeAnimationGraphVariables();
    virtual void SetupAnimEventSinks();
    virtual void DoFailedToLoadGraph();
    virtual void CreateAnimationChannels();
    virtual void PostCreateAnimationGraphManager();
    virtual void PostChangeAnimationManager();
    virtual bool ShouldUpdateAnimation() const;
    virtual void GetGraphVariableCacheSize();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual void unknown0a8();
    virtual void PreUpdateAnimationGraphManager(const GraphManagerPointer&) const;
    virtual void PostUpdateAnimationGraphManager(const GraphManagerPointer&) const;

    // src: PDB 1.10.155 (GetAnimationGraphManager and its parameter): the manager through the holder's own virtual
    bool GetAnimationGraphManager(GraphManagerPointer& aspAnimGraphMgr) const
    {
        return GetAnimationGraphManagerImpl(aspAnimGraphMgr);
    }

    bool UpdateAnimationGraphManager(float afDeltaTime);
    bool UpdateAnimationGraphManager(const BSAnimationUpdateData& arUpdateData);
};

// src: PDB 1.10.155 (the overload, its parameter arUpdateData and its local spmanager)
// Advances the manager with the given update data, between the holder's own pre- and post-update hooks, when the
// update is forced or the holder wants one, and the holder has a manager; says whether it did.
// This overload is defined here, written inline only so the checker accepts a second definition: the original unit
// defined it beside the function below (its own copy is at 0x14081cf50), and the compiler inlines it there, as in the
// game.
inline bool IAnimationGraphManagerHolder::UpdateAnimationGraphManager(const BSAnimationUpdateData& arUpdateData)
{
    bool updated = false;
    GraphManagerPointer spmanager;
    if ((arUpdateData.bForceUpdate || ShouldUpdateAnimation()) && GetAnimationGraphManager(spmanager))
    {
        PreUpdateAnimationGraphManager(spmanager);
        spmanager->Update(arUpdateData);
        PostUpdateAnimationGraphManager(spmanager);
        updated = true;
    }
    return updated;
}

// Advances the holder's animation graph manager by afDeltaTime: the update data for that time step, never forced,
// handed to the overload above; says whether the manager was updated.
bool IAnimationGraphManagerHolder::UpdateAnimationGraphManager(float afDeltaTime)
{
    BSAnimationUpdateData updateData(afDeltaTime);
    return UpdateAnimationGraphManager(updateData);
}
